# ACU: optional equipment interface (board AT, chip U44)

One folder per firmware version. Start with the version on your chip label.

| Version | Date in firmware | Dumped from | Documentation |
|---|---|---|---|
| 1.08 | 1998-10-23 | terminus | [V1.08](ACU-V1.08/README.md) |

This is the only ACU dump. The board is optional. Filipe's microscope does not have it, and the aToms and 55555 sets list no ACU chip.

## A microscope without this board

Filipe's microscope (FFY00) has no AT board. **That is a normal configuration. Nothing has to be bridged, and it does not explain the failed pump-down.**

Marks: **S** = drawn on that schematic sheet, **F** = read in firmware, **V** = Filipe's 2022 video, **I** = inferred.

### Why nothing is missing

The board belongs to an add-on kit, "5600-ACU" (PK02590), with its own cables W1 to W8 *[S: 61]*. The standard drawings show the machine complete without it:

| Function | Without AT | With AT |
|---|---|---|
| **EVAC power and pump relay** | **Cable W110: A-10 straight to FH9** *[S: 1, 43]* | W3 and W4: A-10 to AT6, AT7 to FH9 |
| EVAC RS485 | From the FIS board, NM7 to FH6 *[S: 43]* | The same. AT is not in this path |
| RS485 at EOS | CD3 to NM6. CD4 is a parallel option socket, left empty *[S: 21]* | AT2 plugs into CD4 |
| Reset | EOS and EVAC each have their own cable from the LV-PS. CD14 is an empty option socket *[S: 1, 21]* | AT4 plugs into CD14 |
| Scan | Made and switched inside the CH board. CH5 and CH14 are option sockets, left empty *[S: 37]* | AT15 to CH5, AT14 to CH14 |
| Video to EOS (automatic functions) | DH13 straight to CD11 *[S: 39]* | The same, or AT12 to CD11 with the X-ray option |
| Regulator output AC10 | Empty *[S: 2]* | AT20 or AT8 |

### Does anything wait for the ACU?

**No, in everything that could be read.**

| Program | Finding |
|---|---|
| EVAC V2.07 | Vent inhibit is cleared at start (0B64) and set only by message 7401 (821C), which the ACU sends. Without an ACU it stays clear. *[F: good half of the dump. The missing half cannot be checked]* |
| EVAC V2.01 | The same *[F: 0B4C, 6EC0]* |
| EOS V1.34 | Listens for 72xx messages (42D4), but does not wait for them *[F]* |
| HT V1.21, LV V1.07 | No use of ACU messages found *[F: search for 72xx to 76xx]* |
| FIS V1.32 (terminus) | The ACU's address, 32, is optional. The bus starts without it. [Details](../NM-image-processor/FIS-V1.32/README.md). Filipe's machine has V3.14, which has not been read *[F]* |
| PC software 5.26 | Not traced. The ACU announces its options itself, so without it they should show as absent *[I]* |

### Could it cause the failed pump-down?

**No, going by the video.** The board or its cables would have to break FH9, and every group of wires there was working:

| FH9 pins | Seen working *[V]* |
|---|---|
| 10 and 9: +5 V | The firmware ran its sequence for about 10 s |
| 6 to 8: +24 V | V5 and V8 were driven and their LEDs, which show coil current, were on |
| 5 and 4: pump relay | RP1 ran |

It stopped in an ordered way at 10.46 s, which fits [fault 37](../FH-vacuum/EVAC-V2.01/3-troubleshooting.md#case-the-2022-failed-pump-down), not a loss of power. A poor contact at FH9 that fails only sometimes remains possible, but it would not explain that timing. *[I]*

### If the board was removed

The only two places where a removed ACU could leave a gap are the ones it was plugged *into*. **Switch off and unplug the mains before looking.**

| Check | Should be | If not |
|---|---|---|
| **FH9** on the EVAC board | One 10-wire cable, straight to A-10 on the power supply, firmly seated | A joint in the cable, or a cable from A-10 labelled W3, means the ACU was once fitted. W3 has the same plug and pin order as W110, so it can go straight into FH9 *[S: 1, 61]* |
| Continuity, both plugs disconnected | A-10 pin 1 to FH9 pin 1, and so on up to 10. A-10 pins 11 and 12 are unused | Repair the cable |
| **CD11** on the EOS board | Cable to the round socket DH13 on the video board | Automatic focus, contrast and brightness get no picture signal *[S: 39; I: effect]* |
| CD4, CD14, CH5, CH14, AC10 | Empty, or used by another option | A loose cable end from these can short out. AC10 carries +15 V and ±5 V. Unplug it at the live end *[S: 7, 21, 37]* |

**Photos of 2026-12-23:** CD4, CH5 and CH14 are empty and CD11 has its cable. FH9's cable marking, CD14 and AC10 cannot be seen. So far nothing points to a removed ACU.

If all standard cables are original and no option socket has a cable, the ACU was most likely never fitted. *[I]*

### What the microscope cannot do without it

- External scan, X-ray analyser control, automatic Faraday cup, and vent interlock or HT READY contacts for external equipment.
- **Do not select external scan.** Input CH5 is tied to 0 V through 1 kΩ, so the beam would stop at one point of the specimen. *[S: 37; I]*
- **A detector that needs the vent interlock is not protected.**

## Firmware sets and PC software

Supplied by Filipe on 2026-12-23. All chips carry the part number shown in the heading.

| Set | PC software | EOS<br/>CD-U17, PS00011 | EVAC<br/>FH-U16, PS00009 | HT<br/>BJ-U21, PS00010 | LV<br/>FP-U9, PS00015 | ACU<br/>AT-U44, PS00021 |
|---|---|---|---|---|---|---|
| aToms | 5.50 | 1.34 | 2.07 | 1.21 | 1.07 | not listed |
| FFY00 | 5.26 | 1.34 | 2.07 | 1.21 | 1.07 | not listed |
| 55555 | 1.23.0.4 | 1.19 | 1.14 | 1.13 | not listed | not listed |
| **terminus** | unknown | 1.23 | 2.01 | 1.18 | 1.04 | **1.08** |

The analysis of ACU V1.08 uses the terminus versions of EVAC and EOS for the other end of the bus. How it behaves with the newer versions has not been checked.
