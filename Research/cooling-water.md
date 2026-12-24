# If the cooling water fails: what the web says

**Question:** does the microscope switch itself off when the cooling water fails? Our manual says yes in one place, and its own instructions and the drawings say no. [The contradiction](../Documents/manuals.md#if-the-cooling-water-fails)

**Answer:** **The vacuum system stops and stays locked. The microscope does not switch itself off,** so you still have to do it. *[S, E, and seen on a JSM-5610LV, the successor]* That the PC stays on is shown for the JSM-6060 and follows from our drawings. No source saw it on a JSM-5600.

> **⚠ A stopped flow is not noticed at once.** The drawings show a [thermostat, not a flow switch](../Hardware/power-on-and-interlocks.md). It acts only when the water circuit gets warm. **Also a leaking hose is not noticed:** it keeps the thermostat cool and floods the room. Watch the water yourself, or fit a separate flow alarm.

## Sources

| Source | Machine | What happens | Reliability |
|---|---|---|---|
| Our drawings, sheets 1, 43 and 45 | **5600LV** | Thermostat TH1 opens. Relay RY4 drops. Pumps, valves and heater lose their supply, [without any program](../Hardware/power-on-and-interlocks.md) | Drawing |
| Our [EVAC firmware](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#pump-down-and-utilities) | **5600LV** | Fault 01, "COOLING WATER FAILURE", high voltage off, locked until restart | Read from the program |
| [Paper on a JSM-5610LV](https://www.docin.com/p-512465088.html), 2007, [more from it](owners-and-repairs.md#five-faults-of-a-jsm-5610lv) | **5610LV, successor, nearly the same machine** | Water too low. **Both rotary pumps stop, the EVAC and VENT lamps blink together.** So the vacuum board was still running. Normal again after refilling. The PC is not mentioned | **First-hand, a real failure** |
| [JSM-6060 repair log](https://wiki.recessim.com/view/JEOL_JSM-6060), 2026-09-25 | 6060, close relative | Sensor unplugged: locked at once, EVAC and VENT flash together, message on the PC. **So the PC stayed on** | **First-hand test, the best evidence** |
| **[JEOL's manual of the JSM-6360](https://www.microscopia.ufmg.br/wp-content/uploads/JEOL-60-series.pdf), 2003** | 6360, the next model after ours | **It contains the same contradiction, and also the answer.** Safety pages: the main power is shut down automatically. Error list, page 4-55: COOLING WATER FAILURE cuts **only the supply of the evacuation system,** and a buzzer sounds without pause. Page 4-49: close the message, shut down the PC, turn the key to OFF yourself | **JEOL document, read in the scan** |
| [JEOL's manual of the JSM-6510](https://clara.nz/docs/hardware/Jeol/JSM-6510LV/JSM-65102E_instruction_manual.pdf), 2009, page 4-143 | 6510, later relative | The message COOLING WATER FAILURE is on the PC. **You close it, leave the program, shut down the PC and turn the key to OFF.** Then water for 5 minutes, then restart | JEOL document. Agrees with our manual, page 3-5 |
| [JSM-7100F manual](https://infrabooking.aalto.fi/kokvar/tilakuvat/aaltoinfra/190704111718_sem_user_manual.pdf), Aalto University | 7100F, newer | High voltage and lens supplies shut down. Switch them on again when the water is back | Users' manual |
| [JSM-T220A/T330A manual](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:jsm-t220a-t330a-scanning-microscope-maintenance-instructions_ocr.pdf) | About 1985 | A water failure is listed as a reason why the machine **has no power at all** | JEOL document |
| [JXA-733 repair notes](https://jepspectro.com/htm/jeol733-repair.htm) | About 1980 | Above 60 °C at the diffusion pump the **whole instrument** stops. WATER lamp. Reset with the key | First-hand |
| [JSM-35C paper](https://www.sciengine.com/parse/pdf/1006-3757/6588159671824AE192238811224B6C1E.pdf), 2003 | About 1978 | Water above 40 °C: WATER lamp, and the machine stops | First-hand |

**The pattern:** JEOL's old machines switch off completely. The later ones, with a PC, stop only the parts in danger. The sentence in our manual's safety pages describes the old behaviour. **The manual of the JSM-6360 repeats it, although its own error list says that only the vacuum system loses its supply.** So the sentence was carried from book to book. *[I]*

## What to do

1. HT off, close the program, shut down the PC, key to OFF. [As in the manual](../Documents/manuals.md#if-the-cooling-water-fails)
2. When the water is back, let it run for 5 minutes before starting. If the heater was involved, 30 minutes. *[manual 3-5, 5-14]*
3. **After every normal stop, close the water after about 15 minutes.** Water that keeps running makes the cold pump wet, and that [can short the heater](owners-and-repairs.md#diffusion-pump-heater).

**If the mains fails, the water keeps running.** JEOL's manual of the JSM-6510 says to close it when the power cut is long, because in damp air the dew can damage the heater (page 4-5). The same holds here. *[I]*

A much newer JSM-6010LA [closes its water by itself](https://www.usna.edu/RadiationSafety/_files/documents/22AUGR24_MATHSCIDIVSOP5104.7-PhysSEM_RSCapproved_final.pdf) when the main power goes off. Ours does not: the manual tells you to close it.

### A chiller that stops by itself 20 minutes later

A [paper on a **JSM-5600LV**](https://www.docin.com/p-1133369605.html) (电子显微学报 2002, vol. 21 no. 5, pages 818 to 819) describes a simple circuit. First-hand. JEOL's engineer had told them to cool for **at least 20 minutes** after switching off.

- The back of their microscope has four 100 V outlets that go on and off with the key. Three were in use. The free one feeds only the coil of a small relay.
- Key ON: the relay starts the chiller through a contactor. Key OFF: a timer keeps the chiller running for 20 minutes, then switches it off.
- The chiller has its own mains supply. The microscope gives only the signal.

**A good idea for Filipe's machine too,** with any modern off-delay timer. *[I]* The outlets here are on the [FIS panel and A-5](../Boards/AA-power-supply/1-distribution.md#outlet-plugs-mains-side). Never run the chiller itself from them: they have no fuse of their own. Two limits: a timer does not notice a blocked hose, and after a power cut the chiller stands still while the pump is hot.

**Water needed:** 2 l/min, 0.05 to 0.2 MPa, 15 to 25 °C. JEOL's [JSM-6490 brochure](jeol-documents.md#relatives-same-family) gives the same. The owner of another 5600LV uses a [CW-5200 chiller](vacuum.md#5-first-hand-restoring-a-jsm-5600lv-william-ivys-garage-sem). Low flow comes more often from a clogged pipe than from low pressure. Advice for a JSM-840: rinse the pipes backwards, do not raise the pressure ([mailing list](http://www.microscopylistserver.com/cgi-bin/ReadPrintEmailHTML.pl?filename=MicroscopyArchive07.txt), 20 Apr 2007).

## The test that would settle it

On the real microscope, **with high voltage off, the filament at 0 and the water running**: make the thermostat circuit open and look at what stays on. The JSM-6060 owners did the same.

| Step | |
|---|---|
| Prepare | Key OFF, mains plug out. Find connector [FH3](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md), pins 5 and 6. Put a switch into one of the two wires, so that nobody has to reach into the live machine |
| Do | Start normally. After the pumps run, open the switch |
| Expected | LED CW1 dark, pumps and valves off, both lamps flashing, message on the PC. **PC, display and board LEDs stay on** |
| Afterwards | Key OFF, close the switch, water on until the pump has cooled. Then remove the switch and restore the wire |

FH also carries mains voltage nearby. Do this only after the [missing ground wires](../sem-ffy00.md#three-ground-wires-are-missing) are back.
