# Memory map

Variables, tables and ports of the program. Made by the same script as [the routines](5-routines.md), from [names.txt](tools/names.txt).

## Whole memory

<!-- hand -->
| Linear address | What | |
|---|---|---|
| 00000–003FF | Interrupt vectors | Used: 000 (divide error), 3E0 (F8, tick), 3E4 (F9, bus sent), 3F4 (FD, SCSI), 3F8 (FE, bus received), 3FC (FF, frame end) |
| 00400–0307F | Variables, see below | Lost at power-off |
| 03080–0407F | Stack, 4 KB | |
| 80000–BFFFF | Window into the image memory, 256 KB | The bank comes from port 100 |
| F0000–FFFFF | Program | 39,101 bytes of instructions. The start values of the variables are in it too |

*[F: F8EC7, F993E, F67D8]*

**No memory test.** The program never tests its RAM. *[F: whole program]*

**The fields of the photo text** (kV, magnification, scale, number, title and so on) all have the same set of variables: `field_on` = allowed by the field mask, `shown` = the PC wants it, `new` = draw it at the next 50 ms, then value, column and row. *[F]*
<!-- end -->

## Data segment

Offsets in segment 0040. Linear address = offset + 400 (hex). The first part is copied from the ROM at start-up, the rest starts at 0. Tables of 2 or more bytes are given at their first byte.

| Offset | Name | Meaning | Written by | Read by |
|---|---|---|---|---|
| 000A | c_vector_save |  | restore_vectors |  |
| 000C | pc_alive | 1 = the PC has read the board since the watchdog or the 0.5 s wait began | msg_42_evac_request, pc_watchdog_check, pc_watchdog_start and 1 more | answer_evac_request, pc_watchdog_check |
| 000E | board_names | 10 x 9 bytes: FIS, AUTO, EOS, PANEL, HT, EVAC, PRD, LV, OPTION, LBG |  | msg_EF_version |
| 0043 | text_divide |  |  | divide_error, msg_EF_version |
| 0068 | own_version_name | "FIS     " |  | init_image_board |
| 0071 | own_version_number | "Ver1.32 " |  | init_image_board |
| 007A | own_version_date | "99/07/19" |  | init_image_board |
| 0084 | scsi_command_waiting | 1 = the SCSI chip was selected by the PC | scsi_clear_selected, scsi_set_selected | scsi_is_selected |
| 0085 | scsi_status_byte |  | scsi_set_status | scsi_send_status |
| 0086 | something_new | 1 = a register is new since the PC last read | clear_new_marks, mark_something_new | is_something_new |
| 0088 | sense_key | for command 03: 6 or 9 | cdb_02_anything_new, cdb_03_request_sense | cdb_03_request_sense |
| 008A | sense_code | 29 = restarted, 80 = new values | cdb_02_anything_new, cdb_03_request_sense | cdb_03_request_sense |
| 008C | first_poll | 1 until the first command 02 after start | set_first_poll | is_first_poll |
| 008E | sense_data | answer to command 03 |  | cdb_03_request_sense |
| 0090 | sense_key_copy | byte 2 of the answer to command 03 | cdb_03_request_sense |  |
| 009A | sense_code_copy | byte 12 of the answer to command 03 | cdb_03_request_sense |  |
| 00A0 | inquiry_data | JEOL PCSEM, answer to command 12 with a LUN |  |  |
| 00C4 | inquiry_data_2 | JEOL JSM-, answer to command 12 |  | cdb_12_inquiry |
| 00E8 | palette_table | colours 0 to 3 |  |  |
| 00F0 | palette_black | 0 |  |  |
| 00F8 | text_attribute | 0 normal, 1 inverse | set_text_attribute | put_char_attr, put_chars, put_string |
| 00FC | field_attribute | 1 = the text fields are inverse | photo_text_set_inverse | blank_accv, blank_last_field, blank_magnification and 18 more |
| 00FE | mode_reset |  | photo_text_clear_values, photo_text_init | choose_signal_or_pressure, set_accv, set_cl_for_spot_size and 7 more |
| 0100 | text_start_columns | 1A 28 |  | photo_text_clear_lines, photo_text_init, photo_text_set_inverse and 1 more |
| 0102 | text_start_rows |  |  | photo_text_clear_lines, photo_text_init, photo_text_set_inverse and 1 more |
| 0104 | accv_field_on |  | photo_text_field_mask, photo_text_init | draw_accv |
| 0106 | accv_shown |  | show_accv | photo_text_draw_all, photo_text_refresh, show_accv |
| 0108 | accv_new |  | photo_text_refresh, set_accv | photo_text_refresh |
| 010A | accv_code |  | clear_accv, photo_text_show_label, set_accv | clear_accv, draw_accv |
| 010B | accv_code_high |  | clear_accv, set_accv | clear_accv |
| 010C | accv_column |  |  | blank_accv, draw_accv |
| 010D | accv_row |  |  | blank_accv, draw_accv |
| 010E | accv_labels | 57 far pointers: 30 kV to 0.1 kV |  | draw_accv |
| 0110 | accv_text_pointers |  |  | draw_accv |
| 0348 | mag_field_on |  | photo_text_field_mask, photo_text_init | draw_magnification, draw_scale_bar, draw_scale_value |
| 034A | mag_shown |  | show_magnification | photo_text_draw_all, photo_text_refresh, show_magnification |
| 034C | mag_new |  | photo_text_refresh, set_magnification | photo_text_refresh |
| 034E | mag_code |  | clear_magnification, photo_text_show_label, set_magnification | clear_magnification, draw_magnification, draw_scale_bar and 1 more |
| 034F | mag_code_high |  | clear_magnification, set_magnification | clear_magnification |
| 0350 | mag_column |  |  | blank_magnification, draw_magnification |
| 0351 | mag_row |  |  | blank_magnification, draw_magnification |
| 0352 | mag_table | 6 bytes for each code 00 to 87: text pointer, scale text, bar |  | draw_magnification |
| 0354 | mag_text_pointers | 6 bytes for each code |  | draw_magnification |
| 0356 | mag_scale_number |  |  | draw_scale_value |
| 0357 | mag_bar_number |  |  | draw_scale_bar |
| 0B4A | scale_shown |  | show_scale_value | photo_text_draw_all, photo_text_refresh, show_scale_value |
| 0B4F | scale_text_column |  |  | blank_scale_value, draw_scale_value |
| 0B50 | scale_text_row |  |  | blank_scale_value, draw_scale_value |
| 0B52 | scale_texts | 14 x 5: 1mm to 50nm, then an empty one |  |  |
| 0B98 | scale_bar_shown |  | show_scale_bar | show_scale_bar |
| 0B9D | scale_bar_column |  |  | blank_scale_bar, draw_scale_bar |
| 0B9E | scale_bar_row |  |  | blank_scale_bar, draw_scale_bar |
| 0BA0 | scale_bar_shapes | 20 x 8 characters |  |  |
| 0C40 | number_field_on |  | photo_text_field_mask, photo_text_init | draw_photo_number |
| 0C42 | number_shown |  | show_photo_number | photo_text_draw_all, photo_text_refresh, show_photo_number |
| 0C44 | number_new |  | photo_text_refresh, set_photo_number | photo_text_refresh |
| 0C46 | number_text |  |  | clear_photo_number, draw_photo_number, photo_text_show_label and 1 more |
| 0C4B | number_blank |  |  | clear_photo_number, set_photo_number |
| 0C50 | number_column |  |  | blank_photo_number, draw_photo_number |
| 0C51 | number_row |  |  | blank_photo_number, draw_photo_number |
| 0C52 | last_field_shown |  | show_last_field | choose_last_field, choose_signal_or_pressure, photo_text_draw_all and 2 more |
| 0C56 | last_field_blank | 11 spaces |  | blank_last_field |
| 0C62 | last_field_column |  |  | blank_last_field |
| 0C63 | last_field_row |  |  | blank_last_field |
| 0C64 | last_field_choice | 0 title, 1 second text, 2 automatic data | choose_last_field | choose_last_field, choose_signal_or_pressure, draw_last_field and 1 more |
| 0C66 | title_field_on |  | photo_text_field_mask, photo_text_init | draw_title |
| 0C6A | title_new |  | photo_text_refresh, set_title | photo_text_refresh |
| 0C6C | title_text |  |  | clear_title, draw_title, photo_text_show_label and 1 more |
| 0C77 | title_blank |  |  | clear_title, set_title |
| 0C82 | title_column |  |  | draw_title |
| 0C83 | title_row |  |  | draw_title |
| 0C84 | second_field_on |  | photo_text_field_mask, photo_text_init | draw_second_text |
| 0C88 | second_new |  | photo_text_refresh, set_second_text | photo_text_refresh |
| 0C8A | second_text |  |  | clear_second_text, draw_second_text, photo_text_show_label and 1 more |
| 0C94 | second_blank |  |  | clear_second_text, set_second_text |
| 0C9E | second_column |  |  | draw_second_text |
| 0C9F | second_row |  |  | draw_second_text |
| 0CA0 | month_names | 12 far pointers, then JAN to DEC. Not used in this program |  |  |
| 0D06 | wd_field_on |  | photo_text_field_mask, photo_text_init | draw_wd |
| 0D0A | wd_new |  | photo_text_refresh, set_wd | photo_text_refresh |
| 0D0C | wd_value | 0.1 mm | clear_wd, photo_text_show_label, set_wd | clear_wd, draw_wd |
| 0D0E | wd_value_high |  | clear_wd, set_wd | clear_wd |
| 0D10 | wd_column |  |  | draw_wd |
| 0D11 | wd_row |  |  | draw_wd |
| 0D12 | spot_field_on |  | photo_text_field_mask, photo_text_init | draw_spot_size |
| 0D16 | spot_new |  | photo_text_refresh, set_cl_for_spot_size | photo_text_refresh |
| 0D18 | cl_value | register 30 | clear_spot_size, photo_text_show_label, set_cl_for_spot_size | clear_spot_size, draw_spot_size |
| 0D1A | cl_value_high |  | clear_spot_size, set_cl_for_spot_size | clear_spot_size |
| 0D1C | spot_column |  |  | draw_spot_size |
| 0D1D | spot_row |  |  | draw_spot_size |
| 0D1E | spot_limits | 100 pairs of limits of register CL, the upper one first. The number of the pair is the spot size shown |  | draw_spot_size |
| 0D20 | spot_limits_lower | the lower limit of each pair |  | draw_spot_size |
| 0EAE | signal_or_pressure_column |  |  | blank_signal_or_pressure |
| 0EAF | signal_or_pressure_row |  |  | blank_signal_or_pressure |
| 0EB0 | signal_or_pressure | 0 signal, 1 pressure | choose_signal_or_pressure | draw_signal_or_pressure, photo_text_refresh |
| 0EB2 | signal_field_on |  | photo_text_field_mask, photo_text_init | draw_signal_name, draw_signal_or_pressure |
| 0EB6 | signal_new |  | photo_text_refresh, set_signal | photo_text_refresh |
| 0EB8 | signal_code |  | clear_signal, draw_signal_name, photo_text_show_label and 1 more | clear_signal, draw_signal_name |
| 0EB9 | signal_code_high |  | clear_signal, set_signal | clear_signal |
| 0EBA | signal_column |  |  | draw_signal_name |
| 0EBB | signal_row |  |  | draw_signal_name |
| 0EBC | gain_filter_value | stored, never shown | set_gain_filter |  |
| 0EBE | signal_names | 24 far pointers |  | draw_signal_name |
| 0EC0 | signal_names_segment |  |  | draw_signal_name |
| 0F16 | signal_texts | SEI REF BET BEC BES XR1 XR2 CLI EMF TEI AUX BEI ... |  |  |
| 0F6E | pressure_field_on |  | photo_text_field_mask, photo_text_init | draw_pressure, draw_signal_or_pressure, photo_text_field_mask |
| 0F72 | pressure_new |  | photo_text_refresh, set_pressure | photo_text_refresh |
| 0F74 | pressure_value | Pa | clear_pressure, draw_pressure, photo_text_show_label and 1 more | clear_pressure, draw_pressure |
| 0F76 | pressure_value_high |  | clear_pressure, set_pressure | clear_pressure |
| 0F78 | pressure_column |  |  | draw_pressure |
| 0F79 | pressure_row |  |  | draw_pressure |
| 0F7A | blank_lines_1 | 4 x 41 spaces |  | photo_text_clear_lines |
| 0FA3 | blank_line_2 |  |  | photo_text_clear_lines |
| 0FCC | blank_line_3 |  |  | photo_text_clear_lines |
| 0FF5 | blank_line_4 |  |  | photo_text_clear_lines |
| 101E | blank_lines_2 |  |  | photo_text_set_inverse |
| 1047 | inverse_line_2 |  |  | photo_text_set_inverse |
| 1070 | inverse_line_3 |  |  | photo_text_set_inverse |
| 1099 | inverse_line_4 |  |  | photo_text_set_inverse |
| 10C2 | blank_lines_3 |  |  | photo_text_init |
| 10EB | init_line_2 |  |  | photo_text_init |
| 1114 | init_line_3 |  |  | photo_text_init |
| 113D | init_line_4 |  |  | photo_text_init |
| 1166 | blank_accv |  |  | blank_accv |
| 116C | blank_mag |  |  | blank_magnification |
| 1175 | blank_scale |  |  | blank_scale_value |
| 117B | blank_bar |  |  | blank_scale_bar |
| 1184 | blank_number |  |  | blank_photo_number |
| 1189 | start_wd | "00" |  | draw_wd |
| 118C | start_spot |  |  | draw_spot_size |
| 118F | blank_signal |  |  | blank_signal_or_pressure |
| 1195 | blank_pressure |  |  | draw_pressure |
| 1199 | blank_lines_4 | 4 x 41 spaces, for the stored label |  | photo_text_show_label |
| 11C2 | label_line_2 |  |  | photo_text_show_label |
| 11EB | label_line_3 |  |  | photo_text_show_label |
| 1214 | label_line_4 |  |  | photo_text_show_label |
| 123E | meter_choice | 1 = the PC wants the exposure meter | meter_select | get_meter_choice |
| 1240 | meter_on | 1 = drawn now | meter_hide, meter_show | is_meter_on, meter_select |
| 1242 | meter_allowed | 1 in scan mode 0 | set_meter_wanted | get_meter_wanted_unused, meter_select |
| 1244 | meter_contrast | -8 to +8 | msg_61_meter_bars | msg_61_meter_bars |
| 1245 | meter_brightness |  | msg_61_meter_bars | msg_61_meter_bars |
| 1246 | meter_mark_column_1 |  | msg_61_meter_bars | msg_61_meter_bars |
| 1247 | meter_mark_column_2 |  | msg_61_meter_bars | msg_61_meter_bars |
| 1248 | meter_text_1_ptr |  |  | meter_show |
| 124C | meter_text_2_ptr |  |  | meter_show |
| 1250 | meter_text_contrast | CNT--------+-------- |  |  |
| 1265 | meter_text_brightness | BRT--------+-------- |  |  |
| 127E | heap_start |  | start |  |
| 1280 | heap_1 |  | sbrk_unused, start | sbrk_unused |
| 1282 | heap_2 |  | sbrk_unused, start | sbrk_unused |
| 1284 | heap_3 |  | sbrk_unused, start | sbrk_unused |
| 1286 | heap_4 |  | sbrk_unused, start | sbrk_unused |
| 128E | stack_top |  | start | start |
| 1290 | stack_size |  | start | start |
| 1296 | c_start_value |  |  | start |
| 1322 | evac_answer_wait | 1 = an answer to message 4280 is due in 0.5 s | msg_42_evac_request, tick_5ms | tick_5ms |
| 1324 | pc_watchdog_on |  | pc_watchdog_start, pc_watchdog_stop | tick_5ms |
| 1326 | pc_watchdog_ticks | 500 = 2.5 s | pc_watchdog_start, tick_5ms | tick_5ms |
| 1328 | flag_5ms | set each tick, only cleared again. No use | main, tick_5ms | main |
| 132A | flag_250ms | job: freeze check | main, tick_5ms | main |
| 132C | flag_50ms | job: photo text | main, tick_5ms | main |
| 132E | flag_500ms | job: answer to EVAC | main, tick_5ms | main |
| 1330 | flag_pc_silent | job: the PC was silent for 2.5 s, switch the front panel on again | main, tick_5ms | main |
| 1332 | ticks_5ms |  | tick_5ms | tick_5ms |
| 1334 | ticks_250ms | 50 | tick_5ms | tick_5ms |
| 1336 | ticks_50ms | 10 | tick_5ms | tick_5ms |
| 1338 | ticks_500ms | 100 | tick_5ms | tick_5ms |
| 133A | version_table | 10 x 24 bytes: name, number, date of each board. Entry 0 is FIS |  | init_image_board, msg_EF_version |
| 1342 | version_number |  | msg_EF_version | init_image_board |
| 134A | version_date |  | msg_EF_version | init_image_board |
| 1352 | version_AUTO |  |  | msg_EF_version |
| 136A | version_EOS |  |  | msg_EF_version |
| 1382 | version_PANEL |  |  | msg_EF_version |
| 139A | version_HT |  |  | msg_EF_version |
| 13B2 | version_EVAC |  |  | msg_EF_version |
| 13CA | version_PRD |  |  | msg_EF_version |
| 13E2 | version_LV |  |  | msg_EF_version |
| 13FA | version_OPTION |  |  | msg_EF_version |
| 1412 | version_LBG |  |  | msg_EF_version |
| 142A | message | message from the bus, up to 128 bytes. Words from offset 42 are bytes 2 and up, in processor order |  | bus_message |
| 14AA | scsi_command | the command bytes from the PC | scsi_get_command | scsi_get_command |
| 16EC | line_profile | 640 bytes for command EC | line_profile_test_unused, msg_6B_line_profile | cdb_EC_read_line_profile, line_profile_clear, msg_6B_line_profile |
| 196C | lv_table_now | table being received, FF = none | msg_6E_lv_tables | msg_6E_lv_tables |
| 196E | lv_table_position | next value, up to 256 | msg_6E_lv_tables | msg_6E_lv_tables |
| 1970 | dc_buffer |  | cdb_DC_read_port | cdb_DC_read_port |
| 1972 | dd_buffer |  |  | cdb_DD_write_port |
| 1974 | c0_buffer_2 |  |  | cdb_C0_bus_send_2 |
| 197A | c0_buffer_4 |  |  | cdb_C0_bus_send_4 |
| 1984 | c0_buffer_8 |  |  | cdb_C0_bus_send_8 |
| 198E | c0_buffer_n | up to 128 bytes for the bus |  | cdb_C0_bus_send_n |
| 1A10 | c8_answer |  | cdb_C8_read_optics | cdb_C8_read_optics |
| 1A14 | c6_answer |  | cdb_C6_read_gun | cdb_C6_read_gun |
| 1A18 | c7_answer | 18 bytes | cdb_C7_read_lab6 | cdb_C7_read_lab6 |
| 1A2A | c4_answer |  | cdb_C4_read_vacuum | cdb_C4_read_vacuum |
| 1A2E | c5_answer |  | cdb_C5_read_lv | cdb_C5_read_lv |
| 1A32 | ca_answer |  | cdb_CA_read_auto | cdb_CA_read_auto |
| 1A36 | cc_answer |  | cdb_CC_read_system | cdb_CC_read_system |
| 1A3A | ce_answer |  | cdb_CE_read_options | cdb_CE_read_options |
| 1A3E | lv_table_0 | 4 tables of 20A bytes: full, 3 size words, step word, 256 values | msg_6E_lv_tables |  |
| 1A40 | lv_table_size_1 |  | msg_6E_lv_tables |  |
| 1A42 | lv_table_size_2 |  | msg_6E_lv_tables |  |
| 1A44 | lv_table_size_3 |  | msg_6E_lv_tables |  |
| 1A46 | lv_table_step |  | msg_6E_lv_tables |  |
| 1A48 | lv_table_values |  | msg_6E_lv_tables |  |
| 1C48 | lv_table_1 |  | msg_6E_lv_tables |  |
| 1E52 | lv_table_2 |  | msg_6E_lv_tables |  |
| 205C | lv_table_3 |  | msg_6E_lv_tables |  |
| 2266 | lv_table | needle table, 100 bytes for command C5 10 | set_lv_table_entry | cdb_C5_read_lv |
| 22CA | memory_mode | 0 running, 1 frozen | set_memory_mode | get_memory_mode |
| 22CC | port218_copy |  | port218_bit0_off, port218_bit0_on, port218_bit1_off and 4 more | port218_bit0_off, port218_bit0_on, port218_bit1_off and 4 more |
| 22CD | port210_copy |  | out_210_bit7, out_210_low | out_210_bit7, out_210_low |
| 22CE | freeze_pending |  | freeze_pending_check, set_freeze_pending | freeze_pending_check |
| 22D0 | mains_60hz |  | set_mains_60Hz | is_mains_60Hz |
| 22D2 | meter_saved_text |  | meter_save_text | meter_restore_text |
| 2952 | bus_tx_write |  | bus_init, bus_queue | bus_queue, bus_queue_room, isr_FE_bus_receive |
| 2953 | bus_tx_step | byte within the frame being sent. As receiver: F1, F4 = skipping someone else's frame | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 2954 | bus_tx_ring | 128 bytes | bus_queue | isr_F9_bus_send |
| 29D4 | bus_timer_on |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 29D5 | bus_nodes_before |  |  | isr_FE_bus_receive |
| 29D6 | bus_nodes | addresses of the boards that answered, 0 at the end | isr_FE_bus_receive, set_required_nodes | isr_F9_bus_send, isr_FE_bus_receive |
| 29F6 | bus_tx_next |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 29F7 | bus_tx_read |  | bus_init, isr_F9_bus_send | bus_queue_room, isr_F9_bus_send, isr_FE_bus_receive |
| 29F8 | bus_tx_length | bytes left to send, or place in the node list | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 29FA | bus_rx_left | bytes left of the frame being received | isr_FE_bus_receive | isr_FE_bus_receive |
| 29FB | bus_rx_room | free places in the receive ring | isr_FE_bus_receive | isr_FE_bus_receive |
| 29FC | bus_rx_read |  | bus_get_message, bus_init | bus_get_message, bus_is_empty, bus_queue and 1 more |
| 29FD | bus_state_ticks |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send |
| 29FE | bus_repeat_wait | 1 = waits for the token to be taken over | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 2A00 | bus_rx_ring | 128 bytes | isr_FE_bus_receive | bus_get_message, isr_FE_bus_receive |
| 2A80 | bus_retry | tries so far | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 2A81 | bus_checksum |  | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 2A82 | bus_own_address | 20 | bus_init | bus_init, isr_F9_bus_send, isr_FE_bus_receive |
| 2A83 | bus_rx_position |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_FE_bus_receive |
| 2A84 | bus_node_asked | node being called | isr_F9_bus_send |  |
| 2A85 | bus_node_now | address being called | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 2A86 | bus_rx_length | FF = no message | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_FE_bus_receive |
| 2A87 | bus_rx_end |  | bus_init, isr_FE_bus_receive | bus_get_message, bus_is_empty, bus_queue and 2 more |
| 2A88 | bus_state |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 2A8A | c_library_variables |  | atexit_unused, call_main, run_atexit and 1 more | atexit_unused, call_main, run_atexit |
| 2C5A | c_heap_variables |  | call_main, free, malloc_unused | free, malloc_unused |
| 2C60 | c_environment |  | parse_environment | parse_environment |

## Registers in memory

Each has 4 bytes: new mark, number, value (low byte first). What they mean: [registers](4-firmware.md#registers).

| Offset | Register | Set by |
|---|---|---|
| 14B4 | 00 EvacMode | set_reg_00_EvacMode |
| 14B8 | 01 EvacSeq | set_reg_01_EvacSeq |
| 14BC | 02 EvacErr | set_reg_02_EvacErr |
| 14C0 | 03 EvacAtt | set_reg_03_EvacAtt |
| 14C4 | 04 PressureAdjMode | set_reg_04_PressureAdjMode |
| 14C8 | 05 Orifice | set_reg_05_Orifice |
| 14CC | 06 ArrivalPressure | set_reg_06_ArrivalPressure |
| 14D0 | 07 ManualPressure | set_reg_07_ManualPressure, set_shown_pressure |
| 14D4 | 08 ValveLockStatus | set_reg_08_ValveLockStatus |
| 14D8 | 09 ValvePosition | set_reg_09_ValvePosition |
| 14DC | 0A SearchStatus | set_reg_0A_SearchStatus |
| 14E0 | 0B AutoPressure | set_reg_0B_AutoPressure |
| 14E4 | 0C SearchError | set_reg_0C_SearchError |
| 14E8 | 0F AlcSeq | set_reg_0F_AlcSeq |
| 14EC | 10 HT | set_reg_10_HT |
| 14F0 | 11 Accv | set_reg_11_Accv |
| 14F4 | 12 Fila | set_reg_12_Fila |
| 14F8 | 13 GunBiasC | set_reg_13_GunBiasC |
| 14FC | 14 GunBiasF | set_reg_14_GunBiasF |
| 1500 | 15 LoadCurr | set_reg_15_LoadCurr |
| 1504 | 20 GunAlinXT | set_reg_20_GunAlinXT |
| 1508 | 21 GunAlinYT | set_reg_21_GunAlinYT |
| 150C | 22 GunAlinXS | set_reg_22_GunAlinXS |
| 1510 | 23 GunAlinYS | set_reg_23_GunAlinYS |
| 1514 | 24 BeamBlank | set_reg_24_BeamBlank |
| 1518 | 30 CL | set_reg_30_CL |
| 151C | 32 OLC | set_reg_32_OLC |
| 1520 | 33 OLF | set_reg_33_OLF |
| 1524 | 34 OLCL_RESET | set_reg_34_OLCL_RESET |
| 1528 | 35 DFCLevel | set_reg_35_DFCLevel |
| 152C | 36 DFC | set_reg_36_DFC |
| 1530 | 37 OLWobb | set_reg_37_OLWobb |
| 1534 | 38 WD | set_reg_38_WD |
| 1538 | 40 StigX | set_reg_40_StigX |
| 153C | 41 StigY | set_reg_41_StigY |
| 1540 | 50 Mag | set_reg_50_Mag |
| 1544 | 51 ScanSpeed | set_reg_51_ScanSpeed |
| 1548 | 52 Scan rotation | set_reg_52_Scan_rotation |
| 154C | 53 Rrd | set_reg_53_Rrd |
| 1550 | 60 FineShiftX | set_reg_60_FineShiftX |
| 1554 | 61 FineShiftY | set_reg_61_FineShiftY |
| 1558 | 62 AfcAlinX | set_reg_62_AfcAlinX |
| 155C | 63 AfcAlinY | set_reg_63_AfcAlinY |
| 1560 | 64 FineShiftSpeed | set_reg_64_FineShiftSpeed |
| 1564 | 65 FineShiftMode | set_reg_65_FineShiftMode |
| 1568 | 70 AfcCurr | set_reg_70_AfcCurr |
| 156C | 71 AfcWobb | set_reg_71_AfcWobb |
| 1570 | 80 Cont | set_reg_80_Cont |
| 1574 | 81 Brt | set_reg_81_Brt |
| 1578 | 82 Ims | set_reg_82_Ims |
| 157C | 83 Polarity | set_reg_83_Polarity |
| 1580 | 84 ShadowLevel | set_reg_84_ShadowLevel |
| 1584 | 85 Polarity | set_reg_85_Polarity |
| 1588 | 86 Suppress | set_reg_86_Suppress |
| 158C | 87 GainFilter | set_reg_87_GainFilter |
| 1590 | 90 ACB | set_reg_90_ACB |
| 1594 | 91 ASD | set_reg_91_ASD |
| 1598 | 92 AFD | set_reg_92_AFD |
| 159C | A0 ? | set_reg_A0 |
| 15A0 | A2 ? | set_reg_A2 |
| 15A4 | A3 ? | set_reg_A3 |
| 15A8 | A4 ? | set_reg_A4 |
| 15AC | A6 ? | set_reg_A6 |
| 15B0 | A7 ? | set_reg_A7 |
| 15B4 | A8 ? | set_reg_A8 |
| 15B8 | AA ? | set_reg_AA |
| 15BC | AB ? | set_reg_AB |
| 15C0 | B0 ? | set_reg_B0 |
| 15C4 | B1 ? | set_reg_B1 |
| 15C8 | B2 ? | set_reg_B2 |
| 15CC | B3 ? | set_reg_B3 |
| 15D0 | B4 OL_WD | set_reg_B4_OL_WD |
| 15D4 | B5 ZsensorOff | set_reg_B5_ZsensorOff |
| 15D8 | B6 ZsensorGain | set_reg_B6_ZsensorGain |
| 15DC | B7 VideoOff | set_reg_B7_VideoOff |
| 15E0 | B8 VideoGain | set_reg_B8_VideoGain |
| 15E4 | 93 AGC | set_reg_93_AGC |
| 15E8 | B9 Zsensor_A_D | set_reg_B9_Zsensor_A_D |
| 15EC | BA Video_A_D | set_reg_BA_Video_A_D |
| 15F0 | C0 PRD_PHOTO | set_reg_C0_PRD_PHOTO |
| 15F4 | C1 VideoPrinter | set_reg_C1_VideoPrinter |
| 15F8 | D0 V_BLK | set_reg_D0_V_BLK |
| 15FC | 94 PHOTO_AUTO | set_reg_94_PHOTO_AUTO |
| 1600 | D1 ? | set_reg_D1 |
| 1604 | BB ? | set_reg_BB |
| 1608 | BC ? | set_reg_BC |
| 160C | F0 VsitfStatus | set_reg_F0_VsitfStatus |
| 1610 | F1 VentLockMode | set_reg_F1_VentLockMode |
| 1614 | C2 EsitfStatus | set_reg_C2_EsitfStatus |
| 1618 | C3 EsitfExt | set_reg_C3_EsitfExt |
| 161C | C4 EsitfCh | set_reg_C4_EsitfCh |
| 1620 | C5 EsitfPort | set_reg_C5_EsitfPort |
| 1624 | C6 EsitfErr | set_reg_C6_EsitfErr |
| 1628 | F3 PcdStatus | set_reg_F3_PcdStatus |
| 162C | F2 PcdMode | set_reg_F2_PcdMode |
| 1630 | F4 PcdWarning | set_reg_F4_PcdWarning |
| 1634 | D3 BcxStatus | set_reg_D3_BcxStatus |
| 1638 | D4 BcxMode | set_reg_D4_BcxMode |
| 163C | D5 BcxPosMode | set_reg_D5_BcxPosMode |
| 1640 | D6 BcxCh | set_reg_D6_BcxCh |
| 1644 | D7 BcxSignal | set_reg_D7_BcxSignal |
| 1648 | D8 BcxTime | set_reg_D8_BcxTime |
| 164C | D2 BcxLsp | set_reg_D2_BcxLsp |
| 1650 | D9 line profile | msg_6B_line_profile |
| 1654 | DC BcxHorOffset | set_reg_DC_BcxHorOffset |
| 1658 | DD BcxVertOffset | set_reg_DD_BcxVertOffset |
| 165C | DA BcxHorGain | set_reg_DA_BcxHorGain |
| 1660 | DB BcxVertGain | set_reg_DB_BcxVertGain |
| 1664 | BD WdZsensor | set_reg_BD_WdZsensor |
| 1668 | 95 ACCV_AUTO | set_reg_95_ACCV_AUTO |
| 166C | 16 FilaLamp | set_reg_16_FilaLamp |
| 1670 | 19 FilaMode | set_reg_19_FilaMode |
| 1674 | E9 VT1 | set_reg_E9_VT1 |
| 1678 | EA VT3 | set_reg_EA_VT3 |
| 167C | EB ChamberPressure | set_reg_EB_ChamberPressure |
| 1680 | EC GunPressure | set_reg_EC_GunPressure |
| 1684 | ED SipMode | set_reg_ED_SipMode |
| 1688 | EE SipPowerMode | set_reg_EE_SipPowerMode |
| 168C | EF UHV_ProtectionMode | set_reg_EF_UHV_ProtectionMode |
| 1690 | AC ? | set_reg_AC |
| 1694 | AE ? | set_reg_AE |
| 1698 | AF ? | set_reg_AF |
| 169C | F6 EvacPermission | set_reg_F6_EvacPermission |
| 16A0 | F7 VentPermission | set_reg_F7_VentPermission |
| 16A4 | F8 LvPermission | set_reg_F8_LvPermission |
| 16A8 | F9 AlcEvacPermission | set_reg_F9_AlcEvacPermission |
| 16AC | FA AlcVentPermission | set_reg_FA_AlcVentPermission |
| 16B0 | FB EvacSwitch_ON | set_reg_FB_EvacSwitch_ON |
| 16B4 | FC CRU_TSLD_HS_SHIC_StageTyp | set_reg_FC_CRU_TSLD_HS_SHIC_StageTyp |
| 16B8 | C7 AGB | set_reg_C7_AGB |
| 16BC | C8 OLWD_AdjMode | set_reg_C8_OLWD_AdjMode |
| 16C0 | C9 AD_AdjMode | set_reg_C9_AD_AdjMode |
| 16C4 | CA Zsensor_AdjMode | set_reg_CA_Zsensor_AdjMode |
| 16C8 | CB StigXWobbMode | set_reg_CB_StigXWobbMode |
| 16CC | CC StigYWobbMode | set_reg_CC_StigYWobbMode |
| 16D0 | 48 ValveErr | set_reg_48_ValveErr |
| 16D4 | 49 LvValveAdjMode | set_reg_49_LvValveAdjMode |
| 16D8 | 4A LvMonMode | set_reg_4A_LvMonMode |
| 16DC | 4B LvTableEnd | clear_reg_4B, set_reg_4B_LvTableEnd |
| 16E0 | 25 EmpMode | set_reg_25_EmpMode |
| 16E4 | 1A Fila_D_A | set_reg_1A_Fila_D_A |
| 16E8 | 5E MagRatio | set_reg_5E_MagRatio |

## Ports

| Port | Name | Used by |
|---|---|---|
| 0100 | image_bank bits 0 to 7: 00 to 1D image, 1E and 1F averaging table, 80 none, 9D characters | select_bank, start |
| 0120 | scsi_own_number BDID: from the STATUS switch | scsi_init |
| 0122 | scsi_control SCTL: reset, parity, interrupts | scsi_init |
| 0124 | scsi_command SCMD: E0 = answer request, C0 = end it, 00 = bus free | scsi_bus_free, scsi_get_command, scsi_init, scsi_run_transfer, scsi_send_message and 1 more |
| 0128 | scsi_interrupt_status INTS: read, then written back to clear | scsi_interrupt, scsi_run_transfer |
| 012A | scsi_lines PSNS: the SCSI lines as they are. Written: SDGC | scsi_get_command, scsi_send_message, scsi_send_status |
| 012C | scsi_state SSTS | scsi_interrupt |
| 0130 | scsi_phase PCTL: 3 status, 7 message in, 0/1 data | scsi_data_phase, scsi_data_phase_long, scsi_get_command, scsi_init, scsi_send_message and 1 more |
| 0136 | scsi_temp TEMP: one byte by hand | scsi_get_command, scsi_init, scsi_send_message, scsi_send_status |
| 0138 | scsi_count_high TCH | scsi_data_phase, scsi_data_phase_long, scsi_init |
| 013A | scsi_count_middle TCM | scsi_data_phase, scsi_data_phase_long, scsi_init |
| 013C | scsi_count_low TCL | scsi_data_phase, scsi_data_phase_long, scsi_init |
| 0150 | status_in bit 0 printer busy, bit 7 image board ready | average_lut_build, cdb_D2_test_pattern, cdb_D3_fill_bank, cdb_E0_write_lut, cdb_E8_read_image and 5 more |
| 0160 | printer_start bit 0. Also set back to 0 when the printer has finished | photo_start, photo_status_check |
| 0170 | mag_code_nm11 8 bits | out_170_mag_code |
| 0200 | scsi_address_switch STATUS switch | scsi_init |
| 0202 | rs485_driver bit 0: 1 = driver on | bus_init, isr_F9_bus_send |
| 0210 | image_source bit 7: X-ray signal | out_210_bit7, out_210_low |
| 0212 | cursor_y2 8 bits, units of 2 picture lines | out_212 |
| 0214 | cursor_y1 8 bits, units of 2 picture lines | out_214 |
| 0216 | scan_timing  | set_scan_mode |
| 0218 | scan_format bits 7 to 5 format, 3 frozen, 1 keep, 0 scan runs | port218_bit0_off, port218_bit0_on, port218_bit1_off, port218_bit1_on, port218_bit3_off and 2 more |
| 021A | cursor_kind  | out_21A |
| 021C | cursor_x2 units of 2 pixels, 0 to 319 wanted, but only the low 8 bits are written | out_21C |
| 021E | cursor_x1 units of 2 pixels, 0 to 319 wanted, but only the low 8 bits are written | out_21E |
| 0220 | dac_palette_address picture grey levels | palette_init |
| 0222 | dac_palette_data three writes a step: red, green, blue | palette_init |
| 0224 | dac_pixel_mask always FF | palette_init, start |
| 0228 | dac_overlay_address  | palette_init |
| 022A | dac_overlay_data colours of text, cursor and background | palette_init |
| F800 | v50_interrupt_control end of interrupt 20, or 26 for interrupt 6 | cpu_init_unused, freeze_pending_check, interrupt_controller_init, isr_F8_tick, isr_F9_bus_send and 8 more |
| F802 | v50_interrupt_mask 1 = off. Bit 0 tick, 1 bus sent, 2 not used, 5 SCSI, 6 bus received, 7 frame | bus_init, cpu_init_unused, enable_tick, frame_interrupt_off, frame_interrupt_on and 3 more |
| F808 | v50_counter_0  | cpu_init_unused, timer0_init |
| F80A | v50_counter_1  | cpu_init_unused, timer1_init |
| F80C | v50_counter_2  | cpu_init_unused, timer2_init |
| F80E | v50_counter_control  | cpu_init_unused, timer0_init, timer1_init, timer2_init |
| F810 | v50_serial_data RS485 | bus_init, isr_F9_bus_send, isr_FE_bus_receive |
| F812 | v50_serial_command 35 receive only, 31 send. Read: bits 5 to 3 = faults | bus_init, isr_F9_bus_send, isr_FE_bus_receive, serial_init |
| F814 | v50_serial_mode 4E: 8 data bits, no parity, 1 stop bit | bus_init, serial_init |
| F816 | v50_serial_mask bit 1 = sent interrupt off, bit 0 = received interrupt off | bus_init, isr_F9_bus_send, isr_FE_bus_receive, serial_init |
| F820 | v50_dma_init  | scsi_init |
| F821 | v50_dma_channel 0 | dma_setup, dma_setup_2 |
| F822 | v50_dma_count length - 1 | dma_setup, dma_setup_2 |
| F824 | v50_dma_address low 16 bits | dma_setup, dma_setup_2 |
| F826 | v50_dma_address_high  | dma_setup, dma_setup_2 |
| F828 | v50_dma_control  | scsi_init |
| F82A | v50_dma_mode 44 into memory, 48 out of memory: one byte at a time | dma_setup, dma_setup_2 |
| F82F | v50_dma_mask E = only channel 0 | dma_setup, dma_setup_2 |
| FFE9 | v50h_baud_divider 40 | bus_init, serial_init |
| FFED | v50h_register 0 | cpu_init |
| FFF0 | v50_timer_clock TCKS, 0 = all from the external clock input | cpu_init, cpu_init_unused |
| FFF2 | v50_refresh RFC, 92 = every 15.5 µs | cpu_init, cpu_init_unused |
| FFF4 | v50_wait_memory WMB, 73 = low 512 KB, middle 80000-DFFFF, high 128 KB | cpu_init, cpu_init_unused |
| FFF5 | v50_wait_1 WCY1, 44 = one wait for ports and middle memory, none for the rest | cpu_init, cpu_init_unused |
| FFF6 | v50_wait_2 WCY2, 04 = one wait for DMA, none for refresh | cpu_init |
| FFF7 | v50h_control SCTL | cpu_init, cpu_init_unused |
| FFF8 | v50_serial_at 10: serial port at F810 | cpu_init, cpu_init_unused |
| FFF9 | v50_timer_at 08: timers at F808 | cpu_init, cpu_init_unused |
| FFFA | v50_interrupt_at 00: interrupts at F800 | cpu_init, cpu_init_unused |
| FFFB | v50_dma_at 20: DMA at F820 | cpu_init, cpu_init_unused |
| FFFC | v50_inside_at F8 | cpu_init, cpu_init_unused |
| FFFD | v50_inside_on 0F: all four on | cpu_init, cpu_init_unused |
| FFFE | v50_pins OPCN | cpu_init, cpu_init_unused |
