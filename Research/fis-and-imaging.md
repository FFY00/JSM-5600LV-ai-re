# FIS and imaging: the processor, SCSI, U29/U65 and image capture

For the boards [NP](../Boards/NP-image-memory/FIS-V3.14/README.md) (Filipe) and [NM](../Boards/NM-image-processor/FIS-V1.32/README.md) (terminus). Searched on 2026-12-23 in English, Japanese, German, French, Russian, Chinese and Korean. The last two of four rounds found nothing new. **Searched again on 2026-12-24 with [other search engines](README.md#search-engines-and-archives):** DuckDuckGo, Bing, Ecosia and Google, and the search pages of GitHub, OpenAlex, Europe PMC, the Internet Archive and Arquivo.pt.

**Already on other pages:** [how long the chips last, replacements, video chips](logic-chips.md), [recording the SCSI link](communication.md), [other owners' PC programs](software.md).

## What this changed

1. **U29 and U65 can be read with a 5 V Arduino, and a copy can be checked to the last bit.** [Instructions and programs](../Boards/NP-image-memory/U29-U65/README.md)
2. **The real speed of FIS is known.** NEC's tables give 152 ms for a command that took 150 ms on a real machine.
3. **Read pictures only from even addresses on Filipe's board.** The emulator had hidden this.
4. **Filipe's board should send pictures up to four times faster than terminus'.** Not measured.
5. **The picture converter MP8775 has a maker's successor with the same 20 pins, the MP8776.** Not tried. [Details](#picture-converter-mp8775)
6. **The live picture memory probably has a substitute too,** the Samsung KM4216C258. Not tried. [Details](#live-picture-memory-u58)
7. **Filipe's NP board brings out everything needed to record the picture without the PC.** [How](#recording-only-without-moving-the-beam)
8. **Filipe's board type is for sale,** PP02183-1. **One comes from a JSM-5600LV and seems to carry the same U29 and U65 as Filipe's.** [Offers and differences](#spare-np-boards)
9. **An open image capture device fits the voltages of JEOL's external scan input.** Not tried on a 5600.

## U29 and U65

XC17S40 with the contents of an XCS40.

| Finding | Source | Reliability |
|---|---|---|
| Reading needs only 5 V on pins 7 and 8, two fixed levels and a clock. New data comes at most 80 ns after the clock rises. No lowest speed is given | [Xilinx DS030](https://www.cs.york.ac.uk/rts/docs/Xilinx-datasource-2003-q1/datasheets/ds030.pdf) | Data sheet |
| Size 524,288 bits, an empty chip reads all 1, writing needs 12.0 to 12.5 V on pin 7, the factory reset setting is active high. Pin 6 goes low after the last bit | [Xilinx programming specification, revision 2.1](http://ebook.pldworld.com/_Semiconductors/Xilinx/DataSource%20CD-ROM/Rev.3%20%28Q1-2001%29/documents/www.xilinx.com/support/programr/files/17s00.pdf) | Data sheet. **Our reader now uses pin 6 to prove that no clock was lost** |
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
- **Measured on another computer with an MB89352:** a [Sharp X1turbo owner](http://www.ops.dti.ne.jp/config/cz8/scsi.html) (Japanese) got 256 KB/s byte by byte and 539 to 640 KB/s in bursts, about 96 % of what a 4 MHz Z80 can do. *First-hand.* terminus' board reaches about 900 KB/s. **Both fit the rule that the processor sets the limit, not the chip.** *[I]*

## Spare NP boards

Seen on 2026-12-24, found with Bing and DuckDuckGo by the board number. D is at SPW Industrial, the others on eBay. All are **PP02183-1, the same board as Filipe's.** Prices without shipping. Sellers' statements on condition were not checked, and listings disappear.

| | [A](https://www.ebay.com/itm/307232814626) | [B](https://www.ebay.com/itm/277451818423) | [C](https://www.ebay.com/itm/158158226093) | **[D](https://spwindustrial.com/jeol-technics-pp02183-1-pcb-for-jsm-5600lv-used/)** | Filipe's *[P]* |
|---|---|---|---|---|---|
| Price | 425 USD | 526 USD | 750 USD | 1160 USD | |
| Model on the labels | 6460 | 5910 | 6060 | **55/56** | 55/56, 5600 |
| FIS program U20, U21 | 3.16 | **3.14** | 3.23 | **3.14** | **3.14** |
| Line tables U33 to U36 | 1.01 | 1.01 | 1.01 | 1.01 | 1.01 |
| Font U70 | TR0102-006, 1.00 | TR0102-006, 1.00 | TR0101-003, 1.00 | TR0101-003, 1.00 | TR0101-003, 1.00 |
| Start-up memory U29 | 10000C | 10000C | 10000C | **10000B, last letter blurred** | **10000B** |
| Start-up memory U65 | 10001A | 10001A | 10001B | **10002A** | **10002A** |
| Added wire at U24 | Yes | Yes | Yes | Yes, blue | **No** |

*[Labels read in the sellers' photos]*

- **D is the only one that fits as it is.** Its labels agree with Filipe's, and S1 seems to be set to 5600. *[P, small photo]* **If its U29 and U65 are the same, it is also a second source for these two chips.** Ask the seller for a close photo of both before buying.
- **What A, B and C are good for:** a board with working soldered parts, such as the logic chips U19, U32 and U67, the SCSI chip, the memories and the picture converter. **Move all nine of Filipe's own socketed chips over:** U20, U21, U29, U33 to U36, U65 and U70. *[I, not tried]*
- **⚠ On A, B and C set S1 to 5600 first:** 1 ON, 2 OFF, 3 to 8 ON. Board A is set to 5950 and B to 5900, on C it cannot be seen. *[P]* With those settings the program [looks for hardware that a 5600 does not have](../Boards/NP-image-memory/FIS-V3.14/1-hardware.md#switch-s1).
- **⚠ U29 and U65 from A, B and C are not copies of Filipe's.** U29 is one letter later, and U65 has another number, so its contents are probably a different design for other models *[I]*. **Reading Filipe's own two chips is still the first step.** The strange ones are good for practice with [our reader](../Boards/NP-image-memory/U29-U65/README.md).
- **The added wire** joins U24 pins 14 and 7. It puts the X-ray clock on NP16 pin 2 and the input EXT2. *[P; S: 50]* Filipe's board works without it, so note it and compare before use.
- **The price is negotiable by a lot:** board A was sold for **51 USD** on 2026-09-22 and came back at 425 USD. The torn label on U33 and a sticker show that it is the same board. *[P]*
- An eBay listing also says "for JSM-5600LV" ([196489806954](https://www.ebay.com/itm/196489806954)). It may be board D at another price. Its price and photos were not seen. SPW also offers a 6060LV board for 1088 USD, and its photo looks like board C. Offers at Alibaba and module-dcs.com were seen in search results only.
- The labels also show that FIS versions **3.16** and **3.23** exist. We have neither.

## Analogue chips on NP

| Part | Finding | Source |
|---|---|---|
| AD847, U48, U49, U53, U54, U56, U84, U86 to U90 | The maker lists the type as in production, but sellers call the DIP version AD847JN obsolete. Buy spares while they last | [Analog Devices](https://www.analog.com/en/products/ad847.html), [seller](https://www.digikey.de/en/products/detail/analog-devices-inc/AD847JN/611702). Search text only |
| MP8775, U57 | 8 bits, 20 million samples per second, made by Exar. **Substitute: MP8776,** see below | [Data sheet](https://radio-hobby.org/uploads/datasheet/67/mp87/mp8775.pdf) |

### Picture converter MP8775

NP U57 and CD U58. The [data sheet](https://radio-hobby.org/uploads/datasheet/67/mp87/mp8775.pdf) of March 1999 confirms the pins on our drawing one by one.

| | MP8775 | [MP8776](https://datasheet.octopart.com/MP8776AS-Exar-datasheet-180632660.pdf) |
|---|---|---|
| Pins and cases | 20 pins: AN = DIP, AS = SOIC, AQ = SSOP | The same. The maker calls it the improved MP8775 |
| Pin 20 | Digital ground | Output enable, low = on. **Grounded on both boards, so it is on** *[S]* |
| Speed | 20 million samples per second | Up to 30 million |
| Result comes | 2.5 clocks after the sample | **3.5 clocks, one later** |
| Own reference, used on NP *[S: 53]* | 0.6 V and 2.6 V | The same |
| Goes to sleep | Not mentioned | If the upper reference falls below 0.4 to 0.55 V. The boards give 2.5 V or more *[C]* |

- **Which letters to buy:** NP needs **AQ** (Filipe's is marked MP8775AQ), CD needs **AN** (marked MP8775AN). *[P]*
- **On NP the picture should move by one pixel sideways,** nothing worse. *[I]*
- **On CD** the automatic functions may use one value from before a change of input or direction. Probably harmless, not checked against the program. *[I]*
- Both types are old stock. On 2026-12-24 sellers offered the MP8776AQ for about 4 USD and listed the MP8775AQ too, search results only. **Nobody was found who tried the swap.**
- **Beware of the number:** Monolithic Power sells a voltage regulator called MP8775, and one shop describes the MP8775AQ as a fuse. Ask for a photo.
- **This chip does fail:** in 2008 a dead MP8775AN on a JSM-5610LV gave Z = 0 and no automatic functions. [A new one cured it](software.md#5-a-jsm-5610lv-that-freezes-with-ht-on).
- If neither can be found: [TLC5510A on an adapter](automatic-functions.md#mp8775-to-tlc5510a). It has the same 2.5 clocks.

### Live picture memory U58

It is an OKI MSM5416273, marked M5416273-60. The drawing swaps two digits, MSM5416723.

| | [OKI MSM5416273](https://assets.sourcengine.com/datasheets/a4c51af3-5788-4a68-ba1d-712543e5a755.pdf) | [Samsung KM4216C258](https://assets.sourcengine.com/datasheets/b3b6cd1f-9822-471e-9acc-4892f8fe23fc.pdf) |
|---|---|---|
| Size, supply, case | 262,144 × 16 bits, 5 V, 64-pin SSOP | The same |
| Pins | | **The same function on all 64 pins,** compared one by one |
| Output row | 512 words | 512 words |
| Serial clock | 22 ns (-60) | 18 ns (-6) |
| Write through the serial side | Yes | **No** |
| Clear a row at once (flash write) | Yes | **No** |

- **The missing serial write does not matter on NP:** the serial pins only feed the buffers U59 and U60. *[S: 54]*
- **Open: whether U32 uses flash write.** Only a copy of U65, which holds the logic of U32, can tell. So this is a likely substitute, not a sure one. *[I]*
- Buy the -50 or -6 type. Sellers still list the KM4216C258G-50, search results only.
- **The TMS55160 on terminus' board does not fit:** its output row has 256 words.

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

### Recording only, without moving the beam

If the scan still works and only the PC, SCSI or the picture memory has failed, a recorder is enough. **On Filipe's NP board all the signals are on two plugs:** *[S: 53, 56]*

| Signal | Where |
|---|---|
| Filtered video | NP19, NP20 or NP21 |
| Pixel clock | NP7 pin 4 |
| Start of line, start of picture | NP7 pins 8 and 7 |
| Blanking, line and picture | NP7 pins 6 and 5 |

**NP7 also feeds the scan.** A probe that slips there can stop the scan. Nothing of this was tried.

| Example | What it shows |
|---|---|
| [Teensy LC as a slow scan recorder](https://hackaday.com/2015/09/05/better-image-capture-for-your-scanning-electron-microscope/), [program](https://github.com/benkrasnow/Teensy_slowscan_PC_capture) | A cheap microcontroller and a PC are enough for slow scans. The program has no licence |
| [Thesis, University of Kansas, 2009](https://hdl.handle.net/1808/4549) | Builds the picture from the video alone and finds the edges by calculation. With NP7 this guess is not needed |
| [Paper of 2026](https://europepmc.org/article/PMC/PMC13198577), free to read | Own scan and capture with an Artix-7, two 14-bit outputs, two 12-bit inputs at 20 million samples per second, USB 2.0. Tested on a small desktop SEM, no program published |
| [SEM-Digitizer](https://github.com/MaxPastushkov/SEM-Digitizer), December 2025 | Circuit board and STM32F7 program for an ISI DS-130C. **Early stage:** the program only starts the converters. No licence |

### Notes on external scan

- **External scan needs the option board [ES](../Boards/ES-external-scan/README.md).** Filipe's machine may not have it.
- **The filtered video is on NP19, NP20 and NP21,** and a second video input is NP18. *[S: 53]*

## Other people's descriptions of this image system

None was found, also not in the second search. [US and European patent EP0737997](https://patents.google.com/patent/EP0737997B1/en) of 1995 describes a similar layout, with separate picture and display memories and direct transfer to the PC. It is Hitachi's, not JEOL's.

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
| `xc17s00-programming-spec.pdf` | Programming specification of the XC17S00, revision 2.1, link above | `4666d4a59a1afe90c082eae7da7df9b1d7d567a395a42418810e530a975201ff` |
| `mp8775.pdf` | MP8775 data sheet, link above | `db010f32b8bf8fc1f05e3fb06674f5fce33d54d5992bb825a37c5120da2223fa` |
| `mp8775an.pdf` | The same from [another address](https://radio-hobby.org/uploads/datasheet/67/mp87/mp8775an.pdf) | `e329ab5cd60cf21e126aa5be2d9e0ce37c5253f43dd680ae1b2394364edd8f87` |
| `mp8776.pdf` | MP8776 data sheet, link above | `e74ce926d4b70fc987952d1cc09a531470895b71a6c120c116ad5e7f6db742f4` |
| `msm5416273.pdf` | OKI MSM5416273 data sheet, link above | `0321039cf7636152406f5229426b06712e689280c811d1a572dfb17f88ff09dd` |
| `km4216c258.pdf` | Samsung KM4216C258 data sheet, link above | `3277d70a3b53bd315c13648a9f65bab770eb7e7e81a46b93f6bebfbfc7aca6a8` |
| `makarewicz-2009.pdf` | Thesis, link above | `1c7339bbfd2026198a21712cfd7804a20fe3da8693ab565ac399b2778f1a250f` |
| `ebay-np/a1.jpg` to `a5.jpg` | Photos of listing A | first file `60274bc276a08fd07a03e056b327aa88585bb680ea331a69d9d394048834da36` |
| `ebay-np/b1.jpg` to `b5.jpg` | Photos of listing B | first file `9e6360d5d8628fda91767d17ab54db04f14cc640b04b3ee320dfaa704c187377` |
| `ebay-np/c1.jpg` to `c7.jpg` | Photos of listing C | first file `4526ef62fc613b72225b963a6e19fdc665734c394bd9cdb72bca5344f3e1c605` |
| `ebay-np/d1.jpg` to `d5.jpg` | Photos of the September sale of board A | first file `aa92262a6ce2e05e1991f934dbfe689332c6ce8d3ab783a8827beaf5b370fbce` |
| `shop-boards/pp02103a-2-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `9c440a71ef0913f1cb653a782944571393f67e43bc9811e2ca62de5fcf8e7f40` |
| `shop-boards/pp02103d-2-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `acd9e7c35511f41915a130c7086987727026254ea54b507c636a12043fa607b2` |
| `shop-boards/pp02104a-1-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `4b3fcb57ddb8d036dbc7056c42b1040b4e4298bd50fb8318f1991712c6519e5d` |
| `shop-boards/pp02122-4-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `76e7879f05d615093e7168fe08d7ba248e3381c63efb7ded18dfa0dafc305799` |
| `shop-boards/pp02132-2-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `afbaf727c290076f026f828dee5dfbc83e270154273ab7956688130878369c41` |
| `shop-boards/pp02133-4-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `35b1138b3baddc6ea2ec71b32a397437181c012dbabd532234e7d2a20c4ea6d8` |
| `shop-boards/pp02143-4-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `f74ab9fd83756ed376c4a6e0198b3a6eedc2449ba6f9452efbdc45f1719e3857` |
| `shop-boards/pp02151-6-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `de869c8ce32f6bfc6fa3145063a00966570b852a72c71e14e5d54f29cd23b4bb` |
| `shop-boards/pp02161-2-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `7522364393dc6f141b0a37e75b7dbd31721f689b725909134d9b8c546c0b00a3` |
| `shop-boards/pp02183-1-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `af329ac8a5573aef13328f6adeb89a491f71b3d2aa84e9ed5c3d0ab3ea28e073` |
| `shop-boards/pp02183-1-6060-1.jpg` | Shop photo, [boards of one JSM-5600LV](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `2e950da3354db7376eb0918c10c1d08248953e576dcd84228a143bda48fc55dc` |
| `shop-boards/b1.jpg` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `1a8503e8e1e4adff38a9c5f5ed7696e44010b953821f78837062706a2440d6d3` |
| `shop-boards/b2.jpg` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `abd4124189a8c07cf5cae856624242b0d84a254da726e88016ce44da8d0acfe0` |
| `shop-boards/b3.jpg` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `a64dc9a46ab6d873920657712787901585794459c416875fb754aaabe4198bc6` |
| `shop-boards/b4.jpg` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `de435b4dd965ec053a7a36dcf6322cbe5be4b56a13c5c904ad68c16e1993770b` |
| `shop-boards/b5.jpg` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `252ff3c402a8d2477741c1875484764ee1db71cc8560c0d70b05da02773b52fb` |
| `shop-boards/b6.jpg` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `8518d0cbc533aa8563005926eb27c61f2007343df4d7c533d7bf8568a0e1d7c0` |
| `shop-boards/longi-pp02122-4-1.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `6a2e8e90bd70d05a906aa4a75c6adc39137a2fa9d06d8049e914f09d790cd378` |
| `shop-boards/longi-pp02122-4-2.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `28402fab1978f5bf5efd880dd76098a822a6428a387c917e7ad328e42008679c` |
| `shop-boards/longi-pp02122-4-3.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `34a0bfd38a5e95aa6a5ea67337746771cd0f3125ef8c0a6f2a309085f5f92636` |
| `shop-boards/longi-pp02132-2-1.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `b057bd1d3cf7fa93823cecbd39e130cbd6e520f229e7b5b54f27059dc9b69d01` |
| `shop-boards/longi-pp02132-2-2.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `4f518761dd57f9ebdc6aa2b388acfd229b1593287d2f2a55deb0a526e38555ad` |
| `shop-boards/longi-pp02132-2-3.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `afa3a9ec93138821dbdfdad9cd9671486c523b185bf11c8ede914f4c4dddcf4d` |
| `shop-boards/longi-pp02143-4-1.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `04bb2d1f99f0989210d65cfc5268b129924b526925fc175ca35d87f9f5a6600c` |
| `shop-boards/longi-pp02143-4-2.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `29483a4ffdc14ff89b64c38eac02682e100ba7849190dd98a276c7d46a1bbd78` |
| `shop-boards/longi-pp02143-4-3.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `1ec8e4ee21a746ff630c303596f0b746838e5bff97110b26fee2016542d94e41` |
| `shop-boards/longi-pp02151-6-1.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `beb2a847b78a1886edd275b946bdd59a736f23b3625e26b99a5e66d26d613bd3` |
| `shop-boards/longi-pp02151-6-2.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `b80cfb07a42191d344f97ca9f8855691c3ef2c2379e71cf2f465557f0c7db68f` |
| `shop-boards/longi-pp02151-6-3.webp` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `ef773824cb029820fd0ed5ea3eb370a6f308a9a121df51256751d408fd906f72` |
| `shop-boards/pp02161-2-second.jpg` | Shop photo, [boards for sale](parts-and-drawings.md#boards-of-one-jsm-5600lv) | `9b03e18afe04313fecccf41c8421af9fd00f7661150e37cd4e8615f4740786ed` |
