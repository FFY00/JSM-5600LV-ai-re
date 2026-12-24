# Operation panel: what the web knows

Sources about the panel with the knobs and the joystick (OKB, board HJ), its parts and its relatives. Our own documentation is in [OKB-V1.02](../Boards/HJ-operation-panel/OKB-V1.02/README.md). Searched on 2026-12-23, and in twelve rounds up to 2026-12-24, the later ones with [other search engines](README.md#search-engines-and-archives). The last two rounds found nothing new.

## Results in short

1. **The panel is JEOL option 65150, "OKB", also sold as MP-65150.** Several used ones were offered in December 2026. [Details](#the-panel-and-its-versions)
2. **Somebody got this kind of panel running on a JSM-6060 in October 2026.** It needs a straight serial cable, not a crossed one. [Details](#a-panel-brought-back-to-life-jsm-6060)
3. **The knobs are probably optical encoders of the Copal RES20 family,** not the RE20F of today's data sheet. [Details](#knob-encoders)
4. **The manual of the processor is freely available.** It confirms our reading of the firmware, but not how often the replay fault happens. The board needs the 84-pin PLCC type, which dealers still listed in December 2026. [Details](#processor-h8330)
5. **The joystick is from Alps' old RKJXB family,** two axes with 10 kΩ each. No data sheet was found. [Details](#joystick)
6. **JEOL's manual of the JSM-6360 describes the same panel.** It confirms that pushing the joystick to the rear in T/Z mode moves the specimen towards the lens. [Details](#jeols-description-of-the-panel)

## The panel and its versions

| Source | What it says | Reliability | Fits this machine? |
|---|---|---|---|
| [JSM-5600LV for sale](https://store.shopping.yahoo.co.jp/dirwings/04890-0002.html), Japanese shop, 2023 | Photo of this panel lying next to the microscope's PC keyboard | First-hand photo, seen as a small preview. The shop's page is closed to Europe | **Yes, the same model.** Same keys, knobs and joystick as our drawing |
| [JSM-6360 manual, pages 2-11 to 2-13](http://web.archive.org/web/20250602024802/https://www.microscopia.ufmg.br/wp-content/uploads/JEOL-60-series.pdf), JEOL | Describes every key and knob. [Details](#jeols-description-of-the-panel) | JEOL document | Later relative, same panel |
| [JSM-6360LV for sale](https://moov.co/marketplace/sem-fib/jeol/jeol-jsm6360lv/c1a02588f0764f018b022edaa7deff10), dealer, date unknown | The equipment list names "65150(OKB) operation keyboard" | Second-hand, copied from an order list | Later relative |
| [Auction, lot 826](https://www.liveauctionworld.com/JEOL-MP-65150-CONTROL-CONSOLE_i21587396), 2015 | "JEOL MP-65150 control console", with a photo | First-hand photo | **Same keys, four knobs and joystick as our drawing** |
| [JSM-6380LV procedure, page 11](https://clara.nz/docs/hardware/Jeol/JSM-6380LV/supplemental-manual-fit.pdf), a laboratory, date on the page "Apr. 13, 20" | Large clear photo of the front. With FINE SHIFT lit the joystick moves only a limited way. T/Z and R do nothing on that machine | First-hand | Later relative. **Same keys, four knobs and joystick as our drawing** |
| [JSM-6490 brochure, page 5](https://documents.uow.edu.au/content/groups/public/@web/@aiim/documents/doc/uow154696.pdf), JEOL, about 2006 | The "operation knob set" is an option. The joystick moves the motor stage, and the image at high magnification. Clear front photo | JEOL document | Later relative, same panel |
| [JSM-6510 series](https://www.jeol.com/products/scientific/sem/JSM-6510series.php), JEOL | "Operation keyboard" is an option. [The manual of 2009, page 1-16](https://www.manualslib.com/manual/4684117/Jeol-Jsm-6510.html?page=32), says it has a **USB cable** and separate stigmator knobs | JEOL document | **No, a different panel** |
| [JSM-6010PLUS/LA instructions, page 9](https://mse.washington.edu/sites/mse/files/research/SOP_SEM.pdf), University of Washington, 2019 | Photo of a **newer panel**: own knobs for contrast and brightness, no VIEW or STIG key | First-hand | No, a different panel |
| [JSM-6060LV instructions](http://faculty.olin.edu/~jstolk/matsci/Operating%20Instructions/SEM%20operating%20instructions.pdf), Olin College | Use of FINE SHIFT, COARSE and the magnification knob in daily work | First-hand | Relative |

What follows from this:

- **When buying, look for the label MP-65150.** Panels of the JSM-6510 and later have USB or another layout, and do not fit.
- **A used MP-65150 is a source of spare parts,** or a whole replacement. *[I]* The same front does not prove the same firmware. Ask the panel for its version, see [the protocol](../Boards/HJ-operation-panel/OKB-V1.02/5-protocol.md).
- The front stayed the same from the JSM-5600 to the JSM-6490. No firmware version other than V1.02 was found.

### Panels for sale in December 2026

Seen only as search results. Price, state and stock can have changed, and none of the sellers was contacted.

| Where | Price | State |
|---|---|---|
| Yahoo Auctions Japan, listing of about 2026-12-15, title "JEOL 日本電子 MP-65150 SEM" | 3500 yen | Unknown. Yahoo Japan is closed to Europe, a forwarding service such as Buyee is needed |
| [eBay](https://www.ebay.com/itm/138015231194) and [a second listing](https://www.ebay.com/itm/137902544808) | About 275 to 400 US dollars | "Used, working" |
| [Next Day Automation](https://www.nextdayautomation.com/products/used-jeol-mp-65150-control-keyboard-for-jsm-5610-scanning-electron-microscope) | 1400 US dollars | Used. Clear photo of the MP-65150 label |
| [Third eBay listing](https://www.ebay.com/itm/396792518320) | Not seen | "For parts or not working" |

### JEOL's description of the panel

The JSM-6360 manual has the same keys as our panel. It agrees with [our own page](../Boards/HJ-operation-panel/OKB-V1.02/2-operation.md) and with our manual on all points that were compared:

- **T/Z mode: joystick to the rear means shorter working distance,** so towards the lens. To the front means longer. Right is T plus and R plus.
- The focus knob clockwise gives overfocus.
- Moving the joystick further makes the stage faster, and the speed also depends on the magnification.
- FINE SHIFT reaches about ±50 µm at 30 kV and 10 mm working distance. This number is for the JSM-6360.
- INST MAG switches to the last entry of the "Preset Mag" menu. That entry can be changed in the PC software.

## A panel brought back to life: JSM-6060

| | |
|---|---|
| Link | [RECESSIM wiki, JEOL JSM-6060](https://wiki.recessim.com/view/JEOL_JSM-6060) |
| Who and when | Hobby reverse engineering community, work log of September and October 2026 |
| Reliability | First-hand report |
| Fits this machine? | Later relative with newer software. The cable and panel agree with ours |

What it says about the panel:

1. The panel is switched on with `Option.exe` from the installation disc, which then asks for the COM port. Ports 1 to 4 can be chosen. Nothing has to be set in Windows.
2. It did not work with a crossed (null modem) cable. **It worked with a straight cable, female to female.** This agrees with [our wiring drawing](../Boards/HJ-operation-panel/OKB-V1.02/1-hardware.md#cable-and-supply).
3. All functions worked except the stage. The X/Y key did nothing.
4. The cause was the stage program. This newer software has two, `MS.EXE` and `MS5.EXE` (five axes). With `MS5.EXE` the X/Y key lit but no motor moved. After `MS.EXE` was renamed to `MS5.EXE`, both the panel and the screen could move the stage.

Point 4 does not apply directly: software 5.26 and 4.04 have only `MS.EXE`. It does show that **a dead X/Y key can come from the stage setup in the PC and not from the panel.**

The same page also reports on the PC, the SCSI link and the video card.

## Processor H8/330

| | |
|---|---|
| Link | [Hitachi H8/330 hardware manual, 1990](http://www.bitsavers.org/components/hitachi/h8/1990_H04_Hitachi_H8_330_HD6473308_HD643308_Hardware_Manual.pdf), [later edition](https://www.farnell.com/datasheets/34508.pdf) |
| Reliability | Data sheet of the maker |
| Fits this machine? | Same part, by the drawing |

| Question | What the manual says |
|---|---|
| Does the firmware fit this chip? | Yes. The end of an A/D conversion is interrupt 30, at address 003C (table 4-2). Program memory is 16 KB |
| How fast does the serial chip take over a byte? | **Not stated.** Chapter 9 says only that the byte moves when the shift register is empty |
| When can interrupts strike? | Never directly after an instruction that changes the interrupt mask, only one instruction later (4.2.6). Our emulator does not do this. A test copy that does gave the same replay fault, within normal scatter |
| Which voltages count as low and high? | Low below 0.8 V, high above 2.2 V. Inputs with hysteresis (all knob inputs except brightness B): 1.0 V and 3.5 V at the extremes (table 17-2) |
| How is it programmed? | Like a 27C256 at 12.5 V, through a socket adapter. For the 84-pin chip: HS338ESC01H (PLCC) or HS338ESG01H (with window). Only addresses 0000 to 3FFF. **Everything above must be FF, or the chip may be spoiled** (13.2) |
| Can it be erased? | Only the type with a window |
| Which package does the board need? | The **84-pin** one. The pin numbers on our drawing (P3.6 = 1, reset = 12, P1.0 = 78, P3.3 = 82) are those of the 84-pin types in table 1-2. The 80-pin type is numbered differently |

### Buying and programming a new one

Only needed if the chip is dead, or to try the [possible cure](../Boards/HJ-operation-panel/OKB-V1.02/4-firmware.md) for the replay fault. Not tried by us.

- **Type:** HD6473308CP10, or HD6473308RCP10V, both 84-pin PLCC for 10 MHz. The panel runs at 9.83 MHz. What the extra "R" means was not found. The type can be written only once.
- **Dealers:** the second type was listed in December 2026 by [LCSC](https://www.lcsc.com/product-detail/C3232907.html), at about 12 US dollars, and by [DigiKey](https://www.digikey.com/en/products/detail/rochester-electronics-llc/HD6473308RCP10V/12600050). *[search excerpts, stock not checked]*
- **Programmer:** [Elnec](https://www.elnec.com/en/device/Hitachi/HD6473308CP%20[PLCC84]/) lists the chip as supported, for example by its BeeProg4 with adapter 70-0248.
- **Do not buy the wrong adapter.** An offered HS338ESG01H is for the type with a window. The PLCC type needs HS338ESC01H (table 13-3).

### The read lock

A [Hitachi application note](https://docs.rs-online.com/d773/0900766b80026151.pdf) of 1994 (APPS/011, PDF pages 21 to 23) describes a lock in the H8/300 chips. It names the H8/330 and the H8/338.

- Each 64 bytes of program memory have their own lock. **A locked piece reads as zeros.** Hitachi says that it does not test this function and does not guarantee it.
- On the H8/330 the lock is written instead of the program when pin P8.1 is low during programming. For normal programming P8.0 and P8.1 must both be high. On the H8/338 the same goes for P6.4 and P6.3. **Check this on a home-made adapter before writing.** A locked chip can still run, but it cannot be verified.
- **None of our dumps from these chips shows the lock.** The files of the panel, EVAC, HT, LV, EOS and ACU have no aligned 64-byte piece of zeros in program memory. *[C]* This includes the bad read of EVAC V2.07, so the lock is not the reason for its missing half.
- In 2024 [somebody else](http://www.mcumall.com/forum/topic.asp?TOPIC_ID=14217) read only zeros from an HD6473308 and came to suspect this lock.

### Serial timing

Three more sources were checked:

- [H8/3042 manual](http://www.bitsavers.org/components/hitachi/h8/H8_3040_3041_3042_Hardware_Manual.pdf), a younger chip of the family: a sender that is already busy looks for the next byte at the stop bit. Our emulator does the same. It gives no time for an idle sender.
- [H8/330 application notes](https://pdf.datasheet.technology/b24a3d65/hitachi.co.jp/H8/330.pdf), Hitachi: the serial example (APS330-5011) writes the byte, starts it and then waits for the flag. It gives no time either. The program listings are blank in this copy.
- [MAME source](https://github.com/mamedev/mame/blob/master/src/devices/cpu/h8/h8_sci.cpp), an emulator: its author notes that the start is "likely" at the next tick of the serial clock. This is a guess. With it, half of all key presses would come out wrong in our emulator. A panel like that would hardly have been sold, so it is probably not true for this chip. *[E: `timing`; I]*

[Open question 3](../Boards/HJ-operation-panel/OKB-V1.02/3-troubleshooting.md#open-questions) therefore stays open.

## Knob encoders

The drawing calls all four "RE20F" and shows four pins in the order +5V, B, A, 0V.

| Source | What it says | Agrees with the drawing? |
|---|---|---|
| [RE20F data sheet](https://www.nidec-components.com/j/catalog/rotary-encoder/re20f.pdf), Nidec (formerly Copal) | Optical, 100 steps per turn, five wires, 2 mm shaft, meant as a sensor. Its outputs can only pull **up** and give a weak wave that needs a comparator | **No.** The board has pull-up resistors and no comparator |
| [REC/RES data sheet](https://static.chipdip.ru/lib/130/DOC027130852.pdf), Nidec, 2017 | Optical, made for knobs, 6 mm shaft. RES20 has a four-pin plug in the order V, B, A, 0. Types RES20B and RES20D pull **down** and have their own pull-up resistor of 1 kΩ or 4.7 kΩ | **Pin order: RES20. Output: RES20B or RES20D** |
| [Nidec encoder list](https://www.nidec-components.com/e/product/list/013/) | An older RE20 ended in June 2005, with RE20F as its successor. RE20F is still offered | |

All are data sheets or pages of the maker, for a part that may or may not be the one fitted.

**Conclusion.** No single type fits everything, so the fitted part is probably an older or special version from this family. *[I]* Read the label before ordering.

**Replacement, not tried.** RES20D-50-201-1 fits electrically: 5 V, clean square wave, no click. It draws at most 50 mA. The maker [still lists it](https://www.nidec-components.com/e/product/detail/00000088/), and several distributors carry it. It has wires instead of pins, and 50 steps per turn. If the original has 100, the knob would act half as fast. Compare the shaft, the thread (M9) and the steps per turn first.

**Fast turning.** These encoders are rated for up to 500 steps per second. With their own pull-up, our board's filter would mix up the directions only above roughly 1000 steps per second. *[C]* Knobs that run backwards when turned fast are therefore not expected, unless the encoder has no pull-up of its own.

## Joystick

The drawing says "RKJXB12D-A" or "RKJXB120-A", 10 kΩ. The letter and the zero look the same in this font.

- **Alps made a family RKJXB.** Octopart lists an [RKJXB121005P](https://octopart.com/part/alps/RKJXB121005P) from Alps, with no seller left. A Russian dealer, west-l.ru, describes it as a joystick with 2 × 10 kΩ. *[search excerpt]* This fits our drawing: two axes, 10 kΩ.
- Other dealers list RKJXB121005M and RKJXB1210 "10KBx2", so again two times 10 kΩ. [Two](https://www.precisionlogicinc.net/parts/rkjxb121005m) [of them](https://www.findcomponents.net/RKJXB121005M) say "in stock" and give a price only on request. Such pages often list parts that nobody has. Whether this type fits the hole is unknown.
- A sister type, RKJXC121009L, was sold in China for control keyboards: 2 × 10 kΩ, 0.015 W, returns to the centre. *[search excerpt]*
- [One parts dealer](https://www.sierraic.com/r/1711.html) lists the number RKJXB120, without any data. *[search excerpt]*
- The family is old: [Alps' own list of 2009](http://web.archive.org/web/20090617034835/http://www.alps.com:80/WebObjects/catalog.woa/E/HTML/MultiControl/Potentiometer/Potentiometer_list1.html) no longer has it. Size and mounting are therefore unknown. **Measure the old joystick before looking for a replacement.**
- The simplest replacement is probably the joystick of a used panel. *[I]*
- Alps' later [RKJXV series](https://tech.alpsalpine.com/e/products/detail/RKJXV122400R/) is also 10 kΩ, two axes, with spring return and at most 5 V. **It is a small thumb stick for a circuit board and will not fit the hole.** It could serve electrically.

Any two-axis joystick with two 10 kΩ potentiometers and spring return can work electrically. It must rest between 2.0 and 3.0 V and reach below 1.0 V and above 4.0 V. See [the joystick zones](../Boards/HJ-operation-panel/OKB-V1.02/2-operation.md#joystick).

## Programs and adapters by others

None was found for this panel: no published protocol, no emulator and no replacement. The search covered GitHub, Hackaday, EEVblog and all [search engines that could be used](README.md#search-engines-and-archives). One dealer replaces the whole console with [its own](https://www.semtechsolutions.com/product/win11-jeol-jsm-5600lv-refurbished-sem/).

## Downloaded files

In `Research/downloads/operation-panel/`, not published. Main files:

| File | Source | SHA-256 |
|---|---|---|
| `h8-330-bitsavers-1990.pdf` | H8/330 manual, 1990 | `20672c0ade5c6141972c0d863617d52e8589d021c6ef4b33d83993b9a76ec58d` |
| `h8-330-farnell.pdf` | H8/330 manual, later edition | `edf862555305eaf05a26a989df6d6ad2698085d3f60658ac74d6ae8613ee3c84` |
| `h8-330-application-notes.pdf` | H8/330 application notes | `98d21ee08268879e0d46a208b02c203b28c9cbfeebc153639ec4ae17efbad748` |
| `h8-application-notes-1996.pdf` | Hitachi application notes, collection | `dee2e7805546da0e43192874a6e1c2f2ff724d9e0203b1dd191142c199d5770c` |
| `h8-3042.pdf` | H8/3042 manual | `fc6d1f73c7cc3f475599ae549c285bacc639f90d4c82e8f21e1e7d0f552be5c5` |
| `mame-h8_sci.cpp` | MAME source | `5c36e2ff28542f1bc47ce8281639989a619154cbd440599510a73e655bd6a126` |
| `re20f-nidec-j.pdf` | RE20F data sheet | `f889050d8343732a92bd3fdf64087784cf27c73948236fed3f93843f4e115589` |
| `recres-chipdip.pdf` | REC/RES data sheet | `d8e768395fec6655ad4ba1ca5e0f4f17b7b406f9dd904d185a5b05de333d73fc` |
| `uow-6490.pdf` | JSM-6490 brochure | `e3978dae5424b817c724227f1034473e3e7833dfc605dd9b80dece6b0e403433` |
| `uw-6010.pdf` | JSM-6010 instructions | `e33c28d08cf98af38c38145aae16a70f6965df78c7e6a9dce58dbac52c46a679` |
| `olin-6060.pdf` | JSM-6060LV instructions | `2e61b8efd33d0f886eba4ab7e7c8b1f6ef071597fba20e454a4aeac24e850034` |
| `jsm-6360-manual-ufmg.pdf` | JSM-6360 manual, scanned | `910f837a89a5c47932fc8d6a31f98753bedbddf30a69e8db0bba3764c4751186` |
| `mp65150-auction.jpg` | Auction photo | `87782d327b4e1c8de77dcc02f4ede335df9b7568dc44b3076e0893c1ecf298ca` |
| `jsm-6380-procedure.pdf` | JSM-6380LV procedure | `627aa579a7fec4b0cbe619a42c948ae34ba90c5ffc116217bf0880fa1b96a194` |
| `recessim-6060.html` | RECESSIM page | `b72c3ce33b417920d809efd4be42a8dae97e4b301149df76d7bc153d2c403370` |
