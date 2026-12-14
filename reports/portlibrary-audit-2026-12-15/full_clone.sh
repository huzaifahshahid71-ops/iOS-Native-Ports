#!/usr/bin/env bash
# Full shallow clone of one upstream (no submodules, nothing executed). Usage: full_clone.sh <slug>
s="$1"; d="/home/claude/full/$s"; url="https://github.com/${s/__//}"
[ -f "/home/claude/full/.done_$s" ] && exit 0
if [ -f "/home/claude/upstream/$s/.checkout_done" ]; then ln -sfn "/home/claude/upstream/$s" "$d"; touch "/home/claude/full/.done_$s"; exit 0; fi
export GIT_TERMINAL_PROMPT=0 GIT_LFS_SKIP_SMUDGE=1
if timeout 1500 git clone -q --depth 1 --no-recurse-submodules "$url" "$d" 2> "/home/claude/full/.err_$s"; then touch "/home/claude/full/.done_$s"; else echo fail > "/home/claude/full/.fail_$s"; fi
