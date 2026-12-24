# Accessories and electron detectors

What the web knows about JEOL options for this family, about connecting EDS and lithography systems, and about the detectors. Searched on 2026-12-23 in seven languages, and again on 2026-12-24 with [other search engines](#second-round-with-other-search-engines). Quality marks are explained in the [README](README.md).

## The short answer

1. **The photomultiplier can very probably be replaced with a current part.** The pins on JEOL's drawing are those of the Hamamatsu R647, a 13 mm tube that is still in the maker's list. [Details](#photomultiplier)
2. **The scintillator must have an aluminium layer.** Many sellers offer uncoated discs. The size is probably 8.8 × 2 mm: measure the old one first. [Details](#scintillator)
3. **MP-65250 is JEOL's order code for the external scan kit** ESITF, our [ES board](../Boards/ES-external-scan/README.md). A JSM-5600LV had it, and the JSM-6060LV used it too.
4. **Lithography systems have been connected to this model.** NPGS lists the 5600. They need only two scan voltages, one switching signal and the video.
5. **A beam blanker can be added** at the port of the probe current detector, on the column opposite the final aperture. Whether it fits a 5600 must be asked.
6. **JEOL's drawing of the chamber ports exists:** positions and sizes for EDS, WDS, EBSD and both detectors. [Details](#chamber-ports)
7. **Used backscatter parts are for sale** from a JSM-6060LV. The amplifier has the plugs that our video board needs. [Details](#backscatter-detector)
8. **No pin list for JEOL's external scan sockets was found.** Our own page, from the drawings, stays the only source.

## What it means for Filipe's microscope

| Point | Consequence |
|---|---|
| No AT or ES board | Free sockets on the scan and video boards do the same job: [connections without an AT board](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md#without-an-at-board) |
| Weak or noisy picture | Scintillator first, then photomultiplier. Both can be bought |
| External scan | Stay in a slow scan, and use a magnification just above a range limit: about ×140, ×1,400 or ×14,000. [Why](#npgs) |

> **⚠ The detector carries 10 kV, up to 1,100 V and 300 V.** Power off and mains plug out before opening it. Never let light reach a powered photomultiplier.

## Photomultiplier

JEOL calls the tube AP000380 and draws it in a Hamamatsu socket E849-18 ([detector unit DD](../Boards/DH-video-control/README.md#detector-unit-dd)). Neither number was found on the web. The pins give it away:

| Electrode | K | DY1 | DY2 | DY3 | DY4 | DY5 | DY6 | DY7 | DY8 | DY9 | DY10 | Anode |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| JEOL drawing, sheet 39 | 13 | 1 | 11 | 2 | 10 | 3 | 9 | 4 | 8 | 5 | 7 | 6 |
| R647, 1998 catalogue | 13 | 1 | 11 | 2 | 10 | 3 | 9 | 4 | 8 | 5 | 7 | 6 |

All twelve agree. The catalogue lists every E849 socket for 13 mm head-on tubes, with the anode at ground and a negative supply, as in our drawing.

**Other tubes have the same pins, so the type is inferred:** for example R2557 (low noise), R1463 (red sensitive), R759 (ultraviolet) and R4177-01 (thicker and shorter). R647 is the most likely one, because its best colour, 420 nm, fits the blue light of a P47 scintillator *[I]*. The label on the tube decides.

| R647 | Value |
|---|---|
| Size | 13.5 mm diameter, 71 mm long without pins, 10 mm window |
| Stages | 10 |
| Voltage | 1,000 V typical, **1,250 V maximum**. Our supply ends at 1,100 V |
| Gain at 1,000 V | about 1,000,000 |
| Dark current | 1 nA typical, 15 nA maximum |

Sources: [Hamamatsu R647](https://www.hamamatsu.com/us/en/product/optical-sensors/pmt/pmt_tube-alone/head-on-type/R647.html), and the [1998 catalogue](https://docs.ampnuts.ru/others_docs/Hamamatsu/Hamamatsu-PMT.pdf), PDF pages 18 and 41. Maker's data, so reliable.

### Socket and high voltage

| Part | What was found | Use |
|---|---|---|
| Socket E849-18 | Not listed. The current [E849-35](https://www.hamamatsu.com/us/en/product/optical-sensors/pmt/accessory-for-pmt/d-type-socket-assembly/E849-35.html) is for the same tubes: 3.63 MΩ, 1,250 V, negative supply | Keep the old socket if it is good. The case and cables of the new one may differ |
| Supply HPM-1.1N-NT | No data sheet. A sister, [HPM-1.1NC](https://www.matsusada.co.jp/product/power-supplies/board-mount-high-voltage-modules/hpm-c/), gives −1.1 kV and 1.5 mA from 11 to 16 V, with **0 to 6 V control, the same as ours** | Best lead for a replacement. Seen in search results only: check pins and size with the maker |
| The same HPM-1.1N-NT, used | Offered in [Taiwan](https://www.ruten.com.tw/item/22633369470252/), taken from a **JSM-5610**, August 2026. Also several times at auction in Japan. Search results only, the pages refuse automatic reading | An identical spare can be bought. So the JSM-5610 uses the same supply |
| Sister HPM-1.1ND | Control 0 to **5 V** | Needs a different control voltage |

At 1,100 V the divider of an E849-35 draws 0.30 mA *[C]*, so 1.5 mA is plenty.

The [resistance of the old divider](#checks-on-the-machine) is an easy test. It has eleven resistors in a row.

## Scintillator

It turns electrons into light. It wears out in every electron microscope.

| Question | Answer | Source |
|---|---|---|
| Which material? | Yttrium silicate powder with an aluminium layer, at about 10 kV. That is the type sold as P47 *[I]* | [JEOL glossary](https://www.jeol.com/words/semterms/20121024.070858.php) |
| Coated? | **Yes.** Our manual says the aluminium side faces out *[M: 5-12]* | |
| Which size? | **Probably 8.8 × 2 mm** *[I]* | See below |
| How long does it last? | Half a year to a year in regular use. Sellers' figures | [Van Loenen](https://www.loeneninstruments.com/accessories-for-microscopy/sem-supplies/scintillators/), [M.E. Taylor](https://semicro.org/pages/scintillators-light-pipes) |
| How does it fail? | Slowly, by the beam and by oil film. Nobody notices until a new one is fitted | Same |

**Why 8.8 × 2 mm:**

- [SPI](https://www.2spi.com/category/sem-parts-scintillators/) sells this size for "JEOL 25, 733, T, 800 and 6000 series", and [Ted Pella's table](https://www.tedpella.com/Scintillators_html/Scintillators.aspx) agrees for the T and 800 series.
- The [JSM-T200 manual](https://richardandersson.net/wp-content/uploads/2015/02/FullManual_small.pdf), page 5-10, shows a detector built like ours: corona ring with two screws, collector, lead wires A and B.
- JEOL has its own part of nearly this size, **810284898, "scintillator chip (light guide), with rim", 9 × 2 mm**, by the label on the bag. New ones: [eBay](https://www.ebay.com/itm/157411074978), US$ 95 in December 2026, and [GetSpares](https://getspares.com/oems/jeol/69487.jsp). The microscope is not named *[label seen in the seller's photos]*.

No seller names the 5600. **Measure the old tip before ordering.**

**Ask for "aluminium coated".** Ted Pella and Plano sell their P47 discs uncoated. Without metal the disc has no proper contact to the 10 kV ring, and light from the chamber gets in *[I]*.

| Other way | Remark |
|---|---|
| Made to measure in Japan | [Daiwa Techno Systems](https://www.daiwatechno.co.jp/product/e-microscope/scintillator/) makes scintillators for this kind of detector: 7 to 30 mm, 1 to 3 mm thick, **with or without a metal film**, peak at 420 nm, 80 ns. That fits our tube and size |
| YAP crystal, aluminium coated | Lasts very long, can be polished and coated again. Blue light, fits the tube |
| YAG crystal | Yellow light, about 560 nm. **A poor match for an R647** *[I]* |
| [Recoating service](https://semicro.org/pages/scintillators-light-pipes) | The seller polishes the light pipe and puts on new P47. Aluminium costs extra |
| Making one | [Comins 1978](https://www.semanticscholar.org/paper/Preparation-and-evaluation-of-P-47-scintillators-a-Comins-Hengstberger/7bb72fb2d9f16c0400b9ba8f258c011d07d1c472): P47 powder settles out of a thin suspension. A [1981 paper](https://www.researchgate.net/publication/229704087_Preparation_of_P-47_scintillators_for_STEM) adds a 60 nm aluminium film, which gave 1.85 times the light at 20 kV. Read as summaries only |

The T200 manual gives JEOL's sign for replacement: a noisy picture at a correct exposure, or aluminium that peels off. It also puts a **thin film of silicone oil** between light pipe and tip. Our manual does not mention oil, so do not add it without a reason.

## Chamber ports

**Source:** [Modifications to a JEOL 5600 for EBSD](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/UMR-CNRS-UM2-5243-Modifications-to-JEOL-5600-Scanning-Electron-Microscope-to-Allow-EBSD-Mapping-at-Constant-Working-Distance-Using-X-and-Y-Stage-Axes-article-Geosciences-Montpellier-2008-05.pdf), Geosciences Montpellier, May 2008, 11 pages. First-hand, for a **JSM-5600**, with parts of JEOL's own chamber drawing. So the numbers are reliable, but measure before you cut metal. Whether the LV chamber is the same is not stated.

Seen from above, with the stage door at the front. Angles are from the beam axis.

| Port | Where | Size |
|---|---|---|
| Secondary electron detector | Left, 2° towards the back | Hole 50 mm (+0.1), four M4 screws 7 mm deep on a 64 mm circle. Outer face 108.5 mm from the beam |
| Backscatter detector | Left front, 27° in front of the left-right line | Hole 26 mm H8 (+0.033) |
| EDS | Back left, 40° from straight back | Not given |
| Pump opening | Straight back, 170 mm from the beam | 55 mm |
| WDS | Back right, 35° from straight back | Plate 122 × 187 mm. Four through holes of 6.6 mm, 104 × 173 mm apart. O-ring groove 7 mm wide around 97 × 144 mm. The size of the opening behind it is not shown |
| "OM port", used for the EBSD camera | Right, 10° towards the front | Not given |

The **front of the collector is 25.5 mm from the beam axis**, and its cone is 42 mm long. Useful for a home-made detector.

**What they changed:** the secondary electron detector moved to a 50 mm hole in the WDS plate. Then the stage can tilt to 70° towards the camera on the right. The EDS detector must be pulled back for that. An unused WDS port is therefore the easiest place for an own flange, because only a flat plate has to be made *[I]*.

## Checks on the machine

All with the **power off, mains plug out, HT discharged** and the detector unplugged.

| Check | Expected |
|---|---|
| Read the label of the tube | R647, or JEOL's AP000380 |
| Tube diameter | 13 to 14 mm |
| Size of the scintillator tip, and is it shiny? | About 8.8 mm, 2 mm thick. Shiny means the aluminium is there |
| Resistance from the high voltage plug of the socket to its shell, tube out | A few MΩ *[I: current E849 types have 3.6 to 4.5 MΩ]*. Open means a broken divider |

With the machine running normally, the control voltage at DH TP2 for a normal picture shows ageing: [expected values](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md).

**Switching off the 10 kV leaves a picture from backscattered electrons only**, a known test ([CAMTEC slides](https://www.uvic.ca/research/advancedmicroscopy/assets/docs/camtec/2010/secondary_electron_detectors.pdf)). A good backscatter picture and no secondary picture therefore points to the 10 kV, the scintillator or the photomultiplier, not to the beam *[I]*.

## Backscatter detector

**Used parts from a JSM-6060LV were for sale in December 2026:**

| Part | What the photos and text show | Fits our drawings? |
|---|---|---|
| [Amplifier box MP-34470](https://www.ebay.com/itm/157678636021), US$ 1,200. The seller calls it a "supply" | Box with a square flange and O-ring. Plugs marked **DH9, DH17 and DH18**, one more wide plug without a readable mark, and a cable with a 4-pole plug for the detector | **Yes, by the plugs.** They are the backscatter sockets of [our video board](../Boards/DH-video-control/README.md), and our detector has four wires. So it is very probably the same unit as [PK02250](../Hardware/options.md#backscatter-detector-bei) *[I]*. The boards inside are not shown |
| [Detector with mount](https://www.ebay.com/itm/157961673775), about US$ 800 | Search text only | Unknown. Compare the ring and the lens cone first |

DH9 carries +5 V and −5 V. **Compare every pin with our drawing before you plug in a used box.** The retractable JEOL detector SM-34021, also offered, comes from a JSM-6320F and is a different type *[I]*.

**The only JEOL figures** are for an older amplifier, the T300-BEIS2 of 1986: 0.1 V per picoampere, then up to 40 times, 0 to 30 kHz ([manual](jeol-documents.md)). Not proven for ours.

No other supplier and no repair report was found. The best descriptions stay the [BEIW manual](../Documents/manuals.md) and [our circuit notes](../Hardware/options.md).

## JEOL options

| Option | What was found | Reliability |
|---|---|---|
| **External scan, MP-65250, ESITF** | [William Ivy](https://www.williamivy.com/posts/garage-sem/) restored a JSM-5600LV that had it, with BNC video at the rear. [An eBay seller](https://www.ebay.com/itm/157988829795) offers one from a JSM-6060LV. [Another](https://www.ebay.com/itm/277467281794) shows the unit of a JSM-5900LV in nine photos: **the same board PP02321-0 with the same chip label PA00494**, but the code MP-95250. The name ESITF is also on our drawing PK02320 | First-hand. The first listing was seen in search results only |
| LaB6 gun | Optional for the 5600 and 5600LV ([Microwiki, archived](http://web.archive.org/web/20240914232721/https://microwiki.org/wiki/index.php/SEM_I-O)). Nothing about its supply or our board LBG | Second-hand |
| Probe current detector | [SM-18100](https://www.ebay.com/itm/154566355197), used, US$ 350: a copper rod with a hole that moves in on a flange. Model not named | Seller's photos |
| Infrared chamber camera | [Control box](https://www.ebay.com/itm/406987228347) by K.E. Developments, from a JSM-5610: works on its own, with its own mains supply and video output | Seller's photos |
| Airlock | An option of the later [JSM-6510](https://www.jeol.com/products/scientific/sem/JSM-6510series.php). Nothing for the 5600 | JEOL, a relative |
| JEOL EDS | JED-2200 and JED-2201 were used with JSM-5600LV microscopes in Japan | Lists of public laboratories |
| Tool for the Wehnelt cap | JEOL's [tool 813008158](https://www.jeol.com/products/supplies/35-wehnelt_tool.php) fits the 5600. **JEOL says that all its small SEMs since the T series share the same Wehnelt and filament** | JEOL, names this model |

**Ivy's guess about the wiring is wrong for our drawings.** He takes the D-sub sockets for serial ports. They carry analogue scan voltages, see [the pins](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md#external-scan). Do not connect a serial adapter.

## EDS systems

| Source | What it says | Compared with our pages |
|---|---|---|
| [EDAX service page](https://engineer.edax.com/Service/TSL/Imaging/JEOL_Home_TSL.htm) | Document 9499.089.08660, "Beam Control Interface", August 2004, for JSM-55xx, 5600, 5800, 5900 and later. A second one of 2009 for the newer SG-II box | So EDAX drove the beam of this model. **The site is still down.** The Internet Archive has a [copy of the document](https://web.archive.org/web/20180404061634/http://engineer.edax.com:80/Service/TSL/Imaging/Files/Jeol/9499.089.08660-SG.V6.pdf), 15 pages, but it is **locked with a password**. We did not try to open it. EDAX could be asked for it |
| [Oxford INCA Wave manual](https://wdusergroup.tripod.com/TMWavemanuals/tmwave_jeol_range_1.pdf), JSM-840 to 6400 | The beam current is read at the stage plug that also serves the touch alarm. **The touch alarm does not work then** | Agrees with our [holder wire](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md). Read in search results only |
| [Teardown of an Oxford detector](https://www.21ic.com/article/854170.html), Chinese, 2020 | The detector came from a JSM-5600LV. A Link Pentafet with liquid nitrogen. Its window was broken and **leaked air into the chamber** | A damaged EDS detector is a possible vacuum leak on this model |

## Lithography systems

### NPGS

[Requirements](https://www.jcnabity.com/micr_con.htm) and [manual for versions 8 and 9](https://infrabooking.aalto.fi/kokvar/tilakuvat/aaltoinfra/190704111730_npgs_manual.pdf), J.C. Nabity. By the maker, so reliable. The 5600 is named.

| What it says | For our machine |
|---|---|
| Scan inputs of ±3 to ±10 V and more than 2 kΩ | The ES board takes ±10 V. **CH5 alone does not fit:** it has 1 kΩ and clamps at ±5 V, so it needs a buffer |
| A switch that selects the outside signals | EXT SCAN ENA on the ES board, or [message `5A 01`](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md#drive-the-beam-without-an-at-board) |
| **On older JEOL models the internal TV and fast scans disturb the outside signal.** Use a slow scan | Not tested here. Costs nothing to follow |
| **Least noise just above a range limit, about ten times more just below** (JSM-6400 and older) | By the program, our ranges change at about ×135, ×1,350 and ×13,500 *[C, for 5 to 30 kV at 20 mm]* |
| For the 5600, 5900, 6060, 6360 and 6460, `EDSI.exe` must run on JEOL's PC | **Confirms our [network control](../Software/5.26/11-network-control.md):** other makers used it on this model |
| Blanker optional. JEOL's magnetic blankers lose 1 to 2 µs each time | For old models. [Our own blanking](../Boards/CE-lens-drive/README.md#beam-blanking-on-this-board) is not meant for lithography *[I]* |
| A picoammeter on the specimen current output is needed to set the dose | The holder wire. The touch alarm may have to be unplugged |

### Others

| Source | What it says |
|---|---|
| [Raith ELPHY Plus manual](https://lbt.usal.es/wp-content/uploads/2016/05/ELPHY-Plus-Hardware-Operation-Manual.pdf) | Needs the same: two scan voltages, a TTL switch, a TTL blanking signal, a video input |
| [Seikei University, 2004](https://www.seikei.ac.jp/university/rikou/pdf/V0410209.pdf), Japanese | A JSM-6360 with "BEAM DRAW" of Tokyo Technology. **It does not use JEOL's scan coils.** It has its own deflection plates and blanking plates in the column. A [JSM-5610](https://happylibus.com/doc/489271/) had a similar set (search results only) |
| [Open Beam Interface](https://github.com/nanographs/Open-Beam-Interface) | Open hardware and software for scanning and recording from outside |
| [JSM-T330A wiki](https://wiki.fa-fo.de/equipment:jeol-t330a:start) | Someone else's pins for an older model. **Not valid here** |

### Beam blanker

[Deben's blanker](https://nanovision.it/wp-content/uploads/2020/04/BROCHURE-Beam-Blanker.pdf) goes into the port of the probe current detector and includes a Faraday cup. 50 ns, 5 V TTL, up to 30 kV. The brochure says "JEOL" without models and asks buyers to check.

## Recording the picture from outside

[Image Thief](https://web.archive.org/web/20241108085707/https://people.umass.edu/dac/projects/ImageThief/ImageThief.html), University of Massachusetts, late 1990s, with circuit notes and source. First-hand for a **JSM-5400**: 50 ms per line and 10 ms return, about 1,466 lines in 90 s. It uses the slow video and two blanking signals.

The author says that the 5200, 5400 and 5600 all have these signals at TTL level on inner sockets. For the 5600 that is hearsay. The idea is the same as our [recording without an AT board](../Boards/AT-accessories/ACU-V1.08/5-interfaces.md#record-images-without-an-at-board).

## Not found

AP000380, E849-18 data, HPM-1.1N-NT data, the LBG board, JEOL pins for external scan, a blanker made for the 5600, a repair report for the backscatter detector. Terms are in [not-found.md](not-found.md).

**Worth another try:** the EDAX page, when its server works again.

## Second round with other search engines

On 2026-12-24, about 40 searches in English, Japanese, Chinese, Korean, Czech, French, German and Russian.

DuckDuckGo in a browser was the best. It found the supply listings and the Chinese teardown. The index of the Internet Archive had the EDAX document. Bing, Naver, Seznam, OpenAlex and GitHub gave nothing new. All engines are compared in the [README](README.md#search-engines-and-archives).

Then exact part numbers in Google and on eBay gave the backscatter amplifier, the external scan unit and the scintillator label. **Both sites then refused, so they are not to be used for now.** Two more rounds with DuckDuckGo, Bing, Naver, Seznam and Arquivo.pt found nothing else for this model.

A used [secondary electron detector of a JSM-5900LV](https://www.ebay.com/itm/366845664599) was also offered, US$ 395. The photos show an RCA plug, a small white plug, a BNC plug and a high voltage lead. Whether it fits a JSM-5600LV is not known: compare the plugs and the flange with yours first.

**Also found:** a teardown of a whole JSM-5600LV column, July 2020, in Chinese ([copy with pictures](http://www.51hei.com/BBS/dpj-193836-1.html), first published on mydigit.cn). The owner sent 500 mA through each coil and looked with a thermal camera which one got warm. A photo of the notes lists the plugs:

| Plug | Notes in the photo | Compared with our [lens board page](../Boards/CE-lens-drive/README.md#connectors) |
|---|---|---|
| CE1 | White and red: upper coil. Black and green: lower coil | Same pairs. So **CL1 is the upper condenser and CL2 the lower** |
| CE4 | First group, label half hidden, taken as upper: grey and blue X, white and black Y. Lower coils: red and brown X, yellow and green Y | Same pairs, except green where our drawing has orange. So **the tilt coils are the upper pair and the shift coils the lower** *[I]* |
| CE5 | A drawing of the eight stigmator coils. By pin pairs, going round from the front: 9-10, 11-12, 13-14, 15-16, 1-2, 3-4, 5-6, 7-8 | In our numbers: 1, 2, 7, 8, 5, 6, 3, 4 *[I: pin 1 = A1, pin 2 = B1]*. So the four Y coils are at the front, back and sides, and the four X coils between them. That is what a stigmator needs |

First-hand and this model, but handwritten, and from which side the ring is drawn is not said. **Do not copy the 500 mA for the stigmator coils:** our board gives them 25 mA at most.

## Downloads

In `Research/downloads/accessories/`, not in Git.

| File | Source | SHA-256 |
|---|---|---|
| `hamamatsu-pmt-1998.pdf` | Photomultiplier catalogue, linked above | `5620b4941cc81011b9ba5eb70cc542965628a2ed99fcae3fd08db746334c26c8` |
| `elphy-plus-manual.pdf` | Raith, linked above | `b740f7ba626f7405143bca35f56180967ff2f903850f94eadf7030e58bb7cb19` |
| `ebsd-jsm5600-2008.pdf` | EBSD changes to a JSM-5600, linked above | `4065de446ba60d92cfd0d5f22ff0ec2c5bf4bd9b82b66af0090236c942dc939c` |
| `npgs-v8-v9-manual.pdf` | NPGS, linked above | `8281d9f5fd040ea18596caec251dc259903ea98d69921267575772285af851f2` |
| `deben-pcd-blanker.pdf` | Deben, linked above | `b813d2e6e9a8846904a7095184bad069aab23b17f2dba1745b7da731b0a4ddfa` |
| `seikei-beam-draw.pdf` | Seikei University, linked above | `3138eeea71706bba7ba22bbb8315fed4625a6d6d944ce0099d7a46e5f2e1be18` |
| `jsm-t200-manual.pdf` | JEOL JSM-T200 manual, linked above | `6b25ceadec44544d53a6090fa5483c0f59888ee128310045aa320016e850c445` |
| `image-thief-notes.zip` | Image Thief, from the Internet Archive. Programs inside were not run | `079eefdd23e38e482d03d2800dcd22cecc697946f800486c33657a15954d35a3` |
