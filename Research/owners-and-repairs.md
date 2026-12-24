# Other owners and their repairs

What owners of a JSM-5600, or of a close relative, reported on the web: faults, causes and cures. Read on 2026-12-23 and 24.

**Most useful for this microscope:**

1. **The diffusion pump heater is a plate of 100 V, 600 W, 10.5 cm.** That is 6 A and about 16.7 Ω *[calculated]*, so 8 A is enough for fuse F2. A JSM-6360 paper measured **16 Ω** on a good one. [Details](#diffusion-pump-heater)
2. **Dust on the rubber ring of the chamber door is the most common vacuum fault.** One laboratory had it 12 times in 14 years, another lost an hour to a few fibres. Clean that ring before anything is taken apart. [Six faults of a JSM-5600LV](#six-faults-of-a-jsm-5600lv-in-14-years), [the other case](#it-never-becomes-ready)
3. **On a healthy one, PRE EVAC and EVAC took 2 minutes each.**
4. **Real values for the two vacuum set points exist,** from a JSM-5800LV: TP1 2.754, TP2 1.584. [Details](#set-points-tp1-and-tp2)
5. **A third JSM-5600LV, shown in a video of December 2026, never pumped down.** Its boards, program versions and ground wires can be seen. [Details](#a-jsm-5600lv-that-never-pumped-down)
6. **The endless EVAC, the lost water and the burnt heater are all reported on a JSM-5610LV,** the closest relative, with causes and cures. [Five faults](#five-faults-of-a-jsm-5610lv), [heater and 10 kV](#a-burnt-heater-and-a-lost-10-kv-jsm-5610)
7. **HT READY can come before the vacuum is good.** One owner waits for a better vacuum on an extra gauge before heating the filament.

## Where this comes from

**The Microscopy Listserver** is a public mailing list of microscope users. All 63,116 messages in its yearly files from 1993 to 2020 were searched, and every message naming a JSM-5600 was read. The date in each table links to the file of that year. Search there for the subject line. [List of the files](http://www.microscopylistserver.com/MicroscopyArchives.html).

These are **first-hand reports**, unless "advice" is written. Advice comes from other users who did not see the machine. Many reports come from one laboratory that owns two of these microscopes. There is no message about a JSM-5500 or JSM-5610.

"5600LV" in the column "Machine" means the same model as Filipe's.

## Vacuum

### It never becomes READY

| Date and subject | Machine | What happened | Cause or advice |
|---|---|---|---|
| [22 and 23 Aug 2017](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive17.txt), "evacuation arrest" | 5600LV | PRE EVAC took its usual 2 minutes. EVAC did not end within an hour. No error message | **A tiny bundle of dust fibres on the O-ring of the chamber.** Ready again after cleaning, but slower than before, so more dirt was suspected. Heater and Pirani gauge had been checked first and were good |
| [30 Jan 2008](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive08.txt), "vacuum problems" | 5600LV | PRE EVAC and EVAC come in normal time, then EVAC stays for ever. Water, heater and oil good. The column holds vacuum for weeks | Not told. See the next row |
| [31 Jan 2008](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive08.txt), reply | 5800LV | "Identical", came suddenly, although the vacuum was good | **JEOL's engineer [adjusted TP1 and TP2](#set-points-tp1-and-tp2)** |
| [1 and 4 Apr 2011](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive11.txt), "need schematics for a JEOL 6060" | 6060LV | Reaches 3 × 10⁻⁵ Torr on a separate gauge, but does not become ready | Advice: look for a leak first. **Turn the potentiometer on the EVAC I/O board only when the vacuum is truly good,** at best about 4 × 10⁻⁶ mbar |
| [17 and 21 Jul 2019](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive19.txt), "vacuum leak" | 5600LV, bought used | Vacuum about ten times worse than on the owner's second machine, compared with the same extra gauge. The pull on the stage door is weak. The rotary pump sounds as if it pumped open air for many seconds | Valves under the column suspected. The hose to the rotary pump loses its vacuum soon after switching off, the chamber does not. End not told |

**Compared with our pages:** the first two rows are exactly the case [Never reaches HT READY](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#never-reaches-ht-ready): the program waits for ever and shows no fault. *[E]* The reports confirm that behaviour.

About the last row: that the hose to the rotary pump loses its vacuum after switching off is **normal here**. V8 opens without current and [lets air into that hose](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md). It proves no leak. *[S; I]*

**More from a [Chinese instrument forum](https://bbs.instrument.com.cn/topic/709497),** first-hand unless "advice":

| Date | Machine | What it says |
|---|---|---|
| [January 2007](https://bbs.instrument.com.cn/topic/709497) | 5600LV | Does not pump down. A second owner of the same model: stays in EVAC for half an hour. Advice, in this order: see at which step it stops, look for leaks, clean and grease the O-rings of **gun and chamber**, and only then adjust the set point. Another user: never adjust it. No end told |
| [October 2009](https://bbs.instrument.com.cn/topic/2154775) | 5610LV | At the morning start the chamber vents by itself and the PC shows "EVACUATION FAILURE". **The owner of a 5600LV has this often** and cleans both O-rings, their grooves and the door with alcohol. Other advice: a leaking EDS detector window, a wet sample. No end told |
| [September 2009](https://bbs.instrument.com.cn/topic/2089194) | 5600LV | An owner after eight years: when pumping takes longer, they open the front panel and adjust "a current" there. Perhaps the same trimmer *[I]*. Column cleaned every two years |

### Set points TP1 and TP2

JEOL's service report for the JSM-5800LV gave "TP1 set to 2.754, TP2 set to 1.584", as quoted by its owner ([31 Jan 2008](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive08.txt)). No unit was given. Volts fit.

| Point | That machine | Possible on our drawing |
|---|---|---|
| TP1, SET-H | 2.754 | 2.34 to 3.40 V |
| TP2, SET-L | 1.584 | 1.60 to 2.66 V |

TP1 lies inside our range. TP2 lies 0.016 V below it, which resistor tolerance can explain. So the board of the 5800LV very probably works the same way. *[I]* **These are values to compare with, not values to set:** each gauge differs, and turning a set point hides a leak. Write down [your own TP1, TP2 and TP3](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md) first.

### Six faults of a JSM-5600LV in 14 years

**The best repair report for this model.** Paper of 2013 by the university in Dalian that has run a **JSM-5600LV** since 1999: 实验室科学 (Laboratory Science), vol. 16 no. 4, pages 180 to 182, doi 10.3969/j.issn.1672-4305.2013.04.055. [At doc88](https://www.doc88.com/p-3595374556767.html), behind a check that a person must pass. Filipe saved it, and we read all three pages in Chinese. *[first-hand]*

| Fault | Cause and cure in the paper | How often | Compared with our pages |
|---|---|---|---|
| **1. No good vacuum for a long time.** Rotary pump runs, diffusion pump does not come into use | **Dust on the rubber ring of the chamber door.** Wipe it with lens paper and 99.7 % alcohol until the paper stays clean, then rub in a thin, even film of vacuum grease | **12 times** | Same as [the dust fibres of 2017](#it-never-becomes-ready). In our firmware a leak gives [fault 05 after 7 minutes, or EVAC without end](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#never-reaches-ht-ready) |
| **2. Rotary pump does not start** | A power supply board for the pump control was dead. **Its green LED was dark.** The part was a **bridge rectifier**, replaced by a common one | Once | The board is not named. [Which one it can be](#which-rectifiers-can-it-be) |
| **3. HT on, no picture** | In this order: a) a new sample at another height: press ACB. b) The objective aperture is far off: set X and Y to the middle, choose position 3, the largest, then adjust. c) **The gun shows no current: power supply board, again a bridge rectifier** | c) twice | Position 3 is the largest [in our manual too](../Documents/manuals.md). For c) see [below](#which-rectifiers-can-it-be) |
| **4. Heavy snow, or suddenly dark** | A new filament is not steady yet. Set the saturation again | - | Other causes of snow: [the lost 10 kV](#a-burnt-heater-and-a-lost-10-kv-jsm-5610) |
| **5. Charging, or the picture drifts** | Sample does not conduct, or is damp. Coat it, dry it | - | Not a fault of the machine |
| **6. The program freezes** | They blame heat after long use. Everything off for 5 to 10 minutes, room at 20 °C. A break of 2 hours at noon made it rare | Often | The cause is their guess. The same on a [JSM-5610LV](software.md#5-a-jsm-5610lv-that-freezes-with-ht-on). **HT may still be on while the program is frozen:** [switch it off first](../Boards/BJ-high-voltage/HT-V1.21/3-troubleshooting.md#ht-cannot-be-switched-off) |

**Upkeep they advise:** pump down before switching off, and every 3 to 5 days when idle. Saturate the filament by hand and use the automatic function rarely, to spare the filament. Change the rotary pump oil when it turns tea coloured or brown. Clean the grid cap with fine polish and alcohol, then in an ultrasonic bath. Clean the grille of the water chiller.

#### Which rectifiers can it be

The paper gives no board name and no part number. By our drawings: *[S, I]*

| Fault | Candidates | How to tell |
|---|---|---|
| Rotary pump does not start | The pump relay needs +24 V from PS1, and the vacuum board +5 V from PS2. PS5, 12 V, starts the whole machine. These are closed switching supplies, and such supplies have a bridge at the mains input. **PS5 fits the dark green LED best:** LD1 on the [control board](../Boards/AA-power-supply/2-control-board.md) shows PS5, and its type is listed as green. But without PS5 the whole machine stays off, and the paper does not say that. **The drawings cannot decide between the three** | [Measure in this order](../Hardware/power-on-and-interlocks.md#chain-1-pumps-and-valves) |
| Gun without current | **D16 to D19 on power board AC,** one for each supply of the HT board | AC has no LED for them, but BJ has. **LD1 dark: D19 or fuse F12. LD4 dark: D16 or F9. LD5: D18 or F11. LD6: D17 or F10.** A regulator on BJ can be the cause too |

More on this, with the measurements: [if a bridge rectifier fails](../Boards/AA-power-supply/3-regulators.md#if-a-bridge-rectifier-fails).

**⚠ A shorted bridge usually blows its fuse.** So if a fuse on AC is blown, test the bridge before fitting a new one. The AC board holds more than 50 V after switching off, and the switching supplies hold rectified mains. *[I]*

#### Does it explain the failed pump-down of 2022?

**Probably not.** Filipe's machine stopped by itself after 10.5 seconds, before any pumping valve opened, with the rotary pumps running. That is [not a leak and not a dead supply](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#case-the-2022-failed-pump-down), and the switch setting explains it better. The paper does not mention valve drivers either.

**It matters for the next try:** a machine that has stood for years very likely has dust on the door ring. **Clean the ring before the first pump-down.** It costs minutes, and it was their most common fault by far.

### A JSM-5600LV that never pumped down

[Video of 2 December 2026](https://www.youtube.com/watch?v=dCyjc9EWjnw), 8 minutes, by an owner in Korea. Photos of 2023 and 2024. **This is our very model, with the boards in clear view.** First-hand. What follows was read from the picture, not only from the captions.

**The fault, not solved:**

1. The pressure stayed at 0.1 Torr (about 13 Pa), too high for HT.
2. The fuse of the diffusion pump heater blew. Its holder had been moved to the outside, so an earlier user had changed it often.
3. New oil in both pumps and a cleaned diffusion pump did not help. Alcohol at the joints showed no leak.
4. After three months the owner gave up on the pump, took the machine apart and plans a turbo pump. Their guess: the heater does not heat the oil enough.

**What we would check first in such a case:** *[I]* the resistance of the heater, [about 16 Ω](#diffusion-pump-heater), and its current. A fuse that blows again and again points to a heater or cable with a short to ground. Then the [jet stack inside the pump](#the-jet-stack-of-a-diffusion-pump). 0.1 Torr is what the rotary pumps reach alone, so the diffusion pump did nothing.

**Boards and programs of this third machine,** from their labels:

| Board | Number | Program | Terminus | Filipe |
|---|---|---|---|---|
| NM | PP02181-4 | **FIS V1.28** | V1.32 | No such board |
| NP | PP02182-3 | Font V1.00 | Same | Other board |
| CD | PP02161-2 | EOS V1.2x, last digit unclear, probably 0. **V50-AUTO V1.17.** Scan patterns V1.00 | V1.23, V1.24 | V1.34, V2.05 |
| BJ | PP02122-4 | **HT V1.13** | V1.18 | V1.21 |
| FP | PP02213-3 | **LV V1.03** | V1.04 | V1.07 |
| CH, DH | PP02134-3, PP02143-4 | - | | |
| AT | PP02391-1 | Label not readable | V1.08 | No such board |

**All of its programs are older than those of terminus.** Chips on the boards carry date codes up to 1998, so the machine is from about 1999. *[I]* The owner says 2001. It has the older image boards NM and NP, like terminus.

**Ground wires, useful for [the three that are missing here](../sem-ffy00.md#three-ground-wires-are-missing).** At 6:26 to 6:36:

- **BJ TM2:** a thick green wire with a yellow sleeve and a white label is screwed on and goes down into the main cable bundle. That is W189. *[I, by its place]*
- **BJ TM1:** a second one of the same kind goes up and out to the left, to the oil tank.
- **CE:** the thin jumper with blue sleeves is there. At its left end a yellow sleeve can be seen on the same screw, so a thick wire is fitted there too.
- Thinner green wires with blue sleeves join the corners of BJ to DH and CE.

**One measurement,** 2:47 to 2:54, on an oscilloscope: a sawtooth of **3.79 kHz, so 264 µs per line, from about +1.4 to -2.2 V.** The flyback takes about 25 µs. The time fits the 256 µs line of scan 1 and 2 [in our manual](../Boards/NP-image-memory/U63/README.md) within 3 %. So it is very probably the horizontal scan. *[I]* The test point is not shown. Compare [TP10 on CH](../Boards/CH-scan-generator/circuits.md).

### The jet stack of a diffusion pump

[Video of a JSM-5300 repair](https://www.youtube.com/watch?v=qmk2uZsY6Qc), in Russian, January 2021. An older JEOL with a similar pump. *[relative, first-hand]* The owner shows every part:

- **The nut that holds the jet stack lay loose in the pump,** and the inner tube was broken and badly welded. Somebody had cleaned the pump before and put it together wrongly. The machine still worked, but badly.
- New inner tube turned from aluminium, all parts cleaned with isopropyl alcohol, silicone oil type 704. **100 ml, as printed on the plate of the pump.**
- The stack must stand exactly in the middle. The owner measured the gap all round.
- **The main valve was sticky too.** It is moved by vacuum there, and took seconds to close. After cleaning it closes at once.
- Then the picture was far better than before.

**For us:** a pump that heats but does not pump can simply be assembled wrongly. *[I]* **Let it cool completely, and never open it warm.**

### Five faults of a JSM-5610LV

From the [2007 paper](https://www.docin.com/p-512465088.html) of the university that also wrote [the one of 2008](software.md#5-a-jsm-5610lv-that-freezes-with-ht-on). Machine bought in November 2001. *[relative, first-hand]*

| Fault | Cause and cure in the paper | Compared with our pages |
|---|---|---|
| **EVAC lamp blinks without end, no high vacuum** | First clean the chamber O-ring with alcohol. In their case: behind the front panel, green LEDs at the lower right of a board. The one that belongs to trimmer **VR1** was dark. They turned VR1 a little **clockwise** until it lit. After a restart EVAC stopped blinking within 2 minutes | **Fits our FH board exactly:** VR1 sets SET-H, and [LED PL1 shows it](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#never-reaches-ht-ready). The paper does not name the board *[I]* |
| **EVAC and VENT lamps blink together, both rotary pumps stop** | Cooling water: low level, dirt in the hose, or its supply not switched on. After refilling, normal again | Fault 01, and [what a water failure really does](cooling-water.md) |
| Screen suddenly black | Contrast and brightness. Then the load current: none means a burnt filament, some means bad alignment. Then a spot size that is too small | Good order for a first check |
| Blurred at high magnification | Filament off centre, dirty column or aperture, spot size too large, working distance too long | |
| Vertical stripes. Gone by themselves after a month | They suspect the cable of the EDS detector and a bright lamp close by. **They are not sure** | Move cables and lamps before opening anything |

**⚠ Before turning VR1:** write down TP1 and TP3, mark the position, and rule out a leak. Turning it until PL1 lights makes the machine accept a **worse vacuum**, and that wears the filament. It is the same cure as the [JEOL engineer's](#set-points-tp1-and-tp2), who set a voltage and did not go by the lamp.

### Filaments burning out after a new PC

From the [JSM-6360 paper](https://m.anytesting.com/news/1950050.html). *[relative, first-hand]*

- After the PC was replaced, new filaments burned out at once. At each start the program set the filament to its **maximum, more than 130 µA** load current.
- The cause was the settings of the new PC. Setting it up to match the microscope cured it.
- Until then they turned the heating down by hand at every start, to under 80 µA. They say that a filament then lasts up to 500 hours instead of about 100.

**For us:** after changing the PC or its files, look at the load current as soon as HT is on, and be ready to turn the heating down. *[I]* **Better, check before HT ON:** we found a stored value in 5.26 and 4.04 that can do this, and [wrote a check](../Software/5.26/15-first-ht-on.md).

### Stuck X motor on a JSM-6360

From the same paper. *[relative, first-hand]*

- The X motor stopped obeying the program, and a new one failed the same way later. They blame jumps by double click that run past the end of travel.
- It often came back after hours with the power on. If not, they swapped the X and Y plugs at the back, moved the axis out of the bad place, swapped them back and initialised all axes.
- **Do not copy the swap** without checking the plugs and limit switches first. With swapped plugs the program moves the wrong axis. *[I]*
- Their prevention: move with the arrows at the picture's edge, and go to the centre before switching off.
- Turn Z with the chamber open to air. Under vacuum it is stiffer, and the circlip of its drive came off.

### Diffusion pump heater

| Date and subject | Machine | What it says |
|---|---|---|
| [28 Sep 2015](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive15.txt), "broken diffusion pump heater" | **5600LV** | The heater broke. It is a plate of **100 V, 600 W, 10.5 cm** outside diameter. No label for the pump type |
| [20 Apr 2015](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive15.txt), "SEM Diffusion pump heater element" | 6400, the larger of its two pumps | JEOL part **322000025**, 4 inches, 200 V, 600 W |
| [20 Aug 2012](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive12.txt), "jet assembly" | 6060 | A 4-inch JEOL pump. Its aluminium screws seized in the jet stack when it was taken apart. Later filled with 100 ml of Santovac 5 |
| [19 Jul 2017](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive17.txt), "JEOL 840A help needed" | 840A, advice | **Heaters often short to earth when water keeps running after switching off.** The cold pump gathers dew, and it drips on the heater. Test: plug out, measure from each heater pin to earth |

- A [paper on a JSM-6360](https://m.anytesting.com/news/1950050.html) gives **16 Ω** for a good heater and **100 V** at its plug. Theirs had failed, read 0 Ω, and the PC showed "DP HEATER FAULT". They measured with the pump at room temperature and the white ceramic plug pulled.
- 600 W at 100 V is **6 A and 16.7 Ω** when hot. *[C]* The two agree. Cold it can read less. Nearly open, or a low value to earth, means a broken heater.
- **Fuse F2:** the drawing says 8 A, the manual 10 A. 6 A fits the [lower value](../Boards/AA-power-supply/1-distribution.md#fuses-in-the-unit) well. The heater alone gives no reason to fit 10 A.
- The 6400 part has nearly the same size and the same power, but **needs 200 V. At 100 V it gives only a quarter of the heat,** and the pump would not get hot. *[C]*
- A home-made heater on a JSM-5610 did not work. [See below](#a-burnt-heater-and-a-lost-10-kv-jsm-5610).
- So close the water about 15 minutes after switching off, as [the manual says](../Documents/manuals.md#starting-and-stopping). Do not let it run overnight.

### A burnt heater and a lost 10 kV, JSM-5610

[Forum thread](https://bbs.instrument.com.cn/topic/2041198), 4 to 31 August 2009, 19 posts. *[relative, first-hand]*

1. The breaker tripped at the key. The diffusion pump heater had burnt.
2. A heater made in the house was fitted. The PC showed "DP TEMPERATURE LOW", later "DP HEATER FAULT", although the heater felt hot.
3. The picture was only snow. New filaments gave 23 to 25 µA, and 65 to 75 µA was usual there.
4. **JEOL's engineer found a broken plastic rod on the lid of the oil tank below the gun. The 10 kV did not arrive.** It had probably been cracked before and gave way during the heater repair. With a new part the picture was back.

A second owner in the same thread had "DP HEATER FAULT" two weeks after a new, original heater. **A new thermostat cured it.** The model is not named. That fits [TH2](parts-and-drawings.md#thermostat-th2-and-the-bias-motors): if it does not open when hot, EVAC never sees a hot pump and reports [fault 03](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md). A third owner had a burnt terminal at the heater and only renewed that.

**For us:** *[I]*

- "DP HEATER FAULT" with a hot pump: check the thermostat before buying a heater.
- Snow with a normal load current: look for the detector's [10 kV](../Boards/BJ-high-voltage/circuits.md), which comes out of the tank. **Mains plug out, and discharge first.** Do not lean on the tank when working at the pump.
- One reply says the heater is a PTC type, with almost no resistance when cold. Others doubt it. The [plate and the 16 Ω](#diffusion-pump-heater) speak against it.

### DP TEMPERATURE LOW a few minutes after a cold start

[10 Sep 2013](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive13.txt), "aberrant start-up procedure", 5600LV. The valves start **at once** after switching on, and not after the normal 15 minutes. After about 5 minutes comes "DP temperature low, please wait". Ten minutes later everything is normal.

Two users advised to look at the thermostat of the diffusion pump and its wires. They disagreed about whether it is open or closed when cold. **Our drawing settles that: [closed when cold, open when hot](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md).** A bad contact or a broken wire therefore looks like a hot pump, and the board starts pumping too early. When the contact comes back, the board sees a pump that was hot and is now cold, which is [fault 02](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#pump-down-and-utilities). **Look for a bad contact at TH2 or on FH3 pins 1 and 2.** *[S, E; the link to this case is inferred]*

### Other vacuum reports

| Date and subject | Machine | What it says |
|---|---|---|
| [7 to 9 Mar 2011](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive11.txt), "venting procedure failed" | 5600LV | The chamber does not vent. **Cause found: the piston of a valve moved too slowly, so the sequence could not finish. A gentle push completed it.** Cleaning was still to be done. Advice for that: power off, beware of the spring inside, clean, new vacuum grease on the O-ring. Earlier advice: measure the vacuum levels at the check points on the vacuum card, look at oil and belt, and at the **big valve under the column with a switch on its axis: old grease makes it slow.** Another user: his older JEOL did this when its nitrogen bottle was empty |
| [30 Aug 2012](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive12.txt), "woes continued" | 6060 | "Code 167" when EVAC starts, after the diffusion pump had been apart. The big valve V4 stayed open for too long |
| [6 Jan 2020](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive20.txt), "JSM 6360 SEM error codes" | 6360 | Code 147 is "Vacuum system failure". No answer |
| [10 Feb 2018](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive18.txt), "Tungsten filaments" | 5600 | **READY comes already in the high 10⁻⁴ Torr.** The owner has an extra gauge, waits for the middle of 10⁻⁵ Torr, and lets the filament cool 5 to 10 minutes before venting |
| [31 Aug to 3 Sep 2009](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive09.txt), "water cooling tubes" | 5600LV | The supply and return hoses were wound around each other. The return then warms the supply. Advice: separate them |

The numbers 147 and 167 belong to later PC software. They are not our [EVAC fault codes](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#reading-the-exact-fault-code).

**These numbers do not agree with each other.** JEOL's diagram puts READY at 0.013 Pa, which is 1 × 10⁻⁴ Torr. One owner's 5600 was ready at several times that pressure, and the 6060LV was not ready at a third of it. Where a gauge sits and how old it is matters a lot, so only a [measurement on this machine](../open-questions.md) helps. *[I]*

## High voltage and filament

| Date and subject | Machine | What happened | Cause |
|---|---|---|---|
| [17 and 29 Nov 2017](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive17.txt), "burns filaments immediately" | 5600LV | After a thunderstorm the microscope went off and came back by itself. Next day every filament burnt at HT ON | The 39 V regulator had shorted. [What to measure before HT ON](../Boards/BJ-high-voltage/HT-V1.21/README.md#measure-39-v-before-the-first-ht-on). **After the repair with boards from another microscope the gun alignment numbers in the menu were wrong,** and the current swung for some seconds at HT ON |
| [15 Jul 2020](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive20.txt), "SEM filaments blowing" | 5600 | "Exactly the same problem" | A blown transistor on the high tension control board. May be a short account of the case above, it comes from the same laboratory |
| [1 Aug and 19 Sep 2011](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive11.txt), "filament heating current" | 5600LV | Load current jumped between 15 and 150 µA, then stayed too high | Damaged high voltage cable |
| [19 Sep 2014](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive14.txt), "HT cable to replace" | 5600LV | Cable dead | Advice: firms that serve hospital X-ray machines can remake it. Another firm [offered in 2011](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive11.txt) to mould new ones |
| [15 Jul 2014](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive14.txt), "Filament doesn't heat" | 5600LV | "Filament burnt out" at half of the heating range, but the filament is intact | Not told there. The same laboratory reported the dead cable two months later, so perhaps the cable *[I]* |

**So two of these microscopes had a bad high voltage cable.** An intact filament with the message "burnt out", or a jumping load current, points there. *[I]*

## Picture

| Date and subject | Machine | What happened | Cause or advice |
|---|---|---|---|
| [8 Jun 2020](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive20.txt), "fussy image problem" | 5600LV | After half a minute at ×50 the picture at ×20,000 is blurred, and clears by itself in 5 minutes | Boards were swapped with a second machine, without effect. Advice: charging of dirt in the column. Clean the liner tube, change the apertures |
| [22 Jan 2015](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive15.txt), "beam alignment problem" | 5600LV | The aperture cannot be centred in one direction, in all three positions. Worse with tilt | Not told |
| [22 Apr 2010](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive10.txt), "calibration of X axis" | 5600LV, from the USA | Picture 12.5 % too narrow | Not told. See below |
| [9 Feb 2019](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive19.txt), "Scan Rotation Issue" | 5600LV | Moving the stage moves the picture at an angle of about 3° | Not told |
| [13 and 14 May 2008](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive08.txt), "Interference on an SEM" | 5600LV | Bars in the picture. JEOL blamed the room | Advice: magnetic fields are worse at low kV and long distance. Compare with the scan locked to the mains and not |
| [26 Sep 2011](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive11.txt), "JEOL Service" | 6360LV | Picture stretched in Y. A knock on the door sometimes cures it | A loose contact |
| [11 Feb 2013](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive13.txt), "aperture problem" | 6490LV | One aperture position seems to be missing | Advice: the strip is one position off. Move the long adjustment. **Turning and pulling the holder in the wrong order can twist the strip and drop it into the column** |

About the narrow picture: size and position are set on the scan board, [separately for X (U28) and Y (U24)](../Boards/CH-scan-generator/circuits.md). A wrong size in one of them would look like this. *[S; I]*

## PC, parts and other matters

| Date and subject | Machine | What it says |
|---|---|---|
| [11 Dec 2007](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive07.txt) and [8 Jun 2020](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive20.txt) | 5600LV | The installation CD of this owner says **version 2.05**, and both machines still ran it in 2020. So it is a real version of JEOL's PC program, older than 4.04 *[I]*. Do not confuse it with version 2.05 of the AUTO board |
| [12 Dec 2005](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive05.txt), "User Interface, v. 5.26" | 5600LV | PC and program were upgraded to 5.26. The owner suspected a fault in it when the photo recorder is fitted or enabled. No details |
| [26 Jan 2012](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive12.txt), "which computer parts to store?" | 5600LV | JEOL had no spare graphics card |
| [10 Mar 2016](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive16.txt) | 5900LV | The microscope appears in Windows as "JEOL PCSEM SCSI Processor Device". Switch the microscope on before the PC |
| [2 Feb 2017](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive17.txt), "Jeol strip aperture sizes" | 5600LV | Aperture strip with 20, 30 and 100 µm, 9.0 × 2.35 × 0.10 mm |
| [13 and 14 Nov 2014](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive14.txt), "Upgrade from Tungsten to LaB6" | 5600LV | A LaB₆ gun needs an ion pump of its own |
| [14 Jun 2017](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive17.txt), "removing the stage" | 5600LV | How to take the stage out. No useful answer |
| [19 Sep 2013](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive13.txt), "column circuit diagrams" | 5600LV | Someone else looked for the column drawings, without success |
| [11 and 12 Oct 2010](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive10.txt), "sudden loss of all electronics" | 5800LV | After a short power cut the vacuum went on, but all displays were dead. Key OFF, wait, then START |

**The last row fits our drawings.** After a short power cut the desk relays drop, and only the key starts them again. The vacuum supply [is separate](../Boards/AA-power-supply/1-distribution.md#switching-supplies). *[S; I]*

## People who rebuild or connect these machines

| Who | Machine | Useful for |
|---|---|---|
| [Garage SEM](https://www.williamivy.com/posts/garage-sem/) | 5600LV | [Pumps and cooling](vacuum.md), [PC](software.md) |
| [Linux project from Taiwan](software.md#2-linux-connected-to-a-real-jsm-5600) | 5600 | Talking to the real microscope |
| [JSM-6060 log](https://wiki.recessim.com/view/JEOL_JSM-6060) | 6060 | [Vacuum](vacuum.md), [panel](operation-panel.md), [PC](software.md) |
| [Channel 163kaven](https://www.youtube.com/watch?v=PUhAYcHy2C4), 2020 to 2022 | 5600LV | A **5600LV column with home-made electronics**. 19 videos: [gun test](https://www.youtube.com/watch?v=WLzJ4bOejYc), [scan coils](https://www.youtube.com/watch?v=wFzHA8I8MCw), [detector](https://www.youtube.com/watch?v=KOc-4NWyIzE), [first picture](https://www.youtube.com/watch?v=PUhAYcHy2C4), [lenses](https://www.youtube.com/watch?v=3hZE3eUjDeE), [lens supply](https://www.youtube.com/watch?v=VugfVdwHwuE), [new detector amplifier](https://www.youtube.com/watch?v=wu3cTJWki3A). [Values from them](#values-from-the-rebuild-videos) |
| [21ic article](https://www.21ic.com/article/854170.html), 2020, in Chinese | 5600LV | A column without electronics, given away. Shows its EDS detector |
| [JSM-T330A of a hackerspace](#jsm-t330a-with-a-new-vacuum-controller) | T330A | Vacuum controller, digital pictures |
| [JSM-5900LV simulator](https://github.com/nickstergis/sem-simulator) | 5900LV | Magnification × field width = 120.8 mm there |
| [JSM-5200 saved from the trash](https://hackaday.com/2024/12/13/saving-an-electron-microscope-from-the-trash/) | 5200 | [Causes found](parts-and-drawings.md#another-repaired-jeol) |

### Values from the rebuild videos

A 5600LV column, gun, sample chamber and detector that work with supplies made by the owner. **The numbers come from the meters in the picture,** except where "caption" is noted. Captions are automatic and get numbers wrong: one says 30 kV where the [meter shows 13.04](https://www.youtube.com/watch?v=3hZE3eUjDeE&t=146s). The values are the owner's settings, not JEOL's.

| Part | Owner's value | Ours |
|---|---|---|
| Filament at about 4 and 8 kV | **1.93 to 1.96 A**: [3.9 to 4.0 kV](https://www.youtube.com/watch?v=CofJRYPUJcQ&t=248s), [7.84 kV](https://www.youtube.com/watch?v=TXd188BA8fA&t=235s) | No measured value. **Real numbers to compare with** |
| Filament at 20 kV | **1.38 to 1.44 A** at [20.06 kV](https://www.youtube.com/watch?v=kJDVgWoJwwM&t=246s) | The same |
| Load current | About 30 µA at 4 kV, on a needle meter and in the [caption](https://www.youtube.com/watch?v=CofJRYPUJcQ&t=278s). 15 to 130 µA in other videos, captions only | [Expected values](../Documents/manuals.md) |
| Scintillator | [10.1 kV](https://www.youtube.com/watch?v=4xWo5nMp974&t=156s) | [10 kV](../Boards/BJ-high-voltage/HT-V1.21/1-hardware.md) |
| Collector | [253 and 254 V](https://www.youtube.com/watch?v=CofJRYPUJcQ&t=286s), about 250 V in [another video](https://www.youtube.com/watch?v=kJDVgWoJwwM&t=138s). 260 to 270 V in one caption | [About +300 V](../Boards/BJ-high-voltage/HT-V1.21/1-hardware.md#collector-voltage) |
| Photomultiplier | [−930 V](https://www.youtube.com/watch?v=CofJRYPUJcQ&t=286s), [−954 V](https://www.youtube.com/watch?v=4xWo5nMp974&t=156s) | [Tube type](accessories-and-detectors.md#photomultiplier) |
| Vacuum | About 9 to 10 × 10⁻⁶ Torr, with a turbo pump, caption only | Better than the original needs |

- **Use the filament current as a rough guide only.** The videos do not say why it is lower at 20 kV, whether the filament was at the same brightness, or whether it was the same type. We also do not know where in the circuit the meter sits.
- An [older video](https://www.youtube.com/watch?v=WLzJ4bOejYc&t=206s) shows a needle meter for the filament at 8.11 kV. Its scale is too blurred to read, so the 1.8 A that stood here before is withdrawn.
- Lens currents and coil resistances from the same videos: [lenses and scan](lens-and-scan.md#coil-resistance).
- The picture was blurred by a fan on the turbo pump. A quieter fan cured it. **Touching or shaking the column is visible at ×20,000.**
- After the column had been taken apart, the picture was turned a little. The owner turned the upper part of the column against the lens to correct it. The same could explain the [3° of another owner](#picture). *[I]*

### JSM-T330A with a new vacuum controller

[Wiki](https://wiki.fa-fo.de/equipment:jeol-t330a:start) and [design files](https://git.fa-fo.de/fafo/jeol-t330a) of a German hackerspace, last changed 2026-02-14. First-hand. The T330A is ten years older than the 5600 and has other electronics.

| Part | What it does | Of use here? |
|---|---|---|
| `succbone` | A small computer with relays **around** the original controller. It switches both pumps, presses the two buttons, watches the diffusion pump with three PT100 sensors, reads a new Pirani gauge (Pfeiffer TPR 280, 0 to 10 V) and tells the old controller "rough vacuum" and "high vacuum" | **The idea, not the design.** It shows that a dead gauge can be replaced by a new one plus two signals. On the 5600 that would be at the comparators for [SET-L and SET-H](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md) *[I]* |
| `obi` | [Open Beam Interface](https://github.com/nanographs/Open-Beam-Interface), makes digital pictures through the external scan input | Only with an [external scan board](accessories-and-detectors.md), which Filipe's microscope does not have |
| `logs` | Pump-down curves, with a program to record them | The method: record pressure against time at each start. A slow change shows a leak early |

**Do not copy it as a repair for EVAC.** Their controller stands in for safety functions of another machine. On the 5600 the water thermostat acts [without any program](cooling-water.md), and that must stay.

## Other reports from the web

| Source | Machine | What it says | Reliability |
|---|---|---|---|
| [Chinese instrument forum](https://bbs.instrument.com.cn/topic/2041198), August 2009 | 5610 | Burnt pump heater, home-made spare, noisy picture. [The whole story](#a-burnt-heater-and-a-lost-10-kv-jsm-5610) | First-hand, now read in full |
| [Paper on faults of a JSM-5600LV](https://faculty.dlut.edu.cn/2001011058/zh_CN/lwcg/740402/content/147026.htm), Dalian University of Technology, 2013 | **5600LV** | Six faults in 14 years. [Listed here](#six-faults-of-a-jsm-5600lv-in-14-years) | First-hand, now read in full |
| [Paper on faults of a JSM-6360](https://m.anytesting.com/news/1950050.html), 2024, full text on a news site ([journal page](https://www.mat-test.com/cn/article/id/1020deca-cf5f-41d7-89cd-a41ed31aa5b2)) | 6360 | [Filaments that burn out at once](#filaments-burning-out-after-a-new-pc), [stuck X motor](#stuck-x-motor-on-a-jsm-6360), [dead pump heater](#diffusion-pump-heater), loose circlip on the Z drive | First-hand, read |
| [Paper on daily care and faults of a **JSM-5610LV**](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/Daily-Maintenance-and-Familiar-Faults-Clearance-of-JSM-5610LV.pdf), 2008, 分析测试技术与仪器, vol. 14 no. 2, pages 125 to 126 | 5610LV | Five faults, [listed here](software.md#5-a-jsm-5610lv-that-freezes-with-ht-on). Upkeep: room at 15 to 25 °C and below 50 % humidity, pump down every 5 to 7 days when idle | First-hand, read |
| [Paper on general faults of a **JSM-5610LV**](https://www.docin.com/p-512465088.html), 2007, 仪器仪表用户, vol. 14 no. 3, page 145 | 5610LV | Five faults. [Listed here](#five-faults-of-a-jsm-5610lv) | First-hand, now read in full as scanned pages |
| [Rebuild of a scrapped **JSM-5610LV**](https://www.kechuang.org/t/91360), Chinese hobby forum, July 2025 to early 2026 | 5610LV | The electronics are replaced by own boards, the diffusion pump by a turbo pump. Lens supplies rebuilt as plain current sources. The author says they worked out the largest scan current and could not understand the backscatter amplifier. No figures given | First-hand, read. **Someone with the same boards** |
| [Paper on a JSM-35C](https://www.sciengine.com/parse/pdf/1006-3757/6588159671824AE192238811224B6C1E.pdf), 2003 | 35C, much older | Stopped 30 minutes after each start. A broken contact in the thermostat of the diffusion pump. Also a slipping pump belt, and a dead transistor in the photomultiplier supply | First-hand, read |

**Pages that need a person or an account.** Open them yourself, they look useful:

| Page | What the search result shows |
|---|---|
| [Teardown of a JSM-5600LV electron gun](https://www.mydigit.cn/thread-179890-1-1.html), July 2020, in Chinese | Photos, only for members. The same author has it on [Toutiao](https://www.toutiao.com/article/6851500365972832771/), also behind a login |
| Reddit: [information about the JSM-5600LV](https://www.reddit.com/r/electronmicroscopy/comments/15cenf8/information_about_jeol_jsm5600lv/) and [JSM-5800LV repair](https://www.reddit.com/r/electronmicroscope/comments/159dj76/jeol_jsm5800lv_repair_help_needed/) | In the first one somebody writes: status READY, but **turning a stage control brings "evacuation failure"** and then VENT, also after new O-rings. A leak at the shaft seal of that control would fit *[I]* |

## Machines for sale

As donors of parts. Seen on 2026-12-23. Boards offered singly are on the [parts page](parts-and-drawings.md#boards-offered-for-sale).

| Where | What |
|---|---|
| [CAE](https://caeonline.com/buy/jeol/jsm-5600lv) | Several 5600, 5600LV and 5610LV, some from 1998 |
| [Fabsurplus](https://www.fabsurplus.com) no. 22364 | 5600LV of 2000, "as is" |
| [SEMTech](https://www.semtechsolutions.com/product/win11-jeol-jsm-5600lv-refurbished-sem/) | Rebuilt 5600LV with their own electronics |

Some adverts say "field emission gun". That is wrong for this model.
