# High voltage: gun, filament, oil tank, first power-on

What the web says about the high voltage part of the JSM-5600LV and its relatives. Searched on 2026-12-23.

> **⚠ Danger to life: up to 30 kV.** This page does not make the oil tank, its cable, the gun or the BH board safe to open. Those are for someone trained in high voltage, with the machine unplugged and discharged. Never switch HT on with [a ground wire missing](../sem-ffy00.md#three-ground-wires-are-missing).

## In short

- **Three owners of a JSM-5600LV have written about high voltage faults.** One was a shorted regulator that burnt every filament. Two were the high voltage cable.
- **Look at the cable ends and [measure +39 V](../Boards/BJ-high-voltage/HT-V1.21/README.md#measure-39-v-before-the-first-ht-on) before the first HT ON.** Both checks would have found those faults.
- **A load current of about 1 µA per kV with a cold filament is normal.** Much more, or a jumping value, means leakage.
- **A jump of the load current after a kV change can be a wrong bias value,** not a broken part. Moving the bias one step and back cured it on a JSM-5800LV.
- **JEOL's circuit diagrams of an older relative, the JSM-T330A, are open.** Its oil tank is built almost like the one in the 5600. [Comparison](#jeols-drawings-of-a-similar-tank)
- No service instructions from JEOL for the 5600's own tank were found.

## A JSM-5600LV that burnt every filament

| | |
|---|---|
| Link | [Microscopy Listserver archive](http://www.microscopy.com/MicroscopyListserver/), 17 November 2017, "JSM5600LV burns filaments immediately", and 29 November 2017, same subject with "solved". [How to find a post](#how-to-find-the-mailing-list-posts) |
| Who | The owner |
| Reliability | First-hand. The cause was found by repair |
| Fits this machine? | **Same model.** Board revision not given |
| Answers | Nothing on the list of open questions, but a new check |

**What happened.** The machine went off in a thunderstorm. It came back with a noisier picture. From the next day every new filament burnt at HT ON.

**Cause.** The regulator of the 39 V supply on the HT I/O board (BJ) had shorted. About 70 V went to the filament circuit. A new regulator died at once.

**Repair.** New regulator, plus the HT DRIVE board (BH) and the supply in the oil tank from another microscope. Afterwards the gun alignment readings were wrong, and the load current moved for some seconds after each HT ON.

**What we add from the drawings:**

- 70 V fits an older BJ board, where this supply stands on +15 V. A revision C board like Filipe's reaches about 48 to 53 V. *[S: 7, 17; C]*
- The filament has its own regulator on BH. For a filament to burn, that part must have failed too. *[S: 13, 14; I]*
- The bias resistors and their motors are in the tank, so another tank needs its own bias settings. That may explain the wrong readings. *[I]*
- **The regulator can fail in exactly this way.** Its [data sheet](https://www.ti.com/lit/ds/symlink/lm317hv.pdf) says that more than 60 V across it during a short circuit at the output can leave it shorted from input to output.

## Two JSM-5600LV with a bad high voltage cable

| Date, subject | What it says |
|---|---|
| 1 August to 21 September 2011, "SEM - filament heating current" | The current jumped between about 15 and 150 µA, then stayed too high, also with new filaments. **Cause: the high voltage cable, with a large crack in its insulating end** |
| 19 September 2014, "HT cable to replace" | Another owner looks for a new cable. No cause given |

Both are first-hand and about this model. Same archive as above. The numbers in the first one fit the **load current**, not the heating current. *[I]*

**Advice given there by service engineers** (second-hand for this model):

- The gun has no insulating gas. It is made of silicone rubber parts and a plastic core, with a little silicone grease on the rubber.
- Look for burn tracks. Bad vacuum in the gun can cause flashovers too, and those can damage the bias parts in the tank.
- For a JSM-5200, JEOL sold only the cable **together with the gun assembly**.
- Firms that repair X-ray cables can fit the old ends to a new cable. **Keep the old cable and its ends.**

**A test from another make** (Philips, 2010): with the cable out of the tank, HT stays on, so the cable or gun is at fault. **Do not try this here.** The open socket of the tank carries up to 30 kV.

## Load current: what is normal

| Source | Machine | Value |
|---|---|---|
| Manual, page 3-41 | **This one** | About 85 µA at 15 to 30 kV, [less at low kV](../Documents/manuals.md) |
| [Maintenance manual, pages 6-24 and 7-6](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:jsm-t220a-t330a-scanning-microscope-maintenance-instructions_ocr.pdf), JEOL | JSM-T330A, T220A | At 30 kV: **30 µA before the filament is heated,** 100 to 120 µA normal, 80 to 100 µA possible with an old filament. Below 100 µA the filament sits too deep or is too cold. Above 140 µA it needs another setting |
| [Filament guide of a Japanese university](http://www2.kanazawa-it.ac.jp/eco/filament.pdf), 26 January 2012 | JSM-5610, **nearly the same machine and program** | A screen picture shows 48 µA at 30 kV |
| [ETH Zürich manual](https://ethz.ch/content/dam/ethz/special-interest/erdw/geopetro/highpressure-dam/documents/SEM_manual_v2.0.2.pdf) | JSM-6390LA | 30 to 60 µA or more with tungsten |
| [Chapman 1999](https://web.archive.org/web/2010/http://www.geology.wisc.edu/~johnf/g777/ScanMicro/Chapman-Scanning-1999.pdf), a trainer for many makes | Japanese SEMs | Best at about 100 µA **above** the value with a cold filament |
| [Illinois Wesleyan University](https://www.iwu.edu/physics/sem.html), instructions for users | JSM-5800LV | About 25 µA at 25 kV **with a cold filament**, 70 to 100 µA when saturated |
| [University of New Mexico manual, 1999 to 2006](https://www.richmondscientific.com/wp-content/uploads/2022/07/SEM_Manual2006.pdf) ([copy](https://web.archive.org/web/2023/https://www.richmondscientific.com/wp-content/uploads/2022/07/SEM_Manual2006.pdf)) | JSM-5800LV | A sudden jump above 100 µA must be corrected, or the filament burns out |
| [JSM-T200 manual](https://richardandersson.net/wp-content/uploads/2015/02/FullManual_small.pdf), JEOL | JSM-T200 | Above 140 µA: thicker spacer, then a new filament |
| Mailing list, 14 July 2000 | JSM-5200 | 190 µA and no picture. A service engineer suspects a capacitor in the tank, or the cable |

**The cold filament values confirm our circuit reading.** We calculated about 1 µA per kV through the feedback resistor. *[[expected voltages](../Boards/BJ-high-voltage/HT-V1.21/5-expected-voltages.md#load-current)]* JEOL's own table gives 30 µA at 30 kV for the T330A, whose tank has the same 1000 MΩ. The JSM-5800LV shows 25 µA at 25 kV. It is still not measured on this machine.

**So take off 1 µA per kV to get what the filament really gives.** 85 µA at 30 kV is about 55 µA from the filament. *[C]*

**Do not aim for Chapman's 100 µA extra here.** At 30 kV that would be 130 µA, close to the 150 µA at which software 5.26 switches off. The manual of this machine says 85 µA.

The T330A values are read from a meter without a unit. The [repair log](https://wiki.fa-fo.de/equipment:jeol-t330a:start) gives 0.35 as 70 µA, so 1.0 is 200 µA. The resistors in the drawing give the same scale. *[C]* The T330A sounds an alarm at 0.75, which is **150 µA, the same limit as in software 5.26.**

**The jump on the JSM-5800LV.** The manual's cure is to turn the bias one or two steps and back. That writes the bias value again. Our simulation of the HT board shows a way to the same symptom: rarely, a kV change made while the filament value is moving leaves a wrong bias value in the hardware. The 5800 has other firmware, so this is only a likeness. *[I]*

## Filament and Wehnelt

| Source | What it says | Reliability |
|---|---|---|
| [JEOL, Wehnelt tool](https://www.jeol.co.jp/products/supplies/35_wehnelt_tool.html) (Japanese) | **The same Wehnelt and filament fit the JSM-T series, the JSM-5000 series and later small SEMs.** The Wehnelt is very hot just after a filament breaks | JEOL |
| JSM-T200 manual | Normal spacer 2.0 mm, 1.9 mm for high resolution. The tip must not stick out of the Wehnelt. A load current that changes when the filament is turned means a dirty Wehnelt or a whisker. Clean a discoloured insulator | JEOL, older model |
| [JEOL, A Guide to Scanning Microscope Observation](https://www.mse.ucr.edu/media/336/download) | Too much heat gives whiskers, an unsteady beam and a short life. In its diagram the life falls steeply above about 2800 K | JEOL, all SEMs |
| Illinois Wesleyan University | Manual saturation is kinder than the automatic one. Wait 30 minutes after fitting a cleaned Wehnelt. About 100 hours of life | First-hand, JSM-5800LV |
| [Caltech, JXA-733 manual](https://web.gps.caltech.edu/~chi/daf/Jeol733.pdf) | Too little bias makes the filament grow whiskers that arc to the Wehnelt. Then only cleaning helps | First-hand, JEOL microprobe |
| [Chapman 1999](https://web.archive.org/web/2010/http://www.geology.wisc.edu/~johnf/g777/ScanMicro/Chapman-Scanning-1999.pdf) | One 5 nm SEM: tip 0.16 mm behind the front of the Wehnelt gives its rated sharpness and about 45 hours of life, 0.28 mm gives 7.5 nm and 60 hours, 0.04 mm gives better than 4 nm and 15 hours | Published article, other machine |
| [Chapman, life of a filament](https://web.archive.org/web/20070504095201/http://www.emcourses.com:80/filaments.htm) | **Read the broken filament.** Thin along its whole length and a brown insulator: air leak at the gun. Blobs at the break: too hot, or bad luck. Dark blue insulator: run hot. Always keep two filaments of a good box, to test a doubtful new box | Trainer, all makes |
| [Filament guide for the JSM-5610](http://www2.kanazawa-it.ac.jp/eco/filament.pdf) (Japanese, 7 pages with photos) | Wait 30 to 60 minutes before venting. Three hexagon screws and one slotted screw hold the filament. A thin ring can fall out, and if it sits wrong the screws do not hold. A notch in the Wehnelt must meet a pin in the gun. The automatic setting gives a rougher picture | First-hand, **nearly the same machine** |
| Mailing list, 30 September 2005 | JSM-840A: life rose from under 30 to about 100 hours when users no longer set the filament themselves | First-hand |
| Mailing list, 10 February 2018 | On a JSM-5600 "Ready" comes while the vacuum is still in the high 10⁻⁴ Torr range. Waiting for a better vacuum, and 5 to 10 minutes of cooling before venting, did more for filament life than turning the filament down | First-hand, **same model** |
| [Agar AGA086](https://www.agarscientific.com/media/import/AGA086.pdf) | New filament: raise the current slowly over some minutes. High beam current means the tip is too close | Maker, FEI filaments |

**For this machine the manual comes first:** spacers of 2.0, 2.1 and 2.2 mm, factory 2.1 mm. See [manuals](../Documents/manuals.md).

The JSM-T200 values are useful because JEOL says that the parts are the same. Other makers' values are not.

## The oil tank and its failures

### JEOL's drawings of a similar tank

[Circuit diagrams JSM-T330A and T220A](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:t330a-t220a-scanning-microscope-circuit-diagrams.pdf) ([copy](https://web.archive.org/web/20260101200048/https://wiki.fa-fo.de/_media/equipment:jeol-t330a:t330a-t220a-scanning-microscope-circuit-diagrams.pdf)), JEOL, 70 pages, mostly 1981 to 1987. The high voltage supply PK00334 is sheet 18 (PDF page 20). It comes from the [T330A wiki](https://wiki.fa-fo.de/equipment:jeol-t330a:start) of a German hackerspace. **Another machine: use it to understand, never for pin numbers or values.**

| | JSM-T330A | [JSM-5600LV](../Boards/BJ-high-voltage/circuits.md#inside-the-oil-tank) |
|---|---|---|
| kV multiplier | 6 diodes, 6 × 750 pF 15 kV | The same |
| kV feedback | 2 × 500 MΩ | The same |
| Filter | 2 × 680 kΩ, 4 × 1000 pF 30 kV | The same |
| Across the filament | 2 × 82 Ω 5 W | The same |
| Filament filter | 4.7 µF, coil, 10 µF | The same |
| Spark protection of the feedback | Discharge tube V1 | Another type, added in revision A |
| Load current resistor | 100 kΩ | The same |
| What drives the filament transistors | Two windings of the **other** transformer (screen and detector) | The same, from the detector transformer |
| Gun bias | One 20 MΩ potentiometer, turned **by hand** | 5 and 25 MΩ, turned by motors |

**What this tells us**

- The odd filament drive is JEOL's habit, not a drawing error. In both machines **the filament dies when the detector supply dies.**
- Experience with the tanks of the T series can be used with care for the 5600.

**A bias fault in that T330A.** The end stops of the bias knob were loose, and the owners fear that they broke the potentiometer inside the oil by turning too far. Not proven, the tank was not opened. On the 5600 motors turn these parts, so a motor that does not stop could do the same harm. *[I]* See [bias motors](../Boards/BJ-high-voltage/HT-V1.21/3-troubleshooting.md).

**How they started it after transport.** For the first power-on they switched the kV generator off with its own switch and tested the panel and the lamps first. The BH board of the 5600 has no such switch: [its S1 to S3 must stay on AUTO](../Boards/BJ-high-voltage/circuits.md#bh-settings-that-must-not-be-touched).

**Photos of the tank of a JSM-5900** are in a [German forum](https://forum.mosfetkiller.de/viewtopic.php?t=64177), August 2019. They show a round steel tank with a clamp ring and boards beside and above it. Whether the tank of the 5600 looks the same is not known.

### Faults of other machines

**No repair report about the tank of a 5600 was found,** apart from the exchanged one [above](#a-jsm-5600lv-that-burnt-every-filament).

| Date | Machine | Fault | Cause |
|---|---|---|---|
| 27 March 2013 | Not named | Flashovers, unsteady beam | Broken nylon screws in the oil, so a diode sat too close to a ground plate |
| 24 November 1998 | ISI | Driver transistors blow again and again | Aged filter capacitors in the tank (2200 and 4700 pF, 0.1 µF) |
| 5 December 2002 | Not named | Filaments burn early | Probably oxidised **low voltage** plug on the tank. Better after it was moved a few times |
| 4 July 2018 | JSM-820 | Unsteady above 2.9 kV | Driver board suspected, not proven |
| 20 July 2013 | JSM-5800 | "L.C" error at HT ON after a move, even without a filament | Damage in the tank suspected. No answer found |
| 13 October 2010 | Philips CM30 | HT climbs, then drops out | New tank cured it |

All from the mailing list. Each is one person's report.

**Useful here:**

- **Clean plugs before suspecting the tank.** The plugs between BH and the tank are low voltage parts, but touch them only with the machine unplugged and discharged.
- **A move is a risk for the tank.** Advice for other JEOL machines is to take the tank out before transport and keep it upright.
- **Oil.** Service people name Shell Diala for tanks of other makes and say that good transformer oil will do. JEOL's own oil is not named anywhere, so **do not top up or mix.** Never run a tank with too little oil.
- After HT ON the high voltage needs about 45 minutes to settle in an oil-filled tank (July 2000, other make). Slow focus drift in that time is normal.

## First HT ON after years of storage

**No JEOL procedure was found.** This order puts together the sources and our own circuit knowledge. *[I]* It is for later: the vacuum, the ground wires and the cooling water come first.

**With the mains plug out**

1. Fit and check all [ground wires](../Hardware/grounding.md).
2. Look at the outside of the tank and the floor under it. Oil means stop.
3. Have the cable ends in the gun and the tank checked for cracks and burn tracks. **Only by someone trained in high voltage.**
4. If the tank was moved or tilted, let it stand upright for at least 24 hours, or 48 hours below 10 °C. [Transformer practice](https://zeeyielec.com/transformer-installation-commissioning-guide/), so that bubbles can rise. Not a JEOL figure.
5. Old capacitors: see [parts](parts-and-drawings.md#old-electrolytic-capacitors).

**Power on, HT off**

6. [Measure +39 V](../Boards/BJ-high-voltage/HT-V1.21/README.md#measure-39-v-before-the-first-ht-on). Go on only if it is right.
7. Pump for several hours, better overnight. Cleaned gun parts give off gas, and bad vacuum causes flashovers.

**First HT ON**

8. **Filament at 0,** automatic gun functions off, "switch HT on automatically" unticked. Lowest kV. Check the kV shown before pressing HT.
9. Load current should be steady, about 1 µA per kV.
10. Wait some minutes, then go up in small steps to the kV you need. X-ray tubes are [run in the same way](https://www.matsusada.com/support/terms/xray/conditioning.html) ([copy](http://web.archive.org/web/20250213122346/https://www.matsusada.com/support/terms/xray/conditioning.html)): steps of about 5 kV, 1 to 5 minutes each, longer after a long rest. If it flickers, go back one step and wait. There is no need to go to 30 kV on the first day.
11. **Jumping load current, clicking, or a value far above 1 µA per kV: HT OFF.** Look for the cause. Do not try again and again, because flashovers damage the bias parts.
12. Only then heat the filament, slowly.

**Someone must watch the load current all the time.** The HT board has [no limit of its own](../Boards/BJ-high-voltage/HT-V1.21/README.md), and only software 5.26 switches off by itself, at 150 µA.

## How to find the mailing list posts

The posts have no address of their own. Open the search page of the [Microscopy Listserver](http://www.microscopy.com/MicroscopyListserver/), choose the year, and search for the subject or for `5600LV`. The posts show names and addresses, so they are not repeated here.

## Still open

- Resistance and heating current of a new JEOL filament. JEOL's values were not found. A rough guide only: meters in videos of another 5600LV column on home-made supplies show [1.93 to 1.96 A at about 4 and 8 kV, and 1.38 to 1.44 A at 20 kV](owners-and-repairs.md#values-from-the-rebuild-videos). Nobody knows why it is lower at 20 kV, so **do not use these as a target.**
- The oil of the tank, and a source for a new cable. Nothing found for the 5600.
- Two articles in Microscopy Today on filament life (April 2003) and gun saturation (May 2010) could not be opened. Only their summaries were seen.
- Whether the "L.C" error of the JSM-5800 was ever explained.

## Downloaded files

In `Research/downloads/high-voltage/`, not in Git. The search results of the mailing list are there too, as `ml*.html`, `b_*.html` and `s_*.html`.

| File | SHA-256 | Source |
|---|---|---|
| `spilde5800.pdf` | `8cf93ed1490aae34e988e67a01f3eb6031663b483627aeac82c425b4c26467e0` | New Mexico manual, from the Internet Archive |
| `iwu.html` | `1d09c7f86dc378508d7687c0c4ab32d6c4213fd18d26fa070cd0c96e5d28bad4` | Illinois Wesleyan page |
| `ucr.pdf` | `9ff39da1bc95642ef75e8df7e44ab914fa631204e1480f1c9cd8d18930d64090` | JEOL guide |
| `jxa733.pdf` | `e47d0f823db923d039500ddab640051b9494ec689e33dacf2bdad4e02963cd26` | Caltech manual |
| `lm317hv.pdf` | `7b40ed327693118fb79b834179a116ea82ac67f2190a0a026e953f0b040be03b` | Texas Instruments |
| `aga086.pdf` | `19b555a1f0e83a209f39707ed80f7c853b6dfeb9f02f2e7d682276eb67873f57` | Agar |
| `jeol-wehnelt-tool.html` | `15276cbc51b8babf074390dc793ff3bf62c2c2411807342d3450b302c3cf856d` | JEOL |
| `../parts/jeol-t200-manual.pdf` | `6b25ceadec44544d53a6090fa5483c0f59888ee128310045aa320016e850c445` | JSM-T200 manual |
| `t330a-circuits.pdf` | `83025d21d83d512e3d62967964aea4dfc9ab9d9f3d714117dd0ab2d6abeccef8` | JSM-T330A circuit diagrams, 72 MB |
| `../low-vacuum/t330a-maint.pdf` | `773c82a2c01458b5abfeabcdd28f551f1ee5437bd5a8381121d1301fdfb10a0d` | JSM-T330A maintenance manual |
| `t330a.html` | `8ca361e907d8d156eb3df1d473cadfe7470d41a585b38834afb7468d3bf7f3cc` | T330A repair log |
| `kit-filament.pdf` | `7742edc697759f79d4e7e78b7d60a10ad5daf01e936ec46ecbca9f49c16383a8` | Filament guide, JSM-5610 |
| `kit-jsm5610.pdf` | `8c774a7faf533de1fb9edda0b0855542bb32396f73c79a953f904929c7a47ac1` | User guide, JSM-5610, same university |
| `chapman1999.pdf` | `b0d3dccd4c27e2f0e7e139251f3dc5850732e974d5c9e7213d52ccb9619da432` | Chapman 1999, from the Internet Archive |
| `pt-filaments.htm` | `fe88eb20bb5a89ade4f805ef7ea753d6e1b961199162945fcd43a2278c98c822` | Chapman, life of a filament, from the Internet Archive |
| `j6390.pdf` | `57937f86aedad5e76d0c07c64aa1b6be08deea3b553bdebbdff92d4f6b62b598` | ETH Zürich manual |
| `mats-cond.html` | `bfce0460de41ed2fb1796869e335e473fcd3481d769b72383f3b3742c98581fe` | Matsusada, from the Internet Archive |
