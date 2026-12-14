"""Writing a generated scenario: LF as the repo keeps it, and a file whose text is already that (a checkout's CRLF
counts as LF) left alone, so a regeneration touches only what really changed.

--check: a generator calls start_check() first; then write_text and remove write and delete nothing, they only
note each file that would change, and finish_check() lists them and gives the exit code (1 when any differ)."""
import json
import os

_check = None  # the files that would change, while a --check is on (None: writing for real)


def start_check():
    global _check
    _check = []


def checking():
    return _check is not None


def note(path, why="differs"):
    """a file that would change, counted by a --check (generators writing by their own means call this)"""
    _check.append((path, why))


def finish_check(tool):
    """the --check's report: each file that would change, and the exit code"""
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    for path, why in _check:
        print(f"{tool}: {why}: {os.path.relpath(path, root).replace(os.sep, '/')}")
    print(f"{tool}: {len(_check) or 'no'} file{'' if len(_check) == 1 else 's'} out of date")
    return 1 if _check else 0


def same(path, text):
    """the file at `path` already holds `text` (CRLF read as LF)"""
    if not os.path.exists(path):
        return False
    with open(path, encoding="utf-8", newline="") as f:
        return f.read().replace("\r\n", "\n") == text


def write_text(path, text):
    """write `text` (LF) to `path` unless it is there already; True when written (or, under --check, would be)"""
    if same(path, text):
        return False
    if _check is not None:
        note(path, "differs" if os.path.exists(path) else "missing")
        return True
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    return True


def remove(path):
    """delete a generated file no longer made (under --check: only noted)"""
    if _check is not None:
        note(path, "no longer made")
        return
    os.remove(path)


def keep_release(path, d):
    """a row tagged "release" by hand (the release regression's set: testpass.py run --group release) keeps the tag
    when its generator writes it again (gen_audio_oracle_rows, gen_team_attacks_scenarios, gen_labs_grad_d dropped
    it); keep_start and write_json apply it"""
    if not isinstance(d, dict) or "release" in (d.get("groups") or []) or not os.path.exists(path):
        return d
    try:
        with open(path, encoding="utf-8") as f:
            was = json.load(f).get("groups") or []
    except (OSError, ValueError, AttributeError):
        return d
    if "release" in was:
        d = dict(d, groups=list(d.get("groups") or []) + ["release"])
    return d


def keep_start(path, d):
    """a generated row as savestates.py migrate left it: when the file at `path` starts from a catalog state
    ("start") and the row `d` still warps to the very place that state stands for (the same recipe id) with nothing
    that needs the warp (savestates.start_blockers), the row starts from that state too: "start" set, the world
    switches out of env. A regeneration then keeps the migration and --check holds after it (gen_labs_b,
    gen_labs_grad_c(2), gen_presentation_matrix drifted on it). A row whose place changed goes back to its warp
    (its state may not be stored). A row that has its start already (made from a migrated row) keeps "start" last
    where the file has it there (migrate appends it), so only real changes show. A hand-set "release" tag stays
    (keep_release)."""
    d = keep_release(path, d)
    if not isinstance(d, dict) or "online" in d or not os.path.exists(path):
        return d
    try:
        with open(path, encoding="utf-8") as f:
            old = json.load(f)
        was = old.get("start")
    except (OSError, ValueError, AttributeError):
        return d
    if not was:
        return d
    if d.get("start"):
        if d["start"] == was and list(old)[-1] == "start" and list(d)[-1] != "start":
            out = {k: v for k, v in d.items() if k != "start"}
            out["start"] = was
            return out
        return d
    if not (d.get("env") or {}).get("TTYD_MAP"):
        return d
    import savestates  # (beside this file: every generator puts tools/port on sys.path)
    env = d["env"]
    world = {k: str(env[k]) for k in savestates.WORLD_KEYS if env.get(k) not in (None, "")}
    if savestates.recipe_id(world) != was or savestates.start_blockers(d):
        return d
    out = dict(d)
    out["env"] = {k: v for k, v in env.items() if k not in savestates.WORLD_KEYS}
    out["start"] = was
    return out


def write_json(path, d, ascii_only=False):
    """a scenario as the generators write it: indent 1, a newline at the end (a migrated row keeps its catalog
    start: keep_start)"""
    return write_text(path, json.dumps(keep_start(path, d), indent=1, ensure_ascii=ascii_only) + "\n")
