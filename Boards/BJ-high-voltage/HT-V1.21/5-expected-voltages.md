# Expected voltages and outputs

What each test point on the BJ board should show, for every kV, filament and bias setting. **Calculated, not measured.** The output codes come from the firmware *[F]*, the voltages from the parts on sheets 15 and 16 *[S, C]*. Made with `python3 -B tools/ht_extra.py --tables`. The same values hold for V1.18, unless noted.

> **⚠ First fit the missing ground wires** and check W184 and W185, with the mains plug out. [What to do](README.md#-do-not-switch-this-machine-on-yet-ground-wires-are-missing)
>
> **⚠ Only the BJ board, and never while reaching in.** Connect the leads with the machine isolated from the mains, stand clear, then power up. Nothing here is for the tank, its cables, the gun or the BH board. **These test points show what is requested. They never prove that high voltage is off.** Read [the warning](README.md) first.

Measure TP1, TP4 and TP7 against **G1 or TM1**, and the bias points against **G2**. *[S: 16]* **Not against G3, TM2 or TM3:** those are [other grounds](1-hardware.md#the-three-grounds-of-this-board), and the meter may show an error.

## At a glance

| Point | Formula | Range | Expected error |
|---|---|---|---|
| TP1, kV | +0.0391 V × code (10 V / 256) | 0 to **+9.96 V** | about 1 %, from the REF01 reference |
| TP4, filament | −0.0260 V × code | 0 to **−6.63 V, negative** | about 1 to 2 % |
| TP6, bias coarse, wanted | +0.0259 V × code | 0 to +6.61 V | about 5 %, from the 11 V zener D19 |
| TP3, bias fine, wanted | +0.0259 V × code | 0 to +6.61 V | about 5 % |
| TP5, bias coarse, real position | about 1.23 × TP6 | depends on VR1 and VR3 | 0.98 to 1.64 × TP6, plus or minus 1.8 V |
| TP2, bias fine, real position | about 1.09 × TP3 | depends on VR2 and VR4 | 0.87 to 1.45 × TP3, plus or minus 1.6 V |
| TP7, load current | 0.38 V + 0.050 V per µA | 0.38 to about 10 V | about 3 % |

*[S: 16; C. The errors are estimates from usual part tolerances, I]*

- **TP4 is negative.** U5 inverts the filament signal, and the output is called FIL −V. *[S: 16]* Earlier editions of these pages gave 6.6 V without the sign.
- **TP5 is not equal to TP6, and TP2 is not equal to TP3.** The motors stop when a trimmed fraction of both is equal. Check that TP5 moves in step with TP6 and then stands still. Do not adjust VR1 to VR4 to make them equal.
- **On TP7, about 0.4 V with HT off is right.** R22 adds it on purpose, and the firmware subtracts 10 counts for it. 0 V means a fault. *[S: 16; F: 3464–346A]* 150 µA, where the PC switches HT off, is about 7.9 V.
- VR1 to VR4 here are trimmers on BJ. The bias resistors in the tank are also called VR1 and VR2.

## By kV

TP1 is present with HT off too. "Filament at full" is the output for setting 255. The last column is the lowest filament setting at which [a broken filament is reported](3-troubleshooting.md#a-broken-filament-is-not-reported).

| kV | Code | TP1 output | TP1, V | Range pin P9.3 | P9.2 | Filament % | Filament at full: output, TP4 | Break reported from setting |
|---|---|---|---|---|---|---|---|---|
| 30 | 0 | 255 | 9.96 | low | high | 100 | 255, −6.63 V | 128 |
| 25 | 5 | 213 | 8.32 | low | high | 100 | 255, −6.63 V | 128 |
| 20 | 10 | 170 | 6.64 | low | high | 100 | 255, −6.63 V | 128 |
| 15 | 15 | 128 | 5.00 | low | high | 100 | 255, −6.63 V | 128 |
| 12 | 18 | 102 | 3.98 | low | high | 98 | 249, −6.47 V | 131 |
| 10 | 20 | 85 | 3.32 | low | high | 98 | 249, −6.47 V | 131 |
| 9 | 21 | 77 | 3.01 | low | high | 96 | 244, −6.34 V | 134 |
| 8 | 22 | 68 | 2.66 | low | high | 96 | 244, −6.34 V | 134 |
| 7 | 23 | 60 | 2.34 | low | high | 95 | 242, −6.29 V | 135 |
| 6 | 24 | 51 | 1.99 | low | high | 94 | 239, −6.21 V | 137 |
| 5 | 25 | 43 | 1.68 | low | high | 94 | 239, −6.21 V | 137 |
| 4 | 26 | 34 | 1.33 | low | high | 91 | 232, −6.03 V | 141 |
| 3.0 | 27 | 255 | 9.96 | **high** | high | 89 | 226, −5.87 V | 144 |
| 2.5 | 32 | 213 | 8.32 | high | high | 89 | 226, −5.87 V | 144 |
| 2.0 | 37 | 170 | 6.64 | high | high | 87 | 221, −5.74 V | 148 |
| 1.5 | 42 | 128 | 5.00 | high | high | 87 | 221, −5.74 V | 148 |
| 1.0 | 47 | 85 | 3.32 | high | high | 87 | 221, −5.74 V | 148 |
| 0.9 | 48 | 77 | 3.01 | high | **low** | 87 | 221, −5.74 V | 148 |
| 0.5 | 52 | 43 | 1.68 | high | low | 87 | 221, −5.74 V | 148 |

*[F: 1C04–1C64, 1D1A, 3562; C]* The other steps are printed by the tool. **30 kV and 3 kV give the same TP1.** Only the range pin tells them apart, so a stuck range relay means ten times too much or too little.

## Filament

Output = setting × percentage / 100, rounded down. TP4 = −0.0260 V × output. *[F: 2B8C–2BA8; C]*

| Case | kV | Setting | Output | TP4, V |
|---|---|---|---|---|
| **This machine, 6 March 2002** | 15 | 156 | 156 | −4.05 |
| **This machine, 16 February 2002** | 3 | 128 | 113 | −2.94 |
| Filament test, any kV from 15 up | 15 to 30 | 160 | 160 | −4.16 |
| Filament test | 3 | 160 | 142 | −3.69 |
| Start of gun alignment (200) | 5 | 200 | 188 | −4.89 |
| End of its search (108) | 5 | 108 | 101 | −2.63 |
| **HT off, normal** | any | any | 0 (or 1) | 0.00 (−0.03) |
| **HT off, [filament fault](3-troubleshooting.md#filament-stays-at-maximum-after-ht-off)** | any | any | **255** | **−6.63** |

Settings of 2002: [adjustment values](../../../sem-ffy00-adjustment-2002.md). An output of 1 with HT off happens when HT goes off while the filament is rising. It is harmless. *[E: `--patch`]*

## Bias

The PC sends its table to the board at every start. These are **this machine's values of March 2002**, next to the ones built into the chip. If TP6 and TP3 show the built-in values after the PC software has started, the table did not arrive.

| kV | Coarse 2002 | TP6, V | Fine 2002 | TP3, V | Built-in, both | TP6 = TP3, V |
|---|---|---|---|---|---|---|
| 30 | 99 | 2.57 | 125 | 3.24 | 154 | 3.99 |
| 25 | 85 | 2.20 | 100 | 2.59 | 131 | 3.40 |
| 20 | 75 | 1.94 | 95 | 2.46 | 108 | 2.80 |
| 15 | 47 | 1.22 | 80 | 2.07 | 85 | 2.20 |
| 10 | 40 | 1.04 | 53 | 1.37 | 60 | 1.56 |
| 5 | 24 | 0.62 | 30 | 0.78 | 37 | 0.96 |
| 3 | 14 | 0.36 | 25 | 0.65 | 24 | 0.62 |
| 2.5 | 12 | 0.31 | 17 | 0.44 | 21 | 0.54 |
| 2 | 0 | 0 | 84 | 2.18 | 0 / 191 | 0 / 4.95 |
| 1.5 | 0 | 0 | 60 | 1.56 | 0 / 140 | 0 / 3.63 |
| 1 | 0 | 0 | 35 | 0.91 | 0 / 89 | 0 / 2.31 |

*[F: 0100–0169; D: backup files; C]* The values on the microscope's PC today may be different. Look them up there first.

During a kV change both outputs go to 255 (6.61 V) for 2 s. *[F: 1BF4; E: `kv_on`]*

## Load current

| µA | Count sent (62xx) | TP7, V |
|---|---|---|
| 0 | 0 | 0.38 |
| 40 | 51 (33h) | 2.4 |
| 85 | 109 (6Dh) | 4.6 |
| 150 | 192 (C0h) | 7.9 |
| 151.6, PC switches HT off | 194 (C2h) | 8.0 |
| 191, end of the scale | 245 (F5h) | 10.0 |

*[F: 3464–347A; S: 13, 16; C]* The reading contains about 1 µA per kV through the feedback resistor. *[I]* So with a cold filament it is not 0. JEOL gives 30 µA at 30 kV for the JSM-T330A, whose tank has the same resistor, and a JSM-5800LV shows [about 25 µA at 25 kV](../../../Research/high-voltage.md#load-current-what-is-normal), which fits.

## What these numbers cannot tell

- Whether the high voltage itself is right. TP1 is the request, not the result.
- The real filament current or temperature. The step from TP4 to amperes is not on the drawings.
- Where VR1 to VR4 on this board are set, so the exact TP5 and TP2.

**The most useful record:** on a working machine, note TP1 to TP7 at 5, 15 and 30 kV, with the filament setting and the load current shown.
