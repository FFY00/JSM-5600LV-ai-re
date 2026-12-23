
// ==== 01ea reset vec_RESET  callers: NONE
    01ee: r6 = sub_0728(r6)
    01f4: if (r6l == 0) goto L01fa
    01f6: r6 = sub_01fe({r6h:r6l})
  L01fa:
    01fa: r6 = main(r6)

// ==== 01fe sub_01fe  callers: 01f6
    0206: r6 = sub_026a(r6)
    0212: r6 = sub_026a(r6)
    0222: r6 = sub_025e(r6)
    0232: r6 = sub_025e(r6)
    023e: r5 = 0x346e
  L023e:
    0240: if (r5 == r4) goto L024c
    0246: r6 = sub_026a(r6)
    024a: goto L023e
  L024c:
    0258: r6 = sub_025e(r6)
    025c: return

// ==== 025e sub_025e  callers: 0222 0232 0258
  L025e:
    0260: if (r1 == r0) goto L0274
    0264: *(r2) = *(r0)
    0268: goto L025e

// ==== 026a sub_026a  callers: 0206 0212 0246
  L026c:
    026e: if (r1 == r0) goto L0274
    0270: *--r1 = r2l
    0272: goto L026c
  L0274:
    0274: return

// ==== 0276 math_0276  callers: 1c0a 1c38
    0288: return

// ==== 02ce math_02ce  callers: 2128 1fce
    02d0: if (r6 <s0: 0) goto L02e2
    02d4: if (r5 >=s0: 0) goto L02dc
  L02dc:
    02dc: r6 = math_0304(r6)
    02e0: return
    02e2: r6 = r5
  L02e2:
    02ea: if (r5 >=s0: 0) goto L02f2
  L02f2:
    02f2: r6 = math_0304(r6)
    02fc: return

// ==== 0304 math_0304  callers: 02dc 02f2 1c12 2b5e 1c40
    0306: if (r5h != 0x0) goto L031c
    031a: return
    031c: r5l = hi(({hi(r6h /% r5l):r6l}) /% r5l)
    031c: r6l = lo(({hi(r6h /% r5l):r6l}) /% r5l)
    031c: r6h = lo(r6h /% r5l)
  L031c:
    0328: r5l = r6h
  L0328:
    0330: if ({rotxl(r5h):rotxl(r5l)} - r3 >=u 0) goto L0334
    0334: r6l = rotxl(r6l)
  L0334:
    0336: if (r0l - 1 != 0) goto L0328
    0342: return

// ==== 0344 sub_0344  callers: 2988 29fa 27f6 2864 273c 278c 2552 25c4 23c0 242e 2306 2356
    0346: if (r5 != 0) goto L034c
    0348: goto L042e
  L034c:
    034e: if (r3 != 0) goto L0354
    0350: goto L042e
  L0354:
    035e: r6 = sub_052c(r6)
    0366: if (r2h + 0x81 <u 0) goto L0372
    036c: if (r0h - (neg(r2h + 0x81)) >=u 0) goto L037a
    036e: goto L0424
  L0372:
    0374: if (r0h + r2h >=u 0) goto L037a
    0376: goto L0406
  L037a:
    03c8: if (((((((hi(r5l * r3l)) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C.bit7 == 0) goto L03d0
    03cc: if (r0h + 0x1 <u 0) goto L0406
    03ce: r5l = ((((((lo(r5l * r3l)) + (hi(r3l * hi(r6))) +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + (hi(lo(pop) * r4h)) +C
    03ce: r6l = lo(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))
    03ce: goto L03e0
    03d0: r5l = ((((((lo(r5l * r3l)) + (hi(r3l * hi(r6))) +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + (hi(lo(pop) * r4h)) +C
    03d0: r6l = lo(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))
    03d0: r6h = (hi(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))) + (lo(lo(pop) * r4h))
  L03d0:
    03d2: if (r0h == 0) goto L0424
    03e0: r6l = rotxl(r6l)
    03e0: r6h = rotxl(r6h)
    03e0: r5l = rotxl(r5l)
  L03e0:
    03ec: r6l = r6h
    03ec: r6h = r5l
    03ec: r5l = r5h
  L03ec:
    03ee: if (r1h.bit7 == 0) goto L040e
  L03f0:
    03f2: if (r6l.bit0 != 0) goto L03fa
  L03f8:
    03f8: if (? == ?) goto L040e
  L03fa:
    0400: if (r6l + 0x1 >=u 0) goto L040e
    0404: if (r0h + 0x1 >=u 0) goto L040e
  L0406:
    040e: r5 = 0x7fff
    040e: r6 = 0xffff
  L040e:
    0410: asm: bld #0,r0l
    0414: asm: bst #7,r5l
    0422: return
  L0424:
  L042e:
    0436: return

// ==== 0444 sub_0444  callers: 2652 2676 28f8 292c 26a4 26d6 221c 2240 24c2 24f6 226e 22a0
    0446: if (r5 == 0) goto L042e
    044a: if (r3 != 0) goto L0456
    0454: return
  L0456:
    0460: r6 = sub_052c(r6)
    0468: if (r2h + 0x81 <u 0) goto L0472
    046e: if (r0h + (neg(r2h + 0x81)) >=u 0) goto L0476
    0470: goto L0406
  L0472:
    0474: if (r0h - r2h <=u 0) goto L0424
  L0476:
    0478: if (r4 == 0) goto L04e6
    0486: if (w:w:r6 - r4 >=u 0) goto L049a
    048a: if (r0h + 0xff == 0) goto L0424
  L049a:
  L04a6:
    04ac: if (w:w:r2 - r4 >=u 0) goto L04b4
  L04b4:
    04c4: if (r0l - 1 != 0) goto L04a6
    04d4: if (w:w:{rotxl(r2h):shll(r2l)} - r4 >=u 0) goto L04da
    04d6: r6l = not(rotxl(r6l))
    04d6: r5l = not(rotxl(r5l))
    04d6: goto L040e
    04da: r6l = not(rotxl(r6l))
    04da: r6h = not(rotxl(r6h))
    04da: r5l = not(rotxl(r5l))
  L04da:
    04da: if (? == ?) goto L04e0
    04dc: goto L03fa
  L04e0:
    04e2: goto L03f8
  L04e6:
    0500: if (lo(r5 /% r3l).bit0 != 0) goto L051a
    0504: if (r0h + 0xff != 0) goto L050a
    0506: goto L0424
    050a: r5l = lo(({hi(r5 /% r3l):r6h}) /% r3l)
  L050a:
    0510: if ((r1h - r3l) + r1h <u 0) goto L0516
    0512: goto L040e
  L0516:
    0516: goto L03f0
  L051a:
    0522: if (rotxr(r6l) <u 0) goto L0528
    0524: r5l = rotxr(r5l)
    0524: r6l = rotxr(r6l)
    0524: goto L040e
    0528: r5l = rotxr(r5l)
    0528: r6h = rotxr(r6h)
    0528: r6l = rotxr(r6l)
  L0528:
    0528: goto L03f0

// ==== 052c sub_052c  callers: 058a 035e 0460
    052e: asm: bld #7,r2l

// ==== 053a sub_053a  callers: 064a
    053c: asm: bld #7,r0l
    0548: return

// ==== 055e sub_055e  callers: 2990 299a 2a02 2a0c 2a52 27fe 2808 286c 2876 28ba 2746 2796 255a 2564 25cc 25d6 261c 23c8 23d2 2436 2440 2484 2310 2360
    0578: if (w:w:r4 - r6 <=u 0) goto L0586
  L0586:
    058a: r6 = sub_052c(r6)
    058e: if (neg(r2h) != 0) goto L0594
    0590: goto L040e
  L0594:
    059a: if (r2h + r0h == 0) goto L05e4
    059e: if (r2h + r0h == 0x18) goto L05a6
    05a0: if (r2h + r0h <=u 0x18) goto L05b4
    05a2: goto L040e
  L05a6:
    05b2: goto L05e4
  L05b4:
    05b6: if (r2h.bit3 == 0) goto L05c2
  L05c2:
    05c4: if (r2h.bit4 == 0) goto L05e0
    05d0: goto L05e0
  L05d2:
    05dc: if (rotxr(r1l) >=u 0) goto L05e0
  L05e0:
    05e2: if (r2h + 0xff >=s0: 0) goto L05d2
  L05e4:
    05e8: if (r2l ^ r0l.bit0 == 0) goto L061a
    05fa: if (w:w:w:w:w:not(r1l) + 0x0 != 0) goto L0600
    05fc: goto L0424
    0600: r6l = r6l - r4l -C
    0600: r6h = r6h - r4h -C
    0600: r5l = r5l - r3l -C
  L0600:
    0600: if (? >=s0: ?) goto L0606
    0602: goto L03ec
  L0606:
    0608: if (r0h + 0xff != 0) goto L060e
    060a: goto L0424
  L060e:
    0618: r6l = rotxl(r6l)
    0618: r5l = rotxl(r5l)
    0618: goto L0600
    061a: r6l = rotxl(r6l)
    061a: r6h = rotxl(r6h)
    061a: r5l = rotxl(r5l)
  L061a:
    061e: if (r6 + r4 <u 0) goto L0624
    0620: r6 = r6 + r4
    0620: r5l = r5l + r3l +C
    0620: goto L03ec
    0624: r6 = r6 + r4
    0624: r5l = r5l + r3l +C
  L0624:
    0630: if (r0h + 0x1 >=u 0) goto L0636
    0632: goto L0406
    0636: r5l = rotxr(r5l)
    0636: r6h = rotxr(r6h)
    0636: r6l = rotxr(r6l)
  L0636:
    0636: goto L03ec

// ==== 0646 sub_0646  callers: 29ae 29c8 2a20 2a3a 281c 2834 288a 28a2 275a 2772 27aa 27c2 2578 2592 25ea 2604 23e6 23fe 2454 246c 2324 233c 2374 238c
    064a: r6 = sub_053a(r6)
    0650: if (r0h >=u 0x7f) goto L065a
    0656: goto L042e
  L065a:
    065c: if (r0h >u 0x9e) goto L067e
    0662: if (r0h - 0x96 <s0: 0) goto L0672
  L0664:
    0664: if (? == ?) goto L0686
    0670: r6l = shll(r6l)
    0670: r5l = rotxl(r5l)
    0670: goto L0664
    0672: r6l = shll(r6l)
    0672: r6h = rotxl(r6h)
    0672: r5l = rotxl(r5l)
  L0672:
    067a: if (r0h + 0x1 != 0) goto L0672
    067c: r5l = shlr(r5l)
    067c: r6l = rotxr(r6l)
    067c: goto L0686
  L067e:
    0686: r5 = 0x7fff
    0686: r6 = 0xffff
  L0686:
    0688: if (r0l.bit0 == 0) goto L069a
    069a: r6l = not(r6l) + 0x1
    069a: r6h = not(r6h) + 0x0 +C
  L069a:
    06a0: return

// ==== 06a2 sub_06a2  callers: 28ec 2920 2698 26ca 24b6 24ea 2262 2294
    06a4: if (r5 >=s0: 0) goto L06c0
    06bc: r6l = not(r6l) + 0x1
    06bc: r5l = not(lo(r5)) + 0x0 +C
    06bc: goto L06ce

// ==== 06be sub_06be  callers: 2646 266a 296c 29de 27da 2848 2210 2234 2536 25a8 23a4 2412
  L06c0:
    06c0: if (? != ?) goto L06c8
    06c4: if (r6 != 0) goto L06c8
    06c6: return
  L06c8:
  L06ce:
    06d0: if (r5h != 0x0) goto L06ec
    06d4: if (r5l >=u 0x80) goto L06ec
  L06d6:
    06de: if (rotxl(r5l) >=s0: 0) goto L06d6
    06e0: r6l = shll(r6l)
    06e0: r5l = rotxl(r5l)
    06e0: goto L06f0
    06e2: r6l = shll(r6l)
    06e2: r6h = rotxl(r6h)
    06e2: r5l = rotxl(r5l)
  L06e2:
    06ec: r5l = rotxr(r5l)
    06ec: r6h = rotxr(r6h)
    06ec: r6l = rotxr(r6l)
  L06ec:
    06ee: if (r5h != 0x0) goto L06e2
  L06f0:
    06f6: asm: bst #7,r5l
    06fe: return

// ==== 070c sub_070c  callers: 2700 2956 22ca 2520
    070e: if (r5h.bit7 == 0) goto L0720
    0712: if (r3h.bit7 == 0) goto L0720
    071e: return
  L0720:
    0726: return

// ==== 0728 sub_0728  callers: 01ee
    072a: return

// ==== 072e sub_072e  callers: 1a7a
    0740: TMR0_TCR = Al
    0746: TMR0_TCSR = B0l
    074c: TMR0_TCNT = B1l
    0752: TMR0_TCORA = B2l
    0758: TMR0_TCORB = B3l
    0768: return

// ==== 076a sub_076a  callers: 1bd4
    077c: L16 = 0x0
    0782: if (B1 == 0) goto L07ca
    0788: if (mf86e.w == 0) goto L0790
    078e: if (w:mf86e.w != 255) goto L07c8
  L0790:
    0792: L16 = 0x1
    0794: asm: orc #h80,ccr
    0796: TMR0_TCR.6 = 0
    079e: mf86a.w = B0
    07a6: mf86c.w = 0x1
    07ae: mf86e.w = B1
    07b6: mf870.w = A
    07ba: TMR0_TCSR.6 = 0
    07be: asm: andc #h7f,ccr
    07c2: TMR0_TCNT = 0x0
    07c4: TMR0_TCR.6 = 1
  L07c8:
    07c8: goto L07dc
  L07ca:
    07cc: L16 = 0x1
    07d0: mf86e.w = 0x0
    07d4: asm: orc #h80,ccr
    07d6: TMR0_TCR.6 = 0
    07da: asm: andc #h7f,ccr
  L07dc:
    07ee: return

// ==== 07f0 sub_07f0  callers: NONE
    0802: L16 = 0x0
    0808: if (B1 == 0) goto L0844
    080c: L16 = 0x1
    080e: asm: orc #h80,ccr
    0810: TMR0_TCR.6 = 0
    0818: mf86a.w = B0
    0820: mf86c.w = 0x1
    0828: mf86e.w = B1
    0830: mf870.w = A
    0834: TMR0_TCSR.6 = 0
    0838: asm: andc #h7f,ccr
    083c: TMR0_TCNT = 0x0
    083e: TMR0_TCR.6 = 1
    0842: goto L0856
  L0844:
    0846: L16 = 0x1
    084a: mf86e.w = 0x0
    084e: asm: orc #h80,ccr
    0850: TMR0_TCR.6 = 0
    0854: asm: andc #h7f,ccr
  L0856:
    0868: return

// ==== 086a timer0_isr vec_CMI0A  callers: NONE
    0884: if (mf86a.w >s mf86c.w) goto L08b4
    088a: r6 = *mf870.w(mf870.w)
    0894: if (w:mf86e.w >=s 255) goto L08aa
    089c: mf86e.w = mf86e.w - 1
    08a2: if (mf86e.w - 1 != 0) goto L08aa
    08a4: asm: orc #h80,ccr
    08a6: TMR0_TCR.6 = 0
  L08aa:
    08ae: mf86c.w = 0x1
    08b2: goto L08ba
  L08b4:
    08b6: mf86c.w = r5 + 1
  L08ba:
    08ba: asm: orc #h80,ccr
    08bc: TMR0_TCSR.6 = 0
    08c0: asm: andc #h7f,ccr
    08d2: return

// ==== 08d4 sub_08d4  callers: 1a96
    08e6: TMR1_TCR = Al
    08ec: TMR1_TCSR = B0l
    08f2: TMR1_TCNT = B1l
    08f8: TMR1_TCORA = B2l
    08fe: TMR1_TCORB = B3l
    090e: return

// ==== 0910 sub_0910  callers: 2bcc
    0922: L16 = 0x0
    0928: if (B1 == 0) goto L0970
    092e: if (mf876.w == 0) goto L0936
    0934: if (w:mf876.w != 255) goto L096e
  L0936:
    0936: asm: orc #h80,ccr
    0938: TMR1_TCR.6 = 0
    0940: mf872.w = B0
    0948: mf874.w = 0x1
    0950: mf876.w = B1
    0958: mf878.w = A
    095c: TMR1_TCSR.6 = 0
    0960: asm: andc #h7f,ccr
    0964: TMR1_TCNT = 0x0
    0966: TMR1_TCR.6 = 1
    096c: L16 = 0x1
  L096e:
    096e: goto L0982
  L0970:
    0972: mf876.w = 0x0
    0976: asm: orc #h80,ccr
    0978: TMR1_TCR.6 = 0
    097c: asm: andc #h7f,ccr
    0980: L16 = 0x1
  L0982:
    0994: return

// ==== 0996 sub_0996  callers: NONE
    09a8: L16 = 0x0
    09ae: if (B1 == 0) goto L09ea
    09b0: asm: orc #h80,ccr
    09b2: TMR1_TCR.6 = 0
    09ba: mf872.w = B0
    09c2: mf874.w = 0x1
    09ca: mf876.w = B1
    09d2: mf878.w = A
    09d6: TMR1_TCSR.6 = 0
    09da: asm: andc #h7f,ccr
    09de: TMR1_TCNT = 0x0
    09e0: TMR1_TCR.6 = 1
    09e6: L16 = 0x1
    09e8: r6l = 0x1
    09e8: goto L09fc
  L09ea:
    09ec: mf876.w = 0x0
    09f0: asm: orc #h80,ccr
    09f2: TMR1_TCR.6 = 0
    09f6: asm: andc #h7f,ccr
    09fa: L16 = 0x1
    09fc: r6h = 0x0
    09fc: r6l = 0x1
  L09fc:
    0a0c: return

// ==== 0a0e timer1_isr vec_CMI1A  callers: NONE
    0a28: if (mf872.w >s mf874.w) goto L0a58
    0a2e: r6 = *mf878.w(mf878.w)
    0a38: if (w:mf876.w >=s 255) goto L0a4e
    0a40: mf876.w = mf876.w - 1
    0a46: if (mf876.w - 1 != 0) goto L0a4e
    0a48: asm: orc #h80,ccr
    0a4a: TMR1_TCR.6 = 0
  L0a4e:
    0a52: mf874.w = 0x1
    0a56: goto L0a5e
  L0a58:
    0a5a: mf874.w = r5 + 1
  L0a5e:
    0a5e: asm: orc #h80,ccr
    0a60: TMR1_TCSR.6 = 0
    0a64: asm: andc #h7f,ccr
    0a76: return

// ==== 0a78 sub_0a78  callers: 1abe
    0a8a: FRT_TIER = Al
    0a90: FRT_TCSR = B0l
    0a96: FRCH.w = B1
    0a9a: FRT_TOCR.4 = 0
    0aa2: OCRH.w = B2
    0aa6: FRT_TOCR.4 = 1
    0aae: OCRH.w = B3
    0ab6: FRT_TCR = B4l
    0abc: FRT_TOCR = B5l
    0acc: return

// ==== 0ace sub_0ace  callers: 1df4 1e52
    0ae0: L16 = 0x0
    0ae6: if (B1 == 0) goto L0b30
    0aec: if (mf87e.w == 0) goto L0af4
    0af2: if (w:mf87e.w != 255) goto L0b2e
  L0af4:
    0af4: asm: orc #h80,ccr
    0af6: FRT_TIER.3 = 0
    0afe: mf87a.w = B0
    0b06: mf87c.w = 0x1
    0b0e: mf87e.w = B1
    0b16: mf880.w = A
    0b1a: FRT_TCSR.3 = 0
    0b1e: asm: andc #h7f,ccr
    0b22: FRCH.w = 0x0
    0b26: FRT_TIER.3 = 1
    0b2c: L16 = 0x1
  L0b2e:
    0b2e: goto L0b42
  L0b30:
    0b32: mf87e.w = 0x0
    0b36: asm: orc #h80,ccr
    0b38: FRT_TIER.3 = 0
    0b3c: asm: andc #h7f,ccr
    0b40: L16 = 0x1
  L0b42:
    0b54: return

// ==== 0b56 sub_0b56  callers: NONE
    0b68: L16 = 0x0
    0b6e: if (B1 == 0) goto L0bae
    0b70: asm: orc #h80,ccr
    0b72: FRT_TIER.3 = 0
    0b76: asm: andc #h7f,ccr
    0b7c: mf87a.w = B0
    0b84: mf87c.w = 0x1
    0b8c: mf87e.w = B1
    0b94: mf880.w = A
    0b98: FRT_TCSR.3 = 0
    0b9c: asm: andc #h7f,ccr
    0ba0: FRCH.w = 0x0
    0ba4: FRT_TIER.3 = 1
    0baa: L16 = 0x1
    0bac: r6l = 0x1
    0bac: goto L0bc0
  L0bae:
    0bb0: mf87e.w = 0x0
    0bb4: asm: orc #h80,ccr
    0bb6: FRT_TIER.3 = 0
    0bba: asm: andc #h7f,ccr
    0bbe: L16 = 0x1
    0bc0: r6h = 0x0
    0bc0: r6l = 0x1
  L0bc0:
    0bd0: return

// ==== 0bd2 frt_isr vec_OCIA  callers: NONE
    0bec: if (mf87a.w >s mf87c.w) goto L0c1c
    0bf2: r6 = *mf880.w(mf880.w)
    0bfc: if (w:mf87e.w >=s 255) goto L0c12
    0c04: mf87e.w = mf87e.w - 1
    0c0a: if (mf87e.w - 1 != 0) goto L0c12
    0c0c: asm: orc #h80,ccr
    0c0e: FRT_TIER.3 = 0
  L0c12:
    0c16: mf87c.w = 0x1
    0c1a: goto L0c22
  L0c1c:
    0c1e: mf87c.w = r5 + 1
  L0c22:
    0c22: asm: orc #h80,ccr
    0c24: FRT_TCSR.3 = 0
    0c28: asm: andc #h7f,ccr
    0c3a: return

// ==== 0c3c sub_0c3c  callers: 18c4
    0c54: if (mf8a3 <=u mf8a6) goto L0c5c
    0c58: A = mf8a3 - mf8a6
    0c5a: r6l = mf8a3 - mf8a6
    0c5a: goto L0c64
    0c5c: r6l = mf8a3 - mf8a6
    0c5c: r5l = mf8a6
  L0c5c:
    0c62: A = 0x20 - (r5l - r6l)
    0c64: r6l = 0x20 - (r5l - r6l)
  L0c64:
    0c66: if (r6l != 0) goto L0c6c
    0c6a: A = 0x20
  L0c6c:
    0c70: if (A <u 0x2) goto L0c78
    0c74: A = A + 0xfe
    0c76: r6l = A + 0xfe
    0c76: goto L0c7c
  L0c78:
    0c7a: A = 0x0
    0c7c: r6l = 0x0
  L0c7c:
    0c8a: return

// ==== 0c8c rx_frame_waiting  callers: 2eac 0cd6
    0c9c: A = 0xff
    0ca8: if (mf8f0 == mf8f1) goto L0cae
    0cac: A = 0x0
  L0cae:
    0cbe: return

// ==== 0cc0 rx_get_frame  callers: 2ebe
    0cd4: L18 = 0x0
    0cd6: r6 = rx_frame_waiting({r6h:0x0})
    0cda: L17 = r6l
    0ce0: if (r6l == 0) goto L0ce6
    0ce2: goto L0da8
  L0ce6:
    0cf0: L17 = mf8c9[mf8f0]
  L0cf4:
    0cfc: if (L18 >=u L17) goto L0d38
    0d08: if (mf8f0 == mf8f1) goto L0d38
    0d0c: mf8f0 = mf8f0 + 1
    0d12: if (mf8f0 + 1 != 0x20) goto L0d1a
    0d16: mf8f0 = 0x0
  L0d1a:
    0d2e: *({hi(A) + 0x0 +C:lo(A) + L18}) = mf8c9[mf8f0]
    0d34: L18 = L18 + 1
    0d36: goto L0cf4
  L0d38:
    0d3e: mf8f0 = mf8f0 + 1
    0d44: if (mf8f0 + 1 != 0x20) goto L0d4c
    0d48: mf8f0 = 0x0
  L0d4c:
    0d4e: L18 = 0x1
    0d52: L16 = 0x0
  L0d56:
    0d5e: if (L18 >u L17) goto L0da6
    0d90: ofs10[(L16 + L16) + A].w = {(mffff[{hi(A) + 0x0 +C:lo(A) + L18}]) | 0x0:0x0 | (*({hi(A) + 0x0 +C:lo(A) + L18}))}
    0d98: L18 = L18 + 0x2
    0da0: L16 = L16 + 1
    0da4: goto L0d56
  L0da6:
    0da6: goto L0dea
  L0da8:
    0daa: L18 = 0x0
  L0dac:
    0db0: if (L18 >u 0x8) goto L0dc8
    0dbe: *({hi(A) + 0x0 +C:lo(A) + L18}) = 0x0
    0dc4: L18 = L18 + 1
    0dc6: goto L0dac
  L0dc8:
    0dca: L18 = 0x0
  L0dcc:
    0dd0: if (L18 >u 0x4) goto L0dea
    0dde: ofs10[(L18 + L18) + A].w = 0x0
    0de6: L18 = L18 + 1
    0de8: goto L0dcc
  L0dea:
    0e00: return

// ==== 0e02 send_word  callers: 3420 321a 3306 331e 2c8e 2cac 2ad6 2a9c 1c82 2c26 2bec 1e06 1e74 1e7c 2e84
    0e18: L17 = A
    0e20: L16 = Al
    0e2c: r6 = queue_message({hi(r7 + 1):0x2}, r7 + 1)
    0e32: L18 = r6l
    0e46: return

// ==== 0e48 serial_init  callers: 19e8
    0e56: asm: orc #h80,ccr
    0e5c: mf8ed = Al
    0e62: mf8ec = 0x0
    0e68: SMR0 = 0x2
    0e6c: BRR0 = 0x1
    0e72: if (SSR0 & 0xf8 == 0) goto L0e7e
    0e76: Al = RDR0
    0e7c: SSR0 = 0x87
  L0e7e:
    0e80: mf8e9 = 0x0
    0e84: mf8a5 = 0x0
    0e88: mf8f0 = 0x0
    0e8c: mf8f1 = 0x0
    0e90: mf8a3 = 0x0
    0e94: mf8a6 = 0x0
    0e9a: mf8c8 = 0xff
    0ea0: mf8ef = 0xfa
    0eaa: if (mf8ed != 0x20) goto L0ec0
    0eb2: P2DR = (P2DR & 0x3f) | 0x40
    0eb6: mf8a2 = 0x0
    0eba: mf8ee = 0x0
    0ebe: goto L0ed0
  L0ec0:
    0ec4: P2DR = P2DR & 0x3f
    0ec8: mf8a2 = 0x1
    0ecc: mf8ee = 0x1
  L0ed0:
    0ed2: SCR0 = 0xf0
    0ed4: asm: andc #h7f,ccr
    0ee4: return

// ==== 0ee6 sub_0ee6  callers: NONE
    0f02: return

// ==== 0f04 rs485_tx_isr vec_TXI0  callers: NONE
    0f16: L16 = 0x0
    0f18: SCR0.7 = 0
    0f20: if (mf8a2 != 0) goto L0f26
    0f22: goto L1018
  L0f26:
    0f2a: P2DR = P2DR & 0x3f
    0f2c: SCR0.4 = 1
    0f36: mf8ee = mf8ee - 1
    0f3c: if (mf8ee - 1 == 0) goto L0f42
    0f3e: goto L100c
  L0f42:
    0f44: mf8a2 = 0x0
    0f4e: if (mf8ef != 0xf0) goto L0f62
    0f54: mf8a3 = mf8a5
    0f5a: mf8ef = 0xfc
    0f5e: goto L0ff8
    0f62: r6l = 0xfc
  L0f62:
    0f64: if (r6l != 0xfe) goto L0f70
    0f68: mf8ef = 0xfa
    0f6c: goto L0ff8
    0f70: r6l = 0xfa
  L0f70:
    0f72: if (r6l != 0xf3) goto L0f98
    0f7a: mf8f2 = mf8f2 + 1
    0f80: if (mf8f2 + 1 <=u 0xa) goto L0f90
    0f84: mf8ef = 0xfa
    0f8a: mf8f2 = 0x1
    0f8e: goto L0f96
  L0f90:
    0f92: mf8ef = 0xfc
  L0f96:
    0f96: goto L0ff8
  L0f98:
    0f9a: if (r6l != 0xfb) goto L0fde
    0fa2: if (mf8ec <=u 0x5f) goto L0fbe
    0fa6: mf8ef = 0xfe
    0fac: mf8ec = 0x0
    0fb2: mf8f2 = 0x1
    0fb8: mf8a4 = 0x0
    0fbc: goto L0fdc
    0fbe: r6l = 0x0
  L0fbe:
    0fc0: if (r6l != 0) goto L0fdc
    0fc4: mf8ea = 0xff
    0fca: mf8ef = 0xfa
    0fd0: mf8ec = 0x0
    0fd4: mf8a4 = 0x0
    0fd8: mf8a5 = 0x0
  L0fdc:
    0fdc: goto L0ff8
  L0fde:
    0fe0: mf8ea = 0xff
    0fe6: mf8ef = 0xfa
    0fec: mf8ec = 0x0
    0ff0: mf8a4 = 0x0
    0ff4: mf8a5 = 0x0
  L0ff8:
    0ffa: mf8c8 = 0xff
    1002: mf8e9 = mf8f1
    1008: mf8eb = 0x0
  L100c:
    100e: TDR0 = L16
    1010: SCR0.7 = 1
    1014: goto L1308
  L1018:
    101c: if (mf8ee != 0) goto L103e
    101e: SCR0.4 = 0
    1024: mf8a7 = 0x0
    102e: mf8ee = mf8ee + 1
    1034: TDR0 = L16
    1036: SCR0.7 = 1
    103a: goto L1308
    103e: r6l = L16
  L103e:
    1040: if (r6l >u 0x2) goto L1046
    1042: goto L1208
  L1046:
    1048: if (r6l <=u 0x3) goto L104e
    104a: goto L1208
  L104e:
    1054: P2DR = (P2DR & 0x3f) | 0x40
    105c: if (mf8ef != 0xfe) goto L10c0
    1068: L16 = mf8a8[mf8a4]
    1072: mf8ea = mf8a8[mf8a4]
    107e: if (mf8a8[mf8a4] != 0) goto L1098
    1082: L16 = 0xfe
    1086: mf8ef = 0xfc
    108c: mf8ee = 0x0
    1092: mf8f2 = 0x1
    1096: goto L10bc
  L1098:
    109c: if (mf8a7 != 0) goto L10b2
    10a4: mf8ee = mf8ee - 1
    10ae: mf8a4 = mf8a4 + 1
  L10b2:
    10b8: mf8a7 = mf8a7 + 1
  L10bc:
    10bc: goto L11f2
  L10c0:
    10c2: if (r6l != 0xfb) goto L1120
    10c8: if (mf8a7 != 0) goto L10da
    10d0: mf8ee = mf8ee - 1
    10d6: L16 = 0xfb
    10d8: goto L1112
  L10da:
    10e4: if (mf8a8[mf8a4] != 0) goto L1102
    10ec: L16 = mf8ec + 0x21
    10f4: mf8ec = mf8ec + 1
    10fa: if (mf8ec + 1 <=u 0x5f) goto L1100
    10fe: L16 = 0xfd
  L1100:
    1100: goto L1112
  L1102:
    110a: L16 = mf8a8[r6l]
    110e: mf8a4 = r6l + 1
  L1112:
    1118: mf8a7 = mf8a7 + 1
    111c: goto L11f2
    1120: r6l = mf8a7 + 1
  L1120:
    1122: if (r6l == 0xfd) goto L1128
    1126: if (r6l != 0xf5) goto L1132
  L1128:
    112c: L16 = mf8ed
    112e: goto L11f2
    1132: r6l = mf8ed
  L1132:
    1134: if (r6l != 0xfa) goto L113e
    1138: L16 = 0xfa
    113a: goto L11f2
    113e: r6l = 0xfa
  L113e:
    1140: if (r6l != 0xfc) goto L114c
    1146: L16 = mf8ec
    1148: goto L11f2
    114c: r6l = mf8ec
  L114c:
    114e: if (r6l == 0xf1) goto L1154
    1150: goto L11ea
  L1154:
    115a: mf8ee = mf8ee - 1
    1162: if (mf8a7 != 0) goto L1184
    1166: L16 = 0xf1
    1174: mf8a4 = mf882[mf8a3] + 0x2
    1178: mf8a5 = mf8a3
    117e: mf8eb = 0x0
    1182: goto L11d4
  L1184:
    1188: if (mf8a4 == 0) goto L11be
    119a: mf8eb = mf882[mf8a5] + mf8eb
    11a6: L16 = mf882[mf8a5]
    11ae: mf8a5 = mf8a5 + 1
    11b4: if (mf8a5 + 1 <u 0x20) goto L11bc
    11b8: mf8a5 = 0x0
  L11bc:
    11bc: goto L11d4
  L11be:
    11c8: L16 = 0x0 - mf8eb
    11d0: mf8ee = mf8ee + 1
  L11d4:
    11da: mf8a7 = mf8a7 + 1
    11e4: mf8a4 = mf8a4 - 1
    11e8: goto L11f2
    11ea: r6l = mf8a4 - 1
  L11ea:
    11ec: if (r6l != 0xf9) goto L11f2
    11f0: L16 = 0xf9
  L11f2:
    11f8: mf8ee = mf8ee + 1
    11fe: TDR0 = L16
    1200: SCR0.7 = 1
    1204: goto L1308
    1208: r6l = L16
  L1208:
    120a: mf8ee = r6l + 1
    1210: if (r6l + 1 >u 0x5) goto L1216
    1212: goto L1300
  L1216:
    121a: P2DR = P2DR & 0x3f
    1222: if (mf8ef != 0xfa) goto L1282
    122a: if (mf8ed != 0x20) goto L126a
    122e: mf8ee = 0x0
    1232: mf8a2 = 0x0
    123a: if (mf8f2 != 0) goto L124a
    123e: mf8ef = 0xfb
    1244: mf8a4 = 0x1
    1248: goto L1268
    124a: r6l = 0x1
  L124a:
    124c: mf8f2 = r6l + 1
    1252: if (r6l + 1 <=u 0xa) goto L125c
    1256: mf8f2 = 0x0
    125a: goto L1268
  L125c:
    125e: mf8ef = 0xfe
    1264: mf8a4 = 0x0
  L1268:
    1268: goto L1276
  L126a:
    126c: mf8a2 = 0x1
    1272: mf8ee = 0x66
  L1276:
    1278: mf8ec = 0x0
    127c: SCR0.7 = 1
    1280: goto L12fa
    1282: r6l = 0x0
  L1282:
    1284: if (r6l != 0xfb) goto L1298
    1288: mf8ee = 0xc
    128e: mf8a2 = 0x1
    1292: SCR0.7 = 1
    1296: goto L12fa
    1298: r6l = 0x1
  L1298:
    129a: if (r6l != 0xfe) goto L12ae
    129e: mf8ee = 0x34
    12a4: mf8a2 = 0x1
    12a8: SCR0.7 = 1
    12ac: goto L12fa
    12ae: r6l = 0x1
  L12ae:
    12b0: if (r6l != 0xfc) goto L12ca
    12b4: mf8ef = 0xf3
    12ba: mf8a2 = 0x1
    12c0: mf8ee = 0xc
    12c4: SCR0.7 = 1
    12c8: goto L12fa
    12ca: r6l = 0xc
  L12ca:
    12cc: if (r6l != 0xf1) goto L12e6
    12d0: mf8ee = 0xc
    12d6: mf8ef = 0xf0
    12dc: mf8a2 = 0x1
    12e0: SCR0.7 = 1
    12e4: goto L12fa
    12e6: r6l = 0x1
  L12e6:
    12e8: if (r6l != 0xf9) goto L12f6
    12ec: mf8ef = 0xf3
    12f0: SCR0.4 = 1
    12f4: goto L12fa
  L12f6:
    12f6: SCR0.4 = 1
  L12fa:
    12fc: TDR0 = L16
    12fe: goto L1308
  L1300:
    1302: TDR0 = L16
    1304: SCR0.7 = 1
  L1308:
    1308: asm: orc #h80,ccr
    130a: SSR0.7 = 0
    130e: asm: andc #h7f,ccr
    1320: return

// ==== 1322 rs485_rx_isr vec_ERI0  callers: NONE
    1338: mf8c9[mf8e9] = RDR0
    1340: if (SSR0 & 0x38 == 0) goto L135a
    1346: SSR0 = SSR0 & 0xc7
    134e: mf8e9 = mf8f1
    1356: mf8c9[mf8f1] = 0x0
  L135a:
    135a: SSR0.6 = 0
    136c: mf8eb = mf8c9[{r6h:mf8e9}] + mf8eb
    1374: if (mf8a2 == 0) goto L1380
    137c: mf8ee = mf8ee + 1
  L1380:
    138a: if (mf8e9 == mf8f1) goto L1390
    138c: goto L1704
  L1390:
    1396: if (mf8c8 == 0xff) goto L139c
    1398: goto L1704
  L139c:
    13a4: if (mf8c9[{r6h:mf8e9}] != 0) goto L13aa
    13a6: goto L1704
  L13aa:
    13ac: mf8eb = 0x0
    13b2: mf8ee = 0x34
    13b8: mf8a2 = 0x1
    13c6: if (mf8c9[{r6h:mf8e9}] != 0xfa) goto L1418
    13ce: if (mf8ef == 0xf4) goto L1418
    13d2: mf8ec = 0x0
    13d6: mf8a4 = 0x0
    13da: mf8a5 = 0x0
    13e4: if (mf8ed != 0x20) goto L1400
    13e8: mf8ee = 0x0
    13ec: mf8a2 = 0x0
    13f2: mf8ef = 0xfa
    13f8: TDR0 = 0x0
    13fa: SCR0.7 = 1
    13fe: goto L1414
  L1400:
    1404: if (mf8f2 != 0) goto L140e
    1408: mf8ef = 0xf5
    140c: goto L1414
  L140e:
    1410: mf8ef = 0xfd
  L1414:
    1414: goto L1704
  L1418:
    141e: if (mf8ef != 0xf3) goto L1478
    142e: if (mf8c9[{r6h:mf8e9}] != mf8ed) goto L145c
    143a: if (mf8a3 != mf8a6) goto L1444
    143e: mf8ef = 0xfc
    1442: goto L144a
  L1444:
    1446: mf8ef = 0xf1
  L144a:
    144c: mf8ee = 0x0
    1450: mf8a2 = 0x0
    1454: TDR0 = 0x0
    1456: SCR0.7 = 1
    145a: goto L146e
  L145c:
    1466: if (mf8c9[{r6h:mf8e9}] != 0xf1) goto L146e
    146a: mf8ef = 0xf4
  L146e:
    1470: mf8f2 = 0x1
    1474: goto L1704
    1478: r6l = 0x1
  L1478:
    147a: if (r6l != 0xfd) goto L14de
    148a: if (mf8c9[{r6h:mf8e9}] != mf8ed) goto L14ae
    1496: if (mf8a5 == mf8ed) goto L14ac
    149a: mf8ee = 0x0
    149e: mf8a2 = 0x0
    14a2: mf8a5 = mf8ed
    14a6: TDR0 = 0x0
    14a8: SCR0.7 = 1
  L14ac:
    14ac: goto L14da
  L14ae:
    14b8: if (mf8c9[{r6h:mf8e9}] != 0xfe) goto L14c2
    14bc: mf8ef = 0xf3
    14c0: goto L14da
  L14c2:
    14cc: if (mf8a5 == mf8ed) goto L14da
    14d6: mf8ec = mf8c9[{r6h:mf8e9}]
  L14da:
    14da: goto L1704
  L14de:
    14e0: if (r6l != 0xf5) goto L1550
    14ec: if (mf8c9[{r6h:mf8e9}] != 0xfb) goto L14fe
    14f4: if (mf8a4 == 0xfd) goto L14fe
    14f8: mf8a4 = 0xfb
    14fc: goto L1534
  L14fe:
    1504: if (mf8a4 != 0xfb) goto L1534
    1508: mf8a4 = 0x0
    151a: if (mf8c9[{r6h:mf8e9}] != mf8ed) goto L1534
    151e: mf8ee = 0x0
    1522: mf8a2 = 0x0
    1528: mf8a4 = 0xfd
    152e: TDR0 = 0x0
    1530: SCR0.7 = 1
  L1534:
    153e: if (mf8c9[{r6h:mf8e9}] != 0xfd) goto L154c
    1542: mf8ef = 0xfd
    1548: mf8f2 = 0x1
  L154c:
    154c: goto L1704
  L1550:
    1552: if (r6l != 0xfb) goto L15be
    1558: if (mf8ec == 0) goto L1592
    156e: if ({r6h:mf8c9[{r6h:mf8e9}]} != {0x0 + 0x0 +C:mf8ec + 0x20}) goto L1590
    157e: mf8a8[{r6h:mf8a4}] = mf8c9[mf8e9]
    1586: mf8a4 = mf8a4 + 1
    158c: mf8a8[mf8a4 + 1] = 0x0
  L1590:
    1590: goto L15b0
  L1592:
    15a4: if (mf8a7[{r6h:mf8a4}] == mf8c9[{r6h:mf8e9}]) goto L15b0
    15ac: mf8a4 = mf8a4 - 1
  L15b0:
    15b2: mf8ee = 0x0
    15b6: mf8a2 = 0x0
    15ba: goto L1704
    15be: r6l = 0x0
  L15be:
    15c0: if (r6l != 0xf0) goto L15d6
    15c4: mf8ef = 0xfc
    15ca: mf8ee = 0x0
    15ce: mf8a2 = 0x0
    15d2: goto L1704
    15d6: r6l = 0x0
  L15d6:
    15d8: if (r6l != 0xf4) goto L1604
    15e4: mf8f4 = mf8c9[{r6h:mf8e9}] + 0x1
    15f0: mf8c8 = mf8c9[mf8e9]
    15fc: mf8eb = mf8c9[mf8e9] + mf8eb
    1600: goto L1704
    1604: r6l = mf8c9[mf8e9] + mf8eb
    1604: r6h = mf8c9[mf8e9]
  L1604:
    1606: if (r6l == 0xf2) goto L160c
    1608: goto L16c6
  L160c:
    1616: if (mf8c9[{r6h:mf8e9}] != 0xf1) goto L162a
    161e: if (mf8a7 == 0xf4) goto L162a
    1622: mf8a7 = 0xf1
    1626: goto L16c4
  L162a:
    1630: if (mf8a7 != 0xf1) goto L1648
    1634: mf8a7 = 0xf4
    1642: mf8f4 = mf8c9[{r6h:mf8e9}] + 0x1
    1646: goto L16c4
    1648: r6l = mf8e9
  L1648:
    164a: if (r6l != 0xf4) goto L1682
    1650: if (mf8f4 != 0) goto L1676
    1654: mf8c8 = 0xff
    165c: mf8e9 = mf8f1
    1662: mf8eb = 0x0
    166c: mf8c9[{r6h:mf8f1}] = 0x0
    1672: mf8a7 = 0x0
  L1676:
    167c: mf8f4 = mf8f4 - 1
    1680: goto L16c4
  L1682:
    1690: if (mf8c9[{r6h:mf8e9}] != mf8ed) goto L16be
    169c: if (mf8a3 != mf8a6) goto L16a6
    16a0: mf8ef = 0xfc
    16a4: goto L16ac
  L16a6:
    16a8: mf8ef = 0xf1
  L16ac:
    16ae: mf8ee = 0x0
    16b2: mf8a2 = 0x0
    16b6: TDR0 = 0x0
    16b8: SCR0.7 = 1
    16bc: goto L16c4
  L16be:
    16c0: mf8ef = 0xf3
  L16c4:
    16c4: goto L1704
  L16c6:
    16c8: if (r6l != 0xfe) goto L1704
    16cc: mf8ee = 0x0
    16d0: mf8a2 = 0x0
    16dc: mf8ec = mf8c9[{r6h:mf8e9}]
    16f2: if (mf8c9[mf8e9] == mf8a8[mf8a4]) goto L1704
    16f6: mf8ef = 0xfa
    16fc: mf8ec = 0x0
    1700: mf8a5 = 0x0
  L1704:
    170a: if (mf8c8 >u 0x8) goto L1774
    1710: if (mf8f4 != 0) goto L1768
    1716: if (mf8eb != 0) goto L1730
    171e: if (mf8f3 <=u 0x3) goto L1730
    1724: mf8f1 = mf8e9
    172a: mf8ef = 0xf2
    172e: goto L1748
  L1730:
    1732: mf8ee = 0x0
    1738: mf8ef = 0xf9
    173e: mf8a2 = 0x0
    1742: TDR0 = 0x0
    1744: SCR0.7 = 1
  L1748:
    174a: mf8c8 = 0xff
    1752: mf8e9 = mf8f1
    1758: mf8eb = 0x0
    1764: mf8c9[mf8f1] = 0x0
  L1768:
    176e: mf8f4 = mf8f4 - 1
    1772: goto L17ae
    1774: r6l = mf8f4 - 1
  L1774:
    1776: if (r6l == 0xff) goto L17ae
    177c: if (mf8f4 != 0) goto L17a4
    1780: mf8c8 = 0xff
    1788: mf8e9 = mf8f1
    178e: mf8eb = 0x0
    179a: mf8c9[mf8f1] = 0x0
    17a0: mf8ef = 0xf2
  L17a4:
    17aa: mf8f4 = mf8f4 - 1
  L17ae:
    17b4: if (mf8c8 >u 0x8) goto L1810
    17c0: if (mf8f0 <=u mf8e9) goto L17ca
    17c4: mf8f3 = mf8f0 - mf8e9
    17c8: r6l = mf8f0 - mf8e9
    17c8: goto L17d4
    17ca: r6l = mf8f0 - mf8e9
    17ca: r5l = mf8e9
  L17ca:
    17d0: mf8f3 = 0x20 - (r5l - r6l)
    17d4: r6l = 0x20 - (r5l - r6l)
  L17d4:
    17d6: if (r6l != 0) goto L17de
    17da: mf8f3 = 0x1f
  L17de:
    17e4: if (mf8f3 <=u 0x2) goto L17fc
    17ec: mf8e9 = mf8e9 + 1
    17f2: if (mf8e9 + 1 != 0x20) goto L17fa
    17f6: mf8e9 = 0x0
  L17fa:
    17fa: goto L1810
  L17fc:
    180c: mf8eb = mf8eb - mf8c9[mf8e9]
  L1810:
    1810: asm: andc #h7f,ccr
    1820: return

// ==== 1822 send_two_words  callers: 2efc 2c3a 2c52 2c08 2e42
    183a: L19 = A
    1842: L18 = Al
    184a: L17 = B0
    1852: L16 = B0l
    185e: r6 = queue_message({hi(r7 + 1):0x4}, r7 + 1)
    1864: L20 = r6l
    186a: sp op
    1878: return

// ==== 187a queue_message  callers: 0e2c 19c2 185e
    188e: L18 = 0xff
    189a: if (mf8f0 <=u mf8f1) goto L18a4
    189e: L17 = mf8f0 - mf8f1
    18a2: r6l = mf8f0 - mf8f1
    18a2: goto L18ae
    18a4: r6l = mf8f0 - mf8f1
    18a4: r5l = mf8f1
  L18a4:
    18aa: L17 = 0x20 - (r5l - r6l)
    18ae: r6l = 0x20 - (r5l - r6l)
  L18ae:
    18b0: if (r6l != 0) goto L18b8
    18b4: L17 = 0x1f
  L18b8:
    18be: if (L17 >u 0x2) goto L18c4
    18c0: goto L1950
  L18c4:
    18c4: r6 = sub_0c3c(r6)
    18cc: L17 = r6l
    18d2: if (Al >u r6l) goto L194e
    18da: L17 = mf8a6
    18e4: mf882[mf8a6] = Al
    18ea: L16 = 0x0
  L18ee:
    18f8: if (Al <=u L16) goto L192e
    1900: L17 = L17 + 1
    1906: if (L17 + 1 != 0x20) goto L190e
    190a: L17 = 0x0
  L190e:
    191e: mf882[r6l] = *({hi(B0) + 0x0 +C:lo(B0) + L16})
    1928: L16 = L16 + 1
    192c: goto L18ee
  L192e:
    1934: L17 = L17 + 1
    193a: if (L17 + 1 != 0x20) goto L1942
    193e: L17 = 0x0
  L1942:
    1944: L18 = 0x0
    194a: mf8a6 = L17
  L194e:
    194e: goto L1954
  L1950:
    1952: L18 = 0x80
  L1954:
    1968: return

// ==== 196a send_four_words  callers: 31cc 1f5c 20c8
    197c: sp op
    1982: A = L4
    1988: Al = L3
    1990: L12 = B5
    1998: L11 = B5l
    19a0: L10 = B6
    19a8: L9 = B6l
    19b0: L8 = B7
    19b8: L7 = B7l
    19c2: r6 = queue_message({hi(r7):0x8}, r7)
    19c8: L6 = r6l
    19d0: sp op
    19de: return

// ==== 19e0 main  callers: 01fa
    19e0: asm: orc #h80,ccr
    19e2: r6 = init(r6)
    19e8: r6 = serial_init({r6h:0x24})
  L19ec:
    19ec: r6 = handle_message(r6)
    19f6: if (mf906 != 0x1) goto L19fc
    19f8: r6 = kv_change({r6h:mf906})
  L19fc:
    1a02: if (mf907 != 0x1) goto L1a0a
    1a06: r6 = filament_ramp({r6h:0x0})
  L1a0a:
    1a0a: r6 = check_ht_ready(r6)
    1a0e: goto L19ec

// ==== 1a10 init  callers: 19e2
    1a1e: r6 = init_ports(r6)
    1a22: r6 = init_state(r6)
    1a34: return

// ==== 1a36 init_ports  callers: 1a1e
    1a48: SYSCR = 0x41
    1a4c: L16 = 0x0
    1a4e: P1DDR = 0x0
    1a52: P2DDR = 0xff
    1a56: P3DDR = 0x0
    1a5a: P4DDR = 0xff
    1a5c: P6DDR = 0xff
    1a60: P8DDR = 0x0
    1a64: P9DDR = 0xff
    1a6c: L16 = 0xb
    1a7a: r6 = sub_072e({r6h:0xb}, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    1a82: sp op
    1a96: r6 = sub_08d4({r6h:0x0}, 0x0, 0x0, 0x60, 0xff, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    1a9e: sp op
    1abe: r6 = sub_0a78(0x0, 0x1, 0x0, 0x600, 0x7fff, 0x2, 0x0, 0x0, 0x0, 0x60, 0xff, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    1ac6: sp op
    1ad8: return

// ==== 1ada init_state  callers: 1a22
    1aea: P1DR = 0xff
    1aee: P2DR = 0xbf
    1af2: P3DR = 0xff
    1af4: P4DR = 0xff
    1af6: P6DR = 0xff
    1af8: P8DR = 0xff
    1afc: P9DR = 0xef
    1afe: P9DR.7 = 1
    1b02: P2DR.0 = 1
    1b06: P9DR.5 = 1
    1b0a: P9DR.4 = 1
    1b0e: P9DR.3 = 0
    1b12: P9DR.2 = 1
    1b16: P9DR.1 = 1
    1b1a: P9DR.0 = 1
    1b20: mf8fa = 0x0
    1b24: mf8fb = 0x0
    1b28: mf8fc = 0x0
    1b2c: mf8f6 = 0x0
    1b30: mf903 = 0x0
    1b34: mf904 = 0x0
    1b38: mf905 = 0x0
    1b3c: mf908 = 0x0
    1b40: mf909 = 0x0
    1b44: mf90a = 0x0
    1b48: mf8f9 = 0x0
    1b4c: mf906 = 0x0
    1b50: mf8fd = 0x0
    1b5a: r6 = write_dac_latch({r6h:0xfe}, {r6h:0xff})
    1b62: mf907 = 0x0
    1b66: mf8fe = 0x0
    1b6a: mf8ff = 0x0
    1b6e: mf900 = 0x0
    1b72: mf902 = 0x0
    1b76: mf90b = 0x0
    1b7c: mf901 = 0x0
    1b82: r6 = write_dac_latch({r6h:0xfd}, {r6h:0x0})
    1b8a: mf8f7 = 0x9a
    1b8e: mf8f8 = 0x9a
    1b96: r6 = write_dac_latch({r6h:0xf3}, {r6h:0x9a})
    1baa: return

// ==== 1bac kv_change  callers: 2fee 19f8
    1bc2: if (mf867 != 0) goto L1bf2
    1bd4: r6 = sub_076a(0x2dc0, 0x14, 0x4)
    1be2: r6 = write_dac_latch({r6h:0xf3}, {r6h:0xff})
    1bea: mf867 = 0x1
    1bee: mf906 = 0x1
  L1bf2:
    1bf8: if (mf8fd >u 0x1a) goto L1c28
    1c0a: r6 = math_0276(0x1e - mf8fd)
    1c12: r6 = math_0304(r6)
    1c16: L18 = r6l
    1c1e: if (mf8fd.bit0 == 0) goto L1c26
    1c24: L18 = L18 + 1
  L1c26:
    1c26: goto L1c54
  L1c28:
    1c38: r6 = math_0276(0x39 - r6l)
    1c40: r6 = math_0304(r6)
    1c44: L18 = r6l
    1c4c: if (mf8fd.bit0 != 0) goto L1c54
    1c52: L18 = L18 + 1
  L1c54:
    1c5a: if (mf8fa != 0x3) goto L1c96
    1c60: if (mf865 != 0) goto L1c88
    1c64: mf865 = 0x1
    1c6e: r6 = write_dac_latch({r6h:0xfe}, {r6h:L18})
    1c74: r6 = set_range_relays(r6)
    1c82: r6 = send_word({0x0 + 0x80 +C:mf8fd + 0x0})
    1c86: goto L1c96
  L1c88:
    1c8a: if (r6l != 0x1) goto L1c96
    1c8e: mf865 = 0x2
    1c92: r6 = filament_ramp({r6h:0x2})
  L1c96:
    1c9c: if (mf8fa <u 0x4) goto L1cf4
    1ca2: if (mf908 != 0) goto L1cc0
    1cae: mf8f7 = mf780[mf8fd]
    1cba: mf8f8 = mf7b5[mf8fd]
    1cbe: goto L1cda
  L1cc0:
    1cca: mf8f7 = mf7fa[mf8fd]
    1cd6: mf8f8 = mf82f[mf8fd]
  L1cda:
    1cda: r6 = set_bias_coarse(r6)
    1cde: r6 = set_bias_fine(r6)
    1ce4: mf867 = 0x0
    1ce8: mf865 = 0x0
    1cec: mf8fa = 0x0
    1cf0: mf906 = 0x0
  L1cf4:
    1d06: return

// ==== 1d08 set_range_relays  callers: 1c74
    1d1c: if (mf8fd >u 0x15) goto L1d2c
    1d1e: P9DR.3 = 0
    1d22: P9DR.2 = 1
    1d26: P9DR.1 = 1
    1d2a: goto L1d92
    1d2c: r6l = mf8fd
  L1d2c:
    1d2e: if (r6l <u 0x16) goto L1d50
    1d32: if (r6l >u 0x1a) goto L1d50
    1d34: P9DR.3 = 0
    1d38: P9DR.2 = 1
    1d42: if (mf8f6 != 0x1) goto L1d4a
    1d44: P9DR.1 = 0
    1d48: goto L1d4e
  L1d4a:
    1d4a: P9DR.1 = 1
  L1d4e:
    1d4e: goto L1d92
  L1d50:
    1d52: if (r6l <u 0x1b) goto L1d74
    1d56: if (r6l >u 0x2f) goto L1d74
    1d58: P9DR.3 = 1
    1d5c: P9DR.2 = 1
    1d66: if (mf8f6 != 0x1) goto L1d6e
    1d68: P9DR.1 = 0
    1d6c: goto L1d72
  L1d6e:
    1d6e: P9DR.1 = 1
  L1d72:
    1d72: goto L1d92
  L1d74:
    1d76: if (r6l <u 0x30) goto L1d92
    1d78: P9DR.3 = 1
    1d7c: P9DR.2 = 0
    1d86: if (mf8f6 != 0x1) goto L1d8e
    1d88: P9DR.1 = 0
    1d8c: goto L1d92
  L1d8e:
    1d8e: P9DR.1 = 1
  L1d92:
    1da0: return

// ==== 1da2 ht_on_off  callers: 2f9e 2e7c
    1db6: if (Al != 0x1) goto L1e0c
    1dbc: if (P8DR.bit0 != 0) goto L1e0c
    1dbe: P9DR.7 = 0
    1dc2: P2DR.0 = 0
    1dcc: if (mf8fd <=u 0x15) goto L1dd4
    1dce: P9DR.1 = 0
    1dd2: goto L1dd8
  L1dd4:
    1dd4: P9DR.1 = 1
  L1dd8:
    1dd8: P9DR.0 = 0
    1de2: if (mf8f6 == 0x1) goto L1e02
    1df4: r6 = sub_0ace(0x336c, 0x1, 0xff)
    1dfe: mf8f6 = 0x1
  L1e02:
    1e06: r6 = send_word(0x4004)
    1e0a: goto L1e80
  L1e0c:
    1e0e: if (r6l != 0) goto L1e80
    1e10: P9DR.7 = 1
    1e14: P2DR.0 = 1
    1e18: P9DR.5 = 1
    1e1c: P9DR.1 = 1
    1e20: P9DR.0 = 1
    1e26: mf8f6 = 0x0
    1e2a: mf903 = 0x0
    1e2e: mf905 = 0x0
    1e32: mf907 = 0x0
    1e38: mf901 = 0x0
    1e3e: r6 = write_dac_latch({r6h:0xfd}, {r6h:0x0})
    1e52: r6 = sub_0ace(0x336c, 0x1, 0x0)
    1e5c: mf8fb = 0x0
    1e60: mf8fc = 0x0
    1e64: mf909 = 0x0
    1e68: P2DR.5 = 1
    1e6c: r6 = clear_load_average({r6h:0x0})
    1e74: r6 = send_word(0x4002)
    1e7c: r6 = send_word(0x6100)
  L1e80:
    1e8e: return

// ==== 1e90 load_bias_entry  callers: 3136 317a
    1ea2: sp op
    1ea8: A = 0x1f01
    1eae: L12 = 0x100
    1eb4: L10 = 0x0
    1eb8: L8 = 0x0
    1ec2: if (L5 != 0x2) goto L1efa
    1ecc: mf780[B4l] = B5l
    1ed4: mf7b5[B4l] = B6l
    1ee2: L10 = L10 + mf780[B4l]
    1ef4: L8 = L8 + mf7b5[B4l]
    1ef8: goto L1f3a
  L1efa:
    1f02: mf7fa[{r6h:B4l}] = B5l
    1f0a: mf82f[{r6h:B4l}] = B6l
    1f12: A = 0x1f0a
    1f24: L10 = L10 + mf7fa[B4l]
    1f36: L8 = L8 + mf82f[B4l]
  L1f3a:
    1f4e: L12 = L12 + {r6h:B4l}
    1f5c: r6 = send_four_words(A, L12 + {r6h:B4l}, L10, L8)
    1f6a: sp op
    1f78: return

// ==== 1f7a store_bias  callers: 3054 30b0
    1f8c: sp op
    1f92: A = 0x1f01
    1f98: L12 = 0x100
    1f9e: L10 = 0x0
    1fa2: L8 = 0x0
    1fa6: L6 = 0x0
    1fb0: if (B5l >u 0x19) goto L1fba
    1fb8: if (hi(B5l /% 0x5) == 0) goto L1fd6
  L1fba:
    1fc0: if (B5l <u 0x1b) goto L2002
    1fc4: if (B5l >u 0x2f) goto L2002
    1fce: r6 = math_02ce(B5l - 2)
    1fd4: if (r6 != 0) goto L2002
  L1fd6:
    1fdc: if (B5l == 0x25) goto L1fe6
    1fe0: if (B5l == 0x2a) goto L1fe6
    1fe4: if (B5l != 0x2f) goto L1ffc
  L1fe6:
    1fea: if (B6l != 0) goto L1ffa
    1ff2: if (B7l <u 0x10) goto L1ffa
    1ff6: L6 = 0x1
  L1ffa:
    1ffa: goto L2002
  L1ffc:
    1ffe: L6 = 0x1
  L2002:
    2008: if (L6 != 0x1) goto L2042
    2010: if (L3 != 0x2) goto L202a
    201c: mf780[B5l] = B6l
    2024: mf7b5[B5l] = B7l
    2028: goto L2040
  L202a:
    2034: mf7fa[B5l] = B6l
    203c: mf82f[B5l] = B7l
  L2040:
    2040: goto L204a
  L2042:
    2046: L12 = 0xff00
  L204a:
    2056: L12 = L12 + B5l
    2060: if (L3 != 0x2) goto L2088
    2070: L10 = L10 + mf780[B5l]
    2082: L8 = L8 + mf7b5[B5l]
    2086: r5 = L8 + mf7b5[B5l]
    2086: goto L20b4
  L2088:
    208c: A = 0x1f0a
    209e: L10 = L10 + mf7fa[B5l]
    20b0: L8 = L8 + mf82f[B5l]
    20b4: r5 = L8 + mf82f[B5l]
  L20b4:
    20c8: r6 = send_four_words(A, L12, L10, r5)
    20d6: sp op
    20e4: return

// ==== 20e6 interpolate_bias  callers: 3148 318c 3066 30c2
    20f8: sp op
    2100: if (B13l >u 0x19) goto L210c
    210a: if (hi(B13l /% 0x5) == 0) goto L2134
  L210c:
    2112: if (B13l >=u 0x1b) goto L2118
    2114: goto L2a62
    2118: r6l = B13l
  L2118:
    211a: if (r6l <=u 0x2f) goto L2120
    211c: goto L2a62
  L2120:
    2128: r6 = math_02ce(r6l - 2)
    212e: if (r6 == 0) goto L2134
    2130: goto L2a62
  L2134:
    2138: if (B13l != 0) goto L2150
    213c: L10 = 0x0
    2144: L12 = 0x40a0
    214a: A = 0x5
    214c: goto L21f6
    2150: r6h = 0x0
    2150: r6l = 0x5
  L2150:
    2152: if (r6l != 0x19) goto L217a
    2156: L10 = 0x0
    215e: L12 = 0x4000
    2162: L6 = 0x0
    216a: L8 = 0x40a0
    2170: A = 0x1b
    2174: Al = 0x14
    2178: goto L21f6
    217a: r6h = 0x0
    217a: r6l = 0x14
  L217a:
    217c: if (r6l != 0x1b) goto L21a4
    2180: L10 = 0x0
    2188: L12 = 0x40a0
    218c: L6 = 0x0
    2194: L8 = 0x4000
    219a: A = 0x20
    219e: Al = 0x19
    21a2: goto L21f6
    21a4: r6h = 0x0
    21a4: r6l = 0x19
  L21a4:
    21a6: if (r6l != 0x2f) goto L21ce
    21aa: L10 = 0x0
    21b2: L12 = 0x4120
    21b6: L6 = 0x0
    21be: L8 = 0x40a0
    21c4: A = 0x39
    21c8: Al = 0x2a
    21cc: goto L21f6
  L21ce:
    21d0: L10 = 0x0
    21d8: L12 = 0x40a0
    21dc: L6 = 0x0
    21e0: L8 = 0x40a0
    21ea: A = B13l + 0x5
    21f2: Al = B13l + 0xfb
  L21f6:
    21fc: if (B5l == 0x2) goto L2202
    21fe: r6l = B5l
    21fe: goto L2630
  L2202:
    2208: if (B13l != 0x2f) goto L224e
    2210: r6 = sub_06be({r6h:mf780[{r6h:B13l}]})
    221c: r6 = sub_0444(r6)
    2220: L2 = r6
    2224: L4 = r5
    2234: r6 = sub_06be(mf7b5[B13l])
    2240: r6 = sub_0444(r6)
    2244: B0 = r6
    2248: L0 = r5
    224c: goto L22ac
  L224e:
    225c: asm: bld #7,r6h
    2262: r6 = sub_06a2({r6h:mf780[r6]} - mf780[A])
    226e: r6 = sub_0444(r6)
    2272: L2 = r6
    2276: L4 = r5
    228e: asm: bld #7,r6h
    2294: r6 = sub_06a2(mf7b5[B13l] - mf7b5[A])
    22a0: r6 = sub_0444(r6)
    22a4: B0 = r6
    22a8: L0 = r5
  L22ac:
    22ae: B4 = 0x0
    22b6: B3 = 0x3f80
  L22ba:
    22ca: r6 = sub_070c(B4)
    22ce: if (? <s ?) goto L22d4
    22d0: goto L2494
  L22d4:
    22da: if (B13l == 0x2f) goto L22e0
    22dc: goto L239a
  L22e0:
    22f0: if (w:w:w:B4 >=s 0) goto L22f6
    22f2: goto L2396
  L22f6:
    2306: r6 = sub_0344(L2)
    2310: r6 = sub_055e(r6)
    2314: B2 = r6
    2318: B1 = r5
    2324: r6 = sub_0646(B4)
    233c: r6 = sub_0646(B2, A - r6l)
    2342: mf780[pop] = r6l
    2356: r6 = sub_0344(B0, ?)
    2360: r6 = sub_055e(r6, ?)
    2364: B2 = r6
    2368: B1 = r5
    2374: r6 = sub_0646(B4, ?)
    238c: r6 = sub_0646(B2, A - r6l, A - r6l)
    2392: mf7b5[pop] = r6l
  L2396:
    2396: goto L2476
  L239a:
    23a4: r6 = sub_06be(mf780[A], ?, ?)
    23c0: r6 = sub_0344(L2, r5, r6, r6, r6)
    23c8: r6 = sub_055e(r6, ?, ?, ?, ?)
    23d2: r6 = sub_055e(r6, ?, ?, ?, ?)
    23d6: B2 = r6
    23da: B1 = r5
    23e6: r6 = sub_0646(B4, ?, ?, ?, ?)
    23fe: r6 = sub_0646(B2, ?, A - r6l, A - r6l, A - r6l, A - r6l)
    2404: mf780[pop] = r6l
    2412: r6 = sub_06be(mf7b5[A], ?, ?, ?, ?, ?)
    242e: r6 = sub_0344(B0, r5, r5, r6, r6, r6, r6, r6)
    2436: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?)
    2440: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?)
    2444: B2 = r6
    2448: B1 = r5
    2454: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?)
    246c: r6 = sub_0646(B2, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    2472: mf7b5[pop] = r6l
  L2476:
    2484: r6 = sub_055e(B4, ?, ?, ?, ?, ?, ?, ?, ?)
    2488: B4 = r6
    248c: B3 = r5
    2490: goto L22ba
  L2494:
    2498: if (B13l != 0) goto L249e
    249a: goto L262c
  L249e:
    24b0: asm: bld #7,r6h
    24b6: r6 = sub_06a2(mf780[r6l] - mf780[Al], ?, ?, ?, ?, ?, ?, ?, ?)
    24c2: r6 = sub_0444(r6, ?, ?, ?, ?, ?, ?, ?, ?)
    24c6: L2 = r6
    24ca: L4 = r5
    24e4: asm: bld #7,r6h
    24ea: r6 = sub_06a2(mf7b5[B13l] - mf7b5[Al], ?, ?, ?, ?, ?, ?, ?, ?)
    24f6: r6 = sub_0444(r6, ?, ?, ?, ?, ?, ?, ?, ?)
    24fa: B0 = r6
    24fe: L0 = r5
    2504: B4 = 0x0
    250c: B3 = 0x3f80
  L2510:
    2520: r6 = sub_070c(B4, ?, ?, ?, ?, ?, ?, ?, ?)
    2524: if (? <s ?) goto L252a
    2526: goto L262c
  L252a:
    2536: r6 = sub_06be(mf780[Al], ?, ?, ?, ?, ?, ?, ?, ?)
    2552: r6 = sub_0344(L2, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6)
    255a: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2564: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2568: B2 = r6
    256c: B1 = r5
    2578: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2592: r6 = sub_0646(B2, ?, ?, ?, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al})
    2598: mf780[pop] = r6l
    25a8: r6 = sub_06be(mf7b5[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    25c4: r6 = sub_0344(B0, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    25cc: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    25d6: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    25da: B2 = r6
    25de: B1 = r5
    25ea: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2604: r6 = sub_0646(B2, ?, ?, ?, ?, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al})
    260a: mf7b5[pop] = r6l
    261c: r6 = sub_055e(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2620: B4 = r6
    2624: B3 = r5
    2628: goto L2510
  L262c:
    262c: goto L2a62
  L2630:
    2632: if (r6l == 0x4) goto L2638
    2634: goto L2a62
  L2638:
    263e: if (B13l != 0x2f) goto L2684
    2646: r6 = sub_06be({r6h:mf7fa[{r6h:B13l}]}, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2652: r6 = sub_0444(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2656: L2 = r6
    265a: L4 = r5
    266a: r6 = sub_06be(mf82f[B13l], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2676: r6 = sub_0444(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    267a: B0 = r6
    267e: L0 = r5
    2682: goto L26e2
  L2684:
    2692: asm: bld #7,r6h
    2698: r6 = sub_06a2({r6h:mf7fa[r6]} - mf7fa[A], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    26a4: r6 = sub_0444(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    26a8: L2 = r6
    26ac: L4 = r5
    26c4: asm: bld #7,r6h
    26ca: r6 = sub_06a2(mf82f[B13l] - mf82f[A], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    26d6: r6 = sub_0444(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    26da: B0 = r6
    26de: L0 = r5
  L26e2:
    26e4: B4 = 0x0
    26ec: B3 = 0x3f80
  L26f0:
    2700: r6 = sub_070c(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2704: if (? <s ?) goto L270a
    2706: goto L28ca
  L270a:
    2710: if (B13l == 0x2f) goto L2716
    2712: goto L27d0
  L2716:
    2726: if (w:w:w:B4 >=s 0) goto L272c
    2728: goto L27cc
  L272c:
    273c: r6 = sub_0344(L2, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2746: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    274a: B2 = r6
    274e: B1 = r5
    275a: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2772: r6 = sub_0646(B2, ?, ?, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    2778: mf7fa[pop] = r6l
    278c: r6 = sub_0344(B0, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2796: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    279a: B2 = r6
    279e: B1 = r5
    27aa: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    27c2: r6 = sub_0646(B2, ?, ?, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    27c8: mf82f[pop] = r6l
  L27cc:
    27cc: goto L28ac
  L27d0:
    27da: r6 = sub_06be(mf7fa[A], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    27f6: r6 = sub_0344(L2, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    27fe: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2808: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    280c: B2 = r6
    2810: B1 = r5
    281c: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2834: r6 = sub_0646(B2, ?, ?, ?, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    283a: mf7fa[pop] = r6l
    2848: r6 = sub_06be(mf82f[A], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2864: r6 = sub_0344(B0, r5, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    286c: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2876: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    287a: B2 = r6
    287e: B1 = r5
    288a: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    28a2: r6 = sub_0646(B2, ?, ?, ?, ?, ?, ?, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l, A - r6l)
    28a8: mf82f[pop] = r6l
  L28ac:
    28ba: r6 = sub_055e(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    28be: B4 = r6
    28c2: B3 = r5
    28c6: goto L26f0
  L28ca:
    28ce: if (B13l != 0) goto L28d4
    28d0: goto L2a62
  L28d4:
    28e6: asm: bld #7,r6h
    28ec: r6 = sub_06a2(mf7fa[r6l] - mf780[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    28f8: r6 = sub_0444(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    28fc: L2 = r6
    2900: L4 = r5
    291a: asm: bld #7,r6h
    2920: r6 = sub_06a2(mf82f[B13l] - mf7b5[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    292c: r6 = sub_0444(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2930: B0 = r6
    2934: L0 = r5
    293a: B4 = 0x0
    2942: B3 = 0x3f80
  L2946:
    2956: r6 = sub_070c(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    295a: if (? <s ?) goto L2960
    295c: goto L2a62
  L2960:
    296c: r6 = sub_06be(mf7fa[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2988: r6 = sub_0344(L2, r5, r5, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    2990: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    299a: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    299e: B2 = r6
    29a2: B1 = r5
    29ae: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    29c8: r6 = sub_0646(B2, ?, ?, ?, ?, ?, ?, ?, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al})
    29ce: mf7fa[pop] = r6l
    29de: r6 = sub_06be(mf82f[Al], ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    29fa: r6 = sub_0344(B0, r5, r5, r5, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6, r6)
    2a02: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2a0c: r6 = sub_055e(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2a10: B2 = r6
    2a14: B1 = r5
    2a20: r6 = sub_0646(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2a3a: r6 = sub_0646(B2, ?, ?, ?, ?, ?, ?, ?, ?, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al}, {0x0 + 0x0 +C:r6l + Al})
    2a40: mf82f[pop] = r6l
    2a52: r6 = sub_055e(B4, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    2a56: B4 = r6
    2a5a: B3 = r5
    2a5e: goto L2946
  L2a62:
    2a66: sp op
    2a74: return

// ==== 2a76 set_bias_coarse  callers: 2f16 2f48 308e 30e8 1cda
    2a8c: r6 = write_dac_latch({r6h:0xfb}, {r6h:mf8f7})
    2a9c: r6 = send_word({0x0 + 0x82 +C:mf8f7 + 0x0})
    2aae: return

// ==== 2ab0 set_bias_fine  callers: 2f5a 2f8c 3092 30ec 1cde
    2ac6: r6 = write_dac_latch({r6h:0xf7}, {r6h:mf8f8})
    2ad6: r6 = send_word({0x0 + 0x83 +C:mf8f8 + 0x0})
    2ae8: return

// ==== 2aea set_bei_sei  callers: 2fe0
    2afe: if (Al <u 0x80) goto L2b1a
    2b02: if (Al != 0x80) goto L2b16
    2b08: if (mf904 != 0) goto L2b10
    2b0a: P9DR.4 = 1
    2b0e: r6l = mf904
    2b0e: goto L2b14
    2b10: r6l = mf904
  L2b10:
    2b10: P9DR.4 = 0
  L2b14:
    2b14: goto L2b1a
  L2b16:
    2b16: P9DR.4 = 0
  L2b1a:
    2b28: return

// ==== 2b2a filament_ramp  callers: 2f04 2fac 1c92 1a06
    2b3c: L16 = 0x1
    2b44: if (mf8f6 == 0x1) goto L2b4a
    2b46: goto L2c16
  L2b4a:
    2b5e: r6 = math_0304(m346e[mf8fd] * mf8fe)
    2b66: mf902 = r6l
    2b6c: if (r6l == mf901) goto L2bdc
    2b70: mf907 = 0x1
    2b7a: if (mf902 <=u mf901) goto L2b84
    2b7e: mf900 = 0x1
    2b82: r5l = mf901
    2b82: goto L2b8a
    2b84: r5l = mf901
  L2b84:
    2b86: mf900 = 0xff
  L2b8a:
    2b90: if (mf908 != 0x1) goto L2bb6
    2b98: if (mf900 != 0x1) goto L2bb6
    2b9c: if (r5l >=u 0x40) goto L2ba4
    2ba0: L16 = 0x2
    2ba2: goto L2bb6
  L2ba4:
    2ba6: if (r5l <u 0x40) goto L2bb2
    2baa: if (r5l >=u 0x80) goto L2bb2
    2bae: L16 = 0xc
    2bb0: goto L2bb6
  L2bb2:
    2bb4: L16 = 0x32
  L2bb6:
    2bba: if (mf90b != 0) goto L2bda
    2bcc: r6 = sub_0910(0x2de8, L16, 0x1)
    2bd6: mf90b = 0x1
    2bda: r6l = 0x1
  L2bda:
    2bda: goto L2c14
  L2bdc:
    2bde: mf900 = 0x0
    2bec: r6 = send_word({0x0 + 0x81 +C:mf8fe + 0x0})
    2bf6: if (mf908 != 0x1) goto L2c0e
    2c08: r6 = send_two_words(0x77c0, {0x0 + 0x1 +C:mf8fe + 0x0})
  L2c0e:
    2c10: mf907 = 0x0
    2c14: r6l = 0x0
  L2c14:
    2c14: goto L2c58
  L2c16:
    2c1a: if (Al != 0) goto L2c58
    2c26: r6 = send_word({0x0 + 0x81 +C:mf8fe + 0x0})
    2c3a: r6 = send_two_words(0x77c0, {0x0 + 0x2 +C:mf8fe + 0x0})
    2c46: if (mf908 != 0x1) goto L2c58
    2c52: r6 = send_two_words(0x77c0, 0x100)
  L2c58:
    2c68: return

// ==== 2c6a filament_monitor  callers: 3452
    2c7c: if (P8DR.bit1 != 0) goto L2c94
    2c82: if (mf905 != 0) goto L2c94
    2c86: mf905 = 0x1
    2c8e: r6 = send_word(0x6101)
    2c92: goto L2cb0
  L2c94:
    2c98: if (P8DR.bit1 == 0) goto L2cb0
    2ca0: if (mf905 != 0x1) goto L2cb0
    2ca4: mf905 = 0x0
    2cac: r6 = send_word(0x6100)
  L2cb0:
    2cbe: return

// ==== 2cc0 write_dac_latch  callers: 2ac6 2a8c 1be2 1c6e 1e3e 2e20 1b5a 1b82 1b96
    2cd6: P6DR = P6DR & Al
    2cde: P4DR = not(B0l)
    2cea: P6DR = P6DR | not(Al)
    2cfa: return

// ==== 2cfc load_current_average  callers: 33cc
    2d10: L18 = 0x0
    2d12: L15 = 0x0
  L2d16:
    2d1c: if (L15 >=u 0xf) goto L2d34
    2d28: mf7ea[L15] = mf7eb[L15]
    2d2e: L15 = L15 + 1
    2d32: goto L2d16
  L2d34:
    2d38: mf7f9 = Al
    2d3e: L15 = 0x0
  L2d42:
    2d48: if (L15 >=u 0x10) goto L2d62
    2d54: L18 = L18 + mf7ea[L15]
    2d5c: L15 = L15 + 1
    2d60: goto L2d42
  L2d62:
    2d66: r6 = L18
    2d66: r5l = 0x4
  L2d66:
    2d6c: if (r5l - 1 != 0) goto L2d66
    2d6e: L16 = rotxr(r6l)
    2d84: return

// ==== 2d86 clear_load_average  callers: 33ea 1e6c
    2d98: L16 = 0x0
  L2d9a:
    2d9e: if (L16 >=u 0x10) goto L2dae
    2da4: mf7ea[L16] = 0x0
    2daa: L16 = L16 + 1
    2dac: goto L2d9a
  L2dae:
    2dbe: return

// ==== 2dc0 half_second_tick  callers: NONE
    2dd4: mf8fa = mf8fa + 1
    2de6: return

// ==== 2de8 filament_step  callers: NONE
    2dfc: if (mf900 != 0xff) goto L2e0a
    2e04: mf901 = mf901 - 1
    2e08: goto L2e18
    2e0a: r6l = mf901 - 1
  L2e0a:
    2e0c: if (r6l != 0x1) goto L2e18
    2e14: mf901 = mf901 + 1
  L2e18:
    2e20: r6 = write_dac_latch({r6h:0xfd}, {r6h:mf901})
    2e2c: if (mf908 != 0x1) goto L2e48
    2e34: if (mf901 & 0x7 != 0) goto L2e48
    2e42: r6 = send_two_words(0x77c0, mf901)
  L2e48:
    2e4a: mf90b = 0x0
    2e5c: return

// ==== 2e5e check_ht_ready  callers: 1a0a
    2e70: if (P8DR.bit0 == 0) goto L2e88
    2e78: if (mf8f6 != 0x1) goto L2e88
    2e7c: r6 = ht_on_off({r6h:0x0})
    2e84: r6 = send_word(0x4002)
  L2e88:
    2e96: return

// ==== 2e98 handle_message  callers: 19ec
    2eaa: sp op
    2eac: r6 = rx_frame_waiting(0xffe6)
    2eb0: B2l = r6l
    2eb6: if (r6l == 0) goto L2ebc
    2eb8: goto L30fe
  L2ebc:
    2ebe: r6 = rx_get_frame(r7)
    2ec2: B2 = r6l
    2ec8: if (r6l == 0x2) goto L2ece
    2eca: goto L30fe
  L2ece:
    2ed0: if (A != 0) goto L2eda
    2ed6: mf8fd = Al
  L2eda:
    2ede: if (A != 0x1) goto L2f08
    2ee4: if (mf90a != 0) goto L2f08
    2eec: mf8fe = Al
    2efc: r6 = send_two_words(0x77c0, {0x0 + 0x2 +C:Al + 0x0})
    2f04: r6 = filament_ramp({r6h:0x0})
  L2f08:
    2f0c: if (A != 0x2) goto L2f1a
    2f12: mf8f7 = Al
    2f16: r6 = set_bias_coarse({r6h:Al})
  L2f1a:
    2f1e: if (A != 0x22) goto L2f4c
    2f24: if (Al != 0) goto L2f32
    2f2a: if (mf8f7 == 0) goto L2f32
    2f2e: mf8f7 = mf8f7 - 1
  L2f32:
    2f38: if (Al != 0x1) goto L2f48
    2f40: if (mf8f7 == 0xff) goto L2f48
    2f44: mf8f7 = mf8f7 + 1
  L2f48:
    2f48: r6 = set_bias_coarse(r6)
  L2f4c:
    2f50: if (A != 0x3) goto L2f5e
    2f56: mf8f8 = Al
    2f5a: r6 = set_bias_fine({r6h:Al})
  L2f5e:
    2f62: if (A != 0x23) goto L2f90
    2f68: if (Al != 0) goto L2f76
    2f6e: if (mf8f8 == 0) goto L2f76
    2f72: mf8f8 = mf8f8 - 1
  L2f76:
    2f7c: if (Al != 0x1) goto L2f8c
    2f84: if (mf8f8 == 0xff) goto L2f8c
    2f88: mf8f8 = mf8f8 + 1
  L2f8c:
    2f8c: r6 = set_bias_fine(r6)
  L2f90:
    2f94: if (A != 0x40) goto L2fb0
    2f9a: B3 = Al
    2f9e: r6 = ht_on_off({r6h:Al})
    2fa8: if (B3 != 0x1) goto L2fb0
    2fac: r6 = filament_ramp({r6h:0x1})
  L2fb0:
    2fb4: if (A != 0x44) goto L2fd2
    2fbc: if (Al != 0x2) goto L2fc4
    2fc0: mf904 = 0x0
  L2fc4:
    2fca: if (Al != 0x4) goto L2fd2
    2fce: mf904 = 0x1
  L2fd2:
    2fd6: if (A != 0x4f) goto L2fe4
    2fdc: B3 = Al
    2fe0: r6 = set_bei_sei({r6h:Al})
  L2fe4:
    2fec: if (w:L4 != 24576) goto L2ff2
    2fee: r6 = kv_change({hi(L4) - 0x60 -C:lo(L4)})
  L2ff2:
    2ffa: if (w:L4 != 24960) goto L300e
    2ffe: mf90a = 0x1
    3006: mf8ff = mf8fe
    300a: r6 = filament_test_start({hi(L4) - 0x61 -C:mf8fe})
  L300e:
    3016: if (w:L4 != 30466) goto L301e
    301a: mf908 = 0x0
  L301e:
    3026: if (w:L4 != 30468) goto L302e
    302a: mf908 = 0x1
  L302e:
    3032: if (A == 0x1f) goto L3038
    3034: goto L30f0
  L3038:
    303e: if (Al != 0x2) goto L3070
    3054: r6 = store_bias({r6h:0x2}, {r6h:mf8fd}, {r6h:mf8f7}, {r6h:mf8f8})
    3066: r6 = interpolate_bias({r6h:0x2}, {r6h:mf8fd})
    306c: goto L30f0
  L3070:
    3072: if (r6l != 0x82) goto L3098
    307e: mf8f7 = mf780[mf8fd]
    308a: mf8f8 = mf7b5[mf8fd]
    308e: r6 = set_bias_coarse(mf7b5[mf8fd])
    3092: r6 = set_bias_fine(r6)
    3096: goto L30f0
  L3098:
    309a: if (r6l != 0xb) goto L30ca
    30b0: r6 = store_bias({r6h:0x4}, {r6h:mf8fd}, {r6h:mf8f7}, {r6h:mf8f8})
    30c2: r6 = interpolate_bias({r6h:0x4}, {r6h:mf8fd})
    30c8: goto L30f0
  L30ca:
    30cc: if (r6l != 0x8b) goto L30f0
    30d8: mf8f7 = mf7fa[mf8fd]
    30e4: mf8f8 = mf82f[mf8fd]
    30e8: r6 = set_bias_coarse(mf82f[mf8fd])
    30ec: r6 = set_bias_fine(r6)
  L30f0:
    30f8: if (w:L4 != 28452) goto L30fe
    30fa: r6 = send_version({hi(L4) - 0x6f -C:lo(L4)})
  L30fe:
    3104: if (B2 == 0x8) goto L310a
    3106: goto L3192
  L310a:
    3112: if (w:L4 != 7937) goto L314e
    3122: B4 = L7
    3128: B3l = L9
    312c: B3 = L11
    3136: r6 = load_bias_entry({L7:0x2}, {L7:L11}, {r5h:L9}, {r4h:L7})
    3148: r6 = interpolate_bias({r6h:0x2}, {r6h:B3})
  L314e:
    3156: if (w:L4 != 7946) goto L3192
    3166: B4 = L7
    316c: B3l = L9
    3170: B3 = L11
    317a: r6 = load_bias_entry({L7:0x4}, {L7:L11}, {r5h:L9}, {r4h:L7})
    318c: r6 = interpolate_bias({r6h:0x4}, {r6h:B3})
  L3192:
    3196: sp op
    31a6: return

// ==== 31a8 send_version  callers: 30fa
    31cc: r6 = send_four_words(0xef24, 0x101, 0x899, 0x1026)
    31e4: return

// ==== 31e6 filament_break_check  callers: 3456
    31f8: if (mf90a != 0) goto L3234
    3200: if (mf901 <u 0x80) goto L322c
    3206: if (mf905 != 0) goto L322c
    320e: mf909 = mf909 + 1
    3214: if (mf909 + 1 != 0x6) goto L3220
    321a: r6 = send_word(0x61ff)
    321e: goto L322a
  L3220:
    3222: if (r6l != 0x78) goto L322a
    3226: mf909 = 0xa
  L322a:
    322a: goto L3232
  L322c:
    322e: mf909 = 0x0
  L3232:
    3232: goto L32b0
  L3234:
    3236: if (r6l != 0x1) goto L32a8
    323c: if (mf907 != 0) goto L32a0
    3244: if (mf901 <u 0x80) goto L32a0
    324a: if (mf905 != 0) goto L3276
    3252: if (mf909 >=s 0) goto L325c
    3256: mf909 = 0x0
    325a: goto L3274
  L325c:
    3262: mf909 = mf909 + 1
    3268: if (mf909 + 1 <s 0x6) goto L3274
    326a: r6 = filament_test_end({r6h:mf909 + 1})
    3270: mf90a = 0x2
  L3274:
    3274: goto L329e
  L3276:
    327c: if (mf909 <=s 0) goto L3286
    3280: mf909 = 0x0
    3284: goto L329e
  L3286:
    328c: mf909 = mf909 - 1
    3292: if (mf909 - 1 >s 0xfa) goto L329e
    3294: r6 = filament_test_end({r6h:mf909 - 1})
    329a: mf90a = 0x2
  L329e:
    329e: goto L32a6
  L32a0:
    32a2: mf909 = 0x0
  L32a6:
    32a6: goto L32b0
  L32a8:
    32aa: if (r6l != 0x2) goto L32b0
    32ac: r6 = filament_test_end(r6)
  L32b0:
    32be: return

// ==== 32c0 filament_test_end  callers: 326a 3294 32ac
    32d4: if (mf90a != 0x1) goto L32e6
    32da: mf8fe = mf8ff
    32e0: mf907 = 0x1
    32e4: goto L3322
    32e6: r6l = 0x1
  L32e6:
    32e8: if (r6l != 0x2) goto L3322
    32ee: if (mf907 != 0) goto L3322
    32f6: if (mf909 <s 0x6) goto L330c
    32fa: mf909 = 0x0
    32fe: mf90a = 0x0
    3306: r6 = send_word(0x61ff)
    330a: goto L3322
  L330c:
    330e: if (r6l >s 0xfa) goto L3322
    3312: mf909 = 0x0
    3316: mf90a = 0x0
    331e: r6 = send_word(0x4101)
  L3322:
    3330: return

// ==== 3332 filament_test_start  callers: 300a
    3346: if (mf901 <u 0x80) goto L3350
    334a: mf909 = 0x0
    334e: goto L335c
  L3350:
    3352: mf8fe = 0xa0
    3358: mf907 = 0x1
  L335c:
    336a: return

// ==== 336c tick_5ms  callers: NONE
    338a: mf8fc = mf8fc + 1
    338e: mf8fb = mf8fb + 1
    3396: if ((mf8fb + 1) & 0x3 != 0x1) goto L339c
    3398: P2DR.5 = 0
  L339c:
    33a4: if (mf8fb & 0x3 != 0x2) goto L33aa
    33a6: P2DR.5 = 1
  L33aa:
    33b2: if (mf8fb & 0x3 != 0x3) goto L33d4
    33b6: L17 = P7DR
    33bc: if (P7DR <u 0xa) goto L33c6
    33c0: L17 = P7DR + 0xf6
    33c4: goto L33cc
  L33c6:
    33c8: L17 = 0x0
  L33cc:
    33cc: r6 = load_current_average(r6)
    33d0: mf868 = r6l
  L33d4:
    33da: if (mf8fb & 0x3 != 0) goto L3424
    33e2: if (mf8fb <u 0x40) goto L3424
    33e6: mf8fb = 0x0
    33ea: r6 = clear_load_average({r6h:0x0})
    33fc: L16 = mf868 - mf869
    3404: if (w:mf868 - mf869 >s 2) goto L3410
    340e: if (w:L16 >=s 65534) goto L3424
  L3410:
    3414: mf869 = mf868
    3420: r6 = send_word({r5h + 0x62 +C:mf868 + r5h})
  L3424:
    342a: if (mf8fb <u 0x18) goto L343c
    3430: if (mf903 != 0) goto L343c
    3432: P9DR.5 = 0
    3438: mf903 = 0x1
  L343c:
    3442: if (mf8fc <u 0x32) goto L345a
    344a: if (mf8f6 != 0x1) goto L345a
    344e: mf8fc = 0x0
    3452: r6 = filament_monitor({r6h:0x0})
    3456: r6 = filament_break_check(r6)
  L345a:
    346c: return
