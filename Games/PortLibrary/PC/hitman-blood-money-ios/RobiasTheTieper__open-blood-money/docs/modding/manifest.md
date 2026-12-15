# The Manifest (mod.json)

`mod.json` is one JSON object. Every field the port reads:

| Field | Type | Default | Meaning |
| --- | --- | --- | --- |
| `schema_version` | integer | `1` | The manifest format the mod was written for (see [API versioning](lua.md#api-versioning)) |
| `id` | string | required | 1 to 63 characters of `a-z`, `0-9`, `_`, `.` and `-`, starting with a letter or digit, with no `..` and not ending in `.`. The id names the mod's settings and storage files. A package with an invalid id is rejected. |
| `name` | string | required | Title on the MODS screen |
| `version` | string | `"0.1.0"` | Shown on the card |
| `author` | string | `"Unknown"` | Shown on the card |
| `description` | string | `""` | Shown on the card |
| `icon` | string | `""` | Path of an image in the mod |
| `category` | string | see below | `gameplay`, `gamemode`, `ui`, `assets`, `scripts`, `level`, `camera` or `multiplayer`. An unknown value becomes `gameplay` with a warning on the card. Without the field, a mod with a `gamemode` block is `gamemode` and any other is `gameplay`. |
| `entry` | string or object | `"scripts/main.lua"` if that file exists | A Lua file or an object with `lua` for the game, [`launcher`](#lua-launcher-pages) for menu pages and an optional `library` for shared modules. |
| `dependencies` | array | `[]` | Ids of mods this one needs, as strings or `{ "id": "..." }` objects. At most 8. |
| `conflicts` | array of strings | `[]` | Ids of mods this one cannot run with. At most 8. |
| `gamemode` | object | none | Makes the mod a gamemode; fields below |
| `settings` | array | `[]` | Settings shown on the mod's card (or on a Settings tab) and read with `obm.config.get`; at most 32 |
| `bindings` | array | `[]` | The mod's input actions, each with default keys the player can rebind on the Buttons tab; at most 8 (see [Bindings](#bindings)) |
| `toggle` | string or array of strings | `""` | For a built-in mod: the key of a bool or choice setting that turns the whole mod on and off (for a choice, index `0` is off and any other choice runs the mod), or up to 4 keys of which any one active runs the mod |
| `levels` | array | `[]` | Custom levels added to the launcher's **Quick Play** list; at most 8 |
| `contracts` | boolean | `false` | Shows the launcher's **Contracts** menu while the mod is active (see [Community contracts](tools.md#community-contracts)) |

`gamemode` fields:

| Field | Default | Meaning |
| --- | --- | --- |
| `id` | the mod id | What `obm.gamemode.active()` returns while it is selected |
| `title` | the mod name | Name in ACTIVE GAMEMODE |
| `subtitle` | `""` | Line under the title |
| `start_scene` | `""` | Scene the gamemode is meant to start in, such as `"Hideout/Hideout_Main"` |
| `separate_save` | `false` | When true and this gamemode is active, the game's profile saves (`*.obmprofile.json`) go to `mod_saves/<gamemode id>/` in the user directory instead, so the gamemode does not touch the campaign's saves |
| `main_menu` | `false` | Opens a mode from the main menu and runs it only for games launched there. Modes with an `entry.launcher` supply their own pages. The first mode without a launcher script uses the [Randomiser](randomiser.md) settings page. |

`settings` entries:

| Field | Meaning |
| --- | --- |
| `key` | Name passed to `obm.config.get`. Entries without a key are skipped. |
| `label` | Text on the card (default: the key) |
| `help` | Help line on the card |
| `type` | `"bool"` (the default), `"int"`, `"float"`, `"choice"`, `"string"` or `"action"` (a button with no value; built-in mods only, see [Built-in mods](builtin.md)) |
| `default` | Initial value. Defaults: `false` for bool, `0` for int, `1.0` for float, the first choice, and `""` for string. |
| `min`, `max`, `step` | For int (defaults 0, 100, 1) and float (0, 10, 0.1). Values are clamped to `min`..`max`. |
| `choices` | For choice: up to 8 strings. `obm.config.get` returns the chosen string. For bool: two strings, the names of off and on (`["Classic", "Modern"]`), which the launcher shows as a choice instead of ON and OFF; the value stays a bool. |
| `max_length` | For string: the longest value in bytes, 1 to 63 (default 63) |
| `tab` | Built-in mods only: puts the setting on one of the launcher's Settings tabs instead of the mod's page: `display`, `graphics`, `audio`, `gameplay`, `controls` or `files`. An unknown tab is ignored, with a warning. An installed mod's settings are always on its own page, opened from the MODS screen, whatever their `tab`. |
| `group` | The heading the setting appears under on the mod's page (`SETTINGS` without one). For a built-in mod with `tab`, the heading on that tab: A group the tab already has (`"CHARACTERS"` on Graphics) puts it there; another name makes a new heading after the tab's own. The default is the mod's name (no heading for a built-in mod). |
| `hidden` | `true` keeps the setting out of the launcher; a built-in mod's action the port presses itself |
| `requires` | Either the key of a bool setting of the same mod (this setting is greyed out while that one is off) or `"key=Value"` matching a choice, string or bool setting (such as `"preset=Custom"`, which hides this setting in the launcher until the value matches) |

The values the player picks are kept under `mods.configs.<mod id>` in `obm.config.json`, and the bindings under its `_bindings` key.

## Bindings

A mod that reacts to a key or button declares it as a binding instead of reading a fixed key with `obm.input.is_down`. The player sees every binding on the launcher's Buttons tab under the mod's name, can give it two keys and a gamepad button, and RESET CONTROLS restores the defaults. Binding a key that another binding or one of the game's actions uses clears it there, as for the game's own actions.

| Field | Meaning |
| --- | --- |
| `id` | What `obm.input.binding_down` and the others take; the same rules as a mod id |
| `label` | Name on the Buttons tab (default: the id) |
| `help` | Help line on the Buttons tab |
| `key`, `key2` | Default keys, as SDL scancode names (`"F8"`, `"Left Alt"`); `""` or absent for none |
| `pad` | Default gamepad button, as an SDL gamepad button name (`"touchpad"`, `"leftshoulder"`, `"y"`) or `"lefttrigger"` / `"righttrigger"`; `"none"` by default |

```json
"bindings": [
  { "id": "toggle", "label": "PHOTO MODE", "help": "Enter and leave photo mode.", "key": "F8" },
  { "id": "boost", "label": "BOOST (HOLD)", "key": "Left Shift", "pad": "leftshoulder" }
]
```

```lua
obm.on("frame", function()
  if obm.input.binding_pressed("toggle") then toggle() end
end)
```

`levels` entries (`id`, `title` and `base_scene` are required, or the entry is skipped):

| Field | Meaning |
| --- | --- |
| `id` | What `obm.level.active()` returns while this level is being played |
| `title` | Name in **Quick Play** |
| `base_scene` | Scene to load, such as `"M05/M05_Main"`. Its mission folder picks the campaign slot (and so the loadout) from the game's level table, so `M02/...` uses the slot of You Better Watch Out...; a scene outside the campaign's folders uses the M05 slot. |
| `briefing` | Text in **Quick Play** and in `obm.level.info()` |
| `mission` | A Lua file in the mod, such as `"levels/my_level/mission.lua"`: the level's mission, which runs only while the level's scene is loaded (see [Level missions](lua.md#level-missions)) |
| `scene_code` | 1 to 5 upper-case letters or digits: the level's own row in the game's level table and its scene folder (`SCENES/<code>/`), so the level gets scene names of its own ([Front-end scenes](levels/front-end-scenes.md)) |
| `mission_slot` | The campaign slot the level plays in, such as `"M01"`: its loadout, statistics and progress. By default the slot comes from `base_scene`'s mission folder; a level with a `scene_code` usually needs it, since the code hides that folder |

A complete manifest:

```json
{
  "schema_version": 1,
  "id": "author.night_shift",
  "name": "Night Shift",
  "version": "1.2.0",
  "author": "Author",
  "category": "gamemode",
  "description": "Short summary for the card.",
  "entry": { "lua": "scripts/main.lua" },
  "icon": "assets/icon.png",
  "dependencies": ["author.shared_hud"],
  "conflicts": ["someone.other_gamemode"],
  "gamemode": {
    "id": "night_shift",
    "title": "NIGHT SHIFT",
    "subtitle": "Every mission after dark",
    "start_scene": "M05/M05_Main",
    "separate_save": true
  },
  "settings": [
    { "key": "darkness", "label": "Darkness", "type": "float", "default": 0.6, "min": 0.2, "max": 1.0, "step": 0.05 },
    { "key": "preset", "label": "Preset", "type": "choice", "choices": ["Calm", "Alert"], "default": "Calm" },
    { "key": "lasers", "label": "Laser tripwires", "type": "bool", "default": true },
    { "key": "callsign", "label": "Callsign", "type": "string", "default": "47", "max_length": 16 }
  ],
  "levels": [
    { "id": "night_shift_m05", "title": "A New Life - Night Shift", "base_scene": "M05/M05_Main", "briefing": "The party, after midnight." }
  ]
}
```


## Lua launcher pages

Set `gamemode.main_menu` to `true` and `entry.launcher` to a Lua file in the mod. A single scripted mode gets a main menu entry. When several are enabled, **Game Modes** lists them. Open one directly with `--launcher mode:<gamemode id>`. The existing `--launcher-capture` flag works on these pages too.

```json
{
  "id": "example.tour",
  "name": "Tour",
  "entry": { "launcher": "scripts/launcher.lua", "lua": "scripts/main.lua" },
  "gamemode": { "main_menu": true, "separate_save": true }
}
```

The launcher runs the file on entry and once per action. Each call starts a fresh sandbox with the standard safe libraries, `require`, `print` and the mod's `obm.storage`. The first argument is nil on entry or the selected action string. Save state before returning a mission. Only the game runs `entry.lua`. Returning to the launcher reopens the mode with a nil action.

```lua
local action = ...
if action == "play" then
  return { mission = "M05", quick_loadout = false, notoriety = 0 }
end

return {
  title = "Tour",
  heading = "FIRST STOP",
  description = "Visit the suburbs.",
  rows = {
    { label = "Destination", value = "A New Life" },
    { label = "Depart", action = "play", help = "Start the mission." }
  }
}
```

A page can contain up to 64 rows. A label alone is a section heading. Add a string `value` for an information row or an `action` for a button. Buttons can have a `value`, footer `help` and `enabled = false`. Set the page's `back` to an action string to handle Back within the mod. Omit it to leave the page.

A page `id` keeps keyboard focus and the scroll position across actions returning the same page. Use `progress` from 0 to 1 for a progress bar. These optional row fields control presentation.

| Field | Effect |
| --- | --- |
| `columns` | Place consecutive cards of the same width in a grid of 1–4 columns. A heading starts a new row. |
| `image` | Show the launcher's mission artwork for a code such as `M05`. |
| `model` | Use a Quick Play model name for a turning 3D preview. Unsupported models leave a text card. |
| `detail` | Right-hand caption on a card |
| `tab`, `selected` | Use the shorter tab layout or mark a current selection. Each tab sends its own action. |
| `focus` | Start on this enabled action when entering a page. |
| `confirm` | Ask this question before dispatch. Cancel and Back return without calling Lua. |

On a button press, returning `mission` starts the mission named by its code, numeric index as a string, or custom level id. Quick Play supplies the default loadout and notoriety. Set `quick_loadout = false` to skip the saved kit or `notoriety` to override the value for that launch (0 to 100).

The [Freelancer menu](../../port/builtin_mods/freelancer/scripts/launcher.lua) uses the same storage as the mission script. Its `entry.library` names a built-in mod whose `scripts/` folder supplies missing [Lua modules](lua.md#the-lua-environment). Each module runs in the caller's sandbox. Freelancer and Randomiser use `"library": "openblood.contracts.lua"`. The [Workbench guide](builtin.md#mod-workbench) covers the shared modules and launcher preview.
