# GAL logic chips

A GAL is a small programmable chip that replaces a handful of logic gates. The boards of terminus' microscope use 60 of them, mostly to select chips and to make timing signals. The `GALs` folder of each board turns the dumps into readable equations and explains what each chip does.

These are terminus' chips, plus the three on Filipe's CH board, which are other versions.

**All 63 dumps are good.** None is blank, read-protected or damaged, so any of these chips can be replaced by programming a new GAL16V8 from its `.jed` file.

| Board | GALs | What they do | Source of pin names |
|---|---|---|---|
| [NM](NM-image-processor/GALs/README.md) | 7 | CPU of the image system: memory map, I/O map, DRAM timing | Inferred, no schematic |
| [CD](CD-electron-optics/GALs/README.md) | 7 | V50-AUTO: memory map, I/O map, bus sharing with EOS, sampling | Sheets 19–23 |
| [AT](AT-accessories/GALs/README.md) | 4 | ACU option: address decoding | Sheets 62–65 |
| [CH](CH-scan-generator/GALs/README.md) | 3 terminus, 3 Filipe | Scan generator: vertical position, scan speed relay | Sheet 36 |
| [ES](ES-external-scan/GALs/README.md) | 1 | External scan request, three inverters | Sheet 75 |
| [NP](NP-image-memory/GALs/README.md) | 38 | Image system: image memory, TV timing, ports | Partly inferred, no schematic |

BJ (HT), FP (LV) and FH (EVAC) have no GALs among the dumps.

Each `GALs` folder has a `README.md`, the equations in `equations.txt` (CH: one file per machine) and the pin names in `pins.json`.

## Findings useful for repair

1. **DIP switch S1 on the CH board must be all OFF.** Any switch ON stops the vertical scan and leaves the beam on one line. The photos of both machines show all four OFF. See [CH](CH-scan-generator/GALs/README.md#vertical-position-u34-u35).
2. **Each stored-image fault band points to one memory chip.** The [strobe table](NP-image-memory/GALs/README.md#image-memory) says which pins to probe.
3. **The live picture is a fixed 525-line, 60 Hz signal** at 15.75 kHz, whatever the mains frequency. Four [test points](NP-image-memory/GALs/README.md#tv-timing) show whether it is healthy. *[I]*
4. **Automatic functions and manual control share one bus.** A bad CD-U34 can upset lens settings at random. See [CD](CD-electron-optics/GALs/README.md#shared-control-bus-u34).
5. **The EVAC, LV and HT boards have no GALs among the dumps.** For pump-down faults go to [EVAC](FH-vacuum/README.md).

## Reading the equations

| Notation | Meaning |
|---|---|
| `A`, `!A` | Pin A is high, pin A is low |
| `&`, `#` | And, or |
| `X = ...` | Pin X is high when the expression is true |
| `!X = ...` | Pin X is low when the expression is true |
| `X := ...` | X takes the value at the next clock |
| `X.oe = ...` | X is driven only when this is true, otherwise it floats |
| `nNAME` | A signal that is active when low |
| `p7` | A pin whose signal is not known |

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D** | Proven. Calculated from the dump |
| **S: sheet** | Proven. Drawn on that schematic sheet (PDF page = sheet + 3) |
| **F: address** | Proven. Read in the CPU program at that address |
| **P** | Seen in a board photo |
| **I** | Inferred. Likely, but not proven |

**Logic is always D.** What can be wrong is the name of a pin or the purpose of a chip. Nothing has been measured on the machine.

## Replacing a GAL

1. With the power off, reseat the old chip first. They are socketed.
2. Read the old chip in a programmer and compare it with the dump. No chip is protected.
3. Program a GAL16V8D, or an ATF16V8B, from the `.jed` file **of your own machine and board version**. The speed grade of the originals was not recorded, so copy the one printed on the chip or use a faster one.
4. Never swap chips between positions, even with similar labels.

A chip can read correctly and still fail in use, because a programmer tests it slowly and without load. If the dump matches but the fault stays, try a new chip.

## How this was checked

- **Checksums:** the fuse checksum is right in all 63 files. In the 60 terminus files, the second checksum, over the file text, looks wrong, but one formula explains every one: the programmer software writes line ends that it does not count.
- **Decoder:** [`galdis.py`](../Tools/README.md) uses the same fuse-to-pin map as MAME's `jedutil` in all three GAL modes.
- **Export:** all 63 were converted to Verilog, and Icarus Verilog compiled them without errors.
- **Against the CPU programs:** the ports decoded on CD, NM and NP are the ports that the V50-AUTO and FIS CPU programs use.
- **Against the schematics:** on CD, AT, CH and ES every pin used in the equations is wired to a signal on the sheets.
- **Oddities:** four outputs never change: CD-U38 pin 18, NM-U25 pin 17, NP-U1 pin 14 and NP-U96 pin 15. That is in the design, not damage. CD-U38 pin 18 is unconnected on the sheet.

To rebuild a listing, from the `Output` folder:

```bash
python3 Tools/galdis.py --pins Boards/CD-electron-optics/GALs/pins.json Firmware/terminus/CD/*.jed
```

## Open questions

The board pages list their own. These matter most:

| Question | What settles it |
|---|---|
| Is the NP bank select in V35? | Continuity from V35 pins 16 and 15 to U63 pins 2 and 26 |
| Is the NP TV timing as calculated? | Scope V29 pin 16: 15.75 kHz |
| Are the NM names right? | Continuity from U22 and U26 pin 1 to the V50's DMAAK pins |
| How does text reach the display DAC? | Continuity from the output of NP-U50 |
