# FIS font ROM (NP board PP02183-1, U70): Filipe's machine

The character set for the text the microscope draws over its image. **The font is the same as terminus' [U66](../U66/README.md)**, so the character chart, the text positions and the fault pictures are on that page. This page covers what is specific to Filipe's board: the dump, the wiring and the parts to check.

Dump: [`FIS-FONT-NP-U70-V1.00-TR0101-003.bin`](../../../Firmware/FFY00/NP/FIS-FONT-NP-U70-V1.00-TR0101-003.bin). Label: TR0101-003 5600, FIS FONT, NP U70, VER 1.00.

![U70 and the shift register U71](../../../sem-ffy00-photos/np-u70.jpg)

## Key findings

1. **The dump is good and the chip is fine.** The second read (2026-12-23) is identical to terminus' U66, byte for byte. *[D]*
2. **Its two halves agree.** Codes 80–FF are the inverse of 00–7F everywhere. *[D]*
3. **The size is right.** U70 is an M27C256B, which holds 32 KB, and the file has 32 KB. *[P, D]*
4. **The first read was bad at the start.** That was the reading, not the chip, see [below](#the-first-read-was-bad). *[D]*
5. **The schematic shows this exact board**, so the part and pin numbers below can be used directly. *[S: sheet 55]*

## The first read was bad

In the first read, data line D5 was 1 in all of the first 216 bytes (000–0D7), which made 181 bytes wrong. The second read has the right value in every one of them. *[D]* The likely cause is a contact in the programmer that started to work partway through the read. *[I]*

![Codes 00 to 1F in the first read, and the correct shapes](bad-read.png)

The fault looks like an extra vertical line, third pixel from the left, in codes 00 to 1A: the micron marker pieces, the Greek letters, °, ♂, ♀ and "Pa". If the screen ever shows such lines in the micron marker or the µ, check pin 17 of U70, then the chip. *[I]*

If the chip has to be replaced, program a 27C256, 120 ns or faster, with the dump above.

## How this board reads the chip

```
CPU U1 ─> U19 ─codes─> character RAM U69 ─CD0–CD7─> font U70 ─8 bits─> shift register U71
                              ↑                        ↑                      │ CHR SO
                              └── cell ── U32 ── row ──┘                      ↓
                                                              U32 ─CHR DAT, BG─> video DAC U61
```

| U70 pin | Signal | Goes to |
|---|---|---|
| A0–A2 (10, 9, 8) | SV0–SV2, pixel row | U32 pins 155–157 |
| A3–A7 (7, 6, 5, 4, 3), A8, A9 (25, 24) | CD0–CD6, character code | U69 pins 11–13, 15–18 |
| A10 (21) | CD7, 1 = inverted half | U69 pin 19, and U32 pin 93 |
| A11–A14 (23, 2, 26, 27) | Ground | Only the first 2 KB can be reached |
| E, G (20, 22) | Ground | Always enabled |
| DQ1–DQ4 (11, 12, 13, 15) | D0–D3 | U71 pins 2, 3, 4, 5 |
| DQ5–DQ8 (16, 17, 18, 19) | D4–D7 | U71 pins 10, 11, 12, 14 |

*[S: sheets 51, 55]* D5, the line that failed in the first read, is DQ6, **pin 17**.

| Signal | From | To | Sheet |
|---|---|---|---|
| CD0–CD7, code | U19 pins 53 down to 46 | U69 data pins | 50, 55 |
| CA0–CA5, RA0–RA4, column and row | U19 and U32, both on the same lines | U69 address pins | 50, 51, 55 |
| COE, CWE, CCS, RAM control | U19 pins 203, 205, 206 | U69 pins 22, 27, 20 | 50, 55 |
| CHRENA | U19 pin 207 | U32 pin 207 | 50, 51 |
| CHR LD, CHR CK, load and shift | U32 pins 92, 88 | U71 pins 15, 7 | 51, 55 |
| CHR SO, text pixels | U71 pin 13 | U32 pin 134 | 51, 55 |
| CHR DAT, BG, CUR DAT | U32 pins 87, 85, 86 | U61 (ADV478) overlay inputs, pins 41, 43, 42 | 51, 54 |

- **The CPU has no direct path to U70.** It can only write codes to U69, through U19. *[S]* Software therefore cannot test the font chip.
- **CHRENA probably decides who drives the U69 address lines**, the CPU side or the display. *[I, from its name and the shared lines]*
- **How the background can turn black:** U32 receives CD7 separately from the font pixels and has its own BG output to the DAC. So it can tell a background cell from a normal one. *[S]* That it uses CD7 for exactly this is *[I]*. The logic is inside U32.

## What the FIS program V3.14 shows

The program contains the text tables known from V1.32. Addresses are positions in the joined U20/U21 image + E0000. *[F, V3.14]*

| Table | Address | Compared with V1.32 |
|---|---|---|
| Micron values, 1mm to 50nm, µ as code 12 | FD48F | All 14 identical |
| Micron marker lengths, codes 00–07 | FD4FD | All 20 identical |

So this machine draws its micron marker from codes 00–07. **V3.14 writes a character** to bank 9D at row × 64 + column. Bit 7 of the code makes it inverse. It keeps a copy of the text in its own memory. *[F: F545B, F54A4, F54F8, F558B; cleared by F4FD8 and F562A]* All of it is in the [routine list](../FIS-V3.14/5-routines.md). The routine addresses on the U66 page are V1.32 only.

## What a fault looks like

[Simulated pictures](../U66/README.md#what-a-fault-looks-like). They apply here too, because the content and the use of the address and data pins are the same.

| Symptom | Check on this board |
|---|---|
| Every cell solid, spaces included | U70 missing, badly seated or without power (pin 28 +5 V, pin 14 ground) |
| Same pixel column missing or always lit in every character | One line between U70 and U71, see the pin table. Third column from the left = pin 17 to U71 pin 11 |
| The same, but only in the micron marker and special characters | U70 itself, the fault seen in the first read |
| Pixel rows doubled | U70 pins 10, 9, 8 from U32 |
| Clean shapes but wrong characters, always the same swap | U70 pins 7 to 3, 25, 24, or U69 |
| Text always inverted | U70 pin 21, or U69 pin 19 |
| Right characters in wrong places, or random ones | U69, or its address lines from U19 and U32 |
| No text, image normal | U71 pins 7, 13, 15, then U61 pins 41 and 43. Check first that the text is switched on |
| Text and image both wrong | Not this chip. U32, U61 or their clock |

Symptoms are *[I]*, worked out from the content and the drawing.

## Check a read

Needs only Python 3. The font's two halves check each other, so no second file is needed.

```bash
python3 check_font_dump.py ../../../Firmware/FFY00/NP/FIS-FONT-NP-U70-V1.00-TR0101-003.bin
```

A good read has SHA-256 `78a8d4317a06deaf63ccb6cade053d7b8d7731bb005947303d0304f928d7e152`. The present file has it.

## Marks

**D** = proven from the dump. **S** = drawn on that schematic sheet (PDF page = sheet + 3). **P** = seen in the board photo. **F** = read in the named program. **I** = inferred. Nothing here has been measured on the microscope.
