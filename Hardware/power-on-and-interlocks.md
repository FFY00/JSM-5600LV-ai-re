# Power-on order, interlocks and resets

What must happen before the microscope pumps and before it makes high voltage, in hardware. The program steps are on the [vacuum pages](../Boards/FH-vacuum/README.md) and [HT pages](../Boards/BJ-high-voltage/README.md). Marks as in the [README](README.md#marks). Nothing here has been measured.

## Order at power-on

| Step | What | How you see it | If it stops here |
|---|---|---|---|
| 1 | Mains at breaker NB1, then the noise filters NF1 and NF2 | | [Mains path](../Boards/AA-power-supply/1-distribution.md#mains-path) |
| 2 | Key to START. The PS CTRL board latches, PS5 makes 12 V | LD1 on PS CTRL | [Control board](../Boards/AA-power-supply/2-control-board.md#how-it-starts) |
| 3 | Main relay RY2: +24 V and +5 V for FH | LEDs on FH | PS1, PS2, filter AF, plug A-10 |
| 4 | Main relays RY3 and RY4: everything else | PS3, PS4, T1, T2, PC outlets | NF2, AB5 |
| 5 | While START is held, the processors on the reset line are in reset. They run when the key springs back | | [Resets](#resets) |
| 6 | EVAC tests itself and switches SYS ON (relay RY5 on FH) | LD3 on FH | [The safety chain](#chain-1-pumps-and-valves) |
| 7 | +24V-CTRL comes on: V5 opens, V8 closes, RP1 and the DP heater start | LEDs V5, V8, RP1 | RY3, RY4 on FH |
| 8 | Pumping | Gauge at TP3 on FH | [Pump-down](../Boards/FH-vacuum/EVAC-V2.01/2-pump-down.md) |
| 9 | HT READY | LD2 on FH, LD2 on BJ | [Chain 2](#chain-2-high-voltage) |

*[S: 1, 6, 10, 43–46]*

**After a mains failure the machine stays off until someone turns the key to START,** unless S1 on the supply is at [SVC](../Boards/AA-power-supply/2-control-board.md#s1-service-switch).

## Chain 1: pumps and valves

```
+24 V (PS1) ─ relay RY3 on FH ─ +24V-CTRL ─┬─ + side of every valve, V5 and V8 directly
                 │                          ├─ R53 82 Ω ─ FH9-5 ─ RY1 in LV-PS ─ F2 DP heater, F3 RP1
                 │                          └─ FH10-3 ─ LV box: RY4 (3 s) ─ RY2 ─ RP2
         coil of RY3 needs both in series:
           RY4 on FH ← cooling water thermostat TH1 closed (FH3 pins 6, 5)
           RY5 on FH ← SYS ON from the processor
```

*[S: 1, 45, 58]*

| If this fails | Then |
|---|---|
| Cooling water too warm, TH1 or its cable open | RY4 drops. **All valves, RP1, the DP heater and RP2 lose their supply without the program.** V8, VV3 and RP2 follow a moment later than the rest, because capacitors hold them *[S: 43, 58; I]*. LED CW1 dark. **HT READY is not in this chain:** RY1 on FH runs from +5 V, so HT goes off only when EVAC opens RY1 or the gauge signal leaves its limits *[S: 45]* |
| EVAC in reset (START, S3 on FH, or low +5 V) | RY5 drops, and the valves and pumps stop in the same way. RY1 drops too, so **HT READY opens as well** *[S: 44, 45]* |
| PS1 dead | Valves and pumps stop as with TH1. HT READY stays until EVAC or the gauge opens it |
| R53 open | Valves work, but RP1 and the heater never start |
| F3 blown | RP1 stands still, RP1 signal missing |
| F2 blown | RP1 runs, but no high vacuum |

**R53 carries the coil current of the big relay RY1 in the supply all day.** It has a brown spot on Filipe's board. *[P]* Measure 82 Ω with FH9 unplugged.

**For "nothing pumps", measure in this order:** *[I]*

1. FH9 pins 6 to 8 against 1 to 3: 24 V. Missing: PS1, RY2, filters FL6 to FL8 on AF, plug A-10.
2. FH9 pin 10 against 9: 5 V. Missing: PS2, FL4 on AF. FH has its own filters with the numbers FL1 to FL5.
3. LED CW1 on. Dark: TH1 is wired to FH3 pins 6 and 5. It must read closed when cold.
4. LED LD3 on: the chain is complete.
5. FH13 pin 5 against 0 V: about 24 V, the feed of V5 behind RY3.
6. FH9 pin 5 against pin 4: the coil of RY1. Expect about 18.8 V, because R53 (82 Ω) is in series with [a coil of about 300 Ω](../Research/parts-and-drawings.md#relay-he2). *[C]* The full 24 V means that the coil is not connected, 0 V that R53 is open or the coil is shorted.
7. A-3 pins 3 and 1: 100 V AC for RP1. **Mains, only for people trained for it.** With the plug out, check F3 instead.

## Chain 2: high voltage

HT READY is a closed contact from FH2 to BJ1. Three conditions on FH must all be true: *[S: 45]*

| Condition | Set by |
|---|---|
| Relay RY1 on FH | The EVAC program, LD2 |
| Vacuum better than SET-H | Comparator U2, trimmer VR1, TP1. LED PL1 |
| Gauge signal below about 3.75 V | Comparator U2. An unplugged gauge gives a higher voltage, so it blocks HT |

**The contact is part of one loop that also runs through BH and BJ2,** fed by +15 V on BH. Two green LEDs on FH show its two contacts: LD2 for relay RY1, PL1 (SET-H) for optocoupler PC1, which the two comparators drive. **Both lit and LD2 on BJ still dark:** the vacuum is not the cause. PL1 dark: the gauge signal is outside its two limits. [The loop](../Boards/BJ-high-voltage/circuits.md#the-flat-cable-bj2-to-bh1) shows what else can be open. *[S: 14, 16, 45]*

On BJ and BH, HT READY then has to agree with HT ON from the HT program. Without HT READY, relay RY3 and PC1 on BH stop the accelerating and detector voltages in hardware. **The filament should stop with them,** because its transistors are driven from the detector transformer. *[S: 11, 14; I, not measured]* Its command is not switched off by hardware, only by the HT program. [Details and what to check](../Boards/BJ-high-voltage/circuits.md#the-filament-needs-the-detector-supply).

| Also controlled from BJ | Line |
|---|---|
| Photomultiplier supply | *PMT_ON, BJ11 pin 2 to DH20. An output of the HT processor, **not gated by HT READY in hardware** *[S: 15]*. Off means the detector voltage control is forced to 0. [Detector](../Boards/DH-video-control/README.md#no-picture-find-where-it-stops) |

**No switch on the chamber door or on a cover appears in any drawing.** The only thing that stops HT when the chamber is opened is the vacuum signal. *[S: 1 to 60. That none exists on the machine is I]*

**Solenoid SL1, "10 kV ON/OFF",** at the oil tank is switched by EVAC through FH12 pins 6 and 5 in LV mode. Sheet 57 calls it "10KV ON/OFF", sheet 46 "10K OFF", so current in the coil probably means 10 kV off. **It very probably moves the only switch drawn in the tank:** a changeover contact that takes the detector line off the 10 kV (R6, 100 MΩ) and puts it to ground through R8, 680 kΩ. No drawing joins the two. The older JSM-5200 also has an SL1 of type SDC841 at the tank, and there it [moves the bias switch](../Research/high-voltage.md). *[S: 11, 46, 57; I]* The Everhart-Thornley detector voltage would flash over in low vacuum.

## Switching HT off with the key

For the case that the PC or the bus hangs with HT on. Traced on the sheets, **not tested on a machine.**

**START switches HT off in two ways at once.** Neither needs the bus, the PC, EOS or a working HT program. The supplies stay on.

| Way | Path | Sure? |
|---|---|---|
| **1. HT READY opens** | START → relay RY2 on PS CTRL → reset line → FH5 → PC8 clears the HT READY latch U14 → relay RY1 on FH drops → loop open at BJ1 → on BH, PC2 stops the clock U2 of both high voltage transformers, and PC1 blocks the kV transistor *[S: 6, 10, 44, 45, 16, 14]* | Pure hardware. The main reason why it works |
| **2. The HT processor is reset** | The same line, on through FH15 to BJ15 → PC13 → reset of U21. When it restarts, its program switches HT off *[S: 12, 15; F]* | Only after the key springs back. While the key is held, the inputs of driver U15 have no drawn pull-up, so its outputs are not defined *[I]* |

**A weak point:** both ways share relay RY2, the cable A-17 to FH5 and the +5 V of PS3. If one of the first two is missing, START does nothing. Without the PS3 supply HT is off anyway, because it also feeds the optocouplers that switch HT on. *[S: 1, 10, 13]* If FH15 or BJ15 is unplugged, way 1 still works.

**Passing through START is enough by calculation,** about 0.05 s. *[C: 220 µF through 47 Ω, 47 µF through 330 Ω, plus the relays]* **Hold it for 1 to 2 s all the same.**

**After the key springs back HT stays off.** The latch stays cleared until EVAC has pumped down again, and the HT program starts with HT off. **But the PC can switch it on again:** it may still show HT on, and it has a setting that sends HT ON after the pump-down. So close the PC program right after START. *[S: 44; F; D: [HT page](../Boards/BJ-high-voltage/HT-V1.21/2-operation.md#if-only-this-board-restarts), [first HT ON](../Software/5.26/15-first-ht-on.md)]*

### What it costs, and the other ways

| Way | HT | Vacuum |
|---|---|---|
| **Key to START** | Off, two ways | EVAC restarts. All valve coils lose power, RP1, RP2 and the diffusion pump heater stop, then the pump-down starts again by itself. The chamber is closed off, not vented *[S: 44, 45; I]* |
| **Key to OFF**, with [S1](../Boards/AA-power-supply/2-control-board.md#s1-service-switch) at NOR | **Off, surer than START.** The supplies of the HT boards go. It needs no reset line, no EVAC and no HT READY *[S: 1, 6, 13, 14]* | The same valves close and the pumps stop, but nothing restarts until START |
| Key to OFF, S1 at SVC | Off as well. RY3 and RY4 drop | The vacuum half runs on *[S: 1, 6]* |
| **Main breaker NB1** | Off, even if a main relay sticks | As OFF. The low vacuum box has its own feed *[S: 1, 58]* |
| RESET S3 on FH | Off by way 1 only | As START. The button is inside, so not a way for normal use *[S: 44]* |
| VENT on the panel | Off by way 1 only, and only if the EVAC program runs and accepts it | **The worst.** Air enters a few seconds later while the filament is still warm *[F; I]* |

**So:** PC does not answer and HT is on: key to START for 1 to 2 s, close the PC program. **If anything is unclear, or before anyone touches the machine: key to OFF, breaker off, plug out.** OFF costs the vacuum hardly more than START. The tank stays charged for a while in every case.

**A check without high voltage:** with HT off and the vacuum ready, LD2 on FH and LD2 on BJ are lit. Both must go dark at START and stay dark until the pump-down is done. Look only if no protective cover has to come off. *[S: 16, 44; I]*

## Resets

One pair of wires, +5 V and a line that START pulls to 0 V. The +5 V comes from PS3 through filter FL1, so **no PS3 means no reset by key.** *[S: 6, 10]*

```
PS CTRL AB2 ─ AF3 ─┬─ A-15 ─ CD2 ═ CD14        EOS and AUTO processors. CD14 ─ AT4: ACU, if fitted
                   ├─ A-16 ─ NM8               FIS
                   └─ A-17 ─ FH5 ═ FH15 ─ BJ15 ═ BJ14 ─ FP4 ═ FP5
                              EVAC          HT            LV
```

`═` means two sockets joined on the board.

**The HT board is reset through the vacuum board.** Sheet 12 draws the cable FH15 to BJ15 in orange, red and brown. Both machines have exactly this cable in the photos, at both ends. *[S: 12; P]* Sheets 15 and 18 name CD14 instead, on BJ14. On an LV machine BJ14 is taken by the cable to FP4, so CD14 does not go to BJ there. *[S: 57]* **With an accessory unit (ACU), CD14 resets that unit** through cable W2 to AT4. Without one it is empty. *[S: 61; P]*

| Unplugged | START no longer resets |
|---|---|
| A-15 or CD2 | EOS and AUTO, and the ACU if fitted |
| CD14 or AT4 | ACU, if fitted |
| A-16 or NM8 | FIS |
| A-17 or FH5 | EVAC, HT, LV |
| FH15 or BJ15 | HT, LV |
| BJ14 or FP4 | LV |

All of them still start correctly at power-on, because each board has its own reset chip or delay.

**START does not reset the operation panel.** Its processor (board HJ) has only its own delay, R4 and C16 (47 µF 25 V; the number is blurred and may be C18), and the test plug HJ3. No reset wire is in its cable. *[S: 78, 80]* To restart a hung panel, switch the microscope off and on. For the motor stage no reset wire is drawn either. *[S: 76, 77]* The photo recorder, if fitted, is on the line: LN18 is fed from NM8. *[S: 81, 84]*

| Board | Own power-on reset | Manual reset |
|---|---|---|
| FH | U18, U20 PST518 with C19, C20 220 µF 10 V | S3. Also drops +24V-CTRL and HT READY |
| CD, EOS | U1 PST518 with C4 47 µF 25 V | none |
| CD, AUTO | U76 PST518 with C1 47 µF 25 V | none |
| BJ | R10 10 kΩ and C4 47 µF 25 V, no reset chip | none |
| FP | R47 10 kΩ and C44 220 µF 10 V, no reset chip. [More](../Boards/FP-low-vacuum/LV-V1.07/1-hardware.md) | S1 |
| AT, only with the accessory option | U41 PST518 with C105 47 µF 25 V *[S: 62]* | none |
| NP | See [FIS hardware](../Boards/NP-image-memory/FIS-V3.14/1-hardware.md) | |

**BJ depends on C4 alone, and FP on C44.** If that capacitor dries out, the reset at power-on gets too short, and the program may not start reliably. *[S: 15, 60; I]*

S3 on FH works only on FH itself. It does not pass the reset on to BJ or FP. *[S: 44]*

**Polarity:** pin 3 is +, pin 2 is the line that gets pulled to 0 V, pin 1 is the shield. The labels on BJ14 and BJ15 say the opposite, but the optocoupler on that board only works this way round. *[S: 15, 44]*

## Front panel switches (FK)

Board PK02152, four lit push switches, one 10-wire cable FK1 to FH4. *[S: 47]*

| Switch | Label | Lamp | FH4 pins, switch and lamp |
|---|---|---|---|
| S1 | AIRLOCK CHAMBER EVAC | Green | 4, 8 |
| S2 | SPECIMEN CHAMBER EVAC | Green | 3, 7 |
| S3 | SPECIMEN CHAMBER VENT | Orange | 2, 6 |
| S4 | VACUUM MODE LV | Orange | 5, 9 |

Pins 1 and 10 are 0 V. A pressed switch connects its pin to 0 V. You can test every switch at FH4 with an ohmmeter and the plug pulled. The lamps have two pairs of LEDs in parallel, so half brightness means one pair is dead. *[S: 47; I]*

## What protects the machine, and what does not

| Danger | Protection in hardware |
|---|---|
| Cooling water too warm | TH1 stops the pumps and valves, chain 1. High voltage is left to EVAC and the gauge |
| Cooling water not flowing | **No flow switch is drawn.** Only the temperature is watched |
| DP too hot | TH2 opens and EVAC sees it. **The program must react.** There is no direct cut-off of the heater |
| Air rushes in with HT on | Gauge comparator drops HT READY, chain 2 |
| Power supply too warm | **None.** The thermostat input of PS CTRL is [not used](../Boards/AA-power-supply/2-control-board.md#ab6-and-the-board-relay-ry3-are-not-used-here) |
| Mains leak to earth | NB1, earth leakage breaker. It does not cover the low vacuum box, which is connected before it and has [its own breaker](../Boards/FP-low-vacuum/unit-wiring.md#power-box-w1) *[S: 1, 58]* |
| Stage hits the lens | Only limit switches. See [motor stage](../Boards/EF-motor-stage/README.md) |
