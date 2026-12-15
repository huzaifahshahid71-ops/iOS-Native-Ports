import base64
import math

from tools.port.editor.mission_logic import lua_table


def rgb(value):
    return isinstance(value, list) and len(value) == 3 and all(type(c) in (float, int) and 0 <= c <= 1 for c in value)


def validate(item, new_world):
    name = item["name"]
    if item.get("lamp") not in ("point", "spot", "sun") or item.get("lighting") not in ("baked", "dynamic"):
        raise ValueError(f"Choose a light type and rendering mode for {name}.")
    if item["lighting"] == "baked" and not new_world:
        raise ValueError("Baked lights require a custom mission.")
    if item["lighting"] == "dynamic" and item["lamp"] == "sun":
        raise ValueError("Choose a point or spot for a dynamic light.")
    if not rgb(item.get("color")) or type(item.get("enabled", True)) is not bool:
        raise ValueError(f"Choose an RGB colour and initial state for {name}.")
    fields = (("brightness", 0, 25), ("range", 40, 50000), ("pitch", -90, 90), ("cone", 5, 85))
    for field, low, high in fields:
        n = item.get(field)
        if type(n) not in (float, int) or not low <= n <= high:
            raise ValueError(f"{name} needs {field} between {low} and {high}.")


def direction(item):
    yaw, pitch = math.radians(item["yaw"]), math.radians(item["pitch"])
    return [math.sin(yaw) * math.cos(pitch), -math.sin(pitch), -math.cos(yaw) * math.cos(pitch)]


def rotation(yaw, pitch):
    a, b = math.radians(yaw - 180) / 2, -math.radians(pitch) / 2
    return [math.cos(a) * math.sin(b), math.sin(a) * math.cos(b), -math.sin(a) * math.sin(b), math.cos(a) * math.cos(b)]


def template_rows(level, scale):
    rows = []
    for light in level.lights:
        dx, dy, dz = light["direction"]
        rows.append(dict(kind="Light", name=light["name"], x=light["position"][0], y=light["position"][1],
                         z=light["position"][2], yaw=math.degrees(math.atan2(dx, -dz)), pitch=math.degrees(math.asin(max(-1, min(1, -dy)))),
                         lamp="sun" if light["type"] == "directional" else light["type"], lighting="baked", enabled=True,
                         color=list(light["colour"]), brightness=light["intensity"] / scale, range=light["range"] or 1200,
                         cone=math.degrees(light["cone"])))
    return rows


def write_lights(writer, project, scale):
    if project.get("editableLights"):
        nodes = writer.doc["nodes"]
        roots = writer.doc["scenes"][0]["nodes"]
        roots[:] = [i for i in roots if "KHR_lights_punctual" not in nodes[i].get("extensions", {})]
    for item in project["objects"]:
        if item["kind"] != "Light" or item["lighting"] != "baked" or not item.get("enabled", True):
            continue
        kind = item["lamp"]
        light = writer.add_light(item["name"], "directional" if kind == "sun" else kind, item["color"], item["brightness"] * scale,
                                 item["range"] / 100 if kind != "sun" else None)
        if kind == "spot":
            writer.lights[light]["spot"] = dict(outerConeAngle=math.radians(item["cone"]))
        writer.add_node("Light_" + item["id"], translation=[item["x"] / 100, item["y"] / 100, -item["z"] / 100],
                        rotation=rotation(item["yaw"], item["pitch"]), light=light)


def dynamic(project):
    return [o for o in project["objects"] if o["kind"] == "Light" and o.get("lighting") == "dynamic"]


def script(project):
    from pathlib import Path
    lamps = {}
    for item in dynamic(project):
        key = "ed_" + base64.b32encode(bytes.fromhex(item["id"])).decode("ascii").rstrip("=")
        row = dict(key=key, spot=item["lamp"] == "spot", on=item.get("enabled", True), x=item["x"], y=item["y"], z=item["z"],
                   color=item["color"], range=item["range"], intensity=item["brightness"], cone=item["cone"], direction=direction(item))
        lamps[item["id"]] = row
    return "local editorLights = " + lua_table(lamps) + "\n" + Path(__file__).with_name("lighting.lua").read_text(encoding="utf-8")
