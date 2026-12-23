# Troubleshooting the operation panel

Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **Before you start.** Switch the microscope off before plugging or unplugging the panel. Its +5 V supply is shared with other boards. *[S: 1, 10]* Leave the joystick centred: a lost stop byte leaves the stage moving.

## Test the panel with a terminal

This separates the panel from the PC software. Close `OKB.EXE` first, or connect another PC to socket Q+7. Use 9600 baud, 8 data bits, no parity, 1 stop bit, no handshake, and a terminal that shows and sends hex.

| Do | Expect | Tests |
|---|---|---|
| Send `FF` | `FF 31 30 32 39 37 31 32 30 32` | Supply, MCU, both directions of the cable |
| Send `01`, then `00` | XY LED on, then off | LED path. [All LED codes](4-firmware.md#pc-to-panel) |
| Press each key | [One code each](1-hardware.md#key-matrix) | Keys |
| Turn each knob one step at a time | [One code for each step](1-hardware.md#knobs), even one way and odd the other | Knobs |
| Move the joystick and let go | `30` to `3F`, and always `40` at the end | Joystick |

If all of this works, the fault is in the PC settings or software.

## By symptom

### Nothing works

1. **Are the green CONT and BRT LEDs on after power-on?** They come on without the PC. If they are, the MCU runs. *[F: 0AA6]*
2. If not, measure +5 V on HJ1 pins 13–15 against 1–3. If it is there, check reset (U6 pin 12 should be high) and clock X1.
3. If they are on, restart the PC software with the panel already powered. It looks for the panel only when it starts. *[D: 402C70]* With software 4.04 this matters more, because it asks only once.
4. Check `[OKB] OKB=ON` and `PORT` in `semmgr.ini`.
5. Use the terminal test. If `FF` gets no answer, check RXD and TXD (HJ1 pins 5, 6) and U9.

### Keys work, LEDs do not

| LEDs | Likely cause |
|---|---|
| All dark, also at power-on | +5VA or HJ1 pins 14, 15 |
| Wrong after the panel was switched off and on | Normal. Restart `OKB.EXE` |
| One dark | That LED, its buffer (U1–U4) or its resistor. Test with its code |
| One key's LED never follows | The PC did not accept the key. See the [reasons](2-operation.md#keys) |

### Some keys do not work

| Dead keys | Look at |
|---|---|
| One | The switch or its diode |
| A whole row or column of the [matrix](1-hardware.md#key-matrix) | That MCU pin, its track, or RB2 |
| XY, TZ, R only | `[STAGE]` settings in `semmgr.ini` |
| PHOTO, ACB, AUTO STIG, AUTO FOCUS, FINE SHIFT, stage keys. Scan keys work | **Joystick not centred** |
| Scan keys, INST MAG and most knobs. Magnification works | The PC believes an auto function is running |
| Many or all | A stuck key, see below |
| Any key, now and then | Pressed for less than 80 ms, or while moving the joystick. Both are normal |

**A stuck key blocks others.** *[E: `stuck`, `twokeys`]*

| Stuck key in | Effect |
|---|---|
| Column A (VIEW, SCAN1–4, FREEZE) | Other keys in A are dead. Keys in B and C work, but the stuck key's code is sent again after each |
| Column B (INST MAG, COARSE, STIG, ACB, autos) | A and B are dead. C works, and the stuck code is sent again after each |
| Column C (XY, TZ, R, FINE SHIFT, PHOTO) | All other keys in A, B and C are dead |

To find it with the power off, measure across each switch.

### A knob

| Behaviour | Likely cause |
|---|---|
| Dead both ways | Output A, its filter or inverter (U5, U8) |
| Always counts the same way | Output B stuck |
| Jumps or goes backwards at times | Worn encoder contacts *[I]*. Rarely the [replay fault](4-firmware.md#firmware-faults) |
| Skips when turned very fast | Normal above about 960 steps per second |
| Two upper knobs act on the wrong thing | STIG is on. Look at the green and yellow LEDs |

### The image or stage moves by itself

1. Let go of the joystick and watch the terminal. The last byte should be `40`.
2. Measure both wipers on HJ2 (pins 2 and 4 against pin 1). At rest both must be **between 2.0 V and 3.0 V**, best near 2.5 V. *[F: 0DE0]*
3. Outside that range: joystick VR1 worn, or a broken wire.

| Constant code | Likely cause *[C, I]* |
|---|---|
| `3C` | +5 V to the joystick open. Both wipers near 0 V |
| `3F` | 0 V to the joystick open. Both wipers near 5 V |
| Drifting | Wiper wire open or HJ2 unplugged. The inputs float |

If the wipers are good and it still moves, the stop byte was lost. Move the joystick and let go to send it again.

### A key or knob acts twice, or something acts that nobody touched

Log the serial line in a terminal while turning one knob slowly. A burst of about ten bytes that repeats the last ones means the [replay fault](4-firmware.md#firmware-faults). It is in the firmware, so replacing parts does not cure it. Single wrong codes point to a worn switch or encoder.

## Failure modes in short

| Fault | What you see | Danger |
|---|---|---|
| Panel or cable dead | Panel does nothing. The microscope still works from the PC screen | Low |
| Cable or supply lost with the joystick held over | Movement continues | **Stage may keep moving** *[D]* |
| Joystick off centre at rest | Slow drift, several keys dead | Stage may move once a stage mode is chosen |
| +5 V short in panel or cable | Other boards on PS3 may fail too | High *[S: 1, 10; I]* |

## Open questions

| # | Question | Measurement |
|---|---|---|
| 1 | Is AN0 really left/right? | HJ2 pin 2 against pin 1 while moving the joystick left and right. It should change. Pin 4 should not |
| 2 | Do U6 and U9 push against each other on DSR and CTS? | U9 pins 4 and 22 against 0 V with `OKB.EXE` running. Below about 0.5 V: U6 wins. In between: conflict |
| 3 | Does the replay fault happen on real hardware? | Terminal log of about 2000 slow knob steps. Look for bursts |
| 4 | Is clockwise the even code? | Terminal test, one step clockwise on each knob |
| 5 | Is the chip an H8/330, and what is on its label? | Photo of board HJ |
