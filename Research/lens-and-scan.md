# Lenses and scan

What the web says about the lenses, the scan coils and the magnification of this family. Searched on 2026-12-23. Rules and columns as in the [README](README.md). Our own formulas: [EOS formulas and voltages](../Boards/CD-electron-optics/EOS-V1.34/6-formulas-and-voltages.md).

## In short

| Finding | Use |
|---|---|
| **Objective coil about 18 Ω, condenser coils about 21 Ω,** on another 5600LV column | [Multimeter check](#coil-resistance) for an open or shorted coil. Our drawings do not give these values |
| These values fit our drawings | The supplies are high enough for the largest currents that we calculated |
| **Our focus formulas fit two settings of that column,** at 4 and 8 kV | [First check against a real column](#first-check-of-our-focus-formulas-against-a-real-column) |
| Reset the lenses after every large change, two or three times | [Lens reset](#lens-reset-and-hysteresis) |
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
