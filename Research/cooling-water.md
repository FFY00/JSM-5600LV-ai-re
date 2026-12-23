# If the cooling water fails: what the web says

**Question:** does the microscope switch itself off when the cooling water fails? Our manual says yes in one place, and its own instructions and the drawings say no. [The contradiction](../Documents/manuals.md#if-the-cooling-water-fails)

**Answer:** *[inferred, now with much better support]* **The vacuum system stops at once and stays locked. The PC and the electronics stay on.** So you still have to switch the microscope off yourself. No source tested it on a JSM-5600.

> **⚠ A stopped flow is not noticed at once.** The drawings show a [thermostat, not a flow switch](../Hardware/power-on-and-interlocks.md). It acts only when the water circuit gets warm. **Also a leaking hose is not noticed:** it keeps the thermostat cool and floods the room. Watch the water yourself, or fit a separate flow alarm.

## Sources

| Source | Machine | What happens | Reliability |
|---|---|---|---|
| Our drawings, sheets 1, 43 and 45 | **5600LV** | Thermostat TH1 opens. Relay RY4 drops. Pumps, valves and heater lose their supply, [without any program](../Hardware/power-on-and-interlocks.md) | Drawing |
| Our [EVAC firmware](../Boards/FH-vacuum/EVAC-V2.01/3-troubleshooting.md#pump-down-and-utilities) | **5600LV** | Fault 01, "COOLING WATER FAILURE", high voltage off, locked until restart | Read from the program |
| [JSM-6060 repair log](https://wiki.recessim.com/view/JEOL_JSM-6060), 2026-09-25 | 6060, close relative | Sensor unplugged: locked at once, EVAC and VENT flash together, message on the PC. **So the PC stayed on** | **First-hand test, the best evidence** |
| [JSM-7100F manual](https://infrabooking.aalto.fi/kokvar/tilakuvat/aaltoinfra/190704111718_sem_user_manual.pdf), Aalto University | 7100F, newer | High voltage and lens supplies shut down. Switch them on again when the water is back | Users' manual |
| [JSM-T220A/T330A manual](https://wiki.fa-fo.de/_media/equipment:jeol-t330a:jsm-t220a-t330a-scanning-microscope-maintenance-instructions_ocr.pdf) | About 1985 | A water failure is listed as a reason why the machine **has no power at all** | JEOL document |
| [JXA-733 repair notes](https://jepspectro.com/htm/jeol733-repair.htm) | About 1980 | Above 60 °C at the diffusion pump the **whole instrument** stops. WATER lamp. Reset with the key | First-hand |
| [JSM-35C paper](https://www.sciengine.com/parse/pdf/1006-3757/6588159671824AE192238811224B6C1E.pdf), 2003 | About 1978 | Water above 40 °C: WATER lamp, and the machine stops | First-hand |

**The pattern:** JEOL's old machines switch off completely. The later ones, with a PC, stop only the parts in danger. The sentence in our manual's safety pages describes the old behaviour, and may simply have been copied from an older book. *[I]*

## What to do

1. HT off, close the program, shut down the PC, key to OFF. [As in the manual](../Documents/manuals.md#if-the-cooling-water-fails)
2. When the water is back, let it run for 5 minutes before starting. If the heater was involved, 30 minutes. *[manual 3-5, 5-14]*
3. **After every normal stop, close the water after about 15 minutes.** Water that keeps running makes the cold pump wet, and that [can short the heater](owners-and-repairs.md#diffusion-pump-heater).

A much newer JSM-6010LA [closes its water by itself](https://www.usna.edu/RadiationSafety/_files/documents/22AUGR24_MATHSCIDIVSOP5104.7-PhysSEM_RSCapproved_final.pdf) when the main power goes off. Ours does not: the manual tells you to close it.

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
