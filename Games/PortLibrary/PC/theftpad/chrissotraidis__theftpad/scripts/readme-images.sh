#!/bin/sh
# readme-images.sh <backdrop image> [simulator name]: captures the README's pictures with testReadmeImages in a Simulator
# that has the owner's game data (scripts/sim-seed-game-data.sh). TheftPad draws the backdrop, an image of its own,
# over the game (TP_README_BACKDROP), so the pictures show its controls and menus without any GTA2 artwork.
# The README's backdrop is docs/readme/city-backdrop.jpg.
# Writes docs/readme/theftpad-<state>-<device>.jpg, device being "ipad" or "iphone" from the Simulator's name.
set -eu
ROOT=$(cd "$(dirname "$0")/.." && pwd)
BACKDROP=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
SIMULATOR=${2:-TheftPad iPad Pro 13}
case $SIMULATOR in
    *iPad*) DEVICE=ipad ;;
    *) DEVICE=iphone ;;
esac
"$ROOT/scripts/sim-play-city.sh" ste "$SIMULATOR"
STATUS=0
TEST_RUNNER_TP_README_BACKDROP="$BACKDROP" "$ROOT/scripts/ios-uitest.sh" testReadmeImages "$SIMULATOR" > /dev/null || STATUS=$?
"$ROOT/scripts/sim-play-city.sh" off "$SIMULATOR"
RUN=$(ls -td "$ROOT"/build/uitest/testReadmeImages-*/ | head -1)
python3 - "$RUN" "$ROOT/docs/readme" "$DEVICE" <<'EOF'
import json, os, sys
from PIL import Image
run, out, device = sys.argv[1:4]
for test in json.load(open(os.path.join(run, "manifest.json"))):
    for attachment in test["attachments"]:
        state = attachment["suggestedHumanReadableName"].split("_")[0].replace("readme-", "", 1)
        target = os.path.join(out, "theftpad-%s-%s.jpg" % (state, device))
        image = Image.open(os.path.join(run, attachment["exportedFileName"])).convert("RGB")
        # The Simulator stores a landscape screenshot in the device's portrait pixel order.
        if image.height > image.width:
            image = image.rotate(90, expand=True)
        image.thumbnail((1600, 1600), Image.LANCZOS)
        image.save(target, quality=88, optimize=True)
        print(target)
EOF
exit $STATUS
