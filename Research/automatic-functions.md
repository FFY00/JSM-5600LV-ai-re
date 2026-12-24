# Automatic functions: patents, height sensor, converters

What the web says about automatic focus, stigmator, contrast, gun alignment and filament, compared with [the V50-AUTO program](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md). Searched on 2026-12-23, and again on 2026-12-24 with other search engines. Nothing here was measured on a microscope.

**In short**

1. **JEOL's own patents describe most of what the program does,** and name its weak points. Practical rules follow from them, see below.
2. **The height sensor is a potentiometer on 2 V.** This came from our drawings, not from the web. [Voltages for each height](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-height-sensor-is-a-potentiometer).
3. **The A/D converter MP8775 (CD U58) has two likely replacements:** the MP8776 with the same pins, or a TLC5510A on an adapter.
4. **When this chip dies, Z shows 0 and all automatic functions stop being useful.** It happened on a JSM-5610LV. [Report](#owner-reports)
5. **A JEOL patent of 1988 explains the filament rule:** start with too much heating, then go down until the beam loses a set part of its strength.
6. **The manual of the JSM-6360 describes the same gun alignment as our program,** and gives load currents to aim for. [See the table](#guides-from-laboratories-and-jeol)
7. No source explains the stop after five falling scores, or the gain steps of the backscatter amplifier.

## JEOL's patents

About 67 patents of JEOL were found in the first search. The database of the Japanese patent office (J-PlatPat) then listed about 250 more or less close ones. The abstracts of 58 of them were read, and the closest in full, in machine translation. A patent shows what JEOL knew, **not that this microscope works that way.** The column on the right is our comparison with the program *[I where it gives a reason]*.

| Patent | Filed | What it says | Compared with V1.24 and V2.05 |
|---|---|---|---|
| [US5130540A](https://patents.google.com/patent/US5130540A/en) and [JPH0475242A](https://patents.google.com/patent/JPH0475242A/en) | 1990 | Search with a small, fast coil without iron near the objective, because the objective is slow. Then move the objective by the same amount, set the coil to zero, wait, and repeat until the rest is small. Reasons: the objective has hysteresis, and a coil left with a large current distorts the picture, because it is not exactly on the axis. Lens currents for each distance come from a table | **The same method.** The fast coil is AFC (CE7, CF3). The program returns it to the middle and keeps a table of expected settings for each distance. So **a coil that is not centred after focus is a sign of trouble** |
| [JPH1173903A](https://patents.google.com/patent/JPH1173903A/en) | 1997 | Describes the same coil method as the usual one. Weakness: flat areas in the picture dilute the result | Still the usual method when the JSM-5600 appeared. The program does not choose a part of the picture |
| [JP3202857B2](https://patents.google.com/patent/JP3202857B2/en) | 1993 | Names three beam paths in use for focus: the full raster, circles, and a **figure eight**. The eight needs little current and time, but can miss a detail that lies off its path. Circles hardly change over a round hole in the centre. Proposes a mix of two lines, two ellipses and a circle | [U65 and U75](../Boards/CD-electron-optics/U65/README.md) hold figure eights and a denser 4:3 curve. **The proposed mix is not in them** |
| [US5313062A](https://patents.google.com/patent/US5313062A/en) | 1992 | With astigmatism there are two sharp settings, one for each line direction. The right one is in the middle | **The program does not do this.** It takes the highest score, so with wrong stigmators [it stops at one of the two](../Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md) |
| [JPS63200444A](https://patents.google.com/patent/JPS63200444A/en) | 1987 | Try combinations of the two stigmator currents. Out of focus, there are two best combinations, on opposite sides of the right one. Scan in two directions and take the middle | The program also tries a grid of combinations, but takes the single best one. **So a stigmator run out of focus can end on one of the two wrong points** |
| [JPH04328234A](https://patents.google.com/patent/JPH04328234A/en) | 1991 | Usual contrast and brightness: from the highest and lowest signal and their middle. Weakness: a bit of dust or a very bright spot spoils it. Proposes histograms | The program uses the usual way: swing and average, no histogram |
| [JPS567338A](https://patents.google.com/patent/JPS567338A/en) | 1979 | Align the axis by a search for the highest beam current | Same aim. The program walks through a fixed grid instead |
| **[JPH01183045A](https://patents.google.com/patent/JPH01183045A/en)** | 1988 | **Gun tilt and filament.** First heat the filament above saturation, because only then has the beam one clear peak. Set the condenser a little stronger. Search the tilt on a coarse grid, then on finer ones around the best point. Then lower the heating in steps, wait after each, and stop when the beam falls below a set part of its first value | **The same order and the same rule.** Filament C8 first, tilt on 16 × 16 points, then finer, then [the filament downwards until a fifth is lost](../Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md#filament). The patent measures the beam in a cup, the program uses the brightness of the picture |
| **[JPH06223765A](https://patents.google.com/patent/JPH06223765A/en)** | 1993, JEOL and JEOL Technics | Filament by the brightness of the picture. **Align tilt and shift first.** With a badly aligned gun the picture gets darker again above saturation, and the result is wrong. More repeatable with the picture out of focus. Lower heating is good enough below about ×5,000 and saves the filament | Same signal and same order: tilt, shift, filament. **The command 41A1, and everything on a PC set to `JSM-5610`, does [the filament alone](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-model-name-in-the-pc-decides).** Then align the gun by hand first. In our simulation such a gun left the filament [almost at the highest value](../Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md#filament) |
| [JPH09231930A](https://patents.google.com/patent/JPH09231930A/en) | 1996 | Filament by the emission current instead, from the ratio between two steps. Needs no aligned gun | Not used by this program. An idea for our own software, because the PC receives the load current *[I]* |
| [JPH08264147A](https://patents.google.com/patent/JPH08264147A/en) and [JPH113676A](https://patents.google.com/patent/JPH113676A/en) | 1995, 1997 | Describe the search with the small coil from + to −, then the objective, then once more. **If the axis of the objective is off, the picture moves during the search** and each step sees another place. This spoils the result | The same method. The program does nothing against it. **So centre the objective aperture with the wobbler before you trust automatic focus** |
| [JPH09115472A](https://patents.google.com/patent/JPH09115472A/en) and [JPH04264341A](https://patents.google.com/patent/JPH04264341A/en) | 1995, 1991 | The gain of a photomultiplier differs twofold and more between two tubes of one type. So measure the tube at two voltages first, or raise its voltage until the signal reaches a mark | The program knows nothing of the tube. It tries in steps, so another tube costs time, not accuracy *[I]* |
| [JPS63193451A](https://patents.google.com/patent/JPS63193451A/en), [JPH0831364A](https://patents.google.com/patent/JPH0831364A/en), [JPH04237939A](https://patents.google.com/patent/JPH04237939A/en), [JPH10162761A](https://patents.google.com/patent/JPH10162761A/en) | 1987 to 1996 | A noisy picture needs more passes, a slower beam, or single lines | [Same weak point as in our tests](../Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md#full-search-objective). The program does not measure the noise |
| [JPH01283757A](https://patents.google.com/patent/JPH01283757A/en) | 1988 | If no point of the coarse search rises above the noise, repeat it with steps half and a quarter as wide | The program does not. It stops after five falling scores |
| [JPH11297253A](https://patents.google.com/patent/JPH11297253A/en) | 1998 | Compares the height from the sensor with the height from automatic focus, and moves the stage by the difference | Only the comparison is related: the program uses both values to choose [how wide it searches](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md) |
| [JPS5914222B2](https://patents.google.com/patent/JPS5914222B2/en) and [JPS6166353A](https://patents.google.com/patent/JPS6166353A/en) | 1979, 1984 | Correct magnification for kV and distance. Correct eddy currents in fast scans | Subject of [EOS](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md) and [scan](lens-and-scan.md) |
| [JPS5443458A](https://patents.google.com/patent/JPS5443458A/en) | 1977 | Automatic focus always runs at one fixed scan speed. Afterwards the speed chosen by the user returns | Related: the program uses its own scan, whatever speed the PC has set. Abstract only |
| [US4199681A](https://patents.google.com/patent/US4199681A/en) | 1977 | First version with an extra coil. The 1990 patent names its limits | Ancestor |

### Rules for the user

- **Focus, stigmator, focus.** Each function assumes that the other is about right.
- **Choose a place with detail in many directions near the centre.** Avoid one straight edge, a round hole exactly in the centre, or a flat area with one small detail.
- **Move dust and very bright spots out of the picture before contrast (ACB).**
- **Focus at a magnification where the detail fills the picture.**
- **Centre the objective aperture first,** with the wobbler. Do not move the picture, change the kV or reset the lenses while it runs, nor for 2 seconds after: [EOS can hang, and HT OFF from the PC then fails](../Boards/CD-electron-optics/EOS-V1.34/2-operation.md).
- **Before an automatic filament setting without gun alignment, make the picture as bright as possible with tilt and shift.**

*[I, from the patents and from our tests of the program]*

## Papers

| Source | What it says | For us |
|---|---|---|
| [Erasmus and Smith, 1982](https://onlinelibrary.wiley.com/doi/abs/10.1111/j.1365-2818.1982.tb00412.x) | Automatic focus and stigmator with a computer and a picture memory, for noisy pictures | Abstract only. Needs a stored picture, which this program does not have |
| [Ong, Phang and Thong, part III, 1998](https://onlinelibrary.wiley.com/doi/10.1002/sca.1998.4950200501) | A method for any sample, made more robust against noise | Abstract only. An idea for our own software on captured pictures |
| The same authors, [part I, 1997](https://doi.org/10.1002/sca.4950190805), and [part II, 1998](https://doi.org/10.1002/sca.1998.4950200406) | The method itself, and how it compares pictures | Titles and database entries only |
| [Raster methods for defocus and astigmatism, 1981](https://doi.org/10.1016/s0304-3991(81)80226-4), [book chapter on automatic focus and stigmator, 1985](https://doi.org/10.1007/978-3-642-70638-7_59) | Earlier work on the same subject | Titles only, behind a paywall |
| [Automatic gun alignment with a graphics card, 2014](https://doi.org/10.1017/s1431927614001950), [automatic correction of the gun alignment, 2017](https://doi.org/10.1504/ijnm.2017.087537) | Other ways to the same aim as command 41x1 | Titles only |

## Guides from laboratories and JEOL

| Source | What it says | Compared |
|---|---|---|
| [Kumamoto University, JSM-5600, August 2005](https://www.msre.kumamoto-u.ac.jp/wp/wp-content/uploads/2021/08/sem_jsm5600.pdf), Japanese | On their machine auto focus also runs contrast, and auto stigmator runs focus, stigmator and contrast. Specimen level with the holder: in focus at about 20 mm. **Exactly this model** | Fits the [chain bits of 55xx](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md). They are OFF by default, so that laboratory had switched them on *[I]* |
| [NBI Copenhagen, JSM-7800F](https://wiki.nbi.ku.dk/cleanroom/JEOL_7800F) | ACB can fail if the picture is black, white or far out of focus. Set it roughly by hand first | Another model, same advice as our tests. Read in search results only |
| [ETH Zürich, JSM-6390LA, 2021](https://ethz.ch/content/dam/ethz/special-interest/erdw/geopetro/highpressure-dam/documents/SEM_manual_v1.4.pdf) and [2022](https://ethz.ch/content/dam/ethz/special-interest/erdw/geopetro/highpressure-dam/documents/SEM_manual_v2.0.2.pdf), [MyScope](https://myscope.training/SEM_Filament_saturation) | With rising heat the filament shows a false peak before true saturation, because another part of it gets hot before the tip | The program comes from above. [When that helps and when not](../Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md#filament). MyScope read in search results only |
| [Olin College, JSM-6060LV](http://faculty.olin.edu/~jstolk/matsci/Operating%20Instructions/SEM%20operating%20instructions.pdf) | Order: focus, contrast, stigmator | A relative |
| **[JEOL, instruction manual of the JSM-6360/6360LV, 2003](https://www.microscopia.ufmg.br/wp-content/uploads/JEOL-60-series.pdf)**, 156 scanned pages, kept by a Brazilian university | See below | **The next model, with almost the same program** |

**What the JSM-6360 manual says about the automatic functions,** and what our program does:

| Manual of the 6360 | Our program |
|---|---|
| Full Auto sets 30 kV for the gun alignment. Semi Auto stays at the present voltage, but uses 5 kV when it is lower. Then the old voltage returns (3-30) | **Exactly the same,** [6A00 and 6A01](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#which-kv-it-uses) |
| Automatic filament and automatic tilt and shift alone: the 5 kV rule as well (3-29, 3-30) | The same, 41A1 and 41B1 |
| Gun alignment only in high vacuum, and not with the backscatter signal (3-30) | The program does not check either *[I]* |
| Focus may run contrast too. Stigmator may run contrast and focus too (3-16) | The same bits in 55xx |
| If the specimen stands above the holder, type in its height, 0 to 43 mm. **Automatic focus then takes less time** (3-16) | Fits: with the right height [the search is short](../Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md) *[I]* |
| If an automatic function does not start: HT must be ON. If there is no picture: select the SEI signal (4-52 to 4-55) | The PC decides this, not our program |

**Load current to aim for with Set Bias (4-23):** 85 µA at 15 to 30 kV, 75 at 10 kV, 60 at 5 kV, 50 at 2.5 and 3 kV, 45 at 1.5 and 2 kV, 40 at 1 kV. **These are values of the 6360,** with its own gun and supply. For ours use [the pages of the high voltage board](../Boards/BJ-high-voltage/HT-V1.21/README.md).

## Owner reports

- 1997 to 2020 of the Microscopy mailing list has **one** message about automatic functions of a JEOL: in 2013 the owner of a T330A found focus and stigmator unreliable on gold on carbon with low contrast. No answer is in the archive we have. *[First-hand, another model]*
- A JSM-6400 whose gun alignment kept failing was helped for a time by reseating its boards: [our parts page](parts-and-drawings.md).
- **JSM-5610LV with a dead MP8775, 2008.** Z showed 0 all the time, and automatic focus, contrast and stigmator did not work. A new MP8775AN cured it. *[Li and Yang, "Daily Maintenance and Familiar Faults Clearance of JSM-5610LV", 2008, vol. 14 no. 2, pages 125 and 126, fault 4. Copy and machine translation in [this folder](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/). First-hand, **our family of microscope**]*
  - The paper puts the chip on the EOS board. On our drawings it is **U58 on the CD board**, read by the V50 and not by EOS *[S: sheet 22]*.
  - **Our program would not refuse the functions.** With U58 stuck, all three run for 5 to 14 seconds and report "finished", but the settings they leave are wrong *[E: `dead_converter`, V1.24 and V2.05]*. Z shows 0 when the chip is stuck at 00 or FF, as in the paper. "Does not work" in the paper therefore means useless results, or another program version *[I]*. [What to check](../Boards/CD-electron-optics/V50-AUTO-V2.05/3-troubleshooting.md).
- **JSM-5600LV, 14 years in use, paper of 2013.** Its authors saturate the filament by hand and use the automatic function rarely, to spare the filament. No picture after a change of sample: they press ACB first, because the new sample has another height. *[First-hand, exactly this model]* [All six faults](owners-and-repairs.md#six-faults-of-a-jsm-5600lv-in-14-years)
  - This fits the program: each automatic run first heats the filament to C8, above saturation, and [can leave it too high](../Boards/CD-electron-optics/V50-AUTO-V2.05/6-algorithms.md#filament) *[I]*.
- Nothing else was found for the 5000 and 6000 series. [What was searched](not-found.md).

## Height sensor

The drawing calls it VR1, EWS-L7. **No source knows EWS-L7,** and no owner or manual describes a fault of it.

The scale of 55 mm fits a common kind of part. [Midori's LP-50F](https://www.midori.co.jp/products/potentiometer/linear_sensor/green_pot/lp-50f), a Japanese linear potentiometer, has 55 mm of mechanical and 50 mm of electrical travel, with 1 to 10 kΩ. **This is only an example of what exists. That JEOL used it is not known.** Read in search results only.

**For a replacement:** three wires, linear, travel to match the old one, 1 to 10 kΩ. The input takes 1 MΩ, so the value hardly matters *[C]*. Measure the old part and its mounting first, then [adjust the offset](../Boards/CD-electron-optics/V50-AUTO-V2.05/2-auto-functions.md#the-height-sensor-is-a-potentiometer).

## Converters on the CD board

| Part | Job | Replacement |
|---|---|---|
| **MP8775**, U58 | A/D converter for video and height | **[MP8776AN, same pins](fis-and-imaging.md#picture-converter-mp8775),** or a TLC5510A on an adapter. Neither was tested |
| TLC7528, U59 and U74 | Offset and gain, scan pattern | [Still made by Texas Instruments](https://www.ti.com/product/TLC7528), see [logic chips](logic-chips.md) |

There is no separate sampling chip. The converter samples by itself.

### MP8775 to TLC5510A

The pins of the MP8775 on sheet 22 have **the same order** as those of the [TLC5510A](https://www.ti.com/lit/ds/symlink/tlc5510.pdf) and [ADC1175](https://www.ti.com/lit/ds/symlink/adc1175.pdf). Four are missing: output enable, two supply pins and one ground. *[S: sheet 22; data sheets]*

| Signal | MP8775, 20 pins | TLC5510A, 24 pins |
|---|---|---|
| Output enable | – | 1, to ground |
| Digital ground | 1, 20 | 2, 24 |
| D0 to D7 | 2 to 9 | 3 to 10 |
| +5 V digital | 10, 12 | 11, 13 |
| Clock | 11 | 12 |
| +5 V analogue | 15 | 14, 15, 18 |
| Upper reference, its helper | 14, 13 | 17, 16 |
| Input | 16 | 19 |
| Analogue ground | 17 | 20, 21 |
| Lower reference, its helper | 19, 18 | 23, 22 |

- **Take the version with the A.** It accepts 2 to 4 V as upper reference. The board gives 2.5 V for video and 3.0 V for the height sensor *[C]*. The plain TLC5510 is made for its internal 2 V range.
- **The ADC1175 is second choice.** It allows 2.8 V between the references, less than the 3.0 V used for the height.
- **The timing matches:** both give the result 2.5 clocks after the sample. *[[MP8775 data sheet](https://radio-hobby.org/uploads/datasheet/67/mp87/mp8775.pdf)]*
- **The chip on CD is an MP8775AN,** a 20-pin DIP. *[P]*
- Do not order "MP8775" by number alone. [Another maker's voltage regulator](parts-and-drawings.md) has the same one.

## Backscatter detector and video levels

- JEOL's [glossary](https://www.jeol.com/words/emterms/20121023.083357.php) explains the sum of the segments (COMPO), the difference (TOPO) and the shadow picture. This agrees with our pages.
- [JP3154827B2](https://patents.google.com/patent/JP3154827B2/ja), JEOL, 1992: a silicon detector with several segments and an extra one at a low angle, whose signal is added for a picture with depth. It fits the shadow element of our detector. Read in search results only.
- **No source gives the relay gains, the bandwidth or a normal video level.** Our [calculated values](../Boards/CD-electron-optics/V50-AUTO-V2.05/1-hardware.md) remain the best ones.

## Files

In `Research/downloads/automatic-functions/`, not in the repository. About 125 patent pages from Google Patents are in `patents/`, named by number. The 65 pages of the second search are in `patents2/`.

| File | Source | SHA-256 |
|---|---|---|
| `datasheets/tlc5510.pdf` | Texas Instruments, link above | `342cbda59fa98fd6518b2f598953abf55b2691dd5d040a5a9aea1a0b7ffab9b6` |
| `datasheets/adc1175.pdf` | Texas Instruments, link above | `484bed242a8252f91a130b7b0a1d133d366fcc1c64e2a0f2179a06253d77b8bc` |
| `datasheets/tlc7528.pdf` | [Texas Instruments](https://www.ti.com/lit/ds/symlink/tlc7528.pdf) | `a63eafac7c33fe9519a87a6e0aa8dce6adb3aaa4b97d54e606d9d3e8a555a830` |
| `manuals/g1.pdf` | Kumamoto University, link above | `b47139a88734caa7b84247bf768cd1a54ed13a4fc6db74b18fd21ce65cf1b263` |
| `manuals/g2.pdf` | Olin College, link above | `2e61b8efd33d0f886eba4ab7e7c8b1f6ef071597fba20e454a4aeac24e850034` |
| `round2/eth-6390-v1.4.pdf` | ETH Zürich, link above | `b800d11ffd93dc49197104caafcfa6ed3b1fbadfb33a5d643ac706888d19246a` |
| `round2/eth-6390-v2.0.2.pdf` | ETH Zürich, link above | `57937f86aedad5e76d0c07c64aa1b6be08deea3b553bdebbdff92d4f6b62b598` |
| `round2/jeol-60-series.pdf` | JEOL, link above | `910f837a89a5c47932fc8d6a31f98753bedbddf30a69e8db0bba3764c4751186` |

## Where the second search looked

J-PlatPat gave the patents, Google in the browser the 6360 manual and the MP8776, DuckDuckGo the data sheet of the MP8775. **The built-in search tool had shown none of these.** Crossref and OpenAlex gave the papers. Arquivo.pt, the Internet Archive's file search and a Chinese web search gave nothing on automatic functions. Espacenet, WIPO, J-GLOBAL and FreePatentsOnline refuse automatic reading.

Later rounds with Qwant, Baidu, Naver, Seznam, Marginalia, Europe PMC, J-STAGE, Zenodo, OSTI, OpenAlex and J-PlatPat again gave only the false peak, one more patent and the papers on gun alignment.
