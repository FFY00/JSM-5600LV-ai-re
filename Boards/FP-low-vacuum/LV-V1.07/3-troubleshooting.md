# Troubleshooting the LV board

Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **Safety.** The LV power box carries AC 100 V. Measure at the test points on FP instead. Switch off before unplugging FP1: with the position signal missing, the motor may be driven with no cut-off.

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

## By symptom

### PC says "VALVE CONTROL FAILURE"

The motor cut-off tripped and the position was out of range (7109 0001). *[F: 1EB0; that this message shows that text is I, from M]*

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
| Needle jammed | TP2 constant, U15 and R34 (3.9 Ω) warm | Automatic times out. **No jam message exists** |
| Gauge open | TP3 at or below 0 V | Display 7 Pa, needle opens |
| Gauge signal stuck high (over 4.125 V) | TP4 high | Board suspends itself, no reports |
| RS485 lost | Board looks healthy | Ignores the PC, stays in its last mode |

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
