# AA: low voltage power supply

The LV-PS unit makes the low voltages for the boards of the basic microscope, and switches the mains to the rotary pump, the diffusion pump heater, the PC outlets and the options. Drawing PK02100, sheets 1 to 10.

**Three units have their own supplies:** the [low vacuum box](../FP-low-vacuum/unit-wiring.md), the [motor stage](../../Hardware/options.md#motor-stage-supply) and the [photo recorder](../../Hardware/options.md#photo-recorder-prd). *[S: 58, 76, 90]*

> **⚠ Mains voltage is present inside this unit while the plug is in, even with the key at OFF.** The breaker NB1, the noise filters NF1 and NF2, the PS CTRL board (connector AB3, fuse F1) and switch S1 are live. Several rails store charge: 3300 µF at 80 V in four places on AD and one on AC. Pull the plug, wait, and measure before touching.
>
> **Breaker NB1 is not enough either.** Terminal TM1 stays live, and with it the [low vacuum box](../FP-low-vacuum/unit-wiring.md), which takes its mains from TM1. *[S: 1, 58]*

| Page | Contents |
|---|---|
| [1. Distribution](1-distribution.md) | Mains path, breaker, fuses, relays, every output plug with its pins |
| [2. Control board](2-control-board.md) | How the key switch starts the machine, why it needs START after a power cut, the service switch SVC / NOR |
| [3. Regulators](3-regulators.md) | Boards AC, AD, AE and AF: fuses, 0 V lugs, LEDs, expected voltages, capacitors, [bridge rectifiers](3-regulators.md#if-a-bridge-rectifier-fails) |

## The boards inside

| Mark | Name | Number | Sheet | Job |
|---|---|---|---|---|
| AA | LV-PS | PK02100 | 1–5 | The unit: breaker, noise filters, relays, switching supplies PS1–PS5, transformers T1 and T2 |
| AB | PS CTRL | PK01101 | 6 | Key switch logic, reset |
| AC | RGLTR-1 | PK02102 | 7 | Unregulated rails for detector and HT, small rails for scan, mains sync for the image board |
| AD | RGLTR-2 | PK02103 | 8 | Six separate supplies A–F: ±15, ±48 twice, ±6 twice |
| AE | RGLTR-3 | PK02104 | 9 | Three separate supplies A–C: lens drive |
| AF | PS FILTER | PK02105 | 10 | Filters for the switching supplies, spreads the reset lines |

AD and AE are each cut into separate small boards. Terminus' photo shows six AD boards and three AE boards side by side. *[P: board mapping]*

## Find the fault

First look which half is dead. **The vacuum half and the rest have separate noise filters and relays,** but [one common breaker](1-distribution.md#mains-path), NB1. *[S: 1; I]*

| Seen | Look at |
|---|---|
| Nothing at all, key at START does nothing | Mains, NB1, NF1, F1 on the PS CTRL board, key switch, connector AB1. See [control board](2-control-board.md) |
| The key starts it, but it dies when released from START | Relay RY1 on PS CTRL does not hold: its contact 12–7, or key contact 1–2 |
| **Everything lives except the vacuum board FH** and the pumps | Main relay RY2, connector AB4, then PS1 and PS2 |
| **FH lives, everything else is dead** | **[Service switch S1](2-control-board.md#s1-service-switch) at SVC with the key OFF.** Then NF2, main relays RY3 and RY4, connector AB5 |
| Only the PC outlets are dead | F1 and F2 on the FIS panel (8 A and 5 A), relay RY4. *[S: 48]* |
| CD, BJ, the operation panel dead, but NP lives | PS3 +5 V through filter FL1. See [AF](3-regulators.md#af-filter-board) |
| NP dead, the others live | FL2, TM1 on NP. [AF](3-regulators.md#af-filter-board) |
| **The key does not reset the processors any more** | The +5 V of all three reset lines comes from PS3. No PS3, no reset |
| One analog function missing | The [regulator table](3-regulators.md#which-rail-feeds-what) shows the fuse and the LED |
| It runs, but stops after a short mains dip | Normal. The start latch drops. Turn to START again |
| Vacuum board or pumps run with the key at OFF | S1 at SVC |

None of this has been measured on a real microscope. It comes from the drawings.

## Your mains voltage

T1 and T2 have taps for 95, 100 and 105 V. They are wired to 100 V on the drawing. *[S: 2]* The pump, heater and PC outlets are all the same incoming voltage. **The whole unit is a 100 V machine and needs an external transformer on 115 V or 230 V.** *[I]* Where that transformer is, and its rating, is not in these drawings.
