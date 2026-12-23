# Commands

All bytes are hexadecimal, `nn` is one byte, `nnnn` two bytes with the high byte first. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

- [Dangerous commands](#dangerous-commands)
- [SCSI commands](#scsi-commands)
- [Board messages](#board-messages): [vacuum](#vacuum-evac), [high voltage and gun](#high-voltage-and-gun-ht), [optics](#optics-eos), [automatic functions](#automatic-functions-auto), [low vacuum](#low-vacuum-lv), [accessories](#accessories-option-and-photo-prd)

What one JEOL function sends is in the [function list](listings/all-functions-5.26.txt), 694 functions.

## Dangerous commands

**Do not send these to test a link.**

| Message | Does | Danger | What protects against it |
|---|---|---|---|
| **HT `40 01`** | **High voltage on** | **Up to 30 kV. Can kill if a cover, cable or the gun is open** | The HT READY line from EVAC, in hardware. The PC button also checks the vacuum, the raw command does not. **The PC can also send it [by itself](3-running.md#when-the-pc-switches-ht).** *[[HT](../../Boards/BJ-high-voltage/HT-V1.21/README.md); D: Jsm5000 46CC00]* |
| HT `01 nn` | Filament setting, 00 to FF | FF is the maximum and can burn the filament | Nothing in the link. The library refuses it only with a LaB6 gun and HT off. *[D: 10010298]* |
| HT `40 00` within 3 s of lowering the filament | High voltage off | **Known firmware fault: the filament setting can jump to its maximum and stay there.** With HT off the filament should get no power *(inferred, not measured)*. At the next HT ON it then gets full power for up to about 2.5 s | Wait 3 s first. [Details](../../Boards/BJ-high-voltage/HT-V1.21/README.md#read-this-first-the-filament-can-stay-at-full-heat-after-ht-off) |
| HT `69 01` | Lower collector voltage | Changes a voltage on the detector supply | |
| **EVAC `43 01`** | **Vent the column** | Air on a hot filament. Lost vacuum | EVAC checks its state. See [EVAC](../../Boards/FH-vacuum/EVAC-V2.01/2-pump-down.md) |
| EVAC `42 01` | Start the pump-down | Pumps with an open chamber | EVAC checks its state |
| EVAC `45 01`, `46 01` | Pump or vent the airlock | Can let air into the chamber if the inner valve is open | EVAC |
| EVAC `44 01` | Low vacuum | Opens a path for gas | EVAC |
| **F0 `63 80 ...`** | Valve picture of the service tool: opens and closes single valves | **Air into a hot diffusion pump, oil into the column** | Not known. V2.01 does not list it |
| F0 `65 nn` | Changes the vacuum system type | Wrong pump sequence. Whether EVAC accepts it is not known | Not known |
| EVAC `77 F1`, `77 F2` | Force a fault, move the airlock step. No JEOL function sends them | Stops the pump-down | |
| EVAC `77 E0` | Front panel off | EVAC and VENT buttons do nothing | V1.32 switches it on again about 2.5 s after the last command 02. **V3.14 does not, if the message came with `FA`.** See [if the PC goes silent](3-running.md#if-the-pc-goes-silent) |
| LV `71 01`, `71 06`, `71 16`, `71 42` | Moves the needle valve | Gas into the chamber. `71 01` can move it even in high vacuum. **Never send `71 16 00 00`:** the needle runs to an unpredictable position *[E]* | Partly none, see [LV](../../Boards/FP-low-vacuum/LV-V1.07/4-firmware.md#received) |
| OPTION `73 01` | Moves the probe current detector in | Can hit something under the lens *[I]* | |
| Stage moves | Drives the stage | **Hits the lens or a detector** | Only `MS.EXE`. See [motor stage](1-links.md#motor-stage) |
| SCSI `DD` | Writes any port of FIS | Can stop FIS, needs a reset. The port addresses of the [V1.32 pages](../../Boards/NM-image-processor/FIS-V1.32/1-hardware.md) do not apply to Filipe's NP board | None |
| EOS `1C`, `1E`, `1F`, `57`, HT `1F` | Alignment tables and mains frequency | Wrong magnification, position, bias or focus until the next start | The PC sends its own tables at every start |

## SCSI commands

**Filipe's FIS V3.14 knows every command in this table.** *[F 3.14: command list at F26D6]* Details are in the tables of [V3.14](../../Boards/NP-image-memory/FIS-V3.14/4-firmware.md#scsi-commands) and [V1.32](../../Boards/NM-image-processor/FIS-V1.32/4-firmware.md#scsi-commands).

"New" means that 5.26 uses it and FIS V1.32 does not know it. `02`, `03` and `C0` are known to both FIS versions. 5.26 sends `02` only at its start and `03` and `C0` never.

| Command | Meaning | Data |
|---|---|---|
| `00` | Ready? | |
| `12 00 00 00 24 00` | Identity | 36 bytes in |
| `02` | Anything new? Status 2 = yes, or FIS was restarted | |
| `03` | Reason for the last status 2 | 18 bytes in |
| **`D0 00 00 00 nn 00`** | **All values.** nn = number of values: 98 (152) on V3.14, 8E (142) on V1.32 | 4 bytes for each value |
| `CC 80`, `CC 81` + `00 00 04 00` | Size of the table and number of values / model number | 4 bytes in |
| `C4`, `C5`, `C6`, `C7`, `C8`, `CA`, `CC`, `CE` + `rr 00 00 04 00` | One value. **rr is not always the register number:** `CE 02` reads register C2. For an unknown rr the command repeats its last answer and says "good", so compare the register number in byte 1 of the answer. Which command for which register: [V3.14](../../Boards/NP-image-memory/FIS-V3.14/4-firmware.md#registers), [V1.32](../../Boards/NM-image-processor/FIS-V1.32/4-firmware.md#registers) | 4 bytes in. `C7`: 18 bytes |
| `DE nn 00 00 18 00` | Version of a board. 0 FIS, 1 AUTO, 2 EOS, 3 PANEL, 4 HT, 5 EVAC, 6 PRD, 7 LV, 8 OPTION, 9 LBG | 24 bytes in |
| `FA` (new), `C0` (old) | [Message to a board](1-links.md#packing-a-board-message) | out |
| `C2 00 00 00 nn 00` | Scan mode. Tables: [V3.14](../../Boards/NP-image-memory/FIS-V3.14/4-firmware.md#scan-modes), [V1.32](../../Boards/NM-image-processor/FIS-V1.32/4-firmware.md#scan-modes) | |
| `C2 01 00 00 nn 00` | Picture memory: 0 running, 1 frozen | |
| `C2 02` | Exposure meter | |
| `C3 00 00 00 nn 00` | Photo and picture functions, see below | nn bytes out, **1 to 64** |
| `C1 00 00 00 nn 00` (new) | Freeze or record after a number of frames, see [FIS V3.14](../../Boards/NP-image-memory/FIS-V3.14/4-firmware.md#c1-capture-after-n-frames) | nn bytes out, **1 to 64** |
| `E0 00 tt 00 ...` | Brightness table tt, 0 or 1 | 64 KB out |
| `E8`, `EA` | [Read or write the picture](3-running.md#pictures) | |
| `EC 00 00 00 00 00 00 02 80 00` | Line profile | 640 bytes in |
| `DC mm pp pp 02 00`, `DD mm pp pp 02 00` | Read or write port pppp. mm: 0 = byte, 1 = word. **Dangerous** | 2 bytes |
| `CB`, `D1` (new) | JSM-5900 family: stage values | in |
| `ED 84` (new) | [Search curve](../../Boards/NP-image-memory/FIS-V3.14/4-firmware.md#search-curve) of an automatic function, low byte first. V1.32 has `D4` and `D5` instead, which do nothing on V3.14 | in |
| `ED 82`, `CE 80`, `CE 81` (new) | Low vacuum picture, spot size texts, "picture complete". Only on a JSM-5900, zero on a JSM-5600 *[F 3.14: F945F, F9356]* | in |
| ⚠ `D3` (new) | Fills half of a memory block with one value, for tests. **The picture memory stays frozen after it** *[F 3.14: F51EE]* | none |

*[D: 1002177C to 10022970; E: `pc_commands.py`]* On V1.32 the result of a new command is "good" with no data.

`C3`, first data byte:

| Byte | Function |
|---|---|
| 01 | Photo text: kV, magnification, scale, number, title. **Longest texts: number 4, title 10, second text 9 characters.** Longer ones run into the next text. [All forms](../../Boards/NP-image-memory/FIS-V3.14/7-image-path.md#the-line-under-the-picture) |
| 02 `00 00 01` | Start the print |
| 03 | Draw one character: `03 00 character column row` |
| 04 | Clear the text |
| 05 | Cursor lines on the picture. Second byte: 0 = kind, 1 to 4 = positions. **Horizontal positions of 256 and more lose their high byte** in both FIS versions, so the right fifth of the picture cannot be reached |
| 06 | 00 = keep the displayed picture *[I]*, 01 = normal. Bit 1 of port 218, inverted |
| 07 | 00, then 01 = start the scan again. Bit 0 of port 218 |
| 08 | Freeze: 01 = wait for the end of the picture, then freeze *[I]*, 00 = off |

## Board messages

"Proof" is the register that shows the result, see [reading values](3-running.md#reading-values). For the complete tables with addresses follow the link of each board. "Relative": value 01 to 7F goes up, FF to 80 goes down.

### Vacuum (EVAC)

| Message | JEOL function | Effect | Proof |
|---|---|---|---|
| ⚠ `42 01` | sem_StartEvac | Pump down | 01 |
| ⚠ `43 01` | sem_StartVent | Vent | 01 = 05 |
| `43 20`, `43 21` | sem_SetVentMode | [Vent option](../../Boards/FP-low-vacuum/LV-V1.07/2-operation.md) off, on: set 270 Pa before the chamber is vented. A box in the specimen window, never sent at the start *[D: 1000B3C7, Jsm5000 5685CD]* | |
| ⚠ `44 00`, `44 01` | sem_SetVacuumMode | High, low vacuum | 00 |
| ⚠ `45 01`, `46 01` | sem_StartAlcEvac, sem_StartAlcVent | Airlock pump, vent | 0F |
| `63 FF`, `64 FF`, `65 FF` | sem_ReqVacuumStatus | Report state, fault, DIP switches | 01, 02, 03 |
| `77 E1`, `77 E0` | sem_SetEvacOperationMode 0, 1 | Front panel on, off | |
| `78 nn` | sem_SetStageType | Stage type, from `seminfo.ini`: 00 STD, 01 CRU, 02 TSLD, 03 HS. Sent at every start and from the stage menu. For the fourth type, SHIC, the library sends nothing, so **5.26 never sends 04** *[D: 1000966C, 10009370]* | |

Vacuum state in register 01: 0 starting or locked, 1 DP BACK, 2 PRE EVAC, 3 EVAC, 4 HT READY, 5 VENT. A refused vent gives fault 6. *[F: [EVAC V2.01](../../Boards/FH-vacuum/EVAC-V2.01/4-firmware.md#rs485-bus), terminus. For Filipe's V2.07 see [what is known](../../Boards/FH-vacuum/EVAC-V2.07/README.md)]*

**`63 FF` has a side effect in low vacuum.** If VV2 is closed at that moment (1 Pa setting or needle position 0), the LV board then believes it is open. The needle moves, the pressure does not. Cure: choose 1 Pa, then the wanted pressure. *[E]*

If `44` is repeated or blocked, register 00 can show the wrong mode. [Details](../../Boards/FH-vacuum/EVAC-V2.01/4-firmware.md#rs485-bus)

### High voltage and gun (HT)

| Message | JEOL function | Effect | Proof |
|---|---|---|---|
| ⚠ `40 01`, `40 00` | sem_SetHT | HT on, off | 10 |
| `00 nn` | sem_SetAccvAbs | kV code. 0.5 kV is the lowest that the library sends | 11 |
| ⚠ `01 nn`, relative `21` | sem_SetFilaAbs, Rel | Filament | 12, current 15 |
| `02 nn`, `03 nn` | sem_SetGunBias... | Gun bias coarse, fine | 13, 14 |
| `22 01`, `22 00`, `23 01`, `23 00` | sem_SetGunBias...Rel | One step up, down | 13, 14 |
| `69 00`, `69 01` | sem_SetCollectorMode | Collector voltage normal, low. Not in software 4.04 | |
| `77 00`, `77 01` | sem_SetFilaMode | Filament type tungsten, LaB6. Goes to the LaB6 gun unit, and is sent only while the vacuum is in VENT. **HT ignores it.** *[D: 1000FE25]* | not kept |
| `1F 01`, `1F 0A` + entry | at start-up | Gun bias table, tungsten or LaB6 | A0 to A3 |

The EOS board also hears `00 nn` and adapts the lenses. The kV change ends with the message `60 00` between the boards. *[F: [HT](../../Boards/BJ-high-voltage/HT-V1.21/4-firmware.md#received), [EOS](../../Boards/CD-electron-optics/EOS-V1.34/4-firmware.md#commands-with-a-value)]*

**Load current above 150 µA is switched off by the PC only.** A program of your own has to do this too. [Details](../../Software/5.26/3-messages-and-troubleshooting.md#ht)

### Optics (EOS)

**Nothing below the main window limits a value.** The library and the boards pass on whatever they get. *[E: values up to FFFF, 5.26 with FIS V3.14, EOS V1.34, HT V1.21]* The exceptions are focus coarse in the library and magnification in EOS. Values and limits are in the [EOS V1.34 tables](../../Boards/CD-electron-optics/EOS-V1.34/4-firmware.md#commands-with-a-value). EOS never reports a fault, so the proof shows only that the setting arrived.

| Message | Sets | Relative | Proof |
|---|---|---|---|
| `04 nn`, `06 nn` | Gun tilt X, Y | 24, 26 | 20, 21 |
| `05 nn`, `07 nn` | Gun shift X, Y | 25, 27 | 22, 23 |
| `08 00 nnnn` | Spot size (CL1), 000 to FFF. FFF is the smallest number on the screen | 28 | 30 |
| `09 00 nnnn`, `09 01 nnnn` | Focus coarse, fine | 29 | 32, 33 |
| `0A 00 nnnn`, `0B 00 nnnn` | Stigmator X, Y | 2A, 2B | 40, 41 |
| `0C nn`, `4A 00/01` | Dynamic focus amount, off/on | 2C | 35, 36 |
| `0D nn` | Magnification code | 2D | 50 |
| `0E 00 nnnn`, `0F 00 nnnn` | Image shift X, Y | 2E, 2F | 60, 61 |
| `3D ...`, `4C nn` | Image shift at an angle, centre the shift | | 60, 61 |
| `10`, `11`, `12` | Fast focus coil and its alignment | 30 to 32 | 70, 62, 63 |
| `14 ...` | Scan rotation and tilt correction | | |
| `15 00 nnnn`, `16 00 nnnn` | Contrast, brightness | 35, 36 | 80, 81 |
| `17 00 nnnn`, `18 00 nnnn` | Shadow contrast, COMPO brightness | | 84, 86 |
| `3E 00/01` | How a kV change is done. **AUTO hears it too:** after 01, gun alignment does [only the filament](3-running.md#the-model-name-in-semini) | | |
| `47 00/01` | Beam on, beam blanked | | 24 |
| `48 01`, `48 11` | Reset all lenses, objective only | | 34 |
| `49 00/01` | Focus wobbler | | 37 |
| `4B nn` | Scan mode. Must fit `C2 00`. [Which ones the PC sends](#scan-modes-and-signals) | | 51 |
| `4F nn` | [Signal](#scan-modes-and-signals) | | 82 |
| `50 00/01`, `51 nn`, `5C 00/01` | Shadow, backscatter segments and gain, inverted picture. [When 5.26 sends `5C`](#scan-modes-and-signals) | | 83, 87, 85 |
| `57 00/01` | Mains 50, 60 Hz | | |
| `77 D0/D1` | EMP off, on. **EMP is the emission pattern,** a view for aligning a LaB6 gun. The PC offers it only if a LaB6 gun (LBG) is reported *[D: 10011436, 100114F5, caption at Jsm5000 51D97D]* | | 25 |
| `79 00/01` | Chamber scope off, on. **The library switches HT off first,** the raw command does not. *[D: 100201F0]* | | |
| `1C`, `1E`, `1F` | [Alignment tables](../../Boards/CD-electron-optics/EOS-V1.34/4-firmware.md#calibration-commands), sent at every start | | A4 to BC |

A scan speed change is not one command. The library sends about 20 in a fixed order. Copy them:

```bash
python3 tools/pc_commands.py /tmp/lib/_SEM32.DLL /tmp/windows sem_SetScanSpeed 1
```

#### Scan modes and signals

**Signals that 5.26 sends with `4F`.** The second column is for a microscope with the optional signal switch, `[SSU] SSU=ON` in `semmgr.ini`. *[D: 100117BA]*

| Signal | Normal | With signal switch |
|---|---|---|
| SEI, REF, TOPO, COMPO, SHADOW, XR1, XR2 | 00 to 06 | the same |
| CLI | 07 | 13 |
| EMF | 08 | 14 |
| AUX | 0A | 15 if `[SSU] AUX=1`, otherwise 16 |
| BEIC, BEIR, BEIY | 0B for all three | 10, 11, 12 |
| LVSE | 0C | 17 |

TEI has a name in the library but no number, so 09 is never sent. Neither are 0D, 0E and 0F.

**Inverted picture, `5C`.** The library sends it just before every signal change: 01 (normal) for most signals, 00 (inverted) for LVSE, and the stored setting for TOPO, COMPO and SHADOW. For XR1 and XR2 it sends none. *[D: 100117BA, 10007AD9]* **The user cannot invert an SEI picture.** The library has a function for it, `sem_SetPolarity`, but nothing in the main program calls it. *[D: no call to 4316F8 in Jsm5000]* The automatic functions do not check or change it. *[D: 10002BC2, 10002CC0, 10002DBE]*

**Scan mode 0A is sent only for a "Scan 3" speed that is not 0,** together with FIS scan mode 0E. *[D: 10019E76, 1001999D]* The box for it is shown only on the models JSM-6060, 6360 and 6460. *[D: Jsm5000 54538A]* On a JSM-5600 or 5610 it needs a changed `SCAN3SPEED`, or `PHOTOSPEED=3`, in `seminfo.ini`. The setup window offers neither. EOS V1.23 and V1.34 [have no values for this mode](../../Boards/CD-electron-optics/EOS-V1.34/4-firmware.md).

### Automatic functions (AUTO)

`xx 01` starts, the answer is running (04) or finished (02) in the register.

| Message | Function | Proof |
|---|---|---|
| ⚠ `61 80` | Complete gun alignment. Changes filament, tilt and shift | 93 |
| ⚠ `61 A0` | Filament only. Not in software 4.04 | 97, FIS V3.14 only |
| `61 B0` | Tilt and shift only. Not in software 4.04 | 98, FIS V3.14 only |
| `52 01` | Contrast and brightness. Button ACB | 90 |
| `53 01` | Focus. Button AUTO FOCUS | 92 |
| `54 01` | Stigmator. Button AUTO STIG | 91 |
| `5E 01`, `02`, `03` | Before a photo: focus, contrast, both | 94 |
| `5B 01` | Stop. 5.26 sends it only when the filament burns out during gun alignment, no button does *[D: SEMMGR32 401375; the reason is I]* | |
| `1B nn`, `55 nn` | Target values, options | |
| `6A 00`, `6A 01` | V2.05 only. 01 = complete alignment at 5 kV instead of 30 kV if the set kV is below 5 | 96, FIS V3.14 only |

*[F, E: [AUTO V2.05](../../Boards/CD-electron-optics/V50-AUTO-V2.05/4-firmware.md#received-commands), Filipe; [V1.24](../../Boards/CD-electron-optics/V50-AUTO-V1.24/4-firmware.md), terminus; D: 10002EBC, 10003047, 1000315A for `61`]*

- **The PC starts a gun alignment with `61`, not `41`.** The HT board hears it, checks that the filament has current, and then starts AUTO with `41 01`, `41 A1` or `41 B1`. AUTO V2.05 answers with 04, A4 or B4 when it starts and 02, A2 or B2 when it ends. On terminus' boards only `61 80` fits: HT V1.18 knows only that one, and AUTO V1.24 always does the complete alignment. [Who sends them](../../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#who-sends-them)
- **Gun alignment can be limited to the filament by a setting on the PC.** See [the model name](3-running.md#the-model-name-in-semini).
- **"Finished" does not mean that it worked.** AUTO does not report failure. The library starts these functions only with HT on, beam not blanked, and no external scan. *[D: 10002BC2]* The three buttons: *[D: Jsm5000 46BFC0]*
- **The PC does not notice a missing start or end report.** See [automatic functions](3-running.md#automatic-functions).
- The other differences are in [changes from V1.24](../../Boards/CD-electron-optics/V50-AUTO-V2.05/5-changes-from-v1.24.md).

### Low vacuum (LV)

| Message | Effect | Proof |
|---|---|---|
| `71 00 00 01`, `71 00 00 00` | Automatic, manual | 04 |
| `71 05 nnnn` | Target pressure in Pa | 0B |
| ⚠ `71 16 00 01`, `71 16 00 FF` | Needle one step up, down | 09 |
| ⚠ `71 01 00 01` | Start the pressure search | 0A |
| `71 02 00 00`, `71 02 00 01` | Orifice 800, 400 µm | 05 |
| `71 03 00 00` | Release a valve lock | 08 |
| `71 40`, `71 41`, ⚠ `71 42`, `71 43` | Table write, table read, learning run, time limit | 49 to 4B |

*[F: [LV V1.07](../../Boards/FP-low-vacuum/LV-V1.07/4-firmware.md#received)]* If EVAC reports a low vacuum machine, the PC sends the `71 40` table entries at every start. They replace the learned needle table in the board, [with zeros if the PC has no table](3-running.md#start-up-of-pc-software-526). *[D: 10013A50, 1001404B]* When the software is closed normally, it reads the table back with `71 41 FF` and saves it in `adjust.ini`. *[D: 10013BB7]* They are not in the start-up list here, because the emulated microscope has no low vacuum.

### Accessories (OPTION) and photo (PRD)

OPTION is the ACU on the AT board. Filipe's microscope has none, so these commands should do nothing there. *[I]*

| Message | Effect | Proof |
|---|---|---|
| `72 ...`, `99 ...`, `9A ...`, `59` | X-ray scan. The ACU accepts these only after the first kV change | D2 to DD |
| ⚠ `73 01`, `73 00` | Probe current detector in, out | F2 |
| `75 01`, `75 00`, `75 10` to `12` | External scan on, off, channel | C3 |
| `70 ...` | Photo and its text. [The single messages](../inter-board-bus/3-messages.md#photo-unit-prd-address-30-optional) | C0 |
| `6F aa` | Version of the board with bus address aa. Read it with `DE` | |

*[F: [ACU](../../Boards/AT-accessories/ACU-V1.08/4-firmware.md#rs485-messages)]*
