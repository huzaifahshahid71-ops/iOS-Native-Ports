#!/usr/bin/env bash
# Older-format mods applied to the game prepared for them (tools/older_mod_base.py), as a build with
# them does it: the files their code embeds put where it reads them, their patched functions made
# (horizon-pe-patch, all the mods in one call, so two that patch one function share its copy),
# applied (horizon-mixins) and built into the program's package (older_mod_wire.py).
#
#   older_mod_apply.sh BASE PREPARED PACKAGE FEATURES WORK MOD_DIR...
#
# BASE: the prepared game (staged, with its build data); PREPARED: older_mod_base.py's OUT (the
# source the copies are taken from, native-hooks.json); PACKAGE: the program's package in BASE
# (crates/horizon-game for the desktop, crates/horizon-ios-game for the phone); FEATURES: the
# features its game crate is built with; WORK: a folder for the patch crates and the logs.
# TOOLS (horizon-pe-patch) and MIXINS (horizon-mixins) name the tools. Exit 2 when the patch
# generator refuses a mod, 3 when horizon-mixins does, 4 when the wiring fails; the reason is the
# last lines of WORK/<step>.log.
set -uo pipefail
if [ "$#" -lt 6 ]; then
  sed -n '2,16p' "$0"
  exit 64
fi
base=$1 prepared=$2 package=$3 features=$4 work=$5
shift 5
here=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$work"

# The files a mod's code embeds (`native_data!("id", "file")`), where the macro reads them: the
# source's native-data/<id>/, as the older route lays them out.
for dir in "$@"; do
  python3 - "$dir" "$base/native-data" <<'PY' || exit 2
import pathlib, re, shutil, sys
bundle, out = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
for code in bundle.rglob('*.rs'):
    for owner, name in re.findall(r'native_data!\(\s*"([^"]+)"\s*,\s*"([^"]+)"', code.read_text(encoding='utf-8', errors='replace')):
        found = [p for p in bundle.rglob(pathlib.Path(name).name) if p.is_file() and p.as_posix().endswith(name)]
        if not found:
            sys.exit(f'{bundle.name}: {name}, which its code embeds, is not in the bundle')
        target = out / owner / name
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(found[0], target)
PY
done

if ! "$TOOLS/horizon-pe-patch" "$prepared/source" "$base" "$work/patch" \
     --hooks "$prepared/native-hooks.json" "$@" > "$work/patch.log" 2>&1; then
  exit 2
fi
if python3 -c "import json,sys; sys.exit(0 if json.load(open(sys.argv[1]))['mixins'] else 1)" "$work/patch/plan.json"; then
  if ! "$MIXINS" apply --workspace "$work/patch/patch-workspace" --mods "$work/patch/patch-mods" \
       --out "$work/patch/patch-applied" > "$work/mixins.log" 2>&1; then
    exit 3
  fi
fi
if ! python3 "$here/older_mod_wire.py" "$base" "$work/patch" "$package" "$features" > "$work/wire.log" 2>&1; then
  exit 4
fi
