# Every routine

All 496 routines of the program, by source file. A source file is one code segment, so the grouping is JEOL's own. Made by [make_pages.py](tools/make_pages.py) from the listing and [names.txt](tools/names.txt).

- **33 routines are never used.** Nothing calls them from the reset or an interrupt. They are marked "unused".
- The names and purposes are from reading the code *[F]*. Names of registers are JEOL's, from the PC program *[D]*. Titles of the files are ours.
- Address = linear address, as in the [listing](listings).


## F000: Start, model number, main loop

| Address | Name | What it does | Called from |
|---|---|---|---|
| F0000 | version_table_ptr | Address of the version table of all boards (24 bytes each) | cdb_DE_read_version, link_msg_0F01_version, msg_EF_version |
| F0011 | set_required_nodes | Fills the list of boards that must be on the bus: 20 21 22 24 25, or 20 21 on the 5900 family | main |
| F003F | read_model_switch | Model number from switches 1 to 4 of S1. Values 8 to 15 leave it at 0 | main |
| F010F | get_model_number | Model number set by switch S1, for example 5600 = 15E0 | cdb_C2_scan_mode, cdb_CC_read_system, photo_text_draw |
| F011E | is_5900_family | 1 for models 5900, 5901 and 5950 | cdb_00_test_ready, cdb_C2_scan_mode, cdb_FA_bus_send_wait, main and 17 more |
| F012D | copy_own_version | Own version text into entry 0 of the version table | main |
| F0175 | main | Start-up, then the endless main loop | call_main |

## F021: V50 set-up

| Address | Name | What it does | Called from |
|---|---|---|---|
| F021B | serial_init | V50 serial port for the RS485 bus: 8 data bits, no parity, baud divider 0x40 | cpu_init |
| F0243 | interrupt_controller_init | V50 interrupt controller: vectors F8 to FF, all interrupts off at first | cpu_init |
| F026B | timer0_init | Counter 0, mode 3, divider 6000 hex: the 5 ms tick | timers_init |
| F0295 | timer1_init | Counter 1, mode 3, divider 0020: clock of the serial debug port | timers_init |
| F02B5 | timer2_init | Counter 2, mode 3, divider 0020 | timers_init |
| F02D5 | timers_init | The three V50 timers | enable_tick |
| F02ED | cpu_init | V50 wait states, chip functions, serial port, interrupts | main |

## F036: Interrupts and waits

| Address | Name | What it does | Called from |
|---|---|---|---|
| F0360 | printer_pulse | Port 160 to 1 and back to 0: starts the video printer | isr_FF_frame_end |
| F0371 | delay | Busy wait, in units of delay_unit | cdb_C1_photo, clear_marks_later_unused, link_connect, link_msg_0811_auto_data and 3 more |
| F0380 | short_delay_unused | Never called | **unused** |
| F0393 | delay_unit | 316 NOPs, the unit of delay | delay |
| F0503 | short_delay_unit | 15 NOPs, only from short_delay_unused | **unused**, short_delay_unused |
| F0513 | isr_F8_tick | Interrupt F8, every 5 ms | interrupt |
| F0535 | isr_unused_1 | Never used | **unused** |
| F054C | isr_FA_link | Interrupt FA, byte from NM12 (5900 family) | interrupt |
| F056E | isr_mask_int3_unused | Never used. Would switch interrupt 3 off | **unused** |
| F0599 | isr_unused_2 | Never used | **unused** |
| F05B0 | isr_FD_scsi | Interrupt FD, SCSI chip | interrupt |
| F05D2 | isr_unused_3 | Never used | **unused** |
| F05E9 | isr_FF_frame_end | Interrupt FF, end of a frame. Counts the frames for command C1 | interrupt |
| F072D | empty_unused_1 | Never used | **unused** |
| F073B | empty_unused_2 | Never used | **unused** |
| F0749 | debug_put_hex_unused | Never used. Prints a byte in hex on NM2 | **unused** |

## F074: NM12 link and debug port

| Address | Name | What it does | Called from |
|---|---|---|---|
| F079E | read_S1 | Switch S1 at port 302, OFF = 1 | debug_putc, read_model_switch |
| F07AE | link_init | Clears the receive ring of NM12, sets the debug port NM2 (8N1) | main |
| F081D | link_bytes_waiting | Bytes in the receive ring of the link (5900 family) | link_poll |
| F082C | link_get_byte | Takes one byte from the receive ring | link_poll |
| F086A | link_put_byte | Sends one byte, waits for port 304 bit 0 | link_msg_0F08_lv_picture, link_send |
| F08A9 | link_send | Sends bytes to NM12, stops if the other side is not ready | cdb_FA_bus_send_wait, link_auto_function, link_msg_0811_auto_data, link_msg_0F08_lv_picture and 3 more |
| F08EB | link_receive_byte | One byte from port 300 into the receive ring of 1024 bytes | isr_FA_link |
| F096C | link_poll | Main loop: puts the bytes from NM12 together to messages | main |
| F0A3F | link_try_connect | Sends 00, waits for the answer of the link | link_connect |
| F0AF1 | link_connect | Up to 16 tries at power-on, only on the 5900 family | main |
| F0B8C | debug_putc | One character to NM2, only if switch 8 of S1 is OFF | debug_put_hex_unused, debug_puts, link_connect, link_msg_0460_esitf and 5 more |
| F0BD7 | debug_puts | Text to NM2 | link_connect, link_msg_0460_esitf, link_msg_0811_auto_data, link_msg_10_reply and 3 more |
| F0C23 | set_link_pending | 1 = an FA command waits for the link | cdb_FA_bus_send_wait, link_msg_10_reply |
| F0C35 | get_link_pending |  | link_msg_10_reply |

## F0C4: Messages from NM12 (5900 family only)

| Address | Name | What it does | Called from |
|---|---|---|---|
| F0C44 | link_msg_04FE_status | Link status bits into registers C2 and 03 | link_message |
| F0C84 | link_msg_0F01_version | Version texts of the boards behind the link | link_message |
| F0F3A | link_msg_0444_events | Keys and events of the link | link_message |
| F106A | link_msg_041A | UHV and stage type | link_message |
| F10D7 | link_msg_2402_vt1 | Register E9 | link_message |
| F1106 | set_link_up | 1 = the link has reported once | link_msg_0444_events |
| F1118 | get_link_up |  | cdb_00_test_ready |
| F1127 | link_msg_000A_events | Stage events E0 to E4 for command D1 | link_message |
| F11F7 | link_msg_02_vacuum_state | Register 01 | link_message |
| F1290 | link_msg_0E00_vacuum_error | Register 02 | link_message |
| F1332 | link_msg_0416 | Registers 03 and 0F | link_message |
| F139E | link_msg_09_pcd | Register F3 | link_message |
| F13D5 | link_msg_0A_holder | Register E7 | link_message |
| F1402 | link_msg_0008_magnification | Looks the value up in the table of 160 magnifications | link_message |
| F14CE | link_msg_0009_accv | Looks the value up in the table of 55 voltages | link_message |
| F1562 | link_msg_0803_meter | Exposure meter bars from the link | link_message |
| F1649 | link_msg_0A40_esitf_error | Register C6: 24, 25, 26, 13 become 13, 14, 15, 16, others count from 1 | link_message |
| F16BA | link_msg_0462_vent_lock | Registers F0 and F1 | link_message |
| F1715 | link_msg_0460_esitf | Registers C2 to C5 | link_message |
| F17C4 | link_msg_0022_signal | Chosen signal | link_message |
| F1856 | link_msg_0813_auto_key | Starts an automatic function from the link | link_message |
| F18A7 | link_start_auto_1 |  | link_auto_function, link_msg_0813_auto_key |
| F18D7 | link_start_auto_2 |  | link_auto_function, link_msg_0813_auto_key |
| F1907 | link_start_auto_3 |  | link_auto_function, link_msg_0813_auto_key |
| F1937 | link_start_auto_4 |  | link_auto_function, link_msg_0813_auto_key |
| F1967 | link_auto_finish | Line scan off and port 320 bit 7 back | link_msg_10_reply |
| F19B3 | link_msg_10_reply | Answers of the link to an automatic function | link_message |
| F1B9A | link_message | Message from NM12: finds the routine for its number | link_poll |

## F217: SCSI chip

| Address | Name | What it does | Called from |
|---|---|---|---|
| F217D | scsi_init | SCSI chip: own address from port 200, clock, start | main |
| F223D | scsi_serve | Main loop: runs a command that has arrived | main |
| F2291 | scsi_finish | Status and message byte, end of the command | bus_message, link_msg_10_reply, report_timeout |
| F22A5 | set_scsi_request | A command has arrived, or not | scsi_interrupt |
| F22B7 | scsi_clear_selected | Command done | scsi_finish, scsi_serve |
| F22C8 | scsi_is_selected | 1 = a command waits | scsi_serve |
| F22D7 | scsi_interrupt | SCSI interrupt: selection, command bytes, bus reset | isr_FD_scsi |
| F2397 | scsi_get_command | The command bytes received by the chip | scsi_serve |
| F244A | scsi_set_status | 0 good, 2 check condition | cdb_00_test_ready, cdb_02_anything_new, cdb_03_request_sense, cdb_12_inquiry and 36 more |
| F245C | dma_setup | V50 DMA channel for the transfer: direction, address, length | cdb_03_request_sense, cdb_12_inquiry, cdb_C0_bus_send_2_body, cdb_C0_bus_send_4 and 25 more |
| F24D9 | dma_setup_2 | Exact copy of dma_setup, only for command D0 | cdb_D0_read_all_registers, cdb_D1_read_events |
| F2556 | scsi_data_phase | Starts the SCSI data phase, length up to 65535 | cdb_03_request_sense, cdb_12_inquiry, cdb_C0_bus_send_2_body, cdb_C0_bus_send_4 and 24 more |
| F2591 | scsi_data_phase_long | Starts the SCSI data phase, length up to 65536 | cdb_E0_write_lut, cdb_E8_read_image, cdb_EA_write_image |
| F25CD | scsi_run_transfer | Waits for the end with no time limit | cdb_03_request_sense, cdb_12_inquiry, cdb_C0_bus_send_2_body, cdb_C0_bus_send_4 and 27 more |
| F25FC | scsi_send_message | Status byte, then message 00 | scsi_finish, scsi_serve |

## F264: SCSI commands

| Address | Name | What it does | Called from |
|---|---|---|---|
| F2647 | set_awaited_report | Which answer an FA command waits for. FF = none | bus_message, cdb_FA_bus_send_wait, timed_jobs |
| F2659 | get_awaited_report | The same, read | bus_message |
| F2668 | set_04D4_unused | Never used | **unused** |
| F267A | get_04D4_unused | Never used | **unused** |
| F2689 | report_timeout | After 1 s without the answer: sense 9, code 82, ends the command | timed_jobs |
| F26B1 | scsi_dispatch | Finds the routine for the SCSI command. An unknown command gives good status and does nothing | scsi_serve |
| F29C7 | cdb_FA_bus_send_wait | FA: message to the boards, waits for the answer if asked | scsi_dispatch |
| F2CC1 | link_auto_function | 5900 family: automatic functions through NM12 | cdb_FA_bus_send_wait |
| F2E8C | cdb_E0_write_lut | E0: writes half of the averaging table | scsi_dispatch |
| F2F53 | cdb_E8_read_image | E8: reads the image memory | scsi_dispatch |
| F30C7 | cdb_EA_write_image | EA: writes the image memory | scsi_dispatch |
| F323B | cdb_DC_read_port | DC: reads any port | scsi_dispatch |
| F32AB | cdb_DD_write_port | DD: writes any port | scsi_dispatch |
| F3335 | cdb_00_test_ready | Code 04 on the 5900 family until the link is up | scsi_dispatch |
| F336F | set_first_poll | Set at start-up | cdb_02_anything_new, main |
| F3381 | is_first_poll | The same, read | cdb_02_anything_new |
| F3390 | cdb_02_anything_new | 02: check condition with sense 6/29 the first time, later 9/80 if a register is new, else good | scsi_dispatch |
| F33E7 | cdb_03_request_sense | 03: sense data of 18 bytes, then clears the code | scsi_dispatch |
| F343C | cdb_12_inquiry | 12: inquiry. With a LUN it gives another name | scsi_dispatch |
| F3487 | cdb_C0_bus_send_2_body | C0: message to the boards, chooses by length | scsi_dispatch |
| F350F | queue_message_2 | 2 bytes into the send queue | answer_evac_request, cdb_C0_bus_send_2_body, cdb_FA_bus_send_wait, pc_watchdog_check |
| F3530 | queue_message_4 | 4 bytes into the send queue | cdb_C0_bus_send_4, cdb_FA_bus_send_wait |
| F3555 | queue_message_8 | 8 bytes into the send queue | cdb_C0_bus_send_8, cdb_FA_bus_send_wait |
| F3580 | cdb_C0_bus_send_4 | C0 with 4 bytes | scsi_dispatch |
| F3601 | cdb_C0_bus_send_8 | C0 with 8 bytes | scsi_dispatch |
| F36AF | cdb_C0_bus_send_n | C0 with another length | scsi_dispatch |
| F3712 | cdb_C2_scan_mode | C2: scan mode, memory mode, exposure meter, mains frequency | scsi_dispatch |
| F38A1 | cdb_C3_image_setting | C3: freeze, scan restart, cursor, text, printer, photo text | scsi_dispatch |
| F3B53 | photo_start | Printer start pulse | cdb_C3_image_setting |
| F3B66 | photo_status_check | Main loop: register C1 from the busy signal of the printer | main |
| F3B9D | cdb_D0_read_all_registers | D0: all registers, 4 bytes each | scsi_dispatch |
| F3BE6 | clear_marks_later_unused | Never used | **unused** |
| F3C0A | cdb_D1_read_events | D1: the five stage events (5900 family) | scsi_dispatch |
| F3C5C | cdb_C8_read_optics | C8: one register of the column | scsi_dispatch |
| F4097 | cdb_C6_read_gun | C6: one register of the gun | scsi_dispatch |
| F41D0 | cdb_C7_read_lab6 | C7: gun values of the LaB6 machines, 18 bytes | scsi_dispatch |
| F428E | cdb_C4_read_vacuum | C4: one register of the vacuum | scsi_dispatch |
| F4376 | cdb_C5_read_lv | C5: one register of the low vacuum, or its table | scsi_dispatch |
| F44F0 | cdb_CA_read_auto | CA: one register of the automatic functions | scsi_dispatch |
| F46DF | cdb_CB_read_stage | CB: E5 and E7 = that register, E6 = the event list of D1 (5900 family) | scsi_dispatch |
| F476B | cdb_CC_read_system | CC: exposure meter, size of the register table, model | scsi_dispatch |
| F482A | cdb_CE_read_options | CE: options, spot size texts, state of the search curve | scsi_dispatch |
| F4A2D | cdb_ED_read_auto_data | ED: 82 or 84 read the automatic data, others 0. D4 and D5 do not come here, they do nothing | scsi_dispatch |
| F4AC2 | cdb_DE_read_version | DE: 24 bytes of the version table | scsi_dispatch |
| F4B1C | set_FB_evac_request | Register FB | answer_evac_request |
| F4B3B | set_reg_07_quietly | Chamber pressure, without the new mark | set_reg_01_EvacSeq |
| F4B4D | get_reg_07_ManualPressure | Chamber pressure | msg_71_low_vacuum |
| F4B5C | get_reg_0B_unused | Never used | **unused** |
| F4B6B | set_reg_4B_LvTableEnd | Register 4B | cdb_C5_read_lv |
| F4B8A | set_reg_64_unused | Never used | **unused** |
| F4BB5 | set_reg_65_unused | Never used | **unused** |
| F4BE0 | set_reg_D0_V_BLK | Register D0: a frame has ended | frame_end_report |
| F4BFC | mark_something_new | A register is new, for command 02 | answer_evac_request, bus_message, cdb_FA_bus_send_wait, frame_end_report and 93 more |
| F4C0D | is_something_new | 1 = something is new | cdb_02_anything_new |
| F4C1E | clear_new_marks | Clears the marks after D0 | cdb_D0_read_all_registers, clear_marks_later_unused |
| F4C5E | answer_evac_request | 0.5 s after 4280 | timed_jobs |
| F4C88 | pc_watchdog_check | 2.5 s after 77E0 | timed_jobs |

## F4CB: Image part

| Address | Name | What it does | Called from |
|---|---|---|---|
| F4CB7 | palette_init | Brightness table and mode of the video converter, ports 220 to 22B | main |
| F4D6C | average_lut_build | Never used. Builds the averaging table for n pictures | **unused** |
| F4F02 | lut_identity | Averaging table: new picture = new value | init_image_board |
| F4FD8 | char_ram_clear | Clears the character memory, bank 9D | init_image_board |
| F502B | lut_hold | Averaging table: picture keeps the old value | init_image_board, isr_FF_frame_end |
| F510F | test_ramp | Never used. Test ramp | **unused** |
| F51AF | set_memory_mode | 0 = running, 1 = frozen (port 218 bit 3) | average_lut_build, cdb_C2_scan_mode, cdb_D2_test_pattern, cdb_D3_fill_bank and 4 more |
| F51DF | get_memory_mode | The same, read | average_lut_build, cdb_C2_scan_mode, cdb_E8_read_image |
| F51EE | cdb_D3_fill_bank | D3: fills half of a 256 KB block, the first 32 KB of each 64 KB. Leaves the memory frozen | scsi_dispatch |
| F52A2 | cdb_D2_test_pattern | D2: test pattern | scsi_dispatch |
| F545B | put_char | One character, normal | cdb_C3_image_setting |
| F54A4 | put_char_attr | One character with the present attribute | draw_pressure, msg_61_meter_bars |
| F54F8 | put_string | Text up to its zero byte | blank_accv, blank_last_field, blank_magnification, blank_photo_number and 17 more |
| F558B | put_chars | A given number of characters | draw_scale_bar, draw_scale_value |
| F5618 | set_text_attribute | 0 normal, 1 inverse | blank_accv, blank_last_field, blank_magnification, blank_photo_number and 20 more |
| F562A | clear_text_area | Clears the text area of the PC, 24 lines of 36 | cdb_C3_image_setting |
| F5694 | frame_interrupt_on | V50 interrupt 7 on | cdb_C1_photo, freeze_pending_check |
| F56AA | frame_interrupt_off | V50 interrupt 7 off | cdb_C3_image_setting, isr_FF_frame_end |
| F56C0 | freeze_pending_check | Every 250 ms: starts the single freeze that waits | timed_jobs |
| F56E5 | set_freeze_pending | 1 = freeze waits for the next check | cdb_C1_photo, cdb_C3_image_setting |
| F56F7 | frame_end_report | Main loop: turns the flag of the interrupt into register D0 | main |
| F571A | set_frame_end_flag | Set by the frame interrupt | isr_FF_frame_end |
| F572C | select_bank | Port 100 | average_lut_build, cdb_D2_test_pattern, cdb_D3_fill_bank, cdb_E0_write_lut and 14 more |
| F573F | out_21A | Kind of cursor | cdb_C3_image_setting, init_image_board |
| F5752 | out_21E | First horizontal cursor position | cdb_C3_image_setting, init_image_board |
| F5765 | out_21C | Second horizontal cursor position | cdb_C3_image_setting, init_image_board |
| F5778 | out_214 | First vertical cursor position | cdb_C3_image_setting, init_image_board |
| F578B | out_212 | Second vertical cursor position | cdb_C3_image_setting, init_image_board |
| F579E | port218_bit0_on | Scan runs | cdb_C3_image_setting, empty_C1, init_image_board, isr_FF_frame_end |
| F57B6 | port218_bit0_off | Scan held, before a restart | cdb_C3_image_setting, init_image_board, isr_FF_frame_end |
| F57CE | port218_bit1_off | Display follows the scan | cdb_C3_image_setting, init_image_board, isr_FF_frame_end |
| F57E6 | port218_bit1_on | Display keeps the picture | cdb_C3_image_setting |
| F57FE | port218_bit3_on | Image memory frozen | cdb_E8_read_image, lut_hold, set_memory_mode |
| F5816 | port218_bit3_off | Image memory running | average_lut_build, lut_identity, set_memory_mode |
| F582E | get_scan_mode |  | cdb_C1_photo |
| F583D | set_scan_mode | Ports 216 and 218 for each mode | cdb_C2_scan_mode, init_image_board |
| F5A2C | port210_low_bits | Bits 0 to 3 of port 210 | init_image_board |
| F5A4D | port210_bit7 | 1 = X-ray signal as picture source | init_image_board, set_image_source |
| F5A72 | clear_banks | Fills banks with one value | cdb_C2_scan_mode, init_image_board |
| F5B1E | set_mains_frequency | C2 10 and message 57 | bus_message, cdb_C2_scan_mode |
| F5B30 | is_mains_60Hz | 1 = 60 Hz | set_scan_mode |
| F5B3F | out_170_mag_code | Magnification code to NM11 | set_reg_50_Mag, set_reg_BE_SCS_mode |
| F5B52 | port320_bit7 | Line scan of the 5900 family. 1 clears the bit | init_image_board, link_auto_finish, link_start_auto_1, link_start_auto_2 and 2 more |
| F5B77 | port320_bits1_2 | 240-line scans of the 5900 | cdb_C2_scan_mode, init_image_board |
| F5B9C | port330_bit0 | Always 0 | init_image_board |
| F5BC1 | init_image_board | Image part at power-on: frame interrupt, tables, cleared banks, ports | main |

## F5C5: Arguments and queue room

| Address | Name | What it does | Called from |
|---|---|---|---|
| F5C5A | wait_queue_room | Waits until the send queue has room | cdb_C0_bus_send_4, cdb_FA_bus_send_wait |
| F5C7D | read_word_argument | Two bytes of a message as one word | cdb_C0_bus_send_2_body, cdb_C1_photo, cdb_C3_image_setting, cdb_FA_bus_send_wait |
| F5CB8 | read_long_argument | Four bytes of a message as one long word | cdb_C0_bus_send_4, cdb_FA_bus_send_wait |
| F5D78 | copy_bytes_unused | Never used | **unused** |

## F5DB: Text under the picture

| Address | Name | What it does | Called from |
|---|---|---|---|
| F5DB8 | photo_text | 26 functions of the text under the picture | cdb_C2_scan_mode, cdb_C3_image_setting, main, msg_50_shadow and 9 more |
| F5F0B | set_spot_table | 1 = second spot size table, for models 5550, 5650 and 5950 | photo_text, photo_text_draw |
| F5F1D | photo_text_draw | Function 0: draws all | photo_text |
| F5F58 | photo_text_refresh | Function 1, every 50 ms: draws the values that have changed | photo_text |
| F6087 | photo_text_clear_lines | Writes spaces over the four text lines, not inverse | photo_text |
| F60EB | photo_text_set_inverse | Changes the text between normal and inverse, clears the lines and draws them again | photo_text |
| F615F | photo_text_init | At power-on: empty values, all fields allowed, lines cleared | photo_text |
| F6245 | photo_text_clear_values | Empties all values, does not draw | photo_text |
| F62A2 | photo_text_draw_all |  | photo_text_draw, photo_text_init, photo_text_set_inverse, photo_text_show_label |
| F62E9 | draw_accv | Accelerating voltage from the table of 57 texts | photo_text_draw_all, photo_text_refresh, show_accv |
| F6327 | blank_accv |  | show_accv |
| F6351 | show_accv | 1 = on, 0 = off | photo_text |
| F637A | set_accv |  | photo_text |
| F639E | clear_accv |  | photo_text_clear_values, photo_text_init |
| F63BE | draw_magnification |  | photo_text_draw_all, photo_text_refresh, show_magnification |
| F63FD | blank_magnification |  | show_magnification |
| F6427 | show_magnification |  | photo_text |
| F6450 | set_magnification |  | photo_text |
| F6474 | clear_magnification |  | photo_text_clear_values, photo_text_init |
| F6494 | draw_scale_value | For example 10um | photo_text_draw_all, photo_text_refresh, show_scale_value |
| F64DF | blank_scale_value |  | show_scale_value |
| F6509 | show_scale_value |  | photo_text |
| F6532 | draw_scale_bar | One of 20 bar graphics of 8 characters | photo_text_draw_all, photo_text_refresh, show_scale_bar |
| F657C | blank_scale_bar |  | show_scale_bar |
| F65A6 | show_scale_bar |  | photo_text |
| F65CF | draw_photo_number |  | photo_text_draw_all, photo_text_refresh, show_photo_number |
| F6600 | blank_photo_number |  | show_photo_number |
| F662A | show_photo_number |  | photo_text |
| F6653 | set_photo_number |  | photo_text |
| F668E | clear_photo_number |  | photo_text_clear_values, photo_text_init |
| F66BC | draw_last_field | The field at the right: second text, signal or automatic data | choose_last_field, photo_text_draw_all, show_last_field |
| F66EB | blank_last_field |  | choose_last_field, photo_text_refresh, show_last_field |
| F6715 | show_last_field |  | photo_text |
| F673E | choose_last_field | 0 title, 1 second text, 2 automatic data | photo_text |
| F6767 | draw_title |  | draw_last_field, photo_text_refresh |
| F6798 | set_title |  | photo_text |
| F67D3 | clear_title |  | photo_text_clear_values, photo_text_init |
| F6801 | draw_second_text |  | draw_last_field, photo_text_refresh |
| F6832 | set_second_text |  | photo_text |
| F686D | clear_second_text |  | photo_text_clear_values, photo_text_init |
| F689B | draw_auto_data | Working distance, spot size, signal or pressure | draw_last_field |
| F68B3 | draw_wd | Working distance, rounded to mm | draw_auto_data, photo_text_refresh |
| F6949 | set_wd |  | photo_text |
| F696D | clear_wd |  | photo_text_clear_values, photo_text_init |
| F698D | draw_spot_size | Looks register CL up in 100 pairs of limits | draw_auto_data, photo_text_refresh |
| F6A70 | set_cl_for_spot_size |  | photo_text |
| F6A94 | clear_spot_size |  | photo_text_clear_values, photo_text_init |
| F6AB4 | draw_signal_or_pressure |  | choose_signal_or_pressure, draw_auto_data |
| F6AF5 | blank_signal_or_pressure |  | choose_signal_or_pressure |
| F6B1F | choose_signal_or_pressure | By vacuum mode | photo_text |
| F6B4E | draw_signal_name |  | draw_signal_or_pressure, photo_text_refresh |
| F6B98 | set_signal |  | photo_text |
| F6BBC | set_gain_filter | Stored, not shown | photo_text |
| F6BCE | clear_signal |  | photo_text_clear_values, photo_text_init |
| F6BEE | draw_pressure | In Pa, never more than 999 | draw_signal_or_pressure, photo_text_refresh |
| F6CB6 | set_pressure |  | photo_text |
| F6CDA | clear_pressure |  | photo_text_clear_values, photo_text_init |
| F6CFA | photo_text_show_label | Shows a stored text in place of the values | photo_text |
| F6E0C | photo_text_field_mask | Which fields are drawn | photo_text |

## F6E7: Exposure meter

| Address | Name | What it does | Called from |
|---|---|---|---|
| F6E76 | meter_show | Shows the exposure meter on lines 16 and 17 hex | cdb_C2_scan_mode, meter_select |
| F6EC0 | meter_hide | Removes it and puts the old text back | cdb_C2_scan_mode, meter_select |
| F6ED6 | is_meter_on |  | bus_message, cdb_C2_scan_mode, link_msg_0803_meter |
| F6EE5 | meter_select | C2 02: exposure meter on or off | cdb_C2_scan_mode |
| F6F1C | get_meter_choice |  | cdb_C2_scan_mode, cdb_CC_read_system |
| F6F2B | set_meter_allowed | Scan modes 0 and 15 only | cdb_C2_scan_mode |
| F6F3D | get_meter_allowed_unused | Never used | **unused** |
| F6F4C | msg_61_meter_bars | Two marks, -8 to +8 | bus_message, link_msg_0803_meter |
| F7012 | meter_save_text | Characters under the meter into memory | meter_show |
| F7069 | meter_restore_text | And back | meter_hide |

## F70C: Messages from the bus

| Address | Name | What it does | Called from |
|---|---|---|---|
| F70C0 | set_pc_alive | 1 = the PC has read since the last check | msg_42_evac_request, panel_watchdog_start, pc_watchdog_check, scsi_dispatch |
| F70D2 | get_pc_alive |  | answer_evac_request, pc_watchdog_check |
| F70E1 | set_reg_C1_VideoPrinter | From port 150 bit 0 | photo_status_check |
| F7107 | msg_40_ht | Register 10 | bus_message |
| F714A | msg_41_gun_alignment | Registers 93, 97, 98 | bus_message |
| F7207 | msg_42_evac_request | Registers F6, FB. 4280 starts the 0.5 s wait | bus_message |
| F725A | msg_43_vent | Register F7, vent mode 0E | bus_message |
| F72EC | msg_44_vacuum_mode | Register 00, F8 | bus_message |
| F734D | msg_45_airlock_pump | Register F9 | bus_message |
| F7385 | msg_46_airlock_vent | Register FA | bus_message |
| F73BD | msg_47_blank | Register 24 | bus_message |
| F7400 | msg_48_lens_reset | Register 34 | bus_message |
| F7450 | msg_49_focus_wobbler | Register 37 | bus_message |
| F7493 | msg_4A_dynamic_focus | Register 36 | bus_message |
| F74D6 | msg_4B_scan_mode | Register 51 | bus_message |
| F7512 | msg_4D_focus_coil_sweep | Register 71 | bus_message |
| F755A | msg_4E | Accepted, no effect | bus_message |
| F759D | msg_4F_signal | Register 82 | bus_message |
| F75BB | msg_50_shadow | Register 83 | bus_message |
| F7621 | msg_52_auto_contrast | Register 90 | bus_message |
| F766D | msg_53_auto_focus | Register 92 | bus_message |
| F76B9 | msg_54_auto_stigmator | Register 91 | bus_message |
| F7705 | msg_59_line_scan | Register D2 | bus_message |
| F773C | msg_5C_polarity | Register 85 | bus_message |
| F7784 | msg_5E_photo_auto | Register 94 | bus_message |
| F77D0 | msg_5F_accv_auto | Register 95 | bus_message |
| F781C | msg_6E_search_curve | Stores the words of the curve in the automatic data buffer | bus_message |
| F78D9 | msg_70_photo_unit | Register C0 | bus_message |
| F7921 | msg_71_low_vacuum | Registers 04 to 0C, 48 to 4B, low vacuum table | bus_message |
| F7B6D | msg_72_scan | Registers D3 to D8, DA to DD | bus_message |
| F7C70 | msg_73_pcd | Registers F2 to F4 | bus_message |
| F7CC5 | msg_74_vent_lock | Registers F0 and F1 | bus_message |
| F7D02 | msg_75 | Registers C2 to C6 | bus_message |
| F7D9A | msg_77 | Registers 19, 1A, 25, E9 to EF | bus_message |
| F7EF4 | msg_78_stage_type | Register FC | bus_message |
| F7F6E | msg_EF_version | Version of a board into the version table | bus_message |
| F82BE | msg_89_objective | Registers 32 and 33 | bus_message |
| F82FE | msg_1F_tables | Registers A0 to AF and 38 | bus_message |
| F8469 | msg_79_chamber_scope | Register BE | bus_message |
| F849B | msg_1E_calibration | Registers B0 to BC, C7 to CC | bus_message |
| F86D4 | bus_message | Main loop: one message from the bus, finds its routine | main |
| F8C43 | init_register_numbers | Writes the numbers into the register table | main |

## F8F3: Timed jobs

| Address | Name | What it does | Called from |
|---|---|---|---|
| F8F3D | set_pc_was_silent | 1 = the PC was silent when EVAC asked for permission | msg_42_evac_request, tick_5ms |
| F8F4F | get_pc_was_silent |  | tick_5ms |
| F8F5E | timed_jobs | Main loop: runs the jobs that are due | main |
| F8FFC | panel_watchdog_start | 2.5 s watch on the PC | cdb_C0_bus_send_2_body |
| F901E | panel_watchdog_stop | Stops it | cdb_C0_bus_send_2_body, pc_watchdog_check |
| F9030 | report_timer_start | 1 s for the answer to an FA | cdb_FA_bus_send_wait |
| F9048 | report_timer_stop | Stops it | bus_message, link_msg_10_reply |
| F905A | tick_5ms | Counts the times of all jobs | isr_F8_tick |
| F9118 | set_auto_scan_timer_0 | U22 counter 0 (port 310), mode 3, 16-bit divider: not connected on the drawing (OUT0 is NC6) | enable_tick |
| F9139 | set_auto_scan_timer_1 | U22 counter 1 (port 312): horizontal blanking of the auto scan, NP14 pin 2 | enable_tick |
| F915A | set_auto_scan_timer_2 | U22 counter 2 (port 314): vertical blanking of the auto scan, NP14 pin 3. D5 normally, B1 for two of the automatic functions of the 5900 family | enable_tick, link_start_auto_1, link_start_auto_2, link_start_auto_3 and 1 more |
| F917B | enable_tick | Starts the V50 timer interrupt and the timers of U22 | main |

## F91C: Low vacuum table

| Address | Name | What it does | Called from |
|---|---|---|---|
| F91C3 | set_lv_table_entry | One entry of the low vacuum table | msg_71_low_vacuum |
| F91EB | lv_table_ptr | Address of the low vacuum table | cdb_C5_read_lv |

## F91F: Line profile

| Address | Name | What it does | Called from |
|---|---|---|---|
| F91FC | line_profile_clear | Clears the 640 bytes | cdb_C2_scan_mode, msg_6B_line_profile |
| F921C | msg_6B_line_profile | 16 samples of the line profile, taken as they are or averaged with the old ones | bus_message |
| F92C9 | cdb_EC_read_line_profile | EC: line profile. Length in bytes 7 and 8 | scsi_dispatch |

## F931: Search curves and spot size texts

| Address | Name | What it does | Called from |
|---|---|---|---|
| F9316 | link_msg_0080_spot_texts | Message 0080 of NM12: one of the four spot size texts for CE 80 | link_message |
| F9356 | cdb_CE_80_spot_texts | CE 80: the texts | cdb_CE_read_options |
| F9393 | link_msg_0F08_lv_picture | Block of 643 bytes from the link | link_message |
| F945F | cdb_ED_82_read_lv_picture | ED 82: the same buffer after a message 0F08 of NM12 (5900 family) | cdb_ED_read_auto_data |
| F94B5 | set_semdata_ready |  | cdb_ED_82_read_lv_picture, link_msg_0F08_lv_picture |
| F94C7 | get_semdata_ready |  | cdb_CE_read_options |
| F94D8 | link_msg_0811_auto_data | Automatic function data from the link | link_message |
| F9636 | set_autodata_ready |  | cdb_ED_84_read_curve, link_msg_0811_auto_data, msg_6E_search_curve |
| F9648 | get_autodata_ready |  | cdb_CE_read_options |
| F9659 | cdb_ED_84_read_curve | ED 84: the search curve. Then CE 83 reads 0 again | cdb_ED_read_auto_data |
| F96AF | set_autodata_size | In bytes | autodata_add_word, link_msg_0811_auto_data, msg_6E_search_curve |
| F96C1 | get_autodata_size |  | cdb_CE_read_options |
| F96D0 | set_autodata_position |  | msg_6E_search_curve |
| F96E2 | autodata_add_word | Low byte first | msg_6E_search_curve |

## F971: State of the NM12 link

| Address | Name | What it does | Called from |
|---|---|---|---|
| F9715 | set_holder |  | link_msg_0A_holder |
| F9727 | get_holder |  | cdb_CA_read_auto |
| F9736 | set_link_auto_running | 1 to 7: which function | link_auto_function, link_msg_10_reply |
| F9748 | get_link_auto_running |  | link_msg_10_reply |

## F975: Registers

| Address | Name | What it does | Called from |
|---|---|---|---|
| F9757 | set_link_hv_ready |  | link_msg_0444_events |
| F9769 | get_link_hv_ready |  | link_msg_0444_events, set_reg_01_EvacSeq, set_vacuum_mode |
| F9778 | set_reg_01_EvacSeq | Register 01 | bus_message, link_msg_02_vacuum_state |
| F97D8 | set_reg_0F_AlcSeq | Register 0F | bus_message, link_msg_0416 |
| F97F4 | set_vacuum_mode | Register 00, 0 high or 1 low. Also clears the chamber pressure 07 and lets the picture show the pressure (low) or the signal name (high) | link_msg_0444_events, msg_44_vacuum_mode |
| F9861 | set_reg_02_EvacErr | Register 02 | bus_message, link_msg_041A, link_msg_0462_vent_lock, link_msg_0E00_vacuum_error |
| F987D | set_reg_03_EvacAtt | Register 03 | bus_message, link_msg_0416, link_msg_0444_events, link_msg_04FE_status |
| F9899 | get_reg_03_EvacAtt | Register 03 | link_msg_0416, link_msg_0444_events, link_msg_04FE_status |
| F98A8 | set_reg_0E_VentMode | Register 0E | link_msg_0444_events, msg_43_vent |
| F98C4 | set_reg_10_HT | Register 10 | link_message, msg_40_ht |
| F98E0 | set_reg_15_LoadCurr | Register 15 | bus_message, link_message |
| F98FC | set_reg_11_Accv | Register 11 | bus_message, link_msg_0009_accv |
| F9945 | set_reg_12_Fila | Register 12 | bus_message, link_message, msg_77 |
| F9961 | set_reg_1A_Fila_D_A | Register 1A | link_message, msg_77 |
| F997D | set_reg_13_GunBiasC | Register 13 | bus_message, link_message |
| F9999 | set_reg_14_GunBiasF | Register 14 | bus_message, link_message |
| F99B5 | set_reg_16_FilaLamp | Register 16 | bus_message, link_message, link_msg_02_vacuum_state |
| F99D1 | set_reg_20_GunAlinXT | Register 20 | bus_message, link_message |
| F99ED | set_reg_22_GunAlinXS | Register 22 | bus_message, link_message |
| F9A09 | set_reg_21_GunAlinYT | Register 21 | bus_message, link_message |
| F9A25 | set_reg_23_GunAlinYS | Register 23 | bus_message, link_message |
| F9A41 | set_reg_24_BeamBlank | Register 24 | link_message, msg_47_blank |
| F9A5D | set_reg_25_EmpMode | Register 25 | link_message, msg_77 |
| F9A79 | get_emp_mode | Register 25 | set_scan_mode |
| F9A88 | set_reg_30_CL | Register 30 | bus_message, link_message |
| F9AD2 | set_reg_32_OLC | Register 32 | link_message, msg_89_objective |
| F9AEE | set_reg_33_OLF | Register 33 | link_message, msg_89_objective |
| F9B0A | set_reg_38_WD | Register 38 | link_message, msg_1F_tables |
| F9B52 | set_reg_34_OLCL_RESET | Register 34 | link_message, msg_48_lens_reset |
| F9B6E | set_reg_37_OLWobb | Register 37 | link_message, msg_49_focus_wobbler |
| F9B8A | set_reg_36_DFC | Register 36 | link_message, msg_4A_dynamic_focus |
| F9BA6 | set_reg_35_DFCLevel | Register 35 | bus_message, link_message |
| F9BC2 | set_reg_40_StigX | Register 40 | bus_message, link_message |
| F9BDE | set_reg_41_StigY | Register 41 | bus_message, link_message |
| F9BFA | set_image_source | Register 82, picture source at port 210 | link_msg_0022_signal, msg_4F_signal |
| F9C8A | get_reg_82_Ims | Register 82 | **unused** |
| F9C99 | set_reg_50_Mag | Register 50 | bus_message, link_msg_0008_magnification |
| F9CF5 | msg_4E_empty | Does nothing | link_message, msg_4E |
| F9D01 | set_reg_52_Scan_rotation | Register 52 | bus_message, link_message |
| F9D1D | set_reg_70_AfcCurr | Register 70 | bus_message, link_message |
| F9D39 | set_reg_60_FineShiftX | Register 60 | bus_message, link_message |
| F9D55 | set_reg_61_FineShiftY | Register 61 | bus_message, link_message |
| F9D71 | set_reg_1B_CollectorVoltage | Register 1B | bus_message, link_message |
| F9D8D | set_reg_80_Cont | Register 80 | bus_message, link_message |
| F9DA9 | set_reg_81_Brt | Register 81 | bus_message, link_message |
| F9DC5 | set_reg_8C_BrtFine | Register 8C | link_message |
| F9DE1 | set_reg_86_Suppress | Register 86 | bus_message |
| F9DFD | set_reg_84_ShadowLevel | Register 84 | bus_message, link_message |
| F9E19 | set_reg_92_AFD | Register 92 | link_msg_10_reply, msg_53_auto_focus |
| F9E35 | set_reg_91_ASD | Register 91 | link_msg_10_reply, msg_54_auto_stigmator |
| F9E51 | set_reg_90_ACB | Register 90 | link_msg_10_reply, msg_52_auto_contrast |
| F9E6D | set_reg_93_AGC | Register 93 | link_msg_10_reply, msg_41_gun_alignment |
| F9E89 | set_reg_97_AFS | Register 97 | link_msg_10_reply, msg_41_gun_alignment |
| F9EA5 | set_reg_98_AGA | Register 98 | link_msg_10_reply, msg_41_gun_alignment |
| F9EC1 | set_reg_94_PHOTO_AUTO | Register 94 | link_msg_10_reply, msg_5E_photo_auto |
| F9EDD | set_reg_95_ACCV_AUTO | Register 95 | link_msg_10_reply, msg_5F_accv_auto |
| F9EF9 | set_reg_96_AGCTYPE | Register 96 | bus_message, cdb_FA_bus_send_wait |
| F9F15 | get_reg_96_AGCTYPE | Register 96 | link_auto_function |
| F9F24 | set_reg_F3_PcdStatus | Register F3 | link_message, msg_73_pcd |
| F9F40 | set_reg_F2_PcdMode | Register F2 | link_msg_09_pcd, msg_73_pcd |
| F9F5C | set_reg_F4_PcdWarning | Register F4 | msg_73_pcd |
| F9F78 | set_reg_F0_VsitfStatus | Register F0 | link_msg_0462_vent_lock, msg_74_vent_lock |
| F9F94 | set_reg_F1_VentLockMode | Register F1 | link_msg_0462_vent_lock, msg_74_vent_lock |
| F9FB0 | set_reg_C2_EsitfStatus | Register C2 | link_msg_0460_esitf, link_msg_04FE_status, msg_75 |
| F9FCC | set_reg_C3_EsitfExt | Register C3 | link_msg_0460_esitf, msg_75 |
| F9FE8 | set_reg_C4_EsitfCh | Register C4 | link_msg_0460_esitf, msg_75 |
| FA004 | set_reg_C5_EsitfPort | Register C5 | link_msg_0460_esitf, msg_75 |
| FA020 | set_reg_C6_EsitfErr | Register C6 | msg_75 |
| FA03C | set_reg_E5_StgMove | Register E5 | link_message |
| FA058 | set_reg_E6_StgBacklash_mode | Register E6 | link_message |
| FA074 | set_reg_E7_holder | Register E7 | link_msg_0A40_esitf_error |
| FA090 | get_reg_E7_holder | Register E7 | link_msg_0A40_esitf_error |
| FA09F | set_reg_BE_SCS_mode | Register BE. On: magnification code 0 to NM11, off: the present code again | msg_79_chamber_scope |
| FA0D1 | set_reg_19_FilaMode | Register 19 | link_msg_2402_vt1, msg_77 |
| FA0ED | set_reg_E9_VT1 | Register E9 | msg_77 |
| FA109 | set_reg_EA_VT3 | Register EA | link_msg_041A, msg_77 |
| FA125 | set_reg_EB_ChamberPressure | Register EB | msg_77 |
| FA141 | set_reg_EC_GunPressure | Register EC | msg_77 |
| FA15D | set_reg_ED_SipMode | Register ED | msg_77 |
| FA179 | set_reg_EE_SipPowerMode | Register EE | msg_77 |
| FA195 | set_reg_EF_UHV_ProtectionMode | Register EF | msg_77 |
| FA1B1 | set_reg_F6_EvacPermission | Register F6 | link_msg_041A |

## FA1C: Command C1 and its frame counters

| Address | Name | What it does | Called from |
|---|---|---|---|
| FA1CD | set_single_capture | C1 01: freeze at the end of the n-th frame | cdb_C1_photo, isr_FF_frame_end |
| FA1DF | get_single_capture |  | isr_FF_frame_end |
| FA1EE | set_single_capture_frames |  | cdb_C1_photo |
| FA200 | get_single_capture_frames |  | isr_FF_frame_end |
| FA20F | set_prescan | C1 00 00: first part, frames before the recording | cdb_C1_photo, isr_FF_frame_end |
| FA221 | get_prescan |  | isr_FF_frame_end |
| FA230 | set_acquire | Second part, the recording | isr_FF_frame_end |
| FA242 | get_acquire |  | isr_FF_frame_end |
| FA251 | set_prescan_frames | C1 00 01, data byte 4 | cdb_C1_photo |
| FA263 | get_prescan_frames |  | isr_FF_frame_end |
| FA272 | set_acquire_frames | C1 00 01, data byte 5 | cdb_C1_photo |
| FA284 | get_acquire_frames |  | isr_FF_frame_end |
| FA293 | empty_C1 | Does nothing | cdb_C1_photo |
| FA2A4 | cdb_C1_photo | C1: capture or record after n frames | scsi_dispatch |

## FA37 to FAEA: RS485 bus

| Address | Name | What it does | Called from |
|---|---|---|---|
| FA377 | bus_get_message | Takes one message out of the receive ring | bus_message |
| FA488 | isr_FE_bus_receive | RS485 byte received: token, messages, search for boards | interrupt |
| FA94E | isr_F9_bus_send | RS485 byte sent, or its time is over | interrupt |
| FACC5 | bus_is_empty | FF = no message waits | bus_get_message, bus_message |
| FACE9 | bus_send_8 | 8 bytes to the boards | queue_message_8 |
| FAD3E | bus_queue | Into the send ring. Not 0 = no room | bus_send_2, bus_send_4, bus_send_8, cdb_C0_bus_send_n and 1 more |
| FADF1 | bus_queue_room | Free bytes in the send ring | bus_queue |
| FAE3A | bus_send_2 | 2 bytes to the boards | link_auto_finish, link_msg_0444_events, link_msg_0460_esitf, link_start_auto_1 and 11 more |
| FAE6B | bus_send_4 | 4 bytes to the boards | link_msg_0444_events, queue_message_4, set_image_source, set_reg_30_CL and 1 more |
| FAEA8 | bus_init | Own address 20, interrupts on | main |

## FAF7 to FC28: C library (names inferred)

| Address | Name | What it does | Called from |
|---|---|---|---|
| FAF75 | memset | C library | line_profile_clear |
| FAF94 | itoa | C library | draw_pressure, draw_spot_size, draw_wd, link_msg_0811_auto_data |
| FAFCF | strcpy | C library | clear_photo_number, clear_second_text, clear_title, draw_pressure and 6 more |
| FAFFB | lmul | C library, only for the averaging table | **unused**, average_lut_build |
| FB01B | lmul_in_place | 32-bit multiply of a variable in place (C library) | link_msg_0008_magnification |
| FB041 | ldiv | C library, only for the averaging table | **unused**, average_lut_build |
| FB08B | lrem_unused | C library, never used | **unused** |
| FB0D6 | uldiv_unused | C library, never used | **unused** |
| FB0FC | ulrem_unused | C library, never used | **unused** |
| FB23B | udiv32 | C library, only used by the unused divide routines | **unused**, ldiv, lrem_unused, uldiv_unused, ulrem_unused |
| FB26F | strlen | C library | draw_pressure, draw_spot_size, draw_wd, put_string |
| FB284 | strncmp |  | link_msg_0F01_version |
| FB2B2 | memcpy | C library | autodata_add_word, cdb_D2_test_pattern, link_msg_000A_events, link_msg_0811_auto_data and 4 more |
| FB2D1 | abort_message | C library: prints the message and stops | copy_initial_data, dos_exit, exit, null_check and 1 more |
| FB2DC | start | Reset: stack, data, then main | dos_exit |
| FB3A5 | set_c_vectors | C library: takes interrupt 0, divide error | start |
| FB3E4 | divide_error | C library | abort_message |
| FB406 | write_message | C library | fatal_error |
| FB427 | c_lib_ret_1 |  | c_lib_unused_4, null_check |
| FB42F | c_lib_ret_2 |  | copy_initial_data |
| FB43A | c_lib_unused_1 | Never used | **unused** |
| FB440 | strncpy | C library | copy_own_version, link_msg_0080_spot_texts |
| FB49B | c_lib_unused_2 | Never used | **unused** |
| FB4DB | c_lib_unused_3 | Never used | **unused**, c_lib_unused_2 |
| FB4F4 | call_main | C library: heap, arguments, main | start |
| FB574 | exit | C library. main never returns | call_main, start |
| FB5AC | run_exit_list | C library | exit |
| FB646 | c_lib_ret_3 |  | run_exit_list |
| FB64A | heap_lock | C library | free, malloc_unused |
| FB66A | heap_unlock | C library | free, malloc_unused |
| FB694 | malloc_unused | C library, never used | **unused** |
| FB82D | free | C library, only from exit | malloc_unused, run_exit_list |
| FBBA4 | sbrk_unused | C library | **unused**, malloc_unused |
| FBC24 | flush_all | C library | run_exit_list |
| FBCA4 | restore_vectors | C library | dos_exit, flush_all |
| FBCCE | atexit_unused | C library, never used | **unused** |
| FBCFB | run_atexit | C library | exit |
| FBD1A | copy_initial_data | C library: copies the start values of the data segment from ROM | start |
| FBDC4 | set_arguments | C library | copy_initial_data |
| FBE11 | set_environment | C library | copy_initial_data |
| FBE64 | null_check | C library: warns when address 0 was written | stdio_init |
| FBF04 | parse_environment | C library | parse_environment, set_environment |
| FC063 | fatal_error | C library | parse_environment, set_arguments |
| FC0AE | stdio_init | C library | copy_initial_data |
| FC178 | print_error | C library | null_check |
| FC1C7 | find_message | C library | fatal_error, null_check |
| FC1EB | c_lib_write | C library | null_check |
| FC213 | c_lib_putch | C library | null_check |
| FC25E | c_lib_unused_4 | Never used | **unused** |
| FC282 | dos_exit | C library | c_lib_unused_2, c_lib_unused_3, divide_error, start |
