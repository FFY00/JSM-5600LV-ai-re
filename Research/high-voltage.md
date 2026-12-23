# High voltage: gun, filament, oil tank, first power-on

What the web says about the high voltage part of the JSM-5600LV and its relatives. Searched on 2026-12-23.

> **⚠ Danger to life: up to 30 kV.** This page does not make the oil tank, its cable, the gun or the BH board safe to open. Those are for someone trained in high voltage, with the machine unplugged and discharged. Never switch HT on with [a ground wire missing](../sem-ffy00.md#three-ground-wires-are-missing).

## In short

- **Three owners of a JSM-5600LV have written about high voltage faults.** One was a shorted regulator that burnt every filament. Two were the high voltage cable.
- **Look at the cable ends and [measure +39 V](../Boards/BJ-high-voltage/HT-V1.21/README.md#measure-39-v-before-the-first-ht-on) before the first HT ON.** Both checks would have found those faults.
- **A load current of about 1 µA per kV with a cold filament is normal.** Much more, or a jumping value, means leakage.
- **A jump of the load current after a kV change can be a wrong bias value,** not a broken part. Moving the bias one step and back cured it on a JSM-5800LV.
- No service instructions from JEOL for this tank were found.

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
| [Illinois Wesleyan University](https://www.iwu.edu/physics/sem.html), instructions for users | JSM-5800LV | About 25 µA at 25 kV **with a cold filament**, 70 to 100 µA when saturated |
| [University of New Mexico manual, 1999 to 2006](https://www.richmondscientific.com/wp-content/uploads/2022/07/SEM_Manual2006.pdf) ([copy](https://web.archive.org/web/2023/https://www.richmondscientific.com/wp-content/uploads/2022/07/SEM_Manual2006.pdf)) | JSM-5800LV | A sudden jump above 100 µA must be corrected, or the filament burns out |
| [JSM-T200 manual](https://richardandersson.net/wp-content/uploads/2015/02/FullManual_small.pdf), JEOL | JSM-T200 | Above 140 µA: thicker spacer, then a new filament |
| Mailing list, 14 July 2000 | JSM-5200 | 190 µA and no picture. A service engineer suspects a capacitor in the tank, or the cable |

**The 25 µA with a cold filament supports our circuit reading.** We calculated about 1 µA per kV through the feedback resistor. *[[expected voltages](../Boards/BJ-high-voltage/HT-V1.21/5-expected-voltages.md#load-current)]* It is still not measured on this machine.

**The jump on the JSM-5800LV.** The manual's cure is to turn the bias one or two steps and back. That writes the bias value again. Our simulation of the HT board shows a way to the same symptom: rarely, a kV change made while the filament value is moving leaves a wrong bias value in the hardware. The 5800 has other firmware, so this is only a likeness. *[I]*

## Filament and Wehnelt

| Source | What it says | Reliability |
|---|---|---|
| [JEOL, Wehnelt tool](https://www.jeol.co.jp/products/supplies/35_wehnelt_tool.html) (Japanese) | **The same Wehnelt and filament fit the JSM-T series, the JSM-5000 series and later small SEMs.** The Wehnelt is very hot just after a filament breaks | JEOL |
| JSM-T200 manual | Normal spacer 2.0 mm, 1.9 mm for high resolution. The tip must not stick out of the Wehnelt. A load current that changes when the filament is turned means a dirty Wehnelt or a whisker. Clean a discoloured insulator | JEOL, older model |
| [JEOL, A Guide to Scanning Microscope Observation](https://www.mse.ucr.edu/media/336/download) | Too much heat gives whiskers, an unsteady beam and a short life. In its diagram the life falls steeply above about 2800 K | JEOL, all SEMs |
| Illinois Wesleyan University | Manual saturation is kinder than the automatic one. Wait 30 minutes after fitting a cleaned Wehnelt. About 100 hours of life | First-hand, JSM-5800LV |
| [Caltech, JXA-733 manual](https://web.gps.caltech.edu/~chi/daf/Jeol733.pdf) | Too little bias makes the filament grow whiskers that arc to the Wehnelt. Then only cleaning helps | First-hand, JEOL microprobe |
| Mailing list, 30 September 2005 | JSM-840A: life rose from under 30 to about 100 hours when users no longer set the filament themselves | First-hand |
| Mailing list, 10 February 2018 | On a JSM-5600 "Ready" comes while the vacuum is still in the high 10⁻⁴ Torr range. Waiting for a better vacuum, and 5 to 10 minutes of cooling before venting, did more for filament life than turning the filament down | First-hand, **same model** |
| [Agar AGA086](https://www.agarscientific.com/media/import/AGA086.pdf) | New filament: raise the current slowly over some minutes. High beam current means the tip is too close | Maker, FEI filaments |

**For this machine the manual comes first:** spacers of 2.0, 2.1 and 2.2 mm, factory 2.1 mm. See [manuals](../Documents/manuals.md).

The JSM-T200 values are useful because JEOL says that the parts are the same. Other makers' values are not.

## The oil tank and its failures

**Nothing about the inside of this tank was found.** These are faults of other machines.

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
10. Wait some minutes, then go up in small steps to the kV you need. X-ray tubes are [run in the same way](https://www.matsusada.com/support/terms/xray/conditioning.html): if it flickers, go back one step and wait. There is no need to go to 30 kV on the first day.
11. **Jumping load current, clicking, or a value far above 1 µA per kV: HT OFF.** Look for the cause. Do not try again and again, because flashovers damage the bias parts.
12. Only then heat the filament, slowly.

**Someone must watch the load current all the time.** The HT board has [no limit of its own](../Boards/BJ-high-voltage/HT-V1.21/README.md), and only software 5.26 switches off by itself, at 150 µA.

## How to find the mailing list posts

The posts have no address of their own. Open the search page of the [Microscopy Listserver](http://www.microscopy.com/MicroscopyListserver/), choose the year, and search for the subject or for `5600LV`. The posts show names and addresses, so they are not repeated here.

## Still open

- Resistance and heating current of a new JEOL filament. Nothing found.
- What the tank contains, its oil, and a source for a new cable. Nothing found for the 5600.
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
