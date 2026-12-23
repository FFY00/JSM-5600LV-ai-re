# Can EVAC V2.01 run Filipe's microscope?

**Verdict: compatible with limits. V2.01 is a usable replacement on paper and in simulation, but nobody has tried it in this microscope.** It ran correctly with the programs of all Filipe's other boards, and it kept every tested protection except one that is weak in V2.01 on any machine.

**Do not order or program anything yet.** The cheapest next step is to try the original V2.07 chip with the present switch setting (S2-1 and S2-7 ON). The dead A10 input seen by the programmer does not prevent the chip from running. See [the failed pump-down](#4-the-failed-pump-down).

**Never program or erase the original chip.** It is the only V2.07 of this microscope, and half of its program has never been read.

| Limit | Effect |
|---|---|
| No vent option (4320 to 4324) | The PC setting has no effect. The machine vents normally |
| The unread half of V2.07 | It may hold a correction or protection that V2.01 lacks. Unknown |
| Very fast vacuum loss | HT goes off in hardware, but V4 stays open and no fault is shown. Press VENT. Probably the same in V2.07 |
| Nothing measured | The simulated vacuum is invented. Only the decisions and delays of the programs are real |

**Proven** means read in both programs, seen in a photo, or done by the real programs in the simulator (marked *E*). A result marked *E* is proof of what the programs do, not of what the machine does. **Inferred** means likely. **Unknown** means nobody can tell yet.

## 1. Hardware

| Question | Answer | How sure |
|---|---|---|
| Same FH board? | Yes, both are PP02151-6 | Proven *[photos]* |
| Same chip type? | Yes, HD6473388CP10, 84 pins, in a socket | Proven *[photos]* |
| Same pin directions at start-up? | Yes, all ports | Proven |
| Same valve outputs and sensor inputs? | Every port operation in the readable half of V2.07 also exists in V2.01 | Proven for that half, unknown for the rest |
| Replaced valve drivers (TBD62308APG) | Same ratings as the old type, and driven in the same way | Inferred |
| LV valves and two-wire switches | S2-1 and S2-7 have the same effect in both, wherever V2.07 is readable | Proven for that half |
| Empty airlock connector FH11 | Harmless with S2-2, 4 and 5 OFF | Proven *[V2.01 5D62–5E24; E]* |

**Age.** The microscope was built around January 2001 (JEOL label). V2.01 is dated 1999-05-20 and V2.07 is dated 2001-04-10, which is later than the microscope. So U16 was probably replaced, and the machine may first have run an older version. Which one is unknown. This supports the verdict but does not prove it.

## 2. Vacuum sequence and protections

| Subject | V2.01 compared with the readable V2.07 | How sure |
|---|---|---|
| Normal pump-down steps, EVAC LOCK | Same | Proven for the readable steps |
| DP: 15 min warm-up, 30 min limit, 15 min recovery | Same | Proven |
| 7 minute limit to SET-L (fault 05) | Same | Proven |
| V4 and VV1 position checks, at-rest check, faults 0B to 0F | Same | Proven |
| HT READY | Same rules, and the same hardware chain on the board | Proven |
| Vent | V2.01 has only the normal vent. HT READY goes first, then V4 must be closed, then V6 opens | Proven *[E: `ht_and_vent`]* |
| Lock procedures 15 and 16 | Missing in V2.01. What starts them in V2.07 is not readable | Unknown effect |
| Airlock | V2.01 has fewer steps and a shorter contact check | Proven. No effect without an airlock |
| PC message 77F1 | V2.01 vents. V2.07 raises a class 6 fault | Proven |
| What V2.07 does after each fault | Its routine is in the missing half | Unknown |

### Could a difference harm the machine?

- **Air reaching the hot DP:** in no simulated situation did V6 open while V4 was open to the DP. The sudden vacuum loss below is the exception, because there the air comes in by itself.
- **Venting with HT on:** HT went off about 20 ms after the vent was accepted, before any air valve opened.
- **Water, RP1, RP2, DP temperature, gauge, slow leak:** each one switched HT off and closed V4.
- **Sudden vacuum loss:** HT went off, but **V4 stayed open and no fault was shown**. VENT closed it. The readable part of V2.07 has the same condition, so it is probably no better.
- **V2.07 may correct something in its unread half.** This risk cannot be removed without a complete V2.07 dump.

## 3. The other boards and the PC

No message stopped the bus or put EVAC in a wrong state for good.

| Partner | Result with V2.01 | How sure |
|---|---|---|
| FIS V3.14 | Logs in. The vacuum, switch, fault, stage and version questions are answered | Proven *[E: `start_hot`]* |
| HT V1.21 | Follows the HT READY contact. HT does not come back by itself after a new pump-down | Proven *[E]* |
| EOS V1.34, AUTO V2.05 | No conflict seen | Proven *[E]* |
| LV V1.07 | LV mode, pressure control at 30 Pa, closing VV2 for 1 Pa, return to HV and vent from LV all work | Proven *[E: `lv_mode`, `lv_button`]* |
| LV V1.07, VV2 reports | V2.01 sends 7104 0084 and 0082, which LV V1.07 ignores. V2.07 sends 0004 and 0002. No failure came from this in the tests | Proven *[E]* |
| LV request sent twice | EVAC and LV then disagree. The PC's next vacuum question (63FF) repairs it. V2.01 does the same on any machine | Proven *[E: `lv_repeated`]* |
| PC 5.26, version | It compares no EVAC version, so it does not refuse V2.01 | Proven in the PC program |
| PC 5.26, vent option | V2.01 does not answer 4321. The PC repeats it up to 8 times, about 9 s, and beeps. The vent after that is normal | Proven *[E: `vent_option`; PC program]* |
| Host permission 4201 | Only matters with S2-3 ON. It is OFF | Proven |
| Bus lost | EVAC keeps pumping and HT stays on. A water fault still cuts HT | Proven *[E: `bus_lost`]* |

Now and then a board logs in again during a run. In the case examined it was the LV board, not EVAC, and the bus went on after about 0.1 s.

### What was simulated

22 situations, with Filipe's own FIS, AUTO, EOS, HT and LV programs and EVAC V2.01 on one simulated bus. All 59 checks passed. One of those checks is that the known weakness above is present, so "passed" there is not good news. The order of events is in [listings/scenarios.txt](listings/scenarios.txt).

| Group | Situations |
|---|---|
| Normal use | `start_hot`, `start_cold`, `ht_and_vent`, `panel`, `lv_mode`, `lv_button`, `lv_repeated`, `vent_option` |
| Faults with HT on | `fault_water`, `fault_rp1`, `fault_rp2`, `fault_dp_cold`, `fault_gauge`, `fault_leak`, `fault_leak_lv`, `fault_sudden`, `evac_reset`, `bus_lost` |
| Faults in pump-down | `fault_v2_coil`, `vv3_dead`, `s2_157`, `s2_1567` |

PC messages were put into the FIS send queue, because the SCSI link is not simulated. In `start_cold` the 15 minute warm-up was shortened.

```bash
python3 -B tools/ffy00_v201.py lv_mode
```

Without a name it runs everything, which takes about 4 minutes.

## 4. The failed pump-down

**Can V2.07 itself be ruled out as the cause? No, but nothing points to it.**

- **The A10 fault does not matter while the chip runs.** Pin 67 is address A10 only in the programmer. In the machine the processor reads its program inside the chip, and pin 67 is the VV3 output. *[Proven, H8/338 manual]*
- **The 2022 stop came from a running program.** It passed the 10 s self-test and stopped at 10.46 s. V2.01 with the switches **of that time** (S2-5 ON) stops at 10.45 s with fault 37. *[Inferred match]*
- **S2 has been corrected since.** It now has only 1 and 7 ON, so the airlock path that gave fault 37 no longer runs. Whether a pump-down was tried after the change is not known.
- **Still possible:** a damaged VV3 output, or a fault in the unread half. *[Unknown]*

**Would V2.01 help the diagnosis?** Yes, as a second opinion, because all its fault codes are known. It would not find a fault that V2.07 hides from the machine's sensors, and it costs a new chip. Try the original first and compare.

**With the switches as they are now (S2-1 and S2-7 ON, S2-5 and S2-6 OFF), the 2022 fault 37 cannot recur, and neither can fault 0A.** Both need switches that are now off. So the self-test should pass at ~10 s. These are V2.01 emulator times for a **cold** start; V2.07 should be close, but that is inferred.

| Seen on FH after LD3 lights (cold start, S2-1 and S2-7 ON) | Meaning in V2.01 |
|---|---|
| FT1 lights at ~10 s, then VV4, then V1, and it carries on | Normal. The self-test passed |
| Stops within ~1 s | 01 water, or 09 gauge open |
| Stops at ~1.6 s | 07 RP1, or 12/13 (V5 or V8 monitor) |
| Stops at ~5 s | Self-test: 0B (V1/V2/V3/V6/V7 on at rest, or V5/V8 off), 0C (V4 not closed), **0D (FT1/VV2/VV3/VV4 on at rest, or VV5 off)**, 0E (VV1 not closed) |
| Stops at ~7.6 s | 08 RP2 |
| Passes 10 s, then stops ~15 min in **as PRE EVAC starts**, with VV3 never lighting | **31: VV3 will not switch on** (output pin 67, driver U5, coil, cable) |
| ~3 min into EVAC (so ~18 min in), V7 lit, V4 never opens | 27 |
| Vents by itself after 7 min of PRE EVAC | 05 |
| VV3 lights when PRE EVAC starts and pumping goes on | The VV3 output works |

**Cold start, not hot.** The self-test (0A–0F, 01, 07–09, 12, 13) is in the first ~10 s. The pumping checks (VV3 at 31, V4 at 27, SET-L at 05) come only after the **15-minute DP warm-up**, when V2, V3 and VV3 are first used. So VV3 is not exercised in the first minutes at all; watch for it at the start of PRE EVAC, about 15 minutes in.

If the original pumps down normally, there is no reason to change the chip.

## 5. If a V2.01 chip is wanted

**A better choice, if it can be found, is a V2.07 chip or dump from another microscope.** aToms has V2.07.

### The chip

| Part | Usable? |
|---|---|
| **HD6473388CP10** (H8/338, 48 KB, PLCC-84, one-time) | **Yes.** Also with a V at the end (lead-free) *[inferred]* |
| HD6473388 with other letters, such as F10 | No, another package |
| HD6473378CP (H8/337) | No, 32 KB. V2.01 uses addresses up to 89A1 |
| HD6433388, HD6413388 | No, mask ROM or no ROM |
| HD6473388CG, windowed and erasable | Another package and another adapter. Whether it fits the FH socket is unknown |

The board runs at 9.83 MHz, so a 10 MHz part is needed. A one-time chip cannot be corrected: buy at least two, and check that they are blank before use.

**Availability on 2026-12-23:** the search found the CP10 only on [catalogue pages](https://www.datasheets.com/renesas/hd6473388cp10), with no confirmed stock. The stock found was for the [QFP version](https://suntsu.com/product/integrated-circuits/microcontrollers/hd6473388f10/), which does not fit. Parts sold as new may be used or relabelled.

### Programming

| Item | Value *[H8/338 manual, chapter 13]* |
|---|---|
| Programmer setting | HN27C101, **byte programming only**, no page programming |
| Supply | 6.0 V ± 0.25 V |
| Programming voltage | 12.5 V ± 0.3 V, on chip pin 12 |
| Pulse | 0.2 ms |
| Temperature | 25 °C ± 5 °C |
| Addresses C000 to 1FFFF | **Must stay FF**, or the chip may become impossible to program or verify |
| Afterwards | The manual advises 48 h at 150 °C without power, then a new check |

**Do not program a dump file as it is.** Make the image first. This keeps the 48 KB program and sets everything above to FF, whatever the dump holds there:

```bash
python3 -B tools/make_image.py ../../../Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin EVAC-V2.01-image.bin
```

After programming, read the new chip twice and check each read:

```bash
python3 -B tools/make_image.py --check ../../../Firmware/terminus/FH/EVAC-FH-U16-V2.01-PS00009.bin READ.bin
```

### Can Filipe's adapter do it?

**Perhaps. The wiring is right, but it has only been used for reading.** Checked in the design files of [H8-300-eeprom-adapters](https://github.com/FFY00/H8-300-eeprom-adapters):

- Programming voltage, program pulse, CE, OE, all address and data lines and all supply pins go to the right chip pins. *[Proven in the design]*
- It ties chip pins 5 and 6 to the supply. The manual says to leave them open. *[Effect unknown]*
- It has no capacitors at the chip. Programming is more sensitive to that than reading. *[Inferred]*
- Which programmer Filipe has, and whether it can do byte programming at these voltages, is unknown.
- The adapter's A10 path must be shown to work first, by a good read of another chip of this type.

Ready-made alternatives: Hitachi's adapter HS338ESC02H, or [Dataman SDP-H338-84](https://www.dataman.com/sdp-h338-84.html), which a search result describes as made for this chip. That page could not be opened, so ask the seller. The Elnec BeeProg2 list was searched and does not name the HD6473388, only smaller chips such as the HD6473337CP.

## A safe first test

Do steps 1 and 2 with the **original chip**. Go on only if it fails and the reason points to the chip.

**1. Before power**

1. **Refit the missing ground wires first.** Three thick green wires to the desk's ground bar TM2 are off in the 2026 photos: BJ TM2 "GND(+5V)" (W189), CE TM2 (W188) and CE TM3 (W254), on sheet 3. Also check the column grounds TM10 → TM9 (W184, W185). Without them these boards return their current through thin 0 V wires, which can give wrong readings, noise or damage. See [the missing ground wires](../../../sem-ffy00.md#three-ground-wires-are-missing). FH has no such wire, so this does not explain the 2022 failure, but put them back before power regardless.
2. Mains off and isolated. Do the [checks on the FH board](../../../sem-ffy00-photos.md#vacuum-board-fh): R53, the leads of U18, U20 and TR21, and the joints at U1.
3. **The drivers burned once, so find out why before trusting the new ones.** With the **mains plug pulled** (the LV power box stays live with the breaker NB1 off, so the plug is the only safe isolation; then discharge C1 and C2 inside it), do the [driver-overheating checks](../EVAC-V2.01/1-hardware.md#checks-for-the-overheating-power-off-first): the VV3 and V8 coils and their capacitors, the series resistors R9/R13/R37, the clamp pins 9/16 to +24 V, and the driver seating. The full reasoning — the VV3 capacitor is the leading U5 suspect, not FT1 — is in [why the FH drivers overheat](../EVAC-V2.01/1-hardware.md#why-the-fh-drivers-overheat-filipes-board).
4. S2-1 and S2-7 ON, all others OFF.
5. Cooling water running, column closed, no sample that matters.
6. **Disable HT by unplugging BJ1** (the HT READY cable) with the power off. An open contact means "not ready", so the HT board refuses HT. Follow the [warnings for the HT board](../../BJ-high-voltage/HT-V1.21/3-troubleshooting.md) first. **Never bridge BJ1.**
7. Film the FH LEDs from the moment of switching on, **and keep filming until pumping starts or it stops.** The decisive VV3 step is about 15 minutes in, at the start of PRE EVAC, not in the first few seconds.

**2. Pump-down with the original chip**

1. Switch on and start from a **cold DP**. The warm-up then takes at least 15 minutes with V4 closed.
2. The self-test is the first ~10 s; compare it with the table in [part 4](#4-the-failed-pump-down). Then **wait out the 15-minute warm-up and watch PRE EVAC**, because VV3 is first used there. Film the whole way through.
3. Stop conditions are below.

**3. Changing the chip, only if needed**

1. Mains off, wait until all LEDs are dark. Wear a wrist strap.
2. Photograph U16 and its pin 1 mark. Lift it with a PLCC extractor.
3. Put the original in conductive foam in a labelled box. **It does not go back into a programmer in any mode but reading.**
4. Fit only a chip that passed the check twice. Match the pin 1 mark.
5. Repeat part 1, then part 2.

**4. After a good pump-down**

1. Leave it at HT READY for a while. LD2 on FH must be on.
2. VENT, and check that V4 goes dark before V6 lights. Pump down again.
3. Test LV mode only after that.
4. Power off, plug BJ1 in, and try HT last, at the lowest voltage.

**Stop at once if:**

| Seen | Do |
|---|---|
| V4 and V6 lit together | Switch the machine off |
| The vacuum is lost but V4 stays lit | Press VENT. If V4 does not go dark, switch off |
| CW1 dark, or no water flow | Switch off, and restore the water before the DP gets hotter |
| RP1 or RP2 stops, burning smell, very loud pump | Switch off |
| Any LED pattern you cannot explain | Switch off, and look at the film |

After switching off with a hot DP, **keep the cooling water running** until the DP is cold.

**To go back:** power off, refit the original chip, S2 unchanged. V2.01 stores nothing on the board that V2.07 would have to undo. *[inferred]*

## Still open

| Question | What settles it |
|---|---|
| Does the original pump down with S2-1 and S2-7 ON? | Part 2 of the test |
| What is in the missing half of V2.07? | A complete dump, from this chip or from aToms |
| Which EVAC version did this microscope start with? | A service report or an old photo of U16. The PC backups of 2002 do not say |
| Can Filipe's programmer and adapter program this chip? | The programmer's model, then a trial on a spare blank chip |
