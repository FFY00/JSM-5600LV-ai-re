# Program reference

Every routine, variable group, table, text and timer of JV4.01. For repairing or changing the program. To use the stage you do not need this page.

Addresses are proven by reading the program unless a mark says otherwise. Names are ours. The full lists are in [names.txt](listings/names.txt).

- **11,797 instructions in 179 routines.** Every byte from 3000 to AF57 is code or a named constant, except two words that nothing uses (A667, AF54). The rest up to FFEF is empty (FF).
- **20 routines are never called.** They come from other versions of the same product.

## Start and main loop

1. **Start (3000 `reset`, 9D55 `main`):** set the hardware, IC5 and the constants, find the axes, clear the display, 2000 × `delay`.
2. **Endless loop:** read a key or a byte, carry it out, read the counters, update speed and switches for running axes, read the magnification code, show the position.
3. **A move is its own loop** inside `move_axes` (7514). It has its own switch watch and its own short list of letters.
4. **A question for a number is a third loop** (414E). **It watches nothing.**

There is no timer interrupt. Every pause is a counting loop, and all times depend on the processor clock.

## Routines

### Commands

| Address | Routine | Command |
|---|---|---|
| 46C1, 4775, 487C, 4992, 4A0E | `cmd_query_xy` … `cmd_i_query_r` | `?` `a` `h` `b` `i` |
| 4A8A, 4B1B, 4B86 | `cmd_H_status_xy`, `cmd_c_status_z`, `cmd_j_status_r` | `H` `c` `j` |
| 4BC1 | `cmd_C_stage_type` | `C` |
| 9654 | `cmd_M_magnification` | `M` |
| 4BFE | `goto_dispatch` | `G` `g` `k`. Repeats if a move was stopped by one of them |
| 4C53, 4E34, 5158 | `cmd_G_goto_xy`, `cmd_g_goto_xyz`, `cmd_k_goto_xyr` | Read, check, backlash step, move |
| 5456, 55B0, 5698 | `cmd_O_set_xy`, `cmd_e_set_z`, `cmd_m_set_r` | `O` `e` `m` |
| 5780, 57FD, 58C4 | `cmd_L_…`, `cmd_w_…`, `cmd_v_…` | `L` `w` `v` |
| 59AD, 5A22, 5A97, 5B4E | `cmd_x_backlash` … `cmd_r_backlash` | `x` `y` `z` `r` |
| 994B, 99C4, 9A3D, 9AB6, 9B2F | `cmd_X_jog` … `cmd_W_vector` | `X` `Y` `Z` `R` `W` |
| 96F4, 979A, 9840, 98E6 | `run_x` … `run_r` | Check the switch, set direction, start the axis |
| 6DC7, 6E34, 6E71 | `cmd_P_xy_range`, `cmd_d_z_range`, `cmd_l_r_range` | `P` `d` `l` |
| 6635, 6645 | `cmd_n`, `cmd_o` | Third axis is R / Z |
| 967F | `stop_all` | `A`: all speeds 0 |
| 9D29 | `cmd_T_reset_all` | `T` |
| 6655 | `cmd_F_menu` | `F`, then the digit |
| 5C6C, 5D12, 5F5C, 5FBA, 6026, 6178, 5D94, 6228 | `menu1_axes` … `menu8_baud` | `F1` `F2` `F3` `F4` `F5` `F6` `F7` `F8` |
| 5C05 | `menu_read_value` | Number for a menu, with a maximum |

### Movement

| Address | Routine | Use |
|---|---|---|
| 7514 | `move_axes` | All moves. Input 1 = fast only, 2 = fast then fine, 3 = fine only |
| 6B60 | `read_encoders` | Reads the 12-bit counters and counts whole turns |
| 6EE2 | `counts_to_position` | Counts to mm, plus the offset |
| 6CD9 | `xy_speed_range` | Range bits in 0E0E |
| 6C33, 6C66 | `drive_enable`, `encoder_clear` | Bit 4 and bit 7 of 0E0E |
| 94DE, 91EB | `read_magnification`, `automag_speed` | Speed from the magnification |
| 8EF4, 95D1 | `load_automag_table`, `magnification_to_text` | |
| 73DF | `load_tolerance_texts` | Chooses the set of tolerances |

### Position memory and start

| Address | Routine | Use |
|---|---|---|
| 67A2 | `init_variables` | Clears flags, sets masks and 0E0E |
| 8837 | `init_constants` | Converts the constant texts to numbers |
| 64C2 | `defaults` | Standard settings, at every start, `F9` and `T` |
| 62DC | `defaults_full` | Also constants, exchange position and offsets 0. Only when key 9 is held at power-on |
| 87E7 | `restore_position` | Position from the last counts |
| 9CA0 | `check_offsets` | Sets an offset to 0 if it is above 1,000,000 |
| 6773 | `check_byte_range` | Sets a setting to its standard if it is above 255 |

### Input and output

| Address | Routine | Use |
|---|---|---|
| 3076 | `firq_serial_receive` | Byte into the ring at 1928, 2048 bytes. No check for full |
| 6752 | `serial_init` | Port at 0200, control value 10 hex + baud number |
| 3FC1, 4674 | `serial_send_byte`, `serial_send_text` | Wait until the port is free, then send |
| 3FFE | `get_key_or_serial` | One key or byte. Keypad first |
| 414E, 418D | `wait_key`, `wait_key_at` | Waits for ever |
| 419E, 436F | `read_number_text`, `read_text_quiet` | Up to 7 characters until CR or comma |
| 42A3, 42FD | `read_integer`, `read_float` | |
| 3988 | `keypad_read_row` | Row to 0800, columns from 0A00 |
| 39FB, 3A1B, 3A3B | `lcd_command`, `lcd_data`, `lcd_init` | |
| 3AB2–3CCC, 6CCE, A43A | `lcd_…` | Cursor, clear, texts, running menu line |
| 3E67, 3E8D, 3EFD, 70FB, 733A | `lcd_show_float` … `show_position_all` | Numbers and position on the display |

### Calculation and texts

| Address | Routine | Use |
|---|---|---|
| 3115–3165, 317B | `f_add` `f_sub` `f_mul` `f_div` `f_neg` `f_compare` | Decimal numbers |
| 318E–31E8 | `f_from_text` … `f_to_int` | Conversion |
| 31FC–377E, 3929–3947 | `…_core`, helpers | The inside of the above |
| A45B–A5C7 | `int_mul` … `uint_div` | Whole numbers |
| 3F89, 4425, 4453, 4699, 46AD | `text_copy` … `text_ten_1_decimal` | |
| 396B | `delay` | Counting loop |
| 3100 | `save_temporaries` | Part of the compiler's library |
| 6B56, 6CC9 | `irq_empty`, `empty_routine` | Do nothing |

## Code that is never called

| Address | What it would do |
|---|---|
| 5E2A | **Menu for software limits** of X, Y, Z |
| 6092 | **Auto-centre:** run to the switches at −99, set that point to 0, go to 40, 20 mm |
| 8CEF | **Go to the exchange position,** with a "STAGELOCK" input on bit 7 of 0E00 |
| 619F | Switch the magnification-dependent speed on and off |
| 8F38 | Older calculation of that speed |
| 4BD3 | Fine XY move only |
| 4539 | Change a number with `<` and `>` |
| 39A7, 3A70 | Read an analogue value through the keypad port |
| 3D6F, 3F40, 4414, 4646, 7345 | Running text, text comparison, reading and sending variants |
| 30C8, 6713, 344D | Random numbers, square root |
| 6C26, 96B0, A436 | Remains |

Two routines are called without use: 96B5 fills a table that nothing reads, and the version menu says "0.0".

**So this stage has no software limits, no homing and no lock in use, although the product line had them.** They cannot be reached with any command.

## Stage types the program knows

| Variable | Values |
|---|---|
| 11E2 `axes_type` | 1 XY, 2 XYZ, 3 XYR. **4 and above: with tilt, never set by this program** |
| 1130 `third_axis_type` | 0 none, 1 Z, 2 R, 3 Z and R |
| 110E `extra_board_fitted` | A third board with two more axes: DAC 0E09 and 0E18, switches 0E10, control 0E1E. **Never set** |
| 11E0 `stage_model_number` | Special models 7, 8, 10. **Read, but never written.** 0 or anything else = normal |
| 2DAA `stage_lock_fitted` | Never set |

What a value in 11E0 would change *[F: 67A2, 7514, 73DF; E: `model_number`]*:

| Value | Effect |
|---|---|
| 7 | Smaller tolerances, other range bits in 0E1E, **drives switched off after each move** |
| 8 | Slow drive in pulses. Moves ended 0.002 mm short and the status stayed `M` in the emulator |
| 10 | `O` accepts −999 instead of −99, wider numbers |

**A leftover or damaged value at 11E0 in IC5 would switch these on.** `T` does not clear it. *[F]* This is the only setting that a restart does not repair. Reading IC5 would show it.

## Variables

All are in IC5 (1000–2FFF) and survive power-off. Decimal numbers use 4 bytes.

| Address | Contents |
|---|---|
| 1100–1130 | Last command, stop flag, copies of 0E0E, directions, switch masks, found axes |
| 1180, 2E77 | Range of X and Y (0–3), percentage of Z and R |
| 1181 | 1 while the magnification code is valid: the speed follows it |
| 11A0–11A4 | Direction of each axis reversed. `defaults` sets X, Y and Z to 1 and R to 0. `defaults_full` sets R to 1 too, until the next start or `F9` |
| 11B0–11C0 | Counter turns, present and earlier count of each axis |
| 11D4, 11D6 | Write and read place in the receive ring |
| 11E6–1202 | Speeds and slopes from `F2` and `F7` |
| 1830, 121C, 12E0 | Backlash XY, Z, R |
| 125C, 126C, 127C | **Position X, Y, Z or R** |
| 12C8, 12CC, 12D8 | mm for one count |
| 17BC, 17C0, 17C4 | Target of the present step |
| 17DC, 17E0, 17E4 | Final target |
| **183C, 1840, 1844** | **Offsets. Position = counts × scale + offset** |
| 1928–2127 | Receive ring |
| 2E01, 2E03, 2E05 | Speed of a running axis, −200 to 200 |
| 2E07 | Magnification |
| 1914–1924, 2CDE–2D0A | Exchange position and software limits, unused |

**After power-on the counters start at 0.** The program adds the last known counts to the offset, so the position goes on. *[F: 87E7]* About 90 further variables are written and never read. They are named `never_read_…`.

## Tables and constants

| Address | Contents |
|---|---|
| A686 | Keys: `< > . -`, `1 2 3 4`, `5 6 7 8`, `9 0 ~ CR`, `r z t`, `q y s` |
| A6D6, A6F6 | Switch bits to digit, XY and Z |
| A900 | 15 baud rates |
| AA17 | Range bits: 60, 40, 20, 00 for range 0 to 3 |
| AA4C, AA66 | Percent for `d` (75, 175, 250) and `l` (29, 23, 68) |
| AAA5 | **Tolerances:** 0.0002, 0.1, 0.0003, **0.01 mm** for range 0 to 3. A move ends when it is within 0.01 mm in the fast part, then 0.0003 mm in the fine part |
| AAFF | The same for R: 1.0, 1.0, 0.04, 1.0° |
| AAC7, AAE6, AB1C | Tolerances of the special models |
| AB66–ABA0 | Limits for numbers: −999 to 999 for X and Y, −99 to 999 for Z, 0 to 999 for R |
| ACC7 / AD15 | Speed by magnification, see below |
| AD35 | 32 magnification steps, 18 to 170 |
| AD90 | Cosine 0 to 90° in percent, for `W` |
| AE84 / AEEA | 51 command letters and their addresses |

| Magnification | 100 | 170 | 300 | 550 | 1000 | 1700 | 3000 | 5500 | 10,000 | 17,000 | 30,000 | above |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **mm/s at 100 %** | 2 | 1 | 0.6 | 0.36 | 0.28 | 0.22 | 0.166 | 0.13 | 0.09 | 0.06 | 0.03 | 0.02 |

Values between two steps are interpolated. *[F: 91EB]* The unit is [inferred, with support from Deben](2-operation.md#expected-speeds).

**A harmless fault:** three constants for "×2000" (AD2D, AD31, AF50) are in another number format than the rest of the program uses. They never match, so a special case for this magnification never runs.

## Texts for the display

The program drives a display with 2 × 20 characters and 24 keys. **None is fitted here.** They belong to [Deben's Sprite](../../../Research/motor-stage.md#motors-encoders-and-limits), whose brochure shows the same texts and number of keys. The commands do the same through the serial port. *[E: `keypad`]*

| Shown | When |
|---|---|
| Position X, Y, Z on line 2; with a valid code also magnification, speed in mm/s, speed value and range on line 1 | Always |
| `GoTo(1)  X(2)  Y(3)`, `GoTo  X    Y` , `Enter new XY`, `Enter new :` | `G`, `g`, `k`, `O`, `e`, `m` |
| `X speed :` … `R speed :`, `Speed :`, `Angle :` | `X` `Y` `Z` `R` `W` |
| `*  SPEED RANGE  1..3`, `ZSPEED…`, `RSPEED…` | `P` `d` `l` |
| `CAL` and `Power<0> Axes<1> XYSpeed<2> XYBklsh<3> ZBklsh<4> RBklsh<5> ZSpeed<7>`, running | `F` |
| `Set drive axes` / `XY<1> XYZ<2> XYR<3>` | `F1` |
| `XY Speed`, `Speed max`, `Ramp-up`, `Speed min`, `Ramp down` | `F2` |
| `XY backlash :`, `Z backlash :`, `R backlash :`, `New value ?` | `F3` `F4` `F5` |
| `STAGE CONTROL` / `Version 0.0` | `F6` |
| `Z drive speed`, `R drive speed`, `… speed max`, `… ramp-up` | `F7` |
| `Baud rate :`, `New value :`, `Invalid baud rate` | `F8` |
| `Limit Min`, `Limit Max`, `AUTO-CENTRE`, `Press ENTER to start`, `AUTOMAGSPEED`, `Move to sample`, `EXCHANGE position ?`, `STAGELOCK ON` | Never, unused code |

## Timers

| Where | Length in `delay` steps | Purpose |
|---|---|---|
| 396B | 1 | Counting loop, 46 cycles *[C]* |
| 39A7 | 2 | Keypad port |
| 3A3B–3BED | 10 | Display |
| 6C66, A42E | 100 | Counter reset pulse, main loop |
| 4146, 416F | 500, 600 | Key repeat |
| 3C5B | 1000 | Display clear |
| 9D9B | 2000 | After power-on |
| 6228 | 30000 | "Invalid baud rate" stays visible, 0.7 s at 2 MHz, 1.4 s at 1 MHz |

Speed ramps count **loops**, not time: +10 per loop at the start of a move, +2 for a speed command in the fastest range. A slower clock therefore makes softer starts, and coarser [fine positioning](3-troubleshooting.md#z-moves-to-and-fro-around-the-target).
