# Troubleshooting the PC link

> Everything here is on the PC, the FIS board (NP or NM) and the low-voltage cables. **Do not open the HT boards or the gun for a link problem.** Switch the microscope off before you unplug a SCSI cable or a board.

**Filipe's microscope has no NM board.** The FIS processor is on the NP board and runs V3.14. Terminus' has it on the NM board with V1.32. Where the two differ, both are given. See [which microscope](README.md#which-microscope).

Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Which part is broken?

| What you see | Means | Go to |
|---|---|---|
| "ASPI for windows failed init" | The PC has no working SCSI driver. The microscope was not even asked | [ASPI](#aspi) |
| "Not found SEM" | No device on the SCSI bus calls itself JEOL | [Not found](#not-found-sem) |
| Start takes long, then works | One or more boards do not report a version, 1.6 s each | [Versions](#check-the-versions) |
| Program opens, **values are right, no button works** | Commands do not reach the boards | [No reaction](#values-show-but-nothing-reacts) |
| Program opens, **values are empty or never change** | The board bus stands still | [No values](#no-values) |
| Some commands work, some do not | One board, or lost commands | [Some commands](#only-some-commands-work) |
| **Start picture, then nothing after about 2 minutes** | On Filipe's machine probably a stopped board bus, or EOS that does not report. The start is then not finished within the 120 s that the window waits *[E: `replay314.py`; D]* | [No values](#no-values) |
| The PC crashed or lost its cable **while HT was on** | **HT is still on** | [PC crash](#the-pc-crashed-or-lost-the-connection) |
| EVAC and VENT buttons do nothing after a PC crash | The PC had switched the front panel off | [PC crash](#the-pc-crashed-or-lost-the-connection) |
| "Disconnected !!" | One read of the values failed or took over 5 s | [Disconnected](#disconnected) |
| Stored picture is fine, live picture is missing | A different cable | VIDEO 1 on the rear, and the video card. [Live picture](1-links.md#live-picture) |
| Live picture is fine, stored picture has a wrong stripe or block | A 64 KB block was lost in the transfer. The program does not notice | SCSI cable, terminator |
| Panel dead, PC works | A different cable | [OKB](../../Boards/HJ-operation-panel/OKB-V1.02/3-troubleshooting.md) |
| Motor stage dead, the rest works | A different cable | [Stage](#motor-stage) |

**The start list of the SCSI card is the best first check.** It appears when the PC is switched on, before Windows. A device that starts with `JEOL` must be in it. If it is, the cable, address and FIS processor are fine and the problem is in Windows.

## ASPI

1. Does Windows show the SCSI card without a warning?
2. Install `ASPI32.EXE` from the `SCSI` folder of the JEOL disc.
3. Restart.

## "Not found SEM"

In this order:

1. **Is the microscope on, and was it on before the PC?**
2. **Look at the two bus LEDs,** LD1 and LD2, on the FIS board:

   | | Filipe: NP board | terminus: NM board |
   |---|---|---|
   | Normal | Blink **slowly**, one blink can take 4 s or longer. Watch for a full minute *[C from S: 49]* | Blink |
   | Never change, lit or dark | No bus traffic. See the [checks for this board](../../Boards/NP-image-memory/FIS-V3.14/1-hardware.md#checks-without-the-program) | See [FIS does not start](../../Boards/NM-image-processor/FIS-V1.32/3-troubleshooting.md#fis-does-not-start) |

3. **Address:** it must not be the number of the SCSI card (usually 7) or of another device.
   - Filipe: the STATUS switch on the rear. *[S: 48; F 3.14: F217D]* **Note its position before you turn it.**
   - terminus: the switch on the rear. *[F: F26E9]*
   - Switch the microscope off and on after a change. Both FIS versions read the switch only when they start. *[F 3.14: F217D; F: F26E9]*
4. **Cable and terminator:** both ends of the SCSI chain need a terminator, and the microscope should be at one end.
   - Filipe: the terminator is fixed on the NP board and works without fuse F1. F1 (1 A) only feeds the pin that supplies a terminator at the other end. So a blown F1 matters only if that one has no supply of its own. *[S: 52; the effect is I]*
   - terminus: F1 (1 A) on the NM board supplies the terminator. *[P, I]*
5. **FIS hangs:** if the PC crashed during a transfer, the microscope can wait forever while its LEDs still blink.
   - terminus: only switching the microscope off and on helps. *[E: `abort`, [FIS V1.32](../../Boards/NM-image-processor/FIS-V1.32/3-troubleshooting.md#scsi)]*
   - Filipe: **restart the PC.** A SCSI bus reset frees V3.14, and most SCSI cards do one at start. *[E 3.14; the card is I]* If that does not help, switch the microscope off and on.

## Values show, but nothing reacts

| Check | Result | Cause |
|---|---|---|
| FIS version, on the version page of the software or the chip labels. Filipe: NP U20 and U21, **V3.14, which fits 5.26** *[F 3.14, E 3.14]*. terminus: NM U28 and U31, V1.32 | V1.32 or older with software 5.26 | **They do not fit.** The program starts without an error and every command is lost. *[E: `replay.py`]* Seen on a real microscope with [V1.21](6-real-recording.md#why-nothing-reacted) *[M]* |
| | V3.14 with 5.26 | Go on |
| Own driver, SCSI converter or network bridge between PC and FIS | It hides errors | It must pass on status and sense data. [Rules](5-own-software.md#a-bridge-between-jeols-program-and-fis) |
| Do values change when you use the front panel of the microscope? | No | The bus stands still, see [No values](#no-values) |
| Is the beam blanked, or external scan, photo or an automatic function on? | Yes | Many functions are blocked then |

**This can happen after replacing the FIS board or the PC software.** Compare with [compatibility.md](../../compatibility.md).

## No values

On both microscopes the bus starts only if EOS, HT, AUTO and EVAC all answer. *[F, E; F 3.14, E 3.14]* One dead or unplugged board stops everything, and the PC still sees a healthy SCSI device.

**Filipe's NP board:** check switch S1 as well. Only switch 2 may be OFF among 1 to 4. For the models 5900, 5901 and 5950 FIS starts the bus differently and looks for the column on another connector. [S1](1-links.md#switch-s1-on-the-np-board) *[F 3.14, E 3.14]*

Both microscopes: [listen to the bus](../inter-board-bus/5-troubleshooting.md#listen-to-the-bus). The connectors NM6 and NM7 have the same names on both boards. *[S: 48, 49]* What a missing board looks like: [V3.14, Filipe](../../Boards/NP-image-memory/FIS-V3.14/3-troubleshooting.md#find-the-board-that-stops-the-bus), [V1.32, terminus](../../Boards/NM-image-processor/FIS-V1.32/3-troubleshooting.md#find-the-board-that-stops-the-bus).

If an optional board such as LV dies later, the bus stops too. On V3.14 it runs again about 2 s after the board is back. *[E 3.14]*

## Only some commands work

1. **All commands of one board fail,** and on Filipe's machine each one takes about 9 s: look at that board. Its version is missing too. Which command belongs to which board is in the [command tables](2-commands.md#board-messages).
2. **It changes from start to start:** commands may get lost because the queue in FIS is full. This was seen with V1.32 in the emulator. After a start with wrong magnification, focus or bias, close the program and start it again. *[I]* **Do not click fast or repeatedly.** A university forbids it in its [JSM-5600 instructions](../../Research/communication.md#reports-of-lost-contact-from-other-users), without a reason.
3. **An automatic function ends without effect:** AUTO does not report failure. See AUTO [V2.05](../../Boards/CD-electron-optics/V50-AUTO-V2.05/3-troubleshooting.md) (Filipe) or [V1.24](../../Boards/CD-electron-optics/V50-AUTO-V1.24/README.md) (terminus).
4. **All automatic functions and scan speeds only beep:** the PC is still waiting for the end of an automatic function. See [automatic functions](3-running.md#automatic-functions). They also beep with HT off, a blanked beam or external scan.
5. **Automatic gun alignment changes only the filament:** look at `Type` in `sem.ini`. See [the model name](3-running.md#the-model-name-in-semini).

## The PC crashed or lost the connection

> **⚠ High voltage stays on.** Neither the FIS board nor the HT board switches it off when the PC is gone. *[E 3.14; [HT V1.21](../../Boards/BJ-high-voltage/HT-V1.21/2-operation.md#when-the-pc-or-the-bus-goes-silent), 10 minutes in the emulator, not measured]* The accelerating voltage, the filament and the 10 kV of the detector all stay on. The limit of 150 µA is also gone, because only the PC watches it. **Treat HT as on until you have seen that it is off.** Do not open or touch anything at the gun, the column or the HT parts.

1. Look at the HT lamp on the microscope, if yours has one. A dark lamp alone is not proof.
2. Restart the PC and the JEOL software. Then switch HT off there and check that it shows off. **Lower the filament, wait 3 s, then HT off,** because of a [known fault of the HT board](../../Boards/BJ-high-voltage/HT-V1.21/README.md#read-this-first-the-filament-can-stay-at-full-heat-after-ht-off). **The start of the software also sets the filament,** to the last value used, which it notes in `seminfo.ini` at every change. **And it sets the kV of the last normal exit, with HT still on,** so the voltage can jump, for example from 20 to 30 kV. *[E: whole system, `pc_crashes`]* So wait 10 s after the main window opens before you press HT off. *[D: 1002F569; E: start-up list, line 315; the waiting time is I]*
3. **If the software does not come back quickly, use the main switch of the microscope.** Turning the key switch to START [resets the HT board](../../Boards/BJ-high-voltage/HT-V1.21/1-hardware.md#what-can-reset-this-board) and also switches HT off, but it also resets EVAC, FIS, EOS, AUTO, LV and the ACU, so the vacuum system starts again and the program must be restarted. **The operation panel is not reset.** *[S: 6, 12, 15, 78, 80; [details](../../Hardware/power-on-and-interlocks.md#resets)]* Do not leave the machine alone with HT on and a frozen PC.

**Restarting only the PC does not switch HT off.** Neither the PC nor FIS can reset the HT board. *[S: 15, 49]* If the board bus has stopped too, the HT board ignores HT OFF until the bus runs again. *[HT V1.21, E]* Then only the key switch or the main switch is left.

**The pump-down does not need the PC.** The EVAC board starts it by itself 1 s after the button, when DIP switch S2-3 on the FH board is OFF, as on Filipe's microscope. With S2-3 ON [it does not pump](3-running.md#with-s2-3-on). *[E]*

**EVAC and VENT buttons dead after a crash?** The PC may have switched the front panel off with `77 E0`. FIS V3.14 does not switch it on again when the command came from software 5.26. *[F 3.14, E 3.14]* Something has to send `77 E1`. The start-up commands of 5.26 do not contain it. *[E: start-up list]* Switching the microscope off and on should help, but this was not checked. *[I]*

## Disconnected

**HT is not switched off by this message.** Follow [the steps above](#the-pc-crashed-or-lost-the-connection).

> **⚠ Danger: if FIS restarted, the program shows "HT Ready" after its next start although HT is still on.** Press HT, wait 3 s, press HT again. If the button does nothing, turn the key switch to START. [All steps](../inter-board-bus/5-troubleshooting.md#fis-restarts-while-ht-is-on)

Then: SCSI cable and plugs, terminator, supply of the FIS board (Filipe: +5 V at TM1 on NP *[S: 48]*). If it happens when a pump or valve switches, suspect supply or grounding. *[I]*

## Check the versions

The version page of the software shows what each board answered. An empty line means that the board did not answer at the start. PRD, LBG and OPTION are optional, and LV is missing on a microscope without low vacuum. EOS, HT, AUTO and EVAC must be there. Filipe's microscope has no OPTION (AT) board, so that line should be empty.

## See what the PC software does

`SEM32.DLL` writes messages about every SCSI error to the Windows debug output. JEOL's `dbmon.exe`, or any debug output viewer, shows them. *[D: 10021AEE, 10022BB9]*

| Text | Meaning |
|---|---|
| `Found Sem` / `Not found Sem` | Result of the search |
| `485COM Busy`, `RS485 buffer full` | FIS has too many messages waiting. Repeated |
| `RS485 no reply` | FIS got no report from the board within 1 s. Repeated. On V3.14 only |
| `Retry Error` | Given up after 8 tries. **This command was lost** |
| `NG` | Given up at once. **This command was lost** |
| `SS_ABORTED`, `SS_ABORT_FAIL` | No answer within 5 s |
| `SCSI PowerON or Reset` | FIS was restarted |

## Motor stage

1. `[STAGE] STAGE=ON` in `semmgr.ini`, and the right `PORT`. After a standard installation it is OFF.
2. Test with a serial terminal at **19200 baud, 8N1**, with the JEOL software closed. Send only a capital `C`. One digit from 1 to 8 must come back.
3. `?` (XY stage), `a` (XYZ) or `h` (XYR) gives the position.

**Send nothing else.** Most other letters move the stage without any limit check. More tests and symptoms: [motor stage troubleshooting](../../Boards/EF-motor-stage/STAGE-JV4.01/3-troubleshooting.md).
