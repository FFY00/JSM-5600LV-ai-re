# Motor stage and its controller

What the web says about the Deben stage controller, boards EF and EH, firmware JV4.01. Searched on 2026-12-23, and again on 2026-12-24 with other search engines. Rules and columns as in the [README](README.md). Our own pages: [STAGE-JV4.01](../Boards/EF-motor-stage/STAGE-JV4.01/README.md).

**Nobody seems to have published anything about JV4.01 itself.** But Deben sold a sister product, the **Sprite**, and its manual and brochure explain much of our board.

**Results that change something here:**

| Finding | Effect |
|---|---|
| **Two spare EF boards are for sale, both with JV4.01** | [One lacks half of its power transistors](#two-ef-boards-for-sale). The photos show the motor drives, which are hidden on Filipe's board |
| **⚠ Drivers for "Deben" stages must not be used on this controller** | The letters are the same, their meaning is not. [Some leave a motor running](#drivers-for-the-sprite-are-dangerous-here) |
| Deben gives 2.5 mm/s as the largest Sprite speed, and speed code 255 for it | Supports our [calculated speeds](../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#expected-speeds). The unit mm/s was only inferred before |
| Sprite drives are stepper motors with a 2000-count encoder and limits inside the drive unit | Fits [our counts and fuses](#motors-encoders-and-limits) |
| **The new W65C51N cannot replace IC6** | [Its "ready" bit does not work](#serial-chip-ic6), the answers would be garbled |
| IC5 saves itself with energy from a 100 µF capacitor beside it | An old capacitor can cause ["position is zero"](../Boards/EF-motor-stage/STAGE-JV4.01/3-troubleshooting.md#position-is-zero-in-all-axes-after-every-power-on) |
| The motor stage of a JSM-6060 worked with a straight cable | [Same as our wiring drawing](#a-jsm-6060-stage-brought-back-to-life) |

**Still open:** the processor clock, the contents of the chips B032, B300, B3001 and B3002, and whether the switches cut the drive directly. The web has nothing on them.

## Two EF boards for sale

Found with Google on 2026-12-24, by the board number. eBay listings disappear, so what the photos show is written down in our [hardware page](../Boards/EF-motor-stage/STAGE-JV4.01/1-hardware.md#the-motor-drives-of-ef).

| | [Listing in Singapore](https://www.ebay.com/itm/318607771829) | [Listing in Texas](https://www.ebay.com/itm/157988805025) |
|---|---|---|
| Board | PP02146-2, modification C of 1999 | PP02146-2, modification D of 2004 |
| Program label | **JSPRITE JV4.01** | **JV4.01** |
| Price asked | 749 US$ or offer | 2500 US$ or offer, not shipped to every country |
| Sold as | Used, no word about a test | Used, no word about a test |
| Reliability | Photos first-hand | Photos first-hand |

- **⚠ The board in Singapore is not complete.** Its back shows only the five power transistors of the Y motor. At the X motor there are only solder points. It would need five transistors, whose type cannot be read. As a source of chips it is still useful: B300, B3001, B3002, B032, HCTL-2000, JV4.01. The Texas photos do not show the back: ask for one.
- **"JSPRITE" is Deben's own name** for this program: a Sprite for JEOL. That settles the guess below. Its serial commands still differ from the Sprite's.
- Both are EF only, without EH. So with Filipe's EH they would serve three axes, without it two.
- In Singapore IC5 is a **Simtek STK12C68-W45**, so that type works in this board too.
- Other Deben parts on eBay are for the Sprite and **do not fit in place of our board:** [two](https://www.ebay.com/itm/306430394650) [older keypads](https://www.ebay.com/itm/303719216076), one marked JV2.09, a [keypad JV3.14](https://www.ebay.com/itm/157722620159) from a transmission microscope, and a [drive box for the JEM-1011](https://www.ebay.com/itm/336189457665).
- They show how the two products differ: the Sprite's version label is on the **keypad**, so its program probably sits there. JV4.01 sits on the board and needs no keypad. *[I]*
- The drive box has 15-pin plugs for X and Y, like JEOL's cables, and a printed warning that holds for our board too: **power off before pulling or plugging a motor connector.**

## Deben Sprite manual, "JV3.01"

| Item | |
|---|---|
| Link | [Internet Archive copy](https://web.archive.org/web/20240224095352/https://deben.co.uk/wp-content/uploads/2019/05/3005-0007-Sprite-HR2_3_4_5-Stagecontroller-Joystick-MIMEO.pdf). The original is gone |
| Who and when | Deben UK, document 3005-0007, on their site from 2019 |
| Reliability | Maker's document |
| Fits this machine? | **A sister product.** Same maker, same "JV" version names. Not our board |

| What it says | Compared with JV4.01 |
|---|---|
| 9600 baud, 8N1, adjustable | Ours: 19200 |
| Speed ranges up to 2.5 mm/s, 100 µm/s and 2.5 µm/s. Speed code 255 is the largest speed | Our fastest range: 0.01 mm/s for each step, so 2.55 at 255. The program stops at 200, 2 mm/s |
| Backlash value 0.5 mm as delivered | The same |
| Software limits, auto-centre, exchange position, stage lock, choice of microscope | In JV4.01 as [unused code and texts](../Boards/EF-motor-stage/STAGE-JV4.01/6-reference.md#texts-for-the-display). The "stage model number" is probably the leftover of the choice of microscope *[I]* |
| The motors hold their place with current when still. The handwheels then feel notched | Our drives also stay switched on |
| Turning a handwheel with the power off loses the position | The same |
| If a motor stalls, lower the largest speed | Ours: `F2` and `F7`, until the next power-off |
| Deben supplied a test program with source in C | Not found |

A later version, "JV3.14", appears in the title of a used controller on eBay. So JV3.x is the Sprite with its keypad, and JV4.01 the variant for JEOL without it. *[I, supported by the label "JSPRITE"](#two-ef-boards-for-sale)*

### Drivers for the Sprite are dangerous here

Lithography, X-ray and image programs come with drivers for "Deben" stages. [NPGS](https://www.jcnabity.com/micr_con.htm), for example, lists Deben Research. They were presumably written for the Sprite. *[I]* At the usual 9600 baud they send only garbage to our controller, and [random bytes can move the stage](../Boards/EF-motor-stage/STAGE-JV4.01/3-troubleshooting.md#the-stage-moved-although-nobody-asked-for-it). At 19200 baud this happens in the [emulator](../Boards/EF-motor-stage/STAGE-JV4.01/4-firmware.md#emulator), starting from X 5, Y 3, Z 20:

| Sprite command | Meant | What our controller does |
|---|---|---|
| `G` `1.234` CR `5.678` CR | X 1.234, Y 5.678 | Goes to X **0.234**, Y 5.678 |
| `G` `25.000` CR `25.000` CR | X 25, Y 25 | Nothing |
| `G` `31.000` CR `12.500` CR | X 31, Y 12.5 | Goes to Y 1.000 |
| **`R` `20.000` CR `20.000` CR** | Move by 20 mm in X and Y | **Z runs towards the lens and does not stop** |
| **`B` `23` CR** | Go to stored position 23 | **Y runs and does not stop** |
| `H` | Moving? Answer `Y` = still, `N` = moving | Answers `S` |

*[E: `sprite_driver`]* A driver must be written for JV4.01, see the [serial protocol](../Boards/EF-motor-stage/STAGE-JV4.01/5-serial-protocol.md).

Deben's [support page](https://web.archive.org/web/20150429181702/http://deben.co.uk:80/support/sprite-semtem-stagecontroller/) adds that the Sprite has three protocols, two of them only for Oxford/LINK systems. JV4.01 has one.

## Motors, encoders and limits

| Item | |
|---|---|
| Link | [Sprite brochure](https://web.archive.org/web/20040330055902/http://deben.co.uk:80/uploads/290720030842540_pdf.pdf), web pages of 1998 and 1999: [1](https://web.archive.org/web/19990218082923/http://www.deben.co.uk/deben/sprite01.htm), [2](https://web.archive.org/web/19981206001700/http://www.deben.co.uk/deben/sprite02.htm), [3](https://web.archive.org/web/19990218112439/http://www.deben.co.uk/deben/sprite03.htm), and the [high precision stage](https://web.archive.org/web/20041207064306/http://deben.co.uk:80/uploads/290720031223330_pdf.pdf) |
| Who and when | Deben Research, later Deben UK, 1998 to 2003 |
| Reliability | Maker's document |
| Fits this machine? | Sister product. That JEOL's stage has the same drive units is likely, not proven |

| What it says | What follows for our stage |
|---|---|
| Drive unit: handwheel, stepper motor, optical encoder, electronic limits, 90 × 56 mm | Four fused wires and a step clock had already suggested a stepper motor. **The limit switches may be inside the drive units,** not on the stage |
| Encoder with 2000 counts for each turn, 0.25 µm resolution | **Exactly our X and Y count, 0.00025 mm.** One turn is then 0.5 mm. For Z 0.2 mm, for R 45°, if the encoder is the same *[C, I]* |
| 50,000 small steps for each turn | Either a two-phase motor, 200 × 250, or a five-phase motor, 500 × 100. **The five power channels for each motor favour five phases** *[I]*. Both fit a step table in the chip B300. At 2.5 mm/s the step clock would be 250 kHz *[C]* |
| On some microscopes the speed follows the magnification | Our connector EF5 |
| Display texts and 24 keys | The same as the [unused display code](../Boards/EF-motor-stage/STAGE-JV4.01/6-reference.md#texts-for-the-display), some word for word |

Deben also sells a [15-pin vacuum feedthrough](https://web.archive.org/web/20080923230500/http://www.deben.co.uk:80/details.php?id=77) with pins 1 to 14 connected straight through. Our motor plugs have 15 pins. Whether JEOL used it is not known.

Deben's motorised aperture for the JSM-5400 and 5600 is another product, with DC motors.

### Where the drive units sit

| Source | What it shows | Reliability |
|---|---|---|
| [Photo of a JSM-5600 with Deben stage](https://jehrman42.github.io/dmf/deben.html), Mount Allison University, Canada, about 2010 | Two large ribbed knobs on the shafts at the stage door, labelled `X-AXIS` and `Y-AXIS`, a smaller unit for rotation between them, and a Sprite keypad. On the top of the door only a small Z knob | First-hand, **same model**, but with a Sprite |
| [Article on a JEOL 5600 for diffraction maps](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/) (EBSD), University of Montpellier, 2008, photo on page 9 | Black ribbed units for X and Y at the front. **On top of the door a thick vertical cylinder with a scale, a ribbed knob and a cable** | First-hand, same model |
| [Used JSM-5600LV](https://caeonline.com/buy/scanning-electron-microscopes/jeol-jsm-5600lv/293767930), CAE, photos of the stage door | Two ribbed units labelled `X-AXIS` and `Y-AXIS`. The seller says Z is moved by hand, and Z is **a slim metal shaft with engraved scale and a plain knob, without a cable** | Photos first-hand, same model |

**How to see whether Z has a motor:**

| On top of the stage door | Meaning |
|---|---|
| Slim metal shaft with a plain knob, no cable | Z by hand |
| Thick cylinder with a cable, as in Montpellier | Very probably a motor. The height sensor's cable is not at this place on the machine with hand-driven Z *[I]* |

**To be sure, follow the cable:** a 15-pin plug that leads to EH1 is a motor.

The article also gives practical facts:

- Travel: X 80 mm, Y 40 mm, Z 5 to 48 mm, tilt −10 to +90°, rotation 360°.
- The authors moved the electron detector to another port, so that the stage can tilt by 70°. A screw limits the tilt.
- With a tilted specimen and no Z motor, moving along one stage axis keeps the distance to the lens.

The Canadian group wrote [own programs for its Deben stage](https://jehrman42.github.io/dmf/gps.html): one keeps a detail in view while rotating, [another](https://jehrman42.github.io/dmf/bl.html) follows a line. Offered on request, made for the Sprite, so [not for our controller](#drivers-for-the-sprite-are-dangerous-here).

## A JSM-6060 stage brought back to life

| Item | |
|---|---|
| Link | [RECESSIM wiki, JEOL JSM-6060](https://wiki.recessim.com/view/JEOL_JSM-6060) |
| Who and when | The owner, September to October 2026 |
| What it says | The stage works with a **straight cable, female to female, not a null modem cable.** `Option.exe` switches it on and asks for the COM port. With the "5-axis" option neither panel nor screen moved the stage, because the PC then starts `MS5.EXE`. With `MS.EXE` under that name both worked |
| Reliability | First-hand |
| Fits this machine? | A relative. The cable fits [our drawing](../Boards/EF-motor-stage/STAGE-JV4.01/1-hardware.md#connectors-and-fuses). [Our software has only `MS.EXE`](software.md) |

## Which JSM-5600 had a motor stage?

| Source | What it says | Reliability |
|---|---|---|
| [Used JSM-5600](https://caeonline.com/buy/scanning-electron-microscopes/jeol-5600/9157311), CAE | "Deben stage control" on a 5600 upgraded to 5610 | Seller's text |
| [Used JSM-5600LV](https://caeonline.com/buy/scanning-electron-microscopes/jeol-jsm-5600lv/293767930), CAE | X and Y automatic, **Z by hand** | Seller's text |
| [Mount Allison University](https://jehrman42.github.io/dmf/5600.html), JSM-5600 | Deben Sprite: X, Y and rotation | First-hand |
| [University of Montpellier](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/), JEOL 5600 | X and Y motors, [Z very probably too](#where-the-drive-units-sit) | First-hand |
| Used JSM-6360LV, several sellers | Two-axis motor stage 61090(MS), 80 × 40 mm | Seller's text |

So stages with two motors existed too. Our EH board is set to Z, which means three. Motors are fitted to this machine (Filipe, 2026-12-23), which axes was not said. **Look for a third drive unit,** for Z.

## Spare chips

### Serial chip IC6

**G65SC51PI-2.** The new W65C51N is sold as its successor, but does not work here:

- Its [data sheet](https://westerndesigncenter.com/documentation/w65c51n.pdf) (WDC, 2024) says that the "transmitter empty" bit is always 1.
- Our program waits for exactly this bit before every byte. *[F: 3FC1]*
- With the bit always 1, the program writes a new byte every 80 µs, but one needs 521 µs at 19200 baud. *[E: `sprite_driver`, last line]* **The answers would be garbled.** The controller would still hear commands, and move.

Use an old type: G65SC51 or R65C51, with "2" for 2 MHz. In the R65C51 data sheet "2" means a bus of at most 2 MHz. So the processor bus of EF is probably not faster than 2 MHz. *[I]*

### Position memory IC5

**U632H64.** [Data sheet](https://www.digchip.com/data/543/543-00681-0-U632H64.pdf), ZMD, 2003:

- It saves itself at power-off with energy from a capacitor at pin 1: **100 µF ±20 %, 6 V or more.** Our board has 100 µF, 16 V, between IC4 and IC5.
- Saving takes at most 10 ms. It can be done 100,000 times.
- The contents are guaranteed for **10 years.**
- The last four digits on the chip are year and week.

No longer made. The Simtek STK12C68 sits in the same place on [another EF board](#two-ef-boards-for-sale).

- **Check that capacitor before replacing the chip.**
- After more than ten years without power, the contents may be gone. Send `T` and do an origin search.

### Encoder counters HCTL-2000

12 bits, 16 pins, no longer made. The [**HCTL-2001-A00**](https://pdf2.datasheet.su/avago%20technologies/hctl-2001-a00.pdf) (Broadcom, before Avago) has the same 12 bits and pins and is described as its direct replacement. The HCTL-2022 is not compatible.

### Voltage to frequency AD654

[Data sheet](https://www.analog.com/AD654), Analog Devices: 0 to 500 kHz, set by one capacitor. That covers the 250 kHz calculated above. Still listed, but not for new designs.

## Replacement controllers

| What | Use |
|---|---|
| [point electronic stage controller](https://www.pointelectronic.de/en/parts/smart-controllers/stage-controller/) | For SEM stages with up to 6 motors, also steppers, USB, hardware limits, touch alarm. Commercial. Fit to this stage not stated |
| [SEMView8000](https://www.semtechsolutions.com/product/win11-jeol-jsm-5600lv-refurbished-sem/), SEMTech Solutions | Replaces the electronics of a JSM-5600LV. Nothing said about the stage motors |
| Open designs | None for a JEOL or Deben stage. Our own [example program](../Boards/EF-motor-stage/STAGE-JV4.01/5-serial-protocol.md#the-example-program) talks to the original boards |

## Downloads

In `downloads/motor-stage/`, not in the repository:

| File | What | SHA-256 |
|---|---|---|
| `sprite-hr.pdf` | Sprite manual | `c3350c7a0638e7d0bce63ebcda67e3def692bbb38545ca26684b882b561b6fa4` |
| `up_290720030842540_pdf.pdf` | Sprite brochure | `9308b2006b79d0be952557211a2a3e3e0a78de8b8dd090d8ee85a0f4b43f4a61` |
| `up_290720031223330_pdf.pdf` | High precision stage | `fa33930d649dd8b37ae299da190193a58ced72ecaa58cc874c254966f00309a5` |
| `up_010320052254280.pdf` | Motorised aperture for JEOL | `0e0a3b75d8ac5eeb9646536873f589bb737eea7f261cef57ebe689de8634f4bb` |
| `w65n.pdf` | W65C51N data sheet | `248096fb285a9050d356bf20aab22c2ba1d7132bac66a0cd14a40c925220e3a8` |
| `r65.pdf` | R65C51 data sheet | `d9f1a89bd9d4872a72f99ad0b31d13cb9cf1a343e1809f222dbad99462594d0e` |
| `h2001.pdf` | HCTL-2001-A00 data sheet | `6d9acd49e4e5cb903308f75c2bf29246d070a5d733eb9cbdd8b8f43b75aac9b7` |
| `u632a.pdf` | U632H64 data sheet | `44c5dbc7bfcb7564a555c24c78de1a6b4fae6faa5792b48e80120e158ad3206d` |
| `clara/ebsd2008.pdf` | Montpellier article | `4065de446ba60d92cfd0d5f22ff0ec2c5bf4bd9b82b66af0090236c942dc939c` |
| `mta/gh/deben.jpg` | Drive units and keypad, Mount Allison | `87b2b3edee813968b4ac8eeab2eec4d218f001eaf4781d4fd039423a3741cdf5` |
| `cae/c58.webp` | Stage door with hand-driven Z, CAE | `067832a916e13e41cc53eeded5657a33140c5b3c59ccb8a23476ade54f84081d` |
| `ebay-ef/a*.jpg`, `b*.jpg` | Photos of the boards in Singapore (a) and Texas (b), six each | |

Searched in English, German, French, Russian, Japanese and Chinese. **Second search, 2026-12-24,** with DuckDuckGo, Bing, Google, Qwant, Baidu, Naver, Arquivo.pt, Marginalia, GitHub, OpenAlex, Europe PMC and the Internet Archive. Many finds came from one engine only: the boards for sale from Google, the Canadian page from DuckDuckGo. Image search and eBay's own search helped too. The last two rounds, also in German, Japanese and Chinese, gave no new source. About the program, the serial commands and the unread chips there was again nothing. [clara.nz](https://clara.nz/docs/hardware/Jeol/) has firmware of a JSM-5600LV, but none for the stage. What was not found is in [the list](not-found.md).
