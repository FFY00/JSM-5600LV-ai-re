# Controlling 5.26 over the network

**A small JEOL program on Filipe's own CD, `EDSI.EXE` 1.0.2.0, lets other software control the microscope while JEOL's program is running.** It can set voltage, focus, magnification, signal and vacuum mode, move a motor stage, and save pictures. JEOL supplied it for later models, but it works with 5.26. *[E: tested with 5.26 and the [simulated microscope](../tools/virtual-sem/README.md), **never with a real one**]*

It is a newer version of the [`EDSI.EXE` of 4.04](../4.04/1-network-control.md), with the same message format and the same basic commands.

> **⚠ There is no password. Anyone who reaches TCP port 22300 can switch HT on, change to low vacuum and move the stage.** Use a direct cable or a separate network, and block the port everywhere else.

## Which version

The CD folder `EXCS_V116` holds two, in English and Japanese:

| Folder | Version | With 5.26 |
|---|---|---|
| `v6.00--6.70(6000)` | **1.0.2.0**, May 2003 | **Everything tried works. Use this one** |
| `v6.71--(6000)&v1.00--(5700)` | 1.1.6.0, November 2006 | Control works. **Pictures always go to `C:\SEM\IMAGE\image.bmp`**, because it writes its request to another settings file. Six more commands, below |

Every library function that they call exists in the `SEM32.DLL` of 5.26. JEOL's text names only the JSM-6x60 series and the JCM-5700.

## Installing

`Setup.exe` was not tried. By hand:

1. Unpack `_SETUP.1` with [unpack.py](../tools/virtual-sem/unpack.py). It holds one file, `EDSI.exe`. Copy it to `C:\SEM`.
2. Add two DWORD values to the registry, both 1. On 64-bit Windows and in Wine they go under `HKLM\SOFTWARE\Wow6432Node\JEOL`.

| Key | Value | For |
|---|---|---|
| `HKLM\SOFTWARE\JEOL\Edsi\Settings` | `EnableEdsi` | Basic commands |
| `HKLM\SOFTWARE\JEOL\Webs\Settings` | `EnableWebs` | The additional commands, with pictures |

3. Start the microscope software as usual. `SEMMGR32.EXE` starts `EDSI.EXE` when one of the two is 1.
4. From another computer: `python3 semnet.py ADDRESS status`. It only reads.

To switch it off, set both values to 0.

## The client, semnet.py

[semnet.py](../tools/semnet.py) runs on any computer with Python and needs nothing else. It is also a module for your own scripts.

| Command | Does |
|---|---|
| `status`, `vacuum`, `stage` | Read only |
| `kv 15`, `mag 1000`, `wd 20`, `scan 1` | Set one value |
| `auto focus`, `auto stigma`, `auto acb` | Start an automatic function |
| `save 'C:\SEM\IMAGE\name.tif'` | Waits for one picture and saves it on the microscope PC as `.bmp`, `.tif` or `.jpg`, plus the usual [text file](6-eds-reports-album.md#the-text-file-next-to-every-picture). `notext` leaves the scale bar and text out of the picture |
| `ht on`, `ht off` | High voltage |
| `send FXSR` | Any command, raw reply |

**A loop of `save` and other commands is enough for series of pictures** at different focus, voltage, magnification or stage positions. Pictures do not travel over this connection. Share the folder to fetch them.

## Additional commands

The basic ones are on the [4.04 page](../4.04/1-network-control.md#commands). These need `EnableWebs`. Numbers are 16-bit, high byte first. *[D: table at 412268 in 1.1.6.0]*

### Pictures and scan

| Command | Data | Does |
|---|---|---|
| **`ISAV`** | text (0 = with scale bar and text, 1 = without), format (2 BMP, 3 TIFF, 4 JPEG), file name, zero | **Saves a picture. The reply comes when it is saved,** or after 180 s. Give BMP names without ending |
| `IFSS`, `IFFS` | file name, zero | Start the same without waiting, always BMP without text. `IFSS` takes the next complete picture, `IFFS` about one picture later *[I, from the times 8 and 19 s]* |
| `IFSR` | none | 1 while a picture is being saved |
| `DXRS` | **0 to 3 = buttons Scan 1 to 4** | Scan speed. View cannot be chosen |
| `PIST` | none | **Asks for the model.** Two bytes, here `56 00` for a JSM-5600. Changes nothing, so it is a good first test of a connection. Not in 4.04 *[E]* |
| `IFRZ` | -1 = ask, 0, 1 | Freeze |
| `WSCS` | X, Y | Moves this point of the 640 × 480 picture to the centre with the image shift, `EOS 0E 01`. Does nothing more in a direction where the shift is at its end. It always answers "good" *[E]* |
| `ERAS` | degrees + 180 | Scan rotation |
| `XRFX` | file name of a recipe | Loads the recipe, with full path. Takes about 7 s. **It also sets the voltage, with HT on too, without asking** *[E]* |

**⚠ With Scan 1 no picture ever comes.** The software [never fetches the picture in Scan 1](7-controls-and-commands.md#pictures). `ISAV` then waits for 180 s, and later picture commands fail until the software is restarted. View and Scan 2, 3 and 4 work. `semnet.py save` changes from Scan 1 to Scan 2 by itself. *[D: Jsm5000 4C5692; E: all five buttons]* (An earlier version of this page blamed View. That was wrong, from a fault in the simulator.)

### Beam and signal

| Command | Data | Does |
|---|---|---|
| `EMGD`, `EOCD`, `EOFD` | steps, + or - | Magnification, focus coarse, fine, as with the knobs |
| `ESXD`, `ESYD` | steps | Stigmator X, Y |
| `DSCD`, `DSBD` | steps | Contrast, brightness |
| `ECCS` | below 10000 | Condenser lens, with a correction that was not studied |
| `EAAS` | 1 = ACB, 2 and 3 = stigmator, 4 = focus, 5 = focus in its second mode, 6 and 7 = stigmator modes 2 and 3 | Starts an automatic function, does not wait |
| `EAAR` | none | Automatic function that is running. 0 = none |
| `PNEL` | key, steps | Buttons and knobs of a panel: 11 to 22 are brightness, contrast, stigmator Y, X, magnification, fine focus, each + then -. 100 to 103 choose or ask Scan 1 to 4 |

### Vacuum and stage

| Command | Data | Does |
|---|---|---|
| `FLVR` | none | Five numbers: mode (1 = low), needle valve step, orifice, control (1 = automatic), pressure |
| **`FVMS`** | 0 or 1 | **High or low vacuum mode.** No question on the screen |
| `FPMS` | -1, 0, 1 | Needle valve by hand, one step |
| `FPAS` | 1 to 270, in Pa | Searches this pressure |
| `WJOY` | axes, direction, speed | Moves the stage until `WDSS`. Axes 0 = X and Y. **It stops only at the limit switches** |

### Only in 1.1.6.0, and basic there

`EISS` fine image shift X, Y. `EGTS`, `EGSS` gun tilt and shift X, Y, -128 to 127. `EGAS`, `EGAR` start and watch automatic gun alignment. `EXAS` with FFFF blanks the beam, with 0 shows it, and its reply also has gun, blanking and scan rotation.

## What the simulation showed

| Question | Answer |
|---|---|
| Does it check the vacuum before HT ON? | **No.** It always sends the command. The boards decide |
| Are stage limits checked? | **For `WABS` and `WRES`, yes, by JEOL's stage program.** X = 99 and Z = 3 were not carried out. **But the reply still says "good".** So read the position afterwards with `WSTR` |
| A command while the stage moves? | Ignored, also with the reply "good" |
| Order of the axes | X, Y, T, Z, R, confirmed |
| Does the main window follow? | Yes, it shows the new values |
| An unknown command | Comes back unchanged. That is not an answer |
| Several commands at once | They wait for each other |

*[E: 5.26, both `EDSI.EXE` versions, and the real stage program V4.01 in its simulator]*

## Not known

- Behaviour with a real microscope, above all the time for a picture.
- Whether `Setup.exe` checks the version of the microscope software.
