# Save states (guideline 17): the design

SAVE STATE and LOAD STATE in the pause menu, one slot (`ssriders.state`, beside `ssriders.ini`). Nothing of this is
written yet.

## Why no task stack has to be saved

console/PLAN.md 17 worried that a state would have to carry the tasks' C stacks. For this game it does not:

- The program is one task (`runtime/include/host/tasks.h`).
- In a game a frame only ends in the main loop: `frame_wait()` at the end of `src/system/boot.c`. The other waits
  are the test mode's (`frame_wait_at`), and nothing in `src/` calls `stop()`.
- The pause runs inside that frame boundary (`program_frame_done`). At every save and every load the C stack is the
  same: `run_program` > the boot's main loop > `frame_wait` > `next_frame` > the port.
- The loop's locals are all computed again after `frame_wait()`.
- The sound program stops between frames at the top of its own loop (`sound_cpu_run` calls `sound_main_loop` pass
  by pass), so it has no stack to keep either.

So a load writes the state over the memory and returns: the main loop goes on with it. No `longjmp`, no stack bytes,
and a state made on one device could load on another built from the same sources.

## What a state holds (about 70 KB)

| Region | From | Notes |
|---|---|---|
| Work RAM, palette, tile RAM, sprite RAM, K053245 buffer, protection RAM | `ssriders_board` | about 61 KB |
| The board's registers: ROM banks, `k053244`, `k053251`, dim and sprite bank, sound ports, IRQ, counters | `ssriders_board` | not its function pointers, and not the inputs |
| The board's time: `cycles`, `now`, `frame`, `polled_at`, `waited` | `ssriders_board` | with the sound's times, one timeline |
| The program's C variables | `src/table.c` (`memory_sp`, `tile_ram_cursor`, the `probe_*`...), `src/sound/tables.c` (`*_alt`) | about 100 bytes |
| The 68000's side of the runtime | `runtime/src/game_program.c`: `status`, `interrupts`, `restarts`, `restart_vector`, `watchdog_at_frame` | `depth` is 0 there |
| The sound board | `ssriders_sound` (RAM, YM2151, K053260), `sound_cpu.c`'s `z80`, `sound_board.c`'s timers and sample numbers | without `z80.loop_top` |
| The console's game | `console_state_t`: seats, players, continues used, `out`, `playing`, the KONAMI CODE's choices | not the menu's page and line |
| Each mode's own | BOUNTY HUNT, WIDE, whatever else keeps state between frames | each registers it (below) |

Left out:

- **The EEPROM** (high scores, settings): a load must not take them back.
- **The video chips' copies** (`runtime/src/video.c`): they are read again from the board each frame. After a load,
  mark every tile dirty.
- **The controls**: what is held at the load is no new press (`console_controls_held`, as after the pause).

## The code

1. `runtime/`: `program_state(program_region *regions, size_t most)` and the sound board's own, each listing its
   (pointer, size) pairs. `src/`'s variables are listed by `tools/decompile.py`, so a new one is not forgotten.
2. `console/state.c`: `console_state_register(name, pointer, size)`, called once by each module at attach;
   `console_state_save(path)` and `console_state_load(path)` over every region.
3. The file: a magic word, a format number, then each region's name, size and bytes. A load first checks that every
   region is there with its size, and otherwise changes nothing and says NO STATE on the pause.
4. Written to `ssriders.state.new` and renamed, so a cut write keeps the old state.
5. The pause: CONTINUE, SAVE STATE, LOAD STATE, RESTART, QUIT GAME. LOAD STATE greyed with no file.

## When it is refused

- Outside a pause (so outside the stage and the bonus stage).
- A KONAMI CODE bonus round still on its way (`konami_covering`).
- A LAN game: the four would have to load the same state on the same frame.
- A state of another game: another mode, or a KONAMI CODE game from a plain one. The header carries the mode, and
  the load sets it.
- `depth != 0`, or the stack in RAM away from the main loop's place (`game_program.c` knows it): not reachable from
  the pause, checked all the same.

## How to verify it

In the headless, with `--actions` lines `save` and `load`:

1. A run saves at frame N and goes on to N+600, hashes written.
2. It loads at N+600 and goes on 600 more: the state, picture and sound hashes must be those of N to N+600, frame
   by frame.
3. The same with the file loaded by a second run from power-on, at another frame.

Step 2 catches a region left out. Step 3 catches one that only happened to keep its value within the first run.

## To check when it is written

- That no `static` outside the list above changes during a game (`runtime/`, `console/`): a scan of the writable
  variables gave these, and the compiler's map file would confirm it.
- The audio queue of the window at a load: dropped, so the old music does not play on.
