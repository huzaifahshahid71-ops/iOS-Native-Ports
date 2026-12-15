#!/usr/bin/env python3
"""The 0.5.1 -> 0.6.0 settings audit (tests/port/testpass/upg060_audit.json), no game involved:

  upg060_audit.py DEST

Checked (each problem a "FAIL ..." line; the last line "RESULT ok" or "RESULT FAIL"):
  keys     every setting 0.5.1 declares (tests/port/upgrade/0.5.1/keys.txt: read from the v0.5.1 tag's sources,
           portSettingsDeclare / AddToggle / AddChoice / AddSlider, the Remake rules table and the fixed fields) is
           still named in this release's sources, so a settings.txt line of a 0.5.1 player is read; the ones that
           aren't are DROPPED below, each on purpose. A key that drops out later fails here.
  fixture  the planted 0.5.1 settings.txt (tests/port/upgrade/0.5.1/upg060/settings.txt) names only settings 0.5.1
           has (or its marks), so the file stays what 0.5.1 could have written.
  news     the launcher's What's new card is due for it: launcher_news_seen 501 (0.5.1 saw its card) is below the
           newest release notes' version (launcher_onboard.cpp's versionNumber: 0.6.0 is 600), and the card marks
           itself seen only when closed (launcherNewsDue), so it is due once.
"""
import os
import re
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
UP = os.path.join(REPO, "tests", "port", "upgrade", "0.5.1")
# 0.5.1 settings 0.6.0 neither reads nor migrates, each by a decision: key -> why
DROPPED = {
    "fun_paper_thin": "Paper-thin cut in 0.6.0",
    "fun_luigi_voice": "Luigi's voice for Mario cut in 0.6.0",
    "remake_teeter": "Ledge teetering removed in 0.6.0 (4a37fd644)",
    "pm64_partners_look": "no row since 0.5.1 itself (a6cd775c0 then a008e20ce: saved choices read as the sprites)",
}
# lines of a 0.5.1 settings.txt that are marks and the window's, not settings of the pages
MARKS = {"wide_hud_050", "settings_hint_shown", "preset_picker_seen", "preset_migrated", "launcher_news_seen",
         "whats_new_seen"}


# key families 0.5.1 builds from a table (the bindings, the look's colours), not named whole in its sources
FAMILIES = ("bind_", "key2_", "pad2_", "cosmetic_")


def lines(path):
    with open(path, encoding="utf-8") as f:
        return [l.strip() for l in f if l.strip() and not l.startswith("#")]


def literals():
    out = subprocess.run(["git", "grep", "-h", "-I", "-o", "-E", '"[a-z][a-z0-9_]*"', "--", "port", "src"], cwd=REPO,
                         capture_output=True, text=True, encoding="utf-8", errors="replace").stdout
    return {l.strip().strip('"') for l in out.splitlines()}


def main():
    dest = sys.argv[1]
    out, fails = [], []

    def fail(t):
        fails.append(t)
        out.append("FAIL " + t)

    old = lines(os.path.join(UP, "keys.txt"))
    seen = literals()
    out.append(f"0.5.1 declares {len(old)} settings; this release's sources name {len(seen)} identifiers")
    for k in old:
        if k in seen:
            continue
        if k in DROPPED:
            out.append(f"NOTE {k}: dropped on purpose ({DROPPED[k]})")
        else:
            fail(f"{k}: a 0.5.1 setting this release neither reads nor migrates (add it to DROPPED with why, or read it)")
    for k in DROPPED:
        if k in seen:
            out.append(f"NOTE {k}: named again in this release's sources: DROPPED is out of date")

    fixture = dict(l.split("=", 1) for l in lines(os.path.join(UP, "upg060", "settings.txt")) if "=" in l)
    out.append(f"fixture: {len(fixture)} settings")
    for k in fixture:
        if k not in old and k not in MARKS and not k.startswith(FAMILIES):
            fail(f"fixture names {k}, which 0.5.1 doesn't have")
    nondefault = [k for k in fixture if k not in MARKS]
    out.append(f"fixture: {len(nondefault)} settings and {len(fixture) - len(nondefault)} marks")

    notes = [f for f in os.listdir(os.path.join(REPO, "docs", "release_notes")) if re.fullmatch(r"\d+\.\d+\.\d+\.md", f)]
    newest = max(tuple(map(int, f[:-3].split("."))) for f in notes)
    number = newest[0] * 10000 + newest[1] * 100 + newest[2]
    seen_news = int(fixture.get("launcher_news_seen", "0"))
    out.append(f"news: newest release notes {'.'.join(map(str, newest))} = {number} (versionNumber), seen {seen_news}")
    due = seen_news < (newest[0] * 10000 + newest[1] * 100 + newest[2])
    if not due:
        fail("the What's new card is not due: launcher_news_seen is not below this release's version")
    out.append("RESULT FAIL" if fails else "RESULT ok")
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    with open(dest, "w", newline="\n", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")
    print("\n".join(out))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
