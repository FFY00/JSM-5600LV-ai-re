# Messages and troubleshooting

## Start here

| Symptom | Go to |
|---|---|
| The main window does not open, or closes by itself | [Start problems](#start-problems) |
| The operation panel does nothing | [Panel](#operation-panel-does-nothing) |
| HT will not switch on, or switches off | [HT](#ht) |
| A message is on the screen | [Messages](#messages) |
| Anything else, or a fault that comes and goes | [Log of JEOL's programs](#see-what-happens-inside-dbmonexe) |
| Values show, but buttons do nothing | [Buttons](#buttons-do-nothing) |
| **Program reacts to nothing, HT button included** | A stuck board or bus. A [JSM-5610LV did this](../../Research/software.md#5-a-jsm-5610lv-that-freezes-with-ht-on). [Other ways to switch HT off](../../Boards/BJ-high-voltage/HT-V1.21/README.md#how-to-switch-ht-off-and-what-protects-you-if-that-fails) |
| Monitor on the capture card stays black, or only 640 × 480 | Empty battery on the main board, or changed BIOS settings. [A real case](../../Research/software.md#8-a-jsm-5600-on-windows-xp-dead-and-repaired-in-october-2026) |
| Live picture is missing, everything else works | The video capture card or its cable (NP3, VIDEO 1 on the rear), not SCSI. *[schematic sheet 48]* |

## Start problems

| What you see | Cause | Check |
|---|---|---|
| "ASPI for windows failed init" | The ASPI driver is missing or does not start | Install `ASPI32.EXE` from the `SCSI` folder of the disc. Is a SCSI card listed in Windows? |
| "Not found SEM" | No SCSI device calls itself `JEOL` | Is the microscope on, and was it on **before** the software? Then cable, terminator, SCSI address. The device should show in the start list of the SCSI card. Then the board with the FIS CPU: [NP](../../Boards/NP-image-memory/FIS-V3.14/README.md) in Filipe's machine, [NM](../../Boards/NM-image-processor/README.md) in terminus' |
| Splash picture, then nothing after about 2 minutes | `SEMMGR32.EXE` was not ready within 120 s | Is a message box hidden behind the splash picture? Is an old `SEMMGR32.EXE` still running? End it and start again. **On Filipe's machine, also a [stopped bus](#the-start-takes-longer-than-2-minutes)** |
| "Disconnected !!" during use | One poll failed. SCSI answers must come within 5 s. The main window is already gone when the box appears *[E: virtual-sem]* | Microscope power, SCSI cable, FIS CPU restarted (NP board in Filipe's machine). The software must be started again |
| "Run-time error '70': Permission denied" when you add a recipe or a user | The Windows version does not allow [`SendKeys`](9-other-computers.md#what-stands-in-the-way-on-a-new-computer) | **HT may still be on.** End the program, then check HT on the console |

### The start takes longer than 2 minutes

**On Filipe's machine (FIS V3.14) this may mean that the bus between the boards is stopped.** The numbers are calculated from the programs. Nobody has tried it. *[I]*

- `SEMMGR32.EXE` sends all start-up commands before it reports "ready". *[SEMMGR32 406743]*
- 226 of them wait for an answer from a board. FIS V3.14 gives up after 1 s, and the library tries 8 times. That is about 9 s for each command. *[[PC to microscope pages](../../Communication/pc-to-hardware/3-running.md#fis-v314-filipe)]*
- **About 14 unanswered commands use up the 120 s.** So one silent board could be enough. If no board answers, the whole start would take about half an hour.
- The main window is gone by then, but `SEMMGR32.EXE` may still be sending. End it before the next try.

What to do: check the [bus](../../Communication/inter-board-bus/5-troubleshooting.md) before the PC. On terminus' machine (V1.32) this delay does not happen, because V1.32 never reports a silent board.

**"Disconnected !!" closes the PC programs. It does not switch HT off,** because the connection is gone. *[SEMMGR32 406743, timer 1; I]* Check the state on the microscope itself.

## Operation panel does nothing

1. Is `[OKB] OKB=ON` in `semmgr.ini`? It is missing after a standard installation.
2. Is `[OKB] PORT` the right port? The supplied value is `COM1`.
3. Was the panel on and plugged in when the software started? If not, restart the software, or only `OKB.EXE` from the menu of the SEMMGR32 icon next to the clock. After a failed search `OKB.EXE` has ended, so the port is free.
4. Still nothing: test the panel alone with a serial terminal, see [OKB troubleshooting](../../Boards/HJ-operation-panel/OKB-V1.02/3-troubleshooting.md).

`dbmon.exe` shows "okb connection error" if the panel did not answer. *[OKB 402C70]*

## HT

**The HT button only works when the vacuum status is Ready.** Otherwise the PC beeps and sends nothing. *[Jsm5000 46CC00]* So a beep means: look at the vacuum, not at the HT board. **This also blocks switching HT off.** If HT is on and the vacuum is not Ready, close the program: that sends HT OFF in any vacuum state. *[E: virtual-sem]*

**The Vent button does not switch HT off.** It sends only the vent command, `43 01`, without a question. *[E: virtual-sem]* The boards must do the rest: EVAC opens the HT READY contact and the HT board switches itself off. *[simulated with the real programs, see the [HT pages](../../Boards/BJ-high-voltage/HT-V1.21/README.md)]* **Switch HT off yourself before you vent.**

**The PC switches HT off once** when all of this is true: *[SEMMGR32 4064F0; Jsm5000 4B7475]*

- the load current is above 150 µA. The first value that counts is `C2` = 151.6 µA, because `C1` = 150.8 is rounded down to 150 *[E: virtual-sem]*
- automatic gun control is not running
- `[HT] OVERCURRENT` is ON

**All three are tested.** *[E: virtual-sem, load current set to 153 µA]*

| Case | HT OFF |
|---|---|
| Normal | Sent |
| `OVERCURRENT=OFF` | **Never, and no message** |
| Automatic gun alignment | **Not while it runs.** Sent 0.8 s after the V50 processor reports the end. **If that processor hangs, the protection stays off** *[I]* |
| Filament Auto | Sent during the first 10 s, while the HT board tests the filament. Later as above |

So stay at the microscope during a gun alignment. It checks 5 s after HT ON and 0.5 s after each change of the load current. Then "FILAMENT ABNORMAL." appears. HT OFF is sent without waiting for the OK. **[4.04 waits for the OK](../4.04/README.md#differences-that-matter).** After the OK the window for changing the filament opens. *[E: virtual-sem]* See [HT V1.21 troubleshooting](../../Boards/BJ-high-voltage/HT-V1.21/3-troubleshooting.md) for causes.

## Buttons do nothing

**The software shows what the microscope reports, not what you clicked.** If values are shown but no button has an effect:

- **Only on machines like terminus', with an NM board:** the FIS firmware may be too old. V1.32 ignores the commands of 5.26 and answers "good", so no error appears. **This is not the cause on Filipe's machine:** V3.14 accepts them. *[[from its dump](../../Communication/pc-to-hardware/1-links.md#new-way-fa-pc-software-404-and-526)]* See [FIS V1.32](../../Boards/NM-image-processor/FIS-V1.32/3-troubleshooting.md#pc-software-that-does-not-match).
- The board for that function may not answer on the internal bus. The PC then tries up to 8 times and gives up **without a message**. *[SEM32 10021AEE]* With V3.14 that can take about 9 s for each command. V1.32 answers "good" at once.
- The automatic functions do nothing, without a message, during beam blanking, external scan, a photo, or another automatic function. *[SEM32 10002BC2]*

## Gun alignment changes only the filament

Automatic gun alignment reports "finished", but tilt and shift stay as they were.

**Look at `[System] Type` in `sem.ini` first.** With `JSM-5610`, which the disc installs, AUTO V2.05 skips tilt and shift. With `JSM-5600` it does all three. See [the model name](2-settings.md#the-model-name). *[SEM32 1002A157; emulated with AUTO V2.05; not tested on a microscope]*

## Messages

"Code" is the vacuum error number that the EVAC board reports. The causes on the board side are in the [FH pages](../../Boards/FH-vacuum/README.md).

### Vacuum

| Message | Code | Trigger |
|---|---|---|
| COOLING WATER FAILURE. | 1 | EVAC |
| DP TEMPERATURE LOW. | 2 | EVAC |
| DP HEATER FAULT. | 3 | EVAC |
| EVACUATION FAILURE. | 4 | EVAC. The text points to the O-rings of gun and stage |
| RP STOPPED. | 5 | EVAC |
| VENT UNABLE. | 6 | EVAC. The vent lock signal of an accessory is on, see [AT board](../../Boards/AT-accessories/README.md) |
| Please close the airlock valve. | 7 | EVAC |
| Airlock chamber evacuation suspended | 8 | EVAC |
| ILLEGAL OPERATION | 9 | EVAC, about valves or ion pump. Other gun types |
| Turn off the CRUE and close the airlock valve | 0A | EVAC, cryo unit |
| TURBO PUMP TROUBLE, ROTATION SPEED LOW | 10, 11 (hex) | EVAC. Machines with turbo pump. Code 12 closes the second one |
| Vacuum system trouble. | 80 (hex) and above | EVAC. The window shows the error code **in decimal**: EVAC fault B7 appears as 183. **Write it down** |
| VALVE CONTROL FAILURE. | | LV board. **Two causes, same text:** the needle valve is locked (`71 09`, register 08), or the pressure search took too long (`71 0A`, register 0C). After a lock, OK sends `71 03`, which frees the valve. After a failed search OK sends nothing. *[E: virtual-sem]* See [FP pages](../../Boards/FP-low-vacuum/README.md) and [the manual](../../Documents/manuals.md#alarms) |
| **An empty box** | 0B, 0F, 13 to 7F | EVAC sent a code that the program has no text for. Tried: 0B, 0F, 13, 20, 7F. *[E: virtual-sem]* |
| Switch to High / Low vacuum mode. | | Question after a click on the vacuum mode |

*[Jsm5000: numbers 4B61F7, 4B658F, 4B66D7; texts 5D09C5]*

### HT and filament

| Message | Trigger |
|---|---|
| FILAMENT ABNORMAL. | Load current above 150 µA. HT has been switched off, except in [4.04](../4.04/README.md#differences-that-matter) |
| FILAMENT BURNT OUT. | The microscope reports filament state FF. HT is not switched off by this. Automatic gun control is stopped. *[SEMMGR32 401375, register 17]* |
| HT OFF. | An automatic function was started while HT is off. *[SEM32 10002BC2 and others]* |
| Insufficient Filament Heating | Automatic gun alignment was started, but the filament is not at its working point. *[SEM32 1000315A]* |
| Do you switch the filament mode? | Change between W and LaB6 |
| Current filament mode is set for LaB6 / W | Reported by the LaB6 gun option |
| Please wait for the gun chamber pressure | HT with the LaB6 gun before its vacuum is good |
| EVAC UNABLE | LaB6 gun option, valve or ion pump |

### Others

| Message | Trigger |
|---|---|
| SETTING UP MICROSCOPE. | A user file or recipe is being loaded. Normal |
| EXT SCAN RUNNING. | Exit during external scan |
| EXT SCAN UNABLE. | The text exists, but no place that shows it was found |
| NO ATTACHMENT INSTALLED. | An attachment (register FE) is reported as missing |
| ILLEGAL INSTALLATION OF THE SCU | Register FD |
| Touch Sensor detected Stage collision. | The stage program reports a collision |
| Please remove the specimen holder before press the Start button. | Stage Initialize. **Do it,** see [the origin search](../../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md) |
| File not found, File not exist, Parameter file is not found, Please change a file name | Loading or saving a file |
| Insert backup diskette in Drive A: | Install Users File in the menu File |
| Sorry, unexpected error occurred | The program's own text for any fault it did not expect. Also in `DTP.exe` and `Image.exe` *[I]* |

**Other programs.** `SEM32.DLL` and `SEMMGR32.EXE` only have the three messages in [start problems](#start-problems). `OKB.EXE` and `MS.EXE` have none: **a missing panel or stage gives no message.** The report and album programs only show standard Windows messages. *[all calls of `MessageBox`]*

The program looks for the vacuum code on every change, so **a message can come back after you close it** if the fault remains. *[I]*

## See what happens inside: dbmon.exe

**JEOL's programs always write a log of every change and every communication fault. `C:\SEM\JEOL\ADJUST\dbmon.exe` shows it.** It changes nothing, and it can be started at any time in a command window. *[E: virtual-sem]*

| Line | Meaning |
|---|---|
| `recv = Accv 9000` | The microscope reports a new value, here 9000 V |
| `dll = ...` | A PC program changed the value |
| `RS485 no reply` | **A board did not answer,** the library tries again. Many of these: [slow start](#the-start-takes-longer-than-2-minutes) |
| `485COM Busy`, `RS485 buffer full` | FIS cannot take the message yet, the library tries again |
| `Retry`, `NG` | Tries again, or gave up |
| `SCSI PowerON or Reset` | **FIS was restarted** |
| `NO SS_COMP`, `SS_ERR` | The SCSI card reports a fault |
| `Found Sem`, `Not found Sem` | Search for the microscope at the start |

The number in front is the program. All value names, with their numbers, are in [listings/status-numbers.tsv](listings/status-numbers.tsv). The same numbers arrive on [network port 22301](5-replacing-it.md#status-over-the-network). *[Texts: SEM32 10021AEE, 10021475, 10022BB9; SEMMGR32 401375]*

**For a fault that comes and goes,** let `dbmon.exe` run and note the last lines.

## Before you change a working PC

1. Copy `adjust.ini`, `gunbias.ini`, `Lbg.ini`, `stigma.ini`, `afcalin.ini`, `semmgr.ini`, `sem.ini`, `semgui.ini` from the Windows folder, and `C:\SEM\USER`.
2. Better: make an image of the whole disk.
3. After a new installation, put the first five back. `AdjInst.exe` does this from a diskette in drive A. It copies `Adjust.ini`, `Afcalin.ini`, `Gunbias.ini`, `Stigma.ini`, `Lbg.ini` and `General.usr`. **It does not restore `sem.ini`,** so check [the model name](2-settings.md#the-model-name) by hand.
4. Run `Option.exe`, `ComPort.exe` and `PwrSync2.exe`, or compare `semmgr.ini` and `adjust.ini` with the old ones.
5. **Before HT ON, do the [filament check](15-first-ht-on.md).** Do not copy the filament value in an old `seminfo.ini`.

**If these files are lost, magnification, picture position, gun bias, focus and stigmator alignment must be adjusted again.** The microscope boards do not keep a copy. *[I: the PC sends the values at every start]*
