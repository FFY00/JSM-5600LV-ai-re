# Start-up, values, pictures, errors, versions

All bytes are hexadecimal. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Start-up of PC software 5.26

1. `SEMMGR32.EXE` starts and loads `SEM32.DLL`. *[D: SEMMGR32 406743]*
2. **ASPI** is checked. Failure: box "ASPI for windows failed init".
3. **Search:** identity command `12` to every address. Nothing found: box "Not found SEM". *[D: 10022BB9]*
4. **Size and model:** `CC 80`, `CC 81`. Model 5600 is `15 E0`, 5500 `15 7C`. An unknown model is treated as a 5600, without a message. *[D: 10029990; E: `replay.py`]*
5. **`02`:** if FIS was restarted, the vacuum state is asked again.
6. **State and settings,** about 330 commands in the order of the [start-up list](listings/start-up-5.26.txt): vacuum state, beam on, backscatter table, scan speed, mains frequency, photo text, gun bias, stigmator and focus tables, filament 0, gun alignment, focus, magnification, contrast, kV.
7. **Versions:** `6F aa`, then `DE nn`, for ten boards. Up to 16 tries of 0.1 s for each, so **every missing board adds about 1.6 s**. A missing version stops nothing. *[D: 10029990]*
8. The program starts reading values, opens port 22301, and starts the panel and stage programs if they are switched on in `semmgr.ini`. *[D: SEMMGR32 408122]*

**No version is compared with anything.** *[D: 10029990]*

HT ON, EVAC and VENT are not among the start-up commands. *[E: start-up list]*

## Reading values

`SEMMGR32.EXE` sends `D0` on a 10 ms timer. *[D: SEMMGR32 40113E, 4057AF]* The answer has 4 bytes for each of the 142 values:

| Byte | Content |
|---|---|
| 0 | 1 = changed since the last `D0`. Reading clears it |
| 1 | Register number |
| 2, 3 | Value, **low byte first** |

The [register table](../../Boards/NM-image-processor/FIS-V1.32/4-firmware.md#registers) lists the numbers. Single reads (`C4` to `CE`) also give 4 bytes.

**Only one program should read with `D0`,** because the change marks are gone after the first one.

Some values need an answer from the PC:

| Register | Meaning | What the JEOL program does |
|---|---|---|
| FB | EVAC button pressed, waiting for permission | Sends `42 01`. **Without it the button does nothing** while the PC sends command 02 |
| 02 = 9 or 0A | Two EVAC messages | Switches the front panel on, `77 E1` |
| 10 = on | HT is on | Checks the load current after 5 s |
| 15 | Load current changed, µA = value × 0.78125 | Above 150 µA: HT is switched off |
| D0 | End of a picture | Finishes the freeze |

*[D: SEMMGR32 401375, 4064F0; SEM32 10010772]*

## Pictures

Stored pictures come over SCSI, as 8-bit grey. **The live picture does not,** it is a video signal. *[I]*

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

| FIS answers | Library 5.26 |
|---|---|
| Status 0 | Success. **Says nothing about the board** |
| Status 2, key 9, code 81 (buffer full) or 82 (board does not answer) | Waits 100 ms, repeats, 8 tries |
| Status 2, anything else | Repeats at once, 8 tries. Gives up at once if the driver reports the command as finished without error |
| **Status 8 (busy)** | **Gives up at once.** Pictures: also a beep |
| Nothing for 5 s | Cancels the command and gives up |

*[D: 10021AEE]* Most callers ignore a failure. Only the `D0` reading stops the program, with "Disconnected !!", after a single failed read. *[D: SEMMGR32 406743]*

**FIS V1.32 uses status 8 for a full queue, not code 81.** In the test, 27 of 410 start-up messages were lost this way, although they came 40 ms apart. The bus carries about 19 messages per second. *[E: `replay.py --old`; the emulated boards are simplified, so the real rate can differ]*

FIS V1.32 also has a command 02 rule: if the PC sends `77 E0` and then no `02` for about 2.5 s, FIS switches the front panel on again. Software 5.26 sends `02` only at its start. *[F: F1FA3; D]*

## Versions

| | FIS V1.32 | PC software 5.26 |
|---|---|---|
| Message to a board | `C0` | `FA` |
| `C1`, `CB`, `D1` | Unknown, answered "good" without data | Sent, `CB` and `D1` only for the JSM-5900 family |
| Queue full | Status 8 | Expects status 2 with 81 or 82 |
| Command 02 | Expected regularly | Only at the start |
| Reading values, pictures, versions, brightness tables | Same | Same |

So 5.26 needs a newer FIS. *[I]* Software for V1.32 must be older than 5.26. Its library sends `C0`. *[I]*

**Check a `SEM32.DLL` before you install it.** This shows `FA` or another command for a known message:

```bash
python3 tools/pc_commands.py /path/to/SEM32.DLL /tmp/windows sem_ReqVacuumStatus
```

It was tested with 5.26 only. An older library may need changes in the tool.

Firmware and software of the known microscopes: [compatibility.md](../../compatibility.md).

## A safe first test

On Linux with a SCSI card, `sg_raw` from the package `sg3_utils` can send single commands. **Not tried on a microscope.** These only read, and the emulated FIS V1.32 gives the expected answers to them. Close the JEOL software first. Replace `/dev/sg2` with the device that `lsscsi -g` shows as `JEOL PCSEM`.

Identity:

```bash
sudo sg_raw -r 36 /dev/sg2 12 00 00 00 24 00
```

FIS version, **the first thing to find out**. V1.32 answers with the text `FIS     Ver1.32 99/07/19`:

```bash
sudo sg_raw -r 24 /dev/sg2 DE 00 00 00 18 00
```

All values:

```bash
sudo sg_raw -r 568 /dev/sg2 D0 00 00 00 8E 00
```

Next step, the first message to a board. It asks EVAC for its version and changes nothing in the vacuum. For a newer FIS the data is `01 00 00 02 6F 25`, for V1.32 it is `6F 25 00`:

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

If a version appears only after one of the two, that is the right form for this microscope. *[I]*

## Writing your own program

1. Find the device by `JEOL`, read `DE 00`, choose `FA` or `C0`.
2. Read `D0` regularly, about 10 times a second is enough for display. *[I]*
3. **Send one message at a time and wait for its register** before the next. Leave at least 60 ms between messages. If FIS answers status 8, wait and repeat.
4. Send the settings of this microscope at the start. They are in the JEOL settings files, not in the boards. Without them the magnification, bias and focus tables are wrong or empty. Record what the JEOL software sends and copy it.
5. **Build in the protections that the JEOL program has:** no HT unless register 01 is 4, HT off above 150 µA, HT off at exit, 3 s between lowering the filament and HT off, stage limits.
6. Answer register FB, or do not send command 02. On V1.32 the EVAC button works without the PC only if no 02 comes for 0.5 s. *[F: F0BBF]*
7. If your program crashes, HT stays as it was. FIS does not switch it off. *[I: no such code was found in V1.32]*

More on the PC side: [what a replacement needs](../../Software/5.26/5-replacing-it.md).
