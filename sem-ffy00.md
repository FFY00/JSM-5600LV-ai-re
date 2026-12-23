# Filipe's SEM (FFY00)

What is known about Filipe's own microscope. In this project it is called **FFY00**. Last updated 2026-12-23. **Unknown** means nobody has checked yet, so please fill it in when you do.

The board photos in `Documentation/Board Close-ups (terminus)` show another microscope and were not used here.

## Machine

| Item | Value | Where it comes from |
|---|---|---|
| Model | JSM-5600LV, not confirmed | Name of Filipe's video, `JSM-5600LV-failed-evac.mp4`. Check the type plate |
| Serial number | **Unknown** | |
| Low vacuum (LV) parts | Fitted, inferred | Video of 2022-12-11: the lights for RP2 and VV5, which only LV machines have, come on, and connector FH12 is wired. An LV firmware chip was dumped too |
| PC software | 5.26 | Filipe, 2026-12-23 |
| Operation panel (OKB option) | Has its board (HJ), inferred | Filipe dumped its chip |
| ACU board (AT, chip U44) | Missing. Not known whether it was removed or never fitted | Filipe, 2026-12-23 |

## Firmware

Versions as given by Filipe on 2026-12-23. "Stored inside" means the program itself reports the same version.

| Board and chip | Version | Checked | Dump | Documentation |
|---|---|---|---|---|
| EOS, CD U17 | V1.34 | Stored inside, 2001-10-26 | No fault found, one read only | being written |
| EVAC, FH U16 | V2.07 | Stored inside, 2001-04-10 | **Bad: half of the program is missing in both reads. The chip must be read again** | [EVAC V2.07](Boards/FH-vacuum/EVAC-V2.07/README.md) |
| HT, BJ U21 | V1.21 | Stored inside, 2001-02-20 | No fault found, one read only | [HT V1.21](Boards/BJ-high-voltage/HT-V1.21/README.md) |
| LV, FP U9 | V1.07 | Stored inside, 2001-02-09 | No fault found, one read only | [LV V1.07](Boards/FP-low-vacuum/LV-V1.07/README.md) |
| OKB, HJ U6 | V1.02 | No version found inside | No fault found, one read only | being written |

Other chips (V50-AUTO, FIS CPU, tables, logic chips): **unknown**, not dumped from this machine. Other microscopes are in [compatibility.md](compatibility.md).

## DIP switch S2 on the FH board

| Date | ON | OFF | Source |
|---|---|---|---|
| 2022-12-11 | 1, 5, 7 | 6 (2, 3, 4 and 8 not recorded) | Filipe's video |
| 2026-12-23 | 1, 5, 6, 7 | 2, 3, 4, 8 | [Filipe's photo](Boards/FH-vacuum/EVAC-V2.01/dip-switch-filipe-2026-12-23.png) |

Add a row whenever they are changed.

## Current state: does not pump down

- **What happens:** in the video of 2022-12-11 the machine shuts itself down about 10.5 s after it starts. On 2026-12-23 Filipe said it has been a while since they last tried, so today's behaviour is unknown.
- **Most likely cause, not confirmed:** fault 37. S2-5 tells the firmware that an airlock is fitted. It switches on airlock valve VS2, senses no current and stops. The timing matches firmware V2.01 in the emulator. V2.07 has fault 37 too, but the code that would prove the match is in the missing half of the dump.
- **S2-6 is now on as well.** In V2.01, 1 and 6 together stop the machine at 10 s with fault 0A. Not confirmed for V2.07.
- **The airlock connector was empty in the video.** FH11, where VS1 and VS2 connect, shows bare pins and no plug. That fits fault 37 and suggests there is no airlock. Check that it is still so.

![FH11 at the left edge without a plug, next to FH12 with its cable](sem-ffy00-fh11-2022.png)

*Frame from Filipe's video, brightened. FH11 is at the left edge, identified by its place next to FH12.*

Details: [the 2022 case](Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#case-the-2022-failed-pump-down) and [what holds for V2.07](Boards/FH-vacuum/EVAC-V2.07/README.md#does-the-switch-advice-hold).

## Still to check

| Question | How | Answer |
|---|---|---|
| Model and serial number | Type plate | |
| Is a specimen airlock fitted? | Look for one on the chamber, and for a cable on FH11 (power off) | |
| Which lens board (CE) is fitted? | Number printed on it. The schematics show two versions, 02132 and 02137 | |
| Are the V4 and VV1 position switches two-wire? | S2-7 is on, which means two-wire. Count the wires at the switches | |
| Voltages at TP1, TP2 and TP3 on FH | Measure once the machine pumps down | |

## Known firmware problems on this machine

Found in the firmware and the emulator, never seen on the machine.

- **HT V1.21:** the filament can stay at full heat after HT OFF. After lowering the filament or the kV, or after an automatic gun function, wait 3 seconds before HT OFF or VENT. [Details](Boards/BJ-high-voltage/HT-V1.21/3-troubleshooting.md#filament-stays-at-maximum-after-ht-off)
- **LV V1.07:** in automatic, once settled, the pressure display shows the target and not the gauge. Use manual control to see the real reading. [Details](Boards/FP-low-vacuum/LV-V1.07/README.md#key-findings)
- **LV V1.07:** the search for the needle valve's position never runs at power-on. The needle is driven to its lowest position instead. [Details](Boards/FP-low-vacuum/LV-V1.07/2-operation.md#why-the-search-does-not-run)
