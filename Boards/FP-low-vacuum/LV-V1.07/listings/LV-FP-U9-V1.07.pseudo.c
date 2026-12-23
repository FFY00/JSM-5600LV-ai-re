
// ==== 0114 reset vec_RESET  callers: NONE
    0118: r6 = sub_025a(r6)
    011e: if (r6l == 0) goto L0124
    0120: r6 = clear_ram_copy_data({r6h:r6l})
  L0124:
    0124: r6 = main(r6)

// ==== 0128 clear_ram_copy_data  callers: 0120
    0130: r6 = sub_0194(r6)
    013c: r6 = sub_0194(r6)
    014c: r6 = sub_0188(r6)
    015c: r6 = sub_0188(r6)
    0168: r5 = 0x3e44
  L0168:
    016a: if (r5 == r4) goto L0176
    0170: r6 = sub_0194(r6)
    0174: goto L0168
  L0176:
    0182: r6 = sub_0188(r6)
    0186: return

// ==== 0188 sub_0188  callers: 014c 015c 0182
  L0188:
    018a: if (r1 == r0) goto L019e
    018e: *(r2) = *(r0)
    0192: goto L0188

// ==== 0194 sub_0194  callers: 0130 013c 0170
  L0196:
    0198: if (r1 == r0) goto L019e
    019a: *--r1 = r2l
    019c: goto L0196
  L019e:
    019e: return

// ==== 01a6 modulo  callers: 2e88 300c 2e3a
    01a6: r6 = divide(r6)
    01aa: return

// ==== 01b2 divide_signed  callers: 32cc 3300
    01b4: if (r5 <s0: 0) goto L01ca
    01b8: if (r6 >=s0: 0) goto L01da
  L01c0:
    01c0: r6 = divide(r6)
    01c8: return
    01ca: r6h = neg(r6h) - 0x0 -C
    01ca: r6l = neg(r6l)
  L01ca:
    01d2: if (r6 >=s0: 0) goto L01c0
  L01da:
    01da: r6 = divide(r6)
    01dc: return

// ==== 021a divide  callers: 37ae 2fb0 2fc6 01a6 01c0 01da 37c4 30d6 30ec 2e26
    021c: if (r5h != 0x0) goto L0232
    0230: return
    0232: r5l = hi(({hi(r6h /% r5l):r6l}) /% r5l)
    0232: r6l = lo(({hi(r6h /% r5l):r6l}) /% r5l)
    0232: r6h = lo(r6h /% r5l)
  L0232:
    023e: r5l = r6h
  L023e:
    0246: if ({rotxl(r5h):rotxl(r5l)} - r3 >=u 0) goto L024a
    024a: r6l = rotxl(r6l)
  L024a:
    024c: if (r0l - 1 != 0) goto L023e
    0258: return

// ==== 025a sub_025a  callers: 0118
    025c: return

// ==== 0260 tmr0_setup  callers: 1e2a
    0272: TMR0_TCR = Al
    0278: TMR0_TCSR = B0l
    027e: TMR0_TCNT = B1l
    0284: TMR0_TCORA = B2l
    028a: TMR0_TCORB = B3l
    029a: return

// ==== 029c tmr0_every  callers: 3d38 3c20 39e4 391c 3894 36d2 36ea 3662 3596 31f0 1ac6 1b32 1b4e
    02ae: L16 = 0x0
    02b4: if (B1 == 0) goto L02fc
    02ba: if (mf798.w == 0) goto L02c2
    02c0: if (w:mf798.w != 255) goto L02fa
  L02c2:
    02c4: L16 = 0x1
    02c6: asm: orc #h80,ccr
    02c8: TMR0_TCR.6 = 0
    02d0: mf794.w = B0
    02d8: mf796.w = 0x1
    02e0: mf798.w = B1
    02e8: mf79a.w = A
    02ec: TMR0_TCSR.6 = 0
    02f0: asm: andc #h7f,ccr
    02f4: TMR0_TCNT = 0x0
    02f6: TMR0_TCR.6 = 1
  L02fa:
    02fa: goto L030e
  L02fc:
    02fe: L16 = 0x1
    0302: mf798.w = 0x0
    0306: asm: orc #h80,ccr
    0308: TMR0_TCR.6 = 0
    030c: asm: andc #h7f,ccr
  L030e:
    0320: return

// ==== 0322 sub_0322  callers: NONE
    0334: L16 = 0x0
    033a: if (B1 == 0) goto L0376
    033e: L16 = 0x1
    0340: asm: orc #h80,ccr
    0342: TMR0_TCR.6 = 0
    034a: mf794.w = B0
    0352: mf796.w = 0x1
    035a: mf798.w = B1
    0362: mf79a.w = A
    0366: TMR0_TCSR.6 = 0
    036a: asm: andc #h7f,ccr
    036e: TMR0_TCNT = 0x0
    0370: TMR0_TCR.6 = 1
    0374: goto L0388
  L0376:
    0378: L16 = 0x1
    037c: mf798.w = 0x0
    0380: asm: orc #h80,ccr
    0382: TMR0_TCR.6 = 0
    0386: asm: andc #h7f,ccr
  L0388:
    039a: return

// ==== 039c tmr0_irq vec_CMI0A  callers: NONE
    03b6: if (mf794.w >s mf796.w) goto L03e6
    03bc: r6 = *mf79a.w(mf79a.w)
    03c6: if (w:mf798.w >=s 255) goto L03dc
    03ce: mf798.w = mf798.w - 1
    03d4: if (mf798.w - 1 != 0) goto L03dc
    03d6: asm: orc #h80,ccr
    03d8: TMR0_TCR.6 = 0
  L03dc:
    03e0: mf796.w = 0x1
    03e4: goto L03ec
  L03e6:
    03e8: mf796.w = r5 + 1
  L03ec:
    03ec: asm: orc #h80,ccr
    03ee: TMR0_TCSR.6 = 0
    03f2: asm: andc #h7f,ccr
    0404: return

// ==== 0406 sub_0406  callers: NONE
    0418: L16 = 0x0
    041e: if (B1 == 0) goto L0466
    0424: if (mf7a0.w == 0) goto L042c
    042a: if (w:mf7a0.w != 255) goto L0464
  L042c:
    042e: L16 = 0x1
    0430: asm: orc #h80,ccr
    0432: TMR0_TCR.7 = 0
    043a: mf79c.w = B0
    0442: mf79e.w = 0x1
    044a: mf7a0.w = B1
    0452: mf7a2.w = A
    0456: TMR0_TCSR.7 = 0
    045a: asm: andc #h7f,ccr
    045e: TMR0_TCNT = 0x0
    0460: TMR0_TCR.7 = 1
  L0464:
    0464: goto L0478
  L0466:
    0468: L16 = 0x1
    046c: mf7a0.w = 0x0
    0470: asm: orc #h80,ccr
    0472: TMR0_TCR.7 = 0
    0476: asm: andc #h7f,ccr
  L0478:
    048a: return

// ==== 048c sub_048c  callers: NONE
    049e: L16 = 0x0
    04a4: if (B1 == 0) goto L04e2
    04a8: L16 = 0x1
    04aa: asm: orc #h80,ccr
    04ac: TMR0_TCR.7 = 0
    04b0: asm: andc #h7f,ccr
    04b6: mf79c.w = B0
    04be: mf79e.w = 0x1
    04c6: mf7a0.w = B1
    04ce: mf7a2.w = A
    04d2: TMR0_TCSR.7 = 0
    04d6: asm: andc #h7f,ccr
    04da: TMR0_TCNT = 0x0
    04dc: TMR0_TCR.7 = 1
    04e0: goto L04f4
  L04e2:
    04e4: L16 = 0x1
    04e8: mf7a0.w = 0x0
    04ec: asm: orc #h80,ccr
    04ee: TMR0_TCR.7 = 0
    04f2: asm: andc #h7f,ccr
  L04f4:
    0506: return

// ==== 0508 sub_0508 vec_CMI0B  callers: NONE
    0522: if (mf79c.w >s mf79e.w) goto L0548
    0528: r6 = *mf7a2.w(mf7a2.w)
    0532: if (w:mf7a0.w >=s 255) goto L053e
    053a: mf7a0.w = mf7a0.w - 1
  L053e:
    0542: mf79e.w = 0x1
    0546: goto L054e
  L0548:
    054a: mf79e.w = r5 + 1
  L054e:
    0552: if (mf7a0.w != 0) goto L055a
    0554: asm: orc #h80,ccr
    0556: TMR0_TCR.7 = 0
  L055a:
    055a: asm: orc #h80,ccr
    055c: TMR0_TCSR.7 = 0
    0560: asm: andc #h7f,ccr
    0572: return

// ==== 0574 tmr1_setup  callers: 1e4a
    0586: TMR1_TCR = Al
    058c: TMR1_TCSR = B0l
    0592: TMR1_TCNT = B1l
    0598: TMR1_TCORA = B2l
    059e: TMR1_TCORB = B3l
    05ae: return

// ==== 05b0 tmr1a_every  callers: 3d22 3c08 39fa 1c44 1c84 1cb2 1cf4 1dae 1dc6
    05c2: L16 = 0x0
    05c8: if (B1 == 0) goto L0610
    05ce: if (mf7a8.w == 0) goto L05d6
    05d4: if (w:mf7a8.w != 255) goto L060e
  L05d6:
    05d6: asm: orc #h80,ccr
    05d8: TMR1_TCR.6 = 0
    05e0: mf7a4.w = B0
    05e8: mf7a6.w = 0x1
    05f0: mf7a8.w = B1
    05f8: mf7aa.w = A
    05fc: TMR1_TCSR.6 = 0
    0600: asm: andc #h7f,ccr
    0604: TMR1_TCNT = 0x0
    0606: TMR1_TCR.6 = 1
    060c: L16 = 0x1
  L060e:
    060e: goto L0622
  L0610:
    0612: mf7a8.w = 0x0
    0616: asm: orc #h80,ccr
    0618: TMR1_TCR.6 = 0
    061c: asm: andc #h7f,ccr
    0620: L16 = 0x1
  L0622:
    0634: return

// ==== 0636 sub_0636  callers: NONE
    0648: L16 = 0x0
    064e: if (B1 == 0) goto L068a
    0650: asm: orc #h80,ccr
    0652: TMR1_TCR.6 = 0
    065a: mf7a4.w = B0
    0662: mf7a6.w = 0x1
    066a: mf7a8.w = B1
    0672: mf7aa.w = A
    0676: TMR1_TCSR.6 = 0
    067a: asm: andc #h7f,ccr
    067e: TMR1_TCNT = 0x0
    0680: TMR1_TCR.6 = 1
    0686: L16 = 0x1
    0688: r6l = 0x1
    0688: goto L069c
  L068a:
    068c: mf7a8.w = 0x0
    0690: asm: orc #h80,ccr
    0692: TMR1_TCR.6 = 0
    0696: asm: andc #h7f,ccr
    069a: L16 = 0x1
    069c: r6h = 0x0
    069c: r6l = 0x1
  L069c:
    06ac: return

// ==== 06ae tmr1a_irq vec_CMI1A  callers: NONE
    06c8: if (mf7a4.w >s mf7a6.w) goto L06f8
    06ce: r6 = *mf7aa.w(mf7aa.w)
    06d8: if (w:mf7a8.w >=s 255) goto L06ee
    06e0: mf7a8.w = mf7a8.w - 1
    06e6: if (mf7a8.w - 1 != 0) goto L06ee
    06e8: asm: orc #h80,ccr
    06ea: TMR1_TCR.6 = 0
  L06ee:
    06f2: mf7a6.w = 0x1
    06f6: goto L06fe
  L06f8:
    06fa: mf7a6.w = r5 + 1
  L06fe:
    06fe: asm: orc #h80,ccr
    0700: TMR1_TCSR.6 = 0
    0704: asm: andc #h7f,ccr
    0716: return

// ==== 0718 tmr1b_every  callers: 380e 3446 1c68 1cca 1d0a
    072a: L16 = 0x0
    0730: if (B1 == 0) goto L0778
    0736: if (mf7b0.w == 0) goto L073e
    073c: if (w:mf7b0.w != 255) goto L0776
  L073e:
    073e: asm: orc #h80,ccr
    0740: TMR1_TCR.7 = 0
    0748: mf7ac.w = B0
    0750: mf7ae.w = 0x1
    0758: mf7b0.w = B1
    0760: mf7b2.w = A
    0764: TMR1_TCSR.7 = 0
    0768: asm: andc #h7f,ccr
    076c: TMR1_TCNT = 0x0
    076e: TMR1_TCR.7 = 1
    0774: L16 = 0x1
  L0776:
    0776: goto L078a
  L0778:
    077a: mf7b0.w = 0x0
    077e: asm: orc #h80,ccr
    0780: TMR1_TCR.7 = 0
    0784: asm: andc #h7f,ccr
    0788: L16 = 0x1
  L078a:
    079c: return

// ==== 079e sub_079e  callers: NONE
    07b0: L16 = 0x0
    07b6: if (B1 == 0) goto L07f2
    07b8: asm: orc #h80,ccr
    07ba: TMR1_TCR.7 = 0
    07c2: mf7ac.w = B0
    07ca: mf7ae.w = 0x1
    07d2: mf7b0.w = B1
    07da: mf7b2.w = A
    07de: TMR1_TCSR.7 = 0
    07e2: asm: andc #h7f,ccr
    07e6: TMR1_TCNT = 0x0
    07e8: TMR1_TCR.7 = 1
    07ee: L16 = 0x1
    07f0: r6l = 0x1
    07f0: goto L0804
  L07f2:
    07f4: mf7b0.w = 0x0
    07f8: asm: orc #h80,ccr
    07fa: TMR1_TCR.7 = 0
    07fe: asm: andc #h7f,ccr
    0802: L16 = 0x1
    0804: r6h = 0x0
    0804: r6l = 0x1
  L0804:
    0814: return

// ==== 0816 tmr1b_irq vec_CMI1B  callers: NONE
    0830: if (mf7ac.w >s mf7ae.w) goto L0860
    0836: r6 = *mf7b2.w(mf7b2.w)
    0840: if (w:mf7b0.w >=s 255) goto L0856
    0848: mf7b0.w = mf7b0.w - 1
    084e: if (mf7b0.w - 1 != 0) goto L0856
    0850: asm: orc #h80,ccr
    0852: TMR1_TCR.7 = 0
  L0856:
    085a: mf7ae.w = 0x1
    085e: goto L0866
  L0860:
    0862: mf7ae.w = r5 + 1
  L0866:
    0866: asm: orc #h80,ccr
    0868: TMR1_TCSR.7 = 0
    086c: asm: andc #h7f,ccr
    087e: return

// ==== 0880 sub_0880  callers: NONE
    0892: FRT_TIER = Al
    0898: FRT_TCSR = B0l
    089e: FRCH.w = B1
    08a2: FRT_TOCR.4 = 0
    08aa: OCRH.w = B2
    08ae: FRT_TOCR.4 = 1
    08b6: OCRH.w = B3
    08be: FRT_TCR = B4l
    08c4: FRT_TOCR = B5l
    08d4: return

// ==== 08d6 sub_08d6  callers: NONE
    08e8: L16 = 0x0
    08ee: if (B1 == 0) goto L0938
    08f4: if (mf7b8.w == 0) goto L08fc
    08fa: if (w:mf7b8.w != 255) goto L0936
  L08fc:
    08fc: asm: orc #h80,ccr
    08fe: FRT_TIER.3 = 0
    0906: mf7b4.w = B0
    090e: mf7b6.w = 0x1
    0916: mf7b8.w = B1
    091e: mf7ba.w = A
    0922: FRT_TCSR.3 = 0
    0926: asm: andc #h7f,ccr
    092a: FRCH.w = 0x0
    092e: FRT_TIER.3 = 1
    0934: L16 = 0x1
  L0936:
    0936: goto L094a
  L0938:
    093a: mf7b8.w = 0x0
    093e: asm: orc #h80,ccr
    0940: FRT_TIER.3 = 0
    0944: asm: andc #h7f,ccr
    0948: L16 = 0x1
  L094a:
    095c: return

// ==== 095e sub_095e  callers: NONE
    0970: L16 = 0x0
    0976: if (B1 == 0) goto L09b6
    0978: asm: orc #h80,ccr
    097a: FRT_TIER.3 = 0
    097e: asm: andc #h7f,ccr
    0984: mf7b4.w = B0
    098c: mf7b6.w = 0x1
    0994: mf7b8.w = B1
    099c: mf7ba.w = A
    09a0: FRT_TCSR.3 = 0
    09a4: asm: andc #h7f,ccr
    09a8: FRCH.w = 0x0
    09ac: FRT_TIER.3 = 1
    09b2: L16 = 0x1
    09b4: r6l = 0x1
    09b4: goto L09c8
  L09b6:
    09b8: mf7b8.w = 0x0
    09bc: asm: orc #h80,ccr
    09be: FRT_TIER.3 = 0
    09c2: asm: andc #h7f,ccr
    09c6: L16 = 0x1
    09c8: r6h = 0x0
    09c8: r6l = 0x1
  L09c8:
    09d8: return

// ==== 09da sub_09da vec_OCIA  callers: NONE
    09f4: if (mf7b4.w >s mf7b6.w) goto L0a24
    09fa: r6 = *mf7ba.w(mf7ba.w)
    0a04: if (w:mf7b8.w >=s 255) goto L0a1a
    0a0c: mf7b8.w = mf7b8.w - 1
    0a12: if (mf7b8.w - 1 != 0) goto L0a1a
    0a14: asm: orc #h80,ccr
    0a16: FRT_TIER.3 = 0
  L0a1a:
    0a1e: mf7b6.w = 0x1
    0a22: goto L0a2a
  L0a24:
    0a26: mf7b6.w = r5 + 1
  L0a2a:
    0a2a: asm: orc #h80,ccr
    0a2c: FRT_TCSR.3 = 0
    0a30: asm: andc #h7f,ccr
    0a42: return

// ==== 0a44 sub_0a44  callers: NONE
    0a56: L16 = 0x0
    0a5c: if (B1 == 0) goto L0aa6
    0a62: if (mf7c0.w == 0) goto L0a6a
    0a68: if (w:mf7c0.w != 255) goto L0aa4
  L0a6a:
    0a6a: asm: orc #h80,ccr
    0a6c: FRT_TIER.2 = 0
    0a74: mf7bc.w = B0
    0a7c: mf7be.w = 0x1
    0a84: mf7c0.w = B1
    0a8c: mf7c2.w = A
    0a90: FRT_TCSR.2 = 0
    0a94: asm: andc #h7f,ccr
    0a98: FRCH.w = 0x0
    0a9c: FRT_TIER.2 = 1
    0aa2: L16 = 0x1
  L0aa4:
    0aa4: goto L0ab8
  L0aa6:
    0aa8: mf7c0.w = 0x0
    0aac: asm: orc #h80,ccr
    0aae: FRT_TIER.2 = 0
    0ab2: asm: andc #h7f,ccr
    0ab6: L16 = 0x1
  L0ab8:
    0aca: return

// ==== 0acc sub_0acc  callers: NONE
    0ade: L16 = 0x0
    0ae4: if (B1 == 0) goto L0b22
    0ae6: asm: orc #h80,ccr
    0ae8: FRT_TIER.2 = 0
    0af0: mf7bc.w = B0
    0af8: mf7be.w = 0x1
    0b00: mf7c0.w = B1
    0b08: mf7c2.w = A
    0b0c: FRT_TCSR.2 = 0
    0b10: asm: andc #h7f,ccr
    0b14: FRCH.w = 0x0
    0b18: FRT_TIER.2 = 1
    0b1e: L16 = 0x1
    0b20: r6l = 0x1
    0b20: goto L0b34
  L0b22:
    0b24: mf7c0.w = 0x0
    0b28: asm: orc #h80,ccr
    0b2a: FRT_TIER.2 = 0
    0b2e: asm: andc #h7f,ccr
    0b32: L16 = 0x1
    0b34: r6h = 0x0
    0b34: r6l = 0x1
  L0b34:
    0b44: return

// ==== 0b46 sub_0b46 vec_OCIB  callers: NONE
    0b60: if (mf7bc.w >s mf7be.w) goto L0b90
    0b66: r6 = *mf7c2.w(mf7c2.w)
    0b70: if (w:mf7c0.w >=s 255) goto L0b86
    0b78: mf7c0.w = mf7c0.w - 1
    0b7e: if (mf7c0.w - 1 != 0) goto L0b86
    0b80: asm: orc #h80,ccr
    0b82: FRT_TIER.2 = 0
  L0b86:
    0b8a: mf7be.w = 0x1
    0b8e: goto L0b96
  L0b90:
    0b92: mf7be.w = r5 + 1
  L0b96:
    0b96: asm: orc #h80,ccr
    0b98: FRT_TCSR.2 = 0
    0b9c: asm: andc #h7f,ccr
    0bae: return

// ==== 0bb0 bus_tx_free  callers: 1950
    0bc8: if (mf7e5 <=u mf7e8) goto L0bd0
    0bcc: A = mf7e5 - mf7e8
    0bce: r6l = mf7e5 - mf7e8
    0bce: goto L0bd8
    0bd0: r6l = mf7e5 - mf7e8
    0bd0: r5l = mf7e8
  L0bd0:
    0bd6: A = 0x20 - (r5l - r6l)
    0bd8: r6l = 0x20 - (r5l - r6l)
  L0bd8:
    0bda: if (r6l != 0) goto L0be0
    0bde: A = 0x20
  L0be0:
    0be4: if (A <u 0x2) goto L0bec
    0be8: A = A + 0xfe
    0bea: r6l = A + 0xfe
    0bea: goto L0bf0
  L0bec:
    0bee: A = 0x0
    0bf0: r6l = 0x0
  L0bf0:
    0bfe: return

// ==== 0c00 bus_rx_empty  callers: 3968 0c4a
    0c10: A = 0xff
    0c1c: if (mf832 == mf833) goto L0c22
    0c20: A = 0x0
  L0c22:
    0c32: return

// ==== 0c34 bus_rx_get  callers: 3976 3454
    0c48: L18 = 0x0
    0c4a: r6 = bus_rx_empty({r6h:0x0})
    0c4e: L17 = r6l
    0c54: if (r6l == 0) goto L0c5a
    0c56: goto L0d1c
  L0c5a:
    0c64: L17 = mf80b[mf832]
  L0c68:
    0c70: if (L18 >=u L17) goto L0cac
    0c7c: if (mf832 == mf833) goto L0cac
    0c80: mf832 = mf832 + 1
    0c86: if (mf832 + 1 != 0x20) goto L0c8e
    0c8a: mf832 = 0x0
  L0c8e:
    0ca2: *({hi(A) + 0x0 +C:lo(A) + L18}) = mf80b[mf832]
    0ca8: L18 = L18 + 1
    0caa: goto L0c68
  L0cac:
    0cb2: mf832 = mf832 + 1
    0cb8: if (mf832 + 1 != 0x20) goto L0cc0
    0cbc: mf832 = 0x0
  L0cc0:
    0cc2: L18 = 0x1
    0cc6: L16 = 0x0
  L0cca:
    0cd2: if (L18 >u L17) goto L0d1a
    0d04: ofs10[(L16 + L16) + A].w = {(mffff[{hi(A) + 0x0 +C:lo(A) + L18}]) | 0x0:0x0 | (*({hi(A) + 0x0 +C:lo(A) + L18}))}
    0d0c: L18 = L18 + 0x2
    0d14: L16 = L16 + 1
    0d18: goto L0cca
  L0d1a:
    0d1a: goto L0d5e
  L0d1c:
    0d1e: L18 = 0x0
  L0d20:
    0d24: if (L18 >u 0x8) goto L0d3c
    0d32: *({hi(A) + 0x0 +C:lo(A) + L18}) = 0x0
    0d38: L18 = L18 + 1
    0d3a: goto L0d20
  L0d3c:
    0d3e: L18 = 0x0
  L0d40:
    0d44: if (L18 >u 0x4) goto L0d5e
    0d52: ofs10[(L18 + L18) + A].w = 0x0
    0d5a: L18 = L18 + 1
    0d5c: goto L0d40
  L0d5e:
    0d74: return

// ==== 0d76 send_word  callers: 3db4 3e28 360e 3478 1ae2
    0d8c: L17 = A
    0d94: L16 = Al
    0da0: r6 = bus_tx_put({hi(r7 + 1):0x2}, r7 + 1)
    0da6: L18 = r6l
    0dba: return

// ==== 0dbc bus_setup  callers: 1a7a
    0dca: asm: orc #h80,ccr
    0dd0: mf82f = Al
    0dd6: mf82e = 0x0
    0ddc: SMR0 = 0x2
    0de0: BRR0 = 0x1
    0de6: if (SSR0 & 0xf8 == 0) goto L0df2
    0dea: Al = RDR0
    0df0: SSR0 = 0x87
  L0df2:
    0df4: mf82b = 0x0
    0df8: mf7e7 = 0x0
    0dfc: mf832 = 0x0
    0e00: mf833 = 0x0
    0e04: mf7e5 = 0x0
    0e08: mf7e8 = 0x0
    0e0e: mf80a = 0xff
    0e14: mf831 = 0xfa
    0e1e: if (mf82f != 0x20) goto L0e34
    0e26: P9DR = (P9DR & 0xcf) | 0x20
    0e2a: mf7e4 = 0x0
    0e2e: mf830 = 0x0
    0e32: goto L0e44
  L0e34:
    0e38: P9DR = P9DR & 0xcf
    0e3c: mf7e4 = 0x1
    0e40: mf830 = 0x1
  L0e44:
    0e46: SCR0 = 0xf0
    0e48: asm: andc #h7f,ccr
    0e58: return

// ==== 0e5a sub_0e5a  callers: NONE
    0e76: return

// ==== 0e78 bus_tx_irq vec_TXI0  callers: NONE
    0e8a: L16 = 0x0
    0e8c: SCR0.7 = 0
    0e94: if (mf7e4 != 0) goto L0e9a
    0e96: goto L0f8c
  L0e9a:
    0e9e: P9DR = P9DR & 0xcf
    0ea0: SCR0.4 = 1
    0eaa: mf830 = mf830 - 1
    0eb0: if (mf830 - 1 == 0) goto L0eb6
    0eb2: goto L0f80
  L0eb6:
    0eb8: mf7e4 = 0x0
    0ec2: if (mf831 != 0xf0) goto L0ed6
    0ec8: mf7e5 = mf7e7
    0ece: mf831 = 0xfc
    0ed2: goto L0f6c
    0ed6: r6l = 0xfc
  L0ed6:
    0ed8: if (r6l != 0xfe) goto L0ee4
    0edc: mf831 = 0xfa
    0ee0: goto L0f6c
    0ee4: r6l = 0xfa
  L0ee4:
    0ee6: if (r6l != 0xf3) goto L0f0c
    0eee: mf834 = mf834 + 1
    0ef4: if (mf834 + 1 <=u 0xa) goto L0f04
    0ef8: mf831 = 0xfa
    0efe: mf834 = 0x1
    0f02: goto L0f0a
  L0f04:
    0f06: mf831 = 0xfc
  L0f0a:
    0f0a: goto L0f6c
  L0f0c:
    0f0e: if (r6l != 0xfb) goto L0f52
    0f16: if (mf82e <=u 0x5f) goto L0f32
    0f1a: mf831 = 0xfe
    0f20: mf82e = 0x0
    0f26: mf834 = 0x1
    0f2c: mf7e6 = 0x0
    0f30: goto L0f50
    0f32: r6l = 0x0
  L0f32:
    0f34: if (r6l != 0) goto L0f50
    0f38: mf82c = 0xff
    0f3e: mf831 = 0xfa
    0f44: mf82e = 0x0
    0f48: mf7e6 = 0x0
    0f4c: mf7e7 = 0x0
  L0f50:
    0f50: goto L0f6c
  L0f52:
    0f54: mf82c = 0xff
    0f5a: mf831 = 0xfa
    0f60: mf82e = 0x0
    0f64: mf7e6 = 0x0
    0f68: mf7e7 = 0x0
  L0f6c:
    0f6e: mf80a = 0xff
    0f76: mf82b = mf833
    0f7c: mf82d = 0x0
  L0f80:
    0f82: TDR0 = L16
    0f84: SCR0.7 = 1
    0f88: goto L127c
  L0f8c:
    0f90: if (mf830 != 0) goto L0fb2
    0f92: SCR0.4 = 0
    0f98: mf7e9 = 0x0
    0fa2: mf830 = mf830 + 1
    0fa8: TDR0 = L16
    0faa: SCR0.7 = 1
    0fae: goto L127c
    0fb2: r6l = L16
  L0fb2:
    0fb4: if (r6l >u 0x2) goto L0fba
    0fb6: goto L117c
  L0fba:
    0fbc: if (r6l <=u 0x3) goto L0fc2
    0fbe: goto L117c
  L0fc2:
    0fc8: P9DR = (P9DR & 0xcf) | 0x20
    0fd0: if (mf831 != 0xfe) goto L1034
    0fdc: L16 = mf7ea[mf7e6]
    0fe6: mf82c = mf7ea[mf7e6]
    0ff2: if (mf7ea[mf7e6] != 0) goto L100c
    0ff6: L16 = 0xfe
    0ffa: mf831 = 0xfc
    1000: mf830 = 0x0
    1006: mf834 = 0x1
    100a: goto L1030
  L100c:
    1010: if (mf7e9 != 0) goto L1026
    1018: mf830 = mf830 - 1
    1022: mf7e6 = mf7e6 + 1
  L1026:
    102c: mf7e9 = mf7e9 + 1
  L1030:
    1030: goto L1166
  L1034:
    1036: if (r6l != 0xfb) goto L1094
    103c: if (mf7e9 != 0) goto L104e
    1044: mf830 = mf830 - 1
    104a: L16 = 0xfb
    104c: goto L1086
  L104e:
    1058: if (mf7ea[mf7e6] != 0) goto L1076
    1060: L16 = mf82e + 0x21
    1068: mf82e = mf82e + 1
    106e: if (mf82e + 1 <=u 0x5f) goto L1074
    1072: L16 = 0xfd
  L1074:
    1074: goto L1086
  L1076:
    107e: L16 = mf7ea[r6l]
    1082: mf7e6 = r6l + 1
  L1086:
    108c: mf7e9 = mf7e9 + 1
    1090: goto L1166
    1094: r6l = mf7e9 + 1
  L1094:
    1096: if (r6l == 0xfd) goto L109c
    109a: if (r6l != 0xf5) goto L10a6
  L109c:
    10a0: L16 = mf82f
    10a2: goto L1166
    10a6: r6l = mf82f
  L10a6:
    10a8: if (r6l != 0xfa) goto L10b2
    10ac: L16 = 0xfa
    10ae: goto L1166
    10b2: r6l = 0xfa
  L10b2:
    10b4: if (r6l != 0xfc) goto L10c0
    10ba: L16 = mf82e
    10bc: goto L1166
    10c0: r6l = mf82e
  L10c0:
    10c2: if (r6l == 0xf1) goto L10c8
    10c4: goto L115e
  L10c8:
    10ce: mf830 = mf830 - 1
    10d6: if (mf7e9 != 0) goto L10f8
    10da: L16 = 0xf1
    10e8: mf7e6 = mf7c4[mf7e5] + 0x2
    10ec: mf7e7 = mf7e5
    10f2: mf82d = 0x0
    10f6: goto L1148
  L10f8:
    10fc: if (mf7e6 == 0) goto L1132
    110e: mf82d = mf7c4[mf7e7] + mf82d
    111a: L16 = mf7c4[mf7e7]
    1122: mf7e7 = mf7e7 + 1
    1128: if (mf7e7 + 1 <u 0x20) goto L1130
    112c: mf7e7 = 0x0
  L1130:
    1130: goto L1148
  L1132:
    113c: L16 = 0x0 - mf82d
    1144: mf830 = mf830 + 1
  L1148:
    114e: mf7e9 = mf7e9 + 1
    1158: mf7e6 = mf7e6 - 1
    115c: goto L1166
    115e: r6l = mf7e6 - 1
  L115e:
    1160: if (r6l != 0xf9) goto L1166
    1164: L16 = 0xf9
  L1166:
    116c: mf830 = mf830 + 1
    1172: TDR0 = L16
    1174: SCR0.7 = 1
    1178: goto L127c
    117c: r6l = L16
  L117c:
    117e: mf830 = r6l + 1
    1184: if (r6l + 1 >u 0x5) goto L118a
    1186: goto L1274
  L118a:
    118e: P9DR = P9DR & 0xcf
    1196: if (mf831 != 0xfa) goto L11f6
    119e: if (mf82f != 0x20) goto L11de
    11a2: mf830 = 0x0
    11a6: mf7e4 = 0x0
    11ae: if (mf834 != 0) goto L11be
    11b2: mf831 = 0xfb
    11b8: mf7e6 = 0x1
    11bc: goto L11dc
    11be: r6l = 0x1
  L11be:
    11c0: mf834 = r6l + 1
    11c6: if (r6l + 1 <=u 0xa) goto L11d0
    11ca: mf834 = 0x0
    11ce: goto L11dc
  L11d0:
    11d2: mf831 = 0xfe
    11d8: mf7e6 = 0x0
  L11dc:
    11dc: goto L11ea
  L11de:
    11e0: mf7e4 = 0x1
    11e6: mf830 = 0x66
  L11ea:
    11ec: mf82e = 0x0
    11f0: SCR0.7 = 1
    11f4: goto L126e
    11f6: r6l = 0x0
  L11f6:
    11f8: if (r6l != 0xfb) goto L120c
    11fc: mf830 = 0xc
    1202: mf7e4 = 0x1
    1206: SCR0.7 = 1
    120a: goto L126e
    120c: r6l = 0x1
  L120c:
    120e: if (r6l != 0xfe) goto L1222
    1212: mf830 = 0x34
    1218: mf7e4 = 0x1
    121c: SCR0.7 = 1
    1220: goto L126e
    1222: r6l = 0x1
  L1222:
    1224: if (r6l != 0xfc) goto L123e
    1228: mf831 = 0xf3
    122e: mf7e4 = 0x1
    1234: mf830 = 0xc
    1238: SCR0.7 = 1
    123c: goto L126e
    123e: r6l = 0xc
  L123e:
    1240: if (r6l != 0xf1) goto L125a
    1244: mf830 = 0xc
    124a: mf831 = 0xf0
    1250: mf7e4 = 0x1
    1254: SCR0.7 = 1
    1258: goto L126e
    125a: r6l = 0x1
  L125a:
    125c: if (r6l != 0xf9) goto L126a
    1260: mf831 = 0xf3
    1264: SCR0.4 = 1
    1268: goto L126e
  L126a:
    126a: SCR0.4 = 1
  L126e:
    1270: TDR0 = L16
    1272: goto L127c
  L1274:
    1276: TDR0 = L16
    1278: SCR0.7 = 1
  L127c:
    127c: asm: orc #h80,ccr
    127e: SSR0.7 = 0
    1282: asm: andc #h7f,ccr
    1294: return

// ==== 1296 bus_rx_irq vec_ERI0  callers: NONE
    12ac: mf80b[mf82b] = RDR0
    12b4: if (SSR0 & 0x38 == 0) goto L12ce
    12ba: SSR0 = SSR0 & 0xc7
    12c2: mf82b = mf833
    12ca: mf80b[mf833] = 0x0
  L12ce:
    12ce: SSR0.6 = 0
    12e0: mf82d = mf80b[{r6h:mf82b}] + mf82d
    12e8: if (mf7e4 == 0) goto L12f4
    12f0: mf830 = mf830 + 1
  L12f4:
    12fe: if (mf82b == mf833) goto L1304
    1300: goto L167e
  L1304:
    130a: if (mf80a == 0xff) goto L1310
    130c: goto L167e
  L1310:
    1318: if (mf80b[{r6h:mf82b}] != 0) goto L131e
    131a: goto L167e
  L131e:
    1320: mf82d = 0x0
    1326: mf830 = 0x34
    132c: mf7e4 = 0x1
    133a: if (mf80b[{r6h:mf82b}] != 0xfa) goto L138c
    1342: if (mf831 == 0xf4) goto L138c
    1346: mf82e = 0x0
    134a: mf7e6 = 0x0
    134e: mf7e7 = 0x0
    1358: if (mf82f != 0x20) goto L1374
    135c: mf830 = 0x0
    1360: mf7e4 = 0x0
    1366: mf831 = 0xfa
    136c: TDR0 = 0x0
    136e: SCR0.7 = 1
    1372: goto L1388
  L1374:
    1378: if (mf834 != 0) goto L1382
    137c: mf831 = 0xf5
    1380: goto L1388
  L1382:
    1384: mf831 = 0xfd
  L1388:
    1388: goto L167e
  L138c:
    1392: if (mf831 != 0xf3) goto L13ec
    13a2: if (mf80b[{r6h:mf82b}] != mf82f) goto L13d0
    13ae: if (mf7e5 != mf7e8) goto L13b8
    13b2: mf831 = 0xfc
    13b6: goto L13be
  L13b8:
    13ba: mf831 = 0xf1
  L13be:
    13c0: mf830 = 0x0
    13c4: mf7e4 = 0x0
    13c8: TDR0 = 0x0
    13ca: SCR0.7 = 1
    13ce: goto L13e2
  L13d0:
    13da: if (mf80b[{r6h:mf82b}] != 0xf1) goto L13e2
    13de: mf831 = 0xf4
  L13e2:
    13e4: mf834 = 0x1
    13e8: goto L167e
    13ec: r6l = 0x1
  L13ec:
    13ee: if (r6l != 0xfd) goto L1452
    13fe: if (mf80b[{r6h:mf82b}] != mf82f) goto L1422
    140a: if (mf7e7 == mf82f) goto L1420
    140e: mf830 = 0x0
    1412: mf7e4 = 0x0
    1416: mf7e7 = mf82f
    141a: TDR0 = 0x0
    141c: SCR0.7 = 1
  L1420:
    1420: goto L144e
  L1422:
    142c: if (mf80b[{r6h:mf82b}] != 0xfe) goto L1436
    1430: mf831 = 0xf3
    1434: goto L144e
  L1436:
    1440: if (mf7e7 == mf82f) goto L144e
    144a: mf82e = mf80b[{r6h:mf82b}]
  L144e:
    144e: goto L167e
  L1452:
    1454: if (r6l != 0xf5) goto L14c4
    1460: if (mf80b[{r6h:mf82b}] != 0xfb) goto L1472
    1468: if (mf7e6 == 0xfd) goto L1472
    146c: mf7e6 = 0xfb
    1470: goto L14a8
  L1472:
    1478: if (mf7e6 != 0xfb) goto L14a8
    147c: mf7e6 = 0x0
    148e: if (mf80b[{r6h:mf82b}] != mf82f) goto L14a8
    1492: mf830 = 0x0
    1496: mf7e4 = 0x0
    149c: mf7e6 = 0xfd
    14a2: TDR0 = 0x0
    14a4: SCR0.7 = 1
  L14a8:
    14b2: if (mf80b[{r6h:mf82b}] != 0xfd) goto L14c0
    14b6: mf831 = 0xfd
    14bc: mf834 = 0x1
  L14c0:
    14c0: goto L167e
  L14c4:
    14c6: if (r6l != 0xfb) goto L1532
    14cc: if (mf82e == 0) goto L1506
    14e2: if ({r6h:mf80b[{r6h:mf82b}]} != {0x0 + 0x0 +C:mf82e + 0x20}) goto L1504
    14f2: mf7ea[{r6h:mf7e6}] = mf80b[mf82b]
    14fa: mf7e6 = mf7e6 + 1
    1500: mf7ea[mf7e6 + 1] = 0x0
  L1504:
    1504: goto L1524
  L1506:
    1518: if (mf7e9[{r6h:mf7e6}] == mf80b[{r6h:mf82b}]) goto L1524
    1520: mf7e6 = mf7e6 - 1
  L1524:
    1526: mf830 = 0x0
    152a: mf7e4 = 0x0
    152e: goto L167e
    1532: r6l = 0x0
  L1532:
    1534: if (r6l != 0xf0) goto L1550
    1538: mf831 = 0xfc
    153e: mf830 = 0x0
    1542: mf7e4 = 0x0
    1546: TDR0 = 0x0
    1548: SCR0.7 = 1
    154c: goto L167e
    1550: r6l = 0x0
  L1550:
    1552: if (r6l != 0xf4) goto L157e
    155e: mf836 = mf80b[{r6h:mf82b}] + 0x1
    156a: mf80a = mf80b[mf82b]
    1576: mf82d = mf80b[mf82b] + mf82d
    157a: goto L167e
    157e: r6l = mf80b[mf82b] + mf82d
    157e: r6h = mf80b[mf82b]
  L157e:
    1580: if (r6l == 0xf2) goto L1586
    1582: goto L1640
  L1586:
    1590: if (mf80b[{r6h:mf82b}] != 0xf1) goto L15a4
    1598: if (mf7e9 == 0xf4) goto L15a4
    159c: mf7e9 = 0xf1
    15a0: goto L163e
  L15a4:
    15aa: if (mf7e9 != 0xf1) goto L15c2
    15ae: mf7e9 = 0xf4
    15bc: mf836 = mf80b[{r6h:mf82b}] + 0x1
    15c0: goto L163e
    15c2: r6l = mf82b
  L15c2:
    15c4: if (r6l != 0xf4) goto L15fc
    15ca: if (mf836 != 0) goto L15f0
    15ce: mf80a = 0xff
    15d6: mf82b = mf833
    15dc: mf82d = 0x0
    15e6: mf80b[{r6h:mf833}] = 0x0
    15ec: mf7e9 = 0x0
  L15f0:
    15f6: mf836 = mf836 - 1
    15fa: goto L163e
  L15fc:
    160a: if (mf80b[{r6h:mf82b}] != mf82f) goto L1638
    1616: if (mf7e5 != mf7e8) goto L1620
    161a: mf831 = 0xfc
    161e: goto L1626
  L1620:
    1622: mf831 = 0xf1
  L1626:
    1628: mf830 = 0x0
    162c: mf7e4 = 0x0
    1630: TDR0 = 0x0
    1632: SCR0.7 = 1
    1636: goto L163e
  L1638:
    163a: mf831 = 0xf3
  L163e:
    163e: goto L167e
  L1640:
    1642: if (r6l != 0xfe) goto L167e
    1646: mf830 = 0x0
    164a: mf7e4 = 0x0
    1656: mf82e = mf80b[{r6h:mf82b}]
    166c: if (mf80b[mf82b] == mf7ea[mf7e6]) goto L167e
    1670: mf831 = 0xfa
    1676: mf82e = 0x0
    167a: mf7e7 = 0x0
  L167e:
    1684: if (mf80a >u 0x8) goto L16f8
    168a: if (mf836 != 0) goto L16ec
    1690: if (mf82d != 0) goto L16b0
    1698: if (mf835 <=u 0x3) goto L16b0
    169e: if (mf837 != 0) goto L16b0
    16a4: mf833 = mf82b
    16aa: mf831 = 0xf2
    16ae: goto L16cc
  L16b0:
    16b2: mf830 = 0x0
    16b8: mf831 = 0xf9
    16be: mf7e4 = 0x0
    16c2: TDR0 = 0x0
    16c4: SCR0.7 = 1
    16c8: mf837 = 0x0
  L16cc:
    16ce: mf80a = 0xff
    16d6: mf82b = mf833
    16dc: mf82d = 0x0
    16e8: mf80b[mf833] = 0x0
  L16ec:
    16f2: mf836 = mf836 - 1
    16f6: goto L1732
    16f8: r6l = mf836 - 1
  L16f8:
    16fa: if (r6l == 0xff) goto L1732
    1700: if (mf836 != 0) goto L1728
    1704: mf80a = 0xff
    170c: mf82b = mf833
    1712: mf82d = 0x0
    171e: mf80b[mf833] = 0x0
    1724: mf831 = 0xf2
  L1728:
    172e: mf836 = mf836 - 1
  L1732:
    1738: if (mf80a >u 0x8) goto L1786
    1744: if (mf832 <=u mf82b) goto L174e
    1748: mf835 = mf832 - mf82b
    174c: r6l = mf832 - mf82b
    174c: goto L1758
    174e: r6l = mf832 - mf82b
    174e: r5l = mf82b
  L174e:
    1754: mf835 = 0x20 - (r5l - r6l)
    1758: r6l = 0x20 - (r5l - r6l)
  L1758:
    175a: if (r6l != 0) goto L1762
    175e: mf835 = 0x1f
  L1762:
    1768: if (mf835 <=u 0x2) goto L1780
    1770: mf82b = mf82b + 1
    1776: if (mf82b + 1 != 0x20) goto L177e
    177a: mf82b = 0x0
  L177e:
    177e: goto L1786
  L1780:
    1782: mf837 = 0x1
  L1786:
    1786: asm: andc #h7f,ccr
    1796: return

// ==== 1798 send_word_param  callers: 3dda 216c 3d0e 3c74 3c84 39b8 3a0a 3a1a 38f6 392e 393e 38a6 38b6 375e 3822 36fc 1f36 20f6 1f58 370e 361a 363a 3674 3684 3532 3546 35a8 35b8 3172 31ae 31cc 31dc 2c70 2c80 2ba4 2bc6 23e4 240a 1ea8 1eba 1d24 1ad8
    17b0: L19 = A
    17b8: L18 = Al
    17c0: L17 = B0
    17c8: L16 = B0l
    17d4: r6 = bus_tx_put({hi(r7 + 1):0x4}, r7 + 1)
    17da: L20 = r6l
    17e0: sp op
    17ee: return

// ==== 17f0 sub_17f0  callers: NONE
    1802: sp op
    1808: Al = L6
    1810: L12 = L5
    1818: L11 = B4
    1820: L10 = B4l
    1828: L9 = B5
    1830: L8 = B5l
    183c: r6 = bus_tx_put({hi(r7 + 1):0x6}, r7 + 1)
    1842: A = r6l
    1848: sp op
    1856: return

// ==== 1858 send_word_byte  callers: 3874 383e 351c 3566 34ba 34d4
    186e: L17 = A
    1876: L16 = Al
    187e: L15 = B0l
    188a: r6 = bus_tx_put({hi(r7 + 1):0x3}, r7 + 1)
    1890: L18 = r6l
    18a4: return

// ==== 18a6 send_5bytes  callers: 33b0 341c
    18be: L19 = A
    18c6: L18 = Al
    18ce: L17 = B0
    18d6: L16 = B0l
    18de: L15 = B1l
    18ea: r6 = bus_tx_put({hi(r7 + 1):0x5}, r7 + 1)
    18f0: L20 = r6l
    18f6: sp op
    1904: return

// ==== 1906 bus_tx_put  callers: 0da0 17d4 1a4e 188a 18ea 183c
    191a: L18 = 0xff
    1926: if (mf832 <=u mf833) goto L1930
    192a: L17 = mf832 - mf833
    192e: r6l = mf832 - mf833
    192e: goto L193a
    1930: r6l = mf832 - mf833
    1930: r5l = mf833
  L1930:
    1936: L17 = 0x20 - (r5l - r6l)
    193a: r6l = 0x20 - (r5l - r6l)
  L193a:
    193c: if (r6l != 0) goto L1944
    1940: L17 = 0x1f
  L1944:
    194a: if (L17 >u 0x2) goto L1950
    194c: goto L19dc
  L1950:
    1950: r6 = bus_tx_free(r6)
    1958: L17 = r6l
    195e: if (Al >u r6l) goto L19da
    1966: L17 = mf7e8
    1970: mf7c4[mf7e8] = Al
    1976: L16 = 0x0
  L197a:
    1984: if (Al <=u L16) goto L19ba
    198c: L17 = L17 + 1
    1992: if (L17 + 1 != 0x20) goto L199a
    1996: L17 = 0x0
  L199a:
    19aa: mf7c4[r6l] = *({hi(B0) + 0x0 +C:lo(B0) + L16})
    19b4: L16 = L16 + 1
    19b8: goto L197a
  L19ba:
    19c0: L17 = L17 + 1
    19c6: if (L17 + 1 != 0x20) goto L19ce
    19ca: L17 = 0x0
  L19ce:
    19d0: L18 = 0x0
    19d6: mf7e8 = L17
  L19da:
    19da: goto L19e0
  L19dc:
    19de: L18 = 0x80
  L19e0:
    19f4: return

// ==== 19f6 send_8bytes  callers: 3b9a
    1a08: sp op
    1a0e: A = L4
    1a14: Al = L3
    1a1c: L12 = B5
    1a24: L11 = B5l
    1a2c: L10 = B6
    1a34: L9 = B6l
    1a3c: L8 = B7
    1a44: L7 = B7l
    1a4e: r6 = bus_tx_put({hi(r7):0x8}, r7)
    1a54: L6 = r6l
    1a5c: sp op
    1a6a: return

// ==== 1a6c main  callers: 0124
    1a70: mf8b9 = 0x59
    1a74: r6 = port_timer_setup({r6h:0x59})
    1a7a: r6 = bus_setup({r6h:0x31})
    1a7e: r6 = start_up_needle_search(r6)
  L1a82:
    1a82: r6 = handle_message(r6)
    1a90: if (mf844 <u mf8b9) goto L1aec
    1a96: if (mf849 != 0) goto L1aec
    1a9c: if (mf852 != 0) goto L1aec
    1aa4: if (mf84c != 0x1) goto L1aec
    1aaa: if (mf848 != 0) goto L1aec
    1aae: mf84b = 0x2
    1ab4: mf84c = 0x0
    1ac6: r6 = tmr0_every(0x1b9a)
    1ad8: r6 = send_word_param(0x7100)
    1ae2: r6 = send_word(0x710a)
    1ae8: mf844 = 0x0
  L1aec:
    1af2: if (mf853 != 0x1) goto L1af8
    1af4: r6 = learn_step({r6h:mf853})
  L1af8:
    1afe: if (mf84b != 0x1) goto L1b56
    1b06: if (mf847 != 0x1) goto L1b56
    1b0c: if (mf848 != 0) goto L1b56
    1b14: if (mf84a != 0x1) goto L1b56
    1b1c: if (mf84c != 0x1) goto L1b56
    1b22: if (mf8bc != 0) goto L1b56
    1b32: r6 = tmr0_every(0x1b9a)
    1b3a: r6 = control_step(r6)
    1b4e: r6 = tmr0_every(0x1b9a)
  L1b56:
    1b56: goto L1a82

// ==== 1b5a adc_irq vec_ADI  callers: NONE
    1b6a: mf838 = ADDRA
    1b70: mf839 = ADDRB
    1b76: mf83a = ADDRD
    1b7c: mf83b = ADDRA
    1b80: asm: orc #h80,ccr
    1b86: ADCSR = ADCSR & 0x9f
    1b88: asm: andc #h7f,ccr
    1b98: return

// ==== 1b9a tick_5s  callers: NONE
    1bac: if (mf845 != 0) goto L1bb6
    1bb0: mf84a = 0x1
    1bb4: goto L1bbc
    1bb6: r6l = 0x1
  L1bb6:
    1bb8: mf845 = r6l - 1
  L1bbc:
    1bc0: if (mf849 != 0) goto L1bcc
    1bc8: mf844 = mf844 + 1
  L1bcc:
    1bd2: if (mf848 != 0x1) goto L1bda
    1bd6: mf844 = 0x0
  L1bda:
    1be8: return

// ==== 1bea set_wait_done  callers: NONE
    1bfa: mf854 = 0x1
    1c0c: return

// ==== 1c0e start_up_needle_search  callers: 1a7e
    1c20: sp op
    1c24: r6 = write_dac_b(0xff80)
    1c2a: P6DR = 0x5f
    1c2c: asm: orc #h80,ccr
    1c30: ADCSR = 0x73
    1c32: asm: andc #h7f,ccr
    1c44: r6 = tmr1a_every(0x2bee, 0x2, 0xff)
    1c4e: mf854 = 0x0
  L1c52:
    1c56: if (mf854 != 0) goto L1c76
    1c68: r6 = tmr1b_every(0x1bea, 0xc8, 0x1)
    1c70: r6 = handle_message(r6)
    1c74: goto L1c52
  L1c76:
    1c84: r6 = tmr1a_every(0x2bee, 0x2, 0x0)
    1c8c: asm: orc #h80,ccr
    1c90: ADCSR = 0x64
    1c92: asm: andc #h7f,ccr
    1c96: mf84e = 0x0
    1c9a: mf83c = 0x0
    1c9e: mf854 = 0x0
    1cb2: r6 = tmr1a_every(0x2cb2, 0x2, 0xff)
    1cca: r6 = tmr1b_every(0x1bea, 0x9c40, 0x1)
  L1cd2:
    1cd6: if (mf854 != 0) goto L1d18
    1cde: if (mf84e != 0x1) goto L1d12
    1ce2: mf854 = 0x1
    1cf4: r6 = tmr1a_every(0x2cb2, 0x5, 0x0)
    1d0a: r6 = tmr1b_every(0x1bea, 0x7d0, 0x0)
  L1d12:
    1d12: r6 = handle_message(r6)
    1d16: goto L1cd2
  L1d18:
    1d24: r6 = send_word_param(0x7186, mf83c)
    1d2a: asm: orc #h80,ccr
    1d30: ADCSR = ADCSR & 0x9f
    1d32: asm: andc #h7f,ccr
    1d36: P6DR = 0x3f
    1d3a: A = 0x0
  L1d3c:
    1d40: if (A >=u 0x3) goto L1d4e
    1d42: r6 = handle_message({r6h:A})
    1d4a: A = A + 1
    1d4c: goto L1d3c
  L1d4e:
    1d50: P6DR = 0xff
    1d52: asm: orc #h80,ccr
    1d56: ADCSR = 0x73
    1d5a: ISCR = 0x1
    1d5c: IER = 0x1
    1d5e: asm: andc #h7f,ccr
    1d62: mf84a = 0x0
    1d66: mf848 = 0x0
    1d6a: mf844 = 0x0
    1d72: mf840.w = 0x14
    1d78: mf84b = 0x0
    1d7c: mf84c = 0x0
    1d80: mf847 = 0x0
    1d86: mf84d = 0x1
    1d8c: mf84f = 0x0
    1d90: mf852 = 0x0
    1d94: mf853 = 0x0
    1d98: mf8bc = 0x0
    1d9c: mf8bb = 0x0
    1dae: r6 = tmr1a_every(0x2bee, 0xc, 0x0)
    1dc6: r6 = tmr1a_every(0x2bee, 0xc, 0xff)
    1dd2: sp op
    1de2: return

// ==== 1de4 port_timer_setup  callers: 1a74
    1df6: SYSCR = 0xc5
    1dfa: P1DDR = 0xff
    1dfe: P2DDR = 0x0
    1e02: P3DDR = 0xff
    1e04: P4DDR = 0xff
    1e08: P6DDR = 0x7f
    1e0c: P8DDR = 0xfc
    1e10: P9DDR = 0xf0
    1e12: asm: orc #h80,ccr
    1e1c: L16 = 0x13
    1e2a: r6 = tmr0_setup({r6h:0x13}, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    1e32: sp op
    1e3c: {r6h:0x0} = 0x12
    1e4a: r6 = tmr1_setup(0x12, 0x0, 0x0, 0xf0, 0xff, {r6h:0x0}, {r6h:0x0}, {r6h:0xf0}, {r6h:0xff})
    1e52: sp op
    1e56: ADCSR = 0x73
    1e58: asm: andc #h7f,ccr
    1e6a: return

// ==== 1e6c limit_irq vec_IRQ0  callers: NONE
    1e82: if (mf839 <=u 0x10) goto L1eb0
    1e86: if (mf839 >=u 0xf0) goto L1eb0
    1e8a: P6DR = 0x3f
    1e8e: L16 = 0x0
  L1e90:
    1e94: if (L16 >=u 0x4) goto L1e9c
    1e98: L16 = L16 + 1
    1e9a: goto L1e90
  L1e9c:
    1e9e: P6DR = 0xff
    1ea8: r6 = send_word_param(0x7109, 0x0)
    1eae: goto L1ec0
  L1eb0:
    1eba: r6 = send_word_param(0x7109, 0x1)
  L1ec0:
    1ed0: return

// ==== 1ed2 begin_regulation  callers: 36c0
    1ee4: sp op
    1ee8: mf849 = 0x0
    1eec: mf844 = 0x0
    1ef0: mf84a = 0x0
    1ef6: mf845 = 0x1
    1f02: if (w:mf842.w != 1) goto L1f3e
    1f08: mf840.w = 0x7
    1f10: A = 0x6
    1f14: L10 = 0x2
    1f1a: L8 = 0x0
    1f22: L12 = 0xffff
    1f2a: if (mf8bc != 0) goto L1f3c
    1f36: r6 = send_word_param(0x7104, 0x1)
  L1f3c:
    1f3c: goto L1fb2
  L1f3e:
    1f46: if (w:mf840.w == 7) goto L1f50
    1f4e: if (mf84f != 0x1) goto L1f5e
  L1f50:
    1f58: r6 = send_word_param(0x7104, 0x0)
  L1f5e:
    1f6e: mf840.w = m3e44[mf83e + mf83e].w
    1f74: if (m3e44[mf83e + mf83e].w <=u mf842.w) goto L1f8a
    1f78: A = (m3e44[mf83e + mf83e].w) - mf842.w
    1f7c: L10 = 0x0
    1f84: L12 = 0x1
    1f88: goto L1f9c
    1f8a: r5 = (m3e44[mf83e + mf83e].w) - mf842.w
    1f8a: r6 = 0x1
  L1f8a:
    1f8c: A = r6 - r5
    1f90: L10 = 0x1
    1f98: L12 = 0xffff
  L1f9c:
    1fa2: if (mf848 != 0x1) goto L1faa
    1fa8: A = 0x6
  L1faa:
    1fae: mf840.w = mf842.w
  L1fb2:
    1fba: if (w:mf840.w <=u 1) goto L1fe0
    1fc4: if (w:mf840.w >=u 14) goto L1fe0
    1fcc: if (w:A >=u 8) goto L1fe0
    1fd2: A = 0x6
    1fd6: L10 = 0x2
    1fdc: L8 = 0xa
  L1fe0:
    1fe6: if (w:A >u 5) goto L1fec
    1fe8: goto L20e8
  L1fec:
    1ff2: if (L10 != 0x1) goto L2060
    1ff6: L9 = 0x0
  L1ffa:
    2000: if (L9 >=u 0xff) goto L2026
    2010: if (m4044[L9 + L9].w != mf842.w) goto L201a
    2016: L8 = L9
  L201a:
    2020: L9 = L9 + 1
    2024: goto L1ffa
  L2026:
    2030: if (L8 >=u mf83c) goto L2058
    2042: if (0xff - mf83c <=s Al) goto L2050
    204a: L8 = Al + mf83c
    204e: goto L2058
  L2050:
    2054: L8 = mf83c
  L2058:
    205c: L12 = 0x1
  L2060:
    2064: if (L10 != 0) goto L20be
    2068: L9 = 0xff
  L206c:
    2070: if (L9 == 0) goto L2096
    2080: if (m4044[L9 + L9].w != mf842.w) goto L208a
    2086: L8 = L9
  L208a:
    2090: L9 = L9 - 1
    2094: goto L206c
  L2096:
    20a0: if (L8 <=u mf83c) goto L20b6
    20a8: if (Al >=u mf83c) goto L20b2
    20ac: L8 = mf83c - Al
    20b0: goto L20b6
    20b2: r5l = mf83c - Al
  L20b2:
    20b2: L8 = r5l
  L20b6:
    20ba: L12 = 0xffff
  L20be:
    20c2: r6 = look_up_learned_position(mf840.w)
    20c6: L7 = r6l
    20cc: if (r6l == 0) goto L20d6
    20d2: L8 = L7
  L20d6:
    20da: mf83c = L8
    20e2: if (mf8bc != 0) goto L20e8
    20e4: r6 = write_dac_a({r6h:mf8bc})
  L20e8:
    20ec: mf850.w = L12
    20f6: r6 = send_word_param(0x7108, L12)
    2100: sp op
    2110: return

// ==== 2112 write_dac_a  callers: 3da6 20e4 3860 3602 319a 2cfa 2bd8 23ce
    2126: P4DR = mf83c
    212a: L16 = 0x0
  L212c:
    2130: if (L16 >=u 0x1) goto L2138
    2134: L16 = L16 + 1
    2136: goto L212c
  L2138:
    2140: P6DR = ((P6DR & 0xfe) & 0xf7) & 0xef
    2144: L16 = 0x0
  L2146:
    214a: if (L16 >=u 0x1) goto L2152
    214e: L16 = L16 + 1
    2150: goto L2146
  L2152:
    2156: P6DR = P6DR | 0x1f
    215e: if (mf84e != 0x1) goto L2172
    216c: r6 = send_word_param(0x7186, mf83c)
  L2172:
    2182: return

// ==== 2184 write_dac_b  callers: 1c24
    2198: P4DR = Al
    219e: P6DR = P6DR | 0x1f
    21a2: L16 = 0x0
  L21a4:
    21a8: if (L16 >=u 0x1) goto L21b0
    21ac: L16 = L16 + 1
    21ae: goto L21a4
  L21b0:
    21b6: P6DR = (P6DR & 0xf7) & 0xef
    21ba: L16 = 0x0
  L21bc:
    21c0: if (L16 >=u 0x1) goto L21c8
    21c4: L16 = L16 + 1
    21c6: goto L21bc
  L21c8:
    21cc: P6DR = P6DR | 0x1f
    21de: return

// ==== 21e0 control_step  callers: 1b3a
    21f2: sp op
    21f8: L8 = mf850.w
    2208: L6 = m3e44[mf83e + mf83e].w
    2210: L9 = mf83e
    221a: if (mf849 != 0x1) goto L2232
    2220: L4 = mf8c0.w
    2226: L12 = 0x2
    222c: L10 = 0x1
    2230: goto L2246
  L2232:
    2236: L4 = mf840.w
    223c: L12 = 0x2
    2242: L10 = 0x1
  L2246:
    2248: L11 = 0x4
    2254: if (w:L4 <u 140) goto L2262
    2258: L11 = 0xa
    225e: L12 = 0x5
  L2262:
    227e: r6 = coarse_step(L4, {hi(L6):L11}, {hi(L6):L10}, L6, 0x7)
    2286: sp op
    2288: L21 = r6l
    228e: if (r6l == 0) goto L2294
    2290: goto L238c
  L2294:
    22b0: r6 = fine_step(L12, {hi(A):{hi(L6):L10}}, {hi(A):L6}, A, 0xa, {hi(L6):L11}, {hi(L6):L10}, L6, 0x7)
    22b4: sp op
    22b6: L29 = r6l
    22bc: if (r6l == 0) goto L22c2
    22be: goto L2370
  L22c2:
    22c6: if (mf849 != 0) goto L2342
    22d0: if (w:mf840.w == 7) goto L2342
    22e8: r6 = fine_step({hi(L6):L10}, {hi({hi(L6):L11}):0x1}, {hi({hi(L6):L11}):0x1}, {hi(L6):L11}, 0xf, {hi(A):{hi(L6):L10}}, {hi(A):L6}, A, 0xa, {hi(L6):L11}, {hi(L6):L10}, L6, 0x7)
    22ec: sp op
    22ee: L37 = r6l
    22f4: if (r6l == 0) goto L22fc
    22fa: if (mf8be == 0) goto L233c
  L22fc:
    22fe: mf846 = 0x1
    2304: mf850.w = 0x0
    230a: mf849 = 0x1
    2310: mf8be = 0x0
    2318: mf8c0.w = {hi(A):{hi(L6):L10}}
    2320: if (mf853 != 0) goto L233a
    2332: r6 = store_learned_position({hi(mf840.w):L33}, {hi(mf840.w):mf83c}, mf840.w, {hi({hi(L6):L11}):0x1}, {hi({hi(L6):L11}):0x1}, {hi(L6):L11}, 0xf, {hi(A):{hi(L6):L10}}, {hi(A):L6}, A, 0xa, {hi(L6):L11}, {hi(L6):L10}, L6, 0x7)
  L233a:
    233a: goto L2342
  L233c:
    233e: mf8be = r6l + 1
  L2342:
    234a: if (w:mf840.w != 7) goto L236e
    2352: if (mf84f != 0x1) goto L236e
    2356: mf850.w = 0x0
    235c: mf849 = 0x1
    2364: mf8c0.w = {hi(A):{hi(L6):L10}}
    236a: mf8be = 0x0
  L236e:
    236e: goto L238a
  L2370:
    2376: if (mf849 != 0x1) goto L238a
    237a: mf849 = 0x0
    237e: mf8be = 0x0
    2386: mf850.w = 0x1
  L238a:
    238a: goto L23a8
  L238c:
    238e: mf8be = 0x0
    2398: if (mf849 != 0x1) goto L23a8
    239c: mf849 = 0x0
    23a4: mf850.w = 0x1
  L23a8:
    23b0: if (w:mf840.w != 7) goto L23b8
    23b4: mf83c = 0x0
  L23b8:
    23bc: mf83d = L17
    23c4: mf845 = mf846
    23ca: mf84a = 0x0
    23ce: r6 = write_dac_a({r6h:0x0}, {hi({hi(L6):L11}):0x1}, {hi({hi(L6):L11}):0x1}, {hi(L6):L11}, 0xf, {hi(A):{hi(L6):L10}}, {hi(A):L6}, A, 0xa, {hi(L6):L11}, {hi(L6):L10}, L6, 0x7)
    23dc: if (0x7 == mf850.w) goto L2410
    23e4: r6 = send_word_param(0x7108, {hi({hi(L6):L11}):0x1}, {hi({hi(L6):L11}):0x1}, {hi(L6):L11}, 0xf, {hi(A):{hi(L6):L10}}, {hi(A):L6}, A, mf850.w, mf850.w, {hi(L6):L11}, {hi(L6):L10}, L6, 0x7)
    23ee: if (mf850.w != 0) goto L2410
    23f8: if (w:mf840.w == 7) goto L2410
    23fe: if (mf84f != 0) goto L2410
    240a: r6 = send_word_param(0x7107, mf840.w, {hi(L6):L11}, {hi(L6):L10}, L6, 0x7)
  L2410:
    2414: sp op
    2424: return

// ==== 2426 fine_step  callers: 22b0 22e8
    2438: sp op
    244a: L2 = m3e44[mf83d + mf83d].w
    2450: if (B9 <=u m3e44[mf83d + mf83d].w) goto L2462
    2458: L8 = B9 - (m3e44[mf83d + mf83d].w)
    245e: A = 0x3
    2460: goto L2472
    2462: r5 = m3e44[mf83d + mf83d].w
  L2462:
    246a: L8 = r5 - B9
    2470: A = 0x2
  L2472:
    2476: L6 = 0x2
    2482: if (w:L0 <u 140) goto L248c
    2488: L6 = 0x5
  L248c:
    2496: if (L8 <=u L6) goto L249c
    2498: goto L2584
  L249c:
    24ae: if (0x10e - B7l >u L0) goto L24ba
    24b4: L12 = 0x10e
    24b8: goto L24c6
    24ba: r6 = 0x10e
  L24ba:
    24c2: L12 = {r6h + 0x0 +C:r6l + B7l}
  L24c6:
    24d2: if (B7l <u L0) goto L24de
    24d8: L10 = 0x7
    24dc: goto L24e4
    24de: r5 = L0
    24de: r6 = 0x7
  L24de:
    24e0: L10 = r5 - r6
  L24e4:
    24ee: if (L10 >u B9) goto L24fa
    24f8: if (B9 <=u L12) goto L2576
  L24fa:
    2504: if (L10 <=u B9) goto L2530
    250c: if (mf83c == 0xff) goto L2530
    2514: if (mf781 != 0xff) goto L2520
    251c: mf780 = mf780 + 1
    2520: r5 = B9
  L2520:
    2526: mf83c = mf83c + 1
    252c: mf781 = 0x1
  L2530:
    2536: if (L12 >=u r5) goto L2560
    253c: if (mf83c == 0) goto L2560
    2544: if (mf781 != 0x1) goto L2550
    254c: mf780 = mf780 + 1
  L2550:
    2556: mf83c = mf83c - 1
    255c: mf781 = 0xff
  L2560:
    2564: mf846 = B8l
    256a: A = 0x1
    2570: mf850.w = 0x1
    2574: goto L2584
  L2576:
    2578: A = 0x0
    257c: mf850.w = 0x0
    2580: mf781 = 0x0
  L2584:
    258a: sp op
    2598: return

// ==== 259a coarse_step  callers: 227e
    25ac: sp op
    25ba: L2 = m3e44[mf83d + mf83d].w
    25c0: L12 = 0x1
    25d0: L10 = {hi(L0) + 0x0 +C:lo(L0) + B7l}
    25e0: L8 = L0 - B7l
    25e8: L4 = 0x2
    25f4: if (w:L0 <u 120) goto L25fe
    25fa: L4 = 0x5
  L25fe:
    2608: if (B9 <=u L2) goto L2616
    260c: L6 = B9 - L2
    2612: A = 0x4
    2614: goto L2626
    2616: r5 = L2
  L2616:
    261e: L6 = r5 - B9
    2624: A = 0x2
  L2626:
    2630: if (L6 >u L4) goto L265c
    2634: A = 0x0
    2636: L12 = 0x0
    2644: if (L8 >u B9) goto L2650
    264e: if (B9 <=u L10) goto L265c
  L2650:
    2654: A = A + 1
    2658: L12 = 0x1
  L265c:
    2660: if (A == 0x1) goto L2666
    2662: goto L2782
  L2666:
    2670: if (L8 <=u B9) goto L26ec
    2674: L11 = 0x1
    2686: if (w:L0 - B9 <=u 10) goto L268e
    268a: L11 = 0x5
  L268e:
    2698: if (L2 >=u L8) goto L26a4
    26a0: L11 = L11 + 1
  L26a4:
    26b6: if (0xff - L11 <s mf83c) goto L26e4
    26be: if (mf781 != 0xff) goto L26d0
    26c6: mf780 = mf780 + 1
    26cc: L11 = 0x1
  L26d0:
    26da: mf83c = mf83c + L11
    26e0: mf781 = 0x1
  L26e4:
    26e8: mf850.w = 0xffff
  L26ec:
    26f6: if (L10 <u B9) goto L26fc
    26f8: goto L2782
  L26fc:
    26fe: L11 = 0x1
    2710: if (w:B9 - L0 <u 10) goto L271a
    2714: L11 = 0x5
    2718: goto L272c
    271a: r5 = L0
  L271a:
    2724: if (w:B9 - r5 <u 8) goto L272c
    2728: L11 = 0x2
  L272c:
    2736: if (L2 <=u L10) goto L2742
    273e: L11 = L11 + 1
  L2742:
    274c: if (mf83c <u L11) goto L277a
    2754: if (mf781 != 0x1) goto L2766
    275c: mf780 = mf780 + 1
    2762: L11 = 0x1
  L2766:
    2770: mf83c = mf83c - L11
    2776: mf781 = 0xff
  L277a:
    277e: mf850.w = 0x1
  L2782:
    2786: if (A == 0x2) goto L278c
    2788: goto L293e
  L278c:
    278e: L11 = 0x0
    279c: if (L2 >=u L10) goto L27ca
    27a4: if (L2 <=u L8) goto L27ca
    27ac: if (B9 >=u L8) goto L27ca
    27b4: if (mf780 >=u 0x3) goto L27bc
    27b8: L11 = 0x1
  L27bc:
    27c2: mf780 = mf780 + 1
    27c6: goto L2914
  L27ca:
    27d2: if (w:L0 <u 130) goto L27e8
    27dc: if (w:L6 <u 20) goto L27e4
    27e0: L11 = 0x1
  L27e4:
    27e4: goto L2914
  L27e8:
    27f0: if (w:L0 <u 60) goto L285a
    27fa: if (w:B9 >=u 130) goto L281a
    2804: if (w:L6 <u 35) goto L281a
    2810: if (B9 == L0) goto L281a
    2814: L11 = 0x3
    2818: goto L2856
  L281a:
    2822: if (w:B9 >=u 80) goto L2842
    282c: if (w:L6 <u 20) goto L2842
    2838: if (B9 == L0) goto L2842
    283c: L11 = 0x2
    2840: goto L2856
  L2842:
    284e: if (L0 - 2 <=u B9) goto L2856
    2852: L11 = 0x1
  L2856:
    2856: goto L2914
  L285a:
    2862: if (w:L0 <u 30) goto L28d2
    286c: if (w:B9 <=u 50) goto L288a
    2876: if (w:B9 >=u 80) goto L288a
    2880: if (w:L6 <u 20) goto L288a
    2884: L11 = 0x3
    2888: goto L28d0
  L288a:
    2892: if (w:B9 >u 50) goto L28bc
    289c: if (w:B9 <u 40) goto L28bc
    28a6: if (w:L6 <u 10) goto L28bc
    28b2: if (B9 == L0) goto L28bc
    28b6: L11 = 0x2
    28ba: goto L28d0
  L28bc:
    28c8: if (L0 - 2 <=u B9) goto L28d0
    28cc: L11 = 0x1
  L28d0:
    28d0: goto L2914
  L28d2:
    28da: if (w:B9 >u 20) goto L2904
    28e4: if (w:B9 <u 15) goto L2904
    28ee: if (w:L6 <u 4) goto L2904
    28fa: if (B9 == L0) goto L2904
    28fe: L11 = 0x2
    2902: goto L2914
  L2904:
    290c: if (w:B9 >=u 10) goto L2914
    2910: L11 = 0x4
  L2914:
    2926: if (0xff - L11 <s mf83c) goto L293e
    292c: if (L11 == 0) goto L293e
    2934: mf83c = mf83c + L11
    293a: mf781 = 0x1
  L293e:
    2942: if (A == 0x4) goto L2948
    2944: goto L2a86
  L2948:
    294a: L11 = 0x0
    2958: if (L2 <=u L8) goto L2986
    2960: if (L2 >=u L10) goto L2986
    2968: if (B9 <=u L10) goto L2986
    2970: if (mf780 >=u 0x3) goto L2978
    2974: L11 = 0x1
  L2978:
    297e: mf780 = mf780 + 1
    2982: goto L2a68
  L2986:
    298e: if (w:L0 >=u 20) goto L29a4
    2998: if (w:L6 <u 5) goto L29a0
    299c: L11 = 0x6
  L29a0:
    29a0: goto L2a68
  L29a4:
    29ac: if (w:L0 >=u 50) goto L29e8
    29b6: if (w:B9 >=u 35) goto L29ca
    29c0: if (w:L6 <u 15) goto L29ca
    29c4: L11 = 0x4
    29c8: goto L29e4
  L29ca:
    29d2: if (w:B9 <u 35) goto L29e4
    29dc: if (w:L6 <u 12) goto L29e4
    29e0: L11 = 0x3
  L29e4:
    29e4: goto L2a68
  L29e8:
    29f0: if (w:L0 >=u 130) goto L2a2a
    29fa: if (w:B9 >=u 50) goto L2a0e
    2a04: if (w:L6 <u 20) goto L2a0e
    2a08: L11 = 0x3
    2a0c: goto L2a28
  L2a0e:
    2a16: if (w:B9 >=u 100) goto L2a28
    2a20: if (w:L6 <u 15) goto L2a28
    2a24: L11 = 0x2
  L2a28:
    2a28: goto L2a68
  L2a2a:
    2a32: if (w:L0 >=u 200) goto L2a68
    2a3c: if (w:B9 <=u 130) goto L2a4e
    2a46: if (w:L6 <u 50) goto L2a4e
    2a4a: L11 = 0x2
  L2a4e:
    2a56: if (w:B9 <=u 170) goto L2a68
    2a60: if (w:L6 <u 20) goto L2a68
    2a64: L11 = 0x1
  L2a68:
    2a72: if (mf83c <u L11) goto L2a86
    2a7c: mf83c = mf83c - L11
    2a82: mf781 = 0xff
  L2a86:
    2a8c: if (L12 != 0x1) goto L2a96
    2a92: mf846 = B8l
  L2a96:
    2a9c: sp op
    2aaa: return

// ==== 2aac sub_2aac  callers: NONE
    2abe: L16 = 0xff
  L2ac0:
    2ac2: if (L16 == 0) goto L2ae2
    2ad2: if (m3e44[L16 + L16].w != A) goto L2ada
    2ad6: L15 = L16
  L2ada:
    2ade: L16 = L16 - 1
    2ae0: goto L2ac0
  L2ae2:
    2af6: return

// ==== 2af8 manual_position  callers: NONE
    2b10: if (w:A != 28950) goto L2b60
    2b18: if (B0l != 0x1) goto L2b46
    2b1c: L15 = 0xff
    2b26: if (mf84d != 0x1) goto L2b30
    2b2c: L15 = mf792
  L2b30:
    2b3a: if (mf83c == L15) goto L2b42
    2b3e: L16 = mf83c + 0x1
    2b40: goto L2b46
    2b42: r5l = L15
  L2b42:
    2b44: L16 = r5l
  L2b46:
    2b4c: if (B0l != 0xff) goto L2b5e
    2b52: if (mf83c == 0) goto L2b5a
    2b56: L16 = mf83c + 0xff
    2b58: goto L2b5e
  L2b5a:
    2b5c: L16 = 0x0
  L2b5e:
    2b5e: goto L2b84
  L2b60:
    2b68: if (w:A != 28934) goto L2b84
    2b6e: L16 = B0l
    2b76: if (mf84d != 0x1) goto L2b84
    2b80: if (L16 <=u mf792) goto L2b84
    2b82: L16 = mf792
  L2b84:
    2b86: if (L16 != 0) goto L2baa
    2b8c: if (mf83c != 0) goto L2baa
    2b92: if (mf84f != 0) goto L2baa
    2b98: if (mf8bc != 0) goto L2baa
    2ba4: r6 = send_word_param(0x7104, 0x1)
  L2baa:
    2bae: if (L16 <u 0x3) goto L2bcc
    2bb6: if (mf84f != 0x1) goto L2bcc
    2bbc: if (mf8bc != 0) goto L2bcc
    2bc6: r6 = send_word_param(0x7104, 0x0)
  L2bcc:
    2bce: mf83c = L16
    2bd6: if (mf8bc != 0) goto L2bdc
    2bd8: r6 = write_dac_a({r6h:mf8bc})
  L2bdc:
    2bec: return

// ==== 2bee pressure_tick  callers: NONE
    2c02: r6 = average_16({r6h:mf838})
    2c06: mf83e = r6l
    2c10: if (mf8c2 <=u 0x28) goto L2c88
    2c14: mf8c2 = 0x0
    2c24: L16 = m3e44[mf83e + mf83e].w
    2c2c: if (mf84f != 0x1) goto L2c3c
    2c34: if (w:m3e44[mf83e + mf83e].w >=u 8) goto L2c3c
    2c3a: L16 = 0x1
  L2c3c:
    2c44: if (L16 == mf8c4.w) goto L2c86
    2c4a: if (mf848 != 0) goto L2c86
    2c4e: mf8c4.w = L16
    2c56: if (mf850.w != 0) goto L2c78
    2c5e: if (mf84b != 0x1) goto L2c78
    2c64: if (mf84f != 0) goto L2c78
    2c70: r6 = send_word_param(0x7107, mf840.w)
    2c76: goto L2c86
  L2c78:
    2c80: r6 = send_word_param(0x7107, L16)
  L2c86:
    2c86: goto L2c8e
  L2c88:
    2c8a: mf8c2 = r6l + 1
  L2c8e:
    2c92: if (ADCSR.bit7 == 0) goto L2ca0
    2c94: ADCSR.7 = 0
    2c9e: ADCSR = (ADCSR | 0x20) | 0x40
  L2ca0:
    2cb0: return

// ==== 2cb2 needle_search_tick  callers: NONE
    2cc6: r6 = average_16({r6h:mf83b})
    2cca: L16 = r6l
    2cd2: if (mf8c6 <u 0x14) goto L2d0e
    2cd8: if (mf84e != 0) goto L2d06
    2cde: if (L16 <u 0x70) goto L2ce4
    2ce2: if (L16 <=u 0x90) goto L2d00
  L2ce4:
    2cea: if (mf83c != 0xff) goto L2cf4
    2cee: mf83c = 0x0
    2cf2: goto L2cfa
    2cf4: r6l = 0x0
  L2cf4:
    2cf6: mf83c = r6l + 1
  L2cfa:
    2cfa: r6 = write_dac_a(r6)
    2cfe: goto L2d06
  L2d00:
    2d02: mf84e = 0x1
  L2d06:
    2d08: mf8c6 = 0x0
    2d0c: goto L2d14
    2d0e: r6l = 0x0
  L2d0e:
    2d10: mf8c6 = r6l + 1
  L2d14:
    2d18: if (ADCSR.bit7 == 0) goto L2d26
    2d1a: ADCSR.7 = 0
    2d24: ADCSR = (ADCSR | 0x20) | 0x40
  L2d26:
    2d36: return

// ==== 2d38 fast_pressure_watch  callers: NONE
    2d4c: r6 = average_16({r6h:mf838})
    2d4e: mf83e = r6l
    2d58: if (mf8c7 <=u 0x28) goto L2d8c
    2d5c: mf8c7 = 0x0
    2d70: L16 = m3e44[mf83e + mf83e].w
    2d74: if (m3e44[mf83e + mf83e].w == mf8c8.w) goto L2d8a
    2d78: mf8c8.w = m3e44[mf83e + mf83e].w
    2d82: if (w:m3e44[mf83e + mf83e].w <=u 250) goto L2d8a
    2d86: mf8bc = 0x3
  L2d8a:
    2d8a: goto L2d92
  L2d8c:
    2d8e: mf8c7 = r6l + 1
  L2d92:
    2d96: if (ADCSR.bit7 == 0) goto L2da4
    2d98: ADCSR.7 = 0
    2da2: ADCSR = (ADCSR | 0x20) | 0x40
  L2da4:
    2db4: return

// ==== 2db6 average_16  callers: 2d4c 2cc6 2c02
    2dca: L17 = 0x10
    2dd0: L18 = 0x10 + 0xff
  L2dd2:
    2dd4: if (L18 == 0) goto L2dea
    2de0: mf782[L18] = mf781[L18]
    2de6: L18 = L18 - 1
    2de8: goto L2dd2
  L2dea:
    2dee: mf782 = Al
    2df4: L16 = 0x0
    2df8: L18 = 0x0
  L2dfa:
    2e02: if (L18 >=u L17) goto L2e1c
    2e10: L16 = L16 + mf782[L18]
    2e18: L18 = L18 + 1
    2e1a: goto L2dfa
    2e1c: r5 = L16 + mf782[L18]
  L2e1c:
    2e26: r6 = divide(L16)
    2e2a: Al = r6l
    2e3a: r6 = modulo(L16)
    2e48: if (r6 <u shlr(L17)) goto L2e54
    2e50: Al = Al + 1
  L2e54:
    2e6a: return

// ==== 2e6c look_up_learned_position  callers: 20c2
    2e7e: sp op
    2e88: r6 = modulo(L4)
    2e8e: if (r6 != 0) goto L2e94
    2e90: goto L2f9e
  L2e94:
    2e96: Al = 0x0
    2e9a: A = 0x0
  L2e9c:
    2ea0: if (A >=u 0xff) goto L2ee0
    2eae: L6 = m3e44[A + A].w
    2eb4: if (L4 != m3e44[A + A].w) goto L2ebe
    2eb8: Al = A
    2ebc: goto L2ed8
    2ebe: r5 = m3e44[A + A].w
  L2ebe:
    2ec6: if (L4 + 1 <u r5) goto L2ed8
    2ed0: if (L4 - 1 >u r5) goto L2ed8
    2ed4: L12 = A
  L2ed8:
    2edc: A = A + 1
    2ede: goto L2e9c
  L2ee0:
    2ee4: if (Al != 0) goto L2eee
    2eea: Al = L12
  L2eee:
    2ef0: L9 = 0x0
    2ef4: A = 0x0
  L2ef6:
    2efa: if (A <u 0x32) goto L2f00
    2efc: goto L2f88
  L2f00:
    2f08: L8 = mf855[r6l]
    2f16: if (mf855[r6l] + 1 <s Al) goto L2f38
    2f22: if (L8 - 1 >s Al) goto L2f38
    2f26: L7 = A
    2f2e: L9 = L8
    2f34: A = 0x33
    2f36: goto L2f7e
    2f38: r5l = Al
  L2f38:
    2f3e: if (L8 <=u r5l) goto L2f5a
    2f48: if (w:L8 - r5 >=s 7) goto L2f5a
    2f4e: L9 = L8
    2f54: L7 = A
    2f58: goto L2f7e
  L2f5a:
    2f62: if (r5l <=u L8) goto L2f7e
    2f70: if (w:Al - {r5h:L8} >=s 5) goto L2f7e
    2f74: L9 = L8
    2f7a: L7 = A
  L2f7e:
    2f82: A = A + 1
    2f84: goto L2ef6
  L2f88:
    2f8c: if (L9 == 0) goto L2f9c
    2f98: L9 = mf887[L7]
  L2f9c:
    2f9c: goto L2fd8
  L2f9e:
    2fa6: if (w:L4 >u 130) goto L2fba
    2fb0: r6 = divide(L4)
    2fb6: A = r6l + 0xfe
    2fb8: goto L2fce
  L2fba:
    2fc6: r6 = divide({hi(L4) + 0xff +C:lo(L4) + 0x7e})
    2fcc: A = r6l + 0x18
  L2fce:
    2fd4: L9 = mf887[r6l]
  L2fd8:
    2fe0: sp op
    2fee: return

// ==== 2ff0 store_learned_position  callers: 2332
    300c: r6 = modulo(B1)
    3012: if (r6 != 0) goto L3018
    3014: goto L30c4
  L3018:
    301a: L19 = 0x31
    3020: L17 = 0x0
    3026: L20 = 0x27
  L3028:
    302c: if (L20 >=u 0x32) goto L3088
    3034: L18 = mf855[L20]
    303a: if (mf855[L20] == 0) goto L3048
    3046: if (Al != L18) goto L3054
  L3048:
    304a: L19 = L20
    3050: L20 = 0x33
    3052: goto L3080
  L3054:
    305c: if (r5l <=u Al) goto L306a
    3064: L16 = L18 - Al
    3068: r6l = L18 - Al
    3068: goto L3076
    306a: r5l = Al
  L306a:
    3072: L16 = r5l - L18
    3076: r6l = r5l - L18
  L3076:
    3078: if (r6l >=u 0x7) goto L3080
    307c: L19 = L20
  L3080:
    3084: L20 = L20 + 1
    3086: goto L3028
  L3088:
    308c: L20 = L19
  L308e:
    3092: if (L20 <=u 0x27) goto L30b2
    309e: mf855[L20] = mf854[L20]
    30a8: mf887[L20] = mf886[L20]
    30ae: L20 = L20 - 1
    30b0: goto L308e
  L30b2:
    30b6: mf87c = Al
    30be: mf8ae = B0l
    30c2: goto L3106
  L30c4:
    30cc: if (w:B1 >u 130) goto L30e0
    30d6: r6 = divide(B1)
    30dc: L20 = r6l + 0xfe
    30de: goto L30f4
  L30e0:
    30ec: r6 = divide({hi(B1) + 0xff +C:lo(B1) + 0x7e})
    30f2: L20 = r6l + 0x18
  L30f4:
    30fa: mf855[r6l] = Al
    3102: mf887[r6l] = B0l
  L3106:
    310a: if (mf89f == 0) goto L3124
    3110: if (mf8a0 == 0) goto L3124
    3120: mf792 = rotxr(mf8a0 + mf89f)
  L3124:
    3128: sp op
    3136: return

// ==== 3138 set_orifice  callers: NONE
    314a: L16 = 0x0
    3154: if (w:A != 1) goto L3178
    315c: if (mf84d == 0x2) goto L3162
    3160: L16 = 0x1
  L3162:
    3164: mf84d = 0x2
    3172: r6 = send_word_param(0x7102, 0x4)
  L3178:
    317c: if (A != 0) goto L31b4
    3184: if (mf84d == 0x1) goto L318a
    3188: L16 = 0x1
  L318a:
    3194: if (mf83c <=u mf792) goto L319e
    3196: mf83c = mf792
    319a: r6 = write_dac_a({r6h:mf83c})
  L319e:
    31a0: mf84d = 0x1
    31ae: r6 = send_word_param(0x7102, 0x2)
  L31b4:
    31b8: if (L16 != 0x1) goto L3204
    31c0: if (mf84b != 0x1) goto L3204
    31cc: r6 = send_word_param(0x7101, 0x2)
    31dc: r6 = send_word_param(0x7100, 0x2)
    31f0: r6 = tmr0_every(0x1b9a, 0x5, 0x0)
    31fa: mf84c = 0x0
    3200: mf84b = 0x2
    3204: r6l = 0x2
  L3204:
    3214: return

// ==== 3216 evac_vv2_status  callers: NONE
    322e: if (w:A != 4) goto L3236
    3232: mf84f = 0x1
  L3236:
    323e: if (w:A != 2) goto L325e
    3242: mf84f = 0x0
    324e: if (w:mf840.w == 7) goto L325e
    3256: if (mf84b != 0x1) goto L325e
    325a: mf84a = 0x1
    325e: r6l = 0x1
    325e: r6h = hi(mf840.w) - 0x0 -C
  L325e:
    326e: return

// ==== 3270 table_write_or_interpolate  callers: 384c 3574
    3286: if (Al >=u 0x32) goto L329a
    328e: mf855[Al] = B0l
    3296: mf887[Al] = B1l
    329a: r6l = Al
    329a: r6h = 0x0
  L329a:
    329c: if (r6l == 0xff) goto L32a2
    329e: goto L3322
  L32a2:
    32a4: Al = 0x0
  L32a8:
    32ae: if (Al >=u 0x18) goto L3322
    32cc: r6 = divide_signed(mf857[Al] - mf855[Al], Al)
    32de: mf856[pop] = r6l + mf855[Al]
    3300: r6 = divide_signed(mf889[Al] - {r4h:mf887[{r4h:Al}]}, Al, Al)
    3312: mf888[pop] = r6l + mf887[Al]
    331c: Al = Al + 0x2
    3320: goto L32a8
  L3322:
    3326: if (mf89f == 0) goto L3340
    332c: if (mf8a0 == 0) goto L3340
    333c: mf792 = rotxr(mf8a0 + mf89f)
    3340: r6l = rotxr(mf8a0 + mf89f)
    3340: r6h = shlr(0x0 + 0x0 +C)
  L3340:
    3350: return

// ==== 3352 table_dump  callers: NONE
    3364: sp op
    3368: A = 0x0
    3370: if (B4l >=u 0x32) goto L33c2
    3384: A = {B4l | 0x0:0x0 | mf855[B4l]}
    3390: L11 = mf887[B4l]
    3396: L12 = 0xff
  L339a:
    339e: if (L12 == 0) goto L33be
    33b0: r6 = send_5bytes(0x71c1, A, {r6h:L11})
    33b8: L12 = r6l
    33bc: goto L339a
  L33be:
    33be: goto L3482
  L33c2:
    33c4: if (r6l == 0xff) goto L33ca
    33c6: goto L3482
  L33ca:
    33cc: B4l = 0x0
  L33d0:
    33d6: if (B4l <u 0x32) goto L33dc
    33d8: goto L3468
  L33dc:
    33f0: A = {r6l | 0x0:0x0 | mf855[B4l]}
    33fc: L11 = mf887[B4l]
    3402: L12 = 0xff
  L3406:
    340a: if (L12 == 0) goto L342a
    341c: r6 = send_5bytes(0x71c1, A, {r6h:L11})
    3424: L12 = r6l
    3428: goto L3406
  L342a:
    342c: mf854 = 0x0
  L3430:
    3434: if (mf854 != 0) goto L345a
    3446: r6 = tmr1b_every(0x1bea, 0x24, 0x1)
    3454: r6 = bus_rx_get({hi(r7) + 0x0 +C:lo(r7) + 0x4})
    3458: goto L3430
  L345a:
    3460: B4l = B4l + 1
    3464: goto L33d0
  L3468:
    346a: L12 = 0xff
  L346e:
    3472: if (L12 == 0) goto L3482
    3478: r6 = send_word(0x71cf)
    347c: L12 = r6l
    3480: goto L346e
  L3482:
    3486: sp op
    3494: return

// ==== 3496 timeout_on_off  callers: NONE
    34aa: if (Al != 0x1) goto L34c0
    34ae: mf852 = 0x1
    34ba: r6 = send_word_byte(0x7143, {r6h:0x4})
  L34c0:
    34c4: if (Al != 0) goto L34da
    34c8: mf852 = 0x0
    34d4: r6 = send_word_byte(0x7143, {r6h:0x2})
  L34da:
    34e8: return

// ==== 34ea learn_on_off  callers: NONE
    34fe: if (Al != 0x1) goto L3552
    3506: if (mf847 != 0x1) goto L3552
    350c: if (mf848 != 0) goto L3552
    3510: mf853 = 0x1
    351c: r6 = send_word_byte(0x7142, {r6h:0x4})
    3524: mf84b = 0x1
    3532: r6 = send_word_param(0x7100, 0x4)
    353c: mf842.w = 0xa
    3546: r6 = send_word_param(0x7185, 0xa)
    354e: r6 = search_start({r6h:0x1})
  L3552:
    3556: if (Al != 0) goto L35be
    355a: mf853 = 0x0
    3566: r6 = send_word_byte(0x7142, {r6h:0x2})
    3574: r6 = table_write_or_interpolate({r6h:0xff}, {r6h:0x0}, {r6h:0x0})
    357e: mf84c = 0x0
    3584: mf84b = 0x2
    3596: r6 = tmr0_every(0x1b9a, 0x5, 0x0)
    35a8: r6 = send_word_param(0x7101, 0x2)
    35b8: r6 = send_word_param(0x7100, 0x2)
  L35be:
    35cc: return

// ==== 35ce release_valve_lock  callers: NONE
    35de: P6DR = 0x3f
    35e2: mf83c = 0x20
    35ec: if (mf84d != 0x2) goto L35f4
    35f0: mf83c = 0xdc
  L35f4:
    35fa: if (mf84d != 0x1) goto L3602
    35fe: mf83c = 0x64
  L3602:
    3602: r6 = write_dac_a(r6)
    3608: P6DR = 0xff
    360e: r6 = send_word(0x7183)
    361a: r6 = send_word_param(0x7109, 0x0)
    3628: if (w:mf840.w == 7) goto L3632
    3630: if (mf84f != 0x1) goto L3640
  L3632:
    363a: r6 = send_word_param(0x7104, 0x0)
  L3640:
    3646: if (mf84b != 0x1) goto L368a
    364a: mf84c = 0x0
    3650: mf84b = 0x2
    3662: r6 = tmr0_every(0x1b9a, 0x5, 0x0)
    3674: r6 = send_word_param(0x7101, 0x2)
    3684: r6 = send_word_param(0x7100, 0x2)
  L368a:
    3698: return

// ==== 369a search_start  callers: 382a 354e
    36ae: if (Al != 0x1) goto L3704
    36b2: mf84c = 0x1
    36b8: mf780 = 0x0
    36bc: mf781 = 0x0
    36c0: r6 = begin_regulation({r6h:0x0})
    36d2: r6 = tmr0_every(0x1b9a, 0x5, 0x0)
    36ea: r6 = tmr0_every(0x1b9a, 0xc8, 0xff)
    36fc: r6 = send_word_param(0x7101, 0x4)
    3702: goto L3714
  L3704:
    370e: r6 = send_word_param(0x7101, 0x2)
  L3714:
    3722: return

// ==== 3724 learn_step  callers: 1af4
    373c: if (mf847 == 0x1) goto L3742
    373e: goto L3866
  L3742:
    3746: if (mf848 == 0) goto L374c
    3748: goto L3866
  L374c:
    3752: if (mf780 <=u 0x4) goto L376a
    375e: r6 = send_word_param(0x710b, mf842.w)
    3766: mf849 = 0x1
  L376a:
    3770: if (mf849 == 0x1) goto L3776
    3772: goto L3864
  L3776:
    377c: if (mf84d != 0x1) goto L3786
    3782: L16 = 0x82
  L3786:
    378c: if (mf84d != 0x2) goto L3796
    3792: L16 = 0x10e
  L3796:
    3798: mf849 = 0x0
    37a4: if (w:mf842.w >u 130) goto L37b8
    37ae: r6 = divide(mf842.w)
    37b4: L18 = r6l + 0xfe
    37b6: goto L37cc
  L37b8:
    37c4: r6 = divide({hi(mf842.w) + 0xff +C:lo(mf842.w) + 0x7e})
    37ca: L18 = r6l + 0x18
  L37cc:
    37d2: mf855[r6l] = mf83e
    37da: mf887[r6l] = mf83c
    37e8: if (mf842.w >=u L16) goto L3830
    37ee: mf842.w = {hi(mf842.w) + 0x0 +C:lo(mf842.w) + 0xa}
    37f4: mf854 = 0x0
  L37f8:
    37fc: if (mf854 != 0) goto L3818
    380e: r6 = tmr1b_every(0x1bea, 0xc8, 0x2)
    3816: goto L37f8
  L3818:
    3822: r6 = send_word_param(0x7185, mf842.w)
    382a: r6 = search_start({r6h:0x1})
    382e: goto L3864
  L3830:
    3832: mf853 = 0x0
    383e: r6 = send_word_byte(0x7142, {r6h:0x2})
    384c: r6 = table_write_or_interpolate({r6h:0xff}, {r6h:0x0}, {r6h:0x0})
    3856: r6 = auto_on_off(0x0)
    385c: mf83c = 0x0
    3860: r6 = write_dac_a({r6h:0x0})
  L3864:
    3864: goto L38bc
  L3866:
    3868: mf853 = 0x0
    3874: r6 = send_word_byte(0x7142, {r6h:0x2})
    387c: mf84c = 0x0
    3882: mf84b = 0x2
    3894: r6 = tmr0_every(0x1b9a, 0x5, 0x0)
    38a6: r6 = send_word_param(0x7101, 0x2)
    38b6: r6 = send_word_param(0x7100, 0x2)
  L38bc:
    38ce: return

// ==== 38d0 auto_on_off  callers: 3856
    38e4: if (Al != 0x1) goto L38fc
    38e8: mf84b = 0x1
    38f6: r6 = send_word_param(0x7100, 0x4)
  L38fc:
    3900: if (Al != 0) goto L3944
    3904: mf84c = 0x0
    390a: mf84b = 0x2
    391c: r6 = tmr0_every(0x1b9a, 0x5, 0x0)
    392e: r6 = send_word_param(0x7101, 0x2)
    393e: r6 = send_word_param(0x7100, 0x2)
  L3944:
    3952: return

// ==== 3954 handle_message  callers: 1c70 1d12 1d42 1a82
    3966: sp op
    3968: r6 = bus_rx_empty(0xffe8)
    396e: if (r6l == 0) goto L3974
    3970: goto L3ba4
  L3974:
    3976: r6 = bus_rx_get(r7)
    3980: B2 = A
    3988: B2l = Al
    398c: B3 = L4
    3994: if (w:L4 != 17412) goto L39be
    3998: mf84b = 0x2
    399e: mf84c = 0x0
    39a4: mf847 = 0x1
    39aa: mf84f = 0x0
    39b8: r6 = send_word_param(0x7100, 0x2)
  L39be:
    39c6: if (w:B3 != 17410) goto L3a20
    39ca: mf847 = 0x0
    39ce: mf84b = 0x0
    39d2: mf84c = 0x0
    39e4: r6 = tmr0_every(0x1b9a, 0x5, 0x0)
    39fa: r6 = tmr1a_every(0x2bee, 0xc, 0x0)
    3a0a: r6 = send_word_param(0x7104, 0x0)
    3a1a: r6 = send_word_param(0x7101, 0x2)
  L3a20:
    3a24: r6 = on_vent(B3)
    3a2c: r6 = on_evac_or_ht_ready(B3)
    3a36: if (B2 != 0x43) goto L3a40
    3a3c: r6 = vent_messages_43xx({r6h:B2l})
  L3a40:
    3a46: if (B2 == 0x71) goto L3a4c
    3a48: goto L3b7a
  L3a4c:
    3a58: r5 = 0x3a6c
  L3a58:
    3a5c: if (*(r5) == r6l) goto L3a66
    3a60: if (r4l + 0xfe != 0) goto L3a58
    3a62: goto L3b78
  L3a66:
    3a6a: switch jmp via table h3a76 -> 
  L3b78:
    3b78: goto L3b7a
  L3b7a:
    3b82: if (w:L4 != 28465) goto L3ba4
    3b9a: r6 = send_8bytes(0xef31, 0x100, 0x701, 0x209)
  L3ba4:
    3ba8: sp op
    3bb8: return

// ==== 3bba on_evac_or_ht_ready  callers: 3a2c
    3bd2: if (w:A == 25347) goto L3be2
    3bdc: if (w:A == 25348) goto L3be2
    3bde: r6l = lo(A)
    3bde: goto L3c8a
  L3be2:
    3be4: mf848 = 0x0
    3be8: mf8bc = 0x0
    3bf2: if (mf847 == 0x1) goto L3bf8
    3bf4: r6l = mf847
    3bf4: goto L3c8a
  L3bf8:
    3c08: r6 = tmr1a_every(0x2bee, 0xc, 0xff)
    3c20: r6 = tmr0_every(0x1b9a, 0xc8, 0xff)
    3c30: if (w:A != 25348) goto L3c8a
    3c3e: L16 = m3e44[mf83e + mf83e].w
    3c46: if (mf84f != 0x1) goto L3c56
    3c4e: if (w:m3e44[mf83e + mf83e].w >=u 8) goto L3c56
    3c54: L16 = 0x1
  L3c56:
    3c5a: if (mf850 != 0) goto L3c7c
    3c62: if (mf84b != 0x1) goto L3c7c
    3c68: if (mf84f != 0) goto L3c7c
    3c74: r6 = send_word_param(0x7107, mf840.w)
    3c7a: goto L3c8a
  L3c7c:
    3c84: r6 = send_word_param(0x7107, L16)
  L3c8a:
    3c9a: return

// ==== 3c9c on_vent  callers: 3a24
    3cb0: if (w:A == 25349) goto L3cc2
    3cb8: if (mf83a <u 0x10) goto L3cc2
    3cc0: if (w:A != 17156) goto L3d40
  L3cc2:
    3cc4: mf848 = 0x1
    3cca: mf844 = 0x0
    3cd0: mf8b9 = 0x59
    3cd6: mf849 = 0x0
    3cda: mf845 = 0x0
    3ce4: if (mf847 != 0x1) goto L3d40
    3cec: if (mf84c != 0x1) goto L3d14
    3cf4: if (mf84b != 0x1) goto L3d14
    3cfa: mf845 = mf846
    3d02: mf850 = 0x1
    3d0e: r6 = send_word_param(0x7108, 0x1)
  L3d14:
    3d22: r6 = tmr1a_every(0x2bee, 0x1, 0x0)
    3d38: r6 = tmr0_every(0x1b9a, 0x5, 0x0)
  L3d40:
    3d46: if (mf8bb != 0x1) goto L3d56
    3d4e: if (mf8bc != 0x1) goto L3d56
    3d52: mf8bc = 0x0
    3d56: r6l = 0x0
  L3d56:
    3d64: return

// ==== 3d66 vent_messages_43xx  callers: 3a3c
    3d7c: if (Al != 0x24) goto L3d84
    3d80: mf8bb = 0x1
  L3d84:
    3d8a: if (Al != 0x22) goto L3d96
    3d8e: mf8bb = 0x0
    3d92: mf8bc = 0x0
  L3d96:
    3d9c: if (Al != 0x10) goto L3de0
    3da4: if (mf8bb != 0x1) goto L3de0
    3da6: r6 = write_dac_a({r6h:mf8bb})
    3dac: mf8bc = 0x1
    3db4: r6 = send_word(0x4312)
    3dbe: if (mf84b != 0x1) goto L3de0
    3dc6: if (mf840 != 0x7) goto L3de0
    3dce: if (mf84c != 0x1) goto L3de0
    3dda: r6 = send_word_param(0x7104, 0x1)
  L3de0:
    3de6: if (Al != 0x11) goto L3e32
    3dee: if (mf8bb != 0x1) goto L3e32
    3df2: P4DR = 0xff
    3df6: L16 = 0x0
  L3df8:
    3dfc: if (L16 >=u 0x1) goto L3e04
    3e00: L16 = L16 + 1
    3e02: goto L3df8
  L3e04:
    3e0c: P6DR = ((P6DR & 0xfe) & 0xf7) & 0xef
    3e10: L16 = 0x0
  L3e12:
    3e16: if (L16 >=u 0x1) goto L3e1e
    3e1a: L16 = L16 + 1
    3e1c: goto L3e12
  L3e1e:
    3e22: P6DR = P6DR | 0x1f
    3e28: r6 = send_word(0x4314)
    3e2e: mf8bc = 0x2
    3e32: r6l = 0x2
  L3e32:
    3e42: return
