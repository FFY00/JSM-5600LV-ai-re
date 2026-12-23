# Taking pictures with your own software

Everything a program needs to control the scan and read pictures from FIS V3.14, Filipe's NP board. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

**Nothing here has been tried on a microscope.** The commands and the transfer were run with the real FIS program in an emulator. The emulator has no scan and no detector, so what the picture looks like is not tested.

**Start with the example:** [fis_grab.py](tools/fis_grab.py) does all steps below in about 100 lines. In the emulator it returns pictures of 640 × 480 and 1280 × 960 without one wrong byte.

```bash
python3 fis_grab.py --emulator test.pgm
```

On the microscope, with a Linux PC and a SCSI card. This one only reads what is stored:

```bash
sudo python3 fis_grab.py /dev/sg2 picture.pgm --read-only
```

Values, HT, vacuum and safety are in [the PC link pages](../../../Communication/pc-to-hardware/3-running.md#writing-your-own-program). **Read those first. A program that crashes leaves HT on.**

## The parts

```
                      E0 loads it
                          │
video ─ filter ─ ADC ─ mixing table ─┬─ picture memory, 8 MB ── E8, EA ── PC
        (from the              ▲      │        │
        scan mode)             └──────│────────┘ old value of the same pixel
                                      └─ live picture, 640 × 480 ── VIDEO 1, VIDEO 2 (TV signal)
```

- **Stored picture:** 8-bit grey. This is the one to read. SCSI carries no live video.
- **Live picture:** a TV signal, always 640 × 480. To see it in a PC you need a video card.
- **Mixing table:** decides how a new pixel is combined with the stored one. Averaging, integration and holding are only different tables.
- Whether the old value comes from the picture memory or from the live picture memory is [not known](8-image-logic.md#still-open).

## Picture memory

| Picture | Bytes | 64 KB blocks | Length of the last block |
|---|---|---|---|
| 640 × 480 | 307,200 | 5 | B000 |
| 1280 × 960 | 1,228,800 | 19 | C000 |
| 2560 × 1920 | 4,915,200 | 75 | 0000 (64 KB) |

- One byte is one pixel. The first byte is top left, then line by line **without gaps**. *[F: F52A2; [U33 table](../U33/README.md); D]*
- **There is one picture memory, not several buffers.** A new scan overwrites the old picture. A 640 × 480 picture uses only the first 300 KB, but no command makes a scan store anywhere else. *[F]*
- **Scan 1** also stores 640 bytes for each line. Its picture is 320 × 240, so expect it in the left half of the first 240 lines. *[[U33 table](../U33/README.md#contents); position I]*
- Scan modes 0 to 5 and 14 to 16 **erase the memory first**. Modes 6 to 13 do not. *[F: F3712]*

### Read: E8. Write: EA

```
E8 00 00 AH AM AL 00 LH LL 00
```

| Bytes | Meaning |
|---|---|
| 3, 4, 5 | Address of the first pixel, high byte first |
| 7, 8 | Number of bytes. **0000 = 65,536** |
| 1, 2, 6, 9 | Ignored |

- **Use even addresses and even lengths.** The board moves 16 bits at a time, and NEC says that a transfer from an odd address starts one byte too early. So the picture would probably be shifted by one pixel. The emulator does not show this. *[N: [data book](../../../Research/fis-and-imaging.md#scsi-speed); I]*
- Otherwise any address and any length up to 64 KB work, also across a 64 KB or 256 KB border. JEOL's software uses only full 64 KB blocks. *[E: `image_addresses`]*
- **Expect at least 17 ms for 64 KB,** about 0.35 s for a 1280 × 960 picture. That is the limit of the processor's transfer unit. The real speed was not measured. *[C]*
- So you can read a small part for focusing. A line starts at `row × width`.
- **During E8 the memory is frozen for a moment**, then it returns to what it was: frozen stays frozen, running runs on. *[E]* A running picture can therefore be read without a freeze, but its parts come from different frames.
- **After EA the memory stays frozen** until `C2 01 00 00 00 00`. *[E: `image_addresses`]*
- The length must agree with the number of bytes your adapter really transfers. If a transfer is broken off, FIS waits [until a SCSI bus reset](3-troubleshooting.md#scsi).

## Start a scan

This is what software 5.26 sends, in this order. *[D: SEM32 10019B06; E: `pc_scan_and_freeze`]*

| Step | Command | Data | Port 218 | Purpose |
|---|---|---|---|---|
| 1 | `C3 00 00 00 02 00` | `08 00` | | No report at the end of a picture |
| 2 | `C3 ...` | `07 00` | bit 0 = 0 | Scan off |
| 3 | `C3 ...` | `06 01` | bit 1 = 0 | Live picture on |
| 4 | `C2 01 00 00 00 00` | | bit 3 = 0 | Memory open |
| 5 | `C2 00 00 00 mm 00` | | bits 7 to 5, and port 216 | [Scan mode](4-firmware.md#scan-modes) mm. Erases the memory |
| 6 | `FA ...` | `03 01 00 02 4B nn` | | The same speed for EOS, which sets the scan coils and the video filter |
| 7 | `E0`, twice | 65,536 bytes each | bit 3 = 1, then 0 | Mixing table |
| 8 | `C3 ...` three times | `07 01`, `07 00`, `07 01` | bit 0 = 1, 0, 1 | Start |
| 9 | `C3 ...`, slow scans | `08 01` | | Report the end of the picture |

**Step 6 is as important as step 5.** FIS and EOS do not check each other. If they differ, the beam and the memory run at different speeds. *[F; effect I]*

| Scan | mm to FIS | nn to EOS | One picture at 50 Hz | At 60 Hz | Stored |
|---|---|---|---|---|---|
| Scan 1 | 00 | 00 | 0.064 s | the same | 320 × 240 |
| Scan 2 | 01 | 01 | 0.128 s | the same | 640 × 480 |
| Scan 3 | 02 | 02 | 10 s | 8.3 s | 640 × 480 |
| Scan 4 | 03 | 03 | 80 s | 67 s | 1280 × 960 |
| Scan 4 slow | 04 | 04 | 160 s | 133 s | 1280 × 960 |
| Large | 05 | 05 | 160 s | 133 s | 2560 × 1920 |
| Scan 1, 2 with EMP or LVSE | 0F, 10 | 08, 09 | | | |

*[D: 10019B06, 10019E76; times M, 60 Hz calculated for scan 4]*

**Mode 5 needs no unlocking in FIS.** The `EIM=ON` option is only checked in the PC software. *[F: F583D has no check; D]*

## Get one finished picture

| Way | Commands | Good for |
|---|---|---|
| **C1, exact** | `C1 00 00 00 06 00` with `01 00 00 00 n 00` | All scans. FIS starts the scan again and freezes after n whole pictures |
| Report, then freeze | `C3` `08 01`, wait for D0, then `C2 01 00 00 01 00` | Scan 3 and 4 |
| At once | `C2 01 00 00 01 00` | Fast scans. The picture is a mixture of two frames |

*[D: 1001A8DC, 1001A0B4; E: `capture_frames`]*

**The end is reported in register D0,** also called V_BLK. Read all values with `D0 00 00 00 98 00` and look for the "new" mark of register number D0. *[F: F05E9]*

Points that matter with C1, all *[E: `capture_frames`, `capture_interrupted`]*:

- n = 0 means **256** pictures.
- **Fast scans (modes 0, 1) count from the next frame.** For all others FIS begins to count at its next 250 ms check. In a test it was 207 ms after the command.
- **Always send `C3 08 00` before a new C1 or a new scan if a capture was not finished.** FIS does not set its counter back. Without this, a capture for 10 pictures that was broken off after 6 froze the next one after 4, and a capture for 3 took 253. JEOL's software sends it at every scan start.
- **Do not write to the picture memory while a capture runs.** EA, D2 and D3 freeze the memory at once. FIS still counts on and **reports the picture as finished in D0, although it is not whole**. *[E: `capture_disturbed`]*
- **E8 during a capture also costs lines.** It holds the memory while it sends, so the lines scanned in that time are not stored and show the picture before. Take D0 to wait for the end, and read afterwards. D0, E0 and the cursor do not touch the memory. *[E: `capture_disturbed`; the lost lines are I]*
- C1 leaves the memory frozen. `C2 01 00 00 00 00` lets it run again.
- V1.32 does not know C1. It ignores it and answers "good".

**A time limit is your job.** If the scan never ends, D0 never comes and no command reports an error. Allow two pictures more than you asked for.

Then read with E8, and send `C3 08 00`, `C2 01 00 00 00 00` to go on.

**Protect the specimen:** JEOL's software blanks the beam after a freeze with `47 01` to EOS, and opens it with `47 00`. *[D: 1001A0B4]*

## Averaging: the mixing table

`E0` loads a table of 65,536 entries with 2 bytes each. *[E: `averaging_table`; S: 52]*

```
E0 00 hh 00 oo oo 00 LH LL 00      hh = half: 00 for old values 0 to 127, 01 for 128 to 255
entry = old value × 256 + new value          both bytes of the entry are the same
stored pixel = table[old value][new value]
```

The two bytes serve two pixels at a time, one after the other. *[S: 52]* If they differ, even and odd columns would be treated differently. *[I]*

| Table | Rule | JEOL routine |
|---|---|---|
| Normal picture. FIS starts with it | result = new | 1000F312 with n = 1 |
| Average over n | k = 1024 ÷ n. Result = (new × k + old × (1024 − k)) ÷ 1024, rounded down. **Plus 1 if new > old and the result is still the old value** | 1000F312 |
| Integration | result = old + new, at most 255, but only if new is above a threshold | 1000FCB4 |
| Hold | result = old | made by FIS after a recording |
| X-ray dots, fast scan | 255 if new is 128 or more, else 0 | 1000F1AD |
| X-ray dots, collected | 255 if old is above 0 or new is 128 or more, else 0 | 1000F268 |

- **The "plus 1" matters.** Without it a slowly rising grey value would stop short of its target.
- **This is a running average, not a sum.** After n pictures about 63% of the new scene is in, after 3n about 95%. *[calculated]*
- With 8 bits, more than about 32 pictures gain little. For better results read single pictures and average them in the PC with more bits. *[I]*
- **The table is lost at power-off and stays as it is at a new scan mode.** After the EPSON recording it is "hold", and every picture stays as it is until a new table is sent. *[E: `record`]*

## Record for a printer

`C1` with `00 01 00 04 n m 00 00`, then `00 00 00 00`. FIS lets n pictures pass, takes m pictures, then stops the scan and loads the hold table. *[F: FA2A4, F05E9; E: `record`]*

- The printer line gives one pulse, one picture before the recording.
- About 1.4 s pass before the hold table is in place. **In that time the bus between the boards stops and then starts again by itself.** This was seen at six different moments, with the real programs of all boards. *[E]* Do not record while something else is running.
- For your own software there is no reason to use it. C1 01 does the same without these effects.

## Cursor lines

`C3 00 00 00 04 00` with `05 w hh ll`. *[F: F38A1; D: 10005EDF, 1000E379 to 1000E48A]*

| w | Sets | Range |
|---|---|---|
| 0 | Kind, in hh: 0 = off, 5 = one point (uses only the first position), 6 = a frame between both positions | |
| 1, 2 | First, second horizontal position | 0 to 319, in steps of 2 pixels |
| 3, 4 | First, second vertical position | 0 to 239, in steps of 2 lines |

> **Program fault in both versions: horizontal positions of 256 and more are cut to their low byte.** FIS puts both bytes together correctly, but then writes only one of them to the port. Position 300 becomes 44. *[F: F5752, F5765; E: `cursor`]* The logic chip U32 has a ninth data line D8 for it *[S: 51]*, so the right fifth of the picture (from pixel 512) is probably out of reach. *[I]* Whether D8 carries a useful value by chance during such a write is not known. JEOL's software uses the cursor only to adjust options: spot position, scan rotation and PRD.

## Text and test pictures

| Command | Effect |
|---|---|
| `C3 00 00 00 05 00`, `03 00 character column row` | One character in the live picture. Code + 80 = inverse. *[F: F545B]* Font: [U70](../U70/README.md) |
| `C3 00 00 00 02 00`, `04 00` | Clears the free area: rows 2 to 25, columns 2 to 37. The line under the picture stays *[E: `photo_text`]* |
| `D2 00`, `D2 01`, `D2 02` | Grey ramp of 640, 1280 or 2560 pixels width. Takes 0.2, 0.8 or 2.9 s. **Leaves the memory frozen** |
| `D3 bb vv 00 00 00` | Fills parts of 256 KB block bb with vv, 1.7 s. Leaves it frozen |

### The line under the picture

FIS writes kV, magnification, scale bar and the rest by itself, from the values that the boards report. Your program only sets what is shown: `C3 00 00 00 nn 00`, nn = number of data bytes. *[F: F38A1, F5DB8; E: `photo_text`]*

```
                  ====
   15kV     X600  20µm 0012 20 17 SEI        WD 20 mm, spot size 17, signal SEI
```

| Data | Effect |
|---|---|
| `01 00 ff cc` | ff, fields: 10 kV, 08 magnification, 04 scale, 02 number, 01 the last field. 1F = all, 00 = nothing. cc, last field: 0 = title, 1 = second text, 2 = working distance, spot size and signal, or the pressure in low vacuum. **Add 80 to cc for inverse** |
| `01 01` + text + `00` | Picture number, at most **4** characters |
| `01 02` + text + `00` | Title, at most **10** |
| `01 03` + text + `00` | Second text, at most **9** |
| `01 04` | Clears the four lines. The values stay stored |
| `01 05` + 35 bytes | Draws a stored label in place of the present values: kV code, magnification code, number (5 bytes), title (11), second text (10), then high byte first working distance, condenser, signal (1 byte), pressure |
| `01 06 hh ll` | Which fields are drawn at all: 8000 kV, 4000 magnification and scale, 2000 number, 1000 title, 0800 second text, 0400 working distance, 0200 spot size, 0100 signal, 0080 pressure |
| `02` | Starts the photo printer |

**Keep to the lengths.** FIS copies the texts without a check, and a longer one runs into the next. *[F: F6653, F6798, F6832]*

### Test pictures

**The ramp is not perfect, and that is a program fault, not a broken memory:** each pixel should be the column number (lowest 8 bits), but 257, 2,564 or 19,474 pixels are wrong. The last byte before each 256 KB border is missing, and the rest of that line is shifted by one pixel. In the small picture this is line 409 from column 383. *[E: `test_pictures`]* D3 fills only half of its block, in stripes of 32 KB.

**The text is not in the stored picture.** It lies in its own memory and is added to the video. *[S: 54, 55]* Your software has to draw its own [scale bar](#how-large-is-a-pixel).

## How large is a pixel?

**The whole picture is 128 mm ÷ magnification wide and 96 mm ÷ magnification high.** Take the magnification that the screen shows.

| Picture | One pixel | At ×1,000 | At ×10,000 |
|---|---|---|---|
| 640 × 480 | 200 µm ÷ magnification | 0.2 µm | 20 nm |
| 1280 × 960 | 100 µm ÷ magnification | 0.1 µm | 10 nm |
| 2560 × 1920 | 50 µm ÷ magnification | 0.05 µm | 5 nm |

- FIS' own scale bars follow this rule at all 136 magnification steps, within half a dot. One dot of the text is two pixels of a 640 picture. V1.32 has the same table. *[E: `micron_bars`]*
- The measuring tool of JEOL's software uses [the same number](../../../Software/5.26/7-controls-and-commands.md#how-the-program-measures). *[D, found on its own]*
- For Scan 1 it is not known whether the small picture shows the whole field.
- **This is what JEOL intended, not a calibration.** How true it is depends on the scan coils and the working distance. Check it with a grid of known size.

## Commands that hang FIS

| Do not send | V3.14 | V1.32 |
|---|---|---|
| C0, C3 or DD with length 0 | C0: status 2. C3: nothing happens. DD writes the last value again | **SCSI hangs** |
| C1 or C3 with more than 64 bytes | **SCSI hangs** (70 bytes) or worse | The same for C3 |
| A transfer that is broken off | [SCSI hangs](3-troubleshooting.md#scsi) until a bus reset | Until FIS is reset |

*[E: `odd_lengths`, `too_long`, `port_write`]* C1 and C3 copy the data into a buffer of 64 bytes without a check, and the rest overwrites the return address. Unknown commands, unknown mode numbers and unknown C3 functions do nothing and return "good". *[E]*

## How fast can it be?

- **The scan sets the limit,** for example 0.128 s for scan 2.
- The program copies and sends 64 KB in one DMA run. On another JSM-5600 with an old FIS, 64 KB took [70 ms](../../NM-image-processor/FIS-V1.32/2-operation.md#real-times), about 0.9 MB/s. This board has another SCSI chip, so its speed is not known. The [SCSI chip](1-hardware.md#main-parts) runs from 7.99 MHz.
- The bus between the boards goes on during a transfer. *[E: `abort`]*

## A plan for your own acquisition program

1. `12` and `DE 00`: is it JEOL, is it V3.14?
2. At each start send the settings of this microscope, as the JEOL software does.
3. Preview from the video output, or with repeated `E8` reads of a running scan 2.
4. For a picture: scan mode, EOS speed, table, start, C1, wait for D0, E8, run again.
5. After an error: `C3 08 00`, then the whole start sequence again. It sets every bit of port 218.
6. Before you quit: HT off, and check register 10.
