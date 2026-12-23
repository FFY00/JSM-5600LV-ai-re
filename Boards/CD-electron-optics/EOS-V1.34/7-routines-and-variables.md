# Routines and variables

Every routine and every variable in the program. The names are ours, and are the same in the [pseudo code](listings/EOS-CD-U17-V1.34.pseudo.c) and in [symbols.txt](listings/symbols.txt). Addresses are hexadecimal, sizes are decimal. *[F: the address in each row]*

The size runs to the next routine, so it includes small data tables.

## Routines

### Start and main loop

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 0166 | 20 | `reset` | Sets the stack to FF80, prepares the RAM, then starts the main program | 014C |
| 017A | 96 | `ram_init` | Clears the RAM, then copies the start values from ROM to F780 | 0160 |
| 01DA | 12 | `ram_copy` | Copies a block | 01C0 |
| 01E6 | 12 | `ram_clear` | Clears a block | 01CC |
| 082C | 6 | `ram_init_wanted` | Always answers yes, so the RAM is prepared at every start | 0812 |
| 40E0 | 598 | `main` | Main loop. Takes one message at a time and jumps through the command tables. While the V50 owns the outputs, only a few commands are allowed | 3F14 |
| 53D8 | 192 | `port_init` | Sets the directions and first levels of all ports | 50AC |
| 5498 | 3472 | `defaults_init` | Start-up. Writes start values to every board, waits for the bus, sets the lenses, then sends 772F | 5168 |

### Timers

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 0832 | 60 | `tmr0_init` | Starts timer chip TMR0, tick 201.8 µs | 0818 |
| 08F4 | 122 | `timer_a_start` | Starts or stops timer A: lens ramp. A new start always replaces the old one | 08DA |
| 096E | 106 | `tmr0a_isr` | Interrupt of timer A. Counts, then calls the stored routine | 0954 |
| 09D8 | 134 | `timer_b_start` | Timer B: image shift, AFC sweep, end of a 3D move. A new start replaces an endless series, but is ignored while a limited number of steps is running | 09BE |
| 0ADA | 108 | `tmr0b_isr` | The same for timer B | 0AC0 |
| 0B46 | 60 | `tmr1_init` | Starts TMR1, tick 25.1 ms | 0B2C |
| 0C08 | 120 | `timer_c_start` | Timer C: unblank. As timer A | 0BEE |
| 0C80 | 106 | `tmr1a_isr` | The same for timer C | 0C66 |
| 0D70 | 120 | `timer_d_start` | Timer D: working distance report. A new start replaces the old one | 0D56 |
| 0DE8 | 106 | `tmr1b_isr` | The same for timer D | 0DCE |
| 0E52 | 86 | `frt_init` | Starts FRT, tick 100 ms | 0E38 |
| 0EA8 | 136 | `timer_e_start` | Timer E: wobbler stop. As timer B | 0E8E |
| 0FAC | 106 | `frt_ocia_isr` | The same for timer E | 0F92 |

### RS485 bus and queues

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 1016 | 80 | `txq_free` | Free bytes in the send queue | 0FFC |
| 1066 | 52 | `rxq_empty` | Tells whether a message waits | 104C |
| 109A | 322 | `rxq_read` | Takes the next message | 1080 |
| 11DC | 70 | `send2` | Sends 2 bytes | 11C2 |
| 1222 | 158 | `serial_init_addr` | Sets 9600 baud, 8N1, and the own node 22 | 1208 |
| 12DE | 1054 | `serial_tx_isr` | Sends a byte, and measures silence on the bus | 12C4 |
| 16FC | 1282 | `serial_rx_isr` | Receives a byte. Handles log-in, token, messages and refusals | 16E2 |
| 1BFE | 88 | `send4` | Sends 4 bytes | 1BE2 |
| 1C56 | 240 | `send_raw` | Puts a message in the send queue. Returns 0 if stored, FF if there is no room, 80 if the receive queue is nearly full | 1C3A |
| 1D46 | 118 | `send8` | Sends 8 bytes | 1D2A |

### Writing to the boards

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 4390 | 506 | `io_write` | Writes one byte, or 12 bits in two bytes, to a board, then the update address. Not protected against timer interrupts, see [faults](4-firmware.md#firmware-faults) | 41B4 |
| 4C94 | 64 | `split_12bit` | Splits a 12-bit value into high and low byte | 4AB8 |

### Lenses and focus

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 1DBC | 204 | `cmd00_kv` | 00, 20: stores the kV code, blanks the beam, writes the new alignment and starts the ramp. Sends 6000 so that the HT board changes too | 1DA0 |
| 1E88 | 478 | `calc_ol_strength` | Chooses one of 13 zones from kV and focus, then calculates the objective strength | 1E7E |
| 3062 | 440 | `cmd08_cl1` | 08: CL1, then the contrast that belongs to it | 2FCC |
| 69B8 | 888 | `cmd09_ol` | 09, 29: objective coarse and fine, absolute or relative | 639A |
| 6D30 | 452 | `cmd48_lens_reset` | 48: starts the ACC ramp or the objective ramp, blanked | 6726 |
| 6EF4 | 278 | `ol_ramp_step` | One step of the objective ramp | 68CE |
| 700A | 244 | `acc_ramp_step` | One step of the ACC ramp, every 25.8 ms, 80 steps | 69E4 |
| 70FE | 116 | `cmd1e04_ol_zero` | 1E04: takes the present focus as 48.1 mm at 30 kV. Accepted for a coarse code of 1720 to 1844 | 6AD8 |
| 8D68 | 174 | `wd_calc_and_apply` | Working distance from the strength, then everything that depends on it: magnification, scan, AFC alignment, stigmators | 81D6 |
| 8E16 | 166 | `wd_calc` | Binary search in the working distance table. Sends 1F00 | 82A0 |
| 8EBC | 150 | `wd_lookup` | The same search, without a message. Used by 1F09 | 8346 |
| 8F52 | 124 | `wd_reports_delayed` | Sends 1F00, 6800, 8A and 8B, 0.75 s after the last focus change | new |
| 8FCE | 984 | `cmd1f09_set_wd` | 1F09: finds the focus for a distance. Tries three zones and takes the nearest result | 83DC |
| 95EC | 74 | `cmd3e_flag` | 3E: chooses the ramp for the next kV change | 8A06 |

### Focus coil: autofocus, dynamic focus, wobbler

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 2066 | 534 | `cmd1f03_afc_align_table` | 1F03 to 1F05: autofocus alignment table | 205C |
| 227C | 170 | `cmd11_afc_align_b` | 11: alignment, one axis | 2272 |
| 2326 | 170 | `cmd12_afc_align_a` | 12: alignment, other axis | 231C |
| 23D0 | 218 | `apply_afc_align` | Takes the alignment for kV and distance from the table and writes it | 23C6 |
| 24AA | 218 | `cmd10_afc` | 10, 30: autofocus coil | 24A0 |
| 2584 | 428 | `afc_sweep_step` | One step of 5 degrees every 14.3 ms: 2048 + 1024 × sine. The sweep repeats until 4D00, then ends at the next zero | 257A |
| 27A0 | 118 | `cmd4d_afc_sweep` | 4D: starts or stops the coil sweep | 2796 |
| 3DDA | 574 | `cmd0c_dfu_amount` | 0C, 2C: dynamic focus amount. Calculates the amplitude and the range | 3C0E |
| 4018 | 200 | `cmd4a_dfu` | 4A: dynamic focus on or off | 3E4C |
| 93A6 | 476 | `cmd49_wobbler` | 49: wobbler on or off. Off takes effect after 2 s | 87C0 |
| 9582 | 106 | `wobbler_stop` | Runs 2 s after 4900. Waits for ever if the send queue is full, see [faults](4-firmware.md#firmware-faults) | 899C |

### Gun alignment, stigmators, beam

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 2852 | 170 | `cmd05_shift_x` | 05, 25: gun shift X | 2834 |
| 28FC | 170 | `cmd07_shift_y` | 07, 27: gun shift Y | 28DE |
| 29A6 | 170 | `cmd04_tilt_x` | 04, 24: gun tilt X | 2988 |
| 2A50 | 170 | `cmd06_tilt_y` | 06, 26: gun tilt Y | 2A32 |
| 2B94 | 166 | `cmd47_blank` | 47: beam blanking | 2B76 |
| 2C3A | 60 | `unblank_after_ramp` | 3.0 s after a ramp starts: unblanks, unless 4701 or the lock is active | 2BF0 |
| 7EE4 | 1520 | `apply_stig_table` | Interpolates the stigmators for kV and distance, and keeps the difference that the user set by hand | 734C |
| 84D4 | 486 | `cmd1f06_stig_table` | 1F06 to 1F08: stigmator table | 795C |
| 86BA | 146 | `cmd58_stig_restore` | 58: drops the hand-set difference | 7B42 |
| 874C | 216 | `cmd0a_stig_x` | 0A, 2A: stigmator X | 7BD4 |
| 8824 | 216 | `cmd0b_stig_y` | 0B, 2B: stigmator Y | 7CAC |
| 9636 | 216 | `cmd77` | 7720 to 7722: blanking lock. 77D0, 77D1: EMP | 8A50 |

### Magnification, scan, image shift

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 470E | 126 | `cmd5a_ext_scan` | 5A: external scan | 4532 |
| 478C | 216 | `cmd4c_shift_move` | 4C: moves the image in one of eight directions | 45B0 |
| 4864 | 556 | `shift_step` | One step of 4C. The step size depends on the magnification | 4688 |
| 4A90 | 258 | `cmd0e_shift_b` | 0E, 2E: image shift | 48B4 |
| 4B92 | 258 | `cmd0f_shift_a` | 0F, 2F: image shift, other axis | 49B6 |
| 4CD4 | 102 | `cmd1e02_h_gain` | 1E02: H gain | 4AF8 |
| 4D3A | 102 | `cmd1e00_h_offset` | 1E00: H offset for a range | 4B5E |
| 6228 | 460 | `cmd59_auto_scan` | 5901, 5902: scan for the automatic functions | 5C1C |
| 63F4 | 56 | `cmd7204_auto_mode` | 7204: variant of 5901 | 5DD6 |
| 6476 | 746 | `apply_magnification` | Limits the magnification for the distance, then calculates range, magnification DAC and scan correction | 5E58 |
| 6760 | 414 | `cmd0d_magnification` | 0D, 2D: magnification code | 6142 |
| 68FE | 186 | `apply_scan_offsets` | Writes offset and gain of the present range to CF | 62E0 |
| 7172 | 534 | `cmd14_rotation` | 14: four values for the scan rotation option | 6B4C |
| 741C | 366 | `cmd4b_scan_mode` | 4B: scan mode, filter and speed | 6DF6 |
| 7612 | 420 | `cmd1e0a_h_size` | 1E0A: H size | 6F8C |
| 77B6 | 420 | `cmd1e08_h_pos` | 1E08: H position for a scan mode and range | 703C |
| 795A | 578 | `apply_raster` | Writes size and position of the present scan mode and range to CH | 70EC |
| 7B9C | 420 | `cmd1e0b_v_size` | 1E0B: V size | 71EC |
| 7D40 | 420 | `cmd1e09_v_pos` | 1E09: V position | 729C |
| 8C4E | 102 | `cmd1e03_v_gain` | 1E03: V gain | 80C8 |
| 8CB4 | 108 | `cmd1e01_v_offset` | 1E01: V offset | 812E |
| 989E | 298 | `cmd3d_rotated_shift` | 3D: moves the image at an angle. Stopping it holds the main loop for 0.4 s | 8CAC |
| 99C8 | 1348 | `rotated_shift_step` | One step of 3D, with the sine table. A step that would leave the range is not made at all, while 4C goes to the edge | 8DD6 |
| 9F0C | 40 | `rotated_shift_wait_over` | Ends the 0.4 s wait after a 3D move | 931A |
| 9F34 | 124 | `cmd0e01_shift_both` | 0E01: both axes | 9342 |

### Signal and video

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 2C76 | 132 | `cmd5c_invert` | 5C: invert | 2C2C |
| 2CFA | 166 | `cmd18_compo_brightness` | 18, 38: COMPO brightness | 2CB0 |
| 2DA0 | 166 | `cmd17_shadow_contrast` | 17, 37: shadow contrast | 2D56 |
| 2E46 | 540 | `cmd16_brightness` | 16, 36: brightness | 2DFC |
| 321A | 1962 | `contrast_follows_cl1` | Changes the contrast when CL1 changes, so that the image keeps its level | 3110 |
| 39C4 | 1046 | `cmd15_contrast` | 15, 35: contrast. Goes to a high voltage or to the video gain, depending on the signal | 38BA |
| 4DA0 | 320 | `cmd40_pmt_hv` | 40: PMT voltage to zero or back, when the HT board reports HT off or on | 4BC4 |
| 4EE0 | 1272 | `cmd4f_signal` | 4F: detector, with its own stored brightness and contrast | 4CA0 |
| 7388 | 148 | `cmd51_bei_select` | 51: segments and gain of the backscatter detector | 6D62 |
| 758A | 136 | `cmd50_shadow` | 50: shadow bit | 6F04 |

### Working together with the V50 and the PC

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 2B36 | 94 | `cmd5d_bus_owner` | 5D: gives the outputs to the V50, or takes them back | 2B18 |
| 4336 | 30 | `cmd_none_a` | Empty entry of the command table | 415A |
| 4354 | 30 | `cmd_none_b` | Empty entry | 4178 |
| 4372 | 30 | `cmd_none_c` | Empty entry | 4196 |
| 88FC | 84 | `sync_from_v50` | Messages 84 to 98: stores what the V50 has set | 7D84 |
| 8950 | 12 | `v50_84_tilt_x` | Stores gun tilt X | 7DD8 |
| 895C | 12 | `v50_85_shift_x` | Stores gun shift X | 7DE4 |
| 8968 | 12 | `v50_86_tilt_y` | Stores gun tilt Y | 7DF0 |
| 8974 | 12 | `v50_87_shift_y` | Stores gun shift Y | 7DFC |
| 8980 | 12 | `v50_88_cl1` | Stores CL1 | 7E08 |
| 898C | 56 | `v50_89_objective` | Stores the objective, then calculates everything that depends on it and writes it | 7E14 |
| 89C4 | 12 | `v50_8a_stig` | Stores stigmator X | 7E4C |
| 89D0 | 12 | `v50_8b_stig` | Stores stigmator Y | 7E58 |
| 89DC | 22 | `v50_8d_magnification` | Stores the magnification code, at most 87 | 7E64 |
| 89F2 | 10 | `v50_8e_image_shift` | Stores an image shift | 7E7A |
| 89FC | 10 | `v50_8f_image_shift` | Stores the other image shift | 7E84 |
| 8A06 | 38 | `v50_90_afc` | Stores the autofocus coil, then calculates as for 89 | 7E8E |
| 8A2C | 10 | `v50_91_afc_align` | Stores an alignment | 7EB4 |
| 8A36 | 10 | `v50_92_afc_align` | Stores the other alignment | 7EBE |
| 8A40 | 18 | `v50_95_contrast` | Passes the value to the contrast routine | 7EC8 |
| 8A52 | 18 | `v50_96_brightness` | Passes the value to the brightness routine | 7EDA |
| 8A64 | 10 | `v50_97_shadow_contrast` | Stores the shadow contrast | 7EEC |
| 8A6E | 10 | `v50_98_compo_brightness` | Stores the COMPO brightness | 7EF6 |
| 8A78 | 20 | `v50_other_ignored` | 8C, 93 and 94: nothing | 7F00 |
| 8A8C | 450 | `sync_during_start` | During start-up: stores settings from the PC, so that they are not lost | 7F14 |
| 8D20 | 72 | `cmd57_mains_frequency` | 57: stores 50 or 60 Hz | 819A |
| 970E | 400 | `cal_during_start` | During start-up: stores the calibration messages 1E00 to 1E03 and 1E08 to 1E0B | 8B1C |
| 9FB0 | 76 | `cmd79_chamber_scope` | 79: port 4 bit 0, for the chamber scope | new |

### Arithmetic library

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 01F2 | 142 | `mul16` | 16 × 16 bits | 01D8 |
| 0280 | 64 | `udiv16` | 16-bit division, unsigned | 0266 |
| 02C0 | 90 | `mul32` | 32-bit multiplication | 02A6 |
| 031A | 22 | `umod32` | Rest of a 32-bit division, unsigned | 0300 |
| 0330 | 46 | `sdiv32` | 32-bit division, signed | 0316 |
| 035E | 40 | `smod32` | Rest, signed | 0344 |
| 0386 | 66 | `make_positive32` | Used by the two above | 036C |
| 03C8 | 168 | `udiv32` | 32-bit division, unsigned | 03AE |
| 0470 | 256 | `float_mul` | Floating point multiplication | 0456 |
| 0570 | 232 | `float_div` | Floating point division | 0556 |
| 0658 | 14 | `float_unpack_a` | Takes a floating point number apart | 063E |
| 0666 | 268 | `float_unpack_b` | The same for the second number | 064C |
| 0772 | 92 | `float_to_long` | Floating point to 32-bit integer | 0758 |
| 07CE | 28 | `long_to_float` | Signed integer to floating point | 07B4 |
| 07EA | 66 | `ulong_to_float` | Unsigned integer to floating point | 07D0 |

### Never called

| Address | Bytes | Name | What it does | In V1.23 |
|---|---|---|---|---|
| 086E | 134 | `unused_timer_a_variant` | Starts timer A by the rule of timer B | 0854 |
| 0A5E | 124 | `unused_timer_b_restart` | Always restarts timer B | 0A44 |
| 0B82 | 134 | `unused_timer_c_variant` | Starts timer C by the rule of timer B | 0B68 |
| 0CEA | 134 | `unused_timer_d_variant` | The same for timer D | 0CD0 |
| 0F30 | 124 | `unused_timer_e_variant` | Always restarts timer E | 0F16 |
| 12C0 | 30 | `unused_empty` | Empty | 12A6 |
| 2730 | 112 | `unused_cmd13` | An old command 13, 33: a value from 0 to 7FF in F886, reply 93 | 2726 |
| 2816 | 60 | `unused_set_mode2` | Writes 2 or 0 to F7BD, which nothing reads | 27F8 |
| 2AFA | 60 | `unused_set_mode3` | Writes 3 or 0 to F7BD | 2ADC |
| 458A | 388 | `unused_bus_write12` | Another way to write a 12-bit value to a board | 43AE |
| 642C | 74 | `unused_signal3_with_cl1` | Chooses signal 3 and sets CL1 to B81, or goes back to signal 0 | 5E0E |

That is 159 routines and 40598 bytes. The program starts at 0100 with the start values of the RAM (102 bytes), and its tables follow at 9FFC.

## Variables

RAM is F780 to FF7F. The stack grows down from FF80. "Start" is the value after power-on, before any message.

| Address | Name | Content | Start | In V1.23 |
|---|---|---|---|---|
| F780 | `ol_coarse` | Objective lens, coarse. The present setting, not the value during a ramp | 097E | F780 |
| F782 | `ol_fine` | Objective lens, fine | 0800 | F782 |
| F784 | `cl1` | Condenser CL1, probe current | 0800 | F784 |
| F786 | `stig_x` | Stigmator, command 0A | 0800 | F786 |
| F788 | `stig_y` | Stigmator, command 0B | 0800 | F788 |
| F78A | `bri_sei` | Brightness, signal 00 | 0800 | F78A |
| F78C | `cont_sei` | Contrast, signal 00. Written to the PMT voltage | 0A00 | F78C |
| F78E | `cont_table` | Contrast that the CL1 table gives for the last CL1 value | 0A00 | F78E |
| F790 | `bri_ref` | Brightness, signal 01 (REF) | 0800 | F790 |
| F792 | `cont_ref` | Contrast, signal 01 (REF) | 0800 | F792 |
| F794 | `shadow_cont` | Shadow contrast, command 17 | 0800 | F794 |
| F796 | `bri_topo` | Brightness, signal 02 (TOPO) | 0800 | F796 |
| F798 | `cont_topo` | Contrast, signal 02 | 0800 | F798 |
| F79A | `bri_compo` | Brightness, signal 03 (COMPO) | 0800 | F79A |
| F79C | `cont_compo` | Contrast, signal 03 | 0800 | F79C |
| F79E | `bri_shadow` | Brightness, signal 04 (SHADOW) | 0800 | F79E |
| F7A0 | `cont_shadow` | Contrast, signal 04 | 0800 | F7A0 |
| F7A2 | `bri_option` | Brightness, signals 07, 09 to 0B, 10 and higher | 0800 | F7A2 |
| F7A4 | `cont_option` | Contrast, same signals. Written to the second detector voltage | 0800 | F7A4 |
| F7A6 | `cont_table2` | As F78E, for the second detector | 0800 | F7A6 |
| F7A8 | `compo_bri` | COMPO brightness, command 18 | 0800 | F7A8 |
| F7AA | `afc` | Autofocus coil | 0800 | F7AA |
| F7AC | `shift_b` | Image shift, command 0E | 0800 | F7AC |
| F7AE | `shift_a` | Image shift, command 0F | 0800 | F7AE |
| F7B0 | `mag_code` | Magnification code. High 3 bits: power of ten. Low 5 bits: entry in the step table | 09 | F7B0 |
| F7B1 | `gun_shift_x` | Gun shift X | 80 | F7B1 |
| F7B2 | `gun_shift_y` | Gun shift Y | 80 | F7B2 |
| F7B3 | `gun_tilt_x` | Gun tilt X | 80 | F7B3 |
| F7B4 | `gun_tilt_y` | Gun tilt Y | 80 | F7B4 |
| F7B5 | `afc_align_b` | Autofocus coil alignment, command 11 | 80 | F7B5 |
| F7B6 | `afc_align_a` | Autofocus coil alignment, command 12 | 80 | F7B6 |
| F7B7 | `ch_mode` | Copy of CH address 84. Bit 3 is set during automatic scan | 00 | F7B7 |
| F7B9 | `bei_latch` | Copy of DH address B0 | FF | F7B9 |
| F7BA | `scan_mode` | Scan mode, command 4B | 01 | F7BA |
| F7BB | `dfu_amount` | Dynamic focus amount, 0 to FF, command 0C | FF | F7BB |
| F7BC | `focus_aid` | What uses the focus coil: 1 dynamic focus, 2 wobbler, 4 AFC sweep, 8 sweep finished | 00 | F7BC |
| F7BD | `dead_mode` | Written only by two routines that nothing calls | 00 | F7BD |
| F7BE | `stig_table_x` | Stigmator X that the table gave last | 0800 | F7BE |
| F7C0 | `stig_table_y` | Stigmator Y that the table gave last | 0800 | F7C0 |
| F7C2 | `stig_edit` | Table entry being adjusted by 1F07, FF = none. While set, the table is not applied | FF | F7C2 |
| F7C3 | `afc_edit` | The same for the autofocus alignment table, 1F04 | FF | F7C3 |
| F7C4 | `ol_zero` | Objective zero, set by 1E04 | 0000 | F7C4 |
| F7C6 | `auto_variant` | Automatic scan variant, 7204 | 00 | F7C6 |
| F7C7 | `blanked` | 1 = blanked by command 4701 | 00 | F7C7 |
| F7C8 | `blank_lock` | 1 = blanking locked by 7720 or 7722 | 00 | F7C8 |
| F7C9 | `kv_variant` | kV change with ACC ramp (0) or objective ramp (1), command 3E | 00 | F7C9 |
| F7CA | `cont_factor` | Factor of the last contrast change with CL1, in percent | 64 | F7CA |
| F7CB | `cont_factor2` | The same for the second detector | 64 | F7CB |
| F7CC | `mains60` | 1 = 60 Hz, command 5701 | 00 | new |
| F7CE | `emp1_h_pos` | EMP1 raster, H position. EMP2 follows at F7D0 | 09 | new |
| F7D2 | `emp1_h_size` | EMP1 raster, H size. EMP2 at F7D4 | 09 | new |
| F7D6 | `emp1_v_pos` | EMP1 raster, V position. EMP2 at F7D8 | 09 | new |
| F7DA | `emp1_v_size` | EMP1 raster, V size. EMP2 at F7DC | 06 | new |
| F7DE | `emp_mode` | 1 = EMP mode, 77D1 | 00 | new |
| F7E0 | `bri_lvse` | Brightness, signal 0C (LVSE) | 0800 | new |
| F7E2 | `cont_lvse` | Contrast, signal 0C. Starts at 0, so LVSE is dark until contrast is sent | 0000 | new |
| F7E4 | `ht_reported_on` | 1 after 4004, 0 after 4002 | 00 | new |
| F7E6 | `ta_period` | Timer A (lens ramp): period, count (F7E8), repeats (F7EA), routine (F7EC) | 0 | F7CC |
| F7EE | `tb_period` | Timer B (image shift, AFC sweep, end of 3D move): period, count, repeats, routine to F7F4 | 0 | F7D4 |
| F7F6 | `tc_period` | Timer C (unblank): period, count, repeats, routine to F7FC | 0 | F7DC |
| F7FE | `td_period` | Timer D (working distance report): period, count, repeats, routine to F804 | 0 | F7E4 |
| F806 | `te_period` | Timer E (wobbler stop): period, count, repeats, routine to F80C | 0 | F7EC |
| F80E | `txq` | Send queue, 32 bytes. Each message is stored as length, then data | 0 | F7F4 |
| F82E | `bus_dir` | 1 = listening and counting silence, 0 = sending | 0 | F814 |
| F82F | `txq_readpos` | Send queue, read position | 0 | F815 |
| F830 | `bus_index` | Position in the message or address list being sent | 0 | F816 |
| F831 | `bus_index2` | Position after the message being sent. It replaces the read position only if nobody refuses the message | 0 | F817 |
| F832 | `txq_writepos` | Send queue, write position | 0 | F818 |
| F833 | `bus_step` | Step within the present bus state | 0 | F819 |
| F834 | `bus_nodes` | List of nodes found in a search. EOS uses it only if it is node 20, so never | 0 | F81A |
| F854 | `rx_len` | Length of the message being received, FF = none | set at start-up | F83A |
| F855 | `rxq` | Receive queue, 32 bytes | 0 | F83B |
| F875 | `rxq_writepos` | Receive queue, write position | 0 | F85B |
| F876 | `bus_echo` | Byte just sent, to compare with the echo | 0 | F85C |
| F877 | `bus_sum` | Checksum | 0 | F85D |
| F878 | `next_node` | Node that gets the token next | 0 | F85E |
| F879 | `own_node` | Own node, 22 | set at start-up | F85F |
| F87A | `bus_silence` | Counts silence on the bus | 0 | F860 |
| F87B | `bus_state` | State of the bus, see below | set at start-up | F861 |
| F87C | `rxq_readpos` | Receive queue, read position | 0 | F862 |
| F87D | `rxq_good` | Receive queue, end of the last good message | 0 | F863 |
| F87E | `token_tries` | Attempts to pass the token | 0 | F864 |
| F87F | `rxq_free` | Free bytes in the receive queue | set at start-up | F865 |
| F880 | `rx_left` | Bytes still to come | 0 | F866 |
| F881 | `rxq_full` | 1 = no room, the message is refused with F9 | 0 | F867 |
| F882 | `ol_strength` | Objective strength, 4-byte floating point | set at start-up | F868 |
| F888 | `sweep_phase` | AFC sweep, angle in degrees | 0 | F86E |
| F88A | `shift_dir` | Image shift: direction and fast bit | 0 | F870 |
| F88C | `kv` | kV code | 0 | F872 |
| F88D | `dh_latch` | Copy of DH address A0 | 0 | F873 |
| F88E | `signal` | Signal, command 4F | 0 | F874 |
| F88F | `ramp_step` | Step of the lens ramp, 0 to 80 (decimal) | 0 | F875 |
| F890 | `h_pos` | H position for 6 scan modes and 4 ranges | set at start-up | F876 |
| F8C0 | `h_size` | H size, same layout | set at start-up | F8A6 |
| F8F0 | `v_pos` | V position, same layout | set at start-up | F8D6 |
| F920 | `v_size` | V size, same layout | set at start-up | F906 |
| F950 | `stig_table` | Stigmator table: 8 kV zones, 7 distances, X and Y | set at start-up | F936 |
| FA30 | `afc_table` | Autofocus alignment table: 3 kV zones, 3 distances, 2 bytes | set at start-up | FA16 |
| FA42 | `h_offset` | H offset for 4 ranges | set at start-up | FA28 |
| FA46 | `h_gain` | H gain for 4 ranges | set at start-up | FA2C |
| FA4A | `v_offset` | V offset for 4 ranges | set at start-up | FA30 |
| FA4E | `v_gain` | V gain for 4 ranges | set at start-up | FA34 |
| FA52 | `scan_mode_saved` | Scan mode before 5901, for 5902 | 0 | FA38 |
| FA54 | `shift_angle` | Angle of the 3D command | 0 | FA3A |
| FA56 | `range` | Scan range now on CF address 50 | 0 | FA3C |
| FA58 | `wd` | Working distance, 0.1 mm | set at start-up | FA3E |
| FA5A | `shift_wait` | 1 while the end of a 3D move is awaited | 0 | FA40 |

## States of the bus

`bus_state` holds one of these. *[F: receive 16FC, send 12DE]*

| Value | Meaning |
|---|---|
| F0 | A message was sent. EOS waits to hear whether a node refuses it. If not, it moves on to the next message |
| F1 | Sending a message |
| F2 | A message was accepted. If the same message is sent again at once, it is skipped |
| F3 | The token was passed, or nothing is going on. EOS waits. After ten waits in a row without any activity it asks for a new log-in |
| F4 | Receiving a message |
| F5 | Log-in, search: EOS answers with its own address |
| F9 | Refusing a message |
| FA | The ring is lost. EOS waits for a new log-in |
| FC | Passing the token |
| FD | Log-in, order: EOS answers with its own address |
| FB, FE | Searching for nodes, and starting the ring. Only node 20 does this, so EOS never does |

EOS contains the complete program of a bus master. It would run it if its own address were 20. All boards share this code (I). *[F: 1604]*
