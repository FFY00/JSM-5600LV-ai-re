# EVAC hardware

Board FH, "EVAC. CTRL B.", PK02151, schematic sheets 44–46. Wiring: sheets 43 (standard) and 57–58 (LV). Source marks are explained in the [README](README.md#how-far-to-trust-each-statement).

## Valves and the MCU

U16 is a Hitachi H8/338 (HD6473388CP, PLCC-84). **Port bit 0 = valve energised = LED on.** The two loads marked "high" are the opposite. *[S: 44–46; F: listings]*

| Valve | Job | Port | MCU pin | Driver | Connector (+ / −) | Current monitor |
|---|---|---|---|---|---|---|
| V1 | Manifold to DP backing | P1.0 | 78 | U1 | FH13 7 / 6 | U10 → P3.0 |
| V2 | Roughing, column side | P1.1 | 77 | U1 | FH13 9 / 8 | U10 → P3.1 |
| V3 | Roughing, manifold side | P1.2 | 76 | U1 | FH13 11 / 10 | U10 → P3.2 (voltage only) |
| V6 | Vent, between V2 and V3 | P1.3 | 75 | U3 | FH13 13 / 12 | U10 → P3.4 |
| V7 | Pilot for V4 | P1.4 | 74 | U3 | FH13 15 / 14 | U10 → P3.5 |
| **V4** | Main valve, DP to column | none | none | moved by V7 | position switch on FH3 | U4 → P3.3, P3.2 |
| V5 | Isolates RP1 | none | none | always on with +24V-CTRL | FH13 5 / 4 | U10 → P3.3 |
| V8 | Vents RP1 at power-off | none | none | always on with +24V-CTRL | FH13 3 / 2 | U10 → P3.6 |
| FT1 | Foreline trap heater, RP2 | P2.0 | 69 | U5 | FH12 2 / 1 | U8 → P3.0 |
| VV2 | LV air inlet, before VV6 | P2.1 | 68 | U5 | FH12 4 / 3 | U8 → P3.1 (voltage only) |
| VV3 | Chamber to RP2 | P2.2 | 67 | U5 | FH12 8 / 7 | U8 → P3.2 |
| VV4 | Pilot for VV1 | P2.3 | 66 | U5 | FH12 10 / 9 | U8 → P3.3 |
| **VV1** | Column line to chamber | none | none | moved by VV4 | position switch on FH12 | U8 → P3.5, P3.4 |
| VV5 | Vents RP2 at power-off | none | none | AC, across the RP2 supply | sensed on FH12 15 / 14 | U8 → P3.7 |
| VS1, VS2 | Airlock option | P2.4, P2.5 | 65, 63 | U11 | FH11 3 / 2, 5 / 4 | U9 → P3.0, P3.1 |
| SL1 | "10K OFF" solenoid | P1.5 (high) | 73 | TR12, RY2 | FH12 6 / 5 | not read by firmware |
| LMP | Lamp option | P1.6 (high) | 72 | TR18, RY6 | FH18, FH19 | not read by firmware |

U1, U3, U5 and U11 are TD62308 low-side drivers. On Filipe's board U1, U3 and U5 were [replaced by TBD62308APG](../../../sem-ffy00-photos.md#vacuum-board-fh) and are now socketed; in the 2022-12-11 video they were still soldered, with a clean board around U1. The 2026 photo also shows brown residue left of U1 and browned tops on R2 (V8), R5 (V5), R9 (V1) and R13 (V2, faint), so these valve drivers ran hot or failed and were worked on after the video. The new lot code 3153AJ may be week 15 of 2023. *[photos; lot-code reading inferred]* The + side of each coil comes from +24V-CTRL.

**V4 and VV1 are moved by vacuum, not compressed air.** V7 and VV4 connect their pistons to the rotary pump manifold, or to air when off. A poor manifold vacuum therefore shows up as "V4 will not open". *[S: 43, 57]*

## Plumbing

```mermaid
flowchart LR
  RP1 --- V5 --- M[Manifold]
  V8[V8 vents RP1] --- RP1
  M --- V1 --- DPB[DP backing] --- DP
  M --- V3 --- N[V2-V3 line] --- V2 --- C[Column line, gauge PI1]
  V6[V6 vent] --- N
  M -. pilot vacuum .- V7 -.-> V4
  DP --- V4 --- C
  C --- VV1 --- CH[Chamber, gauge PI4]
  M -. pilot vacuum .- VV4 -.-> VV1
  CH --- VV3 --- FT1 --- RP2
  VV5[VV5 vents RP2] --- RP2
  Air --- VV6[VV6 needle] --- VV2 --- CH
```

Right half (VV and RP2 parts) exists only with LV. The board has the same layout printed on it, with one LED per part.

## Inputs

Port 3 reads one of five buffers, chosen by P9.0–P9.2 (pins 32, 31, 30) through U13. *[S: 44–46]*

| Group | Buffer | P3.7 | P3.6 | P3.5 | P3.4 | P3.3 | P3.2 | P3.1 | P3.0 |
|---|---|---|---|---|---|---|---|---|---|
| 0 | U6 | S2-1 | S2-2 | S2-3 | S2-4 | S2-5 | S2-6 | S2-7 | S2-8 |
| 1 | U4 | SET-H | SET-L | EVAC sw | VENT sw | V4 pin 9 | V4 pin 10 | Cooling water | DP hot |
| 2 | U10 | LOCK sw | V8 | V7 | V6 | V5 | V3 | V2 | V1 |
| 3 | U8 | VV5 | LV sw | VV1 pin 12 | VV1 pin 13 | VV4 | VV3 | VV2 | FT1 |
| 4 | U9 | none | ALS sw | none | none | VC1 | VC1 conn. | VS2 | VS1 |

MCU pins for P3.7 to P3.0: 3, 1, 84, 83, 82, 81, 80, 79. All are 0 when active, except DP hot, which is 1 when hot.

| Signal | MCU pin | Connector | Good state |
|---|---|---|---|
| RP1 running | P4.0, 52 | FH16 3 / 2 | contact closed, LED RP1 on |
| RP2 running | P4.1, 53 | FH17 3 / 2 | contact closed, LED RP2 on |
| Cooling water thermostat TH1 | group 1 | FH3 6 / 5 | closed, LED CW1 on |
| DP thermostat TH2 | group 1 | FH3 2 / 1 | **open when hot**, LED DP1 on |
| Pirani gauge PI1 | AN0, 43 | FH1 3 / 2 | see test points |
| SET-L, SET-H levels | AN1 44, AN2 45 | none | read, but not used to decide |

RP1 running comes from relay RY5 in the LV-PS (sheet 1). Its AC 100 V coil is wired through connector A+1.

**Position switches.** The board is drawn for three wires. The newer wiring sheets (43 note C, 57 note E, both September 1998) show only two: V4 on FH3 pins 9 and 8, VV1 on FH12 pins 12 and 11. The contact opens when the valve is **closed**. S2-7 tells the firmware which type is fitted. *[S: 43, 45, 57; F: 51A0, 5248, 55D4, 567C, 5F6E]*

> The signal names on sheets 45 and 46 ("V4-NO", "V4-NC") are swapped relative to the connector labels. This guide uses pin numbers to avoid the problem.

## DIP switch S2

![Location of S2](dip-switch-s2-location.jpg)

The FH board is at the lower right of the board compartment in the column console, below FP (`Board Mapping/column_overview_1_annotated.jpg`). S2 is in the upper half of the board, just above and left of TP1, between U6 and U4. Position 1 is at the top and ON is to the right.

| Switch | ON means in V2.01 | Project photos (terminus) |
|---|---|---|
| **S2-1** | **LV hardware fitted** | **ON** |
| S2-2 | Airlock (ALS) option | off |
| S2-3 | **LaB6 gun unit (LBG) fitted** — wait for the gun unit's permission for every EVAC/VENT | off |
| S2-4, S2-5 | Other airlock and exchange modes | off |
| S2-6 | LV switch works VV4 by hand. With S2-1 it gives fault 0A | off |
| **S2-7** | **Two-wire V4 and VV1 switches** | **ON** |
| S2-8 | Front panel lamp test | off |

*[F: 0E80, 0CB6, 091A; P: FH.jpg]*

**Leave S2-3 OFF.** S2-3 ON almost certainly means a **LaB6 gun unit (LBG) is fitted**: the PC function `sem_GetLbgStatus` reads this switch as its first value. With it ON, EVAC does not act on the EVAC/VENT buttons or the PC's 4201 by itself; it puts the request on the bus as a question (42FF) and starts only when it is confirmed with 42F4 (seen by FIS in register F6). On a LaB6 machine the gun unit is believed to send that confirm — inferred, as no LBG-board firmware is known. On Filipe's tungsten-gun machine nothing answers, so a request is never confirmed, and at power-on EVAC gives up after 10 s and goes to VENT. V2.07's readable half gates the EVAC and VENT buttons the same way (it sends 42FF/43FF under S2-3). *[F: V2.01 dispatch; V2.07 11A8–11C0, 8014–806A; P: sem_GetLbgStatus; bus-thread]*

![How ON and OFF look](dip-switch-on-off.jpg)

ON connects the input to 0 V, and the firmware treats 0 as ON. *[S: 45; F: 0E92–0EFC]*

### Setting on Filipe's board

![S2 on Filipe's board](dip-switch-filipe-2026-12-23.png)

> **Not confirmed for Filipe's machine.** Filipe's board runs V2.07. The results here come from V2.01, a dump of another microscope. The meaning of the switches may differ, so do not change S2 on the strength of this table alone.

**Changed since.** A close-up taken later on 2026-12-23 shows [only 1 and 7 ON](../../../sem-ffy00-photos/fh-s2.jpg), the normal setting. The rest of this section is about the earlier setting.

**First photo from Filipe, 2026-12-23: 1, 5, 6 and 7 ON, 2, 3, 4 and 8 OFF.** The project photos, which show the terminus machine, have only 1 and 7 ON.

**In firmware V2.01 this setting cannot pump down.** What each combination does in V2.01 with LV hardware, two-wire switches and no airlock:

| ON | Result |
|---|---|
| **1, 5, 6, 7** (Filipe's board, first photo) | **Fault 0A at once.** Everything stops when the self-test ends at 10 s |
| 1, 6, 7 | The same, fault 0A |
| 1, 5, 7 | Fault 37 at about 10.5 s, because VS2 draws no current |
| 5, 6, 7 | Fault 37 at about 10.5 s |
| 1, 7 (terminus, and Filipe's board now) | Normal LV pump-down |

*[F: 0CBC–0CD4, 0DAA–0DFC, 5CA8; E: `dip_*`]*

- **S2-6** and S2-1 are not allowed together. The firmware treats it as a configuration error.
- **S2-5** turns on an airlock mode. The firmware then expects valves VS1 and VS2 on FH11. It makes sense only if an airlock is fitted.

**The setting changed at some point.** In the video from December 2022, 1, 5 and 7 are ON and 6 is OFF. That run stopped with the timing of fault 37, as V2.01 predicts. That suggests V2.07 behaves the same here, but does not prove it. See [the case](3-troubleshooting.md#case-the-2022-failed-pump-down).

### Which path is running

With S2-1 ON and a valid setting, LED FT1 lights at 10 s and VV4 at 11 s after power-on. With S2-1 OFF neither ever lights, the LV button does nothing, and VV1 and VV3 stay closed, so an LV chamber is not pumped *[E: `alloff_*`; chamber: I, from sheet 57]*.

The wrong S2-7 setting gives fault 0C at start, or 0E with LV. *[E: `photo_3wire_with_s27_on`, `photo_2wire_with_s27_off`]*

## Test points and gauge

A **higher** voltage means a **better** vacuum.

| Point | Signal | Expected |
|---|---|---|
| TP3 | Pirani gauge | Compare with TP1 and TP2. Above about 4.96 V the firmware calls the gauge open |
| TP1 | SET-H, set by VR1 | 2.34 to 3.40 V possible |
| TP2 | SET-L, set by VR2 | 1.60 to 2.66 V possible |
| G1, G2 | Ground | 0 V |

The ranges are calculated from the resistors. Record TP1 and TP2 **before** touching VR1 or VR2.

HT READY leaves the board on FH2 pins 3 and 2. It needs three things in hardware: relay RY1 on, SET-H passed, and gauge below 3.75 V. The last one blocks HT if the gauge is unplugged. *[S: 45]*

The HT board sees HT READY **only** through this RY1 contact. If RY1 or its contact sticks closed, EVAC can no longer drop HT READY, so the HT supply stays enabled even once EVAC starts a vent — a hardware fault the firmware cannot catch or report. This is why the [HT OFF before any vent](3-troubleshooting.md) rule matters and why the RY1 contact is worth a continuity check during service. *[S: 45; bus-thread simulation]*

## LEDs on the board

| LED | On means |
|---|---|
| V1, V2, V6, V7, V5, V8, VV3, VV4, FT1 | Current is really flowing in the coil |
| V3, VV2 | The driver output is low. **This does not prove the coil is connected** |
| V4, VV1 | The valve is open |
| PL1 upper, PL2 lower | SET-H passed, SET-L passed |
| CW1 | Cooling water thermostat closed (good) |
| DP1 | DP hot |
| RP1, RP2 | Pump running signal present |
| LD1 | Locked |
| LD2 | HT READY relay on |
| LD3 | +24V-CTRL chain complete |
| LD4 | RS485 activity |

**Unplugged coils:** an open V3 coil always reads as ON. An open VV2 coil cannot be detected at all. *[S: 45, 46]*

## Power and safety chain

```
+24 V (LV-PS PS1) ── RY3 contact ── +24V-CTRL ─┬─ all valve coils, V5, V8
                       │                       ├─ R53 ── FH9 pin 5 ── LV-PS RY1 ─┬─ F2 8 A  ── DP heater (A+2)
                RY3 coil needs both:           │                                └─ F3 10 A ── RP1 (A+3)
                  RY4 = cooling water OK       └─ FH10 ── LV power box: RY4 3 s timer, RY2 ── F1 10 A ── RP2, VV5
                  RY5 = SYS ON from the MCU
```

*[S: 45 (chain), 10 and 1 (FH9 pins 5 and 4 to the coil of RY1), 58 (LV box)]*

- **Losing +24V-CTRL de-energises every valve coil and also stops RP1, RP2 and the DP heater.** Most valves close, but **V8 is closed when energised**, so losing the supply **opens** V8 and vents RP1. RP2, VV3 and V8 do not drop the instant the supply goes: the capacitors on sheets 43 and 58 hold them for a moment.
- Opening the cooling water contact does this directly, with no firmware involved.
- C1 (22,000 µF) keeps V8 energised for a moment, so V5 closes before V8 opens and RP1 is vented. *[S: 43, 58; purpose I]*
- RESET (S3 on the board, or the START position of the key switch) also drops +24V-CTRL until the firmware turns it back on. *[S: 44]*

**Fuse values — the documents disagree.** The schematic (sheet 1, rev D) and both printed manuals (page 5-17) give different ratings. The power tree above uses the schematic's.

| Fuse | Protects | Schematic sheet 1 rev D | Manual p5-17 |
|---|---|---|---|
| F2 | DP heater | 8 A | 10 A |
| F3 | RP | 10 A | 8 A |
| F7 | T1 | 3 A | 8 A |
| F9 | — | 2 A | 3 A |

**Read the value on the fitted fuse itself** (the holder shows only names, not ratings), **and until this is settled do not fit anything above the lower of the two documents' values.** A fuse rated too high can let a fault run long enough to overheat a pump, transformer or the DP heater.

## Why the FH drivers overheat (Filipe's board)

Filipe replaced U1, U3 and U5 because they were burning up; he thinks about two of the three got hot but is not sure which. U1 drives V1/V2/V3, U3 drives V6/V7, U5 drives FT1/VV2/VV3/VV4; U11 (airlock, not fitted) was not replaced. The browned parts are R9 (V1), R5 (V5), R2 (V8) and R13 (V2, faint), all **2.2 Ω 3 W resistors in series with their valves** (sheets 45–46 confirm 2.2 Ω 3 W for R2/R5/R9/R13/R18/R22/R37/R40). V1, V2, V6, V7 and VV4 have such a resistor; V3 and VV2 have none. All coils run from +24V-CTRL (PS1, rated 4.3 A), and **there is no fuse drawn in the 24 V line**, so a shorted coil overloads its driver directly. The drivers' own clamp pins 9 and 16 are tied to +24V-CTRL, and their logic supply (pins 1 and 8) is +5 V from PS2 (FH9 pins 10/9). FH's ground return is W110 (FH9 pins 1–3), not the missing desk ground wires.

**Nothing below has been measured; these are suspicions to test, not a diagnosis.** The checks at the end settle them. **The LV power box has mains inside, so the list starts with the mains plug pulled out.**

**Which part on which sheet.** The designators C1, R1, D1 and the plug numbers repeat across sheets for different parts, so name the sheet every time:
- **VV3 charging path (LV power box, sheet 58):** C1 10,000 µF 50 V, R1 5 Ω, D1 — plus the FH **R37 2.2 Ω (sheet 46)** in series.
- **V8 capacitor:** 22,000 µF 50 V, labelled **C1 on the EVAC-wiring sheet 43**.
- **FH board's own C1/R1/D1 (sheet 45):** a 220 µF Pirani-input cap, a 1.2 k resistor, and D1 = PG4004 in series with V8 — none of these are in the VV3 path.
- **Plug numbers repeat too:** sheet 43 F5 is also a 3-pin DP-thermostat plug, and the LV box's VV5 mains plug is F6 or F8. The plugs used below are the **2-pin** ones named.

**The leading suspect — the VV3 capacitor may be cooking U5.** The VV3 coil (U5 output 7) has **C1, 10,000 µF 50 V, in the LV power box (sheet 58)** across it, charged each time VV3 opens through the LV-box **D1** and **R1 (5 Ω)**, the FH **R37 (2.2 Ω, sheet 46)** and U5's pin 7. The inrush is about **3 A peak, above 1.5 A for ~50 ms**, against U5's **1.5 A** rating. VV3 opens once for about 45 s in an HV pump-down, twice going from HV to LV, and then **stays on for the whole LV session**. A healthy C1 gives a brief over-rating each opening; **a leaky or shorted C1 keeps ~3 A flowing the whole time VV3 is on and burns U5 — a new one too — with the LV-box R1 and the FH R37.** Because VV3 is continuous in LV, a bad C1 would load U5 for the entire LV session, so a useful question is whether the drivers cooked while running in LV mode. *[Sheets 1, 58; the ~3 A figure is the schematics thread's; VV3 timing from the LV thread, the HV figure matching the V2.01 emulator.]*

The [TD62308 data sheet](../../../Research/vacuum.md#1-the-fh-driver-chips-td62308--tbd62308a--why-they-overheat) backs this up. Each Darlington channel drops **VCE(sat) ≈ 1.8 V at 1.25 A**, so a channel held hard on dissipates **~2.25 W**, well over the package's **0.7–1.4 W** at 85 °C; with all four channels on the continuous rating derates to **700 mA/ch**. The part has **no over-current protection**, and its built-in clamp diode guards against inductive coil flyback, **not** capacitive inrush. So the data sheet confirms the *mechanism* is real — the chip has no defence against a capacitor inrush above its rating — which fits the VV3-cap theory, but it is not evidence that inrush is what cooked these particular chips; that stays a bench suspicion. *[Toshiba data sheet; see the Research page.]*

**FT1 is not a U5 suspect.** The 60 W FT1 heater runs on **mains in the LV power box**; U5 pin 15 only switches that box's **RY3 relay coil (HE2, 24 V)** through **R29 (12 Ω)** and FH12 2/1. A relay coil is a light load (probably a few hundred ohms), so FT1 does not overload U5.

**The browned resistors — rework heat is the most likely cause, not the only one.** R2 (V8) and R5 (V5) are the series resistors of the always-on V8/V5 coils; those valves have no driver, so R2/R5 carry only the steady coil current, never a switched load. The **most likely** reason they browned is **soldering heat while U1 was replaced** — the browning sits around U1, U3's channel resistors are clean, and R37, which carries VV3's larger and more frequent charging current, is clean in the full 2026 FH photo, so capacitor charging alone does not brown these parts. But a **leaky V8 capacitor**, a **shorted V8 or V5 coil**, or a **high +24 V** would heat R2/R5 too, with no driver involved, so keep those open until the coils, the V8 capacitor and the +24 V are measured. Read the values, not the colour. *[Inferred from the photo; not measured.]*

**Other causes, still worth checking:**
- **A shorted or low-resistance coil** overloads its driver, worst on V3 or VV2, which have no 2.2 Ω resistor and no 24 V fuse.
- **A low +5 V driver supply** (pins 1/8 from PS2) can make the old bipolar drivers run hot. *[Inferred]*
- **+24V-CTRL above nominal** raises every coil current. Measure it, but it is no longer the leading or only shared cause.
- **A weak pin-67 output** could leave U5's VV3 channel partly on; less likely than the C1 inrush but in the same place.

**Which chips.** The busiest switched channels are the suspects: **U5** (the VV3 capacitor inrush; its other loads VV2/VV4 are light, and its FT1 channel only drives a relay coil) and **U1** (V1 held on through the ~16-minute warm-up, plus V2/V3). **U3** (V6 off while pumping, V7 only in EVAC) is the least loaded. In the latched failed state every valve is off, so any running-heat came from normal operation, not the fault. The **U3 channel resistors look clean in the photo**, so a single shorted coil cannot explain several failed chips, and plain ageing is unlikely (3 W parts, clean in the 2022 video after ~21 years). So the real suspects to measure are the VV3 capacitor on U5, a possibly high +24 V, and any shorted coil — not the browning. *[Audit observation of the photo; reasoning joint with the audit. Nothing measured yet.]*

**Does TBD62308APG replace TD62308 here?** It is the Toshiba DMOS successor, sold as a pin-compatible upgrade, and its lower on-resistance should make it run **cooler** at a given current — so the swap is a response to the overheating, not its cause. But its rating is in the same ~1.5 A class, so **the 3 A VV3 inrush still exceeds it**, and a bad C1 will burn the new part as well. Verify the clamp pins 9/16 reach +24 V and the +5 V supply is present; DMOS inputs are high-impedance, so a floating MCU output biases a channel on more easily than the old bipolar input did. *[The [TBD62308A application note](../../../Research/vacuum.md#1-the-fh-driver-chips-td62308--tbd62308a--why-they-overheat) confirms the DMOS/sink/low-active/built-in-clamp-diode match and the lower low-current loss; pin-for-pin compatibility is from the APG/AFG package convention.]*

### Checks for the overheating, power OFF first

**Pull the mains plug first.** The LV power box stays live with the main breaker NB1 off — it is fed from TM1 ahead of NB1 (30 A), and the box's own breaker (also NB1, 15 A) leaves its input live — so only pulling the mains plug makes it safe. Then **discharge the LV-box C1 (VV3, 10,000 µF) and C2 (6,800 µF)**, and the **V8 capacitor (22,000 µF, on the EVAC wiring)**, and confirm 0 V with a meter before probing.

1. **VV3 coil and its capacitor** (plug **F5**, LV box, 2-pin). The capacitor sits on the box side of F5, so **unplugging F5 removes the coil and leaves the capacitor.**
   - *Coil:* the valve half **F+5**, pin 2 (RD) and pin 1 (BN). Compare with a like valve.
   - *Capacitor:* the box half **F−5**, pin 2 = + (YW), pin 1 = − (OE); with F9 or FH12 also unplugged. (Reading FH12 8/7 with F5 unplugged gives the capacitor, not the coil.)
2. **V8 coil and its capacitor** (plug **F6**, EVAC wiring, 2-pin). **Unplugging F6 removes only the capacitor.**
   - *Coil:* then FH13 3/2, with diode D6 across it — put the meter + on pin 3. (V1 has a 4007 across it as well.)
   - *Capacitor:* the box half **F−6**, pin 2 = + (OE), pin 1 = − (RD).
3. **FT1 relay coil** at FH12 2/1 (R29 12 Ω in series): expect a few hundred ohms — below about 450, since the monitor needs ~50 mA (not checked against a datasheet). **About 10 Ω is a fault.**
4. **Other coil resistances**, compare like valves: V1 FH13 7/6, V2 9/8, V3 11/10, V6 13/12, V7 15/14, V5 5/4; VV2 FH12 4/3, VV4 10/9. V3 and VV2 are the exposed ones — no series resistor, no 24 V fuse — so a short there overloads its driver.
5. **The 2.2 Ω 3 W series resistors** in the driver paths: R9 (V1), R13 (V2) and R37 (VV3, sheet 46). Also check the browned R2 (V8) and R5 (V5), though those are not driver parts. Expect 2.2 Ω; open or shifted means cooked.
6. **The LV-box C1 and the V8 capacitor** for leakage or a short, and the **LV-box R1 (5 Ω)**; a leaky C1 is the main suspect for U5.
7. **Clamp pins 9 and 16** of each driver socket to +24V-CTRL, and the **+5 V** at FH9 pin 10 (0 V on pin 9); driver seated fully and the right way round.

### A short, watched power-on

1. Ground wires refitted, HT disabled (BJ1 out), S2-1 and S2-7 ON, cooling water running.
2. Switch on and measure the supplies. **+5 V** at FH9 pin 10 (0 V on pin 9). For **+24V-CTRL**, do not use FH9 pins 6–8 — that is the raw +24 V before relay RY3. Measure it at the **+ side of a valve coil connector** (for example FH13 pin 7, the V1 +), against board 0 V; every coil + is +24V-CTRL, and a connector pin is the safest spot to probe. Expect about 24 V; **above ~27 V, switch off — a high supply would stress every driver.**
3. With the valves idle in DP BACK, read the voltage across a 2.2 Ω series resistor (R9, R13 or R37): it gives the coil current (V ÷ 2.2). Expect about **0.3 A (~0.7 V)**; **above 3.3 V (1.5 A) switch off at once.** Watch U5 and the LV-box R1 when VV3 opens in PRE EVAC, the moment of the cap inrush.
4. Any driver hot within ~30 s, any smell, or a coil/cap reading short: stop. Keep the cooling water on.

## Front panel connector FH4

1 and 10 = 0 V, 2 VENT switch, 3 EVAC switch, 4 ALS switch, 5 LV switch, 6 VENT lamp, 7 EVAC lamp, 8 ALS lamp, 9 LV lamp. *[S: 45]*

Power connector FH9: 10 = +5 V, 9 = 0 V, 6 to 8 = +24 V, 1 to 3 = 0 V, 5 and 4 = pump and heater relay.
