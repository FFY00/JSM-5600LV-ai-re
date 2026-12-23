# Normal values, from the help file and the service tools

For comparing with your microscope. The values are JEOL's, from `JSM5000.HLP` of 5.26 and from the windows of the service tools. The help is written for the JSM-5510, 5610 and 5910. The JSM-5610 values are used here, as the [closest relative](13-other-models.md). Times, cooling water, room and apertures are the same as in the [manuals](../../Documents/manuals.md) and not repeated.

## Load current for each voltage

| kV | Help: "adjust the bias to about", µA | Start target of `BIAS32.EXE`, µA |
|---|---|---|
| 30, 25 | 85 | 100 |
| 20, 15 | 85 | 90 |
| 10 | 75 | 80 |
| 5 | 60 | 60 |
| 3, 2.5 | 50 | 50 |
| 2, 1.5 | 45 | 45 |
| 1 | 40 | 40 |

**Use the lower ones for normal work.** They spare the filament. *[I]* Far above: bias too small or filament too far forward. Far below: filament not at saturation, or bias too large. *[I]* At 150 µA the software switches HT off.

Below 2 kV only the fine bias can be set.

## Conditions to start with

| Observation | kV | Spot | Other |
|---|---|---|---|
| First picture, SEI | about 20 | 20 to 30 | View, then ACB, then AFD |
| Low vacuum, dry sample | 15 | 20 to 30 | 30 Pa, BEI, Shadow 1 |
| Low vacuum, moist sample | | | Gun alignment first with a dry metal sample. 50 to 70 Pa |
| No picture in low vacuum | | | Go to high vacuum, WD 20 mm, gun alignment Semi Auto, then back |

Two times that are only in the help: the stage can be pulled out about **50 s** after Vent, and after a water failure let the water run **5 min** before power ON.

## Filament current by hand

1. Raise the filament slowly from the left end.
2. The picture gets bright for a moment: the **first peak**. This is not saturation.
3. Go on until brightness and load current no longer change: the **second peak**.
4. Stay just left of it, and always left of the orange part of the slider.

Automatic filament adjustment below 5 kV is done at 5 kV, and Full Auto at 30 kV. **So a gun alignment raises the voltage for a while,** also with a delicate sample.

## Standards holder

The files `C:\SEM\Stage\*.STG` are positions of the 15 standards in the holder of the X-ray option SHX, all at Z = 20 mm, T = 0, R = 0. They appear under "Standard" in the stage file window. X, Y in mm:

| Y | X = 6 | X = 9 | X = 12 |
|---|---|---|---|
| 9 | Mg | Au | |
| 6 | Al | W | |
| 3 | Si | Sn | |
| 0 | Ti | Ag | ZrO2 |
| −3 | Cr | Mo | |
| −6 | Fe | Zn | |
| −9 | Ni | Cu | |

The same files are in 4.04. Needs the motor stage.
