#!/usr/bin/env python3
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]


def load_port_config():
    return json.loads((ROOT / "port/port.json").read_text())


def all_units():
    tree = json.loads((ROOT / "tools/config/source-tree.json").read_text())
    return tree["units"]


def is_game_source(source, prefixes):
    for prefix in prefixes:
        if source.startswith(prefix):
            return True
    return False


def game_units(config, manifest_units):
    units = []
    for unit in manifest_units:
        source = unit["source"]
        if not source.endswith((".c", ".cpp")):
            continue
        if is_game_source(source, config["game_source_prefixes"]):
            units.append(source)
    return units


def port_units(config):
    manifest_units = all_units()
    known = set(game_units(config, manifest_units))
    assembly = {unit["source"] for unit in manifest_units if unit.get("original_assembly")}
    for source in config["replaced_units"]:
        if source not in known:
            sys.exit(f"port/port.json replaces unknown unit {source}")
    units = []
    for source in sorted(known):
        if source not in config["replaced_units"] and source not in assembly:
            units.append(source)
    return units


def port_engine_sources():
    replaced = load_port_config()["replaced_units"]
    sources = [unit["source"] for unit in all_units()
               if unit.get("original_assembly") and unit["source"] not in replaced]
    for path in sorted((ROOT / "port/engine").rglob("*.cpp")):
        source = path.relative_to(ROOT).as_posix()
        if "/_sdl/" not in source:
            sources.append(source)
    return sources


def main():
    if sys.argv[1:] == ["--engine"]:
        sources = port_engine_sources()
    else:
        # The game units in link order, which is the order of their static
        # initializers: the game depends on it (the first action block that binds a
        # name owns it, so the disc's HMControl.StatContinue must come before the
        # newspaper's own).
        sources = port_units(load_port_config())
    for source in sources:
        print(source)


if __name__ == "__main__":
    main()
