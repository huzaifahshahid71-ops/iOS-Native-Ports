"""Bridge between the Blender extension and Open Blood Money's Python backend."""

from __future__ import annotations

import json
import os
import subprocess
import sys
from pathlib import Path

_MISSION_CACHE: dict[tuple[str, int, int, str], dict] = {}
_PLAYTEST_PROCS: list[subprocess.Popen] = []


def _resolve_blender_path(raw: str) -> Path:
    """Resolve regular and Blender '//'-relative paths safely."""
    try:
        import bpy
        raw = bpy.path.abspath(raw)
    except Exception:
        pass
    return Path(raw).expanduser().resolve()


def detect_repo_root() -> Path | None:
    """Walk up from this file (resolving symlinks) to locate the Open Blood Money repo root."""
    here = Path(__file__).resolve()
    for parent in [here.parent, *here.parents]:
        if (parent / "tools" / "port" / "scene" / "build_scene.py").is_file():
            return parent
    return None


def get_prefs(context=None):
    import bpy

    addons = bpy.context.preferences.addons
    for key in (__package__, "openblood_blender", f"bl_ext.user_default.openblood_blender"):
        if key and key in addons:
            return addons[key].preferences
    for key, addon in addons.items():
        if key.endswith("openblood_blender"):
            return addon.preferences
    return None


def repo_root(context=None) -> Path:
    prefs = get_prefs(context)
    if prefs and getattr(prefs, "repo_root", ""):
        p = _resolve_blender_path(prefs.repo_root)
        if (p / "tools" / "port" / "scene").is_dir():
            return p
    detected = detect_repo_root()
    if detected is not None:
        return detected
    raise RuntimeError(
        "Open Blood Money repository root not found. Set it in Preferences -> Add-ons -> Open Blood Money Level Editor."
    )


def ensure_sys_path(context=None) -> Path:
    root = repo_root(context)
    for p in (str(root), str(root / "tools" / "port")):
        if p not in sys.path:
            sys.path.insert(0, p)
    return root


def default_iso_path(root: Path) -> str:
    candidates = [
        root / "Hitman - Blood Money (Europe).iso",
        root / "game.iso",
        root / "build" / "openbloodmoney.iso",
    ]
    for c in candidates:
        if c.is_file():
            return str(c)
    return ""


def default_game_exe(root: Path) -> str:
    build = root / "build" / "port"
    cmake = build / "cmake"
    candidates = (
        cmake / "openbloodmoney",
        cmake / "openbloodmoney.exe",
        build / "windows" / "openbloodmoney.exe",
        cmake / "OpenBloodMoney.app" / "Contents" / "MacOS" / "openbloodmoney",
        cmake / "Release" / "openbloodmoney.exe",
    )
    for candidate in candidates:
        if candidate.is_file():
            return str(candidate)
    return ""


def resolve_iso(context=None) -> Path:
    root = ensure_sys_path(context)
    prefs = get_prefs(context)
    raw = (prefs.iso_path if prefs else "") or default_iso_path(root)
    if not raw:
        raise RuntimeError("No PAL PS2 ISO configured. Set ISO Path in Add-on Preferences or the Open Blood Money panel.")
    p = _resolve_blender_path(raw)
    if not p.is_file():
        raise RuntimeError(f"ISO not found: {p}")
    return p


def resolve_game_exe(context=None) -> Path:
    root = ensure_sys_path(context)
    prefs = get_prefs(context)
    raw = (prefs.game_exe if prefs else "") or default_game_exe(root)
    if not raw:
        raise RuntimeError("No Open Blood Money executable configured. Set Game Executable in Add-on Preferences.")
    p = _resolve_blender_path(raw)
    if p.suffix == ".app" and p.is_dir():
        inner = p / "Contents" / "MacOS" / "openbloodmoney"
        if inner.is_file():
            return inner
    if not p.is_file():
        raise RuntimeError(f"Open Blood Money executable not found: {p}")
    return p


def build_root(context=None) -> Path:
    root = ensure_sys_path(context)
    prefs = get_prefs(context)
    raw = (prefs.build_dir if prefs else "") or str(root / "build" / "blender-editor")
    out = _resolve_blender_path(raw)
    out.mkdir(parents=True, exist_ok=True)
    return out


def discover_mission_catalog(iso: Path, mission_code: str = "M01") -> dict:
    """Cached discovery of items/weapons, outfits, and templates for a mission."""
    ensure_sys_path()
    st = iso.stat()
    key = (str(iso), st.st_size, st.st_mtime_ns, mission_code)
    if key in _MISSION_CACHE:
        return _MISSION_CACHE[key]
    from tools.port.editor import missions

    builder = missions.read_mission_scene(iso, mission_code)
    items = missions.discover_items(builder)
    outfits = missions.discover_outfits(builder)
    templates = dict(builder.spec.get("templates", {}))
    info = missions.mission_info(mission_code)
    data = {
        "mission": mission_code,
        "info": info,
        "items": items,
        "outfits": outfits,
        "templates": templates,
    }
    _MISSION_CACHE[key] = data
    return data


def reap_playtests() -> None:
    """Reap finished playtest subprocesses to avoid zombie processes."""
    alive = []
    for proc in _PLAYTEST_PROCS:
        if proc.poll() is None:
            alive.append(proc)
    _PLAYTEST_PROCS[:] = alive


def launch_playtest(
    game_exe: Path,
    iso: Path,
    mod_dir: Path,
    mod_id: str,
    user_dir: Path,
    mission_slot: int = 13,
    extra_env: dict[str, str] | None = None,
) -> subprocess.Popen:
    """Launch Open Blood Money with an isolated user directory."""
    reap_playtests()
    user_dir.mkdir(parents=True, exist_ok=True)
    config_path = user_dir / "obm.config.json"
    config_path.write_text(json.dumps({"game": {"disc": str(iso), "version": "ps2"}}), encoding="utf-8")
    mods_parent = mod_dir.parent
    env = dict(os.environ)
    env["OPENBLOOD_USER_DIR"] = str(user_dir)
    env["OPENBLOOD_MODS_DIR"] = str(mods_parent)
    env["OPENBLOOD_ONLY_MODS"] = "1"
    env["OPENBLOOD_ENABLE_MOD"] = mod_id
    env["OPENBLOOD_LAUNCHER_PLAY"] = "quick"
    env["OPENBLOOD_LAUNCHER_MISSION"] = str(mission_slot)
    env["OPENBLOOD_NO_MOVIES"] = "1"
    if extra_env:
        env.update(extra_env)
    proc = subprocess.Popen([str(game_exe)], cwd=str(game_exe.parent), env=env)
    _PLAYTEST_PROCS.append(proc)
    return proc
