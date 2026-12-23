# FIS font ROM (NP board, U66)

**This is the terminus board. For Filipe's board, with the same font in U70, see [U70](../U70/README.md).**

The character set for the text the microscope draws over its image: the photograph data line (kV, magnification, micron marker, number, note), the text editor and the contrast and brightness meters. Dump: [`FIS-FONT-NP-U66-V1.00-TR0101-003.bin`](../../../Firmware/terminus/NP/FIS-FONT-NP-U66-V1.00-TR0101-003.bin).

![Character set](character-set.png)

White is a 1 bit. Read the code as row then column: `A` is 41, µ is 12.

## Key findings

1. **It is only a font. There is no program code in it.** 256 characters of 8 × 8 pixels fill the first 2 KB, and the other 30 KB are all FF. *[D]*
2. **Codes 80 to FF are the same 128 characters inverted**, bit for bit. *[D]*
3. **The FIS CPU (NM board) never reads this chip.** It writes character codes into a small RAM. The NP board reads that RAM and uses each code to address the font. *[F: F6585; S: sheet 55]*
4. **The micron marker is made of characters.** Codes 00 to 07 are line pieces 1 to 8 pixels long, so a font fault can also damage the marker. *[F: F73E4; D]*
5. **A fault here spoils text, not the image.** The text joins the picture at the video DAC, after the image memory. *[S: sheets 51, 54, 55, later board]*

## How far to trust each statement

| Mark | Meaning |
|---|---|
| **D** | Proven. Read from the ROM dump and checked by [`font_rom.py`](font_rom.py) |
| **F: address** | Proven. Read in the FIS CPU program, V1.32. Address = position in the U28/U31 interleaved file + E0000 |
| **S: sheet** | Drawn on that schematic sheet (PDF page = sheet + 3). **These sheets show a later NP board**, see below |
| **P** | Seen in `Documentation/Board Close-ups (terminus)/NP.jpg` |
| **M: page** | JEOL JSM-5600LV manual |
| **D: address** | Read in the PC software 5.26, program `Jsm5000.exe` |
| **I** | Inferred. Likely, but not proven |

Nothing here has been measured on the microscope.

**The schematic is for a different board.** Sheets 49 to 56 are drawing PK02183 of 2000-05-30, built around large logic arrays. The board in the photo is PP02182-3, with GALs, and its part numbers differ. "U66" on those sheets is not this chip.

| Function | Schematic, sheet 55 | Board in the photo |
|---|---|---|
| Character RAM | U69, µPD43256B | U65, KM62256 *[P; role I]* |
| Font ROM | U70, 27C256 | U66, AM27C256-120, date code 9926 *[P]* |
| Shift register | U71, 74HC166 | U50, marked HC165, just above U66 *[P; role I]* |

## How it is read

```
FIS CPU ──> character RAM ──code──> A3–A10 ┐
                                           ├ font ROM ──8 bits──> shift register ──> video DAC
display counters ──pixel row──────> A0–A2  ┘
```

| ROM pin | Signal *[S: sheet 55]* | Meaning |
|---|---|---|
| A0–A2 (10, 9, 8) | SV0–SV2 | Pixel row, 0 at the top |
| A3–A9 (7, 6, 5, 4, 3, 25, 24) | CD0–CD6 | Character code |
| A10 (21) | CD7 | 1 = inverted half |
| A11–A14 (23, 2, 26, 27) | Ground | Only the first 2 KB can be reached |
| E, G (20, 22) | Ground | Always enabled |
| DQ1–DQ8 (11–13, 15–19) | To the shift register | DQ8 (bit 7) leaves first and is the left pixel |

ROM address = code × 8 + row. Read this way, every character comes out clean and upright. *[D]*

### Character RAM, as the CPU sees it

| Item | Value |
|---|---|
| Select it | Write 9D to port 0100. Write 80 when finished *[F: F67D8, F6585]* |
| Cell address | 8000:0000 + row × 64 + column *[F: F6585]*. The same split as RA0–RA4 and CA0–CA5 on sheet 55 |
| Visible area | 36 columns from column 2. Editor rows 2 to 25, photograph data rows 26 and 27 *[F: F670B and the positions below; M: 3-37]* |
| Clear | Fills the 24 editor rows with 20 (space) *[F: F670B]* |

| Address | Routine |
|---|---|
| F6585 | Write one character, adding 80 if the background flag (0040:00F8) is set |
| F65D9, F666C | Write a text, write a fixed number of characters. Same flag |
| F653C | Write one character exactly as the PC sent it, from the handler at F3AA1 |
| F66F9 | Set the background flag |
| F7D00, F7DD6 | Draw and move the contrast and brightness meters |
| F7E9C, F7EF3 | Save and restore the text under the meters |

## Characters

Codes 20 to 7E follow ASCII, with small differences: 22 is a closing quote, 60 an opening quote and 7C a broken bar. [`glyphs.txt`](glyphs.txt) has every character with its bytes.

| Code | Character | Used for |
|---|---|---|
| 00–07 | Line, 1 to 8 px, two pixels thick, joined to the right edge | Micron marker *[F: table 0040:0BA0]* |
| 08–0D, 18, 19, 7F | Blank | No use found |
| 0E–14 | α β γ λ µ φ Ω | Text editor. µ also in micron values *[M: 3-63; F: 0040:0B52]* |
| 15, 16, 17 | ° ♂ ♀ | Text editor *[M: 3-63]* |
| 1A | "Pa" in one cell | Chamber pressure in low vacuum *[F: F7B2F; M: 1-6]* |
| 1B | Solid block | Moving marker on the two meters *[F: F7E72]*. Probably also the text cursor *[I]* |
| 1C–1F | → ← ↑ ↓ | Text editor *[M: 3-63]* |
| 80–FF | Inverse of 00–7F | Text with the background flag set |

**The text editor of PC software 5.26 sends exactly these codes.** Its symbol window has 14 buttons. The first ten send 0E to 17, the last four 1C to 1F, and the pictures on the buttons show the same characters in the same order as this font. *[D: 503EC7–503F04, compared with the button pictures]* The manual lists them in the same order too, apart from the two horizontal arrows.

## Where the text appears

![Photograph data built from this ROM and the CPU's own tables](photo-data-example.png)

This picture is drawn from the ROM with the CPU's tables and positions. The values are made up. Shape and spacing on a real screen may be stretched.

| Field | Column, row | Contents *[F: F6F39–F7B3F and data at 0040:0100–0F79]* |
|---|---|---|
| Accelerating voltage | 2, 27 | 30kV to 0.1kV, 57 fixed texts |
| Magnification | 8, 27 | x18 to x300,000, 136 fixed texts |
| Micron marker | 14, 26 | 20 lengths, 25 to 63 px |
| Micron value | 17, 27 | 1mm to 50nm |
| Number | 23, 27 | 4 characters |
| Note | 28, 27 | 10 characters, a date, or WD and spot size (column 31) and signal (column 34) |
| Pressure | 34, 27 | 3 digits and "Pa", instead of the signal |
| CNT and BRT meters | 10, 22 and 23 | `CNT--------+--------` |

For all 136 magnifications, marker length ÷ (micron value × magnification) stays within 1.5% of the same number. This confirms the meaning of codes 00 to 07 and gives a check for a real screen.

The PC can switch each photograph data field on or off, choose the note and set the background flag *[F: F3BF3–F3CC1]*. These match the "Setup Photo Data" dialog *[M: 3-37]*, so the flag is its "Background: Image / Black" choice *[I]*.

## What a fault looks like

![Simulated faults](fault-examples.png)

These are simulated from the ROM contents. The black or white surroundings depend on the background setting.

| Symptom | Suspect |
|---|---|
| Every cell solid, spaces included | U66 missing, unpowered or reading FF |
| Same pixel column missing or always lit in every character | One data line, U66 to U50 |
| Pixel rows doubled, in every character | A0, A1 or A2 |
| Clean shapes but wrong characters, always the same swap (1 shows as 0, k as j) | A3 to A9, or the character RAM's data lines |
| All text inverted whatever the background setting | A10, or bit 7 of the character RAM |
| Right characters in wrong places, or random characters that change | Character RAM U65 or its addressing, not the font |
| No text at all, image normal | Shift register, its load and clock signals, or the text input of the DAC. Check first that the fields are switched on |
| Image itself damaged | Not this chip |

**To check U66:** with the power off, take it out, read it as a 27C256 and compare it with the dump. SHA-256 is `78a8d4317a06deaf63ccb6cade053d7b8d7731bb005947303d0304f928d7e152`. If it differs, program a new 27C256 of 120 ns or faster with the dump. The window must stay covered, because light slowly erases it.

## Open questions

| Question | What settles it |
|---|---|
| Is PP02182-3 wired like sheet 55? | Power off, continuity: U66 pins 23, 2, 26, 27, 20 and 22 to ground; U66 pin 21 to U65 pin 19; U66 pins 11–13 and 15–19 to U50 |
| How does the inverted half become a black background? The DAC palette allows white text, a black layer or the plain image *[F: F5DF8, 0040:00E8; S: sheet 54]*, but the logic between is not traced. The GAL fuse maps do not settle it: none is recognisable as the text path | Power off, continuity from U50's serial output (pin 9, or its inverse on pin 7, if it is an HC165; pin 13 if an HC166). Try the nearest GALs, U1 and U2, first. Or watch that output with both background settings |
| Is the text in saved image files drawn by this ROM? | Compare the letter shapes in a saved file with the chart |

## Rebuild the pictures

Run from this folder. It also repeats the checks marked **D** and prints the CPU's text tables. Needs Python 3 with Pillow.

```bash
python3 -B font_rom.py ../../../Firmware/terminus/NP/FIS-FONT-NP-U66-V1.00-TR0101-003.bin ../../../Firmware/terminus/NM/FIS-CPU-NM-U28-V1.32-TR0101-001.bin ../../../Firmware/terminus/NM/FIS-CPU-NM-U31-V1.32-TR0101-001.bin .
```
