# What the manuals say

Facts from the JSM-5600LV instruction manual (1999) that matter for repair and use. Page numbers are the printed ones. Where another book differs, that is said. **Nothing here was measured on a microscope of ours.**

## Agrees or disagrees with our findings

| Point | Manual | Our finding | Result |
|---|---|---|---|
| Valves V1 to V8, VV1 to VV6 in each state | Table on 2-13 | [EVAC firmware](../Boards/FH-vacuum/EVAC-V2.01/1-hardware.md) | Agree |
| Warm-up | About 20 minutes | Set by the diffusion pump temperature | Agree |
| VENT and EVAC lamps both flash | Rotary pump failure, 3-6 | Same in the firmware | Agree |
| Pressure search gives up | After 5 minutes | 315 s in the [LV firmware](../Boards/FP-low-vacuum/LV-V1.07/2-operation.md) | Agree |
| Live picture | 15.75 kHz lines, 60 Hz, black and white, 1 V, 75 Ω *[JSM-5600 manual 1-7]* | The same, calculated from the [GAL chips](../Boards/NP-image-memory/GALs/README.md) | Agree |
| **Fuses F2, F3, F7, F9** | 10, 8, 8 and 3 A, 5-17 | Drawing PK02100 says 8, 10, 3 and 2 A | **Disagree, not settled.** In terminus' photo the panel shows only the names F7 to F9, no values. For F2 an owner's report supports the drawing: the heater is [100 V, 600 W](../Research/owners-and-repairs.md#diffusion-pump-heater), so 6 A. **The drawing is more likely right:** its sheet was checked again on 2000-08-14, after the manual of 1999 *[stamp on sheet 1; inferred]*. Read the value on the fuse that is in the machine, and do not fit a larger one than the lower of the two until this is settled |
| Resolution in low vacuum | 5.0 nm | The brochure in our files says 4.5 nm. [JEOL's brochure of 1997](../Research/jeol-documents.md#jeols-brochure-and-pages-against-our-manual) says 5.0 nm | JEOL's figure changed: 5.0 nm in 1997, 4.5 nm for the same model on its Japanese page of 2001. No effect on repair |
| Lowest pressure in low vacuum | 10 to 270 Pa adjustable, and a fixed 1 Pa mode | Brochure says 1 to 270 Pa | Same thing, worded differently |

F4 (3 A) and F8 (5 A) are the same in both.

## Starting and stopping

1. Cooling water on, 1.5 to 2.0 l/min.
2. Breaker on.
3. Key to START, then let go. It returns to ON. *[3-2]*
4. Wait about 10 s, then start the PC.
5. The state goes from Wait to HT Ready in about 20 minutes.

| State on the screen | Meaning |
|---|---|
| Wait | Diffusion pump oil is heating |
| Vent | Chamber and column are being filled with air |
| Pre Evac | Rough pumping |
| Evac | Fine pumping |
| HT Ready | High voltage may be switched on |

**Stopping:** close the program, shut down the PC, key to OFF, breaker off, **wait 15 minutes, then close the water**. *[3-3]*

**In a very cold room** the rotary pump can draw too much current and its protector stops it. *[3-2]* The motor is hot right after that. *[3-6]*

**If the rotary pump does not start** *[3-7]*: key OFF, check room temperature and water, then **press the manual reset button on the pump** and start again. It is on the side of the motor housing, on the left when you look at the end with the oil gauge. If it still does not start, the fuse is probably blown. The LV has two such pumps, so check both *[inferred]*. A tripped protector does not explain the [2022 failure](../sem-ffy00-history.md#the-video-of-2022-12-11), where a pump signal was present until the shutdown.

| Lamp | Flashing | On |
|---|---|---|
| VENT | Air is being let in | At air pressure |
| EVAC | Pumping | Ready |
| Both | [Rotary pump failure](#alarms) | |

*[2-11]* After pressing VENT, wait about 30 s before pulling out the stage. *[3-13]*

### If the cooling water fails

> **⚠ Do not rely on the microscope switching itself off.** The manual says so in one place, but its own instructions and the drawings disagree. Nobody has tested it on this model. **Switch it off yourself:** close the program, shut down the PC, MAIN POWER key to OFF. *[3-5]*

| Source | What it says |
|---|---|
| Safety pages, "General cautions", PDF page 10 (page 7 in the JSM-5600 book, same words) | "the main power is shut down automatically" after a water failure. No model or option is named |
| 3-5, what to do after a water failure | The PC still runs and shows COOLING WATER FAILURE. **You turn MAIN POWER off yourself,** so it was still on |
| 3-117, troubleshooting | Lists a water failure as a reason why the *evacuation system* has no power |
| 1-7, specifications | Only that a protection against water failure exists |
| Drawings | Pumps, valves and DP heater lose their supply. The electronics, the PC outlets and the high voltage do not. [Details](../Hardware/power-on-and-interlocks.md) |

**Most likely only the vacuum system stops,** and the safety page uses "main power" loosely. *[inferred]* The drawings also show **no flow switch**, only a thermostat, so the stop comes when the water circuit gets warm and not when the flow stops. *[S: 43]*

**Other machines agree with that.** On a JSM-5610LV, the successor, lost water stopped both rotary pumps and made both lamps blink. On a JSM-6060 the vacuum system locked at once when the water sensor was unplugged, and the PC stayed on to show the message. JEOL's manual of the next model, the JSM-6360, has the same sentence on its safety pages, but its error list says that only the supply of the evacuation system is cut. Only JEOL's much older machines switched off completely. [Sources, and a test that would settle it](../Research/cooling-water.md)

After a water failure let the water run for 5 minutes before starting again. *[3-5]*

## Safety warnings that matter for the repair

- **Never remove a ground wire or move it to another place. Risk of electric shock.** Three are [missing on Filipe's machine](../sem-ffy00.md#three-ground-wires-are-missing).
- **Never pull the hose off the rotary pump while it runs.** Diffusion pump oil would flow back into the column and cause serious damage.
- **With the optional ion pump, people with a pacemaker must keep well away,** because of its magnetic field. The books give this warning only for that option.
- **Do not turn the four alignment screws at the foot of the column.** *[3-43, 5-2]* Putting them right needs the service manual.
- The scintillator ring carries 10 kV. Skin oil or cotton fibres on it cause discharges.
- **Do not use the outlets on the microscope for other equipment.**
- Properly installed, the machine makes no unusual noise. If it does, stop it.

## Alarms

| Message | What the manual says |
|---|---|
| DP HEATER FAULT | Call JEOL. The heater test is below |
| COOLING WATER FAILURE | Check the water, run it for 5 minutes, restart |
| RP FAULT | Call JEOL. Both lamps flash. Thermal protector or fuse. The protector has a [reset button on the pump](#starting-and-stopping) |
| VALVE CONTROL FAILURE | Two causes. The automatic pressure search did not finish in 5 minutes, or the needle valve locked during the search. After a lock, closing the message frees the valve and the pressure ends at about 100 Pa (800 µm orifice) or 250 Pa (400 µm). *[3-61]* |

What they really mean inside is on the [vacuum](../Boards/FH-vacuum/README.md), [low vacuum](../Boards/FP-low-vacuum/README.md) and [PC message](../Software/5.26/3-messages-and-troubleshooting.md) pages.

**Causes the manual gives for slow or no pump-down:** loose parts, wet or gassing specimen, twisted or dirty O-rings, torn O-rings, a freshly cleaned Wehnelt, too little or old pump oil, broken diffusion pump heater or blown fuse. *[3-117]*

## Bad picture

What the manual lists, shortened. *[3-118, 3-119]*

| Picture | Causes to check |
|---|---|
| None | HT off, signal not SEI, contrast and brightness, gun not aligned, filament heating too low, objective aperture off centre, filament broken |
| Not sharp | Astigmatism, spot size too large, gun not aligned, specimen tilted, kV too low, aperture foil old, column dirty |
| Noise or distortion | Specimen charging, spot size too small, wrong kV, specimen or parts loose, magnetic field, load current changing, aperture foil old, column dirty, **scintillator worn** |

**Picture without the PC:** the plain JSM-5600 has a BNC socket for a TV monitor with this signal. The LV manual does not list it, but the [drawing](../Communication/pc-to-hardware/1-links.md#live-picture) shows VIDEO 2 as a BNC socket on the rear. A monitor for 525 lines and 60 Hz there would show whether the fault is in the microscope or in the PC. *[inferred, not tried]*

Astigmatism that comes back after every correction means a worn aperture foil or a dirty column. *[3-46]*

## Aligning the column

Order: gun, objective aperture, astigmatism. *[inferred from what each step needs]*

**1. The gun by hand,** when the automatic does not work *[3-39]*:

1. Tilt and shift X and Y to the middle.
2. Heating just below the orange area. Adjust **tilt** for the brightest picture.
3. Heating to the left end, then slowly up. Near the middle there is a first, short bright peak. Go on until the brightness no longer rises, then **a little back**. More only shortens the life of the filament.
4. For spot sizes above 50 also: *Tools, Lens Reset*, then **shift**, then **tilt** for the brightest picture. Repeat a few times.

**2. The objective aperture** *[3-43, 3-44]*. Check it after changing the aperture, or after a large change of kV, working distance or spot size.

1. About ×10,000, and focus.
2. *Tools, OL Wobbler*. The focus now swings and scan 1 starts.
3. If the picture moves sideways, turn the X and Y knobs of the aperture until it moves least.
4. Wobbler off, then *Tools, Lens Reset*. The picture goes away for about 2 s.
5. Repeat once. If the picture stays unsharp, the foil is old or the column is dirty.

**3. Astigmatism** *[3-45, 3-46]*. Use a magnification a little above the one you need, at least ×5,000 to ×10,000. Focus, set *Stigm X* and *Stigm Y* for the sharpest picture, *Lens Reset*, and repeat. If the picture smears in one direction below focus and in another above it, there is still astigmatism.

**The aperture knob:** clockwise goes 0, 1, 2, 3. To go back, pull it, turn it counterclockwise to the stop, then step forward again. *[2-4]* JEOL aligns position 2 at the factory.

**Bias:** coarse and fine each run from 0 to 255. It can be stored only at 30, 25, 20, 15, 10, 5, 3, 2.5, 2, 1.5 and 1 kV. *[3-41, 3-42]*

## Pump-down

Which valves are open. *[2-13]*

| State | High vacuum | Low vacuum |
|---|---|---|
| Pumping the diffusion pump (DP BACK) | V1, V5, VV1, VV4 | Same |
| Rough pumping (PRE EVAC) | V2, V3, V5, VV1, VV3, VV4 | V2, V3, V5, VV3 |
| Fine pumping (EVAC) | V1, V4, V5, V7, VV1, VV4 | V1, V4, V5, V7, VV2, VV3 |
| 1 Pa mode | | Same as above without VV2 |
| Venting | V1, V2, V5, V6, VV1, VV4 | Same |
| LOCK | V5 | V5 |
| Switched off | V8, VV5 | V8, VV5 |

- V8 and VV5 are open without power, so **their lamp on means closed**.
- V7 drives V4, and VV4 drives VV1. V4 and VV1 are the large piston valves.
- VV6 is the needle valve. It is drawn as free in every state.
- The plain JSM-5600 has V1 to V8 only.

The flow chart gives the same order with times and limits:

| Step | Wait for |
|---|---|
| LOCK, V5 open | 10 s |
| VV4 and VV1 open | 8 s, then V1 opens |
| DP BACK | Diffusion pump at 60 °C or more |
| V1 closes. Rough pumping if the chamber is above 26 Pa | 26 Pa or less |
| V7 and V4 open | 8 s, then V1 opens |
| Fine pumping | 0.013 Pa or less, then 10 s more, then HT Ready |

The chart is a general JEOL one. It names no model.

## Speed and limits

| Item | JSM-5600LV | JSM-5600 |
|---|---|---|
| Time from air to ready | 1 min 40 s, low vacuum 1 min 30 s | About 2.5 min |
| Rotary pumps | Two, 100 l/min each | One |
| Diffusion pump | 420 l/s | |
| Best pressure in the gun | 10⁻⁴ Pa range, 10⁻³ Pa range with 27 Pa in the chamber | 10⁻⁴ Pa range |
| Guaranteed resolution | 3.5 nm at 30 kV and 6 mm (SEI), 5.0 nm at 30 kV and 8 mm in low vacuum | |
| Power | 100 V ±10 %, 3.0 kVA. The voltage may drop by at most 3 % under load | 2.5 kVA |
| Weight, all parts | 536 kg. [JEOL's 1997 brochure](../Research/jeol-documents.md#jeols-brochure-and-pages-against-our-manual) says about 513 kg | 483 kg |
| Beam current | 10⁻¹² to 10⁻⁶ A | |
| Magnification, voltage | ×18 to ×300,000 in 136 steps, 0.5 to 30 kV in 53 steps (0.1 kV steps up to 3 kV, 1 kV above) | Same |
| Fine image shift | About ±10 µm at 30 kV and 20 mm | Same |

| Supply | Needed |
|---|---|
| Ground | 100 Ω or less |
| Water | 2 l/min, 0.05 to 0.2 MPa, 15 to 25 °C. Tap 14 mm outside or Rc 1/4, drain 25 mm inside |
| Room | 15 to 25 °C, 60 % humidity or less, 2.5 × 2.5 m, 1.8 m high, door 850 mm |
| Stray magnetic field | 0.3 µT or less |
| Floor vibration | 2 µm or less above 5 Hz |

| Part | Weight |
|---|---|
| Column unit | 260 kg |
| Desk | 195 kg |
| Rotary pump | 23 kg each |
| Foreline trap | 25 kg |
| Stage | 21.5 kg |
| Electron gun chamber | 14.3 kg |
| Condenser lens section | 15 kg |

## Settings for normal use

**Load current to expect** at correct filament heating *[3-41]*:

| kV | 15 to 30 | 10 | 5 | 2.5 to 3 | 1.5 to 2 | 1 |
|---|---|---|---|---|---|---|
| µA, about | 85 | 75 | 60 | 50 | 45 | 40 |

- Above 150 µA the program shows a warning. A broken filament gives the same message.
- Coarse bias cannot be changed at 2 kV or less.
- **Filament tip:** about 0.2 mm behind the Wehnelt surface. Spacers with 2, 3 and 4 lines are 2.0, 2.1 and 2.2 mm. The factory fits 3 lines. A thinner spacer gives a brighter beam and a shorter filament life. *[4-11]*
- **The Wehnelt is very hot after use.** Wait about 1 hour before touching it. *[4-7]*
- An unstable load current can come from a whisker on the filament, a dirty Wehnelt, or one that was just cleaned. *[3-117, 4-9]*
- Automatic gun alignment works only with the SEI signal and in high vacuum.
- Spot size runs from 0 to 99. About 20 is normal, about 30 in low vacuum.

| Working distance, mm | 5 to 10.9 | 11 to 17.9 | 18 to 29.9 | 30 to 44.9 | 45 to 48 |
|---|---|---|---|---|---|
| Lowest magnification | ×70 | ×50 | ×35 | ×25 | ×18 |

**Low vacuum:** 10 to 20 kV, working distance 10 to 15 mm. Dry specimens 20 to 30 Pa, wet ones 50 to 70 Pa. Magnification up to about ×5,000, aperture 2. *[3-55, 3-56]*

Order of work: align the gun and find the specimen in **high vacuum with SEI**, HT off, switch to low vacuum, set the pressure, detector to position 1, HT on. For a wet specimen do all of this with a dry dummy first, then vent and put the wet one in. More pressure means less charging but a darker picture.

| Orifice | Range |
|---|---|
| 400 µm, kept in the tool box. Needed for 130 Pa and more | 1 to about 270 Pa |
| 800 µm, fitted at the factory | 1 to about 130 Pa |

**Changing the orifice:** detector to position 3, vent, pull out the stage, turn the orifice counterclockwise seen from below with its tool. *[3-58]* Then choose the same orifice in the program. *[3-57]* A dirty orifice gives astigmatism or a dark picture, like a dirty aperture. *[4-18]*

**Backscatter picture:** working distance 10 to 20 mm, 15 to 25 kV, spot size 20 to 30, aperture 1 or 2. *[BEIW manual p. 9]*

| Detector position | Use |
|---|---|
| 1 | Composition, topography, shadow |
| 2 | Shadow only, stronger relief |
| 3 | Out |

Composition is A + B, topography A − B, shadow A + B + C, where A, B and C are the three detector elements. *[BEIW manual p. 2, 3]* So if only the shadow picture is wrong, suspect element C or its amplifier. If topography is flat but composition is good, A and B may be giving the same signal. *[inferred]* In a good composition picture heavy elements are bright. In a shadow picture the light seems to come from the right.

**Objective aperture:** position 1 is 30 µm, 2 is 60 µm, 3 is 120 µm, 0 is none.

**Stage:** X 80 mm, Y 40 mm, Z 5 to 48 mm, tilt −10 to +90°, rotation endless. Centre is X 23, Y 25 mm. The [motor stage window counts differently](#how-far-the-stage-may-go). With the backscatter detector inserted, stay at 8 mm or more. The specification page allows 32 mm holders from 6 mm *[1-3]*, but the table on 2-9 starts at 8 mm. **Use 8 mm.**

**Largest specimen:** 152 mm across fits in. The beam reaches every point of one up to 125 mm, with rotation. *[1-3]* If a specimen stands higher than its holder, enter the height (0 to 43 mm) as *Specimen Height* in *Setup, Auto Functions*. It makes automatic focus faster *[3-35]*. Subtract it yourself from the distances below.

## How far the stage may go

**Outside these limits the stage or the holder can hit the objective lens.** The motor stage controller [knows none of them](../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#who-keeps-which-limit), and when you turn the knobs by hand nothing checks them. Z is the working distance. They hold for a specimen that is not higher than its holder *[the BEIW manual says so for its table]*.

Allowed tilt in degrees:

| Z | 10 mm specimen | 32 mm specimen | 10 mm holder, detector in | 32 mm holder, detector in | 51 mm holder, detector in |
|---|---|---|---|---|---|
| 6 mm | 0 to 10 | no | no | no | no |
| 8 mm | 0 to 30 | 0 to 15 | 0 to 10 | 0 to 10 | 0 to 10 |
| 10 mm | not listed | not listed | 0 to 15 | 0 to 15 | 0 to 10 |
| 15 mm | −10 to 45 | −10 to 30 | −10 to 30 | −5 to 25 | −5 to 25 |
| 20 mm | −10 to 55 | −10 to 35 | −10 to 45 | −10 to 35 | −10 to 35 |
| 30 mm | −10 to 60 | −10 to 45 | −10 to 60 | −10 to 45 | −10 to 45 |
| 40 mm | −10 to 65 | −10 to 65 | −10 to 65 | −10 to 65 | −10 to 55 |
| 48 mm | −10 to 90 | −10 to 90 | −10 to 70 | −10 to 70 | −10 to 70 |

*[Manual 2-9, the same in both books; BEIW manual p. 8. "Detector in" is position 1 or 2]* For a Z between two rows, use the row with the smaller Z *[inferred]*.

> **⚠ With a motor stage, do not type the manual's X and Y into the stage window.** The window counts from the centre, and the other way round: x = 23 − X, y = 25 − Y. Typing the manual's centre, 23 and 25, would send the stage to the corner X 0, Y 0. Z is the same in both.

| Specimen | Manual X | Manual Y | Stage window x | Stage window y |
|---|---|---|---|---|
| 10 mm | 18 to 28 mm | 20 to 30 mm | −5 to 5 | −5 to 5 |
| 10 mm, tilted more than 70° | 18 to 28 mm | 20 to 25 mm | −5 to 5 | 0 to 5 |
| 32 mm | 7 to 39 mm | 9 to 40 mm | −16 to 16 | −15 to 16 |
| 32 mm at Z = 48 mm | 7 to 39 mm | 9 to 25 mm | −16 to 16 | 0 to 16 |

*[Manual columns 2-9.]* The window columns are calculated. The formula is [read from the PC program](../Boards/EF-motor-stage/STAGE-JV4.01/2-operation.md#directions). That the manual's X and Y are the numbers of the motor stage controller is *[inferred]*: the manual's drawing on 2-9 puts the specimen centre at X 23, Y 25, which is where the window shows 0, 0, and the travel is the same. The manual does not describe the stage window. **Before relying on it, move to 0, 0 at a large Z and see whether the specimen centre is under the beam,** then check the direction of X and Y with small moves.

- **At 90° tilt, Y moves the specimen up and down,** so it can run into the lens. *[2-8]*
- **Below 8 mm use only the 10 mm holder.** *[2-8]*
- **Put the detector at position 3 (out)** before you change to a setting its columns do not allow. *[inferred]*
- **The large holders of 51 and 76 mm need 10 mm or more.** With the older BEIS detector in, no tilt at all is allowed. *[T330-LGSHL]*

**Large holders, 51 and 76 mm, no detector in.** The leaflet is for an older stage. X and Y are already swapped here, as it asks for the JSM-5600LV. They are the manual's X and Y. In the stage window X 0 to 10 is x 13 to 23, X 10 to 80 is x −57 to 13, and Y 0 to 10 is y 15 to 25 *[calculated, inferred as above]*.

| Z | Tilt at X 0 to 10 mm | Tilt at X 10 to 80 mm |
|---|---|---|
| 10 to 14 mm | 0 to 20° | 0 to 20° |
| 15 to 19 mm | 0 to 25° | 0 to 30° |
| 20 to 24 mm | 0 to 25° | 0 to 35° |
| 25 to 29 mm | 0 to 25° | 0 to 40° |
| 30 to 34 mm | −10 to 25° | −10 to 45° |
| 35 to 39 mm | −10 to 25° | −10 to 50°, up to 60° at Y 0 to 10 mm |
| 40 to 47 mm | −10 to 25° | −10 to 55°, up to 90° at Y 0 to 10 mm |
| 48 mm | −10 to 25° | −10 to 60°, up to 90° at Y 0 to about 10 mm |

The BEIW table above is stricter for the 51 mm holder at some distances. Use the stricter one when that detector is in.

- Automatic gun alignment does not start while the signal is BEIW. Choose SEI first. *[BEIW manual p. 9]*

## Scan times

At 50 Hz mains. At 60 Hz, scans 3 and 4 are faster by 5/6.

| Scan | Line | Picture | Size |
|---|---|---|---|
| 1 | 0.256 ms | 0.064 s | 320 × 240 |
| 2 | 0.256 ms | 0.128 s | 640 × 480 |
| 3 | 20 ms | 10 s | 640 × 480 |
| 4 and photo | 80 or 160 ms | 80 or 160 s | 1280 × 960 |

Slow scans follow the mains. If scan 1 and 2 work and scan 3 and 4 do not, suspect the mains sync. *[inferred from the line times]*

## For writing software

What the program lets a user set. The commands behind it are on the [PC link pages](../Communication/pc-to-hardware/README.md).

| Item | Range |
|---|---|
| Spot size | 0 to 99 |
| Bias, coarse and fine | 0 to 255 |
| Averaging for view and scans 1 to 3 | 1 to 255 pictures |
| Automatic contrast and brightness level | −4 to +4 |
| Specimen height | 0 to 43 mm |
| Shadow level of the backscatter picture | 1 to 10 |
| Scan rotation | −180 to +180° |
| Working distance list | 6, 8, 10, 20 and 48 mm |
| Signals | SEI, BEIW, XR1, XR2, REF, AUX |
| Users, names, recipes | 20, up to 8 characters, 100 recipes each |

- *View* means lowest magnification for this working distance and scan 2. *[3-27 in the JSM-5600 manual]*
- Freeze stops scans 1, 2 and view at once. Scan 3 finishes its picture first. Scan 4 and photo freeze by themselves. *[3-29, same]*
- With *Merge text* the data line becomes part of the saved picture. Without it, the data goes to a separate file.
- Reports made before program version 3.00 need `Conv.exe` from the CD. The report function gives an error if no Windows printer driver is installed, even when there is no printer. *[3-91]*
- The books print 640 × 320 for the full picture and 320 × 160 for half size. The scan table and the brochure say 640 × 480, so this is a misprint.
- External scan: TTL high is off, low is on. *[2-34]*
- In low vacuum the data line shows the chamber pressure in place of the image type. *[1-6]*

## Maintenance

| What | When or how |
|---|---|
| Rotary pump oil | Check level and colour every 3 months. *[3-1]* |
| **Foreline trap** | **Bake every 72 hours of MAIN POWER time.** High vacuum only, timer at 30 min, then 30 min cooling. Do not switch to low vacuum meanwhile. It keeps oil mist from the chamber's rotary pump out. A smell while it heats is normal. *[4-20]* |
| Anode, column liner | Clean every 1 to 2 years |
| Diffusion pump heater | It is near 300 °C. Water for at least 30 min after a failure. Power off, unplug it, measure between the pins for an open heater. *[5-14]* |
| Fuses F2 to F9 | Behind the rear cover of the desk. Key and breaker off first. *[5-17]* Both books and the drawing agree on what each one feeds, only the values differ |
| Outlet fuses | Two on the rear panel with the PC outlets, 8 A and 5 A, one for each pair of outlets. *[5-18]* |
| Foreline trap fuse | 10 A, under the trap's cover, below its own breaker. The timer knob comes off with the cover. *[5-19]* |
| Stage removal | First X 0, Y 0, R 0, T 0, Z 35. With a motor stage the window should then show x 23, y 25 *[inferred]*. Unplug the Z sensor cable. Do not lift it by the X and Y shafts |
| Z sensor cable | Connect only with the power off |
| Detector | 10 kV on the scintillator ring. After work on it, stay at HT Ready for 30 min before using it |
| Light pipe of the detector | Clean with alcohol only. Never blow air straight at the scintillator tip, its metal layer comes off. *[5-11, 5-12]* |
| Taking the column apart | Vent first, **then switch off, before pulling the pole piece**. With the power on it is "very heavy" and can break. *[5-2; the lens magnet pulls on it, inferred]* |
| **Hissing that does not stop after assembly** | An air leak. Tighten the screws of the gun chamber and the evacuation pipes again. *[5-5, 5-9]* |
| Scan coil | **Mark its position with ink before taking it out,** and refit it to the mark. Two screws of the condenser section fit its threaded holes and lift it about 10 mm, then pull it straight up. Refit the teflon sheet at the electrode and do not trap the wires. Afterwards JEOL asks for an alignment from the service manual. *[5-7 to 5-9]* |
| Pole piece | Note which way parts A, B and the spacers face. Fit a new aperture foil. *[5-4, 5-5]* |
| Aperture foil | Knob to 0 before taking the aperture out. The notch of the foil goes to the top. *[4-16, 4-17]* |
| Detector after refitting | Loosen the cap, push the photomultiplier socket in until the light pipe goes no further, close the cap. Do not cut lead wire B. *[5-11, 5-13]* |
| Diffusion pump heater, refitting | Nut A finger tight only, no tool. *[5-15]* |
| Cleaning column parts | Film gloves. Lint-free gauze or cotton sticks with cleaning liquid. Metal polish only where the liquid fails, never on threads or fine parts. Tighten several screws a little at a time, in turn. *[4-1 to 4-6]* |
| O-rings | Clean, very little vacuum grease, not twisted. Check that the gun's O-ring has not slipped when you close it. *[4-12]* |

## Options

| Option | Points that matter |
|---|---|
| Backscatter detector BEIW | Working distance 8 to 48 mm, 1 Hz to 120 kHz, two gain steps. Not together with BEIC or BEIR, or with an optical microscope or cathodoluminescence detector in place |
| Scan rotation SRT | ±180°, follows the working distance |
| Large images EIM | Software key only |
| Operation keyboard OKB | The T/Z and R switches work only with a motor stage |
| External scan | Through ES on a BNC panel. A low TTL level hands the scan over |
| Others in the brochure | Photo recorder, scaler, motor stage, airlock, cooling stage, probe current detector, X-ray beam controller, EDS, WDS |

## Not in these books

Trimmer settings, test voltages, alignment of the electronics, and spare part numbers. They belong to the service manual, which we do not have.
