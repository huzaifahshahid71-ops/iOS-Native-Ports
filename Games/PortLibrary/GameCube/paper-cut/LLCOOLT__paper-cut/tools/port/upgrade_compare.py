#!/usr/bin/env python3
"""The upgrade test's verdict (tests/port/testpass/upgrade_check.json, from tools/port/gen_upgrade_rows.py): a
0.5.1 player's folder after this release ran on it, and after 0.5.1 ran on it again.

  upgrade_compare.py DEST RUN_DIR VERSION [TREE]

TREE: the checkout whose build ran (testpass's {tree}): a gate UNLOCKED names is looked up in its source.

RUN_DIR is the test pass run (local-docs/testpass/<run>); its rows (each <row>/<version>/):
  upgrade_051_make_5   the folder as 0.5.1 left it (user/), its log
  upgrade_051_make_2..5 each "[input] where:" line as 0.5.1 saved files 1-4
  upgrade_060_files    this release's start: settings_dump.txt (the settings as read), user/ after it, its where
  upgrade_060_slot2..4 this release's loads of files 2-4: where
  upgrade_051_back     0.5.1 again: settings_dump.txt, user/, its where

Checked (each problem a "FAIL ..." line, notes "NOTE ..."; the last line "RESULT ok" or "RESULT FAIL"):
  files     every file of 0.5.1's folder is still there after this release and after going back (but the
            run's own leftovers, NOT_KEPT); a text file of lines keeps every line (KEEP_LINES: the mod list and
            its order, the mods' options, online's name and server); a JSON file every key with its value
  settings  every setting in 0.5.1's settings.txt has the same value in this release (settings_dump.txt) but
            those migrated or cut on purpose (MIGRATED, CUT: these must still be in this release's settings.txt,
            so going back finds them), and the same value again in 0.5.1 after going back
  files 1-4 this release finds each where 0.5.1 saved it: map, story, coins, HP, partner
"""
import json
import os
import re
import sys

# kept as they were, line for line (order too): a text file whose every line is a fact the player chose
KEEP_LINES = ["mods/mods.txt", "mods/options.txt", "online.txt"]
# JSON files kept key for key (a key this release adds is fine)
KEEP_JSON = ["archipelago.json", "randomizer.json"]
# a run's own leftovers, not the player's: logs, caches, crash marks, the resume snapshot
NOT_KEPT = re.compile(r"(^|/)(cache|shots|texture_dumps|crashsafe_[^/]*|last_crash\.txt|crash_report\.txt|"
                      r"resume_[^/]*|start\.gci|file\d\.gci|mods_starting\.txt|[^/]*\.saved\.txt|upgrade_compare\.txt|settings_since_save\.txt|[^/]*\.log)(/|$)")
# settings whose value changes on purpose: key -> (the value expected in this release, why)
MIGRATED = {
    # a language pack's language when the pack's language became built in (0.6.0: Russian): the built-in one
    "menu_language": ("8", "the pseudo_ru pack's language is built in from 0.6.0 (Русский, menu_language 8)"),
    "menu_language_pack": (None, "the pack's code key; any value once the language is built in"),
}
# settings this release adds for a 0.5.1 setting it now puts behind a switch: (0.5.1 key, its value) -> (new key,
# the value it must have)
# the gate's source file and text: while TREE's source still has it, the new key must be set; once the gate is
# gone the setting counts on its own
UNLOCKED = {("online_direct", "1"): ("lab_direct_default", "1",
                                     "0.5.1's Direct connection only counts with the Experimental switch on (0.6.0)",
                                     "port/src/common/online_ice_pc.c", 'portLabOn("direct_default")')}
# settings cut in this release: not read any more, but kept in settings.txt for a player who goes back
CUT = {"fun_paper_thin": "Paper-thin cut in 0.6.0", "fun_luigi_voice": "Luigi's voice for Mario cut in 0.6.0"}
# settings a run sets for itself (the test pass's house settings, the window) or that move as the game plays
IGNORED = {"skip_intro", "fullscreen", "discord_status", "settings_hint_shown", "update_check", "paper_notes",
           "wide_hud_050", "window_x", "window_y", "window_w", "window_h", "window_max", "whats_new_seen",
           "preset_picker_seen", "preset_migrated"}
WHERE = re.compile(r"^\[input\] where: map '(?P<map>\w*)', Mario at \S+ \S+ \S+, story (?P<story>-?\d+), sequence \d+, "
                   r"control \d+, coins (?P<coins>-?\d+), HP (?P<hp>-?\d+), partner (?P<partner>-?\d+)")


def read_text(path):
    with open(path, encoding="utf-8", errors="replace") as f:
        return f.read()


def kv_file(path):
    out = {}
    for line in read_text(path).splitlines():
        if "=" in line and not line.startswith("#"):
            k, v = line.split("=", 1)
            out[k.strip()] = v.strip()
    return out


def dump_values(path):
    """settings_dump.txt (settings_extra.c's $TTYD_SETTINGS_DUMP): key -> value"""
    out = {}
    for line in read_text(path).splitlines():
        f = line.split("\t")
        if len(f) >= 3 and f[0] in ("extra", "field"):
            out[f[1]] = f[2]
    return out


def files_of(root):
    out = set()
    for d, _, names in os.walk(root):
        for n in names:
            rel = os.path.relpath(os.path.join(d, n), root).replace(os.sep, "/")
            if not NOT_KEPT.search(rel):
                out.add(rel)
    return out


def wheres(log):
    if not os.path.isfile(log):
        return []
    return [m.groupdict() for m in map(WHERE.match, read_text(log).splitlines()) if m]


def json_flat(v, prefix=""):
    if isinstance(v, dict):
        out = {}
        for k, x in v.items():
            out.update(json_flat(x, f"{prefix}{k}."))
        return out
    return {prefix.rstrip("."): v}


def main():
    dest, run, version = sys.argv[1], sys.argv[2], sys.argv[3]
    tree = sys.argv[4] if len(sys.argv) > 4 else None
    lines, fails = [], []

    def row(name):
        return os.path.join(run, name, version)

    def fail(text):
        fails.append(text)
        lines.append("FAIL " + text)

    def note(text):
        lines.append("NOTE " + text)

    old_user = os.path.join(row("upgrade_051_make_5"), "user")
    stages = [("0.6.0", "upgrade_060_files"), ("0.6.0 (after files 2-4 loaded)", "upgrade_060_slot4"),
              ("0.5.1 again", "upgrade_051_back")]
    if not os.path.isdir(old_user):
        fail(f"no 0.5.1 folder {old_user} (upgrade_051_make_5 ran?)")
    old_files = files_of(old_user) if os.path.isdir(old_user) else set()
    lines.append(f"0.5.1's folder: {len(old_files)} files")
    for rel in sorted(old_files):
        lines.append(f"  {rel}")

    # --- files: still there, and the player's choices in them kept ---
    for label, name in stages:
        user = os.path.join(row(name), "user")
        if not os.path.isdir(user):
            fail(f"{label}: no folder {user} ({name} ran?)")
            continue
        new_files = files_of(user)
        for rel in sorted(old_files - new_files):
            fail(f"{label}: {rel} is gone")
        for rel in sorted(new_files - old_files):
            note(f"{label}: new file {rel}")
        for rel in KEEP_LINES:
            a, b = os.path.join(old_user, rel), os.path.join(user, rel)
            if os.path.isfile(a) and os.path.isfile(b):
                want = [l for l in read_text(a).splitlines() if l and not l.startswith("#")]
                got = [l for l in read_text(b).splitlines() if l and not l.startswith("#")]
                missing = [l for l in want if l not in got]
                if missing:
                    fail(f"{label}: {rel} lost {missing}")
                elif [l for l in got if l in want] != want:
                    fail(f"{label}: {rel} changed its order: {got}")
        for rel in KEEP_JSON:
            a, b = os.path.join(old_user, rel), os.path.join(user, rel)
            if os.path.isfile(a) and os.path.isfile(b):
                try:
                    want, got = json_flat(json.loads(read_text(a))), json_flat(json.loads(read_text(b)))
                except ValueError as e:
                    fail(f"{label}: {rel} doesn't parse: {e}")
                    continue
                for k, v in want.items():
                    if k not in got:
                        fail(f"{label}: {rel} lost {k}")
                    elif got[k] != v:
                        fail(f"{label}: {rel} {k} {v!r} -> {got[k]!r}")

    # --- settings by value ---
    old_set = kv_file(os.path.join(old_user, "settings.txt")) if os.path.isfile(os.path.join(old_user, "settings.txt")) else {}
    lines.append(f"0.5.1's settings.txt: {len(old_set)} settings")
    for label, name, migrated in [("0.6.0", "upgrade_060_files", True), ("0.5.1 again", "upgrade_051_back", False)]:
        dump = os.path.join(row(name), "settings_dump.txt")
        if not os.path.isfile(dump):
            fail(f"{label}: no settings_dump.txt in {name}")
            continue
        now = dump_values(dump)
        kept = 0
        for k, v in sorted(old_set.items()):
            if k in IGNORED:
                continue
            if migrated and k in CUT:
                saved = kv_file(os.path.join(row(name), "user", "settings.txt"))
                if saved.get(k) != v:
                    fail(f"{label}: cut setting {k}={v} not kept in settings.txt for going back ({CUT[k]})")
                else:
                    note(f"{label}: {k}={v} kept in the file, not used ({CUT[k]})")
                continue
            if migrated and k in MIGRATED:
                want, why = MIGRATED[k]
                if want is not None and now.get(k) != want:
                    fail(f"{label}: {k}={v} in 0.5.1, {now.get(k)} now, {want} expected: {why}")
                else:
                    note(f"{label}: {k} {v} -> {now.get(k)} ({why})")
                continue
            if k not in now:
                # (a fixed field written as text, framerate: not in the dump; the file this release wrote has it)
                saved = kv_file(os.path.join(row(name), "user", "settings.txt"))
                if saved.get(k) != v:
                    fail(f"{label}: {k}={v} not read at all, {saved.get(k)} in the file now")
                else:
                    kept += 1
            elif now[k] != v:
                fail(f"{label}: {k}={v} in 0.5.1's file, {now[k]} now")
            else:
                kept += 1
        for (k, v), (k2, v2, why, src, gate) in UNLOCKED.items():
            if migrated and old_set.get(k) == v:
                path = os.path.join(tree, src) if tree else None
                if path and os.path.isfile(path) and gate not in read_text(path):
                    note(f"{label}: {k}={v} counts on its own ({gate} gone from {src})")
                elif now.get(k2) != v2:
                    fail(f"{label}: {k}={v} in 0.5.1, but {k2}={now.get(k2)} now ({why})")
                else:
                    note(f"{label}: {k}={v} -> {k2}={v2} ({why})")
        lines.append(f"{label}: {kept} settings kept by value")

    # --- files 1-4 where 0.5.1 left them ---
    pairs = [(1, "upgrade_051_make_2", "upgrade_060_files"), (2, "upgrade_051_make_3", "upgrade_060_slot2"),
             (3, "upgrade_051_make_4", "upgrade_060_slot3"), (4, "upgrade_051_make_5", "upgrade_060_slot4"),
             (1, "upgrade_051_make_2", "upgrade_051_back")]
    for slot, made, loaded in pairs:
        a, b = wheres(os.path.join(row(made), "log.txt")), wheres(os.path.join(row(loaded), "log.txt"))
        if not a or not b:
            fail(f"file {slot}: no where line in {made if not a else loaded}")
            continue
        a, b = a[-1], b[0]
        diff = [f"{k} {a[k]} -> {b[k]}" for k in ("map", "story", "coins", "hp", "partner") if a[k] != b[k]]
        if diff:
            fail(f"file {slot} ({loaded}): not as 0.5.1 saved it: {', '.join(diff)}")
        else:
            lines.append(f"file {slot} ({loaded}): {b['map']}, story {b['story']}, coins {b['coins']}, HP {b['hp']}, "
                         f"partner {b['partner']}: as 0.5.1 saved it")

    lines.append("RESULT " + ("ok" if not fails else "FAIL"))
    with open(dest, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    print("\n".join(l for l in lines if not l.startswith("  ")))


if __name__ == "__main__":
    main()
