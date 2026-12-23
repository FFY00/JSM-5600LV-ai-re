
; ---- reset (3000)  from 3072
3000 cc2fff      ldd    #12287
3003 1f04        tfr    d, s
3005 cc0000      ldd    #0
3008 ed7e        std    -2, s
300A ed7c        std    -4, s
300C ed7a        std    -6, s
300E ed78        std    -8, s
3010 ed76        std    -10, s
3012 ed74        std    -12, s
3014 ed72        std    -14, s
3016 ed70        std    -16, s
3018 ede8ee      std    -18, s
301B ede8ec      std    -20, s
301E ede8ea      std    -22, s
3021 ede8e8      std    -24, s
3024 ede8e6      std    -26, s
3027 ede8e4      std    -28, s
302A ede8e2      std    -30, s
302D ede8e0      std    -32, s
3030 ede8de      std    -34, s
3033 ede8dc      std    -36, s
3036 ede8da      std    -38, s
3039 ede8d8      std    -40, s
303C ede8d6      std    -42, s
303F ede8d4      std    -44, s
3042 ede8d2      std    -46, s
3045 ede8d0      std    -48, s
3048 ede8ce      std    -50, s
304B ede8cc      std    -52, s
304E ede8ca      std    -54, s
3051 ede8c8      std    -56, s
3054 ede8c6      std    -58, s
3057 ede8c4      std    -60, s
305A ede8c2      std    -62, s
305D ede8c0      std    -64, s
3060 8610        lda    #16
3062 1f8b        tfr    a, dp
3064 1caf        andcc  #-81
3066 cc7fff      ldd    #32767
3069 dd02        std    $02                ; temp_b
306B dd04        std    $04                ; remainder_pointer
306D dd06        std    $06                ; text_width
306F 176ce3      lbsr   main
3072 208c        bra    reset
L3074:
3074 39          rts
L3075:
3075 39          rts

; ---- firq_serial_receive (3076)  from nowhere
3076 3416        pshs   a, b, x
3078 b60201      lda    ACIA_STATUS
307B 8e1928      ldx    #6440              ; rx_ring
307E fc11d4      ldd    rx_write_index
3081 308b        leax   d, x
3083 b60200      lda    ACIA_DATA
3086 a784        sta    , x
3088 810d        cmpa   #13
308A 2605        bne    $3091
308C 8601        lda    #1
308E b7112d      sta    cr_received
L3091:
3091 fc11d4      ldd    rx_write_index
3094 c30001      addd   #1
3097 8407        anda   #7
3099 fd11d4      std    rx_write_index
309C 3516        puls   a, b, x
309E 3b          rti
L309F:
309F ec62        ldd    2, s
30A1 3410        pshs   x
30A3 8e0008      ldx    #8
L30A6:
30A6 4f          clra
30A7 57          asrb
30A8 49          rola
30A9 49          rola
30AA 49          rola
30AB 49          rola
30AC 49          rola
30AD 49          rola
30AE 84e0        anda   #-32
30B0 9b16        adda   $16
30B2 b70804      sta    IO_0804_UNKNOWN
30B5 8a80        ora    #-128
30B7 b70804      sta    IO_0804_UNKNOWN
30BA 301f        leax   -1, x
30BC 26e8        bne    $30a6
30BE 8e001e      ldx    #30
L30C1:
30C1 301f        leax   -1, x
30C3 26fc        bne    $30c1
30C5 3510        puls   x
30C7 39          rts

; ---- unused_random_step (30C8)  from 671A
30C8 ae62        ldx    2, s
30CA c608        ldb    #8
L30CC:
30CC a600        lda    0, x
30CE 48          lsla
30CF 48          lsla
30D0 48          lsla
30D1 a800        eora   0, x
30D3 48          lsla
30D4 6903        rol    3, x
30D6 6902        rol    2, x
30D8 6901        rol    1, x
30DA 6900        rol    0, x
30DC 5a          decb
30DD 26ed        bne    $30cc
30DF 39          rts
L30E0:
30E0 ec62        ldd    2, s
30E2 3410        pshs   x
30E4 8e0008      ldx    #8
L30E7:
30E7 4f          clra
30E8 57          asrb
30E9 49          rola
30EA b70804      sta    IO_0804_UNKNOWN
30ED 8b02        adda   #2
30EF b70804      sta    IO_0804_UNKNOWN
30F2 301f        leax   -1, x
30F4 26f1        bne    $30e7
30F6 8e001e      ldx    #30
L30F9:
30F9 301f        leax   -1, x
30FB 26fc        bne    $30f9
30FD 3510        puls   x
30FF 39          rts

; ---- save_temporaries (3100)  from 6B56
3100 3520        puls   y
3102 9e00        ldx    $00                ; temp_a
3104 3410        pshs   x
3106 9e02        ldx    $02                ; temp_b
3108 3410        pshs   x
310A 6ea4        jmp    , y
L310C:
310C 3510        puls   x
310E 9f02        stx    $02                ; temp_b
3110 3510        puls   x
3112 9f00        stx    $00                ; temp_a
3114 3b          rti

; ---- f_add (3115)  from 555E 5588 5670 5758 5950 6127 613A 6F09 6F4C 6F8F 7020 70EA
3115 1f01        tfr    d, x
3117 1703e9      lbsr   f_push_second
311A 9e02        ldx    $02                ; temp_b
311C 1703e4      lbsr   f_push_second
311F 8601        lda    #1
3121 9708        sta    $08
3123 1700e0      lbsr   f_add_core

; ---- f_sub (3126)  from 4DB3 4DC6 508F 50A2 50BE 50D4 538D 53A0 53BC 53D2 5575 559F
3126 1f01        tfr    d, x
3128 1703d8      lbsr   f_push_second
312B 9e02        ldx    $02                ; temp_b
312D 1703d3      lbsr   f_push_second
3130 8601        lda    #1
3132 9708        sta    $08
3134 1700c5      lbsr   f_sub_core

; ---- f_mul (3137)  from 6EEF 6F1C 6F32 6F5F 6F75 6FA2 7006 704A 7571 75A4 75D7 7894
3137 1f01        tfr    d, x
3139 1703c7      lbsr   f_push_second
313C 9e02        ldx    $02                ; temp_b
313E 1703c2      lbsr   f_push_second
3141 8601        lda    #1
3143 9708        sta    $08
3145 1701db      lbsr   f_mul_core
3148 1f01        tfr    d, x
314A 1703b6      lbsr   f_push_second
314D 8601        lda    #1
314F 9708        sta    $08
3151 1702f9      lbsr   unused_f_sqrt

; ---- f_div (3154)  from 6744 7061 7588 75BB 75EE 78AB 78D5 78FF 794E 7965 79A7 79BE
3154 1f01        tfr    d, x
3156 1703aa      lbsr   f_push_second
3159 9e02        ldx    $02                ; temp_b
315B 1703a5      lbsr   f_push_second
315E 8601        lda    #1
3160 9708        sta    $08
3162 170266      lbsr   f_div_core

; ---- f_neg (3165)  from 4CFB 4D5A 4ECE 4F23 51F2 5247 6FB9 6FD0 6FE7 7037 7A5D 7BEA
3165 1f01        tfr    d, x
3167 170399      lbsr   f_push_second
316A 17042e      lbsr   f_negate_in_place
316D ece4        ldd    , s
316F dd0a        std    $0a
3171 ec62        ldd    2, s
3173 dd0c        std    $0c
3175 cc100a      ldd    #4106
3178 3264        leas   4, s
317A 39          rts

; ---- f_compare (317B)  from 46DD 46EC 472A 4739 478E 479D 47DB 47EA 4828 4837 4895 48A4
317B dd00        std    $00                ; temp_a
317D 9e02        ldx    $02                ; temp_b
317F 170381      lbsr   f_push_second
3182 9e00        ldx    $00                ; temp_a
3184 17037c      lbsr   f_push_second
3187 8601        lda    #1
3189 9708        sta    $08
318B 1704c2      lbsr   f_compare_core

; ---- f_from_text (318E)  from 42E7 4362 440B 60CF 60E2 6153 6166 6315 6328 633B 634E 6361
318E ae62        ldx    2, s
3190 10ae64      ldy    4, s
3193 17050d      lbsr   text_to_float_core
3196 39          rts

; ---- f_print (3197)  from 3E77 3EBA 3F2A 4707 4754 47B8 4805 4852 48BF 490C 4968 49ED
3197 ae62        ldx    2, s
3199 10ae64      ldy    4, s
319C 1705df      lbsr   float_to_text_core
319F 39          rts

; ---- f_to_text (31A0)  from 3EA7 3F17 46D0 4781 4888 4931 49B6 4A32 5F68 5FC6 6032 7110
31A0 ec62        ldd    2, s
31A2 d706        stb    $06                ; text_width
31A4 ec64        ldd    4, s
31A6 d707        stb    $07                ; text_decimals
31A8 39          rts

; ---- f_store (31A9)  from 3E9A 3F0A 4BE0 4BEE 4C77 4C82 4D27 4D86 4DBB 4DCE 4DE3 4DEE
31A9 1f01        tfr    d, x
31AB dc02        ldd    $02                ; temp_b
31AD 170362      lbsr   f_copy

; ---- f_store_to_pointer (31B0)  from 5ED8 5F53 6450 6461 6491 64A2 64B3 6615 6626
31B0 1f01        tfr    d, x
31B2 17034e      lbsr   f_push_second
31B5 9e02        ldx    $02                ; temp_b
31B7 1703a2      lbsr   f_copy_to_pointer
31BA 1f89        tfr    a, b
31BC 1d          sex
31BD 1703ec      lbsr   int_to_float_core
31C0 ae64        ldx    4, s
31C2 3266        leas   6, s
31C4 1f15        tfr    x, pc

; ---- f_from_int (31C6)  from 3E92 3F02 6731 6EEC 6F2F 6F72 7003 756E 75A1 75D4 7F10 8171
31C6 1703e3      lbsr   int_to_float_core
31C9 ae64        ldx    4, s
31CB 3266        leas   6, s
31CD 1f15        tfr    x, pc
L31CF:
31CF 1d          sex
31D0 1703d9      lbsr   int_to_float_core
31D3 dd02        std    $02                ; temp_b
31D5 ae64        ldx    4, s
31D7 3266        leas   6, s
31D9 1f15        tfr    x, pc

; ---- f_from_int_second (31DB)  from 6F01 6F44 6F87 7018 7ADC 7C69 7ED2 7F80 7FCA 8133 84CB
31DB dc02        ldd    $02                ; temp_b
31DD 1703cc      lbsr   int_to_float_core
31E0 dd02        std    $02                ; temp_b
31E2 ae64        ldx    4, s
31E4 3266        leas   6, s
31E6 1f15        tfr    x, pc

; ---- f_to_int (31E8)  from 42EF 441C 7593 75C6 75F9 7AE5 7C72 7EDB 7F16 7F89 7FD3 813C
31E8 1f01        tfr    d, x
31EA 170316      lbsr   f_push_second
31ED 170405      lbsr   float_to_int_core
31F0 39          rts
L31F1:
31F1 1f01        tfr    d, x
31F3 17030d      lbsr   f_push_second
31F6 1703fc      lbsr   float_to_int_core
31F9 1f98        tfr    b, a
31FB 39          rts

; ---- f_sub_core (31FC)  from 3134
31FC 1700a9      lbsr   f_unpack_two
31FF 306a        leax   10, s
3201 170108      lbsr   mantissa_negate
3204 2003        bra    $3209

; ---- f_add_core (3206)  from 3123 3702
3206 17009f      lbsr   f_unpack_two
L3209:
3209 e666        ldb    6, s
320B 2756        beq    $3263
320D e66b        ldb    11, s
320F 2756        beq    $3267
3211 e66a        ldb    10, s
3213 e065        subb   5, s
3215 2724        beq    $323b
3217 2804        bvc    $321d
3219 2d4c        blt    $3267
321B 2046        bra    $3263
L321D:
321D 2b08        bmi    $3227
321F c118        cmpb   #24
3221 2440        bcc    $3263
3223 3065        leax   5, s
3225 2007        bra    $322e
L3227:
3227 50          negb
3228 c118        cmpb   #24
322A 243b        bcc    $3267
322C 306a        leax   10, s
L322E:
322E 6701        asr    1, x
3230 6602        ror    2, x
3232 6603        ror    3, x
3234 6604        ror    4, x
3236 6c84        inc    , x
3238 5a          decb
3239 26f3        bne    $322e
L323B:
323B 3060        leax   0, s
323D a665        lda    5, s
323F a784        sta    , x
3241 ec68        ldd    8, s
3243 e36d        addd   13, s
3245 ed03        std    3, x
3247 ec66        ldd    6, s
3249 e96c        adcb   12, s
324B a96b        adca   11, s
324D 2906        bvs    $3255
324F 8180        cmpa   #-128
3251 260a        bne    $325d
3253 1a01        orcc   #1
L3255:
3255 46          rora
3256 56          rorb
3257 6603        ror    3, x
3259 6604        ror    4, x
325B 6c84        inc    , x
L325D:
325D ed01        std    1, x
325F 8d65        bsr    f_normalise_signed
3261 2019        bra    f_return_result
L3263:
3263 306a        leax   10, s
3265 2015        bra    f_return_result
L3267:
3267 3065        leax   5, s
3269 2011        bra    f_return_result

; ---- f_fix_minus_one (326B)  from 327C
326B ec01        ldd    1, x
326D 10838000    cmpd   #-32768
3271 2608        bne    $327b
3273 a603        lda    3, x
3275 2604        bne    $327b
3277 6701        asr    1, x
3279 6c84        inc    , x
L327B:
327B 39          rts

; ---- f_return_result (327C)  from 3261 3265 3269 339C 33A3 33B6 344A 3500
327C 8ded        bsr    f_fix_minus_one
327E ec84        ldd    , x
3280 dd0a        std    $0a
3282 ede81a      std    26, s
3285 ec02        ldd    2, x
3287 dd0c        std    $0c
3289 ede81c      std    28, s
328C 0d08        tst    $08
328E 2605        bne    $3295
3290 aee814      ldx    20, s
3293 200d        bra    $32a2
L3295:
3295 aee81e      ldx    30, s
3298 cc100a      ldd    #4106
329B 32e820      leas   32, s
329E 0f08        clr    $08
32A0 2004        bra    $32a6
L32A2:
32A2 32e81a      leas   26, s
32A5 5f          clrb
L32A6:
32A6 1f15        tfr    x, pc

; ---- f_unpack_two (32A8)  from 31FC 3206 3323 33CB
32A8 32e8ee      leas   -18, s
32AB ece81a      ldd    26, s
32AE ed65        std    5, s
32B0 ece81c      ldd    28, s
32B3 ed67        std    7, s
32B5 6f69        clr    9, s
32B7 ece816      ldd    22, s
32BA ed6a        std    10, s
32BC ece818      ldd    24, s
32BF ed6c        std    12, s
32C1 6f6e        clr    14, s
32C3 6ef812      jmp    [18, s]

; ---- f_normalise_signed (32C6)  from 325F 34FD
32C6 e601        ldb    1, x
32C8 2a02        bpl    f_normalise
32CA 8d40        bsr    mantissa_negate

; ---- f_normalise (32CC)  from 32C8 3399 3447
32CC a601        lda    1, x
32CE 260f        bne    $32df
32D0 a602        lda    2, x
32D2 260b        bne    $32df
32D4 a603        lda    3, x
32D6 2607        bne    $32df
32D8 a604        lda    4, x
32DA 2603        bne    $32df
32DC 6f84        clr    , x
L32DE:
32DE 39          rts
L32DF:
32DF a601        lda    1, x
32E1 85c0        bita   #-64
32E3 260c        bne    $32f1
32E5 6804        lsl    4, x
32E7 6903        rol    3, x
32E9 6902        rol    2, x
32EB 6901        rol    1, x
32ED 6a84        dec    , x
32EF 20ee        bra    $32df
L32F1:
32F1 a604        lda    4, x
32F3 2a14        bpl    $3309
32F5 6c03        inc    3, x
32F7 2610        bne    $3309
32F9 6c02        inc    2, x
32FB 260c        bne    $3309
32FD 6c01        inc    1, x
32FF 2a08        bpl    $3309
3301 6401        lsr    1, x
3303 6602        ror    2, x
3305 6603        ror    3, x
3307 6c84        inc    , x
L3309:
3309 5d          tstb
330A 2ad2        bpl    $32de

; ---- mantissa_negate (330C)  from 3201 32CA 3332 333D 33DC 33E8
330C 6301        com    1, x
330E 6302        com    2, x
3310 6303        com    3, x
3312 6304        com    4, x
3314 6c04        inc    4, x
3316 260a        bne    $3322
3318 6c03        inc    3, x
331A 2606        bne    $3322
331C 6c02        inc    2, x
331E 2602        bne    $3322
3320 6c01        inc    1, x
L3322:
3322 39          rts

; ---- f_mul_core (3323)  from 3145 36F1 3742 3753 37CE 37F0
3323 17ff82      lbsr   f_unpack_two
3326 6fe812      clr    18, s
3329 3065        leax   5, s
332B a601        lda    1, x
332D 2a05        bpl    $3334
332F 63e812      com    18, s
3332 8dd8        bsr    mantissa_negate
L3334:
3334 306a        leax   10, s
3336 a601        lda    1, x
3338 2a05        bpl    $333f
333A 63e812      com    18, s
333D 8dcd        bsr    mantissa_negate
L333F:
333F 3060        leax   0, s
3341 a665        lda    5, s
3343 ab6a        adda   10, s
3345 2958        bvs    $339f
3347 8b01        adda   #1
3349 2954        bvs    $339f
334B a784        sta    , x
334D 8603        lda    #3
334F a7e813      sta    19, s
3352 6f01        clr    1, x
3354 6f02        clr    2, x
3356 6f03        clr    3, x
3358 6f04        clr    4, x
L335A:
335A a668        lda    8, s
335C e66d        ldb    13, s
335E 3d          mul
335F e303        addd   3, x
3361 ed03        std    3, x
3363 2406        bcc    $336b
3365 6c02        inc    2, x
3367 2602        bne    $336b
3369 6c01        inc    1, x
L336B:
336B a668        lda    8, s
336D e66c        ldb    12, s
336F 3d          mul
3370 e302        addd   2, x
3372 ed02        std    2, x
3374 2402        bcc    $3378
3376 6c01        inc    1, x
L3378:
3378 a668        lda    8, s
337A e66b        ldb    11, s
337C 3d          mul
337D e301        addd   1, x
337F ed01        std    1, x
3381 6ae813      dec    19, s
3384 2710        beq    $3396
3386 ec66        ldd    6, s
3388 ed67        std    7, s
338A ec02        ldd    2, x
338C ed03        std    3, x
338E a601        lda    1, x
3390 a702        sta    2, x
3392 6f01        clr    1, x
3394 20c4        bra    $335a
L3396:
3396 e6e812      ldb    18, s
3399 17ff30      lbsr   f_normalise
339C 16fedd      lbra   f_return_result
L339F:
339F 308d0003    leax   K_ZERO, pcr
33A3 16fed6      lbra   f_return_result
K_ZERO:
33A6 .data 00000000                         ....
L33AA:
33AA 308d000b    leax   K_LARGEST, pcr
33AE 6d66        tst    6, s
33B0 2a04        bpl    $33b6
33B2 308d0007    leax   K_MOST_NEGATIVE, pcr
L33B6:
33B6 16fec3      lbra   f_return_result
K_LARGEST:
33B9 .data 7f400000                         .@..
K_MOST_NEGATIVE:
33BD .data 7fc00000                         ....
L33C1:
33C1 c603        ldb    #3
33C3 aee814      ldx    20, s
33C6 32e81a      leas   26, s
33C9 1f15        tfr    x, pc

; ---- f_div_core (33CB)  from 3162
33CB 17feda      lbsr   f_unpack_two
33CE 6fe812      clr    18, s
33D1 306a        leax   10, s
33D3 a601        lda    1, x
33D5 27d3        beq    $33aa
33D7 2a06        bpl    $33df
33D9 63e812      com    18, s
33DC 17ff2d      lbsr   mantissa_negate
L33DF:
33DF 3065        leax   5, s
33E1 a601        lda    1, x
33E3 2a06        bpl    $33eb
33E5 63e812      com    18, s
33E8 17ff21      lbsr   mantissa_negate
L33EB:
33EB a665        lda    5, s
33ED a06a        suba   10, s
33EF 29ae        bvs    $339f
33F1 8b01        adda   #1
33F3 29aa        bvs    $339f
33F5 3060        leax   0, s
33F7 a784        sta    , x
33F9 6f01        clr    1, x
33FB 6f02        clr    2, x
33FD 6f03        clr    3, x
33FF 6f04        clr    4, x
3401 8618        lda    #24
3403 a7e813      sta    19, s
L3406:
3406 ec66        ldd    6, s
3408 10a36b      cmpd   11, s
340B 2208        bhi    $3415
340D 2516        bcs    $3425
340F a668        lda    8, s
3411 a16d        cmpa   13, s
3413 2510        bcs    $3425
L3415:
3415 ec67        ldd    7, s
3417 a36c        subd   12, s
3419 ed67        std    7, s
341B a666        lda    6, s
341D a26b        sbca   11, s
341F a766        sta    6, s
3421 1a01        orcc   #1
3423 2002        bra    $3427
L3425:
3425 1cfe        andcc  #-2
L3427:
3427 6903        rol    3, x
3429 6902        rol    2, x
342B 6901        rol    1, x
342D 6904        rol    4, x
342F 6868        lsl    8, s
3431 6967        rol    7, s
3433 6966        rol    6, s
3435 6ae813      dec    19, s
3438 26cc        bne    $3406
343A 6404        lsr    4, x
343C 6601        ror    1, x
343E 6602        ror    2, x
3440 6603        ror    3, x
3442 6604        ror    4, x
3444 e6e812      ldb    18, s
3447 17fe82      lbsr   f_normalise
344A 16fe2f      lbra   f_return_result

; ---- unused_f_sqrt (344D)  from 3151
344D ece4        ldd    , s
344F 32e8e8      leas   -24, s
3452 ede814      std    20, s
3455 ece81c      ldd    28, s
3458 ed67        std    7, s
345A ece81a      ldd    26, s
345D ed65        std    5, s
345F 6f69        clr    9, s
3461 5d          tstb
3462 102bff5b    lbmi   $33c1
3466 3060        leax   0, s
3468 a665        lda    5, s
346A 47          asra
346B 2508        bcs    $3475
346D 6466        lsr    6, s
346F 6667        ror    7, s
3471 6668        ror    8, s
3473 6669        ror    9, s
L3475:
3475 4c          inca
3476 a784        sta    , x
3478 6f01        clr    1, x
347A 6f02        clr    2, x
347C 6f03        clr    3, x
347E 6f04        clr    4, x
3480 6f6b        clr    11, s
3482 6f6c        clr    12, s
3484 6f6d        clr    13, s
3486 8618        lda    #24
3488 a7e813      sta    19, s
L348B:
348B 6869        lsl    9, s
348D 6968        rol    8, s
348F 6967        rol    7, s
3491 6966        rol    6, s
3493 696d        rol    13, s
3495 696c        rol    12, s
3497 696b        rol    11, s
3499 6869        lsl    9, s
349B 6968        rol    8, s
349D 6967        rol    7, s
349F 6966        rol    6, s
34A1 696d        rol    13, s
34A3 696c        rol    12, s
34A5 696b        rol    11, s
34A7 ec02        ldd    2, x
34A9 58          lslb
34AA 49          rola
34AB ede810      std    16, s
34AE a601        lda    1, x
34B0 49          rola
34B1 a76f        sta    15, s
34B3 68e811      lsl    17, s
34B6 69e810      rol    16, s
34B9 696f        rol    15, s
34BB 6ce811      inc    17, s
34BE 2607        bne    $34c7
34C0 6ce810      inc    16, s
34C3 2602        bne    $34c7
34C5 6c6f        inc    15, s
L34C7:
34C7 ec6b        ldd    11, s
34C9 10a36f      cmpd   15, s
34CC 2209        bhi    $34d7
34CE 2518        bcs    $34e8
34D0 a66d        lda    13, s
34D2 a1e811      cmpa   17, s
34D5 2511        bcs    $34e8
L34D7:
34D7 ec6c        ldd    12, s
34D9 a3e810      subd   16, s
34DC ed6c        std    12, s
34DE a66b        lda    11, s
34E0 a26f        sbca   15, s
34E2 a76b        sta    11, s
34E4 1a01        orcc   #1
34E6 2002        bra    $34ea
L34E8:
34E8 1cfe        andcc  #-2
L34EA:
34EA 6903        rol    3, x
34EC 6902        rol    2, x
34EE 6901        rol    1, x
34F0 6ae813      dec    19, s
34F3 2696        bne    $348b
34F5 6401        lsr    1, x
34F7 6602        ror    2, x
34F9 6603        ror    3, x
34FB 6604        ror    4, x
34FD 17fdc6      lbsr   f_normalise_signed
3500 17fd79      lbsr   f_return_result

; ---- f_push_second (3503)  from 3117 311C 3128 312D 3139 313E 314A 3156 315B 3167 317F 3184
3503 ece4        ldd    , s
3505 327e        leas   -2, s
3507 3406        pshs   a, b
3509 ec84        ldd    , x
350B ed62        std    2, s
350D ec02        ldd    2, x
350F ed64        std    4, s
3511 39          rts

; ---- f_copy (3512)  from 31AD
3512 12          nop
3513 12          nop
3514 1f03        tfr    d, u
3516 ecc4        ldd    , u
3518 ed84        std    , x
351A ec42        ldd    2, u
351C ed02        std    2, x
351E 1f10        tfr    x, d
3520 3510        puls   x
3522 aee4        ldx    , s
3524 3262        leas   2, s
3526 1f15        tfr    x, pc
L3528:
3528 1f03        tfr    d, u
352A ecc4        ldd    , u
352C ed84        std    , x
352E ec42        ldd    2, u
3530 ed02        std    2, x
3532 4f          clra
3533 5f          clrb
3534 6801        lsl    1, x
3536 6984        rol    , x
3538 6601        ror    1, x
353A 6602        ror    2, x
353C 6603        ror    3, x
353E a601        lda    1, x
3540 1f89        tfr    a, b
3542 847f        anda   #127
3544 46          rora
3545 8b40        adda   #64
3547 49          rola
3548 59          rolb
3549 46          rora
354A a701        sta    1, x
354C a684        lda    , x
354E 8b82        adda   #-126
3550 a784        sta    , x
3552 1f10        tfr    x, d
3554 3510        puls   x
3556 aee4        ldx    , s
3558 3262        leas   2, s
355A 1f15        tfr    x, pc

; ---- f_copy_to_pointer (355C)  from 31B7
355C ec62        ldd    2, s
355E ed84        std    , x
3560 ec64        ldd    4, s
3562 ed02        std    2, x
3564 3510        puls   x
3566 ae64        ldx    4, s
3568 3266        leas   6, s
356A 1f15        tfr    x, pc
L356C:
356C c619        ldb    #25
356E a662        lda    2, s
3570 2c03        bge    $3575
3572 4f          clra
3573 a762        sta    2, s
L3575:
3575 8b02        adda   #2
L3577:
3577 6965        rol    5, s
3579 6964        rol    4, s
357B 6963        rol    3, s
357D 5a          decb
357E 270c        beq    $358c
3580 4a          deca
3581 26f4        bne    $3577
L3583:
3583 6865        lsl    5, s
3585 6964        rol    4, s
3587 6963        rol    3, s
3589 5a          decb
358A 26f7        bne    $3583
L358C:
358C a663        lda    3, s
358E 8180        cmpa   #-128
3590 2608        bne    $359a
3592 ec64        ldd    4, s
3594 2604        bne    $359a
3596 6c62        inc    2, s
3598 6763        asr    3, s
L359A:
359A 39          rts

; ---- f_negate_in_place (359B)  from 316A 375E 37B6
359B 6363        com    3, s
359D 6364        com    4, s
359F 6365        com    5, s
35A1 6c65        inc    5, s
35A3 2606        bne    $35ab
35A5 6c64        inc    4, s
35A7 2602        bne    $35ab
35A9 6c63        inc    3, s
L35AB:
35AB 39          rts

; ---- int_to_float_core (35AC)  from 31BD 31C6 31D0 31DD
35AC aee4        ldx    , s
35AE 327e        leas   -2, s
35B0 3412        pshs   a, x
35B2 830000      subd   #0
35B5 2604        bne    $35bb
35B7 6f63        clr    3, s
35B9 2028        bra    $35e3
L35BB:
35BB 860f        lda    #15
35BD a763        sta    3, s
35BF a6e4        lda    , s
35C1 2a04        bpl    $35c7
35C3 40          nega
35C4 50          negb
35C5 8200        sbca   #0
L35C7:
35C7 85c0        bita   #-64
35C9 2606        bne    $35d1
35CB 58          lslb
35CC 49          rola
35CD 6a63        dec    3, s
35CF 20f6        bra    $35c7
L35D1:
35D1 6de4        tst    , s
35D3 2a04        bpl    $35d9
35D5 40          nega
35D6 50          negb
35D7 8200        sbca   #0
L35D9:
35D9 10838000    cmpd   #-32768
35DD 2604        bne    $35e3
35DF 86c0        lda    #-64
35E1 6c63        inc    3, s
L35E3:
35E3 ed64        std    4, s
35E5 6f66        clr    6, s
35E7 ec63        ldd    3, s
35E9 dd0a        std    $0a
35EB ec65        ldd    5, s
35ED dd0c        std    $0c
35EF cc100a      ldd    #4106
35F2 3261        leas   1, s
35F4 39          rts

; ---- float_to_int_core (35F5)  from 31ED 31F6
35F5 ec62        ldd    2, s
35F7 3404        pshs   b
35F9 2f50        ble    $364b
35FB 8110        cmpa   #16
35FD 2c39        bge    $3638
35FF 6c63        inc    3, s
3601 5f          clrb
3602 4f          clra
3603 6de4        tst    , s
3605 2a10        bpl    $3617
3607 6364        com    4, s
3609 6365        com    5, s
360B 6366        com    6, s
360D 6c66        inc    6, s
360F 2606        bne    $3617
3611 6c65        inc    5, s
3613 2602        bne    $3617
3615 6c64        inc    4, s
L3617:
3617 6866        lsl    6, s
3619 6965        rol    5, s
361B 6964        rol    4, s
361D 59          rolb
361E 49          rola
361F 6a63        dec    3, s
3621 26f4        bne    $3617
3623 6d64        tst    4, s
3625 2a03        bpl    $362a
3627 c30001      addd   #1
L362A:
362A 6de4        tst    , s
362C 2a04        bpl    $3632
362E 40          nega
362F 50          negb
3630 8200        sbca   #0
L3632:
3632 ae61        ldx    1, s
3634 3267        leas   7, s
3636 1f15        tfr    x, pc
L3638:
3638 2e11        bgt    $364b
363A ec64        ldd    4, s
363C 1083c000    cmpd   #-16384
3640 2609        bne    $364b
3642 a666        lda    6, s
3644 2605        bne    $364b
3646 cc8000      ldd    #-32768
3649 20e7        bra    $3632
L364B:
364B cc0000      ldd    #0
364E 20e2        bra    $3632

; ---- f_compare_core (3650)  from 318B 37E3
3650 a663        lda    3, s
3652 e667        ldb    7, s
3654 2b12        bmi    $3668
3656 4d          tsta
3657 2b37        bmi    $3690
3659 2606        bne    $3661
365B 5d          tstb
365C 2632        bne    $3690
L365E:
365E 5f          clrb
365F 2031        bra    $3692
L3661:
3661 5d          tstb
3662 260d        bne    $3671
L3664:
3664 c601        ldb    #1
3666 202a        bra    $3692
L3668:
3668 4d          tsta
3669 2af9        bpl    $3664
366B a666        lda    6, s
366D a162        cmpa   2, s
366F 2004        bra    $3675
L3671:
3671 a662        lda    2, s
3673 a166        cmpa   6, s
L3675:
3675 2eed        bgt    $3664
3677 2d17        blt    $3690
3679 ec63        ldd    3, s
367B 10a367      cmpd   7, s
367E 2606        bne    $3686
3680 a665        lda    5, s
3682 a169        cmpa   9, s
3684 27d8        beq    $365e
L3686:
3686 ec64        ldd    4, s
3688 a368        subd   8, s
368A a663        lda    3, s
368C a267        sbca   7, s
368E 24d4        bcc    $3664
L3690:
3690 c6ff        ldb    #-1
L3692:
3692 3510        puls   x
3694 3268        leas   8, s
3696 0d08        tst    $08
3698 2706        beq    $36a0
369A 0f08        clr    $08
369C aee4        ldx    , s
369E 3262        leas   2, s
L36A0:
36A0 5d          tstb
36A1 1f15        tfr    x, pc

; ---- text_to_float_core (36A3)  from 3193
36A3 9f02        stx    $02                ; temp_b
36A5 3274        leas   -12, s
36A7 4f          clra
36A8 5f          clrb
36A9 ed60        std    0, s
36AB ed62        std    2, s
36AD a764        sta    4, s
36AF a765        sta    5, s
36B1 a766        sta    6, s
36B3 a767        sta    7, s
36B5 a768        sta    8, s
36B7 a769        sta    9, s
36B9 ed6a        std    10, s
36BB a6a0        lda    , y+
36BD 812d        cmpa   #45
36BF 2604        bne    $36c5
36C1 a767        sta    7, s
L36C3:
36C3 a6a0        lda    , y+
L36C5:
36C5 812e        cmpa   #46
36C7 2608        bne    $36d1
36C9 6d66        tst    6, s
36CB 2663        bne    $3730
36CD a766        sta    6, s
36CF 20f2        bra    $36c3
L36D1:
36D1 8145        cmpa   #69
36D3 2736        beq    $370b
36D5 8165        cmpa   #101
36D7 2732        beq    $370b
36D9 8030        suba   #48
36DB 8109        cmpa   #9
36DD 2251        bhi    $3730
36DF e666        ldb    6, s
36E1 2702        beq    $36e5
36E3 6a65        dec    5, s
L36E5:
36E5 a769        sta    9, s
36E7 ec8d008f    ldd    K_TEN, pcr
36EB ae8d008d    ldx    $377c, pcr
36EF 3416        pshs   a, b, x
36F1 17fc2f      lbsr   f_mul_core
36F4 6d69        tst    9, s
36F6 27cb        beq    $36c3
L36F8:
36F8 ec8d007a    ldd    K_ONE, pcr
36FC ae8d0078    ldx    $3778, pcr
3700 3416        pshs   a, b, x
3702 17fb01      lbsr   f_add_core
3705 6a69        dec    9, s
3707 26ef        bne    $36f8
3709 20b8        bra    $36c3
L370B:
370B 5f          clrb
370C a6a0        lda    , y+
370E 812d        cmpa   #45
3710 2604        bne    $3716
3712 a768        sta    8, s
L3714:
3714 a6a0        lda    , y+
L3716:
3716 8030        suba   #48
3718 250d        bcs    $3727
371A 8109        cmpa   #9
371C 2209        bhi    $3727
371E 3402        pshs   a
3720 860a        lda    #10
3722 3d          mul
3723 ebe0        addb   , s+
3725 20ed        bra    $3714
L3727:
3727 6d68        tst    8, s
3729 2701        beq    $372c
372B 50          negb
L372C:
372C eb65        addb   5, s
372E e765        stb    5, s
L3730:
3730 313f        leay   -1, y
L3732:
3732 6d65        tst    5, s
3734 2724        beq    $375a
3736 2b11        bmi    $3749
3738 ec8d003e    ldd    K_TEN, pcr
373C ae8d003c    ldx    $377c, pcr
3740 3416        pshs   a, b, x
3742 17fbde      lbsr   f_mul_core
3745 6a65        dec    5, s
3747 20e9        bra    $3732
L3749:
3749 ec8d0025    ldd    K_TENTH, pcr
374D ae8d0023    ldx    $3774, pcr
3751 3416        pshs   a, b, x
3753 17fbcd      lbsr   f_mul_core
3756 6c65        inc    5, s
3758 20d8        bra    $3732
L375A:
375A 6d67        tst    7, s
375C 2703        beq    $3761
375E 17fe3a      lbsr   f_negate_in_place
L3761:
3761 ae6c        ldx    12, s
3763 109e02      ldy    $02                ; temp_b
3766 ec60        ldd    0, s
3768 eda4        std    , y
376A ec62        ldd    2, s
376C ed22        std    2, y
376E 326e        leas   14, s
3770 1f15        tfr    x, pc
K_TENTH:
3772 .data fd666666                         .fff
K_ONE:
3776 .data 01400000                         .@..
K_TEN:
377A .data 04500000                         .P..

; ---- float_to_text_core (377E)  from 319C
377E 3420        pshs   y
3780 ec84        ldd    , x
3782 2604        bne    $3788
3784 ec02        ldd    2, x
3786 270f        beq    $3797
L3788:
3788 a601        lda    1, x
378A 84e0        anda   #-32
378C 81e0        cmpa   #-32
378E 2703        beq    $3793
3790 4d          tsta
3791 2604        bne    $3797
L3793:
3793 6fa4        clr    , y
3795 35a0        puls   y, pc
L3797:
3797 3274        leas   -12, s
3799 ec84        ldd    , x
379B ed60        std    0, s
379D ec02        ldd    2, x
379F ed62        std    2, s
37A1 86ff        lda    #-1
37A3 a765        sta    5, s
37A5 a660        lda    0, s
37A7 8b0e        adda   #14
37A9 2c07        bge    $37b2
37AB cc0000      ldd    #0
37AE ed60        std    0, s
37B0 ed62        std    2, s
L37B2:
37B2 a661        lda    1, s
37B4 2a07        bpl    $37bd
37B6 17fde2      lbsr   f_negate_in_place
37B9 862d        lda    #45
37BB a7a0        sta    , y+
L37BD:
37BD 10af6a      sty    10, s
L37C0:
37C0 a660        lda    0, s
37C2 2733        beq    $37f7
37C4 2b0f        bmi    $37d5
37C6 ec8ca9      ldd    K_TENTH, pcr
37C9 ae8ca8      ldx    $3774, pcr
37CC 3416        pshs   a, b, x
37CE 17fb52      lbsr   f_mul_core
37D1 6c65        inc    5, s
37D3 20eb        bra    $37c0
L37D5:
37D5 ec8c9a      ldd    K_TENTH, pcr
37D8 ae8c99      ldx    $3774, pcr
37DB 3416        pshs   a, b, x
37DD ec64        ldd    4, s
37DF ae66        ldx    6, s
37E1 3416        pshs   a, b, x
37E3 17fe6a      lbsr   f_compare_core
37E6 2c0f        bge    $37f7
37E8 ec8c8f      ldd    K_TEN, pcr
37EB ae8c8e      ldx    $377c, pcr
37EE 3416        pshs   a, b, x
37F0 17fb30      lbsr   f_mul_core
37F3 6a65        dec    5, s
37F5 20de        bra    $37d5
L37F7:
37F7 6863        lsl    3, s
37F9 6962        rol    2, s
37FB 6961        rol    1, s
37FD 6d60        tst    0, s
37FF 270a        beq    $380b
L3801:
3801 6461        lsr    1, s
3803 6662        ror    2, s
3805 6663        ror    3, s
3807 6c60        inc    0, s
3809 26f6        bne    $3801
L380B:
380B c606        ldb    #6
380D a665        lda    5, s
380F 8105        cmpa   #5
3811 2e0b        bgt    $381e
3813 81fc        cmpa   #-4
3815 2d07        blt    $381e
3817 6f65        clr    5, s
3819 4d          tsta
381A 2b12        bmi    $382e
381C 2001        bra    $381f
L381E:
381E 4f          clra
L381F:
381F 3060        leax   0, s
3821 170123      lbsr   next_decimal_digit
3824 271d        beq    $3843
3826 4a          deca
3827 2af6        bpl    $381f
3829 170105      lbsr   put_point
382C 200e        bra    $383c
L382E:
382E 1700f8      lbsr   put_zero
3831 1700fd      lbsr   put_point
L3834:
3834 4c          inca
3835 2705        beq    $383c
3837 1700ef      lbsr   put_zero
383A 20f8        bra    $3834
L383C:
383C 3060        leax   0, s
383E 170106      lbsr   next_decimal_digit
3841 26f9        bne    $383c
L3843:
3843 a661        lda    1, s
3845 2a52        bpl    $3899
3847 303f        leax   -1, y
L3849:
3849 a684        lda    , x
384B 812e        cmpa   #46
384D 2638        bne    $3887
384F 301f        leax   -1, x
L3851:
3851 a684        lda    , x
3853 8b01        adda   #1
3855 a784        sta    , x
3857 8139        cmpa   #57
3859 233e        bls    $3899
385B 800a        suba   #10
385D a784        sta    , x
385F 301f        leax   -1, x
3861 ac6a        cmpx   10, s
3863 24ec        bcc    $3851
3865 303f        leax   -1, y
L3867:
3867 301f        leax   -1, x
3869 ac6a        cmpx   10, s
386B 2512        bcs    $387f
386D a684        lda    , x
386F 812e        cmpa   #46
3871 2704        beq    $3877
3873 a701        sta    1, x
3875 20f0        bra    $3867
L3877:
3877 301f        leax   -1, x
3879 a684        lda    , x
387B a702        sta    2, x
387D 20e8        bra    $3867
L387F:
387F 8631        lda    #49
3881 a701        sta    1, x
3883 6c65        inc    5, s
3885 2012        bra    $3899
L3887:
3887 8b01        adda   #1
3889 a784        sta    , x
388B 8139        cmpa   #57
388D 230a        bls    $3899
388F 800a        suba   #10
3891 a784        sta    , x
3893 301f        leax   -1, x
3895 ac6a        cmpx   10, s
3897 24b0        bcc    $3849
L3899:
3899 e665        ldb    5, s
389B 2720        beq    $38bd
389D 8645        lda    #69
389F a7a0        sta    , y+
38A1 5d          tstb
38A2 2a05        bpl    $38a9
38A4 50          negb
38A5 862d        lda    #45
38A7 a7a0        sta    , y+
L38A9:
38A9 86ff        lda    #-1
L38AB:
38AB 4c          inca
38AC c00a        subb   #10
38AE 24fb        bcc    $38ab
38B0 cb0a        addb   #10
38B2 4d          tsta
38B3 2703        beq    $38b8
38B5 170081      lbsr   put_digit
L38B8:
38B8 1f98        tfr    b, a
38BA 17007c      lbsr   put_digit
L38BD:
38BD 6fa4        clr    , y
38BF 326c        leas   12, s
38C1 aee4        ldx    , s
L38C3:
38C3 a680        lda    , x+
38C5 812e        cmpa   #46
38C7 26fa        bne    $38c3
38C9 311f        leay   -1, x
L38CB:
38CB a680        lda    , x+
38CD 270a        beq    $38d9
38CF 8145        cmpa   #69
38D1 2706        beq    $38d9
38D3 1f12        tfr    x, y
38D5 20f4        bra    $38cb
L38D7:
38D7 a680        lda    , x+
L38D9:
38D9 a7a0        sta    , y+
38DB 26fa        bne    $38d7
38DD 5f          clrb
38DE 9606        lda    $06                ; text_width
38E0 2745        beq    $3927
38E2 aee4        ldx    , s
L38E4:
38E4 a680        lda    , x+
38E6 812e        cmpa   #46
38E8 2703        beq    $38ed
38EA 5c          incb
38EB 20f7        bra    $38e4
L38ED:
38ED d006        subb   $06                ; text_width
38EF db07        addb   $07                ; text_decimals
38F1 cb01        addb   #1
38F3 53          comb
38F4 cb01        addb   #1
38F6 2e04        bgt    $38fc
38F8 0d07        tst    $07                ; text_decimals
38FA 2624        bne    $3920
L38FC:
38FC 0d07        tst    $07                ; text_decimals
38FE 2604        bne    $3904
3900 cb01        addb   #1
3902 2f1c        ble    $3920
L3904:
3904 9606        lda    $06                ; text_width
3906 aee4        ldx    , s
3908 3086        leax   a, x
390A 3185        leay   b, x
390C 3404        pshs   b
390E d606        ldb    $06                ; text_width
L3910:
3910 a682        lda    , -x
3912 a7a2        sta    , -y
3914 5a          decb
3915 26f9        bne    $3910
3917 8620        lda    #32
3919 3504        puls   b
L391B:
391B a7a2        sta    , -y
391D 5a          decb
391E 26fb        bne    $391b
L3920:
3920 aee4        ldx    , s
3922 d606        ldb    $06                ; text_width
3924 4f          clra
3925 a785        sta    b, x
L3927:
3927 35a0        puls   y, pc

; ---- put_zero (3929)  from 382E 3837
3929 3402        pshs   a
392B 8630        lda    #48
392D a7a0        sta    , y+
392F 3582        puls   a, pc

; ---- put_point (3931)  from 3829 3831
3931 3402        pshs   a
3933 862e        lda    #46
3935 a7a0        sta    , y+
3937 3582        puls   a, pc

; ---- put_digit (3939)  from 38B5 38BA 3963
3939 8b30        adda   #48
393B a7a0        sta    , y+
393D 39          rts

; ---- mantissa_shift_left (393E)  from 394F 3951 395F
393E 6803        lsl    3, x
3940 6902        rol    2, x
3942 6901        rol    1, x
3944 6984        rol    , x
3946 39          rts

; ---- next_decimal_digit (3947)  from 3821 383E
3947 3406        pshs   a, b
3949 ec84        ldd    , x
394B 3406        pshs   a, b
394D ec02        ldd    2, x
394F 8ded        bsr    mantissa_shift_left
3951 8deb        bsr    mantissa_shift_left
3953 e302        addd   2, x
3955 ed02        std    2, x
3957 3506        puls   a, b
3959 e901        adcb   1, x
395B a984        adca   , x
395D ed84        std    , x
395F 8ddd        bsr    mantissa_shift_left
3961 a684        lda    , x
3963 8dd4        bsr    put_digit
3965 6f84        clr    , x
3967 3506        puls   a, b
3969 5a          decb
396A 39          rts

; ---- delay (396B)  from 39BF 3A50 3A68 3AE9 3B28 3B5B 3B9F 3BE8 3C6E 3D64 3E5B 4143
396B 327e        leas   -2, s
L396D:
396D ec64        ldd    4, s
396F ed60        std    0, s
3971 ec64        ldd    4, s
3973 830001      subd   #1
3976 ed64        std    4, s
3978 ec60        ldd    0, s
397A 10830000    cmpd   #0
397E 10270003    lbeq   $3985
3982 7e396d      jmp    $396d
L3985:
3985 3262        leas   2, s
3987 39          rts

; ---- keypad_read_row (3988)  from 4028 9E3B
3988 327c        leas   -4, s
398A ec66        ldd    6, s
398C 1f98        tfr    b, a
398E b70800      sta    KEYPAD_LCD_CONTROL
3991 b60a00      lda    KEYPAD_LCD_DATA
3994 1f89        tfr    a, b
3996 1d          sex
3997 ed60        std    0, s
3999 cc000f      ldd    #15
399C dd02        std    $02                ; temp_b
399E ec60        ldd    0, s
39A0 d403        andb   $03
39A2 9402        anda   $02                ; temp_b
39A4 3264        leas   4, s
39A6 39          rts

; ---- unused_keypad_analog_read (39A7)  from nowhere
39A7 3278        leas   -8, s
39A9 8608        lda    #8
39AB b70800      sta    KEYPAD_LCD_CONTROL
39AE ec6a        ldd    10, s
39B0 c30003      addd   #3
39B3 1f98        tfr    b, a
39B5 b70a00      sta    KEYPAD_LCD_DATA
39B8 8602        lda    #2
39BA 1f89        tfr    a, b
39BC 1d          sex
39BD 3406        pshs   a, b
39BF bd396b      jsr    delay
39C2 3262        leas   2, s
39C4 8609        lda    #9
39C6 b70800      sta    KEYPAD_LCD_CONTROL
39C9 c60f        ldb    #15
39CB b60a00      lda    KEYPAD_LCD_DATA
39CE d702        stb    $02                ; temp_b
39D0 9402        anda   $02                ; temp_b
39D2 1f89        tfr    a, b
39D4 1d          sex
39D5 ed64        std    4, s
39D7 860a        lda    #10
39D9 b70800      sta    KEYPAD_LCD_CONTROL
39DC c60f        ldb    #15
39DE b60a00      lda    KEYPAD_LCD_DATA
39E1 d702        stb    $02                ; temp_b
39E3 9402        anda   $02                ; temp_b
39E5 1f89        tfr    a, b
39E7 1d          sex
39E8 ed62        std    2, s
39EA cc0004      ldd    #4
39ED dd02        std    $02                ; temp_b
39EF ec62        ldd    2, s
39F1 bda545      jsr    int_shift_left
39F4 e364        addd   4, s
39F6 ed60        std    0, s
39F8 3268        leas   8, s
39FA 39          rts

; ---- lcd_command (39FB)  from 3A44 3A5C 3ADD 3B1C 3B93 3C32 3C41 3C50 3C64 A446
39FB 327e        leas   -2, s
39FD 860c        lda    #12
39FF b70800      sta    KEYPAD_LCD_CONTROL
3A02 cc0004      ldd    #4
3A05 dd02        std    $02                ; temp_b
3A07 ec64        ldd    4, s
3A09 bda518      jsr    int_shift_right
3A0C 1f98        tfr    b, a
3A0E b70a00      sta    KEYPAD_LCD_DATA
3A11 ec64        ldd    4, s
3A13 1f98        tfr    b, a
3A15 b70a00      sta    KEYPAD_LCD_DATA
3A18 3262        leas   2, s
3A1A 39          rts

; ---- lcd_data (3A1B)  from 3B4F 3BDC A453
3A1B 327e        leas   -2, s
3A1D 860d        lda    #13
3A1F b70800      sta    KEYPAD_LCD_CONTROL
3A22 cc0004      ldd    #4
3A25 dd02        std    $02                ; temp_b
3A27 ec64        ldd    4, s
3A29 bda518      jsr    int_shift_right
3A2C 1f98        tfr    b, a
3A2E b70a00      sta    KEYPAD_LCD_DATA
3A31 ec64        ldd    4, s
3A33 1f98        tfr    b, a
3A35 b70a00      sta    KEYPAD_LCD_DATA
3A38 3262        leas   2, s
3A3A 39          rts

; ---- lcd_init (3A3B)  from 9D88 9DA4
3A3B 3260        leas   0, s
3A3D 8620        lda    #32
3A3F 1f89        tfr    a, b
3A41 4f          clra
3A42 3406        pshs   a, b
3A44 bd39fb      jsr    lcd_command
3A47 3262        leas   2, s
3A49 860a        lda    #10
3A4B 1f89        tfr    a, b
3A4D 1d          sex
3A4E 3406        pshs   a, b
3A50 bd396b      jsr    delay
3A53 3262        leas   2, s
3A55 860c        lda    #12
3A57 1f89        tfr    a, b
3A59 4f          clra
3A5A 3406        pshs   a, b
3A5C bd39fb      jsr    lcd_command
3A5F 3262        leas   2, s
3A61 860a        lda    #10
3A63 1f89        tfr    a, b
3A65 1d          sex
3A66 3406        pshs   a, b
3A68 bd396b      jsr    delay
3A6B 3262        leas   2, s
3A6D 3260        leas   0, s
3A6F 39          rts

; ---- unused_lcd_position_convert (3A70)  from nowhere
3A70 327c        leas   -4, s
3A72 ecf806      ldd    [6, s]
3A75 10830080    cmpd   #128
3A79 102c0032    lbge   $3aaf
3A7D ecf806      ldd    [6, s]
3A80 10830014    cmpd   #20
3A84 102e0015    lbgt   $3a9d
3A88 ecf806      ldd    [6, s]
3A8B c3007f      addd   #127
3A8E ed60        std    0, s
3A90 ec66        ldd    6, s
3A92 dd02        std    $02                ; temp_b
3A94 ec60        ldd    0, s
3A96 ed9f1002    std    [temp_b]
3A9A 7e3aaf      jmp    $3aaf
L3A9D:
3A9D ecf806      ldd    [6, s]
3AA0 c300ab      addd   #171
3AA3 ed60        std    0, s
3AA5 ec66        ldd    6, s
3AA7 dd02        std    $02                ; temp_b
3AA9 ec60        ldd    0, s
3AAB ed9f1002    std    [temp_b]
L3AAF:
3AAF 3264        leas   4, s
3AB1 39          rts

; ---- lcd_cursor_to (3AB2)  from 3EF5 4193 41AE 41EC 421F
3AB2 327e        leas   -2, s
3AB4 ec64        ldd    4, s
3AB6 10830080    cmpd   #128
3ABA 102c001b    lbge   $3ad9
3ABE ec64        ldd    4, s
3AC0 10830014    cmpd   #20
3AC4 102e000a    lbgt   $3ad2
3AC8 ec64        ldd    4, s
3ACA c3007f      addd   #127
3ACD ed64        std    4, s
3ACF 7e3ad9      jmp    $3ad9
L3AD2:
3AD2 ec64        ldd    4, s
3AD4 c300ab      addd   #171
3AD7 ed64        std    4, s
L3AD9:
3AD9 ec64        ldd    4, s
3ADB 3406        pshs   a, b
3ADD bd39fb      jsr    lcd_command
3AE0 3262        leas   2, s
3AE2 860a        lda    #10
3AE4 1f89        tfr    a, b
3AE6 1d          sex
3AE7 3406        pshs   a, b
3AE9 bd396b      jsr    delay
3AEC 3262        leas   2, s
3AEE 3262        leas   2, s
3AF0 39          rts

; ---- lcd_goto (3AF1)  from 4216 4279 4FBB 500C 502D 503F 52B9 530A 532B 533D 55FD 56E5
3AF1 327e        leas   -2, s
3AF3 ec64        ldd    4, s
3AF5 10830080    cmpd   #128
3AF9 102c001b    lbge   $3b18
3AFD ec64        ldd    4, s
3AFF 10830014    cmpd   #20
3B03 102e000a    lbgt   $3b11
3B07 ec64        ldd    4, s
3B09 c3007f      addd   #127
3B0C ed64        std    4, s
3B0E 7e3b18      jmp    $3b18
L3B11:
3B11 ec64        ldd    4, s
3B13 c300ab      addd   #171
3B16 ed64        std    4, s
L3B18:
3B18 ec64        ldd    4, s
3B1A 3406        pshs   a, b
3B1C bd39fb      jsr    lcd_command
3B1F 3262        leas   2, s
3B21 860a        lda    #10
3B23 1f89        tfr    a, b
3B25 1d          sex
3B26 3406        pshs   a, b
3B28 bd396b      jsr    delay
3B2B 3262        leas   2, s
3B2D ec66        ldd    6, s
3B2F 1083007b    cmpd   #123
3B33 10260005    lbne   $3b3c
3B37 cc001e      ldd    #30
3B3A ed66        std    6, s
L3B3C:
3B3C ec66        ldd    6, s
3B3E 1083007d    cmpd   #125
3B42 10260005    lbne   $3b4b
3B46 cc001d      ldd    #29
3B49 ed66        std    6, s
L3B4B:
3B4B ec66        ldd    6, s
3B4D 3406        pshs   a, b
3B4F bd3a1b      jsr    lcd_data
3B52 3262        leas   2, s
3B54 860a        lda    #10
3B56 1f89        tfr    a, b
3B58 1d          sex
3B59 3406        pshs   a, b
3B5B bd396b      jsr    delay
3B5E 3262        leas   2, s
3B60 3262        leas   2, s
3B62 39          rts

; ---- lcd_text_at (3B63)  from 3C83 3C98 3CAE 3CC4 3E85 3EEC 3F38 41DE 4FCA 52C8 5C99 6187
3B63 327b        leas   -5, s
3B65 cc0000      ldd    #0
3B68 ed60        std    0, s
3B6A ec67        ldd    7, s
3B6C 10830080    cmpd   #128
3B70 102c001b    lbge   $3b8f
3B74 ec67        ldd    7, s
3B76 10830014    cmpd   #20
3B7A 102e000a    lbgt   $3b88
3B7E ec67        ldd    7, s
3B80 c3007f      addd   #127
3B83 ed67        std    7, s
3B85 7e3b8f      jmp    $3b8f
L3B88:
3B88 ec67        ldd    7, s
3B8A c300ab      addd   #171
3B8D ed67        std    7, s
L3B8F:
3B8F ec67        ldd    7, s
3B91 3406        pshs   a, b
3B93 bd39fb      jsr    lcd_command
3B96 3262        leas   2, s
3B98 860a        lda    #10
3B9A 1f89        tfr    a, b
3B9C 1d          sex
3B9D 3406        pshs   a, b
3B9F bd396b      jsr    delay
3BA2 3262        leas   2, s
L3BA4:
3BA4 a6f809      lda    [9, s]
3BA7 8100        cmpa   #0
3BA9 10270057    lbeq   $3c04
3BAD 7e3bba      jmp    $3bba
L3BB0:
3BB0 ec69        ldd    9, s
3BB2 c30001      addd   #1
3BB5 ed69        std    9, s
3BB7 7e3ba4      jmp    $3ba4
L3BBA:
3BBA a6f809      lda    [9, s]
3BBD a762        sta    2, s
3BBF 817b        cmpa   #123
3BC1 10260004    lbne   $3bc9
3BC5 861e        lda    #30
3BC7 a762        sta    2, s
L3BC9:
3BC9 a662        lda    2, s
3BCB 817d        cmpa   #125
3BCD 10260004    lbne   $3bd5
3BD1 861d        lda    #29
3BD3 a762        sta    2, s
L3BD5:
3BD5 a662        lda    2, s
3BD7 1f89        tfr    a, b
3BD9 1d          sex
3BDA 3406        pshs   a, b
3BDC bd3a1b      jsr    lcd_data
3BDF 3262        leas   2, s
3BE1 860a        lda    #10
3BE3 1f89        tfr    a, b
3BE5 1d          sex
3BE6 3406        pshs   a, b
3BE8 bd396b      jsr    delay
3BEB 3262        leas   2, s
3BED ec60        ldd    0, s
3BEF c30001      addd   #1
3BF2 ed60        std    0, s
3BF4 ec60        ldd    0, s
3BF6 10830014    cmpd   #20
3BFA 10260003    lbne   $3c01
3BFE 7e3c04      jmp    $3c04
L3C01:
3C01 7e3bb0      jmp    $3bb0
L3C04:
3C04 3265        leas   5, s
3C06 39          rts

; ---- lcd_cursor_mode (3C07)  from 415D 4185
3C07 3260        leas   0, s
3C09 ec62        ldd    2, s
3C0B dd02        std    $02                ; temp_b
3C0D cc0000      ldd    #0
3C10 9302        subd   $02                ; temp_b
3C12 10270015    lbeq   $3c2b
3C16 cc0001      ldd    #1
3C19 9302        subd   $02                ; temp_b
3C1B 1027001b    lbeq   $3c3a
3C1F cc0002      ldd    #2
3C22 9302        subd   $02                ; temp_b
3C24 10270021    lbeq   $3c49
3C28 16002d      lbra   $3c58
L3C2B:
3C2B 860c        lda    #12
3C2D 1f89        tfr    a, b
3C2F 1d          sex
3C30 3406        pshs   a, b
3C32 bd39fb      jsr    lcd_command
3C35 3262        leas   2, s
3C37 7e3c58      jmp    $3c58
L3C3A:
3C3A 860e        lda    #14
3C3C 1f89        tfr    a, b
3C3E 1d          sex
3C3F 3406        pshs   a, b
3C41 bd39fb      jsr    lcd_command
3C44 3262        leas   2, s
3C46 7e3c58      jmp    $3c58
L3C49:
3C49 860d        lda    #13
3C4B 1f89        tfr    a, b
3C4D 1d          sex
3C4E 3406        pshs   a, b
3C50 bd39fb      jsr    lcd_command
3C53 3262        leas   2, s
3C55 7e3c58      jmp    $3c58
L3C58:
3C58 3260        leas   0, s
3C5A 39          rts

; ---- lcd_clear (3C5B)  from 4C68 4D9E 4E25 4E49 5064 5149 516D 5362 5447 545C 55BB 56A3
3C5B 3260        leas   0, s
3C5D 8601        lda    #1
3C5F 1f89        tfr    a, b
3C61 1d          sex
3C62 3406        pshs   a, b
3C64 bd39fb      jsr    lcd_command
3C67 3262        leas   2, s
3C69 cc03e8      ldd    #1000
3C6C 3406        pshs   a, b
3C6E bd396b      jsr    delay
3C71 3262        leas   2, s
3C73 3260        leas   0, s
3C75 39          rts

; ---- lcd_line1 (3C76)  from 4C8A 4E76 519A 5488 55CE 56B6 5D1C 5DA9 5DF0 5E68 5EE3 5F75
3C76 3260        leas   0, s
3C78 ec62        ldd    2, s
3C7A 3406        pshs   a, b
3C7C 8601        lda    #1
3C7E 1f89        tfr    a, b
3C80 1d          sex
3C81 3406        pshs   a, b
3C83 bd3b63      jsr    lcd_text_at
3C86 3264        leas   4, s
3C88 3260        leas   0, s
3C8A 39          rts

; ---- lcd_line2 (3C8B)  from 3D01 3E25 459C 5C14 5EA3 5F1E 5F94 6000 606C 60A3 6191 6257
3C8B 3260        leas   0, s
3C8D ec62        ldd    2, s
3C8F 3406        pshs   a, b
3C91 8615        lda    #21
3C93 1f89        tfr    a, b
3C95 1d          sex
3C96 3406        pshs   a, b
3C98 bd3b63      jsr    lcd_text_at
3C9B 3264        leas   4, s
3C9D 3260        leas   0, s
3C9F 39          rts

; ---- lcd_blank_line1 (3CA0)  from 6E2B 6E6B 6EDC
3CA0 3260        leas   0, s
3CA2 cca671      ldd    #-22927            ; "                    "
3CA5 3406        pshs   a, b
3CA7 8601        lda    #1
3CA9 1f89        tfr    a, b
3CAB 1d          sex
3CAC 3406        pshs   a, b
3CAE bd3b63      jsr    lcd_text_at
3CB1 3264        leas   4, s
3CB3 3260        leas   0, s
3CB5 39          rts

; ---- lcd_blank_line2 (3CB6)  from 5C0D 5C66 61FB 994D 99BE 99C6 9A37 9A3F 9AB0 9AB8 9B29 9B3A
3CB6 3260        leas   0, s
3CB8 cca671      ldd    #-22927            ; "                    "
3CBB 3406        pshs   a, b
3CBD 8615        lda    #21
3CBF 1f89        tfr    a, b
3CC1 1d          sex
3CC2 3406        pshs   a, b
3CC4 bd3b63      jsr    lcd_text_at
3CC7 3264        leas   4, s
3CC9 3260        leas   0, s
3CCB 39          rts

; ---- lcd_menu (3CCC)  from 5CA3 6691
3CCC 327a        leas   -6, s
3CCE cc0000      ldd    #0
3CD1 ed62        std    2, s
3CD3 cc0000      ldd    #0
3CD6 ed60        std    0, s
L3CD8:
3CD8 ec60        ldd    0, s
3CDA 10ae68      ldy    8, s
3CDD a6ab        lda    d, y
3CDF 8100        cmpa   #0
3CE1 10270010    lbeq   $3cf5
3CE5 7e3cf2      jmp    $3cf2
L3CE8:
3CE8 ec60        ldd    0, s
3CEA c30001      addd   #1
3CED ed60        std    0, s
3CEF 7e3cd8      jmp    $3cd8
L3CF2:
3CF2 7e3ce8      jmp    $3ce8
L3CF5:
3CF5 7e3cfb      jmp    $3cfb
L3CF8:
3CF8 7e3cf5      jmp    $3cf5
L3CFB:
3CFB ec68        ldd    8, s
3CFD e362        addd   2, s
3CFF 3406        pshs   a, b
3D01 bd3c8b      jsr    lcd_line2
3D04 3262        leas   2, s
3D06 bd414e      jsr    wait_key
3D09 f61100      ldb    command
3D0C 1d          sex
3D0D dd02        std    $02                ; temp_b
3D0F cc003e      ldd    #62
3D12 9302        subd   $02                ; temp_b
3D14 1027000c    lbeq   $3d24
3D18 cc003c      ldd    #60
3D1B 9302        subd   $02                ; temp_b
3D1D 10270022    lbeq   $3d43
3D21 160038      lbra   $3d5c
L3D24:
3D24 8600        lda    #0
3D26 b71101      sta    last_key
3D29 ec60        ldd    0, s
3D2B 830014      subd   #20
3D2E ed64        std    4, s
3D30 ec62        ldd    2, s
3D32 10a364      cmpd   4, s
3D35 102c0007    lbge   $3d40
3D39 ec62        ldd    2, s
3D3B c30001      addd   #1
3D3E ed62        std    2, s
L3D40:
3D40 7e3d5f      jmp    $3d5f
L3D43:
3D43 8600        lda    #0
3D45 b71101      sta    last_key
3D48 ec62        ldd    2, s
3D4A 10830000    cmpd   #0
3D4E 102f0007    lble   $3d59
3D52 ec62        ldd    2, s
3D54 830001      subd   #1
3D57 ed62        std    2, s
L3D59:
3D59 7e3d5f      jmp    $3d5f
L3D5C:
3D5C 7e3d6c      jmp    $3d6c
L3D5F:
3D5F cc03e8      ldd    #1000
3D62 3406        pshs   a, b
3D64 bd396b      jsr    delay
3D67 3262        leas   2, s
3D69 7e3cf8      jmp    $3cf8
L3D6C:
3D6C 3266        leas   6, s
3D6E 39          rts

; ---- unused_scroll_text (3D6F)  from nowhere
3D6F 32e8df      leas   -33, s
3D72 cc0000      ldd    #0
3D75 ede815      std    21, s
3D78 ece815      ldd    21, s
3D7B ede819      std    25, s
3D7E ede81b      std    27, s
3D81 1f40        tfr    s, d
3D83 c30014      addd   #20
3D86 dd02        std    $02                ; temp_b
3D88 8600        lda    #0
3D8A a79f1002    sta    [temp_b]
3D8E cc0000      ldd    #0
3D91 ede817      std    23, s
L3D94:
3D94 ece817      ldd    23, s
3D97 10aee823    ldy    35, s
3D9B a6ab        lda    d, y
3D9D 8100        cmpa   #0
3D9F 10270012    lbeq   $3db5
3DA3 7e3db2      jmp    $3db2
L3DA6:
3DA6 ece817      ldd    23, s
3DA9 c30001      addd   #1
3DAC ede817      std    23, s
3DAF 7e3d94      jmp    $3d94
L3DB2:
3DB2 7e3da6      jmp    $3da6
L3DB5:
3DB5 7e3dbb      jmp    $3dbb
L3DB8:
3DB8 7e3db5      jmp    $3db5
L3DBB:
3DBB ece81b      ldd    27, s
3DBE ede819      std    25, s
3DC1 cc0000      ldd    #0
3DC4 ede815      std    21, s
L3DC7:
3DC7 ece815      ldd    21, s
3DCA 10830014    cmpd   #20
3DCE 102c004c    lbge   $3e1e
3DD2 7e3de1      jmp    $3de1
L3DD5:
3DD5 ece815      ldd    21, s
3DD8 c30001      addd   #1
3DDB ede815      std    21, s
3DDE 7e3dc7      jmp    $3dc7
L3DE1:
3DE1 ece815      ldd    21, s
3DE4 e3e819      addd   25, s
3DE7 10a3e817    cmpd   23, s
3DEB 102f000b    lble   $3dfa
3DEF ece815      ldd    21, s
3DF2 53          comb
3DF3 43          coma
3DF4 c30001      addd   #1
3DF7 ede819      std    25, s
L3DFA:
3DFA ece819      ldd    25, s
3DFD e3e815      addd   21, s
3E00 10aee823    ldy    35, s
3E04 a6ab        lda    d, y
3E06 a7e81d      sta    29, s
3E09 ece815      ldd    21, s
3E0C 3160        leay   0, s
3E0E 31ab        leay   d, y
3E10 1f20        tfr    y, d
3E12 dd02        std    $02                ; temp_b
3E14 a6e81d      lda    29, s
3E17 a79f1002    sta    [temp_b]
3E1B 7e3dd5      jmp    $3dd5
L3E1E:
3E1E 1f40        tfr    s, d
3E20 c30000      addd   #0
3E23 3406        pshs   a, b
3E25 bd3c8b      jsr    lcd_line2
3E28 3262        leas   2, s
3E2A ece81b      ldd    27, s
3E2D c30001      addd   #1
3E30 ede81b      std    27, s
3E33 ece81b      ldd    27, s
3E36 10a3e817    cmpd   23, s
3E3A 102f0006    lble   $3e44
3E3E cc0000      ldd    #0
3E41 ede81b      std    27, s
L3E44:
3E44 bd3ffe      jsr    get_key_or_serial
3E47 b61100      lda    command
3E4A 8100        cmpa   #0
3E4C 10270006    lbeq   $3e56
3E50 bd6cce      jsr    lcd_clear_all
3E53 7e3e63      jmp    $3e63
L3E56:
3E56 cc1388      ldd    #5000
3E59 3406        pshs   a, b
3E5B bd396b      jsr    delay
3E5E 3262        leas   2, s
3E60 7e3db8      jmp    $3db8
L3E63:
3E63 32e821      leas   33, s
3E66 39          rts

; ---- lcd_show_float (3E67)  from 5E99 5F14 5F8A 5FF6 6062 7186 71CF 72DD 7384 739C 73D7
3E67 327e        leas   -2, s
3E69 cc1814      ldd    #6164              ; display_float
3E6C ed60        std    0, s
3E6E cc1132      ldd    #4402              ; text_buffer
3E71 3406        pshs   a, b
3E73 ec62        ldd    2, s
3E75 3406        pshs   a, b
3E77 bd3197      jsr    f_print
3E7A 3264        leas   4, s
3E7C cc1132      ldd    #4402              ; text_buffer
3E7F 3406        pshs   a, b
3E81 ec66        ldd    6, s
3E83 3406        pshs   a, b
3E85 bd3b63      jsr    lcd_text_at
3E88 3264        leas   4, s
3E8A 3262        leas   2, s
3E8C 39          rts

; ---- lcd_show_int2 (3E8D)  from 91E2 94D5
3E8D 327c        leas   -4, s
3E8F fc11a8      ldd    display_integer
3E92 bd31c6      jsr    f_from_int
3E95 dd02        std    $02                ; temp_b
3E97 cc1814      ldd    #6164              ; display_float
3E9A bd31a9      jsr    f_store
3E9D cc0000      ldd    #0
3EA0 3406        pshs   a, b
3EA2 cc0002      ldd    #2
3EA5 3406        pshs   a, b
3EA7 bd31a0      jsr    f_to_text
3EAA 3264        leas   4, s
3EAC cc1814      ldd    #6164              ; display_float
3EAF ed60        std    0, s
3EB1 cc1132      ldd    #4402              ; text_buffer
3EB4 3406        pshs   a, b
3EB6 ec62        ldd    2, s
3EB8 3406        pshs   a, b
3EBA bd3197      jsr    f_print
3EBD 3264        leas   4, s
3EBF b61132      lda    text_buffer
3EC2 8120        cmpa   #32
3EC4 1026001b    lbne   $3ee3
3EC8 b61133      lda    $1133
3ECB a760        sta    0, s
3ECD cc1132      ldd    #4402              ; text_buffer
3ED0 dd02        std    $02                ; temp_b
3ED2 a660        lda    0, s
3ED4 a79f1002    sta    [temp_b]
3ED8 cc1133      ldd    #4403
3EDB dd02        std    $02                ; temp_b
3EDD 8620        lda    #32
3EDF a79f1002    sta    [temp_b]
L3EE3:
3EE3 cc1132      ldd    #4402              ; text_buffer
3EE6 3406        pshs   a, b
3EE8 ec68        ldd    8, s
3EEA 3406        pshs   a, b
3EEC bd3b63      jsr    lcd_text_at
3EEF 3264        leas   4, s
3EF1 ec66        ldd    6, s
3EF3 3406        pshs   a, b
3EF5 bd3ab2      jsr    lcd_cursor_to
3EF8 3262        leas   2, s
3EFA 3264        leas   4, s
3EFC 39          rts

; ---- lcd_show_int5 (3EFD)  from 5C24 624D 91D3 94C6
3EFD 327e        leas   -2, s
3EFF fc11a8      ldd    display_integer
3F02 bd31c6      jsr    f_from_int
3F05 dd02        std    $02                ; temp_b
3F07 cc1814      ldd    #6164              ; display_float
3F0A bd31a9      jsr    f_store
3F0D cc0000      ldd    #0
3F10 3406        pshs   a, b
3F12 cc0005      ldd    #5
3F15 3406        pshs   a, b
3F17 bd31a0      jsr    f_to_text
3F1A 3264        leas   4, s
3F1C cc1814      ldd    #6164              ; display_float
3F1F ed60        std    0, s
3F21 cc1132      ldd    #4402              ; text_buffer
3F24 3406        pshs   a, b
3F26 ec62        ldd    2, s
3F28 3406        pshs   a, b
3F2A bd3197      jsr    f_print
3F2D 3264        leas   4, s
3F2F cc1132      ldd    #4402              ; text_buffer
3F32 3406        pshs   a, b
3F34 ec66        ldd    6, s
3F36 3406        pshs   a, b
3F38 bd3b63      jsr    lcd_text_at
3F3B 3264        leas   4, s
3F3D 3262        leas   2, s
3F3F 39          rts

; ---- unused_text_equal (3F40)  from nowhere
3F40 327e        leas   -2, s
L3F42:
3F42 a6f804      lda    [4, s]
3F45 8100        cmpa   #0
3F47 10270029    lbeq   $3f74
3F4B a6f804      lda    [4, s]
3F4E a760        sta    0, s
3F50 a6f806      lda    [6, s]
3F53 a761        sta    1, s
3F55 a660        lda    0, s
3F57 a161        cmpa   1, s
3F59 10270006    lbeq   $3f63
3F5D cc0000      ldd    #0
3F60 7e3f86      jmp    $3f86
L3F63:
3F63 ec64        ldd    4, s
3F65 c30001      addd   #1
3F68 ed64        std    4, s
3F6A ec66        ldd    6, s
3F6C c30001      addd   #1
3F6F ed66        std    6, s
3F71 7e3f42      jmp    $3f42
L3F74:
3F74 a6f806      lda    [6, s]
3F77 8100        cmpa   #0
3F79 10260006    lbne   $3f83
3F7D cc0001      ldd    #1
3F80 7e3f86      jmp    $3f86
L3F83:
3F83 cc0000      ldd    #0
L3F86:
3F86 3262        leas   2, s
3F88 39          rts

; ---- text_copy (3F89)  from 46A5 46B9 7425 7474 74C3 7509
3F89 327c        leas   -4, s
L3F8B:
3F8B a6f808      lda    [8, s]
3F8E 8100        cmpa   #0
3F90 10270020    lbeq   $3fb4
3F94 a6f808      lda    [8, s]
3F97 a760        sta    0, s
3F99 ec66        ldd    6, s
3F9B dd02        std    $02                ; temp_b
3F9D a660        lda    0, s
3F9F a79f1002    sta    [temp_b]
3FA3 ec66        ldd    6, s
3FA5 c30001      addd   #1
3FA8 ed66        std    6, s
3FAA ec68        ldd    8, s
3FAC c30001      addd   #1
3FAF ed68        std    8, s
3FB1 7e3f8b      jmp    $3f8b
L3FB4:
3FB4 ec66        ldd    6, s
3FB6 dd02        std    $02                ; temp_b
3FB8 8600        lda    #0
3FBA a79f1002    sta    [temp_b]
3FBE 3264        leas   4, s
3FC0 39          rts

; ---- serial_send_byte (3FC1)  from 4662 4687 471D 476A 47CE 481B 48D5 4922 4A03 4A7F 4B04 4B13
3FC1 327d        leas   -3, s
3FC3 cc0000      ldd    #0
3FC6 ed60        std    0, s
L3FC8:
3FC8 ec60        ldd    0, s
3FCA 10837530    cmpd   #30000
3FCE 102c0029    lbge   $3ffb
3FD2 7e3fdf      jmp    $3fdf
L3FD5:
3FD5 ec60        ldd    0, s
3FD7 c30001      addd   #1
3FDA ed60        std    0, s
3FDC 7e3fc8      jmp    $3fc8
L3FDF:
3FDF c610        ldb    #16
3FE1 b60201      lda    ACIA_STATUS
3FE4 d702        stb    $02                ; temp_b
3FE6 9402        anda   $02                ; temp_b
3FE8 8100        cmpa   #0
3FEA 1027000a    lbeq   $3ff8
3FEE ec65        ldd    5, s
3FF0 1f98        tfr    b, a
3FF2 b70200      sta    ACIA_DATA
3FF5 7e3ffb      jmp    $3ffb
L3FF8:
3FF8 7e3fd5      jmp    $3fd5
L3FFB:
3FFB 3263        leas   3, s
3FFD 39          rts

; ---- get_key_or_serial (3FFE)  from 3E44 4162 4389 861D 8D15 9EAD
3FFE 327a        leas   -6, s
4000 8600        lda    #0
4002 a763        sta    3, s
4004 8600        lda    #0
4006 a762        sta    2, s
4008 8600        lda    #0
400A b71100      sta    command
400D 8600        lda    #0
400F a762        sta    2, s
L4011:
4011 a662        lda    2, s
4013 8106        cmpa   #6
4015 102c0081    lbge   $409a
4019 7e4021      jmp    $4021
L401C:
401C 6c62        inc    2, s
401E 7e4011      jmp    $4011
L4021:
4021 a662        lda    2, s
4023 1f89        tfr    a, b
4025 1d          sex
4026 3406        pshs   a, b
4028 bd3988      jsr    keypad_read_row
402B 3262        leas   2, s
402D ed60        std    0, s
402F 10830000    cmpd   #0
4033 10270060    lbeq   $4097
4037 8600        lda    #0
4039 a763        sta    3, s
L403B:
403B a663        lda    3, s
403D 8104        cmpa   #4
403F 102c002c    lbge   $406f
4043 7e404b      jmp    $404b
L4046:
4046 6c63        inc    3, s
4048 7e403b      jmp    $403b
L404B:
404B a663        lda    3, s
404D 1f89        tfr    a, b
404F 1d          sex
4050 108ea69e    ldy    #-22882            ; KEYPAD_BITS
4054 a6ab        lda    d, y
4056 1f89        tfr    a, b
4058 1d          sex
4059 dd02        std    $02                ; temp_b
405B ec60        ldd    0, s
405D d403        andb   $03
405F 9402        anda   $02                ; temp_b
4061 10830000    cmpd   #0
4065 10270003    lbeq   $406c
4069 7e406f      jmp    $406f
L406C:
406C 7e4046      jmp    $4046
L406F:
406F cc0004      ldd    #4
4072 dd02        std    $02                ; temp_b
4074 a662        lda    2, s
4076 1f89        tfr    a, b
4078 1d          sex
4079 bda45b      jsr    int_mul
407C c3a686      addd   #-22906            ; KEYPAD_KEYS
407F ed64        std    4, s
4081 a663        lda    3, s
4083 1f89        tfr    a, b
4085 1d          sex
4086 10ae64      ldy    4, s
4089 a6ab        lda    d, y
408B b71100      sta    command
408E 8100        cmpa   #0
4090 10270003    lbeq   $4097
4094 7e409a      jmp    $409a
L4097:
4097 7e401c      jmp    $401c
L409A:
409A b61100      lda    command
409D b11101      cmpa   last_key
40A0 1027000e    lbeq   $40b2
40A4 b61100      lda    command
40A7 b71101      sta    last_key
40AA 8628        lda    #40
40AC b72dda      sta    key_repeat_counter
40AF 7e40fa      jmp    $40fa
L40B2:
40B2 b61100      lda    command
40B5 813e        cmpa   #62
40B7 10270009    lbeq   $40c4
40BB b61100      lda    command
40BE 813c        cmpa   #60
40C0 10260029    lbne   $40ed
L40C4:
40C4 b62dda      lda    key_repeat_counter
40C7 8100        cmpa   #0
40C9 10270007    lbeq   $40d4
40CD b62dda      lda    key_repeat_counter
40D0 4a          deca
40D1 b72dda      sta    key_repeat_counter
L40D4:
40D4 b62dda      lda    key_repeat_counter
40D7 8100        cmpa   #0
40D9 10270008    lbeq   $40e5
40DD 8600        lda    #0
40DF b71100      sta    command
40E2 7e40ea      jmp    $40ea
L40E5:
40E5 860a        lda    #10
40E7 b72dda      sta    key_repeat_counter
L40EA:
40EA 7e40fa      jmp    $40fa
L40ED:
40ED a662        lda    2, s
40EF 8104        cmpa   #4
40F1 102c0005    lbge   $40fa
40F5 8600        lda    #0
40F7 b71100      sta    command
L40FA:
40FA fc11d6      ldd    rx_read_index
40FD 10b311d4    cmpd   rx_write_index
4101 10270030    lbeq   $4135
4105 fc11d6      ldd    rx_read_index
4108 108e1928    ldy    #6440              ; rx_ring
410C a6ab        lda    d, y
410E b71100      sta    command
4111 812c        cmpa   #44
4113 10260005    lbne   $411c
4117 860d        lda    #13
4119 b71100      sta    command
L411C:
411C fc11d6      ldd    rx_read_index
411F c30001      addd   #1
4122 ed64        std    4, s
4124 cc07ff      ldd    #2047
4127 dd02        std    $02                ; temp_b
4129 ec64        ldd    4, s
412B d403        andb   $03
412D 9402        anda   $02                ; temp_b
412F fd11d6      std    rx_read_index
4132 7e4148      jmp    $4148
L4135:
4135 b61100      lda    command
4138 8100        cmpa   #0
413A 1027000a    lbeq   $4148
413E cc01f4      ldd    #500
4141 3406        pshs   a, b
4143 bd396b      jsr    delay
4146 3262        leas   2, s
L4148:
4148 bd6b60      jsr    read_encoders
414B 3266        leas   6, s
414D 39          rts

; ---- wait_key (414E)  from 3D06 4198 41B9 45A1 4C8F 4E7B 519F 60B2 6196 6DD6 6E43 6E80
414E 3260        leas   0, s
L4150:
4150 7e4156      jmp    $4156
L4153:
4153 7e4150      jmp    $4150
L4156:
4156 8601        lda    #1
4158 1f89        tfr    a, b
415A 1d          sex
415B 3406        pshs   a, b
415D bd3c07      jsr    lcd_cursor_mode
4160 3262        leas   2, s
4162 bd3ffe      jsr    get_key_or_serial
4165 cc0258      ldd    #600
4168 3406        pshs   a, b
416A bd396b      jsr    delay
416D 3262        leas   2, s
416F b61100      lda    command
4172 8100        cmpa   #0
4174 10270003    lbeq   $417b
4178 7e417e      jmp    $417e
L417B:
417B 7e4153      jmp    $4153
L417E:
417E 8600        lda    #0
4180 1f89        tfr    a, b
4182 1d          sex
4183 3406        pshs   a, b
4185 bd3c07      jsr    lcd_cursor_mode
4188 3262        leas   2, s
418A 3260        leas   0, s
418C 39          rts

; ---- wait_key_at (418D)  from 61DC
418D 3260        leas   0, s
418F ec62        ldd    2, s
4191 3406        pshs   a, b
4193 bd3ab2      jsr    lcd_cursor_to
4196 3262        leas   2, s
4198 bd414e      jsr    wait_key
419B 3260        leas   0, s
419D 39          rts

; ---- read_number_text (419E)  from 42CA 4314
419E 327a        leas   -6, s
41A0 cc0000      ldd    #0
41A3 ed62        std    2, s
41A5 cc0001      ldd    #1
41A8 ed60        std    0, s
41AA ec68        ldd    8, s
41AC 3406        pshs   a, b
41AE bd3ab2      jsr    lcd_cursor_to
41B1 3262        leas   2, s
L41B3:
41B3 7e41b9      jmp    $41b9
L41B6:
41B6 7e41b3      jmp    $41b3
L41B9:
41B9 bd414e      jsr    wait_key
41BC b61100      lda    command
41BF 810d        cmpa   #13
41C1 10260006    lbne   $41cb
41C5 7e4296      jmp    $4296
L41C8:
41C8 7e41f1      jmp    $41f1
L41CB:
41CB ec60        ldd    0, s
41CD 10830000    cmpd   #0
41D1 1027001c    lbeq   $41f1
41D5 cca6a2      ldd    #-22878            ; "     "
41D8 3406        pshs   a, b
41DA ec6a        ldd    10, s
41DC 3406        pshs   a, b
41DE bd3b63      jsr    lcd_text_at
41E1 3264        leas   4, s
41E3 cc0000      ldd    #0
41E6 ed60        std    0, s
41E8 ec68        ldd    8, s
41EA 3406        pshs   a, b
41EC bd3ab2      jsr    lcd_cursor_to
41EF 3262        leas   2, s
L41F1:
41F1 b61100      lda    command
41F4 817e        cmpa   #126
41F6 1026003b    lbne   $4235
41FA ec62        ldd    2, s
41FC 10830000    cmpd   #0
4200 10270031    lbeq   $4235
4204 ec68        ldd    8, s
4206 830001      subd   #1
4209 ed68        std    8, s
420B 8620        lda    #32
420D 1f89        tfr    a, b
420F 1d          sex
4210 3406        pshs   a, b
4212 ec6a        ldd    10, s
4214 3406        pshs   a, b
4216 bd3af1      jsr    lcd_goto
4219 3264        leas   4, s
421B ec68        ldd    8, s
421D 3406        pshs   a, b
421F bd3ab2      jsr    lcd_cursor_to
4222 3262        leas   2, s
4224 ec62        ldd    2, s
4226 830001      subd   #1
4229 ed62        std    2, s
422B ec6c        ldd    12, s
422D 830001      subd   #1
4230 ed6c        std    12, s
4232 7e4293      jmp    $4293
L4235:
4235 b61100      lda    command
4238 8130        cmpa   #48
423A 102d0009    lblt   $4247
423E b61100      lda    command
4241 8139        cmpa   #57
4243 102f0012    lble   $4259
L4247:
4247 b61100      lda    command
424A 812e        cmpa   #46
424C 10270009    lbeq   $4259
4250 b61100      lda    command
4253 812d        cmpa   #45
4255 1026003a    lbne   $4293
L4259:
4259 ec62        ldd    2, s
425B 10a36a      cmpd   10, s
425E 102c0031    lbge   $4293
4262 ec6c        ldd    12, s
4264 dd02        std    $02                ; temp_b
4266 b61100      lda    command
4269 a79f1002    sta    [temp_b]
426D b61100      lda    command
4270 1f89        tfr    a, b
4272 1d          sex
4273 3406        pshs   a, b
4275 ec6a        ldd    10, s
4277 3406        pshs   a, b
4279 bd3af1      jsr    lcd_goto
427C 3264        leas   4, s
427E ec68        ldd    8, s
4280 c30001      addd   #1
4283 ed68        std    8, s
4285 ec62        ldd    2, s
4287 c30001      addd   #1
428A ed62        std    2, s
428C ec6c        ldd    12, s
428E c30001      addd   #1
4291 ed6c        std    12, s
L4293:
4293 7e41b6      jmp    $41b6
L4296:
4296 ec6c        ldd    12, s
4298 dd02        std    $02                ; temp_b
429A 8600        lda    #0
429C a79f1002    sta    [temp_b]
42A0 3266        leas   6, s
42A2 39          rts

; ---- read_integer (42A3)  from 5C2E 6261 995F 99D8 9A51 9ACA 9B4C 9B87
42A3 3274        leas   -12, s
42A5 8600        lda    #0
42A7 b71107      sta    number_ok
42AA 1f40        tfr    s, d
42AC c30000      addd   #0
42AF dd02        std    $02                ; temp_b
42B1 8600        lda    #0
42B3 a79f1002    sta    [temp_b]
42B7 1f40        tfr    s, d
42B9 c30000      addd   #0
42BC 3406        pshs   a, b
42BE 8607        lda    #7
42C0 1f89        tfr    a, b
42C2 1d          sex
42C3 3406        pshs   a, b
42C5 ece812      ldd    18, s
42C8 3406        pshs   a, b
42CA bd419e      jsr    read_number_text
42CD 3266        leas   6, s
42CF a660        lda    0, s
42D1 8100        cmpa   #0
42D3 10270023    lbeq   $42fa
42D7 cc17a4      ldd    #6052              ; float_value
42DA ed6a        std    10, s
42DC 1f40        tfr    s, d
42DE c30000      addd   #0
42E1 3406        pshs   a, b
42E3 ec6c        ldd    12, s
42E5 3406        pshs   a, b
42E7 bd318e      jsr    f_from_text
42EA 3264        leas   4, s
42EC cc17a4      ldd    #6052              ; float_value
42EF bd31e8      jsr    f_to_int
42F2 fd11aa      std    int_value
42F5 8601        lda    #1
42F7 b71107      sta    number_ok
L42FA:
42FA 326c        leas   12, s
42FC 39          rts

; ---- read_float (42FD)  from 4CE4 4D43 4EB7 4F0C 4FD4 51DB 5230 52D2 5498 54EF 5607 56EF
42FD 327a        leas   -6, s
42FF 8600        lda    #0
4301 b71107      sta    number_ok
4304 cc1132      ldd    #4402              ; text_buffer
4307 3406        pshs   a, b
4309 8607        lda    #7
430B 1f89        tfr    a, b
430D 1d          sex
430E 3406        pshs   a, b
4310 ec6c        ldd    12, s
4312 3406        pshs   a, b
4314 bd419e      jsr    read_number_text
4317 3266        leas   6, s
4319 cc0000      ldd    #0
431C ed60        std    0, s
L431E:
431E ec60        ldd    0, s
4320 10830007    cmpd   #7
4324 102c0021    lbge   $4349
4328 7e4335      jmp    $4335
L432B:
432B ec60        ldd    0, s
432D c30001      addd   #1
4330 ed60        std    0, s
4332 7e431e      jmp    $431e
L4335:
4335 ec60        ldd    0, s
4337 108e1132    ldy    #4402              ; text_buffer
433B a6ab        lda    d, y
433D 8120        cmpa   #32
433F 10270003    lbeq   $4346
4343 7e4349      jmp    $4349
L4346:
4346 7e432b      jmp    $432b
L4349:
4349 b61132      lda    text_buffer
434C 8100        cmpa   #0
434E 1027001a    lbeq   $436c
4352 cc17a4      ldd    #6052              ; float_value
4355 ed62        std    2, s
4357 ec60        ldd    0, s
4359 c31132      addd   #4402              ; text_buffer
435C 3406        pshs   a, b
435E ec64        ldd    4, s
4360 3406        pshs   a, b
4362 bd318e      jsr    f_from_text
4365 3264        leas   4, s
4367 8601        lda    #1
4369 b71107      sta    number_ok
L436C:
436C 3266        leas   6, s
436E 39          rts

; ---- read_text_quiet (436F)  from 4416 4BD5 4BE3
436F 3270        leas   -16, s
4371 cc0000      ldd    #0
4374 ed6a        std    10, s
L4376:
4376 7e4383      jmp    $4383
L4379:
4379 ec6a        ldd    10, s
437B c30001      addd   #1
437E ed6a        std    10, s
4380 7e4376      jmp    $4376
L4383:
4383 7e4389      jmp    $4389
L4386:
4386 7e4383      jmp    $4383
L4389:
4389 bd3ffe      jsr    get_key_or_serial
438C b61100      lda    command
438F 8100        cmpa   #0
4391 10270003    lbeq   $4398
4395 7e439b      jmp    $439b
L4398:
4398 7e4386      jmp    $4386
L439B:
439B b61100      lda    command
439E 810d        cmpa   #13
43A0 10260003    lbne   $43a7
43A4 7e43bb      jmp    $43bb
L43A7:
43A7 ec6a        ldd    10, s
43A9 3160        leay   0, s
43AB 31ab        leay   d, y
43AD 1f20        tfr    y, d
43AF dd02        std    $02                ; temp_b
43B1 b61100      lda    command
43B4 a79f1002    sta    [temp_b]
43B8 7e4379      jmp    $4379
L43BB:
43BB ec6a        ldd    10, s
43BD 3160        leay   0, s
43BF 31ab        leay   d, y
43C1 1f20        tfr    y, d
43C3 dd02        std    $02                ; temp_b
43C5 8600        lda    #0
43C7 a79f1002    sta    [temp_b]
43CB cc0000      ldd    #0
43CE ed6a        std    10, s
L43D0:
43D0 ec6a        ldd    10, s
43D2 10830007    cmpd   #7
43D6 102c001f    lbge   $43f9
43DA 7e43e7      jmp    $43e7
L43DD:
43DD ec6a        ldd    10, s
43DF c30001      addd   #1
43E2 ed6a        std    10, s
43E4 7e43d0      jmp    $43d0
L43E7:
43E7 ec6a        ldd    10, s
43E9 3160        leay   0, s
43EB a6ab        lda    d, y
43ED 8120        cmpa   #32
43EF 10270003    lbeq   $43f6
43F3 7e43f9      jmp    $43f9
L43F6:
43F6 7e43dd      jmp    $43dd
L43F9:
43F9 cc17a4      ldd    #6052              ; float_value
43FC ed6c        std    12, s
43FE 1f40        tfr    s, d
4400 c30000      addd   #0
4403 e36a        addd   10, s
4405 3406        pshs   a, b
4407 ec6e        ldd    14, s
4409 3406        pshs   a, b
440B bd318e      jsr    f_from_text
440E 3264        leas   4, s
4410 32e810      leas   16, s
4413 39          rts

; ---- unused_read_integer_quiet (4414)  from nowhere
4414 3260        leas   0, s
4416 bd436f      jsr    read_text_quiet
4419 cc17a4      ldd    #6052              ; float_value
441C bd31e8      jsr    f_to_int
441F fd11aa      std    int_value
4422 3260        leas   0, s
4424 39          rts

; ---- text_copy_no_end (4425)  from 457C
4425 327c        leas   -4, s
L4427:
4427 a6f808      lda    [8, s]
442A 8100        cmpa   #0
442C 10270020    lbeq   $4450
4430 a6f808      lda    [8, s]
4433 a760        sta    0, s
4435 ec66        ldd    6, s
4437 dd02        std    $02                ; temp_b
4439 a660        lda    0, s
443B a79f1002    sta    [temp_b]
443F ec66        ldd    6, s
4441 c30001      addd   #1
4444 ed66        std    6, s
4446 ec68        ldd    8, s
4448 c30001      addd   #1
444B ed68        std    8, s
444D 7e4427      jmp    $4427
L4450:
4450 3264        leas   4, s
4452 39          rts

; ---- int_to_digits (4453)  from 4592
4453 327a        leas   -6, s
4455 ec6a        ldd    10, s
4457 10830064    cmpd   #100
445B 102c0061    lbge   $44c0
445F cc000a      ldd    #10
4462 dd02        std    $02                ; temp_b
4464 ec6a        ldd    10, s
4466 bda4b7      jsr    int_div
4469 ed60        std    0, s
446B 10830000    cmpd   #0
446F 10260010    lbne   $4483
4473 ec68        ldd    8, s
4475 c30000      addd   #0
4478 dd02        std    $02                ; temp_b
447A 8620        lda    #32
447C a79f1002    sta    [temp_b]
4480 7e4499      jmp    $4499
L4483:
4483 ec60        ldd    0, s
4485 c30030      addd   #48
4488 ed62        std    2, s
448A ec68        ldd    8, s
448C c30000      addd   #0
448F dd02        std    $02                ; temp_b
4491 ec62        ldd    2, s
4493 1f98        tfr    b, a
4495 a79f1002    sta    [temp_b]
L4499:
4499 cc000a      ldd    #10
449C dd02        std    $02                ; temp_b
449E ec60        ldd    0, s
44A0 bda45b      jsr    int_mul
44A3 ed62        std    2, s
44A5 ec6a        ldd    10, s
44A7 a362        subd   2, s
44A9 c30030      addd   #48
44AC ed62        std    2, s
44AE ec68        ldd    8, s
44B0 c30001      addd   #1
44B3 dd02        std    $02                ; temp_b
44B5 ec62        ldd    2, s
44B7 1f98        tfr    b, a
44B9 a79f1002    sta    [temp_b]
44BD 7e4536      jmp    $4536
L44C0:
44C0 cc0064      ldd    #100
44C3 dd02        std    $02                ; temp_b
44C5 ec6a        ldd    10, s
44C7 bda4b7      jsr    int_div
44CA ed60        std    0, s
44CC c30030      addd   #48
44CF ed62        std    2, s
44D1 ec68        ldd    8, s
44D3 c30000      addd   #0
44D6 dd02        std    $02                ; temp_b
44D8 ec62        ldd    2, s
44DA 1f98        tfr    b, a
44DC a79f1002    sta    [temp_b]
44E0 cc0064      ldd    #100
44E3 dd02        std    $02                ; temp_b
44E5 ec60        ldd    0, s
44E7 bda45b      jsr    int_mul
44EA ed62        std    2, s
44EC ec6a        ldd    10, s
44EE a362        subd   2, s
44F0 ed6a        std    10, s
44F2 cc000a      ldd    #10
44F5 dd02        std    $02                ; temp_b
44F7 ec6a        ldd    10, s
44F9 bda4b7      jsr    int_div
44FC ed60        std    0, s
44FE c30030      addd   #48
4501 ed62        std    2, s
4503 ec68        ldd    8, s
4505 c30001      addd   #1
4508 dd02        std    $02                ; temp_b
450A ec62        ldd    2, s
450C 1f98        tfr    b, a
450E a79f1002    sta    [temp_b]
4512 cc000a      ldd    #10
4515 dd02        std    $02                ; temp_b
4517 ec60        ldd    0, s
4519 bda45b      jsr    int_mul
451C ed62        std    2, s
451E ec6a        ldd    10, s
4520 a362        subd   2, s
4522 c30030      addd   #48
4525 ed62        std    2, s
4527 ec68        ldd    8, s
4529 c30002      addd   #2
452C dd02        std    $02                ; temp_b
452E ec62        ldd    2, s
4530 1f98        tfr    b, a
4532 a79f1002    sta    [temp_b]
L4536:
4536 3266        leas   6, s
4538 39          rts

; ---- unused_value_editor (4539)  from nowhere
4539 327a        leas   -6, s
453B cc0001      ldd    #1
453E ed60        std    0, s
4540 ece810      ldd    16, s
4543 10830014    cmpd   #20
4547 102f0013    lble   $455e
454B cc0005      ldd    #5
454E ed60        std    0, s
4550 cc000a      ldd    #10
4553 dd02        std    $02                ; temp_b
4555 ece810      ldd    16, s
4558 bda4b7      jsr    int_div
455B ede810      std    16, s
L455E:
455E cc0000      ldd    #0
4561 ed62        std    2, s
4563 8601        lda    #1
4565 b71107      sta    number_ok
4568 ec6a        ldd    10, s
456A fd11a8      std    display_integer
L456D:
456D 7e4573      jmp    $4573
L4570:
4570 7e456d      jmp    $456d
L4573:
4573 ec68        ldd    8, s
4575 3406        pshs   a, b
4577 cc1132      ldd    #4402              ; text_buffer
457A 3406        pshs   a, b
457C bd4425      jsr    text_copy_no_end
457F 3264        leas   4, s
4581 cc1132      ldd    #4402              ; text_buffer
4584 e3e810      addd   16, s
4587 ed64        std    4, s
4589 fc11a8      ldd    display_integer
458C 3406        pshs   a, b
458E ec66        ldd    6, s
4590 3406        pshs   a, b
4592 bd4453      jsr    int_to_digits
4595 3264        leas   4, s
4597 cc1132      ldd    #4402              ; text_buffer
459A 3406        pshs   a, b
459C bd3c8b      jsr    lcd_line2
459F 3262        leas   2, s
45A1 bd414e      jsr    wait_key
45A4 b61100      lda    command
45A7 8130        cmpa   #48
45A9 102d0027    lblt   $45d4
45AD b61100      lda    command
45B0 8139        cmpa   #57
45B2 102e001e    lbgt   $45d4
45B6 cc000a      ldd    #10
45B9 dd02        std    $02                ; temp_b
45BB ec62        ldd    2, s
45BD bda45b      jsr    int_mul
45C0 ed64        std    4, s
45C2 f61100      ldb    command
45C5 1d          sex
45C6 dd02        std    $02                ; temp_b
45C8 ec64        ldd    4, s
45CA d302        addd   $02                ; temp_b
45CC 830030      subd   #48
45CF ed62        std    2, s
45D1 fd11a8      std    display_integer
L45D4:
45D4 f61100      ldb    command
45D7 1d          sex
45D8 dd02        std    $02                ; temp_b
45DA cc003e      ldd    #62
45DD 9302        subd   $02                ; temp_b
45DF 1027000c    lbeq   $45ef
45E3 cc003c      ldd    #60
45E6 9302        subd   $02                ; temp_b
45E8 1027000e    lbeq   $45fa
45EC 160016      lbra   $4605
L45EF:
45EF fc11a8      ldd    display_integer
45F2 e360        addd   0, s
45F4 fd11a8      std    display_integer
45F7 7e4605      jmp    $4605
L45FA:
45FA fc11a8      ldd    display_integer
45FD a360        subd   0, s
45FF fd11a8      std    display_integer
4602 7e4605      jmp    $4605
L4605:
4605 fc11a8      ldd    display_integer
4608 10a36c      cmpd   12, s
460B 102f0005    lble   $4614
460F ec6c        ldd    12, s
4611 fd11a8      std    display_integer
L4614:
4614 fc11a8      ldd    display_integer
4617 10a36e      cmpd   14, s
461A 102c0005    lbge   $4623
461E ec6e        ldd    14, s
4620 fd11a8      std    display_integer
L4623:
4623 b61100      lda    command
4626 810d        cmpa   #13
4628 10260003    lbne   $462f
462C 7e4643      jmp    $4643
L462F:
462F b61100      lda    command
4632 817e        cmpa   #126
4634 10260008    lbne   $4640
4638 8600        lda    #0
463A b71107      sta    number_ok
463D 7e4643      jmp    $4643
L4640:
4640 7e4570      jmp    $4570
L4643:
4643 3266        leas   6, s
4645 39          rts

; ---- unused_send_without_spaces (4646)  from nowhere
4646 327f        leas   -1, s
L4648:
4648 a6f803      lda    [3, s]
464B 8100        cmpa   #0
464D 10270020    lbeq   $4671
4651 a6f803      lda    [3, s]
4654 8120        cmpa   #32
4656 1027000d    lbeq   $4667
465A a6f803      lda    [3, s]
465D 1f89        tfr    a, b
465F 1d          sex
4660 3406        pshs   a, b
4662 bd3fc1      jsr    serial_send_byte
4665 3262        leas   2, s
L4667:
4667 ec63        ldd    3, s
4669 c30001      addd   #1
466C ed63        std    3, s
466E 7e4648      jmp    $4648
L4671:
4671 3261        leas   1, s
4673 39          rts

; ---- serial_send_text (4674)  from 4711 475E 47C2 480F 4867 4874 48C9 4916 497D 498A 49A4 49F7
4674 327f        leas   -1, s
L4676:
4676 a6f803      lda    [3, s]
4679 8100        cmpa   #0
467B 10270017    lbeq   $4696
467F a6f803      lda    [3, s]
4682 1f89        tfr    a, b
4684 1d          sex
4685 3406        pshs   a, b
4687 bd3fc1      jsr    serial_send_byte
468A 3262        leas   2, s
468C ec63        ldd    3, s
468E c30001      addd   #1
4691 ed63        std    3, s
4693 7e4676      jmp    $4676
L4696:
4696 3261        leas   1, s
4698 39          rts

; ---- text_ten_3_decimals (4699)  from 46F3 4740 47A4 47F1 483E 48AB 48F8 49D9 7160 71A9
4699 3260        leas   0, s
469B cca6a8      ldd    #-22872            ; " 10.000"
469E 3406        pshs   a, b
46A0 cc1132      ldd    #4402              ; text_buffer
46A3 3406        pshs   a, b
46A5 bd3f89      jsr    text_copy
46A8 3264        leas   4, s
46AA 3260        leas   0, s
46AC 39          rts

; ---- text_ten_1_decimal (46AD)  from 4954 4A55
46AD 3260        leas   0, s
46AF cca6b0      ldd    #-22864            ; " 10.0"
46B2 3406        pshs   a, b
46B4 cc1132      ldd    #4402              ; text_buffer
46B7 3406        pshs   a, b
46B9 bd3f89      jsr    text_copy
46BC 3264        leas   4, s
46BE 3260        leas   0, s
46C0 39          rts

; ---- cmd_query_xy (46C1)  from 86DA 9F3A
46C1 327e        leas   -2, s
46C3 bd6ee2      jsr    counts_to_position
46C6 cc0003      ldd    #3
46C9 3406        pshs   a, b
46CB cc0007      ldd    #7
46CE 3406        pshs   a, b
46D0 bd31a0      jsr    f_to_text
46D3 3264        leas   4, s
46D5 cc2e7f      ldd    #11903             ; near_ten_low
46D8 dd02        std    $02                ; temp_b
46DA cc125c      ldd    #4700              ; pos_x
46DD bd317b      jsr    f_compare
46E0 102f0015    lble   $46f9
46E4 cc2e7b      ldd    #11899             ; near_ten_high
46E7 dd02        std    $02                ; temp_b
46E9 cc125c      ldd    #4700              ; pos_x
46EC bd317b      jsr    f_compare
46EF 102c0006    lbge   $46f9
46F3 bd4699      jsr    text_ten_3_decimals
46F6 7e470c      jmp    $470c
L46F9:
46F9 cc125c      ldd    #4700              ; pos_x
46FC ed60        std    0, s
46FE cc1132      ldd    #4402              ; text_buffer
4701 3406        pshs   a, b
4703 ec62        ldd    2, s
4705 3406        pshs   a, b
4707 bd3197      jsr    f_print
470A 3264        leas   4, s
L470C:
470C cc1132      ldd    #4402              ; text_buffer
470F 3406        pshs   a, b
4711 bd4674      jsr    serial_send_text
4714 3262        leas   2, s
4716 8620        lda    #32
4718 1f89        tfr    a, b
471A 1d          sex
471B 3406        pshs   a, b
471D bd3fc1      jsr    serial_send_byte
4720 3262        leas   2, s
4722 cc2e7f      ldd    #11903             ; near_ten_low
4725 dd02        std    $02                ; temp_b
4727 cc126c      ldd    #4716              ; pos_y
472A bd317b      jsr    f_compare
472D 102f0015    lble   $4746
4731 cc2e7b      ldd    #11899             ; near_ten_high
4734 dd02        std    $02                ; temp_b
4736 cc126c      ldd    #4716              ; pos_y
4739 bd317b      jsr    f_compare
473C 102c0006    lbge   $4746
4740 bd4699      jsr    text_ten_3_decimals
4743 7e4759      jmp    $4759
L4746:
4746 cc126c      ldd    #4716              ; pos_y
4749 ed60        std    0, s
474B cc1132      ldd    #4402              ; text_buffer
474E 3406        pshs   a, b
4750 ec62        ldd    2, s
4752 3406        pshs   a, b
4754 bd3197      jsr    f_print
4757 3264        leas   4, s
L4759:
4759 cc1132      ldd    #4402              ; text_buffer
475C 3406        pshs   a, b
475E bd4674      jsr    serial_send_text
4761 3262        leas   2, s
4763 8620        lda    #32
4765 1f89        tfr    a, b
4767 1d          sex
4768 3406        pshs   a, b
476A bd3fc1      jsr    serial_send_byte
476D 3262        leas   2, s
476F bd4a8a      jsr    cmd_H_status_xy
4772 3262        leas   2, s
4774 39          rts

; ---- cmd_a_query_xyz (4775)  from 86E3 9F43
4775 327e        leas   -2, s
4777 cc0003      ldd    #3
477A 3406        pshs   a, b
477C cc0007      ldd    #7
477F 3406        pshs   a, b
4781 bd31a0      jsr    f_to_text
4784 3264        leas   4, s
4786 cc2e7f      ldd    #11903             ; near_ten_low
4789 dd02        std    $02                ; temp_b
478B cc125c      ldd    #4700              ; pos_x
478E bd317b      jsr    f_compare
4791 102f0015    lble   $47aa
4795 cc2e7b      ldd    #11899             ; near_ten_high
4798 dd02        std    $02                ; temp_b
479A cc125c      ldd    #4700              ; pos_x
479D bd317b      jsr    f_compare
47A0 102c0006    lbge   $47aa
47A4 bd4699      jsr    text_ten_3_decimals
47A7 7e47bd      jmp    $47bd
L47AA:
47AA cc125c      ldd    #4700              ; pos_x
47AD ed60        std    0, s
47AF cc1132      ldd    #4402              ; text_buffer
47B2 3406        pshs   a, b
47B4 ec62        ldd    2, s
47B6 3406        pshs   a, b
47B8 bd3197      jsr    f_print
47BB 3264        leas   4, s
L47BD:
47BD cc1132      ldd    #4402              ; text_buffer
47C0 3406        pshs   a, b
47C2 bd4674      jsr    serial_send_text
47C5 3262        leas   2, s
47C7 8620        lda    #32
47C9 1f89        tfr    a, b
47CB 1d          sex
47CC 3406        pshs   a, b
47CE bd3fc1      jsr    serial_send_byte
47D1 3262        leas   2, s
47D3 cc2e7f      ldd    #11903             ; near_ten_low
47D6 dd02        std    $02                ; temp_b
47D8 cc126c      ldd    #4716              ; pos_y
47DB bd317b      jsr    f_compare
47DE 102f0015    lble   $47f7
47E2 cc2e7b      ldd    #11899             ; near_ten_high
47E5 dd02        std    $02                ; temp_b
47E7 cc126c      ldd    #4716              ; pos_y
47EA bd317b      jsr    f_compare
47ED 102c0006    lbge   $47f7
47F1 bd4699      jsr    text_ten_3_decimals
47F4 7e480a      jmp    $480a
L47F7:
47F7 cc126c      ldd    #4716              ; pos_y
47FA ed60        std    0, s
47FC cc1132      ldd    #4402              ; text_buffer
47FF 3406        pshs   a, b
4801 ec62        ldd    2, s
4803 3406        pshs   a, b
4805 bd3197      jsr    f_print
4808 3264        leas   4, s
L480A:
480A cc1132      ldd    #4402              ; text_buffer
480D 3406        pshs   a, b
480F bd4674      jsr    serial_send_text
4812 3262        leas   2, s
4814 8620        lda    #32
4816 1f89        tfr    a, b
4818 1d          sex
4819 3406        pshs   a, b
481B bd3fc1      jsr    serial_send_byte
481E 3262        leas   2, s
4820 cc2e7f      ldd    #11903             ; near_ten_low
4823 dd02        std    $02                ; temp_b
4825 cc127c      ldd    #4732              ; pos_zr
4828 bd317b      jsr    f_compare
482B 102f0015    lble   $4844
482F cc2e7b      ldd    #11899             ; near_ten_high
4832 dd02        std    $02                ; temp_b
4834 cc127c      ldd    #4732              ; pos_zr
4837 bd317b      jsr    f_compare
483A 102c0006    lbge   $4844
483E bd4699      jsr    text_ten_3_decimals
4841 7e4857      jmp    $4857
L4844:
4844 cc127c      ldd    #4732              ; pos_zr
4847 ed60        std    0, s
4849 cc1132      ldd    #4402              ; text_buffer
484C 3406        pshs   a, b
484E ec62        ldd    2, s
4850 3406        pshs   a, b
4852 bd3197      jsr    f_print
4855 3264        leas   4, s
L4857:
4857 fc11e2      ldd    axes_type
485A 10830001    cmpd   #1
485E 1026000d    lbne   $486f
4862 cca6b6      ldd    #-22858            ; " 00.000"
4865 3406        pshs   a, b
4867 bd4674      jsr    serial_send_text
486A 3262        leas   2, s
486C 7e4879      jmp    $4879
L486F:
486F cc1132      ldd    #4402              ; text_buffer
4872 3406        pshs   a, b
4874 bd4674      jsr    serial_send_text
4877 3262        leas   2, s
L4879:
4879 3262        leas   2, s
487B 39          rts

; ---- cmd_h_query_xyr (487C)  from 86EF 9F5B
487C 327e        leas   -2, s
487E cc0003      ldd    #3
4881 3406        pshs   a, b
4883 cc0007      ldd    #7
4886 3406        pshs   a, b
4888 bd31a0      jsr    f_to_text
488B 3264        leas   4, s
488D cc2e7f      ldd    #11903             ; near_ten_low
4890 dd02        std    $02                ; temp_b
4892 cc125c      ldd    #4700              ; pos_x
4895 bd317b      jsr    f_compare
4898 102f0015    lble   $48b1
489C cc2e7b      ldd    #11899             ; near_ten_high
489F dd02        std    $02                ; temp_b
48A1 cc125c      ldd    #4700              ; pos_x
48A4 bd317b      jsr    f_compare
48A7 102c0006    lbge   $48b1
48AB bd4699      jsr    text_ten_3_decimals
48AE 7e48c4      jmp    $48c4
L48B1:
48B1 cc125c      ldd    #4700              ; pos_x
48B4 ed60        std    0, s
48B6 cc1132      ldd    #4402              ; text_buffer
48B9 3406        pshs   a, b
48BB ec62        ldd    2, s
48BD 3406        pshs   a, b
48BF bd3197      jsr    f_print
48C2 3264        leas   4, s
L48C4:
48C4 cc1132      ldd    #4402              ; text_buffer
48C7 3406        pshs   a, b
48C9 bd4674      jsr    serial_send_text
48CC 3262        leas   2, s
48CE 8620        lda    #32
48D0 1f89        tfr    a, b
48D2 1d          sex
48D3 3406        pshs   a, b
48D5 bd3fc1      jsr    serial_send_byte
48D8 3262        leas   2, s
48DA cc2e7f      ldd    #11903             ; near_ten_low
48DD dd02        std    $02                ; temp_b
48DF cc126c      ldd    #4716              ; pos_y
48E2 bd317b      jsr    f_compare
48E5 102f0015    lble   $48fe
48E9 cc2e7b      ldd    #11899             ; near_ten_high
48EC dd02        std    $02                ; temp_b
48EE cc126c      ldd    #4716              ; pos_y
48F1 bd317b      jsr    f_compare
48F4 102c0006    lbge   $48fe
48F8 bd4699      jsr    text_ten_3_decimals
48FB 7e4911      jmp    $4911
L48FE:
48FE cc126c      ldd    #4716              ; pos_y
4901 ed60        std    0, s
4903 cc1132      ldd    #4402              ; text_buffer
4906 3406        pshs   a, b
4908 ec62        ldd    2, s
490A 3406        pshs   a, b
490C bd3197      jsr    f_print
490F 3264        leas   4, s
L4911:
4911 cc1132      ldd    #4402              ; text_buffer
4914 3406        pshs   a, b
4916 bd4674      jsr    serial_send_text
4919 3262        leas   2, s
491B 8620        lda    #32
491D 1f89        tfr    a, b
491F 1d          sex
4920 3406        pshs   a, b
4922 bd3fc1      jsr    serial_send_byte
4925 3262        leas   2, s
4927 cc0001      ldd    #1
492A 3406        pshs   a, b
492C cc0005      ldd    #5
492F 3406        pshs   a, b
4931 bd31a0      jsr    f_to_text
4934 3264        leas   4, s
4936 cc2e7f      ldd    #11903             ; near_ten_low
4939 dd02        std    $02                ; temp_b
493B cc127c      ldd    #4732              ; pos_zr
493E bd317b      jsr    f_compare
4941 102f0015    lble   $495a
4945 cc2e7b      ldd    #11899             ; near_ten_high
4948 dd02        std    $02                ; temp_b
494A cc127c      ldd    #4732              ; pos_zr
494D bd317b      jsr    f_compare
4950 102c0006    lbge   $495a
4954 bd46ad      jsr    text_ten_1_decimal
4957 7e496d      jmp    $496d
L495A:
495A cc127c      ldd    #4732              ; pos_zr
495D ed60        std    0, s
495F cc1132      ldd    #4402              ; text_buffer
4962 3406        pshs   a, b
4964 ec62        ldd    2, s
4966 3406        pshs   a, b
4968 bd3197      jsr    f_print
496B 3264        leas   4, s
L496D:
496D fc11e2      ldd    axes_type
4970 10830001    cmpd   #1
4974 1026000d    lbne   $4985
4978 cca6be      ldd    #-22850            ; " 00.0"
497B 3406        pshs   a, b
497D bd4674      jsr    serial_send_text
4980 3262        leas   2, s
4982 7e498f      jmp    $498f
L4985:
4985 cc1132      ldd    #4402              ; text_buffer
4988 3406        pshs   a, b
498A bd4674      jsr    serial_send_text
498D 3262        leas   2, s
L498F:
498F 3262        leas   2, s
4991 39          rts

; ---- cmd_b_query_z (4992)  from 86E9 9F49
4992 327e        leas   -2, s
4994 fc11e2      ldd    axes_type
4997 10830001    cmpd   #1
499B 1026000d    lbne   $49ac
499F cca6c4      ldd    #-22844            ; " 00.000 E"
49A2 3406        pshs   a, b
49A4 bd4674      jsr    serial_send_text
49A7 3262        leas   2, s
49A9 7e4a0b      jmp    $4a0b
L49AC:
49AC cc0003      ldd    #3
49AF 3406        pshs   a, b
49B1 cc0007      ldd    #7
49B4 3406        pshs   a, b
49B6 bd31a0      jsr    f_to_text
49B9 3264        leas   4, s
49BB cc2e7f      ldd    #11903             ; near_ten_low
49BE dd02        std    $02                ; temp_b
49C0 cc127c      ldd    #4732              ; pos_zr
49C3 bd317b      jsr    f_compare
49C6 102f0015    lble   $49df
49CA cc2e7b      ldd    #11899             ; near_ten_high
49CD dd02        std    $02                ; temp_b
49CF cc127c      ldd    #4732              ; pos_zr
49D2 bd317b      jsr    f_compare
49D5 102c0006    lbge   $49df
49D9 bd4699      jsr    text_ten_3_decimals
49DC 7e49f2      jmp    $49f2
L49DF:
49DF cc127c      ldd    #4732              ; pos_zr
49E2 ed60        std    0, s
49E4 cc1132      ldd    #4402              ; text_buffer
49E7 3406        pshs   a, b
49E9 ec62        ldd    2, s
49EB 3406        pshs   a, b
49ED bd3197      jsr    f_print
49F0 3264        leas   4, s
L49F2:
49F2 cc1132      ldd    #4402              ; text_buffer
49F5 3406        pshs   a, b
49F7 bd4674      jsr    serial_send_text
49FA 3262        leas   2, s
49FC 8620        lda    #32
49FE 1f89        tfr    a, b
4A00 1d          sex
4A01 3406        pshs   a, b
4A03 bd3fc1      jsr    serial_send_byte
4A06 3262        leas   2, s
4A08 bd4b1b      jsr    cmd_c_status_z
L4A0B:
4A0B 3262        leas   2, s
4A0D 39          rts

; ---- cmd_i_query_r (4A0E)  from 86F5 9F61
4A0E 327e        leas   -2, s
4A10 fc11e2      ldd    axes_type
4A13 10830001    cmpd   #1
4A17 1026000d    lbne   $4a28
4A1B cca6ce      ldd    #-22834            ; " 00.0 E"
4A1E 3406        pshs   a, b
4A20 bd4674      jsr    serial_send_text
4A23 3262        leas   2, s
4A25 7e4a87      jmp    $4a87
L4A28:
4A28 cc0001      ldd    #1
4A2B 3406        pshs   a, b
4A2D cc0005      ldd    #5
4A30 3406        pshs   a, b
4A32 bd31a0      jsr    f_to_text
4A35 3264        leas   4, s
4A37 cc2e7f      ldd    #11903             ; near_ten_low
4A3A dd02        std    $02                ; temp_b
4A3C cc127c      ldd    #4732              ; pos_zr
4A3F bd317b      jsr    f_compare
4A42 102f0015    lble   $4a5b
4A46 cc2e7b      ldd    #11899             ; near_ten_high
4A49 dd02        std    $02                ; temp_b
4A4B cc127c      ldd    #4732              ; pos_zr
4A4E bd317b      jsr    f_compare
4A51 102c0006    lbge   $4a5b
4A55 bd46ad      jsr    text_ten_1_decimal
4A58 7e4a6e      jmp    $4a6e
L4A5B:
4A5B cc127c      ldd    #4732              ; pos_zr
4A5E ed60        std    0, s
4A60 cc1132      ldd    #4402              ; text_buffer
4A63 3406        pshs   a, b
4A65 ec62        ldd    2, s
4A67 3406        pshs   a, b
4A69 bd3197      jsr    f_print
4A6C 3264        leas   4, s
L4A6E:
4A6E cc1132      ldd    #4402              ; text_buffer
4A71 3406        pshs   a, b
4A73 bd4674      jsr    serial_send_text
4A76 3262        leas   2, s
4A78 8620        lda    #32
4A7A 1f89        tfr    a, b
4A7C 1d          sex
4A7D 3406        pshs   a, b
4A7F bd3fc1      jsr    serial_send_byte
4A82 3262        leas   2, s
4A84 bd4b86      jsr    cmd_j_status_r
L4A87:
4A87 3262        leas   2, s
4A89 39          rts

; ---- cmd_H_status_xy (4A8A)  from 476F 86C8 9F73
4A8A 327a        leas   -6, s
4A8C c60f        ldb    #15
4A8E b60e00      lda    LIMIT_SWITCHES
4A91 d702        stb    $02                ; temp_b
4A93 9402        anda   $02                ; temp_b
4A95 1f89        tfr    a, b
4A97 1d          sex
4A98 ed60        std    0, s
4A9A cc0053      ldd    #83
4A9D ed62        std    2, s
4A9F b6110f      lda    dir_x
4AA2 8100        cmpa   #0
4AA4 10270011    lbeq   $4ab9
4AA8 b61111      lda    dir_y
4AAB 8100        cmpa   #0
4AAD 10270008    lbeq   $4ab9
4AB1 cc004d      ldd    #77
4AB4 ed62        std    2, s
4AB6 7e4ad8      jmp    $4ad8
L4AB9:
4AB9 b6110f      lda    dir_x
4ABC 8100        cmpa   #0
4ABE 10270008    lbeq   $4aca
4AC2 cc0058      ldd    #88
4AC5 ed62        std    2, s
4AC7 7e4ad8      jmp    $4ad8
L4ACA:
4ACA b61111      lda    dir_y
4ACD 8100        cmpa   #0
4ACF 10270005    lbeq   $4ad8
4AD3 cc0059      ldd    #89
4AD6 ed62        std    2, s
L4AD8:
4AD8 ec60        ldd    0, s
4ADA 10830000    cmpd   #0
4ADE 10270013    lbeq   $4af5
4AE2 ec60        ldd    0, s
4AE4 58          lslb
4AE5 49          rola
4AE6 108ea6d6    ldy    #-22826            ; SWITCH_DIGIT_XY
4AEA ecab        ldd    d, y
4AEC ed64        std    4, s
4AEE cc0030      ldd    #48
4AF1 e364        addd   4, s
4AF3 ed62        std    2, s
L4AF5:
4AF5 fc2e93      ldd    keypad_box_reads_4
4AF8 10830000    cmpd   #0
4AFC 1026000c    lbne   $4b0c
4B00 ec62        ldd    2, s
4B02 3406        pshs   a, b
4B04 bd3fc1      jsr    serial_send_byte
4B07 3262        leas   2, s
4B09 7e4b18      jmp    $4b18
L4B0C:
4B0C 864c        lda    #76
4B0E 1f89        tfr    a, b
4B10 1d          sex
4B11 3406        pshs   a, b
4B13 bd3fc1      jsr    serial_send_byte
4B16 3262        leas   2, s
L4B18:
4B18 3266        leas   6, s
4B1A 39          rts

; ---- cmd_c_status_z (4B1B)  from 4A08 86CE 9F4F
4B1B 327a        leas   -6, s
4B1D c630        ldb    #48
4B1F b60e00      lda    LIMIT_SWITCHES
4B22 d702        stb    $02                ; temp_b
4B24 9402        anda   $02                ; temp_b
4B26 c610        ldb    #16
4B28 bda515      jsr    byte_div
4B2B 1f89        tfr    a, b
4B2D 4f          clra
4B2E ed60        std    0, s
4B30 cc0053      ldd    #83
4B33 ed62        std    2, s
4B35 b61126      lda    dir_zr
4B38 8100        cmpa   #0
4B3A 10270005    lbeq   $4b43
4B3E cc005a      ldd    #90
4B41 ed62        std    2, s
L4B43:
4B43 ec60        ldd    0, s
4B45 10830000    cmpd   #0
4B49 10270013    lbeq   $4b60
4B4D ec60        ldd    0, s
4B4F 58          lslb
4B50 49          rola
4B51 108ea6f6    ldy    #-22794            ; SWITCH_DIGIT_Z
4B55 ecab        ldd    d, y
4B57 ed64        std    4, s
4B59 cc0030      ldd    #48
4B5C e364        addd   4, s
4B5E ed62        std    2, s
L4B60:
4B60 fc11e2      ldd    axes_type
4B63 10830001    cmpd   #1
4B67 1026000f    lbne   $4b7a
4B6B 8645        lda    #69
4B6D 1f89        tfr    a, b
4B6F 1d          sex
4B70 3406        pshs   a, b
4B72 bd3fc1      jsr    serial_send_byte
4B75 3262        leas   2, s
4B77 7e4b83      jmp    $4b83
L4B7A:
4B7A ec62        ldd    2, s
4B7C 3406        pshs   a, b
4B7E bd3fc1      jsr    serial_send_byte
4B81 3262        leas   2, s
L4B83:
4B83 3266        leas   6, s
4B85 39          rts

; ---- cmd_j_status_r (4B86)  from 4A84 86D4 9F67
4B86 327e        leas   -2, s
4B88 cc0053      ldd    #83
4B8B ed60        std    0, s
4B8D b61126      lda    dir_zr
4B90 8100        cmpa   #0
4B92 10270005    lbeq   $4b9b
4B96 cc0052      ldd    #82
4B99 ed60        std    0, s
L4B9B:
4B9B fc11e2      ldd    axes_type
4B9E 10830001    cmpd   #1
4BA2 1026000f    lbne   $4bb5
4BA6 8645        lda    #69
4BA8 1f89        tfr    a, b
4BAA 1d          sex
4BAB 3406        pshs   a, b
4BAD bd3fc1      jsr    serial_send_byte
4BB0 3262        leas   2, s
4BB2 7e4bbe      jmp    $4bbe
L4BB5:
4BB5 ec60        ldd    0, s
4BB7 3406        pshs   a, b
4BB9 bd3fc1      jsr    serial_send_byte
4BBC 3262        leas   2, s
L4BBE:
4BBE 3262        leas   2, s
4BC0 39          rts

; ---- cmd_C_stage_type (4BC1)  from A019
4BC1 327e        leas   -2, s
4BC3 cc0030      ldd    #48
4BC6 f311e2      addd   axes_type
4BC9 3406        pshs   a, b
4BCB bd3fc1      jsr    serial_send_byte
4BCE 3262        leas   2, s
4BD0 3262        leas   2, s
4BD2 39          rts

; ---- unused_fine_move_xy (4BD3)  from nowhere
4BD3 3260        leas   0, s
4BD5 bd436f      jsr    read_text_quiet
4BD8 cc17a4      ldd    #6052              ; float_value
4BDB dd02        std    $02                ; temp_b
4BDD cc17bc      ldd    #6076              ; move_x
4BE0 bd31a9      jsr    f_store
4BE3 bd436f      jsr    read_text_quiet
4BE6 cc17a4      ldd    #6052              ; float_value
4BE9 dd02        std    $02                ; temp_b
4BEB cc17c0      ldd    #6080              ; move_y
4BEE bd31a9      jsr    f_store
4BF1 cc0003      ldd    #3
4BF4 3406        pshs   a, b
4BF6 bd7514      jsr    move_axes
4BF9 3262        leas   2, s
4BFB 3260        leas   0, s
4BFD 39          rts

; ---- goto_dispatch (4BFE)  from 9FF6 A001 A007
4BFE 3260        leas   0, s
L4C00:
4C00 7e4c06      jmp    $4c06
L4C03:
4C03 7e4c00      jmp    $4c00
L4C06:
4C06 b61100      lda    command
4C09 8147        cmpa   #71
4C0B 10260003    lbne   $4c12
4C0F bd4c53      jsr    cmd_G_goto_xy
L4C12:
4C12 b61100      lda    command
4C15 8167        cmpa   #103
4C17 10260003    lbne   $4c1e
4C1B bd4e34      jsr    cmd_g_goto_xyz
L4C1E:
4C1E b61100      lda    command
4C21 816b        cmpa   #107
4C23 10260003    lbne   $4c2a
4C27 bd5158      jsr    cmd_k_goto_xyr
L4C2A:
4C2A b61100      lda    command
4C2D 8147        cmpa   #71
4C2F 10270015    lbeq   $4c48
4C33 b61100      lda    command
4C36 8167        cmpa   #103
4C38 1027000c    lbeq   $4c48
4C3C b61100      lda    command
4C3F 816b        cmpa   #107
4C41 10270003    lbeq   $4c48
4C45 7e4c4b      jmp    $4c4b
L4C48:
4C48 7e4c03      jmp    $4c03
L4C4B:
4C4B 8600        lda    #0
4C4D b71100      sta    command
4C50 3260        leas   0, s
4C52 39          rts

; ---- cmd_G_goto_xy (4C53)  from 4C0F
4C53 3279        leas   -7, s
4C55 bd6ee2      jsr    counts_to_position
4C58 8600        lda    #0
4C5A b71100      sta    command
L4C5D:
4C5D 7e4c63      jmp    $4c63
L4C60:
4C60 7e4c5d      jmp    $4c5d
L4C63:
4C63 8600        lda    #0
4C65 b71178      sta    never_read_1178
4C68 bd3c5b      jsr    lcd_clear
4C6B 8600        lda    #0
4C6D a762        sta    2, s
4C6F cc125c      ldd    #4700              ; pos_x
4C72 dd02        std    $02                ; temp_b
4C74 cc17dc      ldd    #6108              ; target_x
4C77 bd31a9      jsr    f_store
4C7A cc126c      ldd    #4716              ; pos_y
4C7D dd02        std    $02                ; temp_b
4C7F cc17e0      ldd    #6112              ; target_y
4C82 bd31a9      jsr    f_store
4C85 cca6fe      ldd    #-22786            ; "GoTo(1)  X(2)  Y(3)"
4C88 3406        pshs   a, b
4C8A bd3c76      jsr    lcd_line1
4C8D 3262        leas   2, s
4C8F bd414e      jsr    wait_key
4C92 b61100      lda    command
4C95 1f89        tfr    a, b
4C97 1d          sex
4C98 ed60        std    0, s
4C9A 10830031    cmpd   #49
4C9E 10260005    lbne   $4ca7
4CA2 cc004d      ldd    #77
4CA5 ed60        std    0, s
L4CA7:
4CA7 ec60        ldd    0, s
4CA9 10830032    cmpd   #50
4CAD 10260005    lbne   $4cb6
4CB1 cc0058      ldd    #88
4CB4 ed60        std    0, s
L4CB6:
4CB6 ec60        ldd    0, s
4CB8 10830033    cmpd   #51
4CBC 10260005    lbne   $4cc5
4CC0 cc0059      ldd    #89
4CC3 ed60        std    0, s
L4CC5:
4CC5 7e4ccb      jmp    $4ccb
L4CC8:
4CC8 7e4cc5      jmp    $4cc5
L4CCB:
4CCB ec60        ldd    0, s
4CCD 1083004d    cmpd   #77
4CD1 1027000a    lbeq   $4cdf
4CD5 ec60        ldd    0, s
4CD7 10830058    cmpd   #88
4CDB 1026004b    lbne   $4d2a
L4CDF:
4CDF cc0017      ldd    #23
4CE2 3406        pshs   a, b
4CE4 bd42fd      jsr    read_float
4CE7 3262        leas   2, s
4CE9 b61107      lda    number_ok
4CEC bda567      jsr    not_byte
4CEF 8100        cmpa   #0
4CF1 10270003    lbeq   $4cf8
4CF5 7e4d93      jmp    $4d93
L4CF8:
4CF8 cc1230      ldd    #4656              ; max_x
4CFB bd3165      jsr    f_neg
4CFE dd02        std    $02                ; temp_b
4D00 cc17a4      ldd    #6052              ; float_value
4D03 bd317b      jsr    f_compare
4D06 102c0003    lbge   $4d0d
4D0A 7e4d93      jmp    $4d93
L4D0D:
4D0D cc1230      ldd    #4656              ; max_x
4D10 dd02        std    $02                ; temp_b
4D12 cc17a4      ldd    #6052              ; float_value
4D15 bd317b      jsr    f_compare
4D18 102f0003    lble   $4d1f
4D1C 7e4d93      jmp    $4d93
L4D1F:
4D1F cc17a4      ldd    #6052              ; float_value
4D22 dd02        std    $02                ; temp_b
4D24 cc17dc      ldd    #6108              ; target_x
4D27 bd31a9      jsr    f_store
L4D2A:
4D2A ec60        ldd    0, s
4D2C 1083004d    cmpd   #77
4D30 1027000a    lbeq   $4d3e
4D34 ec60        ldd    0, s
4D36 10830059    cmpd   #89
4D3A 1026004b    lbne   $4d89
L4D3E:
4D3E cc001e      ldd    #30
4D41 3406        pshs   a, b
4D43 bd42fd      jsr    read_float
4D46 3262        leas   2, s
4D48 b61107      lda    number_ok
4D4B bda567      jsr    not_byte
4D4E 8100        cmpa   #0
4D50 10270003    lbeq   $4d57
4D54 7e4d93      jmp    $4d93
L4D57:
4D57 cc1238      ldd    #4664              ; max_y
4D5A bd3165      jsr    f_neg
4D5D dd02        std    $02                ; temp_b
4D5F cc17a4      ldd    #6052              ; float_value
4D62 bd317b      jsr    f_compare
4D65 102c0003    lbge   $4d6c
4D69 7e4d93      jmp    $4d93
L4D6C:
4D6C cc1238      ldd    #4664              ; max_y
4D6F dd02        std    $02                ; temp_b
4D71 cc17a4      ldd    #6052              ; float_value
4D74 bd317b      jsr    f_compare
4D77 102f0003    lble   $4d7e
4D7B 7e4d93      jmp    $4d93
L4D7E:
4D7E cc17a4      ldd    #6052              ; float_value
4D81 dd02        std    $02                ; temp_b
4D83 cc17e0      ldd    #6112              ; target_y
4D86 bd31a9      jsr    f_store
L4D89:
4D89 8601        lda    #1
4D8B a762        sta    2, s
4D8D 7e4d93      jmp    $4d93
L4D90:
4D90 7e4cc8      jmp    $4cc8
L4D93:
4D93 a662        lda    2, s
4D95 8100        cmpa   #0
4D97 1027008a    lbeq   $4e25
4D9B bd6ee2      jsr    counts_to_position
4D9E bd3c5b      jsr    lcd_clear
4DA1 ec60        ldd    0, s
4DA3 1083004d    cmpd   #77
4DA7 10260030    lbne   $4ddb
4DAB cc1830      ldd    #6192              ; backlash_xy
4DAE dd02        std    $02                ; temp_b
4DB0 cc17dc      ldd    #6108              ; target_x
4DB3 bd3126      jsr    f_sub
4DB6 dd02        std    $02                ; temp_b
4DB8 cc17bc      ldd    #6076              ; move_x
4DBB bd31a9      jsr    f_store
4DBE cc1830      ldd    #6192              ; backlash_xy
4DC1 dd02        std    $02                ; temp_b
4DC3 cc17e0      ldd    #6112              ; target_y
4DC6 bd3126      jsr    f_sub
4DC9 dd02        std    $02                ; temp_b
4DCB cc17c0      ldd    #6080              ; move_y
4DCE bd31a9      jsr    f_store
4DD1 cc0001      ldd    #1
4DD4 3406        pshs   a, b
4DD6 bd7514      jsr    move_axes
4DD9 3262        leas   2, s
L4DDB:
4DDB cc17dc      ldd    #6108              ; target_x
4DDE dd02        std    $02                ; temp_b
4DE0 cc17bc      ldd    #6076              ; move_x
4DE3 bd31a9      jsr    f_store
4DE6 cc17e0      ldd    #6112              ; target_y
4DE9 dd02        std    $02                ; temp_b
4DEB cc17c0      ldd    #6080              ; move_y
4DEE bd31a9      jsr    f_store
4DF1 ec60        ldd    0, s
4DF3 1083004d    cmpd   #77
4DF7 10260016    lbne   $4e11
4DFB b61103      lda    abort_flag
4DFE bda567      jsr    not_byte
4E01 8100        cmpa   #0
4E03 1027000a    lbeq   $4e11
4E07 cc0002      ldd    #2
4E0A 3406        pshs   a, b
4E0C bd7514      jsr    move_axes
4E0F 3262        leas   2, s
L4E11:
4E11 ec60        ldd    0, s
4E13 1083004d    cmpd   #77
4E17 1027000a    lbeq   $4e25
4E1B cc0002      ldd    #2
4E1E 3406        pshs   a, b
4E20 bd7514      jsr    move_axes
4E23 3262        leas   2, s
L4E25:
4E25 bd3c5b      jsr    lcd_clear
4E28 bd6cc9      jsr    empty_routine
4E2B 7e4e31      jmp    $4e31
L4E2E:
4E2E 7e4c60      jmp    $4c60
L4E31:
4E31 3267        leas   7, s
4E33 39          rts

; ---- cmd_g_goto_xyz (4E34)  from 4C1B
4E34 3277        leas   -9, s
4E36 bd6ee2      jsr    counts_to_position
4E39 8600        lda    #0
4E3B b71100      sta    command
L4E3E:
4E3E 7e4e44      jmp    $4e44
L4E41:
4E41 7e4e3e      jmp    $4e3e
L4E44:
4E44 8600        lda    #0
4E46 b71178      sta    never_read_1178
4E49 bd3c5b      jsr    lcd_clear
4E4C 8600        lda    #0
4E4E a764        sta    4, s
4E50 cc125c      ldd    #4700              ; pos_x
4E53 dd02        std    $02                ; temp_b
4E55 cc17dc      ldd    #6108              ; target_x
4E58 bd31a9      jsr    f_store
4E5B cc126c      ldd    #4716              ; pos_y
4E5E dd02        std    $02                ; temp_b
4E60 cc17e0      ldd    #6112              ; target_y
4E63 bd31a9      jsr    f_store
4E66 cc127c      ldd    #4732              ; pos_zr
4E69 dd02        std    $02                ; temp_b
4E6B cc17e4      ldd    #6116              ; target_zr
4E6E bd31a9      jsr    f_store
4E71 cca712      ldd    #-22766            ; "GoTo  X    Y "
4E74 3406        pshs   a, b
4E76 bd3c76      jsr    lcd_line1
4E79 3262        leas   2, s
4E7B bd414e      jsr    wait_key
4E7E b61100      lda    command
4E81 1f89        tfr    a, b
4E83 1d          sex
4E84 ed60        std    0, s
4E86 10830031    cmpd   #49
4E8A 10260005    lbne   $4e93
4E8E cc004d      ldd    #77
4E91 ed60        std    0, s
L4E93:
4E93 ec60        ldd    0, s
4E95 10830034    cmpd   #52
4E99 10260005    lbne   $4ea2
4E9D cc005a      ldd    #90
4EA0 ed60        std    0, s
L4EA2:
4EA2 7e4ea8      jmp    $4ea8
L4EA5:
4EA5 7e4ea2      jmp    $4ea2
L4EA8:
4EA8 ec60        ldd    0, s
4EAA 1083004d    cmpd   #77
4EAE 1026004b    lbne   $4efd
4EB2 cc0017      ldd    #23
4EB5 3406        pshs   a, b
4EB7 bd42fd      jsr    read_float
4EBA 3262        leas   2, s
4EBC b61107      lda    number_ok
4EBF bda567      jsr    not_byte
4EC2 8100        cmpa   #0
4EC4 10270003    lbeq   $4ecb
4EC8 7e5059      jmp    $5059
L4ECB:
4ECB cc1230      ldd    #4656              ; max_x
4ECE bd3165      jsr    f_neg
4ED1 dd02        std    $02                ; temp_b
4ED3 cc17a4      ldd    #6052              ; float_value
4ED6 bd317b      jsr    f_compare
4ED9 102c0003    lbge   $4ee0
4EDD 7e5059      jmp    $5059
L4EE0:
4EE0 cc1230      ldd    #4656              ; max_x
4EE3 dd02        std    $02                ; temp_b
4EE5 cc17a4      ldd    #6052              ; float_value
4EE8 bd317b      jsr    f_compare
4EEB 102f0003    lble   $4ef2
4EEF 7e5059      jmp    $5059
L4EF2:
4EF2 cc17a4      ldd    #6052              ; float_value
4EF5 dd02        std    $02                ; temp_b
4EF7 cc17dc      ldd    #6108              ; target_x
4EFA bd31a9      jsr    f_store
L4EFD:
4EFD ec60        ldd    0, s
4EFF 1083004d    cmpd   #77
4F03 1026004b    lbne   $4f52
4F07 cc001e      ldd    #30
4F0A 3406        pshs   a, b
4F0C bd42fd      jsr    read_float
4F0F 3262        leas   2, s
4F11 b61107      lda    number_ok
4F14 bda567      jsr    not_byte
4F17 8100        cmpa   #0
4F19 10270003    lbeq   $4f20
4F1D 7e5059      jmp    $5059
L4F20:
4F20 cc1238      ldd    #4664              ; max_y
4F23 bd3165      jsr    f_neg
4F26 dd02        std    $02                ; temp_b
4F28 cc17a4      ldd    #6052              ; float_value
4F2B bd317b      jsr    f_compare
4F2E 102c0003    lbge   $4f35
4F32 7e5059      jmp    $5059
L4F35:
4F35 cc1238      ldd    #4664              ; max_y
4F38 dd02        std    $02                ; temp_b
4F3A cc17a4      ldd    #6052              ; float_value
4F3D bd317b      jsr    f_compare
4F40 102f0003    lble   $4f47
4F44 7e5059      jmp    $5059
L4F47:
4F47 cc17a4      ldd    #6052              ; float_value
4F4A dd02        std    $02                ; temp_b
4F4C cc17e0      ldd    #6112              ; target_y
4F4F bd31a9      jsr    f_store
L4F52:
4F52 ec60        ldd    0, s
4F54 1083004d    cmpd   #77
4F58 1027000a    lbeq   $4f66
4F5C ec60        ldd    0, s
4F5E 1083005a    cmpd   #90
4F62 10260026    lbne   $4f8c
L4F66:
4F66 fc11e2      ldd    axes_type
4F69 10830002    cmpd   #2
4F6D 1026001b    lbne   $4f8c
4F71 cc005a      ldd    #90
4F74 ed62        std    2, s
4F76 cc123c      ldd    #4668              ; min_z
4F79 dd02        std    $02                ; temp_b
4F7B cc2dab      ldd    #11691             ; limit_low
4F7E bd31a9      jsr    f_store
4F81 cc1240      ldd    #4672              ; max_z
4F84 dd02        std    $02                ; temp_b
4F86 cc2daf      ldd    #11695             ; limit_high
4F89 bd31a9      jsr    f_store
L4F8C:
4F8C fc11e2      ldd    axes_type
4F8F 10830003    cmpd   #3
4F93 1026001b    lbne   $4fb2
4F97 cc0052      ldd    #82
4F9A ed62        std    2, s
4F9C cc1244      ldd    #4676              ; min_r
4F9F dd02        std    $02                ; temp_b
4FA1 cc2dab      ldd    #11691             ; limit_low
4FA4 bd31a9      jsr    f_store
4FA7 cc1248      ldd    #4680              ; max_r
4FAA dd02        std    $02                ; temp_b
4FAC cc2daf      ldd    #11695             ; limit_high
4FAF bd31a9      jsr    f_store
L4FB2:
4FB2 ec62        ldd    2, s
4FB4 3406        pshs   a, b
4FB6 cc0011      ldd    #17
4FB9 3406        pshs   a, b
4FBB bd3af1      jsr    lcd_goto
4FBE 3264        leas   4, s
4FC0 cca720      ldd    #-22752            ; "     "
4FC3 3406        pshs   a, b
4FC5 cc0024      ldd    #36
4FC8 3406        pshs   a, b
4FCA bd3b63      jsr    lcd_text_at
4FCD 3264        leas   4, s
4FCF cc0024      ldd    #36
4FD2 3406        pshs   a, b
4FD4 bd42fd      jsr    read_float
4FD7 3262        leas   2, s
4FD9 b61107      lda    number_ok
4FDC bda567      jsr    not_byte
4FDF 8100        cmpa   #0
4FE1 1027000e    lbeq   $4ff3
4FE5 cc127c      ldd    #4732              ; pos_zr
4FE8 dd02        std    $02                ; temp_b
4FEA cc17e4      ldd    #6116              ; target_zr
4FED bd31a9      jsr    f_store
4FF0 7e5059      jmp    $5059
L4FF3:
4FF3 cc2dab      ldd    #11691             ; limit_low
4FF6 dd02        std    $02                ; temp_b
4FF8 cc17a4      ldd    #6052              ; float_value
4FFB bd317b      jsr    f_compare
4FFE 102c0012    lbge   $5014
5002 cc0050      ldd    #80
5005 3406        pshs   a, b
5007 cc0001      ldd    #1
500A 3406        pshs   a, b
500C bd3af1      jsr    lcd_goto
500F 3264        leas   4, s
5011 7e5059      jmp    $5059
L5014:
5014 cc2daf      ldd    #11695             ; limit_high
5017 dd02        std    $02                ; temp_b
5019 cc17a4      ldd    #6052              ; float_value
501C bd317b      jsr    f_compare
501F 102f0012    lble   $5035
5023 cc0051      ldd    #81
5026 3406        pshs   a, b
5028 cc0001      ldd    #1
502B 3406        pshs   a, b
502D bd3af1      jsr    lcd_goto
5030 3264        leas   4, s
5032 7e5059      jmp    $5059
L5035:
5035 cc0052      ldd    #82
5038 3406        pshs   a, b
503A cc0001      ldd    #1
503D 3406        pshs   a, b
503F bd3af1      jsr    lcd_goto
5042 3264        leas   4, s
5044 cc17a4      ldd    #6052              ; float_value
5047 dd02        std    $02                ; temp_b
5049 cc17e4      ldd    #6116              ; target_zr
504C bd31a9      jsr    f_store
504F 8601        lda    #1
5051 a764        sta    4, s
5053 7e5059      jmp    $5059
L5056:
5056 7e4ea5      jmp    $4ea5
L5059:
5059 a664        lda    4, s
505B 8100        cmpa   #0
505D 102700e8    lbeq   $5149
5061 bd6ee2      jsr    counts_to_position
5064 bd3c5b      jsr    lcd_clear
5067 fc11e2      ldd    axes_type
506A 10830001    cmpd   #1
506E 102f000b    lble   $507d
5072 cc1191      ldd    #4497              ; axis_wanted_z
5075 dd02        std    $02                ; temp_b
5077 8601        lda    #1
5079 a79f1002    sta    [temp_b]
L507D:
507D ec60        ldd    0, s
507F 1083004d    cmpd   #77
5083 10260062    lbne   $50e9
5087 cc1830      ldd    #6192              ; backlash_xy
508A dd02        std    $02                ; temp_b
508C cc17dc      ldd    #6108              ; target_x
508F bd3126      jsr    f_sub
5092 dd02        std    $02                ; temp_b
5094 cc17bc      ldd    #6076              ; move_x
5097 bd31a9      jsr    f_store
509A cc1830      ldd    #6192              ; backlash_xy
509D dd02        std    $02                ; temp_b
509F cc17e0      ldd    #6112              ; target_y
50A2 bd3126      jsr    f_sub
50A5 dd02        std    $02                ; temp_b
50A7 cc17c0      ldd    #6080              ; move_y
50AA bd31a9      jsr    f_store
50AD b61130      lda    third_axis_type
50B0 8102        cmpa   #2
50B2 10260016    lbne   $50cc
50B6 cc12e0      ldd    #4832              ; backlash_r
50B9 dd02        std    $02                ; temp_b
50BB cc17e4      ldd    #6116              ; target_zr
50BE bd3126      jsr    f_sub
50C1 dd02        std    $02                ; temp_b
50C3 cc17c4      ldd    #6084              ; move_zr
50C6 bd31a9      jsr    f_store
50C9 7e50df      jmp    $50df
L50CC:
50CC cc121c      ldd    #4636              ; backlash_z
50CF dd02        std    $02                ; temp_b
50D1 cc17e4      ldd    #6116              ; target_zr
50D4 bd3126      jsr    f_sub
50D7 dd02        std    $02                ; temp_b
50D9 cc17c4      ldd    #6084              ; move_zr
50DC bd31a9      jsr    f_store
L50DF:
50DF cc0001      ldd    #1
50E2 3406        pshs   a, b
50E4 bd7514      jsr    move_axes
50E7 3262        leas   2, s
L50E9:
50E9 cc17dc      ldd    #6108              ; target_x
50EC dd02        std    $02                ; temp_b
50EE cc17bc      ldd    #6076              ; move_x
50F1 bd31a9      jsr    f_store
50F4 cc17e0      ldd    #6112              ; target_y
50F7 dd02        std    $02                ; temp_b
50F9 cc17c0      ldd    #6080              ; move_y
50FC bd31a9      jsr    f_store
50FF cc17e4      ldd    #6116              ; target_zr
5102 dd02        std    $02                ; temp_b
5104 cc17c4      ldd    #6084              ; move_zr
5107 bd31a9      jsr    f_store
510A ec60        ldd    0, s
510C 1083004d    cmpd   #77
5110 10260016    lbne   $512a
5114 b61103      lda    abort_flag
5117 bda567      jsr    not_byte
511A 8100        cmpa   #0
511C 1027000a    lbeq   $512a
5120 cc0002      ldd    #2
5123 3406        pshs   a, b
5125 bd7514      jsr    move_axes
5128 3262        leas   2, s
L512A:
512A ec60        ldd    0, s
512C 1083004d    cmpd   #77
5130 1027000a    lbeq   $513e
5134 cc0002      ldd    #2
5137 3406        pshs   a, b
5139 bd7514      jsr    move_axes
513C 3262        leas   2, s
L513E:
513E cc1191      ldd    #4497              ; axis_wanted_z
5141 dd02        std    $02                ; temp_b
5143 8600        lda    #0
5145 a79f1002    sta    [temp_b]
L5149:
5149 bd3c5b      jsr    lcd_clear
514C bd6cc9      jsr    empty_routine
514F 7e5155      jmp    $5155
L5152:
5152 7e4e41      jmp    $4e41
L5155:
5155 3269        leas   9, s
5157 39          rts

; ---- cmd_k_goto_xyr (5158)  from 4C27
5158 3277        leas   -9, s
515A bd6ee2      jsr    counts_to_position
515D 8600        lda    #0
515F b71100      sta    command
L5162:
5162 7e5168      jmp    $5168
L5165:
5165 7e5162      jmp    $5162
L5168:
5168 8600        lda    #0
516A b71178      sta    never_read_1178
516D bd3c5b      jsr    lcd_clear
5170 8600        lda    #0
5172 a764        sta    4, s
5174 cc125c      ldd    #4700              ; pos_x
5177 dd02        std    $02                ; temp_b
5179 cc17dc      ldd    #6108              ; target_x
517C bd31a9      jsr    f_store
517F cc126c      ldd    #4716              ; pos_y
5182 dd02        std    $02                ; temp_b
5184 cc17e0      ldd    #6112              ; target_y
5187 bd31a9      jsr    f_store
518A cc127c      ldd    #4732              ; pos_zr
518D dd02        std    $02                ; temp_b
518F cc17e4      ldd    #6116              ; target_zr
5192 bd31a9      jsr    f_store
5195 cca726      ldd    #-22746            ; "GoTo  X    Y "
5198 3406        pshs   a, b
519A bd3c76      jsr    lcd_line1
519D 3262        leas   2, s
519F bd414e      jsr    wait_key
51A2 b61100      lda    command
51A5 1f89        tfr    a, b
51A7 1d          sex
51A8 ed60        std    0, s
51AA 10830031    cmpd   #49
51AE 10260005    lbne   $51b7
51B2 cc004d      ldd    #77
51B5 ed60        std    0, s
L51B7:
51B7 ec60        ldd    0, s
51B9 10830034    cmpd   #52
51BD 10260005    lbne   $51c6
51C1 cc0052      ldd    #82
51C4 ed60        std    0, s
L51C6:
51C6 7e51cc      jmp    $51cc
L51C9:
51C9 7e51c6      jmp    $51c6
L51CC:
51CC ec60        ldd    0, s
51CE 1083004d    cmpd   #77
51D2 1026004b    lbne   $5221
51D6 cc0017      ldd    #23
51D9 3406        pshs   a, b
51DB bd42fd      jsr    read_float
51DE 3262        leas   2, s
51E0 b61107      lda    number_ok
51E3 bda567      jsr    not_byte
51E6 8100        cmpa   #0
51E8 10270003    lbeq   $51ef
51EC 7e5357      jmp    $5357
L51EF:
51EF cc1230      ldd    #4656              ; max_x
51F2 bd3165      jsr    f_neg
51F5 dd02        std    $02                ; temp_b
51F7 cc17a4      ldd    #6052              ; float_value
51FA bd317b      jsr    f_compare
51FD 102c0003    lbge   $5204
5201 7e5357      jmp    $5357
L5204:
5204 cc1230      ldd    #4656              ; max_x
5207 dd02        std    $02                ; temp_b
5209 cc17a4      ldd    #6052              ; float_value
520C bd317b      jsr    f_compare
520F 102f0003    lble   $5216
5213 7e5357      jmp    $5357
L5216:
5216 cc17a4      ldd    #6052              ; float_value
5219 dd02        std    $02                ; temp_b
521B cc17dc      ldd    #6108              ; target_x
521E bd31a9      jsr    f_store
L5221:
5221 ec60        ldd    0, s
5223 1083004d    cmpd   #77
5227 1026004b    lbne   $5276
522B cc001e      ldd    #30
522E 3406        pshs   a, b
5230 bd42fd      jsr    read_float
5233 3262        leas   2, s
5235 b61107      lda    number_ok
5238 bda567      jsr    not_byte
523B 8100        cmpa   #0
523D 10270003    lbeq   $5244
5241 7e5357      jmp    $5357
L5244:
5244 cc1238      ldd    #4664              ; max_y
5247 bd3165      jsr    f_neg
524A dd02        std    $02                ; temp_b
524C cc17a4      ldd    #6052              ; float_value
524F bd317b      jsr    f_compare
5252 102c0003    lbge   $5259
5256 7e5357      jmp    $5357
L5259:
5259 cc1238      ldd    #4664              ; max_y
525C dd02        std    $02                ; temp_b
525E cc17a4      ldd    #6052              ; float_value
5261 bd317b      jsr    f_compare
5264 102f0003    lble   $526b
5268 7e5357      jmp    $5357
L526B:
526B cc17a4      ldd    #6052              ; float_value
526E dd02        std    $02                ; temp_b
5270 cc17e0      ldd    #6112              ; target_y
5273 bd31a9      jsr    f_store
L5276:
5276 ec60        ldd    0, s
5278 1083004d    cmpd   #77
527C 1027000a    lbeq   $528a
5280 ec60        ldd    0, s
5282 10830052    cmpd   #82
5286 10260026    lbne   $52b0
L528A:
528A fc11e2      ldd    axes_type
528D 10830003    cmpd   #3
5291 1026001b    lbne   $52b0
5295 cc0052      ldd    #82
5298 ed62        std    2, s
529A cc1244      ldd    #4676              ; min_r
529D dd02        std    $02                ; temp_b
529F cc2dab      ldd    #11691             ; limit_low
52A2 bd31a9      jsr    f_store
52A5 cc1248      ldd    #4680              ; max_r
52A8 dd02        std    $02                ; temp_b
52AA cc2daf      ldd    #11695             ; limit_high
52AD bd31a9      jsr    f_store
L52B0:
52B0 ec62        ldd    2, s
52B2 3406        pshs   a, b
52B4 cc0011      ldd    #17
52B7 3406        pshs   a, b
52B9 bd3af1      jsr    lcd_goto
52BC 3264        leas   4, s
52BE cca734      ldd    #-22732            ; "     "
52C1 3406        pshs   a, b
52C3 cc0024      ldd    #36
52C6 3406        pshs   a, b
52C8 bd3b63      jsr    lcd_text_at
52CB 3264        leas   4, s
52CD cc0024      ldd    #36
52D0 3406        pshs   a, b
52D2 bd42fd      jsr    read_float
52D5 3262        leas   2, s
52D7 b61107      lda    number_ok
52DA bda567      jsr    not_byte
52DD 8100        cmpa   #0
52DF 1027000e    lbeq   $52f1
52E3 cc127c      ldd    #4732              ; pos_zr
52E6 dd02        std    $02                ; temp_b
52E8 cc17e4      ldd    #6116              ; target_zr
52EB bd31a9      jsr    f_store
52EE 7e5357      jmp    $5357
L52F1:
52F1 cc2dab      ldd    #11691             ; limit_low
52F4 dd02        std    $02                ; temp_b
52F6 cc17a4      ldd    #6052              ; float_value
52F9 bd317b      jsr    f_compare
52FC 102c0012    lbge   $5312
5300 cc0050      ldd    #80
5303 3406        pshs   a, b
5305 cc0001      ldd    #1
5308 3406        pshs   a, b
530A bd3af1      jsr    lcd_goto
530D 3264        leas   4, s
530F 7e5357      jmp    $5357
L5312:
5312 cc2daf      ldd    #11695             ; limit_high
5315 dd02        std    $02                ; temp_b
5317 cc17a4      ldd    #6052              ; float_value
531A bd317b      jsr    f_compare
531D 102f0012    lble   $5333
5321 cc0051      ldd    #81
5324 3406        pshs   a, b
5326 cc0001      ldd    #1
5329 3406        pshs   a, b
532B bd3af1      jsr    lcd_goto
532E 3264        leas   4, s
5330 7e5357      jmp    $5357
L5333:
5333 cc0052      ldd    #82
5336 3406        pshs   a, b
5338 cc0001      ldd    #1
533B 3406        pshs   a, b
533D bd3af1      jsr    lcd_goto
5340 3264        leas   4, s
5342 cc17a4      ldd    #6052              ; float_value
5345 dd02        std    $02                ; temp_b
5347 cc17e4      ldd    #6116              ; target_zr
534A bd31a9      jsr    f_store
534D 8601        lda    #1
534F a764        sta    4, s
5351 7e5357      jmp    $5357
L5354:
5354 7e51c9      jmp    $51c9
L5357:
5357 a664        lda    4, s
5359 8100        cmpa   #0
535B 102700e8    lbeq   $5447
535F bd6ee2      jsr    counts_to_position
5362 bd3c5b      jsr    lcd_clear
5365 fc11e2      ldd    axes_type
5368 10830001    cmpd   #1
536C 102f000b    lble   $537b
5370 cc1192      ldd    #4498              ; axis_wanted_r
5373 dd02        std    $02                ; temp_b
5375 8601        lda    #1
5377 a79f1002    sta    [temp_b]
L537B:
537B ec60        ldd    0, s
537D 1083004d    cmpd   #77
5381 10260062    lbne   $53e7
5385 cc1830      ldd    #6192              ; backlash_xy
5388 dd02        std    $02                ; temp_b
538A cc17dc      ldd    #6108              ; target_x
538D bd3126      jsr    f_sub
5390 dd02        std    $02                ; temp_b
5392 cc17bc      ldd    #6076              ; move_x
5395 bd31a9      jsr    f_store
5398 cc1830      ldd    #6192              ; backlash_xy
539B dd02        std    $02                ; temp_b
539D cc17e0      ldd    #6112              ; target_y
53A0 bd3126      jsr    f_sub
53A3 dd02        std    $02                ; temp_b
53A5 cc17c0      ldd    #6080              ; move_y
53A8 bd31a9      jsr    f_store
53AB b61130      lda    third_axis_type
53AE 8102        cmpa   #2
53B0 10260016    lbne   $53ca
53B4 cc12e0      ldd    #4832              ; backlash_r
53B7 dd02        std    $02                ; temp_b
53B9 cc17e4      ldd    #6116              ; target_zr
53BC bd3126      jsr    f_sub
53BF dd02        std    $02                ; temp_b
53C1 cc17c4      ldd    #6084              ; move_zr
53C4 bd31a9      jsr    f_store
53C7 7e53dd      jmp    $53dd
L53CA:
53CA cc121c      ldd    #4636              ; backlash_z
53CD dd02        std    $02                ; temp_b
53CF cc17e4      ldd    #6116              ; target_zr
53D2 bd3126      jsr    f_sub
53D5 dd02        std    $02                ; temp_b
53D7 cc17c4      ldd    #6084              ; move_zr
53DA bd31a9      jsr    f_store
L53DD:
53DD cc0001      ldd    #1
53E0 3406        pshs   a, b
53E2 bd7514      jsr    move_axes
53E5 3262        leas   2, s
L53E7:
53E7 cc17dc      ldd    #6108              ; target_x
53EA dd02        std    $02                ; temp_b
53EC cc17bc      ldd    #6076              ; move_x
53EF bd31a9      jsr    f_store
53F2 cc17e0      ldd    #6112              ; target_y
53F5 dd02        std    $02                ; temp_b
53F7 cc17c0      ldd    #6080              ; move_y
53FA bd31a9      jsr    f_store
53FD cc17e4      ldd    #6116              ; target_zr
5400 dd02        std    $02                ; temp_b
5402 cc17c4      ldd    #6084              ; move_zr
5405 bd31a9      jsr    f_store
5408 ec60        ldd    0, s
540A 1083004d    cmpd   #77
540E 10260016    lbne   $5428
5412 b61103      lda    abort_flag
5415 bda567      jsr    not_byte
5418 8100        cmpa   #0
541A 1027000a    lbeq   $5428
541E cc0002      ldd    #2
5421 3406        pshs   a, b
5423 bd7514      jsr    move_axes
5426 3262        leas   2, s
L5428:
5428 ec60        ldd    0, s
542A 1083004d    cmpd   #77
542E 1027000a    lbeq   $543c
5432 cc0002      ldd    #2
5435 3406        pshs   a, b
5437 bd7514      jsr    move_axes
543A 3262        leas   2, s
L543C:
543C cc1192      ldd    #4498              ; axis_wanted_r
543F dd02        std    $02                ; temp_b
5441 8600        lda    #0
5443 a79f1002    sta    [temp_b]
L5447:
5447 bd3c5b      jsr    lcd_clear
544A bd6cc9      jsr    empty_routine
544D 7e5453      jmp    $5453
L5450:
5450 7e5165      jmp    $5165
L5453:
5453 3269        leas   9, s
5455 39          rts

; ---- cmd_O_set_xy (5456)  from 9F82
5456 327b        leas   -5, s
5458 8600        lda    #0
545A a760        sta    0, s
545C bd3c5b      jsr    lcd_clear
545F b61130      lda    third_axis_type
5462 8103        cmpa   #3
5464 10260005    lbne   $546d
5468 8600        lda    #0
546A b7117e      sta    shown_axis
L546D:
546D cc125c      ldd    #4700              ; pos_x
5470 dd02        std    $02                ; temp_b
5472 cc17dc      ldd    #6108              ; target_x
5475 bd31a9      jsr    f_store
5478 cc126c      ldd    #4716              ; pos_y
547B dd02        std    $02                ; temp_b
547D cc17e0      ldd    #6112              ; target_y
5480 bd31a9      jsr    f_store
5483 cca73a      ldd    #-22726            ; "Enter new XY"
5486 3406        pshs   a, b
5488 bd3c76      jsr    lcd_line1
548B 3262        leas   2, s
L548D:
548D 7e5493      jmp    $5493
L5490:
5490 7e548d      jmp    $548d
L5493:
5493 cc0017      ldd    #23
5496 3406        pshs   a, b
5498 bd42fd      jsr    read_float
549B 3262        leas   2, s
549D b61107      lda    number_ok
54A0 bda567      jsr    not_byte
54A3 8100        cmpa   #0
54A5 10270003    lbeq   $54ac
54A9 7e554b      jmp    $554b
L54AC:
54AC cc2dc5      ldd    #11717             ; keep_value_999
54AF dd02        std    $02                ; temp_b
54B1 cc17a4      ldd    #6052              ; float_value
54B4 bd317b      jsr    f_compare
54B7 1027002f    lbeq   $54ea
54BB cc122c      ldd    #4652              ; set_min_x
54BE dd02        std    $02                ; temp_b
54C0 cc17a4      ldd    #6052              ; float_value
54C3 bd317b      jsr    f_compare
54C6 102c0003    lbge   $54cd
54CA 7e554b      jmp    $554b
L54CD:
54CD cc1230      ldd    #4656              ; max_x
54D0 dd02        std    $02                ; temp_b
54D2 cc17a4      ldd    #6052              ; float_value
54D5 bd317b      jsr    f_compare
54D8 102f0003    lble   $54df
54DC 7e554b      jmp    $554b
L54DF:
54DF cc17a4      ldd    #6052              ; float_value
54E2 dd02        std    $02                ; temp_b
54E4 cc17dc      ldd    #6108              ; target_x
54E7 bd31a9      jsr    f_store
L54EA:
54EA cc001e      ldd    #30
54ED 3406        pshs   a, b
54EF bd42fd      jsr    read_float
54F2 3262        leas   2, s
54F4 b61107      lda    number_ok
54F7 bda567      jsr    not_byte
54FA 8100        cmpa   #0
54FC 10270003    lbeq   $5503
5500 7e554b      jmp    $554b
L5503:
5503 cc2dc5      ldd    #11717             ; keep_value_999
5506 dd02        std    $02                ; temp_b
5508 cc17a4      ldd    #6052              ; float_value
550B bd317b      jsr    f_compare
550E 1027002f    lbeq   $5541
5512 cc1234      ldd    #4660              ; set_min_y
5515 dd02        std    $02                ; temp_b
5517 cc17a4      ldd    #6052              ; float_value
551A bd317b      jsr    f_compare
551D 102c0003    lbge   $5524
5521 7e554b      jmp    $554b
L5524:
5524 cc1238      ldd    #4664              ; max_y
5527 dd02        std    $02                ; temp_b
5529 cc17a4      ldd    #6052              ; float_value
552C bd317b      jsr    f_compare
552F 102f0003    lble   $5536
5533 7e554b      jmp    $554b
L5536:
5536 cc17a4      ldd    #6052              ; float_value
5539 dd02        std    $02                ; temp_b
553B cc17e0      ldd    #6112              ; target_y
553E bd31a9      jsr    f_store
L5541:
5541 8601        lda    #1
5543 a760        sta    0, s
5545 7e554b      jmp    $554b
L5548:
5548 7e5490      jmp    $5490
L554B:
554B a660        lda    0, s
554D 8100        cmpa   #0
554F 10270057    lbeq   $55aa
5553 bd6ee2      jsr    counts_to_position
5556 cc125c      ldd    #4700              ; pos_x
5559 dd02        std    $02                ; temp_b
555B cc183c      ldd    #6204              ; offset_x
555E bd3115      jsr    f_add
5561 dd02        std    $02                ; temp_b
5563 1f40        tfr    s, d
5565 c30001      addd   #1
5568 bd31a9      jsr    f_store
556B cc17dc      ldd    #6108              ; target_x
556E dd02        std    $02                ; temp_b
5570 1f40        tfr    s, d
5572 c30001      addd   #1
5575 bd3126      jsr    f_sub
5578 dd02        std    $02                ; temp_b
557A cc183c      ldd    #6204              ; offset_x
557D bd31a9      jsr    f_store
5580 cc126c      ldd    #4716              ; pos_y
5583 dd02        std    $02                ; temp_b
5585 cc1840      ldd    #6208              ; offset_y
5588 bd3115      jsr    f_add
558B dd02        std    $02                ; temp_b
558D 1f40        tfr    s, d
558F c30001      addd   #1
5592 bd31a9      jsr    f_store
5595 cc17e0      ldd    #6112              ; target_y
5598 dd02        std    $02                ; temp_b
559A 1f40        tfr    s, d
559C c30001      addd   #1
559F bd3126      jsr    f_sub
55A2 dd02        std    $02                ; temp_b
55A4 cc1840      ldd    #6208              ; offset_y
55A7 bd31a9      jsr    f_store
L55AA:
55AA bd6cce      jsr    lcd_clear_all
55AD 3265        leas   5, s
55AF 39          rts

; ---- cmd_e_set_z (55B0)  from 9F97
55B0 3279        leas   -7, s
55B2 8600        lda    #0
55B4 a762        sta    2, s
55B6 cc0020      ldd    #32
55B9 ed60        std    0, s
55BB bd3c5b      jsr    lcd_clear
55BE cc127c      ldd    #4732              ; pos_zr
55C1 dd02        std    $02                ; temp_b
55C3 cc17e4      ldd    #6116              ; target_zr
55C6 bd31a9      jsr    f_store
55C9 cca747      ldd    #-22713            ; "  Enter new :"
55CC 3406        pshs   a, b
55CE bd3c76      jsr    lcd_line1
55D1 3262        leas   2, s
L55D3:
55D3 7e55d9      jmp    $55d9
L55D6:
55D6 7e55d3      jmp    $55d3
L55D9:
55D9 cc005a      ldd    #90
55DC ed60        std    0, s
55DE cc123c      ldd    #4668              ; min_z
55E1 dd02        std    $02                ; temp_b
55E3 cc2dab      ldd    #11691             ; limit_low
55E6 bd31a9      jsr    f_store
55E9 cc1240      ldd    #4672              ; max_z
55EC dd02        std    $02                ; temp_b
55EE cc2daf      ldd    #11695             ; limit_high
55F1 bd31a9      jsr    f_store
55F4 ec60        ldd    0, s
55F6 3406        pshs   a, b
55F8 cc0011      ldd    #17
55FB 3406        pshs   a, b
55FD bd3af1      jsr    lcd_goto
5600 3264        leas   4, s
5602 cc0024      ldd    #36
5605 3406        pshs   a, b
5607 bd42fd      jsr    read_float
560A 3262        leas   2, s
560C cc2dc5      ldd    #11717             ; keep_value_999
560F dd02        std    $02                ; temp_b
5611 cc17a4      ldd    #6052              ; float_value
5614 bd317b      jsr    f_compare
5617 10270038    lbeq   $5653
561B cc2dab      ldd    #11691             ; limit_low
561E dd02        std    $02                ; temp_b
5620 cc17a4      ldd    #6052              ; float_value
5623 bd317b      jsr    f_compare
5626 102c0003    lbge   $562d
562A 7e565d      jmp    $565d
L562D:
562D cc2daf      ldd    #11695             ; limit_high
5630 dd02        std    $02                ; temp_b
5632 cc17a4      ldd    #6052              ; float_value
5635 bd317b      jsr    f_compare
5638 102f0003    lble   $563f
563C 7e565d      jmp    $565d
L563F:
563F b61107      lda    number_ok
5642 8100        cmpa   #0
5644 1027000b    lbeq   $5653
5648 cc17a4      ldd    #6052              ; float_value
564B dd02        std    $02                ; temp_b
564D cc17e4      ldd    #6116              ; target_zr
5650 bd31a9      jsr    f_store
L5653:
5653 8601        lda    #1
5655 a762        sta    2, s
5657 7e565d      jmp    $565d
L565A:
565A 7e55d6      jmp    $55d6
L565D:
565D a662        lda    2, s
565F 8100        cmpa   #0
5661 1027002d    lbeq   $5692
5665 bd6ee2      jsr    counts_to_position
5668 cc127c      ldd    #4732              ; pos_zr
566B dd02        std    $02                ; temp_b
566D cc1844      ldd    #6212              ; offset_zr
5670 bd3115      jsr    f_add
5673 dd02        std    $02                ; temp_b
5675 1f40        tfr    s, d
5677 c30003      addd   #3
567A bd31a9      jsr    f_store
567D cc17e4      ldd    #6116              ; target_zr
5680 dd02        std    $02                ; temp_b
5682 1f40        tfr    s, d
5684 c30003      addd   #3
5687 bd3126      jsr    f_sub
568A dd02        std    $02                ; temp_b
568C cc1844      ldd    #6212              ; offset_zr
568F bd31a9      jsr    f_store
L5692:
5692 bd6cce      jsr    lcd_clear_all
5695 3267        leas   7, s
5697 39          rts

; ---- cmd_m_set_r (5698)  from 9F9D
5698 3279        leas   -7, s
569A 8600        lda    #0
569C a762        sta    2, s
569E cc0020      ldd    #32
56A1 ed60        std    0, s
56A3 bd3c5b      jsr    lcd_clear
56A6 cc127c      ldd    #4732              ; pos_zr
56A9 dd02        std    $02                ; temp_b
56AB cc17e4      ldd    #6116              ; target_zr
56AE bd31a9      jsr    f_store
56B1 cca755      ldd    #-22699            ; "  Enter new :"
56B4 3406        pshs   a, b
56B6 bd3c76      jsr    lcd_line1
56B9 3262        leas   2, s
L56BB:
56BB 7e56c1      jmp    $56c1
L56BE:
56BE 7e56bb      jmp    $56bb
L56C1:
56C1 cc0052      ldd    #82
56C4 ed60        std    0, s
56C6 cc1244      ldd    #4676              ; min_r
56C9 dd02        std    $02                ; temp_b
56CB cc2dab      ldd    #11691             ; limit_low
56CE bd31a9      jsr    f_store
56D1 cc1248      ldd    #4680              ; max_r
56D4 dd02        std    $02                ; temp_b
56D6 cc2daf      ldd    #11695             ; limit_high
56D9 bd31a9      jsr    f_store
56DC ec60        ldd    0, s
56DE 3406        pshs   a, b
56E0 cc0011      ldd    #17
56E3 3406        pshs   a, b
56E5 bd3af1      jsr    lcd_goto
56E8 3264        leas   4, s
56EA cc0024      ldd    #36
56ED 3406        pshs   a, b
56EF bd42fd      jsr    read_float
56F2 3262        leas   2, s
56F4 cc2dc5      ldd    #11717             ; keep_value_999
56F7 dd02        std    $02                ; temp_b
56F9 cc17a4      ldd    #6052              ; float_value
56FC bd317b      jsr    f_compare
56FF 10270038    lbeq   $573b
5703 cc2dab      ldd    #11691             ; limit_low
5706 dd02        std    $02                ; temp_b
5708 cc17a4      ldd    #6052              ; float_value
570B bd317b      jsr    f_compare
570E 102c0003    lbge   $5715
5712 7e5745      jmp    $5745
L5715:
5715 cc2daf      ldd    #11695             ; limit_high
5718 dd02        std    $02                ; temp_b
571A cc17a4      ldd    #6052              ; float_value
571D bd317b      jsr    f_compare
5720 102f0003    lble   $5727
5724 7e5745      jmp    $5745
L5727:
5727 b61107      lda    number_ok
572A 8100        cmpa   #0
572C 1027000b    lbeq   $573b
5730 cc17a4      ldd    #6052              ; float_value
5733 dd02        std    $02                ; temp_b
5735 cc17e4      ldd    #6116              ; target_zr
5738 bd31a9      jsr    f_store
L573B:
573B 8601        lda    #1
573D a762        sta    2, s
573F 7e5745      jmp    $5745
L5742:
5742 7e56be      jmp    $56be
L5745:
5745 a662        lda    2, s
5747 8100        cmpa   #0
5749 1027002d    lbeq   $577a
574D bd6ee2      jsr    counts_to_position
5750 cc127c      ldd    #4732              ; pos_zr
5753 dd02        std    $02                ; temp_b
5755 cc1844      ldd    #6212              ; offset_zr
5758 bd3115      jsr    f_add
575B dd02        std    $02                ; temp_b
575D 1f40        tfr    s, d
575F c30003      addd   #3
5762 bd31a9      jsr    f_store
5765 cc17e4      ldd    #6116              ; target_zr
5768 dd02        std    $02                ; temp_b
576A 1f40        tfr    s, d
576C c30003      addd   #3
576F bd3126      jsr    f_sub
5772 dd02        std    $02                ; temp_b
5774 cc1844      ldd    #6212              ; offset_zr
5777 bd31a9      jsr    f_store
L577A:
577A bd6cce      jsr    lcd_clear_all
577D 3267        leas   7, s
577F 39          rts

; ---- cmd_L_backlash_xy (5780)  from 9FC7
5780 327c        leas   -4, s
5782 bd6ee2      jsr    counts_to_position
5785 cc125c      ldd    #4700              ; pos_x
5788 dd02        std    $02                ; temp_b
578A cc17dc      ldd    #6108              ; target_x
578D bd31a9      jsr    f_store
5790 cc126c      ldd    #4716              ; pos_y
5793 dd02        std    $02                ; temp_b
5795 cc17e0      ldd    #6112              ; target_y
5798 bd31a9      jsr    f_store
579B cc1830      ldd    #6192              ; backlash_xy
579E dd02        std    $02                ; temp_b
57A0 cc125c      ldd    #4700              ; pos_x
57A3 bd3126      jsr    f_sub
57A6 dd02        std    $02                ; temp_b
57A8 cc17bc      ldd    #6076              ; move_x
57AB bd31a9      jsr    f_store
57AE cc1830      ldd    #6192              ; backlash_xy
57B1 dd02        std    $02                ; temp_b
57B3 cc126c      ldd    #4716              ; pos_y
57B6 bd3126      jsr    f_sub
57B9 dd02        std    $02                ; temp_b
57BB cc17c0      ldd    #6080              ; move_y
57BE bd31a9      jsr    f_store
57C1 cc0001      ldd    #1
57C4 3406        pshs   a, b
57C6 bd7514      jsr    move_axes
57C9 3262        leas   2, s
57CB cc17dc      ldd    #6108              ; target_x
57CE dd02        std    $02                ; temp_b
57D0 cc17bc      ldd    #6076              ; move_x
57D3 bd31a9      jsr    f_store
57D6 cc17e0      ldd    #6112              ; target_y
57D9 dd02        std    $02                ; temp_b
57DB cc17c0      ldd    #6080              ; move_y
57DE bd31a9      jsr    f_store
57E1 b61103      lda    abort_flag
57E4 bda567      jsr    not_byte
57E7 8100        cmpa   #0
57E9 1027000a    lbeq   $57f7
57ED cc0002      ldd    #2
57F0 3406        pshs   a, b
57F2 bd7514      jsr    move_axes
57F5 3262        leas   2, s
L57F7:
57F7 bd6cc9      jsr    empty_routine
57FA 3264        leas   4, s
57FC 39          rts

; ---- cmd_w_backlash_xyz (57FD)  from 9FD9
57FD 327c        leas   -4, s
57FF bd6ee2      jsr    counts_to_position
5802 fc11e2      ldd    axes_type
5805 10830001    cmpd   #1
5809 102f000b    lble   $5818
580D cc1191      ldd    #4497              ; axis_wanted_z
5810 dd02        std    $02                ; temp_b
5812 8601        lda    #1
5814 a79f1002    sta    [temp_b]
L5818:
5818 cc125c      ldd    #4700              ; pos_x
581B dd02        std    $02                ; temp_b
581D cc17dc      ldd    #6108              ; target_x
5820 bd31a9      jsr    f_store
5823 cc126c      ldd    #4716              ; pos_y
5826 dd02        std    $02                ; temp_b
5828 cc17e0      ldd    #6112              ; target_y
582B bd31a9      jsr    f_store
582E cc127c      ldd    #4732              ; pos_zr
5831 dd02        std    $02                ; temp_b
5833 cc17e4      ldd    #6116              ; target_zr
5836 bd31a9      jsr    f_store
5839 cc1830      ldd    #6192              ; backlash_xy
583C dd02        std    $02                ; temp_b
583E cc125c      ldd    #4700              ; pos_x
5841 bd3126      jsr    f_sub
5844 dd02        std    $02                ; temp_b
5846 cc17bc      ldd    #6076              ; move_x
5849 bd31a9      jsr    f_store
584C cc1830      ldd    #6192              ; backlash_xy
584F dd02        std    $02                ; temp_b
5851 cc126c      ldd    #4716              ; pos_y
5854 bd3126      jsr    f_sub
5857 dd02        std    $02                ; temp_b
5859 cc17c0      ldd    #6080              ; move_y
585C bd31a9      jsr    f_store
585F cc121c      ldd    #4636              ; backlash_z
5862 dd02        std    $02                ; temp_b
5864 cc127c      ldd    #4732              ; pos_zr
5867 bd3126      jsr    f_sub
586A dd02        std    $02                ; temp_b
586C cc17c4      ldd    #6084              ; move_zr
586F bd31a9      jsr    f_store
5872 cc0001      ldd    #1
5875 3406        pshs   a, b
5877 bd7514      jsr    move_axes
587A 3262        leas   2, s
587C cc17dc      ldd    #6108              ; target_x
587F dd02        std    $02                ; temp_b
5881 cc17bc      ldd    #6076              ; move_x
5884 bd31a9      jsr    f_store
5887 cc17e0      ldd    #6112              ; target_y
588A dd02        std    $02                ; temp_b
588C cc17c0      ldd    #6080              ; move_y
588F bd31a9      jsr    f_store
5892 cc17e4      ldd    #6116              ; target_zr
5895 dd02        std    $02                ; temp_b
5897 cc17c4      ldd    #6084              ; move_zr
589A bd31a9      jsr    f_store
589D b61103      lda    abort_flag
58A0 bda567      jsr    not_byte
58A3 8100        cmpa   #0
58A5 1027000a    lbeq   $58b3
58A9 cc0002      ldd    #2
58AC 3406        pshs   a, b
58AE bd7514      jsr    move_axes
58B1 3262        leas   2, s
L58B3:
58B3 bd6cc9      jsr    empty_routine
58B6 cc1191      ldd    #4497              ; axis_wanted_z
58B9 dd02        std    $02                ; temp_b
58BB 8600        lda    #0
58BD a79f1002    sta    [temp_b]
58C1 3264        leas   4, s
58C3 39          rts

; ---- cmd_v_backlash_xyr (58C4)  from 9FD3
58C4 327c        leas   -4, s
58C6 bd6ee2      jsr    counts_to_position
58C9 fc11e2      ldd    axes_type
58CC 10830001    cmpd   #1
58D0 102f000b    lble   $58df
58D4 cc1192      ldd    #4498              ; axis_wanted_r
58D7 dd02        std    $02                ; temp_b
58D9 8601        lda    #1
58DB a79f1002    sta    [temp_b]
L58DF:
58DF cc125c      ldd    #4700              ; pos_x
58E2 dd02        std    $02                ; temp_b
58E4 cc17dc      ldd    #6108              ; target_x
58E7 bd31a9      jsr    f_store
58EA cc126c      ldd    #4716              ; pos_y
58ED dd02        std    $02                ; temp_b
58EF cc17e0      ldd    #6112              ; target_y
58F2 bd31a9      jsr    f_store
58F5 cc127c      ldd    #4732              ; pos_zr
58F8 dd02        std    $02                ; temp_b
58FA cc17e4      ldd    #6116              ; target_zr
58FD bd31a9      jsr    f_store
5900 cc1830      ldd    #6192              ; backlash_xy
5903 dd02        std    $02                ; temp_b
5905 cc125c      ldd    #4700              ; pos_x
5908 bd3126      jsr    f_sub
590B dd02        std    $02                ; temp_b
590D cc17bc      ldd    #6076              ; move_x
5910 bd31a9      jsr    f_store
5913 cc1830      ldd    #6192              ; backlash_xy
5916 dd02        std    $02                ; temp_b
5918 cc126c      ldd    #4716              ; pos_y
591B bd3126      jsr    f_sub
591E dd02        std    $02                ; temp_b
5920 cc17c0      ldd    #6080              ; move_y
5923 bd31a9      jsr    f_store
5926 cc12e0      ldd    #4832              ; backlash_r
5929 dd02        std    $02                ; temp_b
592B cc127c      ldd    #4732              ; pos_zr
592E bd3126      jsr    f_sub
5931 dd02        std    $02                ; temp_b
5933 cc17c4      ldd    #6084              ; move_zr
5936 bd31a9      jsr    f_store
5939 cc17fc      ldd    #6140              ; f_zero
593C dd02        std    $02                ; temp_b
593E cc17c4      ldd    #6084              ; move_zr
5941 bd317b      jsr    f_compare
5944 102c0013    lbge   $595b
5948 cc1888      ldd    #6280              ; full_turn
594B dd02        std    $02                ; temp_b
594D cc17c4      ldd    #6084              ; move_zr
5950 bd3115      jsr    f_add
5953 dd02        std    $02                ; temp_b
5955 cc17c4      ldd    #6084              ; move_zr
5958 bd31a9      jsr    f_store
L595B:
595B cc0001      ldd    #1
595E 3406        pshs   a, b
5960 bd7514      jsr    move_axes
5963 3262        leas   2, s
5965 cc17dc      ldd    #6108              ; target_x
5968 dd02        std    $02                ; temp_b
596A cc17bc      ldd    #6076              ; move_x
596D bd31a9      jsr    f_store
5970 cc17e0      ldd    #6112              ; target_y
5973 dd02        std    $02                ; temp_b
5975 cc17c0      ldd    #6080              ; move_y
5978 bd31a9      jsr    f_store
597B cc17e4      ldd    #6116              ; target_zr
597E dd02        std    $02                ; temp_b
5980 cc17c4      ldd    #6084              ; move_zr
5983 bd31a9      jsr    f_store
5986 b61103      lda    abort_flag
5989 bda567      jsr    not_byte
598C 8100        cmpa   #0
598E 1027000a    lbeq   $599c
5992 cc0002      ldd    #2
5995 3406        pshs   a, b
5997 bd7514      jsr    move_axes
599A 3262        leas   2, s
L599C:
599C bd6cc9      jsr    empty_routine
599F cc1192      ldd    #4498              ; axis_wanted_r
59A2 dd02        std    $02                ; temp_b
59A4 8600        lda    #0
59A6 a79f1002    sta    [temp_b]
59AA 3264        leas   4, s
59AC 39          rts

; ---- cmd_x_backlash (59AD)  from 9FDF
59AD 327c        leas   -4, s
59AF bd6ee2      jsr    counts_to_position
59B2 cc125c      ldd    #4700              ; pos_x
59B5 dd02        std    $02                ; temp_b
59B7 cc17dc      ldd    #6108              ; target_x
59BA bd31a9      jsr    f_store
59BD cc126c      ldd    #4716              ; pos_y
59C0 dd02        std    $02                ; temp_b
59C2 cc17e0      ldd    #6112              ; target_y
59C5 bd31a9      jsr    f_store
59C8 cc1830      ldd    #6192              ; backlash_xy
59CB dd02        std    $02                ; temp_b
59CD cc125c      ldd    #4700              ; pos_x
59D0 bd3126      jsr    f_sub
59D3 dd02        std    $02                ; temp_b
59D5 cc17bc      ldd    #6076              ; move_x
59D8 bd31a9      jsr    f_store
59DB cc126c      ldd    #4716              ; pos_y
59DE dd02        std    $02                ; temp_b
59E0 cc17c0      ldd    #6080              ; move_y
59E3 bd31a9      jsr    f_store
59E6 cc0001      ldd    #1
59E9 3406        pshs   a, b
59EB bd7514      jsr    move_axes
59EE 3262        leas   2, s
59F0 cc17dc      ldd    #6108              ; target_x
59F3 dd02        std    $02                ; temp_b
59F5 cc17bc      ldd    #6076              ; move_x
59F8 bd31a9      jsr    f_store
59FB cc17e0      ldd    #6112              ; target_y
59FE dd02        std    $02                ; temp_b
5A00 cc17c0      ldd    #6080              ; move_y
5A03 bd31a9      jsr    f_store
5A06 b61103      lda    abort_flag
5A09 bda567      jsr    not_byte
5A0C 8100        cmpa   #0
5A0E 1027000a    lbeq   $5a1c
5A12 cc0002      ldd    #2
5A15 3406        pshs   a, b
5A17 bd7514      jsr    move_axes
5A1A 3262        leas   2, s
L5A1C:
5A1C bd6cc9      jsr    empty_routine
5A1F 3264        leas   4, s
5A21 39          rts

; ---- cmd_y_backlash (5A22)  from 9FE5
5A22 327c        leas   -4, s
5A24 bd6ee2      jsr    counts_to_position
5A27 cc125c      ldd    #4700              ; pos_x
5A2A dd02        std    $02                ; temp_b
5A2C cc17dc      ldd    #6108              ; target_x
5A2F bd31a9      jsr    f_store
5A32 cc126c      ldd    #4716              ; pos_y
5A35 dd02        std    $02                ; temp_b
5A37 cc17e0      ldd    #6112              ; target_y
5A3A bd31a9      jsr    f_store
5A3D cc125c      ldd    #4700              ; pos_x
5A40 dd02        std    $02                ; temp_b
5A42 cc17bc      ldd    #6076              ; move_x
5A45 bd31a9      jsr    f_store
5A48 cc1830      ldd    #6192              ; backlash_xy
5A4B dd02        std    $02                ; temp_b
5A4D cc126c      ldd    #4716              ; pos_y
5A50 bd3126      jsr    f_sub
5A53 dd02        std    $02                ; temp_b
5A55 cc17c0      ldd    #6080              ; move_y
5A58 bd31a9      jsr    f_store
5A5B cc0001      ldd    #1
5A5E 3406        pshs   a, b
5A60 bd7514      jsr    move_axes
5A63 3262        leas   2, s
5A65 cc17dc      ldd    #6108              ; target_x
5A68 dd02        std    $02                ; temp_b
5A6A cc17bc      ldd    #6076              ; move_x
5A6D bd31a9      jsr    f_store
5A70 cc17e0      ldd    #6112              ; target_y
5A73 dd02        std    $02                ; temp_b
5A75 cc17c0      ldd    #6080              ; move_y
5A78 bd31a9      jsr    f_store
5A7B b61103      lda    abort_flag
5A7E bda567      jsr    not_byte
5A81 8100        cmpa   #0
5A83 1027000a    lbeq   $5a91
5A87 cc0002      ldd    #2
5A8A 3406        pshs   a, b
5A8C bd7514      jsr    move_axes
5A8F 3262        leas   2, s
L5A91:
5A91 bd6cc9      jsr    empty_routine
5A94 3264        leas   4, s
5A96 39          rts

; ---- cmd_z_backlash (5A97)  from 9FEB
5A97 327c        leas   -4, s
5A99 bd6ee2      jsr    counts_to_position
5A9C fc11e2      ldd    axes_type
5A9F 10830001    cmpd   #1
5AA3 102f000b    lble   $5ab2
5AA7 cc1191      ldd    #4497              ; axis_wanted_z
5AAA dd02        std    $02                ; temp_b
5AAC 8601        lda    #1
5AAE a79f1002    sta    [temp_b]
L5AB2:
5AB2 cc125c      ldd    #4700              ; pos_x
5AB5 dd02        std    $02                ; temp_b
5AB7 cc17dc      ldd    #6108              ; target_x
5ABA bd31a9      jsr    f_store
5ABD cc126c      ldd    #4716              ; pos_y
5AC0 dd02        std    $02                ; temp_b
5AC2 cc17e0      ldd    #6112              ; target_y
5AC5 bd31a9      jsr    f_store
5AC8 cc127c      ldd    #4732              ; pos_zr
5ACB dd02        std    $02                ; temp_b
5ACD cc17e4      ldd    #6116              ; target_zr
5AD0 bd31a9      jsr    f_store
5AD3 cc125c      ldd    #4700              ; pos_x
5AD6 dd02        std    $02                ; temp_b
5AD8 cc17bc      ldd    #6076              ; move_x
5ADB bd31a9      jsr    f_store
5ADE cc126c      ldd    #4716              ; pos_y
5AE1 dd02        std    $02                ; temp_b
5AE3 cc17c0      ldd    #6080              ; move_y
5AE6 bd31a9      jsr    f_store
5AE9 cc121c      ldd    #4636              ; backlash_z
5AEC dd02        std    $02                ; temp_b
5AEE cc127c      ldd    #4732              ; pos_zr
5AF1 bd3126      jsr    f_sub
5AF4 dd02        std    $02                ; temp_b
5AF6 cc17c4      ldd    #6084              ; move_zr
5AF9 bd31a9      jsr    f_store
5AFC cc0001      ldd    #1
5AFF 3406        pshs   a, b
5B01 bd7514      jsr    move_axes
5B04 3262        leas   2, s
5B06 cc17dc      ldd    #6108              ; target_x
5B09 dd02        std    $02                ; temp_b
5B0B cc17bc      ldd    #6076              ; move_x
5B0E bd31a9      jsr    f_store
5B11 cc17e0      ldd    #6112              ; target_y
5B14 dd02        std    $02                ; temp_b
5B16 cc17c0      ldd    #6080              ; move_y
5B19 bd31a9      jsr    f_store
5B1C cc17e4      ldd    #6116              ; target_zr
5B1F dd02        std    $02                ; temp_b
5B21 cc17c4      ldd    #6084              ; move_zr
5B24 bd31a9      jsr    f_store
5B27 b61103      lda    abort_flag
5B2A bda567      jsr    not_byte
5B2D 8100        cmpa   #0
5B2F 1027000a    lbeq   $5b3d
5B33 cc0002      ldd    #2
5B36 3406        pshs   a, b
5B38 bd7514      jsr    move_axes
5B3B 3262        leas   2, s
L5B3D:
5B3D bd6cc9      jsr    empty_routine
5B40 cc1191      ldd    #4497              ; axis_wanted_z
5B43 dd02        std    $02                ; temp_b
5B45 8600        lda    #0
5B47 a79f1002    sta    [temp_b]
5B4B 3264        leas   4, s
5B4D 39          rts

; ---- cmd_r_backlash (5B4E)  from 9FCD
5B4E 327c        leas   -4, s
5B50 bd6ee2      jsr    counts_to_position
5B53 fc11e2      ldd    axes_type
5B56 10830001    cmpd   #1
5B5A 102f000b    lble   $5b69
5B5E cc1192      ldd    #4498              ; axis_wanted_r
5B61 dd02        std    $02                ; temp_b
5B63 8601        lda    #1
5B65 a79f1002    sta    [temp_b]
L5B69:
5B69 cc125c      ldd    #4700              ; pos_x
5B6C dd02        std    $02                ; temp_b
5B6E cc17dc      ldd    #6108              ; target_x
5B71 bd31a9      jsr    f_store
5B74 cc126c      ldd    #4716              ; pos_y
5B77 dd02        std    $02                ; temp_b
5B79 cc17e0      ldd    #6112              ; target_y
5B7C bd31a9      jsr    f_store
5B7F cc127c      ldd    #4732              ; pos_zr
5B82 dd02        std    $02                ; temp_b
5B84 cc17e4      ldd    #6116              ; target_zr
5B87 bd31a9      jsr    f_store
5B8A cc125c      ldd    #4700              ; pos_x
5B8D dd02        std    $02                ; temp_b
5B8F cc17bc      ldd    #6076              ; move_x
5B92 bd31a9      jsr    f_store
5B95 cc126c      ldd    #4716              ; pos_y
5B98 dd02        std    $02                ; temp_b
5B9A cc17c0      ldd    #6080              ; move_y
5B9D bd31a9      jsr    f_store
5BA0 cc12e0      ldd    #4832              ; backlash_r
5BA3 dd02        std    $02                ; temp_b
5BA5 cc127c      ldd    #4732              ; pos_zr
5BA8 bd3126      jsr    f_sub
5BAB dd02        std    $02                ; temp_b
5BAD cc17c4      ldd    #6084              ; move_zr
5BB0 bd31a9      jsr    f_store
5BB3 cc0001      ldd    #1
5BB6 3406        pshs   a, b
5BB8 bd7514      jsr    move_axes
5BBB 3262        leas   2, s
5BBD cc17dc      ldd    #6108              ; target_x
5BC0 dd02        std    $02                ; temp_b
5BC2 cc17bc      ldd    #6076              ; move_x
5BC5 bd31a9      jsr    f_store
5BC8 cc17e0      ldd    #6112              ; target_y
5BCB dd02        std    $02                ; temp_b
5BCD cc17c0      ldd    #6080              ; move_y
5BD0 bd31a9      jsr    f_store
5BD3 cc17e4      ldd    #6116              ; target_zr
5BD6 dd02        std    $02                ; temp_b
5BD8 cc17c4      ldd    #6084              ; move_zr
5BDB bd31a9      jsr    f_store
5BDE b61103      lda    abort_flag
5BE1 bda567      jsr    not_byte
5BE4 8100        cmpa   #0
5BE6 1027000a    lbeq   $5bf4
5BEA cc0002      ldd    #2
5BED 3406        pshs   a, b
5BEF bd7514      jsr    move_axes
5BF2 3262        leas   2, s
L5BF4:
5BF4 bd6cc9      jsr    empty_routine
5BF7 cc1192      ldd    #4498              ; axis_wanted_r
5BFA dd02        std    $02                ; temp_b
5BFC 8600        lda    #0
5BFE a79f1002    sta    [temp_b]
5C02 3264        leas   4, s
5C04 39          rts

; ---- menu_read_value (5C05)  from 5D34 5D4E 5D74 5D8C 5DC1 5DDB 5E08 5E22
5C05 327e        leas   -2, s
L5C07:
5C07 7e5c0d      jmp    $5c0d
L5C0A:
5C0A 7e5c07      jmp    $5c07
L5C0D:
5C0D bd3cb6      jsr    lcd_blank_line2
5C10 ec64        ldd    4, s
5C12 3406        pshs   a, b
5C14 bd3c8b      jsr    lcd_line2
5C17 3262        leas   2, s
5C19 ecf806      ldd    [6, s]
5C1C fd11a8      std    display_integer
5C1F cc0024      ldd    #36
5C22 3406        pshs   a, b
5C24 bd3efd      jsr    lcd_show_int5
5C27 3262        leas   2, s
5C29 cc0024      ldd    #36
5C2C 3406        pshs   a, b
5C2E bd42a3      jsr    read_integer
5C31 3262        leas   2, s
5C33 b61107      lda    number_ok
5C36 bda567      jsr    not_byte
5C39 8100        cmpa   #0
5C3B 10270003    lbeq   $5c42
5C3F 7e5c66      jmp    $5c66
L5C42:
5C42 b61107      lda    number_ok
5C45 8100        cmpa   #0
5C47 10270018    lbeq   $5c63
5C4B fc11aa      ldd    int_value
5C4E 10a368      cmpd   8, s
5C51 102e000e    lbgt   $5c63
5C55 ec66        ldd    6, s
5C57 dd02        std    $02                ; temp_b
5C59 fc11aa      ldd    int_value
5C5C ed9f1002    std    [temp_b]
5C60 7e5c66      jmp    $5c66
L5C63:
5C63 7e5c0a      jmp    $5c0a
L5C66:
5C66 bd3cb6      jsr    lcd_blank_line2
5C69 3262        leas   2, s
5C6B 39          rts

; ---- menu1_axes (5C6C)  from 66D7
5C6C 327f        leas   -1, s
5C6E bd3c5b      jsr    lcd_clear
5C71 cc001e      ldd    #30
5C74 3406        pshs   a, b
5C76 cc0001      ldd    #1
5C79 3406        pshs   a, b
5C7B bd3af1      jsr    lcd_goto
5C7E 3264        leas   4, s
5C80 cc001d      ldd    #29
5C83 3406        pshs   a, b
5C85 cc0014      ldd    #20
5C88 3406        pshs   a, b
5C8A bd3af1      jsr    lcd_goto
5C8D 3264        leas   4, s
5C8F cca763      ldd    #-22685            ; "Set drive axes"
5C92 3406        pshs   a, b
5C94 cc0003      ldd    #3
5C97 3406        pshs   a, b
5C99 bd3b63      jsr    lcd_text_at
5C9C 3264        leas   4, s
5C9E cca772      ldd    #-22670            ; "XY<1> XYZ<2> XYR<3>"
5CA1 3406        pshs   a, b
5CA3 bd3ccc      jsr    lcd_menu
5CA6 3262        leas   2, s
5CA8 fc11e2      ldd    axes_type
5CAB 10830001    cmpd   #1
5CAF 102d000b    lblt   $5cbe
5CB3 fc11e2      ldd    axes_type
5CB6 10830003    cmpd   #3
5CBA 102f0006    lble   $5cc4
L5CBE:
5CBE cc0001      ldd    #1
5CC1 fd11e2      std    axes_type
L5CC4:
5CC4 b61100      lda    command
5CC7 8131        cmpa   #49
5CC9 102d001c    lblt   $5ce9
5CCD b61100      lda    command
5CD0 8133        cmpa   #51
5CD2 102e0013    lbgt   $5ce9
5CD6 b61100      lda    command
5CD9 8031        suba   #49
5CDB b71130      sta    third_axis_type
5CDE b61100      lda    command
5CE1 8030        suba   #48
5CE3 1f89        tfr    a, b
5CE5 1d          sex
5CE6 fd11e2      std    axes_type
L5CE9:
5CE9 fc11e2      ldd    axes_type
5CEC 10830001    cmpd   #1
5CF0 1026000f    lbne   $5d03
5CF4 cc0003      ldd    #3
5CF7 fd2dc9      std    column_shift_x
5CFA cc0004      ldd    #4
5CFD fd2dcb      std    column_shift_y
5D00 7e5d0f      jmp    $5d0f
L5D03:
5D03 cc0000      ldd    #0
5D06 fd2dcb      std    column_shift_y
5D09 fc2dcb      ldd    column_shift_y
5D0C fd2dc9      std    column_shift_x
L5D0F:
5D0F 3261        leas   1, s
5D11 39          rts

; ---- menu2_xy_speed (5D12)  from 66DD
5D12 327e        leas   -2, s
5D14 bd3c5b      jsr    lcd_clear
5D17 cca786      ldd    #-22650            ; "XY Speed"
5D1A 3406        pshs   a, b
5D1C bd3c76      jsr    lcd_line1
5D1F 3262        leas   2, s
5D21 cc11e8      ldd    #4584              ; speed_max_x
5D24 ed60        std    0, s
5D26 cc00ff      ldd    #255
5D29 3406        pshs   a, b
5D2B ec62        ldd    2, s
5D2D 3406        pshs   a, b
5D2F cca78f      ldd    #-22641            ; "Speed max"
5D32 3406        pshs   a, b
5D34 bd5c05      jsr    menu_read_value
5D37 3266        leas   6, s
5D39 cc11ec      ldd    #4588              ; ramp_up_x
5D3C ed60        std    0, s
5D3E 8632        lda    #50
5D40 1f89        tfr    a, b
5D42 1d          sex
5D43 3406        pshs   a, b
5D45 ec62        ldd    2, s
5D47 3406        pshs   a, b
5D49 cca799      ldd    #-22631            ; "Ramp-up  "
5D4C 3406        pshs   a, b
5D4E bd5c05      jsr    menu_read_value
5D51 3266        leas   6, s
5D53 fc11e8      ldd    speed_max_x
5D56 fd11f0      std    speed_max_y
5D59 fc11ec      ldd    ramp_up_x
5D5C fd1202      std    ramp_up_y
5D5F cc11e6      ldd    #4582              ; speed_min
5D62 ed60        std    0, s
5D64 8632        lda    #50
5D66 1f89        tfr    a, b
5D68 1d          sex
5D69 3406        pshs   a, b
5D6B ec62        ldd    2, s
5D6D 3406        pshs   a, b
5D6F cca7a3      ldd    #-22621            ; "Speed min"
5D72 3406        pshs   a, b
5D74 bd5c05      jsr    menu_read_value
5D77 3266        leas   6, s
5D79 cc11ea      ldd    #4586              ; slow_down_slope
5D7C ed60        std    0, s
5D7E cc03e8      ldd    #1000
5D81 3406        pshs   a, b
5D83 ec62        ldd    2, s
5D85 3406        pshs   a, b
5D87 cca7ad      ldd    #-22611            ; "Ramp down "
5D8A 3406        pshs   a, b
5D8C bd5c05      jsr    menu_read_value
5D8F 3266        leas   6, s
5D91 3262        leas   2, s
5D93 39          rts

; ---- menu7_zr_speed (5D94)  from 66FB
5D94 327e        leas   -2, s
5D96 bd3c5b      jsr    lcd_clear
5D99 fc11e2      ldd    axes_type
5D9C 10830002    cmpd   #2
5DA0 1026003c    lbne   $5de0
5DA4 cca7b8      ldd    #-22600            ; "Z drive speed"
5DA7 3406        pshs   a, b
5DA9 bd3c76      jsr    lcd_line1
5DAC 3262        leas   2, s
5DAE cc11f6      ldd    #4598              ; speed_max_z
5DB1 ed60        std    0, s
5DB3 cc00ff      ldd    #255
5DB6 3406        pshs   a, b
5DB8 ec62        ldd    2, s
5DBA 3406        pshs   a, b
5DBC cca7c6      ldd    #-22586            ; "Z speed max"
5DBF 3406        pshs   a, b
5DC1 bd5c05      jsr    menu_read_value
5DC4 3266        leas   6, s
5DC6 cc11f4      ldd    #4596              ; ramp_up_zr
5DC9 ed60        std    0, s
5DCB 8632        lda    #50
5DCD 1f89        tfr    a, b
5DCF 1d          sex
5DD0 3406        pshs   a, b
5DD2 ec62        ldd    2, s
5DD4 3406        pshs   a, b
5DD6 cca7d2      ldd    #-22574            ; "Z ramp-up  "
5DD9 3406        pshs   a, b
5DDB bd5c05      jsr    menu_read_value
5DDE 3266        leas   6, s
L5DE0:
5DE0 fc11e2      ldd    axes_type
5DE3 10830003    cmpd   #3
5DE7 1026003c    lbne   $5e27
5DEB cca7de      ldd    #-22562            ; "R drive speed"
5DEE 3406        pshs   a, b
5DF0 bd3c76      jsr    lcd_line1
5DF3 3262        leas   2, s
5DF5 cc11fa      ldd    #4602              ; speed_max_r
5DF8 ed60        std    0, s
5DFA cc00ff      ldd    #255
5DFD 3406        pshs   a, b
5DFF ec62        ldd    2, s
5E01 3406        pshs   a, b
5E03 cca7ec      ldd    #-22548            ; "R speed max"
5E06 3406        pshs   a, b
5E08 bd5c05      jsr    menu_read_value
5E0B 3266        leas   6, s
5E0D cc11fe      ldd    #4606              ; ramp_up_r
5E10 ed60        std    0, s
5E12 8632        lda    #50
5E14 1f89        tfr    a, b
5E16 1d          sex
5E17 3406        pshs   a, b
5E19 ec62        ldd    2, s
5E1B 3406        pshs   a, b
5E1D cca7f8      ldd    #-22536            ; "R ramp-up  "
5E20 3406        pshs   a, b
5E22 bd5c05      jsr    menu_read_value
5E25 3266        leas   6, s
L5E27:
5E27 3262        leas   2, s
5E29 39          rts

; ---- unused_limits_menu (5E2A)  from nowhere
5E2A 327a        leas   -6, s
5E2C cc0001      ldd    #1
5E2F ed60        std    0, s
L5E31:
5E31 ec60        ldd    0, s
5E33 10830003    cmpd   #3
5E37 102e011e    lbgt   $5f59
5E3B 7e5e48      jmp    $5e48
L5E3E:
5E3E ec60        ldd    0, s
5E40 c30001      addd   #1
5E43 ed60        std    0, s
5E45 7e5e31      jmp    $5e31
L5E48:
5E48 ec60        ldd    0, s
5E4A 10830003    cmpd   #3
5E4E 1026000e    lbne   $5e60
5E52 fc11e2      ldd    axes_type
5E55 10830001    cmpd   #1
5E59 10260003    lbne   $5e60
5E5D 7e5f59      jmp    $5f59
L5E60:
5E60 bd3c5b      jsr    lcd_clear
5E63 cca80c      ldd    #-22516            ; "  Limit Min"
5E66 3406        pshs   a, b
5E68 bd3c76      jsr    lcd_line1
5E6B 3262        leas   2, s
5E6D ec60        ldd    0, s
5E6F 58          lslb
5E70 49          rola
5E71 108ea804    ldy    #-22524            ; AXIS_LETTERS
5E75 ecab        ldd    d, y
5E77 3406        pshs   a, b
5E79 cc0001      ldd    #1
5E7C 3406        pshs   a, b
5E7E bd3af1      jsr    lcd_goto
5E81 3264        leas   4, s
5E83 ec60        ldd    0, s
5E85 58          lslb
5E86 49          rola
5E87 58          lslb
5E88 49          rola
5E89 c32cde      addd   #11486             ; soft_min
5E8C dd02        std    $02                ; temp_b
5E8E cc1814      ldd    #6164              ; display_float
5E91 bd31a9      jsr    f_store
5E94 cc000e      ldd    #14
5E97 3406        pshs   a, b
5E99 bd3e67      jsr    lcd_show_float
5E9C 3262        leas   2, s
5E9E cca818      ldd    #-22504            ; "New value ?"
5EA1 3406        pshs   a, b
5EA3 bd3c8b      jsr    lcd_line2
5EA6 3262        leas   2, s
5EA8 cc0022      ldd    #34
5EAB 3406        pshs   a, b
5EAD bd42fd      jsr    read_float
5EB0 3262        leas   2, s
5EB2 b61107      lda    number_ok
5EB5 8100        cmpa   #0
5EB7 10270020    lbeq   $5edb
5EBB cc122c      ldd    #4652              ; set_min_x
5EBE dd02        std    $02                ; temp_b
5EC0 cc17a4      ldd    #6052              ; float_value
5EC3 bd317b      jsr    f_compare
5EC6 102f0011    lble   $5edb
5ECA ec60        ldd    0, s
5ECC 58          lslb
5ECD 49          rola
5ECE 58          lslb
5ECF 49          rola
5ED0 c32cde      addd   #11486             ; soft_min
5ED3 dd02        std    $02                ; temp_b
5ED5 cc17a4      ldd    #6052              ; float_value
5ED8 bd31b0      jsr    f_store_to_pointer
L5EDB:
5EDB bd3c5b      jsr    lcd_clear
5EDE cca824      ldd    #-22492            ; "  Limit Max"
5EE1 3406        pshs   a, b
5EE3 bd3c76      jsr    lcd_line1
5EE6 3262        leas   2, s
5EE8 ec60        ldd    0, s
5EEA 58          lslb
5EEB 49          rola
5EEC 108ea804    ldy    #-22524            ; AXIS_LETTERS
5EF0 ecab        ldd    d, y
5EF2 3406        pshs   a, b
5EF4 cc0001      ldd    #1
5EF7 3406        pshs   a, b
5EF9 bd3af1      jsr    lcd_goto
5EFC 3264        leas   4, s
5EFE ec60        ldd    0, s
5F00 58          lslb
5F01 49          rola
5F02 58          lslb
5F03 49          rola
5F04 c32cf6      addd   #11510             ; soft_max
5F07 dd02        std    $02                ; temp_b
5F09 cc1814      ldd    #6164              ; display_float
5F0C bd31a9      jsr    f_store
5F0F cc000e      ldd    #14
5F12 3406        pshs   a, b
5F14 bd3e67      jsr    lcd_show_float
5F17 3262        leas   2, s
5F19 cca830      ldd    #-22480            ; "New value ?"
5F1C 3406        pshs   a, b
5F1E bd3c8b      jsr    lcd_line2
5F21 3262        leas   2, s
5F23 cc0022      ldd    #34
5F26 3406        pshs   a, b
5F28 bd42fd      jsr    read_float
5F2B 3262        leas   2, s
5F2D b61107      lda    number_ok
5F30 8100        cmpa   #0
5F32 10270020    lbeq   $5f56
5F36 cc1230      ldd    #4656              ; max_x
5F39 dd02        std    $02                ; temp_b
5F3B cc17a4      ldd    #6052              ; float_value
5F3E bd317b      jsr    f_compare
5F41 102c0011    lbge   $5f56
5F45 ec60        ldd    0, s
5F47 58          lslb
5F48 49          rola
5F49 58          lslb
5F4A 49          rola
5F4B c32cf6      addd   #11510             ; soft_max
5F4E dd02        std    $02                ; temp_b
5F50 cc17a4      ldd    #6052              ; float_value
5F53 bd31b0      jsr    f_store_to_pointer
L5F56:
5F56 7e5e3e      jmp    $5e3e
L5F59:
5F59 3266        leas   6, s
5F5B 39          rts

; ---- menu3_xy_backlash (5F5C)  from 66E3
5F5C 3260        leas   0, s
5F5E cc0003      ldd    #3
5F61 3406        pshs   a, b
5F63 cc0007      ldd    #7
5F66 3406        pshs   a, b
5F68 bd31a0      jsr    f_to_text
5F6B 3264        leas   4, s
5F6D bd3c5b      jsr    lcd_clear
5F70 cca83c      ldd    #-22468            ; "XY backlash :"
5F73 3406        pshs   a, b
5F75 bd3c76      jsr    lcd_line1
5F78 3262        leas   2, s
5F7A cc1830      ldd    #6192              ; backlash_xy
5F7D dd02        std    $02                ; temp_b
5F7F cc1814      ldd    #6164              ; display_float
5F82 bd31a9      jsr    f_store
5F85 cc000e      ldd    #14
5F88 3406        pshs   a, b
5F8A bd3e67      jsr    lcd_show_float
5F8D 3262        leas   2, s
5F8F cca84a      ldd    #-22454            ; "New value  ?"
5F92 3406        pshs   a, b
5F94 bd3c8b      jsr    lcd_line2
5F97 3262        leas   2, s
5F99 cc0022      ldd    #34
5F9C 3406        pshs   a, b
5F9E bd42fd      jsr    read_float
5FA1 3262        leas   2, s
5FA3 b61107      lda    number_ok
5FA6 8100        cmpa   #0
5FA8 1027000b    lbeq   $5fb7
5FAC cc17a4      ldd    #6052              ; float_value
5FAF dd02        std    $02                ; temp_b
5FB1 cc1830      ldd    #6192              ; backlash_xy
5FB4 bd31a9      jsr    f_store
L5FB7:
5FB7 3260        leas   0, s
5FB9 39          rts

; ---- menu4_z_backlash (5FBA)  from 66E9
5FBA 3260        leas   0, s
5FBC cc0003      ldd    #3
5FBF 3406        pshs   a, b
5FC1 cc0007      ldd    #7
5FC4 3406        pshs   a, b
5FC6 bd31a0      jsr    f_to_text
5FC9 3264        leas   4, s
5FCB bd3c5b      jsr    lcd_clear
5FCE fc11e2      ldd    axes_type
5FD1 10830002    cmpd   #2
5FD5 1026004a    lbne   $6023
5FD9 bd3c5b      jsr    lcd_clear
5FDC cca857      ldd    #-22441            ; "Z backlash :"
5FDF 3406        pshs   a, b
5FE1 bd3c76      jsr    lcd_line1
5FE4 3262        leas   2, s
5FE6 cc121c      ldd    #4636              ; backlash_z
5FE9 dd02        std    $02                ; temp_b
5FEB cc1814      ldd    #6164              ; display_float
5FEE bd31a9      jsr    f_store
5FF1 cc000e      ldd    #14
5FF4 3406        pshs   a, b
5FF6 bd3e67      jsr    lcd_show_float
5FF9 3262        leas   2, s
5FFB cca864      ldd    #-22428            ; "New value  ?"
5FFE 3406        pshs   a, b
6000 bd3c8b      jsr    lcd_line2
6003 3262        leas   2, s
6005 cc0022      ldd    #34
6008 3406        pshs   a, b
600A bd42fd      jsr    read_float
600D 3262        leas   2, s
600F b61107      lda    number_ok
6012 8100        cmpa   #0
6014 1027000b    lbeq   $6023
6018 cc17a4      ldd    #6052              ; float_value
601B dd02        std    $02                ; temp_b
601D cc121c      ldd    #4636              ; backlash_z
6020 bd31a9      jsr    f_store
L6023:
6023 3260        leas   0, s
6025 39          rts

; ---- menu5_r_backlash (6026)  from 66EF
6026 3260        leas   0, s
6028 cc0003      ldd    #3
602B 3406        pshs   a, b
602D cc0007      ldd    #7
6030 3406        pshs   a, b
6032 bd31a0      jsr    f_to_text
6035 3264        leas   4, s
6037 bd3c5b      jsr    lcd_clear
603A fc11e2      ldd    axes_type
603D 10830003    cmpd   #3
6041 1026004a    lbne   $608f
6045 bd3c5b      jsr    lcd_clear
6048 cca871      ldd    #-22415            ; "R backlash :"
604B 3406        pshs   a, b
604D bd3c76      jsr    lcd_line1
6050 3262        leas   2, s
6052 cc12e0      ldd    #4832              ; backlash_r
6055 dd02        std    $02                ; temp_b
6057 cc1814      ldd    #6164              ; display_float
605A bd31a9      jsr    f_store
605D cc000e      ldd    #14
6060 3406        pshs   a, b
6062 bd3e67      jsr    lcd_show_float
6065 3262        leas   2, s
6067 cca87e      ldd    #-22402            ; "New value  ?"
606A 3406        pshs   a, b
606C bd3c8b      jsr    lcd_line2
606F 3262        leas   2, s
6071 cc0022      ldd    #34
6074 3406        pshs   a, b
6076 bd42fd      jsr    read_float
6079 3262        leas   2, s
607B b61107      lda    number_ok
607E 8100        cmpa   #0
6080 1027000b    lbeq   $608f
6084 cc17a4      ldd    #6052              ; float_value
6087 dd02        std    $02                ; temp_b
6089 cc12e0      ldd    #4832              ; backlash_r
608C bd31a9      jsr    f_store
L608F:
608F 3260        leas   0, s
6091 39          rts

; ---- unused_auto_centre (6092)  from nowhere
6092 327c        leas   -4, s
6094 cca88b      ldd    #-22389            ; "    AUTO-CENTRE"
6097 3406        pshs   a, b
6099 bd3c76      jsr    lcd_line1
609C 3262        leas   2, s
609E cca89b      ldd    #-22373            ; "Press ENTER to start"
60A1 3406        pshs   a, b
60A3 bd3c8b      jsr    lcd_line2
60A6 3262        leas   2, s
60A8 cc1388      ldd    #5000
60AB 3406        pshs   a, b
60AD bd396b      jsr    delay
60B0 3262        leas   2, s
60B2 bd414e      jsr    wait_key
60B5 b61100      lda    command
60B8 810d        cmpa   #13
60BA 102600b7    lbne   $6175
60BE bd3c5b      jsr    lcd_clear
60C1 cc17bc      ldd    #6076              ; move_x
60C4 ed60        std    0, s
60C6 cca8b0      ldd    #-22352            ; "-99"
60C9 3406        pshs   a, b
60CB ec62        ldd    2, s
60CD 3406        pshs   a, b
60CF bd318e      jsr    f_from_text
60D2 3264        leas   4, s
60D4 cc17c0      ldd    #6080              ; move_y
60D7 ed60        std    0, s
60D9 cca8b4      ldd    #-22348            ; "-99"
60DC 3406        pshs   a, b
60DE ec62        ldd    2, s
60E0 3406        pshs   a, b
60E2 bd318e      jsr    f_from_text
60E5 3264        leas   4, s
60E7 b61130      lda    third_axis_type
60EA 8100        cmpa   #0
60EC 1027000e    lbeq   $60fe
60F0 cc127c      ldd    #4732              ; pos_zr
60F3 dd02        std    $02                ; temp_b
60F5 cc17c4      ldd    #6084              ; move_zr
60F8 bd31a9      jsr    f_store
60FB 7e6109      jmp    $6109
L60FE:
60FE cc17fc      ldd    #6140              ; f_zero
6101 dd02        std    $02                ; temp_b
6103 cc17c4      ldd    #6084              ; move_zr
6106 bd31a9      jsr    f_store
L6109:
6109 cc0001      ldd    #1
610C 3406        pshs   a, b
610E bd7514      jsr    move_axes
6111 3262        leas   2, s
6113 b61103      lda    abort_flag
6116 bda567      jsr    not_byte
6119 8100        cmpa   #0
611B 10270056    lbeq   $6175
611F cc125c      ldd    #4700              ; pos_x
6122 dd02        std    $02                ; temp_b
6124 cc183c      ldd    #6204              ; offset_x
6127 bd3115      jsr    f_add
612A dd02        std    $02                ; temp_b
612C cc183c      ldd    #6204              ; offset_x
612F bd31a9      jsr    f_store
6132 cc126c      ldd    #4716              ; pos_y
6135 dd02        std    $02                ; temp_b
6137 cc1840      ldd    #6208              ; offset_y
613A bd3115      jsr    f_add
613D dd02        std    $02                ; temp_b
613F cc1840      ldd    #6208              ; offset_y
6142 bd31a9      jsr    f_store
6145 cc17bc      ldd    #6076              ; move_x
6148 ed60        std    0, s
614A cca8b8      ldd    #-22344            ; "40"
614D 3406        pshs   a, b
614F ec62        ldd    2, s
6151 3406        pshs   a, b
6153 bd318e      jsr    f_from_text
6156 3264        leas   4, s
6158 cc17c0      ldd    #6080              ; move_y
615B ed60        std    0, s
615D cca8bb      ldd    #-22341            ; "20"
6160 3406        pshs   a, b
6162 ec62        ldd    2, s
6164 3406        pshs   a, b
6166 bd318e      jsr    f_from_text
6169 3264        leas   4, s
616B cc0002      ldd    #2
616E 3406        pshs   a, b
6170 bd7514      jsr    move_axes
6173 3262        leas   2, s
L6175:
6175 3264        leas   4, s
6177 39          rts

; ---- menu6_version (6178)  from 66F5
6178 3260        leas   0, s
617A bd3c5b      jsr    lcd_clear
617D cca8be      ldd    #-22338            ; "STAGE CONTROL"
6180 3406        pshs   a, b
6182 cc0003      ldd    #3
6185 3406        pshs   a, b
6187 bd3b63      jsr    lcd_text_at
618A 3264        leas   4, s
618C cca8cc      ldd    #-22324            ; "Version 0.0"
618F 3406        pshs   a, b
6191 bd3c8b      jsr    lcd_line2
6194 3262        leas   2, s
6196 bd414e      jsr    wait_key
6199 bd3c5b      jsr    lcd_clear
619C 3260        leas   0, s
619E 39          rts

; ---- unused_automag_menu (619F)  from nowhere
619F 327e        leas   -2, s
61A1 bd3c5b      jsr    lcd_clear
61A4 cca8e4      ldd    #-22300            ; " AUTOMAGSPEED - "
61A7 3406        pshs   a, b
61A9 bd3c76      jsr    lcd_line1
61AC 3262        leas   2, s
61AE b61181      lda    automag_on
61B1 1f89        tfr    a, b
61B3 1d          sex
61B4 58          lslb
61B5 49          rola
61B6 108ea8e0    ldy    #-22304            ; OFF_ON_TEXTS
61BA ecab        ldd    d, y
61BC 3406        pshs   a, b
61BE cc0011      ldd    #17
61C1 3406        pshs   a, b
61C3 bd3b63      jsr    lcd_text_at
61C6 3264        leas   4, s
61C8 cca8f5      ldd    #-22283            ; "1=on 0=off"
61CB 3406        pshs   a, b
61CD cc0016      ldd    #22
61D0 3406        pshs   a, b
61D2 bd3b63      jsr    lcd_text_at
61D5 3264        leas   4, s
61D7 cc0026      ldd    #38
61DA 3406        pshs   a, b
61DC bd418d      jsr    wait_key_at
61DF 3262        leas   2, s
61E1 b61100      lda    command
61E4 8130        cmpa   #48
61E6 10270009    lbeq   $61f3
61EA b61100      lda    command
61ED 8131        cmpa   #49
61EF 1026002f    lbne   $6222
L61F3:
61F3 b61100      lda    command
61F6 8030        suba   #48
61F8 b71181      sta    automag_on
61FB bd3cb6      jsr    lcd_blank_line2
61FE b61181      lda    automag_on
6201 1f89        tfr    a, b
6203 1d          sex
6204 58          lslb
6205 49          rola
6206 108ea8e0    ldy    #-22304            ; OFF_ON_TEXTS
620A ecab        ldd    d, y
620C 3406        pshs   a, b
620E cc0011      ldd    #17
6211 3406        pshs   a, b
6213 bd3b63      jsr    lcd_text_at
6216 3264        leas   4, s
6218 cc2710      ldd    #10000
621B 3406        pshs   a, b
621D bd396b      jsr    delay
6220 3262        leas   2, s
L6222:
6222 bd3c5b      jsr    lcd_clear
6225 3262        leas   2, s
6227 39          rts

; ---- menu8_baud (6228)  from 6701
6228 327c        leas   -4, s
622A bd3c5b      jsr    lcd_clear
622D cca920      ldd    #-22240            ; "Baud rate :"
6230 3406        pshs   a, b
6232 bd3c76      jsr    lcd_line1
6235 3262        leas   2, s
6237 b61121      lda    baud_index
623A 1f89        tfr    a, b
623C 1d          sex
623D 58          lslb
623E 49          rola
623F 108ea900    ldy    #-22272            ; BAUD_RATES
6243 ecab        ldd    d, y
6245 fd11a8      std    display_integer
6248 cc000d      ldd    #13
624B 3406        pshs   a, b
624D bd3efd      jsr    lcd_show_int5
6250 3262        leas   2, s
6252 cca92c      ldd    #-22228            ; "New value :"
6255 3406        pshs   a, b
6257 bd3c8b      jsr    lcd_line2
625A 3262        leas   2, s
625C cc0021      ldd    #33
625F 3406        pshs   a, b
6261 bd42a3      jsr    read_integer
6264 3262        leas   2, s
6266 cc0001      ldd    #1
6269 ed60        std    0, s
L626B:
626B ec60        ldd    0, s
626D 10830010    cmpd   #16
6271 102c003a    lbge   $62af
6275 7e6282      jmp    $6282
L6278:
6278 ec60        ldd    0, s
627A c30001      addd   #1
627D ed60        std    0, s
627F 7e626b      jmp    $626b
L6282:
6282 ec60        ldd    0, s
6284 58          lslb
6285 49          rola
6286 108ea900    ldy    #-22272            ; BAUD_RATES
628A ecab        ldd    d, y
628C ed62        std    2, s
628E fc11aa      ldd    int_value
6291 10a362      cmpd   2, s
6294 10260014    lbne   $62ac
6298 cc0010      ldd    #16
629B e360        addd   0, s
629D 1f98        tfr    b, a
629F b70203      sta    ACIA_CONTROL
62A2 ec60        ldd    0, s
62A4 1f98        tfr    b, a
62A6 b71121      sta    baud_index
62A9 7e62af      jmp    $62af
L62AC:
62AC 7e6278      jmp    $6278
L62AF:
62AF b61107      lda    number_ok
62B2 8100        cmpa   #0
62B4 1027001e    lbeq   $62d6
62B8 ec60        ldd    0, s
62BA 10830010    cmpd   #16
62BE 10260014    lbne   $62d6
62C2 cca938      ldd    #-22216            ; "Invalid baud rate"
62C5 3406        pshs   a, b
62C7 bd3c8b      jsr    lcd_line2
62CA 3262        leas   2, s
62CC cc7530      ldd    #30000
62CF 3406        pshs   a, b
62D1 bd396b      jsr    delay
62D4 3262        leas   2, s
L62D6:
62D6 bd6cce      jsr    lcd_clear_all
62D9 3264        leas   4, s
62DB 39          rts

; ---- defaults_full (62DC)  from 9E48
62DC 327c        leas   -4, s
62DE cc000a      ldd    #10
62E1 fd11ec      std    ramp_up_x
62E4 cc000a      ldd    #10
62E7 fd1202      std    ramp_up_y
62EA cc000a      ldd    #10
62ED fd11f4      std    ramp_up_zr
62F0 cc0005      ldd    #5
62F3 fd11e6      std    speed_min
62F6 cc00c8      ldd    #200
62F9 fd11ea      std    slow_down_slope
62FC cc17fc      ldd    #6140              ; f_zero
62FF dd02        std    $02                ; temp_b
6301 cc1920      ldd    #6432              ; exchange_r
6304 bd31a9      jsr    f_store
6307 cc12c8      ldd    #4808              ; mm_per_count_x
630A ed62        std    2, s
630C cca94a      ldd    #-22198            ; "0.00025"
630F 3406        pshs   a, b
6311 ec64        ldd    4, s
6313 3406        pshs   a, b
6315 bd318e      jsr    f_from_text
6318 3264        leas   4, s
631A cc12cc      ldd    #4812              ; mm_per_count_y
631D ed62        std    2, s
631F cca952      ldd    #-22190            ; "0.00025"
6322 3406        pshs   a, b
6324 ec64        ldd    4, s
6326 3406        pshs   a, b
6328 bd318e      jsr    f_from_text
632B 3264        leas   4, s
632D cc12d8      ldd    #4824              ; mm_per_count_z
6330 ed62        std    2, s
6332 cca95a      ldd    #-22182            ; "0.0001"
6335 3406        pshs   a, b
6337 ec64        ldd    4, s
6339 3406        pshs   a, b
633B bd318e      jsr    f_from_text
633E 3264        leas   4, s
6340 cc18cc      ldd    #6348              ; r_factor
6343 ed62        std    2, s
6345 cca961      ldd    #-22175            ; "8"
6348 3406        pshs   a, b
634A ec64        ldd    4, s
634C 3406        pshs   a, b
634E bd318e      jsr    f_from_text
6351 3264        leas   4, s
6353 cc1914      ldd    #6420              ; exchange_x
6356 ed62        std    2, s
6358 cca963      ldd    #-22173            ; "40"
635B 3406        pshs   a, b
635D ec64        ldd    4, s
635F 3406        pshs   a, b
6361 bd318e      jsr    f_from_text
6364 3264        leas   4, s
6366 cc1918      ldd    #6424              ; exchange_y
6369 ed62        std    2, s
636B cca966      ldd    #-22170            ; "20"
636E 3406        pshs   a, b
6370 ec64        ldd    4, s
6372 3406        pshs   a, b
6374 bd318e      jsr    f_from_text
6377 3264        leas   4, s
6379 cc191c      ldd    #6428              ; exchange_z
637C ed62        std    2, s
637E cca969      ldd    #-22167            ; "20"
6381 3406        pshs   a, b
6383 ec64        ldd    4, s
6385 3406        pshs   a, b
6387 bd318e      jsr    f_from_text
638A 3264        leas   4, s
638C cc1830      ldd    #6192              ; backlash_xy
638F ed62        std    2, s
6391 cca96c      ldd    #-22164            ; "0.5"
6394 3406        pshs   a, b
6396 ec64        ldd    4, s
6398 3406        pshs   a, b
639A bd318e      jsr    f_from_text
639D 3264        leas   4, s
639F cc121c      ldd    #4636              ; backlash_z
63A2 ed62        std    2, s
63A4 cca970      ldd    #-22160            ; "0.5"
63A7 3406        pshs   a, b
63A9 ec64        ldd    4, s
63AB 3406        pshs   a, b
63AD bd318e      jsr    f_from_text
63B0 3264        leas   4, s
63B2 cc12e0      ldd    #4832              ; backlash_r
63B5 ed62        std    2, s
63B7 cca974      ldd    #-22156            ; "5.0"
63BA 3406        pshs   a, b
63BC ec64        ldd    4, s
63BE 3406        pshs   a, b
63C0 bd318e      jsr    f_from_text
63C3 3264        leas   4, s
63C5 cc00c8      ldd    #200
63C8 fd11e8      std    speed_max_x
63CB cc00c8      ldd    #200
63CE fd11f0      std    speed_max_y
63D1 cc00c8      ldd    #200
63D4 fd11f6      std    speed_max_z
63D7 cc0032      ldd    #50
63DA fd11fa      std    speed_max_r
63DD 8600        lda    #0
63DF b7119a      sta    never_read_119A
63E2 8601        lda    #1
63E4 b711a0      sta    invert_x
63E7 8600        lda    #0
63E9 b7119b      sta    never_read_119B
63EC 8601        lda    #1
63EE b711a1      sta    invert_y
63F1 8601        lda    #1
63F3 b7119c      sta    never_read_119C
63F6 8601        lda    #1
63F8 b711a2      sta    invert_z
63FB 8601        lda    #1
63FD b7119d      sta    never_read_119D
6400 8601        lda    #1
6402 b711a3      sta    invert_r
6405 cc17fc      ldd    #6140              ; f_zero
6408 dd02        std    $02                ; temp_b
640A cc183c      ldd    #6204              ; offset_x
640D bd31a9      jsr    f_store
6410 cc17fc      ldd    #6140              ; f_zero
6413 dd02        std    $02                ; temp_b
6415 cc1840      ldd    #6208              ; offset_y
6418 bd31a9      jsr    f_store
641B cc17fc      ldd    #6140              ; f_zero
641E dd02        std    $02                ; temp_b
6420 cc1844      ldd    #6212              ; offset_zr
6423 bd31a9      jsr    f_store
6426 cc0001      ldd    #1
6429 ed60        std    0, s
L642B:
642B ec60        ldd    0, s
642D 10830005    cmpd   #5
6431 102e0032    lbgt   $6467
6435 7e6442      jmp    $6442
L6438:
6438 ec60        ldd    0, s
643A c30001      addd   #1
643D ed60        std    0, s
643F 7e642b      jmp    $642b
L6442:
6442 ec60        ldd    0, s
6444 58          lslb
6445 49          rola
6446 58          lslb
6447 49          rola
6448 c32cf6      addd   #11510             ; soft_max
644B dd02        std    $02                ; temp_b
644D cc1230      ldd    #4656              ; max_x
6450 bd31b0      jsr    f_store_to_pointer
6453 ec60        ldd    0, s
6455 58          lslb
6456 49          rola
6457 58          lslb
6458 49          rola
6459 c32cde      addd   #11486             ; soft_min
645C dd02        std    $02                ; temp_b
645E cc122c      ldd    #4652              ; set_min_x
6461 bd31b0      jsr    f_store_to_pointer
6464 7e6438      jmp    $6438
L6467:
6467 cc0000      ldd    #0
646A ed60        std    0, s
L646C:
646C ec60        ldd    0, s
646E 10830064    cmpd   #100
6472 102c0043    lbge   $64b9
6476 7e6483      jmp    $6483
L6479:
6479 ec60        ldd    0, s
647B c30001      addd   #1
647E ed60        std    0, s
6480 7e646c      jmp    $646c
L6483:
6483 ec60        ldd    0, s
6485 58          lslb
6486 49          rola
6487 58          lslb
6488 49          rola
6489 c312e8      addd   #4840              ; never_read_store_x
648C dd02        std    $02                ; temp_b
648E cc17fc      ldd    #6140              ; f_zero
6491 bd31b0      jsr    f_store_to_pointer
6494 ec60        ldd    0, s
6496 58          lslb
6497 49          rola
6498 58          lslb
6499 49          rola
649A c31478      addd   #5240              ; never_read_store_y
649D dd02        std    $02                ; temp_b
649F cc17fc      ldd    #6140              ; f_zero
64A2 bd31b0      jsr    f_store_to_pointer
64A5 ec60        ldd    0, s
64A7 58          lslb
64A8 49          rola
64A9 58          lslb
64AA 49          rola
64AB c31608      addd   #5640              ; never_read_store_z
64AE dd02        std    $02                ; temp_b
64B0 cc17fc      ldd    #6140              ; f_zero
64B3 bd31b0      jsr    f_store_to_pointer
64B6 7e6479      jmp    $6479
L64B9:
64B9 bd73df      jsr    load_tolerance_texts
64BC bd6cce      jsr    lcd_clear_all
64BF 3264        leas   4, s
64C1 39          rts

; ---- defaults (64C2)  from 6707 9D2B 9E0A
64C2 327c        leas   -4, s
64C4 cc000a      ldd    #10
64C7 fd11ec      std    ramp_up_x
64CA cc000a      ldd    #10
64CD fd1202      std    ramp_up_y
64D0 cc000a      ldd    #10
64D3 fd11f4      std    ramp_up_zr
64D6 cc0005      ldd    #5
64D9 fd11e6      std    speed_min
64DC cc00c8      ldd    #200
64DF fd11ea      std    slow_down_slope
64E2 cc17fc      ldd    #6140              ; f_zero
64E5 dd02        std    $02                ; temp_b
64E7 cc1920      ldd    #6432              ; exchange_r
64EA bd31a9      jsr    f_store
64ED cc12c8      ldd    #4808              ; mm_per_count_x
64F0 ed62        std    2, s
64F2 cca978      ldd    #-22152            ; "0.00025"
64F5 3406        pshs   a, b
64F7 ec64        ldd    4, s
64F9 3406        pshs   a, b
64FB bd318e      jsr    f_from_text
64FE 3264        leas   4, s
6500 cc12cc      ldd    #4812              ; mm_per_count_y
6503 ed62        std    2, s
6505 cca980      ldd    #-22144            ; "0.00025"
6508 3406        pshs   a, b
650A ec64        ldd    4, s
650C 3406        pshs   a, b
650E bd318e      jsr    f_from_text
6511 3264        leas   4, s
6513 cc12d8      ldd    #4824              ; mm_per_count_z
6516 ed62        std    2, s
6518 cca988      ldd    #-22136            ; "0.0001"
651B 3406        pshs   a, b
651D ec64        ldd    4, s
651F 3406        pshs   a, b
6521 bd318e      jsr    f_from_text
6524 3264        leas   4, s
6526 cc18cc      ldd    #6348              ; r_factor
6529 ed62        std    2, s
652B cca98f      ldd    #-22129            ; "8"
652E 3406        pshs   a, b
6530 ec64        ldd    4, s
6532 3406        pshs   a, b
6534 bd318e      jsr    f_from_text
6537 3264        leas   4, s
6539 cc1914      ldd    #6420              ; exchange_x
653C ed62        std    2, s
653E cca991      ldd    #-22127            ; "40"
6541 3406        pshs   a, b
6543 ec64        ldd    4, s
6545 3406        pshs   a, b
6547 bd318e      jsr    f_from_text
654A 3264        leas   4, s
654C cc1918      ldd    #6424              ; exchange_y
654F ed62        std    2, s
6551 cca994      ldd    #-22124            ; "20"
6554 3406        pshs   a, b
6556 ec64        ldd    4, s
6558 3406        pshs   a, b
655A bd318e      jsr    f_from_text
655D 3264        leas   4, s
655F cc191c      ldd    #6428              ; exchange_z
6562 ed62        std    2, s
6564 cca997      ldd    #-22121            ; "20"
6567 3406        pshs   a, b
6569 ec64        ldd    4, s
656B 3406        pshs   a, b
656D bd318e      jsr    f_from_text
6570 3264        leas   4, s
6572 cc1830      ldd    #6192              ; backlash_xy
6575 ed62        std    2, s
6577 cca99a      ldd    #-22118            ; "0.5"
657A 3406        pshs   a, b
657C ec64        ldd    4, s
657E 3406        pshs   a, b
6580 bd318e      jsr    f_from_text
6583 3264        leas   4, s
6585 cc121c      ldd    #4636              ; backlash_z
6588 ed62        std    2, s
658A cca99e      ldd    #-22114            ; "0.5"
658D 3406        pshs   a, b
658F ec64        ldd    4, s
6591 3406        pshs   a, b
6593 bd318e      jsr    f_from_text
6596 3264        leas   4, s
6598 cc12e0      ldd    #4832              ; backlash_r
659B ed62        std    2, s
659D cca9a2      ldd    #-22110            ; "5.0"
65A0 3406        pshs   a, b
65A2 ec64        ldd    4, s
65A4 3406        pshs   a, b
65A6 bd318e      jsr    f_from_text
65A9 3264        leas   4, s
65AB cc00c8      ldd    #200
65AE fd11e8      std    speed_max_x
65B1 cc00c8      ldd    #200
65B4 fd11f0      std    speed_max_y
65B7 cc00c8      ldd    #200
65BA fd11f6      std    speed_max_z
65BD cc0044      ldd    #68
65C0 fd11fa      std    speed_max_r
65C3 8600        lda    #0
65C5 b7119a      sta    never_read_119A
65C8 8601        lda    #1
65CA b711a0      sta    invert_x
65CD 8600        lda    #0
65CF b7119b      sta    never_read_119B
65D2 8601        lda    #1
65D4 b711a1      sta    invert_y
65D7 8601        lda    #1
65D9 b7119c      sta    never_read_119C
65DC 8601        lda    #1
65DE b711a2      sta    invert_z
65E1 8601        lda    #1
65E3 b7119d      sta    never_read_119D
65E6 8600        lda    #0
65E8 b711a3      sta    invert_r
65EB cc0001      ldd    #1
65EE ed60        std    0, s
L65F0:
65F0 ec60        ldd    0, s
65F2 10830005    cmpd   #5
65F6 102e0032    lbgt   $662c
65FA 7e6607      jmp    $6607
L65FD:
65FD ec60        ldd    0, s
65FF c30001      addd   #1
6602 ed60        std    0, s
6604 7e65f0      jmp    $65f0
L6607:
6607 ec60        ldd    0, s
6609 58          lslb
660A 49          rola
660B 58          lslb
660C 49          rola
660D c32cf6      addd   #11510             ; soft_max
6610 dd02        std    $02                ; temp_b
6612 cc1230      ldd    #4656              ; max_x
6615 bd31b0      jsr    f_store_to_pointer
6618 ec60        ldd    0, s
661A 58          lslb
661B 49          rola
661C 58          lslb
661D 49          rola
661E c32cde      addd   #11486             ; soft_min
6621 dd02        std    $02                ; temp_b
6623 cc122c      ldd    #4652              ; set_min_x
6626 bd31b0      jsr    f_store_to_pointer
6629 7e65fd      jmp    $65fd
L662C:
662C bd73df      jsr    load_tolerance_texts
662F bd6cce      jsr    lcd_clear_all
6632 3264        leas   4, s
6634 39          rts

; ---- cmd_n (6635)  from 9F8B
6635 3260        leas   0, s
6637 cc0003      ldd    #3
663A fd11e2      std    axes_type
663D 8602        lda    #2
663F b71130      sta    third_axis_type
6642 3260        leas   0, s
6644 39          rts

; ---- cmd_o (6645)  from 9F91
6645 3260        leas   0, s
6647 cc0002      ldd    #2
664A fd11e2      std    axes_type
664D 8601        lda    #1
664F b71130      sta    third_axis_type
6652 3260        leas   0, s
6654 39          rts

; ---- cmd_F_menu (6655)  from A013
6655 327f        leas   -1, s
6657 8600        lda    #0
6659 b71178      sta    never_read_1178
665C bd3c5b      jsr    lcd_clear
665F cc001e      ldd    #30
6662 3406        pshs   a, b
6664 cc0001      ldd    #1
6667 3406        pshs   a, b
6669 bd3af1      jsr    lcd_goto
666C 3264        leas   4, s
666E cca9a6      ldd    #-22106            ; "CAL"
6671 3406        pshs   a, b
6673 cc0008      ldd    #8
6676 3406        pshs   a, b
6678 bd3b63      jsr    lcd_text_at
667B 3264        leas   4, s
667D cc001d      ldd    #29
6680 3406        pshs   a, b
6682 cc0014      ldd    #20
6685 3406        pshs   a, b
6687 bd3af1      jsr    lcd_goto
668A 3264        leas   4, s
668C cca9aa      ldd    #-22102            ; MENU_TEXT
668F 3406        pshs   a, b
6691 bd3ccc      jsr    lcd_menu
6694 3262        leas   2, s
6696 bd3c5b      jsr    lcd_clear
6699 f61100      ldb    command
669C 1d          sex
669D dd02        std    $02                ; temp_b
669F 3410        pshs   x
66A1 108ea9ef    ldy    #-22033            ; MENU_KEYS
66A5 cc000a      ldd    #10
L66A8:
66A8 aea1        ldx    , y++
66AA 9c02        cmpx   $02                ; temp_b
66AC 270a        beq    $66b8
66AE 830001      subd   #1
66B1 26f5        bne    $66a8
66B3 3510        puls   x
66B5 160055      lbra   $670d
L66B8:
66B8 53          comb
66B9 43          coma
66BA c3000b      addd   #11
66BD 58          lslb
66BE 49          rola
66BF c3aa03      addd   #-22013            ; MENU_TARGETS
66C2 1f02        tfr    d, y
66C4 3510        puls   x
66C6 6eb4        jmp    [, y]
L66C8:
66C8 c601        ldb    #1
66CA b61186      lda    power_toggle
66CD d702        stb    $02                ; temp_b
66CF 9802        eora   $02                ; temp_b
66D1 b71186      sta    power_toggle
66D4 7e670d      jmp    $670d
L66D7:
66D7 bd5c6c      jsr    menu1_axes
66DA 7e670d      jmp    $670d
L66DD:
66DD bd5d12      jsr    menu2_xy_speed
66E0 7e670d      jmp    $670d
L66E3:
66E3 bd5f5c      jsr    menu3_xy_backlash
66E6 7e670d      jmp    $670d
L66E9:
66E9 bd5fba      jsr    menu4_z_backlash
66EC 7e670d      jmp    $670d
L66EF:
66EF bd6026      jsr    menu5_r_backlash
66F2 7e670d      jmp    $670d
L66F5:
66F5 bd6178      jsr    menu6_version
66F8 7e670d      jmp    $670d
L66FB:
66FB bd5d94      jsr    menu7_zr_speed
66FE 7e670d      jmp    $670d
L6701:
6701 bd6228      jsr    menu8_baud
6704 7e670d      jmp    $670d
L6707:
6707 bd64c2      jsr    defaults
670A 7e670d      jmp    $670d
L670D:
670D bd6cce      jsr    lcd_clear_all
6710 3261        leas   1, s
6712 39          rts

; ---- unused_random_number (6713)  from nowhere
6713 327a        leas   -6, s
6715 cc2d8e      ldd    #11662             ; random_seed_hi
6718 3406        pshs   a, b
671A bd30c8      jsr    unused_random_step
671D 3262        leas   2, s
671F fc2d90      ldd    random_seed_lo
6722 ed60        std    0, s
6724 cc7fff      ldd    #32767
6727 dd02        std    $02                ; temp_b
6729 ec60        ldd    0, s
672B d403        andb   $03
672D 9402        anda   $02                ; temp_b
672F ed60        std    0, s
6731 bd31c6      jsr    f_from_int
6734 dd02        std    $02                ; temp_b
6736 cc1814      ldd    #6164              ; display_float
6739 bd31a9      jsr    f_store
673C cc189c      ldd    #6300              ; f_32768
673F dd02        std    $02                ; temp_b
6741 cc1814      ldd    #6164              ; display_float
6744 bd3154      jsr    f_div
6747 dd02        std    $02                ; temp_b
6749 cc2d82      ldd    #11650             ; random_result
674C bd31a9      jsr    f_store
674F 3266        leas   6, s
6751 39          rts

; ---- serial_init (6752)  from 9DAD
6752 327f        leas   -1, s
6754 8601        lda    #1
6756 b70001      sta    >IO_0001_UNKNOWN
6759 8600        lda    #0
675B b70000      sta    >IO_0000_UNKNOWN
675E 8601        lda    #1
6760 b70201      sta    ACIA_STATUS
6763 8609        lda    #9
6765 b70202      sta    ACIA_COMMAND
6768 8610        lda    #16
676A bb1121      adda   baud_index
676D b70203      sta    ACIA_CONTROL
6770 3261        leas   1, s
6772 39          rts

; ---- check_byte_range (6773)  from 6A84 6A99 6AAC 6ABF 6AD4 6AE7 6AFC 6B0F 6B24 6B39 6B4E
6773 327e        leas   -2, s
6775 ecf804      ldd    [4, s]
6778 108300ff    cmpd   #255
677C 102f000a    lble   $678a
6780 ec64        ldd    4, s
6782 dd02        std    $02                ; temp_b
6784 ec66        ldd    6, s
6786 ed9f1002    std    [temp_b]
L678A:
678A ecf804      ldd    [4, s]
678D 10830000    cmpd   #0
6791 102c000a    lbge   $679f
6795 ec64        ldd    4, s
6797 dd02        std    $02                ; temp_b
6799 ec66        ldd    6, s
679B ed9f1002    std    [temp_b]
L679F:
679F 3262        leas   2, s
67A1 39          rts

; ---- init_variables (67A2)  from 9D8B
67A2 327c        leas   -4, s
67A4 8639        lda    #57
67A6 b71101      sta    last_key
67A9 8600        lda    #0
67AB b71125      sta    never_read_1125
67AE 8600        lda    #0
67B0 b7112f      sta    never_read_move_active
67B3 8600        lda    #0
67B5 b71131      sta    never_read_1131
67B8 cc07ff      ldd    #2047
67BB fd11d8      std    never_read_rx_mask
67BE cc0000      ldd    #0
67C1 fd2e05      std    speed_zr
67C4 fc2e05      ldd    speed_zr
67C7 fd2e03      std    speed_y
67CA fd2e01      std    speed_x
67CD 8600        lda    #0
67CF b71107      sta    number_ok
67D2 8601        lda    #1
67D4 b71181      sta    automag_on
67D7 8600        lda    #0
67D9 b71177      sta    tolerance_set2
67DC 8600        lda    #0
67DE b72d1c      sta    never_read_2D1C
67E1 8600        lda    #0
67E3 b7110f      sta    dir_x
67E6 8600        lda    #0
67E8 b71111      sta    dir_y
67EB 8600        lda    #0
67ED b71126      sta    dir_zr
67F0 8600        lda    #0
67F2 b71113      sta    never_read_1113
67F5 8600        lda    #0
67F7 b71115      sta    never_read_1115
67FA 8600        lda    #0
67FC b71127      sta    never_read_1127
67FF 8600        lda    #0
6801 b7110b      sta    move_running_display
6804 8600        lda    #0
6806 b7110c      sta    never_read_110C
6809 8600        lda    #0
680B b72d71      sta    never_read_2D71
680E 8601        lda    #1
6810 b7111a      sta    mask_sw_x_neg
6813 8602        lda    #2
6815 b7111b      sta    mask_sw_x_pos
6818 8604        lda    #4
681A b7111c      sta    mask_sw_y_neg
681D 8608        lda    #8
681F b7111d      sta    mask_sw_y_pos
6822 8610        lda    #16
6824 b71129      sta    mask_sw_z_neg
6827 8620        lda    #32
6829 b71128      sta    mask_sw_z_pos
682C cc0000      ldd    #0
682F fd11d4      std    rx_write_index
6832 cc0000      ldd    #0
6835 fd11d6      std    rx_read_index
6838 8601        lda    #1
683A b7111e      sta    never_read_111E
683D cc0000      ldd    #0
6840 fd11da      std    never_read_11DA
6843 cc0000      ldd    #0
6846 fd11dc      std    never_read_11DC
6849 cc0000      ldd    #0
684C fd11de      std    never_read_11DE
684F 8600        lda    #0
6851 b7112d      sta    cr_received
6854 8601        lda    #1
6856 b7112e      sta    never_read_112E
6859 8601        lda    #1
685B b71120      sta    never_read_1120
685E 8601        lda    #1
6860 b7111f      sta    never_read_111F
6863 8602        lda    #2
6865 b7112b      sta    never_read_112B
6868 8600        lda    #0
686A b7117e      sta    shown_axis
686D cc0000      ldd    #0
6870 fd11b0      std    enc_turns_x
6873 cc0000      ldd    #0
6876 fd11b2      std    enc_now_x
6879 cc0000      ldd    #0
687C fd11b4      std    enc_before_x
687F cc0000      ldd    #0
6882 fd11b6      std    enc_turns_y
6885 cc0000      ldd    #0
6888 fd11b8      std    enc_now_y
688B cc0000      ldd    #0
688E fd11ba      std    enc_before_y
6891 cc0000      ldd    #0
6894 fd11bc      std    enc_turns_zr
6897 cc0000      ldd    #0
689A fd11be      std    enc_now_zr
689D cc0000      ldd    #0
68A0 fd11c0      std    enc_before_zr
68A3 cc0000      ldd    #0
68A6 fd11c2      std    never_read_11C2
68A9 cc0000      ldd    #0
68AC fd11c4      std    never_read_11C4
68AF cc0000      ldd    #0
68B2 fd11c6      std    never_read_11C6
68B5 cc0000      ldd    #0
68B8 fd11c8      std    never_read_11C8
68BB cc0000      ldd    #0
68BE fd11ca      std    never_read_11CA
68C1 cc0000      ldd    #0
68C4 fd11cc      std    never_read_11CC
68C7 8600        lda    #0
68C9 b71104      sta    control_copy
68CC b61104      lda    control_copy
68CF b70e0e      sta    CONTROL
68D2 b6110e      lda    extra_board_fitted
68D5 8100        cmpa   #0
68D7 10270014    lbeq   $68ef
68DB b61130      lda    third_axis_type
68DE 8103        cmpa   #3
68E0 1026000b    lbne   $68ef
68E4 8600        lda    #0
68E6 b71105      sta    control2_copy
68E9 b61105      lda    control2_copy
68EC b70e1e      sta    CONTROL_2
L68EF:
68EF 8600        lda    #0
68F1 b71179      sta    never_read_1179
68F4 8600        lda    #0
68F6 b7117f      sta    never_read_drive_on
68F9 8603        lda    #3
68FB b71180      sta    xy_range
68FE cc0003      ldd    #3
6901 fd2df1      std    automag_range
6904 cc0004      ldd    #4
6907 fd11ee      std    start_speed
690A 8600        lda    #0
690C b71185      sta    show_4_decimals
690F 860f        lda    #15
6911 b71121      sta    baud_index
6914 8600        lda    #0
6916 b71186      sta    power_toggle
6919 8600        lda    #0
691B b71187      sta    never_read_1187
691E 8600        lda    #0
6920 b7118d      sta    never_read_118D
6923 8600        lda    #0
6925 b72d70      sta    no_blink
6928 cc0000      ldd    #0
692B fd2dcd      std    blink_counter
692E cc2d8e      ldd    #11662             ; random_seed_hi
6931 dd02        std    $02                ; temp_b
6933 cc2b67      ldd    #11111
6936 ed9f1002    std    [temp_b]
693A cc2d90      ldd    #11664             ; random_seed_lo
693D dd02        std    $02                ; temp_b
693F cc3039      ldd    #12345
6942 ed9f1002    std    [temp_b]
6946 cc0000      ldd    #0
6949 fd2d92      std    never_read_2D92
694C cc0001      ldd    #1
694F fd2dcf      std    never_read_2DCF
6952 cc0002      ldd    #2
6955 fd2dd1      std    never_read_2DD1
6958 cc0001      ldd    #1
695B fd2dd5      std    never_read_2DD5
695E fc2dd5      ldd    never_read_2DD5
6961 fd2dd3      std    never_read_2DD3
6964 cc0000      ldd    #0
6967 fd2dd7      std    never_read_2DD7
696A cc000a      ldd    #10
696D fd2ddd      std    never_read_2DDD
6970 cc0005      ldd    #5
6973 fd2ddf      std    never_read_2DDF
6976 cc0005      ldd    #5
6979 fd2de1      std    never_read_2DE1
697C cc0016      ldd    #22
697F fd2de3      std    never_read_2DE3
6982 cc0000      ldd    #0
6985 fd2de9      std    hide_third_axis_name
6988 cc0003      ldd    #3
698B fd2deb      std    lcd_mark_argument
698E cc00af      ldd    #175
6991 fd2e77      std    zr_percent
6994 cc0002      ldd    #2
6997 fd2e79      std    zr_range
699A cc0001      ldd    #1
699D ed60        std    0, s
L699F:
699F ec60        ldd    0, s
69A1 10830002    cmpd   #2
69A5 102e001d    lbgt   $69c6
69A9 7e69b6      jmp    $69b6
L69AC:
69AC ec60        ldd    0, s
69AE c30001      addd   #1
69B1 ed60        std    0, s
69B3 7e699f      jmp    $699f
L69B6:
69B6 ec60        ldd    0, s
69B8 c3118e      addd   #4494              ; axis_wanted
69BB dd02        std    $02                ; temp_b
69BD 8601        lda    #1
69BF a79f1002    sta    [temp_b]
69C3 7e69ac      jmp    $69ac
L69C6:
69C6 cc0003      ldd    #3
69C9 ed60        std    0, s
L69CB:
69CB ec60        ldd    0, s
69CD 10830005    cmpd   #5
69D1 102e001d    lbgt   $69f2
69D5 7e69e2      jmp    $69e2
L69D8:
69D8 ec60        ldd    0, s
69DA c30001      addd   #1
69DD ed60        std    0, s
69DF 7e69cb      jmp    $69cb
L69E2:
69E2 ec60        ldd    0, s
69E4 c3118e      addd   #4494              ; axis_wanted
69E7 dd02        std    $02                ; temp_b
69E9 8600        lda    #0
69EB a79f1002    sta    [temp_b]
69EF 7e69d8      jmp    $69d8
L69F2:
69F2 cc0000      ldd    #0
69F5 ed60        std    0, s
L69F7:
69F7 ec60        ldd    0, s
69F9 10830040    cmpd   #64
69FD 102c001d    lbge   $6a1e
6A01 7e6a0e      jmp    $6a0e
L6A04:
6A04 ec60        ldd    0, s
6A06 c30001      addd   #1
6A09 ed60        std    0, s
6A0B 7e69f7      jmp    $69f7
L6A0E:
6A0E ec60        ldd    0, s
6A10 c32d1f      addd   #11551             ; never_read_2D1F
6A13 dd02        std    $02                ; temp_b
6A15 8600        lda    #0
6A17 a79f1002    sta    [temp_b]
6A1B 7e6a04      jmp    $6a04
L6A1E:
6A1E fc11e0      ldd    stage_model_number
6A21 10830007    cmpd   #7
6A25 10260008    lbne   $6a31
6A29 8601        lda    #1
6A2B b7117c      sta    special_type7
6A2E 7e6a36      jmp    $6a36
L6A31:
6A31 8600        lda    #0
6A33 b7117c      sta    special_type7
L6A36:
6A36 fc11e0      ldd    stage_model_number
6A39 10830008    cmpd   #8
6A3D 10260008    lbne   $6a49
6A41 8601        lda    #1
6A43 b71123      sta    special_type8
6A46 7e6a4e      jmp    $6a4e
L6A49:
6A49 8600        lda    #0
6A4B b71123      sta    special_type8
L6A4E:
6A4E fc11e0      ldd    stage_model_number
6A51 1083000a    cmpd   #10
6A55 10260008    lbne   $6a61
6A59 8601        lda    #1
6A5B b71199      sta    special_type10
6A5E 7e6a66      jmp    $6a66
L6A61:
6A61 8600        lda    #0
6A63 b71199      sta    special_type10
L6A66:
6A66 b6117c      lda    special_type7
6A69 8100        cmpa   #0
6A6B 10270005    lbeq   $6a74
6A6F 8601        lda    #1
6A71 b71186      sta    power_toggle
L6A74:
6A74 cc2d6b      ldd    #11627             ; never_read_2D6B
6A77 ed62        std    2, s
6A79 8628        lda    #40
6A7B 1f89        tfr    a, b
6A7D 1d          sex
6A7E 3406        pshs   a, b
6A80 ec64        ldd    4, s
6A82 3406        pshs   a, b
6A84 bd6773      jsr    check_byte_range
6A87 3264        leas   4, s
6A89 cc2d6d      ldd    #11629             ; never_read_2D6D
6A8C ed62        std    2, s
6A8E 8628        lda    #40
6A90 1f89        tfr    a, b
6A92 1d          sex
6A93 3406        pshs   a, b
6A95 ec64        ldd    4, s
6A97 3406        pshs   a, b
6A99 bd6773      jsr    check_byte_range
6A9C 3264        leas   4, s
6A9E cc11e8      ldd    #4584              ; speed_max_x
6AA1 ed62        std    2, s
6AA3 cc0096      ldd    #150
6AA6 3406        pshs   a, b
6AA8 ec64        ldd    4, s
6AAA 3406        pshs   a, b
6AAC bd6773      jsr    check_byte_range
6AAF 3264        leas   4, s
6AB1 cc11f0      ldd    #4592              ; speed_max_y
6AB4 ed62        std    2, s
6AB6 cc0096      ldd    #150
6AB9 3406        pshs   a, b
6ABB ec64        ldd    4, s
6ABD 3406        pshs   a, b
6ABF bd6773      jsr    check_byte_range
6AC2 3264        leas   4, s
6AC4 cc2d5f      ldd    #11615             ; never_read_2D5F
6AC7 ed62        std    2, s
6AC9 863c        lda    #60
6ACB 1f89        tfr    a, b
6ACD 1d          sex
6ACE 3406        pshs   a, b
6AD0 ec64        ldd    4, s
6AD2 3406        pshs   a, b
6AD4 bd6773      jsr    check_byte_range
6AD7 3264        leas   4, s
6AD9 cc2d63      ldd    #11619             ; never_read_2D63
6ADC ed62        std    2, s
6ADE cc00ff      ldd    #255
6AE1 3406        pshs   a, b
6AE3 ec64        ldd    4, s
6AE5 3406        pshs   a, b
6AE7 bd6773      jsr    check_byte_range
6AEA 3264        leas   4, s
6AEC cc2d61      ldd    #11617             ; never_read_2D61
6AEF ed62        std    2, s
6AF1 863c        lda    #60
6AF3 1f89        tfr    a, b
6AF5 1d          sex
6AF6 3406        pshs   a, b
6AF8 ec64        ldd    4, s
6AFA 3406        pshs   a, b
6AFC bd6773      jsr    check_byte_range
6AFF 3264        leas   4, s
6B01 cc2d65      ldd    #11621             ; never_read_2D65
6B04 ed62        std    2, s
6B06 cc00ff      ldd    #255
6B09 3406        pshs   a, b
6B0B ec64        ldd    4, s
6B0D 3406        pshs   a, b
6B0F bd6773      jsr    check_byte_range
6B12 3264        leas   4, s
6B14 cc2dbf      ldd    #11711             ; never_read_2DBF
6B17 ed62        std    2, s
6B19 8664        lda    #100
6B1B 1f89        tfr    a, b
6B1D 1d          sex
6B1E 3406        pshs   a, b
6B20 ec64        ldd    4, s
6B22 3406        pshs   a, b
6B24 bd6773      jsr    check_byte_range
6B27 3264        leas   4, s
6B29 cc2dc1      ldd    #11713             ; never_read_2DC1
6B2C ed62        std    2, s
6B2E 8664        lda    #100
6B30 1f89        tfr    a, b
6B32 1d          sex
6B33 3406        pshs   a, b
6B35 ec64        ldd    4, s
6B37 3406        pshs   a, b
6B39 bd6773      jsr    check_byte_range
6B3C 3264        leas   4, s
6B3E cc2dc3      ldd    #11715             ; never_read_2DC3
6B41 ed62        std    2, s
6B43 8664        lda    #100
6B45 1f89        tfr    a, b
6B47 1d          sex
6B48 3406        pshs   a, b
6B4A ec64        ldd    4, s
6B4C 3406        pshs   a, b
6B4E bd6773      jsr    check_byte_range
6B51 3264        leas   4, s
6B53 3264        leas   4, s
6B55 39          rts

; ---- irq_empty (6B56)  from nowhere
6B56 bd3100      jsr    save_temporaries
6B59 3260        leas   0, s
6B5B 3260        leas   0, s
6B5D 7e310c      jmp    $310c

; ---- read_encoders (6B60)  from 4148 86DD 9F3D
6B60 327c        leas   -4, s
6B62 fc0e02      ldd    ENC_X_HI
6B65 fd11b2      std    enc_now_x
6B68 b311b4      subd   enc_before_x
6B6B 1083f830    cmpd   #-2000
6B6F 102c0009    lbge   $6b7c
6B73 fc11b0      ldd    enc_turns_x
6B76 c30001      addd   #1
6B79 fd11b0      std    enc_turns_x
L6B7C:
6B7C fc11b2      ldd    enc_now_x
6B7F b311b4      subd   enc_before_x
6B82 108307d0    cmpd   #2000
6B86 102f0009    lble   $6b93
6B8A fc11b0      ldd    enc_turns_x
6B8D 830001      subd   #1
6B90 fd11b0      std    enc_turns_x
L6B93:
6B93 fc11b2      ldd    enc_now_x
6B96 fd11b4      std    enc_before_x
6B99 fc0e04      ldd    ENC_Y_HI
6B9C fd11b8      std    enc_now_y
6B9F b311ba      subd   enc_before_y
6BA2 1083f830    cmpd   #-2000
6BA6 102c0009    lbge   $6bb3
6BAA fc11b6      ldd    enc_turns_y
6BAD c30001      addd   #1
6BB0 fd11b6      std    enc_turns_y
L6BB3:
6BB3 fc11b8      ldd    enc_now_y
6BB6 b311ba      subd   enc_before_y
6BB9 108307d0    cmpd   #2000
6BBD 102f0009    lble   $6bca
6BC1 fc11b6      ldd    enc_turns_y
6BC4 830001      subd   #1
6BC7 fd11b6      std    enc_turns_y
L6BCA:
6BCA fc11b8      ldd    enc_now_y
6BCD fd11ba      std    enc_before_y
6BD0 fc0e0a      ldd    ENC_ZR_HI
6BD3 fd11be      std    enc_now_zr
6BD6 b311c0      subd   enc_before_zr
6BD9 1083f830    cmpd   #-2000
6BDD 102c0009    lbge   $6bea
6BE1 fc11bc      ldd    enc_turns_zr
6BE4 c30001      addd   #1
6BE7 fd11bc      std    enc_turns_zr
L6BEA:
6BEA fc11be      ldd    enc_now_zr
6BED b311c0      subd   enc_before_zr
6BF0 108307d0    cmpd   #2000
6BF4 102f0009    lble   $6c01
6BF8 fc11bc      ldd    enc_turns_zr
6BFB 830001      subd   #1
6BFE fd11bc      std    enc_turns_zr
L6C01:
6C01 fc11be      ldd    enc_now_zr
6C04 fd11c0      std    enc_before_zr
6C07 cc2d8e      ldd    #11662             ; random_seed_hi
6C0A 1f02        tfr    d, y
6C0C eca4        ldd    , y
6C0E c30001      addd   #1
6C11 eda4        std    , y
6C13 1f20        tfr    y, d
6C15 cc2d90      ldd    #11664             ; random_seed_lo
6C18 1f02        tfr    d, y
6C1A eca4        ldd    , y
6C1C 830001      subd   #1
6C1F eda4        std    , y
6C21 1f20        tfr    y, d
6C23 3264        leas   4, s
6C25 39          rts

; ---- unused_stop_and_flag (6C26)  from nowhere
6C26 3260        leas   0, s
6C28 bd967f      jsr    stop_all
6C2B 8601        lda    #1
6C2D b72d1c      sta    never_read_2D1C
6C30 3260        leas   0, s
6C32 39          rts

; ---- drive_enable (6C33)  from 763C 87A1 9D9F
6C33 327f        leas   -1, s
6C35 a663        lda    3, s
6C37 8100        cmpa   #0
6C39 1027000f    lbeq   $6c4c
6C3D c610        ldb    #16
6C3F b61104      lda    control_copy
6C42 d702        stb    $02                ; temp_b
6C44 9a02        ora    $02                ; temp_b
6C46 b71104      sta    control_copy
6C49 7e6c58      jmp    $6c58
L6C4C:
6C4C c6ef        ldb    #-17
6C4E b61104      lda    control_copy
6C51 d702        stb    $02                ; temp_b
6C53 9402        anda   $02                ; temp_b
6C55 b71104      sta    control_copy
L6C58:
6C58 b61104      lda    control_copy
6C5B b70e0e      sta    CONTROL
6C5E a663        lda    3, s
6C60 b7117f      sta    never_read_drive_on
6C63 3261        leas   1, s
6C65 39          rts

; ---- encoder_clear (6C66)  from 8CF2 9D4F 9DA7
6C66 327f        leas   -1, s
6C68 c67f        ldb    #127
6C6A b61104      lda    control_copy
6C6D d702        stb    $02                ; temp_b
6C6F 9402        anda   $02                ; temp_b
6C71 b71104      sta    control_copy
6C74 b70e0e      sta    CONTROL
6C77 cc0064      ldd    #100
6C7A 3406        pshs   a, b
6C7C bd396b      jsr    delay
6C7F 3262        leas   2, s
6C81 c680        ldb    #-128
6C83 b61104      lda    control_copy
6C86 d702        stb    $02                ; temp_b
6C88 9a02        ora    $02                ; temp_b
6C8A b71104      sta    control_copy
6C8D b70e0e      sta    CONTROL
6C90 cc0000      ldd    #0
6C93 fd11b0      std    enc_turns_x
6C96 cc0000      ldd    #0
6C99 fd11b2      std    enc_now_x
6C9C cc0000      ldd    #0
6C9F fd11b4      std    enc_before_x
6CA2 cc0000      ldd    #0
6CA5 fd11b6      std    enc_turns_y
6CA8 cc0000      ldd    #0
6CAB fd11b8      std    enc_now_y
6CAE cc0000      ldd    #0
6CB1 fd11ba      std    enc_before_y
6CB4 cc0000      ldd    #0
6CB7 fd11bc      std    enc_turns_zr
6CBA cc0000      ldd    #0
6CBD fd11be      std    enc_now_zr
6CC0 cc0000      ldd    #0
6CC3 fd11c0      std    enc_before_zr
6CC6 3261        leas   1, s
6CC8 39          rts

; ---- empty_routine (6CC9)  from 4E28 514C 544A 57F7 58B3 599C 5A1C 5A91 5B3D 5BF4 6CD3 6DC1
6CC9 3260        leas   0, s
6CCB 3260        leas   0, s
6CCD 39          rts

; ---- lcd_clear_all (6CCE)  from 3E50 55AA 5692 577A 62D6 64BC 662F 670D 8D7B 8EED
6CCE 3260        leas   0, s
6CD0 bd3c5b      jsr    lcd_clear
6CD3 bd6cc9      jsr    empty_routine
6CD6 3260        leas   0, s
6CD8 39          rts

; ---- xy_speed_range (6CD9)  from 6E26 79D5 87AD 9E67 9F26 9F32
6CD9 3278        leas   -8, s
6CDB cc0000      ldd    #0
6CDE ed62        std    2, s
6CE0 cc0000      ldd    #0
6CE3 ed60        std    0, s
6CE5 a66a        lda    10, s
6CE7 8163        cmpa   #99
6CE9 1026000a    lbne   $6cf7
6CED b61180      lda    xy_range
6CF0 4c          inca
6CF1 b71180      sta    xy_range
6CF4 7e6d1b      jmp    $6d1b
L6CF7:
6CF7 a66a        lda    10, s
6CF9 819d        cmpa   #-99
6CFB 1026000a    lbne   $6d09
6CFF b61180      lda    xy_range
6D02 4a          deca
6D03 b71180      sta    xy_range
6D06 7e6d1b      jmp    $6d1b
L6D09:
6D09 a66a        lda    10, s
6D0B 8100        cmpa   #0
6D0D 102d000a    lblt   $6d1b
6D11 a66a        lda    10, s
6D13 b71180      sta    xy_range
6D16 cc0001      ldd    #1
6D19 ed60        std    0, s
L6D1B:
6D1B ec62        ldd    2, s
6D1D dd02        std    $02                ; temp_b
6D1F b61180      lda    xy_range
6D22 1f89        tfr    a, b
6D24 1d          sex
6D25 109302      cmpd   $02                ; temp_b
6D28 102c0007    lbge   $6d33
6D2C ec62        ldd    2, s
6D2E 1f98        tfr    b, a
6D30 b71180      sta    xy_range
L6D33:
6D33 b61180      lda    xy_range
6D36 8103        cmpa   #3
6D38 102f0005    lble   $6d41
6D3C 8603        lda    #3
6D3E b71180      sta    xy_range
L6D41:
6D41 b61181      lda    automag_on
6D44 8100        cmpa   #0
6D46 1027002e    lbeq   $6d78
6D4A ec60        ldd    0, s
6D4C bda56f      jsr    not_int
6D4F 10830000    cmpd   #0
6D53 10270021    lbeq   $6d78
6D57 cc2e17      ldd    #11799             ; never_read_range_text
6D5A ed64        std    4, s
6D5C b61180      lda    xy_range
6D5F 1f89        tfr    a, b
6D61 1d          sex
6D62 58          lslb
6D63 49          rola
6D64 108eaa30    ldy    #-21968            ; RANGE_TEXTS
6D68 ecab        ldd    d, y
6D6A 3406        pshs   a, b
6D6C ec66        ldd    6, s
6D6E 3406        pshs   a, b
6D70 bd318e      jsr    f_from_text
6D73 3264        leas   4, s
6D75 7e6dc1      jmp    $6dc1
L6D78:
6D78 c69f        ldb    #-97
6D7A b61104      lda    control_copy
6D7D d702        stb    $02                ; temp_b
6D7F 9402        anda   $02                ; temp_b
6D81 a764        sta    4, s
6D83 b61180      lda    xy_range
6D86 1f89        tfr    a, b
6D88 1d          sex
6D89 108eaa17    ldy    #-21993            ; RANGE_BITS
6D8D a6ab        lda    d, y
6D8F a765        sta    5, s
6D91 a664        lda    4, s
6D93 ab65        adda   5, s
6D95 b71104      sta    control_copy
6D98 a66a        lda    10, s
6D9A 8102        cmpa   #2
6D9C 1026000f    lbne   $6daf
6DA0 c608        ldb    #8
6DA2 b61104      lda    control_copy
6DA5 d702        stb    $02                ; temp_b
6DA7 9a02        ora    $02                ; temp_b
6DA9 b71104      sta    control_copy
6DAC 7e6dbb      jmp    $6dbb
L6DAF:
6DAF c6f7        ldb    #-9
6DB1 b61104      lda    control_copy
6DB4 d702        stb    $02                ; temp_b
6DB6 9402        anda   $02                ; temp_b
6DB8 b71104      sta    control_copy
L6DBB:
6DBB b61104      lda    control_copy
6DBE b70e0e      sta    CONTROL
L6DC1:
6DC1 bd6cc9      jsr    empty_routine
6DC4 3268        leas   8, s
6DC6 39          rts

; ---- cmd_P_xy_range (6DC7)  from 9FC1
6DC7 327c        leas   -4, s
6DC9 bd3c5b      jsr    lcd_clear
6DCC ccaa38      ldd    #-21960            ; "  SPEED RANGE  1..3"
6DCF 3406        pshs   a, b
6DD1 bd3c76      jsr    lcd_line1
6DD4 3262        leas   2, s
6DD6 bd414e      jsr    wait_key
6DD9 b61100      lda    command
6DDC 8131        cmpa   #49
6DDE 102d0029    lblt   $6e0b
6DE2 b61100      lda    command
6DE5 8133        cmpa   #51
6DE7 102e0020    lbgt   $6e0b
6DEB cc2e17      ldd    #11799             ; never_read_range_text
6DEE ed60        std    0, s
6DF0 b61100      lda    command
6DF3 8030        suba   #48
6DF5 1f89        tfr    a, b
6DF7 1d          sex
6DF8 58          lslb
6DF9 49          rola
6DFA 108eaa30    ldy    #-21968            ; RANGE_TEXTS
6DFE ecab        ldd    d, y
6E00 3406        pshs   a, b
6E02 ec62        ldd    2, s
6E04 3406        pshs   a, b
6E06 bd318e      jsr    f_from_text
6E09 3264        leas   4, s
L6E0B:
6E0B b61100      lda    command
6E0E 8030        suba   #48
6E10 b71180      sta    xy_range
6E13 b61181      lda    automag_on
6E16 bda567      jsr    not_byte
6E19 8100        cmpa   #0
6E1B 1027000c    lbeq   $6e2b
6E1F b61100      lda    command
6E22 8030        suba   #48
6E24 3402        pshs   a
6E26 bd6cd9      jsr    xy_speed_range
6E29 3261        leas   1, s
L6E2B:
6E2B bd3ca0      jsr    lcd_blank_line1
6E2E bd6cc9      jsr    empty_routine
6E31 3264        leas   4, s
6E33 39          rts

; ---- cmd_d_z_range (6E34)  from 9F55
6E34 327e        leas   -2, s
6E36 bd3c5b      jsr    lcd_clear
6E39 ccaa52      ldd    #-21934            ; " ZSPEED RANGE  1..3"
6E3C 3406        pshs   a, b
6E3E bd3c76      jsr    lcd_line1
6E41 3262        leas   2, s
6E43 bd414e      jsr    wait_key
6E46 b61100      lda    command
6E49 8131        cmpa   #49
6E4B 102d001c    lblt   $6e6b
6E4F b61100      lda    command
6E52 8133        cmpa   #51
6E54 102e0013    lbgt   $6e6b
6E58 b61100      lda    command
6E5B 8031        suba   #49
6E5D 1f89        tfr    a, b
6E5F 1d          sex
6E60 58          lslb
6E61 49          rola
6E62 108eaa4c    ldy    #-21940            ; Z_PERCENT
6E66 ecab        ldd    d, y
6E68 fd2e77      std    zr_percent
L6E6B:
6E6B bd3ca0      jsr    lcd_blank_line1
6E6E 3262        leas   2, s
6E70 39          rts

; ---- cmd_l_r_range (6E71)  from 9F6D
6E71 327e        leas   -2, s
6E73 bd3c5b      jsr    lcd_clear
6E76 ccaa6c      ldd    #-21908            ; " RSPEED RANGE  1..3"
6E79 3406        pshs   a, b
6E7B bd3c76      jsr    lcd_line1
6E7E 3262        leas   2, s
6E80 bd414e      jsr    wait_key
6E83 b61100      lda    command
6E86 8131        cmpa   #49
6E88 102d001c    lblt   $6ea8
6E8C b61100      lda    command
6E8F 8133        cmpa   #51
6E91 102e0013    lbgt   $6ea8
6E95 b61100      lda    command
6E98 8031        suba   #49
6E9A 1f89        tfr    a, b
6E9C 1d          sex
6E9D 58          lslb
6E9E 49          rola
6E9F 108eaa66    ldy    #-21914            ; R_PERCENT
6EA3 ecab        ldd    d, y
6EA5 fd2e77      std    zr_percent
L6EA8:
6EA8 b61100      lda    command
6EAB 8030        suba   #48
6EAD 1f89        tfr    a, b
6EAF 1d          sex
6EB0 fd2e79      std    zr_range
6EB3 10830001    cmpd   #1
6EB7 1026000f    lbne   $6eca
6EBB c608        ldb    #8
6EBD b61104      lda    control_copy
6EC0 d702        stb    $02                ; temp_b
6EC2 9a02        ora    $02                ; temp_b
6EC4 b71104      sta    control_copy
6EC7 7e6ed6      jmp    $6ed6
L6ECA:
6ECA c6f7        ldb    #-9
6ECC b61104      lda    control_copy
6ECF d702        stb    $02                ; temp_b
6ED1 9402        anda   $02                ; temp_b
6ED3 b71104      sta    control_copy
L6ED6:
6ED6 b61104      lda    control_copy
6ED9 b70e0e      sta    CONTROL
6EDC bd3ca0      jsr    lcd_blank_line1
6EDF 3262        leas   2, s
6EE1 39          rts

; ---- counts_to_position (6EE2)  from 46C3 4C55 4D9B 4E36 5061 515A 535F 5553 5665 574D 5782 57FF
6EE2 327c        leas   -4, s
6EE4 cc188c      ldd    #6284              ; counts_per_turn
6EE7 dd02        std    $02                ; temp_b
6EE9 fc11b0      ldd    enc_turns_x
6EEC bd31c6      jsr    f_from_int
6EEF bd3137      jsr    f_mul
6EF2 dd02        std    $02                ; temp_b
6EF4 1f40        tfr    s, d
6EF6 c30000      addd   #0
6EF9 bd31a9      jsr    f_store
6EFC fc11b2      ldd    enc_now_x
6EFF dd02        std    $02                ; temp_b
6F01 bd31db      jsr    f_from_int_second
6F04 1f40        tfr    s, d
6F06 c30000      addd   #0
6F09 bd3115      jsr    f_add
6F0C dd02        std    $02                ; temp_b
6F0E cc179c      ldd    #6044              ; work_float
6F11 bd31a9      jsr    f_store
6F14 cc12c8      ldd    #4808              ; mm_per_count_x
6F17 dd02        std    $02                ; temp_b
6F19 cc179c      ldd    #6044              ; work_float
6F1C bd3137      jsr    f_mul
6F1F dd02        std    $02                ; temp_b
6F21 cc12a8      ldd    #4776              ; raw_x
6F24 bd31a9      jsr    f_store
6F27 cc188c      ldd    #6284              ; counts_per_turn
6F2A dd02        std    $02                ; temp_b
6F2C fc11b6      ldd    enc_turns_y
6F2F bd31c6      jsr    f_from_int
6F32 bd3137      jsr    f_mul
6F35 dd02        std    $02                ; temp_b
6F37 1f40        tfr    s, d
6F39 c30000      addd   #0
6F3C bd31a9      jsr    f_store
6F3F fc11b8      ldd    enc_now_y
6F42 dd02        std    $02                ; temp_b
6F44 bd31db      jsr    f_from_int_second
6F47 1f40        tfr    s, d
6F49 c30000      addd   #0
6F4C bd3115      jsr    f_add
6F4F dd02        std    $02                ; temp_b
6F51 cc179c      ldd    #6044              ; work_float
6F54 bd31a9      jsr    f_store
6F57 cc12cc      ldd    #4812              ; mm_per_count_y
6F5A dd02        std    $02                ; temp_b
6F5C cc179c      ldd    #6044              ; work_float
6F5F bd3137      jsr    f_mul
6F62 dd02        std    $02                ; temp_b
6F64 cc12ac      ldd    #4780              ; raw_y
6F67 bd31a9      jsr    f_store
6F6A cc188c      ldd    #6284              ; counts_per_turn
6F6D dd02        std    $02                ; temp_b
6F6F fc11bc      ldd    enc_turns_zr
6F72 bd31c6      jsr    f_from_int
6F75 bd3137      jsr    f_mul
6F78 dd02        std    $02                ; temp_b
6F7A 1f40        tfr    s, d
6F7C c30000      addd   #0
6F7F bd31a9      jsr    f_store
6F82 fc11be      ldd    enc_now_zr
6F85 dd02        std    $02                ; temp_b
6F87 bd31db      jsr    f_from_int_second
6F8A 1f40        tfr    s, d
6F8C c30000      addd   #0
6F8F bd3115      jsr    f_add
6F92 dd02        std    $02                ; temp_b
6F94 cc179c      ldd    #6044              ; work_float
6F97 bd31a9      jsr    f_store
6F9A cc12d8      ldd    #4824              ; mm_per_count_z
6F9D dd02        std    $02                ; temp_b
6F9F cc179c      ldd    #6044              ; work_float
6FA2 bd3137      jsr    f_mul
6FA5 dd02        std    $02                ; temp_b
6FA7 cc12b0      ldd    #4784              ; raw_zr
6FAA bd31a9      jsr    f_store
6FAD b611a0      lda    invert_x
6FB0 8100        cmpa   #0
6FB2 1027000e    lbeq   $6fc4
6FB6 cc12a8      ldd    #4776              ; raw_x
6FB9 bd3165      jsr    f_neg
6FBC dd02        std    $02                ; temp_b
6FBE cc12a8      ldd    #4776              ; raw_x
6FC1 bd31a9      jsr    f_store
L6FC4:
6FC4 b611a1      lda    invert_y
6FC7 8100        cmpa   #0
6FC9 1027000e    lbeq   $6fdb
6FCD cc12ac      ldd    #4780              ; raw_y
6FD0 bd3165      jsr    f_neg
6FD3 dd02        std    $02                ; temp_b
6FD5 cc12ac      ldd    #4780              ; raw_y
6FD8 bd31a9      jsr    f_store
L6FDB:
6FDB b611a2      lda    invert_z
6FDE 8100        cmpa   #0
6FE0 1027000e    lbeq   $6ff2
6FE4 cc12b0      ldd    #4784              ; raw_zr
6FE7 bd3165      jsr    f_neg
6FEA dd02        std    $02                ; temp_b
6FEC cc12b0      ldd    #4784              ; raw_zr
6FEF bd31a9      jsr    f_store
L6FF2:
6FF2 b61130      lda    third_axis_type
6FF5 8102        cmpa   #2
6FF7 10260071    lbne   $706c
6FFB cc188c      ldd    #6284              ; counts_per_turn
6FFE dd02        std    $02                ; temp_b
7000 fc11bc      ldd    enc_turns_zr
7003 bd31c6      jsr    f_from_int
7006 bd3137      jsr    f_mul
7009 dd02        std    $02                ; temp_b
700B 1f40        tfr    s, d
700D c30000      addd   #0
7010 bd31a9      jsr    f_store
7013 fc11be      ldd    enc_now_zr
7016 dd02        std    $02                ; temp_b
7018 bd31db      jsr    f_from_int_second
701B 1f40        tfr    s, d
701D c30000      addd   #0
7020 bd3115      jsr    f_add
7023 dd02        std    $02                ; temp_b
7025 cc179c      ldd    #6044              ; work_float
7028 bd31a9      jsr    f_store
702B b611a3      lda    invert_r
702E 8100        cmpa   #0
7030 1027000e    lbeq   $7042
7034 cc179c      ldd    #6044              ; work_float
7037 bd3165      jsr    f_neg
703A dd02        std    $02                ; temp_b
703C cc179c      ldd    #6044              ; work_float
703F bd31a9      jsr    f_store
L7042:
7042 cc12bc      ldd    #4796              ; degree_step
7045 dd02        std    $02                ; temp_b
7047 cc179c      ldd    #6044              ; work_float
704A bd3137      jsr    f_mul
704D dd02        std    $02                ; temp_b
704F 1f40        tfr    s, d
7051 c30000      addd   #0
7054 bd31a9      jsr    f_store
7057 cc18cc      ldd    #6348              ; r_factor
705A dd02        std    $02                ; temp_b
705C 1f40        tfr    s, d
705E c30000      addd   #0
7061 bd3154      jsr    f_div
7064 dd02        std    $02                ; temp_b
7066 cc12b0      ldd    #4784              ; raw_zr
7069 bd31a9      jsr    f_store
L706C:
706C cc183c      ldd    #6204              ; offset_x
706F dd02        std    $02                ; temp_b
7071 cc12a8      ldd    #4776              ; raw_x
7074 bd3126      jsr    f_sub
7077 dd02        std    $02                ; temp_b
7079 cc125c      ldd    #4700              ; pos_x
707C bd31a9      jsr    f_store
707F cc1840      ldd    #6208              ; offset_y
7082 dd02        std    $02                ; temp_b
7084 cc12ac      ldd    #4780              ; raw_y
7087 bd3126      jsr    f_sub
708A dd02        std    $02                ; temp_b
708C cc126c      ldd    #4716              ; pos_y
708F bd31a9      jsr    f_store
7092 cc1844      ldd    #6212              ; offset_zr
7095 dd02        std    $02                ; temp_b
7097 cc12b0      ldd    #4784              ; raw_zr
709A bd3126      jsr    f_sub
709D dd02        std    $02                ; temp_b
709F cc127c      ldd    #4732              ; pos_zr
70A2 bd31a9      jsr    f_store
70A5 b61130      lda    third_axis_type
70A8 8102        cmpa   #2
70AA 1026004a    lbne   $70f8
L70AE:
70AE cc1888      ldd    #6280              ; full_turn
70B1 dd02        std    $02                ; temp_b
70B3 cc127c      ldd    #4732              ; pos_zr
70B6 bd317b      jsr    f_compare
70B9 102f0016    lble   $70d3
70BD cc1888      ldd    #6280              ; full_turn
70C0 dd02        std    $02                ; temp_b
70C2 cc127c      ldd    #4732              ; pos_zr
70C5 bd3126      jsr    f_sub
70C8 dd02        std    $02                ; temp_b
70CA cc127c      ldd    #4732              ; pos_zr
70CD bd31a9      jsr    f_store
70D0 7e70ae      jmp    $70ae
L70D3:
70D3 cc17fc      ldd    #6140              ; f_zero
70D6 dd02        std    $02                ; temp_b
70D8 cc127c      ldd    #4732              ; pos_zr
70DB bd317b      jsr    f_compare
70DE 102c0016    lbge   $70f8
70E2 cc1888      ldd    #6280              ; full_turn
70E5 dd02        std    $02                ; temp_b
70E7 cc127c      ldd    #4732              ; pos_zr
70EA bd3115      jsr    f_add
70ED dd02        std    $02                ; temp_b
70EF cc127c      ldd    #4732              ; pos_zr
70F2 bd31a9      jsr    f_store
70F5 7e70d3      jmp    $70d3
L70F8:
70F8 3264        leas   4, s
70FA 39          rts

; ---- show_position (70FB)  from 733F 861A
70FB 327e        leas   -2, s
70FD b61185      lda    show_4_decimals
7100 8100        cmpa   #0
7102 10270012    lbeq   $7118
7106 cc0004      ldd    #4
7109 3406        pshs   a, b
710B cc0008      ldd    #8
710E 3406        pshs   a, b
7110 bd31a0      jsr    f_to_text
7113 3264        leas   4, s
7115 7e7142      jmp    $7142
L7118:
7118 b61199      lda    special_type10
711B 8100        cmpa   #0
711D 10270012    lbeq   $7133
7121 cc0003      ldd    #3
7124 3406        pshs   a, b
7126 cc0008      ldd    #8
7129 3406        pshs   a, b
712B bd31a0      jsr    f_to_text
712E 3264        leas   4, s
7130 7e7142      jmp    $7142
L7133:
7133 cc0003      ldd    #3
7136 3406        pshs   a, b
7138 cc0007      ldd    #7
713B 3406        pshs   a, b
713D bd31a0      jsr    f_to_text
7140 3264        leas   4, s
L7142:
7142 cc2e7f      ldd    #11903             ; near_ten_low
7145 dd02        std    $02                ; temp_b
7147 cc125c      ldd    #4700              ; pos_x
714A bd317b      jsr    f_compare
714D 102f0022    lble   $7173
7151 cc2e7b      ldd    #11899             ; near_ten_high
7154 dd02        std    $02                ; temp_b
7156 cc125c      ldd    #4700              ; pos_x
7159 bd317b      jsr    f_compare
715C 102c0013    lbge   $7173
7160 bd4699      jsr    text_ten_3_decimals
7163 cc0015      ldd    #21
7166 f32dc9      addd   column_shift_x
7169 3406        pshs   a, b
716B bd3b63      jsr    lcd_text_at
716E 3262        leas   2, s
7170 7e718b      jmp    $718b
L7173:
7173 cc125c      ldd    #4700              ; pos_x
7176 dd02        std    $02                ; temp_b
7178 cc1814      ldd    #6164              ; display_float
717B bd31a9      jsr    f_store
717E cc0015      ldd    #21
7181 f32dc9      addd   column_shift_x
7184 3406        pshs   a, b
7186 bd3e67      jsr    lcd_show_float
7189 3262        leas   2, s
L718B:
718B cc2e7f      ldd    #11903             ; near_ten_low
718E dd02        std    $02                ; temp_b
7190 cc126c      ldd    #4716              ; pos_y
7193 bd317b      jsr    f_compare
7196 102f0022    lble   $71bc
719A cc2e7b      ldd    #11899             ; near_ten_high
719D dd02        std    $02                ; temp_b
719F cc126c      ldd    #4716              ; pos_y
71A2 bd317b      jsr    f_compare
71A5 102c0013    lbge   $71bc
71A9 bd4699      jsr    text_ten_3_decimals
71AC cc001c      ldd    #28
71AF f32dc9      addd   column_shift_x
71B2 3406        pshs   a, b
71B4 bd3b63      jsr    lcd_text_at
71B7 3262        leas   2, s
71B9 7e71d4      jmp    $71d4
L71BC:
71BC cc126c      ldd    #4716              ; pos_y
71BF dd02        std    $02                ; temp_b
71C1 cc1814      ldd    #6164              ; display_float
71C4 bd31a9      jsr    f_store
71C7 cc001c      ldd    #28
71CA f32dcb      addd   column_shift_y
71CD 3406        pshs   a, b
71CF bd3e67      jsr    lcd_show_float
71D2 3262        leas   2, s
L71D4:
71D4 b61124      lda    keep_3_decimals
71D7 bda567      jsr    not_byte
71DA 8100        cmpa   #0
71DC 1027000f    lbeq   $71ef
71E0 cc0001      ldd    #1
71E3 3406        pshs   a, b
71E5 cc0005      ldd    #5
71E8 3406        pshs   a, b
71EA bd31a0      jsr    f_to_text
71ED 3264        leas   4, s
L71EF:
71EF fc11e2      ldd    axes_type
71F2 10830002    cmpd   #2
71F6 102d00e8    lblt   $72e2
71FA cc127c      ldd    #4732              ; pos_zr
71FD dd02        std    $02                ; temp_b
71FF cc1814      ldd    #6164              ; display_float
7202 bd31a9      jsr    f_store
7205 fc2de9      ldd    hide_third_axis_name
7208 bda56f      jsr    not_int
720B 10830000    cmpd   #0
720F 102700c5    lbeq   $72d8
7213 fc11e2      ldd    axes_type
7216 10830005    cmpd   #5
721A 102d00ba    lblt   $72d8
721E f6117e      ldb    shown_axis
7221 1d          sex
7222 dd02        std    $02                ; temp_b
7224 cc0000      ldd    #0
7227 9302        subd   $02                ; temp_b
7229 1027001e    lbeq   $724b
722D cc0001      ldd    #1
7230 9302        subd   $02                ; temp_b
7232 10270032    lbeq   $7268
7236 cc0002      ldd    #2
7239 9302        subd   $02                ; temp_b
723B 1027005f    lbeq   $729e
723F cc0003      ldd    #3
7242 9302        subd   $02                ; temp_b
7244 10270073    lbeq   $72bb
7248 16008d      lbra   $72d8
L724B:
724B cc127c      ldd    #4732              ; pos_zr
724E dd02        std    $02                ; temp_b
7250 cc1814      ldd    #6164              ; display_float
7253 bd31a9      jsr    f_store
7256 ccaa80      ldd    #-21888            ; "Z"
7259 3406        pshs   a, b
725B cc0013      ldd    #19
725E 3406        pshs   a, b
7260 bd3b63      jsr    lcd_text_at
7263 3264        leas   4, s
7265 7e72d8      jmp    $72d8
L7268:
7268 fc11e2      ldd    axes_type
726B 10830007    cmpd   #7
726F 1026000e    lbne   $7281
7273 cc127c      ldd    #4732              ; pos_zr
7276 dd02        std    $02                ; temp_b
7278 cc1814      ldd    #6164              ; display_float
727B bd31a9      jsr    f_store
727E 7e728c      jmp    $728c
L7281:
7281 cc128c      ldd    #4748              ; pos_r_second
7284 dd02        std    $02                ; temp_b
7286 cc1814      ldd    #6164              ; display_float
7289 bd31a9      jsr    f_store
L728C:
728C ccaa82      ldd    #-21886            ; "R"
728F 3406        pshs   a, b
7291 cc0013      ldd    #19
7294 3406        pshs   a, b
7296 bd3b63      jsr    lcd_text_at
7299 3264        leas   4, s
729B 7e72d8      jmp    $72d8
L729E:
729E cc1298      ldd    #4760              ; pos_axis5
72A1 dd02        std    $02                ; temp_b
72A3 cc1814      ldd    #6164              ; display_float
72A6 bd31a9      jsr    f_store
72A9 ccaa84      ldd    #-21884            ; "T"
72AC 3406        pshs   a, b
72AE cc0013      ldd    #19
72B1 3406        pshs   a, b
72B3 bd3b63      jsr    lcd_text_at
72B6 3264        leas   4, s
72B8 7e72d8      jmp    $72d8
L72BB:
72BB cc12a4      ldd    #4772              ; pos_fz
72BE dd02        std    $02                ; temp_b
72C0 cc1814      ldd    #6164              ; display_float
72C3 bd31a9      jsr    f_store
72C6 ccaa86      ldd    #-21882            ; "FZ"
72C9 3406        pshs   a, b
72CB cc0012      ldd    #18
72CE 3406        pshs   a, b
72D0 bd3b63      jsr    lcd_text_at
72D3 3264        leas   4, s
72D5 7e72d8      jmp    $72d8
L72D8:
72D8 cc0024      ldd    #36
72DB 3406        pshs   a, b
72DD bd3e67      jsr    lcd_show_float
72E0 3262        leas   2, s
L72E2:
72E2 b6110b      lda    move_running_display
72E5 8100        cmpa   #0
72E7 10270046    lbeq   $7331
72EB fc2dcd      ldd    blink_counter
72EE c30001      addd   #1
72F1 fd2dcd      std    blink_counter
72F4 b62d70      lda    no_blink
72F7 bda567      jsr    not_byte
72FA 8100        cmpa   #0
72FC 1027001a    lbeq   $731a
7300 fc2dcd      ldd    blink_counter
7303 10830004    cmpd   #4
7307 1026000f    lbne   $731a
730B ccaa89      ldd    #-21879            ; "    "
730E 3406        pshs   a, b
7310 cc0001      ldd    #1
7313 3406        pshs   a, b
7315 bd3b63      jsr    lcd_text_at
7318 3264        leas   4, s
L731A:
731A fc2dcd      ldd    blink_counter
731D 10830008    cmpd   #8
7321 10260009    lbne   $732e
7325 cc0000      ldd    #0
7328 fd2dcd      std    blink_counter
732B bd6cc9      jsr    empty_routine
L732E:
732E 7e7337      jmp    $7337
L7331:
7331 cc0000      ldd    #0
7334 fd2dcd      std    blink_counter
L7337:
7337 3262        leas   2, s
7339 39          rts

; ---- show_position_all (733A)  from 9EAA
733A 3260        leas   0, s
733C bd6ee2      jsr    counts_to_position
733F bd70fb      jsr    show_position
7342 3260        leas   0, s
7344 39          rts

; ---- unused_show_other_position (7345)  from nowhere
7345 327e        leas   -2, s
7347 b61199      lda    special_type10
734A 8100        cmpa   #0
734C 10270012    lbeq   $7362
7350 cc0003      ldd    #3
7353 3406        pshs   a, b
7355 cc0008      ldd    #8
7358 3406        pshs   a, b
735A bd31a0      jsr    f_to_text
735D 3264        leas   4, s
735F 7e7371      jmp    $7371
L7362:
7362 cc0003      ldd    #3
7365 3406        pshs   a, b
7367 cc0007      ldd    #7
736A 3406        pshs   a, b
736C bd31a0      jsr    f_to_text
736F 3264        leas   4, s
L7371:
7371 cc17a8      ldd    #6056              ; other_x
7374 dd02        std    $02                ; temp_b
7376 cc1814      ldd    #6164              ; display_float
7379 bd31a9      jsr    f_store
737C cc0015      ldd    #21
737F f32dc9      addd   column_shift_x
7382 3406        pshs   a, b
7384 bd3e67      jsr    lcd_show_float
7387 3262        leas   2, s
7389 cc17ac      ldd    #6060              ; other_y
738C dd02        std    $02                ; temp_b
738E cc1814      ldd    #6164              ; display_float
7391 bd31a9      jsr    f_store
7394 cc001c      ldd    #28
7397 f32dcb      addd   column_shift_y
739A 3406        pshs   a, b
739C bd3e67      jsr    lcd_show_float
739F 3262        leas   2, s
73A1 b61124      lda    keep_3_decimals
73A4 bda567      jsr    not_byte
73A7 8100        cmpa   #0
73A9 1027000f    lbeq   $73bc
73AD cc0001      ldd    #1
73B0 3406        pshs   a, b
73B2 cc0005      ldd    #5
73B5 3406        pshs   a, b
73B7 bd31a0      jsr    f_to_text
73BA 3264        leas   4, s
L73BC:
73BC fc11e2      ldd    axes_type
73BF 10830002    cmpd   #2
73C3 102d0015    lblt   $73dc
73C7 cc17b0      ldd    #6064              ; other_zr
73CA dd02        std    $02                ; temp_b
73CC cc1814      ldd    #6164              ; display_float
73CF bd31a9      jsr    f_store
73D2 cc0024      ldd    #36
73D5 3406        pshs   a, b
73D7 bd3e67      jsr    lcd_show_float
73DA 3262        leas   2, s
L73DC:
73DC 3262        leas   2, s
73DE 39          rts

; ---- load_tolerance_texts (73DF)  from 64B9 662C 9DBC
73DF 327a        leas   -6, s
73E1 b61177      lda    tolerance_set2
73E4 8100        cmpa   #0
73E6 10270046    lbeq   $7430
73EA cc0000      ldd    #0
73ED ed60        std    0, s
L73EF:
73EF ec60        ldd    0, s
73F1 10830004    cmpd   #4
73F5 102c0034    lbge   $742d
73F9 7e7406      jmp    $7406
L73FC:
73FC ec60        ldd    0, s
73FE c30001      addd   #1
7401 ed60        std    0, s
7403 7e73ef      jmp    $73ef
L7406:
7406 cc000a      ldd    #10
7409 dd02        std    $02                ; temp_b
740B ec60        ldd    0, s
740D bda45b      jsr    int_mul
7410 c32928      addd   #10536             ; tolerance_texts
7413 ed62        std    2, s
7415 ec60        ldd    0, s
7417 58          lslb
7418 49          rola
7419 108eaac7    ldy    #-21817            ; TOLERANCE_SET2
741D ecab        ldd    d, y
741F 3406        pshs   a, b
7421 ec64        ldd    4, s
7423 3406        pshs   a, b
7425 bd3f89      jsr    text_copy
7428 3264        leas   4, s
742A 7e73fc      jmp    $73fc
L742D:
742D 7e7511      jmp    $7511
L7430:
7430 b6117c      lda    special_type7
7433 8100        cmpa   #0
7435 10270046    lbeq   $747f
7439 cc0000      ldd    #0
743C ed60        std    0, s
L743E:
743E ec60        ldd    0, s
7440 10830004    cmpd   #4
7444 102c0034    lbge   $747c
7448 7e7455      jmp    $7455
L744B:
744B ec60        ldd    0, s
744D c30001      addd   #1
7450 ed60        std    0, s
7452 7e743e      jmp    $743e
L7455:
7455 cc000a      ldd    #10
7458 dd02        std    $02                ; temp_b
745A ec60        ldd    0, s
745C bda45b      jsr    int_mul
745F c32928      addd   #10536             ; tolerance_texts
7462 ed62        std    2, s
7464 ec60        ldd    0, s
7466 58          lslb
7467 49          rola
7468 108eaae6    ldy    #-21786            ; TOLERANCE_TYPE7
746C ecab        ldd    d, y
746E 3406        pshs   a, b
7470 ec64        ldd    4, s
7472 3406        pshs   a, b
7474 bd3f89      jsr    text_copy
7477 3264        leas   4, s
7479 7e744b      jmp    $744b
L747C:
747C 7e7511      jmp    $7511
L747F:
747F b61123      lda    special_type8
7482 8100        cmpa   #0
7484 10270046    lbeq   $74ce
7488 cc0000      ldd    #0
748B ed60        std    0, s
L748D:
748D ec60        ldd    0, s
748F 10830004    cmpd   #4
7493 102c0034    lbge   $74cb
7497 7e74a4      jmp    $74a4
L749A:
749A ec60        ldd    0, s
749C c30001      addd   #1
749F ed60        std    0, s
74A1 7e748d      jmp    $748d
L74A4:
74A4 cc000a      ldd    #10
74A7 dd02        std    $02                ; temp_b
74A9 ec60        ldd    0, s
74AB bda45b      jsr    int_mul
74AE c32928      addd   #10536             ; tolerance_texts
74B1 ed62        std    2, s
74B3 ec60        ldd    0, s
74B5 58          lslb
74B6 49          rola
74B7 108eab1c    ldy    #-21732            ; TOLERANCE_TYPE8
74BB ecab        ldd    d, y
74BD 3406        pshs   a, b
74BF ec64        ldd    4, s
74C1 3406        pshs   a, b
74C3 bd3f89      jsr    text_copy
74C6 3264        leas   4, s
74C8 7e749a      jmp    $749a
L74CB:
74CB 7e7511      jmp    $7511
L74CE:
74CE cc0000      ldd    #0
74D1 ed60        std    0, s
L74D3:
74D3 ec60        ldd    0, s
74D5 10830004    cmpd   #4
74D9 102c0034    lbge   $7511
74DD 7e74ea      jmp    $74ea
L74E0:
74E0 ec60        ldd    0, s
74E2 c30001      addd   #1
74E5 ed60        std    0, s
74E7 7e74d3      jmp    $74d3
L74EA:
74EA cc000a      ldd    #10
74ED dd02        std    $02                ; temp_b
74EF ec60        ldd    0, s
74F1 bda45b      jsr    int_mul
74F4 c32928      addd   #10536             ; tolerance_texts
74F7 ed62        std    2, s
74F9 ec60        ldd    0, s
74FB 58          lslb
74FC 49          rola
74FD 108eaaa5    ldy    #-21851            ; TOLERANCE_NORMAL
7501 ecab        ldd    d, y
7503 3406        pshs   a, b
7505 ec64        ldd    4, s
7507 3406        pshs   a, b
7509 bd3f89      jsr    text_copy
750C 3264        leas   4, s
750E 7e74e0      jmp    $74e0
L7511:
7511 3266        leas   6, s
7513 39          rts

; ---- move_axes (7514)  from 4BF6 4DD6 4E0C 4E20 50E4 5125 5139 53E2 5423 5437 57C6 57F2
7514 32e8c5      leas   -59, s
7517 8601        lda    #1
7519 b7112f      sta    never_read_move_active
751C cc0000      ldd    #0
751F ede81c      std    28, s
7522 fc2d98      ldd    type8_pulse_speed
7525 ed64        std    4, s
7527 cc0002      ldd    #2
752A ed62        std    2, s
752C cc001e      ldd    #30
752F ed60        std    0, s
7531 8600        lda    #0
7533 a7e832      sta    50, s
7536 a6e832      lda    50, s
7539 a7e833      sta    51, s
753C a7e834      sta    52, s
753F a7e835      sta    53, s
7542 a7e836      sta    54, s
7545 fc11ea      ldd    slow_down_slope
7548 ede812      std    18, s
754B ede814      std    20, s
754E ede816      std    22, s
7551 ede818      std    24, s
7554 ede81a      std    26, s
7557 b61123      lda    special_type8
755A 8100        cmpa   #0
755C 10270006    lbeq   $7566
7560 cc001e      ldd    #30
7563 ede814      std    20, s
L7566:
7566 cc12e4      ldd    #4836              ; mm_per_count_reference
7569 dd02        std    $02                ; temp_b
756B ece81a      ldd    26, s
756E bd31c6      jsr    f_from_int
7571 bd3137      jsr    f_mul
7574 dd02        std    $02                ; temp_b
7576 1f40        tfr    s, d
7578 c30037      addd   #55
757B bd31a9      jsr    f_store
757E cc12c8      ldd    #4808              ; mm_per_count_x
7581 dd02        std    $02                ; temp_b
7583 1f40        tfr    s, d
7585 c30037      addd   #55
7588 bd3154      jsr    f_div
758B dd02        std    $02                ; temp_b
758D cc179c      ldd    #6044              ; work_float
7590 bd31a9      jsr    f_store
7593 bd31e8      jsr    f_to_int
7596 ede81a      std    26, s
7599 cc12e4      ldd    #4836              ; mm_per_count_reference
759C dd02        std    $02                ; temp_b
759E ece818      ldd    24, s
75A1 bd31c6      jsr    f_from_int
75A4 bd3137      jsr    f_mul
75A7 dd02        std    $02                ; temp_b
75A9 1f40        tfr    s, d
75AB c30037      addd   #55
75AE bd31a9      jsr    f_store
75B1 cc12cc      ldd    #4812              ; mm_per_count_y
75B4 dd02        std    $02                ; temp_b
75B6 1f40        tfr    s, d
75B8 c30037      addd   #55
75BB bd3154      jsr    f_div
75BE dd02        std    $02                ; temp_b
75C0 cc179c      ldd    #6044              ; work_float
75C3 bd31a9      jsr    f_store
75C6 bd31e8      jsr    f_to_int
75C9 ede818      std    24, s
75CC cc12e4      ldd    #4836              ; mm_per_count_reference
75CF dd02        std    $02                ; temp_b
75D1 ece816      ldd    22, s
75D4 bd31c6      jsr    f_from_int
75D7 bd3137      jsr    f_mul
75DA dd02        std    $02                ; temp_b
75DC 1f40        tfr    s, d
75DE c30037      addd   #55
75E1 bd31a9      jsr    f_store
75E4 cc12d8      ldd    #4824              ; mm_per_count_z
75E7 dd02        std    $02                ; temp_b
75E9 1f40        tfr    s, d
75EB c30037      addd   #55
75EE bd3154      jsr    f_div
75F1 dd02        std    $02                ; temp_b
75F3 cc179c      ldd    #6044              ; work_float
75F6 bd31a9      jsr    f_store
75F9 bd31e8      jsr    f_to_int
75FC ede816      std    22, s
75FF ece83d      ldd    61, s
7602 10830001    cmpd   #1
7606 1026000e    lbne   $7618
760A b61130      lda    third_axis_type
760D 8101        cmpa   #1
760F 10260005    lbne   $7618
7613 8600        lda    #0
7615 b7117e      sta    shown_axis
L7618:
7618 fc11ee      ldd    start_speed
761B ede820      std    32, s
761E ede822      std    34, s
7621 ede824      std    36, s
7624 ede826      std    38, s
7627 ede828      std    40, s
762A b61180      lda    xy_range
762D 1f89        tfr    a, b
762F 1d          sex
7630 ede81e      std    30, s
7633 8601        lda    #1
7635 b7110b      sta    move_running_display
7638 8601        lda    #1
763A 3402        pshs   a
763C bd6c33      jsr    drive_enable
763F 3261        leas   1, s
7641 8600        lda    #0
7643 b71103      sta    abort_flag
7646 8600        lda    #0
7648 b72d1c      sta    never_read_2D1C
764B cc1258      ldd    #4696              ; tolerance_text_value
764E ede837      std    55, s
7651 cc000a      ldd    #10
7654 dd02        std    $02                ; temp_b
7656 cc0000      ldd    #0
7659 bda45b      jsr    int_mul
765C c32928      addd   #10536             ; tolerance_texts
765F 3406        pshs   a, b
7661 ece839      ldd    57, s
7664 3406        pshs   a, b
7666 bd318e      jsr    f_from_text
7669 3264        leas   4, s
766B cc1258      ldd    #4696              ; tolerance_text_value
766E dd02        std    $02                ; temp_b
7670 cc1860      ldd    #6240              ; tolerance_x
7673 bd31a9      jsr    f_store
7676 cc1258      ldd    #4696              ; tolerance_text_value
7679 dd02        std    $02                ; temp_b
767B cc1864      ldd    #6244              ; tolerance_y
767E bd31a9      jsr    f_store
7681 cc1258      ldd    #4696              ; tolerance_text_value
7684 dd02        std    $02                ; temp_b
7686 cc1868      ldd    #6248              ; tolerance_zr
7689 bd31a9      jsr    f_store
768C cc17fc      ldd    #6140              ; f_zero
768F dd02        std    $02                ; temp_b
7691 cc17bc      ldd    #6076              ; move_x
7694 bd317b      jsr    f_compare
7697 102f0016    lble   $76b1
769B cc1860      ldd    #6240              ; tolerance_x
769E dd02        std    $02                ; temp_b
76A0 cc17bc      ldd    #6076              ; move_x
76A3 bd3115      jsr    f_add
76A6 dd02        std    $02                ; temp_b
76A8 cc17bc      ldd    #6076              ; move_x
76AB bd31a9      jsr    f_store
76AE 7e76c4      jmp    $76c4
L76B1:
76B1 cc1860      ldd    #6240              ; tolerance_x
76B4 dd02        std    $02                ; temp_b
76B6 cc17bc      ldd    #6076              ; move_x
76B9 bd3126      jsr    f_sub
76BC dd02        std    $02                ; temp_b
76BE cc17bc      ldd    #6076              ; move_x
76C1 bd31a9      jsr    f_store
L76C4:
76C4 cc17fc      ldd    #6140              ; f_zero
76C7 dd02        std    $02                ; temp_b
76C9 cc17c0      ldd    #6080              ; move_y
76CC bd317b      jsr    f_compare
76CF 102f0016    lble   $76e9
76D3 cc1864      ldd    #6244              ; tolerance_y
76D6 dd02        std    $02                ; temp_b
76D8 cc17c0      ldd    #6080              ; move_y
76DB bd3115      jsr    f_add
76DE dd02        std    $02                ; temp_b
76E0 cc17c0      ldd    #6080              ; move_y
76E3 bd31a9      jsr    f_store
76E6 7e76fc      jmp    $76fc
L76E9:
76E9 cc1864      ldd    #6244              ; tolerance_y
76EC dd02        std    $02                ; temp_b
76EE cc17c0      ldd    #6080              ; move_y
76F1 bd3126      jsr    f_sub
76F4 dd02        std    $02                ; temp_b
76F6 cc17c0      ldd    #6080              ; move_y
76F9 bd31a9      jsr    f_store
L76FC:
76FC cc17fc      ldd    #6140              ; f_zero
76FF dd02        std    $02                ; temp_b
7701 cc17c4      ldd    #6084              ; move_zr
7704 bd317b      jsr    f_compare
7707 102f0016    lble   $7721
770B cc1258      ldd    #4696              ; tolerance_text_value
770E dd02        std    $02                ; temp_b
7710 cc17c4      ldd    #6084              ; move_zr
7713 bd3115      jsr    f_add
7716 dd02        std    $02                ; temp_b
7718 cc17c4      ldd    #6084              ; move_zr
771B bd31a9      jsr    f_store
771E 7e7734      jmp    $7734
L7721:
7721 cc1258      ldd    #4696              ; tolerance_text_value
7724 dd02        std    $02                ; temp_b
7726 cc17c4      ldd    #6084              ; move_zr
7729 bd3126      jsr    f_sub
772C dd02        std    $02                ; temp_b
772E cc17c4      ldd    #6084              ; move_zr
7731 bd31a9      jsr    f_store
L7734:
7734 b61130      lda    third_axis_type
7737 8102        cmpa   #2
7739 10260013    lbne   $7750
773D cc18a8      ldd    #6312              ; r_target_shift
7740 dd02        std    $02                ; temp_b
7742 cc17c4      ldd    #6084              ; move_zr
7745 bd3115      jsr    f_add
7748 dd02        std    $02                ; temp_b
774A cc17c4      ldd    #6084              ; move_zr
774D bd31a9      jsr    f_store
L7750:
7750 ece83d      ldd    61, s
7753 dd02        std    $02                ; temp_b
7755 cc0001      ldd    #1
7758 9302        subd   $02                ; temp_b
775A 10270015    lbeq   $7773
775E cc0002      ldd    #2
7761 9302        subd   $02                ; temp_b
7763 1027001b    lbeq   $7782
7767 cc0003      ldd    #3
776A 9302        subd   $02                ; temp_b
776C 10270033    lbeq   $77a3
7770 16003f      lbra   $77b2
L7773:
7773 cc0003      ldd    #3
7776 ede82e      std    46, s
7779 cc0003      ldd    #3
777C ede82c      std    44, s
777F 7e77b2      jmp    $77b2
L7782:
7782 cc0003      ldd    #3
7785 ede82e      std    46, s
7788 b6117c      lda    special_type7
778B 8100        cmpa   #0
778D 10270009    lbeq   $779a
7791 cc0000      ldd    #0
7794 ede82c      std    44, s
7797 7e77a0      jmp    $77a0
L779A:
779A cc0002      ldd    #2
779D ede82c      std    44, s
L77A0:
77A0 7e77b2      jmp    $77b2
L77A3:
77A3 cc0002      ldd    #2
77A6 ede82e      std    46, s
77A9 cc0002      ldd    #2
77AC ede82c      std    44, s
77AF 7e77b2      jmp    $77b2
L77B2:
77B2 ece82e      ldd    46, s
77B5 ede830      std    48, s
L77B8:
77B8 ece830      ldd    48, s
77BB 10a3e82c    cmpd   44, s
77BF 102d0fcc    lblt   $878f
77C3 7e77d2      jmp    $77d2
L77C6:
77C6 ece830      ldd    48, s
77C9 830001      subd   #1
77CC ede830      std    48, s
77CF 7e77b8      jmp    $77b8
L77D2:
77D2 cc1258      ldd    #4696              ; tolerance_text_value
77D5 ede837      std    55, s
77D8 cc000a      ldd    #10
77DB dd02        std    $02                ; temp_b
77DD ece830      ldd    48, s
77E0 bda45b      jsr    int_mul
77E3 c32928      addd   #10536             ; tolerance_texts
77E6 3406        pshs   a, b
77E8 ece839      ldd    57, s
77EB 3406        pshs   a, b
77ED bd318e      jsr    f_from_text
77F0 3264        leas   4, s
77F2 cc1258      ldd    #4696              ; tolerance_text_value
77F5 dd02        std    $02                ; temp_b
77F7 cc1860      ldd    #6240              ; tolerance_x
77FA bd31a9      jsr    f_store
77FD cc1258      ldd    #4696              ; tolerance_text_value
7800 dd02        std    $02                ; temp_b
7802 cc1864      ldd    #6244              ; tolerance_y
7805 bd31a9      jsr    f_store
7808 cc1258      ldd    #4696              ; tolerance_text_value
780B dd02        std    $02                ; temp_b
780D cc1868      ldd    #6248              ; tolerance_zr
7810 bd31a9      jsr    f_store
7813 fc11e6      ldd    speed_min
7816 ed68        std    8, s
7818 ed6a        std    10, s
781A ed6c        std    12, s
781C ed6e        std    14, s
781E ede810      std    16, s
7821 b61123      lda    special_type8
7824 8100        cmpa   #0
7826 10270019    lbeq   $7843
782A ece830      ldd    48, s
782D 10830002    cmpd   #2
7831 1026000e    lbne   $7843
7835 fc2d94      ldd    type8_min_speed
7838 ed68        std    8, s
783A ed6a        std    10, s
783C ed6c        std    12, s
783E ed6e        std    14, s
7840 ede810      std    16, s
L7843:
7843 ece830      ldd    48, s
7846 10830003    cmpd   #3
784A 1026000e    lbne   $785c
784E cc0032      ldd    #50
7851 dd02        std    $02                ; temp_b
7853 ece814      ldd    20, s
7856 bda4b7      jsr    int_div
7859 ede814      std    20, s
L785C:
785C ece830      ldd    48, s
785F 10830002    cmpd   #2
7863 1026001a    lbne   $7881
7867 cc0001      ldd    #1
786A dd02        std    $02                ; temp_b
786C ece814      ldd    20, s
786F bda45b      jsr    int_mul
7872 ede814      std    20, s
7875 fc11e8      ldd    speed_max_x
7878 ede828      std    40, s
787B fc11f0      ldd    speed_max_y
787E ede826      std    38, s
L7881:
7881 ece830      ldd    48, s
7884 10830003    cmpd   #3
7888 1026007e    lbne   $790a
788C cc12c8      ldd    #4808              ; mm_per_count_x
788F dd02        std    $02                ; temp_b
7891 cc1258      ldd    #4696              ; tolerance_text_value
7894 bd3137      jsr    f_mul
7897 dd02        std    $02                ; temp_b
7899 1f40        tfr    s, d
789B c30037      addd   #55
789E bd31a9      jsr    f_store
78A1 cc12e4      ldd    #4836              ; mm_per_count_reference
78A4 dd02        std    $02                ; temp_b
78A6 1f40        tfr    s, d
78A8 c30037      addd   #55
78AB bd3154      jsr    f_div
78AE dd02        std    $02                ; temp_b
78B0 cc1860      ldd    #6240              ; tolerance_x
78B3 bd31a9      jsr    f_store
78B6 cc12cc      ldd    #4812              ; mm_per_count_y
78B9 dd02        std    $02                ; temp_b
78BB cc1258      ldd    #4696              ; tolerance_text_value
78BE bd3137      jsr    f_mul
78C1 dd02        std    $02                ; temp_b
78C3 1f40        tfr    s, d
78C5 c30037      addd   #55
78C8 bd31a9      jsr    f_store
78CB cc12e4      ldd    #4836              ; mm_per_count_reference
78CE dd02        std    $02                ; temp_b
78D0 1f40        tfr    s, d
78D2 c30037      addd   #55
78D5 bd3154      jsr    f_div
78D8 dd02        std    $02                ; temp_b
78DA cc1864      ldd    #6244              ; tolerance_y
78DD bd31a9      jsr    f_store
78E0 cc12d8      ldd    #4824              ; mm_per_count_z
78E3 dd02        std    $02                ; temp_b
78E5 cc1258      ldd    #4696              ; tolerance_text_value
78E8 bd3137      jsr    f_mul
78EB dd02        std    $02                ; temp_b
78ED 1f40        tfr    s, d
78EF c30037      addd   #55
78F2 bd31a9      jsr    f_store
78F5 cc12e4      ldd    #4836              ; mm_per_count_reference
78F8 dd02        std    $02                ; temp_b
78FA 1f40        tfr    s, d
78FC c30037      addd   #55
78FF bd3154      jsr    f_div
7902 dd02        std    $02                ; temp_b
7904 cc1868      ldd    #6248              ; tolerance_zr
7907 bd31a9      jsr    f_store
L790A:
790A fc11e2      ldd    axes_type
790D 10830004    cmpd   #4
7911 10270009    lbeq   $791e
7915 b61130      lda    third_axis_type
7918 8102        cmpa   #2
791A 1026001d    lbne   $793b
L791E:
791E cc1868      ldd    #6248              ; tolerance_zr
7921 ede837      std    55, s
7924 ece830      ldd    48, s
7927 58          lslb
7928 49          rola
7929 108eaaff    ldy    #-21761            ; TOLERANCE_R
792D ecab        ldd    d, y
792F 3406        pshs   a, b
7931 ece839      ldd    57, s
7934 3406        pshs   a, b
7936 bd318e      jsr    f_from_text
7939 3264        leas   4, s
L793B:
793B fc11e2      ldd    axes_type
793E 10830004    cmpd   #4
7942 1026002a    lbne   $7970
7946 cc1804      ldd    #6148              ; f_two
7949 dd02        std    $02                ; temp_b
794B cc1868      ldd    #6248              ; tolerance_zr
794E bd3154      jsr    f_div
7951 dd02        std    $02                ; temp_b
7953 1f40        tfr    s, d
7955 c30037      addd   #55
7958 bd31a9      jsr    f_store
795B cc1804      ldd    #6148              ; f_two
795E dd02        std    $02                ; temp_b
7960 1f40        tfr    s, d
7962 c30037      addd   #55
7965 bd3154      jsr    f_div
7968 dd02        std    $02                ; temp_b
796A cc1868      ldd    #6248              ; tolerance_zr
796D bd31a9      jsr    f_store
L7970:
7970 b61130      lda    third_axis_type
7973 8103        cmpa   #3
7975 1026001d    lbne   $7996
7979 cc1904      ldd    #6404              ; tolerance_r_second
797C ede837      std    55, s
797F ece830      ldd    48, s
7982 58          lslb
7983 49          rola
7984 108eaaff    ldy    #-21761            ; TOLERANCE_R
7988 ecab        ldd    d, y
798A 3406        pshs   a, b
798C ece839      ldd    57, s
798F 3406        pshs   a, b
7991 bd318e      jsr    f_from_text
7994 3264        leas   4, s
L7996:
7996 b6110e      lda    extra_board_fitted
7999 8100        cmpa   #0
799B 1027002a    lbeq   $79c9
799F cc1804      ldd    #6148              ; f_two
79A2 dd02        std    $02                ; temp_b
79A4 cc1904      ldd    #6404              ; tolerance_r_second
79A7 bd3154      jsr    f_div
79AA dd02        std    $02                ; temp_b
79AC 1f40        tfr    s, d
79AE c30037      addd   #55
79B1 bd31a9      jsr    f_store
79B4 cc1804      ldd    #6148              ; f_two
79B7 dd02        std    $02                ; temp_b
79B9 1f40        tfr    s, d
79BB c30037      addd   #55
79BE bd3154      jsr    f_div
79C1 dd02        std    $02                ; temp_b
79C3 cc190c      ldd    #6412              ; tolerance_axis5
79C6 bd31a9      jsr    f_store
L79C9:
79C9 fc11f8      ldd    speed_max_axis5
79CC ed66        std    6, s
79CE ece830      ldd    48, s
79D1 1f98        tfr    b, a
79D3 3402        pshs   a
79D5 bd6cd9      jsr    xy_speed_range
79D8 3261        leas   1, s
L79DA:
79DA 7e79e0      jmp    $79e0
L79DD:
79DD 7e79da      jmp    $79da
L79E0:
79E0 ece81c      ldd    28, s
79E3 c30001      addd   #1
79E6 ede81c      std    28, s
79E9 cc125c      ldd    #4700              ; pos_x
79EC dd02        std    $02                ; temp_b
79EE cc18e8      ldd    #6376              ; pos_before_x
79F1 bd31a9      jsr    f_store
79F4 cc126c      ldd    #4716              ; pos_y
79F7 dd02        std    $02                ; temp_b
79F9 cc18ec      ldd    #6380              ; pos_before_y
79FC bd31a9      jsr    f_store
79FF cc127c      ldd    #4732              ; pos_zr
7A02 dd02        std    $02                ; temp_b
7A04 cc18f0      ldd    #6384              ; pos_before_zr
7A07 bd31a9      jsr    f_store
7A0A cc128c      ldd    #4748              ; pos_r_second
7A0D dd02        std    $02                ; temp_b
7A0F cc18f4      ldd    #6388              ; pos_before_r_second
7A12 bd31a9      jsr    f_store
7A15 cc1298      ldd    #4760              ; pos_axis5
7A18 dd02        std    $02                ; temp_b
7A1A cc18f8      ldd    #6392              ; pos_before_axis5
7A1D bd31a9      jsr    f_store
7A20 bd6ee2      jsr    counts_to_position
7A23 cc125c      ldd    #4700              ; pos_x
7A26 dd02        std    $02                ; temp_b
7A28 cc17bc      ldd    #6076              ; move_x
7A2B bd3126      jsr    f_sub
7A2E dd02        std    $02                ; temp_b
7A30 cc17d0      ldd    #6096              ; distance_x
7A33 bd31a9      jsr    f_store
7A36 8601        lda    #1
7A38 a7e836      sta    54, s
7A3B b611a0      lda    invert_x
7A3E 8100        cmpa   #0
7A40 10270007    lbeq   $7a4b
7A44 a6e836      lda    54, s
7A47 40          nega
7A48 a7e836      sta    54, s
L7A4B:
7A4B cc17fc      ldd    #6140              ; f_zero
7A4E dd02        std    $02                ; temp_b
7A50 cc17d0      ldd    #6096              ; distance_x
7A53 bd317b      jsr    f_compare
7A56 102c0015    lbge   $7a6f
7A5A cc17d0      ldd    #6096              ; distance_x
7A5D bd3165      jsr    f_neg
7A60 dd02        std    $02                ; temp_b
7A62 cc17d0      ldd    #6096              ; distance_x
7A65 bd31a9      jsr    f_store
7A68 a6e836      lda    54, s
7A6B 40          nega
7A6C a7e836      sta    54, s
L7A6F:
7A6F cc1878      ldd    #6264              ; f_ten
7A72 dd02        std    $02                ; temp_b
7A74 cc17d0      ldd    #6096              ; distance_x
7A77 bd317b      jsr    f_compare
7A7A 102f000b    lble   $7a89
7A7E cc1878      ldd    #6264              ; f_ten
7A81 dd02        std    $02                ; temp_b
7A83 cc17d0      ldd    #6096              ; distance_x
7A86 bd31a9      jsr    f_store
L7A89:
7A89 cc1860      ldd    #6240              ; tolerance_x
7A8C dd02        std    $02                ; temp_b
7A8E cc17d0      ldd    #6096              ; distance_x
7A91 bd317b      jsr    f_compare
7A94 102f010e    lble   $7ba6
7A98 f6111b      ldb    mask_sw_x_pos
7A9B b60e00      lda    LIMIT_SWITCHES
7A9E d702        stb    $02                ; temp_b
7AA0 9402        anda   $02                ; temp_b
7AA2 8100        cmpa   #0
7AA4 10270011    lbeq   $7ab9
7AA8 a6e836      lda    54, s
7AAB 8100        cmpa   #0
7AAD 102f0008    lble   $7ab9
7AB1 8600        lda    #0
7AB3 a7e836      sta    54, s
7AB6 7e7ad7      jmp    $7ad7
L7AB9:
7AB9 f6111a      ldb    mask_sw_x_neg
7ABC b60e00      lda    LIMIT_SWITCHES
7ABF d702        stb    $02                ; temp_b
7AC1 9402        anda   $02                ; temp_b
7AC3 8100        cmpa   #0
7AC5 1027000e    lbeq   $7ad7
7AC9 a6e836      lda    54, s
7ACC 8100        cmpa   #0
7ACE 102c0005    lbge   $7ad7
7AD2 8600        lda    #0
7AD4 a7e836      sta    54, s
L7AD7:
7AD7 ece81a      ldd    26, s
7ADA dd02        std    $02                ; temp_b
7ADC bd31db      jsr    f_from_int_second
7ADF cc17d0      ldd    #6096              ; distance_x
7AE2 bd3137      jsr    f_mul
7AE5 bd31e8      jsr    f_to_int
7AE8 ede82a      std    42, s
7AEB ece830      ldd    48, s
7AEE 10830002    cmpd   #2
7AF2 1026000e    lbne   $7b04
7AF6 cc000a      ldd    #10
7AF9 dd02        std    $02                ; temp_b
7AFB ece82a      ldd    42, s
7AFE bda45b      jsr    int_mul
7B01 ede82a      std    42, s
L7B04:
7B04 ece830      ldd    48, s
7B07 10830003    cmpd   #3
7B0B 10260015    lbne   $7b24
7B0F cc18e8      ldd    #6376              ; pos_before_x
7B12 dd02        std    $02                ; temp_b
7B14 cc125c      ldd    #4700              ; pos_x
7B17 bd317b      jsr    f_compare
7B1A 10260006    lbne   $7b24
7B1E fc11ee      ldd    start_speed
7B21 ede828      std    40, s
L7B24:
7B24 ece82a      ldd    42, s
7B27 10a3e810    cmpd   16, s
7B2B 102c0006    lbge   $7b35
7B2F ece810      ldd    16, s
7B32 ede82a      std    42, s
L7B35:
7B35 ece82a      ldd    42, s
7B38 10b311e8    cmpd   speed_max_x
7B3C 102f0006    lble   $7b46
7B40 fc11e8      ldd    speed_max_x
7B43 ede82a      std    42, s
L7B46:
7B46 ece82a      ldd    42, s
7B49 10a3e828    cmpd   40, s
7B4D 102f000f    lble   $7b60
7B51 ece828      ldd    40, s
7B54 ede82a      std    42, s
7B57 ece828      ldd    40, s
7B5A f311ec      addd   ramp_up_x
7B5D ede828      std    40, s
L7B60:
7B60 a6e836      lda    54, s
7B63 8100        cmpa   #0
7B65 10260008    lbne   $7b71
7B69 8600        lda    #0
7B6B b70e06      sta    DAC_X
7B6E 7e7ba3      jmp    $7ba3
L7B71:
7B71 a6e836      lda    54, s
7B74 8100        cmpa   #0
7B76 102f000f    lble   $7b89
7B7A c601        ldb    #1
7B7C b61104      lda    control_copy
7B7F d702        stb    $02                ; temp_b
7B81 9a02        ora    $02                ; temp_b
7B83 b71104      sta    control_copy
7B86 7e7b95      jmp    $7b95
L7B89:
7B89 c6fe        ldb    #-2
7B8B b61104      lda    control_copy
7B8E d702        stb    $02                ; temp_b
7B90 9402        anda   $02                ; temp_b
7B92 b71104      sta    control_copy
L7B95:
7B95 b61104      lda    control_copy
7B98 b70e0e      sta    CONTROL
7B9B ece82a      ldd    42, s
7B9E 1f98        tfr    b, a
7BA0 b70e06      sta    DAC_X
L7BA3:
7BA3 7e7bb0      jmp    $7bb0
L7BA6:
7BA6 8600        lda    #0
7BA8 b70e06      sta    DAC_X
7BAB 8600        lda    #0
7BAD a7e836      sta    54, s
L7BB0:
7BB0 cc126c      ldd    #4716              ; pos_y
7BB3 dd02        std    $02                ; temp_b
7BB5 cc17c0      ldd    #6080              ; move_y
7BB8 bd3126      jsr    f_sub
7BBB dd02        std    $02                ; temp_b
7BBD cc17d4      ldd    #6100              ; distance_y
7BC0 bd31a9      jsr    f_store
7BC3 8601        lda    #1
7BC5 a7e835      sta    53, s
7BC8 b611a1      lda    invert_y
7BCB 8100        cmpa   #0
7BCD 10270007    lbeq   $7bd8
7BD1 a6e835      lda    53, s
7BD4 40          nega
7BD5 a7e835      sta    53, s
L7BD8:
7BD8 cc17fc      ldd    #6140              ; f_zero
7BDB dd02        std    $02                ; temp_b
7BDD cc17d4      ldd    #6100              ; distance_y
7BE0 bd317b      jsr    f_compare
7BE3 102c0015    lbge   $7bfc
7BE7 cc17d4      ldd    #6100              ; distance_y
7BEA bd3165      jsr    f_neg
7BED dd02        std    $02                ; temp_b
7BEF cc17d4      ldd    #6100              ; distance_y
7BF2 bd31a9      jsr    f_store
7BF5 a6e835      lda    53, s
7BF8 40          nega
7BF9 a7e835      sta    53, s
L7BFC:
7BFC cc1878      ldd    #6264              ; f_ten
7BFF dd02        std    $02                ; temp_b
7C01 cc17d4      ldd    #6100              ; distance_y
7C04 bd317b      jsr    f_compare
7C07 102f000b    lble   $7c16
7C0B cc1878      ldd    #6264              ; f_ten
7C0E dd02        std    $02                ; temp_b
7C10 cc17d4      ldd    #6100              ; distance_y
7C13 bd31a9      jsr    f_store
L7C16:
7C16 cc1864      ldd    #6244              ; tolerance_y
7C19 dd02        std    $02                ; temp_b
7C1B cc17d4      ldd    #6100              ; distance_y
7C1E bd317b      jsr    f_compare
7C21 102f010c    lble   $7d31
7C25 f6111d      ldb    mask_sw_y_pos
7C28 b60e00      lda    LIMIT_SWITCHES
7C2B d702        stb    $02                ; temp_b
7C2D 9402        anda   $02                ; temp_b
7C2F 8100        cmpa   #0
7C31 10270011    lbeq   $7c46
7C35 a6e835      lda    53, s
7C38 8101        cmpa   #1
7C3A 10260008    lbne   $7c46
7C3E 8600        lda    #0
7C40 a7e835      sta    53, s
7C43 7e7c64      jmp    $7c64
L7C46:
7C46 f6111c      ldb    mask_sw_y_neg
7C49 b60e00      lda    LIMIT_SWITCHES
7C4C d702        stb    $02                ; temp_b
7C4E 9402        anda   $02                ; temp_b
7C50 8100        cmpa   #0
7C52 1027000e    lbeq   $7c64
7C56 a6e835      lda    53, s
7C59 81ff        cmpa   #-1
7C5B 10260005    lbne   $7c64
7C5F 8600        lda    #0
7C61 a7e835      sta    53, s
L7C64:
7C64 ece818      ldd    24, s
7C67 dd02        std    $02                ; temp_b
7C69 bd31db      jsr    f_from_int_second
7C6C cc17d4      ldd    #6100              ; distance_y
7C6F bd3137      jsr    f_mul
7C72 bd31e8      jsr    f_to_int
7C75 ede82a      std    42, s
7C78 ece830      ldd    48, s
7C7B 10830002    cmpd   #2
7C7F 1026000e    lbne   $7c91
7C83 cc000a      ldd    #10
7C86 dd02        std    $02                ; temp_b
7C88 ece82a      ldd    42, s
7C8B bda45b      jsr    int_mul
7C8E ede82a      std    42, s
L7C91:
7C91 ece830      ldd    48, s
7C94 10830003    cmpd   #3
7C98 10260015    lbne   $7cb1
7C9C cc18ec      ldd    #6380              ; pos_before_y
7C9F dd02        std    $02                ; temp_b
7CA1 cc126c      ldd    #4716              ; pos_y
7CA4 bd317b      jsr    f_compare
7CA7 10260006    lbne   $7cb1
7CAB fc11ee      ldd    start_speed
7CAE ede826      std    38, s
L7CB1:
7CB1 ece82a      ldd    42, s
7CB4 10a36e      cmpd   14, s
7CB7 102c0005    lbge   $7cc0
7CBB ec6e        ldd    14, s
7CBD ede82a      std    42, s
L7CC0:
7CC0 ece82a      ldd    42, s
7CC3 10b311f0    cmpd   speed_max_y
7CC7 102f0006    lble   $7cd1
7CCB fc11f0      ldd    speed_max_y
7CCE ede82a      std    42, s
L7CD1:
7CD1 ece82a      ldd    42, s
7CD4 10a3e826    cmpd   38, s
7CD8 102f000f    lble   $7ceb
7CDC ece826      ldd    38, s
7CDF ede82a      std    42, s
7CE2 ece826      ldd    38, s
7CE5 f31202      addd   ramp_up_y
7CE8 ede826      std    38, s
L7CEB:
7CEB a6e835      lda    53, s
7CEE 8100        cmpa   #0
7CF0 10260008    lbne   $7cfc
7CF4 8600        lda    #0
7CF6 b70e07      sta    DAC_Y
7CF9 7e7d2e      jmp    $7d2e
L7CFC:
7CFC a6e835      lda    53, s
7CFF 8100        cmpa   #0
7D01 102f000f    lble   $7d14
7D05 c602        ldb    #2
7D07 b61104      lda    control_copy
7D0A d702        stb    $02                ; temp_b
7D0C 9a02        ora    $02                ; temp_b
7D0E b71104      sta    control_copy
7D11 7e7d20      jmp    $7d20
L7D14:
7D14 c6fd        ldb    #-3
7D16 b61104      lda    control_copy
7D19 d702        stb    $02                ; temp_b
7D1B 9402        anda   $02                ; temp_b
7D1D b71104      sta    control_copy
L7D20:
7D20 b61104      lda    control_copy
7D23 b70e0e      sta    CONTROL
7D26 ece82a      ldd    42, s
7D29 1f98        tfr    b, a
7D2B b70e07      sta    DAC_Y
L7D2E:
7D2E 7e7d3b      jmp    $7d3b
L7D31:
7D31 8600        lda    #0
7D33 b70e07      sta    DAC_Y
7D36 8600        lda    #0
7D38 a7e835      sta    53, s
L7D3B:
7D3B c601        ldb    #1
7D3D b61130      lda    third_axis_type
7D40 d702        stb    $02                ; temp_b
7D42 9402        anda   $02                ; temp_b
7D44 8100        cmpa   #0
7D46 10270009    lbeq   $7d53
7D4A b61191      lda    axis_wanted_z
7D4D 8100        cmpa   #0
7D4F 10260026    lbne   $7d79
L7D53:
7D53 b61130      lda    third_axis_type
7D56 8102        cmpa   #2
7D58 10260009    lbne   $7d65
7D5C b61192      lda    axis_wanted_r
7D5F 8100        cmpa   #0
7D61 10260014    lbne   $7d79
L7D65:
7D65 fc11e2      ldd    axes_type
7D68 10830004    cmpd   #4
7D6C 1026030e    lbne   $807e
7D70 b61193      lda    axis_wanted_axis5
7D73 8100        cmpa   #0
7D75 10270305    lbeq   $807e
L7D79:
7D79 cc127c      ldd    #4732              ; pos_zr
7D7C dd02        std    $02                ; temp_b
7D7E cc17c4      ldd    #6084              ; move_zr
7D81 bd3126      jsr    f_sub
7D84 dd02        std    $02                ; temp_b
7D86 cc17d8      ldd    #6104              ; distance_zr
7D89 bd31a9      jsr    f_store
7D8C 8601        lda    #1
7D8E a7e834      sta    52, s
7D91 c601        ldb    #1
7D93 b61130      lda    third_axis_type
7D96 d702        stb    $02                ; temp_b
7D98 9402        anda   $02                ; temp_b
7D9A 8100        cmpa   #0
7D9C 10270010    lbeq   $7db0
7DA0 b611a2      lda    invert_z
7DA3 8100        cmpa   #0
7DA5 10270007    lbeq   $7db0
7DA9 a6e834      lda    52, s
7DAC 40          nega
7DAD a7e834      sta    52, s
L7DB0:
7DB0 b61130      lda    third_axis_type
7DB3 8102        cmpa   #2
7DB5 10260010    lbne   $7dc9
7DB9 b611a3      lda    invert_r
7DBC 8100        cmpa   #0
7DBE 10270007    lbeq   $7dc9
7DC2 a6e834      lda    52, s
7DC5 40          nega
7DC6 a7e834      sta    52, s
L7DC9:
7DC9 fc11e2      ldd    axes_type
7DCC 10830004    cmpd   #4
7DD0 10260010    lbne   $7de4
7DD4 b611a4      lda    invert_axis5
7DD7 8100        cmpa   #0
7DD9 10270007    lbeq   $7de4
7DDD a6e834      lda    52, s
7DE0 40          nega
7DE1 a7e834      sta    52, s
L7DE4:
7DE4 cc17fc      ldd    #6140              ; f_zero
7DE7 dd02        std    $02                ; temp_b
7DE9 cc17d8      ldd    #6104              ; distance_zr
7DEC bd317b      jsr    f_compare
7DEF 102c0015    lbge   $7e08
7DF3 cc17d8      ldd    #6104              ; distance_zr
7DF6 bd3165      jsr    f_neg
7DF9 dd02        std    $02                ; temp_b
7DFB cc17d8      ldd    #6104              ; distance_zr
7DFE bd31a9      jsr    f_store
7E01 a6e834      lda    52, s
7E04 40          nega
7E05 a7e834      sta    52, s
L7E08:
7E08 b61130      lda    third_axis_type
7E0B 8102        cmpa   #2
7E0D 10260043    lbne   $7e54
7E11 cc18c0      ldd    #6336              ; half_turn
7E14 dd02        std    $02                ; temp_b
7E16 cc17d8      ldd    #6104              ; distance_zr
7E19 bd317b      jsr    f_compare
7E1C 102f001a    lble   $7e3a
7E20 a6e834      lda    52, s
7E23 40          nega
7E24 a7e834      sta    52, s
7E27 cc17d8      ldd    #6104              ; distance_zr
7E2A dd02        std    $02                ; temp_b
7E2C cc1888      ldd    #6280              ; full_turn
7E2F bd3126      jsr    f_sub
7E32 dd02        std    $02                ; temp_b
7E34 cc17d8      ldd    #6104              ; distance_zr
7E37 bd31a9      jsr    f_store
L7E3A:
7E3A cc2e0b      ldd    #11787             ; f_hundred
7E3D dd02        std    $02                ; temp_b
7E3F cc17d8      ldd    #6104              ; distance_zr
7E42 bd317b      jsr    f_compare
7E45 102f000b    lble   $7e54
7E49 cc2e0b      ldd    #11787             ; f_hundred
7E4C dd02        std    $02                ; temp_b
7E4E cc17d8      ldd    #6104              ; distance_zr
7E51 bd31a9      jsr    f_store
L7E54:
7E54 cc1868      ldd    #6248              ; tolerance_zr
7E57 dd02        std    $02                ; temp_b
7E59 cc17d8      ldd    #6104              ; distance_zr
7E5C bd317b      jsr    f_compare
7E5F 102f0211    lble   $8074
7E63 ece830      ldd    48, s
7E66 10830003    cmpd   #3
7E6A 10260015    lbne   $7e83
7E6E cc18f0      ldd    #6384              ; pos_before_zr
7E71 dd02        std    $02                ; temp_b
7E73 cc127c      ldd    #4732              ; pos_zr
7E76 bd317b      jsr    f_compare
7E79 10260006    lbne   $7e83
7E7D fc11ee      ldd    start_speed
7E80 ede824      std    36, s
L7E83:
7E83 fc11e2      ldd    axes_type
7E86 10830004    cmpd   #4
7E8A 1026009f    lbne   $7f2d
7E8E f61128      ldb    mask_sw_z_pos
7E91 b60e00      lda    LIMIT_SWITCHES
7E94 d702        stb    $02                ; temp_b
7E96 9402        anda   $02                ; temp_b
7E98 8100        cmpa   #0
7E9A 10270011    lbeq   $7eaf
7E9E a6e834      lda    52, s
7EA1 8101        cmpa   #1
7EA3 10260008    lbne   $7eaf
7EA7 8600        lda    #0
7EA9 a7e834      sta    52, s
7EAC 7e7ecd      jmp    $7ecd
L7EAF:
7EAF f61129      ldb    mask_sw_z_neg
7EB2 b60e00      lda    LIMIT_SWITCHES
7EB5 d702        stb    $02                ; temp_b
7EB7 9402        anda   $02                ; temp_b
7EB9 8100        cmpa   #0
7EBB 1027000e    lbeq   $7ecd
7EBF a6e834      lda    52, s
7EC2 81ff        cmpa   #-1
7EC4 10260005    lbne   $7ecd
7EC8 8600        lda    #0
7ECA a7e834      sta    52, s
L7ECD:
7ECD ece812      ldd    18, s
7ED0 dd02        std    $02                ; temp_b
7ED2 bd31db      jsr    f_from_int_second
7ED5 cc17d8      ldd    #6104              ; distance_zr
7ED8 bd3137      jsr    f_mul
7EDB bd31e8      jsr    f_to_int
7EDE ede82a      std    42, s
7EE1 ece830      ldd    48, s
7EE4 10830002    cmpd   #2
7EE8 1026000e    lbne   $7efa
7EEC cc000a      ldd    #10
7EEF dd02        std    $02                ; temp_b
7EF1 ece82a      ldd    42, s
7EF4 bda45b      jsr    int_mul
7EF7 ede82a      std    42, s
L7EFA:
7EFA cc0014      ldd    #20
7EFD dd02        std    $02                ; temp_b
7EFF ece82a      ldd    42, s
7F02 bda4b7      jsr    int_div
7F05 ede837      std    55, s
7F08 cc18c8      ldd    #6344              ; axis5_factor
7F0B dd02        std    $02                ; temp_b
7F0D ece837      ldd    55, s
7F10 bd31c6      jsr    f_from_int
7F13 bd3137      jsr    f_mul
7F16 bd31e8      jsr    f_to_int
7F19 ede82a      std    42, s
7F1C 10b311f8    cmpd   speed_max_axis5
7F20 102f0006    lble   $7f2a
7F24 fc11f8      ldd    speed_max_axis5
7F27 ede82a      std    42, s
L7F2A:
7F2A 7e8003      jmp    $8003
L7F2D:
7F2D c601        ldb    #1
7F2F b61130      lda    third_axis_type
7F32 d702        stb    $02                ; temp_b
7F34 9402        anda   $02                ; temp_b
7F36 8100        cmpa   #0
7F38 10270080    lbeq   $7fbc
7F3C f61128      ldb    mask_sw_z_pos
7F3F b60e00      lda    LIMIT_SWITCHES
7F42 d702        stb    $02                ; temp_b
7F44 9402        anda   $02                ; temp_b
7F46 8100        cmpa   #0
7F48 10270011    lbeq   $7f5d
7F4C a6e834      lda    52, s
7F4F 8101        cmpa   #1
7F51 10260008    lbne   $7f5d
7F55 8600        lda    #0
7F57 a7e834      sta    52, s
7F5A 7e7f7b      jmp    $7f7b
L7F5D:
7F5D f61129      ldb    mask_sw_z_neg
7F60 b60e00      lda    LIMIT_SWITCHES
7F63 d702        stb    $02                ; temp_b
7F65 9402        anda   $02                ; temp_b
7F67 8100        cmpa   #0
7F69 1027000e    lbeq   $7f7b
7F6D a6e834      lda    52, s
7F70 81ff        cmpa   #-1
7F72 10260005    lbne   $7f7b
7F76 8600        lda    #0
7F78 a7e834      sta    52, s
L7F7B:
7F7B ece816      ldd    22, s
7F7E dd02        std    $02                ; temp_b
7F80 bd31db      jsr    f_from_int_second
7F83 cc17d8      ldd    #6104              ; distance_zr
7F86 bd3137      jsr    f_mul
7F89 bd31e8      jsr    f_to_int
7F8C ede82a      std    42, s
7F8F ece830      ldd    48, s
7F92 10830002    cmpd   #2
7F96 1026000e    lbne   $7fa8
7F9A cc0014      ldd    #20
7F9D dd02        std    $02                ; temp_b
7F9F ece82a      ldd    42, s
7FA2 bda45b      jsr    int_mul
7FA5 ede82a      std    42, s
L7FA8:
7FA8 ece82a      ldd    42, s
7FAB 10b311f6    cmpd   speed_max_z
7FAF 102f0006    lble   $7fb9
7FB3 fc11f6      ldd    speed_max_z
7FB6 ede82a      std    42, s
L7FB9:
7FB9 7e8003      jmp    $8003
L7FBC:
7FBC b61130      lda    third_axis_type
7FBF 8102        cmpa   #2
7FC1 1026003e    lbne   $8003
7FC5 ece814      ldd    20, s
7FC8 dd02        std    $02                ; temp_b
7FCA bd31db      jsr    f_from_int_second
7FCD cc17d8      ldd    #6104              ; distance_zr
7FD0 bd3137      jsr    f_mul
7FD3 bd31e8      jsr    f_to_int
7FD6 ede82a      std    42, s
7FD9 ece830      ldd    48, s
7FDC 10830002    cmpd   #2
7FE0 1026000e    lbne   $7ff2
7FE4 cc0014      ldd    #20
7FE7 dd02        std    $02                ; temp_b
7FE9 ece82a      ldd    42, s
7FEC bda45b      jsr    int_mul
7FEF ede82a      std    42, s
L7FF2:
7FF2 ece82a      ldd    42, s
7FF5 10b311fa    cmpd   speed_max_r
7FF9 102f0006    lble   $8003
7FFD fc11fa      ldd    speed_max_r
8000 ede82a      std    42, s
L8003:
8003 ece82a      ldd    42, s
8006 10830002    cmpd   #2
800A 102c0006    lbge   $8014
800E cc0002      ldd    #2
8011 ede82a      std    42, s
L8014:
8014 ece82a      ldd    42, s
8017 10a3e824    cmpd   36, s
801B 102f000f    lble   $802e
801F ece824      ldd    36, s
8022 ede82a      std    42, s
8025 ece824      ldd    36, s
8028 f311f4      addd   ramp_up_zr
802B ede824      std    36, s
L802E:
802E a6e834      lda    52, s
8031 8100        cmpa   #0
8033 10260008    lbne   $803f
8037 8600        lda    #0
8039 b70e08      sta    DAC_ZR
803C 7e8071      jmp    $8071
L803F:
803F a6e834      lda    52, s
8042 8100        cmpa   #0
8044 102f000f    lble   $8057
8048 c604        ldb    #4
804A b61104      lda    control_copy
804D d702        stb    $02                ; temp_b
804F 9a02        ora    $02                ; temp_b
8051 b71104      sta    control_copy
8054 7e8063      jmp    $8063
L8057:
8057 c6fb        ldb    #-5
8059 b61104      lda    control_copy
805C d702        stb    $02                ; temp_b
805E 9402        anda   $02                ; temp_b
8060 b71104      sta    control_copy
L8063:
8063 b61104      lda    control_copy
8066 b70e0e      sta    CONTROL
8069 ece82a      ldd    42, s
806C 1f98        tfr    b, a
806E b70e08      sta    DAC_ZR
L8071:
8071 7e807e      jmp    $807e
L8074:
8074 8600        lda    #0
8076 b70e08      sta    DAC_ZR
8079 8600        lda    #0
807B a7e834      sta    52, s
L807E:
807E b61130      lda    third_axis_type
8081 8103        cmpa   #3
8083 102602d3    lbne   $835a
8087 b61192      lda    axis_wanted_r
808A 8100        cmpa   #0
808C 102702ca    lbeq   $835a
8090 cc128c      ldd    #4748              ; pos_r_second
8093 dd02        std    $02                ; temp_b
8095 cc17c8      ldd    #6088              ; move_r_second
8098 bd3126      jsr    f_sub
809B dd02        std    $02                ; temp_b
809D cc1900      ldd    #6400              ; distance_r_second
80A0 bd31a9      jsr    f_store
80A3 8601        lda    #1
80A5 a7e833      sta    51, s
80A8 b611a3      lda    invert_r
80AB 8100        cmpa   #0
80AD 10270007    lbeq   $80b8
80B1 a6e833      lda    51, s
80B4 40          nega
80B5 a7e833      sta    51, s
L80B8:
80B8 cc17fc      ldd    #6140              ; f_zero
80BB dd02        std    $02                ; temp_b
80BD cc1900      ldd    #6400              ; distance_r_second
80C0 bd317b      jsr    f_compare
80C3 102c0015    lbge   $80dc
80C7 cc1900      ldd    #6400              ; distance_r_second
80CA bd3165      jsr    f_neg
80CD dd02        std    $02                ; temp_b
80CF cc1900      ldd    #6400              ; distance_r_second
80D2 bd31a9      jsr    f_store
80D5 a6e833      lda    51, s
80D8 40          nega
80D9 a7e833      sta    51, s
L80DC:
80DC cc18c0      ldd    #6336              ; half_turn
80DF dd02        std    $02                ; temp_b
80E1 cc1900      ldd    #6400              ; distance_r_second
80E4 bd317b      jsr    f_compare
80E7 102f001a    lble   $8105
80EB a6e833      lda    51, s
80EE 40          nega
80EF a7e833      sta    51, s
80F2 cc1900      ldd    #6400              ; distance_r_second
80F5 dd02        std    $02                ; temp_b
80F7 cc1888      ldd    #6280              ; full_turn
80FA bd3126      jsr    f_sub
80FD dd02        std    $02                ; temp_b
80FF cc1900      ldd    #6400              ; distance_r_second
8102 bd31a9      jsr    f_store
L8105:
8105 cc1878      ldd    #6264              ; f_ten
8108 dd02        std    $02                ; temp_b
810A cc1900      ldd    #6400              ; distance_r_second
810D bd317b      jsr    f_compare
8110 102f000b    lble   $811f
8114 cc1878      ldd    #6264              ; f_ten
8117 dd02        std    $02                ; temp_b
8119 cc1900      ldd    #6400              ; distance_r_second
811C bd31a9      jsr    f_store
L811F:
811F cc1904      ldd    #6404              ; tolerance_r_second
8122 dd02        std    $02                ; temp_b
8124 cc1900      ldd    #6400              ; distance_r_second
8127 bd317b      jsr    f_compare
812A 102f01f9    lble   $8327
812E ece814      ldd    20, s
8131 dd02        std    $02                ; temp_b
8133 bd31db      jsr    f_from_int_second
8136 cc1900      ldd    #6400              ; distance_r_second
8139 bd3137      jsr    f_mul
813C bd31e8      jsr    f_to_int
813F ede82a      std    42, s
8142 ece830      ldd    48, s
8145 10830002    cmpd   #2
8149 1026000e    lbne   $815b
814D cc001e      ldd    #30
8150 dd02        std    $02                ; temp_b
8152 ece82a      ldd    42, s
8155 bda45b      jsr    int_mul
8158 ede82a      std    42, s
L815B:
815B cc0014      ldd    #20
815E dd02        std    $02                ; temp_b
8160 ece82a      ldd    42, s
8163 bda4b7      jsr    int_div
8166 ede837      std    55, s
8169 cc18cc      ldd    #6348              ; r_factor
816C dd02        std    $02                ; temp_b
816E ece837      ldd    55, s
8171 bd31c6      jsr    f_from_int
8174 bd3137      jsr    f_mul
8177 bd31e8      jsr    f_to_int
817A ede82a      std    42, s
817D ece830      ldd    48, s
8180 10830003    cmpd   #3
8184 10260021    lbne   $81a9
8188 b61123      lda    special_type8
818B bda567      jsr    not_byte
818E 8100        cmpa   #0
8190 10270015    lbeq   $81a9
8194 cc18f4      ldd    #6388              ; pos_before_r_second
8197 dd02        std    $02                ; temp_b
8199 cc128c      ldd    #4748              ; pos_r_second
819C bd317b      jsr    f_compare
819F 10260006    lbne   $81a9
81A3 fc11ee      ldd    start_speed
81A6 ede822      std    34, s
L81A9:
81A9 b61123      lda    special_type8
81AC 8100        cmpa   #0
81AE 10270016    lbeq   $81c8
81B2 cc18f4      ldd    #6388              ; pos_before_r_second
81B5 dd02        std    $02                ; temp_b
81B7 cc128c      ldd    #4748              ; pos_r_second
81BA bd317b      jsr    f_compare
81BD 10260007    lbne   $81c8
81C1 ec6a        ldd    10, s
81C3 c30001      addd   #1
81C6 ed6a        std    10, s
L81C8:
81C8 ece82a      ldd    42, s
81CB 10a36a      cmpd   10, s
81CE 102c0005    lbge   $81d7
81D2 ec6a        ldd    10, s
81D4 ede82a      std    42, s
L81D7:
81D7 ece82a      ldd    42, s
81DA 10b311fa    cmpd   speed_max_r
81DE 102f0006    lble   $81e8
81E2 fc11fa      ldd    speed_max_r
81E5 ede82a      std    42, s
L81E8:
81E8 ece82a      ldd    42, s
81EB 10a3e822    cmpd   34, s
81EF 102f000f    lble   $8202
81F3 ece822      ldd    34, s
81F6 ede82a      std    42, s
81F9 ece822      ldd    34, s
81FC f311fe      addd   ramp_up_r
81FF ede822      std    34, s
L8202:
8202 b6110e      lda    extra_board_fitted
8205 8100        cmpa   #0
8207 10270079    lbeq   $8284
820B b6117c      lda    special_type7
820E bda567      jsr    not_byte
8211 8100        cmpa   #0
8213 1027006d    lbeq   $8284
8217 a6e833      lda    51, s
821A 8100        cmpa   #0
821C 10260008    lbne   $8228
8220 8600        lda    #0
8222 b70e18      sta    DAC_AXIS5
8225 7e8281      jmp    $8281
L8228:
8228 a6e833      lda    51, s
822B 8100        cmpa   #0
822D 102f000f    lble   $8240
8231 c604        ldb    #4
8233 b61105      lda    control2_copy
8236 d702        stb    $02                ; temp_b
8238 9a02        ora    $02                ; temp_b
823A b71105      sta    control2_copy
823D 7e824c      jmp    $824c
L8240:
8240 c6fb        ldb    #-5
8242 b61105      lda    control2_copy
8245 d702        stb    $02                ; temp_b
8247 9402        anda   $02                ; temp_b
8249 b71105      sta    control2_copy
L824C:
824C b61105      lda    control2_copy
824F b70e1e      sta    CONTROL_2
8252 b61123      lda    special_type8
8255 8100        cmpa   #0
8257 1027001e    lbeq   $8279
825B b61180      lda    xy_range
825E 8102        cmpa   #2
8260 10260015    lbne   $8279
8264 ec64        ldd    4, s
8266 1f98        tfr    b, a
8268 b70e18      sta    DAC_AXIS5
826B ec6a        ldd    10, s
826D 3406        pshs   a, b
826F bd396b      jsr    delay
8272 3262        leas   2, s
8274 ec62        ldd    2, s
8276 ede82a      std    42, s
L8279:
8279 ece82a      ldd    42, s
827C 1f98        tfr    b, a
827E b70e18      sta    DAC_AXIS5
L8281:
8281 7e8324      jmp    $8324
L8284:
8284 b6117c      lda    special_type7
8287 8100        cmpa   #0
8289 1027002d    lbeq   $82ba
828D a6e833      lda    51, s
8290 8100        cmpa   #0
8292 102f000f    lble   $82a5
8296 c604        ldb    #4
8298 b61105      lda    control2_copy
829B d702        stb    $02                ; temp_b
829D 9a02        ora    $02                ; temp_b
829F b71105      sta    control2_copy
82A2 7e82b1      jmp    $82b1
L82A5:
82A5 c608        ldb    #8
82A7 b61105      lda    control2_copy
82AA d702        stb    $02                ; temp_b
82AC 9a02        ora    $02                ; temp_b
82AE b71105      sta    control2_copy
L82B1:
82B1 b61105      lda    control2_copy
82B4 b70e1e      sta    CONTROL_2
82B7 7e8324      jmp    $8324
L82BA:
82BA a6e833      lda    51, s
82BD 8100        cmpa   #0
82BF 10260008    lbne   $82cb
82C3 8600        lda    #0
82C5 b70e09      sta    DAC_AXIS4
82C8 7e8324      jmp    $8324
L82CB:
82CB a6e833      lda    51, s
82CE 8100        cmpa   #0
82D0 102f000f    lble   $82e3
82D4 c608        ldb    #8
82D6 b61104      lda    control_copy
82D9 d702        stb    $02                ; temp_b
82DB 9a02        ora    $02                ; temp_b
82DD b71104      sta    control_copy
82E0 7e82ef      jmp    $82ef
L82E3:
82E3 c6f7        ldb    #-9
82E5 b61104      lda    control_copy
82E8 d702        stb    $02                ; temp_b
82EA 9402        anda   $02                ; temp_b
82EC b71104      sta    control_copy
L82EF:
82EF b61104      lda    control_copy
82F2 b70e0e      sta    CONTROL
82F5 b61123      lda    special_type8
82F8 8100        cmpa   #0
82FA 1027001e    lbeq   $831c
82FE b61180      lda    xy_range
8301 8102        cmpa   #2
8303 10260015    lbne   $831c
8307 ec64        ldd    4, s
8309 1f98        tfr    b, a
830B b70e09      sta    DAC_AXIS4
830E ec6a        ldd    10, s
8310 3406        pshs   a, b
8312 bd396b      jsr    delay
8315 3262        leas   2, s
8317 ec62        ldd    2, s
8319 ede82a      std    42, s
L831C:
831C ece82a      ldd    42, s
831F 1f98        tfr    b, a
8321 b70e09      sta    DAC_AXIS4
L8324:
8324 7e835a      jmp    $835a
L8327:
8327 8600        lda    #0
8329 a7e833      sta    51, s
832C b6110e      lda    extra_board_fitted
832F 8100        cmpa   #0
8331 10270008    lbeq   $833d
8335 8600        lda    #0
8337 b70e18      sta    DAC_AXIS5
833A 7e8342      jmp    $8342
L833D:
833D 8600        lda    #0
833F b70e09      sta    DAC_AXIS4
L8342:
8342 b6117c      lda    special_type7
8345 8100        cmpa   #0
8347 1027000f    lbeq   $835a
834B c6f3        ldb    #-13
834D b61105      lda    control2_copy
8350 d702        stb    $02                ; temp_b
8352 9402        anda   $02                ; temp_b
8354 b71105      sta    control2_copy
8357 b70e1e      sta    CONTROL_2
L835A:
835A b61130      lda    third_axis_type
835D 8100        cmpa   #0
835F 102702b7    lbeq   $861a
8363 b6110e      lda    extra_board_fitted
8366 8100        cmpa   #0
8368 102702ae    lbeq   $861a
836C b61193      lda    axis_wanted_axis5
836F 8100        cmpa   #0
8371 102702a5    lbeq   $861a
8375 cc1298      ldd    #4760              ; pos_axis5
8378 dd02        std    $02                ; temp_b
837A cc17cc      ldd    #6092              ; move_axis5
837D bd3126      jsr    f_sub
8380 dd02        std    $02                ; temp_b
8382 cc1908      ldd    #6408              ; distance_axis5
8385 bd31a9      jsr    f_store
8388 8601        lda    #1
838A a7e832      sta    50, s
838D b611a4      lda    invert_axis5
8390 8100        cmpa   #0
8392 10270007    lbeq   $839d
8396 a6e832      lda    50, s
8399 40          nega
839A a7e832      sta    50, s
L839D:
839D cc17fc      ldd    #6140              ; f_zero
83A0 dd02        std    $02                ; temp_b
83A2 cc1908      ldd    #6408              ; distance_axis5
83A5 bd317b      jsr    f_compare
83A8 102c0015    lbge   $83c1
83AC cc1908      ldd    #6408              ; distance_axis5
83AF bd3165      jsr    f_neg
83B2 dd02        std    $02                ; temp_b
83B4 cc1908      ldd    #6408              ; distance_axis5
83B7 bd31a9      jsr    f_store
83BA a6e832      lda    50, s
83BD 40          nega
83BE a7e832      sta    50, s
L83C1:
83C1 cc1878      ldd    #6264              ; f_ten
83C4 dd02        std    $02                ; temp_b
83C6 cc1908      ldd    #6408              ; distance_axis5
83C9 bd317b      jsr    f_compare
83CC 102f000b    lble   $83db
83D0 cc1878      ldd    #6264              ; f_ten
83D3 dd02        std    $02                ; temp_b
83D5 cc1908      ldd    #6408              ; distance_axis5
83D8 bd31a9      jsr    f_store
L83DB:
83DB cc190c      ldd    #6412              ; tolerance_axis5
83DE dd02        std    $02                ; temp_b
83E0 cc1908      ldd    #6408              ; distance_axis5
83E3 bd317b      jsr    f_compare
83E6 102f0226    lble   $8610
83EA f61128      ldb    mask_sw_z_pos
83ED b60e10      lda    LIMIT_SWITCHES_2
83F0 d702        stb    $02                ; temp_b
83F2 9402        anda   $02                ; temp_b
83F4 8100        cmpa   #0
83F6 10270011    lbeq   $840b
83FA a6e832      lda    50, s
83FD 8101        cmpa   #1
83FF 10260008    lbne   $840b
8403 8600        lda    #0
8405 a7e832      sta    50, s
8408 7e8429      jmp    $8429
L840B:
840B f61129      ldb    mask_sw_z_neg
840E b60e10      lda    LIMIT_SWITCHES_2
8411 d702        stb    $02                ; temp_b
8413 9402        anda   $02                ; temp_b
8415 8100        cmpa   #0
8417 1027000e    lbeq   $8429
841B a6e832      lda    50, s
841E 81ff        cmpa   #-1
8420 10260005    lbne   $8429
8424 8600        lda    #0
8426 a7e832      sta    50, s
L8429:
8429 b611a4      lda    invert_axis5
842C 8100        cmpa   #0
842E 1027003d    lbeq   $846f
8432 a6e832      lda    50, s
8435 8100        cmpa   #0
8437 102c0014    lbge   $844f
843B cc2d0a      ldd    #11530             ; soft_max_axis5
843E dd02        std    $02                ; temp_b
8440 cc1298      ldd    #4760              ; pos_axis5
8443 bd317b      jsr    f_compare
8446 102f0005    lble   $844f
844A 8600        lda    #0
844C a7e832      sta    50, s
L844F:
844F a6e832      lda    50, s
8452 8100        cmpa   #0
8454 102f0014    lble   $846c
8458 cc2cf2      ldd    #11506             ; soft_min_axis5
845B dd02        std    $02                ; temp_b
845D cc1298      ldd    #4760              ; pos_axis5
8460 bd317b      jsr    f_compare
8463 102c0005    lbge   $846c
8467 8600        lda    #0
8469 a7e832      sta    50, s
L846C:
846C 7e84a9      jmp    $84a9
L846F:
846F a6e832      lda    50, s
8472 8100        cmpa   #0
8474 102f0014    lble   $848c
8478 cc2d0a      ldd    #11530             ; soft_max_axis5
847B dd02        std    $02                ; temp_b
847D cc1298      ldd    #4760              ; pos_axis5
8480 bd317b      jsr    f_compare
8483 102f0005    lble   $848c
8487 8600        lda    #0
8489 a7e832      sta    50, s
L848C:
848C a6e832      lda    50, s
848F 8100        cmpa   #0
8491 102c0014    lbge   $84a9
8495 cc2cf2      ldd    #11506             ; soft_min_axis5
8498 dd02        std    $02                ; temp_b
849A cc1298      ldd    #4760              ; pos_axis5
849D bd317b      jsr    f_compare
84A0 102c0005    lbge   $84a9
84A4 8600        lda    #0
84A6 a7e832      sta    50, s
L84A9:
84A9 b62daa      lda    stage_lock_fitted
84AC 8100        cmpa   #0
84AE 10270014    lbeq   $84c6
84B2 c680        ldb    #-128
84B4 b60e00      lda    LIMIT_SWITCHES
84B7 d702        stb    $02                ; temp_b
84B9 9402        anda   $02                ; temp_b
84BB 8100        cmpa   #0
84BD 10270005    lbeq   $84c6
84C1 8600        lda    #0
84C3 a7e832      sta    50, s
L84C6:
84C6 ece812      ldd    18, s
84C9 dd02        std    $02                ; temp_b
84CB bd31db      jsr    f_from_int_second
84CE cc1908      ldd    #6408              ; distance_axis5
84D1 bd3137      jsr    f_mul
84D4 bd31e8      jsr    f_to_int
84D7 ede82a      std    42, s
84DA ece830      ldd    48, s
84DD 10830002    cmpd   #2
84E1 1026000e    lbne   $84f3
84E5 cc001e      ldd    #30
84E8 dd02        std    $02                ; temp_b
84EA ece82a      ldd    42, s
84ED bda45b      jsr    int_mul
84F0 ede82a      std    42, s
L84F3:
84F3 cc0014      ldd    #20
84F6 dd02        std    $02                ; temp_b
84F8 ece82a      ldd    42, s
84FB bda4b7      jsr    int_div
84FE ede837      std    55, s
8501 cc18c8      ldd    #6344              ; axis5_factor
8504 dd02        std    $02                ; temp_b
8506 ece837      ldd    55, s
8509 bd31c6      jsr    f_from_int
850C bd3137      jsr    f_mul
850F bd31e8      jsr    f_to_int
8512 ede82a      std    42, s
8515 ece830      ldd    48, s
8518 10830003    cmpd   #3
851C 10260021    lbne   $8541
8520 b61123      lda    special_type8
8523 bda567      jsr    not_byte
8526 8100        cmpa   #0
8528 10270015    lbeq   $8541
852C cc18f8      ldd    #6392              ; pos_before_axis5
852F dd02        std    $02                ; temp_b
8531 cc1298      ldd    #4760              ; pos_axis5
8534 bd317b      jsr    f_compare
8537 10260006    lbne   $8541
853B fc11ee      ldd    start_speed
853E ede820      std    32, s
L8541:
8541 b61123      lda    special_type8
8544 8100        cmpa   #0
8546 10270016    lbeq   $8560
854A cc18f8      ldd    #6392              ; pos_before_axis5
854D dd02        std    $02                ; temp_b
854F cc1298      ldd    #4760              ; pos_axis5
8552 bd317b      jsr    f_compare
8555 10260007    lbne   $8560
8559 ec68        ldd    8, s
855B c30001      addd   #1
855E ed68        std    8, s
L8560:
8560 ece82a      ldd    42, s
8563 10a368      cmpd   8, s
8566 102c0005    lbge   $856f
856A ec68        ldd    8, s
856C ede82a      std    42, s
L856F:
856F ece82a      ldd    42, s
8572 10a366      cmpd   6, s
8575 102f0005    lble   $857e
8579 ec66        ldd    6, s
857B ede82a      std    42, s
L857E:
857E ece830      ldd    48, s
8581 10830003    cmpd   #3
8585 1026001a    lbne   $85a3
8589 ece82a      ldd    42, s
858C 10a3e820    cmpd   32, s
8590 102f000f    lble   $85a3
8594 ece820      ldd    32, s
8597 ede82a      std    42, s
859A ece820      ldd    32, s
859D f311fc      addd   ramp_up_axis5
85A0 ede820      std    32, s
L85A3:
85A3 a6e832      lda    50, s
85A6 8100        cmpa   #0
85A8 10260008    lbne   $85b4
85AC 8600        lda    #0
85AE b70e09      sta    DAC_AXIS4
85B1 7e860d      jmp    $860d
L85B4:
85B4 a6e832      lda    50, s
85B7 8100        cmpa   #0
85B9 102f000f    lble   $85cc
85BD c608        ldb    #8
85BF b61104      lda    control_copy
85C2 d702        stb    $02                ; temp_b
85C4 9a02        ora    $02                ; temp_b
85C6 b71104      sta    control_copy
85C9 7e85d8      jmp    $85d8
L85CC:
85CC c6f7        ldb    #-9
85CE b61104      lda    control_copy
85D1 d702        stb    $02                ; temp_b
85D3 9402        anda   $02                ; temp_b
85D5 b71104      sta    control_copy
L85D8:
85D8 b61104      lda    control_copy
85DB b70e0e      sta    CONTROL
85DE b61123      lda    special_type8
85E1 8100        cmpa   #0
85E3 1027001e    lbeq   $8605
85E7 b61180      lda    xy_range
85EA 8102        cmpa   #2
85EC 10260015    lbne   $8605
85F0 ec64        ldd    4, s
85F2 1f98        tfr    b, a
85F4 b70e09      sta    DAC_AXIS4
85F7 ec68        ldd    8, s
85F9 3406        pshs   a, b
85FB bd396b      jsr    delay
85FE 3262        leas   2, s
8600 ec62        ldd    2, s
8602 ede82a      std    42, s
L8605:
8605 ece82a      ldd    42, s
8608 1f98        tfr    b, a
860A b70e09      sta    DAC_AXIS4
L860D:
860D 7e861a      jmp    $861a
L8610:
8610 8600        lda    #0
8612 b70e09      sta    DAC_AXIS4
8615 8600        lda    #0
8617 a7e832      sta    50, s
L861A:
861A bd70fb      jsr    show_position
861D bd3ffe      jsr    get_key_or_serial
8620 f61100      ldb    command
8623 1d          sex
8624 dd02        std    $02                ; temp_b
8626 3410        pshs   x
8628 108eab24    ldy    #-21724            ; MOVE_KEYS
862C cc000f      ldd    #15
L862F:
862F aea1        ldx    , y++
8631 9c02        cmpx   $02                ; temp_b
8633 270a        beq    $863f
8635 830001      subd   #1
8638 26f5        bne    $862f
863A 3510        puls   x
863C 1600fc      lbra   $873b
L863F:
863F 53          comb
8640 43          coma
8641 c30010      addd   #16
8644 58          lslb
8645 49          rola
8646 c3ab42      addd   #-21694            ; MOVE_KEY_TARGETS
8649 1f02        tfr    d, y
864B 3510        puls   x
864D 6eb4        jmp    [, y]
L864F:
864F fc11e2      ldd    axes_type
8652 10830005    cmpd   #5
8656 102d006b    lblt   $86c5
865A b6117e      lda    shown_axis
865D 4c          inca
865E b7117e      sta    shown_axis
8661 fc11e2      ldd    axes_type
8664 10830008    cmpd   #8
8668 102e000e    lbgt   $867a
866C b6117e      lda    shown_axis
866F 8103        cmpa   #3
8671 10260005    lbne   $867a
8675 8600        lda    #0
8677 b7117e      sta    shown_axis
L867A:
867A fc11e2      ldd    axes_type
867D 10830005    cmpd   #5
8681 1026000e    lbne   $8693
8685 b6117e      lda    shown_axis
8688 8102        cmpa   #2
868A 10260005    lbne   $8693
868E 8600        lda    #0
8690 b7117e      sta    shown_axis
L8693:
8693 fc11e2      ldd    axes_type
8696 10830006    cmpd   #6
869A 1026000e    lbne   $86ac
869E b6117e      lda    shown_axis
86A1 8101        cmpa   #1
86A3 10260005    lbne   $86ac
86A7 8602        lda    #2
86A9 b7117e      sta    shown_axis
L86AC:
86AC fc11e2      ldd    axes_type
86AF 10830007    cmpd   #7
86B3 1026000e    lbne   $86c5
86B7 b6117e      lda    shown_axis
86BA 8100        cmpa   #0
86BC 10260005    lbne   $86c5
86C0 8601        lda    #1
86C2 b7117e      sta    shown_axis
L86C5:
86C5 7e873b      jmp    $873b
L86C8:
86C8 bd4a8a      jsr    cmd_H_status_xy
86CB 7e873b      jmp    $873b
L86CE:
86CE bd4b1b      jsr    cmd_c_status_z
86D1 7e873b      jmp    $873b
L86D4:
86D4 bd4b86      jsr    cmd_j_status_r
86D7 7e873b      jmp    $873b
L86DA:
86DA bd46c1      jsr    cmd_query_xy
86DD bd6b60      jsr    read_encoders
86E0 7e873b      jmp    $873b
L86E3:
86E3 bd4775      jsr    cmd_a_query_xyz
86E6 7e873b      jmp    $873b
L86E9:
86E9 bd4992      jsr    cmd_b_query_z
86EC 7e873b      jmp    $873b
L86EF:
86EF bd487c      jsr    cmd_h_query_xyr
86F2 7e873b      jmp    $873b
L86F5:
86F5 bd4a0e      jsr    cmd_i_query_r
86F8 7e873b      jmp    $873b
L86FB:
86FB bd9654      jsr    cmd_M_magnification
86FE 7e873b      jmp    $873b
L8701:
8701 8600        lda    #0
8703 a7e836      sta    54, s
8706 8600        lda    #0
8708 a7e835      sta    53, s
870B 8600        lda    #0
870D a7e834      sta    52, s
8710 8600        lda    #0
8712 a7e833      sta    51, s
8715 8600        lda    #0
8717 a7e832      sta    50, s
871A 8600        lda    #0
871C b70e06      sta    DAC_X
871F 8600        lda    #0
8721 b70e07      sta    DAC_Y
8724 8600        lda    #0
8726 b70e08      sta    DAC_ZR
8729 8600        lda    #0
872B b70e09      sta    DAC_AXIS4
872E 8600        lda    #0
8730 b70e18      sta    DAC_AXIS5
8733 8601        lda    #1
8735 b71103      sta    abort_flag
8738 7e873b      jmp    $873b
L873B:
873B a6e836      lda    54, s
873E b7110f      sta    dir_x
8741 a6e835      lda    53, s
8744 b71111      sta    dir_y
8747 a6e834      lda    52, s
874A b71126      sta    dir_zr
874D a6e836      lda    54, s
8750 8100        cmpa   #0
8752 10260027    lbne   $877d
8756 a6e835      lda    53, s
8759 8100        cmpa   #0
875B 1026001e    lbne   $877d
875F a6e834      lda    52, s
8762 8100        cmpa   #0
8764 10260015    lbne   $877d
8768 a6e833      lda    51, s
876B 8100        cmpa   #0
876D 1026000c    lbne   $877d
8771 a6e832      lda    50, s
8774 8100        cmpa   #0
8776 10260003    lbne   $877d
877A 7e8780      jmp    $8780
L877D:
877D 7e79dd      jmp    $79dd
L8780:
8780 b61103      lda    abort_flag
8783 8100        cmpa   #0
8785 10270003    lbeq   $878c
8789 7e878f      jmp    $878f
L878C:
878C 7e77c6      jmp    $77c6
L878F:
878F 8600        lda    #0
8791 b7110b      sta    move_running_display
8794 b6117c      lda    special_type7
8797 8100        cmpa   #0
8799 10270009    lbeq   $87a6
879D 8600        lda    #0
879F 3402        pshs   a
87A1 bd6c33      jsr    drive_enable
87A4 3261        leas   1, s
L87A6:
87A6 ece81e      ldd    30, s
87A9 1f98        tfr    b, a
87AB 3402        pshs   a
87AD bd6cd9      jsr    xy_speed_range
87B0 3261        leas   1, s
87B2 fc2e79      ldd    zr_range
87B5 10830001    cmpd   #1
87B9 1026000f    lbne   $87cc
87BD c608        ldb    #8
87BF b61104      lda    control_copy
87C2 d702        stb    $02                ; temp_b
87C4 9a02        ora    $02                ; temp_b
87C6 b71104      sta    control_copy
87C9 7e87d8      jmp    $87d8
L87CC:
87CC c6f7        ldb    #-9
87CE b61104      lda    control_copy
87D1 d702        stb    $02                ; temp_b
87D3 9402        anda   $02                ; temp_b
87D5 b71104      sta    control_copy
L87D8:
87D8 b61104      lda    control_copy
87DB b70e0e      sta    CONTROL
87DE 8600        lda    #0
87E0 b7112f      sta    never_read_move_active
87E3 32e83b      leas   59, s
87E6 39          rts

; ---- restore_position (87E7)  from 8CF5 9DAA
87E7 327c        leas   -4, s
87E9 cc125c      ldd    #4700              ; pos_x
87EC bd3165      jsr    f_neg
87EF dd02        std    $02                ; temp_b
87F1 cc183c      ldd    #6204              ; offset_x
87F4 bd31a9      jsr    f_store
87F7 cc126c      ldd    #4716              ; pos_y
87FA bd3165      jsr    f_neg
87FD dd02        std    $02                ; temp_b
87FF cc1840      ldd    #6208              ; offset_y
8802 bd31a9      jsr    f_store
8805 cc127c      ldd    #4732              ; pos_zr
8808 bd3165      jsr    f_neg
880B dd02        std    $02                ; temp_b
880D cc1844      ldd    #6212              ; offset_zr
8810 bd31a9      jsr    f_store
8813 cc128c      ldd    #4748              ; pos_r_second
8816 bd3165      jsr    f_neg
8819 dd02        std    $02                ; temp_b
881B cc1848      ldd    #6216              ; offset_r_second
881E bd31a9      jsr    f_store
8821 cc1298      ldd    #4760              ; pos_axis5
8824 bd3165      jsr    f_neg
8827 dd02        std    $02                ; temp_b
8829 cc184c      ldd    #6220              ; offset_axis5
882C bd31a9      jsr    f_store
882F 8600        lda    #0
8831 b7112e      sta    never_read_112E
8834 3264        leas   4, s
8836 39          rts

; ---- init_constants (8837)  from 9D8E
8837 327c        leas   -4, s
8839 cc17a0      ldd    #6048              ; never_set_17A0
883C dd02        std    $02                ; temp_b
883E cc179c      ldd    #6044              ; work_float
8841 bd3137      jsr    f_mul
8844 dd02        std    $02                ; temp_b
8846 1f40        tfr    s, d
8848 c30000      addd   #0
884B bd31a9      jsr    f_store
884E cc179c      ldd    #6044              ; work_float
8851 dd02        std    $02                ; temp_b
8853 1f40        tfr    s, d
8855 c30000      addd   #0
8858 bd3115      jsr    f_add
885B dd02        std    $02                ; temp_b
885D cc17a4      ldd    #6052              ; float_value
8860 bd31a9      jsr    f_store
8863 cc17fc      ldd    #6140              ; f_zero
8866 ed60        std    0, s
8868 ccab60      ldd    #-21664            ; "0"
886B 3406        pshs   a, b
886D ec62        ldd    2, s
886F 3406        pshs   a, b
8871 bd318e      jsr    f_from_text
8874 3264        leas   4, s
8876 cc1800      ldd    #6144              ; never_read_1
8879 ed60        std    0, s
887B ccab62      ldd    #-21662            ; "1"
887E 3406        pshs   a, b
8880 ec62        ldd    2, s
8882 3406        pshs   a, b
8884 bd318e      jsr    f_from_text
8887 3264        leas   4, s
8889 cc1804      ldd    #6148              ; f_two
888C ed60        std    0, s
888E ccab64      ldd    #-21660            ; "2"
8891 3406        pshs   a, b
8893 ec62        ldd    2, s
8895 3406        pshs   a, b
8897 bd318e      jsr    f_from_text
889A 3264        leas   4, s
889C b61199      lda    special_type10
889F 8100        cmpa   #0
88A1 10270029    lbeq   $88ce
88A5 cc122c      ldd    #4652              ; set_min_x
88A8 ed60        std    0, s
88AA ccab66      ldd    #-21658            ; "-999"
88AD 3406        pshs   a, b
88AF ec62        ldd    2, s
88B1 3406        pshs   a, b
88B3 bd318e      jsr    f_from_text
88B6 3264        leas   4, s
88B8 cc1234      ldd    #4660              ; set_min_y
88BB ed60        std    0, s
88BD ccab6b      ldd    #-21653            ; "-999"
88C0 3406        pshs   a, b
88C2 ec62        ldd    2, s
88C4 3406        pshs   a, b
88C6 bd318e      jsr    f_from_text
88C9 3264        leas   4, s
88CB 7e88f4      jmp    $88f4
L88CE:
88CE cc122c      ldd    #4652              ; set_min_x
88D1 ed60        std    0, s
88D3 ccab70      ldd    #-21648            ; "-99"
88D6 3406        pshs   a, b
88D8 ec62        ldd    2, s
88DA 3406        pshs   a, b
88DC bd318e      jsr    f_from_text
88DF 3264        leas   4, s
88E1 cc1234      ldd    #4660              ; set_min_y
88E4 ed60        std    0, s
88E6 ccab74      ldd    #-21644            ; "-99"
88E9 3406        pshs   a, b
88EB ec62        ldd    2, s
88ED 3406        pshs   a, b
88EF bd318e      jsr    f_from_text
88F2 3264        leas   4, s
L88F4:
88F4 cc1230      ldd    #4656              ; max_x
88F7 ed60        std    0, s
88F9 ccab78      ldd    #-21640            ; "999.0"
88FC 3406        pshs   a, b
88FE ec62        ldd    2, s
8900 3406        pshs   a, b
8902 bd318e      jsr    f_from_text
8905 3264        leas   4, s
8907 cc1238      ldd    #4664              ; max_y
890A ed60        std    0, s
890C ccab7e      ldd    #-21634            ; "999.0"
890F 3406        pshs   a, b
8911 ec62        ldd    2, s
8913 3406        pshs   a, b
8915 bd318e      jsr    f_from_text
8918 3264        leas   4, s
891A cc123c      ldd    #4668              ; min_z
891D ed60        std    0, s
891F ccab84      ldd    #-21628            ; "-99"
8922 3406        pshs   a, b
8924 ec62        ldd    2, s
8926 3406        pshs   a, b
8928 bd318e      jsr    f_from_text
892B 3264        leas   4, s
892D cc1240      ldd    #4672              ; max_z
8930 ed60        std    0, s
8932 ccab88      ldd    #-21624            ; "999.0"
8935 3406        pshs   a, b
8937 ec62        ldd    2, s
8939 3406        pshs   a, b
893B bd318e      jsr    f_from_text
893E 3264        leas   4, s
8940 cc1244      ldd    #4676              ; min_r
8943 ed60        std    0, s
8945 ccab8e      ldd    #-21618            ; "0"
8948 3406        pshs   a, b
894A ec62        ldd    2, s
894C 3406        pshs   a, b
894E bd318e      jsr    f_from_text
8951 3264        leas   4, s
8953 cc1248      ldd    #4680              ; max_r
8956 ed60        std    0, s
8958 ccab90      ldd    #-21616            ; "999.0"
895B 3406        pshs   a, b
895D ec62        ldd    2, s
895F 3406        pshs   a, b
8961 bd318e      jsr    f_from_text
8964 3264        leas   4, s
8966 cc124c      ldd    #4684              ; never_read_min_tilt
8969 ed60        std    0, s
896B ccab96      ldd    #-21610            ; "-10"
896E 3406        pshs   a, b
8970 ec62        ldd    2, s
8972 3406        pshs   a, b
8974 bd318e      jsr    f_from_text
8977 3264        leas   4, s
8979 cc1250      ldd    #4688              ; never_read_max_tilt
897C ed60        std    0, s
897E ccab9a      ldd    #-21606            ; "999.0"
8981 3406        pshs   a, b
8983 ec62        ldd    2, s
8985 3406        pshs   a, b
8987 bd318e      jsr    f_from_text
898A 3264        leas   4, s
898C cc1258      ldd    #4696              ; tolerance_text_value
898F ed60        std    0, s
8991 ccaba0      ldd    #-21600            ; "0.0011"
8994 3406        pshs   a, b
8996 ec62        ldd    2, s
8998 3406        pshs   a, b
899A bd318e      jsr    f_from_text
899D 3264        leas   4, s
899F cc1868      ldd    #6248              ; tolerance_zr
89A2 ed60        std    0, s
89A4 ccaba7      ldd    #-21593            ; "0.01"
89A7 3406        pshs   a, b
89A9 ec62        ldd    2, s
89AB 3406        pshs   a, b
89AD bd318e      jsr    f_from_text
89B0 3264        leas   4, s
89B2 b61130      lda    third_axis_type
89B5 8102        cmpa   #2
89B7 10260013    lbne   $89ce
89BB cc1868      ldd    #6248              ; tolerance_zr
89BE ed60        std    0, s
89C0 ccabac      ldd    #-21588            ; "0.1"
89C3 3406        pshs   a, b
89C5 ec62        ldd    2, s
89C7 3406        pshs   a, b
89C9 bd318e      jsr    f_from_text
89CC 3264        leas   4, s
L89CE:
89CE cc1798      ldd    #6040              ; offset_max
89D1 ed60        std    0, s
89D3 ccabb0      ldd    #-21584            ; "1000000"
89D6 3406        pshs   a, b
89D8 ec62        ldd    2, s
89DA 3406        pshs   a, b
89DC bd318e      jsr    f_from_text
89DF 3264        leas   4, s
89E1 cc18a4      ldd    #6308              ; f_thousand
89E4 ed60        std    0, s
89E6 ccabb8      ldd    #-21576            ; "1000"
89E9 3406        pshs   a, b
89EB ec62        ldd    2, s
89ED 3406        pshs   a, b
89EF bd318e      jsr    f_from_text
89F2 3264        leas   4, s
89F4 cc1874      ldd    #6260              ; never_read_00005
89F7 ed60        std    0, s
89F9 ccabbd      ldd    #-21571            ; "0.00005"
89FC 3406        pshs   a, b
89FE ec62        ldd    2, s
8A00 3406        pshs   a, b
8A02 bd318e      jsr    f_from_text
8A05 3264        leas   4, s
8A07 cc2d9a      ldd    #11674             ; never_read_0_04
8A0A ed60        std    0, s
8A0C ccabc5      ldd    #-21563            ; "0.04"
8A0F 3406        pshs   a, b
8A11 ec62        ldd    2, s
8A13 3406        pshs   a, b
8A15 bd318e      jsr    f_from_text
8A18 3264        leas   4, s
8A1A cc18a8      ldd    #6312              ; r_target_shift
8A1D ed60        std    0, s
8A1F ccabca      ldd    #-21558            ; "0.04"
8A22 3406        pshs   a, b
8A24 ec62        ldd    2, s
8A26 3406        pshs   a, b
8A28 bd318e      jsr    f_from_text
8A2B 3264        leas   4, s
8A2D cc1878      ldd    #6264              ; f_ten
8A30 ed60        std    0, s
8A32 ccabcf      ldd    #-21553            ; "10.0"
8A35 3406        pshs   a, b
8A37 ec62        ldd    2, s
8A39 3406        pshs   a, b
8A3B bd318e      jsr    f_from_text
8A3E 3264        leas   4, s
8A40 cc187c      ldd    #6268              ; never_read_16
8A43 ed60        std    0, s
8A45 ccabd4      ldd    #-21548            ; "16"
8A48 3406        pshs   a, b
8A4A ec62        ldd    2, s
8A4C 3406        pshs   a, b
8A4E bd318e      jsr    f_from_text
8A51 3264        leas   4, s
8A53 cc18a0      ldd    #6304              ; never_read_40
8A56 ed60        std    0, s
8A58 ccabd7      ldd    #-21545            ; "40"
8A5B 3406        pshs   a, b
8A5D ec62        ldd    2, s
8A5F 3406        pshs   a, b
8A61 bd318e      jsr    f_from_text
8A64 3264        leas   4, s
8A66 cc2d9e      ldd    #11678             ; never_read_25
8A69 ed60        std    0, s
8A6B ccabda      ldd    #-21542            ; "25"
8A6E 3406        pshs   a, b
8A70 ec62        ldd    2, s
8A72 3406        pshs   a, b
8A74 bd318e      jsr    f_from_text
8A77 3264        leas   4, s
8A79 cc2da2      ldd    #11682             ; never_read_45
8A7C ed60        std    0, s
8A7E ccabdd      ldd    #-21539            ; "45"
8A81 3406        pshs   a, b
8A83 ec62        ldd    2, s
8A85 3406        pshs   a, b
8A87 bd318e      jsr    f_from_text
8A8A 3264        leas   4, s
8A8C cc2da6      ldd    #11686             ; never_read_120
8A8F ed60        std    0, s
8A91 ccabe0      ldd    #-21536            ; "120"
8A94 3406        pshs   a, b
8A96 ec62        ldd    2, s
8A98 3406        pshs   a, b
8A9A bd318e      jsr    f_from_text
8A9D 3264        leas   4, s
8A9F cc1880      ldd    #6272              ; never_read_1_16
8AA2 ed60        std    0, s
8AA4 ccabe4      ldd    #-21532            ; "0.0625"
8AA7 3406        pshs   a, b
8AA9 ec62        ldd    2, s
8AAB 3406        pshs   a, b
8AAD bd318e      jsr    f_from_text
8AB0 3264        leas   4, s
8AB2 cc18b8      ldd    #6328              ; never_read_99
8AB5 ed60        std    0, s
8AB7 ccabeb      ldd    #-21525            ; "99"
8ABA 3406        pshs   a, b
8ABC ec62        ldd    2, s
8ABE 3406        pshs   a, b
8AC0 bd318e      jsr    f_from_text
8AC3 3264        leas   4, s
8AC5 cc2dc5      ldd    #11717             ; keep_value_999
8AC8 ed60        std    0, s
8ACA ccabee      ldd    #-21522            ; "999"
8ACD 3406        pshs   a, b
8ACF ec62        ldd    2, s
8AD1 3406        pshs   a, b
8AD3 bd318e      jsr    f_from_text
8AD6 3264        leas   4, s
8AD8 cc2e0b      ldd    #11787             ; f_hundred
8ADB ed60        std    0, s
8ADD ccabf2      ldd    #-21518            ; "100"
8AE0 3406        pshs   a, b
8AE2 ec62        ldd    2, s
8AE4 3406        pshs   a, b
8AE6 bd318e      jsr    f_from_text
8AE9 3264        leas   4, s
8AEB cc2e0f      ldd    #11791             ; f_ten_thousand
8AEE ed60        std    0, s
8AF0 ccabf6      ldd    #-21514            ; "10000"
8AF3 3406        pshs   a, b
8AF5 ec62        ldd    2, s
8AF7 3406        pshs   a, b
8AF9 bd318e      jsr    f_from_text
8AFC 3264        leas   4, s
8AFE cc1878      ldd    #6264              ; f_ten
8B01 dd02        std    $02                ; temp_b
8B03 cc2e0f      ldd    #11791             ; f_ten_thousand
8B06 bd3137      jsr    f_mul
8B09 dd02        std    $02                ; temp_b
8B0B cc2e27      ldd    #11815             ; f_hundred_thousand
8B0E bd31a9      jsr    f_store
8B11 cc2e1b      ldd    #11803             ; never_read_500
8B14 ed60        std    0, s
8B16 ccabfc      ldd    #-21508            ; "500"
8B19 3406        pshs   a, b
8B1B ec62        ldd    2, s
8B1D 3406        pshs   a, b
8B1F bd318e      jsr    f_from_text
8B22 3264        leas   4, s
8B24 cc2e1f      ldd    #11807             ; never_read_5000
8B27 ed60        std    0, s
8B29 ccac00      ldd    #-21504            ; "5000"
8B2C 3406        pshs   a, b
8B2E ec62        ldd    2, s
8B30 3406        pshs   a, b
8B32 bd318e      jsr    f_from_text
8B35 3264        leas   4, s
8B37 cc2e23      ldd    #11811             ; never_read_50000
8B3A ed60        std    0, s
8B3C ccac05      ldd    #-21499            ; "50000"
8B3F 3406        pshs   a, b
8B41 ec62        ldd    2, s
8B43 3406        pshs   a, b
8B45 bd318e      jsr    f_from_text
8B48 3264        leas   4, s
8B4A cc2e13      ldd    #11795             ; f_32767
8B4D ed60        std    0, s
8B4F ccac0b      ldd    #-21493            ; "32767"
8B52 3406        pshs   a, b
8B54 ec62        ldd    2, s
8B56 3406        pshs   a, b
8B58 bd318e      jsr    f_from_text
8B5B 3264        leas   4, s
8B5D cc1884      ldd    #6276              ; never_read_256
8B60 ed60        std    0, s
8B62 ccac11      ldd    #-21487            ; "256"
8B65 3406        pshs   a, b
8B67 ec62        ldd    2, s
8B69 3406        pshs   a, b
8B6B bd318e      jsr    f_from_text
8B6E 3264        leas   4, s
8B70 cc18bc      ldd    #6332              ; never_read_360
8B73 ed60        std    0, s
8B75 ccac15      ldd    #-21483            ; "360"
8B78 3406        pshs   a, b
8B7A ec62        ldd    2, s
8B7C 3406        pshs   a, b
8B7E bd318e      jsr    f_from_text
8B81 3264        leas   4, s
8B83 cc1888      ldd    #6280              ; full_turn
8B86 ed60        std    0, s
8B88 ccac19      ldd    #-21479            ; "360"
8B8B 3406        pshs   a, b
8B8D ec62        ldd    2, s
8B8F 3406        pshs   a, b
8B91 bd318e      jsr    f_from_text
8B94 3264        leas   4, s
8B96 cc188c      ldd    #6284              ; counts_per_turn
8B99 ed60        std    0, s
8B9B ccac1d      ldd    #-21475            ; "4096"
8B9E 3406        pshs   a, b
8BA0 ec62        ldd    2, s
8BA2 3406        pshs   a, b
8BA4 bd318e      jsr    f_from_text
8BA7 3264        leas   4, s
8BA9 cc1890      ldd    #6288              ; never_read_005
8BAC ed60        std    0, s
8BAE ccac22      ldd    #-21470            ; "0.05"
8BB1 3406        pshs   a, b
8BB3 ec62        ldd    2, s
8BB5 3406        pshs   a, b
8BB7 bd318e      jsr    f_from_text
8BBA 3264        leas   4, s
8BBC cc1894      ldd    #6292              ; never_read_0005
8BBF ed60        std    0, s
8BC1 ccac27      ldd    #-21465            ; "0.0005"
8BC4 3406        pshs   a, b
8BC6 ec62        ldd    2, s
8BC8 3406        pshs   a, b
8BCA bd318e      jsr    f_from_text
8BCD 3264        leas   4, s
8BCF cc1898      ldd    #6296              ; never_read_m0005
8BD2 ed60        std    0, s
8BD4 ccac2e      ldd    #-21458            ; "-0.0005"
8BD7 3406        pshs   a, b
8BD9 ec62        ldd    2, s
8BDB 3406        pshs   a, b
8BDD bd318e      jsr    f_from_text
8BE0 3264        leas   4, s
8BE2 cc12e4      ldd    #4836              ; mm_per_count_reference
8BE5 ed60        std    0, s
8BE7 ccac36      ldd    #-21450            ; "0.00025"
8BEA 3406        pshs   a, b
8BEC ec62        ldd    2, s
8BEE 3406        pshs   a, b
8BF0 bd318e      jsr    f_from_text
8BF3 3264        leas   4, s
8BF5 cc18c0      ldd    #6336              ; half_turn
8BF8 ed60        std    0, s
8BFA ccac3e      ldd    #-21442            ; "180"
8BFD 3406        pshs   a, b
8BFF ec62        ldd    2, s
8C01 3406        pshs   a, b
8C03 bd318e      jsr    f_from_text
8C06 3264        leas   4, s
8C08 cc189c      ldd    #6300              ; f_32768
8C0B ed60        std    0, s
8C0D ccac42      ldd    #-21438            ; "32768"
8C10 3406        pshs   a, b
8C12 ec62        ldd    2, s
8C14 3406        pshs   a, b
8C16 bd318e      jsr    f_from_text
8C19 3264        leas   4, s
8C1B cc18ac      ldd    #6316              ; never_read_1_5
8C1E ed60        std    0, s
8C20 ccac48      ldd    #-21432            ; "1.5"
8C23 3406        pshs   a, b
8C25 ec62        ldd    2, s
8C27 3406        pshs   a, b
8C29 bd318e      jsr    f_from_text
8C2C 3264        leas   4, s
8C2E cc2e6b      ldd    #11883             ; f_0_2
8C31 ed60        std    0, s
8C33 ccac4c      ldd    #-21428            ; "0.2"
8C36 3406        pshs   a, b
8C38 ec62        ldd    2, s
8C3A 3406        pshs   a, b
8C3C bd318e      jsr    f_from_text
8C3F 3264        leas   4, s
8C41 cc2e6f      ldd    #11887             ; f_0_02
8C44 ed60        std    0, s
8C46 ccac50      ldd    #-21424            ; "0.02"
8C49 3406        pshs   a, b
8C4B ec62        ldd    2, s
8C4D 3406        pshs   a, b
8C4F bd318e      jsr    f_from_text
8C52 3264        leas   4, s
8C54 cc1808      ldd    #6152              ; never_read_2000
8C57 ed60        std    0, s
8C59 ccac55      ldd    #-21419            ; "2000"
8C5C 3406        pshs   a, b
8C5E ec62        ldd    2, s
8C60 3406        pshs   a, b
8C62 bd318e      jsr    f_from_text
8C65 3264        leas   4, s
8C67 cc12bc      ldd    #4796              ; degree_step
8C6A ed60        std    0, s
8C6C ccac5a      ldd    #-21414            ; "0.18"
8C6F 3406        pshs   a, b
8C71 ec62        ldd    2, s
8C73 3406        pshs   a, b
8C75 bd318e      jsr    f_from_text
8C78 3264        leas   4, s
8C7A cc2e7b      ldd    #11899             ; near_ten_high
8C7D ed60        std    0, s
8C7F ccac5f      ldd    #-21409            ; "10.0002"
8C82 3406        pshs   a, b
8C84 ec62        ldd    2, s
8C86 3406        pshs   a, b
8C88 bd318e      jsr    f_from_text
8C8B 3264        leas   4, s
8C8D cc2e7f      ldd    #11903             ; near_ten_low
8C90 ed60        std    0, s
8C92 ccac67      ldd    #-21401            ; "9.9998"
8C95 3406        pshs   a, b
8C97 ec62        ldd    2, s
8C99 3406        pshs   a, b
8C9B bd318e      jsr    f_from_text
8C9E 3264        leas   4, s
8CA0 cc2e83      ldd    #11907             ; limit_range3
8CA3 ed60        std    0, s
8CA5 ccac6e      ldd    #-21394            ; "0.45"
8CA8 3406        pshs   a, b
8CAA ec62        ldd    2, s
8CAC 3406        pshs   a, b
8CAE bd318e      jsr    f_from_text
8CB1 3264        leas   4, s
8CB3 cc2e87      ldd    #11911             ; limit_range2
8CB6 ed60        std    0, s
8CB8 ccac73      ldd    #-21389            ; "0.1"
8CBB 3406        pshs   a, b
8CBD ec62        ldd    2, s
8CBF 3406        pshs   a, b
8CC1 bd318e      jsr    f_from_text
8CC4 3264        leas   4, s
8CC6 cc2e8b      ldd    #11915             ; factor_range2
8CC9 ed60        std    0, s
8CCB ccac77      ldd    #-21385            ; "460"
8CCE 3406        pshs   a, b
8CD0 ec62        ldd    2, s
8CD2 3406        pshs   a, b
8CD4 bd318e      jsr    f_from_text
8CD7 3264        leas   4, s
8CD9 cc2e8f      ldd    #11919             ; factor_range1
8CDC ed60        std    0, s
8CDE ccac7b      ldd    #-21381            ; "2100"
8CE1 3406        pshs   a, b
8CE3 ec62        ldd    2, s
8CE5 3406        pshs   a, b
8CE7 bd318e      jsr    f_from_text
8CEA 3264        leas   4, s
8CEC 3264        leas   4, s
8CEE 39          rts

; ---- unused_exchange_position (8CEF)  from nowhere
8CEF 32e8ee      leas   -18, s
8CF2 bd6c66      jsr    encoder_clear
8CF5 bd87e7      jsr    restore_position
8CF8 bd3c5b      jsr    lcd_clear
8CFB ccac80      ldd    #-21376            ; "  Move to sample"
8CFE 3406        pshs   a, b
8D00 bd3c76      jsr    lcd_line1
8D03 3262        leas   2, s
8D05 ccac91      ldd    #-21359            ; "EXCHANGE position ?"
8D08 3406        pshs   a, b
8D0A bd3c8b      jsr    lcd_line2
8D0D 3262        leas   2, s
L8D0F:
8D0F 7e8d15      jmp    $8d15
L8D12:
8D12 7e8d0f      jmp    $8d0f
L8D15:
8D15 bd3ffe      jsr    get_key_or_serial
8D18 b62daa      lda    stage_lock_fitted
8D1B 8100        cmpa   #0
8D1D 10270026    lbeq   $8d47
8D21 c680        ldb    #-128
8D23 b60e00      lda    LIMIT_SWITCHES
8D26 d702        stb    $02                ; temp_b
8D28 9402        anda   $02                ; temp_b
8D2A 8100        cmpa   #0
8D2C 1027000d    lbeq   $8d3d
8D30 ccaca5      ldd    #-21339            ; "  STAGELOCK ON  "
8D33 3406        pshs   a, b
8D35 bd3c76      jsr    lcd_line1
8D38 3262        leas   2, s
8D3A 7e8d47      jmp    $8d47
L8D3D:
8D3D ccacb6      ldd    #-21322            ; "  Move to sample"
8D40 3406        pshs   a, b
8D42 bd3c76      jsr    lcd_line1
8D45 3262        leas   2, s
L8D47:
8D47 cc01f4      ldd    #500
8D4A 3406        pshs   a, b
8D4C bd396b      jsr    delay
8D4F 3262        leas   2, s
8D51 b61100      lda    command
8D54 8100        cmpa   #0
8D56 10270003    lbeq   $8d5d
8D5A 7e8d60      jmp    $8d60
L8D5D:
8D5D 7e8d12      jmp    $8d12
L8D60:
8D60 b62daa      lda    stage_lock_fitted
8D63 8100        cmpa   #0
8D65 10270012    lbeq   $8d7b
8D69 c680        ldb    #-128
8D6B b60e00      lda    LIMIT_SWITCHES
8D6E d702        stb    $02                ; temp_b
8D70 9402        anda   $02                ; temp_b
8D72 8100        cmpa   #0
8D74 10270003    lbeq   $8d7b
8D78 7e8eed      jmp    $8eed
L8D7B:
8D7B bd6cce      jsr    lcd_clear_all
8D7E b61100      lda    command
8D81 810d        cmpa   #13
8D83 10260166    lbne   $8eed
8D87 cc125c      ldd    #4700              ; pos_x
8D8A dd02        std    $02                ; temp_b
8D8C cc17bc      ldd    #6076              ; move_x
8D8F bd31a9      jsr    f_store
8D92 cc126c      ldd    #4716              ; pos_y
8D95 dd02        std    $02                ; temp_b
8D97 cc17c0      ldd    #6080              ; move_y
8D9A bd31a9      jsr    f_store
8D9D b61130      lda    third_axis_type
8DA0 8102        cmpa   #2
8DA2 1026000e    lbne   $8db4
8DA6 cc128c      ldd    #4748              ; pos_r_second
8DA9 dd02        std    $02                ; temp_b
8DAB cc17c4      ldd    #6084              ; move_zr
8DAE bd31a9      jsr    f_store
8DB1 7e8dbf      jmp    $8dbf
L8DB4:
8DB4 cc191c      ldd    #6428              ; exchange_z
8DB7 dd02        std    $02                ; temp_b
8DB9 cc17c4      ldd    #6084              ; move_zr
8DBC bd31a9      jsr    f_store
L8DBF:
8DBF fc11e2      ldd    axes_type
8DC2 10830004    cmpd   #4
8DC6 1026000b    lbne   $8dd5
8DCA cc1924      ldd    #6436              ; exchange_tilt
8DCD dd02        std    $02                ; temp_b
8DCF cc17c4      ldd    #6084              ; move_zr
8DD2 bd31a9      jsr    f_store
L8DD5:
8DD5 cc128c      ldd    #4748              ; pos_r_second
8DD8 dd02        std    $02                ; temp_b
8DDA cc17c8      ldd    #6088              ; move_r_second
8DDD bd31a9      jsr    f_store
8DE0 cc1924      ldd    #6436              ; exchange_tilt
8DE3 dd02        std    $02                ; temp_b
8DE5 cc17cc      ldd    #6092              ; move_axis5
8DE8 bd31a9      jsr    f_store
8DEB cc0003      ldd    #3
8DEE ed6c        std    12, s
L8DF0:
8DF0 ec6c        ldd    12, s
8DF2 10830005    cmpd   #5
8DF6 102e003c    lbgt   $8e36
8DFA 7e8e07      jmp    $8e07
L8DFD:
8DFD ec6c        ldd    12, s
8DFF c30001      addd   #1
8E02 ed6c        std    12, s
8E04 7e8df0      jmp    $8df0
L8E07:
8E07 ec6c        ldd    12, s
8E09 108e118e    ldy    #4494              ; axis_wanted
8E0D a6ab        lda    d, y
8E0F a76e        sta    14, s
8E11 ec6c        ldd    12, s
8E13 58          lslb
8E14 49          rola
8E15 3160        leay   0, s
8E17 31ab        leay   d, y
8E19 1f20        tfr    y, d
8E1B dd02        std    $02                ; temp_b
8E1D a66e        lda    14, s
8E1F 1f89        tfr    a, b
8E21 1d          sex
8E22 ed9f1002    std    [temp_b]
8E26 ec6c        ldd    12, s
8E28 c3118e      addd   #4494              ; axis_wanted
8E2B dd02        std    $02                ; temp_b
8E2D 8601        lda    #1
8E2F a79f1002    sta    [temp_b]
8E33 7e8dfd      jmp    $8dfd
L8E36:
8E36 8602        lda    #2
8E38 1f89        tfr    a, b
8E3A 1d          sex
8E3B 3406        pshs   a, b
8E3D bd7514      jsr    move_axes
8E40 3262        leas   2, s
8E42 cc1914      ldd    #6420              ; exchange_x
8E45 dd02        std    $02                ; temp_b
8E47 cc17bc      ldd    #6076              ; move_x
8E4A bd31a9      jsr    f_store
8E4D cc1918      ldd    #6424              ; exchange_y
8E50 dd02        std    $02                ; temp_b
8E52 cc17c0      ldd    #6080              ; move_y
8E55 bd31a9      jsr    f_store
8E58 b61130      lda    third_axis_type
8E5B 8102        cmpa   #2
8E5D 1026000e    lbne   $8e6f
8E61 cc1920      ldd    #6432              ; exchange_r
8E64 dd02        std    $02                ; temp_b
8E66 cc17c4      ldd    #6084              ; move_zr
8E69 bd31a9      jsr    f_store
8E6C 7e8e93      jmp    $8e93
L8E6F:
8E6F fc11e2      ldd    axes_type
8E72 10830004    cmpd   #4
8E76 1026000e    lbne   $8e88
8E7A cc1924      ldd    #6436              ; exchange_tilt
8E7D dd02        std    $02                ; temp_b
8E7F cc17c4      ldd    #6084              ; move_zr
8E82 bd31a9      jsr    f_store
8E85 7e8e93      jmp    $8e93
L8E88:
8E88 cc191c      ldd    #6428              ; exchange_z
8E8B dd02        std    $02                ; temp_b
8E8D cc17c4      ldd    #6084              ; move_zr
8E90 bd31a9      jsr    f_store
L8E93:
8E93 cc1920      ldd    #6432              ; exchange_r
8E96 dd02        std    $02                ; temp_b
8E98 cc17c8      ldd    #6088              ; move_r_second
8E9B bd31a9      jsr    f_store
8E9E cc1924      ldd    #6436              ; exchange_tilt
8EA1 dd02        std    $02                ; temp_b
8EA3 cc17cc      ldd    #6092              ; move_axis5
8EA6 bd31a9      jsr    f_store
8EA9 8602        lda    #2
8EAB 1f89        tfr    a, b
8EAD 1d          sex
8EAE 3406        pshs   a, b
8EB0 bd7514      jsr    move_axes
8EB3 3262        leas   2, s
8EB5 cc0003      ldd    #3
8EB8 ed6c        std    12, s
L8EBA:
8EBA ec6c        ldd    12, s
8EBC 10830005    cmpd   #5
8EC0 102e0029    lbgt   $8eed
8EC4 7e8ed1      jmp    $8ed1
L8EC7:
8EC7 ec6c        ldd    12, s
8EC9 c30001      addd   #1
8ECC ed6c        std    12, s
8ECE 7e8eba      jmp    $8eba
L8ED1:
8ED1 ec6c        ldd    12, s
8ED3 58          lslb
8ED4 49          rola
8ED5 3160        leay   0, s
8ED7 ecab        ldd    d, y
8ED9 ed6e        std    14, s
8EDB ec6c        ldd    12, s
8EDD c3118e      addd   #4494              ; axis_wanted
8EE0 dd02        std    $02                ; temp_b
8EE2 ec6e        ldd    14, s
8EE4 1f98        tfr    b, a
8EE6 a79f1002    sta    [temp_b]
8EEA 7e8ec7      jmp    $8ec7
L8EED:
8EED bd6cce      jsr    lcd_clear_all
8EF0 32e812      leas   18, s
8EF3 39          rts

; ---- load_automag_table (8EF4)  from 9DBF
8EF4 327a        leas   -6, s
8EF6 cc0000      ldd    #0
8EF9 ed60        std    0, s
L8EFB:
8EFB ec60        ldd    0, s
8EFD 1083000b    cmpd   #11
8F01 102e0030    lbgt   $8f35
8F05 7e8f12      jmp    $8f12
L8F08:
8F08 ec60        ldd    0, s
8F0A c30001      addd   #1
8F0D ed60        std    0, s
8F0F 7e8efb      jmp    $8efb
L8F12:
8F12 ec60        ldd    0, s
8F14 58          lslb
8F15 49          rola
8F16 58          lslb
8F17 49          rola
8F18 c32e2b      addd   #11819             ; automag_speeds
8F1B ed62        std    2, s
8F1D ec60        ldd    0, s
8F1F 58          lslb
8F20 49          rola
8F21 108ead15    ldy    #-21227            ; AUTOMAG_SPEED_TEXTS
8F25 ecab        ldd    d, y
8F27 3406        pshs   a, b
8F29 ec64        ldd    4, s
8F2B 3406        pshs   a, b
8F2D bd318e      jsr    f_from_text
8F30 3264        leas   4, s
8F32 7e8f08      jmp    $8f08
L8F35:
8F35 3266        leas   6, s
8F37 39          rts

; ---- unused_automag_speed_old (8F38)  from nowhere
8F38 3270        leas   -16, s
8F3A bd95d1      jsr    magnification_to_text
8F3D cc1132      ldd    #4402              ; text_buffer
8F40 3406        pshs   a, b
8F42 cc0001      ldd    #1
8F45 3406        pshs   a, b
8F47 bd3b63      jsr    lcd_text_at
8F4A 3264        leas   4, s
8F4C cc2e13      ldd    #11795             ; f_32767
8F4F dd02        std    $02                ; temp_b
8F51 cc2e07      ldd    #11783             ; magnification
8F54 bd317b      jsr    f_compare
8F57 102f000b    lble   $8f66
8F5B cc2e13      ldd    #11795             ; f_32767
8F5E bd31e8      jsr    f_to_int
8F61 ed64        std    4, s
8F63 7e8f6e      jmp    $8f6e
L8F66:
8F66 cc2e07      ldd    #11783             ; magnification
8F69 bd31e8      jsr    f_to_int
8F6C ed64        std    4, s
L8F6E:
8F6E cc0000      ldd    #0
8F71 ed66        std    6, s
L8F73:
8F73 ec66        ldd    6, s
8F75 1083000b    cmpd   #11
8F79 102c0028    lbge   $8fa5
8F7D 7e8f8a      jmp    $8f8a
L8F80:
8F80 ec66        ldd    6, s
8F82 c30001      addd   #1
8F85 ed66        std    6, s
8F87 7e8f73      jmp    $8f73
L8F8A:
8F8A ec66        ldd    6, s
8F8C 58          lslb
8F8D 49          rola
8F8E 108eacc7    ldy    #-21305            ; AUTOMAG_MAGNIFICATIONS
8F92 ecab        ldd    d, y
8F94 ed68        std    8, s
8F96 ec64        ldd    4, s
8F98 10a368      cmpd   8, s
8F9B 102c0003    lbge   $8fa2
8F9F 7e8fa5      jmp    $8fa5
L8FA2:
8FA2 7e8f80      jmp    $8f80
L8FA5:
8FA5 ec66        ldd    6, s
8FA7 58          lslb
8FA8 49          rola
8FA9 108eacc7    ldy    #-21305            ; AUTOMAG_MAGNIFICATIONS
8FAD ecab        ldd    d, y
8FAF bd31c6      jsr    f_from_int
8FB2 dd02        std    $02                ; temp_b
8FB4 cc2e63      ldd    #11875             ; mag_upper
8FB7 bd31a9      jsr    f_store
8FBA ec66        ldd    6, s
8FBC 830001      subd   #1
8FBF 58          lslb
8FC0 49          rola
8FC1 108eacc7    ldy    #-21305            ; AUTOMAG_MAGNIFICATIONS
8FC5 ecab        ldd    d, y
8FC7 bd31c6      jsr    f_from_int
8FCA dd02        std    $02                ; temp_b
8FCC cc2e67      ldd    #11879             ; mag_lower
8FCF bd31a9      jsr    f_store
8FD2 ec66        ldd    6, s
8FD4 58          lslb
8FD5 49          rola
8FD6 58          lslb
8FD7 49          rola
8FD8 c32e2b      addd   #11819             ; automag_speeds
8FDB dd02        std    $02                ; temp_b
8FDD cc2e5b      ldd    #11867             ; speed_at_upper
8FE0 bd31a9      jsr    f_store
8FE3 ec66        ldd    6, s
8FE5 830001      subd   #1
8FE8 58          lslb
8FE9 49          rola
8FEA 58          lslb
8FEB 49          rola
8FEC c32e2b      addd   #11819             ; automag_speeds
8FEF dd02        std    $02                ; temp_b
8FF1 cc2e5f      ldd    #11871             ; speed_at_lower
8FF4 bd31a9      jsr    f_store
8FF7 ec64        ldd    4, s
8FF9 10830064    cmpd   #100
8FFD 102c000e    lbge   $900f
9001 cc2e5b      ldd    #11867             ; speed_at_upper
9004 dd02        std    $02                ; temp_b
9006 cc2e73      ldd    #11891             ; automag_speed_value
9009 bd31a9      jsr    f_store
900C 7e9080      jmp    $9080
L900F:
900F ec64        ldd    4, s
9011 10837530    cmpd   #30000
9015 102f000e    lble   $9027
9019 cc2e57      ldd    #11863             ; automag_speed_last
901C dd02        std    $02                ; temp_b
901E cc2e73      ldd    #11891             ; automag_speed_value
9021 bd31a9      jsr    f_store
9024 7e9080      jmp    $9080
L9027:
9027 cc2e5f      ldd    #11871             ; speed_at_lower
902A dd02        std    $02                ; temp_b
902C cc2e5b      ldd    #11867             ; speed_at_upper
902F bd3126      jsr    f_sub
9032 dd02        std    $02                ; temp_b
9034 1f40        tfr    s, d
9036 c30008      addd   #8
9039 bd31a9      jsr    f_store
903C cc2e63      ldd    #11875             ; mag_upper
903F dd02        std    $02                ; temp_b
9041 cc2e07      ldd    #11783             ; magnification
9044 bd3126      jsr    f_sub
9047 dd02        std    $02                ; temp_b
9049 1f40        tfr    s, d
904B c30008      addd   #8
904E bd3137      jsr    f_mul
9051 dd02        std    $02                ; temp_b
9053 1f40        tfr    s, d
9055 c30008      addd   #8
9058 bd31a9      jsr    f_store
905B cc2e63      ldd    #11875             ; mag_upper
905E dd02        std    $02                ; temp_b
9060 cc2e67      ldd    #11879             ; mag_lower
9063 bd3126      jsr    f_sub
9066 dd02        std    $02                ; temp_b
9068 1f40        tfr    s, d
906A c30008      addd   #8
906D bd3154      jsr    f_div
9070 dd02        std    $02                ; temp_b
9072 cc2e5b      ldd    #11867             ; speed_at_upper
9075 bd3126      jsr    f_sub
9078 dd02        std    $02                ; temp_b
907A cc2e73      ldd    #11891             ; automag_speed_value
907D bd31a9      jsr    f_store
L9080:
9080 cc0002      ldd    #2
9083 3406        pshs   a, b
9085 cc0004      ldd    #4
9088 3406        pshs   a, b
908A bd31a0      jsr    f_to_text
908D 3264        leas   4, s
908F cc2e73      ldd    #11891             ; automag_speed_value
9092 ed68        std    8, s
9094 cc1132      ldd    #4402              ; text_buffer
9097 3406        pshs   a, b
9099 ec6a        ldd    10, s
909B 3406        pshs   a, b
909D bd3197      jsr    f_print
90A0 3264        leas   4, s
90A2 cc1132      ldd    #4402              ; text_buffer
90A5 3406        pshs   a, b
90A7 cc0009      ldd    #9
90AA 3406        pshs   a, b
90AC bd3b63      jsr    lcd_text_at
90AF 3264        leas   4, s
90B1 cc2e6b      ldd    #11883             ; f_0_2
90B4 dd02        std    $02                ; temp_b
90B6 cc2e73      ldd    #11891             ; automag_speed_value
90B9 bd317b      jsr    f_compare
90BC 102d001b    lblt   $90db
90C0 cc0003      ldd    #3
90C3 ed60        std    0, s
90C5 cc2e0b      ldd    #11787             ; f_hundred
90C8 dd02        std    $02                ; temp_b
90CA cc2e73      ldd    #11891             ; automag_speed_value
90CD bd3137      jsr    f_mul
90D0 dd02        std    $02                ; temp_b
90D2 cc17a4      ldd    #6052              ; float_value
90D5 bd31a9      jsr    f_store
90D8 7e911d      jmp    $911d
L90DB:
90DB cc2e6f      ldd    #11887             ; f_0_02
90DE dd02        std    $02                ; temp_b
90E0 cc2e73      ldd    #11891             ; automag_speed_value
90E3 bd317b      jsr    f_compare
90E6 102d001b    lblt   $9105
90EA cc0002      ldd    #2
90ED ed60        std    0, s
90EF cc18a4      ldd    #6308              ; f_thousand
90F2 dd02        std    $02                ; temp_b
90F4 cc2e73      ldd    #11891             ; automag_speed_value
90F7 bd3137      jsr    f_mul
90FA dd02        std    $02                ; temp_b
90FC cc17a4      ldd    #6052              ; float_value
90FF bd31a9      jsr    f_store
9102 7e911d      jmp    $911d
L9105:
9105 cc0001      ldd    #1
9108 ed60        std    0, s
910A cc2e0f      ldd    #11791             ; f_ten_thousand
910D dd02        std    $02                ; temp_b
910F cc2e73      ldd    #11891             ; automag_speed_value
9112 bd3137      jsr    f_mul
9115 dd02        std    $02                ; temp_b
9117 cc17a4      ldd    #6052              ; float_value
911A bd31a9      jsr    f_store
L911D:
911D cc17a4      ldd    #6052              ; float_value
9120 bd31e8      jsr    f_to_int
9123 ed62        std    2, s
9125 b61180      lda    xy_range
9128 8101        cmpa   #1
912A 1026001c    lbne   $914a
912E cc0005      ldd    #5
9131 dd02        std    $02                ; temp_b
9133 ec62        ldd    2, s
9135 bda45b      jsr    int_mul
9138 ed68        std    8, s
913A cc000a      ldd    #10
913D dd02        std    $02                ; temp_b
913F ec68        ldd    8, s
9141 bda4b7      jsr    int_div
9144 fd2dff      std    automag_percent
9147 7e9174      jmp    $9174
L914A:
914A b61180      lda    xy_range
914D 8102        cmpa   #2
914F 1026001c    lbne   $916f
9153 cc0007      ldd    #7
9156 dd02        std    $02                ; temp_b
9158 ec62        ldd    2, s
915A bda45b      jsr    int_mul
915D ed68        std    8, s
915F cc000a      ldd    #10
9162 dd02        std    $02                ; temp_b
9164 ec68        ldd    8, s
9166 bda4b7      jsr    int_div
9169 fd2dff      std    automag_percent
916C 7e9174      jmp    $9174
L916F:
916F ec62        ldd    2, s
9171 fd2dff      std    automag_percent
L9174:
9174 fc2dff      ldd    automag_percent
9177 10830014    cmpd   #20
917B 102e0015    lbgt   $9194
917F cc000a      ldd    #10
9182 dd02        std    $02                ; temp_b
9184 fc2dff      ldd    automag_percent
9187 bda45b      jsr    int_mul
918A fd2dff      std    automag_percent
918D ec60        ldd    0, s
918F 830001      subd   #1
9192 ed60        std    0, s
L9194:
9194 ec60        ldd    0, s
9196 fd2df1      std    automag_range
9199 ccad2d      ldd    #-21203            ; K_WRONG_2000_OLD
919C dd02        std    $02                ; temp_b
919E cc2e07      ldd    #11783             ; magnification
91A1 bd317b      jsr    f_compare
91A4 10270020    lbeq   $91c8
91A8 c69f        ldb    #-97
91AA b61104      lda    control_copy
91AD d702        stb    $02                ; temp_b
91AF 9402        anda   $02                ; temp_b
91B1 a768        sta    8, s
91B3 fc2df1      ldd    automag_range
91B6 108eaa17    ldy    #-21993            ; RANGE_BITS
91BA a6ab        lda    d, y
91BC a769        sta    9, s
91BE a668        lda    8, s
91C0 ab69        adda   9, s
91C2 b71104      sta    control_copy
91C5 b70e0e      sta    CONTROL
L91C8:
91C8 fc2dff      ldd    automag_percent
91CB fd11a8      std    display_integer
91CE cc000d      ldd    #13
91D1 3406        pshs   a, b
91D3 bd3efd      jsr    lcd_show_int5
91D6 3262        leas   2, s
91D8 ec60        ldd    0, s
91DA fd11a8      std    display_integer
91DD cc0014      ldd    #20
91E0 3406        pshs   a, b
91E2 bd3e8d      jsr    lcd_show_int2
91E5 3262        leas   2, s
91E7 32e810      leas   16, s
91EA 39          rts

; ---- automag_speed (91EB)  from 9EBC
91EB 3270        leas   -16, s
91ED bd95d1      jsr    magnification_to_text
91F0 cc1132      ldd    #4402              ; text_buffer
91F3 3406        pshs   a, b
91F5 cc0001      ldd    #1
91F8 3406        pshs   a, b
91FA bd3b63      jsr    lcd_text_at
91FD 3264        leas   4, s
91FF cc2e13      ldd    #11795             ; f_32767
9202 dd02        std    $02                ; temp_b
9204 cc2e07      ldd    #11783             ; magnification
9207 bd317b      jsr    f_compare
920A 102f000b    lble   $9219
920E cc2e13      ldd    #11795             ; f_32767
9211 bd31e8      jsr    f_to_int
9214 ed64        std    4, s
9216 7e9221      jmp    $9221
L9219:
9219 cc2e07      ldd    #11783             ; magnification
921C bd31e8      jsr    f_to_int
921F ed64        std    4, s
L9221:
9221 cc0000      ldd    #0
9224 ed66        std    6, s
L9226:
9226 ec66        ldd    6, s
9228 1083000b    cmpd   #11
922C 102c0028    lbge   $9258
9230 7e923d      jmp    $923d
L9233:
9233 ec66        ldd    6, s
9235 c30001      addd   #1
9238 ed66        std    6, s
923A 7e9226      jmp    $9226
L923D:
923D ec66        ldd    6, s
923F 58          lslb
9240 49          rola
9241 108eacc7    ldy    #-21305            ; AUTOMAG_MAGNIFICATIONS
9245 ecab        ldd    d, y
9247 ed68        std    8, s
9249 ec64        ldd    4, s
924B 10a368      cmpd   8, s
924E 102c0003    lbge   $9255
9252 7e9258      jmp    $9258
L9255:
9255 7e9233      jmp    $9233
L9258:
9258 ec66        ldd    6, s
925A 58          lslb
925B 49          rola
925C 108eacc7    ldy    #-21305            ; AUTOMAG_MAGNIFICATIONS
9260 ecab        ldd    d, y
9262 bd31c6      jsr    f_from_int
9265 dd02        std    $02                ; temp_b
9267 cc2e63      ldd    #11875             ; mag_upper
926A bd31a9      jsr    f_store
926D ec66        ldd    6, s
926F 830001      subd   #1
9272 58          lslb
9273 49          rola
9274 108eacc7    ldy    #-21305            ; AUTOMAG_MAGNIFICATIONS
9278 ecab        ldd    d, y
927A bd31c6      jsr    f_from_int
927D dd02        std    $02                ; temp_b
927F cc2e67      ldd    #11879             ; mag_lower
9282 bd31a9      jsr    f_store
9285 ec66        ldd    6, s
9287 58          lslb
9288 49          rola
9289 58          lslb
928A 49          rola
928B c32e2b      addd   #11819             ; automag_speeds
928E dd02        std    $02                ; temp_b
9290 cc2e5b      ldd    #11867             ; speed_at_upper
9293 bd31a9      jsr    f_store
9296 ec66        ldd    6, s
9298 830001      subd   #1
929B 58          lslb
929C 49          rola
929D 58          lslb
929E 49          rola
929F c32e2b      addd   #11819             ; automag_speeds
92A2 dd02        std    $02                ; temp_b
92A4 cc2e5f      ldd    #11871             ; speed_at_lower
92A7 bd31a9      jsr    f_store
92AA ec64        ldd    4, s
92AC 10830064    cmpd   #100
92B0 102c000e    lbge   $92c2
92B4 cc2e5b      ldd    #11867             ; speed_at_upper
92B7 dd02        std    $02                ; temp_b
92B9 cc2e73      ldd    #11891             ; automag_speed_value
92BC bd31a9      jsr    f_store
92BF 7e9333      jmp    $9333
L92C2:
92C2 ec64        ldd    4, s
92C4 10837530    cmpd   #30000
92C8 102f000e    lble   $92da
92CC cc2e57      ldd    #11863             ; automag_speed_last
92CF dd02        std    $02                ; temp_b
92D1 cc2e73      ldd    #11891             ; automag_speed_value
92D4 bd31a9      jsr    f_store
92D7 7e9333      jmp    $9333
L92DA:
92DA cc2e5f      ldd    #11871             ; speed_at_lower
92DD dd02        std    $02                ; temp_b
92DF cc2e5b      ldd    #11867             ; speed_at_upper
92E2 bd3126      jsr    f_sub
92E5 dd02        std    $02                ; temp_b
92E7 1f40        tfr    s, d
92E9 c30008      addd   #8
92EC bd31a9      jsr    f_store
92EF cc2e63      ldd    #11875             ; mag_upper
92F2 dd02        std    $02                ; temp_b
92F4 cc2e07      ldd    #11783             ; magnification
92F7 bd3126      jsr    f_sub
92FA dd02        std    $02                ; temp_b
92FC 1f40        tfr    s, d
92FE c30008      addd   #8
9301 bd3137      jsr    f_mul
9304 dd02        std    $02                ; temp_b
9306 1f40        tfr    s, d
9308 c30008      addd   #8
930B bd31a9      jsr    f_store
930E cc2e63      ldd    #11875             ; mag_upper
9311 dd02        std    $02                ; temp_b
9313 cc2e67      ldd    #11879             ; mag_lower
9316 bd3126      jsr    f_sub
9319 dd02        std    $02                ; temp_b
931B 1f40        tfr    s, d
931D c30008      addd   #8
9320 bd3154      jsr    f_div
9323 dd02        std    $02                ; temp_b
9325 cc2e5b      ldd    #11867             ; speed_at_upper
9328 bd3126      jsr    f_sub
932B dd02        std    $02                ; temp_b
932D cc2e73      ldd    #11891             ; automag_speed_value
9330 bd31a9      jsr    f_store
L9333:
9333 cc0002      ldd    #2
9336 3406        pshs   a, b
9338 cc0004      ldd    #4
933B 3406        pshs   a, b
933D bd31a0      jsr    f_to_text
9340 3264        leas   4, s
9342 cc2e73      ldd    #11891             ; automag_speed_value
9345 ed68        std    8, s
9347 cc1132      ldd    #4402              ; text_buffer
934A 3406        pshs   a, b
934C ec6a        ldd    10, s
934E 3406        pshs   a, b
9350 bd3197      jsr    f_print
9353 3264        leas   4, s
9355 cc1132      ldd    #4402              ; text_buffer
9358 3406        pshs   a, b
935A cc0009      ldd    #9
935D 3406        pshs   a, b
935F bd3b63      jsr    lcd_text_at
9362 3264        leas   4, s
9364 cc2e83      ldd    #11907             ; limit_range3
9367 dd02        std    $02                ; temp_b
9369 cc2e73      ldd    #11891             ; automag_speed_value
936C bd317b      jsr    f_compare
936F 102d001b    lblt   $938e
9373 cc0003      ldd    #3
9376 ed60        std    0, s
9378 cc2e0b      ldd    #11787             ; f_hundred
937B dd02        std    $02                ; temp_b
937D cc2e73      ldd    #11891             ; automag_speed_value
9380 bd3137      jsr    f_mul
9383 dd02        std    $02                ; temp_b
9385 cc17a4      ldd    #6052              ; float_value
9388 bd31a9      jsr    f_store
938B 7e93fa      jmp    $93fa
L938E:
938E cc2e87      ldd    #11911             ; limit_range2
9391 dd02        std    $02                ; temp_b
9393 cc2e73      ldd    #11891             ; automag_speed_value
9396 bd317b      jsr    f_compare
9399 102d001b    lblt   $93b8
939D cc0002      ldd    #2
93A0 ed60        std    0, s
93A2 cc2e8b      ldd    #11915             ; factor_range2
93A5 dd02        std    $02                ; temp_b
93A7 cc2e73      ldd    #11891             ; automag_speed_value
93AA bd3137      jsr    f_mul
93AD dd02        std    $02                ; temp_b
93AF cc17a4      ldd    #6052              ; float_value
93B2 bd31a9      jsr    f_store
93B5 7e93fa      jmp    $93fa
L93B8:
93B8 cc2e6f      ldd    #11887             ; f_0_02
93BB dd02        std    $02                ; temp_b
93BD cc2e73      ldd    #11891             ; automag_speed_value
93C0 bd317b      jsr    f_compare
93C3 102d001b    lblt   $93e2
93C7 cc0001      ldd    #1
93CA ed60        std    0, s
93CC cc2e8f      ldd    #11919             ; factor_range1
93CF dd02        std    $02                ; temp_b
93D1 cc2e73      ldd    #11891             ; automag_speed_value
93D4 bd3137      jsr    f_mul
93D7 dd02        std    $02                ; temp_b
93D9 cc17a4      ldd    #6052              ; float_value
93DC bd31a9      jsr    f_store
93DF 7e93fa      jmp    $93fa
L93E2:
93E2 cc0000      ldd    #0
93E5 ed60        std    0, s
93E7 cc2e0f      ldd    #11791             ; f_ten_thousand
93EA dd02        std    $02                ; temp_b
93EC cc2e73      ldd    #11891             ; automag_speed_value
93EF bd3137      jsr    f_mul
93F2 dd02        std    $02                ; temp_b
93F4 cc17a4      ldd    #6052              ; float_value
93F7 bd31a9      jsr    f_store
L93FA:
93FA cc17a4      ldd    #6052              ; float_value
93FD bd31e8      jsr    f_to_int
9400 ed62        std    2, s
9402 b61180      lda    xy_range
9405 8101        cmpa   #1
9407 1026001c    lbne   $9427
940B cc0005      ldd    #5
940E dd02        std    $02                ; temp_b
9410 ec62        ldd    2, s
9412 bda45b      jsr    int_mul
9415 ed68        std    8, s
9417 cc000a      ldd    #10
941A dd02        std    $02                ; temp_b
941C ec68        ldd    8, s
941E bda4b7      jsr    int_div
9421 fd2dff      std    automag_percent
9424 7e9451      jmp    $9451
L9427:
9427 b61180      lda    xy_range
942A 8102        cmpa   #2
942C 1026001c    lbne   $944c
9430 cc0007      ldd    #7
9433 dd02        std    $02                ; temp_b
9435 ec62        ldd    2, s
9437 bda45b      jsr    int_mul
943A ed68        std    8, s
943C cc000a      ldd    #10
943F dd02        std    $02                ; temp_b
9441 ec68        ldd    8, s
9443 bda4b7      jsr    int_div
9446 fd2dff      std    automag_percent
9449 7e9451      jmp    $9451
L944C:
944C ec62        ldd    2, s
944E fd2dff      std    automag_percent
L9451:
9451 fc2dff      ldd    automag_percent
9454 1083002d    cmpd   #45
9458 102e002b    lbgt   $9487
945C ec60        ldd    0, s
945E 10830000    cmpd   #0
9462 102f0021    lble   $9487
9466 cc002e      ldd    #46
9469 dd02        std    $02                ; temp_b
946B fc2dff      ldd    automag_percent
946E bda45b      jsr    int_mul
9471 ed68        std    8, s
9473 cc000a      ldd    #10
9476 dd02        std    $02                ; temp_b
9478 ec68        ldd    8, s
947A bda4b7      jsr    int_div
947D fd2dff      std    automag_percent
9480 ec60        ldd    0, s
9482 830001      subd   #1
9485 ed60        std    0, s
L9487:
9487 ec60        ldd    0, s
9489 fd2df1      std    automag_range
948C ccad31      ldd    #-21199            ; K_WRONG_2000
948F dd02        std    $02                ; temp_b
9491 cc2e07      ldd    #11783             ; magnification
9494 bd317b      jsr    f_compare
9497 10270020    lbeq   $94bb
949B c69f        ldb    #-97
949D b61104      lda    control_copy
94A0 d702        stb    $02                ; temp_b
94A2 9402        anda   $02                ; temp_b
94A4 a768        sta    8, s
94A6 fc2df1      ldd    automag_range
94A9 108eaa17    ldy    #-21993            ; RANGE_BITS
94AD a6ab        lda    d, y
94AF a769        sta    9, s
94B1 a668        lda    8, s
94B3 ab69        adda   9, s
94B5 b71104      sta    control_copy
94B8 b70e0e      sta    CONTROL
L94BB:
94BB fc2dff      ldd    automag_percent
94BE fd11a8      std    display_integer
94C1 cc000d      ldd    #13
94C4 3406        pshs   a, b
94C6 bd3efd      jsr    lcd_show_int5
94C9 3262        leas   2, s
94CB ec60        ldd    0, s
94CD fd11a8      std    display_integer
94D0 cc0014      ldd    #20
94D3 3406        pshs   a, b
94D5 bd3e8d      jsr    lcd_show_int2
94D8 3262        leas   2, s
94DA 32e810      leas   16, s
94DD 39          rts

; ---- read_magnification (94DE)  from 9656 9EB0
94DE 3276        leas   -10, s
94E0 8601        lda    #1
94E2 b71181      sta    automag_on
94E5 b60e0c      lda    MAG_CODE
94E8 1f89        tfr    a, b
94EA 1d          sex
94EB ed64        std    4, s
94ED cc00ff      ldd    #255
94F0 dd02        std    $02                ; temp_b
94F2 ec64        ldd    4, s
94F4 d403        andb   $03
94F6 9402        anda   $02                ; temp_b
94F8 ed64        std    4, s
94FA 10830087    cmpd   #135
94FE 102200c7    lbhi   $95c9
9502 cc001f      ldd    #31
9505 dd02        std    $02                ; temp_b
9507 ec64        ldd    4, s
9509 d403        andb   $03
950B 9402        anda   $02                ; temp_b
950D ed62        std    2, s
950F cc00e0      ldd    #224
9512 dd02        std    $02                ; temp_b
9514 ec64        ldd    4, s
9516 d403        andb   $03
9518 9402        anda   $02                ; temp_b
951A ed60        std    0, s
951C ec62        ldd    2, s
951E 58          lslb
951F 49          rola
9520 108ead35    ldy    #-21195            ; MAGNIFICATION_DIGITS
9524 ecab        ldd    d, y
9526 ed64        std    4, s
9528 bd31c6      jsr    f_from_int
952B dd02        std    $02                ; temp_b
952D cc2e07      ldd    #11783             ; magnification
9530 bd31a9      jsr    f_store
9533 ec60        ldd    0, s
9535 dd02        std    $02                ; temp_b
9537 3410        pshs   x
9539 108ead75    ldy    #-21131            ; DECADE_CODES
953D cc0005      ldd    #5
L9540:
9540 aea1        ldx    , y++
9542 9c02        cmpx   $02                ; temp_b
9544 270a        beq    $9550
9546 830001      subd   #1
9549 26f5        bne    $9540
954B 3510        puls   x
954D 160076      lbra   $95c6
L9550:
9550 53          comb
9551 43          coma
9552 c30006      addd   #6
9555 58          lslb
9556 49          rola
9557 c3ad7f      addd   #-21121            ; DECADE_TARGETS
955A 1f02        tfr    d, y
955C 3510        puls   x
955E 6eb4        jmp    [, y]
L9560:
9560 cc2e07      ldd    #11783             ; magnification
9563 dd02        std    $02                ; temp_b
9565 cc2e07      ldd    #11783             ; magnification
9568 bd31a9      jsr    f_store
956B 7e95c6      jmp    $95c6
L956E:
956E cc1878      ldd    #6264              ; f_ten
9571 dd02        std    $02                ; temp_b
9573 cc2e07      ldd    #11783             ; magnification
9576 bd3137      jsr    f_mul
9579 dd02        std    $02                ; temp_b
957B cc2e07      ldd    #11783             ; magnification
957E bd31a9      jsr    f_store
9581 7e95c6      jmp    $95c6
L9584:
9584 cc2e0b      ldd    #11787             ; f_hundred
9587 dd02        std    $02                ; temp_b
9589 cc2e07      ldd    #11783             ; magnification
958C bd3137      jsr    f_mul
958F dd02        std    $02                ; temp_b
9591 cc2e07      ldd    #11783             ; magnification
9594 bd31a9      jsr    f_store
9597 7e95c6      jmp    $95c6
L959A:
959A cc18a4      ldd    #6308              ; f_thousand
959D dd02        std    $02                ; temp_b
959F cc2e07      ldd    #11783             ; magnification
95A2 bd3137      jsr    f_mul
95A5 dd02        std    $02                ; temp_b
95A7 cc2e07      ldd    #11783             ; magnification
95AA bd31a9      jsr    f_store
95AD 7e95c6      jmp    $95c6
L95B0:
95B0 cc2e0f      ldd    #11791             ; f_ten_thousand
95B3 dd02        std    $02                ; temp_b
95B5 cc2e07      ldd    #11783             ; magnification
95B8 bd3137      jsr    f_mul
95BB dd02        std    $02                ; temp_b
95BD cc2e07      ldd    #11783             ; magnification
95C0 bd31a9      jsr    f_store
95C3 7e95c6      jmp    $95c6
L95C6:
95C6 7e95ce      jmp    $95ce
L95C9:
95C9 8600        lda    #0
95CB b71181      sta    automag_on
L95CE:
95CE 326a        leas   10, s
95D0 39          rts

; ---- magnification_to_text (95D1)  from 8F3A 91ED 9662
95D1 327c        leas   -4, s
95D3 cc0000      ldd    #0
95D6 3406        pshs   a, b
95D8 cc0005      ldd    #5
95DB 3406        pshs   a, b
95DD bd31a0      jsr    f_to_text
95E0 3264        leas   4, s
95E2 cc2e27      ldd    #11815             ; f_hundred_thousand
95E5 dd02        std    $02                ; temp_b
95E7 cc2e07      ldd    #11783             ; magnification
95EA bd317b      jsr    f_compare
95ED 102d003f    lblt   $9630
95F1 cc1878      ldd    #6264              ; f_ten
95F4 dd02        std    $02                ; temp_b
95F6 cc2e07      ldd    #11783             ; magnification
95F9 bd3154      jsr    f_div
95FC dd02        std    $02                ; temp_b
95FE cc17a4      ldd    #6052              ; float_value
9601 bd31a9      jsr    f_store
9604 cc17a4      ldd    #6052              ; float_value
9607 ed60        std    0, s
9609 cc1132      ldd    #4402              ; text_buffer
960C 3406        pshs   a, b
960E ec62        ldd    2, s
9610 3406        pshs   a, b
9612 bd3197      jsr    f_print
9615 3264        leas   4, s
9617 cc1137      ldd    #4407
961A dd02        std    $02                ; temp_b
961C 8630        lda    #48
961E a79f1002    sta    [temp_b]
9622 cc1138      ldd    #4408
9625 dd02        std    $02                ; temp_b
9627 8600        lda    #0
9629 a79f1002    sta    [temp_b]
962D 7e9651      jmp    $9651
L9630:
9630 cc2e07      ldd    #11783             ; magnification
9633 ed60        std    0, s
9635 cc1132      ldd    #4402              ; text_buffer
9638 c30001      addd   #1
963B 3406        pshs   a, b
963D ec62        ldd    2, s
963F 3406        pshs   a, b
9641 bd3197      jsr    f_print
9644 3264        leas   4, s
9646 cc1132      ldd    #4402              ; text_buffer
9649 dd02        std    $02                ; temp_b
964B 8620        lda    #32
964D a79f1002    sta    [temp_b]
L9651:
9651 3264        leas   4, s
9653 39          rts

; ---- cmd_M_magnification (9654)  from 86FB 9F79
9654 3260        leas   0, s
9656 bd94de      jsr    read_magnification
9659 b61181      lda    automag_on
965C 8100        cmpa   #0
965E 10270010    lbeq   $9672
9662 bd95d1      jsr    magnification_to_text
9665 cc1132      ldd    #4402              ; text_buffer
9668 3406        pshs   a, b
966A bd4674      jsr    serial_send_text
966D 3262        leas   2, s
966F 7e967c      jmp    $967c
L9672:
9672 ccad89      ldd    #-21111            ; "No mag"
9675 3406        pshs   a, b
9677 bd4674      jsr    serial_send_text
967A 3262        leas   2, s
L967C:
967C 3260        leas   0, s
967E 39          rts

; ---- stop_all (967F)  from 6C28 9F7F A00D
967F 3260        leas   0, s
9681 8600        lda    #0
9683 b70e06      sta    DAC_X
9686 8600        lda    #0
9688 b70e07      sta    DAC_Y
968B 8600        lda    #0
968D b70e08      sta    DAC_ZR
9690 cc0000      ldd    #0
9693 fd2e05      std    speed_zr
9696 fc2e05      ldd    speed_zr
9699 fd2e03      std    speed_y
969C fd2e01      std    speed_x
969F 8600        lda    #0
96A1 b71126      sta    dir_zr
96A4 b61126      lda    dir_zr
96A7 b71111      sta    dir_y
96AA b7110f      sta    dir_x
96AD 3260        leas   0, s
96AF 39          rts

; ---- unused_empty (96B0)  from nowhere
96B0 3260        leas   0, s
96B2 3260        leas   0, s
96B4 39          rts

; ---- fill_unused_table (96B5)  from 9E80
96B5 327a        leas   -6, s
96B7 cc0001      ldd    #1
96BA ed60        std    0, s
L96BC:
96BC ec60        ldd    0, s
96BE 10830064    cmpd   #100
96C2 102c002b    lbge   $96f1
96C6 7e96d3      jmp    $96d3
L96C9:
96C9 ec60        ldd    0, s
96CB c30001      addd   #1
96CE ed60        std    0, s
96D0 7e96bc      jmp    $96bc
L96D3:
96D3 ec60        ldd    0, s
96D5 dd02        std    $02                ; temp_b
96D7 cc0fa0      ldd    #4000
96DA bda4b7      jsr    int_div
96DD ed62        std    2, s
96DF dc02        ldd    $02                ; temp_b
96E1 58          lslb
96E2 49          rola
96E3 c32e95      addd   #11925             ; never_read_table_4000_n
96E6 dd02        std    $02                ; temp_b
96E8 ec62        ldd    2, s
96EA ed9f1002    std    [temp_b]
96EE 7e96c9      jmp    $96c9
L96F1:
96F1 3266        leas   6, s
96F3 39          rts

; ---- run_x (96F4)  from 99B9 9C88
96F4 327f        leas   -1, s
96F6 f6111b      ldb    mask_sw_x_pos
96F9 b60e00      lda    LIMIT_SWITCHES
96FC d702        stb    $02                ; temp_b
96FE 9402        anda   $02                ; temp_b
9700 8100        cmpa   #0
9702 10270012    lbeq   $9718
9706 ec65        ldd    5, s
9708 10830000    cmpd   #0
970C 102f0008    lble   $9718
9710 cc0000      ldd    #0
9713 ed63        std    3, s
9715 7e9737      jmp    $9737
L9718:
9718 f6111a      ldb    mask_sw_x_neg
971B b60e00      lda    LIMIT_SWITCHES
971E d702        stb    $02                ; temp_b
9720 9402        anda   $02                ; temp_b
9722 8100        cmpa   #0
9724 1027000f    lbeq   $9737
9728 ec65        ldd    5, s
972A 10830000    cmpd   #0
972E 102c0005    lbge   $9737
9732 cc0000      ldd    #0
9735 ed63        std    3, s
L9737:
9737 ec63        ldd    3, s
9739 10830001    cmpd   #1
973D 102c001f    lbge   $9760
9741 8600        lda    #0
9743 b70e06      sta    DAC_X
9746 cc0000      ldd    #0
9749 ed65        std    5, s
974B cc0000      ldd    #0
974E fd2e01      std    speed_x
9751 fc11ee      ldd    start_speed
9754 fd2df9      std    never_read_2DF9
9757 cc0000      ldd    #0
975A fd2df3      std    never_read_2DF3
975D 7e9790      jmp    $9790
L9760:
9760 ec65        ldd    5, s
9762 10830000    cmpd   #0
9766 102f000f    lble   $9779
976A c601        ldb    #1
976C b61104      lda    control_copy
976F d702        stb    $02                ; temp_b
9771 9a02        ora    $02                ; temp_b
9773 b71104      sta    control_copy
9776 7e9785      jmp    $9785
L9779:
9779 c6fe        ldb    #-2
977B b61104      lda    control_copy
977E d702        stb    $02                ; temp_b
9780 9402        anda   $02                ; temp_b
9782 b71104      sta    control_copy
L9785:
9785 b61104      lda    control_copy
9788 b70e0e      sta    CONTROL
978B ec63        ldd    3, s
978D fd2e01      std    speed_x
L9790:
9790 ec65        ldd    5, s
9792 1f98        tfr    b, a
9794 b7110f      sta    dir_x
9797 3261        leas   1, s
9799 39          rts

; ---- run_y (979A)  from 9A32 9C95
979A 327f        leas   -1, s
979C f6111d      ldb    mask_sw_y_pos
979F b60e00      lda    LIMIT_SWITCHES
97A2 d702        stb    $02                ; temp_b
97A4 9402        anda   $02                ; temp_b
97A6 8100        cmpa   #0
97A8 10270012    lbeq   $97be
97AC ec65        ldd    5, s
97AE 10830000    cmpd   #0
97B2 102f0008    lble   $97be
97B6 cc0000      ldd    #0
97B9 ed63        std    3, s
97BB 7e97dd      jmp    $97dd
L97BE:
97BE f6111c      ldb    mask_sw_y_neg
97C1 b60e00      lda    LIMIT_SWITCHES
97C4 d702        stb    $02                ; temp_b
97C6 9402        anda   $02                ; temp_b
97C8 8100        cmpa   #0
97CA 1027000f    lbeq   $97dd
97CE ec65        ldd    5, s
97D0 10830000    cmpd   #0
97D4 102c0005    lbge   $97dd
97D8 cc0000      ldd    #0
97DB ed63        std    3, s
L97DD:
97DD ec63        ldd    3, s
97DF 10830001    cmpd   #1
97E3 102c001f    lbge   $9806
97E7 8600        lda    #0
97E9 b70e07      sta    DAC_Y
97EC cc0000      ldd    #0
97EF ed65        std    5, s
97F1 cc0000      ldd    #0
97F4 fd2e03      std    speed_y
97F7 fc11ee      ldd    start_speed
97FA fd2dfb      std    never_read_2DFB
97FD cc0000      ldd    #0
9800 fd2df5      std    never_read_2DF5
9803 7e9836      jmp    $9836
L9806:
9806 ec65        ldd    5, s
9808 10830000    cmpd   #0
980C 102f000f    lble   $981f
9810 c602        ldb    #2
9812 b61104      lda    control_copy
9815 d702        stb    $02                ; temp_b
9817 9a02        ora    $02                ; temp_b
9819 b71104      sta    control_copy
981C 7e982b      jmp    $982b
L981F:
981F c6fd        ldb    #-3
9821 b61104      lda    control_copy
9824 d702        stb    $02                ; temp_b
9826 9402        anda   $02                ; temp_b
9828 b71104      sta    control_copy
L982B:
982B b61104      lda    control_copy
982E b70e0e      sta    CONTROL
9831 ec63        ldd    3, s
9833 fd2e03      std    speed_y
L9836:
9836 ec65        ldd    5, s
9838 1f98        tfr    b, a
983A b71111      sta    dir_y
983D 3261        leas   1, s
983F 39          rts

; ---- run_z (9840)  from 9AAB
9840 327f        leas   -1, s
9842 f61128      ldb    mask_sw_z_pos
9845 b60e00      lda    LIMIT_SWITCHES
9848 d702        stb    $02                ; temp_b
984A 9402        anda   $02                ; temp_b
984C 8100        cmpa   #0
984E 10270012    lbeq   $9864
9852 ec65        ldd    5, s
9854 10830000    cmpd   #0
9858 102f0008    lble   $9864
985C cc0000      ldd    #0
985F ed63        std    3, s
9861 7e9883      jmp    $9883
L9864:
9864 f61129      ldb    mask_sw_z_neg
9867 b60e00      lda    LIMIT_SWITCHES
986A d702        stb    $02                ; temp_b
986C 9402        anda   $02                ; temp_b
986E 8100        cmpa   #0
9870 1027000f    lbeq   $9883
9874 ec65        ldd    5, s
9876 10830000    cmpd   #0
987A 102c0005    lbge   $9883
987E cc0000      ldd    #0
9881 ed63        std    3, s
L9883:
9883 ec63        ldd    3, s
9885 10830001    cmpd   #1
9889 102c001f    lbge   $98ac
988D 8600        lda    #0
988F b70e08      sta    DAC_ZR
9892 cc0000      ldd    #0
9895 ed65        std    5, s
9897 cc0000      ldd    #0
989A fd2e05      std    speed_zr
989D fc11ee      ldd    start_speed
98A0 fd2dfd      std    never_read_2DFD
98A3 cc0000      ldd    #0
98A6 fd2df7      std    never_read_2DF7
98A9 7e98dc      jmp    $98dc
L98AC:
98AC ec65        ldd    5, s
98AE 10830000    cmpd   #0
98B2 102f000f    lble   $98c5
98B6 c604        ldb    #4
98B8 b61104      lda    control_copy
98BB d702        stb    $02                ; temp_b
98BD 9a02        ora    $02                ; temp_b
98BF b71104      sta    control_copy
98C2 7e98d1      jmp    $98d1
L98C5:
98C5 c6fb        ldb    #-5
98C7 b61104      lda    control_copy
98CA d702        stb    $02                ; temp_b
98CC 9402        anda   $02                ; temp_b
98CE b71104      sta    control_copy
L98D1:
98D1 b61104      lda    control_copy
98D4 b70e0e      sta    CONTROL
98D7 ec63        ldd    3, s
98D9 fd2e05      std    speed_zr
L98DC:
98DC ec65        ldd    5, s
98DE 1f98        tfr    b, a
98E0 b71126      sta    dir_zr
98E3 3261        leas   1, s
98E5 39          rts

; ---- run_r (98E6)  from 9B24
98E6 327f        leas   -1, s
98E8 ec63        ldd    3, s
98EA 10830001    cmpd   #1
98EE 102c001f    lbge   $9911
98F2 8600        lda    #0
98F4 b70e08      sta    DAC_ZR
98F7 cc0000      ldd    #0
98FA ed65        std    5, s
98FC cc0000      ldd    #0
98FF fd2e05      std    speed_zr
9902 fc11ee      ldd    start_speed
9905 fd2dfd      std    never_read_2DFD
9908 cc0000      ldd    #0
990B fd2df7      std    never_read_2DF7
990E 7e9941      jmp    $9941
L9911:
9911 ec65        ldd    5, s
9913 10830000    cmpd   #0
9917 102f000f    lble   $992a
991B c604        ldb    #4
991D b61104      lda    control_copy
9920 d702        stb    $02                ; temp_b
9922 9a02        ora    $02                ; temp_b
9924 b71104      sta    control_copy
9927 7e9936      jmp    $9936
L992A:
992A c6fb        ldb    #-5
992C b61104      lda    control_copy
992F d702        stb    $02                ; temp_b
9931 9402        anda   $02                ; temp_b
9933 b71104      sta    control_copy
L9936:
9936 b61104      lda    control_copy
9939 b70e0e      sta    CONTROL
993C ec63        ldd    3, s
993E fd2e05      std    speed_zr
L9941:
9941 ec65        ldd    5, s
9943 1f98        tfr    b, a
9945 b71126      sta    dir_zr
9948 3261        leas   1, s
994A 39          rts

; ---- cmd_X_jog (994B)  from 9FA3
994B 327a        leas   -6, s
994D bd3cb6      jsr    lcd_blank_line2
9950 ccae46      ldd    #-20922            ; "X speed : "
9953 3406        pshs   a, b
9955 bd3c8b      jsr    lcd_line2
9958 3262        leas   2, s
995A cc0023      ldd    #35
995D 3406        pshs   a, b
995F bd42a3      jsr    read_integer
9962 3262        leas   2, s
9964 b61107      lda    number_ok
9967 8100        cmpa   #0
9969 1027001e    lbeq   $998b
996D fc11aa      ldd    int_value
9970 1083ff9c    cmpd   #-100
9974 102d0013    lblt   $998b
9978 fc11aa      ldd    int_value
997B 10830064    cmpd   #100
997F 102e0008    lbgt   $998b
9983 fc11aa      ldd    int_value
9986 ed60        std    0, s
9988 7e9990      jmp    $9990
L998B:
998B cc0000      ldd    #0
998E ed60        std    0, s
L9990:
9990 ccffff      ldd    #-1
9993 ed62        std    2, s
9995 ec60        ldd    0, s
9997 10830000    cmpd   #0
999B 102c0012    lbge   $99b1
999F ec62        ldd    2, s
99A1 53          comb
99A2 43          coma
99A3 c30001      addd   #1
99A6 ed62        std    2, s
99A8 ec60        ldd    0, s
99AA 53          comb
99AB 43          coma
99AC c30001      addd   #1
99AF ed60        std    0, s
L99B1:
99B1 ec62        ldd    2, s
99B3 3406        pshs   a, b
99B5 ec62        ldd    2, s
99B7 3406        pshs   a, b
99B9 bd96f4      jsr    run_x
99BC 3264        leas   4, s
99BE bd3cb6      jsr    lcd_blank_line2
99C1 3266        leas   6, s
99C3 39          rts

; ---- cmd_Y_jog (99C4)  from 9FA9
99C4 327a        leas   -6, s
99C6 bd3cb6      jsr    lcd_blank_line2
99C9 ccae51      ldd    #-20911            ; "Y speed : "
99CC 3406        pshs   a, b
99CE bd3c8b      jsr    lcd_line2
99D1 3262        leas   2, s
99D3 cc0023      ldd    #35
99D6 3406        pshs   a, b
99D8 bd42a3      jsr    read_integer
99DB 3262        leas   2, s
99DD b61107      lda    number_ok
99E0 8100        cmpa   #0
99E2 1027001e    lbeq   $9a04
99E6 fc11aa      ldd    int_value
99E9 1083ff9c    cmpd   #-100
99ED 102d0013    lblt   $9a04
99F1 fc11aa      ldd    int_value
99F4 10830064    cmpd   #100
99F8 102e0008    lbgt   $9a04
99FC fc11aa      ldd    int_value
99FF ed60        std    0, s
9A01 7e9a09      jmp    $9a09
L9A04:
9A04 cc0000      ldd    #0
9A07 ed60        std    0, s
L9A09:
9A09 ccffff      ldd    #-1
9A0C ed62        std    2, s
9A0E ec60        ldd    0, s
9A10 10830000    cmpd   #0
9A14 102c0012    lbge   $9a2a
9A18 ec62        ldd    2, s
9A1A 53          comb
9A1B 43          coma
9A1C c30001      addd   #1
9A1F ed62        std    2, s
9A21 ec60        ldd    0, s
9A23 53          comb
9A24 43          coma
9A25 c30001      addd   #1
9A28 ed60        std    0, s
L9A2A:
9A2A ec62        ldd    2, s
9A2C 3406        pshs   a, b
9A2E ec62        ldd    2, s
9A30 3406        pshs   a, b
9A32 bd979a      jsr    run_y
9A35 3264        leas   4, s
9A37 bd3cb6      jsr    lcd_blank_line2
9A3A 3266        leas   6, s
9A3C 39          rts

; ---- cmd_Z_jog (9A3D)  from 9FAF
9A3D 327a        leas   -6, s
9A3F bd3cb6      jsr    lcd_blank_line2
9A42 ccae5c      ldd    #-20900            ; "Z speed : "
9A45 3406        pshs   a, b
9A47 bd3c8b      jsr    lcd_line2
9A4A 3262        leas   2, s
9A4C cc0023      ldd    #35
9A4F 3406        pshs   a, b
9A51 bd42a3      jsr    read_integer
9A54 3262        leas   2, s
9A56 b61107      lda    number_ok
9A59 8100        cmpa   #0
9A5B 1027001e    lbeq   $9a7d
9A5F fc11aa      ldd    int_value
9A62 1083ff9c    cmpd   #-100
9A66 102d0013    lblt   $9a7d
9A6A fc11aa      ldd    int_value
9A6D 10830064    cmpd   #100
9A71 102e0008    lbgt   $9a7d
9A75 fc11aa      ldd    int_value
9A78 ed60        std    0, s
9A7A 7e9a82      jmp    $9a82
L9A7D:
9A7D cc0000      ldd    #0
9A80 ed60        std    0, s
L9A82:
9A82 cc0001      ldd    #1
9A85 ed62        std    2, s
9A87 ec60        ldd    0, s
9A89 10830000    cmpd   #0
9A8D 102c0012    lbge   $9aa3
9A91 ec62        ldd    2, s
9A93 53          comb
9A94 43          coma
9A95 c30001      addd   #1
9A98 ed62        std    2, s
9A9A ec60        ldd    0, s
9A9C 53          comb
9A9D 43          coma
9A9E c30001      addd   #1
9AA1 ed60        std    0, s
L9AA3:
9AA3 ec62        ldd    2, s
9AA5 3406        pshs   a, b
9AA7 ec62        ldd    2, s
9AA9 3406        pshs   a, b
9AAB bd9840      jsr    run_z
9AAE 3264        leas   4, s
9AB0 bd3cb6      jsr    lcd_blank_line2
9AB3 3266        leas   6, s
9AB5 39          rts

; ---- cmd_R_jog (9AB6)  from 9FB5
9AB6 327a        leas   -6, s
9AB8 bd3cb6      jsr    lcd_blank_line2
9ABB ccae67      ldd    #-20889            ; "R speed : "
9ABE 3406        pshs   a, b
9AC0 bd3c8b      jsr    lcd_line2
9AC3 3262        leas   2, s
9AC5 cc0023      ldd    #35
9AC8 3406        pshs   a, b
9ACA bd42a3      jsr    read_integer
9ACD 3262        leas   2, s
9ACF b61107      lda    number_ok
9AD2 8100        cmpa   #0
9AD4 1027001e    lbeq   $9af6
9AD8 fc11aa      ldd    int_value
9ADB 1083ff9c    cmpd   #-100
9ADF 102d0013    lblt   $9af6
9AE3 fc11aa      ldd    int_value
9AE6 10830064    cmpd   #100
9AEA 102e0008    lbgt   $9af6
9AEE fc11aa      ldd    int_value
9AF1 ed60        std    0, s
9AF3 7e9afb      jmp    $9afb
L9AF6:
9AF6 cc0000      ldd    #0
9AF9 ed60        std    0, s
L9AFB:
9AFB cc0001      ldd    #1
9AFE ed62        std    2, s
9B00 ec60        ldd    0, s
9B02 10830000    cmpd   #0
9B06 102c0012    lbge   $9b1c
9B0A ec62        ldd    2, s
9B0C 53          comb
9B0D 43          coma
9B0E c30001      addd   #1
9B11 ed62        std    2, s
9B13 ec60        ldd    0, s
9B15 53          comb
9B16 43          coma
9B17 c30001      addd   #1
9B1A ed60        std    0, s
L9B1C:
9B1C ec62        ldd    2, s
9B1E 3406        pshs   a, b
9B20 ec62        ldd    2, s
9B22 3406        pshs   a, b
9B24 bd98e6      jsr    run_r
9B27 3264        leas   4, s
9B29 bd3cb6      jsr    lcd_blank_line2
9B2C 3266        leas   6, s
9B2E 39          rts

; ---- cmd_W_vector (9B2F)  from 9FBB
9B2F 3272        leas   -14, s
9B31 ccffff      ldd    #-1
9B34 ed60        std    0, s
9B36 ec60        ldd    0, s
9B38 ed62        std    2, s
9B3A bd3cb6      jsr    lcd_blank_line2
9B3D ccae72      ldd    #-20878            ; "Speed : "
9B40 3406        pshs   a, b
9B42 bd3c8b      jsr    lcd_line2
9B45 3262        leas   2, s
9B47 cc0023      ldd    #35
9B4A 3406        pshs   a, b
9B4C bd42a3      jsr    read_integer
9B4F 3262        leas   2, s
9B51 b61107      lda    number_ok
9B54 8100        cmpa   #0
9B56 1027001b    lbeq   $9b75
9B5A fc11aa      ldd    int_value
9B5D 10830000    cmpd   #0
9B61 102d0010    lblt   $9b75
9B65 fc11aa      ldd    int_value
9B68 10830064    cmpd   #100
9B6C 102e0005    lbgt   $9b75
9B70 fc11aa      ldd    int_value
9B73 ed6a        std    10, s
L9B75:
9B75 bd3cb6      jsr    lcd_blank_line2
9B78 ccae7b      ldd    #-20869            ; "Angle : "
9B7B 3406        pshs   a, b
9B7D bd3c8b      jsr    lcd_line2
9B80 3262        leas   2, s
9B82 cc0023      ldd    #35
9B85 3406        pshs   a, b
9B87 bd42a3      jsr    read_integer
9B8A 3262        leas   2, s
9B8C b61107      lda    number_ok
9B8F 8100        cmpa   #0
9B91 1027001b    lbeq   $9bb0
9B95 fc11aa      ldd    int_value
9B98 10830000    cmpd   #0
9B9C 102d0010    lblt   $9bb0
9BA0 fc11aa      ldd    int_value
9BA3 10830167    cmpd   #359
9BA7 102e0005    lbgt   $9bb0
9BAB fc11aa      ldd    int_value
9BAE ed68        std    8, s
L9BB0:
9BB0 ec68        ldd    8, s
9BB2 1083005b    cmpd   #91
9BB6 102d001a    lblt   $9bd4
9BBA ec68        ldd    8, s
9BBC 108300b4    cmpd   #180
9BC0 102e0010    lbgt   $9bd4
9BC4 ec62        ldd    2, s
9BC6 53          comb
9BC7 43          coma
9BC8 c30001      addd   #1
9BCB ed62        std    2, s
9BCD cc00b4      ldd    #180
9BD0 a368        subd   8, s
9BD2 ed68        std    8, s
L9BD4:
9BD4 ec68        ldd    8, s
9BD6 108300b5    cmpd   #181
9BDA 102d0023    lblt   $9c01
9BDE ec68        ldd    8, s
9BE0 1083010e    cmpd   #270
9BE4 102e0019    lbgt   $9c01
9BE8 ec62        ldd    2, s
9BEA 53          comb
9BEB 43          coma
9BEC c30001      addd   #1
9BEF ed62        std    2, s
9BF1 ec60        ldd    0, s
9BF3 53          comb
9BF4 43          coma
9BF5 c30001      addd   #1
9BF8 ed60        std    0, s
9BFA ec68        ldd    8, s
9BFC 8300b4      subd   #180
9BFF ed68        std    8, s
L9C01:
9C01 ec68        ldd    8, s
9C03 1083010f    cmpd   #271
9C07 102d001a    lblt   $9c25
9C0B ec68        ldd    8, s
9C0D 10830167    cmpd   #359
9C11 102e0010    lbgt   $9c25
9C15 ec60        ldd    0, s
9C17 53          comb
9C18 43          coma
9C19 c30001      addd   #1
9C1C ed60        std    0, s
9C1E cc0168      ldd    #360
9C21 a368        subd   8, s
9C23 ed68        std    8, s
L9C25:
9C25 ec68        ldd    8, s
9C27 58          lslb
9C28 49          rola
9C29 108ead90    ldy    #-21104            ; COSINE_PERCENT
9C2D ecab        ldd    d, y
9C2F dd02        std    $02                ; temp_b
9C31 ec6a        ldd    10, s
9C33 bda45b      jsr    int_mul
9C36 ed6c        std    12, s
9C38 cc0064      ldd    #100
9C3B dd02        std    $02                ; temp_b
9C3D ec6c        ldd    12, s
9C3F bda4b7      jsr    int_div
9C42 ed66        std    6, s
9C44 cc00fe      ldd    #254
9C47 dd02        std    $02                ; temp_b
9C49 ec66        ldd    6, s
9C4B d403        andb   $03
9C4D 9402        anda   $02                ; temp_b
9C4F ed66        std    6, s
9C51 cc005a      ldd    #90
9C54 a368        subd   8, s
9C56 58          lslb
9C57 49          rola
9C58 108ead90    ldy    #-21104            ; COSINE_PERCENT
9C5C ecab        ldd    d, y
9C5E dd02        std    $02                ; temp_b
9C60 ec6a        ldd    10, s
9C62 bda45b      jsr    int_mul
9C65 ed6c        std    12, s
9C67 cc0064      ldd    #100
9C6A dd02        std    $02                ; temp_b
9C6C ec6c        ldd    12, s
9C6E bda4b7      jsr    int_div
9C71 ed64        std    4, s
9C73 cc00fe      ldd    #254
9C76 dd02        std    $02                ; temp_b
9C78 ec64        ldd    4, s
9C7A d403        andb   $03
9C7C 9402        anda   $02                ; temp_b
9C7E ed64        std    4, s
9C80 ec62        ldd    2, s
9C82 3406        pshs   a, b
9C84 ec68        ldd    8, s
9C86 3406        pshs   a, b
9C88 bd96f4      jsr    run_x
9C8B 3264        leas   4, s
9C8D ec60        ldd    0, s
9C8F 3406        pshs   a, b
9C91 ec66        ldd    6, s
9C93 3406        pshs   a, b
9C95 bd979a      jsr    run_y
9C98 3264        leas   4, s
9C9A bd3cb6      jsr    lcd_blank_line2
9C9D 326e        leas   14, s
9C9F 39          rts

; ---- check_offsets (9CA0)  from 9E0D
9CA0 327c        leas   -4, s
9CA2 cc1798      ldd    #6040              ; offset_max
9CA5 dd02        std    $02                ; temp_b
9CA7 cc183c      ldd    #6204              ; offset_x
9CAA bd317b      jsr    f_compare
9CAD 102e0012    lbgt   $9cc3
9CB1 cc1798      ldd    #6040              ; offset_max
9CB4 bd3165      jsr    f_neg
9CB7 dd02        std    $02                ; temp_b
9CB9 cc183c      ldd    #6204              ; offset_x
9CBC bd317b      jsr    f_compare
9CBF 102c000b    lbge   $9cce
L9CC3:
9CC3 cc17fc      ldd    #6140              ; f_zero
9CC6 dd02        std    $02                ; temp_b
9CC8 cc183c      ldd    #6204              ; offset_x
9CCB bd31a9      jsr    f_store
L9CCE:
9CCE cc1798      ldd    #6040              ; offset_max
9CD1 dd02        std    $02                ; temp_b
9CD3 cc1840      ldd    #6208              ; offset_y
9CD6 bd317b      jsr    f_compare
9CD9 102e0012    lbgt   $9cef
9CDD cc1798      ldd    #6040              ; offset_max
9CE0 bd3165      jsr    f_neg
9CE3 dd02        std    $02                ; temp_b
9CE5 cc1840      ldd    #6208              ; offset_y
9CE8 bd317b      jsr    f_compare
9CEB 102c000b    lbge   $9cfa
L9CEF:
9CEF cc17fc      ldd    #6140              ; f_zero
9CF2 dd02        std    $02                ; temp_b
9CF4 cc1840      ldd    #6208              ; offset_y
9CF7 bd31a9      jsr    f_store
L9CFA:
9CFA cc1798      ldd    #6040              ; offset_max
9CFD dd02        std    $02                ; temp_b
9CFF cc1844      ldd    #6212              ; offset_zr
9D02 bd317b      jsr    f_compare
9D05 102e0012    lbgt   $9d1b
9D09 cc1798      ldd    #6040              ; offset_max
9D0C bd3165      jsr    f_neg
9D0F dd02        std    $02                ; temp_b
9D11 cc1844      ldd    #6212              ; offset_zr
9D14 bd317b      jsr    f_compare
9D17 102c000b    lbge   $9d26
L9D1B:
9D1B cc17fc      ldd    #6140              ; f_zero
9D1E dd02        std    $02                ; temp_b
9D20 cc1844      ldd    #6212              ; offset_zr
9D23 bd31a9      jsr    f_store
L9D26:
9D26 3264        leas   4, s
9D28 39          rts

; ---- cmd_T_reset_all (9D29)  from A01F
9D29 3260        leas   0, s
9D2B bd64c2      jsr    defaults
9D2E cc17fc      ldd    #6140              ; f_zero
9D31 dd02        std    $02                ; temp_b
9D33 cc183c      ldd    #6204              ; offset_x
9D36 bd31a9      jsr    f_store
9D39 cc17fc      ldd    #6140              ; f_zero
9D3C dd02        std    $02                ; temp_b
9D3E cc1840      ldd    #6208              ; offset_y
9D41 bd31a9      jsr    f_store
9D44 cc17fc      ldd    #6140              ; f_zero
9D47 dd02        std    $02                ; temp_b
9D49 cc1844      ldd    #6212              ; offset_zr
9D4C bd31a9      jsr    f_store
9D4F bd6c66      jsr    encoder_clear
9D52 3260        leas   0, s
9D54 39          rts

; ---- main (9D55)  from 306F
9D55 32e8de      leas   -34, s
9D58 8600        lda    #0
9D5A b70e06      sta    DAC_X
9D5D 8600        lda    #0
9D5F b70e07      sta    DAC_Y
9D62 8600        lda    #0
9D64 b70e08      sta    DAC_ZR
9D67 cc0000      ldd    #0
9D6A fd2e93      std    keypad_box_reads_4
9D6D cc0000      ldd    #0
9D70 ede818      std    24, s
9D73 ece818      ldd    24, s
9D76 ede81a      std    26, s
9D79 ede81c      std    28, s
9D7C cc0000      ldd    #0
9D7F ed60        std    0, s
9D81 ec60        ldd    0, s
9D83 ed62        std    2, s
9D85 ede816      std    22, s
9D88 bd3a3b      jsr    lcd_init
9D8B bd67a2      jsr    init_variables
9D8E bd8837      jsr    init_constants
9D91 cc07d0      ldd    #2000
9D94 3406        pshs   a, b
9D96 bd396b      jsr    delay
9D99 3262        leas   2, s
9D9B 8601        lda    #1
9D9D 3402        pshs   a
9D9F bd6c33      jsr    drive_enable
9DA2 3261        leas   1, s
9DA4 bd3a3b      jsr    lcd_init
9DA7 bd6c66      jsr    encoder_clear
9DAA bd87e7      jsr    restore_position
9DAD bd6752      jsr    serial_init
9DB0 b60a00      lda    KEYPAD_LCD_DATA
9DB3 a7e81f      sta    31, s
9DB6 b60c00      lda    IO_0C00_UNKNOWN
9DB9 a7e81e      sta    30, s
9DBC bd73df      jsr    load_tolerance_texts
9DBF bd8ef4      jsr    load_automag_table
9DC2 bd3c5b      jsr    lcd_clear
9DC5 c680        ldb    #-128
9DC7 b60e00      lda    LIMIT_SWITCHES
9DCA d702        stb    $02                ; temp_b
9DCC 9402        anda   $02                ; temp_b
9DCE 8100        cmpa   #0
9DD0 1026000e    lbne   $9de2
9DD4 cc0001      ldd    #1
9DD7 fd11e2      std    axes_type
9DDA 8600        lda    #0
9DDC b71130      sta    third_axis_type
9DDF 7e9e0a      jmp    $9e0a
L9DE2:
9DE2 c630        ldb    #48
9DE4 b60e00      lda    LIMIT_SWITCHES
9DE7 d702        stb    $02                ; temp_b
9DE9 9402        anda   $02                ; temp_b
9DEB 8130        cmpa   #48
9DED 1026000e    lbne   $9dff
9DF1 cc0003      ldd    #3
9DF4 fd11e2      std    axes_type
9DF7 8602        lda    #2
9DF9 b71130      sta    third_axis_type
9DFC 7e9e0a      jmp    $9e0a
L9DFF:
9DFF cc0002      ldd    #2
9E02 fd11e2      std    axes_type
9E05 8601        lda    #1
9E07 b71130      sta    third_axis_type
L9E0A:
9E0A bd64c2      jsr    defaults
9E0D bd9ca0      jsr    check_offsets
9E10 fc11e2      ldd    axes_type
9E13 10830001    cmpd   #1
9E17 1026000f    lbne   $9e2a
9E1B cc0003      ldd    #3
9E1E fd2dc9      std    column_shift_x
9E21 cc0004      ldd    #4
9E24 fd2dcb      std    column_shift_y
9E27 7e9e36      jmp    $9e36
L9E2A:
9E2A cc0000      ldd    #0
9E2D fd2dcb      std    column_shift_y
9E30 fc2dcb      ldd    column_shift_y
9E33 fd2dc9      std    column_shift_x
L9E36:
9E36 cc0003      ldd    #3
9E39 3406        pshs   a, b
9E3B bd3988      jsr    keypad_read_row
9E3E 3262        leas   2, s
9E40 10830001    cmpd   #1
9E44 1026001b    lbne   $9e63
9E48 bd62dc      jsr    defaults_full
9E4B cc0005      ldd    #5
9E4E fd2de7      std    never_read_2DE7
9E51 cc0004      ldd    #4
9E54 fd2de5      std    never_used_2DE5
9E57 cc0005      ldd    #5
9E5A fd1206      std    never_read_1206
9E5D cc0002      ldd    #2
9E60 fd2ded      std    never_read_2DED
L9E63:
9E63 86ff        lda    #-1
9E65 3402        pshs   a
9E67 bd6cd9      jsr    xy_speed_range
9E6A 3261        leas   1, s
9E6C 8601        lda    #1
9E6E b71183      sta    never_read_1183
9E71 fc2de5      ldd    never_used_2DE5
9E74 ede814      std    20, s
9E77 cc0000      ldd    #0
9E7A ed64        std    4, s
9E7C ec64        ldd    4, s
9E7E ed66        std    6, s
9E80 bd96b5      jsr    fill_unused_table
L9E83:
9E83 7e9e89      jmp    $9e89
L9E86:
9E86 7e9e83      jmp    $9e83
L9E89:
9E89 cc125c      ldd    #4700              ; pos_x
9E8C dd02        std    $02                ; temp_b
9E8E cc18e8      ldd    #6376              ; pos_before_x
9E91 bd31a9      jsr    f_store
9E94 cc126c      ldd    #4716              ; pos_y
9E97 dd02        std    $02                ; temp_b
9E99 cc18ec      ldd    #6380              ; pos_before_y
9E9C bd31a9      jsr    f_store
9E9F cc127c      ldd    #4732              ; pos_zr
9EA2 dd02        std    $02                ; temp_b
9EA4 cc18f0      ldd    #6384              ; pos_before_zr
9EA7 bd31a9      jsr    f_store
9EAA bd733a      jsr    show_position_all
9EAD bd3ffe      jsr    get_key_or_serial
9EB0 bd94de      jsr    read_magnification
9EB3 b61181      lda    automag_on
9EB6 8100        cmpa   #0
9EB8 10270003    lbeq   $9ebf
9EBC bd91eb      jsr    automag_speed
L9EBF:
9EBF b61100      lda    command
9EC2 8100        cmpa   #0
9EC4 10270013    lbeq   $9edb
9EC8 b61100      lda    command
9ECB 817e        cmpa   #126
9ECD 1027000a    lbeq   $9edb
9ED1 cc0003      ldd    #3
9ED4 3406        pshs   a, b
9ED6 bda43a      jsr    lcd_block_mark
9ED9 3262        leas   2, s
L9EDB:
9EDB b60800      lda    KEYPAD_LCD_CONTROL
9EDE 8104        cmpa   #4
9EE0 10260009    lbne   $9eed
9EE4 cc0001      ldd    #1
9EE7 fd2e93      std    keypad_box_reads_4
9EEA 7e9ef3      jmp    $9ef3
L9EED:
9EED cc0000      ldd    #0
9EF0 fd2e93      std    keypad_box_reads_4
L9EF3:
9EF3 f61100      ldb    command
9EF6 1d          sex
9EF7 dd02        std    $02                ; temp_b
9EF9 3410        pshs   x
9EFB 108eae84    ldy    #-20860            ; MAIN_KEYS
9EFF cc0033      ldd    #51
L9F02:
9F02 aea1        ldx    , y++
9F04 9c02        cmpx   $02                ; temp_b
9F06 270a        beq    $9f12
9F08 830001      subd   #1
9F0B 26f5        bne    $9f02
9F0D 3510        puls   x
9F0F 160123      lbra   $a035
L9F12:
9F12 53          comb
9F13 43          coma
9F14 c30034      addd   #52
9F17 58          lslb
9F18 49          rola
9F19 c3aeea      addd   #-20758            ; MAIN_KEY_TARGETS
9F1C 1f02        tfr    d, y
9F1E 3510        puls   x
9F20 6eb4        jmp    [, y]
L9F22:
9F22 869d        lda    #-99
9F24 3402        pshs   a
9F26 bd6cd9      jsr    xy_speed_range
9F29 3261        leas   1, s
9F2B 7ea035      jmp    $a035
L9F2E:
9F2E 8663        lda    #99
9F30 3402        pshs   a
9F32 bd6cd9      jsr    xy_speed_range
9F35 3261        leas   1, s
9F37 7ea035      jmp    $a035
L9F3A:
9F3A bd46c1      jsr    cmd_query_xy
9F3D bd6b60      jsr    read_encoders
9F40 7ea035      jmp    $a035
L9F43:
9F43 bd4775      jsr    cmd_a_query_xyz
9F46 7ea035      jmp    $a035
L9F49:
9F49 bd4992      jsr    cmd_b_query_z
9F4C 7ea035      jmp    $a035
L9F4F:
9F4F bd4b1b      jsr    cmd_c_status_z
9F52 7ea035      jmp    $a035
L9F55:
9F55 bd6e34      jsr    cmd_d_z_range
9F58 7ea035      jmp    $a035
L9F5B:
9F5B bd487c      jsr    cmd_h_query_xyr
9F5E 7ea035      jmp    $a035
L9F61:
9F61 bd4a0e      jsr    cmd_i_query_r
9F64 7ea035      jmp    $a035
L9F67:
9F67 bd4b86      jsr    cmd_j_status_r
9F6A 7ea035      jmp    $a035
L9F6D:
9F6D bd6e71      jsr    cmd_l_r_range
9F70 7ea035      jmp    $a035
L9F73:
9F73 bd4a8a      jsr    cmd_H_status_xy
9F76 7ea035      jmp    $a035
L9F79:
9F79 bd9654      jsr    cmd_M_magnification
9F7C 7ea035      jmp    $a035
L9F7F:
9F7F bd967f      jsr    stop_all
9F82 bd5456      jsr    cmd_O_set_xy
9F85 7ea035      jmp    $a035
L9F88:
9F88 7ea035      jmp    $a035
L9F8B:
9F8B bd6635      jsr    cmd_n
9F8E 7ea035      jmp    $a035
L9F91:
9F91 bd6645      jsr    cmd_o
9F94 7ea035      jmp    $a035
L9F97:
9F97 bd55b0      jsr    cmd_e_set_z
9F9A 7ea035      jmp    $a035
L9F9D:
9F9D bd5698      jsr    cmd_m_set_r
9FA0 7ea035      jmp    $a035
L9FA3:
9FA3 bd994b      jsr    cmd_X_jog
9FA6 7ea035      jmp    $a035
L9FA9:
9FA9 bd99c4      jsr    cmd_Y_jog
9FAC 7ea035      jmp    $a035
L9FAF:
9FAF bd9a3d      jsr    cmd_Z_jog
9FB2 7ea035      jmp    $a035
L9FB5:
9FB5 bd9ab6      jsr    cmd_R_jog
9FB8 7ea035      jmp    $a035
L9FBB:
9FBB bd9b2f      jsr    cmd_W_vector
9FBE 7ea035      jmp    $a035
L9FC1:
9FC1 bd6dc7      jsr    cmd_P_xy_range
9FC4 7ea035      jmp    $a035
L9FC7:
9FC7 bd5780      jsr    cmd_L_backlash_xy
9FCA 7ea035      jmp    $a035
L9FCD:
9FCD bd5b4e      jsr    cmd_r_backlash
9FD0 7ea035      jmp    $a035
L9FD3:
9FD3 bd58c4      jsr    cmd_v_backlash_xyr
9FD6 7ea035      jmp    $a035
L9FD9:
9FD9 bd57fd      jsr    cmd_w_backlash_xyz
9FDC 7ea035      jmp    $a035
L9FDF:
9FDF bd59ad      jsr    cmd_x_backlash
9FE2 7ea035      jmp    $a035
L9FE5:
9FE5 bd5a22      jsr    cmd_y_backlash
9FE8 7ea035      jmp    $a035
L9FEB:
9FEB bd5a97      jsr    cmd_z_backlash
9FEE 7ea035      jmp    $a035
L9FF1:
9FF1 8647        lda    #71
9FF3 b71100      sta    command
L9FF6:
9FF6 bd4bfe      jsr    goto_dispatch
9FF9 7ea035      jmp    $a035
L9FFC:
9FFC 8667        lda    #103
9FFE b71100      sta    command
LA001:
A001 bd4bfe      jsr    goto_dispatch
A004 7ea035      jmp    $a035
LA007:
A007 bd4bfe      jsr    goto_dispatch
A00A 7ea035      jmp    $a035
LA00D:
A00D bd967f      jsr    stop_all
A010 7ea035      jmp    $a035
LA013:
A013 bd6655      jsr    cmd_F_menu
A016 7ea035      jmp    $a035
LA019:
A019 bd4bc1      jsr    cmd_C_stage_type
A01C 7ea035      jmp    $a035
LA01F:
A01F bd9d29      jsr    cmd_T_reset_all
A022 7ea035      jmp    $a035
LA025:
A025 cc0000      ldd    #0
A028 3406        pshs   a, b
A02A bda43a      jsr    lcd_block_mark
A02D 3262        leas   2, s
A02F 7ea035      jmp    $a035
LA032:
A032 7ea035      jmp    $a035
LA035:
A035 f6111b      ldb    mask_sw_x_pos
A038 b60e00      lda    LIMIT_SWITCHES
A03B d702        stb    $02                ; temp_b
A03D 9402        anda   $02                ; temp_b
A03F 8100        cmpa   #0
A041 1027001d    lbeq   $a062
A045 b6110f      lda    dir_x
A048 8100        cmpa   #0
A04A 102f0014    lble   $a062
A04E cc0000      ldd    #0
A051 fd2e01      std    speed_x
A054 fc2e01      ldd    speed_x
A057 1f98        tfr    b, a
A059 b7110f      sta    dir_x
A05C b70e06      sta    DAC_X
A05F 7ea08c      jmp    $a08c
LA062:
A062 f6111a      ldb    mask_sw_x_neg
A065 b60e00      lda    LIMIT_SWITCHES
A068 d702        stb    $02                ; temp_b
A06A 9402        anda   $02                ; temp_b
A06C 8100        cmpa   #0
A06E 1027001a    lbeq   $a08c
A072 b6110f      lda    dir_x
A075 8100        cmpa   #0
A077 102c0011    lbge   $a08c
A07B cc0000      ldd    #0
A07E fd2e01      std    speed_x
A081 fc2e01      ldd    speed_x
A084 1f98        tfr    b, a
A086 b7110f      sta    dir_x
A089 b70e06      sta    DAC_X
LA08C:
A08C b61181      lda    automag_on
A08F 8100        cmpa   #0
A091 1027002d    lbeq   $a0c2
A095 fc2dff      ldd    automag_percent
A098 dd02        std    $02                ; temp_b
A09A fc2e01      ldd    speed_x
A09D bda45b      jsr    int_mul
A0A0 ede820      std    32, s
A0A3 cc0064      ldd    #100
A0A6 dd02        std    $02                ; temp_b
A0A8 ece820      ldd    32, s
A0AB bda4b7      jsr    int_div
A0AE ede820      std    32, s
A0B1 cc00fe      ldd    #254
A0B4 dd02        std    $02                ; temp_b
A0B6 ece820      ldd    32, s
A0B9 d403        andb   $03
A0BB 9402        anda   $02                ; temp_b
A0BD ed6c        std    12, s
A0BF 7ea0cf      jmp    $a0cf
LA0C2:
A0C2 cc0002      ldd    #2
A0C5 dd02        std    $02                ; temp_b
A0C7 fc2e01      ldd    speed_x
A0CA bda45b      jsr    int_mul
A0CD ed6c        std    12, s
LA0CF:
A0CF b6110f      lda    dir_x
A0D2 8100        cmpa   #0
A0D4 102700a7    lbeq   $a17f
A0D8 b61181      lda    automag_on
A0DB bda567      jsr    not_byte
A0DE 8100        cmpa   #0
A0E0 10270009    lbeq   $a0ed
A0E4 b61180      lda    xy_range
A0E7 8103        cmpa   #3
A0E9 1027001e    lbeq   $a10b
LA0ED:
A0ED b61181      lda    automag_on
A0F0 8100        cmpa   #0
A0F2 10270079    lbeq   $a16f
A0F6 fc2df1      ldd    automag_range
A0F9 10830003    cmpd   #3
A0FD 1026006e    lbne   $a16f
A101 ec6c        ldd    12, s
A103 1083001e    cmpd   #30
A107 102f0064    lble   $a16f
LA10B:
A10B cc18e8      ldd    #6376              ; pos_before_x
A10E dd02        std    $02                ; temp_b
A110 cc125c      ldd    #4700              ; pos_x
A113 bd317b      jsr    f_compare
A116 10260010    lbne   $a12a
A11A ec6c        ldd    12, s
A11C 10830000    cmpd   #0
A120 10270006    lbeq   $a12a
A124 fc11ee      ldd    start_speed
A127 ede81c      std    28, s
LA12A:
A12A ece81c      ldd    28, s
A12D 10a36c      cmpd   12, s
A130 102c000f    lbge   $a143
A134 ece81c      ldd    28, s
A137 ede812      std    18, s
A13A ece81c      ldd    28, s
A13D c30002      addd   #2
A140 ede81c      std    28, s
LA143:
A143 ece81c      ldd    28, s
A146 10a36c      cmpd   12, s
A149 102f000f    lble   $a15c
A14D ece81c      ldd    28, s
A150 ede812      std    18, s
A153 ece81c      ldd    28, s
A156 830002      subd   #2
A159 ede81c      std    28, s
LA15C:
A15C ece81c      ldd    28, s
A15F 10a36c      cmpd   12, s
A162 10260006    lbne   $a16c
A166 ece81c      ldd    28, s
A169 ede812      std    18, s
LA16C:
A16C 7ea177      jmp    $a177
LA16F:
A16F ec6c        ldd    12, s
A171 ede81c      std    28, s
A174 ede812      std    18, s
LA177:
A177 ece812      ldd    18, s
A17A 1f98        tfr    b, a
A17C b70e06      sta    DAC_X
LA17F:
A17F f6111d      ldb    mask_sw_y_pos
A182 b60e00      lda    LIMIT_SWITCHES
A185 d702        stb    $02                ; temp_b
A187 9402        anda   $02                ; temp_b
A189 8100        cmpa   #0
A18B 1027001d    lbeq   $a1ac
A18F b61111      lda    dir_y
A192 8100        cmpa   #0
A194 102f0014    lble   $a1ac
A198 cc0000      ldd    #0
A19B fd2e03      std    speed_y
A19E fc2e03      ldd    speed_y
A1A1 1f98        tfr    b, a
A1A3 b71111      sta    dir_y
A1A6 b70e07      sta    DAC_Y
A1A9 7ea1d6      jmp    $a1d6
LA1AC:
A1AC f6111c      ldb    mask_sw_y_neg
A1AF b60e00      lda    LIMIT_SWITCHES
A1B2 d702        stb    $02                ; temp_b
A1B4 9402        anda   $02                ; temp_b
A1B6 8100        cmpa   #0
A1B8 1027001a    lbeq   $a1d6
A1BC b61111      lda    dir_y
A1BF 8100        cmpa   #0
A1C1 102c0011    lbge   $a1d6
A1C5 cc0000      ldd    #0
A1C8 fd2e03      std    speed_y
A1CB fc2e03      ldd    speed_y
A1CE 1f98        tfr    b, a
A1D0 b71111      sta    dir_y
A1D3 b70e07      sta    DAC_Y
LA1D6:
A1D6 b61181      lda    automag_on
A1D9 8100        cmpa   #0
A1DB 1027002d    lbeq   $a20c
A1DF fc2dff      ldd    automag_percent
A1E2 dd02        std    $02                ; temp_b
A1E4 fc2e03      ldd    speed_y
A1E7 bda45b      jsr    int_mul
A1EA ede820      std    32, s
A1ED cc0064      ldd    #100
A1F0 dd02        std    $02                ; temp_b
A1F2 ece820      ldd    32, s
A1F5 bda4b7      jsr    int_div
A1F8 ede820      std    32, s
A1FB cc00fe      ldd    #254
A1FE dd02        std    $02                ; temp_b
A200 ece820      ldd    32, s
A203 d403        andb   $03
A205 9402        anda   $02                ; temp_b
A207 ed6a        std    10, s
A209 7ea219      jmp    $a219
LA20C:
A20C cc0002      ldd    #2
A20F dd02        std    $02                ; temp_b
A211 fc2e03      ldd    speed_y
A214 bda45b      jsr    int_mul
A217 ed6a        std    10, s
LA219:
A219 b61111      lda    dir_y
A21C 8100        cmpa   #0
A21E 102700a8    lbeq   $a2ca
A222 b61181      lda    automag_on
A225 bda567      jsr    not_byte
A228 8100        cmpa   #0
A22A 10270009    lbeq   $a237
A22E b61180      lda    xy_range
A231 8103        cmpa   #3
A233 1027001e    lbeq   $a255
LA237:
A237 b61181      lda    automag_on
A23A 8100        cmpa   #0
A23C 1027007a    lbeq   $a2ba
A240 fc2df1      ldd    automag_range
A243 10830003    cmpd   #3
A247 1026006f    lbne   $a2ba
A24B ec6a        ldd    10, s
A24D 1083001e    cmpd   #30
A251 102f0065    lble   $a2ba
LA255:
A255 cc18ec      ldd    #6380              ; pos_before_y
A258 dd02        std    $02                ; temp_b
A25A cc126c      ldd    #4716              ; pos_y
A25D bd317b      jsr    f_compare
A260 10260011    lbne   $a275
A264 fc2e03      ldd    speed_y
A267 10830000    cmpd   #0
A26B 10270006    lbeq   $a275
A26F fc11ee      ldd    start_speed
A272 ede81a      std    26, s
LA275:
A275 ece81a      ldd    26, s
A278 10a36a      cmpd   10, s
A27B 102c000f    lbge   $a28e
A27F ece81a      ldd    26, s
A282 ede810      std    16, s
A285 ece81a      ldd    26, s
A288 c30002      addd   #2
A28B ede81a      std    26, s
LA28E:
A28E ece81a      ldd    26, s
A291 10a36a      cmpd   10, s
A294 102f000f    lble   $a2a7
A298 ece81a      ldd    26, s
A29B ede810      std    16, s
A29E ece81a      ldd    26, s
A2A1 830002      subd   #2
A2A4 ede81a      std    26, s
LA2A7:
A2A7 ece81a      ldd    26, s
A2AA 10a36a      cmpd   10, s
A2AD 10260006    lbne   $a2b7
A2B1 ece81a      ldd    26, s
A2B4 ede810      std    16, s
LA2B7:
A2B7 7ea2c2      jmp    $a2c2
LA2BA:
A2BA ec6a        ldd    10, s
A2BC ede81a      std    26, s
A2BF ede810      std    16, s
LA2C2:
A2C2 ece810      ldd    16, s
A2C5 1f98        tfr    b, a
A2C7 b70e07      sta    DAC_Y
LA2CA:
A2CA b61130      lda    third_axis_type
A2CD 8101        cmpa   #1
A2CF 10260057    lbne   $a32a
A2D3 f61128      ldb    mask_sw_z_pos
A2D6 b60e00      lda    LIMIT_SWITCHES
A2D9 d702        stb    $02                ; temp_b
A2DB 9402        anda   $02                ; temp_b
A2DD 8100        cmpa   #0
A2DF 1027001d    lbeq   $a300
A2E3 b61126      lda    dir_zr
A2E6 8100        cmpa   #0
A2E8 102f0014    lble   $a300
A2EC cc0000      ldd    #0
A2EF fd2e05      std    speed_zr
A2F2 fc2e05      ldd    speed_zr
A2F5 1f98        tfr    b, a
A2F7 b71126      sta    dir_zr
A2FA b70e08      sta    DAC_ZR
A2FD 7ea32a      jmp    $a32a
LA300:
A300 f61129      ldb    mask_sw_z_neg
A303 b60e00      lda    LIMIT_SWITCHES
A306 d702        stb    $02                ; temp_b
A308 9402        anda   $02                ; temp_b
A30A 8100        cmpa   #0
A30C 1027001a    lbeq   $a32a
A310 b61126      lda    dir_zr
A313 8100        cmpa   #0
A315 102c0011    lbge   $a32a
A319 cc0000      ldd    #0
A31C fd2e05      std    speed_zr
A31F fc2e05      ldd    speed_zr
A322 1f98        tfr    b, a
A324 b71126      sta    dir_zr
A327 b70e08      sta    DAC_ZR
LA32A:
A32A b61181      lda    automag_on
A32D 8100        cmpa   #0
A32F 1027002d    lbeq   $a360
A333 fc2e77      ldd    zr_percent
A336 dd02        std    $02                ; temp_b
A338 fc2e05      ldd    speed_zr
A33B bda45b      jsr    int_mul
A33E ede820      std    32, s
A341 cc0064      ldd    #100
A344 dd02        std    $02                ; temp_b
A346 ece820      ldd    32, s
A349 bda4b7      jsr    int_div
A34C ede820      std    32, s
A34F cc00fe      ldd    #254
A352 dd02        std    $02                ; temp_b
A354 ece820      ldd    32, s
A357 d403        andb   $03
A359 9402        anda   $02                ; temp_b
A35B ed68        std    8, s
A35D 7ea36d      jmp    $a36d
LA360:
A360 cc0002      ldd    #2
A363 dd02        std    $02                ; temp_b
A365 fc2e05      ldd    speed_zr
A368 bda45b      jsr    int_mul
A36B ed68        std    8, s
LA36D:
A36D b61126      lda    dir_zr
A370 8100        cmpa   #0
A372 1027007b    lbeq   $a3f1
A376 fc2e79      ldd    zr_range
A379 10830001    cmpd   #1
A37D 102f0062    lble   $a3e3
A381 cc18f0      ldd    #6384              ; pos_before_zr
A384 dd02        std    $02                ; temp_b
A386 cc127c      ldd    #4732              ; pos_zr
A389 bd317b      jsr    f_compare
A38C 10260011    lbne   $a3a1
A390 fc2e05      ldd    speed_zr
A393 10830000    cmpd   #0
A397 10270006    lbeq   $a3a1
A39B fc11ee      ldd    start_speed
A39E ede818      std    24, s
LA3A1:
A3A1 ece818      ldd    24, s
A3A4 10a368      cmpd   8, s
A3A7 102c000e    lbge   $a3b9
A3AB ece818      ldd    24, s
A3AE ed6e        std    14, s
A3B0 ece818      ldd    24, s
A3B3 c30002      addd   #2
A3B6 ede818      std    24, s
LA3B9:
A3B9 ece818      ldd    24, s
A3BC 10a368      cmpd   8, s
A3BF 102f000e    lble   $a3d1
A3C3 ece818      ldd    24, s
A3C6 ed6e        std    14, s
A3C8 ece818      ldd    24, s
A3CB 830002      subd   #2
A3CE ede818      std    24, s
LA3D1:
A3D1 ece818      ldd    24, s
A3D4 10a368      cmpd   8, s
A3D7 10260005    lbne   $a3e0
A3DB ece818      ldd    24, s
A3DE ed6e        std    14, s
LA3E0:
A3E0 7ea3ea      jmp    $a3ea
LA3E3:
A3E3 ec68        ldd    8, s
A3E5 ede818      std    24, s
A3E8 ed6e        std    14, s
LA3EA:
A3EA ec6e        ldd    14, s
A3EC 1f98        tfr    b, a
A3EE b70e08      sta    DAC_ZR
LA3F1:
A3F1 ccaf50      ldd    #-20656            ; K_WRONG_2000_MAIN
A3F4 dd02        std    $02                ; temp_b
A3F6 cc2e07      ldd    #11783             ; magnification
A3F9 bd317b      jsr    f_compare
A3FC 10260024    lbne   $a424
A400 c69f        ldb    #-97
A402 b61104      lda    control_copy
A405 d702        stb    $02                ; temp_b
A407 9402        anda   $02                ; temp_b
A409 a7e820      sta    32, s
A40C fc2df1      ldd    automag_range
A40F 108eaa17    ldy    #-21993            ; RANGE_BITS
A413 a6ab        lda    d, y
A415 a7e821      sta    33, s
A418 a6e820      lda    32, s
A41B abe821      adda   33, s
A41E b71104      sta    control_copy
A421 b70e0e      sta    CONTROL
LA424:
A424 cc0064      ldd    #100
A427 3406        pshs   a, b
A429 bd396b      jsr    delay
A42C 3262        leas   2, s
A42E 8600        lda    #0
A430 b72d1c      sta    never_read_2D1C
A433 7e9e86      jmp    $9e86

; ---- unused_drop_34_bytes (A436)  from nowhere
A436 32e822      leas   34, s
A439 39          rts

; ---- lcd_block_mark (A43A)  from 9ED6 A02A
A43A 327e        leas   -2, s
A43C ec64        ldd    4, s
A43E fd2deb      std    lcd_mark_argument
A441 cc0020      ldd    #32
A444 3406        pshs   a, b
A446 bd39fb      jsr    lcd_command
A449 3262        leas   2, s
A44B cc0003      ldd    #3
A44E b32deb      subd   lcd_mark_argument
A451 3406        pshs   a, b
A453 bd3a1b      jsr    lcd_data
A456 3262        leas   2, s
A458 3262        leas   2, s
A45A 39          rts

; ---- int_mul (A45B)  from 4079 44A0 44E7 4519 45BD 740D 745C 74AB 74F1 7659 77E0 786F
A45B dd00        std    $00                ; temp_a
A45D d602        ldb    $02                ; temp_b
A45F 8580        bita   #-128
A461 260a        bne    $a46d
A463 c580        bitb   #-128
A465 261a        bne    $a481
A467 bda57d      jsr    uint_mul
A46A dc00        ldd    $00                ; temp_a
A46C 39          rts
LA46D:
A46D c580        bitb   #-128
A46F 262a        bne    $a49b
A471 cc0000      ldd    #0
A474 9300        subd   $00                ; temp_a
A476 dd00        std    $00                ; temp_a
A478 bda57d      jsr    uint_mul
A47B cc0000      ldd    #0
A47E 9300        subd   $00                ; temp_a
A480 39          rts
LA481:
A481 109e02      ldy    $02                ; temp_b
A484 3420        pshs   y
A486 cc0000      ldd    #0
A489 9302        subd   $02                ; temp_b
A48B dd02        std    $02                ; temp_b
A48D bda57d      jsr    uint_mul
A490 cc0000      ldd    #0
A493 9300        subd   $00                ; temp_a
A495 3520        puls   y
A497 109f02      sty    $02                ; temp_b
A49A 39          rts
LA49B:
A49B dc02        ldd    $02                ; temp_b
A49D 3406        pshs   a, b
A49F cc0000      ldd    #0
A4A2 9300        subd   $00                ; temp_a
A4A4 dd00        std    $00                ; temp_a
A4A6 cc0000      ldd    #0
A4A9 9302        subd   $02                ; temp_b
A4AB dd02        std    $02                ; temp_b
A4AD bda57d      jsr    uint_mul
A4B0 3506        puls   a, b
A4B2 dd02        std    $02                ; temp_b
A4B4 dc00        ldd    $00                ; temp_a
A4B6 39          rts

; ---- int_div (A4B7)  from 4466 44C7 44F9 4558 7856 7F02 8163 84FB 9141 9166 941E 9443
A4B7 dd00        std    $00                ; temp_a
A4B9 d602        ldb    $02                ; temp_b
A4BB 8580        bita   #-128
A4BD 260a        bne    $a4c9
A4BF c580        bitb   #-128
A4C1 261a        bne    $a4dd
A4C3 bda5c7      jsr    uint_div
A4C6 dc00        ldd    $00                ; temp_a
A4C8 39          rts
LA4C9:
A4C9 c580        bitb   #-128
A4CB 262c        bne    $a4f9
A4CD cc0000      ldd    #0
A4D0 9300        subd   $00                ; temp_a
A4D2 dd00        std    $00                ; temp_a
A4D4 bda5c7      jsr    uint_div
A4D7 cc0000      ldd    #0
A4DA 9300        subd   $00                ; temp_a
A4DC 39          rts
LA4DD:
A4DD dc02        ldd    $02                ; temp_b
A4DF 3406        pshs   a, b
A4E1 cc0000      ldd    #0
A4E4 9302        subd   $02                ; temp_b
A4E6 dd02        std    $02                ; temp_b
A4E8 bda5c7      jsr    uint_div
A4EB cc0000      ldd    #0
A4EE 9300        subd   $00                ; temp_a
A4F0 dd00        std    $00                ; temp_a
A4F2 3506        puls   a, b
A4F4 dd02        std    $02                ; temp_b
A4F6 dc00        ldd    $00                ; temp_a
A4F8 39          rts
LA4F9:
A4F9 dc02        ldd    $02                ; temp_b
A4FB 3406        pshs   a, b
A4FD cc0000      ldd    #0
A500 9300        subd   $00                ; temp_a
A502 dd00        std    $00                ; temp_a
A504 cc0000      ldd    #0
A507 9302        subd   $02                ; temp_b
A509 dd02        std    $02                ; temp_b
A50B bda5c7      jsr    uint_div
A50E 3506        puls   a, b
A510 dd02        std    $02                ; temp_b
A512 dc00        ldd    $00                ; temp_a
A514 39          rts

; ---- byte_div (A515)  from 4B28
A515 7ea628      jmp    $a628

; ---- int_shift_right (A518)  from 3A09 3A29
A518 3406        pshs   a, b
A51A dc02        ldd    $02                ; temp_b
A51C 2604        bne    $a522
A51E 3506        puls   a, b
A520 2022        bra    $a544
LA522:
A522 830010      subd   #16
A525 2512        bcs    $a539
A527 c480        andb   #-128
A529 2607        bne    $a532
A52B 3262        leas   2, s
A52D cc0000      ldd    #0
A530 2012        bra    $a544
LA532:
A532 3262        leas   2, s
A534 ccffff      ldd    #-1
A537 200b        bra    $a544
LA539:
A539 3506        puls   a, b
A53B 109e02      ldy    $02                ; temp_b
LA53E:
A53E 47          asra
A53F 56          rorb
A540 313f        leay   -1, y
A542 26fa        bne    $a53e
LA544:
A544 39          rts

; ---- int_shift_left (A545)  from 39F1
A545 3406        pshs   a, b
A547 dc02        ldd    $02                ; temp_b
A549 2604        bne    $a54f
A54B 3506        puls   a, b
A54D 2017        bra    $a566
LA54F:
A54F 830010      subd   #16
A552 2507        bcs    $a55b
A554 3262        leas   2, s
A556 cc0000      ldd    #0
A559 200b        bra    $a566
LA55B:
A55B 3506        puls   a, b
A55D 109e02      ldy    $02                ; temp_b
LA560:
A560 58          lslb
A561 49          rola
A562 313f        leay   -1, y
A564 26fa        bne    $a560
LA566:
A566 39          rts

; ---- not_byte (A567)  from 4CEC 4D4B 4DFE 4EBF 4F14 4FDC 5117 51E3 5238 52DA 5415 54A0
A567 4d          tsta
A568 2603        bne    $a56d
A56A 8601        lda    #1
A56C 39          rts
LA56D:
A56D 4f          clra
A56E 39          rts

; ---- not_int (A56F)  from 6D4C 7208
A56F 830000      subd   #0
A572 2605        bne    $a579
A574 cc0001      ldd    #1
A577 2003        bra    $a57c
LA579:
A579 cc0000      ldd    #0
LA57C:
A57C 39          rts

; ---- uint_mul (A57D)  from A467 A478 A48D A4AD
A57D 3410        pshs   x
A57F 9e00        ldx    $00                ; temp_a
A581 8c0000      cmpx   #0
A584 2604        bne    $a58a
A586 9f00        stx    $00                ; temp_a
A588 203a        bra    $a5c4
LA58A:
A58A 9e02        ldx    $02                ; temp_b
A58C 8c0000      cmpx   #0
A58F 2604        bne    $a595
A591 9f00        stx    $00                ; temp_a
A593 202f        bra    $a5c4
LA595:
A595 9e02        ldx    $02                ; temp_b
A597 3410        pshs   x
A599 cc0000      ldd    #0
A59C 0d02        tst    $02                ; temp_b
A59E 270f        beq    $a5af
A5A0 8e0008      ldx    #8
LA5A3:
A5A3 58          lslb
A5A4 49          rola
A5A5 0802        lsl    $02                ; temp_b
A5A7 2402        bcc    $a5ab
A5A9 d300        addd   $00                ; temp_a
LA5AB:
A5AB 301f        leax   -1, x
A5AD 26f4        bne    $a5a3
LA5AF:
A5AF 8e0008      ldx    #8
LA5B2:
A5B2 58          lslb
A5B3 49          rola
A5B4 0803        lsl    $03
A5B6 2402        bcc    $a5ba
A5B8 d300        addd   $00                ; temp_a
LA5BA:
A5BA 301f        leax   -1, x
A5BC 26f4        bne    $a5b2
A5BE dd00        std    $00                ; temp_a
A5C0 3510        puls   x
A5C2 9f02        stx    $02                ; temp_b
LA5C4:
A5C4 3510        puls   x
A5C6 39          rts

; ---- uint_div (A5C7)  from A4C3 A4D4 A4E8 A50B
A5C7 3410        pshs   x
A5C9 9e00        ldx    $00                ; temp_a
A5CB 8c0000      cmpx   #0
A5CE 260a        bne    $a5da
A5D0 109e04      ldy    $04                ; remainder_pointer
A5D3 afa9100e    stx    4110, y
A5D7 3510        puls   x
A5D9 39          rts
LA5DA:
A5DA 9e02        ldx    $02                ; temp_b
A5DC 8c0000      cmpx   #0
A5DF 2608        bne    $a5e9
A5E1 8effff      ldx    #-1
A5E4 9f00        stx    $00                ; temp_a
A5E6 3510        puls   x
A5E8 39          rts
LA5E9:
A5E9 9e00        ldx    $00                ; temp_a
A5EB 3410        pshs   x
A5ED 8e0000      ldx    #0
A5F0 3410        pshs   x
A5F2 9f00        stx    $00                ; temp_a
A5F4 8611        lda    #17
A5F6 3402        pshs   a
A5F8 1f41        tfr    s, x
A5FA 2008        bra    $a604
LA5FC:
A5FC 6804        lsl    4, x
A5FE 6903        rol    3, x
A600 6902        rol    2, x
A602 6901        rol    1, x
LA604:
A604 ec01        ldd    1, x
A606 9302        subd   $02                ; temp_b
A608 2506        bcs    $a610
A60A ed01        std    1, x
A60C 1a01        orcc   #1
A60E 2002        bra    $a612
LA610:
A610 1cfe        andcc  #-2
LA612:
A612 0901        rol    $01
A614 0900        rol    $00                ; temp_a
A616 6a00        dec    0, x
A618 26e2        bne    $a5fc
A61A ec01        ldd    1, x
A61C 109e04      ldy    $04                ; remainder_pointer
A61F eda9100e    std    4110, y
A623 3265        leas   5, s
A625 3510        puls   x
A627 39          rts
LA628:
A628 4d          tsta
A629 2608        bne    $a633
A62B 109e04      ldy    $04                ; remainder_pointer
A62E a7a9100e    sta    4110, y
A632 39          rts
LA633:
A633 5d          tstb
A634 2603        bne    $a639
A636 86ff        lda    #-1
A638 39          rts
LA639:
A639 3410        pshs   x
A63B d702        stb    $02                ; temp_b
A63D 1f89        tfr    a, b
A63F 4f          clra
A640 9700        sta    $00                ; temp_a
A642 8e0009      ldx    #9
A645 2002        bra    $a649
LA647:
A647 58          lslb
A648 49          rola
LA649:
A649 9102        cmpa   $02                ; temp_b
A64B 2506        bcs    $a653
A64D 9002        suba   $02                ; temp_b
A64F 1a01        orcc   #1
A651 2002        bra    $a655
LA653:
A653 1cfe        andcc  #-2
LA655:
A655 0900        rol    $00                ; temp_a
A657 301f        leax   -1, x
A659 26ec        bne    $a647
A65B 109e04      ldy    $04                ; remainder_pointer
A65E a7a9100e    sta    4110, y
A662 9600        lda    $00                ; temp_a
A664 3510        puls   x
A666 39          rts
K_UNUSED_A667:
A667 .data 00000000307530740000             ....0u0t..
A671 .data 20202020202020202020202020202020                 
A681 .data 2020202000                           .
KEYPAD_KEYS:
A686 .data 3c3e2e2d313233343536373839307e0d <>.-1234567890~.
A696 .data 727a740071797300                 rzt.qys.
KEYPAD_BITS:
A69E .data 01020408                         ....
A6A2 .data 202020202000                          .
A6A8 .data 2031302e30303000                  10.000.
A6B0 .data 2031302e3000                      10.0.
A6B6 .data 2030302e30303000                  00.000.
A6BE .data 2030302e3000                      00.0.
A6C4 .data 2030302e303030204500              00.000 E.
A6CE .data 2030302e30204500                  00.0 E.
SWITCH_DIGIT_XY:
A6D6 .data 00000001000200090003000500060009 ................
A6E6 .data 00040007000800090009000900090009 ................
SWITCH_DIGIT_Z:
A6F6 .data 0000000300040009                 ........
A6FE .data 476f546f283129202058283229202059 GoTo(1)  X(2)  Y
A70E .data 28332900                         (3).
A712 .data 476f546f20205820202020592000     GoTo  X    Y .
A720 .data 202020202000                          .
A726 .data 476f546f20205820202020592000     GoTo  X    Y .
A734 .data 202020202000                          .
A73A .data 456e746572206e657720585900       Enter new XY.
A747 .data 2020456e746572206e6577203a00       Enter new :.
A755 .data 2020456e746572206e6577203a00       Enter new :.
A763 .data 536574206472697665206178657300   Set drive axes.
A772 .data 58593c313e2058595a3c323e20585952 XY<1> XYZ<2> XYR
A782 .data 3c333e00                         <3>.
A786 .data 585920537065656400               XY Speed.
A78F .data 5370656564206d617800             Speed max.
A799 .data 52616d702d7570202000             Ramp-up  .
A7A3 .data 5370656564206d696e00             Speed min.
A7AD .data 52616d7020646f776e2000           Ramp down .
A7B8 .data 5a20647269766520737065656400     Z drive speed.
A7C6 .data 5a207370656564206d617800         Z speed max.
A7D2 .data 5a2072616d702d7570202000         Z ramp-up  .
A7DE .data 5220647269766520737065656400     R drive speed.
A7EC .data 52207370656564206d617800         R speed max.
A7F8 .data 522072616d702d7570202000         R ramp-up  .
AXIS_LETTERS:
A804 .data 000000580059005a                 ...X.Y.Z
A80C .data 20204c696d6974204d696e00           Limit Min.
A818 .data 4e65772076616c7565203f00         New value ?.
A824 .data 20204c696d6974204d617800           Limit Max.
A830 .data 4e65772076616c7565203f00         New value ?.
A83C .data 5859206261636b6c617368203a00     XY backlash :.
A84A .data 4e65772076616c756520203f00       New value  ?.
A857 .data 5a206261636b6c617368203a00       Z backlash :.
A864 .data 4e65772076616c756520203f00       New value  ?.
A871 .data 52206261636b6c617368203a00       R backlash :.
A87E .data 4e65772076616c756520203f00       New value  ?.
A88B .data 202020204155544f2d43454e54524500     AUTO-CENTRE.
A89B .data 507265737320454e54455220746f2073 Press ENTER to s
A8AB .data 7461727400                       tart.
A8B0 .data 2d393900                         -99.
A8B4 .data 2d393900                         -99.
A8B8 .data 343000                           40.
A8BB .data 323000                           20.
A8BE .data 535441474520434f4e54524f4c00     STAGE CONTROL.
A8CC .data 56657273696f6e20302e30004f464600 Version 0.0.OFF.
A8DC .data 4f4e2000                         ON .
OFF_ON_TEXTS:
A8E0 .data a8d8a8dc                         ....
A8E4 .data 204155544f4d41475350454544202d20  AUTOMAGSPEED - 
A8F4 .data 00                               .
A8F5 .data 313d6f6e20303d6f666600           1=on 0=off.
BAUD_RATES:
A900 .data 00000032004b006e00860096012c0258 ...2.K.n.....,.X
A910 .data 04b0070809600e1012c01c2025804b00 .....`..... %.K.
A920 .data 426175642072617465203a00         Baud rate :.
A92C .data 4e65772076616c7565203a00         New value :.
A938 .data 496e76616c6964206261756420726174 Invalid baud rat
A948 .data 6500                             e.
A94A .data 302e303030323500                 0.00025.
A952 .data 302e303030323500                 0.00025.
A95A .data 302e3030303100                   0.0001.
A961 .data 3800                             8.
A963 .data 343000                           40.
A966 .data 323000                           20.
A969 .data 323000                           20.
A96C .data 302e3500                         0.5.
A970 .data 302e3500                         0.5.
A974 .data 352e3000                         5.0.
A978 .data 302e303030323500                 0.00025.
A980 .data 302e303030323500                 0.00025.
A988 .data 302e3030303100                   0.0001.
A98F .data 3800                             8.
A991 .data 343000                           40.
A994 .data 323000                           20.
A997 .data 323000                           20.
A99A .data 302e3500                         0.5.
A99E .data 302e3500                         0.5.
A9A2 .data 352e3000                         5.0.
A9A6 .data 43414c00                         CAL.
MENU_TEXT:
A9AA .data 506f7765723c303e20417865733c313e Power<0> Axes<1>
A9BA .data 20585953706565643c323e205859426b  XYSpeed<2> XYBk
A9CA .data 6c73683c333e205a426b6c73683c343e lsh<3> ZBklsh<4>
A9DA .data 2052426b6c73683c353e205a53706565  RBklsh<5> ZSpee
A9EA .data 643c373e00                       d<7>.
MENU_KEYS:
A9EF .data 00300031003200330034003500360037 .0.1.2.3.4.5.6.7
A9FF .data 00380039                         .8.9
MENU_TARGETS:
AA03 .data 66c866d766dd66e366e966ef66f566fb f.f.f.f.f.f.f.f.
AA13 .data 67016707                         g.g.
RANGE_BITS:
AA17 .data 60402000313030300032303030003430 `@ .1000.2000.40
AA27 .data 303000313030303000               00.10000.
RANGE_TEXTS:
AA30 .data aa1baa20aa25aa2a                 ... .%.*
AA38 .data 202053504545442052414e4745202031   SPEED RANGE  1
AA48 .data 2e2e3300                         ..3.
Z_PERCENT:
AA4C .data 004b00af00fa                     .K....
AA52 .data 205a53504545442052414e4745202031  ZSPEED RANGE  1
AA62 .data 2e2e3300                         ..3.
R_PERCENT:
AA66 .data 001d00170044                     .....D
AA6C .data 205253504545442052414e4745202031  RSPEED RANGE  1
AA7C .data 2e2e3300                         ..3.
AA80 .data 5a00                             Z.
AA82 .data 5200                             R.
AA84 .data 5400                             T.
AA86 .data 465a00                           FZ.
AA89 .data 2020202000302e3030303200302e3100     .0.0002.0.1.
AA99 .data 302e3030303300302e303100         0.0003.0.01.
TOLERANCE_NORMAL:
AAA5 .data aa8eaa95aa99aaa0302e303030310030 ........0.0001.0
AAB5 .data 2e3100302e303030303200302e303030 .1.0.00002.0.000
AAC5 .data 3700                             7.
TOLERANCE_SET2:
AAC7 .data aaadaab4aab8aac0302e303030330030 ........0.0003.0
AAD7 .data 2e30303300302e303300302e313500   .003.0.03.0.15.
TOLERANCE_TYPE7:
AAE6 .data aacfaad6aadcaae1312e3000312e3000 ........1.0.1.0.
AAF6 .data 302e303400312e3000               0.04.1.0.
TOLERANCE_R:
AAFF .data aaeeaaf2aaf6aafb302e303030320030 ........0.0002.0
AB0F .data 00302e3030303300302e303200       .0.0003.0.02.
TOLERANCE_TYPE8:
AB1C .data ab07ab0eab10ab17                 ........
MOVE_KEYS:
AB24 .data 002e00480063006a003f006100620068 ...H.c.j.?.a.b.h
AB34 .data 0069004d0067006b004700390041     .i.M.g.k.G.9.A
MOVE_KEY_TARGETS:
AB42 .data 864f86c886ce86d486da86e386e986ef .O..............
AB52 .data 86f586fb87018701870187018701     ..............
AB60 .data 3000                             0.
AB62 .data 3100                             1.
AB64 .data 3200                             2.
AB66 .data 2d39393900                       -999.
AB6B .data 2d39393900                       -999.
AB70 .data 2d393900                         -99.
AB74 .data 2d393900                         -99.
AB78 .data 3939392e3000                     999.0.
AB7E .data 3939392e3000                     999.0.
AB84 .data 2d393900                         -99.
AB88 .data 3939392e3000                     999.0.
AB8E .data 3000                             0.
AB90 .data 3939392e3000                     999.0.
AB96 .data 2d313000                         -10.
AB9A .data 3939392e3000                     999.0.
ABA0 .data 302e3030313100                   0.0011.
ABA7 .data 302e303100                       0.01.
ABAC .data 302e3100                         0.1.
ABB0 .data 3130303030303000                 1000000.
ABB8 .data 3130303000                       1000.
ABBD .data 302e303030303500                 0.00005.
ABC5 .data 302e303400                       0.04.
ABCA .data 302e303400                       0.04.
ABCF .data 31302e3000                       10.0.
ABD4 .data 313600                           16.
ABD7 .data 343000                           40.
ABDA .data 323500                           25.
ABDD .data 343500                           45.
ABE0 .data 31323000                         120.
ABE4 .data 302e3036323500                   0.0625.
ABEB .data 393900                           99.
ABEE .data 39393900                         999.
ABF2 .data 31303000                         100.
ABF6 .data 313030303000                     10000.
ABFC .data 35303000                         500.
AC00 .data 3530303000                       5000.
AC05 .data 353030303000                     50000.
AC0B .data 333237363700                     32767.
AC11 .data 32353600                         256.
AC15 .data 33363000                         360.
AC19 .data 33363000                         360.
AC1D .data 3430393600                       4096.
AC22 .data 302e303500                       0.05.
AC27 .data 302e3030303500                   0.0005.
AC2E .data 2d302e3030303500                 -0.0005.
AC36 .data 302e303030323500                 0.00025.
AC3E .data 31383000                         180.
AC42 .data 333237363800                     32768.
AC48 .data 312e3500                         1.5.
AC4C .data 302e3200                         0.2.
AC50 .data 302e303200                       0.02.
AC55 .data 3230303000                       2000.
AC5A .data 302e313800                       0.18.
AC5F .data 31302e3030303200                 10.0002.
AC67 .data 392e3939393800                   9.9998.
AC6E .data 302e343500                       0.45.
AC73 .data 302e3100                         0.1.
AC77 .data 34363000                         460.
AC7B .data 3231303000                       2100.
AC80 .data 20204d6f766520746f2073616d706c65   Move to sample
AC90 .data 00                               .
AC91 .data 45584348414e474520706f736974696f EXCHANGE positio
ACA1 .data 6e203f00                         n ?.
ACA5 .data 202053544147454c4f434b204f4e2020   STAGELOCK ON  
ACB5 .data 00                               .
ACB6 .data 20204d6f766520746f2073616d706c65   Move to sample
ACC6 .data 00                               .
AUTOMAG_MAGNIFICATIONS:
ACC7 .data 006400aa012c022603e806a40bb8157c .d...,.&.......|
ACD7 .data 2710426875307d0032003100302e3600 '.Bhu0}.2.1.0.6.
ACE7 .data 302e333600302e323800302e32320030 0.36.0.28.0.22.0
ACF7 .data 2e31363600302e313300302e30390030 .166.0.13.0.09.0
AD07 .data 2e303600302e303300302e303200     .06.0.03.0.02.
AUTOMAG_SPEED_TEXTS:
AD15 .data acdface1ace3ace7acecacf1acf6acfc ................
AD25 .data ad01ad06ad0bad10                 ........
K_WRONG_2000_OLD:
AD2D .data 44fa0000                         D...
K_WRONG_2000:
AD31 .data 44fa0000                         D...
MAGNIFICATION_DIGITS:
AD35 .data 001200130014001600170019001b001e ................
AD45 .data 0021002300250028002b002d00320037 .!.#.%.(.+.-.2.7
AD55 .data 003c00410046004b00500055005a005f .<.A.F.K.P.U.Z._
AD65 .data 0064006e00780082008c009600a000aa .d.n.x..........
DECADE_CODES:
AD75 .data 00000020004000600080             ... .@.`..
DECADE_TARGETS:
AD7F .data 9560956e9584959a95b0             .`.n......
AD89 .data 4e6f206d616700                   No mag.
COSINE_PERCENT:
AD90 .data 00640063006300630063006300630063 .d.c.c.c.c.c.c.c
ADA0 .data 00630062006200620061006100610060 .c.b.b.b.a.a.a.`
ADB0 .data 0060005f005f005e005d005d005c005c .`._._.^.].].\.\
ADC0 .data 005b005a005900590058005700560055 .[.Z.Y.Y.X.W.V.U
ADD0 .data 00540053005200510050004f004e004d .T.S.R.Q.P.O.N.M
ADE0 .data 004c004b004a00490047004600450044 .L.K.J.I.G.F.E.D
ADF0 .data 004200410040003e003d003c003a0039 .B.A.@.>.=.<.:.9
AE00 .data 003700360034003300320030002e002d .7.6.4.3.2.0...-
AE10 .data 002b002a002800270025002300220020 .+.*.(.'.%.#.". 
AE20 .data 001e001d001b00190018001600140013 ................
AE30 .data 0011000f000d000c000a000800060005 ................
AE40 .data 000300010000                     ......
AE46 .data 58207370656564203a2000           X speed : .
AE51 .data 59207370656564203a2000           Y speed : .
AE5C .data 5a207370656564203a2000           Z speed : .
AE67 .data 52207370656564203a2000           R speed : .
AE72 .data 5370656564203a2000               Speed : .
AE7B .data 416e676c65203a2000               Angle : .
MAIN_KEYS:
AE84 .data 003c003e003f00610062006300640068 .<.>.?.a.b.c.d.h
AE94 .data 0069006a006c0048004d004f002d002e .i.j.l.H.M.O.-..
AEA4 .data 006e006f0065006d0031005800320059 .n.o.e.m.1.X.2.Y
AEB4 .data 0033005a00520057003400500035004c .3.Z.R.W.4.P.5.L
AEC4 .data 00720076007700780079007a00370047 .r.v.w.x.y.z.7.G
AED4 .data 00380067006b00390041003000460043 .8.g.k.9.A.0.F.C
AEE4 .data 0054007e000d                     .T.~..
MAIN_KEY_TARGETS:
AEEA .data 9f229f2e9f3a9f439f499f4f9f559f5b ."...:.C.I.O.U.[
AEFA .data 9f619f679f6d9f739f799f7f9f7f9f88 .a.g.m.s.y......
AF0A .data 9f8b9f919f979f9d9fa39fa39fa99fa9 ................
AF1A .data 9faf9faf9fb59fbb9fc19fc19fc79fc7 ................
AF2A .data 9fcd9fd39fd99fdf9fe59feb9ff19ff6 ................
AF3A .data 9ffca001a007a00da00da013a013a019 ................
AF4A .data a01fa025a032                     ...%.2
K_WRONG_2000_MAIN:
AF50 .data 44fa0000                         D...
K_UNUSED_AF54:
AF54 .data 302e3000                         0.0.
