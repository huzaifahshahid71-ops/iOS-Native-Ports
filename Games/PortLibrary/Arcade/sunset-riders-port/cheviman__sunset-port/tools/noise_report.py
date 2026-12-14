"""
Name:        noise_report.py
Description: runs the shared core's noise_report.py (tools/core) for this game, then lists the game's stopgaps
Version:     0.2.0
Created:     21-11-2026
Modified:    29-11-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game.
Its usage is the core's. After its counts come the places tools/decompile.py gives the core what it does not work out
itself, each with its address and why, as leftovers of their own until the core does them: the calls through a
register whose targets come from tools/register_calls.py (game_profile.REGISTER_CALLS).
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]

import game_profile  # noqa: E402


def stopgaps():
    """The game's stopgaps, a line each"""
    lines = [f"calls through a register with the targets of tools/register_calls.py: {len(game_profile.REGISTER_CALLS)}"]
    for address, sources in sorted(game_profile.REGISTER_CALLS.items()):
        lines.append(f"  {address:06X}  " + ", ".join(" ".join(str(part) for part in source) for source in sources))
    return lines


if __name__ == "__main__":
    code = 0
    try:
        runpy.run_path(str(TOOLS / "core" / "noise_report.py"), run_name="__main__")
    except SystemExit as stop:
        code = stop.code
    print()
    print("the game's stopgaps (tools/decompile.py):")
    print("\n".join(stopgaps()))
    sys.exit(code)
