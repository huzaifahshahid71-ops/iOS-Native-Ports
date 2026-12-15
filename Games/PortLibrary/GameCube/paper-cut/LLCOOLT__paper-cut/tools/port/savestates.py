#!/usr/bin/env python3
"""The savestate catalog: tests start exactly where they need to (a room, a story state, Mario still, no battle,
the controls free) from a stored save instead of a scripted walk from a map warp.

Recipes are committed (tests/port/savestates/catalog.json: how to reach each state; no game data). The states
themselves are made by the game and kept OUTSIDE the repo ($PAPERCUT_STATES_DIR, else <checkout's parent>/
papercut-states), never committed:
  <store>/<version>/<id>.gci     the save (a .gci the save warp, $TTYD_LOAD_SAVE, loads: file 1 of a card)
  <store>/<version>/<id>.json    where it stands: map, Mario's place, story, partner, the recipe's hash, the build
                                 and run that made it, the foes beaten while settling
  <store>/validity.jsonl         one line per state x build checked (gen, validate, or any testpass `start` run):
                                 {"exe": <build key>, "version", "id", "ok", "why", "run", "when"}
  <store>/gen/scenarios/*.json   the generator's rows (testpass scenarios; $TESTPASS_EXTRA_SCENARIOS)

A scenario starts from one with "start": "<id>" (or a first input line "start <id>"): testpass.py puts the state's
save in $TTYD_LOAD_SAVE, drops the map warp's switches (TTYD_MAP, TTYD_STORY, ...), and before the scenario's own
script waits for the room, the controls and Mario at rest, then logs `where`; the arrival is checked against the
state's record (map, place within ARRIVE_TOL, control) and written to validity.jsonl for that build. A state that
did not arrive is a "catalog" failure (harness, not the game), with a "regenerate" hint.

  savestates.py derive [--scenarios GLOB ...] [--rows-file F] [--add]   recipes from the scenarios' map warps (map
                                                          x story x party x flags x pouch; rows with start_blockers
                                                          left out): prints the new ids; --add writes
  savestates.py migrate [GLOB ...] [--rows-file F] [--out DIR]   rows onto the states made for them ("start")
  savestates.py sweep [--rooms a,b] [--main-story] [--add] recipes for the remake sweep's room states (rooms.json x
                                                          story thresholds, ids <room>.s<story>, as remake_gates keys)
  savestates.py chain [--add]                             recipes for the main-story chain (full-run checkpoints)
  savestates.py gen --run NAME [--ids GLOB ...] [--versions us] [--tree DIR] [--jobs N] [--missing]
                                                          make the states (testpass rows on the headless build),
                                                          then harvest
  savestates.py harvest RUN [--versions us]               a gen run's saves into the store (checked: control, no
                                                          battle at the save, map as the recipe)
  savestates.py validate --run NAME [--ids GLOB ...] [--tree DIR]   load each stored state on this build, check it
  savestates.py list [--ids GLOB ...] [--tree DIR]        each recipe: stored per version, valid on this build
  savestates.py path ID [--version us]                    the stored save's path
"""
import argparse
import datetime
import fnmatch
import glob
import hashlib
import json
import os
import re
import subprocess
import sys
import threading

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
CATALOG = os.path.join(REPO, "tests", "port", "savestates", "catalog.json")
SCENARIOS = os.path.join(REPO, "tests", "port", "testpass")
VERSIONS = {"jp": "G8MJ01", "us": "G8ME01", "eu": "G8MP01"}
# the switches the map warp's set-up reads (trace_pc.c's state 1): the world a state stands for
WORLD_KEYS = ("TTYD_MAP", "TTYD_STORY_ROW", "TTYD_STORY", "TTYD_PARTY", "TTYD_PARTY_RANK", "TTYD_GSWF", "TTYD_GSW",
              "TTYD_FOLLOWER", "TTYD_ITEMS", "TTYD_BADGES", "TTYD_SP", "TTYD_MARIO_HP", "TTYD_MARIO_SHIP",
              "TTYD_MAP_ARRIVE")
ARRIVE_TOL = 40.0  # units: Mario's arrival this far from the recorded place (x, z) still counts
# test hooks that put Mario somewhere of their own as the room comes up (levels.cpp: the plaza's front, -170 0 160;
# map_editor.cpp: its test spot): with one, the arrival's place is theirs, so only the map, control and "no battle
# first" are checked
PLACE_HOOKS = re.compile(r"^TTYD_(LEVEL_TEST|MAPEDIT_TEST)")
SPOT_TOL = 200.0  # units: a recipe with a "spot" (x, z) is stored only when Mario settled this near it (the
# Pixl gate spots are often behind the gate: the walk stops at it; the trials keep the closest)
# test hooks that count from the map warp (portWarpSettled: "done, or none asked", so with no warp they would fire
# at the title), or that the warp's set-up applies or logs (trace_pc.c state 1), or that only apply when no file was
# loaded (stats_pc.c testFile: $TTYD_STATS_SEED's played numbers; after a save's load the Wrapped card read the
# loaded file's empty record, 0:02 and "none yet", ti4_migsample2): a row with one keeps its warp
WARP_HOOKS = re.compile(r"^TTYD_(MODERUN_|VERSUS_TEST|BINDINGS_|PADBIND_TEST|REBIND_TEST|MODE_TEST|MODE_SWITCH_TEST|"
                        r"PLAY_TEST|EVENT$|CHAPTER_KIT|AP_|OPEN_|LEGEND_LOG|TOWER_TEST|STATS_SEED|AREA_RECORD)")
# test hooks that take Mario to another room the moment a game runs (pm64_haven_aurora.c: $TTYD_PM64_HAVEN_TEST,
# gor_01 -> tik_hv on the first SEQ_GAME frame): the start's "until map ready=<its map>" never sees its room
# ready (must64t_5beec7682_p03 pm64int_haven x3); a row with one keeps its warp. $TTYD_SPECIAL_SWEEP
# (special_places_pc.c) sends Mario to its first place once the field is free: the start's "where" saw that place
# (special_v2_sweep_train/bowser/peach "arrived on dou_10/aaa_00/aji_16", _scenes stuck in muj_20, fin060)
LEAVE_HOOKS = re.compile(r"^TTYD_(PM64_HAVEN_TEST|SPECIAL_SWEEP)$")
# test hooks that act at a frame counted from boot (vi_aurora.c F1 at a retrace, photo_mode.cpp, the Lua dev swap,
# the OBS overlay test): their frames were tuned to the warp's timeline, and a save's load reaches the room at
# another frame; also scripted presses "KEYS@<frame>" ($TTYD_P<n>_PRESS: input_pc.c's press clock starts at once
# with no warp, not on arrival; @ac/@acstart/@zone cues are fine)
BOOT_FRAME_HOOKS = re.compile(r"^TTYD_(TEST_F1_AT|PHOTO_TEST|LUA_DEV_SWAP|OBS_TEST)$")
PRESS_AT_FRAME = re.compile(r"@\+?\d")
# test hooks that start their feature as the game comes up (a wheel, a level, the map editor, a tour, a PM64
# room, the curtain call, a tower's auto start, a restart's set point): with one, Mario may never stand still and
# the controls may never come back, so the start does not settle (start_lines' "until still" and second "until
# control" hung ~100 rows, acd10b/acd10c); only the room's arrival is waited for and the map checked. A row can
# also ask for it: "start_settle": false (or keep the settle with "start_settle": true)
NOSETTLE_HOOKS = re.compile(r"^TTYD_(WHEEL_TEST|LEVEL_TEST|MAPEDIT_TEST|ROGUE_TEST|PM64_NPC_TEST|PM64_HAVEN_TEST|"
                            r"TROUBLE_TEST|CURTAIN_TEST|TOWER_AUTO_START|RESTART_SET|RESTART_WAIT)$")


def start_settles(s):
    """a catalog start waits for the controls and Mario still (True), or only for the room (False: no settle)"""
    if s.get("start_settle") is not None:
        return bool(s["start_settle"])
    env = s.get("env", {})
    return not any(NOSETTLE_HOOKS.match(k) and env[k] not in (None, "", "0") for k in env)
# a start has no warp: what the warp's run turned off for its captures stays off ($TTYD_MAP tells tips_aurora.c and
# settings_hint_aurora.c it is a test; a save load is what a player's Continue does, so they would come up)
START_ENV = {"TTYD_TIPS": "0", "TTYD_SETTINGS_HINT": "0"}
GEN_PREFIX = "ssgen__"
_lock = threading.Lock()


def store_root():
    env = os.environ.get("PAPERCUT_STATES_DIR")
    return os.path.abspath(env) if env else os.path.join(os.path.dirname(REPO), "papercut-states")


def now():
    return datetime.datetime.now().strftime("%Y-%m-%d %H:%M")


def load_catalog():
    try:
        return json.load(open(CATALOG, encoding="utf-8"))
    except OSError:
        return {"states": {}}


def save_catalog(cat):
    os.makedirs(os.path.dirname(CATALOG), exist_ok=True)
    cat["states"] = dict(sorted(cat["states"].items()))
    with open(CATALOG, "w", encoding="utf-8", newline="\n") as f:
        json.dump(cat, f, indent=1, ensure_ascii=False)
        f.write("\n")


def recipe_hash(e):
    keep = {k: e.get(k) for k in ("env", "prep", "checkpoint", "foes", "map")}
    return hashlib.sha1(json.dumps(keep, sort_keys=True).encode()).hexdigest()[:12]


def state_paths(sid, version):
    d = os.path.join(store_root(), version)
    return os.path.join(d, sid + ".gci"), os.path.join(d, sid + ".json")


# ----------------------------------------------------------------------------------------- build identity ---
_exe_keys = {}


def exe_key(exe):
    """a build's identity: its program's size and a hash of its first and last MiB (the build stamp and the code;
    the whole 24 MB hashed per row was slow), cached per path and mtime"""
    try:
        st = os.stat(exe)
    except OSError:
        return "none"
    k = (exe, st.st_size, st.st_mtime)
    if k not in _exe_keys:
        h = hashlib.sha1(str(st.st_size).encode())
        with open(exe, "rb") as f:
            h.update(f.read(1 << 20))
            f.seek(max(0, st.st_size - (1 << 20)))
            h.update(f.read())
        _exe_keys[k] = h.hexdigest()[:16]
    return _exe_keys[k]


def record_validity(exe, version, sid, ok, why, run):
    line = json.dumps({"exe": exe, "version": version, "id": sid, "ok": bool(ok), "why": why, "run": run,
                       "when": now()})
    with _lock:
        os.makedirs(store_root(), exist_ok=True)
        with open(os.path.join(store_root(), "validity.jsonl"), "a", encoding="utf-8", newline="\n") as f:
            f.write(line + "\n")


def validity(exe=None):
    """{(exe, version, id): (ok, why)} from the newest line of each"""
    out = {}
    try:
        for line in open(os.path.join(store_root(), "validity.jsonl"), encoding="utf-8"):
            try:
                v = json.loads(line)
            except ValueError:
                continue
            if exe is None or v["exe"] == exe:
                out[(v["exe"], v["version"], v["id"])] = (v["ok"], v.get("why", ""))
    except OSError:
        pass
    return out


# ------------------------------------------------------------------------------------ testpass's `start` ---
WHERE_RX = re.compile(r"^\[input\] where: map '([^']*)', Mario at (-?\d+) (-?\d+) (-?\d+), story (-?\d+), "
                      r"sequence (-?\d+), control (\d)", re.M)
START_MARK = "# --- catalog start: arrived ---"


def start_lines(meta, settle=True):
    if not settle:  # (start_settles: a boot-started feature holds Mario or the controls; the room, then a wait)
        return [f"until map ready={meta['map']} 4000", "wait 60", "where", START_MARK]
    # (a state on the boat, $TTYD_MARIO_SHIP: the boat bobs, Mario is never "still"; the controls and a wait instead)
    rest = ["until still 600"] if meta.get("still", True) else ["wait 60"]
    # (a foe of the room's beside the place starts its battle a few frames after the controls come: the second
    # wait for the controls outlasts it, played by the row's auto battler; check_arrival says when there was one)
    return [f"until map ready={meta['map']} 4000", "until control 1800", "wait 30", "until control 6000"] + rest + \
        ["where", START_MARK]


def apply_start(s, version, exe, run):
    """testpass: scenario s with its "start" made into a load of the stored state; (s', None) or (None, why)"""
    sid = s["start"]
    cat = load_catalog()["states"]
    gci, mj = state_paths(sid, version)
    if sid not in cat:
        return None, f"catalog: no recipe {sid!r} (tests/port/savestates/catalog.json)"
    if not os.path.isfile(gci) or not os.path.isfile(mj):
        return None, f"catalog: state {sid} not made for {version} (savestates.py gen --ids {sid} --versions {version})"
    meta = json.load(open(mj, encoding="utf-8"))
    if meta.get("recipe") != recipe_hash(cat[sid]):
        return None, f"catalog: {sid}'s recipe changed since its state was made (savestates.py gen --ids {sid})"
    key = exe_key(exe)
    v = validity(key).get((key, version, sid))
    # (validate's own rows load it again whatever the last line says: that is how a state comes back)
    if v is not None and not v[0] and "savestate_validate" not in s.get("groups", []) and \
            not str(v[1]).startswith("row "):
        return None, f"catalog: {sid} ({version}) did not arrive on this build before: {v[1]} (regenerate it)"
    s = dict(s)
    env = {k: v for k, v in s.get("env", {}).items() if k not in WORLD_KEYS}
    env["TTYD_LOAD_SAVE"] = gci
    for k in WORLD_KEYS:  # (a house or scenario default left from the warp start: none of it)
        env.setdefault(k, None)
    for k, v in START_ENV.items():
        env.setdefault(k, v)
    # $TTYD_ACHIEVEMENT_FILE=N counts a map-booted game as file N (achievements_pc.c: only when no file was
    # loaded); a loaded save counts as the slot it loads into (warp_pc.c: file 4 unless $TTYD_LOAD_SAVE_SLOT), so
    # the state loads as file N: the same record file as the warp's
    af = str(env.get("TTYD_ACHIEVEMENT_FILE") or "")
    if af in ("1", "2", "3", "4") and env.get("TTYD_LOAD_SAVE_SLOT") in (None, ""):
        env["TTYD_LOAD_SAVE_SLOT"] = str(int(af) - 1)
    s["env"] = env
    script = s.get("input")
    if script is None:
        lines = []
    elif isinstance(script, list):
        lines = list(script)
    else:
        lines = open(os.path.join(REPO, script), encoding="utf-8").read().splitlines()
    s["start_settled"] = start_settles(s)
    s["input"] = start_lines(meta, s["start_settled"]) + lines
    s["start_meta"] = meta
    s["start_exe"] = key
    return s, None


def check_arrival(s, version, text, run):
    """after the run: the state's arrival as recorded; [] or the failures (and the validity line written)"""
    meta = s["start_meta"]
    m = WHERE_RX.search(text)
    why = ""
    if m is None:
        why = "never arrived (no room ready with the controls free and Mario still)"
    else:
        mp, x, y, z, story, seq, ctl = m.groups()
        dx, dz = float(x) - meta["pos"][0], float(z) - meta["pos"][2]
        if mp != meta["map"]:
            why = f"arrived on {mp}, the state is on {meta['map']}"
        elif not s.get("start_settled", True):
            pass  # (no settle: the feature holds Mario and the controls; the room's arrival is all there is)
        elif ctl != "1":
            why = "no control on arrival"
        elif (dx * dx + dz * dz) ** 0.5 > ARRIVE_TOL and not any(PLACE_HOOKS.match(k) for k in s.get("env", {})):
            why = (f"Mario at {x} {y} {z}, the state's place {' '.join('%.0f' % c for c in meta['pos'])} "
                   f"({(dx * dx + dz * dz) ** 0.5:.0f} units off)")
        else:
            before = text[:m.start()]
            # (a room's foes come back with a load: the defeated list is the room's, not the save's (tik_04's
            # Pixl gate states: a foe beside the spot starts a battle within frames). A row that plays battles
            # with the auto battler takes that first battle as part of its start)
            auto = str(s.get("env", {}).get("TTYD_AUTO_BATTLE") or "") not in ("", "0")
            if re.search(r"^\[battle\]|battle \(story", before, re.M) and not auto:
                why = "a battle before the arrival (a foe of the room's beside the state's place: give the row " \
                      "TTYD_AUTO_BATTLE=1 + TTYD_GOD=1, or move the state)"
    # (only the catalog's own rows (validate, gen) judge a state for this build: an ordinary row's failed arrival
    # is recorded as that row's ("row NAME: ..."), and apply_start does not refuse the state over it; one row whose
    # hook took Mario elsewhere (TTYD_TROPHY_TEST: tik_t0) had marked gor_01.s405 failed for every row after it,
    # ti5_rf3a)
    own = "savestate_validate" in s.get("groups", []) or "savestate_gen" in s.get("groups", [])
    if not s.get("start_settled", True):  # (a no-settle row's arrival says nothing about the state for the build)
        return [f"catalog: {s['start']} ({version}) {why} (no-settle start)"] if why else []
    record_validity(s["start_exe"], version, s["start"], not why,
                    why if own or not why else f"row {s.get('name', '?')}: {why}", run)
    return [f"catalog: {s['start']} ({version}) {why} (savestates.py validate / gen --ids {s['start']})"] if why else []


# --------------------------------------------------------------------------------------------- recipes ---
def story_key(env):
    if env.get("TTYD_STORY_ROW") not in (None, ""):
        return f"row{env['TTYD_STORY_ROW']}"
    return f"s{env.get('TTYD_STORY', 0)}"


def recipe_id(env):
    parts = [re.sub(r"[:,]", "@", str(env["TTYD_MAP"])), story_key(env)]
    if str(env.get("TTYD_PARTY", "1")) not in ("1", ""):
        parts.append("p" + str(env["TTYD_PARTY"]).replace(",", "-"))
    rest = {k: env[k] for k in WORLD_KEYS if k not in ("TTYD_MAP", "TTYD_STORY", "TTYD_STORY_ROW", "TTYD_PARTY")
            and env.get(k) not in (None, "")}
    if rest:
        parts.append("x" + hashlib.sha1(json.dumps(rest, sort_keys=True).encode()).hexdigest()[:6])
    return ".".join(parts)


def scenario_files(globs):
    out = []
    names = {g for g in globs if not re.search(r"[*?\[]", g)}  # (plain names: a wave list's 1000 rows)
    pats = [g for g in globs if g not in names]
    for p in sorted(glob.glob(os.path.join(SCENARIOS, "*.json"))):
        n = os.path.splitext(os.path.basename(p))[0]
        if not globs or n in names or any(fnmatch.fnmatch(n, g) for g in pats):
            out.append(p)
    return out


def derive(globs):
    """{id: recipe} for every scenario's map warp start (its world switches)"""
    found = {}
    for p in scenario_files(globs):
        try:
            s = json.load(open(p, encoding="utf-8"))
        except (OSError, ValueError):
            continue
        env = s.get("env", {})
        if not env.get("TTYD_MAP") or "online" in s or s.get("start") or start_blockers(s):
            continue
        world = {k: str(env[k]) for k in WORLD_KEYS if env.get(k) not in (None, "")}
        sid = recipe_id(world)
        e = found.setdefault(sid, {"map": re.split(r"[:,]", str(env["TTYD_MAP"]))[0], "env": world, "foes": "beat",
                                   "source": "derive", "used_by": []})
        e["used_by"].append(os.path.splitext(os.path.basename(p))[0])
    for e in found.values():
        e["uses"] = len(e["used_by"])
        e["used_by"] = e["used_by"][:8]
    return found


def cmd_add(new, a, label):
    cat = load_catalog()
    added = [k for k in new if k not in cat["states"]]
    for k, e in new.items():
        if k in cat["states"]:
            old = cat["states"][k]
            old["uses"] = max(old.get("uses", 0), e.get("uses", 0))
        elif a.add:
            cat["states"][k] = e
    if a.add:
        save_catalog(cat)
    print(f"{label}: {len(new)} states, {len(added)} not yet in the catalog" + (" (added)" if a.add else
                                                                              " (--add writes them)"))
    for k in added[:40]:
        print("  " + k)


def sweep_recipes(a):
    sys.path.insert(0, HERE)
    import remake_gates as rg
    rooms = json.load(open(rg.ROOMS_JSON, encoding="utf-8"))["rooms"]
    if a.rooms:
        rooms = [r for r in rooms if r["room"] in set(a.rooms.split(","))]
    if a.main_story:
        order = rg.story_order()
        rooms = [r for r in rooms if r["room"] in order]
    enum = rg.story_enum()
    out = {}
    for r in rooms:
        for st in rg.story_states(r["room"], enum):
            env = {"TTYD_MAP": r["room"], "TTYD_STORY": str(st)}
            out[f"{r['room']}.s{st}"] = {"map": r["room"], "env": env, "foes": "beat", "source": "sweep",
                                         "used_by": ["remake_gates"], "uses": 1}
    return out


def chain_recipes():
    d = os.path.join(REPO, "tests", "port", "full_run", "checkpoints", "us")
    out = {}
    for p in sorted(glob.glob(os.path.join(d, "*.sav"))):
        n = os.path.basename(p)[:-4]
        if n.endswith(".gen") and os.path.exists(os.path.join(d, n[:-4] + ".sav")):
            continue  # (the played save over its generated stand-in)
        out["chain." + n.replace(".gen", "")] = {"checkpoint": "tests/port/full_run/checkpoints/{version}/" +
                                                 os.path.basename(p), "versions": ["us"], "foes": "beat",
                                                 "source": "chain", "used_by": ["full_run"], "uses": 1}
    return out


# ------------------------------------------------------------------------------------------------- gen ---
def gen_scenario(sid, e, versions):
    """the testpass row that makes state sid: the warp (or the checkpoint's load), cutscenes and text played out,
    foes that come for Mario beaten (god mode, the auto battler: the save's defeated list keeps them gone), Mario
    still with the controls, then the save and where he stands"""
    env = {"TTYD_AUTO_TEXT": "1", "TTYD_EXIT_FRAMES": 30000}
    if e.get("foes", "beat") == "beat":
        env.update(TTYD_AUTO_BATTLE="1", TTYD_AUTO_BATTLE_TURNS=300, TTYD_GOD="1", TTYD_GOD_POWER="10")
    user_gen = []
    if e.get("checkpoint"):
        user_gen = [{"script": "tools/port/mp_card.py", "dest": "start.gci",
                     "args": [e["checkpoint"], "--region", "{version}", "--card"]}]
        env["TTYD_LOAD_SAVE"] = "{out}/user/start.gci"
        first = "wait_seq 2 4000"  # (SEQ_GAME)
    else:
        env.update(e["env"])
        first = f"until map ready={e['map']} 4000"
        # (a card for the save to write into: a map warp's new game has none, and the save step's write found no
        # file, so nothing reached the user folder)
        user_gen = [{"script": "tools/port/savestates.py", "dest": "blank.gci", "args": ["blank-card", "{version}"]}]
    inp = [first, "press_until_control b 3000", "wait 300", "press_until_control b 3000 fresh"]
    inp += list(e.get("prep", []))
    settle = ["until still 600"] if not e.get("env", {}).get("TTYD_MARIO_SHIP") else ["wait 120"]
    inp += ["until control 1800"] + settle + ["wait 20", "where", "save", "where", "end"]
    return {"desc": f"savestate catalog: makes {sid}", "groups": ["savestate_gen"], "versions": versions,
            "backend": "headless", "new": True, "env": env, "user_gen": user_gen, "input": inp, "timeout": 600,
            "log_must": [r"^\[input\] save: slot \d"], "catalog_id": sid}


def pick_ids(cat, globs):
    return [k for k in cat if not globs or any(fnmatch.fnmatch(k, g) for g in globs)]


def run_testpass(names, run, versions, tree, jobs, extra_dir, keep_user, backend=None):
    cmd = [sys.executable, os.path.join(HERE, "testpass.py"), "run", *names, "--run", run, "--versions",
           ",".join(versions), "--tree", tree, "--jobs", str(jobs), "--no-golden"]
    if backend:  # (offscreen: a version with no headless build, e.g. JP/EU on the staged Aurora exes,
        cmd += ["--backend", backend]  # TESTPASS_AURORA_SUFFIX=-bsn_<hash>; the save format is the same)
    if keep_user:
        cmd.append("--keep-user")
    env = dict(os.environ, TESTPASS_EXTRA_SCENARIOS=extra_dir)
    return subprocess.run(cmd, env=env).returncode


def cmd_gen(a):
    cat = load_catalog()["states"]
    ids = pick_ids(cat, a.ids)
    if a.missing:
        ids = [i for i in ids if any(not os.path.isfile(state_paths(i, v)[0]) for v in a.versions.split(","))]
    gdir = os.path.join(store_root(), "gen", "scenarios", a.run)  # (a run's own: two gens at once kept apart)
    os.makedirs(gdir, exist_ok=True)
    for p in glob.glob(os.path.join(gdir, "*.json")):
        os.remove(p)
    names = []
    for i in ids:
        vs = [v for v in a.versions.split(",") if v in cat[i].get("versions", VERSIONS)]
        if not vs:
            continue
        n = GEN_PREFIX + re.sub(r"[^A-Za-z0-9_.@-]", "_", i)
        with open(os.path.join(gdir, n + ".json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(gen_scenario(i, cat[i], vs), f, indent=1)
        names.append(n)
    if not names:
        print("savestates gen: nothing to make")
        return 1
    print(f"savestates gen: {len(names)} states into run {a.run}")
    run_testpass(names, a.run, a.versions.split(","), os.path.abspath(a.tree), a.jobs, gdir, True, a.backend)
    return harvest(a.run, a.versions.split(","), os.path.abspath(a.tree))


def harvest(run, versions, tree):
    sys.path.insert(0, HERE)
    import full_run
    out_root = os.path.join(REPO, "local-docs", "testpass", run)
    cat = load_catalog()["states"]
    made, bad = 0, []
    for d in sorted(glob.glob(os.path.join(out_root, GEN_PREFIX + "*"))):
        sc = os.path.join(store_root(), "gen", "scenarios", run, os.path.basename(d) + ".json")
        if not os.path.isfile(sc):  # (a run made before the runs had folders of their own)
            sc = os.path.join(store_root(), "gen", "scenarios", os.path.basename(d) + ".json")
        try:
            sid = json.load(open(sc, encoding="utf-8"))["catalog_id"]
        except (OSError, ValueError, KeyError):
            continue
        for v in versions:
            vd = os.path.join(d, v)
            try:
                text = open(os.path.join(vd, "log.txt"), encoding="utf-8", errors="replace").read()
                res = json.load(open(os.path.join(vd, "result.json")))
            except (OSError, ValueError):
                continue
            exe = res.get("exe_key", "?")
            wheres = WHERE_RX.findall(text)
            m = re.search(r"^\[input\] save: slot (\d+), map '([^']*)'", text, re.M)
            why = ""
            spot_walk = cat.get(sid, {}).get("spot") and all(
                re.search(r"walk_to .*not reached", str(w)) for w in (res.get("why") or ["?"]))
            if not res.get("ok") and not spot_walk:
                why = "the row failed: " + str(res.get("why"))[:200]
            elif m is None or len(wheres) < 2:
                why = "no save or no where in the log"
            else:
                mp, x, y, z, story, seq, ctl = wheres[-1]
                want = cat.get(sid, {}).get("map")
                if ctl != "1":
                    why = "no control at the save"
                elif want and mp != want:
                    why = f"settled on {mp}, the recipe's map is {want} (a scene sent Mario on: give it prep)"
                elif cat.get(sid, {}).get("spot"):
                    # (a recipe for a spot, e.g. a Pixl gate: walk_to stops when a scene takes over, ti4 muj_01)
                    sx, sz = cat[sid]["spot"]
                    off = ((float(x) - sx) ** 2 + (float(z) - sz) ** 2) ** 0.5
                    if off > SPOT_TOL:
                        why = f"settled at {x} {y} {z}, {off:.0f} units from the recipe's spot {sx:g} {sz:g}"
            card = full_run.card_path(os.path.join(vd, "user"), v)
            if not why and not os.path.isfile(card):
                why = "no card written by the save"
            if why:
                bad.append((sid, v, why))
                record_validity(exe, v, sid, False, "gen: " + why, run)
                continue
            data = open(card, "rb").read()
            slot = full_run.slot_of(data, int(m.group(1)))
            gci, mj = state_paths(sid, v)
            os.makedirs(os.path.dirname(gci), exist_ok=True)
            with open(gci, "wb") as f:
                f.write(full_run.gci_from_slot(slot, v))
            beaten = len(re.findall(r"^\[battle\] (?:won|end)|^\[autobattle\] won|^\[recap\] battle won", text, re.M))
            meta = {"id": sid, "version": v, "map": mp, "still": not cat[sid].get("env", {}).get("TTYD_MARIO_SHIP"), "pos": [float(x), float(y), float(z)], "story": int(story),
                    "recipe": recipe_hash(cat[sid]), "foes_beaten": beaten, "battles": len(re.findall(
                        r"battle \(story", text)), "made": {"run": run, "tree": tree, "exe": exe, "when": now()}}
            with open(mj, "w", encoding="utf-8", newline="\n") as f:
                json.dump(meta, f, indent=1)
            record_validity(exe, v, sid, True, "gen", run)
            made += 1
    print(f"savestates harvest {run}: {made} states stored in {store_root()}, {len(bad)} not")
    for sid, v, why in bad:
        print(f"  NOT {sid} {v}: {why}")
    return 0 if made and not bad else 1


def cmd_validate(a):
    """a row per stored state: load it, the arrival checked (testpass's start does the checking and recording)"""
    cat = load_catalog()["states"]
    gdir = os.path.join(store_root(), "gen", "validate", a.run)
    os.makedirs(gdir, exist_ok=True)
    for p in glob.glob(os.path.join(gdir, "*.json")):
        os.remove(p)
    names = []
    for i in pick_ids(cat, a.ids):
        vs = [v for v in a.versions.split(",") if os.path.isfile(state_paths(i, v)[0])]
        if not vs:
            continue
        n = "ssval__" + re.sub(r"[^A-Za-z0-9_.@-]", "_", i)
        with open(os.path.join(gdir, n + ".json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump({"desc": f"savestate catalog: {i} loads as recorded", "groups": ["savestate_validate"],
                       "versions": vs, "backend": "headless", "new": True, "start": i,
                       "env": {"TTYD_EXIT_FRAMES": 6000}, "input": ["wait 30", "end"], "timeout": 300,
                       "log_must": [r"^\[input\] where: map"]}, f, indent=1)
        names.append(n)
    if not names:
        print("savestates validate: no stored state chosen")
        return 1
    return run_testpass(names, a.run, a.versions.split(","), os.path.abspath(a.tree), a.jobs, gdir, False,
                        a.backend)


def cmd_list(a):
    cat = load_catalog()["states"]
    exe = None
    p = os.path.join(os.path.abspath(a.tree), "build-pc-us-headless", "ttyd-us.exe")
    if os.path.isfile(p):
        exe = exe_key(p)
    val = validity(exe)
    rows = 0
    for i in pick_ids(cat, a.ids):
        cells = []
        for v in VERSIONS:
            if not os.path.isfile(state_paths(i, v)[0]):
                continue
            ok = val.get((exe, v, i)) if exe else None
            cells.append(v + ("" if ok is None else "+" if ok[0] else "!"))
        print(f"{i:40} {cat[i].get('source', '?'):7} uses {cat[i].get('uses', 0):4}  {' '.join(cells) or '-'}")
        rows += 1
    print(f"{rows} recipes (stored per version; + valid on this tree's US headless build, ! not, else unchecked)")
    return 0


def blank_card(dest, region):
    """testpass user_gen: the game's card file with every save empty, where the game keeps it in the user folder
    (dest's folder), so the gen row's save step has a file to write"""
    sys.path.insert(0, HERE)
    import full_run
    card = full_run.gci_from_slot(full_run.empty_slot(region), region)
    own = full_run.card_path(os.path.dirname(os.path.abspath(dest)), region)
    os.makedirs(os.path.dirname(own), exist_ok=True)
    with open(own, "wb") as f:
        f.write(card)
    print(own)


def start_blockers(s):
    """why scenario s must keep its map warp ([] if a catalog start stands in for it): a test hook that counts
    from the warp or that the warp applies (WARP_HOOKS), a log check on the warp's own lines, a script with no
    `end` (with the warp it ran on to $TTYD_EXIT_FRAMES and took the last frame as <map>.png; with no warp
    nothing ends it)"""
    env = s.get("env", {})
    why = [k for k in env if WARP_HOOKS.match(k)]
    why += [k + " (frames from boot)" for k in env if BOOT_FRAME_HOOKS.match(k)]
    why += [k + " (leaves the room at once)" for k in env
            if LEAVE_HOOKS.match(k) and env[k] not in (None, "", "0")]
    why += [k + " (a press at a frame)" for k in env
            if re.match(r"^TTYD_P\d_PRESS$", k) and PRESS_AT_FRAME.search(str(env[k]))]
    script = s.get("input")
    if isinstance(script, str):
        try:
            script = open(os.path.join(REPO, script), encoding="utf-8").read().splitlines()
        except OSError:
            script = []
    steps = [ln.split()[0] for ln in (script or []) if ln.strip() and not ln.strip().startswith("#")]
    if "end" not in steps:
        why.append("no end in the script")
    # a script that first waits for another map: a hook takes Mario there as the game comes up (TTYD_TROPHY_TEST:
    # tik_t0), so the start's "until map ready=<its map>" never comes (ti5_rf3a tattles_plus_field_trophy)
    home = str(env.get("TTYD_MAP") or "").split(",")[0] or \
        load_catalog()["states"].get(s.get("start") or "", {}).get("map", "")
    for ln in [str(x).strip() for x in (script or []) if str(x).strip() and not str(x).strip().startswith("#")]:
        m = re.match(r"(?:dev )?(?:wait_map|until map(?: ready)?)\s*=?\s*(\w+)", ln)
        if m and home and m.group(1) != home:
            why.append(f"waits for {m.group(1)} first")
        if not re.match(r"(?:dev )?wait \d+$", ln):  # (only plain waits before it: the script's own steps
            break                                     # that go there, a "special" or a warp, are fine)
    # (the regexes' escapes dropped: a row's "\\[badges\\] TTYD_" never matched "\[badges\] TTYD_" here, so rows that
    # check the warp's own lines were moved to a start and lost them, must64t_5beec7682_p05 badge_builder_vanilla)
    checks = json.dumps({k: v for k, v in s.items() if k.startswith(("log_", "expect"))}).replace("\\", "")
    if re.search(r"\[warp\]|\[items\] TTYD_|\[badges\] TTYD_|\[trace\] follower|\[legend\]", checks):
        why.append("checks the warp's log lines")
    if re.search(r"held at the picture", checks):
        # (player 2 joins at Mario's side and is checked against the camera's picture: from a loaded save the
        # camera and Mario stand elsewhere and P2 starts off the one shared view, ti4_migsample2 split-screen rows)
        why.append("checks player 2 against the warp's camera")
    return why


def cmd_migrate(a):
    """scenarios moved from their map warp to the catalog state their warp stands for (made and stored for every
    version they run): "start" set, the world switches left out of env; in place, or copies into --out. Rows
    whose subject is the start itself (a new file, Archipelago's set-up at the warp, intro scenes) are not to be
    given here; rows with start_blockers are kept"""
    cat = load_catalog()["states"]
    moved = 0
    for p in scenario_files(a.scenarios):
        s = json.load(open(p, encoding="utf-8"))
        env = s.get("env", {})
        if not env.get("TTYD_MAP") or s.get("start") or "online" in s:
            continue
        blk = start_blockers(s)
        if blk:
            print(f"  kept {os.path.basename(p)}: {', '.join(blk)}")
            continue
        world = {k: str(env[k]) for k in WORLD_KEYS if env.get(k) not in (None, "")}
        sid = recipe_id(world)
        vs = s.get("versions", list(VERSIONS))
        missing = [v for v in vs if not os.path.isfile(state_paths(sid, v)[0])]
        if sid not in cat or missing:
            print(f"  kept {os.path.basename(p)}: {sid} not stored for {missing or 'any'}")
            continue
        s["start"] = sid
        s["env"] = {k: v for k, v in env.items() if k not in WORLD_KEYS}
        dest = os.path.join(a.out, os.path.basename(p)) if a.out else p
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        with open(dest, "w", encoding="utf-8", newline="\n") as f:
            json.dump(s, f, indent=1, ensure_ascii=False)
            f.write("\n")
        moved += 1
    print(f"savestates migrate: {moved} scenarios start from the catalog" + (f" (copies in {a.out})" if a.out else ""))
    return 0


def main(argv):
    if len(argv) == 3 and argv[1] == "blank-card":  # (as testpass's user_gen runs it: DEST blank-card VERSION)
        blank_card(argv[0], argv[2])
        return 0
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("derive")
    p.add_argument("--scenarios", nargs="*", default=[])
    p.add_argument("--rows-file", help="scenario names, one a line (a wave list), with --scenarios")
    p.add_argument("--add", action="store_true")
    p = sub.add_parser("sweep")
    p.add_argument("--rooms")
    p.add_argument("--main-story", action="store_true")
    p.add_argument("--add", action="store_true")
    p = sub.add_parser("chain")
    p.add_argument("--add", action="store_true")
    for name in ("gen", "validate"):
        p = sub.add_parser(name)
        p.add_argument("--run", required=True)
        p.add_argument("--ids", nargs="*", default=[])
        p.add_argument("--versions", default="us")
        p.add_argument("--tree", default=REPO)
        p.add_argument("--jobs", type=int, default=6)
        p.add_argument("--backend", choices=["headless", "offscreen"],
                       help="over the rows' headless (offscreen for a version with no headless build)")
        if name == "gen":
            p.add_argument("--missing", action="store_true", help="only states not stored yet")
    p = sub.add_parser("harvest")
    p.add_argument("run")
    p.add_argument("--versions", default="us")
    p.add_argument("--tree", default=REPO)
    p = sub.add_parser("list")
    p.add_argument("--ids", nargs="*", default=[])
    p.add_argument("--tree", default=REPO)
    p = sub.add_parser("migrate")
    p.add_argument("scenarios", nargs="*")
    p.add_argument("--rows-file", help="scenario names, one a line (a wave list), with the globs")
    p.add_argument("--out", help="write the moved copies here (a trial: TESTPASS_EXTRA_SCENARIOS) instead of in place")
    p = sub.add_parser("path")
    p.add_argument("id")
    p.add_argument("--version", default="us")
    a = ap.parse_args(argv)
    if getattr(a, "rows_file", None):
        a.scenarios = a.scenarios + [ln.split()[0] for ln in open(a.rows_file, encoding="utf-8")
                                     if ln.strip() and not ln.startswith("#")]
    if a.cmd == "derive":
        cmd_add(derive(a.scenarios), a, "derive")
    elif a.cmd == "sweep":
        cmd_add(sweep_recipes(a), a, "sweep")
    elif a.cmd == "chain":
        cmd_add(chain_recipes(), a, "chain")
    elif a.cmd == "gen":
        return cmd_gen(a)
    elif a.cmd == "harvest":
        return harvest(a.run, a.versions.split(","), os.path.abspath(a.tree))
    elif a.cmd == "validate":
        return cmd_validate(a)
    elif a.cmd == "list":
        return cmd_list(a)
    elif a.cmd == "migrate":
        return cmd_migrate(a)
    elif a.cmd == "path":
        print(state_paths(a.id, a.version)[0])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
