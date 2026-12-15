"""Open Blood Money sidebar sidebar UI in Blender's 3D Viewport."""

from __future__ import annotations

import json
import bpy

from . import ops_create


class OBM_OT_select_diagnostic_object(bpy.types.Operator):
    bl_idname = "obm.select_diagnostic_object"
    bl_label = "Select Issue Object"
    bl_description = "Select and focus the object referenced by this diagnostic issue"

    object_name: bpy.props.StringProperty()

    def execute(self, context):
        obj = context.scene.objects.get(self.object_name) or bpy.data.objects.get(self.object_name)
        if obj is None or obj.name not in context.view_layer.objects:
            self.report({"WARNING"}, f"Object '{self.object_name}' is not in the active view layer.")
            return {"CANCELLED"}
        ops_create.select_only(context, obj)
        return {"FINISHED"}


class OBM_PT_main(bpy.types.Panel):
    bl_label = "Open Blood Money"
    bl_idname = "OBM_PT_main"
    bl_space_type = "VIEW_3D"
    bl_region_type = "UI"
    bl_category = "Open Blood Money"

    def draw(self, context):
        layout = self.layout
        obm_s = context.scene.obm

        col = layout.column(align=True)
        col.prop(obm_s, "mode", text="")

        if obm_s.mode == "CAMPAIGN":
            box = layout.box()
            box.label(text="PS2 Campaign Mission", icon="FILE_3D")
            box.prop(obm_s, "mission_code", text="")
            box.operator("obm.import_ps2_mission", icon="IMPORT")
            if obm_s.ps2_imported_mission and obm_s.ps2_imported_mission != obm_s.mission_code:
                box.label(
                    text=f"Scene imported from {obm_s.ps2_imported_mission} (re-import for {obm_s.mission_code})",
                    icon="ERROR",
                )
        else:
            box = layout.box()
            box.label(text="Custom Mission / Ported Map", icon="WORLD")
            box.prop(obm_s, "level_title")
            row = box.row(align=True)
            row.prop(obm_s, "scene_code")
            row.prop(obm_s, "base_mission", text="")
            box.operator("obm.new_empty_level", icon="ADD")

        # Build & Playtest controls
        play_box = layout.box()
        play_box.label(text="Build & Playtest", icon="PLAY")
        row = play_box.row(align=True)
        row.scale_y = 1.35
        op = row.operator("obm.build_and_playtest", text="Build & Playtest", icon="PLAY")
        op.from_cursor = False
        op.build_only = False

        row2 = play_box.row(align=True)
        op_cur = row2.operator("obm.build_and_playtest", text="Play From Cursor", icon="PIVOT_CURSOR")
        op_cur.from_cursor = True
        op_cur.build_only = False
        op_bld = row2.operator("obm.build_and_playtest", text="Build Only", icon="PACKAGE")
        op_bld.from_cursor = False
        op_bld.build_only = True

        row3 = play_box.row(align=True)
        row3.operator("obm.validate_scene", icon="CHECKMARK")
        if obm_s.mode == "CUSTOM":
            row3.operator("obm.export_recipe", text="Export Recipe", icon="EXPORT")

        if obm_s.last_status:
            layout.label(text=obm_s.last_status, icon="INFO")


class OBM_PT_create(bpy.types.Panel):
    bl_label = "Create & Place"
    bl_idname = "OBM_PT_create"
    bl_space_type = "VIEW_3D"
    bl_region_type = "UI"
    bl_category = "Open Blood Money"
    bl_parent_id = "OBM_PT_main"

    def draw(self, context):
        layout = self.layout
        obm_s = context.scene.obm

        if obm_s.mode == "CUSTOM":
            box = layout.box()
            box.label(text="Architecture", icon="HOME")
            row = box.row(align=True)
            row.operator("obm.add_room", text="Room", icon="MESH_CUBE")
            row.operator("obm.stack_story", text="Stack Above", icon="SORT_DESC")
            row = box.row(align=True)
            row.operator("obm.add_stairs", text="Stairs / Ramp", icon="MOD_ARRAY")
            row.operator("obm.add_portal", text="Portal", icon="MESH_PLANE")

        box = layout.box()
        box.label(text="Actors & Patrols", icon="ARMATURE_DATA")
        grid = box.grid_flow(columns=2, align=True)
        actor_buttons = (
            (("START", "47 Start"), ("EXIT", "Exit"), ("TARGET", "Target"), ("GUARD", "Guard"), ("WORKER", "Civilian"))
            if obm_s.mode == "CUSTOM"
            else (("GUARD", "Add Guard"), ("WORKER", "Add Civilian"))
        )
        for role, label in actor_buttons:
            op = grid.operator("obm.add_entity", text=label)
            op.role = role
        row = box.row(align=True)
        row.operator("obm.create_patrol_curve", text="Patrol Spline", icon="CURVE_PATH")
        row.operator("obm.snap_patrol_to_floor", text="Snap Floor", icon="SNAP_ON")

        box = layout.box()
        row_h = box.row()
        row_h.label(text="Weapons, Pickups & Stealth", icon="TOOL_SETTINGS")
        row_h.operator("obm.refresh_catalog", text="", icon="FILE_REFRESH")
        grid = box.grid_flow(columns=2, align=True)
        for role, label in (
            ("PICKUP", "Weapon/Item"),
            ("DISGUISE", "Disguise"),
            ("CCTV", "CCTV Cam"),
            ("CONTAINER", "Container"),
            ("CLIMBABLE", "Climbable"),
            ("DEVICE", "Device"),
            ("ACCIDENT", "Accident"),
            ("ELEVATOR", "Elevator"),
        ):
            op = grid.operator("obm.add_entity", text=label)
            op.role = role

        box = layout.box()
        box.label(text="Logic, Lights & Media", icon="LIGHT")
        grid = box.grid_flow(columns=2, align=True)
        for role, label in (("TRIGGER", "Trigger"), ("LIGHT", "Light"), ("SOUND", "Sound"), ("CAMERA", "Camera")):
            op = grid.operator("obm.add_entity", text=label)
            op.role = role


class OBM_PT_inspector(bpy.types.Panel):
    bl_label = "Selected Object"
    bl_idname = "OBM_PT_inspector"
    bl_space_type = "VIEW_3D"
    bl_region_type = "UI"
    bl_category = "Open Blood Money"
    bl_parent_id = "OBM_PT_main"

    def draw(self, context):
        layout = self.layout
        obj = context.active_object
        if obj is None:
            layout.label(text="Select an object to inspect")
            return

        obm = obj.obm
        layout.label(text=f"{obj.name}", icon="OBJECT_DATA")
        layout.prop(obm, "role")
        role = obm.role

        if role in ("NONE", "MESH"):
            layout.prop(obm, "collide")
        elif role == "ROOM":
            layout.prop(obm, "room_zone")
            layout.prop(obm, "room_outdoor")
            layout.operator("obm.stack_story", icon="SORT_DESC")
        elif role == "PORTAL":
            layout.prop(obm, "portal_room_a")
            layout.prop(obm, "portal_room_b")
        elif role in ("GUARD", "WORKER", "TARGET"):
            if role != "WORKER":
                layout.prop(obm, "actor_template")
            layout.prop(obm, "actor_role")
            layout.prop(obm, "actor_behavior")
            layout.prop(obm, "patrol_curve")
            layout.prop(obm, "patrol_mode")
            layout.prop(obm, "patrol_pace")
            row = layout.row(align=True)
            row.operator("obm.create_patrol_curve", text="Edit Spline", icon="CURVE_PATH")
            row.operator("obm.set_stop_action", text="Stop Action", icon="TIME")
            if role == "TARGET":
                layout.prop(obm, "objective_title")
                layout.prop(obm, "objective_detail")
        elif role == "EXIT":
            layout.prop(obm, "objective_title")
            layout.prop(obm, "objective_detail")
        elif role == "PICKUP":
            layout.prop(obm, "pickup_template")
            layout.prop(obm, "pickup_custom_template")
        elif role == "DISGUISE":
            layout.prop(obm, "disguise_outfit")
            layout.prop(obm, "disguise_custom_outfit")
            layout.prop(obm, "disguise_prompt")
        elif role == "CCTV":
            layout.prop(obm, "cctv_range")
            layout.prop(obm, "cctv_fov")
            layout.prop(obm, "cctv_sweep")
            layout.prop(obm, "cctv_speed")
            layout.prop(obm, "cctv_alert")
            layout.prop(obm, "linked_target", text="Linked VCR")
        elif role == "CONTAINER":
            layout.prop(obm, "container_style")
            layout.prop(obm, "container_capacity")
        elif role == "CLIMBABLE":
            layout.prop(obm, "climb_type")
            layout.prop(obm, "climb_height")
        elif role == "DEVICE":
            layout.prop(obm, "device_type")
            layout.prop(obm, "device_prompt")
            layout.prop(obm, "linked_target", text="Target")
        elif role == "ACCIDENT":
            layout.prop(obm, "accident_type")
            layout.prop(obm, "accident_radius")
            layout.prop(obm, "linked_target", text="Trigger Device / Target")
        elif role == "ELEVATOR":
            layout.prop(obm, "elevator_floors")
            layout.prop(obm, "elevator_floor_height")
            layout.prop(obm, "elevator_roof_hatch")
        elif role == "TRIGGER":
            layout.prop(obm, "trigger_activation")
            layout.prop(obm, "trigger_prompt")
            layout.prop(obm, "trigger_effect")
            layout.prop(obm, "trigger_message")
            layout.prop(obm, "trigger_once")
            layout.prop(obm, "linked_target", text="Target")
        elif role == "LIGHT":
            layout.prop(obm, "light_dynamic")
            if obm.light_dynamic:
                layout.prop(obm, "light_on_start")
            layout.prop(obm, "light_range")
        elif role == "SOUND":
            layout.prop(obm, "sound_preset")
            if obm.sound_preset == "wav":
                layout.prop(obm, "sound_wav")
            layout.prop(obm, "sound_volume")
            layout.prop(obm, "sound_range")
            layout.prop(obm, "sound_loop")
            layout.prop(obm, "sound_ambient")
        elif role == "CAMERA":
            layout.prop(obm, "camera_autoplay")
            layout.prop(obm, "camera_duration")
            layout.prop(obm, "camera_hide_hud")
            layout.prop(obm, "camera_skippable")
            layout.prop(obm, "linked_target", text="Track Subject")
        elif role == "PS2_DOOR":
            layout.prop(obm, "door_initial_state")
            layout.prop(obm, "door_lockpick")
            layout.prop(obm, "door_swing")
            layout.prop(obm, "door_auto_close")
            row = layout.row(align=True)
            row.operator("obm.delete_ps2_object", text="Delete Safely", icon="TRASH")
            row.operator("obm.reset_ps2_object", text="Reset PS2", icon="LOOP_BACK")
        elif role == "PS2_PROP":
            row = layout.row(align=True)
            row.operator("obm.delete_ps2_object", text="Delete Safely", icon="TRASH")
            row.operator("obm.reset_ps2_object", text="Reset PS2", icon="LOOP_BACK")
        elif role == "PS2_GUARD":
            if not obm.ps2_is_guard:
                layout.label(text="Stock NPC (patrol editable; spawn fixed)", icon="INFO")
            layout.prop(obm, "patrol_curve")
            if obm.patrol_curve is not None:
                layout.prop(obm, "patrol_mode")
                layout.prop(obm, "patrol_pace")
                layout.operator("obm.create_patrol_curve", text="Edit Stock Route", icon="CURVE_PATH")
            layout.operator("obm.reset_ps2_object", text="Reset Spawn to PS2", icon="LOOP_BACK")
        elif role == "PS2_SHELL":
            layout.label(text="PS2 Building Geometry (Phase 2A)", icon="MOD_BUILD")
            layout.prop(obm, "ps2_mesh_dirty")
            row = layout.row(align=True)
            row.operator("obm.mark_ps2_mesh_dirty", text="Mark Edited", icon="EDITMODE_HLT")
            row.operator("obm.delete_ps2_object", text="Hide Shell", icon="TRASH")
            layout.operator("obm.reset_ps2_object", text="Reset PS2 Shell", icon="LOOP_BACK")


class OBM_PT_external_wizard(bpy.types.Panel):
    bl_label = "External Map Porter (de_dust2 / FBX / GLB)"
    bl_idname = "OBM_PT_external_wizard"
    bl_space_type = "VIEW_3D"
    bl_region_type = "UI"
    bl_category = "Open Blood Money"
    bl_parent_id = "OBM_PT_main"
    bl_options = {"DEFAULT_CLOSED"}

    def draw(self, context):
        layout = self.layout
        obm_s = context.scene.obm

        box = layout.box()
        row = box.row(align=True)
        row.label(text="Map Budget", icon="MESH_DATA")
        row.operator("obm.audit_map_budget", text="Refresh", icon="FILE_REFRESH")
        budget = None
        if obm_s.budget_cache_json:
            try:
                budget = json.loads(obm_s.budget_cache_json)
            except Exception:
                budget = None
        if isinstance(budget, dict) and "triangles" in budget:
            size_m = budget.get("size_m") or (0, 0, 0)
            box.label(text=f"Meshes: {budget.get('mesh_count', 0)}  |  Tris: {budget.get('triangles', 0):,}")
            box.label(text=f"Textures: {budget.get('images', 0)} / 2048  |  Size: {size_m[0]}×{size_m[1]}×{size_m[2]} m")
        else:
            box.label(text="Click Refresh to measure meshes & textures")

        layout.operator("obm.spawn_scale_reference", icon="OUTLINER_OB_ARMATURE")
        layout.prop(obm_s, "external_scale_factor")
        layout.prop(obm_s, "nav_max_slope")
        layout.prop(obm_s, "nav_min_tri_area")
        layout.prop(obm_s, "nav_merge_cell")

        col = layout.column(align=True)
        col.scale_y = 1.2
        col.operator("obm.prepare_external_map", icon="SHADERFX")
        col.operator("obm.regenerate_navmesh", icon="MESH_GRID")


class OBM_PT_studio(bpy.types.Panel):
    bl_label = "Mission Studio & Overlays"
    bl_idname = "OBM_PT_studio"
    bl_space_type = "VIEW_3D"
    bl_region_type = "UI"
    bl_category = "Open Blood Money"
    bl_parent_id = "OBM_PT_main"
    bl_options = {"DEFAULT_CLOSED"}

    def draw(self, context):
        layout = self.layout
        obm_s = context.scene.obm

        box = layout.box()
        box.label(text="Rules & Briefing", icon="TEXT")
        if obm_s.mode == "CUSTOM":
            box.prop(obm_s, "briefing_text")
        box.prop(obm_s, "intel_hints")
        box.prop(obm_s, "time_limit")
        row = box.row(align=True)
        row.prop(obm_s, "silent_assassin_only", text="SA")
        row.prop(obm_s, "suit_only", text="Suit")
        row.prop(obm_s, "no_alarms", text="No Alarm")

        box = layout.box()
        box.label(text="Atmosphere & Lighting", icon="WORLD_DATA")
        box.prop(obm_s, "weather")
        box.prop(obm_s, "time_of_day")
        box.prop(obm_s, "shader_preset")
        if obm_s.mode == "CUSTOM":
            box.prop(obm_s, "default_ambient")
            box.prop(obm_s, "light_scale")
        box.prop(obm_s, "custom_lua")

        box = layout.box()
        box.label(text="Viewport Overlays (Scrub Timeline!)", icon="OVERLAY")
        box.prop(obm_s, "show_overlays")
        if obm_s.show_overlays:
            row = box.row(align=True)
            row.prop(obm_s, "show_cctv_cones", text="CCTV")
            row.prop(obm_s, "show_patrols", text="Patrols")
            row.prop(obm_s, "show_links", text="Links")


class OBM_PT_diagnostics(bpy.types.Panel):
    bl_label = "Diagnostics"
    bl_idname = "OBM_PT_diagnostics"
    bl_space_type = "VIEW_3D"
    bl_region_type = "UI"
    bl_category = "Open Blood Money"
    bl_parent_id = "OBM_PT_main"
    bl_options = {"DEFAULT_CLOSED"}

    def draw(self, context):
        layout = self.layout
        layout.operator("obm.validate_scene", icon="CHECKMARK")
        try:
            issues = json.loads(context.scene.obm.diagnostics_json or "[]")
        except Exception:
            issues = []
        if not issues:
            layout.label(text="No issues reported", icon="CHECKMARK")
            return
        for row in issues[:15]:
            r = layout.row(align=True)
            icon = "ERROR" if row.get("severity") == "error" else "INFO"
            r.label(text=row.get("message", ""), icon=icon)
            if row.get("object"):
                op = r.operator("obm.select_diagnostic_object", text="", icon="RESTRICT_SELECT_OFF")
                op.object_name = row["object"]


CLASSES = (
    OBM_OT_select_diagnostic_object,
    OBM_PT_main,
    OBM_PT_create,
    OBM_PT_inspector,
    OBM_PT_external_wizard,
    OBM_PT_studio,
    OBM_PT_diagnostics,
)


def register():
    for cls in CLASSES:
        bpy.utils.register_class(cls)


def unregister():
    for cls in reversed(CLASSES):
        bpy.utils.unregister_class(cls)
