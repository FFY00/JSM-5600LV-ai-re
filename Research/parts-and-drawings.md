# Parts, spares and missing drawings

What the web says about the parts on the supply, relay, lens, scan, detector and high voltage boards. Searched on 2026-12-23, and again on 2026-12-24 with other search engines. Rules and columns as in the [README](README.md).

**Results that change something here:**

| Finding | Effect |
|---|---|
| GT-22001V is a noise filter | NF1 and NF2 are confirmed as filters. [NB1 is the only breaker in the main unit](../Boards/AA-power-supply/1-distribution.md#mains-path) |
| A PA45 drives from pin 8 and senses current at pin 1 | [Sheet 18 is right, sheet 34 has the two names swapped](../Boards/CF-scan-drive/README.md#the-power-amplifiers) |
| A 24 V HE2 coil has 300 Ω | The coil of RY1 behind R53 should read [about 18.8 V](../Hardware/power-on-and-interlocks.md#chain-1-pumps-and-valves) |
| The LDA supplies ended on 2022-11-18, with named successors | [Supplies](#switching-supplies) |
| HC4DP should be the solder version of HC4D. A 120 V AC coil may not pull in on 100 V | [Buy only the 100 V AC coil](#other-relays) |
| Three older JEOLs, the T200, T330A and JSM-5200, all have 8 A for the diffusion pump | [Supports the 8 A of the drawing for F2](#fuses-f2-f3-f7-and-f9), no proof |
| The makers of the pump thermostat TH2 and of the bias motors are found | [Matsuo and Tsukasa](#thermostat-th2-and-the-bias-motors). A new TH2 should have the contact for small currents |
| JEOL's drawings of the JSM-5200 are open | [What carries over](#jeols-circuit-diagrams-of-the-jsm-5200) |
| Murata is ending the filter block BNX002-11 too | [Last orders by 2027-09-30](#converters-and-filters) |

**Still open:** the true values of [F2, F3, F7 and F9](#fuses-f2-f3-f7-and-f9), and the [missing drawings](#missing-drawings).

Searched in English, Japanese, German, French, Italian, Russian, Chinese and Korean, and in the Internet Archive. **The search of 2026-12-23 ended after two rounds in a row without anything new.** On 2026-12-24 it was repeated with DuckDuckGo, Bing, Ecosia, Naver, Seznam, Right Dao, GitHub and the Internet Archive's own search. That found the JSM-5200 drawings and the two makers. Brave, Yandex, Mojeek, Baidu and Sogou asked for a robot check and were not used. Ecosia did so after one search. Startpage was not tried in the browser.

## Mains filter GT-22001V

| Item | |
|---|---|
| Link | [Data sheet, copy at ChipDip](https://static.chipdip.ru/lib/419/DOC012419836.pdf) |
| Who and when | KEMET, 2020-12-02 |
| What it says | Single-phase noise filter in a metal box, 250 V AC, 20 A, screw terminals, at most 0.5 mA leakage at 250 V, 285 g. Not rated for DC |
| Reliability | Data sheet |
| Fits this machine? | Same part number as NF1 and NF2, and NF1 in the LV box |
| Answers | Filter or breaker: filter |

[DigiKey](https://www.digikey.at/en/products/detail/kemet/GT-22001V/9655744) calls it obsolete. Other sellers still list it.

## Relay HE2

| Item | |
|---|---|
| Link | [Data sheet, copy at RS](https://assets.rs-online.com/v1698859677/Datasheets/7f48d4d9c23dc8e163de8e654a1fc276.pdf), [older copy at Farnell](https://www.farnell.com/datasheets/69057.pdf), [product page](https://industry.panasonic.com/global/en/products/control/relay/power/number/ahe2212) |
| Who and when | Panasonic. Dates not noted |
| What it says | Coils: 12 V DC 75 Ω, 160 mA. 24 V DC 300 Ω, 80 mA. Both ±10%. Pulls in at 70% of the voltage or less, drops out at 10% or more. Contacts 25 A at 277 V AC for the two-contact type |
| Reliability | Data sheet, of the later series HE2aN. The drawings say only HE2, so the fitted part can differ a little |
| Fits this machine? | RY1 to RY5 in the main unit and in the LV box |
| Answers | Coil voltage of RY1 behind R53, coil value of RY3 in the LV box |

Calculated from it: *[C]*

- **RY1 in the main unit:** 24 V × 300 / (300 + 82) = 18.8 V, 63 mA. R53 turns 0.32 W into heat. That is little for a 3 W part. A shorted coil would give 7 W, more than it can stand.
- **Margin:** the relay may need up to 16.8 V. The +24 V must then be at least 21.4 V. A weak PS1 can stop the pumps while the valves still work.
- **PS5:** the coils of RY2, RY3 and RY4 take 0.48 A together. PS5 gives 0.9 A.

## Other relays

| Part | Finding | Source |
|---|---|---|
| HC4D, 100 V AC | Four changeover contacts, 3 A at 250 V AC, each doubled so that small currents work too. HP in the order code means pins for a circuit board, so HC4DP should be HC4D-HP *[I]*. A 100 V AC coil (100/110) is in the older catalogue, but no longer in the newer one | Catalogues: [NAIS, older, copy at 100Y](https://www.100y.com.tw/pdf_file/NAIS_HC.pdf), [Panasonic, newer, copy at RS](https://assets.rs-online.com/v1698859684/Datasheets/07cba500749934f581299aeed8462b05.pdf) |
| The same | Discontinued, no successor named | [Product page](https://industry.panasonic.com/global/en/products/control/relay/general/number/ap4344k), not a data sheet |
| H3Y-2, 24 V DC | 5 A at 250 V AC. Works from 85 to 110% of 24 V, takes 0.9 W. Each timer has one fixed range. For 3 s: the 5 s type (0.2 to 5 s) or the 10 s type (0.5 to 10 s). Pins as on Omron's MY relay | [Omron data sheet, copy at a dealer](https://codienhaiau.com/wp-content/uploads/2019/06/Catalog-timer-omron-h3y.pdf) |
| The same | One distributor calls it discontinued and names H3YN-2 DC24. **For that H3YN-2**, not for the old part, it gives 0.1 s to 10 min and 5 A. Check the socket wiring and set 3 s | Shop listings, not data sheets: [OnlineComponents](https://www.onlinecomponents.com/en/productdetail/omron-automation/h3y2dc2460s-44310286.html), [DigiKey](https://www.digikey.ca/en/products/detail/omron-automation-and-safety/H3YN-2-DC24/1812826) |
| AQZ202 | 60 V, 3 A. Closed: 0.11 Ω typical, 0.18 Ω at most. Still in the May 2026 catalogue | [Data sheet](https://www.tti.com/content/dam/tti-commons/supplier/panasonic/ecom/panasonic-aqz-series-datasheet.pdf) |

**Do not fit an HC4D with a 120 V AC coil.** By the catalogue it may need up to 96 V to pull in. The microscope allows its 100 V supply to fall to 90 V. The key would then not hold.

**Do not fit AQZ202G in place of AQZ202 without a check.** It has only 0.015 Ω. The lowest range on CF uses a sense resistor of 1.1 Ω, so the missing 0.1 Ω could change the picture size there. *[I]*

## Power amplifier PA45

| Item | |
|---|---|
| Link | [Data sheet, revision B, Internet Archive](http://web.archive.org/web/20020527095052/http://eportal.apexmicrotech.com:80/mainsite/pdf/power_op_amps/pa45.pdf?guid=&item_id=&f_page=), [failure rate estimate](http://web.archive.org/web/20030822124504/http://eportal.apexmicrotech.com:80/mainsite/pdf/pa45_217fn2.pdf), [product page of 2001](http://web.archive.org/web/20011006121546/http://www.apexmicrotech.com:80/products/pages/op_amps/pa45.html), [application notes](https://hallaweb.jlab.org/tech/Detectors/public_html/manuals/chip_specs/A-L/apex/apex_appnotes.pdf) with a PA45 deflection circuit |
| Who and when | Apex Microtechnology. Data sheet of February 1998, estimate of June 2000, page of October 2001, notes undated |
| What it says | 150 V in total, 5 A, 85 W, 27 V/µs, 8-pin TO-3, meant for magnetic deflection. **Already "no longer supported for design-in" in 2001.** In the circuit, the current limit resistor goes from pin 8 to pin 1, and the coil hangs on pin 1. Supplies on 3 and 6, + input 4, − input 5, compensation 2 and 7. Takes 30 mA at rest, 50 mA at most. Limits the current when 0.83 V stand between pins 8 and 1 |
| Reliability | Maker's documents |
| Fits this machine? | U1 and U2 on the scan drive board, same pins |
| Answers | Pins 1 and 8. [Current limit on our board](../Boards/CF-scan-drive/README.md#the-power-amplifiers) |

Handling, from the data sheet:

- **The can contains beryllium oxide. Never open, grind, crush or overheat it.**
- It is a MOSFET part, so static electricity can kill it. Use a wrist strap.
- The can is insulated from the circuit. Soft, compressible insulating washers or a wrong screw torque can break it.

The [maker's page](https://www.apexanalog.com/) no longer has a PA45 sheet. No replacement was found.

## Other amplifiers and transistors

| Part | Finding | Source, reliability |
|---|---|---|
| TA7272P | Dual, supply up to ±18 V, 1.2 A peak, 12.5 W, built-in current limit. At ±15 V and 0.3 A the output reaches about ±12 V. Pins: 1 and 9 current sense, 2 and 8 outputs, 5 minus, 10 plus | [Toshiba data sheet, 2001-08-27](https://www.rcscomponents.kiev.ua/datasheets/toshiba_ta7272p.pdf). No drop-in replacement found |
| 2SK405 | N-channel, 160 V, 8 A, 100 W, 2 S. Discontinued. Sold in gate voltage grades O and Y. **Fakes are reported** | [Extract](https://datasheet4u.com/datasheet/Toshiba/2SK405-1535540), [parts page](https://www.datasheets360.com/part/detail/2sk405/2899426327635457715/), [seller](https://sansui-vintage.com/product/toshiba-2sk405-k405-plus-2sj115-j115-for-sansui-highend/). The gate threshold was not found |
| 2SC4467 | NPN, 120 V, 8 A, 80 W, gain 50 to 180 at 3 A. Grades O, P, Y | [Inchange data sheet](https://mantech.co.za/datasheets/products/2SC4467-181127A.pdf), a second maker. [DigiKey](https://www.digikey.ch/en/products/detail/sanken/2SC4467/3929397): active, not stocked |
| 2SD718 | NPN, 120 V, 8 A, 80 W, gain 55 to 160 at 1 A. Grades R and O. **The same ratings as 2SC4467,** which JEOL fitted later | [Inchange data sheet](https://mantech.co.za/datasheets/products/2SD718-IC-2Y.pdf), a second maker. Toshiba's own sheet was not found. Listings of other makers give other voltages, so read the sheet of the part you buy. A [DigiKey forum answer](https://forum.digikey.com/t/alternates-for-toshiba-transistors-2sb688-and-2sd718/5040) suggests 2SC5200N |
| 2SD381 | NPN, 1.5 A. Obsolete. Voltage 120 V or 130 V, depending on the source | [Octopart](https://octopart.com/part/nec/2SD381), a parts listing, not a data sheet |
| PST518A | Reset chip, trips at 4.2 ± 0.2 V, open collector, TO-92. PST518B trips at 4.4 V | [Electrelic](https://electrelic.com/electrelic/node/1001), a hobby page that lists the maker's data sheet |

## Converters and filters

| Part | Finding | Source |
|---|---|---|
| ADV478 | Obsolete. The maker calls ADV471 pin and software compatible | [Analog Devices](https://www.analog.com/en/products/adv478.html) |
| AD602 | Versions with lead ended in 2015. Order the lead-free ones, ending in Z | [Notice](https://www.analog.com/media/en/PCN/ADI_PDN_14_0014_Rev_-_Form.pdf) |
| DAC8248 | DAC8248FP is obsolete. DAC8248FPZ is named as the direct substitute | [DigiKey](https://www.digikey.com/en/products/detail/analog-devices-inc/DAC8248FP/612599), listing |
| DAC8248, data | Two 12-bit converters, loaded in two bytes, one supply of 5 to 15 V, 24 pins | [Data sheet, copy at ChipDip](https://static.chipdip.ru/lib/026/DOC020026698.pdf) |
| MP8775 | An 8-bit, 20 MSPS **analog to digital** converter by Exar. [The MP8776 is its successor with the same pins](fis-and-imaging.md#picture-converter-mp8775), not tried. **Beware:** Monolithic Power sells a voltage regulator under the same number | [Data sheet](https://radio-hobby.org/uploads/datasheet/67/mp87/mp8775.pdf) |
| BNX002-01 | Obsolete since 2019. BNX002-11 is the direct substitute: 50 V, 10 A | [DigiKey](https://www.digikey.co.uk/en/products/detail/murata-electronics/BNX002-01/1825574), listing |
| BNX002-11 | **Being withdrawn too.** Last orders by 2027-09-30, last shipment by 2028-03-31. Murata names no alternative | [Murata notice of 2026-08-20, copy at Farnell](https://www.farnell.com/datasheets/4810819.pdf) |

**Product or listing pages, not data sheets,** except the rows that say data sheet or notice. Some were seen only as search results. Status of 2026-12-23.

## Thermostat TH2 and the bias motors

| | TH2, on the diffusion pump | Bias motors M1, M2 |
|---|---|---|
| On our drawing | MQT8K60XD | TG-01A-RU *[S: 12]* |
| Maker | [Matsuo Electric, MQT8K series](https://www.matsuo-ele.com/pdf/E_TPS_2A.pdf) ([short sheet](https://atcsemitec.co.uk/wp-content/uploads/2024/05/Matsuo-MQT8K-Series-Thermostat-Datasheet.pdf), 2024) | [Tsukasa Electric, TG-01 series](https://www.tsukasa-d.co.jp/dcms_media/other/tg-01.pdf) |
| What the name says | 60 °C. X = **opens when hot**. D = closes again 8 to 12 K lower | TG-01 with the round planetary gear head RU, 22 mm |
| Data | Switches at 60 ± 4 °C. At most 2 A at 125 V AC. 44 × 12.5 × 6.4 mm, one screw hole | Today's TG-01F and G are for 24 V, the TG-01H for 12 V. All turn both ways |
| Can it be bought? | Yes, still made. DigiKey and LCSC list the series | The series yes, the version **A** is not in today's catalogue |
| Reliability | Maker's data. The match of the name is exact | Maker's data. The match is of series and gear head. *[I]* |

- **TH2 works as our pages say:** closed when cold, open when hot.
- **Order the version with the crossbar contact, for 1 to 50 mA.** The standard contact is made for 50 mA or more. Our circuit sends only about 5 mA through TH2: 1 kΩ and 10 kΩ from 5 V. *[S: 45; C]* Ask the seller how this version is marked. The drawing does not show which one JEOL fitted.
- A poor contact at such a small current looks like "hot" to the program. The heater then may seem ready too early. *[I]* Test: cold, TH2 should read below 1 Ω. The maker gives 70 mΩ at most, with the wires.
- **Motors:** the voltage and the gear ratio of the A version are not known. Read the label before ordering. A wrong ratio changes how the bias control behaves. *[I]*

Still without a maker: E-Z-204 (TH1), EWS-L7 (height sensor), KE320 (key switch).

## Switching supplies

| Fitted | Successor named by Cosel | Source |
|---|---|---|
| LDA10 | LHA10F | [LDA10F](https://www.cosel.com/en/product/powersupply/LDA/LDA10F/) |
| LDA50 | LHA50F | [LDA50F](https://www.cosel.com/en/product/powersupply/LDA/LDA50F/) |
| LDA100-24 | LHA100F-24, also 4.3 A. **Smaller:** 62 × 27 × 155 mm, the old one 62 × 35 × 222 mm | [LDA100W](https://www.cosel.com/en/product/powersupply/LDA/LDA100W/) |
| LDA150-24 | LHA150F-24 is listed as similar by a distributor | Search result only |

Maker's pages, so reliable. Cosel ended the series on 2022-11-18. The pages are for the variants F and W, while the drawings give no such letter. **Compare screw holes and plugs before ordering.** The sizes above show that the 100 W type does not drop in. The other types were not compared.

**Capacitors decide the life of these supplies.** [Cosel says so itself](https://www.cosel.com/en/coselplus/technical/99): the electrolyte slowly dries out through the rubber seal.

## Old electrolytic capacitors

| Source | What it says |
|---|---|
| [Nichicon technical note](https://www.ttiinc.com/content/dam/ttiinc/manufacturers/nichicon/doc/nichicon-aluminium-electrolytic-capacitors-technical-note.pdf) | Life doubles for every 10 °C less. After more than 2 years without voltage the leakage current can rise. Remedy: charge through 1 kΩ. Leaked electrolyte conducts |
| [Chemi-Con technical note](https://www.chemi-con.co.jp/products/relatedfiles/capacitor/catalog/al-technote-e.pdf) | Same rule. No calculated life above 15 years should be trusted |

Both are makers' documents and hold for every electrolytic capacitor. All those in this machine are past 15 years. After a long time in storage, the large ones should be charged slowly before the first power-on. *[I]*

**A first-hand report about a JSM-5600LV:** [William Ivy, Garage SEM](https://www.williamivy.com/posts/garage-sem/). The bulging capacitors were on the mainboard of the **PC**. The report names no failed capacitor in the microscope itself, but it ends before the first power-on.

## Earth leakage breaker EG32A

Fuji Electric, two poles, sold with 10 to 30 A and 15 or 30 mA. [Discontinued](https://www.fujielectric.co.jp/fcs/discontinue/). A [Japanese shop](https://www.monotaro.com/p/0851/2262/) names the EW32AAG-2P series as the substitute. Read the current and the mA value on the fitted breaker before ordering. The substitute may need other mounting holes.

## Fuses F2, F3, F7 and F9

**Not settled.** No source for the JSM-5600 was found. Other JEOL machines, only for comparison:

| Machine | Rotary pump | Diffusion pump heater | Source |
|---|---|---|---|
| JSM-T200 | Inside "vacuum system", 20 A | 8 A | [JEOL manual](https://richardandersson.net/wp-content/uploads/2015/02/FullManual_small.pdf), page 5-13 |
| JXA-733 | 8 A | 5 A | [Repair notes](http://www.jepspectro.com/htm/jeol733-repair.htm), first-hand |
| JSM-T330A, T220A | No fuse of its own, only the 20 A of the vacuum half | 8 A | [JEOL's circuit diagrams](#jeols-circuit-diagrams-of-the-jsm-t330a), PDF pages 3, 9 and 14, and the maintenance manual, page 6-46 |
| JSM-5200 | No fuse of its own, only the 20 A of the vacuum half | 8 A | [Drawings](#jeols-circuit-diagrams-of-the-jsm-5200), PDF pages 6 and 50, and the manual, page 6-42. **Both agree** |

Sale photos do not help either. They show rating plates, but no open power unit with its fuse holders. See [below](#photos-in-sale-listings).

They have other pumps, so they decide nothing. The rule stays: read the fitted fuse, and do not go above the [lower value](../Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit).

The repair notes add two useful points. A fuse can fail from age alone, with clear glass. If the glass is dark with metal, there is a fault elsewhere.

**F2: everything found so far fits 8 A or less.** The T330A, the T200 and the JSM-5200 have 8 A there. A 5600LV owner's heater is a plate of [100 V, 600 W](owners-and-repairs.md#diffusion-pump-heater), which is 6 A. *[C]* This is support for the value in the drawing, not proof.

**A later relative leaves it open.** The [manual of the JSM-6510](https://clara.nz/docs/hardware/Jeol/JSM-6510LV/JSM-65102E_instruction_manual.pdf), PDF page 295, lists the supplied fuses: 0.2 A, 5 A, one of 8 A, four of 10 A, one of 20 A. It does not say which circuit each one is for.

**F7: do not take the T330A or the JSM-5200 as support for 8 A.** In both, transformer T1 has an 8 A fuse, the value that our manual gives for F7. But that T1 feeds most of their electronics. Perhaps the fuse table of our manual was copied from an older model. *[I]* The T1 of the 5600 feeds only the lenses, the detector and a few small supplies. The 3 A of the drawing stays the safe value. *[I]*

F3 and F9: nothing useful in the T330A or the JSM-5200.

**A way to settle F2 by measurement:** with the plug out and the heater cable off, measure the heater. At 100 V, 12.5 Ω draws 8 A and 10 Ω draws 10 A. Clearly more than 12.5 Ω means that 8 A is enough. *[C]* An owner's 600 W plate would be about 16.7 Ω hot. *[C]*

## Another repaired JEOL

A [JSM-5200](https://hackaday.com/2024/12/13/saving-an-electron-microscope-from-the-trash/) (Hackaday, 2024-12-13, second-hand) did not turn on. Found: a blown fuse, a shorted transformer, bad DC-DC converters, a broken vacuum pump, and hard hoses and seals. Older model, but the same causes are likely here. *[I]*

## A JSM-6400 whose gun alignment kept failing

Status notes of the Michigan Tech microscope lab, first-hand but short. The JSM-6400 is older and has other boards.

| Date | Note |
|---|---|
| [2018-11-29](https://blogs.mtu.edu/mcff/category/status/jeol-jsm-6400-sem/page/2/) | The memory battery was repaired, "so now we have all kvs aligned". So a flat battery had cost the alignment values. *[I]* |
| [2019-04-01 to 04-17](https://blogs.mtu.edu/mcff/category/status/jeol-jsm-6400-sem/) | The gun alignment went wrong and the image signal fell to zero. Pulling and refitting the boards brought it back |
| May 2019 | The fault returned. On May 23 the lab wrote that a **power supply problem** was behind the downtime, "not an easy fix" |
| 2020-01-16 | Taken out of service |

**What to take from it:** if the image goes dark together with a gun alignment fault, measure the supply voltages first, then refit the boards. *[I]*

Another owner is [restoring a JSM-6400](https://semgarage.com/power-issues) (2023). That page says that its supply has transformers for the pumps and logic that come on first, and a relay that adds the rest. The idea is the same as [here](../Hardware/power-on-and-interlocks.md). No fuse values, no drawings.

## JEOL's circuit diagrams of the JSM-T330A

> **Another, older model.** Nothing here is a value for the JSM-5600. Do not repair by it.

| Item | |
|---|---|
| Link | [Circuit diagrams JSM-T330A and T220A](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:t330a-t220a-scanning-microscope-circuit-diagrams.pdf) |
| Who and when | JEOL, 70 PDF pages, mostly 1981 to 1987 |
| Reliability | JEOL's own drawings, some with handwritten changes |
| Checksum | In the [download list of the high voltage page](high-voltage.md) |
| Fits this machine? | No. Useful to see which circuits JEOL kept |
| Read | Mains, supplies, vacuum, lens and scan drive closely. Logic, camera, display and panel sheets only looked through. The tank is on the [high voltage page](high-voltage.md#jeols-drawings-of-a-similar-tank) |

| Circuit (PDF page) | JSM-T330A | JSM-5600 | Kept? |
|---|---|---|---|
| Mains (3, 9) | Key relays with a holding contact, then one half for vacuum and one for electronics, each with its own relay | [Two halves, more relays](../Boards/AA-power-supply/1-distribution.md) | The idea |
| Pump too warm, TH1 (5, 9, 46) | A 60 °C switch **on the diffusion pump**, in series with the key relays. Too warm: **the whole machine goes off** and stays off | TH1 is in the cooling water. [Pumps and valves stop, the electronics stay on](../Hardware/power-on-and-interlocks.md) | Changed |
| Pump temperature, TH2 (5, 46) | A second 60 °C switch reports to the vacuum board | The same task, type MQT8K60XD | Yes. Both use 60 °C |
| Valves (46, 47) | Two small motors turn the valves. Light barriers report the position | Solenoid valves, driven by a program | No |
| Aperture (48) | A supply heats the objective aperture | No such supply found on our sheets | No |
| **Stigmators (35, 36)** | 8 coils, one amplifier each. Shift correction with 150 kΩ, 7.5 kΩ and 46.4 kΩ | [The same layout](../Boards/CE-lens-drive/README.md#adjustments), with 75 kΩ (150 kΩ before revision E), 7.5 kΩ and 47.5 kΩ *[S: 31]* | **Yes, almost the same values.** The coil current is different |
| Lenses (35) | One condenser and one objective current, transistors 2SD880 | Two condensers and the objective, 2SK405, scaled with kV | No |
| Scan coils (53) | Four ranges ×1 to ×1000. **Relay contacts carry the coil current**, through 24 Ω, 270 Ω, about 2.8 kΩ or 24.9 kΩ | [The same four ranges](../Boards/CF-scan-drive/README.md#ranges), but solid state switches, and the amplifier measures the coil current | Only the ranges |

**What this helps with**

- **Stigmator resistors:** JEOL's note allows a change from 75 kΩ back to 150 kΩ. The T330A shows that 150 kΩ was JEOL's older normal value for this circuit, so it is not an odd emergency value. *[I]*
- **Advice for T series owners about dirty scan relays does not apply here.** On the 5600 no relay contact carries the coil current.
- **After overheating the two behave differently.** A 5600 that goes completely dark has another cause than TH1.
- **Unknown parts and missing drawings:** nothing. The thermostats are another type (K-2A), and the book has only older drawing numbers.

## JEOL's circuit diagrams of the JSM-5200

> **Another, older model.** Nothing here is a value for the JSM-5600. Do not repair by it.

| Item | |
|---|---|
| Link | [Internet Archive: drawings, manual and three ROM dumps](https://archive.org/details/jeol-jsm-5200-SEM) |
| Who and when | JEOL and JEOL Technics, 63 PDF pages, drawn 1986 to 1989. Uploaded by an owner in 2025 |
| Reliability | JEOL's own drawings and manual |
| Fits this machine? | No. Same family and drawing style, and many of the same board letters |
| Read here | The mains sheet (PDF page 6), the vacuum overview (50), the drawing list and the fuse table of the manual |

| | JSM-5200 | JSM-5600 |
|---|---|---|
| Input fuses | F3A, F3B 30 A | Breaker NB1 |
| Vacuum half | F2C 20 A | One relay, a fuse for each load |
| Diffusion pump | F2B **8 A** | F2, 8 A on the drawing, 10 A in the manual |
| T1 | F1C 8 A, feeds most of the electronics | F7, 3 A on the drawing, 8 A in the manual. Feeds much less |
| T2 | F2A 3 A | F8, 5 A. Another task |
| Pump too warm, TH1 | In series with the start relays: **the whole machine goes off** | In the cooling water. [Pumps and valves stop](../Hardware/power-on-and-interlocks.md) |
| Service socket | Fed ahead of the relays, F1B 3 A | The [service switch S1](../Boards/AA-power-supply/2-control-board.md#s1-service-switch) |

- **In the JSM-5200 the drawing and the manual agree on all eight fuses.** So the four differences in the 5600 papers are not a habit of JEOL. *[I]*
- The older manual orders its glass fuses as type MF03NM.
- **None of the five missing drawings is in it.** The numbers in this book are older, from PK00000 to PK00860.

## Missing drawings

No trace of PK02135, PK02181, PK02182, PK02222 or PK02631 in any language tried. On 2026-12-24 the numbers were searched again, also as PP board numbers, with Google, Bing, DuckDuckGo and the Internet Archive. No offer of any of these boards was found either. The Google part was cut short by a robot check. A [5800 electrical service guide](https://www.scribd.com/document/1002607838/5800-Service-Guide-Electrical) is listed on Scribd. The page did not open without a script check, so it is **not known whether it is for the JEOL machine.** Another maker sells a water sampler called 5800, with a "service guide" too.

The index of the Internet Archive was searched for the sites of JEOL in Japan, the USA, Europe, Germany, France, the UK and Australia, and of JEOL Datum. The years after 2004, and the German, French, British and Australian sites, were searched by file name only. The French list was cut at 3000 entries. It holds product pages, brochures, magazines and lists of specimen holders, but no drawings, lists of electronic parts or service manuals.

## Boards offered for sale

eBay listings, by title only. The photos were not studied. Sellers' statements, so second-hand. Checked on 2026-12-24 for the rows from PP02161-2 to PP01107-2. They still help to see which revisions exist. The rows without a link come from the titles of one search on that day.

**"Same number" means the number read on Filipe's board** in the [photos](../sem-ffy00-photos.md). It does not prove the same parts or programs. The supply boards and the front panel switches of Filipe's machine were not photographed, so for those only the drawing can be compared.

| Board | Offered as from | In Filipe's machine? | Link |
|---|---|---|---|
| PP02183-1, image memory | JSM-5600LV, JSM-5900LV, JSM-6060LV and JSM-6460 | **Same number** | [Three offers compared with Filipe's board](fis-and-imaging.md#spare-np-boards) |
| PP02132-2, lens drive | JSM-5600LV | **Same number** | [Listing](https://www.ebay.com/itm/204876747600) |
| PP02151-6, vacuum control (FH) | JSM-5600LV | **Same number** | [Listing](https://www.ebay.com/itm/326192042922) |
| PP02161-2, EOS I/O (CD) | JSM-5600LV | **Same number** | [Listing](https://www.ebay.com/itm/326192033819) |
| PP02213-3, low vacuum control (FP) | JSM-5600LV | **Same number** | [Listing](https://www.ebay.com/itm/326192035118) |
| PP02143-4, video (DH) | JSM-5600LV | **Very probably the same number,** the middle digits are hidden | [Listing](https://www.ebay.com/itm/326192046034) |
| PP02134-3A, scan generator (CH) | JSM-5600LV | **Same number** | [Listing](https://www.ebay.com/itm/196489821489) |
| PP02122-4, high voltage control (BJ) | JSM-5600LV | **Same number** | Seen in Google on 2026-12-24, several offers |
| PP02321-0, external scan (ES) | JSM-5900LV | No, the option is not fitted | [Listing](https://www.ebay.com/itm/277467281794) |
| PP01103-1 to PP01107-2, regulators RGLTR-2 to RGLTR-6 | JSM-5900LV | Not by the drawings. Ours are PK02102 to PK02104 | [RGLTR-2](https://www.ebay.com/itm/277467333407), [-3](https://www.ebay.com/itm/297714114298), [-4](https://www.ebay.com/itm/236416849534), [-5](https://www.ebay.com/itm/297714116815), [-6](https://www.ebay.com/itm/336253954244) |
| PP02591-1, accessory unit | JSM-6060LV | No, the option is not fitted | [Search page](https://www.ebay.com/sch/i.html?_nkw=jeol+sem&ssPageName=GSTL) |
| PP02904-A | JSM-6060LV | Not seen | [Listing](https://www.ebay.com/itm/157990527579) |
| PP02122-5, high voltage control (BJ) | JSM-6060LV | Same board, other version: PP02122-4 | [Listing](https://www.ebay.com/itm/157413259099) |
| PP02101-2, with relays and coils. Not in our drawings | JSM-6060LV | Not seen | [Listing](https://www.ebay.com/itm/157952291714) |
| PP02761-0, PP02732-1. Not in our drawings | JSM-6060LV | Not seen | [Seller's store](https://www.ebay.de/str/labratparts) |
| PP03137-0, PP03164-0, PP03121-0, PH01124-0, inside a high voltage control module | JSM-5900LV | Not seen | [Listing](https://www.ebay.com/itm/276764522210) |
| PP01151-3, "3rd CPU" | JSM-5800 | Not seen | [Listing](https://www.ebay.com/itm/386775722405) |
| PP02105-2 | JSM-6060LV | Number of the supply filter board AF, PK02105 on [sheet 10](../Hardware/sheets.md). Not read on Filipe's | - |
| PP02152-0 | JSM-6060LV | Number of the front panel switches FK, PK02152 on [sheet 47](../Hardware/power-on-and-interlocks.md#front-panel-switches-fk). Not read on Filipe's | - |
| PP02734-0, PP02943-5, PP01142-2 | JSM-6060LV | Not seen, and not in our drawings | - |
| PP01161-2, PP03162-1, PP03102A-1 to D-1 | JSM-5900LV | Not seen, and not in our drawings | - |
| PH01149-1 | JSM-5900LV | Not seen. PK01149 on [sheet 72](../Hardware/options.md#specimen-current-and-faraday-cup) is a relay board for the specimen current, perhaps the same number *[I]* | - |
| Gauge controller PSG-1 | JSM-5900LV | Not in our drawings | - |
| Keyboard MP-65150, [operation panel](operation-panel.md) | JSM-5610 | [Has one, inferred](../sem-ffy00.md). Its board number was not read | - |

### Boards of one JSM-5600LV

**The cheapest offer of a second EVAC V2.07 chip:** [FH, PP02151-6, at longi.net](https://www.longi.net/shop/jeol-pp02151-6-evac-ch-u16-microscope-control-board/), shown at 165 USD. The label reads "PS00009 55/56 EVAC FH U16 VER 2.07", and the chip sits in a socket. *[P]*

**Seen on 2026-12-24, and the best source of spares found so far.** The shop [SPW Industrial](https://spwindustrial.com/search.php?search_query=jeol+jsm-5600lv) lists almost a whole set "for JSM-5600LV". NP, CD, CE, DH and FH carry the same sticker, 89-6, so at least these come from one machine *[P; I]*. The versions were read in the shops' photos. Nothing was ordered and nobody was contacted.

**A second shop, [longi.net](https://www.longi.net/?s=PP02&post_type=product), shows lower prices** for boards of another 5500 or 5600: the program labels say 55/56, and FH, BJ, CE and DH all carry the sticker 27-4 *[P]*. The BH photo was not checked. **It says that its prices are only for reference** and that the real price comes with a quotation.

| Board | SPW or BanyanTec, USD | longi.net, USD | Program on the label | Filipe's |
|---|---|---|---|---|
| **[FH, PP02151-6](https://spwindustrial.com/jeol-technics-pp02151-6-pc-board-for-jsm-5600lv/)** | 725 | [165](https://www.longi.net/shop/jeol-pp02151-6-evac-ch-u16-microscope-control-board/) | **EVAC V2.07, in a socket** | **The same version. Filipe's chip can only be read by half** |
| **[NP, PP02183-1](https://spwindustrial.com/jeol-technics-pp02183-1-pcb-for-jsm-5600lv-used/)** | 1160 | - | FIS 3.14, start-up memories 10002A and probably 10000B | [The same](fis-and-imaging.md#spare-np-boards) |
| [CD, PP02161-2](https://spwindustrial.com/jeol-pp02161-2-pc-board-for-jsm-5600lv-used/) | 1160 | - | EOS 1.34, AUTO **1.30** | EOS 1.34, AUTO 2.05 |
| **[CD, PP02161-2, second offer](https://spwindustrial.com/jeol-technics-pp02161-2-component-for-advanced-imaging/)**, sticker 43-2 | 1130 | - | **EOS 1.34, AUTO 2.05, scan tables 1.00** | **All the same** |
| [BJ, PP02122-4](https://spwindustrial.com/jeol-technics-pp02122-4-pc-board-for-jsm-5600lv/) | 725 | [165](https://www.longi.net/shop/jeol-pp02122-4-ht-bp-u21-microscope-control-board/) | HT 1.21 | HT 1.21 |
| [CE, PP02132-2](https://spwindustrial.com/jeol-technics-pp02132-2-pc-board-for-jsm-5600lv/) | 725 | [165](https://www.longi.net/shop/jeol-pp02132-2-microscope-control-board-with-wired-transistors/) | - | Same board |
| [CF, PP02133-4](https://spwindustrial.com/jeol-technics-pp02133-4-pc-board-for-jsm-5600lv/) | 725 | - | - | Same board |
| [DH, PP02143-4](https://spwindustrial.com/jeol-technics-pp02143-4-pc-board-for-jsm-5600lv/) | 725 | [165](https://www.longi.net/shop/jeol-pp02143-4-microscope-control-board-with-attached-leads/) | - | Same board |
| [BH, PP02121-0](https://www.longi.net/shop/jeol-pp02121-0-5610-28-1-microscope-power-and-drive-board/) | - | 175 | - | Not photographed |
| [CH, PP02134-3A](https://www.banyantec.co/products/jeol-technics-pp02134-3a-pc-board-for-jsm-5600lv), at BanyanTec | 400 | - | - | Same board |
| [FP, PP02213-3](https://www.banyantec.co/products/jeol-technics-pp02213-3-pc-board-for-jsm-5600lv), at BanyanTec | 400 | - | LV, label not readable | Same board, LV 1.07 |
| Supplies [PP02103A-2](https://spwindustrial.com/jeol-technics-pp02103a-2-pcb-for-jsm-5600lv/), [PP02103D-2](https://spwindustrial.com/jeol-technics-pp02103d-2-pc-board-for-jsm-5600lv-used/), [PP02104A-1](https://spwindustrial.com/jeol-technics-pp02104a-1-pcb-for-jsm-5600lv/) | 725 each | - | - | Not compared |

- **⚠ The FH board matters most. Ask longi.net first.** The page has no test record and asks buyers to confirm shipping, returns and warranty in writing. [Filipe's EVAC chip has a dead address input](../Boards/FH-vacuum/EVAC-V2.07/README.md), and a second V2.07 chip is the only known way to the missing half of the program. The chip sits in a socket, so it can be read without soldering. **An offer to buy only the chip, or only a copy of its contents, may be cheaper** *[I]*. The [eBay listing of a PP02151-6](https://www.ebay.com/itm/326192042922) may be the same board.
- **AUTO 1.30** is a version that we do not have.
- **Prices look open to bargaining.** Another board of this kind [sold for 51 USD](fis-and-imaging.md#spare-np-boards) and came back at 425.
- Whether the boards work is not known. **The same number does not prove the same parts,** see [drawing revisions](../Documents/drawing-revisions.md).

### A list without a match

A [reseller's list](http://www.semistarcorp.com/product/jeol/) of about 650 JEOL parts was compared with every board number in our pages. **No match.** It is mostly JSM-6400F, JSM-840 and wafer machines, with AP numbers. One entry is a complete supply unit of a JSM-5800.

**So JSM-5900LV and JSM-6060LV machines are possible donors** for the image memory board. *[I]* A board from another model can hold other programs and settings.

## JEOL's own pages on the 5600

From the Internet Archive. Only the points that our manuals do not have, or that differ:

| Source | What it says |
|---|---|
| [Brochure of the 5000LV series](http://web.archive.org/web/19980628223145/http://www.jeol.co.jp:80/Products/97SM/jsm-5600lv.pdf), in Japanese, saved in June 1998 | JSM-5600LV: low vacuum from about 6 to 270 Pa. 3 kVA. About 513 kg, [our manual says 536 kg](../Documents/manuals.md#speed-and-limits). Foreline trap with heater and timer as standard |
| [US page, October 1997](http://web.archive.org/web/19971018231246/http://www.jeol.com:80/sem/5600lv.html) | Low vacuum resolution 5.5 nm. Motor drive for two axes listed as standard. No automatic gun function |
| [US page, December 1997](http://web.archive.org/web/19971221054134/http://picasso.jeol.com:80/sem/5600lv.html.bak) and [March 2001](http://web.archive.org/web/20010305111416/http://www.jeol.com:80/sem/jsm_5600lv.html) | 5.0 nm. The motor drive is now an option. Automatic gun saturation and alignment are named |
| [Japanese page, saved in March 2001](http://web.archive.org/web/20010310005054/http://pyxis.jeol.co.jp:80/Products/00SM/2000SEM3.html) | JSM-5600LV: low vacuum from about 1 to 270 Pa, resolution 4.5 nm in low vacuum. The detector switches over by itself |
| [Analytical News 47](http://web.archive.org/web/20040721001913/http://www.datum.jeol.co.jp:80/ana-news/ana-47.pdf), April 2001 | A new secondary electron detector for low vacuum. Good images at about 50 to 100 Pa. The usual detector does not work in low vacuum |
| [Analytical News 48](http://web.archive.org/web/20040721030637/http://www.datum.jeol.co.jp:80/ana-news/ana-48.pdf), 2001 | JSM-5510, 5610 and 5910 come out with Windows 2000 and new software. The low vacuum secondary detector is an option |
| [Analytical News 54](http://web.archive.org/web/20040720055206/http://www.datum.jeol.co.jp:80/ana-news/ana-54.pdf), January 2003 | The image filing system SemAfore takes 1920 × 1440 pixels from the JSM-5000 series |
| [Animation of the JSM-5510LV vacuum](http://web.archive.org/web/20030902022348/http://www.jeol.com:80/sem/lvsystem_55.swf), 2003 | The gun and column keep the diffusion pump. The chamber gets its own rotary pump with a foreline trap. The orifice sits below the lens aperture and keeps it clean. Same layout as [our LV unit](../Boards/FP-low-vacuum/unit-wiring.md) |

### Specimen holders

JEOL USA listed holders by model:

- The [list of 1999](http://web.archive.org/web/19990830213657/http://www.jeol.com:80/parts/5000_series.html) is for the JSM-5200, 5310 and 5410, not the 5800. It names 780106946 for 32 mm and 780106954 for 51 mm. The 76 mm holder carries the same number as the 51 mm one, so one of the two is a misprint.
- [Parts Online of 2003](http://web.archive.org/web/20030408061742/http://www.jeol.com:80/parts/catalogue_new.html) sends the JSM-5200 to 5410, **5500, 5600, 5610**, 6360 and the T series to one common shop page. The 5800 and 5900 go to another page.
- So holders of the older small models are likely to fit the JSM-5600, and those of the 5800 and 5900 not. *[I]* Check the fit by hand before moving the stage.

## Photos in sale listings

About 100 photos from 13 listings of the models 5600, 5600LV, 5610LV, 5800, 5800LV, 5900LV and 6060LV were looked through on 2026-12-23. **None shows a board number, a fuse value or a program label.** eBay pages refuse automatic reading, so their photos were not seen.

What the photos do show, all read from the picture:

| Plate or label | Says | Seen in |
|---|---|---|
| Main unit, JSM-5600LV | 100 ± 10 V, at most 30 A, 70 A at start, 3.0 kVA, 2 l/min water | [CAE](https://caeonline.com/buy/scanning-electron-microscopes/jeol-jsm-5600lv/293767930) |
| Low vacuum unit | 100 ± 10 V, at most 10 A, 36 A at start, 1.0 kVA | Same |
| Main unit, JSM-5600 | 100 ± 10 V, at most 25 A, 70 A at start, 2.5 kVA, 2 l/min water | [CAE](https://caeonline.com/buy/scanning-electron-microscopes/jeol-jsm-5600/293823121), and two machines on Moov |
| PC outlets | "AC100V 8A" on the first. The second is hidden by cables | Same CAE page |

- The kVA values agree with [the manuals](../Documents/manuals.md#speed-and-limits). The currents at start are new here.
- The 8 A outlet agrees with fuse F1 on the [FIS panel](../Hardware/fuses-and-wear.md).
- A step-down transformer for the whole LV machine needs at least 3 kVA and must stand 70 A at start. *[I]* The seller of the LV machine shows one of 3 kVA, 100 V, 30 A.

**A newer drawing book exists.** A [JSM-5610LV listing](https://caeonline.com/buy/scanning-electron-microscopes/jeol-jsm-5610lv/9259734) shows a printed book "Circuit Diagrams" for the JSM-5500, 5510, 5600 and 5610, each also as LV. It could hold the missing drawings. *[I]* No scan of it was found.

## Downloaded files

In `Research/downloads/parts/`, not in the repository.

| File | Source | SHA-256 |
|---|---|---|
| `GT-filter-kemet.pdf` | ChipDip link above | `94275f194e11f58295ad9de80476f86139d9f7647e8d118aa827209e36834fc4` |
| `HE-relay-panasonic.pdf` | RS link above | `14a3e743320c5f47bca4da03683651920312cdfe30bf3cf1991b2f3d0b77c1b7` |
| `HE-relay-farnell.pdf` | Farnell link above | `891a739a354265b3695ba3a1e0705c7c4bcecdb8a400c484f1f824ffb2efa761` |
| `aqz-panasonic.pdf` | TTI link above | `edc8c09bc86b3bce8eb6b692e80cc81ac5f77014e9cb2c77302f7bdd808f03ba` |
| `pa45-2001.html` | Internet Archive link above | `64337fa82bb07a7d4971405fa0323be34805cfa1edd04e59249ea7a6d9e327c3` |
| `PA45-apex.pdf` | Internet Archive, data sheet link above | `6c1976d56073a5d5c305520e57761a12d9011475deab4a0ec26c19969bd12fef` |
| `PA45-mtbf.pdf` | Internet Archive, estimate link above | `4b125cc19d78f5a11289bd57cc6b5eae5051d077bee3638f377512e0dc3735a4` |
| `jeol-pages/jsm-5600lv-1998.pdf` | Internet Archive, brochure link above | `8d2b84f83cd6a134cddb8d494b8fa0c6201076c184e736d0c4a4d6d2e9380631` |
| `jeol-pages/us5600lv-1997.html` | US page of October 1997 | `4051c3477757ec0013e5594e9b41443c505ddaa7a5b10134aae6371d811222d9` |
| `jeol-pages/us5600lv-bak.html` | US page of December 1997 | `c37bc03746a914d5ca5d38646b8e7a999ddd8414678a9e5800cbf6a0fee877f9` |
| `jeol-pages/us5600lv.html` | US page of March 2001 | `9b8cfcc796783ab5302cb8d1782f7b1c7ac5b8ac5854da947d7949c1d3aa8c3c` |
| `jeol-pages/jp-2000-5000lv.html` | Japanese page of 2000, link above | `7d813697350d079f2856b7bfae4d79ceb87ceec1ba2d42ea538aecae145b8fda` |
| `jeol-pages/ana47.pdf` | Analytical News 47, link above | `9ab74f178c16cc1526db74242b135a5488d2daa0d0374c2d50213dae012dad64` |
| `jeol-pages/ana48.pdf` | Analytical News 48, link above | `02da64675951743944106e2e037bf48aac7994943562ee398aca75d73b478977` |
| `jeol-pages/ana54.pdf` | Analytical News 54, link above | `f49d19f4505613cad2bff74e9472fbb264c7b27605ff7be5dfd0140dc702645f` |
| `jeol-pages/lvsystem_55.swf` | Animation, link above. Read with a script, never played | `6ba16d39c5584cbea993500ce9bdf08ab247296233567a9058a47b4376fb9f48` |
| `jeol-pages/parts-5000.html` | Holder list of 1999, link above | `1f68596c402901a1780d16ad2dc38ca4a9fbb83f9e752c24280da868afba99bd` |
| `jeol-pages/parts-catnew.html` | Parts Online of 2003, link above | `76492e7887195098d3c199cd55e9f3adc04582061fcfce08d1e2ee32ea23340b` |
| `apex-appnotes.pdf` | JLab link above | `9db0c00e67a5bc5c80f50d5f2d22d270c18ce9ed4fa149b50d5f18f5addcc300` |
| `TA7272P-toshiba.pdf` | RCS link above | `a19fe5748b00e4bbcc0a5eeb8015fa50bdf41925ecb11f3fc72238de51f636cb` |
| `2SC4467-sanken.pdf` | Mantech link above. Despite the name, from Inchange | `1519d23aa9ad185e5a64a4e98ba61bf6ee05799c9e6dbbbebc148d549af8a323` |
| `cosel-lifetime.html` | Cosel link above | `dca7099659ac97a3c0cc26d6dbd654ffb3166a493cc4504662dcb6742fba4364` |
| `nichicon-technote.pdf` | TTI link above | `ec7f6f9d954d10802c97b8c28e56240f69b292b055ed70151b525ef49dbc2879` |
| `chemicon-technote.pdf` | Chemi-Con link above | `d85aaf9a8a0314ff6fb2c7587ebafbc316756ca4f05bc03cbba8a36be198cea6` |
| `jeol-t200-manual.pdf` | JSM-T200 link above | `6b25ceadec44544d53a6090fa5483c0f59888ee128310045aa320016e850c445` |
| `hamamatsu-sockets.pdf` | [JLab](https://hallaweb.jlab.org/tech/Detectors/public_html/manuals/data_sheets-manuals/G-I/H/hamamatsu/TACC0003E01.pdf). Does not list E849-18 | `7aea57b13364ccba3b80435d2ecd2608a1d646d5dd13fdb4208f270859ab904f` |
| `HC-relay-nais.pdf` | 100Y link above | `94dff06e622be3f4a1e88b32a9812c7251f902c422cb2c9bc36d4f89789176f7` |
| `HC-relay-rs.pdf` | RS link in "Other relays" | `ef541eb38713a2121b3d000d9d12b475b353f49b0913cd4457712f0109ae16b9` |
| `H3Y-omron.pdf` | Dealer link above | `e5f25260b86e9a66b2060abfae9c0652c98a8f23c29d7b5ccbfcb4a7b68d406f` |
| `2SD718-mantech.pdf` | Mantech link above, from Inchange | `161c9d4ad9f0c7d0184863303f19d94c83a88caf0065a51ae4c5402e9a9360f5` |
| `DAC8248.pdf` | ChipDip link in "Converters and filters" | `48d636e9c71c5e3c4b273778eb45bde2864886f35482d408637a42d2c976be24` |
| `bnx-farnell.pdf` | Murata notice above | `d845bc9c3a6172ae88f0e41b3b81484dd0ccba83e3f6e4beb323c5f4869ef21a` |
| `sem-repair-cn-2024.pdf` | [Two repairs of another SEM, in Chinese](https://lhjywlfc.mat-test.com/cn/article/pdf/preview/10.11973/lhjy-wl202404019.pdf). Both faults came at switch-on: a fuse, and a shorted switching supply | `a341893053902f0fe1fdbba2acbfc07c1c1b3e0168da038295819d1ffcb22647` |
| `jsm-5200/JSM5200_SCH_EKEDIT.pdf` | JSM-5200 circuit diagrams, Internet Archive link above. In `Research/downloads/jsm-5200/`, like the next four | `d2c41f57be1f454c30a0938667e6570d97d0bcae77f1f028751eae1d8907a7fa` |
| `jsm-5200/JSM-5200 Instruction Manual.pdf` | Same item | `3310777892b55f0e49b5c12b0930d33cb14ee5d2242b669360dcd2671c042349` |
| `jsm-5200/U12_EVAC_UPD27C256A_DIP28.BIN` | Same item | `ed668c73624a253627c1a1f9f481b8335974d27c41eae1ea0ef774a169a85e2d` |
| `jsm-5200/U47_UNK_UPD27C256A_DIP28.BIN` | Same item | `c6d81ef6669482cab5e9dec30b236bc12be6bc53764c5acc446f83f6a095230a` |
| `jsm-5200/UPD27C512@DIP28@U36_MainCPU.BIN` | Same item | `cb30ed97a404dfa4cc1c3c1654f5b3ca2afc67c05c3d11d5fec6606dd1f14eb6` |
| `parts2/matsuo-tps-2a.pdf` | Matsuo catalogue above. In `Research/downloads/parts2/`, like the next one | `ba05338d690883d67d69b4a674228aa7b9120a8bbc4ef7fb266e0c75a0bd26d4` |
| `parts2/tsukasa-tg-01.pdf` | Tsukasa catalogue above | `4954d2c02b8b15c3d9905f8b66928fe20bcf496bf77a19f3657422c573523e61` |
