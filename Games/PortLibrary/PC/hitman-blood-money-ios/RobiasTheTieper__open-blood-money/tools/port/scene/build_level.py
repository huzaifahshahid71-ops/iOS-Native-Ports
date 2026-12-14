#!/usr/bin/env python3
"""Build a level mod's recipes into playable scenes: the reference builder (phase A).

    python -I tools/port/scene/build_level.py MOD_DIR --out OUT_DIR [--iso ISO] [--level ID]

MOD_DIR is a level mod in the recipe layout (docs/modding/levels/recipe-format.md): mod.json with
a "levels" entry per level, each naming levels/<id>/level.json, beside it the level's
model (.glb), photos/*.png, sounds/*.wav, map.png and newspaper art. Nothing in it comes
from the disc. The builder reads the base mission named by the recipe from the player's
ISO and writes, under OUT_DIR:

  raw/SCENES/<code>/<code>_MAIN.ZIP (+ .WAV/.WHD)   the level
  raw/SCENES/<code>/<code>_PREM.ZIP (+ .WAV/.WHD)   its briefing        <code>/<code>_Premission
  raw/SCENES/<code>/<code>_POST.ZIP (+ .WAV/.WHD)   its debriefing      <code>/<code>_postmission
  raw/SCENES/<code>/<code>_NEWS.ZIP (+ .WAV/.WHD)   its newspaper       <code>/<code>_News
  levels/<id>/mission.lua, levels/<id>/sounds/       the Lua mission and the sounds it plays
  mod.json                                           the recipe's manifest, each level's entry
                                                     with its "mission"
  build/<id>/                                        reports: level.json, mission.json, build.log

That is what the port will build into its level cache (phase C); until then OUT_DIR is
itself a playable mod, the disc overlay serving raw/. <code> is the recipe's scene_code:
the port's launcher gives the level that row of the level table (port/hitman3/hitman3/
_sdl/launchersdl.cpp, SetCustomLevelRow).

The main scene is gltf_level's build (build_scene's order) through RecipeBuilder, which
adds the pause map, the target photos and the level's LOC folder. The front-end scenes
are the base mission's, edited in place (frontend.py). Output is deterministic.
"""
import argparse
import copy
import json
import sys
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT_DIR))
sys.path.insert(0, str(ROOT_DIR / "tools" / "port"))

from tools.port import disc as disc_reader  # noqa: E402
from tools.port.scene import build_scene, frontend, gltf_level, loc, mission, paint, prm, tex  # noqa: E402

BASES = Path(__file__).resolve().parent / "bases"
RECIPE_FORMAT = 1
OBJECTIVE_KEYS = ("who", "objective", "detail", "age", "height", "weight", "hair")


class RecipeError(ValueError):
    pass


# --------------------------------------------------------------------------- reading a mod

def load_mod(mod_dir):
    manifest = json.loads((Path(mod_dir) / "mod.json").read_text(encoding="utf-8"))
    levels = []
    for entry in manifest.get("levels", []):
        if "recipe" not in entry:
            continue
        path = Path(mod_dir) / entry["recipe"]
        recipe = json.loads(path.read_text(encoding="utf-8"))
        if recipe.get("format") != RECIPE_FORMAT:
            raise RecipeError(f"{path}: format {recipe.get('format')} (this builder reads {RECIPE_FORMAT})")
        check_entry(entry, recipe, path)
        levels.append((entry, recipe, path.parent))
    if not levels:
        raise RecipeError(f"{mod_dir}/mod.json has no levels entry with a recipe")
    return manifest, levels


def check_entry(entry, recipe, path):
    """mod.json is what the port reads before anything is built: it must agree with the recipe."""
    code = recipe["scene_code"]
    # The disc's 8.3 names cut "<code>_Premission" and "<code>_postmission" to 8 characters
    # (DiscFileName): up to 5 characters they stay distinct.
    if not (1 <= len(code) <= 5 and code.isalnum() and code.upper() == code):
        raise RecipeError(f"{path}: scene_code {code!r} must be 1 to 5 upper-case letters or digits")
    for key, want in (("id", recipe["id"]), ("scene_code", code), ("base_scene", f"{code}/{code}_main"),
                      ("mission_slot", recipe["base"])):
        if entry.get(key) != want:
            raise RecipeError(f"mod.json level {entry.get('id')}: {key} is {entry.get(key)!r}, the recipe "
                              f"needs {want!r}")


def load_base(name):
    path = BASES / f"{name}.json"
    if not path.exists():
        raise RecipeError(f"no base preset {name} (tools/port/scene/bases/)")
    return json.loads(path.read_text(encoding="utf-8"))


def level_file(level_dir, relative):
    path = (Path(level_dir) / relative).resolve()
    if not path.is_relative_to(Path(level_dir).resolve()):
        raise RecipeError(f"{relative} is outside the level folder")
    if not path.exists():
        raise RecipeError(f"{relative} is missing from {level_dir}")
    return path


def image_file(level_dir, relative):
    return paint.load_png(level_file(level_dir, relative))


# --------------------------------------------------------------------------- the level script

def level_script(recipe, base, level_dir):
    """The mission spec's script entry: the recipe's Lua mission (mission.script,
    levels/<id>/mission.lua), which the port's mod runtime runs while the level is loaded
    (mission_script.py, docs/modding/levels/mission-script.md). The port runs scene scripts as
    native code built from src/scripts, so a compiled level script shipped in a mod
    can no longer run."""
    del base
    return {"lua": str(level_file(level_dir, recipe["mission"]["script"]))}


# --------------------------------------------------------------------------- recipe -> spec

def _template(base, name):
    return base["templates"].get(name, name)


def recipe_spec(recipe, base, level_dir, manifest, empties):
    """The gltf_level spec of the main scene."""
    code = recipe["scene_code"]
    actor_types = {}
    for kind, value in recipe.get("actor_types", {}).items():
        value = copy.deepcopy(value)
        value["template"] = _template(base, value["template"])
        if isinstance(value.get("script"), str):
            value["script"] = copy.deepcopy(base["scripts"][value["script"]])
        actor_types[kind] = value
    objects = []
    for obj in recipe.get("objects", []):
        obj = copy.deepcopy(obj)
        obj["template"] = _template(base, obj["template"])
        objects.append(obj)
    m = recipe["mission"]
    targets = [{"actor": "@" + t["actor"], "text": {k: t[k] for k in OBJECTIVE_KEYS if k in t}} for t in m["targets"]]
    sounds = []
    for s in m.get("sounds", []):
        entry = {"name": s["name"], "wav": str(level_file(level_dir, s["wav"])), "fields": s.get("fields", {})}
        if "template" in s:
            entry["template"] = s["template"]
        if s.get("emitters"):
            entry["emitters"] = ["@" + e for e in s["emitters"]]
        if s.get("play"):
            entry["play"] = s["play"]
        if s.get("at"):
            key = "object_" + s["at"]
            if key not in empties:
                raise RecipeError(f"sound {s['name']}: the model has no empty {key}")
            entry["at"] = [round(v, 3) for v in empties[key][0]]
            entry["source_name"] = s["at"]
        sounds.append(entry)
    mission_spec = {
        "level_control": base["level_control"],
        "targets": targets,
        "exit_list": "@" + m["exit_list"],
        "cutsequence": base["cutsequence"],
        "exit_objective": m.get("exit_objective", {}),
        "extra_objectives": m.get("extra_objectives", []),
        "text": {k: m[k] for k in ("briefing", "location", "hints", "strings") if k in m},
        "text_level": code,
        "sounds": sounds,
    }
    mission_spec.update(level_script(recipe, base, level_dir))
    spec = {
        "_dir": str(level_dir),
        "gltf": recipe["model"],
        "base": base["base"], "remove": base["remove"], "keep": base.get("keep", []),
        "drop_controllers": base.get("drop_controllers", []), "defines": base.get("defines", {}),
        "level_group": base.get("level_group", "Level"),
        "start": {"groups": base["start_groups"]},
        "scene": {"path": f"Scenes/{code}/{code}_main", "archive": f"SCENES/{code}/{(code + '_MAIN')[:8]}.ZIP"},
        "actor_types": actor_types,
        "objects": objects,
        "mission": mission_spec,
        "mod": {"files_dir": "../../raw", "manifest": manifest},
    }
    for key in ("ambient", "light_scale", "texture_format", "max_texture_size", "geom_control", "start_from"):
        if key in recipe:
            spec[key] = recipe[key]
    return spec


def mission_text(recipe):
    """The text dict mission.apply_text takes, for the front-end scenes."""
    m = recipe["mission"]
    objectives = [dict({k: t[k] for k in OBJECTIVE_KEYS if k in t}, type="T") for t in m["targets"]]
    for entry in m.get("extra_objectives", []):
        if entry.get("type") not in ("R", "O", "P"):
            raise RecipeError("An additional objective needs type R, O or P")
        objectives.append({k: entry[k] for k in (*OBJECTIVE_KEYS, "type") if k in entry})
    objectives.append(dict(m.get("exit_objective", {}), type="E"))
    if len(objectives) > 8:
        raise RecipeError("A mission can have at most eight objectives")
    text = {k: m[k] for k in ("briefing", "location", "hints", "strings") if k in m}
    text["objectives"] = objectives
    return text


# --------------------------------------------------------------------------- pictures

def briefing_pictures(root, buf, prims, textures, recipe, base, level_dir, log):
    """The target photos in the briefing's target pages: <n>Picture for target n. The base
    level has pictures for its own targets; further ones take a spare graphic."""
    group = base["briefing_pictures"]["group"]
    spares = list(base["briefing_pictures"]["spare_slots"])
    first = frontend.find(root, group + "1Picture")
    for n, target in enumerate(recipe["mission"]["targets"], 1):
        try:
            node = frontend.find(root, f"{group}{n}Picture")
        except KeyError:
            if not spares:
                raise RecipeError(f"no spare graphic for target {n}'s picture")
            node = frontend.add_picture_slot(root, buf, prims, textures, first, frontend.find(root, spares.pop(0)),
                                             f"{n}Picture", log)
        if "photo" in target:
            w, h, px = image_file(level_dir, target["photo"])
            frontend.paint_picture(prims, textures, node, w, h, px, log, f"{n}Picture ({target['photo']})")


# --------------------------------------------------------------------------- the main scene

class RecipeBuilder(gltf_level.GltfBuilder):
    """gltf_level's builder with what a recipe adds: the level's LOC folder, the target
    photos in the in-game briefing, the pause map and money.xml for the level's code."""

    def __init__(self, spec, iso, log, recipe, base, level_dir):
        self.recipe, self.base_preset, self.level_dir = recipe, base, Path(level_dir)
        super().__init__(spec, iso, log)

    # ------------------------------------------------------------------ pause map
    def remove_world(self):
        index = build_scene.path_index(self.root)
        node = index.get(_template(self.base_preset, "map_group").lower())
        self.map_controllers = [c for c in node.geom.controllers if c.name == "MapGroup"] if node else []
        super().remove_world()

    def map_room(self):
        """A pause-map room over the level's footprint (not a place: no room-tree box)."""
        rooms = [r for r in self.spec["rooms"] if not r.get("map")]
        x0 = min(r["centre"][0] - r["size"][0] / 2 for r in rooms)
        x1 = max(r["centre"][0] + r["size"][0] / 2 for r in rooms)
        z0 = min(r["centre"][2] - r["size"][1] / 2 for r in rooms)
        z1 = max(r["centre"][2] + r["size"][1] / 2 for r in rooms)
        y = min(r["centre"][1] for r in rooms)
        code = self.recipe["scene_code"]
        return {"name": f"{code}__MAP_Level", "mesh_name": f"MAP_{code}_Level", "map": True,
                "centre": [(x0 + x1) / 2, y, (z0 + z1) / 2], "size": [x1 - x0, z1 - z0, 10.0],
                "geom_control": 0x20000, "lights": []}

    def add_rooms(self):
        if self.recipe.get("map"):
            if not self.map_controllers:
                raise RecipeError("the base preset's map_group has no MapGroup controller")
            self.spec["rooms"].append(self.map_room())
        super().add_rooms()
        for room, node, _, _, _ in self.room_nodes:
            if not room.get("map"):
                continue
            controllers = []
            for other in self.spec["rooms"]:
                if other.get("map"):
                    continue
                ctrl = copy.deepcopy(self.map_controllers[0])
                build_scene.set_prop(ctrl.object, "m_szName", f"{self.recipe['scene_code']}/Map/Level")
                build_scene.set_prop(ctrl.object, "m_rWorldGroup", "\\".join((build_scene.ROOT_NAME, other["name"])))
                controllers.append(ctrl)
            node.geom.controllers = controllers
            self.log.append(f"map: {room['name']} over {room['size'][0]:.0f} x {room['size'][1]:.0f}, "
                            f"{len(controllers)} world rooms")

    def room_shell(self, room, textures):
        if not room.get("map"):
            return super().room_shell(room, textures)
        w, h, px = image_file(self.level_dir, self.recipe["map"]["image"])
        size = 256
        px = paint.resample(w, h, px, size, size) if (w, h) != (size, size) else px
        texture_id = tex.add_texture(self.textures, px, size, size, f"{self.recipe['scene_code']}_map", fmt="rgba32")
        hw, hd = room["size"][0] / 2, room["size"][1] / 2
        y = 1.0
        positions = [(-hw, y, hd), (hw, y, hd), (hw, y, -hd), (-hw, y, -hd)]
        uvs = [(0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)]       # image top = north (+z)
        colours = [(0x80, 0x80, 0x80, 0x80)] * 4
        handle = prm.add_mesh(self.prims, positions, uvs, [(0, 1, 2), (0, 2, 3), (0, 2, 1), (0, 3, 2)],
                              colors=colours, texture_id=texture_id)
        room["bounds"] = [[-hw - 1.0, -1.0, -hd - 1.0], [hw + 1.0, 11.0, hd + 1.0]]
        return handle

    # ------------------------------------------------------------------ menus and text
    def apply_mission(self):
        super().apply_mission()
        briefing_pictures(self.root, self.buf, self.prims, self.textures, self.recipe, self.base_preset,
                          self.level_dir, self.log)

    def build(self, out_dir):
        code, level = self.recipe["scene_code"], self.base_preset["level"]
        names = {"Level": self.recipe["map"].get("title", self.recipe["title"])} if self.recipe.get("map") else {}
        self.raw["LOC"] = frontend.level_text(self.raw["LOC"], level, code, self.recipe["title"], map_names=names)
        for name in list(self.members):
            if name.lower() == "money.xml":
                self.members[name] = frontend.money_xml(self.members[name], level, code)
        return super().build(out_dir)


# --------------------------------------------------------------------------- front-end scenes

def build_front_end(kind, iso, recipe, base, level_dir, files_dir, log):
    fe = base["front_end"][kind]
    code, level = recipe["scene_code"], base["level"]
    scene = frontend.SceneFile(iso, fe["archive"], fe["scene"], fe.get("loose_dir"), fe.get("loose", []), log)
    loc_bytes = frontend.level_text(scene.raw["LOC"], level, code, recipe["title"])
    if loc.lookup(loc.parse(loc_bytes), f"{code}/MissionObjectives") is not None:
        loc_bytes = mission.apply_text(loc_bytes, code, mission_text(recipe), log)
    news = recipe.get("news", {})
    loc_bytes = frontend.news_text(loc_bytes, base["level_number"], frontend.news_number(code), news,
                                   recipe["mission"]["targets"])
    scene.raw["LOC"] = loc_bytes
    if kind == "premission":
        scene.tree_changed = True
        briefing_pictures(scene.root, scene.buf, scene.prims, scene.textures, recipe, base, level_dir, log)
    backdrop = recipe.get("debriefing", {}).get("backdrop", {})
    for role, patterns in fe.get("backdrop", {}).items():
        if role in backdrop:
            w, h, px = image_file(level_dir, backdrop[role])
            frontend.retexture(scene.textures, patterns, w, h, px, log, role)
    for key, suffix in fe.get("pictures", {}).items():
        source = news.get("page") if key == "page" else news.get("pictures", {}).get(key)
        if source:
            w, h, px = image_file(level_dir, source)
            frontend.paint_picture(scene.prims, scene.textures, scene.find(suffix), w, h, px, log, f"{key} ({source})")
    stem = f"{code}_{fe['suffix']}"
    archive = f"SCENES/{code}/{stem[:8].upper()}.ZIP"
    return scene.write(files_dir, archive, f"Scenes/{code}/{stem}",
                       {"money.xml": lambda data: frontend.money_xml(data, level, code)})


# --------------------------------------------------------------------------- the whole mod

def build(mod_dir, iso, out_dir, log, only=None):
    mod_dir, out_dir = Path(mod_dir), Path(out_dir)
    manifest, levels = load_mod(mod_dir)
    files_dir = out_dir / "raw"
    missions = {}
    for entry, recipe, level_dir in levels:
        if only and recipe["id"] != only:
            continue
        base = load_base(recipe["base"])
        report_dir = out_dir / "build" / recipe["id"]
        level = gltf_level.read_level(level_dir / recipe["model"])
        spec = recipe_spec(recipe, base, level_dir, manifest, level.empties)
        log.append(f"== {recipe['id']}: scene code {recipe['scene_code']}, base {recipe['base']}")
        RecipeBuilder(spec, iso, log, recipe, base, level_dir).build(report_dir)
        for kind in ("premission", "postmission", "news"):
            if kind in base.get("front_end", {}):
                build_front_end(kind, iso, recipe, base, level_dir, files_dir, log)
        report_dir.mkdir(parents=True, exist_ok=True)
        # The Lua mission and its sounds go where the port reads them, levels/<id>/.
        built = report_dir / "levels" / recipe["id"]
        for path in sorted(p for p in built.rglob("*") if p.is_file()):
            target = out_dir / "levels" / recipe["id"] / path.relative_to(built)
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(path.read_bytes())
        built_manifest = json.loads((report_dir / "mod.json").read_text(encoding="utf-8"))
        for built_entry in built_manifest.get("levels", []):
            if built_entry.get("id") == recipe["id"] and built_entry.get("mission"):
                missions[recipe["id"]] = built_entry["mission"]
        (report_dir / "build.log").write_text("\n".join(log) + "\n", encoding="utf-8")
    # The recipe's manifest, with each level's mission as the build placed it.
    out_manifest = json.loads((mod_dir / "mod.json").read_text(encoding="utf-8"))
    for entry in out_manifest.get("levels", []):
        if entry.get("id") in missions:
            entry["mission"] = missions[entry["id"]]
    (out_dir / "mod.json").write_text(json.dumps(out_manifest, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    return levels


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("mod", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--iso", type=Path, default=disc_reader.default_iso())
    parser.add_argument("--level", help="build only this level id")
    args = parser.parse_args(argv)
    log = []
    try:
        build(args.mod, args.iso, args.out, log, args.level)
    finally:
        print("\n".join(log))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
