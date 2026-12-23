# PC software 5.26

What the PC programs do, what every setting means, what each message is triggered by, and what a replacement would have to do. Read from the program code, and partly checked by running the software with a [simulated microscope](../tools/virtual-sem/README.md). **Nothing here has been tried on a real one.**

This is the software Filipe's microscope runs, according to Filipe. The copy read here comes from a JSM-5610LV disc. These pages hold for 5.26 only. The older [4.04](../4.04/README.md) is very similar, see [other versions](../README.md).

**Something does not work? Go to [3-messages-and-troubleshooting.md](3-messages-and-troubleshooting.md).**

| File | Contents |
|---|---|
| [1-programs.md](1-programs.md) | The programs, how they start and how they fit together |
| [2-settings.md](2-settings.md) | Settings files, what each setting does, which ones do nothing |
| [3-messages-and-troubleshooting.md](3-messages-and-troubleshooting.md) | Every message and its trigger, symptoms, checks |
| [4-service-tools.md](4-service-tools.md) | Adjustment tools, hidden functions, **factory acceptance values for lens currents and voltages** |
| [5-replacing-it.md](5-replacing-it.md) | How the parts talk, and what new software would need |
| [6-eds-reports-album.md](6-eds-reports-album.md) | EDS connection, report program, image album, the text files next to pictures |
| [7-controls-and-commands.md](7-controls-and-commands.md) | What each button sends to the microscope, and how the program measures |
| [8-file-formats.md](8-file-formats.md) | User files, recipes, stage files, pictures and their text files |
| [9-other-computers.md](9-other-computers.md) | Running 5.26 and 4.04 on newer or virtual computers |
| [10-library-functions.md](10-library-functions.md) | All functions of `SEM32.DLL`, both versions compared |
| **[11-network-control.md](11-network-control.md)** | **Your own programs control the microscope and save pictures, with a JEOL server from the same CD** |
| [12-scan-calibration.md](12-scan-calibration.md) | JEOL's 11 steps for picture size and position, with currents and test points for the scan boards |
| [13-other-models.md](13-other-models.md) | Which other JEOL microscopes this software runs, and which of them are relatives of the JSM-5600 |
| [14-normal-values.md](14-normal-values.md) | JEOL's target values: load current for each voltage, first settings, positions in the standards holder |
| **[15-first-ht-on.md](15-first-ht-on.md)** | **Check before the first HT ON with a new or restored PC, so that the filament does not burn** |
| [listings/status-numbers.tsv](listings/status-numbers.tsv) | JEOL's names for all status numbers of the microscope |
| [listings/settings.tsv](listings/settings.tsv) | Every setting: default, value on the disc, programs, effect, 4.04 compared. A table for a spreadsheet |
| [checksums.txt](checksums.txt) | Identifies the original files |

## Key findings

1. **The PC is part of the protection.** Switching HT off above 150 µA is done only by the PC, and only while both `SEMMGR32.EXE` and the main window work. *[SEMMGR32 4064F0; Jsm5000 4B7475]*
2. **The operation panel is ignored after a standard installation.** `[OKB] OKB=ON` is missing from the supplied `semmgr.ini`, and the default is off. Tick it in `Option.exe`. *[SEMMGR32 408122]*
3. **The panel is looked for only once, when `OKB.EXE` starts.** If that fails, no message appears. *[OKB 402C70]*
4. **The main window closes without a message if the start takes longer than 120 s.** *[Jsm5000 5D8306–5D8391]*
5. **Most start-up failures are not reported.** Only "ASPI for windows failed init" and "Not found SEM" are. *[SEM32 10029990]*
6. **The wrong mains frequency setting is sent to the microscope at every start.** It is `[POWERSYNC] FEQ` in `adjust.ini`. Supplied value: 50. *[SEM32 1000DEE0]*
7. **`adjust.ini` and the tables next to it belong to one microscope.** The supplied files are only examples. Back up the ones on a working PC. [Real data of a JSM-5600LV](../JSM-5600-floppies/README.md#the-backup-data) differs in nearly every value.
8. **A final test tool on the disc gives JEOL's own limits** for lens currents, gun alignment currents and accelerating voltage. See [acceptance values](4-service-tools.md#factory-acceptance-values).
9. **The status of the microscope is open to the network.** `SEMMGR32.EXE` sends it to anyone who connects to port 22301. No password check was found. *[SEMMGR32 40A3B0]*

## Earlier claims, checked in this software

| Claim | Result |
|---|---|
| `OKB.EXE` looks for the panel only at its start | **Confirmed.** Up to 16 tries, then the program ends |
| HT is switched off above 150 µA | **Confirmed.** Not during automatic gun control, and it can be disabled |
| It has the collector command of HT V1.21 | **Confirmed.** Menu Tools, Neutralizer sends `69 00` or `69 01`. *[SEM32 10012018]* |
| `FEQ` in `adjust.ini` affects the scan timing of EOS V1.34 | **Confirmed on the PC side.** It sends `57 00` for 50 Hz and `57 01` for 60 Hz. The effect is in the [EOS V1.34 pages](../../Boards/CD-electron-optics/EOS-V1.34/README.md) |
| It cannot control a microscope with FIS V1.32 (terminus', not Filipe's) | **Supported.** Bus messages use SCSI commands that V1.32 does not know. `SEM32.DLL` has no older way of sending and does not check the version. *[SEM32 10021AEE]* |

## How far to trust each statement

| Mark | Meaning |
|---|---|
| SEM32 10012018 | Read in that program at that address |
| [E: virtual-sem] | Seen by running JEOL's program with the [simulated microscope](../tools/virtual-sem/README.md) |
| [I] | Inferred, not proven |
| no mark | Read in the settings files, the help file or the program's own texts |

Not worked out: the programs that are missing on the disc (`MPS_GUI.EXE`, `LibJED.DLL`). The disc also holds `EXCS_V116` ([network control](11-network-control.md), useful) and `MD-100_R7J`, web pages and viewer of a network camera with a Japanese manual. It is not for the JSM-5600.
