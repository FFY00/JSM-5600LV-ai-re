# The functions of SEM32.DLL

`SEM32.DLL` does all the talking to the microscope. JEOL's own service tools call it, and other programs can too. **Every exported function of 5.26 (694) and 4.04 (634) is in [listings/functions.tsv](listings/functions.tsv)**, a table for a spreadsheet:

| Column | Contents |
|---|---|
| function, arguments | `i` integer, `p` pointer, `f` and `d` floating point |
| no. 5.26, no. 4.04 | Number in the library. **They differ between the versions, so call by name** |
| 4.04 compared | Same bytes, different, or only in one version |
| sends or reads | The commands it produces. `..` is what changes with the arguments. `HT[1] 40 ..` is a bus message to the HT board, `C8 82` reads a value |
| settings | Lines of the `.ini` files it reads or writes |
| used by | JEOL's programs that name it. Empty = no program of the disc uses it |

*[Made by a script: commands from running the library in an [emulator](../../Communication/pc-to-hardware/README.md) with several values for each argument, the rest from its code. A function that needs a special situation may show nothing. All tried values are in the [long list](../../Communication/pc-to-hardware/listings/all-functions-5.26.txt).]*

## Reading the names

| Start or end | Meaning |
|---|---|
| `Get` / `Set` | Read or change. `Get` often answers from memory and sends nothing |
| `...Abs`, `...Rel` | Absolute value, or a step from the present one |
| `Req...` | Asks a board. The answer comes later through `SEMMGR32.EXE` |
| `Load`, `Save`, `Store`, `Preset`, `Cancel` | Adjustment values between memory and the `.ini` files |
| `Start`, `Stop` | Automatic functions, scan, stage |
| `...Adj...` | For the service tools |

## How the versions differ

603 functions send the same bytes in both. 61 are new in 5.26, and one, only in 4.04, is gone. 24 differ. Most of these differ for three reasons:

| Difference | Effect |
|---|---|
| **The backscatter filter,** `EOS 51` | **4.04 uses filter 1 for the fast scans** while the contrast is below half scale, and 3 for slow scans. **5.26 uses 3 for all scans on a JSM-5600** and 1 only on two other models. So a fast backscatter picture may look different after the update. *[4.04: 1001702A; 5.26: 10019E76]* |
| The collector message `HT 69` | Sent only by 5.26 |
| 4.04 reads the magnification mode back in more places | None known |

The library calls the low two bits of `EOS 51 nn` **filter** and the next one **gain** (`sem_SetFilter`, `sem_SetGain`).

## Functions no JEOL program on the disc uses

About 120. Many are left over or prepared for other models. Worth knowing:

| Function | What it does |
|---|---|
| `sem_StgJoystick` | Moves the stage in 8 directions, for a joystick |
| `sem_SetStagePosXYAbs`, `...Rel` | Stage moves for other programs |
| `sem_GetPixelSize` | Size of one pixel: 200 divided by the magnification, in µm *[128 mm ÷ 640 pixels ÷ magnification]*. The rule of the [measurements](7-controls-and-commands.md#how-the-program-measures) |
| `sem_StartAcqScan`, `sem_CheckAcqEnd` | One picture for another program (`[EPSON]` in `semmgr.ini`) |
| `sem_SetMplMode`, `sem_SetIntegrationMode`, `sem_GetEbsdStatus` | Options that are not in this package: stage recipe points, picture integration, EBSD |
| `sem_SetLogData`, `sem_GetSemStatePtr` | Empty. That is why [`[LOGFILE]`](2-settings.md#settings-that-do-nothing) does nothing |
| ⚠ `sem_SetTxChr` | **Do not call.** Its message to EOS starts with `40 01`, and every board hears it. On the HT board `40 01` alone means HT ON. HT V1.21 ignores this longer one *[tested in the bus simulator]*. Other versions are not tested |

## Calling it from another program

- 32-bit Windows program, standard calling convention (`stdcall`).
- Start `SEMMGR32.EXE` first. It connects, sends the start values and keeps the values up to date. The library shares its memory between all programs that use it. *[section `shared` of the library; I for the order]*
- `sem_CheckInit` tells whether that has happened *[I, from its name and use]*.
- **Safety functions are not in the library.** `sem_SetHT` switches HT on in any vacuum state. The main window does the checks. The boards still have [their own](../../Boards/BJ-high-voltage/HT-V1.21/README.md).
- Tested without risk with the [simulated microscope](../tools/virtual-sem/README.md).
