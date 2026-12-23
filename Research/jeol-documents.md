# JEOL's own documents on the web

What JEOL published about the JSM-5600 and its relatives, and what can be read freely. Read on 2026-12-23.

**Short answer**

- **No service, installation or parts manual of the JSM-5600 is openly available.** Our two instruction manuals and the drawings remain the best sources.
- **JEOL's brochure of the JSM-5600LV (November 1997) is in the Internet Archive,** and so are its product pages from Japan, the USA and Europe. They agree with our manual almost everywhere. [The differences](#jeols-brochure-and-pages-against-our-manual)
- The Kumamoto University manual for a JSM-5600 agrees with our two manuals and adds small practical points.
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
| [Brochure JSM-6490](https://documents.uow.edu.au/content/groups/public/@web/@aiim/documents/doc/uow154696.pdf), JEOL | 100 V, 3.0 kVA. Water 2 l/min, 0.05 to 0.2 MPa, 20 ± 5 °C. Earth 100 Ω or less. Stray field 0.3 µT. Vacuum diagram | **The same values as [our manual](../Documents/manuals.md#speed-and-limits)** |
| [Manual JSM-T220A/T330A](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:jsm-t220a-t330a-scanning-microscope-maintenance-instructions_ocr.pdf), JEOL, 90 pages | Upkeep, faults, how to change the diffusion pump heater (6.9), fuse 8 A for the diffusion pump | Older, but **the only JEOL maintenance manual found openly.** The 8 A agree with [our drawing for F2](../Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit) |
| [User manual JSM-7100F](https://infrabooking.aalto.fi/kokvar/tilakuvat/aaltoinfra/190704111718_sem_user_manual.pdf), Aalto University | What to do after a water failure | [Cooling water](cooling-water.md) |
| [Shutdown advice for microscopes](https://www.jeol.co.jp/service_support/m_services/m-svc_stop/m-svcstop_sem.html), JEOL, in Japanese | [Below](#jeols-advice-for-stopping-in-an-emergency) | General, no model named |

### JEOL's advice for stopping in an emergency

From JEOL's Japanese page for field emission microscopes, with one line for machines with a diffusion pump:

- In an emergency: breaker off, then close the water.
- Before an announced power cut: start at least an hour earlier. HT off, operation off, vacuum off. **With a diffusion pump wait 10 minutes before closing the water.** Then the main breaker off.
- The microscope does not start by itself when the power returns.
- Make a backup of the PC.

Our manual says [15 minutes](../Documents/manuals.md#starting-and-stopping). Use the longer time. JEOL's cooling unit KNO-1400G does this by itself: it runs on for about 10 minutes, says JEOL's page on it.

## Listed, but not readable here

| Document | Why not |
|---|---|
| JSM-6360LV and JSM-6060LV manuals on Scribd and manualshive | Need an account, or refuse automatic reading |
| JSM-6390 user manual offered by an archive of design drawings | Only for sponsors |
| JSM-6360LV safety manual, `microscopy.tll.org.sg` | Server does not answer. **Retry** |
| JSM-6510LV instructions, Geneva | Link gives a web page instead of the PDF. Search text: water on, about 20 minutes to ready, water off 20 minutes after stopping |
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
