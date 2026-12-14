"""Remake rooms (port/include/port/labs.h, PORT_REMAKE_ROOMS) and Sticker Star (PORT_STICKER_STAR): rows that need
them, run as skipped while they are out of the build (testpass.py)."""
import os
import re


# Remake rooms (labs.h PORT_REMAKE_ROOMS, 1 in 0.7.0): the rooms are in the build, so every row runs. ROOMS_STASHED
# mirrors PORT_REMAKE_ROOMS 0: set it ($TTYD_REMAKE_ROOMS_STASHED=1 in the runner's environment, for a build made with
# -DPORT_REMAKE_ROOMS=0) and the rooms' rows are kept but run as skipped, said so in their result, while the stash's
# own row (group "stash") runs. $TTYD_REMAKE_ROOMS_DEV=1 (the game's developer switch, labs.h portLabStashed) puts the
# rooms back for a stashed build, so the rows run again.
ROOMS_STASHED = os.environ.get("TTYD_REMAKE_ROOMS_STASHED") == "1"
ROOMS_ON = not ROOMS_STASHED or os.environ.get("TTYD_REMAKE_ROOMS_DEV") == "1"
_ROOM_KEYS = ("remake_rooms", "TTYD_SET_remake_rooms", "TTYD_SET_remake_maps")
# (matched on a log_must line with its regex escapes taken out)
_ROOM_LOG = (r"\[remake3d\] ([a-z]{3}_\d\w*\.bfres|probes: )|\[remake look\] rooms (on|lighter|custom)|\[room light"
             # (a room's own lines: its backdrop, decals, hidden rests, see-through walls, doors and lifts that follow a
             # part, its light, the words on its signs)
             r"|\[remake3d\] (stage: [a-z]{3}\[|stage: \S+ as the remake|placement: [a-z]{3}_|restvis [a-z]{3}_|decal cover: |translucent [a-z]{3}_|door follow [a-z]{3}_"
             r"|lift [a-z]{3}_|light \S.*: state|\S+\.bfres\.zst: words in |record #h)"
             # (the credits on the remake's curtained stage)
             r"|\[credits\] (remake credits read|staff roll|frame \d+: picture)")


def needs_rooms(spec):
    """why the scenario `spec` needs Remake rooms on, or None: remake_rooms (or its $TTYD_SET_, or _remake_maps) set
    above 0, $TTYD_REMAKE_MAPS=1, a step setting remake_rooms, a row that drives the Remake rooms row itself (its name
    in the pause row, an input or a log line), one of the Lab's own group (lab_remake_maps), or the old keys' rooms
    alone (remake_maps_on 1 with remake_models_on 0). (The old keys' both on, or $TTYD_LABS naming remake_maps, are
    the whole look of before the split: those rows run, the characters drawn on the GameCube's rooms.)"""
    if not isinstance(spec, dict):
        return None
    if "stash" in (spec.get("groups") or []):
        # (group "stash": a row of the stash itself, the rooms asked for and kept off: only for a stashed build)
        return "the stashed rooms' own row, run only with PORT_REMAKE_ROOMS 0" if ROOMS_ON else None
    if ROOMS_ON:
        return None
    why = []
    if "lab_remake_maps" in (spec.get("groups") or []):
        why.append("group lab_remake_maps")
    own = spec.get("settings") or {}
    if str(own.get("remake_maps_on", "0")) == "1" and str(own.get("remake_models_on", "1")) == "0":
        why.append("remake_maps_on 1 alone")
    # (or a line it must log that only a remake room logs: its model read, its objects placed, its light, its fit)
    for line in spec.get("log_must") or []:
        if isinstance(line, str) and re.search(_ROOM_LOG, line.replace("\\", "")):
            why.append("logs a remake room's lines")
            break

    def num(v):
        try:
            return int(str(v).strip())
        except ValueError:
            return 0

    def walk(o, key=None):
        if isinstance(o, dict):
            for k, v in o.items():
                if k in _ROOM_KEYS and not isinstance(v, (dict, list)) and v is not None and num(v) > 0:
                    why.append("%s %s" % (k, v))
                elif k == "TTYD_REMAKE_MAPS" and str(v).startswith("1"):
                    why.append("TTYD_REMAKE_MAPS=1")
                elif k == "TTYD_REMAKE_LANGTEX":
                    why.append("TTYD_REMAKE_LANGTEX (the rooms' signs)")
                if k not in ("desc", "why", "note", "notes"):
                    walk(v, k)
        elif isinstance(o, list):
            for v in o:
                walk(v, key)
        elif isinstance(o, str):
            if re.search(r"\bremake_rooms[ =]+[1-4]\b", o):
                why.append("a step sets remake_rooms")
            elif "Remake rooms" in o:
                why.append("drives the Remake rooms row")

    walk(spec)
    return ", ".join(sorted(set(why))) or None


# Sticker Star (owner 2026-11-29: out of the next release; labs.h PORT_STICKER_STAR): the code stays, but every part
# of it is off for everyone (its link never read), so a row that needs it can't pass. Kept like the rooms' rows: run
# as skipped, said so in its result. SS_ON mirrors PORT_STICKER_STAR: set both to 1 to run them again (a row's own
# $TTYD_STICKER_STAR_DEV=1 brings it back for that row alone: the stash rows, group "stash").
SS_ON = True
_SS_LABS = ("ss_link", "ss_kersti", "ss_looks", "ss_things", "ss_bosses")
_SS_GROUPS = _SS_LABS + ("sticker_star", "ss_music", "ss_bosses_fights", "ss_things_battle", "ss_things_parity")
# (case kept: a row's "[\s\S]" with its escapes taken out reads "[sS]")
_SS_TEXT = (r"[Ss]ticker [Ss]tar|\b[Kk]ersti\b|\{ss(disc|game)\}|\[(ss|ssb|ssth|kersti)\]"
            r"|\bss_(link|kersti|looks|things|bosses)\b")


def needs_ss(spec):
    """why the scenario `spec` needs Sticker Star, or None: a row of its own (ss_, ssb_, ssth_), one of its groups,
    $TTYD_SS_SOURCE, $TTYD_LABS naming one of its Labs, one of their keys (or lab_<id>) set on, the Other soundtracks'
    Sticker Star choice (more_music 3), or a line it must log that only Sticker Star logs."""
    if SS_ON or not isinstance(spec, dict) or "stash" in (spec.get("groups") or []):
        return None
    why = []
    name = str(spec.get("name") or "")
    if re.match(r"(ss|ssb|ssth)_", name):
        why.append("a Sticker Star row")
    groups = [g for g in (spec.get("groups") or []) if g in _SS_GROUPS]
    if groups:
        why.append("group " + groups[0])
    env = spec.get("env") or {}
    if env.get("TTYD_SS_SOURCE"):
        why.append("TTYD_SS_SOURCE")
    labs = str(env.get("TTYD_LABS", ""))
    if any(re.search(r"(^|,)%s(,|$)" % l, labs) for l in _SS_LABS):
        why.append("TTYD_LABS names it")
    own = spec.get("settings") or {}
    for k in _SS_LABS:
        for key in (k, "lab_" + k):
            if str(own.get(key, env.get("TTYD_SET_" + key, "0"))).strip() not in ("0", ""):
                why.append("%s on" % key)
    if str(own.get("more_music", "0")).strip() == "3":
        why.append("more_music 3 (Sticker Star's)")
    for line in spec.get("log_must") or []:
        if isinstance(line, str) and re.search(_SS_TEXT, line.replace("\\", "")):
            why.append("logs a Sticker Star line")
            break
    return ", ".join(sorted(set(why))) or None
