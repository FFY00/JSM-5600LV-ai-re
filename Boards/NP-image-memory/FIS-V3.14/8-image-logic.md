# The logic chips U19, U32 and U67, and what U29 and U65 must hold

For Filipe's NP board, PP02183-1. Sheets 49 to 56. Marks are explained in the [README](README.md#how-far-to-trust-each-statement).

U19 and U32 are programmable chips (Xilinx XCS40). They are empty at power-on and load their function from the small serial memories **U29** ("10000B", for U19) and **U65** ("10002A", for U32). **Nobody has a copy of these two, and without them the board is dead.** [How to save them](../GALs/README.md#save-u29-and-u65-while-they-work)

This page collects everything that the wires, the program and terminus' GALs say about their contents. It is a specification for someone who has to build a replacement, and a map for fault finding. **It is not enough to rebuild the exact contents:** the pins show what goes in and out, not the timing inside.

## Who does what

| | U19, contents in U29 | U32, contents in U65 |
|---|---|---|
| Main job | Everything around the **processor** | Everything around the **scan and the picture** |
| Address lines it sees | A0–A19, all | A1–A10 only |
| Data lines it sees | D0–D15 | D0–D8 |
| Bus control it sees | MRD, MWE, IORD, IOWR, UBE, DMAAK, REFRQ | Only IOENA, a ready-made enable from U19 |
| If it fails | Nothing works. No SCSI, no bus | FIS answers and values show, but there is no picture at all, and the scan gets no line clock *[I]* |

**U32 cannot read or write the processor's bus by itself.** It has no read or write line, only IOENA. So U19 decides when U32 takes a value, and nothing in U32 can be read back. *[S: 50, 51; that IOENA is a write pulse for 210–330 is I]* The program never reads these ports either. It keeps copies in memory. *[F]*

## U19: processor side

| Job | Inputs | Outputs | Rule |
|---|---|---|---|
| Program chips | A16–A19, MRD | SYS ROM0 (208) | Active for E0000–FFFFF. U20 and U21 are 128 KB together *[F, S]* |
| Working memory | the same, UBE, MWE | SYSRAMCS0/1 (186, 187), SYSRAMWE0/1 (184, 185) | 00000–3FFFF. Separate write lines for the even and the odd byte *[S: 49; F]* |
| Picture window | the same | IMA0–12, CAS0 H/L, IRAS, IWE, IRD | 80000–BFFFF, bank from port 100 *[F: F572C]* |
| Chip selects | A0–A15, IORD, IOWR | 71054 CS (176), 71051 CS (183), 71055 CS (175), SCSI CS (193), MAG CS (188), PRN G (189), PRN CK (190), DAC WE (191), DAC RD (192), COM CTRL (194), SW RD (197) | [Table below](#ports) |
| Start release | the end of its own start-up | CPUENA (210) | The program waits for it at port 150 bit 7, also before each picture access *[F: F5053]* |
| Refresh and DMA | REFRQ, DMAAK, CLKOUT | EOP (202), FIS GATE (198) | |
| Mixing table | bank from port 100 | LUT CS0/1, LUT WE0/1, LUT RD, VRAM ENA (94), BANK0 (93) | Banks 1E and 1F. BANK0 is the highest bit of the old value *[S: 52; F]* |
| Text memory | A1–A11, D0–D7 | RA0–4, CA0–5, CD0–7, CCS (206), CWE (205), COE (203) | Bank 9D. Address = row × 64 + column *[F: F545B]* |
| A/D converter | A/D D0–D7 | ID0–15, DR0–15 | Joins the picture data |
| Mode bits for the data path | port 21x values *[I]* | AVE ENA (87), IDW ENA (88), AVE PG (95), RM ON (86) | |
| Clock for the auto scan | VBLK SUB | AT H CK (32), AT V CK (33) | To timer U22 |
| Interrupts | | INT1 (102) and others | Frame end, SCSI |

### Ports

*[F for the numbers, S for the names; the pairing follows from what each chip is used for]*

| Port | Select | Chip |
|---|---|---|
| 100 | inside U19 *[I]* | Bank number |
| 122–128 | SCSI CS | U8 |
| 140, 142 | 71051 CS | U9, RS-232C |
| 150 | PRN G | U10, printer busy and CPUENA |
| 160 | PRN CK | Printer pulse |
| 170 | MAG CS | U27, magnification code |
| 200 | SW RD | STATUS switch |
| 202 | COM CTRL | RS485 direction |
| 210–21E, 320, 330 | IOENA | U32 |
| 220–22F | DAC WE, DAC RD | U61, video converter |
| 300–306 | 71055 CS | U28 |
| 310–316 | 71054 CS | U22 |

### Bank number, port 100

| Value | Selects |
|---|---|
| 00–1F | 256 KB of the picture memory for each number. U37 has 8 MB, that is 32 banks. **1E and 1F select the mixing table instead**, so the last 512 KB of U37 cannot be reached by the processor *[F; I]* |
| 80 | Nothing. The rest position between two accesses |
| 9D | Text memory U69 |

A 2560 × 1920 picture ends in bank 12 hex, so nothing is lost by this.

## U32: picture side

| Job | Inputs | Outputs | Rule |
|---|---|---|---|
| Registers | D0–D8, A1–A10, IOENA | | Ports 210–21E, 320, 330 |
| Line counter | EXT CLK, mains AC SYNC (12) | V0–V11 | Up to 2,000 lines, address of all four line tables |
| Table choice, stored picture | port 218 bits 7–5 | PH MOD0–2 (215, 214, 213) | Passed on unchanged *[I, strong; [reasons](../U33/README.md#who-sets-the-mode)]* |
| Table choice, live picture | port 216 low digit | MD0–2 (206, 205, 203) | 240 lines to bank 3, 480 to 0, 960 to 1, 1920 to 2 *[I, [reasons](../U35/README.md#which-scan-uses-which-bank)]* |
| Place in the picture memory | S0–S15 from U33, U34 | IMA0–12, CAS0 H/L, IRAS, IWE, IRD | Byte address = table × 128 + pixel. The memory lines are shared with U19 |
| Place in the live memory | DWALD D0–D15 from U35, U36 | DWA0–19, MDA0–8, DRAS, DCAS H/L, DWE | Pixel address = table × 32 + pixel *[I]* |
| Scan signals | speed, port 216 | EOS VCLK (130), H SCAN (3), V SCAN (4), HBLK SUB, VBLK SUB | To CH through NP7. **Without them the beam does not stop, it draws one bright horizontal line.** The horizontal ramp on CH then runs by itself and the vertical count stands. Only an H SCAN stuck low stops the horizontal scan *[S: 36, see [CH scan generator](../../CH-scan-generator/circuits.md)]* |
| Sampling | | AD CLK (128), ID LAT (133), XRAY CLK (132) | |
| Input and filter | port 210 bit 7 | X ON (218) | 1 = X-ray dots instead of video |
| | port 216 or 218 *[I]* | FIL0, FIL1 (217, 216) | Noise filter U50 to U52. EOS sets its own filter on CH too |
| TV signal | its own counters | TV BLK (100), TV SYNC (102), DA CLK (96), PIC CLK (97), 330NS (99) | 525 lines, 15.75 kHz, as in [terminus' GALs](../GALs/README.md#tv-timing) *[M; I]* |
| Reading the live memory | | SC, SE, DSF, TRG (79 to 84) | Serial port of U58 |
| Text | CD7 (93), CHRENA (207) | CA0–5, RA0–4, SV0–2, CHR CK, CHR LD, CHR DAT (87) | CD7 inverts a character *[F: F54A4]* |
| Cursor | ports 212–21E | CUR DAT (86) | Compares the picture position with four registers |
| Overlay | | BG (85), CUR DAT, CHR DAT | Three bits, 8 colours in U61 |
| Outside control | EXT1, EXT2 (209, 208) | AUTO SC (235) | AUTO SC decides whether NP14 carries the normal blanking or that of timer U22 *[S: 50]* |

*[S: 51 for all pins]*

### The registers in U32

| Port | Bits | Must do |
|---|---|---|
| 210 | 7 | X ON |
| 212, 214 | 8 bits | Second, first vertical cursor position |
| 21C, 21E | **9 bits**, from D8 | Second, first horizontal position, 0 to 319. The program [writes only 8](7-image-path.md#cursor-lines) |
| 21A | | Cursor kind: 0, 5, 6 |
| 216 | 0–3 | Bits 1 and 0 = number of lines: 01 = 480, 10 = 960, 11 = 1920. 00 = 240, or 480 if bits 3 and 2 are set. Otherwise bit 2 = 60 Hz mains |
| 216 | 4–7 | Scan speed |
| 218 | 0 | Scan on. A step from 0 to 1 starts at the top |
| 218 | 1 | Live picture held |
| 218 | 3 | Picture memory frozen |
| 218 | 5–7 | Stored format |
| 320 | 1, 2 | Both 1 for 240-line scans of a JSM-5900 |
| 320 | 7 | 0 = line scan of the JSM-5900 |
| 330 | 0 | Always 0 |

**A possible use of the empty-looking banks 4 to 6 of U35:** the program writes 06 to the low bits of port 320 for the JSM-5900. Read as a bank number that is **bank 6**, 240 lines in the middle of the screen from the left edge. *[F: F5B77; the link is I, one match only]*

### Speed code in port 216

| Code | Line time at 50 Hz | Divider in [terminus' V42](../GALs/README.md#scan-speed-v42) |
|---|---|---|
| 0x | 0.256 ms | |
| 3x | EMP and LVSE scans, not known | |
| 5x | 20 ms | 28 |
| 9x | 80 ms | 112 |
| Ex | 160 ms with 960 lines | 224 |
| EB | 80 ms with 1920 lines | 112 |

*[times M; F]*

## U67: only a level converter

Every input has an output of the same name: 13 address lines, IRAS, IWE, IRD, two CAS lines, and the 16 data lines. It joins the 5 V logic to the 3.3 V memory U37. [It could be written again.](../GALs/README.md#u67-could-be-written-again-from-the-drawing)

## The mixing circuit

*[S: 52]*

```
A/D, this pixel ── U38 ── AD8–15 ──► low address of U46
A/D, last pixel ── U39 ── AD0–7  ──► low address of U47        U46, U47 = mixing table, two 128 KB chips
old values ID0–15 ─ U40, U41 ──────► high address of both
                                     outputs ──► ID0–15 ──► live memory U58, and U19 ──► U67 ──► picture memory U37
```

- **Two pixels are worked on at the same time,** as one 16-bit word. This is why each table entry has two equal bytes.
- ID LAT latches the old values and the earlier pixel. AVE ENA switches the table onto the bus.
- The processor reaches the table through U42 to U45 while VRAM ENA is active.
- **AVE PG is address line A16 of both chips.** The table fills only 64 KB in each chip, so a second table could be stored. The program writes 128 KB in all and never selects another page. *[F]*

## What a failure looks like

*[I for the whole table. Pins from S: 50, 51]*

| Seen | Suspect | Measure |
|---|---|---|
| No SCSI answer, LEDs LD1 and LD2 never change | U29, U19 | U29 pin 4 (DONE): high within a second. U19 pin 208: pulses |
| FIS answers, no video signal at NP3 at all | U65, U32 | DONE of U32 (pin 120): high. U32 pin 102 (TV SYNC): 15.75 kHz |
| TV picture stands, but the beam draws only one bright horizontal line | NP7, U79, U32 | U32 pin 130 (EOS VCLK) and pin 4 (V SCAN) during a scan. If the line is vertical or a dot, see [CH scan generator](../../CH-scan-generator/circuits.md) |
| Scan 1 and 2 good, slow scans never end | AC SYNC missing | U32 pin 12: 50 or 60 Hz. From NP2 through U25 |
| Stored picture bad, live picture good | U33, U34, U67, U37 | [U33 page](../U33/README.md#what-a-fault-would-look-like) |
| Live picture bad, stored picture good | U35, U36, U58 | [U35 page](../U35/README.md#what-a-fault-looks-like) |
| Every second column wrong, in both pictures | U38 or U46 against U39 or U47 | Send a test table with E0, compare even and odd columns |
| Picture too dark in steps, only with averaging | U40, U41, or U46, U47 above address 0FF | Average 1 must be good |
| Picture does not follow the video, live and stored | A "hold" table | Send a new table, or start the software again |
| Program stops at the start or at picture commands | U19 pin 210 (CPUENA) low | |

**A quick split without tools:** `D2 00`, then E8. If the ramp comes back (with the [known faults](7-image-path.md#text-and-test-pictures)), then U19, U67, U37 and the whole path to the PC work. What remains is U32 with its tables, the converter and the video input.

## Still open

| Question | What settles it |
|---|---|
| Contents of U29 and U65 | [Read or record them](../GALs/README.md#save-u29-and-u65-while-they-work) |
| **Does the old value for averaging come from U37 or from U58?** | Averaging above 1 with U33 and U34 pulled (power off to pull them): does the live picture still average? |
| Are 960 and 1920 lines averaged or skipped for the live picture? | Compare a fine pattern, live and stored, in scan 4 |
| Which port bits set FIL0 and FIL1? | U32 pins 217 and 216 in each scan mode |
| When does U19 give the memory to U32, and back? | Logic analyser on IRAS, IWE, IRD and FIS GATE during an E8 in a running scan |
| Is D8 driven during a byte write to 21E? | Cursor kind 5 at position 300. Right fifth of the picture = yes, near the left edge = no |
