#!/usr/bin/env bash
# prepare-game-data.sh <GTA2 folder> [--device <udid or name> | --simulator <name>]
#
# Checks an installed copy of GTA2 for PC on this Mac (the Steam release, steamapps/common/Grand Theft Auto 2, or a
# CD or Rockstar Classics install) against the files reG2 needs (port/setup/install.cpp), and reports the music,
# intro movie and languages it has. With --device it copies the copy's data/ folder into TheftPad's Files folder
# (TheftPad › Import) on a connected iPhone or iPad, for "Import from TheftPad Folder"; with --simulator it installs
# it straight into TheftPad's game folder in that Simulator. Nothing is uploaded anywhere else.
set -euo pipefail

SOURCE="${1:?usage: prepare-game-data.sh <GTA2 folder> [--device <udid or name> | --simulator <name>]}"
MODE="${2:-}"
TARGET="${3:-}"
DATA="$SOURCE/data"
[[ -d "$DATA" ]] || DATA="$SOURCE"
[[ -f "$DATA/fstyle.sty" ]] || { echo "No GTA2 data folder (data/fstyle.sty) in $SOURCE" >&2; exit 1; }

# The files reG2 needs to reach the menus and play the three cities (kEssential in port/setup/install.cpp).
missing=0
for file in fstyle.sty nyc.gci wil.sty ste.sty bil.sty wil.gmp ste.gmp bil.gmp wil.scr ste.scr bil.scr \
            keyboard/eng_kb.cfg audio/fstyle.sdt audio/fstyle.raw audio/wil.sdt audio/wil.raw audio/ste.sdt \
            audio/ste.raw audio/bil.sdt audio/bil.raw frontend/1.tga frontend/2.tga frontend/3.tga frontend/mask.tga; do
    if [[ -z "$(find "$DATA" -ipath "$DATA/$file" -print -quit)" ]]; then
        echo "missing: data/$file"
        missing=$((missing + 1))
    fi
done
music=$(find "$DATA" -ipath "$DATA/gtaudio/*.wav" | wc -l | tr -d ' ')
languages=""
for code in e f g i s; do
    [[ -n "$(find "$DATA" -maxdepth 1 -iname "$code.gxt" -print -quit)" ]] && languages="$languages $code"
done
movie=$([[ -n "$(find "$DATA" -ipath "$DATA/movie/intro.bik" -print -quit)" ]] && echo yes || echo no)
echo "GTA2 data in $DATA"
echo "  essential files: $((24 - missing)) of 24"
echo "  music and radio: $music of 22 tracks"
echo "  intro movie: $movie"
echo "  languages (.gxt):${languages:- none}"
echo "  size: $(du -sh "$DATA" | cut -f1)"
[[ $missing -eq 0 && -n "$languages" ]] || { echo "This copy cannot run: see the missing files above." >&2; exit 1; }

case "$MODE" in
    "")
        ;;
    --device)
        [[ -n "$TARGET" ]] || { echo "--device needs a device identifier or name (xcrun devicectl list devices)" >&2; exit 1; }
        xcrun devicectl device copy to --device "$TARGET" --domain-type appDataContainer \
            --domain-identifier com.theftpad.TheftPad --source "$DATA" --destination Documents/Import/data
        echo "Copied to TheftPad › Import on $TARGET. In TheftPad choose Import from TheftPad Folder."
        ;;
    --simulator)
        CONTAINER=$(xcrun simctl get_app_container "${TARGET:-booted}" com.theftpad.TheftPad data)
        GAME="$CONTAINER/Library/Application Support/TheftPad/GTA2"
        mkdir -p "$GAME"
        rsync -a "$DATA/" "$GAME/data/"
        echo "Installed in $GAME"
        ;;
    *)
        echo "unknown option $MODE" >&2
        exit 1
        ;;
esac
