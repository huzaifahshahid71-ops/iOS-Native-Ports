"""Build and playtest custom levels & ported external maps directly from Blender."""

from __future__ import annotations

import array
from contextlib import contextmanager
import hashlib
import json
import math
import os
import re
import shutil
import tempfile
from pathlib import Path

import bpy
from mathutils import Vector

from . import coords, external_wizard, ops_create, repo_bridge

_STOCK_SCENE_CODES = {
    "M00", "M01", "M02", "M03", "M04", "M05", "M06",
    "M08", "M09", "M10", "M11", "M12", "M13", "HIDEO", "HIDEOUT",
}

_TRIGGER_EDGE_MAP = {
    "interact": "use",
    "use": "use",
    "enter": "enter",
    "exit": "leave",
    "leave": "leave",
}

_TRIGGER_EFFECT_MAP = {
    "message": "info",
    "info": "info",
    "warning": "warning",
    "optional": "optional",
    "required": "required",
    "fail": "fail",
    "unlock_door": "unlock",
    "unlock": "unlock",
    "toggle_light": "light_toggle",
    "light_toggle": "light_toggle",
}


def _sanitize_ident(name: str, fallback: str = "Obj") -> str:
    clean = re.sub(r"[^A-Za-z0-9_]+", "_", name).strip("_")
    return clean or fallback


def _stable_id(name: str) -> str:
    """Deterministic 32-char lower-case hex ID matching tools.port.editor.project.valid_id."""
    return hashlib.md5(f"obm:{name}".encode("utf-8")).hexdigest()


def _sanitize_code(code: str) -> str:
    clean = re.sub(r"[^A-Za-z0-9]+", "", (code or "BM1")).upper()[:5]
    return clean or "BM1"


def _world_aabb_glacier(obj) -> tuple[tuple[float, float, float], tuple[float, float, float]]:
    """Return (lo_glacier, hi_glacier) cm bounds of an object's 8 world-transformed bound_box corners."""
    pts = [coords.blender_to_glacier(obj.matrix_world @ Vector(c)) for c in obj.bound_box]
    lo = (min(p[0] for p in pts), min(p[1] for p in pts), min(p[2] for p in pts))
    hi = (max(p[0] for p in pts), max(p[1] for p in pts), max(p[2] for p in pts))
    return lo, hi


def _is_png_image(img) -> bool:
    """Return True if Blender image already holds PNG data for lossless glTF export."""
    if img.packed_file is not None:
        return bytes(img.packed_file.data[:8]) == b"\x89PNG\r\n\x1a\n"
    return img.file_format == "PNG"


@contextmanager
def temporary_png_textures(objects):
    """Temporarily swap non-PNG ShaderNodeTexImage references to packed PNG copies for glTF export.

    Never mutates user images in the .blend file; cleans up temporary datablocks on exit.
    """
    node_swaps = []
    temp_imgs = []
    converted: dict[str, object] = {}
    try:
        for obj in objects:
            if obj.type != "MESH" or obj.data is None:
                continue
            for mat in obj.data.materials:
                if mat is None or not mat.use_nodes or not mat.node_tree:
                    continue
                for node in mat.node_tree.nodes:
                    if node.type != "TEX_IMAGE" or node.image is None:
                        continue
                    img = node.image
                    if _is_png_image(img) or img.size[0] <= 0 or img.size[1] <= 0:
                        continue
                    if img.name not in converted:
                        w, h = int(img.size[0]), int(img.size[1])
                        buf = array.array("f", [0.0]) * (w * h * 4)
                        img.pixels.foreach_get(buf)
                        tmp_img = bpy.data.images.new(f"__obm_png_{img.name}"[:60], width=w, height=h, alpha=True)
                        tmp_img.pixels.foreach_set(buf)
                        tmp_img.pack()
                        converted[img.name] = tmp_img
                        temp_imgs.append(tmp_img)
                    node_swaps.append((node, img))
                    node.image = converted[img.name]
        yield
    finally:
        for node, orig_img in node_swaps:
            try:
                node.image = orig_img
            except ReferenceError:
                pass
        for tmp_img in temp_imgs:
            try:
                bpy.data.images.remove(tmp_img, do_unlink=True)
            except Exception:
                pass


def _swap_dir_atomically(staging: Path, target: Path):
    """Replace target directory with staging directory safely, preserving target if staging fails."""
    backup = None
    if target.exists():
        backup = target.parent / f".{target.name}.old-{os.getpid()}"
        if backup.exists():
            shutil.rmtree(backup)
        target.rename(backup)
    try:
        staging.rename(target)
    except Exception:
        if backup is not None and backup.exists() and not target.exists():
            backup.rename(target)
        raise
    else:
        if backup is not None and backup.exists():
            shutil.rmtree(backup, ignore_errors=True)


def extract_patrol_points(actor_obj) -> list[tuple[float, float, float]]:
    """Return Glacier-space patrol points from the actor's linked Blender Curve (excluding actor start)."""
    curve = actor_obj.obm.patrol_curve
    if curve is None or curve.type != "CURVE" or not curve.data.splines:
        return []
    spline = curve.data.splines[0]
    mw = curve.matrix_world
    pts = []
    if spline.type == "BEZIER":
        raw = [mw @ p.co for p in spline.bezier_points]
    else:
        raw = [mw @ Vector((p.co.x, p.co.y, p.co.z)) for p in spline.points]
    for p in raw:
        # Remove small visual lift (8 cm) used for curve visibility
        pts.append(coords.blender_to_glacier((p.x, p.y, p.z - 0.08)))
    # Drop first point if it coincides with actor's own spawn position
    if pts:
        ax, ay, az = coords.blender_to_glacier(actor_obj.matrix_world.translation)
        dx, dz = pts[0][0] - ax, pts[0][2] - az
        if math.hypot(dx, dz) < 40.0 and len(pts) > 1:
            pts = pts[1:]
    return pts


def _room_stem(obj) -> str:
    clean = _sanitize_ident(obj.name)
    return clean[5:] if clean.lower().startswith("room_") else clean


def _strip_room_prefix(name: str) -> str:
    clean = _sanitize_ident(name)
    return clean[5:] if clean.lower().startswith("room_") else clean


def _unique_actor_names(actor_objs) -> dict[str, str]:
    """Deterministic unique sanitized actor key per Blender actor object name."""
    used: set[str] = set()
    out: dict[str, str] = {}
    for idx, aobj in enumerate(actor_objs, 1):
        base = _sanitize_ident(aobj.name, f"Actor_{idx}")
        if not base[0].isalpha():
            base = f"A_{base}"
        cand = base[:40]
        suffix = 2
        while cand.casefold() in used:
            cand = f"{base[:36]}_{suffix}"
            suffix += 1
        used.add(cand.casefold())
        out[aobj.name] = cand
    return out


def validate_custom_scene(context) -> list[dict]:
    """Validate Blender scene against Glacier and Open Blood Money hard limits."""
    context.view_layer.update()
    scene = context.scene
    issues: list[dict] = []

    code = _sanitize_code(scene.obm.scene_code)
    if code in _STOCK_SCENE_CODES:
        issues.append({
            "severity": "error",
            "object": "",
            "message": f"Scene code '{code}' conflicts with a stock Blood Money mission. Use a custom code (e.g. BM1, DUST2).",
        })

    visible = [o for o in scene.objects if o.visible_get()]
    starts = [o for o in visible if o.obm.role == "START"]
    exits = [o for o in visible if o.obm.role == "EXIT"]
    targets = [o for o in visible if o.obm.role == "TARGET"]
    rooms = [o for o in visible if o.obm.role == "ROOM"]
    portals = [o for o in visible if o.obm.role == "PORTAL"]
    navs = [o for o in visible if o.obm.role == "NAV"]
    dyn_lights = [o for o in visible if o.obm.role == "LIGHT" and o.obm.light_dynamic]
    triggers_objs = [o for o in visible if o.obm.role == "TRIGGER"]
    sounds = [o for o in visible if o.obm.role == "SOUND"]
    cameras = [o for o in visible if o.obm.role == "CAMERA"]

    if not starts:
        issues.append({"severity": "error", "object": "", "message": "Missing Player Start (47). Place a START marker."})
    elif len(starts) > 1:
        issues.append({"severity": "warning", "object": starts[1].name, "message": f"Multiple START markers ({len(starts)}); using {starts[0].name}."})
    if not exits:
        issues.append({"severity": "error", "object": "", "message": "Missing Mission Exit. Place an EXIT marker."})
    if not targets:
        issues.append({"severity": "error", "object": "", "message": "At least 1 TARGET is required for a custom contract."})
    if len(targets) > 4:
        issues.append({"severity": "error", "object": targets[4].name, "message": f"Custom briefing supports at most 4 targets (found {len(targets)})."})
    if not rooms:
        issues.append({"severity": "error", "object": "", "message": "At least 1 ROOM volume is required (or run Prepare External Map)."})
    if not navs:
        issues.append({"severity": "error", "object": "", "message": "No NAV (Pathfinder4) mesh found. Run Auto-Generate Walkable Navmesh."})
    if len(dyn_lights) > 16:
        issues.append({"severity": "error", "object": dyn_lights[16].name, "message": f"At most 16 dynamic Lua lights allowed (found {len(dyn_lights)})."})
    if len(triggers_objs) > 32:
        issues.append({"severity": "error", "object": triggers_objs[32].name, "message": f"At most 32 custom prompts/triggers allowed (found {len(triggers_objs)})."})

    # Unique room stems & valid portal endpoints
    room_stems: set[str] = set()
    for r in rooms:
        stem = _room_stem(r)
        if stem in room_stems:
            issues.append({"severity": "error", "object": r.name, "message": f"Duplicate sanitized room name 'room_{stem}'. Rename {r.name}."})
        room_stems.add(stem)

    for p in portals:
        ra = _strip_room_prefix(p.obm.portal_room_a) if p.obm.portal_room_a else ""
        rb = _strip_room_prefix(p.obm.portal_room_b) if p.obm.portal_room_b else ""
        if ra and rb:
            if ra not in room_stems or rb not in room_stems:
                issues.append({
                    "severity": "error",
                    "object": p.name,
                    "message": f"Portal {p.name} references unknown room(s) '{ra}', '{rb}' (available: {sorted(room_stems)}).",
                })

    # Check total objectives (targets + exit + objective triggers <= 8)
    extra_objs = [t for t in triggers_objs if t.obm.trigger_effect in ("optional", "required")]
    total_objs = len(targets) + (1 if exits else 0) + len(extra_objs)
    if total_objs > 8:
        issues.append({"severity": "error", "object": "", "message": f"Glacier supports at most 8 objectives total (found {total_objs})."})

    # Validate trigger links
    for t in triggers_objs:
        eff = _TRIGGER_EFFECT_MAP.get(t.obm.trigger_effect, "info")
        linked = t.obm.linked_target
        if eff == "light_toggle":
            if linked is None or linked.obm.role != "LIGHT" or not linked.obm.light_dynamic or not linked.visible_get():
                issues.append({"severity": "error", "object": t.name, "message": f"Trigger {t.name} (Toggle Light) must link to a visible Dynamic Light."})
        elif eff == "unlock":
            if linked is None or not linked.visible_get():
                issues.append({"severity": "error", "object": t.name, "message": f"Trigger {t.name} (Unlock Door) requires a linked door object."})

    # Validate sound WAV paths & autoplay cameras
    for s in sounds:
        if s.obm.sound_preset == "wav":
            wav = repo_bridge._resolve_blender_path(s.obm.sound_wav)
            if wav is None or not wav.is_file():
                issues.append({"severity": "error", "object": s.name, "message": f"Sound {s.name} is set to Custom WAV but file was not found."})

    autoplay_cams = [c for c in cameras if c.obm.camera_autoplay]
    if len(autoplay_cams) > 1:
        issues.append({"severity": "error", "object": autoplay_cams[1].name, "message": "Only one CAMERA can have 'Play at Mission Start' enabled."})

    # Check texture budget
    budget = external_wizard.update_budget_cache(context)
    if not budget["texture_budget_ok"]:
        issues.append({"severity": "error", "object": "", "message": f"Too many unique textures ({budget['images']}; Glacier limit is <2048)."})

    # Check patrol curves
    for obj in visible:
        if obj.obm.role not in ("GUARD", "WORKER", "TARGET"):
            continue
        if obj.obm.patrol_curve is not None:
            pts = extract_patrol_points(obj)
            if not pts:
                issues.append({"severity": "warning", "object": obj.name, "message": f"{obj.name}'s patrol curve has no waypoints beyond start."})
            elif len(pts) > 64:
                issues.append({"severity": "error", "object": obj.name, "message": f"{obj.name} has {len(pts)} patrol points (max 64)."})

    scene.obm.diagnostics_json = json.dumps(issues)
    return issues


def _find_enclosing_room_name(point_g: tuple[float, float, float], room_boxes: list[tuple[str, tuple, tuple]]) -> str:
    """Return the smallest room stem enclosing Glacier point (x, y, z), or ''."""
    best_vol = None
    best_name = ""
    px, py, pz = point_g
    for rname, lo, hi in room_boxes:
        if lo[0] <= px <= hi[0] and lo[1] <= py <= hi[1] and lo[2] <= pz <= hi[2]:
            vol = max(1.0, (hi[0] - lo[0]) * (hi[1] - lo[1]) * (hi[2] - lo[2]))
            if best_vol is None or vol < best_vol:
                best_vol = vol
                best_name = rname
    return best_name


def _build_runtime_project_dict(context, include_custom_actors: bool = True) -> dict:
    """Convert Blender scene stealth sandbox, pickups, triggers, lights, sounds, cameras, and rules into the editor runtime schema."""
    from tools.port.editor import sound as sound_mod

    context.view_layer.update()
    scene = context.scene
    obm_s = scene.obm
    objects = []
    audio_sources: dict[str, str] = {}

    visible = [o for o in scene.objects if o.visible_get()]
    custom_actor_objs = [o for o in visible if o.obm.role in ("GUARD", "WORKER", "TARGET")]
    actor_key_map = _unique_actor_names(custom_actor_objs)

    def base_item(obj, kind: str) -> dict:
        gx, gy, gz = coords.blender_to_glacier(obj.matrix_world.translation)
        yaw = coords.marker_yaw_from_object(obj)
        return {
            "id": _stable_id(obj.name),
            "name": obj.name[:64],
            "kind": kind,
            "x": round(gx, 2),
            "y": round(gy, 2),
            "z": round(gz, 2),
            "yaw": yaw,
        }

    default_role_for_kind = {"GUARD": "guard", "WORKER": "civilian", "TARGET": "target"}

    for obj in visible:
        role = obj.obm.role
        if role == "ROOM":
            lo, hi = _world_aabb_glacier(obj)
            it = base_item(obj, "Room")
            it.update(
                x=round((lo[0] + hi[0]) * 0.5, 2),
                y=round(lo[1], 2),
                z=round((lo[2] + hi[2]) * 0.5, 2),
                length=max(200.0, min(50000.0, round(hi[0] - lo[0], 1))),
                width=max(200.0, min(50000.0, round(hi[2] - lo[2], 1))),
                height=max(210.0, min(50000.0, round(hi[1] - lo[1], 1))),
                yaw=0.0,
                material="Limestone",
                zone=obj.obm.room_zone,
                outdoor=bool(obj.obm.room_outdoor),
            )
            objects.append(it)
        elif include_custom_actors and role in ("GUARD", "WORKER", "TARGET"):
            kind = {"GUARD": "Guard", "WORKER": "Worker", "TARGET": "Target"}[role]
            it = base_item(obj, kind)
            it["actorKey"] = actor_key_map[obj.name]
            if obj.obm.actor_role != default_role_for_kind[role]:
                it["role"] = obj.obm.actor_role
            if obj.obm.actor_behavior != "patrol":
                it["behavior"] = obj.obm.actor_behavior
            objects.append(it)
        elif role == "PICKUP":
            it = base_item(obj, "Pickup")
            it["pickup"] = obj.obm.pickup_custom_template.strip() or obj.obm.pickup_template or "Item_Coin_01"
            objects.append(it)
        elif role == "DISGUISE":
            it = base_item(obj, "Disguise")
            outfit = obj.obm.disguise_custom_outfit.strip() or obj.obm.disguise_outfit or "Clothbundles!HMAS_ChileanGuard_01"
            it.update(outfit=outfit, prompt=(obj.obm.disguise_prompt or "Change Disguise")[:90])
            objects.append(it)
        elif role == "CCTV":
            it = base_item(obj, "SecurityCamera")
            it.update(
                yaw=coords.sandbox_yaw_from_object(obj),
                range=max(150.0, min(4000.0, round(obj.obm.cctv_range * 100.0, 1))),
                fov=max(15.0, min(120.0, round(obj.obm.cctv_fov, 1))),
                sweepAngle=max(0.0, min(120.0, round(obj.obm.cctv_sweep, 1))),
                sweepSpeed=max(0.0, min(90.0, round(obj.obm.cctv_speed, 1))),
                alertAction=obj.obm.cctv_alert,
            )
            if obj.obm.linked_target is not None:
                it["recorderId"] = _stable_id(obj.obm.linked_target.name)
            objects.append(it)
        elif role == "CONTAINER":
            it = base_item(obj, "Container")
            it.update(style=obj.obm.container_style, capacity=max(1, min(4, int(obj.obm.container_capacity))))
            objects.append(it)
        elif role == "CLIMBABLE":
            it = base_item(obj, "Climbable")
            it.update(
                yaw=coords.sandbox_yaw_from_object(obj),
                climbType=obj.obm.climb_type,
                height=max(100.0, min(2000.0, round(obj.obm.climb_height * 100.0, 1))),
            )
            objects.append(it)
        elif role == "DEVICE":
            it = base_item(obj, "Device")
            it.update(deviceType=obj.obm.device_type)
            if obj.obm.linked_target is not None:
                linked = obj.obm.linked_target
                if linked.obm.role == "LIGHT":
                    it["targetLightId"] = _stable_id(linked.name)
                elif linked.obm.role == "PS2_DOOR" and linked.obm.ps2_source:
                    it["targetDoorSource"] = linked.obm.ps2_source
                else:
                    it["targetDoorId"] = _stable_id(linked.name)
            objects.append(it)
        elif role == "ACCIDENT":
            it = base_item(obj, "Accident")
            it.update(accidentType=obj.obm.accident_type, radius=max(60.0, min(1200.0, round(obj.obm.accident_radius * 100.0, 1))))
            if obj.obm.linked_target is not None:
                linked = obj.obm.linked_target
                if linked.obm.role in ("GUARD", "WORKER", "TARGET"):
                    it["linkedTargetId"] = _stable_id(linked.name)
                else:
                    it["triggerDeviceId"] = _stable_id(linked.name)
            objects.append(it)
        elif role == "ELEVATOR":
            it = base_item(obj, "Elevator")
            n_floors = max(2, min(12, int(obj.obm.elevator_floors)))
            fh = max(100.0, round(obj.obm.elevator_floor_height * 100.0, 1))
            base_y = it["y"]
            it.update(
                floors=[round(base_y + i * fh, 1) for i in range(n_floors)],
                hasRoofHatch=bool(obj.obm.elevator_roof_hatch),
            )
            objects.append(it)
        elif role == "TRIGGER":
            lo, hi = _world_aabb_glacier(obj)
            it = base_item(obj, "Trigger")
            edge = _TRIGGER_EDGE_MAP.get(obj.obm.trigger_activation, "enter")
            effect = _TRIGGER_EFFECT_MAP.get(obj.obm.trigger_effect, "info")
            freq = "once" if (obj.obm.trigger_once or effect in ("optional", "required", "fail")) else "repeat"
            it.update(
                x=round((lo[0] + hi[0]) * 0.5, 2),
                y=round(lo[1], 2),
                z=round((lo[2] + hi[2]) * 0.5, 2),
                length=max(80.0, min(5000.0, round(hi[0] - lo[0], 1))),
                width=max(80.0, min(5000.0, round(hi[2] - lo[2], 1))),
                height=max(120.0, min(5000.0, round(hi[1] - lo[1], 1))),
                edge=edge,
                effect=effect,
                message=(obj.obm.trigger_message or obj.name)[:180],
                frequency=freq,
            )
            if edge == "use":
                it["prompt"] = (obj.obm.trigger_prompt or obj.name)[:90]
                it["key"] = "E"
            linked = obj.obm.linked_target
            if linked is not None:
                if effect == "light_toggle" and linked.obm.role == "LIGHT":
                    it["lightId"] = _stable_id(linked.name)
                elif effect == "unlock":
                    if linked.obm.role == "PS2_DOOR" and linked.obm.ps2_source:
                        it["doorSource"] = linked.obm.ps2_source
                    else:
                        it["doorId"] = _stable_id(linked.name)
            objects.append(it)
        elif role == "LIGHT" and obj.obm.light_dynamic and obj.type == "LIGHT":
            it = base_item(obj, "Light")
            c = obj.data.color
            cone_deg = 45.0
            yaw_l = 0.0
            pitch_l = 0.0
            if obj.data.type == "SPOT":
                cone_deg = max(5.0, min(85.0, round(math.degrees(obj.data.spot_size) * 0.5, 1)))
                yaw_l, pitch_l = coords.spot_yaw_pitch_from_object(obj)
            it.update(
                lighting="dynamic",
                lamp="spot" if obj.data.type == "SPOT" else "point",
                enabled=bool(obj.obm.light_on_start),
                color=[max(0.0, min(1.0, round(float(c[0]), 3))),
                       max(0.0, min(1.0, round(float(c[1]), 3))),
                       max(0.0, min(1.0, round(float(c[2]), 3)))],
                brightness=max(0.0, min(25.0, round(float(obj.data.energy) / 100.0, 2))),
                range=max(40.0, min(50000.0, round(obj.obm.light_range * 100.0, 1))),
                yaw=yaw_l,
                pitch=pitch_l,
                cone=cone_deg,
            )
            objects.append(it)
        elif role == "SOUND":
            it = base_item(obj, "Sound")
            clip_key = obj.obm.sound_preset if obj.obm.sound_preset in ("hum", "alarm") else "hum"
            clip_label = sound_mod.PRESETS.get(clip_key, "Sound")
            if obj.obm.sound_preset == "wav":
                wav_path = repo_bridge._resolve_blender_path(obj.obm.sound_wav)
                if wav_path is not None and wav_path.is_file():
                    clip_key, b64_wav, _ = sound_mod.import_clip(wav_path)
                    audio_sources[clip_key] = b64_wav
                    clip_label = wav_path.stem[:80]
            it.update(
                clip=clip_key,
                clipName=clip_label,
                spread="room" if obj.obm.sound_ambient else "point",
                volume=max(0.0, min(2.0, round(float(obj.obm.sound_volume), 3))),
                range=max(20.0, min(50000.0, round(obj.obm.sound_range * 100.0, 1))),
                fade=0.5,
                loop=bool(obj.obm.sound_loop),
                enabled=True,
            )
            objects.append(it)
        elif role == "CAMERA":
            it = base_item(obj, "Camera")
            cyaw, cpitch = coords.spot_yaw_pitch_from_object(obj)
            fov_deg = 55.0
            if obj.type == "CAMERA" and obj.data is not None:
                fov_deg = max(15.0, min(125.0, round(math.degrees(obj.data.angle), 1)))
            it.update(
                yaw=cyaw,
                autoplay=bool(obj.obm.camera_autoplay),
                hideHud=bool(obj.obm.camera_hide_hud),
                skippable=bool(obj.obm.camera_skippable),
                keys=[{
                    "x": 0.0,
                    "y": 0.0,
                    "z": 0.0,
                    "pan": 0.0,
                    "tilt": max(-89.9, min(89.9, round(-cpitch, 2))),
                    "fov": fov_deg,
                    "seconds": max(0.5, min(120.0, round(float(obj.obm.camera_duration), 2))),
                    "blend": "smooth",
                }],
            )
            linked = obj.obm.linked_target
            if linked is not None:
                if linked.obm.role == "START":
                    it["track"] = "player"
                elif linked.obm.role in ("GUARD", "WORKER", "TARGET"):
                    it["track"] = _stable_id(linked.name)
            objects.append(it)

    try:
        zone_rules = json.loads(obm_s.zone_rules_json or "{}")
    except Exception:
        zone_rules = {}

    has_fail_rules = bool(obm_s.suit_only or obm_s.no_alarms or obm_s.silent_assassin_only or int(obm_s.time_limit) > 0)
    rules = {
        "timeLimit": max(0, min(7200, int(obm_s.time_limit))),
        "suitOnly": bool(obm_s.suit_only),
        "noAlarms": bool(obm_s.no_alarms),
    }
    if obm_s.silent_assassin_only:
        rules["noWitnesses"] = True
        rules["noBodiesFound"] = True
    if has_fail_rules:
        rules["failOnRuleBreak"] = True

    proj = {
        "version": 2,
        "projectId": _stable_id(f"project:{obm_s.level_title}:{obm_s.scene_code}"),
        "mode": "new-world",
        "mission": obm_s.base_mission,
        "title": (obm_s.level_title or "Custom Contract")[:80],
        "briefing": [obm_s.briefing_text or "Eliminate the marked targets and reach the exit."],
        "intelHints": [h.strip()[:240] for h in (obm_s.intel_hints or "").splitlines() if h.strip()][:12],
        "objects": objects,
        "missionRules": rules,
        "atmosphere": {
            "weather": obm_s.weather,
            "timeOfDay": obm_s.time_of_day,
            "shaderPreset": obm_s.shader_preset,
        },
        "zoneDisguises": zone_rules,
        "customLua": obm_s.custom_lua or "",
    }
    if audio_sources:
        proj["audioSources"] = audio_sources
    return proj


def _write_pause_map_png(path: Path, rooms: list, actors: list, start_pt, exit_pt):
    """Render a clean top-down tactical pause map PNG (256x256) matching the Blender rooms."""
    from tools.port.scene.paint import Canvas

    w, h = 256, 256
    c = Canvas(w, h, (18, 24, 28, 255))
    pts = []
    for r in rooms:
        for corner in r.bound_box:
            p = r.matrix_world @ Vector(corner)
            pts.append((p.x, p.y))
    if not pts:
        pts = [(-10.0, -10.0), (10.0, 10.0)]
    min_x = min(p[0] for p in pts) - 2.0
    max_x = max(p[0] for p in pts) + 2.0
    min_y = min(p[1] for p in pts) - 2.0
    max_y = max(p[1] for p in pts) + 2.0
    span = max(max_x - min_x, max_y - min_y, 1.0)

    def to_px(x, y):
        u = int(20 + (x - min_x) / span * (w - 40))
        v = int(h - 20 - (y - min_y) / span * (h - 40))
        return max(4, min(w - 5, u)), max(4, min(h - 5, v))

    for r in rooms:
        corners = [r.matrix_world @ Vector(co) for co in r.bound_box]
        x0, y0 = to_px(min(p.x for p in corners), max(p.y for p in corners))
        x1, y1 = to_px(max(p.x for p in corners), min(p.y for p in corners))
        c.rect(min(x0, x1), min(y0, y1), max(x0, x1), max(y0, y1), (56, 68, 76, 255))
        c.line(x0, y0, x1, y0, (140, 165, 175, 255), 2)
        c.line(x1, y0, x1, y1, (140, 165, 175, 255), 2)
        c.line(x1, y1, x0, y1, (140, 165, 175, 255), 2)
        c.line(x0, y1, x0, y0, (140, 165, 175, 255), 2)

    if start_pt is not None:
        sx, sy = to_px(start_pt.x, start_pt.y)
        c.ellipse(sx, sy, 5, 5, (50, 220, 110))
    if exit_pt is not None:
        ex, ey = to_px(exit_pt.x, exit_pt.y)
        c.ellipse(ex, ey, 5, 5, (180, 90, 235))
    for a in actors:
        ax, ay = to_px(a.matrix_world.translation.x, a.matrix_world.translation.y)
        col = (230, 60, 60) if a.obm.role == "TARGET" else (240, 175, 50)
        c.ellipse(ax, ay, 4, 4, col)

    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(c.png())


def _export_scene_geometry_glb(context, raw_glb_path: Path, runtime_project: dict, start_override=None):
    """Export visible geometry, rooms, portals, navmesh, collision, and static lights to .glb,
    then inject canonical gltf_level marker nodes (start, exit, actors, routes) and procedural sandbox props.
    """
    from tools.port.editor import gallery, sandbox_meshes
    from tools.port.scene import glb

    context.view_layer.update()
    scene = context.scene
    prev_sel = list(context.selected_objects)
    prev_active = context.view_layer.objects.active
    prev_mode = prev_active.mode if prev_active else "OBJECT"
    ops_create.ensure_object_mode(context)

    vl_names = set(context.view_layer.objects.keys())

    # Select only visible geometry, room volumes, portals, navmeshes, extra collision, and baked lights
    export_objs = []
    for obj in scene.objects:
        if not obj.visible_get() or obj.name == "OBM_Scale_Agent47" or obj.name not in vl_names:
            continue
        role = obj.obm.role
        if obj.type == "MESH" and role in ("NONE", "MESH", "ROOM", "PORTAL", "NAV", "COL"):
            export_objs.append(obj)
        elif obj.type == "LIGHT" and role in ("NONE", "LIGHT") and not obj.obm.light_dynamic:
            export_objs.append(obj)

    # Tag canonical gltf_level node names via custom properties so we never rename user objects.
    # Preserve any pre-existing custom properties on touched objects so export is non-destructive.
    saved_props: list[tuple[bpy.types.Object, str, bool, object]] = []

    def _set_temp_prop(target, key: str, value):
        existed = key in target
        old_val = target[key] if existed else None
        saved_props.append((target, key, existed, old_val))
        target[key] = value

    try:
        used_exp_names: set[str] = set()

        def _unique_exp(name: str) -> str:
            cand = name
            suffix = 2
            while cand.casefold() in used_exp_names:
                cand = f"{name}_{suffix}"
                suffix += 1
            used_exp_names.add(cand.casefold())
            return cand

        for obj in export_objs:
            role = obj.obm.role
            clean = _sanitize_ident(obj.name)
            if role == "ROOM":
                exp_name = _unique_exp(f"room_{_room_stem(obj)}")
            elif role == "PORTAL":
                if obj.obm.portal_room_a and obj.obm.portal_room_b:
                    ra = _strip_room_prefix(obj.obm.portal_room_a)
                    rb = _strip_room_prefix(obj.obm.portal_room_b)
                    exp_name = _unique_exp(f"portal_{ra}_{rb}")
                else:
                    base = clean if clean.lower().startswith("portal_") else f"portal_{clean}"
                    exp_name = _unique_exp(base)
            elif role == "NAV":
                base = clean if clean.lower().startswith("nav_") else f"nav_{clean}"
                exp_name = _unique_exp(base)
            elif role == "COL":
                base = clean if clean.lower().startswith("col_") else f"col_{clean}"
                exp_name = _unique_exp(base)
            elif role == "MESH" and not obj.obm.collide:
                exp_name = _unique_exp(f"nocol_geo_{clean}")
            else:
                exp_name = _unique_exp(f"geo_{clean}")
            _set_temp_prop(obj, "_obm_export_name", exp_name)
            _set_temp_prop(obj, "collide", bool(obj.obm.collide) if role in ("NONE", "MESH") else True)
            if obj.type == "LIGHT" and obj.data.type in ("POINT", "SPOT"):
                _set_temp_prop(obj, "range", float(obj.obm.light_range))

        # Include ancestor parent EMPTY objects so parented hierarchies (e.g. imported glTF/FBX roots)
        # preserve their full world transforms during export_scene.gltf(use_selection=True).
        export_set = set(export_objs)
        parent_empties = set()
        for obj in export_objs:
            cur = obj.parent
            while cur is not None:
                if (
                    cur not in export_set
                    and cur not in parent_empties
                    and cur.type == "EMPTY"
                    and cur.visible_get()
                    and cur.name in vl_names
                ):
                    _set_temp_prop(cur, "_obm_export_name", _unique_exp(f"grp_{_sanitize_ident(cur.name)}"))
                    parent_empties.add(cur)
                cur = cur.parent

        bpy.ops.object.select_all(action="DESELECT")
        for obj in export_objs:
            obj.select_set(True)
        for p in parent_empties:
            p.select_set(True)
        if export_objs:
            context.view_layer.objects.active = export_objs[0]

        # Non-destructively swap any non-PNG textures to packed PNG images for glb.py
        with temporary_png_textures(export_objs):
            bpy.ops.export_scene.gltf(
                filepath=str(raw_glb_path),
                export_format="GLB",
                use_selection=True,
                export_apply=True,
                export_yup=True,
                export_texcoords=True,
                export_normals=True,
                export_vertex_color="ACTIVE",
                export_materials="EXPORT",
                export_image_format="AUTO",
                export_lights=True,
                export_extras=True,
            )
    finally:
        for obj, key, existed, old_val in reversed(saved_props):
            try:
                if existed:
                    obj[key] = old_val
                elif key in obj:
                    del obj[key]
            except ReferenceError:
                pass
        bpy.ops.object.select_all(action="DESELECT")
        for obj in prev_sel:
            if obj.name in vl_names:
                obj.select_set(True)
        if prev_active and prev_active.name in vl_names:
            context.view_layer.objects.active = prev_active
            if prev_mode != "OBJECT":
                try:
                    bpy.ops.object.mode_set(mode=prev_mode)
                except Exception:
                    pass

    # Post-process GLB: apply canonical node names and append Start, Exit, Actors, Routes, and Sandbox meshes
    g = glb.Gltf.load(raw_glb_path)
    writer = gallery.scene_writer(g)
    for node in writer.doc.get("nodes", []):
        extras = node.get("extras") or {}
        if "_obm_export_name" in extras:
            node["name"] = extras.pop("_obm_export_name")

    # Blender's glTF exporter emits KHR_lights_punctual in SI photometric units
    # (683 lm/W: SUN energy * 683 lux, POINT/SPOT energy * 683 / (4*pi) candela).
    # Convert back to Glacier's bake_vertex scale so Blender's natural light energies
    # (SUN ~2-3, POINT ~50-100 W) bake to balanced PS2 vertex brightness (PS2_ONE = 1.0)
    # instead of blowing out to 2.0x overbright white.
    light_scale = float(scene.obm.light_scale)
    khr_lights = writer.doc.get("extensions", {}).get("KHR_lights_punctual", {}).get("lights", [])
    for light in khr_lights:
        raw_i = float(light.get("intensity", 1.0))
        ltype = light.get("type", "point")
        if ltype == "directional":
            blender_energy = raw_i / 683.0
            light["intensity"] = blender_energy * 0.25 * light_scale
        else:
            blender_watts = raw_i / (683.0 / (4.0 * math.pi))
            light["intensity"] = blender_watts

    # Start marker
    start_obj = next((o for o in scene.objects if o.visible_get() and o.obm.role == "START"), None)
    if start_override is not None:
        start_g = list(start_override)
        start_yaw = coords.marker_yaw_from_object(start_obj) if start_obj else 180.0
    else:
        start_g = list(coords.blender_to_glacier(start_obj.matrix_world.translation))
        start_yaw = coords.marker_yaw_from_object(start_obj)
    gallery.set_marker(writer, "start", start_g, start_yaw)

    # Exit marker
    exit_obj = next((o for o in scene.objects if o.visible_get() and o.obm.role == "EXIT"), None)
    exit_g = list(coords.blender_to_glacier(exit_obj.matrix_world.translation))
    exit_yaw = coords.marker_yaw_from_object(exit_obj)
    gallery.set_marker(writer, "object_Exit", exit_g, exit_yaw)
    gallery.set_marker(writer, "object_Quarters", exit_g, exit_yaw)

    # Actors & Routes (canonical names match runtime_project["objects"] actorKey)
    presets = gallery.PRESETS
    target_presets = ("target_don", "target_son", "target_agent")
    targets_meta = []
    actor_objs = [o for o in scene.objects if o.visible_get() and o.obm.role in ("GUARD", "WORKER", "TARGET")]
    actor_names = _unique_actor_names(actor_objs)
    for aobj in actor_objs:
        aname = actor_names[aobj.name]
        apos = list(coords.blender_to_glacier(aobj.matrix_world.translation))
        ayaw = coords.marker_yaw_from_object(aobj)
        tpl_key = aobj.obm.actor_template
        if aobj.obm.role == "TARGET":
            if tpl_key in target_presets:
                preset_name = tpl_key
            else:
                preset_name = target_presets[len(targets_meta) % len(target_presets)]
        elif aobj.obm.role == "WORKER":
            preset_name = "worker"
        else:
            preset_name = presets.get(tpl_key, "guard_patrol")
        extras = {
            "type": preset_name,
            "route": "LOOPING" if aobj.obm.patrol_mode == "loop" else "PINGPONG",
            "run": aobj.obm.patrol_pace == "run",
        }
        gallery.set_marker(writer, f"actor_{aname}", apos, ayaw, extras)

        pts = extract_patrol_points(aobj)
        try:
            stop_actions = json.loads(aobj.obm.patrol_stop_actions_json or "{}")
        except Exception:
            stop_actions = {}
        for idx0, rpos in enumerate(pts):
            ridx = idx0 + 1
            act = stop_actions.get(str(idx0))
            gallery.set_marker(
                writer,
                f"route_{aname}_{ridx}",
                list(rpos),
                act.get("yaw", ayaw) if isinstance(act, dict) else ayaw,
                {"stop_action": act} if isinstance(act, dict) else None,
            )

        if aobj.obm.role == "TARGET":
            targets_meta.append({
                "actor": aname,
                "preset": preset_name,
                "who": aobj.name,
                "objective": aobj.obm.objective_title or f"Eliminate {aobj.name}",
                "detail": aobj.obm.objective_detail or f"Eliminate {aobj.name}.",
            })

    # Procedural 3D meshes for stealth sandbox items (Disguise, CCTV, Container, Climbable, Device, Accident, Elevator)
    from tools.port.editor import sandbox
    if any(it["kind"] in sandbox.SANDBOX_KINDS for it in runtime_project["objects"]):
        mats = {}
        sandbox_meshes.add_gltf_sandbox_meshes(writer, runtime_project, mats)

    writer.write(raw_glb_path)
    return targets_meta, start_obj, exit_obj, actor_objs


def _sound_room_map(runtime_project: dict, rooms: list) -> dict[str, str]:
    """Map each Sound emitter id to the stem of its enclosing (or nearest) Blender ROOM."""
    from tools.port.editor import sound

    emitters = sound.emitters(runtime_project)
    if not emitters or not rooms:
        return {}
    room_bounds = [(_room_stem(r), *_world_aabb_glacier(r)) for r in rooms]
    out: dict[str, str] = {}
    for item in emitters:
        sx, sy, sz = float(item["x"]), float(item["y"]), float(item["z"])
        found = ""
        for stem, lo, hi in room_bounds:
            if lo[0] <= sx <= hi[0] and lo[1] - 20.0 <= sy <= hi[1] + 20.0 and lo[2] <= sz <= hi[2]:
                found = stem
                break
        if not found:
            found = min(
                room_bounds,
                key=lambda rb: (
                    ((rb[1][0] + rb[2][0]) * 0.5 - sx) ** 2
                    + ((rb[1][1] + rb[2][1]) * 0.5 - sy) ** 2
                    + ((rb[1][2] + rb[2][2]) * 0.5 - sz) ** 2
                ),
            )[0]
        if found:
            out[item["id"]] = found
    return out


def export_custom_recipe(context, recipe_dir: Path, start_override=None, allow_overwrite: bool = False) -> dict:
    """Export the active Blender scene into a self-contained Open Blood Money level recipe folder."""
    repo_bridge.ensure_sys_path(context)
    from tools.port.editor import gallery, mission_logic, sound, triggers
    from tools.port.scene.examples.gallery_contract import make_recipe

    issues = validate_custom_scene(context)
    errors = [i for i in issues if i["severity"] == "error"]
    if errors:
        raise ValueError("; ".join(e["message"] for e in errors[:4]))

    recipe_dir = Path(recipe_dir)
    if recipe_dir.exists() and not allow_overwrite:
        raise ValueError(f"Destination already exists: {recipe_dir}. Choose a new folder name or empty location.")

    scene = context.scene
    obm_s = scene.obm
    code = _sanitize_code(obm_s.scene_code)
    level_id = _sanitize_ident(obm_s.level_title or "custom_level").lower()
    mod_id = f"openblood.{level_id}"

    recipe_dir.parent.mkdir(parents=True, exist_ok=True)
    staging = recipe_dir.parent / f".{recipe_dir.name}.staging-{os.getpid()}"
    if staging.exists():
        shutil.rmtree(staging)
    staging.mkdir(parents=True, exist_ok=True)

    try:
        # Seed standard briefing portraits, newspaper art, and sounds from make_recipe (zero disc data!)
        make_recipe.main([staging])
        level_dir = staging / "levels" / level_id
        (staging / "levels" / make_recipe.LEVEL).rename(level_dir)

        recipe = gallery.read_recipe()
        runtime_project = _build_runtime_project_dict(context, include_custom_actors=True)
        model_path = level_dir / recipe["model"]

        targets_meta, start_obj, exit_obj, actor_objs = _export_scene_geometry_glb(
            context, model_path, runtime_project, start_override=start_override
        )

        # Top-down pause map
        rooms = [o for o in scene.objects if o.visible_get() and o.obm.role == "ROOM"]
        _write_pause_map_png(
            level_dir / recipe["map"]["image"],
            rooms,
            actor_objs,
            start_obj.matrix_world.translation if start_obj else None,
            exit_obj.matrix_world.translation if exit_obj else None,
        )

        # Populate level.json recipe
        stock_target_photos = list(recipe["mission"]["targets"])
        new_targets = []
        for idx, tm in enumerate(targets_meta):
            base_t = dict(stock_target_photos[idx % len(stock_target_photos)])
            base_t.update(actor=tm["actor"], who=tm["who"], objective=tm["objective"], detail=tm["detail"])
            new_targets.append(base_t)

        sound_rows = sound.write_clips(runtime_project, level_dir / "sounds")
        sound_rooms = _sound_room_map(runtime_project, rooms)

        recipe["id"] = level_id
        recipe["scene_code"] = code
        recipe["base"] = obm_s.base_mission
        recipe["title"] = obm_s.level_title or "Custom Contract"
        recipe["start_from"] = "start"
        recipe["ambient"] = [round(c, 3) for c in obm_s.default_ambient]
        recipe["light_scale"] = float(obm_s.light_scale)
        recipe["objects"] = [o for o in recipe.get("objects", []) if o.get("name") in ("Quarters", "Exit", "ExitList")]
        recipe["map"]["title"] = recipe["title"]
        recipe["mission"]["sounds"] = sound_rows
        recipe["mission"]["briefing"] = [obm_s.briefing_text or "Eliminate the marked targets and reach the exit."]
        recipe["mission"]["location"] = {
            "brief": recipe["title"],
            "detail": "Built in Open Blood Money Blender Editor.",
            "time": obm_s.time_of_day.title(),
        }
        recipe["mission"]["hints"] = runtime_project["intelHints"] or ["Check the pause map for targets and exits."]
        recipe["mission"]["targets"] = new_targets
        if exit_obj is not None:
            recipe["mission"]["exit_objective"].update(
                who=exit_obj.name,
                objective=exit_obj.obm.objective_title or "Escape",
                detail=exit_obj.obm.objective_detail or "Reach the exit.",
            )

        # Extra objectives from triggers
        extra_goals = triggers.objective_rows(runtime_project)
        if extra_goals:
            recipe["mission"]["extra_objectives"] = extra_goals

        first = new_targets[0]
        recipe["news"]["mission_data"].update(
            location=recipe["title"],
            innocent="civilian",
            innocents="civilians",
            target1_picture_text=first["who"],
            target1_background=[first["detail"]],
        )

        # Write mission.lua: base objective logic + triggers + pickups + sandbox + dynamic lights + sounds + cameras
        script_path = level_dir / recipe["mission"]["script"]
        target_names = [t["actor"] for t in new_targets]
        mission_logic.write_logic(
            script_path,
            target_names,
            False,
            extra_goals,
            any(g["type"] == "R" for g in extra_goals),
        )

        if triggers.needs_script(runtime_project):
            for item in triggers.volumes(runtime_project):
                if item.get("effect") == "fail":
                    recipe["mission"].setdefault("strings", {})[triggers.failure_key(runtime_project, item)] = item["message"]
            with script_path.open("ab") as fh:
                fh.write(
                    b"\n"
                    + triggers.trigger_script(runtime_project, bool(extra_goals), level_id, rooms=sound_rooms).encode("utf-8")
                    + b"\n"
                )

        (level_dir / "level.json").write_bytes((json.dumps(recipe, indent=2, ensure_ascii=False) + "\n").encode("utf-8"))

        manifest_path = staging / "mod.json"
        manifest = json.loads(manifest_path.read_bytes())
        manifest.update(id=mod_id, name=recipe["title"], description=recipe["mission"]["briefing"][0])
        manifest["levels"][0].update(
            id=level_id,
            title=recipe["title"],
            scene_code=code,
            base_scene=f"{code}/{code}_main",
            mission_slot=recipe["base"],
            recipe=f"levels/{level_id}/level.json",
            briefing=recipe["mission"]["briefing"][0],
        )
        manifest_path.write_bytes((json.dumps(manifest, indent=2, ensure_ascii=False) + "\n").encode("utf-8"))

        _swap_dir_atomically(staging, recipe_dir)
    except Exception:
        if staging.exists():
            shutil.rmtree(staging, ignore_errors=True)
        raise

    return {"mod_id": mod_id, "level_id": level_id, "scene_code": code, "recipe_dir": recipe_dir}


def build_custom_mod(context, out_dir: Path, iso: Path, start_override=None) -> dict:
    """Compile the active Blender scene into a playable Open Blood Money mod folder."""
    repo_bridge.ensure_sys_path(context)
    from tools.port.scene import build_level

    out_dir = Path(out_dir)
    out_dir.parent.mkdir(parents=True, exist_ok=True)
    staging = out_dir.parent / f".{out_dir.name}.staging-{os.getpid()}"
    if staging.exists():
        shutil.rmtree(staging)

    try:
        with tempfile.TemporaryDirectory(prefix="obm-blender-recipe-") as tmp:
            recipe_dir = Path(tmp) / "recipe"
            meta = export_custom_recipe(context, recipe_dir, start_override=start_override, allow_overwrite=True)
            staging.mkdir(parents=True, exist_ok=True)
            logs: list[str] = []
            build_level.build(recipe_dir, iso, staging, logs)
            # Strip build-time recipe pointer so launcher loads the compiled scenes directly
            manifest_path = staging / "mod.json"
            manifest = json.loads(manifest_path.read_bytes())
            if manifest.get("levels"):
                manifest["levels"][0].pop("recipe", None)
            manifest_path.write_bytes((json.dumps(manifest, indent=2, ensure_ascii=False) + "\n").encode("utf-8"))
        _swap_dir_atomically(staging, out_dir)
    except Exception:
        if staging.exists():
            shutil.rmtree(staging, ignore_errors=True)
        raise

    meta["out_dir"] = out_dir
    meta["logs"] = logs
    return meta


class OBM_OT_validate_scene(bpy.types.Operator):
    bl_idname = "obm.validate_scene"
    bl_label = "Validate Level"
    bl_description = "Check the Blender scene for missing spawns/targets/exits/navmesh and Glacier engine caps"

    def execute(self, context):
        from . import builder_campaign

        if context.scene.obm.mode == "CAMPAIGN":
            issues = builder_campaign.validate_campaign_scene(context)
        else:
            issues = validate_custom_scene(context)
        errs = sum(1 for i in issues if i["severity"] == "error")
        warns = sum(1 for i in issues if i["severity"] == "warning")
        if errs:
            msg = f"Validation failed: {errs} error(s), {warns} warning(s)"
            context.scene.obm.last_status = msg
            self.report({"ERROR"}, msg)
        elif warns:
            msg = f"Validation passed with {warns} warning(s)"
            context.scene.obm.last_status = msg
            self.report({"WARNING"}, msg)
        else:
            msg = "Validation passed — ready to build & playtest!"
            context.scene.obm.last_status = msg
            self.report({"INFO"}, msg)
        return {"FINISHED"}


class OBM_OT_export_recipe(bpy.types.Operator):
    bl_idname = "obm.export_recipe"
    bl_label = "Export Shareable Recipe"
    bl_description = "Export an editable level recipe folder (model.glb, level.json, mission.lua — zero disc data)"

    directory: bpy.props.StringProperty(subtype="DIR_PATH")

    def invoke(self, context, event):
        context.window_manager.fileselect_add(self)
        return {"RUNNING_MODAL"}

    def execute(self, context):
        base_dir = repo_bridge._resolve_blender_path(self.directory)
        if base_dir is None:
            self.report({"ERROR"}, "Choose an output directory first.")
            return {"CANCELLED"}
        target = base_dir / _sanitize_ident(context.scene.obm.level_title or "recipe").lower()
        try:
            meta = export_custom_recipe(context, target, allow_overwrite=False)
            context.scene.obm.last_status = f"Exported recipe to {meta['recipe_dir']}"
            self.report({"INFO"}, context.scene.obm.last_status)
            return {"FINISHED"}
        except Exception as exc:
            self.report({"ERROR"}, str(exc))
            return {"CANCELLED"}


class OBM_OT_build_and_playtest(bpy.types.Operator):
    bl_idname = "obm.build_and_playtest"
    bl_label = "Playtest in Open Blood Money"
    bl_description = "Build the level from Blender and launch Open Blood Money in an isolated playtest profile"

    from_cursor: bpy.props.BoolProperty(name="Play From 3D Cursor", default=False)
    build_only: bpy.props.BoolProperty(name="Build Only (Do Not Launch)", default=False)

    def execute(self, context):
        from . import builder_campaign

        scene = context.scene
        try:
            iso = repo_bridge.resolve_iso(context)
            broot = repo_bridge.build_root(context)
            mods_dir = broot / "mods"
            mods_dir.mkdir(parents=True, exist_ok=True)
            start_override = coords.blender_to_glacier(scene.cursor.location) if self.from_cursor else None

            if scene.obm.mode == "CAMPAIGN":
                mod_dir = mods_dir / f"blender_campaign_{scene.obm.mission_code.lower()}"
                meta = builder_campaign.build_campaign_mod(context, mod_dir, iso, start_override=start_override)
            else:
                slug = _sanitize_ident(scene.obm.level_title or "custom").lower()
                mod_dir = mods_dir / slug
                meta = build_custom_mod(context, mod_dir, iso, start_override=start_override)

            scene.obm.last_build_dir = str(mod_dir)
            if self.build_only:
                scene.obm.last_status = f"Built playable mod at {mod_dir}"
                self.report({"INFO"}, scene.obm.last_status)
                return {"FINISHED"}

            game_exe = repo_bridge.resolve_game_exe(context)
            user_dir = broot / "playtest-user"
            slot = meta.get("mission_slot", 13)
            repo_bridge.launch_playtest(game_exe, iso, mod_dir, meta["mod_id"], user_dir, mission_slot=slot)
            scene.obm.last_status = f"Launched Open Blood Money ({meta['mod_id']})"
            self.report({"INFO"}, scene.obm.last_status)
            return {"FINISHED"}
        except Exception as exc:
            scene.obm.last_status = f"Build error: {exc}"
            self.report({"ERROR"}, str(exc))
            return {"CANCELLED"}


CLASSES = (
    OBM_OT_validate_scene,
    OBM_OT_export_recipe,
    OBM_OT_build_and_playtest,
)


def register():
    for cls in CLASSES:
        bpy.utils.register_class(cls)


def unregister():
    for cls in reversed(CLASSES):
        bpy.utils.unregister_class(cls)
