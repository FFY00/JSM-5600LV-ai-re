# Service tools and hidden functions

The tools are in the `Adjust` folder of the disc. They are not installed. `AdjMenu.exe` starts most of them. It expects them in `D:\adjust`. Change the paths in `AdjMenu.ini` if your drive letter differs.

They need the software to be running, because they take the microscope status from `SEMMGR32.EXE` on port 22301.

> **Caution.** Many tools write to `adjust.ini` or directly to the microscope without asking. Back up the settings files first. `RS485_32.EXE` and `IO32.EXE` send anything you type.

| Tool | What it does |
|---|---|
| `AdjMenu.exe` | Menu |
| **`FET1.EXE`** | Final electrical test with limits, see below |
| `BIAS32.EXE` | Gun bias for each kV |
| `LC32.EXE` | Load current display, with an HT button |
| `Lvadj32.exe` | LV valve positions, 10 to 270 Pa |
| `adjAfc32.exe` | Focus alignment for each kV and working distance |
| `adjstig32.exe`, `SWobb32.exe` | Stigmator start values, stigmator alignment with wobble |
| `scanmag2_32.exe`, `Scanmag4_32.exe` | Picture size and position for every scan and range. **[JEOL's 11 steps](12-scan-calibration.md)** |
| `Cursor32.exe` | Measuring lines for the magnification adjustment |
| `Fshift32.exe` | Fine shift width |
| `AdjSrt32.exe` | Scan rotation |
| `acbcore32.exe`, `auto_ad32.exe` | Contrast and brightness target, signal for the automatic functions |
| `Zsen32.exe`, `OLWD32.EXE` | Height sensor, working distance from the lens current |
| `beiwadj32.exe` | Backscatter detector |
| `adjBcx32.exe` | Analysis spot and line |
| `exp_mrk32.exe` | Exposure marker |
| `AdjStgZ32.exe` | Stage height reference |
| `AdjImage.exe` | Capture card picture |
| `SVC2_32.exe` | Shows lens and gun values |
| `RS485_32.EXE` | Sends a message you type to a board on the internal bus |
| `IO32.EXE` | Reads and writes ports of the FIS processor. **Can stop it** |

### What they do as soon as they open

All 25 open in the simulator. **Some change the microscope before you press anything:** *[E: virtual-sem]*

| Tool | On opening |
|---|---|
| **`adjAfc32.exe`, `adjstig32.exe`** | **Choose 30 kV.** With HT on, the voltage goes up at once. **Switch HT off first** |
| `scanmag2_32.exe`, `Scanmag4_32.exe` | Choose Scan 2 |
| `SWobb32.exe` | Sets the lens and Scan 2 |
| `beiwadj32.exe` | Sends all offsets of the backscatter detector again |
| `adjBcx32.exe`, `AdjSrt32.exe`, `Cursor32.exe` | Change the measuring cursor or the scan rotation |
| `Zsen32.exe`, `OLWD32.EXE`, `auto_ad32.exe`, `BIAS32.EXE` | Send a setting to the V50 processor or the HT board |
| The others | Nothing |

`SWobb32.exe` also names the conditions for the stigmator alignment: 30 kV, working distance 10 mm, spot 30, ×10000, Scan 2, zinc oxide sample.

`Zsen32`, `OLWD32`, `auto_ad32` and `BIAS32` write their results to a text file on drive `A:`, so they need a diskette or a drive with that letter.

## Factory acceptance values

These are the limits in `FET1.EXE` for models other than the JSM-6360, so also for the JSM-5600. The operator measures, types the number, and the tool says OK or NG. **The tool does not say where to measure. It is probably the lens current at the driver board.** *[I]*

**Lens currents in mA**

| kV | CL1 max (spot 0) | CL1 min (spot 99) | CL2 max | OL max | OL min |
|---|---|---|---|---|---|
| 30 | 416.5–443.5 | 99.96–104.04 | 361.6–376.4 | 931.2–969.2 | 372.4–387.6 |
| 9 | 223.0–232.1 | 53.51–55.70 | 193.6–201.5 | 498.5–518.9 | 199.4–207.5 |
| 1.5 | 88.4–92.0 | 21.21–22.07 | 76.7–79.9 | 197.6–205.8 | 79.0–82.2 |
| 0.5 | 47.4–49.4 | 11.38–11.84 | 41.2–42.9 | 106.0–110.3 | 42.4–44.1 |

The currents follow the square root of the kV only roughly, about 12% off between 30 and 0.5 kV. Compare with the table, not with a formula.

**Gun alignment coils in mA**

| Coil | Maximum | Minimum |
|---|---|---|
| AL1 X and Y | 450 to 550 | −450 to −550 |
| AL2 X and Y | −283 to −346 | 283 to 346 |

The tool also has a second set for AL2 with 450 to 550. Which gun uses it was not worked out.

**Accelerating voltage in kV. Lethal. Only for people with the right probe and training.**

| Set | 30 | 20 | 10 | 5 | 3 | 2 | 1 | 0.5 |
|---|---|---|---|---|---|---|---|---|
| Allowed | 29.4–30.6 | 19.6–20.4 | 9.8–10.2 | 4.9–5.1 | 2.94–3.06 | 1.92–2.08 | 0.96–1.04 | 0.48–0.52 |

**Vacuum times**

| Step | Time |
|---|---|
| Wait to Ready (cold start) | 15 to 20 min |
| Vent to Evac | 1:15 to 1:30 min |
| Vent to Ready | 1:50 to 2:15 min |
| Leak test | 25 to 47 s |
| DP and RP off | under 5 min |

Slower than this points to a leak, a tired pump or an oil problem. *[I]*

## Hidden functions

| Function | How | Status |
|---|---|---|
| Start and stop the helpers | Menu of the SEMMGR32 icon next to the clock | Read in the code *[SEMMGR32 407529]* |
| Debug text | `C:\SEM\JEOL\ADJUST\dbmon.exe`. Shows every value that changes, by name. [How to read it](3-messages-and-troubleshooting.md#see-what-happens-inside-dbmonexe) | Works *[E: virtual-sem]* |
| Main window without a microscope | `semgui.ini` `[Debug] Emulation=ON` | Works *[E: virtual-sem]*. Opens without `SEMMGR32.EXE` and sends nothing. The values shown are meaningless and HT is grey. Good for looking at the menus |
| Menu Debug with [Setup Video](7-controls-and-commands.md#pictures): position of the live picture | `semgui.ini` `[Debug] Debug=ON` | Works *[E: virtual-sem]* |
| Own program on the report button | `sem.ini` `[System] UserMode` not 0, and the program in `semgui.ini` `[Expert] AppName`. The Report button then starts it. A useful place for your own tool | Works *[E: virtual-sem; Jsm5000 4734CA, 46E39A]* |
| Disable the 150 µA switch-off | `semmgr.ini` `[HT] OVERCURRENT` | **Do not use** |

No password or service log-in was found.
