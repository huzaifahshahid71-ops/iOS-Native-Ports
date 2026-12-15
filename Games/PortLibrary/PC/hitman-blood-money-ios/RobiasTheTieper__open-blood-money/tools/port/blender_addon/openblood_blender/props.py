"""Blender PropertyGroups and Add-on Preferences for Open Blood Money."""

from __future__ import annotations

import json
import bpy
from bpy.props import (
    BoolProperty,
    EnumProperty,
    FloatProperty,
    FloatVectorProperty,
    IntProperty,
    PointerProperty,
    StringProperty,
)

from . import repo_bridge

MISSION_ITEMS = [
    ("M00", "M00 — Death of a Showman", "Tutorial / Amusement Park"),
    ("M01", "M01 — A Vintage Year", "Chilean Vineyard"),
    ("M02", "M02 — Curtains Down", "Paris Opera House"),
    ("M03", "M03 — Flatline", "Rehab Clinic"),
    ("M04", "M04 — A New Life", "Suburban Neighbourhood"),
    ("M05", "M05 — The Murder of Crows", "New Orleans Mardi Gras"),
    ("M06", "M06 — You Better Watch Out...", "Rocky Mountain Retreat"),
    ("M08", "M08 — Death on the Mississippi", "Mississippi Riverboat"),
    ("M09", "M09 — Till Death Do Us Part", "Bayou Wedding"),
    ("M10", "M10 — A House of Cards", "Las Vegas Hotel & Casino"),
    ("M11", "M11 — A Dance with the Devil", "Heaven & Hell Party"),
    ("M12", "M12 — Amendment XXV", "The White House"),
    ("M13", "M13 — Requiem", "Cemetery Finale"),
    ("HIDEOUT", "HIDEOUT — 47's Hideout", "Underground Safehouse"),
]

ROLE_ITEMS = [
    ("NONE", "None (Auto Geometry)", "Export as world geometry in Custom mode"),
    ("MESH", "World Geometry", "Static visual + collision mesh"),
    ("ROOM", "Room Volume", "Glacier ZROOM bounding box (not drawn)"),
    ("PORTAL", "Room Portal", "Doorway visibility quad linking two rooms"),
    ("NAV", "Navmesh (Pathfinder4)", "Walkable floor triangles for AI pathfinding"),
    ("COL", "Extra Collision", "Invisible collision mesh"),
    ("START", "Player Start (47)", "Agent 47 spawn position & facing"),
    ("EXIT", "Mission Exit", "Level completion / escape point"),
    ("GUARD", "Guard", "Armed guard actor with optional patrol spline"),
    ("WORKER", "Civilian / Worker", "Unarmed civilian actor with optional patrol spline"),
    ("TARGET", "Mission Target", "Primary contract target with briefing entry"),
    ("PICKUP", "Weapon / Pickup", "Native inventory item or firearm pickup"),
    ("DISGUISE", "Disguise Bundle", "Wearable folded outfit bundle"),
    ("CCTV", "CCTV Security Camera", "Sweeping security camera with vision cone"),
    ("CONTAINER", "Body Container", "Crate, dumpster, closet, or freezer"),
    ("CLIMBABLE", "Climbable", "Ladder, drainpipe, balcony, or window"),
    ("DEVICE", "Interactive Device", "FuseBox, VCR, KeycardReader, SabotageRig, AlarmPanel"),
    ("ACCIDENT", "Accident Setup", "FallingRig, PoisonSpot, PushLedge, GasLeak, ElectricPuddle"),
    ("ELEVATOR", "Elevator Shaft", "Multi-floor elevator with optional roof hatch"),
    ("TRIGGER", "Trigger Volume", "Interaction, entry, exit, or objective trigger"),
    ("LIGHT", "Light", "Baked static light or dynamic Lua surface light"),
    ("SOUND", "Sound Emitter", "3D point audio source or room ambience"),
    ("CAMERA", "Camera Sequence", "Scripted cinematic camera shot"),
    ("PS2_DOOR", "PS2 Campaign Door", "Imported PS2 SingleDoor / MultiDoor"),
    ("PS2_PROP", "PS2 Campaign Prop", "Imported editable PS2 room prop"),
    ("PS2_GUARD", "PS2 Campaign Guard", "Imported original PS2 campaign guard"),
    ("PS2_SHELL", "PS2 Building Shell", "Imported PS2 room architecture mesh (editable in Phase 2A)"),
]

ZONE_ITEMS = [
    ("Public", "Public", "Suit allowed everywhere"),
    ("Staff", "Staff", "Workers / staff / guards allowed"),
    ("Guarded", "Guarded", "Security uniforms and guards allowed"),
    ("Restricted", "Restricted", "High-clearance security uniforms only"),
    ("Forbidden", "Forbidden", "Trespassing in every disguise"),
]

ACTOR_TEMPLATE_ITEMS = [
    ("guard_rifle", "Rifle Guard (M01)", "Armed rifle guard"),
    ("guard_smg", "SMG Guard (M01)", "Hallway guard with SMG"),
    ("worker", "Worker / Civilian (M01)", "Unarmed worker"),
    ("target_don", "Target — Don (M01)", "Primary target character (Don)"),
    ("target_son", "Target — Son (M01)", "Primary target character (Son)"),
    ("target_agent", "Target — Broker / Agent (M01)", "Primary target character (Broker)"),
]

# Dynamic item & outfit enum caches + append-only pool so Blender RNA C pointers never dangle.
_ENUM_HOLD_POOL: list[list[tuple[str, str, str]]] = []

_DYNAMIC_ITEM_ENUM: list[tuple[str, str, str]] = [
    ("Item_Coin_01", "Coin [Tool]", "Item_Coin_01"),
    ("Item_KeyCard_Room_704", "Hotel keycard 704 [Key & Pass]", "Item_KeyCard_Room_704"),
    ("Item_KeyCard_Room_705", "Hotel keycard 705 [Key & Pass]", "Item_KeyCard_Room_705"),
    ("Item_PartyInvitation_01", "Guest invitation [Key & Pass]", "Item_PartyInvitation_01"),
    ("Equip_Binoculars_01", "Binoculars [Tool]", "Equip_Binoculars_01"),
    ("Item_Radio_01", "Radio [Tool]", "Item_Radio_01"),
]

_DYNAMIC_OUTFIT_ENUM: list[tuple[str, str, str]] = [
    ("HitmanTemplate", "47's Suit", "Default suit"),
    ("Clothbundles!HMAS_ChileanGuard_01", "Vineyard Guard", "M01 Chilean Guard"),
    ("Clothbundles!HMAS_SoldierChileanMilitia_01", "Chilean Militia", "M01 Militia"),
    ("Clothbundles!HMAS_DrugLabWorker_01", "Winery Worker", "M01 Worker"),
    ("Clothbundles!HMAS_TVCrewMale_01", "TV Crew", "M01 TV Crew"),
]
_ENUM_HOLD_POOL.extend([_DYNAMIC_ITEM_ENUM, _DYNAMIC_OUTFIT_ENUM])


def refresh_dynamic_catalogs(context=None, raise_on_error: bool = False):
    """Populate dynamic weapon/item and outfit enums from the active mission's ISO scene."""
    global _DYNAMIC_ITEM_ENUM, _DYNAMIC_OUTFIT_ENUM
    try:
        iso = repo_bridge.resolve_iso(context)
        scene = context.scene if (context and getattr(context, "scene", None)) else bpy.context.scene
        code = scene.obm.mission_code if scene.obm.mode == "CAMPAIGN" else scene.obm.base_mission
        cat = repo_bridge.discover_mission_catalog(iso, code)
        items: list[tuple[str, str, str]] = []
        seen: set[str] = set()
        for label, meta in cat["items"].items():
            tpl = str(meta["template"])
            if tpl in seen:
                continue
            seen.add(tpl)
            items.append((tpl, f"{label} [{meta['category']}]", tpl))
        if items:
            _DYNAMIC_ITEM_ENUM = items
            _ENUM_HOLD_POOL.append(items)
        outfits: list[tuple[str, str, str]] = [("HitmanTemplate", "47's Suit", "Default suit")]
        seen_o = {"HitmanTemplate"}
        for label, meta in cat["outfits"].items():
            tpl = str(meta.get("template") or meta) if isinstance(meta, dict) else str(meta)
            if tpl in seen_o:
                continue
            seen_o.add(tpl)
            outfits.append((tpl, str(label), tpl))
        if len(outfits) > 1:
            _DYNAMIC_OUTFIT_ENUM = outfits
            _ENUM_HOLD_POOL.append(outfits)
    except Exception:
        if raise_on_error:
            raise


def _pickup_items_callback(self, context):
    return _DYNAMIC_ITEM_ENUM


def _outfit_items_callback(self, context):
    return _DYNAMIC_OUTFIT_ENUM


@bpy.app.handlers.persistent
def _on_load_post(_dummy):
    try:
        refresh_dynamic_catalogs(bpy.context, raise_on_error=False)
    except Exception:
        pass


class OBM_AddonPreferences(bpy.types.AddonPreferences):
    bl_idname = __package__

    repo_root: StringProperty(
        name="Open Blood Money Repo",
        subtype="DIR_PATH",
        default=str(repo_bridge.detect_repo_root() or ""),
        description="Root directory of the Open Blood Money repository",
    )
    iso_path: StringProperty(
        name="PAL PS2 ISO",
        subtype="FILE_PATH",
        default="",
        description="Path to Hitman: Blood Money (Europe, SLES-53028) PS2 ISO",
    )
    game_exe: StringProperty(
        name="Open Blood Money Executable",
        subtype="FILE_PATH",
        default="",
        description="Path to the built openbloodmoney executable (or OpenBloodMoney.app on macOS)",
    )
    build_dir: StringProperty(
        name="Build / Playtest Cache",
        subtype="DIR_PATH",
        default="",
        description="Directory for temporary playtest builds and isolated user profiles",
    )

    def draw(self, context):
        layout = self.layout
        layout.prop(self, "repo_root")
        layout.prop(self, "iso_path")
        layout.prop(self, "game_exe")
        layout.prop(self, "build_dir")
        root = repo_bridge.detect_repo_root()
        if root:
            box = layout.box()
            box.label(text=f"Auto-detected repo: {root}")
            iso = repo_bridge.default_iso_path(root)
            exe = repo_bridge.default_game_exe(root)
            box.label(text=f"Auto-detected ISO: {iso or 'Not found'}")
            box.label(text=f"Auto-detected Open Blood Money: {exe or 'Not found'}")


class OBM_SceneSettings(bpy.types.PropertyGroup):
    mode: EnumProperty(
        name="Mode",
        items=[
            ("CUSTOM", "Custom Level / External Map", "Build a standalone custom mission or ported map"),
            ("CAMPAIGN", "PS2 Campaign Mission", "Edit one of the 14 PS2 Blood Money missions directly"),
        ],
        default="CUSTOM",
    )
    mission_code: EnumProperty(
        name="PS2 Mission",
        items=MISSION_ITEMS,
        default="M01",
    )
    base_mission: EnumProperty(
        name="Base Assets",
        items=[
            ("M01", "M01 — A Vintage Year (Standard)", "Standard guards, civilians, and vineyard weapons"),
        ],
        default="M01",
    )
    level_title: StringProperty(name="Mission Title", default="Custom Contract")
    scene_code: StringProperty(
        name="Scene Code (≤5 chars)",
        default="BM1",
        maxlen=5,
        description="Short 8.3-safe scene code (max 5 chars, e.g. BM1, DUST2)",
    )
    briefing_text: StringProperty(
        name="Briefing",
        default="Eliminate the marked targets and reach the exit.",
    )
    intel_hints: StringProperty(
        name="Intel Hints",
        default="Check the pause map for target locations and exits.",
    )
    weather: EnumProperty(
        name="Weather",
        items=[
            ("none", "None", "Clear weather"),
            ("rain", "Rain", "Rain particles"),
            ("snow", "Snow", "Snow particles"),
            ("ash", "Ash", "Floating ash"),
        ],
        default="none",
    )
    time_of_day: EnumProperty(
        name="Time of Day",
        items=[
            ("day", "Day", "Bright daylight"),
            ("sunset", "Sunset", "Warm sunset"),
            ("night", "Night", "Nighttime atmosphere"),
            ("overcast", "Overcast", "Muted overcast light"),
        ],
        default="day",
    )
    shader_preset: EnumProperty(
        name="Shader Preset",
        items=[
            ("none", "None", "Standard rendering"),
            ("thermal", "Thermal", "Thermal filter"),
            ("nightvision", "Nightvision", "Nightvision green"),
            ("sincity", "Sin City", "High-contrast noir"),
            ("crt", "CRT", "Retro CRT"),
            ("comic", "Comic", "Comic outline"),
        ],
        default="none",
    )
    time_limit: IntProperty(name="Time Limit (s, 0=off)", default=0, min=0, max=7200)
    silent_assassin_only: BoolProperty(name="Silent Assassin Required", default=False)
    suit_only: BoolProperty(name="Suit Only Rule", default=False)
    no_alarms: BoolProperty(name="Fail on Alarm", default=False)
    custom_lua: StringProperty(name="Custom Lua Snippet", default="")
    zone_rules_json: StringProperty(name="Zone Rules JSON", default="{}")

    # Lighting & External Map Wizard settings
    default_ambient: FloatVectorProperty(
        name="Ambient Light",
        subtype="COLOR",
        size=3,
        min=0.0,
        max=1.0,
        default=(0.35, 0.35, 0.38),
    )
    light_scale: FloatProperty(name="Light Bake Scale", default=50.0, min=1.0, max=500.0)
    external_scale_factor: FloatProperty(
        name="Map Scale Multiplier",
        default=1.0,
        min=0.01,
        max=100.0,
        description="Multiply imported external map dimensions (e.g. 2.8 for Sketchfab Dust2)",
    )
    nav_max_slope: FloatProperty(
        name="Max Walkable Slope (deg)",
        default=46.0,
        min=5.0,
        max=70.0,
    )
    nav_min_tri_area: FloatProperty(
        name="Min Walkable Face Area (m²)",
        default=0.08,
        min=0.001,
        max=10.0,
    )
    nav_merge_cell: FloatProperty(
        name="Nav Simplify Grid (m)",
        default=0.25,
        min=0.05,
        max=2.0,
    )

    # Viewport overlays
    show_overlays: BoolProperty(name="Show Open Blood Money Overlays", default=True)
    show_cctv_cones: BoolProperty(name="CCTV Vision Cones", default=True)
    show_patrols: BoolProperty(name="Patrol Routes & Stops", default=True)
    show_links: BoolProperty(name="Trigger / Device Links", default=True)

    # Runtime status / diagnostics / cached metadata
    ps2_imported_mission: StringProperty(name="Imported PS2 Mission", default="")
    budget_cache_json: StringProperty(name="Cached Map Budget JSON", default="")
    diagnostics_json: StringProperty(name="Diagnostics JSON", default="[]")
    last_build_dir: StringProperty(name="Last Build Dir", default="")
    last_status: StringProperty(name="Status", default="Ready")


class OBM_ObjectSettings(bpy.types.PropertyGroup):
    role: EnumProperty(name="Hitman Role", items=ROLE_ITEMS, default="NONE")

    # Mesh & Room
    collide: BoolProperty(name="Solid Collision", default=True)
    room_zone: EnumProperty(name="Security Zone", items=ZONE_ITEMS, default="Public")
    room_outdoor: BoolProperty(name="Outdoor / Open Sky", default=False)
    portal_room_a: StringProperty(name="Room A", default="")
    portal_room_b: StringProperty(name="Room B", default="")

    # Actor & Patrol
    actor_template: EnumProperty(name="Actor Preset", items=ACTOR_TEMPLATE_ITEMS, default="guard_rifle")
    actor_role: EnumProperty(
        name="AI Role",
        items=[
            ("guard", "Guard", "Armed guard"),
            ("police", "Police", "Law enforcement"),
            ("civilian", "Civilian", "Civilian"),
            ("vip", "VIP", "High-value civilian"),
            ("target", "Target", "Primary target"),
            ("optional_target", "Optional Target", "Bonus target"),
        ],
        default="guard",
    )
    actor_behavior: EnumProperty(
        name="Behaviour",
        items=[
            ("patrol", "Patrol", "Follow patrol curve"),
            ("escort", "Escort", "Escort target/VIP"),
            ("conversation", "Conversation", "Idle conversation"),
            ("schedule", "Schedule", "Timed routine"),
        ],
        default="patrol",
    )
    patrol_curve: PointerProperty(
        name="Patrol Curve",
        type=bpy.types.Object,
        poll=lambda self, obj: obj.type == "CURVE",
    )
    patrol_mode: EnumProperty(
        name="Patrol Mode",
        items=[("return", "Back & Forth (PingPong)", "Walk back along route"), ("loop", "Loop to Start", "Closed loop")],
        default="return",
    )
    patrol_pace: EnumProperty(
        name="Pace",
        items=[("walk", "Walk", "Normal patrol walk"), ("run", "Run", "Jog / run")],
        default="walk",
    )
    patrol_stop_actions_json: StringProperty(
        name="Stop Actions JSON",
        default="{}",
        description='JSON mapping 0-based stop index to {"type":"wait"|"look"|"arrive","seconds":3,"turns":2}',
    )
    objective_title: StringProperty(name="Objective Title", default="Eliminate Target")
    objective_detail: StringProperty(name="Objective Details", default="Eliminate the marked target.")

    # Pickup / Weapon
    pickup_template: EnumProperty(
        name="Item / Weapon",
        items=_pickup_items_callback,
        update=lambda self, _ctx: setattr(self, "pickup_custom_template", self.pickup_template) if self.pickup_template else None,
    )
    pickup_custom_template: StringProperty(
        name="Custom Template Override",
        default="",
        description="Optional exact ZHM3ItemTemplate name if overriding the dropdown",
    )

    # Disguise
    disguise_outfit: EnumProperty(
        name="Outfit",
        items=_outfit_items_callback,
        update=lambda self, _ctx: setattr(self, "disguise_custom_outfit", self.disguise_outfit) if self.disguise_outfit else None,
    )
    disguise_custom_outfit: StringProperty(
        name="Custom Outfit Override",
        default="",
        description="Optional exact outfit template name persisted across Blender sessions",
    )
    disguise_prompt: StringProperty(name="Prompt", default="Put on disguise")

    # CCTV (ranges match tools/port/editor/sandbox.py validation bounds)
    cctv_range: FloatProperty(name="Range (m)", default=12.0, min=1.5, max=40.0)
    cctv_fov: FloatProperty(name="FOV (deg)", default=55.0, min=15.0, max=120.0)
    cctv_sweep: FloatProperty(name="Sweep Angle (deg)", default=70.0, min=0.0, max=120.0)
    cctv_speed: FloatProperty(name="Sweep Speed (deg/s)", default=25.0, min=0.0, max=90.0)
    cctv_alert: EnumProperty(
        name="On Spot 47",
        items=[("alarm", "Trigger Alarm", "Sound alarm"), ("warning", "Warning", "Warn player"), ("fail", "Fail Mission", "Instant fail")],
        default="alarm",
    )
    linked_target: PointerProperty(name="Linked Object", type=bpy.types.Object)

    # Container
    container_style: EnumProperty(
        name="Style",
        items=[("Crate", "Crate", ""), ("Dumpster", "Dumpster", ""), ("Closet", "Closet", ""), ("Freezer", "Freezer", "")],
        default="Crate",
    )
    container_capacity: IntProperty(name="Body Capacity", default=2, min=1, max=4)

    # Climbable
    climb_type: EnumProperty(
        name="Climb Type",
        items=[("Ladder", "Ladder", ""), ("Drainpipe", "Drainpipe", ""), ("Balcony", "Balcony", ""), ("Window", "Window", "")],
        default="Ladder",
    )
    climb_height: FloatProperty(name="Height (m)", default=3.4, min=1.0, max=20.0)

    # Device
    device_type: EnumProperty(
        name="Device Type",
        items=[
            ("FuseBox", "Fuse Box", "Cuts linked lights"),
            ("VCR", "CCTV VCR", "Disables/erases linked cameras"),
            ("KeycardReader", "Keycard Reader", "Unlocks linked door"),
            ("SabotageRig", "Sabotage Rig", "Sabotages target object"),
            ("AlarmPanel", "Alarm Panel", "Triggers/silences alarm"),
        ],
        default="VCR",
    )
    device_prompt: StringProperty(name="Prompt", default="Use device")

    # Accident
    accident_type: EnumProperty(
        name="Accident Type",
        items=[
            ("FallingRig", "Falling Rig", "Drop suspended object"),
            ("PoisonSpot", "Poison Spot", "Poison food or drink"),
            ("PushLedge", "Push Ledge", "Push over railing"),
            ("GasLeak", "Gas Leak", "Rig gas explosion"),
            ("ElectricPuddle", "Electric Puddle", "Electrocute water puddle"),
        ],
        default="FallingRig",
    )
    accident_radius: FloatProperty(name="Hazard Radius (m)", default=2.2, min=0.6, max=12.0)

    # Elevator
    elevator_floors: IntProperty(name="Floors", default=2, min=2, max=12)
    elevator_floor_height: FloatProperty(name="Floor Step (m)", default=3.4, min=1.0, max=8.0)
    elevator_roof_hatch: BoolProperty(name="Roof Hatch", default=True)

    # Trigger
    trigger_activation: EnumProperty(
        name="Activation",
        items=[
            ("interact", "Player Interaction (E/F)", "Prompt when nearby"),
            ("enter", "On Entry", "Fires on entering volume"),
            ("exit", "On Exit", "Fires on leaving volume"),
        ],
        default="interact",
    )
    trigger_prompt: StringProperty(name="Prompt", default="Activate")
    trigger_effect: EnumProperty(
        name="Effect",
        items=[
            ("message", "Show Message", "HUD info message"),
            ("warning", "Show Warning", "HUD warning message"),
            ("optional", "Complete Optional Objective", "Optional objective"),
            ("required", "Complete Required Objective", "Required objective"),
            ("fail", "Fail Mission", "Fail contract"),
            ("unlock_door", "Unlock / Open Linked Door", "Operate linked door"),
            ("toggle_light", "Toggle Linked Light", "Toggle dynamic light"),
        ],
        default="message",
    )
    trigger_message: StringProperty(name="Message", default="Activated.")
    trigger_once: BoolProperty(name="Fire Once", default=True)

    # Light, Sound & Camera
    light_dynamic: BoolProperty(name="Dynamic (Lua Switchable)", default=False)
    light_on_start: BoolProperty(name="On at Start", default=True)
    light_range: FloatProperty(name="Range (m)", default=12.0, min=0.4, max=500.0)
    sound_preset: EnumProperty(
        name="Clip Source",
        items=[
            ("hum", "Ventilation Hum (Built-in)", "Built-in synthesized ventilation hum"),
            ("alarm", "Alarm Pulse (Built-in)", "Built-in synthesized alarm pulse"),
            ("wav", "Custom WAV File", "Import PCM WAV file specified below"),
        ],
        default="hum",
    )
    sound_wav: StringProperty(name="WAV Clip", subtype="FILE_PATH", default="")
    sound_volume: FloatProperty(name="Volume", default=0.8, min=0.0, max=2.0)
    sound_range: FloatProperty(name="Audible Range (m)", default=15.0, min=0.5, max=500.0)
    sound_loop: BoolProperty(name="Loop", default=True)
    sound_ambient: BoolProperty(name="Room Ambience", default=False)
    camera_autoplay: BoolProperty(name="Play at Mission Start", default=False)
    camera_duration: FloatProperty(name="Shot Duration (s)", default=4.0, min=0.5, max=120.0)
    camera_hide_hud: BoolProperty(name="Hide HUD", default=True)
    camera_skippable: BoolProperty(name="Skippable", default=True)

    # Door settings (for PS2_DOOR — matches tools/port/editor/doors.py)
    door_initial_state: EnumProperty(
        name="Initial State",
        items=[
            ("IDS_CLOSED", "Closed", "Unlocked and closed"),
            ("IDS_LOCKED", "Locked", "Locked door"),
            ("IDS_OPEN", "Open", "Starts open"),
        ],
        default="IDS_CLOSED",
    )
    door_lockpick: IntProperty(
        name="Lockpick (0=None, 1=Easy, 2=Hard)",
        default=0,
        min=0,
        max=2,
    )
    door_auto_close: BoolProperty(name="Auto-Close", default=True)
    door_swing: EnumProperty(
        name="Swing Direction",
        items=[
            ("Away from operator", "Away from Operator", "Swings away"),
            ("Toward operator", "Toward Operator", "Swings toward"),
            ("Inward", "Inward", "Swings inward"),
            ("Outward", "Outward", "Swings outward"),
        ],
        default="Away from operator",
    )

    # PS2 Campaign provenance & Phase 2 editing state
    ps2_source: StringProperty(name="PS2 Scene Path", default="")
    ps2_geom_nr: IntProperty(name="PS2 Geom Nr", default=-1)
    ps2_room_path: StringProperty(name="PS2 Room Path", default="")
    ps2_orig_loc: FloatVectorProperty(name="PS2 Original Loc", size=3, default=(0.0, 0.0, 0.0))
    ps2_orig_yaw: FloatProperty(name="PS2 Original Yaw", default=0.0)
    ps2_deleted: BoolProperty(name="Deleted from PS2 Scene", default=False)
    ps2_is_guard: BoolProperty(name="PS2 Editable Guard", default=False)
    ps2_orig_door_state: StringProperty(name="PS2 Original Door State", default="IDS_CLOSED")
    ps2_orig_door_lockpick: IntProperty(name="PS2 Original Lockpick", default=0, min=0, max=2)
    ps2_orig_door_auto_close: BoolProperty(name="PS2 Original Auto-Close", default=True)
    ps2_orig_door_swing: StringProperty(name="PS2 Original Door Swing", default="Away from operator")
    ps2_orig_patrol_mode: StringProperty(name="PS2 Original Patrol Mode", default="return")
    ps2_orig_patrol_pace: StringProperty(name="PS2 Original Patrol Pace", default="walk")
    ps2_orig_patrol_etype: StringProperty(name="PS2 Original Patrol Type", default="")
    ps2_orig_route_pts_json: StringProperty(name="PS2 Original Route Points JSON", default="[]")
    ps2_subprims_json: StringProperty(name="PS2 Sub-Prims Metadata JSON", default="[]")
    ps2_mesh_dirty: BoolProperty(
        name="Rebuild PS2 Mesh (Phase 2A)",
        default=False,
        description="Re-pack this edited PS2 shell mesh into .PRM and rebuild its room .OCT on export",
    )
    ps2_route_paths_json: StringProperty(
        name="PS2 Original Waypoint Paths JSON",
        default="[]",
        description="Original PS2 waypoint node paths linked to this campaign guard (Phase 2B)",
    )


CLASSES = (
    OBM_AddonPreferences,
    OBM_SceneSettings,
    OBM_ObjectSettings,
)


def register():
    for cls in CLASSES:
        bpy.utils.register_class(cls)
    bpy.types.Scene.obm = PointerProperty(type=OBM_SceneSettings)
    bpy.types.Object.obm = PointerProperty(type=OBM_ObjectSettings)
    if _on_load_post not in bpy.app.handlers.load_post:
        bpy.app.handlers.load_post.append(_on_load_post)


def unregister():
    if _on_load_post in bpy.app.handlers.load_post:
        bpy.app.handlers.load_post.remove(_on_load_post)
    del bpy.types.Object.obm
    del bpy.types.Scene.obm
    for cls in reversed(CLASSES):
        bpy.utils.unregister_class(cls)
