# Debug Server

`--debug-server` starts an HTTP server inside the game for agents, test scripts and other tools. It runs Lua against the live game, takes screenshots, presses buttons, pauses and steps frames, and reads the log, all over plain HTTP on the local machine.

```
openbloodmoney --mission M01 --debug-server
openbloodmoney --mission M01 --debug-server 9000
openbloodmoney --mission M01 --debug-server 0
```

The port is 7878 unless one is given. Port 0 takes any free port; the log line `debug server: listening on http://127.0.0.1:<port>/` names it. `OPENBLOOD_DEBUG_SERVER=<port>` does the same as the flag.

The server listens on 127.0.0.1 only. It refuses any request that carries an `Origin` header or a `Host` other than `127.0.0.1`, `localhost` or `[::1]`, so a web page open in a browser cannot reach it. Any program running as you on the machine can, and `/lua` runs code in the game, so do not leave it on while you browse untrusted software.

`GET /` returns the list of endpoints.

## How requests run

The server runs on its own threads. `/`, `/log` and `/quit` answer from there, at any time. Every other request waits for the start of the game's next frame (the top of `ZSysInterfaceSDL::NormalMainLoop`, before the overlay's queued actions and the mods' frame hooks), runs on the main thread there, and then replies. A request that the game does not take within `timeout` seconds (60 by default, `?timeout=600` for a long load) gets a 504.

In the launcher, `/status`, `/config`, `/memory` and `/trace` answer, and the in-game endpoints reply 409. The server keeps running across Quit to launcher and a new session.

Every endpoint accepts GET or POST. Query values are URL-encoded; bodies are plain text. Replies are JSON with `"ok": true` or `"ok": false` and an `"error"`, except `/` (text) and `/screenshot` (PNG).

## Endpoints

| Endpoint | What it does |
| --- | --- |
| `/status` | `context` (`launcher` or `game`), and in game the server's `frame` count, `paused`, `step_frames_left`, `scene`, `scene_loaded`, `gameplay` (a mission's main scene is loaded), `engine_paused` (the game's own pause), `input_tick` and `fps`. |
| `/log` | The captured log ([Debug Overlay](debug-ui.md), 4096 lines). `since=<seq>` starts at a sequence number, `tail=<n>` keeps the last n, `limit=<n>` caps the reply (1000), `contains=<text>` filters case-insensitively. `next` is the sequence to pass as `since` to read only newer lines. |
| `/config` | The effective `obm.config.json`. |
| `/quit` | Quits as closing the window does. |
| `/memory` | The Lua heap by mod, the engine heap and its pool allocators, as [`obm.dev.memory()`](../../modding/api.md#obmdev). |
| `/trace` | The `OPENBLOOD_TRACE_*` logs that switch while the game runs, with their values. `name=<trace>` switches one on, `value=<level>` gives it a level and `value=off` switches it off: `/trace?name=modern`, `/trace?name=fog&value=30`. |
| `/lua` | Runs the body in the F12 console's Lua environment, with the whole `obm` API and [`obm.dev`](../../modding/api.md#obmdev). It runs as an expression when it is one (`obm.player.get_health()`), otherwise as statements (`local p = obm.world.player() return obm.world.get_pos(p.ref)`). Globals persist between calls. The body runs as a task, so `obm.dev.wait(n)` and `obm.dev.step(n)` hold it across frames and the reply comes when it returns; a task still running at the timeout is cancelled. `results` holds the returned values; tables become JSON, and userdata and functions their `tostring`. An error replies 400 with the message and traceback. |
| `/screenshot` | The last presented frame of the game's picture as a PNG, without the overlay. `path=<file>` writes the PNG there and replies with JSON instead. |
| `/input` | Adds the body's lines to the input script ([Test hooks](debug-ui.md#test-hooks)): `FROM TO NAME [VALUE [PERIOD PULSE]]`, with FROM and TO counted from the current tick. `0 5 cross` presses Cross for five ticks from now. `clear=1` drops lines that are still queued. The script holds 128 lines; lines that have finished are dropped to make room. |
| `/pause` | Holds the game at the start of its next frame. The window stays open and responsive, and every other endpoint keeps working, so a paused game can be inspected with `/lua` and `/screenshot`. |
| `/resume` | Runs freely again. |
| `/step` | `frames=<n>` (1): pauses if running, runs n frames, and replies once they have run. |
| `/wait` | `frames=<n>` waits for n frames. With a body, checks it as a Lua expression at the start of every frame and replies when it is truthy, with its `results`. The check cannot wait itself; a script that waits belongs in `/lua`. 409 while paused. |
| `/stats` | The frame-time average and worst over `frames=<n>` (60), and the last frame's timings and draw counts (`debugstats.h`). |
| `/states` | The debug save states. |
| `/state/save`, `/state/load`, `/state/delete` | `name=<state>`: queues the overlay's save-state action. It applies at the start of the next frame; the log reports the result. |
| `/scene/load` | `name=<scene>`, for example `M01/M01_Main`: queues a scene load. |

Pausing holds the main loop before the frame starts, so the game's clock does not run. In real time the frame after a pause or step is timed as one frame at the frame rate, so a step moves the game as far as an ordinary frame. With `--deterministic` the clock is virtual and a paused run plays the same frames as one that never paused.

The input script counts ticks of the pad update, about one per game frame in play. `/status` gives `input_tick`. Lines that name pad buttons drive the pad; send `0 1000000 pad` first to make the game read pad controls when no controller is connected, as the [test hooks](debug-ui.md#test-hooks) describe.

## MCP

`/mcp` is a [Model Context Protocol](https://modelcontextprotocol.io) server over Streamable HTTP, so an agent can use the game as a set of tools without a bridge. With Claude Code, while the game runs:

```
claude mcp add --transport http obm http://127.0.0.1:7878/mcp
```

Each tool runs one endpoint and replies with that endpoint's JSON as text, or the PNG as an image for `screenshot`; a reply other than 2xx sets `isError`. The tools are `lua` (`code`, `timeout`), `screenshot` (`path`), `status`, `log` (`since`, `tail`, `limit`, `contains`), `input` (`lines`, `clear`), `pause`, `resume`, `step` (`frames`, `timeout`), `wait` (`frames`, `condition`, `timeout`), `stats` (`frames`), `states`, `state_save`, `state_load`, `state_delete` and `scene_load` (`name`), `trace` (`name`, `value`), `config`, `memory` and `quit`. `lua` covers nearly everything, since the script can act, wait frames with `obm.dev.wait` and check in one call.

The server answers `initialize`, `ping`, `tools/list` and `tools/call` with one JSON reply per POST, and 202 for notifications. It keeps no session and opens no event stream: a GET replies 405. The same local-only checks apply as for the other endpoints, so MCP clients that send an `Origin` header, such as a browser-based inspector, are refused.

## Scripting with obm.dev

`obm.dev` gives Lua everything the endpoints do: `pause`, `step`, `wait`, `press`, `input`, `screenshot`, `log`, `stats`, `status`, save states, settings, traces, memory and `quit`, and more that the endpoints do not: `wait_until`, `pixel` and `compare` to check the picture, `freeze_ai`, `noclip`, `freecam`, `seed` and `restart_mission`. The [API reference](../../modding/api.md#obmdev) lists it. A whole test can go in one `/lua` request, which replies with what the script returns:

```lua
obm.dev.pause()
obm.dev.press("lefty", 30, -1)
local before = { obm.world.get_pos(obm.world.player().ref) }
obm.dev.step(30)
local after = { obm.world.get_pos(obm.world.player().ref) }
local shot = obm.dev.screenshot("walk.png")
obm.dev.resume()
return { before = before, after = after, shot = shot }
```

`obm.dev.run(fn)` starts a script that carries on after the request has replied, for example one that logs 47's position every second; `obm.dev.tasks()` and `obm.dev.cancel(id)` manage them. The F12 console has `obm.dev` too, without `pause` and `step` unless the server is on. With `--debug-server` the Lua state starts even with `--no-mods`.

## Examples

```
curl -s localhost:7878/status
curl -s -X POST localhost:7878/wait?timeout=300 --data 'obm.scene.is_gameplay()'
curl -s -X POST localhost:7878/lua --data 'obm.player.get_health()'
curl -s -X POST localhost:7878/lua --data 'local p = obm.world.player() return obm.world.get_pos(p.ref)'
curl -s -X POST localhost:7878/pause
curl -s -X POST localhost:7878/input --data '0 30 lefty -1'
curl -s -X POST localhost:7878/step?frames=30
curl -s -X POST localhost:7878/lua --data 'obm.dev.press("cross") obm.dev.wait(10) return obm.dev.screenshot()'
curl -s -o shot.png localhost:7878/screenshot
curl -s 'localhost:7878/log?tail=50&contains=mod:'
curl -s 'localhost:7878/trace?name=script_runs'
curl -s localhost:7878/memory
curl -s -X POST localhost:7878/quit
```

A scripted run that waits for the server and then for the mission:

```
openbloodmoney --mission M06 --no-movies --deterministic --debug-server 7900 > run.log 2>&1 &
until curl -s localhost:7900/status > /dev/null; do sleep 1; done
curl -s -X POST 'localhost:7900/wait?timeout=600' --data 'obm.scene.is_gameplay()'
```

## Code

`port/engine/debug/_sdl/debugserversdl.cpp` holds the server, and `debugmcpsdl.cpp` the MCP tool list and the translation of a tool call into an endpoint request. `ModRuntimeEval` (`modluadev.cpp`) runs `/lua` as a task, and the same file holds the task scheduler and `obm.dev`, `InputScriptAdd` (`sysinputsdl.cpp`) takes `/input`, and `RenderSavePictureSDL` and `RenderReadPictureSDL` (`rendersdl.cpp`) read the colour target back for `/screenshot` and `obm.dev.pixel`. `tracesdl.cpp` holds the traces that switch at runtime; `obm.dev.freeze_ai` stops `ZHM3Actor::ClassFrameUpdate` (`actorframerateoverridesdl.cpp`) and `ZBoidSystem::FrameUpdate` (`boidsystemoverridesdl.cpp`).
