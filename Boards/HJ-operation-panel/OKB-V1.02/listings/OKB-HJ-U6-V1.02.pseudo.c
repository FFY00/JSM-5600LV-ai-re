/* Rough pseudo-C made by Output/Tools/h8pseudo.py: a reading aid only, check against the .asm. */

// ==== 0100 reset vec_RESET  callers: NONE
    0104: r6 = ram_init(r6)
    0108: goto main

// ==== 010c irq_disable  callers: 0b4c 0af2 0850 0290 02c6 0152 0188 09f4 0966 08d4 081c 0834 07aa 07da 0754 0786 0706 071e 068a 06c0 062e 0666 05a6 05be 052c 0560 04d2 0508 0494 049c 040a 043c 03b4 03e6 0364 037c 02ea 031e 0226 023e 01ac 01e2
    010c: asm: orc #h80,ccr
    010e: return

// ==== 0110 irq_enable  callers: 0b56 0b30 0884 0298 02ce 015a 0190 0a16 096e 08dc 083c 07b2 07e2 075c 078e 0726 0692 06c8 0636 066e 05c6 0534 0568 04da 0510 04a4 0412 0444 03bc 03ee 0384 02f2 0326 0246 01b4 01ea
    0110: asm: andc #h7f,ccr
    0112: return

// ==== 0114 tmr0_setup  callers: 0b04
    0114: r6 = save_regs(r6)
    011c: TMR0_TCR = lo(r0)
    011e: TMR0_TCSR = hi(r0)
    0120: TMR0_TCNT = lo(r1)
    0122: TMR0_TCORA = hi(r1)
    0128: TMR0_TCORB = B5l
    012a: r6 = restore_regs(r0)
    012e: return

// ==== 0130 tmr0a_start_task  callers: 0ab8
    0130: r6 = save_regs(r6)
    013e: if (B5 == 0) goto L0180
    0144: if (mfd84.w == 0) goto L0150
    014e: if (w:mfd84.w != 255) goto L0194
  L0150:
    0152: r6 = irq_disable({r6h:0x1})
    0156: TMR0_TCR.6 = 0
    015a: r6 = irq_enable(r6)
    015e: mfd80.w = r4
    0166: mfd82.w = 0x1
    016e: mfd84.w = B5
    0172: mfd86.w = r5
    0178: TMR0_TCNT = 0x0
    017a: TMR0_TCR.6 = 1
    017e: goto L0194
  L0180:
    0184: mfd84.w = 0x0
    0188: r6 = irq_disable({r6h:0x1})
    018c: TMR0_TCR.6 = 0
    0190: r6 = irq_enable(r6)
  L0194:
    0196: r6 = restore_regs(r6)
    019a: return

// ==== 019c tmr0a_start_task_unused  callers: NONE
    019c: r6 = save_regs(r6)
    01a8: if (B5 == 0) goto L01da
    01ac: r6 = irq_disable({r6h:0x1})
    01b0: TMR0_TCR.6 = 0
    01b4: r6 = irq_enable(r6)
    01b8: mfd80.w = r4
    01c0: mfd82.w = 0x1
    01c8: mfd84.w = B5
    01cc: mfd86.w = r5
    01d2: TMR0_TCNT = 0x0
    01d4: TMR0_TCR.6 = 1
    01d8: goto L01ee
  L01da:
    01de: mfd84.w = 0x0
    01e2: r6 = irq_disable({r6h:0x1})
    01e6: TMR0_TCR.6 = 0
    01ea: r6 = irq_enable(r6)
  L01ee:
    01f0: r6 = restore_regs(r6)
    01f4: return

// ==== 01f6 isr_tmr0a_key_scan_tick vec_CMI0A  callers: NONE
    0208: if (mfd80.w >s mfd82.w) goto L0234
    020e: r6 = *mfd86.w(mfd86.w)
    0218: if (w:mfd84.w >=s 255) goto L022e
    0220: mfd84.w = mfd84.w - 1
    0224: if (mfd84.w - 1 != 0) goto L022e
    0226: r6 = irq_disable(mfd84.w - 1)
    022a: TMR0_TCR.6 = 0
  L022e:
    0232: r6 = 0x1
    0232: goto L023a
  L0234:
    023a: r6 = mfd82.w + 1
  L023a:
    023a: mfd82.w = r6
    023e: r6 = irq_disable(r6)
    0242: TMR0_TCSR.6 = 0
    0246: r6 = irq_enable(r6)
    0252: return

// ==== 0254 tmr1_setup  callers: 0b16
    0254: r6 = save_regs(r6)
    025c: TMR1_TCR = lo(r0)
    025e: TMR1_TCSR = hi(r0)
    0260: TMR1_TCNT = lo(r1)
    0262: TMR1_TCORA = hi(r1)
    0268: TMR1_TCORB = B5l
    026a: r6 = restore_regs(r0)
    026e: return

// ==== 0270 tmr1a_start_task  callers: 0ac8
    0270: r6 = save_regs(r6)
    027e: if (B5 == 0) goto L02c0
    0284: if (mfd8c.w == 0) goto L0290
    028e: if (w:mfd8c.w != 255) goto L02d4
  L0290:
    0290: r6 = irq_disable(r6)
    0294: TMR1_TCR.6 = 0
    0298: r6 = irq_enable(r6)
    029c: mfd88.w = r4
    02a4: mfd8a.w = 0x1
    02ac: mfd8c.w = B5
    02b0: mfd8e.w = r5
    02b6: TMR1_TCNT = 0x0
    02b8: TMR1_TCR.6 = 1
    02be: r6l = 0x1
    02be: goto L02d4
  L02c0:
    02c2: mfd8c.w = 0x0
    02c6: r6 = irq_disable(r6)
    02ca: TMR1_TCR.6 = 0
    02ce: r6 = irq_enable(r6)
    02d4: r6l = 0x1
  L02d4:
    02d6: r6 = restore_regs(r6)
    02da: return

// ==== 02dc tmr1a_start_task_unused  callers: NONE
    02dc: r6 = save_regs(r6)
    02e8: if (B5 == 0) goto L0318
    02ea: r6 = irq_disable(r0)
    02ee: TMR1_TCR.6 = 0
    02f2: r6 = irq_enable(r6)
    02f6: mfd88.w = r5
    02fe: mfd8a.w = 0x1
    0306: mfd8c.w = B5
    030a: mfd8e.w = r6
    0310: TMR1_TCNT = 0x0
    0312: TMR1_TCR.6 = 1
    0316: goto L032a
  L0318:
    031a: mfd8c.w = 0x0
    031e: r6 = irq_disable(r6)
    0322: TMR1_TCR.6 = 0
    0326: r6 = irq_enable(r6)
  L032a:
    032e: r6 = restore_regs({r6h:0x1})
    0332: return

// ==== 0334 isr_tmr1a_joystick_tick vec_CMI1A  callers: NONE
    0346: if (mfd88.w >s mfd8a.w) goto L0372
    034c: r6 = *mfd8e.w(mfd8e.w)
    0356: if (w:mfd8c.w >=s 255) goto L036c
    035e: mfd8c.w = mfd8c.w - 1
    0362: if (mfd8c.w - 1 != 0) goto L036c
    0364: r6 = irq_disable(mfd8c.w - 1)
    0368: TMR1_TCR.6 = 0
  L036c:
    0370: r6 = 0x1
    0370: goto L0378
  L0372:
    0378: r6 = mfd8a.w + 1
  L0378:
    0378: mfd8a.w = r6
    037c: r6 = irq_disable(r6)
    0380: TMR1_TCSR.6 = 0
    0384: r6 = irq_enable(r6)
    0390: return

// ==== 0392 tmr0b_start_unused  callers: NONE
    0392: r6 = save_regs(r6)
    03a0: if (B5 == 0) goto L03de
    03a6: if (mfd94.w == 0) goto L03b2
    03b0: if (w:mfd94.w != 255) goto L03f2
  L03b2:
    03b4: r6 = irq_disable({r6h:0x1})
    03b8: TMR0_TCR.7 = 0
    03bc: r6 = irq_enable(r6)
    03c0: mfd90.w = r4
    03c8: mfd92.w = 0x1
    03d0: mfd94.w = B5
    03d4: mfd96.w = r5
    03d8: TMR0_TCR.7 = 1
    03dc: goto L03f2
  L03de:
    03e2: mfd94.w = 0x0
    03e6: r6 = irq_disable({r6h:0x1})
    03ea: TMR0_TCR.7 = 0
    03ee: r6 = irq_enable(r6)
  L03f2:
    03f4: r6 = restore_regs(r6)
    03f8: return

// ==== 03fa tmr0b_start_unused2  callers: NONE
    03fa: r6 = save_regs(r6)
    0406: if (B5 == 0) goto L0434
    040a: r6 = irq_disable({r6h:0x1})
    040e: TMR0_TCR.7 = 0
    0412: r6 = irq_enable(r6)
    0416: mfd90.w = r4
    041e: mfd92.w = 0x1
    0426: mfd94.w = B5
    042a: mfd96.w = r5
    042e: TMR0_TCR.7 = 1
    0432: goto L0448
  L0434:
    0438: mfd94.w = 0x0
    043c: r6 = irq_disable({r6h:0x1})
    0440: TMR0_TCR.7 = 0
    0444: r6 = irq_enable(r6)
  L0448:
    044a: r6 = restore_regs(r6)
    044e: return

// ==== 0450 isr_tmr0b_unused vec_CMI0B  callers: NONE
    0462: if (mfd90.w >s mfd92.w) goto L0484
    0468: r6 = *mfd96.w(mfd96.w)
    0472: if (w:mfd94.w >=s 255) goto L047e
    047a: mfd94.w = mfd94.w - 1
  L047e:
    0482: r6 = 0x1
    0482: goto L048a
  L0484:
    048a: r6 = mfd92.w + 1
  L048a:
    048a: mfd92.w = r6
    0492: if (mfd94.w != 0) goto L049c
    0494: r6 = irq_disable(mfd94.w)
    0498: TMR0_TCR.7 = 0
  L049c:
    049c: r6 = irq_disable(r6)
    04a0: TMR0_TCSR.7 = 0
    04a4: r6 = irq_enable(r6)
    04b0: return

// ==== 04b2 tmr1b_start_unused  callers: NONE
    04b2: r6 = save_regs(r6)
    04c0: if (B5 == 0) goto L0502
    04c6: if (mfd9c.w == 0) goto L04d2
    04d0: if (w:mfd9c.w != 255) goto L0516
  L04d2:
    04d2: r6 = irq_disable(r6)
    04d6: TMR1_TCR.7 = 0
    04da: r6 = irq_enable(r6)
    04de: mfd98.w = r4
    04e6: mfd9a.w = 0x1
    04ee: mfd9c.w = B5
    04f2: mfd9e.w = r5
    04f8: TMR1_TCNT = 0x0
    04fa: TMR1_TCR.7 = 1
    0500: r6l = 0x1
    0500: goto L0516
  L0502:
    0504: mfd9c.w = 0x0
    0508: r6 = irq_disable(r6)
    050c: TMR1_TCR.7 = 0
    0510: r6 = irq_enable(r6)
    0516: r6l = 0x1
  L0516:
    0518: r6 = restore_regs(r6)
    051c: return

// ==== 051e tmr1b_start_unused2  callers: NONE
    051e: r6 = save_regs(r6)
    052a: if (B5 == 0) goto L055a
    052c: r6 = irq_disable(r0)
    0530: TMR1_TCR.7 = 0
    0534: r6 = irq_enable(r6)
    0538: mfd98.w = r5
    0540: mfd9a.w = 0x1
    0548: mfd9c.w = B5
    054c: mfd9e.w = r6
    0552: TMR1_TCNT = 0x0
    0554: TMR1_TCR.7 = 1
    0558: goto L056c
  L055a:
    055c: mfd9c.w = 0x0
    0560: r6 = irq_disable(r6)
    0564: TMR1_TCR.7 = 0
    0568: r6 = irq_enable(r6)
  L056c:
    0570: r6 = restore_regs({r6h:0x1})
    0574: return

// ==== 0576 isr_tmr1b_unused vec_CMI1B  callers: NONE
    0588: if (mfd98.w >s mfd9a.w) goto L05b4
    058e: r6 = *mfd9e.w(mfd9e.w)
    0598: if (w:mfd9c.w >=s 255) goto L05ae
    05a0: mfd9c.w = mfd9c.w - 1
    05a4: if (mfd9c.w - 1 != 0) goto L05ae
    05a6: r6 = irq_disable(mfd9c.w - 1)
    05aa: TMR1_TCR.7 = 0
  L05ae:
    05b2: r6 = 0x1
    05b2: goto L05ba
  L05b4:
    05ba: r6 = mfd9a.w + 1
  L05ba:
    05ba: mfd9a.w = r6
    05be: r6 = irq_disable(r6)
    05c2: TMR1_TCSR.7 = 0
    05c6: r6 = irq_enable(r6)
    05d2: return

// ==== 05d4 frt_setup_unused  callers: NONE
    05d4: r6 = save_regs(r6)
    05dc: FRT_TIER = lo(r0)
    05de: FRT_TCSR = hi(r0)
    05e0: FRCH.w = r1
    05e4: FRT_TOCR.4 = 0
    05ec: OCRH.w = B5
    05f0: FRT_TOCR.4 = 1
    05f8: OCRH.w = B6
    0600: FRT_TCR = B7l
    0606: FRT_TOCR = B8l
    0608: r6 = restore_regs(r0)
    060c: return

// ==== 060e frt_a_start_unused  callers: NONE
    060e: r6 = save_regs(r6)
    061c: if (B5 == 0) goto L0660
    0622: if (mfda4.w == 0) goto L062e
    062c: if (w:mfda4.w != 255) goto L0674
  L062e:
    062e: r6 = irq_disable(r6)
    0632: FRT_TIER.3 = 0
    0636: r6 = irq_enable(r6)
    063a: mfda0.w = r4
    0642: mfda2.w = 0x1
    064a: mfda4.w = B5
    064e: mfda6.w = r5
    0654: FRCH.w = 0x0
    0658: FRT_TIER.3 = 1
    065e: r6l = 0x1
    065e: goto L0674
  L0660:
    0662: mfda4.w = 0x0
    0666: r6 = irq_disable(r6)
    066a: FRT_TIER.3 = 0
    066e: r6 = irq_enable(r6)
    0674: r6l = 0x1
  L0674:
    0676: r6 = restore_regs(r6)
    067a: return

// ==== 067c frt_a_start_unused2  callers: NONE
    067c: r6 = save_regs(r6)
    0688: if (B5 == 0) goto L06ba
    068a: r6 = irq_disable(r0)
    068e: FRT_TIER.3 = 0
    0692: r6 = irq_enable(r6)
    0696: mfda0.w = r5
    069e: mfda2.w = 0x1
    06a6: mfda4.w = B5
    06aa: mfda6.w = r6
    06b0: FRCH.w = 0x0
    06b4: FRT_TIER.3 = 1
    06b8: goto L06cc
  L06ba:
    06bc: mfda4.w = 0x0
    06c0: r6 = irq_disable(r6)
    06c4: FRT_TIER.3 = 0
    06c8: r6 = irq_enable(r6)
  L06cc:
    06d0: r6 = restore_regs({r6h:0x1})
    06d4: return

// ==== 06d6 isr_frt_a_unused vec_OCIA  callers: NONE
    06e8: if (mfda0.w >s mfda2.w) goto L0714
    06ee: r6 = *mfda6.w(mfda6.w)
    06f8: if (w:mfda4.w >=s 255) goto L070e
    0700: mfda4.w = mfda4.w - 1
    0704: if (mfda4.w - 1 != 0) goto L070e
    0706: r6 = irq_disable(mfda4.w - 1)
    070a: FRT_TIER.3 = 0
  L070e:
    0712: r6 = 0x1
    0712: goto L071a
  L0714:
    071a: r6 = mfda2.w + 1
  L071a:
    071a: mfda2.w = r6
    071e: r6 = irq_disable(r6)
    0722: FRT_TCSR.3 = 0
    0726: r6 = irq_enable(r6)
    0732: return

// ==== 0734 frt_b_start_unused  callers: NONE
    0734: r6 = save_regs(r6)
    0742: if (B5 == 0) goto L0780
    0748: if (mfdac.w == 0) goto L0754
    0752: if (w:mfdac.w != 255) goto L0794
  L0754:
    0754: r6 = irq_disable(r6)
    0758: FRT_TIER.2 = 0
    075c: r6 = irq_enable(r6)
    0760: mfda8.w = r4
    0768: mfdaa.w = 0x1
    0770: mfdac.w = B5
    0774: mfdae.w = r5
    0778: FRT_TIER.2 = 1
    077e: r6l = 0x1
    077e: goto L0794
  L0780:
    0782: mfdac.w = 0x0
    0786: r6 = irq_disable(r6)
    078a: FRT_TIER.2 = 0
    078e: r6 = irq_enable(r6)
    0794: r6l = 0x1
  L0794:
    0796: r6 = restore_regs(r6)
    079a: return

// ==== 079c frt_b_start_unused2  callers: NONE
    079c: r6 = save_regs(r6)
    07a8: if (B5 == 0) goto L07d4
    07aa: r6 = irq_disable(r0)
    07ae: FRT_TIER.2 = 0
    07b2: r6 = irq_enable(r6)
    07b6: mfda8.w = r5
    07be: mfdaa.w = 0x1
    07c6: mfdac.w = B5
    07ca: mfdae.w = r6
    07ce: FRT_TIER.2 = 1
    07d2: goto L07e6
  L07d4:
    07d6: mfdac.w = 0x0
    07da: r6 = irq_disable(r6)
    07de: FRT_TIER.2 = 0
    07e2: r6 = irq_enable(r6)
  L07e6:
    07ea: r6 = restore_regs({r6h:0x1})
    07ee: return

// ==== 07f0 isr_frt_b_unused vec_OCIB  callers: NONE
    07fe: if (mfda8.w >s mfdaa.w) goto L082a
    0804: r6 = *mfdae.w(mfdae.w)
    080e: if (w:mfdac.w >=s 255) goto L0824
    0816: mfdac.w = mfdac.w - 1
    081a: if (mfdac.w - 1 != 0) goto L0824
    081c: r6 = irq_disable(mfdac.w - 1)
    0820: FRT_TIER.2 = 0
  L0824:
    0828: r6 = 0x1
    0828: goto L0830
  L082a:
    0830: r6 = mfdaa.w + 1
  L0830:
    0830: mfdaa.w = r6
    0834: r6 = irq_disable(r6)
    0838: FRT_TCSR.2 = 0
    083c: r6 = irq_enable(r6)
    0844: return

// ==== 0846 sci_setup_9600  callers: 0b2c
    0846: r6 = save_regs(r6)
    0850: r6 = irq_disable({r0l:r0h})
    0854: BRR0 = r6l
    0856: SMR0 = r6h
    085a: mfdfa = 0x0
    085e: mfdfb = 0x0
    0864: mfdfc = 0x0
    086a: mfdfd = 0x0
    0872: if (SSR0 & 0xf8 == 0) goto L087a
    0878: SSR0 = SSR0 & 0x87
  L087a:
    087a: SCR0 = r5l
    087c: SCR0.6 = 1
    0880: SCR0.7 = 0
    0884: r6 = irq_enable(r6)
    0888: P3DR.4 = 1
    088c: P3DR.7 = 1
    0890: r6 = restore_regs(r6)
    0894: return

// ==== 0896 rx_count  callers: 0a32
    089a: if (r0l != 0x1) goto L08c0
    08a6: if (mfdfd <u mfdfc) goto L08b4
    08b2: goto L08c0
  L08b4:
  L08c0:
    08c2: return

// ==== 08c4 isr_rx vec_RXI0  callers: NONE
    08d0: if (SSR0.bit6 == 0) goto L08fe
    08d4: r6 = irq_disable({r6h:RDR0})
    08d8: SSR0.6 = 0
    08dc: r6 = irq_enable(r6)
    08e6: mfdba[mfdfd] = r6l
    08f0: mfdfd = mfdfd + 1
    08f6: if (mfdfd + 1 <u 0x40) goto L08fe
    08fa: mfdfd = 0x0
  L08fe:
    0906: return

// ==== 0908 rx_get  callers: 0a3a
    0914: if (mfdfd == mfdfc) goto L0920
    0920: r6l = mfdba[mfdfc]
    0920: r6h = 0x0
  L0920:
    0926: mfdfc = mfdfc + 1
    092c: if (mfdfc + 1 <u 0x40) goto L0934
    0930: mfdfc = 0x0
  L0934:
    0938: return

// ==== 093a isr_tx vec_TXI0  callers: NONE
    094c: if (mfdfb != mfdfa) goto L0954
    094e: SCR0.7 = 0
    0952: goto L0986
  L0954:
    0958: if (SSR0.bit7 == 0) goto L0954
    0964: TDR0 = mfdb0[mfdfb]
    0966: r6 = irq_disable(mfdb0[mfdfb])
    096a: SSR0.7 = 0
    096e: r6 = irq_enable(r6)
    0978: mfdfb = mfdfb + 1
    097e: if (mfdfb + 1 <u 0xa) goto L0986
    0982: mfdfb = 0x0
  L0986:
    098e: return

// ==== 0990 tx_put  callers: 103c 1042 1048 104e 1054 105a 1060 1066 106c 1072 0ef8 0dd6 0ce4 0cb4 0bae 0b7e
    09a2: if (mfdfb <=u mfdfa) goto L09b0
    09ae: r6l = mfdfb - mfdfa
    09ae: goto L09b2
  L09b0:
    09b2: r6l = 0x0
  L09b2:
    09b6: if (mfdfb != 0) goto L09be
  L09be:
    09c0: if (r6l == 0x1) goto L09e6
    09c8: mfdb0[mfdfa] = r1h
    09d2: mfdfa = mfdfa + 1
    09d8: if (mfdfa + 1 <u 0xa) goto L09e0
    09dc: mfdfa = 0x0
  L09e0:
    09e0: SCR0.7 = 1
    09e6: r6h = 0x1
  L09e6:
    09ec: return

// ==== 09ee isr_rx_error vec_ERI0  callers: NONE
    09f4: r6 = irq_disable(r6)
    09fc: if (SSR0.bit5 == 0) goto L0a02
    09fe: SSR0.5 = 0
  L0a02:
    0a06: if (SSR0.bit4 == 0) goto L0a0c
    0a08: SSR0.4 = 0
  L0a0c:
    0a10: if (SSR0.bit3 == 0) goto L0a16
    0a12: SSR0.3 = 0
  L0a16:
    0a16: r6 = irq_enable(r6)
    0a20: return

// ==== 0a22 main  callers: NONE
  L0a22:
    0a24: r6 = hw_setup(r6)
    0a28: r6 = app_setup(r6)
  L0a2c:
    0a2c: r6 = key_send(r6)
    0a32: r6 = rx_count(r6)
    0a38: if (r0l == 0) goto L0a2c
    0a3a: r6 = rx_get({r6h:r0l})
    0a40: r6 = pc_command({r6h:r0l})
    0a44: goto L0a2c

// ==== 0a48 app_setup  callers: 0a28
    0a4e: mfdfe.w = 0xfff
    0a54: mfe06 = 0x0
    0a5a: mfe07 = 0x0
    0a5e: P1DR.0 = 1
    0a62: P1DR.1 = 1
    0a66: P1DR.2 = 1
    0a6a: P1DR.3 = 1
    0a6e: P1DR.4 = 1
    0a72: P1DR.5 = 1
    0a76: P1DR.6 = 1
    0a7a: P1DR.7 = 1
    0a7e: P2DR.4 = 1
    0a82: P2DR.5 = 1
    0a86: P2DR.6 = 1
    0a8a: P2DR.3 = 1
    0a8e: P2DR.2 = 1
    0a92: P3DR.3 = 1
    0a96: P3DR.0 = 1
    0a9a: P3DR.1 = 1
    0a9e: P3DR.2 = 1
    0aa2: P2DR.1 = 1
    0aa6: P2DR.0 = 0
    0ab8: r6 = tmr0a_start_task(0xff)
    0ac8: r6 = tmr1a_start_task(r6)
    0ad0: return

// ==== 0ad2 hw_setup  callers: 0a24
    0ad8: SYSCR = 0xc5
    0adc: P1DDR = 0xff
    0ade: P2DDR = 0xff
    0ae2: P3DDR = 0xff
    0ae6: P4DDR = 0x0
    0ae8: P6DDR = 0x0
    0aec: P8DDR = 0xff
    0af0: P9DDR = 0x0
    0af2: r6 = irq_disable(r6)
    0b04: r6 = tmr0_setup({r6h:0x12})
    0b16: r6 = tmr1_setup({r6h:0x11})
    0b1e: ISCR = 0xc6
    0b20: IER = 0xc6
    0b24: ADCSR = 0x71
    0b2c: r6 = sci_setup_9600(r6)
    0b30: r6 = irq_enable(r6)
    0b38: return

// ==== 0b3a isr_adc_joystick vec_ADI  callers: NONE
    0b42: mfe04 = ADDRA
    0b48: mfe05 = ADDRB
    0b4c: r6 = irq_disable({r6h:ADDRB})
    0b54: ADCSR = ADCSR & 0x9f
    0b56: r6 = irq_enable({r6h:ADCSR & 0x9f})
    0b60: return

// ==== 0b62 isr_irq6_stig_x vec_IRQ6  callers: NONE
    0b6c: mfe07 = 0x1
    0b78: if (P6DR & 0x1 == 0x1) goto L0b7c
    0b7c: r6l = 0x20 + 1
  L0b7c:
    0b7e: r6 = tx_put(r6)
    0b84: mfe07 = 0x0
    0b90: return

// ==== 0b92 isr_irq7_stig_y vec_IRQ7  callers: NONE
    0b9c: mfe07 = 0x1
    0ba8: if (P6DR & 0x2 == 0x2) goto L0bac
    0bac: r6l = 0x22 + 1
  L0bac:
    0bae: r6 = tx_put(r6)
    0bb4: mfe07 = 0x0
    0bc0: return

// ==== 0bc2 key_scan  callers: NONE
    0bca: P8DR = 0xfe
    0bd2: if (P4DR & 0x3f == 0x3f) goto L0bec
  L0bd8:
    0bdc: if (r0l + 1 <u 0xa) goto L0bd8
    0be2: if (r0h != P4DR) goto L0bec
  L0bec:
    0bee: P8DR = 0xfd
    0bf6: if (P4DR & 0x3f == 0x3f) goto L0c12
  L0bfc:
    0c00: if (r0l + 1 <u 0xa) goto L0bfc
    0c06: if (r0h != P4DR) goto L0c12
  L0c12:
    0c14: P8DR = 0xfb
    0c1c: if (P4DR & 0x3f == 0x3f) goto L0c38
  L0c22:
    0c26: if (r0l + 1 <u 0xa) goto L0c22
    0c2c: if (r0h != P4DR) goto L0c38
    0c38: r6 = {bset(0x0,#1):P4DR & 0x3f}
  L0c38:
    0c3a: P8DR = 0xff
    0c42: if (w:r6 == 4095) goto L0c7a
    0c48: if (mfe07 != 0) goto L0c7a
    0c50: if (r6 != mfe00.w) goto L0c74
    0c58: if (r6 != mfe02.w) goto L0c70
    0c60: if (r6 != mfdfe.w) goto L0c66
    0c64: goto L0c68
  L0c66:
  L0c68:
    0c68: mfe06 = r1l
    0c6c: mfdfe.w = r6
  L0c70:
    0c70: mfe02.w = r6
  L0c74:
    0c74: mfe00.w = r6
    0c78: goto L0c94
  L0c7a:
    0c7e: mfe00.w = 0xfff
    0c82: mfe02.w = 0xfff
    0c8a: mfdfe.w = 0xfff
    0c90: mfe06 = 0x1
  L0c94:
    0c96: return

// ==== 0c98 isr_irq2_mag vec_IRQ2  callers: NONE
    0ca2: mfe07 = 0x1
    0cae: if (P6DR & 0x4 == 0x4) goto L0cb2
    0cb2: r6l = 0x24 + 1
  L0cb2:
    0cb4: r6 = tx_put(r6)
    0cba: mfe07 = 0x0
    0cc6: return

// ==== 0cc8 isr_irq1_focus vec_IRQ1  callers: NONE
    0cd2: mfe07 = 0x1
    0cde: if (P6DR & 0x8 == 0x8) goto L0ce2
    0ce2: r6l = 0x26 + 1
  L0ce2:
    0ce4: r6 = tx_put(r6)
    0cea: mfe07 = 0x0
    0cf6: return

// ==== 0cf8 key_send  callers: 0a2c
    0cf8: r6 = save_regs(r6)
    0d06: if (w:mfdfe.w != 4095) goto L0d0c
    0d08: goto L0dda
  L0d0c:
    0d10: if (mfe06 == 0) goto L0d16
    0d12: goto L0dda
  L0d16:
    0d1a: if (mfe07 == 0) goto L0d20
    0d1c: goto L0dda
  L0d20:
    0d28: if (w:r5 != 62) goto L0d2c
  L0d2c:
    0d32: if (w:r5 != 61) goto L0d36
  L0d36:
    0d3c: if (w:r5 != 59) goto L0d40
  L0d40:
    0d46: if (w:r5 != 55) goto L0d4a
  L0d4a:
    0d50: if (w:r5 != 47) goto L0d54
  L0d54:
    0d5a: if (w:r5 != 31) goto L0d5e
  L0d5e:
    0d64: if (w:r5 != 318) goto L0d68
  L0d68:
    0d6e: if (w:r5 != 317) goto L0d72
  L0d72:
    0d78: if (w:r5 != 315) goto L0d7c
  L0d7c:
    0d82: if (w:r5 != 311) goto L0d86
  L0d86:
    0d8c: if (w:r5 != 303) goto L0d90
  L0d90:
    0d96: if (w:r5 != 287) goto L0d9a
  L0d9a:
    0da0: if (w:r5 != 574) goto L0da4
  L0da4:
    0daa: if (w:r5 != 573) goto L0dae
  L0dae:
    0db4: if (w:r5 != 571) goto L0db8
  L0db8:
    0dbe: if (w:r5 != 567) goto L0dc2
  L0dc2:
    0dc6: if (w:r5l != 559) goto L0dca
    0dca: r6l = 0xa
  L0dca:
    0dcc: if (r6l == 0xff) goto L0dda
    0dd0: mfe06 = 0x1
    0dd6: r6 = tx_put(r6)
  L0dda:
    0dda: r6 = restore_regs(r6)
    0dde: return

// ==== 0de0 joystick_task  callers: NONE
    0de0: r6 = save_regs(r6)
    0df0: if (ADCSR & 0x80 == 0x80) goto L0df6
    0df2: goto L0efc
  L0df6:
    0e10: L6 = mfe10 + mfe05
    0e14: r6l = 0x1
  L0e14:
    0e1e: L2 = 0xfe08 + r6l
    0e36: L6 = L6 + (*(0xfe10 + r6l))
    0e3e: *(L2 - 1) = *(0xfe08 + r6l)
    0e46: *((0xfe10 + r6l) - 1) = *(0xfe10 + r6l)
    0e4c: if (r6l + 1 <u 0x8) goto L0e14
    0e60: mfe0f = mfe04
    0e68: mfe17 = mfe05
    0e72: if (lo((r4 + (*(0xfe08 + r6l))) /% 0x9) <u 0x66) goto L0e78
    0e76: if (lo((r4 + (*(0xfe08 + r6l))) /% 0x9) <=u 0x99) goto L0e8a
    0e78: r5l = lo((r4 + (*(0xfe08 + r6l))) /% 0x9)
  L0e78:
    0e7c: if (r5l <u 0x33) goto L0e82
    0e80: if (r5l <=u 0xcc) goto L0e84
  L0e82:
    0e84: r6h = 0x8
  L0e84:
    0e86: if (r5l <=u 0x80) goto L0e8a
  L0e8a:
    0e8c: if (r5h <u 0x66) goto L0e92
    0e90: if (r5h <=u 0x99) goto L0ea4
  L0e92:
    0e96: if (r5h <u 0x33) goto L0e9c
    0e9a: if (r5h <=u 0xcc) goto L0e9e
  L0e9c:
    0e9e: r6l = 0xa
  L0e9e:
    0ea0: if (r5h <=u 0x80) goto L0ea4
    0ea4: r6l = r6l + 1
  L0ea4:
    0ea8: if (r6h != 0x40) goto L0eb2
    0eac: if (r6l == 0x40) goto L0ee2
    0eb0: r5l = r6l
    0eb0: goto L0ee2
  L0eb2:
    0eb4: if (r6l == 0x40) goto L0ee2
    0ec6: if (w:r6h + r6l >s 17) goto L0ed0
    0ece: if (w:r6h + r6l >=s 5) goto L0edc
  L0ed0:
    0eda: r5l = ((shll(r6h & 0x1)) + r6l) + 0x2
    0eda: goto L0ee2
    0edc: r6h = ((shll(r6h & 0x1)) + r6l) + 0x2
  L0edc:
    0ede: if (r6h >=u r6l) goto L0ee2
    0ee2: r5l = r6l
  L0ee2:
    0ee4: if (r5l == 0x40) goto L0ee8
    0ee8: r5l = r5l + 0x30
  L0ee8:
    0eee: if (r5l == mfe18) goto L0efc
    0ef0: mfe18 = r5l
    0ef8: r6 = tx_put(r6)
  L0efc:
    0efc: ADCSR.7 = 0
    0f04: ADCSR = ADCSR | 0x60
    0f0c: r6 = restore_regs(r6)
    0f10: return

// ==== 0f12 pc_command  callers: 0a40
    0f16: r6l = r0l
    0f16: goto L107e
  L0f1a:
    0f1a: P3DR.0 = 1
    0f1e: goto L1196
  L0f22:
    0f22: P3DR.0 = 0
    0f26: goto L1196
  L0f2a:
    0f2a: P3DR.1 = 1
    0f2e: goto L1196
  L0f32:
    0f32: P3DR.1 = 0
    0f36: goto L1196
  L0f3a:
    0f3a: P3DR.2 = 1
    0f3e: goto L1196
  L0f42:
    0f42: P3DR.2 = 0
    0f46: goto L1196
  L0f4a:
    0f4a: P3DR.3 = 1
    0f4e: goto L1196
  L0f52:
    0f52: P3DR.3 = 0
    0f56: goto L1196
  L0f5a:
    0f5a: P1DR.0 = 1
    0f5e: goto L1196
  L0f62:
    0f62: P1DR.0 = 0
    0f66: goto L1196
  L0f6a:
    0f6a: P1DR.1 = 1
    0f6e: goto L1196
  L0f72:
    0f72: P1DR.1 = 0
    0f76: goto L1196
  L0f7a:
    0f7a: P1DR.2 = 1
    0f7e: goto L1196
  L0f82:
    0f82: P1DR.2 = 0
    0f86: goto L1196
  L0f8a:
    0f8a: P1DR.3 = 1
    0f8e: goto L1196
  L0f92:
    0f92: P1DR.3 = 0
    0f96: goto L1196
  L0f9a:
    0f9a: P1DR.4 = 1
    0f9e: goto L1196
  L0fa2:
    0fa2: P1DR.4 = 0
    0fa6: goto L1196
  L0faa:
    0faa: P1DR.5 = 1
    0fae: goto L1196
  L0fb2:
    0fb2: P1DR.5 = 0
    0fb6: goto L1196
  L0fba:
    0fba: P1DR.6 = 1
    0fbe: goto L1196
  L0fc2:
    0fc2: P1DR.6 = 0
    0fc6: goto L1196
  L0fca:
    0fca: P1DR.7 = 1
    0fce: P2DR.1 = 1
    0fd2: P2DR.0 = 0
    0fd6: goto L1196
  L0fda:
    0fda: P1DR.7 = 0
    0fde: P2DR.0 = 1
    0fe2: P2DR.1 = 0
    0fe6: goto L1196
  L0fea:
    0fea: P2DR.2 = 1
    0fee: goto L1196
  L0ff2:
    0ff2: P2DR.2 = 0
    0ff6: goto L1196
  L0ffa:
    0ffa: P2DR.3 = 1
    0ffe: goto L1196
  L1002:
    1002: P2DR.3 = 0
    1006: goto L1196
  L100a:
    100a: P2DR.4 = 1
    100e: goto L1196
  L1012:
    1012: P2DR.4 = 0
    1016: goto L1196
  L101a:
    101a: P2DR.5 = 1
    101e: goto L1196
  L1022:
    1022: P2DR.5 = 0
    1026: goto L1196
  L102a:
    102a: P2DR.6 = 1
    102e: goto L1196
  L1032:
    1032: P2DR.6 = 0
    1036: goto L1196
  L103a:
    103c: r6 = tx_put(r6)
    1042: r6 = tx_put(r6)
    1048: r6 = tx_put(r6)
    104e: r6 = tx_put(r6)
    1054: r6 = tx_put(r6)
    105a: r6 = tx_put(r6)
    1060: r6 = tx_put(r6)
    1066: r6 = tx_put(r6)
    106c: r6 = tx_put(r6)
    1072: r6 = tx_put(r6)
    1076: goto L1196
  L107e:
    1080: if (r6l != 0x0) goto L1086
    1082: goto L0f1a
  L1086:
    1088: if (r6l != 0x1) goto L108e
    108a: goto L0f22
  L108e:
    1090: if (r6l != 0x2) goto L1096
    1092: goto L0f2a
  L1096:
    1098: if (r6l != 0x3) goto L109e
    109a: goto L0f32
  L109e:
    10a0: if (r6l != 0x4) goto L10a6
    10a2: goto L0f3a
  L10a6:
    10a8: if (r6l != 0x5) goto L10ae
    10aa: goto L0f42
  L10ae:
    10b0: if (r6l != 0x6) goto L10b6
    10b2: goto L0f4a
  L10b6:
    10b8: if (r6l != 0x7) goto L10be
    10ba: goto L0f52
  L10be:
    10c0: if (r6l != 0x8) goto L10c6
    10c2: goto L0f5a
  L10c6:
    10c8: if (r6l != 0x9) goto L10ce
    10ca: goto L0f62
  L10ce:
    10d0: if (r6l != 0xa) goto L10d6
    10d2: goto L0f6a
  L10d6:
    10d8: if (r6l != 0xb) goto L10de
    10da: goto L0f72
  L10de:
    10e0: if (r6l != 0xc) goto L10e6
    10e2: goto L0f7a
  L10e6:
    10e8: if (r6l != 0xd) goto L10ee
    10ea: goto L0f82
  L10ee:
    10f0: if (r6l != 0xe) goto L10f6
    10f2: goto L0f8a
  L10f6:
    10f8: if (r6l != 0xf) goto L10fe
    10fa: goto L0f92
  L10fe:
    1100: if (r6l != 0x10) goto L1106
    1102: goto L0f9a
  L1106:
    1108: if (r6l != 0x11) goto L110e
    110a: goto L0fa2
  L110e:
    1110: if (r6l != 0x12) goto L1116
    1112: goto L0faa
  L1116:
    1118: if (r6l != 0x13) goto L111e
    111a: goto L0fb2
  L111e:
    1120: if (r6l != 0x14) goto L1126
    1122: goto L0fba
  L1126:
    1128: if (r6l != 0x15) goto L112e
    112a: goto L0fc2
  L112e:
    1130: if (r6l != 0x16) goto L1136
    1132: goto L0fca
  L1136:
    1138: if (r6l != 0x17) goto L113e
    113a: goto L0fda
  L113e:
    1140: if (r6l != 0x18) goto L1146
    1142: goto L0fea
  L1146:
    1148: if (r6l != 0x19) goto L114e
    114a: goto L0ff2
  L114e:
    1150: if (r6l != 0x1a) goto L1156
    1152: goto L0ffa
  L1156:
    1158: if (r6l != 0x1b) goto L115e
    115a: goto L1002
  L115e:
    1160: if (r6l != 0x1c) goto L1166
    1162: goto L100a
  L1166:
    1168: if (r6l != 0x1d) goto L116e
    116a: goto L1012
  L116e:
    1170: if (r6l != 0x1e) goto L1176
    1172: goto L101a
  L1176:
    1178: if (r6l != 0x1f) goto L117e
    117a: goto L1022
  L117e:
    1180: if (r6l != 0x20) goto L1186
    1182: goto L102a
  L1186:
    1188: if (r6l != 0x21) goto L118e
    118a: goto L1032
  L118e:
    1190: if (r6l != 0xff) goto L1196
    1192: goto L103a
  L1196:
    1198: return

// ==== 119a ram_init  callers: 0104
    119a: r6 = save_regs(r6)
    11a8: r5 = m11f8.w
    11a8: r6 = 0x0
  L11a8:
    11a8: *(r5).w = r6
    11ae: if (r4 >u r5 + 2) goto L11a8
    11bc: r5 = m11fe.w
    11bc: r6 = m11fc.w
  L11bc:
    11be: *(r5).w = *(r6).w
    11c4: if (r4 >u r5 + 2) goto L11bc
    11c6: r6 = restore_regs(r6 + 2)
    11ca: return

// ==== 11cc restore_regs  callers: 11c6 0f0c 0dda 0890 026a 012a 02d6 0196 07ea 0796 06d0 0676 0608 0570 0518 044a 03f4 032e 01f0
    11d2: B4 = pop
    11de: return

// ==== 11e0 save_regs  callers: 119a 0de0 0cf8 0846 0254 0114 0270 0130 079c 0734 067c 060e 05d4 051e 04b2 03fa 0392 02dc 019c
    11ee: L0 = r6
    11f6: return
