# Other JEOL microscopes in the same software

Version 5.26 runs a whole family. This helps to judge whether a part, board or program from another model fits, and explains names in the files that a JSM-5600 never uses.

## How the software finds the model

It uses **two sources that can disagree:**

1. The model number from the FIS processor (`CC 81`). It decides how the column is controlled. [Set by switch S1 on the NP board](../../Communication/pc-to-hardware/1-links.md#switch-s1-on-the-np-board).
2. The name in [`sem.ini`](2-settings.md#the-model-name). For numbers of the older bus only, it then replaces the first.

| Number from FIS | Model | Type inside | Bus commands |
|---|---|---|---|
| 5600, and any unknown number | JSM-5600, 5610 | 0 | **Short, as on Filipe's machine** |
| 5500 | JSM-5500, 5510 | 2 | Short |
| 5650 | JSM-6360 *[I]* | 5 | Short |
| 5550 | JSM-6060 *[I]* | 6 | Short |
| 5000 | not named | 3 | Short |
| 5900, 5910 | JSM-5900, 5910 | 1 | **Long, all start with `40`** |
| 5901, 5950 | JSM-6460 *[I]* | 4 | Long |

*[SEM32 1002A30E, 1002A157]* 4.04 knows only 5600, 5500 and 5900.

**So the JSM-5500, 5510, 5610, 6060 and 6360 are electrically relatives of the JSM-5600, and the JSM-5900 and 6460 are not.** Boards of the second group speak another language on the internal bus. *[I]*

## What the software does differently

| | JSM-5600, 5610 | Others |
|---|---|---|
| Lens reset | `48 01` | 5500, 5510: `48 11` |
| Lowest magnification sent | ×18 | 6060, 6360: whatever the table gives |
| Working distance | Sent in mm, `1F 09 00` + mm. EOS calculates the lens | 6060, 6360: the PC sends the focus value itself, from a fixed table for 6, 8, 10, 12, 15, 20, 25 and 48 mm |
| Spot size | [Table](7-controls-and-commands.md#spot-size) | 6060, 6360, 6460: another table, which never goes to 0 |
| Scan calibration | `[MAG]`, `[SLOW1]` … in `adjust.ini` are sent by the PC | 6060, 6360: eight scan speeds instead of six |
| Scan 1 and 2 with CL signal | The normal scan modes | 6060, 6360 and the 5900 group: own scan modes 6 and 7 |
| Tilt, rotation, Z limits | From the stage program | 5900: Z 5 to 48 mm, 6460: Z 5 to 80 mm, both X ±50 mm |

*[SEM32 100156C3, 100186B5, 10014790, 10008A3F, 1001A920, 1001999D, 10024D40]*

`FET1.EXE` has a second set of limits for the JSM-6360. Those in [service tools](4-service-tools.md#factory-acceptance-values) are the set for the JSM-5600.
