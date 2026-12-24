# Logic, memory and converter chips

What the web says about the programmable chips, how long they keep their contents, how to copy them, and what can replace them. Searched on 2026-12-23, and again with [other search engines](README.md#search-engines-and-archives) on 2026-12-24. Rules as in the [README](README.md).

**Results that change something here:**

| Finding | Effect |
|---|---|
| A fading EPROM can often still be read at a lower supply voltage | [Rescuing a fading EPROM](#rescuing-a-fading-eprom) |
| All these chips are promised for 20 years. Most here are 24 to 28 years old | **Copy the last unread ones now:** [U29, U65 and U67](#copying-u29-u65-and-u67) on Filipe's NP board |
| U29 and U65 have had no maker since 2011, and Xilinx names no replacement | A copy is worth more than a spare |
| A free, open design for a reader lists the XC17S40 | [Two ways to read](#copying-u29-u65-and-u67) |
| An AT17LV010, still made, can take the place of U29 or U65. The maker draws this very circuit, and a company did the same with a smaller Spartan for years. **A new chip has the wrong reset setting for our board** | [Set it before use](#replacing-u29-or-u65-with-a-copy) |
| These start-up memories do fail in the field. An owner blames the power supply | [Check the 5 V](#what-other-owners-report) |
| The ATF16V8**B** has pull-ups like the GAL. The ATF16V8**C** does not | [Fit the B](#replacing-a-gal16v8d) |
| The ADV478 has SYNC on pin 5 and BLANK on pin 7 | [Sheet 54 is wired correctly, only two names are swapped](../Boards/NP-image-memory/image-circuits.md#drawing-notes) |

## How long the contents last

| Chip | On these boards | Promised by the maker | Age in 2026 |
|---|---|---|---|
| GAL16V8D, all logic chips | Lots of 1999 and 2000 *[I, from the lot code]* | [More than 20 years, 100 rewrites](https://people.ece.ubc.ca/edc/485/gal16v8.pdf) | 26 to 27 years |
| XC17S40: NP U29, U65 | Date not visible | [20 years](https://techwww.in.tu-clausthal.de/site/Dokumentation/IC_digital/Xilinx-FPGA/Spartan2/PROM_Spartan_FPGA.pdf) | About 26 *[I]* |
| XC95144XL: NP U67 | 0017, spring 2000 | [20 years, 10,000 rewrites](https://www.cs.columbia.edu/~sedwards/classes/2006/4840/ds054.pdf) | 26 |
| M27C512, M27C256B: programs and tables | 1999 to 2002 | No figure in the [data sheet](https://www.komponenten.es.aau.dk/fileadmin/komponenten/Data_Sheet/Memory/M27C512.pdf) that was read | 24 to 27 |
| U632H64: stage position, EF IC5 | 9842, autumn 1998 | [10 years](https://datasheetspdf.com/datasheet/U632H64.html), seen in search results only | 28, but it is written again at every power-off |

**The promise is a minimum, not an end date.** It does not say that a chip fails in year 21. It says that nobody guarantees it any more.

What people report:

| Source | What it says | Reliability |
|---|---|---|
| [Aviation Today, opinion](https://interactive.aviationtoday.com/opinion-the-transient-nature-of-digital-design-part-2/) | UV EPROMs in test equipment now fail regularly after 25 years and more. The author has such an instrument on the bench. A poor programmer shortens the life | First-hand, no numbers |
| [Usenet, 2008](https://groups.google.com/g/comp.sys.tandy/c/fG47i_zvPBU) | One EPROM changed bits after 10 years in use. Writing it again from a saved file cured it | First-hand, one chip |
| [mikrocontroller.net](https://www.mikrocontroller.net/topic/462988), German | Someone found that GALs lose data little by little after about 20 years, and had to buy new ones | First-hand, seen in search results only |
| [Wikipedia](https://en.wikipedia.org/wiki/EPROM) | Many EPROMs still hold their data after 35 years | Second-hand |
| [Thesis, ETH Zurich](https://iis-people.ee.ethz.ch/~schenk/theses/thesis_Herrmann.pdf) | Good cells lose charge slowly, by electrons leaking through the insulation. Heat speeds it up | Research |

**Nobody seems to have counted.** No survey of real failures was found, for EPROMs or GALs.

**Light:** the M27C512 data sheet says that a week of direct sun, or about three years of room light, can erase the chip. Leave the labels on the windows. In a [Hackaday test](https://hackaday.com/2021/06/29/just-how-vulnerable-to-accidental-erasure-are-eproms-anyway) even paper labels protected the chips from a strong UV lamp for hours, search result only.

### Advice

1. **Every dumped chip here is safe,** because it can be written again. Without a copy are NP U29, U65 and U67, half of the [EVAC V2.07 program](h8-338.md), and the logic chips on EF and EH. Those last ones are [soldered: leave them alone](../Boards/GALs.md#filipes-unread-stage-chips).
2. Read each chip twice, with the chip taken out and put back in between. Compare both files.
3. Keep the original chips, even after replacing them.
4. If a machine shows strange faults, compare the chips with the files here. A few changed bits mean that the chip is fading. Write a new one.
5. **If a chip reads differently each time, do not give up. Read it at a lower supply voltage,** see below.
6. Do not rewrite healthy originals to "refresh" them. A new chip is cheaper than a mistake. *[I]*

### Rescuing a fading EPROM

Fading turns programmed 0s into 1s. At a lower supply voltage the chip still sees a weak 0 as a 0. Three sources describe this. Only the last two report a success:

| Source | Method |
|---|---|
| [Hackaday, reader's comment](https://hackaday.com/2018/04/07/reviving-an-electron-microscope-with-arduino) | Read at 5 V, then with a 1N4148 diode in the supply line, about 4.3 V. If they differ, the lower one is probably right. Then try two diodes |
| [Electronics Point](https://www.electronicspoint.com/forums/threads/how-to-read-unreliable-eprom.22657/), search result only | Read at 5, 4.5 and 4 V. When the two lowest agree, write that into a new chip. Another user succeeded at 4.2 V |
| [Applefritter](https://www.applefritter.com/node/32756) | Read many times and keep every bit that was ever 0. Two separate runs gave the same result |

- This is below the voltage that the makers allow, so a chip may give nonsense. Reading at a lower voltage cannot erase it. *[I]*
- **It works the other way round as a test:** a weak 0 fails first at the highest allowed voltage, 5.25 or 5.5 V. *[I]*
- U29 and U65 are made in the same way, so it should help there too. *[I]* For GALs nothing was found.

## Replacing a GAL16V8D

| Choice | Status | Good to know |
|---|---|---|
| GAL16V8D | [Ended by Lattice](https://www.latticesemi.com/Support/MatureAndDiscontinuedDevices). The last deliveries were due by the end of 2014, seen in search results only | Only old stock. Used or relabelled chips are common, see below |
| **ATF16V8B** (Microchip) | [Data sheet](https://www.rcscomponents.kiev.ua/datasheets/ATF16V8B.pdf): 20 years, 100 rewrites. [In production](https://www.microchip.com/en-us/product/ATF16V8B), 20-pin DIP type ATF16V8B-15PU, seen in search results only | **Best choice.** Same fuse file. Open inputs are pulled high, as in the GAL |
| ATF16V8C (Microchip) | [In production](https://www.microchip.com/en-us/product/atf16v8c), [data sheet](https://www.farnell.com/datasheets/2295879.pdf) | Open inputs stay at their last level instead of going high. Pin 4 can become a power-down pin: choose "ATF16V8C", not "ATF16V8CEXT", in the programmer |

**Cheap old GALs are a gamble.** In [2026 an Amiga owner](https://www.amibay.com/threads/amiga-3000-u714-gal-problem-solved.2460033/) bought five GAL16V8D from AliExpress. Three files worked, the fourth failed at a different fuse each time. **With new ATF16V8B chips everything worked at once.** So a chip that works with one file can still be bad. *First-hand.*

**The maker agrees with the choice:** Microchip calls the [ATF16V8B and C](https://support.microchip.com/s/article/GAL16V8-replacement) the most suitable replacements, with the same pins and the same fuse file. It asks buyers to compare the data sheets.

**Avoid the low-power type ATF16V8BQL as well.** A [replacement project for the Apple SE/30](https://git.applefritter.com/Macintosh-HW/SE30/blame/commit/53c76a8ba022d7c707c2aea1b51e950eb0a666a4/README.md) reports that some low-power B chips do not work there, and also suspects the C type because of its inputs. *First-hand, one computer type, seen in search results only.*

**Why the pull-up matters:** a GAL reads an unconnected input as 1. If a cable is unplugged or a line is released by all chips, an ATF16V8C can read 0 instead. Whether any of our boards depends on it was not checked chip by chip. With the B type the question does not come up. *[I]*

**Programmers:**

- XGecu lists the GAL16V8D, ATF16V8B and ATF16V8C for the [TL866II Plus](http://www.autoelectric.cn/MiniPro/TL866II_List.txt), [T48](http://www.xgecu.com/MiniPro/T48_List.txt) and [T56](http://www.xgecu.com/MiniPro/T56_List.txt).
- **Use XGecu's own software for GALs.** The free program `minipro` has an [open report from 2021](https://gitlab.com/DavidGriffith/minipro/-/issues/232) that it handles some mode bits of the GAL16V8D wrongly.
- [Afterburner](https://github.com/ole00/afterburner) is a free GAL programmer built on an Arduino. It does the GAL16V8D and the ATF16V8B.
- **To check a file without a chip,** [gal_sim](https://github.com/robsonde/gal_sim) shows a GAL16V8 file as equations and lets you switch the inputs, in the browser. FuseCraft's `jedcompare` tests whether two files do the same. Neither was tried here.
- **Read protection:** it can only be removed by erasing the chip. None of ours is protected.
- An owner of an old TL866**A** could [not program an ATF16V8C](https://www.eevblog.com/forum/projects/lattice-gal16v8d-availability/). XGecu added that chip to the TL866II in 2018, so keep the software up to date.
- The [first-fuse reading fault](../Firmware/README.md) of some of our dumps was not found described anywhere.

## Copying U29, U65 and U67

**These three chips on Filipe's NP board (PP02183-1) are the only ones there without a copy.** U29 and U65 are XC17S40 memories that load the two large logic chips at every power-on. Xilinx took the last orders on [2010-11-23](https://docs.amd.com/v/u/en-US/xcn09002). The logic chips XCS40 ended on [2011-10-18](https://www.rcscomponents.kiev.ua/datasheets/xcn10016-datasheet.pdf). Both have "no direct replacement".

The photo of the board shows two helpful things: *[P]*

- **U29 and U65 are 8-pin DIP chips in sockets.** Their pins enter the round contacts of a black socket, like those of the program chip U70 next to them. The pins of U29 are as far apart as those of U70, and twice as far apart as those of the soldered chip U69. The data sheets list the 5 V XC17S40 only as [8-pin DIP or 20-pin flat](https://yibeiic-shop.oss-cn-hangzhou.aliyuncs.com/media/collection/xc17s20xlvo8c0168-bG7MBA3P-KZYx7YVdj.pdf). Look once more before pulling. **If one is soldered after all, never unsolder it:** use Way 2.
- **The pin rows NP30, NP31 and NP32 are fitted.** Nothing has to be soldered or clipped on.

### Way 1: read the chip in a programmer

Switch off, pull the plug, mark which chip was where, take it out. One chip at a time.

| Reader | Source | Note |
|---|---|---|
| **Arduino, 5 V type** | [Our own reader](../Boards/NP-image-memory/U29-U65/README.md), with wiring and steps | Cheapest. Works with a simulated chip. **Not yet used on a real one** |
| Elnec programmers | [Elnec, XC17S40](https://www.elnec.com/en/device/Xilinx/XC17S40/) | Professional. A repair shop may have one |
| `xc17_prom_prog` | [GitHub, msinger](https://github.com/msinger/xc17_prom_prog) | Free design: board, logic and program. Lists the XC17S40. **It can also read with a reduced margin, which shows fading bits.** The author used it on other sizes; an XC17S40 test is not mentioned |
| TL866II Plus, T48, T56 | Lists above | **Cannot do it.** No XC17 chip is in the lists |

Also note the polarity of the reset pin, which is stored separately. On this board it must be "active low", because INIT drives it. *[S: 50, 51]*

### Way 2: record it while the machine starts

The whole content passes over the pin rows at each power-on. Any logic analyser with 5 V inputs will do. Connect it with the power off. **Full steps: [Recording U29 and U65](../Boards/NP-image-memory/U29-U65/recording.md).**

| Signal | NP30 (for U29) and NP31 (for U65) |
|---|---|
| Ground | Pin 2 |
| Clock CCLK | Pin 3 |
| DONE, goes high at the end | Pin 4 |
| Data DIN | Pin 6 |
| INIT, goes high at the start | Pin 8 |
| **Do not touch** | Pin 1 is +5 V. Pin 5 restarts the loading |

*[S: 50, 51; pin numbers printed on the board: P]*

| Setting | Value | From |
|---|---|---|
| Start | INIT going high, or the first clock | [Spartan data sheet](https://techwww.in.tu-clausthal.de/site/Dokumentation/IC_digital/Xilinx-FPGA/Spartan2/spartan.pdf) |
| Take the data | At each rising clock edge | Same |
| Clock | 0.5 to 1.25 MHz. It may change to 4 to 10 MHz after the start | Same |
| Sampling | 50 MHz or more | *[C]* |
| Length | 0.26 to 0.66 s, or under 0.1 s if fast | *[C: 329,312 bits]* |

**How to know that the copy is good:** run [check_copy.py](../Boards/NP-image-memory/U29-U65/README.md#is-the-copy-good). It tests every block, for a recording or a chip reader, and was proven on a public file for the sister chip XCS40XL. What it looks for: *[from the same data sheet]*

1. It starts with eight 1s, then `0010`, then a 24-bit number.
2. Then come 1,076 blocks of 306 bits. Each begins with a 0 and ends with four check bits.
3. In total 329,312 bits, 41,164 bytes. A few more clocks at the end are normal.
4. Two recordings are identical.

### U67, the level converter

U67 is read through NP32. The chip refuses if JEOL set its read protection, and nothing is lost by trying. **Only read. Never choose "erase" or "program".** Free tools:

- [Glasgow](https://whitequark.github.io/glasgow/applet.memory._25q/applets/program/xc9500xl.html), which has a read command for this family.
- [openFPGALoader](https://github.com/trabucayre/openFPGALoader), whose source code has a read routine for it.

The chip runs on 3.3 V but its inputs accept 5 V. AMD took the last orders on [2024-06-29](https://docs.amd.com/api/khub/documents/dMlH3aggJHJ3QKcIaJLsCg/content).

### Replacing U29 or U65 with a copy

**An AT17LV010 in the 8-pin case should fit,** once there is a copy to write into it. *[I; data sheets and the sources below]* Not tried on this board.

| Evidence | Strength |
|---|---|
| Microchip's [application note on fitting ready-written AT17 chips](https://ww1.microchip.com/downloads/en/Appnotes/doc3032.pdf), figure 4, draws our circuit: data to DIN, clock to CCLK, enable to DONE, reset to INIT, pin 7 to the supply. It names the Spartan family | Maker's document |
| A company wrote on [AMD's forum, 2026](https://adaptivesupport.amd.com/s/question/0D5Pd00001UqttYKAR/problem-configuring-a-xilinx-xcs10-fpga-from-an-atmel-at17-serial-prom?language=en_US) that it has built boards with a Spartan XCS10 and copied AT17 chips for years. Its newest copies verify, but do not start the logic chip. The cause was not found | First-hand, smaller chips of both families |
| On [the same forum](https://adaptivesupport.amd.com/s/question/0D52E00006iHwQvSAK/xc17s30-replacement?language=en_US) someone replaced an XC17S30 by an AT17LV512. It worked, but DONE stayed low | First-hand, very short |

**Do not buy the [AT17N series](https://dtsheet.com/model/867876):** it is for 3.3 V only.

#### ⚠ The reset setting

Pin 3 can work in two ways, and our board needs "reset when low". **A new AT17LV010 comes set the other way.** The setting is stored outside the normal contents, so a copy can verify without a fault and still not start the logic chip. The two makers also use opposite values:

| Chip | Where | Value our board needs |
|---|---|---|
| [XC17S40](https://adaptivesupport.amd.com/s/article/188) | 10000h to 10003h | `00 00 00 00` |
| [AT17LV010](https://ww1.microchip.com/downloads/en/AppNotes/doc0437.pdf) | 20000h to 20003h | **`FF FF FF FF`** |

- These are addresses in the programmer. Some programmers use others, or offer a menu item such as "reset polarity".
- One user had trouble setting it with a [GQ-4X programmer](https://www.mcumall.com/Forum/topic.asp?TOPIC_ID=14127) and describes a way round.
- A wrong setting would explain the company's failure above. *[I]*
- **Check before fitting:** read the new chip with [our Arduino reader](../Boards/NP-image-memory/U29-U65/README.md), command `r`. If only `R` gives data, the setting is wrong. *[I]*

| | XC17S40 | [AT17LV010](https://static.chipdip.ru/lib/204/DOC000204533.pdf) |
|---|---|---|
| Pins 1 to 5, 8 | Data, clock, reset, enable, 0 V, +5 V | The same |
| Pin 6 | Not used | An output. Must not be connected to anything |
| Pin 7 | +5 V | Must be at +5 V: same |
| Size | 329,312 bits used | 1,048,576 bits |
| Reset setting | Active low here | **Must be set to active low,** see above |
| Supply | 5 V | 3.3 V or 5 V |
| Made today | No | [Yes](https://www.microchip.com/en-us/product/AT17LV010) |

The T56 programmer lists it, the TL866II Plus and T48 do not. It can also be written over two wires by a small self-made programmer, [as the maker describes](https://ww1.microchip.com/downloads/en/AppNotes/doc0437.pdf). No ready-made free one was found. Measure pins 6 and 7 of the empty socket first: the drawing does not show them. The bit order in the file can be reversed between programs, so check a written chip in a second reader or by recording its start.

**The logic chips can also be loaded from outside,** through NP30 and NP31. With MODE high, an XCS40 waits for data and clock from another device. So a saved copy can start the board even without U29 or U65. *[I, from the Spartan data sheet and sheets 50 and 51]*

### What other owners report

- **These memories do fail.** On [AMD's forum, 2024](https://adaptivesupport.amd.com/s/question/0D54U00008VQcmfSAD/please-help-spartanxl-xcs20-copy-prom-xc17s20pc?language=en_US) a repairer of industrial equipment had several boards with a dead XC17S20, the smaller brother. A good chip from another board cured them. The repairer mainly blames the supply that feeds both chips. *First-hand.* **So check the 5 V on NP before fitting a rare chip.**
- That repairer found no way to copy the chip with Xilinx's own tools. Our two ways do not need them.
- **A logic chip can be taken from other old equipment.** Yamaha's DM2000 mixing desk has an [XCS40-3PQ240C](https://www.easymanua.ls/yamaha/dm2000/manual/479533?p=67), a 5 V XCS40 in the 240-pin case that NP has too *[P]*. Compare the speed number first: a higher one is faster.

### What a copy would tell us

[Project Combine](https://prjunnamed.github.io/prjcombine/) has worked out the file format of the Spartan and XC9500XL chips. **So the logic in U29, U65 and U67 could be decoded,** like the GALs.

- **U67 would be easy.** The free [FuseCraft](https://github.com/reinauer/FuseCraft) can read the file of an XC95144XL and write out its equations, according to [its manual](https://github.com/reinauer/FuseCraft/blob/main/doc/jed-tools.md#xc9500xl-fuse-maps). It is new, from November 2026, and was not tried here.
- **New contents for an XCS40XL can still be made.** The [573in1 project](https://github.com/spicyjpeg/573in1/blob/main/doc/fpga.md) wrote its own for a Konami arcade board, with Yosys and Xilinx ISE 4.2. That is the 3.3 V sister chip. If a copy were ever lost, this shows that a rewrite is possible, but it would be a very large job.

Decoding the two XCS40 would be a large job too, and no ready-made tool that writes out the circuit was found. An attempt on an older Xilinx type in the [Weather STAR 4000 project](https://hackaday.io/project/178144-reverse-engineering-the-weather-star-4000/log/190204-the-fpgas) was given up because the scripts had faults, search result only. The owner of [another machine with XCS40 and XC17S40 chips](https://red.127.pp.ua/r/FPGA/comments/1kh5ivl/is_it_possible_to_view_the_configuration_of_a) asked on Reddit how to view the contents. The answers seen named no tool either, search result only.

## Program and table memories

| Fitted | Replacement today | Note |
|---|---|---|
| M27C512 | [AT27C512R](https://www.microchip.com/en-us/product/at27c512r), in production | Can be written once. The TL866II Plus lists it |
| M27C256B, AM27C256 | [AT27C256R](https://www.microchip.com/en-us/product/at27c256r), still offered | Same |

Choose the 28-pin DIP case and a speed at least as fast as printed on the old chip. For the processors with built-in memory see [H8/338](h8-338.md).

## Video and image memory chips

| Part | Finding | Source |
|---|---|---|
| ADV478, NP U61 | Obsolete. Meant as an equal of the Brooktree Bt478. The faster **Bt481A replaces the Bt478,** so it is a candidate too. Both makers' statements, not tried here. Filipe's is the 35 MHz grade *[P]* | [Data sheet](https://docs.ampnuts.ru/analog.com.datasheet/adv471/991381ADV471.pdf), [Analog Devices article](https://www.analog.com/en/resources/analog-dialogue/articles/cmos-video-dacs-memory-interface-3-outputs.html), [Bt481A](https://www.dosdays.co.uk/media/brooktree/BT481.pdf) |
| | The three overlay inputs win over the picture. Text is colour 1, the cursor colour 2, background colour 4. If they meet, the numbers add up *[S: 54; data sheet]* | Same |
| M5416273-60, NP U58 | An OKI MSM5416273: 262,144 × 16 bits with a 512-word output row, 5 V. Obsolete | [Data sheet](https://assets.sourcengine.com/datasheets/a4c51af3-5788-4a68-ba1d-712543e5a755.pdf). **Likely substitute: [Samsung KM4216C258](fis-and-imaging.md#live-picture-memory-u58)**, same pins, not tried |
| TMS55160, terminus NP | 262,144 × 16 bits with a **256**-word output row, 5 V. **Not interchangeable with the OKI chip** *[I]*. A seller lists Micron MT42C256K16C2SG-8 as [comparable](https://findchips.com/detail/tms55160-80dgh/Texas-Instruments?f=dsa), search result only | [Data sheet](https://static.datasheets.com/doc/2497384-texas-instruments-tms55160-80dgh-ds.pdf) |
| HM5165165FTT6, NP U37 *[P]* | 4M × 16 bits, 60 ns, 3.3 V only, 50-pin TSOP. 4,096 refresh cycles, address lines A0 to A11. One data sheet covers it and its brother HM5164165F, which needs 8,192 cycles and also A12 | [Data sheet of both, F series](https://www.next.gr/components-datasheets/HM5164165.pdf) |
| | Other makers' chips of the same kind: Siemens HYB3165165BT and IBM 0165165. Compare pins and speed first | [Siemens](https://dtsheet.com/model/1984768), [IBM, seller's comparison](https://findchips.com/detail/hm5165165ftt-5/Elpida-Memory-Inc), search results only |

## D/A, A/D and other chips

For DAC8248 and AD602 see [Converters and filters](parts-and-drawings.md#converters-and-filters). For the stage chips HCTL-2000 and U632H64 see [Motor stage](motor-stage.md).

| Part | Where | Status and replacement | Source |
|---|---|---|---|
| AD7541 | CH, picture height D/A U32 | AD7541A: not for new designs. **LTC7541A and MX7541A: in production,** described by the maker as direct replacements | [LTC7541A](https://www.analog.com/en/products/ltc7541a.html), [MX7541A](https://www.analog.com/en/products/mx7541a.html) |
| AD7528, PM7528 | CD, CE, CF, CH, FP, EF, EH | TLC7528 is interchangeable and still sold | [Texas Instruments](https://www.ti.com/product/TLC7528) |
| MP8775 | CD, NP | **[MP8776: the maker's successor with the same pins](fis-and-imaging.md#picture-converter-mp8775),** not tried. Otherwise a TLC5510A [on an adapter](automatic-functions.md#mp8775-to-tlc5510a) | [Data sheet](https://radio-hobby.org/uploads/datasheet/67/mp87/mp8775.pdf) |
| MB89352A | NM, SCSI | Obsolete. No replacement found | [Listing](https://datasheets360.com/part/detail/mb89352psh/3143697986521264260/) |

## Downloaded files

In `Research/downloads/logic-chips/`, not in the repository. "Link above" and plain names mean the link given for that item on this page.

| File | Source | SHA-256 |
|---|---|---|
| `adv478.pdf` | ADV478 data sheet | `e992ad863baff2a16ee4a7e91d864b87e194c8981a22ae670a57af6268bf2bd1` |
| `afterburner.md` | Afterburner | `16defde81be6e136eebc96232d422f0b015a05ea704683ce1e8a41ddc9959d6f` |
| `at17c010.pdf` | [Older AT17C data sheet](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/1121/AT17C%28LV%29010%2C512.pdf) | `79a21e1f5ac507a3f13febdbae7e585d06a02504083899c09c5b62e7b18a5372` |
| `at17lv.pdf` | AT17LV data sheet | `3a10cd9b25503478e5d0ea394b1cea12bf7cccc40c0d8801f0cf4ff54cf01533` |
| `atf16v8b.pdf` | ATF16V8B data sheet | `3bc25db4c562509890ec758c1cf0d379b7efa81f9657354fb554b6c82202ba56` |
| `atf16v8c.pdf` | ATF16V8C data sheet | `695c065b7e1dc14adb458cbbe086c77dbae7e9c2210a447112a2d0acd7f83d96` |
| `an3032.pdf` | AT17 application note, link above | `4108563a8fe20944c583f8af33fd46f00ee5465278ed75316b25d9d0fcce0910` |
| `at17prog-2003.pdf` | AT17LV programming specification, revision K, link above | `a20eae648022c31f36d1be460dee98fb1db1f69a012f20d87e81baf6e311b123` |
| `at17prog.pdf` | The same, [revision H of 2001](https://extranet.mandieselturbo.com/electronics/datasheets/MicroChip/AT17LVxxx/doc0437.pdf) | `d43df3cc51d6c16b3432eaccf8b622de20d705d5b432228edae96a8f21b4a469` |
| `bt481.pdf` | Bt481A data sheet | `bb013416835a6b432dd69d23a24187d8a1441a50c680d40f0470d348495d5a44` |
| `digital2.html` | Aviation Today, opinion | `e86f342b013d4eee4187c4581c488528ff2e094bb7f032f78a75352bcd2921a7` |
| `ds030-2008.pdf` | [Version of 2008](https://yibeiic-shop.oss-cn-hangzhou.aliyuncs.com/media/collection/xc17s20xlvo8c0168-bG7MBA3P-KZYx7YVdj.pdf), same facts | `4265b42d8a515655e6c1f6787c2da5b3e1523f26a4cdf78d077617ca77d1254d` |
| `ds030.pdf` | XC17S00 data sheet of 2001 | `d394d10fbfec2ebbeea662bf00d97bf01ab36082c79cd71aa7fd9cff6d522a04` |
| `ds054.pdf` | XC9500XL data sheet | `f496451abee01cf8e99ec5fc1ea46a38df5fc6f19c9ba5e84d191c8cddff2b6a` |
| `ds060.pdf` | Spartan data sheet | `9b071f082e1fae389a126c09d37fa455bc1f0226db6c9d30343bd43b82facbb9` |
| `elnec-xc17s40.html` | Elnec device page | `0fd97e6ee989560ec501e9771989a17cfdc05338154ad9e42666c979254ea227` |
| `gal16v8.pdf` | GAL16V8 data sheet, link above | `bbe7bc602f62cd54973b0de11c75371440651c94f29e5cfd487a070fc11dc8e5` |
| `gal16v8d-farnell.pdf` | [Farnell](https://www.farnell.com/datasheets/3723012.pdf), Lattice end-of-life papers. Not used | `f0115ed422d7a1d5274700987d6a1e7786b2c0596b082ed5b5e724f8d6f6adbe` |
| `glasgow-xc9500xl.html` | Glasgow, XC9500XL page | `3502a772a32be034cdbd490e2aaccfaeed4c97c17f5190fe4ad06cea3e05ea3b` |
| `h8338.pdf` | H8/338 manual, see the [H8/338 page](h8-338.md) | `6c0fcb9bcb399c20cef9cbba627a763e7b8a5927480ea74311947fa0d57fd9a3` |
| `hm5164165.pdf` | Shared data sheet of HM5164165F and HM5165165F | `1dab7b0ae95f94204971d328ca6281d3c8c2abc6c8df87ffe4632e6c005a5b90` |
| `lattice-discontinued.html` | Lattice list, link above | `1ab9be696ad23b661e94425aa962161f6143dfa1083e8f5de065c4574bc094a4` |
| `m27c512.pdf` | M27C512 data sheet | `87a71aba370ad171e5c9179e7eaac496fcacb1980e709fd7538d34630c6a15f4` |
| `minipro-devices.xml` | [minipro device list](https://gitlab.com/DavidGriffith/minipro/-/raw/master/infoic.xml) | `9bb35ee9821cd60d43a709c0534888ab6ac29445370d81fb87d2ba7f3a3f179e` |
| `minipro-issues.json` | minipro, list of reported faults about GALs | `48f244abcdea2ab82ef605c1f30914c03a7334305d321d7f027b7a9197848472` |
| `mp-232.json` | minipro fault report 232 | `1c7b248f5afcf36bf2828d3f18f763d3037ee074b27aed6bd0c4b46cf2bf56e8` |
| `openfpgaloader-xil.cpp` | openFPGALoader source | `7d1ed5684c99db3c0aaf99674eb45d792b4892bb808cbcdd36ce72b00b23c1e2` |
| `prjcombine.html` | Project Combine | `5bc10f7177ad94fe1ff84fde53e521a29beace81731cccd1cf39f06a826e8149` |
| `t48-list.txt` | XGecu list for the T48 | `7e1c9c141aad0f191dd3be91206f92831e266a2bd0a4b5fd1149797a9ea5e133` |
| `t56-list.txt` | XGecu list for the T56 | `24ed5e2b7f3ef7a1ba8a82b5fb8ade7843e1b85993dd6fa1cbf8665c0bfb1dd4` |
| `thesis-herrmann.pdf` | Thesis on charge loss | `245a6c042d099cefb3f4a665daec7493dd8f97003aa575e75c20c49dffe5216a` |
| `tl866-list.txt` | XGecu list for the TL866II Plus | `fcec9a19f8cef6184520fdaaf79bcc91f2c103eb954782797b6e831547916d5b` |
| `tms55160.pdf` | TMS55160 data sheet | `a6d6a9f68e90cf7e7db78725843ca9d8e8db7c936a3b1b7368f80974c54c2dfb` |
| `xc17prog.md` | Reader for XC17 chips | `fdef2890f62bb4249d2d779b8cf645cd783c82a4f0088f09578a0ed258c2ebb3` |
| `xcn09002.pdf` | Notice XCN09002 | `fad8b69ced11cf000b68e0628c25bd9ac545e2055fc73b35d7b3665be97d53da` |
| `xcn10016.pdf` | Notice XCN10016 | `524795d65c32344119f537849af32198fa055af7de71e2ac39fb9e3a88f56d99` |
| `xcn23009.pdf` | Notice XCN23009 | `cbbcb33d6949557ff3bedad8ae4c19d2fefdac0650af38a5961f259d49756a02` |
