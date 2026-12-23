# Connecting equipment

How each interface works electrically and in time, so that you can connect or build your own. Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

> **Nothing here has been measured.** The drawing is a poor scan with later changes by hand. Before you connect anything, check each pin with a meter against this page. The three grounds (digital, analog, +24 V) are separate ([which lug is which](../../../Hardware/grounding.md#which-lug-is-0-v-and-which-is-the-shield)): use the ground pin named with each signal, and do not join them in your device. **Switch off and unplug the mains before plugging or unplugging any cable.** AT6, AT7, AT8, AT16, AT18 and AT19 carry supply voltages, up to +24 V.

**Which part do you want?**

| You want to | Use | Needs an AT board? |
|---|---|---|
| Stop venting while your equipment needs vacuum | [VENT LOCK](#vent-lock-at16) | Yes |
| Know when the vacuum is good and HT is allowed | [HT READY](#ht-ready-at16) | Yes |
| Move the beam with your own generator | [External scan](#external-scan) | Yes, with an ES board. [Without them](#without-an-at-board) it is possible, but by hand |
| Record images with your own digitiser, scan from the microscope | [Scan and video outputs](#record-images-without-an-at-board) | **No** |
| Measure beam current with a motor driven cup | [PCD](#probe-current-detector-at18) | Yes |
| Bring X-ray pulses or a ratemeter into the picture | [BCX](#x-ray-and-ratemeter-inputs-at9) | Yes |

## VENT LOCK, AT16

**A closed contact between the two pins allows venting. An open contact blocks it.** So a broken cable or a device without power blocks venting, which is the safe side. *[S: 63; F: 337A–33AA]*

| AT16 pin | Function | Round plug on cable 5600-VSITF *[S: PK02340]* |
|---|---|---|
| 1 (0 V), 2 | VENT LOCK CH1 | VS3, RM12R2S: pin 1, pin 2 |
| 3 (0 V), 4 | VENT LOCK CH2 | VS4, RM12R2S: pin 1, pin 2 |

| Property | Value |
|---|---|
| Your side | A floating relay contact, or an open collector to pin 1 or 3 |
| Current through the contact | About 8 mA, the coil of a 24 V relay TQ2-24V *[I: from the relay type]* |
| Open voltage | About +24 V |
| Reaction | 0.05 to 0.075 s to the ACU, then the message to EVAC. *[E: `input_bounce`]* |
| Pulses shorter than about 50 ms | Ignored |

**Both channels must be closed.** JEOL supplies two shorting plugs, V-1 and V-2 (RM12P2PH, pins 1 and 2 joined), for channels that are not used. Without the plug, venting is blocked. *[S: PK02340]*

**This is not a safety interlock you can rely on alone.** The block is only a message to EVAC, and there are ways to lose it:

| Case | Result |
|---|---|
| Until the PC program has set the kV | The ACU is not running. No block |
| PC program started after HT READY | No block until HT READY is reported again *[E: `real_bus`]* |
| EVAC is reset or restarts alone | **The block is forgotten, and not sent again** at the next HT READY. Only a change of the lock input sends it again *[E: `evac_restarts_alone`, `real_bus`]* |
| Low vacuum mode | A change is not sent before HT READY in high vacuum mode |
| The lock is set before HT READY | Not blocked yet |

If your detector can be damaged by air, give it a second protection of its own.

## HT READY, AT16

Two change-over contacts without voltage (relays RY1 and RY2, TQ2-5V). *[S: 63; F: 3C1A]*

| AT16 pin | Function | Round plug *[S: PK02340]* |
|---|---|---|
| 5 | CH1 common | VS1, RM12R3P: pin 1 |
| 6 | CH1, **connected to common at HT READY** | pin 2 |
| 7 | CH1, open at HT READY | pin 3 |
| 8, 9, 10 | CH2, the same order | VS2: pins 1, 2, 3 |

> **⚠ Do not trust this contact between power-on and the first kV command of the PC program.** The ACU does not set the relays before then, and the latch that drives them (U24) has no reset. **The contact can show "ready" by chance, with air in the chamber.** After a reset with the power on (START), it can keep an old "ready". *[S: 63; F: 30E4, 3142; E: `ht_relays_before_start`; I: chance at power-on]*
>
> **It can also stay closed after HT READY has ended.** A [timing fault](4-firmware.md#two-timing-faults) loses about one relay command in 1,500. *[E: `write_race`]*
>
> It can also stay at "ready" if the ACU stops, or loses the bus, while it is closed. **Never let this contact alone switch on a detector's high voltage or open its window.** Add a vacuum gauge of your own, or a switch that the operator sets only after the PC program has started and HT READY has come once.

| It means, after the first kV command | It does not mean |
|---|---|
| EVAC reported state 4, HT READY, in high vacuum mode | That the high voltage is on |

- In low vacuum mode the contact stays open. If low vacuum mode is chosen while it is closed, it stays closed until the next report. *[E: `ht_relays`]*
- With the board without power, the contact is in the "not ready" position.
- Keep the load small: a logic input or a small relay. The relay type is rated for about 1 A at 30 V DC. *[I]*

## External scan

A device pulls one line low and then moves the beam with two voltages. It gets the detector signal back. *[M: 2-34; S: 64, 74, 75; F: 347A–34D8]*

**Connectors at the rear, ES board:** three 15-pin D-sub sockets (CH1 to CH3) and three BNC sockets (CH1 to CH3 VIDEO OUT).

| D-sub pin | Signal | What to connect |
|---|---|---|
| 1 | HOR | Horizontal voltage |
| 2 | VERT | Vertical voltage |
| 9 | Shields | Shields of both signals, and signal ground |
| 6 | EXT SCAN ENA | **Low = request.** TTL output, open collector or a contact to pin 10 |
| 10 | Ground of pin 6 | |

| Signal | Value |
|---|---|
| Scan input | Difference amplifier between pin 1 or 2 and pin 9, about 10 kΩ. The clamping diodes sit behind the input resistors, so ±10 V does no harm *[C]* |
| Gain, ES input to beam | 0.5. The drawing first had 1.0. Note A changed it on 1997-09-24 |
| Full picture, horizontal | About ±4.5 V *[C]* |
| Full picture, vertical | About ±5.1 V *[C]*. A generator limited to ±5 V misses about 5 rows at the top and bottom |
| If your board has the older gain of 1.0 | Half of these voltages |
| Direction | Positive = right, positive = down *[I]* |
| EXT SCAN ENA | 10 kΩ to +5 V, so 0.5 mA to ground |
| Request to answer | The ACU's own switch follows after 0.05 to 0.075 s *[E: `input_bounce`]*. EOS answers 0.22 to 0.25 s after the request, and 0.16 to 0.21 s after the release *[E: `real_bus`, 12 requests]*. **Wait 0.5 s before you use the picture** |
| **Shortest pause between two requests** | **0.5 s.** A device that lets go for only about 0.1 s can be locked out: it asks again before EOS has confirmed the end, and the ACU ignores it. In the test 100 ms failed 5 of 5 times, 150 ms 1 of 5, 200 ms and more never. 50 ms is not seen as a release at all *[E: `real_bus`]* |
| Video out | 75 Ω. Into 75 Ω the signal is the same size and polarity as at DH11. Into a high resistance it is twice as large |

**Rules of the firmware:**

1. The first device to ask gets the beam. If several ask at the same moment, the lowest channel wins.
2. When it lets go, external scan ends. **A second device that is still asking gets nothing.** It must let go and ask again. In 96 of the 243 tested orders, somebody was left waiting. *[E: `esitf_all_orders`]*
3. **Any change of the scan mode at the microscope ends external scan without telling the ACU or your device.** TV, slow scan, photo, and focus aid all do this. The PC and the ACU still show it as on. Release the line for 0.5 s and pull it low again, or send 7501. *[E: `real_bus`; EOS V1.23 and V1.34 tested]*
4. The magnification still counts. ±4.5 V is always the full picture width at the set magnification.
5. External scan does not switch on a beam that is blanked.

**While your device holds the line, a voltage that stays constant parks the beam on one point.** This can burn the specimen. Return to your start corner with the beam blanked, or let the line go.

**A minimal device:** a two-channel output of ±5 V or a little more, one digital output through a transistor (collector to pin 6, emitter to pin 10), and one analog input with a 75 Ω resistor at the BNC. Set the voltage, wait for the beam and amplifiers to settle, then read the video. The settling time is not known. Start slowly, at about 20 µs per pixel, and look for a shift at the left edge.

### Levels inside, at AT15 and CH5

| Point | Full picture |
|---|---|
| AT15 pin 5, TP4: horizontal | About ±2.23 V, 7.0 mV per pixel of 640 |
| AT15 pin 3, TP3: vertical | About ±2.54 V, 10.6 mV per pixel of 480 |

*[C: from the BCX area formula and R33–R41]*

## Without an AT board

This applies to Filipe's machine.

### Record images without an AT board

The scan board has a free output of the scan voltages, and the video board has a free video output. A digitiser with three inputs can record the picture while the microscope scans normally. Nothing in the microscope has to change. *[S: 37, 39]*

| Socket | Pins | Signal |
|---|---|---|
| CH4 | 5 horizontal, 3 vertical, 4 and 2 ground, 1 guard | The scan the beam follows, through 470 Ω. Use an input of 100 kΩ or more. Test points TP6 and TP7 |
| DH11 | 3 signal, 1 ground | Video, 75 Ω. The same gain as the output to the EOS board. Test point TP12 |

Both sockets are free in Filipe's photos. *[P]* The horizontal voltage at CH4 is about ±2 to ±3 V. The vertical one is weaker than at CH5 by a factor of 0.69 (4.42 kΩ and 10 kΩ). *[S: 37; I: size]* Measure both first.

### Drive the beam without an AT board

CH5 on the scan board takes external scan voltages directly. This is where AT15 would be plugged in. *[S: 37]*

| Item | Value |
|---|---|
| CH5 pins | 5 horizontal, 3 vertical, 4 and 2 ground, 1 guard |
| Input | 1 kΩ to ground, clamped at ±5 V. The source must deliver about 3 mA |
| Full picture | The levels in the table above |
| Switch on | Message `5A 01` on the bus. EOS answers `5A 04` |
| Switch off | `5A 00`, or any scan mode change |

The message can come from the PC, with the general function `sem_SendTestCom` of the PC library or [your own program](../../../Communication/pc-to-hardware/README.md). **Send only 00 or 01.** Other values after 5A write leftover data into the scan board. *[E: EOS V1.23 and V1.34]* If nothing is connected to CH5, the beam stops at one point.

## Probe current detector, AT18

One output to move the cup, one input to see it. *[S: 63; F: 3194, 32FA]*

| Pin | Function |
|---|---|
| 1 | 0 V |
| 2 | Drive, open collector (C1815), 10 kΩ to +24 V. **Low = cup in.** Not defined between power-on and the first kV command, so the cup may move in *[S; I]* |
| 3 | Sense. Pull to 0 V when the cup is in. About 2.3 mA (LED of an optocoupler through 10 kΩ from +24 V) |
| 4 | +24 V |

- Load on pin 2: keep it below 50 mA. For a valve or motor use a relay with its own diode. *[I: from the transistor type]*
- The ACU does not check the time. Your device must return a true position signal. In the older JSM-5800 circuit the sense line showed only the command or the button, not the cup. *[S: 73]*
- If the cup may also be moved by hand, just pull pin 3 low. The ACU reports 7314.

## Current meter switch, AT19

Drawn for the kit 5600-ACT, PK02631. The firmware and sheet 61 call it DMASW. *[S: 61, 63]*

| Pin | Function |
|---|---|
| 1, 2 | 0 V |
| 3 | Drive, open collector, 10 kΩ to +24 V |
| 4 | +24 V |

**Low = holder to the meter, high = holder to ground.** The line starts high, so the meter would show nothing until 7600 is sent. *[I: from the relay board of the JSM-5800, sheets 72 and 73. Its plug EK8 has +24 V, the line and 0 V on the same pins. High pulls in RY5, which releases RY3 (meter) and closes RY4 to pin 1. On AT19 pin 1 is 0 V. The 5600 drawing PK02631 is not in the book]* If the PCD option is on too, the line goes low when the cup arrives and high when it leaves. The PC program has no button for it.

## X-ray and ratemeter inputs, AT9

Panel 5600-BCX, four BNC sockets. *[S: 64, 67]*

| BNC | AT9 pin | Input |
|---|---|---|
| BX1, BX2 | 2, 4 | X-ray pulses 1 and 2. TTL, 10 kΩ to +5 V. **Each rising edge gives one dot** |
| BX3, BX4 | 6, 8 | Ratemeter 1 and 2, 0 to +1 V, about 6 kΩ |

| Signal | Goes to | Detail |
|---|---|---|
| X-ray dot | AT11 pin 8, to the FIS board NP4 | A flip-flop keeps the pulse until the FIS board clears it with X-RAY CLK (AT11 pin 6, low). So at most one dot per pixel |
| Ratemeter | AT12, to the EOS board CD11 | 0 to 1 V becomes about ±1.25 V, then × 2, through 75 Ω. It replaces the video for the automatic functions and the line display |

A pulse shorter than the logic needs may be missed. 50 ns or longer is safe. *[I: HC and LS logic]*

**With this option the cable from DH13 to CD11 is removed.** AT12 takes its place and passes the video on. *[S: 68]*

## RS485 bus, AT2 and AT3

9600 baud, 8N1. Pin 3 = B, pin 2 = A (ADM485), pin 1 = digital 0 V. *[S: 62]* AT3 is a second socket for one more board. See the [bus reference](../../../Communication/inter-board-bus/README.md). A device of your own should only listen, unless it follows the turn rules.

## Expansion bus, AT1

34 pins, prepared for a further board and never used by firmware V1.08. A board there would need other firmware. *[S: 62, 65; F]*

| Pins | Signal |
|---|---|
| A13 | INT0. **Leave open:** the firmware sets this MCU pin as an output |
| B12 to A9 | EXT_IN7 to EXT_IN0 |
| A7 | EXT_CD |
| B6, A6, B5 | Address strobe, write, read |
| A5 to B1 | Address and output data |
| B17 | +24 V |
| B16, A16 / B14, A14 | +5 V analog / −5 V analog |
| B8 | +5 V |

## Building your own ACU

The ACU is a small device: a bus node with address 32, a few inputs and relays. A modern microcontroller with an RS485 driver could replace it, if it follows the [protocol](../../../Communication/inter-board-bus/2-protocol.md).

| Must do | Detail |
|---|---|
| Join the bus | Answer as address 32 and pass the turn on every time. **If it stops after it was found once, the whole bus stops** until it is back *[E: `real_bus`]* |
| Announce itself | After 6000 from EOS: 74FF for the vent interlock, 75FF and 7520 for external scan. The PC software reads this once, about 5 s after the kV. **Better than JEOL's:** announce again when FIS has restarted |
| Vent lock | 7401 to block, 7400 to allow. EVAC answers 7404 and 7402. **Better than JEOL's:** send it again whenever EVAC sends 6300, its restart message |
| External scan | 5A01 and 5A00 to EOS. **Better than JEOL's:** treat 4Bxx from anybody as "external scan has ended" |
| Not needed | BCX, PCD and DMASW, unless wanted. Nothing waits for them |

A repair of the original is also simple in parts: everything except the four GALs, the DACs and the programmed MCU is standard logic. The program and the GAL equations are in this project.
