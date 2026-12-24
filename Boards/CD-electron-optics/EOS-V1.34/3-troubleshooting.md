# Troubleshooting

EOS reports no faults. A correct reply only proves that EOS received the command and wrote the value to the bus. It does not prove that the lens, coil or detector works. Commands are hexadecimal.

**The EHT supply, the scan amplifiers (±48 V) and the detector supply carry dangerous voltages.** Test points TP1 and TP2 on board CF sit in the ±48 V scan circuit.

## Before power-on

**Filipe's machine: do not switch it on yet.** Three thick green ground wires are missing. *[P: CE, BJ; S: sheet 3; [details](../../../sem-ffy00.md#three-ground-wires-are-missing)]*

With the mains plug out:

1. **Fit the wires** from CE TM2 (W188) and CE TM3 (W254) to the ground bar TM2 in the desk, second screw. Fit the third, from BJ TM2 (W189), to the fourth screw.
2. **Check the ground of the column.** The two thick wires W184 and W185 go from TM10 at the column to TM9 in the desk. Measure from bare metal of the column to TM9. It must be well under 1 Ω. **These two protect you from shock.**
3. Measure from CE TM3 and from CE TM2 to TM2 in the desk. Expect well under 1 Ω.

What the lens board does without its two wires:

| Effect | Why | Status |
|---|---|---|
| The lens currents stay nearly right | Each driver compares the voltage over its sense resistor with a reference on the same board. The missing wires are outside that loop | I |
| Up to about 1.7 A returns through thin wires | Objective 0.95 A, CL1 0.42 A and CL2 0.37 A, plus gun coils. They are left with the 0 V pins of the supply connectors CE3 and CE8, and the path over the jumper from TM2 to TM1 and the mounting screws | C, sheets 28–31 |
| 0 V of CE moves by some tens of millivolts against the other boards | That current in thin wires | I |
| Focus wobble, dynamic focus and AFC alignment can be slightly off, or carry hum | They reach the other boards as plain voltages, on CE6 | I |
| Commands still arrive | The control bus enters CE through optocouplers PC1 to PC6 | S: sheet 28 |
| **A high voltage discharge in the column can destroy parts** | It has no short way to ground from this board | I |

So a lens board that seems to work without the wires proves nothing. Fit them first, then measure.

## Start here

1. Look at LED LD1 (green) on board CD.
2. If it stays dark, go to [EOS is stuck](#eos-is-stuck).
3. If it is lit and blinks off when you change a setting, EOS is running and receives commands. Go to the symptom below.
4. If it is lit but never blinks, no commands arrive. Check the bus and the PC side.

The blink is short, often only a few milliseconds, so use an oscilloscope on U17 pin 37 if you cannot see it.

## EOS is stuck

LD1 stays dark after power-on. Most likely causes, in this order (order is I):

| Cause | Check |
|---|---|
| The RS485 bus does not run | Look for traffic on CD3 pins 2 and 3 at 9600 baud. The FIS CPU does not start the bus until EOS, HT, AUTO (the V50 on this same board) and EVAC answer. See the [FIS notes](../../NM-image-processor/FIS-V1.32/3-troubleshooting.md) |
| No +5 V on CD | Measure it. If the orange LED LD2 lights at all, +5 V is present. The V50 side drives it (sheet 21) |
| No reset or clock | U17 pin 12 must be high. X1 pin 8 must show 19.6608 MHz |
| U2 (ADM485) dead | Traffic on U2 pins 6 and 7 but none on pin 1 |

While EOS is stuck, the ACC reference has never been set and the beam is not blanked. The scan and magnification are already set, unlike in V1.23. EOS repeats message 8901 for ever. If the bus starts later, EOS continues by itself. *[E: `nobus`]*

If the bus fails later, EOS keeps the last settings and LD1 stays lit. It leaves the bus by itself after 0.1 to 0.2 s of silence and needs a new log-in from the FIS CPU. *[E: `buslost`]* *[F: the main loop waits at 40F4; I: consequence]*

**EOS comes back to the bus by itself.** It does not need its own reset. *[tested with the real programs of six boards on a simulated wire: `rejoin_eos` in the [bus tools](../../../Communication/inter-board-bus/tools/)]*

| Interruption | EOS is back after |
|---|---|
| FIS CPU was reset | 7.6 s |
| EOS was reset | 2.7 to 2.9 s |
| Bus cable was out for 0.5 s | 2.4 s |
| Bus cable was out for 3 s, or no power for 3 s | 2.0 s after it returns |
| A contact opened for 0.05 s | 0.2 s |

If EOS stays away longer than about 10 s, look for a fault: supply, clock, bus wiring, or another board that does not answer.

## Measure these eight points first

They tell in a few minutes which board to look at. Set 30 kV on the PC, with the **HT off**. All values are calculated, not measured ([formulas and more tables](6-formulas-and-voltages.md)).

| # | Do | Measure | Expect | If not, suspect |
|---|---|---|---|---|
| 1 | Nothing | CE TP5, TP2 | -2.5 V, +2.5 V | Reference U1 or the ±5 V supply of CE (CE8 pin 3 +5 V, pin 1 -5 V, pin 2 is 0 V) |
| 2 | 30 kV, then 5 kV | CE TP16 | 2.50 V, then 0.99 V | U8 on CE. If CE LED LD1 does not react: cable CD6 to CE9, U11 on CD |
| 3 | 30 kV | CE TP1 | 1.22 V | CL2 driver or coil. It needs only TP16 |
| 4 | Change the probe current | CE TP3 | 0.34 to 1.40 V at 30 kV | U7 or the CL1 driver |
| 5 | Change the focus | CE TP4 | 0.68 V at 48 mm to 1.24 V at 8 mm | U7 or the objective driver |
| 6 | Send 4701 (blank) | CE TP11, TP9 and TP8, TP10 | -1.11 V and +0.72 V | Blanking, or a gun coil driver. PK02132 only |
| 7 | Nothing | CF TP10 | +1.25 V | Reference or supply of CF |
| 8 | Select SEI | DH TP10 | +0.34 V | U22 or the reference of DH |

- **TP right, no effect in the image:** the fault is after the test point. Measure the coil and its plug, power off.
- **TP wrong on one point only:** that DAC channel, its amplifier or its trimmer.
- **All points of one board wrong:** supply, reference, or the cable from CD.
- CE has a green monitor LED (LD1) and CF a red one (LD1). They react when EOS writes to that board. *[S: sheets 28, 32]*

## No image, screen is dark

| Check | Why |
|---|---|
| Is the beam blanked? U17 pin 38 low means EOS blanks it | It should go high 3.0 s after a kV change |
| Pin 38 high but still blanked? | CD1 can blank the beam from outside. See U9 and PC2 on sheet 20 |
| Was 7720 or 7722 sent? | It blanks and **locks**. 4700 then answers 4704 (still blanked). 7721 unlocks, but 4700 must still follow. *[F: 9636, 2B94; E: `blank`]* |
| DH TP2, PMT control voltage | It should follow the contrast setting. It is 0 after the HT board reports HT off (4002), until HT on (4004). If it is 0, check *PMT_ON on DH20. That comes from the HT board, not EOS |
| DH TP9 and TP10 | Brightness and video gain. With the PMT the gain must not change with contrast |
| Image went flat after leaving an option detector signal (4F10 to 4F17)? | [Firmware fault](4-firmware.md#firmware-faults). Change the contrast once |
| No LVSE image at all? | Is there a cable on DH16 (AUX)? There was none in the photo |
| LVSE image dark? | Contrast and brightness go to DH addresses BC and BD, not to the PMT. Is DH latch bit 6 set? It needs 4004 from the HT board, sent when the HT goes on |
| Was the chamber scope just used? | The PC turns the HT off when the scope is switched on. *[W: sem_SetScsMode]* |
| Emission, HT and vacuum | Not EOS. See the [HT](../../BJ-high-voltage/HT-V1.21/README.md) and [EVAC](../../FH-vacuum/) documents |

## Image is out of focus, or cannot be focused

| Symptom | Likely area |
|---|---|
| Wrong at every kV, CE TP16 does not change with kV | ACC reference, U8 on CE. All lenses depend on it |
| TP4 follows the focus control but the image does not | Objective driver or coil, after the DAC |
| TP4 does not follow | DAC U7, the CD6 to CE9 cable, or EOS |
| No working distance shown after power-on | Normal for V1.34. Change the focus once |
| Displayed working distance is wrong but the image is sharp | Objective current differs from the DAC setting, kV is wrong, or the zero value F7C4 is wrong |
| Working distance stuck at 54.1 mm or 3.1 mm | The setting is outside the calculated range. This is a limit, not a measurement. 54.1 mm: the lens is set very weak. 3.1 mm: it is set very strong, **or nearly off** (coarse code below 1125 from 5 kV up). CE TP4 tells which |
| Image keeps moving in and out of focus | Wobbler left on, send 4900. It stops after 2.0 s |
| Image disappears for 3 s at each kV change | Normal |
| Focus drifts slowly after a kV change | Lens hysteresis or temperature (I) |

## Astigmatism

| Symptom | Likely area |
|---|---|
| Stigmator setting changes by itself with kV or focus | Normal. EOS uses its table |
| Correction lost after each power-off | Normal for EOS. The PC side must send the table again. If it does not, look at the PC |
| Control has no effect | CE TP15 and TP17 should follow it |

## Scan and magnification

| Symptom | Likely area |
|---|---|
| A single line, vertical or horizontal | One axis is dead. Fuses F1, F2 (H) or F3, F4 (V) on CF, then U1 or U2 |
| Image size wrong in one magnification range only | One of the solid state relays PC1 to PC6 on CF, or feedback relay RY4 to RY6. Both axes or one, too large or too small: the [table of the CF board](../../CF-scan-drive/README.md#ranges) tells which part |
| Wrong size or position in one range or scan mode only | Missing or bad calibration values for that range or mode |
| Picture width wrong in SLOW3 and photo modes, but right in SLOW1 and SLOW2 | Mains setting (I). Check `[POWERSYNC] FEQ=` in ADJUST.INI on the PC. It needs the CH board's 50/60 Hz line, U49 bit 4 |
| Wrong only in SLOW1 and SLOW2 | EMP mode left on (77D1). The PC offers it only with a LaB6 gun, so this is unlikely with a tungsten filament. Turn off the EMP option on the PC, or send 77D0 and then a scan command |
| Raster suddenly far too big, small or shifted after a scan mode 6, 7 or A | [Firmware fault](4-firmware.md#firmware-faults). Select a normal mode |
| Magnification will not go below a value | Normal. The limit depends on the working distance |
| Image size changes with kV or focus | Correction DAC U14 on CH |
| Everything wrong after power-on, right on an earlier day | Calibration was not sent. EOS starts with mid-scale values |
| Magnification right, but no scan at all | Scan generator CH, or ±48 V |

## The setting is accepted, but the hardware does something else

EOS answers with the value in its memory, not with what it wrote. These are [faults of the program](4-firmware.md#firmware-faults), found in the emulator.

| Symptom | Cause | Test | Repair |
|---|---|---|---|
| **No focus after a kV change or lens reset.** The focus number is normal, CE TP4 is much too low, often about 0 V | A second kV change or lens reset came within about 2 s of an objective reset. The objective DAC stayed at the value it had reached in its ramp | TP4 against the [table](6-formulas-and-voltages.md#objective-focus-code-and-tp4-for-each-working-distance) | Move the focus one step, or reset the objective again |
| **EOS and then the whole bus stop.** The picture stays as it is, or black. The PC gets no answers from any board, and **HT OFF on the PC does nothing** | The image was being moved (joystick) 2 s after the wobbler was switched off. Or, with the wobbler on, the kV was changed or a lens reset while the image was moving. Or the bus was interrupted at such a moment | LD1 stays lit and never blinks. On the bus, FIS calls EOS without end and gets no answer: `FA FB 21 21 FB 22` every 33 ms with FIS V3.14, `FA FB 22` every 23 ms with V1.32 *[E]* | **Get HT off first,** [see below](#ht-is-on-and-the-pc-does-not-answer). **To avoid it: wobbler off, wait 3 s, and only then move the image, change the kV or reset the lenses** |
| The picture stays out of focus after an autofocus coil sweep (4D) was interrupted by moving the image | Both use the same timer. The image shift ends the sweep, and the coil stays where it was, far from its middle | CE TP14 against the formula. 4D02 never came | Start and stop the sweep again, or send the coil value (10) |
| One stigmator, alignment or shift value is clearly off, for no reason | A timer interrupted a write. Rare, and only while the coil sweep, an image shift or a lens ramp (kV change, lens reset) runs | Test point against the formula | Send the same setting again |
| **The PC no longer gets answers from EOS, but the picture still reacts to commands.** On the bus, EOS sends the same old messages again and again | A timer report hit the send queue at the wrong moment. Rare, and most likely about 0.75 s after a focus change | A bus trace: at every turn of 22, a message with no question before it, such as 8D12 04 89 | Wait 5 s, since EOS sometimes recovers in 1 to 2 s. If not, **get HT off first.** If HT OFF on the PC does nothing, [use the key](#ht-is-on-and-the-pc-does-not-answer). Then switch off and on |
| Dynamic focus is shown as on, but only one strip of a tilted specimen is sharp | It was switched on within 2 s of switching the wobbler off, or the wobbler was used after it | CH address 88 is at 11 and the CE latch at 1E, the values for off. On a bus trace: 4900, then 4A01 within 2 s | Switch dynamic focus off and on again |
| Slightly out of focus after the autofocus coil sweep (4D) | The coil stays in its middle, not at its stored value | CE TP14 against the formula | Send the coil value again, or focus |
| Wrong brightness or noise with signal REF after HT off and on | EOS restored the contrast of SEI | DH TP2 against the contrast setting | Move the contrast one step |
| Image black after a kV change | 4701 (blank) was active before or during the change. EOS then never unblanks | U17 pin 38 is low, no 4702 was sent | Unblank from the PC (4700) |

### HT is on, and the PC does not answer

This is from the drawings and not tested on a machine. *[[how it works](../../../Hardware/power-on-and-interlocks.md#switching-ht-off-with-the-key)]*

1. **Key switch to START for 1 to 2 s.** It takes HT READY away in hardware, without the bus, the PC or EOS. It also resets the HT board and EOS.
2. **The PC program then shows "Disconnected !!" and closes.** Press OK. If it stays open, close it.
3. **Before you use it again, untick "Image appears automatically"** in the windows Sample and Gun, before the vacuum is ready. If it is ticked, [HT comes on by itself](../../../Software/5.26/7-controls-and-commands.md) after the pump-down.
4. **If anything is unclear, or before anyone touches the machine: key to OFF, main breaker off, mains plug out.** This is surer, because it takes the supplies of the HT boards away. The high voltage tank stays charged for a while.

START also resets EVAC. The valves close, and the pump-down starts again by itself. **Do not use VENT for this.** It needs the EVAC program, and air enters while the filament is still warm.

### Can fast magnification changes hang the microscope?

The owners of a JSM-5610LV [wrote in 2008](../../../Research/software.md#5-a-jsm-5610lv-that-freezes-with-ht-on) that this froze their microscope, with HT on and no way to switch it off from the PC. **We could not repeat it.** With Filipe's versions of all boards on one simulated wire we sent changes as fast as the FIS board takes them, also mixed with focus, kV, image shift and dynamic focus. *[E: [fast_magnification.py](tools/fast_magnification.py), 120 series]*

- **HT OFF always worked, but late:** after up to 5.8 s, because older commands wait in line before it. If you need HT off at once, do not wait: [key to START](#ht-is-on-and-the-pc-does-not-answer).
- With at least 60 ms between the changes, HT went off within 2.3 s.
- The PC program was not part of this test. The freeze in the paper may have been in the PC, in another version, or one of the [real hangs](4-firmware.md#firmware-faults).

## Settings do nothing

| Check | Why |
|---|---|
| U17 pin 71 high | The V50 owns the outputs. EOS ignores normal commands. It happens during automatic functions. If it stays high, the automatic function hung |
| LD1 blinks but the DAC test point does not change | The I/O bus. Check that board's cable and the driver U11, U21, U33 or U62 on CD |
| One function only | The DAC or driver on that board |
| Chamber scope does nothing | U17 pin 52 should go high after 7901. If it does, follow the wire from there. If there is no wire, EOS does not control the scope |
| Gun shift and tilt do nothing | Lens board PK02137 has no circuit for them |

## Finding the faulty board

EOS writes the same way to all boards, so compare them:

- **One board dead, others good:** the cable, the bus driver on CD, or the board itself.
- **All boards dead, LD1 blinks:** U12, U13, U20, U32 or U50 on CD, or pin 71 high.
- **All boards dead, LD1 dark or steady:** EOS or RS485.

On a board connector, pin A7 (monitor) goes low when EOS addresses that board, A6 is the address strobe and B6 the data strobe. *[S: sheet 20]*
