# Lenses and scan

What the web says about the lenses, the scan coils and the magnification of this family. Searched on 2026-12-23. Rules and columns as in the [README](README.md). Our own formulas: [EOS formulas and voltages](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md).

## In short

| Finding | Use |
|---|---|
| **Objective coil about 18 Ω, condenser coils about 21 Ω,** on another 5600LV column | [Multimeter check](#coil-resistance) for an open or shorted coil. Our drawings do not give these values |
| These values fit our drawings | The supplies are high enough for the largest currents that we calculated |
| Reset the lenses after every large change, two or three times | [Lens reset](#lens-reset-and-hysteresis) |
| A dead lens gives a large spot with a sharp edge that hardly reacts to focus | [Signs of a dead lens](#signs-of-a-dead-lens) |
| Nobody reports a broken lens or scan coil on this family | [Searches without a result](not-found.md) |

## Coil resistance

**Source:** [video of a lens supply for a 5600LV column](https://www.youtube.com/watch?v=VugfVdwHwuE), channel 163kaven, 2022-01-24. First-hand, exactly this model. The owner drives the lenses of a 5600LV with a supply made at home. Four panel meters show volts and milliamps. We read them from the picture, from about 0:30 to 1:35. The label on the front gives the order.

| Meter, by its place | Volts | mA | Resistance *[C]* | What it is |
|---|---|---|---|---|
| "Condenser" | 0.92 | 44.1 | 20.9 Ω | One condenser coil |
| "Focus" | 3.10 | 145.6 | 21.3 Ω | **Very probably the other condenser coil**, because the value is the same *[I]*. The autofocus coil is not ruled out |
| "Objective" | 6.48 | 353.0 to 353.7 | 18.3 to 18.4 Ω | Objective coil |
| "Stigmator" | 4.56 | 123.1 | 37 Ω | Not usable. How the eight coils are joined there is unknown |

**How far to trust it:** the values include the cable. Cheap panel meters can be a few percent off, and more at 0.92 V. The coils were in use, so a cold coil reads a little less. We do not know which condenser is CL1.

**Check against our drawings:**

| Coil | Largest current that we calculated | Voltage for it, with the sense resistor | Supply | Fits? |
|---|---|---|---|---|
| Objective | [0.95 A](../Boards/CE-lens-drive/README.md#check-the-lens-currents) | 17.5 + 1.6 = 19 V | +24 V | Yes, 5 V are left for the transistor |
| CL1 | 0.42 A | 8.9 + 1.4 = 10.3 V | +15 V | Yes |
| CL2 | 0.37 A | 7.8 + 1.2 = 9 V | +15 V | Yes |

So the coil values and our calculated currents support each other. The objective current of 353 mA is also in the range that we calculate for normal work, for example 0.39 A at 13 kV and 16 mm. The gun voltage and the distance in this video are unknown, so it proves no more than that. In [another video](https://www.youtube.com/watch?v=3hZE3eUjDeE) of the same column the gun supply reads 13.04 kV. The automatic caption says 30, which is wrong.

**The check on your own machine** is on the [lens board page](../Boards/CE-lens-drive/README.md#coil-check-with-a-multimeter).

**Another first-hand value:** in the [scan coil video](https://www.youtube.com/watch?v=wFzHA8I8MCw) of 2021-05-25 a home-made amplifier on 12 V moved the spot by about 1 cm at 10 kV. No current is given.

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
