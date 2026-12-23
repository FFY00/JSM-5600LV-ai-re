# Troubleshooting the operation panel

Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **Before you start.** Switch the microscope off before plugging or unplugging the panel. Its +5 V supply is shared with other boards. *[S: 1, 10]* Leave the joystick centred: a lost stop byte leaves the stage moving.

## Test the panel with a terminal

This separates the panel from the PC software. **Close `OKB.EXE` first** if it is running, because it uses the port. If it found no panel, it has already ended by itself. Or connect another PC to socket Q+7. Use 9600 baud, 8 data bits, no parity, 1 stop bit, no handshake, and a terminal that shows and sends hex. [`okb_terminal.py`](5-protocol.md#use-this-panel-with-other-software) does all this and names every byte.

| Do | Expect | Tests |
|---|---|---|
| Send `FF`, wait | `FF 31 30 32 39 37 31 32 30 32` | Supply, MCU, both directions of the cable |
| Send `01`, then `00` | XY LED on, then off | LED path. [All LED codes](5-protocol.md#pc-to-panel) |
| Press each key | [One code each](1-hardware.md#key-matrix) | Keys |
| Turn each knob one step at a time | [One code for each step](1-hardware.md#knobs), even one way and odd the other | Knobs |
| Move the joystick and let go | `30` to `3F`, and always `40` at the end | Joystick |

If all of this works, the fault is in the PC settings or software.

## By symptom

### Nothing works

Work from top to bottom. Stop at the first wrong value. All voltages are against 0 V (HJ1 pins 1–3) and are [calculated or typical](1-hardware.md#expected-voltages), not measured on a real panel.

| # | Check | Expected | If not, suspect |
|---|---|---|---|
| 1 | Green CONT and BRT LEDs after power-on. They need no PC *[F: 0AA6]* | On | Go to 2. If on, go to 6 |
| 2 | HJ1 pins 13–15 | 4.75 to 5.25 V | Cable, plug Q-8, filter board AF10, PS3. If it is low only with the panel plugged in: a short on HJ, D18 or C22 |
| 3 | U6 pin 12 (reset) | Near 5 V | The 47 µF 25 V capacitor at R4 (C16 or C18), U7, or HJ3 shorted |
| 4 | X1 pin 8 | 19.66 MHz | X1 |
| 5 | U6 pin 5, 6 or 7 (oscilloscope) | A 2 µs low pulse every 26.7 ms | U6 if 2 to 4 are good. LD2, LD4, R2 or U2 if the pulses are there but the LEDs are dark |
| 6 | HJ1 pin 5 against 0 V, PC on | −3 to −12 V | PC port, cable, Q+7 pin 3 |
| 7 | HJ1 pin 6 against 0 V | −5 to −10 V | U9 or its capacitors C24–C27. Check U9 pins 11 and 15 |
| 8 | Terminal: send `FF` | Ten bytes | U9 if U6 pin 21 does not follow the PC. U6 if pin 21 pulses and pin 22 does not |
| 9 | `semmgr.ini`: `[OKB] OKB=ON` and `PORT` | Set, right port | The settings. `OKB=ON` is missing after a standard installation |
| 10 | Restart the PC software with the panel already on *[D: 402C70]* | Fine shift LED on | With software 4.04 this matters more, because it asks only once |

### Keys work, LEDs do not

| LEDs | Likely cause |
|---|---|
| All dark, also at power-on, but keys send codes | +5VA: HJ1 pins 14, 15, expected 5 V |
| Wrong after the panel was switched off and on | Normal. Restart `OKB.EXE` |
| One dark | Send its "on" code. U6 pin must go below 0.5 V, else U6. Buffer output must follow, else U1–U4. About 0.5 to 1 V across its 47 Ω, else the LED in the key is open |
| One always lit | Send its "off" code. U6 pin above 4 V but still lit: buffer shorted |
| Faint glow when off | Probably normal, from the 2.2 kΩ resistors |
| One key's LED never follows | The PC did not accept the key. See the [reasons](2-operation.md#keys) |

### Some keys do not work

| Dead keys | Look at |
|---|---|
| One | Power off: the switch and its diode in series should read about 0.6 V in diode mode while pressed, and open when released |
| A whole row of the [matrix](1-hardware.md#key-matrix) | Row pin (U6 52–57) should be near 5 V. If not, RB2, a short, or U6 |
| A whole column | Column pin (U6 5, 6, 7) should pulse low every 26.7 ms. If not, U6 |
| XY, TZ, R only | `[STAGE]` settings in `semmgr.ini` |
| PHOTO, ACB, AUTO STIG, AUTO FOCUS, FINE SHIFT, stage keys. Scan keys work | **Joystick not centred** |
| Scan, auto and PHOTO keys and most knobs. Magnification works | The PC believes an auto function is running |
| Many or all | A stuck key, see below |
| FREEZE, INST MAG and the auto keys. Scan keys work | A photo is running |
| Most keys and knob steps get lost, at random | **Joystick resting on the edge of its centre zone**, 2.0 or 3.0 V. A terminal then shows a stream of `30`–`3F` and `40`. See [firmware fault 6](4-firmware.md#6-the-joystick-zones-have-no-dead-band) |
| Any key, now and then | Pressed for less than 80 ms, or within 0.1 s of moving the joystick, or while another key is held. All are normal |

**A stuck key blocks others.** *[E: `stuck`, `twokeys`]*

| Stuck key in | Effect |
|---|---|
| Column A (VIEW, SCAN1–4, FREEZE) | Other keys in A are dead. Keys in B and C work, but the stuck key's code is sent again after each |
| Column B (INST MAG, COARSE, STIG, ACB, autos) | A and B are dead. C works, and the stuck code is sent again after each |
| Column C (XY, TZ, R, FINE SHIFT, PHOTO) | All other keys in A, B and C are dead |

To find it with the power off, measure across each switch.

### A knob

Turn it slowly and measure at the encoder and behind the inverter. Pins are in the [knob table](1-hardware.md#knobs).

| Behaviour | Measure | Likely cause |
|---|---|---|
| Dead both ways | Encoder output A changes between below 0.5 V and above 4 V? | No: encoder, or its +5 V. Yes: filter, U5 or U8, if the MCU pin does not follow |
| Always counts the same way | Same for output B | Encoder B, its filter or inverter |
| Two knobs dead (FOCUS and MAG, or the upper two) | Supply of U5 (or U8), pull-up RB9 (or RB11) | That part |
| Goes backwards only when spun fast, in one direction | | Probably the [filter](1-hardware.md#knobs), not a defect *[C, I]* |
| Jumps or goes backwards when turned slowly | Terminal log | Mixed even and odd codes: encoder. A burst of about eleven: [replay fault](4-firmware.md#1-old-codes-are-sent-again-replay) |
| Skips when turned very fast | | Normal above about 960 steps per second |
| Contrast, brightness and focus dead, magnification works | | An auto function is running |
| Two upper knobs act on the wrong thing | Green and yellow LEDs | STIG is on |

### The image or stage moves by itself

1. Let go of the joystick and watch the terminal. The last byte should be `40`.
2. Measure both wipers on HJ2 (pins 2 and 4 against pin 1). At rest both must be **between 2.0 V and 3.0 V**, best near 2.5 V. *[F: 0DE0]*
3. Outside that range, or within about 0.1 V of its ends: joystick VR1 worn or off centre, or a broken wire.

| Constant code | Likely cause *[C, I]* |
|---|---|
| `3C` | +5 V to the joystick open. Both wipers near 0 V |
| `3F` | 0 V to the joystick open. Both wipers near 5 V |
| Drifting | Wiper wire open or HJ2 unplugged. The inputs float |

If the wipers are good and it still moves, the stop byte was lost. Move the joystick and let go to send it again. *[E: `unplug`]*

**The image drifts right after the PC software started, and PHOTO, ACB and stage keys are dead?** That fits the [replay fault](4-firmware.md#1-old-codes-are-sent-again-replay) resending the version answer. Moving the joystick once cures it. *[E: `replayed`]*

### A key or knob acts twice, or something acts that nobody touched

Log the serial line with a terminal while using one key or knob.

| In the log | Cause | Cure |
|---|---|---|
| The same key code twice, at most about 0.1 s apart, during one press | [Worn key contact](4-firmware.md#3-a-held-key-can-act-twice). Toggle keys (STIG, COARSE, FREEZE) then seem dead | Clean or replace the switch |
| First key's code again when a second key is pressed | [Firmware fault 2](4-firmware.md#2-a-second-key-can-send-the-first-key-again) | Press one key at a time |
| About eleven bytes without a gap, the first two and the last equal | [Firmware fault 1](4-firmware.md#1-old-codes-are-sent-again-replay) | Parts do not help |
| A stream of `40` and `30`–`3F` with the joystick at rest | Joystick on a zone border | Centre or replace VR1 |
| Single codes nobody caused | Encoder standing on an edge, or a loose wire | Encoder, HJ2, solder joints |
| Nothing unusual | The PC | |

## Failure modes in short

| Fault | What you see | Danger |
|---|---|---|
| Panel or cable dead | Panel does nothing. The microscope still works from the PC screen | Low |
| Cable or supply lost with the joystick held over | Movement continues | **Stage may keep moving** *[D]* |
| Panel program hung (LEDs frozen, no codes) | Dead until reset. Nothing restarts it by itself | Stage may keep moving if it hung during a movement |
| Joystick off centre at rest | Slow drift, several keys dead | Stage may move once a stage mode is chosen |
| +5 V short in panel or cable | Other boards on PS3 may fail too | High *[S: 1, 10; I]* |

## Open questions

| # | Question | Measurement |
|---|---|---|
| 1 | Is AN0 really left/right, and is right the low side? | Terminal: push the joystick right, left, to the rear, to the front. Expected `30`, `31`, `32`, `33` |
| 2 | Do U6 and U9 push against each other on DSR and CTS? | U9 pins 4 and 22 against 0 V with `OKB.EXE` running. Below about 0.5 V: U6 wins. In between: conflict |
| 3 | How often does the replay fault happen on real hardware? | `okb_terminal.py` log of about 2000 slow knob steps, using different knobs first. Bursts are marked. About 3 mean slow serial timing, about 200 mean fast |
| 4 | Is clockwise the even code? | Terminal test, one step clockwise on each knob |
| 5 | Is the chip an H8/330, and what is on its label? | Photo of board HJ |
| 6 | Are the encoders electronic, and can they only pull low? | Encoder output with its pull-up resistor lifted, or the part number on the encoder. [Data sheets](../../../Research/operation-panel.md#knob-encoders) suggest yes to both |
| 7 | Which bytes arrive when a second key is pressed while one is held? | Terminal, about 50 tries of VIEW held and XY pressed. A few `04` instead of `00` confirm firmware fault 2 |
| 8 | Are the [expected voltages](1-hardware.md#expected-voltages) right? | Measure them once on a working panel |
