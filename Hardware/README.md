# Hardware reference

The whole microscope as the JEOL circuit drawings show it: how the boards work together, how they are wired, and where to measure. Single boards have their own pages in [Boards](../Boards).

**Something is broken?** Start with the table in the [main README](../README.md). If nothing or only half the machine lives, go to the [power supply](../Boards/AA-power-supply/README.md#find-the-fault).

| Page | Use it for |
|---|---|
| [Power-on and interlocks](power-on-and-interlocks.md) | Why it does not start, pump or allow HT. Resets, front panel switches |
| [Cables](cables.md) | The cables between boards with both ends, colours and pins |
| [Grounding](grounding.md) | Every ground wire, and what happens without it |
| [Signals](signals.md) | Following image, scan, lens and HT from start to end, with test points |
| [Fuses and wear](fuses-and-wear.md) | All fuses, capacitors, relays, hard to find parts |
| [Options](options.md) | Backscatter detector, airlock, photo recorder, scan rotation, motor stage supply and others |
| [Differences](differences.md) | Drawings against terminus' and Filipe's machine, errors in the drawings, open questions |
| [Sheet index](sheets.md) | Which sheet shows what |

## Boards at a glance

| Mark | Board | Job | Page |
|---|---|---|---|
| AA–AF | Power supply | Low voltages of the basic microscope, mains switching | [AA](../Boards/AA-power-supply/README.md) |
| BB, BH, BJ | High voltage | 0.5 to 30 kV, filament, detector voltage | [Circuits](../Boards/BJ-high-voltage/circuits.md) |
| CD | EOS I/O | Two processors: electron optics and automatic functions | [CD](../Boards/CD-electron-optics/README.md) |
| CE | Lens drive | Lens, stigmator and gun alignment currents | [CE](../Boards/CE-lens-drive/README.md) |
| CF | Scan drive | Scan coil current, magnification | [CF](../Boards/CF-scan-drive/README.md) |
| CH | Scan generator | Scan signals | [CH](../Boards/CH-scan-generator/circuits.md) |
| DD, DH | Detector, video control | Electron signal to video | [DH](../Boards/DH-video-control/README.md) |
| FH, FK | Vacuum control, front switches | Valves, pumps, HT READY | [FH](../Boards/FH-vacuum/README.md) |
| FP, LV | Low vacuum control and unit | Chamber pressure | [FP](../Boards/FP-low-vacuum/README.md), [unit](../Boards/FP-low-vacuum/unit-wiring.md) |
| NP | Image board | Image memory, link to the PC | [NP](../Boards/NP-image-memory/README.md) |
| HJ | Operation panel | Knobs and keys | [HJ](../Boards/HJ-operation-panel/README.md) |

## Marks

| Mark | Meaning |
|---|---|
| S: 45 | Drawn on that sheet of the circuit diagrams |
| P | Seen in a photo of a real machine |
| C | Calculated from values on the drawing |
| I | Inferred. Plausible, but not proven |
| F, E | From the firmware, or from running it in an emulator |
| Unknown | The drawings do not say |

**No voltage on these pages has been measured on a microscope.** If you measure one, please report it.

> **⚠ Before any measurement:** mains is present in the power supply even with the key at OFF, and up to 30 kV in the HT unit. If you are not trained for work on such equipment, measure only with the plug out.
