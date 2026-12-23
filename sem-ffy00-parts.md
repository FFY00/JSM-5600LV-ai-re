# Parts and date codes, both microscopes

Read from the board photos. For finding replacements and for dating the machines. "-" means not read, not that it is missing. Positions are given where they matter.

**Date codes are four digits, year and week: 9923 is week 23 of 1999.** Shorter codes are the maker's own:

| Maker | Code | Meaning, inferred |
|---|---|---|
| Hitachi | 9F1 | Year digit, then month as a letter without I: F is June, H August, J September |
| Panasonic (NAIS) relays | 00724 | Year, month, day or lot |
| Texas Instruments | 95AY60K | First digit year, second month (1 to 9, then A, B, C) |

A year digit does not give the decade. TI logic from 1989 or 1999 looks the same.

## Boards with a photo of both machines

| Board | Part | Filipe | Terminus |
|---|---|---|---|
| **FH** PP02151-6 | U16 processor HD6473388CP10 | **4H1**, V2.07 | 9F1, V2.01 |
| | U1, U3, U5 valve drivers | TBD62308APG 3153AJ, in sockets | TD62308, soldered |
| | U13, U14, U17 HC138, HC74, HC14 | 9BCRDYK, 91C2FCK, 95CG1TK | - |
| | HC541 | 83CT57K | 95AY60K |
| | U12 HC4040, U15 7407 | 05AKXJM, 51CRHEK | - |
| | U19 ADM485 | 9812 | 9923 |
| | U2 HA17339 | 0G4 | 7H2 |
| | U7 | ULN2004AN 74C567T | - |
| | X1 19.6608 MHz SG51P | 0262A | 9173A |
| | Relays TQ2-5V | 00724 | 90315, 90517B |
| | RY3 JZ1aF, RY4 and RY5 HD1-M-DC5V | 00901B, 00726U | 90427U |
| **BJ** PP02122-4 | U21 processor | **4F1**, V1.21 | 9J1, V1.18 |
| | U9 REF01 | T027 | T826 |
| | U14 MAX150BCPP | 9935 | - |
| | U2 to U7 HA17558 | 9F2 | 9E1 |
| | U10 to U13 HA17008RP | 0D1 | - |
| | HC541, HC574 | 08FL81K, 09ATJ9K | 95AY60K, 95AFJXK |
| | U27 ADM485 | 9812 | 9923 |
| **CD** PP02161-2 | U17 processor | **4H1**, V1.34 | 9F1, V1.23 |
| | V50 µPD70216HLP-16 | 9943 | 9936 |
| | U22, U23 program | M27C512 **0206**, V2.05 | V1.24 |
| | Memories U28, U29 | LC36256PL-10 0A535, HM62256ALP-10 9224 | KM62256DLP-7L |
| | AD7528, MP8775, AD680 | 0024, 9932, 0019 | 9819, 9646, 9836 |
| | Logic chips (GAL) | Lot D008D24 | Lot C920D48 |
| **CH** PP02134-3A, terminus -3 | DAC8248F | S0035 | S9908 |
| | AD680, MC1455 | 0019, 0014 | 9836, 9912 |
| | HD14052 | 0F3T | 8K36 |
| | Logic chips (GAL) | Lot D008D24 | Lot C920D48 |
| **FP** PP02213-3 | U9 processor | **4F1**, V1.07 | 9F1, V1.04 |
| | AD7528, REF01, MAX238 | 0023, T943, 0018 | 9816, T825, 9914 |
| | HC541 | 07E7R2K | 97ADD2K |
| | HA17339, relays TQ2-5V | 0E4, 00621 | 9C2, 90513 |
| | Trimmers VR5, VR1, VR2 | 10 k, 20 k, 2 k | Same values |
| | VR3, VR4 | 100 Ω | Same values |
| **CE** PP02132-2 | DAC8248F, AD7528 | S0035, 0024 | S9908, 9816 |
| | HC574, PC9D10 | 09ATHVK, M8 | 95AFJXK, L7 |
| | Power resistors RW-3 2.2 Ω | W 043 | - |
| **CF** PP02133-4 | AD708AQ, AD7528, AD7537 | 0015, 0027, 9913 | -, 9816, - |
| | Fuses F1 to F4 | GDL 2 A | Same type |
| | Resistors | RW-3 2.2 Ω, HM-3 0.27 Ω | Same |
| | U1, U2 on the heat sinks | Apex power amplifiers in TO-3 cases | Same |
| **DH** PP02143-4 | AD847, AD602 | 9738, 0021 | 9809, 9817 |
| | DAC8248F, DG211 | S0035, G0012A | S9908, - |

## NP, two different boards

| | Filipe, PP02183-1 | Terminus, PP02182-3 and NM PP02181-4 |
|---|---|---|
| Processor | V50 on NP | V50 on NM, 9936 |
| Large logic | Two XCS40, 9829. XC95144XL, 0017 | Many small chips, GALs C923D32 and C926D48 |
| SCSI | NEC U8, 0040 | MB89352A, 9706 |
| Serial | ADM485 0012, SP238A 0022 | ADM485 9923, MAX238 9918 |
| Program | M27C512 **0206** | 1999, V1.32 |
| Tables U33 to U36 | M27C256B 0008 | AM27C256 9926 |
| Font | M27C256B 9948 | AM27C256 9926 |
| Memory | µPD431000 0034, HM5165165 0029, M5416273 | KM681000, TMS45160 and TMS55160 |
| Video converter | ADV478 9903 | ADV478 9813 |
| Fuse F1, SCSI terminator supply | Intact | GDL 1 A, intact |
| Clocks | - | 24.192 MHz (NP), 7.9872 MHz (NM) |

## Boards only one machine has

| Machine | Board | Parts |
|---|---|---|
| Filipe | EF PP02146-2 | 6809 processor, HCTL-2000 0423 and 0433, **AD654JN 0444**, ADM1232 0432, PM7528FP 0418, G65SC51 0024, U632H64 9842 |
| Filipe | EH PP02147-1 | HCTL-2000 0435, AD654JN 0424, CD4052 0430, HC4066 0418 |
| Terminus | AT, option MP-66230 | Processor 9F1, DAC8248F S9908, AD847 9809, AD680 9836, ADM485 9923, relays TQ2-5V and **TQ2-24V** (RY3, RY4) |
| Terminus | ES PP02321-0 | TL082, AD847 9809, HD14052 8L46, GAL PA00494 |
| Terminus | CJ on CH, option MP-60050 | Scan rotation. Filipe's CH has the empty socket |
| Not photographed at Filipe | BH PP02121-0, AC PP02102-2, AD PP02103, AE PP02104 | Seen only at terminus. Relays on BH: HD1-M-DC12V |

## An odd fuse in terminus' power supply

On terminus' AC board, F9 (2 A, +35 V for HT) is a plain straight-wire fuse. All the others are GDL slow fuses with a spring, and the board asks for GDL there too. Someone has replaced it. A fast fuse can blow at switch-on. *[photo; the effect is inferred]*

## What the codes say

- **Terminus' machine was built in or after about September 1999.** Newest parts: 9936 and 9J1. Its HT firmware is dated 1999-10-26, and the extra schematics for scan rotation, an option it has, are stamped 1999-11-04. **So it was probably finished around November 1999 or a little later.** *[inferred; nobody has confirmed that those sheets came with it]*
- **Filipe's was built in or after about October 2000.** Newest parts that look original: 0040, and W 043 on the CE resistors. That fits JEOL's label "2001 1". The CH board agrees: its chip U35 is version C, which the drawing has only since 2000-08-11. *[inferred]*
- **Four processors on Filipe's machine are newer than the machine.** See the [history](sem-ffy00-history.md#about-2004-or-2005-a-large-upgrade).
