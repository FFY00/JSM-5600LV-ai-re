# ACU troubleshooting

Source marks are explained in the [README](README.md#how-far-to-trust-each-statement). Expected values come from the drawing and the firmware. None was measured.

> **Use the right ground.** The board has separate grounds. A wrong one gives false readings. *[S: 62–65]*
>
> | Measure | Against | Or this lug |
> |---|---|---|
> | U44, bus, LEDs (+5 V from AT6) | DG1 | TM4 |
> | S1, U20 to U29, relays RY1 and RY2, scan, video, AT17 (±5 V from AT8 or AT20) | AG1 or AG2 | TM2 |
> | AT16 pin 1 to 4, AT18, AT19 (+24 V) | LG1 | TM1 |
>
> **All four lugs are printed GRD, but they are not the same.** TM3 is only the shield: do not measure against it. *[S: 65]* [Lugs of all boards](../../../Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield)

> **Safety.** AT6, AT7, AT16, AT18 and AT19 carry +24 V. The vent interlock may protect an expensive detector window: find out what is connected to AT16 before you defeat it. **Plug cables and change S1 only with the power off and the mains unplugged.** S1 is read only at the start.

| Symptom | Go to |
|---|---|
| VENT is refused, or HV and LV cannot be changed | [Vent](#vent-is-refused) |
| Venting works although the external unit is locked | [Interlock does not block](#the-interlock-does-not-block) |
| HT READY never reaches the external unit, or is there too early | [HT READY](#ht-ready-does-not-arrive) |
| No image, frozen image, one point or one line | [Image](#no-image-or-a-strange-image) |
| External scan does not start or stops by itself | [External scan](#external-scan-does-not-work) |
| The option is missing or grey in the PC | [PC](#the-option-is-grey-in-the-pc) |
| Every option is dead | [Board](#every-option-is-dead) |
| **No board reacts any more, the PC gets no answers** | [Bus](#the-whole-bus-has-stopped) |
| EVAC board has no power, or RP1 does not start | [EVAC power](#evac-board-has-no-power) |
| Cup, X-ray map, line scan | [PCD and BCX](#probe-current-detector-s1-2-on) |

## VENT is refused

Pattern of this interlock: venting works before the first HT READY, and is refused after it.

| Step | Measure | Expected if venting is allowed | If not |
|---|---|---|---|
| 1 | S1-3 | OFF means the ACU never blocks. Look at [EVAC](../../FH-vacuum/EVAC-V2.01/3-troubleshooting.md) | ON: go on |
| 2 | AT16 pin 2 to pin 1 | Near 0 V | About 24 V: channel 1 is open. External unit off, cable, or **shorting plug V-1 missing** |
| 3 | AT16 pin 4 to pin 3 | Near 0 V | About 24 V: channel 2 is open. Shorting plug V-2 missing |
| 4 | AT6 pins 6 to 8 to pins 1 to 3 | +24 V | No +24 V: the relays cannot pull in, although both pins read 0 V |
| 5 | AT20 or AT8 pin 3 to pin 2 | +5 V | Lost after the start: the ACU reads every input as open and blocks venting. (Missing from the start: it finds no option and never blocks.) Regulator board, AC10 |
| 6 | U29 pins 4 (RY3) and 5 (RY4) to AG1 | Low | High with steps 2 to 5 good: relay RY3 or RY4 |
| 7 | Set the kV once more in the PC, wait for HT READY in high vacuum mode | `74 00` on the bus | The release was missed. See below |

**The lock was released, but EVAC still refuses.** The ACU sends a release only at HT READY in high vacuum mode. Go to HV mode and wait for HT READY. If that is impossible, press RESET on the EVAC board. That closes the valves, restarts its self-test **and removes the block for good, even if the unit is locked.** *[E: `real_bus`]*

**The external unit no longer exists:** use the two shorting plugs, or set S1-3 to OFF.

On the bus: `F1 02 74 01 89` is the block, `F1 02 74 00 8A` the release, and EVAC answers `74 04` or `74 02`. A refused VENT gives `64 06`.

## The interlock does not block

| Possible cause | Check |
|---|---|
| The PC program was started after HT READY, or not at all | Normal. The ACU learns nothing before the first kV command |
| EVAC was reset while the unit was locked | Normal for this firmware. Open and close the lock once at HT READY |
| S1-3 OFF | |
| A shorting plug on the channel that the unit should use | Look at VS3 and VS4 |
| Cable shorted | AT16 pin 2 to 1 stays at 0 V with the plug pulled |
| Low vacuum mode | A lock set in low vacuum mode is not sent |

## HT READY does not arrive

| Measure | Expected at HT READY | If not |
|---|---|---|
| Mode | High vacuum. In low vacuum mode the contacts stay open | |
| AT16 pin 5 to 6, power on, external unit unplugged | Connected | Go on |
| Coil of RY1, pin 1 to 10 | +5 V across it | No: the +5 V of AT20 or AT8, U24, U26, TR1, or the ACU has not started. Yes: relay contact |
| Bus | `63 04` from EVAC after the ACU has started | PC started after HT READY: wait for the next one |

**The opposite: the unit sees HT READY although HT is not ready.**

| When | Reason |
|---|---|
| After power-on or START, before the PC program has set the kV | [Known weakness of the board](5-interfaces.md#ht-ready-at16), not a defect. Start the PC program. The contacts must open at the first kV command |
| After the first kV command, before HT READY | U24, U26, TR1, TR2, or a welded contact. AT16 pin 5 to 6 must be open |

## No image, or a strange image

An external device may own the beam.

| Step | Do | Result |
|---|---|---|
| 1 | Change the scan mode once, for example to slow scan and back | Normal picture: a device had the beam. EOS drops external scan at every scan mode change |
| 2 | Unplug the three D-sub plugs CH1 to CH3 | Normal picture within a second: that device holds pin 6 low. A device without power can do this too *[I]* |
| 3 | AT17 pins 2, 3, 4 | About 5 V = no request. Near 0 V with nothing plugged in: U11 on the ES board, or cable AT17–ES4 |
| 4 | Set S1-4 to OFF | The ACU never asks again. If the fault stays, it is not here. See the [scan board](../../CH-scan-generator/README.md) |

**One bright point:** external scan is on, but the device sends no voltage, or CH5 has no cable. Lower the magnification or blank the beam at once.

## External scan does not work

Go down the table and stop at the first wrong value. Let the device hold pin 6 low.

| Step | Measure | Expected | Suspect |
|---|---|---|---|
| 1 | D-sub pin 6 to 10 | Below 0.8 V | The device |
| 2 | AT17 pin 2, 3 or 4 (CH1, 2, 3) | Below 0.8 V | ES board: U10, U11, U12, cable ES1–ES3 or ES4 |
| 3 | Bus | `75 21`, `75 22` or `75 24`, then `75 90` to `92`, `5A 01` | S1-4 OFF, or the ACU has not started |
| 4 | Bus | `5A 04` from EOS, `75 04` from the ACU | EOS or the bus |
| 5 | AT17 pins 6 and 7 | Both low = CH1. Pin 7 high = CH2. Pin 6 high = CH3 | U24 |
| 6 | ES board TP1, TP2 | The device's voltages × 0.5 | U6 and amplifiers on the ES board, ±5 V at ES4 |
| 7 | TP4, TP3 on the AT board | The same | Cable ES5–AT10, U1, U2, U3 |
| 8 | CH5 pins 5 and 3 | The same | Cable AT15–CH5 |
| 9 | BNC VIDEO OUT, into 75 Ω | The same as at DH11 | **AT13 empty,** U4, U11, cable AT21–ES6 |

| Behaviour | Reason |
|---|---|
| It stops when somebody changes the scan mode, and the PC still shows it as on | Normal. Let go and ask again |
| The second device gets nothing after the first stops | Normal. It must let go for 0.5 s and ask again |
| A device asks, `75 21` is on the bus, but no `5A 01` follows | It let go too shortly, or external scan was still ending. Let go for 0.5 s |
| The PC shows an error when switching it on (`75 EF`) | No device asks. The PC cannot start it alone |
| "EXT SCAN UNABLE" in the PC | The same *[PC; I]* |
| Picture is half or twice the size | Gain of the ES board: 0.5 or, before the change of 1997, 1.0 |
| Picture mirrored or turned | Exchange or invert the voltages in the device |

## The option is grey in the PC

The PC software looks for the options only once, about 5 s after it has set the kV.

| Step | Do | Result |
|---|---|---|
| 1 | Close JEOL's software and start it again, with the machine left on | Active: the ACU had announced itself too late |
| 2 | Check the S1 switch of that option, with the power off | |
| 3 | Switch the whole machine off and on, then start the software. (START alone is enough if W2 is fitted *[I]*) | Active: FIS had restarted alone. The ACU does not announce itself twice |
| 4 | Still grey | [Every option is dead](#every-option-is-dead) |

The vent interlock has no button. It works although nothing is shown. *[PC, I]*

## Every option is dead

| Step | Check | Expected | If not |
|---|---|---|---|
| 1 | PC program running and the kV set | | The ACU starts only then. Change the kV once |
| 2 | AT6 pin 10 to 9 | +5 V | Supply or cable |
| 3 | AT20 or AT8, pins 3 and 1 to 2 | +5 V, −5 V | Regulator board, AC10. **Without this +5 V the ACU still runs and answers the version request, but it reads S1 as all OFF and finds no option** *[S: 62, 63, 65; E: inputs all open]* |
| 4 | U44 pin 12 (reset) | High | Reset cable AT4, U41 |
| 5 | LD2 INT in a dark room | A very faint glow after the start | Dark: waiting for 6000, or not running |
| 6 | Bus | The ACU takes its turns: byte `32` is followed by an answer | A single `FA` every 0.11 s: not accepted, or it hears nothing. Cable AT2–CD4, RS485 driver U43 |
| 7 | Bus, after a kV change | `F1 02 74 FF 8B`, `F1 02 75 FF 8A` for the options on S1 | S1, U27 |

A single dead option with the others working: its S1 switch.

## The whole bus has stopped

**If the ACU was found once and then stops answering, no board can send any more.** The PC program loses all boards at once. In the test, 3 seconds after the failure only turn bytes were on the wire. When the ACU came back, the bus went on. *[E: `real_bus`, with FIS V3.14]*

| Test | Result |
|---|---|
| Switch the whole machine off, unplug AT2 (or CD4), start again | Everything else works: AT board, its power or its cable |
| With AT2 unplugged the fault stays | Not the AT board. See the [bus reference](../../../Communication/inter-board-bus/README.md) |

The microscope runs without the AT board, except for the options. Leave S1 and the other cables as they are, but note that **EVAC may get its power through AT6 and AT7.**

## EVAC board has no power

Power for EVAC passes through AT6 and AT7 without any active part. *[S: 61, 65]*

| Measure at AT6, AT7, FH9 | Expected | If not |
|---|---|---|
| Pin 10 to 9 | +5 V | Contact at the plug where it gets lost |
| Pins 6 to 8 to 1 to 3 | +24 V | The same |
| Pins 4 and 5 | The same at all three | RP1 and the DP heater do not start while everything else works |

As a test, plug the A-10 cable straight into FH9. A machine without an ACU is wired this way. *[S: 1, 61; I: the cable may not reach]*

## Probe current detector, S1-2 ON

| Symptom | Measure | Expected | Suspect |
|---|---|---|---|
| Cup does not move | AT18 pin 2 to 1 | Near 0 V after "in", about 24 V after "out" | Right values: the PCD unit. Wrong: U20 or its transistor |
| Cup moves, but the PC waits for ever | AT18 pin 3 to 1 | Near 0 V with the cup in | Position switch or cable. If right: optocoupler, U29 |
| Warning although nobody asked (`73 EF`) | AT18 pin 3 with the plug pulled | About 24 V | 0 V: short on the board. Else the cup's own switch |
| "In" is reported, but the current is wrong | Look at the cup | | `73 04` is sent again on every repeated "in", even if the cup has not arrived |

## X-ray and beam position, S1-1 ON

| Symptom | Measure | Expected | Suspect |
|---|---|---|---|
| No dots | AT9 pin 2 or 4 | TTL pulses | Analyser |
| | TP9 | A pulse per dot | U16. X-RAY CLK at AT11 pin 6 must pulse low, else only one dot appears |
| Line profile flat | AT9 pin 6 or 8 | 0 to 1 V | Ratemeter |
| | TP5 | Follows, −2.5 V to +2.5 V at most | U5, U10, U6 |
| Automatic focus and contrast fail | AT12 | Video when no ratemeter is chosen | Cable AT12–CD11, AT13 |
| Spot at the wrong place | | | Calibration, [SPOT1 and SPOT2](2-operation.md#bcx-x-ray-and-beam-position-s1-1) |
| Spot at the opposite edge near the bottom | | | Firmware bug. Stay above row 464 |
| Beam does not follow at all | TP7 | +2.5 V | Reference of the DACs |
| | TP1, TP2 | Change with the position | U14 (horizontal), U9 (vertical) |

## Faults the firmware cannot see

| Failure | What happens |
|---|---|
| VENT LOCK wiring broken | Looks like a locked unit. Vent blocked, no error |
| VENT LOCK wiring shorted to 0 V | **Interlock lost.** Vent always allowed |
| RY1 or RY2 welded or open | HT READY to the external unit is wrong. Not read back |
| EVAC has forgotten the block | Not noticed |
| EOS has left external scan | Not noticed |
| Cup stuck half way | Nothing sent |
| DAC, analog switch or −5 V failure | Never checked |
| +5 V from AT20 or AT8 lost while running | All inputs read as open: `73 02`, `75 20`, `5A 00`, and at HT READY `74 01`. Looks as if every external unit had been unplugged at once *[S; E]* |
| Its own message was lost because the queue was full | Not noticed. Needs six messages without a turn |
| **One output command lost** by a timing fault, about once in 1,000 commands | Not noticed. **The HT READY contacts can stay closed although HT is no longer ready.** The next command for that output repairs it *[E: `write_race`]* |
| **Send queue broken** by a timing fault, very rare | Commands still work, but the ACU's own messages are wrong or missing, the vent lock included. Often it repairs itself. **In rare cases it stops the whole bus, and HT OFF from the PC does not work: switch HT off with the key first.** Then reset or power-off *([details](4-firmware.md#two-timing-faults))* |
| RS485 lost while running | After 0.11 s of silence it tries to join again. Outputs keep their last state. Inputs still act on its own switches. Waiting messages are sent later *[E: `bus_lost_and_back`]* |

The board has no fault codes and no error LED.
