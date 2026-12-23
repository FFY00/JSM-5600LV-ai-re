# What each control sends

Recorded by clicking through JEOL's program 5.26 with the [simulated microscope](../tools/virtual-sem/README.md). **Use it to see which board to suspect when one button does nothing,** or to build own software. *[E: virtual-sem, unless marked]*

`EOS 2D01` means: message `2D 01` to the EOS board. Lines with C2 and C3 are commands for the FIS processor itself. All messages are explained in the [bus list](../../Communication/inter-board-bus/3-messages.md) and the [command list](../../Communication/pc-to-hardware/2-commands.md).

## High voltage and vacuum

| Control | Sends | Note |
|---|---|---|
| HT | `HT 4001`, again `HT 4000` | **Only with vacuum state 4, for switching off too** |
| kV list | `HT 00nn` | 28 kV is `02`. More follows: gun bias, stigmator and focus values for the new kV |
| Sample: Vent | `EVAC 4301` | **HT is not switched off first** |
| Sample: Evac | `EVAC 4201` | |
| Sample, box "Venting after setting pressure to 270 Pa" | on `EVAC 4321`, off `4320` | On by default, and sent when the window opens |
| Sample or Gun, box "Image appears automatically" | nothing | Later `HT 4001` **by itself** when the vacuum becomes ready |
| Vacuum mode HV to LV, after OK | `EVAC 4401`, then the signal and the scan again (BEIW, `EOS 4F04`) | |
| Closing the program | `HT 4000` if HT is on, then `71 41 FF` | Reads the needle table of the LV board, to save it |

## Scan and picture

| Control | Sends |
|---|---|
| View, Scan 1 to 4 | Stop of the picture memory, `EOS 5600` beam on, scan mode by C2, `EOS 5103`, `EOS 4B` = display magnification (00 to 03), two brightness tables, start |
| | C2 mode: Scan 1 = 0, View and Scan 2 = 1, Scan 3 = 2, Scan 4 = 3 |
| Freeze | Waits for the end of the picture, `EOS 5601` beam off, `EOS 4701`. Pressed again: `EOS 4700` and the scan as above |
| Photo | Scan mode 6, `EOS 5103`, `4B03`, starts a single picture |
| Mag −, Mag + | `EOS 2DFF`, `EOS 2D01`. **EOS decides the new value** and reports it |
| Small square next to the labels | Nothing. It makes the scanned area smaller in the next scan |
| Picture dragged with the mouse | `EOS 0E` image shift |

## Focus, astigmatism, spot, video

Drag on the label: left or right for small and large steps.

| Control | Sends |
|---|---|
| Spot size | `EOS 08 01` and a signed step |
| Contrast, Brightness | `EOS 35`, `EOS 36` and a step |
| Focus | `EOS 29` and a step |
| Stigm X, Y | `EOS 2A`, `EOS 2B` and a step |
| WD list, **double click** | `EOS 1F 09` with the mm, then `4801` |
| Focus, Stigma, ACB buttons | `AUTO 5301`, `5401`, `5201`, after a freeze-like stop. Refused with a message while HT is off. Press again to stop and restore the scan |
| DFC | `EOS 4A01` / `4A00` |
| SRT | `EOS 14` with four matrix values |

## Signal

Double click in the list.

| Signal | Sends |
|---|---|
| SEI | `EOS 4F00`, `HT 6900` |
| REF | `EOS 4F01` |
| BEIW | `EOS 4F04`, and the values of the backscatter detector (`17`, `51`, `18`) |
| XR1 | `EOS 4F05` |
| AUX | `EOS 4F15` |

## Stage

These go to the serial port, not over the bus. Full protocol: [stage pages](../../Boards/EF-motor-stage/STAGE-JV4.01/README.md).

| Control | Sends |
|---|---|
| Program start | `C`, `F3-0.05`, `F55`, `A` |
| Click in the map, Positioning, then Go | `gM`, `GM` or `gZ` with controller positions. **X = 23 − screen, Y = 25 − screen** |
| Initial Pos., Go | `gM23.000 25.000 20.000`: **all axes move together** |
| Backlash | `F3-0.05`, `F4-0.05`, `w`, then `A` twice |
| Holder SHX chosen or left | `e` with Z minus or plus 10. [Danger](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#holder-3-shifts-z-by-10-mm) |
| Stage Initialize, ALL | Far target, waits until nothing moves, `O-0.75 -0.75`, `e48.756`, then the middle position |
| A target outside the limits | **Nothing, and no message** |

## Gun window

| Control | Sends | Note |
|---|---|---|
| Filament Heating, slider | `HT 01nn` | One click in the bar = 16 steps, one on the arrow = 1 |
| Filament Heating, Auto | `61A0` | |
| Alignment, Auto | `61B0` | **Refused while the load current (L.C.) is 0:** "Insufficient Filament Heating". Nothing is sent |
| Auto Gun Control, Start | `6180`, with Full Auto and with Semi Auto | The choice Semi Auto sends `6A01` when you click it |
| Tilt X, Tilt Y, Shift X, Shift Y | `EOS 04`, `06`, `05`, `07` and the new value | |
| Set Bias, Coarse and Fine | `HT 2201`, `HT 2301` and a step | |
| Set Bias, **Preset** | `HT 1F82` | Back to the stored bias of this kV |
| Set Bias, **Store** | `HT 1F02`, and `VR1`, `VR2` of this kV in `gunbias.ini` | **Overwrites the table without asking.** Copy `gunbias.ini` first |
| Filament, Vent and Evac | `EVAC 4301`, `4201` | The same as in the Sample window. **HT is not switched off first** |

`61A0`, `61B0` and `6180` go to all boards. HT tests the filament and [then starts the AUTO board](../../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#who-sends-them). The beam is off (`EOS 5601`) and the picture stopped until AUTO reports the end.

## Recipes

Recipe in the toolbar. A recipe is a small text file with the settings of the moment, see [file formats](8-file-formats.md#user-files-and-recipes).

**Three surprises when you press Execute:**

1. **Focus, stigmator, contrast, brightness, fine shift, dynamic focus and scan rotation are always sent,** also with no box ticked. So a recipe changes your focus and stigmator every time.
2. **The boxes do not belong to the recipe but to the user.** They stay as you last left them, for every recipe.
3. **A recipe with vacuum mode LV sends `EVAC 4401` at once,** with HT on and without a question.

| Box | Sends |
|---|---|
| Acc. Volt | `HT 00nn` |
| Gun Alignment | `EOS 04`, `06`, `05`, `07` |
| Vac. mode | `EVAC 4401` for LV |
| Spotsize | `EOS 08` with the condenser value `CL`, not the spot number |
| Signal | `EOS 4F`, contrast and brightness, then the scan again |
| Mag | `EOS 0D` |
| always | `EOS 09`, `4A`, `0C`, `10`, `14`, `0E`, `0F`, `0A`, `0B` |

`5500` to all boards comes before and after.

**JEOL's own recipes** (choose HV or LV instead of Custom). They are the same in 4.04. Useful as a first setting: *[files in `JEOL\RECIPE`]*

| Specimen | kV | Spot | Mag | Signal | Vacuum |
|---|---|---|---|---|---|
| Biology | 5 | 20 | 200 | SEI | HV |
| Polymer, Powder | 10 | 20 | 200 | SEI | HV |
| Ceramics, Particle, Metal fracture | 15 | 15 | 200 | SEI | HV |
| Mineral with EDS | 15 | 40 | 200 | SEI | HV |
| Metal with EDS | 20 | 40 | 500 | SEI | HV |
| Not conducting, uncoated | 1 | 25 | 200 | SEI | HV |
| LV Biology, Ceramics, Polymer, Textile | 15 | 40 | 200 | SHADOW | 30 Pa |
| LV EDS | 20 | 40 | 500 | SHADOW | 30 Pa |

Their stigmator and focus values come from JEOL's own microscope. **Correct focus and stigmator by hand afterwards.**

## Pictures

**Freeze and Save do not work in Scan 1.** Zoom, Save, Photo and the menus Edit and Image stay grey. The program asks for the picture only if the scan is not Scan 1. *[Jsm5000 4C5692; E]* **Use View or Scan 2 to 4 before you freeze.**

| Function | What it does |
|---|---|
| Snap 1, 2 | Copies the picture to the upper or lower side window, half size, without text. With a running scan it takes the picture from the capture card, so without a card nothing happens *[46F960]* |
| Zoom, Digital Zoom | × 2 or × 4 by repeating pixels. **It adds no detail** |
| Dual Images, Quad Images | Puts 2 or 4 saved pictures into one. Opens BMP files |
| Dual Magnification | Left the picture, right a part of it × 2 or × 4 |
| Look-up Table/Color | Histogram and 8 curves: straight, more or less contrast, gamma, steps, range, inverted, colours |
| Scaler | Distance in X, Y or diagonal |
| Multi Point Measurement | Distance between two points, or a circle |
| Text Editor | Text and symbols in the picture |

After Write, a zoomed picture **has no scale any more:** the text line disappears, measuring is grey, and `$CM_MAG` in the text file is empty. So **save the original first.** The magnification in the status bar still shows the old value.

Zoom and the other tools send the changed picture back to the microscope with `EA`.

**Hidden: Debug, Setup Video.** Moves and resizes the live picture of the capture card. The menu appears with `semgui.ini` `[Debug] Debug=ON`.

## Spot size

What the spot number means for the condenser lens. EOS gets the value, never the number. *[SEM32 100469CC]*

| | +0 | +1 | +2 | +3 | +4 | +5 | +6 | +7 | +8 | +9 |
|---|---|---|---|---|---|---|---|---|---|---|
| **0** | 4095 | 3980 | 3865 | 3750 | 3635 | 3520 | 3405 | 3290 | 3175 | 3160 |
| **10** | 2945 | 2830 | 2715 | 2600 | 2485 | 2370 | 2255 | 2140 | 2025 | 1910 |
| **20** | 1795 | 1680 | 1565 | 1450 | 1335 | 1220 | 1105 | 990 | 951 | 912 |
| **30** | 873 | 834 | 795 | 756 | 717 | 678 | 639 | 600 | 561 | 522 |
| **40** | 483 | 444 | 405 | 366 | 327 | 288 | 277 | 266 | 255 | 244 |
| **50** | 233 | 222 | 211 | 200 | 189 | 178 | 167 | 156 | 145 | 134 |
| **60** | 123 | 112 | 101 | 90 | 88 | 85 | 82 | 79 | 76 | 73 |
| **70** | 70 | 67 | 64 | 61 | 58 | 55 | 52 | 49 | 46 | 43 |
| **80** | 40 | 37 | 34 | 31 | 28 | 25 | 22 | 20 | 18 | 16 |
| **90** | 14 | 12 | 10 | 8 | 6 | 4 | 3 | 2 | 1 | 0 |

4095 is the full lens current and the smallest spot.

**Spots 8 and 9 are almost the same,** 3175 and 3160. All other steps there are 115, so 3060 was probably meant. A typing error of JEOL, harmless. *[I]*

## How the program measures

**Length = pixels × 200 µm ÷ displayed magnification,** on a picture 640 pixels wide. *[E: discs of known size at X35: 40 pixels gave 229 µm]* The scale bar uses the same rule. So:

- **Every length depends only on the magnification number.** If the magnification adjustment is wrong, all lengths are wrong by the same part.
- Check it with a known grid: measure it, and compare with the true size.
- Pixels of larger pictures count less: 100 µm at 1280, 50 µm at 2560. *[I]*
- Saved bitmaps say 5000 pixels per metre, which is 128 mm for the width, the nominal size of the magnification.
- "Write" burns the measurement into the picture for good.

## The windows

| Menu | Entries |
|---|---|
| File | Open and Save Image, Video Print, Report, SMile View, Image Album, Stereo Image View, Smile Station, Backup and Install Users File, Exit |
| Edit | Text Editor, Image Clip, Copy, Paste. Only with a frozen picture |
| Image | Look-up Table and Color, Dual and Quad Images, Digital Zoom, Dual Magnification, Scalar and Multi Point Measurement, Beam Controller. Only with a frozen picture |
| Tools | Scan Rotation, DFC, Beam Blanking, OL Wobbler, Lens Reset, Stigma Reset, Auto Focus Tracer, Probe Current Detector, Neutralizer |
| Setup | Fundamental Setup, Setup Ext Scan, Select Stage |

Fundamental Setup has the tabs Scan (averaging, exposure marker, scan times), Auto Function, Photo Data, Orifice (800 µm: 1 to 130 Pa, 400 µm: 1 to 270 Pa), Preset Mag, Stage Initialize and Action (mouse direction). Slow scans take 80 s or 160 s at 50 Hz, 67 s or 133 s at 60 Hz.

**Grey entries:** they need an option in `sem.ini` or `semmgr.ini`, a frozen picture, or an accessory that announces itself. The accessory unit must be found **before** the main window opens: `73 FF` for the probe current detector, `75 FF` for external scan. After that only a restart of the software helps.

## 4.04 compared

The scan, freeze, magnification, automatic, vent, evacuate and HT buttons send the same messages, with two differences: `EOS 5101` instead of `5103` for the fast scans, and one more `EOS 18` after each scan change. The controls are arranged differently: vent, filament and exit are in the window Menu.

## Low vacuum

*[E: virtual-sem with a simple model of the LV board. Real pressures were not tried]*

**To low vacuum:** click `Vac. mode`, then OK. The PC sends `EVAC 4401`, and the settings of the last low vacuum signal, usually BES.

⚠ **HT comes on by itself after the change,** in both directions, also if it was off before, when the box "Image appears automatically" in the window Sample is ticked. It was ticked in our tests. **Untick it to prevent this:** then HT stays off. If HT is on during the change, the PC sends no HT OFF first. It relies on the EVAC and HT boards.

The window Low Vacuum Control opens with the change. Later, double-click `Pressure`.

| Control | Sends to the LV board | Note |
|---|---|---|
| List | nothing | 1 Pa, 10 to 130 Pa in steps of 1, with the 400 µm orifice also 140 to 270 Pa in steps of 10. All of these are safe for the [LV board](../../Boards/FP-low-vacuum/code-reference.md#one-control-step) |
| Start | `71 00 00 01` automatic, `71 05` and the pressure, `71 01 00 01` search | The number blinks until the pressure is reached. JEOL's help: several minutes |
| Stop, the same button during a search | `71 00 00 00` manual | The needle stays where it is. Works only once the board has reported `71 08` rising or falling, else it starts again. The board does that at once *[Jsm5000 5285E8]* |
| Adjust ▲ | `71 00 00 00`, then `71 16 00 FF` | **Up means less pressure:** needle one step towards closed |
| Adjust ▼ | `71 00 00 00`, then `71 16 00 01` | More pressure |

**The arrows end the automatic control.** Afterwards the board no longer holds the pressure. Press Start to get it back.

**Set the orifice first,** in Fundamental Setup. The program cannot see which one is fitted.

## Video print

**Video Print in the menu File is only a remote release for a printer.** It sends `C3 02 00 00 01`, live or frozen. FIS then gives [a pulse on connector NM9](../../Boards/NP-image-memory/FIS-V3.14/1-hardware.md). The picture goes to the printer by its own video cable, not through the PC. The entry needs `VGP=ON` in `sem.ini`. *[E: virtual-sem]* There is no message if no printer is connected.

## Not tried

Real pressures in low vacuum, a real video printer, the live picture of a real capture card, and the quality of real pictures.
