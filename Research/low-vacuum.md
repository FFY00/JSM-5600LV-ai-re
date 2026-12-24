# Low vacuum: operation, and the parts on board FP

What the web says about the low vacuum (LV) side of the JSM-5600LV. Our own pages stay the main
reference: [LV board V1.07](../Boards/FP-low-vacuum/LV-V1.07/), [LV board V1.04](../Boards/FP-low-vacuum/LV-V1.04/),
[LV power box](../Boards/FP-low-vacuum/unit-wiring.md). Searched 2026-12-23, and [again on 2026-12-24 with other search engines](#second-search-2026-12-24). Nothing here was measured on Filipe's microscope.

## What changes for us

| Finding | Consequence |
|---|---|
| The diffusion pump heater of a JSM-5600LV is a **100 V, 600 W** plate, 10.5 cm wide ([owner's report](owners-and-repairs.md#diffusion-pump-heater)) | It draws 6 A and should measure about 17 Ω. **An 8 A fuse F2 is enough**, which agrees with the drawing and not with the manual's 10 A |
| A chamber that would not vent had a **slow valve piston**; a gentle push finished the sequence. The report does not name the valve | Fits our firmware: EVAC lets no air in until V4 is confirmed closed. Clean and grease the valve before suspecting electronics |
| The needle motor's driver limits its own current at **about 0.14 to 0.17 A** | A jammed needle warms U15, but **R34 stays cool**. 0.5 to 0.7 V across R34 means a stalled motor |
| The needle's position sensor is a ten-turn potentiometer with a **weak end stop, about 0.35 N·m** | One more reason never to power the board with plug FP1 off |
| The +10 V reference chip needs at least 12 V and is fed from +12 V | A slightly low +12 V shifts every pressure and position reading |
| **The chamber gauge PI4 is very likely a [Diavac PSG-1](#the-chamber-gauge-pi4-is-very-likely-a-diavac-psg-1)**, a Pirani gauge with 4 to 20 mA output | It can be bought. Good vacuum should give about 1 V at TP4, not 1.5 to 1.9 V |
| The needle valve unit of a JSM-6060LV has [a fuse in its motor wire](#the-needle-valve-seen-on-a-jsm-6060lv) | Look for one before suspecting the motor or the board |
| The 400 µm orifice disc is **JEOL part 780129989**, by [JEOL's list for the JSM-6460 to 6610](https://www.jeol.co.jp/s3/catalog/FS/holder_jsm6610_j_02.pdf) (Japanese). The list does not name the JSM-5600 | A bare disc of 2 mm. JEOL draws it 0.02 mm thick, [a seller](https://www.ebay.com/itm/157411068309) wrote 0.1 mm. Measure your disc before ordering |
| JEOL's manual of a later relative packs a screwdriver "for Pirani" | Adjusting the gauge is normal service |
| JEOL lists the orifice as a part to clean "when the astigmatism increases" | Clean the orifice before suspecting the stigmator electronics |
| JEOL's drawing of the JSM-5610LV shows the same LV system as ours | Confirms how sheet 57 was read |

## How JEOL describes it

| Source | Who, when | What it says | Reliability and fit |
|---|---|---|---|
| [Brochure of the 5000LV series](http://web.archive.org/web/19980628223145/http://www.jeol.co.jp:80/Products/97SM/jsm-5600lv.pdf), in Japanese, saved in June 1998 | JEOL | See [below](#the-brochure-of-1998) | **JEOL document that names the JSM-5600LV** |
| [Low vacuum SEM, note 886](https://www.jeol.co.jp/solutions/applications/details/886.html) | JEOL Japan | See below | JEOL document. JSM-5610LV, the closest relative |
| [Note 884](https://www.jeol.co.jp/solutions/applications/details/884.html) | JEOL Japan | Example picture at 45 Pa | JEOL document. JSM-5410LV, older |
| [US 5,097,134](https://patents.google.com/patent/US5097134A/en) | JEOL Technics, 1990 | A rotary pump, an adjustable leak valve and an orifice. **Choosing LV stops the SE detector automatically** | Patent. Same principle as ours |
| [JPH09320504A](https://patents.google.com/patent/JPH09320504A/ja) | JEOL, 1996, withdrawn | Describes the LV microscopes of that time | Patent. Background only |
| [Low vacuum SEM for refractories](http://web.archive.org/web/20021204171148/http://www.jeol.co.jp:80/cn/hmpg/lv-sem020709.files/lv-sem020709.htm), in Chinese, July 2002 | JEOL | A [diagram of both vacuum states](http://web.archive.org/web/20030831222337/http://www.jeol.co.jp:80/cn/hmpg/lv-sem020709.files/fig1.gif) with trap, second pump and needle valve. Pictures and element analysis of a brick at 15 kV, 500× and 20 Pa. 20 to 30 Pa removes charging | JEOL document. **JSM-5610LV** |
| [Instruction manual of the JSM-6510LV](https://clara.nz/docs/hardware/Jeol/JSM-6510LV/JSM-65102E_instruction_manual.pdf), January 2009 | JEOL | See [below](#jeols-manual-of-the-jsm-6510lv) | JEOL document. Later relative |
| [Brochure of the JSM-6490LV](https://archive.org/details/manualzz-id-879963) | JEOL | 1 to 270 Pa **without changing the orifice**. The gun and the lenses stay in high vacuum, so LV does not shorten filament life and the apertures stay clean | JEOL document. Later relative. Ours needs the 400 µm orifice above 130 Pa |

Note 886 in our words:

- A second rotary pump sucks on the chamber through the foreline trap. Air enters the chamber through a needle valve with its own shut-off valve. A valve separates the chamber from the column line, and an orifice in the lens keeps the column at about 10⁻⁴ Pa while the chamber is at 1 to 100 Pa. These are our RP2, FT1, VV6, VV2 and VV1.
- 20 to 30 Pa normally stops charging. More pressure costs resolution and adds noise.
- The SE detector cannot be used in LV: its 10 kV would discharge through the gas.
- The backscatter detector has two halves. Their sum shows composition, their difference shows relief. A third element adds the "shadow" picture.
- Element analysis is less local in LV, because the gas scatters the beam past its target.

### JEOL's manual of the JSM-6510LV

The newest JEOL manual found for a microscope built like ours. *[JEOL document, a later relative: check each point on ours]*

| Point | Manual | On ours |
|---|---|---|
| Parts | "Fine metering valve", Pirani gauge on the chamber, two 100 L/min rotary pumps, orifice that comes out | Same arrangement |
| Pressure steps | 5 Pa up to 130 Pa, then 10 Pa up to 270 Pa. Buttons for 30, 50, 70 and 100 Pa | The learned table of [LV V1.07](../Boards/FP-low-vacuum/LV-V1.07/4-firmware.md) has exactly these steps |
| Time | About 1 min 30 s to pump down in LV, 2 min in high vacuum. Setting the pressure takes a few minutes | |
| Gun vacuum | Order of 0.1 mPa in high vacuum, **1 mPa in LV** at about 27 Pa | A worse gun vacuum in LV is normal |
| Dry specimen | 15 kV, 30 Pa, spot size 30 to 60, shadow picture | Good first trial |
| Wet specimen | 50 to 70 Pa. **Set up the picture and the pressure with a dry holder first,** then vent, load and pump | |
| Message "VALVE CONTROL FAILURE" | Pressure not reached in 5 minutes, **or** the valve is locked. Close the message and set the pressure again | [The same two causes](../Boards/FP-low-vacuum/LV-V1.07/3-troubleshooting.md#pc-says-valve-control-failure) that we found in the program |
| No picture in LV | Go back to high vacuum with a simple specimen at 10 mm, heat and align the filament there, then try LV again | Useful order here too |
| Orifice | Clean when astigmatism grows. Special tool, turn counterclockwise seen from below | Same tool and direction in [our manual](../Documents/manuals.md) |
| Pump oil | Look at level and colour every three months, change once a year | |

### 1 Pa or 6 Pa at the lower end?

JEOL gave two figures for the same model: **about 6 Pa** in the brochure saved in June 1998, and **about 1 Pa** on [its Japanese page saved in March 2001](http://web.archive.org/web/20010310005054/http://pyxis.jeol.co.jp:80/Products/00SM/2000SEM3.html).

**LV V1.07 does not explain it.** Its pressure and needle tables are the same as in V1.04 of August 1999. *[F]* Both programs do this:

- The gauge table ends at **7 Pa**. The board cannot show or control anything lower.
- **1 Pa is a setting, not a measured pressure.** The needle goes to 0 and valve VV2 closes, so no air is let in. The chamber then falls as low as pump RP2 and small leaks allow.

So both figures fit the same hardware: about 6 Pa is where control ends, 1 Pa is the state with the air shut off. *(our reading)* Not known: whether LV programs older than V1.04 already had the 1 Pa setting. We have none, so it could also have been added between 1998 and 1999. Nothing found points to other parts.

**Try it:** set 1 Pa and read an independent gauge. Our display cannot answer this.

### Resolution in low vacuum

The page of 2001 gives **4.5 nm** in LV for the JSM-5600LV and 5500LV, the brochure of 1998 gives 5.0 nm. High vacuum stays 3.5 nm. The page gives no reason. Filipe's machine is from 2001, so 4.5 nm is the figure of its time.

### A secondary electron detector for low vacuum

[JEOL's Analytical News 47](http://web.archive.org/web/20040721001913/http://www.datum.jeol.co.jp:80/ana-news/ana-47.pdf), in Japanese, around 2001, presents a newly developed one:

- The normal SE detector does not work in LV. The new one gives good pictures at about **50 to 100 Pa**, the usual LV pressures.
- It can be used together with EDS. The text does not name the models it fits.

It is probably the detector our programs call LVSE *(inferred)*:

| Where | What our pages say |
|---|---|
| [EOS V1.34](../Boards/CD-electron-optics/EOS-V1.34/2-operation.md), Filipe's | Supports it. V1.23 does not work with it |
| [FIS V3.14](../Boards/NP-image-memory/FIS-V3.14/4-firmware.md) | Has two fast scans for it, which program 5.26 does not use on a JSM-5600 |
| Board DH in Filipe's machine | **Plug DH16, where its signal would arrive, has no cable in the photo.** So it is probably not fitted *(inferred)* |

### The brochure of 1998

| Point | Brochure | Our pages | Agree? |
|---|---|---|---|
| LV range | About 6 to 270 Pa | [Manual](../Documents/manuals.md): 10 to 270 Pa and a fixed 1 Pa step. The LV program takes 1 Pa and 10 to 270 Pa | **Upper end yes.** The lower end is worded three ways. See [above](#1-pa-or-6-pa-at-the-lower-end) |
| Foreline trap | Standard, with heater and timer | Trap FT1, relay RY3, timer S2 | Yes. It keeps pump oil out of the chamber |
| Setting the pressure | Automatic, by a processor | LV board FP | Yes |
| Orifice | **Separate** from the lens aperture, unlike the JSM-5200LV | 400 or 800 µm, screwed into the lens | Yes. A dirty aperture can be changed without touching the orifice |
| Backscatter detector | One detector, three pictures: relief, composition, shadow | [Detector pages](../Hardware/options.md) | Yes |
| Resolution | 5.0 nm in LV, 3.5 nm in high vacuum | [4.5 nm in LV](#resolution-in-low-vacuum) from 2001 | High vacuum yes |
| Below 10 kV | LV also works there | Manual advises 10 to 20 kV | No conflict |

Its pollen example still charges at 13 Pa and no longer at 60 Pa.

## Using low vacuum

Handling advice from laboratories. None is for the 5600LV unless the table says so.

| Source | Machine | What it says |
|---|---|---|
| [Operating procedures](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/Procedures-For-Operation-Of-The-Jeol-5600LV-SEM-guide-UNKNOWN-2001-10.pdf), October 2001, author unknown | **JSM-5600LV** | At most **130 Pa**. Start at 50 to 70 Pa for half-wet specimens, 10 to 20 kV, spot size about 30, working distance above 10 mm, at most 5,000×. Set LV and pressure first, then vent and load. The signal changes from SE to backscatter by itself. Detector handwheel: 3 is out, 1 is in, with HT off, tilt 0° and at least 8 mm working distance |
| [Operating rules](https://wenku.baidu.com/view/639f609ca8114431b80dd81f.html), in Chinese, uploaded 2015. The first pages are open | **JSM-5600LV** | At least 12 mm working distance with the backscatter detector in, 9 mm without. After Ready, wait two more minutes before HT. Back to high vacuum at the end |
| Supplement for the [JSM-6380LV](https://clara.nz/docs/hardware/Jeol/JSM-6380LV/) | JSM-6380LV | 10 to 130 Pa, below 3,000×, 15 kV. Biology 50 to 70 Pa, dry paper, cloth or resin 20 to 30 Pa |
| [Step by step guide](https://archive.org/details/manualzilla-id-7408426) | JSM-6060LV | Automatic gun alignment does not work in LV. Align in high vacuum first |
| [Teaching notes, Illinois Wesleyan University](https://www.iwu.edu/physics/sem.html) | JSM-5800LV | Orifice of 800 µm below 1 torr (130 Pa), 150 µm above, none for high vacuum. (Our program knows 800 and **400 µm**.) Trap heater on for 30 minutes twice a week if LV is used. Chamber camera off. A dark ring at low magnification: adjust the aperture |
| [University laboratory manual, October 1999, revised 2006](https://www.richmondscientific.com/manual/jeol-5800lv-scanning-electron-microscope-manual), on a seller's site | JSM-5800LV | Start at 30 Pa. Working distance 8 to 15 mm at 20 kV. "Shadow" level 5 to 7. Z of 25 mm or more to change specimens |
| [Laboratory instructions, January 2000](http://www.nestlaboratory.com/documents/contentdocuments/23.pdf) | JSM-5800LV | 150 Pa for wet, 20 Pa for dry specimens. The pressure display flashes until the target is reached |
| [MSU manual](https://cam.msu.edu/_assets/documents/manuals/6610LV_1.docx) | JSM-6610LV | Fit the LV aperture first. Start at 50 Pa, 80 Pa if it still charges, range 10 to 270 Pa |
| [Hokkaido University manual, 2014](https://xpslab.eng.hokudai.ac.jp/wp-content/uploads/2010/10/f19e90dc0092bdbca03a14669ffb3ebb.pdf) | Another JEOL LV | Choose LV **before** loading. Never pump a wet specimen in high vacuum. Go back to high vacuum at the end |
| [IT800 guide, Oldenburg, April 2026](https://uol.de/f/5/einr/elektronenmikroskopie/Manuals/JEOL_IT_800_Manual_April2026_.pdf) | JSM-IT800, new | The microscope inserts the orifice itself. On ours it is fitted by hand |
| [Kumamoto University manual, 2005](https://www.msre.kumamoto-u.ac.jp/wp/wp-content/uploads/2021/08/sem_jsm5600.pdf) | **JSM-5600**, no LV | About 20 minutes from the key to Ready. Press the door while pumping starts |
| Mailing list, March 2002 ([archive](owners-and-repairs.md#where-this-comes-from)) | JSM-5400LV | Needle valve set by hand and hard to keep steady. Backscatter pictures useful up to about 5,000× |
| Mailing list, December 2008 | JSM-5800LV | LV pictures weak above 10,000×; fitting LV did not spoil high vacuum pictures. 14 years of heavy use |

**Why 130 Pa in several guides:** it is the limit of the 800 µm orifice. Our program allows 270 Pa only with the 400 µm one. *(our reading)*

**Our reading:** 20 to 30 Pa, 15 to 20 kV and 8 to 15 mm working distance is a sensible first trial on a dry specimen.

### Published figures

| Item | JSM-5600LV | Relatives |
|---|---|---|
| LV range | **About 6 to 270 Pa, [JEOL 1998](#the-brochure-of-1998). About 1 to 270 Pa, [JEOL 2001](#1-pa-or-6-pa-at-the-lower-end)**. 10 to 270 Pa, from a [seller](https://caeonline.com/buy/scanning-electron-microscopes/jeol-jsm-5600lv/9105934) | 1 to 270 Pa: JSM-5510LV, JSM-6490LV |
| LV resolution at 30 kV | 5.0 nm, JEOL 1998. 4.5 nm, JEOL 2001. Other lists give one or the other | 4.5 nm: JSM-5510LV |
| High vacuum resolution | 3.5 nm | |

Figures without a JEOL source come from universities and sellers.

## Faults others reported

They have a page of their own: [other owners and their repairs](owners-and-repairs.md), from the Microscopy ListServer.
Three of them matter for the vacuum and LV side:

- **A chamber that would not vent (March 2011, JSM-5600LV).** A valve piston moved too slowly. A gentle push finished the sequence. Old grease and dried O-rings were named. EVAC lets no air in until [V4 is confirmed closed](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md), so a sluggish main valve gives exactly this. *(the link to V4 is our reading)*
- **EVAC without end (August 2017, JSM-5600LV).** Dust fibres on the chamber door O-ring.
- **The [diffusion pump heater](owners-and-repairs.md#diffusion-pump-heater)** is a 100 V, 600 W plate, so 6 A: an 8 A fuse F2 is enough.

**EVAC without end, cured with a trimmer (JSM-5610LV).** See [the 2007 paper](owners-and-repairs.md#other-reports-from-the-web).

[JEOL's maintenance manual for the JSM-T220A and T330A](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:jsm-t220a-t330a-scanning-microscope-maintenance-instructions_ocr.pdf) describes the same weakness: its rotary pump vent valve needs vacuum grease on piston and O-ring **once a year**, or it may stick. Older machine, another valve, but a JEOL document.

## Parts on FP and in the LV power box

Capacitors, the solid-state relay, H3Y-2, HE2 replacements and the power supplies are on [parts and drawings](parts-and-drawings.md).

| Part | Source | What matters here |
|---|---|---|
| U15 TA7272P, motor driver | [Toshiba, 2001](https://www.rcscomponents.kiev.ua/datasheets/toshiba_ta7272p.pdf) | ±18 V at most, 1.2 A peak. Loses about 3 V. The resistor between pins 8 and 9 sets the current limit |
| Potentiometer on VV6, 22HP10 10 kΩ | [Sakae 22HP](https://www.althensensors.com/uploads/products/datasheets/22hp-multi-turn-potentiometer-en.pdf) | Ten turns, wirewound. End stop holds about 0.35 N·m. A version with slip clutch exists, [to order only](#the-needle-valve-seen-on-a-jsm-6060lv) |
| Comparators LM2901 | [Texas Instruments](https://www.ti.com/lit/gpn/lm2901) | Inputs valid up to supply minus 2 V, so +10 V here. TP1, TP2 and TP4 stay below |
| +10 V reference REF01 | Search text of Analog Devices' pages only, the data sheet did not load | Input 12 V or more. Older versions 13 V |
| Relays TQ2-5V | [Panasonic](https://industry.panasonic.com/global/en/products/control/relay/signal/number/atq209) | Coil 178 Ω |
| RY1 to RY3, RY5, HE relays | [Panasonic, July 2026](https://www.tti.com/content/dam/tti-commons/supplier/panasonic/ecom/panasonic-he-series-datasheet.pdf) | 24 V coil 300 Ω. Contacts made for heavy loads: **100 mA at 5 V is the smallest recommended** |
| Timer H3Y-2 | [Omron](https://files.omron.eu/downloads/latest/datasheet/en/m092_h3y-series_solid-state_timers_datasheet_en.pdf) | Setting error up to ±10 % of full scale |
| Pump ULVAC G-100D | [ULVAC manual](https://showcase.ulvac.co.jp/download/RoughMiddle_VacuumPump/Oil_Rotary/Manual/5100_G/G-100_101/G-100D_100S_E.pdf) | See below |

### What we worked out from them

- **Needle motor:** the data sheet's limit (0.54 to 0.68 V across the resistor) with R34 = 3.9 Ω gives 0.14 to 0.17 A. A stalled motor then costs R34 only about 0.1 W and U15 up to about 2 W.
- **Needle range:** TP6 at 0.47 to 0.55 V in position 0 is about half a turn from the potentiometer's end. Whether VV6 has the slip clutch version is still open.
- **RY5** reports that RP2 has power. If its contact carries only a small signal current, it can fail from dirt although the pump runs, and EVAC then reports fault 08. *(inferred, the current was not measured)*
- **RP2 stays on** for up to about 3 s after its command ends, from C2 with the coils of RY2 and RY4. *(calculated)*

### Pump G-100D

This is the pump a [restored 5600LV](vacuum.md) carries. Read the plate on Filipe's pumps before using these figures.

- 100 L/min at 50 Hz, 120 L/min at 60 Hz. Two stages. Best vacuum 0.067 Pa, or 6.7 Pa with the gas ballast open.
- A Pirani gauge shows five to ten times more than the figure in the manual.
- Motor 400 W, single phase, capacitor start. The manual calls **8.6 A (50 Hz) or 7.7 A (60 Hz) at 100 V the "full load current"**. It is not the starting current, and the manual gives none.
- 400 W is the motor's size. The manual does not say whether it means power taken in or given out. Motors are normally rated by the power at the shaft, so 860 VA from the mains is plausible: for example 65 % efficiency and a power factor of 0.7. *(our reading)* With a light load the pump draws less than 8.6 A.
- So F1 with 10 A covers continuous running with 14 % to spare. For the start see the [rating plate](../Boards/FP-low-vacuum/unit-wiring.md#power-box-w1).
- **The motor has a thermal protector that must be reset by hand.** Its table gives 34.5 A at 25 °C, without a time.
- Oil SMR-100, 800 mL. Change every 3,000 hours or 6 months, and when it is reddish brown, dark or cloudy. A body of 70 to 80 °C is normal.
- **After long storage with an open inlet the vanes take up water and the pump can seize.** Our advice: check that it turns freely before the first start.

## The chamber gauge PI4 is very likely a Diavac PSG-1

Two sellers offered a **Diavac PSG-1** Pirani gauge, one [from a JSM-5800LV](https://www.ebay.com/itm/407259561884), one [from a JSM-5900LV](https://www.ebay.com/itm/276765788638) with a label "MP-5900LV" on it. Everything we can compare fits our PI4:

| | PSG-1 | Our PI4 |
|---|---|---|
| Plug | 9-pin D-sub | 9-pin plug F-37 *[S: 57]* |
| Pins 1 and 6 | Power and its return | +12 V and 0 V *[S: 57, 60]* |
| Pins 2 and 7 | Output and its return | Signal and 0 V *[S: 57, 60]* |
| Pins 3 and 8 | Status: reports a broken filament | **Not connected** *[S: 57]* |
| Supply | 12 to 15 V or 24 V, 150 mA | +12 V |
| Output | **4 to 20 mA** into at most 400 Ω | Load 220 to 270 Ω, set by VR3 *[S: 60; C]* |

Pins from the label on the gauge, the rest from [Diavac's page of 2007](http://web.archive.org/web/20070703185457/http://www.diavac.co.jp:80/english/products/keisokuki/pirani/index.html). **No source names the JSM-5600LV, so read the label on yours.** *[I]*

**How to recognise it:** a grey cylinder, 63 mm across and 120 mm long, with "PSG-1" and the pin list printed on the end. Two small holes in the side, marked HV and ATM, are its own adjustments.

**What follows from it:**

- **Good vacuum should give about 0.9 to 1.1 V at TP4**, which is 4 mA. **Air should give 4.4 to 5.4 V**, which is 20 mA. *[C]* The board's limit for "vented", 4.125 V, lies well below that.
- Our older figure for good vacuum, 1.5 to 1.9 V, is really the level at about 7 Pa, where TP3 is 0 V. Below that TP3 goes negative and the board sees nothing. **This is why the display stops at 7 Pa.** The gauge itself reads down to about 0.5 Pa.
- The table in the ROM agrees. The usual curve of a Pirani gauge fits it best if TP3 is 0.2 to 0.4 V **below** zero in good vacuum, and clearly worse if it is 0 V. *[F: 3E44; C]* That is a little less than the 0.45 V or more that 4 mA would give, so measure it.
- **The board cannot tell a broken filament**, because pins 3 and 8 are not connected.
- **The sensor can be replaced without the electronics**, says Diavac. A dealer [still lists the PSG-1](https://k-presto.com/products/vacuum/02indicator/01.php), in Japanese.
- Shops give other figures, such as "0 to 10 Torr". They do not agree with the maker.

Not found: the curve of current against pressure.

## The needle valve, seen on a JSM-6060LV

A seller offered the [whole needle valve unit](https://www.ebay.com/itm/157722571211) of a JSM-6060LV. Its label says **VV6**, and the plug and all five wire colours are those of our cable W5. *[S: 57]*

| Part | What the photos show |
|---|---|
| Motor | Tsukasa TG-01**H**-RU-181, 12 V. By [the maker's table](https://www.tsukasa-d.co.jp/dcms_media/other/tg-01.pdf) 43 turns per minute at a rated 59 mN·m |
| Potentiometer | Sakae 22HP, 10 kΩ. The end of the type number cannot be read, so the slip clutch stays open |
| Drive | White plastic gears, held by small set screws. One gear drives the potentiometer, one the valve |
| Valve | Body with Swagelok fittings, a hose on the side |
| Cable | **A glass fuse in the red motor wire.** Our drawing shows none |

- **If the needle motor is dead, look for this fuse first.** Its value cannot be read. *[I: our machine may differ]*
- **Loose set screws or a worn gear** would let the motor turn without the needle or the potentiometer. *[I]*
- **The slip clutch can be tested by hand.** Sakae makes it only to order, and it [slips at 20 to 60 mN·m](https://sakae-tsushin.co.jp/eng_page/pdf/pot/e_22HPM.pdf). The plain end stop holds about 350 mN·m. With the gear off, a shaft that turns on past the end with little force has the clutch.
- The same seller had the [valves VV2 and VV4](https://www.ebay.com/itm/157723931832) on their pipe piece. The one marked VV4 is a CKD valve, model beginning with AG3, three ports, 24 V DC, 1.5 mm orifice, thread Rc 1/4.

An [LV board of a JSM-5900](https://www.ebay.com/itm/114044471296) carries firmware **V1.05**, a version we do not have.

## Still open

The curve of gauge PI4, the maker of trap FT1, and whether the slip clutch is fitted. See [searches without a result](not-found.md). For the solenoid SDC841 see [high voltage](high-voltage.md).

[Five "JEOL Pirani gauges"](https://www.ebay.com/itm/157722590153) were for sale on 2026-12-24, 350 US dollars each. The seller names no microscope and no type. They are bare tubes with a small round plug, **so they are not our PI4**, which has a 9-pin plug. Whether they match PI1 on the column is not known: compare the photos with the real gauge before thinking of buying.

## Second search, 2026-12-24

With DuckDuckGo, Bing, Google, Qwant, Seznam, Naver, Arquivo.pt, the Internet Archive and GitHub, in English, Japanese, Chinese, German, French, Russian, Czech and Korean.

- **New:** the JEOL diagram of 2002, the JSM-6510LV manual, two guides for the JSM-5600LV itself, and the papers and the rebuild listed under [other owners](owners-and-repairs.md#other-reports-from-the-web).
- **Third round, by exact part number and by parts for sale:** the gauge PSG-1 and the needle valve unit above. The fourth and fifth round, in English, Japanese, German, French, Russian and Chinese, found nothing more. eBay, Google, Naver, Mojeek and the plain page of DuckDuckGo began to refuse us, so these two rounds rest mainly on Bing and one more search service.
- **Still nothing** on the trap, on SDC841 by its number, on the slip clutch, or on a repair of the needle valve.
- **Seen, not read:** an article of 2000 on commissioning a JSM-5600LV, 《酒钢科技》 2000 no. 2, pages 35 to 37 ([entry](https://wenku.baidu.com/view/d1526fcbf51fb7360b4c2e3f5727a5e9856a2782.html)). It covers performance, adjustment and use. The full text costs money. A library may have it.
- JEOL patents found: [US 6,686,590](https://patents.google.com/patent/US6686590B2/en) on a bias voltage at the specimen, 10 to 300 Pa. Nothing on controlling the needle valve.

## Downloads

Kept on Genesis in `downloads/low-vacuum/`, not in the repository. Those of the second search are in its folders `clara.nz/` and `round2/`.

| File | SHA-256 | Source |
|---|---|---|
| `22hp.pdf` | `da0c22a33e43bfed2d6d29e8db22262ec088ca8fb3bdd191da09716f108ebaf7` | Sakae |
| `g100.pdf` | `0aca7d6fc77276375f770f8aab9afb080a2ed5bf08632192ff617fecf8804c54` | ULVAC |
| `h3y-eu.pdf` | `86a07c6ec17b695fccae2635ed5585cccee943e54116f7e63ec7a9f14ba5dc91` | Omron |
| `he.pdf` | `0f5b1071d618923cb69b9dfbb79750322fe3cc144b99a15656449526bd485149` | Panasonic HE |
| `hokudai.pdf` | `e67c97b35e9819b0156935999d8de83139d5de12426ddefdc47f333fe45bec94` | Hokkaido manual |
| `it800.pdf` | `1b5654e23184680380776da2164ffc6a6a806a0eaa773a8f07ed6445f5a63e88` | IT800 guide |
| `iwu-sem.html` | `9a92dd348682d34b00ab37fd129b0702ba0dc6602c63944aff4129ee32af56ba` | IWU page above |
| `jeol884.html` | `81ea72980e326cfdf243e1568f483e0da807d2ef9c018c2b3cc62566f9651133` | JEOL note 884 |
| `jeol886.html` | `caa2215f0eb8837d0dfb9163d3d1cbec8fae4019e42537f45817d14cf3a79da4` | JEOL note 886 |
| `JPH09320504A.html` | `4984fcb46291109da45f92f4b06cd6949358733e1f6857f3257015aa9e070cb4` | Patent |
| `kumamoto-5600.pdf` | `b47139a88734caa7b84247bf768cd1a54ed13a4fc6db74b18fd21ce65cf1b263` | Kumamoto manual |
| `lm2901.pdf` | `9c6967aee4ef5bfa29a296f3213269931a7883a18d0b1d73f9b1d0510059a644` | Texas Instruments |
| `msu-6610lv.docx` | `0d7cbb9f057b5ab19ab9fb7ea73d61589982bbbe2c70403c0f21355a8318d616` | MSU manual |
| `nest5800.pdf` | `24a44d821b08a5eced1dd4bcd0fad09d7a590fb72373d1db1965cf47eb1ab046` | Instructions JSM-5800LV |
| `sendai-5600lv.pdf` | `079e14b4ddf206972eff612ae224f7444f63bfc69066bc5f21894c5d28d70387` | Data JSM-5600LV |
| `jeol-2000sem3.html` | `7d813697350d079f2856b7bfae4d79ceb87ceec1ba2d42ea538aecae145b8fda` | JEOL page of 2001, link above |
| `ana-47.pdf` | `9ab74f178c16cc1526db74242b135a5488d2daa0d0374c2d50213dae012dad64` | JEOL Analytical News 47, link above |
| `brochure-5600lv-1998.pdf` | `8d2b84f83cd6a134cddb8d494b8fa0c6201076c184e736d0c4a4d6d2e9380631` | JEOL brochure, link above |
| `spilde-5800lv.pdf` | `8cf93ed1490aae34e988e67a01f3eb6031663b483627aeac82c425b4c26467e0` | Laboratory manual JSM-5800LV |
| `t330a-maint.pdf` | `773c82a2c01458b5abfeabcdd28f551f1ee5437bd5a8381121d1301fdfb10a0d` | T220A/T330A maintenance manual |
| `ta7272p.pdf` | `a19fe5748b00e4bbcc0a5eeb8015fa50bdf41925ecb11f3fc72238de51f636cb` | Toshiba |
| `tq2.html` | `6aab42a22f7fe93b5826026f97da82fbdda59a06079372c1863f47804cdea57e` | Panasonic TQ2 |
| `ubb-5510lv.pdf` | `d096fbdf805b5851fafbc503dece0aab0576e21e9d73b23acc52de719ddb4c91` | Data JSM-5510LV |
| `uow-6490lv.pdf` | `e3978dae5424b817c724227f1034473e3e7833dfc605dd9b80dece6b0e403433` | Brochure JSM-6490LV |
| `us5097134.html` | `2502a5290fb443ff0677818374db53bd56215ec92b09b8483592a9379392445c` | Patent |
| `clara.nz/5800.pdf` | `8cf93ed1490aae34e988e67a01f3eb6031663b483627aeac82c425b4c26467e0` | Guide JSM-5800LV |
| `clara.nz/6060lv.pdf` | `2e61b8efd33d0f886eba4ab7e7c8b1f6ef071597fba20e454a4aeac24e850034` | Guide JSM-6060LV |
| `clara.nz/6360.pdf` | `f21624e72b57e55f3c52aa45ea179149fc84eab7e1bda6e5ca08d2eaa6a5375c` | Guide JSM-6360LV |
| `clara.nz/6380-supp.pdf` | `627aa579a7fec4b0cbe619a42c948ae34ba90c5ffc116217bf0880fa1b96a194` | Supplement JSM-6380LV |
| `clara.nz/6390.pdf` | `57937f86aedad5e76d0c07c64aa1b6be08deea3b553bdebbdff92d4f6b62b598` | Guide JSM-6390 |
| `clara.nz/6510-instr.pdf` | `649567ebcf3c9178fb336ea84c3c48c5073b6251ea5545bb4e81f4b61fb06f92` | JEOL manual JSM-6510LV |
| `clara.nz/ebsd.pdf` | `4065de446ba60d92cfd0d5f22ff0ec2c5bf4bd9b82b66af0090236c942dc939c` | EBSD article, 2008 |
| `clara.nz/faults-zh.pdf` | `6b153fad4fa4b601fb9c4ad7177d8525045b6b81172933c316cd9eb6563b0816` | Paper on the JSM-5610LV, 2008 |
| `clara.nz/faults-en.pdf` | `63b8cd89ad846f916bd876f9e414179bb7ba663dc72a3632e61bc65a6bd3c17f` | Its machine translation |
| `clara.nz/proc-5600lv.pdf` | `787f409aacc304e63b98cd6748a49ef9afdc27e9caa75bc24ad2227a9b5a0e11` | Procedures JSM-5600LV, 2001 |
| `round2/jeol-lvsem-2002.html` | `8b14b1bb0c80ea92b3b9c4809983899c8445548584cc932cd3b60c8d6c9b0fae` | JEOL page of 2002 |
| `round2/jeol-lvsem-2002-fig1.gif` | `fffcce6c97dda88249b85f2053cb829be2d4d4bd2284c801fc27848090391f3f` | Its diagram |
| `round2/jsm-6490la-brochure.txt` | `a3be2802423cc590d3185b22368c118c1e0e1ca450c781a83c55908235ad3763` | Text of the JSM-6490LV brochure |
| `round2/6060lv-steps.txt` | `a19d5331264bde0b82200328407c45e28e13311e4131f3ef67bf9ea4d12a67b8` | Text of the JSM-6060LV steps |
| `diavac/pirani-en-2007.html` | `e0b8733c866c0559db327c138a5192632a9ab4eb6947a279abb65d7884810361` | Diavac, English page of 2007, link above |
| `diavac/pirani-2003.html` | `a94f88f14668522ca7c8ce91548de20c2d33d19c0a149b7f5fc27e80a7ca24d6` | Diavac, Japanese page of 2003, Internet Archive |
| `diavac/PSG-1.pdf` | `b1adb80ffba01f9854f1e94f7f20cb8f4fa4964afd4b1b1c5cfd1442473caa7c` | Diavac, dimensions of the PSG-1, Internet Archive |
| `diavac/tg-01.pdf` | `4954d2c02b8b15c3d9905f8b66928fe20bcf496bf77a19f3657422c573523e61` | Tsukasa, motors TG-01, link above |
| `round3/sakae-22hp.pdf` | `4ba02862d4aea790e695a4d0ce73da138716f9b34a86cf654ed4065da9e39259` | Sakae 22HP, other copy, link above |
| `round3/sakae-22hpm.pdf` | `859bef148c9d3872516b16d5e22e3a2d72890073dba880e4182dcb81e7602499` | Sakae 22HPM, link above |
| `round3/holder_jsm6610_j_02.pdf` | `d6ebb18064db82923efffada4f730e16c175e21a7e82f8ed3486a2caa15a9600` | JEOL parts list, link above |
