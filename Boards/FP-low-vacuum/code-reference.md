# Code reference for LV V1.04 and V1.07

Every routine, variable, timer and interrupt of both programs. What the board does with them is in the pages of [V1.04](LV-V1.04/README.md) and [V1.07](LV-V1.07/README.md). Everything here was read in the code *[F]* unless marked. The names are JEOL's meaning as understood here, not JEOL's names.

**Nothing in either program is unexplained.** What is not in the tables below is data, unused library entry points or empty chip (FF).

## Interrupts

| Source | V1.04 | V1.07 | Used |
|---|---|---|---|
| Reset | 0112 | 0114 | Yes |
| IRQ0, motor cut-off | 213E | 1E6C | Yes |
| TMR0 compare A | 039A | 039C | Yes |
| TMR0 compare B | 0506 | 0508 | Never enabled |
| TMR1 compare A, B | 06AC, 0814 | 06AE, 0816 | Yes |
| FRT compare A, B | 09D8, 0B44 | 09DA, 0B46 | Never enabled |
| Serial port 0: error and receive | 1294 | 1296 | Yes |
| Serial port 0: send | 0E76 | 0E78 | Yes |
| A/D ready | 1E28 | 1B5A | Yes |

All other vectors are FFFF, NMI too. **There is no handler for a crash and no watchdog.**

## Timers

| Timer | Rate | Runs |
|---|---|---|
| TMR0 compare A | 26.7 ms | `tick_5s`, every 200 events = 5.33 s |
| TMR1 compare A | 1.67 ms | `pressure_tick` every 12 events (20 ms). At power-on `needle_search_tick` |
| TMR1 compare B | 1.67 ms | `set_wait_done`: waits at power-on, between table entries and in the learning run |
| Serial port 0 | 1.04 ms per byte | The bus driver sends empty bytes with its line driver off, to measure time |

## Routines

| Name | V1.04 | V1.07 | What it does |
|---|---|---|---|
| `reset` | 0112 | 0114 | Entry after reset: stack, clear RAM, main |
| `clear_ram_copy_data` | 0126 | 0128 | C start-up: clears F780 to F8CA (V1.04: to F8C0) |
| `copy_block` | 0186 | 0188 | C start-up: copies bytes. Nothing to copy in this program |
| `clear_block` | 0192 | 0194 | C start-up: clears RAM |
| `modulo` | 01a4 | 01a6 | C library, 16 bit |
| `divide_signed` | 01b0 | 01b2 | C library |
| `divide` | 0218 | 021a | C library, 16 bit. More entry points in front of it are unused |
| `init_hook` | 0258 | 025a | C start-up: always returns 1 |
| `tmr0_setup` | 025e | 0260 | Writes the TMR0 registers |
| `tmr0_every` | 029a | 029c | Call a routine every n compare events, m times or for ever. 0 stops. Refused while a counted run is going on |
| `tmr0a_restart` | 0320 | 0322 | Unused. As tmr0_every, but restarts a running timer |
| `tmr0_irq` | 039a | 039c | TMR0 compare A: runs the 5.3 s tick |
| `tmr0b_every` | 0404 | 0406 | Unused. TMR0 compare B |
| `tmr0b_restart` | 048a | 048c | Unused |
| `tmr0b_irq` | 0506 | 0508 | TMR0 compare B. Never enabled |
| `tmr1_setup` | 0572 | 0574 | Writes the TMR1 registers |
| `tmr1a_every` | 05ae | 05b0 | As tmr0_every, on TMR1 compare A: gauge, needle search |
| `tmr1a_restart` | 0634 | 0636 | Unused |
| `tmr1a_irq` | 06ac | 06ae | TMR1 compare A |
| `tmr1b_every` | 0716 | 0718 | The same on compare B: delays |
| `tmr1b_restart` | 079c | 079e | Unused |
| `tmr1b_irq` | 0814 | 0816 | TMR1 compare B |
| `frt_setup` | 087e | 0880 | Unused. Free running timer |
| `frt_a_every` | 08d4 | 08d6 | Unused |
| `frt_a_restart` | 095c | 095e | Unused |
| `frt_a_irq` | 09d8 | 09da | FRT compare A. Never enabled |
| `frt_b_every` | 0a42 | 0a44 | Unused |
| `frt_b_restart` | 0aca | 0acc | Unused |
| `frt_b_irq` | 0b44 | 0b46 | FRT compare B. Never enabled |
| `bus_tx_free` | 0bae | 0bb0 | Free bytes in the send queue |
| `bus_rx_empty` | 0bfe | 0c00 | FF = no message waiting |
| `bus_rx_get` | 0c32 | 0c34 | Takes the next message, up to 8 bytes. All zero if there is none |
| `send_word` | 0d74 | 0d76 | Queue a 2-byte message |
| `bus_setup` | 0dba | 0dbc | Serial port 0, queues, own address |
| `empty_routine` | 0e58 | 0e5a | Unused. Does nothing |
| `bus_tx_irq` | 0e76 | 0e78 | Sends bytes, counts byte times, driver states |
| `bus_rx_irq` | 1294 | 1296 | Receives bytes, checks, answers its turn |
| `send_word_param` | 1794 | 1798 | Queue a word and a 16-bit value |
| `send_6bytes` | 17ec | 17f0 | Unused |
| `send_word_byte` | 1854 | 1858 | Queue a word and one byte |
| `send_5bytes` | 18a2 | 18a6 | Queue a table entry (71C1) |
| `bus_tx_put` | 1902 | 1906 | Puts a message in the queue. 0 = done, FF = queue full, 80 = **receive** queue nearly full. Only table_dump looks at the answer |
| `send_8bytes` | 19f2 | 19f6 | Queue the version answer |
| `main` | 1a68 | 1a6c | Set-up, then for ever: one message, time limit, learning run, control step |
| `adc_irq` | 1e28 | 1b5a | Stores the four A/D values |
| `tick_5s` | 1e68 | 1b9a | Every 5.3 s: control step due, count for the time limit |
| `set_wait_done` | 1eb8 | 1bea | End of a delay |
| `start_up_needle_search` | 1ee0 | 1c0e | Power-on: connects the motor, looks for the needle (V1.07: ends at once), sets defaults |
| `port_timer_setup` | 20b6 | 1de4 | Ports, timers, A/D |
| `limit_irq` | 213e | 1e6c | Motor cut-off: reconnect or report 7109 |
| `begin_regulation` | 21a4 | 1ed2 | First jump of a search. Target 1 Pa: close VV2 |
| `write_dac_a` | 23d8 | 2112 | Needle position to the DAC, reports 7186 |
| `write_dac_b` | 244a | 2184 | Offset to the DAC, always 80 |
| `control_step` | 24a6 | 21e0 | One control step, [rules](#one-control-step) |
| `fine_step` | 26b8 | 2426 | Pressure steady and close to the goal: 1 position |
| `coarse_step` | 282c | 259a | Everything else: steady but far off, or changing fast. 1 to 6 positions |
| `find_gauge_code_for_pressure` | 2d3e | 2aac | Unused. Searches the gauge table backwards |
| `manual_position` | 2d8a | 2af8 | 7106 and 7116 |
| `pressure_tick` | 2e6a | 2bee | Averages the gauge, reports the pressure |
| `needle_search_tick` | 2f06 | 2cb2 | Power-on search: one position further until the amplifier balances |
| `fast_pressure_watch` | — | 2d38 | Unused, only in V1.07 |
| `average_16` | 2f90 | 2db6 | Mean of the last 16 gauge readings |
| `look_up_learned_position` | 3046 | 2e6c | Position for a target from the learned table, 0 = none |
| `store_learned_position` | 31ca | 2ff0 | Saves gauge code and position after settling |
| `set_orifice` | 32f4 | 3138 | 7102 |
| `evac_vv2_status` | 33d0 | 3216 | 7104 from EVAC |
| `table_write_or_interpolate` | 342a | 3270 | 7140. With FF: fills gaps between learned points, and sets the manual limit (V1.07) |
| `table_dump` | 34ee | 3352 | 7141. Throws away every message that arrives meanwhile |
| `timeout_on_off` | 3632 | 3496 | 7143 |
| `learn_on_off` | 3686 | 34ea | 7142 |
| `release_valve_lock` | 376a | 35ce | 7103 |
| `search_start` | 3836 | 369a | 7101 |
| `learn_step` | 38ae | 3724 | Learning run: next target when settled |
| `auto_on_off` | 3a5a | 38d0 | 7100 |
| `handle_message` | — | 3954 | Decides by the first bytes of a message. V1.04 has this inside `main` |
| `on_evac_or_ht_ready` | — | 3bba | 6303, 6304. V1.04: inside `main` |
| `on_vent` | — | 3c9c | 6305, 4304. V1.04: inside `main` |
| `vent_messages_43xx` | — | 3d66 | 4310, 4311, 4322, 4324 |

**Handlers of the 71xx messages:** V1.07 jumps through a table at 3A6C to 3A90 (7100), 3A9E (7101), 3AB6 (7102), 3AC2 (7103), 3ACA (7104), 3AD6 (7105), 3AFC (7106), 3B1E (7116), 3B40 (7140), 3B5A (7141), 3B64 (7142), 3B6E (7143).

## Variables

| Name | V1.04 | V1.07 | Meaning |
|---|---|---|---|
| `reversals` | F780 | F780 | Direction changes in the running search |
| `last_direction` | F781 | F781 | 1 opened, FF closed, 0 none |
| `avg_buffer` | F782 | F782 | 16 gauge readings, newest first |
| `manual_limit_800` | — | F792 | Highest manual position with the 800 um orifice |
| `tmr0a_period` | F792 | F794 | Compare events per call |
| `tmr0a_count` | F794 | F796 | Events since the last call |
| `tmr0a_repeats` | F796 | F798 | Calls left, FF = for ever |
| `tmr0a_call` | F798 | F79A | Routine to call |
| `tmr0b_period` | F79A | F79C | Compare events per call |
| `tmr0b_count` | F79C | F79E | Events since the last call |
| `tmr0b_repeats` | F79E | F7A0 | Calls left, FF = for ever |
| `tmr0b_call` | F7A0 | F7A2 | Routine to call |
| `tmr1a_period` | F7A2 | F7A4 | Compare events per call |
| `tmr1a_count` | F7A4 | F7A6 | Events since the last call |
| `tmr1a_repeats` | F7A6 | F7A8 | Calls left, FF = for ever |
| `tmr1a_call` | F7A8 | F7AA | Routine to call |
| `tmr1b_period` | F7AA | F7AC | Compare events per call |
| `tmr1b_count` | F7AC | F7AE | Events since the last call |
| `tmr1b_repeats` | F7AE | F7B0 | Calls left, FF = for ever |
| `tmr1b_call` | F7B0 | F7B2 | Routine to call |
| `frt_a_period` | F7B2 | F7B4 | Compare events per call |
| `frt_a_count` | F7B4 | F7B6 | Events since the last call |
| `frt_a_repeats` | F7B6 | F7B8 | Calls left, FF = for ever |
| `frt_a_call` | F7B8 | F7BA | Routine to call |
| `frt_b_period` | F7BA | F7BC | Compare events per call |
| `frt_b_count` | F7BC | F7BE | Events since the last call |
| `frt_b_repeats` | F7BE | F7C0 | Calls left, FF = for ever |
| `frt_b_call` | F7C0 | F7C2 | Routine to call |
| `bus_tx_ring` | F7C2 | F7C4 | 32 bytes: length, message |
| `bus_sending` | F7E2 | F7E4 | 0 driver on or about to be, 1 waiting |
| `bus_tx_read` | F7E3 | F7E5 | Next message to send |
| `bus_tx_left` | F7E4 | F7E6 | Bytes left in the frame. Log-in: position in the board list |
| `bus_tx_work` | F7E5 | F7E7 | Read position while a frame is sent |
| `bus_tx_write` | F7E6 | F7E8 | Where the program puts the next message |
| `bus_tx_count` | F7E7 | F7E9 | Byte position in the frame |
| `bus_board_list` | F7E8 | F7EA | 32 addresses found. Only used by a master, address 20 |
| `bus_rx_length` | F808 | F80A | Length of the message being received, FF = none |
| `bus_rx_ring` | F809 | F80B | 32 bytes: length, message |
| `bus_rx_work` | F829 | F82B | Write position while a message arrives |
| `bus_log_in_done` | F82A | F82C | Set to FF, never read |
| `bus_checksum` | F82B | F82D | Must be 0 after the last byte |
| `bus_node_called` | F82C | F82E | Address heard during log-in |
| `bus_own_address` | F82D | F82F | 31 |
| `bus_slot_timer` | F82E | F830 | Counts byte times |
| `bus_state` | F82F | F831 | See the driver states |
| `bus_rx_read` | F830 | F832 | Next message for the program |
| `bus_rx_write` | F831 | F833 | End of the complete messages |
| `bus_retries` | F832 | F834 | Tries to pass the turn, 10 at most |
| `bus_rx_room` | F833 | F835 | Free bytes in the receive queue |
| `bus_rx_left` | F834 | F836 | Bytes still to come |
| `bus_rx_full` | — | F837 | 1 = no room, message will be refused. Only in V1.07 |
| `ad_gauge` | F836 | F838 | AN0 |
| `ad_position` | F837 | F839 | AN1 |
| `ad_vent` | F838 | F83A | AN3 |
| `ad_motor` | F839 | F83B | AN4 |
| `needle_target` | F83A | F83C | 0 to 255 |
| `gauge_last` | F83B | F83D | Averaged gauge code at the last step |
| `gauge_now` | F83C | F83E | Averaged gauge code |
| `target_used` | F83E | F840 | Pa |
| `target_asked` | F840 | F842 | Pa |
| `steps_since_start` | F842 | F844 | Compared with the time limit |
| `steps_to_wait` | F843 | F845 | Counts down to the next step |
| `steps_to_wait_new` | F844 | F846 | 1 = skip one tick, so the next step comes after 10.7 s |
| `lv_mode` | F845 | F847 | 1 = LV |
| `suspended` | F846 | F848 | 1 = no control, no reports |
| `settled` | F847 | F849 | 1 = settled |
| `step_due` | F848 | F84A | Set by the 5.3 s tick |
| `control_mode` | F849 | F84B | 0 idle, 1 automatic, 2 manual |
| `search_running` | F84A | F84C | 1 = running |
| `orifice` | F84B | F84D | 1 = 800 um, 2 = 400 um |
| `start_search_state` | F84C | F84E | Needle search at power-on: 1 = found |
| `vv2_closed` | F84D | F84F | 1 = EVAC reports VV2 closed |
| `direction` | F84E | F850 | 0001 up, FFFF down, 0000 settled |
| `time_limit_off` | F850 | F852 | 1 = off |
| `learning` | F851 | F853 | 1 = learning run |
| `wait_done` | F852 | F854 | Set by set_wait_done |
| `table_gauge` | F853 | F855 | 50 learned gauge codes |
| `table_position` | F885 | F887 | 50 learned positions |
| `time_limit_steps` | — | F8B9 | 59 or 89. V1.04 has fixed numbers |
| `vent_option` | — | F8BB | 1 = on. Only in V1.07 |
| `needle_hold` | — | F8BC | 0 none, 1 put back, 2 held open. Only in V1.07 |
| `settle_checks` | F8B8 | F8BE | Checks passed while nearly settled |
| `goal_settled` | F8BA | F8C0 | Pressure at which it settled, Pa |
| `report_divider` | F8BC | F8C2 | One report check per 41 ticks |
| `last_reported` | F8BE | F8C4 | Pressure last sent |
| `search_divider` | F8C0 | F8C6 | Needle search at power-on |
| `watch_divider` | — | F8C7 | Used by the unused routine only |
| `watch_last` | — | F8C8 | Used by the unused routine only |

The two tables in the ROM are `PA_OF_GAUGE` (3ADE in V1.04, 3E44 in V1.07) and `PA_OF_POSITION` (3CDE, 4044), 256 words each and identical in both versions.

## Bus driver states

Values of `bus_state`. They never appear on the bus, except where the last column says so. The bus itself is explained in the [bus reference](../../Communication/inter-board-bus/2-protocol.md).

| State | Meaning | Leaves it when | On the bus |
|---|---|---|---|
| FA | Not logged in, or lost the bus | FA heard. After about 0.1 s of silence it sends FA itself | FA |
| F5 | First log-in: waits to be called | Called: answers. FD heard: to state FD | Own address |
| FD | Final roll call: notes who follows, answers when called | FE heard: to F3 | Own address |
| F3 | Waits for its turn | Own address heard: to F1 or FC. F1 heard: to F4. After 10 silent waits: to FA | |
| F4 | Receives a message | Complete: to F2. Damaged, or no room in V1.07: to F9 | |
| F2 | Message received, others may still refuse it | Any next byte | |
| F9 | Refuses the message | Sent | F9 |
| F1 | Sends its own message | Last byte sent: to F0 | The message |
| F0 | Waits whether somebody refuses | F9 heard or silence: to FC. **Refused messages stay in the queue and are sent again at the next turn** | |
| FC | Passes the turn | Sent: to F3 | Next address |
| FB, FE | Search and roll call by the master | Only with address 20, so never on this board | |

## One control step

`control_step` compares three pressures: *now*, *last* (one step ago) and *goal*. The goal is the target, or after settling the pressure at which it settled. Limits in brackets are for goals from 140 Pa up (*steady*: from 120 Pa up).

**1. Pressure steady** (changed by 2 (5) Pa or less since the last step)

| Distance from the goal | Needle |
|---|---|
| Up to 1 Pa | Stays. Settled |
| Up to 2 (5) Pa | Stays or moves by 1, settled at the next check at the latest |
| Up to 4 (10) Pa | Moves by 1. With a goal of 120 to 139 Pa only if the change was 2 Pa or less, else it stays |
| Further off, too low | Opens by 1, by 5 if more than 10 Pa off |
| Further off, too high | Closes by 1, by 2 if 8 or 9 Pa off, by 5 if 10 Pa or more off |

In the last two rows it moves one position more if the reading was already outside one step ago. If the direction changes, it moves by only 1 and counts a reversal.

**2. Pressure falling faster than that: the needle opens**

| Goal, Pa | First condition that fits | Opens by |
|---|---|---|
| Any | It was within 4 (10) Pa and is now below that. Only while there are fewer than 3 reversals | 1 |
| 130 and more | Fell by 20 or more | 1 |
| 60 to 129 | Now under 130, fell by 35 or more | 3 |
| | Now under 80, fell by 20 or more | 2 |
| | Now more than 2 under the goal | 1 |
| 30 to 59 | Now 51 to 79, fell by 20 or more | 3 |
| | Now 40 to 50, fell by 10 or more | 2 |
| | Now more than 2 under the goal | 1 |
| Under 30 | Now 15 to 20, fell by 4 or more | 2 |
| | Now under 10 | 4 |

**3. Pressure rising faster than that: the needle closes**

| Goal, Pa | First condition that fits | Closes by |
|---|---|---|
| Any | It was within 4 (10) Pa and is now above that. Only while there are fewer than 3 reversals | 1 |
| Under 20 | Rose by 5 or more | 6 |
| 20 to 49 | Now under 35, rose by 15 or more | 4 |
| | Now 35 or more, rose by 12 or more | 3 |
| 50 to 129 | Now under 50, rose by 20 or more | 3 |
| | Now under 100, rose by 15 or more | 2 |
| 130 to 199 | Now over 170, rose by 20 or more | 1 |
| | Now over 130, rose by 50 or more | 2 |
| 200 and more | | Never |

If no row fits, the needle stays. So it also brakes while the pressure is still on its way to the goal. *[F: V1.07 21E0–2AAA, V1.04 24A6–2D3C, the same code. E: `lv_rules.py` compared these tables with both programs in 12,000 random situations each, no difference]*

- **A step that does not fit is not made at all.** Closing in steps of 5 or 6 stops at position 1 to 5, not at 0. Opening stops at 250 to 254. *[F: V1.07 2742–277A, 26A4–26E4; E: [test results](test-results.txt), leak_floor_all, blocked]*
- **Targets that are not in `PA_OF_POSITION` start at an arbitrary needle position.** The first jump then uses a byte that was never set. In the tests the needle went to 0, 58, 62 or 68, or it moved by one position per Pa. The control steps correct it afterwards. This concerns 136, 139, 143, 145, 148, 151, 155, 158, 159, 163, 168, 175, 179, 183, 187, 191, 195, 199, 204, 208, 216, 268 and 269 Pa. **All pressures in the list of PC software 5.26 are in the table and safe:** every single Pa from 10 to 130, and 140 to 270 in steps of 10. 1 Pa is handled separately. **Your own software should use only those.** *[F: V1.07 1FF2–20D2; E: odd_targets, pc_list, each of the 135 values in both versions]*
- Targets 0 and 5 Pa read outside the learned table, so the first position is arbitrary too. *[F: V1.07 2E6C; E: small_targets]*
- Targets above 270 Pa cannot be reached. The board accepts them and runs into the time limit. *[F; E: big_target]*

## First jump of a search

`begin_regulation` goes through these rules when 7101 0001 arrives:

| Case | Needle |
|---|---|
| Target 1 Pa | To 0, and EVAC is asked to close VV2 |
| Pressure within 5 Pa of the target | Stays |
| Target 2 to 13 Pa, pressure less than 8 Pa away | To 10, unless something was learned |
| A learned position fits | There |
| Otherwise | To the position in `PA_OF_POSITION` |

If EVAC reports VV2 closed, every start first asks to open it.

**Which learned position fits:** targets that are multiples of 5 read their own entry (135, 145 and so on read the entry 5 Pa lower). Other targets search all 50 entries for a gauge code from 4 below to 6 above their own.

**Where results are stored:** multiples of 5 in their own entry. Other targets in entries 39 to 49, the newest in 39. The others move down until the first of these: an entry with exactly the same gauge code, or an empty one. If all 11 are full, one with a code less than 7 away is dropped, or else the oldest. The PC software saves these as `USER1` to `USER11`.

*[F: V1.07 1ED2–2110, 2E6C–3136; E: first_jump, learn_free, small_targets]*

## Code that does nothing

| What | Remark |
|---|---|
| Second channel of TMR0, both of the free running timer, all "restart" variants | A timer library that is only partly used |
| `find_gauge_code_for_pressure`, `send_6bytes`, `empty_routine` | Left over |
| `fast_pressure_watch` (V1.07) | Would block the needle above 250 Pa. Looks unfinished *[I]* |
| Last argument of the calls to `fine_step` and `coarse_step` | Never read |
| Everything for bus address 20 in the bus driver | The same source is used for the bus master *[I]* |

