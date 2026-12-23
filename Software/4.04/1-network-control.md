# Controlling the microscope over the network: EDSI.EXE

`EDSI.EXE` lets an EDS (X-ray analysis) computer control the microscope. It is a small server with 39 commands. **It is also a ready-made way for your own software to control the microscope without replacing the JEOL programs.** *[I]*

**Read from the program code of version 1.0.0.1. Not tried.** Addresses are in `EDSI.EXE`.

> **⚠ It has no password. Anyone who can reach the port can switch HT on, change the voltage and move the stage.** Block port 22300 or keep the PC off the network when it is ON.

## Switching it on

| | |
|---|---|
| Setting | `[EXT] EDSI=ON` in `semmgr.ini`. Default OFF *[401630]* |
| Started by | `SEMMGR32.EXE` |
| Port | **TCP 22300**, on all network connections of the PC, up to 20 clients *[407590, 406C20]* |

**With 5.26:** the program is not on that disc, but 5.26 still tries to start `edsi.exe`. It needs the registry value `EnableEdsi` = 1 under `HKLM\SOFTWARE\JEOL\Edsi\Settings` for that. *[SEMMGR32 5.26 40832C]* Every function the old `EDSI.EXE` calls still exists in the library of 5.26, so it may work there. *[I, not tried]*

## Message format

Request and reply look the same. Numbers are high byte first, decimals are 32-bit floating point. *[401CE0, 406200]*

| Bytes | Contents |
|---|---|
| 0–1 | Length of the whole message, 16 or more |
| 2–5 | `42 53 21 61` in replies. Not checked in requests |
| 6–9 | Command, four letters |
| 10–11 | Length of the data. **`FFFF` in a reply = failed.** In a request byte 10 must be 0, because it ends the command text |
| 12–15 | Not used |
| 16– | Data |

One command at a time: a slow command keeps all clients waiting. The automatic functions answer only when finished, after at most 20 s.

## Commands

Offsets count from byte 16. "16-bit" is a whole number, "float" a decimal.

### Beam

| Command | Data | Does |
|---|---|---|
| `FXSR` | none | Reads HT state, voltage, working distance |
| `FEBS` | 16-bit: 1 or 0 | **HT on or off** |
| `FVAS` | float, kV | Sets the voltage, moved to the nearest step from 0.3 to 30 kV |

Reply: at 2 the HT state (0 = off, 1 = off but vacuum ready, 2 = on), at 4 the voltage in kV (float), at 34 the working distance in mm (float). *[401D90, 401F40, 4020F0]*

### Lenses, magnification, automatic functions

| Command | Data | Does |
|---|---|---|
| `ECLS` | 16-bit, 0 to 4095 | Condenser lens (spot size) |
| `EOCS`, `EOFS` | 16-bit, 0 to 4095 | Objective lens coarse, fine |
| `EOWS` | float, 5 to 48 mm | Working distance |
| `ESMS` | two 16-bit, -2048 to 2047 | Stigmator X, Y |
| `EMGS` | 32-bit | Magnification, 18 to 300000, moved to the nearest step |
| `EFAS`, `ESAS` | none | Automatic focus, automatic stigmator |
| `ELCS` | 16-bit: 2 | Resets the lenses |
| `EXSR` | none | Reads everything, see below |

Reply of the three `EO` commands: at 2 coarse, at 4 fine, at 10 both in one number (coarse x 4096 + fine), at 14 the working distance (float). `EFAS` and `ESAS`: at 2 the lens, 6 the working distance (float), 10 and 12 the stigmator, 14 the signal, 16 contrast, 20 brightness.

`EXSR`: at 6 voltage (float), 14 working distance (float), 32 condenser, 44 coarse, 46 fine, 48 both, 54 and 56 stigmator, 86 magnification, 106 the model as a letter: `V` = 5600, `U` = 5500, `Y` = 5900. The reply gives a data length 2 too large (114 instead of 112). *[403130]*

### Detectors and signal

| Command | Sets |
|---|---|
| `DSCS`, `DSBS` | SEI contrast, brightness |
| `DRCS`, `DRBS` | The same for signal 1 (REF) |
| `DTGS`, `DTBS` | The same for signal 2 (TOPO) |
| `DCGS`, `DCSS`, `DCBS` | COMPO contrast, suppress, brightness |
| `DHGS`, `DHSS`, `DHBS`, `DHLS` | SHADOW contrast, suppress, brightness, level |
| `DUCS`, `DUBS` | AUX contrast, brightness |
| `DACS` | Automatic contrast and brightness |
| `DDSR` | Reads all 15 values, in the order above |
| `DWCS`, `DWSR` | Selects or reads the signal. Number at 2 in the request, at 20 in the reply |

Data is one 16-bit number. A value for a signal that is not selected is only stored and used later. *[SEM32 10029593]*

### Stage and probe current detector

| Command | Data | Does |
|---|---|---|
| `WABS` | five 16-bit flags, five floats | Moves to a position |
| `WRES` | the same | Moves by a distance |
| `WDSS` | none | Stops the stage |
| `WINR` | none | Reads which axes exist, and their limits |
| `WSTR` | none | Reads the position. At 0: 2 = moving, 0 = still. Then five floats |
| `APLS`, `APCR` | 16-bit | Puts the probe current detector in or out, reads it (at 10) |

The order of the axes is X, Y, T, Z, R, in mm and degrees. *[I, from the limits: 50/-75, 50/-50, 90/-10, 48/5, 360/0]* The flag says which axes to move.

**The commands do not check whether a move is safe,** and the motor stage has only [its limit switches](../../Boards/EF-motor-stage/STAGE-JV4.01/README.md) as protection.

## First test

1. Leave the stage controller off or disconnected, and HT off.
2. Send `00 10 42 53 21 61 46 58 53 52 00 00 00 00 00 00`. That is `FXSR` without data and only reads.
3. The reply should be 70 bytes long and hold the working distance shown in the main window.

*[I. The bytes follow from the format, the test was not done.]*
