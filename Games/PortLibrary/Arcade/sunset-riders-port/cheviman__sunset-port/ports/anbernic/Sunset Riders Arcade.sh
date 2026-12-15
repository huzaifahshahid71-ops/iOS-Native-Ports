#!/bin/sh
# Sunset Riders Arcade for Anbernic's H700 handhelds (stock firmware): the arcade version in the folder ssriders beside
# this script, with the firmware's SDL2; what it says goes to ssriders/ssriders.log
HERE=$(cd "$(dirname "$0")" && pwd)
cd "$HERE/ssriders" || exit 1
chmod +x "./Sunset Riders Arcade" 2>/dev/null
"./Sunset Riders Arcade" > ssriders.log 2>&1
sync
