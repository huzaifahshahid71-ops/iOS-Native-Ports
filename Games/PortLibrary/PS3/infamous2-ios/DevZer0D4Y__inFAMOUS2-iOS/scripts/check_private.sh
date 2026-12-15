#!/bin/sh
# Refuses a commit (or a release) that would include game or firmware files, code or data generated from them,
# signing files, or paths of the machine it was built on. Installed as .git/hooks/pre-commit by
# scripts/install_hooks.sh; run it by hand with --all before a push or a release. Output names only the
# offending paths, never file contents.

if [ "$1" = "--all" ]; then
    files=$(git ls-files)
else
    files=$(git diff --cached --name-only --diff-filter=ACMR)
fi
[ -z "$files" ] && exit 0

bad=0
say() { echo "check_private: $1: $2" >&2; bad=1; }

IFS='
'
for f in $files; do
    [ -f "$f" ] || continue
    case "$f" in
        *.p12|*.pfx|*.pem|*.key|*.cer|*.mobileprovision) say "$f" "key or signing file" ;;
        *.elf|*.ELF|*.self|*.SELF|*.sprx|*.SPRX|*.prx|*.PRX|*.BIN|*.bin|*.PUP|*.pup|*.pkg|*.PKG|*.ipa|*.app/*) say "$f" "game, firmware or app executable" ;;
        *.rap|*.RAP|*.rif|*.edat|*.EDAT|*.sdat|*.SDAT|*.SFO|*.sfo|*.psarc|*.PSARC|*.bik|*.BIK|*.iso|*.ISO|*.7z|*.rar) say "$f" "game data, licence or disc image" ;;
        ICON0.PNG|*/ICON0.PNG|PIC*.PNG|*/PIC*.PNG|SND0.AT3|*/SND0.AT3) say "$f" "game artwork or sound" ;;
        PS3_GAME/*|*/PS3_GAME/*|dev_flash/*|*/dev_flash/*|dev_hdd0/*|*/dev_hdd0/*|vfs/*|*/vfs/*) say "$f" "game or firmware folder" ;;
        recompiled/*|*/recompiled/*|lle/*|*/lle/*|lle_spu/*|*/lle_spu/*|spu/*|*/spu/*|spu_miss/*|*/spu_miss/*|*/jobmods/*) say "$f" "code generated from the game" ;;
        ipa/*|*/ipa/*|build/*|*/build/*|build-*/*|*/build-*/*|out/*|*/out/*) say "$f" "build output" ;;
    esac
    # magic numbers: ELF/SELF executables, PS3 packages and archives
    case "$(head -c 4 "$f" 2>/dev/null | od -An -tx1 | tr -d ' \n')" in
        7f454c46) say "$f" "ELF executable" ;;
        53434500) say "$f" "SELF/SPRX (SCE) file" ;;
        7f504b47) say "$f" "PS3 package" ;;
        50534152) say "$f" "PSARC archive" ;;
        00505346) say "$f" "PARAM.SFO" ;;
    esac
    # paths of this machine
    if [ -n "$HOME" ] && grep -Iq -F "$HOME" "$f" 2>/dev/null; then
        say "$f" "contains this machine's home folder path"
    fi
    # (the launcher's tests use a mounted disk image, /Volumes/infamous2-recomp-...)
    if grep -I -E "/Volumes/[A-Za-z0-9]" "$f" 2>/dev/null | grep -qv "/Volumes/infamous2-recomp-"; then
        say "$f" "contains a /Volumes path"
    fi
    # large blobs (game data, generated code) do not belong here; the toolkit patch is the one large text file
    size=$(wc -c < "$f" | tr -d ' ')
    if [ "$size" -gt 8388608 ]; then
        say "$f" "larger than 8 MB ($size bytes)"
    fi
done

if [ $bad -ne 0 ]; then
    echo "check_private: refused; move these out of the repository (game files stay in the build workspace)" >&2
    exit 1
fi
exit 0
