# CD board: electron optics and automatic functions

The CD board (EOS I/O B.) has two processors. EOS sets the lenses, scan size and detectors. V50-AUTO runs the automatic focus, stigmator and contrast.

| Part | Chips | What it is | Documentation |
|---|---|---|---|
| EOS 1.23 | U17 | Electron optics program, terminus | [EOS-V1.23](EOS-V1.23/README.md) |
| EOS 1.34 | U17 | Electron optics program, FFY00 (Filipe) | [EOS-V1.34](EOS-V1.34/README.md) |
| V50-AUTO 1.24 | U22, U23 | Automatic functions program, terminus | [V50-AUTO-V1.24](V50-AUTO-V1.24/README.md) |
| **V50-AUTO 2.05** | U22, U23 | Automatic functions program, FFY00 (Filipe) | [V50-AUTO-V2.05](V50-AUTO-V2.05/README.md), with the [differences](V50-AUTO-V2.05/5-changes-from-v1.24.md) |
| Scan pattern, vertical | U65 | Data table for the automatic functions, same in terminus and FFY00 | [U65](U65/README.md) |
| Scan pattern, horizontal | U75 | Data table for the automatic functions, same in terminus and FFY00 | [U75](U75/README.md) |
| Logic chips | 7 GALs | V50 address decoding, bus sharing, sampling | [GALs](GALs/README.md) |

If only the automatic functions fail and normal pictures are fine, start with V50-AUTO, U65 and U75. Otherwise start with EOS.

Versions on other microscopes are in [compatibility.md](../../compatibility.md).
