# Every routine

All 502 routines of the program, by source file. A source file is one code segment, so the grouping is JEOL's own. Made by [make_pages.py](../../NP-image-memory/FIS-V3.14/tools/make_pages.py) from the listing and [names.txt](tools/names.txt).

- **30 routines are never used.** Nothing calls them from the reset or an interrupt. They are marked "unused".
- The names and purposes are from reading the code *[F]*. Names of registers are JEOL's, from the PC program *[D]*. Titles of the files are ours.
- Address = linear address, as in the [listing](listings).


## F000: Messages from the bus, version, timed jobs, main loop

| Address | Name | What it does | Called from |
|---|---|---|---|
| F0000 | bus_message | Main loop: one message from the bus, finds its routine | main |
| F06C3 | msg_1E80_gun_bias_adj | Register for the gun bias adjustment, high byte first | bus_message |
| F06F2 | msg_1E81 | Register B1 | bus_message |
| F0721 | msg_1E82 | Register B2 | bus_message |
| F0750 | msg_1E83 | Register B3 | bus_message |
| F077F | msg_1E84_OL_WD | Register B4 | bus_message |
| F079E | msg_3F_WdZsensor | Register BD | bus_message |
| F07C0 | msg_1E85_ZsensorOff | Registers B5, B6 | bus_message |
| F07F6 | msg_1E86_VideoOff | Registers B7, B8 | bus_message |
| F082C | msg_1E87_Zsensor_A_D | Registers B9, BA | bus_message |
| F0862 | msg_1E8E | Register BB | bus_message |
| F0881 | msg_1E8F | Register BC | bus_message |
| F08A0 | msg_1F01 | Registers A0, A2, A3 | bus_message |
| F08E1 | msg_1F0A | Registers AC, AE, AF | bus_message |
| F0922 | msg_1F06 | Registers A4, A6, A7 | bus_message |
| F0987 | msg_1F03 | Registers A8, AA, AB | bus_message |
| F09F6 | msg_90_AfcCurr | Register 70 | bus_message |
| F0A15 | msg_91_AfcAlinX | Register 62 | bus_message |
| F0A37 | msg_92_AfcAlinY | Register 63 | bus_message |
| F0A59 | msg_8E_FineShiftX | Register 60 | bus_message |
| F0A78 | msg_8F_FineShiftY | Register 61 | bus_message |
| F0A97 | msg_1F00_wd | Register WD, and the WD on the photo text (item 4) | bus_message |
| F0ACB | msg_63_vacuum_status | Register vacuum state. With state 5 the pressure text is cleared | bus_message |
| F0B11 | msg_67_airlock_status | Register airlock state | bus_message |
| F0B33 | msg_64_evac_fault | Register EVAC fault number | bus_message |
| F0B55 | msg_65_evac_switches | Register EVAC switches | bus_message |
| F0B77 | msg_40_HT | Register 10 | bus_message |
| F0BBF | msg_42_evac_request | Registers F6, FB. 4280 starts the 0.5 s wait | bus_message |
| F0C0B | answer_evac_request | 0.5 s after 4280 | main |
| F0C35 | pc_watchdog_check | 2.5 s after 77E0 | main |
| F0C5F | msg_43_VentPermission | Register F7 | bus_message |
| F0C97 | msg_44_vacuum_mode | Register 00, F8 | bus_message |
| F0D33 | msg_45_AlcEvacPermission | Register F9 | bus_message |
| F0D6B | msg_46_AlcVentPermission | Register FA | bus_message |
| F0DA3 | msg_61_FilaLamp | Register 16 | bus_message |
| F0DC5 | msg_62_LoadCurr | Register 15 | bus_message |
| F0DE7 | msg_47_BeamBlank | Register 24 | bus_message |
| F0E2F | msg_48_OLCL_RESET | Register 34 | bus_message |
| F0E84 | msg_49_OLWobb | Register 37 | bus_message |
| F0ECC | msg_4A_DFC | Register 36 | bus_message |
| F0F14 | msg_4B_ScanSpeed | Register 51 | bus_message |
| F0F4D | msg_4D_AfcWobb | Register 71 | bus_message |
| F0F95 | msg_4E_Rrd | Register 53 | bus_message |
| F0FDD | msg_4F_image_signal | Register signal, port 210 bit 7 (1 for signals 5 and 6), signal name on the photo text | bus_message |
| F1043 | msg_50_Polarity | Register 83 | bus_message |
| F10A7 | msg_51_GainFilter | Register 87 | bus_message |
| F10CA | msg_5C_Polarity | Register 85 | bus_message |
| F1112 | msg_52_ACB | Register 90 | bus_message |
| F115A | msg_54_ASD | Register 91 | bus_message |
| F11A2 | msg_53_AFD | Register 92 | bus_message |
| F11EA | msg_41_AGC | Register 93 | bus_message |
| F1232 | msg_5E_PHOTO_AUTO | Register 94 | bus_message |
| F127A | msg_5F_ACCV_AUTO | Register 95 | bus_message |
| F12C2 | msg_80_accv | Register kV code, and the kV on the photo text (item 2) | bus_message |
| F12FC | msg_81_Fila | Register 12 | bus_message |
| F131E | msg_82_GunBiasC | Register 13 | bus_message |
| F1340 | msg_83_GunBiasF | Register 14 | bus_message |
| F1362 | msg_84_GunAlinXT | Register 20 | bus_message |
| F1384 | msg_86_GunAlinYT | Register 21 | bus_message |
| F13A6 | msg_85_GunAlinXS | Register 22 | bus_message |
| F13C8 | msg_87_GunAlinYS | Register 23 | bus_message |
| F13EA | msg_8D_mag | Register magnification, port 170 code, and the photo text (item 3) | bus_message |
| F1430 | msg_88_spot_size | Register condenser lens, and the spot size on the photo text (item 5) | bus_message |
| F1464 | msg_89_OLC | Registers 32, 33 | bus_message |
| F14A4 | msg_8A_StigX | Register 40 | bus_message |
| F14C3 | msg_8B_StigY | Register 41 | bus_message |
| F14E2 | msg_8C_DFCLevel | Register 35 | bus_message |
| F1504 | msg_95_Cont | Register 80 | bus_message |
| F1523 | msg_96_Brt | Register 81 | bus_message |
| F1542 | msg_97_ShadowLevel | Register 84 | bus_message |
| F1561 | msg_98_Suppress | Register 86 | bus_message |
| F1580 | msg_94_Scan_rotation | Register 52 | bus_message |
| F159F | msg_70_PRD_PHOTO | Register C0 | bus_message |
| F15E7 | msg_7100_lv | LV mode: byte 3 = 2 shows the last pressure, 4 sets the LV register from word 4 / 4 | bus_message |
| F1634 | msg_7102_Orifice | Register 05 | bus_message |
| F1669 | msg_7186_ValvePosition | Register 09 | bus_message |
| F168B | msg_7107_lv_pressure | Register LV pressure, and the pressure on the photo text (item 10) | bus_message |
| F16BF | msg_7185_AutoPressure | Register 0B | bus_message |
| F16DE | msg_7108_ArrivalPressure | Register 06 | bus_message |
| F16FD | msg_7109_ValveLockStatus | Register 08 | bus_message |
| F1720 | msg_710A_SearchError | Register 0C | bus_message |
| F1736 | msg_710B_ValveErr | Register 48 | bus_message |
| F1755 | msg_7142_LvValveAdjMode | Register 49 | bus_message |
| F178C | msg_7143_LvMonMode | Register 4A | bus_message |
| F17C3 | msg_71C1_lv_table | One entry of the needle table: number, gauge code, needle position | bus_message |
| F17F5 | msg_71CF_LvTableEnd | Register 4B | bus_message |
| F180B | msg_7101_SearchStatus | Register 0A | bus_message |
| F1840 | msg_EF_version | Version of a board into the version table | bus_message |
| F1AE2 | msg_72_scan | Registers D3 to D8, DA to DD | bus_message |
| F1BCD | msg_59_BcxLsp | Register D2 | bus_message |
| F1C04 | msg_73_PcdMode | Registers F2, F3, F4 | bus_message |
| F1C5E | msg_74_VsitfStatus | Registers F0, F1 | bus_message |
| F1CA0 | msg_75 | Registers C2 to C6 | bus_message |
| F1D39 | msg_77 | Registers 19, 1A, 25, E9 to EF | bus_message |
| F1E82 | msg_78_CRU_TSLD_HS_SHIC_StageTyp | Register FC | bus_message |
| F1ECB | msg_1E10 | Answers of the gun part: 10, 12 to 16 each set a register from byte 3 / 4. 11 does nothing | bus_message |
| F1F84 | msg_68_MagRatio | Register 5E | bus_message |
| F1FA3 | pc_watchdog_start | Clears the counter and starts the watchdog. Called when the PC sends 77E0 | cdb_C0_bus_send_2 |
| F1FC1 | pc_watchdog_stop | Stops the watchdog. Called when the PC sends 77E1 | cdb_C0_bus_send_2, pc_watchdog_check |
| F1FD3 | set_required_nodes | Fills the list of boards that must be on the bus: 20 22 24 21 25. The same for every microscope | main |
| F1FF8 | init_image_board | At power-on: frame interrupt, scan mode 1, tables, cleared memory, ports, text and own version | main |
| F20D5 | tick_5ms | Counts the times of all jobs | isr_F8_tick |
| F2169 | enable_tick | Starts the V50 timer interrupt, every 5 ms | main |
| F2196 | main | Start-up, then the endless main loop | call_main |
| F223E | cpu_init_unused | Never called. An older set-up of all V50 functions in one piece | **unused** |

## F223: V50 set-up

| Address | Name | What it does | Called from |
|---|---|---|---|
| F22F5 | serial_init | V50 serial port for the RS485 bus: 8 data bits, no parity, baud divider 0x40 | cpu_init |
| F231D | interrupt_controller_init | V50 interrupt controller: vectors F8 to FF, all interrupts off at first | cpu_init |
| F2345 | timer0_init | Counter 0, mode 3, divider 6000 hex: the 5 ms tick | timers_init |
| F236F | timer1_init | Counter 1, mode 3, divider 0020: clock of the serial port that the program never uses | timers_init |
| F238F | timer2_init | Counter 2, mode 3, divider 0020 | timers_init |
| F23AF | timers_init | The three V50 timers | enable_tick |
| F23C7 | cpu_init | V50 wait states, chip functions, serial port, interrupts | start |

## F243: Interrupts and waits

| Address | Name | What it does | Called from |
|---|---|---|---|
| F2439 | delay | Busy wait, in units of delay_unit | palette_init, scsi_serve |
| F2448 | short_delay_unused | Never called | **unused** |
| F245B | delay_unit | 316 NOPs, the unit of delay | delay |
| F25CB | short_delay_unit | 15 NOPs, only from short_delay_unused | **unused**, short_delay_unused |
| F25DB | isr_F8_tick | Interrupt F8, every 5 ms | interrupt |
| F25FD | isr_unused_0 | Never used | **unused** |
| F2614 | isr_unused_1 | Never used | **unused** |
| F262B | isr_mask_int3_unused | Never used. Would switch interrupt 3 off | **unused** |
| F2656 | isr_unused_2 | Never used | **unused** |
| F266D | isr_FD_scsi | Interrupt FD, SCSI chip | interrupt |
| F268F | isr_unused_3 | Never used | **unused** |
| F26A6 | isr_FF_frame_end | Interrupt FF, end of a frame: sets register D0, so that the PC sees the freeze | interrupt |
| F26CD | empty_unused_1 | Never used | **unused** |
| F26DB | empty_unused_2 | Never used | **unused** |

## F26E: SCSI chip

| Address | Name | What it does | Called from |
|---|---|---|---|
| F26E9 | scsi_init | SCSI chip: own address from port 200, clock, start | start |
| F2782 | scsi_serve | Main loop: runs a command that has arrived | main |
| F27DD | scsi_set_selected | Notes that the PC has selected the board | scsi_interrupt |
| F27EF | scsi_clear_selected | Command done | scsi_serve |
| F2800 | scsi_is_selected | 1 = a command waits | scsi_serve |
| F280F | scsi_interrupt | SCSI interrupt: remembers a selection, and waits for the end of a bus reset | isr_FD_scsi |
| F284D | scsi_get_command | The message and the 6 or 10 command bytes, one by one with REQ and ACK by hand. No time limit | scsi_serve |
| F2965 | scsi_bus_free | Lets all SCSI lines go | scsi_serve |
| F2977 | scsi_send_status | Status phase: sends the status byte | scsi_serve |
| F29B7 | scsi_set_status | 0 good, 2 check condition | cdb_00_test_ready, cdb_02_anything_new, cdb_03_request_sense, cdb_12_inquiry and 27 more |
| F29C9 | scsi_send_message | Status byte, then message 00 | scsi_serve |
| F2A08 | dma_setup | V50 DMA channel for the transfer: direction, address, length | cdb_03_request_sense, cdb_12_inquiry, cdb_C0_bus_send_2, cdb_C0_bus_send_4 and 20 more |
| F2A85 | dma_setup_2 | Exact copy of dma_setup, only for command D0 | cdb_D0_read_all_registers |
| F2B02 | scsi_data_phase | Starts the SCSI data phase, length up to 65535 | cdb_03_request_sense, cdb_12_inquiry, cdb_C0_bus_send_2, cdb_C0_bus_send_4 and 18 more |
| F2B34 | scsi_data_phase_long | Starts the SCSI data phase, length up to 65536 | cdb_E0_write_lut, cdb_E8_read_image, cdb_EA_write_image |
| F2B67 | scsi_run_transfer | Waits for the end with no time limit | cdb_03_request_sense, cdb_12_inquiry, cdb_C0_bus_send_2, cdb_C0_bus_send_4 and 21 more |

## F2B8: SCSI commands, low vacuum table, line profile, photo capture, registers

| Address | Name | What it does | Called from |
|---|---|---|---|
| F2B89 | msg_6E_lv_tables | Receives four LV tables: 6E 08 start or clear, 09 choose, 0A size, 0B step, 0C one value | bus_message |
| F2D06 | scsi_dispatch | Finds the routine for the SCSI command. An unknown command gives good status and does nothing | scsi_serve |
| F2FD8 | line_profile_clear | Clears the 640 bytes | cdb_C2_scan_mode, msg_6B_line_profile |
| F2FF8 | line_profile_test_unused | Never called. Fills the line profile with a ramp | **unused** |
| F302B | msg_6B_line_profile | 16 samples of the line profile, taken as they are or averaged with the old ones | bus_message |
| F30FF | cdb_EC_read_line_profile | EC: line profile. Length in bytes 7 and 8 | scsi_dispatch |
| F314C | cdb_E0_write_lut | E0: writes half of the averaging table | scsi_dispatch |
| F3213 | cdb_E8_read_image | E8: reads the image memory | scsi_dispatch |
| F3387 | cdb_EA_write_image | EA: writes the image memory | scsi_dispatch |
| F34FB | cdb_DC_read_port | DC: reads any port | scsi_dispatch |
| F356B | cdb_DD_write_port | DD: writes any port | scsi_dispatch |
| F35F5 | cdb_00_test_ready | 00: always good, also when the bus stands still | scsi_dispatch |
| F360B | set_first_poll | Set at start-up | cdb_02_anything_new, main |
| F361D | is_first_poll | The same, read | cdb_02_anything_new |
| F362C | cdb_02_anything_new | 02: check condition with sense 6/29 the first time, later 9/80 if a register is new, else good | scsi_dispatch |
| F3683 | cdb_03_request_sense | 03: sense data of 18 bytes, then clears the code | scsi_dispatch |
| F36D8 | cdb_12_inquiry | 12: inquiry. With a LUN it gives another name | scsi_dispatch |
| F3723 | cdb_C0_bus_send_2 | C0 with 2 bytes: takes them from the PC and sends them on the bus. 77E0 and 77E1 also start and stop the watchdog | scsi_dispatch |
| F379F | bus_send_2_checked | Puts 2 bytes in the bus queue. 1 = done, 0 = full | answer_evac_request, cdb_C0_bus_send_2, pc_watchdog_check |
| F37C0 | bus_send_4_checked | The same for 4 bytes | cdb_C0_bus_send_4 |
| F37E5 | bus_send_8_checked | The same for 8 bytes | cdb_C0_bus_send_8 |
| F3810 | cdb_C0_bus_send_4 | C0 with 4 bytes | scsi_dispatch |
| F3885 | cdb_C0_bus_send_8 | C0 with 8 bytes | scsi_dispatch |
| F3927 | cdb_C0_bus_send_n | C0 with another length | scsi_dispatch |
| F397E | cdb_C2_scan_mode | C2: scan mode, memory mode, exposure meter. C2 00 and unknown C2 do not set a status, so the PC gets the one of the command before | scsi_dispatch |
| F3AA1 | cdb_C3_image_setting | C3: freeze, scan restart, cursor, text, printer, photo text | scsi_dispatch |
| F3D53 | photo_start | Printer start pulse | cdb_C3_image_setting |
| F3D66 | photo_status_check | Main loop: register C1 from the busy signal of the printer | main |
| F3D9C | cdb_D0_read_all_registers | D0: all registers, 4 bytes each | scsi_dispatch |
| F3DE5 | cdb_C8_read_optics | C8: one register of the column | scsi_dispatch |
| F4205 | cdb_C6_read_gun | C6: one register of the gun | scsi_dispatch |
| F4324 | cdb_C7_read_lab6 | C7: gun values of the LaB6 machines, 18 bytes | scsi_dispatch |
| F43E2 | cdb_C4_read_vacuum | C4: one register of the vacuum | scsi_dispatch |
| F44B1 | cdb_C5_read_lv | C5: one register of the low vacuum, or its table | scsi_dispatch |
| F4629 | cdb_CA_read_auto | CA: one register of the automatic functions | scsi_dispatch |
| F47B1 | cdb_CC_read_system | CC: 02 = exposure meter on or off, 80 = size of the register table | scsi_dispatch |
| F4839 | cdb_CE_read_options | CE: registers F0, F1, F2, F3, F4, C2 to C5 and D3 | scsi_dispatch |
| F498D | cdb_DE_read_version | DE: 24 bytes of the version table | scsi_dispatch |
| F49D4 | cdb_D4_read_lv_table_head | D4: 10 bytes at the start of LV table (byte 1): full, size, step | scsi_dispatch |
| F4A1B | cdb_D5_read_lv_table | D5: values of LV table (byte 1), 2 bytes each, count in byte 4. 0 = 256 | scsi_dispatch |
| F4A78 | set_reg_00_EvacMode | Register 00 | msg_44_vacuum_mode |
| F4A97 | set_reg_01_EvacSeq | Register 01, marked new only if the value changes | msg_63_vacuum_status |
| F4AC2 | set_reg_02_EvacErr | Register 02 | msg_64_evac_fault |
| F4AE1 | set_reg_03_EvacAtt | Register 03 | msg_65_evac_switches |
| F4B00 | set_reg_FB_EvacSwitch_ON | Register FB | answer_evac_request |
| F4B1F | set_reg_04_PressureAdjMode | Register 04 | msg_7100_lv |
| F4B3E | set_reg_05_Orifice | Register 05 | msg_7102_Orifice |
| F4B5D | set_reg_06_ArrivalPressure | Register 06 | msg_7108_ArrivalPressure |
| F4B7C | set_reg_07_ManualPressure | Register 07 | msg_7107_lv_pressure |
| F4B9B | set_shown_pressure | Keeps the last pressure for the photo text | msg_44_vacuum_mode, msg_63_vacuum_status |
| F4BAD | get_shown_pressure | The last pressure | msg_7100_lv |
| F4BBC | set_reg_08_ValveLockStatus | Register 08 | msg_7109_ValveLockStatus |
| F4BDB | set_reg_09_ValvePosition | Register 09 | msg_7186_ValvePosition |
| F4BFA | set_reg_0A_SearchStatus | Register 0A | msg_7101_SearchStatus |
| F4C19 | set_reg_0B_AutoPressure | Register 0B | msg_7185_AutoPressure |
| F4C38 | get_reg_0B_unused | Never called | **unused** |
| F4C47 | set_reg_0C_SearchError | Register 0C | msg_710A_SearchError |
| F4C66 | set_reg_48_ValveErr | Register 48 | msg_710B_ValveErr |
| F4C85 | set_reg_49_LvValveAdjMode | Register 49 | msg_7142_LvValveAdjMode |
| F4CA4 | set_reg_4A_LvMonMode | Register 4A | msg_7143_LvMonMode |
| F4CC3 | set_reg_4B_LvTableEnd | Register 4B, from message 71CF | msg_71CF_LvTableEnd |
| F4CE2 | clear_reg_4B | Sets register 4B after the PC has read the table with C5 | cdb_C5_read_lv |
| F4D01 | set_reg_0F_AlcSeq | Register 0F, marked new only if the value changes | msg_67_airlock_status |
| F4D2C | set_reg_F6_EvacPermission | Register F6 | msg_42_evac_request |
| F4D4B | set_reg_F7_VentPermission | Register F7 | msg_43_VentPermission |
| F4D6A | set_reg_F8_LvPermission | Register F8 | msg_44_vacuum_mode |
| F4D89 | set_reg_F9_AlcEvacPermission | Register F9 | msg_45_AlcEvacPermission |
| F4DA8 | set_reg_FA_AlcVentPermission | Register FA | msg_46_AlcVentPermission |
| F4DC7 | set_reg_10_HT | Register 10 | msg_40_HT |
| F4DE6 | set_reg_11_Accv | Register 11 | msg_80_accv |
| F4E05 | set_reg_12_Fila | Register 12, marked new only if the value changes | msg_77, msg_81_Fila |
| F4E30 | set_reg_1A_Fila_D_A | Register 1A | msg_77 |
| F4E4F | set_reg_13_GunBiasC | Register 13, marked new only if the value changes | msg_82_GunBiasC |
| F4E7A | set_reg_14_GunBiasF | Register 14, marked new only if the value changes | msg_83_GunBiasF |
| F4EA5 | set_reg_16_FilaLamp | Register 16 | msg_61_FilaLamp |
| F4EC4 | set_reg_15_LoadCurr | Register 15, marked new only if the value changes | msg_62_LoadCurr |
| F4EEF | set_reg_20_GunAlinXT | Register 20, marked new only if the value changes | msg_84_GunAlinXT |
| F4F1A | set_reg_21_GunAlinYT | Register 21, marked new only if the value changes | msg_86_GunAlinYT |
| F4F45 | set_reg_22_GunAlinXS | Register 22, marked new only if the value changes | msg_85_GunAlinXS |
| F4F70 | set_reg_23_GunAlinYS | Register 23, marked new only if the value changes | msg_87_GunAlinYS |
| F4F9B | set_reg_24_BeamBlank | Register 24 | msg_47_BeamBlank |
| F4FBA | set_reg_30_CL | Register 30 | msg_88_spot_size |
| F4FD9 | set_reg_32_OLC | Register 32 | msg_89_OLC |
| F4FF8 | set_reg_33_OLF | Register 33 | msg_89_OLC |
| F5017 | set_reg_34_OLCL_RESET | Register 34 | msg_48_OLCL_RESET |
| F5036 | set_reg_35_DFCLevel | Register 35, marked new only if the value changes | msg_8C_DFCLevel |
| F5061 | set_reg_36_DFC | Register 36, marked new only if the value changes | msg_4A_DFC |
| F508C | set_reg_37_OLWobb | Register 37, marked new only if the value changes | msg_49_OLWobb |
| F50B7 | set_reg_38_WD | Register 38 | msg_1F00_wd |
| F50D6 | set_reg_40_StigX | Register 40 | msg_8A_StigX |
| F50F5 | set_reg_41_StigY | Register 41 | msg_8B_StigY |
| F5114 | set_reg_50_Mag | Register 50 | msg_8D_mag |
| F5133 | set_reg_51_ScanSpeed | Register 51 | msg_4B_ScanSpeed |
| F5152 | set_reg_52_Scan_rotation | Register 52, marked new only if the value changes | msg_94_Scan_rotation |
| F517D | set_reg_53_Rrd | Register 53, marked new only if the value changes | msg_4E_Rrd |
| F51A8 | set_reg_5E_MagRatio | Register 5E | msg_68_MagRatio |
| F51C7 | set_reg_60_FineShiftX | Register 60, marked new only if the value changes | msg_8E_FineShiftX |
| F51F2 | set_reg_61_FineShiftY | Register 61, marked new only if the value changes | msg_8F_FineShiftY |
| F521D | set_reg_62_AfcAlinX | Register 62, marked new only if the value changes | msg_91_AfcAlinX |
| F5248 | set_reg_63_AfcAlinY | Register 63, marked new only if the value changes | msg_92_AfcAlinY |
| F5273 | set_reg_64_FineShiftSpeed | Register 64, marked new only if the value changes | **unused** |
| F529E | set_reg_65_FineShiftMode | Register 65 | bus_message |
| F52BD | set_reg_70_AfcCurr | Register 70, marked new only if the value changes | msg_90_AfcCurr |
| F52E8 | set_reg_71_AfcWobb | Register 71, marked new only if the value changes | msg_4D_AfcWobb |
| F5313 | set_reg_80_Cont | Register 80 | msg_95_Cont |
| F5332 | set_reg_81_Brt | Register 81 | msg_96_Brt |
| F5351 | set_reg_82_Ims | Register 82 | msg_4F_image_signal |
| F5370 | set_reg_83_Polarity | Register 83, marked new only if the value changes | msg_50_Polarity |
| F539B | set_reg_84_ShadowLevel | Register 84, marked new only if the value changes | msg_97_ShadowLevel |
| F53C6 | set_reg_85_Polarity | Register 85, marked new only if the value changes | msg_5C_Polarity |
| F53F1 | set_reg_86_Suppress | Register 86 | msg_98_Suppress |
| F5410 | set_reg_87_GainFilter | Register 87, marked new only if the value changes | msg_51_GainFilter |
| F543B | set_reg_90_ACB | Register 90 | msg_52_ACB |
| F545A | set_reg_91_ASD | Register 91 | msg_54_ASD |
| F5479 | set_reg_92_AFD | Register 92 | msg_53_AFD |
| F5498 | set_reg_93_AGC | Register 93 | msg_41_AGC |
| F54B7 | set_reg_94_PHOTO_AUTO | Register 94 | msg_5E_PHOTO_AUTO |
| F54D6 | set_reg_95_ACCV_AUTO | Register 95 | msg_5F_ACCV_AUTO |
| F54F5 | set_reg_A0 | Register A0 | msg_1F01 |
| F5514 | set_reg_A2 | Register A2 | msg_1F01 |
| F5533 | set_reg_A3 | Register A3 | msg_1F01 |
| F5552 | set_reg_AC | Register AC | msg_1F0A |
| F5571 | set_reg_AE | Register AE | msg_1F0A |
| F5590 | set_reg_AF | Register AF | msg_1F0A |
| F55AF | set_reg_A4 | Register A4 | msg_1F06 |
| F55CE | set_reg_A6 | Register A6 | msg_1F06 |
| F55ED | set_reg_A7 | Register A7 | msg_1F06 |
| F560C | set_reg_A8 | Register A8 | msg_1F03 |
| F562B | set_reg_AA | Register AA | msg_1F03 |
| F564A | set_reg_AB | Register AB | msg_1F03 |
| F5669 | set_reg_B0 | Register B0 | msg_1E80_gun_bias_adj |
| F5688 | set_reg_B1 | Register B1 | msg_1E81 |
| F56A7 | set_reg_B2 | Register B2 | msg_1E82 |
| F56C6 | set_reg_B3 | Register B3 | msg_1E83 |
| F56E5 | set_reg_B4_OL_WD | Register B4 | msg_1E84_OL_WD |
| F5704 | set_reg_B5_ZsensorOff | Register B5 | msg_1E85_ZsensorOff |
| F5723 | set_reg_B6_ZsensorGain | Register B6 | msg_1E85_ZsensorOff |
| F5742 | set_reg_B7_VideoOff | Register B7 | msg_1E86_VideoOff |
| F5761 | set_reg_B8_VideoGain | Register B8 | msg_1E86_VideoOff |
| F5780 | set_reg_BD_WdZsensor | Register BD | msg_3F_WdZsensor |
| F579F | set_reg_B9_Zsensor_A_D | Register B9 | msg_1E87_Zsensor_A_D |
| F57BE | set_reg_BA_Video_A_D | Register BA | msg_1E87_Zsensor_A_D |
| F57DD | set_reg_BB | Register BB | msg_1E8E |
| F57FC | set_reg_BC | Register BC | msg_1E8F |
| F581B | set_reg_C0_PRD_PHOTO | Register C0 | msg_70_PRD_PHOTO |
| F583A | set_reg_C1_VideoPrinter | Register C1, marked new only if the value changes | photo_status_check |
| F5865 | set_reg_D0_V_BLK | Register D0 | isr_FF_frame_end |
| F5881 | set_reg_D1 | Register D1 | msg_6E_lv_tables |
| F589D | set_reg_F3_PcdStatus | Register F3 | msg_73_PcdMode |
| F58B9 | set_reg_F2_PcdMode | Register F2 | msg_73_PcdMode |
| F58D5 | set_reg_F4_PcdWarning | Register F4 | msg_73_PcdMode |
| F58F1 | set_reg_F0_VsitfStatus | Register F0 | msg_74_VsitfStatus |
| F590D | set_reg_F1_VentLockMode | Register F1 | msg_74_VsitfStatus |
| F5929 | set_reg_C2_EsitfStatus | Register C2 | msg_75 |
| F5945 | set_reg_C3_EsitfExt | Register C3 | msg_75 |
| F5961 | set_reg_C4_EsitfCh | Register C4 | msg_75 |
| F597D | set_reg_C5_EsitfPort | Register C5 | msg_75 |
| F5999 | set_reg_C6_EsitfErr | Register C6 = 1: the external scan board refused (message 75EF) | msg_75 |
| F59B5 | set_reg_D4_BcxMode | Register D4 | msg_72_scan |
| F59D1 | set_reg_D5_BcxPosMode | Register D5 | msg_72_scan |
| F59ED | set_reg_D6_BcxCh | Register D6 | msg_72_scan |
| F5A09 | set_reg_D7_BcxSignal | Register D7 | msg_72_scan |
| F5A25 | set_reg_D8_BcxTime | Register D8 | msg_72_scan |
| F5A41 | set_reg_D3_BcxStatus | Register D3 | msg_72_scan |
| F5A5D | set_reg_D2_BcxLsp | Register D2 | msg_59_BcxLsp |
| F5A79 | set_reg_DA_BcxHorGain | Register DA | msg_72_scan |
| F5A95 | set_reg_DB_BcxVertGain | Register DB | msg_72_scan |
| F5AB1 | set_reg_DC_BcxHorOffset | Register DC | msg_72_scan |
| F5ACD | set_reg_DD_BcxVertOffset | Register DD | msg_72_scan |
| F5AE9 | set_reg_19_FilaMode | Register 19 | msg_77 |
| F5B05 | send_reg_19_answer | Bus answer 7700 or 7701: the filament mode, asked with 77FF | msg_77 |
| F5B28 | set_reg_E9_VT1 | Register E9 | msg_77 |
| F5B44 | set_reg_EA_VT3 | Register EA | msg_77 |
| F5B60 | set_reg_EB_ChamberPressure | Register EB | msg_77 |
| F5B7C | set_reg_EC_GunPressure | Register EC | msg_77 |
| F5B98 | set_reg_ED_SipMode | Register ED | msg_77 |
| F5BB4 | set_reg_EE_SipPowerMode | Register EE | msg_77 |
| F5BD0 | set_reg_EF_UHV_ProtectionMode | Register EF | msg_77 |
| F5BEC | set_reg_25_EmpMode | Register 25 | msg_77 |
| F5C08 | set_reg_FC_CRU_TSLD_HS_SHIC_StageTyp | Register FC | msg_78_CRU_TSLD_HS_SHIC_StageTyp |
| F5C24 | send_reg_78_answer | Bus answer 7800 to 7803: the stored mode, asked with 78FF | msg_78_CRU_TSLD_HS_SHIC_StageTyp |
| F5C66 | set_reg_C7_AGB | Register C7 | msg_1E10 |
| F5C82 | set_reg_C8_OLWD_AdjMode | Register C8 | msg_1E10 |
| F5C9E | set_reg_C9_AD_AdjMode | Register C9 | msg_1E10 |
| F5CBA | set_reg_CA_Zsensor_AdjMode | Register CA | msg_1E10 |
| F5CD6 | set_reg_CB_StigXWobbMode | Register CB | msg_1E10 |
| F5CF2 | set_reg_CC_StigYWobbMode | Register CC | msg_1E10 |
| F5D0E | set_lv_table_entry | One entry of the low vacuum table | msg_71C1_lv_table |
| F5D36 | mark_something_new | A register is new, for command 02 | answer_evac_request, bus_message, isr_FF_frame_end, msg_1E10 and 94 more |
| F5D47 | is_something_new | 1 = something is new | cdb_02_anything_new |
| F5D58 | clear_new_marks | Clears the marks after D0 | cdb_D0_read_all_registers |

## F5D9: Image part

| Address | Name | What it does | Called from |
|---|---|---|---|
| F5D98 | palette_init | Brightness table and mode of the video converter, ports 220 to 22B | main |
| F5E4D | average_lut_build | Never used. Builds the averaging table for n pictures | **unused** |
| F5FE3 | lut_identity | Averaging table: new picture = new value | init_image_board |
| F60B9 | char_ram_clear | Clears the character memory, bank 9D | init_image_board |
| F610C | lut_hold | Averaging table: always the old value. The picture stands still | init_image_board |
| F61F0 | test_ramp | Never used. Test ramp | **unused** |
| F6290 | set_memory_mode | 0 = running, 1 = frozen (port 218 bit 3) | average_lut_build, cdb_C2_scan_mode, cdb_D2_test_pattern, cdb_D3_fill_bank and 3 more |
| F62C0 | get_memory_mode | The same, read | average_lut_build, cdb_C2_scan_mode, cdb_E8_read_image |
| F62CF | cdb_D3_fill_bank | D3: fills half of a 256 KB block, the first 32 KB of each 64 KB. Leaves the memory frozen | scsi_dispatch |
| F6383 | cdb_D2_test_pattern | D2: test pattern | scsi_dispatch |
| F653C | put_char | One character, normal | cdb_C3_image_setting |
| F6585 | put_char_attr | One character with the present attribute | draw_pressure, msg_61_meter_bars |
| F65D9 | put_string | Text up to its zero byte | blank_accv, blank_last_field, blank_magnification, blank_photo_number and 17 more |
| F666C | put_chars | A given number of characters | draw_scale_bar, draw_scale_value |
| F66F9 | set_text_attribute | 0 normal, 1 inverse | blank_accv, blank_last_field, blank_magnification, blank_photo_number and 20 more |
| F670B | clear_text_area | Clears the text area of the PC, 24 lines of 36 | cdb_C3_image_setting |
| F6775 | frame_interrupt_on | V50 interrupt 7 on | freeze_pending_check |
| F678B | frame_interrupt_off | V50 interrupt 7 off | cdb_C3_image_setting |
| F67A1 | freeze_pending_check | Every 250 ms: starts the single freeze that waits | main |
| F67C6 | set_freeze_pending | 1 = freeze waits for the next check | cdb_C3_image_setting |
| F67D8 | select_bank | Port 100 | average_lut_build, cdb_D2_test_pattern, cdb_D3_fill_bank, cdb_E0_write_lut and 14 more |
| F67EB | out_21A | Kind of cursor | cdb_C3_image_setting, init_image_board |
| F67FE | out_21E | First horizontal cursor position | cdb_C3_image_setting, init_image_board |
| F6811 | out_21C | Second horizontal cursor position | cdb_C3_image_setting, init_image_board |
| F6824 | out_214 | First vertical cursor position | cdb_C3_image_setting, init_image_board |
| F6837 | out_212 | Second vertical cursor position | cdb_C3_image_setting, init_image_board |
| F684A | port218_bit0_on | Scan runs | cdb_C3_image_setting, init_image_board |
| F6862 | port218_bit0_off | Scan held, before a restart | cdb_C3_image_setting, init_image_board |
| F687A | port218_bit1_off | Display follows the scan | cdb_C3_image_setting, init_image_board |
| F6892 | port218_bit1_on | Display keeps the picture | cdb_C3_image_setting |
| F68AA | port218_bit3_on | Image memory frozen | cdb_E8_read_image, lut_hold, set_memory_mode |
| F68C2 | port218_bit3_off | Image memory running | average_lut_build, lut_identity, set_memory_mode |
| F68DA | set_scan_mode | Ports 216 and 218 for each mode | cdb_C2_scan_mode, init_image_board |
| F6A2F | out_210_low | Port 210 bits 0 to 3: image source | init_image_board |
| F6A50 | out_210_bit7 | Port 210 bit 7: 1 for signals 5 and 6 | init_image_board, msg_4F_image_signal |
| F6A75 | clear_banks | Fills banks with one value | cdb_C2_scan_mode, init_image_board |
| F6B21 | set_mains_60Hz | Stores the mains frequency choice for set_scan_mode | bus_message |
| F6B33 | is_mains_60Hz | 1 = 60 Hz | set_scan_mode |
| F6B42 | out_170_mag_code | Magnification code to NM11 | msg_8D_mag |

## F6B5: Arguments and queue room

| Address | Name | What it does | Called from |
|---|---|---|---|
| F6B55 | wait_queue_room | Waits until the send queue has room | cdb_C0_bus_send_4 |
| F6B78 | read_word_argument | Two bytes of a message as one word | cdb_C0_bus_send_2, cdb_C3_image_setting |
| F6BB3 | read_long_argument | Four bytes of a message as one long word | cdb_C0_bus_send_4 |
| F6C73 | copy_bytes_unused | Never used | **unused** |

## F6CB: Text under the picture

| Address | Name | What it does | Called from |
|---|---|---|---|
| F6CB3 | photo_text | 25 functions of the text under the picture | cdb_C2_scan_mode, cdb_C3_image_setting, init_image_board, main and 10 more |
| F6DFA | photo_text_draw | Function 0: draws all. Only one table of spot sizes | photo_text |
| F6E0A | photo_text_refresh | Function 1, every 50 ms: draws the values that have changed | photo_text |
| F6F39 | photo_text_clear_lines | Writes spaces over the four text lines, not inverse | photo_text |
| F6F9D | photo_text_set_inverse | Changes the text between normal and inverse, clears the lines and draws them again | photo_text |
| F7011 | photo_text_init | At power-on: empty values, all fields allowed, lines cleared | photo_text |
| F70F7 | photo_text_clear_values | Empties all values, does not draw | photo_text |
| F7154 | photo_text_draw_all |  | photo_text_draw, photo_text_init, photo_text_set_inverse, photo_text_show_label |
| F719B | draw_accv | Accelerating voltage from the table of 57 texts | photo_text_draw_all, photo_text_refresh, show_accv |
| F71D9 | blank_accv |  | show_accv |
| F7203 | show_accv | 1 = on, 0 = off | photo_text |
| F722C | set_accv |  | photo_text |
| F7250 | clear_accv |  | photo_text_clear_values, photo_text_init |
| F7270 | draw_magnification |  | photo_text_draw_all, photo_text_refresh, show_magnification |
| F72AF | blank_magnification |  | show_magnification |
| F72D9 | show_magnification |  | photo_text |
| F7302 | set_magnification |  | photo_text |
| F7326 | clear_magnification |  | photo_text_clear_values, photo_text_init |
| F7346 | draw_scale_value | For example 10um | photo_text_draw_all, photo_text_refresh, show_scale_value |
| F7391 | blank_scale_value |  | show_scale_value |
| F73BB | show_scale_value |  | photo_text |
| F73E4 | draw_scale_bar | One of 20 bar graphics of 8 characters | photo_text_draw_all, photo_text_refresh, show_scale_bar |
| F742E | blank_scale_bar |  | show_scale_bar |
| F7458 | show_scale_bar |  | photo_text |
| F7481 | draw_photo_number |  | photo_text_draw_all, photo_text_refresh, show_photo_number |
| F74B2 | blank_photo_number |  | show_photo_number |
| F74DC | show_photo_number |  | photo_text |
| F7505 | set_photo_number |  | photo_text |
| F7540 | clear_photo_number |  | photo_text_clear_values, photo_text_init |
| F756E | draw_last_field | The field at the right: second text, signal or automatic data | choose_last_field, photo_text_draw_all, show_last_field |
| F759D | blank_last_field |  | choose_last_field, photo_text_refresh, show_last_field |
| F75C7 | show_last_field |  | photo_text |
| F75F0 | choose_last_field | 0 title, 1 second text, 2 automatic data | photo_text |
| F7619 | draw_title |  | draw_last_field, photo_text_refresh |
| F764A | set_title |  | photo_text |
| F7685 | clear_title |  | photo_text_clear_values, photo_text_init |
| F76B3 | draw_second_text |  | draw_last_field, photo_text_refresh |
| F76E4 | set_second_text |  | photo_text |
| F771F | clear_second_text |  | photo_text_clear_values, photo_text_init |
| F774D | draw_auto_data | Working distance, spot size, signal or pressure | draw_last_field |
| F7765 | draw_wd | Working distance, rounded to mm | draw_auto_data, photo_text_refresh |
| F77FB | set_wd |  | photo_text |
| F781F | clear_wd |  | photo_text_clear_values, photo_text_init |
| F783F | draw_spot_size | Looks register CL up in 100 pairs of limits | draw_auto_data, photo_text_refresh |
| F78FA | set_cl_for_spot_size |  | photo_text |
| F791E | clear_spot_size |  | photo_text_clear_values, photo_text_init |
| F793E | draw_signal_or_pressure |  | choose_signal_or_pressure, draw_auto_data |
| F797F | blank_signal_or_pressure |  | choose_signal_or_pressure |
| F79A9 | choose_signal_or_pressure | By vacuum mode | photo_text |
| F79D8 | draw_signal_name |  | draw_signal_or_pressure, photo_text_refresh |
| F7A22 | set_signal |  | photo_text |
| F7A46 | set_gain_filter | Stored, not shown | photo_text |
| F7A58 | clear_signal |  | photo_text_clear_values, photo_text_init |
| F7A78 | draw_pressure | In Pa, never more than 999 | draw_signal_or_pressure, photo_text_refresh |
| F7B40 | set_pressure |  | photo_text |
| F7B64 | clear_pressure |  | photo_text_clear_values, photo_text_init |
| F7B84 | photo_text_show_label | Shows a stored text in place of the values | photo_text |
| F7C96 | photo_text_field_mask | Which fields are drawn | photo_text |

## F7D0: Exposure meter

| Address | Name | What it does | Called from |
|---|---|---|---|
| F7D00 | meter_show | Shows the exposure meter on lines 16 and 17 hex | cdb_C2_scan_mode, meter_select |
| F7D4A | meter_hide | Removes it and puts the old text back | cdb_C2_scan_mode, meter_select |
| F7D60 | is_meter_on | 1 while the exposure meter is on | bus_message, cdb_C2_scan_mode |
| F7D6F | meter_select | C2 02: exposure meter on or off | cdb_C2_scan_mode |
| F7DA6 | get_meter_choice | 1 = the PC wants the exposure meter | cdb_C2_scan_mode, cdb_CC_read_system |
| F7DB5 | set_meter_wanted | Stores the meter choice of the PC | cdb_C2_scan_mode |
| F7DC7 | get_meter_wanted_unused | Never called | **unused** |
| F7DD6 | msg_61_meter_bars | Two marks, -8 to +8 | bus_message |
| F7E9C | meter_save_text | Characters under the meter into memory | meter_show |
| F7EF3 | meter_restore_text | And back | meter_hide |

## F7F4 to F8B8: RS485 bus

| Address | Name | What it does | Called from |
|---|---|---|---|
| F7F4A | bus_queue | Into the send ring. Not 0 = no room | bus_send_2, bus_send_4, bus_send_8, cdb_C0_bus_send_n |
| F7FFD | bus_queue_room | Free bytes in the send ring | bus_queue |
| F8046 | isr_F9_bus_send | RS485 byte sent, or its time is over | interrupt |
| F83DA | isr_FE_bus_receive | RS485 byte received: token, messages, search for boards | interrupt |
| F88E8 | bus_send_8 | 8 bytes to the boards | bus_send_8_checked |
| F893D | bus_send_4 | 4 bytes to the boards | bus_send_4_checked |
| F897A | bus_send_2 | 2 bytes to the boards | bus_send_2_checked, send_reg_19_answer, send_reg_78_answer |
| F89AB | bus_init | Own address 20, interrupts on | main |
| F8A78 | bus_get_message | Takes one message out of the receive ring | bus_message |
| F8B89 | bus_is_empty | FF = no message waits | bus_get_message, bus_message |

## F8BA to F9EA: C library (names inferred)

| Address | Name | What it does | Called from |
|---|---|---|---|
| F8BAD | itoa | C library | draw_pressure, draw_spot_size, draw_wd |
| F8BE8 | strcpy | C library | clear_photo_number, clear_second_text, clear_title, draw_pressure and 6 more |
| F8C14 | lmul | C library, only for the averaging table | **unused**, average_lut_build |
| F8C5A | ldiv | C library, only for the averaging table | **unused**, average_lut_build |
| F8CA4 | lrem_unused | C library, never used | **unused** |
| F8CEF | uldiv_unused | C library, never used | **unused** |
| F8D15 | ulrem_unused | C library, never used | **unused** |
| F8E54 | udiv32 | C library, only used by the unused divide routines | **unused**, ldiv, lrem_unused, uldiv_unused, ulrem_unused |
| F8E88 | strlen | C library | draw_pressure, draw_spot_size, draw_wd, put_string |
| F8E9D | memset | C library | line_profile_clear |
| F8EBC | abort_message | C library: prints the message and stops | copy_initial_data, dos_exit, exit, null_check and 1 more |
| F8EC7 | start | Reset: stack, data, then main | dos_exit |
| F8FAB | set_c_vectors | C library: takes interrupt 0, divide error | start |
| F8FEA | divide_error | C library | abort_message |
| F900C | write_message | C library | fatal_error |
| F902D | c_lib_ret_1 |  | c_lib_unused_4, null_check |
| F9035 | c_lib_ret_2 |  | copy_initial_data |
| F9040 | c_lib_unused_halt | Never used. HLT | **unused** |
| F9046 | strncpy | C library | init_image_board |
| F907D | memcpy | C library | cdb_D2_test_pattern, msg_6B_line_profile, msg_EF_version |
| F90BF | c_lib_unused_2 | Never used | **unused** |
| F90FF | c_lib_unused_3 | Never used | **unused**, c_lib_unused_2 |
| F9118 | call_main | C library: heap, arguments, main | start |
| F9198 | exit | C library. main never returns | call_main, start |
| F91D0 | run_exit_list | C library | exit |
| F926A | c_lib_ret_3 |  | run_exit_list |
| F926E | heap_lock | C library | free, malloc_unused |
| F928E | heap_unlock | C library | free, malloc_unused |
| F92B8 | malloc_unused | C library, never used | **unused** |
| F9451 | free | C library, only from exit | malloc_unused, run_exit_list |
| F97C8 | sbrk_unused | C library | **unused**, malloc_unused |
| F9848 | flush_all | C library | run_exit_list |
| F98C8 | restore_vectors | C library | dos_exit, flush_all |
| F98F2 | atexit_unused | C library, never used | **unused** |
| F991F | run_atexit | C library | exit |
| F993E | copy_initial_data | C library: copies the start values of the data segment from ROM | start |
| F99E8 | set_arguments | C library | copy_initial_data |
| F9A35 | set_environment | C library | copy_initial_data |
| F9A88 | null_check | C library: warns when address 0 was written | stdio_init |
| F9B28 | parse_environment | C library | parse_environment, set_environment |
| F9C87 | fatal_error | C library | parse_environment, set_arguments |
| F9CD2 | stdio_init | C library | copy_initial_data |
| F9D9C | print_error | C library | null_check |
| F9DEB | find_message | C library | fatal_error, null_check |
| F9E0F | c_lib_write | C library | null_check |
| F9E37 | c_lib_putch | C library | null_check |
| F9E82 | c_lib_unused_4 | Never used | **unused** |
| F9EA6 | dos_exit | C library | c_lib_unused_2, c_lib_unused_3, divide_error, start |
