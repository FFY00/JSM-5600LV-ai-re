# Filipe's SEM (FFY00)

What is known about Filipe's own microscope. In this project it is called **FFY00**. Last updated 2026-12-23. **Unknown** means nobody has checked yet, so please fill it in when you do.

Photos of its boards are in `Documentation/Board Close-ups (FFY00)`. What they show is in [sem-ffy00-photos.md](sem-ffy00-photos.md). See also the [parts list](sem-ffy00-parts.md), the [history](sem-ffy00-history.md) and the [manuals](Documents/manuals.md). The photos in `Board Close-ups (terminus)` show another microscope.

## Machine

| Item | Value | Where it comes from |
|---|---|---|
| Model | **JSM-5600LV** | JEOL's label on the console, photo from Filipe, 2026-12-23 |
| Built | 2001, probably January | Label "2001 1" next to it. *The meaning of the 1 is inferred* |
| Serial number | Known, left out here because this repository is public | The same label |
| Low vacuum (LV) parts | Fitted, inferred | Video of 2022-12-11: the lights for RP2 and VV5, which only LV machines have, come on, and connector FH12 is wired. An LV firmware chip was dumped too |
| PC software | 5.26. In 2002 it was [4.04](Software/4.04/README.md) | Filipe, 2026-12-23. Disk backups of 2002 |
| **Own adjustment values** | From December 2000, February and March 2002. **The floppy and both disk backups are from this microscope:** the number on the floppy matches JEOL's label. For comparing, do not restore them yet | [Adjustment values 2002](sem-ffy00-adjustment-2002.md) |
| Operation panel (OKB option) | Has its board (HJ), inferred | Filipe dumped its chip |
| ACU board (AT, chip U44) | Missing. No sign that it was ever fitted: CD4, CH5 and CH14 are empty | Filipe, and [photos](sem-ffy00-photos.md#other-boards) |
| **FIS CPU board (NM)** | **Not fitted. The NP board, PP02183-1, does its job** | Filipe, and [photos](sem-ffy00-photos.md#there-is-no-nm-board) |
| Lens board (CE) | PP02132-2, the one with electronic gun alignment | [Photo](sem-ffy00-photos.md#boards) |
| Motor stage | Not fitted in 2002, its setting was OFF. Now has the Deben [driver boards](Boards/EF-motor-stage/README.md), EF PP02146-2 and EH PP02147-1. The link on EH is set to Z, so an XYZ stage is expected. **The motors are fitted** (Filipe, 2026-12-23), which axes is not confirmed. The boards were built in or after November 2004 | Photo, [history](sem-ffy00-history.md#about-2004-or-2005-a-large-upgrade) |

## Firmware

Versions as given by Filipe on 2026-12-23. The labels in the photos confirm all of them except OKB, which was not photographed. "Stored inside" means the program itself reports the same version.

| Board and chip | Version | Checked | Dump | Documentation |
|---|---|---|---|---|
| EOS, CD U17 | V1.34 | Stored inside, 2001-10-26 | No fault found, one read only | [EOS V1.34](Boards/CD-electron-optics/EOS-V1.34/README.md) |
| EVAC, FH U16 | V2.07 | Stored inside, 2001-04-10 | **Bad: half of the program is missing in both reads. The chip must be read again** | [EVAC V2.07](Boards/FH-vacuum/EVAC-V2.07/README.md) |
| HT, BJ U21 | V1.21 | Stored inside, 2001-02-20 | No fault found, one read only | [HT V1.21](Boards/BJ-high-voltage/HT-V1.21/README.md) |
| LV, FP U9 | V1.07 | Stored inside, 2001-02-09 | No fault found, one read only | [LV V1.07](Boards/FP-low-vacuum/LV-V1.07/README.md) |
| OKB, HJ U6 | V1.02 | Answers `102` and `971202` when asked | No fault found, one read only | [OKB V1.02](Boards/HJ-operation-panel/OKB-V1.02/README.md) |
| **FIS, NP U20 and U21** | **V3.14** | Label, and stored inside, 2001-11-28 | No fault found. Complete, and the program half was read twice with the same result | [FIS V3.14](Boards/NP-image-memory/FIS-V3.14/README.md). The older [V1.32](Boards/NM-image-processor/FIS-V1.32/README.md) is for other hardware |
| **V50-AUTO, CD U22 and U23** | **V2.05** | Label, and its answer to a version request (2.05, 2002-08-05). An old text inside says 2.03 | Complete, one read only: [U22](Firmware/FFY00/CD/V50-AUTO-CD-U22-V2.05-TR0105-002.bin), [U23](Firmware/FFY00/CD/V50-AUTO-CD-U23-V2.05-TR0105-002.bin). The first 37 bytes of U23 are doubtful, text only | [V50-AUTO V2.05](Boards/CD-electron-optics/V50-AUTO-V2.05/README.md) |
| Motor stage, EF IC4 | JV4.01 | Label | No fault found, one read only: [JV4.01](Firmware/FFY00/EF/JV4.01-EF-IC4.bin) | [Stage JV4.01](Boards/EF-motor-stage/STAGE-JV4.01/README.md) |

Tables and logic chips are in the [list of labels](sem-ffy00-photos.md#programmed-chips). CD U65 and U75, NP U33 to U36, the font U70 and the logic chips CH U29, U34 and U35 have been dumped from this machine, the others have not. Other microscopes are in [compatibility.md](compatibility.md).

## DIP switch S2 on the FH board

| Date | ON | OFF | Source |
|---|---|---|---|
| 2022-12-11 | 1, 5, 7 | 6 (2, 3, 4 and 8 not recorded) | Filipe's video |
| 2026-12-23 | 1, 5, 6, 7 | 2, 3, 4, 8 | [Filipe's photo](Boards/FH-vacuum/EVAC-V2.01/dip-switch-filipe-2026-12-23.png) |
| **2026-12-23, later, 11:52** | **1, 7** | 2, 3, 4, 5, 6, 8 | [Close-up](sem-ffy00-photos/fh-s2.jpg). This is the advised setting |

Add a row whenever they are changed.

## Current state: does not pump down

- **What happens:** in the video of 2022-12-11 the machine shuts itself down about 10.5 s after it starts. On 2026-12-23 Filipe said it has been a while since they last tried, so today's behaviour is unknown.
- **Most likely cause, not confirmed:** fault 37. S2-5 tells the firmware that an airlock is fitted. It switches on airlock valve VS2, senses no current and stops. The timing matches firmware V2.01 in the emulator. V2.07 has fault 37 too, but the code that would prove the match is in the missing half of the dump.
- **S2 has been corrected.** 5 and 6 are now OFF, so by the analysis of V2.01 neither fault 37 nor fault 0A should come back. Not known whether a pump-down was tried since.
- **S2-6 was on as well for a time.** In V2.01, 1 and 6 together stop the machine at 10 s with fault 0A. Not confirmed for V2.07.
- **The airlock connector was empty in the video.** FH11, where VS1 and VS2 connect, shows bare pins and no plug. That fits fault 37 and suggests there is no airlock. **It is still empty in the photo of 2026-12-23.**

![FH11 at the left edge without a plug, next to FH12 with its cable](sem-ffy00-fh11-2022.png)

*Frame from Filipe's video, brightened. FH11 is at the left edge, identified by its place next to FH12.*

Details: [the 2022 case](Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#case-the-2022-failed-pump-down) and [what holds for V2.07](Boards/FH-vacuum/EVAC-V2.07/README.md#does-the-switch-advice-hold).

**The valve drivers on FH were replaced after the video. R53 and three valve resistors have browned.** Before the next attempt, [measure those resistors and the valve coils](sem-ffy00-photos.md#the-valve-drivers-were-replaced-after-the-video).

**In the video the relays or valves click and at least one pump seems to run.** [Lamp and sound times](sem-ffy00-history.md#the-video-of-2022-12-11).

## Three ground wires are missing

**Put these back before the machine is switched on again.** Three thick green wires (5.5 mm²) should connect the column boards to the ground bar TM2 in the desk's power unit. In the photos of 2026-12-23 the screws are there, the wires are not.

| Point in the picture | Wire, and its label at the board | Board | Screw on TM2 in the desk, from the left | Terminus' machine |
|---|---|---|---|---|
| 1 | W189, H-TM2 | BJ, high voltage, TM2, printed "GND(+5V)" | 4th, together with W187 | Fitted |
| 2 | W188, L-TM2 | CE, lens, TM2. Only the short jumper to TM1 is there | 2nd | Fitted |
| 3 | W254, L-TM3 | CE, lens, TM3, "GND" on sheet 28. **It is the 0 V of the board's supplies and logic,** not a shield | 2nd, together with W188 | Fitted |

![Left: Filipe's column boards without the three wires. Right: terminus' boards with them](sem-ffy00-photos/missing-grounds.jpg)

- **Drawing:** sheet 3 (PDF page 6). It says to leave the 3rd and 5th screw of TM2 empty.
- **A third JSM-5600LV has them too,** at least the one at BJ TM2. Its photos show how such a wire is fixed. [Read from a video](Research/owners-and-repairs.md#a-jsm-5600lv-that-never-pumped-down)
- **The manual warns of electric shock** if ground wires are removed. *[Safety precautions]*
- **The other ground wires that sheet 3 draws at the photographed boards are there:** BJ to the oil tank, BJ to DH, and the wires at CF, CH and NP.
- **TM3 on the CD board is empty, and that need not be a fault.** Terminus' machine has two thick green wires there, but sheet 3 draws none, and the two machines have different image boards. *[S: 3; P; reason I]* [Details](Hardware/grounding.md#unclear-on-the-drawings)
- **Probably removed for transport, inferred.** The cable list `JSM-5600LV-Connections-guide.png` of 2022-10-14 names "TM2 (Ground)" three times among the cables between desk and microscope. It fits this machine: NP5, NM7, CD11 and CD12 are used here and empty at terminus.
- **What it can cause:** without them, the return currents of these boards have to go through the thin 0 V wires of the supply cables. The lens board CE has the larger currents, so noise or wrong lens currents are possible there. *[inferred]* For BJ, wrong readings are unlikely, but [a discharge can disturb it more easily](Boards/BJ-high-voltage/HT-V1.21/1-hardware.md#what-the-missing-wire-does). No link to the failed pump-down is known: FH has no such wire on the drawing. Whether they were already missing in the 2022 video cannot be seen.
- **Check the other end too.** The same list names TM10, the ground bar of the column. Sheet 3 shows two thick wires (14 mm², W184 and W185) from it to TM9 in the desk. **These two protect you from shock, so check them first.** At least two thick green and yellow wires with printing hang behind the desk, like the ones on terminus' column. They may be these two, or W186 and W187, which run from TM9 to TM2 inside the desk. **Which they are, and whether they are screwed down, cannot be seen.** Measure from bare metal of the column to TM9 with the mains plug out, and expect well under 1 Ω.

![Left and middle: thick green and yellow wires behind Filipe's desk. Right: the wires at terminus' column](sem-ffy00-photos/column-ground-wires.jpg)

## Still to check

| Question | How | Answer |
|---|---|---|
| Is a specimen airlock fitted? | Look for one on the chamber | Probably not: FH11 is empty |
| Which lens board (CE) is fitted? | Number printed on it. The schematics show two versions, 02132 and 02137 | PP02132-2 |
| When were U1, U3 and U5 on FH replaced, and why? | Ask Filipe | After the video of 2022-12-11, which [still shows the old chips](sem-ffy00-photos.md#the-valve-drivers-were-replaced-after-the-video). Why: unknown |
| Where are the three ground wires to BJ and CE? | Look in the desk at TM2, and at both ends of the cable bundle | |
| Are the two thick wires between TM10 and TM9 screwed down at both ends? | Look at both ground bars, or measure | Wires of that kind are in a photo, but not their ends |
| Has a pump-down been tried with only S2-1 and S2-7 ON? | Ask Filipe | |
| Is R53 on FH still 82 Ω? | Measure, power off, FH9 unplugged | |
| Are the V4 and VV1 position switches two-wire? | S2-7 is on, which means two-wire. Count the wires at the switches | |
| Which model does the PC software name? With anything but JSM-5600, gun alignment adjusts only the filament. [Why](Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-model-name-in-the-pc-decides) | `sem.ini` in the Windows folder, section `[System]`, line `Type` | In 2002 it was `JSM-5600`. Today's PC: not checked |
| Voltages at TP1, TP2 and TP3 on FH | Measure once the machine pumps down | |

## Known firmware problems on this machine

Found in the firmware and the emulator, never seen on the machine.

- **HT V1.21:** the filament command can stay at maximum after HT OFF. With HT off the filament should still get no power, because its supply depends on the detector supply *[inferred from the drawings, not measured]*. At the next HT ON it then gets full power for up to about 2.5 s, which can shorten its life. After lowering the filament or the kV, or after an automatic gun function, **wait 3 seconds before HT OFF or VENT, and treat the filament as hot.** [Details](Boards/BJ-high-voltage/HT-V1.21/3-troubleshooting.md#filament-stays-at-maximum-after-ht-off)
- **V50-AUTO V2.05:** automatic functions always report "finished", also when they did nothing. If the end-of-sampling signal is missing, it hangs and then blocks the bus. [Details](Boards/CD-electron-optics/V50-AUTO-V2.05/3-troubleshooting.md)
- **LV V1.07:** in automatic, once settled, the pressure display shows the target and not the gauge. Use manual control to see the real reading. [Details](Boards/FP-low-vacuum/LV-V1.07/README.md#key-findings)
- **LV V1.07:** the search for the needle valve's position never runs at power-on. The needle is driven to its lowest position instead. [Details](Boards/FP-low-vacuum/LV-V1.07/2-operation.md#why-the-search-does-not-run)
