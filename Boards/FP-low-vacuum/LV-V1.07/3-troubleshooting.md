# Troubleshooting the LV board

Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **⚠ The LV power box stays live with the main breaker off.** Its mains cable W9 starts at terminal TM1 of the power unit, before the main breaker NB1 (30 A). The key does not switch it off either. The box has its own breaker, also called NB1 (15 A), but that leaves its input terminals live. **Pull the mains plug before opening the box**, then discharge C1 (10,000 µF) and C2 (6,800 µF) through a resistor and check with a meter. *[S: 1, 58]*
>
> **Safety.** Measure at the test points on FP, not in the power box. Switch off before unplugging FP1: with the position signal missing, the motor may be driven with no cut-off.

## First look

1. **LD1** (red, lower edge). Off is good. After power-on it should go off in **less than a second**.
2. **Supplies.** FP2 against its 0 V pins: +5 V on pin 2, −12 V on pin 3, +12 V on pin 5.
3. **TP2** should be between 0.25 V and 4.7 V, and move when you change the pressure. Just after power-on it should be about 0.25 V, wherever the needle was before.
4. **TP3** should rise when the chamber pressure rises.
5. **Is VV2 open?** LED VV2 on the FH board. Without it no air enters.

| LD1 | TP2 | Likely cause |
|---|---|---|
| Off | Not near 0.25 V shortly after power-on | Needle, motor, relay R51 or amplifier U15. This version always drives it to 0, which makes power-on a free test of the motor |
| Off | Moves when the pressure is changed | Motor and position are fine. Look at the gauge, VV2 or a leak |
| Off | Does not move | Jammed needle, motor, relay R51, amplifier U15, or the board is not in LV mode |
| On for more than 2 s after power-on | any | MCU held in reset or not running: S1, FP4, clock X1, U9 |
| On later | Below 0.15 V | Potentiometer or FP1 wire open, or VR1/VR5 misadjusted |
| On later | Above TP1 | Needle too far open, or TP1 (VR2) set too low |
| On later | In range | The firmware normally reconnects by itself. Suspect U16, U14 or CLR (P6.5) |

*[S: 60; F: 1E6C; E: `limit`]*

## Fault finder

Find the symptom, measure what the third column says, then follow the last column. Voltages are against AG1. *[Values C unless marked, faults E or F. Details are below the table]*

| Symptom | Likely cause | Measure next | Good value | If it is wrong, suspect |
|---|---|---|---|---|
| LD1 never goes off after power-on (longer than 2 s) | The program does not run | FP2 pins 2, 3, 5. Then U9 pin 12 (reset) | +5 V, −12 V, +12 V. Pin 12 high | Supplies PS1 to PS3. FP4 cable, S1, then clock X1 and U9 |
| LD1 on, TP2 under 0.15 V | Position signal lost | FP1 pin 5 to pin 3, then TP6 | +10 V. TP6 at least 0.47 V | U12 (+10 V). Potentiometer or FP1 wires: with the power off, 10 kΩ between FP1 pins 3 and 5 |
| LD1 on, TP2 above TP1 | Upper limit too low, or needle really too far open | TP1 | 4.7 to 5.0 V | VR2 |
| LD1 flashes, 7109 0000 without 7109 0001 before it | TP1 is set inside the working range. **The firmware then reconnects at once and goes on, so the upper cut-off no longer protects** *[E: `trip_in_range`]* | TP1 | As above | VR2 |
| Needle does not follow | Jam, motor, relay or amplifier | TP2 against the reported position, then U9 pin 47 while it should move | TP2 = 0.25 V + 0.0173 V × position. Pin 47: 2.5 V at rest, clearly off 2.5 V while driving | Pin 47 stays at 2.5 V: U1, U15. Pin 47 moves but TP2 does not: R51, R34, motor, needle, or a [fuse in the motor wire](../../../Research/low-vacuum.md#the-needle-valve-seen-on-a-jsm-6060lv), if your cable has one |
| TP2 wrong, but steady | Scaling | TP5 and TP6 | TP5 = −0.0346 V × position. TP6 at position 0: 0.47 to 0.55 V | TP6 wrong: potentiometer. TP6 right, TP5 wrong: VR1, VR5 and their amplifier |
| Display stays at 7 Pa, needle opens | No gauge signal | **TP4** | Good vacuum: about 0.9 to 1.1 V. **0 V means a dead gauge or cable** | +12 V at FP3 pin 5, cable F-37, gauge PI4 |
| Display wrong, TP3 agrees with it | Gauge or its trimmers | TP4 minus TP3 | 1.5 to 1.9 V, always the same | VR4 (zero), VR3 (load), gauge PI4 |
| Display wrong, TP3 does not agree | A/D side | U9 pin 43, U9 pin 42 | 3 × TP3. 5.0 V | U17, reference U12 and U13, U9 |
| Display frozen, buttons ignored, it worked a moment ago | **One bad gauge reading can suspend the board for good,** [see below](#display-frozen-and-the-buttons-do-nothing) | TP4 while you move the gauge cable | Steady, under 4.1 V | FP3, cable F-37, gauge PI4, +12 V |
| Pressure too high, TP2 between 0.25 and 0.35 V | Air from elsewhere. The needle often stops at position 1 to 5, not at 0 *[E: `leak_floor_all`]* | Pressure with VV2 closed (1 Pa setting) | Falls to the end of the scale | Leak, RP2, VV3, foreline trap |
| Pressure too low, TP2 above 3.5 V | No air comes in | LED VV2 on FH, then whether VV2 clicks | On, clicks | VV2 coil, inlet filter, needle |
| After a restart of the PC program the needle moves but the pressure stays at the bottom. VV2 dark on FH | This board had closed VV2 (1 Pa setting or manual position 0) and now believes it is open *[E: `lv_pair_fuzz.py` 1pa_manual, zero_steps]* | Choose 1 Pa, then the pressure you want | VV2 lights | Nothing is broken. [Why](2-operation.md#where-the-two-can-disagree) |
| RP2 does not run | Its motor protector has tripped. *[M: 3-7 shows it for "the RP" without saying which. That RP2 has the same button is I]* | **First, with the key at OFF, press the manual reset button on the side of the RP2 motor housing** | RP2 starts and keeps running | It trips again: cold room, oil, motor. Never starts: the 24 V from FH10, then relay RY2 and fuse F1 in the power box. **Mains plug out first** |
| Pressure too low, VV2 dark on FH | The request to open VV2 was lost. Neither board repeats it *[E: `lost_vv2`]* | Start the same pressure again. The board repeats the request at every start | VV2 lights | Bus cables FP6, BJ13, BJ12 |
| Meaningless messages from this board (31), no proper answers, but it still regulates | Its send queue broke while the pressure was changing. Rare *[E: `lv_queue.py`]* | Wait 10 s and ask for the version (6F31) | EF31 and 6 more bytes | Still bad: HT OFF, then press S1 on FP, then HV and back. Nothing is broken. [Why](4-firmware.md#a-pressure-report-can-break-the-send-queue) |
| All boards lost again and again, `F1 00` from this board (31) at every turn. **HT OFF from the PC does not work** | The broken queue has stopped at a byte FF. Very rare *[E: `lv_stuck_bus.py`]* | **Key to START, HT goes off.** Then press S1 on FP | The bus runs again within seconds | Nothing is broken. [Why](4-firmware.md#a-broken-send-queue-can-stop-the-whole-bus) |
| Several boards lost, or the same bus message repeats for ever | **A hung LV program jams the bus** *[E: `lv_bus.py` hung]* | **First switch HT off.** HT OFF from the PC still works, but up to 7 s late *[E: tried with V1.07, hung in the simulation, 37 tries]*. If HT stays on, key to START. **Then** press S1 on FP | The bus recovers within seconds | Supplies of FP, U9, clock X1 |

The tests are in [test-results.txt](../test-results.txt) and in the scenarios of each version.

**Check the gauge without low vacuum:** in HV mode with good vacuum, TP4 should be about 0.9 to 1.1 V and TP3 about −0.5 to −1.1 V. With no gauge signal TP4 is 0 V and TP3 is −1.5 to −1.9 V. The display is 7 Pa in both cases. This assumes that PI4 is a [Diavac PSG-1](../../../Research/low-vacuum.md#the-chamber-gauge-pi4-is-very-likely-a-diavac-psg-1). *[C, I]*

## By symptom

### PC says "VALVE CONTROL FAILURE"

The same message has two causes. *[M: 3-61; PC software 5.26 shows it for both]*

| Cause | From this board | LD1 | After OK |
|---|---|---|---|
| **Valve lock:** the motor cut-off tripped and the position was out of range | 7109 0001 | **On**, until the lock is released | The lock is released. Needle to position 100 (800 µm, about 100 Pa) or 220 (400 µm, about 235 Pa here, 250 Pa in the manual) |
| **Time limit:** the search did not reach the pressure within 315 s | 710A | **Off** | Go to [automatic setting stops after 5 minutes](#automatic-setting-stops-after-5-minutes) |

*[F: 1EB0, 710A; LD1 E: `limit`, `timeout`]* So look at LD1 before you click OK. For a lock:

1. Note TP2 **before** you click OK. Clicking OK releases the lock and moves the needle to about 100 Pa or 250 Pa. *[M; F: 35CE]*
2. If TP2 is below 0.15 V or above TP1 all the time, repair that first. Releasing the lock then connects the motor with no cut-off. *[I; E: `limit_standing`]*
3. If it happens only at high pressure with the 400 µm orifice, compare TP1 with 4.7 V.

**A running search does not stop at a lock.** The board keeps changing the target while the motor is disconnected, until 7103 arrives or the time runs out. *[E: `limit`]*

### "VALVE CONTROL FAILURE" right after power-on or at low pressure

The needle is at or near position 0, where the margin to the lower cut-off is only about 0.1 V. A small overshoot or a slightly misadjusted VR1 or VR5 can trip it, and there the firmware does not reconnect by itself. *[C; E: `glitch_at_0`; overshoot I]* Compare TP2 with 0.25 V before suspecting the motor.

### Automatic setting stops after 5 minutes

Message 710A. The pressure was outside the window for 315 s in total since the start. This version also counts time after a large disturbance, so it can stop long after it had settled. *[E: `disturbed`]*

| Seen | Points to |
|---|---|
| Pressure stays high, TP2 near 0.25 V | Leak, or RP2, VV3 or the foreline trap pumping badly |
| Pressure stays low, TP2 high | VV2 closed (**an open VV2 coil gives no fault anywhere**), blocked inlet filter, or gauge |
| Display fixed at 7 Pa, TP2 climbs | **Gauge PI4 or its cable** |
| TP2 does not follow the changes | Needle or motor |
| Pressure swings around the target | Sticky needle, or gauge noise |

**Gauge unplugged is the risky case.** The input falls to 0 V, which the board reads as 7 Pa. It opens the needle further and further, and leaves it open when the time runs out. The real chamber pressure is then far above the display. Switch to HV or vent. *[S: 60; E: `gauge_open` reached position 235]*

### The pressure buttons do nothing in LV mode

The machine is in LV and HT READY, but the target is ignored. Check in this order:

1. **The board may think it is in HV.** Switch to HV and back to LV. If that cures it, see [where the two can disagree](2-operation.md#where-the-two-can-disagree).
2. Bus cable: FP6 to BJ13, BJ12 to FH7.
3. Board not running: supplies, LD1.
4. The FH board has S2-1 OFF. Then LV mode never starts at all.

### Display frozen and the buttons do nothing

The gauge input is checked every time a bus message arrives. If it shows more than 4.125 V at that moment, the board takes it for a vent and stops control and pressure reports. **It does not start again when the reading is good again,** only at the next 6303 or 6304 from EVAC. A loose gauge cable can cause this in a fraction of a second. *[E: `vent_blip`]*

- **To get out:** switch to HV and back to LV.
- The needle stays where it was. A leak is then neither corrected nor shown. *[E: `vent_blip`]*
- If it comes back, look for the contact fault: FP3, F-37, gauge PI4.

### Display shows 1 Pa

Not a measurement. VV2 is closed and the gauge reads under 8 Pa. *[F: 2C26–2C3A]*

### Display is exactly the target and never moves

Expected in automatic. Once settled, this version shows the target, not the gauge. Switch to manual to see the real reading, or measure TP3. *[E: `shows_target`]*

### Pressure is wrong, but steady

The board has no way to notice. **Switch to manual first,** so that the display follows the gauge. Compare TP3 with the [table](1-hardware.md#pressure-and-position-tables-in-the-rom). If TP3 matches the display, suspect the gauge, VR3 or VR4. If not, suspect U17, the +10 V reference U12, or the A/D.

### First jump is far off every day, then it settles

Normal after a reset, because learned positions are lost. If it is always far off, the needle scaling (VR1, VR5) or the inlet differs from the ROM table. *[F: 0134, 4044; I]*

### LV chamber pressure is uncontrolled and nothing complains

Expected when FP has failed. EVAC opens VV2 anyway. *[E: `board_dead`, with EVAC V2.01]*

### The PC loses contact with several boards at once

If this board stops answering after it was found, the bus master may stop the whole bus until it is reset. See [the bus itself](2-operation.md#the-bus-itself). Check the FP supplies, FP6, BJ13 and BJ12, then restart the machine. *[I, from the FIS V1.32 analysis]*

### The machine will not pump down

**This board is an unlikely cause.** Before LV mode it sends only its needle position and pressure readings, it switches no valve, and it drives its needle closed at power-on. EVAC V2.01 reaches HT READY without it. *[E: `normal`, `board_dead`]* EVAC V2.07 cannot be tested until its chip is read again. Start from the [EVAC guide](../../FH-vacuum/README.md).

## Failures and what they look like

| Failure | On the board | Elsewhere |
|---|---|---|
| FP has no power | LD1 off, all test points dead | LV works, pressure not controlled, no pressure display *[I for the display]* |
| ±12 V or U15 dead at power-on | LD1 goes off as usual, position reported as 0. **Nothing notices** | Needle does not move, automatic times out |
| FP1 unplugged at power-on | As above. The motor side is open too, so nothing moves | Same |
| Potentiometer wire broken while running | LD1 on | 7109 0001 |
| Potentiometer wire broken at power-on | LD1 goes off after 0.3 s | **Motor may run to its end stop** *[I, C]* |
| Needle jammed | TP2 constant, U15 warm, 0.5 to 0.7 V across R34 (3.9 Ω): U15 limits the motor to about 0.14 to 0.17 A, so R34 stays cool *[C, [data sheet](../../../Research/low-vacuum.md#what-we-worked-out-from-them)]* | Automatic times out. **No jam message exists** |
| Gauge open | TP3 at or below 0 V | Display 7 Pa, needle opens |
| Gauge signal stuck high (over 4.125 V) | TP4 high | Board suspends itself, no reports |
| RS485 lost | Board looks healthy | Ignores the PC, stays in its last mode. **Goes on regulating.** Back by itself after the cable is in again *[E: `cable_regulating`]* |
| Board restarts in LV mode | LD1 on for a moment, needle goes to 0 | Pressure not controlled, **and nothing tells the PC**. Switch to HV and back *[E: `reset_regulating`]* |
| Program hangs | LD1 off, needle stays | Blocks the bus for all boards after a few messages *[E: `hung`]* |

## Baseline to record

Do this while the machine is healthy. It is the most useful missing data. **Use manual control:** in automatic this version shows the target instead of the reading.

| Displayed pressure | TP3 | TP2 | TP3 expected | TP2 expected |
|---|---|---|---|---|
| 10 Pa | | | 0.09 V | 0.34 V |
| 30 Pa | | | 0.44 V | 0.79 V |
| 50 Pa | | | 0.65 V | 1.17 V |
| 100 Pa | | | 1.00 V | 2.03 V |
| 130 Pa | | | 1.17 V | 2.58 V |

TP3 should match closely, because the board calculates the display from it. TP2 can differ, because the needle goes wherever the pressure is right. Also record TP1, TP4 with the chamber at air, and TP2 before and after a power-on.

## Reading the messages

Use the RS485 recording method in the [EVAC guide](../../FH-vacuum/EVAC-V2.01/3-troubleshooting.md#reading-the-exact-fault-code). FP7 is a free socket on the same bus. Useful frames, where `cc` is the checksum:

| Bytes | Meaning |
|---|---|
| `F1 04 71 86 00 pp cc` | Needle position pp (hex) |
| `F1 04 71 07 hh ll cc` | Pressure hhll in Pa (hex) |
| `F1 04 71 09 00 01 cc` | Motor cut-off, position out of range |
| `F1 02 71 0A cc` | Automatic timed out |
| `F1 02 44 02 B8` while in LV | EVAC has just switched this board off |

*[F: 10C8–1148, 1798; not tried on a real bus]*
