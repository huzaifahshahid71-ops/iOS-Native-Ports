#!/usr/bin/env bash
set -euo pipefail
PORT_DIR="$(cd "$(dirname "${BASH_SOURCE}")/.." && pwd)"
REPO_DIR="${REPO_DIR:-$PORT_DIR/.work/DefJamFFNY-recomp}"
GAME_DIR="${GAME_DIR:-$PORT_DIR/game}"
OUT_DIR="${OUT_DIR:-$HOME/Desktop/DefJamFFNY-iOS-Mods}"
ZIP_PATH="$1"
MOD_ID="${2:-}"
python3 -m pip install --quiet pillow
mkdir -p "$OUT_DIR"
python3 "$REPO_DIR/setup/mods.py" install-local --data-dir "$OUT_DIR" --game-dir "$GAME_DIR" --capability fighters-v1 --capability wide-v1 --capability language-v1 --capability story-caf-v1 --archive "$ZIP_PATH"
if [ -n "$MOD_ID" ]; then
  python3 "$REPO_DIR/setup/mods.py" fighter-enable --data-dir "$OUT_DIR" --game-dir "$GAME_DIR" --capability fighters-v1 --capability wide-v1 --capability language-v1 --capability story-caf-v1 --id "$MOD_ID"
fi
python3 -c "import os; base=os.path.abspath('$OUT_DIR'); mf=os.path.join(base,'mod-manager/fighter-manifest.ini'); s=open(mf).read().replace(base+'/','__IOS_DATA__/').replace(os.path.abspath('$GAME_DIR')+'/','__IOS_DATA__/game/') if os.path.exists(mf) else ''; open(mf,'w').write(s) if s else None"
echo "Ready! Copy $OUT_DIR/mods and $OUT_DIR/mod-manager to your iOS Def Jam FFNY Documents folder."
