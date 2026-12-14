#!/bin/sh
# deliver.sh <ipa> <archive.7z> <EBOOT.elf> -- unattended delivery to the iPhone:
#   1. wait for the phone on USB, copy the IPA into ESign's Documents
#   2. wait until the app (com.devz.infamous2) is installed (ESign keeps the id)
#   3. stream the game data + EBOOT.elf into its Documents (push_game_data.py)
# PMD = a python with pymobiledevice3 (default python3); UDID = the phone (required).
ipa="$1"; archive="$2"; eboot="$3"
here=$(cd "$(dirname "$0")" && pwd)
PMD="${PMD:-python3}"
UDID="${UDID:?set UDID to the UDID of the phone (xcrun devicectl list devices)}"
BUNDLE="${BUNDLE:-com.devz.infamous2}"
ESIGN="${ESIGN:-p3.xyz.yyyue.esign}"
deadline=$(( $(date +%s) + ${HOURS:-8} * 3600 ))
say() { echo "[$(date +%H:%M:%S)] $*"; }
connected() { "$PMD" -m pymobiledevice3 usbmux list 2>/dev/null | grep -q "$UDID"; }

say "waiting for the iPhone on USB"
until connected; do [ $(date +%s) -gt $deadline ] && { say "gave up"; exit 1; }; sleep 15; done
say "iPhone connected"
if [ -n "$ipa" ]; then
    n=0
    until xcrun devicectl device copy to --device "$UDID" --domain-type appDataContainer \
            --domain-identifier "$ESIGN" --source "$ipa" --destination "Documents/$(basename "$ipa")" >/dev/null 2>&1; do
        n=$((n+1)); [ $n -gt 40 ] && { say "could not copy the IPA to ESign"; break; }; sleep 15
    done
    [ $n -le 40 ] && say "IPA in ESign: $(basename "$ipa")"
fi
say "waiting for $BUNDLE to be installed (ESign)"
until "$PMD" -I "$here/push_game_data.py" --archive "$archive" --bundle "$BUNDLE" --dest infamous2/vfs \
        --eboot "$eboot" --udid "$UDID"; do
    [ $(date +%s) -gt $deadline ] && { say "gave up"; exit 1; }
    sleep 30
done
say "game data delivered"
