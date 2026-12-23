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

## Not tried

The gun window (automatic heating and alignment), recipes, low vacuum pressure control, quad images, video printer, and everything that needs a real picture.
