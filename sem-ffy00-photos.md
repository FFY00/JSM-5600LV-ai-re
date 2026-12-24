# Filipe's board photos, 2026-12-23

What the 13 close-ups of Filipe's boards show, and how the files were renamed. The pictures are in `Documentation/Board Close-ups (FFY00)`. They are not in this repository. Only small crops are.

All readable parts with their date codes are in [sem-ffy00-parts.md](sem-ffy00-parts.md), and what they say about the machine's past in [sem-ffy00-history.md](sem-ffy00-history.md).

**Clear** means legible in the picture. **Guess** means it only looks that way.

## Boards

| Board | Number on it | Compared with terminus | Schematic |
|---|---|---|---|
| FH, vacuum | PP02151-6 | Same | 44–46 |
| FP, low vacuum | PP02213-3 | Same | 59–60 |
| BJ, high voltage | PP02122-4 | Same | 15–17 |
| CD, electron optics | PP02161-2 | Same | 19–23 |
| **NP, image and FIS CPU** | **PP02183-1** | **Different. Terminus has NP PP02182-3 plus a separate NM board** | 48–56, this board |
| CH, scan generator | PP02134-3A (sticker) | PP02134-3, with older logic chips | 35–38 |
| **CE, lens** | **PP02132-2** | Same, seen in terminus' overview | 28–31 |
| CF, scan drive | PP02133-4 | Looks the same in terminus' overview, number hidden | |
| DH, video | PP02143-4. A cable covers the middle digits. The same board in [a third machine](Research/owners-and-repairs.md#a-jsm-5600lv-that-never-pumped-down) shows this number in full | Looks the same in terminus' overview, number hidden | |
| EF, motor stage | PP02146-2, made by Deben | Terminus has none | 76–77 |
| EH, motor stage Z | PP02147-1, made by Deben, "Mod 28/1/99" | Terminus has none | 76–77 |

![Number on the CE board](sem-ffy00-photos/ce-number.jpg)

The JEOL boards have a sticker "85-3", except FP, where none is visible. **It is probably a number for this one machine:** terminus' boards and power unit are stamped "55 2" or "55-2" in the same way. *[inferred]*

## There is no NM board

**NP does the work of both boards.** It carries the V50 processor (U1), the program (U20, U21), the SCSI link to the PC (U8, connector NM1, fuse F1) and the RS485 bus (U17, connectors NM6 and NM7). The connectors kept their NM names. *[photo; sheets 48–52]*

![NP board number](sem-ffy00-photos/np-number.jpg)
![FIS program chips, version 3.14](sem-ffy00-photos/np-u20-u21.jpg)

## Programmed chips

All clear in the pictures.

| Chip | Label | Dumped from this machine | Terminus |
|---|---|---|---|
| FH U16 | PS00009 55/56, EVAC, 2.07 | Yes, but bad | 2.01 |
| BJ U21 | PS00010 55/56, HT, 1.21 | Yes | 1.18 |
| CD U17 | PS00011 55/56, EOS, 1.34 | Yes | 1.23 |
| FP U9 | PS00015 55/56, LV, 1.07 | Yes | 1.04 |
| **NP U20, U21** | **TR0101-001 55/56, V50-FIS, 3.14** | Yes | 1.32, on NM U28 and U31 |
| **CD U22, U23** | **TR0105-002 55/56, V50-AUTO, 2.05** | Yes. The first 37 bytes of U23 are doubtful, text only | TR0101-002, 1.24 |
| CD U65, U75 | TR0101-004 5600, 8-SCAN, 1.00 | Yes | Same label, identical contents |
| NP U33, U34 | PS00023 5600, FIS B, 1.01 | Yes | 1.00, other positions |
| NP U35, U36 | PS00024 5600, FIS B, 1.01 | Yes | 1.00, other positions |
| NP U70 | TR0101-003 5600, FIS FONT, 1.00 | Yes | On U66, identical contents |
| NP U29, U65 | 10000B, 10002A. Start-up memories of the two large logic chips *[sheets 50, 51]* | No. [Save them while they work](Boards/NP-image-memory/GALs/README.md#save-u29-and-u65-while-they-work) | Not on that board |
| NP U67 | 10003A, on an XC95144XL logic chip | No. [It could be written again from the drawing](Boards/NP-image-memory/GALs/README.md#u67-could-be-written-again-from-the-drawing) | Not on that board |
| CD GALs U19, U31, U34, U38, U49, U53 | PA00424A, 425, 426, 427A, 428A, 429 | No | Same labels |
| CD U7 | PA00423. Hidden by cables in the photo, read on the chip by Filipe (2026-12-23) | No | Same label |
| CH U29, U34, U35 | PA00422B, PA00497B, PA00498C | Yes | 422A, 497A, 498A |
| EF, EH | JV4.01 (EF IC4), B032, B3001. Others are partly hidden | Only JV4.01 | |

**Still to dump: FH U16 again.** Half of its program is missing. CD U23 has a few doubtful bytes at the start, in text only, which matters less. See why each chip needs [a new read](Firmware/README.md#things-to-know).

![EOS and V50-AUTO labels on the CD board](sem-ffy00-photos/cd-u17-u22-u23.jpg)

## Vacuum board FH

| Seen | How sure | What to do |
|---|---|---|
| S2: **1 and 7 ON, all others OFF** | Clear | Nothing. This is the advised setting |
| FH11, the airlock connector, has no plug | Clear | Nothing |
| **U1, U3 and U5 are TBD62308APG in sockets**, not the TD62308 on the schematic. U11 is in a socket too, but its marking cannot be read | Clear | The valve drivers were repaired. Toshiba [rates this newer chip](https://toshiba.semicon-storage.com/us/semiconductor/product/linear-ics/transistor-arrays/detail.TBD62308APG.html) at 1.5 A and 50 V, like the old one. No reason found to suspect it |
| Brown residue left of U1 | Clear. Flux or heat is a guess | Look at the solder joints of U1 |
| **Brown spot on one end of R53** (82 Ω, 3 W). Terminus' is clean. R53 feeds the relay that switches RP1 and the DP heater | Spot clear, burn is a guess | Measure it with the power off and FH9 unplugged. It should be 82 Ω |
| Shiny residue next to D8 | Clear. What it is, is unknown | Take a closer picture |
| **U18, U20 and TR21 lean on each other.** U20 resets the processor, U18 clears HT READY | Clear. Whether the leads touch cannot be seen | With the power off, check that no leads touch |
| Socket of U16 looks clean and whole | Clear from above | The contact of pin 67, needed for the [bad dump](Boards/FH-vacuum/EVAC-V2.07/README.md#reading-the-chip-again), cannot be judged from this picture |
| No bulging or leaking capacitors | Clear for the visible ones | |

![S2 with 1 and 7 on](sem-ffy00-photos/fh-s2.jpg)
![FH11 without a plug, left of FH12](sem-ffy00-photos/fh-fh11.jpg)
![Replaced driver U1](sem-ffy00-photos/fh-u1.jpg)
![R53 with a brown spot](sem-ffy00-photos/fh-r53.jpg)
![U18, U20 and TR21 leaning together](sem-ffy00-photos/fh-u18-u20-tr21.jpg)

None of this proves why the machine did not pump down.

### The valve drivers were replaced after the video

In the video of 2022-12-11, U1, U3 and U5 are soldered straight to the board. There is no residue beside U1, and the resistors below them have white tops. In the photo of 2026 all three sit in sockets, and their code 3153 reads as week 15 of 2023.

![Top: 2022, soldered drivers. Bottom: 2026, sockets](sem-ffy00-photos/fh-drivers-2022-2026.jpg)

**Three of the 2.2 Ω resistors have browned since then:** R2 (valve V8), R5 (V5) and R9 (V1). R13 (V2) is faintly brown. These carry the valve current *[sheet 45]*. The browning could come from an overload or from the soldering.

**Before the next pump-down**, with the power off and the valve plugs out, measure:

| What | Expect |
|---|---|
| R2, R5, R9, R13 | 2.2 Ω |
| The coils of V8, V5, V1 and V2 | None shorted. Compare them with each other |
| R53 | 82 Ω |

A shorted coil would explain both the dead drivers and the brown resistors, and would kill the new drivers too. *[inferred]*

## Trimmers as they stood on 2026-12-23

**Compare with this before and after touching any trimmer.** A cross slot looks the same after a quarter turn, so also mark the trimmer with a pen first.

![All trimmers on the photographed boards](sem-ffy00-photos/trimmers.jpg)

- FH VR1 and VR2 look the same in the 2022 video, so they were probably not turned during the repair.
- The names of BJ VR2 and CF VR3 are partly hidden and come from their position.
- The value is printed below the screw: 101 is 100 Ω, 102 is 1 kΩ, 202 is 2 kΩ, 502 is 5 kΩ, 103 is 10 kΩ, 203 is 20 kΩ.

## Other boards

- **Three ground wires to BJ and CE are missing.** See [the machine page](sem-ffy00.md#three-ground-wires-are-missing).
- **The loose 3-pin plug beside CE2 is normal.** Terminus' machine has the same unused plug and white coupler.
- **MAIN POWER has no key switch.** The front panel shows an empty hole where the switch belongs. It was probably taken out for the work.
- **Every program chip on NP and the CD chips U22 and U23 have a new label on top of an older one**, so their contents were updated at least once.
- **C176 to C179 on NP** are leaded capacitors added by hand. Probably by JEOL.
- **Other cables:** CD6, CD7, CD11, CD12, CF9, NP5, NM7 and those of CE are plugged in. Shield wires with red lugs are screwed down wherever the end is visible.
- **FP, BJ, CD, CE, CF, DH:** no burnt parts or leaking capacitors in the visible areas. Fuses F1, F2 and F4 on CF look intact. F3 is partly covered.
- **CD12 has a cable.** That is the input of the Z sensor.
- **CH:** S1 is all OFF, as it should be. Two resistors stand upright, in series, in the place of R71, where terminus has one flat resistor. That fits R71 with R102 added, from drawing revision I (2000-08-11, sheet 36). The [EMP change](Boards/CD-electron-optics/EOS-V1.34/1-hardware.md#scan-generator-board-ch-group-3-pk02134-sheets-3538) is older than that, so the board almost certainly has it too. The colours of R74 and R75 fit this. R97 itself is not visible.
- **DH16 (AUX) has no cable.** The low vacuum detector (LVSE) comes in there, so it was not connected when the photo was taken. DH15, DH17 and DH18 have cables.
- **NP switch S1:** 2 is OFF, the rest ON. It sets the machine model, here 5600. [All settings](Boards/NP-image-memory/FIS-V3.14/1-hardware.md#switch-s1). Copy it if the board is ever replaced.
- **No sign of an ACU board.** CD4, CH5 and CH14 are empty. CD14 and AC10 are not visible.

## Pictures still needed

| Picture | Settles |
|---|---|
| Type plate of the microscope | Model and serial number |
| FH: U11, R53 with D8, and U18, U20, TR21, each close up from the side | The repair, the brown spot, touching leads |
| FH3 and the V4 and VV1 switches, with their wires | Whether S2-7 is right |
| CD: CD14, with the cables held aside | Any ACU cable |
| CH: solder side around U44, U45 and U48 | R97 and the wires of the EMP change |
| DH16, and any loose cable near it | Whether an LVSE detector is fitted |
| HJ, the operation panel board | Chip label and board number |

## How the files were renamed

Renamed on 2026-12-23 at Filipe's request. The names follow the terminus folder. SHA-256 checksums before and after are the same, so the contents did not change.

| New name | Old name | Shows | SHA-256 |
|---|---|---|---|
| `Overview CD NP CH.jpg` | `PXL_20261223_113131528.jpg` | CD, NP and CH | `d26cfe02e580311c7f235059ec5003a4ce5c3130992e93b0310c2df8385fcc37` |
| `Overview EF EH CF.jpg` | `PXL_20261223_113157100.jpg` | EF, EH and CF | `fcf773429f748dee36cccc1512c55e228837c682cb0a9126e7df46c9ed2c3568` |
| `Overview BJ FP DH CE FH.jpg` | `PXL_20261223_113212672.jpg` | BJ, FP, DH, CE, FH and the front panel | `b9b72b615910553adfeb1ee3156959882bb789344658c8a18873b7d851786435` |
| `FH.jpg` | `PXL_20261223_115255397.jpg` | FH board | `680bec10602111b7c23dc4b9cdd14ee1bbe2fb5cbaa77783f48e9f0195ef6291` |
| `CE.jpg` | `PXL_20261223_115302827.jpg` | CE board | `c6a62f33d20f36002041054b1a35c0e08698d2cc8d34c73073faa5816e00db80` |
| `DH.jpg` | `PXL_20261223_115311426.MP.jpg` | DH board | `93903d5b9dc7282bd0a8b8893a799531c18add3e99e19160b8d944d78f736f9d` |
| `BJ.jpg` | `PXL_20261223_115315441.jpg` | BJ board | `a6b0f5b58d1c2fee5c0481d0a72bad03b604aa94cce41a612c9c11fb526eefc9` |
| `FP.jpg` | `PXL_20261223_115321396.MP.jpg` | FP board | `c2dbcc322f4e94b370d8e96e8fec2221c31a71984f5df0c9458066696e97df20` |
| `EF EH.jpg` | `PXL_20261223_115337611.jpg` | EF and EH, the motor stage boards | `526e6409060917e6f193ec97dfc4ea400873a1d719adf4a8dfb4b645ce8adec9` |
| `CF.jpg` | `PXL_20261223_115341268.jpg` | CF board | `e5533f0405d271af5a7e0e0f8d2608f963479c93d2b0bbd18f9e9b644b72f261` |
| `NP.jpg` | `PXL_20261223_115346926.jpg` | NP board | `05be7dd70e1dc89a5b0655cb6742721401f4cedd0e4b4b2babaf90a5506dd871` |
| `CD.jpg` | `PXL_20261223_115357025.jpg` | CD board | `4972f7020368c0f67da2ae8016173a9b77f9ff448adb51ac3e2226cf06245322` |
| `CH.jpg` | `PXL_20261223_115406199.jpg` | CH board | `c978c7bf54524d18c092aa2d27e33d9d78f92101bf69f0f42cd11e0205f57eff` |

To undo, run this in `Documentation/Board Close-ups (FFY00)`:

```bash
mv -n "Overview CD NP CH.jpg" PXL_20261223_113131528.jpg
mv -n "Overview EF EH CF.jpg" PXL_20261223_113157100.jpg
mv -n "Overview BJ FP DH CE FH.jpg" PXL_20261223_113212672.jpg
mv -n "FH.jpg" PXL_20261223_115255397.jpg
mv -n "CE.jpg" PXL_20261223_115302827.jpg
mv -n "DH.jpg" PXL_20261223_115311426.MP.jpg
mv -n "BJ.jpg" PXL_20261223_115315441.jpg
mv -n "FP.jpg" PXL_20261223_115321396.MP.jpg
mv -n "EF EH.jpg" PXL_20261223_115337611.jpg
mv -n "CF.jpg" PXL_20261223_115341268.jpg
mv -n "NP.jpg" PXL_20261223_115346926.jpg
mv -n "CD.jpg" PXL_20261223_115357025.jpg
mv -n "CH.jpg" PXL_20261223_115406199.jpg
```
