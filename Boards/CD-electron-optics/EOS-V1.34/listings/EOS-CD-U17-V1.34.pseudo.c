
// ==== 0166 reset vec_RESET  callers: NONE
    016a: r6 = ram_init_wanted(r6)
    0170: if (r6l == 0) goto L0176
    0172: r6 = ram_init({r6h:r6l})
  L0176:
    0176: r6 = main(r6)

// ==== 017a ram_init  callers: 0172
    0182: r6 = ram_clear(r6)
    018e: r6 = ram_clear(r6)
    019e: r6 = ram_copy(r6)
    01ae: r6 = ram_copy(r6)
    01ba: r5 = 0x9ffc
  L01ba:
    01bc: if (r5 == r4) goto L01c8
    01c2: r6 = ram_clear(r6)
    01c6: goto L01ba
  L01c8:
    01d4: r6 = ram_copy(r6)
    01d8: return

// ==== 01da ram_copy  callers: 019e 01ae 01d4
  L01da:
    01dc: if (r1 == r0) goto L01f0
    01e0: *(r2) = *(r0)
    01e4: goto L01da

// ==== 01e6 ram_clear  callers: 0182 018e 01c2
  L01e8:
    01ea: if (r1 == r0) goto L01f0
    01ec: *--r1 = r2l
    01ee: goto L01e8
  L01f0:
    01f0: return

// ==== 01f2 mul16  callers: 6640 6562 8892 87ba 3f20 6b10 30ce 4c24 4b22
    0204: return

// ==== 0280 udiv16  callers: 9aac 6618 6674 652e 6548 6578 1f80 1fa0 3f44 4944
    0282: if (r5h != 0x0) goto L0298
    0296: return
    0298: r5l = hi(({hi(r6h /% r5l):r6l}) /% r5l)
    0298: r6l = lo(({hi(r6h /% r5l):r6l}) /% r5l)
    0298: r6h = lo(r6h /% r5l)
  L0298:
    02a4: r5l = r6h
  L02a4:
    02ac: if ({rotxl(r5h):rotxl(r5l)} - r3 >=u 0) goto L02b0
    02b0: r6l = rotxl(r6l)
  L02b0:
    02b2: if (r0l - 1 != 0) goto L02a4
    02be: return

// ==== 02c0 mul32  callers: 9dba 9dde 9e0c 9e3a 9cc2 9cee 9d14 9d4a 9bda 9bfe 9c2c 9c5a 9ae2 9b0e 9b34 9b6a 9412 945a 65d0 6654 1fc2 1fe6 913a 91c6 9184 3ee0 3f04 3f82 6b40 6856 6896 3878 389e 3810 35f2 3618 358a 336c 3392 3304
    030c: return

// ==== 031a umod32  callers: 9e16 9e44 9d1e 9d54 9c36 9c64 9b3e 9b74
    031a: r6 = udiv32(r6)
    0322: return

// ==== 0330 sdiv32  callers: 6b52 3884 35fe 3378
    0332: r6 = make_positive32(r6)
    0334: r6 = udiv32(r6)
    033e: if (L2.bit7 == 0) goto L0350
    0350: r6l = not(r6l) + 0x1
    0350: r6h = not(r6h) + 0x0 +C
  L0350:
    0350: return

// ==== 035e smod32  callers: 6b72 38aa 3624 339e
    0362: r6 = make_positive32(r6)
    0364: r6 = udiv32(r6)
    036e: if (L2.bit7 == 0) goto L0380
  L0380:
    0384: return

// ==== 0386 make_positive32  callers: 0362 0332
    0386: if (? >=s0: ?) goto L0398
  L0398:
    039a: if (r3h.bit7 == 0) goto L03ba
    03b4: B0 = {bnot(hi(B0),#7):lo(B0)}
  L03ba:
    03ba: return

// ==== 03c8 udiv32  callers: 9dc4 9de8 031a 9ccc 9cf8 9be4 9c08 9aec 9b18 941e 9482 65da 920a 3eec 3f0e 3f8c 0364 0334 6862 68bc 3818 3592 330c 25d4 261c 266a 26b4
    03ca: if (r3h != 0x0) goto L0430
    03ce: if (r3l != 0x0) goto L0430
    03d2: if (r4h != 0x0) goto L03f4
    03f2: return
    03f4: r5l = lo(({hi({r3h:r5h} /% r4l):r5l}) /% r4l)
    03f4: r6h = lo(({hi(({hi({r3h:r5h} /% r4l):r5l}) /% r4l):r6h}) /% r4l)
    03f4: r6l = lo(({hi(({hi(({hi({r3h:r5h} /% r4l):r5l}) /% r4l):r6h}) /% r4l):r6l}) /% r4l)
  L03f4:
  L0400:
    040a: if (rotxl(r4h) >=u 0) goto L0412
    040e: asm: andc #hfe,ccr
    0410: r6l = rotxl(r6l)
    0410: r5l = rotxl(r5l)
    0410: goto L0418
    0412: r6l = rotxl(r6l)
    0412: r6h = rotxl(r6h)
    0412: r5l = rotxl(r5l)
  L0412:
    0414: if (r4 - r2 >=u 0) goto L0418
  L0418:
    041a: if (r1l - 1 != 0) goto L0400
    042e: return
    0430: r6l = not(rotxl(r6l))
    0430: r6h = not(rotxl(r6h))
    0430: r5l = not(rotxl(r5l))
  L0430:
  L0440:
    0452: if (w:w:{rotxl(r4h):rotxl(r4l)} - r2 >=u 0) goto L045a
    045a: r6l = rotxl(r6l)
    045a: r6h = rotxl(r6h)
  L045a:
    045c: if (r5l - 1 != 0) goto L0440
    046e: return

// ==== 0470 float_mul  callers: 8d8c 80d8 8170 81e2 82de 8376 83e8 65f4 2044 8ede 8f72 8e3a
    0472: if (r5 != 0) goto L0478
    0474: goto L055a
  L0478:
    047a: if (r3 != 0) goto L0480
    047c: goto L055a
  L0480:
    048a: r6 = float_unpack_a(r6)
    0492: if (r2h + 0x81 <u 0) goto L049e
    0498: if (r0h - (neg(r2h + 0x81)) >=u 0) goto L04a6
    049a: goto L0550
  L049e:
    04a0: if (r0h + r2h >=u 0) goto L04a6
    04a2: goto L0532
  L04a6:
    04f4: if (((((((hi(r5l * r3l)) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C.bit7 == 0) goto L04fc
    04f8: if (r0h + 0x1 <u 0) goto L0532
    04fa: r5l = ((((((lo(r5l * r3l)) + (hi(r3l * hi(r6))) +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + (hi(lo(pop) * r4h)) +C
    04fa: r6l = lo(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))
    04fa: goto L050c
    04fc: r5l = ((((((lo(r5l * r3l)) + (hi(r3l * hi(r6))) +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + 0x0 +C) + (hi(lo(pop) * r4h)) +C
    04fc: r6l = lo(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))
    04fc: r6h = (hi(({((hi(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + 0x0 +C) + 0x0 +C:((lo(({(hi(r6l * r3l)) + (lo(r3l * hi(r6))):lo(r6l * r3l)}) + (r4h * hi(r6)))) + (hi(hi(r6) * r4l)) +C) + (hi(lo(r6) * r4h)) +C}) + (r4l * lo(pop)))) + (lo(lo(pop) * r4h))
  L04fc:
    04fe: if (r0h == 0) goto L0550
    050c: r6l = rotxl(r6l)
    050c: r6h = rotxl(r6h)
    050c: r5l = rotxl(r5l)
  L050c:
    051a: if (r6l.bit7 == 0) goto L053a
    051c: r6l = r6h
    051c: r6h = r5l
    051c: r5l = r5h
  L051c:
    051e: if (r6l.bit0 != 0) goto L0526
  L0524:
    0524: if (? == ?) goto L053a
  L0526:
    052c: if (r6l + 0x1 >=u 0) goto L053a
    0530: if (r0h + 0x1 >=u 0) goto L053a
  L0532:
    053a: r5 = 0x7fff
    053a: r6 = 0xffff
  L053a:
    053c: asm: bld #0,r0l
    0540: asm: bst #7,r5l
    054e: return
  L0550:
  L055a:
    0562: return

// ==== 0570 float_div  callers: 80f6 818e 820a 82fc 8394 8410
    0572: if (r5 == 0) goto L055a
    0576: if (r3 != 0) goto L0582
    0580: return
  L0582:
    058c: r6 = float_unpack_a(r6)
    0594: if (r2h + 0x81 <u 0) goto L059e
    059a: if (r0h + (neg(r2h + 0x81)) >=u 0) goto L05a2
    059c: goto L0532
  L059e:
    05a0: if (r0h - r2h <=u 0) goto L0550
  L05a2:
    05a4: if (r4 == 0) goto L0612
    05b2: if (w:w:r6 - r4 >=u 0) goto L05c6
    05b6: if (r0h + 0xff == 0) goto L0550
  L05c6:
  L05d2:
    05d8: if (w:w:r2 - r4 >=u 0) goto L05e0
  L05e0:
    05f0: if (r0l - 1 != 0) goto L05d2
    0600: if (w:w:{rotxl(r2h):shll(r2l)} - r4 >=u 0) goto L0606
    0602: r6l = not(rotxl(r6l))
    0602: r5l = not(rotxl(r5l))
    0602: goto L053a
    0606: r6l = not(rotxl(r6l))
    0606: r6h = not(rotxl(r6h))
    0606: r5l = not(rotxl(r5l))
  L0606:
    0606: if (? == ?) goto L060c
    0608: goto L0526
  L060c:
    060e: goto L0524
  L0612:
    062c: if (lo(r5 /% r3l).bit0 != 0) goto L0646
    0630: if (r0h + 0xff != 0) goto L0636
    0632: goto L0550
    0636: r5l = lo(({hi(r5 /% r3l):r6h}) /% r3l)
  L0636:
    063c: if ((r1h - r3l) + r1h <u 0) goto L0642
    063e: goto L053a
  L0642:
    0642: goto L051c
  L0646:
    064e: if (rotxr(r6l) <u 0) goto L0654
    0650: r5l = rotxr(r5l)
    0650: r6l = rotxr(r6l)
    0650: goto L053a
    0654: r5l = rotxr(r5l)
    0654: r6h = rotxr(r6h)
    0654: r6l = rotxr(r6l)
  L0654:
    0654: goto L051c

// ==== 0658 float_unpack_a  callers: 058c 048a
    065a: asm: bld #7,r2l

// ==== 0666 float_unpack_b  callers: 0776
    0668: asm: bld #7,r0l
    0674: return

// ==== 0772 float_to_long  callers: 8d90 80fa 8192 820e 8300 8398 8414 65f8 8ee2 8f76 8e3e
    0776: r6 = float_unpack_b(r6)
    077c: if (r0h >=u 0x7f) goto L0786
    0782: goto L055a
  L0786:
    0788: if (r0h >u 0x9e) goto L07aa
    078e: if (r0h - 0x96 <s0: 0) goto L079e
  L0790:
    0790: if (? == ?) goto L07b2
    079c: r6l = shll(r6l)
    079c: r5l = rotxl(r5l)
    079c: goto L0790
    079e: r6l = shll(r6l)
    079e: r6h = rotxl(r6h)
    079e: r5l = rotxl(r5l)
  L079e:
    07a6: if (r0h + 0x1 != 0) goto L079e
    07a8: r5l = shlr(r5l)
    07a8: r6l = rotxr(r6l)
    07a8: goto L07b2
  L07aa:
    07b2: r5 = 0x7fff
    07b2: r6 = 0xffff
  L07b2:
    07b4: if (r0l.bit0 == 0) goto L07c6
    07c6: r6l = not(r6l) + 0x1
    07c6: r6h = not(r6h) + 0x0 +C
  L07c6:
    07cc: return

// ==== 07ce long_to_float  callers: 80d4 816c 81c8 81de 81fe 82da 8372 83ce 83e4 8404
    07d0: if (r5 >=s0: 0) goto L07ec
    07e8: r6l = not(r6l) + 0x1
    07e8: r5l = not(lo(r5)) + 0x0 +C
    07e8: goto L07fa

// ==== 07ea ulong_to_float  callers: 80c2 80ea 8156 8182 82c8 82f0 835c 8388 65e8 2038
  L07ec:
    07ec: if (? != ?) goto L07f4
    07f0: if (r6 != 0) goto L07f4
    07f2: return
  L07f4:
  L07fa:
    07fc: if (r5h != 0x0) goto L0818
    0800: if (r5l >=u 0x80) goto L0818
  L0802:
    080a: if (rotxl(r5l) >=s0: 0) goto L0802
    080c: r6l = shll(r6l)
    080c: r5l = rotxl(r5l)
    080c: goto L081c
    080e: r6l = shll(r6l)
    080e: r6h = rotxl(r6h)
    080e: r5l = rotxl(r5l)
  L080e:
    0818: r5l = rotxr(r5l)
    0818: r6h = rotxr(r6h)
    0818: r6l = rotxr(r6l)
  L0818:
    081a: if (r5h != 0x0) goto L080e
  L081c:
    0822: asm: bst #7,r5l
    082a: return

// ==== 082c ram_init_wanted  callers: 016a
    082e: return

// ==== 0832 tmr0_init  callers: 541a
    0844: TMR0_TCR = Al
    084a: TMR0_TCSR = B0l
    0850: TMR0_TCNT = B1l
    0856: TMR0_TCORA = B2l
    085c: TMR0_TCORB = B3l
    086c: return

// ==== 086e unused_timer_a_variant  callers: NONE
    0880: L16 = 0x0
    0886: if (B1 == 0) goto L08ce
    088c: if (mf7ea.w == 0) goto L0894
    0892: if (w:mf7ea.w != 255) goto L08cc
  L0894:
    0896: L16 = 0x1
    0898: asm: orc #h80,ccr
    089a: TMR0_TCR.6 = 0
    08a2: ta_period.w = B0
    08aa: mf7e8.w = 0x1
    08b2: mf7ea.w = B1
    08ba: mf7ec.w = A
    08be: TMR0_TCSR.6 = 0
    08c2: asm: andc #h7f,ccr
    08c6: TMR0_TCNT = 0x0
    08c8: TMR0_TCR.6 = 1
  L08cc:
    08cc: goto L08e0
  L08ce:
    08d0: L16 = 0x1
    08d4: mf7ea.w = 0x0
    08d8: asm: orc #h80,ccr
    08da: TMR0_TCR.6 = 0
    08de: asm: andc #h7f,ccr
  L08e0:
    08f2: return

// ==== 08f4 timer_a_start  callers: 6e78 6e9e
    0906: L16 = 0x0
    090c: if (B1 == 0) goto L0948
    0910: L16 = 0x1
    0912: asm: orc #h80,ccr
    0914: TMR0_TCR.6 = 0
    091c: ta_period.w = B0
    0924: mf7e8.w = 0x1
    092c: mf7ea.w = B1
    0934: mf7ec.w = A
    0938: TMR0_TCSR.6 = 0
    093c: asm: andc #h7f,ccr
    0940: TMR0_TCNT = 0x0
    0942: TMR0_TCR.6 = 1
    0946: goto L095a
  L0948:
    094a: L16 = 0x1
    094e: mf7ea.w = 0x0
    0952: asm: orc #h80,ccr
    0954: TMR0_TCR.6 = 0
    0958: asm: andc #h7f,ccr
  L095a:
    096c: return

// ==== 096e tmr0a_isr vec_CMI0A  callers: NONE
    0988: if (ta_period.w >s mf7e8.w) goto L09b8
    098e: r6 = *mf7ec.w(mf7ec.w)
    0998: if (w:mf7ea.w >=s 255) goto L09ae
    09a0: mf7ea.w = mf7ea.w - 1
    09a6: if (mf7ea.w - 1 != 0) goto L09ae
    09a8: asm: orc #h80,ccr
    09aa: TMR0_TCR.6 = 0
  L09ae:
    09b2: mf7e8.w = 0x1
    09b6: goto L09be
  L09b8:
    09ba: mf7e8.w = r5 + 1
  L09be:
    09be: asm: orc #h80,ccr
    09c0: TMR0_TCSR.6 = 0
    09c4: asm: andc #h7f,ccr
    09d6: return

// ==== 09d8 timer_b_start  callers: 9904 991c 993a 47c6 47de 27d2 4326
    09ea: L16 = 0x0
    09f0: if (B1 == 0) goto L0a38
    09f6: if (mf7f2.w == 0) goto L09fe
    09fc: if (w:mf7f2.w != 255) goto L0a36
  L09fe:
    0a00: L16 = 0x1
    0a02: asm: orc #h80,ccr
    0a04: TMR0_TCR.7 = 0
    0a0c: tb_period.w = B0
    0a14: mf7f0.w = 0x1
    0a1c: mf7f2.w = B1
    0a24: mf7f4.w = A
    0a28: TMR0_TCSR.7 = 0
    0a2c: asm: andc #h7f,ccr
    0a30: TMR0_TCNT = 0x0
    0a32: TMR0_TCR.7 = 1
  L0a36:
    0a36: goto L0a4a
  L0a38:
    0a3a: L16 = 0x1
    0a3e: mf7f2.w = 0x0
    0a42: asm: orc #h80,ccr
    0a44: TMR0_TCR.7 = 0
    0a48: asm: andc #h7f,ccr
  L0a4a:
    0a5c: return

// ==== 0a5e unused_timer_b_restart  callers: NONE
    0a70: L16 = 0x0
    0a76: if (B1 == 0) goto L0ab4
    0a7a: L16 = 0x1
    0a7c: asm: orc #h80,ccr
    0a7e: TMR0_TCR.7 = 0
    0a82: asm: andc #h7f,ccr
    0a88: tb_period.w = B0
    0a90: mf7f0.w = 0x1
    0a98: mf7f2.w = B1
    0aa0: mf7f4.w = A
    0aa4: TMR0_TCSR.7 = 0
    0aa8: asm: andc #h7f,ccr
    0aac: TMR0_TCNT = 0x0
    0aae: TMR0_TCR.7 = 1
    0ab2: goto L0ac6
  L0ab4:
    0ab6: L16 = 0x1
    0aba: mf7f2.w = 0x0
    0abe: asm: orc #h80,ccr
    0ac0: TMR0_TCR.7 = 0
    0ac4: asm: andc #h7f,ccr
  L0ac6:
    0ad8: return

// ==== 0ada tmr0b_isr vec_CMI0B  callers: NONE
    0af4: if (tb_period.w >s mf7f0.w) goto L0b1a
    0afa: r6 = *mf7f4.w(mf7f4.w)
    0b04: if (w:mf7f2.w >=s 255) goto L0b10
    0b0c: mf7f2.w = mf7f2.w - 1
  L0b10:
    0b14: mf7f0.w = 0x1
    0b18: goto L0b20
  L0b1a:
    0b1c: mf7f0.w = r5 + 1
  L0b20:
    0b24: if (mf7f2.w != 0) goto L0b2c
    0b26: asm: orc #h80,ccr
    0b28: TMR0_TCR.7 = 0
  L0b2c:
    0b2c: asm: orc #h80,ccr
    0b2e: TMR0_TCSR.7 = 0
    0b32: asm: andc #h7f,ccr
    0b44: return

// ==== 0b46 tmr1_init  callers: 543a
    0b58: TMR1_TCR = Al
    0b5e: TMR1_TCSR = B0l
    0b64: TMR1_TCNT = B1l
    0b6a: TMR1_TCORA = B2l
    0b70: TMR1_TCORB = B3l
    0b80: return

// ==== 0b82 unused_timer_c_variant  callers: NONE
    0b94: L16 = 0x0
    0b9a: if (B1 == 0) goto L0be2
    0ba0: if (mf7fa.w == 0) goto L0ba8
    0ba6: if (w:mf7fa.w != 255) goto L0be0
  L0ba8:
    0ba8: asm: orc #h80,ccr
    0baa: TMR1_TCR.6 = 0
    0bb2: tc_period.w = B0
    0bba: mf7f8.w = 0x1
    0bc2: mf7fa.w = B1
    0bca: mf7fc.w = A
    0bce: TMR1_TCSR.6 = 0
    0bd2: asm: andc #h7f,ccr
    0bd6: TMR1_TCNT = 0x0
    0bd8: TMR1_TCR.6 = 1
    0bde: L16 = 0x1
  L0be0:
    0be0: goto L0bf4
  L0be2:
    0be4: mf7fa.w = 0x0
    0be8: asm: orc #h80,ccr
    0bea: TMR1_TCR.6 = 0
    0bee: asm: andc #h7f,ccr
    0bf2: L16 = 0x1
  L0bf4:
    0c06: return

// ==== 0c08 timer_c_start  callers: 6d76
    0c1a: L16 = 0x0
    0c20: if (B1 == 0) goto L0c5c
    0c22: asm: orc #h80,ccr
    0c24: TMR1_TCR.6 = 0
    0c2c: tc_period.w = B0
    0c34: mf7f8.w = 0x1
    0c3c: mf7fa.w = B1
    0c44: mf7fc.w = A
    0c48: TMR1_TCSR.6 = 0
    0c4c: asm: andc #h7f,ccr
    0c50: TMR1_TCNT = 0x0
    0c52: TMR1_TCR.6 = 1
    0c58: L16 = 0x1
    0c5a: r6l = 0x1
    0c5a: goto L0c6e
  L0c5c:
    0c5e: mf7fa.w = 0x0
    0c62: asm: orc #h80,ccr
    0c64: TMR1_TCR.6 = 0
    0c68: asm: andc #h7f,ccr
    0c6c: L16 = 0x1
    0c6e: r6h = 0x0
    0c6e: r6l = 0x1
  L0c6e:
    0c7e: return

// ==== 0c80 tmr1a_isr vec_CMI1A  callers: NONE
    0c9a: if (tc_period.w >s mf7f8.w) goto L0cca
    0ca0: r6 = *mf7fc.w(mf7fc.w)
    0caa: if (w:mf7fa.w >=s 255) goto L0cc0
    0cb2: mf7fa.w = mf7fa.w - 1
    0cb8: if (mf7fa.w - 1 != 0) goto L0cc0
    0cba: asm: orc #h80,ccr
    0cbc: TMR1_TCR.6 = 0
  L0cc0:
    0cc4: mf7f8.w = 0x1
    0cc8: goto L0cd0
  L0cca:
    0ccc: mf7f8.w = r5 + 1
  L0cd0:
    0cd0: asm: orc #h80,ccr
    0cd2: TMR1_TCSR.6 = 0
    0cd6: asm: andc #h7f,ccr
    0ce8: return

// ==== 0cea unused_timer_d_variant  callers: NONE
    0cfc: L16 = 0x0
    0d02: if (B1 == 0) goto L0d4a
    0d08: if (mf802.w == 0) goto L0d10
    0d0e: if (w:mf802.w != 255) goto L0d48
  L0d10:
    0d10: asm: orc #h80,ccr
    0d12: TMR1_TCR.7 = 0
    0d1a: td_period.w = B0
    0d22: mf800.w = 0x1
    0d2a: mf802.w = B1
    0d32: mf804.w = A
    0d36: TMR1_TCSR.7 = 0
    0d3a: asm: andc #h7f,ccr
    0d3e: TMR1_TCNT = 0x0
    0d40: TMR1_TCR.7 = 1
    0d46: L16 = 0x1
  L0d48:
    0d48: goto L0d5c
  L0d4a:
    0d4c: mf802.w = 0x0
    0d50: asm: orc #h80,ccr
    0d52: TMR1_TCR.7 = 0
    0d56: asm: andc #h7f,ccr
    0d5a: L16 = 0x1
  L0d5c:
    0d6e: return

// ==== 0d70 timer_d_start  callers: 9388 715a 6dc8 6cc6 6c54 254c
    0d82: L16 = 0x0
    0d88: if (B1 == 0) goto L0dc4
    0d8a: asm: orc #h80,ccr
    0d8c: TMR1_TCR.7 = 0
    0d94: td_period.w = B0
    0d9c: mf800.w = 0x1
    0da4: mf802.w = B1
    0dac: mf804.w = A
    0db0: TMR1_TCSR.7 = 0
    0db4: asm: andc #h7f,ccr
    0db8: TMR1_TCNT = 0x0
    0dba: TMR1_TCR.7 = 1
    0dc0: L16 = 0x1
    0dc2: r6l = 0x1
    0dc2: goto L0dd6
  L0dc4:
    0dc6: mf802.w = 0x0
    0dca: asm: orc #h80,ccr
    0dcc: TMR1_TCR.7 = 0
    0dd0: asm: andc #h7f,ccr
    0dd4: L16 = 0x1
    0dd6: r6h = 0x0
    0dd6: r6l = 0x1
  L0dd6:
    0de6: return

// ==== 0de8 tmr1b_isr vec_CMI1B  callers: NONE
    0e02: if (td_period.w >s mf800.w) goto L0e32
    0e08: r6 = *mf804.w(mf804.w)
    0e12: if (w:mf802.w >=s 255) goto L0e28
    0e1a: mf802.w = mf802.w - 1
    0e20: if (mf802.w - 1 != 0) goto L0e28
    0e22: asm: orc #h80,ccr
    0e24: TMR1_TCR.7 = 0
  L0e28:
    0e2c: mf800.w = 0x1
    0e30: goto L0e38
  L0e32:
    0e34: mf800.w = r5 + 1
  L0e38:
    0e38: asm: orc #h80,ccr
    0e3a: TMR1_TCSR.7 = 0
    0e3e: asm: andc #h7f,ccr
    0e50: return

// ==== 0e52 frt_init  callers: 5468
    0e64: FRT_TIER = Al
    0e6a: FRT_TCSR = B0l
    0e70: FRCH.w = B1
    0e74: FRT_TOCR.4 = 0
    0e7c: OCRH.w = B2
    0e80: FRT_TOCR.4 = 1
    0e88: OCRH.w = B3
    0e90: FRT_TCR = B4l
    0e96: FRT_TOCR = B5l
    0ea6: return

// ==== 0ea8 timer_e_start  callers: 9566 6e58
    0eba: L16 = 0x0
    0ec0: if (B1 == 0) goto L0f0a
    0ec6: if (mf80a.w == 0) goto L0ece
    0ecc: if (w:mf80a.w != 255) goto L0f08
  L0ece:
    0ece: asm: orc #h80,ccr
    0ed0: FRT_TIER.3 = 0
    0ed8: te_period.w = B0
    0ee0: mf808.w = 0x1
    0ee8: mf80a.w = B1
    0ef0: mf80c.w = A
    0ef4: FRT_TCSR.3 = 0
    0ef8: asm: andc #h7f,ccr
    0efc: FRCH.w = 0x0
    0f00: FRT_TIER.3 = 1
    0f06: L16 = 0x1
  L0f08:
    0f08: goto L0f1c
  L0f0a:
    0f0c: mf80a.w = 0x0
    0f10: asm: orc #h80,ccr
    0f12: FRT_TIER.3 = 0
    0f16: asm: andc #h7f,ccr
    0f1a: L16 = 0x1
  L0f1c:
    0f2e: return

// ==== 0f30 unused_timer_e_variant  callers: NONE
    0f42: L16 = 0x0
    0f48: if (B1 == 0) goto L0f88
    0f4a: asm: orc #h80,ccr
    0f4c: FRT_TIER.3 = 0
    0f50: asm: andc #h7f,ccr
    0f56: te_period.w = B0
    0f5e: mf808.w = 0x1
    0f66: mf80a.w = B1
    0f6e: mf80c.w = A
    0f72: FRT_TCSR.3 = 0
    0f76: asm: andc #h7f,ccr
    0f7a: FRCH.w = 0x0
    0f7e: FRT_TIER.3 = 1
    0f84: L16 = 0x1
    0f86: r6l = 0x1
    0f86: goto L0f9a
  L0f88:
    0f8a: mf80a.w = 0x0
    0f8e: asm: orc #h80,ccr
    0f90: FRT_TIER.3 = 0
    0f94: asm: andc #h7f,ccr
    0f98: L16 = 0x1
    0f9a: r6h = 0x0
    0f9a: r6l = 0x1
  L0f9a:
    0faa: return

// ==== 0fac frt_ocia_isr vec_OCIA  callers: NONE
    0fc6: if (te_period.w >s mf808.w) goto L0ff6
    0fcc: r6 = *mf80c.w(mf80c.w)
    0fd6: if (w:mf80a.w >=s 255) goto L0fec
    0fde: mf80a.w = mf80a.w - 1
    0fe4: if (mf80a.w - 1 != 0) goto L0fec
    0fe6: asm: orc #h80,ccr
    0fe8: FRT_TIER.3 = 0
  L0fec:
    0ff0: mf808.w = 0x1
    0ff4: goto L0ffc
  L0ff6:
    0ff8: mf808.w = r5 + 1
  L0ffc:
    0ffc: asm: orc #h80,ccr
    0ffe: FRT_TCSR.3 = 0
    1002: asm: andc #h7f,ccr
    1014: return

// ==== 1016 txq_free  callers: 1ca0
    102e: if (txq_readpos <=u txq_writepos) goto L1036
    1032: A = txq_readpos - txq_writepos
    1034: r6l = txq_readpos - txq_writepos
    1034: goto L103e
    1036: r6l = txq_readpos - txq_writepos
    1036: r5l = txq_writepos
  L1036:
    103c: A = 0x20 - (r5l - r6l)
    103e: r6l = 0x20 - (r5l - r6l)
  L103e:
    1040: if (r6l != 0) goto L1046
    1044: A = 0x20
  L1046:
    104a: if (A <u 0x2) goto L1052
    104e: A = A + 0xfe
    1050: r6l = A + 0xfe
    1050: goto L1056
  L1052:
    1054: A = 0x0
    1056: r6l = 0x0
  L1056:
    1064: return

// ==== 1066 rxq_empty  callers: 10b0 5bce 5c04 5c44 5c84 5cc4 5d04 5d40 5d80 5dc0 5dfa 5e30 5e66 5ea6 5edc 5f1c 5f5c 5f9c 5fdc 601c 605c 609c 60d2 6108 613e 61c4 40f4
    1076: A = 0xff
    1082: if (rxq_readpos == rxq_good) goto L1088
    1086: A = 0x0
  L1088:
    1098: return

// ==== 109a rxq_read  callers: 54d8 5530 5588 55e0 5638 5690 56e8 573c 5790 57e4 582c 5874 58d8 593c 59a0 5a04 5a68 5acc 5b30 5b94 5bdc 5c12 5c52 5c92 5cd2 5d12 5d4e 5d8e 5dce 5e08 5e3e 5e74 5eb4 5eea 5f2a 5f6a 5faa 5fea 602a 606a 60aa 60e0 6116 614c 61d2 4106
    10ae: L18 = 0x0
    10b0: r6 = rxq_empty({r6h:0x0})
    10b4: L17 = r6l
    10ba: if (r6l == 0) goto L10c0
    10bc: goto L1182
  L10c0:
    10ca: L17 = rxq[rxq_readpos]
  L10ce:
    10d6: if (L18 >=u L17) goto L1112
    10e2: if (rxq_readpos == rxq_good) goto L1112
    10e6: rxq_readpos = rxq_readpos + 1
    10ec: if (rxq_readpos + 1 != 0x20) goto L10f4
    10f0: rxq_readpos = 0x0
  L10f4:
    1108: *({hi(A) + 0x0 +C:lo(A) + L18}) = rxq[rxq_readpos]
    110e: L18 = L18 + 1
    1110: goto L10ce
  L1112:
    1118: rxq_readpos = rxq_readpos + 1
    111e: if (rxq_readpos + 1 != 0x20) goto L1126
    1122: rxq_readpos = 0x0
  L1126:
    1128: L18 = 0x1
    112c: L16 = 0x0
  L1130:
    1138: if (L18 >u L17) goto L1180
    116a: ofs12[(L16 + L16) + A].w = {(mffff[{hi(A) + 0x0 +C:lo(A) + L18}]) | 0x0:0x0 | (*({hi(A) + 0x0 +C:lo(A) + L18}))}
    1172: L18 = L18 + 0x2
    117a: L16 = L16 + 1
    117e: goto L1130
  L1180:
    1180: goto L11c4
  L1182:
    1184: L18 = 0x0
  L1186:
    118a: if (L18 >u 0xa) goto L11a2
    1198: *({hi(A) + 0x0 +C:lo(A) + L18}) = 0x0
    119e: L18 = L18 + 1
    11a0: goto L1186
  L11a2:
    11a4: L18 = 0x0
  L11a6:
    11aa: if (L18 >u 0x5) goto L11c4
    11b8: ofs12[(L18 + L18) + A].w = 0x0
    11c0: L18 = L18 + 1
    11c2: goto L11a6
  L11c4:
    11da: return

// ==== 11dc send2  callers: 9fd2 9fe4 994e 9668 96ae 96f0 960c 9622 95d2 94be 9526 64e8 8d40 8d54 8736 75c8 75fc 7572 73e0 70b0 4048 40c8 4000 6fbc 6d62 6e22 6ec0 68e6 53c0 61bc 23b8 230e 4774 1e2e 1e50 2ae2 2a38 298e 28e4 47ea 2cb2 2ce6 2c62 2bd0 2c00 2c1c 2b78 27de 27f8 26dc
    11f2: L17 = A
    11fa: L16 = Al
    1206: r6 = send_raw({hi(r7 + 1):0x2}, r7 + 1)
    120c: L18 = r6l
    1220: return

// ==== 1222 serial_init_addr  callers: 40ec
    1230: asm: orc #h80,ccr
    1236: own_node = Al
    123c: next_node = 0x0
    1242: SMR0 = 0x2
    1246: BRR0 = 0x1
    124c: if (SSR0 & 0xf8 == 0) goto L1258
    1250: Al = RDR0
    1256: SSR0 = 0x87
  L1258:
    125a: rxq_writepos = 0x0
    125e: bus_index2 = 0x0
    1262: rxq_readpos = 0x0
    1266: rxq_good = 0x0
    126a: txq_readpos = 0x0
    126e: txq_writepos = 0x0
    1274: rx_len = 0xff
    127a: bus_state = 0xfa
    1284: if (own_node != 0x20) goto L129a
    128c: P2DR = (P2DR & 0x3f) | 0x40
    1290: bus_dir = 0x0
    1294: bus_silence = 0x0
    1298: goto L12aa
  L129a:
    129e: P2DR = P2DR & 0x3f
    12a2: bus_dir = 0x1
    12a6: bus_silence = 0x1
  L12aa:
    12ac: SCR0 = 0xf0
    12ae: asm: andc #h7f,ccr
    12be: return

// ==== 12c0 unused_empty  callers: NONE
    12dc: return

// ==== 12de serial_tx_isr vec_TXI0  callers: NONE
    12f0: L16 = 0x0
    12f2: SCR0.7 = 0
    12fa: if (bus_dir != 0) goto L1300
    12fc: goto L13f2
  L1300:
    1304: P2DR = P2DR & 0x3f
    1306: SCR0.4 = 1
    1310: bus_silence = bus_silence - 1
    1316: if (bus_silence - 1 == 0) goto L131c
    1318: goto L13e6
  L131c:
    131e: bus_dir = 0x0
    1328: if (bus_state != 0xf0) goto L133c
    132e: txq_readpos = bus_index2
    1334: bus_state = 0xfc
    1338: goto L13d2
    133c: r6l = 0xfc
  L133c:
    133e: if (r6l != 0xfe) goto L134a
    1342: bus_state = 0xfa
    1346: goto L13d2
    134a: r6l = 0xfa
  L134a:
    134c: if (r6l != 0xf3) goto L1372
    1354: token_tries = token_tries + 1
    135a: if (token_tries + 1 <=u 0xa) goto L136a
    135e: bus_state = 0xfa
    1364: token_tries = 0x1
    1368: goto L1370
  L136a:
    136c: bus_state = 0xfc
  L1370:
    1370: goto L13d2
  L1372:
    1374: if (r6l != 0xfb) goto L13b8
    137c: if (next_node <=u 0x5f) goto L1398
    1380: bus_state = 0xfe
    1386: next_node = 0x0
    138c: token_tries = 0x1
    1392: bus_index = 0x0
    1396: goto L13b6
    1398: r6l = 0x0
  L1398:
    139a: if (r6l != 0) goto L13b6
    139e: bus_echo = 0xff
    13a4: bus_state = 0xfa
    13aa: next_node = 0x0
    13ae: bus_index = 0x0
    13b2: bus_index2 = 0x0
  L13b6:
    13b6: goto L13d2
  L13b8:
    13ba: bus_echo = 0xff
    13c0: bus_state = 0xfa
    13c6: next_node = 0x0
    13ca: bus_index = 0x0
    13ce: bus_index2 = 0x0
  L13d2:
    13d4: rx_len = 0xff
    13dc: rxq_writepos = rxq_good
    13e2: bus_sum = 0x0
  L13e6:
    13e8: TDR0 = L16
    13ea: SCR0.7 = 1
    13ee: goto L16e2
  L13f2:
    13f6: if (bus_silence != 0) goto L1418
    13f8: SCR0.4 = 0
    13fe: bus_step = 0x0
    1408: bus_silence = bus_silence + 1
    140e: TDR0 = L16
    1410: SCR0.7 = 1
    1414: goto L16e2
    1418: r6l = L16
  L1418:
    141a: if (r6l >u 0x2) goto L1420
    141c: goto L15e2
  L1420:
    1422: if (r6l <=u 0x3) goto L1428
    1424: goto L15e2
  L1428:
    142e: P2DR = (P2DR & 0x3f) | 0x40
    1436: if (bus_state != 0xfe) goto L149a
    1442: L16 = bus_nodes[bus_index]
    144c: bus_echo = bus_nodes[bus_index]
    1458: if (bus_nodes[bus_index] != 0) goto L1472
    145c: L16 = 0xfe
    1460: bus_state = 0xfc
    1466: bus_silence = 0x0
    146c: token_tries = 0x1
    1470: goto L1496
  L1472:
    1476: if (bus_step != 0) goto L148c
    147e: bus_silence = bus_silence - 1
    1488: bus_index = bus_index + 1
  L148c:
    1492: bus_step = bus_step + 1
  L1496:
    1496: goto L15cc
  L149a:
    149c: if (r6l != 0xfb) goto L14fa
    14a2: if (bus_step != 0) goto L14b4
    14aa: bus_silence = bus_silence - 1
    14b0: L16 = 0xfb
    14b2: goto L14ec
  L14b4:
    14be: if (bus_nodes[bus_index] != 0) goto L14dc
    14c6: L16 = next_node + 0x21
    14ce: next_node = next_node + 1
    14d4: if (next_node + 1 <=u 0x5f) goto L14da
    14d8: L16 = 0xfd
  L14da:
    14da: goto L14ec
  L14dc:
    14e4: L16 = bus_nodes[r6l]
    14e8: bus_index = r6l + 1
  L14ec:
    14f2: bus_step = bus_step + 1
    14f6: goto L15cc
    14fa: r6l = bus_step + 1
  L14fa:
    14fc: if (r6l == 0xfd) goto L1502
    1500: if (r6l != 0xf5) goto L150c
  L1502:
    1506: L16 = own_node
    1508: goto L15cc
    150c: r6l = own_node
  L150c:
    150e: if (r6l != 0xfa) goto L1518
    1512: L16 = 0xfa
    1514: goto L15cc
    1518: r6l = 0xfa
  L1518:
    151a: if (r6l != 0xfc) goto L1526
    1520: L16 = next_node
    1522: goto L15cc
    1526: r6l = next_node
  L1526:
    1528: if (r6l == 0xf1) goto L152e
    152a: goto L15c4
  L152e:
    1534: bus_silence = bus_silence - 1
    153c: if (bus_step != 0) goto L155e
    1540: L16 = 0xf1
    154e: bus_index = txq[txq_readpos] + 0x2
    1552: bus_index2 = txq_readpos
    1558: bus_sum = 0x0
    155c: goto L15ae
  L155e:
    1562: if (bus_index == 0) goto L1598
    1574: bus_sum = txq[bus_index2] + bus_sum
    1580: L16 = txq[bus_index2]
    1588: bus_index2 = bus_index2 + 1
    158e: if (bus_index2 + 1 <u 0x20) goto L1596
    1592: bus_index2 = 0x0
  L1596:
    1596: goto L15ae
  L1598:
    15a2: L16 = 0x0 - bus_sum
    15aa: bus_silence = bus_silence + 1
  L15ae:
    15b4: bus_step = bus_step + 1
    15be: bus_index = bus_index - 1
    15c2: goto L15cc
    15c4: r6l = bus_index - 1
  L15c4:
    15c6: if (r6l != 0xf9) goto L15cc
    15ca: L16 = 0xf9
  L15cc:
    15d2: bus_silence = bus_silence + 1
    15d8: TDR0 = L16
    15da: SCR0.7 = 1
    15de: goto L16e2
    15e2: r6l = L16
  L15e2:
    15e4: bus_silence = r6l + 1
    15ea: if (r6l + 1 >u 0x5) goto L15f0
    15ec: goto L16da
  L15f0:
    15f4: P2DR = P2DR & 0x3f
    15fc: if (bus_state != 0xfa) goto L165c
    1604: if (own_node != 0x20) goto L1644
    1608: bus_silence = 0x0
    160c: bus_dir = 0x0
    1614: if (token_tries != 0) goto L1624
    1618: bus_state = 0xfb
    161e: bus_index = 0x1
    1622: goto L1642
    1624: r6l = 0x1
  L1624:
    1626: token_tries = r6l + 1
    162c: if (r6l + 1 <=u 0xa) goto L1636
    1630: token_tries = 0x0
    1634: goto L1642
  L1636:
    1638: bus_state = 0xfe
    163e: bus_index = 0x0
  L1642:
    1642: goto L1650
  L1644:
    1646: bus_dir = 0x1
    164c: bus_silence = 0x66
  L1650:
    1652: next_node = 0x0
    1656: SCR0.7 = 1
    165a: goto L16d4
    165c: r6l = 0x0
  L165c:
    165e: if (r6l != 0xfb) goto L1672
    1662: bus_silence = 0xc
    1668: bus_dir = 0x1
    166c: SCR0.7 = 1
    1670: goto L16d4
    1672: r6l = 0x1
  L1672:
    1674: if (r6l != 0xfe) goto L1688
    1678: bus_silence = 0x34
    167e: bus_dir = 0x1
    1682: SCR0.7 = 1
    1686: goto L16d4
    1688: r6l = 0x1
  L1688:
    168a: if (r6l != 0xfc) goto L16a4
    168e: bus_state = 0xf3
    1694: bus_dir = 0x1
    169a: bus_silence = 0xc
    169e: SCR0.7 = 1
    16a2: goto L16d4
    16a4: r6l = 0xc
  L16a4:
    16a6: if (r6l != 0xf1) goto L16c0
    16aa: bus_silence = 0xc
    16b0: bus_state = 0xf0
    16b6: bus_dir = 0x1
    16ba: SCR0.7 = 1
    16be: goto L16d4
    16c0: r6l = 0x1
  L16c0:
    16c2: if (r6l != 0xf9) goto L16d0
    16c6: bus_state = 0xf3
    16ca: SCR0.4 = 1
    16ce: goto L16d4
  L16d0:
    16d0: SCR0.4 = 1
  L16d4:
    16d6: TDR0 = L16
    16d8: goto L16e2
  L16da:
    16dc: TDR0 = L16
    16de: SCR0.7 = 1
  L16e2:
    16e2: asm: orc #h80,ccr
    16e4: SSR0.7 = 0
    16e8: asm: andc #h7f,ccr
    16fa: return

// ==== 16fc serial_rx_isr vec_ERI0  callers: NONE
    1712: rxq[rxq_writepos] = RDR0
    171a: if (SSR0 & 0x38 == 0) goto L1734
    1720: SSR0 = SSR0 & 0xc7
    1728: rxq_writepos = rxq_good
    1730: rxq[rxq_good] = 0x0
  L1734:
    1734: SSR0.6 = 0
    1746: bus_sum = rxq[{r6h:rxq_writepos}] + bus_sum
    174e: if (bus_dir == 0) goto L175a
    1756: bus_silence = bus_silence + 1
  L175a:
    1764: if (rxq_writepos == rxq_good) goto L176a
    1766: goto L1ae4
  L176a:
    1770: if (rx_len == 0xff) goto L1776
    1772: goto L1ae4
  L1776:
    177e: if (rxq[{r6h:rxq_writepos}] != 0) goto L1784
    1780: goto L1ae4
  L1784:
    1786: bus_sum = 0x0
    178c: bus_silence = 0x34
    1792: bus_dir = 0x1
    17a0: if (rxq[{r6h:rxq_writepos}] != 0xfa) goto L17f2
    17a8: if (bus_state == 0xf4) goto L17f2
    17ac: next_node = 0x0
    17b0: bus_index = 0x0
    17b4: bus_index2 = 0x0
    17be: if (own_node != 0x20) goto L17da
    17c2: bus_silence = 0x0
    17c6: bus_dir = 0x0
    17cc: bus_state = 0xfa
    17d2: TDR0 = 0x0
    17d4: SCR0.7 = 1
    17d8: goto L17ee
  L17da:
    17de: if (token_tries != 0) goto L17e8
    17e2: bus_state = 0xf5
    17e6: goto L17ee
  L17e8:
    17ea: bus_state = 0xfd
  L17ee:
    17ee: goto L1ae4
  L17f2:
    17f8: if (bus_state != 0xf3) goto L1852
    1808: if (rxq[{r6h:rxq_writepos}] != own_node) goto L1836
    1814: if (txq_readpos != txq_writepos) goto L181e
    1818: bus_state = 0xfc
    181c: goto L1824
  L181e:
    1820: bus_state = 0xf1
  L1824:
    1826: bus_silence = 0x0
    182a: bus_dir = 0x0
    182e: TDR0 = 0x0
    1830: SCR0.7 = 1
    1834: goto L1848
  L1836:
    1840: if (rxq[{r6h:rxq_writepos}] != 0xf1) goto L1848
    1844: bus_state = 0xf4
  L1848:
    184a: token_tries = 0x1
    184e: goto L1ae4
    1852: r6l = 0x1
  L1852:
    1854: if (r6l != 0xfd) goto L18b8
    1864: if (rxq[{r6h:rxq_writepos}] != own_node) goto L1888
    1870: if (bus_index2 == own_node) goto L1886
    1874: bus_silence = 0x0
    1878: bus_dir = 0x0
    187c: bus_index2 = own_node
    1880: TDR0 = 0x0
    1882: SCR0.7 = 1
  L1886:
    1886: goto L18b4
  L1888:
    1892: if (rxq[{r6h:rxq_writepos}] != 0xfe) goto L189c
    1896: bus_state = 0xf3
    189a: goto L18b4
  L189c:
    18a6: if (bus_index2 == own_node) goto L18b4
    18b0: next_node = rxq[{r6h:rxq_writepos}]
  L18b4:
    18b4: goto L1ae4
  L18b8:
    18ba: if (r6l != 0xf5) goto L192a
    18c6: if (rxq[{r6h:rxq_writepos}] != 0xfb) goto L18d8
    18ce: if (bus_index == 0xfd) goto L18d8
    18d2: bus_index = 0xfb
    18d6: goto L190e
  L18d8:
    18de: if (bus_index != 0xfb) goto L190e
    18e2: bus_index = 0x0
    18f4: if (rxq[{r6h:rxq_writepos}] != own_node) goto L190e
    18f8: bus_silence = 0x0
    18fc: bus_dir = 0x0
    1902: bus_index = 0xfd
    1908: TDR0 = 0x0
    190a: SCR0.7 = 1
  L190e:
    1918: if (rxq[{r6h:rxq_writepos}] != 0xfd) goto L1926
    191c: bus_state = 0xfd
    1922: token_tries = 0x1
  L1926:
    1926: goto L1ae4
  L192a:
    192c: if (r6l != 0xfb) goto L1998
    1932: if (next_node == 0) goto L196c
    1948: if ({r6h:rxq[{r6h:rxq_writepos}]} != {0x0 + 0x0 +C:next_node + 0x20}) goto L196a
    1958: bus_nodes[{r6h:bus_index}] = rxq[rxq_writepos]
    1960: bus_index = bus_index + 1
    1966: bus_nodes[bus_index + 1] = 0x0
  L196a:
    196a: goto L198a
  L196c:
    197e: if (bus_step[{r6h:bus_index}] == rxq[{r6h:rxq_writepos}]) goto L198a
    1986: bus_index = bus_index - 1
  L198a:
    198c: bus_silence = 0x0
    1990: bus_dir = 0x0
    1994: goto L1ae4
    1998: r6l = 0x0
  L1998:
    199a: if (r6l != 0xf0) goto L19b6
    199e: bus_state = 0xfc
    19a4: bus_silence = 0x0
    19a8: bus_dir = 0x0
    19ac: TDR0 = 0x0
    19ae: SCR0.7 = 1
    19b2: goto L1ae4
    19b6: r6l = 0x0
  L19b6:
    19b8: if (r6l != 0xf4) goto L19e4
    19c4: rx_left = rxq[{r6h:rxq_writepos}] + 0x1
    19d0: rx_len = rxq[rxq_writepos]
    19dc: bus_sum = rxq[rxq_writepos] + bus_sum
    19e0: goto L1ae4
    19e4: r6l = rxq[rxq_writepos] + bus_sum
    19e4: r6h = rxq[rxq_writepos]
  L19e4:
    19e6: if (r6l == 0xf2) goto L19ec
    19e8: goto L1aa6
  L19ec:
    19f6: if (rxq[{r6h:rxq_writepos}] != 0xf1) goto L1a0a
    19fe: if (bus_step == 0xf4) goto L1a0a
    1a02: bus_step = 0xf1
    1a06: goto L1aa4
  L1a0a:
    1a10: if (bus_step != 0xf1) goto L1a28
    1a14: bus_step = 0xf4
    1a22: rx_left = rxq[{r6h:rxq_writepos}] + 0x1
    1a26: goto L1aa4
    1a28: r6l = rxq_writepos
  L1a28:
    1a2a: if (r6l != 0xf4) goto L1a62
    1a30: if (rx_left != 0) goto L1a56
    1a34: rx_len = 0xff
    1a3c: rxq_writepos = rxq_good
    1a42: bus_sum = 0x0
    1a4c: rxq[{r6h:rxq_good}] = 0x0
    1a52: bus_step = 0x0
  L1a56:
    1a5c: rx_left = rx_left - 1
    1a60: goto L1aa4
  L1a62:
    1a70: if (rxq[{r6h:rxq_writepos}] != own_node) goto L1a9e
    1a7c: if (txq_readpos != txq_writepos) goto L1a86
    1a80: bus_state = 0xfc
    1a84: goto L1a8c
  L1a86:
    1a88: bus_state = 0xf1
  L1a8c:
    1a8e: bus_silence = 0x0
    1a92: bus_dir = 0x0
    1a96: TDR0 = 0x0
    1a98: SCR0.7 = 1
    1a9c: goto L1aa4
  L1a9e:
    1aa0: bus_state = 0xf3
  L1aa4:
    1aa4: goto L1ae4
  L1aa6:
    1aa8: if (r6l != 0xfe) goto L1ae4
    1aac: bus_silence = 0x0
    1ab0: bus_dir = 0x0
    1abc: next_node = rxq[{r6h:rxq_writepos}]
    1ad2: if (rxq[rxq_writepos] == bus_nodes[bus_index]) goto L1ae4
    1ad6: bus_state = 0xfa
    1adc: next_node = 0x0
    1ae0: bus_index2 = 0x0
  L1ae4:
    1aea: if (rx_len >u 0xa) goto L1b5e
    1af0: if (rx_left != 0) goto L1b52
    1af6: if (bus_sum != 0) goto L1b16
    1afe: if (rxq_free <=u 0x3) goto L1b16
    1b04: if (rxq_full != 0) goto L1b16
    1b0a: rxq_good = rxq_writepos
    1b10: bus_state = 0xf2
    1b14: goto L1b32
  L1b16:
    1b18: bus_silence = 0x0
    1b1e: bus_state = 0xf9
    1b24: bus_dir = 0x0
    1b28: TDR0 = 0x0
    1b2a: SCR0.7 = 1
    1b2e: rxq_full = 0x0
  L1b32:
    1b34: rx_len = 0xff
    1b3c: rxq_writepos = rxq_good
    1b42: bus_sum = 0x0
    1b4e: rxq[rxq_good] = 0x0
  L1b52:
    1b58: rx_left = rx_left - 1
    1b5c: goto L1b98
    1b5e: r6l = rx_left - 1
  L1b5e:
    1b60: if (r6l == 0xff) goto L1b98
    1b66: if (rx_left != 0) goto L1b8e
    1b6a: rx_len = 0xff
    1b72: rxq_writepos = rxq_good
    1b78: bus_sum = 0x0
    1b84: rxq[rxq_good] = 0x0
    1b8a: bus_state = 0xf2
  L1b8e:
    1b94: rx_left = rx_left - 1
  L1b98:
    1b9e: if (rx_len >u 0xa) goto L1bec
    1baa: if (rxq_readpos <=u rxq_writepos) goto L1bb4
    1bae: rxq_free = rxq_readpos - rxq_writepos
    1bb2: r6l = rxq_readpos - rxq_writepos
    1bb2: goto L1bbe
    1bb4: r6l = rxq_readpos - rxq_writepos
    1bb4: r5l = rxq_writepos
  L1bb4:
    1bba: rxq_free = 0x20 - (r5l - r6l)
    1bbe: r6l = 0x20 - (r5l - r6l)
  L1bbe:
    1bc0: if (r6l != 0) goto L1bc8
    1bc4: rxq_free = 0x1f
  L1bc8:
    1bce: if (rxq_free <=u 0x2) goto L1be6
    1bd6: rxq_writepos = rxq_writepos + 1
    1bdc: if (rxq_writepos + 1 != 0x20) goto L1be4
    1be0: rxq_writepos = 0x0
  L1be4:
    1be4: goto L1bec
  L1be6:
    1be8: rxq_full = 0x1
  L1bec:
    1bec: asm: andc #h7f,ccr
    1bfc: return

// ==== 1bfe send4  callers: 9f8a 9f9a 9ee0 9ef0 999e 99ae 934a 935a 936e 8f88 8f96 8fa6 8fb6 8ea0 8d06 8c9c 2fbe 3d36 88e2 880a 871c 872c 85ec 72b2 72f2 7330 736e 7140 6daa 6ca6 6d0c 6c2e 6c3e 5016 5036 3182 39a8 3722 349c 31fa 312c 4c7a 4b78 2566 4d88 4d22 4a64 4a74 483a 484a 2e2c 2d86 278a 21a2
    1c16: L19 = A
    1c1e: L18 = Al
    1c26: L17 = B0
    1c2e: L16 = B0l
    1c3a: r6 = send_raw({hi(r7 + 1):0x4}, r7 + 1)
    1c40: L20 = r6l
    1c46: sp op
    1c54: return

// ==== 1c56 send_raw  callers: 1206 1c3a 1d9e 7ec8 7e24 7d24 7c80 793e 789a 779a 76f6 7272
    1c6a: L18 = 0xff
    1c76: if (rxq_readpos <=u rxq_good) goto L1c80
    1c7a: L17 = rxq_readpos - rxq_good
    1c7e: r6l = rxq_readpos - rxq_good
    1c7e: goto L1c8a
    1c80: r6l = rxq_readpos - rxq_good
    1c80: r5l = rxq_good
  L1c80:
    1c86: L17 = 0x20 - (r5l - r6l)
    1c8a: r6l = 0x20 - (r5l - r6l)
  L1c8a:
    1c8c: if (r6l != 0) goto L1c94
    1c90: L17 = 0x1f
  L1c94:
    1c9a: if (L17 >u 0x2) goto L1ca0
    1c9c: goto L1d2c
  L1ca0:
    1ca0: r6 = txq_free(r6)
    1ca8: L17 = r6l
    1cae: if (Al >u r6l) goto L1d2a
    1cb6: L17 = txq_writepos
    1cc0: txq[txq_writepos] = Al
    1cc6: L16 = 0x0
  L1cca:
    1cd4: if (Al <=u L16) goto L1d0a
    1cdc: L17 = L17 + 1
    1ce2: if (L17 + 1 != 0x20) goto L1cea
    1ce6: L17 = 0x0
  L1cea:
    1cfa: txq[r6l] = *({hi(B0) + 0x0 +C:lo(B0) + L16})
    1d04: L16 = L16 + 1
    1d08: goto L1cca
  L1d0a:
    1d10: L17 = L17 + 1
    1d16: if (L17 + 1 != 0x20) goto L1d1e
    1d1a: L17 = 0x0
  L1d1e:
    1d20: L18 = 0x0
    1d26: txq_writepos = L17
  L1d2a:
    1d2a: goto L1d30
  L1d2c:
    1d2e: L18 = 0x80
  L1d30:
    1d44: return

// ==== 1d46 send8  callers: 8686 859a 2252 213c 4300
    1d58: sp op
    1d5e: A = L4
    1d64: Al = L3
    1d6c: L12 = B5
    1d74: L11 = B5l
    1d7c: L10 = B6
    1d84: L9 = B6l
    1d8c: L8 = B7
    1d94: L7 = B7l
    1d9e: r6 = send_raw({hi(r7):0x8}, r7)
    1da4: L6 = r6l
    1dac: sp op
    1dba: return

// ==== 1dbc cmd00_kv  callers: 5df4
    1dd8: if ({hi(A) & 0xff:lo(A) & 0x0} != 0) goto L1de6
    1de0: kv = Al & 0xff
    1de4: goto L1e14
  L1de6:
    1dee: if (w:A != 8193) goto L1dfc
    1df4: if (kv == 0) goto L1dfc
    1df8: kv = kv - 1
  L1dfc:
    1e04: if (w:A != 8192) goto L1e14
    1e0c: if (kv >=u 0x36) goto L1e14
    1e10: kv = kv + 1
  L1e14:
    1e16: stig_edit = 0xff
    1e1a: afc_edit = 0xff
    1e20: L17 = 0x11
    1e28: P6DR = P6DR & 0x1f
    1e2e: r6 = send2(0x4704)
    1e36: if (kv_variant != 0) goto L1e3e
    1e3a: L17 = 0x1
  L1e3e:
    1e40: L16 = 0x0
    1e46: L18 = 0xff
  L1e48:
    1e4a: if (L18 == 0) goto L1e6c
    1e50: r6 = send2(0x6000)
    1e54: L18 = r6l
    1e5c: if (L16 <=u 0x6) goto L1e64
    1e60: L18 = 0x0
    1e62: goto L1e6a
    1e64: r6l = 0x0
  L1e64:
    1e66: L16 = r6l + 1
  L1e6a:
    1e6a: goto L1e48
  L1e6c:
    1e70: r6 = cmd48_lens_reset({r6h:L17})
    1e86: return

// ==== 1e88 calc_ol_strength  callers: 9308 9232 8a0e 89a4 7146 6db0 6c72 6be8 252c
    1e9a: sp op
    1ea2: if (kv >=u 0xa) goto L1efa
    1ea6: B0 = 0x2
    1eb2: if (w:ol_coarse.w <u 2416) goto L1eca
    1eba: if (kv <=u 0x4) goto L1ec4
    1ebe: B0 = 0x9
    1ec2: goto L1eca
  L1ec4:
    1ec6: B0 = 0x3
  L1eca:
    1ed2: if (w:ol_coarse.w <u 3130) goto L1ef8
    1eda: if (kv <=u 0x4) goto L1ef0
    1ede: if (kv <=u 0x6) goto L1ee8
    1ee2: B0 = 0xa
    1ee6: goto L1eee
  L1ee8:
    1eea: B0 = 0xb
  L1eee:
    1eee: goto L1ef8
  L1ef0:
    1ef4: B0 = 0x8 - r6l
  L1ef8:
    1ef8: goto L1f5c
  L1efa:
    1efc: if (r6l <u 0x2b) goto L1f34
    1f06: if (w:ol_coarse.w <=u 2415) goto L1f2c
    1f0e: if (kv <=u 0x30) goto L1f24
    1f12: if (kv <=u 0x33) goto L1f1c
    1f16: B0 = 0x2
    1f1a: goto L1f22
  L1f1c:
    1f1e: B0 = 0x3
  L1f22:
    1f22: goto L1f2a
  L1f24:
    1f26: B0 = 0x9
  L1f2a:
    1f2a: goto L1f32
  L1f2c:
    1f2e: B0 = 0x0
  L1f32:
    1f32: goto L1f5c
  L1f34:
    1f3c: if (w:ol_coarse.w >=u 2416) goto L1f56
    1f44: if (kv <=u 0x19) goto L1f4e
    1f48: B0 = 0x1
    1f4c: goto L1f54
  L1f4e:
    1f50: B0 = 0x2
  L1f54:
    1f54: goto L1f5c
  L1f56:
    1f58: B0 = 0xc
  L1f5c:
    1f66: L2 = ol_coarse.w - ol_zero.w
    1f72: if (w:afc.w <=u 2048) goto L1f90
    1f80: r6 = udiv16({hi(afc.w) + 0xf8 +C:lo(afc.w) + 0x0})
    1f8a: L2 = r6 + L2
    1f8e: goto L1fae
  L1f90:
    1fa0: r6 = udiv16(0x800 - afc.w)
    1faa: L2 = L2 - r6
  L1fae:
    1fc2: r6 = mul32(ma218[B0 + B0].w)
    1fc6: L12 = r6
    1fca: A = r5
    1fe6: r6 = mul32(ma234[(B0 + B0) + (B0 + B0)].w)
    1fea: L8 = r6
    1fee: L10 = r5
    1ff8: if (B0 != 0x8) goto L2018
    200e: L4 = L12 + L8
    2012: L6 = {hi(A) + hi(L10) +C:lo(A) + lo(L10) +C}
    2016: goto L2034
  L2018:
    202c: L4 = L12 - L8
    2030: L6 = {hi(A) - hi(L10) -C:lo(A) - lo(L10) -C}
  L2034:
    2038: r6 = ulong_to_float(L4)
    2044: r6 = float_mul(r6)
    2048: mf884.w = r6
    204c: ol_strength.w = r5
    2054: sp op
    2064: return

// ==== 2066 cmd1f03_afc_align_table  callers: NONE
    207e: if (B0l == 0x3) goto L2084
    2080: goto L2152
  L2084:
    2088: L18 = B1l
    2096: L17 = shlr(shlr(shlr(shlr(L18))))
    209a: L16 = B1l & 0xf
    20a0: if (B1l & 0xf <u 0x3) goto L20a6
    20a2: goto L2152
  L20a6:
    20ac: if (L17 <u 0x3) goto L20b2
    20ae: goto L2152
  L20b2:
    20b6: afc_edit = B1l
    20d0: afc_table[(0x6 * L17) + (L16 + L16)] = B2l
    20ea: mfa31[(0x6 * L17) + (L16 + L16)] = B3l
    20f0: L15 = 0xff
  L20f4:
    20f8: if (L15 == 0) goto L214c
    213c: r6 = send8(0x1f03, {0x0 | 0x1:afc_edit}, afc_table[(0x6 * L17) + (L16 + L16)], mfa31[(0x6 * L17) + (L16 + L16)])
    2146: L15 = r6l
    214a: goto L20f4
  L214c:
    214e: afc_edit = 0xff
  L2152:
    2158: if (B0l != 0x4) goto L21ae
    215e: L18 = B1l
    216c: L17 = shlr(shlr(shlr(shlr(L18))))
    2170: L16 = B1l & 0xf
    2176: if (B1l & 0xf >=u 0x3) goto L21ae
    217e: if (L17 >=u 0x3) goto L21ae
    2184: afc_edit = B1l
    218a: L15 = 0xff
  L218e:
    2192: if (L15 == 0) goto L21ae
    21a2: r6 = send4(0x1f04, {0x0 | 0x1:afc_edit})
    21a8: L15 = r6l
    21ac: goto L218e
  L21ae:
    21b4: if (B0l == 0x5) goto L21ba
    21b6: goto L2268
  L21ba:
    21c0: if (afc_edit != 0xff) goto L21c6
    21c2: goto L2268
    21c6: r6l = afc_edit
  L21c6:
    21e4: afc_table[(0x6 * shlr(shlr(shlr(shlr(afc_edit))))) + ((r6l & 0xf) + (r6l & 0xf))] = afc_align_b
    21ec: L17 = shlr(shlr(shlr(shlr(afc_edit))))
    21f2: L16 = r6l & 0xf
    2200: mfa31[(0x6 * shlr(shlr(shlr(shlr(afc_edit))))) + ((r6l & 0xf) + (r6l & 0xf))] = afc_align_a
    2206: L15 = 0xff
  L220a:
    220e: if (L15 == 0) goto L2262
    2252: r6 = send8(0x1f03, {0x0 | 0x1:afc_edit}, afc_table[(0x6 * L17) + (L16 + L16)], mfa31[(0x6 * L17) + (L16 + L16)])
    225c: L15 = r6l
    2260: goto L220a
  L2262:
    2264: afc_edit = 0xff
  L2268:
    227a: return

// ==== 227c cmd11_afc_align_b  callers: 5fd6
    2292: L18 = Al
    22a0: if (w:lo(A) & 0x0 != 4352) goto L22a8
    22a4: afc_align_b = L18
  L22a8:
    22b4: if (w:lo(A) & 0x0 != 12544) goto L22ea
    22b8: asm: bld #7,r6l
    22c4: L16 = {(((hi(A) & 0xff) - 0x31 -C) - ((hi(A) & 0xff) - 0x31 -C) -C) + 0x0 +C:L18 + afc_align_b}
    22c8: afc_align_b = L18 + afc_align_b
    22d4: if (w:L16 <=s 255) goto L22dc
    22d8: afc_align_b = 0xff
  L22dc:
    22e2: if (L16 >=s 0) goto L22ea
    22e6: afc_align_b = 0x0
  L22ea:
    22fc: r6 = io_write(0xf1, 0x75, 0x0, afc_align_b)
    230e: r6 = send2({0x0 | 0x91:afc_align_b})
    2324: return

// ==== 2326 cmd12_afc_align_a  callers: 6016
    233c: L18 = Al
    234a: if (w:lo(A) & 0x0 != 4608) goto L2352
    234e: afc_align_a = L18
  L2352:
    235e: if (w:lo(A) & 0x0 != 12800) goto L2394
    2362: asm: bld #7,r6l
    236e: L16 = {(((hi(A) & 0xff) - 0x32 -C) - ((hi(A) & 0xff) - 0x32 -C) -C) + 0x0 +C:L18 + afc_align_a}
    2372: afc_align_a = L18 + afc_align_a
    237e: if (w:L16 <=s 255) goto L2386
    2382: afc_align_a = 0xff
  L2386:
    238c: if (L16 >=s 0) goto L2394
    2390: afc_align_a = 0x0
  L2394:
    23a6: r6 = io_write(0xf1, 0x74, 0x0, afc_align_a)
    23b8: r6 = send2({0x0 | 0x92:afc_align_a})
    23ce: return

// ==== 23d0 apply_afc_align  callers: 8df8 8a22 89b8 7560
    23e6: if (afc_edit == 0xff) goto L23ec
    23e8: goto L2498
  L23ec:
    23f2: if (kv >=u 0x15) goto L23fa
    23f6: L16 = 0x0
    23f8: goto L2408
    23fa: r6l = 0x0
  L23fa:
    23fc: if (r6l >=u 0x1b) goto L2404
    2400: L16 = 0x1
    2402: goto L2408
  L2404:
    2406: L16 = 0x2
  L2408:
    2410: if (w:wd.w >=u 100) goto L241a
    2414: L15 = 0x0
    2418: goto L2432
  L241a:
    2422: if (w:wd.w >=u 260) goto L242c
    2426: L15 = 0x1
    242a: goto L2432
  L242c:
    242e: L15 = 0x2
  L2432:
    245c: afc_align_b = afc_table[(0x6 * L16) + (L15 + L15)]
    2466: afc_align_a = mfa31[(0x6 * L16) + (L15 + L15)]
    2472: r6 = io_write({hi(L15 + L15):0xf1}, {hi(L15 + L15):0x75}, {hi(L15 + L15):0x0}, afc_table[(0x6 * L16) + (L15 + L15)])
    248e: r6 = io_write(0xf1, 0x74, 0x0, afc_align_a)
  L2498:
    24a8: return

// ==== 24aa cmd10_afc  callers: 5f96
    24c4: if (w:A != 4096) goto L24ce
    24ca: afc.w = B0
  L24ce:
    24da: if (w:lo(A) & 0x0 != 12288) goto L2512
    24e2: L18 = Al
    24e4: asm: bld #7,r5l
    24ee: L16 = ({r5h - r5h -C:Al}) + afc.w
    24f2: afc.w = ({r5h - r5h -C:Al}) + afc.w
    24fc: if (w:({r5h - r5h -C:Al}) + afc.w <=s 4095) goto L2506
    2502: afc.w = 0xfff
    2506: r5 = ({r5h - r5h -C:Al}) + afc.w
  L2506:
    250a: if (r5 >=s 0) goto L2512
    250e: afc.w = 0x0
  L2512:
    2522: r6 = io_write({hi(afc.w):0xf0}, {hi(afc.w):0x8}, {hi(afc.w):0x28}, afc.w)
    252c: r6 = calc_ol_strength(r6)
    2530: r6 = apply_magnification(r6)
    2534: r6 = apply_scan_offsets(r6)
    2538: r6 = apply_raster(r6)
    254c: r6 = timer_d_start(0x8d68, 0x1e, 0x1)
    2556: L18 = 0xff
  L2558:
    255a: if (L18 == 0) goto L2570
    2566: r6 = send4(0x9000, afc.w)
    256c: L18 = r6l
    256e: goto L2558
  L2570:
    2582: return

// ==== 2584 afc_sweep_step  callers: NONE
    259e: if (w:sweep_phase.w >u 90) goto L25e2
    25a6: if (sweep_phase.w <s 0) goto L25e2
    25c0: r6h = 0x0
    25c0: r6l = 0xa
  L25c0:
    25c8: if (r6l - 1 != 0) goto L25c0
    25d4: r6 = udiv32(r4 + r4)
    25d8: L16 = r6
    25e0: L18 = {r6h + 0x8 +C:r6l + 0x0}
  L25e2:
    25ea: if (w:sweep_phase.w >u 180) goto L262a
    25f4: if (w:sweep_phase.w <=u 90) goto L262a
    2608: r6h = hi(ma1b2[sweep_phase.w + sweep_phase.w].w)
    2608: r6l = 0xa
  L2608:
    2610: if (r6l - 1 != 0) goto L2608
    261c: r6 = udiv32(r4 + r4)
    2620: L16 = r6
    2628: L18 = {r6h + 0x8 +C:r6l + 0x0}
  L262a:
    2632: if (w:sweep_phase.w >u 270) goto L267a
    263c: if (w:sweep_phase.w <=u 180) goto L267a
    2656: r6h = 0x0
    2656: r6l = 0xa
  L2656:
    265e: if (r6l - 1 != 0) goto L2656
    266a: r6 = udiv32(r4 + r4)
    2674: L16 = r6
    2678: L18 = 0x800 - r6
  L267a:
    2682: if (w:sweep_phase.w >=u 360) goto L26c4
    268c: if (w:sweep_phase.w <=u 270) goto L26c4
    26a0: r6h = hi(ma04a[sweep_phase.w + sweep_phase.w].w)
    26a0: r6l = 0xa
  L26a0:
    26a8: if (r6l - 1 != 0) goto L26a0
    26b4: r6 = udiv32(r4 + r4)
    26be: L16 = r6
    26c2: L18 = 0x800 - r6
  L26c4:
    26ca: if (focus_aid.bit2 != 0) goto L26e8
    26d0: if (sweep_phase.w != 0) goto L26e8
    26d6: L18 = 0x800
    26dc: r6 = send2(0x4d02)
    26e2: focus_aid = 0x8
    26e6: goto L26f4
  L26e8:
    26f0: sweep_phase.w = {hi(sweep_phase.w) + 0x0 +C:lo(sweep_phase.w) + 0x5}
  L26f4:
    26fc: if (w:sweep_phase.w <u 360) goto L2704
    2700: sweep_phase.w = 0x0
  L2704:
    2712: r6 = io_write({hi(L18):0xf0}, {hi(L18):0x8}, {hi(L18):0x28}, L18)
    272e: return

// ==== 2730 unused_cmd13  callers: NONE
    2744: if (w:A != 4864) goto L2750
    274a: mf886.w = B0
    274e: goto L2780
  L2750:
    2756: if (w:A != 13057) goto L276c
    2760: if (w:mf886.w >=u 2047) goto L276c
    2768: mf886.w = mf886.w + 1
  L276c:
    2772: if (w:A != 13056) goto L2780
    2778: if (mf886.w == 0) goto L2780
    277c: mf886.w = mf886.w - 1
  L2780:
    278a: r6 = send4(0x9300, mf886.w)
    279e: return

// ==== 27a0 cmd4d_afc_sweep  callers: NONE
    27b4: if (Al != 0x1) goto L27e2
    27b8: sweep_phase.w = 0x0
    27be: focus_aid = 0x4
    27d2: r6 = timer_b_start(0x2584, 0x47, 0xff)
    27de: r6 = send2(0x4d04)
  L27e2:
    27e6: if (Al != 0) goto L2806
    27ee: if (focus_aid == 0x8) goto L27fc
    27f2: if (focus_aid == 0x4) goto L27fc
    27f8: r6 = send2(0x4d02)
  L27fc:
    2802: focus_aid = focus_aid & 0x0
    2806: r6l = focus_aid & 0x0
  L2806:
    2814: return

// ==== 2816 unused_set_mode2  callers: NONE
    282c: if (Al != 0x1) goto L2834
    2830: dead_mode = 0x2
  L2834:
    2838: if (Al != 0) goto L2840
    283c: dead_mode = 0x0
    2840: r6l = 0x0
  L2840:
    2850: return

// ==== 2852 cmd05_shift_x  callers: 5c3e
    2868: L18 = Al
    2876: if (w:lo(A) & 0x0 != 1280) goto L287e
    287a: gun_shift_x = L18
  L287e:
    288a: if (w:lo(A) & 0x0 != 9472) goto L28c0
    288e: asm: bld #7,r6l
    289a: L16 = {(((hi(A) & 0xff) - 0x25 -C) - ((hi(A) & 0xff) - 0x25 -C) -C) + 0x0 +C:L18 + gun_shift_x}
    289e: gun_shift_x = L18 + gun_shift_x
    28aa: if (w:L16 <=s 255) goto L28b2
    28ae: gun_shift_x = 0xff
  L28b2:
    28b8: if (L16 >=s 0) goto L28c0
    28bc: gun_shift_x = 0x0
  L28c0:
    28d2: r6 = io_write(0xf0, 0x30, 0x0, gun_shift_x)
    28e4: r6 = send2({0x0 | 0x85:gun_shift_x})
    28fa: return

// ==== 28fc cmd07_shift_y  callers: 5c7e
    2912: L18 = Al
    2920: if (w:lo(A) & 0x0 != 1792) goto L2928
    2924: gun_shift_y = L18
  L2928:
    2934: if (w:lo(A) & 0x0 != 9984) goto L296a
    2938: asm: bld #7,r6l
    2944: L16 = {(((hi(A) & 0xff) - 0x27 -C) - ((hi(A) & 0xff) - 0x27 -C) -C) + 0x0 +C:L18 + gun_shift_y}
    2948: gun_shift_y = L18 + gun_shift_y
    2954: if (w:L16 <=s 255) goto L295c
    2958: gun_shift_y = 0xff
  L295c:
    2962: if (L16 >=s 0) goto L296a
    2966: gun_shift_y = 0x0
  L296a:
    297c: r6 = io_write(0xf0, 0x34, 0x0, gun_shift_y)
    298e: r6 = send2({0x0 | 0x87:gun_shift_y})
    29a4: return

// ==== 29a6 cmd04_tilt_x  callers: 5cbe
    29bc: L18 = Al
    29ca: if (w:lo(A) & 0x0 != 1024) goto L29d2
    29ce: gun_tilt_x = L18
  L29d2:
    29de: if (w:lo(A) & 0x0 != 9216) goto L2a14
    29e2: asm: bld #7,r6l
    29ee: L16 = {(((hi(A) & 0xff) - 0x24 -C) - ((hi(A) & 0xff) - 0x24 -C) -C) + 0x0 +C:L18 + gun_tilt_x}
    29f2: gun_tilt_x = L18 + gun_tilt_x
    29fe: if (w:L16 <=s 255) goto L2a06
    2a02: gun_tilt_x = 0xff
  L2a06:
    2a0c: if (L16 >=s 0) goto L2a14
    2a10: gun_tilt_x = 0x0
  L2a14:
    2a26: r6 = io_write(0xf0, 0x31, 0x0, gun_tilt_x)
    2a38: r6 = send2({0x0 | 0x84:gun_tilt_x})
    2a4e: return

// ==== 2a50 cmd06_tilt_y  callers: 5cfe
    2a66: L18 = Al
    2a74: if (w:lo(A) & 0x0 != 1536) goto L2a7c
    2a78: gun_tilt_y = L18
  L2a7c:
    2a88: if (w:lo(A) & 0x0 != 9728) goto L2abe
    2a8c: asm: bld #7,r6l
    2a98: L16 = {(((hi(A) & 0xff) - 0x26 -C) - ((hi(A) & 0xff) - 0x26 -C) -C) + 0x0 +C:L18 + gun_tilt_y}
    2a9c: gun_tilt_y = L18 + gun_tilt_y
    2aa8: if (w:L16 <=s 255) goto L2ab0
    2aac: gun_tilt_y = 0xff
  L2ab0:
    2ab6: if (L16 >=s 0) goto L2abe
    2aba: gun_tilt_y = 0x0
  L2abe:
    2ad0: r6 = io_write(0xf0, 0x35, 0x0, gun_tilt_y)
    2ae2: r6 = send2({0x0 | 0x86:gun_tilt_y})
    2af8: return

// ==== 2afa unused_set_mode3  callers: NONE
    2b10: if (Al != 0x1) goto L2b18
    2b14: dead_mode = 0x3
  L2b18:
    2b1c: if (Al != 0) goto L2b24
    2b20: dead_mode = 0x0
    2b24: r6l = 0x0
  L2b24:
    2b34: return

// ==== 2b36 cmd5d_bus_owner  callers: NONE
    2b4c: if (Al != 0x1) goto L2b58
    2b4e: P1DR.7 = 1
    2b56: L16 = 0x5d04
  L2b58:
    2b5c: if (Al != 0) goto L2b6a
    2b62: P1DR = P1DR & 0x3f
    2b68: L16 = 0x5d02
  L2b6a:
    2b6c: Al = 0xff
  L2b70:
    2b74: if (Al == 0) goto L2b82
    2b78: r6 = send2(L16)
    2b7c: Al = r6l
    2b80: goto L2b70
  L2b82:
    2b92: return

// ==== 2b94 cmd47_blank  callers: NONE
    2bac: if (Al != 0x1) goto L2bda
    2bb2: if (blank_lock != 0) goto L2bda
    2bb8: P6DR = P6DR & 0x1f
    2bbc: blanked = 0x1
    2bc2: L16 = 0xff
  L2bc6:
    2bca: if (L16 == 0) goto L2bda
    2bd0: r6 = send2(0x4704)
    2bd4: L16 = r6l
    2bd8: goto L2bc6
  L2bda:
    2bde: if (Al != 0) goto L2c26
    2be4: if (blank_lock != 0) goto L2c0c
    2be6: P6DR.5 = 1
    2bec: blanked = 0x0
    2bf2: L16 = 0xff
  L2bf6:
    2bfa: if (L16 == 0) goto L2c0a
    2c00: r6 = send2(0x4702)
    2c04: L16 = r6l
    2c08: goto L2bf6
  L2c0a:
    2c0a: goto L2c26
  L2c0c:
    2c0e: L16 = 0xff
  L2c12:
    2c16: if (L16 == 0) goto L2c26
    2c1c: r6 = send2(0x4704)
    2c20: L16 = r6l
    2c24: goto L2c12
  L2c26:
    2c38: return

// ==== 2c3a unblank_after_ramp  callers: NONE
    2c4c: if (blanked != 0) goto L2c66
    2c52: if (blank_lock != 0) goto L2c66
    2c56: blanked = 0x0
    2c5a: P6DR.5 = 1
    2c62: r6 = send2(0x4702)
  L2c66:
    2c74: return

// ==== 2c76 cmd5c_invert  callers: NONE
    2c88: if (Al != 0) goto L2cb6
    2c8e: *(0xf88d).7 = 1
    2ca4: r6 = io_write(0xf2, 0xa0, 0x0, dh_latch)
    2cb2: r6 = send2(0x5c02)
  L2cb6:
    2cbc: if (Al != 0x1) goto L2cea
    2cc2: *(0xf88d).7 = 0
    2cd8: r6 = io_write(0xf2, 0xa0, 0x0, dh_latch)
    2ce6: r6 = send2(0x5c04)
  L2cea:
    2cf8: return

// ==== 2cfa cmd18_compo_brightness  callers: NONE
    2d14: if (w:A != 6144) goto L2d1e
    2d1a: compo_bri.w = B0
  L2d1e:
    2d2a: if (w:lo(A) & 0x0 != 14336) goto L2d62
    2d32: L18 = Al
    2d34: asm: bld #7,r5l
    2d3e: L16 = ({r5h - r5h -C:Al}) + compo_bri.w
    2d42: compo_bri.w = ({r5h - r5h -C:Al}) + compo_bri.w
    2d4c: if (w:({r5h - r5h -C:Al}) + compo_bri.w <=s 4095) goto L2d56
    2d52: compo_bri.w = 0xfff
    2d56: r5 = ({r5h - r5h -C:Al}) + compo_bri.w
  L2d56:
    2d5a: if (r5 >=s 0) goto L2d62
    2d5e: compo_bri.w = 0x0
  L2d62:
    2d72: r6 = io_write({hi(compo_bri.w):0xf2}, {hi(compo_bri.w):0xbd}, {hi(compo_bri.w):0xc4}, compo_bri.w)
    2d86: r6 = send4(0x9800, compo_bri.w)
    2d9e: return

// ==== 2da0 cmd17_shadow_contrast  callers: NONE
    2dba: if (w:A != 5888) goto L2dc4
    2dc0: shadow_cont.w = B0
  L2dc4:
    2dd0: if (w:lo(A) & 0x0 != 14080) goto L2e08
    2dd8: L18 = Al
    2dda: asm: bld #7,r5l
    2de4: L16 = ({r5h - r5h -C:Al}) + shadow_cont.w
    2de8: shadow_cont.w = ({r5h - r5h -C:Al}) + shadow_cont.w
    2df2: if (w:({r5h - r5h -C:Al}) + shadow_cont.w <=s 4095) goto L2dfc
    2df8: shadow_cont.w = 0xfff
    2dfc: r5 = ({r5h - r5h -C:Al}) + shadow_cont.w
  L2dfc:
    2e00: if (r5 >=s 0) goto L2e08
    2e04: shadow_cont.w = 0x0
  L2e08:
    2e18: r6 = io_write({hi(shadow_cont.w):0xf2}, {hi(shadow_cont.w):0xbc}, {hi(shadow_cont.w):0xc4}, shadow_cont.w)
    2e2c: r6 = send4(0x9700, shadow_cont.w)
    2e44: return

// ==== 2e46 cmd16_brightness  callers: 8a5c
    2e58: sp op
    2e5e: L12 = 0x800
    2e66: if (signal != 0) goto L2e70
    2e6c: L12 = bri_sei.w
  L2e70:
    2e76: if (signal != 0x1) goto L2e80
    2e7c: L12 = bri_ref.w
  L2e80:
    2e86: if (signal != 0x2) goto L2e90
    2e8c: L12 = bri_topo.w
  L2e90:
    2e96: if (signal != 0x3) goto L2ea0
    2e9c: L12 = bri_compo.w
  L2ea0:
    2ea6: if (signal != 0x4) goto L2eb0
    2eac: L12 = bri_shadow.w
  L2eb0:
    2eb6: if (signal <u 0x7) goto L2ec4
    2eba: if (signal >=u 0xc) goto L2ec4
    2ec0: L12 = bri_option.w
  L2ec4:
    2eca: if (signal <u 0x10) goto L2ed8
    2ece: if (signal >u 0x15) goto L2ed8
    2ed4: L12 = bri_option.w
  L2ed8:
    2ede: if (signal == 0xc) goto L2ee4
    2ee2: if (signal != 0x17) goto L2eec
  L2ee4:
    2ee8: L12 = bri_lvse.w
  L2eec:
    2ef2: if (signal != 0x5) goto L2efc
    2ef6: if (signal != 0x6) goto L2efc
    2ef8: goto L2fc4
  L2efc:
    2f04: if (w:L6 != 38400) goto L2f12
    2f0a: L12 = B4
    2f0e: goto L2fc4
  L2f12:
    2f1a: if (w:L6 != 5632) goto L2f24
    2f20: L12 = B4
  L2f24:
    2f30: if (w:lo(L6) & 0x0 != 13824) goto L2f6e
    2f38: L10 = L5
    2f3c: asm: bld #7,r5l
    2f46: L8 = ({r5h - r5h -C:L5}) + L12
    2f4a: L12 = ({r5h - r5h -C:L5}) + L12
    2f56: if (w:L8 <=s 4095) goto L2f60
    2f5c: L12 = 0xfff
  L2f60:
    2f66: if (L8 >=s 0) goto L2f6e
    2f6a: L12 = 0x0
  L2f6e:
    2f74: if (signal == 0xc) goto L2f7a
    2f78: if (signal != 0x17) goto L2f9a
  L2f7a:
    2f8e: r6 = io_write({hi(L12) ^ 0xff:0xf2}, {hi(L12) ^ 0xff:0xbd}, {hi(L12) ^ 0xff:0xc4}, {hi(L12) ^ 0xff:lo(L12) ^ 0xff})
    2f98: goto L2fb4
  L2f9a:
    2faa: r6 = io_write({hi(L12):0xf2}, {hi(L12):0xad}, {hi(L12):0xc0}, L12)
  L2fb4:
    2fbe: r6 = send4(0x9600, L12)
  L2fc4:
    2fc8: if (signal != 0) goto L2fd2
    2fce: bri_sei.w = L12
  L2fd2:
    2fd8: if (signal != 0x1) goto L2fe2
    2fde: bri_ref.w = L12
  L2fe2:
    2fe8: if (signal != 0x2) goto L2ff2
    2fee: bri_topo.w = L12
  L2ff2:
    2ff8: if (signal != 0x3) goto L3002
    2ffe: bri_compo.w = L12
  L3002:
    3008: if (signal != 0x4) goto L3012
    300e: bri_shadow.w = L12
  L3012:
    3018: if (signal <u 0x7) goto L3026
    301c: if (signal >=u 0xc) goto L3026
    3022: bri_option.w = L12
  L3026:
    302c: if (signal <u 0x10) goto L303a
    3030: if (signal >u 0x15) goto L303a
    3036: bri_option.w = L12
  L303a:
    3040: if (signal == 0xc) goto L3046
    3044: if (signal != 0x17) goto L304e
  L3046:
    304a: bri_lvse.w = L12
  L304e:
    3052: sp op
    3060: return

// ==== 3062 cmd08_cl1  callers: 6452 5d3a
    3080: if (w:lo(A) & 0x0 == 10240) goto L3086
    3082: goto L313c
  L3086:
    308a: L16 = Al
    3092: L18 = 0x1
    309c: if (w:cl1.w <=u 91) goto L30a4
    30a2: L18 = 0x4
  L30a4:
    30ac: if (w:cl1.w <=u 32) goto L30b4
    30b2: L18 = 0x8
  L30b4:
    30bc: if (w:cl1.w <=u 222) goto L30c4
    30c2: L18 = 0x10
  L30c4:
    30c8: asm: bld #7,r6l
    30ce: r6 = mul16({r6h - r6h -C:L16})
    30d8: L18 = r6 + cl1.w
    30da: cl1.w = r6 + cl1.w
    30e2: if (w:r6 + cl1.w <=s 4095) goto L30ec
    30e8: cl1.w = 0xfff
  L30ec:
    30f0: if (L18 >=s 0) goto L30f8
    30f4: cl1.w = 0x0
  L30f8:
    30f8: r6 = contrast_follows_cl1(r6)
    310c: r6 = io_write({hi(cl1.w):0xf0}, {hi(cl1.w):0x5}, {hi(cl1.w):0x24}, cl1.w)
    3118: L16 = 0xff
  L311c:
    3120: if (L16 == 0) goto L3138
    312c: r6 = send4(0x8800, cl1.w)
    3132: L16 = r6l
    3136: goto L311c
  L3138:
    3138: goto L3206
  L313c:
    3144: if (w:A != 2048) goto L3190
    314a: cl1.w = B0
    314e: r6 = contrast_follows_cl1(B0)
    3162: r6 = io_write({hi(cl1.w):0xf0}, {hi(cl1.w):0x5}, {hi(cl1.w):0x24}, cl1.w)
    316e: L16 = 0xff
  L3172:
    3176: if (L16 == 0) goto L318e
    3182: r6 = send4(0x8800, cl1.w)
    3188: L16 = r6l
    318c: goto L3172
  L318e:
    318e: goto L3206
  L3190:
    3198: if (w:A != 2049) goto L3206
    31a4: L18 = cl1.w + B0
    31a6: cl1.w = cl1.w + B0
    31b0: if (w:cl1.w + B0 <=s 4095) goto L31ba
    31b6: cl1.w = 0xfff
    31ba: r5 = cl1.w + B0
  L31ba:
    31be: if (r5 >=s 0) goto L31c6
    31c2: cl1.w = 0x0
  L31c6:
    31c6: r6 = contrast_follows_cl1(r6)
    31da: r6 = io_write({hi(cl1.w):0xf0}, {hi(cl1.w):0x5}, {hi(cl1.w):0x24}, cl1.w)
    31e6: L16 = 0xff
  L31ea:
    31ee: if (L16 == 0) goto L3206
    31fa: r6 = send4(0x8800, cl1.w)
    3200: L16 = r6l
    3204: goto L31ea
  L3206:
    3218: return

// ==== 321a contrast_follows_cl1  callers: 314e 31c6 30f8
    322c: sp op
    3232: if (signal == 0) goto L3238
    3234: r6l = signal
    3234: goto L34a6
  L3238:
    3246: L8 = ma0a8.w
    324a: cont_table.w = ma0a8.w
    324e: L2 = cont_sei.w - cont_table.w
    3254: if (cont_sei.w - cont_table.w <s 0) goto L3260
    325a: L3 = ma0f4
    325e: goto L3268
  L3260:
    3264: L3 = ma108
  L3268:
    326a: L4 = 0x0
  L326e:
    3274: if (L4 <u 0x13) goto L327a
    3276: goto L335a
  L327a:
    3288: if (ma0ce[r6l + r6l].w >u cl1.w) goto L328e
    328a: goto L334c
    328e: r5 = cl1.w
  L328e:
    329c: if (ma0d0[L4 + L4].w <=u r5) goto L32a2
    329e: goto L334c
  L32a2:
    32ea: L12 = (ma0a8[L4 + L4].w) - (ma0aa[L4 + L4].w)
    32f2: L10 = (ma0ce[L4 + L4].w) - cl1.w
    3300: A = (ma0ce[L4 + L4].w) - (ma0d0[L4 + L4].w)
    3304: r6 = mul32((ma0a8[L4 + L4].w) - (ma0aa[L4 + L4].w))
    330c: r6 = udiv32(r6)
    331e: L8 = (ma0a8[L4 + L4].w) - r6
    3322: cont_table.w = (ma0a8[L4 + L4].w) - r6
    332c: if (L2 <s 0) goto L333e
    3338: L3 = ma0f4[L4]
    333c: goto L334c
  L333e:
    3348: L3 = ma108[L4]
  L334c:
    3352: L4 = L4 + 1
    3356: goto L326e
  L335a:
    3366: asm: bld #7,r4h
    336c: r6 = mul32(L3)
    3378: r6 = sdiv32(r6)
    337c: L0 = r6
    338c: asm: bld #7,r4h
    3392: r6 = mul32(L3)
    339e: r6 = smod32(r6)
    33ac: if (r6 <=s shlr(cont_factor)) goto L33ba
    33b4: L2 = L0 + 1
    33b8: goto L33c2
  L33ba:
    33be: L2 = L0
  L33c2:
    33c6: cont_factor = L3
    33d4: L8 = L8 + L2
    33e6: if (w:cont_table.w + L2 <=s 4095) goto L3400
    33ec: L8 = 0xfff
    33fa: cont_table.w = 0xfff - L2
    33fe: goto L3418
    3400: r5 = 0xfff - L2
  L3400:
    3408: if (cont_table.w + r5 >s 0) goto L3418
    340c: L8 = 0x0
    3414: cont_table.w = L2
  L3418:
    342c: r6 = split_12bit(L8, {hi(r7) + 0x0 +C:lo(r7) + 0xa}, {hi(r7) + 0x0 +C:lo(r7) + 0x9})
    3444: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3464: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L5 ^ 0xff})
    3484: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L6 ^ 0xff})
    3492: cont_sei.w = L8
    349c: r6 = send4(0x9500, L8)
    34a2: goto L39ae
  L34a6:
    34a8: if (r6l >=u 0x7) goto L34ae
    34aa: goto L372c
  L34ae:
    34b0: if (r6l <u 0xc) goto L34b6
    34b2: goto L372c
  L34b6:
    34b8: if (r6l != 0x8) goto L34be
    34ba: goto L372c
  L34be:
    34cc: L8 = ma0a8.w
    34d0: cont_table2.w = ma0a8.w
    34d4: L2 = cont_option.w - cont_table2.w
    34da: if (cont_option.w - cont_table2.w <s 0) goto L34e6
    34e0: L3 = ma0f4
    34e4: goto L34ee
  L34e6:
    34ea: L3 = ma108
  L34ee:
    34f0: L4 = 0x0
  L34f4:
    34fa: if (L4 <u 0x13) goto L3500
    34fc: goto L35e0
  L3500:
    350e: if (ma0ce[r6l + r6l].w >u cl1.w) goto L3514
    3510: goto L35d2
    3514: r5 = cl1.w
  L3514:
    3522: if (ma0d0[L4 + L4].w <=u r5) goto L3528
    3524: goto L35d2
  L3528:
    3570: L12 = (ma0a8[L4 + L4].w) - (ma0aa[L4 + L4].w)
    3578: L10 = (ma0ce[L4 + L4].w) - cl1.w
    3586: A = (ma0ce[L4 + L4].w) - (ma0d0[L4 + L4].w)
    358a: r6 = mul32((ma0a8[L4 + L4].w) - (ma0aa[L4 + L4].w))
    3592: r6 = udiv32(r6)
    35a4: L8 = (ma0a8[L4 + L4].w) - r6
    35a8: cont_table2.w = (ma0a8[L4 + L4].w) - r6
    35b2: if (L2 <s 0) goto L35c4
    35be: L3 = ma0f4[L4]
    35c2: goto L35d2
  L35c4:
    35ce: L3 = ma108[L4]
  L35d2:
    35d8: L4 = L4 + 1
    35dc: goto L34f4
  L35e0:
    35ec: asm: bld #7,r4h
    35f2: r6 = mul32(L3)
    35fe: r6 = sdiv32(r6)
    3602: L0 = r6
    3612: asm: bld #7,r4h
    3618: r6 = mul32(L3)
    3624: r6 = smod32(r6)
    3632: if (r6 <=s shlr(cont_factor2)) goto L3640
    363a: L2 = L0 + 1
    363e: goto L3648
  L3640:
    3644: L2 = L0
  L3648:
    364c: cont_factor2 = L3
    365a: L8 = L8 + L2
    366c: if (w:cont_table2.w + L2 <=s 4095) goto L3686
    3672: L8 = 0xfff
    3680: cont_table2.w = 0xfff - L2
    3684: goto L369e
    3686: r5 = 0xfff - L2
  L3686:
    368e: if (cont_table2.w + r5 >s 0) goto L369e
    3692: L8 = 0x0
    369a: cont_table2.w = L2
  L369e:
    36b2: r6 = split_12bit(L8, {hi(r7) + 0x0 +C:lo(r7) + 0xa}, {hi(r7) + 0x0 +C:lo(r7) + 0x9})
    36ca: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    36ea: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L5 ^ 0xff})
    370a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L6 ^ 0xff})
    3718: cont_option.w = L8
    3722: r6 = send4(0x9500, L8)
    3728: goto L39ae
  L372c:
    372e: if (r6l >=u 0x10) goto L3734
    3730: goto L39ae
  L3734:
    3736: if (r6l <=u 0x15) goto L373c
    3738: goto L39ae
  L373c:
    373e: if (r6l != 0x14) goto L3744
    3740: goto L39ae
  L3744:
    3752: L8 = ma0a8.w
    3756: cont_table2.w = ma0a8.w
    375a: L2 = cont_option.w - cont_table2.w
    3760: if (cont_option.w - cont_table2.w <s 0) goto L376c
    3766: L3 = ma0f4
    376a: goto L3774
  L376c:
    3770: L3 = ma108
  L3774:
    3776: L4 = 0x0
  L377a:
    3780: if (L4 <u 0x13) goto L3786
    3782: goto L3866
  L3786:
    3794: if (ma0ce[r6l + r6l].w >u cl1.w) goto L379a
    3796: goto L3858
    379a: r5 = cl1.w
  L379a:
    37a8: if (ma0d0[L4 + L4].w <=u r5) goto L37ae
    37aa: goto L3858
  L37ae:
    37f6: L12 = (ma0a8[L4 + L4].w) - (ma0aa[L4 + L4].w)
    37fe: L10 = (ma0ce[L4 + L4].w) - cl1.w
    380c: A = (ma0ce[L4 + L4].w) - (ma0d0[L4 + L4].w)
    3810: r6 = mul32((ma0a8[L4 + L4].w) - (ma0aa[L4 + L4].w))
    3818: r6 = udiv32(r6)
    382a: L8 = (ma0a8[L4 + L4].w) - r6
    382e: cont_table2.w = (ma0a8[L4 + L4].w) - r6
    3838: if (L2 <s 0) goto L384a
    3844: L3 = ma0f4[L4]
    3848: goto L3858
  L384a:
    3854: L3 = ma108[L4]
  L3858:
    385e: L4 = L4 + 1
    3862: goto L377a
  L3866:
    3872: asm: bld #7,r4h
    3878: r6 = mul32(L3)
    3884: r6 = sdiv32(r6)
    3888: L0 = r6
    3898: asm: bld #7,r4h
    389e: r6 = mul32(L3)
    38aa: r6 = smod32(r6)
    38b8: if (r6 <=s shlr(cont_factor2)) goto L38c6
    38c0: L2 = L0 + 1
    38c4: goto L38ce
  L38c6:
    38ca: L2 = L0
  L38ce:
    38d2: cont_factor2 = L3
    38e0: L8 = L8 + L2
    38f2: if (w:cont_table2.w + L2 <=s 4095) goto L390c
    38f8: L8 = 0xfff
    3906: cont_table2.w = 0xfff - L2
    390a: goto L3924
    390c: r5 = 0xfff - L2
  L390c:
    3914: if (cont_table2.w + r5 >s 0) goto L3924
    3918: L8 = 0x0
    3920: cont_table2.w = L2
  L3924:
    3938: r6 = split_12bit(L8, {hi(r7) + 0x0 +C:lo(r7) + 0xa}, {hi(r7) + 0x0 +C:lo(r7) + 0x9})
    3950: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3970: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L5 ^ 0xff})
    3990: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L6 ^ 0xff})
    399e: cont_option.w = L8
    39a8: r6 = send4(0x9500, L8)
  L39ae:
    39b2: sp op
    39c2: return

// ==== 39c4 cmd15_contrast  callers: 8a4a
    39d6: sp op
    39da: L12 = 0x0
    39e2: if (signal != 0) goto L39ec
    39e8: L12 = cont_sei.w
  L39ec:
    39f2: if (signal != 0x1) goto L39fc
    39f8: L12 = cont_ref.w
  L39fc:
    3a02: if (signal != 0x2) goto L3a0c
    3a08: L12 = cont_topo.w
  L3a0c:
    3a12: if (signal != 0x3) goto L3a1c
    3a18: L12 = cont_compo.w
  L3a1c:
    3a22: if (signal != 0x4) goto L3a2c
    3a28: L12 = cont_shadow.w
  L3a2c:
    3a32: if (signal <u 0x7) goto L3a40
    3a36: if (signal >=u 0xc) goto L3a40
    3a3c: L12 = cont_option.w
  L3a40:
    3a46: if (signal <u 0x10) goto L3a54
    3a4a: if (signal >u 0x15) goto L3a54
    3a50: L12 = cont_option.w
  L3a54:
    3a5a: if (signal == 0xc) goto L3a60
    3a5e: if (signal != 0x17) goto L3a68
  L3a60:
    3a64: L12 = cont_lvse.w
  L3a68:
    3a6e: if (signal != 0x5) goto L3a78
    3a72: if (signal != 0x6) goto L3a78
    3a74: goto L3d3c
  L3a78:
    3a80: if (w:L6 != 38144) goto L3a8e
    3a86: L12 = B4
    3a8a: goto L3d3c
  L3a8e:
    3a96: if (w:L6 != 5376) goto L3aa0
    3a9c: L12 = B4
  L3aa0:
    3aac: if (w:lo(L6) & 0x0 != 13568) goto L3aea
    3ab4: L10 = L5
    3ab8: asm: bld #7,r5l
    3ac2: L8 = ({r5h - r5h -C:L5}) + L12
    3ac6: L12 = ({r5h - r5h -C:L5}) + L12
    3ad2: if (w:L8 <=s 4095) goto L3adc
    3ad8: L12 = 0xfff
  L3adc:
    3ae2: if (L8 >=s 0) goto L3aea
    3ae6: L12 = 0x0
  L3aea:
    3af0: if (signal <u 0x2) goto L3af6
    3af2: goto L3b8c
  L3af6:
    3afe: if (w:cont_sei.w != 4095) goto L3b1c
    3b08: if (w:L12 >=u 4095) goto L3b1c
    3b12: if (w:cont_table.w <=u 4095) goto L3b1c
    3b18: cont_table.w = L12
  L3b1c:
    3b2c: r6 = split_12bit(L12, r7 + 2, r7 + 1)
    3b44: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3b64: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:Al ^ 0xff})
    3b82: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:A ^ 0xff})
  L3b8c:
    3b92: if (signal <u 0x2) goto L3bb2
    3b96: if (signal >=u 0x5) goto L3bb2
    3ba8: r6 = io_write({hi(L12):0xf2}, {hi(L12):0xac}, {hi(L12):0xc0}, L12)
  L3bb2:
    3bb8: if (signal >=u 0x7) goto L3bbe
    3bba: goto L3c5c
    3bbe: r6l = signal
  L3bbe:
    3bc0: if (r6l <u 0xc) goto L3bc6
    3bc2: goto L3c5c
  L3bc6:
    3bce: if (w:cont_option.w != 4095) goto L3bec
    3bd8: if (w:L12 >=u 4095) goto L3bec
    3be2: if (w:cont_table2.w <=u 4095) goto L3bec
    3be8: cont_table2.w = L12
  L3bec:
    3bfc: r6 = split_12bit(L12, r7 + 2, r7 + 1)
    3c14: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3c34: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:Al ^ 0xff})
    3c52: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:A ^ 0xff})
  L3c5c:
    3c62: if (signal >=u 0x10) goto L3c68
    3c64: goto L3d06
    3c68: r6l = signal
  L3c68:
    3c6a: if (r6l <=u 0x15) goto L3c70
    3c6c: goto L3d06
  L3c70:
    3c78: if (w:cont_option.w != 4095) goto L3c96
    3c82: if (w:L12 >=u 4095) goto L3c96
    3c8c: if (w:cont_table2.w <=u 4095) goto L3c96
    3c92: cont_table2.w = L12
  L3c96:
    3ca6: r6 = split_12bit(L12, r7 + 2, r7 + 1)
    3cbe: r6 = io_write(0x4f2, 0x4ac, 0x4c0, 0x400)
    3cde: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:Al ^ 0xff})
    3cfc: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:A ^ 0xff})
  L3d06:
    3d0c: if (signal == 0xc) goto L3d12
    3d10: if (signal != 0x17) goto L3d2c
  L3d12:
    3d22: r6 = io_write({hi(L12):0xf2}, {hi(L12):0xbc}, {hi(L12):0xc4}, L12)
  L3d2c:
    3d36: r6 = send4(0x9500, L12)
  L3d3c:
    3d40: if (signal != 0) goto L3d4a
    3d46: cont_sei.w = L12
  L3d4a:
    3d50: if (signal != 0x1) goto L3d5a
    3d56: cont_ref.w = L12
  L3d5a:
    3d60: if (signal != 0x2) goto L3d6a
    3d66: cont_topo.w = L12
  L3d6a:
    3d70: if (signal != 0x3) goto L3d7a
    3d76: cont_compo.w = L12
  L3d7a:
    3d80: if (signal != 0x4) goto L3d8a
    3d86: cont_shadow.w = L12
  L3d8a:
    3d90: if (signal <u 0x7) goto L3d9e
    3d94: if (signal >=u 0xc) goto L3d9e
    3d9a: cont_option.w = L12
  L3d9e:
    3da4: if (signal <u 0x10) goto L3db2
    3da8: if (signal >u 0x15) goto L3db2
    3dae: cont_option.w = L12
  L3db2:
    3db8: if (signal == 0xc) goto L3dbe
    3dbc: if (signal != 0x17) goto L3dc6
  L3dbe:
    3dc2: cont_lvse.w = L12
  L3dc6:
    3dca: sp op
    3dd8: return

// ==== 3dda cmd0c_dfu_amount  callers: 405c 67fe
    3dec: sp op
    3df2: L10 = L5
    3e02: if (w:lo(L6) & 0x0 != 3072) goto L3e0c
    3e08: dfu_amount = L10
  L3e0c:
    3e18: if (w:lo(L6) & 0x0 != 11264) goto L3e54
    3e22: asm: bld #7,r5l
    3e2a: L12 = dfu_amount
    3e2e: L8 = {(r5h - r5h -C) + 0x0 +C:L10 + dfu_amount}
    3e32: dfu_amount = L10 + dfu_amount
    3e3e: if (w:L8 <=s 255) goto L3e46
    3e42: dfu_amount = 0xff
  L3e46:
    3e4c: if (L8 >=s 0) goto L3e54
    3e50: dfu_amount = 0x0
  L3e54:
    3e5a: if (focus_aid == 0x1) goto L3e60
    3e5c: goto L3ff8
  L3e60:
    3e6c: A = ma13c[kv + kv].w
    3e7a: L12 = rotl(rotl(rotl(mag_code))) & 0x7
    3e8c: L11 = ma11c[mag_code & 0x1f]
    3e92: L10 = 0x12
    3e9e: if (w:wd.w >=u 450) goto L3ea6
    3ea2: L10 = 0x19
  L3ea6:
    3eae: if (w:wd.w >=u 300) goto L3eb6
    3eb2: L10 = 0x23
  L3eb6:
    3ebe: if (w:wd.w >=u 180) goto L3ec6
    3ec2: L10 = 0x32
  L3ec6:
    3ece: if (w:wd.w >=u 110) goto L3ed6
    3ed2: L10 = 0x46
  L3ed6:
    3ee0: r6 = mul32(A)
    3eec: r6 = udiv32(r6)
    3efc: A = r6
    3f04: r6 = mul32(L10)
    3f0e: r6 = udiv32(r6)
    3f12: A = r6
    3f18: if (w:r6l >=u 255) goto L3f30
    3f20: r6 = mul16(A)
    3f24: A = r6
    3f2c: L12 = L12 + 1
  L3f30:
    3f36: if (w:A <=u 4095) goto L3f5c
    3f3c: if (L12 == 0) goto L3f56
    3f44: r6 = udiv16(A)
    3f48: A = r6
    3f50: L12 = L12 - 1
    3f54: goto L3f5c
  L3f56:
    3f5a: A = 0xfff
  L3f5c:
    3f62: if (L12 <u 0x4) goto L3f6c
    3f66: L12 = 0x1f
    3f6a: goto L3f76
    3f6c: r6l = 0x1f
  L3f6c:
    3f72: L12 = shll(shll(r6l)) + 0x1
  L3f76:
    3f82: r6 = mul32(A)
    3f8c: r6 = udiv32(r6)
    3f94: A = r6
    3fa0: r6 = io_write({r6h:0xf3}, {r6h:0x84}, 0x0, 0x0)
    3fba: r6 = io_write(0xf3, 0x88, 0x0, 0x21)
    3fd2: r6 = io_write({hi(A):0xf0}, {hi(A):0x9}, {hi(A):0x28}, A)
    3fee: r6 = io_write(0xf0, 0x10, 0x0, L12)
  L3ff8:
    4000: r6 = send2({0x0 | 0x8c:dfu_amount})
    4008: sp op
    4016: return

// ==== 4018 cmd4a_dfu  callers: 709a 6fa6 60ce
    4030: if (Al != 0x1) goto L4062
    4036: L16 = 0x4a04
    403c: L18 = 0x21
    4040: focus_aid = 0x1
    4048: r6 = send2(0x4902)
    405c: r6 = cmd0c_dfu_amount({0x0 | 0xc:dfu_amount}, dfu_amount)
  L4062:
    4066: if (Al != 0) goto L4094
    406c: L16 = 0x4a02
    4072: L18 = 0x1
    4076: focus_aid = 0x0
    408a: r6 = io_write(0xf0, 0x10, 0x0, 0x1e)
  L4094:
    40a0: r6 = io_write(0xf3, 0x84, 0x0, 0x0)
    40ba: r6 = io_write(0xf3, 0x88, 0x0, L18)
    40c8: r6 = send2(L16)
    40de: return

// ==== 40e0 main  callers: 0176
    40e4: sp op
    40e6: r6 = port_init(0xffd4)
    40ec: r6 = serial_init_addr({r6h:0x22})
    40f0: r6 = defaults_init(r6)
  L40f4:
    40f4: r6 = rxq_empty(r6)
    40fa: if (r6l == 0) goto L4100
    40fc: goto L430a
  L4100:
    4106: r6 = rxq_read({hi(r7) + 0x0 +C:lo(r7) + 0x4})
    410a: P6DR.4 = 1
    4112: if (P1DR.bit7 == 0) goto L4120
    411a: if (B1 == 0x5d) goto L4120
    411c: goto L4292
  L4120:
    4126: if (B1 != 0x1f) goto L415a
    412e: if (B1l >u 0x9) goto L415a
    4132: L0 = B1l
    4144: r6 = ma07c[B1l + B1l].w
    4144: r5l = lo(r7) + 0x1c
  L4144:
    414c: if (r3l + 0xff != 0) goto L4144
    414e: B11 = r6
    4152: r6 = *r6(r6)
    4158: sp op
  L415a:
    4162: if (w:B7 <u 7680) goto L419c
    416c: if (w:B7 >=u 7692) goto L419c
    4174: L0 = B1l
    4186: r6 = ma090[B1l + B1l].w
    4186: r5l = lo(r7) + 0x1c
  L4186:
    418e: if (r3l + 0xff != 0) goto L4186
    4190: B11 = r6
    4194: r6 = *r6(r6)
    419a: sp op
  L419c:
    41a2: if (B1 >=u 0x40) goto L41ec
    41a6: if (B1 == 0x1f) goto L41ec
    41aa: if (B1 == 0x1e) goto L41ec
    41ae: if (B1 == 0x14) goto L41ec
    41b8: if (w:B7 == 3585) goto L41ec
    41c2: L0 = B1 & 0x1f
    41d6: B19 = B8
    41da: B0 = m9ffc[(B1 & 0x1f) + (B1 & 0x1f)].w
    41e0: B20 = B7
    41e8: r6 = *B7(B7)
  L41ec:
    41f2: if (B1 != 0x14) goto L4234
    41f6: B18 = 0x0
  L41fa:
    4200: if (B18 >u 0x4) goto L422a
    421a: ofs28[(B18 + B18) + r7].w = *((B18 + B18) + ({hi(r7) + 0x0 +C:lo(r7) + 0x10})).w
    4224: B18 = B18 + 1
    4228: goto L41fa
  L422a:
    4230: r6 = cmd14_rotation({hi(r7) + 0x0 +C:lo(r7) + 0x1c})
  L4234:
    423c: if (w:B7 != 3585) goto L424e
    4248: r6 = cmd0e01_shift_both(B8)
  L424e:
    4254: if (B1 <u 0x40) goto L4272
    4258: if (B1 >=u 0x60) goto L4272
    426a: L0 = B1l
    426c: B0 = ma03c[(B1 + 0xc0) + (B1 + 0xc0)].w
    4270: r6 = *{r6h:B1l}({r6h:B1l})
  L4272:
    4278: if (B1 != 0x77) goto L4282
    427e: r6 = cmd77({r6h:B1l})
  L4282:
    4288: if (B1 != 0x79) goto L4292
    428e: r6 = cmd79_chamber_scope({r6h:B1l})
  L4292:
    4298: if (B1 <u 0x83) goto L42ba
    429c: if (B1 >=u 0x99) goto L42ba
    42a6: r6h = hi(r7) + 0x0 +C
    42a6: r6l = lo(r7) + 0x1c
  L42a6:
    42ae: if (r4l + 0xff != 0) goto L42a6
    42b0: r6 = sync_from_v50(r6 - 2)
    42b8: sp op
  L42ba:
    42c0: if (B1 != 0x51) goto L42ce
    42c8: if (B1l <u 0x80) goto L42ce
    42ca: r6 = cmd51_bei_select({r6h:B1l})
  L42ce:
    42d6: if (w:B7 != 29188) goto L42e0
    42dc: r6 = cmd7204_auto_mode({hi(B7) - 0x72 -C:B2l})
  L42e0:
    42e8: if (w:B7 != 28450) goto L430a
    4300: r6 = send8(0xef22)
  L430a:
    4310: if (focus_aid != 0x8) goto L432e
    4314: focus_aid = 0x0
    4326: r6 = timer_b_start(0x2584)
  L432e:
    432e: P6DR.4 = 0
    4332: goto L40f4

// ==== 4336 cmd_none_a  callers: NONE
    4352: return

// ==== 4354 cmd_none_b  callers: NONE
    4370: return

// ==== 4372 cmd_none_c  callers: NONE
    438e: return

// ==== 4390 io_write  callers: 9f5c 9f76 9eb2 9ecc 9970 998a 968e 96d0 95a2 95bc 954c 949e 94d8 94f2 950c 931c 9336 849a 84b4 2472 248e 7a54 7a84 7ab4 7ae4 7b1a 7b3c 7b5e 7b80 79b4 79d6 79f8 7a1a 693e 695c 697a 6998 669e 66b6 66d8 66f2 670c 6726 6740 8cf2 8c88 2f8e 2faa 3ba8 3d22 3cbe 3cde 3cfc 3c14 3c34 3c52 3b44 3b64 3b82 88ce 87f6 86ee 8708 7e7c 7dd8 7cd8 7c34 78f2 784e 774e 76aa 75ba 75ee 74f8 7514 7542 73c4 729e 72de 731c 735a 71ca 71e4 71fe 7218 70de 408a 40a0 40ba 3fa0 3fba 3fd2 3fee 6f24 6fea 6d96 6de8 6dfe 6e14 6e3e 6c86 6cec 6bfc 6c16 68d4 5316 5336 534c 5376 5390 53a8 5178 5198 51e0 5200 5250 526a 52aa 52c6 5090 50b0 5100 511a 4f5c 4f7c 3162 3950 3970 3990 36ca 36ea 370a 3444 3464 3484 31da 310c 63d6 6292 62c0 6300 6328 6350 6378 6392 618c 61a2 4c66 4b64 23a6 22fc 2522 4766 2ad0 2a26 297c 28d2 4e7c 4e9a 4ebe 4de2 4e1a 4e38 4d74 4d0e 4a36 4a50 480c 4826 2e18 2d72 2ca4 2cd8 2712
    43a2: sp op
    43ac: L5 = P1DR & L5
    43b4: A = ((P1DR & L5) & 0x87) | 0x10
    43be: L12 = (L5 & 0x87) | 0x20
    43ca: L11 = (L5 & 0x87) | 0x30
    43d4: Al = B4l | 0x2
    43dc: if (B5l != 0) goto L43e2
    43de: goto L4462
  L43e2:
    43e6: L9 = B6l
    43f2: B6 = hi(B6)
    43f6: L8 = hi(B6)
    43fe: P3DR = Al
    4404: P1DR = L11
    4406: P1DR = L11
    440a: L10 = 0x0
  L440e:
    4414: if (L10 >=u 0x1) goto L4426
    4418: P1DR = A
    4420: L10 = L10 + 1
    4424: goto L440e
  L4426:
    442a: P1DR = L11
    442c: P1DR = L11
    4432: P3DR = L8
    4434: P1DR = L11
    4436: P1DR = L11
    443a: L10 = 0x0
  L443e:
    4444: if (L10 >=u 0x1) goto L4458
    444a: P1DR = L12
    4452: L10 = L10 + 1
    4456: goto L443e
  L4458:
    445c: P1DR = L11
    445e: P1DR = L11
    4460: goto L4472
  L4462:
    4466: L9 = B6l
    446e: L8 = B6l
  L4472:
    4476: P3DR = B4l
    447c: P1DR = L11
    447e: P1DR = L11
    4482: L10 = 0x0
  L4486:
    448c: if (L10 >=u 0x1) goto L449e
    4490: P1DR = A
    4498: L10 = L10 + 1
    449c: goto L4486
  L449e:
    44a2: P1DR = L11
    44a4: P1DR = L11
    44aa: P3DR = L9
    44ac: P1DR = L11
    44ae: P1DR = L11
    44b2: L10 = 0x0
  L44b6:
    44bc: if (L10 >=u 0x1) goto L44d0
    44c2: P1DR = L12
    44ca: L10 = L10 + 1
    44ce: goto L44b6
  L44d0:
    44d4: P1DR = L11
    44d6: P1DR = L11
    44dc: if (B5l == 0) goto L453e
    44e2: P1DR = L11
    44e4: P1DR = L11
    44ea: P3DR = B5l
    44ec: P1DR = L11
    44ee: P1DR = L11
    44f2: L10 = 0x0
  L44f6:
    44fc: if (L10 >=u 0x1) goto L450e
    4500: P1DR = A
    4508: L10 = L10 + 1
    450c: goto L44f6
  L450e:
    4512: P1DR = L11
    4514: P1DR = L11
    4518: L10 = 0x0
  L451c:
    4522: if (L10 >=u 0x1) goto L4536
    4528: P1DR = L12
    4530: L10 = L10 + 1
    4534: goto L451c
  L4536:
    453a: P1DR = L11
    453c: P1DR = L11
  L453e:
    4540: P3DR = 0xff
    4546: P1DR = L11
    4548: P1DR = L11
    454c: L10 = 0x0
  L4550:
    4556: if (L10 >=u 0x1) goto L4568
    455a: P1DR = A
    4562: L10 = L10 + 1
    4566: goto L4550
  L4568:
    456c: P1DR = L11
    456e: P1DR = L11
    4574: P1DR = P1DR | 0x3f
    457a: sp op
    4588: return

// ==== 458a unused_bus_write12  callers: NONE
    45a6: Al = P1DR & Al
    45ae: L20 = ((P1DR & Al) & 0x87) | 0x10
    45b8: L18 = (Al & 0x87) | 0x20
    45ca: P3DR = B0l | 0x2
    45cc: L19 = B0l | 0x2
    45d0: P1DR = (Al & 0x87) | 0x30
    45d2: P1DR = (Al & 0x87) | 0x30
    45d4: L17 = (Al & 0x87) | 0x30
    45da: L16 = 0x0
  L45de:
    45e4: if (L16 >=u 0x1) goto L45f6
    45e8: P1DR = L20
    45f0: L16 = L16 + 1
    45f4: goto L45de
  L45f6:
    45fa: P1DR = L17
    45fc: P1DR = L17
    4602: P3DR = B2l
    4604: P1DR = L17
    4606: P1DR = L17
    460a: L16 = 0x0
  L460e:
    4614: if (L16 >=u 0x1) goto L4628
    461a: P1DR = L18
    4622: L16 = L16 + 1
    4626: goto L460e
  L4628:
    462c: P1DR = L17
    462e: P1DR = L17
    4634: P3DR = B0l
    4636: P1DR = L17
    4638: P1DR = L17
    463c: L16 = 0x0
  L4640:
    4646: if (L16 >=u 0x1) goto L4658
    464a: P1DR = L20
    4652: L16 = L16 + 1
    4656: goto L4640
  L4658:
    465c: P1DR = L17
    465e: P1DR = L17
    4664: P3DR = B3l
    4666: P1DR = L17
    4668: P1DR = L17
    466c: L16 = 0x0
  L4670:
    4676: if (L16 >=u 0x1) goto L468a
    467c: P1DR = L18
    4684: L16 = L16 + 1
    4688: goto L4670
  L468a:
    468e: P1DR = L17
    4690: P1DR = L17
    4692: P1DR = L17
    4694: P1DR = L17
    469a: P3DR = B1l
    469c: P1DR = L17
    469e: P1DR = L17
    46a2: L16 = 0x0
  L46a6:
    46ac: if (L16 >=u 0x1) goto L46be
    46b0: P1DR = L20
    46b8: L16 = L16 + 1
    46bc: goto L46a6
  L46be:
    46c2: P1DR = L17
    46c4: P1DR = L17
    46c8: P3DR = 0xff
    46ca: P1DR = L17
    46cc: P1DR = L17
    46d0: L16 = 0x0
  L46d4:
    46da: if (L16 >=u 0x1) goto L46ec
    46de: P1DR = L20
    46e6: L16 = L16 + 1
    46ea: goto L46d4
  L46ec:
    46f0: P1DR = L17
    46f2: P1DR = L17
    46f8: P1DR = P1DR | 0x3f
    46fe: sp op
    470c: return

// ==== 470e cmd5a_ext_scan  callers: 5ed8
    4728: if (Al != 0x1) goto L4746
    472e: L20 = 0x8
    4736: if (ch_mode.bit3 == 0) goto L473e
    473c: L20 = 0xc
  L473e:
    4742: L18 = 0x5a04
  L4746:
    474a: if (Al != 0) goto L4758
    474e: L20 = 0x0
    4754: L18 = 0x5a02
  L4758:
    4766: r6 = io_write({hi(L20):0xf3}, {hi(L20):0x84}, {hi(L20):0x0}, L20)
    4774: r6 = send2(L18)
    477c: sp op
    478a: return

// ==== 478c cmd4c_shift_move  callers: NONE
    47a2: shift_dir = Al
    47a8: if (Al.bit7 != 0) goto L47f0
    47ac: if (Al.bit5 == 0) goto L47d0
    47ae: r6 = shift_step({r6h:Al})
    47bc: L16 = 0x1aa
    47c6: r6 = timer_b_start(0x4864, 0x1aa, 0xff)
    47ce: goto L47ee
  L47d0:
    47de: r6 = timer_b_start(0x4864, 0x1, 0x0)
    47ea: r6 = send2(0x4cff)
  L47ee:
    47ee: goto L4850
  L47f0:
    47fc: shift_a.w = 0x800
    4800: shift_b.w = 0x800
    480c: r6 = io_write(0x8f1, 0x845, 0x878, 0x800)
    4826: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
    483a: r6 = send4(0x8f00, shift_a.w)
    484a: r6 = send4(0x8e00, shift_b.w)
  L4850:
    4862: return

// ==== 4864 shift_step  callers: 47ae
    4876: sp op
    487e: if (mag_code <=u 0x7e) goto L4894
    4884: L12 = 0x3
    488c: L10 = 0x9
    4890: goto L4928
    4894: r6 = 0x9
  L4894:
    4896: if (r6l <=u 0x77) goto L48aa
    489c: L12 = 0x6
    48a4: L10 = 0xf
    48a8: goto L4928
    48aa: r6 = 0xf
  L48aa:
    48ac: if (r6l <=u 0x6e) goto L48c0
    48b2: L12 = 0x9
    48ba: L10 = 0x1b
    48be: goto L4928
    48c0: r6 = 0x1b
  L48c0:
    48c2: if (r6l <=u 0x66) goto L48d6
    48c8: L12 = 0x12
    48d0: L10 = 0x33
    48d4: goto L4928
    48d6: r6 = 0x33
  L48d6:
    48d8: if (r6l <=u 0x5e) goto L48ec
    48de: L12 = 0x1e
    48e6: L10 = 0x5a
    48ea: goto L4928
    48ec: r6 = 0x5a
  L48ec:
    48ee: if (r6l <=u 0x57) goto L4902
    48f4: L12 = 0x33
    48fc: L10 = 0x96
    4900: goto L4928
    4902: r6 = 0x96
  L4902:
    4904: if (r6l <=u 0x4e) goto L4918
    490a: L12 = 0x63
    4912: L10 = 0x12c
    4916: goto L4928
  L4918:
    491c: L12 = 0xc9
    4924: L10 = 0x258
  L4928:
    492c: A = shift_dir
    4932: if (A.bit4 == 0) goto L493c
    4938: L12 = L10
  L493c:
    4944: r6 = udiv16(L12)
    4952: L8 = 0x1000 - r6
    4956: L12 = r6
    495c: L6 = r6 - 1
    4960: A = A & 0xf
    4964: if (A & 0xf == 0) goto L4970
    496a: if (A == 0x2) goto L4970
    496e: if (A != 0xe) goto L4992
  L4970:
    497a: if (shift_a.w <=u L6) goto L498c
    4986: shift_a.w = shift_a.w - L12
    498a: goto L4992
  L498c:
    498e: shift_a.w = 0x0
  L4992:
    4996: if (A == 0x6) goto L49a0
    499a: if (A == 0x8) goto L49a0
    499e: if (A != 0xa) goto L49c4
  L49a0:
    49aa: if (shift_a.w >=u L8) goto L49bc
    49b6: shift_a.w = shift_a.w + L12
    49ba: goto L49c4
  L49bc:
    49c0: shift_a.w = 0xfff
  L49c4:
    49c8: if (A == 0xa) goto L49d2
    49cc: if (A == 0xc) goto L49d2
    49d0: if (A != 0xe) goto L49f4
  L49d2:
    49dc: if (shift_b.w <=u L6) goto L49ee
    49e8: shift_b.w = shift_b.w - L12
    49ec: goto L49f4
  L49ee:
    49f0: shift_b.w = 0x0
  L49f4:
    49f8: if (A == 0x2) goto L4a02
    49fc: if (A == 0x4) goto L4a02
    4a00: if (A != 0x6) goto L4a26
  L4a02:
    4a0c: if (shift_b.w >=u L8) goto L4a1e
    4a18: shift_b.w = shift_b.w + L12
    4a1c: goto L4a26
  L4a1e:
    4a22: shift_b.w = 0xfff
  L4a26:
    4a36: r6 = io_write({hi(shift_b.w):0xf1}, {hi(shift_b.w):0x45}, {hi(shift_b.w):0x78}, shift_b.w)
    4a50: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
    4a64: r6 = send4(0x8f00, shift_a.w)
    4a74: r6 = send4(0x8e00, shift_b.w)
    4a7e: sp op
    4a8e: return

// ==== 4a90 cmd0e_shift_b  callers: 6056
    4aa8: L20 = Al
    4ab6: if (w:lo(A) & 0x0 != 3584) goto L4ac0
    4abc: shift_b.w = B0
  L4ac0:
    4acc: if (w:lo(A) & 0x0 == 11776) goto L4ad2
    4ace: goto L4b54
  L4ad2:
    4ad8: if (mag_code <=u 0x77) goto L4ae2
    4ade: L18 = 0x1
  L4ae2:
    4ae8: if (mag_code <=u 0x66) goto L4af4
    4aee: L18 = 0x2
    4af2: goto L4b18
    4af4: r6 = 0x2
  L4af4:
    4af6: if (r6l <=u 0x58) goto L4b02
    4afc: L18 = 0x4
    4b00: goto L4b18
    4b02: r6 = 0x4
  L4b02:
    4b04: if (r6l <=u 0x4e) goto L4b10
    4b0a: L18 = 0x5
    4b0e: goto L4b18
  L4b10:
    4b14: L18 = 0xa
  L4b18:
    4b1a: asm: bld #7,r6l
    4b22: r6 = mul16({r6h - r6h -C:L20})
    4b2c: L18 = r6
    4b30: L16 = shift_b.w + r6
    4b34: shift_b.w = shift_b.w + r6
    4b3e: if (w:shift_b.w + r6 <=s 4095) goto L4b48
    4b44: shift_b.w = 0xfff
    4b48: r5 = shift_b.w + r6
  L4b48:
    4b4c: if (r5 >=s 0) goto L4b54
    4b50: shift_b.w = 0x0
  L4b54:
    4b64: r6 = io_write({hi(shift_b.w):0xf1}, {hi(shift_b.w):0x45}, {hi(shift_b.w):0x78}, shift_b.w)
    4b78: r6 = send4(0x8e00, shift_b.w)
    4b82: sp op
    4b90: return

// ==== 4b92 cmd0f_shift_a  callers: 6096
    4baa: L20 = Al
    4bb8: if (w:lo(A) & 0x0 != 3840) goto L4bc2
    4bbe: shift_a.w = B0
  L4bc2:
    4bce: if (w:lo(A) & 0x0 == 12032) goto L4bd4
    4bd0: goto L4c56
  L4bd4:
    4bda: if (mag_code <=u 0x77) goto L4be4
    4be0: L16 = 0x1
  L4be4:
    4bea: if (mag_code <=u 0x66) goto L4bf6
    4bf0: L16 = 0x2
    4bf4: goto L4c1a
    4bf6: r6 = 0x2
  L4bf6:
    4bf8: if (r6l <=u 0x58) goto L4c04
    4bfe: L16 = 0x4
    4c02: goto L4c1a
    4c04: r6 = 0x4
  L4c04:
    4c06: if (r6l <=u 0x4e) goto L4c12
    4c0c: L16 = 0x5
    4c10: goto L4c1a
  L4c12:
    4c16: L16 = 0xa
  L4c1a:
    4c1c: asm: bld #7,r6l
    4c24: r6 = mul16({r6h - r6h -C:L20})
    4c2e: L16 = r6
    4c32: L18 = shift_a.w + r6
    4c36: shift_a.w = shift_a.w + r6
    4c40: if (w:shift_a.w + r6 <=s 4095) goto L4c4a
    4c46: shift_a.w = 0xfff
    4c4a: r5 = shift_a.w + r6
  L4c4a:
    4c4e: if (r5 >=s 0) goto L4c56
    4c52: shift_a.w = 0x0
  L4c56:
    4c66: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
    4c7a: r6 = send4(0x8f00, shift_a.w)
    4c84: sp op
    4c92: return

// ==== 4c94 split_12bit  callers: 3ca6 3bfc 3b2c 52f8 515a 51c2 5072 4f3e 3938 36b2 342c 4e5e 4dfc
    4cac: *(B1) = Al
    4cb6: A = hi(A)
    4cbe: *(B0) = hi(A)
    4cc0: L16 = hi(A)
    4cd2: return

// ==== 4cd4 cmd1e02_h_gain  callers: NONE
    4ce8: L15 = B1l
    4cf0: L16 = B1
    4cf4: if (B1 >=u 0x4) goto L4d28
    4cfc: h_gain[B1] = L15
    4d0e: r6 = io_write(0xf1, 0x59, 0x0, L15)
    4d22: r6 = send4(0x1e82, B7)
  L4d28:
    4d38: return

// ==== 4d3a cmd1e00_h_offset  callers: NONE
    4d4e: L15 = B1l
    4d56: L16 = B1
    4d5a: if (B1 >=u 0x4) goto L4d8e
    4d62: h_offset[B1] = L15
    4d74: r6 = io_write(0xf1, 0x58, 0x0, L15)
    4d88: r6 = send4(0x1e80, B7)
  L4d8e:
    4d9e: return

// ==== 4da0 cmd40_pmt_hv  callers: 5bca
    4db6: if (Al == 0x4) goto L4dbc
    4db8: goto L4e48
  L4dbc:
    4dc2: if (signal == 0xc) goto L4dc8
    4dc6: if (signal != 0x17) goto L4dec
  L4dc8:
    4dcc: *(0xf88d).6 = 1
    4de2: r6 = io_write(0xf2, 0xa0, 0x0, dh_latch)
  L4dec:
    4dfc: r6 = split_12bit(cont_sei.w, r7 + 2, r7 + 1)
    4e1a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L15 ^ 0xff})
    4e38: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L16 ^ 0xff})
    4e44: ht_reported_on = 0x1
  L4e48:
    4e4e: if (Al != 0x2) goto L4ece
    4e5e: r6 = split_12bit(0x0, r7 + 2, r7 + 1)
    4e7c: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L15 ^ 0xff})
    4e9a: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L16 ^ 0xff})
    4ea8: *(0xf88d).6 = 0
    4ebe: r6 = io_write(0xf2, 0xa0, 0x0, dh_latch)
    4eca: ht_reported_on = 0x0
    4ece: r6l = 0x0
  L4ece:
    4ede: return

// ==== 4ee0 cmd4f_signal  callers: 6444 6462 5c00
    4ef2: sp op
    4efa: if (L3 <u 0x10) goto L4f00
    4efc: r6l = L3
    4efc: goto L5132
    4f00: r6h = 0xff
    4f00: r6l = L3
  L4f00:
    4f02: if (r6l <=u 0x1) goto L4f08
    4f04: goto L4f9c
  L4f08:
    4f0a: if (r6l != 0x1) goto L4f1c
    4f10: L12 = bri_ref.w
    4f18: A = cont_ref.w
    4f1a: goto L4f2a
  L4f1c:
    4f20: L12 = bri_sei.w
    4f28: A = cont_sei.w
  L4f2a:
    4f3e: r6 = split_12bit(A, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    4f5c: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    4f7c: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
    4f8a: A = 0x400
    4f8c: L8 = 0x0
    4f94: *(0xf88d).6 = 0
    4f98: goto L512e
    4f9c: r6 = 0xf88d
  L4f9c:
    4f9e: if (r6l != 0x2) goto L4fba
    4fa2: r6 = cmd50_shadow({r6h:0x0})
    4fa8: L8 = 0x2
    4fb0: A = cont_topo.w
    4fb6: L12 = bri_topo.w
  L4fba:
    4fc0: if (L3 != 0x3) goto L4fdc
    4fc4: r6 = cmd50_shadow({r6h:0x0})
    4fca: L8 = 0x3
    4fd2: A = cont_compo.w
    4fd8: L12 = bri_compo.w
  L4fdc:
    4fe2: if (L3 != 0x4) goto L4ffe
    4fe6: r6 = cmd50_shadow({r6h:0x1})
    4fec: L8 = 0x3
    4ff4: A = cont_shadow.w
    4ffa: L12 = bri_shadow.w
  L4ffe:
    5004: if (L3 != 0x5) goto L501c
    500a: L8 = dh_latch
    5016: r6 = send4(0x7202, 0x0)
  L501c:
    5022: if (L3 != 0x6) goto L503c
    5028: L8 = dh_latch
    5036: r6 = send4(0x7202, 0x1)
  L503c:
    5042: if (L3 <u 0x7) goto L50c0
    5046: if (L3 >=u 0xc) goto L50c0
    504a: if (L3 == 0x8) goto L50c0
    504e: L8 = 0x1
    505a: L12 = bri_option.w
    506c: A = cont_option.w
    5072: r6 = split_12bit(cont_option.w, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    5090: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    50b0: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
    50be: A = 0x400
  L50c0:
    50c6: if (L3 != 0xc) goto L5126
    50ca: L8 = 0x1
    50d2: A = 0x400
    50d8: L12 = 0x800
    50e2: if (ht_reported_on != 0x1) goto L50ec
    50e8: *(0xf88d).6 = 1
  L50ec:
    5100: r6 = io_write({hi(bri_lvse.w) ^ 0xff:0xf2}, {hi(bri_lvse.w) ^ 0xff:0xbd}, {hi(bri_lvse.w) ^ 0xff:0xc4}, {hi(bri_lvse.w) ^ 0xff:lo(bri_lvse.w) ^ 0xff})
    511a: r6 = io_write({hi(cont_lvse.w):0xf2}, {hi(cont_lvse.w):0xbc}, {hi(cont_lvse.w):0xc4}, cont_lvse.w)
    5124: goto L512e
  L5126:
    512a: *(0xf88d).6 = 0
  L512e:
    512e: goto L52d0
  L5132:
    5134: if (r6l <=u 0x17) goto L513a
    5136: goto L52d0
  L513a:
    513c: if (r6l == 0x16) goto L51a2
    5140: if (r6l == 0x14) goto L51a2
    5154: A = cont_option.w
    515a: r6 = split_12bit(cont_option.w, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    5178: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    5198: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
  L51a2:
    51a8: if (signal >=u 0x10) goto L520a
    51ba: A = 0x0
    51c2: r6 = split_12bit(0x0, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    51e0: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    5200: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xa8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
  L520a:
    5210: if (L3 != 0x17) goto L5276
    5214: L8 = 0x1
    521c: A = 0x400
    5222: L12 = 0x800
    5228: L6 = 0x5
    5232: if (ht_reported_on != 0x1) goto L523c
    5238: *(0xf88d).6 = 1
  L523c:
    5250: r6 = io_write({hi(bri_lvse.w) ^ 0xff:0xf2}, {hi(bri_lvse.w) ^ 0xff:0xbd}, {hi(bri_lvse.w) ^ 0xff:0xc4}, {hi(bri_lvse.w) ^ 0xff:lo(bri_lvse.w) ^ 0xff})
    526a: r6 = io_write({hi(cont_lvse.w):0xf2}, {hi(cont_lvse.w):0xbc}, {hi(cont_lvse.w):0xc4}, cont_lvse.w)
    5274: goto L529e
  L5276:
    5278: L8 = 0x1
    5280: L12 = bri_option.w
    5288: A = 0x400
    528e: *(0xf88d).6 = 0
    529a: L6 = (L3 & 0x7) | 0x80
  L529e:
    52aa: r6 = io_write(0xf2, 0xc8, 0x0, 0x0)
    52c6: r6 = io_write(0xf2, 0xc8, 0x0, L6)
  L52d0:
    52d6: if (L3 >=u 0x10) goto L5356
    52de: if (signal <u 0x10) goto L5356
    52f0: A = 0x0
    52f8: r6 = split_12bit(0x0, {hi(r7) + 0x0 +C:lo(r7) + 0x6}, {hi(r7) + 0x0 +C:lo(r7) + 0x5})
    5316: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb4}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L9 ^ 0xff})
    5336: r6 = io_write({0x0 ^ 0xff:0xf2}, {0x0 ^ 0xff:0xb8}, {0x0 ^ 0xff:0x0}, {0x0 ^ 0xff:L10 ^ 0xff})
    534c: r6 = io_write(0xf2, 0xc8, 0x0, 0x0)
  L5356:
    5364: dh_latch = (dh_latch & 0xfc) | L8
    5376: r6 = io_write({r6h:0xf2}, {r6h:0xa0}, {r6h:0x0}, (dh_latch & 0xfc) | L8)
    5390: r6 = io_write({hi(L12):0xf2}, {hi(L12):0xad}, {hi(L12):0xc0}, L12)
    53a8: r6 = io_write({hi(A):0xf2}, {hi(A):0xac}, {hi(A):0xc0}, A)
    53b6: signal = L3
    53c0: r6 = send2({0x0 | 0x4f:L3 | 0x80})
    53c8: sp op
    53d6: return

// ==== 53d8 port_init  callers: 40e6
    53ea: SYSCR = 0xc5
    53ee: P1DDR = 0xbf
    53f2: P2DDR = 0xff
    53f4: P3DDR = 0xff
    53f6: P4DDR = 0xff
    53f8: P6DDR = 0xff
    53fc: P8DDR = 0x80
    5400: P9DDR = 0xff
    5402: asm: orc #h80,ccr
    540c: L16 = 0x12
    541a: r6 = tmr0_init({r6h:0x12}, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    5422: sp op
    542c: {r6h:0x0} = 0x13
    543a: r6 = tmr1_init(0x13, 0x0, 0x0, 0x80, 0xf0, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    5442: sp op
    544c: 0x0 = 0x2
    5468: r6 = frt_init(0x0, 0x1, 0x0, 0x7800, 0x3c00, 0x2, 0x0, 0x0, 0x0, 0x80, 0xf0, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    5470: sp op
    5472: asm: andc #h7f,ccr
    5476: P6DR = 0xff
    547a: P1DR = 0x3f
    547e: P3DR = 0xff
    5480: P2DR = 0xff
    5484: P4DR = 0x0
    5496: return

// ==== 5498 defaults_init  callers: 40f0
    54aa: sp op
    54ae: B4 = 0x0
  L54b2:
    54b8: if (B4 >=u 0x8) goto L5504
    54c2: stig_table[0x1c * B4].w = 0x800
    54d2: mf952[0x1c * B4].w = 0x800
    54d8: r6 = rxq_read(r7)
    54e4: r6h = hi(r7) + 0x0 +C
    54e4: r6l = lo(r7) + 0x18
  L54e4:
    54ec: if (r4l + 0xff != 0) goto L54e4
    54ee: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    54f6: sp op
    54fe: B3 = B3 + 1
    5502: goto L54b2
  L5504:
    5506: B4 = 0x0
  L550a:
    5510: if (B4 >=u 0x8) goto L555c
    551a: mf954[0x1c * B4].w = 0x800
    552a: mf956[0x1c * B4].w = 0x800
    5530: r6 = rxq_read(r7, *(r6 - 2).w)
    553c: r6h = hi(r7) + 0x0 +C
    553c: r6l = lo(r7) + 0x18
  L553c:
    5544: if (r4l + 0xff != 0) goto L553c
    5546: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    554e: sp op
    5556: B3 = B3 + 1
    555a: goto L550a
  L555c:
    555e: B4 = 0x0
  L5562:
    5568: if (B4 >=u 0x8) goto L55b4
    5572: mf958[0x1c * B4].w = 0x800
    5582: mf95a[0x1c * B4].w = 0x800
    5588: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w)
    5594: r6h = hi(r7) + 0x0 +C
    5594: r6l = lo(r7) + 0x18
  L5594:
    559c: if (r4l + 0xff != 0) goto L5594
    559e: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    55a6: sp op
    55ae: B3 = B3 + 1
    55b2: goto L5562
  L55b4:
    55b6: B4 = 0x0
  L55ba:
    55c0: if (B4 >=u 0x8) goto L560c
    55ca: mf95c[0x1c * B4].w = 0x800
    55da: mf95e[0x1c * B4].w = 0x800
    55e0: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    55ec: r6h = hi(r7) + 0x0 +C
    55ec: r6l = lo(r7) + 0x18
  L55ec:
    55f4: if (r4l + 0xff != 0) goto L55ec
    55f6: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    55fe: sp op
    5606: B3 = B3 + 1
    560a: goto L55ba
  L560c:
    560e: B4 = 0x0
  L5612:
    5618: if (B4 >=u 0x8) goto L5664
    5622: mf960[0x1c * B4].w = 0x800
    5632: mf962[0x1c * B4].w = 0x800
    5638: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5644: r6h = hi(r7) + 0x0 +C
    5644: r6l = lo(r7) + 0x18
  L5644:
    564c: if (r4l + 0xff != 0) goto L5644
    564e: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5656: sp op
    565e: B3 = B3 + 1
    5662: goto L5612
  L5664:
    5666: B4 = 0x0
  L566a:
    5670: if (B4 >=u 0x8) goto L56bc
    567a: mf964[0x1c * B4].w = 0x800
    568a: mf966[0x1c * B4].w = 0x800
    5690: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    569c: r6h = hi(r7) + 0x0 +C
    569c: r6l = lo(r7) + 0x18
  L569c:
    56a4: if (r4l + 0xff != 0) goto L569c
    56a6: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    56ae: sp op
    56b6: B3 = B3 + 1
    56ba: goto L566a
  L56bc:
    56be: B4 = 0x0
  L56c2:
    56c8: if (B4 >=u 0x8) goto L5714
    56d2: mf968[0x1c * B4].w = 0x800
    56e2: mf96a[0x1c * B4].w = 0x800
    56e8: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    56f4: r6h = hi(r7) + 0x0 +C
    56f4: r6l = lo(r7) + 0x18
  L56f4:
    56fc: if (r4l + 0xff != 0) goto L56f4
    56fe: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5706: sp op
    570e: B3 = B3 + 1
    5712: goto L56c2
  L5714:
    5716: B4 = 0x0
  L571a:
    5720: if (B4 >=u 0x3) goto L5768
    5728: afc_table[0x6 * B4] = 0x80
    5736: mfa31[0x6 * B4] = 0x80
    573c: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5748: r6h = hi(r7) + 0x0 +C
    5748: r6l = lo(r7) + 0x18
  L5748:
    5750: if (r4l + 0xff != 0) goto L5748
    5752: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    575a: sp op
    5762: B3 = B3 + 1
    5766: goto L571a
  L5768:
    576a: B4 = 0x0
  L576e:
    5774: if (B4 >=u 0x3) goto L57bc
    577c: mfa32[0x6 * B4] = 0x80
    578a: mfa33[0x6 * B4] = 0x80
    5790: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    579c: r6h = hi(r7) + 0x0 +C
    579c: r6l = lo(r7) + 0x18
  L579c:
    57a4: if (r4l + 0xff != 0) goto L579c
    57a6: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    57ae: sp op
    57b6: B3 = B3 + 1
    57ba: goto L576e
  L57bc:
    57be: B4 = 0x0
  L57c2:
    57c8: if (B4 >=u 0x3) goto L5810
    57d0: mfa34[0x6 * B4] = 0x80
    57de: mfa35[0x6 * B4] = 0x80
    57e4: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    57f0: r6h = hi(r7) + 0x0 +C
    57f0: r6l = lo(r7) + 0x18
  L57f0:
    57f8: if (r4l + 0xff != 0) goto L57f0
    57fa: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5802: sp op
    580a: B3 = B3 + 1
    580e: goto L57c2
  L5810:
    5812: B4 = 0x0
  L5816:
    581c: if (B4 >=u 0x4) goto L5858
    5822: h_offset[B4] = 0x80
    5826: v_offset[B4] = 0x80
    582c: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5838: r6h = hi(r7) + 0x0 +C
    5838: r6l = lo(r7) + 0x18
  L5838:
    5840: if (r4l + 0xff != 0) goto L5838
    5842: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    584a: sp op
    5852: B3 = B3 + 1
    5856: goto L5816
  L5858:
    585a: B4 = 0x0
  L585e:
    5864: if (B4 >=u 0x4) goto L58a0
    586a: h_gain[B4] = 0x80
    586e: v_gain[B4] = 0x80
    5874: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5880: r6h = hi(r7) + 0x0 +C
    5880: r6l = lo(r7) + 0x18
  L5880:
    5888: if (r4l + 0xff != 0) goto L5880
    588a: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5892: sp op
    589a: B3 = B3 + 1
    589e: goto L585e
  L58a0:
    58a2: B4 = 0x0
  L58a6:
    58ac: if (B4 >=u 0x6) goto L5904
    58b2: r6l = B4
    58b2: r6h = 0x0
    58b2: r5l = 0x3
  L58b2:
    58b6: if (r5l - 1 != 0) goto L58b2
    58bc: h_pos[r6 + r6].w = 0x800
    58c8: r6h = 0x0
    58c8: r6l = B4
    58c8: r5l = 0x3
  L58c8:
    58cc: if (r5l - 1 != 0) goto L58c8
    58d2: v_pos[r6 + r6].w = 0x800
    58d8: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    58e4: r6h = hi(r7) + 0x0 +C
    58e4: r6l = lo(r7) + 0x18
  L58e4:
    58ec: if (r4l + 0xff != 0) goto L58e4
    58ee: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    58f6: sp op
    58fe: B3 = B3 + 1
    5902: goto L58a6
  L5904:
    5906: B4 = 0x0
  L590a:
    5910: if (B4 >=u 0x6) goto L5968
    5916: r6l = B4
    5916: r6h = 0x0
    5916: r5l = 0x3
  L5916:
    591a: if (r5l - 1 != 0) goto L5916
    5920: mf892[r6 + r6].w = 0x800
    592c: r6h = 0x0
    592c: r6l = B4
    592c: r5l = 0x3
  L592c:
    5930: if (r5l - 1 != 0) goto L592c
    5936: mf8f2[r6 + r6].w = 0x800
    593c: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5948: r6h = hi(r7) + 0x0 +C
    5948: r6l = lo(r7) + 0x18
  L5948:
    5950: if (r4l + 0xff != 0) goto L5948
    5952: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    595a: sp op
    5962: B3 = B3 + 1
    5966: goto L590a
  L5968:
    596a: B4 = 0x0
  L596e:
    5974: if (B4 >=u 0x6) goto L59cc
    597a: r6l = B4
    597a: r6h = 0x0
    597a: r5l = 0x3
  L597a:
    597e: if (r5l - 1 != 0) goto L597a
    5984: mf894[r6 + r6].w = 0x800
    5990: r6h = 0x0
    5990: r6l = B4
    5990: r5l = 0x3
  L5990:
    5994: if (r5l - 1 != 0) goto L5990
    599a: mf8f4[r6 + r6].w = 0x800
    59a0: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    59ac: r6h = hi(r7) + 0x0 +C
    59ac: r6l = lo(r7) + 0x18
  L59ac:
    59b4: if (r4l + 0xff != 0) goto L59ac
    59b6: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    59be: sp op
    59c6: B3 = B3 + 1
    59ca: goto L596e
  L59cc:
    59ce: B4 = 0x0
  L59d2:
    59d8: if (B4 >=u 0x6) goto L5a30
    59de: r6l = B4
    59de: r6h = 0x0
    59de: r5l = 0x3
  L59de:
    59e2: if (r5l - 1 != 0) goto L59de
    59e8: mf896[r6 + r6].w = 0x800
    59f4: r6h = 0x0
    59f4: r6l = B4
    59f4: r5l = 0x3
  L59f4:
    59f8: if (r5l - 1 != 0) goto L59f4
    59fe: mf8f6[r6 + r6].w = 0x800
    5a04: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5a10: r6h = hi(r7) + 0x0 +C
    5a10: r6l = lo(r7) + 0x18
  L5a10:
    5a18: if (r4l + 0xff != 0) goto L5a10
    5a1a: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5a22: sp op
    5a2a: B3 = B3 + 1
    5a2e: goto L59d2
  L5a30:
    5a32: B4 = 0x0
  L5a36:
    5a3c: if (B4 >=u 0x6) goto L5a94
    5a42: r6l = B4
    5a42: r6h = 0x0
    5a42: r5l = 0x3
  L5a42:
    5a46: if (r5l - 1 != 0) goto L5a42
    5a4c: h_size[r6 + r6].w = 0x800
    5a58: r6h = 0x0
    5a58: r6l = B4
    5a58: r5l = 0x3
  L5a58:
    5a5c: if (r5l - 1 != 0) goto L5a58
    5a62: v_size[r6 + r6].w = 0x800
    5a68: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5a74: r6h = hi(r7) + 0x0 +C
    5a74: r6l = lo(r7) + 0x18
  L5a74:
    5a7c: if (r4l + 0xff != 0) goto L5a74
    5a7e: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5a86: sp op
    5a8e: B3 = B3 + 1
    5a92: goto L5a36
  L5a94:
    5a96: B4 = 0x0
  L5a9a:
    5aa0: if (B4 >=u 0x6) goto L5af8
    5aa6: r6l = B4
    5aa6: r6h = 0x0
    5aa6: r5l = 0x3
  L5aa6:
    5aaa: if (r5l - 1 != 0) goto L5aa6
    5ab0: mf8c2[r6 + r6].w = 0x800
    5abc: r6h = 0x0
    5abc: r6l = B4
    5abc: r5l = 0x3
  L5abc:
    5ac0: if (r5l - 1 != 0) goto L5abc
    5ac6: mf922[r6 + r6].w = 0x800
    5acc: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5ad8: r6h = hi(r7) + 0x0 +C
    5ad8: r6l = lo(r7) + 0x18
  L5ad8:
    5ae0: if (r4l + 0xff != 0) goto L5ad8
    5ae2: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5aea: sp op
    5af2: B3 = B3 + 1
    5af6: goto L5a9a
  L5af8:
    5afa: B4 = 0x0
  L5afe:
    5b04: if (B4 >=u 0x6) goto L5b5c
    5b0a: r6l = B4
    5b0a: r6h = 0x0
    5b0a: r5l = 0x3
  L5b0a:
    5b0e: if (r5l - 1 != 0) goto L5b0a
    5b14: mf8c4[r6 + r6].w = 0x800
    5b20: r6h = 0x0
    5b20: r6l = B4
    5b20: r5l = 0x3
  L5b20:
    5b24: if (r5l - 1 != 0) goto L5b20
    5b2a: mf924[r6 + r6].w = 0x800
    5b30: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5b3c: r6h = hi(r7) + 0x0 +C
    5b3c: r6l = lo(r7) + 0x18
  L5b3c:
    5b44: if (r4l + 0xff != 0) goto L5b3c
    5b46: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5b4e: sp op
    5b56: B3 = B3 + 1
    5b5a: goto L5afe
  L5b5c:
    5b5e: B4 = 0x0
  L5b62:
    5b68: if (B4 >=u 0x6) goto L5bc0
    5b6e: r6l = B4
    5b6e: r6h = 0x0
    5b6e: r5l = 0x3
  L5b6e:
    5b72: if (r5l - 1 != 0) goto L5b6e
    5b78: mf8c6[r6 + r6].w = 0x800
    5b84: r6h = 0x0
    5b84: r6l = B4
    5b84: r5l = 0x3
  L5b84:
    5b88: if (r5l - 1 != 0) goto L5b84
    5b8e: mf926[r6 + r6].w = 0x800
    5b94: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5ba0: r6h = hi(r7) + 0x0 +C
    5ba0: r6l = lo(r7) + 0x18
  L5ba0:
    5ba8: if (r4l + 0xff != 0) goto L5ba0
    5baa: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5bb2: sp op
    5bba: B3 = B3 + 1
    5bbe: goto L5b62
  L5bc0:
    5bc2: blanked = 0x0
    5bc6: blank_lock = 0x0
    5bca: r6 = cmd40_pmt_hv({r6h:0x0}, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
  L5bce:
    5bce: r6 = rxq_empty(r6, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5bd2: B5l = r6l
    5bd8: if (r6l == 0xff) goto L5bfe
    5bdc: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5be8: r6h = hi(r7) + 0x0 +C
    5be8: r6l = lo(r7) + 0x18
  L5be8:
    5bf0: if (r4l + 0xff != 0) goto L5be8
    5bf2: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5bfa: sp op
    5bfc: goto L5bce
  L5bfe:
    5c00: r6 = cmd4f_signal({r6h:0x0}, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
  L5c04:
    5c04: r6 = rxq_empty(r6, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5c08: B5l = r6l
    5c0e: if (r6l == 0xff) goto L5c34
    5c12: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5c1e: r6h = hi(r7) + 0x0 +C
    5c1e: r6l = lo(r7) + 0x18
  L5c1e:
    5c26: if (r4l + 0xff != 0) goto L5c1e
    5c28: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5c30: sp op
    5c32: goto L5c04
  L5c34:
    5c3e: r6 = cmd05_shift_x(0x580, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80)
  L5c44:
    5c44: r6 = rxq_empty(r6)
    5c48: B5l = r6l
    5c4e: if (r6l == 0xff) goto L5c74
    5c52: r6 = rxq_read(r7)
    5c5e: r6h = hi(r7) + 0x0 +C
    5c5e: r6l = lo(r7) + 0x18
  L5c5e:
    5c66: if (r4l + 0xff != 0) goto L5c5e
    5c68: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5c70: sp op
    5c72: goto L5c44
  L5c74:
    5c7e: r6 = cmd07_shift_y(0x780, 0x80, 0x80)
  L5c84:
    5c84: r6 = rxq_empty(r6)
    5c88: B5l = r6l
    5c8e: if (r6l == 0xff) goto L5cb4
    5c92: r6 = rxq_read(r7)
    5c9e: r6h = hi(r7) + 0x0 +C
    5c9e: r6l = lo(r7) + 0x18
  L5c9e:
    5ca6: if (r4l + 0xff != 0) goto L5c9e
    5ca8: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5cb0: sp op
    5cb2: goto L5c84
  L5cb4:
    5cbe: r6 = cmd04_tilt_x(0x480, 0x80, 0x80)
  L5cc4:
    5cc4: r6 = rxq_empty(r6)
    5cc8: B5l = r6l
    5cce: if (r6l == 0xff) goto L5cf4
    5cd2: r6 = rxq_read(r7)
    5cde: r6h = hi(r7) + 0x0 +C
    5cde: r6l = lo(r7) + 0x18
  L5cde:
    5ce6: if (r4l + 0xff != 0) goto L5cde
    5ce8: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5cf0: sp op
    5cf2: goto L5cc4
  L5cf4:
    5cfe: r6 = cmd06_tilt_y(0x680, 0x80, 0x80)
  L5d04:
    5d04: r6 = rxq_empty(r6)
    5d08: B5l = r6l
    5d0e: if (r6l == 0xff) goto L5d34
    5d12: r6 = rxq_read(r7)
    5d1e: r6h = hi(r7) + 0x0 +C
    5d1e: r6l = lo(r7) + 0x18
  L5d1e:
    5d26: if (r4l + 0xff != 0) goto L5d1e
    5d28: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5d30: sp op
    5d32: goto L5d04
  L5d34:
    5d3a: r6 = cmd08_cl1(0x800, 0x800, 0x800)
  L5d40:
    5d40: r6 = rxq_empty(r6)
    5d44: B5l = r6l
    5d4a: if (r6l == 0xff) goto L5d70
    5d4e: r6 = rxq_read(r7)
    5d5a: r6h = hi(r7) + 0x0 +C
    5d5a: r6l = lo(r7) + 0x18
  L5d5a:
    5d62: if (r4l + 0xff != 0) goto L5d5a
    5d64: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5d6c: sp op
    5d6e: goto L5d40
  L5d70:
    5d7a: r6 = cmd09_ol(0x900, 0x97e, 0x97e)
  L5d80:
    5d80: r6 = rxq_empty(r6)
    5d84: B5l = r6l
    5d8a: if (r6l == 0xff) goto L5db0
    5d8e: r6 = rxq_read(r7)
    5d9a: r6h = hi(r7) + 0x0 +C
    5d9a: r6l = lo(r7) + 0x18
  L5d9a:
    5da2: if (r4l + 0xff != 0) goto L5d9a
    5da4: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5dac: sp op
    5dae: goto L5d80
  L5db0:
    5dba: r6 = cmd09_ol(0x901, 0x800, 0x800)
  L5dc0:
    5dc0: r6 = rxq_empty(r6)
    5dc4: B5l = r6l
    5dca: if (r6l == 0xff) goto L5df0
    5dce: r6 = rxq_read(r7)
    5dda: r6h = hi(r7) + 0x0 +C
    5dda: r6l = lo(r7) + 0x18
  L5dda:
    5de2: if (r4l + 0xff != 0) goto L5dda
    5de4: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5dec: sp op
    5dee: goto L5dc0
  L5df0:
    5df4: r6 = cmd00_kv(0x0, 0x0, 0x0)
  L5dfa:
    5dfa: r6 = rxq_empty(r6)
    5dfe: B5l = r6l
    5e04: if (r6l == 0xff) goto L5e2a
    5e08: r6 = rxq_read(r7)
    5e14: r6h = hi(r7) + 0x0 +C
    5e14: r6l = lo(r7) + 0x18
  L5e14:
    5e1c: if (r4l + 0xff != 0) goto L5e14
    5e1e: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5e26: sp op
    5e28: goto L5dfa
  L5e2a:
    5e2c: ch_mode = 0x0
  L5e30:
    5e30: r6 = rxq_empty(r6, *(r6 - 2).w)
    5e34: B5l = r6l
    5e3a: if (r6l == 0xff) goto L5e60
    5e3e: r6 = rxq_read(r7, *(r6 - 2).w)
    5e4a: r6h = hi(r7) + 0x0 +C
    5e4a: r6l = lo(r7) + 0x18
  L5e4a:
    5e52: if (r4l + 0xff != 0) goto L5e4a
    5e54: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    5e5c: sp op
    5e5e: goto L5e30
  L5e60:
    5e62: r6 = cmd4b_scan_mode({r6h:0x1}, *(r6 - 2).w, *(r6 - 2).w)
  L5e66:
    5e66: r6 = rxq_empty(r6, *(r6 - 2).w, *(r6 - 2).w)
    5e6a: B5l = r6l
    5e70: if (r6l == 0xff) goto L5e96
    5e74: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w)
    5e80: r6h = hi(r7) + 0x0 +C
    5e80: r6l = lo(r7) + 0x18
  L5e80:
    5e88: if (r4l + 0xff != 0) goto L5e80
    5e8a: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    5e92: sp op
    5e94: goto L5e66
  L5e96:
    5ea0: r6 = cmd0d_magnification(0xd09, 0x9, 0x9, 0x9, 0x9)
  L5ea6:
    5ea6: r6 = rxq_empty(r6)
    5eaa: B5l = r6l
    5eb0: if (r6l == 0xff) goto L5ed6
    5eb4: r6 = rxq_read(r7)
    5ec0: r6h = hi(r7) + 0x0 +C
    5ec0: r6l = lo(r7) + 0x18
  L5ec0:
    5ec8: if (r4l + 0xff != 0) goto L5ec0
    5eca: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5ed2: sp op
    5ed4: goto L5ea6
  L5ed6:
    5ed8: r6 = cmd5a_ext_scan({r6h:0x0}, *(r6 - 2).w)
  L5edc:
    5edc: r6 = rxq_empty(r6, *(r6 - 2).w)
    5ee0: B5l = r6l
    5ee6: if (r6l == 0xff) goto L5f0c
    5eea: r6 = rxq_read(r7, *(r6 - 2).w)
    5ef6: r6h = hi(r7) + 0x0 +C
    5ef6: r6l = lo(r7) + 0x18
  L5ef6:
    5efe: if (r4l + 0xff != 0) goto L5ef6
    5f00: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    5f08: sp op
    5f0a: goto L5edc
  L5f0c:
    5f16: r6 = cmd0a_stig_x(0xa00, 0x800, 0x800, 0x800)
  L5f1c:
    5f1c: r6 = rxq_empty(r6)
    5f20: B5l = r6l
    5f26: if (r6l == 0xff) goto L5f4c
    5f2a: r6 = rxq_read(r7)
    5f36: r6h = hi(r7) + 0x0 +C
    5f36: r6l = lo(r7) + 0x18
  L5f36:
    5f3e: if (r4l + 0xff != 0) goto L5f36
    5f40: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5f48: sp op
    5f4a: goto L5f1c
  L5f4c:
    5f56: r6 = cmd0b_stig_y(0xb00, 0x800, 0x800)
  L5f5c:
    5f5c: r6 = rxq_empty(r6)
    5f60: B5l = r6l
    5f66: if (r6l == 0xff) goto L5f8c
    5f6a: r6 = rxq_read(r7)
    5f76: r6h = hi(r7) + 0x0 +C
    5f76: r6l = lo(r7) + 0x18
  L5f76:
    5f7e: if (r4l + 0xff != 0) goto L5f76
    5f80: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5f88: sp op
    5f8a: goto L5f5c
  L5f8c:
    5f96: r6 = cmd10_afc(0x1000, 0x800, 0x800)
  L5f9c:
    5f9c: r6 = rxq_empty(r6)
    5fa0: B5l = r6l
    5fa6: if (r6l == 0xff) goto L5fcc
    5faa: r6 = rxq_read(r7)
    5fb6: r6h = hi(r7) + 0x0 +C
    5fb6: r6l = lo(r7) + 0x18
  L5fb6:
    5fbe: if (r4l + 0xff != 0) goto L5fb6
    5fc0: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    5fc8: sp op
    5fca: goto L5f9c
  L5fcc:
    5fd6: r6 = cmd11_afc_align_b(0x1180, 0x80, 0x80)
  L5fdc:
    5fdc: r6 = rxq_empty(r6)
    5fe0: B5l = r6l
    5fe6: if (r6l == 0xff) goto L600c
    5fea: r6 = rxq_read(r7)
    5ff6: r6h = hi(r7) + 0x0 +C
    5ff6: r6l = lo(r7) + 0x18
  L5ff6:
    5ffe: if (r4l + 0xff != 0) goto L5ff6
    6000: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    6008: sp op
    600a: goto L5fdc
  L600c:
    6016: r6 = cmd12_afc_align_a(0x1280, 0x80, 0x80)
  L601c:
    601c: r6 = rxq_empty(r6)
    6020: B5l = r6l
    6026: if (r6l == 0xff) goto L604c
    602a: r6 = rxq_read(r7)
    6036: r6h = hi(r7) + 0x0 +C
    6036: r6l = lo(r7) + 0x18
  L6036:
    603e: if (r4l + 0xff != 0) goto L6036
    6040: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    6048: sp op
    604a: goto L601c
  L604c:
    6056: r6 = cmd0e_shift_b(0xe80, 0x800, 0x800)
  L605c:
    605c: r6 = rxq_empty(r6)
    6060: B5l = r6l
    6066: if (r6l == 0xff) goto L608c
    606a: r6 = rxq_read(r7)
    6076: r6h = hi(r7) + 0x0 +C
    6076: r6l = lo(r7) + 0x18
  L6076:
    607e: if (r4l + 0xff != 0) goto L6076
    6080: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    6088: sp op
    608a: goto L605c
  L608c:
    6096: r6 = cmd0f_shift_a(0xf80, 0x800, 0x800)
  L609c:
    609c: r6 = rxq_empty(r6)
    60a0: B5l = r6l
    60a6: if (r6l == 0xff) goto L60cc
    60aa: r6 = rxq_read(r7)
    60b6: r6h = hi(r7) + 0x0 +C
    60b6: r6l = lo(r7) + 0x18
  L60b6:
    60be: if (r4l + 0xff != 0) goto L60b6
    60c0: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    60c8: sp op
    60ca: goto L609c
  L60cc:
    60ce: r6 = cmd4a_dfu({r6h:0x0}, *(r6 - 2).w)
  L60d2:
    60d2: r6 = rxq_empty(r6, *(r6 - 2).w)
    60d6: B5l = r6l
    60dc: if (r6l == 0xff) goto L6102
    60e0: r6 = rxq_read(r7, *(r6 - 2).w)
    60ec: r6h = hi(r7) + 0x0 +C
    60ec: r6l = lo(r7) + 0x18
  L60ec:
    60f4: if (r4l + 0xff != 0) goto L60ec
    60f6: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    60fe: sp op
    6100: goto L60d2
  L6102:
    6104: r6 = cmd49_wobbler({r6h:0x0}, *(r6 - 2).w, *(r6 - 2).w)
  L6108:
    6108: r6 = rxq_empty(r6, *(r6 - 2).w, *(r6 - 2).w)
    610c: B5l = r6l
    6112: if (r6l == 0xff) goto L6138
    6116: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w)
    6122: r6h = hi(r7) + 0x0 +C
    6122: r6l = lo(r7) + 0x18
  L6122:
    612a: if (r4l + 0xff != 0) goto L6122
    612c: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    6134: sp op
    6136: goto L6108
  L6138:
    613a: r6 = cmd50_shadow({r6h:0x0}, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
  L613e:
    613e: r6 = rxq_empty(r6, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    6142: B5l = r6l
    6148: if (r6l == 0xff) goto L616e
    614c: r6 = rxq_read(r7, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    6158: r6h = hi(r7) + 0x0 +C
    6158: r6l = lo(r7) + 0x18
  L6158:
    6160: if (r4l + 0xff != 0) goto L6158
    6162: r6 = cal_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w, *(r6 - 2).w)
    616a: sp op
    616c: goto L613e
  L616e:
    616e: P4DR.0 = 0
    6174: auto_variant = 0x0
    617c: scan_mode_saved = scan_mode
    618c: r6 = io_write(0xf2, 0xc8, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0)
    61a2: r6 = io_write(0xf0, 0x14, 0x0, 0x0)
    61ae: B5 = 0xff
  L61b2:
    61b6: if (B5 == 0) goto L6212
    61bc: r6 = send2(0x772f)
    61c0: B5 = r6l
  L61c4:
    61c4: r6 = rxq_empty(r6)
    61c8: B5l = r6l
    61ce: if (r6l == 0xff) goto L6210
    61d2: r6 = rxq_read(r7)
    61de: r6h = hi(r7) + 0x0 +C
    61de: r6l = lo(r7) + 0x18
  L61de:
    61e6: if (r4l + 0xff != 0) goto L61de
    61e8: r6 = cal_during_start(r6 - 2, *(r6 - 2).w)
    61f0: sp op
    61fa: r6h = hi(r7) + 0x0 +C
    61fa: r6l = lo(r7) + 0x18
  L61fa:
    6202: if (r4l + 0xff != 0) goto L61fa
    6204: r6 = sync_during_start(r6 - 2, *(r6 - 2).w, *(r6 - 2).w)
    620c: sp op
    620e: goto L61c4
  L6210:
    6210: goto L61b2
  L6212:
    6216: sp op
    6226: return

// ==== 6228 cmd59_auto_scan  callers: NONE
    6240: if (Al == 0x1) goto L6246
    6242: goto L63a4
  L6246:
    624a: if (auto_variant != 0) goto L625c
    624e: L17 = 0x9
    6254: L18 = 0x4
    6258: L16 = 0x2
  L625c:
    6262: if (auto_variant != 0x1) goto L6274
    6266: L17 = 0x2
    626c: L18 = 0x8
    6270: L16 = 0x3
  L6274:
    6280: dh_latch = (dh_latch & 0xf3) | L18
    6292: r6 = io_write({r6h:0xf2}, {r6h:0xa0}, {r6h:0x0}, (dh_latch & 0xf3) | L18)
    62a2: if (mains60 != 0x1) goto L62ae
    62aa: L17 = bset(L17,#4)
  L62ae:
    62c0: r6 = io_write(0xf3, 0x80, 0x0, L17)
    62ce: scan_mode_saved = scan_mode
    62d6: scan_mode = L16
    62da: r6 = apply_magnification({r6h:L16})
    62de: r6 = apply_scan_offsets(r6)
    62ea: r6l = L16
    62ea: r6h = 0x0
    62ea: r5l = 0x3
  L62ea:
    62ee: if (r5l - 1 != 0) goto L62ea
    6300: r6 = io_write({hi(mf892[r6 + r6].w):0xf3}, {hi(mf892[r6 + r6].w):0x8d}, {hi(mf892[r6 + r6].w):0xac}, mf892[r6 + r6].w)
    6312: r6l = L16
    6312: r6h = 0x0
    6312: r5l = 0x3
  L6312:
    6316: if (r5l - 1 != 0) goto L6312
    6328: r6 = io_write({hi(mf8c2[r6 + r6].w):0xf3}, {hi(mf8c2[r6 + r6].w):0x8c}, {hi(mf8c2[r6 + r6].w):0xac}, mf8c2[r6 + r6].w)
    633a: r6l = L16
    633a: r6h = 0x0
    633a: r5l = 0x3
  L633a:
    633e: if (r5l - 1 != 0) goto L633a
    6350: r6 = io_write({hi(mf8f2[r6 + r6].w):0xf3}, {hi(mf8f2[r6 + r6].w):0x91}, {hi(mf8f2[r6 + r6].w):0xb0}, mf8f2[r6 + r6].w)
    6362: r6l = L16
    6362: r6h = 0x0
    6362: r5l = 0x3
  L6362:
    6366: if (r5l - 1 != 0) goto L6362
    6378: r6 = io_write({hi(mf922[r6 + r6].w):0xf3}, {hi(mf922[r6 + r6].w):0x90}, {hi(mf922[r6 + r6].w):0xb0}, mf922[r6 + r6].w)
    6392: r6 = io_write(0xf3, 0x84, 0x0, 0xc)
    63a0: *(0xf7b7).3 = 1
  L63a4:
    63aa: if (Al != 0x2) goto L63e0
    63b2: if (ch_mode.bit3 == 0) goto L63ca
    63b8: L16 = scan_mode_saved
    63bc: r6 = cmd4b_scan_mode({r6h:scan_mode_saved})
    63c4: *(0xf7b7).3 = 0
    63c8: r6 = 0xf7b7
    63c8: goto L63e0
  L63ca:
    63d6: r6 = io_write(0xf3, 0x84, 0x0, 0x0)
  L63e0:
    63f2: return

// ==== 63f4 cmd7204_auto_mode  callers: 42dc
    6406: if (Al != 0) goto L640e
    640a: auto_variant = 0x0
  L640e:
    6414: if (Al != 0x1) goto L641c
    6418: auto_variant = 0x1
    641c: r6l = 0x1
  L641c:
    642a: return

// ==== 642c unused_signal3_with_cl1  callers: NONE
    6440: if (Al != 0x4) goto L6458
    6444: r6 = cmd4f_signal({r6h:0x3})
    6452: r6 = cmd08_cl1(0x800, 0xb81)
  L6458:
    645e: if (Al != 0x2) goto L6466
    6462: r6 = cmd4f_signal({r6h:0x0})
  L6466:
    6474: return

// ==== 6476 apply_magnification  callers: 8dec 8a16 89ac 7554 67da 62da 2530
    6488: sp op
    648c: L12 = 0x0
    6498: if (w:wd.w >=u 450) goto L64a0
    649c: L12 = 0x5
  L64a0:
    64a8: if (w:wd.w >=u 300) goto L64b0
    64ac: L12 = 0x9
  L64b0:
    64b8: if (w:wd.w >=u 180) goto L64c0
    64bc: L12 = 0xe
  L64c0:
    64c8: if (w:wd.w >=u 110) goto L64d0
    64cc: L12 = 0x12
  L64d0:
    64da: if (mag_code >=u L12) goto L64ec
    64de: mag_code = L12
    64e8: r6 = send2({0x0 | 0x8d:L12})
  L64ec:
    64fa: L12 = mag_code
    6508: L12 = ma11c[mag_code & 0x1f]
    650c: A = rotl(rotl(rotl(mag_code))) & 0x7
    650e: Al = rotl(rotl(rotl(mag_code))) & 0x7
    6514: L4 = 0x0
  L6518:
    651c: if (L4 == 0) goto L6522
    651e: goto L65bc
  L6522:
    652e: r6 = udiv16(0xd800)
    6532: L10 = r6
    653e: if (Al >=u A) goto L6550
    6548: r6 = udiv16(L10)
    654c: L10 = r6
  L6550:
    6558: if (Al <=u A) goto L656a
    6562: r6 = mul16(L10)
    6566: L10 = r6
  L656a:
    656e: if (A != 0x4) goto L6580
    6578: r6 = udiv16(L10)
    657c: L10 = r6
  L6580:
    6588: if (w:L10 >=u 409) goto L65a8
    6590: if (Al >=u 0x3) goto L659a
    6594: Al = Al + 1
    6598: goto L65a6
  L659a:
    659c: Al = 0x3
    65a2: L4 = 0x1
  L65a6:
    65a6: goto L65b8
  L65a8:
    65b0: if (w:L10 >=u 4095) goto L65b8
    65b4: L4 = 0x1
  L65b8:
    65b8: goto L6518
  L65bc:
    65d0: r6 = mul32(ma1aa[kv + kv].w)
    65da: r6 = udiv32(r6)
    65e0: L6 = r6
    65e8: r6 = ulong_to_float(r6)
    65f4: r6 = float_mul(r6)
    65f8: r6 = float_to_long(r6)
    65fc: L8 = r6
    6604: if (w:r6l <=u 4095) goto L6620
    660c: Al = Al - 1
    6618: r6 = udiv16(L8)
    661c: L8 = r6
  L6620:
    6628: if (w:L8 >=u 192) goto L6648
    6630: if (Al >=u 0x3) goto L6648
    6634: Al = Al + 1
    6640: r6 = mul16(L8)
    6644: L8 = r6
  L6648:
    6654: r6 = mul32(L10)
    6660: if (w:w:w:r6l <=u 1755) goto L667c
    6668: Al = Al - 1
    6674: r6 = udiv16(L10)
    6678: L10 = r6
  L667c:
    6688: Al = (Al + 0x1) & 0x3
    668e: if (range == (Al + 0x1) & 0x3) goto L66c0
    669e: r6 = io_write(0xf1, 0x40, 0x60, 0x0)
    66b6: r6 = io_write(0xf1, 0x41, 0x60, 0x0)
  L66c0:
    66c6: range = Al
    66d8: r6 = io_write({r6h:0xf1}, {r6h:0x50}, {r6h:0x0}, Al)
    66f2: r6 = io_write({hi(L10):0xf1}, {hi(L10):0x40}, {hi(L10):0x60}, L10)
    670c: r6 = io_write({hi(L10):0xf1}, {hi(L10):0x41}, {hi(L10):0x60}, L10)
    6726: r6 = io_write({hi(L8):0xf3}, {hi(L8):0x94}, {hi(L8):0xa0}, L8)
    6740: r6 = io_write({hi(L8):0xf3}, {hi(L8):0x95}, {hi(L8):0xa0}, L8)
    674e: sp op
    675e: return

// ==== 6760 cmd0d_magnification  callers: 5ea0
    6772: sp op
    6780: if (w:lo(L2) & 0x0 != 3328) goto L6794
    6786: mag_code = L1
    678c: if (L1 <=u 0x87) goto L6794
    6790: mag_code = 0x87
  L6794:
    67a0: if (w:lo(L2) & 0x0 != 11520) goto L67da
    67a8: A = L1
    67aa: asm: bld #7,r5l
    67b6: L12 = {(r5h - r5h -C) + 0x0 +C:L1 + mag_code}
    67bc: if ({(r5h - r5h -C) + 0x0 +C:L1 + mag_code} >=s 0) goto L67c4
    67c0: L12 = 0x0
  L67c4:
    67cc: if (w:L12 <=s 135) goto L67d6
    67d2: L12 = 0x87
    67d6: r6 = 0x87
  L67d6:
    67d6: mag_code = r6l
  L67da:
    67da: r6 = apply_magnification(r6)
    67de: r6 = apply_scan_offsets(r6)
    67e2: r6 = apply_raster(r6)
    67ec: if (focus_aid != 0x1) goto L6804
    67fe: r6 = cmd0c_dfu_amount({0x0 | 0xc:dfu_amount}, dfu_amount)
  L6804:
    680a: if (focus_aid == 0x2) goto L6810
    680c: goto L68de
  L6810:
    681c: L10 = ma13c[kv + kv].w
    6826: if (mag_code >u 0x4e) goto L682c
    6828: goto L68c4
    682c: r6h = hi(kv + kv)
    682c: r6l = mag_code
  L682c:
    6846: L8 = rotl(rotl(rotl(r6l))) & 0x7
    684c: L7 = ma11c[r6l & 0x1f]
    6856: r6 = mul32(L10)
    6862: r6 = udiv32(r6)
    6866: L10 = r6
    6870: L8 = L8 + 0xfe
    6878: L4 = 0x1
    687e: L6 = 0x0
  L6882:
    6886: if (L8 == 0) goto L68ae
    6896: r6 = mul32(L4)
    689a: L4 = r6
    689e: L6 = r5
    68a8: L8 = L8 - 1
    68ac: goto L6882
  L68ae:
    68bc: r6 = udiv32(L10)
    68c0: L10 = r6
  L68c4:
    68d4: r6 = io_write({hi(L10):0xf0}, {hi(L10):0x9}, {hi(L10):0x28}, L10)
  L68de:
    68e6: r6 = send2({0x0 | 0x8d:mag_code})
    68ee: sp op
    68fc: return

// ==== 68fe apply_scan_offsets  callers: 8df0 8a1a 89b0 7558 67de 62de 2534
    6918: L20 = range & 0xf
    691c: if (range & 0xf != 0) goto L6922
    6920: L20 = 0x4
  L6922:
    6926: L20 = L20 - 1
    692a: if (L20 - 1 >=u 0x4) goto L69a2
    693e: r6 = io_write(0xf1, 0x58, 0x0, h_offset[L20 - 1])
    695c: r6 = io_write(0xf1, 0x59, 0x0, h_gain[L20])
    697a: r6 = io_write(0xf1, 0x54, 0x0, v_offset[L20])
    6998: r6 = io_write(0xf1, 0x55, 0x0, v_gain[L20])
  L69a2:
    69b6: return

// ==== 69b8 cmd09_ol  callers: 5d7a 5dba
    69ca: sp op
    69cc: P6DR.4 = 1
    69dc: if (w:lo(B0) & 0x0 == 10496) goto L69e2
    69de: goto L6c60
  L69e2:
    69e8: if (mag_code <=u 0x4e) goto L69f8
    69ee: A = 0x1
    69f4: L12 = 0xc8
  L69f8:
    69fe: if (mag_code >u 0x4e) goto L6a0e
    6a04: L12 = 0x12c
    6a0c: A = 0x2
  L6a0e:
    6a14: if (mag_code >u 0x46) goto L6a24
    6a1a: A = 0x2
    6a20: L12 = 0x190
  L6a24:
    6a2a: if (mag_code >u 0x3e) goto L6a3a
    6a30: A = 0x3
    6a36: L12 = 0x258
  L6a3a:
    6a40: if (mag_code >u 0x37) goto L6a50
    6a46: A = 0x4
    6a4c: L12 = 0x320
  L6a50:
    6a56: if (mag_code >u 0x2e) goto L6a66
    6a5c: A = 0x6
    6a62: L12 = 0x4b0
  L6a66:
    6a6c: if (mag_code >u 0x26) goto L6a7c
    6a72: A = 0xa
    6a78: L12 = 0x7d0
  L6a7c:
    6a82: if (mag_code >u 0x1e) goto L6a92
    6a88: A = 0xf
    6a8e: L12 = 0xbb8
  L6a92:
    6a98: if (mag_code >u 0x17) goto L6aba
    6aa2: if (w:B0 != 10497) goto L6ab4
    6aa8: B0 = 0x2900
    6ab0: A = 0x1
    6ab2: goto L6aba
  L6ab4:
    6ab8: A = 0x14
  L6aba:
    6ac2: if (w:B0 == 10512) goto L6ace
    6acc: if (w:B0 != 10513) goto L6aee
  L6ace:
    6ad2: L4 = B8
    6ada: A = 0x1
    6adc: L12 = 0x1
    6ae8: B0 = {hi(B0) & 0xff:lo(B0) & 0xf}
    6aec: goto L6b00
  L6aee:
    6af4: L10 = B8l
    6af8: asm: bld #7,r5l
    6afc: L4 = {r5h - r5h -C:B8l}
  L6b00:
    6b08: if (w:B0 != 10496) goto L6b22
    6b10: r6 = mul16(A)
    6b1a: L6 = r6 + ol_coarse.w
    6b1e: ol_coarse.w = r6 + ol_coarse.w
  L6b22:
    6b2a: if (w:B0 == 10497) goto L6b30
    6b2c: goto L6bba
  L6b30:
    6b3a: asm: bld #7,r4h
    6b40: r6 = mul32(L12)
    6b44: L0 = r6
    6b48: L2 = r5
    6b52: r6 = sdiv32(r6)
    6b5c: L6 = ol_coarse.w + r6
    6b60: ol_coarse.w = ol_coarse.w + r6
    6b72: r6 = smod32(L0)
    6b7c: L8 = ol_fine.w + r6
    6b80: ol_fine.w = ol_fine.w + r6
    6b88: if (ol_fine.w + r6 >=s 0) goto L6b9e
    6b90: ol_fine.w = {(hi(ol_fine.w + r6)) + 0xf +C:(lo(ol_fine.w + r6)) + 0xff}
    6b9a: ol_coarse.w = ol_coarse.w - 1
    6b9e: r5 = ol_fine.w + r6
  L6b9e:
    6ba4: if (w:r5 <=s 4095) goto L6bba
    6bac: ol_fine.w = {hi(r5) + 0xf0 +C:lo(r5) + 0x1}
    6bb6: ol_coarse.w = ol_coarse.w + 1
  L6bba:
    6bc2: if (w:L6 >=s 1638) goto L6bd2
    6bc6: ol_fine.w = 0x0
    6bce: ol_coarse.w = 0x666
  L6bd2:
    6bda: if (w:L6 <=s 4095) goto L6be8
    6be0: ol_fine.w = 0xfff
    6be4: ol_coarse.w = 0xfff
  L6be8:
    6be8: r6 = calc_ol_strength(r6)
    6bfc: r6 = io_write({hi(ol_fine.w):0xf0}, {hi(ol_fine.w):0x0}, {hi(ol_fine.w):0x20}, ol_fine.w)
    6c16: r6 = io_write({hi(ol_coarse.w):0xf0}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x24}, ol_coarse.w)
    6c20: r6 = wd_calc_and_apply(r6)
    6c2e: r6 = send4(0x8900, ol_coarse.w)
    6c3e: r6 = send4(0x8901, ol_fine.w)
    6c54: r6 = timer_d_start(0x8f52, 0x1e, 0x1)
    6c5c: goto L6d18
  L6c60:
    6c68: if (w:B0 != 2304) goto L6cce
    6c6e: ol_coarse.w = B8
    6c72: r6 = calc_ol_strength(B8)
    6c86: r6 = io_write({hi(ol_coarse.w):0xf0}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x24}, ol_coarse.w)
    6c92: L10 = 0xff
  L6c96:
    6c9a: if (L10 == 0) goto L6cb2
    6ca6: r6 = send4(0x8900, ol_coarse.w)
    6cac: L10 = r6l
    6cb0: goto L6c96
  L6cb2:
    6cb2: r6 = wd_calc_and_apply(r6)
    6cc6: r6 = timer_d_start(0x8f52, 0x1e, 0x1)
  L6cce:
    6cd6: if (w:B0 != 2305) goto L6d18
    6cde: ol_fine.w = B8
    6cec: r6 = io_write({hi(B8):0xf0}, {hi(B8):0x0}, {hi(B8):0x20}, B8)
    6cf8: L10 = 0xff
  L6cfc:
    6d00: if (L10 == 0) goto L6d18
    6d0c: r6 = send4(0x8901, ol_fine.w)
    6d12: L10 = r6l
    6d16: goto L6cfc
  L6d18:
    6d18: P6DR.4 = 0
    6d20: sp op
    6d2e: return

// ==== 6d30 cmd48_lens_reset  callers: 1e70
    6d44: ramp_step = 0x0
    6d4e: if (Al == 0x1) goto L6d58
    6d52: if (Al == 0x11) goto L6d58
    6d54: r6l = Al
    6d54: goto L6ee0
  L6d58:
    6d5c: P6DR = P6DR & 0x1f
    6d62: r6 = send2(0x4704)
    6d76: r6 = timer_c_start(0x2c3a, 0x78, 0x1)
    6d8a: afc.w = 0x800
    6d96: r6 = io_write(0x8f0, 0x808, 0x828, 0x800)
    6daa: r6 = send4(0x9000, afc.w)
    6db0: r6 = calc_ol_strength(r6)
    6db4: r6 = wd_calc_and_apply(r6)
    6dc8: r6 = timer_d_start(0x8f52, 0x1e, 0x1)
    6dd6: if (focus_aid != 0x1) goto L6e26
    6de8: r6 = io_write(0xf0, 0x10, 0x0, 0xf)
    6dfe: r6 = io_write(0xf3, 0x84, 0x0, 0x0)
    6e14: r6 = io_write(0xf3, 0x88, 0x0, 0x0)
    6e22: r6 = send2(0x4a02)
  L6e26:
    6e2c: if (focus_aid != 0x2) goto L6e60
    6e3e: r6 = io_write(0xf3, 0x88, 0x0, 0x17)
    6e58: r6 = timer_e_start(0x9582, 0xb, 0x1)
  L6e60:
    6e66: if (Al != 0x1) goto L6e86
    6e78: r6 = timer_a_start(0x700a, 0x80, 0x50)
    6e84: L18 = 0x4804
  L6e86:
    6e8c: if (Al != 0x11) goto L6eac
    6e9e: r6 = timer_a_start(0x6ef4, 0x80, 0x50)
    6eaa: L18 = 0x4814
  L6eac:
    6eae: L16 = 0xff
    6eb4: L15 = 0x0
  L6eb8:
    6ebc: if (L16 == 0) goto L6ee0
    6ec0: r6 = send2(L18)
    6ec4: L16 = r6l
    6ece: if (L15 <=u 0x6) goto L6ed8
    6ed2: L16 = 0x0
    6ed6: goto L6ede
    6ed8: r6l = 0x0
  L6ed8:
    6eda: L15 = r6l + 1
  L6ede:
    6ede: goto L6eb8
  L6ee0:
    6ef2: return

// ==== 6ef4 ol_ramp_step  callers: NONE
    6f18: L20 = ma13c[kv + kv].w
    6f24: r6 = io_write({hi(kv + kv):0xf0}, {hi(kv + kv):0x1}, {hi(kv + kv):0x20}, ma13c[kv + kv].w)
    6f32: L20 = ol_coarse.w
    6f36: r6 = ol_coarse.w
    6f36: r5l = 0x7
  L6f36:
    6f3c: if (r5l - 1 != 0) goto L6f36
    6f46: L17 = 0x50 - shll(rotxr(r6l))
    6f50: ramp_step = ramp_step + 1
    6f54: L18 = rotxr(r6l)
    6f5a: if (ramp_step + 1 >=u rotxr(r6l)) goto L6f72
    6f64: r6h = 0x0
    6f64: r6l = ramp_step
    6f64: r5l = 0x7
  L6f64:
    6f68: if (r5l - 1 != 0) goto L6f64
    6f6e: L20 = L20 - (r6 + r6)
    6f70: goto L6fdc
  L6f72:
    6f78: if (ramp_step >=u 0x4f) goto L6f9c
    6f92: r6l = 0x7
    6f92: r6h = 0x0 + 0x0 +C
    6f92: r5 = ramp_step - ({0x0 + 0x0 +C:L17 + L18})
  L6f92:
    6f96: if (r6l - 1 != 0) goto L6f92
    6f98: L20 = r5 + r5
    6f9a: goto L6fc0
  L6f9c:
    6fa2: if (focus_aid != 0x1) goto L6faa
    6fa6: r6 = cmd4a_dfu({r6h:0x1})
  L6faa:
    6fb0: if (focus_aid != 0x2) goto L6fb8
    6fb4: r6 = cmd49_wobbler({r6h:0x1})
  L6fb8:
    6fbc: r6 = send2(0x4812)
  L6fc0:
    6fd6: if ({0x0 + 0x0 +C:L17 + L18} <=s ramp_step) goto L6fdc
    6fda: L20 = 0x0
  L6fdc:
    6fea: r6 = io_write({hi(L20):0xf0}, {hi(L20):0x4}, {hi(L20):0x24}, L20)
    7008: return

// ==== 700a acc_ramp_step  callers: NONE
    702a: L20 = ma13c[kv + kv].w
    702e: r5 = ma13c[kv + kv].w
    702e: r6h = hi(kv + kv)
    702e: r6l = 0x7
  L702e:
    7034: if (r6l - 1 != 0) goto L702e
    703e: L17 = 0x50 - shll(rotxr(r5l))
    7048: ramp_step = ramp_step + 1
    704c: L18 = rotxr(r5l)
    7052: if (ramp_step + 1 >=u rotxr(r5l)) goto L706a
    705c: r5l = 0x7
    705c: r6l = ramp_step
    705c: r6h = 0x0
  L705c:
    7060: if (r5l - 1 != 0) goto L705c
    7066: L20 = L20 - (r6 + r6)
    7068: goto L70d0
    706a: r5 = L20 - (r6 + r6)
  L706a:
    7070: if (ramp_step >=u 0x4f) goto L7090
    7086: r6l = 0x7
    7086: r6h = 0x0 + 0x0 +C
    7086: r5 = ramp_step - ({0x0 + 0x0 +C:L17 + r5l})
  L7086:
    708a: if (r6l - 1 != 0) goto L7086
    708c: L20 = r5 + r5
    708e: goto L70b4
  L7090:
    7096: if (focus_aid != 0x1) goto L709e
    709a: r6 = cmd4a_dfu({r6h:0x1})
  L709e:
    70a4: if (focus_aid != 0x2) goto L70ac
    70a8: r6 = cmd49_wobbler({r6h:0x1})
  L70ac:
    70b0: r6 = send2(0x4802)
  L70b4:
    70ca: if ({0x0 + 0x0 +C:L17 + L18} <=s ramp_step) goto L70d0
    70ce: L20 = 0x0
  L70d0:
    70de: r6 = io_write({hi(L20):0xf0}, {hi(L20):0x1}, {hi(L20):0x20}, L20)
    70fc: return

// ==== 70fe cmd1e04_ol_zero  callers: NONE
    7114: if (w:B6 != 7684) goto L7162
    711e: if (w:ol_coarse.w >u 1844) goto L7162
    7128: if (w:ol_coarse.w <u 1720) goto L7162
    7132: ol_zero.w = {hi(ol_coarse.w) + 0xf9 +C:lo(ol_coarse.w) + 0xd}
    7140: r6 = send4(0x1e84, ol_coarse.w)
    7146: r6 = calc_ol_strength(r6)
    715a: r6 = timer_d_start(0x8d68, 0x1e, 0x1)
  L7162:
    7170: return

// ==== 7172 cmd14_rotation  callers: 4230
    7184: sp op
    718c: B2 = *(B3).w
    7194: if (w:*(B3).w == 5120) goto L719a
    7196: goto L727c
  L719a:
    71b2: B1 = ofs8[B3].w
    71b6: B0 = ofs6[B3].w
    71ba: L0 = ofs4[B3].w
    71be: L2 = ofs2[B3].w
    71ca: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x99}, {hi(B3):0xa4}, ofs2[B3].w)
    71e4: r6 = io_write({hi(L0):0xf3}, {hi(L0):0x98}, {hi(L0):0xa4}, L0)
    71fe: r6 = io_write({hi(B0):0xf3}, {hi(B0):0x9d}, {hi(B0):0xa8}, B0)
    7218: r6 = io_write({hi(B1):0xf3}, {hi(B1):0x9c}, {hi(B1):0xa8}, B1)
    7224: A = 0x94
    7228: Al = 0x0
    7230: L12 = L2
    7238: L11 = L1
    7240: L10 = L0
    7248: L9 = L-1
    7250: L8 = B0
    7258: L7 = B0l
    7260: L6 = B1
    7268: L5 = B1l
    7272: r6 = send_raw({hi(r7):0xa}, r7)
    7278: goto L7374
  L727c:
    7284: if (w:B2 != 5121) goto L72bc
    7292: L2 = ofs2[B3].w
    729e: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x99}, {hi(B3):0xa4}, ofs2[B3].w)
    72b2: r6 = send4(0x9401, L2)
    72b8: goto L7374
  L72bc:
    72c4: if (w:B2 != 5122) goto L72fa
    72d2: L0 = ofs2[B3].w
    72de: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x98}, {hi(B3):0xa4}, ofs2[B3].w)
    72f2: r6 = send4(0x9402, L0)
    72f8: goto L7374
  L72fa:
    7302: if (w:B2 != 5123) goto L7338
    7310: B0 = ofs2[B3].w
    731c: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x9d}, {hi(B3):0xa8}, ofs2[B3].w)
    7330: r6 = send4(0x9403, B0)
    7336: goto L7374
  L7338:
    7340: if (w:B2 != 5124) goto L7374
    734e: B1 = ofs2[B3].w
    735a: r6 = io_write({hi(B3):0xf3}, {hi(B3):0x9c}, {hi(B3):0xa8}, ofs2[B3].w)
    736e: r6 = send4(0x9404, B1)
  L7374:
    7378: sp op
    7386: return

// ==== 7388 cmd51_bei_select  callers: 42ca
    739e: if (Al >u 0x7) goto L73ea
    73ae: bei_latch = Al | (bei_latch & 0x80)
    73b8: L16 = bei_latch & 0x80
    73c4: r6 = io_write({r6h:0xf2}, {r6h:0xb0}, {r5h:0x0}, Al | (bei_latch & 0x80))
    73d0: L16 = 0xff
  L73d2:
    73d4: if (L16 == 0) goto L73e8
    73e0: r6 = send2({0x0 | 0x51:Al | 0x80})
    73e4: L16 = r6l
    73e6: goto L73d2
  L73e8:
    73e8: goto L740a
  L73ea:
    73ec: if (r6l >=u 0x80) goto L73f2
    73f0: if (r6l >u 0x87) goto L740a
  L73f2:
    73fe: Al = Al & 0x7f
    7404: L16 = bei_latch & 0x80
    7406: bei_latch = (Al & 0x7f) | (bei_latch & 0x80)
    740a: r6l = bei_latch & 0x80
  L740a:
    741a: return

// ==== 741c cmd4b_scan_mode  callers: 63bc 5e62
    7436: if (Al >=u 0x3) goto L7488
    743a: if (Al >u 0x1) goto L747c
    743e: if (Al != 0x1) goto L745e
    7444: if (emp_mode != 0) goto L7452
    7448: L19 = 0x8d
    744e: L20 = 0x0
    7450: goto L745c
  L7452:
    7454: L19 = 0xd
    745a: L20 = 0x0
  L745c:
    745c: goto L747a
  L745e:
    7462: if (emp_mode != 0) goto L7470
    7466: L19 = 0x8c
    746c: L20 = 0x0
    746e: goto L747a
  L7470:
    7472: L19 = 0xc
    7478: L20 = 0x0
  L747a:
    747a: goto L7486
  L747c:
    747e: L19 = 0x89
    7484: L20 = 0x4
  L7486:
    7486: goto L74de
  L7488:
    748a: if (r6l != 0x3) goto L7496
    748e: L19 = 0x82
    7494: L20 = 0x8
  L7496:
    749c: if (Al != 0x4) goto L74a8
    74a0: L19 = 0x86
    74a6: L20 = 0xc
  L74a8:
    74ae: if (Al != 0x5) goto L74ba
    74b2: L19 = 0x83
    74b8: L20 = 0xc
  L74ba:
    74c0: if (Al != 0x9) goto L74cc
    74c4: L19 = 0xd
    74ca: L20 = 0x0
  L74cc:
    74d2: if (Al != 0x8) goto L74de
    74d6: L19 = 0xc
    74dc: L20 = 0x0
  L74de:
    74ec: dh_latch = (dh_latch & 0xf3) | L20
    74f8: r6 = io_write({r6h:0xf3}, {r6h:0x84}, 0x0, 0x0)
    7514: r6 = io_write(0xf2, 0xa0, 0x0, dh_latch)
    7524: if (mains60 != 0x1) goto L7530
    752c: L19 = bset(L19,#4)
  L7530:
    7542: r6 = io_write(0xf3, 0x80, 0x0, L19)
    7550: scan_mode = Al
    7554: r6 = apply_magnification({r6h:Al})
    7558: r6 = apply_scan_offsets(r6)
    755c: r6 = apply_raster(r6)
    7560: r6 = apply_afc_align(r6)
    7568: scan_mode = Al
    7572: r6 = send2({0x0 | 0x4b:Al | 0x80})
    757a: sp op
    7588: return

// ==== 758a cmd50_shadow  callers: 4fa2 4fc4 4fe6 613a
    759e: if (Al != 0) goto L75cc
    75a8: bei_latch = bei_latch | 0x80
    75ba: r6 = io_write({r6h:0xf2}, {r6h:0xb0}, {r6h:0x0}, bei_latch | 0x80)
    75c8: r6 = send2(0x5002)
  L75cc:
    75d2: if (Al != 0x1) goto L7600
    75dc: bei_latch = bei_latch & 0x7f
    75ee: r6 = io_write({r6h:0xf2}, {r6h:0xb0}, {r6h:0x0}, bei_latch & 0x7f)
    75fc: r6 = send2(0x5004)
  L7600:
    7610: return

// ==== 7612 cmd1e0a_h_size  callers: NONE
    7624: sp op
    7638: Al = shlr(shlr(shlr(shlr(B7))))
    763c: A = B7 & 0xf
    7640: if (B7 & 0xf <u 0x4) goto L7646
    7642: goto L76fc
  L7646:
    764c: if (Al <u 0x6) goto L7652
    764e: goto L76fc
  L7652:
    766e: r6l = Al
    766e: r6h = 0x0
    766e: r5l = B8 | 0x0
  L766e:
    7672: if (r4l - 1 != 0) goto L766e
    767c: h_size[(r6 + r6) + (A + A)].w = r5
    7680: L4 = r5
    768c: r6h = 0x0
    768c: r6l = Al
    768c: r5l = 0x3
  L768c:
    7690: if (r5l - 1 != 0) goto L768c
    76aa: r6 = io_write({hi(h_size[(r6 + r6) + (A + A)].w):0xf3}, {hi(h_size[(r6 + r6) + (A + A)].w):0x8c}, {hi(h_size[(r6 + r6) + (A + A)].w):0xac}, h_size[(r6 + r6) + (A + A)].w)
    76b6: B6l = 0x8a
    76bc: L12 = 0x0
  L76c0:
    76c6: if (L12 >=u 0x5) goto L76ec
    76dc: ofs4[L12 + r7] = *({(hi(r7) + 0x0 +C) + 0x0 +C:(lo(r7) + 0x1c) + L12})
    76e6: L12 = L12 + 1
    76ea: goto L76c0
  L76ec:
    76f6: r6 = send_raw({hi(r7) + 0x0 +C:0x5}, {hi(r7) + 0x0 +C:lo(r7) + 0x4})
  L76fc:
    7702: if (Al == 0x6) goto L770c
    7706: if (Al == 0x7) goto L770c
    7708: goto L77a0
  L770c:
    772c: emp1_h_size[(Al + 0xfa) + (Al + 0xfa)].w = {0x0 | B7l:B8 | 0x0}
    7730: L4 = {0x0 | B7l:B8 | 0x0}
    7736: Al = Al + 0xfa
    774e: r6 = io_write({B7l:0xf3}, {B7l:0x8c}, {B7l:0xac}, emp1_h_size[(Al + 0xfa) + (Al + 0xfa)].w)
    775a: B6l = 0x8a
    7760: L12 = 0x0
  L7764:
    776a: if (L12 >=u 0x5) goto L7790
    7780: ofs4[L12 + r7] = *({(hi(r7) + 0x0 +C) + 0x0 +C:(lo(r7) + 0x1c) + L12})
    778a: L12 = L12 + 1
    778e: goto L7764
  L7790:
    779a: r6 = send_raw({hi(r7) + 0x0 +C:0x5}, {hi(r7) + 0x0 +C:lo(r7) + 0x4})
  L77a0:
    77a4: sp op
    77b4: return

// ==== 77b6 cmd1e08_h_pos  callers: NONE
    77c8: sp op
    77dc: Al = shlr(shlr(shlr(shlr(B6))))
    77e0: A = B6 & 0xf
    77e4: if (B6 & 0xf <u 0x4) goto L77ea
    77e6: goto L78a0
  L77ea:
    77f0: if (Al <u 0x6) goto L77f6
    77f2: goto L78a0
  L77f6:
    7812: r6l = Al
    7812: r6h = 0x0
    7812: r5l = B7 | 0x0
  L7812:
    7816: if (r4l - 1 != 0) goto L7812
    7820: h_pos[(r6 + r6) + (A + A)].w = r5
    7824: L6 = r5
    7830: r6h = 0x0
    7830: r6l = Al
    7830: r5l = 0x3
  L7830:
    7834: if (r5l - 1 != 0) goto L7830
    784e: r6 = io_write({hi(h_pos[(r6 + r6) + (A + A)].w):0xf3}, {hi(h_pos[(r6 + r6) + (A + A)].w):0x8d}, {hi(h_pos[(r6 + r6) + (A + A)].w):0xac}, h_pos[(r6 + r6) + (A + A)].w)
    785a: B5l = 0x88
    7860: L12 = 0x0
  L7864:
    786a: if (L12 >=u 0x5) goto L7890
    7880: ofs3[L12 + r7] = *({(hi(r7) + 0x0 +C) + 0x0 +C:(lo(r7) + 0x1a) + L12})
    788a: L12 = L12 + 1
    788e: goto L7864
  L7890:
    789a: r6 = send_raw({hi(r7) + 0x0 +C:0x5}, {hi(r7) + 0x0 +C:lo(r7) + 0x3})
  L78a0:
    78a6: if (Al == 0x6) goto L78b0
    78aa: if (Al == 0x7) goto L78b0
    78ac: goto L7944
  L78b0:
    78d0: emp1_h_pos[(Al + 0xfa) + (Al + 0xfa)].w = {0x0 | B6l:B7 | 0x0}
    78d4: L6 = {0x0 | B6l:B7 | 0x0}
    78da: Al = Al + 0xfa
    78f2: r6 = io_write({B6l:0xf3}, {B6l:0x8d}, {B6l:0xac}, emp1_h_pos[(Al + 0xfa) + (Al + 0xfa)].w)
    78fe: B5l = 0x88
    7904: L12 = 0x0
  L7908:
    790e: if (L12 >=u 0x5) goto L7934
    7924: ofs3[L12 + r7] = *({(hi(r7) + 0x0 +C) + 0x0 +C:(lo(r7) + 0x1a) + L12})
    792e: L12 = L12 + 1
    7932: goto L7908
  L7934:
    793e: r6 = send_raw({hi(r7) + 0x0 +C:0x5}, {hi(r7) + 0x0 +C:lo(r7) + 0x3})
  L7944:
    7948: sp op
    7958: return

// ==== 795a apply_raster  callers: 8df4 8a1e 89b4 755c 67e2 2538
    7970: L16 = range & 0xf
    7974: if (range & 0xf != 0) goto L797a
    7978: L16 = 0x4
  L797a:
    797e: L16 = L16 - 1
    7986: if (emp_mode == 0x1) goto L798c
    7988: goto L7a28
  L798c:
    7992: if (scan_mode <u 0x2) goto L7998
    7994: goto L7a28
    7998: r6l = scan_mode
  L7998:
    79a8: L15 = r6l & 0x1
    79b4: r6 = io_write({r6h:0xf3}, {r6h:0x8d}, {hi(emp1_h_pos[(r6l & 0x1) + (r6l & 0x1)].w):0xac}, emp1_h_pos[(r6l & 0x1) + (r6l & 0x1)].w)
    79d6: r6 = io_write({hi(emp1_h_size[L15 + L15].w):0xf3}, {hi(emp1_h_size[L15 + L15].w):0x8c}, {hi(emp1_h_size[L15 + L15].w):r5l}, emp1_h_size[L15 + L15].w)
    79f8: r6 = io_write({hi(emp1_v_pos[L15 + L15].w):0xf3}, {hi(emp1_v_pos[L15 + L15].w):0x91}, {hi(emp1_v_pos[L15 + L15].w):0xb0}, emp1_v_pos[L15 + L15].w)
    7a1a: r6 = io_write({hi(emp1_v_size[L15 + L15].w):0xf3}, {hi(emp1_v_size[L15 + L15].w):0x90}, {hi(emp1_v_size[L15 + L15].w):0xb0}, emp1_v_size[L15 + L15].w)
    7a24: goto L7aee
  L7a28:
    7a32: r6l = scan_mode
    7a32: r5l = scan_mode
    7a32: r6h = 0x3
  L7a32:
    7a36: if (r6h - 1 != 0) goto L7a32
    7a48: L15 = r6l
    7a54: r6 = io_write({r6h - 1:0xf3}, {r6h - 1:0x8d}, {hi(h_pos[(r5 + r5) + (L16 + L16)].w):0xac}, h_pos[(r5 + r5) + (L16 + L16)].w)
    7a66: r6l = L15
    7a66: r6h = 0x0
    7a66: r5l = 0x3
  L7a66:
    7a6a: if (r5l - 1 != 0) goto L7a66
    7a84: r6 = io_write({hi(h_size[(r6 + r6) + (L16 + L16)].w):0xf3}, {hi(h_size[(r6 + r6) + (L16 + L16)].w):0x8c}, {hi(h_size[(r6 + r6) + (L16 + L16)].w):0xac}, h_size[(r6 + r6) + (L16 + L16)].w)
    7a96: r6l = L15
    7a96: r6h = 0x0
    7a96: r5l = 0x3
  L7a96:
    7a9a: if (r5l - 1 != 0) goto L7a96
    7ab4: r6 = io_write({hi(v_pos[(r6 + r6) + (L16 + L16)].w):0xf3}, {hi(v_pos[(r6 + r6) + (L16 + L16)].w):0x91}, {hi(v_pos[(r6 + r6) + (L16 + L16)].w):0xb0}, v_pos[(r6 + r6) + (L16 + L16)].w)
    7ac6: r6l = L15
    7ac6: r6h = 0x0
    7ac6: r5l = 0x3
  L7ac6:
    7aca: if (r5l - 1 != 0) goto L7ac6
    7ae4: r6 = io_write({hi(v_size[(r6 + r6) + (L16 + L16)].w):0xf3}, {hi(v_size[(r6 + r6) + (L16 + L16)].w):0x90}, {hi(v_size[(r6 + r6) + (L16 + L16)].w):0xb0}, v_size[(r6 + r6) + (L16 + L16)].w)
  L7aee:
    7af4: if (scan_mode == 0x8) goto L7afe
    7af8: if (scan_mode == 0x9) goto L7afe
    7afa: goto L7b8a
    7afe: r6l = scan_mode
  L7afe:
    7b0e: L15 = r6l & 0x1
    7b1a: r6 = io_write({r6h:0xf3}, {r6h:0x8d}, {hi(emp1_h_pos[(r6l & 0x1) + (r6l & 0x1)].w):0xac}, emp1_h_pos[(r6l & 0x1) + (r6l & 0x1)].w)
    7b3c: r6 = io_write({hi(emp1_h_size[L15 + L15].w):0xf3}, {hi(emp1_h_size[L15 + L15].w):0x8c}, {hi(emp1_h_size[L15 + L15].w):r5l}, emp1_h_size[L15 + L15].w)
    7b5e: r6 = io_write({hi(emp1_v_pos[L15 + L15].w):0xf3}, {hi(emp1_v_pos[L15 + L15].w):0x91}, {hi(emp1_v_pos[L15 + L15].w):0xb0}, emp1_v_pos[L15 + L15].w)
    7b80: r6 = io_write({hi(emp1_v_size[L15 + L15].w):0xf3}, {hi(emp1_v_size[L15 + L15].w):0x90}, {hi(emp1_v_size[L15 + L15].w):0xb0}, emp1_v_size[L15 + L15].w)
  L7b8a:
    7b9a: return

// ==== 7b9c cmd1e0b_v_size  callers: NONE
    7bae: sp op
    7bc2: Al = shlr(shlr(shlr(shlr(B6))))
    7bc6: A = B6 & 0xf
    7bca: if (B6 & 0xf <u 0x4) goto L7bd0
    7bcc: goto L7c86
  L7bd0:
    7bd6: if (Al <u 0x6) goto L7bdc
    7bd8: goto L7c86
  L7bdc:
    7bf8: r6l = Al
    7bf8: r6h = 0x0
    7bf8: r5l = B7 | 0x0
  L7bf8:
    7bfc: if (r4l - 1 != 0) goto L7bf8
    7c06: v_size[(r6 + r6) + (A + A)].w = r5
    7c0a: L6 = r5
    7c16: r6h = 0x0
    7c16: r6l = Al
    7c16: r5l = 0x3
  L7c16:
    7c1a: if (r5l - 1 != 0) goto L7c16
    7c34: r6 = io_write({hi(v_size[(r6 + r6) + (A + A)].w):0xf3}, {hi(v_size[(r6 + r6) + (A + A)].w):0x90}, {hi(v_size[(r6 + r6) + (A + A)].w):0xb0}, v_size[(r6 + r6) + (A + A)].w)
    7c40: B5l = 0x8b
    7c46: L12 = 0x0
  L7c4a:
    7c50: if (L12 >=u 0x5) goto L7c76
    7c66: ofs3[L12 + r7] = *({(hi(r7) + 0x0 +C) + 0x0 +C:(lo(r7) + 0x1a) + L12})
    7c70: L12 = L12 + 1
    7c74: goto L7c4a
  L7c76:
    7c80: r6 = send_raw({hi(r7) + 0x0 +C:0x5}, {hi(r7) + 0x0 +C:lo(r7) + 0x3})
  L7c86:
    7c8c: if (Al == 0x6) goto L7c96
    7c90: if (Al == 0x7) goto L7c96
    7c92: goto L7d2a
  L7c96:
    7cb6: emp1_v_size[(Al + 0xfa) + (Al + 0xfa)].w = {0x0 | B6l:B7 | 0x0}
    7cba: L6 = {0x0 | B6l:B7 | 0x0}
    7cc0: Al = Al + 0xfa
    7cd8: r6 = io_write({B6l:0xf3}, {B6l:0x90}, {B6l:0xb0}, emp1_v_size[(Al + 0xfa) + (Al + 0xfa)].w)
    7ce4: B5l = 0x8b
    7cea: L12 = 0x0
  L7cee:
    7cf4: if (L12 >=u 0x5) goto L7d1a
    7d0a: ofs3[L12 + r7] = *({(hi(r7) + 0x0 +C) + 0x0 +C:(lo(r7) + 0x1a) + L12})
    7d14: L12 = L12 + 1
    7d18: goto L7cee
  L7d1a:
    7d24: r6 = send_raw({hi(r7) + 0x0 +C:0x5}, {hi(r7) + 0x0 +C:lo(r7) + 0x3})
  L7d2a:
    7d2e: sp op
    7d3e: return

// ==== 7d40 cmd1e09_v_pos  callers: NONE
    7d52: sp op
    7d66: Al = shlr(shlr(shlr(shlr(B6))))
    7d6a: A = B6 & 0xf
    7d6e: if (B6 & 0xf <u 0x4) goto L7d74
    7d70: goto L7e2a
  L7d74:
    7d7a: if (Al <u 0x6) goto L7d80
    7d7c: goto L7e2a
  L7d80:
    7d9c: r6l = Al
    7d9c: r6h = 0x0
    7d9c: r5l = B7 | 0x0
  L7d9c:
    7da0: if (r4l - 1 != 0) goto L7d9c
    7daa: v_pos[(r6 + r6) + (A + A)].w = r5
    7dae: L6 = r5
    7dba: r6h = 0x0
    7dba: r6l = Al
    7dba: r5l = 0x3
  L7dba:
    7dbe: if (r5l - 1 != 0) goto L7dba
    7dd8: r6 = io_write({hi(v_pos[(r6 + r6) + (A + A)].w):0xf3}, {hi(v_pos[(r6 + r6) + (A + A)].w):0x91}, {hi(v_pos[(r6 + r6) + (A + A)].w):0xb0}, v_pos[(r6 + r6) + (A + A)].w)
    7de4: B5l = 0x89
    7dea: L12 = 0x0
  L7dee:
    7df4: if (L12 >=u 0x5) goto L7e1a
    7e0a: ofs3[L12 + r7] = *({(hi(r7) + 0x0 +C) + 0x0 +C:(lo(r7) + 0x1a) + L12})
    7e14: L12 = L12 + 1
    7e18: goto L7dee
  L7e1a:
    7e24: r6 = send_raw({hi(r7) + 0x0 +C:0x5}, {hi(r7) + 0x0 +C:lo(r7) + 0x3})
  L7e2a:
    7e30: if (Al == 0x6) goto L7e3a
    7e34: if (Al == 0x7) goto L7e3a
    7e36: goto L7ece
  L7e3a:
    7e5a: emp1_v_pos[(Al + 0xfa) + (Al + 0xfa)].w = {0x0 | B6l:B7 | 0x0}
    7e5e: L6 = {0x0 | B6l:B7 | 0x0}
    7e64: Al = Al + 0xfa
    7e7c: r6 = io_write({B6l:0xf3}, {B6l:0x91}, {B6l:0xb0}, emp1_v_pos[(Al + 0xfa) + (Al + 0xfa)].w)
    7e88: B5l = 0x89
    7e8e: L12 = 0x0
  L7e92:
    7e98: if (L12 >=u 0x5) goto L7ebe
    7eae: ofs3[L12 + r7] = *({(hi(r7) + 0x0 +C) + 0x0 +C:(lo(r7) + 0x1a) + L12})
    7eb8: L12 = L12 + 1
    7ebc: goto L7e92
  L7ebe:
    7ec8: r6 = send_raw({hi(r7) + 0x0 +C:0x5}, {hi(r7) + 0x0 +C:lo(r7) + 0x3})
  L7ece:
    7ed2: sp op
    7ee2: return

// ==== 7ee4 apply_stig_table  callers: 8dfc 8a26 89bc
    7ef6: sp op
    7efe: if (kv <=u 0x1a) goto L7f10
    7f0a: L10 = 0x39 - kv
    7f0e: goto L7f1e
    7f10: r6 = 0x39 - kv
  L7f10:
    7f1a: L10 = 0x12c - (0xa * r6l)
  L7f1e:
    7f20: Al = 0x0
    7f28: L8 = 0x12c
    7f30: L6 = 0x32
    7f3a: if (kv <u 0x5) goto L7f4a
    7f3e: Al = 0x1
    7f46: L8 = 0xfa
  L7f4a:
    7f50: if (kv <u 0xa) goto L7f60
    7f54: Al = 0x2
    7f5c: L8 = 0xc8
  L7f60:
    7f66: if (kv <u 0xf) goto L7f76
    7f6a: Al = 0x3
    7f72: L8 = 0x96
  L7f76:
    7f7c: if (kv <u 0x14) goto L7f8c
    7f80: Al = 0x4
    7f88: L8 = 0x64
  L7f8c:
    7f92: if (kv <u 0x19) goto L7faa
    7f96: Al = 0x5
    7f9e: L8 = 0x32
    7fa6: L6 = 0x28
  L7faa:
    7fb0: if (kv <u 0x2f) goto L7fc8
    7fb4: Al = 0x6
    7fbc: L8 = 0xa
    7fc4: L6 = 0x5
  L7fc8:
    7fca: A = 0x0
    7fd0: B2 = 0x3c
    7fd8: B3 = 0x50
    7fe2: if (0x50 >=u wd.w) goto L7ff8
    7fe6: A = 0x1
    7fec: B2 = B3
    7ff4: B3 = 0x96
    7ff8: r6 = 0x96
  L7ff8:
    7ffe: if (r6 >=u wd.w) goto L8014
    8002: A = 0x2
    8008: B2 = B3
    8010: B3 = 0xc8
    8014: r6 = 0xc8
  L8014:
    801a: if (r6 >=u wd.w) goto L8030
    801e: A = 0x3
    8024: B2 = B3
    802c: B3 = 0x12c
    8030: r6 = 0x12c
  L8030:
    8036: if (r6 >=u wd.w) goto L804c
    803a: A = 0x4
    8040: B2 = B3
    8048: B3 = 0x17c
    804c: r6 = 0x17c
  L804c:
    8052: if (r6 >=u wd.w) goto L8068
    8056: A = 0x5
    805c: B2 = B3
    8064: B3 = 0x1e0
  L8068:
    806e: if (stig_edit == 0xff) goto L8074
    8070: goto L848a
  L8074:
    807e: L4 = stig_x.w - stig_table_x.w
    80bc: B0 = (stig_table[(0x1c * Al) + ((A + A) + (A + A))].w) - (mf96c[(0x1c * Al) + ((A + A) + (A + A))].w)
    80c2: r6 = ulong_to_float(L8 - L10)
    80ce: asm: bld #7,r6h
    80d4: r6 = long_to_float(B0)
    80d8: r6 = float_mul(r6)
    80ea: r6 = ulong_to_float(L6, r5, r6)
    80f6: r6 = float_div(pop, ?, ?)
    80fa: r6 = float_to_long(r6, ?, ?)
    8150: B1 = (mf954[(0x1c * Al) + ((A + A) + (A + A))].w) - (mf970[(0x1c * Al) + ((A + A) + (A + A))].w)
    8156: r6 = ulong_to_float(L8 - L10, ?, ?)
    815c: B0 = r4
    8166: asm: bld #7,r6h
    816c: r6 = long_to_float(B1, ?, ?)
    8170: r6 = float_mul(r6, ?, ?)
    8182: r6 = ulong_to_float(L6, r5, r5, r6, r6)
    818e: r6 = float_div(pop, ?, ?, ?, ?)
    8192: r6 = float_to_long(r6, ?, ?, ?, ?)
    81ae: B1 = (mf954[(0x1c * Al) + ((A + A) + (A + A))].w) - r6
    81c2: asm: bld #7,r6h
    81c8: r6 = long_to_float(B2 - wd.w, ?, ?, ?, ?)
    81ce: L0 = r4
    81d8: asm: bld #7,r6h
    81de: r6 = long_to_float(L0, ?, ?, ?, ?)
    81e2: r6 = float_mul(r6, ?, ?, ?, ?)
    81f0: asm: bld #7,r4h
    81fe: r6 = long_to_float(B3 - B2, r5, r5, r5, r6, r6, r6)
    820a: r6 = float_div(pop, ?, ?, ?, ?, ?, ?)
    820e: r6 = float_to_long(r6, ?, ?, ?, ?, ?, ?)
    8218: stig_table_x.w = B0 - r6
    8222: L0 = r6
    822a: if (w:B0 - r6 <=s 4095) goto L8234
    8230: stig_table_x.w = 0xfff
  L8234:
    8240: if (B0 - L0 >=s 0) goto L8248
    8244: stig_table_x.w = 0x0
  L8248:
    8252: stig_x.w = stig_table_x.w + L4
    8260: if (w:stig_table_x.w + L4 <=s 4095) goto L826a
    8266: stig_x.w = 0xfff
    826a: r5 = L4
  L826a:
    8272: if (stig_table_x.w + r5 >=s 0) goto L827a
    8276: stig_x.w = 0x0
  L827a:
    8284: L2 = stig_y.w - stig_table_y.w
    82c2: B0 = (mf952[(0x1c * Al) + ((A + A) + (A + A))].w) - (mf96e[(0x1c * Al) + ((A + A) + (A + A))].w)
    82c8: r6 = ulong_to_float(L8 - L10, ?, ?, ?, ?, ?, ?)
    82d4: asm: bld #7,r6h
    82da: r6 = long_to_float(B0, ?, ?, ?, ?, ?, ?)
    82de: r6 = float_mul(r6, ?, ?, ?, ?, ?, ?)
    82f0: r6 = ulong_to_float(L6, r5, r5, r5, r5, r6, r6, r6, r6)
    82fc: r6 = float_div(pop, ?, ?, ?, ?, ?, ?, ?, ?)
    8300: r6 = float_to_long(r6, ?, ?, ?, ?, ?, ?, ?, ?)
    8356: B1 = (mf956[(0x1c * Al) + ((A + A) + (A + A))].w) - (mf972[(0x1c * Al) + ((A + A) + (A + A))].w)
    835c: r6 = ulong_to_float(L8 - L10, ?, ?, ?, ?, ?, ?, ?, ?)
    8362: B0 = r4
    836c: asm: bld #7,r6h
    8372: r6 = long_to_float(B1, ?, ?, ?, ?, ?, ?, ?, ?)
    8376: r6 = float_mul(r6, ?, ?, ?, ?, ?, ?, ?, ?)
    8388: r6 = ulong_to_float(L6, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6)
    8394: r6 = float_div(pop, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    8398: r6 = float_to_long(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    83b4: B1 = (mf956[(0x1c * Al) + ((A + A) + (A + A))].w) - r6
    83c8: asm: bld #7,r6h
    83ce: r6 = long_to_float(B2 - wd.w, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    83d4: L0 = r4
    83de: asm: bld #7,r6h
    83e4: r6 = long_to_float(L0, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    83e8: r6 = float_mul(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    83f6: asm: bld #7,r4h
    8404: r6 = long_to_float(B3 - B2, r5, r5, r5, r5, r5, r5, r6, r6, r6, r6, r6, r6)
    8410: r6 = float_div(pop, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    8414: r6 = float_to_long(r6, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    841e: stig_table_y.w = B0 - r6
    8428: L0 = r6
    8430: if (w:B0 - r6 <=s 4095) goto L843a
    8436: stig_table_y.w = 0xfff
  L843a:
    8446: if (B0 - L0 >=s 0) goto L844e
    844a: stig_table_y.w = 0x0
  L844e:
    8458: stig_y.w = stig_table_y.w + L2
    8466: if (w:stig_table_y.w + L2 <=s 4095) goto L8470
    846c: stig_y.w = 0xfff
    8470: r5 = L2
  L8470:
    8478: if (stig_table_y.w + r5 >=s 0) goto L8480
    847c: stig_y.w = 0x0
  L8480:
    8486: stig_y.w = stig_table_y.w + r5
  L848a:
    849a: r6 = io_write({hi(stig_x.w):0xf0}, {hi(stig_x.w):0xd}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, {hi(stig_x.w):0x2c}, stig_x.w, stig_x.w, stig_x.w, stig_x.w, stig_x.w, stig_x.w, stig_x.w)
    84b4: r6 = io_write({hi(stig_y.w):0xf0}, {hi(stig_y.w):0xc}, {hi(stig_y.w):0x2c}, stig_y.w)
    84c2: sp op
    84d2: return

// ==== 84d4 cmd1f06_stig_table  callers: NONE
    84ec: if (B0l == 0x6) goto L84f2
    84ee: goto L85aa
  L84f2:
    84f6: L16 = B1l
    8508: L18 = shlr(shlr(shlr(shlr(L16))))
    850a: L17 = B1l & 0xf
    8510: if (B1l & 0xf <u 0x7) goto L8516
    8512: goto L85aa
  L8516:
    851a: if (L18 <u 0x8) goto L8520
    851c: goto L85aa
  L8520:
    853a: stig_table[(0x1c * L18) + ((L17 + L17) + (L17 + L17))].w = B8
    8554: mf952[(0x1c * L18) + ((L17 + L17) + (L17 + L17))].w = B9
    8588: stig_edit = B1l
    859a: r6 = send8(0x1f06, {0x0 | 0x1:B1l}, stig_table[(0x1c * L18) + ((L17 + L17) + (L17 + L17))].w, mf952[(0x1c * L18) + ((L17 + L17) + (L17 + L17))].w)
    85a6: stig_edit = 0xff
  L85aa:
    85b0: if (B0l != 0x7) goto L85f2
    85b6: L16 = B1l
    85c8: L18 = shlr(shlr(shlr(shlr(L16))))
    85ca: L17 = B1l & 0xf
    85d0: if (B1l & 0xf >=u 0x7) goto L85f2
    85d6: if (L18 >=u 0x8) goto L85f2
    85de: stig_edit = B1l
    85ec: r6 = send4(0x1f07, {0x0 | 0x1:B1l})
  L85f2:
    85f8: if (B0l == 0x8) goto L85fe
    85fa: goto L86a6
  L85fe:
    8604: if (stig_edit != 0xff) goto L860a
    8606: goto L86a6
    860a: r6l = stig_edit
  L860a:
    860a: L16 = r6l
    862e: stig_table[(0x1c * shlr(shlr(shlr(shlr(L16))))) + (((r6l & 0xf) + (r6l & 0xf)) + ((r6l & 0xf) + (r6l & 0xf)))].w = stig_x.w
    8644: mf952[(0x1c * shlr(shlr(shlr(shlr(L16))))) + (((r6l & 0xf) + (r6l & 0xf)) + ((r6l & 0xf) + (r6l & 0xf)))].w = stig_y.w
    8660: L18 = shlr(shlr(shlr(shlr(L16))))
    8666: L17 = r6l & 0xf
    8686: r6 = send8(0x1f06, {0x0 | 0x1:stig_edit}, stig_table[(0x1c * shlr(shlr(shlr(shlr(L16))))) + (((r6l & 0xf) + (r6l & 0xf)) + ((r6l & 0xf) + (r6l & 0xf)))].w, mf952[(0x1c * shlr(shlr(shlr(shlr(L16))))) + (((r6l & 0xf) + (r6l & 0xf)) + ((r6l & 0xf) + (r6l & 0xf)))].w)
    8694: stig_table_x.w = stig_x.w
    869c: stig_table_y.w = stig_y.w
    86a2: stig_edit = 0xff
  L86a6:
    86b8: return

// ==== 86ba cmd58_stig_restore  callers: NONE
    86d0: if (Al != 0x1) goto L873a
    86de: stig_y.w = stig_table_y.w
    86e2: stig_x.w = stig_table_x.w
    86ee: r6 = io_write({hi(stig_table_x.w):0xf0}, {hi(stig_table_x.w):0xd}, {r4h:0x2c}, stig_table_x.w)
    8708: r6 = io_write({hi(stig_y.w):0xf0}, {hi(stig_y.w):0xc}, {hi(stig_y.w):r4l}, stig_y.w)
    871c: r6 = send4(0x8a00, stig_x.w)
    872c: r6 = send4(0x8b00, stig_y.w)
    8736: r6 = send2(0x5804)
  L873a:
    874a: return

// ==== 874c cmd0a_stig_x  callers: 5f16
    8766: if (w:A != 2560) goto L8770
    876c: stig_x.w = B0
  L8770:
    877c: if (w:lo(A) & 0x0 != 10752) goto L87e6
    8786: if (w:A != 10754) goto L8790
    878c: L18 = 0x1
    878e: goto L87b4
  L8790:
    8794: L18 = 0x4
    879a: if (A != 0) goto L87a4
    87a2: L18 = L18 + L18
  L87a4:
    87aa: if (mag_code >u 0x66) goto L87b4
    87b2: L18 = L18 + L18
  L87b4:
    87ba: r6 = mul16(B0)
    87c4: L18 = stig_x.w + r6
    87c6: stig_x.w = stig_x.w + r6
    87d0: if (w:stig_x.w + r6 <=s 4095) goto L87da
    87d6: stig_x.w = 0xfff
    87da: r5 = stig_x.w + r6
  L87da:
    87de: if (r5 >=s 0) goto L87e6
    87e2: stig_x.w = 0x0
  L87e6:
    87f6: r6 = io_write({hi(stig_x.w):0xf0}, {hi(stig_x.w):0xd}, {hi(stig_x.w):0x2c}, stig_x.w)
    880a: r6 = send4(0x8a00, stig_x.w)
    8822: return

// ==== 8824 cmd0b_stig_y  callers: 5f56
    883e: if (w:A != 2816) goto L8848
    8844: stig_y.w = B0
  L8848:
    8854: if (w:lo(A) & 0x0 != 11008) goto L88be
    885e: if (w:A != 11010) goto L8868
    8864: L18 = 0x1
    8866: goto L888c
  L8868:
    886c: L18 = 0x4
    8872: if (A != 0) goto L887c
    887a: L18 = L18 + L18
  L887c:
    8882: if (mag_code >u 0x66) goto L888c
    888a: L18 = L18 + L18
  L888c:
    8892: r6 = mul16(B0)
    889c: L18 = stig_y.w + r6
    889e: stig_y.w = stig_y.w + r6
    88a8: if (w:stig_y.w + r6 <=s 4095) goto L88b2
    88ae: stig_y.w = 0xfff
    88b2: r5 = stig_y.w + r6
  L88b2:
    88b6: if (r5 >=s 0) goto L88be
    88ba: stig_y.w = 0x0
  L88be:
    88ce: r6 = io_write({hi(stig_y.w):0xf0}, {hi(stig_y.w):0xc}, {hi(stig_y.w):0x2c}, stig_y.w)
    88e2: r6 = send4(0x8b00, stig_y.w)
    88fa: return

// ==== 88fc sync_from_v50  callers: 42b0
    8910: L16 = B0
    8916: if (B0 + 0x7c <=u 0x14) goto L891c
    8918: goto L8a78
  L891c:
    8924: switch jmp via table h8926 -> L8950 L895c L8968 L8974 L8980 L898c L89c4 L89d0 L8a78 L89dc L89f2 L89fc L8a06 L8a2c L8a36 L8a78 L8a78 L8a40 L8a52 L8a64 L8a6e
  L8950:  // case
    8954: gun_tilt_x = B0l
    8958: goto L8a7a
  L895c:  // case
    8960: gun_shift_x = B0l
    8964: goto L8a7a
  L8968:  // case
    896c: gun_tilt_y = B0l
    8970: goto L8a7a
  L8974:  // case
    8978: gun_shift_y = B0l
    897c: goto L8a7a
  L8980:  // case
    8984: cl1.w = B7
    8988: goto L8a7a
  L898c:  // case
    8990: if (B0l != 0) goto L899c
    8996: ol_coarse.w = B7
    899a: goto L89a4
  L899c:
    89a0: ol_fine.w = B7
  L89a4:
    89a4: r6 = calc_ol_strength(r6)
    89a8: r6 = wd_calc(r6)
    89ac: r6 = apply_magnification(r6)
    89b0: r6 = apply_scan_offsets(r6)
    89b4: r6 = apply_raster(r6)
    89b8: r6 = apply_afc_align(r6)
    89bc: r6 = apply_stig_table(r6)
    89c0: goto L8a7a
  L89c4:  // case
    89c8: stig_x.w = B7
    89cc: goto L8a7a
  L89d0:  // case
    89d4: stig_y.w = B7
    89d8: goto L8a7a
  L89dc:  // case
    89e2: if (B0l <u 0x87) goto L89ea
    89e6: B0l = 0x87
    89ea: r6l = 0x87
  L89ea:
    89ea: mag_code = r6l
    89ee: goto L8a7a
  L89f2:  // case
    89f6: shift_b.w = B7
    89fa: goto L8a7a
  L89fc:  // case
    8a00: shift_a.w = B7
    8a04: goto L8a7a
  L8a06:  // case
    8a0a: afc.w = B7
    8a0e: r6 = calc_ol_strength(B7)
    8a12: r6 = wd_calc(r6)
    8a16: r6 = apply_magnification(r6)
    8a1a: r6 = apply_scan_offsets(r6)
    8a1e: r6 = apply_raster(r6)
    8a22: r6 = apply_afc_align(r6)
    8a26: r6 = apply_stig_table(r6)
    8a2a: goto L8a7a
  L8a2c:  // case
    8a30: afc_align_b = B0l
    8a34: goto L8a7a
  L8a36:  // case
    8a3a: afc_align_a = B0l
    8a3e: goto L8a7a
  L8a40:  // case
    8a4a: r6 = cmd15_contrast(B6, B7)
    8a50: goto L8a7a
  L8a52:  // case
    8a5c: r6 = cmd16_brightness(B6, B7)
    8a62: goto L8a7a
  L8a64:  // case
    8a68: shadow_cont.w = B7
    8a6c: goto L8a7a
  L8a6e:  // case
    8a72: compo_bri.w = B7
    8a76: goto L8a7a
  L8a78:  // case
    8a78: goto L8a7a
  L8a7a:
    8a8a: return

// ==== 8a8c sync_during_start  callers: 6204
    8aa0: L16 = B0
    8aaa: r5 = 0x8abe
  L8aaa:
    8aae: if (*(r5) == r6l) goto L8ab8
    8ab2: if (r4l + 0xfe != 0) goto L8aaa
    8ab4: goto L8c3a
  L8ab8:
    8abc: switch jmp via table h8ad0 -> 
  L8c3a:
    8c3a: goto L8c3c
  L8c3c:
    8c4c: return

// ==== 8c4e cmd1e03_v_gain  callers: NONE
    8c62: L15 = B1l
    8c6a: L16 = B1
    8c6e: if (B1 >=u 0x4) goto L8ca2
    8c76: v_gain[B1] = L15
    8c88: r6 = io_write(0xf1, 0x55, 0x0, L15)
    8c9c: r6 = send4(0x1e83, B7)
  L8ca2:
    8cb2: return

// ==== 8cb4 cmd1e01_v_offset  callers: NONE
    8cca: L16 = B1l
    8cd2: L17 = B1
    8cd8: if (B1 >=u 0x4) goto L8d0c
    8ce0: v_offset[B1] = L16
    8cf2: r6 = io_write(0xf1, 0x54, 0x0, L16)
    8d06: r6 = send4(0x1e81, B7)
  L8d0c:
    8d1e: return

// ==== 8d20 cmd57_mains_frequency  callers: NONE
    8d34: if (Al != 0x1) goto L8d44
    8d38: mains60 = 0x1
    8d40: r6 = send2(0x5704)
  L8d44:
    8d48: if (Al != 0) goto L8d58
    8d4c: mains60 = 0x0
    8d54: r6 = send2(0x5702)
  L8d58:
    8d66: return

// ==== 8d68 wd_calc_and_apply  callers: 9374 6db4 6cb2 6c20
    8d8c: r6 = float_mul(mf884.w)
    8d90: r6 = float_to_long(r6)
    8d94: L16 = r6
    8d9c: L18 = 0x100
    8da4: L20 = 0x80
  L8da6:
    8da8: if (L20 == 0) goto L8de0
    8dba: if (ma31c[L18 + L18].w <=u L16) goto L8dca
    8dc4: L18 = L18 + L20
    8dc8: goto L8dd6
  L8dca:
    8dd2: L18 = L18 - L20
  L8dd6:
    8ddc: L20 = {shlr(hi(L20)):rotxr(lo(L20))}
    8dde: goto L8da6
  L8de0:
    8de8: wd.w = {hi(L18) + 0x0 +C:lo(L18) + 0x1e}
    8dec: r6 = apply_magnification({hi(L18) + 0x0 +C:lo(L18) + 0x1e})
    8df0: r6 = apply_scan_offsets(r6)
    8df4: r6 = apply_raster(r6)
    8df8: r6 = apply_afc_align(r6)
    8dfc: r6 = apply_stig_table(r6)
    8e14: return

// ==== 8e16 wd_calc  callers: 8a12 89a8
    8e3a: r6 = float_mul(mf884.w)
    8e3e: r6 = float_to_long(r6)
    8e42: L16 = r6
    8e4a: L18 = 0x100
    8e52: L20 = 0x80
  L8e54:
    8e56: if (L20 == 0) goto L8e8e
    8e68: if (ma31c[L18 + L18].w <=u L16) goto L8e78
    8e72: L18 = L18 + L20
    8e76: goto L8e84
  L8e78:
    8e80: L18 = L18 - L20
  L8e84:
    8e8a: L20 = {shlr(hi(L20)):rotxr(lo(L20))}
    8e8c: goto L8e54
  L8e8e:
    8e98: wd.w = {hi(L18) + 0x0 +C:lo(L18) + 0x1e}
    8ea0: r6 = send4(0x1f00, {hi(L18) + 0x0 +C:lo(L18) + 0x1e})
    8eba: return

// ==== 8ebc wd_lookup  callers: 9242
    8ede: r6 = float_mul(mf884.w)
    8ee2: r6 = float_to_long(r6)
    8ee6: A = r6
    8eee: L16 = 0x100
    8ef6: L18 = 0x80
  L8ef8:
    8efa: if (L18 == 0) goto L8f32
    8f0c: if (ma31c[L16 + L16].w <=u A) goto L8f1c
    8f16: L16 = L16 + L18
    8f1a: goto L8f28
  L8f1c:
    8f24: L16 = L16 - L18
  L8f28:
    8f2e: L18 = {shlr(hi(L18)):rotxr(lo(L18))}
    8f30: goto L8ef8
  L8f32:
    8f3a: A = {hi(L16) + 0x0 +C:lo(L16) + 0x1e}
    8f50: return

// ==== 8f52 wd_reports_delayed  callers: NONE
    8f72: r6 = float_mul(mf884.w)
    8f76: r6 = float_to_long(r6)
    8f80: L16 = r6
    8f88: r6 = send4(0x1f00, wd.w)
    8f96: r6 = send4(0x6800, L16)
    8fa6: r6 = send4(0x8a00, stig_x.w)
    8fb6: r6 = send4(0x8b00, stig_y.w)
    8fcc: return

// ==== 8fce cmd1f09_set_wd  callers: NONE
    8fe0: sp op
    8fea: B8 = 0xa * B18l
    8ff2: if (w:0xa * B18l >=u 30) goto L8ff8
    8ff4: goto L9390
  L8ff8:
    9000: if (w:B8 <u 542) goto L9006
    9002: goto L9390
  L9006:
    9010: A = ma2e0[B8 + B8].w
    9014: L11 = 0x2
    901a: L10 = 0x3
    9020: L9 = 0x8
    9028: if (kv == 0) goto L9030
    902c: L9 = 0x7
  L9030:
    9036: if (kv <=u 0x1) goto L903e
    903a: L9 = 0x6
  L903e:
    9044: if (kv <=u 0x2) goto L904c
    9048: L9 = 0x5
  L904c:
    9052: if (kv <=u 0x3) goto L905a
    9056: L9 = 0x4
  L905a:
    9060: if (kv <=u 0x4) goto L906e
    9064: L10 = 0x9
    906a: L9 = 0xb
  L906e:
    9074: if (kv <=u 0x6) goto L907c
    9078: L9 = 0xa
  L907c:
    9082: if (kv <=u 0x9) goto L908e
    9086: L10 = 0xc
    908a: L9 = 0xc
  L908e:
    9094: if (kv <=u 0x19) goto L909c
    9098: L11 = 0x1
  L909c:
    90a2: if (kv <=u 0x2a) goto L90b4
    90a6: L11 = 0x0
    90ac: L10 = 0x9
    90b0: L9 = 0x9
  L90b4:
    90ba: if (kv <=u 0x30) goto L90c6
    90be: L10 = 0x3
    90c2: L9 = 0x3
  L90c6:
    90cc: if (kv <=u 0x33) goto L90d8
    90d0: L10 = 0x2
    90d4: L9 = 0x2
  L90d8:
    90dc: afc.w = 0x800
    90e4: B7 = 0xffff
    90ea: L8 = 0x0
  L90ee:
    90f4: if (L8 <u 0x3) goto L90fa
    90f6: goto L92fa
  L90fa:
    9102: L12 = ofs3[r6l + r7]
    9108: if (ofs3[r6l + r7] != 0x8) goto L9154
    913a: r6 = mul32(A, ma232[((ofs3[r6l + r7]) + (ofs3[r6l + r7])) + ((ofs3[r6l + r7]) + (ofs3[r6l + r7]))].w, ma234[((ofs3[r6l + r7]) + (ofs3[r6l + r7])) + ((ofs3[r6l + r7]) + (ofs3[r6l + r7]))].w, ((L8 + L8) + (L8 + L8)) + r7)
    914a: ofs10[pop].w = r6 - pop
    914e: ofs8[pop].w = {r5h - hi(pop) -C:r5l - lo(pop) -C}
    9152: goto L919c
  L9154:
    9184: r6 = mul32(A, ma232[(r5l + r5l) + (r5l + r5l)].w, ma232[(r5l + r5l) + (r5l + r5l)].w, ma234[(r5l + r5l) + (r5l + r5l)].w, ma234[(r5l + r5l) + (r5l + r5l)].w, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7)
    9194: ofs10[pop].w = pop + r6
    9198: ofs8[pop].w = {hi(pop) + r5h +C:lo(pop) + r5l +C}
  L919c:
    91c6: r6 = mul32(ofs10[((L8 + L8) + (L8 + L8)) + r7].w, ?, ?, ?, ?, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7)
    91cc: ofs10[pop].w = r6
    91d0: ofs8[pop].w = r5
    920a: r6 = udiv32(ofs10[((L8 + L8) + (L8 + L8)) + r7].w, ?, ?, ?, ?, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7, ((L8 + L8) + (L8 + L8)) + r7)
    9210: ofs10[pop].w = r6
    9214: ofs8[pop].w = r5
    922e: ol_coarse.w = (ofs10[((L8 + L8) + (L8 + L8)) + r7].w) + ol_zero.w
    9232: r6 = calc_ol_strength((ofs10[((L8 + L8) + (L8 + L8)) + r7].w) + ol_zero.w, ?, ?, ?, ?, ?, ?, ?, ?)
    9242: r6 = wd_lookup((L8 + L8) + r7, ?, ?, ?, ?, (L8 + L8) + r7, (L8 + L8) + r7, (L8 + L8) + r7, (L8 + L8) + r7, (L8 + L8) + r7)
    9248: ofs24[pop].w = r6
    9260: if (ofs24[(L8 + L8) + r7].w >=u B8) goto L9286
    9280: ofs24[(L8 + L8) + r7].w = B8 - (ofs24[(L8 + L8) + r7].w)
    9284: goto L92a8
  L9286:
    92a4: ofs24[(L8 + L8) + r7].w = (ofs24[(L8 + L8) + r7].w) - B8
  L92a8:
    92bc: if (ofs24[(L8 + L8) + r7].w >=u B7) goto L92ec
    92cc: B7 = ofs24[(L8 + L8) + r7].w
    92e4: B3 = ofs10[((L8 + L8) + (L8 + L8)) + r7].w
    92e8: B2 = ofs8[((L8 + L8) + (L8 + L8)) + r7].w
  L92ec:
    92f2: L8 = L8 + 1
    92f6: goto L90ee
  L92fa:
    9304: ol_coarse.w = B3 + ol_zero.w
    9308: r6 = calc_ol_strength(B3 + ol_zero.w, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    931c: r6 = io_write({hi(ol_coarse.w):0xf0}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x4}, {hi(ol_coarse.w):0x24}, {hi(ol_coarse.w):0x24}, {hi(ol_coarse.w):0x24}, ol_coarse.w, ol_coarse.w, ol_coarse.w, ol_coarse.w, ol_coarse.w, ol_coarse.w)
    9336: r6 = io_write({hi(afc.w):0xf0}, {hi(afc.w):0x8}, {hi(afc.w):0x28}, afc.w)
    934a: r6 = send4(0x8900, ol_coarse.w)
    935a: r6 = send4(0x9000, afc.w)
    936e: r6 = send4(0x1f09, {0x0 | 0x1:B18l})
    9374: r6 = wd_calc_and_apply(r6)
    9388: r6 = timer_d_start(0x8f52, 0xa, 0x1)
  L9390:
    9394: sp op
    93a4: return

// ==== 93a6 cmd49_wobbler  callers: 70a8 6fb4 6104
    93b8: sp op
    93c0: if (L-1 == 0x1) goto L93c6
    93c2: goto L9530
  L93c6:
    93d4: L6 = ma13c[kv + kv].w
    93d8: L8 = 0x0
    93e2: if (mag_code >u 0x4e) goto L93e8
    93e4: goto L948e
    93e8: r6h = hi(ma13c[kv + kv].w)
    93e8: r6l = mag_code
  L93e8:
    93fc: L12 = rotl(rotl(rotl(r6l))) & 0x7
    9404: L11 = ma11c[r6l & 0x1f]
    9412: r6 = mul32(L6)
    941e: r6 = udiv32(r6)
    9426: L6 = r6
    942a: L8 = 0x0
    9434: L12 = L12 + 0xfe
    943c: L2 = 0x1
    9442: L4 = 0x0
  L9446:
    944a: if (L12 == 0) goto L9472
    945a: r6 = mul32(L2)
    945e: L2 = r6
    9462: L4 = r5
    946c: L12 = L12 - 1
    9470: goto L9446
  L9472:
    9482: r6 = udiv32(L6)
    9486: L6 = r6
    948a: L8 = r5
  L948e:
    949e: r6 = io_write({hi(L6):0xf0}, {hi(L6):0x9}, {hi(L6):0x28}, L6)
    94aa: focus_aid = 0x2
    94b0: L10 = 0xff
  L94b4:
    94b8: if (L10 == 0) goto L94c8
    94be: r6 = send2(0x4a02)
    94c2: L10 = r6l
    94c6: goto L94b4
  L94c8:
    94d8: r6 = io_write(0xf3, 0x88, 0x0, 0x4)
    94f2: r6 = io_write(0xf3, 0x88, 0x0, 0xf)
    950c: r6 = io_write(0xf0, 0x10, 0x0, 0x1e)
    9518: L10 = 0xff
  L951c:
    9520: if (L10 == 0) goto L9530
    9526: r6 = send2(0x4904)
    952a: L10 = r6l
    952e: goto L951c
  L9530:
    9534: if (L-1 != 0) goto L956e
    9538: focus_aid = 0x0
    954c: r6 = io_write(0xf3, 0x88, 0x0, 0x17)
    9566: r6 = timer_e_start(0x9582, 0x14, 0x1)
  L956e:
    9572: sp op
    9580: return

// ==== 9582 wobbler_stop  callers: NONE
    95a2: r6 = io_write(0xf3, 0x88, 0x0, 0x11)
    95bc: r6 = io_write(0xf0, 0x10, 0x0, 0x1e)
    95c8: L16 = 0xff
  L95ca:
    95cc: if (L16 == 0) goto L95da
    95d2: r6 = send2(0x4902)
    95d6: L16 = r6l
    95d8: goto L95ca
  L95da:
    95ea: return

// ==== 95ec cmd3e_flag  callers: NONE
    9600: if (w:A != 15872) goto L9610
    9604: kv_variant = 0x0
    960c: r6 = send2(0x3e80)
  L9610:
    9616: if (w:A != 15873) goto L9626
    961a: kv_variant = 0x1
    9622: r6 = send2(0x3e81)
  L9626:
    9634: return

// ==== 9636 cmd77  callers: 427e
    964e: if (Al == 0x20) goto L9654
    9652: if (Al != 0x22) goto L966c
  L9654:
    9658: P6DR = P6DR & 0x1f
    965c: blanked = 0x1
    9660: blank_lock = 0x1
    9668: r6 = send2(0x4704)
  L966c:
    9672: if (Al != 0x21) goto L967a
    9676: blank_lock = 0x0
  L967a:
    9680: if (Al != 0xd0) goto L96b8
    968e: r6 = io_write(0xf0, 0x14, 0x0, 0x0)
    969a: emp_mode = 0x0
    96a0: L16 = 0xff
  L96a4:
    96a8: if (L16 == 0) goto L96b8
    96ae: r6 = send2(0x77d2)
    96b2: L16 = r6l
    96b6: goto L96a4
  L96b8:
    96be: if (Al != 0xd1) goto L96fa
    96d0: r6 = io_write(0xf0, 0x14, 0x0, 0x80)
    96dc: emp_mode = 0x1
    96e2: L16 = 0xff
  L96e6:
    96ea: if (L16 == 0) goto L96fa
    96f0: r6 = send2(0x77d4)
    96f4: L16 = r6l
    96f8: goto L96e6
  L96fa:
    970c: return

// ==== 970e cal_during_start  callers: 54ee 5546 559e 55f6 564e 56a6 56fe 5752 57a6 57fa 5842 588a 58ee 5952 59b6 5a1a 5a7e 5ae2 5b46 5baa 5bf2 5c28 5c68 5ca8 5ce8 5d28 5d64 5da4 5de4 5e1e 5e54 5e8a 5eca 5f00 5f40 5f80 5fc0 6000 6040 6080 60c0 60f6 612c 6162 61e8
    9728: if (w:B6 <u 7680) goto L9792
    9732: if (w:B6 >u 7683) goto L9792
    9738: L17 = B1
    9740: if (B0l != 0) goto L9750
    974c: h_offset[L17] = B1l
  L9750:
    9756: if (B0l != 0x1) goto L9766
    9762: v_offset[L17] = B1l
  L9766:
    976c: if (B0l != 0x2) goto L977c
    9778: h_gain[L17] = B1l
  L977c:
    9782: if (B0l != 0x3) goto L9792
    978e: v_gain[L17] = B1l
  L9792:
    979a: if (w:B6 >=u 7689) goto L97a0
    979c: goto L988a
  L97a0:
    97a8: if (w:B6 <=u 7691) goto L97ae
    97aa: goto L988a
  L97ae:
    97c0: L17 = shlr(shlr(shlr(shlr(B1))))
    97c4: L18 = B1 & 0xf
    97c8: if (B1 & 0xf <u 0x4) goto L97ce
    97ca: goto L988a
  L97ce:
    97d4: if (L17 <u 0x6) goto L97da
    97d6: goto L988a
  L97da:
    97ee: L16 = {0x0 | B1l:B2 | 0x0}
    97f8: if (B0l != 0x8) goto L9818
    9802: r6l = L17
    9802: r6h = 0x0
    9802: r5l = 0x3
  L9802:
    9806: if (r5l - 1 != 0) goto L9802
    9814: h_pos[(r6 + r6) + (L18 + L18)].w = L16
  L9818:
    981e: if (B0l != 0x9) goto L983e
    9828: r6l = L17
    9828: r6h = 0x0
    9828: r5l = 0x3
  L9828:
    982c: if (r5l - 1 != 0) goto L9828
    983a: v_pos[(r6 + r6) + (L18 + L18)].w = L16
  L983e:
    9844: if (B0l != 0xa) goto L9864
    984e: r6l = L17
    984e: r6h = 0x0
    984e: r5l = 0x3
  L984e:
    9852: if (r5l - 1 != 0) goto L984e
    9860: h_size[(r6 + r6) + (L18 + L18)].w = L16
  L9864:
    986a: if (B0l != 0xb) goto L988a
    9874: r6l = L17
    9874: r6h = 0x0
    9874: r5l = 0x3
  L9874:
    9878: if (r5l - 1 != 0) goto L9874
    9886: v_size[(r6 + r6) + (L18 + L18)].w = L16
  L988a:
    989c: return

// ==== 989e cmd3d_rotated_shift  callers: NONE
    98bc: if (w:lo(A) & 0x0 == 15616) goto L98c2
    98be: r6l = lo(A) & 0x0
    98be: goto L99b4
  L98c2:
    98c6: shift_angle.w = B0
    98ce: if (w:B0 <=u 359) goto L98dc
    98d8: shift_angle.w = {hi(B0) + 0xfe +C:lo(B0) + 0x98}
  L98dc:
    98e0: shift_dir = Al
    98e6: if (Al.bit7 != 0) goto L9954
    98ea: if (Al.bit5 == 0) goto L990e
    98ec: r6 = rotated_shift_step({r6h:Al})
    98fa: L18 = 0x1aa
    9904: r6 = timer_b_start(0x99c8, 0x1aa, 0xff)
    990c: goto L9952
  L990e:
    991c: r6 = timer_b_start(0x99c8, 0x1, 0x0)
    9926: shift_wait = 0x1
    993a: r6 = timer_b_start(0x9f0c, 0x7d0, 0x1)
  L9942:
    9946: if (shift_wait == 0) goto L994a
    9948: goto L9942
  L994a:
    994e: r6 = send2(0x3dff)
  L9952:
    9952: goto L99b4
  L9954:
    9960: shift_a.w = 0x800
    9964: shift_b.w = 0x800
    9970: r6 = io_write(0x8f1, 0x845, 0x878, 0x800)
    998a: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
    999e: r6 = send4(0x8f00, shift_a.w)
    99ae: r6 = send4(0x8e00, shift_b.w)
  L99b4:
    99c6: return

// ==== 99c8 rotated_shift_step  callers: 98ec
    99da: sp op
    99e0: L10 = shift_angle.w
    99ea: if (mag_code <=u 0x7e) goto L9a00
    99f0: L8 = 0x3
    99f8: L6 = 0x9
    99fc: goto L9a94
    9a00: r6 = 0x9
  L9a00:
    9a02: if (r6l <=u 0x77) goto L9a16
    9a08: L8 = 0x6
    9a10: L6 = 0xf
    9a14: goto L9a94
    9a16: r6 = 0xf
  L9a16:
    9a18: if (r6l <=u 0x6e) goto L9a2c
    9a1e: L8 = 0x9
    9a26: L6 = 0x1b
    9a2a: goto L9a94
    9a2c: r6 = 0x1b
  L9a2c:
    9a2e: if (r6l <=u 0x66) goto L9a42
    9a34: L8 = 0x12
    9a3c: L6 = 0x33
    9a40: goto L9a94
    9a42: r6 = 0x33
  L9a42:
    9a44: if (r6l <=u 0x5e) goto L9a58
    9a4a: L8 = 0x1e
    9a52: L6 = 0x5a
    9a56: goto L9a94
    9a58: r6 = 0x5a
  L9a58:
    9a5a: if (r6l <=u 0x57) goto L9a6e
    9a60: L8 = 0x33
    9a68: L6 = 0x96
    9a6c: goto L9a94
    9a6e: r6 = 0x96
  L9a6e:
    9a70: if (r6l <=u 0x4e) goto L9a84
    9a76: L8 = 0x63
    9a7e: L6 = 0x12c
    9a82: goto L9a94
  L9a84:
    9a88: L8 = 0xc9
    9a90: L6 = 0x258
  L9a94:
    9a9a: if (shift_dir.bit4 == 0) goto L9aa4
    9aa0: L8 = L6
  L9aa4:
    9aac: r6 = udiv16(L8)
    9ab0: L8 = r6
    9abc: if (w:L10 <=u 90) goto L9ac2
    9abe: goto L9ba2
  L9ac2:
    9ac8: if (L10 >=s 0) goto L9ace
    9aca: goto L9ba2
  L9ace:
    9ae2: r6 = mul32(L8)
    9aec: r6 = udiv32(r6)
    9af0: A = r6
    9b0e: r6 = mul32(L8)
    9b18: r6 = udiv32(r6)
    9b1c: L12 = r6
    9b34: r6 = mul32(L8)
    9b3e: r6 = umod32(r6)
    9b46: if (w:r6l <u 5000) goto L9b4e
    9b4c: A = A + 1
  L9b4e:
    9b6a: r6 = mul32(L8)
    9b74: r6 = umod32(r6)
    9b7c: if (w:r6l <u 5000) goto L9b88
    9b84: L12 = L12 + 1
  L9b88:
    9b90: L2 = shift_a.w - A
    9b9e: L4 = L12 + shift_b.w
  L9ba2:
    9baa: if (w:L10 <=u 180) goto L9bb0
    9bac: goto L9c92
  L9bb0:
    9bb8: if (w:L10 >u 90) goto L9bbe
    9bba: goto L9c92
  L9bbe:
    9bda: r6 = mul32(L8)
    9be4: r6 = udiv32(r6)
    9be8: A = r6
    9bfe: r6 = mul32(L8)
    9c08: r6 = udiv32(r6)
    9c0c: L12 = r6
    9c2c: r6 = mul32(L8)
    9c36: r6 = umod32(r6)
    9c3e: if (w:r6l <u 5000) goto L9c46
    9c44: A = A + 1
  L9c46:
    9c5a: r6 = mul32(L8)
    9c64: r6 = umod32(r6)
    9c6c: if (w:r6l <u 5000) goto L9c78
    9c74: L12 = L12 + 1
  L9c78:
    9c80: L2 = A + shift_a.w
    9c8e: L4 = L12 + shift_b.w
  L9c92:
    9c9a: if (w:L10 <=u 270) goto L9ca0
    9c9c: goto L9d82
  L9ca0:
    9ca8: if (w:L10 >u 180) goto L9cae
    9caa: goto L9d82
  L9cae:
    9cc2: r6 = mul32(L8)
    9ccc: r6 = udiv32(r6)
    9cd0: A = r6
    9cee: r6 = mul32(L8)
    9cf8: r6 = udiv32(r6)
    9cfc: L12 = r6
    9d14: r6 = mul32(L8)
    9d1e: r6 = umod32(r6)
    9d26: if (w:r6l <u 5000) goto L9d2e
    9d2c: A = A + 1
  L9d2e:
    9d4a: r6 = mul32(L8)
    9d54: r6 = umod32(r6)
    9d5c: if (w:r6l <u 5000) goto L9d68
    9d64: L12 = L12 + 1
  L9d68:
    9d70: L2 = A + shift_a.w
    9d7e: L4 = shift_b.w - L12
  L9d82:
    9d8a: if (w:L10 <=u 360) goto L9d90
    9d8c: goto L9e72
  L9d90:
    9d98: if (w:L10 >u 270) goto L9d9e
    9d9a: goto L9e72
  L9d9e:
    9dba: r6 = mul32(L8)
    9dc4: r6 = udiv32(r6)
    9dc8: A = r6
    9dde: r6 = mul32(L8)
    9de8: r6 = udiv32(r6)
    9dec: L12 = r6
    9e0c: r6 = mul32(L8)
    9e16: r6 = umod32(r6)
    9e1e: if (w:r6l <u 5000) goto L9e26
    9e24: A = A + 1
  L9e26:
    9e3a: r6 = mul32(L8)
    9e44: r6 = umod32(r6)
    9e4c: if (w:r6l <u 5000) goto L9e58
    9e54: L12 = L12 + 1
  L9e58:
    9e60: L2 = shift_a.w - A
    9e6e: L4 = shift_b.w - L12
  L9e72:
    9e78: if (L4 <s 0) goto L9ed6
    9e82: if (w:L4 >=s 4096) goto L9ed6
    9e8a: if (L2 <s 0) goto L9ed6
    9e94: if (w:L2 >=s 4096) goto L9ed6
    9ea0: shift_b.w = L4
    9ea6: shift_a.w = L2
    9eb2: r6 = io_write({hi(L4):0xf1}, {hi(L4):0x45}, {hi(L4):0x78}, L4)
    9ecc: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):0x78}, shift_a.w)
  L9ed6:
    9ee0: r6 = send4(0x8f00, shift_a.w)
    9ef0: r6 = send4(0x8e00, shift_b.w)
    9efa: sp op
    9f0a: return

// ==== 9f0c rotated_shift_wait_over  callers: NONE
    9f1e: shift_wait = 0x0
    9f32: return

// ==== 9f34 cmd0e01_shift_both  callers: 4248
    9f4c: shift_a.w = B0
    9f50: shift_b.w = A
    9f5c: r6 = io_write({hi(A):0xf1}, {hi(A):0x45}, {r4h:0x78}, A)
    9f76: r6 = io_write({hi(shift_a.w):0xf1}, {hi(shift_a.w):0x44}, {hi(shift_a.w):r4l}, shift_a.w)
    9f8a: r6 = send4(0x8e00, shift_b.w)
    9f9a: r6 = send4(0x8f00, shift_a.w)
    9fae: return

// ==== 9fb0 cmd79_chamber_scope  callers: 428e
    9fc8: if (Al != 0x1) goto L9fd6
    9fca: P4DR.0 = 1
    9fd2: r6 = send2(0x7904)
  L9fd6:
    9fda: if (Al != 0) goto L9fe8
    9fdc: P4DR.0 = 0
    9fe4: r6 = send2(0x7902)
  L9fe8:
    9ffa: return
