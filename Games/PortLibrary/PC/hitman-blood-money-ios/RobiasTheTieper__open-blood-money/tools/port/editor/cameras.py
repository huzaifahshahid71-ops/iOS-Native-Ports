import math
from pathlib import Path

from tools.port.editor.mission_logic import lua_table
from tools.port.editor.project import valid_id

BLENDS = ("smooth", "linear", "cut")
ACTIONS = ("camera_play", "camera_stop")


def shots(project):
    return [item for item in project.get("objects", ()) if item["kind"] == "Camera"]


def validate(item):
    name = item["name"]
    keys = item.get("keys")
    if not isinstance(keys, list) or not 1 <= len(keys) <= 32:
        raise ValueError(f"{name} needs between one and 32 camera keys.")
    if type(item.get("autoplay", False)) is not bool or type(item.get("hideHud", False)) is not bool or type(item.get("skippable", True)) is not bool:
        raise ValueError(f"Choose the playback settings for {name}.")
    track = item.get("track")
    if track is not None and track != "player" and not valid_id(track):
        raise ValueError(f"Choose a subject for {name}.")
    for i, key in enumerate(keys, 1):
        if not isinstance(key, dict) or key.get("blend", "smooth") not in BLENDS:
            raise ValueError(f"Choose a transition for key {i} in {name}.")
        for field, lo, hi in (("x", -100000, 100000), ("y", -100000, 100000), ("z", -100000, 100000),
                              ("pan", -3600, 3600), ("tilt", -89.9, 89.9), ("fov", 15, 125), ("seconds", .1, 120)):
            n = key.get(field)
            if type(n) not in (int, float) or not lo <= n <= hi:
                raise ValueError(f"Key {i} in {name} needs {field} from {lo} to {hi}.")


def world_key(item, key):
    a = math.radians(item["yaw"])
    c, s = math.cos(a), math.sin(a)
    return dict(key, x=item["x"] + key["x"]*c - key["z"]*s, y=item["y"] + key["y"],
                z=item["z"] + key["x"]*s + key["z"]*c, pan=item["yaw"] + key["pan"])


def script(project, actors):
    cameras = {}
    automatic = ""
    for item in shots(project):
        track = item.get("track")
        if track and track != "player" and track not in actors:
            raise ValueError(f"Choose an existing actor for {item['name']}.")
        if item.get("autoplay"):
            if automatic:
                raise ValueError("Choose one camera to play at mission start.")
            automatic = item["id"]
        cameras[item["id"]] = dict(keys=[world_key(item, k) for k in item["keys"]], track=actors.get(track, track or ""),
                                   hideHud=item.get("hideHud", False), skippable=item.get("skippable", True))
    return ("local editorCameras = " + lua_table(cameras) + "\nlocal startCamera = " + lua_table(automatic) + "\n" +
            Path(__file__).with_name("cameras.lua").read_text(encoding="utf-8"))
