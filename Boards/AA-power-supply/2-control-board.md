# AB: power supply control board

PK01101, sheet 6. A relay board from 1990, older than the JSM-5600. It turns the key switch into a safe start. The drawing says so itself: its labels point to PK01100 and PK01150, not to this machine.

> **⚠ Mains on this board:** AB3, AB1, AB7 pins 2 and 3, fuse F1, switch S1, relays RY1 and RY2. **Live with the key at OFF.** The key switch itself and its cable also carry mains.

## How it starts

| Key | Contacts closed | Effect |
|---|---|---|
| OFF | 4–5, 1–3 | Nothing powered |
| ON | 4–5, 1–2 | Keeps running, but does not start |
| START (springs back) | 4–6, 1–2 | Starts, and resets the processors on the [reset line](../../Hardware/power-on-and-interlocks.md#resets) while held |

1. START feeds relay RY2 from fuse F1.
2. RY2 (contact 12–7) feeds RY1 through the key contact 1–2.
3. RY1 closes its own contact 12–7 and holds itself. The key can go back to ON.
4. RY1 (8–9) sends mains to PS5. +12 V appears, LD1 lights.
5. +12 V goes straight to the coil of the main relay RY2, through AB4 pins 3 and 1. **The vacuum half gets power.** *[S: 1]*
6. RY1 (2–13) closes the circuit of AB5. The main relays RY3 and RY4 pull. **Detectors, lenses, scan, PC and image board get power.**
7. RY2 on this board (2–13) shorts the reset line. It opens when the key leaves START, and the processors on that line run.

**With S1 at NOR, everything stays off after a mains failure until someone turns the key to START.** Key contact ON alone cannot start it. So the pumps do not restart by themselves. *[S: 1, 6; I]* **With S1 at [SVC](#s1-service-switch) they can.**

The board and the main unit both have relays called RY1, RY2 and RY3. They are different parts. "Main relay" here means the large HE2 relays in the unit.

## S1, service switch

S1 is a small switch marked **SVC / NOR**, reached through a slot in the case next to AB1. *[P: terminus, board mapping]*

| Position | Effect |
|---|---|
| NOR | PS5 gets mains through RY1. Key OFF drops all main relays. The breaker, the noise filters, TM1, this board and the feed of the [low vacuum box](../FP-low-vacuum/unit-wiring.md) stay live |
| SVC | PS5 gets mains straight from AB3, whatever the key does |

**In SVC the vacuum half runs as soon as the machine is plugged in, with the key at OFF.** Only the electronics half still follows the key. This lets someone work on the electronics with the column under vacuum. *[C from sheets 1 and 6; the purpose is I]*

Three consequences: *[I]*

- **Key OFF does not make the machine safe when S1 is at SVC.** The vacuum board has power and can start the pumps.
- After a mains failure in SVC, the vacuum board gets power again without anyone at the key. What it does then is on the [vacuum pages](../FH-vacuum/README.md).
- If only the vacuum half lives and START changes nothing, look at S1 before looking for a fault.

That SVC is contact 1 of S1 is the only reading that fits the names. The drawing does not print them.

## AB6 and the board relay RY3 are not used here

The older machine switched its vacuum half through the board relay RY3, a thermostat ("OFF > 60 °C") on AB6 pins 5 and 4, and AB4 pin 2. In this machine the main relay RY2 is wired to AB4 pins 3 and 1, which skips all of it. *[S: 1 shows an orange and a brown wire to the coil, and nothing on AB6 or AB8]* So an empty AB6 is normal, and **there is no over-temperature switch-off in this supply**. *[I]*

**A red wire in pin 2 of AB4 and of AB5 is normal.** The drawing shows it as a short end that goes nowhere. *[S: 1]* Only if the red wire of AB4 goes to the coil of main relay RY2 is the machine wired the old way. AB6 pins 5 and 4 must then be joined. Please report it.

## Connectors

| Connector | Pins |
|---|---|
| AB1, key switch | 1–6, same numbers as the key contacts. Mains |
| AB2, reset to AF3 | 5 and 2 reset, 4 and 1 0 V. Shorted while START is held. **The cable is crossed:** AB2 pin 4 goes to AF3 pin 2, and pin 2 to pin 4 *[S: 1]*. A straight cable would hold every processor on the line in reset *[I]* |
| AB3, mains in | 3 live, 2 earth, 1 neutral |
| AB4 | 3 +12 V, 1 0 V: coil of main RY2. 2 is the switched output of the board RY3, not used |
| AB5 | 3 +12 V, 1 coils of main RY3 and RY4 |
| AB6, not used | 10 +12 V, 9 joined to 3 (RP-MONI), 8 0 V, 5 RY3 return, 4 0 V, 2 CW-TEMP out, 1 +12 V |
| AB7, PS5 | 1 earth, 2 neutral, 3 live out. 4 +12 V, 5 0 V in |
| AB8, not used | 3 +5 V in (not used), 2 *CRT-OFF, 1 0 V. An open collector that pulls low about 8 s after START and stays low |

*CRT-OFF comes from timer U1 (1455) with R3 150 kΩ and C1 47 µF: about 7.8 s. *[C]* Nothing on this machine's drawings uses it.

## Parts

| Part | Value | Remark |
|---|---|---|
| F1 | 0.5 A, holder F-61A | The print is blurred. Read the value on the fuse holder too. If it blows, the key does nothing |
| RY1, RY2 | HC4DP, mains coil | RY1 is energised all day. Worn contact 12–7 of RY1 means "will not hold". Worn 2–13 means "electronics dead" |
| RY3 | AW6221, 12 V | Has no job in this machine |
| C3 | 220 µF 25 V | Added in revision C |
| C1 | 47 µF 25 V | Timer only |
| LD1, R1 | 1 kΩ | On: PS5 makes 12 V |
| D3, D4, D5, D6 | | D4, D5 and D6 are coil diodes, added in revision C (1996-10-28) |

## Checks

Key at ON and running, measured against 0 V at AB4 pin 1. No mains on these pins.

| Point | Expected | If not |
|---|---|---|
| LD1 | On | PS5, RY1, F1 |
| AB4 pin 3 | +12 V | PS5 |
| AB5 pin 1 | About 0 V | RY1 contact 2–13. Reads +12 V when open |
| FH board has power | Yes, whenever LD1 is on | Main RY2, NF1, PS1, PS2 |

All values are calculated from the drawing. None has been measured.
