#!/bin/sh
# Refuses a commit (or a release) that would include disc images, game executables, code or data generated from a game, signing
# files, or paths of the machine it was built on. Installed as .git/hooks/pre-commit by scripts/install_hooks.sh; run it by hand
# with --all before a push or a release. Output names only the offending paths, never file contents.

if [ "$1" = "--all" ]; then
    files=$(git ls-files)
else
    files=$(git diff --cached --name-only --diff-filter=ACMR)
fi
[ -z "$files" ] && exit 0

bad=0
say() { echo "check_private: $1: $2" >&2; bad=1; }

for f in $files; do
    [ -f "$f" ] || continue
    case "$f" in
        *.p12|*.pfx|*.pem|*.key|*.cer|*.mobileprovision) say "$f" "key or signing file" ;;
        *.iso|*.ISO|*.chd|*.cso|*.zso|*.mdf|*.nrg|*.ecm|*.elf|*.ELF|*.irx|*.IRX|*.ipa|*.bios|*.mcd|*.ps2|*.sav) say "$f" "disc image, game executable or save" ;;
        *.bkov|*.xdelta|*.ppf|*.dds|*.DDS|*.pak|*.7z|*.rar) say "$f" "game data, patch or texture pack" ;;
        SL[A-Z][A-Z]_*|*/SL[A-Z][A-Z]_*|SC[A-Z][A-Z]_*|*/SC[A-Z][A-Z]_*) say "$f" "PS2 boot executable name" ;;
        Generated/*|*/Generated/*|Generated-*/*|*/Generated-*/*|*/iop-captures/*|*/vu-snapshots/*|*/disc-probe/*) say "$f" "game-derived path" ;;
    esac
    # magic numbers: ELF executables and ISO 9660 images
    if [ "$(head -c 4 "$f" 2>/dev/null | od -An -tx1 | tr -d ' \n')" = "7f454c46" ]; then
        say "$f" "ELF executable"
    fi
    if [ "$(dd if="$f" bs=1 skip=32769 count=5 2>/dev/null)" = "CD001" ]; then
        say "$f" "ISO 9660 image"
    fi
    # paths of this machine
    if [ -n "$HOME" ] && grep -Iq -F "$HOME" "$f" 2>/dev/null; then
        say "$f" "contains this machine's home folder path"
    fi
    if grep -Iq -E "/Volumes/[A-Za-z0-9]" "$f" 2>/dev/null; then
        say "$f" "contains a /Volumes path"
    fi
    # large blobs (game data, generated code) do not belong here
    size=$(wc -c < "$f" | tr -d ' ')
    if [ "$size" -gt 5242880 ]; then
        say "$f" "larger than 5 MB ($size bytes)"
    fi
done

if [ $bad -ne 0 ]; then
    echo "check_private: refused; move these out of the repository (game files stay in the build workspace)" >&2
    exit 1
fi
exit 0
