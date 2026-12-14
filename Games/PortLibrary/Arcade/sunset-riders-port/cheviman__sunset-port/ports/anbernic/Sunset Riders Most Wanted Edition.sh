#!/bin/sh
# Sunset Riders Most Wanted Edition for Anbernic's H700 handhelds (stock firmware): the console version in the folder ssriders beside
# this script, with the firmware's SDL2; what it says goes to ssriders/ssriders.log
HERE=$(cd "$(dirname "$0")" && pwd)
cd "$HERE/ssriders" || exit 1
chmod +x "./Sunset Riders Most Wanted Edition" 2>/dev/null
"./Sunset Riders Most Wanted Edition" > ssriders.log 2>&1
sync
