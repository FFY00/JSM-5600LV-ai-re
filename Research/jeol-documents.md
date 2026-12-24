# JEOL's own documents on the web

What JEOL published about the JSM-5600 and its relatives, and what can be read freely. Read on 2026-12-23 and 24.

**Short answer**

- **No service, installation or parts manual of the JSM-5600 is openly available.** Our two instruction manuals and the drawings remain the best sources.
- **JEOL's brochure of the JSM-5600LV (November 1997) is in the Internet Archive,** and so are its product pages from Japan, the USA and Europe. They agree with our manual almost everywhere. [The differences](#jeols-brochure-and-pages-against-our-manual)
- The Kumamoto University manual for a JSM-5600 agrees with our two manuals and adds small practical points.
- **JEOL's complete instruction manual of a later relative, the JSM-6510, is open.** It has fault tables, service intervals and load currents. [What helps us](#jeols-manual-of-the-jsm-6510)
- A newer JEOL brochure asks for the same mains, water and earth as ours.

## JSM-5600 and 5610

| Document | Who and when | What it says | Reliability, fit |
|---|---|---|---|
| [Brochure "JSM-5000LV Series"](http://web.archive.org/web/19980628223145/http://www.jeol.co.jp:80/Products/97SM/jsm-5600lv.pdf), 4 pages, in Japanese | JEOL, made 1997-11-11, archived 1998-06-28 | Compares JSM-5800LV, **5600LV,** 5410LV, 5310LV and 5200LV. [Details below](#jeols-brochure-and-pages-against-our-manual) | **JEOL document for this very model** |
| Product pages of JEOL USA: [5600LV, October 1997](http://web.archive.org/web/19971018231246/http://www.jeol.com:80/sem/5600lv.html), [5600, January 2001](http://web.archive.org/web/20010128164300/http://www.jeol.com:80/sem/5600.html), [5600LV, March 2001](http://web.archive.org/web/20010305111416/http://www.jeol.com:80/sem/jsm_5600lv.html) | JEOL USA | Main data only | JEOL documents |
| JEOL Europe: [5600](http://web.archive.org/web/20010513065526/http://www.jeoleuro.com:80/instr/sem/consem.htm) and [5600LV](http://web.archive.org/web/20010513211958/http://www.jeoleuro.com:80/instr/sem/lwsem.htm) | JEOL Europe, 1999-12-30 | Main data. Beam alignment is electronic on the 5600 and mechanical on the 5500. The motor stage is an option | JEOL documents |
| [Product page JSM-5610/5610LV](http://web.archive.org/web/20020110054850/http://www.jeol.co.jp:80/hi-performance/sem/jsm5600.html), in Japanese | JEOL, archived 2002-01-10, unchanged until October 2002, gone by August 2003 | 3.0 nm, 4.5 nm in low vacuum. 0.5 to 30 kV in 53 steps. ×18 to ×300,000. Stage X 80, Y 40, Z 5 to 48 mm, tilt −10 to 90°. Windows 2000, network | JEOL document. Successor. The kV steps, magnification and stage [are ours](../Documents/manuals.md#speed-and-limits) |
| [User manual JSM-5600](https://www.msre.kumamoto-u.ac.jp/wp/wp-content/uploads/2021/08/sem_jsm5600.pdf), in Japanese | Kumamoto University, 2005-08-01 | [Compared below](#the-kumamoto-manual-against-ours) | First-hand. **Same model without low vacuum** |
| [Operating manual](https://www2.kanazawa-it.ac.jp/eco/jsm5610.pdf) and [filament change](https://www2.kanazawa-it.ac.jp/eco/filament.pdf) of a JSM-5610, 5 and 7 scanned pages with photos, in Japanese | Laboratory at Kanazawa Institute of Technology, 2012, scanned in 2024 | [Details below](#the-kanazawa-manual-jsm-5610) | First-hand. Successor, nearly the same machine and program |
| Japanese product page of 2001, and Analytical News 41 to 67 | JEOL | [Details on the parts page](parts-and-drawings.md). In March 2001 JEOL gave the **5600LV 4.5 nm** in low vacuum. No article about the 5600 in any issue | JEOL document |
| [Filament change tool](https://www.jeol.co.jp/products/supplies/32_filament_exchangetool.html), part 781186714, and [cap remover](https://www.jeol.co.jp/products/supplies/35_wehnelt_tool.html), part 783119682 | JEOL, read 2026 | Both name the 5600. **Cap and filament are the same from the T series and 5000 series up to the IT500** | JEOL document. So filaments for new small JEOL SEMs should fit *[I]* |
| [Operating procedures](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/Procedures-For-Operation-Of-The-Jeol-5600LV-SEM-guide-UNKNOWN-2001-10.pdf) for a **JSM-5600LV**, author unknown, October 2001 | A laboratory that leaves it on all the time | Program ready after 1 to 1½ minutes. Venting takes about 30 s. Hold the door shut while pressing EVAC. Z at 20 mm or more before opening. HT off before moving the backscatter detector, which needs at least 8 mm. [Low vacuum part](low-vacuum.md) | First-hand. **This very model** |
| [Changes to a JEOL 5600 for EBSD](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/), Montpellier, 2008 | University | Ports and sizes of the chamber. [Details](accessories-and-detectors.md) | First-hand. Same chamber |
| "Circuit Diagrams" for the 5500, 5510, 5600 and 5610 | JEOL, printed book | Only [a photo in an advert](parts-and-drawings.md#photos-in-sale-listings) | It exists. No scan found |

### JEOL's brochure and pages against our manual

| Point | JEOL's papers | [Our manual](../Documents/manuals.md#speed-and-limits) | Result |
|---|---|---|---|
| Resolution | 3.5 nm | 3.5 nm | Agree |
| Resolution in low vacuum | 5.5 nm in October 1997, **5.0 nm** from November 1997, 4.5 nm in Japan in 2001 | 5.0 nm | JEOL changed the figure over the years |
| Working distance for these values | 8 mm high vacuum, 5 mm low vacuum | 6 mm and 8 mm | Differ, no effect on repair |
| Low vacuum | About 6 to 270 Pa in the brochure, 1 to 270 Pa at JEOL Europe | 10 to 270 Pa, and a fixed 1 Pa | Different ways to count |
| Voltage | 0.1 kV steps to 3 kV, then 1 kV | Same, 53 steps | Agree. One European page says 0.3 kV for the 5600. The others say 0.5 |
| Working distance range | 5 to 48 mm | [Stage limits](../Documents/manuals.md) | Agree |
| Power | 100 V ± 10 %, 3 kVA, at most 3 % drop | Same | Agree |
| Weight | About **513 kg** | 536 kg | The brochure may leave out some part *[I]* |
| Room | 20 ± 5 °C, 60 %, 0.3 µT, 2 µm, 2.5 × 2.5 × 1.8 m | Same | Agree |
| Foreline trap | Standard, **with heater and timer** | [Bake it every 72 hours](../Documents/manuals.md) | Agree |

**What the brochure adds about the design of the low vacuum:**

- The small opening that separates the pressures and the aperture of the objective lens are **two different parts**. In the JSM-5200LV they are one part. So a dirty orifice does not change the aperture.
- The low vacuum works below 10 kV too.
- The pressure sets itself. Only the 5200LV is set by hand.
- One backscatter detector gives three kinds of picture. The patent was "applied for".

### The Kumamoto manual against ours

| Point | Kumamoto | [Our manuals](../Documents/manuals.md) | Result |
|---|---|---|---|
| Start | Key from OFF to START, let go, it returns to ON | Same | Agree |
| When to start the PC | After about 30 s, when the "input communication error" on the display has gone | After about 10 s | Wait the 30 s. It costs nothing |
| Warm-up | Wait, Pre Evac, Evac, Ready: about 20 minutes | About 20 minutes | Agree |
| Pump-down after a sample change | No time given. Hold the door shut by hand at first | 1 min 40 s to 2.5 min | Useful for a door that [does not seal at once](owners-and-repairs.md#it-never-becomes-ready) |
| Stage before opening or stopping | Z 20 mm, tilt 0, X and Y at the origin | [Stage limits](../Documents/manuals.md) | Good habit, protects the lens |
| Stopping | HT off. If the state is Wait, Pre Evac or Evac, **wait for Ready first**. Close program, Windows, then key OFF. Wait for the beeps | Same order | The waiting is new |
| Usual settings | 15 kV, spot size 20, aperture 2, working distance about 20 mm | | An example for normal work |
| High voltage, filament heating | Nothing beyond "HT on" | [Detailed](../Documents/manuals.md) | Ours is better |
| Water failure | **Nothing** | [Contradicts itself](cooling-water.md) | Not settled here |
| Mains | Breaker always on, one phase 100 V | 100 V | Agree |
| MO disk | Saving straight to it can crash the PC. Save on the hard disk, then copy | | New |

### The Kanazawa manual, JSM-5610

What it adds to our manuals:

- **The PC does not start unless the microscope is on.**
- Water first, then the wall switch, then the key. Ready after about 20 minutes. **After switching off, let the water run for about 20 minutes.**
- Motor stage: sometimes X and Y do not move at first, and begin to move after some time. Until then they turn the knobs by hand. A [JSM-6360 did the same](owners-and-repairs.md#stuck-x-motor-on-a-jsm-6360).
- **Filament change:** wait 30 to 60 minutes after it burns out. Wipe the O-ring of the gun with ethanol, **never with acetone.** The metal cap may be cleaned with acetone or methanol. The cap fits in one position only.
- **Heating:** there are two bright points. Stop a little before the second. At the yellow bar it is too much. This agrees with [our manual](../Documents/manuals.md).
- **Alignment:** tilt X, Y, X at spot size 30. Then shift X, Y, X at spot size 90. Then tilt again at 30.
- The automatic alignment works, but the picture is poorer than after doing it by hand. *[their experience]*
- A screen picture shows a load current of **48 µA** with the heating set.

## Relatives, same family

| Document | What it says | Use for us |
|---|---|---|
| [JSM-5800LV](http://web.archive.org/web/19970503/http://www.jeol.com/low/sem/5800lv.html), JEOL USA, 1997 | 3.5 nm, 5.5 nm in low vacuum, 0.3 to 30 kV, 136 steps of magnification, three aperture positions | The machine before ours. The 136 steps are the same |
| [Parts list JSM-5800](http://web.archive.org/web/19990830/http://www.jeol.com/parts/5800_parts.html), JEOL USA, 1999 | Sample holders only: 613756 base, 613781 dovetail adaptor, 613755 vise, 613779 holder with two heights, 613769 for 26 Cambridge stubs, 613780 thin sections | **Probably wrong for the 5600.** See the next row |
| [Sample holder menu](http://web.archive.org/web/20030408061742/http://www.jeol.com:80/parts/catalogue_new.html), JEOL USA, 2003 | Which microscopes share one list of holders. **The 5600 is in one group with the 5200 to 5510, 5610, 6360 and T220 to T330A.** The 5800, 5900, 6400 and 840 are in the other | **Buy holders sold for the first group** *[I]* |
| [Parts list 5000 series](http://web.archive.org/web/19990830213657/http://www.jeol.com:80/parts/5000_series.html), JEOL USA, 1999 | Holders 613155 for 10 mm, 780106946 for 32 mm, 780106954 for 51 mm. Stubs: 600154289 and 600154297 brass 10 mm, 780101278 and 780101286 aluminium 32 mm | Lists the 5200 to 5410 only, because it is older. By the row above they should fit the 5600 *[I]*. Compare with the fitted holder before buying |
| [JSM-5510](http://web.archive.org/web/20031227/http://www.jeol.co.jp/english/products/product/jsm-5510/index.htm) and [5510LV](http://web.archive.org/web/20031227014217/http://www.jeol.co.jp:80/english/products/product/jsm-lv-series/jsm-5510lv/index.htm), JEOL, 2003 | 3.5 nm, 4.5 nm in low vacuum. Gun aligned by hand. 1 diffusion pump, 1 or 2 rotary pumps. Low vacuum 1 to 270 Pa | The small sister. **2 rotary pumps for LV** is our arrangement too |
| [JSM-5910/5910LV](http://web.archive.org/web/20020110055232/http://www.jeol.co.jp:80/hi-performance/sem/jsm5900.html), JEOL, 2002, in Japanese | 3.0 nm, 0.3 to 30 kV in 55 steps, samples to 203 mm, stage 125 × 100 mm | The large sister |
| [Press release JSM-6360 and 6460](http://web.archive.org/web/2002/http://www.jeol.co.jp/english/newsroom/jsm-6460_6360releasee2.pdf), JEOL, 2002-04-05 | New chamber with 8 ports instead of 5, lowest magnification ×5 instead of ×18, 3.0 nm | From here on the chamber differs. Be careful with parts of a 6360 |
| [**Instruction manual JSM-6360/6360LV**](https://www.microscopia.ufmg.br/wp-content/uploads/JEOL-60-series.pdf), JEOL, 2003, 156 scanned pages | **Which part of the machine a message switches off:** COOLING WATER FAILURE and RP STOPPED cut the supply of the vacuum system only. DP TEMPERATURE LOW becomes DP HEATER FAULT after about 15 minutes. Same service intervals as the [6510](#jeols-manual-of-the-jsm-6510), and a new foreline trap cartridge every 2 to 3 years. After a burnt pump heater let the water run 30 minutes before touching the pump | The closest complete JEOL manual to ours. [Cooling water](cooling-water.md), [automatic functions](automatic-functions.md) |
| [Brochure JSM-6490](https://documents.uow.edu.au/content/groups/public/@web/@aiim/documents/doc/uow154696.pdf), JEOL | 100 V, 3.0 kVA. Water 2 l/min, 0.05 to 0.2 MPa, 20 ± 5 °C. Earth 100 Ω or less. Stray field 0.3 µT. Vacuum diagram | **The same values as [our manual](../Documents/manuals.md#speed-and-limits)** |
| [Brochure JSM-6390 series](https://microwiki.org/media/jeol/jsm-6390/jsm-6390em.pdf), JEOL, 2005, 20 pages. The site asks for a robot check | Same mains, water, earth and stray field as the JSM-6490. Uses only about 1.4 kVA while running. **The diffusion pump needs about 25 minutes of heating.** Vacuum diagrams with diffusion pump and with turbo pump | [Below](#jeols-brochure-of-the-jsm-6390). Gun part: [high voltage](high-voltage.md) |
| [Manual JSM-T220A/T330A](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:jsm-t220a-t330a-scanning-microscope-maintenance-instructions_ocr.pdf), JEOL, 90 pages | Upkeep, faults, how to change the diffusion pump heater (6.9), fuse 8 A for the diffusion pump | Older, but **the only JEOL maintenance manual found openly.** The 8 A agree with [our drawing for F2](../Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit) |
| [User manual JSM-7100F](https://infrabooking.aalto.fi/kokvar/tilakuvat/aaltoinfra/190704111718_sem_user_manual.pdf), Aalto University | What to do after a water failure | [Cooling water](cooling-water.md) |
| [Shutdown advice for microscopes](https://www.jeol.co.jp/service_support/m_services/m-svc_stop/m-svcstop_sem.html), JEOL, in Japanese | [Below](#jeols-advice-for-stopping-in-an-emergency) | General, no model named |

### JEOL's manual of the JSM-6510

[Instruction manual](https://clara.nz/docs/hardware/Jeol/JSM-6510LV/JSM-65102E_instruction_manual.pdf), JEOL, January 2009, 297 pages. The same family ten years later: tungsten gun, one diffusion pump, two rotary pumps, same water and mains. **Use it as advice, not as data for our machine.** Its part on low vacuum is on [another page](low-vacuum.md#jeols-manual-of-the-jsm-6510lv).

| Subject | What it says | For us |
|---|---|---|
| Fault tables, 4-143 to 4-147 | EVAC and VENT blink together when a rotary pump does not start or stops. Cause: its thermal protector or its fuse | Same meaning of the lamps |
| Rotary pump | A reset button on the pump. Room at 15 to 25 °C. **Do not touch a pump that has stopped: hot** | [We have that button too](../Documents/manuals.md) |
| Messages, 4-152 | DP TEMPERATURE LOW: wait. **After about 15 minutes** without heat it becomes DP HEATER FAULT | Ours waits [30 minutes](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md) |
| Stage | Initialise it when the display and the real position differ. Normal limit Z 8 mm, 5 mm only for high resolution | Same limits as a good habit |
| Service, 5-1, same in the 6360 | **Rotary pump oil every year. Diffusion pump oil every 3 to 5 years.** Anode and liner tube every 1 to 2 years. Aperture and orifice when the astigmatism grows | No reason for other intervals here *[I]* |

**Load current it asks for,** page 4-130. Our manual gives [its own values](../Documents/manuals.md), and **those count.** The 6510 has another bias control.

| kV | 15 to 30 | 10 | 5 | 3 | 2.5 | 2 | 1.5 | 1 |
|---|---|---|---|---|---|---|---|---|
| µA, about | 85 | 90 | 140 | 120 | 110 | 100 | 80 | 70 |

### JEOL's brochure of the JSM-6390

A sales brochure, not a manual. Pages 14, 18 and 19 say something about our vacuum system. The JSM-6390 is a later relative, so this is a comparison and not data for our machine.

| Subject | JSM-6390 | JSM-5600LV |
|---|---|---|
| Heating of the diffusion pump | About 25 minutes until fully ready | Our firmware waits [15 minutes](../Boards/FH-vacuum/EVAC-V2.01/2-pump-down.md). So a pump that is still weak just after the warm-up may simply need ten minutes more *[I]* |
| Valves | V1, V2, V4, V6, V8, VV1 to VV3, VV5, VV6 in the diagram | Same names, and the same places as [in ours](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md) |
| Second rotary pump | One more valve, **VV7**, between the pump and the trap | We have no VV7 |
| Low vacuum | 1 to 270 Pa with one orifice | Compare the [low vacuum page](low-vacuum.md) |
| **Turbo pump instead of the diffusion pump** | JEOL's own option, air cooled. JEOL says that the rest of the vacuum system stays the same. The diagram shows it in the same place, between V4 and V1 | Shows that such a change is possible in this family. **It does not show how our EVAC board would accept it:** ours expects the [thermostat of a hot pump](../Boards/FH-vacuum/EVAC-V2.01/2-pump-down.md) *[I]* |

### JEOL's advice for stopping in an emergency

From JEOL's Japanese page for field emission microscopes, with one line for machines with a diffusion pump:

- In an emergency: breaker off, then close the water.
- Before an announced power cut: start at least an hour earlier. HT off, operation off, vacuum off. **With a diffusion pump wait 10 minutes before closing the water.** Then the main breaker off.
- The microscope does not start by itself when the power returns.
- Make a backup of the PC.

Our manual says [15 minutes](../Documents/manuals.md#starting-and-stopping). Use the longer time. JEOL's cooling unit KNO-1400G does this by itself: it runs on for about 10 minutes, says JEOL's page on it.

## JEOL drawings and option manuals in the Internet Archive

Found with the archive's own search, which no web engine shows. All for the JSM-T300, T220A and T330A of 1986 and 1987, so for older electronics.

| Document | What it gives |
|---|---|
| [Circuit diagrams JSM-T330A/T220A](https://archive.org/details/jeol-t330a-t220a-scanning-microscope-circuit-diagrams), March 1987 | **The complete drawings of an older JEOL,** with power supplies and electron gun. Good to see how JEOL solved the same task before |
| [Backscatter detector T300-BEIS2](https://archive.org/details/jeol-beis2-backscattered-electron-detector_ocr), June 1986, with circuit | **Preamplifier 0.1 V per picoampere, then up to 40 times. 0 to 30 kHz.** Working distance 8 to 48 mm. Not measured for ours, but the only JEOL figures found |
| [Beam controller BCX](https://archive.org/details/jeol-bcx-beam-controller-for-xray-analysis_ocr), October 1986, with circuit | Beam position for X-ray analysis from outside |
| JSM-5200 drawings | [High voltage](high-voltage.md), [parts](parts-and-drawings.md) |

## More JEOL texts found in the second round

| Document | What helps us |
|---|---|
| [SEM Q&A](https://www.jeolusa.com/RESOURCES/Electron-Optics/Documents-Downloads/sem-qa), JEOL, about 44 pages, open | 30 questions on daily use. Gun: emission **50 to 100 µA,** more shortens the filament life. **Align the gun just below saturation, for the brightest picture, then go to the start of saturation.** Its drawing gives the detector states: SEI has 10 kV and the multiplier on, **REF has the 10 kV off and the multiplier on** |
| [Analytical News 41](https://www.jeol.co.jp/assets/pdf/solutions/download/solutions_news/ana-41.pdf), 2000, Japanese | JEOL's EDS system JED-2200 can be built into the JSM-5500, 5600 and 5900. JEOL sells a coil system against stray magnetic fields for microscopes |
| Analytical News 42 to 60, same address | Searched for the JSM-5000 series and for SEM service. Nothing more than [already listed](parts-and-drawings.md#jeols-own-pages-on-the-5600). Their service notes are about mass spectrometers |
| [Operating rules for a JSM-5600LV](https://wenku.baidu.com/view/639f609ca8114431b80dd81f.html), Chinese laboratory, 2015. The first two pages are open | Ready 15 to 20 minutes after START. Venting about 2 minutes, pumping about 2 minutes. **After READY wait 2 more minutes before HT.** Working distance never below 9 mm, 12 mm with the backscatter detector in |

## An open collection of files

[clara.nz](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/) has a folder for the JSM-5600LV and folders for about ten relatives. DuckDuckGo shows it first, the search tool of the first round never did. Read on 2026-12-24.

| Part | Result |
|---|---|
| Firmware EOS V1.34, EVAC V2.07, HT V1.21, LV V1.07 | **Byte for byte the same as our dumps.** So also its EVAC V2.07 [lacks one half](../Boards/FH-vacuum/EVAC-V2.07/5-missing-half.md) |
| Drawings, connection guide, instruction manual, software | Same names as ours. Nothing newer |
| Papers and guides about the 5600LV | Three, in the table [above](#jsm-5600-and-5610) and with the [owners](owners-and-repairs.md) |
| Guides for the 5800LV, 6060LV, 6360LV, 6380LV and 6390, by universities | Daily use only. The [JSM-6390 guide](https://clara.nz/docs/hardware/Jeol/) gives a load current of 30 to 60 µA |
| JSM-35, brochure | Too old to help |

## Listed, but not readable here

| Document | Why not |
|---|---|
| JSM-6060LV manual on Scribd and manualshive | Needs an account, or refuses automatic reading. The [short guide](https://www.manualslib.com/manual/37014/Jeol-Jsm-6060lv.html) of 12 pages is open, for daily use only |
| JSM-6390 user manual offered by an archive of design drawings | Only for sponsors |
| JSM-6360LV safety manual, `microscopy.tll.org.sg` | Server does not answer. **Retry** |
| JSM-6510LV instructions, Geneva. [JEOL's manual is open elsewhere](#jeols-manual-of-the-jsm-6510) | Link gives a web page instead of the PDF. Search text: water on, about 20 minutes to ready, water off 20 minutes after stopping |
| JSM-5800LV manual, Richmond Scientific | Same |

## How long JEOL supports these machines

A [Japanese dealer's notice](https://www.sankei-coltd.co.jp/topnews/information/10874/) of 2023-11-16 passes on JEOL's list. Support for the JSM-6380 and 6480 goes on only until the spare parts run out. They are newer than the 5600, which is not named. So do not count on parts from JEOL for a 5600. *[I]*

## Files read

In `Research/downloads/jeol-documents/`, not in the repository. The sources are the links above.

| File | Document | SHA-256 |
|---|---|---|
| `b.pdf` | Brochure JSM-5000LV series | `8d2b84f83cd6a134cddb8d494b8fa0c6201076c184e736d0c4a4d6d2e9380631` |
| `ku.pdf` | Kumamoto, JSM-5600 | `b47139a88734caa7b84247bf768cd1a54ed13a4fc6db74b18fd21ce65cf1b263` |
| `uow.pdf` | Brochure JSM-6490 | `e3978dae5424b817c724227f1034473e3e7833dfc605dd9b80dece6b0e403433` |
| `m7100.pdf` | Manual JSM-7100F | `e36518eac99a982332235a2d06007e7e0c421dfda058141b2ce8fc9f0eb7c210` |
| `t220.pdf` | Manual JSM-T220A/T330A | `773c82a2c01458b5abfeabcdd28f551f1ee5437bd5a8381121d1301fdfb10a0d` |
| `jsm5610.pdf` | Kanazawa, operating manual | `8c774a7faf533de1fb9edda0b0855542bb32396f73c79a953f904929c7a47ac1` |
| `filament.pdf` | Kanazawa, filament change | `7742edc697759f79d4e7e78b7d60a10ad5daf01e936ec46ecbca9f49c16383a8` |
| `sc.pdf` | [Paper on a JSM-35C](owners-and-repairs.md#other-reports-from-the-web) | `6f74dcf5924e4155b1c60255b227a0b77a30eaf024d73cae0cc6e153620535cd` |

From the open collection, in `Research/downloads/public-collection/`. The other files of it are listed on the [low vacuum page](low-vacuum.md).

| File | Document | SHA-256 |
|---|---|---|
| `rel/6510.pdf` | JEOL manual JSM-6510 | `649567ebcf3c9178fb336ea84c3c48c5073b6251ea5545bb4e81f4b61fb06f92` |
| `ext/Procedures…2001-10.pdf` | Operating procedures JSM-5600LV | `787f409aacc304e63b98cd6748a49ef9afdc27e9caa75bc24ad2227a9b5a0e11` |
| `rel/6010.pdf` | Guide JSM-6010 | `e33c28d08cf98af38c38145aae16a70f6965df78c7e6a9dce58dbac52c46a679` |
| `../jeol-sem-qa/qa.pdf` | JEOL SEM Q&A | `52aafbefa1981fffa83a184056e3aa85ee4c11c6d3f9029bb551dfe22159fb48` |
| Not in the folder, read from Filipe's copy | Brochure JSM-6390 | `2c55c5b66c111081978c08a1bd0cf8df5ae4fea115af6d7ad4ea899f5d8c9f79` |
| `rel/35.pdf` | Brochure JSM-35 | `c282f22ed7f76573bc886dfa6d7f3e2271ca16bfb4b9094c3a27f5d2fba23972` |
| `fw/EOS…V1.34` | EOS firmware | `f35023dab4149647f786485d7dce7fdadc2a3e90dbf3fbeac7b61f1be35c798d` |
| `fw/EVAC…V2.07` | EVAC firmware | `d07649dfee13bd909d0ac8a87d76b9cd82df533f85b24bbb983d7bc69f25b3a8` |
| `fw/HT…V1.21` | HT firmware | `341923500ce22293749c1af7fa403d4432698883e05fc538273355386e126cbb` |
| `fw/LV…V1.07` | LV firmware | `2686e673adc6b4f181cef83cb043a70b509304f1122ded5cde91f4e00bbc4c6c` |
