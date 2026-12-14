#!/bin/sh
# mac_boot_test.sh <name> <seconds> -- a headless run of the Mac build of the
# same lift the iOS app carries, to check boot/menus without the phone.
# Frames every 10 s in $OUT/<name>/tNNN.png, the log in $OUT/<name>.log.
#   EXE   the Mac build's binary     VFS  the folder holding PS3_GAME (+ EBOOT.elf in USRDIR)
#   WORK  where dev_hdd0, saves and the shader cache go     OUT  results
# Extra environment passes through (PAD_SCRIPT, PS3_* diagnostics).
name=${1:?name}; secs=${2:-180}
W=${WORK:-$PWD/mactest}
VFS=${VFS:?set VFS to the folder holding PS3_GAME}
EXE=${EXE:?set EXE to the Infamous2Recomp binary of the Mac build}
OUT=${OUT:-$W/out}
here=$(cd "$(dirname "$0")" && pwd)
PY=${PY:-$here/../../.venv/bin/python}
dir="$OUT/$name"; rm -rf "$dir"; mkdir -p "$dir" "$W/dev_hdd0" "$W/gamedata" "$W/shader-cache"
export PS3_VFS_ROOT="$VFS" PS3_HDD0_ROOT="$W/dev_hdd0" PS3_GAMEDATA_ROOT="$W/gamedata"
export PS3_DEV_FLASH="${PS3_DEV_FLASH:-$HOME/Library/Application Support/rpcs3/dev_flash}"
export PS3_SHADER_CACHE="$W/shader-cache" PS3_TITLE="inFAMOUS 2" PS3_LANG="${PS3_LANG-en}"
export PS3RECOMP_METAL_HEADLESS=1 HEADLESS=1 SDL_AUDIODRIVER=dummy PS3_PAD_SDL="${PS3_PAD_SDL:-0}"
export GCM_SEMA_ACQUIRE="${GCM_SEMA_ACQUIRE:-1}" GCM_SEMA_ACQUIRE_MS="${GCM_SEMA_ACQUIRE_MS:-200}"
export GCM_PARK_GRACE_MS="${GCM_PARK_GRACE_MS:-1000}" PS3RECOMP_METAL_FRAME_DUMP="$dir/frame.ppm"
cd "$W"
caffeinate -i "$EXE" "$VFS/PS3_GAME/USRDIR/EBOOT.elf" > "$OUT/$name.log" 2>&1 &
pid=$!; start=$(date +%s)
while kill -0 $pid 2>/dev/null && [ $(( $(date +%s) - start )) -lt "$secs" ]; do
    sleep 10
    t=$(( $(date +%s) - start ))
    [ -f "$dir/frame.ppm" ] && cp "$dir/frame.ppm" "$dir/t$(printf %03d $t).ppm" 2>/dev/null
done
if kill -0 $pid 2>/dev/null; then pkill -9 -P $pid 2>/dev/null; kill -9 $pid; echo "ran ${secs}s (killed)"
else wait $pid; echo "exited after $(( $(date +%s) - start ))s, status $?"; fi
rm -f "$dir/frame.ppm"
for f in "$dir"/t*.ppm; do [ -f "$f" ] && "$PY" -I "$here/../../infamous2-lle/tools/ppm2png.py" "$f" "${f%.ppm}.png" >/dev/null && rm -f "$f"; done
ls "$dir" | tr '\n' ' '; echo
