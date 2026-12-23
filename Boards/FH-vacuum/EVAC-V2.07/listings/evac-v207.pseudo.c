// EVAC firmware FH-U16 V2.07, pseudo-C. The damaged dump: blocks with address bit A10 set are missing and left out.
// Made by tools/make_listings.py. A reading aid, not compilable; the .asm file is the authority.

// ==== 015e sub_015e vec_RESET  callers: NONE
    0162: r6 = sub_02a4(r6)
    0168: if (r6l == 0) goto L016e
    016a: r6 = sub_0172({r6h:r6l})
  L016e:
    016e: r6 = sub_07b8(r6)

// ==== 0172 sub_0172  callers: 016a
    017a: r6 = sub_01de(r6)
    0186: r6 = sub_01de(r6)
    0196: r6 = sub_01d2(r6)
    01a6: r6 = sub_01d2(r6)
    01b2: r5 = 0x9ef2
  L01b2:
    01b4: if (r5 == r4) goto L01c0
    01ba: r6 = sub_01de(r6)
    01be: goto L01b2
  L01c0:
    01cc: r6 = sub_01d2(r6)
    01d0: return

// ==== 01d2 sub_01d2  callers: 0196 01a6 01cc
  L01d2:
    01d4: if (r1 == r0) goto L01e8
    01d8: *(r2) = *(r0)
    01dc: goto L01d2

// ==== 01de sub_01de  callers: 017a 0186 01ba
  L01e0:
    01e2: if (r1 == r0) goto L01e8
    01e4: *--r1 = r2l
    01e6: goto L01e0
  L01e8:
    01e8: return
  L01ea:
    01f0: r6 = sub_0264(r5)
    01f4: return
    01f6: r6 = r5
  L01f6:
    01fe: if (pop <s0: 0) goto L0214
    0202: if (r5 >=s0: 0) goto L0224
  L020a:
    020a: r6 = sub_0264(r6)
    0212: return
    0214: r6h = neg(r6h) - 0x0 -C
    0214: r6l = neg(r6l)
  L0214:
    021c: if (r6 >=s0: 0) goto L020a
  L0224:
    0224: r6 = sub_0264(r6)
    0226: return
  L0228:
    0230: if (r5 <s0: 0) goto L0242
    0234: if (pop >=s0: 0) goto L023c
  L023c:
    023c: r6 = sub_0264(r6)
    0240: return
    0242: r6 = r5
  L0242:
    024a: if (r5 >=s0: 0) goto L0252
  L0252:
    0252: r6 = sub_0264(r6)
    025c: return
    025e: r5l = neg(r5l)
    025e: r6 = {neg(r5h) - 0x0 -C:neg(r5l)}
  L025e:

// ==== 0264 sub_0264  callers: 01f0 020a 0224 023c 0252 19cc 1a00 1a98
    0266: if (r5h != 0x0) goto L027c
    027a: return
    027c: r5l = hi(({hi(r6h /% r5l):r6l}) /% r5l)
    027c: r6l = lo(({hi(r6h /% r5l):r6l}) /% r5l)
    027c: r6h = lo(r6h /% r5l)
  L027c:
    0288: r5l = r6h
  L0288:
    0290: if ({rotxl(r5h):rotxl(r5l)} - r3 >=u 0) goto L0294
    0294: r6l = rotxl(r6l)
  L0294:
    0296: if (r0l - 1 != 0) goto L0288
    02a2: return

// ==== 02a4 sub_02a4  callers: 0162
    02a6: return
  L02a8:
    02a8: goto L02a8

// ==== 02aa sub_02aa  callers: 09a4
    02bc: TMR0_TCR = Al
    02c2: TMR0_TCSR = B0l
    02c8: TMR0_TCNT = B1l
    02ce: TMR0_TCORA = B2l
    02d4: TMR0_TCORB = B3l
    02e4: return

// ==== 02e6 start_timer_25ms  callers: 1004 1046 1092 10dc 113a
    02f8: L16 = 0x0
    02fe: if (B1 == 0) goto L0346
    0304: if (mf7e2.w == 0) goto L030c
    030a: if (w:mf7e2.w != 255) goto L0344
  L030c:
    030e: L16 = 0x1
    0310: asm: orc #h80,ccr
    0312: TMR0_TCR.6 = 0
    031a: mf7de.w = B0
    0322: mf7e0.w = 0x1
    032a: mf7e2.w = B1
    0332: mf7e4.w = A
    0336: TMR0_TCSR.6 = 0
    033a: asm: andc #h7f,ccr
    033e: TMR0_TCNT = 0x0
    0340: TMR0_TCR.6 = 1
  L0344:
    0344: goto L0358
  L0346:
    0348: L16 = 0x1
    034c: mf7e2.w = 0x0
    0350: asm: orc #h80,ccr
    0352: TMR0_TCR.6 = 0
    0356: asm: andc #h7f,ccr
  L0358:
    036a: return

// ==== 036c sub_036c  callers: NONE
    037e: L16 = 0x0
    0384: if (B1 == 0) goto L03c0
    0388: L16 = 0x1
    038a: asm: orc #h80,ccr
    038c: TMR0_TCR.6 = 0
    0394: mf7de.w = B0
    039c: mf7e0.w = 0x1
    03a4: mf7e2.w = B1
    03ac: mf7e4.w = A
    03b0: TMR0_TCSR.6 = 0
    03b4: asm: andc #h7f,ccr
    03b8: TMR0_TCNT = 0x0
    03ba: TMR0_TCR.6 = 1
    03be: goto L03d2
  L03c0:
    03c2: L16 = 0x1
    03c6: mf7e2.w = 0x0
    03ca: asm: orc #h80,ccr
    03cc: TMR0_TCR.6 = 0
    03d0: asm: andc #h7f,ccr
  L03d2:
    03e4: return

// ==== 03e6 sub_03e6 vec_CMI0A  callers: NONE

// ==== 0450 sub_0450  callers: 09c0

// ==== 048c start_timer_10ms  callers: 3014 3038 30a4 30ce 30f6 311a 3160 318a 31b0 31da 3204 322c 3250 32bc 32e6 330e 3332 338c 33b6 33e0 3808 382e 385c 3880 38a4 393c 3966 398c 39b4 39d8 3a3c 3a66 3a8c 3ab6 3adc 3b04 3b28 3b96 3bc0 3bea 4010 403a 4062 4086 40e6 4110 4136 416c 419e 41c8 41fa 4228 424c 427a 429e 42d0 42fc 4324 4348 43c0 43ea 483e 4868 4892 48ba 48de 494a 4974 499e 49c6 49ea 4a56 4a80 4aa6 4ad0 4b02 4b2c 4b52 4b80 4ba4 4bc8 5014 5038 5098 50c2 50e8 511e 5150 517a 51ac 51da 51fe 522c 5250 5282 52ae 52d6 52fa 535e 5388 53ae 53d8 600a 606a 6094 60bc 60e0 9004 9028

// ==== 058a sub_058a vec_CMI1A  callers: NONE

// ==== 05f4 sub_05f4  callers: 09e8

// ==== 074e sub_074e vec_OCIA  callers: NONE

// ==== 07b8 sub_07b8  callers: 016e
  L0802:
    0802: r6 = sub_7540(r6)
    080a: if (mf841 == 0) goto L0810
    080c: goto L08b6
  L0810:
    0814: if (lv_mode != 0) goto L0866
    081a: if (to_lv != 0) goto L0860
    0820: if (lock != 0) goto L0834
    0826: if (vent_req != 0) goto L082e
    0828: r6 = sub_1b56({r6h:vent_req})
    082c: goto L0832
  L082e:
    082e: r6 = sub_1e1a(r6)
  L0832:
    0832: goto L085e
  L0834:
    0836: if (r6l == 0x1) goto L083c
    083a: if (r6l != 0xb) goto L0842
  L083c:
    083c: r6 = sub_209e(r6)
    0840: goto L085e
  L0842:
    0844: if (r6l != 0x2) goto L084c
    0846: r6 = sub_1f26(r6)
    084a: goto L085e
  L084c:
    084e: if (r6l != 0x15) goto L0856
    0850: r6 = sub_2248(r6)
    0854: goto L085e
  L0856:
    0858: if (r6l != 0x16) goto L085e
    085a: r6 = sub_2158(r6)
  L085e:
    085e: goto L0864
  L0860:
    0860: r6 = sub_2bae(r6)
  L0864:
    0864: goto L08b4
  L0866:
    086a: if (to_hv != 0) goto L08b0
    0870: if (lock != 0) goto L0884
    0876: if (vent_req != 0) goto L087e
    0878: r6 = sub_245a({r6h:vent_req})
    087c: goto L0882
  L087e:
    087e: r6 = sub_269a(r6)
  L0882:
    0882: goto L08ae
  L0884:
    0886: if (r6l == 0x1) goto L088c
    088a: if (r6l != 0xb) goto L0892
  L088c:
    088c: r6 = sub_2912(r6)
    0890: goto L08ae
  L0892:
    0894: if (r6l != 0x2) goto L089c
    0896: r6 = sub_27aa(r6)
    089a: goto L08ae
  L089c:
    089e: if (r6l != 0x15) goto L08a6
    08a0: r6 = sub_2abe(r6)
    08a4: goto L08ae
  L08a6:
    08a8: if (r6l != 0x16) goto L08ae
    08aa: r6 = sub_29ce(r6)
  L08ae:
    08ae: goto L08b4
  L08b0:
    08b0: r6 = sub_2338(r6)
  L08b4:
    08b4: goto L08e8
  L08b6:
    08ba: if (mf827 != 0) goto L08d6
    08c8: if (hi(mf825 /% 0x3) != 0) goto L08d0
    08ca: r6 = sub_599a({hi(mf825 /% 0x3):lo(mf825 /% 0x3)})
    08ce: goto L08d4
  L08d0:
    08d0: r6 = sub_57e2(r6)
  L08d4:
    08d4: goto L08e8
  L08d6:
    08d8: if (r6l != 0x1) goto L08e0
    08da: r6 = sub_5bac(r6)
    08de: goto L08e8
  L08e0:
    08e2: if (r6l != 0x2) goto L08e8
    08e4: r6 = sub_5aba(r6)
  L08e8:
    08e8: r6 = fault_handler(r6)
    08f2: if (S2.bit0 == 0) goto L08f8
    08f4: r6 = sub_7f38({r6h:S2})
  L08f8:
    08fe: if (S2.bit1 != 0) goto L0908
    0902: if (S2.bit3 != 0) goto L0908
    0906: if (S2.bit4 == 0) goto L090c
  L0908:
    0908: r6 = sub_54da(r6)
  L090c:
    0912: if (S2.bit2 == 0) goto L0918
    0914: r6 = sub_7e02({r6h:S2})
  L0918:
    0918: goto L0926
  L091a:
    0920: if (mf842 != 0x1) goto L0926
    0922: r6 = sub_8cd2({r6h:mf842})
  L0926:
    0926: r6 = sub_196e(r6)
    092a: r6 = sub_833a(r6)
    092e: goto L07ee
  L0932:
    0932: r6 = sub_196e(r6)
    0936: goto L0932

// ==== 0938 sub_0938  callers: NONE
    0946: r6 = sub_095e(r6)
    094a: r6 = sub_0a04(r6)
    095c: return

// ==== 095e sub_095e  callers: 0946
    0970: SYSCR = 0x41
    0974: P1DDR = 0xff
    0976: P2DDR = 0xff
    097a: L16 = 0x0
    097c: P3DDR = 0x0
    0980: P4DDR = 0xf0
    0984: P6DDR = 0x0
    0988: P8DDR = 0x4f
    098c: P9DDR = 0xbf
    0996: L16 = 0xb
    09a4: r6 = sub_02aa({r6h:0xb}, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    09ac: sp op
    09c0: r6 = sub_0450({r6h:0x0}, 0x0, 0x0, 0x60, 0xff, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    09c8: sp op
    09e8: r6 = sub_05f4(0x0, 0x1, 0x0, 0x7800, 0x7fff, 0x2, 0x0, 0x0, 0x0, 0x60, 0xff, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    09f0: sp op
    0a02: return

// ==== 0a04 sub_0a04  callers: 094a
    0a14: P1DR = 0x1f
    0a18: P2DR = 0xff
    0a1a: P3DR = 0xff
    0a1e: P8DR = 0xfe
    0a22: P9DR = 0x28
    0a24: r6 = system_off({r6h:0x28})
    0a28: r6 = ht_off(r6)
    0a2c: P8DR.6 = 1
    0a30: P9DR.5 = 1
    0a34: P9DR.7 = 0
    0a38: P9DR.3 = 1
    0a3c: P9DR.4 = 0
    0a42: vent_req = 0x0
    0a48: step_go = 0x1
    0a4e: state_done = 0x0
    0a54: mf818 = 0x1
    0a5a: mf819 = 0x0
    0a60: mf815 = 0x1
    0a64: mf841 = 0x1
    0a68: state = 0x1
    0a6c: step = 0x1
    0a72: mf81c = 0x3
    0a78: mf81d = 0x1
    0a7e: lock = 0x0
    0a82: mf827 = 0x0
    0a86: lv_mode = 0x0
    0a8a: to_lv = 0x0
    0a8e: to_hv = 0x0
    0a92: mf825 = 0x0
    0a96: dp_temp = 0x0
    0a9a: dp_ready = 0x0
    0a9e: sys_on = 0x0
    0aa2: vacuum = 0x0
    0aa6: ht_flag = 0x0
    0aac: airlock_contact = 0x1
    0ab2: retry_count.w = 0x0
    0ab6: S2 = 0x0
    0aba: fault_code = 0x0
    0abe: fault_class = 0x0
    0ac2: retry_code = 0x0
    0ac6: retry_class = 0x0
    0aca: mf82c = 0x0
    0ace: gauge = 0x0
    0ad2: mf82d = 0x0
    0ad6: mf830 = 0x0
    0ada: mf82e = 0x0
    0ade: mf831 = 0x0
    0ae2: mf82b = 0x0
    0ae6: mf829 = 0x0
    0aea: mf82a = 0x0
    0aee: mf814 = 0x0
    0af2: mf828 = 0x0
    0af6: mf800 = 0x0
    0afa: mf7fb = 0x0
    0afe: mf7fc = 0x0
    0b02: mf7fd = 0x0
    0b06: mf7fe = 0x0
    0b0a: mf7ff = 0x0
    0b10: mf804.w = 0x0
    0b14: mf806.w = 0x0
    0b18: mf808.w = 0x0
    0b1c: mf80a.w = 0x0
    0b20: mf80c.w = 0x0
    0b24: mf80e.w = 0x0
    0b28: mf810.w = 0x0
    0b2c: mf812.w = 0x0
    0b30: mf803 = 0x0
    0b36: mf7f6 = 0x1
    0b3c: mf7f7 = 0x0
    0b40: mf7f8 = 0x0
    0b44: mf7f9 = 0x0
    0b48: mf7fa = 0x0
    0b4c: mf839 = 0x0
    0b50: timer_busy = 0x0
    0b54: mf83c = 0x0
    0b58: mf83b = 0x0
    0b5c: S2_8 = 0x0
    0b60: S2_6 = 0x0
    0b64: mf83f = 0x0
    0b68: mf842 = 0x0
    0b6c: mf843 = 0x0
    0b70: mf844 = 0x0
    0b74: mf845 = 0x0
    0b78: stage_type = 0x0
    0b7c: flag_84d = 0x0
    0b80: mf847 = 0x0
    0b86: mf848 = 0x1
    0b8c: host_ht_ok = 0x0
    0b90: host_reply = 0x0
    0b96: mf84b = 0x1
    0b9c: mf84c = 0xff
    0ba2: vent_option = 0x0
    0ba6: ticks_84f = 0x0
    0baa: mf850 = 0x0
    0bae: r6 = sub_0eaa(0x0)
    0bb2: r6 = system_on(r6)
    0bb6: asm: andc #h7f,ccr
    0bc6: return

// ==== 0bc8 sub_0bc8  callers: NONE
    0bda: sp op
    0bde: A = 0x1
    0be0: Al = 0x1
    0be4: L12 = 0x1
    0be8: L11 = 0x1
    0bec: L10 = 0x1
    0bf0: L9 = 0x1
    0bf4: L8 = 0x1
    0bf8: L7 = 0x1
    0bfc: L6 = 0x1

// ==== 0eaa sub_0eaa  callers: 0bae
  L1000:
    1004: r6 = start_timer_25ms(0x1276)
    100e: mf839 = 0x1
    1012: goto L101a
  L1014:
    1016: mf7fd = 0x0
  L101a:
    1020: if (S2.bit0 == 0) goto L105e
    1028: P9DR = (P9DR & 0xf8) | 0x3
    102e: if (P3DR.bit6 != 0) goto L1056
    1034: if (mf839 != 0) goto L1054
    1046: r6 = start_timer_25ms(0x13d6)
    1050: mf839 = 0x1
  L1054:
    1054: goto L105c
  L1056:
    1058: mf7fe = 0x0
  L105c:
    105c: goto L10a8
  L105e:
    1064: if (S2_6 != 0x1) goto L10a8
    106c: if (dp_temp == 0x1) goto L10a8
    1074: P9DR = (P9DR & 0xf8) | 0x3
    107a: if (P3DR.bit6 != 0) goto L10a2
    1080: if (mf839 != 0) goto L10a0
    1092: r6 = start_timer_25ms(0x8db8)
    109c: mf839 = 0x1
  L10a0:
    10a0: goto L10a8
  L10a2:
    10a4: mf845 = 0x0
  L10a8:
    10ae: if (S2.bit1 != 0) goto L10b8
    10b2: if (S2.bit3 != 0) goto L10b8
    10b6: if (S2.bit4 == 0) goto L10f2
  L10b8:
    10be: P9DR = (P9DR & 0xf8) | 0x4
    10c4: if (P3DR.bit6 != 0) goto L10ec
    10ca: if (mf839 != 0) goto L10ea
    10dc: r6 = start_timer_25ms(0x1476)
    10e6: mf839 = 0x1
  L10ea:
    10ea: goto L10f2
  L10ec:
    10ee: mf7ff = 0x0
  L10f2:
    10f2: goto L110e
  L10f4:
    10f6: mf7fb = 0x0
    10fa: mf7fc = 0x0
    10fe: mf7fd = 0x0
    1102: mf7fe = 0x0
    1106: mf7ff = 0x0
    110a: mf839 = 0x0
  L110e:
    110e: goto L1150
  L1110:
    1116: P9DR = (P9DR & 0xf8) | 0x1
    111c: if (P3DR.bit5 != 0) goto L114a
    1122: if (P3DR.bit4 != 0) goto L114a
    1128: if (mf839 != 0) goto L1148
    113a: r6 = start_timer_25ms(0x8c60)
    1144: mf839 = 0x1
  L1148:
    1148: goto L1150
  L114a:
    114c: mf843 = 0x0
  L1150:
    115e: return

// ==== 1160 sub_1160  callers: NONE
    1174: L16 = P9DR & 0x7
    117c: P9DR = (P9DR & 0xf8) | 0x1
    1182: if (P3DR.bit5 != 0) goto L11cc
    1188: if (P3DR.bit4 == 0) goto L11cc
    1190: mf7fb = mf7fb + 1
    1196: if (mf7fb + 1 != 0xff) goto L119e
    119a: mf7fb = 0xb
    119e: r6l = 0xb
  L119e:
    11a0: if (r6l != 0xa) goto L11ca
    11a8: if (S2.bit2 == 0) goto L11c6
    11b0: if (lock != 0x15) goto L11bc
    11b6: r6 = send(0x42ff)
    11ba: goto L11c4
  L11bc:
    11c0: r6 = send(0x4280)
  L11c4:
    11c4: goto L11ca
  L11c6:
    11c6: r6 = sub_1546(r6)
  L11ca:
    11ca: goto L11d2
  L11cc:
    11ce: mf7fb = 0x0
  L11d2:
    11d4: mf839 = 0x0
    11e0: P9DR = (P9DR & 0xf8) | L16
    11f2: return

// ==== 11f4 sub_11f4  callers: NONE
    1208: L16 = P9DR & 0x7
    1210: P9DR = (P9DR & 0xf8) | 0x1
    1216: if (P3DR.bit4 != 0) goto L1234
    121c: if (P3DR.bit5 == 0) goto L1234
    1224: mf7fc = mf7fc + 1
    122a: if (mf7fc + 1 != 0xff) goto L1232
    122e: mf7fc = 0xb
    1232: r6l = 0xb
  L1232:
    1232: goto L123a
  L1234:
    1236: mf7fc = 0x0
    123a: r6l = 0x0
  L123a:
    123c: if (r6l != 0xa) goto L1254
    1244: if (S2.bit2 == 0) goto L1250
    124a: r6 = send(0x43ff)
    124e: goto L1254
  L1250:
    1250: r6 = sub_1672(r6)
  L1254:
    1256: mf839 = 0x0
    1262: P9DR = (P9DR & 0xf8) | L16
    1274: return

// ==== 1276 sub_1276  callers: NONE
    128a: L16 = P9DR & 0x7
    1292: P9DR = (P9DR & 0xf8) | 0x2
    1298: if (P3DR.bit7 != 0) goto L12b0
    12a0: mf7fd = mf7fd + 1
    12a6: if (mf7fd + 1 != 0xff) goto L12ae
    12aa: mf7fd = 0xfe
    12ae: r6l = 0xfe
  L12ae:
    12ae: goto L12b6
  L12b0:
    12b2: mf7fd = 0x0
    12b6: r6l = 0x0
  L12b6:
    12b8: if (r6l == 0xa) goto L12be
    12ba: goto L13b4
  L12be:
    12c2: if (to_hv == 0) goto L12c8
    12c4: goto L13b4
  L12c8:
    12cc: if (to_lv == 0) goto L12d2
    12ce: goto L13b4
  L12d2:
    12d8: if (airlock_contact == 0x1) goto L12de
    12da: goto L13b4
  L12de:
    12e4: if (S2.bit1 != 0) goto L1338
    12e8: if (S2.bit3 != 0) goto L1338
    12ec: if (S2.bit4 != 0) goto L1338
    12f4: if (lock == 0x1) goto L1302
    12f8: lock = 0x1
    12fc: mf7f8 = 0x1
    1300: goto L131e
  L1302:
    1308: if (state_done != 0x1) goto L131e
    1310: if (state.bit0 != 0) goto L131e
    1314: lock = 0x2
    131a: mf7f8 = 0x0
  L131e:
    1320: mf815 = 0x1
    1326: mf829 = 0x0
    132a: mf82a = 0x0
    132e: mf82b = 0x0
    1332: timer_busy = 0x0
    1336: goto L13b4
  L1338:
    133c: if (mf825 == 0) goto L1342
    1340: if (mf825 != 0x1) goto L13b4
  L1342:
    1348: if (mf827 == 0x1) goto L136a
    134c: mf827 = 0x1
    1350: mf841 = 0x1
    135a: if (mf7fa != 0x2) goto L1362
    135e: mf7fa = 0x1
  L1362:
    1364: mf7f8 = 0x1
    1368: goto L139c
  L136a:
    1370: if (state_done != 0x1) goto L139c
    1378: if (mf819 != 0x1) goto L139c
    1380: if (state.bit0 != 0) goto L139c
    1388: if (mf81c.bit0 != 0) goto L139c
    138c: mf827 = 0x2
    1392: mf841 = 0x1
    1398: mf7f8 = 0x0
  L139c:
    139e: mf815 = 0x1
    13a4: mf829 = 0x0
    13a8: mf82a = 0x0
    13ac: mf82b = 0x0
    13b0: timer_busy = 0x0
  L13b4:
    13b6: mf839 = 0x0
    13c2: P9DR = (P9DR & 0xf8) | L16
    13d4: return

// ==== 13d6 sub_13d6  callers: NONE
    13ea: L16 = P9DR & 0x7
    13f2: P9DR = (P9DR & 0xf8) | 0x3
    13f8: if (P3DR.bit6 != 0) goto L1410

// ==== 1546 sub_1546  callers: 11c6 802c 806a

// ==== 1672 sub_1672  callers: 1250 808a 80cc

// ==== 1736 sub_1736  callers: 80f4 811c 8146
  L1800:
    1802: if (r6l != 0x2) goto L180a
    1806: lock = 0x0
  L180a:
    180c: timer_busy = 0x0
    1810: mf829 = 0x0
    1814: mf82a = 0x0
    1818: mf82b = 0x0
    181c: ticks_84f = 0x0
    1820: r6l = 0x0
    1820: goto L183c
  L1822:
    1828: if (L-1 != 0x1) goto L1834
    182e: r6 = send(0x4402)
    1832: goto L183c
  L1834:
    1838: r6 = send(0x4404)
  L183c:
    184a: return

// ==== 184c sub_184c  callers: 816c 8182
    1860: if (sys_on != 0x1) goto L18ca
    1866: if (mf814 != 0) goto L18ca
    186c: if (mf83f != 0) goto L18bc
    1872: if (mf825 != 0) goto L18ba
    187a: if (airlock_contact != 0x1) goto L18b2
    1884: if (state & 0x7 != 0x5) goto L18b2
    1888: lock = 0xb
    188e: mf7fa = 0x1
    1894: mf841 = 0x0
    1898: mf829 = 0x0
    189c: mf82a = 0x0
    18a0: mf82b = 0x0
    18a4: timer_busy = 0x0
    18ac: r6 = send(0x4504)
    18b0: goto L18ba
  L18b2:
    18b6: r6 = send(0x4502)
  L18ba:
    18ba: goto L18ca
  L18bc:
    18c0: if (mf825 != 0) goto L18ca
    18c6: r6 = send(0x4502)
  L18ca:
    18d8: return

// ==== 18da sub_18da  callers: 81a2 81b8
    18ee: if (sys_on != 0x1) goto L195e
    18f4: if (mf814 != 0) goto L195e
    18fa: if (mf83f != 0) goto L195e
    1902: if (mf825 == 0x1) goto L1908
    1906: if (mf825 != 0x2) goto L195e
  L1908:
    190e: if (airlock_contact != 0x1) goto L1956
    1912: mf825 = 0x3
    1918: mf7fa = 0x0
    191e: mf80e.w = 0x0
    1922: mf829 = 0x0
    1926: mf82a = 0x0
    192a: mf82b = 0x0
    192e: timer_busy = 0x0
    1938: if (stage_type != 0x1) goto L194c
    1940: if (flag_84d != 0x1) goto L194c
    1942: r6 = ht_off(flag_84d)
    1948: mf841 = 0x1
  L194c:
    1950: r6 = send(0x4604)
    1954: goto L195e
  L1956:
    195a: r6 = send(0x4602)
  L195e:
    196c: return

// ==== 196e sub_196e  callers: 0926 0932
    1980: if (mf7f6 == 0) goto L1988
    1984: mf7f7 = 0x0
  L1988:
    198c: if (mf7f7 == 0) goto L1994
    1990: mf7f6 = 0x0
  L1994:
    1998: if (S2_8 == 0) goto L199e
    199a: goto L1ace
  L199e:
    19a4: if (sys_on == 0x1) goto L19aa
    19a6: goto L1aac
  L19aa:
    19ae: if (mf7f6 != 0) goto L19b6
    19b0: P9DR.4 = 1
    19b4: goto L19de
    19b6: r6l = mf7f6
  L19b6:
    19b8: if (r6l != 0x1) goto L19c0
    19ba: P9DR.4 = 0
    19be: goto L19de
  L19c0:
    19c2: if (r6l != 0x2) goto L19de
    19cc: r6 = sub_0264(mf80a.w)
    19d2: if (r6l.bit0 != 0) goto L19da
    19d4: P9DR.4 = 0
    19d8: goto L19de
  L19da:
    19da: P9DR.4 = 1
  L19de:
    19e2: if (mf7f7 != 0) goto L19ea
    19e4: P9DR.3 = 1
    19e8: goto L1a12
    19ea: r6l = mf7f7
  L19ea:
    19ec: if (r6l != 0x1) goto L19f4
    19ee: P9DR.3 = 0
    19f2: goto L1a12
  L19f4:
    19f6: if (r6l != 0x2) goto L1a12
    1a00: r6 = sub_0264(mf80c.w)
    1a06: if (r6l.bit0 != 0) goto L1a0e
    1a08: P9DR.3 = 0
    1a0c: goto L1a12
  L1a0e:
    1a0e: P9DR.3 = 1
  L1a12:
    1a16: if (mf7f8 != 0) goto L1a1e
    1a18: P9DR.7 = 0
    1a1c: goto L1a44
    1a1e: r6l = mf7f8
  L1a1e:
    1a20: if (r6l != 0x1) goto L1a28
    1a22: P9DR.7 = 1
    1a26: goto L1a44
  L1a28:
    1a2a: if (r6l != 0x2) goto L1a44
    1a38: if (lo(mf803 /% 0x5).bit0 != 0) goto L1a40
    1a3a: P9DR.7 = 1
    1a3e: goto L1a44
  L1a40:
    1a40: P9DR.7 = 0
  L1a44:
    1a48: if (mf7f9 != 0) goto L1a50
    1a4a: P9DR.5 = 1
    1a4e: goto L1a76
    1a50: r6l = mf7f9
  L1a50:
    1a52: if (r6l != 0x1) goto L1a5a
    1a54: P9DR.5 = 0
    1a58: goto L1a76
  L1a5a:
    1a5c: if (r6l != 0x2) goto L1a76
    1a6a: if (lo(mf803 /% 0x5).bit0 != 0) goto L1a72
    1a6c: P9DR.5 = 0
    1a70: goto L1a76
  L1a72:
    1a72: P9DR.5 = 1
  L1a76:
    1a7a: if (mf7fa != 0) goto L1a82
    1a7c: P8DR.6 = 1
    1a80: goto L1aaa
    1a82: r6l = mf7fa
  L1a82:
    1a84: if (r6l != 0x1) goto L1a8c
    1a86: P8DR.6 = 0
    1a8a: goto L1aaa
  L1a8c:
    1a8e: if (r6l != 0x2) goto L1aaa
    1a98: r6 = sub_0264(mf80e.w)
    1a9e: if (r6l.bit0 != 0) goto L1aa6
    1aa0: P8DR.6 = 0
    1aa4: goto L1aaa
  L1aa6:
    1aa6: P8DR.6 = 1
  L1aaa:
    1aaa: goto L1acc
  L1aac:
    1ab8: if (lo(mf803 /% 0x5).bit0 != 0) goto L1ac4
    1aba: P9DR.4 = 1
    1abe: P9DR.3 = 1
    1ac2: goto L1acc
  L1ac4:
    1ac4: P9DR.4 = 0
    1ac8: P9DR.3 = 0
  L1acc:
    1acc: goto L1b46
  L1ace:
    1ada: if (lo(mf803 /% 0x5) != 0) goto L1aee
    1adc: P9DR.4 = 1
    1ae0: P9DR.3 = 1
    1ae4: P9DR.5 = 0
    1ae8: P8DR.6 = 1
    1aec: goto L1b46
    1aee: r5l = 0x5
  L1aee:
    1af8: if (lo(mf803 /% r5l) != 0x1) goto L1b0c
    1afa: P9DR.4 = 1
    1afe: P9DR.3 = 0
    1b02: P9DR.5 = 1
    1b06: P8DR.6 = 1
    1b0a: goto L1b46
  L1b0c:
    1b16: if (lo(mf803 /% r5l) != 0x2) goto L1b2a
    1b18: P9DR.4 = 0
    1b1c: P9DR.3 = 1
    1b20: P9DR.5 = 1
    1b24: P8DR.6 = 1
    1b28: goto L1b46
  L1b2a:
    1b34: if (lo(mf803 /% r5l) != 0x3) goto L1b46
    1b36: P9DR.4 = 1
    1b3a: P9DR.3 = 1
    1b3e: P9DR.5 = 1
    1b42: P8DR.6 = 0
  L1b46:
    1b54: return

// ==== 1b56 sub_1b56  callers: 0828
    1b68: L16 = 0x0
    1b6c: mf80c.w = 0x0
    1b76: if (state == 0x7) goto L1b7c
    1b7a: if (state != 0x17) goto L1b80
  L1b7c:
    1b7e: L16 = 0x1
  L1b80:
    1b86: if (dp_ready == 0x1) goto L1b8c
    1b88: goto L1d1e
  L1b8c:
    1b8e: mf804.w = 0x0
    1b92: mf806.w = 0x0
    1b9c: if (state_done == 0x1) goto L1ba2
    1b9e: goto L1cfe
  L1ba2:
    1ba8: if (state != 0x1) goto L1bb2
    1bac: L16 = 0x1
    1bae: goto L1cb0
    1bb2: r6l = 0x1
  L1bb2:
    1bb4: if (r6l != 0x3) goto L1bcc
    1bbc: if (vacuum <u 0x1) goto L1bcc
    1bc0: L16 = 0x1
    1bc4: mf808.w = 0x0
    1bc8: goto L1cb0
  L1bcc:
    1bd2: if (state == 0x5) goto L1bd8
    1bd4: goto L1cb0
  L1bd8:
    1bde: if (vacuum == 0x2) goto L1be4
    1be0: goto L1cb0
  L1be4:
    1bea: if (ht_flag != 0x1) goto L1bf0
    1bec: goto L1cb0
  L1bf0:
    1bf4: if (lock == 0) goto L1bfa
    1bf6: goto L1cb0
  L1bfa:
    1bfe: if (flag_84d == 0) goto L1c0c

// ==== 1e1a sub_1e1a  callers: 082e

// ==== 1f26 sub_1f26  callers: 0846
  L2000:
    2004: if (mf80c.w == 0) goto L200c
    2008: mf7f7 = 0x2
  L200c:
    2012: if (step_go != 0x1) goto L208e
    2020: r5 = 0x2032
  L2020:
    2024: if (*(r5) == r6l) goto L202c
    2028: if (r4l + 0xfe != 0) goto L2020
    202a: goto L208c
  L202c:
    2030: switch jmp via table h203a -> L1718
  L2050:
    2050: r6 = sub_2cd2(r6)
    2054: goto L208e
  L2056:
    2056: r6 = sub_2e96(r6)
    205a: goto L208e
  L205c:
    205c: r6 = sub_3068(r6)
    2060: goto L208e
  L2062:
    2062: r6 = sub_3280(r6)
    2066: goto L208e
  L2068:
    2068: r6 = sub_35a6(r6)
    206c: goto L208e
  L206e:
    206e: r6 = sub_38d4(r6)
    2072: goto L208e
  L2074:
    2074: r6 = sub_3b5a(r6)
    2078: goto L208e
  L207a:
    207a: r6 = sub_3e3c(r6)
    207e: goto L208e
  L2080:
    2080: r6 = sub_40b6(r6)
    2084: goto L208e
  L2086:
    2086: r6 = sub_437c(r6)
    208a: goto L208e
  L208c:
    208c: goto L208e
  L208e:
    209c: return

// ==== 209e sub_209e  callers: 083c
    20ac: r6 = ht_off(r6)
    20b6: if (state.bit0 == 0) goto L20d2
    20ba: state = state + 1
    20c0: step = 0x1
    20c6: state_done = 0x0
    20cc: step_go = 0x1
    20d0: goto L20f4
  L20d2:
    20d6: if (state_done != 0) goto L20f4
    20dc: if (step_go != 0) goto L20f4
    20e2: if (timer_busy != 0) goto L20f4
    20ea: step = step + 1
    20f0: step_go = 0x1
  L20f4:
    20fa: if (state & 0x7 != 0) goto L2104
    20fe: mf7f7 = 0x1
    2102: goto L210a
  L2104:
    2106: mf7f6 = 0x1
  L210a:
    2110: if (step_go != 0x1) goto L2148
    2118: if (state != 0x2) goto L2120
    211a: r6 = sub_2e96({r6h:state})
    211e: goto L2148
  L2120:
    2122: if (r6l != 0x4) goto L212a
    2124: r6 = sub_3280(r6)
    2128: goto L2148
  L212a:
    212c: if (r6l != 0x6) goto L2134
    212e: r6 = sub_38d4(r6)
    2132: goto L2148
  L2134:
    2136: if (r6l != 0x8) goto L213e
    2138: r6 = sub_3e3c(r6)
    213c: goto L2148
  L213e:
    2140: if (r6l != 0x18) goto L2146
    2142: r6 = sub_437c(r6)
  L2146:
    2146: goto L2148
  L2148:
    2156: return

// ==== 2158 sub_2158  callers: 085a
    216c: if (state != 0x1) goto L2186
    2170: state = 0x2
    2176: step = 0x1
    217c: state_done = 0x0
    2182: step_go = 0x1
  L2186:
    218c: if (state != 0x2) goto L21da
    2192: if (state_done != 0) goto L21b2
    2198: if (step_go != 0) goto L21b0
    219e: if (timer_busy != 0) goto L21b0
    21a6: step = step + 1
    21ac: step_go = 0x1
  L21b0:
    21b0: goto L21d8
  L21b2:
    21b6: if (vacuum != 0) goto L21c0
    21ba: state = 0x3
    21be: goto L21c6
  L21c0:
    21c2: state = 0x5
  L21c6:
    21c8: step = 0x1
    21ce: state_done = 0x0
    21d4: step_go = 0x1
  L21d8:
    21d8: goto L220c
  L21da:
    21dc: if (r6l == 0x3) goto L21e2
    21e0: if (r6l != 0x5) goto L220c
  L21e2:
    21e6: if (state_done != 0) goto L2206
    21ec: if (step_go != 0) goto L2204
    21f2: if (timer_busy != 0) goto L2204
    21fa: step = step + 1
    2200: step_go = 0x1
  L2204:
    2204: goto L220c
  L2206:
    2208: lock = 0x0
  L220c:
    2212: if (step_go != 0x1) goto L2238
    221a: if (state != 0x2) goto L2222
    221c: r6 = sub_2e96({r6h:state})
    2220: goto L2238
  L2222:
    2224: if (r6l != 0x3) goto L222c
    2226: r6 = sub_3068(r6)
    222a: goto L2238
  L222c:
    222e: if (r6l != 0x5) goto L2236
    2230: r6 = sub_35a6(r6)
    2234: goto L2238
  L2236:
    2236: goto L2238
  L2238:
    2246: return

// ==== 2248 sub_2248  callers: 0850
    2256: r6 = ht_off(r6)
    225a: r6 = sub_8d3c(r6)
    2260: mf808.w = 0x0
    2264: mf80a.w = 0x0
    226e: if (state == 0x1) goto L22da
    2272: if (state == 0x3) goto L2278
    2276: if (state != 0x5) goto L2296
    2278: r6h = 0x0
    2278: r6l = state
  L2278:
    227a: state = r6l + 1
    2280: step = 0x1
    2286: state_done = 0x0
    228c: step_go = 0x1
    2290: mf815 = 0x1
    2294: goto L22d8
    2296: r6l = 0x1
  L2296:
    2298: if (r6l == 0x4) goto L229e
    229c: if (r6l != 0x6) goto L22d8
  L229e:
    22a2: if (state_done != 0) goto L22c2
    22a8: if (step_go != 0) goto L22c0
    22ae: if (timer_busy != 0) goto L22c0
    22b6: step = step + 1
    22bc: step_go = 0x1
  L22c0:
    22c0: goto L22d8
  L22c2:
    22c4: state = 0x1
    22c8: step = 0x1
    22ce: state_done = 0x0
    22d4: step_go = 0x1
  L22d8:
    22d8: goto L22fc
  L22da:
    22de: if (state_done != 0) goto L22fc
    22e4: if (step_go != 0) goto L22fc
    22ea: if (timer_busy != 0) goto L22fc
    22f2: step = step + 1
    22f8: step_go = 0x1
  L22fc:
    2302: if (step_go != 0x1) goto L2328
    230a: if (state != 0x1) goto L2312
    230c: r6 = sub_2cd2({r6h:state})
    2310: goto L2328
  L2312:
    2314: if (r6l != 0x4) goto L231c
    2316: r6 = sub_3280(r6)
    231a: goto L2328
  L231c:
    231e: if (r6l != 0x6) goto L2326
    2320: r6 = sub_38d4(r6)
    2324: goto L2328
  L2326:
    2326: goto L2328
  L2328:
    2336: return

// ==== 2338 sub_2338  callers: 08b0
    2346: r6 = ht_off(r6)
    2350: if (state.bit0 == 0) goto L237c
    2354: state = state + 1
    235a: step = 0x1
    2360: state_done = 0x0
    2366: step_go = 0x1
    2370: if (mf7f6 != 0x2) goto L2378
    2374: mf7f6 = 0x1
  L2378:
    2378: goto L240a
  L237c:
    2380: if (state_done != 0) goto L23a0
    2386: if (step_go != 0) goto L239e
    238c: if (timer_busy != 0) goto L239e
    2394: step = step + 1
    239a: step_go = 0x1
  L239e:
    239e: goto L240a
  L23a0:
    23a2: to_hv = 0x0
    23a6: lv_mode = 0x0
    23b0: state = state + 0xf7
    23b6: if (state + 0xf7 != 0x5) goto L23be
    23ba: state = 0x3
    23be: r6l = 0x3
  L23be:
    23c0: if (r6l != 0x17) goto L23d0
    23c8: if (mf850 != 0x1) goto L23d0
    23cc: state = 0x7
  L23d0:
    23d6: if (state != 0x3) goto L23de
    23da: mf7f6 = 0x2
  L23de:
    23e0: step = 0x1
    23e6: state_done = 0x0
    23ec: step_go = 0x1
    23f2: mf829 = 0x0
    23f6: mf82a = 0x0
    23fa: mf82b = 0x0

// ==== 245a sub_245a  callers: 0878

// ==== 269a sub_269a  callers: 087e

// ==== 27aa sub_27aa  callers: 0896
  L2800:
    2802: if (0x16 != 0) goto L281a
    2808: if (timer_busy != 0) goto L281a
    2810: step = step + 1
    2816: step_go = 0x1
  L281a:
    281a: goto L2848
  L281c:
    2822: if (state_done != 0x1) goto L282c
    2826: lock = 0x0
    282a: goto L2848
  L282c:
    2830: if (step_go != 0) goto L2848
    2836: if (timer_busy != 0) goto L2848
    283e: step = step + 1
    2844: step_go = 0x1
  L2848:
    2850: if (state & 0x7 == 0x3) goto L285c
    285a: if (state & 0x7 != 0x5) goto L286a
  L285c:
    2860: if (mf825 != 0) goto L286a
    2864: mf7f6 = 0x2
    2868: goto L2880
  L286a:
    2872: if (state & 0x7 != 0x7) goto L2880
    2878: if (mf80c.w == 0) goto L2880
    287c: mf7f7 = 0x2
  L2880:
    2886: if (step_go != 0x1) goto L2902
    2894: r5 = 0x28a6
  L2894:
    2898: if (*(r5) == r6l) goto L28a0
    289c: if (r4l + 0xfe != 0) goto L2894
    289e: goto L2900
  L28a0:
    28a4: switch jmp via table h28ae -> L1f20
  L28c4:
    28c4: r6 = sub_4692(r6)
    28c8: goto L2902
  L28ca:
    28ca: r6 = sub_474a(r6)
    28ce: goto L2902
  L28d0:
    28d0: r6 = sub_4802(r6)
    28d4: goto L2902
  L28d6:
    28d6: r6 = sub_490e(r6)
    28da: goto L2902
  L28dc:
    28dc: r6 = sub_4a1a(r6)
    28e0: goto L2902
  L28e2:
    28e2: r6 = sub_4bf8(r6)
    28e6: goto L2902
  L28e8:
    28e8: r6 = sub_4d54(r6)
    28ec: goto L2902
  L28ee:
    28ee: r6 = sub_4f0c(r6)
    28f2: goto L2902
  L28f4:
    28f4: r6 = sub_5068(r6)
    28f8: goto L2902
  L28fa:
    28fa: r6 = sub_532e(r6)
    28fe: goto L2902
  L2900:
    2900: goto L2902
  L2902:
    2910: return

// ==== 2912 sub_2912  callers: 088c
    2920: r6 = ht_off(r6)
    292a: if (state.bit0 == 0) goto L2946
    292e: state = state + 1
    2934: step = 0x1
    293a: state_done = 0x0
    2940: step_go = 0x1
    2944: goto L2968
  L2946:
    294a: if (state_done != 0) goto L2968
    2950: if (step_go != 0) goto L2968
    2956: if (timer_busy != 0) goto L2968
    295e: step = step + 1
    2964: step_go = 0x1
  L2968:
    296e: if (state & 0x7 != 0) goto L2978
    2972: mf7f7 = 0x1
    2976: goto L297e
  L2978:
    297a: mf7f6 = 0x1
  L297e:
    2984: if (step_go != 0x1) goto L29be
    298c: if (state != 0xa) goto L2994
    298e: r6 = sub_474a({r6h:state})
    2992: goto L29be
  L2994:
    2996: if (r6l != 0xc) goto L299e
    2998: r6 = sub_490e(r6)
    299c: goto L29be
  L299e:
    29a0: if (r6l != 0xe) goto L29a8
    29a2: r6 = sub_4bf8(r6)
    29a6: goto L29be
  L29a8:
    29aa: if (r6l != 0x10) goto L29b2
    29ac: r6 = sub_4f0c(r6)
    29b0: goto L29be
  L29b2:
    29b4: if (r6l != 0x20) goto L29bc
    29b6: r6 = sub_532e(r6)
    29ba: goto L29be
  L29bc:
    29bc: goto L29be
  L29be:
    29cc: return

// ==== 29ce sub_29ce  callers: 08aa
    29e2: if (state != 0x9) goto L29fc
    29e6: state = 0xa
    29ec: step = 0x1
    29f2: state_done = 0x0
    29f8: step_go = 0x1
  L29fc:
    2a02: if (state != 0xa) goto L2a50
    2a08: if (state_done != 0) goto L2a28
    2a0e: if (step_go != 0) goto L2a26
    2a14: if (timer_busy != 0) goto L2a26
    2a1c: step = step + 1
    2a22: step_go = 0x1
  L2a26:
    2a26: goto L2a4e
  L2a28:
    2a2c: if (vacuum != 0) goto L2a36
    2a30: state = 0xb
    2a34: goto L2a3c
  L2a36:
    2a38: state = 0xd
  L2a3c:
    2a3e: step = 0x1
    2a44: state_done = 0x0
    2a4a: step_go = 0x1
  L2a4e:
    2a4e: goto L2a82
  L2a50:
    2a52: if (r6l == 0xb) goto L2a58
    2a56: if (r6l != 0xd) goto L2a82
  L2a58:
    2a5c: if (state_done != 0) goto L2a7c
    2a62: if (step_go != 0) goto L2a7a
    2a68: if (timer_busy != 0) goto L2a7a
    2a70: step = step + 1
    2a76: step_go = 0x1
  L2a7a:
    2a7a: goto L2a82
  L2a7c:
    2a7e: lock = 0x0
  L2a82:
    2a88: if (step_go != 0x1) goto L2aae
    2a90: if (state != 0xa) goto L2a98
    2a92: r6 = sub_474a({r6h:state})
    2a96: goto L2aae
  L2a98:
    2a9a: if (r6l != 0xb) goto L2aa2
    2a9c: r6 = sub_4802(r6)
    2aa0: goto L2aae
  L2aa2:
    2aa4: if (r6l != 0xd) goto L2aac
    2aa6: r6 = sub_4a1a(r6)
    2aaa: goto L2aae
  L2aac:
    2aac: goto L2aae
  L2aae:
    2abc: return

// ==== 2abe sub_2abe  callers: 08a0
    2acc: r6 = ht_off(r6)
    2ad0: r6 = sub_8d3c(r6)
    2ad6: mf808.w = 0x0
    2ada: mf80a.w = 0x0
    2ae4: if (state == 0x9) goto L2b50
    2ae8: if (state == 0xb) goto L2aee
    2aec: if (state != 0xd) goto L2b0c
    2aee: r6h = 0x0
    2aee: r6l = state
  L2aee:
    2af0: state = r6l + 1
    2af6: step = 0x1
    2afc: state_done = 0x0
    2b02: step_go = 0x1
    2b06: mf815 = 0x1
    2b0a: goto L2b4e
    2b0c: r6l = 0x1
  L2b0c:
    2b0e: if (r6l == 0xc) goto L2b14
    2b12: if (r6l != 0xe) goto L2b4e
  L2b14:
    2b18: if (state_done != 0) goto L2b38
    2b1e: if (step_go != 0) goto L2b36
    2b24: if (timer_busy != 0) goto L2b36
    2b2c: step = step + 1
    2b32: step_go = 0x1
  L2b36:
    2b36: goto L2b4e
  L2b38:
    2b3a: state = 0x1
    2b3e: step = 0x1
    2b44: state_done = 0x0
    2b4a: step_go = 0x1
  L2b4e:
    2b4e: goto L2b72
  L2b50:
    2b54: if (state_done != 0) goto L2b72
    2b5a: if (step_go != 0) goto L2b72
    2b60: if (timer_busy != 0) goto L2b72
    2b68: step = step + 1
    2b6e: step_go = 0x1
  L2b72:
    2b78: if (step_go != 0x1) goto L2b9e
    2b80: if (state != 0x9) goto L2b88
    2b82: r6 = sub_4692({r6h:state})
    2b86: goto L2b9e
  L2b88:
    2b8a: if (r6l != 0xc) goto L2b92
    2b8c: r6 = sub_490e(r6)
    2b90: goto L2b9e
  L2b92:
    2b94: if (r6l != 0xe) goto L2b9c
    2b96: r6 = sub_4bf8(r6)
    2b9a: goto L2b9e
  L2b9c:
    2b9c: goto L2b9e
  L2b9e:
    2bac: return

// ==== 2bae sub_2bae  callers: 0860
    2bbc: r6 = ht_off(r6)
    2bc6: if (state.bit0 == 0) goto L2bf2
    2bca: state = state + 1
    2bd0: step = 0x1
    2bd6: state_done = 0x0
    2bdc: step_go = 0x1
    2be6: if (mf7f6 != 0x2) goto L2bee
    2bea: mf7f6 = 0x1
  L2bee:
    2bee: goto L2c82
  L2bf2:
    2bf6: if (state_done != 0) goto L2c16
    2bfc: if (step_go != 0) goto L2c14

// ==== 2cd2 sub_2cd2  callers: 2050 230c

// ==== 2e96 sub_2e96  callers: 2056 211a 221c
  L3000:
    3000: V1 off   [P1DR.0 = 1]
    3014: r6 = start_timer_10ms(0x6110)
    301e: timer_busy = 0x1
    3022: goto L3058
    3024: r6l = 0x1
  L3024:
    3026: if (r6l != 0x5) goto L3048
    3038: r6 = start_timer_10ms(0x8a78)
    3042: timer_busy = 0x1
    3046: goto L3058
    3048: r6l = 0x1
  L3048:
    304a: if (r6l <u 0x6) goto L3058
    304e: state_done = 0x1
    3054: step_go = 0x0
  L3058:
    3066: return

// ==== 3068 sub_3068  callers: 205c 2226
    307c: if (S2.bit0 == 0) goto L3082
    307e: goto L313e
  L3082:
    3086: if (timer_busy == 0) goto L308c
    3088: goto L313a
  L308c:
    3092: if (step != 0x1) goto L30b6
    30a4: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    30ae: timer_busy = 0x1
    30b2: goto L313a
    30b6: r6l = 0x1
  L30b6:
    30b8: if (r6l != 0x2) goto L30de
    30ba: V2 ON   [P1DR.1 = 0]
    30ce: r6 = start_timer_10ms(0x62f6, 0xa, 0x1)
    30d8: timer_busy = 0x1
    30dc: goto L313a
    30de: r6l = 0x1
  L30de:
    30e0: if (r6l != 0x3) goto L3106
    30e2: V3 ON   [P1DR.2 = 0]
    30f6: r6 = start_timer_10ms(0x6414, 0xa, 0x1)
    3100: timer_busy = 0x1
    3104: goto L313a
    3106: r6l = 0x1
  L3106:
    3108: if (r6l != 0x4) goto L312a
    311a: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    3124: timer_busy = 0x1
    3128: goto L313a
    312a: r6l = 0x1
  L312a:
    312c: if (r6l <u 0x5) goto L313a
    3130: state_done = 0x1
    3136: step_go = 0x0
  L313a:
    313a: goto L3270
  L313e:
    3142: if (timer_busy == 0) goto L3148
    3144: goto L3270
  L3148:
    314e: if (step != 0x1) goto L3172
    3160: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    316a: timer_busy = 0x1
    316e: goto L3270
    3172: r6l = 0x1
  L3172:
    3174: if (r6l != 0x2) goto L319c
    3176: VV4 ON   [P2DR.3 = 0]
    318a: r6 = start_timer_10ms(0x6d1c, 0xa, 0x1)
    3194: timer_busy = 0x1
    3198: goto L3270
    319c: r6l = 0x1
  L319c:
    319e: if (r6l != 0x3) goto L31c2
    31b0: r6 = start_timer_10ms(0x697c, 0x32, 0x1)
    31ba: timer_busy = 0x1
    31be: goto L3270
    31c2: r6l = 0x1
  L31c2:
    31c4: if (r6l != 0x4) goto L31ec
    31c6: V2 ON   [P1DR.1 = 0]
    31da: r6 = start_timer_10ms(0x62f6, 0xa, 0x1)
    31e4: timer_busy = 0x1
    31e8: goto L3270
    31ec: r6l = 0x1
  L31ec:
    31ee: if (r6l != 0x5) goto L3214
    31f0: V3 ON   [P1DR.2 = 0]
    3204: r6 = start_timer_10ms(0x6414, 0xa, 0x1)
    320e: timer_busy = 0x1
    3212: goto L3270
    3214: r6l = 0x1
  L3214:
    3216: if (r6l != 0x6) goto L323c
    3218: VV3 ON   [P2DR.2 = 0]
    322c: r6 = start_timer_10ms(0x6c04, 0xa, 0x1)
    3236: timer_busy = 0x1
    323a: goto L3270
    323c: r6l = 0x1
  L323c:
    323e: if (r6l != 0x7) goto L3260
    3250: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    325a: timer_busy = 0x1
    325e: goto L3270
    3260: r6l = 0x1
  L3260:
    3262: if (r6l <u 0x8) goto L3270
    3266: state_done = 0x1
    326c: step_go = 0x0
  L3270:
    327e: return

// ==== 3280 sub_3280  callers: 2062 2124 2316
    3294: if (S2.bit0 == 0) goto L329a
    3296: goto L3356
  L329a:
    329e: if (timer_busy == 0) goto L32a4
    32a0: goto L3352
  L32a4:
    32aa: if (step != 0x1) goto L32ce
    32bc: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    32c6: timer_busy = 0x1
    32ca: goto L3352
    32ce: r6l = 0x1
  L32ce:
    32d0: if (r6l != 0x2) goto L32f6
    32d2: V3 off   [P1DR.2 = 1]
    32e6: r6 = start_timer_10ms(0x6388, 0xa, 0x1)
    32f0: timer_busy = 0x1
    32f4: goto L3352
    32f6: r6l = 0x1
  L32f6:
    32f8: if (r6l != 0x3) goto L331e
    32fa: V2 off   [P1DR.1 = 1]
    330e: r6 = start_timer_10ms(0x626a, 0xa, 0x1)
    3318: timer_busy = 0x1
    331c: goto L3352
    331e: r6l = 0x1
  L331e:
    3320: if (r6l != 0x4) goto L3342
    3332: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    333c: timer_busy = 0x1
    3340: goto L3352
    3342: r6l = 0x1
  L3342:
    3344: if (r6l <u 0x5) goto L3352
    3348: state_done = 0x1
    334e: step_go = 0x0
  L3352:
    3352: goto L3596
  L3356:
    335a: if (lock == 0) goto L3360
    335c: goto L3450
  L3360:
    3364: if (to_lv == 0) goto L336a
    3366: goto L3450
  L336a:
    336e: if (timer_busy == 0) goto L3374
    3370: goto L344c
  L3374:
    337a: if (step != 0x1) goto L339e
    338c: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    3396: timer_busy = 0x1
    339a: goto L344c
    339e: r6l = 0x1
  L339e:
    33a0: if (r6l != 0x2) goto L33c8
    33a2: VV3 off   [P2DR.2 = 1]
    33b6: r6 = start_timer_10ms(0x6b72, 0xa, 0x1)
    33c0: timer_busy = 0x1
    33c4: goto L344c
    33c8: r6l = 0x1
  L33c8:
    33ca: if (r6l != 0x3) goto L33f0
    33cc: V3 off   [P1DR.2 = 1]
    33e0: r6 = start_timer_10ms(0x6388, 0xa, 0x1)
    33ea: timer_busy = 0x1
    33ee: goto L344c
    33f0: r6l = 0x1
  L33f0:
    33f2: if (r6l != 0x4) goto L3418
    33f4: V2 off   [P1DR.1 = 1]

// ==== 35a6 sub_35a6  callers: 2068 2230
  L3802:
    3808: r6 = start_timer_10ms(0x67ee)
    3812: timer_busy = 0x1
    3816: goto L38c4
    381a: r6l = 0x1
  L381a:
    381c: if (r6l != 0x7) goto L3840
    382e: r6 = start_timer_10ms(0x6548)
    3838: timer_busy = 0x1
    383c: goto L38c4
    3840: r6l = 0x1
  L3840:
    3842: if (r6l != 0x8) goto L3890
    384a: if (mf829 >=u 0x8) goto L386c
    385c: r6 = start_timer_10ms(0x89ee)
    3866: timer_busy = 0x1
    386a: goto L388e
  L386c:
    386c: V1 ON   [P1DR.0 = 0]
    3880: r6 = start_timer_10ms(0x61ba)
    388a: timer_busy = 0x1
  L388e:
    388e: goto L38c4
  L3890:
    3892: if (r6l != 0x9) goto L38b4
    38a4: r6 = start_timer_10ms(0x8a78)
    38ae: timer_busy = 0x1
    38b2: goto L38c4
    38b4: r6l = 0x1
  L38b4:
    38b6: if (r6l <u 0xa) goto L38c4
    38ba: state_done = 0x1
    38c0: step_go = 0x0
  L38c4:
    38d2: return

// ==== 38d4 sub_38d4  callers: 206e 212e 2320
    38e6: L16 = 0x0
    38ee: if (lock == 0x1) goto L38f4
    38f2: if (lock != 0xb) goto L38f8
  L38f4:
    38f6: L16 = 0x1
  L38f8:
    38fe: if (S2.bit0 == 0) goto L391a
    3902: if (S2.bit0 != 0) goto L3908
    3904: goto L39fc
  L3908:
    390a: if (L16 == 0) goto L3910
    390c: goto L39fc
  L3910:
    3914: if (to_lv == 0) goto L391a
    3916: goto L39fc
  L391a:
    391e: if (timer_busy == 0) goto L3924
    3920: goto L39f8
  L3924:
    392a: if (step != 0x1) goto L394e
    393c: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    3946: timer_busy = 0x1
    394a: goto L39f8
    394e: r6l = 0x1
  L394e:
    3950: if (r6l != 0x2) goto L3978
    3952: V7 off   [P1DR.4 = 1]
    3966: r6 = start_timer_10ms(0x6762, 0xa, 0x1)
    3970: timer_busy = 0x1
    3974: goto L39f8
    3978: r6l = 0x1
  L3978:
    397a: if (r6l != 0x3) goto L399c
    398c: r6 = start_timer_10ms(0x64a0, 0x32, 0x1)
    3996: timer_busy = 0x1
    399a: goto L39f8
    399c: r6l = 0x1
  L399c:
    399e: if (r6l != 0x4) goto L39c4
    39a0: V1 off   [P1DR.0 = 1]
    39b4: r6 = start_timer_10ms(0x6110, 0xa, 0x1)
    39be: timer_busy = 0x1
    39c2: goto L39f8
    39c4: r6l = 0x1
  L39c4:
    39c6: if (r6l != 0x5) goto L39e8
    39d8: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    39e2: timer_busy = 0x1
    39e6: goto L39f8
    39e8: r6l = 0x1
  L39e8:
    39ea: if (r6l <u 0x6) goto L39f8
    39ee: state_done = 0x1
    39f4: step_go = 0x0
  L39f8:
    39f8: goto L3b48
  L39fc:
    3a02: if (S2.bit0 != 0) goto L3a08
    3a04: goto L3b48
  L3a08:
    3a0c: if (L16 == 0x1) goto L3a1a
    3a14: if (to_lv == 0x1) goto L3a1a
    3a16: goto L3b48
  L3a1a:
    3a1e: if (timer_busy == 0) goto L3a24
    3a20: goto L3b48
  L3a24:
    3a2a: if (step != 0x1) goto L3a4e
    3a3c: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    3a46: timer_busy = 0x1
    3a4a: goto L3b48
    3a4e: r6l = 0x1
  L3a4e:
    3a50: if (r6l != 0x2) goto L3a78
    3a52: VV4 off   [P2DR.3 = 1]
    3a66: r6 = start_timer_10ms(0x6c90, 0xa, 0x1)
    3a70: timer_busy = 0x1
    3a74: goto L3b48
    3a78: r6l = 0x1
  L3a78:
    3a7a: if (r6l != 0x3) goto L3a9e
    3a8c: r6 = start_timer_10ms(0x68d4, 0x32, 0x1)
    3a96: timer_busy = 0x1
    3a9a: goto L3b48
    3a9e: r6l = 0x1
  L3a9e:
    3aa0: if (r6l != 0x4) goto L3ac8
    3aa2: V7 off   [P1DR.4 = 1]
    3ab6: r6 = start_timer_10ms(0x6762, 0xa, 0x1)
    3ac0: timer_busy = 0x1
    3ac4: goto L3b48
    3ac8: r6l = 0x1
  L3ac8:
    3aca: if (r6l != 0x5) goto L3aec
    3adc: r6 = start_timer_10ms(0x64a0, 0x32, 0x1)
    3ae6: timer_busy = 0x1
    3aea: goto L3b48
    3aec: r6l = 0x1
  L3aec:
    3aee: if (r6l != 0x6) goto L3b14
    3af0: V1 off   [P1DR.0 = 1]
    3b04: r6 = start_timer_10ms(0x6110, 0xa, 0x1)
    3b0e: timer_busy = 0x1
    3b12: goto L3b48
    3b14: r6l = 0x1
  L3b14:
    3b16: if (r6l != 0x7) goto L3b38
    3b28: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    3b32: timer_busy = 0x1
    3b36: goto L3b48
    3b38: r6l = 0x1
  L3b38:
    3b3a: if (r6l <u 0x8) goto L3b48
    3b3e: state_done = 0x1
    3b44: step_go = 0x0
  L3b48:
    3b58: return

// ==== 3b5a sub_3b5a  callers: 2074
    3b6e: if (S2.bit0 == 0) goto L3b74
    3b70: goto L3c8e
  L3b74:
    3b78: if (timer_busy == 0) goto L3b7e
    3b7a: goto L3c8a
  L3b7e:
    3b84: if (step != 0x1) goto L3ba8
    3b96: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    3ba0: timer_busy = 0x1
    3ba4: goto L3c8a
    3ba8: r6l = 0x1
  L3ba8:
    3baa: if (r6l != 0x2) goto L3bd2
    3bac: V2 ON   [P1DR.1 = 0]
    3bc0: r6 = start_timer_10ms(0x62f6, 0xa, 0x1)
    3bca: timer_busy = 0x1
    3bce: goto L3c8a
    3bd2: r6l = 0x1
  L3bd2:
    3bd4: if (r6l != 0x3) goto L3bfc
    3bd6: V6 ON   [P1DR.3 = 0]
    3bea: r6 = start_timer_10ms(0x66d6, 0xa, 0x1)
    3bf4: timer_busy = 0x1
    3bf8: goto L3c8a
    3bfc: r6l = 0x1
  L3bfc:
    3bfe: if (r6l != 0x4) goto L3c52

// ==== 3e3c sub_3e3c  callers: 207a 2138
  L4000:
    4010: r6 = start_timer_10ms(0x664a)
    401a: timer_busy = 0x1
    401e: goto L40a6
    4022: r6l = 0x1
  L4022:
    4024: if (r6l != 0x5) goto L404a
    4026: V2 off   [P1DR.1 = 1]
    403a: r6 = start_timer_10ms(0x626a)
    4044: timer_busy = 0x1
    4048: goto L40a6
    404a: r6l = 0x1
  L404a:
    404c: if (r6l != 0x6) goto L4072
    404e: V1 off   [P1DR.0 = 1]
    4062: r6 = start_timer_10ms(0x6110)
    406c: timer_busy = 0x1
    4070: goto L40a6
    4072: r6l = 0x1
  L4072:
    4074: if (r6l != 0x7) goto L4096
    4086: r6 = start_timer_10ms(0x8a78)
    4090: timer_busy = 0x1
    4094: goto L40a6
    4096: r6l = 0x1
  L4096:
    4098: if (r6l <u 0x8) goto L40a6
    409c: state_done = 0x1
    40a2: step_go = 0x0
  L40a6:
    40b4: return

// ==== 40b6 sub_40b6  callers: 2080
    40c8: if (timer_busy == 0) goto L40ce
    40ca: goto L436c
  L40ce:
    40d4: if (step != 0x1) goto L40f8
    40e6: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    40f0: timer_busy = 0x1
    40f4: goto L436c
    40f8: r6l = 0x1
  L40f8:
    40fa: if (r6l != 0x2) goto L4122
    40fc: VV4 ON   [P2DR.3 = 0]
    4110: r6 = start_timer_10ms(0x6d1c, 0xa, 0x1)
    411a: timer_busy = 0x1
    411e: goto L436c
    4122: r6l = 0x1
  L4122:
    4124: if (r6l != 0x3) goto L4148
    4136: r6 = start_timer_10ms(0x697c, 0x32, 0x1)
    4140: timer_busy = 0x1
    4144: goto L436c
    4148: r6l = 0x1
  L4148:
    414a: if (r6l != 0x4) goto L41b0
    4152: if (mf83c != 0x1) goto L4184
    415a: if (mf82a >=u 0x8) goto L417c
    416c: r6 = start_timer_10ms(0x8a1c, 0x64, 0x1)
    4176: timer_busy = 0x1
    417a: goto L4182
  L417c:
    417e: mf83c = 0x0
  L4182:
    4182: goto L41ac
  L4184:
    4186: mf7f7 = 0x2
    418a: V2 ON   [P1DR.1 = 0]
    419e: r6 = start_timer_10ms(0x62f6, 0xa, 0x1)
    41a8: timer_busy = 0x1
  L41ac:
    41ac: goto L436c
  L41b0:
    41b2: if (r6l != 0x5) goto L41da
    41b4: VV3 ON   [P2DR.2 = 0]
    41c8: r6 = start_timer_10ms(0x6c04, 0xa, 0x1)
    41d2: timer_busy = 0x1
    41d6: goto L436c
    41da: r6l = 0x1
  L41da:
    41dc: if (r6l != 0x6) goto L420c
    41e2: r6 = send(0x4311)
    41e6: VV2 ON   [P2DR.1 = 0]
    41fa: r6 = start_timer_10ms(0x6ac6, 0xa, 0x1)
    4204: timer_busy = 0x1
    4208: goto L436c
    420c: r6l = 0x1
  L420c:
    420e: if (r6l != 0x7) goto L425e
    4216: if (mf829 >=u 0x5) goto L4238
    4228: r6 = start_timer_10ms(0x89ee, 0x64, 0x1)
    4232: timer_busy = 0x1
    4236: goto L425a
  L4238:
    4238: V1 ON   [P1DR.0 = 0]
    424c: r6 = start_timer_10ms(0x61ba, 0xa, 0x1)
    4256: timer_busy = 0x1
  L425a:
    425a: goto L436c
  L425e:
    4260: if (r6l != 0x8) goto L42b4
    4268: if (ticks_84f >=u 0xf) goto L428a
    427a: r6 = start_timer_10ms(0x8ad0, 0x64, 0x1)
    4284: timer_busy = 0x1
    4288: goto L42b0
  L428a:
    428a: VV3 off   [P2DR.2 = 1]
    429e: r6 = start_timer_10ms(0x6b72, 0xa, 0x1)
    42a8: timer_busy = 0x1
    42ac: mf850 = 0x1
  L42b0:
    42b0: goto L436c
  L42b4:
    42b6: if (r6l != 0x9) goto L430c
    42be: if (ticks_84f >=u 0x14) goto L42e0
    42d0: r6 = start_timer_10ms(0x8ad0, 0x64, 0x1)
    42da: timer_busy = 0x1
    42de: goto L430a
  L42e0:
    42e4: r6 = send(0x4310)
    42e8: VV2 off   [P2DR.1 = 1]
    42fc: r6 = start_timer_10ms(0x6a24, 0xa, 0x1)
    4306: timer_busy = 0x1
  L430a:
    430a: goto L436c
  L430c:
    430e: if (r6l != 0xa) goto L4334
    4310: V6 ON   [P1DR.3 = 0]
    4324: r6 = start_timer_10ms(0x66d6, 0xa, 0x1)
    432e: timer_busy = 0x1
    4332: goto L436c
    4334: r6l = 0x1
  L4334:
    4336: if (r6l != 0xb) goto L4358
    4348: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    4352: timer_busy = 0x1
    4356: goto L436c
    4358: r6l = 0x1
  L4358:
    435a: if (r6l <u 0xc) goto L436c
    435e: state_done = 0x1
    4364: step_go = 0x0
    4368: mf815 = 0x0
  L436c:
    437a: return

// ==== 437c sub_437c  callers: 2086 2142
    438e: if (lock == 0) goto L4394
    4390: goto L44e0
  L4394:
    4398: if (to_lv == 0) goto L439e
    439a: goto L44e0
  L439e:
    43a2: if (timer_busy == 0) goto L43a8
    43a4: goto L44dc
  L43a8:
    43ae: if (step != 0x1) goto L43d2
    43c0: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    43ca: timer_busy = 0x1
    43ce: goto L44dc
    43d2: r6l = 0x1
  L43d2:
    43d4: if (r6l != 0x2) goto L43fc
    43d6: V6 off   [P1DR.3 = 1]
    43ea: r6 = start_timer_10ms(0x664a, 0xa, 0x1)
    43f4: timer_busy = 0x1
    43f8: goto L44dc
    43fc: r6l = 0x1
  L43fc:
    43fe: if (r6l != 0x3) goto L4426

// ==== 4692 sub_4692  callers: 28c4 2b82

// ==== 474a sub_474a  callers: 28ca 298e 2a92
  L4800:
    4800: return

// ==== 4802 sub_4802  callers: 28d0 2a9c
    4816: if (S2.bit0 != 0) goto L481c
    4818: goto L48fe
  L481c:
    4820: if (timer_busy == 0) goto L4826
    4822: goto L48fe
  L4826:
    482c: if (step != 0x1) goto L4850
    483e: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    4848: timer_busy = 0x1
    484c: goto L48fe
    4850: r6l = 0x1
  L4850:
    4852: if (r6l != 0x2) goto L487a
    4854: V2 ON   [P1DR.1 = 0]
    4868: r6 = start_timer_10ms(0x62f6, 0xa, 0x1)
    4872: timer_busy = 0x1
    4876: goto L48fe
    487a: r6l = 0x1
  L487a:
    487c: if (r6l != 0x3) goto L48a2
    487e: V3 ON   [P1DR.2 = 0]
    4892: r6 = start_timer_10ms(0x6414, 0xa, 0x1)
    489c: timer_busy = 0x1
    48a0: goto L48fe
    48a2: r6l = 0x1
  L48a2:
    48a4: if (r6l != 0x4) goto L48ca
    48a6: VV3 ON   [P2DR.2 = 0]
    48ba: r6 = start_timer_10ms(0x6c04, 0xa, 0x1)
    48c4: timer_busy = 0x1
    48c8: goto L48fe
    48ca: r6l = 0x1
  L48ca:
    48cc: if (r6l != 0x5) goto L48ee
    48de: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    48e8: timer_busy = 0x1
    48ec: goto L48fe
    48ee: r6l = 0x1
  L48ee:
    48f0: if (r6l <u 0x6) goto L48fe
    48f4: state_done = 0x1
    48fa: step_go = 0x0
  L48fe:
    490c: return

// ==== 490e sub_490e  callers: 28d6 2998 2b8c
    4922: if (S2.bit0 != 0) goto L4928
    4924: goto L4a0a
  L4928:
    492c: if (timer_busy == 0) goto L4932
    492e: goto L4a0a
  L4932:
    4938: if (step != 0x1) goto L495c
    494a: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    4954: timer_busy = 0x1
    4958: goto L4a0a
    495c: r6l = 0x1
  L495c:
    495e: if (r6l != 0x2) goto L4986
    4960: V3 off   [P1DR.2 = 1]
    4974: r6 = start_timer_10ms(0x6388, 0xa, 0x1)
    497e: timer_busy = 0x1
    4982: goto L4a0a
    4986: r6l = 0x1
  L4986:
    4988: if (r6l != 0x3) goto L49ae
    498a: V2 off   [P1DR.1 = 1]
    499e: r6 = start_timer_10ms(0x626a, 0xa, 0x1)
    49a8: timer_busy = 0x1
    49ac: goto L4a0a
    49ae: r6l = 0x1
  L49ae:
    49b0: if (r6l != 0x4) goto L49d6
    49b2: VV3 off   [P2DR.2 = 1]
    49c6: r6 = start_timer_10ms(0x6b72, 0xa, 0x1)
    49d0: timer_busy = 0x1
    49d4: goto L4a0a
    49d6: r6l = 0x1
  L49d6:
    49d8: if (r6l != 0x5) goto L49fa
    49ea: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    49f4: timer_busy = 0x1
    49f8: goto L4a0a
    49fa: r6l = 0x1
  L49fa:
    49fc: if (r6l <u 0x6) goto L4a0a
    4a00: state_done = 0x1
    4a06: step_go = 0x0
  L4a0a:
    4a18: return

// ==== 4a1a sub_4a1a  callers: 28dc 2aa6
    4a2e: if (S2.bit0 != 0) goto L4a34
    4a30: goto L4be8
  L4a34:
    4a38: if (timer_busy == 0) goto L4a3e
    4a3a: goto L4be8
  L4a3e:
    4a44: if (step != 0x1) goto L4a68
    4a56: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    4a60: timer_busy = 0x1
    4a64: goto L4be8
    4a68: r6l = 0x1
  L4a68:
    4a6a: if (r6l != 0x2) goto L4a92
    4a6c: V1 off   [P1DR.0 = 1]
    4a80: r6 = start_timer_10ms(0x6110, 0xa, 0x1)
    4a8a: timer_busy = 0x1
    4a8e: goto L4be8
    4a92: r6l = 0x1
  L4a92:
    4a94: if (r6l != 0x3) goto L4ab8
    4aa6: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    4ab0: timer_busy = 0x1
    4ab4: goto L4be8
    4ab8: r6l = 0x1
  L4ab8:
    4aba: if (r6l != 0x4) goto L4ae2
    4abc: VV3 ON   [P2DR.2 = 0]
    4ad0: r6 = start_timer_10ms(0x6c04, 0xa, 0x1)
    4ada: timer_busy = 0x1
    4ade: goto L4be8
    4ae2: r6l = 0x1
  L4ae2:
    4ae4: if (r6l != 0x5) goto L4b14
    4aec: if (mf848 != 0x1) goto L4af2
    4aee: VV2 ON   [P2DR.1 = 0]
  L4af2:
    4b02: r6 = start_timer_10ms(0x6ac6, 0xa, 0x1)
    4b0c: timer_busy = 0x1
    4b10: goto L4be8
    4b14: r6l = 0x1
  L4b14:
    4b16: if (r6l != 0x6) goto L4b3e
    4b18: V7 ON   [P1DR.4 = 0]
    4b2c: r6 = start_timer_10ms(0x67ee, 0xa, 0x1)
    4b36: timer_busy = 0x1
    4b3a: goto L4be8
    4b3e: r6l = 0x1
  L4b3e:
    4b40: if (r6l != 0x7) goto L4b64
    4b52: r6 = start_timer_10ms(0x6548, 0x32, 0x1)
    4b5c: timer_busy = 0x1
    4b60: goto L4be8
    4b64: r6l = 0x1
  L4b64:
    4b66: if (r6l != 0x8) goto L4bb4
    4b6e: if (mf829 >=u 0x8) goto L4b90
    4b80: r6 = start_timer_10ms(0x89ee, 0x64, 0x1)
    4b8a: timer_busy = 0x1
    4b8e: goto L4bb2
  L4b90:
    4b90: V1 ON   [P1DR.0 = 0]
    4ba4: r6 = start_timer_10ms(0x61ba, 0xa, 0x1)
    4bae: timer_busy = 0x1
  L4bb2:
    4bb2: goto L4be8
  L4bb4:
    4bb6: if (r6l != 0x9) goto L4bd8
    4bc8: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    4bd2: timer_busy = 0x1
    4bd6: goto L4be8
    4bd8: r6l = 0x1
  L4bd8:
    4bda: if (r6l <u 0xa) goto L4be8
    4bde: state_done = 0x1
    4be4: step_go = 0x0
  L4be8:
    4bf6: return

// ==== 4bf8 sub_4bf8  callers: 28e2 29a2 2b96

// ==== 4d54 sub_4d54  callers: 28e8

// ==== 4f0c sub_4f0c  callers: 28ee 29ac
  L5000:
    5000: V1 off   [P1DR.0 = 1]
    5014: r6 = start_timer_10ms(0x6110)
    501e: timer_busy = 0x1
    5022: goto L5058
    5024: r6l = 0x1
  L5024:
    5026: if (r6l != 0x7) goto L5048
    5038: r6 = start_timer_10ms(0x8a78)
    5042: timer_busy = 0x1
    5046: goto L5058
    5048: r6l = 0x1
  L5048:
    504a: if (r6l <u 0x8) goto L5058
    504e: state_done = 0x1
    5054: step_go = 0x0
  L5058:
    5066: return

// ==== 5068 sub_5068  callers: 28f4
    507a: if (timer_busy == 0) goto L5080
    507c: goto L531e
  L5080:
    5086: if (step != 0x1) goto L50aa
    5098: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    50a2: timer_busy = 0x1
    50a6: goto L531e
    50aa: r6l = 0x1
  L50aa:
    50ac: if (r6l != 0x2) goto L50d4
    50ae: VV4 ON   [P2DR.3 = 0]
    50c2: r6 = start_timer_10ms(0x6d1c, 0xa, 0x1)
    50cc: timer_busy = 0x1
    50d0: goto L531e
    50d4: r6l = 0x1
  L50d4:
    50d6: if (r6l != 0x3) goto L50fa
    50e8: r6 = start_timer_10ms(0x697c, 0x32, 0x1)
    50f2: timer_busy = 0x1
    50f6: goto L531e
    50fa: r6l = 0x1
  L50fa:
    50fc: if (r6l != 0x4) goto L5162
    5104: if (mf83c != 0x1) goto L5136
    510c: if (mf82a >=u 0x8) goto L512e
    511e: r6 = start_timer_10ms(0x8a1c, 0x64, 0x1)
    5128: timer_busy = 0x1
    512c: goto L5134
  L512e:
    5130: mf83c = 0x0
  L5134:
    5134: goto L515e
  L5136:
    5138: mf7f7 = 0x2
    513c: V2 ON   [P1DR.1 = 0]
    5150: r6 = start_timer_10ms(0x62f6, 0xa, 0x1)
    515a: timer_busy = 0x1
  L515e:
    515e: goto L531e
  L5162:
    5164: if (r6l != 0x5) goto L518c
    5166: VV3 ON   [P2DR.2 = 0]
    517a: r6 = start_timer_10ms(0x6c04, 0xa, 0x1)
    5184: timer_busy = 0x1
    5188: goto L531e
    518c: r6l = 0x1
  L518c:
    518e: if (r6l != 0x6) goto L51be
    5194: r6 = send(0x4311)
    5198: VV2 ON   [P2DR.1 = 0]
    51ac: r6 = start_timer_10ms(0x6ac6, 0xa, 0x1)
    51b6: timer_busy = 0x1
    51ba: goto L531e
    51be: r6l = 0x1
  L51be:
    51c0: if (r6l != 0x7) goto L5210
    51c8: if (mf829 >=u 0x5) goto L51ea
    51da: r6 = start_timer_10ms(0x89ee, 0x64, 0x1)
    51e4: timer_busy = 0x1
    51e8: goto L520c
  L51ea:
    51ea: V1 ON   [P1DR.0 = 0]
    51fe: r6 = start_timer_10ms(0x61ba, 0xa, 0x1)
    5208: timer_busy = 0x1
  L520c:
    520c: goto L531e
  L5210:
    5212: if (r6l != 0x8) goto L5266
    521a: if (ticks_84f >=u 0xf) goto L523c
    522c: r6 = start_timer_10ms(0x8ad0, 0x64, 0x1)
    5236: timer_busy = 0x1
    523a: goto L5262
  L523c:
    523c: VV3 off   [P2DR.2 = 1]
    5250: r6 = start_timer_10ms(0x6b72, 0xa, 0x1)
    525a: timer_busy = 0x1
    525e: mf850 = 0x1
  L5262:
    5262: goto L531e
  L5266:
    5268: if (r6l != 0x9) goto L52be
    5270: if (ticks_84f >=u 0x14) goto L5292
    5282: r6 = start_timer_10ms(0x8ad0, 0x64, 0x1)
    528c: timer_busy = 0x1
    5290: goto L52bc
  L5292:
    5296: r6 = send(0x4310)
    529a: VV2 off   [P2DR.1 = 1]
    52ae: r6 = start_timer_10ms(0x6a24, 0xa, 0x1)
    52b8: timer_busy = 0x1
  L52bc:
    52bc: goto L531e
  L52be:
    52c0: if (r6l != 0xa) goto L52e6
    52c2: V6 ON   [P1DR.3 = 0]
    52d6: r6 = start_timer_10ms(0x66d6, 0xa, 0x1)
    52e0: timer_busy = 0x1
    52e4: goto L531e
    52e6: r6l = 0x1
  L52e6:
    52e8: if (r6l != 0xb) goto L530a
    52fa: r6 = start_timer_10ms(0x8a78, 0xc8, 0x1)
    5304: timer_busy = 0x1
    5308: goto L531e
    530a: r6l = 0x1
  L530a:
    530c: if (r6l <u 0xc) goto L531e
    5310: state_done = 0x1
    5316: step_go = 0x0
    531a: mf815 = 0x0
  L531e:
    532c: return

// ==== 532e sub_532e  callers: 28fa 29b6
    5340: if (timer_busy == 0) goto L5346
    5342: goto L54ca
  L5346:
    534c: if (step != 0x1) goto L5370
    535e: r6 = start_timer_10ms(0x8a78, 0x64, 0x1)
    5368: timer_busy = 0x1
    536c: goto L54ca
    5370: r6l = 0x1
  L5370:
    5372: if (r6l != 0x2) goto L539a
    5374: VV4 off   [P2DR.3 = 1]
    5388: r6 = start_timer_10ms(0x6c90, 0xa, 0x1)
    5392: timer_busy = 0x1
    5396: goto L54ca
    539a: r6l = 0x1
  L539a:
    539c: if (r6l != 0x3) goto L53c0
    53ae: r6 = start_timer_10ms(0x68d4, 0x32, 0x1)
    53b8: timer_busy = 0x1
    53bc: goto L54ca
    53c0: r6l = 0x1
  L53c0:
    53c2: if (r6l != 0x4) goto L53ea
    53c4: V6 off   [P1DR.3 = 1]
    53d8: r6 = start_timer_10ms(0x664a, 0xa, 0x1)
    53e2: timer_busy = 0x1
    53e6: goto L54ca
    53ea: r6l = 0x1
  L53ea:
    53ec: if (r6l != 0x5) goto L5414
    53ee: V2 off   [P1DR.1 = 1]

// ==== 54da sub_54da  callers: 0908

// ==== 57e2 sub_57e2  callers: 08d0
  L5800:
    5800: mf81d = r6l
    5806: mf819 = 0x0
    580c: mf818 = 0x1
    5816: if (mf819 == 0x1) goto L581c
    5818: goto L592e
  L581c:
    5822: if (mf81c != 0x1) goto L587c
    582a: if (mf825 != 0x1) goto L585c
    5830: if (airlock_contact != 0) goto L585a
    5834: mf81c = 0x2
    583a: mf81d = 0x1
    5840: mf819 = 0x0
    5846: mf818 = 0x1
    584a: mf7fa = 0x1
    5850: fault_class = 0x4
    5856: fault_code = 0x17
  L585a:
    585a: goto L5878
  L585c:
    585e: if (r6l != 0x2) goto L5878
    5862: mf81c = 0x2
    5868: mf81d = 0x1
    586e: mf819 = 0x0
    5874: mf818 = 0x1
  L5878:
    5878: goto L592c
  L587c:
    587e: if (r6l != 0x2) goto L58ae
    5886: if (mf825 != 0x1) goto L58ac
    588e: if (airlock_contact != 0x1) goto L58ac
    5892: mf81c = 0x1
    5896: mf81d = 0x1
    589c: mf819 = 0x0
    58a2: mf818 = 0x1
    58a8: mf7fa = 0x2
  L58ac:
    58ac: goto L592c
  L58ae:
    58b0: if (r6l != 0x4) goto L58d0
    58b4: mf81c = 0x1
    58b8: mf81d = 0x1
    58be: mf819 = 0x0
    58c4: mf818 = 0x1
    58ca: mf7fa = 0x2
    58ce: goto L592c
    58d0: r6l = 0x2
  L58d0:
    58d2: if (r6l != 0xb) goto L58ee
    58d6: mf841 = 0x0
    58dc: step = 0x1
    58e2: state_done = 0x0
    58e8: step_go = 0x1
    58ec: goto L592c
    58ee: r6l = 0x1
  L58ee:
    58f0: if (r6l != 0xc) goto L592c
    58f8: if (lock != 0xb) goto L5922
    58fc: lock = 0x2
    5902: mf841 = 0x0
    590a: if (vacuum != 0) goto L5920
    5910: if (lv_mode != 0) goto L591a
    5914: state = 0x4
    5918: goto L5920
  L591a:
    591c: state = 0xc
  L5920:
    5920: goto L592c
  L5922:
    5924: if (r6l != 0) goto L592c
    5928: mf841 = 0x0
  L592c:
    592c: goto L594a
  L592e:
    5932: if (mf818 != 0) goto L594a
    5938: if (timer_busy != 0) goto L594a
    5940: mf81d = mf81d + 1
    5946: mf818 = 0x1
  L594a:
    5950: if (mf818 != 0x1) goto L598a
    5958: if (mf81c != 0x1) goto L5960
    595a: r6 = sub_5c4a({r6h:mf81c})
    595e: goto L598a
  L5960:
    5962: if (r6l != 0x2) goto L596a
    5964: r6 = sub_5cf6(r6)
    5968: goto L598a
  L596a:
    596c: if (r6l != 0x4) goto L5974
    596e: r6 = sub_603a(r6)
    5972: goto L598a
  L5974:
    5976: if (r6l != 0xb) goto L597e
    5978: r6 = sub_8e3c(r6)
    597c: goto L598a
  L597e:
    5980: if (r6l != 0xc) goto L5988
    5982: r6 = sub_8f58(r6)
    5986: goto L598a
  L5988:
    5988: goto L598a
  L598a:
    5998: return

// ==== 599a sub_599a  callers: 08ca
    59ae: if (mf81c != 0x1) goto L59c8
    59b2: mf81c = 0x2
    59b8: mf81d = 0x1
    59be: mf819 = 0x0
    59c4: mf818 = 0x1
  L59c8:
    59ce: if (mf819 == 0x1) goto L59d4
    59d0: goto L5a62
  L59d4:
    59da: if (mf81c == 0x2) goto L59e0
    59de: if (mf81c != 0xb) goto L59fa
  L59e0:
    59e2: mf81c = 0x3
    59e8: mf81d = 0x1
    59ee: mf819 = 0x0
    59f4: mf818 = 0x1
    59f8: goto L5a60
    59fa: r6l = 0x1
  L59fa:
    59fc: if (r6l != 0x3) goto L5a44
    5a00: mf825 = 0x0
    5a04: mf841 = 0x0
    5a0e: if (lock != 0xb) goto L5a18
    5a12: lock = 0x2
    5a16: goto L5a42
    5a18: r6l = 0x2
  L5a18:
    5a1a: if (r6l != 0) goto L5a42
    5a22: if (flag_84d != 0x1) goto L5a42
    5a26: flag_84d = 0x0
    5a2c: step = 0x1
    5a32: state_done = 0x0
    5a38: step_go = 0x1
    5a3e: mf7f6 = 0x2
  L5a42:
    5a42: goto L5a60
  L5a44:
    5a46: if (r6l != 0x4) goto L5a60
    5a4a: mf81c = 0x3
    5a50: mf81d = 0x1
    5a56: mf819 = 0x0
    5a5c: mf818 = 0x1
  L5a60:
    5a60: goto L5a7e
  L5a62:
    5a66: if (mf818 != 0) goto L5a7e
    5a6c: if (timer_busy != 0) goto L5a7e
    5a74: mf81d = mf81d + 1
    5a7a: mf818 = 0x1
  L5a7e:
    5a84: if (mf818 != 0x1) goto L5aaa
    5a8c: if (mf81c != 0x2) goto L5a94
    5a8e: r6 = sub_5cf6({r6h:mf81c})
    5a92: goto L5aaa
  L5a94:
    5a96: if (r6l != 0x3) goto L5a9e
    5a98: r6 = sub_5f3a(r6)
    5a9c: goto L5aaa
  L5a9e:
    5aa0: if (r6l != 0x4) goto L5aa8
    5aa2: r6 = sub_603a(r6)
    5aa6: goto L5aaa
  L5aa8:
    5aa8: goto L5aaa
  L5aaa:
    5ab8: return

// ==== 5aba sub_5aba  callers: 08e4
    5ace: if (mf81c.bit0 != 0) goto L5b14
    5ad6: if (mf819 != 0x1) goto L5af6
    5ade: mf81c = mf81c - 1
    5ae4: mf81d = 0x1
    5aea: mf819 = 0x0
    5af0: mf818 = 0x1
    5af4: goto L5b12
  L5af6:
    5afa: if (mf818 != 0) goto L5b12
    5b00: if (timer_busy != 0) goto L5b12
    5b08: mf81d = mf81d + 1
    5b0e: mf818 = 0x1
  L5b12:
    5b12: goto L5b52
  L5b14:
    5b1a: if (mf819 != 0x1) goto L5b36
    5b1e: mf827 = 0x0
    5b22: mf841 = 0x0
    5b2c: if (lock == 0xb) goto L5b34
    5b30: lock = 0x2
  L5b34:
    5b34: goto L5b52
  L5b36:
    5b3a: if (mf818 != 0) goto L5b52
    5b40: if (timer_busy != 0) goto L5b52
    5b48: mf81d = mf81d + 1
    5b4e: mf818 = 0x1
  L5b52:
    5b58: if (mf81c != 0x1) goto L5b66
    5b5e: if (mf80e.w == 0) goto L5b66
    5b62: mf7fa = 0x2
  L5b66:
    5b6c: if (mf818 != 0x1) goto L5b9c
    5b74: if (mf81c != 0x1) goto L5b7c
    5b76: r6 = sub_5c4a({r6h:mf81c})
    5b7a: goto L5b9c
  L5b7c:
    5b7e: if (r6l != 0x2) goto L5b86
    5b80: r6 = sub_5cf6(r6)
    5b84: goto L5b9c
  L5b86:
    5b88: if (r6l != 0x3) goto L5b90
    5b8a: r6 = sub_5f3a(r6)
    5b8e: goto L5b9c
  L5b90:
    5b92: if (r6l != 0x4) goto L5b9a
    5b94: r6 = sub_603a(r6)
    5b98: goto L5b9c
  L5b9a:
    5b9a: goto L5b9c
  L5b9c:
    5baa: return

// ==== 5bac sub_5bac  callers: 08da
    5bba: r6 = ht_off(r6)
    5bc4: if (mf81c.bit0 == 0) goto L5be0
    5bc8: mf81c = mf81c + 1
    5bce: mf81d = 0x1
    5bd4: mf819 = 0x0
    5bda: mf818 = 0x1
    5bde: goto L5c18
  L5be0:
    5be4: if (mf819 != 0) goto L5c04
    5bea: if (mf818 != 0) goto L5c02
    5bf0: if (timer_busy != 0) goto L5c02
    5bf8: mf81d = mf81d + 1

// ==== 5c4a sub_5c4a  callers: 595a 5b76

// ==== 5cf6 sub_5cf6  callers: 5964 5a8e 5b80

// ==== 5f3a sub_5f3a  callers: 5a98 5b8a
  L6000:
    600a: r6 = start_timer_10ms(0x8aa8)
    6014: timer_busy = 0x1
    6018: goto L602a
    601a: r6l = 0x1
  L601a:
    601c: if (r6l <u 0x6) goto L602a
    6020: mf819 = 0x1
    6026: mf818 = 0x0
  L602a:
    6038: return

// ==== 603a sub_603a  callers: 596e 5aa2 5b94
    604c: if (timer_busy == 0) goto L6052
    604e: goto L6100
  L6052:
    6058: if (mf81d != 0x1) goto L607c
    606a: r6 = start_timer_10ms(0x8aa8, 0x64, 0x1)
    6074: timer_busy = 0x1
    6078: goto L6100
    607c: r6l = 0x1
  L607c:
    607e: if (r6l != 0x2) goto L60a4
    6080: VS1 off   [P2DR.4 = 1]
    6094: r6 = start_timer_10ms(0x6e0a, 0xa, 0x1)
    609e: timer_busy = 0x1
    60a2: goto L6100
    60a4: r6l = 0x1
  L60a4:
    60a6: if (r6l != 0x3) goto L60cc
    60a8: VS2 off   [P2DR.5 = 1]
    60bc: r6 = start_timer_10ms(0x6f26, 0xa, 0x1)
    60c6: timer_busy = 0x1
    60ca: goto L6100
    60cc: r6l = 0x1
  L60cc:
    60ce: if (r6l != 0x4) goto L60f0
    60e0: r6 = start_timer_10ms(0x8aa8, 0x64, 0x1)
    60ea: timer_busy = 0x1
    60ee: goto L6100
    60f0: r6l = 0x1
  L60f0:
    60f2: if (r6l <u 0x5) goto L6100
    60f6: mf819 = 0x1
    60fc: mf818 = 0x0
  L6100:
    610e: return

// ==== 6110 sub_6110  callers: NONE
    6124: L16 = P9DR & 0x7
    612c: if (timer_busy != 0x1) goto L619e
    6134: P9DR = (P9DR & 0xf8) | 0x2
    613a: if (P3DR.bit0 == 0) goto L6162
    613e: retry_code = 0x0
    6142: retry_class = 0x0
    6148: retry_count.w = 0x0
    6150: if (mf841 != 0) goto L615a
    6154: step_go = 0x0
    6158: goto L6160
  L615a:
    615c: mf818 = 0x0
  L6160:
    6160: goto L6198
  L6162:
    6164: retry_code = 0x2
    616a: retry_class = 0x1
    6176: if (w:retry_count.w <u 2) goto L6184
    617a: fault_code = 0x20
    6180: fault_class = 0x1
  L6184:
    6188: if (mf841 != 0) goto L6192
    618c: step_go = 0x1
    6190: goto L6198
  L6192:
    6194: mf818 = 0x1
  L6198:
    619a: timer_busy = 0x0
  L619e:
    61a6: P9DR = (P9DR & 0xf8) | L16
    61b8: return

// ==== 61ba sub_61ba  callers: NONE
    61ce: L16 = P9DR & 0x7
    61d6: if (timer_busy != 0x1) goto L624e
    61da: mf829 = 0x0
    61e4: P9DR = (P9DR & 0xf8) | 0x2
    61ea: if (P3DR.bit0 != 0) goto L6212
    61ee: retry_code = 0x0
    61f2: retry_class = 0x0
    61f8: retry_count.w = 0x0
    6200: if (mf841 != 0) goto L620a
    6204: step_go = 0x0
    6208: goto L6210
  L620a:
    620c: mf818 = 0x0
  L6210:
    6210: goto L6248
  L6212:
    6214: retry_code = 0x3
    621a: retry_class = 0x1
    6226: if (w:retry_count.w <u 2) goto L6234
    622a: fault_code = 0x21
    6230: fault_class = 0x1
  L6234:
    6238: if (mf841 != 0) goto L6242
    623c: step_go = 0x1
    6240: goto L6248
  L6242:
    6244: mf818 = 0x1
  L6248:
    624a: timer_busy = 0x0
  L624e:
    6256: P9DR = (P9DR & 0xf8) | L16
    6268: return

// ==== 626a sub_626a  callers: NONE
    627e: L16 = P9DR & 0x7
    6286: if (timer_busy != 0x1) goto L62da
    628e: P9DR = (P9DR & 0xf8) | 0x2
    6294: if (P3DR.bit1 == 0) goto L62ac
    6298: retry_code = 0x0
    629c: retry_class = 0x0
    62a2: retry_count.w = 0x0
    62a6: step_go = 0x0
    62aa: goto L62d4
  L62ac:
    62ae: retry_code = 0x4
    62b4: retry_class = 0x1
    62c0: if (w:retry_count.w <u 2) goto L62ce
    62c4: fault_code = 0x22
    62ca: fault_class = 0x1
  L62ce:
    62d0: step_go = 0x1
  L62d4:
    62d6: timer_busy = 0x0
  L62da:
    62e2: P9DR = (P9DR & 0xf8) | L16
    62f4: return

// ==== 62f6 sub_62f6  callers: NONE
    630a: L16 = P9DR & 0x7
    6312: if (timer_busy != 0x1) goto L636c
    6316: mf82a = 0x0
    6320: P9DR = (P9DR & 0xf8) | 0x2
    6326: if (P3DR.bit1 != 0) goto L633e
    632a: retry_code = 0x0
    632e: retry_class = 0x0
    6334: retry_count.w = 0x0
    6338: step_go = 0x0
    633c: goto L6366
  L633e:
    6340: retry_code = 0x5
    6346: retry_class = 0x1
    6352: if (w:retry_count.w <u 2) goto L6360
    6356: fault_code = 0x23
    635c: fault_class = 0x1
  L6360:
    6362: step_go = 0x1
  L6366:
    6368: timer_busy = 0x0
  L636c:
    6374: P9DR = (P9DR & 0xf8) | L16
    6386: return

// ==== 6388 sub_6388  callers: NONE
    639c: L16 = P9DR & 0x7
    63a4: if (timer_busy != 0x1) goto L63f8
    63ac: P9DR = (P9DR & 0xf8) | 0x2
    63b2: if (P3DR.bit2 == 0) goto L63ca
    63b6: retry_code = 0x0
    63ba: retry_class = 0x0
    63c0: retry_count.w = 0x0
    63c4: step_go = 0x0
    63c8: goto L63f2
  L63ca:
    63cc: retry_code = 0x6
    63d2: retry_class = 0x1
    63de: if (w:retry_count.w <u 2) goto L63ec
    63e2: fault_code = 0x24
    63e8: fault_class = 0x1
  L63ec:
    63ee: step_go = 0x1
  L63f2:
    63f4: timer_busy = 0x0
  L63f8:
// ######## 6400-67ff MISSING ########
    6800: r6l = (P9DR & 0xf8) | L16
  L6800:
    6802: L16 = r6l & 0x7
    680a: if (timer_busy != 0x1) goto L685e
    6812: P9DR = (P9DR & 0xf8) | 0x2
    6818: if (P3DR.bit5 != 0) goto L6830
    681c: retry_code = 0x0
    6820: retry_class = 0x0
    6826: retry_count.w = 0x0
    682a: step_go = 0x0
    682e: goto L6858
  L6830:
    6832: retry_code = 0xf
    6838: retry_class = 0x1
    6844: if (w:retry_count.w <u 2) goto L6852
    6848: fault_code = 0x2b
    684e: fault_class = 0x1
  L6852:
    6854: step_go = 0x1
  L6858:
    685a: timer_busy = 0x0
  L685e:
    6866: P9DR = (P9DR & 0xf8) | L16
    6878: return

// ==== 687a sub_687a  callers: NONE
    688a: A = 0x1
    6892: P9DR = (P9DR & 0xf8) | 0x2
    6898: if (P3DR.bit6 != 0) goto L68a2
    689c: mf7b6 = 0x0
    68a0: goto L68c2
  L68a2:
    68a8: if (mf7b6 <u 0x3) goto L68bc
    68ac: fault_code = 0x13
    68b2: fault_class = 0x1
    68b8: A = 0x0
    68ba: goto L68c2
    68bc: r6l = 0x0
  L68bc:
    68be: mf7b6 = r6l + 1
  L68c2:
    68d2: return

// ==== 68d4 sub_68d4  callers: NONE
    68e8: L16 = P9DR & 0x7
    68f0: if (timer_busy != 0x1) goto L6960
    68f8: P9DR = (P9DR & 0xf8) | 0x3
    68fe: if (P3DR.bit4 != 0) goto L690e
    6904: if (P3DR.bit5 == 0) goto L690e
    690c: if (S2.bit6 == 0) goto L691c
  L690e:
    6912: if (P3DR.bit5 == 0) goto L6932
    691a: if (S2.bit6 == 0) goto L6932
  L691c:
    691e: retry_code = 0x0
    6922: retry_class = 0x0
    6928: retry_count.w = 0x0
    692c: step_go = 0x0
    6930: goto L695a
  L6932:
    6934: retry_code = 0x12
    693a: retry_class = 0x1
    6946: if (w:retry_count.w <u 360) goto L6954
    694a: fault_code = 0x2c
    6950: fault_class = 0x1
  L6954:
    6956: step_go = 0x1
  L695a:
    695c: timer_busy = 0x0
  L6960:
    6968: P9DR = (P9DR & 0xf8) | L16
    697a: return

// ==== 697c sub_697c  callers: NONE
    6990: L16 = P9DR & 0x7
    6998: if (timer_busy != 0x1) goto L6a08
    69a0: P9DR = (P9DR & 0xf8) | 0x3
    69a6: if (P3DR.bit5 != 0) goto L69b6
    69ac: if (P3DR.bit4 == 0) goto L69b6
    69b4: if (S2.bit6 == 0) goto L69c4
  L69b6:
    69ba: if (P3DR.bit5 != 0) goto L69da
    69c2: if (S2.bit6 == 0) goto L69da
  L69c4:
    69c6: retry_code = 0x0
    69ca: retry_class = 0x0
    69d0: retry_count.w = 0x0
    69d4: step_go = 0x0
    69d8: goto L6a02
  L69da:
    69dc: retry_code = 0x14
    69e2: retry_class = 0x1
    69ee: if (w:retry_count.w <u 360) goto L69fc
    69f2: fault_code = 0x2d
    69f8: fault_class = 0x1
  L69fc:
    69fe: step_go = 0x1
  L6a02:
    6a04: timer_busy = 0x0
  L6a08:
    6a10: P9DR = (P9DR & 0xf8) | L16
    6a22: return

// ==== 6a24 sub_6a24  callers: NONE
    6a38: L16 = P9DR & 0x7
    6a40: if (timer_busy != 0x1) goto L6aaa
    6a44: ticks_84f = 0x0
    6a4e: P9DR = (P9DR & 0xf8) | 0x3
    6a54: if (P3DR.bit1 == 0) goto L6a7c
    6a58: retry_code = 0x0
    6a5c: retry_class = 0x0
    6a62: retry_count.w = 0x0
    6a66: step_go = 0x0
    6a74: r6 = send_with_value(0x7104, 0x4)
    6a7a: goto L6aa4
  L6a7c:
    6a7e: retry_code = 0x16
    6a84: retry_class = 0x1
    6a90: if (w:retry_count.w <u 2) goto L6a9e
    6a94: fault_code = 0x2e
    6a9a: fault_class = 0x1
  L6a9e:
    6aa0: step_go = 0x1
  L6aa4:
    6aa6: timer_busy = 0x0
  L6aaa:
    6ab2: P9DR = (P9DR & 0xf8) | L16
    6ac4: return

// ==== 6ac6 sub_6ac6  callers: NONE
    6ada: L16 = P9DR & 0x7
    6ae2: if (timer_busy != 0x1) goto L6b56
    6aea: if (mf848 != 0x1) goto L6b4a
    6af2: P9DR = (P9DR & 0xf8) | 0x3
    6af8: if (P3DR.bit1 != 0) goto L6b20
    6afc: retry_code = 0x0
    6b00: retry_class = 0x0
    6b06: retry_count.w = 0x0
    6b0a: step_go = 0x0
    6b18: r6 = send_with_value(0x7104, 0x2)
    6b1e: goto L6b48
  L6b20:
    6b22: retry_code = 0x17
    6b28: retry_class = 0x1
    6b34: if (w:retry_count.w <u 2) goto L6b42
    6b38: fault_code = 0x2f
    6b3e: fault_class = 0x1
  L6b42:
    6b44: step_go = 0x1
  L6b48:
    6b48: goto L6b50
  L6b4a:
    6b4c: step_go = 0x0
  L6b50:
    6b52: timer_busy = 0x0
  L6b56:
    6b5e: P9DR = (P9DR & 0xf8) | L16
    6b70: return

// ==== 6b72 sub_6b72  callers: NONE
    6b86: L16 = P9DR & 0x7
    6b8e: if (timer_busy != 0x1) goto L6be8
    6b92: ticks_84f = 0x0
    6b9c: P9DR = (P9DR & 0xf8) | 0x3
    6ba2: if (P3DR.bit2 == 0) goto L6bba
    6ba6: retry_code = 0x0
    6baa: retry_class = 0x0
    6bb0: retry_count.w = 0x0
    6bb4: step_go = 0x0
    6bb8: goto L6be2
  L6bba:
    6bbc: retry_code = 0x18
    6bc2: retry_class = 0x1
    6bce: if (w:retry_count.w <u 2) goto L6bdc
    6bd2: fault_code = 0x30
    6bd8: fault_class = 0x1
  L6bdc:
    6bde: step_go = 0x1
  L6be2:
    6be4: timer_busy = 0x0
  L6be8:
    6bf0: P9DR = (P9DR & 0xf8) | L16
// ######## 6c00-6fff MISSING ########
  L7000:
    700a: if (w:retry_count.w <u 2) goto L701a
    700e: fault_code = 0x37
    7014: fault_class = 0x1
    7018: goto L7020
  L701a:
    701c: mf818 = 0x1
  L7020:
    7022: timer_busy = 0x0
    702e: P9DR = (P9DR & 0xf8) | L2
    7040: return

// ==== 7042 sub_7042  callers: NONE
    7054: L15 = 0x1
    705e: if (stage_type != 0x2) goto L7066
    7062: L15 = 0x0
  L7066:
    706c: if (S2.bit1 != 0) goto L707a
    7072: if (stage_type != 0) goto L707a
    7076: L15 = 0x0
  L707a:
    707e: L16 = P9DR & 0x7
    7086: if (L15 == 0x1) goto L708c
    7088: goto L712e
  L708c:
    7092: P9DR = (P9DR & 0xf8) | 0x4
    7098: if (P3DR.bit2 == 0) goto L70c8
    709c: mf7bc = 0x0
    70a0: mf7bb = 0x0
    70aa: if (airlock_contact == 0xff) goto L70c6
    70b2: mf7ba = mf7ba + 1
    70b8: if (mf7ba + 1 <u 0xa) goto L70c6
    70bc: airlock_contact = 0xff
    70c2: mf7ba = 0x0
  L70c6:
    70c6: goto L712c
  L70c8:
    70ce: P9DR = (P9DR & 0xf8) | 0x4
    70d4: if (P3DR.bit3 != 0) goto L7104
    70d8: mf7ba = 0x0
    70dc: mf7bc = 0x0
    70e6: if (airlock_contact == 0x1) goto L7102
    70ee: mf7bb = mf7bb + 1
    70f4: if (mf7bb + 1 <u 0xa) goto L7102
    70f8: airlock_contact = 0x1
    70fe: mf7bb = 0x0
  L7102:
    7102: goto L712c
  L7104:
    7106: mf7ba = 0x0
    710a: mf7bb = 0x0
    7112: if (airlock_contact == 0) goto L712c
    711a: mf7bc = mf7bc + 1
    7120: if (mf7bc + 1 <u 0xa) goto L712c
    7124: airlock_contact = 0x0
    7128: mf7bc = 0x0
  L712c:
    712c: goto L7142
  L712e:
    7130: airlock_contact = 0x1
    7136: mf7bc = 0x0
    713a: mf7bb = 0x0
    713e: mf7ba = 0x0
  L7142:
    714a: P9DR = (P9DR & 0xf8) | L16
    715c: return

// ==== 715e system_off  callers: 0a24
    7172: P8DR = (P8DR | 0x2) & 0xfe
    7176: sys_on = 0x0
    7188: return

// ==== 718a system_on  callers: 0bb2
    719e: P8DR = (P8DR | 0x1) & 0xfd
    71a2: sys_on = 0x1
    71b4: return

// ==== 71b6 ht_off  callers: 0a28 1942 20ac 2256 2346 2920 2acc 2bbc 5bba
    71c6: mf82b = 0x0
    71ca: timer_busy = 0x0
    71d2: P8DR = P8DR | 0xc
    71d6: mf815 = 0x1
    71e0: if (ht_flag == 0x2) goto L71e8
    71e4: ht_flag = 0x0
  L71e8:
    71f6: return

// ==== 71f8 ht_ready  callers: NONE
    720a: if (lock != 0) goto L724a
    7210: if (vent_req != 0) goto L724a
    7218: if (host_ht_ok != 0x1) goto L723c
    721e: P8DR = P8DR & 0xf3
    7222: mf82b = 0x0
    7226: mf815 = 0x0
    722c: ht_flag = 0x1
    7230: mf7f6 = 0x1
    7236: mf80a.w = 0x0
    723a: goto L724a
  L723c:
    7242: if (S2.bit2 == 0) goto L724a
    7246: mf82b = 0x9
  L724a:
    724c: timer_busy = 0x0
    725e: return

// ==== 7260 sub_7260  callers: NONE
    7272: L16 = 0x1
    727a: if (S2.bit6 != 0) goto L728a
    727e: L15 = 0x8
    7284: A = 0x20
    7288: goto L7296
  L728a:
    728c: L15 = 0xc
    7292: A = 0x30
  L7296:
    729c: P9DR = (P9DR & 0xf8) | 0x2
    72a4: if (P3DR & 0x7f == 0x37) goto L72b6
    72a8: fault_code = 0xb
    72ae: fault_class = 0x1
    72b4: L16 = 0x0
  L72b6:
    72bc: P9DR = (P9DR & 0xf8) | 0x1
    72c8: if (P3DR & 0xc == L15) goto L72da
    72cc: fault_code = 0xc
    72d2: fault_class = 0x1
    72d8: L16 = 0x0
  L72da:
    72e0: if (S2.bit0 == 0) goto L7326
    72e8: P9DR = (P9DR & 0xf8) | 0x3
    72f0: if (P3DR & 0x8f == 0xf) goto L7302
    72f4: fault_code = 0xd
    72fa: fault_class = 0x1
    7300: L16 = 0x0
  L7302:
    7308: P9DR = (P9DR & 0xf8) | 0x3
    7314: if (P3DR & 0x30 == A) goto L7326
    7318: fault_code = 0xe
    731e: fault_class = 0x1
    7324: L16 = 0x0
  L7326:
    732c: if (S2.bit1 != 0) goto L7336
    7330: if (S2.bit3 != 0) goto L7336
    7334: if (S2.bit4 == 0) goto L7356
  L7336:
    733c: P9DR = (P9DR & 0xf8) | 0x4
    7344: if (P3DR & 0x3 == 0x3) goto L7356
    7348: fault_code = 0xf
    734e: fault_class = 0x1
    7354: L16 = 0x0
  L7356:
    7368: return

// ==== 736a sub_736a  callers: NONE
    737c: L16 = 0x0
    737e: L15 = 0x0
    7388: mf803 = mf803 + 1
    738e: if (mf803 + 1 <u 0x14) goto L7396
    7392: mf803 = 0x0
  L7396:
    739a: if (dp_ready != 0) goto L73d6
    73a2: if (dp_temp != 0x2) goto L73be
    73aa: mf806.w = mf806.w + 1
    73b2: if (w:mf806.w + 1 <u 65535) goto L73bc
    73b8: mf806.w = 0xfffe
  L73bc:
    73bc: goto L73d6
  L73be:
    73c4: mf804.w = mf804.w + 1
    73cc: if (w:mf804.w + 1 <u 65535) goto L73d6
    73d2: mf804.w = 0xfffe
  L73d6:
    73de: if (state & 0x7 != 0x3) goto L73f8
    73e6: if (state_done != 0x1) goto L73f8
    73ee: mf808.w = mf808.w + 1
    73f4: L15 = 0x1
  L73f8:

// ==== 7540 sub_7540  callers: 0802
  L7800:
    7808: if (S2.bit2 == 0) goto L7812
    780e: r6 = send(0x7730)
  L7812:
    7812: goto L783e
  L7814:
    781a: mf7c5 = mf7c5 + 1
    7820: if (mf7c5 + 1 <u 0x2) goto L783e
    7824: vacuum = 0x1
    782a: mf7c5 = 0x0
    7834: if (S2.bit2 == 0) goto L783e
    783a: r6 = send(0x7730)
  L783e:
    783e: goto L78cc
  L7842:
    7846: if (B0l != 0) goto L7882
    784e: if (dp_ready != 0x1) goto L7882
    7856: if (S2.bit0 == 0) goto L7862
    785a: if (S2.bit0 == 0) goto L786a
    7860: if (lv_mode != 0) goto L786a
  L7862:
    7864: state = 0x5
    7868: goto L7880
  L786a:
    7870: if (S2.bit0 == 0) goto L7880
    7878: if (lv_mode != 0x1) goto L7880
    787c: state = 0xb
  L7880:
    7880: goto L78cc
  L7882:
    7888: if (B0l != 0x1) goto L78ac
    7892: if (state & 0x7 != 0x5) goto L78ac
    7898: if (mf815 != 0) goto L78ac
    789c: retry_class = 0x3
    78a2: retry_code = 0x1
    78a8: L0 = 0x0
    78aa: goto L78cc
  L78ac:
    78b2: if (B0l != 0x1) goto L78cc
    78ba: if (mf847 != 0x1) goto L78cc
    78be: retry_class = 0x4
    78c4: retry_code = 0x20
    78ca: L0 = 0x0
  L78cc:
    78cc: goto L799c
  L78d0:
    78d2: mf7c5 = 0x0
    78d6: mf7c4 = 0x0
    78de: if (vacuum == 0) goto L790c
    78e6: mf7c6 = mf7c6 + 1
    78ec: if (mf7c6 + 1 <u 0x2) goto L7908
    78f0: vacuum = 0x0
    78f4: mf7c6 = 0x0
    78fe: if (S2.bit2 == 0) goto L7908
    7904: r6 = send(0x7730)
  L7908:
    7908: goto L799c
  L790c:
    7910: if (B0l != 0) goto L794c
    7918: if (dp_ready != 0x1) goto L794c
    7920: if (S2.bit0 == 0) goto L792c
    7924: if (S2.bit0 == 0) goto L7934
    792a: if (lv_mode != 0) goto L7934
  L792c:
    792e: state = 0x3
    7932: goto L794a
  L7934:
    793a: if (S2.bit0 == 0) goto L794a
    7942: if (lv_mode != 0x1) goto L794a
    7946: state = 0xb
  L794a:
    794a: goto L799c
  L794c:
    7952: if (B0l != 0x1) goto L799c
    795c: if (state & 0x7 != 0x3) goto L797a
    7966: if (w:mf808.w <=u 4200) goto L797a
    796a: fault_class = 0x2
    7970: fault_code = 0x5
    7976: L0 = 0x0
    7978: goto L799c
  L797a:
    7982: if (state & 0x7 != 0x5) goto L799c
    798a: if (ht_flag != 0x2) goto L799c
    798e: fault_class = 0x2
    7994: fault_code = 0x6
    799a: L0 = 0x0
  L799c:
    79a2: if (gauge <u 0xfe) goto L79b4
    79a6: fault_code = 0x9
    79ac: fault_class = 0x1
    79b2: L0 = 0x0
  L79b4:
    79c6: return

// ==== 79c8 sub_79c8  callers: NONE
    79da: L16 = 0x1
    79e2: P9DR = (P9DR & 0xf8) | 0x1
    79e8: if (P3DR.bit0 != 0) goto L79ee
    79ea: goto L7aba
  L79ee:
    79f0: mf7c8 = 0x0
    79f8: if (dp_temp != 0) goto L7a18
    7a00: mf7c9 = mf7c9 + 1
    7a06: if (mf7c9 + 1 <u 0x2) goto L7a14
    7a0a: dp_temp = 0x1
    7a10: mf7c9 = 0x0
  L7a14:
    7a14: goto L7aa0
  L7a18:
    7a1a: if (r6l != 0x1) goto L7a64
    7a20: if (Al != 0) goto L7a30
    7a24: dp_ready = 0x1
    7a2a: mf7f6 = 0x2
    7a2e: goto L7a62
    7a30: r6l = 0x2
  L7a30:
    7a32: if (r6l != 0x1) goto L7a62
    7a3c: if (w:mf804.w <u 9000) goto L7a62
    7a40: dp_ready = 0x1
    7a46: mf804.w = 0x0
    7a4a: mf806.w = 0x0
    7a52: if (vent_req != 0) goto L7a5c
    7a56: mf7f6 = 0x2
    7a5a: goto L7a62
  L7a5c:
    7a5e: mf7f6 = 0x0
  L7a62:
    7a62: goto L7aa0
  L7a64:
    7a66: if (r6l != 0x2) goto L7aa0
    7a70: if (w:mf806.w <u 9000) goto L7aa0
    7a74: dp_ready = 0x1
    7a7a: mf804.w = 0x0
    7a7e: mf806.w = 0x0
    7a86: if (vent_req != 0) goto L7a90
    7a8a: mf7f6 = 0x2
    7a8e: goto L7a96
  L7a90:
    7a92: mf7f6 = 0x0
  L7a96:
    7a98: fault_class = 0x0
    7a9c: fault_code = 0x0
  L7aa0:
    7aa6: if (vent_req != 0x1) goto L7ab6
    7aae: if (mf7f7 == 0x2) goto L7ab6
    7ab2: mf7f7 = 0x1
  L7ab6:
    7ab6: goto L7b50
  L7aba:
    7abc: mf7c9 = 0x0
    7ac4: if (dp_temp != 0) goto L7ae0
    7ace: if (w:mf804.w <=u 18000) goto L7ade
    7ad2: fault_class = 0x3
    7ad6: fault_code = 0x3
    7adc: L16 = 0x0
  L7ade:
    7ade: goto L7b3e
  L7ae0:
    7ae2: if (r6l != 0x1) goto L7b20
    7aea: mf7c8 = mf7c8 + 1
    7af0: if (mf7c8 + 1 <u 0x2) goto L7b1e
    7af4: dp_temp = 0x2
    7afa: dp_ready = 0x0
    7afe: mf829 = 0x0
    7b02: mf82a = 0x0
    7b06: mf82b = 0x0
    7b0c: fault_class = 0x3
    7b12: fault_code = 0x2
    7b18: mf7c8 = 0x0
    7b1c: L16 = 0x0
  L7b1e:
    7b1e: goto L7b3e
  L7b20:
    7b22: if (r6l != 0x2) goto L7b3e
    7b2c: if (w:mf806.w <=u 9000) goto L7b3e
    7b30: fault_class = 0x3
    7b36: fault_code = 0x4
    7b3c: L16 = 0x0
  L7b3e:
    7b42: if (vent_req != 0) goto L7b50
    7b46: mf80a.w = 0x0
    7b4c: mf7f6 = 0x1
  L7b50:
    7b62: return

// ==== 7b64 sub_7b64  callers: NONE
    7b76: sp op
    7b80: r6 = r7
    7b80: r5 = 0x9ef2
  L7b80:
    7b82: *(r6).w = *(r5).w
    7b88: if (r3l + 0xff != 0) goto L7b80
    7b96: r5 = 0x9efc
    7b96: r6h = hi(r7) + 0x0 +C
    7b96: r6l = lo(r7) + 0xa
  L7b96:
    7b98: *(r6).w = *(r5).w
    7b9e: if (r3l + 0xff != 0) goto L7b96
    7bac: r5 = 0x9f06
    7bac: r6h = hi(r7) + 0x0 +C
    7bac: r6l = lo(r7) + 0x14
  L7bac:
    7bae: *(r6).w = *(r5).w
    7bb4: if (r3l + 0xff != 0) goto L7bac
    7bc2: r5 = 0x9f10
    7bc2: r6h = hi(r7) + 0x0 +C
    7bc2: r6l = lo(r7) + 0x1e
  L7bc2:
    7bc4: *(r6).w = *(r5).w
    7bca: if (r3l + 0xff != 0) goto L7bc2
    7bd2: P9DR = (P9DR & 0xf8) | 0x1
    7be6: B15 = P3DR & 0xc
    7bea: B13l = (ofs20[state + r7]) ^ (P3DR & 0xc)
    7bf4: P9DR = (P9DR & 0xf8) | 0x2

// ==== 7e02 sub_7e02  callers: 0914

// ==== 7e38 fault_handler  callers: 08e8

// ==== 7f38 sub_7f38  callers: 08f4
  L8000:
    8002: if (r6l.bit2 == 0) goto L800a
    8006: host_ht_ok = 0x1
  L800a:
    8012: if (w:B2 != 16897) goto L8030
    801a: if (S2.bit2 == 0) goto L802c
    801e: host_reply = 0xff
    8026: r6 = send(0x42ff)
    802a: goto L8030
  L802c:
    802c: r6 = sub_1546(r6)
  L8030:
    8038: if (w:B2 != 17138) goto L8048
    8040: if (mf814 != 0x1) goto L8048
    8044: host_reply = 0x0
  L8048:
    8050: if (w:B2 != 17140) goto L806e
    8058: if (mf814 != 0x1) goto L8062
    805c: host_reply = 0x1
    8060: goto L806e
  L8062:
    8068: if (S2.bit2 == 0) goto L806e
    806a: r6 = sub_1546({r6h:S2})
  L806e:
    8076: if (w:B2 != 17153) goto L808e
    807e: if (S2.bit2 == 0) goto L808a
    8084: r6 = send(0x43ff)
    8088: goto L808e
  L808a:
    808a: r6 = sub_1672(r6)
  L808e:
    809a: if (w:lo(B2) & 0xf0 != 17184) goto L80ba
    80a0: B4 = B0l
    80a4: r6 = sub_9058({(hi(B2) & 0xff) - 0x43 -C:B0l})
    80aa: B4l = r6l
    80b6: r6 = send({0x0 | 0x43:r6l | 0x20})
  L80ba:
    80c2: if (w:B2 != 17396) goto L80d0
    80ca: if (S2.bit2 == 0) goto L80d0
    80cc: r6 = sub_1672({hi(B2) - 0x43 -C:S2})
  L80d0:
    80d8: if (w:B2 != 17408) goto L80f8
    80e0: if (S2.bit2 == 0) goto L80f2
    80e4: mf84c = 0x0
    80ec: r6 = send(0x44ff)
    80f0: goto L80f8
  L80f2:
    80f4: r6 = sub_1736({r6h:0x0})
  L80f8:
    8100: if (w:B2 != 17409) goto L8120
    8108: if (S2.bit2 == 0) goto L811a
    810c: mf84c = 0x1
    8114: r6 = send(0x44ff)
    8118: goto L8120
  L811a:
    811c: r6 = sub_1736({r6h:0x1})
  L8120:
    8128: if (w:B2 != 17650) goto L8130
    812c: mf84c = 0xff
  L8130:
    8138: if (w:B2 != 17652) goto L8150
    8140: if (S2.bit2 == 0) goto L8150
    8146: r6 = sub_1736({hi(B2) - 0x44 -C:mf84c})
    814c: mf84c = 0xff
  L8150:
    8158: if (w:B2 != 17665) goto L8170
    8160: if (S2.bit2 == 0) goto L816c
    8166: r6 = send(0x45ff)
    816a: goto L8170
  L816c:
    816c: r6 = sub_184c(r6)
  L8170:
    8178: if (w:B2 != 17908) goto L8186
    8180: if (S2.bit2 == 0) goto L8186
    8182: r6 = sub_184c({hi(B2) - 0x45 -C:S2})
  L8186:
    818e: if (w:B2 != 17921) goto L81a6
    8196: if (S2.bit2 == 0) goto L81a2
    819c: r6 = send(0x46ff)
    81a0: goto L81a6
  L81a2:
    81a2: r6 = sub_18da(r6)
  L81a6:
    81ae: if (w:B2 != 18164) goto L81bc
    81b6: if (S2.bit2 == 0) goto L81bc
    81b8: r6 = sub_18da({hi(B2) - 0x46 -C:S2})
  L81bc:
    81c4: if (w:B2 != 25599) goto L81cc
    81c8: r6 = sub_8364({hi(B2) - 0x63 -C:0x1})
  L81cc:
    81d4: if (w:B2 != 25855) goto L81dc
    81d8: r6 = sub_872a({hi(B2) - 0x64 -C:0x1})
  L81dc:
    81e4: if (w:B2 != 26111) goto L81ea
    81e6: r6 = sub_899a({hi(B2) - 0x65 -C:lo(B2)})
  L81ea:
    81f2: if (w:B2 != 28453) goto L81f8
    81f4: r6 = sub_895c({hi(B2) - 0x6f -C:lo(B2)})
  L81f8:
    8200: if (w:B2 != 29696) goto L8210
    8204: mf83f = 0x0
    820c: r6 = send(0x7402)
  L8210:
    8218: if (w:B2 != 29697) goto L8228
    821c: mf83f = 0x1
    8224: r6 = send(0x7404)
  L8228:
    8230: if (w:B2 != 30527) goto L824c
    8238: if (vacuum != 0x2) goto L8244
    823e: r6 = send(0x7731)
    8242: goto L824c
  L8244:
    8248: r6 = send(0x7730)
  L824c:
    8254: if (w:B2 != 30688) goto L825c
    8258: mf84b = 0x0
  L825c:
    8264: if (w:B2 != 30689) goto L826c
    8268: mf84b = 0x1
  L826c:
    8274: if (w:B2 != 30705) goto L82a4
    827c: if (S2.bit1 != 0) goto L828a
    8280: if (S2.bit3 == 0) goto L8298
    8288: if (stage_type != 0x1) goto L8298
  L828a:
    828c: fault_class = 0x6
    8292: fault_code = 0x42
    8296: goto L82a4
  L8298:
    829a: fault_class = 0x6
    82a0: fault_code = 0x41
  L82a4:
    82aa: if (B0 != 0x78) goto L82ca
    82b0: B4 = B0l
    82b4: r6 = sub_90cc({r6h:B0l})
    82ba: B4l = r6l
    82c6: r6 = send({0x0 | 0x78:r6l | 0x80})
  L82ca:
    82d0: if (L-1 != 0x4) goto L8324
    82da: if (w:B2 != 28932) goto L8302
    82e0: if (B3 != 0) goto L82f0
    82e4: mf800 = 0x2
    82ea: mf848 = 0x1
    82ee: goto L8302
    82f0: r6h = hi(B3)
    82f0: r6l = 0x1
  L82f0:
    82f4: if (w:r6l != 1) goto L8302
    82f8: mf800 = 0x1
    82fe: mf848 = 0x0
  L8302:
    830a: if (w:B2 != 29061) goto L8324
    8314: if (w:B3 != 1) goto L831e
    8318: mf848 = 0x0
    831c: goto L8324
  L831e:
    8320: mf848 = 0x1
  L8324:
    8328: sp op
    8338: return

// ==== 833a sub_833a  callers: 092a
    834a: r6 = sub_8364({r6h:0x0})
    8350: r6 = sub_872a({r6h:0x0})
    8362: return

// ==== 8364 sub_8364  callers: 81c8 834a
    8378: if (Al == 0x1) goto L837e
    837a: goto L8492
  L837e:
    8382: if (lv_mode != 0) goto L838e
    8388: r6 = send(0x4402)
    838c: goto L8396
  L838e:
    8392: r6 = send(0x4404)
  L8396:
    839e: if (state & 0x7 != 0x1) goto L83a8
    83a4: r6 = send(0x6301)
  L83a8:
    83b0: if (state & 0x7 != 0x3) goto L83ba
    83b6: r6 = send(0x6302)
  L83ba:
    83c2: if (state & 0x7 != 0x5) goto L8406
    83ca: if (flag_84d != 0x1) goto L83ec
    83d0: if (airlock_contact != 0) goto L83ec
    83d6: if (mf847 != 0) goto L83e2
    83dc: r6 = send(0x6300)
    83e0: goto L83ea
  L83e2:
    83e6: r6 = send(0x6306)
  L83ea:
    83ea: goto L8406
  L83ec:
    83f2: if (ht_flag == 0x1) goto L83fe
    83f8: r6 = send(0x6303)
    83fc: goto L8406

// ==== 872a sub_872a  callers: 81d8 8350
  L8802:
    8802: r6 = send(r6)
    880c: if (fault_class != 0x5) goto L8822
    8814: if (fault_code == 0x19) goto L881a
    8818: if (fault_code != 0x42) goto L8822
  L881a:
    881e: r6 = send(0x6407)
  L8822:
    8828: if (fault_class != 0x6) goto L8832
    882e: r6 = send(0x6409)
  L8832:
    8832: goto L894c
  L8836:
    8840: if (fault_class != mf7d4) goto L8852
    884c: if (fault_code != mf7d5) goto L8852
    884e: goto L893c
  L8852:
    8858: if (fault_class != 0x1) goto L888c
    8860: if (fault_code != 0x1) goto L886c
    8866: r6 = send(0x6401)
    886a: goto L888c
  L886c:
    886e: if (r6l == 0x7) goto L8874
    8872: if (r6l != 0x8) goto L887e
  L8874:
    8878: r6 = send(0x6405)
    887c: goto L888c
  L887e:
    8888: r6 = send({0x0 + 0x64 +C:r6l + 0x80})
  L888c:
    8892: if (fault_class != 0x2) goto L88b2
    889a: if (fault_code == 0x15) goto L88a0
    889e: if (fault_code != 0x16) goto L88aa
  L88a0:
    88a4: r6 = send(0x6407)
    88a8: goto L88b2
  L88aa:
    88ae: r6 = send(0x6404)
  L88b2:
    88b8: if (fault_class != 0x3) goto L88de
    88c0: if (fault_code != 0x2) goto L88ca
    88c6: r6 = send(0x6402)
  L88ca:
    88d0: if (fault_code == 0x3) goto L88d6
    88d4: if (fault_code != 0x4) goto L88de
  L88d6:
    88da: r6 = send(0x6403)
  L88de:
    88e4: if (fault_class != 0x4) goto L8910
    88ec: if (fault_code != 0x17) goto L88f6
    88f2: r6 = send(0x6407)
  L88f6:
    88fc: if (fault_code != 0x18) goto L8910
    8902: r6 = send(0x6408)
    8908: fault_class = 0x0
    890c: fault_code = 0x0
  L8910:
    8916: if (fault_class != 0x5) goto L892c
    891e: if (fault_code == 0x19) goto L8924
    8922: if (fault_code != 0x42) goto L892c
  L8924:
    8928: r6 = send(0x6407)
  L892c:
    8932: if (fault_class != 0x6) goto L893c
    8938: r6 = send(0x6409)
  L893c:
    8940: mf7d4 = fault_class
    8948: mf7d5 = fault_code
    894c: r6l = fault_code
  L894c:
    895a: return

// ==== 895c sub_895c  callers: 81f4
    8980: r6 = sub_955c(0xef25, 0x200, 0x701, 0x410)
    8998: return

// ==== 899a sub_899a  callers: 81e6
    89b2: r6 = send({0x0 + 0x65 +C:S2 + 0x0})
    89c4: return

// ==== 89c6 sub_89c6  callers: NONE
    89da: mf828 = mf828 + 1
    89ec: return

// ==== 89ee sub_89ee  callers: NONE
    8a02: mf829 = mf829 + 1
    8a08: timer_busy = 0x0
    8a1a: return

// ==== 8a1c sub_8a1c  callers: NONE
    8a30: mf82a = mf82a + 1
    8a36: timer_busy = 0x0
    8a48: return

// ==== 8a4a sub_8a4a  callers: NONE
    8a5e: mf82b = mf82b + 1
    8a64: timer_busy = 0x0
    8a76: return

// ==== 8a78 sub_8a78  callers: NONE
    8a8c: if (timer_busy != 0x1) goto L8a98
    8a90: step_go = 0x0
    8a94: timer_busy = 0x0
  L8a98:
    8aa6: return

// ==== 8aa8 sub_8aa8  callers: NONE
    8ab8: timer_busy = 0x0
    8abc: mf818 = 0x0
    8ace: return

// ==== 8ad0 sub_8ad0  callers: NONE
    8ae4: ticks_84f = ticks_84f + 1
    8aea: timer_busy = 0x0
    8afc: return

// ==== 8afe sub_8afe  callers: NONE
    8b14: if (mf83b == 0x1) goto L8b1a
    8b16: goto L8c20
  L8b1a:
    8b22: mf83b = 0x0
    8b28: asm: bld #7,r5l
    8b30: mf7a0[{r5h - r5h -C:mf7dc + 1}] = mf82c
    8b34: asm: bld #7,r5l
    8b3c: mf780[{(r5h - r5h -C) - (r5h - r5h -C) -C:mf7dc + 1}] = mf82d
    8b40: asm: bld #7,r5l
    8b48: mf790[{((r5h - r5h -C) - (r5h - r5h -C) -C) - ((r5h - r5h -C) - (r5h - r5h -C) -C) -C:mf7dc + 1}] = mf82e
    8b4c: mf7dc = mf7dc + 1
    8b52: if (mf7dc + 1 >=s 0xf) goto L8b58
    8b54: goto L8c20
  L8b58:
    8b5a: mf7dc = 0xff
    8b60: L16 = 0x0
  L8b62:
    8b66: if (L16 >=s 0x10) goto L8bb0
    8b68: asm: bld #7,r6l
    8b78: mf7da.w = mf7da.w + (mf7a0[{r6h - r6h -C:L16}])
    8b7e: asm: bld #7,r6l
    8b8e: mf7d6.w = mf7d6.w + (mf780[{0x0 - 0x0 -C:L16}])
    8b94: asm: bld #7,r6l
    8ba4: mf7d8.w = mf7d8.w + (mf790[{0x0 - 0x0 -C:L16}])
    8bac: L16 = L16 + 1
    8bae: goto L8b62
  L8bb0:
    8bb6: r6 = mf7da.w
    8bb6: r5l = 0x4
  L8bb6:
    8bbc: if (r5l - 1 != 0) goto L8bb6
    8bbe: gauge = rotxr(r6l)
    8bc4: mf7da.w = 0x0
    8bce: r5l = 0x4
    8bce: r6 = mf7d6.w
  L8bce:
    8bd4: if (r5l - 1 != 0) goto L8bce
    8bd6: mf830 = rotxr(r6l)
    8bdc: mf7d6.w = 0x0
    8be6: r5l = 0x4
    8be6: r6 = mf7d8.w
  L8be6:
    8bec: if (r5l - 1 != 0) goto L8be6
    8bee: mf831 = rotxr(r6l)
    8bf4: mf7d8.w = 0x0
    8bf8: L16 = 0x0
    8bfe: if (L16 >=s 0x10) goto L8c20

// ==== 8cd2 sub_8cd2  callers: 0922

// ==== 8cfc sub_8cfc vec_ADI  callers: NONE

// ==== 8d3c sub_8d3c  callers: 225a 2ad0

// ==== 8e3c sub_8e3c  callers: 5978

// ==== 8f58 sub_8f58  callers: 5982
  L9000:
    9004: r6 = start_timer_10ms(0x6e0a)
    900e: timer_busy = 0x1
    9012: goto L9048
    9014: r6l = 0x1
  L9014:
    9016: if (r6l != 0x5) goto L9038
    9028: r6 = start_timer_10ms(0x8aa8)
    9032: timer_busy = 0x1
    9036: goto L9048
    9038: r6l = 0x1
  L9038:
    903a: if (r6l <u 0x6) goto L9048
    903e: mf819 = 0x1
    9044: mf818 = 0x0
  L9048:
    9056: return

// ==== 9058 sub_9058  callers: 80a4
    906a: L16 = 0x2
    9072: if (S2.bit0 == 0) goto L90b2
    907c: if (state & 0x7 != 0x7) goto L9092
    9082: if (state_done != 0) goto L9092
    908a: if (vent_option != 0x1) goto L9090
    908e: L16 = 0x4
  L9090:
    9090: goto L90b0
  L9092:
    9098: if (Al != 0x20) goto L90a2
    909c: vent_option = 0x0
    90a0: goto L90b0
    90a2: r6l = 0x0
  L90a2:
    90a4: if (r6l != 0x21) goto L90b0
    90a8: vent_option = 0x1
    90ae: L16 = 0x4
  L90b0:
    90b0: goto L90b8
  L90b2:
    90b4: vent_option = 0x0
  L90b8:
    90ca: return

// ==== 90cc sub_90cc  callers: 82b4
    90de: L16 = 0x0
    90e4: if (mf825 != 0) goto L9128
    90ec: if (airlock_contact != 0x1) goto L9128
    90f2: if (Al == 0) goto L90fc
    90f6: if (Al == 0x2) goto L90fc
    90fa: if (Al != 0x4) goto L9102
  L90fc:
    90fe: L16 = 0x1
    9100: goto L9128
    9102: r6l = 0x1
  L9102:
    9104: if (r6l != 0x1) goto L9114
    910c: if (S2.bit3 == 0) goto L9114
    9110: L16 = 0x1
    9112: goto L9128
  L9114:
    911a: if (Al != 0x3) goto L9128
    9122: if (S2.bit4 == 0) goto L9128
    9126: L16 = 0x1
  L9128:
    912c: if (L16 != 0x1) goto L9136
    9132: stage_type = Al
  L9136:
    914a: return

// ==== 914c sub_914c  callers: NONE
    9164: if (mf863 <=u mf866) goto L916c
    9168: A = mf863 - mf866
    916a: r6l = mf863 - mf866
    916a: goto L9174
    916c: r6l = mf863 - mf866
    916c: r5l = mf866
  L916c:
    9172: A = 0x10 - (r5l - r6l)
    9174: r6l = 0x10 - (r5l - r6l)
  L9174:
    9176: if (r6l != 0) goto L917c
    917a: A = 0x10
  L917c:
    9180: if (A <u 0x2) goto L9188
    9184: A = A + 0xfe
    9186: r6l = A + 0xfe
    9186: goto L918c
  L9188:
    918a: A = 0x0
    918c: r6l = 0x0
  L918c:
    919a: return

// ==== 919c sub_919c  callers: 91e6
    91ac: A = 0xff
    91b8: if (mf8b0 == mf8b1) goto L91be
    91bc: A = 0x0
  L91be:
    91ce: return

// ==== 91d0 sub_91d0  callers: NONE
    91e4: L18 = 0x0
    91e6: r6 = sub_919c({r6h:0x0})
    91ea: L17 = r6l
    91f0: if (r6l == 0) goto L91f6
    91f2: goto L92b8
  L91f6:
    9200: L17 = mf889[mf8b0]
  L9204:
    920c: if (L18 >=u L17) goto L9248
    9218: if (mf8b0 == mf8b1) goto L9248
    921c: mf8b0 = mf8b0 + 1
    9222: if (mf8b0 + 1 != 0x20) goto L922a
    9226: mf8b0 = 0x0
  L922a:
    923e: *({hi(A) + 0x0 +C:lo(A) + L18}) = mf889[mf8b0]
    9244: L18 = L18 + 1
    9246: goto L9204
  L9248:
    924e: mf8b0 = mf8b0 + 1
    9254: if (mf8b0 + 1 != 0x20) goto L925c
    9258: mf8b0 = 0x0
  L925c:
    925e: L18 = 0x1
    9262: L16 = 0x0
  L9266:
    926e: if (L18 >u L17) goto L92b6
    92a0: ofs4[(L16 + L16) + A].w = {(mffff[{hi(A) + 0x0 +C:lo(A) + L18}]) | 0x0:0x0 | (*({hi(A) + 0x0 +C:lo(A) + L18}))}
    92a8: L18 = L18 + 0x2
    92b0: L16 = L16 + 1
    92b4: goto L9266
  L92b6:
    92b6: goto L92fa
  L92b8:
    92ba: L18 = 0x0
  L92bc:
    92c0: if (L18 >u 0x4) goto L92d8
    92ce: *({hi(A) + 0x0 +C:lo(A) + L18}) = 0x0
    92d4: L18 = L18 + 1
    92d6: goto L92bc
  L92d8:
    92da: L18 = 0x0
  L92dc:
    92e0: if (L18 >u 0x2) goto L92fa
    92ee: ofs4[(L18 + L18) + A].w = 0x0
    92f6: L18 = L18 + 1
    92f8: goto L92dc
  L92fa:
    9310: return

// ==== 9312 send  callers: 11b6 11c0 124a 182e 1838 18ac 18b6 18c6 1950 195a 41e2 42e4 5194 5296 780e 783a 7904 8026 8084 80b6 80ec 8114 8166 819c 820c 8224 823e 8248 82c6 8388 8392 83a4 83b6 83dc 83e6 83f8 8802 881e 882e 8866 8878 8888 88a4 88ae 88c6 88da 88f2 8902 8928 8938 89b2
    9328: L17 = A
    9330: L16 = Al
    933c: r6 = sub_946c({hi(r7 + 1):0x2}, r7 + 1)
    9342: L18 = r6l
    9356: return

// ==== 9358 sub_9358  callers: NONE
    9366: asm: orc #h80,ccr
    936c: mf8ad = Al
    9372: mf8ac = 0x0
    9378: SMR0 = 0x2
    937c: BRR0 = 0x1
    9382: if (SSR0 & 0xf8 == 0) goto L938e
    9386: Al = RDR0
    938c: SSR0 = 0x87
  L938e:
    9390: mf8a9 = 0x0
    9394: mf865 = 0x0
    9398: mf8b0 = 0x0
    939c: mf8b1 = 0x0
    93a0: mf863 = 0x0
    93a4: mf866 = 0x0
    93aa: mf888 = 0xff
    93b0: mf8af = 0xfa
    93ba: if (mf8ad != 0x20) goto L93d0
    93c2: P2DR = (P2DR & 0x3f) | 0x40
    93c6: mf862 = 0x0
    93ca: mf8ae = 0x0
    93ce: goto L93e0
  L93d0:
    93d4: P2DR = P2DR & 0x3f
    93d8: mf862 = 0x1
    93dc: mf8ae = 0x1
  L93e0:
    93e2: SCR0 = 0xf0
    93e4: asm: andc #h7f,ccr
    93f4: return

// ==== 93f6 sub_93f6  callers: NONE

// ==== 9414 send_with_value  callers: 6a74 6b18

// ==== 946c sub_946c  callers: 933c

// ==== 955c sub_955c  callers: 8980

// ==== 95d2 sub_95d2 vec_TXI0  callers: NONE
  L9800:
    9802: if (r6l != 0xfa) goto L980c
    9806: L0 = 0xfa
    9808: goto L98c0
    980c: r6l = 0xfa
  L980c:
    980e: if (r6l != 0xfc) goto L981a
    9814: L0 = mf8ac
    9816: goto L98c0
    981a: r6l = mf8ac
  L981a:
    981c: if (r6l == 0xf1) goto L9822
    981e: goto L98b8
  L9822:
    9828: mf8ae = mf8ae - 1
    9830: if (mf867 != 0) goto L9852
    9834: L0 = 0xf1
    9842: mf864 = mf852[mf863] + 0x2
    9846: mf865 = mf863
    984c: mf8ab = 0x0
    9850: goto L98a2
  L9852:
    9856: if (mf864 == 0) goto L988c
    9868: mf8ab = mf852[mf865] + mf8ab
    9874: L0 = mf852[mf865]
    987c: mf865 = mf865 + 1
    9882: if (mf865 + 1 <u 0x10) goto L988a
    9886: mf865 = 0x0
  L988a:
    988a: goto L98a2
  L988c:
    9896: L0 = 0x0 - mf8ab
    989e: mf8ae = mf8ae + 1
  L98a2:
    98a8: mf867 = mf867 + 1
    98b2: mf864 = mf864 - 1
    98b6: goto L98c0
    98b8: r6l = mf864 - 1
  L98b8:
    98ba: if (r6l != 0xf9) goto L98c0
    98be: L0 = 0xf9
  L98c0:
    98c6: mf8ae = mf8ae + 1
    98cc: TDR0 = L0
    98ce: SCR0.7 = 1
    98d2: goto L99d6
    98d6: r6l = L0
  L98d6:
    98d8: mf8ae = r6l + 1
    98de: if (r6l + 1 >u 0x5) goto L98e4
    98e0: goto L99ce
  L98e4:
    98e8: P2DR = P2DR & 0x3f
    98f0: if (mf8af != 0xfa) goto L9950
    98f8: if (mf8ad != 0x20) goto L9938
    98fc: mf8ae = 0x0
    9900: mf862 = 0x0
    9908: if (mf8b2 != 0) goto L9918
    990c: mf8af = 0xfb
    9912: mf864 = 0x1
    9916: goto L9936
    9918: r6l = 0x1
  L9918:
    991a: mf8b2 = r6l + 1
    9920: if (r6l + 1 <=u 0xa) goto L992a
    9924: mf8b2 = 0x0
    9928: goto L9936
  L992a:
    992c: mf8af = 0xfe
    9932: mf864 = 0x0
  L9936:
    9936: goto L9944
  L9938:
    993a: mf862 = 0x1
    9940: mf8ae = 0x66
  L9944:
    9946: mf8ac = 0x0
    994a: SCR0.7 = 1
    994e: goto L99c8
    9950: r6l = 0x0
  L9950:
    9952: if (r6l != 0xfb) goto L9966
    9956: mf8ae = 0xc
    995c: mf862 = 0x1
    9960: SCR0.7 = 1
    9964: goto L99c8
    9966: r6l = 0x1
  L9966:
    9968: if (r6l != 0xfe) goto L997c
    996c: mf8ae = 0x34
    9972: mf862 = 0x1
    9976: SCR0.7 = 1
    997a: goto L99c8
    997c: r6l = 0x1
  L997c:
    997e: if (r6l != 0xfc) goto L9998
    9982: mf8af = 0xf3
    9988: mf862 = 0x1
    998e: mf8ae = 0xc
    9992: SCR0.7 = 1
    9996: goto L99c8
    9998: r6l = 0xc
  L9998:
    999a: if (r6l != 0xf1) goto L99b4
    999e: mf8ae = 0xc
    99a4: mf8af = 0xf0
    99aa: mf862 = 0x1
    99ae: SCR0.7 = 1
    99b2: goto L99c8
    99b4: r6l = 0x1
  L99b4:
    99b6: if (r6l != 0xf9) goto L99c4
    99ba: mf8af = 0xf3
    99be: SCR0.4 = 1
    99c2: goto L99c8
  L99c4:
    99c4: SCR0.4 = 1
  L99c8:
    99ca: TDR0 = L0
    99cc: goto L99d6
  L99ce:
    99d0: TDR0 = L0
    99d2: SCR0.7 = 1
  L99d6:
    99d6: asm: orc #h80,ccr
    99d8: SSR0.7 = 0
    99dc: asm: andc #h7f,ccr
    99ee: return

// ==== 99f0 sub_99f0 vec_ERI0  callers: NONE
    9a06: mf889[mf8a9] = RDR0
    9a0e: if (SSR0 & 0x38 == 0) goto L9a28
    9a14: SSR0 = SSR0 & 0xc7
    9a1c: mf8a9 = mf8b1
    9a24: mf889[mf8b1] = 0x0
  L9a28:
    9a28: SSR0.6 = 0
    9a3a: mf8ab = mf889[{r6h:mf8a9}] + mf8ab
    9a42: if (mf862 == 0) goto L9a4e
    9a4a: mf8ae = mf8ae + 1
  L9a4e:
    9a58: if (mf8a9 == mf8b1) goto L9a5e
    9a5a: goto L9dd8
  L9a5e:
    9a64: if (mf888 == 0xff) goto L9a6a
    9a66: goto L9dd8
  L9a6a:
    9a72: if (mf889[{r6h:mf8a9}] != 0) goto L9a78
    9a74: goto L9dd8
  L9a78:
    9a7a: mf8ab = 0x0
    9a80: mf8ae = 0x34
    9a86: mf862 = 0x1
    9a94: if (mf889[{r6h:mf8a9}] != 0xfa) goto L9ae6
    9a9c: if (mf8af == 0xf4) goto L9ae6
    9aa0: mf8ac = 0x0
    9aa4: mf864 = 0x0
    9aa8: mf865 = 0x0
    9ab2: if (mf8ad != 0x20) goto L9ace
    9ab6: mf8ae = 0x0
    9aba: mf862 = 0x0
    9ac0: mf8af = 0xfa
    9ac6: TDR0 = 0x0
    9ac8: SCR0.7 = 1
    9acc: goto L9ae2
  L9ace:
    9ad2: if (mf8b2 != 0) goto L9adc
    9ad6: mf8af = 0xf5
    9ada: goto L9ae2
  L9adc:
    9ade: mf8af = 0xfd
  L9ae2:
    9ae2: goto L9dd8
  L9ae6:
    9aec: if (mf8af != 0xf3) goto L9b46
    9afc: if (mf889[{r6h:mf8a9}] != mf8ad) goto L9b2a
    9b08: if (mf863 != mf866) goto L9b12
    9b0c: mf8af = 0xfc
    9b10: goto L9b18
  L9b12:
    9b14: mf8af = 0xf1
  L9b18:
    9b1a: mf8ae = 0x0
    9b1e: mf862 = 0x0
    9b22: TDR0 = 0x0
    9b24: SCR0.7 = 1
    9b28: goto L9b3c
  L9b2a:
    9b34: if (mf889[{r6h:mf8a9}] != 0xf1) goto L9b3c
    9b38: mf8af = 0xf4
  L9b3c:
    9b3e: mf8b2 = 0x1
    9b42: goto L9dd8
    9b46: r6l = 0x1
  L9b46:
    9b48: if (r6l != 0xfd) goto L9bac
    9b58: if (mf889[{r6h:mf8a9}] != mf8ad) goto L9b7c
    9b64: if (mf865 == mf8ad) goto L9b7a
    9b68: mf8ae = 0x0
    9b6c: mf862 = 0x0
    9b70: mf865 = mf8ad
    9b74: TDR0 = 0x0
    9b76: SCR0.7 = 1
  L9b7a:
    9b7a: goto L9ba8
  L9b7c:
    9b86: if (mf889[{r6h:mf8a9}] != 0xfe) goto L9b90
    9b8a: mf8af = 0xf3
    9b8e: goto L9ba8
  L9b90:
    9b9a: if (mf865 == mf8ad) goto L9ba8
    9ba4: mf8ac = mf889[{r6h:mf8a9}]
  L9ba8:
    9ba8: goto L9dd8
  L9bac:
    9bae: if (r6l != 0xf5) goto L9c1e
    9bba: if (mf889[{r6h:mf8a9}] != 0xfb) goto L9bcc
    9bc2: if (mf864 == 0xfd) goto L9bcc
    9bc6: mf864 = 0xfb
    9bca: goto L9c02
  L9bcc:
    9bd2: if (mf864 != 0xfb) goto L9c02
    9bd6: mf864 = 0x0
    9be8: if (mf889[{r6h:mf8a9}] != mf8ad) goto L9c02
    9bec: mf8ae = 0x0
    9bf0: mf862 = 0x0
    9bf6: mf864 = 0xfd
    9bfc: TDR0 = 0x0
    9bfe: asm: .word h7fda
