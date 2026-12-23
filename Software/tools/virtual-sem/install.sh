#!/bin/sh
# Prepares a Wine folder with JEOL's PC software 5.26 and the two stand-in libraries.
# Usage: install.sh "FOLDER WITH THE .z FILES" NEW-WINE-FOLDER
# FOLDER is ".../JSM-5610LV-software/5610E_Ver526". Nothing is written there.
set -e; H=$(cd "$(dirname "$0")" && pwd); D=$1; export WINEPREFIX=$2 WINEDEBUG=-all WINEDLLOVERRIDES='mscoree,mshtml='
[ -e "$WINEPREFIX" ] && { echo "$WINEPREFIX exists already"; exit 1; }
T=$(mktemp -d); for z in lib system sem windows; do python3 "$H/unpack.py" "$D/$z.z" "$T/$z"; done
wineboot -i; W=$WINEPREFIX/drive_c/windows; S=$W/syswow64
cp -r "$T/sem" "$WINEPREFIX/drive_c/SEM"; cp "$T"/windows/* "$W"/
for f in "$T"/lib/* "$T"/system/*; do                      # JEOL's own and the Visual Basic parts. Wine keeps its own system files
  n=$(basename "$f" | tr A-Z a-z)
  case $n in msvcrt40.dll|mfc4*|msvbvm*|oc25.dll) rm -f "$S/$n"; cp "$f" "$S/$n";; *) [ -e "$S/$n" ] || cp "$f" "$S/$n";; esac
done
sh "$H/build.sh" "$T"; cp "$T/wnaspi32.dll" "$T/fp3d32.dll" "$S"/; rm -rf "$T"
export WINEDLLOVERRIDES='mscoree,mshtml=;msvcrt40,mfc40,mfc42,msvbvm60=n,b'
for f in "$S"/*32.ocx "$S"/ltocx*.ocx "$S"/mscom*.ocx "$S"/msflx*.ocx; do wine regsvr32 /s "C:\\windows\\syswow64\\$(basename "$f")" || echo "not registered: $f"; done
sed -i 's/^Type=.*/Type=JSM-5600\r/' "$W"/[Ss][Ee][Mm].[Ii][Nn][Ii]
echo "Ready. See README.md for the start"
