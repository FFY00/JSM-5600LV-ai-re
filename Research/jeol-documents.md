# JEOL's own documents on the web

What JEOL published about the JSM-5600 and its relatives, and what can be read freely. Read on 2026-12-23.

**Short answer**

- **No service, installation or parts manual of the JSM-5600 is openly available.** Our two instruction manuals and the drawings remain the best sources.
- JEOL's own product page of the successor JSM-5610 is in the Internet Archive. Its numbers agree with our books, with one difference: **3.0 nm** instead of 3.5 nm.
- The Kumamoto University manual for a JSM-5600 agrees with our two manuals and adds small practical points.
- A newer JEOL brochure asks for the same mains, water and earth as ours.

## JSM-5600 and 5610

| Document | Who and when | What it says | Reliability, fit |
|---|---|---|---|
| [Product page JSM-5610/5610LV](http://web.archive.org/web/20020110054850/http://www.jeol.co.jp:80/hi-performance/sem/jsm5600.html), in Japanese | JEOL, archived 2002-01-10, unchanged until October 2002, gone by August 2003 | 3.0 nm, 4.5 nm in low vacuum. 0.5 to 30 kV in 53 steps. ×18 to ×300,000. Stage X 80, Y 40, Z 5 to 48 mm, tilt −10 to 90°. Windows 2000, network | JEOL document. Successor. The kV steps, magnification and stage [are ours](../Documents/manuals.md#speed-and-limits) |
| [User manual JSM-5600](https://www.msre.kumamoto-u.ac.jp/wp/wp-content/uploads/2021/08/sem_jsm5600.pdf), in Japanese | Kumamoto University, 2005-08-01 | [Compared below](#the-kumamoto-manual-against-ours) | First-hand. **Same model without low vacuum** |
| "Circuit Diagrams" for the 5500, 5510, 5600 and 5610 | JEOL, printed book | Only [a photo in an advert](parts-and-drawings.md#photos-in-sale-listings) | It exists. No scan found |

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

## Relatives, same family

| Document | What it says | Use for us |
|---|---|---|
| [JSM-5800LV](http://web.archive.org/web/19970503/http://www.jeol.com/low/sem/5800lv.html), JEOL USA, 1997 | 3.5 nm, 5.5 nm in low vacuum, 0.3 to 30 kV, 136 steps of magnification, three aperture positions | The machine before ours. The 136 steps are the same |
| [Parts list JSM-5800](http://web.archive.org/web/19990830/http://www.jeol.com/parts/5800_parts.html), JEOL USA, 1999 | Sample holders only: 613756 base, 613781 dovetail adaptor, 613755 vise, 613779 holder with two heights, 613769 for 26 Cambridge stubs, 613780 thin sections | Part numbers to search for. Whether they fit the 5600 is not said |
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

## Files read

In `Research/downloads/jeol-documents/`, not in the repository. The sources are the links above.

| File | Document | SHA-256 |
|---|---|---|
| `ku.pdf` | Kumamoto, JSM-5600 | `b47139a88734caa7b84247bf768cd1a54ed13a4fc6db74b18fd21ce65cf1b263` |
| `uow.pdf` | Brochure JSM-6490 | `e3978dae5424b817c724227f1034473e3e7833dfc605dd9b80dece6b0e403433` |
| `m7100.pdf` | Manual JSM-7100F | `e36518eac99a982332235a2d06007e7e0c421dfda058141b2ce8fc9f0eb7c210` |
| `t220.pdf` | Manual JSM-T220A/T330A | `773c82a2c01458b5abfeabcdd28f551f1ee5437bd5a8381121d1301fdfb10a0d` |
| `sc.pdf` | [Paper on a JSM-35C](owners-and-repairs.md#other-reports-from-the-web) | `6f74dcf5924e4155b1c60255b227a0b77a30eaf024d73cae0cc6e153620535cd` |
