# Lenses and scan

What the web says about the lenses, the scan coils and the magnification of this family. Searched on 2026-12-23, and again with other search engines on 2026-12-24. Rules and columns as in the [README](README.md). Our own formulas: [EOS formulas and voltages](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md).

## In short

| Finding | Use |
|---|---|
| **Objective coil about 18 Ω, condenser coils about 21 Ω,** on another 5600LV column | [Multimeter check](#coil-resistance) for an open or shorted coil. Our drawings do not give these values |
| These values fit our drawings | The supplies are high enough for the largest currents that we calculated |
| **Our focus formulas fit two settings of that column,** at 4 and 8 kV | [First check against a real column](#first-check-of-our-focus-formulas-against-a-real-column) |
| Reset the lenses after every large change, two or three times | [Lens reset](#lens-reset-and-hysteresis) |
| **A 5600LV column taken apart, with photos and the wires of each coil** | [Inside the column](#inside-the-column) |
| At fast scan the left edge of the picture can be bent without any fault | [How JEOL designed the lens control](#how-jeol-designed-the-lens-control) |
| A trembling picture with broken lines: dynamic focus was on by mistake | [Faults that others had](#faults-that-others-had) |
| A dead lens gives a large spot with a sharp edge that hardly reacts to focus | [Signs of a dead lens](#signs-of-a-dead-lens) |
| Nobody reports a broken lens or scan coil on this family | [Searches without a result](not-found.md) |

## Coil resistance

**Source:** videos of channel 163kaven. The owner runs a **5600LV column** with supplies made at home. Panel meters show volts and milliamps for each coil, and in three videos the gun voltage too. First-hand, exactly this model. We read the meters from the picture.

| Video | Gun | "Condenser" | "Focus" | "Objective" |
|---|---|---|---|---|
| [2022-01-24](https://www.youtube.com/watch?v=VugfVdwHwuE), 1:26 | Not shown | 0.92 V, 44.1 mA: **20.9 Ω** | 3.10 V, 145.6 mA: **21.3 Ω** | 6.48 V, 353.0 mA: **18.4 Ω** |
| [Control panel](https://www.youtube.com/watch?v=CofJRYPUJcQ), 3:05 to 4:30 | 3.89 to 4.03 kV | 1.28 V, 61.0 mA: **21.0 Ω** | 1.06 V, 49.9 mA: **21.2 Ω** | 3.93 V, 212.5 mA: **18.5 Ω** |
| [Update](https://www.youtube.com/watch?v=TXd188BA8fA), 3:45 to 5:45 | 7.84 kV | 0.97 V, 45.7 mA: **21.2 Ω** | 2.91 V, 135.8 mA: **21.4 Ω** | 5.58 V, 297.6 mA: **18.8 Ω** |
| [Project update](https://www.youtube.com/watch?v=kJDVgWoJwwM), 4:06 | 20.06 kV | 1.44 V, 64.0 mA: **22.5 Ω** | 5.71 V, 247.2 mA: **23.1 Ω** | 7.37 V, 361.9 mA: **20.4 Ω** |

- **"Focus" is very probably the second condenser.** It has the same resistance, and in [another video](https://www.youtube.com/watch?v=WeiZ6vTAcpo) the owner points at two such lenses in the column, above the objective. *[I]*
- **The last row is 8 to 11 % higher in all three coils.** Copper gains 0.4 % per °C, so coils that are 20 to 30 °C warmer explain it *[C, I]*. So a warm coil may read 20 Ω for the objective and 23 Ω for a condenser.
- The values include the cable. Cheap panel meters can be a few percent off. We do not know which condenser is CL1.
- The "stigmator" meter gives 36 to 40 Ω. Not usable, because we do not know how the owner joined the eight coils.

**Check against our drawings:**

| Coil | Largest current that we calculated | Voltage for it, coil warm, with the sense resistor | Supply | Fits? |
|---|---|---|---|---|
| Objective | [0.95 A](../Boards/CE-lens-drive/README.md#check-the-lens-currents) | 19.4 + 1.6 = 21 V | +24 V | Yes, 3 V are left for the transistor |
| CL1 | 0.42 A | 9.7 + 1.4 = 11 V | +15 V | Yes |
| CL2 | 0.37 A | 8.5 + 1.2 = 9.7 V | +15 V | Yes |

**The check on your own machine** is on the [lens board page](../Boards/CE-lens-drive/README.md#coil-check-with-a-multimeter).

## Inside the column

**Source:** [teardown of a JSM-5600LV column](http://www.51hei.com/BBS/dpj-193836-1.html), July 2020, in Chinese, a copy of a post on mydigit.cn. First-hand, exactly this model, about 55 photos. The owner had no drawings. They sent 500 mA through each coil and used a thermal camera to see which one got warm.

**From the top down:** gun with two sets of alignment coils, two condenser coils in one housing, aperture, then one long insert with several coils inside the objective lens. In that insert, from the top: a ring coil, eight small stigmator coils, a second ring coil, and small coils wound around the tube.

The last photo but one shows handwritten notes. We compared the wire colours with our drawings:

| Owner's note | Wire colours | Our drawing | What follows |
|---|---|---|---|
| CE1, top | White, red | CL1: WE, RD | **CL1 is the upper condenser** |
| CE1, bottom | Black, green | CL2: BK, GN | **CL2 is the lower condenser** |
| CE4, first group | Grey and blue X, white and black Y | Tilt X: GY, BE. Tilt Y: WE, BK | The tilt coils are the upper pair *[I]* |
| CE4, bottom | Red and brown X, yellow and green Y | Shift X: RD, BN. Shift Y: YW, OE | The shift coils are the lower pair. Green for orange is probably a slip *[I]* |
| "Scan coil", plug cut off | Green and red X, black and white Y | **CF4, image shift:** H is GN, RD. V is BK, WE | Probably the image shift coil, not the scan coil *[I]* |
| "Focus 1" and "Focus 2", flat cable, plug cut off | Black and yellow, red and green | **CF9, scan:** V is BK, YW. H is RD, GN | Probably the two halves of the scan coil *[I]* |
| "Copper pipe", same cable | White | **CF9 pin 6, WE** | Probably the use of the pin that we could not explain, [see below](#the-white-wire-of-cf9) |

- **The owner guessed what the coils do from their place and warmth. Our two corrections rest on the colours only,** but all four colours fit in both cases. The drawings of the older [JSM-5200](#the-drawings-of-the-jsm-5200) also show two ring coils, one for scan and one for the fine shift.
- Which of the two rings belongs to which plug is not settled.
- The stigmator ring is compared on the [accessories page](accessories-and-detectors.md#second-round-with-other-search-engines).
- **Do not copy the 500 mA.** Our boards give the stigmator coils 25 mA at most, and feed the image shift coils through 806 Ω.
- The housing of the objective was badly rusted, and the copper parts showed coloured rings from the beam. JEOL's own interval for cleaning the tube is [1 to 2 years](jeol-documents.md).

### The white wire of CF9

Sheet 34 marks CF9 pin 6 as not connected, but sheet 18 has a white wire on it, and the board puts about −27.2 V there through 3.9 kΩ and 5.1 kΩ. *[S, C]* **It is almost certainly the voltage of an electrode at the beam.** *[I]* Two older JEOLs have the same thing, with the same voltage:

| Model | Drawing | Voltage |
|---|---|---|
| JSM-T330A | Scan coil plug HJ13 pin 3, from the negative supply of the scan amplifier through R54 1 kΩ and R55 10 kΩ. On the column sheet somebody drew the wire by hand, to a small ring beside the coils. [Circuit book](parts-and-drawings.md#jeols-circuit-diagrams-of-the-jsm-t330a), PDF pages 11, 21 and 53 | The same divider, supply marked 30 V by hand: about **−27 V** *[C]* |
| JSM-5200 | The same board and the same pin. The wire ends in a 2.6 mm ring lug, TB1. [Circuit book](https://archive.org/details/jeol-jsm-5200-SEM), PDF pages 8, 11, 15 and 54 | −30 V × 10 / 11 = **−27.3 V** *[C]* |
| JSM-5600 | CF9 pin 6, sheets 18 and 34 | −48 V × 5.1 / 9 = **−27.2 V** *[C]* |

JEOL changed the supply from 30 to 48 V and chose new resistors that give the same voltage again. So the value probably matters. *[I]*

- **Which part gets it:** the [maintenance manual of the T330A](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:jsm-t220a-t330a-scanning-microscope-maintenance-instructions_ocr.pdf), page 6-35, shows a flat round part named "Electrode", screwed to the lower end of the coil insert. Three metal pipes stand in the insert above it. The teardown says "copper pipe". On the 5600 it can be the electrode, the pipe or both. *[I]*
- **What for:** probably to push slow secondary electrons away from the lens opening, towards the detector. *[I]* JEOL's books do not say.
- **If it is missing** (R1 or R2 open, or the wire off after cleaning the column), expect at most a weaker or uneven secondary electron picture. *[I]*

**Check, with the mains plug out and CF9 unplugged:** measure from pin 6 of the cable to the column. No connection fits the note. With a short to the column, R2 on the board carries about 12 mA and turns about 0.6 W into heat all the time. *[C]*

## Taking the scan coil out

JEOL describes it for the JSM-T330A (maintenance manual, pages 6-34 to 6-36). **Another, older model, so take only the idea.** The teardown photos show a similar insert. *[I]*

- Power off, condenser lens out first. Undo the three screws, then put two long screws into the pulling holes and lift the insert **straight up**.
- **The wires at the lower end, near the stigmator coils, are very thin.** Do not touch or trap them.
- A spring and a retainer hold the metal pipes. Clean the pipes and the electrode. JEOL's interval there is 2 years.
- Afterwards align the gun, the objective aperture and the stigmator coils again.

## The drawings of the JSM-5200

[JSM-5200 on the Internet Archive](https://archive.org/details/jeol-jsm-5200-SEM): manual, 63 pages of circuit diagrams of 1987 to 1990, and three ROM dumps. An older model with one condenser lens and other boards.

| JSM-5200 | Our machine |
|---|---|
| Lens board PK00710 (pages 34 to 38 of the book): one condenser, one objective, eight stigmator coils with one op amp each | The same plan, with a second condenser |
| The condenser and the objective are driven by transistors off the board (plug EJ3), type D880 | Also off the board, 2SK405 |
| Column wiring PK00569 (printed page 13): scan coil and fine shift coil are two separate rings. A fifth wire in the scan plug ends in a ring lug | Fits the teardown above, and [the white wire of CF9](#the-white-wire-of-cf9) |
| The magnification is corrected for distance and kV by analog multipliers on the lens board (MAC) | EOS calculates it |
| **The lens is reset by itself after a change of kV or of the distance setting** (manual, section 3) | EOS does it after a kV change only |

The book gives no coil resistance.

## First check of our focus formulas against a real column

Our formulas say which objective current focuses at which distance. The three readings with a known gun voltage let us test that. The current was scaled with the square root of the voltage to the nearest step of the microscope.

| Gun | Objective current | Current ÷ √kV | Distance by [our formulas](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md) |
|---|---|---|---|
| About 3.95 kV | 212.5 mA | 0.1069 | 16 mm |
| 7.84 kV, "pretty sharp" picture | 297.6 mA | 0.1063 | 17 mm |
| 20.06 kV | 361.9 mA | 0.0808 | 37 mm |

- **The first two fit well.** Current ÷ √kV is the same within 1 %, as it should be for one distance. The owner gives about 18 mm in [another video](https://www.youtube.com/watch?v=WeiZ6vTAcpo) *[from the automatic caption, which is unclear at that place]*.
- **The third is possible** but proves nothing. The distance and the sharpness are not shown.
- A current that is 3 % off moves the calculated distance by about 1.7 mm here.
- **What it does not prove:** nobody measured the distance together with the current. The owner also sets the condensers by hand, not as EOS does. So this supports the formulas, but your own [TP4 readings](../Boards/CE-lens-drive/README.md#check-the-lens-currents) are still needed.

**Also from these videos:**

- **The picture moved sideways when the focus was changed,** after the column had been taken apart. The column stood a little twisted on the objective. The owner loosened the screws there and turned it until the picture stayed in place. [Video](https://www.youtube.com/watch?v=8Y7CvUdQfoo). So if yours moves with focus and the gun and aperture alignment does not cure it, ask whether the column was ever opened. *[I]*
- In the [scan coil video](https://www.youtube.com/watch?v=wFzHA8I8MCw) a home-made amplifier on 12 V moved the spot by about 1 cm at 10 kV. No current is given.
- The same videos are on [bilibili](https://www.bilibili.com/video/BV1PF411h7FG/), with some more. We looked at three. Their panel meters have no labels, so they give no new values.
- The automatic captions are not reliable for numbers. In [one video](https://www.youtube.com/watch?v=3hZE3eUjDeE) the caption says 30 kV, but the meter shows 13.04.

## Lens reset and hysteresis

| Source | What it says | Fits? | Compared with EOS |
|---|---|---|---|
| [JSM-5800LV guide](https://www.iwu.edu/physics/sem.html), Illinois Wesleyan University | Press RESET and focus again, until RESET no longer changes the focus. Usually 2 or 3 times. Do it often | The machine before ours | EOS has the same function, [command 48](../Boards/CD-electron-optics/EOS-V1.34/2-operation.md). Our manual says the same after using the wobbler |
| [Online book on electron microscopy](https://www.globalsino.com/EM/page4355.html), Y. Liao | Remove hysteresis before aligning, and after a large change of focus, magnification, kV or working distance. Otherwise magnification and alignment can be off | General | **At a kV change EOS does it by itself. After a large focus change it does not** |
| [US 4,417,145](https://patents.google.com/patent/US4417145A/en), JEOL, 1980 | The same current gives another field, depending on where it came from. The patent stores the curve of the lens and corrects the current from the last turning point | JEOL, general | **EOS does not do this.** It keeps no history of the current. So the working distance and magnification that it calculates are less right after a large focus change, until a lens reset *[I]* |
| [US 4,999,496](https://patents.google.com/patent/US4999496A/en), Nanoquest, 1989 | For 1 % accuracy hysteresis must be dealt with. It keeps the lens currents fixed and focuses with the beam voltage | Other maker | Shows why 1 % is hard for a machine that focuses with the lens current |

**Do not reset the lenses while the wobbler is on and the image is moving.** [EOS can hang](../Boards/CD-electron-optics/EOS-V1.34/4-firmware.md#firmware-faults).

## How JEOL designed the lens control

| Patent | What it does | On our machine |
|---|---|---|
| [US 4,393,309](https://patents.google.com/patent/US4393309A/en), JEOL, 1980 | A memory holds the lens current for each focusing distance, because the relation is not a straight line. When the stage moves up or down, the machine reads the new current and stays in focus | EOS also has such tables, but uses them the other way: [from current to distance](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md). It does not follow the stage |
| [US 4,547,669](https://patents.google.com/patent/US4547669A/en), JEOL, 1985 | Picks the best aperture for each beam current and kV | Our aperture is set by hand. The idea stays useful: a large beam current needs a larger aperture |
| [US 5,065,027](https://patents.google.com/patent/US5065027A/en), JEOL, 1991 | A conical lens whose winding gets denser toward the specimen, for smaller lens errors | Our lens is conical too. Whether it is wound this way is unknown |
| [US 4,419,581](https://patents.google.com/patent/US4419581A/en), JEOL, filed 1982 | A lens with three pole pieces, for a long distance or for high resolution | No sign of it. Board CE drives one objective coil |

**Lens type of the family:** the brochure of the [JSM-6490](https://documents.uow.edu.au/content/groups/public/@web/@aiim/documents/doc/uow154696.pdf) names a "super conical" objective, a zoom condenser, three apertures, and an electrical image shift of 50 µm at 10 mm. For the JSM-6060LV a university lists a conical lens, 3.5 nm at 30 kV and 6 mm, and distances of 6 to 48 mm *[read in search results only, the page is gone]*. For our model see [JEOL's own documents](jeol-documents.md#jsm-5600-and-5610).

**Japanese patents,** all by JEOL, read in machine translation:

| Patent | What it does | On our machine |
|---|---|---|
| [JPS5914222B2](https://patents.google.com/patent/JPS5914222B2/en) | Keeps the magnification when the distance or kV changes. The distance is not measured, it is calculated from the objective current. **It is right only when the picture is in focus** | [EOS does the same](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md). So focus first, then trust the magnification |
| [JPS6166353A](https://patents.google.com/patent/JPS6166353A/en) | Metal around the scan coils carries eddy currents. At fast scan this bends the **left edge** of the picture and changes the magnification. The patent adds a small correction current | Written for another type of microscope, but ours also has metal around the coils. **Judge size and shape at slow scan.** A bent left edge at TV speed only is not a board fault *[I]* |
| JPH08264147A, JPH08255589A | Autofocus with a lens that is off axis, and an extra lens | See [automatic functions](automatic-functions.md#jeols-patents) |

## Faults that others had

| Source | Fault | Cause and cure there | For us |
|---|---|---|---|
| [Paper of 2008](software.md#5-a-jsm-5610lv-that-freezes-with-ht-on), JSM-5610LV | Picture trembles, its lines do not meet | Dynamic focus was on by mistake | **Send 4A00 or switch it off on the PC before opening anything** |
| The same | Good up to spot size 16, trembles and flashes from 17 | The filament was about to break | Try a smaller spot. |
| The same | Everything hangs, HT cannot be switched off. Blamed on changing the magnification too fast | Microscope off and on | [Tested in our simulation](../Boards/CD-electron-optics/EOS-V1.34/3-troubleshooting.md#can-fast-magnification-changes-hang-the-microscope): it does not happen there |
| [Guide for a 5600LV, 2001](https://clara.nz/docs/hardware/Jeol/JSM-5600LV/External/Procedures-For-Operation-Of-The-Jeol-5600LV-SEM-guide-UNKNOWN-2001-10.pdf) | Focus is off after correcting the stigmatism | Lens reset, then focus again. If the picture moves diagonally while focusing, the stigmatism is not corrected yet | Same advice as [above](#lens-reset-and-hysteresis) |
| [Manual of the JSM-6510](https://clara.nz/docs/hardware/Jeol/JSM-6510LV/JSM-65102E_instruction_manual.pdf), JEOL, page 4-146 | Noise, roughness and distortion | Charged or loose specimen, loose parts, magnetic field from outside, worn aperture, dirty column | A list to go through before suspecting a board |

**Somebody else is rebuilding a JSM-5610LV** without its PC and control system: [thread on kechuang.org](https://www.kechuang.org/t/91360), July 2025, in Chinese. A photo shows the lens board PP02132-2, the same board number as ours. They plan new constant current sources with OPA544 for the lenses, and small precise op amps up to ±50 mA for the rest. They write that they know the largest coil currents, but give no numbers.

## Signs of a dead lens

From a [repair log of a JEOL 733 microprobe](https://jepspectro.com/htm/jeol733-repair.htm), updated 2023. The author helped others by looking at their beam spot on a screen in the chamber. First-hand, but an older machine with another column.

| Sign | Likely cause there |
|---|---|
| Large spot with a sharp edge. Focus and scan hardly change it | The objective is not energised. The edge is the shadow of the lens opening |
| The same, but brighter | One of two condensers is dead |

The advice there: measure continuity and resistance of every coil **before** fitting a repaired supply. That fits our [lens board](../Boards/CE-lens-drive/README.md#check-the-lens-currents) too. Its test points tell "no current" from "current but no effect".

## Magnification and distortion

| Source | What it says | Use |
|---|---|---|
| [JEOL's guide to SEM observation](https://www.mse.ucr.edu/media/336/download), page 26 | If the horizontal or vertical deflection is wrong, the picture is stretched. Round latex balls show it | Any round test object will do. Then compare CF TP9 with the [expected ramps](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md#scan-and-magnification-board-cf) |
| The same guide, page 27 | A tilt of 45° squeezes the picture to about 70 % in one direction. **A mains magnetic field squeezes the middle and stretches the sides** | Level the specimen before judging the magnification. Look for magnets, transformers and cables near the column |
| Article "How accurate is your SEM's magnification?" | The error differs with magnification, distance and kV. About ±2 % was reached on some machines *[search results only]* | Calibrate at the settings you use |
| NIST reference scale RM 8820, for X and Y *[search results only]* | A certified test pattern | A cheap line grating is enough to find a fault |

## Downloaded files

In `downloads/lens-and-scan/`, not in the repository.

| File | From | SHA-256 |
|---|---|---|
| us4393309.pdf | US patent office, image-ppubs.uspto.gov, by number | `e3393531ade8e38a34b3c78cda4373d1165d8621fc044051956454b90e90aa44` |
| us4417145.pdf | US patent office, image-ppubs.uspto.gov, by number | `f1ec8b5c010df79b62609f6f7ceab8128d31b6fb9d8d5aeb548bfc73e641ab07` |
| us4419581.pdf | US patent office, image-ppubs.uspto.gov, by number | `4b77902bb8933ca2a68ca3c1c8970e47e857630ea6de554c716f8d2dbd45234e` |
| us4547669.pdf | US patent office, image-ppubs.uspto.gov, by number | `5e80afaa183f3e17d56e6846bc280bdd3fa50f1baecca64d251c3a1d89e1239e` |
| us4999496.pdf | US patent office, image-ppubs.uspto.gov, by number | `446753142d4c48d88f5716a303547a25632e5231e484c099759a3440f0dfe919` |
| us5065027.pdf | US patent office, image-ppubs.uspto.gov, by number | `4f65260ef51067764069bd292d0e77117ed99420db3a7f5815057172470b52d3` |
| jeol-guide-sem-observation.pdf | mse.ucr.edu/media/336/download | `9ff39da1bc95642ef75e8df7e44ab914fa631204e1480f1c9cd8d18930d64090` |
| jsm6490-brochure.pdf | documents.uow.edu.au, uow154696.pdf | `e3978dae5424b817c724227f1034473e3e7833dfc605dd9b80dece6b0e403433` |
| 5610-faults-zh.pdf | the paper of 2008, linked above | `6b153fad4fa4b601fb9c4ad7177d8525045b6b81172933c316cd9eb6563b0816` |
| 5610-faults-en.pdf | the same folder, machine translation | `b1df3d072be8b889bbaf9b927f23ebd7ffab3cb32671b78da148b05723e1e432` |
| proc5600.pdf | guide of 2001, linked above | `787f409aacc304e63b98cd6748a49ef9afdc27e9caa75bc24ad2227a9b5a0e11` |
| jsm6510-manual.pdf | manual of the JSM-6510, linked above | `649567ebcf3c9178fb336ea84c3c48c5073b6251ea5545bb4e81f4b61fb06f92` |
| jsm5200-JSM-5200_Instruction_Manual.pdf | archive.org, linked above | `3310777892b55f0e49b5c12b0930d33cb14ee5d2242b669360dcd2671c042349` |
| jsm5200-JSM5200_SCH_EKEDIT.pdf | archive.org, linked above | `d2c41f57be1f454c30a0938667e6570d97d0bcae77f1f028751eae1d8907a7fa` |
| jeol-sem-qa.pdf | JEOL's SEM Q&A book, emfacility.science.oregonstate.edu. Nothing on lens or scan faults | `52aafbefa1981fffa83a184056e3aa85ee4c11c6d3f9029bb551dfe22159fb48` |
