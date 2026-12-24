# Fuses, parts that age, and replacements

For repair and for ordering spares. Values come from the drawings unless marked. Marks as in the [README](README.md#marks).

> **⚠ Read the value on the fitted part as well.** Boards were changed after the drawing. For F2, F3, F7 and F9 of the main supply the drawing and the manuals disagree. [Use the lower value](../Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit) until it is settled.

## All fuses

| Where | Fuse | Value | Protects |
|---|---|---|---|
| Main supply panel | F2, F3, F4, F7, F8, F9 | [Table](../Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit) | Heater, RP1, LV start, T1, T2, photo recorder |
| PS CTRL board | F1 | 0.5 A, print blurred | Key switch circuit |
| AC | F1 2 A, F2 2 A, F3 0.5 A | | −5, +5, +15 V for scan |
| AC | F4 2 A, F5 2 A, F6 1 A, F7 2 A | | −10, +10, −20, +20 V detector |
| AC | F8 0.8 A | | Mains sync, airlock lamp |
| AC | F9 2 A, F10 0.8 A, F11 2 A, F12 2 A | | +35, −20, +20, +43 V HT |
| AD | F1 to F4, F7 to F10 2 A, F5, F6, F11, F12 3 A | | ±15, ±48, ±6 V |
| AE | F1, F2 0.8 A, F3 to F6 2 A | | Lens board |
| CF | F1 to F4 2 A | | Scan coils |
| FIS panel | F1 8 A, F2 5 A | | PC outlets Q1, Q2 |
| NP | F1 1 A | | SCSI terminator power only |
| LV power box | F1 10 A | | RP2 |
| Motor stage | F1 3 A, F2 5 A, F3 to F10 1.6 A, Z board F3 to F6 1.6 A | | Its supply and motors |
| Photo recorder | F1 to F5 2 A, F6 unclear | | Its supply |

**There is no fuse in the +24 V for the valves.** PS1 has to limit the current itself. *[S: 1, 10, 45]*

**The DP heater fuse F2** carries the heater JEOL lists as 100 V, 600 W for the JSM-6490/5600 (PN 781172900) — about **6 A** steady. Its candidate values, 8 A on the drawing and 10 A in the manual ([table](../Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit)), both sit above that, the 8 A with the least margin. *[JEOL Korea parts board; calc]*

**A blown fuse without a visible fault:** replace it once with the same type and value. If it blows again, unplug the load at the output plug and test again. *[I]*

## Electrolytic capacitors

All are more than 20 years old. The ones that carry ripple or sit near heat go first: *[I]*

| Order | Place | Parts |
|---|---|---|
| 1 | LV power box | LV-box C1 10,000 µF 50 V, C2 6,800 µF 50 V. LV-box C1 can [destroy driver U5 on FH](../Boards/FP-low-vacuum/unit-wiring.md#vv3-overloads-its-driver) |
| 2 | Across valve V8, on its own plug F±6 | V8 capacitor (C1 on sheet 43), 22,000 µF 50 V |
| 3 | AC, AD, AE | [All large ones](../Boards/AA-power-supply/3-regulators.md): 6,800 µF 35 V and 50 V, 3,300 µF 80 V |
| 4 | Switching supplies PS1 to PS5 | Inside the supplies, not on the drawings |
| 5 | BJ, BH | [List](../Boards/BJ-high-voltage/circuits.md#parts-that-age) |
| 6 | Reset delays | BJ C4 47 µF 25 V, FH C19, C20 220 µF 10 V, CD C4 (EOS) and C1 (AUTO) 47 µF 25 V, BJ C47 220 µF 10 V, FP C44 220 µF 10 V, NP C2 47 µF 25 V |
| 7 | CE, CF, CH, DH, CD, NP, FH | 220 µF 10 V, 100 µF 25 V, 220 µF 25 V, 47 µF 100 V, [per board page](../Boards) |
| 8 | FP | C49 220 µF 10 V, C50, C51, C56 100 µF 25 V. C1, C2, C4, C5 4.7 µF 25 V belong to the unused RS-232 socket *[S: 59, 60]* |
| 8 | FH | C1 (gauge signal), C23 (+5 V) 220 µF 10 V, C17 (+24 V) 220 µF 50 V *[S: 45]* |
| 8 | CD | C94 47 µF 25 V (reference), C96, C110, C111 220 µF 10 V *[S: 23]* |
| 9 | NP | C17, C18, C19, C140, C154 220 µF 10 V, C149 22 µF 25 V, C4 to C7 4.7 µF 25 V |
| 10 | AT, only with the accessory option | C38, C39, C42, C43, C49, C50, C55, C95, C97 220 µF 10 V, C70 220 µF 50 V, C72 47 µF 50 V, C105 47 µF 25 V |
| 10 | HJ, operation panel | C22 220 µF 10 V, C16 (reset, the number is blurred and may be C18), C30 47 µF 25 V, C24 to C27 4.7 µF 25 V (RS-232 voltages) |
| 10 | BE, ES, photo recorder, only if fitted | BE C42, C44, C107, C108 220 µF 10 V, six of 10 µF 35 V. ES C19, C20 220 µF 10 V. [Photo recorder](options.md#photo-recorder-prd) |

| Value | How many places | Replace with |
|---|---|---|
| 220 µF 10 V | Every logic board | 220 µF, 16 V or more, 105 °C, low ESR |
| 47 µF 25 V and 50 V, 100 µF 25 V, 220 µF 25 V | Regulator outputs, resets | Same µF, same or higher voltage, 105 °C |
| 47 µF 100 V | CF C19 to C22, AD outputs | Same, 100 V or more |
| 220 µF 50 V | BJ, BH, CE C12 and C9, FH C17 | Same, 63 V |
| 6,800 µF 35 V | AC, AD, AE | Same or up to about 20% larger, 35 V or more, 105 °C |
| 6,800 µF 50 V | AC C27, AE C2 and C4 | Same, 63 V |
| 3,300 µF 80 V | AC C31, AD four | Same, 80 or 100 V |

**Check diameter, height and lead spacing first.** *[I]* A much larger capacitor makes the fuse blow at switch-on. *[I]*

Test before replacing: ripple on the rail with an oscilloscope, or capacitance and ESR with the part out. Do not replace boards full of parts without a sign of trouble. *[I]*

## Relays

| Relay | Type | Where | Fails as |
|---|---|---|---|
| RY1 to RY5 | HE2, 12 V, 24 V or 100 V AC coil | LV-PS, LV box | Burnt contact: pump or a whole half dead |
| RY1, RY2 | HC4DP, 100 V AC. [Not with a 120 V coil](../Research/parts-and-drawings.md#other-relays) | PS CTRL | Key does not hold |
| RY3 | JZ1, 24 V | FH | All valves dead |
| RY1, RY4, RY5 | HD1, 5 V | FH | HT READY, water, SYS ON |
| RY2, RY6 | TQ2, 5 V | FH | SL1, lamp |
| RY4 | H3Y-2 timer, 24 V, set to 3 s. [Successor H3YN-2](../Research/parts-and-drawings.md#other-relays) | LV box | RP2 does not start |
| RY1 to RY10 | HD1, RY5 is DB1, 12 V | BH | HT, range |
| RY1 to RY6 | TQ2, 5 V | CF | One axis 20 to 25% too large in one range, or ringing. [Which one](../Boards/CF-scan-drive/README.md#ranges) |
| PC1 to PC6 | AQZ202, solid state | CF | One axis or both far too small in one range |
| RY1 | TQ2 | CH, DH | Scan speed, picture invert |
| RY1, RY2 (5 V), RY3, RY4 (24 V) | TQ2 | AT, only with the accessory option | HT READY contacts, vent lock *[S: 63]* |
| R51 (a relay, despite its name) | TQ2, 5 V | FP | Needle valve VV6 does not move *[S: 60]* |

## Resistors that run hot

| Part | Value | Board |
|---|---|---|
| R2, R5, R9, R13, R18, R22, R37, R40 (R45, R50 for the airlock) | 2.2 Ω 3 W | FH, in series with valves |
| R53 | 82 Ω 3 W | FH, pump relay coil |
| R16 | 47 Ω 3 W | FH |
| R1, R4, R5, R6 | 3.3 Ω 5 W | CE, lens current. **Accuracy matters: 1% or better** *[I]* |
| R20, R30, R40, R50 | 2.2 Ω 3 W | CE, gun alignment. Same |
| R1, R2 | 5 Ω 5 W | LV box |
| R3 | 24 Ω 30 W | LV box |

## Semiconductors that are hard to get

| Part | Where | What a replacement needs |
|---|---|---|
| TD62308 | FH U1, U3, U5, U11 | 4 low-side drivers, 1.5 A, clamp diodes. TBD62308APG is the maker's successor, [fitted by Filipe](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md#why-the-fh-drivers-overheat-filipes-board) |
| PA45 | CF U1, U2 | ±48 V, several A, same pins. Expensive. Test with the [swap test](../Boards/CF-scan-drive/README.md#the-power-amplifiers) first |
| 2SK405 | CE TR1 to TR3 | N-channel MOSFET. Must conduct fully at about 4 V gate voltage *[I]* |
| TA7272 | CE, CF, FP, BJ | Dual power op amp, ±18 V, 1.2 A peak. No drop-in part found |
| HD6473388CP | CD, FH, BJ, FP, AT | Processor with the program inside. A replacement must be programmed with [the dump](../Firmware/README.md) |
| HD6473308 | HJ, operation panel | The same, with [its own dump](../Firmware/README.md). Before revision D (1998-01-21) the board had an HD6473388 *[S: 80]* |
| HD6473388 U52 | PRD-1, photo recorder | **Not read out:** this project has no copy of its program *[S: 84]* |
| 2SD718, 2SD381, 2SC4467 | AD, BH | 2SC4467 and 2SD718 have the same ratings: 120 V, 8 A, 80 W. Otherwise: same voltage, current, gain and case or better |
| PST518 | FH, CD, AT | Reset chip, [4.2 V for the A type, 4.4 V for the B type](../Research/parts-and-drawings.md#other-amplifiers-and-transistors) |
| PST600, last digits blurred | NP U83 | Reset chip. The letter after the number is not on the drawing, so read the fitted part *[S: 49]* |
| MP8775, AD602, DAC8248, ADV478 | CD, CE, CF, CH, DH, CJ, AT, NP | Buy only the exact part, [or the substitute its maker names](../Research/parts-and-drawings.md#converters-and-filters) |
| BNX002 | AF, FH, BJ, FP, AT, NP, PRD-1 | Filter block, [substitute BNX002-11, last orders by September 2027](../Research/parts-and-drawings.md#converters-and-filters). In an emergency a wire can bridge it for a test *[I]* |
| LDA100-24, LDA50-05, LDA10-05, LDA10-12, LDA150-24 | Supplies | Isolated supply of the same voltage and at least the same current. [Successors](../Research/parts-and-drawings.md#switching-supplies) |
| GAL chips | CD, CH, AT, ES, NM, PRD | [How to copy](../Boards/GALs.md) |
| XC17S40 U29 and U65 | NP | **No copy exists.** [Risk](../Boards/NP-image-memory/image-circuits.md#logic-chips-and-what-happens-if-they-are-lost) |

## Mechanical and vacuum parts on the drawings

| Part | Type | Note |
|---|---|---|
| TH1, water thermostat | E-Z-204 | Closed when cold |
| TH2, DP thermostat | MQT8K60XD, [Matsuo, still made](../Research/parts-and-drawings.md#thermostat-th2-and-the-bias-motors) | Opens at about 60 °C. Order the contact for small currents |
| Bias motors, needle valve motor | TG-01A-RU ([Tsukasa](../Research/parts-and-drawings.md#thermostat-th2-and-the-bias-motors)) and similar, with 10 kΩ pots (22HP10, RA16) | Worn pot track: value jumps |
| Z sensor VR1 | EWS-L7, [a potentiometer on 2 V](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-height-sensor-is-a-potentiometer) | Wrong working distance, automatic focus misses |
| Key switch | KE320 | Carries mains |
| Breakers | NB1 30 A, LV box NB1 15 A | |
| Mains noise filters | GT22001V, 20 A: NF1 and NF2 in the main supply, NF1 in the LV box | [Filters, not breakers](../Research/parts-and-drawings.md#mains-filter-gt-22001v). Shorted: a breaker trips. Open: that half is dead *[I]* |
