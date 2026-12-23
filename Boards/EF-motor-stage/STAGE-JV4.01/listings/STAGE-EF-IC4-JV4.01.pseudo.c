
firq_serial_receive()   // 3076
{
    push a, b, x;                                                // 3076
    6440[rx_write_index] = ACIA_DATA;                            // 3086
    if (ACIA_DATA == 13) {
        cr_received = 1;                                             // 308E
    }
    rx_write_index = CONCAT(HI(rx_write_index + 1) & 7,LO(rx_write_index + 1)); // 3099
    pull a, b, x;                                                // 309C
    return_from_interrupt;                                       // 309E
}

keypad_read_row(arg1)   // 3988
{
    KEYPAD_LCD_CONTROL = (char)arg1;                             // 398E
    v4 = (int)KEYPAD_LCD_DATA;                                   // 3997
    return v4 & 15;                                              // 39A6
}

unused_keypad_analog_read(arg1)   // 39A7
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

unused_lcd_position_convert(arg1)   // 3A70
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

lcd_cursor_to(arg1)   // 3AB2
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

lcd_cursor_mode(arg1)   // 3C07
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

lcd_blank_line1()   // 3CA0
{
    return lcd_text_at(1, "                    ");               // 3CB5
}

lcd_blank_line2()   // 3CB6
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
    last_key = 0;                                                // 3D26
    v2 = v6 - 20;                                                // 3D2E
    if (v4 >= v2) goto L3D5F;
    v4 = v4 + 1;                                                 // 3D3E
    goto L3D5F;
L3D43:
    last_key = 0;                                                // 3D45
    if (v4 > 0) {
        v4 = v4 - 1;                                                 // 3D57
    }
L3D5F:
    delay(1000);                                                 // 3D69
    goto L3CFB;
L3D6C:
    return;                                                      // 3D6E
}

unused_scroll_text(arg1)   // 3D6F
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
        lcd_clear_all();                                             // 3E53
    } else {
        delay(5000);                                                 // 3E60
        goto L3DBB;
    }
    return;                                                      // 3E66
}

lcd_show_float(arg1)   // 3E67
{
    v2 = &display_float;                                         // 3E6C
    f_print(v2, &text_buffer);                                   // 3E7C
    return lcd_text_at(arg1, &text_buffer);                      // 3E8C
}

lcd_show_int2(arg1)   // 3E8D
{
    display_float = ((float)display_integer);                    // 3E9A
    f_to_text(2, 0);                                             // 3EAC
    v4 = &display_float;                                         // 3EAF
    f_print(v4, &text_buffer);                                   // 3EBF
    if (text_buffer == 32) {
        v4 = g_1133;                                                 // 3ECB
        text_buffer = v4;                                            // 3ED4
        g_1133 = 32;                                                 // 3EDF
    }
    lcd_text_at(arg1, &text_buffer);                             // 3EF1
    return lcd_cursor_to(arg1);                                  // 3EFC
}

lcd_show_int5(arg1)   // 3EFD
{
    display_float = ((float)display_integer);                    // 3F0A
    f_to_text(5, 0);                                             // 3F1C
    v2 = &display_float;                                         // 3F1F
    f_print(v2, &text_buffer);                                   // 3F2F
    return lcd_text_at(arg1, &text_buffer);                      // 3F3F
}

unused_text_equal(arg1, arg2)   // 3F40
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

text_copy(arg1, arg2)   // 3F89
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

serial_send_byte(arg1)   // 3FC1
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
            if ((v6 & ((int)(KEYPAD_BITS[(int)v3]))) == 0) goto L4046;
        }
        v2 = (((int)v4) * 4) + &KEYPAD_KEYS;                         // 407F
        command = v2[(int)v3];                                       // 408B
        if (v2[(int)v3] == 0) goto L401C;
    }
    if (command != last_key) {
        last_key = command;                                          // 40A7
        key_repeat_counter = 40;                                     // 40AC
    } else {
        if (command != '>') {
            if (command != '<') goto L40ED;
        }
        if (key_repeat_counter != 0) {
            key_repeat_counter = key_repeat_counter - 1;                 // 40D1
        }
        if (key_repeat_counter != 0) {
            command = 0;                                                 // 40DF
            goto L40FA;
        }
        key_repeat_counter = 10;                                     // 40E7
        goto L40FA;
    L40ED:
        if (v4 < 4) {
            command = 0;                                                 // 40F7
        }
    }
L40FA:
    if (rx_read_index != rx_write_index) {
        command = rx_ring[rx_read_index];                            // 410E
        if (rx_ring[rx_read_index] == ',') {
            command = 13;                                                // 4119
        }
        v2 = rx_read_index + 1;                                      // 4122
        rx_read_index = v2 & 2047;                                   // 412F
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
    lcd_cursor_mode(1);                                          // 4162
    get_key_or_serial();                                         // 4165
    delay(600);                                                  // 416F
    if (command == 0) goto L4156;
    return lcd_cursor_mode(0);                                   // 418C
}

wait_key_at(arg1)   // 418D
{
    lcd_cursor_to(arg1);                                         // 4198
    return wait_key();                                           // 419D
}

read_number_text(arg1, arg2, arg3)   // 419E
{
    v4 = 0;                                                      // 41A3
    v6 = 1;                                                      // 41A8
    lcd_cursor_to(arg1);                                         // 41B1
L41B9:
    wait_key();                                                  // 41BC
    if (command != 13) {
        if (v6 != 0) {
            lcd_text_at(arg1, "     ");                                  // 41E3
            v6 = 0;                                                      // 41E6
            lcd_cursor_to(arg1);                                         // 41EF
        }
        if (command == '~') {
            if (v4 != 0) {
                arg1 = arg1 - 1;                                             // 4209
                lcd_goto(arg1, 32);                                          // 421B
                lcd_cursor_to(arg1);                                         // 4224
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
    read_number_text(arg1, 7, &text_buffer);                     // 4319
    v6 = 0;                                                      // 431C
L431E:
    if (v6 < 7) {
        goto L4335;
    L432B:
        v6 = v6 + 1;                                                 // 4330
        goto L431E;
    L4335:
        if (text_buffer[v6] == 32) goto L432B;
    }
    if (text_buffer != 0) {
        v4 = &float_value;                                           // 4355
        f_from_text(v4, v6 + &text_buffer);                          // 4367
        number_ok = 1;                                               // 4369
    }
    return;                                                      // 436E
}

read_text_quiet()   // 436F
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

unused_read_integer_quiet()   // 4414
{
    read_text_quiet();                                           // 4419
    int_value = (int)float_value;                                // 441F
    return;                                                      // 4424
}

text_copy_no_end(arg1, arg2)   // 4425
{
    while (*arg2 != 0) {
        v4 = *arg2;                                                  // 4433
        *arg1 = v4;                                                  // 443B
        arg1 = arg1 + 1;                                             // 4444
        arg2 = arg2 + 1;                                             // 444B
    }
    return;                                                      // 4452
}

int_to_digits(arg1, arg2)   // 4453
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

unused_value_editor(arg1, arg2, arg3, arg4, arg5)   // 4539
{
    v6 = 1;                                                      // 453E
    if (arg5 > 20) {
        v6 = 5;                                                      // 454E
        arg5 = arg5 / 10;                                            // 455B
    }
    v4 = 0;                                                      // 4561
    number_ok = 1;                                               // 4565
    display_integer = arg2;                                      // 456A
L4573:
    text_copy_no_end(&text_buffer, arg1);                        // 4581
    v2 = 4402 + arg5;                                            // 4587
    int_to_digits(v2, display_integer);                          // 4597
    lcd_line2(&text_buffer);                                     // 45A1
    wait_key();                                                  // 45A4
    if (command >= '0') {
        if (command <= '9') {
            v2 = v4 * 10;                                                // 45C0
            v4 = (v2 + ((int)command)) - 48;                             // 45CF
            display_integer = v4;                                        // 45D1
        }
    }
    if ((int)command != 62) {
        if ((int)command == 60) goto L45FA;
        goto L4605;
    }
    display_integer = display_integer + v6;                      // 45F4
    goto L4605;
L45FA:
    display_integer = display_integer - v6;                      // 45FF
L4605:
    if (display_integer > arg3) {
        display_integer = arg3;                                      // 4611
    }
    if (display_integer < arg4) {
        display_integer = arg4;                                      // 4620
    }
    if (command != 13) {
        if (command != '~') goto L4573;
        number_ok = 0;                                               // 463A
    }
    return;                                                      // 4645
}

unused_send_without_spaces(arg1)   // 4646
{
    while (*arg1 != 0) {
        if (*arg1 != 32) {
            serial_send_byte((int)*arg1);                                // 4665
        }
        arg1 = arg1 + 1;                                             // 466C
    }
    return;                                                      // 4673
}

serial_send_text(arg1)   // 4674
{
    while (*arg1 != 0) {
        serial_send_byte((int)*arg1);                                // 468C
        arg1 = arg1 + 1;                                             // 4691
    }
    return;                                                      // 4698
}

text_ten_3_decimals()   // 4699
{
    return text_copy(&text_buffer, " 10.000");                   // 46AC
}

text_ten_1_decimal()   // 46AD
{
    return text_copy(&text_buffer, " 10.0");                     // 46C0
}

cmd_query_xy()   // 46C1
{
    counts_to_position();                                        // 46C6
    f_to_text(7, 3);                                             // 46D5
    if (pos_x > near_ten_low) {
        if (pos_x < near_ten_high) {
            text_ten_3_decimals();                                       // 46F6
            goto L470C;
        }
    }
    v2 = &pos_x;                                                 // 46FC
    f_print(v2, &text_buffer);                                   // 470A
L470C:
    serial_send_text(&text_buffer);                              // 4716
    serial_send_byte(32);                                        // 4722
    if (pos_y > near_ten_low) {
        if (pos_y < near_ten_high) {
            text_ten_3_decimals();                                       // 4743
            goto L4759;
        }
    }
    v2 = &pos_y;                                                 // 4749
    f_print(v2, &text_buffer);                                   // 4757
L4759:
    serial_send_text(&text_buffer);                              // 4763
    serial_send_byte(32);                                        // 476F
    return cmd_H_status_xy();                                    // 4774
}

cmd_a_query_xyz()   // 4775
{
    f_to_text(7, 3);                                             // 4786
    if (pos_x > near_ten_low) {
        if (pos_x < near_ten_high) {
            text_ten_3_decimals();                                       // 47A7
            goto L47BD;
        }
    }
    v2 = &pos_x;                                                 // 47AD
    f_print(v2, &text_buffer);                                   // 47BB
L47BD:
    serial_send_text(&text_buffer);                              // 47C7
    serial_send_byte(32);                                        // 47D3
    if (pos_y > near_ten_low) {
        if (pos_y < near_ten_high) {
            text_ten_3_decimals();                                       // 47F4
            goto L480A;
        }
    }
    v2 = &pos_y;                                                 // 47FA
    f_print(v2, &text_buffer);                                   // 4808
L480A:
    serial_send_text(&text_buffer);                              // 4814
    serial_send_byte(32);                                        // 4820
    if (pos_zr > near_ten_low) {
        if (pos_zr < near_ten_high) {
            text_ten_3_decimals();                                       // 4841
            goto L4857;
        }
    }
    v2 = &pos_zr;                                                // 4847
    f_print(v2, &text_buffer);                                   // 4855
L4857:
    if (axes_type == 1) {
        serial_send_text(" 00.000");                                 // 486C
    } else {
        serial_send_text(&text_buffer);                              // 4877
    }
    return;                                                      // 487B
}

cmd_h_query_xyr()   // 487C
{
    f_to_text(7, 3);                                             // 488D
    if (pos_x > near_ten_low) {
        if (pos_x < near_ten_high) {
            text_ten_3_decimals();                                       // 48AE
            goto L48C4;
        }
    }
    v2 = &pos_x;                                                 // 48B4
    f_print(v2, &text_buffer);                                   // 48C2
L48C4:
    serial_send_text(&text_buffer);                              // 48CE
    serial_send_byte(32);                                        // 48DA
    if (pos_y > near_ten_low) {
        if (pos_y < near_ten_high) {
            text_ten_3_decimals();                                       // 48FB
            goto L4911;
        }
    }
    v2 = &pos_y;                                                 // 4901
    f_print(v2, &text_buffer);                                   // 490F
L4911:
    serial_send_text(&text_buffer);                              // 491B
    serial_send_byte(32);                                        // 4927
    f_to_text(5, 1);                                             // 4936
    if (pos_zr > near_ten_low) {
        if (pos_zr < near_ten_high) {
            text_ten_1_decimal();                                        // 4957
            goto L496D;
        }
    }
    v2 = &pos_zr;                                                // 495D
    f_print(v2, &text_buffer);                                   // 496B
L496D:
    if (axes_type == 1) {
        serial_send_text(" 00.0");                                   // 4982
    } else {
        serial_send_text(&text_buffer);                              // 498D
    }
    return;                                                      // 4991
}

cmd_b_query_z()   // 4992
{
    if (axes_type == 1) {
        serial_send_text(" 00.000 E");                               // 49A9
    } else {
        f_to_text(7, 3);                                             // 49BB
        if (pos_zr > near_ten_low) {
            if (pos_zr < near_ten_high) {
                text_ten_3_decimals();                                       // 49DC
                goto L49F2;
            }
        }
        v2 = &pos_zr;                                                // 49E2
        f_print(v2, &text_buffer);                                   // 49F0
    L49F2:
        serial_send_text(&text_buffer);                              // 49FC
        serial_send_byte(32);                                        // 4A08
        cmd_c_status_z();                                            // 4A08
    }
    return;                                                      // 4A0D
}

cmd_i_query_r()   // 4A0E
{
    if (axes_type == 1) {
        serial_send_text(" 00.0 E");                                 // 4A25
    } else {
        f_to_text(5, 1);                                             // 4A37
        if (pos_zr > near_ten_low) {
            if (pos_zr < near_ten_high) {
                text_ten_1_decimal();                                        // 4A58
                goto L4A6E;
            }
        }
        v2 = &pos_zr;                                                // 4A5E
        f_print(v2, &text_buffer);                                   // 4A6C
    L4A6E:
        serial_send_text(&text_buffer);                              // 4A78
        serial_send_byte(32);                                        // 4A84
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
        v2 = SWITCH_DIGIT_XY[v6*2];                                  // 4AEC
        v4 = 48 + v2;                                                // 4AF3
    }
    if (keypad_box_reads_4 == 0) {
        serial_send_byte(v4);                                        // 4B09
    } else {
        serial_send_byte(76);                                        // 4B16
    }
    return;                                                      // 4B1A
}

cmd_c_status_z()   // 4B1B
{
    v6 = (uchar)(HI(byte_div()));                                // 4B2E
    v4 = 83;                                                     // 4B33
    if (dir_zr != 0) {
        v4 = 90;                                                     // 4B41
    }
    if (v6 != 0) {
        v2 = SWITCH_DIGIT_Z[v6*2];                                   // 4B57
        v4 = 48 + v2;                                                // 4B5E
    }
    if (axes_type == 1) {
        serial_send_byte(69);                                        // 4B77
    } else {
        serial_send_byte(v4);                                        // 4B81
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
        serial_send_byte(69);                                        // 4BB2
    } else {
        serial_send_byte(v2);                                        // 4BBC
    }
    return;                                                      // 4BC0
}

cmd_C_stage_type()   // 4BC1
{
    return serial_send_byte(48 + axes_type);                     // 4BD2
}

unused_fine_move_xy()   // 4BD3
{
    read_text_quiet();                                           // 4BD8
    move_x = float_value;                                        // 4BE0
    read_text_quiet();                                           // 4BE6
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
    never_read_1178 = 0;                                         // 4C65
    lcd_clear();                                                 // 4C6B
    v5 = 0;                                                      // 4C6D
    target_x = pos_x;                                            // 4C77
    target_y = pos_y;                                            // 4C82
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
    if (float_value < (-max_x)) goto L4D93;
    if (float_value > max_x) goto L4D93;
    target_x = float_value;                                      // 4D27
L4D2A:
    if (v7 != 77) {
        if (v7 != 89) goto L4D89;
    }
    read_float(30);                                              // 4D48
    if (!number_ok != 0) goto L4D93;
    if (float_value < (-max_y)) goto L4D93;
    if (float_value > max_y) goto L4D93;
    target_y = float_value;                                      // 4D86
L4D89:
    v5 = 1;                                                      // 4D8B
L4D93:
    if (v5 != 0) {
        counts_to_position();                                        // 4D9E
        lcd_clear();                                                 // 4DA1
        if (v7 == 77) {
            move_x = (target_x - backlash_xy);                           // 4DBB
            move_y = (target_y - backlash_xy);                           // 4DCE
            move_axes(1);                                                // 4DD9
        }
        move_x = target_x;                                           // 4DE3
        move_y = target_y;                                           // 4DEE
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
    empty_routine();                                             // 4E2B
    return;                                                      // 4E33
}

cmd_g_goto_xyz()   // 4E34
{
    counts_to_position();                                        // 4E39
    command = 0;                                                 // 4E3B
    never_read_1178 = 0;                                         // 4E46
    lcd_clear();                                                 // 4E4C
    v5 = 0;                                                      // 4E4E
    target_x = pos_x;                                            // 4E58
    target_y = pos_y;                                            // 4E63
    target_zr = pos_zr;                                          // 4E6E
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
        if (float_value < (-max_x)) goto L5059;
        if (float_value > max_x) goto L5059;
        target_x = float_value;                                      // 4EFA
    }
    if (v9 == 77) {
        read_float(30);                                              // 4F11
        if (!number_ok != 0) goto L5059;
        if (float_value < (-max_y)) goto L5059;
        if (float_value > max_y) goto L5059;
        target_y = float_value;                                      // 4F4F
    }
    if (v9 != 77) {
        if (v9 != 90) goto L4F8C;
    }
    if (axes_type == 2) {
        v7 = 90;                                                     // 4F74
        limit_low = min_z;                                           // 4F7E
        limit_high = max_z;                                          // 4F89
    }
L4F8C:
    if (axes_type == 3) {
        v7 = 82;                                                     // 4F9A
        limit_low = min_r;                                           // 4FA4
        limit_high = max_r;                                          // 4FAF
    }
    lcd_goto(17, v7);                                            // 4FC0
    lcd_text_at(36, "     ");                                    // 4FCF
    read_float(36);                                              // 4FD9
    if (!number_ok != 0) {
        target_zr = pos_zr;                                          // 4FED
    } else {
        if (float_value < limit_low) {
            lcd_goto(1, 80);                                             // 5011
        } else {
            if (float_value > limit_high) {
                lcd_goto(1, 81);                                             // 5032
            } else {
                lcd_goto(1, 82);                                             // 5044
                target_zr = float_value;                                     // 504C
                v5 = 1;                                                      // 5051
            }
        }
    }
L5059:
    if (v5 != 0) {
        counts_to_position();                                        // 5064
        lcd_clear();                                                 // 5067
        if (axes_type > 1) {
            axis_wanted_z = 1;                                           // 5079
        }
        if (v9 == 77) {
            move_x = (target_x - backlash_xy);                           // 5097
            move_y = (target_y - backlash_xy);                           // 50AA
            if (third_axis_type == 2) {
                move_zr = (target_zr - backlash_r);                          // 50C6
            } else {
                move_zr = (target_zr - backlash_z);                          // 50DC
            }
            move_axes(1);                                                // 50E7
        }
        move_x = target_x;                                           // 50F1
        move_y = target_y;                                           // 50FC
        move_zr = target_zr;                                         // 5107
        if (v9 == 77) {
            if (!abort_flag != 0) {
                move_axes(2);                                                // 5128
            }
        }
        if (v9 != 77) {
            move_axes(2);                                                // 513C
        }
        axis_wanted_z = 0;                                           // 5145
    }
    lcd_clear();                                                 // 514C
    empty_routine();                                             // 514F
    return;                                                      // 5157
}

cmd_k_goto_xyr()   // 5158
{
    counts_to_position();                                        // 515D
    command = 0;                                                 // 515F
    never_read_1178 = 0;                                         // 516A
    lcd_clear();                                                 // 5170
    v5 = 0;                                                      // 5172
    target_x = pos_x;                                            // 517C
    target_y = pos_y;                                            // 5187
    target_zr = pos_zr;                                          // 5192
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
        if (float_value < (-max_x)) goto L5357;
        if (float_value > max_x) goto L5357;
        target_x = float_value;                                      // 521E
    }
    if (v9 == 77) {
        read_float(30);                                              // 5235
        if (!number_ok != 0) goto L5357;
        if (float_value < (-max_y)) goto L5357;
        if (float_value > max_y) goto L5357;
        target_y = float_value;                                      // 5273
    }
    if (v9 != 77) {
        if (v9 != 82) goto L52B0;
    }
    if (axes_type == 3) {
        v7 = 82;                                                     // 5298
        limit_low = min_r;                                           // 52A2
        limit_high = max_r;                                          // 52AD
    }
L52B0:
    lcd_goto(17, v7);                                            // 52BE
    lcd_text_at(36, "     ");                                    // 52CD
    read_float(36);                                              // 52D7
    if (!number_ok != 0) {
        target_zr = pos_zr;                                          // 52EB
    } else {
        if (float_value < limit_low) {
            lcd_goto(1, 80);                                             // 530F
        } else {
            if (float_value > limit_high) {
                lcd_goto(1, 81);                                             // 5330
            } else {
                lcd_goto(1, 82);                                             // 5342
                target_zr = float_value;                                     // 534A
                v5 = 1;                                                      // 534F
            }
        }
    }
L5357:
    if (v5 != 0) {
        counts_to_position();                                        // 5362
        lcd_clear();                                                 // 5365
        if (axes_type > 1) {
            axis_wanted_r = 1;                                           // 5377
        }
        if (v9 == 77) {
            move_x = (target_x - backlash_xy);                           // 5395
            move_y = (target_y - backlash_xy);                           // 53A8
            if (third_axis_type == 2) {
                move_zr = (target_zr - backlash_r);                          // 53C4
            } else {
                move_zr = (target_zr - backlash_z);                          // 53DA
            }
            move_axes(1);                                                // 53E5
        }
        move_x = target_x;                                           // 53EF
        move_y = target_y;                                           // 53FA
        move_zr = target_zr;                                         // 5405
        if (v9 == 77) {
            if (!abort_flag != 0) {
                move_axes(2);                                                // 5426
            }
        }
        if (v9 != 77) {
            move_axes(2);                                                // 543A
        }
        axis_wanted_r = 0;                                           // 5443
    }
    lcd_clear();                                                 // 544A
    empty_routine();                                             // 544D
    return;                                                      // 5455
}

cmd_O_set_xy()   // 5456
{
    v5 = 0;                                                      // 545A
    lcd_clear();                                                 // 545F
    if (third_axis_type == 3) {
        shown_axis = 0;                                              // 546A
    }
    target_x = pos_x;                                            // 5475
    target_y = pos_y;                                            // 5480
    lcd_line1("Enter new XY");                                   // 548D
    read_float(23);                                              // 549D
    if (!number_ok == 0) {
        if (float_value != keep_value_999) {
            if (float_value < set_min_x) goto L554B;
            if (float_value > max_x) goto L554B;
            target_x = float_value;                                      // 54E7
        }
        read_float(30);                                              // 54F4
        if (!number_ok == 0) {
            if (float_value != keep_value_999) {
                if (float_value < set_min_y) goto L554B;
                if (float_value > max_y) goto L554B;
                target_y = float_value;                                      // 553E
            }
            v5 = 1;                                                      // 5543
        }
    }
L554B:
    if (v5 != 0) {
        counts_to_position();                                        // 5556
        v4 = (offset_x + pos_x);                                     // 5568
        offset_x = (v4 - target_x);                                  // 557D
        v4 = (offset_y + pos_y);                                     // 5592
        offset_y = (v4 - target_y);                                  // 55A7
    }
    return lcd_clear_all();                                      // 55AF
}

cmd_e_set_z()   // 55B0
{
    v5 = 0;                                                      // 55B4
    v7 = 32;                                                     // 55B9
    lcd_clear();                                                 // 55BE
    target_zr = pos_zr;                                          // 55C6
    lcd_line1("  Enter new :");                                  // 55D3
    v7 = 90;                                                     // 55DC
    limit_low = min_z;                                           // 55E6
    limit_high = max_z;                                          // 55F1
    lcd_goto(17, v7);                                            // 5602
    read_float(36);                                              // 560C
    if (float_value != keep_value_999) {
        if (float_value < limit_low) goto L565D;
        if (float_value > limit_high) goto L565D;
        if (number_ok != 0) {
            target_zr = float_value;                                     // 5650
        }
    }
    v5 = 1;                                                      // 5655
L565D:
    if (v5 != 0) {
        counts_to_position();                                        // 5668
        v4 = (offset_zr + pos_zr);                                   // 567A
        offset_zr = (v4 - target_zr);                                // 568F
    }
    return lcd_clear_all();                                      // 5697
}

cmd_m_set_r()   // 5698
{
    v5 = 0;                                                      // 569C
    v7 = 32;                                                     // 56A1
    lcd_clear();                                                 // 56A6
    target_zr = pos_zr;                                          // 56AE
    lcd_line1("  Enter new :");                                  // 56BB
    v7 = 82;                                                     // 56C4
    limit_low = min_r;                                           // 56CE
    limit_high = max_r;                                          // 56D9
    lcd_goto(17, v7);                                            // 56EA
    read_float(36);                                              // 56F4
    if (float_value != keep_value_999) {
        if (float_value < limit_low) goto L5745;
        if (float_value > limit_high) goto L5745;
        if (number_ok != 0) {
            target_zr = float_value;                                     // 5738
        }
    }
    v5 = 1;                                                      // 573D
L5745:
    if (v5 != 0) {
        counts_to_position();                                        // 5750
        v4 = (offset_zr + pos_zr);                                   // 5762
        offset_zr = (v4 - target_zr);                                // 5777
    }
    return lcd_clear_all();                                      // 577F
}

cmd_L_backlash_xy()   // 5780
{
    counts_to_position();                                        // 5785
    target_x = pos_x;                                            // 578D
    target_y = pos_y;                                            // 5798
    move_x = (pos_x - backlash_xy);                              // 57AB
    move_y = (pos_y - backlash_xy);                              // 57BE
    move_axes(1);                                                // 57CB
    move_x = target_x;                                           // 57D3
    move_y = target_y;                                           // 57DE
    if (!abort_flag != 0) {
        move_axes(2);                                                // 57F5
    }
    return empty_routine();                                      // 57FC
}

cmd_w_backlash_xyz()   // 57FD
{
    counts_to_position();                                        // 5802
    if (axes_type > 1) {
        axis_wanted_z = 1;                                           // 5814
    }
    target_x = pos_x;                                            // 5820
    target_y = pos_y;                                            // 582B
    target_zr = pos_zr;                                          // 5836
    move_x = (pos_x - backlash_xy);                              // 5849
    move_y = (pos_y - backlash_xy);                              // 585C
    move_zr = (pos_zr - backlash_z);                             // 586F
    move_axes(1);                                                // 587C
    move_x = target_x;                                           // 5884
    move_y = target_y;                                           // 588F
    move_zr = target_zr;                                         // 589A
    if (!abort_flag != 0) {
        move_axes(2);                                                // 58B1
    }
    empty_routine();                                             // 58B6
    axis_wanted_z = 0;                                           // 58BD
    return;                                                      // 58C3
}

cmd_v_backlash_xyr()   // 58C4
{
    counts_to_position();                                        // 58C9
    if (axes_type > 1) {
        axis_wanted_r = 1;                                           // 58DB
    }
    target_x = pos_x;                                            // 58E7
    target_y = pos_y;                                            // 58F2
    target_zr = pos_zr;                                          // 58FD
    move_x = (pos_x - backlash_xy);                              // 5910
    move_y = (pos_y - backlash_xy);                              // 5923
    move_zr = (pos_zr - backlash_r);                             // 5936
    if (move_zr < f_zero) {
        move_zr = (move_zr + full_turn);                             // 5958
    }
    move_axes(1);                                                // 5965
    move_x = target_x;                                           // 596D
    move_y = target_y;                                           // 5978
    move_zr = target_zr;                                         // 5983
    if (!abort_flag != 0) {
        move_axes(2);                                                // 599A
    }
    empty_routine();                                             // 599F
    axis_wanted_r = 0;                                           // 59A6
    return;                                                      // 59AC
}

cmd_x_backlash()   // 59AD
{
    counts_to_position();                                        // 59B2
    target_x = pos_x;                                            // 59BA
    target_y = pos_y;                                            // 59C5
    move_x = (pos_x - backlash_xy);                              // 59D8
    move_y = pos_y;                                              // 59E3
    move_axes(1);                                                // 59F0
    move_x = target_x;                                           // 59F8
    move_y = target_y;                                           // 5A03
    if (!abort_flag != 0) {
        move_axes(2);                                                // 5A1A
    }
    return empty_routine();                                      // 5A21
}

cmd_y_backlash()   // 5A22
{
    counts_to_position();                                        // 5A27
    target_x = pos_x;                                            // 5A2F
    target_y = pos_y;                                            // 5A3A
    move_x = pos_x;                                              // 5A45
    move_y = (pos_y - backlash_xy);                              // 5A58
    move_axes(1);                                                // 5A65
    move_x = target_x;                                           // 5A6D
    move_y = target_y;                                           // 5A78
    if (!abort_flag != 0) {
        move_axes(2);                                                // 5A8F
    }
    return empty_routine();                                      // 5A96
}

cmd_z_backlash()   // 5A97
{
    counts_to_position();                                        // 5A9C
    if (axes_type > 1) {
        axis_wanted_z = 1;                                           // 5AAE
    }
    target_x = pos_x;                                            // 5ABA
    target_y = pos_y;                                            // 5AC5
    target_zr = pos_zr;                                          // 5AD0
    move_x = pos_x;                                              // 5ADB
    move_y = pos_y;                                              // 5AE6
    move_zr = (pos_zr - backlash_z);                             // 5AF9
    move_axes(1);                                                // 5B06
    move_x = target_x;                                           // 5B0E
    move_y = target_y;                                           // 5B19
    move_zr = target_zr;                                         // 5B24
    if (!abort_flag != 0) {
        move_axes(2);                                                // 5B3B
    }
    empty_routine();                                             // 5B40
    axis_wanted_z = 0;                                           // 5B47
    return;                                                      // 5B4D
}

cmd_r_backlash()   // 5B4E
{
    counts_to_position();                                        // 5B53
    if (axes_type > 1) {
        axis_wanted_r = 1;                                           // 5B65
    }
    target_x = pos_x;                                            // 5B71
    target_y = pos_y;                                            // 5B7C
    target_zr = pos_zr;                                          // 5B87
    move_x = pos_x;                                              // 5B92
    move_y = pos_y;                                              // 5B9D
    move_zr = (pos_zr - backlash_r);                             // 5BB0
    move_axes(1);                                                // 5BBD
    move_x = target_x;                                           // 5BC5
    move_y = target_y;                                           // 5BD0
    move_zr = target_zr;                                         // 5BDB
    if (!abort_flag != 0) {
        move_axes(2);                                                // 5BF2
    }
    empty_routine();                                             // 5BF7
    axis_wanted_r = 0;                                           // 5BFE
    return;                                                      // 5C04
}

menu_read_value(arg1, arg2, arg3)   // 5C05
{
L5C0D:
    lcd_blank_line2();                                           // 5C10
    lcd_line2(arg1);                                             // 5C19
    display_integer = *arg2;                                     // 5C1C
    lcd_show_int5(36);                                           // 5C29
    read_integer(36);                                            // 5C33
    if (!number_ok == 0) {
        if (number_ok == 0) goto L5C0D;
        if (int_value > arg3) goto L5C0D;
        *arg2 = int_value;                                           // 5C5C
    }
    return lcd_blank_line2();                                    // 5C6B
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
        column_shift_x = 3;                                          // 5CF7
        column_shift_y = 4;                                          // 5CFD
    } else {
        column_shift_y = 0;                                          // 5D06
        column_shift_x = column_shift_y;                             // 5D0C
    }
    return;                                                      // 5D11
}

menu2_xy_speed()   // 5D12
{
    lcd_clear();                                                 // 5D17
    lcd_line1("XY Speed");                                       // 5D21
    v2 = &speed_max_x;                                           // 5D24
    menu_read_value("Speed max", v2, 255);                       // 5D39
    v2 = &ramp_up_x;                                             // 5D3C
    menu_read_value("Ramp-up  ", v2, 50);                        // 5D53
    speed_max_y = speed_max_x;                                   // 5D56
    ramp_up_y = ramp_up_x;                                       // 5D5C
    v2 = &speed_min;                                             // 5D62
    menu_read_value("Speed min", v2, 50);                        // 5D79
    v2 = &slow_down_slope;                                       // 5D7C
    return menu_read_value("Ramp down ", v2, 1000);              // 5D93
}

menu7_zr_speed()   // 5D94
{
    lcd_clear();                                                 // 5D99
    if (axes_type == 2) {
        lcd_line1("Z drive speed");                                  // 5DAE
        v2 = &speed_max_z;                                           // 5DB1
        menu_read_value("Z speed max", v2, 255);                     // 5DC6
        v2 = &ramp_up_zr;                                            // 5DC9
        menu_read_value("Z ramp-up  ", v2, 50);                      // 5DDE
    }
    if (axes_type == 3) {
        lcd_line1("R drive speed");                                  // 5DF5
        v2 = &speed_max_r;                                           // 5DF8
        menu_read_value("R speed max", v2, 255);                     // 5E0D
        v2 = &ramp_up_r;                                             // 5E10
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
        lcd_goto(1, AXIS_LETTERS[v6*2]);                             // 5E83
        display_float = *(((v6*2)*2) + &soft_min);                   // 5E91
        lcd_show_float(14);                                          // 5E9E
        lcd_line2("New value ?");                                    // 5EA8
        read_float(34);                                              // 5EB2
        if (number_ok != 0) {
            if (float_value > set_min_x) {
                *(((v6*2)*2) + &soft_min) = float_value;                     // 5ED8
            }
        }
        lcd_clear();                                                 // 5EDE
        lcd_line1("  Limit Max");                                    // 5EE8
        lcd_goto(1, AXIS_LETTERS[v6*2]);                             // 5EFE
        display_float = *(((v6*2)*2) + &soft_max);                   // 5F0C
        lcd_show_float(14);                                          // 5F19
        lcd_line2("New value ?");                                    // 5F23
        read_float(34);                                              // 5F2D
        if (number_ok != 0) {
            if (float_value < max_x) {
                *(((v6*2)*2) + &soft_max) = float_value;                     // 5F53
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
    display_float = backlash_xy;                                 // 5F82
    lcd_show_float(14);                                          // 5F8F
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
        display_float = backlash_z;                                  // 5FEE
        lcd_show_float(14);                                          // 5FFB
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
        display_float = backlash_r;                                  // 605A
        lcd_show_float(14);                                          // 6067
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
    lcd_text_at(17, OFF_ON_TEXTS[((int)automag_on)*2]);          // 61C8
    lcd_text_at(22, "1=on 0=off");                               // 61D7
    wait_key_at(38);                                             // 61E1
    if (command != '0') {
        if (command != '1') goto L6222;
    }
    automag_on = command - 48;                                   // 61F8
    lcd_blank_line2();                                           // 61FE
    lcd_text_at(17, OFF_ON_TEXTS[((int)automag_on)*2]);          // 6218
    delay(10000);                                                // 6220
L6222:
    return lcd_clear();                                          // 6227
}

menu8_baud()   // 6228
{
    lcd_clear();                                                 // 622D
    lcd_line1("Baud rate :");                                    // 6237
    display_integer = BAUD_RATES[((int)baud_index)*2];           // 6245
    lcd_show_int5(13);                                           // 6252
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
        v2 = BAUD_RATES[v4*2];                                       // 628C
        if (int_value != v2) goto L6278;
        ACIA_CONTROL = (char)(16 + v4);                              // 629F
        baud_index = (char)v4;                                       // 62A6
    }
    if (number_ok != 0) {
        if (v4 == 16) {
            lcd_line2("Invalid baud rate");                              // 62CC
            delay(30000);                                                // 62D4
        }
    }
    return lcd_clear_all();                                      // 62DB
}

defaults_full()   // 62DC
{
    ramp_up_x = 10;                                              // 62E1
    ramp_up_y = 10;                                              // 62E7
    ramp_up_zr = 10;                                             // 62ED
    speed_min = 5;                                               // 62F3
    slow_down_slope = 200;                                       // 62F9
    exchange_r = f_zero;                                         // 6304
    v2 = &mm_per_count_x;                                        // 630A
    f_from_text(v2, "0.00025");                                  // 631A
    v2 = &mm_per_count_y;                                        // 631D
    f_from_text(v2, "0.00025");                                  // 632D
    v2 = &mm_per_count_z;                                        // 6330
    f_from_text(v2, "0.0001");                                   // 6340
    v2 = &r_factor;                                              // 6343
    f_from_text(v2, "8");                                        // 6353
    v2 = &exchange_x;                                            // 6356
    f_from_text(v2, "40");                                       // 6366
    v2 = &exchange_y;                                            // 6369
    f_from_text(v2, "20");                                       // 6379
    v2 = &exchange_z;                                            // 637C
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
    never_read_119A = 0;                                         // 63DF
    invert_x = 1;                                                // 63E4
    never_read_119B = 0;                                         // 63E9
    invert_y = 1;                                                // 63EE
    never_read_119C = 1;                                         // 63F3
    invert_z = 1;                                                // 63F8
    never_read_119D = 1;                                         // 63FD
    invert_r = 1;                                                // 6402
    offset_x = f_zero;                                           // 640D
    offset_y = f_zero;                                           // 6418
    offset_zr = f_zero;                                          // 6423
    v4 = 1;                                                      // 6429
    while (v4 <= 5) {
        *(((v4*2)*2) + &soft_max) = max_x;                           // 6450
        *(((v4*2)*2) + &soft_min) = set_min_x;                       // 6461
        v4 = v4 + 1;                                                 // 643D
    }
    v4 = 0;                                                      // 646A
    while (v4 < 100) {
        *(((v4*2)*2) + &never_read_store_x) = f_zero;                // 6491
        *(((v4*2)*2) + &never_read_store_y) = f_zero;                // 64A2
        *(((v4*2)*2) + &never_read_store_z) = f_zero;                // 64B3
        v4 = v4 + 1;                                                 // 647E
    }
    load_tolerance_texts();                                      // 64BC
    return lcd_clear_all();                                      // 64C1
}

defaults()   // 64C2
{
    ramp_up_x = 10;                                              // 64C7
    ramp_up_y = 10;                                              // 64CD
    ramp_up_zr = 10;                                             // 64D3
    speed_min = 5;                                               // 64D9
    slow_down_slope = 200;                                       // 64DF
    exchange_r = f_zero;                                         // 64EA
    v2 = &mm_per_count_x;                                        // 64F0
    f_from_text(v2, "0.00025");                                  // 6500
    v2 = &mm_per_count_y;                                        // 6503
    f_from_text(v2, "0.00025");                                  // 6513
    v2 = &mm_per_count_z;                                        // 6516
    f_from_text(v2, "0.0001");                                   // 6526
    v2 = &r_factor;                                              // 6529
    f_from_text(v2, "8");                                        // 6539
    v2 = &exchange_x;                                            // 653C
    f_from_text(v2, "40");                                       // 654C
    v2 = &exchange_y;                                            // 654F
    f_from_text(v2, "20");                                       // 655F
    v2 = &exchange_z;                                            // 6562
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
    never_read_119A = 0;                                         // 65C5
    invert_x = 1;                                                // 65CA
    never_read_119B = 0;                                         // 65CF
    invert_y = 1;                                                // 65D4
    never_read_119C = 1;                                         // 65D9
    invert_z = 1;                                                // 65DE
    never_read_119D = 1;                                         // 65E3
    invert_r = 0;                                                // 65E8
    v4 = 1;                                                      // 65EE
    while (v4 <= 5) {
        *(((v4*2)*2) + &soft_max) = max_x;                           // 6615
        *(((v4*2)*2) + &soft_min) = set_min_x;                       // 6626
        v4 = v4 + 1;                                                 // 6602
    }
    load_tolerance_texts();                                      // 662F
    return lcd_clear_all();                                      // 6634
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
    never_read_1178 = 0;                                         // 6659
    lcd_clear();                                                 // 665F
    lcd_goto(1, 30);                                             // 666E
    lcd_text_at(8, "CAL");                                       // 667D
    lcd_goto(20, 29);                                            // 668C
    lcd_menu(&MENU_TEXT);                                        // 6696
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
    power_toggle = power_toggle ^ 1;                             // 66D1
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
    return lcd_clear_all();                                      // 6712
}

unused_random_number()   // 6713
{
    unused_random_step(&random_seed_hi);                         // 671F
    v6 = random_seed_lo;                                         // 6722
    v6 = v6 & 32767;                                             // 672F
    display_float = ((float)v6);                                 // 6739
    random_result = (display_float / f_32768);                   // 674C
    return;                                                      // 6751
}

serial_init()   // 6752
{
    <>$0001> = 1;                                                // 6756
    <>$0000> = 0;                                                // 675B
    ACIA_STATUS = 1;                                             // 6760
    ACIA_COMMAND = 9;                                            // 6765
    ACIA_CONTROL = 16 + baud_index;                              // 676D
    return;                                                      // 6772
}

check_byte_range(arg1, arg2)   // 6773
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
    last_key = 57;                                               // 67A6
    never_read_1125 = 0;                                         // 67AB
    never_read_move_active = 0;                                  // 67B0
    never_read_1131 = 0;                                         // 67B5
    never_read_rx_mask = 2047;                                   // 67BB
    speed_zr = 0;                                                // 67C1
    speed_y = speed_zr;                                          // 67C7
    speed_x = speed_y;                                           // 67CA
    number_ok = 0;                                               // 67CF
    automag_on = 1;                                              // 67D4
    tolerance_set2 = 0;                                          // 67D9
    never_read_2D1C = 0;                                         // 67DE
    dir_x = 0;                                                   // 67E3
    dir_y = 0;                                                   // 67E8
    dir_zr = 0;                                                  // 67ED
    never_read_1113 = 0;                                         // 67F2
    never_read_1115 = 0;                                         // 67F7
    never_read_1127 = 0;                                         // 67FC
    move_running_display = 0;                                    // 6801
    never_read_110C = 0;                                         // 6806
    never_read_2D71 = 0;                                         // 680B
    mask_sw_x_neg = 1;                                           // 6810
    mask_sw_x_pos = 2;                                           // 6815
    mask_sw_y_neg = 4;                                           // 681A
    mask_sw_y_pos = 8;                                           // 681F
    mask_sw_z_neg = 16;                                          // 6824
    mask_sw_z_pos = 32;                                          // 6829
    rx_write_index = 0;                                          // 682F
    rx_read_index = 0;                                           // 6835
    never_read_111E = 1;                                         // 683A
    never_read_11DA = 0;                                         // 6840
    never_read_11DC = 0;                                         // 6846
    never_read_11DE = 0;                                         // 684C
    cr_received = 0;                                             // 6851
    never_read_112E = 1;                                         // 6856
    never_read_1120 = 1;                                         // 685B
    never_read_111F = 1;                                         // 6860
    never_read_112B = 2;                                         // 6865
    shown_axis = 0;                                              // 686A
    enc_turns_x = 0;                                             // 6870
    enc_now_x = 0;                                               // 6876
    enc_before_x = 0;                                            // 687C
    enc_turns_y = 0;                                             // 6882
    enc_now_y = 0;                                               // 6888
    enc_before_y = 0;                                            // 688E
    enc_turns_zr = 0;                                            // 6894
    enc_now_zr = 0;                                              // 689A
    enc_before_zr = 0;                                           // 68A0
    never_read_11C2 = 0;                                         // 68A6
    never_read_11C4 = 0;                                         // 68AC
    never_read_11C6 = 0;                                         // 68B2
    never_read_11C8 = 0;                                         // 68B8
    never_read_11CA = 0;                                         // 68BE
    never_read_11CC = 0;                                         // 68C4
    control_copy = 0;                                            // 68C9
    CONTROL = control_copy;                                      // 68CF
    if (extra_board_fitted != 0) {
        if (third_axis_type == 3) {
            control2_copy = 0;                                           // 68E6
            CONTROL_2 = control2_copy;                                   // 68EC
        }
    }
    never_read_1179 = 0;                                         // 68F1
    never_read_drive_on = 0;                                     // 68F6
    xy_range = 3;                                                // 68FB
    automag_range = 3;                                           // 6901
    start_speed = 4;                                             // 6907
    show_4_decimals = 0;                                         // 690C
    baud_index = 15;                                             // 6911
    power_toggle = 0;                                            // 6916
    never_read_1187 = 0;                                         // 691B
    never_read_118D = 0;                                         // 6920
    no_blink = 0;                                                // 6925
    blink_counter = 0;                                           // 692B
    random_seed_hi = &g_2B67;                                    // 6936
    random_seed_lo = 12345;                                      // 6942
    never_read_2D92 = 0;                                         // 6949
    never_read_2DCF = 1;                                         // 694F
    never_read_2DD1 = 2;                                         // 6955
    never_read_2DD5 = 1;                                         // 695B
    never_read_2DD3 = never_read_2DD5;                           // 6961
    never_read_2DD7 = 0;                                         // 6967
    never_read_2DDD = 10;                                        // 696D
    never_read_2DDF = 5;                                         // 6973
    never_read_2DE1 = 5;                                         // 6979
    never_read_2DE3 = 22;                                        // 697F
    hide_third_axis_name = 0;                                    // 6985
    lcd_mark_argument = 3;                                       // 698B
    zr_percent = 175;                                            // 6991
    zr_range = 2;                                                // 6997
    v4 = 1;                                                      // 699D
    while (v4 <= 2) {
        *(v4 + &axis_wanted) = 1;                                    // 69BF
        v4 = v4 + 1;                                                 // 69B1
    }
    v4 = 3;                                                      // 69C9
    while (v4 <= 5) {
        *(v4 + &axis_wanted) = 0;                                    // 69EB
        v4 = v4 + 1;                                                 // 69DD
    }
    v4 = 0;                                                      // 69F5
    while (v4 < 64) {
        *(v4 + &never_read_2D1F) = 0;                                // 6A17
        v4 = v4 + 1;                                                 // 6A09
    }
    if (stage_model_number == 7) {
        special_type7 = 1;                                           // 6A2B
    } else {
        special_type7 = 0;                                           // 6A33
    }
    if (stage_model_number == 8) {
        special_type8 = 1;                                           // 6A43
    } else {
        special_type8 = 0;                                           // 6A4B
    }
    if (stage_model_number == 10) {
        special_type10 = 1;                                          // 6A5B
    } else {
        special_type10 = 0;                                          // 6A63
    }
    if (special_type7 != 0) {
        power_toggle = 1;                                            // 6A71
    }
    v2 = &never_read_2D6B;                                       // 6A77
    check_byte_range(v2, 40);                                    // 6A89
    v2 = &never_read_2D6D;                                       // 6A8C
    check_byte_range(v2, 40);                                    // 6A9E
    v2 = &speed_max_x;                                           // 6AA1
    check_byte_range(v2, 150);                                   // 6AB1
    v2 = &speed_max_y;                                           // 6AB4
    check_byte_range(v2, 150);                                   // 6AC4
    v2 = &never_read_2D5F;                                       // 6AC7
    check_byte_range(v2, 60);                                    // 6AD9
    v2 = &never_read_2D63;                                       // 6ADC
    check_byte_range(v2, 255);                                   // 6AEC
    v2 = &never_read_2D61;                                       // 6AEF
    check_byte_range(v2, 60);                                    // 6B01
    v2 = &never_read_2D65;                                       // 6B04
    check_byte_range(v2, 255);                                   // 6B14
    v2 = &never_read_2DBF;                                       // 6B17
    check_byte_range(v2, 100);                                   // 6B29
    v2 = &never_read_2DC1;                                       // 6B2C
    check_byte_range(v2, 100);                                   // 6B3E
    v2 = &never_read_2DC3;                                       // 6B41
    return check_byte_range(v2, 100);                            // 6B55
}

irq_empty()   // 6B56
{
L310C:
    pull x;                                                      // 310C
    asm("stx $02");                                              // 310E
    pull x;                                                      // 3110
    asm("stx $00");                                              // 3112
    return_from_interrupt;                                       // 3114
    save_temporaries();                                          // 6B5D
    goto L310C;
}

read_encoders()   // 6B60
{
    enc_now_x = ENC_X_HI;                                        // 6B65
    if ((enc_now_x - enc_before_x) < -2000) {
        enc_turns_x = enc_turns_x + 1;                               // 6B79
    }
    if ((enc_now_x - enc_before_x) > 2000) {
        enc_turns_x = enc_turns_x - 1;                               // 6B90
    }
    enc_before_x = enc_now_x;                                    // 6B96
    enc_now_y = ENC_Y_HI;                                        // 6B9C
    if ((enc_now_y - enc_before_y) < -2000) {
        enc_turns_y = enc_turns_y + 1;                               // 6BB0
    }
    if ((enc_now_y - enc_before_y) > 2000) {
        enc_turns_y = enc_turns_y - 1;                               // 6BC7
    }
    enc_before_y = enc_now_y;                                    // 6BCD
    enc_now_zr = ENC_ZR_HI;                                      // 6BD3
    if ((enc_now_zr - enc_before_zr) < -2000) {
        enc_turns_zr = enc_turns_zr + 1;                             // 6BE7
    }
    if ((enc_now_zr - enc_before_zr) > 2000) {
        enc_turns_zr = enc_turns_zr - 1;                             // 6BFE
    }
    enc_before_zr = enc_now_zr;                                  // 6C04
    random_seed_hi = random_seed_hi + 1;                         // 6C11
    random_seed_lo = random_seed_lo - 1;                         // 6C1F
    return 11664;                                                // 6C25
}

unused_stop_and_flag()   // 6C26
{
    stop_all();                                                  // 6C2B
    never_read_2D1C = 1;                                         // 6C2D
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
    never_read_drive_on = arg1;                                  // 6C60
    return;                                                      // 6C65
}

encoder_clear()   // 6C66
{
    control_copy = control_copy & 127;                           // 6C71
    CONTROL = control_copy & 127;                                // 6C74
    delay(100);                                                  // 6C81
    control_copy = control_copy | (-128);                        // 6C8A
    CONTROL = control_copy | (-128);                             // 6C8D
    enc_turns_x = 0;                                             // 6C93
    enc_now_x = 0;                                               // 6C99
    enc_before_x = 0;                                            // 6C9F
    enc_turns_y = 0;                                             // 6CA5
    enc_now_y = 0;                                               // 6CAB
    enc_before_y = 0;                                            // 6CB1
    enc_turns_zr = 0;                                            // 6CB7
    enc_now_zr = 0;                                              // 6CBD
    enc_before_zr = 0;                                           // 6CC3
    return;                                                      // 6CC8
}

empty_routine()   // 6CC9
{
    return;                                                      // 6CCD
}

lcd_clear_all()   // 6CCE
{
    lcd_clear();                                                 // 6CD3
    return empty_routine();                                      // 6CD8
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
            v4 = &never_read_range_text;                                 // 6D5A
            f_from_text(v4, RANGE_TEXTS[((int)xy_range)*2]);             // 6D75
            goto L6DC1;
        }
    }
    v4 = control_copy & (-97);                                   // 6D81
    v3 = RANGE_BITS[(int)xy_range];                              // 6D8F
    control_copy = v4 + v3;                                      // 6D95
    if (arg1 == 2) {
        control_copy = control_copy | 8;                             // 6DA9
    } else {
        control_copy = control_copy & (-9);                          // 6DB8
    }
    CONTROL = control_copy;                                      // 6DBE
L6DC1:
    return empty_routine();                                      // 6DC6
}

cmd_P_xy_range()   // 6DC7
{
    lcd_clear();                                                 // 6DCC
    lcd_line1("  SPEED RANGE  1..3");                            // 6DD6
    wait_key();                                                  // 6DD9
    if (command >= '1') {
        if (command <= '3') {
            v4 = &never_read_range_text;                                 // 6DEE
            f_from_text(v4, RANGE_TEXTS[((int)(command - 48))*2]);       // 6E09
        }
    }
    xy_range = command - 48;                                     // 6E10
    if (!automag_on != 0) {
        xy_speed_range(command - 48);                                // 6E29
    }
    lcd_blank_line1();                                           // 6E2E
    return empty_routine();                                      // 6E33
}

cmd_d_z_range()   // 6E34
{
    lcd_clear();                                                 // 6E39
    lcd_line1(" ZSPEED RANGE  1..3");                            // 6E43
    wait_key();                                                  // 6E46
    if (command >= '1') {
        if (command <= '3') {
            zr_percent = Z_PERCENT[((int)(command - 49))*2];             // 6E68
        }
    }
    return lcd_blank_line1();                                    // 6E70
}

cmd_l_r_range()   // 6E71
{
    lcd_clear();                                                 // 6E76
    lcd_line1(" RSPEED RANGE  1..3");                            // 6E80
    wait_key();                                                  // 6E83
    if (command >= '1') {
        if (command <= '3') {
            zr_percent = R_PERCENT[((int)(command - 49))*2];             // 6EA5
        }
    }
    zr_range = (int)(command - 48);                              // 6EB0
    if (zr_range == 1) {
        control_copy = control_copy | 8;                             // 6EC4
    } else {
        control_copy = control_copy & (-9);                          // 6ED3
    }
    CONTROL = control_copy;                                      // 6ED9
    return lcd_blank_line1();                                    // 6EE1
}

counts_to_position()   // 6EE2
{
    v4 = ((((float)enc_turns_x)) * counts_per_turn);             // 6EF9
    work_float = (v4 + (((float)enc_now_x)));                    // 6F11
    raw_x = (work_float * mm_per_count_x);                       // 6F24
    v4 = ((((float)enc_turns_y)) * counts_per_turn);             // 6F3C
    work_float = (v4 + (((float)enc_now_y)));                    // 6F54
    raw_y = (work_float * mm_per_count_y);                       // 6F67
    v4 = ((((float)enc_turns_zr)) * counts_per_turn);            // 6F7F
    work_float = (v4 + (((float)enc_now_zr)));                   // 6F97
    raw_zr = (work_float * mm_per_count_z);                      // 6FAA
    if (invert_x != 0) {
        raw_x = (-raw_x);                                            // 6FC1
    }
    if (invert_y != 0) {
        raw_y = (-raw_y);                                            // 6FD8
    }
    if (invert_z != 0) {
        raw_zr = (-raw_zr);                                          // 6FEF
    }
    if (third_axis_type == 2) {
        v4 = ((((float)enc_turns_zr)) * counts_per_turn);            // 7010
        work_float = (v4 + (((float)enc_now_zr)));                   // 7028
        if (invert_r != 0) {
            work_float = (-work_float);                                  // 703F
        }
        v4 = (work_float * degree_step);                             // 7054
        raw_zr = (v4 / r_factor);                                    // 7069
    }
    pos_x = (raw_x - offset_x);                                  // 707C
    pos_y = (raw_y - offset_y);                                  // 708F
    pos_zr = (raw_zr - offset_zr);                               // 70A2
    if (third_axis_type == 2) {
        while (pos_zr > full_turn) {
            pos_zr = (pos_zr - full_turn);                               // 70CD
        }
        while (pos_zr < f_zero) {
            pos_zr = (pos_zr + full_turn);                               // 70F2
        }
    }
    return;                                                      // 70FA
}

show_position()   // 70FB
{
    if (show_4_decimals != 0) {
        f_to_text(8, 4);                                             // 7115
    } else {
        if (special_type10 != 0) {
            f_to_text(8, 3);                                             // 7130
        } else {
            f_to_text(7, 3);                                             // 7140
        }
    }
    if (pos_x > near_ten_low) {
        if (pos_x < near_ten_high) {
            text_ten_3_decimals();                                       // 7163
            lcd_text_at(21 + column_shift_x);                            // 7170
            goto L718B;
        }
    }
    display_float = pos_x;                                       // 717B
    lcd_show_float(21 + column_shift_x);                         // 7189
L718B:
    if (pos_y > near_ten_low) {
        if (pos_y < near_ten_high) {
            text_ten_3_decimals();                                       // 71AC
            lcd_text_at(28 + column_shift_x);                            // 71B9
            goto L71D4;
        }
    }
    display_float = pos_y;                                       // 71C4
    lcd_show_float(28 + column_shift_y);                         // 71D2
L71D4:
    if (!keep_3_decimals != 0) {
        f_to_text(5, 1);                                             // 71ED
    }
    if (axes_type >= 2) {
        display_float = pos_zr;                                      // 7202
        if (!hide_third_axis_name != 0) {
            if (axes_type >= 5) {
                if ((int)shown_axis != 0) {
                    if ((int)shown_axis == 1) goto L7268;
                    if ((int)shown_axis == 2) goto L729E;
                    if ((int)shown_axis == 3) goto L72BB;
                    goto L72D8;
                }
                display_float = pos_zr;                                      // 7253
                lcd_text_at(19, "Z");                                        // 7265
                goto L72D8;
            L7268:
                if (axes_type == 7) {
                    display_float = pos_zr;                                      // 727B
                } else {
                    display_float = pos_r_second;                                // 7289
                }
                lcd_text_at(19, "R");                                        // 729B
                goto L72D8;
            L729E:
                display_float = pos_axis5;                                   // 72A6
                lcd_text_at(19, "T");                                        // 72B8
                goto L72D8;
            L72BB:
                display_float = pos_fz;                                      // 72C3
                lcd_text_at(18, "FZ");                                       // 72D5
            }
        }
    L72D8:
        lcd_show_float(36);                                          // 72E0
    }
    if (move_running_display != 0) {
        blink_counter = blink_counter + 1;                           // 72F1
        if (!no_blink != 0) {
            if (blink_counter == 4) {
                lcd_text_at(1, "    ");                                      // 7318
            }
        }
        if (blink_counter != 8) goto L7337;
        blink_counter = 0;                                           // 7328
        empty_routine();                                             // 732B
    } else {
        blink_counter = 0;                                           // 7334
    }
L7337:
    return;                                                      // 7339
}

show_position_all()   // 733A
{
    counts_to_position();                                        // 733F
    return show_position();                                      // 7344
}

unused_show_other_position()   // 7345
{
    if (special_type10 != 0) {
        f_to_text(8, 3);                                             // 735F
    } else {
        f_to_text(7, 3);                                             // 736F
    }
    display_float = other_x;                                     // 7379
    lcd_show_float(21 + column_shift_x);                         // 7389
    display_float = other_y;                                     // 7391
    lcd_show_float(28 + column_shift_y);                         // 73A1
    if (!keep_3_decimals != 0) {
        f_to_text(5, 1);                                             // 73BA
    }
    if (axes_type >= 2) {
        display_float = other_zr;                                    // 73CF
        lcd_show_float(36);                                          // 73DA
    }
    return;                                                      // 73DE
}

load_tolerance_texts()   // 73DF
{
    if (tolerance_set2 != 0) {
        v6 = 0;                                                      // 73ED
    L73EF:
        if (v6 >= 4) goto L7511;
        goto L7406;
    L73FC:
        v6 = v6 + 1;                                                 // 7401
        goto L73EF;
    L7406:
        v4 = (v6 * 10) + &tolerance_texts;                           // 7413
        text_copy(v4, TOLERANCE_SET2[v6*2]);                         // 742A
        goto L73FC;
    }
    if (special_type7 != 0) {
        v6 = 0;                                                      // 743C
    L743E:
        if (v6 >= 4) goto L7511;
        goto L7455;
    L744B:
        v6 = v6 + 1;                                                 // 7450
        goto L743E;
    L7455:
        v4 = (v6 * 10) + &tolerance_texts;                           // 7462
        text_copy(v4, TOLERANCE_TYPE7[v6*2]);                        // 7479
        goto L744B;
    }
    if (special_type8 != 0) {
        v6 = 0;                                                      // 748B
    L748D:
        if (v6 >= 4) goto L7511;
        goto L74A4;
    L749A:
        v6 = v6 + 1;                                                 // 749F
        goto L748D;
    L74A4:
        v4 = (v6 * 10) + &tolerance_texts;                           // 74B1
        text_copy(v4, TOLERANCE_TYPE8[v6*2]);                        // 74C8
        goto L749A;
    }
    v6 = 0;                                                      // 74D1
    while (v6 < 4) {
        v4 = (v6 * 10) + &tolerance_texts;                           // 74F7
        text_copy(v4, TOLERANCE_NORMAL[v6*2]);                       // 750E
        v6 = v6 + 1;                                                 // 74E5
    }
L7511:
    return;                                                      // 7513
}

move_axes(arg1)   // 7514
{
    never_read_move_active = 1;                                  // 7519
    v31 = 0;                                                     // 751F
    v55 = type8_pulse_speed;                                     // 7525
    v57 = 2;                                                     // 752A
    v59 = 30;                                                    // 752F
    v9 = 0;                                                      // 7533
    v8 = v9;                                                     // 7539
    v7 = v9;                                                     // 753C
    v6 = v9;                                                     // 753F
    v5 = v9;                                                     // 7542
    v41 = slow_down_slope;                                       // 7548
    v39 = v41;                                                   // 754B
    v37 = v39;                                                   // 754E
    v35 = v37;                                                   // 7551
    v33 = v35;                                                   // 7554
    if (special_type8 != 0) {
        v39 = 30;                                                    // 7563
    }
    v4 = ((((float)v33)) * mm_per_count_reference);              // 757B
    work_float = (v4 / mm_per_count_x);                          // 7590
    v33 = (int)*D;                                               // 7596
    v4 = ((((float)v35)) * mm_per_count_reference);              // 75AE
    work_float = (v4 / mm_per_count_y);                          // 75C3
    v35 = (int)*D;                                               // 75C9
    v4 = ((((float)v37)) * mm_per_count_reference);              // 75E1
    work_float = (v4 / mm_per_count_z);                          // 75F6
    v37 = (int)*D;                                               // 75FC
    if (arg1 == 1) {
        if (third_axis_type == 1) {
            shown_axis = 0;                                              // 7615
        }
    }
    v27 = start_speed;                                           // 761B
    v25 = v27;                                                   // 761E
    v23 = v25;                                                   // 7621
    v21 = v23;                                                   // 7624
    v19 = v21;                                                   // 7627
    v29 = (int)xy_range;                                         // 7630
    move_running_display = 1;                                    // 7635
    drive_enable(1);                                             // 7641
    abort_flag = 0;                                              // 7643
    never_read_2D1C = 0;                                         // 7648
    v4 = &tolerance_text_value;                                  // 764E
    f_from_text(v4, (0 * 10) + &tolerance_texts);                // 766B
    tolerance_x = tolerance_text_value;                          // 7673
    tolerance_y = tolerance_text_value;                          // 767E
    tolerance_zr = tolerance_text_value;                         // 7689
    if (move_x > f_zero) {
        move_x = (move_x + tolerance_x);                             // 76AB
    } else {
        move_x = (move_x - tolerance_x);                             // 76C1
    }
    if (move_y > f_zero) {
        move_y = (move_y + tolerance_y);                             // 76E3
    } else {
        move_y = (move_y - tolerance_y);                             // 76F9
    }
    if (move_zr > f_zero) {
        move_zr = (move_zr + tolerance_text_value);                  // 771B
    } else {
        move_zr = (move_zr - tolerance_text_value);                  // 7731
    }
    if (third_axis_type == 2) {
        move_zr = (move_zr + r_target_shift);                        // 774D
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
    if (special_type7 != 0) {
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
        v4 = &tolerance_text_value;                                  // 77D5
        f_from_text(v4, (v11 * 10) + &tolerance_texts);              // 77F2
        tolerance_x = tolerance_text_value;                          // 77FA
        tolerance_y = tolerance_text_value;                          // 7805
        tolerance_zr = tolerance_text_value;                         // 7810
        v51 = speed_min;                                             // 7816
        v49 = v51;                                                   // 7818
        v47 = v49;                                                   // 781A
        v45 = v47;                                                   // 781C
        v43 = v45;                                                   // 781E
        if (special_type8 != 0) {
            if (v11 == 2) {
                v51 = type8_min_speed;                                       // 7838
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
            v4 = (tolerance_text_value * mm_per_count_x);                // 789E
            tolerance_x = (v4 / mm_per_count_reference);                 // 78B3
            v4 = (tolerance_text_value * mm_per_count_y);                // 78C8
            tolerance_y = (v4 / mm_per_count_reference);                 // 78DD
            v4 = (tolerance_text_value * mm_per_count_z);                // 78F2
            tolerance_zr = (v4 / mm_per_count_reference);                // 7907
        }
        if (axes_type != 4) {
            if (third_axis_type != 2) goto L793B;
        }
        v4 = &tolerance_zr;                                          // 7921
        f_from_text(v4, TOLERANCE_R[v11*2]);                         // 7939
    L793B:
        if (axes_type == 4) {
            v4 = (tolerance_zr / f_two);                                 // 7958
            tolerance_zr = (v4 / f_two);                                 // 796D
        }
        if (third_axis_type == 3) {
            v4 = &tolerance_r_second;                                    // 797C
            f_from_text(v4, TOLERANCE_R[v11*2]);                         // 7994
        }
        if (extra_board_fitted != 0) {
            v4 = (tolerance_r_second / f_two);                           // 79B1
            tolerance_axis5 = (v4 / f_two);                              // 79C6
        }
        v53 = speed_max_axis5;                                       // 79CC
        xy_speed_range((char)v11);                                   // 79D8
    L79E0:
        v31 = v31 + 1;                                               // 79E6
        pos_before_x = pos_x;                                        // 79F1
        pos_before_y = pos_y;                                        // 79FC
        pos_before_zr = pos_zr;                                      // 7A07
        pos_before_r_second = pos_r_second;                          // 7A12
        pos_before_axis5 = pos_axis5;                                // 7A1D
        counts_to_position();                                        // 7A23
        distance_x = (move_x - pos_x);                               // 7A33
        v5 = 1;                                                      // 7A38
        if (invert_x != 0) {
            v5 = -v5;                                                    // 7A48
        }
        if (distance_x < f_zero) {
            distance_x = (-distance_x);                                  // 7A65
            v5 = -v5;                                                    // 7A6C
        }
        if (distance_x > f_ten) {
            distance_x = f_ten;                                          // 7A86
        }
        if (distance_x > tolerance_x) {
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
            v17 = (int)((distance_x * (((float)v33))));                  // 7AE8
            if (v11 == 2) {
                v17 = v17 * 10;                                              // 7B01
            }
            if (v11 == 3) {
                if (pos_x == pos_before_x) {
                    v19 = start_speed;                                           // 7B21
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
                v19 = v19 + ramp_up_x;                                       // 7B5D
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
        distance_y = (move_y - pos_y);                               // 7BC0
        v6 = 1;                                                      // 7BC5
        if (invert_y != 0) {
            v6 = -v6;                                                    // 7BD5
        }
        if (distance_y < f_zero) {
            distance_y = (-distance_y);                                  // 7BF2
            v6 = -v6;                                                    // 7BF9
        }
        if (distance_y > f_ten) {
            distance_y = f_ten;                                          // 7C13
        }
        if (distance_y > tolerance_y) {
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
            v17 = (int)((distance_y * (((float)v35))));                  // 7C75
            if (v11 == 2) {
                v17 = v17 * 10;                                              // 7C8E
            }
            if (v11 == 3) {
                if (pos_y == pos_before_y) {
                    v21 = start_speed;                                           // 7CAE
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
                v21 = v21 + ramp_up_y;                                       // 7CE8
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
            if (axis_wanted_z != 0) goto L7D79;
        }
        if (third_axis_type == 2) {
            if (axis_wanted_r != 0) goto L7D79;
        }
        if (axes_type != 4) goto L807E;
        if (axis_wanted_axis5 == 0) goto L807E;
    L7D79:
        distance_zr = (move_zr - pos_zr);                            // 7D89
        v7 = 1;                                                      // 7D8E
        if ((third_axis_type & 1) != 0) {
            if (invert_z != 0) {
                v7 = -v7;                                                    // 7DAD
            }
        }
        if (third_axis_type == 2) {
            if (invert_r != 0) {
                v7 = -v7;                                                    // 7DC6
            }
        }
        if (axes_type == 4) {
            if (invert_axis5 != 0) {
                v7 = -v7;                                                    // 7DE1
            }
        }
        if (distance_zr < f_zero) {
            distance_zr = (-distance_zr);                                // 7DFE
            v7 = -v7;                                                    // 7E05
        }
        if (third_axis_type == 2) {
            if (distance_zr > half_turn) {
                v7 = -v7;                                                    // 7E24
                distance_zr = (full_turn - distance_zr);                     // 7E37
            }
            if (distance_zr > f_hundred) {
                distance_zr = f_hundred;                                     // 7E51
            }
        }
        if (distance_zr > tolerance_zr) {
            if (v11 == 3) {
                if (pos_zr == pos_before_zr) {
                    v23 = start_speed;                                           // 7E80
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
                v17 = (int)((distance_zr * (((float)v41))));                 // 7EDE
                if (v11 == 2) {
                    v17 = v17 * 10;                                              // 7EF7
                }
                v4 = v17 / 20;                                               // 7F05
                v17 = (int)(((((float)v4)) * axis5_factor));                 // 7F19
                if (v17 <= speed_max_axis5) goto L8003;
                v17 = speed_max_axis5;                                       // 7F27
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
                    v17 = (int)((distance_zr * (((float)v37))));                 // 7F8C
                    if (v11 == 2) {
                        v17 = v17 * 20;                                              // 7FA5
                    }
                    if (v17 <= speed_max_z) goto L8003;
                    v17 = speed_max_z;                                           // 7FB6
                } else {
                    if (third_axis_type == 2) {
                        v17 = (int)((distance_zr * (((float)v39))));                 // 7FD6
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
                v23 = v23 + ramp_up_zr;                                      // 802B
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
            if (axis_wanted_r != 0) {
                distance_r_second = (move_r_second - pos_r_second);          // 80A0
                v8 = 1;                                                      // 80A5
                if (invert_r != 0) {
                    v8 = -v8;                                                    // 80B5
                }
                if (distance_r_second < f_zero) {
                    distance_r_second = (-distance_r_second);                    // 80D2
                    v8 = -v8;                                                    // 80D9
                }
                if (distance_r_second > half_turn) {
                    v8 = -v8;                                                    // 80EF
                    distance_r_second = (full_turn - distance_r_second);         // 8102
                }
                if (distance_r_second > f_ten) {
                    distance_r_second = f_ten;                                   // 811C
                }
                if (distance_r_second > tolerance_r_second) {
                    v17 = (int)((distance_r_second * (((float)v39))));           // 813F
                    if (v11 == 2) {
                        v17 = v17 * 30;                                              // 8158
                    }
                    v4 = v17 / 20;                                               // 8166
                    v17 = (int)(((((float)v4)) * r_factor));                     // 817A
                    if (v11 == 3) {
                        if (!special_type8 != 0) {
                            if (pos_r_second == pos_before_r_second) {
                                v25 = start_speed;
                            }
                        }
                    }
                    if (special_type8 != 0) {
                        if (pos_r_second == pos_before_r_second) {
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
                        v25 = v25 + ramp_up_r;                                       // 81FF
                    }
                    if (extra_board_fitted != 0) {
                        if (!special_type7 != 0) {
                            if (v8 == 0) {
                                DAC_AXIS5 = 0;
                                goto L835A;
                            }
                            if (v8 > 0) {
                                control2_copy = control2_copy | 4;
                            } else {
                                control2_copy = control2_copy & (-5);
                            }
                            CONTROL_2 = control2_copy;                                   // 824F
                            if (special_type8 != 0) {
                                if (xy_range == 2) {
                                    DAC_AXIS5 = (char)v55;
                                    delay(v49);
                                    v17 = v57;
                                }
                            }
                            DAC_AXIS5 = (char)v17;                                       // 827E
                            goto L835A;
                        }
                    }
                    if (special_type7 != 0) {
                        if (v8 > 0) {
                            control2_copy = control2_copy | 4;                           // 829F
                        } else {
                            control2_copy = control2_copy | 8;                           // 82AE
                        }
                        CONTROL_2 = control2_copy;                                   // 82B4
                        goto L835A;
                    }
                    if (v8 == 0) {
                        DAC_AXIS4 = 0;                                               // 82C5
                        goto L835A;
                    }
                    if (v8 > 0) {
                        control_copy = control_copy | 8;                             // 82DD
                    } else {
                        control_copy = control_copy & (-9);                          // 82EC
                    }
                    CONTROL = control_copy;                                      // 82F2
                    if (special_type8 != 0) {
                        if (xy_range == 2) {
                            DAC_AXIS4 = (char)v55;                                       // 830B
                            delay(v49);                                                  // 8317
                            v17 = v57;                                                   // 8319
                        }
                    }
                    DAC_AXIS4 = (char)v17;                                       // 8321
                } else {
                    v8 = 0;                                                      // 8329
                    if (extra_board_fitted != 0) {
                        DAC_AXIS5 = 0;                                               // 8337
                    } else {
                        DAC_AXIS4 = 0;                                               // 833F
                    }
                    if (special_type7 != 0) {
                        control2_copy = control2_copy & (-13);                       // 8354
                        CONTROL_2 = control2_copy & (-13);                           // 8357
                    }
                }
            }
        }
    L835A:
        if (third_axis_type != 0) {
            if (extra_board_fitted != 0) {
                if (axis_wanted_axis5 != 0) {
                    distance_axis5 = (move_axis5 - pos_axis5);                   // 8385
                    v9 = 1;                                                      // 838A
                    if (invert_axis5 != 0) {
                        v9 = -v9;                                                    // 839A
                    }
                    if (distance_axis5 < f_zero) {
                        distance_axis5 = (-distance_axis5);                          // 83B7
                        v9 = -v9;                                                    // 83BE
                    }
                    if (distance_axis5 > f_ten) {
                        distance_axis5 = f_ten;                                      // 83D8
                    }
                    if (distance_axis5 > tolerance_axis5) {
                        if ((LIMIT_SWITCHES_2 & mask_sw_z_pos) != 0) {
                            if (v9 == 1) {
                                v9 = 0;
                                goto L8429;
                            }
                        }
                        if ((LIMIT_SWITCHES_2 & mask_sw_z_neg) != 0) {
                            if (v9 == -1) {
                                v9 = 0;
                            }
                        }
                    L8429:
                        if (invert_axis5 != 0) {
                            if (v9 < 0) {
                                if (pos_axis5 > soft_max_axis5) {
                                    v9 = 0;
                                }
                            }
                            if (v9 <= 0) goto L84A9;
                            if (pos_axis5 >= soft_min_axis5) goto L84A9;
                            v9 = 0;                                                      // 8469
                        } else {
                            if (v9 > 0) {
                                if (pos_axis5 > soft_max_axis5) {
                                    v9 = 0;
                                }
                            }
                            if (v9 < 0) {
                                if (pos_axis5 < soft_min_axis5) {
                                    v9 = 0;
                                }
                            }
                        }
                    L84A9:
                        if (stage_lock_fitted != 0) {
                            if ((LIMIT_SWITCHES & (-128)) != 0) {
                                v9 = 0;
                            }
                        }
                        v17 = (int)((distance_axis5 * (((float)v41))));              // 84D7
                        if (v11 == 2) {
                            v17 = v17 * 30;                                              // 84F0
                        }
                        v4 = v17 / 20;                                               // 84FE
                        v17 = (int)(((((float)v4)) * axis5_factor));                 // 8512
                        if (v11 == 3) {
                            if (!special_type8 != 0) {
                                if (pos_axis5 == pos_before_axis5) {
                                    v27 = start_speed;
                                }
                            }
                        }
                        if (special_type8 != 0) {
                            if (pos_axis5 == pos_before_axis5) {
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
                                v27 = v27 + ramp_up_axis5;
                            }
                        }
                        if (v9 == 0) {
                            DAC_AXIS4 = 0;                                               // 85AE
                            goto L861A;
                        }
                        if (v9 > 0) {
                            control_copy = control_copy | 8;                             // 85C6
                        } else {
                            control_copy = control_copy & (-9);                          // 85D5
                        }
                        CONTROL = control_copy;                                      // 85DB
                        if (special_type8 != 0) {
                            if (xy_range == 2) {
                                DAC_AXIS4 = (char)v55;
                                delay(v51);
                                v17 = v57;
                            }
                        }
                        DAC_AXIS4 = (char)v17;                                       // 860A
                    } else {
                        DAC_AXIS4 = 0;                                               // 8612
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
        shown_axis = shown_axis + 1;                                 // 865E
        if (axes_type <= 8) {
            if (shown_axis == 3) {
                shown_axis = 0;                                              // 8677
            }
        }
        if (axes_type == 5) {
            if (shown_axis == 2) {
                shown_axis = 0;                                              // 8690
            }
        }
        if (axes_type == 6) {
            if (shown_axis == 1) {
                shown_axis = 2;                                              // 86A9
            }
        }
        if (axes_type != 7) goto L873B;
        if (shown_axis != 0) goto L873B;
        shown_axis = 1;                                              // 86C2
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
        DAC_AXIS4 = 0;                                               // 872B
        DAC_AXIS5 = 0;                                               // 8730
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
    move_running_display = 0;                                    // 8791
    if (special_type7 != 0) {
        drive_enable(0);                                             // 87A4
    }
    xy_speed_range((char)v29);                                   // 87B2
    if (zr_range == 1) {
        control_copy = control_copy | 8;                             // 87C6
    } else {
        control_copy = control_copy & (-9);                          // 87D5
    }
    CONTROL = control_copy;                                      // 87DB
    never_read_move_active = 0;                                  // 87E0
    return;                                                      // 87E6
}

restore_position()   // 87E7
{
    offset_x = (-pos_x);                                         // 87F4
    offset_y = (-pos_y);                                         // 8802
    offset_zr = (-pos_zr);                                       // 8810
    offset_r_second = (-pos_r_second);                           // 881E
    offset_axis5 = (-pos_axis5);                                 // 882C
    never_read_112E = 0;                                         // 8831
    return;                                                      // 8836
}

init_constants()   // 8837
{
    v4 = (work_float * never_set_17A0);                          // 884B
    float_value = (v4 + work_float);                             // 8860
    v4 = &f_zero;                                                // 8866
    f_from_text(v4, "0");                                        // 8876
    v4 = &never_read_1;                                          // 8879
    f_from_text(v4, "1");                                        // 8889
    v4 = &f_two;                                                 // 888C
    f_from_text(v4, "2");                                        // 889C
    if (special_type10 != 0) {
        v4 = &set_min_x;                                             // 88A8
        f_from_text(v4, "-999");                                     // 88B8
        v4 = &set_min_y;                                             // 88BB
        f_from_text(v4, "-999");                                     // 88CB
    } else {
        v4 = &set_min_x;                                             // 88D1
        f_from_text(v4, "-99");                                      // 88E1
        v4 = &set_min_y;                                             // 88E4
        f_from_text(v4, "-99");                                      // 88F2
    }
    v4 = &max_x;                                                 // 88F7
    f_from_text(v4, "999.0");                                    // 8907
    v4 = &max_y;                                                 // 890A
    f_from_text(v4, "999.0");                                    // 891A
    v4 = &min_z;                                                 // 891D
    f_from_text(v4, "-99");                                      // 892D
    v4 = &max_z;                                                 // 8930
    f_from_text(v4, "999.0");                                    // 8940
    v4 = &min_r;                                                 // 8943
    f_from_text(v4, "0");                                        // 8953
    v4 = &max_r;                                                 // 8956
    f_from_text(v4, "999.0");                                    // 8966
    v4 = &never_read_min_tilt;                                   // 8969
    f_from_text(v4, "-10");                                      // 8979
    v4 = &never_read_max_tilt;                                   // 897C
    f_from_text(v4, "999.0");                                    // 898C
    v4 = &tolerance_text_value;                                  // 898F
    f_from_text(v4, "0.0011");                                   // 899F
    v4 = &tolerance_zr;                                          // 89A2
    f_from_text(v4, "0.01");                                     // 89B2
    if (third_axis_type == 2) {
        v4 = &tolerance_zr;                                          // 89BE
        f_from_text(v4, "0.1");                                      // 89CC
    }
    v4 = &offset_max;                                            // 89D1
    f_from_text(v4, "1000000");                                  // 89E1
    v4 = &f_thousand;                                            // 89E4
    f_from_text(v4, "1000");                                     // 89F4
    v4 = &never_read_00005;                                      // 89F7
    f_from_text(v4, "0.00005");                                  // 8A07
    v4 = &never_read_0_04;                                       // 8A0A
    f_from_text(v4, "0.04");                                     // 8A1A
    v4 = &r_target_shift;                                        // 8A1D
    f_from_text(v4, "0.04");                                     // 8A2D
    v4 = &f_ten;                                                 // 8A30
    f_from_text(v4, "10.0");                                     // 8A40
    v4 = &never_read_16;                                         // 8A43
    f_from_text(v4, "16");                                       // 8A53
    v4 = &never_read_40;                                         // 8A56
    f_from_text(v4, "40");                                       // 8A66
    v4 = &never_read_25;                                         // 8A69
    f_from_text(v4, "25");                                       // 8A79
    v4 = &never_read_45;                                         // 8A7C
    f_from_text(v4, "45");                                       // 8A8C
    v4 = &never_read_120;                                        // 8A8F
    f_from_text(v4, "120");                                      // 8A9F
    v4 = &never_read_1_16;                                       // 8AA2
    f_from_text(v4, "0.0625");                                   // 8AB2
    v4 = &never_read_99;                                         // 8AB5
    f_from_text(v4, "99");                                       // 8AC5
    v4 = &keep_value_999;                                        // 8AC8
    f_from_text(v4, "999");                                      // 8AD8
    v4 = &f_hundred;                                             // 8ADB
    f_from_text(v4, "100");                                      // 8AEB
    v4 = &f_ten_thousand;                                        // 8AEE
    f_from_text(v4, "10000");                                    // 8AFE
    f_hundred_thousand = (f_ten_thousand * f_ten);               // 8B0E
    v4 = &never_read_500;                                        // 8B14
    f_from_text(v4, "500");                                      // 8B24
    v4 = &never_read_5000;                                       // 8B27
    f_from_text(v4, "5000");                                     // 8B37
    v4 = &never_read_50000;                                      // 8B3A
    f_from_text(v4, "50000");                                    // 8B4A
    v4 = &f_32767;                                               // 8B4D
    f_from_text(v4, "32767");                                    // 8B5D
    v4 = &never_read_256;                                        // 8B60
    f_from_text(v4, "256");                                      // 8B70
    v4 = &never_read_360;                                        // 8B73
    f_from_text(v4, "360");                                      // 8B83
    v4 = &full_turn;                                             // 8B86
    f_from_text(v4, "360");                                      // 8B96
    v4 = &counts_per_turn;                                       // 8B99
    f_from_text(v4, "4096");                                     // 8BA9
    v4 = &never_read_005;                                        // 8BAC
    f_from_text(v4, "0.05");                                     // 8BBC
    v4 = &never_read_0005;                                       // 8BBF
    f_from_text(v4, "0.0005");                                   // 8BCF
    v4 = &never_read_m0005;                                      // 8BD2
    f_from_text(v4, "-0.0005");                                  // 8BE2
    v4 = &mm_per_count_reference;                                // 8BE5
    f_from_text(v4, "0.00025");                                  // 8BF5
    v4 = &half_turn;                                             // 8BF8
    f_from_text(v4, "180");                                      // 8C08
    v4 = &f_32768;                                               // 8C0B
    f_from_text(v4, "32768");                                    // 8C1B
    v4 = &never_read_1_5;                                        // 8C1E
    f_from_text(v4, "1.5");                                      // 8C2E
    v4 = &f_0_2;                                                 // 8C31
    f_from_text(v4, "0.2");                                      // 8C41
    v4 = &f_0_02;                                                // 8C44
    f_from_text(v4, "0.02");                                     // 8C54
    v4 = &never_read_2000;                                       // 8C57
    f_from_text(v4, "2000");                                     // 8C67
    v4 = &degree_step;                                           // 8C6A
    f_from_text(v4, "0.18");                                     // 8C7A
    v4 = &near_ten_high;                                         // 8C7D
    f_from_text(v4, "10.0002");                                  // 8C8D
    v4 = &near_ten_low;                                          // 8C90
    f_from_text(v4, "9.9998");                                   // 8CA0
    v4 = &limit_range3;                                          // 8CA3
    f_from_text(v4, "0.45");                                     // 8CB3
    v4 = &limit_range2;                                          // 8CB6
    f_from_text(v4, "0.1");                                      // 8CC6
    v4 = &factor_range2;                                         // 8CC9
    f_from_text(v4, "460");                                      // 8CD9
    v4 = &factor_range1;                                         // 8CDC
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
    if (stage_lock_fitted != 0) {
        if ((LIMIT_SWITCHES & (-128)) != 0) {
            lcd_line1("  STAGELOCK ON  ");                               // 8D3A
        } else {
            lcd_line1("  Move to sample");                               // 8D45
        }
    }
    delay(500);                                                  // 8D51
    if (command == 0) goto L8D15;
    if (stage_lock_fitted != 0) {
        if ((LIMIT_SWITCHES & (-128)) != 0) goto L8EED;
    }
    lcd_clear_all();                                             // 8D7E
    if (command == 13) {
        move_x = pos_x;                                              // 8D8F
        move_y = pos_y;                                              // 8D9A
        if (third_axis_type == 2) {
            move_zr = pos_r_second;                                      // 8DAE
        } else {
            move_zr = exchange_z;                                        // 8DBC
        }
        if (axes_type == 4) {
            move_zr = exchange_tilt;                                     // 8DD2
        }
        move_r_second = pos_r_second;                                // 8DDD
        move_axis5 = exchange_tilt;                                  // 8DE8
        v6 = 3;                                                      // 8DEE
        while (v6 <= 5) {
            v4 = axis_wanted[v6];                                        // 8E0F
            v18[v6*2] = (int)v4;                                         // 8E22
            *(v6 + &axis_wanted) = 1;                                    // 8E2F
            v6 = v6 + 1;                                                 // 8E02
        }
        move_axes(2);                                                // 8E42
        move_x = exchange_x;                                         // 8E4A
        move_y = exchange_y;                                         // 8E55
        if (third_axis_type == 2) {
            move_zr = exchange_r;                                        // 8E69
        } else {
            if (axes_type == 4) {
                move_zr = exchange_tilt;                                     // 8E82
            } else {
                move_zr = exchange_z;                                        // 8E90
            }
        }
        move_r_second = exchange_r;                                  // 8E9B
        move_axis5 = exchange_tilt;                                  // 8EA6
        move_axes(2);                                                // 8EB5
        v6 = 3;                                                      // 8EB8
        while (v6 <= 5) {
            v4 = &v18[v6*2];                                             // 8ED9
            *(v6 + &axis_wanted) = (char)v4;                             // 8EE6
            v6 = v6 + 1;                                                 // 8ECC
        }
    }
L8EED:
    return lcd_clear_all();                                      // 8EF3
}

load_automag_table()   // 8EF4
{
    v6 = 0;                                                      // 8EF9
    while (v6 <= 11) {
        v4 = ((v6*2)*2) + &automag_speeds;                           // 8F1B
        f_from_text(v4, AUTOMAG_SPEED_TEXTS[v6*2]);                  // 8F32
        v6 = v6 + 1;                                                 // 8F0D
    }
    return;                                                      // 8F37
}

unused_automag_speed_old()   // 8F38
{
    magnification_to_text();                                     // 8F3D
    lcd_text_at(1, &text_buffer);                                // 8F4C
    if (magnification > f_32767) {
        v12 = (int)f_32767;                                          // 8F61
    } else {
        v12 = (int)magnification;                                    // 8F6C
    }
    v10 = 0;                                                     // 8F71
L8F73:
    if (v10 < 11) {
        goto L8F8A;
    L8F80:
        v10 = v10 + 1;                                               // 8F85
        goto L8F73;
    L8F8A:
        v8 = AUTOMAG_MAGNIFICATIONS[v10*2];                          // 8F94
        if (v12 >= v8) goto L8F80;
    }
    mag_upper = ((float)(AUTOMAG_MAGNIFICATIONS[v10*2]));        // 8FB7
    mag_lower = ((float)(AUTOMAG_MAGNIFICATIONS[(v10 - 1)*2]));  // 8FCF
    speed_at_upper = *(((v10*2)*2) + &automag_speeds);           // 8FE0
    speed_at_lower = *((((v10 - 1)*2)*2) + &automag_speeds);     // 8FF4
    if (v12 < 100) {
        automag_speed_value = speed_at_upper;                        // 9009
    } else {
        if (v12 > 30000) {
            automag_speed_value = automag_speed_last;                    // 9021
        } else {
            v8 = (speed_at_upper - speed_at_lower);                      // 9039
            v8 = (v8 * ((magnification - mag_upper)));                   // 9058
            automag_speed_value = (speed_at_upper - ((v8 / ((mag_lower - mag_upper))))); // 907D
        }
    }
    f_to_text(4, 2);                                             // 908F
    v8 = &automag_speed_value;                                   // 9092
    f_print(v8, &text_buffer);                                   // 90A2
    lcd_text_at(9, &text_buffer);                                // 90B1
    if (automag_speed_value >= f_0_2) {
        v16 = 3;                                                     // 90C3
        float_value = (automag_speed_value * f_hundred);             // 90D5
    } else {
        if (automag_speed_value >= f_0_02) {
            v16 = 2;                                                     // 90ED
            float_value = (automag_speed_value * f_thousand);            // 90FF
        } else {
            v16 = 1;                                                     // 9108
            float_value = (automag_speed_value * f_ten_thousand);        // 911A
        }
    }
    v14 = (int)float_value;                                      // 9123
    if (xy_range == 1) {
        v8 = v14 * 5;                                                // 9138
        automag_percent = v8 / 10;                                   // 9144
    } else {
        if (xy_range == 2) {
            v8 = v14 * 7;                                                // 915D
            automag_percent = v8 / 10;                                   // 9169
        } else {
            automag_percent = v14;                                       // 9171
        }
    }
    if (automag_percent <= 20) {
        automag_percent = automag_percent * 10;                      // 918A
        v16 = v16 - 1;                                               // 9192
    }
    automag_range = v16;                                         // 9196
    if (magnification != K_WRONG_2000_OLD) {
        v8 = control_copy & (-97);                                   // 91B1
        v7 = RANGE_BITS[automag_range];                              // 91BC
        control_copy = v8 + v7;                                      // 91C2
        CONTROL = v8 + v7;                                           // 91C5
    }
    display_integer = automag_percent;                           // 91CB
    lcd_show_int5(13);                                           // 91D8
    display_integer = v16;                                       // 91DA
    return lcd_show_int2(20);                                    // 91EA
}

automag_speed()   // 91EB
{
    magnification_to_text();                                     // 91F0
    lcd_text_at(1, &text_buffer);                                // 91FF
    if (magnification > f_32767) {
        v12 = (int)f_32767;                                          // 9214
    } else {
        v12 = (int)magnification;                                    // 921F
    }
    v10 = 0;                                                     // 9224
L9226:
    if (v10 < 11) {
        goto L923D;
    L9233:
        v10 = v10 + 1;                                               // 9238
        goto L9226;
    L923D:
        v8 = AUTOMAG_MAGNIFICATIONS[v10*2];                          // 9247
        if (v12 >= v8) goto L9233;
    }
    mag_upper = ((float)(AUTOMAG_MAGNIFICATIONS[v10*2]));        // 926A
    mag_lower = ((float)(AUTOMAG_MAGNIFICATIONS[(v10 - 1)*2]));  // 9282
    speed_at_upper = *(((v10*2)*2) + &automag_speeds);           // 9293
    speed_at_lower = *((((v10 - 1)*2)*2) + &automag_speeds);     // 92A7
    if (v12 < 100) {
        automag_speed_value = speed_at_upper;                        // 92BC
    } else {
        if (v12 > 30000) {
            automag_speed_value = automag_speed_last;                    // 92D4
        } else {
            v8 = (speed_at_upper - speed_at_lower);                      // 92EC
            v8 = (v8 * ((magnification - mag_upper)));                   // 930B
            automag_speed_value = (speed_at_upper - ((v8 / ((mag_lower - mag_upper))))); // 9330
        }
    }
    f_to_text(4, 2);                                             // 9342
    v8 = &automag_speed_value;                                   // 9345
    f_print(v8, &text_buffer);                                   // 9355
    lcd_text_at(9, &text_buffer);                                // 9364
    if (automag_speed_value >= limit_range3) {
        v16 = 3;                                                     // 9376
        float_value = (automag_speed_value * f_hundred);             // 9388
    } else {
        if (automag_speed_value >= limit_range2) {
            v16 = 2;                                                     // 93A0
            float_value = (automag_speed_value * factor_range2);         // 93B2
        } else {
            if (automag_speed_value >= f_0_02) {
                v16 = 1;                                                     // 93CA
                float_value = (automag_speed_value * factor_range1);         // 93DC
            } else {
                v16 = 0;                                                     // 93E5
                float_value = (automag_speed_value * f_ten_thousand);        // 93F7
            }
        }
    }
    v14 = (int)float_value;                                      // 9400
    if (xy_range == 1) {
        v8 = v14 * 5;                                                // 9415
        automag_percent = v8 / 10;                                   // 9421
    } else {
        if (xy_range == 2) {
            v8 = v14 * 7;                                                // 943A
            automag_percent = v8 / 10;                                   // 9446
        } else {
            automag_percent = v14;                                       // 944E
        }
    }
    if (automag_percent <= 45) {
        if (v16 > 0) {
            v8 = automag_percent * 46;                                   // 9471
            automag_percent = v8 / 10;                                   // 947D
            v16 = v16 - 1;                                               // 9485
        }
    }
    automag_range = v16;                                         // 9489
    if (magnification != K_WRONG_2000) {
        v8 = control_copy & (-97);                                   // 94A4
        v7 = RANGE_BITS[automag_range];                              // 94AF
        control_copy = v8 + v7;                                      // 94B5
        CONTROL = v8 + v7;                                           // 94B8
    }
    display_integer = automag_percent;                           // 94BE
    lcd_show_int5(13);                                           // 94CB
    display_integer = v16;                                       // 94CD
    return lcd_show_int2(20);                                    // 94DD
}

read_magnification()   // 94DE
{
    automag_on = 1;                                              // 94E2
    v6 = (int)MAG_CODE;                                          // 94EB
    v6 = v6 & 255;                                               // 94F8
    if (v6 <=u 135) {
        v8 = v6 & 31;                                                // 950D
        v10 = v6 & 224;                                              // 951A
        v6 = MAGNIFICATION_DIGITS[v8*2];                             // 9526
        magnification = ((float)v6);                                 // 9530
        if (v10 != 0) {
            if (v10 == 32) goto L956E;
            if (v10 == 64) goto L9584;
            if (v10 == 96) goto L959A;
            if (v10 == 128) goto L95B0;
            goto L95CE;
        }
        magnification = magnification;                               // 9568
        goto L95CE;
    L956E:
        magnification = (magnification * f_ten);                     // 957E
        goto L95CE;
    L9584:
        magnification = (magnification * f_hundred);                 // 9594
        goto L95CE;
    L959A:
        magnification = (magnification * f_thousand);                // 95AA
        goto L95CE;
    L95B0:
        magnification = (magnification * f_ten_thousand);            // 95C0
    } else {
        automag_on = 0;                                              // 95CB
    }
L95CE:
    return;                                                      // 95D0
}

magnification_to_text()   // 95D1
{
    f_to_text(5, 0);                                             // 95E2
    if (magnification >= f_hundred_thousand) {
        float_value = (magnification / f_ten);                       // 9601
        v4 = &float_value;                                           // 9607
        f_print(v4, &text_buffer);                                   // 9617
        g_1137 = 48;                                                 // 961E
        g_1138 = 0;                                                  // 9629
    } else {
        v4 = &magnification;                                         // 9633
        f_print(v4, 4402 + 1);                                       // 9646
        text_buffer = 32;                                            // 964D
    }
    return;                                                      // 9653
}

cmd_M_magnification()   // 9654
{
    read_magnification();                                        // 9659
    if (automag_on != 0) {
        magnification_to_text();                                     // 9665
        serial_send_text(&text_buffer);                              // 966F
    } else {
        serial_send_text("No mag");                                  // 967A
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

unused_empty()   // 96B0
{
    return;                                                      // 96B4
}

fill_unused_table()   // 96B5
{
    v6 = 1;                                                      // 96BA
    while (v6 < 100) {
        v4 = 4000 / v6;                                              // 96DD
        *((v6*2) + &never_read_table_4000_n) = v4;                   // 96EA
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
        never_read_2DF9 = start_speed;                               // 9754
        never_read_2DF3 = 0;                                         // 975A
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
        never_read_2DFB = start_speed;                               // 97FA
        never_read_2DF5 = 0;                                         // 9800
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
        never_read_2DFD = start_speed;                               // 98A0
        never_read_2DF7 = 0;                                         // 98A6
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
        never_read_2DFD = start_speed;                               // 9905
        never_read_2DF7 = 0;                                         // 990B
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
    lcd_blank_line2();                                           // 9950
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
    return lcd_blank_line2();                                    // 99C3
}

cmd_Y_jog()   // 99C4
{
    lcd_blank_line2();                                           // 99C9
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
    return lcd_blank_line2();                                    // 9A3C
}

cmd_Z_jog()   // 9A3D
{
    lcd_blank_line2();                                           // 9A42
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
    return lcd_blank_line2();                                    // 9AB5
}

cmd_R_jog()   // 9AB6
{
    lcd_blank_line2();                                           // 9ABB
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
    return lcd_blank_line2();                                    // 9B2E
}

cmd_W_vector()   // 9B2F
{
    v14 = -1;                                                    // 9B34
    v12 = v14;                                                   // 9B38
    lcd_blank_line2();                                           // 9B3D
    lcd_line2("Speed : ");                                       // 9B47
    read_integer(35);                                            // 9B51
    if (number_ok != 0) {
        if (int_value >= 0) {
            if (int_value <= 100) {
                v4 = int_value;                                              // 9B73
            }
        }
    }
    lcd_blank_line2();                                           // 9B78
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
    v2 = v4 * (COSINE_PERCENT[v6*2]);                            // 9C36
    v8 = v2 / 100;                                               // 9C42
    v8 = v8 & 254;                                               // 9C4F
    v2 = v4 * (COSINE_PERCENT[(90 - v6)*2]);                     // 9C65
    v10 = v2 / 100;                                              // 9C71
    v10 = v10 & 254;                                             // 9C7E
    run_x(v8, v12);                                              // 9C8D
    run_y(v10, v14);                                             // 9C9A
    return lcd_blank_line2();                                    // 9C9F
}

check_offsets()   // 9CA0
{
    if (offset_x <= offset_max) {
        if (offset_x >= (-offset_max)) goto L9CCE;
    }
    offset_x = f_zero;                                           // 9CCB
L9CCE:
    if (offset_y <= offset_max) {
        if (offset_y >= (-offset_max)) goto L9CFA;
    }
    offset_y = f_zero;                                           // 9CF7
L9CFA:
    if (offset_zr <= offset_max) {
        if (offset_zr >= (-offset_max)) goto L9D26;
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
    keypad_box_reads_4 = 0;                                      // 9D6A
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
    v4 = IO_0C00_UNKNOWN;                                        // 9DB9
    load_tolerance_texts();                                      // 9DBF
    load_automag_table();                                        // 9DC2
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
        column_shift_x = 3;                                          // 9E1E
        column_shift_y = 4;                                          // 9E24
    } else {
        column_shift_y = 0;                                          // 9E2D
        column_shift_x = column_shift_y;                             // 9E33
    }
    if (keypad_read_row(3) == 1) {
        defaults_full();                                             // 9E4B
        never_read_2DE7 = 5;                                         // 9E4E
        never_used_2DE5 = 4;                                         // 9E54
        never_read_1206 = 5;                                         // 9E5A
        never_read_2DED = 2;                                         // 9E60
    }
    xy_speed_range(-1);                                          // 9E6C
    never_read_1183 = 1;                                         // 9E6E
    v14 = never_used_2DE5;                                       // 9E74
    v30 = 0;                                                     // 9E7A
    v28 = v30;                                                   // 9E7E
    fill_unused_table();                                         // 9E80
L9E89:
    pos_before_x = pos_x;                                        // 9E91
    pos_before_y = pos_y;                                        // 9E9C
    pos_before_zr = pos_zr;                                      // 9EA7
    show_position_all();                                         // 9EAD
    get_key_or_serial();                                         // 9EB0
    read_magnification();                                        // 9EB3
    if (automag_on != 0) {
        automag_speed();                                             // 9EBC
    }
    if (command != 0) {
        if (command != '~') {
            lcd_block_mark(3);                                           // 9ED9
        }
    }
    if (KEYPAD_LCD_CONTROL == 4) {
        keypad_box_reads_4 = 1;                                      // 9EE7
    } else {
        keypad_box_reads_4 = 0;                                      // 9EF0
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
    lcd_block_mark(0);                                           // A02F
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
        v2 = speed_x * automag_percent;                              // A0A0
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
        if (automag_range != 3) goto LA16F;
        if (v22 <= 30) goto LA16F;
    LA10B:
        if (pos_x == pos_before_x) {
            if (v22 != 0) {
                v6 = start_speed;                                            // A127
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
        v2 = speed_y * automag_percent;                              // A1EA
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
        if (automag_range != 3) goto LA2BA;
        if (v24 <= 30) goto LA2BA;
    LA255:
        if (pos_y == pos_before_y) {
            if (speed_y != 0) {
                v8 = start_speed;                                            // A272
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
        v2 = speed_zr * zr_percent;                                  // A33E
        v2 = v2 / 100;                                               // A34C
        v26 = v2 & 254;                                              // A35B
    } else {
        v26 = speed_zr * 2;                                          // A36B
    }
    if (dir_zr != 0) {
        if (zr_range > 1) {
            if (pos_zr == pos_before_zr) {
                if (speed_zr != 0) {
                    v10 = start_speed;                                           // A39E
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
    if (magnification == K_WRONG_2000_MAIN) {
        v2 = control_copy & (-97);                                   // A409
        v1 = RANGE_BITS[automag_range];                              // A415
        control_copy = v2 + v1;                                      // A41E
        CONTROL = v2 + v1;                                           // A421
    }
    delay(100);                                                  // A42E
    never_read_2D1C = 0;                                         // A430
    goto L9E89;
}
