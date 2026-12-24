# Running it on another computer

What the files show about installing 5.26 and 4.04 on a new, old or virtual computer. **Tried only without a microscope:** both versions run in Wine on Linux with a [simulated microscope](../tools/virtual-sem/README.md). The rest is read from the files and marked *[I]* where it is a conclusion.

## The short answer

| You want | What works |
|---|---|
| **The microscope running with the least risk** | A PC of its time with Windows 98 or NT 4, or XP if the capture card is a [3Dx](#which-windows-for-which-capture-card), an Adaptec SCSI card and the FlashPoint capture card. Keep the old PC, and make an image of its disk first |
| To look at the software or train | Any Linux PC with the [simulated microscope](../tools/virtual-sem/README.md) |
| To open old pictures and reports | Any computer: pictures are normal bitmaps, [dpread.py](8-file-formats.md#reports-dp1-to-dp5) opens reports |
| The microscope on a newer computer | **32-bit Windows 7 works for the owner of a JSM-6060,** a relative with the same kind of software. Not tried with 5.26. [Details](../../Research/software.md#1-a-jsm-6060-back-to-life-on-windows-7) |

## What the software needs

| Need | 5.26 | 4.04 |
|---|---|---|
| Windows | 98, NT 4, 2000 and XP *[change list, setup texts]* | NT 4 on Filipe's PC in 2002 |
| Screen | 1024 × 768 | 800 × 600 |
| SCSI card with an ASPI driver | Yes. `ASPI32.EXE` is on the disc | Yes |
| Capture card | FlashPoint 3D or 3Dx, for the live picture only | FlashPoint 3D |
| Serial ports | COM1 for the operation panel, COM2 for a motor stage | The same |
| Printer | Reports crash without one *[E: Wine]* | Not tried |

**The PC of Filipe's microscope in 2002:** a Dell with a Pentium III class processor, Windows NT 4.0 Service Pack 6, an Adaptec Ultra160 SCSI card (driver `adpu160m`), EZ-SCSI 5.0 with ASPI from September 1999, FlashPoint 3D with setup 1.54 and an S3 Savage3D display driver, 800 × 600 at 32 bit. *[system settings in the [disk backup](../README.md#disk-backups)]* Windows was installed on 12 February 2002, six days before the first backup, so the PC was probably new or reinstalled then *[I]*. **This list is a combination that worked.**

## What stands in the way on a new computer

| Obstacle | Why | Way around |
|---|---|---|
| **ASPI** | `SEM32.DLL` and `SEMMGR32.EXE` talk to the SCSI card only through `wnaspi32.dll`. New Windows has none | A replacement `wnaspi32.dll`. Ours sends every command over the network to a [simulator](../tools/virtual-sem/interface.md). The same file could talk to a program on a Linux PC that passes the commands on to a real SCSI card. **Another project did this with a real JSM-5600:** the program started and read values. Control failed there, because its FIS is too old. [Details](../../Research/software.md#2-linux-connected-to-a-real-jsm-5600) |
| **The capture card** | A video card with [drivers for old Windows only](#which-windows-for-which-capture-card) | The program also runs without it, after a message about `fp3d32.dll`. **Then there is no live picture,** but frozen pictures arrive over SCSI. The live picture is a separate [video signal](../../Communication/pc-to-hardware/1-links.md#live-picture) that a cheap USB video adapter can show. On a JSM-6060 a self-made `FP3D32.DLL` even puts it into JEOL's window. **If the FlashPoint drivers are installed without the card, the program crashed there** |
| **`SendKeys`** | Three windows of 5.26 press the Tab key by program: new recipe, delete recipe, new user. *[5E528C, 5E2DE5, 5DF48A]* Where Windows forbids it, the program stops with "Run-time error '70': Permission denied". Seen in Wine. Visual Basic 6 is known for the same fault on Windows Vista and later *[I, not tried]* | Do not open these windows. Recipes can be written in a [text editor](8-file-formats.md#user-files-and-recipes), executing them works. In a **copy** of `Jsm5000.exe`, replacing the three calls `FF 15 EC 10 40 00` by `83 C4 08 90 90 90` removes the fault *[E: Wine]* |
| **The installer** | `Setup.exe` is a 16-bit program. 64-bit Windows cannot start those | The programs themselves are 32-bit. Copy the files: [install.sh](../tools/virtual-sem/install.sh) shows which file goes where |

A virtual machine helps only with the installer. It must also get direct use of the SCSI card and the capture card. *[I]*

### Which Windows for which capture card

**The older card limits the choice of Windows.** The disc has these drivers in `VideoCapture`: *[folders and readme files on the disc]*

| Card | Models | Windows 95, 98 | NT 4 | 2000 | XP |
|---|---|---|---|---|---|
| **FlashPoint 3D**, in Filipe's PC in 2002 | 3252, 3255 | Yes | Yes | **None on the disc** | **None on the disc** |
| FlashPoint 3Dx | 3282 | Yes | Yes | Yes | Yes, by the maker's readme |

- **Look at the card before you install Windows.** Without the right driver there is no live picture. The PCI number tells which one it is: `5333:8A20` or `8A21` is the 3D, `5333:8C12` the 3Dx. *[driver files]*
- **"None on the disc" does not mean impossible.** The maker's manual of 2001 allows the 3D under Windows 2000, with the same driver as NT. A dealer describes XP too. [Sources](../../Research/software.md#capture-cards). Not tried with the driver on this disc.
- JEOL also used Matrox Orion and Euresys Picolo cards. This disc has no drivers for them.
- The card is also the graphics card of the PC. The maker says: display driver first, then the FlashPoint setup, on every Windows up to NT 4. The 3Dx setup installs both on 2000 and XP.
- Install the capture card before the JEOL software. *[I]*
- **A JSM-5600 runs on Windows XP with an Integral 9400-00110 card** in a Dell Precision 390. It needs one BIOS setting and a second graphics card in the PC. [Report](../../Research/software.md#8-a-jsm-5600-on-windows-xp-dead-and-repaired-in-october-2026)

## Installing by hand

This is what the installer does, and what was enough for Wine:

1. Unpack `sem.z`, `system.z`, `lib.z` and `windows.z` with [unpack.py](../tools/virtual-sem/unpack.py).
2. `sem.z` goes to `C:\SEM`, `system.z` and `lib.z` to the Windows system folder (`SysWOW64` on 64-bit), the `.ini` files in `windows.z` to the Windows folder. In Wine, the disc's own `msvcrt40`, `mfc4x` and `msvbvm60` must be used instead of Wine's.
3. Register the `.ocx` files with `regsvr32`. `INSTALL\RegOcx.bat` does all eleven.
4. **Replace the supplied `.ini` files with those of the microscope:** `adjust.ini`, `afcalin.ini`, `gunbias.ini`, `stigma.ini`, `Lbg.ini`, `semmgr.ini`, `sem.ini`, and the `USER` folder.
5. In `seminfo.ini`, set `FILAMENT` to 0, and see that none of the `.ini` files is read-only. [Why](15-first-ht-on.md)
6. Check [the model name](2-settings.md#the-model-name), the [panel](2-settings.md#settings-that-solve-problems), the serial ports and the mains frequency.

**JEOL's installer ends with `AdjInst.exe`,** which asks for the diskette with the system backup in drive A. That is the moment to put in the [backup floppy](../JSM-5600-floppies/README.md#using-the-disks), or press Cancel and copy the files by hand. Without it the PC keeps the example values of another microscope. *[installer script, `AdjInst.exe`]*

4.04 has no installer in the files. Copied from the disk backup it also runs. It needs its own `SEM32.DLL` and `.ini` files, and the older picture library `LTOCX10N.OCX` with its files. **Do not mix the two versions:** both use the same file names in the Windows folder.

## First start with a microscope

Do it in this order, so that a mistake cannot switch something on. *[I, not tried]*

1. HT off, filament control down, motor stage unplugged or `STAGE=OFF`.
2. See that the SCSI card lists a device with the maker `JEOL` when the PC starts.
3. Start the software. Wrong or missing values show at once: vacuum state, kV, magnification.
4. Close it, and see that HT is off on the console.
5. **Do the [check before the first HT ON](15-first-ht-on.md).** A wrong value in `seminfo.ini` heats the filament to its maximum.
6. Only then use HT.

## Not known

- Whether 5.26 itself runs on Windows 7 to 11. The related JSM-6060 software runs on 32-bit Windows 7 in compatibility mode XP SP3, and failed on 64-bit.
- Whether the timing of a virtual SCSI card is good enough for pictures. The program gives up after 5 s for one command. Reading values through a bridge worked.
- Which picture library versions the installer registers on each Windows.
