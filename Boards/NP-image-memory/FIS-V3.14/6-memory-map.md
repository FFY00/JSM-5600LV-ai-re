# Memory map

Variables, tables and ports of the program. Made by the same script as [the routines](5-routines.md), from [names.txt](tools/names.txt).

## Whole memory

<!-- hand -->
| Linear address | What | |
|---|---|---|
| 00000–003FF | Interrupt vectors | Used: 000 (divide error), 3E0 (F8, tick), 3E4 (F9, bus sent), 3E8 (FA, NM12), 3F4 (FD, SCSI), 3F8 (FE, bus received), 3FC (FF, frame end) |
| 00400–0561F | Variables, see below | Lost at power-off |
| 05620–0661F | Stack, 4 KB | |
| 06620–3FFFF | Not used | 87% of the 256 KB in U63 and U64. A fault up there has no effect |
| 80000–BFFFF | Window into the image memory, 256 KB | The bank comes from port 100 |
| E0000–EFFFF | First half of U20 and U21 | Empty (FF) |
| F0000–FFFFF | Program | 47,900 bytes of instructions. The start values of the variables are in it too |

*[F: FB2DC, FBD1A, F572C; S: 49, 50]*

**No memory test.** The program never tests U63 and U64. A fault in the lowest 26 KB gives odd values or a hang, not a message. *[F: whole program]*

**The fields of the photo text** (kV, magnification, scale, number, title and so on) all have the same set of variables: `field_on` = allowed by the field mask, `shown` = the PC wants it, `new` = draw it at the next 50 ms, then value, column and row. *[F]*
<!-- end -->

## Data segment

Offsets in segment 0040. Linear address = offset + 400 (hex). The first part is copied from the ROM at start-up, the rest starts at 0. Tables of 2 or more bytes are given at their first byte.

| Offset | Name | Meaning | Written by | Read by |
|---|---|---|---|---|
| 0004 | null_segment_text | C library text, checked at exit | restore_vectors |  |
| 000C | own_version_name | "FIS     " |  | copy_own_version |
| 0015 | own_version_number | "Ver.3.14" |  | copy_own_version |
| 001E | own_version_date |  |  | copy_own_version |
| 0027 | text_initialize | "Initialize" |  | main |
| 0032 | capture_counter | frames counted for single capture and pre-scan | isr_FF_frame_end | isr_FF_frame_end |
| 0033 | acquire_counter | frames counted for the acquisition | isr_FF_frame_end | isr_FF_frame_end |
| 0034 | link_state | position in the message being received from NM12 | link_poll | link_poll |
| 0036 | link_bytes_left |  | link_poll | link_poll |
| 0038 | link_hello | sent to NM12 after connecting |  | link_try_connect |
| 003F | text_write_00 | "Write 00" |  | link_try_connect |
| 0043 | text_divide |  |  | divide_error |
| 0045 | text_link_ok | "OK" |  | link_connect |
| 0048 | text_link_failed | "NG" |  | link_connect |
| 004E | link_operator_flag | 1 after event 21, 0 after 20 | link_msg_0444_events | link_msg_0444_events |
| 0050 | link_is_up |  | set_link_up | get_link_up |
| 0052 | month_names | 12 far pointers JAN to DEC are at 1738 |  |  |
| 0082 | link_board_names | 1st, 2nd, 3rd EV, 3rd ST, 3rd HT |  | link_msg_0F01_version |
| 00AF | text_esitf_ext |  |  | link_msg_0460_esitf |
| 00BA | text_reply_ppi |  |  | link_msg_10_reply |
| 00C6 | scsi_command_waiting | 1 = the SCSI chip has received a command | scsi_clear_selected, set_scsi_request | scsi_is_selected |
| 00C7 | scsi_status_byte |  | scsi_set_status | scsi_send_message |
| 00C8 | scsi_transfer_direction |  | scsi_data_phase, scsi_data_phase_long | scsi_run_transfer |
| 00CA | something_new | 1 = a register is new since the PC last read | clear_new_marks, mark_something_new | is_something_new |
| 00CC | sense_key | for command 03: 2, 6 or 9 | cdb_00_test_ready, cdb_02_anything_new, cdb_03_request_sense and 6 more | cdb_03_request_sense |
| 00CE | sense_code | 04, 29, 80, 81, 82 | cdb_00_test_ready, cdb_02_anything_new, cdb_03_request_sense and 6 more | cdb_03_request_sense |
| 00D0 | first_poll | 1 until the first command 02 after start | set_first_poll | is_first_poll |
| 00D2 | awaited_report | first byte of the bus answer an FA waits for, FF = none | set_awaited_report | get_awaited_report |
| 00D4 | unused_word_04D4 |  | set_04D4_unused | get_04D4_unused |
| 00D6 | link_flags_1 |  | cdb_FA_bus_send_wait | link_auto_function |
| 00D7 | link_flags_2 |  | cdb_FA_bus_send_wait | link_auto_function |
| 00D8 | sense_data | answer to command 03 | cdb_03_request_sense | cdb_03_request_sense |
| 00EA | inquiry_data | answer to command 12 |  |  |
| 010E | inquiry_data_lun | answer to command 12 with a LUN |  | cdb_12_inquiry |
| 0132 | palette_table | 16 overlay colours: 0 unused, 1 to 3 and 5 to 7 white, 4 and 8 to 15 black |  | palette_init |
| 0142 | text_attribute | 0 normal, 1 inverse | set_text_attribute | put_char_attr, put_chars, put_string |
| 0146 | field_attribute | 1 = the text fields are inverse | photo_text_set_inverse | blank_accv, blank_last_field, blank_magnification and 18 more |
| 0148 | mode_reset |  | photo_text_clear_values, photo_text_init | choose_signal_or_pressure, set_accv, set_cl_for_spot_size and 7 more |
| 014A | text_start_columns | 1A 28 |  | photo_text_clear_lines, photo_text_init, photo_text_set_inverse and 1 more |
| 014C | text_start_rows |  |  | photo_text_clear_lines, photo_text_init, photo_text_set_inverse and 1 more |
| 014E | accv_field_on |  | photo_text_field_mask, photo_text_init | draw_accv |
| 0150 | accv_shown |  | show_accv | photo_text_draw_all, photo_text_refresh, show_accv |
| 0152 | accv_new |  | photo_text_refresh, set_accv | photo_text_refresh |
| 0154 | accv_code |  | clear_accv, photo_text_show_label, set_accv | clear_accv, draw_accv |
| 0156 | accv_column |  |  | blank_accv, draw_accv |
| 0157 | accv_row |  |  | blank_accv, draw_accv |
| 0158 | accv_labels | 57 far pointers: 30 kV to 0.1 kV |  | draw_accv |
| 0392 | mag_field_on |  | photo_text_field_mask, photo_text_init | draw_magnification, draw_scale_bar, draw_scale_value |
| 0394 | mag_shown |  | show_magnification | photo_text_draw_all, photo_text_refresh, show_magnification |
| 0396 | mag_new |  | photo_text_refresh, set_magnification | photo_text_refresh |
| 0398 | mag_code |  | clear_magnification, photo_text_show_label, set_magnification | clear_magnification, draw_magnification, draw_scale_bar and 1 more |
| 039A | mag_column |  |  | blank_magnification, draw_magnification |
| 039B | mag_row |  |  | blank_magnification, draw_magnification |
| 039C | mag_table | 6 bytes for each code 00 to 87: text pointer, scale text, bar |  | draw_magnification, draw_scale_bar, draw_scale_value |
| 0CFC | scale_shown |  | show_scale_value | photo_text_draw_all, photo_text_refresh, show_scale_value |
| 0D01 | scale_text_column |  |  | blank_scale_value, draw_scale_value |
| 0D02 | scale_text_row |  |  | blank_scale_value, draw_scale_value |
| 0D04 | scale_texts | 14 x 5: 1mm to 50nm, then an empty one |  |  |
| 0D50 | scale_bar_shown |  | show_scale_bar | show_scale_bar |
| 0D55 | scale_bar_column |  |  | blank_scale_bar, draw_scale_bar |
| 0D56 | scale_bar_row |  |  | blank_scale_bar, draw_scale_bar |
| 0D58 | scale_bar_shapes | 20 x 8 characters |  |  |
| 0DF8 | number_field_on |  | photo_text_field_mask, photo_text_init | draw_photo_number |
| 0DFA | number_shown |  | show_photo_number | photo_text_draw_all, photo_text_refresh, show_photo_number |
| 0DFC | number_new |  | photo_text_refresh, set_photo_number | photo_text_refresh |
| 0DFE | number_text |  |  | clear_photo_number, draw_photo_number, photo_text_show_label and 1 more |
| 0E03 | number_blank |  |  | clear_photo_number, set_photo_number |
| 0E08 | number_column |  |  | blank_photo_number, draw_photo_number |
| 0E09 | number_row |  |  | blank_photo_number, draw_photo_number |
| 0E0A | last_field_shown |  | show_last_field | blank_last_field, choose_last_field, choose_signal_or_pressure and 3 more |
| 0E1A | last_field_column |  |  | blank_last_field |
| 0E1B | last_field_row |  |  | blank_last_field |
| 0E1C | last_field_choice | 0 title, 1 second text, 2 automatic data | choose_last_field | choose_last_field, choose_signal_or_pressure, draw_last_field and 1 more |
| 0E1E | title_field_on |  | photo_text_field_mask, photo_text_init | draw_title |
| 0E22 | title_new |  | photo_text_refresh, set_title | photo_text_refresh |
| 0E24 | title_text |  |  | clear_title, draw_title, photo_text_show_label and 1 more |
| 0E2F | title_blank |  |  | clear_title, set_title |
| 0E3A | title_column |  |  | draw_title |
| 0E3B | title_row |  |  | draw_title |
| 0E3C | second_field_on |  | photo_text_field_mask, photo_text_init | draw_second_text |
| 0E40 | second_new |  | photo_text_refresh, set_second_text | photo_text_refresh |
| 0E42 | second_text |  |  | clear_second_text, draw_second_text, photo_text_show_label and 1 more |
| 0E4C | second_blank |  |  | clear_second_text, set_second_text |
| 0E56 | second_column |  |  | draw_second_text |
| 0E57 | second_row |  |  | draw_second_text |
| 0E88 | month_texts | JAN to DEC |  |  |
| 0EBE | wd_field_on |  | photo_text_field_mask, photo_text_init | draw_wd |
| 0EC2 | wd_new |  | photo_text_refresh, set_wd | photo_text_refresh |
| 0EC4 | wd_value | 0.1 mm | clear_wd, photo_text_show_label, set_wd | clear_wd, draw_wd |
| 0EC8 | wd_column |  |  | draw_wd |
| 0EC9 | wd_row |  |  | draw_wd |
| 0ECA | spot_field_on |  | photo_text_field_mask, photo_text_init | draw_spot_size |
| 0ECE | spot_new |  | photo_text_refresh, set_cl_for_spot_size | photo_text_refresh |
| 0ED0 | cl_value | register 30 | clear_spot_size, photo_text_show_label, set_cl_for_spot_size | clear_spot_size, draw_spot_size |
| 0ED4 | spot_column |  |  | draw_spot_size |
| 0ED5 | spot_row |  |  | draw_spot_size |
| 0ED6 | spot_table_choice |  | set_spot_table | draw_spot_size |
| 0ED8 | spot_table_1 | 100 pairs of limits of CL |  | draw_spot_size |
| 1068 | spot_table_2 | the same for models 5550, 5650 and 5950 |  | blank_signal_or_pressure, draw_spot_size |
| 11FA | signal_or_pressure | 0 signal, 1 pressure | choose_signal_or_pressure | draw_signal_or_pressure, photo_text_refresh |
| 11FC | signal_field_on |  | photo_text_field_mask, photo_text_init | draw_signal_name, draw_signal_or_pressure |
| 1200 | signal_new |  | photo_text_refresh, set_signal | photo_text_refresh |
| 1202 | signal_code |  | clear_signal, draw_signal_name, photo_text_show_label and 1 more | clear_signal, draw_signal_name |
| 1204 | signal_column |  |  | draw_signal_name |
| 1205 | signal_row |  |  | draw_signal_name |
| 1206 | gain_filter_value | stored, never shown | set_gain_filter |  |
| 1208 | signal_names | 24 far pointers |  | draw_signal_name |
| 1268 | signal_texts |  |  |  |
| 12C8 | pressure_field_on |  | photo_text_field_mask, photo_text_init | draw_pressure, draw_signal_or_pressure, photo_text_field_mask |
| 12CC | pressure_new |  | photo_text_refresh, set_pressure | photo_text_refresh |
| 12CE | pressure_value | Pa | clear_pressure, draw_pressure, photo_text_show_label and 1 more | clear_pressure, draw_pressure |
| 12D2 | pressure_column |  |  | draw_pressure |
| 12D3 | pressure_row |  |  | draw_pressure |
| 12D4 | blank_lines_1 | 4 x 41 spaces |  | photo_text_clear_lines |
| 1378 | blank_lines_2 |  |  | photo_text_set_inverse |
| 141C | blank_lines_3 |  |  | photo_text_init |
| 14C0 | blank_accv |  |  | blank_accv |
| 14C6 | blank_mag |  |  | blank_magnification |
| 14CF | blank_scale |  |  | blank_scale_value |
| 14D5 | blank_bar |  |  | blank_scale_bar |
| 14DE | blank_number |  |  | blank_photo_number |
| 14E3 | start_wd | "00" |  | draw_wd |
| 14E6 | start_spot |  |  | draw_spot_size |
| 14E9 | blank_signal |  |  | blank_signal_or_pressure |
| 14EF | blank_pressure |  |  | draw_pressure |
| 14F3 | blank_lines_4 | 4 x 41 spaces, for the stored label |  | photo_text_show_label |
| 1598 | meter_choice | 1 = the PC wants the exposure meter | meter_select | get_meter_choice |
| 159A | meter_on | 1 = drawn now | meter_hide, meter_show | is_meter_on, meter_select |
| 159C | meter_allowed | 1 in scan modes 0 and 15 | set_meter_allowed | get_meter_allowed_unused, meter_select |
| 159E | meter_contrast | -8 to +8 | msg_61_meter_bars | msg_61_meter_bars |
| 159F | meter_brightness |  | msg_61_meter_bars | msg_61_meter_bars |
| 15A0 | meter_mark_column_1 |  | msg_61_meter_bars | msg_61_meter_bars |
| 15A1 | meter_mark_column_2 |  | msg_61_meter_bars | msg_61_meter_bars |
| 15A2 | meter_text_1_ptr |  |  | meter_show |
| 15A6 | meter_text_2_ptr |  |  | meter_show |
| 15AA | meter_text_contrast | CNT----- |  |  |
| 15BF | meter_text_brightness | BRT----- |  |  |
| 15D4 | link_text_1 |  |  | msg_43_vent |
| 15E6 | link_text_low_vacuum |  |  | msg_71_low_vacuum |
| 15EC | version_board_names | 10 texts |  | msg_EF_version |
| 1650 | text_timer6_timeout |  |  | timed_jobs |
| 1660 | text_autodata |  |  | link_msg_0811_auto_data |
| 168E | link_hv_ready |  | set_link_hv_ready | get_link_hv_ready |
| 1694 | c_library_variables |  | sbrk_unused, start | sbrk_unused, start |
| 1738 | month_ptrs |  |  |  |
| 1768 | mag_values | 160 long words, used only for the 5900 link |  |  |
| 19E8 | accv_values | 55 long words, used only for the 5900 link |  |  |
| 1AC4 | link_auto_messages |  |  |  |
| 1B0A | link_ack_lv |  |  |  |
| 1B10 | link_ack_auto |  |  |  |
| 1B16 | version_table | 24 bytes a board: name, version, date |  | copy_own_version, version_table_ptr |
| 1C06 | model_number | 1388 to 173E = 5000 to 5950 | read_model_switch | get_model_number |
| 1C08 | model_is_5900 |  | read_model_switch | is_5900_family |
| 1C0A | link_message_buffer | 1024 bytes | link_poll | link_poll |
| 200A | link_ring |  | link_receive_byte | link_get_byte, link_receive_byte |
| 240A | link_ring_read |  | link_get_byte, link_init, link_receive_byte | link_get_byte, link_receive_byte |
| 240C | link_ring_write |  | link_init, link_receive_byte | link_receive_byte |
| 240E | link_ring_count |  | link_get_byte, link_init, link_receive_byte | link_bytes_waiting, link_get_byte |
| 2410 | link_pending |  | set_link_pending | get_link_pending |
| 2412 | link_auto_kind |  | link_start_auto_1, link_start_auto_2, link_start_auto_3 and 1 more | link_auto_finish |
| 251E | fa_buffer | data of command FA: flags, length, bytes |  | cdb_FA_bus_send_wait |
| 291E | dc_buffer |  | cdb_DC_read_port | cdb_DC_read_port |
| 2920 | dd_buffer |  |  | cdb_DD_write_port |
| 2922 | c0_2_buffer |  |  | cdb_C0_bus_send_2_body |
| 2928 | c0_4_buffer |  |  | cdb_C0_bus_send_4 |
| 2932 | c0_8_buffer |  |  | cdb_C0_bus_send_8 |
| 293C | c0_n_buffer |  |  | cdb_C0_bus_send_n |
| 29BE | c8_answer |  | cdb_C8_read_optics | cdb_C8_read_optics |
| 29C2 | c6_answer |  | cdb_C6_read_gun | cdb_C6_read_gun |
| 29C6 | c7_answer | 18 bytes | cdb_C7_read_lab6 | cdb_C7_read_lab6 |
| 29D8 | c4_answer |  | cdb_C4_read_vacuum | cdb_C4_read_vacuum |
| 29DC | c5_answer |  | cdb_C5_read_lv | cdb_C5_read_lv |
| 29E0 | ca_answer |  | cdb_CA_read_auto | cdb_CA_read_auto |
| 29E4 | cb_answer |  | cdb_CB_read_stage | cdb_CB_read_stage |
| 29E8 | cc_answer |  | cdb_CC_read_system | cdb_CC_read_system |
| 29EC | ce_answer |  | cdb_CE_read_options | cdb_CE_read_options |
| 29F0 | ed_answer | for ED with a number other than 82 and 84. Always 0, nothing writes here |  | cdb_ED_read_auto_data |
| 29F4 | link_events | 5 x 6 bytes for command D1 | cdb_D1_read_events, link_msg_000A_events | cdb_D1_read_events, link_msg_000A_events |
| 2A12 | memory_mode | 0 running, 1 frozen | set_memory_mode | get_memory_mode |
| 2A14 | scan_mode |  | set_scan_mode | get_scan_mode |
| 2A16 | port218_copy |  | port218_bit0_off, port218_bit0_on, port218_bit1_off and 4 more | port218_bit0_off, port218_bit0_on, port218_bit1_off and 4 more |
| 2A17 | port210_copy |  | port210_bit7, port210_low_bits | port210_bit7, port210_low_bits |
| 2A18 | port320_copy |  | port320_bit7, port320_bits1_2 | port320_bit7, port320_bits1_2 |
| 2A19 | port330_copy |  | port330_bit0 | port330_bit0 |
| 2A1A | freeze_pending |  | freeze_pending_check, set_freeze_pending | freeze_pending_check |
| 2A1C | frame_ended |  | frame_end_report, set_frame_end_flag | frame_end_report |
| 2A1E | mains_60hz |  | set_mains_frequency | is_mains_60Hz |
| 2A20 | meter_saved_text |  | meter_save_text | meter_restore_text |
| 30A0 | pc_alive |  | set_pc_alive | get_pc_alive |
| 30A2 | bus_message_bytes | the message being handled |  | bus_message |
| 30E2 | bus_message_words | the same, as words with the high byte first |  | bus_message |
| 3122 | job_every_tick |  | tick_5ms, timed_jobs | timed_jobs |
| 3124 | job_freeze_250ms |  | tick_5ms, timed_jobs | timed_jobs |
| 3126 | job_photo_text_50ms |  | tick_5ms, timed_jobs | timed_jobs |
| 3128 | job_evac_request_500ms |  | tick_5ms, timed_jobs | timed_jobs |
| 312A | job_pc_watchdog |  | tick_5ms, timed_jobs | timed_jobs |
| 312C | job_report_timeout |  | tick_5ms, timed_jobs | timed_jobs |
| 312E | pc_was_silent |  | set_pc_was_silent | get_pc_was_silent |
| 3130 | pc_watchdog_on |  | panel_watchdog_start, panel_watchdog_stop | tick_5ms |
| 3132 | report_timer_on |  | report_timer_start, report_timer_stop, tick_5ms | tick_5ms |
| 3134 | pc_watchdog_ticks | to 500 | panel_watchdog_start, tick_5ms | tick_5ms |
| 3136 | report_timer_ticks | to 200 | report_timer_start, tick_5ms | tick_5ms |
| 3138 | tick_count_every |  | tick_5ms | tick_5ms |
| 313A | freeze_ticks | to 50 | tick_5ms | tick_5ms |
| 313C | photo_text_ticks | to 10 | tick_5ms | tick_5ms |
| 313E | evac_request_ticks | to 100 | tick_5ms | tick_5ms |
| 3140 | lv_table | 100 bytes for command C5 10 | set_lv_table_entry | lv_table_ptr |
| 31A4 | line_profile | 640 bytes for command EC | msg_6B_line_profile | cdb_EC_read_line_profile, line_profile_clear, msg_6B_line_profile |
| 3424 | lv_picture_blocks |  | link_msg_0F08_lv_picture | link_msg_0F08_lv_picture |
| 3426 | lv_picture_block_number |  | link_msg_0F08_lv_picture | link_msg_0F08_lv_picture |
| 3428 | lv_picture_position |  | link_msg_0F08_lv_picture | link_msg_0F08_lv_picture |
| 342A | auto_data_position |  | link_msg_0811_auto_data | link_msg_0811_auto_data |
| 342C | spot_strings | 4 x 20 bytes for command CE 80 |  | cdb_CE_80_spot_texts |
| 347C | auto_data | search curve, for command ED 84. Room for 3,072 words, the program does not check |  | cdb_ED_82_read_lv_picture, cdb_ED_84_read_curve |
| 4C7C | semdata_ready |  | set_semdata_ready | get_semdata_ready |
| 4C7D | autodata_ready |  | set_autodata_ready | get_autodata_ready |
| 4C7E | autodata_size |  | set_autodata_size | get_autodata_size |
| 4C80 | autodata_position |  | autodata_add_word, set_autodata_position | autodata_add_word |
| 4C82 | holder |  | set_holder | get_holder |
| 4C84 | link_auto_running |  | set_link_auto_running | get_link_auto_running |
| 4EE6 | prescan_on | C1 | set_prescan | get_prescan |
| 4EE8 | acquire_on | C1 | set_acquire | get_acquire |
| 4EEA | prescan_frames |  | set_prescan_frames | get_prescan_frames |
| 4EEB | acquire_frames |  | set_acquire_frames | get_acquire_frames |
| 4EEE | single_capture_on |  | set_single_capture | get_single_capture |
| 4EF0 | single_capture_frames |  | set_single_capture_frames | get_single_capture_frames |
| 4EF2 | bus_rx_room | free bytes of the receive ring | isr_FE_bus_receive | isr_FE_bus_receive |
| 4EF3 | bus_rx_bytes_left |  | isr_FE_bus_receive | isr_FE_bus_receive |
| 4EF4 | bus_rx_full | 1 = the message was refused | isr_FE_bus_receive | isr_FE_bus_receive |
| 4EF5 | bus_rx_length | FF = no message | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_FE_bus_receive |
| 4EF6 | bus_rx_ring | 128 bytes | isr_FE_bus_receive | bus_get_message, isr_FE_bus_receive |
| 4F76 | bus_rx_position |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_FE_bus_receive |
| 4F77 | bus_tx_last_node |  | isr_F9_bus_send |  |
| 4F78 | bus_rx_checksum |  | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 4F79 | bus_node_now | address being called | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 4F7A | bus_own_address | 20 | bus_init | bus_init, isr_F9_bus_send, isr_FE_bus_receive |
| 4F7B | bus_state_ticks |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send |
| 4F7C | bus_state |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 4F7D | bus_rx_read |  | bus_get_message, bus_init | bus_get_message, bus_is_empty, bus_queue and 1 more |
| 4F7E | bus_rx_end |  | bus_init, isr_FE_bus_receive | bus_get_message, bus_is_empty, bus_queue and 2 more |
| 4F7F | bus_retry_count |  | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 4F80 | bus_tx_ring | 128 bytes | bus_queue | isr_F9_bus_send |
| 5000 | bus_timer_on |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 5001 | bus_tx_read |  | bus_init, isr_F9_bus_send | bus_queue_room, isr_F9_bus_send, isr_FE_bus_receive |
| 5002 | bus_node_index |  | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 5003 | bus_tx_next |  | bus_init, isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 5004 | bus_tx_write |  | bus_init, bus_queue | bus_queue, bus_queue_room, isr_FE_bus_receive |
| 5005 | bus_tx_step |  | isr_F9_bus_send, isr_FE_bus_receive | isr_F9_bus_send, isr_FE_bus_receive |
| 5006 | bus_nodes | required boards, then the ones found | isr_FE_bus_receive, set_required_nodes | isr_F9_bus_send, isr_FE_bus_receive |

## Registers in memory

Each has 4 bytes: new mark, number, value (low byte first). What they mean: [registers](4-firmware.md#registers).

| Offset | Register | Set by |
|---|---|---|
| 4C86 | 00 EvacMode | set_vacuum_mode |
| 4C8A | 01 EvacSeq | set_reg_01_EvacSeq |
| 4C8E | 02 EvacErr | set_reg_02_EvacErr |
| 4C92 | 03 EvacAtt | set_reg_03_EvacAtt |
| 4C96 | 04 PressureAdjMode | msg_71_low_vacuum |
| 4C9A | 05 Orifice | msg_71_low_vacuum |
| 4C9E | 06 ArrivalPressure | msg_71_low_vacuum |
| 4CA2 | 07 ManualPressure | msg_71_low_vacuum, set_reg_07_quietly, set_vacuum_mode |
| 4CA6 | 08 ValveLockStatus | msg_71_low_vacuum |
| 4CAA | 09 ValvePosition | msg_71_low_vacuum |
| 4CAE | 0A SearchStatus | msg_71_low_vacuum |
| 4CB2 | 0B AutoPressure | msg_71_low_vacuum |
| 4CB6 | 0C SearchError | msg_71_low_vacuum |
| 4CBA | 0F AlcSeq | set_reg_0F_AlcSeq |
| 4CBE | 10 HT | set_reg_10_HT |
| 4CC2 | 11 Accv | set_reg_11_Accv |
| 4CC6 | 12 Fila | set_reg_12_Fila |
| 4CCA | 13 GunBiasC | set_reg_13_GunBiasC |
| 4CCE | 14 GunBiasF | set_reg_14_GunBiasF |
| 4CD2 | 15 LoadCurr | set_reg_15_LoadCurr |
| 4CD6 | 20 GunAlinXT | set_reg_20_GunAlinXT |
| 4CDA | 21 GunAlinYT | set_reg_21_GunAlinYT |
| 4CDE | 22 GunAlinXS | set_reg_22_GunAlinXS |
| 4CE2 | 23 GunAlinYS | set_reg_23_GunAlinYS |
| 4CE6 | 24 BeamBlank | set_reg_24_BeamBlank |
| 4CEA | 30 CL | set_reg_30_CL |
| 4CEE | 32 OLC | set_reg_32_OLC |
| 4CF2 | 33 OLF | set_reg_33_OLF |
| 4CF6 | 34 OLCL_RESET | set_reg_34_OLCL_RESET |
| 4CFA | 35 DFCLevel | set_reg_35_DFCLevel |
| 4CFE | 36 DFC | set_reg_36_DFC |
| 4D02 | 37 OLWobb | set_reg_37_OLWobb |
| 4D06 | 38 WD | set_reg_38_WD |
| 4D0A | 40 StigX | set_reg_40_StigX |
| 4D0E | 41 StigY | set_reg_41_StigY |
| 4D12 | 50 Mag | set_reg_50_Mag |
| 4D16 | 51 ScanSpeed | msg_4B_scan_mode |
| 4D1A | 52 Scan rotation | set_reg_52_Scan_rotation |
| 4D1E | 53 Rrd | never |
| 4D22 | 60 FineShiftX | set_reg_60_FineShiftX |
| 4D26 | 61 FineShiftY | set_reg_61_FineShiftY |
| 4D2A | 62 AfcAlinX | bus_message |
| 4D2E | 63 AfcAlinY | bus_message |
| 4D32 | 64 FineShiftSpeed | set_reg_64_unused |
| 4D36 | 65 FineShiftMode | bus_message, set_reg_65_unused |
| 4D3A | 70 AfcCurr | set_reg_70_AfcCurr |
| 4D3E | 71 AfcWobb | msg_4D_focus_coil_sweep |
| 4D42 | 80 Cont | set_reg_80_Cont |
| 4D46 | 81 Brt | set_reg_81_Brt |
| 4D4A | 82 Ims | set_image_source |
| 4D4E | 83 Polarity | msg_50_shadow |
| 4D52 | 84 ShadowLevel | set_reg_84_ShadowLevel |
| 4D56 | 85 Polarity | msg_5C_polarity |
| 4D5A | 86 Suppress | set_reg_86_Suppress |
| 4D5E | 87 GainFilter | bus_message |
| 4D62 | 90 ACB | set_reg_90_ACB |
| 4D66 | 91 ASD | set_reg_91_ASD |
| 4D6A | 92 AFD | set_reg_92_AFD |
| 4D6E | A0 ? | msg_1F_tables |
| 4D72 | A2 ? | msg_1F_tables |
| 4D76 | A3 ? | msg_1F_tables |
| 4D7A | A4 ? | msg_1F_tables |
| 4D7E | A6 ? | msg_1F_tables |
| 4D82 | A7 ? | msg_1F_tables |
| 4D86 | A8 ? | msg_1F_tables |
| 4D8A | AA ? | msg_1F_tables |
| 4D8E | AB ? | msg_1F_tables |
| 4D92 | B0 ? | msg_1E_calibration |
| 4D96 | B1 ? | msg_1E_calibration |
| 4D9A | B2 ? | msg_1E_calibration |
| 4D9E | B3 ? | msg_1E_calibration |
| 4DA2 | B4 OL_WD | msg_1E_calibration |
| 4DA6 | B5 ZsensorOff | msg_1E_calibration |
| 4DAA | B6 ZsensorGain | msg_1E_calibration |
| 4DAE | B7 VideoOff | msg_1E_calibration |
| 4DB2 | B8 VideoGain | msg_1E_calibration |
| 4DB6 | 93 AGC | set_reg_93_AGC |
| 4DBA | B9 Zsensor_A_D | msg_1E_calibration |
| 4DBE | BA Video_A_D | msg_1E_calibration |
| 4DC2 | C0 PRD_PHOTO | msg_70_photo_unit |
| 4DC6 | C1 VideoPrinter | set_reg_C1_VideoPrinter |
| 4DCA | D0 V_BLK | set_reg_D0_V_BLK |
| 4DCE | 94 PHOTO_AUTO | set_reg_94_PHOTO_AUTO |
| 4DD2 | D1 ? | never |
| 4DD6 | BB ? | msg_1E_calibration |
| 4DDA | BC ? | msg_1E_calibration |
| 4DDE | F0 VsitfStatus | set_reg_F0_VsitfStatus |
| 4DE2 | F1 VentLockMode | set_reg_F1_VentLockMode |
| 4DE6 | C2 EsitfStatus | set_reg_C2_EsitfStatus |
| 4DEA | C3 EsitfExt | set_reg_C3_EsitfExt |
| 4DEE | C4 EsitfCh | set_reg_C4_EsitfCh |
| 4DF2 | C5 EsitfPort | set_reg_C5_EsitfPort |
| 4DF6 | C6 EsitfErr | set_reg_C6_EsitfErr |
| 4DFA | F3 PcdStatus | set_reg_F3_PcdStatus |
| 4DFE | F2 PcdMode | set_reg_F2_PcdMode |
| 4E02 | F4 PcdWarning | set_reg_F4_PcdWarning |
| 4E06 | D3 BcxStatus | msg_72_scan |
| 4E0A | D4 BcxMode | msg_72_scan |
| 4E0E | D5 BcxPosMode | msg_72_scan |
| 4E12 | D6 BcxCh | msg_72_scan |
| 4E16 | D7 BcxSignal | msg_72_scan |
| 4E1A | D8 BcxTime | msg_72_scan |
| 4E1E | D2 BcxLsp | msg_59_line_scan |
| 4E22 | D9 BcxLspData_Line | bus_message |
| 4E26 | DC BcxHorOffset | msg_72_scan |
| 4E2A | DD BcxVertOffset | msg_72_scan |
| 4E2E | DA BcxHorGain | msg_72_scan |
| 4E32 | DB BcxVertGain | msg_72_scan |
| 4E36 | BD WdZsensor | bus_message |
| 4E3A | 95 ACCV_AUTO | set_reg_95_ACCV_AUTO |
| 4E3E | 16 FilaLamp | set_reg_16_FilaLamp |
| 4E42 | 19 FilaMode | set_reg_19_FilaMode |
| 4E46 | E9 VT1 | set_reg_E9_VT1 |
| 4E4A | EA VT3 | set_reg_EA_VT3 |
| 4E4E | EB ChamberPressure | set_reg_EB_ChamberPressure |
| 4E52 | EC GunPressure | set_reg_EC_GunPressure |
| 4E56 | ED SipMode | set_reg_ED_SipMode |
| 4E5A | EE SipPowerMode | set_reg_EE_SipPowerMode |
| 4E5E | EF UHV_ProtectionMode | set_reg_EF_UHV_ProtectionMode |
| 4E62 | AC ? | msg_1F_tables |
| 4E66 | AE ? | msg_1F_tables |
| 4E6A | AF ? | msg_1F_tables |
| 4E6E | F6 EvacPermission | msg_42_evac_request, set_reg_F6_EvacPermission |
| 4E72 | F7 VentPermission | msg_43_vent |
| 4E76 | F8 LvPermission | msg_44_vacuum_mode |
| 4E7A | F9 AlcEvacPermission | msg_45_airlock_pump |
| 4E7E | FA AlcVentPermission | msg_46_airlock_vent |
| 4E82 | FB EvacSwitch_ON | set_FB_evac_request |
| 4E86 | FC CRU_TSLD_HS_SHIC_StageTyp | msg_78_stage_type |
| 4E8A | C7 AGB | msg_1E_calibration |
| 4E8E | C8 OLWD_AdjMode | msg_1E_calibration |
| 4E92 | C9 AD_AdjMode | msg_1E_calibration |
| 4E96 | CA Zsensor_AdjMode | msg_1E_calibration |
| 4E9A | CB StigXWobbMode | msg_1E_calibration |
| 4E9E | CC StigYWobbMode | msg_1E_calibration |
| 4EA2 | 48 ValveErr | msg_71_low_vacuum |
| 4EA6 | 49 LvValveAdjMode | msg_71_low_vacuum |
| 4EAA | 4A LvMonMode | msg_71_low_vacuum |
| 4EAE | 4B LvTableEnd | msg_71_low_vacuum, set_reg_4B_LvTableEnd |
| 4EB2 | 25 EmpMode | set_reg_25_EmpMode |
| 4EB6 | 1A Fila_D_A | set_reg_1A_Fila_D_A |
| 4EBA | 5E MagRatio | bus_message |
| 4EBE | E5 StgMove | cdb_FA_bus_send_wait, set_reg_E5_StgMove |
| 4EC2 | E6 StgBacklash_mode | set_reg_E6_StgBacklash_mode |
| 4EC6 | E7 holder | set_reg_E7_holder |
| 4ECA | 8C BrtFine | set_reg_8C_BrtFine |
| 4ECE | 96 AGCTYPE | set_reg_96_AGCTYPE |
| 4ED2 | 97 AFS | set_reg_97_AFS |
| 4ED6 | 98 AGA | set_reg_98_AGA |
| 4EDA | 0E VentMode | set_reg_0E_VentMode |
| 4EDE | 1B CollectorVoltage | set_reg_1B_CollectorVoltage |
| 4EE2 | BE SCS_mode | set_reg_BE_SCS_mode |

## Ports

| Port | Name | Used by |
|---|---|---|
| 0100 | image_bank bits 0 to 7: 00 to 1D image, 1E and 1F averaging table, 80 none, 9D characters | select_bank |
| 0122 | scsi_status U8, uPD72611: bit 7 busy | scsi_init, scsi_interrupt, scsi_run_transfer, scsi_send_message |
| 0123 | scsi_address number of the internal register | scsi_data_phase, scsi_data_phase_long, scsi_get_command, scsi_init, scsi_interrupt and 1 more |
| 0124 | scsi_data its value | scsi_data_phase, scsi_data_phase_long, scsi_get_command, scsi_init, scsi_interrupt and 1 more |
| 0126 | scsi_interrupt_status  | scsi_init, scsi_interrupt |
| 0127 | scsi_command  | scsi_init, scsi_interrupt, scsi_run_transfer, scsi_send_message |
| 0128 | scsi_error  | scsi_interrupt |
| 0140 | debug_data U9 | debug_putc |
| 0142 | debug_control U9 | debug_putc, link_init |
| 0150 | status_in bit 0 printer busy, bit 7 U19 ready | average_lut_build, cdb_D2_test_pattern, cdb_D3_fill_bank, cdb_E0_write_lut, cdb_E8_read_image and 5 more |
| 0160 | printer_start bit 0 | photo_start, photo_status_check, printer_pulse |
| 0170 | mag_code_nm11 8 bits | out_170_mag_code |
| 0200 | scsi_address_switch STATUS switch | scsi_init |
| 0202 | rs485_driver bit 0: 1 = driver on | bus_init, isr_F9_bus_send |
| 0210 | image_source bit 7: X-ray signal | port210_bit7, port210_low_bits |
| 0212 | cursor_y2 8 bits, units of 2 picture lines | out_212 |
| 0214 | cursor_y1 8 bits, units of 2 picture lines | out_214 |
| 0216 | scan_timing  | set_scan_mode |
| 0218 | scan_format bits 7 to 5 format, 3 frozen, 1 keep, 0 scan runs | port218_bit0_off, port218_bit0_on, port218_bit1_off, port218_bit1_on, port218_bit3_off and 2 more |
| 021A | cursor_kind  | out_21A |
| 021C | cursor_x2 units of 2 pixels, 0 to 319 wanted, but only the low 8 bits are written | out_21C |
| 021E | cursor_x1 units of 2 pixels, 0 to 319 wanted, but only the low 8 bits are written | out_21E |
| 0220 | dac_palette_address U61, ADV478 | palette_init |
| 0222 | dac_palette_data three writes a step: red, green, blue | palette_init |
| 0224 | dac_pixel_mask always FF | palette_init |
| 0228 | dac_overlay_address  | palette_init |
| 022A | dac_overlay_data colours of text, cursor and background | palette_init |
| 0300 | nm12_data  | link_put_byte, link_receive_byte, link_try_connect |
| 0302 | switch_S1  | read_S1 |
| 0304 | nm12_status bit 0 ready to send, bit 3 connected | link_put_byte, link_try_connect |
| 0306 | nm12_control  | link_init, link_try_connect |
| 0310 | u22_counter_0  | set_auto_scan_timer_0 |
| 0312 | u22_counter_1  | set_auto_scan_timer_1 |
| 0314 | u22_counter_2  | set_auto_scan_timer_2 |
| 0316 | u22_control  | set_auto_scan_timer_0, set_auto_scan_timer_1, set_auto_scan_timer_2 |
| 0320 | image_320 bit 7 0 = line scan of the 5900, bits 2 and 1 240-line scans of the 5900 | port320_bit7, port320_bits1_2 |
| 0330 | image_330 bit 0, always 0 | port330_bit0 |
| F800 | v50_interrupt_control end of interrupt 20, or 26 for interrupt 6 | freeze_pending_check, interrupt_controller_init, isr_F8_tick, isr_F9_bus_send, isr_FA_link and 7 more |
| F802 | v50_interrupt_mask 1 = off. Bit 0 tick, 1 bus sent, 2 NM12, 5 SCSI, 6 bus received, 7 frame | bus_init, enable_tick, frame_interrupt_off, frame_interrupt_on, interrupt_controller_init and 3 more |
| F808 | v50_counter_0  | timer0_init |
| F80A | v50_counter_1  | timer1_init |
| F80C | v50_counter_2  | timer2_init |
| F80E | v50_counter_control  | timer0_init, timer1_init, timer2_init |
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
| F82A | v50_dma_mode 5 into memory, 9 out of memory: 16 bits at a time, as long as the SCSI chip asks | dma_setup, dma_setup_2 |
| F82F | v50_dma_mask E = only channel 0 | dma_setup, dma_setup_2 |
| FFE9 | v50h_baud_divider 40 | bus_init, serial_init |
| FFED | v50h_register 0 | cpu_init |
| FFF0 | v50_timer_clock TCKS, 0 = all from the external clock input | cpu_init |
| FFF2 | v50_refresh RFC, 92 = every 15.5 µs | cpu_init |
| FFF4 | v50_wait_memory WMB, 73 = low 512 KB, middle 80000-DFFFF, high 128 KB | cpu_init |
| FFF5 | v50_wait_1 WCY1, 44 = one wait for ports and middle memory, none for the rest | cpu_init |
| FFF6 | v50_wait_2 WCY2, 04 = one wait for DMA, none for refresh | cpu_init |
| FFF7 | v50h_control SCTL | cpu_init |
| FFF8 | v50_serial_at 10: serial port at F810 | cpu_init |
| FFF9 | v50_timer_at 08: timers at F808 | cpu_init |
| FFFA | v50_interrupt_at 00: interrupts at F800 | cpu_init |
| FFFB | v50_dma_at 20: DMA at F820 | cpu_init |
| FFFC | v50_inside_at F8 | cpu_init |
| FFFD | v50_inside_on 0F: all four on | cpu_init |
| FFFE | v50_pins OPCN | cpu_init |
