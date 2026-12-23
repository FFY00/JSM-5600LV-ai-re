# FIS and imaging: the processor, SCSI, U29/U65 and image capture

For the boards [NP](../Boards/NP-image-memory/FIS-V3.14/README.md) (Filipe) and [NM](../Boards/NM-image-processor/FIS-V1.32/README.md) (terminus). Searched on 2026-12-23 in English, Japanese, German, French, Russian, Chinese and Korean. The last two of four rounds found nothing new.

**Already on other pages:** [how long the chips last, replacements, video chips](logic-chips.md), [recording the SCSI link](communication.md), [other owners' PC programs](software.md).

## What this changed

1. **U29 and U65 can be read with a 5 V Arduino, and a copy can be checked to the last bit.** [Instructions and programs](../Boards/NP-image-memory/U29-U65/README.md)
2. **The real speed of FIS is known.** NEC's tables give 152 ms for a command that took 150 ms on a real machine.
3. **Read pictures only from even addresses on Filipe's board.** The emulator had hidden this.
4. **Filipe's board should send pictures up to four times faster than terminus'.** Not measured.
5. **An open image capture device fits the voltages of JEOL's external scan input.** Not tried on a 5600.

## U29 and U65

XC17S40 with the contents of an XCS40.

| Finding | Source | Reliability |
|---|---|---|
| Reading needs only 5 V on pins 7 and 8, two fixed levels and a clock. New data comes at most 80 ns after the clock rises. No lowest speed is given | [Xilinx DS030](https://www.cs.york.ac.uk/rts/docs/Xilinx-datasource-2003-q1/datasheets/ds030.pdf) | Data sheet |
| DATA reaches at least 3.86 V, so a 3.3 V board needs a divider | Same | Data sheet |
| Format: 1,076 frames of 306 bits, each with four check bits | [Xilinx DS060](https://techwww.in.tu-clausthal.de/site/Dokumentation/IC_digital/Xilinx-FPGA/Spartan2/spartan.pdf) | Data sheet |
| **How the check bits are calculated:** CRC-16 with polynomial 8005. The bits go in inverted, the first start bit counts as 1, and the first two data bits of the first frame both count as the first | [Project Combine](https://github.com/prjunnamed/prjcombine), `xilinx-bitstream` | Worked out by others. **We confirmed it** on the next file: all 1,077 frames fit |
| A real, public file for an XCS40XL, the 3.3 V sister | [573in1](https://github.com/spicyjpeg/573in1), `data/fpga.bit` | First-hand |
| Wiring and settings of the XC4000E family, to which the XCS40 belongs | [Project Combine](https://prjunnamed.github.io/prjcombine/) | Worked out by others. No program that draws the circuit. [A paper of 2008](https://dl.acm.org/doi/10.1145/1344671.1344729) did it for newer Xilinx chips |
| The XCS40 can be read back through its test pins only if the design allows it | [Xilinx XAPP017](https://www.cs.york.ac.uk/rts/docs/Xilinx-datasource-2003-q1/appnotes/xapp017.pdf) | Data sheet. [On this board](../Boards/NP-image-memory/U29-U65/README.md#reading-the-logic-chips-instead) |

Nobody was found who has read an XC17S chip with an Arduino. **Our reader rests on the data sheet and a simulation.**

## The V50 processor

Both boards use the NEC V50 (uPD70216, uPD70216H). It runs at half the crystal: 19.6608 / 2 = 9.83 MHz. *[NP: S: 49. NM: the frequency cannot be read in the photo, but the refresh setting fits; I]*

| Finding | Source |
|---|---|
| Clocks of every instruction, table 2-8 | [NEC U13225E, uPD70208H/216H](https://pccomponents.com/datasheets/necv40qfj.pdf) |
| Registers for refresh, wait states and memory areas | [NEC data book 1991](https://bitsavers.org/components/nec/_dataBooks/1991_16_bit_V-Series_Microprocessor_Data_Book.pdf), PDF pages 232 to 257 |
| Instruction manual | [NEC U11301E](https://bitsavers.org/components/nec/V-Series/uPD701xx-um-v50_199706.pdf) |

Both programs set the same values: *[F; NEC data book]*

| Port | Value | Meaning |
|---|---|---|
| FFF2 | 92 | Refresh every 152 clocks, 15.5 µs |
| FFF4 | 73 | Lowest 512 KB, middle area 80000–DFFFF, highest 128 KB |
| FFF5 | 44 | One wait state for ports and the middle area, none for the rest |
| FFF6 | 04 | One wait state for DMA, none for refresh |

**Result:** a real FIS needs 150 ms for `C2 00` with mode 1, and [the calculation](../Boards/NM-image-processor/FIS-V1.32/tools/clocks.py) gives 152 ms for V1.32 and 154 ms for V3.14. [All times](../Boards/NM-image-processor/FIS-V1.32/2-operation.md#real-times). The recording was made with V1.21, so the match is not an exact proof.

## SCSI speed

| | NM, V1.32 | NP, V3.14 |
|---|---|---|
| Chip | MB89352A, asynchronous only | uPD72611, set to asynchronous |
| Transfer | One byte at a time, the bus returns to the processor after each | 16 bits, as long as the chip asks |
| 64 KB | 71 ms, measured on V1.21 | At least 17 ms *[C]* |
| 1280 × 960 picture | About 1.3 s *[C]* | At least about 0.35 s *[C]* |
| What sets the limit | The processor *[I]* | The processor. The chip can do 5 MB/s *[data sheet; I]* |

- **Odd addresses:** in 16-bit transfers the V50 first lowers an odd start address by one, and NEC says to always choose even ones. *[NEC data books 1987 and 1991, DMA section]* This concerns only `E8` and `EA` from your own programs. JEOL's software uses even addresses.
- Sources: [uPD72611 data sheet and manual](https://bitsavers.org/components/nec/_dataSheets/), [Fujitsu SCSI guide 1989](https://bitsavers.org/components/fujitsu/_dataBooks/1989_SCSI_Product_Guide.pdf) for the MB89352.
- No measured speeds of an MB89352 were found.

## Analogue chips on NP

| Part | Finding | Source |
|---|---|---|
| AD847, U48, U49, U53, U54, U56, U84, U86 to U90 | The maker lists the type as in production, but sellers call the DIP version AD847JN obsolete. Buy spares while they last | [Analog Devices](https://www.analog.com/en/products/ad847.html), [seller](https://www.digikey.de/en/products/detail/analog-devices-inc/AD847JN/611702). Search text only |
| MP8775, U57 | 8 bits, 20 million samples per second, made by Exar. **Another maker sells a voltage converter with the same number.** The AD775 works alike, with the same reference pins, but its case was not compared | [Exar entry](http://www.chipdir.nl/f/adc.htm), [AD775](https://studylib.net/doc/18098556/ad775-8-bit-20-msps--60-mw-sampling-a-d-converter). Search text only |

## Capturing the image without FIS

If FIS fails for good, the picture can still be had: a device moves the beam through [JEOL's external scan input](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md#external-scan) and records the video.

| Project | What it is | Fits? |
|---|---|---|
| [Open Beam Interface](https://github.com/nanographs/Open-Beam-Interface) | Open scan generator and digitiser, 14 bits, pictures up to 16,384 × 16,384. Supported: JEOL 35C, 840, 6300/6400, T330 | **The voltages fit:** it handles ±1 to ±10 V, and our input needs about ±4.5 V and ±5.1 V. *[[its documents](https://nanographs.github.io/Open-Beam-Interface/hardware/accessory/generic_selector.html); C]* The 5600 is not on its list |
| [DISS5 and DISS6](https://www.pointelectronic.de/en/parts/smart-controllers/diss6-imaging-scanner-sem/), point electronic | Commercial scan and capture device for the external scan input. **A French service company [fitted a DISS5 to its JSM-5800](https://wjaelectron.com/december-2020/)** in 2020, for pictures up to 16,000 × 16,000 | A close relative works. The 5600 is not named |
| [SEMView8000](https://www.semtechsolutions.com/product/win11-jeol-jsm-5600lv-refurbished-sem/), SEMTech Solutions | **Replaces the whole electronics and has been fitted to a JSM-5600LV.** Pictures up to 8k × 8k | Yes, but nothing of JEOL's electronics stays |
| [SavvyScan](https://github.com/Pr4Et/SavvyScan) | Scan generator for several detectors at once, still maintained in 2026 | Made for transmission microscopes |
| [OpenSEM](https://github.com/stevenlovegrove/OpenSEM) | Plan for open SEM electronics | Early stage, no change since 2022 |
| [LEO 438VP controller](https://github.com/benkrasnow/Electron_Microscope_LEO_438VP_Controller) | New electronics for a whole microscope | Another maker. Useful as an example |
| [ORION](https://www.2spi.com/item/09299-ab/) | Commercial capture device, about 7,500 USD | Names the JEOL 840, 5800, 6300 and 6400. Search text only |
| [Advanced Systems, Japan](https://www.asco.jp/scanning_electron/) | Company that has built SEM scan and capture boards to order | No model named |

- **External scan needs the option board [ES](../Boards/ES-external-scan/README.md).** Filipe's machine may not have it.
- **The filtered video is on NP19, NP20 and NP21,** and a second video input is NP18. *[S: 53]*

## Other people's descriptions of this image system

None was found. [US and European patent EP0737997](https://patents.google.com/patent/EP0737997B1/en) of 1995 describes a similar layout, with separate picture and display memories and direct transfer to the PC. It is Hitachi's, not JEOL's.

A [paper of 2026](https://link.springer.com/article/10.1186/s42649-026-00137-7) describes a scan and capture system with programmable logic for ordinary SEMs. Only its summary was seen.

## Downloaded files

In `Research/downloads/fis-and-imaging/`, not in the repository.

| File | Source | SHA-256 |
|---|---|---|
| `v50hl.pdf` | V50H data sheet, link above | `075df018c2524d9be485e202df95741e7ef681cf5ab60fc6fe9558398fe155e0` |
| `nec-16bit-1991.pdf` | NEC data book 1991, link above | `870b729a37af336287ca5c535a710250cc8c5aa1926fb5a5e982c30a172dacfc` |
| `v50-um-1997.pdf` | Instruction manual, link above | `387837a7735a48bfdb2fc6a2b731b25e96388ebac5f2aa54b4f62d6afe90d68b` |
| `nec-1987-v2.pdf` | NEC data book 1987, volume 2, from bitsavers | `6bf97f69c3b55452c7f7b5673583b05b7d2800d1745957baa841bbbdda53326b` |
| `v20v30-um.pdf` | V20/V30 manual, from bitsavers | `8252fe5ddc0623380b7f28819009e6bb7d2b8e345ef347d9e6f2d299ce97865f` |
| `upd72611-ds.pdf` | uPD72611 data sheet, link above | `07e922cdcb67bfb492624df9063d79b5d5592a9f4d7cc88fa7bd9b455fa4ac59` |
| `upd72611-um.pdf` | uPD72611 manual, link above | `e0b16ab05dcda014a0b0d8332aeeeedfc7dd76fc61765b500487bd17779b752a` |
| `fujitsu-scsi-1989.pdf` | Fujitsu SCSI guide, link above | `c05530f1a04b756686ca561846bf05bb7bf5992b782d5cd0d53b9afd76f74073` |
| `xapp017.pdf` | XAPP017, link above | `2b0a380ae1ebdcb4ad1039e641593ee29352d810ba6a8f8a9d7fd033aaa4f6da` |
| `xapp015.pdf` | XAPP015, readback of the XC4000, docs.amd.com | `fead928399fb3499297f5e515266e401622f7d0ed889dbd64046dde181917496` |
| `ds030.txt` | Text of DS030, link above | `e09f9700941871a219a656043fc97b8645ec4467a1e350746767ce4b5363c6f4` |
