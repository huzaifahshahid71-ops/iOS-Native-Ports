#!/bin/bash
# Package the portable MinGW Windows build made by platforms/build.sh.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
source "$ROOT/platforms/env.sh" "${2:-windows-x86_64}"
B="$1"
OUT="$MOBILE_CACHE/dist"
D="$OUT/ReHoMM4"
rm -rf "$OUT"; mkdir -p "$D"
cp "$B/heroes4.exe" "$D/ReHoMM4.exe"
# SDL3 is the one runtime DLL we build and ship; the remaining libraries are linked statically.
SDL_DLL="$(find "$PREFIX" -maxdepth 3 -iname 'SDL3.dll' -type f -print -quit)"
[[ -n "$SDL_DLL" ]] || { echo "no SDL3.dll in $PREFIX" >&2; exit 1; }
cp "$SDL_DLL" "$D/SDL3.dll"
if [[ $TARGET == windows-arm64 ]]; then
  # llvm-mingw's runtime DLLs the exe imports (winpthread, libc++, libunwind), from its own folder.
  for dll in $(llvm-objdump -p "$D/ReHoMM4.exe" | awk '/DLL Name:/ {print $3}'); do
    f="$H4_LLVM_MINGW/aarch64-w64-mingw32/bin/$dll"
    [[ -f "$f" ]] && cp "$f" "$D/$dll"
  done
else
  # Homebrew/MinGW links this threading runtime dynamically; Windows does not
  # provide it, so it must travel beside the executable.
  WINPTHREAD="$(x86_64-w64-mingw32-g++ -print-sysroot)/x86_64-w64-mingw32/bin/libwinpthread-1.dll"
  [[ -f "$WINPTHREAD" ]] || { echo "no libwinpthread-1.dll in the MinGW toolchain" >&2; exit 1; }
  cp "$WINPTHREAD" "$D/libwinpthread-1.dll"
fi
cp "$MOBILE_CACHE/res/THIRD_PARTY_NOTICES.txt" "$D/THIRD_PARTY_NOTICES.txt"
# As the Linux app: the side panels and the translations built in.
[[ -d "$MOBILE_CACHE/res/wings" ]] && cp -R "$MOBILE_CACHE/res/wings" "$D/wings"
for p in "$MOBILE_CACHE"/res/*.h4p; do [[ -f "$p" ]] || continue; cp "$p" "$D/"; done
cat > "$D/README.txt" <<'TXT'
Heroes of Might and Magic IV for Windows (ReHoMM4)

This archive contains no game files. Unpack its contents directly into the GOG game's folder, beside
heroes4.exe, then start ReHoMM4.exe. It does not replace the game files. Saves and settings are in
%LOCALAPPDATA%\\ReHoMM4; save sync uses Documents\\ReHOMM4 (or `folder=` in player\\sync.conf).
The older preview location %LOCALAPPDATA%\\ReHoMM4\\game also still works.
TXT
# Keep the archive flat: extract it directly into a GOG game's directory.
(cd "$D" && zip -qry "$OUT/HeroesIV-$TARGET.zip" .)
echo "$TARGET: $OUT/HeroesIV-$TARGET.zip ($(du -sh "$OUT/HeroesIV-$TARGET.zip" | cut -f1))"
