#!/bin/bash
# revert_guard.sh <branch-hash> [target=060-gaps-int] [since="48 hours ago"]
# revert_guard.sh --merged <merge-commit> [since="48 hours ago"]
# Run before each merge into gaps-int: warns when the merge would delete lines OTHER branches landed
# recently (a stale-copy silent revert, as one branch once did to three other fixes).
# The work is in revert_guard.py (a few git processes per run; the per-line shell version took 45 min a merge).
# Exit 0 clean, 1 findings (LOST/STALE lines printed), 2 error.
here=$(dirname "$0")
if [ "${1:-}" = "--merged" ]; then
  exec python "$here/revert_guard.py" --merged "${2:?usage: revert_guard.sh --merged <merge> [since]}" --since "${3:-48 hours ago}"
fi
exec python "$here/revert_guard.py" "${1:?usage: revert_guard.sh <branch-hash> [target] [since]}" \
  --target "${2:-060-gaps-int}" --since "${3:-48 hours ago}"
