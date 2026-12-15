---@meta obm

---An object reference (`ZGEOM` ref). `0` is no object.
---@alias obm.Ref integer

---A colour as `0xRRGGBB`, such as `0xc81822`.
---@alias obm.Rgb integer

---@alias obm.ItemClass
---| "fiber_wire"
---| "poison"
---| "sedative"
---| "explosive"
---| "detonator"
---| "pistol"
---| "smg"
---| "shotgun"
---| "rifle"
---| "sniper"
---| "melee"
---| "lockpick"
---| "key"
---| "ammo"
---| "equipment"
---| "coin"
---| "food"
---| "container"
---| "mission"
---| "other"
---| "none"

---@alias obm.ActorRole "target"|"optional_target"|"guard"|"police"|"vip"|"civilian"|"other"

---@alias obm.Species "human"|"dog"|"rat"|"corpse"|"wheelchair"|"other"

---@alias obm.SuspicionLevel "neutral"|"interesting"|"strange"|"suspicious"|"threatening"|"dangerous"

---@alias obm.MapIconKind "person"|"dead"|"target"|"point_of_interest"|"exit"|"stairs"|"stairs_up"|"stairs_down"|"ladder"|"elevator"|"sewer"|"power_switch"|"vehicle"|"helicopter"|"pickup"|"guard_quarters"|"ica"|"animal"|"dead_animal"

---@alias obm.MapIconRole "guard"|"police"|"civilian"|"vip"|"target"|"optional_target"|""

---@alias obm.DoorAction "open"|"close"|"lock"|"unlock"

---@alias obm.KillCause obm.ItemClass|"accident"|"unknown"

---@alias obm.HudElement "health"|"weapon"|"compass"|"crosshair"|"info"|"actions"|"rating"|"all"

---@alias obm.HudIcon "point_of_interest"|"exit"|"target"|"person"|"hitman"|"alert"|"trespass"|"health"

---@alias obm.ShaderPreset "thermal"|"nightvision"|"nvg"|"sincity"|"crt"|"sonar"|"comic"

---@alias obm.Weather "rain"|"snow"|"ash"|"none"

---@alias obm.PadAxis "leftx"|"lefty"|"rightx"|"righty"|"lefttrigger"|"righttrigger"

---@alias obm.TextKind "info"|"warning"|"subtitle"

---@alias obm.ScriptValue integer|number|string

---@class obm.Player
---@field ref obm.Ref
---@field x number
---@field y number
---@field z number
---@field fx number Ground direction 47 faces (unit vector, x part).
---@field fz number Ground direction 47 faces (unit vector, z part).
---@field alive boolean
---@field health number Hitpoints.
---@field health_frac number The health bar as drawn, 0 to 1.
---@field tension number The suspicion meter as drawn, 0 to 100.
---@field tension_level integer The highest interest level a watching actor holds, 0 to 5.
---@field suspicion_level obm.SuspicionLevel The name of `tension_level`.
---@field trespassing boolean In a restricted area.
---@field recorded boolean Security footage of the player still exists.
---@field weapon string The right-hand item's template name, or `""`.
---@field weapon_detectable boolean Whether the right-hand weapon is detectable in a search.
---@field weapon_disallowed boolean Whether guards who see the weapon in hand (the fibre wire included) would take 47 as armed: his outfit allows no weapons.
---@field firearm boolean Whether the drawn weapon can fire projectiles.
---@field ammo_mag integer Rounds in the drawn firearm's magazine.
---@field ammo_reserve integer Rounds carried for it besides.
---@field ammo_capacity integer A full magazine of the drawn firearm, or 0.
---@field suit_only boolean False once a disguise was used.
---@field outfit string The outfit 47 wears (`HitmanTemplate` for his suit).
---@field money integer
---@field difficulty integer The profile's difficulty level.
---@field room string The room 47 is in, or `""`.

---@class obm.Actor
---@field ref obm.Ref
---@field name string
---@field x number
---@field y number
---@field z number
---@field alive boolean
---@field dead boolean
---@field sedated boolean
---@field health number
---@field role obm.ActorRole
---@field species obm.Species
---@field room string The current room's name, or `""`.
---@field outfit string The outfit worn, `""` for ordinary clothes 47 cannot take.
---@field weapon string The gun's template, or `""`.
---@field weapon_class obm.ItemClass|""

---@class obm.MapIcon
---@field type_id integer Resolved CMapObject icon type, in map draw order.
---@field kind obm.MapIconKind
---@field role obm.MapIconRole
---@field ref obm.Ref The icon's object, or the person carrying an item the map marks.
---@field x number
---@field y number
---@field z number
---@field fx number
---@field fz number

---@class obm.InventoryItem
---@field ref obm.Ref
---@field name string
---@field template string
---@field type integer The game's item type number.
---@field class obm.ItemClass

---@class obm.ActorItem: obm.InventoryItem
---@field weapon boolean The person's own gun.

---@class obm.MusicState
---@field track string
---@field id integer
---@field mode "location"|"action"|"event"|"idle"
---@field playing boolean
---@field action boolean Whether the action music may start.

---@alias obm.MapIconKindName "guard"|"police"|"civilian"|"vip"|"target"|"optional_target"|"animal"|"dead_guard"|"dead_police"|"dead_civilian"|"dead_vip"|"dead_target"|"dead_optional_target"|"dead_animal"|"point_of_interest"|"exit"|"stairs"|"stairs_up"|"stairs_down"|"ladder"|"elevator"|"sewer"|"power_switch"|"vehicle"|"helicopter"|"pickup"|"guard_quarters"|"ica"

---@class obm.AnimOptions
---@field upper_body? boolean Only animations made for the upper body.
---@field loop? boolean
---@field mirror? boolean
---@field speed? number 1 is normal.
---@field from? number First frame.
---@field to? number Last frame.
---@field lock? boolean Hold the person in place and pause their script until `obm.ai.release`.

---@class obm.PatrolOptions
---@field pathfind? boolean Walk to each point with the pathfinder.
---@field run? boolean With `pathfind`, run.

---@class obm.Item: obm.InventoryItem
---@field x number
---@field y number
---@field z number
---@field is_weapon boolean
---@field owned boolean
---@field state integer

---@class obm.ItemTemplate
---@field ref obm.Ref
---@field name string
---@field type integer
---@field class obm.ItemClass
---@field is_weapon boolean

---@class obm.Outfit
---@field ref obm.Ref
---@field name string
---@field group integer The disguise group; guards of one group recognise each other.
---@field quality integer The dress quality, 4 for 47's suit.
---@field suit boolean True for 47's suit.

---@class obm.NearbyGeom
---@field name string
---@field dist number
---@field x number
---@field y number
---@field z number

---@class obm.RaycastHit
---@field hit true
---@field x number
---@field y number
---@field z number
---@field nx number
---@field ny number
---@field nz number
---@field dist number
---@field ref obm.Ref 0 for a prop.
---@field name string `"prop:<id>"` for a prop.
---@field is_actor boolean

---@class obm.Door
---@field ref obm.Ref
---@field name string
---@field x number
---@field y number
---@field z number
---@field locked boolean
---@field open boolean
---@field openness number Signed swing fraction between -1 and 1.

---@class obm.SecurityCamera
---@field ref obm.Ref
---@field name string
---@field x number
---@field y number
---@field z number
---@field online boolean
---@field range number

---@class obm.Kill
---@field cause obm.KillCause
---@field weapon string The weapon's template name, or `""`.
---@field weapon_class obm.ItemClass|""
---@field accident boolean The game counts the death as an accident.
---@field by_47 boolean 47 caused it (his weapon, or an accident).
---@field headshot boolean
---@field disguise string The outfit 47 wore at that moment.
---@field disguise_suit boolean Whether that outfit was his own suit.

---@class obm.LevelInfo
---@field id string
---@field title string
---@field base_scene string
---@field briefing string
---@field mod_id string
---@field mission string The level's mission file, or `""`.

---@class obm.RatingReason
---@field name string
---@field count integer

---@class obm.Rating
---@field rating string The current rating's name, or `"N/A"`.
---@field silent_assassin boolean
---@field suit_lost boolean
---@field targets_killed integer
---@field enemies_killed integer
---@field innocents_killed integer
---@field police_killed integer
---@field accident_kills integer
---@field fiberwire_kills integer
---@field witnesses integer
---@field bodies_found integer
---@field target_bodies_found integer
---@field sedated_bodies_found integer
---@field caught_on_tape integer
---@field cover_blown integer
---@field alarms integer
---@field disguises_used integer
---@field shots_fired integer
---@field notoriety integer
---@field enemies_wounded integer
---@field enemies_sedated integer
---@field police_wounded integer
---@field innocents_wounded integer
---@field targets_wounded integer
---@field frisk_failed integer
---@field items_left integer Custom weapons left on the level.
---@field suit_left boolean 47's own suit is not the one he wears.
---@field headshots integer
---@field bodies_hidden integer
---@field reasons obm.RatingReason[] What is costing the rating.

---Values are in the units of the game's `DifficultySettings.xml`.
---@class obm.DifficultyPatch
---@field hitman_hp? integer
---@field guard_hp? integer
---@field civilian_hp? integer
---@field target_hp? integer
---@field accuracy_modifier? number
---@field rof_multiplier? number
---@field aim_speed? number
---@field relaxed_vision_range? number
---@field alert_vision_range? number
---@field relaxed_fov? number
---@field alert_fov? number
---@field shot_hearing_range? number
---@field scream_hearing_range? number
---@field footsteps_behind_range? number
---@field run_suspicious_range? number
---@field see_through_disguise_distance? number
---@field see_through_disguise_speed? number
---@field stand_down_time? number
---@field lockpick_time_multiplier? number
---@field money_multiplier? number
---@field headshots_against_hitman? boolean

---@class obm.Difficulty
---@field level integer
---@field hitman_hp integer
---@field guard_hp integer
---@field civilian_hp integer
---@field target_hp integer
---@field accuracy_modifier number
---@field rof_multiplier number
---@field aim_speed number
---@field relaxed_vision_range number
---@field alert_vision_range number
---@field relaxed_fov number
---@field alert_fov number
---@field shot_hearing_range number
---@field scream_hearing_range number
---@field footsteps_behind_range number
---@field run_suspicious_range number
---@field see_through_disguise_distance number
---@field see_through_disguise_speed number
---@field stand_down_time number
---@field lockpick_time_multiplier number
---@field money_multiplier number
---@field headshots_against_hitman boolean

---@class obm.WeaponTemplate
---@field ref obm.Ref
---@field name string
---@field damage number
---@field impact number
---@field spread number
---@field shot_time number
---@field range number

---@class obm.WeaponPatch
---@field damage? number Damage multiplier.
---@field impact? number
---@field spread? number Precision in degrees.
---@field shot_time? number Seconds between shots.
---@field near_range? number
---@field range? number Far range.
---@field velocity? number Muzzle velocity.

---@class obm.PatrolPoint
---@field x number
---@field y number
---@field z number
---@field wait? number Seconds to wait here, default 1.5.

---@class obm.AiState
---@field behaviour "dead"|"unconscious"|"sleeping"|"combat"|"investigating"|"alerted"|"moving"|"idle"
---@field state "dead"|"unconscious"|"sleeping"|"awake"
---@field awareness number The actor's tension, 0 to 100: 30 strange, 60 suspicious, 100 threatening.
---@field suspicion_level "neutral"|"strange"|"suspicious"|"threatening"
---@field sees_47 boolean
---@field searching boolean
---@field scared boolean
---@field weapon_drawn boolean
---@field target obm.Ref What the actor aims at, 0 for nothing.
---@field look_at obm.Ref What the actor's head tracks, 0 for nothing.
---@field moving boolean True while the actor follows a path.
---@field speed number
---@field script string The actor's scene script, `""` when unknown.
---@field dest_x? number Set while moving.
---@field dest_y? number
---@field dest_z? number

---@class obm.AiObservation
---@field mesh integer Mesh handle in the current scene.
---@field variant integer
---@field outfit string
---@field clothed boolean
---@field sitting boolean
---@field left_hand? obm.Ref
---@field right_hand? obm.Ref
---@field animations string[] Names of animations currently playing.

---@class obm.PathPoint
---@field x number
---@field y number
---@field z number

---@class obm.RoomBounds
---@field x number Centre.
---@field y number
---@field z number
---@field hx number Half size.
---@field hy number
---@field hz number

---@class obm.Room
---@field ref obm.Ref
---@field name string
---@field outside boolean
---@field bounds obm.RoomBounds

---@class obm.CameraPose
---@field x number
---@field y number
---@field z number
---@field fx number Forward unit vector.
---@field fy number
---@field fz number
---@field rx number The picture's right as a unit vector.
---@field ry number
---@field rz number

---@class obm.CameraOverrideOptions
---@field horizontal_fov? number Horizontal field of view in degrees, from 5 to 150.
---@field move_camera? boolean Move the game's own camera too, so rooms and visibility follow it.

---@class obm.SnapshotOptions
---@field max_w? integer Scale the copy down to at most this width.
---@field max_h? integer Scale the copy down to at most this height.
---@field levels? boolean Brighten a dark copy (up to 2.5 times) and set its black point.

---@class obm.HighlightOptions
---@field through_walls? boolean Draw the outline over geometry.
---@field outline_only? boolean No tint.
---@field fill? boolean Tint the visible parts with the colour over their own shading, inside a solid outline.

---@class obm.HighlightStyle
---@field dim? number 0..1, darkens everything that is not highlighted.
---@field saturation? number 0..1, the colour left in the scene (1 untouched, 0 grey); the highlights keep theirs.
---@field vignette? number 0..1
---@field pulse? number 0..1, the outline's brightness.
---@field occluder? obm.Ref A ref, usually 47, whose model hides the outlines behind it.
---@field fill? number 0..1, default 1: how strongly `fill` highlights show, tint and outline. Fade them with it rather than with a darker colour.

---@class obm.AtmosphereOptions
---@field r? number Tint, default 1.
---@field g? number
---@field b? number
---@field brightness? number Offset, default 0.
---@field contrast? number Default 1.
---@field saturation? number Default 1.
---@field bloom? number Extra bloom, default 0.
---@field noise? number Film grain, default 0.

---@class obm.ModelStats
---@field registered integer
---@field overridden integer

---@class obm.Prop
---@field id string
---@field glb string
---@field x number
---@field y number
---@field z number
---@field rx number
---@field ry number
---@field rz number
---@field scale number
---@field solid boolean

---@class obm.ProjectileHit
---@field id string
---@field x number
---@field y number
---@field z number
---@field ref obm.Ref
---@field name string
---@field is_actor boolean

---@class obm.ProjectileOptions
---@field id? string Default `"proj"`.
---@field glb? string Model; a sphere without one.
---@field x? number
---@field y? number
---@field z? number
---@field vx? number
---@field vy? number
---@field vz? number
---@field gravity? number Default -680.
---@field bounce? number Default 0.35, clamped to 0..0.95.
---@field radius? number Default 14.
---@field life? number Seconds, default 5.
---@field color? obm.Rgb Default `0xffaa20`.
---@field on_hit? fun(hit: obm.ProjectileHit)

---@class obm.ActionOptions
---@field label? string Default: the action's id.
---@field x? number
---@field y? number
---@field z? number
---@field geom_ref? obm.Ref An object to follow instead of a fixed position.
---@field radius? number Default 220.
---@field key? string Default `"E"`.

---@class obm.BindingInfo
---@field id string
---@field label string
---@field keys string[] The player's current key names.
---@field pad? string The gamepad button's name.

---@class obm.HudSize
---@field touch boolean Touch overlay is active.
---@field left_handed boolean Touch layout is mirrored.
---@field w number
---@field h number
---@field scale number
---@field pixel number One screen pixel in HUD units (0.5 on a 2x display).

---@class obm.HudImage
---@field id integer
---@field w integer
---@field h integer

---@class obm.HudIconOptions
---@field alpha? number
---@field color? obm.Rgb For `person` and the glyphs `alert`, `trespass`, `health`.
---@field angle? number For `person` and `hitman`, degrees clockwise from up.
---@field hollow? boolean For `person`.

---@class obm.Cheats
---@field god_mode boolean
---@field invisible boolean
---@field infinite_ammo boolean
---@field infinite_clip boolean
---@field time_multiplier number

---@class obm.CheatsPatch
---@field god_mode? boolean
---@field invisible? boolean
---@field infinite_ammo? boolean
---@field infinite_clip? boolean
---@field time_multiplier? number Clamped to 0.2..10.

---@class obm.GhostFrame
---@field t? number Seconds from the start; frames without `t` are 0.1 s apart.
---@field x number
---@field y number
---@field z number

---@class obm.GhostOptions
---@field label? string Default: the ghost's id.
---@field color? obm.Rgb Default `0x38d0ff`.
---@field loop? boolean Default true.
---@field armed? boolean Draws the figure holding a gun.

---@class obm.Contract
---@field id string
---@field title string
---@field author string
---@field scene string
---@field briefing string
---@field kill_method string
---@field disguise string
---@field suit_only boolean
---@field targets string[] Up to 4 names.

---@class obm.ContractDraft
---@field id? string Made from the title when missing.
---@field title? string Default `"Custom Contract"`.
---@field author? string Default `"Agent 47"`.
---@field scene? string Default: the last scene.
---@field briefing? string
---@field kill_method? string Default `"Any Method"`.
---@field disguise? string Default `"Any Disguise"`.
---@field suit_only? boolean
---@field targets? string[] Up to 4 names.

---@class obm.SceneScript
---@field ref obm.Ref
---@field script string
---@field geom string The object's name.

---@class obm.ScriptMessage
---@field target obm.Ref
---@field script string
---@field msg string `""` for a script message, whose id is in `msg_id`.
---@field msg_id integer

---@class obm.ScriptCall
---@field api string
---@field script string
---@field object obm.Ref
---@field args obm.ScriptValue[] Numbers for float parameters, strings for string parameters, unsigned 32-bit integers for integer and REF parameters, addresses for the rest.

---@class obm.HookApiOptions
---@field script? string Only calls from scripts with this name.

---@class obm.ScriptSelf
---@field ref obm.Ref
---@field script string
---@field imports (obm.ScriptValue|nil)[] The script's scene properties in order.
local ScriptSelf = {}

---Pauses the replaced script for that much game time.
---@param seconds number
function ScriptSelf:wait(seconds) end

---@class obm.ScriptReplacement
---@field run? fun(self: obm.ScriptSelf) Runs as a coroutine resumed at every script update.
---@field on_message? table<string, fun(self: obm.ScriptSelf, msg: string)>

---@class obm.MissionSound
---@field file? string A WAV, relative to the mission's folder, then to the mod.
---@field at? string|obm.Ref An object to play it at.
---@field pos? number[] `{ x, y, z }` to play it at.
---@field range? number Default 2500.
---@field volume? number
---@field loop? boolean
---@field scene? integer A sound index of the scene's `.SND`, played by the engine.

---@class obm.MissionSend
---@field to string|obm.Ref
---@field msg string

---@class obm.MissionContext
---@field name? string
---@field index? integer
---@field killed? integer
---@field total? integer
---@field remaining? integer
---@field ref? obm.Ref
---@field room? string
---@field time? number
---@field bodies? integer
---@field source? string
---@field reason? string

---@alias obm.MissionHandler obm.MissionAction|obm.MissionAction[]|fun(mission: obm.Mission, ctx: obm.MissionContext)

---@class obm.MissionAction
---@field text? string An OSD info line; `{name}`-style fields are filled from the context.
---@field warning? string An OSD warning line.
---@field subtitle? string
---@field seconds? number How long the subtitle shows, default 4.
---@field sound? string|obm.MissionSound
---@field objective? integer An objective to complete.
---@field send? obm.MissionSend|obm.MissionSend[]
---@field run? fun(mission: obm.Mission, ctx: obm.MissionContext)
---@field fail? boolean|string Fail the mission, with this locale key if a string.
---@field complete? boolean Complete the mission.

---@class obm.MissionRoomEvent: obm.MissionAction
---@field room string
---@field once? boolean Default true; false repeats every time 47 enters.

---@class obm.MissionTimeEvent: obm.MissionAction
---@field at number Seconds after the start.

---@class obm.MissionEvents
---@field start? obm.MissionHandler
---@field target_killed? obm.MissionHandler
---@field all_targets_killed? obm.MissionHandler
---@field actor_killed? obm.MissionHandler
---@field protected_killed? obm.MissionHandler
---@field enter_room? obm.MissionRoomEvent[]
---@field time? obm.MissionTimeEvent[]
---@field body_found? obm.MissionHandler
---@field exit? obm.MissionHandler
---@field complete? obm.MissionHandler
---@field failed? obm.MissionHandler

---@class obm.MissionTargetDef
---@field name? string The name `obm.world.actors()` reports.
---@field actor? string A different name or a scene path.
---@field objective? integer Default: its position in the list.
---@field on_killed? obm.MissionHandler

---@class obm.MissionExitDef
---@field objects? string|string[] The exits, names or paths.
---@field message? string|string[] What the exits' actions send, default `"M01_ExitPlane"`.
---@field cutsequence? string The escape sequence to start.
---@field cutsequence_message? string Default `"CutSequence_StartScene2"`.
---@field objective? integer Default: the highest target objective + 1.
---@field show? "always"|"never" Default: shown when the last target dies.
---@field at? string An object; 47 coming within `radius` of it uses the exit.
---@field radius? number Default 150.

---@class obm.MissionOptionalDef
---@field type? "no_bodies_found"|"no_witnesses"|"suit_only"
---@field check? fun(mission: obm.Mission): boolean
---@field objective? integer Default: the exit objective + its position.

---@class obm.MissionFailDef
---@field protect? string[] Actors whose death fails the mission.
---@field time_limit? number Seconds.
---@field reason? string A locale key.

---@class obm.MissionDef
---@field targets (string|obm.MissionTargetDef)[] 1 to 8 targets.
---@field exit? obm.MissionExitDef|false False completes the mission when the last target dies.
---@field optional? obm.MissionOptionalDef[]
---@field fail? obm.MissionFailDef
---@field on? obm.MissionEvents
---@field level? string Only act while this custom level is played.
---@field scene? string Only act in this scene (base name).

---@class obm.MissionTarget
---@field index integer
---@field name string
---@field ref? obm.Ref
---@field objective integer
---@field dead boolean

---@class obm.Mission
---@field def obm.MissionDef
---@field targets obm.MissionTarget[]
---@field exits obm.Ref[]
---@field exit_objective integer
---@field time number
---@field escaped boolean
---@field ended boolean
local Mission = {}

---@param number integer
function Mission:complete_objective(number) end

function Mission:complete() end

---@param reason? string
function Mission:fail(reason) end

function Mission:show_exits() end

---@return integer
function Mission:remaining() end

---@alias obm.Event
---| "init"
---| "shutdown"
---| "hot_reload"
---| "scene_loaded"
---| "scene_unload"
---| "inventory_ready"
---| "mission_ready"
---| "mission_restarting"
---| "mission_leaving"
---| "frame"
---| "hud_draw"
---| "ui_draw"
---| "actor_killed"
---| "weapon_fired"
---| "mission_outcome"
---| "cheat_menu"
---| "movie_start"
---| "player_damaged"
---| "actor_damaged"
---| "body_found"
---| "alert_changed"
---| "disguise_changed"
---| "item_picked_up"
---| "item_dropped"
---| "door_changed"
---| "objective_changed"
---| "pause_menu"
---| "game_saved"
---| "game_loaded"
---| "room_changed"
---| "trespass_changed"
---| "recorded_changed"
---| "spotted"
---| "lost_sight"
---| "actor_knocked_out"
---| "actor_woke"
---| "frisk_started"
---| "frisk_ended"
---| "player_killed"
---| "action_performed"
---| "menu_changed"
---| "cutscene_start"
---| "cutscene_end"
---| "movie_end"
---| "actor_fired"
---| "explosion"

---What a damage intercept is told the damage is.
---@alias obm.DamageKind
---| "unknown"
---| "bullet"
---| "unarmed"
---| "chloroform"
---| "strangle"
---| "edged"
---| "cut_throat"
---| "explosion"
---| "melee"
---| "blunt"
---| "large_blunt"
---| "pushed"
---| "fall"
---| "poison"
---| "anaesthetic"
---| "laxative"
---| "aphrodisiac"

---Who a kill counts against: 47, an accident, or someone else.
---@alias obm.KillCredit "player"|"accident"|"other"

---@alias obm.Intercept "damage"|"player_damage"|"suspicion"|"pickup"|"disguise"|"kill"

---What 47 did through the action menu or the action key.
---@alias obm.ActionName
---| "cancel"
---| "door"
---| "strangle"
---| "push"
---| "keyhole"
---| "pickup"
---| "change_clothes"
---| "human_shield"
---| "release"
---| "drag_body"
---| "drop_body"
---| "hide"
---| "grab"
---| "place"
---| "retrieve"
---| "climb_window"
---| "other"

---@class obm
obm = {}

---Writes `[mod:<id>] text` to the SDL log.
---@param text string
function obm.log(text) end

---Writes `[mod:<id>] text` to the SDL log as a warning.
---@param text string
function obm.warn(text) end

---Registers a listener; listeners of one event run in the mods' load order.
---@overload fun(event: "init", fn: fun())
---@overload fun(event: "shutdown", fn: fun())
---@overload fun(event: "hot_reload", fn: fun(scene: string))
---@overload fun(event: "scene_loaded", fn: fun(scene: string))
---@overload fun(event: "scene_unload", fn: fun(scene: string))
---@overload fun(event: "inventory_ready", fn: fun(scene: string))
---@overload fun(event: "mission_ready", fn: fun(scene: string, people_on_map: boolean))
---@overload fun(event: "mission_restarting", fn: fun(scene: string))
---@overload fun(event: "mission_leaving", fn: fun(reason: "restart"|"transition"|"quit", scene: string))
---@overload fun(event: "frame", fn: fun(dt: number))
---@overload fun(event: "hud_draw", fn: fun())
---@overload fun(event: "ui_draw", fn: fun())
---@overload fun(event: "actor_killed", fn: fun(actor: obm.Actor|obm.Ref, kill: obm.Kill?))
---@overload fun(event: "weapon_fired", fn: fun(weapon: obm.Ref))
---@overload fun(event: "mission_outcome", fn: fun(outcome: "complete"|"fail", reason: string))
---@overload fun(event: "cheat_menu", fn: fun())
---@overload fun(event: "movie_start", fn: fun(movie: string, is_intro: boolean))
---@overload fun(event: "player_damaged", fn: fun(damage: number, source: obm.Ref?))
---@overload fun(event: "actor_damaged", fn: fun(actor: obm.Actor|obm.Ref, damage: number, source: obm.Ref?))
---@overload fun(event: "body_found", fn: fun(body: obm.Actor|obm.Ref, finder: obm.Ref?))
---@overload fun(event: "alert_changed", fn: fun(level: obm.SuspicionLevel, previous: obm.SuspicionLevel))
---@overload fun(event: "disguise_changed", fn: fun(outfit: obm.Outfit))
---@overload fun(event: "item_picked_up", fn: fun(item: obm.InventoryItem))
---@overload fun(event: "item_dropped", fn: fun(item: obm.InventoryItem))
---@overload fun(event: "door_changed", fn: fun(door: obm.Door, action: obm.DoorAction))
---@overload fun(event: "objective_changed", fn: fun(index: integer, state: "open"|"completed"|"hidden"))
---@overload fun(event: "pause_menu", fn: fun(open: boolean))
---@overload fun(event: "game_saved", fn: fun(slot: integer|"quick"))
---@overload fun(event: "game_loaded", fn: fun(slot: integer|"quick"))
---@overload fun(event: "room_changed", fn: fun(room: obm.Room, previous: obm.Room?))
---@overload fun(event: "trespass_changed", fn: fun(trespassing: boolean))
---@overload fun(event: "recorded_changed", fn: fun(recorded: boolean))
---@overload fun(event: "spotted", fn: fun(actor: obm.Actor))
---@overload fun(event: "lost_sight", fn: fun(actor: obm.Actor))
---@overload fun(event: "actor_knocked_out", fn: fun(actor: obm.Actor))
---@overload fun(event: "actor_woke", fn: fun(actor: obm.Actor))
---@overload fun(event: "frisk_started", fn: fun(actor: obm.Actor|obm.Ref))
---@overload fun(event: "frisk_ended", fn: fun(actor: obm.Actor|obm.Ref, found: boolean))
---@overload fun(event: "player_killed", fn: fun(source: obm.Ref?))
---@overload fun(event: "action_performed", fn: fun(action: obm.ActionName, object: obm.Ref?))
---@overload fun(event: "menu_changed", fn: fun(menu: obm.MenuWindow?))
---@overload fun(event: "cutscene_start", fn: fun())
---@overload fun(event: "cutscene_end", fn: fun())
---@overload fun(event: "movie_end", fn: fun(movie: string))
---@overload fun(event: "actor_fired", fn: fun(actor: obm.Actor, weapon: obm.Ref))
---@overload fun(event: "explosion", fn: fun(x: number, y: number, z: number, radius: number, object: obm.Ref?))
---@param event obm.Event
---@param fn function
function obm.on(event, fn) end

---Removes a listener this mod registered with that event and function; true when one was found.
---@param event obm.Event
---@param fn function
---@return boolean
function obm.off(event, fn) end

---Asks `fn` before the game does something, and does what it answers instead; interceptors run in the
---mods' load order, each seeing the answer before it, and only once a scene has loaded.
---`damage` and `player_damage`: a number replaces the damage, false cancels it.
---`suspicion`: a number replaces how much of 47's disguise (0 to 1) the actor sees through this tick, false makes it 0.
---`pickup` and `disguise`: false stops 47. `kill`: a credit changes who the kill counts against.
---@overload fun(name: "damage", fn: fun(actor: obm.Actor, damage: number, source: obm.Ref?, kind: obm.DamageKind): number|false|nil)
---@overload fun(name: "player_damage", fn: fun(damage: number, source: obm.Ref?, kind: obm.DamageKind): number|false|nil)
---@overload fun(name: "suspicion", fn: fun(actor: obm.Actor, amount: number): number|false|nil)
---@overload fun(name: "pickup", fn: fun(item: obm.Ref?, name: string): false|nil)
---@overload fun(name: "disguise", fn: fun(outfit: string, from: obm.Actor|obm.Ref|nil): false|nil)
---@overload fun(name: "kill", fn: fun(actor: obm.Actor, credit: obm.KillCredit): obm.KillCredit|nil)
---@param name obm.Intercept
---@param fn function
function obm.intercept(name, fn) end

---Removes an interceptor this mod registered with that name and function; true when one was found.
---@param name obm.Intercept
---@param fn function
---@return boolean
function obm.unintercept(name, fn) end

---Reloads all mods at the start of the next frame.
function obm.reload() end

---Loads `scripts/<name>.lua`, then `<name>.lua`, from the calling mod's package; dots are folders.
---@param name string
---@return any
function require(name) end

---@class obm.scene
obm.scene = {}

---The scene's base name, such as `"M05_Main"`, or `""`.
---@return string
function obm.scene.name() end

---True when a scene is loaded and its name contains `_main` and not `hideout`.
---@return boolean
function obm.scene.is_gameplay() end

---Starts loading a scene, such as `"M05/M05_Main"`; a path of 260 bytes or more raises an error.
---@param path string
function obm.scene.load(path) end

---True while a scene is being unloaded or loaded, with the base name of the scene being loaded.
---@return boolean loading
---@return string? scene
function obm.scene.loading() end

---True while one of the game's menus is open.
---@return boolean
function obm.scene.menu_open() end

---@class obm.gamemode
obm.gamemode = {}

---The active gamemode's id, or nil for the campaign.
---@return string?
function obm.gamemode.active() end

---Ends the game as the pause menu's Quit to launcher does, at the end of
---the frame. A game started from a main-menu gamemode's page goes back to
---that page.
function obm.gamemode.quit_to_launcher() end

---@class obm.level
obm.level = {}

---The id of the custom level being played, or nil.
---@return string?
function obm.level.active() end

---The custom level being played, or nil.
---@return obm.LevelInfo?
function obm.level.info() end

---A JSON file from the mods as a Lua value, or nil.
---@param path string
---@return any
function obm.level.load_json(path) end

---@class obm.config
obm.config = {}

---The setting's current value (boolean, integer, number or string), or `default` when the mod declares no such setting.
---@param key string
---@param default? any
---@return any
function obm.config.get(key, default) end

---Stores a setting and saves it; the value's type must match the setting's.
---@param key string
---@param value boolean|number|string
---@return boolean stored
function obm.config.set(key, value) end

---@class obm.storage
obm.storage = {}

---@alias obm.StorageReadStatus "recovered"|"invalid"|"missing"

---The value stored under `key`, or nil.
---@param key string
---@return any
---@return obm.StorageReadStatus? status Only returned when the primary save could not be read.
function obm.storage.read(key) end

---Writes `value` as JSON to `mod_saves/<id>/<key>.json`; raises an error above 1 MB, above 131,072 values or
---with a table of more than 1,024 string keys.
---@param key string 1 to 63 letters, digits, `_`, `-`, `.`, no `..`.
---@param value any
---@return boolean written
function obm.storage.write(key, value) end

---Deletes what is stored under `key`; true when there was something to delete.
---@param key string
---@return boolean deleted
function obm.storage.delete(key) end

---The keys this mod has stored values under, sorted.
---@return string[]
function obm.storage.keys() end

---@class obm.WorldObjectBounds
---@field min number[]
---@field max number[]

---@class obm.WorldObject
---@field ref obm.Ref
---@field name string
---@field class? string
---@field parent obm.Ref
---@field path string
---@field x number
---@field y number
---@field z number
---@field matrix number[]
---@field local_pos number[]
---@field local_matrix number[]
---@field bounds obm.WorldObjectBounds
---@field radius number
---@field hidden boolean
---@field active boolean
---@field dynamic boolean
---@field static boolean
---@field collision integer
---@field has_object boolean
---@field group boolean

---@class obm.ObjectProperty
---@field name string
---@field class string
---@field type string
---@field value any
---@field writable boolean

---@class obm.world
obm.world = {}

---47, or nil without a player.
---@return obm.Player?
function obm.world.player() end

---Every actor except 47.
---@return obm.Actor[]
function obm.world.actors() end

---The pause map's live icons, as the map shows them on the current difficulty.
---`{ navigation = true }` adds the stairs, ladders, lifts and other navigation symbols.
---`{ animals = true }` adds animal and dead_animal markers.
---@param options? {navigation?: boolean, animals?: boolean}
---@return obm.MapIcon[]
function obm.world.map_icons(options) end

---The pause map's room and area names with their world positions; `current` for the labels on 47's map (his floor).
---@return {text:string, x:number, y:number, z:number, current:boolean}[]
function obm.world.map_labels() end

---Active window and drainpipe guides in world coordinates: the centre, the face 47 climbs (four corners; a window's opening) and the pipe's or window's own models, empty where the level draws the window as part of a wall.
---@return {kind:string, x:number, y:number, z:number, corners:{x:number, y:number, z:number}[], models:obm.Ref[]}[]
function obm.world.traversal_guides() end

---The objects with an action 47 could use within `max_dist` of him (doors, switches, elevator panels, bomb and item spots, items to pick up); people, 47 and carried items left out.
---@param max_dist? number Default 1000.
---@return {ref:obm.Ref, x:number, y:number, z:number, dist:number, pickup:boolean}[]
function obm.world.interactables(max_dist) end

---@param ref obm.Ref
---@return obm.Actor?
function obm.world.actor(ref) end

---Changes an actor's role (`enemy` means `guard`); the map icon and target table follow.
---@param ref obm.Ref
---@param role obm.ActorRole|"enemy"
---@return boolean
function obm.world.set_actor_role(ref, role) end

---Sets an actor's hitpoints.
---@param ref obm.Ref
---@param hp number
---@return boolean
function obm.world.set_actor_hp(ref, hp) end

---Every item outside containers.
---@return obm.Item[]
function obm.world.items() end

---Every item template the scene loads.
---@return obm.ItemTemplate[]
function obm.world.item_templates() end

---Places a new item as if placed in the level; nil when the scene has no such template.
---@param template string
---@param x number
---@param y number
---@param z number
---@param yaw? number Degrees, default 0.
---@return obm.Ref?
function obm.world.spawn_item(template, x, y, z, yaw) end

---Every outfit the scene defines, 47's suit included.
---@return obm.Outfit[]
function obm.world.outfits() end

---Gives the person a gun of that template.
---@param ref obm.Ref
---@param template string
---@return boolean
function obm.world.set_actor_weapon(ref, template) end

---Swaps the positions of two items no one carries.
---@param ref_a obm.Ref
---@param ref_b obm.Ref
---@return boolean
function obm.world.swap_items(ref_a, ref_b) end

---The object with exactly that name, or at that scene path (`"ROOT\Level\Exit"`); nil when there is none.
---@param name_or_path string
---@return obm.Ref?
function obm.world.ref(name_or_path) end

---The first object whose name contains `pattern`; 0 when it has no game object, nil when none matches.
---@param pattern string
---@return obm.Ref?
function obm.world.find_geom(pattern) end

---The lights attached to a mesh or the geometry affected by a scene light.
---@param ref obm.Ref
---@return {ref: obm.Ref, name: string}[]?
function obm.world.light_links(ref) end

---Up to 64 named objects with a mesh within `max_dist` of 47.
---@param max_dist? number Default 1500.
---@return obm.NearbyGeom[]
function obm.world.nearby_geoms(max_dist) end

---The object's world position. An unknown ref returns nothing.
---@param ref obm.Ref
---@param center? boolean Use the centre of its bounds.
---@return number? x
---@return number y
---@return number z
function obm.world.get_pos(ref, center) end

---Moves an object; actors and 47 keep their path-following state.
---@param ref obm.Ref
---@param x number
---@param y number
---@param z number
---@param yaw? number Degrees; also turns 47 or a person, as `set_yaw` does.
---@return boolean
function obm.world.set_pos(ref, x, y, z, yaw) end

---Turns 47 or a person to face `degrees`: 0 faces +Z, 90 faces +X. False for other objects.
---@param ref obm.Ref
---@param degrees number
---@return boolean
function obm.world.set_yaw(ref, degrees) end

---Changes a person's model only: to an outfit (which brings 47's head) or to another person's look.
---@param ref obm.Ref
---@param outfit obm.Ref|string An outfit's ref or name, or another person's ref.
---@return boolean ok
---@return string? error
function obm.world.set_actor_outfit(ref, outfit) end

---Puts an item of a template the scene loads in the person's inventory.
---@param ref obm.Ref
---@param template string
---@return obm.Ref?
function obm.world.give_actor_item(ref, template) end

---The item leaves the person and lies at their feet.
---@param ref obm.Ref
---@param item obm.Ref
---@return boolean
function obm.world.take_actor_item(ref, item) end

---The person's gun (while they own it) and inventory; nil for anything but a person.
---@param ref obm.Ref
---@return obm.ActorItem[]?
function obm.world.actor_items(ref) end

---An explosion; returns the number of actors hit.
---@param x number
---@param y number
---@param z number
---@param radius? number Default 450.
---@param damage? number Default 120.
---@param force? number Default 35.
---@return integer
function obm.world.explode(x, y, z, radius, damage, force) end

---Sends `Investigate` to living actors within `radius`; returns how many.
---@param x number
---@param y number
---@param z number
---@param radius? number Default 800.
---@return integer
function obm.world.distract(x, y, z, radius) end

---The nearest hit against sight collision, actors and props, or nil.
---@param x1 number
---@param y1 number
---@param z1 number
---@param x2 number
---@param y2 number
---@param z2 number
---@return obm.RaycastHit?
function obm.world.raycast(x1, y1, z1, x2, y2, z2) end

---@return obm.Door[]
function obm.world.doors() end

---@param ref obm.Ref
---@return obm.Door?
function obm.world.door(ref) end

---@param ref obm.Ref
---@param action obm.DoorAction
---@param operator? obm.Ref Actor reference for the opening direction. Defaults to the player.
---@return boolean
function obm.world.set_door(ref, action, operator) end

---Security cameras.
---@return obm.SecurityCamera[]
function obm.world.cameras() end

---@param ref obm.Ref
---@param disabled boolean
---@return boolean
function obm.world.set_camera_disabled(ref, disabled) end

---Sends `FireAlarmOn` or `FireAlarmOff` to objects named `*alarm*` or `*siren*`; returns how many.
---@param on boolean
---@return integer
function obm.world.trigger_alarm(on) end

---The object's identity, transform, bounds and flags, or nil for an unknown ref.
---@param ref obm.Ref
---@return obm.WorldObject?
function obm.world.object(ref) end

---The ref of the scene's root group, or nil without a scene.
---@return obm.Ref?
function obm.world.root() end

---The refs directly inside a group (the root for 0); nil for an unknown ref.
---@param ref? obm.Ref
---@return obm.Ref[]?
function obm.world.children(ref) end

---The object's path from the root, the form `obm.world.ref` accepts.
---@param ref obm.Ref
---@return string?
function obm.world.scene_path(ref) end

---The game object's stored properties, most derived class first; nil for an unknown ref or level geometry.
---@param ref obm.Ref
---@return obm.ObjectProperty[]?
function obm.world.props(ref) end

---A property's value by name, or nil and a message.
---@param ref obm.Ref
---@param name string
---@return any value
---@return string? error
function obm.world.get_prop(ref, name) end

---Sets a property; true, or false and a message.
---@param ref obm.Ref
---@param name string
---@param value any
---@return boolean
---@return string? error
function obm.world.set_prop(ref, name, value) end

---Walkable route between two points from the game's pathfinder, or nil when there is none.
---@param x1 number
---@param y1 number
---@param z1 number
---@param x2 number
---@param y2 number
---@param z2 number
---@return obm.PathPoint[]? points
---@return number cost
function obm.world.path(x1, y1, z1, x2, y2, z2) end

---Every room in the scene, backdrops left out.
---@return obm.Room[]
function obm.world.rooms() end

---The room that holds a point, or nil.
---@param x number
---@param y number
---@param z number
---@return obm.Room?
function obm.world.room_at(x, y, z) end

---Height of the first floor below `y_from`, or nil; the second value is the floor object.
---@param x number
---@param z number
---@param y_from? number Default 100000.
---@return number? y
---@return obm.Ref ref
function obm.world.ground_height(x, z, y_from) end

---Actors except 47 within `radius`, nearest first.
---@param x number
---@param y number
---@param z number
---@param radius number
---@return obm.Ref[]
function obm.world.actors_near(x, y, z, radius) end

---@class obm.player
obm.player = {}

---The same as `obm.world.player()`.
---@return obm.Player?
function obm.player.get() end

---47's hitpoints, or 0 without a player.
---@return number
function obm.player.get_health() end

---@param hp number
---@return boolean
function obm.player.set_health(hp) end

---Heals like the game's medkits.
---@param amount? number Default 100.
---@return boolean
function obm.player.heal(amount) end

---Adds money; returns the new balance (0 without a profile).
---@param delta integer
---@return integer
function obm.player.give_money(delta) end

---Queues an item by exact template name; it is added a moment later if the scene loads that template.
---@param template string
---@return boolean queued
function obm.player.give_item(template) end

---Adds an item to the inventory immediately using a template loaded in the current scene.
---@param template string
---@param remaining? integer Syringe doses from 0 to 2, shared by all copies of the same type.
---@return obm.Ref? item
---@return "no_inventory"|"unavailable"|"refused"|"unsupported"|nil error
function obm.player.grant_item(template, remaining) end

---The items 47 carries.
---@return obm.InventoryItem[]
function obm.player.inventory() end

---@param ref obm.Ref
---@return boolean
function obm.player.remove_item(ref) end

---Sets the drawn firearm's magazine (at most full) and, given, the rounds carried for it.
---@param magazine integer
---@param reserve? integer
---@return boolean
function obm.player.set_ammo(magazine, reserve) end

---The outfit 47 wears, or nil.
---@return obm.Outfit?
function obm.player.outfit() end

---47's facing as a unit vector, or nil without a player: test `fx`.
---@return number? fx
---@return number fy
---@return number fz
function obm.player.get_forward() end

---Dresses 47 at once: an outfit's ref or name, or a person's ref for the outfit they wear.
---@param ref_or_name obm.Ref|string
---@return boolean
function obm.player.set_disguise(ref_or_name) end

---Gives 47 the mission's default weapons.
---@return boolean
function obm.player.give_default_weapons() end

---The living person under the crosshair while 47 aims, or nil.
---@return obm.Ref?
function obm.player.aim_target() end

---@class obm.WeaponState
---@field magazine integer Rounds in the magazine.
---@field capacity integer Rounds in a full magazine.
---@field spare boolean 47 carries rounds for it, or ammunition is infinite.
---@field reloading boolean He is reloading.
---@field auto_reload boolean An empty magazine reloads by itself (false with Manual reload only).

---The firearm in 47's right hand, or nil without one.
---@return obm.WeaponState?
function obm.player.weapon_state() end

---Reprisal's ammunition warning for the weapon in 47's right hand: `"RELOADING"`, `"RELOAD"`, `"NO AMMO"` or
---`"LOW AMMO"`, and whether it pulses; nil without one.
---@return string?
---@return boolean? pulsing
function obm.player.ammo_warning() end

---@class obm.LastStand
---@field elapsed number Seconds of game time since it began.
---@field duration number Seconds of game time it lasts.
---@field needed integer Head shots that end it.
---@field kills integer Head shots made.
---@field skip_shown boolean The skip prompt shows (716 ms after the start).
---@field skip_key string `"START"` on a gamepad, `"ESC"` on the keyboard.

---The Reprisal weapons mod's **Scaled last stand** while it runs, or nil.
---@return obm.LastStand?
function obm.player.last_stand() end

---Objects in the current action and pickup lists, preferred action first.
---@return obm.Ref[]
function obm.player.interaction_targets() end

---@class obm.PlayerAction
---@field index integer
---@field kind "action"|"pickup"
---@field action string
---@field text string
---@field ref obm.Ref 0 when the entry acts on no object.

---@class obm.PlayerState
---@field stance "standing"|"crouching"
---@field moving boolean
---@field walking boolean
---@field running boolean
---@field crouching boolean
---@field turning boolean
---@field dragging boolean
---@field aiming boolean
---@field firing boolean
---@field on_ladder boolean
---@field climbing boolean
---@field on_guide boolean
---@field busy boolean A climb, ledge, window, ladder or other linked action.
---@field cutscene boolean
---@field controls boolean False while the game holds 47's controls.
---@field dead boolean
---@field movement string The game's current movement, such as `"base"`, `"ladder"` or `"cut_sequence"`.
---@field vx number Units per second of game time.
---@field vy number
---@field vz number
---@field speed number Horizontal speed.
---@field right_hand obm.InventoryItem?
---@field left_hand obm.InventoryItem?
---@field command "walk"|"face"|""
---@field aim_command boolean
---@field last_result string How the last command ended, such as `"arrived"` or `"stuck"`.
---@field request string `"pending"`, `"done"`, `"refused"`, `"expired"` or `""`.
---@field waypoint integer? During a walk.
---@field waypoints integer? During a walk.
---@field pathfinding boolean? During a walk: false when 47 heads straight for the point.

---Walks 47 to the point along the pathfinder's route, running if `run`; true and the number of waypoints, or false and a message.
---@param x number
---@param y number
---@param z number
---@param run? boolean
---@return boolean ok
---@return integer|string waypoints_or_error
function obm.player.walk_to(x, y, z, run) end

---Ends walk_to, face and aim_at.
function obm.player.stop() end

---@return boolean
function obm.player.is_walking() end

---Turns 47 on the spot toward an object or a point.
---@overload fun(x: number, y: number, z: number): boolean, string?
---@param ref obm.Ref
---@return boolean ok
---@return string? error
function obm.player.face(ref) end

---Points the third-person camera, and the crosshair, at an object or a point.
---@overload fun(x: number, y: number, z: number): boolean, string?
---@param ref obm.Ref
---@return boolean ok
---@return string? error
function obm.player.aim_at(ref) end

---The action and pickup list entries now, cancel left out.
---@return obm.PlayerAction[]
function obm.player.actions() end

---Queues entry `index` of `obm.player.actions()`.
---@param index integer
---@return boolean ok
---@return string? error
function obm.player.do_action(index) end

---Queues the first action or pickup entry for the object.
---@param ref obm.Ref
---@return boolean ok
---@return string? error
function obm.player.use(ref) end

---Queues taking an item from 47's inventory into his hand.
---@param ref obm.Ref
---@return boolean ok
---@return string? error
function obm.player.equip(ref) end

---Queues putting away what 47 holds.
---@return boolean ok
---@return string? error
function obm.player.holster() end

---Holds the crouch control down, or lets it go.
---@param on boolean
---@return boolean ok
---@return string? error
function obm.player.crouch(on) end

---Presses the fire control for one game frame.
---@return boolean ok
---@return string? error
function obm.player.fire() end

---47's movement and the control commands' progress, or nil without 47.
---@return obm.PlayerState?
function obm.player.state() end

---@class obm.mission
obm.mission = {}

---While on, the stock mission completion and failure are suppressed; reset at every scene unload.
---@param on boolean
function obm.mission.set_custom_rules(on) end

---Completes the mission, even with custom rules on.
function obm.mission.complete() end

---Completes every open objective and then the mission.
---@return boolean
function obm.mission.complete_all() end

---@class obm.MissionHoldOptions
---@field timeout? number Seconds in a gameplay scene before the hold lets go by itself; default 15, at most 120.

---Holds the mission: black covers the gameplay scene under the mods' HUD and 47's controls are locked, while the game runs on. Outlasts scene loads; ends with `release`, when the mods stop, or at the timeout.
---@param opts? obm.MissionHoldOptions
function obm.mission.hold(opts) end

---Ends a hold: 47's controls come back and the black fades out.
---@param fade? number Seconds, default 0.35; 0 at once.
function obm.mission.release(fade) end

---True while a hold is on.
---@return boolean
function obm.mission.held() end

---Loads the current scene again, as the pause menu's Restart does; true when queued.
---@return boolean
function obm.mission.restart() end

---Fails the mission, even with custom rules on.
---@param reason? string Default `"Mission Failed"`.
function obm.mission.fail(reason) end

---Seconds since `scene_loaded`.
---@return number
function obm.mission.level_time() end

---The mission's game clock as the end-of-mission screen shows it, in seconds; it stops while the game is paused.
---@return number
function obm.mission.game_time() end

---@param index integer 1 to 6.
---@param text string
function obm.mission.set_objective_text(index, text) end

---@param index integer 1 to 6.
---@param tick? boolean Default true.
function obm.mission.complete_objective(index, tick) end

---Adds an objective until the scene unloads; its number, or nil when the mission has 6.
---@param text string
---@param target? boolean Counts among the mission's targets. Default false.
---@return integer?
function obm.mission.add_objective(text, target) end

---@param text string
---@param exclusive? boolean Default false.
function obm.mission.show_info(text, exclusive) end

---@param text string
---@param exclusive? boolean Default false.
function obm.mission.show_warning(text, exclusive) end

---A mission from a table of targets, exits, objectives and events.
---@param def obm.MissionDef
---@return obm.Mission
function obm.mission.define(def) end

---The ref of an actor by the name `obm.world.actors()` gives it, or nil.
---@param name string|obm.Ref
---@return obm.Ref?
function obm.mission.actor(name) end

---The ref of an object by name or scene path, or nil.
---@param name string|obm.Ref
---@return obm.Ref?
function obm.mission.object(name) end

---The mission's result once it has been completed or failed, until the screens that follow it are gone.
---@return obm.MissionOutcome?
function obm.mission.outcome() end

---The folder of the running level's mission file, or `""`.
---@return string
function obm.mission.dir() end

---Plays a WAV (relative to the mission's folder, then the mod) or a scene sound.
---@param sound string|obm.MissionSound
---@return boolean|integer|nil
function obm.mission.play(sound) end

---Shows text on the OSD or as a subtitle.
---@param text any
---@param kind? obm.TextKind Default `"info"`.
---@param seconds? number For a subtitle, default 4.
function obm.mission.say(text, kind, seconds) end

---@class obm.rating
obm.rating = {}

---The live rating, or nil outside a mission.
---@return obm.Rating?
function obm.rating.live() end

---The built-in rating mod's settings.
---@return boolean show
---@return boolean details
function obm.rating.display() end

---@class obm.difficulty
obm.difficulty = {}

---The difficulty settings in effect, or nil without a profile.
---@return obm.Difficulty?
function obm.difficulty.get() end

---Overrides the fields present in `patch`; one set shared by all mods.
---@param patch obm.DifficultyPatch
function obm.difficulty.set(patch) end

---Removes all overrides, other mods' included.
function obm.difficulty.reset() end

---@class obm.weapons
obm.weapons = {}

---The weapon templates in the scene.
---@return obm.WeaponTemplate[]
function obm.weapons.list() end

---Patches a template: a template ref, a weapon item ref, or part of a template name.
---@param ref_or_name obm.Ref|string
---@param patch obm.WeaponPatch
---@return boolean
function obm.weapons.set_stats(ref_or_name, patch) end

---@class obm.ai
obm.ai = {}

---The same as `obm.world.set_pos`.
---@param ref obm.Ref
---@param x number
---@param y number
---@param z number
---@return boolean
function obm.ai.teleport(ref, x, y, z) end

---Moves the actor straight between 2 to 12 points and loops; with `opts.pathfind`, walks there with the pathfinder.
---@param ref obm.Ref
---@param points obm.PatrolPoint[]
---@param speed? number Default 140; not used with `pathfind`.
---@param opts? obm.PatrolOptions
---@return boolean
function obm.ai.set_patrol(ref, points, speed, opts) end

---@param ref obm.Ref
function obm.ai.clear_patrol(ref) end

---Plays one of the person's animations (`obm.ai.anims`).
---@param ref obm.Ref
---@param name string
---@param opts? obm.AnimOptions
---@return boolean ok
---@return string? error
function obm.ai.play_anim(ref, name, opts) end

---Ends `play_anim`'s lock and a looping upper-body animation.
---@param ref obm.Ref
---@return boolean
function obm.ai.release(ref) end

---The animation names the person can play; nil for anything but a person.
---@param ref obm.Ref
---@param filter? string Only names containing it, ignoring case.
---@return string[]?
function obm.ai.anims(ref, filter) end

---What the person holds falls and their holstered gun drops at their feet.
---@param ref obm.Ref
---@return boolean
function obm.ai.drop_weapon(ref) end

---Marks an actor as an enforcer, with the port's suspicion meter above its head.
---@param ref obm.Ref
---@param on boolean
function obm.ai.set_enforcer(ref, on) end

---@param ref obm.Ref
---@return boolean
function obm.ai.is_enforcer(ref) end

---Marks an actor as an ally that follows 47.
---@param ref obm.Ref
---@param on boolean
function obm.ai.make_ally(ref, on) end

---@param ref obm.Ref
---@return boolean
function obm.ai.is_ally(ref) end

---Sets the enforcer meter, clamped to 0..1.
---@param ref obm.Ref
---@param value number
function obm.ai.set_suspicion(ref, value) end

---The enforcer meter, 0 for an untagged actor.
---@param ref obm.Ref
---@return number
function obm.ai.get_suspicion(ref) end

---Makes the actor take no damage while on (not the fibre wire, the syringe or a cut throat, which kill outright);
---cleared when the scene unloads. True if `ref` names an actor and, turning it on, there was room (64 actors).
---@param ref obm.Ref
---@param on boolean
---@return boolean
function obm.ai.set_invulnerable(ref, on) end

---Whether obm.ai.set_invulnerable turned the actor's invulnerability on.
---@param ref obm.Ref
---@return boolean
function obm.ai.is_invulnerable(ref) end

---The object's facing, or nil for an unknown ref: test `fx`.
---@param ref obm.Ref
---@return number? fx
---@return number fy
---@return number fz
function obm.ai.get_forward(ref) end

---The actor's AI state, or nil for anything that is not an actor.
---@param ref obm.Ref
---@return obm.AiState?
function obm.ai.state(ref) end

---Returns the person's appearance and activity, or nil if the reference is not a person.
---Animation updates may be skipped for distant people.
---@param ref obm.Ref
---@return obm.AiObservation?
function obm.ai.observe(ref) end

---Whether the actor sees the target by the game's own vision check; nil for unknown refs.
---@param ref obm.Ref
---@param target_ref obm.Ref
---@return boolean?
function obm.ai.can_see(ref, target_ref) end

---Sends an awake actor to a point along the pathfinder; true when it got a path.
---@param ref obm.Ref
---@param x number
---@param y number
---@param z number
---@param run? boolean Default false.
---@return boolean
function obm.ai.go_to(ref, x, y, z, run) end

---Cancels the actor's current path; false when it had none.
---@param ref obm.Ref
---@return boolean
function obm.ai.stop(ref) end

---Sends the actor the perception the game sends when it notices 47 at this level.
---@param ref obm.Ref
---@param level "strange"|"suspicious"|"threatening"|"dangerous"
---@return boolean
function obm.ai.alert(ref, level) end

---Knocks an awake actor unconscious the way a sedative does.
---@param ref obm.Ref
---@return boolean
function obm.ai.knock_out(ref) end

---@class obm.dialogue
obm.dialogue = {}

---Shows `SPEAKER:  text` as a subtitle bar and plays `wav_path` if given.
---@param speaker string
---@param text string
---@param wav_path? string Default `""`.
---@param duration? number Seconds, default 4.5.
function obm.dialogue.say(speaker, text, wav_path, duration) end

---@class obm.time
obm.time = {}

---Sets this mod's game time scale, clamped to 0.02..4; the game runs at every mod's product.
---@param scale number
---@param follow_pitch? boolean Default true.
function obm.time.set_scale(scale, follow_pitch) end

---Sets this mod's ceiling on the game time scale, clamped to 0.02..1: the game runs at the lower of it and the scales' product. The audio pitch does not follow it.
---@param scale? number Default 1, which takes it back.
function obm.time.set_scale_cap(scale) end

---The scale in effect, every mod's together.
---@return number
function obm.time.get_scale() end

---Pauses the game and its sound without the pause menu, or releases this pause.
---@param on boolean
function obm.time.pause(on) end

---@return boolean
function obm.time.is_paused() end

---Real seconds since the last frame, at most 0.25.
---@return number
function obm.time.real_dt() end

---Real seconds since the port started.
---@return number
function obm.time.now() end

---The frame limiter's rate in frames a second: the launcher's Frame rate limit, or the display's refresh rate for Match display.
---@return number
function obm.time.frame_limit() end

---@class obm.physics
obm.physics = {}

---Kills an actor, credited to 47, and throws it along `(fx, fy, fz)`.
---@param ref obm.Ref
---@param fx? number Default 0.
---@param fy? number Default 1.
---@param fz? number Default 0.
---@param force? number Default 25.
---@return boolean
function obm.physics.ragdoll(ref, fx, fy, fz, force) end

---@class obm.camera
obm.camera = {}

---Scales the field of view, clamped to 0.5..1.75.
---@param scale number
function obm.camera.set_fov(scale) end

---@param intensity number
---@param duration? number Default 0.35.
function obm.camera.shake(intensity, duration) end

---The camera of the last frame drawn, or nil before the first.
---@return obm.CameraPose?
function obm.camera.get_pose() end

---Puts the camera at `(px, py, pz)` looking at `(tx, ty, tz)` until cleared.
---@param px number
---@param py number
---@param pz number
---@param tx number
---@param ty number
---@param tz number
---@param fov_scale? number Default 1.
---@param opts? obm.CameraOverrideOptions
function obm.camera.set_override(px, py, pz, tx, ty, tz, fov_scale, opts) end

---Gives the camera back to the game.
function obm.camera.clear_override() end

---@class obm.lights
obm.lights = {}

---Multiplies the world lighting by `(r, g, b)`.
---@param r number
---@param g number
---@param b number
function obm.lights.set_global(r, g, b) end

---@param on boolean
function obm.lights.set_blackout(on) end

---A glow at the centre of the screen, drawn only during a blackout.
---@param on boolean
---@param intensity? number Default 0.85.
function obm.lights.set_flashlight(on, intensity) end

---Places or updates a point light.
---@param id string
---@param x number
---@param y number
---@param z number
---@param r? number Default 1.0.
---@param g? number Default 0.92.
---@param b? number Default 0.75.
---@param radius? number Default 650, at least 20.
---@param intensity? number Default 2.2.
---@param surface? boolean Light each pixel of static geometry and hide the source marker.
---@return boolean
function obm.lights.add_point(id, x, y, z, r, g, b, radius, intensity, surface) end

---Places or updates a spot light along `(dx, dy, dz)`.
---@param id string
---@param x number
---@param y number
---@param z number
---@param dx number
---@param dy number
---@param dz number
---@param r? number Default 1.0.
---@param g? number Default 0.95.
---@param b? number Default 0.85.
---@param radius? number Default 1100, at least 40.
---@param angle? number Half-angle in degrees, default 32, clamped to 5..85.
---@param intensity? number Default 3.0.
---@param surface? boolean Light each pixel of static geometry and hide the source marker.
---@return boolean
function obm.lights.add_spot(id, x, y, z, dx, dy, dz, r, g, b, radius, angle, intensity, surface) end

---@param id string
function obm.lights.remove(id) end

---Removes all dynamic lights.
function obm.lights.clear() end

---Ends the tint, blackout and flashlight; dynamic lights stay.
function obm.lights.reset() end

---@class obm.fx
obm.fx = {}

---Outlines and tints a character this frame; call it from `frame` every frame.
---@param ref obm.Ref
---@param rgb? obm.Rgb Default `0xffffff`.
---@param opts? obm.HighlightOptions
---@return boolean
function obm.fx.highlight(ref, rgb, opts) end

---The highlight style for this frame.
---@param opts obm.HighlightStyle
function obm.fx.set_highlight_style(opts) end

---Highlights a character or object this frame as Reprisal does: `fill` blended over its visible parts inside a 2-pixel (at 1080 lines) `outline`. Up to 8 colour pairs a frame.
---@param ref obm.Ref
---@param fill number[] `{ r, g, b, a }`, 0..1.
---@param outline number[] `{ r, g, b, a }`, 0..1.
---@param subobjects? integer[] Sub-object numbers (0 to 31): only those meshes of the object's own prim, none of its children's. Default: the whole object.
---@return boolean
function obm.fx.highlight_overlay(ref, fill, outline, subobjects) end

---Screen-space particles; any other kind stops them.
---@param kind obm.Weather|string
---@param intensity? number Default 1.0, clamped to 0..2.
function obm.fx.set_weather(kind, intensity) end

---@class obm.atmosphere
obm.atmosphere = {}

---A colour grade; each field is kept from the last call.
---@param opts obm.AtmosphereOptions
function obm.atmosphere.set(opts) end

---Ends the grade.
function obm.atmosphere.reset() end

---@class obm.shader
obm.shader = {}

---A built-in post-process shader; any other name ends the shader.
---@param name obm.ShaderPreset|string
---@param params? number[] Up to 4 numbers.
function obm.shader.set_preset(name, params) end

---A fragment shader from the mods: SPIR-V on Vulkan, MSL on Metal (entry point `PSMain`); none on Direct3D 12.
---@param spv_path? string
---@param msl_path? string
---@param params? number[] Up to 4 numbers.
function obm.shader.load_custom(spv_path, msl_path, params) end

---Ends the preset or custom shader.
function obm.shader.clear() end

---@class obm.audio
obm.audio = {}

---@param wav_path string
---@param volume? number Default 0.85.
---@param loop? boolean Default false.
---@param emitter? string Scene-local voice name, up to 63 bytes.
---@return boolean started
function obm.audio.play(wav_path, volume, loop, emitter) end

---Panned and attenuated against the listener; silent beyond `range`.
---@param wav_path string
---@param x number
---@param y number
---@param z number
---@param range? number Default 1200.
---@param volume? number Default 1.0.
---@param loop? boolean Default false.
---@param emitter? string Scene-local voice name, up to 63 bytes.
---@return boolean started
function obm.audio.play_3d(wav_path, x, y, z, range, volume, loop, emitter) end

---@param emitter string
---@param volume number
---@param fade_seconds? number
---@return boolean
function obm.audio.emitter_gain(emitter, volume, fade_seconds) end

---@param emitter string
---@param fade_seconds? number
---@return boolean
function obm.audio.stop_emitter(emitter, fade_seconds) end

---The named voice follows the object each frame; ref 0 detaches it.
---@param emitter string
---@param ref obm.Ref
---@return boolean
function obm.audio.attach(emitter, ref) end

---@param emitter string
---@return boolean
function obm.audio.detach(emitter) end

---@class obm.music
obm.music = {}

---@return obm.MusicState?
function obm.music.state() end

---Plays a track as the level's event music.
---@param track string|integer A name such as "Exploration", or 0 to 62.
---@return boolean ok
---@return string? error
function obm.music.play(track) end

---@param fade? number Seconds, default 2.
---@return boolean
function obm.music.stop(fade) end

---While on, the action music does not start.
---@param on boolean
---@return boolean
function obm.music.prevent_action(on) end

---@class obm.map
obm.map = {}

---@param id string
---@param ref obm.Ref
---@param kind obm.MapIconKindName
---@param override? boolean Replace the object's existing icon until this entry is removed.
---@return boolean ok
---@return string? error
function obm.map.add_icon(id, ref, kind, override) end

---@param id string
---@param ref_or_xyz obm.Ref|{x:number, y:number, z:number}|number[]
---@param text string
---@param color? integer 0xRRGGBB, default white.
---@return boolean ok
---@return string? error
function obm.map.add_label(id, ref_or_xyz, text, color) end

---@param id string
---@return boolean
function obm.map.remove(id) end

function obm.map.clear() end

---Pitch of game and mod audio, clamped to 0.25..2.5; it stops following the time scale.
---@param scale? number Default 1.
function obm.audio.set_pitch(scale) end

---Starts a looping layer, or with `wav_path` `""` fades an existing layer to `volume`.
---@param name string
---@param wav_path? string Default `""`.
---@param volume? number Default 1.0.
---@param fade? number Seconds, default 1.5.
---@return boolean
function obm.audio.set_music_layer(name, wav_path, volume, fade) end

---Stops all mod voices and layers and resets the pitch.
function obm.audio.stop_all() end

---Scales the level's music and the music its emitters play (a club's, a radio's) until called again; music that starts later plays at full volume, so call it every frame while lowered.
---@param music? number 0..1, default 1.
---@param emitters? number 0..1, default `music`.
---@return boolean
function obm.audio.duck_music(music, emitters) end

---Lowers the highs of the game's sounds to `gain` (1 is unchanged), as an OpenAL
---low-pass filter's high-frequency gain, easing there over 0.05 s. It lasts until
---called again.
---@param gain number
function obm.audio.set_high_gain(gain) end

---@class obm.models
obm.models = {}

---Draws the meshes of the object `ref`, or of every object whose name contains `pattern`, with a `.glb`; returns how many.
---@param ref_or_pattern obm.Ref|string
---@param glb_path string
---@return integer
function obm.models.replace(ref_or_pattern, glb_path) end

---Ends all replacements.
function obm.models.clear() end

---@return obm.ModelStats
function obm.models.stats() end

---@class obm.props
obm.props = {}

---Places a prop, or updates an existing `id`; rotations in degrees.
---@param id string
---@param glb_path string
---@param x number
---@param y number
---@param z number
---@param rx? number Default 0.
---@param ry? number Default 0.
---@param rz? number Default 0.
---@param scale? number Default 1.
---@param solid? boolean Default true.
---@return boolean
function obm.props.spawn(id, glb_path, x, y, z, rx, ry, rz, scale, solid) end

---Moves an existing prop; omitted values take the defaults, not the old ones.
---@param id string
---@param x number
---@param y number
---@param z number
---@param rx? number Default 0.
---@param ry? number Default 0.
---@param rz? number Default 0.
---@param scale? number Default 1.
---@param solid? boolean Default true.
---@return boolean
function obm.props.set_transform(id, x, y, z, rx, ry, rz, scale, solid) end

---@param id string
---@return boolean removed
function obm.props.remove(id) end

---Every prop in the scene: all mods' props, and projectiles drawn with a model.
---@return obm.Prop[]
function obm.props.list() end

---@class obm.draw3d
obm.draw3d = {}

---Draws a line this frame; with `xray`, over geometry.
---@param x1 number
---@param y1 number
---@param z1 number
---@param x2 number
---@param y2 number
---@param z2 number
---@param rgb? obm.Rgb Default `0xff3030`.
---@param alpha? number Default 1.0.
---@param xray? boolean Default false.
function obm.draw3d.line(x1, y1, z1, x2, y2, z2, rgb, alpha, xray) end

---A box with half-extents `hx, hy, hz`.
---@param cx number
---@param cy number
---@param cz number
---@param hx number
---@param hy number
---@param hz number
---@param rgb? obm.Rgb Default `0x38d0ff`.
---@param alpha? number Default 0.75.
---@param xray? boolean Default false.
function obm.draw3d.box(cx, cy, cz, hx, hy, hz, rgb, alpha, xray) end

---@param cx number
---@param cy number
---@param cz number
---@param radius number
---@param rgb? obm.Rgb Default `0xffaa20`.
---@param alpha? number Default 0.85.
---@param xray? boolean Default false.
function obm.draw3d.sphere(cx, cy, cz, radius, rgb, alpha, xray) end

---A flat fan on the ground plane along the horizontal part of `(dx, dy, dz)`.
---@param x number
---@param y number
---@param z number
---@param dx number
---@param dy number
---@param dz number
---@param length number
---@param half_angle? number Degrees, default 35.
---@param rgb? obm.Rgb Default `0x38e070`.
---@param alpha? number Default 0.55.
---@param xray? boolean Default false.
function obm.draw3d.cone(x, y, z, dx, dy, dz, length, half_angle, rgb, alpha, xray) end

---A horizontal ring.
---@param cx number
---@param cy number
---@param cz number
---@param radius number
---@param rgb? obm.Rgb Default `0x38d0ff`.
---@param alpha? number Default 0.9.
---@param xray? boolean Default false.
function obm.draw3d.circle(cx, cy, cz, radius, rgb, alpha, xray) end

---A simple 175-unit figure.
---@param x number
---@param y number
---@param z number
---@param yaw? number Radians, default 0.
---@param stride? number The walk phase, default 0.
---@param suit_rgb? obm.Rgb Default `0x1c1e24`.
---@param tie_rgb? obm.Rgb Default `0xc81822`.
---@param gun? boolean Default false.
function obm.draw3d.avatar(x, y, z, yaw, stride, suit_rgb, tie_rgb, gun) end

---@class obm.projectiles
obm.projectiles = {}

---@param opts obm.ProjectileOptions
---@return boolean spawned
function obm.projectiles.spawn(opts) end

---Removes all projectiles.
function obm.projectiles.clear() end

---@class obm.actions
obm.actions = {}

---Shows `[KEY]  LABEL` near the action and calls `fn(id)` when the key is pressed; the same id replaces it.
---@param id string
---@param opts obm.ActionOptions
---@param fn fun(id: string)
---@return boolean registered
function obm.actions.register(id, opts, fn) end

---Enables or disables this mod's action and resets its hold progress.
---@param id string
---@param enabled boolean
---@return boolean found False if this mod has no action with that id.
function obm.actions.set_enabled(id, enabled) end

---@param id string
function obm.actions.unregister(id) end

---Removes all actions.
function obm.actions.clear() end

---@class obm.input
obm.input = {}

---True while the key is held; key names are SDL scancode names (`"F7"`, `"Left Shift"`).
---@param key string
---@return boolean
function obm.input.is_down(key) end

---True during the frame the key went down.
---@param key string
---@return boolean
function obm.input.just_pressed(key) end

---True while any key or the button of the binding is held.
---@param id string
---@param mod_id? string Another mod's binding.
---@return boolean
function obm.input.binding_down(id, mod_id) end

---True during the frame the binding went down.
---@param id string
---@param mod_id? string
---@return boolean
function obm.input.binding_pressed(id, mod_id) end

---True during the frame the binding came up.
---@param id string
---@param mod_id? string
---@return boolean
function obm.input.binding_released(id, mod_id) end

---The binding with the player's current keys and button, or nil.
---@param id string
---@param mod_id? string
---@return obm.BindingInfo?
function obm.input.binding_info(id, mod_id) end

---The mouse movement this frame, 0 while the debug overlay or mod UI takes the mouse.
---@return number dx
---@return number dy
function obm.input.mouse_delta() end

---@return boolean
function obm.input.pad_connected() end

---The axis: -1..1 for the sticks (with the dead zone), 0..1 for the triggers; 0 without a gamepad.
---@param name obm.PadAxis
---@return number
function obm.input.pad_axis(name) end

---True while an SDL gamepad button (`"a"`, `"leftshoulder"`) is held.
---@param button string
---@return boolean
function obm.input.pad_down(button) end

---True during the frame the gamepad button went down.
---@param button string
---@return boolean
function obm.input.pad_pressed(button) end

---While Reprisal's JUMP DOWN prompt applies (the modern controller layout drives 47 from the pad, the modern keyboard and mouse layout from the keyboard, or the Reprisal touch layout drives him, on a ladder, drainpipe or climbing wall, where holding the right stick, the layout's Crouch (Ctrl by default) or the crouch button drops him), the label of that button ("RS", "R3", Crouch's key or mouse button such as "CTRL", or "crouch" on touch) and true when it is a key; else nil.
---@return string|nil label
---@return boolean|nil is_key
function obm.input.fast_descend_prompt() end

---True while the left mouse button is held, or a finger is on a touch screen.
---@return boolean
function obm.input.pointer_down() end

---Scales 47's look and aim speed, 0..4; each mod has its own and they multiply.
---@param scale number
function obm.input.set_look_scale(scale) end

---@class obm.hud
obm.hud = {}

---The game's suspicion bar, 0 to 100, as its health and suspicion display fills it.
---@return number
function obm.hud.suspicion_meter() end

---Whether the game shows its crosshair.
---@return boolean
function obm.hud.crosshair_shown() end

---The game picture's size in HUD pixels.
---@return obm.HudSize
function obm.hud.size() end

---Draw the current item sprite centered in the supplied box, or the named item template's. Returns true if available.
---@param x number
---@param y number
---@param width number
---@param height number
---@param template? string An item template name, for an item 47 does not hold.
---@param alpha? number Default 1.
---@return boolean?
function obm.hud.weapon_icon(x, y, width, height, template, alpha) end

---A white side view of the held item's own 3D model, centred on `x, y` and
---fitted to the box, or of the item template named once 47 has held it. Its
---longest side runs across: a weapon with the muzzle right and the grip
---down, anything else showing the side that fills the box best, with its
---handle or thicker end left and a blade's back up. Returns true and the
---picture's width and height when drawn.
---@param x number
---@param y number
---@param width number
---@param height number
---@param template? string An item template name.
---@param alpha? number Default 1.
---@return boolean drawn
---@return number? width
---@return number? height
function obm.hud.item_silhouette(x, y, width, height, template, alpha) end

---Draw the walkable floor or the current pause map on a camera-oriented circular radar.
---@param x number
---@param y number
---@param radius number Screen pixels.
---@param range number World units from 47 to the rim.
---@param color integer RGB.
---@param alpha? number
---@param offset_x? number Where 47 sits relative to the centre, in pixels, for a radar that looks ahead. Default 0.
---@param offset_y? number Default 0.
---@param use_map? boolean Use the level's map geometry and colours when available. Default false.
function obm.hud.floorplan(x, y, radius, range, color, alpha, offset_x, offset_y, use_map) end

---@param x number
---@param y number
---@param w number
---@param h number
---@param rgb obm.Rgb
---@param alpha? number Default 1.
function obm.hud.rect(x, y, w, h, rgb, alpha) end

---@param x number
---@param y number
---@param w number
---@param h number
---@param rgb obm.Rgb
---@param alpha? number Default 1.
---@param thickness? number Default 1.5.
function obm.hud.rect_outline(x, y, w, h, rgb, alpha, thickness) end

---The game's dark band with red rules.
---@param x number
---@param y number
---@param w number
---@param h number
---@param alpha? number Default 1.
function obm.hud.band(x, y, w, h, alpha) end

---@alias obm.HudFont boolean|"condensed"|"body"|"heavy"

---Text in one of the HUD fonts: `true` or `"condensed"` (Barlow Condensed
---SemiBold), `false` or `"body"` (Barlow Medium), or `"heavy"`, Reprisal's
---lettering (Barlow Condensed Bold at nine tenths of its width).
---@param x number
---@param y number
---@param size number Pixels.
---@param rgb obm.Rgb
---@param alpha number
---@param text string
---@param font? obm.HudFont Default true.
---@param shadow? boolean Default true.
function obm.hud.text(x, y, size, rgb, alpha, text, font, shadow) end

---The text's size in pixels; works anywhere.
---@param size number
---@param text string
---@param font? obm.HudFont Default true.
---@return number w
---@return number h
function obm.hud.text_size(size, text, font) end

---@param x1 number
---@param y1 number
---@param x2 number
---@param y2 number
---@param rgb obm.Rgb
---@param alpha? number Default 1.
---@param thickness? number Default 1.5.
function obm.hud.line(x1, y1, x2, y2, rgb, alpha, thickness) end

---@param cx number
---@param cy number
---@param radius number
---@param rgb obm.Rgb
---@param alpha? number Default 1.
---@param filled? boolean Default true.
---@param thickness? number Default 1.5.
---@param segments? integer Default 0: the renderer chooses from the radius.
function obm.hud.circle(cx, cy, radius, rgb, alpha, filled, thickness, segments) end

---A stroked arc; angles in degrees, 0 to the right, growing clockwise.
---@param cx number
---@param cy number
---@param radius number
---@param from number
---@param to number
---@param rgb obm.Rgb
---@param alpha? number Default 1.
---@param thickness? number Default 1.5.
---@param segments? integer Default 32.
function obm.hud.arc(cx, cy, radius, from, to, rgb, alpha, thickness, segments) end

---3 to 64 points. Filled takes any simple polygon, convex or not, in either
---winding; an outline is closed and stroked inside the shape.
---@param points number[] `{ x1, y1, x2, y2, ... }`
---@param rgb obm.Rgb
---@param alpha? number Default 1.
---@param filled? boolean Default true.
---@param thickness? number Default 1.5.
function obm.hud.polygon(points, rgb, alpha, filled, thickness) end

---A rectangle whose opacity runs from left to right.
---@param x number
---@param y number
---@param w number
---@param h number
---@param rgb obm.Rgb
---@param left_alpha number
---@param right_alpha number
function obm.hud.gradient_rect(x, y, w, h, rgb, left_alpha, right_alpha) end

---A ring between two radii whose opacity runs from the inner edge to the outer one; `inner` 0 fills the disc.
---@param x number
---@param y number
---@param inner number
---@param outer number
---@param rgb obm.Rgb
---@param inner_alpha number
---@param outer_alpha number
---@param segments? integer Default 64.
function obm.hud.radial_gradient(x, y, inner, outer, rgb, inner_alpha, outer_alpha, segments) end

---Shows later HUD drawing only inside the rectangle (and any clip already pushed) until `obm.hud.pop_clip()`. The edges snap to the nearest screen pixel, so clips that meet leave no gap.
---@param x number
---@param y number
---@param w number
---@param h number
function obm.hud.push_clip(x, y, w, h) end

---Ends the latest `obm.hud.push_clip`. Clips still pushed when `hud_draw` returns are removed.
function obm.hud.pop_clip() end

---One of the port's HUD icons centred on `x, y`.
---@param name obm.HudIcon
---@param x number
---@param y number
---@param size number Half-size.
---@param options? obm.HudIconOptions
function obm.hud.icon(name, x, y, size, options) end

---A bar filled to `frac` (0..1).
---@param x number
---@param y number
---@param w number
---@param h number
---@param frac number
---@param fg? obm.Rgb Default `0xc81822`.
---@param bg? obm.Rgb Default `0x18181b`.
---@param alpha? number Default 0.9.
function obm.hud.progress_bar(x, y, w, h, frac, fg, bg, alpha) end

---Loads a PNG; the same path returns the same image. Works anywhere.
---@param png_path string
---@return obm.HudImage?
function obm.hud.load_image(png_path) end

---Draws a loaded image.
---@param id integer
---@param x number
---@param y number
---@param w number
---@param h number
---@param alpha? number Default 1.
function obm.hud.image(id, x, y, w, h, alpha) end

---Draw a rectangle of a loaded image. Source coordinates are in image pixels.
---@param id integer
---@param x number
---@param y number
---@param w number
---@param h number
---@param sx number
---@param sy number
---@param sw number
---@param sh number
---@param angle? number Clockwise degrees around the centre.
---@param alpha? number Default 1.
---@param rgb? obm.Rgb Tint, default white.
function obm.hud.image_region(id, x, y, w, h, sx, sy, sw, sh, angle, alpha, rgb) end

---Copies part of the game picture into an image: the scene only, without the HUD and mod drawings. The copy is taken from the picture the coming frame draws, so a camera set this frame (`obm.camera.set_override`) is in it; `image_ready` turns true once it is taken. Taking the same name again replaces that image's picture and keeps its id. `nil` past 32 images. Works anywhere.
---@param name string Per mod.
---@param x number
---@param y number
---@param w number
---@param h number
---@param opts? obm.SnapshotOptions
---@return obm.HudImage?
function obm.hud.snapshot(name, x, y, w, h, opts) end

---`true` once an image has a picture: a loaded PNG, or a snapshot that has been taken. Works anywhere.
---@param id integer
---@return boolean
function obm.hud.image_ready(id) end

---The game's target icon.
---@param x number
---@param y number
---@param size number
---@param alpha? number Default 1.
function obm.hud.icon_target(x, y, size, alpha) end

---The screen point of a world point: `sx, sy, true` on screen, `nil, nil, false` otherwise; test `on_screen`. Works anywhere.
---@param x number
---@param y number
---@param z number
---@return number sx
---@return number sy
---@return boolean on_screen
function obm.hud.world_to_screen(x, y, z) end

---A point of the game's 512 x 448 logical screen in HUD pixels. Works anywhere.
---@param x number
---@param y number
---@return number sx
---@return number sy
function obm.hud.logical_to_screen(x, y) end

---Where a box of w x h goes so that mods' boxes do not overlap: each corner keeps a stack that starts clear of the game's HUD and grows away from the corner, one box after another in the mods' draw order. Call it in hud_draw every frame the box shows.
---@param w number
---@param h number
---@param corner? "top_left"|"top_right"|"bottom_left"|"bottom_right" Default "top_right".
---@return number x
---@return number y
function obm.hud.place(w, h, corner) end

---How far, in logical pixels, the corner HUD elements move out with widescreen anchoring.
---@return number
function obm.hud.edge_shift() end

---True while the game draws its own HUD.
---@return boolean
function obm.hud.game_hud_shown() end

---@class obm.HudPrompt
---@field text string The prompt in capitals.
---@field kind "action"|"pickup"|"drop"|"container"
---@field action string What it does: "door", "strangle", "push", "keyhole", "pickup", "change_clothes", "human_shield", "release", "drag_body", "drop_body", "hide", "grab", "place", "retrieve", "exit_keyhole", "exit_closet", "talk", "cancel" or "action".
---@field selected boolean The focused entry of an open list.
---@field open boolean The list is held open.
---@field more boolean A closed list with further choices.
---@field key? string The key, with keyboard and mouse prompts.
---@field pad? string The PS2 button name ("cross", "circle", "square", "triangle", ...).
---@field button? string The controller's own label ("A", "RB"), or nil for a PlayStation symbol.
---@field hold? boolean With the modern pad layout: the button acts when held (the disguise, dragging a body, placing or retrieving).
---@field x? number The object's world position, when the prompt is about a person or an item.
---@field y? number
---@field z? number
---@field person? boolean

---The game's interaction prompts now: the action list (its first entry, every entry while held open, or with the modern pad layout one entry per button), the pickup list, the open container list, and the drop prompt while 47 drags a body.
---@param all_drops? boolean Also the drop prompt for a held item.
---@return obm.HudPrompt[]
function obm.hud.actions(all_drops) end

---True when the port runs with `OPENBLOOD_HUD_PREVIEW=1`.
---@return boolean
function obm.hud.preview() end

---Hides or shows a stock HUD element.
---@param element obm.HudElement
---@param visible boolean
function obm.hud.set_vanilla_visible(element, visible) end

---False when a mod has hidden the element.
---@param element obm.HudElement
---@return boolean
function obm.hud.vanilla_visible(element) end

---The game's whole on-screen display, as the cheat menu's Show OSD switches it.
---@param on boolean
function obm.hud.set_osd_visible(on) end

---@return boolean
function obm.hud.osd_visible() end

---Whether the game's HUD draws its weapon display, and whether that display shows an item (it draws only then).
---@return boolean drawn
---@return boolean showing_item
function obm.hud.weapon_display() end

---When Reprisal's view reticle shows: 47 alive, no weapon crosshair, the crosshair option on and not forced off, and not reloading.
---@return boolean
function obm.hud.view_reticle() end

---Stops the HUD's current sound and plays sound `id` of the game's HUD sound set (EOSDSound) once, as the game's HUD does; the looped sounds (20 and 21, the binoculars' zoom) also play once. Ids outside the set are ignored.
---@param id integer
function obm.hud.osd_sound(id) end

---@class obm.InstinctObject
---@field ref integer
---@field category "object"|"climbable"
---@field dist number Between 47's origin and the object's.
---@field subobjects? integer[] The mesh sub-objects to highlight; nil for all.

---@class obm.InstinctState
---@field cut_sequence boolean A cut sequence camera runs.
---@field camera boolean 47's camera is in a mode other than third or first person (scope, keyhole, closet, binoculars and the other scripted cameras).
---@field map boolean The map is open.
---@field pickup boolean The pickup menu is open.
---@field injecting boolean 47 uses the syringe on an item.
---@field touch boolean The touch controls are in use.
---@field input boolean 47's input control takes input.

---@class obm.InstinctDuckEntry
---@field [1] string The sound object's name.
---@field volume number Times what the music controller gives it; 1 restores it.
---@field all? boolean Every sound object of that name, not only the first.

---@class obm.instinct
obm.instinct = {}

---The objects Instinct shows now, nearest first: the trackers of objects with an action, security cameras, explosion controllers and bomb places, as the objects file corrects them, within `range` of 47. Characters are the caller's (`obm.world.actors`).
---@param range? number Default 1000 (InstinctModeRange).
---@return obm.InstinctObject[]
function obm.instinct.objects(range) end

---What refuses Instinct now, or nil without 47.
---@return obm.InstinctState?
function obm.instinct.state() end

---Stops the HUD's current sound and plays Reprisal's Instinct sound for turning on (HUD sound 16) or off (17).
---@param on boolean
function obm.instinct.sound(on) end

---After `obm.audio.duck_music(music, emitters)`, lowers the level's sound objects of the given names further, as Reprisal's Instinct does on M00 and M01.
---@param entries obm.InstinctDuckEntry[]
---@param music? number 0..1, default 1.
---@param emitters? number 0..1, default `music`.
function obm.instinct.duck_emitters(entries, music, emitters) end

---@class obm.gaze
obm.gaze = {}

---The object 47 gazes at, the geom its highlight goes on (an objects file entry's model for a linked action) and that model's sub-objects to highlight (nil for all); nil when nothing is gazed at or the interaction mod's gaze option is off. The highlight is nil for 47's own items and for an entry with `"gaze_highlight": false`.
---@return integer? gazed
---@return integer? highlight
---@return integer[]? subobjects
function obm.gaze.target() end

---The pickup menu's selected object (its first entry while it is closed) and whether the menu is open, or nil.
---@return integer? ref
---@return boolean? open
function obm.gaze.pickup() end

---@class obm.ui
obm.ui = {}

---Shows or hides the mod UI (one switch for all mods).
---@param on boolean
function obm.ui.set_visible(on) end

---@return boolean
function obm.ui.is_visible() end

---True when the window is open and not collapsed; call `end_window` whatever it returns.
---@param title string
---@param x? number Default 32.
---@param y? number Default 32.
---@param w? number Default 380.
---@param h? number Default 420.
---@return boolean
function obm.ui.begin_window(title, x, y, w, h) end

function obm.ui.end_window() end

---@param text string
function obm.ui.text(text) end

function obm.ui.separator() end

---@param text string
function obm.ui.text_disabled(text) end

---@param text string
function obm.ui.text_wrapped(text) end

---Puts the next widget on the same line.
---@param offset? number Pixels from the window's left edge when not 0, default 0.
---@param spacing? number Default -1.
function obm.ui.same_line(offset, spacing) end

---True the frame it is clicked.
---@param label string
---@return boolean
function obm.ui.button(label) end

---True the frame it is clicked.
---@param label string
---@return boolean
function obm.ui.small_button(label) end

---@param label string
---@param value boolean
---@return boolean new_value
---@return boolean changed
function obm.ui.checkbox(label, value) end

---@param label string
---@param value number
---@param min number
---@param max number
---@param format? string Default `"%.3f"`; one float conversion (f, e or g), anything else is replaced by the default.
---@return number new_value
---@return boolean changed
function obm.ui.slider_float(label, value, min, max, format) end

---@param label string
---@param value integer
---@param min integer
---@param max integer
---@return integer new_value
---@return boolean changed
function obm.ui.slider_int(label, value, min, max) end

---@param label string
---@param index integer 1-based.
---@param items string[]
---@return integer new_index
---@return boolean changed
function obm.ui.combo(label, index, items) end

---@param pixels number
function obm.ui.set_next_item_width(pixels) end

---True while the section is expanded.
---@param label string
---@param open? boolean The first state, default false.
---@return boolean
function obm.ui.collapsing_header(label, open) end

---@param id string
function obm.ui.open_popup(id) end

---True while the popup is open; draw it before `end_popup`.
---@param id string
---@return boolean
function obm.ui.begin_popup(id) end

function obm.ui.end_popup() end

function obm.ui.close_popup() end

---Greys out and blocks the widgets until `end_disabled`.
---@param disabled? boolean Default true.
function obm.ui.begin_disabled(disabled) end

function obm.ui.end_disabled() end

---A text field.
---@param label string
---@param text? string
---@param max_length? integer Default 63.
---@return string new_text
---@return boolean changed
function obm.ui.input_text(label, text, max_length) end

---True when the text is on the system clipboard.
---@param text string
---@return boolean
function obm.ui.copy_to_clipboard(text) end

---@class obm.TaskInfo
---@field id integer
---@field running boolean
---@field wait "seconds"|"real_seconds"|"frames"|"none"
---@field left number

---Functions that run across frames, resumed just before `frame` fires.
---@class obm.task
obm.task = {}

---Starts `fn(...)` as a task at once; its id. At most 32 per mod and 128 in all.
---@overload fun(fn: fun(...): any, ...: any): integer
---@param fn fun(): any
---@return integer
function obm.task.run(fn) end

---Inside a task: waits for that much game time (0 by default: the next frame).
---@param seconds? number
function obm.task.wait(seconds) end

---Inside a task: waits for that much real time.
---@param seconds? number
function obm.task.wait_real(seconds) end

---Inside a task: waits for `n` frames (1 by default), counting paused frames.
---@param n? integer
function obm.task.wait_frames(n) end

---True when one of this mod's tasks had that id and is now stopped.
---@param id integer
---@return boolean
function obm.task.cancel(id) end

---This mod's tasks.
---@return obm.TaskInfo[]
function obm.task.list() end

---@class obm.json
obm.json = {}

---`value` as JSON text, indented when `pretty` is true.
---@param value any
---@param pretty? boolean
---@return string
function obm.json.encode(value, pretty) end

---The value, or nil and a message for text that is not JSON.
---@param text string
---@return any
---@return string? error
function obm.json.decode(text) end

---@class obm.locale
obm.locale = {}

---The loaded scene's text for a key such as `"AllLevels/Interface/Buttons/Yes"`, or nil.
---@param key string
---@return string?
function obm.locale.get(key) end

---The language of the game's text: `"en"`.
---@return string
function obm.locale.language() end

---@class obm.MenuButton
---@field index integer
---@field name string
---@field label string
---@field enabled boolean
---@field focused boolean

---The open menu window, as menu_changed reports it.
---@class obm.MenuWindow
---@field window string
---@field subwindow? string
---@field dialog boolean
---@field depth integer

---@class obm.Menu
---@field window string
---@field subwindow? string
---@field dialog boolean
---@field depth integer
---@field buttons obm.MenuButton[]

---@class obm.MissionOutcome
---@field result "complete"|"fail"
---@field reason string
---@field mission string
---@field screen string
---@field window? string

---@class obm.menu
obm.menu = {}

---The open menu window and its buttons, or nil when none is open.
---@return obm.Menu?
function obm.menu.current() end

---Focuses a button of the open menu and presses Select on it; by index, element name, label or part of a label.
---@param button integer|string
---@return boolean ok
---@return string? error
function obm.menu.select(button) end

---Presses Back in the open menu.
---@return boolean ok
---@return string? error
function obm.menu.back() end

---Opens the pause menu as Start does, when the game allows it.
---@return boolean ok
---@return string? error
function obm.menu.pause() end

---Closes the pause menu as Start does.
---@return boolean ok
---@return string? error
function obm.menu.resume() end

---@class obm.cutscene
obm.cutscene = {}

---Whether an in-engine cut sequence plays, and whether the player could skip it.
---@return boolean playing
---@return boolean skippable
function obm.cutscene.playing() end

---Skips the cut sequences the player could skip.
---@return boolean ok
---@return string? error
function obm.cutscene.skip() end

---@class obm.debug
obm.debug = {}

---Adds a tab to the F1 debug overlay, drawn by `fn` each frame it is shown.
---@param title string
---@param fn fun()
function obm.debug.add_tab(title, fn) end

---Opens the overlay, on the mod tab named `title` if given.
---@param title? string
function obm.debug.open(title) end

function obm.debug.close() end

---@return boolean
function obm.debug.is_open() end

---@class obm.DevTask
---@field id integer
---@field wake_frame integer
---@field running boolean
---@field source "eval"|"run"

---@class obm.DevLogOptions
---@field since? integer
---@field tail? integer
---@field limit? integer
---@field contains? string

---Testing tools, in the F12 console and the debug server's `/lua` only; mods do not get them.
---@class obm.dev
obm.dev = {}

---The number of frames the game has completed.
---@return integer
function obm.dev.frame() end

---Inside a task: waits until `n` more frames have completed (1 by default).
---@param n? integer
function obm.dev.wait(n) end

---Inside a task: calls `fn` at the start of each frame until its first result is truthy, and returns its results; nil after `max_frames` (600 by default).
---@param fn fun(): any
---@param max_frames? integer
---@return any
function obm.dev.wait_until(fn, max_frames) end

---Starts `fn(...)` as a background task; its id.
---@overload fun(fn: fun(...): any, ...: any): integer
---@param fn fun(): any
---@return integer
function obm.dev.run(fn) end

---The unfinished tasks.
---@return obm.DevTask[]
function obm.dev.tasks() end

---True when a task with that id was stopped.
---@param id integer
---@return boolean
function obm.dev.cancel(id) end

---Holds the game at the start of its next frame. Needs `--debug-server`.
function obm.dev.pause() end

---Lets the game run. Needs `--debug-server`.
function obm.dev.resume() end

---@return boolean
function obm.dev.is_paused() end

---Pauses and lets `n` frames run (1 by default). Inside a task it waits for them; elsewhere it returns the frame they end on. Needs `--debug-server`.
---@param n? integer
---@return integer?
function obm.dev.step(n) end

---Holds an input for `frames` ticks from now (1 by default) at `value` (1 by default); the number of lines added.
---@param name string
---@param frames? integer
---@param value? number
---@return integer
function obm.dev.press(name, frames, value) end

---Presses and releases the key `name` (an SDL key name such as `"Escape"`, `"Return"` or `"Down"`) through SDL's event queue, for the screens that read SDL events: the launcher's settings over the game and the F12 console. The game's own controls read the keyboard state; use `obm.dev.press` for those.
---@param name string
function obm.dev.key(name) end

---Adds input script lines, `FROM TO NAME [VALUE [PERIOD PULSE]]` with ticks counted from now; the number added.
---@param lines string
---@return integer
function obm.dev.input(lines) end

function obm.dev.clear_input() end

---@return integer
function obm.dev.input_tick() end

---Writes the last presented frame as a PNG; the path, or nil and a message.
---@param path? string
---@return string? path
---@return string? error
function obm.dev.screenshot(path) end

---Lines from the captured log, and the sequence number to pass as `since` next.
---@param opts? obm.DevLogOptions
---@return { lines: table[], next: integer }
function obm.dev.log(opts) end

---Frame-time average and worst over `frames` (60 by default), and the last frame's timings and draw counts.
---@param frames? integer
---@return table
function obm.dev.stats(frames) end

---Console only. Omit `key` to list the mod's sorted save keys, or supply it to read one value.
---@overload fun(mod_id: string): string[]
---@param mod_id string
---@param key? string
---@return any value
---@return obm.StorageReadStatus? status As in `obm.storage.read` when reading a key.
function obm.dev.mod_save(mod_id, key) end

---The table the debug server's `/status` returns.
---@return table
function obm.dev.status() end

---The debug save states.
---@return table[]
function obm.dev.states() end

---Queues a debug save state for the start of the next frame.
---@param name string
function obm.dev.save_state(name) end

---Queues loading a debug save state at the start of the next frame.
---@param name string
function obm.dev.load_state(name) end

---Queues deleting a debug save state at the start of the next frame.
---@param name string
function obm.dev.delete_state(name) end

---The effective configuration.
---@return table
function obm.dev.settings() end

---True when the setting at `path` took `value`. It applies now and is not saved.
---@param path string
---@param value boolean|integer|number|string
---@return boolean
function obm.dev.set_setting(path, value) end

---r, g, b of a pixel of the last presented frame, or nil and a message.
---@param x integer
---@param y integer
---@return integer|nil r
---@return integer|string|nil g
---@return integer? b
function obm.dev.pixel(x, y) end

---The difference of two PNGs of the same size, or nil and a message.
---@param png_a string
---@param png_b string
---@return { mean: number, max: integer, differing: integer, width: integer, height: integer }?
---@return string? error
function obm.dev.compare(png_a, png_b) end

---Switches an OPENBLOOD_TRACE_* log at runtime: true, false, or a level.
---@param name string
---@param value? boolean|integer|string
function obm.dev.trace(name, value) end

---The traces that switch at runtime; `value` is nil when off.
---@return { name: string, env: string, value: string? }[]
function obm.dev.traces() end

---Stops the frame update of every person but 47 and the crowd steering.
---@param on boolean
function obm.dev.freeze_ai(on) end

---47 flies through walls with the movement keys; true when on.
---@param on boolean
---@return boolean
function obm.dev.noclip(on) end

---Pauses the game and flies the camera with the movement keys and the mouse; true when on.
---@param on boolean
---@return boolean
function obm.dev.freecam(on) end

---Queues a load of the current scene; true when queued.
---@return boolean
function obm.dev.restart_mission() end

---Seeds the game's random numbers now and after each scene load; nil stops reseeding.
---@param n? integer
function obm.dev.seed(n) end

---Lua heap by mod, the engine heap and its pools, in bytes.
---@return { lua: table?, heap: table, pools: table[] }
function obm.dev.memory() end

---`value` as indented JSON text.
---@param value any
---@return string
function obm.dev.dump(value) end

---Quits as closing the window does.
function obm.dev.quit() end

---@class obm.cheats
obm.cheats = {}

---The engine's cheat switches.
---@return obm.Cheats
function obm.cheats.get() end

---Sets the fields present in `patch`; they stay until changed.
---@param patch obm.CheatsPatch
function obm.cheats.set(patch) end

---@class obm.save
obm.save = {}

---True in a mission where the pause menu would allow a save.
---@return boolean
function obm.save.can_quick_save() end

---Saves to the quick save slot at the start of the next frame.
---@return boolean allowed
function obm.save.quick_save() end

---Loads the quick save slot at the start of the next frame.
---@return boolean allowed
function obm.save.quick_load() end

---@class obm.SaveSlot
---@field slot integer
---@field empty boolean
---@field loadable boolean
---@field level? integer
---@field mission? string
---@field name? string
---@field time? string

---The pause-menu save slots of the active profile, and how many more saves the difficulty allows (-1 for no limit).
---@return obm.SaveSlot[] slots
---@return integer saves_left
function obm.save.slots() end

---Saves to the slot at the start of the next frame, as the pause menu does; true when allowed.
---@param slot integer
---@param name? string
---@return boolean allowed
function obm.save.save(slot, name) end

---Loads the slot at the start of the next frame, as the pause menu does; true when allowed.
---@param slot integer
---@return boolean allowed
function obm.save.load(slot) end

---Keeps `value` for this mod and writes it into each game save from now on; nil removes it.
---@param value any
function obm.save.set_data(value) end

---This mod's value, as set or as read from the last loaded save.
---@return any
function obm.save.get_data() end

---@class obm.movies
obm.movies = {}

---@return boolean
function obm.movies.playing() end

---Skips the logo movies before the main menu, plays them, or with nil follows the launcher's setting.
---@param on boolean?
function obm.movies.skip_intros(on) end

---In a `movie_start` listener, skips that movie.
---@return boolean
function obm.movies.skip() end

---@class obm.ghost
obm.ghost = {}

---Starts recording 47's position every 0.1 s, up to 3,600 frames.
function obm.ghost.start_record() end

---Stops recording and returns the frames.
---@return obm.GhostFrame[]
function obm.ghost.stop_record() end

---Plays frames as a figure with a name plate.
---@param id string
---@param frames obm.GhostFrame[]
---@param opts? obm.GhostOptions
---@return boolean
function obm.ghost.play(id, frames, opts) end

---Places a figure; its facing and walk follow its movement between calls.
---@param id string
---@param x number
---@param y number
---@param z number
---@param label? string Default: the id.
---@param rgb? obm.Rgb Default `0x38d0ff`.
---@param armed? boolean Default false.
---@return boolean
function obm.ghost.set_pose(id, x, y, z, label, rgb, armed) end

---@param id string
function obm.ghost.remove(id) end

---@class obm.net
obm.net = {}

---True when the player allowed mod networking.
---@return boolean
function obm.net.allowed() end

---Binds this mod's UDP socket to `port` on all interfaces.
---@param port? integer Default 0.
---@return boolean
function obm.net.open(port) end

---Sends a datagram of at most 1,400 bytes to a numeric IPv4 address or `"localhost"`.
---@param host string
---@param port integer
---@param data string
---@return boolean sent
function obm.net.send(host, port, data) end

---The next waiting packet, or nil when none is waiting: test `data`.
---@return string? data
---@return string host
---@return integer port
function obm.net.poll() end

---Closes this mod's socket.
function obm.net.close() end

---@class obm.contracts
obm.contracts = {}

---The contracts in `contracts/*.json`.
---@return obm.Contract[]
function obm.contracts.list() end

---The active contract, or nil.
---@return obm.Contract?
function obm.contracts.active() end

---Makes a contract active.
---@param id string
---@return boolean
function obm.contracts.start(id) end

---No active contract.
function obm.contracts.clear() end

---Writes `contracts/<id>.json`.
---@param contract obm.ContractDraft
---@return boolean saved
---@return string? id
function obm.contracts.save(contract) end

---@param id string
---@return boolean deleted
function obm.contracts.delete(id) end

---@class obm.scripts
obm.scripts = {}

---What an `obm.scripts.hook_api` handler returns to skip the call with a result of 0.
---@type string
obm.scripts.BLOCK = "__OBM_BLOCK__"

---The scripts loaded in the scene.
---@return obm.SceneScript[]
function obm.scripts.list() end

---Sends the message named `msg` to the object. A new name is registered for the session; false once the
---game's 1,024-name table is full.
---@param ref obm.Ref
---@param msg string
---@param sender? obm.Ref Default 0.
---@return boolean sent
function obm.scripts.send(ref, msg, sender) end

---Calls `fn` for each message named `msg` (`"*"` for all) delivered to a script; returning false blocks it.
---@param msg string
---@param fn fun(ev: obm.ScriptMessage): boolean?
function obm.scripts.on_message(msg, fn) end

---Calls `fn` each time a scene script calls the interface `name`. Return nil to let the call run, `obm.scripts.BLOCK` to skip it, or a value to use as its result.
---@overload fun(name: string, fn: fun(call: obm.ScriptCall): any)
---@param name string
---@param opts obm.HookApiOptions
---@param fn fun(call: obm.ScriptCall): any
function obm.scripts.hook_api(name, opts, fn) end

---Stops scripts with that name, or the script of that object, until the mods reload.
---@param name_or_ref string|obm.Ref
function obm.scripts.disable(name_or_ref) end

---Runs Lua in place of each script with that name loaded from now on.
---@param name string
---@param def obm.ScriptReplacement
function obm.scripts.replace(name, def) end

---The result letter and one letter per parameter, and whether `obm.api` can call it; nil for an unknown name.
---@param name string
---@return string? letters
---@return boolean? callable
function obm.scripts.signature(name) end

---The scene scripts' interfaces by name, such as `obm.api.Silevelcontrol__Getdifficulty()`.
---@type table<string, fun(...: integer|number|string|boolean|nil): integer|number|nil>
obm.api = {}
