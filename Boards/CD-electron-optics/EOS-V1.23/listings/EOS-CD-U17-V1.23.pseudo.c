
// ==== 014c reset vec_RESET  callers: NONE
    0150: r6 = ram_init_wanted(r6)
    0156: if (r6l == 0) goto L015c
    0158: r6 = ram_init({r6h:r6l})
  L015c:
    015c: r6 = main(r6)

// ==== 0160 ram_init  callers: 0158
    0168: r6 = ram_clear(r6)
    0174: r6 = ram_clear(r6)
    0184: r6 = ram_copy(r6)
    0194: r6 = ram_copy(r6)
    01a0: r5 = 0x93be
  L01a0:
    01a2: if (r5 == r4) goto L01ae
    01a8: r6 = ram_clear(r6)
    01ac: goto L01a0
  L01ae:
    01ba: r6 = ram_copy(r6)
    01be: return

// ==== 01c0 ram_copy  callers: 0184 0194 01ba
  L01c0:
    01c2: if (r1 == r0) goto L01d6
    01c6: *(r2) = *(r0)
    01ca: goto L01c0

// ==== 01cc ram_clear  callers: 0168 0174 01a8
  L01ce:
    01d0: if (r1 == r0) goto L01d6
    01d2: *--r1 = r2l
    01d4: goto L01ce
  L01d6:
    01d6: return

// ==== 01d8 mul16  callers: 6022 5f44 7d1a 7c42 3d54 64f2 303e 4a48 4946
    01ea: return

// ==== 0266 udiv16  callers: 8eba 1f76 1f96 5ffa 6056 5f10 5f2a 5f5a 3d78 4768
    0268: if (r5h != 0x0) goto L027e
    027c: return
    027e: r5l = hi(({hi(r6h /% r5l):r6l}) /% r5l)
    027e: r6l = lo(({hi(r6h /% r5l):r6l}) /% r5l)
    027e: r6h = lo(r6h /% r5l)
  L027e:
    028a: r5l = r6h
  L028a:
    0292: if ({rotxl(r5h):rotxl(r5l)} - r3 >=u 0) goto L0296
    0296: r6l = rotxl(r6l)
  L0296:
    0298: if (r0l - 1 != 0) goto L028a
    02a4: return

// ==== 02a6 mul32  callers: 91c8 91ec 921a 9248 90d0 90fc 9122 9158 8fe8 900c 903a 9068 8ef0 8f1c 8f42 8f78 882c 8874 1fb8 1fdc 8548 85d4 8592 5fb2 6036 3d14 3d38 3db6 651e 6238 6278 376e 3794 3706 34e8 350e 3480 3262 3288 31fa
    02f2: return

// ==== 0300 umod32  callers: 9224 9252 912c 9162 9044 9072 8f4c 8f82
    0300: r6 = udiv32(r6)
    0308: return

// ==== 0316 sdiv32  callers: 6530 377a 34f4 326e
    0318: r6 = make_positive32(r6)
    031a: r6 = udiv32(r6)
    0324: if (L2.bit7 == 0) goto L0336
    0336: r6l = not(r6l) + 0x1
    0336: r6h = not(r6h) + 0x0 +C
  L0336:
    0336: return

// ==== 0344 smod32  callers: 654c 37a0 351a 3294
    0348: r6 = make_positive32(r6)
    034a: r6 = udiv32(r6)
    0354: if (L2.bit7 == 0) goto L0366
  L0366:
    036a: return

// ==== 036c make_positive32  callers: 0348 0318
    036c: if (? >=s0: ?) goto L037e
  L037e:
    0380: if (r3h.bit7 == 0) goto L03a0
    039a: B0 = {bnot(hi(B0),#7):lo(B0)}
  L03a0:
    03a0: return

// ==== 03ae udiv32  callers: 91d2 91f6 0300 90da 9106 8ff2 9016 8efa 8f26 8838 889c 8618 5fbc 3d20 3d42 3dc0 034a 031a 6244 629e 370e 3488 3202 25ca 2612 2660 26aa
    03b0: if (r3h != 0x0) goto L0416
    03b4: if (r3l != 0x0) goto L0416
    03b8: if (r4h != 0x0) goto L03da
    03d8: return
    03da: r5l = lo(({hi({r3h:r5h} /% r4l):r5l}) /% r4l)
    03da: r6h = lo(({hi(({hi({r3h:r5h} /% r4l):r5l}) /% r4l):r6h}) /% r4l)
    03da: r6l = lo(({hi(({hi(({hi({r3h:r5h} /% r4l):r5l}) /% r4l):r6h}) /% r4l):r6l}) /% r4l)
  L03da:
  L03e6:
    03f0: if (rotxl(r4h) >=u 0) goto L03f8
    03f4: asm: andc #hfe,ccr
    03f6: r6l = rotxl(r6l)
    03f6: r5l = rotxl(r5l)
    03f6: goto L03fe
    03f8: r6l = rotxl(r6l)
    03f8: r6h = rotxl(r6h)
    03f8: r5l = rotxl(r5l)
  L03f8:
    03fa: if (r4 - r2 >=u 0) goto L03fe
  L03fe:
    0400: if (r1l - 1 != 0) goto L03e6
    0414: return
    0416: r6l = not(rotxl(r6l))
    0416: r6h = not(rotxl(r6h))
    0416: r5l = not(rotxl(r5l))
  L0416:
  L0426:
    0438: if (w:w:{rotxl(r4h):rotxl(r4l)} - r2 >=u 0) goto L0440
    0440: r6l = rotxl(r6l)
    0440: r6h = rotxl(r6h)
  L0440:
    0442: if (r5l - 1 != 0) goto L0426
    0454: return

// ==== 0456 float_mul  callers: 7540 75d8 764a 7746 77de 7850 203a 8368 82c4 81fa 5fd6
    0458: if (r5 != 0) goto L045e
    045a: goto L0540
  L045e:
    0460: if (r3 != 0) goto L0466
    0462: goto L0540
  L0466:
    0470: r6 = float_unpack_a(r6)
    0478: if (r2h + 0x81 <u 0) goto L0484
    047e: if (r0h - (neg(r2h + 0x81)) >=u 0) goto L048c
    0480: goto L0536
  L0484:
    0486: if (r0h + r2h >=u 0) goto L048c
    0488: goto L0518
  L048c:
    04da: if (((((((hi(r5l * r3l)) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C.bit7 == 0) goto L04e2
    04de: if (r0h + 0x1 <u 0) goto L0518
    04e0: r5l = ((((((lo(r5l * r3l)) + (hi(r3l * hi(r6))) +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + (hi(lo(pop) * r4h)) +C
    04e0: r6l = lo(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))
    04e0: goto L04f2
    04e2: r5l = ((((((lo(r5l * r3l)) + (hi(r3l * hi(r6))) +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + (hi(lo(pop) * r4h)) +C
    04e2: r6l = lo(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))
    04e2: r6h = (hi(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))) + (lo(lo(pop) * r4h))
  L04e2:
    04e4: if (r0h == 0) goto L0536
    04f2: r6l = rotxl(r6l)
    04f2: r6h = rotxl(r6h)
    04f2: r5l = rotxl(r5l)
  L04f2:
    0500: if (r6l.bit7 == 0) goto L0520
    0502: r6l = r6h
    0502: r6h = r5l
    0502: r5l = r5h
  L0502:
    0504: if (r6l.bit0 != 0) goto L050c
  L050a:
    050a: if (? == ?) goto L0520
  L050c:
    0512: if (r6l + 0x1 >=u 0) goto L0520
    0516: if (r0h + 0x1 >=u 0) goto L0520
  L0518:
    0520: r5 = 0x7fff
    0520: r6 = 0xffff
  L0520:
    0522: asm: bld #0,r0l
    0526: asm: bst #7,r5l
    0534: return
  L0536:
  L0540:
    0548: return

// ==== 0556 float_div  callers: 755e 75f6 7672 7764 77fc 7878
    0558: if (r5 == 0) goto L0540
    055c: if (r3 != 0) goto L0568
    0566: return
  L0568:
    0572: r6 = float_unpack_a(r6)
    057a: if (r2h + 0x81 <u 0) goto L0584
    0580: if (r0h + (neg(r2h + 0x81)) >=u 0) goto L0588
    0582: goto L0518
  L0584:
    0586: if (r0h - r2h <=u 0) goto L0536
  L0588:
    058a: if (r4 == 0) goto L05f8
    0598: if (w:w:r6 - r4 >=u 0) goto L05ac
    059c: if (r0h + 0xff == 0) goto L0536
  L05ac:
  L05b8:
    05be: if (w:w:r2 - r4 >=u 0) goto L05c6
  L05c6:
    05d6: if (r0l - 1 != 0) goto L05b8
    05e6: if (w:w:{rotxl(r2h):shll(r2l)} - r4 >=u 0) goto L05ec
    05e8: r6l = not(rotxl(r6l))
    05e8: r5l = not(rotxl(r5l))
    05e8: goto L0520
    05ec: r6l = not(rotxl(r6l))
    05ec: r6h = not(rotxl(r6h))
    05ec: r5l = not(rotxl(r5l))
  L05ec:
    05ec: if (? == ?) goto L05f2
    05ee: goto L050c
  L05f2:
    05f4: goto L050a
  L05f8:
    0612: if (lo(r5 /% r3l).bit0 != 0) goto L062c
    0616: if (r0h + 0xff != 0) goto L061c
    0618: goto L0536
    061c: r5l = lo(({hi(r5 /% r3l):r6h}) /% r3l)
  L061c:
    0622: if ((r1h - r3l) + r1h <u 0) goto L0628
    0624: goto L0520
  L0628:
    0628: goto L0502
  L062c:
    0634: if (rotxr(r6l) <u 0) goto L063a
    0636: r5l = rotxr(r5l)
    0636: r6l = rotxr(r6l)
    0636: goto L0520
    063a: r5l = rotxr(r5l)
    063a: r6h = rotxr(r6h)
    063a: r6l = rotxr(r6l)
  L063a:
    063a: goto L0502

// ==== 063e float_unpack_a  callers: 0572 0470
    0640: asm: bld #7,r2l

// ==== 064c float_unpack_b  callers: 075c
    064e: asm: bld #7,r0l
    065a: return

// ==== 0758 float_to_long  callers: 7562 75fa 7676 7768 7800 787c 836c 82c8 81fe 5fda
    075c: r6 = float_unpack_b(r6)
    0762: if (r0h >=u 0x7f) goto L076c
    0768: goto L0540
  L076c:
    076e: if (r0h >u 0x9e) goto L0790
    0774: if (r0h - 0x96 <s0: 0) goto L0784
  L0776:
    0776: if (? == ?) goto L0798
    0782: r6l = shll(r6l)
    0782: r5l = rotxl(r5l)
    0782: goto L0776
    0784: r6l = shll(r6l)
    0784: r6h = rotxl(r6h)
    0784: r5l = rotxl(r5l)
  L0784:
    078c: if (r0h + 0x1 != 0) goto L0784
    078e: r5l = shlr(r5l)
    078e: r6l = rotxr(r6l)
    078e: goto L0798
  L0790:
    0798: r5 = 0x7fff
    0798: r6 = 0xffff
  L0798:
    079a: if (r0l.bit0 == 0) goto L07ac
    07ac: r6l = not(r6l) + 0x1
    07ac: r6h = not(r6h) + 0x0 +C
  L07ac:
    07b2: return

// ==== 07b4 long_to_float  callers: 753c 75d4 7630 7646 7666 7742 77da 7836 784c 786c
    07b6: if (r5 >=s0: 0) goto L07d2
    07ce: r6l = not(r6l) + 0x1
    07ce: r5l = not(lo(r5)) + 0x0 +C
    07ce: goto L07e0

// ==== 07d0 ulong_to_float  callers: 752a 7552 75be 75ea 7730 7758 77c4 77f0 202e 5fca
  L07d2:
    07d2: if (? != ?) goto L07da
    07d6: if (r6 != 0) goto L07da
    07d8: return
  L07da:
  L07e0:
    07e2: if (r5h != 0x0) goto L07fe
    07e6: if (r5l >=u 0x80) goto L07fe
  L07e8:
    07f0: if (rotxl(r5l) >=s0: 0) goto L07e8
    07f2: r6l = shll(r6l)
    07f2: r5l = rotxl(r5l)
    07f2: goto L0802
    07f4: r6l = shll(r6l)
    07f4: r6h = rotxl(r6h)
    07f4: r5l = rotxl(r5l)
  L07f4:
    07fe: r5l = rotxr(r5l)
    07fe: r6h = rotxr(r6h)
    07fe: r6l = rotxr(r6l)
  L07fe:
    0800: if (r5h != 0x0) goto L07f4
  L0802:
    0808: asm: bst #7,r5l
    0810: return

// ==== 0812 ram_init_wanted  callers: 0150
    0814: return

// ==== 0818 tmr0_init  callers: 50ee
    082a: TMR0_TCR = Al
    0830: TMR0_TCSR = B0l
    0836: TMR0_TCNT = B1l
    083c: TMR0_TCORA = B2l
    0842: TMR0_TCORB = B3l
    0852: return

// ==== 0854 unused_timer_a_variant  callers: NONE
    0866: L16 = 0x0
    086c: if (B1 == 0) goto L08b4
    0872: if (mf7d0.w == 0) goto L087a
    0878: if (w:mf7d0.w != 255) goto L08b2
  L087a:
    087c: L16 = 0x1
    087e: asm: orc #h80,ccr
    0880: TMR0_TCR.6 = 0
    0888: ta_period.w = B0
    0890: mf7ce.w = 0x1
    0898: mf7d0.w = B1
    08a0: mf7d2.w = A
    08a4: TMR0_TCSR.6 = 0
    08a8: asm: andc #h7f,ccr
    08ac: TMR0_TCNT = 0x0
    08ae: TMR0_TCR.6 = 1
  L08b2:
    08b2: goto L08c6
  L08b4:
    08b6: L16 = 0x1
    08ba: mf7d0.w = 0x0
    08be: asm: orc #h80,ccr
    08c0: TMR0_TCR.6 = 0
    08c4: asm: andc #h7f,ccr
  L08c6:
    08d8: return

// ==== 08da timer_a_start  callers: 686e 6894
    08ec: L16 = 0x0
    08f2: if (B1 == 0) goto L092e
    08f6: L16 = 0x1
    08f8: asm: orc #h80,ccr
    08fa: TMR0_TCR.6 = 0
    0902: ta_period.w = B0
    090a: mf7ce.w = 0x1
    0912: mf7d0.w = B1
    091a: mf7d2.w = A
    091e: TMR0_TCSR.6 = 0
    0922: asm: andc #h7f,ccr
    0926: TMR0_TCNT = 0x0
    0928: TMR0_TCR.6 = 1
    092c: goto L0940
  L092e:
    0930: L16 = 0x1
    0934: mf7d0.w = 0x0
    0938: asm: orc #h80,ccr
    093a: TMR0_TCR.6 = 0
    093e: asm: andc #h7f,ccr
  L0940:
    0952: return

// ==== 0954 tmr0a_isr vec_CMI0A  callers: NONE
    096e: if (ta_period.w >s mf7ce.w) goto L099e
    0974: r6 = *mf7d2.w(mf7d2.w)
    097e: if (w:mf7d0.w >=s 255) goto L0994
    0986: mf7d0.w = mf7d0.w - 1
    098c: if (mf7d0.w - 1 != 0) goto L0994
    098e: asm: orc #h80,ccr
    0990: TMR0_TCR.6 = 0
  L0994:
    0998: mf7ce.w = 0x1
    099c: goto L09a4
  L099e:
    09a0: mf7ce.w = r5 + 1
  L09a4:
    09a4: asm: orc #h80,ccr
    09a6: TMR0_TCSR.6 = 0
    09aa: asm: andc #h7f,ccr
    09bc: return

// ==== 09be timer_b_start  callers: 8d12 8d2a 8d48 45ea 4602 27c8 414a
    09d0: L16 = 0x0
    09d6: if (B1 == 0) goto L0a1e
    09dc: if (mf7d8.w == 0) goto L09e4
    09e2: if (w:mf7d8.w != 255) goto L0a1c
  L09e4:
    09e6: L16 = 0x1
    09e8: asm: orc #h80,ccr
    09ea: TMR0_TCR.7 = 0
    09f2: tb_period.w = B0
    09fa: mf7d6.w = 0x1
    0a02: mf7d8.w = B1
    0a0a: mf7da.w = A
    0a0e: TMR0_TCSR.7 = 0
    0a12: asm: andc #h7f,ccr
    0a16: TMR0_TCNT = 0x0
    0a18: TMR0_TCR.7 = 1
  L0a1c:
    0a1c: goto L0a30
  L0a1e:
    0a20: L16 = 0x1
    0a24: mf7d8.w = 0x0
    0a28: asm: orc #h80,ccr
    0a2a: TMR0_TCR.7 = 0
    0a2e: asm: andc #h7f,ccr
  L0a30:
    0a42: return

// ==== 0a44 unused_timer_b_restart  callers: NONE
    0a56: L16 = 0x0
    0a5c: if (B1 == 0) goto L0a9a
    0a60: L16 = 0x1
    0a62: asm: orc #h80,ccr
    0a64: TMR0_TCR.7 = 0
    0a68: asm: andc #h7f,ccr
    0a6e: tb_period.w = B0
    0a76: mf7d6.w = 0x1
    0a7e: mf7d8.w = B1
    0a86: mf7da.w = A
    0a8a: TMR0_TCSR.7 = 0
    0a8e: asm: andc #h7f,ccr
    0a92: TMR0_TCNT = 0x0
    0a94: TMR0_TCR.7 = 1
    0a98: goto L0aac
  L0a9a:
    0a9c: L16 = 0x1
    0aa0: mf7d8.w = 0x0
    0aa4: asm: orc #h80,ccr
    0aa6: TMR0_TCR.7 = 0
    0aaa: asm: andc #h7f,ccr
  L0aac:
    0abe: return

// ==== 0ac0 tmr0b_isr vec_CMI0B  callers: NONE
    0ada: if (tb_period.w >s mf7d6.w) goto L0b00
    0ae0: r6 = *mf7da.w(mf7da.w)
    0aea: if (w:mf7d8.w >=s 255) goto L0af6
    0af2: mf7d8.w = mf7d8.w - 1
  L0af6:
    0afa: mf7d6.w = 0x1
    0afe: goto L0b06
  L0b00:
    0b02: mf7d6.w = r5 + 1
  L0b06:
    0b0a: if (mf7d8.w != 0) goto L0b12
    0b0c: asm: orc #h80,ccr
    0b0e: TMR0_TCR.7 = 0
  L0b12:
    0b12: asm: orc #h80,ccr
    0b14: TMR0_TCSR.7 = 0
    0b18: asm: andc #h7f,ccr
    0b2a: return

// ==== 0b2c tmr1_init  callers: 510e
    0b3e: TMR1_TCR = Al
    0b44: TMR1_TCSR = B0l
    0b4a: TMR1_TCNT = B1l
    0b50: TMR1_TCORA = B2l
    0b56: TMR1_TCORB = B3l
    0b66: return

// ==== 0b68 unused_timer_c_variant  callers: NONE
    0b7a: L16 = 0x0
    0b80: if (B1 == 0) goto L0bc8
    0b86: if (mf7e0.w == 0) goto L0b8e
    0b8c: if (w:mf7e0.w != 255) goto L0bc6
  L0b8e:
    0b8e: asm: orc #h80,ccr
    0b90: TMR1_TCR.6 = 0
    0b98: tc_period.w = B0
    0ba0: mf7de.w = 0x1
    0ba8: mf7e0.w = B1
    0bb0: mf7e2.w = A
    0bb4: TMR1_TCSR.6 = 0
    0bb8: asm: andc #h7f,ccr
    0bbc: TMR1_TCNT = 0x0
    0bbe: TMR1_TCR.6 = 1
    0bc4: L16 = 0x1
  L0bc6:
    0bc6: goto L0bda
  L0bc8:
    0bca: mf7e0.w = 0x0
    0bce: asm: orc #h80,ccr
    0bd0: TMR1_TCR.6 = 0
    0bd4: asm: andc #h7f,ccr
    0bd8: L16 = 0x1
  L0bda:
    0bec: return

// ==== 0bee timer_c_start  callers: 6770
    0c00: L16 = 0x0
    0c06: if (B1 == 0) goto L0c42
    0c08: asm: orc #h80,ccr
    0c0a: TMR1_TCR.6 = 0
    0c12: tc_period.w = B0
    0c1a: mf7de.w = 0x1
    0c22: mf7e0.w = B1
    0c2a: mf7e2.w = A
    0c2e: TMR1_TCSR.6 = 0
    0c32: asm: andc #h7f,ccr
    0c36: TMR1_TCNT = 0x0
    0c38: TMR1_TCR.6 = 1
    0c3e: L16 = 0x1
    0c40: r6l = 0x1
    0c40: goto L0c54
  L0c42:
    0c44: mf7e0.w = 0x0
    0c48: asm: orc #h80,ccr
    0c4a: TMR1_TCR.6 = 0
    0c4e: asm: andc #h7f,ccr
    0c52: L16 = 0x1
    0c54: r6h = 0x0
    0c54: r6l = 0x1
  L0c54:
    0c64: return

// ==== 0c66 tmr1a_isr vec_CMI1A  callers: NONE
    0c80: if (tc_period.w >s mf7de.w) goto L0cb0
    0c86: r6 = *mf7e2.w(mf7e2.w)
    0c90: if (w:mf7e0.w >=s 255) goto L0ca6
    0c98: mf7e0.w = mf7e0.w - 1
    0c9e: if (mf7e0.w - 1 != 0) goto L0ca6
    0ca0: asm: orc #h80,ccr
    0ca2: TMR1_TCR.6 = 0
  L0ca6:
    0caa: mf7de.w = 0x1
    0cae: goto L0cb6
  L0cb0:
    0cb2: mf7de.w = r5 + 1
  L0cb6:
    0cb6: asm: orc #h80,ccr
    0cb8: TMR1_TCSR.6 = 0
    0cbc: asm: andc #h7f,ccr
    0cce: return

// ==== 0cd0 unused_timer_d_variant  callers: NONE
    0ce2: L16 = 0x0
    0ce8: if (B1 == 0) goto L0d30
    0cee: if (mf7e8.w == 0) goto L0cf6
    0cf4: if (w:mf7e8.w != 255) goto L0d2e
  L0cf6:
    0cf6: asm: orc #h80,ccr
    0cf8: TMR1_TCR.7 = 0
    0d00: td_period.w = B0
    0d08: mf7e6.w = 0x1
    0d10: mf7e8.w = B1
    0d18: mf7ea.w = A
    0d1c: TMR1_TCSR.7 = 0
    0d20: asm: andc #h7f,ccr
    0d24: TMR1_TCNT = 0x0
    0d26: TMR1_TCR.7 = 1
    0d2c: L16 = 0x1
  L0d2e:
    0d2e: goto L0d42
  L0d30:
    0d32: mf7e8.w = 0x0
    0d36: asm: orc #h80,ccr
    0d38: TMR1_TCR.7 = 0
    0d3c: asm: andc #h7f,ccr
    0d40: L16 = 0x1
  L0d42:
    0d54: return

// ==== 0d56 timer_d_start  callers: 87a2 6b34 67be 66bc 663e 2542 1e64
    0d68: L16 = 0x0
    0d6e: if (B1 == 0) goto L0daa
    0d70: asm: orc #h80,ccr
    0d72: TMR1_TCR.7 = 0
    0d7a: td_period.w = B0
    0d82: mf7e6.w = 0x1
    0d8a: mf7e8.w = B1
    0d92: mf7ea.w = A
    0d96: TMR1_TCSR.7 = 0
    0d9a: asm: andc #h7f,ccr
    0d9e: TMR1_TCNT = 0x0
    0da0: TMR1_TCR.7 = 1
    0da6: L16 = 0x1
    0da8: r6l = 0x1
    0da8: goto L0dbc
  L0daa:
    0dac: mf7e8.w = 0x0
    0db0: asm: orc #h80,ccr
    0db2: TMR1_TCR.7 = 0
    0db6: asm: andc #h7f,ccr
    0dba: L16 = 0x1
    0dbc: r6h = 0x0
    0dbc: r6l = 0x1
  L0dbc:
    0dcc: return

// ==== 0dce tmr1b_isr vec_CMI1B  callers: NONE
    0de8: if (td_period.w >s mf7e6.w) goto L0e18
    0dee: r6 = *mf7ea.w(mf7ea.w)
    0df8: if (w:mf7e8.w >=s 255) goto L0e0e
    0e00: mf7e8.w = mf7e8.w - 1
    0e06: if (mf7e8.w - 1 != 0) goto L0e0e
    0e08: asm: orc #h80,ccr
    0e0a: TMR1_TCR.7 = 0
  L0e0e:
    0e12: mf7e6.w = 0x1
    0e16: goto L0e1e
  L0e18:
    0e1a: mf7e6.w = r5 + 1
  L0e1e:
    0e1e: asm: orc #h80,ccr
    0e20: TMR1_TCSR.7 = 0
    0e24: asm: andc #h7f,ccr
    0e36: return

// ==== 0e38 frt_init  callers: 513c
    0e4a: FRT_TIER = Al
    0e50: FRT_TCSR = B0l
    0e56: FRCH.w = B1
    0e5a: FRT_TOCR.4 = 0
    0e62: OCRH.w = B2
    0e66: FRT_TOCR.4 = 1
    0e6e: OCRH.w = B3
    0e76: FRT_TCR = B4l
    0e7c: FRT_TOCR = B5l
    0e8c: return

// ==== 0e8e timer_e_start  callers: 8980 684e
    0ea0: L16 = 0x0
    0ea6: if (B1 == 0) goto L0ef0
    0eac: if (mf7f0.w == 0) goto L0eb4
    0eb2: if (w:mf7f0.w != 255) goto L0eee
  L0eb4:
    0eb4: asm: orc #h80,ccr
    0eb6: FRT_TIER.3 = 0
    0ebe: te_period.w = B0
    0ec6: mf7ee.w = 0x1
    0ece: mf7f0.w = B1
    0ed6: mf7f2.w = A
    0eda: FRT_TCSR.3 = 0
    0ede: asm: andc #h7f,ccr
    0ee2: FRCH.w = 0x0
    0ee6: FRT_TIER.3 = 1
    0eec: L16 = 0x1
  L0eee:
    0eee: goto L0f02
  L0ef0:
    0ef2: mf7f0.w = 0x0
    0ef6: asm: orc #h80,ccr
    0ef8: FRT_TIER.3 = 0
    0efc: asm: andc #h7f,ccr
    0f00: L16 = 0x1
  L0f02:
    0f14: return

// ==== 0f16 unused_timer_e_variant  callers: NONE
    0f28: L16 = 0x0
    0f2e: if (B1 == 0) goto L0f6e
    0f30: asm: orc #h80,ccr
    0f32: FRT_TIER.3 = 0
    0f36: asm: andc #h7f,ccr
    0f3c: te_period.w = B0
    0f44: mf7ee.w = 0x1
    0f4c: mf7f0.w = B1
    0f54: mf7f2.w = A
    0f58: FRT_TCSR.3 = 0
    0f5c: asm: andc #h7f,ccr
    0f60: FRCH.w = 0x0
    0f64: FRT_TIER.3 = 1
    0f6a: L16 = 0x1
    0f6c: r6l = 0x1
    0f6c: goto L0f80
  L0f6e:
    0f70: mf7f0.w = 0x0
    0f74: asm: orc #h80,ccr
    0f76: FRT_TIER.3 = 0
    0f7a: asm: andc #h7f,ccr
    0f7e: L16 = 0x1
    0f80: r6h = 0x0
    0f80: r6l = 0x1
  L0f80:
    0f90: return

// ==== 0f92 frt_ocia_isr vec_OCIA  callers: NONE
    0fac: if (te_period.w >s mf7ee.w) goto L0fdc
    0fb2: r6 = *mf7f2.w(mf7f2.w)
    0fbc: if (w:mf7f0.w >=s 255) goto L0fd2
    0fc4: mf7f0.w = mf7f0.w - 1
    0fca: if (mf7f0.w - 1 != 0) goto L0fd2
    0fcc: asm: orc #h80,ccr
    0fce: FRT_TIER.3 = 0
  L0fd2:
    0fd6: mf7ee.w = 0x1
    0fda: goto L0fe2
  L0fdc:
    0fde: mf7ee.w = r5 + 1
  L0fe2:
    0fe2: asm: orc #h80,ccr
    0fe4: FRT_TCSR.3 = 0
    0fe8: asm: andc #h7f,ccr
    0ffa: return

// ==== 0ffc txq_free  callers: 1c84
    1014: if (txq_readpos <=u txq_writepos) goto L101c
    1018: A = txq_readpos - txq_writepos
    101a: r6l = txq_readpos - txq_writepos
    101a: goto L1024
    101c: r6l = txq_readpos - txq_writepos
    101c: r5l = txq_writepos
  L101c:
    1022: A = 0x20 - (r5l - r6l)
    1024: r6l = 0x20 - (r5l - r6l)
  L1024:
    1026: if (r6l != 0) goto L102c
    102a: A = 0x20
  L102c:
    1030: if (A <u 0x2) goto L1038
    1034: A = A + 0xfe
    1036: r6l = A + 0xfe
    1036: goto L103c
  L1038:
    103a: A = 0x0
    103c: r6l = 0x0
  L103c:
    104a: return

// ==== 104c rxq_empty  callers: 1096 566e 5688 56ac 56d0 56f4 5718 5738 5778 57b8 57f2 5828 585e 589e 58d4 5914 5954 5994 59d4 5a14 5a54 5a94 5aca 5b00 5b36 5bb8 3f28
    105c: A = 0xff
    1068: if (rxq_readpos == rxq_good) goto L106e
    106c: A = 0x0
  L106e:
    107e: return

// ==== 1080 rxq_read  callers: 51a8 51e4 5220 525c 5298 52d4 5310 5348 5380 53b8 53e4 5410 5458 54a0 54e8 5530 5578 55c0 5608 5650 567c 5696 56ba 56de 5702 5726 5746 5786 57c6 5800 5836 586c 58ac 58e2 5922 5962 59a2 59e2 5a22 5a62 5aa2 5ad8 5b0e 5b44 5bc6 3f3a
    1094: L18 = 0x0
    1096: r6 = rxq_empty({r6h:0x0})
    109a: L17 = r6l
    10a0: if (r6l == 0) goto L10a6
    10a2: goto L1168
  L10a6:
    10b0: L17 = rxq[rxq_readpos]
  L10b4:
    10bc: if (L18 >=u L17) goto L10f8
    10c8: if (rxq_readpos == rxq_good) goto L10f8
    10cc: rxq_readpos = rxq_readpos + 1
    10d2: if (rxq_readpos + 1 != 0x20) goto L10da
    10d6: rxq_readpos = 0x0
  L10da:
    10ee: *({hi(A) + 0x0 +C:lo(A) + L18}) = rxq[rxq_readpos]
    10f4: L18 = L18 + 1
    10f6: goto L10b4
  L10f8:
    10fe: rxq_readpos = rxq_readpos + 1
    1104: if (rxq_readpos + 1 != 0x20) goto L110c
    1108: rxq_readpos = 0x0
  L110c:
    110e: L18 = 0x1
    1112: L16 = 0x0
  L1116:
    111e: if (L18 >u L17) goto L1166
    1150: ofs12[(L16 + L16) + A].w = {(mffff[{hi(A) + 0x0 +C:lo(A) + L18}]) | 0x0:0x0 | (*({hi(A) + 0x0 +C:lo(A) + L18}))}
    1158: L18 = L18 + 0x2
    1160: L16 = L16 + 1
    1164: goto L1116
  L1166:
    1166: goto L11aa
  L1168:
    116a: L18 = 0x0
  L116c:
    1170: if (L18 >u 0xa) goto L1188
    117e: *({hi(A) + 0x0 +C:lo(A) + L18}) = 0x0
    1184: L18 = L18 + 1
    1186: goto L116c
  L1188:
    118a: L18 = 0x0
  L118c:
    1190: if (L18 >u 0x5) goto L11aa
    119e: ofs12[(L18 + L18) + A].w = 0x0
    11a6: L18 = L18 + 1
    11a8: goto L118c
  L11aa:
    11c0: return

// ==== 11c2 send2  callers: 8d5c 8a82 8ac2 8afe 8a26 8a3c 89ec 88d8 8940 5eca 81b4 81c2 7bbe 6f42 6f76 6eec 6dba 6a8a 3e7c 3efc 3e34 6996 675c 6818 68b0 62c8 5094 5bb0 23ae 2304 4598 1e16 1e2c 2ac4 2a1a 2970 28c6 460e 2c68 2c9c 2c18 2bd2 2b5a 27d4 26d2
    11d8: L17 = A
    11e0: L16 = Al
    11ec: r6 = send_raw({hi(r7 + 1):0x2}, r7 + 1)
    11f2: L18 = r6l
    1206: return

// ==== 1208 serial_init_addr  callers: 3f20
    1216: asm: orc #h80,ccr
    121c: own_node = Al
    1222: next_node = 0x0
    1228: SMR0 = 0x2
    122c: BRR0 = 0x1
    1232: if (SSR0 & 0xf8 == 0) goto L123e
    1236: Al = RDR0
    123c: SSR0 = 0x87
  L123e:
    1240: rxq_writepos = 0x0
    1244: bus_index2 = 0x0
    1248: rxq_readpos = 0x0
    124c: rxq_good = 0x0
    1250: txq_readpos = 0x0
    1254: txq_writepos = 0x0
    125a: rx_len = 0xff
    1260: bus_state = 0xfa
    126a: if (own_node != 0x20) goto L1280
    1272: P2DR = (P2DR & 0x3f) | 0x40
    1276: bus_dir = 0x0
    127a: bus_silence = 0x0
    127e: goto L1290
  L1280:
    1284: P2DR = P2DR & 0x3f
    1288: bus_dir = 0x1
    128c: bus_silence = 0x1
  L1290:
    1292: SCR0 = 0xf0
    1294: asm: andc #h7f,ccr
    12a4: return

// ==== 12a6 unused_empty  callers: NONE
    12c2: return

// ==== 12c4 serial_tx_isr vec_TXI0  callers: NONE
    12d6: L16 = 0x0
    12d8: SCR0.7 = 0
    12e0: if (bus_dir != 0) goto L12e6
    12e2: goto L13d8
  L12e6:
    12ea: P2DR = P2DR & 0x3f
    12ec: SCR0.4 = 1
    12f6: bus_silence = bus_silence - 1
    12fc: if (bus_silence - 1 == 0) goto L1302
    12fe: goto L13cc
  L1302:
    1304: bus_dir = 0x0
    130e: if (bus_state != 0xf0) goto L1322
    1314: txq_readpos = bus_index2
    131a: bus_state = 0xfc
    131e: goto L13b8
    1322: r6l = 0xfc
  L1322:
    1324: if (r6l != 0xfe) goto L1330
    1328: bus_state = 0xfa
    132c: goto L13b8
    1330: r6l = 0xfa
  L1330:
    1332: if (r6l != 0xf3) goto L1358
    133a: token_tries = token_tries + 1
    1340: if (token_tries + 1 <=u 0xa) goto L1350
    1344: bus_state = 0xfa
    134a: token_tries = 0x1
    134e: goto L1356
  L1350:
    1352: bus_state = 0xfc
  L1356:
    1356: goto L13b8
  L1358:
    135a: if (r6l != 0xfb) goto L139e
    1362: if (next_node <=u 0x5f) goto L137e
    1366: bus_state = 0xfe
    136c: next_node = 0x0
    1372: token_tries = 0x1
    1378: bus_index = 0x0
    137c: goto L139c
    137e: r6l = 0x0
  L137e:
    1380: if (r6l != 0) goto L139c
    1384: bus_echo = 0xff
    138a: bus_state = 0xfa
    1390: next_node = 0x0
    1394: bus_index = 0x0
    1398: bus_index2 = 0x0
  L139c:
    139c: goto L13b8
  L139e:
    13a0: bus_echo = 0xff
    13a6: bus_state = 0xfa
    13ac: next_node = 0x0
    13b0: bus_index = 0x0
    13b4: bus_index2 = 0x0
  L13b8:
    13ba: rx_len = 0xff
    13c2: rxq_writepos = rxq_good
    13c8: bus_sum = 0x0
  L13cc:
    13ce: TDR0 = L16
    13d0: SCR0.7 = 1
    13d4: goto L16c8
  L13d8:
    13dc: if (bus_silence != 0) goto L13fe
    13de: SCR0.4 = 0
    13e4: bus_step = 0x0
    13ee: bus_silence = bus_silence + 1
    13f4: TDR0 = L16
    13f6: SCR0.7 = 1
    13fa: goto L16c8
    13fe: r6l = L16
  L13fe:
    1400: if (r6l >u 0x2) goto L1406
    1402: goto L15c8
  L1406:
    1408: if (r6l <=u 0x3) goto L140e
    140a: goto L15c8
  L140e:
    1414: P2DR = (P2DR & 0x3f) | 0x40
    141c: if (bus_state != 0xfe) goto L1480
    1428: L16 = bus_nodes[bus_index]
    1432: bus_echo = bus_nodes[bus_index]
    143e: if (bus_nodes[bus_index] != 0) goto L1458
    1442: L16 = 0xfe
    1446: bus_state = 0xfc
    144c: bus_silence = 0x0
    1452: token_tries = 0x1
    1456: goto L147c
  L1458:
    145c: if (bus_step != 0) goto L1472
    1464: bus_silence = bus_silence - 1
    146e: bus_index = bus_index + 1
  L1472:
    1478: bus_step = bus_step + 1
  L147c:
    147c: goto L15b2
  L1480:
    1482: if (r6l != 0xfb) goto L14e0
    1488: if (bus_step != 0) goto L149a
    1490: bus_silence = bus_silence - 1
    1496: L16 = 0xfb
    1498: goto L14d2
  L149a:
    14a4: if (bus_nodes[bus_index] != 0) goto L14c2
    14ac: L16 = next_node + 0x21
    14b4: next_node = next_node + 1
    14ba: if (next_node + 1 <=u 0x5f) goto L14c0
    14be: L16 = 0xfd
  L14c0:
    14c0: goto L14d2
  L14c2:
    14ca: L16 = bus_nodes[r6l]
    14ce: bus_index = r6l + 1
  L14d2:
    14d8: bus_step = bus_step + 1
    14dc: goto L15b2
    14e0: r6l = bus_step + 1
  L14e0:
    14e2: if (r6l == 0xfd) goto L14e8
    14e6: if (r6l != 0xf5) goto L14f2
  L14e8:
    14ec: L16 = own_node
    14ee: goto L15b2
    14f2: r6l = own_node
  L14f2:
    14f4: if (r6l != 0xfa) goto L14fe
    14f8: L16 = 0xfa
    14fa: goto L15b2
    14fe: r6l = 0xfa
  L14fe:
    1500: if (r6l != 0xfc) goto L150c
    1506: L16 = next_node
    1508: goto L15b2
    150c: r6l = next_node
  L150c:
    150e: if (r6l == 0xf1) goto L1514
    1510: goto L15aa
  L1514:
    151a: bus_silence = bus_silence - 1
    1522: if (bus_step != 0) goto L1544
    1526: L16 = 0xf1
    1534: bus_index = txq[txq_readpos] + 0x2
    1538: bus_index2 = txq_readpos
    153e: bus_sum = 0x0
    1542: goto L1594
  L1544:
    1548: if (bus_index == 0) goto L157e
    155a: bus_sum = txq[bus_index2] + bus_sum
    1566: L16 = txq[bus_index2]
    156e: bus_index2 = bus_index2 + 1
    1574: if (bus_index2 + 1 <u 0x20) goto L157c
    1578: bus_index2 = 0x0
  L157c:
    157c: goto L1594
  L157e:
    1588: L16 = 0x0 - bus_sum
    1590: bus_silence = bus_silence + 1
  L1594:
    159a: bus_step = bus_step + 1
    15a4: bus_index = bus_index - 1
    15a8: goto L15b2
    15aa: r6l = bus_index - 1
  L15aa:
    15ac: if (r6l != 0xf9) goto L15b2
    15b0: L16 = 0xf9
  L15b2:
    15b8: bus_silence = bus_silence + 1
    15be: TDR0 = L16
    15c0: SCR0.7 = 1
    15c4: goto L16c8
    15c8: r6l = L16
  L15c8:
    15ca: bus_silence = r6l + 1
    15d0: if (r6l + 1 >u 0x5) goto L15d6
    15d2: goto L16c0
  L15d6:
    15da: P2DR = P2DR & 0x3f
    15e2: if (bus_state != 0xfa) goto L1642
    15ea: if (own_node != 0x20) goto L162a
    15ee: bus_silence = 0x0
    15f2: bus_dir = 0x0
    15fa: if (token_tries != 0) goto L160a
    15fe: bus_state = 0xfb
    1604: bus_index = 0x1
    1608: goto L1628
    160a: r6l = 0x1
  L160a:
    160c: token_tries = r6l + 1
    1612: if (r6l + 1 <=u 0xa) goto L161c
    1616: token_tries = 0x0
    161a: goto L1628
  L161c:
    161e: bus_state = 0xfe
    1624: bus_index = 0x0
  L1628:
    1628: goto L1636
  L162a:
    162c: bus_dir = 0x1
    1632: bus_silence = 0x66
  L1636:
    1638: next_node = 0x0
    163c: SCR0.7 = 1
    1640: goto L16ba
    1642: r6l = 0x0
  L1642:
    1644: if (r6l != 0xfb) goto L1658
    1648: bus_silence = 0xc
    164e: bus_dir = 0x1
    1652: SCR0.7 = 1
    1656: goto L16ba
    1658: r6l = 0x1
  L1658:
    165a: if (r6l != 0xfe) goto L166e
    165e: bus_silence = 0x34
    1664: bus_dir = 0x1
    1668: SCR0.7 = 1
    166c: goto L16ba
    166e: r6l = 0x1
  L166e:
    1670: if (r6l != 0xfc) goto L168a
    1674: bus_state = 0xf3
    167a: bus_dir = 0x1
    1680: bus_silence = 0xc
    1684: SCR0.7 = 1
    1688: goto L16ba
    168a: r6l = 0xc
  L168a:
    168c: if (r6l != 0xf1) goto L16a6
    1690: bus_silence = 0xc
    1696: bus_state = 0xf0
    169c: bus_dir = 0x1
    16a0: SCR0.7 = 1
    16a4: goto L16ba
    16a6: r6l = 0x1
  L16a6:
    16a8: if (r6l != 0xf9) goto L16b6
    16ac: bus_state = 0xf3
    16b0: SCR0.4 = 1
    16b4: goto L16ba
  L16b6:
    16b6: SCR0.4 = 1
  L16ba:
    16bc: TDR0 = L16
    16be: goto L16c8
  L16c0:
    16c2: TDR0 = L16
    16c4: SCR0.7 = 1
  L16c8:
    16c8: asm: orc #h80,ccr
    16ca: SSR0.7 = 0
    16ce: asm: andc #h7f,ccr
    16e0: return

// ==== 16e2 serial_rx_isr vec_ERI0  callers: NONE
    16f8: rxq[rxq_writepos] = RDR0
    1700: if (SSR0 & 0x38 == 0) goto L171a
    1706: SSR0 = SSR0 & 0xc7
    170e: rxq_writepos = rxq_good
    1716: rxq[rxq_good] = 0x0
  L171a:
    171a: SSR0.6 = 0
    172c: bus_sum = rxq[{r6h:rxq_writepos}] + bus_sum
    1734: if (bus_dir == 0) goto L1740
    173c: bus_silence = bus_silence + 1
  L1740:
    174a: if (rxq_writepos == rxq_good) goto L1750
    174c: goto L1ac4
  L1750:
    1756: if (rx_len == 0xff) goto L175c
    1758: goto L1ac4
  L175c:
    1764: if (rxq[{r6h:rxq_writepos}] != 0) goto L176a
    1766: goto L1ac4
  L176a:
    176c: bus_sum = 0x0
    1772: bus_silence = 0x34
    1778: bus_dir = 0x1
    1786: if (rxq[{r6h:rxq_writepos}] != 0xfa) goto L17d8
    178e: if (bus_state == 0xf4) goto L17d8
    1792: next_node = 0x0
    1796: bus_index = 0x0
    179a: bus_index2 = 0x0
    17a4: if (own_node != 0x20) goto L17c0
    17a8: bus_silence = 0x0
    17ac: bus_dir = 0x0
    17b2: bus_state = 0xfa
    17b8: TDR0 = 0x0
    17ba: SCR0.7 = 1
    17be: goto L17d4
  L17c0:
    17c4: if (token_tries != 0) goto L17ce
    17c8: bus_state = 0xf5
    17cc: goto L17d4
  L17ce:
    17d0: bus_state = 0xfd
  L17d4:
    17d4: goto L1ac4
  L17d8:
    17de: if (bus_state != 0xf3) goto L1838
    17ee: if (rxq[{r6h:rxq_writepos}] != own_node) goto L181c
    17fa: if (txq_readpos != txq_writepos) goto L1804
    17fe: bus_state = 0xfc
    1802: goto L180a
  L1804:
    1806: bus_state = 0xf1
  L180a:
    180c: bus_silence = 0x0
    1810: bus_dir = 0x0
    1814: TDR0 = 0x0
    1816: SCR0.7 = 1
    181a: goto L182e
  L181c:
    1826: if (rxq[{r6h:rxq_writepos}] != 0xf1) goto L182e
    182a: bus_state = 0xf4
  L182e:
    1830: token_tries = 0x1
    1834: goto L1ac4
    1838: r6l = 0x1
  L1838:
    183a: if (r6l != 0xfd) goto L189e
    184a: if (rxq[{r6h:rxq_writepos}] != own_node) goto L186e
    1856: if (bus_index2 == own_node) goto L186c
    185a: bus_silence = 0x0
    185e: bus_dir = 0x0
    1862: bus_index2 = own_node
    1866: TDR0 = 0x0
    1868: SCR0.7 = 1
  L186c:
    186c: goto L189a
  L186e:
    1878: if (rxq[{r6h:rxq_writepos}] != 0xfe) goto L1882
    187c: bus_state = 0xf3
    1880: goto L189a
  L1882:
    188c: if (bus_index2 == own_node) goto L189a
    1896: next_node = rxq[{r6h:rxq_writepos}]
  L189a:
    189a: goto L1ac4
  L189e:
    18a0: if (r6l != 0xf5) goto L1910
    18ac: if (rxq[{r6h:rxq_writepos}] != 0xfb) goto L18be
    18b4: if (bus_index == 0xfd) goto L18be
    18b8: bus_index = 0xfb
    18bc: goto L18f4
  L18be:
    18c4: if (bus_index != 0xfb) goto L18f4
    18c8: bus_index = 0x0
    18da: if (rxq[{r6h:rxq_writepos}] != own_node) goto L18f4
    18de: bus_silence = 0x0
    18e2: bus_dir = 0x0
    18e8: bus_index = 0xfd
    18ee: TDR0 = 0x0
    18f0: SCR0.7 = 1
  L18f4:
    18fe: if (rxq[{r6h:rxq_writepos}] != 0xfd) goto L190c
    1902: bus_state = 0xfd
    1908: token_tries = 0x1
  L190c:
    190c: goto L1ac4
  L1910:
    1912: if (r6l != 0xfb) goto L197e
    1918: if (next_node == 0) goto L1952
    192e: if ({r6h:rxq[{r6h:rxq_writepos}]} != {0x0 + 0x0 +C:next_node + 0x20}) goto L1950
    193e: bus_nodes[{r6h:bus_index}] = rxq[rxq_writepos]
    1946: bus_index = bus_index + 1
    194c: bus_nodes[bus_index + 1] = 0x0
  L1950:
    1950: goto L1970
  L1952:
    1964: if (bus_step[{r6h:bus_index}] == rxq[{r6h:rxq_writepos}]) goto L1970
    196c: bus_index = bus_index - 1
  L1970:
    1972: bus_silence = 0x0
    1976: bus_dir = 0x0
    197a: goto L1ac4
    197e: r6l = 0x0
  L197e:
    1980: if (r6l != 0xf0) goto L1996
    1984: bus_state = 0xfc
    198a: bus_silence = 0x0
    198e: bus_dir = 0x0
    1992: goto L1ac4
    1996: r6l = 0x0
  L1996:
    1998: if (r6l != 0xf4) goto L19c4
    19a4: rx_left = rxq[{r6h:rxq_writepos}] + 0x1
    19b0: rx_len = rxq[rxq_writepos]
    19bc: bus_sum = rxq[rxq_writepos] + bus_sum
    19c0: goto L1ac4
    19c4: r6l = rxq[rxq_writepos] + bus_sum
    19c4: r6h = rxq[rxq_writepos]
  L19c4:
    19c6: if (r6l == 0xf2) goto L19cc
    19c8: goto L1a86
  L19cc:
    19d6: if (rxq[{r6h:rxq_writepos}] != 0xf1) goto L19ea
    19de: if (bus_step == 0xf4) goto L19ea
    19e2: bus_step = 0xf1
    19e6: goto L1a84
  L19ea:
    19f0: if (bus_step != 0xf1) goto L1a08
    19f4: bus_step = 0xf4
    1a02: rx_left = rxq[{r6h:rxq_writepos}] + 0x1
    1a06: goto L1a84
    1a08: r6l = rxq_writepos
  L1a08:
    1a0a: if (r6l != 0xf4) goto L1a42
    1a10: if (rx_left != 0) goto L1a36
    1a14: rx_len = 0xff
    1a1c: rxq_writepos = rxq_good
    1a22: bus_sum = 0x0
    1a2c: rxq[{r6h:rxq_good}] = 0x0
    1a32: bus_step = 0x0
  L1a36:
    1a3c: rx_left = rx_left - 1
    1a40: goto L1a84
  L1a42:
    1a50: if (rxq[{r6h:rxq_writepos}] != own_node) goto L1a7e
    1a5c: if (txq_readpos != txq_writepos) goto L1a66
    1a60: bus_state = 0xfc
    1a64: goto L1a6c
  L1a66:
    1a68: bus_state = 0xf1
  L1a6c:
    1a6e: bus_silence = 0x0
    1a72: bus_dir = 0x0
    1a76: TDR0 = 0x0
    1a78: SCR0.7 = 1
    1a7c: goto L1a84
  L1a7e:
    1a80: bus_state = 0xf3
  L1a84:
    1a84: goto L1ac4
  L1a86:
    1a88: if (r6l != 0xfe) goto L1ac4
    1a8c: bus_silence = 0x0
    1a90: bus_dir = 0x0
    1a9c: next_node = rxq[{r6h:rxq_writepos}]
    1ab2: if (rxq[rxq_writepos] == bus_nodes[bus_index]) goto L1ac4
    1ab6: bus_state = 0xfa
    1abc: next_node = 0x0
    1ac0: bus_index2 = 0x0
  L1ac4:
    1aca: if (rx_len >u 0xa) goto L1b34
    1ad0: if (rx_left != 0) goto L1b28
    1ad6: if (bus_sum != 0) goto L1af0
    1ade: if (rxq_free <=u 0x3) goto L1af0
    1ae4: rxq_good = rxq_writepos
    1aea: bus_state = 0xf2
    1aee: goto L1b08
  L1af0:
    1af2: bus_silence = 0x0
    1af8: bus_state = 0xf9
    1afe: bus_dir = 0x0
    1b02: TDR0 = 0x0
    1b04: SCR0.7 = 1
  L1b08:
    1b0a: rx_len = 0xff
    1b12: rxq_writepos = rxq_good
    1b18: bus_sum = 0x0
    1b24: rxq[rxq_good] = 0x0
  L1b28:
    1b2e: rx_left = rx_left - 1
    1b32: goto L1b6e
    1b34: r6l = rx_left - 1
  L1b34:
    1b36: if (r6l == 0xff) goto L1b6e
    1b3c: if (rx_left != 0) goto L1b64
    1b40: rx_len = 0xff
    1b48: rxq_writepos = rxq_good
    1b4e: bus_sum = 0x0
    1b5a: rxq[rxq_good] = 0x0
    1b60: bus_state = 0xf2
  L1b64:
    1b6a: rx_left = rx_left - 1
  L1b6e:
    1b74: if (rx_len >u 0xa) goto L1bd0
    1b80: if (rxq_readpos <=u rxq_writepos) goto L1b8a
    1b84: rxq_free = rxq_readpos - rxq_writepos
    1b88: r6l = rxq_readpos - rxq_writepos
    1b88: goto L1b94
    1b8a: r6l = rxq_readpos - rxq_writepos
    1b8a: r5l = rxq_writepos
  L1b8a:
    1b90: rxq_free = 0x20 - (r5l - r6l)
    1b94: r6l = 0x20 - (r5l - r6l)
  L1b94:
    1b96: if (r6l != 0) goto L1b9e
    1b9a: rxq_free = 0x1f
  L1b9e:
    1ba4: if (rxq_free <=u 0x2) goto L1bbc
    1bac: rxq_writepos = rxq_writepos + 1
    1bb2: if (rxq_writepos + 1 != 0x20) goto L1bba
    1bb6: rxq_writepos = 0x0
  L1bba:
    1bba: goto L1bd0
  L1bbc:
    1bcc: bus_sum = bus_sum - rxq[rxq_writepos]
  L1bd0:
    1bd0: asm: andc #h7f,ccr
    1be0: return

// ==== 1be2 send4  callers: 9398 93a8 92ee 92fe 8dac 8dbc 8768 8778 878c 7930 7940 832a 8260 8270 8180 8116 2f34 3b76 7d6a 7c92 7ba4 7bb4 7a74 6c8c 6ccc 6d0a 6d48 6b1a 67a4 66a0 6702 6618 6628 4dce 4dee 30f0 389e 3618 3392 309c 4a9e 499c 255c 4bac 4b46 4888 4898 465e 466e 2de2 2d3c 2780 2198
    1bfa: L19 = A
    1c02: L18 = Al
    1c0a: L17 = B0
    1c12: L16 = B0l
    1c1e: r6 = send_raw({hi(r7 + 1):0x4}, r7 + 1)
    1c24: L20 = r6l
    1c2a: sp op
    1c38: return

// ==== 1c3a send_raw  callers: 1c1e 11ec 1d82 6c4c
    1c4e: L18 = 0xff
    1c5a: if (rxq_readpos <=u rxq_good) goto L1c64
    1c5e: L17 = rxq_readpos - rxq_good
    1c62: r6l = rxq_readpos - rxq_good
    1c62: goto L1c6e
    1c64: r6l = rxq_readpos - rxq_good
    1c64: r5l = rxq_good
  L1c64:
    1c6a: L17 = 0x20 - (r5l - r6l)
    1c6e: r6l = 0x20 - (r5l - r6l)
  L1c6e:
    1c70: if (r6l != 0) goto L1c78
    1c74: L17 = 0x1f
  L1c78:
    1c7e: if (L17 >u 0x2) goto L1c84
    1c80: goto L1d10
  L1c84:
    1c84: r6 = txq_free(r6)
    1c8c: L17 = r6l
    1c92: if (Al >u r6l) goto L1d0e
    1c9a: L17 = txq_writepos
    1ca4: txq[txq_writepos] = Al
    1caa: L16 = 0x0
  L1cae:
    1cb8: if (Al <=u L16) goto L1cee
    1cc0: L17 = L17 + 1
    1cc6: if (L17 + 1 != 0x20) goto L1cce
    1cca: L17 = 0x0
  L1cce:
    1cde: txq[r6l] = *({hi(B0) + 0x0 +C:lo(B0) + L16})
    1ce8: L16 = L16 + 1
    1cec: goto L1cae
  L1cee:
    1cf4: L17 = L17 + 1
    1cfa: if (L17 + 1 != 0x20) goto L1d02
    1cfe: L17 = 0x0
  L1d02:
    1d04: L18 = 0x0
    1d0a: txq_writepos = L17
  L1d0e:
    1d0e: goto L1d14
  L1d10:
    1d12: L18 = 0x80
  L1d14:
    1d28: return

// ==== 1d2a send8  callers: 7b0e 7a22 2248 2132 4124
    1d3c: sp op
    1d42: A = L4
    1d48: Al = L3
    1d50: L12 = B5
    1d58: L11 = B5l
    1d60: L10 = B6
    1d68: L9 = B6l
    1d70: L8 = B7
    1d78: L7 = B7l
    1d82: r6 = send_raw({hi(r7):0x8}, r7)
    1d88: L6 = r6l
    1d90: sp op
    1d9e: return

// ==== 1da0 cmd00_kv  callers: 57ec
    1dba: if ({hi(A) & 0xff:lo(A) & 0x0} != 0) goto L1dc8
    1dc2: kv = Al & 0xff
    1dc6: goto L1df6
  L1dc8:
    1dd0: if (w:A != 8193) goto L1dde
    1dd6: if (kv == 0) goto L1dde
    1dda: kv = kv - 1
  L1dde:
    1de6: if (w:A != 8192) goto L1df6
    1dee: if (kv >=u 0x36) goto L1df6
    1df2: kv = kv + 1
  L1df6:
    1df8: stig_edit = 0xff
    1dfc: afc_edit = 0xff
    1e02: L15 = 0x11
    1e0a: if (kv_variant != 0) goto L1e20
    1e10: P6DR = P6DR & 0x1f
    1e16: r6 = send2(0x4704)
    1e1c: L15 = 0x1
  L1e20:
    1e22: L16 = 0xff
  L1e24:
    1e26: if (L16 == 0) goto L1e34
    1e2c: r6 = send2(0x6000)
    1e30: L16 = r6l
    1e32: goto L1e24
  L1e34:
    1e38: r6 = cmd48_lens_reset({r6h:L15})
    1e3c: r6 = calc_ol_strength(r6)
    1e40: r6 = apply_magnification(r6)
    1e44: r6 = apply_scan_offsets(r6)
    1e48: r6 = apply_raster(r6)
    1e4c: r6 = apply_stig_table(r6)
    1e50: r6 = apply_afc_align(r6)
    1e64: r6 = timer_d_start(0x81d6, 0x1e, 0x1)
    1e7c: return

// ==== 1e7e calc_ol_strength  callers: 8716 8640 7e96 7e2c 6b20 67aa 665c 65c2 2522 1e3c
    1e90: sp op
    1e98: if (kv >=u 0xa) goto L1ef0
    1e9c: B0 = 0x2
    1ea8: if (w:ol_coarse.w <u 2416) goto L1ec0
    1eb0: if (kv <=u 0x4) goto L1eba
    1eb4: B0 = 0x9
    1eb8: goto L1ec0
  L1eba:
    1ebc: B0 = 0x3
  L1ec0:
    1ec8: if (w:ol_coarse.w <u 3130) goto L1eee
    1ed0: if (kv <=u 0x4) goto L1ee6
    1ed4: if (kv <=u 0x6) goto L1ede
    1ed8: B0 = 0xa
    1edc: goto L1ee4
  L1ede:
    1ee0: B0 = 0xb
  L1ee4:
    1ee4: goto L1eee
  L1ee6:
    1eea: B0 = 0x8 - r6l
  L1eee:
    1eee: goto L1f52
  L1ef0:
    1ef2: if (r6l <u 0x2b) goto L1f2a
    1efc: if (w:ol_coarse.w <=u 2415) goto L1f22
    1f04: if (kv <=u 0x30) goto L1f1a
    1f08: if (kv <=u 0x33) goto L1f12
    1f0c: B0 = 0x2
    1f10: goto L1f18
  L1f12:
    1f14: B0 = 0x3
  L1f18:
    1f18: goto L1f20
  L1f1a:
    1f1c: B0 = 0x9
  L1f20:
    1f20: goto L1f28
  L1f22:
    1f24: B0 = 0x0
  L1f28:
    1f28: goto L1f52
  L1f2a:
    1f32: if (w:ol_coarse.w >=u 2416) goto L1f4c
    1f3a: if (kv <=u 0x19) goto L1f44
    1f3e: B0 = 0x1
    1f42: goto L1f4a
  L1f44:
    1f46: B0 = 0x2
  L1f4a:
    1f4a: goto L1f52
  L1f4c:
    1f4e: B0 = 0xc
  L1f52:
    1f5c: L2 = ol_coarse.w - ol_zero.w
    1f68: if (w:afc.w <=u 2048) goto L1f86
    1f76: r6 = udiv16({hi(afc.w) + 0xf8 +C:lo(afc.w) + 0x0})
    1f80: L2 = r6 + L2
    1f84: goto L1fa4
  L1f86:
    1f96: r6 = udiv16(0x800 - afc.w)
    1fa0: L2 = L2 - r6
  L1fa4:
    1fb8: r6 = mul32(m95da[B0 + B0].w)
    1fbc: L12 = r6
    1fc0: A = r5
    1fdc: r6 = mul32(m95f6[(B0 + B0) + (B0 + B0)].w)
    1fe0: L8 = r6
    1fe4: L10 = r5
    1fee: if (B0 != 0x8) goto L200e
    2004: L4 = L12 + L8
    2008: L6 = {hi(A) + hi(L10) +C:lo(A) + lo(L10) +C}
    200c: goto L202a
  L200e:
    2022: L4 = L12 - L8
    2026: L6 = {hi(A) - hi(L10) -C:lo(A) - lo(L10) -C}
  L202a:
    202e: r6 = ulong_to_float(L4)
    203a: r6 = float_mul(r6)
    203e: mf86a.w = r6
    2042: ol_strength.w = r5
    204a: sp op
    205a: return

// ==== 205c cmd1f03_afc_align_table  callers: NONE
    2074: if (B0l == 0x3) goto L207a
    2076: goto L2148
  L207a:
    207e: L18 = B1l
    208c: L17 = shlr(shlr(shlr(shlr(L18))))
    2090: L16 = B1l & 0xf
    2096: if (B1l & 0xf <u 0x3) goto L209c
    2098: goto L2148
  L209c:
    20a2: if (L17 <u 0x3) goto L20a8
    20a4: goto L2148
  L20a8:
    20ac: afc_edit = B1l
    20c6: afc_table[(0x6 * L17) + (L16 + L16)] = B2l
    20e0: mfa17[(0x6 * L17) + (L16 + L16)] = B3l
    20e6: L15 = 0xff
  L20ea:
    20ee: if (L15 == 0) goto L2142
    2132: r6 = send8(0x1f03, {0x0 | 0x1:afc_edit}, afc_table[(0x6 * L17) + (L16 + L16)], mfa17[(0x6 * L17) + (L16 + L16)])
    213c: L15 = r6l
    2140: goto L20ea
  L2142:
    2144: afc_edit = 0xff
  L2148:
    214e: if (B0l != 0x4) goto L21a4
    2154: L18 = B1l
    2162: L17 = shlr(shlr(shlr(shlr(L18))))
    2166: L16 = B1l & 0xf
    216c: if (B1l & 0xf >=u 0x3) goto L21a4
    2174: if (L17 >=u 0x3) goto L21a4
    217a: afc_edit = B1l
    2180: L15 = 0xff
  L2184:
    2188: if (L15 == 0) goto L21a4
    2198: r6 = send4(0x1f04, {0x0 | 0x1:afc_edit})
    219e: L15 = r6l
    21a2: goto L2184
  L21a4:
    21aa: if (B0l == 0x5) goto L21b0
    21ac: goto L225e
  L21b0:
    21b6: if (afc_edit != 0xff) goto L21bc
    21b8: goto L225e
    21bc: r6l = afc_edit
  L21bc:
    21da: afc_table[(0x6 * shlr(shlr(shlr(shlr(afc_edit))))) + ((r6l & 0xf) + (r6l & 0xf))] = afc_align_b
    21e2: L17 = shlr(shlr(shlr(shlr(afc_edit))))
    21e8: L16 = r6l & 0xf
    21f6: mfa17[(0x6 * shlr(shlr(shlr(shlr(afc_edit))))) + ((r6l & 0xf) + (r6l & 0xf))] = afc_align_a
    21fc: L15 = 0xff
  L2200:
    2204: if (L15 == 0) goto L2258
    2248: r6 = send8(0x1f03, {0x0 | 0x1:afc_edit}, afc_table[(0x6 * L17) + (L16 + L16)], mfa17[(0x6 * L17) + (L16 + L16)])
    2252: L15 = r6l
    2256: goto L2200
  L2258:
    225a: afc_edit = 0xff
  L225e:
    2270: return

// ==== 2272 cmd11_afc_align_b  callers: 59ce
    2288: L18 = Al
    2296: if (w:lo(A) & 0x0 != 4352) goto L229e
    229a: afc_align_b = L18
  L229e:
    22aa: if (w:lo(A) & 0x0 != 12544) goto L22e0
    22ae: asm: bld #7,r6l
    22ba: L16 = {(((hi(A) & 0xff) - 0x31 -C) - ((hi(A) & 0xff) - 0x31 -C) -C) + 0x0 +C:L18 + afc_align_b}
    22be: afc_align_b = L18 + afc_align_b
    22ca: if (w:L16 <=s 255) goto L22d2
    22ce: afc_align_b = 0xff
  L22d2:
    22d8: if (L16 >=s 0) goto L22e0
    22dc: afc_align_b = 0x0
  L22e0:
    22f2: r6 = io_write(0xf1, 0x75, 0x0, afc_align_b)
    2304: r6 = send2({0x0 | 0x91:afc_align_b})
    231a: return

// ==== 231c cmd12_afc_align_a  callers: 5a0e
    2332: L18 = Al
    2340: if (w:lo(A) & 0x0 != 4608) goto L2348
    2344: afc_align_a = L18
  L2348:
    2354: if (w:lo(A) & 0x0 != 12800) goto L238a
    2358: asm: bld #7,r6l
    2364: L16 = {(((hi(A) & 0xff) - 0x32 -C) - ((hi(A) & 0xff) - 0x32 -C) -C) + 0x0 +C:L18 + afc_align_a}
    2368: afc_align_a = L18 + afc_align_a
    2374: if (w:L16 <=s 255) goto L237c
    2378: afc_align_a = 0xff
  L237c:
    2382: if (L16 >=s 0) goto L238a
    2386: afc_align_a = 0x0
  L238a:
    239c: r6 = io_write(0xf1, 0x74, 0x0, afc_align_a)
    23ae: r6 = send2({0x0 | 0x92:afc_align_a})
    23c4: return

// ==== 23c6 apply_afc_align  callers: 8726 8282 7eaa 7e40 6eda 666c 65d6 1e50
    23dc: if (afc_edit == 0xff) goto L23e2
    23de: goto L248e
  L23e2:
    23e8: if (kv >=u 0x15) goto L23f0
    23ec: L16 = 0x0
    23ee: goto L23fe
    23f0: r6l = 0x0
  L23f0:
    23f2: if (r6l >=u 0x1b) goto L23fa
    23f6: L16 = 0x1
    23f8: goto L23fe
  L23fa:
    23fc: L16 = 0x2
  L23fe:
    2406: if (w:wd.w >=u 100) goto L2410
    240a: L15 = 0x0
    240e: goto L2428
  L2410:
    2418: if (w:wd.w >=u 260) goto L2422
    241c: L15 = 0x1
    2420: goto L2428
  L2422:
    2424: L15 = 0x2
  L2428:
    2452: afc_align_b = afc_table[(0x6 * L16) + (L15 + L15)]
    245c: afc_align_a = mfa17[(0x6 * L16) + (L15 + L15)]
    2468: r6 = io_write({hi(L15 + L15):0xf1}, {hi(L15 + L15):0x75}, {hi(L15 + L15):0x0}, afc_table[(0x6 * L16) + (L15 + L15)])
    2484: r6 = io_write(0xf1, 0x74, 0x0, afc_align_a)
  L248e:
    249e: return

// ==== 24a0 cmd10_afc  callers: 598e
    24ba: if (w:A != 4096) goto L24c4
    24c0: afc.w = B0
  L24c4:
    24d0: if (w:lo(A) & 0x0 != 12288) goto L2508
    24d8: L18 = Al
    24da: asm: bld #7,r5l
    24e4: L16 = ({r5h - r5h -C:Al}) + afc.w
    24e8: afc.w = ({r5h - r5h -C:Al}) + afc.w
    24f2: if (w:({r5h - r5h -C:Al}) + afc.w <=s 4095) goto L24fc
    24f8: afc.w = 0xfff
    24fc: r5 = ({r5h - r5h -C:Al}) + afc.w
  L24fc:
    2500: if (r5 >=s 0) goto L2508
    2504: afc.w = 0x0
  L2508:
    2518: r6 = io_write({hi(afc.w):0xf0}, {hi(afc.w):0x8}, {hi(afc.w):0x28}, afc.w)
    2522: r6 = calc_ol_strength(r6)
    2526: r6 = apply_magnification(r6)
    252a: r6 = apply_scan_offsets(r6)
    252e: r6 = apply_raster(r6)
    2542: r6 = timer_d_start(0x81d6, 0x1e, 0x1)
    254c: L18 = 0xff
  L254e:
    2550: if (L18 == 0) goto L2566
    255c: r6 = send4(0x9000, afc.w)
    2562: L18 = r6l
    2564: goto L254e
  L2566:
    2578: return

// ==== 257a afc_sweep_step  callers: NONE
    2594: if (w:sweep_phase.w >u 90) goto L25d8
    259c: if (sweep_phase.w <s 0) goto L25d8
    25b6: r6h = 0x0
    25b6: r6l = 0xa
  L25b6:
    25be: if (r6l - 1 != 0) goto L25b6
    25ca: r6 = udiv32(r4 + r4)
    25ce: L16 = r6
    25d6: L18 = {r6h + 0x8 +C:r6l + 0x0}
  L25d8:
    25e0: if (w:sweep_phase.w >u 180) goto L2620
    25ea: if (w:sweep_phase.w <=u 90) goto L2620
    25fe: r6h = hi(m9574[sweep_phase.w + sweep_phase.w].w)
    25fe: r6l = 0xa
  L25fe:
    2606: if (r6l - 1 != 0) goto L25fe
    2612: r6 = udiv32(r4 + r4)
    2616: L16 = r6
    261e: L18 = {r6h + 0x8 +C:r6l + 0x0}
  L2620:
    2628: if (w:sweep_phase.w >u 270) goto L2670
    2632: if (w:sweep_phase.w <=u 180) goto L2670
    264c: r6h = 0x0
    264c: r6l = 0xa
  L264c:
    2654: if (r6l - 1 != 0) goto L264c
    2660: r6 = udiv32(r4 + r4)
    266a: L16 = r6
    266e: L18 = 0x800 - r6
  L2670:
    2678: if (w:sweep_phase.w >=u 360) goto L26ba
    2682: if (w:sweep_phase.w <=u 270) goto L26ba
    2696: r6h = hi(m940c[sweep_phase.w + sweep_phase.w].w)
    2696: r6l = 0xa
  L2696:
    269e: if (r6l - 1 != 0) goto L2696
    26aa: r6 = udiv32(r4 + r4)
    26b4: L16 = r6
    26b8: L18 = 0x800 - r6
  L26ba:
    26c0: if (focus_aid.bit2 != 0) goto L26de
    26c6: if (sweep_phase.w != 0) goto L26de
    26cc: L18 = 0x800
    26d2: r6 = send2(0x4d02)
    26d8: focus_aid = 0x8
    26dc: goto L26ea
  L26de:
    26e6: sweep_phase.w = {hi(sweep_phase.w) + 0x0 +C:lo(sweep_phase.w) + 0x5}
  L26ea:
    26f2: if (w:sweep_phase.w <u 360) goto L26fa
    26f6: sweep_phase.w = 0x0
  L26fa:
    2708: r6 = io_write({hi(L18):0xf0}, {hi(L18):0x8}, {hi(L18):0x28}, L18)
    2724: return

// ==== 2726 unused_cmd13  callers: NONE
    273a: if (w:A != 4864) goto L2746
    2740: mf86c.w = B0
    2744: goto L2776
  L2746:
    274c: if (w:A != 13057) goto L2762
    2756: if (w:mf86c.w >=u 2047) goto L2762
    275e: mf86c.w = mf86c.w + 1
  L2762:
    2768: if (w:A != 13056) goto L2776
    276e: if (mf86c.w == 0) goto L2776
    2772: mf86c.w = mf86c.w - 1
  L2776:
    2780: r6 = send4(0x9300, mf86c.w)
    2794: return

// ==== 2796 cmd4d_afc_sweep  callers: NONE
    27aa: if (Al != 0x1) goto L27d8
    27ae: sweep_phase.w = 0x0
    27b4: focus_aid = 0x4
    27c8: r6 = timer_b_start(0x257a, 0x47, 0xff)
    27d4: r6 = send2(0x4d04)
  L27d8:
    27dc: if (Al != 0) goto L27e8
    27e4: focus_aid = focus_aid & 0x0
    27e8: r6l = focus_aid & 0x0
  L27e8:
    27f6: return

// ==== 27f8 unused_set_mode2  callers: NONE
    280e: if (Al != 0x1) goto L2816
    2812: dead_mode = 0x2
  L2816:
    281a: if (Al != 0) goto L2822
    281e: dead_mode = 0x0
    2822: r6l = 0x0
  L2822:
    2832: return

// ==== 2834 cmd05_shift_x  callers: 56a6
    284a: L18 = Al
    2858: if (w:lo(A) & 0x0 != 1280) goto L2860
    285c: gun_shift_x = L18
  L2860:
    286c: if (w:lo(A) & 0x0 != 9472) goto L28a2
    2870: asm: bld #7,r6l
    287c: L16 = {(((hi(A) & 0xff) - 0x25 -C) - ((hi(A) & 0xff) - 0x25 -C) -C) + 0x0 +C:L18 + gun_shift_x}
    2880: gun_shift_x = L18 + gun_shift_x
    288c: if (w:L16 <=s 255) goto L2894
    2890: gun_shift_x = 0xff
  L2894:
    289a: if (L16 >=s 0) goto L28a2
    289e: gun_shift_x = 0x0
  L28a2:
    28b4: r6 = io_write(0xf0, 0x30, 0x0, gun_shift_x)
    28c6: r6 = send2({0x0 | 0x85:gun_shift_x})
    28dc: return

// ==== 28de cmd07_shift_y  callers: 56ca
    28f4: L18 = Al
    2902: if (w:lo(A) & 0x0 != 1792) goto L290a
    2906: gun_shift_y = L18
  L290a:
    2916: if (w:lo(A) & 0x0 != 9984) goto L294c
    291a: asm: bld #7,r6l
    2926: L16 = {(((hi(A) & 0xff) - 0x27 -C) - ((hi(A) & 0xff) - 0x27 -C) -C) + 0x0 +C:L18 + gun_shift_y}
    292a: gun_shift_y = L18 + gun_shift_y
    2936: if (w:L16 <=s 255) goto L293e
    293a: gun_shift_y = 0xff
  L293e:
    2944: if (L16 >=s 0) goto L294c
    2948: gun_shift_y = 0x0
  L294c:
    295e: r6 = io_write(0xf0, 0x34, 0x0, gun_shift_y)
    2970: r6 = send2({0x0 | 0x87:gun_shift_y})
    2986: return

// ==== 2988 cmd04_tilt_x  callers: 56ee
    299e: L18 = Al
    29ac: if (w:lo(A) & 0x0 != 1024) goto L29b4
    29b0: gun_tilt_x = L18
  L29b4:
    29c0: if (w:lo(A) & 0x0 != 9216) goto L29f6
    29c4: asm: bld #7,r6l
    29d0: L16 = {(((hi(A) & 0xff) - 0x24 -C) - ((hi(A) & 0xff) - 0x24 -C) -C) + 0x0 +C:L18 + gun_tilt_x}
    29d4: gun_tilt_x = L18 + gun_tilt_x
    29e0: if (w:L16 <=s 255) goto L29e8
    29e4: gun_tilt_x = 0xff
  L29e8:
    29ee: if (L16 >=s 0) goto L29f6
    29f2: gun_tilt_x = 0x0
  L29f6:
    2a08: r6 = io_write(0xf0, 0x31, 0x0, gun_tilt_x)
    2a1a: r6 = send2({0x0 | 0x84:gun_tilt_x})
    2a30: return

// ==== 2a32 cmd06_tilt_y  callers: 5712
    2a48: L18 = Al
    2a56: if (w:lo(A) & 0x0 != 1536) goto L2a5e
    2a5a: gun_tilt_y = L18
  L2a5e:
    2a6a: if (w:lo(A) & 0x0 != 9728) goto L2aa0
    2a6e: asm: bld #7,r6l
    2a7a: L16 = {(((hi(A) & 0xff) - 0x26 -C) - ((hi(A) & 0xff) - 0x26 -C) -C) + 0x0 +C:L18 + gun_tilt_y}
    2a7e: gun_tilt_y = L18 + gun_tilt_y
    2a8a: if (w:L16 <=s 255) goto L2a92
    2a8e: gun_tilt_y = 0xff
  L2a92:
    2a98: if (L16 >=s 0) goto L2aa0
    2a9c: gun_tilt_y = 0x0
  L2aa0:
    2ab2: r6 = io_write(0xf0, 0x35, 0x0, gun_tilt_y)
    2ac4: r6 = send2({0x0 | 0x86:gun_tilt_y})
    2ada: return

// ==== 2adc unused_set_mode3  callers: NONE
    2af2: if (Al != 0x1) goto L2afa
    2af6: dead_mode = 0x3
  L2afa:
    2afe: if (Al != 0) goto L2b06
    2b02: dead_mode = 0x0
    2b06: r6l = 0x0
  L2b06:
    2b16: return

// ==== 2b18 cmd5d_bus_owner  callers: NONE
    2b2e: if (Al != 0x1) goto L2b3a
    2b30: P1DR.7 = 1
    2b38: L16 = 0x5d04
  L2b3a:
    2b3e: if (Al != 0) goto L2b4c
    2b44: P1DR = P1DR & 0x3f
    2b4a: L16 = 0x5d02
  L2b4c:
    2b4e: Al = 0xff
  L2b52:
    2b56: if (Al == 0) goto L2b64
    2b5a: r6 = send2(L16)
    2b5e: Al = r6l
    2b62: goto L2b52
  L2b64:
    2b74: return

// ==== 2b76 cmd47_blank  callers: NONE
    2b8e: if (Al != 0x1) goto L2ba8
    2b94: if (blank_lock != 0) goto L2ba8
    2b9a: P6DR = P6DR & 0x1f
    2b9e: blanked = 0x1
    2ba6: L18 = 0x4704
  L2ba8:
    2bac: if (Al != 0) goto L2bc4
    2bb2: if (blank_lock != 0) goto L2bc4
    2bb4: P6DR.5 = 1
    2bba: blanked = 0x0
    2bc2: L18 = 0x4702
  L2bc4:
    2bc6: L16 = 0xff
  L2bca:
    2bce: if (L16 == 0) goto L2bdc
    2bd2: r6 = send2(L18)
    2bd6: L16 = r6l
    2bda: goto L2bca
  L2bdc:
    2bee: return

// ==== 2bf0 unblank_after_ramp  callers: NONE
    2c02: if (blanked != 0) goto L2c1c
    2c08: if (blank_lock != 0) goto L2c1c
    2c0c: blanked = 0x0
    2c10: P6DR.5 = 1
    2c18: r6 = send2(0x4702)
  L2c1c:
    2c2a: return

// ==== 2c2c cmd5c_invert  callers: NONE
    2c3e: if (Al != 0) goto L2c6c
    2c44: *(0xf873).7 = 1
    2c5a: r6 = io_write(0xf2, 0xa0, 0x0, dh_latch)
    2c68: r6 = send2(0x5c02)
  L2c6c:
    2c72: if (Al != 0x1) goto L2ca0
    2c78: *(0xf873).7 = 0
    2c8e: r6 = io_write(0xf2, 0xa0, 0x0, dh_latch)
    2c9c: r6 = send2(0x5c04)
  L2ca0:
    2cae: return

// ==== 2cb0 cmd18_compo_brightness  callers: NONE
    2cca: if (w:A != 6144) goto L2cd4
    2cd0: compo_bri.w = B0
  L2cd4:
    2ce0: if (w:lo(A) & 0x0 != 14336) goto L2d18
    2ce8: L18 = Al
    2cea: asm: bld #7,r5l
    2cf4: L16 = ({r5h - r5h -C:Al}) + compo_bri.w
    2cf8: compo_bri.w = ({r5h - r5h -C:Al}) + compo_bri.w
    2d02: if (w:({r5h - r5h -C:Al}) + compo_bri.w <=s 4095) goto L2d0c
    2d08: compo_bri.w = 0xfff
    2d0c: r5 = ({r5h - r5h -C:Al}) + compo_bri.w
  L2d0c:
    2d10: if (r5 >=s 0) goto L2d18
    2d14: compo_bri.w = 0x0
  L2d18:
    2d28: r6 = io_write({hi(compo_bri.w):0xf2}, {hi(compo_bri.w):0xbd}, {hi(compo_bri.w):0xc4}, compo_bri.w)
    2d3c: r6 = send4(0x9800, compo_bri.w)
    2d54: return

// ==== 2d56 cmd17_shadow_contrast  callers: NONE
    2d70: if (w:A != 5888) goto L2d7a
    2d76: shadow_cont.w = B0
  L2d7a:
    2d86: if (w:lo(A) & 0x0 != 14080) goto L2dbe
    2d8e: L18 = Al
    2d90: asm: bld #7,r5l
    2d9a: L16 = ({r5h - r5h -C:Al}) + shadow_cont.w
    2d9e: shadow_cont.w = ({r5h - r5h -C:Al}) + shadow_cont.w
    2da8: if (w:({r5h - r5h -C:Al}) + shadow_cont.w <=s 4095) goto L2db2
    2dae: shadow_cont.w = 0xfff
    2db2: r5 = ({r5h - r5h -C:Al}) + shadow_cont.w
  L2db2:
    2db6: if (r5 >=s 0) goto L2dbe
    2dba: shadow_cont.w = 0x0
  L2dbe:
    2dce: r6 = io_write({hi(shadow_cont.w):0xf2}, {hi(shadow_cont.w):0xbc}, {hi(shadow_cont.w):0xc4}, shadow_cont.w)
    2de2: r6 = send4(0x9700, shadow_cont.w)
    2dfa: return

// ==== 2dfc cmd16_brightness  callers: 7ee4
    2e0e: sp op
    2e14: if (signal != 0) goto L2e1e
    2e1a: L12 = bri_sei.w
  L2e1e:
    2e24: if (signal != 0x1) goto L2e2e
    2e2a: L12 = bri_ref.w
  L2e2e:
    2e34: if (signal != 0x2) goto L2e3e
    2e3a: L12 = bri_topo.w
  L2e3e:
    2e44: if (signal != 0x3) goto L2e4e
    2e4a: L12 = bri_compo.w
  L2e4e:
    2e54: if (signal != 0x4) goto L2e5e
    2e5a: L12 = bri_shadow.w
  L2e5e:
    2e64: if (signal <u 0x7) goto L2e76
    2e68: if (signal >=u 0xc) goto L2e76
    2e6c: if (signal == 0x8) goto L2e76
    2e72: L12 = bri_option.w
  L2e76:
    2e7c: if (signal <u 0x10) goto L2e8e
    2e80: if (signal >u 0x15) goto L2e8e
    2e84: if (signal == 0x14) goto L2e8e
    2e8a: L12 = bri_option.w
  L2e8e:
    2e94: if (signal != 0x5) goto L2e9e
    2e98: if (signal != 0x6) goto L2e9e
    2e9a: goto L2f3a
  L2e9e:
    2ea6: if (w:L6 != 38400) goto L2eb4
    2eac: L12 = B4
    2eb0: goto L2f3a
  L2eb4:
    2ebc: if (w:L6 != 5632) goto L2ec6
    2ec2: L12 = B4
  L2ec6:
    2ed2: if (w:lo(L6) & 0x0 != 13824) goto L2f10
    2eda: L10 = L5
    2ede: asm: bld #7,r5l
    2ee8: L8 = ({r5h - r5h -C:L5}) + L12
    2eec: L12 = ({r5h - r5h -C:L5}) + L12
    2ef8: if (w:L8 <=s 4095) goto L2f02
    2efe: L12 = 0xfff
  L2f02:
    2f08: if (L8 >=s 0) goto L2f10
    2f0c: L12 = 0x0
  L2f10:
    2f20: r6 = io_write({hi(L12):0xf2}, {hi(L12):0xad}, {hi(L12):0xc0}, L12)
    2f34: r6 = send4(0x9600, L12)
  L2f3a:
    2f3e: if (signal != 0) goto L2f48
    2f44: bri_sei.w = L12
  L2f48:
    2f4e: if (signal != 0x1) goto L2f58
    2f54: bri_ref.w = L12
  L2f58:
    2f5e: if (signal != 0x2) goto L2f68
    2f64: bri_topo.w = L12
  L2f68:
    2f6e: if (signal != 0x3) goto L2f78
    2f74: bri_compo.w = L12
  L2f78:
    2f7e: if (signal != 0x4) goto L2f88
    2f84: bri_shadow.w = L12
  L2f88:
    2f8e: if (signal <u 0x7) goto L2fa0
    2f92: if (signal >=u 0xc) goto L2fa0
    2f96: if (signal == 0x8) goto L2fa0
    2f9c: bri_option.w = L12
  L2fa0:
    2fa6: if (signal <u 0x10) goto L2fb8
    2faa: if (signal >u 0x15) goto L2fb8
    2fae: if (signal == 0x14) goto L2fb8
    2fb4: bri_option.w = L12
  L2fb8:
    2fbc: sp op
    2fca: return

// ==== 2fcc cmd08_cl1  callers: 5e34 5732
    2fe2: if (A == 0) goto L2fe8
    2fe6: goto L2fea
  L2fe8:
  L2fea:
    2ff0: if (w:r6l == 10240) goto L2ff6
    2ff2: goto L30aa
  L2ff6:
    2ffa: L16 = Al
    3002: L18 = 0x1
    300c: if (w:cl1.w <=u 91) goto L3014
    3012: L18 = 0x4
  L3014:
    301c: if (w:cl1.w <=u 32) goto L3024
    3022: L18 = 0x8
  L3024:
    302c: if (w:cl1.w <=u 222) goto L3034
    3032: L18 = 0x10
  L3034:
    3038: asm: bld #7,r6l
    303e: r6 = mul16({r6h - r6h -C:L16})
    3048: L18 = r6 + cl1.w
    304a: cl1.w = r6 + cl1.w
    3052: if (w:r6 + cl1.w <=s 4095) goto L305c
    3058: cl1.w = 0xfff
  L305c:
    3060: if (L18 >=s 0) goto L3068
    3064: cl1.w = 0x0
  L3068:
    3068: r6 = contrast_follows_cl1(r6)
    307c: r6 = io_write({hi(cl1.w):0xf0}, {hi(cl1.w):0x5}, {hi(cl1.w):0x24}, cl1.w)
    3088: L16 = 0xff
  L308c:
    3090: if (L16 == 0) goto L30a8
    309c: r6 = send4(0x8800, cl1.w)
    30a2: L16 = r6l
    30a6: goto L308c
  L30a8:
    30a8: goto L30fc
  L30aa:
    30b2: if (w:A != 2048) goto L30fc
    30b8: cl1.w = B0
    30bc: r6 = contrast_follows_cl1(B0)
    30d0: r6 = io_write({hi(cl1.w):0xf0}, {hi(cl1.w):0x5}, {hi(cl1.w):0x24}, cl1.w)
    30dc: L16 = 0xff
  L30e0:
    30e4: if (L16 == 0) goto L30fc
    30f0: r6 = send4(0x8800, cl1.w)
    30f6: L16 = r6l
    30fa: goto L30e0
  L30fc:
    310e: return

// ==== 3110 contrast_follows_cl1  callers: 30bc 3068
    3122: sp op
    3128: if (signal == 0) goto L312e
    312a: r6l = signal
    312a: goto L339c
  L312e:
    313c: L8 = m946a.w
    3140: cont_table.w = m946a.w
    3144: L2 = cont_sei.w - cont_table.w
    314a: if (cont_sei.w - cont_table.w <s 0) goto L3156
    3150: L3 = m94b6
    3154: goto L315e
  L3156:
    315a: L3 = m94ca
  L315e:
    3160: L4 = 0x0
  L3164:
    316a: if (L4 <u 0x13) goto L3170
    316c: goto L3250
  L3170:
    317e: if (m9490[r6l + r6l].w >u cl1.w) goto L3184
    3180: goto L3242
    3184: r5 = cl1.w
  L3184:
    3192: if (m9492[L4 + L4].w <=u r5) goto L3198
    3194: goto L3242
  L3198:
    31e0: L12 = (m946a[L4 + L4].w) - (m946c[L4 + L4].w)
    31e8: L10 = (m9490[L4 + L4].w) - cl1.w
    31f6: A = (m9490[L4 + L4].w) - (m9492[L4 + L4].w)
    31fa: r6 = mul32((m946a[L4 + L4].w) - (m946c[L4 + L4].w))
    3202: r6 = udiv32(r6)
    3214: L8 = (m946a[L4 + L4].w) - r6
    3218: cont_table.w = (m946a[L4 + L4].w) - r6
    3222: if (L2 <s 0) goto L3234
    322e: L3 = m94b6[L4]
    3232: goto L3242
  L3234:
    323e: L3 = m94ca[L4]
  L3242:
    3248: L4 = L4 + 1
    324c: goto L3164
  L3250:
    325c: asm: bld #7,r4h
    3262: r6 = mul32(L3)
    326e: r6 = sdiv32(r6)
    3272: L0 = r6
    3282: asm: bld #7,r4h
    3288: r6 = mul32(L3)
    3294: r6 = smod32(r6)
    32a2: if (r6 <=s shlr(cont_factor)) goto L32b0
    32aa: L2 = L0 + 1
    32ae: goto L32b8
  L32b0:
    32b4: L2 = L0
  L32b8:
    32bc: cont_factor = L3
    32ca: L8 = L8 + L2
    32dc: if (w:cont_table.w + L2 <=s 4095) goto L32f6
    32e2: L8 = 0xfff
    32f0: cont_table.w = 0xfff - L2
    32f4: goto L330e
    32f6: r5 = 0xfff - L2
  L32f6:
    32fe: if (cont_table.w + r5 >s 0) goto L330e
    3302: L8 = 0x0
    330a: cont_table.w = L2
  L330e:
    3322: r6 = split_12bit(L8, {hi(r7) + 0x0 +C:lo(r7) + 0xa}, {hi(r7) + 0x0 +C:lo(r7) + 0x9})
    333a: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    335a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L5 ^ 0xff})
    337a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L6 ^ 0xff})
    3388: cont_sei.w = L8
    3392: r6 = send4(0x9500, L8)
    3398: goto L38a4
  L339c:
    339e: if (r6l >=u 0x7) goto L33a4
    33a0: goto L3622
  L33a4:
    33a6: if (r6l <u 0xc) goto L33ac
    33a8: goto L3622
  L33ac:
    33ae: if (r6l != 0x8) goto L33b4
    33b0: goto L3622
  L33b4:
    33c2: L8 = m946a.w
    33c6: cont_table2.w = m946a.w
    33ca: L2 = cont_option.w - cont_table2.w
    33d0: if (cont_option.w - cont_table2.w <s 0) goto L33dc
    33d6: L3 = m94b6
    33da: goto L33e4
  L33dc:
    33e0: L3 = m94ca
  L33e4:
    33e6: L4 = 0x0
  L33ea:
    33f0: if (L4 <u 0x13) goto L33f6
    33f2: goto L34d6
  L33f6:
    3404: if (m9490[r6l + r6l].w >u cl1.w) goto L340a
    3406: goto L34c8
    340a: r5 = cl1.w
  L340a:
    3418: if (m9492[L4 + L4].w <=u r5) goto L341e
    341a: goto L34c8
  L341e:
    3466: L12 = (m946a[L4 + L4].w) - (m946c[L4 + L4].w)
    346e: L10 = (m9490[L4 + L4].w) - cl1.w
    347c: A = (m9490[L4 + L4].w) - (m9492[L4 + L4].w)
    3480: r6 = mul32((m946a[L4 + L4].w) - (m946c[L4 + L4].w))
    3488: r6 = udiv32(r6)
    349a: L8 = (m946a[L4 + L4].w) - r6
    349e: cont_table2.w = (m946a[L4 + L4].w) - r6
    34a8: if (L2 <s 0) goto L34ba
    34b4: L3 = m94b6[L4]
    34b8: goto L34c8
  L34ba:
    34c4: L3 = m94ca[L4]
  L34c8:
    34ce: L4 = L4 + 1
    34d2: goto L33ea
  L34d6:
    34e2: asm: bld #7,r4h
    34e8: r6 = mul32(L3)
    34f4: r6 = sdiv32(r6)
    34f8: L0 = r6
    3508: asm: bld #7,r4h
    350e: r6 = mul32(L3)
    351a: r6 = smod32(r6)
    3528: if (r6 <=s shlr(cont_factor2)) goto L3536
    3530: L2 = L0 + 1
    3534: goto L353e
  L3536:
    353a: L2 = L0
  L353e:
    3542: cont_factor2 = L3
    3550: L8 = L8 + L2
    3562: if (w:cont_table2.w + L2 <=s 4095) goto L357c
    3568: L8 = 0xfff
    3576: cont_table2.w = 0xfff - L2
    357a: goto L3594
    357c: r5 = 0xfff - L2
  L357c:
    3584: if (cont_table2.w + r5 >s 0) goto L3594
    3588: L8 = 0x0
    3590: cont_table2.w = L2
  L3594:
    35a8: r6 = split_12bit(L8, {hi(r7) + 0x0 +C:lo(r7) + 0xa}, {hi(r7) + 0x0 +C:lo(r7) + 0x9})
    35c0: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    35e0: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L5 ^ 0xff})
    3600: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L6 ^ 0xff})
    360e: cont_option.w = L8
    3618: r6 = send4(0x9500, L8)
    361e: goto L38a4
  L3622:
    3624: if (r6l >=u 0x10) goto L362a
    3626: goto L38a4
  L362a:
    362c: if (r6l <=u 0x15) goto L3632
    362e: goto L38a4
  L3632:
    3634: if (r6l != 0x14) goto L363a
    3636: goto L38a4
  L363a:
    3648: L8 = m946a.w
    364c: cont_table2.w = m946a.w
    3650: L2 = cont_option.w - cont_table2.w
    3656: if (cont_option.w - cont_table2.w <s 0) goto L3662
    365c: L3 = m94b6
    3660: goto L366a
  L3662:
    3666: L3 = m94ca
  L366a:
    366c: L4 = 0x0
  L3670:
    3676: if (L4 <u 0x13) goto L367c
    3678: goto L375c
  L367c:
    368a: if (m9490[r6l + r6l].w >u cl1.w) goto L3690
    368c: goto L374e
    3690: r5 = cl1.w
  L3690:
    369e: if (m9492[L4 + L4].w <=u r5) goto L36a4
    36a0: goto L374e
  L36a4:
    36ec: L12 = (m946a[L4 + L4].w) - (m946c[L4 + L4].w)
    36f4: L10 = (m9490[L4 + L4].w) - cl1.w
    3702: A = (m9490[L4 + L4].w) - (m9492[L4 + L4].w)
    3706: r6 = mul32((m946a[L4 + L4].w) - (m946c[L4 + L4].w))
    370e: r6 = udiv32(r6)
    3720: L8 = (m946a[L4 + L4].w) - r6
    3724: cont_table2.w = (m946a[L4 + L4].w) - r6
    372e: if (L2 <s 0) goto L3740
    373a: L3 = m94b6[L4]
    373e: goto L374e
  L3740:
    374a: L3 = m94ca[L4]
  L374e:
    3754: L4 = L4 + 1
    3758: goto L3670
  L375c:
    3768: asm: bld #7,r4h
    376e: r6 = mul32(L3)
    377a: r6 = sdiv32(r6)
    377e: L0 = r6
    378e: asm: bld #7,r4h
    3794: r6 = mul32(L3)
    37a0: r6 = smod32(r6)
    37ae: if (r6 <=s shlr(cont_factor2)) goto L37bc
    37b6: L2 = L0 + 1
    37ba: goto L37c4
  L37bc:
    37c0: L2 = L0
  L37c4:
    37c8: cont_factor2 = L3
    37d6: L8 = L8 + L2
    37e8: if (w:cont_table2.w + L2 <=s 4095) goto L3802
    37ee: L8 = 0xfff
    37fc: cont_table2.w = 0xfff - L2
    3800: goto L381a
    3802: r5 = 0xfff - L2
  L3802:
    380a: if (cont_table2.w + r5 >s 0) goto L381a
    380e: L8 = 0x0
    3816: cont_table2.w = L2
  L381a:
    382e: r6 = split_12bit(L8, {hi(r7) + 0x0 +C:lo(r7) + 0xa}, {hi(r7) + 0x0 +C:lo(r7) + 0x9})
    3846: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3866: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L5 ^ 0xff})
    3886: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L6 ^ 0xff})
    3894: cont_option.w = L8
    389e: r6 = send4(0x9500, L8)
  L38a4:
    38a8: sp op
    38b8: return

// ==== 38ba cmd15_contrast  callers: 7ed2
    38cc: sp op
    38d2: if (signal != 0) goto L38dc
    38d8: L12 = cont_sei.w
  L38dc:
    38e2: if (signal != 0x1) goto L38ec
    38e8: L12 = cont_ref.w
  L38ec:
    38f2: if (signal != 0x2) goto L38fc
    38f8: L12 = cont_topo.w
  L38fc:
    3902: if (signal != 0x3) goto L390c
    3908: L12 = cont_compo.w
  L390c:
    3912: if (signal != 0x4) goto L391c
    3918: L12 = cont_shadow.w
  L391c:
    3922: if (signal <u 0x7) goto L3934
    3926: if (signal >=u 0xc) goto L3934
    392a: if (signal == 0x8) goto L3934
    3930: L12 = cont_option.w
  L3934:
    393a: if (signal <u 0x10) goto L394c
    393e: if (signal >u 0x15) goto L394c
    3942: if (signal == 0x14) goto L394c
    3948: L12 = cont_option.w
  L394c:
    3952: if (signal != 0x5) goto L395c
    3956: if (signal != 0x6) goto L395c
    3958: goto L3b7c
  L395c:
    3964: if (w:L6 != 38144) goto L3972
    396a: L12 = B4
    396e: goto L3b7c
  L3972:
    397a: if (w:L6 != 5376) goto L3984
    3980: L12 = B4
  L3984:
    3990: if (w:lo(L6) & 0x0 != 13568) goto L39ce
    3998: L10 = L5
    399c: asm: bld #7,r5l
    39a6: L8 = ({r5h - r5h -C:L5}) + L12
    39aa: L12 = ({r5h - r5h -C:L5}) + L12
    39b6: if (w:L8 <=s 4095) goto L39c0
    39bc: L12 = 0xfff
  L39c0:
    39c6: if (L8 >=s 0) goto L39ce
    39ca: L12 = 0x0
  L39ce:
    39d4: if (signal >=u 0x2) goto L3a46
    39e6: r6 = split_12bit(L12, r7 + 2, r7 + 1)
    39fe: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3a1e: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:Al ^ 0xff})
    3a3c: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:A ^ 0xff})
  L3a46:
    3a4c: if (signal <u 0x2) goto L3a6c
    3a50: if (signal >=u 0x5) goto L3a6c
    3a62: r6 = io_write({hi(L12):0xf2}, {hi(L12):0xac}, {hi(L12):0xc0}, L12)
  L3a6c:
    3a72: if (signal <u 0x7) goto L3aec
    3a76: if (signal >=u 0xc) goto L3aec
    3a7a: if (signal == 0x8) goto L3aec
    3a8c: r6 = split_12bit(L12, r7 + 2, r7 + 1)
    3aa4: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3ac4: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:Al ^ 0xff})
    3ae2: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:A ^ 0xff})
  L3aec:
    3af2: if (signal <u 0x10) goto L3b6c
    3af6: if (signal >u 0x15) goto L3b6c
    3afa: if (signal == 0x14) goto L3b6c
    3b0c: r6 = split_12bit(L12, r7 + 2, r7 + 1)
    3b24: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3b44: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:Al ^ 0xff})
    3b62: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:A ^ 0xff})
  L3b6c:
    3b76: r6 = send4(0x9500, L12)
  L3b7c:
    3b80: if (signal != 0) goto L3b8a
    3b86: cont_sei.w = L12
  L3b8a:
    3b90: if (signal != 0x1) goto L3b9a
    3b96: cont_ref.w = L12
  L3b9a:
    3ba0: if (signal != 0x2) goto L3baa
    3ba6: cont_topo.w = L12
  L3baa:
    3bb0: if (signal != 0x3) goto L3bba
    3bb6: cont_compo.w = L12
  L3bba:
    3bc0: if (signal != 0x4) goto L3bca
    3bc6: cont_shadow.w = L12
  L3bca:
    3bd0: if (signal <u 0x7) goto L3be2
    3bd4: if (signal >=u 0xc) goto L3be2
    3bd8: if (signal == 0x8) goto L3be2
    3bde: cont_option.w = L12
  L3be2:
    3be8: if (signal <u 0x10) goto L3bfa
    3bec: if (signal >u 0x15) goto L3bfa
    3bf0: if (signal == 0x14) goto L3bfa
    3bf6: cont_option.w = L12
  L3bfa:
    3bfe: sp op
    3c0c: return

// ==== 3c0e cmd0c_dfu_amount  callers: 3e90 61e0
    3c20: sp op
    3c26: L10 = L5
    3c36: if (w:lo(L6) & 0x0 != 3072) goto L3c40
    3c3c: dfu_amount = L10
  L3c40:
    3c4c: if (w:lo(L6) & 0x0 != 11264) goto L3c88
    3c56: asm: bld #7,r5l
    3c5e: L12 = dfu_amount
    3c62: L8 = {(r5h - r5h -C) + 0x0 +C:L10 + dfu_amount}
    3c66: dfu_amount = L10 + dfu_amount
    3c72: if (w:L8 <=s 255) goto L3c7a
    3c76: dfu_amount = 0xff
  L3c7a:
    3c80: if (L8 >=s 0) goto L3c88
    3c84: dfu_amount = 0x0
  L3c88:
    3c8e: if (focus_aid == 0x1) goto L3c94
    3c90: goto L3e38
  L3c94:
    3ca0: A = m94fe[kv + kv].w
    3cae: L12 = rotl(rotl(rotl(mag_code))) & 0x7
    3cc0: L11 = m94de[mag_code & 0x1f]
    3cc6: L10 = 0x12
    3cd2: if (w:wd.w >=u 450) goto L3cda
    3cd6: L10 = 0x19
  L3cda:
    3ce2: if (w:wd.w >=u 300) goto L3cea
    3ce6: L10 = 0x23
  L3cea:
    3cf2: if (w:wd.w >=u 180) goto L3cfa
    3cf6: L10 = 0x32
  L3cfa:
    3d02: if (w:wd.w >=u 110) goto L3d0a
    3d06: L10 = 0x46
  L3d0a:
    3d14: r6 = mul32(A)
    3d20: r6 = udiv32(r6)
    3d30: A = r6
    3d38: r6 = mul32(L10)
    3d42: r6 = udiv32(r6)
    3d46: A = r6
    3d4c: if (w:r6l >=u 255) goto L3d64
    3d54: r6 = mul16(A)
    3d58: A = r6
    3d60: L12 = L12 + 1
  L3d64:
    3d6a: if (w:A <=u 4095) goto L3d90
    3d70: if (L12 == 0) goto L3d8a
    3d78: r6 = udiv16(A)
    3d7c: A = r6
    3d84: L12 = L12 - 1
    3d88: goto L3d90
  L3d8a:
    3d8e: A = 0xfff
  L3d90:
    3d96: if (L12 <u 0x4) goto L3da0
    3d9a: L12 = 0x1f
    3d9e: goto L3daa
    3da0: r6l = 0x1f
  L3da0:
    3da6: L12 = shll(shll(r6l)) + 0x1
  L3daa:
    3db6: r6 = mul32(A)
    3dc0: r6 = udiv32(r6)
    3dc8: A = r6
    3dd4: r6 = io_write({r6h:0xf3}, {r6h:0x84}, 0x0, 0x0)
    3dee: r6 = io_write(0xf3, 0x88, 0x0, 0x21)
    3e06: r6 = io_write({hi(A):0xf0}, {hi(A):0x9}, {hi(A):0x28}, A)
    3e22: r6 = io_write(0xf0, 0x10, 0x0, L12)
    3e34: r6 = send2({0x0 | 0x8c:dfu_amount})
  L3e38:
    3e3c: sp op
    3e4a: return

// ==== 3e4c cmd4a_dfu  callers: 6a74 6980 5ac6
    3e64: if (Al != 0x1) goto L3e96
    3e6a: L16 = 0x4a04
    3e70: L18 = 0x21
    3e74: focus_aid = 0x1
    3e7c: r6 = send2(0x4902)
    3e90: r6 = cmd0c_dfu_amount({0x0 | 0xc:dfu_amount}, dfu_amount)
  L3e96:
    3e9a: if (Al != 0) goto L3ec8
    3ea0: L16 = 0x4a02
    3ea6: L18 = 0x1
    3eaa: focus_aid = 0x0
    3ebe: r6 = io_write(0xf0, 0x10, 0x0, 0x1e)
  L3ec8:
    3ed4: r6 = io_write(0xf3, 0x84, 0x0, 0x0)
    3eee: r6 = io_write(0xf3, 0x88, 0x0, L18)
    3efc: r6 = send2(L16)
    3f12: return

// ==== 3f14 main  callers: 015c
    3f18: sp op
    3f1a: r6 = port_init(0xffd4)
    3f20: r6 = serial_init_addr({r6h:0x22})
    3f24: r6 = defaults_init(r6)
  L3f28:
    3f28: r6 = rxq_empty(r6)
    3f2e: if (r6l == 0) goto L3f34
    3f30: goto L412e
  L3f34:
    3f3a: r6 = rxq_read({hi(r7) + 0x0 +C:lo(r7) + 0x4})
    3f3e: P6DR.4 = 1
    3f46: if (P1DR.bit7 == 0) goto L3f54
    3f4e: if (B1 == 0x5d) goto L3f54
    3f50: goto L40b6
  L3f54:
    3f5a: if (B1 != 0x1f) goto L3f8e
    3f62: if (B1l >u 0x9) goto L3f8e
    3f66: L0 = B1l
    3f78: r6 = m943e[B1l + B1l].w
    3f78: r5l = lo(r7) + 0x1c
  L3f78:
    3f80: if (r3l + 0xff != 0) goto L3f78
    3f82: B11 = r6
    3f86: r6 = *r6(r6)
    3f8c: sp op
  L3f8e:
    3f96: if (w:B7 <u 7680) goto L3fd0
    3fa0: if (w:B7 >=u 7692) goto L3fd0
    3fa8: L0 = B1l
    3fba: r6 = m9452[B1l + B1l].w
    3fba: r5l = lo(r7) + 0x1c
  L3fba:
    3fc2: if (r3l + 0xff != 0) goto L3fba
    3fc4: B11 = r6
    3fc8: r6 = *r6(r6)
    3fce: sp op
  L3fd0:
    3fd6: if (B1 >=u 0x40) goto L4020
    3fda: if (B1 == 0x1f) goto L4020
    3fde: if (B1 == 0x1e) goto L4020
    3fe2: if (B1 == 0x14) goto L4020
    3fec: if (w:B7 == 3585) goto L4020
    3ff6: L0 = B1 & 0x1f
    400a: B19 = B8
    400e: B0 = m93be[(B1 & 0x1f) + (B1 & 0x1f)].w
    4014: B20 = B7
    401c: r6 = *B7(B7)
  L4020:
    4026: if (B1 != 0x14) goto L4068
    402a: B18 = 0x0
  L402e:
    4034: if (B18 >u 0x4) goto L405e
    404e: ofs28[(B18 + B18) + r7].w = *((B18 + B18) + ({hi(r7) + 0x0 +C:lo(r7) + 0x10})).w
    4058: B18 = B18 + 1
    405c: goto L402e
  L405e:
    4064: r6 = cmd14_rotation({hi(r7) + 0x0 +C:lo(r7) + 0x1c})
  L4068:
    4070: if (w:B7 != 3585) goto L4082
    407c: r6 = cmd0e01_shift_both(B8)
  L4082:
    4088: if (B1 <u 0x40) goto L40a6
    408c: if (B1 >=u 0x60) goto L40a6
    409e: L0 = B1l
    40a0: B0 = m93fe[(B1 + 0xc0) + (B1 + 0xc0)].w
    40a4: r6 = *{r6h:B1l}({r6h:B1l})
  L40a6:
    40ac: if (B1 != 0x77) goto L40b6
    40b2: r6 = cmd77({r6h:B1l})
  L40b6:
    40bc: if (B1 <u 0x83) goto L40de
    40c0: if (B1 >=u 0x99) goto L40de
    40ca: r6h = hi(r7) + 0x0 +C
    40ca: r6l = lo(r7) + 0x1c
  L40ca:
    40d2: if (r4l + 0xff != 0) goto L40ca
    40d4: r6 = sync_from_v50(r6 - 2)
    40dc: sp op
  L40de:
    40e4: if (B1 != 0x51) goto L40f2
    40ec: if (B1l <u 0x80) goto L40f2
    40ee: r6 = cmd51_bei_select({r6h:B1l})
  L40f2:
    40fa: if (w:B7 != 29188) goto L4104
    4100: r6 = cmd7204_auto_mode({hi(B7) - 0x72 -C:B2l})
  L4104:
    410c: if (w:B7 != 28450) goto L412e
    4124: r6 = send8(0xef22)
  L412e:
    4134: if (focus_aid != 0x8) goto L4152
    4138: focus_aid = 0x0
    414a: r6 = timer_b_start(0x257a)
  L4152:
    4152: P6DR.4 = 0
    4156: goto L3f28

// ==== 415a cmd_none_a  callers: NONE
    4176: return

// ==== 4178 cmd_none_b  callers: NONE
    4194: return

// ==== 4196 cmd_none_c  callers: NONE
    41b2: return

// ==== 41b4 io_write  callers: 936a 9384 92c0 92da 8d7e 8d98 8aa8 8ae4 89bc 89d6 8966 88b8 88f2 890c 8926 873a 8754 2468 2484 7902 791c 7140 7170 71a0 71d0 6320 633e 635c 637a 6080 6098 60ba 60d4 60ee 6108 6122 816c 8102 2f20 39fe 3a1e 3a3c 3a62 3aa4 3ac4 3ae2 3b24 3b44 3b62 7d56 7c7e 7b76 7b90 732c 727c 70cc 701c 6f34 6f68 6e84 6ea0 6ebc 6d9e 6c78 6cb8 6cf6 6d34 6ba4 6bbe 6bd8 6bf2 6ab8 3ebe 3ed4 3eee 3dd4 3dee 3e06 3e22 68fe 69c4 6790 67de 67f4 680a 6834 6680 66e2 65ea 6604 62b6 4fea 500a 5020 504a 5064 507c 4ec2 4ee2 4f2a 4f4a 4f74 4f9a 4e48 4e68 4d1c 4d3c 30d0 3846 3866 3886 35c0 35e0 3600 333a 335a 337a 307c 5db8 5c86 5ca2 5ce2 5d0a 5d32 5d5a 5d74 5b80 5b96 4a8a 4988 239c 22f2 2518 458a 2ab2 2a08 295e 28b4 4c0a 4c28 4c66 4c84 4b98 4b32 485a 4874 4630 464a 2dce 2d28 2c5a 2c8e 2708
    41c6: sp op
    41d0: L5 = P1DR & L5
    41d8: A = ((P1DR & L5) & 0x87) | 0x10
    41e2: L12 = (L5 & 0x87) | 0x20
    41ee: L11 = (L5 & 0x87) | 0x30
    41f8: Al = B4l | 0x2
    4200: if (B5l != 0) goto L4206
    4202: goto L4286
  L4206:
    420a: L9 = B6l
    4216: B6 = hi(B6)
    421a: L8 = hi(B6)
    4222: P3DR = Al
    4228: P1DR = L11
    422a: P1DR = L11
    422e: L10 = 0x0
  L4232:
    4238: if (L10 >=u 0x1) goto L424a
    423c: P1DR = A
    4244: L10 = L10 + 1
    4248: goto L4232
  L424a:
    424e: P1DR = L11
    4250: P1DR = L11
    4256: P3DR = L8
    4258: P1DR = L11
    425a: P1DR = L11
    425e: L10 = 0x0
  L4262:
    4268: if (L10 >=u 0x1) goto L427c
    426e: P1DR = L12
    4276: L10 = L10 + 1
    427a: goto L4262
  L427c:
    4280: P1DR = L11
    4282: P1DR = L11
    4284: goto L4296
  L4286:
    428a: L9 = B6l
    4292: L8 = B6l
  L4296:
    429a: P3DR = B4l
    42a0: P1DR = L11
    42a2: P1DR = L11
    42a6: L10 = 0x0
  L42aa:
    42b0: if (L10 >=u 0x1) goto L42c2
    42b4: P1DR = A
    42bc: L10 = L10 + 1
    42c0: goto L42aa
  L42c2:
    42c6: P1DR = L11
    42c8: P1DR = L11
    42ce: P3DR = L9
    42d0: P1DR = L11
    42d2: P1DR = L11
    42d6: L10 = 0x0
  L42da:
    42e0: if (L10 >=u 0x1) goto L42f4
    42e6: P1DR = L12
    42ee: L10 = L10 + 1
    42f2: goto L42da
  L42f4:
    42f8: P1DR = L11
    42fa: P1DR = L11
    4300: if (B5l == 0) goto L4362
    4306: P1DR = L11
    4308: P1DR = L11
    430e: P3DR = B5l
    4310: P1DR = L11
    4312: P1DR = L11
    4316: L10 = 0x0
  L431a:
    4320: if (L10 >=u 0x1) goto L4332
    4324: P1DR = A
    432c: L10 = L10 + 1
    4330: goto L431a
  L4332:
    4336: P1DR = L11
    4338: P1DR = L11
    433c: L10 = 0x0
  L4340:
    4346: if (L10 >=u 0x1) goto L435a
    434c: P1DR = L12
    4354: L10 = L10 + 1
    4358: goto L4340
  L435a:
    435e: P1DR = L11
    4360: P1DR = L11
  L4362:
    4364: P3DR = 0xff
    436a: P1DR = L11
    436c: P1DR = L11
    4370: L10 = 0x0
  L4374:
    437a: if (L10 >=u 0x1) goto L438c
    437e: P1DR = A
    4386: L10 = L10 + 1
    438a: goto L4374
  L438c:
    4390: P1DR = L11
    4392: P1DR = L11
    4398: P1DR = P1DR | 0x3f
    439e: sp op
    43ac: return

// ==== 43ae unused_bus_write12  callers: NONE
    43ca: Al = P1DR & Al
    43d2: L20 = ((P1DR & Al) & 0x87) | 0x10
    43dc: L18 = (Al & 0x87) | 0x20
    43ee: P3DR = B0l | 0x2
    43f0: L19 = B0l | 0x2
    43f4: P1DR = (Al & 0x87) | 0x30
    43f6: P1DR = (Al & 0x87) | 0x30
    43f8: L17 = (Al & 0x87) | 0x30
    43fe: L16 = 0x0
  L4402:
    4408: if (L16 >=u 0x1) goto L441a
    440c: P1DR = L20
    4414: L16 = L16 + 1
    4418: goto L4402
  L441a:
    441e: P1DR = L17
    4420: P1DR = L17
    4426: P3DR = B2l
    4428: P1DR = L17
    442a: P1DR = L17
    442e: L16 = 0x0
  L4432:
    4438: if (L16 >=u 0x1) goto L444c
    443e: P1DR = L18
    4446: L16 = L16 + 1
    444a: goto L4432
  L444c:
    4450: P1DR = L17
    4452: P1DR = L17
    4458: P3DR = B0l
    445a: P1DR = L17
    445c: P1DR = L17
    4460: L16 = 0x0
  L4464:
    446a: if (L16 >=u 0x1) goto L447c
    446e: P1DR = L20
    4476: L16 = L16 + 1
    447a: goto L4464
  L447c:
    4480: P1DR = L17
    4482: P1DR = L17
    4488: P3DR = B3l
    448a: P1DR = L17
    448c: P1DR = L17
    4490: L16 = 0x0
  L4494:
    449a: if (L16 >=u 0x1) goto L44ae
    44a0: P1DR = L18
    44a8: L16 = L16 + 1
    44ac: goto L4494
  L44ae:
    44b2: P1DR = L17
    44b4: P1DR = L17
    44b6: P1DR = L17
    44b8: P1DR = L17
    44be: P3DR = B1l
    44c0: P1DR = L17
    44c2: P1DR = L17
    44c6: L16 = 0x0
  L44ca:
    44d0: if (L16 >=u 0x1) goto L44e2
    44d4: P1DR = L20
    44dc: L16 = L16 + 1
    44e0: goto L44ca
  L44e2:
    44e6: P1DR = L17
    44e8: P1DR = L17
    44ec: P3DR = 0xff
    44ee: P1DR = L17
    44f0: P1DR = L17
    44f4: L16 = 0x0
  L44f8:
    44fe: if (L16 >=u 0x1) goto L4510
    4502: P1DR = L20
    450a: L16 = L16 + 1
    450e: goto L44f8
  L4510:
    4514: P1DR = L17
    4516: P1DR = L17
    451c: P1DR = P1DR | 0x3f
    4522: sp op
    4530: return

// ==== 4532 cmd5a_ext_scan  callers: 58d0
    454c: if (Al != 0x1) goto L456a
    4552: L20 = 0x8
    455a: if (ch_mode.bit3 == 0) goto L4562
    4560: L20 = 0xc
  L4562:
    4566: L18 = 0x5a04
  L456a:
    456e: if (Al != 0) goto L457c
    4572: L20 = 0x0
    4578: L18 = 0x5a02
  L457c:
    458a: r6 = io_write({hi(L20):0xf3}, {hi(L20):0x84}, {hi(L20):0x0}, L20)
    4598: r6 = send2(L18)
    45a0: sp op
    45ae: return

// ==== 45b0 cmd4c_shift_move  callers: NONE
    45c6: shift_dir = Al
    45cc: if (Al.bit7 != 0) goto L4614
    45d0: if (Al.bit5 == 0) goto L45f4
    45d2: r6 = shift_step({r6h:Al})
    45e0: L16 = 0x1aa
    45ea: r6 = timer_b_start(0x4688, 0x1aa, 0xff)
    45f2: goto L4612
  L45f4:
    4602: r6 = timer_b_start(0x4688, 0x1, 0x0)
    460e: r6 = send2(0x4cff)
  L4612:
    4612: goto L4674
  L4614:
    4620: shift_a.w = 0x800
    4624: shift_b.w = 0x800
    4630: r6 = io_write(0x8f1, 0x845, 0x878, 0x800)
    464a: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
    465e: r6 = send4(0x8f00, shift_a.w)
    466e: r6 = send4(0x8e00, shift_b.w)
  L4674:
    4686: return

// ==== 4688 shift_step  callers: 45d2
    469a: sp op
    46a2: if (mag_code <=u 0x7e) goto L46b8
    46a8: L12 = 0x3
    46b0: L10 = 0x9
    46b4: goto L474c
    46b8: r6 = 0x9
  L46b8:
    46ba: if (r6l <=u 0x77) goto L46ce
    46c0: L12 = 0x6
    46c8: L10 = 0xf
    46cc: goto L474c
    46ce: r6 = 0xf
  L46ce:
    46d0: if (r6l <=u 0x6e) goto L46e4
    46d6: L12 = 0x9
    46de: L10 = 0x1b
    46e2: goto L474c
    46e4: r6 = 0x1b
  L46e4:
    46e6: if (r6l <=u 0x66) goto L46fa
    46ec: L12 = 0x12
    46f4: L10 = 0x33
    46f8: goto L474c
    46fa: r6 = 0x33
  L46fa:
    46fc: if (r6l <=u 0x5e) goto L4710
    4702: L12 = 0x1e
    470a: L10 = 0x5a
    470e: goto L474c
    4710: r6 = 0x5a
  L4710:
    4712: if (r6l <=u 0x57) goto L4726
    4718: L12 = 0x33
    4720: L10 = 0x96
    4724: goto L474c
    4726: r6 = 0x96
  L4726:
    4728: if (r6l <=u 0x4e) goto L473c
    472e: L12 = 0x63
    4736: L10 = 0x12c
    473a: goto L474c
  L473c:
    4740: L12 = 0xc9
    4748: L10 = 0x258
  L474c:
    4750: A = shift_dir
    4756: if (A.bit4 == 0) goto L4760
    475c: L12 = L10
  L4760:
    4768: r6 = udiv16(L12)
    4776: L8 = 0x1000 - r6
    477a: L12 = r6
    4780: L6 = r6 - 1
    4784: A = A & 0xf
    4788: if (A & 0xf == 0) goto L4794
    478e: if (A == 0x2) goto L4794
    4792: if (A != 0xe) goto L47b6
  L4794:
    479e: if (shift_a.w <=u L6) goto L47b0
    47aa: shift_a.w = shift_a.w - L12
    47ae: goto L47b6
  L47b0:
    47b2: shift_a.w = 0x0
  L47b6:
    47ba: if (A == 0x6) goto L47c4
    47be: if (A == 0x8) goto L47c4
    47c2: if (A != 0xa) goto L47e8
  L47c4:
    47ce: if (shift_a.w >=u L8) goto L47e0
    47da: shift_a.w = shift_a.w + L12
    47de: goto L47e8
  L47e0:
    47e4: shift_a.w = 0xfff
  L47e8:
    47ec: if (A == 0xa) goto L47f6
    47f0: if (A == 0xc) goto L47f6
    47f4: if (A != 0xe) goto L4818
  L47f6:
    4800: if (shift_b.w <=u L6) goto L4812
    480c: shift_b.w = shift_b.w - L12
    4810: goto L4818
  L4812:
    4814: shift_b.w = 0x0
  L4818:
    481c: if (A == 0x2) goto L4826
    4820: if (A == 0x4) goto L4826
    4824: if (A != 0x6) goto L484a
  L4826:
    4830: if (shift_b.w >=u L8) goto L4842
    483c: shift_b.w = shift_b.w + L12
    4840: goto L484a
  L4842:
    4846: shift_b.w = 0xfff
  L484a:
    485a: r6 = io_write({hi(shift_b.w):0xf1}, {hi(shift_b.w):0x45}, {hi(shift_b.w):0x78}, shift_b.w)
    4874: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
    4888: r6 = send4(0x8f00, shift_a.w)
    4898: r6 = send4(0x8e00, shift_b.w)
    48a2: sp op
    48b2: return

// ==== 48b4 cmd0e_shift_b  callers: 5a4e
    48cc: L20 = Al
    48da: if (w:lo(A) & 0x0 != 3584) goto L48e4
    48e0: shift_b.w = B0
  L48e4:
    48f0: if (w:lo(A) & 0x0 == 11776) goto L48f6
    48f2: goto L4978
  L48f6:
    48fc: if (mag_code <=u 0x77) goto L4906
    4902: L18 = 0x1
  L4906:
    490c: if (mag_code <=u 0x66) goto L4918
    4912: L18 = 0x2
    4916: goto L493c
    4918: r6 = 0x2
  L4918:
    491a: if (r6l <=u 0x58) goto L4926
    4920: L18 = 0x4
    4924: goto L493c
    4926: r6 = 0x4
  L4926:
    4928: if (r6l <=u 0x4e) goto L4934
    492e: L18 = 0x5
    4932: goto L493c
  L4934:
    4938: L18 = 0xa
  L493c:
    493e: asm: bld #7,r6l
    4946: r6 = mul16({r6h - r6h -C:L20})
    4950: L18 = r6
    4954: L16 = shift_b.w + r6
    4958: shift_b.w = shift_b.w + r6
    4962: if (w:shift_b.w + r6 <=s 4095) goto L496c
    4968: shift_b.w = 0xfff
    496c: r5 = shift_b.w + r6
  L496c:
    4970: if (r5 >=s 0) goto L4978
    4974: shift_b.w = 0x0
  L4978:
    4988: r6 = io_write({hi(shift_b.w):0xf1}, {hi(shift_b.w):0x45}, {hi(shift_b.w):0x78}, shift_b.w)
    499c: r6 = send4(0x8e00, shift_b.w)
    49a6: sp op
    49b4: return

// ==== 49b6 cmd0f_shift_a  callers: 5a8e
    49ce: L20 = Al
    49dc: if (w:lo(A) & 0x0 != 3840) goto L49e6
    49e2: shift_a.w = B0
  L49e6:
    49f2: if (w:lo(A) & 0x0 == 12032) goto L49f8
    49f4: goto L4a7a
  L49f8:
    49fe: if (mag_code <=u 0x77) goto L4a08
    4a04: L16 = 0x1
  L4a08:
    4a0e: if (mag_code <=u 0x66) goto L4a1a
    4a14: L16 = 0x2
    4a18: goto L4a3e
    4a1a: r6 = 0x2
  L4a1a:
    4a1c: if (r6l <=u 0x58) goto L4a28
    4a22: L16 = 0x4
    4a26: goto L4a3e
    4a28: r6 = 0x4
  L4a28:
    4a2a: if (r6l <=u 0x4e) goto L4a36
    4a30: L16 = 0x5
    4a34: goto L4a3e
  L4a36:
    4a3a: L16 = 0xa
  L4a3e:
    4a40: asm: bld #7,r6l
    4a48: r6 = mul16({r6h - r6h -C:L20})
    4a52: L16 = r6
    4a56: L18 = shift_a.w + r6
    4a5a: shift_a.w = shift_a.w + r6
    4a64: if (w:shift_a.w + r6 <=s 4095) goto L4a6e
    4a6a: shift_a.w = 0xfff
    4a6e: r5 = shift_a.w + r6
  L4a6e:
    4a72: if (r5 >=s 0) goto L4a7a
    4a76: shift_a.w = 0x0
  L4a7a:
    4a8a: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
    4a9e: r6 = send4(0x8f00, shift_a.w)
    4aa8: sp op
    4ab6: return

// ==== 4ab8 split_12bit  callers: 39e6 3a8c 3b0c 4fcc 4ea4 4f0c 4e2a 4cfe 382e 35a8 3322 4bec 4c48
    4ad0: *(B1) = Al
    4ada: A = hi(A)
    4ae2: *(B0) = hi(A)
    4ae4: L16 = hi(A)
    4af6: return

// ==== 4af8 cmd1e02_h_gain  callers: NONE
    4b0c: L15 = B1l
    4b14: L16 = B1
    4b18: if (B1 >=u 0x4) goto L4b4c
    4b20: h_gain[B1] = L15
    4b32: r6 = io_write(0xf1, 0x59, 0x0, L15)
    4b46: r6 = send4(0x1e82, B7)
  L4b4c:
    4b5c: return

// ==== 4b5e cmd1e00_h_offset  callers: NONE
    4b72: L15 = B1l
    4b7a: L16 = B1
    4b7e: if (B1 >=u 0x4) goto L4bb2
    4b86: h_offset[B1] = L15
    4b98: r6 = io_write(0xf1, 0x58, 0x0, L15)
    4bac: r6 = send4(0x1e80, B7)
  L4bb2:
    4bc2: return

// ==== 4bc4 cmd40_pmt_hv  callers: 566a
    4bda: if (Al != 0x4) goto L4c32
    4bec: r6 = split_12bit(cont_sei.w, r7 + 2, r7 + 1)
    4c0a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L15 ^ 0xff})
    4c28: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L16 ^ 0xff})
  L4c32:
    4c38: if (Al != 0x2) goto L4c8e
    4c48: r6 = split_12bit(0x0, r7 + 2, r7 + 1)
    4c66: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L15 ^ 0xff})
    4c84: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L16 ^ 0xff})
  L4c8e:
    4c9e: return

// ==== 4ca0 cmd4f_signal  callers: 5e26 5e44 5684
    4cb2: sp op
    4cba: if (L3 <u 0x10) goto L4cc0
    4cbc: r6l = L3
    4cbc: goto L4e7c
    4cc0: r6h = 0xff
    4cc0: r6l = L3
  L4cc0:
    4cc2: if (r6l <=u 0x1) goto L4cc8
    4cc4: goto L4d54
  L4cc8:
    4cca: if (r6l != 0x1) goto L4cdc
    4cd0: L12 = bri_ref.w
    4cd8: A = cont_ref.w
    4cda: goto L4cea
  L4cdc:
    4ce0: L12 = bri_sei.w
    4ce8: A = cont_sei.w
  L4cea:
    4cfe: r6 = split_12bit(A, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    4d1c: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    4d3c: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
    4d4a: A = 0x400
    4d4c: L8 = 0x0
    4d50: goto L4e78
    4d54: r6 = 0x400
  L4d54:
    4d56: if (r6l != 0x2) goto L4d72
    4d5a: r6 = cmd50_shadow({r6h:0x0})
    4d60: L8 = 0x2
    4d68: A = cont_topo.w
    4d6e: L12 = bri_topo.w
  L4d72:
    4d78: if (L3 != 0x3) goto L4d94
    4d7c: r6 = cmd50_shadow({r6h:0x0})
    4d82: L8 = 0x3
    4d8a: A = cont_compo.w
    4d90: L12 = bri_compo.w
  L4d94:
    4d9a: if (L3 != 0x4) goto L4db6
    4d9e: r6 = cmd50_shadow({r6h:0x1})
    4da4: L8 = 0x3
    4dac: A = cont_shadow.w
    4db2: L12 = bri_shadow.w
  L4db6:
    4dbc: if (L3 != 0x5) goto L4dd4
    4dc2: L8 = dh_latch
    4dce: r6 = send4(0x7202, 0x0)
  L4dd4:
    4dda: if (L3 != 0x6) goto L4df4
    4de0: L8 = dh_latch
    4dee: r6 = send4(0x7202, 0x1)
  L4df4:
    4dfa: if (L3 <u 0x7) goto L4e78
    4dfe: if (L3 >=u 0xc) goto L4e78
    4e02: if (L3 == 0x8) goto L4e78
    4e06: L8 = 0x1
    4e12: L12 = bri_option.w
    4e24: A = cont_option.w
    4e2a: r6 = split_12bit(cont_option.w, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    4e48: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    4e68: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
    4e76: A = 0x400
  L4e78:
    4e78: goto L4fa4
  L4e7c:
    4e7e: if (r6l <=u 0x16) goto L4e84
    4e80: goto L4fa4
  L4e84:
    4e86: if (r6l == 0x16) goto L4eec
    4e8a: if (r6l == 0x14) goto L4eec
    4e9e: A = cont_option.w
    4ea4: r6 = split_12bit(cont_option.w, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    4ec2: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    4ee2: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
  L4eec:
    4ef2: if (signal >=u 0x10) goto L4f54
    4f04: A = 0x0
    4f0c: r6 = split_12bit(0x0, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    4f2a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    4f4a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
  L4f54:
    4f56: L8 = 0x1
    4f5e: L12 = bri_option.w
    4f66: A = 0x400
    4f74: r6 = io_write(0xf2, 0xc8, 0x0, 0x0)
    4f88: L6 = (L3 & 0x7) | 0x80
    4f9a: r6 = io_write({r6h:0xf2}, {r6h:0xc8}, {r6h:0x0}, (L3 & 0x7) | 0x80)
  L4fa4:
    4faa: if (L3 >=u 0x10) goto L502a
    4fb2: if (signal <u 0x10) goto L502a
    4fc4: A = 0x0
    4fcc: r6 = split_12bit(0x0, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    4fea: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    500a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
    5020: r6 = io_write(0xf2, 0xc8, 0x0, 0x0)
  L502a:
    5038: dh_latch = (dh_latch & 0xfc) | L8
    504a: r6 = io_write({r6h:0xf2}, {r6h:0xa0}, {r6h:0x0}, (dh_latch & 0xfc) | L8)
    5064: r6 = io_write({hi(L12):0xf2}, {hi(L12):0xad}, {hi(L12):0xc0}, L12)
    507c: r6 = io_write({hi(A):0xf2}, {hi(A):0xac}, {hi(A):0xc0}, A)
    508a: signal = L3
    5094: r6 = send2({0x0 | 0x4f:L3 | 0x80})
    509c: sp op
    50aa: return

// ==== 50ac port_init  callers: 3f1a
    50be: SYSCR = 0xc5
    50c2: P1DDR = 0xbf
    50c6: P2DDR = 0xff
    50c8: P3DDR = 0xff
    50ca: P4DDR = 0xff
    50cc: P6DDR = 0xff
    50d0: P8DDR = 0x80
    50d4: P9DDR = 0xff
    50d6: asm: orc #h80,ccr
    50e0: L16 = 0x12
    50ee: r6 = tmr0_init({r6h:0x12}, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    50f6: sp op
    5100: {r6h:0x0} = 0x13
    510e: r6 = tmr1_init(0x13, 0x0, 0x0, 0x80, 0xf0, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    5116: sp op
    5120: 0x0 = 0x2
    513c: r6 = frt_init(0x0, 0x1, 0x0, 0x7800, 0x3c00, 0x2, 0x0, 0x0, 0x0, 0x80, 0xf0, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    5144: sp op
    5146: asm: andc #h7f,ccr
    514a: P6DR = 0xff
    514e: P1DR = 0x3f
    5152: P3DR = 0xff
    5154: P2DR = 0xff
    5166: return

// ==== 5168 defaults_init  callers: 3f24
    517a: sp op
    517e: B4 = 0x0
  L5182:
    5188: if (B4 >=u 0x8) goto L51b8
    5192: stig_table[0x1c * B4].w = 0x800
    51a2: mf938[0x1c * B4].w = 0x800
    51a8: r6 = rxq_read(r7)
    51b2: B4 = B4 + 1
    51b6: goto L5182
  L51b8:
    51ba: B4 = 0x0
  L51be:
    51c4: if (B4 >=u 0x8) goto L51f4
    51ce: mf93a[0x1c * B4].w = 0x800
    51de: mf93c[0x1c * B4].w = 0x800
    51e4: r6 = rxq_read(r7)
    51ee: B4 = B4 + 1
    51f2: goto L51be
  L51f4:
    51f6: B4 = 0x0
  L51fa:
    5200: if (B4 >=u 0x8) goto L5230
    520a: mf93e[0x1c * B4].w = 0x800
    521a: mf940[0x1c * B4].w = 0x800
    5220: r6 = rxq_read(r7)
    522a: B4 = B4 + 1
    522e: goto L51fa
  L5230:
    5232: B4 = 0x0
  L5236:
    523c: if (B4 >=u 0x8) goto L526c
    5246: mf942[0x1c * B4].w = 0x800
    5256: mf944[0x1c * B4].w = 0x800
    525c: r6 = rxq_read(r7)
    5266: B4 = B4 + 1
    526a: goto L5236
  L526c:
    526e: B4 = 0x0
  L5272:
    5278: if (B4 >=u 0x8) goto L52a8
    5282: mf946[0x1c * B4].w = 0x800
    5292: mf948[0x1c * B4].w = 0x800
    5298: r6 = rxq_read(r7)
    52a2: B4 = B4 + 1
    52a6: goto L5272
  L52a8:
    52aa: B4 = 0x0
  L52ae:
    52b4: if (B4 >=u 0x8) goto L52e4
    52be: mf94a[0x1c * B4].w = 0x800
    52ce: mf94c[0x1c * B4].w = 0x800
    52d4: r6 = rxq_read(r7)
    52de: B4 = B4 + 1
    52e2: goto L52ae
  L52e4:
    52e6: B4 = 0x0
  L52ea:
    52f0: if (B4 >=u 0x8) goto L5320
    52fa: mf94e[0x1c * B4].w = 0x800
    530a: mf950[0x1c * B4].w = 0x800
    5310: r6 = rxq_read(r7)
    531a: B4 = B4 + 1
    531e: goto L52ea
  L5320:
    5322: B4 = 0x0
  L5326:
    532c: if (B4 >=u 0x3) goto L5358
    5334: afc_table[0x6 * B4] = 0x80
    5342: mfa17[0x6 * B4] = 0x80
    5348: r6 = rxq_read(r7)
    5352: B4 = B4 + 1
    5356: goto L5326
  L5358:
    535a: B4 = 0x0
  L535e:
    5364: if (B4 >=u 0x3) goto L5390
    536c: mfa18[0x6 * B4] = 0x80
    537a: mfa19[0x6 * B4] = 0x80
    5380: r6 = rxq_read(r7)
    538a: B4 = B4 + 1
    538e: goto L535e
  L5390:
    5392: B4 = 0x0
  L5396:
    539c: if (B4 >=u 0x3) goto L53c8
    53a4: mfa1a[0x6 * B4] = 0x80
    53b2: mfa1b[0x6 * B4] = 0x80
    53b8: r6 = rxq_read(r7)
    53c2: B4 = B4 + 1
    53c6: goto L5396
  L53c8:
    53ca: B4 = 0x0
  L53ce:
    53d4: if (B4 >=u 0x4) goto L53f4
    53da: h_offset[B4] = 0x80
    53de: v_offset[B4] = 0x80
    53e4: r6 = rxq_read(r7)
    53ee: B4 = B4 + 1
    53f2: goto L53ce
  L53f4:
    53f6: B4 = 0x0
  L53fa:
    5400: if (B4 >=u 0x4) goto L5420
    5406: h_gain[B4] = 0x80
    540a: v_gain[B4] = 0x80
    5410: r6 = rxq_read(r7)
    541a: B4 = B4 + 1
    541e: goto L53fa
  L5420:
    5422: B4 = 0x0
  L5426:
    542c: if (B4 >=u 0x6) goto L5468
    5432: r6l = B4
    5432: r6h = 0x0
    5432: r5l = 0x3
  L5432:
    5436: if (r5l - 1 != 0) goto L5432
    543c: h_pos[r6 + r6].w = 0x800
    5448: r6h = 0x0
    5448: r6l = B4
    5448: r5l = 0x3
  L5448:
    544c: if (r5l - 1 != 0) goto L5448
    5452: v_pos[r6 + r6].w = 0x800
    5458: r6 = rxq_read(r7)
    5462: B4 = B4 + 1
    5466: goto L5426
  L5468:
    546a: B4 = 0x0
  L546e:
    5474: if (B4 >=u 0x6) goto L54b0
    547a: r6l = B4
    547a: r6h = 0x0
    547a: r5l = 0x3
  L547a:
    547e: if (r5l - 1 != 0) goto L547a
    5484: mf878[r6 + r6].w = 0x800
    5490: r6h = 0x0
    5490: r6l = B4
    5490: r5l = 0x3
  L5490:
    5494: if (r5l - 1 != 0) goto L5490
    549a: mf8d8[r6 + r6].w = 0x800
    54a0: r6 = rxq_read(r7)
    54aa: B4 = B4 + 1
    54ae: goto L546e
  L54b0:
    54b2: B4 = 0x0
  L54b6:
    54bc: if (B4 >=u 0x6) goto L54f8
    54c2: r6l = B4
    54c2: r6h = 0x0
    54c2: r5l = 0x3
  L54c2:
    54c6: if (r5l - 1 != 0) goto L54c2
    54cc: mf87a[r6 + r6].w = 0x800
    54d8: r6h = 0x0
    54d8: r6l = B4
    54d8: r5l = 0x3
  L54d8:
    54dc: if (r5l - 1 != 0) goto L54d8
    54e2: mf8da[r6 + r6].w = 0x800
    54e8: r6 = rxq_read(r7)
    54f2: B4 = B4 + 1
    54f6: goto L54b6
  L54f8:
    54fa: B4 = 0x0
  L54fe:
    5504: if (B4 >=u 0x6) goto L5540
    550a: r6l = B4
    550a: r6h = 0x0
    550a: r5l = 0x3
  L550a:
    550e: if (r5l - 1 != 0) goto L550a
    5514: mf87c[r6 + r6].w = 0x800
    5520: r6h = 0x0
    5520: r6l = B4
    5520: r5l = 0x3
  L5520:
    5524: if (r5l - 1 != 0) goto L5520
    552a: mf8dc[r6 + r6].w = 0x800
    5530: r6 = rxq_read(r7)
    553a: B4 = B4 + 1
    553e: goto L54fe
  L5540:
    5542: B4 = 0x0
  L5546:
    554c: if (B4 >=u 0x6) goto L5588
    5552: r6l = B4
    5552: r6h = 0x0
    5552: r5l = 0x3
  L5552:
    5556: if (r5l - 1 != 0) goto L5552
    555c: h_size[r6 + r6].w = 0x800
    5568: r6h = 0x0
    5568: r6l = B4
    5568: r5l = 0x3
  L5568:
    556c: if (r5l - 1 != 0) goto L5568
    5572: v_size[r6 + r6].w = 0x800
    5578: r6 = rxq_read(r7)
    5582: B4 = B4 + 1
    5586: goto L5546
  L5588:
    558a: B4 = 0x0
  L558e:
    5594: if (B4 >=u 0x6) goto L55d0
    559a: r6l = B4
    559a: r6h = 0x0
    559a: r5l = 0x3
  L559a:
    559e: if (r5l - 1 != 0) goto L559a
    55a4: mf8a8[r6 + r6].w = 0x800
    55b0: r6h = 0x0
    55b0: r6l = B4
    55b0: r5l = 0x3
  L55b0:
    55b4: if (r5l - 1 != 0) goto L55b0
    55ba: mf908[r6 + r6].w = 0x800
    55c0: r6 = rxq_read(r7)
    55ca: B4 = B4 + 1
    55ce: goto L558e
  L55d0:
    55d2: B4 = 0x0
  L55d6:
    55dc: if (B4 >=u 0x6) goto L5618
    55e2: r6l = B4
    55e2: r6h = 0x0
    55e2: r5l = 0x3
  L55e2:
    55e6: if (r5l - 1 != 0) goto L55e2
    55ec: mf8aa[r6 + r6].w = 0x800
    55f8: r6h = 0x0
    55f8: r6l = B4
    55f8: r5l = 0x3
  L55f8:
    55fc: if (r5l - 1 != 0) goto L55f8
    5602: mf90a[r6 + r6].w = 0x800
    5608: r6 = rxq_read(r7)
    5612: B4 = B4 + 1
    5616: goto L55d6
  L5618:
    561a: B4 = 0x0
  L561e:
    5624: if (B4 >=u 0x6) goto L5660
    562a: r6l = B4
    562a: r6h = 0x0
    562a: r5l = 0x3
  L562a:
    562e: if (r5l - 1 != 0) goto L562a
    5634: mf8ac[r6 + r6].w = 0x800
    5640: r6h = 0x0
    5640: r6l = B4
    5640: r5l = 0x3
  L5640:
    5644: if (r5l - 1 != 0) goto L5640
    564a: mf90c[r6 + r6].w = 0x800
    5650: r6 = rxq_read(r7)
    565a: B4 = B4 + 1
    565e: goto L561e
  L5660:
    5662: blanked = 0x0
    5666: blank_lock = 0x0
    566a: r6 = cmd40_pmt_hv({r6h:0x0})
  L566e:
    566e: r6 = rxq_empty(r6)
    5672: B5l = r6l
    5678: if (r6l == 0xff) goto L5682
    567c: r6 = rxq_read(r7)
    5680: goto L566e
  L5682:
    5684: r6 = cmd4f_signal({r6h:0x0})
  L5688:
    5688: r6 = rxq_empty(r6)
    568c: B5l = r6l
    5692: if (r6l == 0xff) goto L569c
    5696: r6 = rxq_read(r7)
    569a: goto L5688
  L569c:
    56a6: r6 = cmd05_shift_x(0x580, 0x80)
  L56ac:
    56ac: r6 = rxq_empty(r6)
    56b0: B5l = r6l
    56b6: if (r6l == 0xff) goto L56c0
    56ba: r6 = rxq_read(r7)
    56be: goto L56ac
  L56c0:
    56ca: r6 = cmd07_shift_y(0x780, 0x80)
  L56d0:
    56d0: r6 = rxq_empty(r6)
    56d4: B5l = r6l
    56da: if (r6l == 0xff) goto L56e4
    56de: r6 = rxq_read(r7)
    56e2: goto L56d0
  L56e4:
    56ee: r6 = cmd04_tilt_x(0x480, 0x80)
  L56f4:
    56f4: r6 = rxq_empty(r6)
    56f8: B5l = r6l
    56fe: if (r6l == 0xff) goto L5708
    5702: r6 = rxq_read(r7)
    5706: goto L56f4
  L5708:
    5712: r6 = cmd06_tilt_y(0x680, 0x80)
  L5718:
    5718: r6 = rxq_empty(r6)
    571c: B5l = r6l
    5722: if (r6l == 0xff) goto L572c
    5726: r6 = rxq_read(r7)
    572a: goto L5718
  L572c:
    5732: r6 = cmd08_cl1(0x800, 0x800)
  L5738:
    5738: r6 = rxq_empty(r6)
    573c: B5l = r6l
    5742: if (r6l == 0xff) goto L5768
    5746: r6 = rxq_read(r7)
    5752: r6h = hi(r7) + 0x0 +C
    5752: r6l = lo(r7) + 0x18
  L5752:
    575a: if (r4l + 0xff != 0) goto L5752
    575c: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5764: sp op
    5766: goto L5738
  L5768:
    5772: r6 = cmd09_ol(0x900, 0x97e, 0x97e)
  L5778:
    5778: r6 = rxq_empty(r6)
    577c: B5l = r6l
    5782: if (r6l == 0xff) goto L57a8
    5786: r6 = rxq_read(r7)
    5792: r6h = hi(r7) + 0x0 +C
    5792: r6l = lo(r7) + 0x18
  L5792:
    579a: if (r4l + 0xff != 0) goto L5792
    579c: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    57a4: sp op
    57a6: goto L5778
  L57a8:
    57b2: r6 = cmd09_ol(0x901, 0x800, 0x800)
  L57b8:
    57b8: r6 = rxq_empty(r6)
    57bc: B5l = r6l
    57c2: if (r6l == 0xff) goto L57e8
    57c6: r6 = rxq_read(r7)
    57d2: r6h = hi(r7) + 0x0 +C
    57d2: r6l = lo(r7) + 0x18
  L57d2:
    57da: if (r4l + 0xff != 0) goto L57d2
    57dc: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    57e4: sp op
    57e6: goto L57b8
  L57e8:
    57ec: r6 = cmd00_kv(0x0, 0x0, 0x0)
  L57f2:
    57f2: r6 = rxq_empty(r6)
    57f6: B5l = r6l
    57fc: if (r6l == 0xff) goto L5822
    5800: r6 = rxq_read(r7)
    580c: r6h = hi(r7) + 0x0 +C
    580c: r6l = lo(r7) + 0x18
  L580c:
    5814: if (r4l + 0xff != 0) goto L580c
    5816: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    581e: sp op
    5820: goto L57f2
  L5822:
    5824: ch_mode = 0x0
  L5828:
    5828: r6 = rxq_empty(r6, *(r6 - 2).w)
    582c: B5l = r6l
    5832: if (r6l == 0xff) goto L5858
    5836: r6 = rxq_read(r7, *(r6 - 2).w)
    5842: r6h = hi(r7) + 0x0 +C
    5842: r6l = lo(r7) + 0x18
  L5842:
    584a: if (r4l + 0xff != 0) goto L5842
    584c: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    5854: sp op
    5856: goto L5828
  L5858:
    585a: r6 = cmd4b_scan_mode({r6h:0x1}, *(r6 - 2).w, *(r6 - 2).w)
  L585e:
    585e: r6 = rxq_empty(r6, *(r6 - 2).w, *(r6 - 2).w)
    5862: B5l = r6l
    5868: if (r6l == 0xff) goto L588e
    586c: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w)
    5878: r6h = hi(r7) + 0x0 +C
    5878: r6l = lo(r7) + 0x18
  L5878:
    5880: if (r4l + 0xff != 0) goto L5878
    5882: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    588a: sp op
    588c: goto L585e
  L588e:
    5898: r6 = cmd0d_magnification(0xd09, 0x9, 0x9, 0x9, 0x9)
  L589e:
    589e: r6 = rxq_empty(r6)
    58a2: B5l = r6l
    58a8: if (r6l == 0xff) goto L58ce
    58ac: r6 = rxq_read(r7)
    58b8: r6h = hi(r7) + 0x0 +C
    58b8: r6l = lo(r7) + 0x18
  L58b8:
    58c0: if (r4l + 0xff != 0) goto L58b8
    58c2: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    58ca: sp op
    58cc: goto L589e
  L58ce:
    58d0: r6 = cmd5a_ext_scan({r6h:0x0}, *(r6 - 2).w)
  L58d4:
    58d4: r6 = rxq_empty(r6, *(r6 - 2).w)
    58d8: B5l = r6l
    58de: if (r6l == 0xff) goto L5904
    58e2: r6 = rxq_read(r7, *(r6 - 2).w)
    58ee: r6h = hi(r7) + 0x0 +C
    58ee: r6l = lo(r7) + 0x18
  L58ee:
    58f6: if (r4l + 0xff != 0) goto L58ee
    58f8: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    5900: sp op
    5902: goto L58d4
  L5904:
    590e: r6 = cmd0a_stig_x(0xa00, 0x800, 0x800, 0x800)
  L5914:
    5914: r6 = rxq_empty(r6)
    5918: B5l = r6l
    591e: if (r6l == 0xff) goto L5944
    5922: r6 = rxq_read(r7)
    592e: r6h = hi(r7) + 0x0 +C
    592e: r6l = lo(r7) + 0x18
  L592e:
    5936: if (r4l + 0xff != 0) goto L592e
    5938: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5940: sp op
    5942: goto L5914
  L5944:
    594e: r6 = cmd0b_stig_y(0xb00, 0x800, 0x800)
  L5954:
    5954: r6 = rxq_empty(r6)
    5958: B5l = r6l
    595e: if (r6l == 0xff) goto L5984
    5962: r6 = rxq_read(r7)
    596e: r6h = hi(r7) + 0x0 +C
    596e: r6l = lo(r7) + 0x18
  L596e:
    5976: if (r4l + 0xff != 0) goto L596e
    5978: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5980: sp op
    5982: goto L5954
  L5984:
    598e: r6 = cmd10_afc(0x1000, 0x800, 0x800)
  L5994:
    5994: r6 = rxq_empty(r6)
    5998: B5l = r6l
    599e: if (r6l == 0xff) goto L59c4
    59a2: r6 = rxq_read(r7)
    59ae: r6h = hi(r7) + 0x0 +C
    59ae: r6l = lo(r7) + 0x18
  L59ae:
    59b6: if (r4l + 0xff != 0) goto L59ae
    59b8: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    59c0: sp op
    59c2: goto L5994
  L59c4:
    59ce: r6 = cmd11_afc_align_b(0x1180, 0x80, 0x80)
  L59d4:
    59d4: r6 = rxq_empty(r6)
    59d8: B5l = r6l
    59de: if (r6l == 0xff) goto L5a04
    59e2: r6 = rxq_read(r7)
    59ee: r6h = hi(r7) + 0x0 +C
    59ee: r6l = lo(r7) + 0x18
  L59ee:
    59f6: if (r4l + 0xff != 0) goto L59ee
    59f8: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5a00: sp op
    5a02: goto L59d4
  L5a04:
    5a0e: r6 = cmd12_afc_align_a(0x1280, 0x80, 0x80)
  L5a14:
    5a14: r6 = rxq_empty(r6)
    5a18: B5l = r6l
    5a1e: if (r6l == 0xff) goto L5a44
    5a22: r6 = rxq_read(r7)
    5a2e: r6h = hi(r7) + 0x0 +C
    5a2e: r6l = lo(r7) + 0x18
  L5a2e:
    5a36: if (r4l + 0xff != 0) goto L5a2e
    5a38: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5a40: sp op
    5a42: goto L5a14
  L5a44:
    5a4e: r6 = cmd0e_shift_b(0xe80, 0x800, 0x800)
  L5a54:
    5a54: r6 = rxq_empty(r6)
    5a58: B5l = r6l
    5a5e: if (r6l == 0xff) goto L5a84
    5a62: r6 = rxq_read(r7)
    5a6e: r6h = hi(r7) + 0x0 +C
    5a6e: r6l = lo(r7) + 0x18
  L5a6e:
    5a76: if (r4l + 0xff != 0) goto L5a6e
    5a78: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5a80: sp op
    5a82: goto L5a54
  L5a84:
    5a8e: r6 = cmd0f_shift_a(0xf80, 0x800, 0x800)
  L5a94:
    5a94: r6 = rxq_empty(r6)
    5a98: B5l = r6l
    5a9e: if (r6l == 0xff) goto L5ac4
    5aa2: r6 = rxq_read(r7)
    5aae: r6h = hi(r7) + 0x0 +C
    5aae: r6l = lo(r7) + 0x18
  L5aae:
    5ab6: if (r4l + 0xff != 0) goto L5aae
    5ab8: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5ac0: sp op
    5ac2: goto L5a94
  L5ac4:
    5ac6: r6 = cmd4a_dfu({r6h:0x0}, *(r6 - 2).w)
  L5aca:
    5aca: r6 = rxq_empty(r6, *(r6 - 2).w)
    5ace: B5l = r6l
    5ad4: if (r6l == 0xff) goto L5afa
    5ad8: r6 = rxq_read(r7, *(r6 - 2).w)
    5ae4: r6h = hi(r7) + 0x0 +C
    5ae4: r6l = lo(r7) + 0x18
  L5ae4:
    5aec: if (r4l + 0xff != 0) goto L5ae4
    5aee: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    5af6: sp op
    5af8: goto L5aca
  L5afa:
    5afc: r6 = cmd49_wobbler({r6h:0x0}, *(r6 - 2).w, *(r6 - 2).w)
  L5b00:
    5b00: r6 = rxq_empty(r6, *(r6 - 2).w, *(r6 - 2).w)
    5b04: B5l = r6l
    5b0a: if (r6l == 0xff) goto L5b30
    5b0e: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w)
    5b1a: r6h = hi(r7) + 0x0 +C
    5b1a: r6l = lo(r7) + 0x18
  L5b1a:
    5b22: if (r4l + 0xff != 0) goto L5b1a
    5b24: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5b2c: sp op
    5b2e: goto L5b00
  L5b30:
    5b32: r6 = cmd50_shadow({r6h:0x0}, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
  L5b36:
    5b36: r6 = rxq_empty(r6, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5b3a: B5l = r6l
    5b40: if (r6l == 0xff) goto L5b66
    5b44: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5b50: r6h = hi(r7) + 0x0 +C
    5b50: r6l = lo(r7) + 0x18
  L5b50:
    5b58: if (r4l + 0xff != 0) goto L5b50
    5b5a: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5b62: sp op
    5b64: goto L5b36
  L5b66:
    5b68: auto_variant = 0x0
    5b70: scan_mode_saved = scan_mode
    5b80: r6 = io_write(0xf2, 0xc8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0)
    5b96: r6 = io_write(0xf0, 0x14, 0x0, 0x0)
    5ba2: B5 = 0xff
  L5ba6:
    5baa: if (B5 == 0) goto L5c06
    5bb0: r6 = send2(0x772f)
    5bb4: B5 = r6l
  L5bb8:
    5bb8: r6 = rxq_empty(r6)
    5bbc: B5l = r6l
    5bc2: if (r6l == 0xff) goto L5c04
    5bc6: r6 = rxq_read(r7)
    5bd2: r6h = hi(r7) + 0x0 +C
    5bd2: r6l = lo(r7) + 0x18
  L5bd2:
    5bda: if (r4l + 0xff != 0) goto L5bd2
    5bdc: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5be4: sp op
    5bee: r6h = hi(r7) + 0x0 +C
    5bee: r6l = lo(r7) + 0x18
  L5bee:
    5bf6: if (r4l + 0xff != 0) goto L5bee
    5bf8: r6 = sync_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    5c00: sp op
    5c02: goto L5bb8
  L5c04:
    5c04: goto L5ba6
  L5c06:
    5c0a: sp op
    5c1a: return

// ==== 5c1c cmd59_auto_scan  callers: NONE
    5c34: if (Al == 0x1) goto L5c3a
    5c36: goto L5d86
  L5c3a:
    5c3e: if (auto_variant != 0) goto L5c50
    5c42: L17 = 0x9
    5c48: L18 = 0x4
    5c4c: L16 = 0x2
  L5c50:
    5c56: if (auto_variant != 0x1) goto L5c68
    5c5a: L17 = 0x2
    5c60: L18 = 0x8
    5c64: L16 = 0x3
  L5c68:
    5c74: dh_latch = (dh_latch & 0xf3) | L18
    5c86: r6 = io_write({r6h:0xf2}, {r6h:0xa0}, {r6h:0x0}, (dh_latch & 0xf3) | L18)
    5ca2: r6 = io_write(0xf3, 0x80, 0x0, L17)
    5cb0: scan_mode_saved = scan_mode
    5cb8: scan_mode = L16
    5cbc: r6 = apply_magnification({r6h:L16})
    5cc0: r6 = apply_scan_offsets(r6)
    5ccc: r6l = L16
    5ccc: r6h = 0x0
    5ccc: r5l = 0x3
  L5ccc:
    5cd0: if (r5l - 1 != 0) goto L5ccc
    5ce2: r6 = io_write({hi(mf878[r6 + r6].w):0xf3}, {hi(mf878[r6 + r6].w):0x8d}, {hi(mf878[r6 + r6].w):0xac}, mf878[r6 + r6].w)
    5cf4: r6l = L16
    5cf4: r6h = 0x0
    5cf4: r5l = 0x3
  L5cf4:
    5cf8: if (r5l - 1 != 0) goto L5cf4
    5d0a: r6 = io_write({hi(mf8a8[r6 + r6].w):0xf3}, {hi(mf8a8[r6 + r6].w):0x8c}, {hi(mf8a8[r6 + r6].w):0xac}, mf8a8[r6 + r6].w)
    5d1c: r6l = L16
    5d1c: r6h = 0x0
    5d1c: r5l = 0x3
  L5d1c:
    5d20: if (r5l - 1 != 0) goto L5d1c
    5d32: r6 = io_write({hi(mf8d8[r6 + r6].w):0xf3}, {hi(mf8d8[r6 + r6].w):0x91}, {hi(mf8d8[r6 + r6].w):0xb0}, mf8d8[r6 + r6].w)
    5d44: r6l = L16
    5d44: r6h = 0x0
    5d44: r5l = 0x3
  L5d44:
    5d48: if (r5l - 1 != 0) goto L5d44
    5d5a: r6 = io_write({hi(mf908[r6 + r6].w):0xf3}, {hi(mf908[r6 + r6].w):0x90}, {hi(mf908[r6 + r6].w):0xb0}, mf908[r6 + r6].w)
    5d74: r6 = io_write(0xf3, 0x84, 0x0, 0xc)
    5d82: *(0xf7b7).3 = 1
  L5d86:
    5d8c: if (Al != 0x2) goto L5dc2
    5d94: if (ch_mode.bit3 == 0) goto L5dac
    5d9a: L16 = scan_mode_saved
    5d9e: r6 = cmd4b_scan_mode({r6h:scan_mode_saved})
    5da6: *(0xf7b7).3 = 0
    5daa: r6 = 0xf7b7
    5daa: goto L5dc2
  L5dac:
    5db8: r6 = io_write(0xf3, 0x84, 0x0, 0x0)
  L5dc2:
    5dd4: return

// ==== 5dd6 cmd7204_auto_mode  callers: 4100
    5de8: if (Al != 0) goto L5df0
    5dec: auto_variant = 0x0
  L5df0:
    5df6: if (Al != 0x1) goto L5dfe
    5dfa: auto_variant = 0x1
    5dfe: r6l = 0x1
  L5dfe:
    5e0c: return

// ==== 5e0e unused_signal3_with_cl1  callers: NONE
    5e22: if (Al != 0x4) goto L5e3a
    5e26: r6 = cmd4f_signal({r6h:0x3})
    5e34: r6 = cmd08_cl1(0x800, 0xb81)
  L5e3a:
    5e40: if (Al != 0x2) goto L5e48
    5e44: r6 = cmd4f_signal({r6h:0x0})
  L5e48:
    5e56: return

// ==== 5e58 apply_magnification  callers: 8276 7e9e 7e34 6ece 65c6 61bc 5cbc 2526 1e40
    5e6a: sp op
    5e6e: L12 = 0x0
    5e7a: if (w:wd.w >=u 450) goto L5e82
    5e7e: L12 = 0x5
  L5e82:
    5e8a: if (w:wd.w >=u 300) goto L5e92
    5e8e: L12 = 0x9
  L5e92:
    5e9a: if (w:wd.w >=u 180) goto L5ea2
    5e9e: L12 = 0xe
  L5ea2:
    5eaa: if (w:wd.w >=u 110) goto L5eb2
    5eae: L12 = 0x12
  L5eb2:
    5ebc: if (mag_code >=u L12) goto L5ece
    5ec0: mag_code = L12
    5eca: r6 = send2({0x0 | 0x8d:L12})
  L5ece:
    5edc: L12 = mag_code
    5eea: L12 = m94de[mag_code & 0x1f]
    5eee: A = rotl(rotl(rotl(mag_code))) & 0x7
    5ef0: Al = rotl(rotl(rotl(mag_code))) & 0x7
    5ef6: L4 = 0x0
  L5efa:
    5efe: if (L4 == 0) goto L5f04
    5f00: goto L5f9e
  L5f04:
    5f10: r6 = udiv16(0xd800)
    5f14: L10 = r6
    5f20: if (Al >=u A) goto L5f32
    5f2a: r6 = udiv16(L10)
    5f2e: L10 = r6
  L5f32:
    5f3a: if (Al <=u A) goto L5f4c
    5f44: r6 = mul16(L10)
    5f48: L10 = r6
  L5f4c:
    5f50: if (A != 0x4) goto L5f62
    5f5a: r6 = udiv16(L10)
    5f5e: L10 = r6
  L5f62:
    5f6a: if (w:L10 >=u 409) goto L5f8a
    5f72: if (Al >=u 0x3) goto L5f7c
    5f76: Al = Al + 1
    5f7a: goto L5f88
  L5f7c:
    5f7e: Al = 0x3
    5f84: L4 = 0x1
  L5f88:
    5f88: goto L5f9a
  L5f8a:
    5f92: if (w:L10 >=u 4095) goto L5f9a
    5f96: L4 = 0x1
  L5f9a:
    5f9a: goto L5efa
  L5f9e:
    5fb2: r6 = mul32(m956c[kv + kv].w)
    5fbc: r6 = udiv32(r6)
    5fc2: L6 = r6
    5fca: r6 = ulong_to_float(r6)
    5fd6: r6 = float_mul(r6)
    5fda: r6 = float_to_long(r6)
    5fde: L8 = r6
    5fe6: if (w:r6l <=u 4095) goto L6002
    5fee: Al = Al - 1
    5ffa: r6 = udiv16(L8)
    5ffe: L8 = r6
  L6002:
    600a: if (w:L8 >=u 192) goto L602a
    6012: if (Al >=u 0x3) goto L602a
    6016: Al = Al + 1
    6022: r6 = mul16(L8)
    6026: L8 = r6
  L602a:
    6036: r6 = mul32(L10)
    6042: if (w:w:w:r6l <=u 1755) goto L605e
    604a: Al = Al - 1
    6056: r6 = udiv16(L10)
    605a: L10 = r6
  L605e:
    606a: Al = (Al + 0x1) & 0x3
    6070: if (range == (Al + 0x1) & 0x3) goto L60a2
    6080: r6 = io_write(0xf1, 0x40, 0x60, 0x0)
    6098: r6 = io_write(0xf1, 0x41, 0x60, 0x0)
  L60a2:
    60a8: range = Al
    60ba: r6 = io_write({r6h:0xf1}, {r6h:0x50}, {r6h:0x0}, Al)
    60d4: r6 = io_write({hi(L10):0xf1}, {hi(L10):0x40}, {hi(L10):0x60}, L10)
    60ee: r6 = io_write({hi(L10):0xf1}, {hi(L10):0x41}, {hi(L10):0x60}, L10)
    6108: r6 = io_write({hi(L8):0xf3}, {hi(L8):0x94}, {hi(L8):0xa0}, L8)
    6122: r6 = io_write({hi(L8):0xf3}, {hi(L8):0x95}, {hi(L8):0xa0}, L8)
    6130: sp op
    6140: return

// ==== 6142 cmd0d_magnification  callers: 5898
    6154: sp op
    6162: if (w:lo(L2) & 0x0 != 3328) goto L6176
    6168: mag_code = L1
    616e: if (L1 <=u 0x87) goto L6176
    6172: mag_code = 0x87
  L6176:
    6182: if (w:lo(L2) & 0x0 != 11520) goto L61bc
    618a: A = L1
    618c: asm: bld #7,r5l
    6198: L12 = {(r5h - r5h -C) + 0x0 +C:L1 + mag_code}
    619e: if ({(r5h - r5h -C) + 0x0 +C:L1 + mag_code} >=s 0) goto L61a6
    61a2: L12 = 0x0
  L61a6:
    61ae: if (w:L12 <=s 135) goto L61b8
    61b4: L12 = 0x87
    61b8: r6 = 0x87
  L61b8:
    61b8: mag_code = r6l
  L61bc:
    61bc: r6 = apply_magnification(r6)
    61c0: r6 = apply_scan_offsets(r6)
    61c4: r6 = apply_raster(r6)
    61ce: if (focus_aid != 0x1) goto L61e6
    61e0: r6 = cmd0c_dfu_amount({0x0 | 0xc:dfu_amount}, dfu_amount)
  L61e6:
    61ec: if (focus_aid == 0x2) goto L61f2
    61ee: goto L62c0
  L61f2:
    61fe: L10 = m94fe[kv + kv].w
    6208: if (mag_code >u 0x4e) goto L620e
    620a: goto L62a6
    620e: r6h = hi(kv + kv)
    620e: r6l = mag_code
  L620e:
    6228: L8 = rotl(rotl(rotl(r6l))) & 0x7
    622e: L7 = m94de[r6l & 0x1f]
    6238: r6 = mul32(L10)
    6244: r6 = udiv32(r6)
    6248: L10 = r6
    6252: L8 = L8 + 0xfe
    625a: L4 = 0x1
    6260: L6 = 0x0
  L6264:
    6268: if (L8 == 0) goto L6290
    6278: r6 = mul32(L4)
    627c: L4 = r6
    6280: L6 = r5
    628a: L8 = L8 - 1
    628e: goto L6264
  L6290:
    629e: r6 = udiv32(L10)
    62a2: L10 = r6
  L62a6:
    62b6: r6 = io_write({hi(L10):0xf0}, {hi(L10):0x9}, {hi(L10):0x28}, L10)
  L62c0:
    62c8: r6 = send2({0x0 | 0x8d:mag_code})
    62d0: sp op
    62de: return

// ==== 62e0 apply_scan_offsets  callers: 871a 827a 7ea2 7e38 6ed2 6660 65ca 61c0 5cc0 252a 1e44
    62fa: L20 = range & 0xf
    62fe: if (range & 0xf != 0) goto L6304
    6302: L20 = 0x4
  L6304:
    6308: L20 = L20 - 1
    630c: if (L20 - 1 >=u 0x4) goto L6384
    6320: r6 = io_write(0xf1, 0x58, 0x0, h_offset[L20 - 1])
    633e: r6 = io_write(0xf1, 0x59, 0x0, h_gain[L20])
    635c: r6 = io_write(0xf1, 0x54, 0x0, v_offset[L20])
    637a: r6 = io_write(0xf1, 0x55, 0x0, v_gain[L20])
  L6384:
    6398: return

// ==== 639a cmd09_ol  callers: 5772 57b2
    63ac: sp op
    63ae: P6DR.4 = 1
    63be: if (w:lo(L0) & 0x0 == 10496) goto L63c4
    63c0: goto L664a
  L63c4:
    63ca: if (mag_code <=u 0x4e) goto L63da
    63d0: A = 0x1
    63d6: L12 = 0xc8
  L63da:
    63e0: if (mag_code >u 0x4e) goto L63f0
    63e6: L12 = 0x12c
    63ee: A = 0x2
  L63f0:
    63f6: if (mag_code >u 0x46) goto L6406
    63fc: A = 0x2
    6402: L12 = 0x190
  L6406:
    640c: if (mag_code >u 0x3e) goto L641c
    6412: A = 0x3
    6418: L12 = 0x258
  L641c:
    6422: if (mag_code >u 0x37) goto L6432
    6428: A = 0x4
    642e: L12 = 0x320
  L6432:
    6438: if (mag_code >u 0x2e) goto L6448
    643e: A = 0x6
    6444: L12 = 0x4b0
  L6448:
    644e: if (mag_code >u 0x26) goto L645e
    6454: A = 0xa
    645a: L12 = 0x7d0
  L645e:
    6464: if (mag_code >u 0x1e) goto L6474
    646a: A = 0xf
    6470: L12 = 0xbb8
  L6474:
    647a: if (mag_code >u 0x17) goto L649c
    6484: if (w:L0 != 10497) goto L6496
    648a: L0 = 0x2900
    6492: A = 0x1
    6494: goto L649c
  L6496:
    649a: A = 0x14
  L649c:
    64a4: if (w:L0 == 10512) goto L64b0
    64ae: if (w:L0 != 10513) goto L64d0
  L64b0:
    64b4: L6 = B7
    64bc: A = 0x1
    64be: L12 = 0x1
    64ca: L0 = {hi(L0) & 0xff:lo(L0) & 0xf}
    64ce: goto L64e2
  L64d0:
    64d6: L10 = B7l
    64da: asm: bld #7,r5l
    64de: L6 = {r5h - r5h -C:B7l}
  L64e2:
    64ea: if (w:L0 != 10496) goto L6500
    64f2: r6 = mul16(A)
    64fc: ol_coarse.w = r6 + ol_coarse.w
  L6500:
    6508: if (w:L0 == 10497) goto L650e
    650a: goto L6594
  L650e:
    6518: asm: bld #7,r4h
    651e: r6 = mul32(L12)
    6522: L2 = r6
    6526: L4 = r5
    6530: r6 = sdiv32(r6)
    653a: ol_coarse.w = ol_coarse.w + r6
    654c: r6 = smod32(L2)
    6556: L8 = ol_fine.w + r6
    655a: ol_fine.w = ol_fine.w + r6
    6562: if (ol_fine.w + r6 >=s 0) goto L6578
    656a: ol_fine.w = {(hi(ol_fine.w + r6)) + 0xf +C:(lo(ol_fine.w + r6)) + 0xff}
    6574: ol_coarse.w = ol_coarse.w - 1
    6578: r5 = ol_fine.w + r6
  L6578:
    657e: if (w:r5 <=s 4095) goto L6594
    6586: ol_fine.w = {hi(r5) + 0xf0 +C:lo(r5) + 0x1}
    6590: ol_coarse.w = ol_coarse.w + 1
  L6594:
    659c: if (w:ol_coarse.w <=u 4095) goto L65aa
    65a2: ol_coarse.w = 0xfff
    65a6: ol_fine.w = 0xfff
  L65aa:
    65b2: if (w:ol_coarse.w >=u 1638) goto L65c2
    65b8: ol_coarse.w = 0x666
    65be: ol_fine.w = 0x0
  L65c2:
    65c2: r6 = calc_ol_strength(r6)
    65c6: r6 = apply_magnification(r6)
    65ca: r6 = apply_scan_offsets(r6)
    65ce: r6 = apply_raster(r6)
    65d2: r6 = apply_stig_table(r6)
    65d6: r6 = apply_afc_align(r6)
    65ea: r6 = io_write({hi(ol_fine.w):0xf0}, {hi(ol_fine.w):0x0}, {hi(ol_fine.w):0x20}, ol_fine.w)
    6604: r6 = io_write({hi(ol_coarse.w):0xf0}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x24}, ol_coarse.w)
    6618: r6 = send4(0x8900, ol_coarse.w)
    6628: r6 = send4(0x8901, ol_fine.w)
    663e: r6 = timer_d_start(0x81d6, 0x1e, 0x1)
    6646: goto L670e
  L664a:
    6652: if (w:L0 != 2304) goto L66c4
    6658: ol_coarse.w = B7
    665c: r6 = calc_ol_strength(B7)
    6660: r6 = apply_scan_offsets(r6)
    6664: r6 = apply_raster(r6)
    6668: r6 = apply_stig_table(r6)
    666c: r6 = apply_afc_align(r6)
    6680: r6 = io_write({hi(ol_coarse.w):0xf0}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x24}, ol_coarse.w)
    668c: L10 = 0xff
  L6690:
    6694: if (L10 == 0) goto L66ac
    66a0: r6 = send4(0x8900, ol_coarse.w)
    66a6: L10 = r6l
    66aa: goto L6690
  L66ac:
    66bc: r6 = timer_d_start(0x81d6, 0x1e, 0x1)
  L66c4:
    66cc: if (w:L0 != 2305) goto L670e
    66d4: ol_fine.w = B7
    66e2: r6 = io_write({hi(B7):0xf0}, {hi(B7):0x0}, {hi(B7):0x20}, B7)
    66ee: L10 = 0xff
  L66f2:
    66f6: if (L10 == 0) goto L670e
    6702: r6 = send4(0x8901, ol_fine.w)
    6708: L10 = r6l
    670c: goto L66f2
  L670e:
    670e: P6DR.4 = 0
    6716: sp op
    6724: return

// ==== 6726 cmd48_lens_reset  callers: 1e38
    673a: ramp_step = 0x0
    6744: if (Al == 0x1) goto L674e
    6748: if (Al == 0x11) goto L674e
    674a: r6l = Al
    674a: goto L68ba
    674e: r6l = Al
  L674e:
    6750: if (r6l != 0x1) goto L6778
    6756: P6DR = P6DR & 0x1f
    675c: r6 = send2(0x4704)
    6770: r6 = timer_c_start(0x2bf0, 0x78, 0x1)
  L6778:
    6784: afc.w = 0x800
    6790: r6 = io_write(0x8f0, 0x808, 0x828, 0x800)
    67a4: r6 = send4(0x9000, afc.w)
    67aa: r6 = calc_ol_strength(r6)
    67be: r6 = timer_d_start(0x81d6, 0x1e, 0x1)
    67cc: if (focus_aid != 0x1) goto L681c
    67de: r6 = io_write(0xf0, 0x10, 0x0, 0xf)
    67f4: r6 = io_write(0xf3, 0x84, 0x0, 0x0)
    680a: r6 = io_write(0xf3, 0x88, 0x0, 0x0)
    6818: r6 = send2(0x4a02)
  L681c:
    6822: if (focus_aid != 0x2) goto L6856
    6834: r6 = io_write(0xf3, 0x88, 0x0, 0x17)
    684e: r6 = timer_e_start(0x899c, 0xb, 0x1)
  L6856:
    685c: if (Al != 0x1) goto L687c
    686e: r6 = timer_a_start(0x69e4, 0x80, 0x50)
    687a: L18 = 0x4804
  L687c:
    6882: if (Al != 0x11) goto L68a2
    6894: r6 = timer_a_start(0x68ce, 0x80, 0x50)
    68a0: L18 = 0x4814
  L68a2:
    68a4: L16 = 0xff
  L68a8:
    68ac: if (L16 == 0) goto L68ba
    68b0: r6 = send2(L18)
    68b4: L16 = r6l
    68b8: goto L68a8
  L68ba:
    68cc: return

// ==== 68ce ol_ramp_step  callers: NONE
    68f2: L20 = m94fe[kv + kv].w
    68fe: r6 = io_write({hi(kv + kv):0xf0}, {hi(kv + kv):0x1}, {hi(kv + kv):0x20}, m94fe[kv + kv].w)
    690c: L20 = ol_coarse.w
    6910: r6 = ol_coarse.w
    6910: r5l = 0x7
  L6910:
    6916: if (r5l - 1 != 0) goto L6910
    6920: L17 = 0x50 - shll(rotxr(r6l))
    692a: ramp_step = ramp_step + 1
    692e: L18 = rotxr(r6l)
    6934: if (ramp_step + 1 >=u rotxr(r6l)) goto L694c
    693e: r6h = 0x0
    693e: r6l = ramp_step
    693e: r5l = 0x7
  L693e:
    6942: if (r5l - 1 != 0) goto L693e
    6948: L20 = L20 - (r6 + r6)
    694a: goto L69b6
  L694c:
    6952: if (ramp_step >=u 0x4f) goto L6976
    696c: r6l = 0x7
    696c: r6h = 0x0 + 0x0 +C
    696c: r5 = ramp_step - ({0x0 + 0x0 +C:L17 + L18})
  L696c:
    6970: if (r6l - 1 != 0) goto L696c
    6972: L20 = r5 + r5
    6974: goto L699a
  L6976:
    697c: if (focus_aid != 0x1) goto L6984
    6980: r6 = cmd4a_dfu({r6h:0x1})
  L6984:
    698a: if (focus_aid != 0x2) goto L6992
    698e: r6 = cmd49_wobbler({r6h:0x1})
  L6992:
    6996: r6 = send2(0x4812)
  L699a:
    69b0: if ({0x0 + 0x0 +C:L17 + L18} <=s ramp_step) goto L69b6
    69b4: L20 = 0x0
  L69b6:
    69c4: r6 = io_write({hi(L20):0xf0}, {hi(L20):0x4}, {hi(L20):0x24}, L20)
    69e2: return

// ==== 69e4 acc_ramp_step  callers: NONE
    6a04: L20 = m94fe[kv + kv].w
    6a08: r5 = m94fe[kv + kv].w
    6a08: r6h = hi(kv + kv)
    6a08: r6l = 0x7
  L6a08:
    6a0e: if (r6l - 1 != 0) goto L6a08
    6a18: L17 = 0x50 - shll(rotxr(r5l))
    6a22: ramp_step = ramp_step + 1
    6a26: L18 = rotxr(r5l)
    6a2c: if (ramp_step + 1 >=u rotxr(r5l)) goto L6a44
    6a36: r5l = 0x7
    6a36: r6l = ramp_step
    6a36: r6h = 0x0
  L6a36:
    6a3a: if (r5l - 1 != 0) goto L6a36
    6a40: L20 = L20 - (r6 + r6)
    6a42: goto L6aaa
    6a44: r5 = L20 - (r6 + r6)
  L6a44:
    6a4a: if (ramp_step >=u 0x4f) goto L6a6a
    6a60: r6l = 0x7
    6a60: r6h = 0x0 + 0x0 +C
    6a60: r5 = ramp_step - ({0x0 + 0x0 +C:L17 + r5l})
  L6a60:
    6a64: if (r6l - 1 != 0) goto L6a60
    6a66: L20 = r5 + r5
    6a68: goto L6a8e
  L6a6a:
    6a70: if (focus_aid != 0x1) goto L6a78
    6a74: r6 = cmd4a_dfu({r6h:0x1})
  L6a78:
    6a7e: if (focus_aid != 0x2) goto L6a86
    6a82: r6 = cmd49_wobbler({r6h:0x1})
  L6a86:
    6a8a: r6 = send2(0x4802)
  L6a8e:
    6aa4: if ({0x0 + 0x0 +C:L17 + L18} <=s ramp_step) goto L6aaa
    6aa8: L20 = 0x0
  L6aaa:
    6ab8: r6 = io_write({hi(L20):0xf0}, {hi(L20):0x1}, {hi(L20):0x20}, L20)
    6ad6: return

// ==== 6ad8 cmd1e04_ol_zero  callers: NONE
    6aee: if (w:B6 != 7684) goto L6b3c
    6af8: if (w:ol_coarse.w >u 1844) goto L6b3c
    6b02: if (w:ol_coarse.w <u 1720) goto L6b3c
    6b0c: ol_zero.w = {hi(ol_coarse.w) + 0xf9 +C:lo(ol_coarse.w) + 0xd}
    6b1a: r6 = send4(0x1e84, ol_coarse.w)
    6b20: r6 = calc_ol_strength(r6)
    6b34: r6 = timer_d_start(0x81d6, 0x1e, 0x1)
  L6b3c:
    6b4a: return

// ==== 6b4c cmd14_rotation  callers: 4064
    6b5e: sp op
    6b66: B2 = *(B3).w
    6b6e: if (w:*(B3).w == 5120) goto L6b74
    6b70: goto L6c56
  L6b74:
    6b8c: B1 = ofs8[B3].w
    6b90: B0 = ofs6[B3].w
    6b94: L0 = ofs4[B3].w
    6b98: L2 = ofs2[B3].w
    6ba4: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x99}, {hi(B3):0xa4}, ofs2[B3].w)
    6bbe: r6 = io_write({hi(L0):0xf3}, {hi(L0):0x98}, {hi(L0):0xa4}, L0)
    6bd8: r6 = io_write({hi(B0):0xf3}, {hi(B0):0x9d}, {hi(B0):0xa8}, B0)
    6bf2: r6 = io_write({hi(B1):0xf3}, {hi(B1):0x9c}, {hi(B1):0xa8}, B1)
    6bfe: A = 0x94
    6c02: Al = 0x0
    6c0a: L12 = L2
    6c12: L11 = L1
    6c1a: L10 = L0
    6c22: L9 = L-1
    6c2a: L8 = B0
    6c32: L7 = B0l
    6c3a: L6 = B1
    6c42: L5 = B1l
    6c4c: r6 = send_raw({hi(r7):0xa}, r7)
    6c52: goto L6d4e
  L6c56:
    6c5e: if (w:B2 != 5121) goto L6c96
    6c6c: L2 = ofs2[B3].w
    6c78: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x99}, {hi(B3):0xa4}, ofs2[B3].w)
    6c8c: r6 = send4(0x9401, L2)
    6c92: goto L6d4e
  L6c96:
    6c9e: if (w:B2 != 5122) goto L6cd4
    6cac: L0 = ofs2[B3].w
    6cb8: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x98}, {hi(B3):0xa4}, ofs2[B3].w)
    6ccc: r6 = send4(0x9402, L0)
    6cd2: goto L6d4e
  L6cd4:
    6cdc: if (w:B2 != 5123) goto L6d12
    6cea: B0 = ofs2[B3].w
    6cf6: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x9d}, {hi(B3):0xa8}, ofs2[B3].w)
    6d0a: r6 = send4(0x9403, B0)
    6d10: goto L6d4e
  L6d12:
    6d1a: if (w:B2 != 5124) goto L6d4e
    6d28: B1 = ofs2[B3].w
    6d34: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x9c}, {hi(B3):0xa8}, ofs2[B3].w)
    6d48: r6 = send4(0x9404, B1)
  L6d4e:
    6d52: sp op
    6d60: return

// ==== 6d62 cmd51_bei_select  callers: 40ee
    6d78: if (Al >u 0x7) goto L6dc4
    6d88: bei_latch = Al | (bei_latch & 0x80)
    6d92: L16 = bei_latch & 0x80
    6d9e: r6 = io_write({r6h:0xf2}, {r6h:0xb0}, {r5h:0x0}, Al | (bei_latch & 0x80))
    6daa: L16 = 0xff
  L6dac:
    6dae: if (L16 == 0) goto L6dc2
    6dba: r6 = send2({0x0 | 0x51:Al | 0x80})
    6dbe: L16 = r6l
    6dc0: goto L6dac
  L6dc2:
    6dc2: goto L6de4
  L6dc4:
    6dc6: if (r6l >=u 0x80) goto L6dcc
    6dca: if (r6l >u 0x87) goto L6de4
  L6dcc:
    6dd8: Al = Al & 0x7f
    6dde: L16 = bei_latch & 0x80
    6de0: bei_latch = (Al & 0x7f) | (bei_latch & 0x80)
    6de4: r6l = bei_latch & 0x80
  L6de4:
    6df4: return

// ==== 6df6 cmd4b_scan_mode  callers: 5d9e 585a
    6e10: if (Al >=u 0x3) goto L6e3e
    6e14: if (Al >u 0x1) goto L6e32
    6e18: if (Al != 0x1) goto L6e26
    6e1c: L19 = 0xd
    6e22: L20 = 0x0
    6e24: goto L6e30
  L6e26:
    6e28: L19 = 0xc
    6e2e: L20 = 0x0
  L6e30:
    6e30: goto L6e3c
  L6e32:
    6e34: L19 = 0x9
    6e3a: L20 = 0x4
  L6e3c:
    6e3c: goto L6e6a
  L6e3e:
    6e40: if (r6l >=u 0x4) goto L6e4e
    6e44: L19 = 0x2
    6e4a: L20 = 0x8
    6e4c: goto L6e58
  L6e4e:
    6e50: L19 = 0x6
    6e56: L20 = 0xc
  L6e58:
    6e5e: if (Al != 0x5) goto L6e6a
    6e62: L19 = 0x3
    6e68: L20 = 0xc
  L6e6a:
    6e78: dh_latch = (dh_latch & 0xf3) | L20
    6e84: r6 = io_write({r6h:0xf3}, {r6h:0x84}, 0x0, 0x0)
    6ea0: r6 = io_write(0xf2, 0xa0, 0x0, dh_latch)
    6ebc: r6 = io_write(0xf3, 0x80, 0x0, L19)
    6eca: scan_mode = Al
    6ece: r6 = apply_magnification({r6h:Al})
    6ed2: r6 = apply_scan_offsets(r6)
    6ed6: r6 = apply_raster(r6)
    6eda: r6 = apply_afc_align(r6)
    6ee2: scan_mode = Al
    6eec: r6 = send2({0x0 | 0x4b:Al | 0x80})
    6ef4: sp op
    6f02: return

// ==== 6f04 cmd50_shadow  callers: 4d5a 4d7c 4d9e 5b32
    6f18: if (Al != 0) goto L6f46
    6f22: bei_latch = bei_latch | 0x80
    6f34: r6 = io_write({r6h:0xf2}, {r6h:0xb0}, {r6h:0x0}, bei_latch | 0x80)
    6f42: r6 = send2(0x5002)
  L6f46:
    6f4c: if (Al != 0x1) goto L6f7a
    6f56: bei_latch = bei_latch & 0x7f
    6f68: r6 = io_write({r6h:0xf2}, {r6h:0xb0}, {r6h:0x0}, bei_latch & 0x7f)
    6f76: r6 = send2(0x5004)
  L6f7a:
    6f8a: return

// ==== 6f8c cmd1e0a_h_size  callers: NONE
    6f9e: sp op
    6fb2: Al = shlr(shlr(shlr(shlr(B7))))
    6fb6: A = B7 & 0xf
    6fba: if (B7 & 0xf >=u 0x4) goto L7026
    6fc2: if (Al >=u 0x6) goto L7026
    6fe0: r6h = 0x0
    6fe0: r6l = Al
    6fe0: r5l = B8 | 0x0
  L6fe0:
    6fe4: if (r4l - 1 != 0) goto L6fe0
    6fee: h_size[(r6 + r6) + (A + A)].w = r5
    6ff2: L4 = r5
    6ffe: r6h = 0x0
    6ffe: r6l = Al
    6ffe: r5l = 0x3
  L6ffe:
    7002: if (r5l - 1 != 0) goto L6ffe
    701c: r6 = io_write({hi(h_size[(r6 + r6) + (A + A)].w):0xf3}, {hi(h_size[(r6 + r6) + (A + A)].w):0x8c}, {hi(h_size[(r6 + r6) + (A + A)].w):0xac}, h_size[(r6 + r6) + (A + A)].w)
  L7026:
    702a: sp op
    703a: return

// ==== 703c cmd1e08_h_pos  callers: NONE
    704e: sp op
    7062: Al = shlr(shlr(shlr(shlr(B6))))
    7066: A = B6 & 0xf
    706a: if (B6 & 0xf >=u 0x4) goto L70d6
    7072: if (Al >=u 0x6) goto L70d6
    7090: r6h = 0x0
    7090: r6l = Al
    7090: r5l = B7 | 0x0
  L7090:
    7094: if (r4l - 1 != 0) goto L7090
    709e: h_pos[(r6 + r6) + (A + A)].w = r5
    70a2: L6 = r5
    70ae: r6h = 0x0
    70ae: r6l = Al
    70ae: r5l = 0x3
  L70ae:
    70b2: if (r5l - 1 != 0) goto L70ae
    70cc: r6 = io_write({hi(h_pos[(r6 + r6) + (A + A)].w):0xf3}, {hi(h_pos[(r6 + r6) + (A + A)].w):0x8d}, {hi(h_pos[(r6 + r6) + (A + A)].w):0xac}, h_pos[(r6 + r6) + (A + A)].w)
  L70d6:
    70da: sp op
    70ea: return

// ==== 70ec apply_raster  callers: 871e 827e 7ea6 7e3c 6ed6 6664 65ce 61c4 252e 1e48
    7102: L16 = range & 0xf
    7106: if (range & 0xf != 0) goto L710c
    710a: L16 = 0x4
  L710c:
    711a: r6l = L16 - 1
    711a: r5l = scan_mode
    711a: r6h = 0x3
  L711a:
    711e: if (r6h - 1 != 0) goto L711a
    7130: L15 = r5l
    7134: L16 = r6l
    7140: r6 = io_write({r6h - 1:0xf3}, {r6h - 1:0x8d}, {hi(h_pos[(r4 + r4) + (r6l + r6l)].w):0xac}, h_pos[(r4 + r4) + (r6l + r6l)].w)
    7152: r6l = L15
    7152: r6h = 0x0
    7152: r5l = 0x3
  L7152:
    7156: if (r5l - 1 != 0) goto L7152
    7170: r6 = io_write({hi(h_size[(r6 + r6) + (L16 + L16)].w):0xf3}, {hi(h_size[(r6 + r6) + (L16 + L16)].w):0x8c}, {hi(h_size[(r6 + r6) + (L16 + L16)].w):r4l}, h_size[(r6 + r6) + (L16 + L16)].w)
    7182: r6l = L15
    7182: r6h = 0x0
    7182: r5l = 0x3
  L7182:
    7186: if (r5l - 1 != 0) goto L7182
    71a0: r6 = io_write({hi(v_pos[(r6 + r6) + (L16 + L16)].w):0xf3}, {hi(v_pos[(r6 + r6) + (L16 + L16)].w):0x91}, {hi(v_pos[(r6 + r6) + (L16 + L16)].w):0xb0}, v_pos[(r6 + r6) + (L16 + L16)].w)
    71b2: r6l = L15
    71b2: r6h = 0x0
    71b2: r5l = 0x3
  L71b2:
    71b6: if (r5l - 1 != 0) goto L71b2
    71d0: r6 = io_write({hi(v_size[(r6 + r6) + (L16 + L16)].w):0xf3}, {hi(v_size[(r6 + r6) + (L16 + L16)].w):0x90}, {hi(v_size[(r6 + r6) + (L16 + L16)].w):0xb0}, v_size[(r6 + r6) + (L16 + L16)].w)
    71ea: return

// ==== 71ec cmd1e0b_v_size  callers: NONE
    71fe: sp op
    7212: Al = shlr(shlr(shlr(shlr(B6))))
    7216: A = B6 & 0xf
    721a: if (B6 & 0xf >=u 0x4) goto L7286
    7222: if (Al >=u 0x6) goto L7286
    7240: r6h = 0x0
    7240: r6l = Al
    7240: r5l = B7 | 0x0
  L7240:
    7244: if (r4l - 1 != 0) goto L7240
    724e: v_size[(r6 + r6) + (A + A)].w = r5
    7252: L6 = r5
    725e: r6h = 0x0
    725e: r6l = Al
    725e: r5l = 0x3
  L725e:
    7262: if (r5l - 1 != 0) goto L725e
    727c: r6 = io_write({hi(v_size[(r6 + r6) + (A + A)].w):0xf3}, {hi(v_size[(r6 + r6) + (A + A)].w):0x90}, {hi(v_size[(r6 + r6) + (A + A)].w):0xb0}, v_size[(r6 + r6) + (A + A)].w)
  L7286:
    728a: sp op
    729a: return

// ==== 729c cmd1e09_v_pos  callers: NONE
    72ae: sp op
    72c2: Al = shlr(shlr(shlr(shlr(B6))))
    72c6: A = B6 & 0xf
    72ca: if (B6 & 0xf >=u 0x4) goto L7336
    72d2: if (Al >=u 0x6) goto L7336
    72f0: r6h = 0x0
    72f0: r6l = Al
    72f0: r5l = B7 | 0x0
  L72f0:
    72f4: if (r4l - 1 != 0) goto L72f0
    72fe: v_pos[(r6 + r6) + (A + A)].w = r5
    7302: L6 = r5
    730e: r6h = 0x0
    730e: r6l = Al
    730e: r5l = 0x3
  L730e:
    7312: if (r5l - 1 != 0) goto L730e
    732c: r6 = io_write({hi(v_pos[(r6 + r6) + (A + A)].w):0xf3}, {hi(v_pos[(r6 + r6) + (A + A)].w):0x91}, {hi(v_pos[(r6 + r6) + (A + A)].w):0xb0}, v_pos[(r6 + r6) + (A + A)].w)
  L7336:
    733a: sp op
    734a: return

// ==== 734c apply_stig_table  callers: 8722 8286 7eae 7e44 6668 65d2 1e4c
    735e: sp op
    7366: if (kv <=u 0x1a) goto L7378
    7372: L10 = 0x39 - kv
    7376: goto L7386
    7378: r6 = 0x39 - kv
  L7378:
    7382: L10 = 0x12c - (0xa * r6l)
  L7386:
    7388: Al = 0x0
    7390: L8 = 0x12c
    7398: L6 = 0x32
    73a2: if (kv <u 0x5) goto L73b2
    73a6: Al = 0x1
    73ae: L8 = 0xfa
  L73b2:
    73b8: if (kv <u 0xa) goto L73c8
    73bc: Al = 0x2
    73c4: L8 = 0xc8
  L73c8:
    73ce: if (kv <u 0xf) goto L73de
    73d2: Al = 0x3
    73da: L8 = 0x96
  L73de:
    73e4: if (kv <u 0x14) goto L73f4
    73e8: Al = 0x4
    73f0: L8 = 0x64
  L73f4:
    73fa: if (kv <u 0x19) goto L7412
    73fe: Al = 0x5
    7406: L8 = 0x32
    740e: L6 = 0x28
  L7412:
    7418: if (kv <u 0x2f) goto L7430
    741c: Al = 0x6
    7424: L8 = 0xa
    742c: L6 = 0x5
  L7430:
    7432: A = 0x0
    7438: B2 = 0x3c
    7440: B3 = 0x50
    744a: if (0x50 >=u wd.w) goto L7460
    744e: A = 0x1
    7454: B2 = B3
    745c: B3 = 0x96
    7460: r6 = 0x96
  L7460:
    7466: if (r6 >=u wd.w) goto L747c
    746a: A = 0x2
    7470: B2 = B3
    7478: B3 = 0xc8
    747c: r6 = 0xc8
  L747c:
    7482: if (r6 >=u wd.w) goto L7498
    7486: A = 0x3
    748c: B2 = B3
    7494: B3 = 0x12c
    7498: r6 = 0x12c
  L7498:
    749e: if (r6 >=u wd.w) goto L74b4
    74a2: A = 0x4
    74a8: B2 = B3
    74b0: B3 = 0x17c
    74b4: r6 = 0x17c
  L74b4:
    74ba: if (r6 >=u wd.w) goto L74d0
    74be: A = 0x5
    74c4: B2 = B3
    74cc: B3 = 0x1e0
  L74d0:
    74d6: if (stig_edit == 0xff) goto L74dc
    74d8: goto L78f2
  L74dc:
    74e6: L4 = stig_x.w - stig_table_x.w
    7524: B0 = (stig_table[(0x1c * Al) + ((A + A) + (A + A))].w) - (mf952[(0x1c * Al) + ((A + A) + (A + A))].w)
    752a: r6 = ulong_to_float(L8 - L10)
    7536: asm: bld #7,r6h
    753c: r6 = long_to_float(B0)
    7540: r6 = float_mul(r6)
    7552: r6 = ulong_to_float(L6, r5, r6)
    755e: r6 = float_div(pop, ?, ?)
    7562: r6 = float_to_long(r6, ?, ?)
    75b8: B1 = (mf93a[(0x1c * Al) + ((A + A) + (A + A))].w) - (mf956[(0x1c * Al) + ((A + A) + (A + A))].w)
    75be: r6 = ulong_to_float(L8 - L10, ?, ?)
    75c4: B0 = r4
    75ce: asm: bld #7,r6h
    75d4: r6 = long_to_float(B1, ?, ?)
    75d8: r6 = float_mul(r6, ?, ?)
    75ea: r6 = ulong_to_float(L6, r5, r5, r6, r6)
    75f6: r6 = float_div(pop, ?, ?, ?, ?)
    75fa: r6 = float_to_long(r6, ?, ?, ?, ?)
    7616: B1 = (mf93a[(0x1c * Al) + ((A + A) + (A + A))].w) - r6
    762a: asm: bld #7,r6h
    7630: r6 = long_to_float(B2 - wd.w, ?, ?, ?, ?)
    7636: L0 = r4
    7640: asm: bld #7,r6h
    7646: r6 = long_to_float(L0, ?, ?, ?, ?)
    764a: r6 = float_mul(r6, ?, ?, ?, ?)
    7658: asm: bld #7,r4h
    7666: r6 = long_to_float(B3 - B2, r5, r5, r5, r6, r6, r6)
    7672: r6 = float_div(pop, ?, ?, ?, ?, ?, ?)
    7676: r6 = float_to_long(r6, ?, ?, ?, ?, ?, ?)
    7680: stig_table_x.w = B0 - r6
    768a: L0 = r6
    7692: if (w:B0 - r6 <=s 4095) goto L769c
    7698: stig_table_x.w = 0xfff
  L769c:
    76a8: if (B0 - L0 >=s 0) goto L76b0
    76ac: stig_table_x.w = 0x0
  L76b0:
    76ba: stig_x.w = stig_table_x.w + L4
    76c8: if (w:stig_table_x.w + L4 <=s 4095) goto L76d2
    76ce: stig_x.w = 0xfff
    76d2: r5 = L4
  L76d2:
    76da: if (stig_table_x.w + r5 >=s 0) goto L76e2
    76de: stig_x.w = 0x0
  L76e2:
    76ec: L2 = stig_y.w - stig_table_y.w
    772a: B0 = (mf938[(0x1c * Al) + ((A + A) + (A + A))].w) - (mf954[(0x1c * Al) + ((A + A) + (A + A))].w)
    7730: r6 = ulong_to_float(L8 - L10, ?, ?, ?, ?, ?, ?)
    773c: asm: bld #7,r6h
    7742: r6 = long_to_float(B0, ?, ?, ?, ?, ?, ?)
    7746: r6 = float_mul(r6, ?, ?, ?, ?, ?, ?)
    7758: r6 = ulong_to_float(L6, r5, r5, r5, r5, r6, r6, r6, r6)
    7764: r6 = float_div(pop, ?, ?, ?, ?, ?, ?, ?, ?)
    7768: r6 = float_to_long(r6, ?, ?, ?, ?, ?, ?, ?, ?)
    77be: B1 = (mf93c[(0x1c * Al) + ((A + A) + (A + A))].w) - (mf958[(0x1c * Al) + ((A + A) + (A + A))].w)
    77c4: r6 = ulong_to_float(L8 - L10, ?, ?, ?, ?, ?, ?, ?, ?)
    77ca: B0 = r4
    77d4: asm: bld #7,r6h
    77da: r6 = long_to_float(B1, ?, ?, ?, ?, ?, ?, ?, ?)
    77de: r6 = float_mul(r6, ?, ?, ?, ?, ?, ?, ?, ?)
    77f0: r6 = ulong_to_float(L6, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6)
    77fc: r6 = float_div(pop, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    7800: r6 = float_to_long(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    781c: B1 = (mf93c[(0x1c * Al) + ((A + A) + (A + A))].w) - r6
    7830: asm: bld #7,r6h
    7836: r6 = long_to_float(B2 - wd.w, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    783c: L0 = r4
    7846: asm: bld #7,r6h
    784c: r6 = long_to_float(L0, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    7850: r6 = float_mul(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    785e: asm: bld #7,r4h
    786c: r6 = long_to_float(B3 - B2, r5, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6)
    7878: r6 = float_div(pop, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    787c: r6 = float_to_long(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    7886: stig_table_y.w = B0 - r6
    7890: L0 = r6
    7898: if (w:B0 - r6 <=s 4095) goto L78a2
    789e: stig_table_y.w = 0xfff
  L78a2:
    78ae: if (B0 - L0 >=s 0) goto L78b6
    78b2: stig_table_y.w = 0x0
  L78b6:
    78c0: stig_y.w = stig_table_y.w + L2
    78ce: if (w:stig_table_y.w + L2 <=s 4095) goto L78d8
    78d4: stig_y.w = 0xfff
    78d8: r5 = L2
  L78d8:
    78e0: if (stig_table_y.w + r5 >=s 0) goto L78e8
    78e4: stig_y.w = 0x0
  L78e8:
    78ee: stig_y.w = stig_table_y.w + r5
  L78f2:
    7902: r6 = io_write({hi(stig_x.w):0xf0}, {hi(stig_x.w):0xd}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, stig_x.w, stig_x.w, stig_x.w, stig_x.w, stig_x.w, stig_x.w, stig_x.w)
    791c: r6 = io_write({hi(stig_y.w):0xf0}, {hi(stig_y.w):0xc}, {hi(stig_y.w):0x2c}, stig_y.w)
    7930: r6 = send4(0x8a00, stig_x.w)
    7940: r6 = send4(0x8b00, stig_y.w)
    794a: sp op
    795a: return

// ==== 795c cmd1f06_stig_table  callers: NONE
    7974: if (B0l == 0x6) goto L797a
    7976: goto L7a32
  L797a:
    797e: L16 = B1l
    7990: L18 = shlr(shlr(shlr(shlr(L16))))
    7992: L17 = B1l & 0xf
    7998: if (B1l & 0xf <u 0x7) goto L799e
    799a: goto L7a32
  L799e:
    79a2: if (L18 <u 0x8) goto L79a8
    79a4: goto L7a32
  L79a8:
    79c2: stig_table[(0x1c * L18) + ((L17 + L17) + (L17 + L17))].w = B8
    79dc: mf938[(0x1c * L18) + ((L17 + L17) + (L17 + L17))].w = B9
    7a10: stig_edit = B1l
    7a22: r6 = send8(0x1f06, {0x0 | 0x1:B1l}, stig_table[(0x1c * L18) + ((L17 + L17) + (L17 + L17))].w, mf938[(0x1c * L18) + ((L17 + L17) + (L17 + L17))].w)
    7a2e: stig_edit = 0xff
  L7a32:
    7a38: if (B0l != 0x7) goto L7a7a
    7a3e: L16 = B1l
    7a50: L18 = shlr(shlr(shlr(shlr(L16))))
    7a52: L17 = B1l & 0xf
    7a58: if (B1l & 0xf >=u 0x7) goto L7a7a
    7a5e: if (L18 >=u 0x8) goto L7a7a
    7a66: stig_edit = B1l
    7a74: r6 = send4(0x1f07, {0x0 | 0x1:B1l})
  L7a7a:
    7a80: if (B0l == 0x8) goto L7a86
    7a82: goto L7b2e
  L7a86:
    7a8c: if (stig_edit != 0xff) goto L7a92
    7a8e: goto L7b2e
    7a92: r6l = stig_edit
  L7a92:
    7a92: L16 = r6l
    7ab6: stig_table[(0x1c * shlr(shlr(shlr(shlr(L16))))) + (((r6l & 0xf) + (r6l & 0xf)) + ((r6l & 0xf) + (r6l & 0xf)))].w = stig_x.w
    7acc: mf938[(0x1c * shlr(shlr(shlr(shlr(L16))))) + (((r6l & 0xf) + (r6l & 0xf)) + ((r6l & 0xf) + (r6l & 0xf)))].w = stig_y.w
    7ae8: L18 = shlr(shlr(shlr(shlr(L16))))
    7aee: L17 = r6l & 0xf
    7b0e: r6 = send8(0x1f06, {0x0 | 0x1:stig_edit}, stig_table[(0x1c * shlr(shlr(shlr(shlr(L16))))) + (((r6l & 0xf) + (r6l & 0xf)) + ((r6l & 0xf) + (r6l & 0xf)))].w, mf938[(0x1c * shlr(shlr(shlr(shlr(L16))))) + (((r6l & 0xf) + (r6l & 0xf)) + ((r6l & 0xf) + (r6l & 0xf)))].w)
    7b1c: stig_table_x.w = stig_x.w
    7b24: stig_table_y.w = stig_y.w
    7b2a: stig_edit = 0xff
  L7b2e:
    7b40: return

// ==== 7b42 cmd58_stig_restore  callers: NONE
    7b58: if (Al != 0x1) goto L7bc2
    7b66: stig_y.w = stig_table_y.w
    7b6a: stig_x.w = stig_table_x.w
    7b76: r6 = io_write({hi(stig_table_x.w):0xf0}, {hi(stig_table_x.w):0xd}, {r4h:0x2c}, stig_table_x.w)
    7b90: r6 = io_write({hi(stig_y.w):0xf0}, {hi(stig_y.w):0xc}, {hi(stig_y.w):r4l}, stig_y.w)
    7ba4: r6 = send4(0x8a00, stig_x.w)
    7bb4: r6 = send4(0x8b00, stig_y.w)
    7bbe: r6 = send2(0x5804)
  L7bc2:
    7bd2: return

// ==== 7bd4 cmd0a_stig_x  callers: 590e
    7bee: if (w:A != 2560) goto L7bf8
    7bf4: stig_x.w = B0
  L7bf8:
    7c04: if (w:lo(A) & 0x0 != 10752) goto L7c6e
    7c0e: if (w:A != 10754) goto L7c18
    7c14: L18 = 0x1
    7c16: goto L7c3c
  L7c18:
    7c1c: L18 = 0x4
    7c22: if (A != 0) goto L7c2c
    7c2a: L18 = L18 + L18
  L7c2c:
    7c32: if (mag_code >u 0x66) goto L7c3c
    7c3a: L18 = L18 + L18
  L7c3c:
    7c42: r6 = mul16(B0)
    7c4c: L18 = stig_x.w + r6
    7c4e: stig_x.w = stig_x.w + r6
    7c58: if (w:stig_x.w + r6 <=s 4095) goto L7c62
    7c5e: stig_x.w = 0xfff
    7c62: r5 = stig_x.w + r6
  L7c62:
    7c66: if (r5 >=s 0) goto L7c6e
    7c6a: stig_x.w = 0x0
  L7c6e:
    7c7e: r6 = io_write({hi(stig_x.w):0xf0}, {hi(stig_x.w):0xd}, {hi(stig_x.w):0x2c}, stig_x.w)
    7c92: r6 = send4(0x8a00, stig_x.w)
    7caa: return

// ==== 7cac cmd0b_stig_y  callers: 594e
    7cc6: if (w:A != 2816) goto L7cd0
    7ccc: stig_y.w = B0
  L7cd0:
    7cdc: if (w:lo(A) & 0x0 != 11008) goto L7d46
    7ce6: if (w:A != 11010) goto L7cf0
    7cec: L18 = 0x1
    7cee: goto L7d14
  L7cf0:
    7cf4: L18 = 0x4
    7cfa: if (A != 0) goto L7d04
    7d02: L18 = L18 + L18
  L7d04:
    7d0a: if (mag_code >u 0x66) goto L7d14
    7d12: L18 = L18 + L18
  L7d14:
    7d1a: r6 = mul16(B0)
    7d24: L18 = stig_y.w + r6
    7d26: stig_y.w = stig_y.w + r6
    7d30: if (w:stig_y.w + r6 <=s 4095) goto L7d3a
    7d36: stig_y.w = 0xfff
    7d3a: r5 = stig_y.w + r6
  L7d3a:
    7d3e: if (r5 >=s 0) goto L7d46
    7d42: stig_y.w = 0x0
  L7d46:
    7d56: r6 = io_write({hi(stig_y.w):0xf0}, {hi(stig_y.w):0xc}, {hi(stig_y.w):0x2c}, stig_y.w)
    7d6a: r6 = send4(0x8b00, stig_y.w)
    7d82: return

// ==== 7d84 sync_from_v50  callers: 40d4
    7d98: L16 = B0
    7d9e: if (B0 + 0x7c <=u 0x14) goto L7da4
    7da0: goto L7f00
  L7da4:
    7dac: switch jmp via table h7dae -> L7dd8 L7de4 L7df0 L7dfc L7e08 L7e14 L7e4c L7e58 L7f00 L7e64 L7e7a L7e84 L7e8e L7eb4 L7ebe L7f00 L7f00 L7ec8 L7eda L7eec L7ef6
  L7dd8:  // case
    7ddc: gun_tilt_x = B0l
    7de0: goto L7f02
  L7de4:  // case
    7de8: gun_shift_x = B0l
    7dec: goto L7f02
  L7df0:  // case
    7df4: gun_tilt_y = B0l
    7df8: goto L7f02
  L7dfc:  // case
    7e00: gun_shift_y = B0l
    7e04: goto L7f02
  L7e08:  // case
    7e0c: cl1.w = B7
    7e10: goto L7f02
  L7e14:  // case
    7e18: if (B0l != 0) goto L7e24
    7e1e: ol_coarse.w = B7
    7e22: goto L7e2c
  L7e24:
    7e28: ol_fine.w = B7
  L7e2c:
    7e2c: r6 = calc_ol_strength(r6)
    7e30: r6 = wd_calc(r6)
    7e34: r6 = apply_magnification(r6)
    7e38: r6 = apply_scan_offsets(r6)
    7e3c: r6 = apply_raster(r6)
    7e40: r6 = apply_afc_align(r6)
    7e44: r6 = apply_stig_table(r6)
    7e48: goto L7f02
  L7e4c:  // case
    7e50: stig_x.w = B7
    7e54: goto L7f02
  L7e58:  // case
    7e5c: stig_y.w = B7
    7e60: goto L7f02
  L7e64:  // case
    7e6a: if (B0l <u 0x87) goto L7e72
    7e6e: B0l = 0x87
    7e72: r6l = 0x87
  L7e72:
    7e72: mag_code = r6l
    7e76: goto L7f02
  L7e7a:  // case
    7e7e: shift_b.w = B7
    7e82: goto L7f02
  L7e84:  // case
    7e88: shift_a.w = B7
    7e8c: goto L7f02
  L7e8e:  // case
    7e92: afc.w = B7
    7e96: r6 = calc_ol_strength(B7)
    7e9a: r6 = wd_calc(r6)
    7e9e: r6 = apply_magnification(r6)
    7ea2: r6 = apply_scan_offsets(r6)
    7ea6: r6 = apply_raster(r6)
    7eaa: r6 = apply_afc_align(r6)
    7eae: r6 = apply_stig_table(r6)
    7eb2: goto L7f02
  L7eb4:  // case
    7eb8: afc_align_b = B0l
    7ebc: goto L7f02
  L7ebe:  // case
    7ec2: afc_align_a = B0l
    7ec6: goto L7f02
  L7ec8:  // case
    7ed2: r6 = cmd15_contrast(B6, B7)
    7ed8: goto L7f02
  L7eda:  // case
    7ee4: r6 = cmd16_brightness(B6, B7)
    7eea: goto L7f02
  L7eec:  // case
    7ef0: shadow_cont.w = B7
    7ef4: goto L7f02
  L7ef6:  // case
    7efa: compo_bri.w = B7
    7efe: goto L7f02
  L7f00:  // case
    7f00: goto L7f02
  L7f02:
    7f12: return

// ==== 7f14 sync_during_start  callers: 5bf8
    7f28: L16 = B0
    7f32: r5 = 0x7f47
  L7f32:
    7f36: if (*(r5) == r6l) goto L7f40
    7f3a: if (r4l + 0xfe != 0) goto L7f32
    7f3c: goto L80b4
  L7f40:
    7f44: switch jmp via table h7f58 -> 
  L80b4:
    80b4: goto L80b6
  L80b6:
    80c6: return

// ==== 80c8 cmd1e03_v_gain  callers: NONE
    80dc: L15 = B1l
    80e4: L16 = B1
    80e8: if (B1 >=u 0x4) goto L811c
    80f0: v_gain[B1] = L15
    8102: r6 = io_write(0xf1, 0x55, 0x0, L15)
    8116: r6 = send4(0x1e83, B7)
  L811c:
    812c: return

// ==== 812e cmd1e01_v_offset  callers: NONE
    8144: L16 = B1l
    814c: L17 = B1
    8152: if (B1 >=u 0x4) goto L8186
    815a: v_offset[B1] = L16
    816c: r6 = io_write(0xf1, 0x54, 0x0, L16)
    8180: r6 = send4(0x1e81, B7)
  L8186:
    8198: return

// ==== 819a cmd57_ack_only  callers: NONE
    81ae: if (Al != 0x1) goto L81b8
    81b4: r6 = send2(0x5704)
  L81b8:
    81bc: if (Al != 0) goto L81c6
    81c2: r6 = send2(0x5702)
  L81c6:
    81d4: return

// ==== 81d6 wd_calc_and_apply  callers: NONE
    81fa: r6 = float_mul(mf86a.w)
    81fe: r6 = float_to_long(r6)
    8202: L16 = r6
    820a: L18 = 0x100
    8212: L20 = 0x80
  L8214:
    8216: if (L20 == 0) goto L824e
    8228: if (m96de[L18 + L18].w <=u L16) goto L8238
    8232: L18 = L18 + L20
    8236: goto L8244
  L8238:
    8240: L18 = L18 - L20
  L8244:
    824a: L20 = {shlr(hi(L20)):rotxr(lo(L20))}
    824c: goto L8214
  L824e:
    8258: wd.w = {hi(L18) + 0x0 +C:lo(L18) + 0x1e}
    8260: r6 = send4(0x1f00, {hi(L18) + 0x0 +C:lo(L18) + 0x1e})
    8270: r6 = send4(0x6800, L16)
    8276: r6 = apply_magnification(r6)
    827a: r6 = apply_scan_offsets(r6)
    827e: r6 = apply_raster(r6)
    8282: r6 = apply_afc_align(r6)
    8286: r6 = apply_stig_table(r6)
    829e: return

// ==== 82a0 wd_calc  callers: 7e9a 7e30
    82c4: r6 = float_mul(mf86a.w)
    82c8: r6 = float_to_long(r6)
    82cc: L16 = r6
    82d4: L18 = 0x100
    82dc: L20 = 0x80
  L82de:
    82e0: if (L20 == 0) goto L8318
    82f2: if (m96de[L18 + L18].w <=u L16) goto L8302
    82fc: L18 = L18 + L20
    8300: goto L830e
  L8302:
    830a: L18 = L18 - L20
  L830e:
    8314: L20 = {shlr(hi(L20)):rotxr(lo(L20))}
    8316: goto L82de
  L8318:
    8322: wd.w = {hi(L18) + 0x0 +C:lo(L18) + 0x1e}
    832a: r6 = send4(0x1f00, {hi(L18) + 0x0 +C:lo(L18) + 0x1e})
    8344: return

// ==== 8346 wd_lookup  callers: 8650
    8368: r6 = float_mul(mf86a.w)
    836c: r6 = float_to_long(r6)
    8370: A = r6
    8378: L16 = 0x100
    8380: L18 = 0x80
  L8382:
    8384: if (L18 == 0) goto L83bc
    8396: if (m96de[L16 + L16].w <=u A) goto L83a6
    83a0: L16 = L16 + L18
    83a4: goto L83b2
  L83a6:
    83ae: L16 = L16 - L18
  L83b2:
    83b8: L18 = {shlr(hi(L18)):rotxr(lo(L18))}
    83ba: goto L8382
  L83bc:
    83c4: A = {hi(L16) + 0x0 +C:lo(L16) + 0x1e}
    83da: return

// ==== 83dc cmd1f09_set_wd  callers: NONE
    83ee: sp op
    83f8: B8 = 0xa * B18l
    8400: if (w:0xa * B18l >=u 30) goto L8406
    8402: goto L87aa
  L8406:
    840e: if (w:B8 <u 542) goto L8414
    8410: goto L87aa
  L8414:
    841e: A = m96a2[B8 + B8].w
    8422: L11 = 0x2
    8428: L10 = 0x3
    842e: L9 = 0x8
    8436: if (kv == 0) goto L843e
    843a: L9 = 0x7
  L843e:
    8444: if (kv <=u 0x1) goto L844c
    8448: L9 = 0x6
  L844c:
    8452: if (kv <=u 0x2) goto L845a
    8456: L9 = 0x5
  L845a:
    8460: if (kv <=u 0x3) goto L8468
    8464: L9 = 0x4
  L8468:
    846e: if (kv <=u 0x4) goto L847c
    8472: L10 = 0x9
    8478: L9 = 0xb
  L847c:
    8482: if (kv <=u 0x6) goto L848a
    8486: L9 = 0xa
  L848a:
    8490: if (kv <=u 0x9) goto L849c
    8494: L10 = 0xc
    8498: L9 = 0xc
  L849c:
    84a2: if (kv <=u 0x19) goto L84aa
    84a6: L11 = 0x1
  L84aa:
    84b0: if (kv <=u 0x2a) goto L84c2
    84b4: L11 = 0x0
    84ba: L10 = 0x9
    84be: L9 = 0x9
  L84c2:
    84c8: if (kv <=u 0x30) goto L84d4
    84cc: L10 = 0x3
    84d0: L9 = 0x3
  L84d4:
    84da: if (kv <=u 0x33) goto L84e6
    84de: L10 = 0x2
    84e2: L9 = 0x2
  L84e6:
    84ea: afc.w = 0x800
    84f2: B7 = 0xffff
    84f8: L8 = 0x0
  L84fc:
    8502: if (L8 <u 0x3) goto L8508
    8504: goto L8708
  L8508:
    8510: L12 = ofs3[r6l + r7]
    8516: if (ofs3[r6l + r7] != 0x8) goto L8562
    8548: r6 = mul32(A, m95f4[((ofs3[r6l + r7]) + (ofs3[r6l + r7])) + ((ofs3[r6l + r7]) + (ofs3[r6l + r7]))].w, m95f6[((ofs3[r6l + r7]) + (ofs3[r6l + r7])) + ((ofs3[r6l + r7]) + (ofs3[r6l + r7]))].w, ((L8 + L8) + (L8 + L8)) + r7)
    8558: ofs10[pop].w = r6 - pop
    855c: ofs8[pop].w = {r5h - hi(pop) -C:r5l - lo(pop) -C}
    8560: goto L85aa
  L8562:
    8592: r6 = mul32(A, m95f4[(r5l + r5l) + (r5l + r5l)].w, m95f4[(r5l + r5l) + (r5l + r5l)].w, m95f6[(r5l + r5l) + (r5l + r5l)].w, m95f6[(r5l + r5l) + (r5l + r5l)].w, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7)
    85a2: ofs10[pop].w = pop + r6
    85a6: ofs8[pop].w = {hi(pop) + r5h +C:lo(pop) + r5l +C}
  L85aa:
    85d4: r6 = mul32(ofs10[((L8 + L8) + (L8 + L8)) + r7].w, ?, ?, ?, ?, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7)
    85da: ofs10[pop].w = r6
    85de: ofs8[pop].w = r5
    8618: r6 = udiv32(ofs10[((L8 + L8) + (L8 + L8)) + r7].w, ?, ?, ?, ?, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7)
    861e: ofs10[pop].w = r6
    8622: ofs8[pop].w = r5
    863c: ol_coarse.w = (ofs10[((L8 + L8) + (L8 + L8)) + r7].w) + ol_zero.w
    8640: r6 = calc_ol_strength((ofs10[((L8 + L8) + (L8 + L8)) + r7].w) + ol_zero.w, ?, ?, ?, ?, ?, ?, ?, ?)
    8650: r6 = wd_lookup((L8 + L8) + r7, ?, ?, ?, ?, (L8 + L8) + r7, (L8 + L8) + r7, (L8 + L8) + r7, (L8 + L8) + r7, (L8 + L8) + r7)
    8656: ofs24[pop].w = r6
    866e: if (ofs24[(L8 + L8) + r7].w >=u B8) goto L8694
    868e: ofs24[(L8 + L8) + r7].w = B8 - (ofs24[(L8 + L8) + r7].w)
    8692: goto L86b6
  L8694:
    86b2: ofs24[(L8 + L8) + r7].w = (ofs24[(L8 + L8) + r7].w) - B8
  L86b6:
    86ca: if (ofs24[(L8 + L8) + r7].w >=u B7) goto L86fa
    86da: B7 = ofs24[(L8 + L8) + r7].w
    86f2: B3 = ofs10[((L8 + L8) + (L8 + L8)) + r7].w
    86f6: B2 = ofs8[((L8 + L8) + (L8 + L8)) + r7].w
  L86fa:
    8700: L8 = L8 + 1
    8704: goto L84fc
  L8708:
    8712: ol_coarse.w = B3 + ol_zero.w
    8716: r6 = calc_ol_strength(B3 + ol_zero.w, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    871a: r6 = apply_scan_offsets(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    871e: r6 = apply_raster(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    8722: r6 = apply_stig_table(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    8726: r6 = apply_afc_align(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    873a: r6 = io_write({hi(ol_coarse.w):0xf0}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x24}, {hi(ol_coarse.w):0x24}, {hi(ol_coarse.w):0x24}, ol_coarse.w, ol_coarse.w, ol_coarse.w, ol_coarse.w, ol_coarse.w, ol_coarse.w)
    8754: r6 = io_write({hi(afc.w):0xf0}, {hi(afc.w):0x8}, {hi(afc.w):0x28}, afc.w)
    8768: r6 = send4(0x8900, ol_coarse.w)
    8778: r6 = send4(0x9000, afc.w)
    878c: r6 = send4(0x1f09, {0x0 | 0x1:B18l})
    87a2: r6 = timer_d_start(0x81d6, 0x1e, 0x1)
  L87aa:
    87ae: sp op
    87be: return

// ==== 87c0 cmd49_wobbler  callers: 6a82 698e 5afc
    87d2: sp op
    87da: if (L-1 == 0x1) goto L87e0
    87dc: goto L894a
  L87e0:
    87ee: L6 = m94fe[kv + kv].w
    87f2: L8 = 0x0
    87fc: if (mag_code >u 0x4e) goto L8802
    87fe: goto L88a8
    8802: r6h = hi(m94fe[kv + kv].w)
    8802: r6l = mag_code
  L8802:
    8816: L12 = rotl(rotl(rotl(r6l))) & 0x7
    881e: L11 = m94de[r6l & 0x1f]
    882c: r6 = mul32(L6)
    8838: r6 = udiv32(r6)
    8840: L6 = r6
    8844: L8 = 0x0
    884e: L12 = L12 + 0xfe
    8856: L2 = 0x1
    885c: L4 = 0x0
  L8860:
    8864: if (L12 == 0) goto L888c
    8874: r6 = mul32(L2)
    8878: L2 = r6
    887c: L4 = r5
    8886: L12 = L12 - 1
    888a: goto L8860
  L888c:
    889c: r6 = udiv32(L6)
    88a0: L6 = r6
    88a4: L8 = r5
  L88a8:
    88b8: r6 = io_write({hi(L6):0xf0}, {hi(L6):0x9}, {hi(L6):0x28}, L6)
    88c4: focus_aid = 0x2
    88ca: L10 = 0xff
  L88ce:
    88d2: if (L10 == 0) goto L88e2
    88d8: r6 = send2(0x4a02)
    88dc: L10 = r6l
    88e0: goto L88ce
  L88e2:
    88f2: r6 = io_write(0xf3, 0x88, 0x0, 0x4)
    890c: r6 = io_write(0xf3, 0x88, 0x0, 0xf)
    8926: r6 = io_write(0xf0, 0x10, 0x0, 0x1e)
    8932: L10 = 0xff
  L8936:
    893a: if (L10 == 0) goto L894a
    8940: r6 = send2(0x4904)
    8944: L10 = r6l
    8948: goto L8936
  L894a:
    894e: if (L-1 != 0) goto L8988
    8952: focus_aid = 0x0
    8966: r6 = io_write(0xf3, 0x88, 0x0, 0x17)
    8980: r6 = timer_e_start(0x899c, 0x14, 0x1)
  L8988:
    898c: sp op
    899a: return

// ==== 899c wobbler_stop  callers: NONE
    89bc: r6 = io_write(0xf3, 0x88, 0x0, 0x11)
    89d6: r6 = io_write(0xf0, 0x10, 0x0, 0x1e)
    89e2: L16 = 0xff
  L89e4:
    89e6: if (L16 == 0) goto L89f4
    89ec: r6 = send2(0x4902)
    89f0: L16 = r6l
    89f2: goto L89e4
  L89f4:
    8a04: return

// ==== 8a06 cmd3e_flag  callers: NONE
    8a1a: if (w:A != 15872) goto L8a2a
    8a1e: kv_variant = 0x0
    8a26: r6 = send2(0x3e80)
  L8a2a:
    8a30: if (w:A != 15873) goto L8a40
    8a34: kv_variant = 0x1
    8a3c: r6 = send2(0x3e81)
  L8a40:
    8a4e: return

// ==== 8a50 cmd77  callers: 40b2
    8a68: if (Al == 0x20) goto L8a6e
    8a6c: if (Al != 0x22) goto L8a86
  L8a6e:
    8a72: P6DR = P6DR & 0x1f
    8a76: blanked = 0x1
    8a7a: blank_lock = 0x1
    8a82: r6 = send2(0x4704)
  L8a86:
    8a8c: if (Al != 0x21) goto L8a94
    8a90: blank_lock = 0x0
  L8a94:
    8a9a: if (Al != 0xd0) goto L8acc
    8aa8: r6 = io_write(0xf0, 0x14, 0x0, 0x0)
    8ab4: L16 = 0xff
  L8ab8:
    8abc: if (L16 == 0) goto L8acc
    8ac2: r6 = send2(0x77d2)
    8ac6: L16 = r6l
    8aca: goto L8ab8
  L8acc:
    8ad2: if (Al != 0xd1) goto L8b08
    8ae4: r6 = io_write(0xf0, 0x14, 0x0, 0x80)
    8af0: L16 = 0xff
  L8af4:
    8af8: if (L16 == 0) goto L8b08
    8afe: r6 = send2(0x77d4)
    8b02: L16 = r6l
    8b06: goto L8af4
  L8b08:
    8b1a: return

// ==== 8b1c cal_during_start  callers: 575c 579c 57dc 5816 584c 5882 58c2 58f8 5938 5978 59b8 59f8 5a38 5a78 5ab8 5aee 5b24 5b5a 5bdc
    8b36: if (w:B6 <u 7680) goto L8ba0
    8b40: if (w:B6 >u 7683) goto L8ba0
    8b46: L17 = B1
    8b4e: if (B0l != 0) goto L8b5e
    8b5a: h_offset[L17] = B1l
  L8b5e:
    8b64: if (B0l != 0x1) goto L8b74
    8b70: v_offset[L17] = B1l
  L8b74:
    8b7a: if (B0l != 0x2) goto L8b8a
    8b86: h_gain[L17] = B1l
  L8b8a:
    8b90: if (B0l != 0x3) goto L8ba0
    8b9c: v_gain[L17] = B1l
  L8ba0:
    8ba8: if (w:B6 >=u 7689) goto L8bae
    8baa: goto L8c98
  L8bae:
    8bb6: if (w:B6 <=u 7691) goto L8bbc
    8bb8: goto L8c98
  L8bbc:
    8bce: L17 = shlr(shlr(shlr(shlr(B1))))
    8bd2: L18 = B1 & 0xf
    8bd6: if (B1 & 0xf <u 0x4) goto L8bdc
    8bd8: goto L8c98
  L8bdc:
    8be2: if (L17 <u 0x6) goto L8be8
    8be4: goto L8c98
  L8be8:
    8bfc: L16 = {0x0 | B1l:B2 | 0x0}
    8c06: if (B0l != 0x8) goto L8c26
    8c10: r6l = L17
    8c10: r6h = 0x0
    8c10: r5l = 0x3
  L8c10:
    8c14: if (r5l - 1 != 0) goto L8c10
    8c22: h_pos[(r6 + r6) + (L18 + L18)].w = L16
  L8c26:
    8c2c: if (B0l != 0x9) goto L8c4c
    8c36: r6l = L17
    8c36: r6h = 0x0
    8c36: r5l = 0x3
  L8c36:
    8c3a: if (r5l - 1 != 0) goto L8c36
    8c48: v_pos[(r6 + r6) + (L18 + L18)].w = L16
  L8c4c:
    8c52: if (B0l != 0xa) goto L8c72
    8c5c: r6l = L17
    8c5c: r6h = 0x0
    8c5c: r5l = 0x3
  L8c5c:
    8c60: if (r5l - 1 != 0) goto L8c5c
    8c6e: h_size[(r6 + r6) + (L18 + L18)].w = L16
  L8c72:
    8c78: if (B0l != 0xb) goto L8c98
    8c82: r6l = L17
    8c82: r6h = 0x0
    8c82: r5l = 0x3
  L8c82:
    8c86: if (r5l - 1 != 0) goto L8c82
    8c94: v_size[(r6 + r6) + (L18 + L18)].w = L16
  L8c98:
    8caa: return

// ==== 8cac cmd3d_rotated_shift  callers: NONE
    8cca: if (w:lo(A) & 0x0 == 15616) goto L8cd0
    8ccc: r6l = lo(A) & 0x0
    8ccc: goto L8dc2
  L8cd0:
    8cd4: shift_angle.w = B0
    8cdc: if (w:B0 <=u 359) goto L8cea
    8ce6: shift_angle.w = {hi(B0) + 0xfe +C:lo(B0) + 0x98}
  L8cea:
    8cee: shift_dir = Al
    8cf4: if (Al.bit7 != 0) goto L8d62
    8cf8: if (Al.bit5 == 0) goto L8d1c
    8cfa: r6 = rotated_shift_step({r6h:Al})
    8d08: L18 = 0x1aa
    8d12: r6 = timer_b_start(0x8dd6, 0x1aa, 0xff)
    8d1a: goto L8d60
  L8d1c:
    8d2a: r6 = timer_b_start(0x8dd6, 0x1, 0x0)
    8d34: shift_wait = 0x1
    8d48: r6 = timer_b_start(0x931a, 0x7d0, 0x1)
  L8d50:
    8d54: if (shift_wait == 0) goto L8d58
    8d56: goto L8d50
  L8d58:
    8d5c: r6 = send2(0x3dff)
  L8d60:
    8d60: goto L8dc2
  L8d62:
    8d6e: shift_a.w = 0x800
    8d72: shift_b.w = 0x800
    8d7e: r6 = io_write(0x8f1, 0x845, 0x878, 0x800)
    8d98: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
    8dac: r6 = send4(0x8f00, shift_a.w)
    8dbc: r6 = send4(0x8e00, shift_b.w)
  L8dc2:
    8dd4: return

// ==== 8dd6 rotated_shift_step  callers: 8cfa
    8de8: sp op
    8dee: L10 = shift_angle.w
    8df8: if (mag_code <=u 0x7e) goto L8e0e
    8dfe: L8 = 0x3
    8e06: L6 = 0x9
    8e0a: goto L8ea2
    8e0e: r6 = 0x9
  L8e0e:
    8e10: if (r6l <=u 0x77) goto L8e24
    8e16: L8 = 0x6
    8e1e: L6 = 0xf
    8e22: goto L8ea2
    8e24: r6 = 0xf
  L8e24:
    8e26: if (r6l <=u 0x6e) goto L8e3a
    8e2c: L8 = 0x9
    8e34: L6 = 0x1b
    8e38: goto L8ea2
    8e3a: r6 = 0x1b
  L8e3a:
    8e3c: if (r6l <=u 0x66) goto L8e50
    8e42: L8 = 0x12
    8e4a: L6 = 0x33
    8e4e: goto L8ea2
    8e50: r6 = 0x33
  L8e50:
    8e52: if (r6l <=u 0x5e) goto L8e66
    8e58: L8 = 0x1e
    8e60: L6 = 0x5a
    8e64: goto L8ea2
    8e66: r6 = 0x5a
  L8e66:
    8e68: if (r6l <=u 0x57) goto L8e7c
    8e6e: L8 = 0x33
    8e76: L6 = 0x96
    8e7a: goto L8ea2
    8e7c: r6 = 0x96
  L8e7c:
    8e7e: if (r6l <=u 0x4e) goto L8e92
    8e84: L8 = 0x63
    8e8c: L6 = 0x12c
    8e90: goto L8ea2
  L8e92:
    8e96: L8 = 0xc9
    8e9e: L6 = 0x258
  L8ea2:
    8ea8: if (shift_dir.bit4 == 0) goto L8eb2
    8eae: L8 = L6
  L8eb2:
    8eba: r6 = udiv16(L8)
    8ebe: L8 = r6
    8eca: if (w:L10 <=u 90) goto L8ed0
    8ecc: goto L8fb0
  L8ed0:
    8ed6: if (L10 >=s 0) goto L8edc
    8ed8: goto L8fb0
  L8edc:
    8ef0: r6 = mul32(L8)
    8efa: r6 = udiv32(r6)
    8efe: A = r6
    8f1c: r6 = mul32(L8)
    8f26: r6 = udiv32(r6)
    8f2a: L12 = r6
    8f42: r6 = mul32(L8)
    8f4c: r6 = umod32(r6)
    8f54: if (w:r6l <u 5000) goto L8f5c
    8f5a: A = A + 1
  L8f5c:
    8f78: r6 = mul32(L8)
    8f82: r6 = umod32(r6)
    8f8a: if (w:r6l <u 5000) goto L8f96
    8f92: L12 = L12 + 1
  L8f96:
    8f9e: L2 = shift_a.w - A
    8fac: L4 = L12 + shift_b.w
  L8fb0:
    8fb8: if (w:L10 <=u 180) goto L8fbe
    8fba: goto L90a0
  L8fbe:
    8fc6: if (w:L10 >u 90) goto L8fcc
    8fc8: goto L90a0
  L8fcc:
    8fe8: r6 = mul32(L8)
    8ff2: r6 = udiv32(r6)
    8ff6: A = r6
    900c: r6 = mul32(L8)
    9016: r6 = udiv32(r6)
    901a: L12 = r6
    903a: r6 = mul32(L8)
    9044: r6 = umod32(r6)
    904c: if (w:r6l <u 5000) goto L9054
    9052: A = A + 1
  L9054:
    9068: r6 = mul32(L8)
    9072: r6 = umod32(r6)
    907a: if (w:r6l <u 5000) goto L9086
    9082: L12 = L12 + 1
  L9086:
    908e: L2 = A + shift_a.w
    909c: L4 = L12 + shift_b.w
  L90a0:
    90a8: if (w:L10 <=u 270) goto L90ae
    90aa: goto L9190
  L90ae:
    90b6: if (w:L10 >u 180) goto L90bc
    90b8: goto L9190
  L90bc:
    90d0: r6 = mul32(L8)
    90da: r6 = udiv32(r6)
    90de: A = r6
    90fc: r6 = mul32(L8)
    9106: r6 = udiv32(r6)
    910a: L12 = r6
    9122: r6 = mul32(L8)
    912c: r6 = umod32(r6)
    9134: if (w:r6l <u 5000) goto L913c
    913a: A = A + 1
  L913c:
    9158: r6 = mul32(L8)
    9162: r6 = umod32(r6)
    916a: if (w:r6l <u 5000) goto L9176
    9172: L12 = L12 + 1
  L9176:
    917e: L2 = A + shift_a.w
    918c: L4 = shift_b.w - L12
  L9190:
    9198: if (w:L10 <=u 360) goto L919e
    919a: goto L9280
  L919e:
    91a6: if (w:L10 >u 270) goto L91ac
    91a8: goto L9280
  L91ac:
    91c8: r6 = mul32(L8)
    91d2: r6 = udiv32(r6)
    91d6: A = r6
    91ec: r6 = mul32(L8)
    91f6: r6 = udiv32(r6)
    91fa: L12 = r6
    921a: r6 = mul32(L8)
    9224: r6 = umod32(r6)
    922c: if (w:r6l <u 5000) goto L9234
    9232: A = A + 1
  L9234:
    9248: r6 = mul32(L8)
    9252: r6 = umod32(r6)
    925a: if (w:r6l <u 5000) goto L9266
    9262: L12 = L12 + 1
  L9266:
    926e: L2 = shift_a.w - A
    927c: L4 = shift_b.w - L12
  L9280:
    9286: if (L4 <s 0) goto L92e4
    9290: if (w:L4 >=s 4096) goto L92e4
    9298: if (L2 <s 0) goto L92e4
    92a2: if (w:L2 >=s 4096) goto L92e4
    92ae: shift_b.w = L4
    92b4: shift_a.w = L2
    92c0: r6 = io_write({hi(L4):0xf1}, {hi(L4):0x45}, {hi(L4):0x78}, L4)
    92da: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
  L92e4:
    92ee: r6 = send4(0x8f00, shift_a.w)
    92fe: r6 = send4(0x8e00, shift_b.w)
    9308: sp op
    9318: return

// ==== 931a rotated_shift_wait_over  callers: NONE
    932c: shift_wait = 0x0
    9340: return

// ==== 9342 cmd0e01_shift_both  callers: 407c
    935a: shift_a.w = B0
    935e: shift_b.w = A
    936a: r6 = io_write({hi(A):0xf1}, {hi(A):0x45}, {r4h:0x78}, A)
    9384: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):r4l}, shift_a.w)
    9398: r6 = send4(0x8e00, shift_b.w)
    93a8: r6 = send4(0x8f00, shift_a.w)
    93bc: return
