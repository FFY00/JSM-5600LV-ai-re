
// ==== 01ec reset vec_RESET  callers: NONE
    01f0: r6 = sub_072a(r6)
    01f6: if (r6l == 0) goto L01fc
    01f8: r6 = sub_0200({r6h:r6l})
  L01fc:
    01fc: r6 = main(r6)

// ==== 0200 sub_0200  callers: 01f8
    0208: r6 = sub_026c(r6)
    0214: r6 = sub_026c(r6)
    0224: r6 = sub_0260(r6)
    0234: r6 = sub_0260(r6)
    0240: r5 = 0x3562
  L0240:
    0242: if (r5 == r4) goto L024e
    0248: r6 = sub_026c(r6)
    024c: goto L0240
  L024e:
    025a: r6 = sub_0260(r6)
    025e: return

// ==== 0260 sub_0260  callers: 0224 0234 025a
  L0260:
    0262: if (r1 == r0) goto L0276
    0266: *(r2) = *(r0)
    026a: goto L0260

// ==== 026c sub_026c  callers: 0208 0214 0248
  L026e:
    0270: if (r1 == r0) goto L0276
    0272: *--r1 = r2l
    0274: goto L026e
  L0276:
    0276: return

// ==== 0278 math_0278  callers: 1c1c 1c4a
    028a: return

// ==== 02d0 math_02d0  callers: 20ea 1f90
    02d2: if (r6 <s0: 0) goto L02e4
    02d6: if (r5 >=s0: 0) goto L02de
  L02de:
    02de: r6 = math_0306(r6)
    02e2: return
    02e4: r6 = r5
  L02e4:
    02ec: if (r5 >=s0: 0) goto L02f4
  L02f4:
    02f4: r6 = math_0306(r6)
    02fe: return

// ==== 0306 math_0306  callers: 02de 02f4 1c24 2ba0 1c52
    0308: if (r5h != 0x0) goto L031e
    031c: return
    031e: r5l = hi(({hi(r6h /% r5l):r6l}) /% r5l)
    031e: r6l = lo(({hi(r6h /% r5l):r6l}) /% r5l)
    031e: r6h = lo(r6h /% r5l)
  L031e:
    032a: r5l = r6h
  L032a:
    0332: if ({rotxl(r5h):rotxl(r5l)} - r3 >=u 0) goto L0336
    0336: r6l = rotxl(r6l)
  L0336:
    0338: if (r0l - 1 != 0) goto L032a
    0344: return

// ==== 0346 sub_0346  callers: 294a 29bc 27b8 2826 26fe 274e 2514 2586 2382 23f0 22c8 2318
    0348: if (r5 != 0) goto L034e
    034a: goto L0430
  L034e:
    0350: if (r3 != 0) goto L0356
    0352: goto L0430
  L0356:
    0360: r6 = sub_052e(r6)
    0368: if (r2h + 0x81 <u 0) goto L0374
    036e: if (r0h - (neg(r2h + 0x81)) >=u 0) goto L037c
    0370: goto L0426
  L0374:
    0376: if (r0h + r2h >=u 0) goto L037c
    0378: goto L0408
  L037c:
    03ca: if (((((((hi(r5l * r3l)) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C.bit7 == 0) goto L03d2
    03ce: if (r0h + 0x1 <u 0) goto L0408
    03d0: r5l = ((((((lo(r5l * r3l)) + (hi(r3l * hi(r6))) +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + (hi(lo(pop) * r4h)) +C
    03d0: r6l = lo(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))
    03d0: goto L03e2
    03d2: r5l = ((((((lo(r5l * r3l)) + (hi(r3l * hi(r6))) +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + (hi(lo(pop) * r4h)) +C
    03d2: r6l = lo(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))
    03d2: r6h = (hi(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))) + (lo(lo(pop) * r4h))
  L03d2:
    03d4: if (r0h == 0) goto L0426
    03e2: r6l = rotxl(r6l)
    03e2: r6h = rotxl(r6h)
    03e2: r5l = rotxl(r5l)
  L03e2:
    03ee: r6l = r6h
    03ee: r6h = r5l
    03ee: r5l = r5h
  L03ee:
    03f0: if (r1h.bit7 == 0) goto L0410
  L03f2:
    03f4: if (r6l.bit0 != 0) goto L03fc
  L03fa:
    03fa: if (? == ?) goto L0410
  L03fc:
    0402: if (r6l + 0x1 >=u 0) goto L0410
    0406: if (r0h + 0x1 >=u 0) goto L0410
  L0408:
    0410: r5 = 0x7fff
    0410: r6 = 0xffff
  L0410:
    0412: asm: bld #0,r0l
    0416: asm: bst #7,r5l
    0424: return
  L0426:
  L0430:
    0438: return

// ==== 0446 sub_0446  callers: 2614 2638 28ba 28ee 2666 2698 21de 2202 2484 24b8 2230 2262
    0448: if (r5 == 0) goto L0430
    044c: if (r3 != 0) goto L0458
    0456: return
  L0458:
    0462: r6 = sub_052e(r6)
    046a: if (r2h + 0x81 <u 0) goto L0474
    0470: if (r0h + (neg(r2h + 0x81)) >=u 0) goto L0478
    0472: goto L0408
  L0474:
    0476: if (r0h - r2h <=u 0) goto L0426
  L0478:
    047a: if (r4 == 0) goto L04e8
    0488: if (w:w:r6 - r4 >=u 0) goto L049c
    048c: if (r0h + 0xff == 0) goto L0426
  L049c:
  L04a8:
    04ae: if (w:w:r2 - r4 >=u 0) goto L04b6
  L04b6:
    04c6: if (r0l - 1 != 0) goto L04a8
    04d6: if (w:w:{rotxl(r2h):shll(r2l)} - r4 >=u 0) goto L04dc
    04d8: r6l = not(rotxl(r6l))
    04d8: r5l = not(rotxl(r5l))
    04d8: goto L0410
    04dc: r6l = not(rotxl(r6l))
    04dc: r6h = not(rotxl(r6h))
    04dc: r5l = not(rotxl(r5l))
  L04dc:
    04dc: if (? == ?) goto L04e2
    04de: goto L03fc
  L04e2:
    04e4: goto L03fa
  L04e8:
    0502: if (lo(r5 /% r3l).bit0 != 0) goto L051c
    0506: if (r0h + 0xff != 0) goto L050c
    0508: goto L0426
    050c: r5l = lo(({hi(r5 /% r3l):r6h}) /% r3l)
  L050c:
    0512: if ((r1h - r3l) + r1h <u 0) goto L0518
    0514: goto L0410
  L0518:
    0518: goto L03f2
  L051c:
    0524: if (rotxr(r6l) <u 0) goto L052a
    0526: r5l = rotxr(r5l)
    0526: r6l = rotxr(r6l)
    0526: goto L0410
    052a: r5l = rotxr(r5l)
    052a: r6h = rotxr(r6h)
    052a: r6l = rotxr(r6l)
  L052a:
    052a: goto L03f2

// ==== 052e sub_052e  callers: 058c 0360 0462
    0530: asm: bld #7,r2l

// ==== 053c sub_053c  callers: 064c
    053e: asm: bld #7,r0l
    054a: return

// ==== 0560 sub_0560  callers: 2952 295c 29c4 29ce 2a14 27c0 27ca 282e 2838 287c 2708 2758 251c 2526 258e 2598 25de 238a 2394 23f8 2402 2446 22d2 2322
    057a: if (w:w:r4 - r6 <=u 0) goto L0588
  L0588:
    058c: r6 = sub_052e(r6)
    0590: if (neg(r2h) != 0) goto L0596
    0592: goto L0410
  L0596:
    059c: if (r2h + r0h == 0) goto L05e6
    05a0: if (r2h + r0h == 0x18) goto L05a8
    05a2: if (r2h + r0h <=u 0x18) goto L05b6
    05a4: goto L0410
  L05a8:
    05b4: goto L05e6
  L05b6:
    05b8: if (r2h.bit3 == 0) goto L05c4
  L05c4:
    05c6: if (r2h.bit4 == 0) goto L05e2
    05d2: goto L05e2
  L05d4:
    05de: if (rotxr(r1l) >=u 0) goto L05e2
  L05e2:
    05e4: if (r2h + 0xff >=s0: 0) goto L05d4
  L05e6:
    05ea: if (r2l ^ r0l.bit0 == 0) goto L061c
    05fc: if (w:w:w:w:w:not(r1l) + 0x0 != 0) goto L0602
    05fe: goto L0426
    0602: r6l = r6l - r4l -C
    0602: r6h = r6h - r4h -C
    0602: r5l = r5l - r3l -C
  L0602:
    0602: if (? >=s0: ?) goto L0608
    0604: goto L03ee
  L0608:
    060a: if (r0h + 0xff != 0) goto L0610
    060c: goto L0426
  L0610:
    061a: r6l = rotxl(r6l)
    061a: r5l = rotxl(r5l)
    061a: goto L0602
    061c: r6l = rotxl(r6l)
    061c: r6h = rotxl(r6h)
    061c: r5l = rotxl(r5l)
  L061c:
    0620: if (r6 + r4 <u 0) goto L0626
    0622: r6 = r6 + r4
    0622: r5l = r5l + r3l +C
    0622: goto L03ee
    0626: r6 = r6 + r4
    0626: r5l = r5l + r3l +C
  L0626:
    0632: if (r0h + 0x1 >=u 0) goto L0638
    0634: goto L0408
    0638: r5l = rotxr(r5l)
    0638: r6h = rotxr(r6h)
    0638: r6l = rotxr(r6l)
  L0638:
    0638: goto L03ee

// ==== 0648 sub_0648  callers: 2970 298a 29e2 29fc 27de 27f6 284c 2864 271c 2734 276c 2784 253a 2554 25ac 25c6 23a8 23c0 2416 242e 22e6 22fe 2336 234e
    064c: r6 = sub_053c(r6)
    0652: if (r0h >=u 0x7f) goto L065c
    0658: goto L0430
  L065c:
    065e: if (r0h >u 0x9e) goto L0680
    0664: if (r0h - 0x96 <s0: 0) goto L0674
  L0666:
    0666: if (? == ?) goto L0688
    0672: r6l = shll(r6l)
    0672: r5l = rotxl(r5l)
    0672: goto L0666
    0674: r6l = shll(r6l)
    0674: r6h = rotxl(r6h)
    0674: r5l = rotxl(r5l)
  L0674:
    067c: if (r0h + 0x1 != 0) goto L0674
    067e: r5l = shlr(r5l)
    067e: r6l = rotxr(r6l)
    067e: goto L0688
  L0680:
    0688: r5 = 0x7fff
    0688: r6 = 0xffff
  L0688:
    068a: if (r0l.bit0 == 0) goto L069c
    069c: r6l = not(r6l) + 0x1
    069c: r6h = not(r6h) + 0x0 +C
  L069c:
    06a2: return

// ==== 06a4 sub_06a4  callers: 28ae 28e2 265a 268c 2478 24ac 2224 2256
    06a6: if (r5 >=s0: 0) goto L06c2
    06be: r6l = not(r6l) + 0x1
    06be: r5l = not(lo(r5)) + 0x0 +C
    06be: goto L06d0

// ==== 06c0 sub_06c0  callers: 2608 262c 292e 29a0 279c 280a 21d2 21f6 24f8 256a 2366 23d4
  L06c2:
    06c2: if (? != ?) goto L06ca
    06c6: if (r6 != 0) goto L06ca
    06c8: return
  L06ca:
  L06d0:
    06d2: if (r5h != 0x0) goto L06ee
    06d6: if (r5l >=u 0x80) goto L06ee
  L06d8:
    06e0: if (rotxl(r5l) >=s0: 0) goto L06d8
    06e2: r6l = shll(r6l)
    06e2: r5l = rotxl(r5l)
    06e2: goto L06f2
    06e4: r6l = shll(r6l)
    06e4: r6h = rotxl(r6h)
    06e4: r5l = rotxl(r5l)
  L06e4:
    06ee: r5l = rotxr(r5l)
    06ee: r6h = rotxr(r6h)
    06ee: r6l = rotxr(r6l)
  L06ee:
    06f0: if (r5h != 0x0) goto L06e4
  L06f2:
    06f8: asm: bst #7,r5l
    0700: return

// ==== 070e sub_070e  callers: 26c2 2918 228c 24e2
    0710: if (r5h.bit7 == 0) goto L0722
    0714: if (r3h.bit7 == 0) goto L0722
    0720: return
  L0722:
    0728: return

// ==== 072a sub_072a  callers: 01f0
    072c: return

// ==== 0730 sub_0730  callers: 1a7e
    0742: TMR0_TCR = Al
    0748: TMR0_TCSR = B0l
    074e: TMR0_TCNT = B1l
    0754: TMR0_TCORA = B2l
    075a: TMR0_TCORB = B3l
    076a: return

// ==== 076c sub_076c  callers: 1be6
    077e: L16 = 0x0
    0784: if (B1 == 0) goto L07cc
    078a: if (mf870.w == 0) goto L0792
    0790: if (w:mf870.w != 255) goto L07ca
  L0792:
    0794: L16 = 0x1
    0796: asm: orc #h80,ccr
    0798: TMR0_TCR.6 = 0
    07a0: mf86c.w = B0
    07a8: mf86e.w = 0x1
    07b0: mf870.w = B1
    07b8: mf872.w = A
    07bc: TMR0_TCSR.6 = 0
    07c0: asm: andc #h7f,ccr
    07c4: TMR0_TCNT = 0x0
    07c6: TMR0_TCR.6 = 1
  L07ca:
    07ca: goto L07de
  L07cc:
    07ce: L16 = 0x1
    07d2: mf870.w = 0x0
    07d6: asm: orc #h80,ccr
    07d8: TMR0_TCR.6 = 0
    07dc: asm: andc #h7f,ccr
  L07de:
    07f0: return

// ==== 07f2 sub_07f2  callers: NONE
    0804: L16 = 0x0
    080a: if (B1 == 0) goto L0846
    080e: L16 = 0x1
    0810: asm: orc #h80,ccr
    0812: TMR0_TCR.6 = 0
    081a: mf86c.w = B0
    0822: mf86e.w = 0x1
    082a: mf870.w = B1
    0832: mf872.w = A
    0836: TMR0_TCSR.6 = 0
    083a: asm: andc #h7f,ccr
    083e: TMR0_TCNT = 0x0
    0840: TMR0_TCR.6 = 1
    0844: goto L0858
  L0846:
    0848: L16 = 0x1
    084c: mf870.w = 0x0
    0850: asm: orc #h80,ccr
    0852: TMR0_TCR.6 = 0
    0856: asm: andc #h7f,ccr
  L0858:
    086a: return

// ==== 086c timer0_isr vec_CMI0A  callers: NONE
    0886: if (mf86c.w >s mf86e.w) goto L08b6
    088c: r6 = *mf872.w(mf872.w)
    0896: if (w:mf870.w >=s 255) goto L08ac
    089e: mf870.w = mf870.w - 1
    08a4: if (mf870.w - 1 != 0) goto L08ac
    08a6: asm: orc #h80,ccr
    08a8: TMR0_TCR.6 = 0
  L08ac:
    08b0: mf86e.w = 0x1
    08b4: goto L08bc
  L08b6:
    08b8: mf86e.w = r5 + 1
  L08bc:
    08bc: asm: orc #h80,ccr
    08be: TMR0_TCSR.6 = 0
    08c2: asm: andc #h7f,ccr
    08d4: return

// ==== 08d6 sub_08d6  callers: 1a9a
    08e8: TMR1_TCR = Al
    08ee: TMR1_TCSR = B0l
    08f4: TMR1_TCNT = B1l
    08fa: TMR1_TCORA = B2l
    0900: TMR1_TCORB = B3l
    0910: return

// ==== 0912 sub_0912  callers: 2c14
    0924: L16 = 0x0
    092a: if (B1 == 0) goto L0972
    0930: if (mf878.w == 0) goto L0938
    0936: if (w:mf878.w != 255) goto L0970
  L0938:
    0938: asm: orc #h80,ccr
    093a: TMR1_TCR.6 = 0
    0942: mf874.w = B0
    094a: mf876.w = 0x1
    0952: mf878.w = B1
    095a: mf87a.w = A
    095e: TMR1_TCSR.6 = 0
    0962: asm: andc #h7f,ccr
    0966: TMR1_TCNT = 0x0
    0968: TMR1_TCR.6 = 1
    096e: L16 = 0x1
  L0970:
    0970: goto L0984
  L0972:
    0974: mf878.w = 0x0
    0978: asm: orc #h80,ccr
    097a: TMR1_TCR.6 = 0
    097e: asm: andc #h7f,ccr
    0982: L16 = 0x1
  L0984:
    0996: return

// ==== 0998 sub_0998  callers: NONE
    09aa: L16 = 0x0
    09b0: if (B1 == 0) goto L09ec
    09b2: asm: orc #h80,ccr
    09b4: TMR1_TCR.6 = 0
    09bc: mf874.w = B0
    09c4: mf876.w = 0x1
    09cc: mf878.w = B1
    09d4: mf87a.w = A
    09d8: TMR1_TCSR.6 = 0
    09dc: asm: andc #h7f,ccr
    09e0: TMR1_TCNT = 0x0
    09e2: TMR1_TCR.6 = 1
    09e8: L16 = 0x1
    09ea: r6l = 0x1
    09ea: goto L09fe
  L09ec:
    09ee: mf878.w = 0x0
    09f2: asm: orc #h80,ccr
    09f4: TMR1_TCR.6 = 0
    09f8: asm: andc #h7f,ccr
    09fc: L16 = 0x1
    09fe: r6h = 0x0
    09fe: r6l = 0x1
  L09fe:
    0a0e: return

// ==== 0a10 timer1_isr vec_CMI1A  callers: NONE
    0a2a: if (mf874.w >s mf876.w) goto L0a5a
    0a30: r6 = *mf87a.w(mf87a.w)
    0a3a: if (w:mf878.w >=s 255) goto L0a50
    0a42: mf878.w = mf878.w - 1
    0a48: if (mf878.w - 1 != 0) goto L0a50
    0a4a: asm: orc #h80,ccr
    0a4c: TMR1_TCR.6 = 0
  L0a50:
    0a54: mf876.w = 0x1
    0a58: goto L0a60
  L0a5a:
    0a5c: mf876.w = r5 + 1
  L0a60:
    0a60: asm: orc #h80,ccr
    0a62: TMR1_TCSR.6 = 0
    0a66: asm: andc #h7f,ccr
    0a78: return

// ==== 0a7a sub_0a7a  callers: 1ac2
    0a8c: FRT_TIER = Al
    0a92: FRT_TCSR = B0l
    0a98: FRCH.w = B1
    0a9c: FRT_TOCR.4 = 0
    0aa4: OCRH.w = B2
    0aa8: FRT_TOCR.4 = 1
    0ab0: OCRH.w = B3
    0ab8: FRT_TCR = B4l
    0abe: FRT_TOCR = B5l
    0ace: return

// ==== 0ad0 sub_0ad0  callers: 1dba 1e14
    0ae2: L16 = 0x0
    0ae8: if (B1 == 0) goto L0b32
    0aee: if (mf880.w == 0) goto L0af6
    0af4: if (w:mf880.w != 255) goto L0b30
  L0af6:
    0af6: asm: orc #h80,ccr
    0af8: FRT_TIER.3 = 0
    0b00: mf87c.w = B0
    0b08: mf87e.w = 0x1
    0b10: mf880.w = B1
    0b18: mf882.w = A
    0b1c: FRT_TCSR.3 = 0
    0b20: asm: andc #h7f,ccr
    0b24: FRCH.w = 0x0
    0b28: FRT_TIER.3 = 1
    0b2e: L16 = 0x1
  L0b30:
    0b30: goto L0b44
  L0b32:
    0b34: mf880.w = 0x0
    0b38: asm: orc #h80,ccr
    0b3a: FRT_TIER.3 = 0
    0b3e: asm: andc #h7f,ccr
    0b42: L16 = 0x1
  L0b44:
    0b56: return

// ==== 0b58 sub_0b58  callers: NONE
    0b6a: L16 = 0x0
    0b70: if (B1 == 0) goto L0bb0
    0b72: asm: orc #h80,ccr
    0b74: FRT_TIER.3 = 0
    0b78: asm: andc #h7f,ccr
    0b7e: mf87c.w = B0
    0b86: mf87e.w = 0x1
    0b8e: mf880.w = B1
    0b96: mf882.w = A
    0b9a: FRT_TCSR.3 = 0
    0b9e: asm: andc #h7f,ccr
    0ba2: FRCH.w = 0x0
    0ba6: FRT_TIER.3 = 1
    0bac: L16 = 0x1
    0bae: r6l = 0x1
    0bae: goto L0bc2
  L0bb0:
    0bb2: mf880.w = 0x0
    0bb6: asm: orc #h80,ccr
    0bb8: FRT_TIER.3 = 0
    0bbc: asm: andc #h7f,ccr
    0bc0: L16 = 0x1
    0bc2: r6h = 0x0
    0bc2: r6l = 0x1
  L0bc2:
    0bd2: return

// ==== 0bd4 frt_isr vec_OCIA  callers: NONE
    0bee: if (mf87c.w >s mf87e.w) goto L0c1e
    0bf4: r6 = *mf882.w(mf882.w)
    0bfe: if (w:mf880.w >=s 255) goto L0c14
    0c06: mf880.w = mf880.w - 1
    0c0c: if (mf880.w - 1 != 0) goto L0c14
    0c0e: asm: orc #h80,ccr
    0c10: FRT_TIER.3 = 0
  L0c14:
    0c18: mf87e.w = 0x1
    0c1c: goto L0c24
  L0c1e:
    0c20: mf87e.w = r5 + 1
  L0c24:
    0c24: asm: orc #h80,ccr
    0c26: FRT_TCSR.3 = 0
    0c2a: asm: andc #h7f,ccr
    0c3c: return

// ==== 0c3e tx_queue_free  callers: 34c2 34f8 18c8
    0c56: if (mf8a5 <=u mf8a8) goto L0c5e
    0c5a: A = mf8a5 - mf8a8
    0c5c: r6l = mf8a5 - mf8a8
    0c5c: goto L0c66
    0c5e: r6l = mf8a5 - mf8a8
    0c5e: r5l = mf8a8
  L0c5e:
    0c64: A = 0x20 - (r5l - r6l)
    0c66: r6l = 0x20 - (r5l - r6l)
  L0c66:
    0c68: if (r6l != 0) goto L0c6e
    0c6c: A = 0x20
  L0c6e:
    0c72: if (A <u 0x2) goto L0c7a
    0c76: A = A + 0xfe
    0c78: r6l = A + 0xfe
    0c78: goto L0c7e
  L0c7a:
    0c7c: A = 0x0
    0c7e: r6l = 0x0
  L0c7e:
    0c8c: return

// ==== 0c8e rx_frame_waiting  callers: 2eee 0cd8
    0c9e: A = 0xff
    0caa: if (mf8f2 == mf8f3) goto L0cb0
    0cae: A = 0x0
  L0cb0:
    0cc0: return

// ==== 0cc2 rx_get_frame  callers: 2f00
    0cd6: L18 = 0x0
    0cd8: r6 = rx_frame_waiting({r6h:0x0})
    0cdc: L17 = r6l
    0ce2: if (r6l == 0) goto L0ce8
    0ce4: goto L0daa
  L0ce8:
    0cf2: L17 = mf8cb[mf8f2]
  L0cf6:
    0cfe: if (L18 >=u L17) goto L0d3a
    0d0a: if (mf8f2 == mf8f3) goto L0d3a
    0d0e: mf8f2 = mf8f2 + 1
    0d14: if (mf8f2 + 1 != 0x20) goto L0d1c
    0d18: mf8f2 = 0x0
  L0d1c:
    0d30: *({hi(A) + 0x0 +C:lo(A) + L18}) = mf8cb[mf8f2]
    0d36: L18 = L18 + 1
    0d38: goto L0cf6
  L0d3a:
    0d40: mf8f2 = mf8f2 + 1
    0d46: if (mf8f2 + 1 != 0x20) goto L0d4e
    0d4a: mf8f2 = 0x0
  L0d4e:
    0d50: L18 = 0x1
    0d54: L16 = 0x0
  L0d58:
    0d60: if (L18 >u L17) goto L0da8
    0d92: ofs10[(L16 + L16) + A].w = {(mffff[{hi(A) + 0x0 +C:lo(A) + L18}]) | 0x0:0x0 | (*({hi(A) + 0x0 +C:lo(A) + L18}))}
    0d9a: L18 = L18 + 0x2
    0da2: L16 = L16 + 1
    0da6: goto L0d58
  L0da8:
    0da8: goto L0dec
  L0daa:
    0dac: L18 = 0x0
  L0dae:
    0db2: if (L18 >u 0x8) goto L0dca
    0dc0: *({hi(A) + 0x0 +C:lo(A) + L18}) = 0x0
    0dc6: L18 = L18 + 1
    0dc8: goto L0dae
  L0dca:
    0dcc: L18 = 0x0
  L0dce:
    0dd2: if (L18 >u 0x4) goto L0dec
    0de0: ofs10[(L18 + L18) + A].w = 0x0
    0de8: L18 = L18 + 1
    0dea: goto L0dce
  L0dec:
    0e02: return

// ==== 0e04 send_word  callers: 34dc 3512 32a2 338e 33b0 33c0 2cd0 2cee 2f4c 3092 2a98 2a5e 1c94 2c68 2c2e 1dcc 1e36 1e3e 2ec6
    0e1a: L17 = A
    0e22: L16 = Al
    0e2e: r6 = queue_message({hi(r7 + 1):0x2}, r7 + 1)
    0e34: L18 = r6l
    0e48: return

// ==== 0e4a serial_init  callers: 19ec
    0e58: asm: orc #h80,ccr
    0e5e: mf8ef = Al
    0e64: mf8ee = 0x0
    0e6a: SMR0 = 0x2
    0e6e: BRR0 = 0x1
    0e74: if (SSR0 & 0xf8 == 0) goto L0e80
    0e78: Al = RDR0
    0e7e: SSR0 = 0x87
  L0e80:
    0e82: mf8eb = 0x0
    0e86: mf8a7 = 0x0
    0e8a: mf8f2 = 0x0
    0e8e: mf8f3 = 0x0
    0e92: mf8a5 = 0x0
    0e96: mf8a8 = 0x0
    0e9c: mf8ca = 0xff
    0ea2: mf8f1 = 0xfa
    0eac: if (mf8ef != 0x20) goto L0ec2
    0eb4: P2DR = (P2DR & 0x3f) | 0x40
    0eb8: mf8a4 = 0x0
    0ebc: mf8f0 = 0x0
    0ec0: goto L0ed2
  L0ec2:
    0ec6: P2DR = P2DR & 0x3f
    0eca: mf8a4 = 0x1
    0ece: mf8f0 = 0x1
  L0ed2:
    0ed4: SCR0 = 0xf0
    0ed6: asm: andc #h7f,ccr
    0ee6: return

// ==== 0ee8 sub_0ee8  callers: NONE
    0f04: return

// ==== 0f06 rs485_tx_isr vec_TXI0  callers: NONE
    0f18: L16 = 0x0
    0f1a: SCR0.7 = 0
    0f22: if (mf8a4 != 0) goto L0f28
    0f24: goto L101a
  L0f28:
    0f2c: P2DR = P2DR & 0x3f
    0f2e: SCR0.4 = 1
    0f38: mf8f0 = mf8f0 - 1
    0f3e: if (mf8f0 - 1 == 0) goto L0f44
    0f40: goto L100e
  L0f44:
    0f46: mf8a4 = 0x0
    0f50: if (mf8f1 != 0xf0) goto L0f64
    0f56: mf8a5 = mf8a7
    0f5c: mf8f1 = 0xfc
    0f60: goto L0ffa
    0f64: r6l = 0xfc
  L0f64:
    0f66: if (r6l != 0xfe) goto L0f72
    0f6a: mf8f1 = 0xfa
    0f6e: goto L0ffa
    0f72: r6l = 0xfa
  L0f72:
    0f74: if (r6l != 0xf3) goto L0f9a
    0f7c: mf8f4 = mf8f4 + 1
    0f82: if (mf8f4 + 1 <=u 0xa) goto L0f92
    0f86: mf8f1 = 0xfa
    0f8c: mf8f4 = 0x1
    0f90: goto L0f98
  L0f92:
    0f94: mf8f1 = 0xfc
  L0f98:
    0f98: goto L0ffa
  L0f9a:
    0f9c: if (r6l != 0xfb) goto L0fe0
    0fa4: if (mf8ee <=u 0x5f) goto L0fc0
    0fa8: mf8f1 = 0xfe
    0fae: mf8ee = 0x0
    0fb4: mf8f4 = 0x1
    0fba: mf8a6 = 0x0
    0fbe: goto L0fde
    0fc0: r6l = 0x0
  L0fc0:
    0fc2: if (r6l != 0) goto L0fde
    0fc6: mf8ec = 0xff
    0fcc: mf8f1 = 0xfa
    0fd2: mf8ee = 0x0
    0fd6: mf8a6 = 0x0
    0fda: mf8a7 = 0x0
  L0fde:
    0fde: goto L0ffa
  L0fe0:
    0fe2: mf8ec = 0xff
    0fe8: mf8f1 = 0xfa
    0fee: mf8ee = 0x0
    0ff2: mf8a6 = 0x0
    0ff6: mf8a7 = 0x0
  L0ffa:
    0ffc: mf8ca = 0xff
    1004: mf8eb = mf8f3
    100a: mf8ed = 0x0
  L100e:
    1010: TDR0 = L16
    1012: SCR0.7 = 1
    1016: goto L130a
  L101a:
    101e: if (mf8f0 != 0) goto L1040
    1020: SCR0.4 = 0
    1026: mf8a9 = 0x0
    1030: mf8f0 = mf8f0 + 1
    1036: TDR0 = L16
    1038: SCR0.7 = 1
    103c: goto L130a
    1040: r6l = L16
  L1040:
    1042: if (r6l >u 0x2) goto L1048
    1044: goto L120a
  L1048:
    104a: if (r6l <=u 0x3) goto L1050
    104c: goto L120a
  L1050:
    1056: P2DR = (P2DR & 0x3f) | 0x40
    105e: if (mf8f1 != 0xfe) goto L10c2
    106a: L16 = mf8aa[mf8a6]
    1074: mf8ec = mf8aa[mf8a6]
    1080: if (mf8aa[mf8a6] != 0) goto L109a
    1084: L16 = 0xfe
    1088: mf8f1 = 0xfc
    108e: mf8f0 = 0x0
    1094: mf8f4 = 0x1
    1098: goto L10be
  L109a:
    109e: if (mf8a9 != 0) goto L10b4
    10a6: mf8f0 = mf8f0 - 1
    10b0: mf8a6 = mf8a6 + 1
  L10b4:
    10ba: mf8a9 = mf8a9 + 1
  L10be:
    10be: goto L11f4
  L10c2:
    10c4: if (r6l != 0xfb) goto L1122
    10ca: if (mf8a9 != 0) goto L10dc
    10d2: mf8f0 = mf8f0 - 1
    10d8: L16 = 0xfb
    10da: goto L1114
  L10dc:
    10e6: if (mf8aa[mf8a6] != 0) goto L1104
    10ee: L16 = mf8ee + 0x21
    10f6: mf8ee = mf8ee + 1
    10fc: if (mf8ee + 1 <=u 0x5f) goto L1102
    1100: L16 = 0xfd
  L1102:
    1102: goto L1114
  L1104:
    110c: L16 = mf8aa[r6l]
    1110: mf8a6 = r6l + 1
  L1114:
    111a: mf8a9 = mf8a9 + 1
    111e: goto L11f4
    1122: r6l = mf8a9 + 1
  L1122:
    1124: if (r6l == 0xfd) goto L112a
    1128: if (r6l != 0xf5) goto L1134
  L112a:
    112e: L16 = mf8ef
    1130: goto L11f4
    1134: r6l = mf8ef
  L1134:
    1136: if (r6l != 0xfa) goto L1140
    113a: L16 = 0xfa
    113c: goto L11f4
    1140: r6l = 0xfa
  L1140:
    1142: if (r6l != 0xfc) goto L114e
    1148: L16 = mf8ee
    114a: goto L11f4
    114e: r6l = mf8ee
  L114e:
    1150: if (r6l == 0xf1) goto L1156
    1152: goto L11ec
  L1156:
    115c: mf8f0 = mf8f0 - 1
    1164: if (mf8a9 != 0) goto L1186
    1168: L16 = 0xf1
    1176: mf8a6 = mf884[mf8a5] + 0x2
    117a: mf8a7 = mf8a5
    1180: mf8ed = 0x0
    1184: goto L11d6
  L1186:
    118a: if (mf8a6 == 0) goto L11c0
    119c: mf8ed = mf884[mf8a7] + mf8ed
    11a8: L16 = mf884[mf8a7]
    11b0: mf8a7 = mf8a7 + 1
    11b6: if (mf8a7 + 1 <u 0x20) goto L11be
    11ba: mf8a7 = 0x0
  L11be:
    11be: goto L11d6
  L11c0:
    11ca: L16 = 0x0 - mf8ed
    11d2: mf8f0 = mf8f0 + 1
  L11d6:
    11dc: mf8a9 = mf8a9 + 1
    11e6: mf8a6 = mf8a6 - 1
    11ea: goto L11f4
    11ec: r6l = mf8a6 - 1
  L11ec:
    11ee: if (r6l != 0xf9) goto L11f4
    11f2: L16 = 0xf9
  L11f4:
    11fa: mf8f0 = mf8f0 + 1
    1200: TDR0 = L16
    1202: SCR0.7 = 1
    1206: goto L130a
    120a: r6l = L16
  L120a:
    120c: mf8f0 = r6l + 1
    1212: if (r6l + 1 >u 0x5) goto L1218
    1214: goto L1302
  L1218:
    121c: P2DR = P2DR & 0x3f
    1224: if (mf8f1 != 0xfa) goto L1284
    122c: if (mf8ef != 0x20) goto L126c
    1230: mf8f0 = 0x0
    1234: mf8a4 = 0x0
    123c: if (mf8f4 != 0) goto L124c
    1240: mf8f1 = 0xfb
    1246: mf8a6 = 0x1
    124a: goto L126a
    124c: r6l = 0x1
  L124c:
    124e: mf8f4 = r6l + 1
    1254: if (r6l + 1 <=u 0xa) goto L125e
    1258: mf8f4 = 0x0
    125c: goto L126a
  L125e:
    1260: mf8f1 = 0xfe
    1266: mf8a6 = 0x0
  L126a:
    126a: goto L1278
  L126c:
    126e: mf8a4 = 0x1
    1274: mf8f0 = 0x66
  L1278:
    127a: mf8ee = 0x0
    127e: SCR0.7 = 1
    1282: goto L12fc
    1284: r6l = 0x0
  L1284:
    1286: if (r6l != 0xfb) goto L129a
    128a: mf8f0 = 0xc
    1290: mf8a4 = 0x1
    1294: SCR0.7 = 1
    1298: goto L12fc
    129a: r6l = 0x1
  L129a:
    129c: if (r6l != 0xfe) goto L12b0
    12a0: mf8f0 = 0x34
    12a6: mf8a4 = 0x1
    12aa: SCR0.7 = 1
    12ae: goto L12fc
    12b0: r6l = 0x1
  L12b0:
    12b2: if (r6l != 0xfc) goto L12cc
    12b6: mf8f1 = 0xf3
    12bc: mf8a4 = 0x1
    12c2: mf8f0 = 0xc
    12c6: SCR0.7 = 1
    12ca: goto L12fc
    12cc: r6l = 0xc
  L12cc:
    12ce: if (r6l != 0xf1) goto L12e8
    12d2: mf8f0 = 0xc
    12d8: mf8f1 = 0xf0
    12de: mf8a4 = 0x1
    12e2: SCR0.7 = 1
    12e6: goto L12fc
    12e8: r6l = 0x1
  L12e8:
    12ea: if (r6l != 0xf9) goto L12f8
    12ee: mf8f1 = 0xf3
    12f2: SCR0.4 = 1
    12f6: goto L12fc
  L12f8:
    12f8: SCR0.4 = 1
  L12fc:
    12fe: TDR0 = L16
    1300: goto L130a
  L1302:
    1304: TDR0 = L16
    1306: SCR0.7 = 1
  L130a:
    130a: asm: orc #h80,ccr
    130c: SSR0.7 = 0
    1310: asm: andc #h7f,ccr
    1322: return

// ==== 1324 rs485_rx_isr vec_ERI0  callers: NONE
    133a: mf8cb[mf8eb] = RDR0
    1342: if (SSR0 & 0x38 == 0) goto L135c
    1348: SSR0 = SSR0 & 0xc7
    1350: mf8eb = mf8f3
    1358: mf8cb[mf8f3] = 0x0
  L135c:
    135c: SSR0.6 = 0
    136e: mf8ed = mf8cb[{r6h:mf8eb}] + mf8ed
    1376: if (mf8a4 == 0) goto L1382
    137e: mf8f0 = mf8f0 + 1
  L1382:
    138c: if (mf8eb == mf8f3) goto L1392
    138e: goto L170c
  L1392:
    1398: if (mf8ca == 0xff) goto L139e
    139a: goto L170c
  L139e:
    13a6: if (mf8cb[{r6h:mf8eb}] != 0) goto L13ac
    13a8: goto L170c
  L13ac:
    13ae: mf8ed = 0x0
    13b4: mf8f0 = 0x34
    13ba: mf8a4 = 0x1
    13c8: if (mf8cb[{r6h:mf8eb}] != 0xfa) goto L141a
    13d0: if (mf8f1 == 0xf4) goto L141a
    13d4: mf8ee = 0x0
    13d8: mf8a6 = 0x0
    13dc: mf8a7 = 0x0
    13e6: if (mf8ef != 0x20) goto L1402
    13ea: mf8f0 = 0x0
    13ee: mf8a4 = 0x0
    13f4: mf8f1 = 0xfa
    13fa: TDR0 = 0x0
    13fc: SCR0.7 = 1
    1400: goto L1416
  L1402:
    1406: if (mf8f4 != 0) goto L1410
    140a: mf8f1 = 0xf5
    140e: goto L1416
  L1410:
    1412: mf8f1 = 0xfd
  L1416:
    1416: goto L170c
  L141a:
    1420: if (mf8f1 != 0xf3) goto L147a
    1430: if (mf8cb[{r6h:mf8eb}] != mf8ef) goto L145e
    143c: if (mf8a5 != mf8a8) goto L1446
    1440: mf8f1 = 0xfc
    1444: goto L144c
  L1446:
    1448: mf8f1 = 0xf1
  L144c:
    144e: mf8f0 = 0x0
    1452: mf8a4 = 0x0
    1456: TDR0 = 0x0
    1458: SCR0.7 = 1
    145c: goto L1470
  L145e:
    1468: if (mf8cb[{r6h:mf8eb}] != 0xf1) goto L1470
    146c: mf8f1 = 0xf4
  L1470:
    1472: mf8f4 = 0x1
    1476: goto L170c
    147a: r6l = 0x1
  L147a:
    147c: if (r6l != 0xfd) goto L14e0
    148c: if (mf8cb[{r6h:mf8eb}] != mf8ef) goto L14b0
    1498: if (mf8a7 == mf8ef) goto L14ae
    149c: mf8f0 = 0x0
    14a0: mf8a4 = 0x0
    14a4: mf8a7 = mf8ef
    14a8: TDR0 = 0x0
    14aa: SCR0.7 = 1
  L14ae:
    14ae: goto L14dc
  L14b0:
    14ba: if (mf8cb[{r6h:mf8eb}] != 0xfe) goto L14c4
    14be: mf8f1 = 0xf3
    14c2: goto L14dc
  L14c4:
    14ce: if (mf8a7 == mf8ef) goto L14dc
    14d8: mf8ee = mf8cb[{r6h:mf8eb}]
  L14dc:
    14dc: goto L170c
  L14e0:
    14e2: if (r6l != 0xf5) goto L1552
    14ee: if (mf8cb[{r6h:mf8eb}] != 0xfb) goto L1500
    14f6: if (mf8a6 == 0xfd) goto L1500
    14fa: mf8a6 = 0xfb
    14fe: goto L1536
  L1500:
    1506: if (mf8a6 != 0xfb) goto L1536
    150a: mf8a6 = 0x0
    151c: if (mf8cb[{r6h:mf8eb}] != mf8ef) goto L1536
    1520: mf8f0 = 0x0
    1524: mf8a4 = 0x0
    152a: mf8a6 = 0xfd
    1530: TDR0 = 0x0
    1532: SCR0.7 = 1
  L1536:
    1540: if (mf8cb[{r6h:mf8eb}] != 0xfd) goto L154e
    1544: mf8f1 = 0xfd
    154a: mf8f4 = 0x1
  L154e:
    154e: goto L170c
  L1552:
    1554: if (r6l != 0xfb) goto L15c0
    155a: if (mf8ee == 0) goto L1594
    1570: if ({r6h:mf8cb[{r6h:mf8eb}]} != {0x0 + 0x0 +C:mf8ee + 0x20}) goto L1592
    1580: mf8aa[{r6h:mf8a6}] = mf8cb[mf8eb]
    1588: mf8a6 = mf8a6 + 1
    158e: mf8aa[mf8a6 + 1] = 0x0
  L1592:
    1592: goto L15b2
  L1594:
    15a6: if (mf8a9[{r6h:mf8a6}] == mf8cb[{r6h:mf8eb}]) goto L15b2
    15ae: mf8a6 = mf8a6 - 1
  L15b2:
    15b4: mf8f0 = 0x0
    15b8: mf8a4 = 0x0
    15bc: goto L170c
    15c0: r6l = 0x0
  L15c0:
    15c2: if (r6l != 0xf0) goto L15de
    15c6: mf8f1 = 0xfc
    15cc: mf8f0 = 0x0
    15d0: mf8a4 = 0x0
    15d4: TDR0 = 0x0
    15d6: SCR0.7 = 1
    15da: goto L170c
    15de: r6l = 0x0
  L15de:
    15e0: if (r6l != 0xf4) goto L160c
    15ec: mf8f6 = mf8cb[{r6h:mf8eb}] + 0x1
    15f8: mf8ca = mf8cb[mf8eb]
    1604: mf8ed = mf8cb[mf8eb] + mf8ed
    1608: goto L170c
    160c: r6l = mf8cb[mf8eb] + mf8ed
    160c: r6h = mf8cb[mf8eb]
  L160c:
    160e: if (r6l == 0xf2) goto L1614
    1610: goto L16ce
  L1614:
    161e: if (mf8cb[{r6h:mf8eb}] != 0xf1) goto L1632
    1626: if (mf8a9 == 0xf4) goto L1632
    162a: mf8a9 = 0xf1
    162e: goto L16cc
  L1632:
    1638: if (mf8a9 != 0xf1) goto L1650
    163c: mf8a9 = 0xf4
    164a: mf8f6 = mf8cb[{r6h:mf8eb}] + 0x1
    164e: goto L16cc
    1650: r6l = mf8eb
  L1650:
    1652: if (r6l != 0xf4) goto L168a
    1658: if (mf8f6 != 0) goto L167e
    165c: mf8ca = 0xff
    1664: mf8eb = mf8f3
    166a: mf8ed = 0x0
    1674: mf8cb[{r6h:mf8f3}] = 0x0
    167a: mf8a9 = 0x0
  L167e:
    1684: mf8f6 = mf8f6 - 1
    1688: goto L16cc
  L168a:
    1698: if (mf8cb[{r6h:mf8eb}] != mf8ef) goto L16c6
    16a4: if (mf8a5 != mf8a8) goto L16ae
    16a8: mf8f1 = 0xfc
    16ac: goto L16b4
  L16ae:
    16b0: mf8f1 = 0xf1
  L16b4:
    16b6: mf8f0 = 0x0
    16ba: mf8a4 = 0x0
    16be: TDR0 = 0x0
    16c0: SCR0.7 = 1
    16c4: goto L16cc
  L16c6:
    16c8: mf8f1 = 0xf3
  L16cc:
    16cc: goto L170c
  L16ce:
    16d0: if (r6l != 0xfe) goto L170c
    16d4: mf8f0 = 0x0
    16d8: mf8a4 = 0x0
    16e4: mf8ee = mf8cb[{r6h:mf8eb}]
    16fa: if (mf8cb[mf8eb] == mf8aa[mf8a6]) goto L170c
    16fe: mf8f1 = 0xfa
    1704: mf8ee = 0x0
    1708: mf8a7 = 0x0
  L170c:
    1712: if (mf8ca >u 0x8) goto L1786
    1718: if (mf8f6 != 0) goto L177a
    171e: if (mf8ed != 0) goto L173e
    1726: if (mf8f5 <=u 0x3) goto L173e
    172c: if (mf8f7 != 0) goto L173e
    1732: mf8f3 = mf8eb
    1738: mf8f1 = 0xf2
    173c: goto L175a
  L173e:
    1740: mf8f0 = 0x0
    1746: mf8f1 = 0xf9
    174c: mf8a4 = 0x0
    1750: TDR0 = 0x0
    1752: SCR0.7 = 1
    1756: mf8f7 = 0x0
  L175a:
    175c: mf8ca = 0xff
    1764: mf8eb = mf8f3
    176a: mf8ed = 0x0
    1776: mf8cb[mf8f3] = 0x0
  L177a:
    1780: mf8f6 = mf8f6 - 1
    1784: goto L17c0
    1786: r6l = mf8f6 - 1
  L1786:
    1788: if (r6l == 0xff) goto L17c0
    178e: if (mf8f6 != 0) goto L17b6
    1792: mf8ca = 0xff
    179a: mf8eb = mf8f3
    17a0: mf8ed = 0x0
    17ac: mf8cb[mf8f3] = 0x0
    17b2: mf8f1 = 0xf2
  L17b6:
    17bc: mf8f6 = mf8f6 - 1
  L17c0:
    17c6: if (mf8ca >u 0x8) goto L1814
    17d2: if (mf8f2 <=u mf8eb) goto L17dc
    17d6: mf8f5 = mf8f2 - mf8eb
    17da: r6l = mf8f2 - mf8eb
    17da: goto L17e6
    17dc: r6l = mf8f2 - mf8eb
    17dc: r5l = mf8eb
  L17dc:
    17e2: mf8f5 = 0x20 - (r5l - r6l)
    17e6: r6l = 0x20 - (r5l - r6l)
  L17e6:
    17e8: if (r6l != 0) goto L17f0
    17ec: mf8f5 = 0x1f
  L17f0:
    17f6: if (mf8f5 <=u 0x2) goto L180e
    17fe: mf8eb = mf8eb + 1
    1804: if (mf8eb + 1 != 0x20) goto L180c
    1808: mf8eb = 0x0
  L180c:
    180c: goto L1814
  L180e:
    1810: mf8f7 = 0x1
  L1814:
    1814: asm: andc #h7f,ccr
    1824: return

// ==== 1826 send_two_words  callers: 2f3e 2c7c 2c94 2c4a 2e84
    183e: L19 = A
    1846: L18 = Al
    184e: L17 = B0
    1856: L16 = B0l
    1862: r6 = queue_message({hi(r7 + 1):0x4}, r7 + 1)
    1868: L20 = r6l
    186e: sp op
    187c: return

// ==== 187e queue_message  callers: 0e2e 19c6 1862
    1892: L18 = 0xff
    189e: if (mf8f2 <=u mf8f3) goto L18a8
    18a2: L17 = mf8f2 - mf8f3
    18a6: r6l = mf8f2 - mf8f3
    18a6: goto L18b2
    18a8: r6l = mf8f2 - mf8f3
    18a8: r5l = mf8f3
  L18a8:
    18ae: L17 = 0x20 - (r5l - r6l)
    18b2: r6l = 0x20 - (r5l - r6l)
  L18b2:
    18b4: if (r6l != 0) goto L18bc
    18b8: L17 = 0x1f
  L18bc:
    18c2: if (L17 >u 0x2) goto L18c8
    18c4: goto L1954
  L18c8:
    18c8: r6 = tx_queue_free(r6)
    18d0: L17 = r6l
    18d6: if (Al >u r6l) goto L1952
    18de: L17 = mf8a8
    18e8: mf884[mf8a8] = Al
    18ee: L16 = 0x0
  L18f2:
    18fc: if (Al <=u L16) goto L1932
    1904: L17 = L17 + 1
    190a: if (L17 + 1 != 0x20) goto L1912
    190e: L17 = 0x0
  L1912:
    1922: mf884[r6l] = *({hi(B0) + 0x0 +C:lo(B0) + L16})
    192c: L16 = L16 + 1
    1930: goto L18f2
  L1932:
    1938: L17 = L17 + 1
    193e: if (L17 + 1 != 0x20) goto L1946
    1942: L17 = 0x0
  L1946:
    1948: L18 = 0x0
    194e: mf8a8 = L17
  L1952:
    1952: goto L1958
  L1954:
    1956: L18 = 0x80
  L1958:
    196c: return

// ==== 196e send_four_words  callers: 3254 1f1e 208a
    1980: sp op
    1986: A = L4
    198c: Al = L3
    1994: L12 = B5
    199c: L11 = B5l
    19a4: L10 = B6
    19ac: L9 = B6l
    19b4: L8 = B7
    19bc: L7 = B7l
    19c6: r6 = queue_message({hi(r7):0x8}, r7)
    19cc: L6 = r6l
    19d4: sp op
    19e2: return

// ==== 19e4 main  callers: 01fc
    19e4: asm: orc #h80,ccr
    19e6: r6 = init(r6)
    19ec: r6 = serial_init({r6h:0x24})
  L19f0:
    19f0: r6 = handle_message(r6)
    19fa: if (mf908 != 0x1) goto L1a00
    19fc: r6 = kv_change({r6h:mf908})
  L1a00:
    1a06: if (mf909 != 0x1) goto L1a0e
    1a0a: r6 = filament_ramp({r6h:0x0})
  L1a0e:
    1a0e: r6 = check_ht_ready(r6)
    1a12: goto L19f0

// ==== 1a14 init  callers: 19e6
    1a22: r6 = init_ports(r6)
    1a26: r6 = init_state(r6)
    1a38: return

// ==== 1a3a init_ports  callers: 1a22
    1a4c: SYSCR = 0x41
    1a50: L16 = 0x0
    1a52: P1DDR = 0x0
    1a56: P2DDR = 0xff
    1a5a: P3DDR = 0x0
    1a5e: P4DDR = 0xff
    1a60: P6DDR = 0xff
    1a64: P8DDR = 0x0
    1a68: P9DDR = 0xff
    1a70: L16 = 0xb
    1a7e: r6 = sub_0730({r6h:0xb}, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    1a86: sp op
    1a9a: r6 = sub_08d6({r6h:0x0}, 0x0, 0x0, 0x60, 0xff, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    1aa2: sp op
    1ac2: r6 = sub_0a7a(0x0, 0x1, 0x0, 0x600, 0x7fff, 0x2, 0x0, 0x0, 0x0, 0x60, 0xff, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    1aca: sp op
    1adc: return

// ==== 1ade init_state  callers: 1a26
    1aee: P1DR = 0xff
    1af2: P2DR = 0xbf
    1af6: P3DR = 0xff
    1af8: P4DR = 0xff
    1afa: P6DR = 0xff
    1afc: P8DR = 0xff
    1b00: P9DR = 0xef
    1b02: P9DR.7 = 1
    1b06: P2DR.0 = 1
    1b0a: P9DR.5 = 1
    1b10: mf90f = 0x80
    1b16: mf910 = 0x0
    1b1a: P9DR.4 = 1
    1b1e: P9DR.1 = 1
    1b22: P9DR.3 = 0
    1b26: P9DR.2 = 1
    1b2a: P9DR.0 = 1
    1b2e: mf8fc = 0x0
    1b32: mf8fd = 0x0
    1b36: mf8fe = 0x0
    1b3a: mf8f8 = 0x0
    1b3e: mf905 = 0x0
    1b42: mf906 = 0x0
    1b46: mf907 = 0x0
    1b4a: mf90a = 0x0
    1b4e: mf90b = 0x0
    1b52: mf90c = 0x0
    1b56: mf8fb = 0x0
    1b5a: mf90e = 0x0
    1b5e: mf908 = 0x0
    1b62: mf8ff = 0x0
    1b6c: r6 = write_dac_latch({r6h:0xfe}, {r6h:0xff})
    1b74: mf909 = 0x0
    1b78: mf900 = 0x0
    1b7c: mf901 = 0x0
    1b80: mf902 = 0x0
    1b84: mf904 = 0x0
    1b88: mf90d = 0x0
    1b8e: mf903 = 0x0
    1b94: r6 = write_dac_latch({r6h:0xfd}, {r6h:0x0})
    1b9c: mf8f9 = 0x9a
    1ba0: mf8fa = 0x9a
    1ba8: r6 = write_dac_latch({r6h:0xf3}, {r6h:0x9a})
    1bbc: return

// ==== 1bbe kv_change  callers: 303c 19fc
    1bd4: if (mf867 != 0) goto L1c04
    1be6: r6 = sub_076c(0x2e02, 0x14, 0x4)
    1bf4: r6 = write_dac_latch({r6h:0xf3}, {r6h:0xff})
    1bfc: mf867 = 0x1
    1c00: mf908 = 0x1
  L1c04:
    1c0a: if (mf8ff >u 0x1a) goto L1c3a
    1c1c: r6 = math_0278(0x1e - mf8ff)
    1c24: r6 = math_0306(r6)
    1c28: L18 = r6l
    1c30: if (mf8ff.bit0 == 0) goto L1c38
    1c36: L18 = L18 + 1
  L1c38:
    1c38: goto L1c66
  L1c3a:
    1c4a: r6 = math_0278(0x39 - r6l)
    1c52: r6 = math_0306(r6)
    1c56: L18 = r6l
    1c5e: if (mf8ff.bit0 != 0) goto L1c66
    1c64: L18 = L18 + 1
  L1c66:
    1c6c: if (mf8fc != 0x3) goto L1ca8
    1c72: if (mf865 != 0) goto L1c9a
    1c76: mf865 = 0x1
    1c80: r6 = write_dac_latch({r6h:0xfe}, {r6h:L18})
    1c86: r6 = set_range_relays(r6)
    1c94: r6 = send_word({0x0 + 0x80 +C:mf8ff + 0x0})
    1c98: goto L1ca8
  L1c9a:
    1c9c: if (r6l != 0x1) goto L1ca8
    1ca0: mf865 = 0x2
    1ca4: r6 = filament_ramp({r6h:0x2})
  L1ca8:
    1cae: if (mf8fc <u 0x4) goto L1d06
    1cb4: if (mf90a != 0) goto L1cd2
    1cc0: mf8f9 = mf780[mf8ff]
    1ccc: mf8fa = mf7b5[mf8ff]
    1cd0: goto L1cec
  L1cd2:
    1cdc: mf8f9 = mf7fa[mf8ff]
    1ce8: mf8fa = mf82f[mf8ff]
  L1cec:
    1cec: r6 = set_bias_coarse(r6)
    1cf0: r6 = set_bias_fine(r6)
    1cf6: mf867 = 0x0
    1cfa: mf865 = 0x0
    1cfe: mf8fc = 0x0
    1d02: mf908 = 0x0
  L1d06:
    1d18: return

// ==== 1d1a set_range_relays  callers: 1c86
    1d2e: if (mf8ff >u 0x15) goto L1d3a
    1d30: P9DR.3 = 0
    1d34: P9DR.2 = 1
    1d38: goto L1d6a
    1d3a: r6l = mf8ff
  L1d3a:
    1d3c: if (r6l <u 0x16) goto L1d4c
    1d40: if (r6l >u 0x1a) goto L1d4c
    1d42: P9DR.3 = 0
    1d46: P9DR.2 = 1
    1d4a: goto L1d6a
  L1d4c:
    1d4e: if (r6l <u 0x1b) goto L1d5e
    1d52: if (r6l >u 0x2f) goto L1d5e
    1d54: P9DR.3 = 1
    1d58: P9DR.2 = 1
    1d5c: goto L1d6a
  L1d5e:
    1d60: if (r6l <u 0x30) goto L1d6a
    1d62: P9DR.3 = 1
    1d66: P9DR.2 = 0
  L1d6a:
    1d78: return

// ==== 1d7a ht_on_off  callers: 2fec 2ebe
    1d8e: if (Al != 0x1) goto L1dd2
    1d94: if (P8DR.bit0 != 0) goto L1dd2
    1d96: P9DR.7 = 0
    1d9a: P2DR.0 = 0
    1d9e: P9DR.0 = 0
    1da8: if (mf8f8 == 0x1) goto L1dc8
    1dba: r6 = sub_0ad0(0x3414, 0x1, 0xff)
    1dc4: mf8f8 = 0x1
  L1dc8:
    1dcc: r6 = send_word(0x4004)
    1dd0: goto L1e42
  L1dd2:
    1dd4: if (r6l != 0) goto L1e42
    1dd6: P9DR.7 = 1
    1dda: P2DR.0 = 1
    1dde: P9DR.5 = 1
    1de2: P9DR.0 = 1
    1de8: mf8f8 = 0x0
    1dec: mf905 = 0x0
    1df0: mf907 = 0x0
    1df4: mf909 = 0x0
    1dfa: mf903 = 0x0
    1e00: r6 = write_dac_latch({r6h:0xfd}, {r6h:0x0})
    1e14: r6 = sub_0ad0(0x3414, 0x1, 0x0)
    1e1e: mf8fd = 0x0
    1e22: mf8fe = 0x0
    1e26: mf90b = 0x0
    1e2a: P2DR.5 = 1
    1e2e: r6 = clear_load_average({r6h:0x0})
    1e36: r6 = send_word(0x4002)
    1e3e: r6 = send_word(0x6100)
  L1e42:
    1e50: return

// ==== 1e52 load_bias_entry  callers: 31be 3202
    1e64: sp op
    1e6a: A = 0x1f01
    1e70: L12 = 0x100
    1e76: L10 = 0x0
    1e7a: L8 = 0x0
    1e84: if (L5 != 0x2) goto L1ebc
    1e8e: mf780[B4l] = B5l
    1e96: mf7b5[B4l] = B6l
    1ea4: L10 = L10 + mf780[B4l]
    1eb6: L8 = L8 + mf7b5[B4l]
    1eba: goto L1efc
  L1ebc:
    1ec4: mf7fa[{r6h:B4l}] = B5l
    1ecc: mf82f[{r6h:B4l}] = B6l
    1ed4: A = 0x1f0a
    1ee6: L10 = L10 + mf7fa[B4l]
    1ef8: L8 = L8 + mf82f[B4l]
  L1efc:
    1f10: L12 = L12 + {r6h:B4l}
    1f1e: r6 = send_four_words(A, L12 + {r6h:B4l}, L10, L8)
    1f2c: sp op
    1f3a: return

// ==== 1f3c store_bias  callers: 30dc 3138
    1f4e: sp op
    1f54: A = 0x1f01
    1f5a: L12 = 0x100
    1f60: L10 = 0x0
    1f64: L8 = 0x0
    1f68: L6 = 0x0
    1f72: if (B5l >u 0x19) goto L1f7c
    1f7a: if (hi(B5l /% 0x5) == 0) goto L1f98
  L1f7c:
    1f82: if (B5l <u 0x1b) goto L1fc4
    1f86: if (B5l >u 0x2f) goto L1fc4
    1f90: r6 = math_02d0(B5l - 2)
    1f96: if (r6 != 0) goto L1fc4
  L1f98:
    1f9e: if (B5l == 0x25) goto L1fa8
    1fa2: if (B5l == 0x2a) goto L1fa8
    1fa6: if (B5l != 0x2f) goto L1fbe
  L1fa8:
    1fac: if (B6l != 0) goto L1fbc
    1fb4: if (B7l <u 0xc) goto L1fbc
    1fb8: L6 = 0x1
  L1fbc:
    1fbc: goto L1fc4
  L1fbe:
    1fc0: L6 = 0x1
  L1fc4:
    1fca: if (L6 != 0x1) goto L2004
    1fd2: if (L3 != 0x2) goto L1fec
    1fde: mf780[B5l] = B6l
    1fe6: mf7b5[B5l] = B7l
    1fea: goto L2002
  L1fec:
    1ff6: mf7fa[B5l] = B6l
    1ffe: mf82f[B5l] = B7l
  L2002:
    2002: goto L200c
  L2004:
    2008: L12 = 0xff00
  L200c:
    2018: L12 = L12 + B5l
    2022: if (L3 != 0x2) goto L204a
    2032: L10 = L10 + mf780[B5l]
    2044: L8 = L8 + mf7b5[B5l]
    2048: r5 = L8 + mf7b5[B5l]
    2048: goto L2076
  L204a:
    204e: A = 0x1f0a
    2060: L10 = L10 + mf7fa[B5l]
    2072: L8 = L8 + mf82f[B5l]
    2076: r5 = L8 + mf82f[B5l]
  L2076:
    208a: r6 = send_four_words(A, L12, L10, r5)
    2098: sp op
    20a6: return

// ==== 20a8 interpolate_bias  callers: 31d0 3214 30ee 314a
    20ba: sp op
    20c2: if (B13l >u 0x19) goto L20ce
    20cc: if (hi(B13l /% 0x5) == 0) goto L20f6
  L20ce:
    20d4: if (B13l >=u 0x1b) goto L20da
    20d6: goto L2a24
    20da: r6l = B13l
  L20da:
    20dc: if (r6l <=u 0x2f) goto L20e2
    20de: goto L2a24
  L20e2:
    20ea: r6 = math_02d0(r6l - 2)
    20f0: if (r6 == 0) goto L20f6
    20f2: goto L2a24
  L20f6:
    20fa: if (B13l != 0) goto L2112
    20fe: L10 = 0x0
    2106: L12 = 0x40a0
    210c: A = 0x5
    210e: goto L21b8
    2112: r6h = 0x0
    2112: r6l = 0x5
  L2112:
    2114: if (r6l != 0x19) goto L213c
    2118: L10 = 0x0
    2120: L12 = 0x4000
    2124: L6 = 0x0
    212c: L8 = 0x40a0
    2132: A = 0x1b
    2136: Al = 0x14
    213a: goto L21b8
    213c: r6h = 0x0
    213c: r6l = 0x14
  L213c:
    213e: if (r6l != 0x1b) goto L2166
    2142: L10 = 0x0
    214a: L12 = 0x40a0
    214e: L6 = 0x0
    2156: L8 = 0x4000
    215c: A = 0x20
    2160: Al = 0x19
    2164: goto L21b8
    2166: r6h = 0x0
    2166: r6l = 0x19
  L2166:
    2168: if (r6l != 0x2f) goto L2190
    216c: L10 = 0x0
    2174: L12 = 0x4120
    2178: L6 = 0x0
    2180: L8 = 0x40a0
    2186: A = 0x39
    218a: Al = 0x2a
    218e: goto L21b8
  L2190:
    2192: L10 = 0x0
    219a: L12 = 0x40a0
    219e: L6 = 0x0
    21a2: L8 = 0x40a0
    21ac: A = B13l + 0x5
    21b4: Al = B13l + 0xfb
  L21b8:
    21be: if (B5l == 0x2) goto L21c4
    21c0: r6l = B5l
    21c0: goto L25f2
  L21c4:
    21ca: if (B13l != 0x2f) goto L2210
    21d2: r6 = sub_06c0({r6h:mf780[{r6h:B13l}]})
    21de: r6 = sub_0446(r6)
    21e2: L2 = r6
    21e6: L4 = r5
    21f6: r6 = sub_06c0(mf7b5[B13l])
    2202: r6 = sub_0446(r6)
    2206: B0 = r6
    220a: L0 = r5
    220e: goto L226e
  L2210:
    221e: asm: bld #7,r6h
    2224: r6 = sub_06a4({r6h:mf780[r6]} - mf780[A])
    2230: r6 = sub_0446(r6)
    2234: L2 = r6
    2238: L4 = r5
    2250: asm: bld #7,r6h
    2256: r6 = sub_06a4(mf7b5[B13l] - mf7b5[A])
    2262: r6 = sub_0446(r6)
    2266: B0 = r6
    226a: L0 = r5
  L226e:
    2270: B4 = 0x0
    2278: B3 = 0x3f80
  L227c:
    228c: r6 = sub_070e(B4)
    2290: if (? <s ?) goto L2296
    2292: goto L2456
  L2296:
    229c: if (B13l == 0x2f) goto L22a2
    229e: goto L235c
  L22a2:
    22b2: if (w:w:w:B4 >=s 0) goto L22b8
    22b4: goto L2358
  L22b8:
    22c8: r6 = sub_0346(L2)
    22d2: r6 = sub_0560(r6)
    22d6: B2 = r6
    22da: B1 = r5
    22e6: r6 = sub_0648(B4)
    22fe: r6 = sub_0648(B2, A - r6l)
    2304: mf780[pop] = r6l
    2318: r6 = sub_0346(B0, ?)
    2322: r6 = sub_0560(r6, ?)
    2326: B2 = r6
    232a: B1 = r5
    2336: r6 = sub_0648(B4, ?)
    234e: r6 = sub_0648(B2, A - r6l, A - r6l)
    2354: mf7b5[pop] = r6l
  L2358:
    2358: goto L2438
  L235c:
    2366: r6 = sub_06c0(mf780[A], ?, ?)
    2382: r6 = sub_0346(L2, r5, r6, r6, r6)
    238a: r6 = sub_0560(r6, ?, ?, ?, ?)
    2394: r6 = sub_0560(r6, ?, ?, ?, ?)
    2398: B2 = r6
    239c: B1 = r5
    23a8: r6 = sub_0648(B4, ?, ?, ?, ?)
    23c0: r6 = sub_0648(B2, ?, A - r6l, A - r6l, A - r6l, A - r6l)
    23c6: mf780[pop] = r6l
    23d4: r6 = sub_06c0(mf7b5[A], ?, ?, ?, ?, ?)
    23f0: r6 = sub_0346(B0, r5, r5, r6, r6, r6, r6, r6)
    23f8: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?)
    2402: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?)
    2406: B2 = r6
    240a: B1 = r5
    2416: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?)
    242e: r6 = sub_0648(B2, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    2434: mf7b5[pop] = r6l
  L2438:
    2446: r6 = sub_0560(B4, ?, ?, ?, ?, ?, ?, ?, ?)
    244a: B4 = r6
    244e: B3 = r5
    2452: goto L227c
  L2456:
    245a: if (B13l != 0) goto L2460
    245c: goto L25ee
  L2460:
    2472: asm: bld #7,r6h
    2478: r6 = sub_06a4(mf780[r6l] - mf780[Al], ?, ?, ?, ?, ?, ?, ?, ?)
    2484: r6 = sub_0446(r6, ?, ?, ?, ?, ?, ?, ?, ?)
    2488: L2 = r6
    248c: L4 = r5
    24a6: asm: bld #7,r6h
    24ac: r6 = sub_06a4(mf7b5[B13l] - mf7b5[Al], ?, ?, ?, ?, ?, ?, ?, ?)
    24b8: r6 = sub_0446(r6, ?, ?, ?, ?, ?, ?, ?, ?)
    24bc: B0 = r6
    24c0: L0 = r5
    24c6: B4 = 0x0
    24ce: B3 = 0x3f80
  L24d2:
    24e2: r6 = sub_070e(B4, ?, ?, ?, ?, ?, ?, ?, ?)
    24e6: if (? <s ?) goto L24ec
    24e8: goto L25ee
  L24ec:
    24f8: r6 = sub_06c0(mf780[Al], ?, ?, ?, ?, ?, ?, ?, ?)
    2514: r6 = sub_0346(L2, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6)
    251c: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2526: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    252a: B2 = r6
    252e: B1 = r5
    253a: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2554: r6 = sub_0648(B2, ?, ?, ?, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al})
    255a: mf780[pop] = r6l
    256a: r6 = sub_06c0(mf7b5[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2586: r6 = sub_0346(B0, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    258e: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2598: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    259c: B2 = r6
    25a0: B1 = r5
    25ac: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    25c6: r6 = sub_0648(B2, ?, ?, ?, ?, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al})
    25cc: mf7b5[pop] = r6l
    25de: r6 = sub_0560(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    25e2: B4 = r6
    25e6: B3 = r5
    25ea: goto L24d2
  L25ee:
    25ee: goto L2a24
  L25f2:
    25f4: if (r6l == 0x4) goto L25fa
    25f6: goto L2a24
  L25fa:
    2600: if (B13l != 0x2f) goto L2646
    2608: r6 = sub_06c0({r6h:mf7fa[{r6h:B13l}]}, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2614: r6 = sub_0446(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2618: L2 = r6
    261c: L4 = r5
    262c: r6 = sub_06c0(mf82f[B13l], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2638: r6 = sub_0446(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    263c: B0 = r6
    2640: L0 = r5
    2644: goto L26a4
  L2646:
    2654: asm: bld #7,r6h
    265a: r6 = sub_06a4({r6h:mf7fa[r6]} - mf7fa[A], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2666: r6 = sub_0446(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    266a: L2 = r6
    266e: L4 = r5
    2686: asm: bld #7,r6h
    268c: r6 = sub_06a4(mf82f[B13l] - mf82f[A], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2698: r6 = sub_0446(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    269c: B0 = r6
    26a0: L0 = r5
  L26a4:
    26a6: B4 = 0x0
    26ae: B3 = 0x3f80
  L26b2:
    26c2: r6 = sub_070e(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    26c6: if (? <s ?) goto L26cc
    26c8: goto L288c
  L26cc:
    26d2: if (B13l == 0x2f) goto L26d8
    26d4: goto L2792
  L26d8:
    26e8: if (w:w:w:B4 >=s 0) goto L26ee
    26ea: goto L278e
  L26ee:
    26fe: r6 = sub_0346(L2, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2708: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    270c: B2 = r6
    2710: B1 = r5
    271c: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2734: r6 = sub_0648(B2, ?, ?, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    273a: mf7fa[pop] = r6l
    274e: r6 = sub_0346(B0, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2758: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    275c: B2 = r6
    2760: B1 = r5
    276c: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2784: r6 = sub_0648(B2, ?, ?, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    278a: mf82f[pop] = r6l
  L278e:
    278e: goto L286e
  L2792:
    279c: r6 = sub_06c0(mf7fa[A], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    27b8: r6 = sub_0346(L2, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    27c0: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    27ca: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    27ce: B2 = r6
    27d2: B1 = r5
    27de: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    27f6: r6 = sub_0648(B2, ?, ?, ?, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    27fc: mf7fa[pop] = r6l
    280a: r6 = sub_06c0(mf82f[A], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2826: r6 = sub_0346(B0, r5, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    282e: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2838: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    283c: B2 = r6
    2840: B1 = r5
    284c: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2864: r6 = sub_0648(B2, ?, ?, ?, ?, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    286a: mf82f[pop] = r6l
  L286e:
    287c: r6 = sub_0560(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2880: B4 = r6
    2884: B3 = r5
    2888: goto L26b2
  L288c:
    2890: if (B13l != 0) goto L2896
    2892: goto L2a24
  L2896:
    28a8: asm: bld #7,r6h
    28ae: r6 = sub_06a4(mf7fa[r6l] - mf780[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    28ba: r6 = sub_0446(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    28be: L2 = r6
    28c2: L4 = r5
    28dc: asm: bld #7,r6h
    28e2: r6 = sub_06a4(mf82f[B13l] - mf7b5[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    28ee: r6 = sub_0446(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    28f2: B0 = r6
    28f6: L0 = r5
    28fc: B4 = 0x0
    2904: B3 = 0x3f80
  L2908:
    2918: r6 = sub_070e(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    291c: if (? <s ?) goto L2922
    291e: goto L2a24
  L2922:
    292e: r6 = sub_06c0(mf7fa[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    294a: r6 = sub_0346(L2, r5, r5, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    2952: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    295c: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2960: B2 = r6
    2964: B1 = r5
    2970: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    298a: r6 = sub_0648(B2, ?, ?, ?, ?, ?, ?, ?, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al})
    2990: mf7fa[pop] = r6l
    29a0: r6 = sub_06c0(mf82f[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    29bc: r6 = sub_0346(B0, r5, r5, r5, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    29c4: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    29ce: r6 = sub_0560(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    29d2: B2 = r6
    29d6: B1 = r5
    29e2: r6 = sub_0648(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    29fc: r6 = sub_0648(B2, ?, ?, ?, ?, ?, ?, ?, ?, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al})
    2a02: mf82f[pop] = r6l
    2a14: r6 = sub_0560(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2a18: B4 = r6
    2a1c: B3 = r5
    2a20: goto L2908
  L2a24:
    2a28: sp op
    2a36: return

// ==== 2a38 set_bias_coarse  callers: 2f64 2f96 3116 3170 1cec
    2a4e: r6 = write_dac_latch({r6h:0xfb}, {r6h:mf8f9})
    2a5e: r6 = send_word({0x0 + 0x82 +C:mf8f9 + 0x0})
    2a70: return

// ==== 2a72 set_bias_fine  callers: 2fa8 2fda 311a 3174 1cf0
    2a88: r6 = write_dac_latch({r6h:0xf7}, {r6h:mf8fa})
    2a98: r6 = send_word({0x0 + 0x83 +C:mf8fa + 0x0})
    2aaa: return

// ==== 2aac set_bei_sei  callers: 302e 2b48
    2ac0: if (Al <u 0x80) goto L2afc
    2ac2: mf90f = Al
    2ac8: if (Al != 0x81) goto L2ad0
    2aca: P9DR.4 = 0
    2ace: r6l = Al
    2ace: goto L2afc
  L2ad0:
    2ad6: if (mf906 != 0x1) goto L2ade
    2ad8: P9DR.4 = 0
    2adc: r6l = mf906
    2adc: goto L2afc
  L2ade:
    2ade: P9DR.4 = 1
    2ae8: if (Al != 0x80) goto L2afc
    2af0: if (mf910 != 0x1) goto L2af8
    2af2: P9DR.1 = 0
    2af6: r6l = mf910
    2af6: goto L2afc
    2af8: r6l = mf910
  L2af8:
    2af8: P9DR.1 = 1
  L2afc:
    2b0a: return

// ==== 2b0c set_collector  callers: 3082
    2b1e: L16 = 0x2
    2b24: if (mf906 != 0) goto L2b4c
    2b2c: if (mf90f != 0x80) goto L2b4c
    2b34: if (Al != 0x1) goto L2b3e
    2b38: mf910 = 0x1
    2b3c: goto L2b44
  L2b3e:
    2b40: mf910 = 0x0
  L2b44:
    2b48: r6 = set_bei_sei({r6h:mf90f})
  L2b4c:
    2b52: if (mf910 != 0x1) goto L2b58
    2b56: L16 = 0x4
  L2b58:
    2b6a: return

// ==== 2b6c filament_ramp  callers: 2f52 2ffa 1ca4 1a0a
    2b7e: L16 = 0x1
    2b86: if (mf8f8 == 0x1) goto L2b8c
    2b88: goto L2c58
  L2b8c:
    2ba0: r6 = math_0306(m3562[mf8ff] * mf900)
    2ba8: mf904 = r6l
    2bae: if (r6l == mf903) goto L2c1e
    2bb2: mf909 = 0x1
    2bbc: if (mf904 <=u mf903) goto L2bc6
    2bc0: mf902 = 0x1
    2bc4: r5l = mf903
    2bc4: goto L2bcc
    2bc6: r5l = mf903
  L2bc6:
    2bc8: mf902 = 0xff
  L2bcc:
    2bd2: if (mf90a != 0x1) goto L2bf8
    2bda: if (mf902 != 0x1) goto L2bf8
    2bde: if (r5l >=u 0x40) goto L2be6
    2be2: L16 = 0x2
    2be4: goto L2bf8
  L2be6:
    2be8: if (r5l <u 0x40) goto L2bf4
    2bec: if (r5l >=u 0x80) goto L2bf4
    2bf0: L16 = 0xc
    2bf2: goto L2bf8
  L2bf4:
    2bf6: L16 = 0x32
  L2bf8:
    2bfc: if (mf90d != 0) goto L2c1c
    2c00: mf90d = 0x1
    2c14: r6 = sub_0912(0x2e2a, L16, 0x1)
  L2c1c:
    2c1c: goto L2c56
  L2c1e:
    2c20: mf902 = 0x0
    2c2e: r6 = send_word({0x0 + 0x81 +C:mf900 + 0x0})
    2c38: if (mf90a != 0x1) goto L2c50
    2c4a: r6 = send_two_words(0x77c0, {0x0 + 0x1 +C:mf900 + 0x0})
  L2c50:
    2c52: mf909 = 0x0
    2c56: r6l = 0x0
  L2c56:
    2c56: goto L2c9a
  L2c58:
    2c5c: if (Al != 0) goto L2c9a
    2c68: r6 = send_word({0x0 + 0x81 +C:mf900 + 0x0})
    2c7c: r6 = send_two_words(0x77c0, {0x0 + 0x2 +C:mf900 + 0x0})
    2c88: if (mf90a != 0x1) goto L2c9a
    2c94: r6 = send_two_words(0x77c0, 0x100)
  L2c9a:
    2caa: return

// ==== 2cac filament_monitor  callers: 3544
    2cbe: if (P8DR.bit1 != 0) goto L2cd6
    2cc4: if (mf907 != 0) goto L2cd6
    2cc8: mf907 = 0x1
    2cd0: r6 = send_word(0x6101)
    2cd4: goto L2cf2
  L2cd6:
    2cda: if (P8DR.bit1 == 0) goto L2cf2
    2ce2: if (mf907 != 0x1) goto L2cf2
    2ce6: mf907 = 0x0
    2cee: r6 = send_word(0x6100)
  L2cf2:
    2d00: return

// ==== 2d02 write_dac_latch  callers: 2a88 2a4e 1bf4 1c80 1e00 2e62 1b6c 1b94 1ba8
    2d18: P6DR = P6DR & Al
    2d20: P4DR = not(B0l)
    2d2c: P6DR = P6DR | not(Al)
    2d3c: return

// ==== 2d3e load_current_average  callers: 3476
    2d52: L18 = 0x0
    2d54: L15 = 0x0
  L2d58:
    2d5e: if (L15 >=u 0xf) goto L2d76
    2d6a: mf7ea[L15] = mf7eb[L15]
    2d70: L15 = L15 + 1
    2d74: goto L2d58
  L2d76:
    2d7a: mf7f9 = Al
    2d80: L15 = 0x0
  L2d84:
    2d8a: if (L15 >=u 0x10) goto L2da4
    2d96: L18 = L18 + mf7ea[L15]
    2d9e: L15 = L15 + 1
    2da2: goto L2d84
  L2da4:
    2da8: r6 = L18
    2da8: r5l = 0x4
  L2da8:
    2dae: if (r5l - 1 != 0) goto L2da8
    2db0: L16 = rotxr(r6l)
    2dc6: return

// ==== 2dc8 clear_load_average  callers: 3494 1e2e
    2dda: L16 = 0x0
  L2ddc:
    2de0: if (L16 >=u 0x10) goto L2df0
    2de6: mf7ea[L16] = 0x0
    2dec: L16 = L16 + 1
    2dee: goto L2ddc
  L2df0:
    2e00: return

// ==== 2e02 half_second_tick  callers: NONE
    2e16: mf8fc = mf8fc + 1
    2e28: return

// ==== 2e2a filament_step  callers: NONE
    2e3e: if (mf902 != 0xff) goto L2e4c
    2e46: mf903 = mf903 - 1
    2e4a: goto L2e5a
    2e4c: r6l = mf903 - 1
  L2e4c:
    2e4e: if (r6l != 0x1) goto L2e5a
    2e56: mf903 = mf903 + 1
  L2e5a:
    2e62: r6 = write_dac_latch({r6h:0xfd}, {r6h:mf903})
    2e6e: if (mf90a != 0x1) goto L2e8a
    2e76: if (mf903 & 0x7 != 0) goto L2e8a
    2e84: r6 = send_two_words(0x77c0, mf903)
  L2e8a:
    2e8c: mf90d = 0x0
    2e9e: return

// ==== 2ea0 check_ht_ready  callers: 1a0e
    2eb2: if (P8DR.bit0 == 0) goto L2eca
    2eba: if (mf8f8 != 0x1) goto L2eca
    2ebe: r6 = ht_on_off({r6h:0x0})
    2ec6: r6 = send_word(0x4002)
  L2eca:
    2ed8: return

// ==== 2eda handle_message  callers: 19f0
    2eec: sp op
    2eee: r6 = rx_frame_waiting(0xffe6)
    2ef2: B2l = r6l
    2ef8: if (r6l == 0) goto L2efe
    2efa: goto L3186
  L2efe:
    2f00: r6 = rx_get_frame(r7)
    2f04: B2 = r6l
    2f0a: if (r6l == 0x2) goto L2f10
    2f0c: goto L3186
  L2f10:
    2f12: if (A != 0) goto L2f1c
    2f18: mf8ff = Al
  L2f1c:
    2f20: if (A != 0x1) goto L2f56
    2f26: if (mf90c != 0) goto L2f56
    2f36: mf900 = Al
    2f3e: r6 = send_two_words(0x77c0, {0x0 + 0x2 +C:Al + 0x0})
    2f4c: r6 = send_word({0x0 | 0x81:mf900})
    2f52: r6 = filament_ramp({r6h:0x0})
  L2f56:
    2f5a: if (A != 0x2) goto L2f68
    2f60: mf8f9 = Al
    2f64: r6 = set_bias_coarse({r6h:Al})
  L2f68:
    2f6c: if (A != 0x22) goto L2f9a
    2f72: if (Al != 0) goto L2f80
    2f78: if (mf8f9 == 0) goto L2f80
    2f7c: mf8f9 = mf8f9 - 1
  L2f80:
    2f86: if (Al != 0x1) goto L2f96
    2f8e: if (mf8f9 == 0xff) goto L2f96
    2f92: mf8f9 = mf8f9 + 1
  L2f96:
    2f96: r6 = set_bias_coarse(r6)
  L2f9a:
    2f9e: if (A != 0x3) goto L2fac
    2fa4: mf8fa = Al
    2fa8: r6 = set_bias_fine({r6h:Al})
  L2fac:
    2fb0: if (A != 0x23) goto L2fde
    2fb6: if (Al != 0) goto L2fc4
    2fbc: if (mf8fa == 0) goto L2fc4
    2fc0: mf8fa = mf8fa - 1
  L2fc4:
    2fca: if (Al != 0x1) goto L2fda
    2fd2: if (mf8fa == 0xff) goto L2fda
    2fd6: mf8fa = mf8fa + 1
  L2fda:
    2fda: r6 = set_bias_fine(r6)
  L2fde:
    2fe2: if (A != 0x40) goto L2ffe
    2fe8: B3 = Al
    2fec: r6 = ht_on_off({r6h:Al})
    2ff6: if (B3 != 0x1) goto L2ffe
    2ffa: r6 = filament_ramp({r6h:0x1})
  L2ffe:
    3002: if (A != 0x44) goto L3020
    300a: if (Al != 0x2) goto L3012
    300e: mf906 = 0x0
  L3012:
    3018: if (Al != 0x4) goto L3020
    301c: mf906 = 0x1
  L3020:
    3024: if (A != 0x4f) goto L3032
    302a: B3 = Al
    302e: r6 = set_bei_sei({r6h:Al})
  L3032:
    303a: if (w:L4 != 24576) goto L3040
    303c: r6 = kv_change({hi(L4) - 0x60 -C:lo(L4)})
  L3040:
    3044: if (A != 0x61) goto L3074
    304a: B3 = Al
    3050: if (Al == 0x80) goto L305e
    3054: if (Al == 0x90) goto L305e
    3058: if (Al == 0xa0) goto L305e
    305c: if (Al != 0xb0) goto L3074
    305e: r6l = Al
  L305e:
    305e: mf90e = r6l
    3064: mf90c = 0x1
    306c: mf901 = mf900
    3070: r6 = filament_test_start({r6h:mf900})
  L3074:
    3078: if (A != 0x69) goto L3096
    307e: B3 = Al
    3082: r6 = set_collector({r6h:Al})
    3088: B4l = r6l
    3092: r6 = send_word({0x0 | 0x69:r6l})
  L3096:
    309e: if (w:L4 != 30466) goto L30a6
    30a2: mf90a = 0x0
  L30a6:
    30ae: if (w:L4 != 30468) goto L30b6
    30b2: mf90a = 0x1
  L30b6:
    30ba: if (A == 0x1f) goto L30c0
    30bc: goto L3178
  L30c0:
    30c6: if (Al != 0x2) goto L30f8
    30dc: r6 = store_bias({r6h:0x2}, {r6h:mf8ff}, {r6h:mf8f9}, {r6h:mf8fa})
    30ee: r6 = interpolate_bias({r6h:0x2}, {r6h:mf8ff})
    30f4: goto L3178
  L30f8:
    30fa: if (r6l != 0x82) goto L3120
    3106: mf8f9 = mf780[mf8ff]
    3112: mf8fa = mf7b5[mf8ff]
    3116: r6 = set_bias_coarse(mf7b5[mf8ff])
    311a: r6 = set_bias_fine(r6)
    311e: goto L3178
  L3120:
    3122: if (r6l != 0xb) goto L3152
    3138: r6 = store_bias({r6h:0x4}, {r6h:mf8ff}, {r6h:mf8f9}, {r6h:mf8fa})
    314a: r6 = interpolate_bias({r6h:0x4}, {r6h:mf8ff})
    3150: goto L3178
  L3152:
    3154: if (r6l != 0x8b) goto L3178
    3160: mf8f9 = mf7fa[mf8ff]
    316c: mf8fa = mf82f[mf8ff]
    3170: r6 = set_bias_coarse(mf82f[mf8ff])
    3174: r6 = set_bias_fine(r6)
  L3178:
    3180: if (w:L4 != 28452) goto L3186
    3182: r6 = send_version({hi(L4) - 0x6f -C:lo(L4)})
  L3186:
    318c: if (B2 == 0x8) goto L3192
    318e: goto L321a
  L3192:
    319a: if (w:L4 != 7937) goto L31d6
    31aa: B4 = L7
    31b0: B3l = L9
    31b4: B3 = L11
    31be: r6 = load_bias_entry({L7:0x2}, {L7:L11}, {r5h:L9}, {r4h:L7})
    31d0: r6 = interpolate_bias({r6h:0x2}, {r6h:B3})
  L31d6:
    31de: if (w:L4 != 7946) goto L321a
    31ee: B4 = L7
    31f4: B3l = L9
    31f8: B3 = L11
    3202: r6 = load_bias_entry({L7:0x4}, {L7:L11}, {r5h:L9}, {r4h:L7})
    3214: r6 = interpolate_bias({r6h:0x4}, {r6h:B3})
  L321a:
    321e: sp op
    322e: return

// ==== 3230 send_version  callers: 3182
    3254: r6 = send_four_words(0xef24, 0x102, 0x101, 0x220)
    326c: return

// ==== 326e filament_break_check  callers: 3548
    3280: if (mf90c != 0) goto L32bc
    3288: if (mf903 <u 0x80) goto L32b4
    328e: if (mf907 != 0) goto L32b4
    3296: mf90b = mf90b + 1
    329c: if (mf90b + 1 != 0x6) goto L32a8
    32a2: r6 = send_word(0x61ff)
    32a6: goto L32b2
  L32a8:
    32aa: if (r6l != 0x78) goto L32b2
    32ae: mf90b = 0xa
  L32b2:
    32b2: goto L32ba
  L32b4:
    32b6: mf90b = 0x0
  L32ba:
    32ba: goto L3338
  L32bc:
    32be: if (r6l != 0x1) goto L3330
    32c4: if (mf909 != 0) goto L3328
    32cc: if (mf903 <u 0x80) goto L3328
    32d2: if (mf907 != 0) goto L32fe
    32da: if (mf90b >=s 0) goto L32e4
    32de: mf90b = 0x0
    32e2: goto L32fc
  L32e4:
    32ea: mf90b = mf90b + 1
    32f0: if (mf90b + 1 <s 0x6) goto L32fc
    32f2: r6 = filament_test_end({r6h:mf90b + 1})
    32f8: mf90c = 0x2
  L32fc:
    32fc: goto L3326
  L32fe:
    3304: if (mf90b <=s 0) goto L330e
    3308: mf90b = 0x0
    330c: goto L3326
  L330e:
    3314: mf90b = mf90b - 1
    331a: if (mf90b - 1 >s 0xfa) goto L3326
    331c: r6 = filament_test_end({r6h:mf90b - 1})
    3322: mf90c = 0x2
  L3326:
    3326: goto L332e
  L3328:
    332a: mf90b = 0x0
  L332e:
    332e: goto L3338
  L3330:
    3332: if (r6l != 0x2) goto L3338
    3334: r6 = filament_test_end(r6)
  L3338:
    3346: return

// ==== 3348 filament_test_end  callers: 32f2 331c 3334
    335c: if (mf90c != 0x1) goto L336e
    3362: mf900 = mf901
    3368: mf909 = 0x1
    336c: goto L33ca
    336e: r6l = 0x1
  L336e:
    3370: if (r6l != 0x2) goto L33ca
    3376: if (mf909 != 0) goto L33ca
    337e: if (mf90b <s 0x6) goto L3394
    3382: mf90b = 0x0
    3386: mf90c = 0x0
    338e: r6 = send_word(0x61ff)
    3392: goto L33ca
  L3394:
    3396: if (r6l >s 0xfa) goto L33ca
    339a: mf90b = 0x0
    339e: mf90c = 0x0
    33a6: if (mf90e == 0) goto L33ca
    33aa: if (mf90e != 0x80) goto L33b6
    33b0: r6 = send_word(0x4101)
    33b4: goto L33ca
  L33b6:
    33c0: r6 = send_word({0x0 | 0x41:r6l | 0x1})
    33c6: mf90e = 0x0
  L33ca:
    33d8: return

// ==== 33da filament_test_start  callers: 3070
    33ee: if (mf903 <u 0x80) goto L33f8
    33f2: mf90b = 0x0
    33f6: goto L3404
  L33f8:
    33fa: mf900 = 0xa0
    3400: mf909 = 0x1
  L3404:
    3412: return

// ==== 3414 tick_5ms  callers: NONE
    3434: mf8fe = mf8fe + 1
    3438: mf8fd = mf8fd + 1
    3440: if ((mf8fd + 1) & 0x3 != 0x1) goto L3446
    3442: P2DR.5 = 0
  L3446:
    344e: if (mf8fd & 0x3 != 0x2) goto L3454
    3450: P2DR.5 = 1
  L3454:
    345c: if (mf8fd & 0x3 != 0x3) goto L347e
    3460: L19 = P7DR
    3466: if (P7DR <u 0xa) goto L3470
    346a: L19 = P7DR + 0xf6
    346e: goto L3476
  L3470:
    3472: L19 = 0x0
  L3476:
    3476: r6 = load_current_average(r6)
    347a: mf868 = r6l
  L347e:
    3484: if (mf8fd & 0x3 != 0) goto L34f0
    348c: if (mf8fd <u 0x40) goto L34f0
    3490: mf8fd = 0x0
    3494: r6 = clear_load_average({r6h:0x0})
    34a6: L18 = mf868 - mf869
    34ae: if (w:mf868 - mf869 >s 2) goto L34ba
    34b8: if (w:L18 >=s 65534) goto L34f0
  L34ba:
    34be: mf869 = mf868
    34c2: r6 = tx_queue_free({r6h:mf868})
    34c6: L16 = r6l
    34cc: if (r6l <=s 0x2) goto L34e2
    34d0: mf86b = 0x0
    34dc: r6 = send_word({0x0 | 0x62:mf868})
    34e0: goto L34f0
  L34e2:
    34e4: mf86b = 0x1
    34ec: mf86a = mf868
  L34f0:
    34f6: if (mf86b != 0x1) goto L3516
    34f8: r6 = tx_queue_free({r6h:mf86b})
    34fc: L16 = r6l
    3502: if (r6l <=s 0x2) goto L3516
    3506: mf86b = 0x0
    3512: r6 = send_word({0x0 | 0x62:mf86a})
  L3516:
    351c: if (mf8fd <u 0x18) goto L352e
    3522: if (mf905 != 0) goto L352e
    3524: P9DR.5 = 0
    352a: mf905 = 0x1
  L352e:
    3534: if (mf8fe <u 0x32) goto L354c
    353c: if (mf8f8 != 0x1) goto L354c
    3540: mf8fe = 0x0
    3544: r6 = filament_monitor({r6h:0x0})
    3548: r6 = filament_break_check(r6)
  L354c:
    3560: return
