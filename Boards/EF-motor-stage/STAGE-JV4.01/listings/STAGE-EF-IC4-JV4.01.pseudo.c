
firq_serial_receive()   // 3076
{
    push a, b, x;                                                // 3076
    6440[g_11D4] = ACIA_DATA;                                    // 3086
    if (ACIA_DATA == 13) {
        g_112D = 1;                                                  // 308E
    }
    g_11D4 = CONCAT(HI(g_11D4 + 1) & 7,LO(g_11D4 + 1));          // 3099
    pull a, b, x;                                                // 309C
    return_from_interrupt;                                       // 309E
}

keypad_read_row(arg1)   // 3988
{
    KEYPAD_LCD_CONTROL = (char)arg1;                             // 398E
    v4 = (int)KEYPAD_LCD_DATA;                                   // 3997
    return v4 & 15;                                              // 39A6
}

sub_39A7(arg1)   // 39A7
{
    KEYPAD_LCD_CONTROL = 8;                                      // 39AB
    KEYPAD_LCD_DATA = (char)(arg1 + 3);                          // 39B5
    delay(2);                                                    // 39C4
    KEYPAD_LCD_CONTROL = 9;                                      // 39C6
    v4 = (int)(KEYPAD_LCD_DATA & 15);                            // 39D5
    KEYPAD_LCD_CONTROL = 10;                                     // 39D9
    v6 = (int)(KEYPAD_LCD_DATA & 15);                            // 39E8
    v8 = (v6 << 4) + v4;                                         // 39F6
    return;                                                      // 39FA
}

lcd_command(arg1)   // 39FB
{
    KEYPAD_LCD_CONTROL = 12;                                     // 39FF
    KEYPAD_LCD_DATA = (char)(arg1 >> 4);                         // 3A0E
    KEYPAD_LCD_DATA = (char)arg1;                                // 3A15
    return;                                                      // 3A1A
}

lcd_data(arg1)   // 3A1B
{
    KEYPAD_LCD_CONTROL = 13;                                     // 3A1F
    KEYPAD_LCD_DATA = (char)(arg1 >> 4);                         // 3A2E
    KEYPAD_LCD_DATA = (char)arg1;                                // 3A35
    return;                                                      // 3A3A
}

lcd_init()   // 3A3B
{
    lcd_command(32);                                             // 3A49
    delay(10);                                                   // 3A55
    lcd_command(12);                                             // 3A61
    return delay(10);                                            // 3A6F
}

sub_3A70(arg1)   // 3A70
{
    if (*arg1 < 128) {
        if (*arg1 <= 20) {
            v4 = *arg1 + 127;                                            // 3A8E
            *arg1 = v4;                                                  // 3A96
        } else {
            v4 = *arg1 + 171;                                            // 3AA3
            *arg1 = v4;                                                  // 3AAB
        }
    }
    return;                                                      // 3AB1
}

sub_3AB2(arg1)   // 3AB2
{
    if (arg1 < 128) {
        if (arg1 <= 20) {
            arg1 = arg1 + 127;                                           // 3ACD
        } else {
            arg1 = arg1 + 171;                                           // 3AD7
        }
    }
    lcd_command(arg1);                                           // 3AE2
    return delay(10);                                            // 3AF0
}

lcd_goto(arg1, arg2)   // 3AF1
{
    if (arg1 < 128) {
        if (arg1 <= 20) {
            arg1 = arg1 + 127;                                           // 3B0C
        } else {
            arg1 = arg1 + 171;                                           // 3B16
        }
    }
    lcd_command(arg1);                                           // 3B21
    delay(10);                                                   // 3B2D
    if (arg2 == 123) {
        arg2 = 30;                                                   // 3B3A
    }
    if (arg2 == 125) {
        arg2 = 29;                                                   // 3B49
    }
    lcd_data(arg2);                                              // 3B54
    return delay(10);                                            // 3B62
}

lcd_text_at(arg1, arg2)   // 3B63
{
    v5 = 0;                                                      // 3B68
    if (arg1 < 128) {
        if (arg1 <= 20) {
            arg1 = arg1 + 127;                                           // 3B83
        } else {
            arg1 = arg1 + 171;                                           // 3B8D
        }
    }
    lcd_command(arg1);                                           // 3B98
    delay(10);                                                   // 3BA2
L3BA4:
    if (*arg2 != 0) {
        goto L3BBA;
    L3BB0:
        arg2 = arg2 + 1;                                             // 3BB5
        goto L3BA4;
    L3BBA:
        v3 = *arg2;                                                  // 3BBD
        if (*arg2 == '{') {
            v3 = 30;                                                     // 3BC7
        }
        if (v3 == '}') {
            v3 = 29;                                                     // 3BD3
        }
        lcd_data((int)v3);                                           // 3BE1
        delay(10);                                                   // 3BED
        v5 = v5 + 1;                                                 // 3BF2
        if (v5 != 20) goto L3BB0;
    }
    return;                                                      // 3C06
}

sub_3C07(arg1)   // 3C07
{
    if (arg1 != 0) {
        if (arg1 == 1) goto L3C3A;
        if (arg1 == 2) goto L3C49;
        goto L3C58;
    }
    lcd_command(12);                                             // 3C37
    goto L3C58;
L3C3A:
    lcd_command(14);                                             // 3C46
    goto L3C58;
L3C49:
    lcd_command(13);                                             // 3C55
L3C58:
    return;                                                      // 3C5A
}

lcd_clear()   // 3C5B
{
    lcd_command(1);                                              // 3C69
    return delay(1000);                                          // 3C75
}

lcd_line1(arg1)   // 3C76
{
    return lcd_text_at(1, arg1);                                 // 3C8A
}

lcd_line2(arg1)   // 3C8B
{
    return lcd_text_at(21, arg1);                                // 3C9F
}

sub_3CA0()   // 3CA0
{
    return lcd_text_at(1, "                    ");               // 3CB5
}

sub_3CB6()   // 3CB6
{
    return lcd_text_at(21, "                    ");              // 3CCB
}

lcd_menu(arg1)   // 3CCC
{
    v4 = 0;                                                      // 3CD1
    v6 = 0;                                                      // 3CD6
    while (arg1[v6] != 0) {
        v6 = v6 + 1;                                                 // 3CED
    }
L3CFB:
    lcd_line2(arg1 + v4);                                        // 3D06
    wait_key();                                                  // 3D09
    if ((int)command != 62) {
        if ((int)command == 60) goto L3D43;
        goto L3D6C;
    }
    g_1101 = 0;                                                  // 3D26
    v2 = v6 - 20;                                                // 3D2E
    if (v4 >= v2) goto L3D5F;
    v4 = v4 + 1;                                                 // 3D3E
    goto L3D5F;
L3D43:
    g_1101 = 0;                                                  // 3D45
    if (v4 > 0) {
        v4 = v4 - 1;                                                 // 3D57
    }
L3D5F:
    delay(1000);                                                 // 3D69
    goto L3CFB;
L3D6C:
    return;                                                      // 3D6E
}

sub_3D6F(arg1)   // 3D6F
{
    v12 = 0;                                                     // 3D75
    v8 = v12;                                                    // 3D7B
    v6 = v8;                                                     // 3D7E
    v13 = 0;                                                     // 3D8A
    v10 = 0;                                                     // 3D91
    while (arg1[v10] != 0) {
        v10 = v10 + 1;                                               // 3DAC
    }
L3DBB:
    v8 = v6;                                                     // 3DBE
    v12 = 0;                                                     // 3DC4
    while (v12 < 20) {
        if ((v12 + v8) > v10) {
            v8 = -v12;                                                   // 3DF7
        }
        v4 = arg1[v8 + v12];                                         // 3E06
        v33[v12] = v4;                                               // 3E17
        v12 = v12 + 1;                                               // 3DDB
    }
    lcd_line2(&v33);                                             // 3E2A
    v6 = v6 + 1;                                                 // 3E30
    if (v6 > v10) {
        v6 = 0;                                                      // 3E41
    }
    get_key_or_serial();                                         // 3E47
    if (command != 0) {
        sub_6CCE();                                                  // 3E53
    } else {
        delay(5000);                                                 // 3E60
        goto L3DBB;
    }
    return;                                                      // 3E66
}

sub_3E67(arg1)   // 3E67
{
    v2 = &g_1814;                                                // 3E6C
    sub_3197(v2, &g_1132);                                       // 3E7C
    return lcd_text_at(arg1, &g_1132);                           // 3E8C
}

sub_3E8D(arg1)   // 3E8D
{
    g_1814 = ((float)g_11A8);                                    // 3E9A
    f_to_text(2, 0);                                             // 3EAC
    v4 = &g_1814;                                                // 3EAF
    sub_3197(v4, &g_1132);                                       // 3EBF
    if (g_1132 == 32) {
        v4 = g_1133;                                                 // 3ECB
        g_1132 = v4;                                                 // 3ED4
        g_1133 = 32;                                                 // 3EDF
    }
    lcd_text_at(arg1, &g_1132);                                  // 3EF1
    return sub_3AB2(arg1);                                       // 3EFC
}

sub_3EFD(arg1)   // 3EFD
{
    g_1814 = ((float)g_11A8);                                    // 3F0A
    f_to_text(5, 0);                                             // 3F1C
    v2 = &g_1814;                                                // 3F1F
    sub_3197(v2, &g_1132);                                       // 3F2F
    return lcd_text_at(arg1, &g_1132);                           // 3F3F
}

sub_3F40(arg1, arg2)   // 3F40
{
    while (*arg1 != 0) {
        v2 = *arg1;                                                  // 3F4E
        v1 = *arg2;                                                  // 3F53
        if (v2 != v1) {
            D = 0;                                                       // 3F60
            goto L3F86;
        }
        arg1 = arg1 + 1;                                             // 3F68
        arg2 = arg2 + 1;                                             // 3F6F
    }
    if (*arg2 == 0) {
        D = 1;                                                       // 3F80
    } else {
        D = 0;                                                       // 3F83
    }
L3F86:
    return;                                                      // 3F88
}

sub_3F89(arg1, arg2)   // 3F89
{
    while (*arg2 != 0) {
        v4 = *arg2;                                                  // 3F97
        *arg1 = v4;                                                  // 3F9F
        arg1 = arg1 + 1;                                             // 3FA8
        arg2 = arg2 + 1;                                             // 3FAF
    }
    *arg1 = 0;                                                   // 3FBA
    return;                                                      // 3FC0
}

serial_send_text(arg1)   // 3FC1
{
    v3 = 0;                                                      // 3FC6
L3FC8:
    if (v3 < 30000) {
        goto L3FDF;
    L3FD5:
        v3 = v3 + 1;                                                 // 3FDA
        goto L3FC8;
    L3FDF:
        if ((ACIA_STATUS & 16) == 0) goto L3FD5;
        ACIA_DATA = (char)arg1;                                      // 3FF2
    }
    return;                                                      // 3FFD
}

get_key_or_serial()   // 3FFE
{
    v3 = 0;                                                      // 4002
    v4 = 0;                                                      // 4006
    command = 0;                                                 // 400A
    v4 = 0;                                                      // 400F
L4011:
    if (v4 < 6) {
        goto L4021;
    L401C:
        v4 = v4 + 1;                                                 // 401C
        goto L4011;
    L4021:
        v6 = keypad_read_row((int)v4);                               // 402D
        if (v6 == 0) goto L401C;
        v3 = 0;                                                      // 4039
    L403B:
        if (v3 < 4) {
            goto L404B;
        L4046:
            v3 = v3 + 1;                                                 // 4046
            goto L403B;
        L404B:
            if ((v6 & ((int)(k_A69E[(int)v3]))) == 0) goto L4046;
        }
        v2 = (((int)v4) * 4) + &k_A686;                              // 407F
        command = v2[(int)v3];                                       // 408B
        if (v2[(int)v3] == 0) goto L401C;
    }
    if (command != g_1101) {
        g_1101 = command;                                            // 40A7
        g_2DDA = 40;                                                 // 40AC
    } else {
        if (command != '>') {
            if (command != '<') goto L40ED;
        }
        if (g_2DDA != 0) {
            g_2DDA = g_2DDA - 1;                                         // 40D1
        }
        if (g_2DDA != 0) {
            command = 0;                                                 // 40DF
            goto L40FA;
        }
        g_2DDA = 10;                                                 // 40E7
        goto L40FA;
    L40ED:
        if (v4 < 4) {
            command = 0;                                                 // 40F7
        }
    }
L40FA:
    if (g_11D6 != g_11D4) {
        command = rx_ring[g_11D6];                                   // 410E
        if (rx_ring[g_11D6] == ',') {
            command = 13;                                                // 4119
        }
        v2 = g_11D6 + 1;                                             // 4122
        g_11D6 = v2 & 2047;                                          // 412F
    } else {
        if (command != 0) {
            delay(500);                                                  // 4146
        }
    }
    return read_encoders();                                      // 414D
}

wait_key()   // 414E
{
L4156:
    sub_3C07(1);                                                 // 4162
    get_key_or_serial();                                         // 4165
    delay(600);                                                  // 416F
    if (command == 0) goto L4156;
    return sub_3C07(0);                                          // 418C
}

sub_418D(arg1)   // 418D
{
    sub_3AB2(arg1);                                              // 4198
    return wait_key();                                           // 419D
}

read_number_text(arg1, arg2, arg3)   // 419E
{
    v4 = 0;                                                      // 41A3
    v6 = 1;                                                      // 41A8
    sub_3AB2(arg1);                                              // 41B1
L41B9:
    wait_key();                                                  // 41BC
    if (command != 13) {
        if (v6 != 0) {
            lcd_text_at(arg1, "     ");                                  // 41E3
            v6 = 0;                                                      // 41E6
            sub_3AB2(arg1);                                              // 41EF
        }
        if (command == '~') {
            if (v4 != 0) {
                arg1 = arg1 - 1;                                             // 4209
                lcd_goto(arg1, 32);                                          // 421B
                sub_3AB2(arg1);                                              // 4224
                v4 = v4 - 1;                                                 // 4229
                arg3 = arg3 - 1;                                             // 4230
                goto L41B9;
            }
        }
        if (command >= '0') {
            if (command <= '9') goto L4259;
        }
        if (command != '.') {
            if (command != '-') goto L41B9;
        }
    L4259:
        if (v4 >= arg2) goto L41B9;
        *arg3 = command;                                             // 4269
        lcd_goto(arg1, (int)command);                                // 427E
        arg1 = arg1 + 1;                                             // 4283
        v4 = v4 + 1;                                                 // 428A
        arg3 = arg3 + 1;                                             // 4291
        goto L41B9;
    }
    *arg3 = 0;                                                   // 429C
    return;                                                      // 42A2
}

read_integer(arg1)   // 42A3
{
    number_ok = 0;                                               // 42A7
    v12 = 0;                                                     // 42B3
    read_number_text(arg1, 7, &v12);                             // 42CF
    if (v12 != 0) {
        v2 = &float_value;                                           // 42DA
        f_from_text(v2, &v12);                                       // 42EC
        int_value = (int)float_value;                                // 42F2
        number_ok = 1;                                               // 42F7
    }
    return;                                                      // 42FC
}

read_float(arg1)   // 42FD
{
    number_ok = 0;                                               // 4301
    read_number_text(arg1, 7, &g_1132);                          // 4319
    v6 = 0;                                                      // 431C
L431E:
    if (v6 < 7) {
        goto L4335;
    L432B:
        v6 = v6 + 1;                                                 // 4330
        goto L431E;
    L4335:
        if (g_1132[v6] == 32) goto L432B;
    }
    if (g_1132 != 0) {
        v4 = &float_value;                                           // 4355
        f_from_text(v4, v6 + &g_1132);                               // 4367
        number_ok = 1;                                               // 4369
    }
    return;                                                      // 436E
}

sub_436F()   // 436F
{
    v6 = 0;                                                      // 4374
    goto L4389;
L4379:
    v6 = v6 + 1;                                                 // 437E
L4389:
    get_key_or_serial();                                         // 438C
    if (command == 0) goto L4389;
    if (command != 13) {
        v16[v6] = command;                                           // 43B4
        goto L4379;
    }
    v16[v6] = 0;                                                 // 43C7
    v6 = 0;                                                      // 43CE
L43D0:
    if (v6 < 7) {
        goto L43E7;
    L43DD:
        v6 = v6 + 1;                                                 // 43E2
        goto L43D0;
    L43E7:
        if (&v16[v6] == 32) goto L43DD;
    }
    v4 = &float_value;                                           // 43FC
    return f_from_text(v4, &v16 + v6);                           // 4413
}

sub_4414()   // 4414
{
    sub_436F();                                                  // 4419
    int_value = (int)float_value;                                // 441F
    return;                                                      // 4424
}

sub_4425(arg1, arg2)   // 4425
{
    while (*arg2 != 0) {
        v4 = *arg2;                                                  // 4433
        *arg1 = v4;                                                  // 443B
        arg1 = arg1 + 1;                                             // 4444
        arg2 = arg2 + 1;                                             // 444B
    }
    return;                                                      // 4452
}

sub_4453(arg1, arg2)   // 4453
{
    if (arg2 < 100) {
        v6 = arg2 / 10;                                              // 4469
        if (v6 == 0) {
            *arg1 = 32;                                                  // 447C
        } else {
            v4 = v6 + 48;                                                // 4488
            *arg1 = (char)v4;                                            // 4495
        }
        v4 = v6 * 10;                                                // 44A3
        v4 = (arg2 - v4) + 48;                                       // 44AC
        *(arg1 + 1) = (char)v4;                                      // 44B9
    } else {
        v6 = arg2 / 100;                                             // 44CA
        v4 = v6 + 48;                                                // 44CF
        *arg1 = (char)v4;                                            // 44DC
        v4 = v6 * 100;                                               // 44EA
        arg2 = arg2 - v4;                                            // 44F0
        v6 = arg2 / 10;                                              // 44FC
        v4 = v6 + 48;                                                // 4501
        *(arg1 + 1) = (char)v4;                                      // 450E
        v4 = v6 * 10;                                                // 451C
        v4 = (arg2 - v4) + 48;                                       // 4525
        *(arg1 + 2) = (char)v4;                                      // 4532
    }
    return;                                                      // 4538
}

sub_4539(arg1, arg2, arg3, arg4, arg5)   // 4539
{
    v6 = 1;                                                      // 453E
    if (arg5 > 20) {
        v6 = 5;                                                      // 454E
        arg5 = arg5 / 10;                                            // 455B
    }
    v4 = 0;                                                      // 4561
    number_ok = 1;                                               // 4565
    g_11A8 = arg2;                                               // 456A
L4573:
    sub_4425(&g_1132, arg1);                                     // 4581
    v2 = 4402 + arg5;                                            // 4587
    sub_4453(v2, g_11A8);                                        // 4597
    lcd_line2(&g_1132);                                          // 45A1
    wait_key();                                                  // 45A4
    if (command >= '0') {
        if (command <= '9') {
            v2 = v4 * 10;                                                // 45C0
            v4 = (v2 + ((int)command)) - 48;                             // 45CF
            g_11A8 = v4;                                                 // 45D1
        }
    }
    if ((int)command != 62) {
        if ((int)command == 60) goto L45FA;
        goto L4605;
    }
    g_11A8 = g_11A8 + v6;                                        // 45F4
    goto L4605;
L45FA:
    g_11A8 = g_11A8 - v6;                                        // 45FF
L4605:
    if (g_11A8 > arg3) {
        g_11A8 = arg3;                                               // 4611
    }
    if (g_11A8 < arg4) {
        g_11A8 = arg4;                                               // 4620
    }
    if (command != 13) {
        if (command != '~') goto L4573;
        number_ok = 0;                                               // 463A
    }
    return;                                                      // 4645
}

sub_4646(arg1)   // 4646
{
    while (*arg1 != 0) {
        if (*arg1 != 32) {
            serial_send_text((int)*arg1);                                // 4665
        }
        arg1 = arg1 + 1;                                             // 466C
    }
    return;                                                      // 4673
}

pad_text(arg1)   // 4674
{
    while (*arg1 != 0) {
        serial_send_text((int)*arg1);                                // 468C
        arg1 = arg1 + 1;                                             // 4691
    }
    return;                                                      // 4698
}

sub_4699()   // 4699
{
    return sub_3F89(&g_1132, " 10.000");                         // 46AC
}

sub_46AD()   // 46AD
{
    return sub_3F89(&g_1132, " 10.0");                           // 46C0
}

cmd_query_xy()   // 46C1
{
    counts_to_position();                                        // 46C6
    f_to_text(7, 3);                                             // 46D5
    if (pos_x > g_2E7F) {
        if (pos_x < g_2E7B) {
            sub_4699();                                                  // 46F6
            goto L470C;
        }
    }
    v2 = &pos_x;                                                 // 46FC
    sub_3197(v2, &g_1132);                                       // 470A
L470C:
    pad_text(&g_1132);                                           // 4716
    serial_send_text(32);                                        // 4722
    if (pos_y > g_2E7F) {
        if (pos_y < g_2E7B) {
            sub_4699();                                                  // 4743
            goto L4759;
        }
    }
    v2 = &pos_y;                                                 // 4749
    sub_3197(v2, &g_1132);                                       // 4757
L4759:
    pad_text(&g_1132);                                           // 4763
    serial_send_text(32);                                        // 476F
    return cmd_H_status_xy();                                    // 4774
}

cmd_a_query_xyz()   // 4775
{
    f_to_text(7, 3);                                             // 4786
    if (pos_x > g_2E7F) {
        if (pos_x < g_2E7B) {
            sub_4699();                                                  // 47A7
            goto L47BD;
        }
    }
    v2 = &pos_x;                                                 // 47AD
    sub_3197(v2, &g_1132);                                       // 47BB
L47BD:
    pad_text(&g_1132);                                           // 47C7
    serial_send_text(32);                                        // 47D3
    if (pos_y > g_2E7F) {
        if (pos_y < g_2E7B) {
            sub_4699();                                                  // 47F4
            goto L480A;
        }
    }
    v2 = &pos_y;                                                 // 47FA
    sub_3197(v2, &g_1132);                                       // 4808
L480A:
    pad_text(&g_1132);                                           // 4814
    serial_send_text(32);                                        // 4820
    if (pos_zr > g_2E7F) {
        if (pos_zr < g_2E7B) {
            sub_4699();                                                  // 4841
            goto L4857;
        }
    }
    v2 = &pos_zr;                                                // 4847
    sub_3197(v2, &g_1132);                                       // 4855
L4857:
    if (axes_type == 1) {
        pad_text(" 00.000");                                         // 486C
    } else {
        pad_text(&g_1132);                                           // 4877
    }
    return;                                                      // 487B
}

cmd_h_query_xyr()   // 487C
{
    f_to_text(7, 3);                                             // 488D
    if (pos_x > g_2E7F) {
        if (pos_x < g_2E7B) {
            sub_4699();                                                  // 48AE
            goto L48C4;
        }
    }
    v2 = &pos_x;                                                 // 48B4
    sub_3197(v2, &g_1132);                                       // 48C2
L48C4:
    pad_text(&g_1132);                                           // 48CE
    serial_send_text(32);                                        // 48DA
    if (pos_y > g_2E7F) {
        if (pos_y < g_2E7B) {
            sub_4699();                                                  // 48FB
            goto L4911;
        }
    }
    v2 = &pos_y;                                                 // 4901
    sub_3197(v2, &g_1132);                                       // 490F
L4911:
    pad_text(&g_1132);                                           // 491B
    serial_send_text(32);                                        // 4927
    f_to_text(5, 1);                                             // 4936
    if (pos_zr > g_2E7F) {
        if (pos_zr < g_2E7B) {
            sub_46AD();                                                  // 4957
            goto L496D;
        }
    }
    v2 = &pos_zr;                                                // 495D
    sub_3197(v2, &g_1132);                                       // 496B
L496D:
    if (axes_type == 1) {
        pad_text(" 00.0");                                           // 4982
    } else {
        pad_text(&g_1132);                                           // 498D
    }
    return;                                                      // 4991
}

cmd_b_query_z()   // 4992
{
    if (axes_type == 1) {
        pad_text(" 00.000 E");                                       // 49A9
    } else {
        f_to_text(7, 3);                                             // 49BB
        if (pos_zr > g_2E7F) {
            if (pos_zr < g_2E7B) {
                sub_4699();                                                  // 49DC
                goto L49F2;
            }
        }
        v2 = &pos_zr;                                                // 49E2
        sub_3197(v2, &g_1132);                                       // 49F0
    L49F2:
        pad_text(&g_1132);                                           // 49FC
        serial_send_text(32);                                        // 4A08
        cmd_c_status_z();                                            // 4A08
    }
    return;                                                      // 4A0D
}

cmd_i_query_r()   // 4A0E
{
    if (axes_type == 1) {
        pad_text(" 00.0 E");                                         // 4A25
    } else {
        f_to_text(5, 1);                                             // 4A37
        if (pos_zr > g_2E7F) {
            if (pos_zr < g_2E7B) {
                sub_46AD();                                                  // 4A58
                goto L4A6E;
            }
        }
        v2 = &pos_zr;                                                // 4A5E
        sub_3197(v2, &g_1132);                                       // 4A6C
    L4A6E:
        pad_text(&g_1132);                                           // 4A78
        serial_send_text(32);                                        // 4A84
        cmd_j_status_r();                                            // 4A84
    }
    return;                                                      // 4A89
}

cmd_H_status_xy()   // 4A8A
{
    v6 = (int)(LIMIT_SWITCHES & 15);                             // 4A98
    v4 = 83;                                                     // 4A9D
    if (dir_x != 0) {
        if (dir_y != 0) {
            v4 = 77;                                                     // 4AB4
            goto L4AD8;
        }
    }
    if (dir_x != 0) {
        v4 = 88;                                                     // 4AC5
    } else {
        if (dir_y != 0) {
            v4 = 89;                                                     // 4AD6
        }
    }
L4AD8:
    if (v6 != 0) {
        v2 = k_A6D6[v6*2];                                           // 4AEC
        v4 = 48 + v2;                                                // 4AF3
    }
    if (g_2E93 == 0) {
        serial_send_text(v4);                                        // 4B09
    } else {
        serial_send_text(76);                                        // 4B16
    }
    return;                                                      // 4B1A
}

cmd_c_status_z()   // 4B1B
{
    v6 = (uchar)(HI(sub_A515()));                                // 4B2E
    v4 = 83;                                                     // 4B33
    if (dir_zr != 0) {
        v4 = 90;                                                     // 4B41
    }
    if (v6 != 0) {
        v2 = k_A6F6[v6*2];                                           // 4B57
        v4 = 48 + v2;                                                // 4B5E
    }
    if (axes_type == 1) {
        serial_send_text(69);                                        // 4B77
    } else {
        serial_send_text(v4);                                        // 4B81
    }
    return;                                                      // 4B85
}

cmd_j_status_r()   // 4B86
{
    v2 = 83;                                                     // 4B8B
    if (dir_zr != 0) {
        v2 = 82;                                                     // 4B99
    }
    if (axes_type == 1) {
        serial_send_text(69);                                        // 4BB2
    } else {
        serial_send_text(v2);                                        // 4BBC
    }
    return;                                                      // 4BC0
}

cmd_C_stage_type()   // 4BC1
{
    return serial_send_text(48 + axes_type);                     // 4BD2
}

sub_4BD3()   // 4BD3
{
    sub_436F();                                                  // 4BD8
    move_x = float_value;                                        // 4BE0
    sub_436F();                                                  // 4BE6
    move_y = float_value;                                        // 4BEE
    return move_axes(3);                                         // 4BFD
}

goto_dispatch()   // 4BFE
{
L4C06:
    if (command == 'G') {
        cmd_G_goto_xy();                                             // 4C0F
    }
    if (command == 'g') {
        cmd_g_goto_xyz();                                            // 4C1B
    }
    if (command == 'k') {
        cmd_k_goto_xyr();                                            // 4C27
    }
    if (command == 'G') goto L4C06;
    if (command == 'g') goto L4C06;
    if (command == 'k') goto L4C06;
    command = 0;                                                 // 4C4D
    return;                                                      // 4C52
}

cmd_G_goto_xy()   // 4C53
{
    counts_to_position();                                        // 4C58
    command = 0;                                                 // 4C5A
    g_1178 = 0;                                                  // 4C65
    lcd_clear();                                                 // 4C6B
    v5 = 0;                                                      // 4C6D
    g_17DC = pos_x;                                              // 4C77
    g_17E0 = pos_y;                                              // 4C82
    lcd_line1("GoTo(1)  X(2)  Y(3)");                            // 4C8F
    wait_key();                                                  // 4C92
    v7 = (int)command;                                           // 4C98
    if (v7 == 49) {
        v7 = 77;                                                     // 4CA5
    }
    if (v7 == 50) {
        v7 = 88;                                                     // 4CB4
    }
    if (v7 == 51) {
        v7 = 89;                                                     // 4CC3
    }
    if (v7 != 77) {
        if (v7 != 88) goto L4D2A;
    }
    read_float(23);                                              // 4CE9
    if (!number_ok != 0) goto L4D93;
    if (float_value < (-g_1230)) goto L4D93;
    if (float_value > g_1230) goto L4D93;
    g_17DC = float_value;                                        // 4D27
L4D2A:
    if (v7 != 77) {
        if (v7 != 89) goto L4D89;
    }
    read_float(30);                                              // 4D48
    if (!number_ok != 0) goto L4D93;
    if (float_value < (-g_1238)) goto L4D93;
    if (float_value > g_1238) goto L4D93;
    g_17E0 = float_value;                                        // 4D86
L4D89:
    v5 = 1;                                                      // 4D8B
L4D93:
    if (v5 != 0) {
        counts_to_position();                                        // 4D9E
        lcd_clear();                                                 // 4DA1
        if (v7 == 77) {
            move_x = (g_17DC - backlash_xy);                             // 4DBB
            move_y = (g_17E0 - backlash_xy);                             // 4DCE
            move_axes(1);                                                // 4DD9
        }
        move_x = g_17DC;                                             // 4DE3
        move_y = g_17E0;                                             // 4DEE
        if (v7 == 77) {
            if (!abort_flag != 0) {
                move_axes(2);                                                // 4E0F
            }
        }
        if (v7 != 77) {
            move_axes(2);                                                // 4E23
        }
    }
    lcd_clear();                                                 // 4E28
    sub_6CC9();                                                  // 4E2B
    return;                                                      // 4E33
}

cmd_g_goto_xyz()   // 4E34
{
    counts_to_position();                                        // 4E39
    command = 0;                                                 // 4E3B
    g_1178 = 0;                                                  // 4E46
    lcd_clear();                                                 // 4E4C
    v5 = 0;                                                      // 4E4E
    g_17DC = pos_x;                                              // 4E58
    g_17E0 = pos_y;                                              // 4E63
    g_17E4 = pos_zr;                                             // 4E6E
    lcd_line1("GoTo  X    Y ");                                  // 4E7B
    wait_key();                                                  // 4E7E
    v9 = (int)command;                                           // 4E84
    if (v9 == 49) {
        v9 = 77;                                                     // 4E91
    }
    if (v9 == 52) {
        v9 = 90;                                                     // 4EA0
    }
    if (v9 == 77) {
        read_float(23);                                              // 4EBC
        if (!number_ok != 0) goto L5059;
        if (float_value < (-g_1230)) goto L5059;
        if (float_value > g_1230) goto L5059;
        g_17DC = float_value;                                        // 4EFA
    }
    if (v9 == 77) {
        read_float(30);                                              // 4F11
        if (!number_ok != 0) goto L5059;
        if (float_value < (-g_1238)) goto L5059;
        if (float_value > g_1238) goto L5059;
        g_17E0 = float_value;                                        // 4F4F
    }
    if (v9 != 77) {
        if (v9 != 90) goto L4F8C;
    }
    if (axes_type == 2) {
        v7 = 90;                                                     // 4F74
        g_2DAB = g_123C;                                             // 4F7E
        g_2DAF = g_1240;                                             // 4F89
    }
L4F8C:
    if (axes_type == 3) {
        v7 = 82;                                                     // 4F9A
        g_2DAB = g_1244;                                             // 4FA4
        g_2DAF = g_1248;                                             // 4FAF
    }
    lcd_goto(17, v7);                                            // 4FC0
    lcd_text_at(36, "     ");                                    // 4FCF
    read_float(36);                                              // 4FD9
    if (!number_ok != 0) {
        g_17E4 = pos_zr;                                             // 4FED
    } else {
        if (float_value < g_2DAB) {
            lcd_goto(1, 80);                                             // 5011
        } else {
            if (float_value > g_2DAF) {
                lcd_goto(1, 81);                                             // 5032
            } else {
                lcd_goto(1, 82);                                             // 5044
                g_17E4 = float_value;                                        // 504C
                v5 = 1;                                                      // 5051
            }
        }
    }
L5059:
    if (v5 != 0) {
        counts_to_position();                                        // 5064
        lcd_clear();                                                 // 5067
        if (axes_type > 1) {
            g_1191 = 1;                                                  // 5079
        }
        if (v9 == 77) {
            move_x = (g_17DC - backlash_xy);                             // 5097
            move_y = (g_17E0 - backlash_xy);                             // 50AA
            if (third_axis_type == 2) {
                move_zr = (g_17E4 - backlash_r);                             // 50C6
            } else {
                move_zr = (g_17E4 - backlash_z);                             // 50DC
            }
            move_axes(1);                                                // 50E7
        }
        move_x = g_17DC;                                             // 50F1
        move_y = g_17E0;                                             // 50FC
        move_zr = g_17E4;                                            // 5107
        if (v9 == 77) {
            if (!abort_flag != 0) {
                move_axes(2);                                                // 5128
            }
        }
        if (v9 != 77) {
            move_axes(2);                                                // 513C
        }
        g_1191 = 0;                                                  // 5145
    }
    lcd_clear();                                                 // 514C
    sub_6CC9();                                                  // 514F
    return;                                                      // 5157
}

cmd_k_goto_xyr()   // 5158
{
    counts_to_position();                                        // 515D
    command = 0;                                                 // 515F
    g_1178 = 0;                                                  // 516A
    lcd_clear();                                                 // 5170
    v5 = 0;                                                      // 5172
    g_17DC = pos_x;                                              // 517C
    g_17E0 = pos_y;                                              // 5187
    g_17E4 = pos_zr;                                             // 5192
    lcd_line1("GoTo  X    Y ");                                  // 519F
    wait_key();                                                  // 51A2
    v9 = (int)command;                                           // 51A8
    if (v9 == 49) {
        v9 = 77;                                                     // 51B5
    }
    if (v9 == 52) {
        v9 = 82;                                                     // 51C4
    }
    if (v9 == 77) {
        read_float(23);                                              // 51E0
        if (!number_ok != 0) goto L5357;
        if (float_value < (-g_1230)) goto L5357;
        if (float_value > g_1230) goto L5357;
        g_17DC = float_value;                                        // 521E
    }
    if (v9 == 77) {
        read_float(30);                                              // 5235
        if (!number_ok != 0) goto L5357;
        if (float_value < (-g_1238)) goto L5357;
        if (float_value > g_1238) goto L5357;
        g_17E0 = float_value;                                        // 5273
    }
    if (v9 != 77) {
        if (v9 != 82) goto L52B0;
    }
    if (axes_type == 3) {
        v7 = 82;                                                     // 5298
        g_2DAB = g_1244;                                             // 52A2
        g_2DAF = g_1248;                                             // 52AD
    }
L52B0:
    lcd_goto(17, v7);                                            // 52BE
    lcd_text_at(36, "     ");                                    // 52CD
    read_float(36);                                              // 52D7
    if (!number_ok != 0) {
        g_17E4 = pos_zr;                                             // 52EB
    } else {
        if (float_value < g_2DAB) {
            lcd_goto(1, 80);                                             // 530F
        } else {
            if (float_value > g_2DAF) {
                lcd_goto(1, 81);                                             // 5330
            } else {
                lcd_goto(1, 82);                                             // 5342
                g_17E4 = float_value;                                        // 534A
                v5 = 1;                                                      // 534F
            }
        }
    }
L5357:
    if (v5 != 0) {
        counts_to_position();                                        // 5362
        lcd_clear();                                                 // 5365
        if (axes_type > 1) {
            g_1192 = 1;                                                  // 5377
        }
        if (v9 == 77) {
            move_x = (g_17DC - backlash_xy);                             // 5395
            move_y = (g_17E0 - backlash_xy);                             // 53A8
            if (third_axis_type == 2) {
                move_zr = (g_17E4 - backlash_r);                             // 53C4
            } else {
                move_zr = (g_17E4 - backlash_z);                             // 53DA
            }
            move_axes(1);                                                // 53E5
        }
        move_x = g_17DC;                                             // 53EF
        move_y = g_17E0;                                             // 53FA
        move_zr = g_17E4;                                            // 5405
        if (v9 == 77) {
            if (!abort_flag != 0) {
                move_axes(2);                                                // 5426
            }
        }
        if (v9 != 77) {
            move_axes(2);                                                // 543A
        }
        g_1192 = 0;                                                  // 5443
    }
    lcd_clear();                                                 // 544A
    sub_6CC9();                                                  // 544D
    return;                                                      // 5455
}

cmd_O_set_xy()   // 5456
{
    v5 = 0;                                                      // 545A
    lcd_clear();                                                 // 545F
    if (third_axis_type == 3) {
        g_117E = 0;                                                  // 546A
    }
    g_17DC = pos_x;                                              // 5475
    g_17E0 = pos_y;                                              // 5480
    lcd_line1("Enter new XY");                                   // 548D
    read_float(23);                                              // 549D
    if (!number_ok == 0) {
        if (float_value != g_2DC5) {
            if (float_value < g_122C) goto L554B;
            if (float_value > g_1230) goto L554B;
            g_17DC = float_value;                                        // 54E7
        }
        read_float(30);                                              // 54F4
        if (!number_ok == 0) {
            if (float_value != g_2DC5) {
                if (float_value < g_1234) goto L554B;
                if (float_value > g_1238) goto L554B;
                g_17E0 = float_value;                                        // 553E
            }
            v5 = 1;                                                      // 5543
        }
    }
L554B:
    if (v5 != 0) {
        counts_to_position();                                        // 5556
        v4 = (offset_x + pos_x);                                     // 5568
        offset_x = (v4 - g_17DC);                                    // 557D
        v4 = (offset_y + pos_y);                                     // 5592
        offset_y = (v4 - g_17E0);                                    // 55A7
    }
    return sub_6CCE();                                           // 55AF
}

cmd_e_set_z()   // 55B0
{
    v5 = 0;                                                      // 55B4
    v7 = 32;                                                     // 55B9
    lcd_clear();                                                 // 55BE
    g_17E4 = pos_zr;                                             // 55C6
    lcd_line1("  Enter new :");                                  // 55D3
    v7 = 90;                                                     // 55DC
    g_2DAB = g_123C;                                             // 55E6
    g_2DAF = g_1240;                                             // 55F1
    lcd_goto(17, v7);                                            // 5602
    read_float(36);                                              // 560C
    if (float_value != g_2DC5) {
        if (float_value < g_2DAB) goto L565D;
        if (float_value > g_2DAF) goto L565D;
        if (number_ok != 0) {
            g_17E4 = float_value;                                        // 5650
        }
    }
    v5 = 1;                                                      // 5655
L565D:
    if (v5 != 0) {
        counts_to_position();                                        // 5668
        v4 = (offset_zr + pos_zr);                                   // 567A
        offset_zr = (v4 - g_17E4);                                   // 568F
    }
    return sub_6CCE();                                           // 5697
}

cmd_m_set_r()   // 5698
{
    v5 = 0;                                                      // 569C
    v7 = 32;                                                     // 56A1
    lcd_clear();                                                 // 56A6
    g_17E4 = pos_zr;                                             // 56AE
    lcd_line1("  Enter new :");                                  // 56BB
    v7 = 82;                                                     // 56C4
    g_2DAB = g_1244;                                             // 56CE
    g_2DAF = g_1248;                                             // 56D9
    lcd_goto(17, v7);                                            // 56EA
    read_float(36);                                              // 56F4
    if (float_value != g_2DC5) {
        if (float_value < g_2DAB) goto L5745;
        if (float_value > g_2DAF) goto L5745;
        if (number_ok != 0) {
            g_17E4 = float_value;                                        // 5738
        }
    }
    v5 = 1;                                                      // 573D
L5745:
    if (v5 != 0) {
        counts_to_position();                                        // 5750
        v4 = (offset_zr + pos_zr);                                   // 5762
        offset_zr = (v4 - g_17E4);                                   // 5777
    }
    return sub_6CCE();                                           // 577F
}

cmd_L_backlash_xy()   // 5780
{
    counts_to_position();                                        // 5785
    g_17DC = pos_x;                                              // 578D
    g_17E0 = pos_y;                                              // 5798
    move_x = (pos_x - backlash_xy);                              // 57AB
    move_y = (pos_y - backlash_xy);                              // 57BE
    move_axes(1);                                                // 57CB
    move_x = g_17DC;                                             // 57D3
    move_y = g_17E0;                                             // 57DE
    if (!abort_flag != 0) {
        move_axes(2);                                                // 57F5
    }
    return sub_6CC9();                                           // 57FC
}

cmd_w_backlash_xyz()   // 57FD
{
    counts_to_position();                                        // 5802
    if (axes_type > 1) {
        g_1191 = 1;                                                  // 5814
    }
    g_17DC = pos_x;                                              // 5820
    g_17E0 = pos_y;                                              // 582B
    g_17E4 = pos_zr;                                             // 5836
    move_x = (pos_x - backlash_xy);                              // 5849
    move_y = (pos_y - backlash_xy);                              // 585C
    move_zr = (pos_zr - backlash_z);                             // 586F
    move_axes(1);                                                // 587C
    move_x = g_17DC;                                             // 5884
    move_y = g_17E0;                                             // 588F
    move_zr = g_17E4;                                            // 589A
    if (!abort_flag != 0) {
        move_axes(2);                                                // 58B1
    }
    sub_6CC9();                                                  // 58B6
    g_1191 = 0;                                                  // 58BD
    return;                                                      // 58C3
}

cmd_v_backlash_xyr()   // 58C4
{
    counts_to_position();                                        // 58C9
    if (axes_type > 1) {
        g_1192 = 1;                                                  // 58DB
    }
    g_17DC = pos_x;                                              // 58E7
    g_17E0 = pos_y;                                              // 58F2
    g_17E4 = pos_zr;                                             // 58FD
    move_x = (pos_x - backlash_xy);                              // 5910
    move_y = (pos_y - backlash_xy);                              // 5923
    move_zr = (pos_zr - backlash_r);                             // 5936
    if (move_zr < f_zero) {
        move_zr = (move_zr + g_1888);                                // 5958
    }
    move_axes(1);                                                // 5965
    move_x = g_17DC;                                             // 596D
    move_y = g_17E0;                                             // 5978
    move_zr = g_17E4;                                            // 5983
    if (!abort_flag != 0) {
        move_axes(2);                                                // 599A
    }
    sub_6CC9();                                                  // 599F
    g_1192 = 0;                                                  // 59A6
    return;                                                      // 59AC
}

cmd_x_backlash()   // 59AD
{
    counts_to_position();                                        // 59B2
    g_17DC = pos_x;                                              // 59BA
    g_17E0 = pos_y;                                              // 59C5
    move_x = (pos_x - backlash_xy);                              // 59D8
    move_y = pos_y;                                              // 59E3
    move_axes(1);                                                // 59F0
    move_x = g_17DC;                                             // 59F8
    move_y = g_17E0;                                             // 5A03
    if (!abort_flag != 0) {
        move_axes(2);                                                // 5A1A
    }
    return sub_6CC9();                                           // 5A21
}

cmd_y_backlash()   // 5A22
{
    counts_to_position();                                        // 5A27
    g_17DC = pos_x;                                              // 5A2F
    g_17E0 = pos_y;                                              // 5A3A
    move_x = pos_x;                                              // 5A45
    move_y = (pos_y - backlash_xy);                              // 5A58
    move_axes(1);                                                // 5A65
    move_x = g_17DC;                                             // 5A6D
    move_y = g_17E0;                                             // 5A78
    if (!abort_flag != 0) {
        move_axes(2);                                                // 5A8F
    }
    return sub_6CC9();                                           // 5A96
}

cmd_z_backlash()   // 5A97
{
    counts_to_position();                                        // 5A9C
    if (axes_type > 1) {
        g_1191 = 1;                                                  // 5AAE
    }
    g_17DC = pos_x;                                              // 5ABA
    g_17E0 = pos_y;                                              // 5AC5
    g_17E4 = pos_zr;                                             // 5AD0
    move_x = pos_x;                                              // 5ADB
    move_y = pos_y;                                              // 5AE6
    move_zr = (pos_zr - backlash_z);                             // 5AF9
    move_axes(1);                                                // 5B06
    move_x = g_17DC;                                             // 5B0E
    move_y = g_17E0;                                             // 5B19
    move_zr = g_17E4;                                            // 5B24
    if (!abort_flag != 0) {
        move_axes(2);                                                // 5B3B
    }
    sub_6CC9();                                                  // 5B40
    g_1191 = 0;                                                  // 5B47
    return;                                                      // 5B4D
}

cmd_r_backlash()   // 5B4E
{
    counts_to_position();                                        // 5B53
    if (axes_type > 1) {
        g_1192 = 1;                                                  // 5B65
    }
    g_17DC = pos_x;                                              // 5B71
    g_17E0 = pos_y;                                              // 5B7C
    g_17E4 = pos_zr;                                             // 5B87
    move_x = pos_x;                                              // 5B92
    move_y = pos_y;                                              // 5B9D
    move_zr = (pos_zr - backlash_r);                             // 5BB0
    move_axes(1);                                                // 5BBD
    move_x = g_17DC;                                             // 5BC5
    move_y = g_17E0;                                             // 5BD0
    move_zr = g_17E4;                                            // 5BDB
    if (!abort_flag != 0) {
        move_axes(2);                                                // 5BF2
    }
    sub_6CC9();                                                  // 5BF7
    g_1192 = 0;                                                  // 5BFE
    return;                                                      // 5C04
}

menu_read_value(arg1, arg2, arg3)   // 5C05
{
L5C0D:
    sub_3CB6();                                                  // 5C10
    lcd_line2(arg1);                                             // 5C19
    g_11A8 = *arg2;                                              // 5C1C
    sub_3EFD(36);                                                // 5C29
    read_integer(36);                                            // 5C33
    if (!number_ok == 0) {
        if (number_ok == 0) goto L5C0D;
        if (int_value > arg3) goto L5C0D;
        *arg2 = int_value;                                           // 5C5C
    }
    return sub_3CB6();                                           // 5C6B
}

menu1_axes()   // 5C6C
{
    lcd_clear();                                                 // 5C71
    lcd_goto(1, 30);                                             // 5C80
    lcd_goto(20, 29);                                            // 5C8F
    lcd_text_at(3, "Set drive axes");                            // 5C9E
    lcd_menu("XY<1> XYZ<2> XYR<3>");                             // 5CA8
    if (axes_type >= 1) {
        if (axes_type <= 3) goto L5CC4;
    }
    axes_type = 1;                                               // 5CC1
L5CC4:
    if (command >= '1') {
        if (command <= '3') {
            third_axis_type = command - 49;                              // 5CDB
            axes_type = (int)(command - 48);                             // 5CE6
        }
    }
    if (axes_type == 1) {
        g_2DC9 = 3;                                                  // 5CF7
        g_2DCB = 4;                                                  // 5CFD
    } else {
        g_2DCB = 0;                                                  // 5D06
        g_2DC9 = g_2DCB;                                             // 5D0C
    }
    return;                                                      // 5D11
}

menu2_xy_speed()   // 5D12
{
    lcd_clear();                                                 // 5D17
    lcd_line1("XY Speed");                                       // 5D21
    v2 = &speed_max_x;                                           // 5D24
    menu_read_value("Speed max", v2, 255);                       // 5D39
    v2 = &g_11EC;                                                // 5D3C
    menu_read_value("Ramp-up  ", v2, 50);                        // 5D53
    speed_max_y = speed_max_x;                                   // 5D56
    g_1202 = g_11EC;                                             // 5D5C
    v2 = &speed_min;                                             // 5D62
    menu_read_value("Speed min", v2, 50);                        // 5D79
    v2 = &g_11EA;                                                // 5D7C
    return menu_read_value("Ramp down ", v2, 1000);              // 5D93
}

menu7_zr_speed()   // 5D94
{
    lcd_clear();                                                 // 5D99
    if (axes_type == 2) {
        lcd_line1("Z drive speed");                                  // 5DAE
        v2 = &speed_max_z;                                           // 5DB1
        menu_read_value("Z speed max", v2, 255);                     // 5DC6
        v2 = &g_11F4;                                                // 5DC9
        menu_read_value("Z ramp-up  ", v2, 50);                      // 5DDE
    }
    if (axes_type == 3) {
        lcd_line1("R drive speed");                                  // 5DF5
        v2 = &speed_max_r;                                           // 5DF8
        menu_read_value("R speed max", v2, 255);                     // 5E0D
        v2 = &g_11FE;                                                // 5E10
        menu_read_value("R ramp-up  ", v2, 50);                      // 5E25
    }
    return;                                                      // 5E29
}

unused_limits_menu()   // 5E2A
{
    v6 = 1;                                                      // 5E2F
    while (v6 <= 3) {
        if (v6 == 3) {
            if (axes_type == 1) goto L5F59;
        }
        lcd_clear();                                                 // 5E63
        lcd_line1("  Limit Min");                                    // 5E6D
        lcd_goto(1, k_A804[v6*2]);                                   // 5E83
        g_1814 = *(((v6*2)*2) + &g_2CDE);                            // 5E91
        sub_3E67(14);                                                // 5E9E
        lcd_line2("New value ?");                                    // 5EA8
        read_float(34);                                              // 5EB2
        if (number_ok != 0) {
            if (float_value > g_122C) {
                *(((v6*2)*2) + &g_2CDE) = float_value;                       // 5ED8
            }
        }
        lcd_clear();                                                 // 5EDE
        lcd_line1("  Limit Max");                                    // 5EE8
        lcd_goto(1, k_A804[v6*2]);                                   // 5EFE
        g_1814 = *(((v6*2)*2) + &g_2CF6);                            // 5F0C
        sub_3E67(14);                                                // 5F19
        lcd_line2("New value ?");                                    // 5F23
        read_float(34);                                              // 5F2D
        if (number_ok != 0) {
            if (float_value < g_1230) {
                *(((v6*2)*2) + &g_2CF6) = float_value;                       // 5F53
            }
        }
        v6 = v6 + 1;                                                 // 5E43
    }
L5F59:
    return;                                                      // 5F5B
}

menu3_xy_backlash()   // 5F5C
{
    f_to_text(7, 3);                                             // 5F6D
    lcd_clear();                                                 // 5F70
    lcd_line1("XY backlash :");                                  // 5F7A
    g_1814 = backlash_xy;                                        // 5F82
    sub_3E67(14);                                                // 5F8F
    lcd_line2("New value  ?");                                   // 5F99
    read_float(34);                                              // 5FA3
    if (number_ok != 0) {
        backlash_xy = float_value;                                   // 5FB4
    }
    return;                                                      // 5FB9
}

menu4_z_backlash()   // 5FBA
{
    f_to_text(7, 3);                                             // 5FCB
    lcd_clear();                                                 // 5FCE
    if (axes_type == 2) {
        lcd_clear();                                                 // 5FDC
        lcd_line1("Z backlash :");                                   // 5FE6
        g_1814 = backlash_z;                                         // 5FEE
        sub_3E67(14);                                                // 5FFB
        lcd_line2("New value  ?");                                   // 6005
        read_float(34);                                              // 600F
        if (number_ok != 0) {
            backlash_z = float_value;                                    // 6020
        }
    }
    return;                                                      // 6025
}

menu5_r_backlash()   // 6026
{
    f_to_text(7, 3);                                             // 6037
    lcd_clear();                                                 // 603A
    if (axes_type == 3) {
        lcd_clear();                                                 // 6048
        lcd_line1("R backlash :");                                   // 6052
        g_1814 = backlash_r;                                         // 605A
        sub_3E67(14);                                                // 6067
        lcd_line2("New value  ?");                                   // 6071
        read_float(34);                                              // 607B
        if (number_ok != 0) {
            backlash_r = float_value;                                    // 608C
        }
    }
    return;                                                      // 6091
}

unused_auto_centre()   // 6092
{
    lcd_line1("    AUTO-CENTRE");                                // 609E
    lcd_line2("Press ENTER to start");                           // 60A8
    delay(5000);                                                 // 60B2
    wait_key();                                                  // 60B5
    if (command == 13) {
        lcd_clear();                                                 // 60C1
        v4 = &move_x;                                                // 60C4
        f_from_text(v4, "-99");                                      // 60D4
        v4 = &move_y;                                                // 60D7
        f_from_text(v4, "-99");                                      // 60E7
        if (third_axis_type != 0) {
            move_zr = pos_zr;                                            // 60F8
        } else {
            move_zr = f_zero;                                            // 6106
        }
        move_axes(1);                                                // 6113
        if (!abort_flag != 0) {
            offset_x = (offset_x + pos_x);                               // 612F
            offset_y = (offset_y + pos_y);                               // 6142
            v4 = &move_x;                                                // 6148
            f_from_text(v4, "40");                                       // 6158
            v4 = &move_y;                                                // 615B
            f_from_text(v4, "20");                                       // 616B
            move_axes(2);                                                // 6173
        }
    }
    return;                                                      // 6177
}

menu6_version()   // 6178
{
    lcd_clear();                                                 // 617D
    lcd_text_at(3, "STAGE CONTROL");                             // 618C
    lcd_line2("Version 0.0");                                    // 6196
    wait_key();                                                  // 6199
    return lcd_clear();                                          // 619E
}

unused_automag_menu()   // 619F
{
    lcd_clear();                                                 // 61A4
    lcd_line1(" AUTOMAGSPEED - ");                               // 61AE
    lcd_text_at(17, k_A8E0[((int)automag_on)*2]);                // 61C8
    lcd_text_at(22, "1=on 0=off");                               // 61D7
    sub_418D(38);                                                // 61E1
    if (command != '0') {
        if (command != '1') goto L6222;
    }
    automag_on = command - 48;                                   // 61F8
    sub_3CB6();                                                  // 61FE
    lcd_text_at(17, k_A8E0[((int)automag_on)*2]);                // 6218
    delay(10000);                                                // 6220
L6222:
    return lcd_clear();                                          // 6227
}

menu8_baud()   // 6228
{
    lcd_clear();                                                 // 622D
    lcd_line1("Baud rate :");                                    // 6237
    g_11A8 = k_A900[((int)g_1121)*2];                            // 6245
    sub_3EFD(13);                                                // 6252
    lcd_line2("New value :");                                    // 625C
    read_integer(33);                                            // 6266
    v4 = 1;                                                      // 6269
L626B:
    if (v4 < 16) {
        goto L6282;
    L6278:
        v4 = v4 + 1;                                                 // 627D
        goto L626B;
    L6282:
        v2 = k_A900[v4*2];                                           // 628C
        if (int_value != v2) goto L6278;
        ACIA_CONTROL = (char)(16 + v4);                              // 629F
        g_1121 = (char)v4;                                           // 62A6
    }
    if (number_ok != 0) {
        if (v4 == 16) {
            lcd_line2("Invalid baud rate");                              // 62CC
            delay(30000);                                                // 62D4
        }
    }
    return sub_6CCE();                                           // 62DB
}

defaults_full()   // 62DC
{
    g_11EC = 10;                                                 // 62E1
    g_1202 = 10;                                                 // 62E7
    g_11F4 = 10;                                                 // 62ED
    speed_min = 5;                                               // 62F3
    g_11EA = 200;                                                // 62F9
    g_1920 = f_zero;                                             // 6304
    v2 = &mm_per_count_x;                                        // 630A
    f_from_text(v2, "0.00025");                                  // 631A
    v2 = &mm_per_count_y;                                        // 631D
    f_from_text(v2, "0.00025");                                  // 632D
    v2 = &mm_per_count_z;                                        // 6330
    f_from_text(v2, "0.0001");                                   // 6340
    v2 = &g_18CC;                                                // 6343
    f_from_text(v2, "8");                                        // 6353
    v2 = &g_1914;                                                // 6356
    f_from_text(v2, "40");                                       // 6366
    v2 = &g_1918;                                                // 6369
    f_from_text(v2, "20");                                       // 6379
    v2 = &g_191C;                                                // 637C
    f_from_text(v2, "20");                                       // 638C
    v2 = &backlash_xy;                                           // 638F
    f_from_text(v2, "0.5");                                      // 639F
    v2 = &backlash_z;                                            // 63A2
    f_from_text(v2, "0.5");                                      // 63B2
    v2 = &backlash_r;                                            // 63B5
    f_from_text(v2, "5.0");                                      // 63C5
    speed_max_x = 200;                                           // 63C8
    speed_max_y = 200;                                           // 63CE
    speed_max_z = 200;                                           // 63D4
    speed_max_r = 50;                                            // 63DA
    g_119A = 0;                                                  // 63DF
    g_11A0 = 1;                                                  // 63E4
    g_119B = 0;                                                  // 63E9
    g_11A1 = 1;                                                  // 63EE
    g_119C = 1;                                                  // 63F3
    g_11A2 = 1;                                                  // 63F8
    g_119D = 1;                                                  // 63FD
    g_11A3 = 1;                                                  // 6402
    offset_x = f_zero;                                           // 640D
    offset_y = f_zero;                                           // 6418
    offset_zr = f_zero;                                          // 6423
    v4 = 1;                                                      // 6429
    while (v4 <= 5) {
        *(((v4*2)*2) + &g_2CF6) = g_1230;                            // 6450
        *(((v4*2)*2) + &g_2CDE) = g_122C;                            // 6461
        v4 = v4 + 1;                                                 // 643D
    }
    v4 = 0;                                                      // 646A
    while (v4 < 100) {
        *(((v4*2)*2) + &g_12E8) = f_zero;                            // 6491
        *(((v4*2)*2) + &g_1478) = f_zero;                            // 64A2
        *(((v4*2)*2) + &g_1608) = f_zero;                            // 64B3
        v4 = v4 + 1;                                                 // 647E
    }
    sub_73DF();                                                  // 64BC
    return sub_6CCE();                                           // 64C1
}

defaults()   // 64C2
{
    g_11EC = 10;                                                 // 64C7
    g_1202 = 10;                                                 // 64CD
    g_11F4 = 10;                                                 // 64D3
    speed_min = 5;                                               // 64D9
    g_11EA = 200;                                                // 64DF
    g_1920 = f_zero;                                             // 64EA
    v2 = &mm_per_count_x;                                        // 64F0
    f_from_text(v2, "0.00025");                                  // 6500
    v2 = &mm_per_count_y;                                        // 6503
    f_from_text(v2, "0.00025");                                  // 6513
    v2 = &mm_per_count_z;                                        // 6516
    f_from_text(v2, "0.0001");                                   // 6526
    v2 = &g_18CC;                                                // 6529
    f_from_text(v2, "8");                                        // 6539
    v2 = &g_1914;                                                // 653C
    f_from_text(v2, "40");                                       // 654C
    v2 = &g_1918;                                                // 654F
    f_from_text(v2, "20");                                       // 655F
    v2 = &g_191C;                                                // 6562
    f_from_text(v2, "20");                                       // 6572
    v2 = &backlash_xy;                                           // 6575
    f_from_text(v2, "0.5");                                      // 6585
    v2 = &backlash_z;                                            // 6588
    f_from_text(v2, "0.5");                                      // 6598
    v2 = &backlash_r;                                            // 659B
    f_from_text(v2, "5.0");                                      // 65AB
    speed_max_x = 200;                                           // 65AE
    speed_max_y = 200;                                           // 65B4
    speed_max_z = 200;                                           // 65BA
    speed_max_r = 68;                                            // 65C0
    g_119A = 0;                                                  // 65C5
    g_11A0 = 1;                                                  // 65CA
    g_119B = 0;                                                  // 65CF
    g_11A1 = 1;                                                  // 65D4
    g_119C = 1;                                                  // 65D9
    g_11A2 = 1;                                                  // 65DE
    g_119D = 1;                                                  // 65E3
    g_11A3 = 0;                                                  // 65E8
    v4 = 1;                                                      // 65EE
    while (v4 <= 5) {
        *(((v4*2)*2) + &g_2CF6) = g_1230;                            // 6615
        *(((v4*2)*2) + &g_2CDE) = g_122C;                            // 6626
        v4 = v4 + 1;                                                 // 6602
    }
    sub_73DF();                                                  // 662F
    return sub_6CCE();                                           // 6634
}

cmd_n()   // 6635
{
    axes_type = 3;                                               // 663A
    third_axis_type = 2;                                         // 663F
    return;                                                      // 6644
}

cmd_o()   // 6645
{
    axes_type = 2;                                               // 664A
    third_axis_type = 1;                                         // 664F
    return;                                                      // 6654
}

cmd_F_menu()   // 6655
{
    g_1178 = 0;                                                  // 6659
    lcd_clear();                                                 // 665F
    lcd_goto(1, 30);                                             // 666E
    lcd_text_at(8, "CAL");                                       // 667D
    lcd_goto(20, 29);                                            // 668C
    lcd_menu(&k_A9AA);                                           // 6696
    lcd_clear();                                                 // 6699
    if (((int)command) != 48) {
        if (((int)command) == 49) goto L66D7;
        if (((int)command) == 50) goto L66DD;
        if (((int)command) == 51) goto L66E3;
        if (((int)command) == 52) goto L66E9;
        if (((int)command) == 53) goto L66EF;
        if (((int)command) == 54) goto L66F5;
        if (((int)command) == 55) goto L66FB;
        if (((int)command) == 56) goto L6701;
        if (((int)command) == 57) goto L6707;
        goto L670D;
    }
    g_1186 = g_1186 ^ 1;                                         // 66D1
    goto L670D;
L66D7:
    menu1_axes();                                                // 66DA
    goto L670D;
L66DD:
    menu2_xy_speed();                                            // 66E0
    goto L670D;
L66E3:
    menu3_xy_backlash();                                         // 66E6
    goto L670D;
L66E9:
    menu4_z_backlash();                                          // 66EC
    goto L670D;
L66EF:
    menu5_r_backlash();                                          // 66F2
    goto L670D;
L66F5:
    menu6_version();                                             // 66F8
    goto L670D;
L66FB:
    menu7_zr_speed();                                            // 66FE
    goto L670D;
L6701:
    menu8_baud();                                                // 6704
    goto L670D;
L6707:
    defaults();                                                  // 670A
L670D:
    return sub_6CCE();                                           // 6712
}

sub_6713()   // 6713
{
    sub_30C8(&g_2D8E);                                           // 671F
    v6 = g_2D90;                                                 // 6722
    v6 = v6 & 32767;                                             // 672F
    g_1814 = ((float)v6);                                        // 6739
    g_2D82 = (g_1814 / g_189C);                                  // 674C
    return;                                                      // 6751
}

serial_init()   // 6752
{
    <>$0001> = 1;                                                // 6756
    <>$0000> = 0;                                                // 675B
    ACIA_STATUS = 1;                                             // 6760
    ACIA_COMMAND = 9;                                            // 6765
    ACIA_CONTROL = 16 + g_1121;                                  // 676D
    return;                                                      // 6772
}

sub_6773(arg1, arg2)   // 6773
{
    if (*arg1 > 255) {
        *arg1 = arg2;                                                // 6786
    }
    if (*arg1 < 0) {
        *arg1 = arg2;                                                // 679B
    }
    return;                                                      // 67A1
}

init_variables()   // 67A2
{
    g_1101 = 57;                                                 // 67A6
    g_1125 = 0;                                                  // 67AB
    g_112F = 0;                                                  // 67B0
    g_1131 = 0;                                                  // 67B5
    g_11D8 = 2047;                                               // 67BB
    speed_zr = 0;                                                // 67C1
    speed_y = speed_zr;                                          // 67C7
    speed_x = speed_y;                                           // 67CA
    number_ok = 0;                                               // 67CF
    automag_on = 1;                                              // 67D4
    g_1177 = 0;                                                  // 67D9
    g_2D1C = 0;                                                  // 67DE
    dir_x = 0;                                                   // 67E3
    dir_y = 0;                                                   // 67E8
    dir_zr = 0;                                                  // 67ED
    g_1113 = 0;                                                  // 67F2
    g_1115 = 0;                                                  // 67F7
    g_1127 = 0;                                                  // 67FC
    g_110B = 0;                                                  // 6801
    g_110C = 0;                                                  // 6806
    g_2D71 = 0;                                                  // 680B
    mask_sw_x_neg = 1;                                           // 6810
    mask_sw_x_pos = 2;                                           // 6815
    mask_sw_y_neg = 4;                                           // 681A
    mask_sw_y_pos = 8;                                           // 681F
    mask_sw_z_neg = 16;                                          // 6824
    mask_sw_z_pos = 32;                                          // 6829
    g_11D4 = 0;                                                  // 682F
    g_11D6 = 0;                                                  // 6835
    g_111E = 1;                                                  // 683A
    g_11DA = 0;                                                  // 6840
    g_11DC = 0;                                                  // 6846
    g_11DE = 0;                                                  // 684C
    g_112D = 0;                                                  // 6851
    g_112E = 1;                                                  // 6856
    g_1120 = 1;                                                  // 685B
    g_111F = 1;                                                  // 6860
    g_112B = 2;                                                  // 6865
    g_117E = 0;                                                  // 686A
    g_11B0 = 0;                                                  // 6870
    g_11B2 = 0;                                                  // 6876
    g_11B4 = 0;                                                  // 687C
    g_11B6 = 0;                                                  // 6882
    g_11B8 = 0;                                                  // 6888
    g_11BA = 0;                                                  // 688E
    g_11BC = 0;                                                  // 6894
    g_11BE = 0;                                                  // 689A
    g_11C0 = 0;                                                  // 68A0
    g_11C2 = 0;                                                  // 68A6
    g_11C4 = 0;                                                  // 68AC
    g_11C6 = 0;                                                  // 68B2
    g_11C8 = 0;                                                  // 68B8
    g_11CA = 0;                                                  // 68BE
    g_11CC = 0;                                                  // 68C4
    control_copy = 0;                                            // 68C9
    CONTROL = control_copy;                                      // 68CF
    if (g_110E != 0) {
        if (third_axis_type == 3) {
            g_1105 = 0;                                                  // 68E6
            g_0E1E = g_1105;                                             // 68EC
        }
    }
    g_1179 = 0;                                                  // 68F1
    g_117F = 0;                                                  // 68F6
    xy_range = 3;                                                // 68FB
    g_2DF1 = 3;                                                  // 6901
    g_11EE = 4;                                                  // 6907
    g_1185 = 0;                                                  // 690C
    g_1121 = 15;                                                 // 6911
    g_1186 = 0;                                                  // 6916
    g_1187 = 0;                                                  // 691B
    g_118D = 0;                                                  // 6920
    g_2D70 = 0;                                                  // 6925
    g_2DCD = 0;                                                  // 692B
    g_2D8E = &g_2B67;                                            // 6936
    g_2D90 = 12345;                                              // 6942
    g_2D92 = 0;                                                  // 6949
    g_2DCF = 1;                                                  // 694F
    g_2DD1 = 2;                                                  // 6955
    g_2DD5 = 1;                                                  // 695B
    g_2DD3 = g_2DD5;                                             // 6961
    g_2DD7 = 0;                                                  // 6967
    g_2DDD = 10;                                                 // 696D
    g_2DDF = 5;                                                  // 6973
    g_2DE1 = 5;                                                  // 6979
    g_2DE3 = 22;                                                 // 697F
    g_2DE9 = 0;                                                  // 6985
    g_2DEB = 3;                                                  // 698B
    g_2E77 = 175;                                                // 6991
    g_2E79 = 2;                                                  // 6997
    v4 = 1;                                                      // 699D
    while (v4 <= 2) {
        *(v4 + &g_118E) = 1;                                         // 69BF
        v4 = v4 + 1;                                                 // 69B1
    }
    v4 = 3;                                                      // 69C9
    while (v4 <= 5) {
        *(v4 + &g_118E) = 0;                                         // 69EB
        v4 = v4 + 1;                                                 // 69DD
    }
    v4 = 0;                                                      // 69F5
    while (v4 < 64) {
        *(v4 + &g_2D1F) = 0;                                         // 6A17
        v4 = v4 + 1;                                                 // 6A09
    }
    if (g_11E0 == 7) {
        g_117C = 1;                                                  // 6A2B
    } else {
        g_117C = 0;                                                  // 6A33
    }
    if (g_11E0 == 8) {
        g_1123 = 1;                                                  // 6A43
    } else {
        g_1123 = 0;                                                  // 6A4B
    }
    if (g_11E0 == 10) {
        g_1199 = 1;                                                  // 6A5B
    } else {
        g_1199 = 0;                                                  // 6A63
    }
    if (g_117C != 0) {
        g_1186 = 1;                                                  // 6A71
    }
    v2 = &g_2D6B;                                                // 6A77
    sub_6773(v2, 40);                                            // 6A89
    v2 = &g_2D6D;                                                // 6A8C
    sub_6773(v2, 40);                                            // 6A9E
    v2 = &speed_max_x;                                           // 6AA1
    sub_6773(v2, 150);                                           // 6AB1
    v2 = &speed_max_y;                                           // 6AB4
    sub_6773(v2, 150);                                           // 6AC4
    v2 = &g_2D5F;                                                // 6AC7
    sub_6773(v2, 60);                                            // 6AD9
    v2 = &g_2D63;                                                // 6ADC
    sub_6773(v2, 255);                                           // 6AEC
    v2 = &g_2D61;                                                // 6AEF
    sub_6773(v2, 60);                                            // 6B01
    v2 = &g_2D65;                                                // 6B04
    sub_6773(v2, 255);                                           // 6B14
    v2 = &g_2DBF;                                                // 6B17
    sub_6773(v2, 100);                                           // 6B29
    v2 = &g_2DC1;                                                // 6B2C
    sub_6773(v2, 100);                                           // 6B3E
    v2 = &g_2DC3;                                                // 6B41
    return sub_6773(v2, 100);                                    // 6B55
}

irq_empty()   // 6B56
{
L310C:
    pull x;                                                      // 310C
    asm("stx $02");                                              // 310E
    pull x;                                                      // 3110
    asm("stx $00");                                              // 3112
    return_from_interrupt;                                       // 3114
    sub_3100();                                                  // 6B5D
    goto L310C;
}

read_encoders()   // 6B60
{
    g_11B2 = ENC_X_HI;                                           // 6B65
    if ((g_11B2 - g_11B4) < -2000) {
        g_11B0 = g_11B0 + 1;                                         // 6B79
    }
    if ((g_11B2 - g_11B4) > 2000) {
        g_11B0 = g_11B0 - 1;                                         // 6B90
    }
    g_11B4 = g_11B2;                                             // 6B96
    g_11B8 = ENC_Y_HI;                                           // 6B9C
    if ((g_11B8 - g_11BA) < -2000) {
        g_11B6 = g_11B6 + 1;                                         // 6BB0
    }
    if ((g_11B8 - g_11BA) > 2000) {
        g_11B6 = g_11B6 - 1;                                         // 6BC7
    }
    g_11BA = g_11B8;                                             // 6BCD
    g_11BE = ENC_ZR_HI;                                          // 6BD3
    if ((g_11BE - g_11C0) < -2000) {
        g_11BC = g_11BC + 1;                                         // 6BE7
    }
    if ((g_11BE - g_11C0) > 2000) {
        g_11BC = g_11BC - 1;                                         // 6BFE
    }
    g_11C0 = g_11BE;                                             // 6C04
    g_2D8E = g_2D8E + 1;                                         // 6C11
    g_2D90 = g_2D90 - 1;                                         // 6C1F
    return 11664;                                                // 6C25
}

sub_6C26()   // 6C26
{
    stop_all();                                                  // 6C2B
    g_2D1C = 1;                                                  // 6C2D
    return;                                                      // 6C32
}

drive_enable(arg1)   // 6C33
{
    if (arg1 != 0) {
        control_copy = control_copy | 16;                            // 6C46
    } else {
        control_copy = control_copy & (-17);                         // 6C55
    }
    CONTROL = control_copy;                                      // 6C5B
    g_117F = arg1;                                               // 6C60
    return;                                                      // 6C65
}

encoder_clear()   // 6C66
{
    control_copy = control_copy & 127;                           // 6C71
    CONTROL = control_copy & 127;                                // 6C74
    delay(100);                                                  // 6C81
    control_copy = control_copy | (-128);                        // 6C8A
    CONTROL = control_copy | (-128);                             // 6C8D
    g_11B0 = 0;                                                  // 6C93
    g_11B2 = 0;                                                  // 6C99
    g_11B4 = 0;                                                  // 6C9F
    g_11B6 = 0;                                                  // 6CA5
    g_11B8 = 0;                                                  // 6CAB
    g_11BA = 0;                                                  // 6CB1
    g_11BC = 0;                                                  // 6CB7
    g_11BE = 0;                                                  // 6CBD
    g_11C0 = 0;                                                  // 6CC3
    return;                                                      // 6CC8
}

sub_6CC9()   // 6CC9
{
    return;                                                      // 6CCD
}

sub_6CCE()   // 6CCE
{
    lcd_clear();                                                 // 6CD3
    return sub_6CC9();                                           // 6CD8
}

xy_speed_range(arg1)   // 6CD9
{
    v6 = 0;                                                      // 6CDE
    v8 = 0;                                                      // 6CE3
    if (arg1 == 'c') {
        xy_range = xy_range + 1;                                     // 6CF1
    } else {
        if (arg1 == -99) {
            xy_range = xy_range - 1;                                     // 6D03
        } else {
            if (arg1 >= 0) {
                xy_range = arg1;                                             // 6D13
                v8 = 1;                                                      // 6D19
            }
        }
    }
    if ((int)xy_range < v6) {
        xy_range = (char)v6;                                         // 6D30
    }
    if (xy_range > 3) {
        xy_range = 3;                                                // 6D3E
    }
    if (automag_on != 0) {
        if (!v8 != 0) {
            v4 = &g_2E17;                                                // 6D5A
            f_from_text(v4, k_AA30[((int)xy_range)*2]);                  // 6D75
            goto L6DC1;
        }
    }
    v4 = control_copy & (-97);                                   // 6D81
    v3 = k_AA17[(int)xy_range];                                  // 6D8F
    control_copy = v4 + v3;                                      // 6D95
    if (arg1 == 2) {
        control_copy = control_copy | 8;                             // 6DA9
    } else {
        control_copy = control_copy & (-9);                          // 6DB8
    }
    CONTROL = control_copy;                                      // 6DBE
L6DC1:
    return sub_6CC9();                                           // 6DC6
}

cmd_P_xy_range()   // 6DC7
{
    lcd_clear();                                                 // 6DCC
    lcd_line1("  SPEED RANGE  1..3");                            // 6DD6
    wait_key();                                                  // 6DD9
    if (command >= '1') {
        if (command <= '3') {
            v4 = &g_2E17;                                                // 6DEE
            f_from_text(v4, k_AA30[((int)(command - 48))*2]);            // 6E09
        }
    }
    xy_range = command - 48;                                     // 6E10
    if (!automag_on != 0) {
        xy_speed_range(command - 48);                                // 6E29
    }
    sub_3CA0();                                                  // 6E2E
    return sub_6CC9();                                           // 6E33
}

cmd_d_z_range()   // 6E34
{
    lcd_clear();                                                 // 6E39
    lcd_line1(" ZSPEED RANGE  1..3");                            // 6E43
    wait_key();                                                  // 6E46
    if (command >= '1') {
        if (command <= '3') {
            g_2E77 = k_AA4C[((int)(command - 49))*2];                    // 6E68
        }
    }
    return sub_3CA0();                                           // 6E70
}

cmd_l_r_range()   // 6E71
{
    lcd_clear();                                                 // 6E76
    lcd_line1(" RSPEED RANGE  1..3");                            // 6E80
    wait_key();                                                  // 6E83
    if (command >= '1') {
        if (command <= '3') {
            g_2E77 = k_AA66[((int)(command - 49))*2];                    // 6EA5
        }
    }
    g_2E79 = (int)(command - 48);                                // 6EB0
    if (g_2E79 == 1) {
        control_copy = control_copy | 8;                             // 6EC4
    } else {
        control_copy = control_copy & (-9);                          // 6ED3
    }
    CONTROL = control_copy;                                      // 6ED9
    return sub_3CA0();                                           // 6EE1
}

counts_to_position()   // 6EE2
{
    v4 = ((((float)g_11B0)) * g_188C);                           // 6EF9
    g_179C = (v4 + (((float)g_11B2)));                           // 6F11
    g_12A8 = (g_179C * mm_per_count_x);                          // 6F24
    v4 = ((((float)g_11B6)) * g_188C);                           // 6F3C
    g_179C = (v4 + (((float)g_11B8)));                           // 6F54
    g_12AC = (g_179C * mm_per_count_y);                          // 6F67
    v4 = ((((float)g_11BC)) * g_188C);                           // 6F7F
    g_179C = (v4 + (((float)g_11BE)));                           // 6F97
    g_12B0 = (g_179C * mm_per_count_z);                          // 6FAA
    if (g_11A0 != 0) {
        g_12A8 = (-g_12A8);                                          // 6FC1
    }
    if (g_11A1 != 0) {
        g_12AC = (-g_12AC);                                          // 6FD8
    }
    if (g_11A2 != 0) {
        g_12B0 = (-g_12B0);                                          // 6FEF
    }
    if (third_axis_type == 2) {
        v4 = ((((float)g_11BC)) * g_188C);                           // 7010
        g_179C = (v4 + (((float)g_11BE)));                           // 7028
        if (g_11A3 != 0) {
            g_179C = (-g_179C);                                          // 703F
        }
        v4 = (g_179C * g_12BC);                                      // 7054
        g_12B0 = (v4 / g_18CC);                                      // 7069
    }
    pos_x = (g_12A8 - offset_x);                                 // 707C
    pos_y = (g_12AC - offset_y);                                 // 708F
    pos_zr = (g_12B0 - offset_zr);                               // 70A2
    if (third_axis_type == 2) {
        while (pos_zr > g_1888) {
            pos_zr = (pos_zr - g_1888);                                  // 70CD
        }
        while (pos_zr < f_zero) {
            pos_zr = (pos_zr + g_1888);                                  // 70F2
        }
    }
    return;                                                      // 70FA
}

show_position()   // 70FB
{
    if (g_1185 != 0) {
        f_to_text(8, 4);                                             // 7115
    } else {
        if (g_1199 != 0) {
            f_to_text(8, 3);                                             // 7130
        } else {
            f_to_text(7, 3);                                             // 7140
        }
    }
    if (pos_x > g_2E7F) {
        if (pos_x < g_2E7B) {
            sub_4699();                                                  // 7163
            lcd_text_at(21 + g_2DC9);                                    // 7170
            goto L718B;
        }
    }
    g_1814 = pos_x;                                              // 717B
    sub_3E67(21 + g_2DC9);                                       // 7189
L718B:
    if (pos_y > g_2E7F) {
        if (pos_y < g_2E7B) {
            sub_4699();                                                  // 71AC
            lcd_text_at(28 + g_2DC9);                                    // 71B9
            goto L71D4;
        }
    }
    g_1814 = pos_y;                                              // 71C4
    sub_3E67(28 + g_2DCB);                                       // 71D2
L71D4:
    if (!g_1124 != 0) {
        f_to_text(5, 1);                                             // 71ED
    }
    if (axes_type >= 2) {
        g_1814 = pos_zr;                                             // 7202
        if (!g_2DE9 != 0) {
            if (axes_type >= 5) {
                if ((int)g_117E != 0) {
                    if ((int)g_117E == 1) goto L7268;
                    if ((int)g_117E == 2) goto L729E;
                    if ((int)g_117E == 3) goto L72BB;
                    goto L72D8;
                }
                g_1814 = pos_zr;                                             // 7253
                lcd_text_at(19, "Z");                                        // 7265
                goto L72D8;
            L7268:
                if (axes_type == 7) {
                    g_1814 = pos_zr;                                             // 727B
                } else {
                    g_1814 = g_128C;                                             // 7289
                }
                lcd_text_at(19, "R");                                        // 729B
                goto L72D8;
            L729E:
                g_1814 = g_1298;                                             // 72A6
                lcd_text_at(19, "T");                                        // 72B8
                goto L72D8;
            L72BB:
                g_1814 = g_12A4;                                             // 72C3
                lcd_text_at(18, "FZ");                                       // 72D5
            }
        }
    L72D8:
        sub_3E67(36);                                                // 72E0
    }
    if (g_110B != 0) {
        g_2DCD = g_2DCD + 1;                                         // 72F1
        if (!g_2D70 != 0) {
            if (g_2DCD == 4) {
                lcd_text_at(1, "    ");                                      // 7318
            }
        }
        if (g_2DCD != 8) goto L7337;
        g_2DCD = 0;                                                  // 7328
        sub_6CC9();                                                  // 732B
    } else {
        g_2DCD = 0;                                                  // 7334
    }
L7337:
    return;                                                      // 7339
}

show_position_all()   // 733A
{
    counts_to_position();                                        // 733F
    return show_position();                                      // 7344
}

sub_7345()   // 7345
{
    if (g_1199 != 0) {
        f_to_text(8, 3);                                             // 735F
    } else {
        f_to_text(7, 3);                                             // 736F
    }
    g_1814 = g_17A8;                                             // 7379
    sub_3E67(21 + g_2DC9);                                       // 7389
    g_1814 = g_17AC;                                             // 7391
    sub_3E67(28 + g_2DCB);                                       // 73A1
    if (!g_1124 != 0) {
        f_to_text(5, 1);                                             // 73BA
    }
    if (axes_type >= 2) {
        g_1814 = g_17B0;                                             // 73CF
        sub_3E67(36);                                                // 73DA
    }
    return;                                                      // 73DE
}

sub_73DF()   // 73DF
{
    if (g_1177 != 0) {
        v6 = 0;                                                      // 73ED
    L73EF:
        if (v6 >= 4) goto L7511;
        goto L7406;
    L73FC:
        v6 = v6 + 1;                                                 // 7401
        goto L73EF;
    L7406:
        v4 = (v6 * 10) + &g_2928;                                    // 7413
        sub_3F89(v4, k_AAC7[v6*2]);                                  // 742A
        goto L73FC;
    }
    if (g_117C != 0) {
        v6 = 0;                                                      // 743C
    L743E:
        if (v6 >= 4) goto L7511;
        goto L7455;
    L744B:
        v6 = v6 + 1;                                                 // 7450
        goto L743E;
    L7455:
        v4 = (v6 * 10) + &g_2928;                                    // 7462
        sub_3F89(v4, k_AAE6[v6*2]);                                  // 7479
        goto L744B;
    }
    if (g_1123 != 0) {
        v6 = 0;                                                      // 748B
    L748D:
        if (v6 >= 4) goto L7511;
        goto L74A4;
    L749A:
        v6 = v6 + 1;                                                 // 749F
        goto L748D;
    L74A4:
        v4 = (v6 * 10) + &g_2928;                                    // 74B1
        sub_3F89(v4, k_AB1C[v6*2]);                                  // 74C8
        goto L749A;
    }
    v6 = 0;                                                      // 74D1
    while (v6 < 4) {
        v4 = (v6 * 10) + &g_2928;                                    // 74F7
        sub_3F89(v4, k_AAA5[v6*2]);                                  // 750E
        v6 = v6 + 1;                                                 // 74E5
    }
L7511:
    return;                                                      // 7513
}

move_axes(arg1)   // 7514
{
    g_112F = 1;                                                  // 7519
    v31 = 0;                                                     // 751F
    v55 = g_2D98;                                                // 7525
    v57 = 2;                                                     // 752A
    v59 = 30;                                                    // 752F
    v9 = 0;                                                      // 7533
    v8 = v9;                                                     // 7539
    v7 = v9;                                                     // 753C
    v6 = v9;                                                     // 753F
    v5 = v9;                                                     // 7542
    v41 = g_11EA;                                                // 7548
    v39 = v41;                                                   // 754B
    v37 = v39;                                                   // 754E
    v35 = v37;                                                   // 7551
    v33 = v35;                                                   // 7554
    if (g_1123 != 0) {
        v39 = 30;                                                    // 7563
    }
    v4 = ((((float)v33)) * g_12E4);                              // 757B
    g_179C = (v4 / mm_per_count_x);                              // 7590
    v33 = (int)*D;                                               // 7596
    v4 = ((((float)v35)) * g_12E4);                              // 75AE
    g_179C = (v4 / mm_per_count_y);                              // 75C3
    v35 = (int)*D;                                               // 75C9
    v4 = ((((float)v37)) * g_12E4);                              // 75E1
    g_179C = (v4 / mm_per_count_z);                              // 75F6
    v37 = (int)*D;                                               // 75FC
    if (arg1 == 1) {
        if (third_axis_type == 1) {
            g_117E = 0;                                                  // 7615
        }
    }
    v27 = g_11EE;                                                // 761B
    v25 = v27;                                                   // 761E
    v23 = v25;                                                   // 7621
    v21 = v23;                                                   // 7624
    v19 = v21;                                                   // 7627
    v29 = (int)xy_range;                                         // 7630
    g_110B = 1;                                                  // 7635
    drive_enable(1);                                             // 7641
    abort_flag = 0;                                              // 7643
    g_2D1C = 0;                                                  // 7648
    v4 = &g_1258;                                                // 764E
    f_from_text(v4, (0 * 10) + &g_2928);                         // 766B
    g_1860 = g_1258;                                             // 7673
    g_1864 = g_1258;                                             // 767E
    g_1868 = g_1258;                                             // 7689
    if (move_x > f_zero) {
        move_x = (move_x + g_1860);                                  // 76AB
    } else {
        move_x = (move_x - g_1860);                                  // 76C1
    }
    if (move_y > f_zero) {
        move_y = (move_y + g_1864);                                  // 76E3
    } else {
        move_y = (move_y - g_1864);                                  // 76F9
    }
    if (move_zr > f_zero) {
        move_zr = (move_zr + g_1258);                                // 771B
    } else {
        move_zr = (move_zr - g_1258);                                // 7731
    }
    if (third_axis_type == 2) {
        move_zr = (move_zr + g_18A8);                                // 774D
    }
    if (arg1 != 1) {
        if (arg1 == 2) goto L7782;
        if (arg1 == 3) goto L77A3;
        goto L77B2;
    }
    v13 = 3;                                                     // 7776
    v15 = 3;                                                     // 777C
    goto L77B2;
L7782:
    v13 = 3;                                                     // 7785
    if (g_117C != 0) {
        v15 = 0;                                                     // 7794
        goto L77B2;
    }
    v15 = 2;                                                     // 779D
    goto L77B2;
L77A3:
    v13 = 2;                                                     // 77A6
    v15 = 2;                                                     // 77AC
L77B2:
    v11 = v13;                                                   // 77B5
L77B8:
    if (v11 >= v15) {
        goto L77D2;
    L77C6:
        v11 = v11 - 1;                                               // 77CC
        goto L77B8;
    L77D2:
        v4 = &g_1258;                                                // 77D5
        f_from_text(v4, (v11 * 10) + &g_2928);                       // 77F2
        g_1860 = g_1258;                                             // 77FA
        g_1864 = g_1258;                                             // 7805
        g_1868 = g_1258;                                             // 7810
        v51 = speed_min;                                             // 7816
        v49 = v51;                                                   // 7818
        v47 = v49;                                                   // 781A
        v45 = v47;                                                   // 781C
        v43 = v45;                                                   // 781E
        if (g_1123 != 0) {
            if (v11 == 2) {
                v51 = g_2D94;                                                // 7838
                v49 = v51;                                                   // 783A
                v47 = v49;                                                   // 783C
                v45 = v47;                                                   // 783E
                v43 = v45;                                                   // 7840
            }
        }
        if (v11 == 3) {
            v39 = v39 / 50;                                              // 7859
        }
        if (v11 == 2) {
            v39 = v39 * 1;                                               // 7872
            v19 = speed_max_x;                                           // 7878
            v21 = speed_max_y;                                           // 787E
        }
        if (v11 == 3) {
            v4 = (g_1258 * mm_per_count_x);                              // 789E
            g_1860 = (v4 / g_12E4);                                      // 78B3
            v4 = (g_1258 * mm_per_count_y);                              // 78C8
            g_1864 = (v4 / g_12E4);                                      // 78DD
            v4 = (g_1258 * mm_per_count_z);                              // 78F2
            g_1868 = (v4 / g_12E4);                                      // 7907
        }
        if (axes_type != 4) {
            if (third_axis_type != 2) goto L793B;
        }
        v4 = &g_1868;                                                // 7921
        f_from_text(v4, k_AAFF[v11*2]);                              // 7939
    L793B:
        if (axes_type == 4) {
            v4 = (g_1868 / g_1804);                                      // 7958
            g_1868 = (v4 / g_1804);                                      // 796D
        }
        if (third_axis_type == 3) {
            v4 = &g_1904;                                                // 797C
            f_from_text(v4, k_AAFF[v11*2]);                              // 7994
        }
        if (g_110E != 0) {
            v4 = (g_1904 / g_1804);                                      // 79B1
            g_190C = (v4 / g_1804);                                      // 79C6
        }
        v53 = g_11F8;                                                // 79CC
        xy_speed_range((char)v11);                                   // 79D8
    L79E0:
        v31 = v31 + 1;                                               // 79E6
        g_18E8 = pos_x;                                              // 79F1
        g_18EC = pos_y;                                              // 79FC
        g_18F0 = pos_zr;                                             // 7A07
        g_18F4 = g_128C;                                             // 7A12
        g_18F8 = g_1298;                                             // 7A1D
        counts_to_position();                                        // 7A23
        g_17D0 = (move_x - pos_x);                                   // 7A33
        v5 = 1;                                                      // 7A38
        if (g_11A0 != 0) {
            v5 = -v5;                                                    // 7A48
        }
        if (g_17D0 < f_zero) {
            g_17D0 = (-g_17D0);                                          // 7A65
            v5 = -v5;                                                    // 7A6C
        }
        if (g_17D0 > g_1878) {
            g_17D0 = g_1878;                                             // 7A86
        }
        if (g_17D0 > g_1860) {
            if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
                if (v5 > 0) {
                    v5 = 0;                                                      // 7AB3
                    goto L7AD7;
                }
            }
            if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
                if (v5 < 0) {
                    v5 = 0;                                                      // 7AD4
                }
            }
        L7AD7:
            v17 = (int)((g_17D0 * (((float)v33))));                      // 7AE8
            if (v11 == 2) {
                v17 = v17 * 10;                                              // 7B01
            }
            if (v11 == 3) {
                if (pos_x == g_18E8) {
                    v19 = g_11EE;                                                // 7B21
                }
            }
            if (v17 < v43) {
                v17 = v43;                                                   // 7B32
            }
            if (v17 > speed_max_x) {
                v17 = speed_max_x;                                           // 7B43
            }
            if (v17 > v19) {
                v17 = v19;                                                   // 7B54
                v19 = v19 + g_11EC;                                          // 7B5D
            }
            if (v5 == 0) {
                DAC_X = 0;                                                   // 7B6B
                goto L7BB0;
            }
            if (v5 > 0) {
                control_copy = control_copy | 1;                             // 7B83
            } else {
                control_copy = control_copy & (-2);                          // 7B92
            }
            CONTROL = control_copy;                                      // 7B98
            DAC_X = (char)v17;                                           // 7BA0
        } else {
            DAC_X = 0;                                                   // 7BA8
            v5 = 0;                                                      // 7BAD
        }
    L7BB0:
        g_17D4 = (move_y - pos_y);                                   // 7BC0
        v6 = 1;                                                      // 7BC5
        if (g_11A1 != 0) {
            v6 = -v6;                                                    // 7BD5
        }
        if (g_17D4 < f_zero) {
            g_17D4 = (-g_17D4);                                          // 7BF2
            v6 = -v6;                                                    // 7BF9
        }
        if (g_17D4 > g_1878) {
            g_17D4 = g_1878;                                             // 7C13
        }
        if (g_17D4 > g_1864) {
            if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
                if (v6 == 1) {
                    v6 = 0;                                                      // 7C40
                    goto L7C64;
                }
            }
            if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
                if (v6 == -1) {
                    v6 = 0;                                                      // 7C61
                }
            }
        L7C64:
            v17 = (int)((g_17D4 * (((float)v35))));                      // 7C75
            if (v11 == 2) {
                v17 = v17 * 10;                                              // 7C8E
            }
            if (v11 == 3) {
                if (pos_y == g_18EC) {
                    v21 = g_11EE;                                                // 7CAE
                }
            }
            if (v17 < v45) {
                v17 = v45;                                                   // 7CBD
            }
            if (v17 > speed_max_y) {
                v17 = speed_max_y;                                           // 7CCE
            }
            if (v17 > v21) {
                v17 = v21;                                                   // 7CDF
                v21 = v21 + g_1202;                                          // 7CE8
            }
            if (v6 == 0) {
                DAC_Y = 0;                                                   // 7CF6
                goto L7D3B;
            }
            if (v6 > 0) {
                control_copy = control_copy | 2;                             // 7D0E
            } else {
                control_copy = control_copy & (-3);                          // 7D1D
            }
            CONTROL = control_copy;                                      // 7D23
            DAC_Y = (char)v17;                                           // 7D2B
        } else {
            DAC_Y = 0;                                                   // 7D33
            v6 = 0;                                                      // 7D38
        }
    L7D3B:
        if ((third_axis_type & 1) != 0) {
            if (g_1191 != 0) goto L7D79;
        }
        if (third_axis_type == 2) {
            if (g_1192 != 0) goto L7D79;
        }
        if (axes_type != 4) goto L807E;
        if (g_1193 == 0) goto L807E;
    L7D79:
        g_17D8 = (move_zr - pos_zr);                                 // 7D89
        v7 = 1;                                                      // 7D8E
        if ((third_axis_type & 1) != 0) {
            if (g_11A2 != 0) {
                v7 = -v7;                                                    // 7DAD
            }
        }
        if (third_axis_type == 2) {
            if (g_11A3 != 0) {
                v7 = -v7;                                                    // 7DC6
            }
        }
        if (axes_type == 4) {
            if (g_11A4 != 0) {
                v7 = -v7;                                                    // 7DE1
            }
        }
        if (g_17D8 < f_zero) {
            g_17D8 = (-g_17D8);                                          // 7DFE
            v7 = -v7;                                                    // 7E05
        }
        if (third_axis_type == 2) {
            if (g_17D8 > g_18C0) {
                v7 = -v7;                                                    // 7E24
                g_17D8 = (g_1888 - g_17D8);                                  // 7E37
            }
            if (g_17D8 > g_2E0B) {
                g_17D8 = g_2E0B;                                             // 7E51
            }
        }
        if (g_17D8 > g_1868) {
            if (v11 == 3) {
                if (pos_zr == g_18F0) {
                    v23 = g_11EE;                                                // 7E80
                }
            }
            if (axes_type == 4) {
                if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
                    if (v7 == 1) {
                        v7 = 0;                                                      // 7EA9
                        goto L7ECD;
                    }
                }
                if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
                    if (v7 == -1) {
                        v7 = 0;                                                      // 7ECA
                    }
                }
            L7ECD:
                v17 = (int)((g_17D8 * (((float)v41))));                      // 7EDE
                if (v11 == 2) {
                    v17 = v17 * 10;                                              // 7EF7
                }
                v4 = v17 / 20;                                               // 7F05
                v17 = (int)(((((float)v4)) * g_18C8));                       // 7F19
                if (v17 <= g_11F8) goto L8003;
                v17 = g_11F8;                                                // 7F27
            } else {
                if ((third_axis_type & 1) != 0) {
                    if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
                        if (v7 == 1) {
                            v7 = 0;                                                      // 7F57
                            goto L7F7B;
                        }
                    }
                    if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
                        if (v7 == -1) {
                            v7 = 0;                                                      // 7F78
                        }
                    }
                L7F7B:
                    v17 = (int)((g_17D8 * (((float)v37))));                      // 7F8C
                    if (v11 == 2) {
                        v17 = v17 * 20;                                              // 7FA5
                    }
                    if (v17 <= speed_max_z) goto L8003;
                    v17 = speed_max_z;                                           // 7FB6
                } else {
                    if (third_axis_type == 2) {
                        v17 = (int)((g_17D8 * (((float)v39))));                      // 7FD6
                        if (v11 == 2) {
                            v17 = v17 * 20;                                              // 7FEF
                        }
                        if (v17 > speed_max_r) {
                            v17 = speed_max_r;                                           // 8000
                        }
                    }
                }
            }
        L8003:
            if (v17 < 2) {
                v17 = 2;                                                     // 8011
            }
            if (v17 > v23) {
                v17 = v23;                                                   // 8022
                v23 = v23 + g_11F4;                                          // 802B
            }
            if (v7 == 0) {
                DAC_ZR = 0;                                                  // 8039
                goto L807E;
            }
            if (v7 > 0) {
                control_copy = control_copy | 4;                             // 8051
            } else {
                control_copy = control_copy & (-5);                          // 8060
            }
            CONTROL = control_copy;                                      // 8066
            DAC_ZR = (char)v17;                                          // 806E
        } else {
            DAC_ZR = 0;                                                  // 8076
            v7 = 0;                                                      // 807B
        }
    L807E:
        if (third_axis_type == 3) {
            if (g_1192 != 0) {
                g_1900 = (g_17C8 - g_128C);                                  // 80A0
                v8 = 1;                                                      // 80A5
                if (g_11A3 != 0) {
                    v8 = -v8;                                                    // 80B5
                }
                if (g_1900 < f_zero) {
                    g_1900 = (-g_1900);                                          // 80D2
                    v8 = -v8;                                                    // 80D9
                }
                if (g_1900 > g_18C0) {
                    v8 = -v8;                                                    // 80EF
                    g_1900 = (g_1888 - g_1900);                                  // 8102
                }
                if (g_1900 > g_1878) {
                    g_1900 = g_1878;                                             // 811C
                }
                if (g_1900 > g_1904) {
                    v17 = (int)((g_1900 * (((float)v39))));                      // 813F
                    if (v11 == 2) {
                        v17 = v17 * 30;                                              // 8158
                    }
                    v4 = v17 / 20;                                               // 8166
                    v17 = (int)(((((float)v4)) * g_18CC));                       // 817A
                    if (v11 == 3) {
                        if (!g_1123 != 0) {
                            if (g_128C == g_18F4) {
                                v25 = g_11EE;
                            }
                        }
                    }
                    if (g_1123 != 0) {
                        if (g_128C == g_18F4) {
                            v49 = v49 + 1;                                               // 81C6
                        }
                    }
                    if (v17 < v49) {
                        v17 = v49;                                                   // 81D4
                    }
                    if (v17 > speed_max_r) {
                        v17 = speed_max_r;                                           // 81E5
                    }
                    if (v17 > v25) {
                        v17 = v25;                                                   // 81F6
                        v25 = v25 + g_11FE;                                          // 81FF
                    }
                    if (g_110E != 0) {
                        if (!g_117C != 0) {
                            if (v8 == 0) {
                                g_0E18 = 0;
                                goto L835A;
                            }
                            if (v8 > 0) {
                                g_1105 = g_1105 | 4;
                            } else {
                                g_1105 = g_1105 & (-5);
                            }
                            g_0E1E = g_1105;                                             // 824F
                            if (g_1123 != 0) {
                                if (xy_range == 2) {
                                    g_0E18 = (char)v55;
                                    delay(v49);
                                    v17 = v57;
                                }
                            }
                            g_0E18 = (char)v17;                                          // 827E
                            goto L835A;
                        }
                    }
                    if (g_117C != 0) {
                        if (v8 > 0) {
                            g_1105 = g_1105 | 4;                                         // 829F
                        } else {
                            g_1105 = g_1105 | 8;                                         // 82AE
                        }
                        g_0E1E = g_1105;                                             // 82B4
                        goto L835A;
                    }
                    if (v8 == 0) {
                        g_0E09 = 0;                                                  // 82C5
                        goto L835A;
                    }
                    if (v8 > 0) {
                        control_copy = control_copy | 8;                             // 82DD
                    } else {
                        control_copy = control_copy & (-9);                          // 82EC
                    }
                    CONTROL = control_copy;                                      // 82F2
                    if (g_1123 != 0) {
                        if (xy_range == 2) {
                            g_0E09 = (char)v55;                                          // 830B
                            delay(v49);                                                  // 8317
                            v17 = v57;                                                   // 8319
                        }
                    }
                    g_0E09 = (char)v17;                                          // 8321
                } else {
                    v8 = 0;                                                      // 8329
                    if (g_110E != 0) {
                        g_0E18 = 0;                                                  // 8337
                    } else {
                        g_0E09 = 0;                                                  // 833F
                    }
                    if (g_117C != 0) {
                        g_1105 = g_1105 & (-13);                                     // 8354
                        g_0E1E = g_1105 & (-13);                                     // 8357
                    }
                }
            }
        }
    L835A:
        if (third_axis_type != 0) {
            if (g_110E != 0) {
                if (g_1193 != 0) {
                    g_1908 = (g_17CC - g_1298);                                  // 8385
                    v9 = 1;                                                      // 838A
                    if (g_11A4 != 0) {
                        v9 = -v9;                                                    // 839A
                    }
                    if (g_1908 < f_zero) {
                        g_1908 = (-g_1908);                                          // 83B7
                        v9 = -v9;                                                    // 83BE
                    }
                    if (g_1908 > g_1878) {
                        g_1908 = g_1878;                                             // 83D8
                    }
                    if (g_1908 > g_190C) {
                        if ((g_0E10 & mask_sw_z_pos) != 0) {
                            if (v9 == 1) {
                                v9 = 0;
                                goto L8429;
                            }
                        }
                        if ((g_0E10 & mask_sw_z_neg) != 0) {
                            if (v9 == -1) {
                                v9 = 0;
                            }
                        }
                    L8429:
                        if (g_11A4 != 0) {
                            if (v9 < 0) {
                                if (g_1298 > g_2D0A) {
                                    v9 = 0;
                                }
                            }
                            if (v9 <= 0) goto L84A9;
                            if (g_1298 >= g_2CF2) goto L84A9;
                            v9 = 0;                                                      // 8469
                        } else {
                            if (v9 > 0) {
                                if (g_1298 > g_2D0A) {
                                    v9 = 0;
                                }
                            }
                            if (v9 < 0) {
                                if (g_1298 < g_2CF2) {
                                    v9 = 0;
                                }
                            }
                        }
                    L84A9:
                        if (g_2DAA != 0) {
                            if ((LIMIT_SWITCHES & (-128)) != 0) {
                                v9 = 0;
                            }
                        }
                        v17 = (int)((g_1908 * (((float)v41))));                      // 84D7
                        if (v11 == 2) {
                            v17 = v17 * 30;                                              // 84F0
                        }
                        v4 = v17 / 20;                                               // 84FE
                        v17 = (int)(((((float)v4)) * g_18C8));                       // 8512
                        if (v11 == 3) {
                            if (!g_1123 != 0) {
                                if (g_1298 == g_18F8) {
                                    v27 = g_11EE;
                                }
                            }
                        }
                        if (g_1123 != 0) {
                            if (g_1298 == g_18F8) {
                                v51 = v51 + 1;
                            }
                        }
                        if (v17 < v51) {
                            v17 = v51;                                                   // 856C
                        }
                        if (v17 > v53) {
                            v17 = v53;                                                   // 857B
                        }
                        if (v11 == 3) {
                            if (v17 > v27) {
                                v17 = v27;
                                v27 = v27 + g_11FC;
                            }
                        }
                        if (v9 == 0) {
                            g_0E09 = 0;                                                  // 85AE
                            goto L861A;
                        }
                        if (v9 > 0) {
                            control_copy = control_copy | 8;                             // 85C6
                        } else {
                            control_copy = control_copy & (-9);                          // 85D5
                        }
                        CONTROL = control_copy;                                      // 85DB
                        if (g_1123 != 0) {
                            if (xy_range == 2) {
                                g_0E09 = (char)v55;
                                delay(v51);
                                v17 = v57;
                            }
                        }
                        g_0E09 = (char)v17;                                          // 860A
                    } else {
                        g_0E09 = 0;                                                  // 8612
                        v9 = 0;                                                      // 8617
                    }
                }
            }
        }
    L861A:
        show_position();                                             // 861D
        get_key_or_serial();                                         // 8620
        if (((int)command) != '.') {
            if (((int)command) == 'H') goto L86C8;
            if (((int)command) == 'c') goto L86CE;
            if (((int)command) == 'j') goto L86D4;
            if (((int)command) == '?') goto L86DA;
            if (((int)command) == 'a') goto L86E3;
            if (((int)command) == 'b') goto L86E9;
            if (((int)command) == 'h') goto L86EF;
            if (((int)command) == 'i') goto L86F5;
            if (((int)command) == 'M') goto L86FB;
            if (((int)command) == 'g') goto L8701;
            if (((int)command) == 'k') goto L8701;
            if (((int)command) == 'G') goto L8701;
            if (((int)command) == '9') goto L8701;
            if (((int)command) == 'A') goto L8701;
            goto L873B;
        }
        if (axes_type < 5) goto L873B;
        g_117E = g_117E + 1;                                         // 865E
        if (axes_type <= 8) {
            if (g_117E == 3) {
                g_117E = 0;                                                  // 8677
            }
        }
        if (axes_type == 5) {
            if (g_117E == 2) {
                g_117E = 0;                                                  // 8690
            }
        }
        if (axes_type == 6) {
            if (g_117E == 1) {
                g_117E = 2;                                                  // 86A9
            }
        }
        if (axes_type != 7) goto L873B;
        if (g_117E != 0) goto L873B;
        g_117E = 1;                                                  // 86C2
        goto L873B;
    L86C8:
        cmd_H_status_xy();                                           // 86CB
        goto L873B;
    L86CE:
        cmd_c_status_z();                                            // 86D1
        goto L873B;
    L86D4:
        cmd_j_status_r();                                            // 86D7
        goto L873B;
    L86DA:
        cmd_query_xy();                                              // 86DD
        read_encoders();                                             // 86E0
        goto L873B;
    L86E3:
        cmd_a_query_xyz();                                           // 86E6
        goto L873B;
    L86E9:
        cmd_b_query_z();                                             // 86EC
        goto L873B;
    L86EF:
        cmd_h_query_xyr();                                           // 86F2
        goto L873B;
    L86F5:
        cmd_i_query_r();                                             // 86F8
        goto L873B;
    L86FB:
        cmd_M_magnification();                                       // 86FE
        goto L873B;
    L8701:
        v5 = 0;                                                      // 8703
        v6 = 0;                                                      // 8708
        v7 = 0;                                                      // 870D
        v8 = 0;                                                      // 8712
        v9 = 0;                                                      // 8717
        DAC_X = 0;                                                   // 871C
        DAC_Y = 0;                                                   // 8721
        DAC_ZR = 0;                                                  // 8726
        g_0E09 = 0;                                                  // 872B
        g_0E18 = 0;                                                  // 8730
        abort_flag = 1;                                              // 8735
    L873B:
        dir_x = v5;                                                  // 873E
        dir_y = v6;                                                  // 8744
        dir_zr = v7;                                                 // 874A
        if (v5 != 0) goto L79E0;
        if (v6 != 0) goto L79E0;
        if (v7 != 0) goto L79E0;
        if (v8 != 0) goto L79E0;
        if (v9 != 0) goto L79E0;
        if (abort_flag == 0) goto L77C6;
    }
    g_110B = 0;                                                  // 8791
    if (g_117C != 0) {
        drive_enable(0);                                             // 87A4
    }
    xy_speed_range((char)v29);                                   // 87B2
    if (g_2E79 == 1) {
        control_copy = control_copy | 8;                             // 87C6
    } else {
        control_copy = control_copy & (-9);                          // 87D5
    }
    CONTROL = control_copy;                                      // 87DB
    g_112F = 0;                                                  // 87E0
    return;                                                      // 87E6
}

restore_position()   // 87E7
{
    offset_x = (-pos_x);                                         // 87F4
    offset_y = (-pos_y);                                         // 8802
    offset_zr = (-pos_zr);                                       // 8810
    g_1848 = (-g_128C);                                          // 881E
    g_184C = (-g_1298);                                          // 882C
    g_112E = 0;                                                  // 8831
    return;                                                      // 8836
}

init_constants()   // 8837
{
    v4 = (g_179C * g_17A0);                                      // 884B
    float_value = (v4 + g_179C);                                 // 8860
    v4 = &f_zero;                                                // 8866
    f_from_text(v4, "0");                                        // 8876
    v4 = &g_1800;                                                // 8879
    f_from_text(v4, "1");                                        // 8889
    v4 = &g_1804;                                                // 888C
    f_from_text(v4, "2");                                        // 889C
    if (g_1199 != 0) {
        v4 = &g_122C;                                                // 88A8
        f_from_text(v4, "-999");                                     // 88B8
        v4 = &g_1234;                                                // 88BB
        f_from_text(v4, "-999");                                     // 88CB
    } else {
        v4 = &g_122C;                                                // 88D1
        f_from_text(v4, "-99");                                      // 88E1
        v4 = &g_1234;                                                // 88E4
        f_from_text(v4, "-99");                                      // 88F2
    }
    v4 = &g_1230;                                                // 88F7
    f_from_text(v4, "999.0");                                    // 8907
    v4 = &g_1238;                                                // 890A
    f_from_text(v4, "999.0");                                    // 891A
    v4 = &g_123C;                                                // 891D
    f_from_text(v4, "-99");                                      // 892D
    v4 = &g_1240;                                                // 8930
    f_from_text(v4, "999.0");                                    // 8940
    v4 = &g_1244;                                                // 8943
    f_from_text(v4, "0");                                        // 8953
    v4 = &g_1248;                                                // 8956
    f_from_text(v4, "999.0");                                    // 8966
    v4 = &g_124C;                                                // 8969
    f_from_text(v4, "-10");                                      // 8979
    v4 = &g_1250;                                                // 897C
    f_from_text(v4, "999.0");                                    // 898C
    v4 = &g_1258;                                                // 898F
    f_from_text(v4, "0.0011");                                   // 899F
    v4 = &g_1868;                                                // 89A2
    f_from_text(v4, "0.01");                                     // 89B2
    if (third_axis_type == 2) {
        v4 = &g_1868;                                                // 89BE
        f_from_text(v4, "0.1");                                      // 89CC
    }
    v4 = &g_1798;                                                // 89D1
    f_from_text(v4, "1000000");                                  // 89E1
    v4 = &g_18A4;                                                // 89E4
    f_from_text(v4, "1000");                                     // 89F4
    v4 = &g_1874;                                                // 89F7
    f_from_text(v4, "0.00005");                                  // 8A07
    v4 = &g_2D9A;                                                // 8A0A
    f_from_text(v4, "0.04");                                     // 8A1A
    v4 = &g_18A8;                                                // 8A1D
    f_from_text(v4, "0.04");                                     // 8A2D
    v4 = &g_1878;                                                // 8A30
    f_from_text(v4, "10.0");                                     // 8A40
    v4 = &g_187C;                                                // 8A43
    f_from_text(v4, "16");                                       // 8A53
    v4 = &g_18A0;                                                // 8A56
    f_from_text(v4, "40");                                       // 8A66
    v4 = &g_2D9E;                                                // 8A69
    f_from_text(v4, "25");                                       // 8A79
    v4 = &g_2DA2;                                                // 8A7C
    f_from_text(v4, "45");                                       // 8A8C
    v4 = &g_2DA6;                                                // 8A8F
    f_from_text(v4, "120");                                      // 8A9F
    v4 = &g_1880;                                                // 8AA2
    f_from_text(v4, "0.0625");                                   // 8AB2
    v4 = &g_18B8;                                                // 8AB5
    f_from_text(v4, "99");                                       // 8AC5
    v4 = &g_2DC5;                                                // 8AC8
    f_from_text(v4, "999");                                      // 8AD8
    v4 = &g_2E0B;                                                // 8ADB
    f_from_text(v4, "100");                                      // 8AEB
    v4 = &g_2E0F;                                                // 8AEE
    f_from_text(v4, "10000");                                    // 8AFE
    g_2E27 = (g_2E0F * g_1878);                                  // 8B0E
    v4 = &g_2E1B;                                                // 8B14
    f_from_text(v4, "500");                                      // 8B24
    v4 = &g_2E1F;                                                // 8B27
    f_from_text(v4, "5000");                                     // 8B37
    v4 = &g_2E23;                                                // 8B3A
    f_from_text(v4, "50000");                                    // 8B4A
    v4 = &g_2E13;                                                // 8B4D
    f_from_text(v4, "32767");                                    // 8B5D
    v4 = &g_1884;                                                // 8B60
    f_from_text(v4, "256");                                      // 8B70
    v4 = &g_18BC;                                                // 8B73
    f_from_text(v4, "360");                                      // 8B83
    v4 = &g_1888;                                                // 8B86
    f_from_text(v4, "360");                                      // 8B96
    v4 = &g_188C;                                                // 8B99
    f_from_text(v4, "4096");                                     // 8BA9
    v4 = &g_1890;                                                // 8BAC
    f_from_text(v4, "0.05");                                     // 8BBC
    v4 = &g_1894;                                                // 8BBF
    f_from_text(v4, "0.0005");                                   // 8BCF
    v4 = &g_1898;                                                // 8BD2
    f_from_text(v4, "-0.0005");                                  // 8BE2
    v4 = &g_12E4;                                                // 8BE5
    f_from_text(v4, "0.00025");                                  // 8BF5
    v4 = &g_18C0;                                                // 8BF8
    f_from_text(v4, "180");                                      // 8C08
    v4 = &g_189C;                                                // 8C0B
    f_from_text(v4, "32768");                                    // 8C1B
    v4 = &g_18AC;                                                // 8C1E
    f_from_text(v4, "1.5");                                      // 8C2E
    v4 = &g_2E6B;                                                // 8C31
    f_from_text(v4, "0.2");                                      // 8C41
    v4 = &g_2E6F;                                                // 8C44
    f_from_text(v4, "0.02");                                     // 8C54
    v4 = &g_1808;                                                // 8C57
    f_from_text(v4, "2000");                                     // 8C67
    v4 = &g_12BC;                                                // 8C6A
    f_from_text(v4, "0.18");                                     // 8C7A
    v4 = &g_2E7B;                                                // 8C7D
    f_from_text(v4, "10.0002");                                  // 8C8D
    v4 = &g_2E7F;                                                // 8C90
    f_from_text(v4, "9.9998");                                   // 8CA0
    v4 = &g_2E83;                                                // 8CA3
    f_from_text(v4, "0.45");                                     // 8CB3
    v4 = &g_2E87;                                                // 8CB6
    f_from_text(v4, "0.1");                                      // 8CC6
    v4 = &g_2E8B;                                                // 8CC9
    f_from_text(v4, "460");                                      // 8CD9
    v4 = &g_2E8F;                                                // 8CDC
    return f_from_text(v4, "2100");                              // 8CEE
}

unused_exchange_position()   // 8CEF
{
    encoder_clear();                                             // 8CF5
    restore_position();                                          // 8CF8
    lcd_clear();                                                 // 8CFB
    lcd_line1("  Move to sample");                               // 8D05
    lcd_line2("EXCHANGE position ?");                            // 8D0D
L8D15:
    get_key_or_serial();                                         // 8D18
    if (g_2DAA != 0) {
        if ((LIMIT_SWITCHES & (-128)) != 0) {
            lcd_line1("  STAGELOCK ON  ");                               // 8D3A
        } else {
            lcd_line1("  Move to sample");                               // 8D45
        }
    }
    delay(500);                                                  // 8D51
    if (command == 0) goto L8D15;
    if (g_2DAA != 0) {
        if ((LIMIT_SWITCHES & (-128)) != 0) goto L8EED;
    }
    sub_6CCE();                                                  // 8D7E
    if (command == 13) {
        move_x = pos_x;                                              // 8D8F
        move_y = pos_y;                                              // 8D9A
        if (third_axis_type == 2) {
            move_zr = g_128C;                                            // 8DAE
        } else {
            move_zr = g_191C;                                            // 8DBC
        }
        if (axes_type == 4) {
            move_zr = g_1924;                                            // 8DD2
        }
        g_17C8 = g_128C;                                             // 8DDD
        g_17CC = g_1924;                                             // 8DE8
        v6 = 3;                                                      // 8DEE
        while (v6 <= 5) {
            v4 = g_118E[v6];                                             // 8E0F
            v18[v6*2] = (int)v4;                                         // 8E22
            *(v6 + &g_118E) = 1;                                         // 8E2F
            v6 = v6 + 1;                                                 // 8E02
        }
        move_axes(2);                                                // 8E42
        move_x = g_1914;                                             // 8E4A
        move_y = g_1918;                                             // 8E55
        if (third_axis_type == 2) {
            move_zr = g_1920;                                            // 8E69
        } else {
            if (axes_type == 4) {
                move_zr = g_1924;                                            // 8E82
            } else {
                move_zr = g_191C;                                            // 8E90
            }
        }
        g_17C8 = g_1920;                                             // 8E9B
        g_17CC = g_1924;                                             // 8EA6
        move_axes(2);                                                // 8EB5
        v6 = 3;                                                      // 8EB8
        while (v6 <= 5) {
            v4 = &v18[v6*2];                                             // 8ED9
            *(v6 + &g_118E) = (char)v4;                                  // 8EE6
            v6 = v6 + 1;                                                 // 8ECC
        }
    }
L8EED:
    return sub_6CCE();                                           // 8EF3
}

sub_8EF4()   // 8EF4
{
    v6 = 0;                                                      // 8EF9
    while (v6 <= 11) {
        v4 = ((v6*2)*2) + &g_2E2B;                                   // 8F1B
        f_from_text(v4, k_AD15[v6*2]);                               // 8F32
        v6 = v6 + 1;                                                 // 8F0D
    }
    return;                                                      // 8F37
}

sub_8F38()   // 8F38
{
    sub_95D1();                                                  // 8F3D
    lcd_text_at(1, &g_1132);                                     // 8F4C
    if (g_2E07 > g_2E13) {
        v12 = (int)g_2E13;                                           // 8F61
    } else {
        v12 = (int)g_2E07;                                           // 8F6C
    }
    v10 = 0;                                                     // 8F71
L8F73:
    if (v10 < 11) {
        goto L8F8A;
    L8F80:
        v10 = v10 + 1;                                               // 8F85
        goto L8F73;
    L8F8A:
        v8 = k_ACC7[v10*2];                                          // 8F94
        if (v12 >= v8) goto L8F80;
    }
    g_2E63 = ((float)(k_ACC7[v10*2]));                           // 8FB7
    g_2E67 = ((float)(k_ACC7[(v10 - 1)*2]));                     // 8FCF
    g_2E5B = *(((v10*2)*2) + &g_2E2B);                           // 8FE0
    g_2E5F = *((((v10 - 1)*2)*2) + &g_2E2B);                     // 8FF4
    if (v12 < 100) {
        g_2E73 = g_2E5B;                                             // 9009
    } else {
        if (v12 > 30000) {
            g_2E73 = g_2E57;                                             // 9021
        } else {
            v8 = (g_2E5B - g_2E5F);                                      // 9039
            v8 = (v8 * ((g_2E07 - g_2E63)));                             // 9058
            g_2E73 = (g_2E5B - ((v8 / ((g_2E67 - g_2E63)))));            // 907D
        }
    }
    f_to_text(4, 2);                                             // 908F
    v8 = &g_2E73;                                                // 9092
    sub_3197(v8, &g_1132);                                       // 90A2
    lcd_text_at(9, &g_1132);                                     // 90B1
    if (g_2E73 >= g_2E6B) {
        v16 = 3;                                                     // 90C3
        float_value = (g_2E73 * g_2E0B);                             // 90D5
    } else {
        if (g_2E73 >= g_2E6F) {
            v16 = 2;                                                     // 90ED
            float_value = (g_2E73 * g_18A4);                             // 90FF
        } else {
            v16 = 1;                                                     // 9108
            float_value = (g_2E73 * g_2E0F);                             // 911A
        }
    }
    v14 = (int)float_value;                                      // 9123
    if (xy_range == 1) {
        v8 = v14 * 5;                                                // 9138
        g_2DFF = v8 / 10;                                            // 9144
    } else {
        if (xy_range == 2) {
            v8 = v14 * 7;                                                // 915D
            g_2DFF = v8 / 10;                                            // 9169
        } else {
            g_2DFF = v14;                                                // 9171
        }
    }
    if (g_2DFF <= 20) {
        g_2DFF = g_2DFF * 10;                                        // 918A
        v16 = v16 - 1;                                               // 9192
    }
    g_2DF1 = v16;                                                // 9196
    if (g_2E07 != k_AD2D) {
        v8 = control_copy & (-97);                                   // 91B1
        v7 = k_AA17[g_2DF1];                                         // 91BC
        control_copy = v8 + v7;                                      // 91C2
        CONTROL = v8 + v7;                                           // 91C5
    }
    g_11A8 = g_2DFF;                                             // 91CB
    sub_3EFD(13);                                                // 91D8
    g_11A8 = v16;                                                // 91DA
    return sub_3E8D(20);                                         // 91EA
}

automag_speed()   // 91EB
{
    sub_95D1();                                                  // 91F0
    lcd_text_at(1, &g_1132);                                     // 91FF
    if (g_2E07 > g_2E13) {
        v12 = (int)g_2E13;                                           // 9214
    } else {
        v12 = (int)g_2E07;                                           // 921F
    }
    v10 = 0;                                                     // 9224
L9226:
    if (v10 < 11) {
        goto L923D;
    L9233:
        v10 = v10 + 1;                                               // 9238
        goto L9226;
    L923D:
        v8 = k_ACC7[v10*2];                                          // 9247
        if (v12 >= v8) goto L9233;
    }
    g_2E63 = ((float)(k_ACC7[v10*2]));                           // 926A
    g_2E67 = ((float)(k_ACC7[(v10 - 1)*2]));                     // 9282
    g_2E5B = *(((v10*2)*2) + &g_2E2B);                           // 9293
    g_2E5F = *((((v10 - 1)*2)*2) + &g_2E2B);                     // 92A7
    if (v12 < 100) {
        g_2E73 = g_2E5B;                                             // 92BC
    } else {
        if (v12 > 30000) {
            g_2E73 = g_2E57;                                             // 92D4
        } else {
            v8 = (g_2E5B - g_2E5F);                                      // 92EC
            v8 = (v8 * ((g_2E07 - g_2E63)));                             // 930B
            g_2E73 = (g_2E5B - ((v8 / ((g_2E67 - g_2E63)))));            // 9330
        }
    }
    f_to_text(4, 2);                                             // 9342
    v8 = &g_2E73;                                                // 9345
    sub_3197(v8, &g_1132);                                       // 9355
    lcd_text_at(9, &g_1132);                                     // 9364
    if (g_2E73 >= g_2E83) {
        v16 = 3;                                                     // 9376
        float_value = (g_2E73 * g_2E0B);                             // 9388
    } else {
        if (g_2E73 >= g_2E87) {
            v16 = 2;                                                     // 93A0
            float_value = (g_2E73 * g_2E8B);                             // 93B2
        } else {
            if (g_2E73 >= g_2E6F) {
                v16 = 1;                                                     // 93CA
                float_value = (g_2E73 * g_2E8F);                             // 93DC
            } else {
                v16 = 0;                                                     // 93E5
                float_value = (g_2E73 * g_2E0F);                             // 93F7
            }
        }
    }
    v14 = (int)float_value;                                      // 9400
    if (xy_range == 1) {
        v8 = v14 * 5;                                                // 9415
        g_2DFF = v8 / 10;                                            // 9421
    } else {
        if (xy_range == 2) {
            v8 = v14 * 7;                                                // 943A
            g_2DFF = v8 / 10;                                            // 9446
        } else {
            g_2DFF = v14;                                                // 944E
        }
    }
    if (g_2DFF <= 45) {
        if (v16 > 0) {
            v8 = g_2DFF * 46;                                            // 9471
            g_2DFF = v8 / 10;                                            // 947D
            v16 = v16 - 1;                                               // 9485
        }
    }
    g_2DF1 = v16;                                                // 9489
    if (g_2E07 != k_AD31) {
        v8 = control_copy & (-97);                                   // 94A4
        v7 = k_AA17[g_2DF1];                                         // 94AF
        control_copy = v8 + v7;                                      // 94B5
        CONTROL = v8 + v7;                                           // 94B8
    }
    g_11A8 = g_2DFF;                                             // 94BE
    sub_3EFD(13);                                                // 94CB
    g_11A8 = v16;                                                // 94CD
    return sub_3E8D(20);                                         // 94DD
}

read_magnification()   // 94DE
{
    automag_on = 1;                                              // 94E2
    v6 = (int)MAG_CODE;                                          // 94EB
    v6 = v6 & 255;                                               // 94F8
    if (v6 <=u 135) {
        v8 = v6 & 31;                                                // 950D
        v10 = v6 & 224;                                              // 951A
        v6 = k_AD35[v8*2];                                           // 9526
        g_2E07 = ((float)v6);                                        // 9530
        if (v10 != 0) {
            if (v10 == 32) goto L956E;
            if (v10 == 64) goto L9584;
            if (v10 == 96) goto L959A;
            if (v10 == 128) goto L95B0;
            goto L95CE;
        }
        g_2E07 = g_2E07;                                             // 9568
        goto L95CE;
    L956E:
        g_2E07 = (g_2E07 * g_1878);                                  // 957E
        goto L95CE;
    L9584:
        g_2E07 = (g_2E07 * g_2E0B);                                  // 9594
        goto L95CE;
    L959A:
        g_2E07 = (g_2E07 * g_18A4);                                  // 95AA
        goto L95CE;
    L95B0:
        g_2E07 = (g_2E07 * g_2E0F);                                  // 95C0
    } else {
        automag_on = 0;                                              // 95CB
    }
L95CE:
    return;                                                      // 95D0
}

sub_95D1()   // 95D1
{
    f_to_text(5, 0);                                             // 95E2
    if (g_2E07 >= g_2E27) {
        float_value = (g_2E07 / g_1878);                             // 9601
        v4 = &float_value;                                           // 9607
        sub_3197(v4, &g_1132);                                       // 9617
        g_1137 = 48;                                                 // 961E
        g_1138 = 0;                                                  // 9629
    } else {
        v4 = &g_2E07;                                                // 9633
        sub_3197(v4, 4402 + 1);                                      // 9646
        g_1132 = 32;                                                 // 964D
    }
    return;                                                      // 9653
}

cmd_M_magnification()   // 9654
{
    read_magnification();                                        // 9659
    if (automag_on != 0) {
        sub_95D1();                                                  // 9665
        pad_text(&g_1132);                                           // 966F
    } else {
        pad_text("No mag");                                          // 967A
    }
    return;                                                      // 967E
}

stop_all()   // 967F
{
    DAC_X = 0;                                                   // 9683
    DAC_Y = 0;                                                   // 9688
    DAC_ZR = 0;                                                  // 968D
    speed_zr = 0;                                                // 9693
    speed_y = speed_zr;                                          // 9699
    speed_x = speed_y;                                           // 969C
    dir_zr = 0;                                                  // 96A1
    dir_y = dir_zr;                                              // 96A7
    dir_x = dir_zr;                                              // 96AA
    return;                                                      // 96AF
}

sub_96B0()   // 96B0
{
    return;                                                      // 96B4
}

sub_96B5()   // 96B5
{
    v6 = 1;                                                      // 96BA
    while (v6 < 100) {
        v4 = 4000 / v6;                                              // 96DD
        *((v6*2) + &g_2E95) = v4;                                    // 96EA
        v6 = v6 + 1;                                                 // 96CE
    }
    return;                                                      // 96F3
}

run_x(arg1, arg2)   // 96F4
{
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (arg2 > 0) {
            arg1 = 0;                                                    // 9713
            goto L9737;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (arg2 < 0) {
            arg1 = 0;                                                    // 9735
        }
    }
L9737:
    if (arg1 < 1) {
        DAC_X = 0;                                                   // 9743
        arg2 = 0;                                                    // 9749
        speed_x = 0;                                                 // 974E
        g_2DF9 = g_11EE;                                             // 9754
        g_2DF3 = 0;                                                  // 975A
    } else {
        if (arg2 > 0) {
            control_copy = control_copy | 1;                             // 9773
        } else {
            control_copy = control_copy & (-2);                          // 9782
        }
        CONTROL = control_copy;                                      // 9788
        speed_x = arg1;                                              // 978D
    }
    dir_x = (char)arg2;                                          // 9794
    return;                                                      // 9799
}

run_y(arg1, arg2)   // 979A
{
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (arg2 > 0) {
            arg1 = 0;                                                    // 97B9
            goto L97DD;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (arg2 < 0) {
            arg1 = 0;                                                    // 97DB
        }
    }
L97DD:
    if (arg1 < 1) {
        DAC_Y = 0;                                                   // 97E9
        arg2 = 0;                                                    // 97EF
        speed_y = 0;                                                 // 97F4
        g_2DFB = g_11EE;                                             // 97FA
        g_2DF5 = 0;                                                  // 9800
    } else {
        if (arg2 > 0) {
            control_copy = control_copy | 2;                             // 9819
        } else {
            control_copy = control_copy & (-3);                          // 9828
        }
        CONTROL = control_copy;                                      // 982E
        speed_y = arg1;                                              // 9833
    }
    dir_y = (char)arg2;                                          // 983A
    return;                                                      // 983F
}

run_z(arg1, arg2)   // 9840
{
    if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
        if (arg2 > 0) {
            arg1 = 0;                                                    // 985F
            goto L9883;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
        if (arg2 < 0) {
            arg1 = 0;                                                    // 9881
        }
    }
L9883:
    if (arg1 < 1) {
        DAC_ZR = 0;                                                  // 988F
        arg2 = 0;                                                    // 9895
        speed_zr = 0;                                                // 989A
        g_2DFD = g_11EE;                                             // 98A0
        g_2DF7 = 0;                                                  // 98A6
    } else {
        if (arg2 > 0) {
            control_copy = control_copy | 4;                             // 98BF
        } else {
            control_copy = control_copy & (-5);                          // 98CE
        }
        CONTROL = control_copy;                                      // 98D4
        speed_zr = arg1;                                             // 98D9
    }
    dir_zr = (char)arg2;                                         // 98E0
    return;                                                      // 98E5
}

run_r(arg1, arg2)   // 98E6
{
    if (arg1 < 1) {
        DAC_ZR = 0;                                                  // 98F4
        arg2 = 0;                                                    // 98FA
        speed_zr = 0;                                                // 98FF
        g_2DFD = g_11EE;                                             // 9905
        g_2DF7 = 0;                                                  // 990B
    } else {
        if (arg2 > 0) {
            control_copy = control_copy | 4;                             // 9924
        } else {
            control_copy = control_copy & (-5);                          // 9933
        }
        CONTROL = control_copy;                                      // 9939
        speed_zr = arg1;                                             // 993E
    }
    dir_zr = (char)arg2;                                         // 9945
    return;                                                      // 994A
}

cmd_X_jog()   // 994B
{
    sub_3CB6();                                                  // 9950
    lcd_line2("X speed : ");                                     // 995A
    read_integer(35);                                            // 9964
    if (number_ok != 0) {
        if (int_value >= -100) {
            if (int_value <= 100) {
                v6 = int_value;                                              // 9986
                goto L9990;
            }
        }
    }
    v6 = 0;                                                      // 998E
L9990:
    v4 = -1;                                                     // 9993
    if (v6 < 0) {
        v4 = -v4;                                                    // 99A6
        v6 = -v6;                                                    // 99AF
    }
    run_x(v6, v4);                                               // 99BE
    return sub_3CB6();                                           // 99C3
}

cmd_Y_jog()   // 99C4
{
    sub_3CB6();                                                  // 99C9
    lcd_line2("Y speed : ");                                     // 99D3
    read_integer(35);                                            // 99DD
    if (number_ok != 0) {
        if (int_value >= -100) {
            if (int_value <= 100) {
                v6 = int_value;                                              // 99FF
                goto L9A09;
            }
        }
    }
    v6 = 0;                                                      // 9A07
L9A09:
    v4 = -1;                                                     // 9A0C
    if (v6 < 0) {
        v4 = -v4;                                                    // 9A1F
        v6 = -v6;                                                    // 9A28
    }
    run_y(v6, v4);                                               // 9A37
    return sub_3CB6();                                           // 9A3C
}

cmd_Z_jog()   // 9A3D
{
    sub_3CB6();                                                  // 9A42
    lcd_line2("Z speed : ");                                     // 9A4C
    read_integer(35);                                            // 9A56
    if (number_ok != 0) {
        if (int_value >= -100) {
            if (int_value <= 100) {
                v6 = int_value;                                              // 9A78
                goto L9A82;
            }
        }
    }
    v6 = 0;                                                      // 9A80
L9A82:
    v4 = 1;                                                      // 9A85
    if (v6 < 0) {
        v4 = -v4;                                                    // 9A98
        v6 = -v6;                                                    // 9AA1
    }
    run_z(v6, v4);                                               // 9AB0
    return sub_3CB6();                                           // 9AB5
}

cmd_R_jog()   // 9AB6
{
    sub_3CB6();                                                  // 9ABB
    lcd_line2("R speed : ");                                     // 9AC5
    read_integer(35);                                            // 9ACF
    if (number_ok != 0) {
        if (int_value >= -100) {
            if (int_value <= 100) {
                v6 = int_value;                                              // 9AF1
                goto L9AFB;
            }
        }
    }
    v6 = 0;                                                      // 9AF9
L9AFB:
    v4 = 1;                                                      // 9AFE
    if (v6 < 0) {
        v4 = -v4;                                                    // 9B11
        v6 = -v6;                                                    // 9B1A
    }
    run_r(v6, v4);                                               // 9B29
    return sub_3CB6();                                           // 9B2E
}

cmd_W_vector()   // 9B2F
{
    v14 = -1;                                                    // 9B34
    v12 = v14;                                                   // 9B38
    sub_3CB6();                                                  // 9B3D
    lcd_line2("Speed : ");                                       // 9B47
    read_integer(35);                                            // 9B51
    if (number_ok != 0) {
        if (int_value >= 0) {
            if (int_value <= 100) {
                v4 = int_value;                                              // 9B73
            }
        }
    }
    sub_3CB6();                                                  // 9B78
    lcd_line2("Angle : ");                                       // 9B82
    read_integer(35);                                            // 9B8C
    if (number_ok != 0) {
        if (int_value >= 0) {
            if (int_value <= 359) {
                v6 = int_value;                                              // 9BAE
            }
        }
    }
    if (v6 >= 91) {
        if (v6 <= 180) {
            v12 = -v12;                                                  // 9BCB
            v6 = 180 - v6;                                               // 9BD2
        }
    }
    if (v6 >= 181) {
        if (v6 <= 270) {
            v12 = -v12;                                                  // 9BEF
            v14 = -v14;                                                  // 9BF8
            v6 = v6 - 180;                                               // 9BFF
        }
    }
    if (v6 >= 271) {
        if (v6 <= 359) {
            v14 = -v14;                                                  // 9C1C
            v6 = 360 - v6;                                               // 9C23
        }
    }
    v2 = v4 * (k_AD90[v6*2]);                                    // 9C36
    v8 = v2 / 100;                                               // 9C42
    v8 = v8 & 254;                                               // 9C4F
    v2 = v4 * (k_AD90[(90 - v6)*2]);                             // 9C65
    v10 = v2 / 100;                                              // 9C71
    v10 = v10 & 254;                                             // 9C7E
    run_x(v8, v12);                                              // 9C8D
    run_y(v10, v14);                                             // 9C9A
    return sub_3CB6();                                           // 9C9F
}

check_offsets()   // 9CA0
{
    if (offset_x <= g_1798) {
        if (offset_x >= (-g_1798)) goto L9CCE;
    }
    offset_x = f_zero;                                           // 9CCB
L9CCE:
    if (offset_y <= g_1798) {
        if (offset_y >= (-g_1798)) goto L9CFA;
    }
    offset_y = f_zero;                                           // 9CF7
L9CFA:
    if (offset_zr <= g_1798) {
        if (offset_zr >= (-g_1798)) goto L9D26;
    }
    offset_zr = f_zero;                                          // 9D23
L9D26:
    return;                                                      // 9D28
}

cmd_T_reset_all()   // 9D29
{
    defaults();                                                  // 9D2E
    offset_x = f_zero;                                           // 9D36
    offset_y = f_zero;                                           // 9D41
    offset_zr = f_zero;                                          // 9D4C
    return encoder_clear();                                      // 9D54
}

main()   // 9D55
{
    DAC_X = 0;                                                   // 9D5A
    DAC_Y = 0;                                                   // 9D5F
    DAC_ZR = 0;                                                  // 9D64
    g_2E93 = 0;                                                  // 9D6A
    v10 = 0;                                                     // 9D70
    v8 = v10;                                                    // 9D76
    v6 = v8;                                                     // 9D79
    v34 = 0;                                                     // 9D7F
    v32 = v34;                                                   // 9D83
    v12 = v32;                                                   // 9D85
    lcd_init();                                                  // 9D8B
    init_variables();                                            // 9D8E
    init_constants();                                            // 9D91
    delay(2000);                                                 // 9D9B
    drive_enable(1);                                             // 9DA4
    lcd_init();                                                  // 9DA7
    encoder_clear();                                             // 9DAA
    restore_position();                                          // 9DAD
    serial_init();                                               // 9DB0
    v3 = KEYPAD_LCD_DATA;                                        // 9DB3
    v4 = g_0C00;                                                 // 9DB9
    sub_73DF();                                                  // 9DBF
    sub_8EF4();                                                  // 9DC2
    lcd_clear();                                                 // 9DC5
    if ((LIMIT_SWITCHES & (-128)) == 0) {
        axes_type = 1;                                               // 9DD7
        third_axis_type = 0;                                         // 9DDC
    } else {
        if ((LIMIT_SWITCHES & 48) == '0') {
            axes_type = 3;                                               // 9DF4
            third_axis_type = 2;                                         // 9DF9
        } else {
            axes_type = 2;                                               // 9E02
            third_axis_type = 1;                                         // 9E07
        }
    }
    defaults();                                                  // 9E0D
    check_offsets();                                             // 9E10
    if (axes_type == 1) {
        g_2DC9 = 3;                                                  // 9E1E
        g_2DCB = 4;                                                  // 9E24
    } else {
        g_2DCB = 0;                                                  // 9E2D
        g_2DC9 = g_2DCB;                                             // 9E33
    }
    if (keypad_read_row(3) == 1) {
        defaults_full();                                             // 9E4B
        g_2DE7 = 5;                                                  // 9E4E
        g_2DE5 = 4;                                                  // 9E54
        g_1206 = 5;                                                  // 9E5A
        g_2DED = 2;                                                  // 9E60
    }
    xy_speed_range(-1);                                          // 9E6C
    g_1183 = 1;                                                  // 9E6E
    v14 = g_2DE5;                                                // 9E74
    v30 = 0;                                                     // 9E7A
    v28 = v30;                                                   // 9E7E
    sub_96B5();                                                  // 9E80
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        v2 = speed_x * g_2DFF;                                       // A0A0
        v2 = v2 / 100;                                               // A0AE
        v22 = v2 & 254;                                              // A0BD
    } else {
        v22 = speed_x * 2;                                           // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (v22 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (v22 != 0) {
                v6 = g_11EE;                                                 // A127
            }
        }
        if (v6 < v22) {
            v16 = v6;                                                    // A137
            v6 = v6 + 2;                                                 // A140
        }
        if (v6 > v22) {
            v16 = v6;                                                    // A150
            v6 = v6 - 2;                                                 // A159
        }
        if (v6 != v22) goto LA177;
        v16 = v6;                                                    // A169
        goto LA177;
    LA16F:
        v6 = v22;                                                    // A171
        v16 = v6;                                                    // A174
    LA177:
        DAC_X = (char)v16;                                           // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        v2 = speed_y * g_2DFF;                                       // A1EA
        v2 = v2 / 100;                                               // A1F8
        v24 = v2 & 254;                                              // A207
    } else {
        v24 = speed_y * 2;                                           // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (v24 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                v8 = g_11EE;                                                 // A272
            }
        }
        if (v8 < v24) {
            v18 = v8;                                                    // A282
            v8 = v8 + 2;                                                 // A28B
        }
        if (v8 > v24) {
            v18 = v8;                                                    // A29B
            v8 = v8 - 2;                                                 // A2A4
        }
        if (v8 != v24) goto LA2C2;
        v18 = v8;                                                    // A2B4
        goto LA2C2;
    LA2BA:
        v8 = v24;                                                    // A2BC
        v18 = v8;                                                    // A2BF
    LA2C2:
        DAC_Y = (char)v18;                                           // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        v2 = speed_zr * g_2E77;                                      // A33E
        v2 = v2 / 100;                                               // A34C
        v26 = v2 & 254;                                              // A35B
    } else {
        v26 = speed_zr * 2;                                          // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    v10 = g_11EE;                                                // A39E
                }
            }
            if (v10 < v26) {
                v20 = v10;                                                   // A3AE
                v10 = v10 + 2;                                               // A3B6
            }
            if (v10 > v26) {
                v20 = v10;                                                   // A3C6
                v10 = v10 - 2;                                               // A3CE
            }
            if (v10 != v26) goto LA3EA;
            v20 = v10;                                                   // A3DE
        } else {
            v10 = v26;                                                   // A3E5
            v20 = v10;                                                   // A3E8
        }
    LA3EA:
        DAC_ZR = (char)v20;                                          // A3EE
    }
    if (g_2E07 == k_AF50) {
        v2 = control_copy & (-97);                                   // A409
        v1 = k_AA17[g_2DF1];                                         // A415
        control_copy = v2 + v1;                                      // A41E
        CONTROL = v2 + v1;                                           // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F22(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F22
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F2E(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F2E
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F3A(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F3A
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F43(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F43
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F49(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F49
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F4F(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F4F
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F55(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F55
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F5B(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F5B
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F61(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F61
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F67(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F67
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F6D(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F6D
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F73(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F73
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F79(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F79
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F7F(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F7F
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F88(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F88
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F8B(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F8B
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F91(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F91
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F97(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F97
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9F9D(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9F9D
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FA3(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FA3
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FA9(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FA9
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FAF(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FAF
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FB5(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FB5
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FBB(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FBB
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FC1(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FC1
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FC7(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FC7
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FCD(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FCD
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FD3(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FD3
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FD9(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FD9
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FDF(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FDF
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FE5(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FE5
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FEB(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FEB
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FF1(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FF1
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FF6(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FF6
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_9FFC(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // 9FFC
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_A001(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // A001
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_A007(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // A007
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_A00D(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // A00D
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_A013(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // A013
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_A019(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // A019
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_A01F(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // A01F
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_A025(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // A025
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}

sub_A032(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16)   // A032
{
L9E89:
    g_18E8 = pos_x;                                              // 9E91
    g_18EC = pos_y;                                              // 9E9C
    g_18F0 = pos_zr;                                             // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            sub_A43A(3);                                                 // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        g_2E93 = 1;                                                  // 9EE7
    } else {
        g_2E93 = 0;                                                  // 9EF0
    }
    if (((int)command) != '<') {
        if (((int)command) == '>') goto L9F2E;
        if (((int)command) == '?') goto L9F3A;
        if (((int)command) == 'a') goto L9F43;
        if (((int)command) == 'b') goto L9F49;
        if (((int)command) == 'c') goto L9F4F;
        if (((int)command) == 'd') goto L9F55;
        if (((int)command) == 'h') goto L9F5B;
        if (((int)command) == 'i') goto L9F61;
        if (((int)command) == 'j') goto L9F67;
        if (((int)command) == 'l') goto L9F6D;
        if (((int)command) == 'H') goto L9F73;
        if (((int)command) == 'M') goto L9F79;
        if (((int)command) == 'O') goto L9F7F;
        if (((int)command) == '-') goto L9F7F;
        if (((int)command) == '.') goto LA035;
        if (((int)command) == 'n') goto L9F8B;
        if (((int)command) == 'o') goto L9F91;
        if (((int)command) == 'e') goto L9F97;
        if (((int)command) == 'm') goto L9F9D;
        if (((int)command) == '1') goto L9FA3;
        if (((int)command) == 'X') goto L9FA3;
        if (((int)command) == '2') goto L9FA9;
        if (((int)command) == 'Y') goto L9FA9;
        if (((int)command) == '3') goto L9FAF;
        if (((int)command) == 'Z') goto L9FAF;
        if (((int)command) == 'R') goto L9FB5;
        if (((int)command) == 'W') goto L9FBB;
        if (((int)command) == '4') goto L9FC1;
        if (((int)command) == 'P') goto L9FC1;
        if (((int)command) == '5') goto L9FC7;
        if (((int)command) == 'L') goto L9FC7;
        if (((int)command) == 'r') goto L9FCD;
        if (((int)command) == 'v') goto L9FD3;
        if (((int)command) == 'w') goto L9FD9;
        if (((int)command) == 'x') goto L9FDF;
        if (((int)command) == 'y') goto L9FE5;
        if (((int)command) == 'z') goto L9FEB;
        if (((int)command) == '7') goto L9FF1;
        if (((int)command) == 'G') goto L9FF6;
        if (((int)command) == '8') goto L9FFC;
        if (((int)command) == 'g') goto LA001;
        if (((int)command) == 'k') goto LA007;
        if (((int)command) == '9') goto LA00D;
        if (((int)command) == 'A') goto LA00D;
        if (((int)command) == '0') goto LA013;
        if (((int)command) == 'F') goto LA013;
        if (((int)command) == 'C') goto LA019;
        if (((int)command) == 'T') goto LA01F;
        if (((int)command) == '~') goto LA025;
        if (((int)command) == 13) goto LA035;
        goto LA035;
    }
    xy_speed_range(-99);                                         // 9F2B
    goto LA035;
L9F2E:
    xy_speed_range(99);                                          // 9F37
    goto LA035;
L9F3A:
    cmd_query_xy();                                              // 9F3D
    read_encoders();                                             // 9F40
    goto LA035;
L9F43:
    cmd_a_query_xyz();                                           // 9F46
    goto LA035;
L9F49:
    cmd_b_query_z();                                             // 9F4C
    goto LA035;
L9F4F:
    cmd_c_status_z();                                            // 9F52
    goto LA035;
L9F55:
    cmd_d_z_range();                                             // 9F58
    goto LA035;
L9F5B:
    cmd_h_query_xyr();                                           // 9F5E
    goto LA035;
L9F61:
    cmd_i_query_r();                                             // 9F64
    goto LA035;
L9F67:
    cmd_j_status_r();                                            // 9F6A
    goto LA035;
L9F6D:
    cmd_l_r_range();                                             // 9F70
    goto LA035;
L9F73:
    cmd_H_status_xy();                                           // 9F76
    goto LA035;
L9F79:
    cmd_M_magnification();                                       // 9F7C
    goto LA035;
L9F7F:
    stop_all();                                                  // 9F82
    cmd_O_set_xy();                                              // 9F85
    goto LA035;
L9F8B:
    cmd_n();                                                     // 9F8E
    goto LA035;
L9F91:
    cmd_o();                                                     // 9F94
    goto LA035;
L9F97:
    cmd_e_set_z();                                               // 9F9A
    goto LA035;
L9F9D:
    cmd_m_set_r();                                               // 9FA0
    goto LA035;
L9FA3:
    cmd_X_jog();                                                 // 9FA6
    goto LA035;
L9FA9:
    cmd_Y_jog();                                                 // 9FAC
    goto LA035;
L9FAF:
    cmd_Z_jog();                                                 // 9FB2
    goto LA035;
L9FB5:
    cmd_R_jog();                                                 // 9FB8
    goto LA035;
L9FBB:
    cmd_W_vector();                                              // 9FBE
    goto LA035;
L9FC1:
    cmd_P_xy_range();                                            // 9FC4
    goto LA035;
L9FC7:
    cmd_L_backlash_xy();                                         // 9FCA
    goto LA035;
L9FCD:
    cmd_r_backlash();                                            // 9FD0
    goto LA035;
L9FD3:
    cmd_v_backlash_xyr();                                        // 9FD6
    goto LA035;
L9FD9:
    cmd_w_backlash_xyz();                                        // 9FDC
    goto LA035;
L9FDF:
    cmd_x_backlash();                                            // 9FE2
    goto LA035;
L9FE5:
    cmd_y_backlash();                                            // 9FE8
    goto LA035;
L9FEB:
    cmd_z_backlash();                                            // 9FEE
    goto LA035;
L9FF1:
    command = 71;                                                // 9FF3
L9FF6:
    goto_dispatch();                                             // 9FF9
    goto LA035;
L9FFC:
    command = 103;                                               // 9FFE
LA001:
    goto_dispatch();                                             // A004
    goto LA035;
LA007:
    goto_dispatch();                                             // A00A
    goto LA035;
LA00D:
    stop_all();                                                  // A010
    goto LA035;
LA013:
    cmd_F_menu();                                                // A016
    goto LA035;
LA019:
    cmd_C_stage_type();                                          // A01C
    goto LA035;
LA01F:
    cmd_T_reset_all();                                           // A022
    goto LA035;
LA025:
    sub_A43A(0);                                                 // A02F
LA035:
    if ((LIMIT_SWITCHES & mask_sw_x_pos) != 0) {
        if (dir_x > 0) {
            speed_x = 0;                                                 // A051
            dir_x = (char)speed_x;                                       // A059
            DAC_X = (char)speed_x;                                       // A05C
            goto LA08C;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_x_neg) != 0) {
        if (dir_x < 0) {
            speed_x = 0;                                                 // A07E
            dir_x = (char)speed_x;                                       // A086
            DAC_X = (char)speed_x;                                       // A089
        }
    }
LA08C:
    if (automag_on != 0) {
        arg16 = speed_x * g_2DFF;                                    // A0A0
        arg16 = arg16 / 100;                                         // A0AE
        arg6 = arg16 & 254;                                          // A0BD
    } else {
        arg6 = speed_x * 2;                                          // A0CD
    }
    if (dir_x != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA10B;
        }
        if (automag_on == 0) goto LA16F;
        if (g_2DF1 != 3) goto LA16F;
        if (arg6 <= 30) goto LA16F;
    LA10B:
        if (pos_x == g_18E8) {
            if (arg6 != 0) {
                arg14 = g_11EE;                                              // A127
            }
        }
        if (arg14 < arg6) {
            arg9 = arg14;                                                // A137
            arg14 = arg14 + 2;                                           // A140
        }
        if (arg14 > arg6) {
            arg9 = arg14;                                                // A150
            arg14 = arg14 - 2;                                           // A159
        }
        if (arg14 != arg6) goto LA177;
        arg9 = arg14;                                                // A169
        goto LA177;
    LA16F:
        arg14 = arg6;                                                // A171
        arg9 = arg14;                                                // A174
    LA177:
        DAC_X = (char)arg9;                                          // A17C
    }
    if ((LIMIT_SWITCHES & mask_sw_y_pos) != 0) {
        if (dir_y > 0) {
            speed_y = 0;                                                 // A19B
            dir_y = (char)speed_y;                                       // A1A3
            DAC_Y = (char)speed_y;                                       // A1A6
            goto LA1D6;
        }
    }
    if ((LIMIT_SWITCHES & mask_sw_y_neg) != 0) {
        if (dir_y < 0) {
            speed_y = 0;                                                 // A1C8
            dir_y = (char)speed_y;                                       // A1D0
            DAC_Y = (char)speed_y;                                       // A1D3
        }
    }
LA1D6:
    if (automag_on != 0) {
        arg16 = speed_y * g_2DFF;                                    // A1EA
        arg16 = arg16 / 100;                                         // A1F8
        arg5 = arg16 & 254;                                          // A207
    } else {
        arg5 = speed_y * 2;                                          // A217
    }
    if (dir_y != 0) {
        if (!automag_on != 0) {
            if (xy_range == 3) goto LA255;
        }
        if (automag_on == 0) goto LA2BA;
        if (g_2DF1 != 3) goto LA2BA;
        if (arg5 <= 30) goto LA2BA;
    LA255:
        if (pos_y == g_18EC) {
            if (speed_y != 0) {
                arg13 = g_11EE;                                              // A272
            }
        }
        if (arg13 < arg5) {
            arg8 = arg13;                                                // A282
            arg13 = arg13 + 2;                                           // A28B
        }
        if (arg13 > arg5) {
            arg8 = arg13;                                                // A29B
            arg13 = arg13 - 2;                                           // A2A4
        }
        if (arg13 != arg5) goto LA2C2;
        arg8 = arg13;                                                // A2B4
        goto LA2C2;
    LA2BA:
        arg13 = arg5;                                                // A2BC
        arg8 = arg13;                                                // A2BF
    LA2C2:
        DAC_Y = (char)arg8;                                          // A2C7
    }
    if (third_axis_type == 1) {
        if ((LIMIT_SWITCHES & mask_sw_z_pos) != 0) {
            if (dir_zr > 0) {
                speed_zr = 0;                                                // A2EF
                dir_zr = (char)speed_zr;                                     // A2F7
                DAC_ZR = (char)speed_zr;                                     // A2FA
                goto LA32A;
            }
        }
        if ((LIMIT_SWITCHES & mask_sw_z_neg) != 0) {
            if (dir_zr < 0) {
                speed_zr = 0;                                                // A31C
                dir_zr = (char)speed_zr;                                     // A324
                DAC_ZR = (char)speed_zr;                                     // A327
            }
        }
    }
LA32A:
    if (automag_on != 0) {
        arg16 = speed_zr * g_2E77;                                   // A33E
        arg16 = arg16 / 100;                                         // A34C
        arg4 = arg16 & 254;                                          // A35B
    } else {
        arg4 = speed_zr * 2;                                         // A36B
    }
    if (dir_zr != 0) {
        if (g_2E79 > 1) {
            if (pos_zr == g_18F0) {
                if (speed_zr != 0) {
                    arg12 = g_11EE;                                              // A39E
                }
            }
            if (arg12 < arg4) {
                arg7 = arg12;                                                // A3AE
                arg12 = arg12 + 2;                                           // A3B6
            }
            if (arg12 > arg4) {
                arg7 = arg12;                                                // A3C6
                arg12 = arg12 - 2;                                           // A3CE
            }
            if (arg12 != arg4) goto LA3EA;
            arg7 = arg12;                                                // A3DE
        } else {
            arg12 = arg4;                                                // A3E5
            arg7 = arg12;                                                // A3E8
        }
    LA3EA:
        DAC_ZR = (char)arg7;                                         // A3EE
    }
    if (g_2E07 == k_AF50) {
        arg16 = control_copy & (-97);                                // A409
        arg16_lo = k_AA17[g_2DF1];                                   // A415
        control_copy = arg16 + arg16_lo;                             // A41E
        CONTROL = arg16 + arg16_lo;                                  // A421
    }
    delay(100);                                                  // A42E
    g_2D1C = 0;                                                  // A430
    goto L9E89;
}
