# Review GIFs: a feature seen in play

A passing test says a feature works; it doesn't say it looks right. Every
feature therefore also gets **review clips**: GIFs of whole stretches of it in
play, from where a player really enters it to where it ends, made by the test
pass runner (`tools/port/testpass.py`, [TESTING.md](TESTING.md)) from an
ordinary scenario. An agent looks each one over first and writes down what it
saw; a person makes the final call from the review queue.

## Recording a clip

Add a `clip` to a scenario and mark its start and end in the input script with
`shot` lines:

```json
{
 "desc": "Petal Meadows: a run right, a jump, a hammer swing",
 "versions": ["us"],
 "env": {"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 2400},
 "input": ["press_until_control b 900", "shot clip_start", "hold right 90",
           "hold a+right 30", "press b", "wait 40", "shot clip_end", "end"],
 "clip": {"from": "@clip_start", "to": "@clip_end",
          "feature": "Field walk", "shows": "control given -> a run, a jump, a hammer swing"},
 "log_must": ["^\\[burst\\] \\S*clip_end: until frame"]
}
```

| `clip` field | Meaning |
|---|---|
| `from` | `"@NAME"`: from the frame the input script says `shot NAME` (any `wait_*` before it makes that a point in the game, not a frame count), or a game frame |
| `to` | `"@END"`: to the script's `shot END`; or a game frame; or left out, for `frames` game frames |
| `frames` | the span when there is no `to` (default 600, ten seconds); with a `to` mark, the most it may take (default 3600) |
| `step` | game frames between pictures (default 3: 20 fps; 4 is 15 fps) |
| `width` | the GIF's width (default 480; the height keeps the window's shape) |
| `max_mb` | the GIF's most (default 8): a bigger one is made again with more lossy compression, then without dithering, then at 15 fps, then narrower (down to 320), then at 10 fps |
| `window` | `"WxH"`: the window size it is recorded at (default the test default) |
| `dither` | `"light"` (Floyd-Steinberg, 3D scenes; default) or `"none"` (menus) |
| `feature`, `shows` | the review queue's Feature and "What it shows" (default: the description's first clause, and the description) |

Then run it as any scenario, on an Aurora backend (offscreen: no window is
shown):

```
python3 tools/port/testpass.py run review_sample_field_walk --run gifs --versions us
```

The game records the whole window as shown (post effects and overlays
included) at its own size, every `step`-th game frame, through the burst
capture (`$TTYD_USER_SHOT=@NAME:N:S` with `$TTYD_USER_SHOT_UNTIL=END`,
`port/src/aurora/shot_aurora.c`). No picture is dropped: when the writers fall
behind, the game waits for them.

**Speed.** Test runs use `TTYD_FAST=1`, which only takes away the waits between
frames: every game frame is still drawn, and the game counts its time in
frames (60 a second). A clip is timed by game frames, never the wall clock, so
it plays at the game's real speed however fast or slow the run was: with step
3, each picture shows for 50 ms. Where a step doesn't divide into whole
hundredths (GIF delays are hundredths of a second), the delays alternate
(70, 60, 70 ms for step 4) so the clip never drifts.

**What a run leaves**, in `testpass/<run>/gifs/` of the git-ignored output folder:

- `<scenario>.gif` (`<scenario>.jp.gif` and `.eu.gif` for the other versions):
  the black bars every picture has cut off (a 4:3 picture in a wider window),
  one palette for the clip, made from pictures across it, scaled with Lanczos,
  then `gifsicle -O3 --lossy=30` when gifsicle is there (`$PAPERCUT_GIFSICLE`
  or on `PATH`). At 480 px and 20 fps a GIF takes about 0.5 MB a second of
  play, so a clip over about 15 seconds comes out smaller or slower; the MP4
  keeps it whole.
- `<scenario>.mp4` beside it when ffmpeg is there (`$PAPERCUT_FFMPEG` or on
  `PATH`): H.264 at the window's size (bars cut off), the same frame rate.
- `<scenario>.json`: what it covers (feature, description, marks and the game
  frames they came at, pictures, seconds, black pictures, the GIF's size and
  frame rate) and whether the clip itself passed.

The recorded pictures are deleted once encoded (`run --keep-clip` keeps them
in `<scenario>/<version>/clip/`; `testpass.py gif RUN [SCENARIO ...] [--width
N] [--max-mb M]` then makes the GIFs again from them without playing again).

**The clip's own checks** fail the run: a start or end mark that never came, no
pictures, fewer than asked (with no end mark), more than half of them black
(nothing drawn, or a fade that held), or a GIF still over `max_mb` at its
smallest. A few black pictures are normal (a battle's entry, a fade between
rooms); their count is in the JSON for the reviewer.

## Online clips: every screen at once

An online scenario (two to four games, `"online"`) takes a `clip` too. Each
player on an Aurora backend (`"backend": "offscreen"` on the player) whose
input script has the clip's start mark records its own screen; the screens are
then put side by side (two) or in a 2 x 2 grid (three or four), each labelled
with its role, into `<scenario>.gif` and `.mp4`, `width` being each screen's.
Picture *i* of every screen goes together, counted from each screen's own
mark, so put the mark after a `wait_peer` (both games at the same point); a
screen that ends sooner holds its last picture, labelled "(ended)". Each
screen is also kept whole at its own size as `<scenario>.<role>.mp4` for a
frame-by-frame look. Every recording screen gets the checks above, and
`max_mb` defaults to 12 here.

## The review queue

```
python3 tools/port/testpass.py review gifs --release 0.6.0
```

adds a row per GIF of the run to the review queue, a Markdown table kept with
the run output (in the git-ignored output folder, or `--queue FILE`):

| # | Release | Feature | GIF(s) | What it shows (entry -> end) | Agent pre-check | Verdict (reviewer) |
|---|---|---|---|---|---|---|

`#` counts on from the table's last row; Feature, GIF(s) (the GIF and the MP4
as links) and "What it shows" come from the clip's JSON, with the version, the
span, its length, frame rate, size and any black pictures. A GIF already in the
table is not added again. **Agent pre-check** is left empty for the agent that
watches the clip (what it saw from start to end, anything wrong: a wrong pose,
a flicker, a missing effect, text cut off), and **Verdict** for the reviewer.

## Good clips

- Start where a player starts: the menu opened, the NPC talked to, the battle
  entered from the field; end where it ends: the menu closed, control back,
  the field after the battle.
- One feature a clip, 5 to 15 seconds for a full-size 20 fps GIF; up to about
  40 seconds still fits 8 MB, smaller. A longer stretch is two clips (two
  scenarios), or `step` 4 (an even 15 fps).
- Use the US version unless the feature differs between versions.
- `"versions": ["us"]` and a `log_must` that shows the feature got there (the
  clip is no positive check by itself).
