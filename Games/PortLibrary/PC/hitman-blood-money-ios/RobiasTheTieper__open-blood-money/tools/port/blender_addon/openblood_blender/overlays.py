"""Live 3D Viewport GPU overlays & Timeline stealth dry-run preview."""

from __future__ import annotations

import math
import bpy
from mathutils import Vector

from . import coords

_DRAW_HANDLE = None


def _draw_overlays():
    import gpu
    from gpu_extras.batch import batch_for_shader

    context = bpy.context
    if context is None or context.scene is None:
        return
    obm_s = context.scene.obm
    if not obm_s.show_overlays:
        return

    fps = max(1.0, float(context.scene.render.fps))
    t_sec = float(context.scene.frame_current) / fps

    try:
        shader = gpu.shader.from_builtin("UNIFORM_COLOR")
    except Exception:
        return

    cone_lines = []
    cone_tris = []
    link_lines = []
    ghost_lines = []

    show_cctv = bool(obm_s.show_cctv_cones)
    show_links = bool(obm_s.show_links)
    show_patrols = bool(obm_s.show_patrols)
    if not (show_cctv or show_links or show_patrols):
        return

    for obj in context.scene.objects:
        if not obj.visible_get():
            continue
        obm = obj.obm
        role = obm.role

        # 1. Sweeping CCTV vision cones matching sandbox.lua (fx=cos, fz=sin, pitch=25 deg, phase+=dt*speed*0.05)
        if show_cctv and role == "CCTV":
            origin = obj.matrix_world.translation
            base_yaw = coords.sandbox_yaw_from_object(obj)
            sweep = max(0.0, min(120.0, float(obm.cctv_sweep)))
            speed = max(0.0, min(90.0, float(obm.cctv_speed)))
            offset = sweep * math.sin(t_sec * speed * 0.05) if sweep > 0.1 else 0.0
            yaw = base_yaw + offset
            half_fov = max(7.5, min(60.0, float(obm.cctv_fov) * 0.5))
            rng = max(1.5, min(40.0, float(obm.cctv_range)))
            pitch_rad = math.radians(25.0)
            cos_p = math.cos(pitch_rad)
            sin_p = math.sin(pitch_rad)

            steps = 8
            arc_pts = []
            for i in range(steps + 1):
                a = yaw - half_fov + (2.0 * half_fov * i / steps)
                fx, fy, _ = coords.sandbox_blender_forward_from_yaw(a)
                arc_pts.append(
                    Vector((
                        origin.x + fx * cos_p * rng,
                        origin.y + fy * cos_p * rng,
                        origin.z - sin_p * rng,
                    ))
                )

            for i in range(steps):
                cone_tris.extend([origin, arc_pts[i], arc_pts[i + 1]])
                cone_lines.extend([arc_pts[i], arc_pts[i + 1]])
            cone_lines.extend([origin, arc_pts[0], origin, arc_pts[-1]])

        # 2. Trigger & Device link lines
        if show_links and obm.linked_target is not None:
            target = obm.linked_target
            if target.name in bpy.data.objects:
                p0 = obj.matrix_world.translation + Vector((0.0, 0.0, 0.4))
                p1 = target.matrix_world.translation + Vector((0.0, 0.0, 0.4))
                link_lines.extend([p0, p1])

        # 3. Patrol timeline ghost positions (supports both POLY/NURBS and BEZIER splines)
        if show_patrols and role in ("GUARD", "WORKER", "TARGET", "PS2_GUARD"):
            curve = obm.patrol_curve
            if curve is None or curve.type != "CURVE" or not curve.data.splines:
                continue
            spline = curve.data.splines[0]
            mw = curve.matrix_world
            if spline.type == "BEZIER":
                pts = [mw @ p.co for p in spline.bezier_points]
            else:
                pts = [mw @ Vector((p.co.x, p.co.y, p.co.z)) for p in spline.points]
            if len(pts) < 2:
                continue
            speed_mps = 3.2 if obm.patrol_pace == "run" else 1.45
            segs = list(pts)
            if obm.patrol_mode == "loop":
                segs.append(pts[0])
            else:
                segs.extend(reversed(pts[:-1]))
            total_len = sum((segs[i + 1] - segs[i]).length for i in range(len(segs) - 1))
            if total_len < 0.01:
                continue
            dist = (t_sec * speed_mps) % total_len
            pos = segs[0]
            for i in range(len(segs) - 1):
                seg_len = (segs[i + 1] - segs[i]).length
                if dist <= seg_len and seg_len > 1e-5:
                    pos = segs[i].lerp(segs[i + 1], dist / seg_len)
                    break
                dist -= seg_len
            ghost_lines.extend([pos, pos + Vector((0.0, 0.0, 1.85))])
            ghost_lines.extend([pos + Vector((-0.3, 0.0, 0.9)), pos + Vector((0.3, 0.0, 0.9))])
            ghost_lines.extend([pos + Vector((0.0, -0.3, 0.9)), pos + Vector((0.0, 0.3, 0.9))])

    if not (cone_tris or cone_lines or link_lines or ghost_lines):
        return

    prev_blend = gpu.state.blend_get()
    prev_width = gpu.state.line_width_get()
    try:
        gpu.state.blend_set("ALPHA")
        gpu.state.line_width_set(2.0)

        if cone_tris:
            shader.bind()
            shader.uniform_float("color", (0.95, 0.18, 0.38, 0.18))
            batch_for_shader(shader, "TRIS", {"pos": cone_tris}).draw(shader)
        if cone_lines:
            shader.bind()
            shader.uniform_float("color", (1.0, 0.32, 0.52, 0.85))
            batch_for_shader(shader, "LINES", {"pos": cone_lines}).draw(shader)
        if link_lines:
            shader.bind()
            shader.uniform_float("color", (0.20, 0.90, 0.98, 0.85))
            batch_for_shader(shader, "LINES", {"pos": link_lines}).draw(shader)
        if ghost_lines:
            shader.bind()
            shader.uniform_float("color", (1.0, 0.85, 0.15, 0.95))
            batch_for_shader(shader, "LINES", {"pos": ghost_lines}).draw(shader)
    finally:
        gpu.state.line_width_set(prev_width)
        gpu.state.blend_set(prev_blend)


def register():
    global _DRAW_HANDLE
    if bpy.app.background:
        return
    if _DRAW_HANDLE is None:
        _DRAW_HANDLE = bpy.types.SpaceView3D.draw_handler_add(_draw_overlays, (), "WINDOW", "POST_VIEW")


def unregister():
    global _DRAW_HANDLE
    if _DRAW_HANDLE is not None:
        bpy.types.SpaceView3D.draw_handler_remove(_DRAW_HANDLE, "WINDOW")
        _DRAW_HANDLE = None
