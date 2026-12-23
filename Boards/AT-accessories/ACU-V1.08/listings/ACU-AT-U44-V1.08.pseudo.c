
// ==== 0104 reset vec_RESET  callers: NONE
    0108: r6 = lowlevel_init_stub(r6)
    010e: if (r6l == 0) goto L0114
    0110: r6 = init_ram({r6h:r6l})
  L0114:
    0114: r6 = main(r6)

// ==== 0118 init_ram  callers: 0110
    0120: r6 = clear_bytes(r6)
    012c: r6 = clear_bytes(r6)
    013c: r6 = copy_bytes(r6)
    014c: r6 = copy_bytes(r6)
    0158: r5 = 0x3d2c
  L0158:
    015a: if (r5 == r4) goto L0166
    0160: r6 = clear_bytes(r6)
    0164: goto L0158
  L0166:
    0172: r6 = copy_bytes(r6)
    0176: return

// ==== 0178 copy_bytes  callers: 013c 014c 0172
  L0178:
    017a: if (r1 == r0) goto L018e
    017e: *(r2) = *(r0)
    0182: goto L0178

// ==== 0184 clear_bytes  callers: 0120 012c 0160
  L0186:
    0188: if (r1 == r0) goto L018e
    018a: *--r1 = r2l
    018c: goto L0186
  L018e:
    018e: return

// ==== 0190 mul16_low  callers: 39be 39da
    01a2: return

// ==== 01a4 mul16  callers: 3a98 3ace 397a 399e 3830 35c2 35e6 3618 364c 2c38 2c56 2c92 2cb0 21a6 21c2 21fc 2218 2072 208e 20c8 20e4
    01f0: return

// ==== 01fe umod32_16  callers: 2c60 2cba 21cc 2222 2098 20ee
    01fe: r6 = udiv32_16(r6)
    0206: return

// ==== 0214 sdiv32_16  callers: 3aa2 3ad8 383a 3622 3656
    0216: r6 = sdiv_make_positive(r6)
    0218: r6 = udiv32_16(r6)
    0222: if (L2.bit7 == 0) goto L0234
    0234: r6l = not(r6l) + 0x1
    0234: r6h = not(r6h) + 0x0 +C
  L0234:
    0234: return

// ==== 026a sdiv_make_positive  callers: 0216
    026a: if (? >=s0: ?) goto L027c
  L027c:
    027e: if (r3h.bit7 == 0) goto L029e
    0298: B0 = {bnot(hi(B0),#7):lo(B0)}
  L029e:
    029e: return

// ==== 02ac udiv32_16  callers: 0218 3984 39a8 35cc 35f0 2c42 2c9c 01fe 21b0 2206 207c 20d2
    02ae: if (r3h != 0x0) goto L0314
    02b2: if (r3l != 0x0) goto L0314
    02b6: if (r4h != 0x0) goto L02d8
    02d6: return
    02d8: r5l = lo(({hi({r3h:r5h} /% r4l):r5l}) /% r4l)
    02d8: r6h = lo(({hi(({hi({r3h:r5h} /% r4l):r5l}) /% r4l):r6h}) /% r4l)
    02d8: r6l = lo(({hi(({hi(({hi({r3h:r5h} /% r4l):r5l}) /% r4l):r6h}) /% r4l):r6l}) /% r4l)
  L02d8:
  L02e4:
    02ee: if (rotxl(r4h) >=u 0) goto L02f6
    02f2: asm: andc #hfe,ccr
    02f4: r6l = rotxl(r6l)
    02f4: r5l = rotxl(r5l)
    02f4: goto L02fc
    02f6: r6l = rotxl(r6l)
    02f6: r6h = rotxl(r6h)
    02f6: r5l = rotxl(r5l)
  L02f6:
    02f8: if (r4 - r2 >=u 0) goto L02fc
  L02fc:
    02fe: if (r1l - 1 != 0) goto L02e4
    0312: return
    0314: r6l = not(rotxl(r6l))
    0314: r6h = not(rotxl(r6h))
    0314: r5l = not(rotxl(r5l))
  L0314:
  L0324:
    0336: if (w:w:{rotxl(r4h):rotxl(r4l)} - r2 >=u 0) goto L033e
    033e: r6l = rotxl(r6l)
    033e: r6h = rotxl(r6h)
  L033e:
    0340: if (r5l - 1 != 0) goto L0324
    0352: return

// ==== 0354 lowlevel_init_stub  callers: 0108
    0356: return

// ==== 035a tmr0_setup  callers: 2e78
    036c: TMR0_TCR = Al
    0372: TMR0_TCSR = B0l
    0378: TMR0_TCNT = B1l
    037e: TMR0_TCORA = B2l
    0384: TMR0_TCORB = B3l
    0394: return

// ==== 0396 tmr0a_start  callers: NONE
    03a8: L16 = 0x0
    03ae: if (B1 == 0) goto L03f2
    03b4: if (tmr0a_repeats.w == 0) goto L03bc
    03ba: if (w:tmr0a_repeats.w != 255) goto L03f0
  L03bc:
    03be: L16 = 0x1
    03c0: asm: orc #h80,ccr
    03c2: TMR0_TCR.6 = 0
    03c6: asm: andc #h7f,ccr
    03cc: tmr0a_period.w = B0
    03d4: tmr0a_tick.w = 0x1
    03dc: tmr0a_repeats.w = B1
    03e4: tmr0a_callback.w = A
    03ea: TMR0_TCNT = 0x0
    03ec: TMR0_TCR.6 = 1
  L03f0:
    03f0: goto L0404
  L03f2:
    03f4: L16 = 0x1
    03f8: tmr0a_repeats.w = 0x0
    03fc: asm: orc #h80,ccr
    03fe: TMR0_TCR.6 = 0
    0402: asm: andc #h7f,ccr
  L0404:
    0416: return

// ==== 0418 tmr0a_restart  callers: NONE
    042a: L16 = 0x0
    0430: if (B1 == 0) goto L0468
    0434: L16 = 0x1
    0436: asm: orc #h80,ccr
    0438: TMR0_TCR.6 = 0
    043c: asm: andc #h7f,ccr
    0442: tmr0a_period.w = B0
    044a: tmr0a_tick.w = 0x1
    0452: tmr0a_repeats.w = B1
    045a: tmr0a_callback.w = A
    0460: TMR0_TCNT = 0x0
    0462: TMR0_TCR.6 = 1
    0466: goto L047a
  L0468:
    046a: L16 = 0x1
    046e: tmr0a_repeats.w = 0x0
    0472: asm: orc #h80,ccr
    0474: TMR0_TCR.6 = 0
    0478: asm: andc #h7f,ccr
  L047a:
    048c: return

// ==== 048e tmr0a_irq vec_CMI0A  callers: NONE
    04a8: if (tmr0a_period.w >s tmr0a_tick.w) goto L04d8
    04ae: r6 = *tmr0a_callback.w(tmr0a_callback.w)
    04b8: if (w:tmr0a_repeats.w >=s 255) goto L04ce
    04c0: tmr0a_repeats.w = tmr0a_repeats.w - 1
    04c6: if (tmr0a_repeats.w - 1 != 0) goto L04ce
    04c8: asm: orc #h80,ccr
    04ca: TMR0_TCR.6 = 0
  L04ce:
    04d2: tmr0a_tick.w = 0x1
    04d6: goto L04de
  L04d8:
    04da: tmr0a_tick.w = r5 + 1
  L04de:
    04de: asm: orc #h80,ccr
    04e0: TMR0_TCSR.6 = 0
    04e4: asm: andc #h7f,ccr
    04f6: return

// ==== 04f8 tmr0b_start  callers: NONE
    050a: L16 = 0x0
    0510: if (B1 == 0) goto L0550
    0516: if (tmr0b_repeats.w == 0) goto L051e
    051c: if (w:tmr0b_repeats.w != 255) goto L054e
  L051e:
    0520: L16 = 0x1
    0522: asm: orc #h80,ccr
    0524: TMR0_TCR.7 = 0
    0528: asm: andc #h7f,ccr
    052e: tmr0b_period.w = B0
    0536: tmr0b_tick.w = 0x1
    053e: tmr0b_repeats.w = B1
    0546: tmr0b_callback.w = A
    054a: TMR0_TCR.7 = 1
  L054e:
    054e: goto L0562
  L0550:
    0552: L16 = 0x1
    0556: tmr0b_repeats.w = 0x0
    055a: asm: orc #h80,ccr
    055c: TMR0_TCR.7 = 0
    0560: asm: andc #h7f,ccr
  L0562:
    0574: return

// ==== 0576 tmr0b_restart  callers: NONE
    0588: L16 = 0x0
    058e: if (B1 == 0) goto L05c2
    0592: L16 = 0x1
    0594: asm: orc #h80,ccr
    0596: TMR0_TCR.7 = 0
    059a: asm: andc #h7f,ccr
    05a0: tmr0b_period.w = B0
    05a8: tmr0b_tick.w = 0x1
    05b0: tmr0b_repeats.w = B1
    05b8: tmr0b_callback.w = A
    05bc: TMR0_TCR.7 = 1
    05c0: goto L05d4
  L05c2:
    05c4: L16 = 0x1
    05c8: tmr0b_repeats.w = 0x0
    05cc: asm: orc #h80,ccr
    05ce: TMR0_TCR.7 = 0
    05d2: asm: andc #h7f,ccr
  L05d4:
    05e6: return

// ==== 05e8 tmr0b_irq vec_CMI0B  callers: NONE
    0602: if (tmr0b_period.w >s tmr0b_tick.w) goto L0628
    0608: r6 = *tmr0b_callback.w(tmr0b_callback.w)
    0612: if (w:tmr0b_repeats.w >=s 255) goto L061e
    061a: tmr0b_repeats.w = tmr0b_repeats.w - 1
  L061e:
    0622: tmr0b_tick.w = 0x1
    0626: goto L062e
  L0628:
    062a: tmr0b_tick.w = r5 + 1
  L062e:
    0632: if (tmr0b_repeats.w != 0) goto L063a
    0634: asm: orc #h80,ccr
    0636: TMR0_TCR.7 = 0
  L063a:
    063a: asm: orc #h80,ccr
    063c: TMR0_TCSR.7 = 0
    0640: asm: andc #h7f,ccr
    0652: return

// ==== 0654 tmr1_setup  callers: 2e98
    0666: TMR1_TCR = Al
    066c: TMR1_TCSR = B0l
    0672: TMR1_TCNT = B1l
    0678: TMR1_TCORA = B2l
    067e: TMR1_TCORB = B3l
    068e: return

// ==== 0690 tmr1a_start  callers: 307e
    06a2: L16 = 0x0
    06a8: if (B1 == 0) goto L06ec
    06ae: if (tmr1a_repeats.w == 0) goto L06b6
    06b4: if (w:tmr1a_repeats.w != 255) goto L06ea
  L06b6:
    06b6: asm: orc #h80,ccr
    06b8: TMR1_TCR.6 = 0
    06bc: asm: andc #h7f,ccr
    06c2: tmr1a_period.w = B0
    06ca: tmr1a_tick.w = 0x1
    06d2: tmr1a_repeats.w = B1
    06da: tmr1a_callback.w = A
    06e0: TMR1_TCNT = 0x0
    06e2: TMR1_TCR.6 = 1
    06e8: L16 = 0x1
  L06ea:
    06ea: goto L06fe
  L06ec:
    06ee: tmr1a_repeats.w = 0x0
    06f2: asm: orc #h80,ccr
    06f4: TMR1_TCR.6 = 0
    06f8: asm: andc #h7f,ccr
    06fc: L16 = 0x1
  L06fe:
    0710: return

// ==== 0712 tmr1a_restart  callers: NONE
    0724: L16 = 0x0
    072a: if (B1 == 0) goto L0762
    072c: asm: orc #h80,ccr
    072e: TMR1_TCR.6 = 0
    0732: asm: andc #h7f,ccr
    0738: tmr1a_period.w = B0
    0740: tmr1a_tick.w = 0x1
    0748: tmr1a_repeats.w = B1
    0750: tmr1a_callback.w = A
    0756: TMR1_TCNT = 0x0
    0758: TMR1_TCR.6 = 1
    075e: L16 = 0x1
    0760: r6l = 0x1
    0760: goto L0774
  L0762:
    0764: tmr1a_repeats.w = 0x0
    0768: asm: orc #h80,ccr
    076a: TMR1_TCR.6 = 0
    076e: asm: andc #h7f,ccr
    0772: L16 = 0x1
    0774: r6h = 0x0
    0774: r6l = 0x1
  L0774:
    0784: return

// ==== 0786 tmr1a_irq vec_CMI1A  callers: NONE
    07a0: if (tmr1a_period.w >s tmr1a_tick.w) goto L07d0
    07a6: r6 = *tmr1a_callback.w(tmr1a_callback.w)
    07b0: if (w:tmr1a_repeats.w >=s 255) goto L07c6
    07b8: tmr1a_repeats.w = tmr1a_repeats.w - 1
    07be: if (tmr1a_repeats.w - 1 != 0) goto L07c6
    07c0: asm: orc #h80,ccr
    07c2: TMR1_TCR.6 = 0
  L07c6:
    07ca: tmr1a_tick.w = 0x1
    07ce: goto L07d6
  L07d0:
    07d2: tmr1a_tick.w = r5 + 1
  L07d6:
    07d6: asm: orc #h80,ccr
    07d8: TMR1_TCSR.6 = 0
    07dc: asm: andc #h7f,ccr
    07ee: return

// ==== 07f0 tmr1b_start  callers: NONE
    0802: L16 = 0x0
    0808: if (B1 == 0) goto L084c
    080e: if (tmr1b_repeats.w == 0) goto L0816
    0814: if (w:tmr1b_repeats.w != 255) goto L084a
  L0816:
    0816: asm: orc #h80,ccr
    0818: TMR1_TCR.7 = 0
    081c: asm: andc #h7f,ccr
    0822: tmr1b_period.w = B0
    082a: tmr1b_tick.w = 0x1
    0832: tmr1b_repeats.w = B1
    083a: tmr1b_callback.w = A
    0840: TMR1_TCNT = 0x0
    0842: TMR1_TCR.7 = 1
    0848: L16 = 0x1
  L084a:
    084a: goto L085e
  L084c:
    084e: tmr1b_repeats.w = 0x0
    0852: asm: orc #h80,ccr
    0854: TMR1_TCR.7 = 0
    0858: asm: andc #h7f,ccr
    085c: L16 = 0x1
  L085e:
    0870: return

// ==== 0872 tmr1b_restart  callers: NONE
    0884: L16 = 0x0
    088a: if (B1 == 0) goto L08c2
    088c: asm: orc #h80,ccr
    088e: TMR1_TCR.7 = 0
    0892: asm: andc #h7f,ccr
    0898: tmr1b_period.w = B0
    08a0: tmr1b_tick.w = 0x1
    08a8: tmr1b_repeats.w = B1
    08b0: tmr1b_callback.w = A
    08b6: TMR1_TCNT = 0x0
    08b8: TMR1_TCR.7 = 1
    08be: L16 = 0x1
    08c0: r6l = 0x1
    08c0: goto L08d4
  L08c2:
    08c4: tmr1b_repeats.w = 0x0
    08c8: asm: orc #h80,ccr
    08ca: TMR1_TCR.7 = 0
    08ce: asm: andc #h7f,ccr
    08d2: L16 = 0x1
    08d4: r6h = 0x0
    08d4: r6l = 0x1
  L08d4:
    08e4: return

// ==== 08e6 tmr1b_irq vec_CMI1B  callers: NONE
    0900: if (tmr1b_period.w >s tmr1b_tick.w) goto L0930
    0906: r6 = *tmr1b_callback.w(tmr1b_callback.w)
    0910: if (w:tmr1b_repeats.w >=s 255) goto L0926
    0918: tmr1b_repeats.w = tmr1b_repeats.w - 1
    091e: if (tmr1b_repeats.w - 1 != 0) goto L0926
    0920: asm: orc #h80,ccr
    0922: TMR1_TCR.7 = 0
  L0926:
    092a: tmr1b_tick.w = 0x1
    092e: goto L0936
  L0930:
    0932: tmr1b_tick.w = r5 + 1
  L0936:
    0936: asm: orc #h80,ccr
    0938: TMR1_TCSR.7 = 0
    093c: asm: andc #h7f,ccr
    094e: return

// ==== 0950 frt_setup  callers: 2ec6
    0962: FRT_TIER = Al
    0968: FRT_TCSR = B0l
    096e: FRCH.w = B1
    0972: FRT_TOCR.4 = 0
    097a: OCRH.w = B2
    097e: FRT_TOCR.4 = 1
    0986: OCRH.w = B3
    098e: FRT_TCR = B4l
    0994: FRT_TOCR = B5l
    09a4: return

// ==== 09a6 frt_a_start  callers: NONE
    09b8: L16 = 0x0
    09be: if (B1 == 0) goto L0a04
    09c4: if (frt_a_repeats.w == 0) goto L09cc
    09ca: if (w:frt_a_repeats.w != 255) goto L0a02
  L09cc:
    09cc: asm: orc #h80,ccr
    09ce: FRT_TIER.3 = 0
    09d2: asm: andc #h7f,ccr
    09d8: frt_a_period.w = B0
    09e0: frt_a_tick.w = 0x1
    09e8: frt_a_repeats.w = B1
    09f0: frt_a_callback.w = A
    09f6: FRCH.w = 0x0
    09fa: FRT_TIER.3 = 1
    0a00: L16 = 0x1
  L0a02:
    0a02: goto L0a16
  L0a04:
    0a06: frt_a_repeats.w = 0x0
    0a0a: asm: orc #h80,ccr
    0a0c: FRT_TIER.3 = 0
    0a10: asm: andc #h7f,ccr
    0a14: L16 = 0x1
  L0a16:
    0a28: return

// ==== 0a2a frt_a_restart  callers: NONE
    0a3c: L16 = 0x0
    0a42: if (B1 == 0) goto L0a7c
    0a44: asm: orc #h80,ccr
    0a46: FRT_TIER.3 = 0
    0a4a: asm: andc #h7f,ccr
    0a50: frt_a_period.w = B0
    0a58: frt_a_tick.w = 0x1
    0a60: frt_a_repeats.w = B1
    0a68: frt_a_callback.w = A
    0a6e: FRCH.w = 0x0
    0a72: FRT_TIER.3 = 1
    0a78: L16 = 0x1
    0a7a: r6l = 0x1
    0a7a: goto L0a8e
  L0a7c:
    0a7e: frt_a_repeats.w = 0x0
    0a82: asm: orc #h80,ccr
    0a84: FRT_TIER.3 = 0
    0a88: asm: andc #h7f,ccr
    0a8c: L16 = 0x1
    0a8e: r6h = 0x0
    0a8e: r6l = 0x1
  L0a8e:
    0a9e: return

// ==== 0aa0 frt_a_irq vec_OCIA  callers: NONE
    0aba: if (frt_a_period.w >s frt_a_tick.w) goto L0aea
    0ac0: r6 = *frt_a_callback.w(frt_a_callback.w)
    0aca: if (w:frt_a_repeats.w >=s 255) goto L0ae0
    0ad2: frt_a_repeats.w = frt_a_repeats.w - 1
    0ad8: if (frt_a_repeats.w - 1 != 0) goto L0ae0
    0ada: asm: orc #h80,ccr
    0adc: FRT_TIER.3 = 0
  L0ae0:
    0ae4: frt_a_tick.w = 0x1
    0ae8: goto L0af0
  L0aea:
    0aec: frt_a_tick.w = r5 + 1
  L0af0:
    0af0: asm: orc #h80,ccr
    0af2: FRT_TCSR.3 = 0
    0af6: asm: andc #h7f,ccr
    0b08: return

// ==== 0b0a frt_b_start  callers: NONE
    0b1c: L16 = 0x0
    0b22: if (B1 == 0) goto L0b62
    0b28: if (frt_b_repeats.w == 0) goto L0b30
    0b2e: if (w:frt_b_repeats.w != 255) goto L0b60
  L0b30:
    0b30: asm: orc #h80,ccr
    0b32: FRT_TIER.2 = 0
    0b36: asm: andc #h7f,ccr
    0b3c: frt_b_period.w = B0
    0b44: frt_b_tick.w = 0x1
    0b4c: frt_b_repeats.w = B1
    0b54: frt_b_callback.w = A
    0b58: FRT_TIER.2 = 1
    0b5e: L16 = 0x1
  L0b60:
    0b60: goto L0b74
  L0b62:
    0b64: frt_b_repeats.w = 0x0
    0b68: asm: orc #h80,ccr
    0b6a: FRT_TIER.2 = 0
    0b6e: asm: andc #h7f,ccr
    0b72: L16 = 0x1
  L0b74:
    0b86: return

// ==== 0b88 frt_b_restart  callers: NONE
    0b9a: L16 = 0x0
    0ba0: if (B1 == 0) goto L0bd4
    0ba2: asm: orc #h80,ccr
    0ba4: FRT_TIER.2 = 0
    0ba8: asm: andc #h7f,ccr
    0bae: frt_b_period.w = B0
    0bb6: frt_b_tick.w = 0x1
    0bbe: frt_b_repeats.w = B1
    0bc6: frt_b_callback.w = A
    0bca: FRT_TIER.2 = 1
    0bd0: L16 = 0x1
    0bd2: r6l = 0x1
    0bd2: goto L0be6
  L0bd4:
    0bd6: frt_b_repeats.w = 0x0
    0bda: asm: orc #h80,ccr
    0bdc: FRT_TIER.2 = 0
    0be0: asm: andc #h7f,ccr
    0be4: L16 = 0x1
    0be6: r6h = 0x0
    0be6: r6l = 0x1
  L0be6:
    0bf6: return

// ==== 0bf8 frt_b_irq vec_OCIB  callers: NONE
    0c12: if (frt_b_period.w >s frt_b_tick.w) goto L0c42
    0c18: r6 = *frt_b_callback.w(frt_b_callback.w)
    0c22: if (w:frt_b_repeats.w >=s 255) goto L0c38
    0c2a: frt_b_repeats.w = frt_b_repeats.w - 1
    0c30: if (frt_b_repeats.w - 1 != 0) goto L0c38
    0c32: asm: orc #h80,ccr
    0c34: FRT_TIER.2 = 0
  L0c38:
    0c3c: frt_b_tick.w = 0x1
    0c40: goto L0c48
  L0c42:
    0c44: frt_b_tick.w = r5 + 1
  L0c48:
    0c48: asm: orc #h80,ccr
    0c4a: FRT_TCSR.2 = 0
    0c4e: asm: andc #h7f,ccr
    0c60: return

// ==== 0c62 tx_free  callers: 18ea
    0c7a: if (tx_read <=u tx_write) goto L0c82
    0c7e: A = tx_read - tx_write
    0c80: r6l = tx_read - tx_write
    0c80: goto L0c8a
    0c82: r6l = tx_read - tx_write
    0c82: r5l = tx_write
  L0c82:
    0c88: A = 0x20 - (r5l - r6l)
    0c8a: r6l = 0x20 - (r5l - r6l)
  L0c8a:
    0c8c: if (r6l != 0) goto L0c92
    0c90: A = 0x20
  L0c92:
    0c96: if (A <u 0x2) goto L0c9e
    0c9a: A = A + 0xfe
    0c9c: r6l = A + 0xfe
    0c9c: goto L0ca2
  L0c9e:
    0ca0: A = 0x0
    0ca2: r6l = 0x0
  L0ca2:
    0cb0: return

// ==== 0cb2 rx_empty  callers: 2f48 0cfc 2fa2 2fca 2ff0 3016 303c 26ba
    0cc2: A = 0xff
    0cce: if (rx_read == rx_write) goto L0cd4
    0cd2: A = 0x0
  L0cd4:
    0ce4: return

// ==== 0ce6 rx_get  callers: 2f56 2fb0 2fd8 2ffe 3024 304a 26cc
    0cfa: L18 = 0x0
    0cfc: r6 = rx_empty({r6h:0x0})
    0d00: L17 = r6l
    0d06: if (r6l == 0) goto L0d0c
    0d08: goto L0dce
  L0d0c:
    0d16: L17 = rx_ring[rx_read]
  L0d1a:
    0d22: if (L18 >=u L17) goto L0d5e
    0d2e: if (rx_read == rx_write) goto L0d5e
    0d32: rx_read = rx_read + 1
    0d38: if (rx_read + 1 != 0x20) goto L0d40
    0d3c: rx_read = 0x0
  L0d40:
    0d54: *({hi(A) + 0x0 +C:lo(A) + L18}) = rx_ring[rx_read]
    0d5a: L18 = L18 + 1
    0d5c: goto L0d1a
  L0d5e:
    0d64: rx_read = rx_read + 1
    0d6a: if (rx_read + 1 != 0x20) goto L0d72
    0d6e: rx_read = 0x0
  L0d72:
    0d74: L18 = 0x1
    0d78: L16 = 0x0
  L0d7c:
    0d84: if (L18 >u L17) goto L0dcc
    0db6: ofs8[(L16 + L16) + A].w = {(mffff[{hi(A) + 0x0 +C:lo(A) + L18}]) | 0x0:0x0 | (*({hi(A) + 0x0 +C:lo(A) + L18}))}
    0dbe: L18 = L18 + 0x2
    0dc6: L16 = L16 + 1
    0dca: goto L0d7c
  L0dcc:
    0dcc: goto L0e10
  L0dce:
    0dd0: L18 = 0x0
  L0dd2:
    0dd6: if (L18 >u 0x8) goto L0dee
    0de4: *({hi(A) + 0x0 +C:lo(A) + L18}) = 0x0
    0dea: L18 = L18 + 1
    0dec: goto L0dd2
  L0dee:
    0df0: L18 = 0x0
  L0df2:
    0df6: if (L18 >u 0x4) goto L0e10
    0e04: ofs8[(L18 + L18) + A].w = 0x0
    0e0c: L18 = L18 + 1
    0e0e: goto L0df2
  L0e10:
    0e26: return

// ==== 0e28 send_word  callers: 32de 32e6 3326 333a 3476 34d2 34f0 29ca 2a04 2a3e 3350 31b8 31c8 3208 3218 3220 3108 30bc 2b00 2d54 2dda 2e14 2aa6 2acc 2ab6 2abe 2b44 1fee 2002 2950 295a 2812 2860
    0e3e: L17 = A
    0e46: L16 = Al
    0e52: r6 = queue_message({hi(r7 + 1):0x2}, r7 + 1)
    0e58: L18 = r6l
    0e6c: return

// ==== 0e6e bus_setup  callers: 26b2
    0e7c: asm: orc #h80,ccr
    0e82: own_address = Al
    0e88: next_address = 0x0
    0e8e: SMR0 = 0x2
    0e92: BRR0 = 0x1
    0e98: if (SSR0 & 0xf8 == 0) goto L0ea4
    0e9c: Al = RDR0
    0ea2: SSR0 = 0x87
  L0ea4:
    0ea6: rx_write_pending = 0x0
    0eaa: tx_read_pending = 0x0
    0eae: rx_read = 0x0
    0eb2: rx_write = 0x0
    0eb6: tx_read = 0x0
    0eba: tx_write = 0x0
    0ec0: rx_length = 0xff
    0ec6: bus_state = 0xfa
    0ed0: if (own_address != 0x20) goto L0ee6
    0ed8: P6DR = (P6DR & 0xfc) | 0x1
    0edc: tx_mode = 0x0
    0ee0: bus_count = 0x0
    0ee4: goto L0ef6
  L0ee6:
    0eea: P6DR = P6DR & 0xfc
    0eee: tx_mode = 0x1
    0ef2: bus_count = 0x1
  L0ef6:
    0ef8: SCR0 = 0xf0
    0efa: asm: andc #h7f,ccr
    0f0a: return

// ==== 0f0c empty_0f0c  callers: NONE
    0f28: return

// ==== 0f2a bus_tx_irq vec_TXI0  callers: NONE
    0f3c: L16 = 0x0
    0f3e: SCR0.7 = 0
    0f46: if (tx_mode != 0) goto L0f4c
    0f48: goto L103e
  L0f4c:
    0f50: P6DR = P6DR & 0xfc
    0f52: SCR0.4 = 1
    0f5c: bus_count = bus_count - 1
    0f62: if (bus_count - 1 == 0) goto L0f68
    0f64: goto L1032
  L0f68:
    0f6a: tx_mode = 0x0
    0f74: if (bus_state != 0xf0) goto L0f88
    0f7a: tx_read = tx_read_pending
    0f80: bus_state = 0xfc
    0f84: goto L101e
    0f88: r6l = 0xfc
  L0f88:
    0f8a: if (r6l != 0xfe) goto L0f96
    0f8e: bus_state = 0xfa
    0f92: goto L101e
    0f96: r6l = 0xfa
  L0f96:
    0f98: if (r6l != 0xf3) goto L0fbe
    0fa0: retry_count = retry_count + 1
    0fa6: if (retry_count + 1 <=u 0xa) goto L0fb6
    0faa: bus_state = 0xfa
    0fb0: retry_count = 0x1
    0fb4: goto L0fbc
  L0fb6:
    0fb8: bus_state = 0xfc
  L0fbc:
    0fbc: goto L101e
  L0fbe:
    0fc0: if (r6l != 0xfb) goto L1004
    0fc8: if (next_address <=u 0x5f) goto L0fe4
    0fcc: bus_state = 0xfe
    0fd2: next_address = 0x0
    0fd8: retry_count = 0x1
    0fde: tx_index = 0x0
    0fe2: goto L1002
    0fe4: r6l = 0x0
  L0fe4:
    0fe6: if (r6l != 0) goto L1002
    0fea: tx_checksum = 0xff
    0ff0: bus_state = 0xfa
    0ff6: next_address = 0x0
    0ffa: tx_index = 0x0
    0ffe: tx_read_pending = 0x0
  L1002:
    1002: goto L101e
  L1004:
    1006: tx_checksum = 0xff
    100c: bus_state = 0xfa
    1012: next_address = 0x0
    1016: tx_index = 0x0
    101a: tx_read_pending = 0x0
  L101e:
    1020: rx_length = 0xff
    1028: rx_write_pending = rx_write
    102e: rx_checksum = 0x0
  L1032:
    1034: TDR0 = L16
    1036: SCR0.7 = 1
    103a: goto L132e
  L103e:
    1042: if (bus_count != 0) goto L1064
    1044: SCR0.4 = 0
    104a: item_state = 0x0
    1054: bus_count = bus_count + 1
    105a: TDR0 = L16
    105c: SCR0.7 = 1
    1060: goto L132e
    1064: r6l = L16
  L1064:
    1066: if (r6l >u 0x2) goto L106c
    1068: goto L122e
  L106c:
    106e: if (r6l <=u 0x3) goto L1074
    1070: goto L122e
  L1074:
    107a: P6DR = (P6DR & 0xfc) | 0x1
    1082: if (bus_state != 0xfe) goto L10e6
    108e: L16 = board_list[tx_index]
    1098: tx_checksum = board_list[tx_index]
    10a4: if (board_list[tx_index] != 0) goto L10be
    10a8: L16 = 0xfe
    10ac: bus_state = 0xfc
    10b2: bus_count = 0x0
    10b8: retry_count = 0x1
    10bc: goto L10e2
  L10be:
    10c2: if (item_state != 0) goto L10d8
    10ca: bus_count = bus_count - 1
    10d4: tx_index = tx_index + 1
  L10d8:
    10de: item_state = item_state + 1
  L10e2:
    10e2: goto L1218
  L10e6:
    10e8: if (r6l != 0xfb) goto L1146
    10ee: if (item_state != 0) goto L1100
    10f6: bus_count = bus_count - 1
    10fc: L16 = 0xfb
    10fe: goto L1138
  L1100:
    110a: if (board_list[tx_index] != 0) goto L1128
    1112: L16 = next_address + 0x21
    111a: next_address = next_address + 1
    1120: if (next_address + 1 <=u 0x5f) goto L1126
    1124: L16 = 0xfd
  L1126:
    1126: goto L1138
  L1128:
    1130: L16 = board_list[r6l]
    1134: tx_index = r6l + 1
  L1138:
    113e: item_state = item_state + 1
    1142: goto L1218
    1146: r6l = item_state + 1
  L1146:
    1148: if (r6l == 0xfd) goto L114e
    114c: if (r6l != 0xf5) goto L1158
  L114e:
    1152: L16 = own_address
    1154: goto L1218
    1158: r6l = own_address
  L1158:
    115a: if (r6l != 0xfa) goto L1164
    115e: L16 = 0xfa
    1160: goto L1218
    1164: r6l = 0xfa
  L1164:
    1166: if (r6l != 0xfc) goto L1172
    116c: L16 = next_address
    116e: goto L1218
    1172: r6l = next_address
  L1172:
    1174: if (r6l == 0xf1) goto L117a
    1176: goto L1210
  L117a:
    1180: bus_count = bus_count - 1
    1188: if (item_state != 0) goto L11aa
    118c: L16 = 0xf1
    119a: tx_index = tx_ring[tx_read] + 0x2
    119e: tx_read_pending = tx_read
    11a4: rx_checksum = 0x0
    11a8: goto L11fa
  L11aa:
    11ae: if (tx_index == 0) goto L11e4
    11c0: rx_checksum = tx_ring[tx_read_pending] + rx_checksum
    11cc: L16 = tx_ring[tx_read_pending]
    11d4: tx_read_pending = tx_read_pending + 1
    11da: if (tx_read_pending + 1 <u 0x20) goto L11e2
    11de: tx_read_pending = 0x0
  L11e2:
    11e2: goto L11fa
  L11e4:
    11ee: L16 = 0x0 - rx_checksum
    11f6: bus_count = bus_count + 1
  L11fa:
    1200: item_state = item_state + 1
    120a: tx_index = tx_index - 1
    120e: goto L1218
    1210: r6l = tx_index - 1
  L1210:
    1212: if (r6l != 0xf9) goto L1218
    1216: L16 = 0xf9
  L1218:
    121e: bus_count = bus_count + 1
    1224: TDR0 = L16
    1226: SCR0.7 = 1
    122a: goto L132e
    122e: r6l = L16
  L122e:
    1230: bus_count = r6l + 1
    1236: if (r6l + 1 >u 0x5) goto L123c
    1238: goto L1326
  L123c:
    1240: P6DR = P6DR & 0xfc
    1248: if (bus_state != 0xfa) goto L12a8
    1250: if (own_address != 0x20) goto L1290
    1254: bus_count = 0x0
    1258: tx_mode = 0x0
    1260: if (retry_count != 0) goto L1270
    1264: bus_state = 0xfb
    126a: tx_index = 0x1
    126e: goto L128e
    1270: r6l = 0x1
  L1270:
    1272: retry_count = r6l + 1
    1278: if (r6l + 1 <=u 0xa) goto L1282
    127c: retry_count = 0x0
    1280: goto L128e
  L1282:
    1284: bus_state = 0xfe
    128a: tx_index = 0x0
  L128e:
    128e: goto L129c
  L1290:
    1292: tx_mode = 0x1
    1298: bus_count = 0x66
  L129c:
    129e: next_address = 0x0
    12a2: SCR0.7 = 1
    12a6: goto L1320
    12a8: r6l = 0x0
  L12a8:
    12aa: if (r6l != 0xfb) goto L12be
    12ae: bus_count = 0xc
    12b4: tx_mode = 0x1
    12b8: SCR0.7 = 1
    12bc: goto L1320
    12be: r6l = 0x1
  L12be:
    12c0: if (r6l != 0xfe) goto L12d4
    12c4: bus_count = 0x34
    12ca: tx_mode = 0x1
    12ce: SCR0.7 = 1
    12d2: goto L1320
    12d4: r6l = 0x1
  L12d4:
    12d6: if (r6l != 0xfc) goto L12f0
    12da: bus_state = 0xf3
    12e0: tx_mode = 0x1
    12e6: bus_count = 0xc
    12ea: SCR0.7 = 1
    12ee: goto L1320
    12f0: r6l = 0xc
  L12f0:
    12f2: if (r6l != 0xf1) goto L130c
    12f6: bus_count = 0xc
    12fc: bus_state = 0xf0
    1302: tx_mode = 0x1
    1306: SCR0.7 = 1
    130a: goto L1320
    130c: r6l = 0x1
  L130c:
    130e: if (r6l != 0xf9) goto L131c
    1312: bus_state = 0xf3
    1316: SCR0.4 = 1
    131a: goto L1320
  L131c:
    131c: SCR0.4 = 1
  L1320:
    1322: TDR0 = L16
    1324: goto L132e
  L1326:
    1328: TDR0 = L16
    132a: SCR0.7 = 1
  L132e:
    132e: asm: orc #h80,ccr
    1330: SSR0.7 = 0
    1334: asm: andc #h7f,ccr
    1346: return

// ==== 1348 bus_rx_irq vec_ERI0  callers: NONE
    135e: rx_ring[rx_write_pending] = RDR0
    1366: if (SSR0 & 0x38 == 0) goto L1380
    136c: SSR0 = SSR0 & 0xc7
    1374: rx_write_pending = rx_write
    137c: rx_ring[rx_write] = 0x0
  L1380:
    1380: SSR0.6 = 0
    1392: rx_checksum = rx_ring[{r6h:rx_write_pending}] + rx_checksum
    139a: if (tx_mode == 0) goto L13a6
    13a2: bus_count = bus_count + 1
  L13a6:
    13b0: if (rx_write_pending == rx_write) goto L13b6
    13b2: goto L172a
  L13b6:
    13bc: if (rx_length == 0xff) goto L13c2
    13be: goto L172a
  L13c2:
    13ca: if (rx_ring[{r6h:rx_write_pending}] != 0) goto L13d0
    13cc: goto L172a
  L13d0:
    13d2: rx_checksum = 0x0
    13d8: bus_count = 0x34
    13de: tx_mode = 0x1
    13ec: if (rx_ring[{r6h:rx_write_pending}] != 0xfa) goto L143e
    13f4: if (bus_state == 0xf4) goto L143e
    13f8: next_address = 0x0
    13fc: tx_index = 0x0
    1400: tx_read_pending = 0x0
    140a: if (own_address != 0x20) goto L1426
    140e: bus_count = 0x0
    1412: tx_mode = 0x0
    1418: bus_state = 0xfa
    141e: TDR0 = 0x0
    1420: SCR0.7 = 1
    1424: goto L143a
  L1426:
    142a: if (retry_count != 0) goto L1434
    142e: bus_state = 0xf5
    1432: goto L143a
  L1434:
    1436: bus_state = 0xfd
  L143a:
    143a: goto L172a
  L143e:
    1444: if (bus_state != 0xf3) goto L149e
    1454: if (rx_ring[{r6h:rx_write_pending}] != own_address) goto L1482
    1460: if (tx_read != tx_write) goto L146a
    1464: bus_state = 0xfc
    1468: goto L1470
  L146a:
    146c: bus_state = 0xf1
  L1470:
    1472: bus_count = 0x0
    1476: tx_mode = 0x0
    147a: TDR0 = 0x0
    147c: SCR0.7 = 1
    1480: goto L1494
  L1482:
    148c: if (rx_ring[{r6h:rx_write_pending}] != 0xf1) goto L1494
    1490: bus_state = 0xf4
  L1494:
    1496: retry_count = 0x1
    149a: goto L172a
    149e: r6l = 0x1
  L149e:
    14a0: if (r6l != 0xfd) goto L1504
    14b0: if (rx_ring[{r6h:rx_write_pending}] != own_address) goto L14d4
    14bc: if (tx_read_pending == own_address) goto L14d2
    14c0: bus_count = 0x0
    14c4: tx_mode = 0x0
    14c8: tx_read_pending = own_address
    14cc: TDR0 = 0x0
    14ce: SCR0.7 = 1
  L14d2:
    14d2: goto L1500
  L14d4:
    14de: if (rx_ring[{r6h:rx_write_pending}] != 0xfe) goto L14e8
    14e2: bus_state = 0xf3
    14e6: goto L1500
  L14e8:
    14f2: if (tx_read_pending == own_address) goto L1500
    14fc: next_address = rx_ring[{r6h:rx_write_pending}]
  L1500:
    1500: goto L172a
  L1504:
    1506: if (r6l != 0xf5) goto L1576
    1512: if (rx_ring[{r6h:rx_write_pending}] != 0xfb) goto L1524
    151a: if (tx_index == 0xfd) goto L1524
    151e: tx_index = 0xfb
    1522: goto L155a
  L1524:
    152a: if (tx_index != 0xfb) goto L155a
    152e: tx_index = 0x0
    1540: if (rx_ring[{r6h:rx_write_pending}] != own_address) goto L155a
    1544: bus_count = 0x0
    1548: tx_mode = 0x0
    154e: tx_index = 0xfd
    1554: TDR0 = 0x0
    1556: SCR0.7 = 1
  L155a:
    1564: if (rx_ring[{r6h:rx_write_pending}] != 0xfd) goto L1572
    1568: bus_state = 0xfd
    156e: retry_count = 0x1
  L1572:
    1572: goto L172a
  L1576:
    1578: if (r6l != 0xfb) goto L15e4
    157e: if (next_address == 0) goto L15b8
    1594: if ({r6h:rx_ring[{r6h:rx_write_pending}]} != {0x0 + 0x0 +C:next_address + 0x20}) goto L15b6
    15a4: board_list[{r6h:tx_index}] = rx_ring[rx_write_pending]
    15ac: tx_index = tx_index + 1
    15b2: board_list[tx_index + 1] = 0x0
  L15b6:
    15b6: goto L15d6
  L15b8:
    15ca: if (item_state[{r6h:tx_index}] == rx_ring[{r6h:rx_write_pending}]) goto L15d6
    15d2: tx_index = tx_index - 1
  L15d6:
    15d8: bus_count = 0x0
    15dc: tx_mode = 0x0
    15e0: goto L172a
    15e4: r6l = 0x0
  L15e4:
    15e6: if (r6l != 0xf0) goto L15fc
    15ea: bus_state = 0xfc
    15f0: bus_count = 0x0
    15f4: tx_mode = 0x0
    15f8: goto L172a
    15fc: r6l = 0x0
  L15fc:
    15fe: if (r6l != 0xf4) goto L162a
    160a: rx_left = rx_ring[{r6h:rx_write_pending}] + 0x1
    1616: rx_length = rx_ring[rx_write_pending]
    1622: rx_checksum = rx_ring[rx_write_pending] + rx_checksum
    1626: goto L172a
    162a: r6l = rx_ring[rx_write_pending] + rx_checksum
    162a: r6h = rx_ring[rx_write_pending]
  L162a:
    162c: if (r6l == 0xf2) goto L1632
    162e: goto L16ec
  L1632:
    163c: if (rx_ring[{r6h:rx_write_pending}] != 0xf1) goto L1650
    1644: if (item_state == 0xf4) goto L1650
    1648: item_state = 0xf1
    164c: goto L16ea
  L1650:
    1656: if (item_state != 0xf1) goto L166e
    165a: item_state = 0xf4
    1668: rx_left = rx_ring[{r6h:rx_write_pending}] + 0x1
    166c: goto L16ea
    166e: r6l = rx_write_pending
  L166e:
    1670: if (r6l != 0xf4) goto L16a8
    1676: if (rx_left != 0) goto L169c
    167a: rx_length = 0xff
    1682: rx_write_pending = rx_write
    1688: rx_checksum = 0x0
    1692: rx_ring[{r6h:rx_write}] = 0x0
    1698: item_state = 0x0
  L169c:
    16a2: rx_left = rx_left - 1
    16a6: goto L16ea
  L16a8:
    16b6: if (rx_ring[{r6h:rx_write_pending}] != own_address) goto L16e4
    16c2: if (tx_read != tx_write) goto L16cc
    16c6: bus_state = 0xfc
    16ca: goto L16d2
  L16cc:
    16ce: bus_state = 0xf1
  L16d2:
    16d4: bus_count = 0x0
    16d8: tx_mode = 0x0
    16dc: TDR0 = 0x0
    16de: SCR0.7 = 1
    16e2: goto L16ea
  L16e4:
    16e6: bus_state = 0xf3
  L16ea:
    16ea: goto L172a
  L16ec:
    16ee: if (r6l != 0xfe) goto L172a
    16f2: bus_count = 0x0
    16f6: tx_mode = 0x0
    1702: next_address = rx_ring[{r6h:rx_write_pending}]
    1718: if (rx_ring[rx_write_pending] == board_list[tx_index]) goto L172a
    171c: bus_state = 0xfa
    1722: next_address = 0x0
    1726: tx_read_pending = 0x0
  L172a:
    1730: if (rx_length >u 0x8) goto L179a
    1736: if (rx_left != 0) goto L178e
    173c: if (rx_checksum != 0) goto L1756
    1744: if (rx_free <=u 0x3) goto L1756
    174a: rx_write = rx_write_pending
    1750: bus_state = 0xf2
    1754: goto L176e
  L1756:
    1758: bus_count = 0x0
    175e: bus_state = 0xf9
    1764: tx_mode = 0x0
    1768: TDR0 = 0x0
    176a: SCR0.7 = 1
  L176e:
    1770: rx_length = 0xff
    1778: rx_write_pending = rx_write
    177e: rx_checksum = 0x0
    178a: rx_ring[rx_write] = 0x0
  L178e:
    1794: rx_left = rx_left - 1
    1798: goto L17d4
    179a: r6l = rx_left - 1
  L179a:
    179c: if (r6l == 0xff) goto L17d4
    17a2: if (rx_left != 0) goto L17ca
    17a6: rx_length = 0xff
    17ae: rx_write_pending = rx_write
    17b4: rx_checksum = 0x0
    17c0: rx_ring[rx_write] = 0x0
    17c6: bus_state = 0xf2
  L17ca:
    17d0: rx_left = rx_left - 1
  L17d4:
    17da: if (rx_length >u 0x8) goto L1836
    17e6: if (rx_read <=u rx_write_pending) goto L17f0
    17ea: rx_free = rx_read - rx_write_pending
    17ee: r6l = rx_read - rx_write_pending
    17ee: goto L17fa
    17f0: r6l = rx_read - rx_write_pending
    17f0: r5l = rx_write_pending
  L17f0:
    17f6: rx_free = 0x20 - (r5l - r6l)
    17fa: r6l = 0x20 - (r5l - r6l)
  L17fa:
    17fc: if (r6l != 0) goto L1804
    1800: rx_free = 0x1f
  L1804:
    180a: if (rx_free <=u 0x2) goto L1822
    1812: rx_write_pending = rx_write_pending + 1
    1818: if (rx_write_pending + 1 != 0x20) goto L1820
    181c: rx_write_pending = 0x0
  L1820:
    1820: goto L1836
  L1822:
    1832: rx_checksum = rx_checksum - rx_ring[rx_write_pending]
  L1836:
    1836: asm: andc #h7f,ccr
    1846: return

// ==== 1848 send_word_param  callers: 3af2 3b02 3860 3870 3880 3670 3680 3690 36a0 2be2 1dae 1dee 1e2e 237a 22d4 1f8a 1c6c 1bca 27f8 2840
    1860: L19 = A
    1868: L18 = Al
    1870: L17 = B0
    1878: L16 = B0l
    1884: r6 = queue_message({hi(r7 + 1):0x4}, r7 + 1)
    188a: L20 = r6l
    1890: sp op
    189e: return

// ==== 18a0 queue_message  callers: 1a38 1884 0e52 19e8
    18b4: L18 = 0xff
    18c0: if (rx_read <=u rx_write) goto L18ca
    18c4: L17 = rx_read - rx_write
    18c8: r6l = rx_read - rx_write
    18c8: goto L18d4
    18ca: r6l = rx_read - rx_write
    18ca: r5l = rx_write
  L18ca:
    18d0: L17 = 0x20 - (r5l - r6l)
    18d4: r6l = 0x20 - (r5l - r6l)
  L18d4:
    18d6: if (r6l != 0) goto L18de
    18da: L17 = 0x1f
  L18de:
    18e4: if (L17 >u 0x2) goto L18ea
    18e6: goto L1976
  L18ea:
    18ea: r6 = tx_free(r6)
    18f2: L17 = r6l
    18f8: if (Al >u r6l) goto L1974
    1900: L17 = tx_write
    190a: tx_ring[tx_write] = Al
    1910: L16 = 0x0
  L1914:
    191e: if (Al <=u L16) goto L1954
    1926: L17 = L17 + 1
    192c: if (L17 + 1 != 0x20) goto L1934
    1930: L17 = 0x0
  L1934:
    1944: tx_ring[r6l] = *({hi(B0) + 0x0 +C:lo(B0) + L16})
    194e: L16 = L16 + 1
    1952: goto L1914
  L1954:
    195a: L17 = L17 + 1
    1960: if (L17 + 1 != 0x20) goto L1968
    1964: L17 = 0x0
  L1968:
    196a: L18 = 0x0
    1970: tx_write = L17
  L1974:
    1974: goto L197a
  L1976:
    1978: L18 = 0x80
  L197a:
    198e: return

// ==== 1990 send_4_words  callers: 291e
    19a2: sp op
    19a8: A = L4
    19ae: Al = L3
    19b6: L12 = B5
    19be: L11 = B5l
    19c6: L10 = B6
    19ce: L9 = B6l
    19d6: L8 = B7
    19de: L7 = B7l
    19e8: r6 = queue_message({hi(r7):0x8}, r7)
    19ee: L6 = r6l
    19f6: sp op
    1a04: return

// ==== 1a06 send_word_byte  callers: 3cda 3d16
    1a1c: L17 = A
    1a24: L16 = Al
    1a2c: L15 = B0l
    1a38: r6 = queue_message({hi(r7 + 1):0x3}, r7 + 1)
    1a3e: L18 = r6l
    1a52: return

// ==== 1a54 dmasw_set  callers: 336e 3376 2b0a 28fa
    1a68: if (Al != 0x1) goto L1a8e
    1a6e: *(0xf780).1 = 1
    1a84: r6 = bus_write(0x70, 0x80, 0x0, U20_image)
  L1a8e:
    1a92: if (Al != 0) goto L1ab8
    1a98: *(0xf780).1 = 0
    1aae: r6 = bus_write(0x70, 0x80, 0x0, U20_image)
  L1ab8:
    1ac6: return

// ==== 1ac8 bcx_7233_set_gain_preset  callers: NONE
    1ada: gain_preset_hor.w = B6
    1ae2: gain_preset_vert.w = B7
    1af4: return

// ==== 1af6 bcx_7234_empty  callers: NONE
    1b12: return

// ==== 1b14 bcx_7235_store_gains  callers: NONE
    1b26: gain_preset_hor.w = hor_gain.w
    1b2e: gain_preset_vert.w = vert_gain.w
    1b40: return

// ==== 1b42 bcx_7210_hor_gain  callers: NONE
    1b5c: if (w:A != 29200) goto L1b66
    1b62: hor_gain.w = B0
  L1b66:
    1b6e: if (w:A != 29216) goto L1ba6
    1b7c: L18 = B0l
    1b7e: L16 = {hi(hor_gain.w) + 0x0 +C:lo(hor_gain.w) + B0l}
    1b86: if (w:lo(hor_gain.w) + B0l <=s 4095) goto L1b90
    1b8c: L16 = 0xfff
  L1b90:
    1b96: if (L16 >=s 0) goto L1b9e
    1b9a: L16 = 0x0
  L1b9e:
    1ba2: hor_gain.w = L16
  L1ba6:
    1bb6: r6 = bus_write({hi(hor_gain.w):0x71}, {hi(hor_gain.w):0x10}, {hi(hor_gain.w):0x18}, hor_gain.w)
    1bca: r6 = send_word_param(0x7290, hor_gain.w)
    1be2: return

// ==== 1be4 bcx_7212_hor_offset  callers: NONE
    1bfe: if (w:A != 29202) goto L1c08
    1c04: hor_offset.w = B0
  L1c08:
    1c10: if (w:A != 29218) goto L1c48
    1c1e: L18 = B0l
    1c20: L16 = {hi(hor_offset.w) + 0x0 +C:lo(hor_offset.w) + B0l}
    1c28: if (w:lo(hor_offset.w) + B0l <=s 4095) goto L1c32
    1c2e: L16 = 0xfff
  L1c32:
    1c38: if (L16 >=s 0) goto L1c40
    1c3c: L16 = 0x0
  L1c40:
    1c44: hor_offset.w = L16
  L1c48:
    1c58: r6 = bus_write({hi(hor_offset.w):0x71}, {hi(hor_offset.w):0x11}, {hi(hor_offset.w):0x18}, hor_offset.w)
    1c6c: r6 = send_word_param(0x7292, hor_offset.w)
    1c84: return

// ==== 1c86 bcx_7236_line_calibration  callers: NONE
    1c98: if (B1l != 0) goto L1caa
    1c9e: line10_vert.w = B6
    1ca6: line10_gain.w = B7
  L1caa:
    1cb0: if (B1l != 0x1) goto L1cba
    1cb6: line10_hor.w = B6
  L1cba:
    1cc0: if (B1l != 0x10) goto L1cd2
    1cc6: line80_vert.w = B6
    1cce: line80_gain.w = B7
  L1cd2:
    1cd8: if (B1l != 0x11) goto L1ce2
    1cde: line80_hor.w = B6
  L1ce2:
    1cf0: return

// ==== 1cf2 bcx_7237_empty  callers: NONE
    1d0e: return

// ==== 1d10 bcx_7238_store_line  callers: NONE
    1d22: if (line_speed != 0) goto L1d3c
    1d28: line10_vert.w = vert_offset.w
    1d30: line10_gain.w = vert_gain.w
    1d38: line10_hor.w = hor_offset.w
  L1d3c:
    1d42: if (line_speed != 0x1) goto L1d5c
    1d48: line80_vert.w = vert_offset.w
    1d50: line80_gain.w = vert_gain.w
    1d58: line80_hor.w = hor_offset.w
  L1d5c:
    1d6a: return

// ==== 1d6c bcx_7203_signal  callers: 2bd4 1ffa
    1d7e: if (Al != 0) goto L1db4
    1d84: *(0xf830).2 = 0
    1d9a: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    1dae: r6 = send_word_param(0x7203, 0x80)
  L1db4:
    1dba: if (Al != 0x1) goto L1df4
    1dc0: *(0xf830).2 = 1
    1dc4: *(0xf830).1 = 1
    1dda: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    1dee: r6 = send_word_param(0x7203, 0x81)
  L1df4:
    1dfa: if (Al != 0x2) goto L1e34
    1e00: *(0xf830).2 = 1
    1e04: *(0xf830).1 = 0
    1e1a: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    1e2e: r6 = send_word_param(0x7203, 0x82)
  L1e34:
    1e42: return

// ==== 1e44 bcx_7201_scan_type  callers: NONE
    1e56: sp op
    1e5c: if (L3 != 0) goto L1e8e
    1e5e: r6 = bcx_calc_line({0xff:L3})
    1e64: L12 = 0x0
    1e6c: A = hor_offset.w
    1e72: L8 = vert_gain.w
    1e7a: L10 = vert_offset.w
    1e82: L6 = 0x80
    1e8a: *(0xf830).4 = 1
  L1e8e:
    1e94: if (L3 != 0x1) goto L1ec4
    1e96: r6 = bcx_calc_spot({r6h:L3})
    1e9c: L12 = 0x0
    1ea4: A = hor_offset.w
    1ea8: L8 = 0x0
    1eb0: L10 = vert_offset.w
    1eb8: L6 = 0x81
    1ec0: *(0xf830).4 = 0
  L1ec4:
    1eca: if (L3 != 0x2) goto L1efe
    1ecc: r6 = bcx_calc_area({r6h:L3})
    1ed4: L12 = hor_gain.w
    1edc: A = hor_offset.w
    1ee2: L8 = vert_gain.w
    1eea: L10 = vert_offset.w
    1ef2: L6 = 0x82
    1efa: *(0xf830).4 = 0
  L1efe:
    1f10: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    1f28: r6 = bus_write({hi(A):0x71}, {hi(A):0x11}, {hi(A):0x18}, A)
    1f42: r6 = bus_write({hi(L12):0x71}, {hi(L12):0x10}, {hi(L12):0x18}, L12)
    1f5c: r6 = bus_write({hi(L10):0x71}, {hi(L10):0x21}, {hi(L10):0x28}, L10)
    1f76: r6 = bus_write({hi(L8):0x71}, {hi(L8):0x20}, {hi(L8):0x28}, L8)
    1f8a: r6 = send_word_param(0x7201, L6)
    1f94: sp op
    1fa2: return

// ==== 1fa4 bcx_7200_mode  callers: NONE
    1fb8: if (Al != 0x1) goto L1ff2
    1fbc: bcx_scan_asked = 0x1
    1fc2: esitf_scan_asked = 0x0
    1fca: *(0xf830).3 = 0
    1fe0: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    1fee: r6 = send_word(0x5a01)
  L1ff2:
    1ff6: if (Al != 0) goto L2006
    1ffa: r6 = bcx_7203_signal({r6h:0x0})
    2002: r6 = send_word(0x5a00)
  L2006:
    2014: return

// ==== 2016 bcx_7230_spot_calibration  callers: NONE
    202a: if (B5 != 0) goto L203c
    2030: spot1_hor.w = B6
    2038: spot1_vert.w = B7
  L203c:
    2044: if (w:B5 != 1) goto L2056
    204a: spot2_hor.w = B6
    2052: spot2_vert.w = B7
  L2056:
    2068: L16 = spot2_hor.w - spot1_hor.w
    2072: r6 = mul16(spot2_hor.w - spot1_hor.w)
    207c: r6 = udiv32_16(r6)
    2080: hor_per_100px.w = r6
    208e: r6 = mul16(L16)
    2098: r6 = umod32_16(r6)
    20a0: if (w:r6l <=u 13) goto L20ac
    20a8: hor_per_100px.w = hor_per_100px.w + 1
  L20ac:
    20be: L16 = spot1_vert.w - spot2_vert.w
    20c8: r6 = mul16(spot1_vert.w - spot2_vert.w)
    20d2: r6 = udiv32_16(r6)
    20d6: vert_per_100px.w = r6
    20e4: r6 = mul16(L16)
    20ee: r6 = umod32_16(r6)
    20f6: if (w:r6l <=u 10) goto L2102
    20fe: vert_per_100px.w = vert_per_100px.w + 1
  L2102:
    2112: return

// ==== 2114 bcx_7231_select_spot  callers: NONE
    2124: spot_number = 0x0
    2130: if (w:B5 != 1) goto L213c
    2138: spot_number = spot_number + 1
  L213c:
    214a: return

// ==== 214c bcx_7232_store_spot  callers: NONE
    2160: if (spot_number != 0) goto L2172
    2166: spot1_hor.w = hor_offset.w
    216e: spot1_vert.w = vert_offset.w
  L2172:
    2178: if (spot_number == 0x1) goto L217e
    217a: goto L2236
  L217e:
    2186: spot2_vert.w = vert_offset.w
    218a: spot2_hor.w = hor_offset.w
    219c: L16 = hor_offset.w - spot1_hor.w
    21a6: r6 = mul16(hor_offset.w - spot1_hor.w)
    21b0: r6 = udiv32_16(r6)
    21b4: hor_per_100px.w = r6
    21c2: r6 = mul16(L16)
    21cc: r6 = umod32_16(r6)
    21d4: if (w:r6l <=u 13) goto L21e0
    21dc: hor_per_100px.w = hor_per_100px.w + 1
  L21e0:
    21f2: L16 = spot1_vert.w - spot2_vert.w
    21fc: r6 = mul16(spot1_vert.w - spot2_vert.w)
    2206: r6 = udiv32_16(r6)
    220a: vert_per_100px.w = r6
    2218: r6 = mul16(L16)
    2222: r6 = umod32_16(r6)
    222a: if (w:r6l <=u 10) goto L2236
    2232: vert_per_100px.w = vert_per_100px.w + 1
  L2236:
    2246: return

// ==== 2248 bcx_7211_vert_gain  callers: NONE
    2262: if (w:A != 29201) goto L226c
    2268: vert_gain.w = B0
  L226c:
    2274: if (w:A != 29217) goto L22b0
    227c: L18 = B0l
    227e: asm: bld #7,r5l
    2288: L16 = ({r5h - r5h -C:B0l}) + vert_gain.w
    2290: if (w:({r5h - r5h -C:B0l}) + vert_gain.w <=s 4095) goto L229a
    2296: L16 = 0xfff
  L229a:
    22a0: if (L16 >=s 0) goto L22a8
    22a4: L16 = 0x0
  L22a8:
    22ac: vert_gain.w = L16
  L22b0:
    22c0: r6 = bus_write({hi(vert_gain.w):0x71}, {hi(vert_gain.w):0x20}, {hi(vert_gain.w):0x28}, vert_gain.w)
    22d4: r6 = send_word_param(0x7291, vert_gain.w)
    22ec: return

// ==== 22ee bcx_7213_vert_offset  callers: NONE
    2308: if (w:A != 29203) goto L2312
    230e: vert_offset.w = B0
  L2312:
    231a: if (w:A != 29219) goto L2356
    2322: L18 = B0l
    2324: asm: bld #7,r5l
    232e: L16 = ({r5h - r5h -C:B0l}) + vert_offset.w
    2336: if (w:({r5h - r5h -C:B0l}) + vert_offset.w <=s 4095) goto L2340
    233c: L16 = 0xfff
  L2340:
    2346: if (L16 >=s 0) goto L234e
    234a: L16 = 0x0
  L234e:
    2352: vert_offset.w = L16
  L2356:
    2366: r6 = bus_write({hi(vert_offset.w):0x71}, {hi(vert_offset.w):0x21}, {hi(vert_offset.w):0x28}, vert_offset.w)
    237a: r6 = send_word_param(0x7293, vert_offset.w)
    2392: return

// ==== 2394 bcx_99xx_x_range  callers: 27ae
    23a8: if (w:A != 39168) goto L23b2
    23ae: x_start.w = B0
  L23b2:
    23b8: if (w:A != 39169) goto L23c2
    23be: x_end.w = B0
    23c2: r6 = B0
  L23c2:
    23d0: return

// ==== 23d2 bcx_9axx_y_range  callers: 27ce
    23e6: if (w:A != 39424) goto L23f0
    23ec: y_start.w = B0
  L23f0:
    23f6: if (w:A != 39425) goto L2400
    23fc: y_end.w = B0
    2400: r6 = B0
  L2400:
    240e: return

// ==== 2410 bus_write  callers: 3cc6 3d02 3c54 3c7e 39f8 3a12 3a2c 3a46 34c4 29bc 29f6 2a30 1a84 1aae 323e 31e8 2f2e 2a98 2b70 2b8a 2ba4 2bbe 1d9a 1dda 1e1a 2366 22c0 1fe0 1f10 1f28 1f42 1f5c 1f76 1c58 1bb6
    2422: sp op
    242a: A = L5 & 0xef
    2432: L12 = L5 & 0xdf
    243a: L11 = L5
    2444: Al = B4l | 0x2
    244c: if (B5l != 0) goto L2452
    244e: goto L24d2
  L2452:
    2456: L9 = B6l
    2462: B6 = hi(B6)
    2466: L8 = hi(B6)
    246e: P1DR = Al
    2474: P3DR = L11
    2476: P3DR = L11
    247a: L10 = 0x0
  L247e:
    2484: if (L10 >=u 0x1) goto L2496
    2488: P3DR = A
    2490: L10 = L10 + 1
    2494: goto L247e
  L2496:
    249a: P3DR = L11
    249c: P3DR = L11
    24a2: P1DR = L8
    24a4: P3DR = L11
    24a6: P3DR = L11
    24aa: L10 = 0x0
  L24ae:
    24b4: if (L10 >=u 0x1) goto L24c8
    24ba: P3DR = L12
    24c2: L10 = L10 + 1
    24c6: goto L24ae
  L24c8:
    24cc: P3DR = L11
    24ce: P3DR = L11
    24d0: goto L24e2
  L24d2:
    24d6: L9 = B6l
    24de: L8 = B6l
  L24e2:
    24e6: P1DR = B4l
    24ec: P3DR = L11
    24ee: P3DR = L11
    24f2: L10 = 0x0
  L24f6:
    24fc: if (L10 >=u 0x1) goto L250e
    2500: P3DR = A
    2508: L10 = L10 + 1
    250c: goto L24f6
  L250e:
    2512: P3DR = L11
    2514: P3DR = L11
    251a: P1DR = L9
    251c: P3DR = L11
    251e: P3DR = L11
    2522: L10 = 0x0
  L2526:
    252c: if (L10 >=u 0x1) goto L2540
    2532: P3DR = L12
    253a: L10 = L10 + 1
    253e: goto L2526
  L2540:
    2544: P3DR = L11
    2546: P3DR = L11
    254c: if (B5l == 0) goto L2582
    2552: P3DR = L11
    2554: P3DR = L11
    255a: P1DR = B5l
    255e: L10 = 0x0
  L2562:
    2568: if (L10 >=u 0x1) goto L257a
    256c: P3DR = A
    2574: L10 = L10 + 1
    2578: goto L2562
  L257a:
    257e: P3DR = L11
    2580: P3DR = L11
  L2582:
    2584: P1DR = 0xff
    258a: P3DR = L11
    258c: P3DR = L11
    2590: L10 = 0x0
  L2594:
    259a: if (L10 >=u 0x1) goto L25ac
    259e: P3DR = A
    25a6: L10 = L10 + 1
    25aa: goto L2594
  L25ac:
    25b0: P3DR = L11
    25b2: P3DR = L11
    25b6: P3DR = 0xff
    25bc: sp op
    25ca: return

// ==== 25cc bus_read  callers: 327e 32cc 312a 2f7a 2d64
    25e6: L20 = Al & 0xef
    25ee: L19 = Al & 0xbf
    25fa: P1DR = B0l
    25fc: P3DR = Al
    25fe: P3DR = Al
    2600: L18 = Al
    2606: L17 = 0x0
  L260a:
    2610: if (L17 >=u 0x1) goto L2622
    2614: P3DR = L20
    261c: L17 = L17 + 1
    2620: goto L260a
  L2622:
    2626: P3DR = L18
    2628: P3DR = L18
    262c: L17 = 0x0
  L2630:
    2636: if (L17 >=u 0x1) goto L264a
    263c: P3DR = L19
    2644: L17 = L17 + 1
    2648: goto L2630
  L264a:
    264c: L16 = P4DR
    2654: P3DR = L18
    2656: P3DR = L18
    2658: P3DR = L18
    265a: P3DR = L18
    265e: P1DR = 0xff
    2660: P3DR = L18
    2662: P3DR = L18
    2666: L17 = 0x0
  L266a:
    2670: if (L17 >=u 0x1) goto L2682
    2674: P3DR = L20
    267c: L17 = L17 + 1
    2680: goto L266a
  L2682:
    2686: P3DR = L18
    2688: P3DR = L18
    268c: P3DR = 0xff
    2696: sp op
    26a4: return

// ==== 26a6 main  callers: 0114
    26aa: sp op
    26ac: r6 = port_setup(0xffe8)
    26b2: r6 = bus_setup({r6h:0x32})
    26b6: r6 = startup(r6)
  L26ba:
    26ba: r6 = rx_empty(r6)
    26c0: if (r6l == 0) goto L26c6
    26c2: goto L2928
  L26c6:
    26cc: r6 = rx_get({hi(r7) + 0x0 +C:lo(r7) + 0x4})
    26d6: if (B1 == 0x72) goto L26dc
    26d8: goto L2782
  L26dc:
    26e2: if (has_bcx == 0x1) goto L26e8
    26e4: goto L2782
  L26e8:
    26ee: if (B1l >=u 0x4) goto L270a
    26f2: L0 = B1l
    26fc: B0 = bcx_handlers_720x[B1l + B1l].w
    2708: r6 = *{hi(bcx_handlers_720x[B1l + B1l].w):B2l}({hi(bcx_handlers_720x[B1l + B1l].w):B2l})
  L270a:
    2710: if (B1l != 0x4) goto L271a
    2716: r6 = bcx_7204_line_speed({r6h:B2l})
  L271a:
    2720: if (B1l <u 0x10) goto L2748
    2724: if (B1l >=u 0x24) goto L2748
    2728: L0 = B1l & 0xf
    272c: if (B1l & 0xf >=u 0x4) goto L2748
    2740: B0 = bcx_handlers_721x[(B1l & 0xf) + (B1l & 0xf)].w
    2744: r6 = *B5(B5)
  L2748:
    274e: if (B1l <u 0x30) goto L2782
    2752: if (B1l >=u 0x39) goto L2782
    2756: L0 = B1l & 0xf
    275a: if (B1l & 0xf >=u 0x9) goto L2782
    276c: r5 = bcx_handlers_723x[(B1l & 0xf) + (B1l & 0xf)].w
    276c: r6h = hi(r7) + 0x0 +C
    276c: r6l = lo(r7) + 0x14
  L276c:
    2774: if (r3l + 0xff != 0) goto L276c
    2776: B7 = r5
    277a: r6 = *r6 - 2(r6 - 2)
    2780: sp op
  L2782:
    2788: if (B1 != 0x4b) goto L2794
    2790: r6 = store_4bxx(B1l)
  L2794:
    279a: if (B1 != 0x99) goto L27b4
    27a2: if (has_bcx != 0x1) goto L27b4
    27ae: r6 = bcx_99xx_x_range(B5)
  L27b4:
    27ba: if (B1 != 0x9a) goto L27d4
    27c2: if (has_bcx != 0x1) goto L27d4
    27ce: r6 = bcx_9axx_y_range(B5)
  L27d4:
    27dc: if (w:B5 != 23044) goto L2816
    27e4: if (has_bcx != 0x1) goto L27fe
    27ec: if (bcx_scan_asked != 0x1) goto L27fe
    27f8: r6 = send_word_param(0x7200)
  L27fe:
    2804: if (has_esitf != 0x1) goto L2816
    280c: if (esitf_scan_asked != 0x1) goto L2816
    2812: r6 = send_word(0x7504)
  L2816:
    281e: if (w:B5 != 23042) goto L2864
    2826: if (has_bcx != 0x1) goto L2846
    282e: if (bcx_scan_asked != 0x1) goto L2846
    2832: bcx_scan_asked = 0x0
    2840: r6 = send_word_param(0x7200)
  L2846:
    284c: if (has_esitf != 0x1) goto L2864
    2854: if (esitf_scan_asked != 0x1) goto L2864
    2858: esitf_scan_asked = 0x0
    2860: r6 = send_word(0x7502)
  L2864:
    286a: if (B1 != 0x73) goto L287c
    2872: if (has_pcd != 0x1) goto L287c
    2878: r6 = pcd_7300_7301({r6h:B1l})
  L287c:
    2882: if (B1 != 0x63) goto L2894
    288a: if (has_vsitf != 0x1) goto L2894
    2890: r6 = vsitf_ht_ready({r6h:B1l})
  L2894:
    289a: if (B1 != 0x44) goto L28ba
    28a2: if (has_vsitf != 0x1) goto L28ba
    28aa: if (B1l != 0x4) goto L28b4
    28ae: lv_mode = 0x1
    28b2: goto L28ba
  L28b4:
    28b6: lv_mode = 0x0
  L28ba:
    28c0: if (B1 != 0x75) goto L28e6
    28c8: if (has_esitf != 0x1) goto L28e6
    28d0: if (B1l >=u 0x2) goto L28d6
    28d2: r6 = esitf_7500_7501({r6h:B1l})
  L28d6:
    28dc: if (B1l <u 0x10) goto L28e6
    28e0: if (B1l >=u 0x13) goto L28e6
    28e2: r6 = esitf_select_channel({r6h:B1l})
  L28e6:
    28ec: if (B1 != 0x76) goto L28fe
    28f4: if (has_dmasw != 0x1) goto L28fe
    28fa: r6 = dmasw_set({r6h:B1l})
  L28fe:
    2906: if (w:B5 != 28466) goto L2928
    291e: r6 = send_4_words(0xef32)
  L2928:
    292e: if (has_vsitf != 0x1) goto L2964
    2934: if (lv_mode != 0) goto L2964
    293c: if (ht_ready != 0x1) goto L2964
    2944: if (vent_lock_pending != 0x1) goto L2964
    294a: if (vent_locked != 0) goto L2956
    2950: r6 = send_word(0x7400)
    2954: goto L295e
  L2956:
    295a: r6 = send_word(0x7401)
  L295e:
    2960: vent_lock_pending = 0x0
  L2964:
    2964: goto L26ba

// ==== 2968 empty_2968  callers: NONE
    2984: return

// ==== 2986 esitf_select_channel  callers: 349a 34fe 2df2 28e2
    299a: if (Al != 0x10) goto L29ce
    299e: esitf_channel = 0x1
    29ac: U24_image = (U24_image & 0x3) | 0x0
    29bc: r6 = bus_write({r6h:0x72}, {r6h:0x0}, {r6h:0x0}, (U24_image & 0x3) | 0x0)
    29ca: r6 = send_word(0x7590)
  L29ce:
    29d4: if (Al != 0x11) goto L2a08
    29d8: esitf_channel = 0x2
    29e6: U24_image = bset(U24_image & 0x3,#3)
    29f6: r6 = bus_write({r6h:0x72}, {r6h:0x0}, {r6h:0x0}, bset(U24_image & 0x3,#3))
    2a04: r6 = send_word(0x7591)
  L2a08:
    2a0e: if (Al != 0x12) goto L2a42
    2a12: esitf_channel = 0x3
    2a20: U24_image = bset(U24_image & 0x3,#2)
    2a30: r6 = bus_write({r6h:0x72}, {r6h:0x0}, {r6h:0x0}, bset(U24_image & 0x3,#2))
    2a3e: r6 = send_word(0x7592)
  L2a42:
    2a50: return

// ==== 2a52 esitf_7500_7501  callers: 2de4 28d2
    2a66: if (Al != 0x1) goto L2ac2
    2a70: if (inputs_last & 0x70 == 0x70) goto L2aac
    2a74: bcx_scan_asked = 0x0
    2a7a: esitf_scan_asked = 0x1
    2a82: *(0xf830).3 = 1
    2a98: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    2aa6: r6 = send_word(0x5a01)
    2aaa: goto L2ac2
  L2aac:
    2aae: esitf_scan_asked = 0x0
    2ab6: r6 = send_word(0x5a00)
    2abe: r6 = send_word(0x75ef)
  L2ac2:
    2ac6: if (Al != 0) goto L2ad0
    2acc: r6 = send_word(0x5a00)
  L2ad0:
    2ade: return

// ==== 2ae0 dmasw_init  callers: 305e
    2af2: sp op
    2af6: A = 0xff
  L2af8:
    2afa: if (A == 0) goto L2b08
    2b00: r6 = send_word(0x76ff)
    2b04: A = r6l
    2b06: goto L2af8
  L2b08:
    2b0a: r6 = dmasw_set({r6h:0x1})
    2b12: sp op
    2b22: return

// ==== 2b24 bcx_init  callers: 2fc6
    2b36: sp op
    2b3a: A = 0xff
  L2b3c:
    2b3e: if (A == 0) goto L2b4c
    2b44: r6 = send_word(0x72ff)
    2b48: A = r6l
    2b4a: goto L2b3c
  L2b4c:
    2b50: vert_offset.w = 0x800
    2b54: hor_offset.w = 0x800
    2b60: vert_gain.w = 0xfff
    2b64: hor_gain.w = 0xfff
    2b70: r6 = bus_write(0x871, 0x811, 0x818, 0x800)
    2b8a: r6 = bus_write({hi(hor_gain.w):0x71}, {hi(hor_gain.w):0x10}, {hi(hor_gain.w):0x18}, hor_gain.w)
    2ba4: r6 = bus_write({hi(vert_offset.w):0x71}, {hi(vert_offset.w):0x21}, {hi(vert_offset.w):0x28}, vert_offset.w)
    2bbe: r6 = bus_write({hi(vert_gain.w):0x71}, {hi(vert_gain.w):0x20}, {hi(vert_gain.w):0x28}, vert_gain.w)
    2bca: U21_image = 0x0
    2bce: r6 = bcx_7202_xray_channel({r6h:0x0})
    2bd4: r6 = bcx_7203_signal({r6h:0x0})
    2be2: r6 = send_word_param(0x7200, 0x2)
    2bec: x_start.w = 0x13f
    2bf0: x_end.w = 0x13f
    2bf8: y_start.w = 0xef
    2bfc: y_end.w = 0xef
    2c04: spot1_vert.w = 0x840
    2c0c: spot2_vert.w = 0x124
    2c14: spot2_hor.w = 0xea8
    2c20: spot1_hor.w = 0x86d
    2c2c: L12 = {0xe + 0xf7 +C:0xa8 + 0x93}
    2c38: r6 = mul16({0xe + 0xf7 +C:0xa8 + 0x93})
    2c42: r6 = udiv32_16(r6)
    2c46: hor_per_100px.w = r6
    2c56: r6 = mul16(L12)
    2c60: r6 = umod32_16(r6)
    2c68: if (w:r6l <=u 13) goto L2c74
    2c70: hor_per_100px.w = hor_per_100px.w + 1
  L2c74:
    2c86: L12 = spot1_vert.w - spot2_vert.w
    2c92: r6 = mul16(spot1_vert.w - spot2_vert.w)
    2c9c: r6 = udiv32_16(r6)
    2ca0: vert_per_100px.w = r6
    2cb0: r6 = mul16(L12)
    2cba: r6 = umod32_16(r6)
    2cc2: if (w:r6l <=u 10) goto L2cce
    2cca: vert_per_100px.w = vert_per_100px.w + 1
  L2cce:
    2cd2: line10_hor.w = 0x7f8
    2cda: line10_vert.w = 0x84f
    2ce2: line10_gain.w = 0x701
    2cea: line80_hor.w = 0x7f8
    2cf2: line80_vert.w = 0x84f
    2cfa: line80_gain.w = 0x701
    2d02: gain_preset_hor.w = 0x10
    2d06: gain_preset_vert.w = 0x10
    2d0c: msg_4b_value = 0x1
    2d12: line_speed = 0x0
    2d16: spot_number = 0x0
    2d1e: sp op
    2d2e: return

// ==== 2d30 esitf_init  callers: 3038
    2d42: sp op
    2d46: L11 = 0xff
  L2d4a:
    2d4e: if (L11 == 0) goto L2d5e
    2d54: r6 = send_word(0x75ff)
    2d58: L11 = r6l
    2d5c: goto L2d4a
  L2d5e:
    2d64: r6 = bus_read({r6h:0x72}, {r6h:0x80})
    2d6c: Al = 0x0
    2d70: L12 = 0x0
    2d74: A = r6l
    2d7a: if (r6l & 0x70 != 0x70) goto L2d82
    2d7e: Al = 0x1
  L2d82:
    2d86: if (A.bit4 != 0) goto L2d98
    2d8a: Al = 0x1
    2d94: L12 = bset(L12,#0)
  L2d98:
    2d9c: if (A.bit5 != 0) goto L2db4
    2da2: if (Al != 0) goto L2daa
    2da6: Al = 0x2
  L2daa:
    2db0: L12 = bset(L12,#1)
  L2db4:
    2db8: if (A.bit6 != 0) goto L2dd0
    2dbe: if (Al != 0) goto L2dc6
    2dc2: Al = 0x3
  L2dc6:
    2dcc: L12 = bset(L12,#2)
  L2dd0:
    2dda: r6 = send_word({0x0 | 0x75:L12 | 0x20})
    2de0: esitf_scan_asked = 0x0
    2de4: r6 = esitf_7500_7501({r6h:0x0})
    2dec: esitf_channel = Al
    2df2: r6 = esitf_select_channel({r6h:Al + 0xf})
    2dfc: Al = Al + 0x8f
    2e02: L12 = 0xff
  L2e06:
    2e0a: if (L12 == 0) goto L2e1e
    2e14: r6 = send_word({0x0 | 0x75:Al})
    2e18: L12 = r6l
    2e1c: goto L2e06
  L2e1e:
    2e22: sp op
    2e32: return

// ==== 2e34 port_setup  callers: 26ac
    2e46: SYSCR = 0xc5
    2e4a: P1DDR = 0xff
    2e4c: P2DDR = 0xff
    2e4e: P3DDR = 0xff
    2e52: P4DDR = 0x0
    2e56: P6DDR = 0xff
    2e5a: P8DDR = 0x80
    2e5e: P9DDR = 0xff
    2e60: asm: orc #h80,ccr
    2e6a: L16 = 0x12
    2e78: r6 = tmr0_setup({r6h:0x12}, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    2e80: sp op
    2e8a: {r6h:0x0} = 0x13
    2e98: r6 = tmr1_setup(0x13, 0x0, 0x0, 0x80, 0xf0, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    2ea0: sp op
    2eaa: 0x0 = 0x2
    2ec6: r6 = frt_setup(0x0, 0x1, 0x0, 0x7800, 0x3c00, 0x2, 0x0, 0x0, 0x0, 0x80, 0xf0, {r6h:0x0}, {r6h:0x0}, {r6h:0xf}, {r6h:0x1e})
    2ece: sp op
    2ed0: asm: andc #h7f,ccr
    2ee2: return

// ==== 2ee4 startup  callers: 26b6
    2ef6: sp op
    2efa: has_bcx = 0x0
    2efe: has_pcd = 0x0
    2f02: has_vsitf = 0x0
    2f06: has_esitf = 0x0
    2f0a: has_dmasw = 0x0
    2f12: *(0xf780).0 = 1
    2f1c: U21_image = bclr(0x0,#2)
    2f2e: r6 = bus_write(0xf771, 0xf72a, 0xf700, bclr(0x0,#2))
    2f3a: L6 = 0x0
  L2f3e:
    2f46: if (w:L6 == 24576) goto L2f5e
  L2f48:
    2f48: r6 = rx_empty(r6)
    2f4c: B3 = r6l
    2f52: if (r6l == 0xff) goto L2f5c
    2f56: r6 = rx_get(r7)
    2f5a: goto L2f48
  L2f5c:
    2f5c: goto L2f3e
  L2f5e:
    2f60: B0l = 0xff
    2f66: B2 = 0x0
  L2f6a:
    2f72: if (w:B2 >=u 100) goto L2fb8
    2f7a: r6 = bus_read({hi(B2) - 0x0 -C:0x70}, {hi(B2) - 0x0 -C:0x0})
    2f84: B0 = r6l
    2f8a: if (r6l != B0l) goto L2f98
    2f92: B2 = B2 + 1
    2f96: goto L2fa2
    2f98: r6 = B2 + 1
  L2f98:
    2f98: B0l = r6l
    2f9e: B2 = 0x0
  L2fa2:
    2fa2: r6 = rx_empty(r6)
    2fa6: B3 = r6l
    2fac: if (r6l == 0xff) goto L2fb6
    2fb0: r6 = rx_get(r7)
    2fb4: goto L2fa2
  L2fb6:
    2fb6: goto L2f6a
  L2fb8:
    2fbe: if (B0.bit0 != 0) goto L2fca
    2fc2: has_bcx = 0x1
    2fc6: r6 = bcx_init({r6h:0x1})
  L2fca:
    2fca: r6 = rx_empty(r6)
    2fce: B3 = r6l
    2fd4: if (r6l == 0xff) goto L2fde
    2fd8: r6 = rx_get(r7)
    2fdc: goto L2fca
  L2fde:
    2fe4: if (B0.bit1 != 0) goto L2ff0
    2fe8: has_pcd = 0x1
    2fec: r6 = pcd_init({r6h:0x1})
  L2ff0:
    2ff0: r6 = rx_empty(r6)
    2ff4: B3 = r6l
    2ffa: if (r6l == 0xff) goto L3004
    2ffe: r6 = rx_get(r7)
    3002: goto L2ff0
  L3004:
    300a: if (B0.bit2 != 0) goto L3016
    300e: has_vsitf = 0x1
    3012: r6 = vsitf_init({r6h:0x1})
  L3016:
    3016: r6 = rx_empty(r6)
    301a: B3 = r6l
    3020: if (r6l == 0xff) goto L302a
    3024: r6 = rx_get(r7)
    3028: goto L3016
  L302a:
    3030: if (B0.bit3 != 0) goto L303c
    3034: has_esitf = 0x1
    3038: r6 = esitf_init({r6h:0x1})
  L303c:
    303c: r6 = rx_empty(r6)
    3040: B3 = r6l
    3046: if (r6l == 0xff) goto L3050
    304a: r6 = rx_get(r7)
    304e: goto L303c
  L3050:
    3056: if (B0.bit4 != 0) goto L3062
    305a: has_dmasw = 0x1
    305e: r6 = dmasw_init({r6h:0x1})
  L3062:
    3064: inputs_new = 0x7f
    306a: inputs_prev = 0xfd
    307e: r6 = tmr1a_start(0x3260, 0x1, 0xff)
    308a: sp op
    309a: return

// ==== 309c pcd_init  callers: 2fec
    30ae: sp op
    30b2: A = 0xff
  L30b4:
    30b6: if (A == 0) goto L30c4
    30bc: r6 = send_word(0x73ff)
    30c0: A = r6l
    30c2: goto L30b4
  L30c4:
    30c6: pcd_state = 0x0
    30ca: r6 = pcd_7300_7301({r6h:0x0})
    30d2: sp op
    30e2: return

// ==== 30e4 vsitf_init  callers: 3012
    30f6: sp op
    30fa: Al = 0xff
  L30fe:
    3102: if (Al == 0) goto L3112
    3108: r6 = send_word(0x74ff)
    310c: Al = r6l
    3110: goto L30fe
  L3112:
    3114: lv_mode = 0x0
    3118: ht_ready = 0x0
    311c: vent_lock_pending = 0x0
    3120: vent_locked = 0x0
    312a: r6 = bus_read({r6h:0x72}, {r6h:0x80})
    3130: A = r6l
    3134: if (r6l & 0xc == 0) goto L3140
    3138: vent_locked = 0x1
    313c: vent_lock_pending = 0x1
  L3140:
    3142: r6 = vsitf_ht_ready({r6h:0x0})
    314a: sp op
    315a: return

// ==== 315c bcx_7204_line_speed  callers: 2716
    316e: if (Al != 0) goto L3176
    3172: line_speed = 0x0
  L3176:
    317c: if (Al != 0x1) goto L3184
    3180: line_speed = 0x1
    3184: r6l = 0x1
  L3184:
    3192: return

// ==== 3194 pcd_7300_7301  callers: 30ca 2878
    31aa: if (Al != 0x1) goto L31f8
    31b2: if (pcd_commanded != 0x1) goto L31bc
    31b8: r6 = send_word(0x7304)
  L31bc:
    31c2: if (pcd_state != 0x1) goto L31ce
    31c8: r6 = send_word(0x73ef)
    31cc: goto L31f8
  L31ce:
    31d2: *(0xf780).0 = 0
    31e8: r6 = bus_write(0x70, 0x80, 0x0, U20_image)
    31f4: pcd_commanded = 0x1
  L31f8:
    31fc: if (Al != 0) goto L324e
    3202: if (pcd_state != 0) goto L320c
    3208: r6 = send_word(0x7302)
  L320c:
    3212: if (pcd_state != 0x1) goto L3224
    3218: r6 = send_word(0x7314)
    3220: r6 = send_word(0x73ef)
  L3224:
    3228: *(0xf780).0 = 1
    323e: r6 = bus_write(0x70, 0x80, 0x0, U20_image)
    324a: pcd_commanded = 0x0
    324e: r6l = 0x0
  L324e:
    325e: return

// ==== 3260 poll_inputs  callers: NONE
    3272: sp op
    3276: A = 0x0
    327e: r6 = bus_read(0xff72, 0xff80)
    3288: Al = r6l
    328e: if (r6l != inputs_new) goto L32a8
    329a: if (inputs_new != inputs_prev) goto L32a8
    32a2: if (inputs_last == inputs_prev) goto L32a8
    32a6: A = 0x1
  L32a8:
    32ae: if (has_pcd != 0x1) goto L32f0
    32b6: if (pcd_state != 0x2) goto L32f0
    32bc: if (pcd_commanded != 0) goto L32f0
    32c4: if (Al.bit0 != 0) goto L32f0
    32cc: r6 = bus_read({r6h:0x72}, {r6h:0x80})
    32d2: Al = r6l
    32d8: if (r6l.bit0 != 0) goto L32f0
    32de: r6 = send_word(0x7314)
    32e6: r6 = send_word(0x73ef)
    32ec: pcd_state = 0x1
  L32f0:
    32f4: if (A == 0x1) goto L32fa
    32f6: goto L350a
  L32fa:
    3300: if (has_pcd != 0x1) goto L337a
    3310: if (inputs_prev & 0x1 == inputs_last & 0x1) goto L337a
    3318: if (inputs_prev.bit0 != 0) goto L334c
    3320: if (pcd_commanded != 0x1) goto L3330
    3326: r6 = send_word(0x7304)
    332c: pcd_state = 0x2
  L3330:
    3334: if (pcd_commanded != 0) goto L3344
    333a: r6 = send_word(0x7314)
    3340: pcd_state = 0x1
  L3344:
    3346: L12 = 0x1
    334a: goto L335e
  L334c:
    3350: r6 = send_word(0x7302)
    3356: pcd_state = 0x0
    335a: L12 = 0x0
  L335e:
    3364: if (has_dmasw != 0x1) goto L337a
    336a: if (L12 != 0) goto L3374
    336e: r6 = dmasw_set({r6h:0x1})
    3372: goto L337a
  L3374:
    3376: r6 = dmasw_set({r6h:0x0})
  L337a:
    3380: if (has_vsitf != 0x1) goto L33ae
    3390: if (inputs_prev & 0xc == inputs_last & 0xc) goto L33ae
    3394: vent_lock_pending = 0x1
    339e: if (inputs_prev & 0xc != 0) goto L33a8
    33a2: vent_locked = 0x0
    33a6: goto L33ae
  L33a8:
    33aa: vent_locked = 0x1
  L33ae:
    33b4: if (has_esitf == 0x1) goto L33ba
    33b6: goto L3502
  L33ba:
    33c8: if (inputs_prev & 0x70 != inputs_last & 0x70) goto L33ce
    33ca: goto L3502
  L33ce:
    33d0: L11 = 0x1
    33d6: L12 = 0x0
    33da: L9 = 0x0
    33e6: if (inputs_prev & 0x70 != 0x70) goto L33ee
    33ea: L12 = 0x1
  L33ee:
    33f4: if (inputs_prev.bit4 != 0) goto L3414
    33fc: if (esitf_channel != 0x1) goto L3404
    3400: L11 = 0x0
  L3404:
    3406: L12 = 0x1
    3410: L9 = bset(L9,#0)
  L3414:
    341a: if (inputs_prev.bit5 != 0) goto L3440
    3422: if (esitf_channel != 0x2) goto L342a
    3426: L11 = 0x0
  L342a:
    342e: if (L12 != 0) goto L3436
    3432: L12 = 0x2
  L3436:
    343c: L9 = bset(L9,#1)
  L3440:
    3446: if (inputs_prev.bit6 != 0) goto L346c
    344e: if (esitf_channel != 0x3) goto L3456
    3452: L11 = 0x0
  L3456:
    345a: if (L12 != 0) goto L3462
    345e: L12 = 0x3
  L3462:
    3468: L9 = bset(L9,#2)
  L346c:
    3476: r6 = send_word({0x0 | 0x75:L9 | 0x20})
    347e: if (esitf_scan_asked != 0) goto L34dc
    3484: if (L9 == 0) goto L34dc
    348e: if (inputs_last & 0x70 != 0x70) goto L34dc
    3494: esitf_channel = L12
    349a: r6 = esitf_select_channel({r6h:L12 + 0xf})
    34a0: bcx_scan_asked = 0x0
    34a6: esitf_scan_asked = 0x1
    34ae: *(0xf830).3 = 1
    34c4: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    34d2: r6 = send_word(0x5a01)
    34d8: L11 = 0x0
  L34dc:
    34e2: if (L11 != 0x1) goto L3502
    34ea: if (esitf_scan_asked != 0x1) goto L34f4
    34f0: r6 = send_word(0x5a00)
  L34f4:
    34f8: esitf_channel = L12
    34fe: r6 = esitf_select_channel({r6h:L12 + 0xf})
  L3502:
    3506: inputs_last = inputs_prev
  L350a:
    350e: inputs_prev = inputs_new
    3516: inputs_new = Al
    351e: sp op
    352e: return

// ==== 3530 store_4bxx  callers: 2790
    3544: msg_4b_value = Al & 0xf
    3556: return

// ==== 3558 bcx_calc_area  callers: 1ecc
    356a: sp op
    35a4: L4 = spot1_hor.w
    35aa: L12 = (x_end.w + 1) - x_start.w
    35b0: L2 = spot1_vert.w
    35b8: L10 = (y_end.w + 1) - y_start.w
    35c2: r6 = mul16((x_end.w + 1) - x_start.w)
    35cc: r6 = udiv32_16(r6)
    35da: hor_gain.w = r6
    35e6: r6 = mul16(L10)
    35f0: r6 = udiv32_16(r6)
    35f4: L8 = r2
    35fe: asm: bld #7,r5h
    3608: vert_gain.w = r6
    3612: asm: bld #7,r4h
    3618: r6 = mul16({r2h + 0xfe +C:r2l + 0xc1})
    3622: r6 = sdiv32_16(r6)
    362c: L6 = r1
    3636: asm: bld #7,r6h
    363c: hor_offset.w = L4 + r6
    3646: asm: bld #7,r4h
    364c: r6 = mul16({r1h + 0xff +C:r1l + 0x11})
    3656: r6 = sdiv32_16(r6)
    3660: A = r6
    366c: vert_offset.w = L2 + r6
    3670: r6 = send_word_param(0x7290, hor_gain.w)
    3680: r6 = send_word_param(0x7292, hor_offset.w)
    3690: r6 = send_word_param(0x7291, vert_gain.w)
    36a0: r6 = send_word_param(0x7293, vert_offset.w)
    36aa: sp op
    36ba: return

// ==== 36bc unused_set_table_f898  callers: NONE
    36e2: L19 = shlr(shlr(shlr(shlr(B1))))
    36e6: L20 = B1 & 0xf
    36ea: if (B1 & 0xf >=u 0x4) goto L3726
    36f2: if (L19 >=u 0x6) goto L3726
    3710: r6l = L19
    3710: r5l = B2 | 0x0
    3710: r6h = 0x0
  L3710:
    3714: if (r4l - 1 != 0) goto L3710
    371e: unused_table_f898[(r6 + r6) + (L20 + L20)].w = r5
    3722: L16 = r5
  L3726:
    373a: return

// ==== 373c unused_set_table_f868  callers: NONE
    3762: L19 = shlr(shlr(shlr(shlr(B1))))
    3766: L20 = B1 & 0xf
    376a: if (B1 & 0xf >=u 0x4) goto L37a6
    3772: if (L19 >=u 0x6) goto L37a6
    3790: r6l = L19
    3790: r5l = B2 | 0x0
    3790: r6h = 0x0
  L3790:
    3794: if (r4l - 1 != 0) goto L3790
    379e: unused_table_f868[(r6 + r6) + (L20 + L20)].w = r5
    37a2: L16 = r5
  L37a6:
    37ba: return

// ==== 37bc bcx_calc_line  callers: 1e5e
    37ce: sp op
    37d4: if (line_speed != 0) goto L37ee
    37da: L6 = line10_hor.w
    37e2: L8 = line10_vert.w
    37ea: L10 = line10_gain.w
  L37ee:
    37f4: if (line_speed != 0x1) goto L380e
    37fa: L6 = line80_hor.w
    3802: L8 = line80_vert.w
    380a: L10 = line80_gain.w
  L380e:
    3818: asm: bld #7,r5h
    3822: A = {hi(y_start.w) + 0xff +C:lo(y_start.w) + 0x11}
    382a: asm: bld #7,r4h
    3830: r6 = mul16({hi(y_start.w) + 0xff +C:lo(y_start.w) + 0x11})
    383a: r6 = sdiv32_16(r6)
    3844: A = r6
    3850: hor_offset.w = L6 + r6
    3854: vert_offset.w = L8
    385c: vert_gain.w = L10
    3860: r6 = send_word_param(0x7292, L6 + r6)
    3870: r6 = send_word_param(0x7291, vert_gain.w)
    3880: r6 = send_word_param(0x7293, vert_offset.w)
    388a: sp op
    389a: return

// ==== 389c unused_area_calc  callers: NONE
    38ae: sp op
    38b6: if (msg_4b_value != 0x1) goto L38d8
    38bc: L4 = 0x7df
    38c4: L2 = 0x6
    38cc: L0 = 0x7ee
    38d4: B0 = 0x8
  L38d8:
    38de: if (msg_4b_value != 0x2) goto L3900
    38e4: L4 = 0x7bc
    38ec: L2 = 0x6
    38f4: L0 = 0x7f7
    38fc: B0 = 0x8
  L3900:
    3906: if (msg_4b_value <u 0x3) goto L3928
    390c: L4 = 0x7bc
    3914: L2 = 0x6
    391c: L0 = 0x7f7
    3924: B0 = 0x8
  L3928:
    395e: L10 = (y_end.w - y_start.w) + 1
    3964: L12 = (x_end.w - x_start.w) + 1
    396e: L6 = ({shlr(hi((y_end.w - y_start.w) + 1)):rotxr(lo((y_end.w - y_start.w) + 1))}) + y_start.w
    3974: L8 = ({shlr(hi((x_end.w - x_start.w) + 1)):rotxr(lo((x_end.w - x_start.w) + 1))}) + x_start.w
    397a: r6 = mul16(gain_preset_hor.w)
    3984: r6 = udiv32_16(r6)
    3992: hor_gain.w = r6
    399e: r6 = mul16(gain_preset_vert.w)
    39a8: r6 = udiv32_16(r6)
    39b4: vert_gain.w = r6
    39be: r6 = mul16_low({hi(L8) + 0xfe +C:lo(L8) + 0xc0})
    39d0: hor_offset.w = r6 + L4
    39da: r6 = mul16_low({hi(L6) + 0xff +C:lo(L6) + 0x10})
    39ec: vert_offset.w = r6 + L0
    39f8: r6 = bus_write({hi(r6 + L0):0x71}, {hi(r6 + L0):0x11}, {hi(hor_offset.w):0x18}, hor_offset.w)
    3a12: r6 = bus_write({hi(vert_offset.w):0x71}, {hi(vert_offset.w):0x21}, {hi(vert_offset.w):0x28}, vert_offset.w)
    3a2c: r6 = bus_write({hi(hor_gain.w):0x71}, {hi(hor_gain.w):0x10}, {hi(hor_gain.w):r5l}, hor_gain.w)
    3a46: r6 = bus_write({hi(vert_gain.w):0x71}, {hi(vert_gain.w):0x20}, {hi(vert_gain.w):0x28}, vert_gain.w)
    3a54: sp op
    3a64: return

// ==== 3a66 bcx_calc_spot  callers: 1e96
    3a80: asm: bld #7,r5h
    3a8a: L16 = {hi(x_start.w) + 0xfe +C:lo(x_start.w) + 0xc1}
    3a92: asm: bld #7,r4h
    3a98: r6 = mul16({hi(x_start.w) + 0xfe +C:lo(x_start.w) + 0xc1})
    3aa2: r6 = sdiv32_16(r6)
    3ab6: asm: bld #7,r4h
    3abc: hor_offset.w = spot1_hor.w + r6
    3ac2: L16 = {hi(y_start.w) + 0xff +C:lo(y_start.w) + 0x11}
    3ac8: asm: bld #7,r4h
    3ace: r6 = mul16({hi(y_start.w) + 0xff +C:lo(y_start.w) + 0x11})
    3ad8: r6 = sdiv32_16(r6)
    3ae2: L16 = r6
    3aee: vert_offset.w = spot1_vert.w + r6
    3af2: r6 = send_word_param(0x7292, hor_offset.w)
    3b02: r6 = send_word_param(0x7293, vert_offset.w)
    3b18: return

// ==== 3b1a unused_set_table_f8f8  callers: NONE
    3b40: L19 = shlr(shlr(shlr(shlr(B1))))
    3b44: L20 = B1 & 0xf
    3b48: if (B1 & 0xf >=u 0x4) goto L3b84
    3b50: if (L19 >=u 0x6) goto L3b84
    3b6e: r6l = L19
    3b6e: r5l = B2 | 0x0
    3b6e: r6h = 0x0
  L3b6e:
    3b72: if (r4l - 1 != 0) goto L3b6e
    3b7c: unused_table_f8f8[(r6 + r6) + (L20 + L20)].w = r5
    3b80: L16 = r5
  L3b84:
    3b98: return

// ==== 3b9a unused_set_table_f8c8  callers: NONE
    3bc0: L19 = shlr(shlr(shlr(shlr(B1))))
    3bc4: L20 = B1 & 0xf
    3bc8: if (B1 & 0xf >=u 0x4) goto L3c04
    3bd0: if (L19 >=u 0x6) goto L3c04
    3bee: r6l = L19
    3bee: r5l = B2 | 0x0
    3bee: r6h = 0x0
  L3bee:
    3bf2: if (r4l - 1 != 0) goto L3bee
    3bfc: unused_table_f8c8[(r6 + r6) + (L20 + L20)].w = r5
    3c00: L16 = r5
  L3c04:
    3c18: return

// ==== 3c1a vsitf_ht_ready  callers: 3142 2890
    3c2e: if (Al != 0x4) goto L3c60
    3c34: if (lv_mode != 0) goto L3c60
    3c38: ht_ready = 0x1
    3c44: U24_image = U24_image | 0x3
    3c54: r6 = bus_write({r6h:0x72}, {r6h:0x0}, {r6h:0x0}, U24_image | 0x3)
    3c5e: goto L3c88
  L3c60:
    3c62: ht_ready = 0x0
    3c6e: U24_image = U24_image & 0xfc
    3c7e: r6 = bus_write({r6h:0x72}, {r6h:0x0}, {r6h:0x0}, U24_image & 0xfc)
  L3c88:
    3c96: return

// ==== 3c98 bcx_7202_xray_channel  callers: 2bce
    3caa: if (Al != 0) goto L3ce0
    3cb0: *(0xf830).0 = 0
    3cc6: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    3cda: r6 = send_word_byte(0x7202, 0x2)
  L3ce0:
    3ce6: if (Al != 0x1) goto L3d1c
    3cec: *(0xf830).0 = 1
    3d02: r6 = bus_write(0x71, 0x2a, 0x0, U21_image)
    3d16: r6 = send_word_byte(0x7202, 0x4)
  L3d1c:
    3d2a: return
