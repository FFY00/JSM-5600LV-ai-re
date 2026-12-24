# Start-up, values, pictures, errors, versions

All bytes are hexadecimal. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Start-up of PC software 5.26

1. `SEMMGR32.EXE` starts and loads `SEM32.DLL`. *[D: SEMMGR32 406743]*
2. **ASPI** is checked. Failure: box "ASPI for windows failed init".
3. **Search:** identity command `12` to every address. Nothing found: box "Not found SEM". *[D: 10022BB9]*
4. **Size and model:** `CC 80`, `CC 81`. Model 5600 is `15 E0`, 5500 `15 7C`. V3.14 takes it from [switch S1](1-links.md#switch-s1-on-the-np-board). V1.32 does not know this command and answers with the table size instead. An unknown model is treated as a 5600, without a message. *[D: 10029990; E: `replay.py`]*
5. **`02`:** if FIS was restarted, the vacuum state is asked again.
6. **State and settings,** about 330 commands in the order of the [start-up list](listings/start-up-5.26.txt): vacuum state, beam on, backscatter table, scan speed, mains frequency, photo text, gun bias, stigmator and focus tables, filament 0, gun alignment, focus, magnification, contrast, kV.
   - **If EVAC reports a low vacuum machine,** the LV table follows: 50 `71 40` messages, 20 ms apart, from `adjust.ini`. **A missing line is sent as 0,** so a new installation without the old `adjust.ini` overwrites the table in the LV board with zeros. *[D: 10013A50, 1001404B]* That is the same as after a reset of the LV board: it uses its built-in table until it has learned new positions. *[F: LV V1.07, 3270, 2E6C; I]* A real table from a JSM-5600 is in the [floppy notes](../../Software/JSM-5600-floppies/README.md#lv-table).
7. **Versions:** `6F aa`, then `DE nn`, for ten boards. Up to 16 tries of 0.1 s for each, so **every missing board adds about 1.6 s**, on a slow link more (3.8 s in a [real recording](6-real-recording.md#times) *[M]*). A missing version stops nothing. *[D: 10029990]*
8. The program starts reading values, opens port 22301, and starts the panel and stage programs if they are switched on in `semmgr.ini`. *[D: SEMMGR32 408122]*

**No version is compared with anything.** *[D: 10029990]*

HT ON, EVAC and VENT are not among the start-up commands. *[E: start-up list]*

**The kV is always sent,** before the main window with the HT button opens. *[D: 1002F569, 1001012B; E: start-up list, line 331]* It is **the kV of the last normal exit,** from `GENERAL.USR`, section `[GUN]`, line `ACCV`, or 30 kV without that file. The program copies it to `seminfo.ini` first, so the last kV noted there is overwritten. *[D: 1002AA50, 1002D549; saved at the exit: SEMMGR32 40608E, SEM32 1002B366; E: whole system, `pc_closes`]* So the first HT ON of a session never uses the HT board's own value of 30 kV, unless the message was given up. **If only the HT board restarts later, nothing sends the kV again, and the next HT ON gives 30 kV,** whatever the screen shows. *[E: whole system, `ht_restarts`]*

**Every kV choice is sent twice on Filipe's machine,** 1.1 s apart. The library waits 1 s for the report `80`, and HT V1.21 needs 1.5 s. The second message changes nothing. *[E: whole system, `day`]*

**At a normal exit** the software switches HT off if it is on, and saves the LV needle table in `adjust.ini`. *[D: Jsm5000 476425, 476562; 10029B51, 10013BB7]* After a crash or power cut, needle positions learned since the last exit are lost.

### When the PC switches HT

| When | Sends |
|---|---|
| HT button, only with vacuum state 4 (HT READY) *[Jsm5000 46CC00]* | `40 01` or `40 00` |
| **The vacuum becomes ready** after a vent, and the box "switch HT on automatically after the pump-down" is ticked in the specimen or filament window *[Jsm5000 4B5AE5]* | **`40 01`, without a click** |
| Load current above 150 µA (from register value `C2`, 151.6 µA), not during gun alignment *[SEMMGR32 4064F0, Jsm5000 4B7475]*. **4.04 waits until the user presses OK** | `40 00` |
| The program is closed with HT on, in any vacuum state *[Jsm5000 476425]* | `40 00` |
| **Vent button with HT on** | **Only `43 01`.** The PC does not switch HT off. EVAC opens the HT READY line at once and the HT board switches off, before any valve moves. **If that line is stuck closed, HT stays on while air comes in** *[E: whole system, `vent_ht_on`, `ready_stuck`]* |
| Chamber scope is switched on *[100201F0]* | `40 00` |

*[D; E: virtual-sem]* **One click is one HT OFF, but it has flag 1.** So on Filipe's V3.14 the library repeats it if no report comes back, up to 8 times in about 9 s, and then beeps. V1.32 always answers "good", so there it is sent only once. *[D: 1000FFEA, 10021AEE; E: `replay314.py`, `replay.py`]*

### Automatic functions

After a start the library sets a mark "automatic function running". Only the end report (02) of a function clears it. The gun alignment sets it too, so an endless filament test in the HT board has the same effect. *[D: 10002BC2, SEMMGR32 401375]* **There is no time limit.** If AUTO hangs or the report is lost:

- ACB, AUTO FOCUS, AUTO STIG, gun alignment, chamber scope and every scan speed change are refused, with only a beep. *[D: 100189CA]*
- Closing the JEOL software completely and starting it again should clear the mark. *[I]* If AUTO itself hangs, [it needs a reset too](../../Boards/CD-electron-optics/V50-AUTO-V2.05/3-troubleshooting.md).

### Low vacuum requests

- **`44 01` and `44 00` are sent when you confirm a click on the vacuum mode,** and when a user file or recipe with the other mode is loaded. They are always the opposite of the mode that FIS reports. *[D: Jsm5000 47ABF0, 1002F569, 10016D15]*
- **A repeated request is still possible:** they have flag 1, so the library repeats them if no `44` report arrives within 1 s. A second request before the reported mode has changed does the same. *[D: 1000B13B, 10021AEE; the second case is I]* What a repeat does: [LV V1.07](../../Boards/FP-low-vacuum/LV-V1.07/README.md#key-findings), finding 5.
- **The status request `63 FF`, `65 FF`, `64 FF` is not sent during a change.** It is sent only at the start, if FIS was restarted, and after two airlock messages. *[D: 1000B122, Jsm5000 5CE962]*

### The model name in sem.ini

One of the first messages is `3E 00` or `3E 01`. The PC takes it from `sem.ini` in the Windows folder, section `[System]`, line `Type`. It is not the same as the model number that FIS reports. *[D: 1002A157]*

| Type | Sent | Gun alignment by AUTO |
|---|---|---|
| **JSM-5600** | `3E 00` | Complete |
| JSM-5500, JSM-5510, **JSM-5610** | `3E 01` | **Filament only. Tilt and shift are never searched, and it still reports "finished"** |

*[[AUTO V2.05](../../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-model-name-in-the-pc-decides)]* The message also changes how EOS ramps the lenses at a kV change.

**The 5.26 disc in this project installs JSM-5610.** On a JSM-5600 with electronic gun alignment, such as Filipe's, check this line. The start-up list here was recorded with the settings of the disc, so it shows `3E 01`.

## Reading values

`SEMMGR32.EXE` sends `D0` on a 10 ms timer. *[D: SEMMGR32 40113E, 4057AF]* The number of values comes from `CC 80`. V3.14 has 152, V1.32 has 142. *[E 3.14; E]* The answer has 4 bytes for each value:

| Byte | Content |
|---|---|
| 0 | 1 = changed since the last `D0`. Reading clears it |
| 1 | Register number |
| 2, 3 | Value, **low byte first** |

The register tables list the numbers: [V3.14, Filipe](../../Boards/NP-image-memory/FIS-V3.14/4-firmware.md#registers) and [V1.32, terminus](../../Boards/NM-image-processor/FIS-V1.32/4-firmware.md#registers). Single reads (`C4` to `CE`) also give 4 bytes, but with the value **high byte first**, and they do not clear the change mark.

**Only one program should read with `D0`,** because the change marks are gone after the first one.

Some values need an answer from the PC:

| Register | Meaning | What the JEOL program does |
|---|---|---|
| FB | EVAC button pressed, waiting for permission. **Only with S2-3 on the FH board ON; Filipe's is OFF** | Sends `42 01`. See [S2-3](#with-s2-3-on) |
| 02 = 9 or 0A | Two EVAC messages | Switches the front panel on, `77 E1` |
| 10 = on | HT is on | Checks the load current after 5 s |
| 15 | Load current changed, µA = value × 0.78125 | Above 150 µA: HT is switched off |
| D0 | End of a picture | Finishes the freeze |

*[D: SEMMGR32 401375, 4064F0; SEM32 10010772]*

## Pictures

Stored pictures come over SCSI, as 8-bit grey. **The live picture does not,** it comes over the [video cable](1-links.md#live-picture).

1. Freeze: `sem_SetFreeze 1` sends the commands. The beam is blanked at the end.
2. Wait until register D0 shows the end of the picture.
3. Read the memory in blocks with `E8`:

```
E8 00 00 pp 00 00 00 LH LL 00      pp = 64 KB block, counts from 0. LH LL = length, 0000 = 64 KB
```

| Picture | Blocks | Length of the last block |
|---|---|---|
| 640 × 480 | 5 | B000 |
| 1280 × 960 | 19 | C000 |
| 2560 × 1920 | 75 | 0000 (64 KB) |

The first byte is the top left pixel, then line by line without gaps. Windows bitmaps start with the bottom line, so the library turns the picture over. *[D: 1000F432; E: `images.py`, all three sizes compared pixel by pixel with V1.32]*

`EA` with the same layout writes a picture back. *[D: 1000F5D8]* `E0` loads the brightness table, 256 × 256 bytes. The JEOL program also uses it to average pictures. *[D: 1000F1AD, 1000FCB4]*

## Errors

This is the PC side, so it is valid for both microscopes.

| FIS answers | Library 5.26 |
|---|---|
| Status 0 | Success. **Says nothing about the board,** except on V3.14 with [flag 1](1-links.md#the-flag) |
| Status 2, key 9, code 81 (buffer full) or 82 (board does not answer) | Waits 100 ms, repeats, 8 tries |
| Status 2, anything else | Repeats at once, 8 tries. Gives up at once if the driver reports the command as finished without error |
| **Status 8 (busy)** | **Gives up at once.** Pictures: also a beep |
| Nothing for 5 s | Cancels the command and gives up |

*[D: 10021AEE]* Most callers ignore a failure. Only the `D0` reading stops the program, with "Disconnected !!", after a single failed read. *[D: SEMMGR32 406743]*

### FIS V3.14, Filipe

- **Queue full: status 2, code 81,** as 5.26 expects. About 42 short messages fit. *[E 3.14]*
- **Board silent: status 2, code 82** after 1 s, for commands with flag 1. With 8 tries the library needs about 9 s for one such command. *[E: `replay314.py`]*
- 226 of the start-up commands have flag 1. *[E: start-up list]* **If the bus does not run, or EOS does not report, the start was still not finished after 130 s.** With all boards reporting it took about 30 s, plus the time for missing versions. *[E: `replay314.py`, [results](listings/start-with-fis-v314.txt)]* The main window waits only 120 s and then closes [without a message](../../Software/5.26/README.md).
- **Interrupted transfer:** FIS waits without a limit, but a SCSI bus reset frees it. The first command after that gets a wrong answer, the next one is right. *[F 3.14: F25F4; E 3.14, with a model of the SCSI chip made from NEC's manual]*

### FIS V1.32, terminus

**It uses status 8 for a full queue, not code 81.** In the test, 27 of 410 start-up messages were lost this way, although they came 40 ms apart. The bus carries about 19 messages per second. *[E: `replay.py --old`; the emulated boards are simplified, so the real rate can differ]*

### If the PC goes silent

What FIS does when the PC crashes, is switched off or loses its cable. V3.14 is Filipe's.

| | FIS V3.14 | FIS V1.32 |
|---|---|---|
| **HT is on** | **Nothing. HT stays on.** FIS sends no HT message *[E 3.14]*, and the HT board V1.21 has [no time limit of its own](../../Boards/BJ-high-voltage/HT-V1.21/2-operation.md#when-the-pc-or-the-bus-goes-silent) | No code found that would switch it off *[I]* |
| **EVAC button pressed** | **EVAC starts the pump-down by itself 1 s after the button.** It asks nobody, because S2-3 is OFF. This also works from power-on without a PC *[E 3.14, EVAC V2.01]* | The same |
| **Front panel was off** (`77 E0`) | **Stays off if it was switched off with `FA`,** as 5.26 does. With `C0` it comes back 2.5 to 5 s after the last command 02 *[F 3.14: F3487, F29C7; E 3.14]* | Comes back after about 2.5 s *[F: F1FA3]* |

**"Silent" means: no command 02.** Only `02` counts, reading values with `D0` does not. *[E 3.14 and E, both FIS versions run with `02` and with `D0`; F 3.14: F2743 sets the mark]* Software 5.26 sends `02` only at its start. So on Filipe's microscope:

- The EVAC button works with and without the software.
- **With the front panel off (`77 E0`) the EVAC and VENT buttons do nothing.** *[E]*

### With S2-3 ON

**S2-3 means "a LaB6 gun with its own pump unit (LBG) is fitted".** Then EVAC asks before it acts, because the gun has its own vacuum. *[I, from two facts: the PC function `sem_GetLbgStatus` takes this switch as "LBG fitted" (value 1 in command `C7`), and the answers `42F4` reach FIS over the board bus, so another board sends them. D: SEMMGR32 401458; F 3.14: F41D0, F7207]* That the LBG board itself answers is likely but not seen, because no firmware of it is known. **Leave S2-3 OFF** on a microscope with a tungsten gun. With it ON and no LBG it does not pump:

| Step | Message | Who answers |
|---|---|---|
| After power-on, once a second | EVAC: `40FF` and `42FF`, "HT and pump-down permitted?" | Nobody. **10 s after its power-on EVAC has fault 40 and goes to VENT** |
| EVAC button | `4280` | FIS: `4201` after 0.5 s, unless the PC sends command `02` regularly. Then the PC must send `42 01` |
| Then | `42FF`. EVAC waits for `42F4` | **Nobody.** No code that sends it was found in SEM32.DLL 5.26. Sent by hand, the pump-down starts |
| VENT button | `43FF`. EVAC waits for `43F4` | Nobody |

If the LBG refuses (`42F2` to `46F2`), the PC program switches the front panel off (`77 E0`) and passes "LBG Message 4" to the main window. *[D: SEMMGR32 401458 to 40160D]*

*[F: EVAC V2.01 0C9E, 1184, 120E, 6CF6, 6D20; E: FIS V3.14 with EVAC V2.01 and S2-3 ON. The readable half of V2.07 has the same questions]*

## Versions

| | FIS V1.32 (terminus) | FIS V3.14 (Filipe) | PC software 5.26 (Filipe) |
|---|---|---|---|
| Message to a board | `C0` | `FA`, also `C0` | `FA` |
| `C1`, `CB`, `D1` | Unknown, answered "good" without data | Known | Sent, `CB` and `D1` only for the JSM-5900 family |
| Queue full | Status 8 | Status 2, code 81 | Repeats after code 81 or 82, not after status 8 |
| Values | 142 | 152 | Asks for the number |
| Command 02 | Expected regularly | Marks the PC as present, see [above](#if-the-pc-goes-silent) | Only at the start |
| Reading values, pictures, versions, brightness tables | Same | Same commands | Same |

**So 5.26 fits Filipe's V3.14 and not V1.32.** *[E: `replay314.py`, `replay.py`]* **4.04 behaves the same:** on V3.14 its start works, on V1.32 every message is lost. *[E: the same tools, [results](listings/start-4.04-with-fis.txt)]* So the software for V1.32 is another one, probably older than 4.04, with a library that sends `C0`. *[I]*

**Check a `SEM32.DLL` before you install it.** This shows `FA` or another command for a known message:

```bash
python3 tools/pc_commands.py /path/to/SEM32.DLL /tmp/windows sem_ReqVacuumStatus
```

It was tested with 5.26 and 4.04. Other versions may need changes in the tool.

### PC software 4.04

The [original JSM-5600 version](../../Software/4.04/README.md) of 2000, found in a disk backup from 2002. **It uses the link in the same way as 5.26, so everything on these pages holds, except:**

| | 4.04 | 5.26 |
|---|---|---|
| Version requests `6F` at the start | **First, before all other board messages.** The answers are not fetched | Last. Each answer is fetched with `DE` |
| If the first version request fails | Skips the others *[D 4.04: 100231A2]* | Asks each board anyway |
| HT `69 00`, `69 01` (collector voltage) | Never | At the start and at some signal changes |
| `61 A0`, `61 B0` (parts of the gun alignment) | Never. Only the complete one, `61 80` | From the filament window |
| LV `71 16 00 00` (needle step 0) | Sent. **The needle runs to an unpredictable position.** In one test it went from 81 to 5 and in another from 80 to 113 *[E: LV V1.07]* | Left out. *[D: 10013E48]* |
| EOS `51` (backscatter segments and gain) with the settings of the 2002 disk | `51 01` | `51 03` |
| EVAC `43 20`, `43 21` (vent option), EOS `79` | Never | From its windows |
| Search data from AUTO | `40 20` with a text. **AUTO V2.05 does not answer it, so the search data cannot be saved with 4.04.** *[E: bus emulator]* | `6E 08`, `6E 09`, `6E 0A`. Works |
| Start-up commands with the same settings | 348, [list](listings/start-up-4.04.txt) | 357 |

*[E: `pc_commands.py start` and `all` with both libraries and the same settings files]* The same are: `FA` with its flags, 8 tries, the 5 s limit, the 100 ms pause after codes 81 and 82, reading the values, and the picture transfer commands. *[D 4.04: 1001D680, 1001D34E]*

Firmware and software of the known microscopes: [compatibility.md](../../compatibility.md).

## A safe first test

On Linux with a SCSI card, `sg_raw` from the package `sg3_utils` can send single commands. **Not tried on a microscope.** These only read, and the emulated FIS V1.32 gives the expected answers to them. Close the JEOL software first. Replace `/dev/sg2` with the device that `lsscsi -g` shows as `JEOL`.

Identity:

```bash
sudo sg_raw -r 36 /dev/sg2 12 00 00 00 24 00
```

FIS version, **the first thing to find out**. V1.32 answers with the text `FIS     Ver1.32 99/07/19`. Filipe's should give `FIS     Ver3.14 01/11/28`. *[F 3.14: text at FC2B6]*

```bash
sudo sg_raw -r 24 /dev/sg2 DE 00 00 00 18 00
```

Number of values. The last byte of the answer is what goes into the fifth byte of `D0`, 4 times as much into `-r`:

```bash
sudo sg_raw -r 4 /dev/sg2 CC 80 00 00 04 00
```

All values, 152 (`98`) on Filipe's V3.14:

```bash
sudo sg_raw -r 608 /dev/sg2 D0 00 00 00 98 00
```

142 (`8E`) on V1.32:

```bash
sudo sg_raw -r 568 /dev/sg2 D0 00 00 00 8E 00
```

Next step, the first message to a board. It asks EVAC for its version and changes nothing in the vacuum. The first command is for Filipe's V3.14, the second for V1.32:

```bash
printf '\x01\x00\x00\x02\x6f\x25' | sudo sg_raw -s 6 /dev/sg2 FA 00 00 00 00 00 00 00 06 00
```
```bash
printf '\x6f\x25\x00' | sudo sg_raw -s 3 /dev/sg2 C0 00 00 00 03 00
```

Then read it:

```bash
sudo sg_raw -r 24 /dev/sg2 DE 05 00 00 18 00
```

If the version of EVAC appears, the whole chain works: PC, SCSI, FIS, bus and EVAC.

## Writing your own program

1. Find the device by `JEOL`, read `DE 00`, choose `FA` (V3.14) or `C0` (V1.32).
2. Read `D0` regularly, about 10 times a second is enough for display. *[I]*
3. **Send one message at a time and wait for its register** before the next. Leave at least 60 ms between messages. If FIS answers status 8, or status 2 with code 81, wait and repeat. On V3.14, flag 1 does the waiting for you. Before you repeat after code 82, read the register: the board may have done it.
4. Send the settings of this microscope at the start. They are in the JEOL settings files, not in the boards. Without them the magnification, bias and focus tables are wrong or empty. Record what the JEOL software sends and copy it.
5. **Build in the protections that the JEOL program has:** no HT unless register 01 is 4, HT off above 150 µA, HT off at exit, 3 s between lowering the filament and HT off, stage limits.
6. With S2-3 ON only: either send command `02` regularly and answer register FB, or never send it. See [if the PC goes silent](#if-the-pc-goes-silent).
7. **If your program crashes, HT stays on.** *[E 3.14]* Plan for it, and never leave the microscope alone with HT on. The HT board has no current limit of its own either.
8. **Never send a message that starts with `1E FF` or `FF`.** FIS V3.14 then takes no more values from the boards. The next PC command gets an empty answer marked "good", the one after it works again, and then the waiting values are taken. *[F 3.14: F86D4; E 3.14]*
9. **Send exactly the right length with `C0`, `C1` and `C3`: at least 1 byte, at most 64.** Longer `C1` or `C3` data hangs the SCSI side of V3.14 until FIS is reset. V1.32 hangs with length 0 and crashes with 70 bytes in `C3`. *[E: `too_long` on the FIS pages of both versions]*

More on the PC side: [what a replacement needs](../../Software/5.26/5-replacing-it.md).
