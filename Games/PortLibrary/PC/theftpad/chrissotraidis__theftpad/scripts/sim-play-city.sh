#!/bin/sh
# sim-play-city.sh <wil|ste|bil|off> [simulator name]: makes TheftPad in a Simulator start straight in a city, through the
# original game's own debug settings (skip_frontend, mapname, stylename, scriptname in gta2_registry.ini's Debug key), or
# restores the start menu with "off". For tests of each district; never on a player's device.
set -eu
CITY=$1
SIMULATOR=${2:-TheftPad iPhone 17 Pro}
CONTAINER=$(xcrun simctl get_app_container "$SIMULATOR" com.theftpad.TheftPad data)
REGISTRY="$CONTAINER/Library/Application Support/TheftPad/GTA2/gta2_registry.ini"
python3 - "$REGISTRY" "$CITY" <<'EOF'
import re, sys
path, city = sys.argv[1], sys.argv[2]
text = open(path).read()
section = '[HKLM\\SOFTWARE\\DMA Design Ltd\\GTA2\\Debug]'
keys = ('skip_frontend', 'mapname', 'stylename', 'scriptname')
lines = [l for l in text.split('\n') if not any(l.startswith(k + ' = ') for k in keys)]
text = '\n'.join(lines)
if city != 'off':
    values = 'skip_frontend = dword:00000001\nmapname = sz:%s.gmp\nstylename = sz:%s.sty\nscriptname = sz:%s.scr' % (city, city, city)
    if section in text:
        text = text.replace(section, section + '\n' + values, 1)
    else:
        text = text.rstrip('\n') + '\n\n' + section + '\n' + values + '\n'
open(path, 'w').write(text)
EOF
echo "sim-play-city: $CITY in $REGISTRY"
