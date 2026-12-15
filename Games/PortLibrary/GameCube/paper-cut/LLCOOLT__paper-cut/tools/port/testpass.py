#!/usr/bin/env python3
"""The test pass's runner: named scenarios played on a build with no window on the screen.

A scenario (tests/port/testpass/*.json, or .toml) names a start (a map, a story row, a save),
an input script, settings, captures and what its log must or must not say. Each run of it is
a fresh user folder, TTYD_FAST=1, the game slot (game_slot.sh, when it is there), and either
the headless build or the Aurora build with TTYD_OFFSCREEN=1 (its window never shown). Its
log, captures, fingerprint and exit state land in local-docs/testpass/<run>/<scenario>/<version>/;
captures and fingerprints can then be compared with another run's (a reference).

  testpass.py list
  testpass.py run [SCENARIO|GROUP ...] --run NAME [--versions us,jp,eu] [--tree DIR] [--ref RUN]
  testpass.py compare RUN --ref REFRUN [SCENARIO ...]
  testpass.py sheet RUN          (contact sheets of its captures)
  testpass.py summary RUN        (its report again, from every result in it)
  testpass.py lint [SCENARIO ...] (each as written: parses, known fields and versions, a positive check)
  testpass.py review RUN --release 0.6.0 [--queue FILE]  (a row per GIF of the run's clips added to the review
                                 queue, a Markdown file it appends to; "Agent pre-check" and "Verdict" left empty)

No false passes: a scenario file that doesn't parse, an unknown version, a run that selects nothing, a capture
asked for and not made, and a scenario with no positive check (something that shows the game got somewhere:
log_must, expect_shots, file_must, save_matches, fingerprint, stereo_check; online, linked or progress) all
fail. A run writes <run>/jobs.json first: summary fails every listed job with no result (not run, cut off, still
going) or with an older run's, and a testpass error in a job writes its own failing result.json. Compared with a
reference, a capture the reference hasn't fails ("no reference") unless the scenario is "new": true; a scenario
(or version) the reference never ran is a skip, counted apart ("N of M compared"), and a compare of nothing fails.
A set $PAPERCUT_PM64_ROM or $TTYD_REF041_TREE that isn't there fails (unset, a skip); --no-skips fails on any skip.

Scenario fields (all optional but one start; see docs/TESTING.md):
  desc        what it shows
  groups      names it is run under ("baseline", "fingerprint", ...)
  versions    the versions it applies to (default us, jp, eu)
  backend     "offscreen" (default) or "headless"
  build       a build of its own: "touch", the Aurora build configured with -DTTYD_TOUCH_OVERLAY=ON in
              build-pc-<version>-aurora-touch (the on-screen controls; not in a desktop player's build); an
              online player's own "build" alike (a handheld's game in a desktop's room)
  env         environment for the game (TTYD_MAP, TTYD_EVENT, TTYD_EXIT_FRAMES, ...); null removes
              a house default (TTYD_LABS=HOUSE_LABS is one: every Lab on but those that move other features'
              places, port/include/port/labs.h; "all" every one; "none" for
              a player's first start, every Lab off), {iso} is the disc image, {out} the run's folder ({from_out}: user_from's), {repo} this checkout,
              {pm64rom} the tester's own Paper Mario ROM ($PAPERCUT_PM64_ROM; a scenario that names it
              is skipped, not failed, when it is unset: docs/ROM_LINK.md; set to no file, it fails), {spmdisc} the
              tester's own Super Paper Mario (a Dolphin-extracted folder or an RVZ/WIA, $PAPERCUT_SPM_DISC; skipped
              when unset, failed when set to nothing there), {ssdisc} the tester's own Sticker Star (a decrypted
              .3ds/.cia or RomFS folder, $PAPERCUT_SS_DISC, else the first in a paper-ss folder beside the
              checkout's; skipped when neither), {eudisc} the European disc image beside the US one (orig/G8MP01:
              a US row that links it, port/include/port/eu_text.h), {remakedir} the tester's own extracted Switch
              remake folder ($PAPERCUT_REMAKE_DIR, the one with ui/ in it; skipped when unset), {data_root} the extracted
              discs' folder (data/: the player's saves in data/saves; a worktree's falls back to the main
              checkout's; skipped, not failed, when no data/ has the files it names)
  disc        false: no disc on the command line (the launcher)
  user_files  files or folders copied into the fresh user folder (a memory card, saves; "SRC>DEST" to DEST in it); {version}
              is the run's version and {run} its name, and a folder ending in "/" has its contents
              copied (another run's user folder, kept with --keep-user: old data)
  user_gen    files made into the fresh user folder at test time: [{"script": "tools/port/x.py", "args": [...],
              "dest": "music/A.ogg"}], the script run as "script DEST args..." (generated, nothing committed;
              {repo}, {version} and {run} in the args: another scenario's output of the same run ({iso}: the disc the
              game runs, read in place); {tree} the
              checkout whose build runs: a library it built, tools/port/stage_mod_lib.py; {testmods} the tester's
              own third-party test mods, $PAPERCUT_TEST_MODS else local-docs/test-mods: a named file not there
              is a skip, never downloaded by a test)
  {aport}     anywhere in a scenario: a free port of 127.0.0.1 taken when the row starts (the Archipelago rows' server
              and the game's address to it; two rows at once never share one). When the row ends the stand-in server
              or the rig's server on it is stopped
  mid_gen     user_gen made while the game runs: [{"script": ..., "args": [...], "dest": ..., "when": <a regex of
              a log line> or "when_file": <a file in the run's folder, a capture>}]: run once the log has the line
              or the file is there (a translator editing a file while the game is up); its exit goes in mid_gen.txt;
              {out} (the run's folder) and {user} (the user folder) in its args
  log_same_as {"scenario": NAME, "lines": [regex, ...]}: each regex's matching lines (all, in order) the same as
              in NAME's log of the same run and version (played first: a fight with a setting on and off,
              its turns and HP alike); a regex with no line in either fails
  user_from   another scenario's name: its user folder from the same run (and version) instead of a
              fresh one, as a second launch finds it (its settings.txt kept: the house defaults only fill
              what it lacks); such scenarios run after the ones they start from, which a run of them
              alone brings along
  user_dir_slash  true: TTYD_USER_DIR given with a separator at its end (as a desktop install's SDL_GetPrefPath)
  tree        "ref041"/"ref051": played on the 0.4.1/0.5.1 reference checkout ($TTYD_REF041_TREE/$TTYD_REF051_TREE,
              else ttyd-port-ref041/-ref051
              beside this one) instead of --tree; skipped, not failed, when that has no build (but failed when
              $TTYD_REF041_TREE is set: it was meant to run); an online player's "tree" alike
  portable    true: portable mode, as with portable.txt beside the program: the run's own folder stands for the
              program's ($TTYD_PORTABLE_BASE), no TTYD_USER_DIR or TTYD_CACHE_DIR; User and Cache must appear there
  texpack_from  a scenario of the same run that dumps textures (TTYD_DUMP_TEXTURES with TTYD_CACHE_DIR {out}/cache):
              a test pack made from its dumps' names (tools/port/gen_test_texpack.py, texpack_scale, default 8) goes
              into the user folder's textures; run after it, which a run of this one alone brings along
  library     versions whose discs are put in the launcher's library (library.txt): ["jp"]
  library_last  true: the library's first disc is also the one last played (last_disc.txt), the one "Skip the
              launcher" plays at start
  settings    settings.txt lines over the house defaults ({"widescreen": 1})
  fresh_install  true: a new player's first start, NO settings.txt in the user folder; the house's and the row's
              settings become $TTYD_SET_<key> (this run's, never saved) and the house TTYD_LABS is dropped, so
              each feature's own default decides (fresh_<lab> rows: a graduated feature's default on a new install)
  input       an input script: a list of lines, or a file under the repo ("tests/port/input/x.txt")
  shots       frames to capture (TTYD_SHOT; the script's "shot NAME" lines capture too); on Aurora each one
              asked for (frame or script line) must be made, or the run fails
  expect_shots  capture names that must be made (any backend: launcher shots, a script's on a TTYD_MAP run)
  cold_pipelines true: the row's own empty pipeline cache ({out}/cache), the path a fresh install takes (its first
              room's fade in held while the custom draws' pipelines build); else the runner's cache, seeded from the
              warmest idle one of the same build kind when it is new or far colder (warm_cache)
  black_ok    capture names that may be black: else a clip_start, clip_end or expect_shots still whose mean
              brightness is under 2/255 fails the run ("black still: NAME": taken before the first frame, or in a fade)
  detail_shots  capture names that must show something: a still that is one colour, or one colour along each row
              (a gradient: a background with nothing drawn over it), fails the run ("empty still: NAME")
  file_must, file_must_not  {"file under the run folder": [regular expressions]}: crash_test.txt, a dump; a
              file_must file must be there (with [], not empty; a folder, not empty)
  shots_partial  true: captures asked for a frame or two apart (a GIF's) or past where the run ends (a sweep):
              some are dropped (one asked for while another is in flight), so at least one must be made, not all
  shots_unchecked  true: the captures asked for are there to drive the renderer (a readback that is meant to
              fail, as with a full frame), so none has to be made; expect_shots still must be
  new         true: its captures have no reference yet (a compare passes them; else "no reference" fails)
  fingerprint true: TTYD_FINGERPRINT, compared line by line with the reference's
  clean_frame true: TTYD_CLEAN_FRAME=1, nothing over the picture a README shot doesn't ask for (notes, tips,
              toasts, What's new, the update notice, the timer and overlays, the scenes' black edges); `run
              --clean-frame` does it for every scenario, and `run --env K=V --set K=V` change any (media captures)
  timeout     seconds of play before the run is stopped (default 180)
  exit        the exit codes that pass (default [0]); "any" for a run stopped by its timeout
  log_must, log_must_not   regular expressions over the log (crash, panic, stall, a warp
              not reached, a stuck story and a battle with no music always fail, unless "allow_failures" lists them)
  repeat_ok   regular expressions: log lines that may repeat (every run fails on one identical line coming
              REPEAT_MAX times within REPEAT_SPAN log lines: a load, decode or cache fill that never stays made,
              repeat_log_problems; the per-second status lines in REPEAT_OK are allowed everywhere)
  frame_budget {"base": "game", "screens": ["home"], "max_extra_ms": 2.0, "max_ratio": 1.5}: each screen's mean
              frame work ($TTYD_FPS_LOG, real timing) between its captures NAME_a and NAME_b against the base's;
              over by more than both fails (frame_budget_verdict); "base_ms": a fixed base (the launcher's pages);
              "metric": "interval" the time between presents instead (the settings page's Dear ImGui frame is
              outside the game's work)
  flat_max    a share of the frame (0.2): a capture whose largest flat bright region (one colour, every
              channel 190 or more) covers more fails (a NaN polygon across the screen)
  hue_check   {"SHOT": [{"what": "Mario's cap", "box": [fx0, fy0, fx1, fy1], "hue": [270, 300], "sat": 0.35,
              "light": [0.15, 0.9], "min": 0.01, "max": 0.2}, ...]}: in capture SHOT (its name), the share of the
              box's pixels (fractions of the frame; the whole frame without one) whose hue is in the range (degrees,
              wrapping when the first is the larger), as saturated as "sat" and as light as "light" (HSL), must be
              at least "min" and at most "max" (either one): a part recoloured, or a colour that must not be
              there; an online player's own "hue_check" alike
  stereo_check  {"layout": "sbs"|"sbs_half"|"tb"|"tb_half"|"red_cyan"|"green_magenta", "shots": [...],
              "depth": true, "min_moving": 0.15, "min_spread": 2, "near": [fx0, fy0, fx1, fy1], "far": [...],
              "direction": true, "hud": [[fx0, fy0, fx1, fy1]], "hud_shots": [...]}: each capture split into its two eyes and matched
              block by block (stereo_verdict): with depth, enough blocks shifted between the eyes, near and far
              apart, the near rectangle (default the bottom 15%) in front of the far one (default the top half:
              the eyes not swapped); "depth": false with "max_moving": 1.0 only proves a valid pair (the two
              eyes found where the layout puts them, matching block by block); "depth": false
              (3D depth 0) nearly none shifted; each "hud" rectangle (shares of an eye) at screen depth.
              "testpass.py stereo PNG LAYOUT" prints one capture's numbers
  tattle_check  {"min": 0.04, "max": 0.9, "count": 1, "aspect": false}: with $TTYD_TATTLE_SHOT=1 each Tattle card is captured once
              it rests (its "[tattle] card: ... picture x0 y0 x1 y1" line); the share of its picture that isn't the
              card's paper (tattle_fill) must be in [min, max] (none: empty; all of it: garbage), and at least
              count cards must be captured
  wide_check  {"shots": [...], "rows": 0.35, "diff": 28, "flat": 10, "bar": 0.015, "dark": 10}: each capture (or those named) of a frame wider
              than 4:3 checked for an effect still drawn at 4:3: a straight edge where the 4:3 picture's side would
              be, flat on one side, down "rows" of the height (wide_verdict; "testpass.py wide PNG..." prints it)
  edge_check  {"dir": "burst", "frames": 200, "rows": 8}: a burst of every frame shown (TTYD_USER_SHOT=@NAME:N with
              TTYD_USER_SHOT_INBETWEEN=1 and TTYD_USER_SHOT_FORMAT=bmp into {out}/<dir>) checked whole: at least frames
              of them, the picture centred, the bars around it the clear colour in every frame, and no frame with up
              to rows rows or columns clear inside the picture's edges that the others draw (bars that flash)
  flicker_check {"dir": "burst", "frames": 200, "grid": [8, 6], "jump": 8, "back": 8, "max_events": 0, "ignore": [], "motion": false}:
              the flicker sweep's detector on a burst (as edge_check's; bmp or png): no grid cell whose brightness
              jumps by jump in a frame and comes back within back frames (flicker_events), past ignored cells; and
              no "lamps ...: set churn" or "light ...: state flicker" line in the log ("testpass.py flicker DIR"); "motion": true
              measures each cell after the picture's own pan (burst_luma_moving: a walk's camera carries no edge into a cell)
  pace_check  {"dir": "burst", "frames": 100, "box": [0, 0, 1, 1], "moving": 0.3, "still": 0.05, "gap": 30,
              "min_moving": 10, "max_run": 4, "max_still": null, "max_cv": null}: frame pacing on a burst of every
              frame shown (as edge_check's): each frame's change from the one before in the box (fractions of the
              picture, mean luma); the motion is cut into stretches at "gap" frames without change; in each, no
              more than max_run frames in a row unchanged (a thing moving on a few game frames only: 144 Hz's
              undrawn frames, #117), at most max_still of its frames unchanged (1.0: one in each game frame is
              enough; 0.1: blended between them), and the changes even to max_cv (their spread over their mean: a
              fade or a spin stepping by the game frames' uneven 2 and 3 frames shown at 144 Hz), and, over the
              worst "window" (24) frames, the mean change from one step to the next at most max_jitter of the mean
              step; at least min_moving frames that move ("testpass.py pace DIR" prints it)
  audio_oracle {"seams_min": 1, "expect": [{"track": "BGM_STG1_HEI1", "file": "Hei"}], "anchor": FILE, "sfx": true,
              "sfx_expect": [...], "pm64_dump": "{out}/pm64", ...}: the run's audio.wav (TTYD_AUDIO_WAV={out}/audio.wav,
              TTYD_AUDIO_RATE=48000) and its music log (TTYD_MUSIC_LOG=1; TTYD_SFX_LOG=1 for effects) checked by
              tools/port/audio_oracle.py against references from each file's own data: no track twice or restarted,
              every seam in place with no click, stems, loudness against the anchor, ducking, no gap, clip or drift,
              the right file, effects heard once each; any threshold of its DEFAULTS can be set here
              (docs/dev/AUDIO_ORACLE.md; needs numpy+scipy in $PAPERCUT_AUDIO_PY, default this Python)
  video_check {"path": "export.mp4", "frames": 360, "fps": 60, "width": 1280, "height": 720, "png": false}: a
              replay's exported video (TTYD_VIDEO_EXPORT, docs/VIDEO_EXPORT.md) under the run folder: an MP4 with
              a video track of exactly frames frames lasting frames/fps seconds (fps the stream's) at that size, and
              a sound track as long (within 0.15 s); or, where the export fell back to it (or "png": true asks
              for it), the folder of the same name without .mp4: frame_000000.png on, exactly frames of them at
              that size, and an audio.wav of 48 kHz stereo exactly frames/fps seconds long (video_verdict);
              {"path": ..., "absent": true}: neither is there (a cancelled export leaves nothing behind)
  compare     {"tolerance": 8, "threshold": 0.002}: a pixel differs when a channel is more
              than tolerance apart; a capture fails when more than threshold of its pixels do
  online      two to four games playing together (run_online below; docs/TESTING.md)
  save_matches  {"ref": "tests/port/full_run/checkpoints/{version}/02_frankly.sav", "ignore": [...]}: the run's
              last save, field by field, the same as the reference (tools/port/save_diff.py; play time and
              counters left out)
  clip        {"from": "@NAME"|frame, "to": "@NAME"|frame, "frames": 600, "step": 3, "width": 480, "max_mb": 8,
              "window": "WxH", "dither": "light"|"none", "feature": "...", "shows": "entry -> end"}: a review
              clip (docs/REVIEW_GIFS.md): the whole window as shown, every step-th game frame from the input
              script's `shot NAME` (or a frame) to its `shot END` (or a frame, or for "frames" game frames), made
              <run>/gifs/<scenario>.gif (palette per clip, real speed: step 3 is 20 fps, scaled to width, made
              smaller until under max_mb), an MP4 beside it when ffmpeg is there, and <scenario>.json (what it
              covers); a start or end never reached, no pictures or a mostly black clip fails. Aurora only.
              "audio": true (or $PAPERCUT_CLIP_AUDIO=1 for every clip): the game's sound recorded with it
              ($TTYD_SURROUND_WAV) and put in the MP4 as AAC stereo, cut to the clip's own frames
  livesplit   {"late": 0, "drop_after": 0}: a stand-in for LiveSplit Server (LiveSplitStandin): a TCP listener on a
              free port of 127.0.0.1, the settings livesplit=1 and livesplit_port set to it (the scenario's own
              settings over that: livesplit 0 for an off run); each command the game sends is a line of
              {out}/livesplit.txt, each connection a "# connection N" line. late: seconds before it listens (the
              game's retry while LiveSplit isn't there); drop_after: the first connection closed after that many
              commands (the game's reconnect, the commands kept meanwhile). Check it with file_must
"""

import argparse
import concurrent.futures
import glob
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import threading
import time
import zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import savestates  # noqa: E402  (the savestate catalog: a scenario's "start")
import qoi_read  # noqa: E402  (the clips' QOI pictures through ffmpeg: Pillow's reader takes ~1.8 s a picture)

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SCENARIOS = os.path.join(REPO, "tests", "port", "testpass")
OUT_ROOT = os.path.join(REPO, "local-docs", "testpass")
# the Labs every run has on unless its scenario says: all but those that move other features' places (the
# Lab pm64_integration puts Paper Mario 64's partners, bosses and foes elsewhere: its own scenarios turn it on)
HOUSE_LABS = "all,-pm64_integration,-badge_stall,-cards_stage,-paper_tower2,-progress_hub"  # (badge_stall moves Combine to the stall: BADGES_V2.md; cards_stage replaces the old duel the card scenarios play)
# the shared game slots (a script that runs its arguments once a slot is free): $TTYD_GAME_SLOT, else a
# game_slot.sh beside this checkout's folder, else none
GAME_SLOT = os.environ.get("TTYD_GAME_SLOT", os.path.join(os.path.dirname(REPO), "game_slot.sh"))
VERSIONS = {"jp": "G8MJ01", "us": "G8ME01", "eu": "G8MP01"}
# every run's date (os_time_aurora.c $TTYD_CLOCK_DATE: noon UTC that day, running on): daily content (seeds, Today's
# puzzle, the week's raid boss, the bill) and dates shown are the same whatever day a test runs, so stills keep
# their goldens; a row about the real clock sets "TTYD_CLOCK_DATE": null
HOUSE_DATE = "2026-11-01"
# every row starts as before setups (0.7.0, port/include/port/presets.h): a new install (fresh_install, a launcher
# row's first start) keeps every setting at its default, as the ~11k rows were written for, instead of the default
# setup (Classic+: no modes, no side jobs, no Multiplayer tab). A row about setups' own new install sets
# "TTYD_SETUP_BASELINE": null in its env. (A settings.txt from the house is no new install: nothing changes there.)
HOUSE_SETUP_BASELINE = "1"
HOUSE_SETTINGS = {"skip_intro": 1, "fullscreen": 0, "discord_status": 0, "settings_hint_shown": 1,
                  # (the Pixls join with their partners, as every Pixl row was written for; a player's default is won
                  # from their bosses, spm_bosses.cpp: the pixlboss rows set spm_pixl_join 1 themselves)
                  "spm_pixl_join": 0}
# a fresh user folder's settings.txt stands for one this release wrote: its one-time upgrade steps' marks set
# (settings_aurora.c's portSettingsLoad: without wide_hud_050 a file reads as 0.4.x's, and wide_hud=0 in it, a
# scenario's own, would be turned on); a scenario that tests the step sets the mark to 0
# (the graduated Labs' one-time carry-over too, settings_layout.cpp's portLabsCarryOver: a first launch with
# another $TTYD_LABS, e.g. remake2d_prepare's, read the switch as off and set the row off for the next launch,
# so rf_bros_attacks.battle__gc found Bros. Attacks Off; item_wheel left out: setp1_wheel_* test its carry-over)
# (settings merges 3 and 5: pm64_integration's switch gone, Paper Mario 64 partners and Tattle cards' Classic duels)
# (remake_rooms_060 left out on purpose: a fresh folder's file reads as one from before the remake look's split,
# remake_look.cpp, so rows keep what they were written for: no remake_look line, the look off; remake_look=1, the one
# switch, the rooms on too. A row of the split sets remake_rooms, or the mark, itself. remake_levels_060 left out
# alike: a row's remake_look and remake_rooms are in the numbers before the three rows (0 off, 1 on, 2 on, lighter)
# and carried over as a player's are, unless the row sets that mark and writes the new ones)
HOUSE_SETTINGS_NEW = {"wide_hud_050": 1, "lab_pm64_bosses_one": 1, "lab_bros_attacks_one": 1, "remake_look_060": 1,
                      "lab_pm64_integration_one": 1, "pm64_partners_060": 1, "cards_stage_060": 1,
                      "badge_stall_060": 1, "recap_060": 1, "remake_rules_060": 1, "pixl_spread_060": 1,
                      # (0.7.0: the changed defaults and the new default keys kept off for a file from before;
                      # settings_layout.cpp defaultsCarryOver, bindings.cpp portBindingsCarryOver)
                      "defaults_070": 1, "bindings_070": 1}


def house_settings(s):
    """the house settings for scenario s: paper notes off unless it tests them ($TTYD_NOTES_TEST), as live notes
    from the real relay land where players left them: one by Petal Meadows' west pipe took the Spin Dash tests'
    tap of L (a tap of L at a note reads it), t51o03 pm64_spin_*"""
    return dict(HOUSE_SETTINGS, update_check=0, paper_notes=1 if "TTYD_NOTES_TEST" in json.dumps(s) else 0)
# lines that fail any run (map_sweep.py's signatures)
FAILURES = {
    "panic": r"^OSPanic ",
    "crash": r"\*\*\* crash",
    "stall": r"\*\*\* stall",
    "warp": r"^\[warp\] FAIL",
    "stuck": r"^\[story\] (STUCK|NO CONTROL)",
    "input": r"^\[input\] .*not reached",
    "window": r"^\[testpass\] visible window",
    # a device flow's expectation not met, or a motion not back to standing in time (port/src/common/flows_pc.c)
    "flows": r"^\[flows\] (FAIL|STUCK)",
    # played through (0.6.0): an expect control|motion|moved not met with the controls held, a watch's motion or
    # control not back (port/src/common/input_pc.c's checkFrame), a through with nothing to carry; a shot never
    # taken, an until's (0.6.0 test waits)
    "input_stuck": r"^\[input\] (STUCK|FAIL: (expect|through|shot|until))",
    # a battle that started with no music playing (seq_battle.c's portMusicBattleCheck: it plays a fallback, but
    # the fight asked for a track the game hasn't, or none)
    "silent_battle": r"^\[music\] battle with no music",
    # a draw-list entry drawn twice in one game frame: draw code that runs again for a frame the game didn't
    # advance (an in-between frame, stereo's other eye) changes the game (interp_replay_aurora.c's check)
    "drawonce": r"^\[drawonce\] FAIL",
    # $TTYD_PAUSE_ROW's path or row not found (pause_settings_aurora.c): no quiet fallback to some other row, as a
    # path in English under another menu language once did
    "pause_row": r"^\[pause_row\] no match",
    # a fixed-size registry of Paper Cut's own with no room for one more (port/include/port/registry_full.h): a
    # feature silently off. The frame hook slot once filled and the story test hooks never ran
    "registry_full": r"^\[(registry|hooks)\] FULL",
}


# --- PNG (8-bit grey, RGB or RGBA, not interlaced: what the game and the launcher write) ---

def png_read(path):
    data = open(path, "rb").read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError(f"{path}: not a PNG")
    pos, idat, w = 8, [], 0
    while pos < len(data):
        n, kind = struct.unpack(">I4s", data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + n]
        pos += 12 + n
        if kind == b"IHDR":
            w, h, depth, ctype, _, _, interlace = struct.unpack(">IIBBBBB", body)
            if depth != 8 or interlace or ctype not in (0, 2, 4, 6):
                raise ValueError(f"{path}: PNG kind not read (depth {depth}, colour {ctype})")
            bpp = {0: 1, 2: 3, 4: 2, 6: 4}[ctype]
        elif kind == b"IDAT":
            idat.append(body)
        elif kind == b"IEND":
            break
    raw = zlib.decompress(b"".join(idat))
    stride = w * bpp
    out = bytearray(h * w * 4)
    prev = bytearray(stride)
    p = 0
    for y in range(h):
        f = raw[p]
        line = bytearray(raw[p + 1:p + 1 + stride])
        p += 1 + stride
        if f == 1:
            for i in range(bpp, stride):
                line[i] = (line[i] + line[i - bpp]) & 255
        elif f == 2:
            for i in range(stride):
                line[i] = (line[i] + prev[i]) & 255
        elif f == 3:
            for i in range(stride):
                left = line[i - bpp] if i >= bpp else 0
                line[i] = (line[i] + ((left + prev[i]) >> 1)) & 255
        elif f == 4:
            for i in range(stride):
                a = line[i - bpp] if i >= bpp else 0
                b = prev[i]
                c = prev[i - bpp] if i >= bpp else 0
                pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        prev = line
        o = y * w * 4
        for x in range(w):
            px = line[x * bpp:x * bpp + bpp]
            if bpp == 1:
                rgba = (px[0], px[0], px[0], 255)
            elif bpp == 2:
                rgba = (px[0], px[0], px[0], px[1])
            elif bpp == 3:
                rgba = (px[0], px[1], px[2], 255)
            else:
                rgba = tuple(px)
            out[o + x * 4:o + x * 4 + 4] = bytes(rgba)
    return w, h, out


def png_write(path, w, h, rgba):
    rows = b"".join(b"\x00" + bytes(rgba[y * w * 4:(y + 1) * w * 4]) for y in range(h))

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body) & 0xFFFFFFFF)

    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)) +
                chunk(b"IDAT", zlib.compress(rows, 6)) + chunk(b"IEND", b""))


def image_diff(a_path, b_path, diff_path, tolerance=8, threshold=0.002):
    """Compare two captures. The diff image: the new capture dimmed, differing pixels red."""
    aw, ah, a = png_read(a_path)
    bw, bh, b = png_read(b_path)
    if (aw, ah) != (bw, bh):
        return {"ok": False, "why": f"size {bw}x{bh}, reference {aw}x{ah}"}
    n = aw * ah
    diff = bytearray(n * 4)
    bad = 0
    worst = 0
    for i in range(0, n * 4, 4):
        d = max(abs(a[i] - b[i]), abs(a[i + 1] - b[i + 1]), abs(a[i + 2] - b[i + 2]))
        if d > worst:
            worst = d
        if d > tolerance:
            bad += 1
            diff[i:i + 4] = b"\xff\x00\x00\xff"
        else:
            g = (b[i] * 3 + b[i + 1] * 6 + b[i + 2]) // 30
            diff[i:i + 4] = bytes((g, g, g, 255))
    frac = bad / n
    res = {"ok": frac <= threshold, "differing": bad, "fraction": round(frac, 6), "max_channel": worst}
    if bad:
        png_write(diff_path, aw, ah, diff)
        res["diff"] = os.path.relpath(diff_path, OUT_ROOT)
    return res


# --- stereoscopic 3D: is there depth between the two eyes? ---
#
# A capture of a stereo layout is split into its eyes (side by side: left eye on the left; top and bottom:
# left eye on top; anaglyph: red-cyan's red channel is the left eye and green+blue the right, green-magenta's
# green the left and red+blue the right; stereo.cpp's compose shader). Each eye is sampled to about 320 x 180
# and cut into blocks; a block with texture is matched along x between the eyes (normalised cross-correlation),
# its disparity d = x in the right eye - x in the left, in sampled pixels: d > 0 is behind the screen, d < 0 in
# front of it, 0 at screen depth (the HUD, menus, and with "3D depth" at 0 everything).

STEREO_LAYOUTS = {"sbs": 1, "sbs_half": 2, "tb": 3, "tb_half": 4, "red_cyan": 5, "green_magenta": 6}


def stereo_eyes(path, layout):
    """The two eyes of a stereo capture as grey planes: (left, right, width, height), sampled."""
    w, h, px = png_read(path)
    mode = STEREO_LAYOUTS[layout]
    if mode == 1:  # each eye its own shape: half the width, the middle half of the height
        rects = ((0, h // 4, w // 2, h * 3 // 4), (w // 2, h // 4, w // 2 + w // 2, h * 3 // 4))
    elif mode == 2:
        rects = ((0, 0, w // 2, h), (w // 2, 0, w // 2 + w // 2, h))
    elif mode == 3:  # half the height, the middle half of the width
        rects = ((w // 4, 0, w * 3 // 4, h // 2), (w // 4, h // 2, w * 3 // 4, h // 2 + h // 2))
    elif mode == 4:
        rects = ((0, 0, w, h // 2), (0, h // 2, w, h // 2 + h // 2))
    else:
        rects = ((0, 0, w, h), (0, 0, w, h))
    x0, y0, x1, y1 = rects[0]
    ew, eh = x1 - x0, y1 - y0
    sx = max(1, ew // 320)
    sy = max(1, eh // 180)
    gw, gh = ew // sx, eh // sy

    def plane(rect, pick):
        rx, ry = rect[0], rect[1]
        out = [0.0] * (gw * gh)
        for gy in range(gh):
            row = ((ry + gy * sy) * w + rx) * 4
            for gx in range(gw):
                o = row + gx * sx * 4
                out[gy * gw + gx] = pick(px[o], px[o + 1], px[o + 2])
        return out

    if mode == 5:
        left = plane(rects[0], lambda r, g, b: float(r))
        right = plane(rects[1], lambda r, g, b: (g + b) * 0.5)
    elif mode == 6:
        left = plane(rects[0], lambda r, g, b: float(g))
        right = plane(rects[1], lambda r, g, b: (r + b) * 0.5)
    else:
        luma = lambda r, g, b: r * 0.299 + g * 0.587 + b * 0.114
        left = plane(rects[0], luma)
        right = plane(rects[1], luma)
    return left, right, gw, gh


def stereo_disparity(path, layout, block=(16, 12), search=20, min_std=6.0, min_ncc=0.7):
    """Each textured block's disparity between the eyes: a list of (fx, fy, d, ncc), fx/fy the block's centre as
    a share of the eye's width and height."""
    left, right, gw, gh = stereo_eyes(path, layout)
    bw, bh = block
    out = []
    for by in range(0, gh - bh + 1, bh):
        for bx in range(search, gw - bw - search + 1, bw):
            lv = [left[(by + y) * gw + bx + x] for y in range(bh) for x in range(bw)]
            n = len(lv)
            lm = sum(lv) / n
            lc = [v - lm for v in lv]
            ls = sum(v * v for v in lc)
            if (ls / n) ** 0.5 < min_std:
                continue
            best, bestd = -2.0, 0
            for d in range(-search, search + 1):
                rv = [right[(by + y) * gw + bx + d + x] for y in range(bh) for x in range(bw)]
                rm = sum(rv) / n
                num = 0.0
                rs = 0.0
                for i in range(n):
                    c = rv[i] - rm
                    num += lc[i] * c
                    rs += c * c
                if rs <= 0:
                    continue
                ncc = num / (ls * rs) ** 0.5
                if ncc > best or (ncc == best and abs(d) < abs(bestd)):
                    best, bestd = ncc, d
            if best >= min_ncc:
                out.append(((bx + bw / 2) / gw, (by + bh / 2) / gh, bestd, round(best, 3)))
    return out


def stereo_verdict(path, layout, check):
    """Checks one capture against a scenario's stereo_check; returns (summary, [failures])."""
    blocks = stereo_disparity(path, layout)
    why = []
    ds = sorted(b[2] for b in blocks)
    n = len(ds)
    summary = {"blocks": n}
    if n < 8:
        return summary, [f"only {n} textured blocks matched between the eyes (not a {layout} picture?)"]
    # (a shift of one sampled pixel is the eyes' own sampling: the compose's box filter puts a flat picture at 0 or
    # 1 by column; moving means 2 or more)
    moving = sum(1 for d in ds if abs(d) >= 2) / n
    p10, p50, p90 = ds[n // 10], ds[n // 2], ds[(n * 9) // 10]
    behind = sum(1 for d in ds if d > 0)
    front = sum(1 for d in ds if d < 0)
    summary.update({"moving": round(moving, 3), "p10": p10, "p50": p50, "p90": p90, "behind": behind,
                    "front": front})
    def median_in(rect):
        ins = sorted(b[2] for b in blocks if rect[0] <= b[0] <= rect[2] and rect[1] <= b[1] <= rect[3])
        return (ins[len(ins) // 2], len(ins)) if ins else (None, 0)
    if check.get("depth", True):
        if moving < check.get("min_moving", 0.15):
            why.append(f"{moving:.0%} of blocks shifted between the eyes (no depth)")
        if p90 - p10 < check.get("min_spread", 2):
            why.append(f"disparity spread {p10}..{p90}: one plane, no depth between near and far")
        # the right way round: what is near (by default the bottom of the picture, the floor at the camera's feet)
        # nearer than what is far (the top half), so the eyes aren't swapped
        near, nn = median_in(check.get("near", [0.0, 0.85, 1.0, 1.0]))
        far, nf = median_in(check.get("far", [0.0, 0.0, 1.0, 0.5]))
        summary.update({"near": near, "far": far})
        if check.get("direction", True):
            if not nn or not nf:
                why.append(f"no textured blocks to tell near ({nn}) from far ({nf})")
            elif near + check.get("min_gap", 1) > far:
                why.append(f"near median d {near} not in front of far median d {far}: the eyes swapped, or flat")
    else:
        if moving > check.get("max_moving", 0.05):
            why.append(f"{moving:.0%} of blocks shifted with no depth asked for")
    for rect in check.get("hud", []):  # fx0, fy0, fx1, fy1 in the eye: at screen depth
        inside = sorted((b for b in blocks if rect[0] <= b[0] <= rect[2] and rect[1] <= b[1] <= rect[3]),
                        key=lambda b: b[2])
        tol = check.get("hud_tolerance", 1)  # (a sampled pixel: the eyes' box filter and a block's edges)
        off = [b for b in inside if abs(b[2]) > tol]
        mid = inside[len(inside) // 2][2] if inside else None
        summary.setdefault("hud", []).append({"rect": rect, "blocks": len(inside), "off": len(off), "median": mid})
        if not inside:
            why.append(f"no textured block in the HUD's place {rect}")
        elif len(off) > len(inside) * check.get("hud_off_share", 0.1) or abs(mid) > tol:
            why.append(f"HUD {rect}: median d {mid}, {len(off)} of {len(inside)} blocks off screen depth "
                       f"(d {sorted({b[2] for b in off})})")
    return summary, why


def bloom_verdict(off_path, on_path, check):
    """bloom_check: the glow bloom adds (the capture with it on minus the one with it off, a frame or two apart) must
    lie on what glows (the off capture's bright parts), in each half of the frame: the shift that best lines the glow
    up with its source (cross-correlation, across and then down) must be about none. A glow drawn squeezed, flipped
    or offset (widescreen's squeeze left on its full-frame draw: a see-through copy of the bright things pulled
    towards the middle) lines up best shifted, the left half's one way and the right's the other. (Bright things
    with no glow, the HUD drawn after it, only lower every shift's score alike.) Returns (summary, [failures]); the
    shifts are shares of the frame's width and height."""
    w, h, off = png_read(off_path)
    w2, h2, on = png_read(on_path)
    if (w, h) != (w2, h2):
        return {}, [f"the captures differ in size ({w}x{h}, {w2}x{h2})"]
    level = check.get("level", 150)  # what glows: the off capture's luma above this
    step = check.get("step", 4)  # sampled every step pixels
    tol = check.get("max_shift", 0.01)
    reach = check.get("search", 0.15)  # the shifts tried, up to this share of the width / height
    gw, gh = w // step, h // step
    glow, src = [0.0] * (gw * gh), [0.0] * (gw * gh)
    for gy in range(gh):
        row = gy * step * w
        for gx in range(gw):
            o = (row + gx * step) * 4
            lo = (off[o] * 299 + off[o + 1] * 587 + off[o + 2] * 114) // 1000
            ln = (on[o] * 299 + on[o + 1] * 587 + on[o + 2] * 114) // 1000
            g = ln - lo
            glow[gy * gw + gx] = g if g > 2 else 0.0  # (a level or two: the captures' own noise)
            src[gy * gw + gx] = max(lo - level, 0)

    def best(x0, x1, axis):
        """the shift (in samples) that best lines up the glow in columns x0..x1 with the source"""
        lim = max(1, int((gw if axis == 0 else gh) * reach))
        scores = {}
        for d in range(-lim, lim + 1):
            num = 0.0
            for gy in range(gh):
                sy = gy - d if axis == 1 else gy
                if not 0 <= sy < gh:
                    continue
                for gx in range(x0, x1):
                    gv = glow[gy * gw + gx]
                    if gv:
                        sx = gx - d if axis == 0 else gx
                        if 0 <= sx < gw:
                            num += gv * src[sy * gw + sx]
            scores[d] = num
        top = max(scores.values())
        return min((d for d in scores if scores[d] == top), key=abs), top

    summary, why = {}, []
    for name, (x0, x1) in (("left", (0, gw // 2)), ("right", (gw // 2, gw))):
        gsum = sum(glow[gy * gw + gx] for gy in range(gh) for gx in range(x0, x1))
        ssum = sum(src[gy * gw + gx] for gy in range(gh) for gx in range(x0, x1))
        if ssum < check.get("min_source", 500):
            summary[name] = "nothing bright"
            continue
        if gsum < ssum * check.get("min_glow", 0.02):
            why.append(f"{name}: no glow (glow {gsum:.0f} for source {ssum:.0f})")
            continue
        dxs, _ = best(x0, x1, 0)
        dys, _ = best(x0, x1, 1)
        dx, dy = dxs * step / w, dys * step / h
        summary[name] = {"dx": round(dx, 4), "dy": round(dy, 4), "glow": round(gsum), "source": round(ssum)}
        if abs(dx) > tol or abs(dy) > tol:
            why.append(f"{name}: the glow lines up with its source {dx:+.3f} wide, {dy:+.3f} high off (over {tol}): "
                       "a shifted copy, not a glow around it")
    if all(v == "nothing bright" for v in summary.values()):
        why.append("nothing bright in either half to glow")
    return summary, why


def bmp_rows(path):
    """an uncompressed BMP (a burst's, TTYD_USER_SHOT_FORMAT=bmp): (w, h, bytes a pixel, rows top first)"""
    d = open(path, "rb").read()
    off = struct.unpack_from("<I", d, 10)[0]
    w, h = struct.unpack_from("<ii", d, 18)
    bpp = struct.unpack_from("<H", d, 28)[0] // 8
    stride = (w * bpp + 3) & ~3
    n = abs(h)
    return w, n, bpp, [d[off + (y if h < 0 else n - 1 - y) * stride:][:w * bpp] for y in range(n)]


def burst_luma(path, grid, step=3):
    """a burst frame's mean brightness (Rec. 709 luma, 0..255) in each cell of a grid (cols, rows), row by row"""
    gx, gy = grid
    if path.endswith(".bmp"):
        w, h, bpp, rows = bmp_rows(path)
        bgr = True
    else:
        w, h, px = png_read(path)
        bpp, bgr = 4, False
        rows = [bytes(px[y * w * 4:(y + 1) * w * 4]) for y in range(h)]
    sums = [0.0] * (gx * gy)
    counts = [0] * (gx * gy)
    for y in range(0, h, step):
        row, cy = rows[y], min(gy - 1, y * gy // h)
        for x in range(0, w, step):
            o = x * bpp
            r, g, b = (row[o + 2], row[o + 1], row[o]) if bgr else (row[o], row[o + 1], row[o + 2])
            c = cy * gx + min(gx - 1, x * gx // w)
            sums[c] += 0.2126 * r + 0.7152 * g + 0.0722 * b
            counts[c] += 1
    return [s / max(n, 1) for s, n in zip(sums, counts)]


def burst_luma_moving(files, grid, scale=2, reach=32):
    """flicker_check's "motion": true (a row whose camera pans: a walk): each cell's brightness as a running sum of
    its frame-to-frame changes measured after the picture's own shift (phase correlation, up to reach pixels at
    1/scale size), over the pixels both frames show. A lamp post or a wall edge carried into a cell by the pan is no
    step then, and the picture's edge where new view comes in is left out; a light that pops is still a step.
    Needs numpy and Pillow"""
    import numpy as np
    from PIL import Image
    gx, gy = grid

    def gray(p):
        im = Image.open(p).convert("L")
        im = im.resize((max(1, im.width // scale), max(1, im.height // scale)), Image.BILINEAR)
        return np.asarray(im, dtype=np.float32)

    def cells(a, mask):
        h, w = a.shape
        out = []
        for cy in range(gy):
            for cx in range(gx):
                sl = (slice(cy * h // gy, (cy + 1) * h // gy), slice(cx * w // gx, (cx + 1) * w // gx))
                m = mask[sl]
                out.append(float(a[sl][m].mean()) if m.any() else float("nan"))
        return out

    if not files:
        return []
    prev = gray(files[0])
    lum = [cells(prev, np.ones(prev.shape, bool))]
    for f in files[1:]:
        cur = gray(f)
        spec = np.fft.fft2(cur) * np.conj(np.fft.fft2(prev))
        r = np.fft.ifft2(spec / (np.abs(spec) + 1e-9)).real
        dy, dx = np.unravel_index(int(r.argmax()), r.shape)
        dy = int(dy - r.shape[0] if dy > r.shape[0] // 2 else dy)
        dx = int(dx - r.shape[1] if dx > r.shape[1] // 2 else dx)
        if abs(dx) > reach or abs(dy) > reach:
            dx = dy = 0
        moved = np.roll(prev, (dy, dx), axis=(0, 1))
        mask = np.ones(cur.shape, bool)
        if dy > 0:
            mask[:dy, :] = False
        elif dy < 0:
            mask[dy:, :] = False
        if dx > 0:
            mask[:, :dx] = False
        elif dx < 0:
            mask[:, dx:] = False
        a, b = cells(cur, mask), cells(moved, mask)
        lum.append([l + (x - y if x == x and y == y else 0.0) for l, x, y in zip(lum[-1], a, b)])
        prev = cur
    return lum


def flicker_events(burst_dir, check):
    """the flicker sweep's detector: each frame's brightness per grid cell; a flicker is a cell whose brightness jumps
    by at least `jump` in one frame and comes back (an opposite jump to within jump/2 of where it was) within `back`
    frames. A camera moving smoothly, a fade or a cut doesn't (no jump, or no return); a pop of the light that comes
    back does. Returns (frames, [(frame, cell, jump)])"""
    files = sorted(glob.glob(os.path.join(burst_dir, "*.bmp")) + glob.glob(os.path.join(burst_dir, "*.png")))
    grid = tuple(check.get("grid", (8, 6)))
    jump, back = float(check.get("jump", 8)), int(check.get("back", 8))
    # a flicker is a step, not a ramp: the jump and the step back each carry at least this share of the excursion
    # (a lamp or Mario passing through a cell as the camera scrolls rises and falls over several frames of ~jump each:
    # r68_flicker1's jin_07 and gor_01 events; las_29's floor toggling 26 <-> 50 a frame is all step)
    share = float(check.get("step_share", 0.6))
    lum = burst_luma_moving(files, grid) if check.get("motion") else [burst_luma(f, grid) for f in files]
    events = []
    for c in range(grid[0] * grid[1]):
        t = 1
        while t < len(lum):
            d = lum[t][c] - lum[t - 1][c]
            # (and not mid-ramp: no step of half a jump the same way just before or after)
            ramp = any(0 < k < len(lum) and (lum[k][c] - lum[k - 1][c]) * d > 0 and
                       abs(lum[k][c] - lum[k - 1][c]) >= jump / 2 for k in (t - 1, t + 1))
            if abs(d) >= jump and not ramp:
                before = lum[t - 1][c]
                for u in range(t + 1, min(len(lum), t + 1 + back)):
                    du = lum[u][c] - lum[u - 1][c]
                    if du * d < 0 and abs(du) >= jump / 2 and abs(lum[u][c] - before) <= jump / 2:
                        peak = max(abs(lum[k][c] - before) for k in range(t, u))
                        if abs(d) >= share * peak and abs(du) >= share * abs(lum[u - 1][c] - before):
                            events.append((t, c, round(d, 1)))
                        t = u
                        break
            t += 1
    return len(files), sorted(events)


def flicker_verdict(burst_dir, check, text=""):
    """flicker_check: the burst has no flicker (flicker_events) in more cells than "max_events" allows (0), past the
    cells listed in "ignore" (the remake's own animated lights there: a flame); and the run's log has no lamp set
    churn or light state flicker (room_lamps.cpp, remake_3d.cpp roomLight). Returns (summary, [failures])"""
    frames, events = flicker_events(burst_dir, check)
    why = []
    if frames < check.get("frames", 2):
        return {"frames": frames}, [f"flicker_check: {frames} frames in {burst_dir}, {check.get('frames', 2)} wanted"]
    ignore = set(check.get("ignore", []))
    bad = [e for e in events if e[1] not in ignore]
    cells = sorted({e[1] for e in bad})
    summary = {"frames": frames, "events": len(bad), "cells": cells, "first": bad[:8]}
    if len(bad) > check.get("max_events", 0):
        why.append(f"flicker_check: {len(bad)} flicker(s) in cells {cells} (frame, cell, jump): {bad[:8]}")
    for pat, what in ((r"^\[remake3d\] lamps .*: set churn", "lamp set churn"),
                      (r"^\[remake3d\] light .*: state flicker", "light state flicker")):
        hits = re.findall(pat + r".*$", text, re.M)
        summary[what.replace(" ", "_")] = len(hits)
        if hits:
            why.append(f"flicker_check: {what}: {hits[0]}")
    sets = len(re.findall(r"^\[remake3d\] lamps .*: set ", text, re.M))
    summary["lamp_set_lines"] = sets
    return summary, why


def pace_numbers(burst_dir, check):
    """pace_check's numbers: the burst's frames, each one's change from the one before in the box (mean luma
    difference, 0..255) and the stretches of motion (lists of frame indices into the changes)"""
    import numpy as np
    from PIL import Image
    files = sorted(glob.glob(os.path.join(burst_dir, "*.bmp")) + glob.glob(os.path.join(burst_dir, "*.png")))
    x0, y0, x1, y1 = check.get("box", (0, 0, 1, 1))
    moving, gap = float(check.get("moving", 0.3)), int(check.get("gap", 30))
    diffs, prev = [], None
    for f in files:
        a = np.asarray(Image.open(f).convert("L"), dtype=np.float32)
        h, w = a.shape
        a = a[int(y0 * h):max(int(y1 * h), int(y0 * h) + 1), int(x0 * w):max(int(x1 * w), int(x0 * w) + 1)]
        if prev is not None:
            diffs.append(float(np.abs(a - prev).mean()))
        prev = a
    stretches, cur, quiet = [], [], 0
    for i, d in enumerate(diffs):
        if d >= moving:
            if cur and quiet > gap:
                stretches.append(cur[:len(cur) - quiet])
                cur = []
            cur.append(i)
            quiet = 0
        elif cur:
            cur.append(i)
            quiet += 1
    if cur:
        stretches.append(cur[:len(cur) - quiet] if quiet else cur)
    return len(files), diffs, [s for s in stretches if s]


def pace_verdict(burst_dir, check):
    """pace_check: in every stretch of motion (pace_numbers) no more than max_run frames shown in a row unchanged,
    at most max_still of them unchanged, the changes' spread at most max_cv of their mean; at least min_moving frames
    that move in all. Returns (summary, [failures])"""
    frames, diffs, stretches = pace_numbers(burst_dir, check)
    still, moving = float(check.get("still", 0.05)), float(check.get("moving", 0.3))
    if frames < check.get("frames", 2):
        return {"frames": frames}, [f"pace_check: {frames} frames in {burst_dir}, {check.get('frames', 2)} wanted"]
    why, rows = [], []
    moved = sum(1 for d in diffs if d >= moving)
    for st in stretches:
        vals = [diffs[i] for i in st]
        run = best = 0
        for v in vals:
            run = run + 1 if v < still else 0
            best = max(best, run)
        share = sum(1 for v in vals if v < still) / len(vals)
        mean = sum(vals) / len(vals)
        cv = (sum((v - mean) ** 2 for v in vals) / len(vals)) ** 0.5 / mean if mean > 0 else 0.0
        rows.append({"from": st[0] + 1, "frames": len(st), "longest_still": best, "still": round(share, 3),
                     "cv": round(cv, 3)})
        if len(st) < int(check.get("min_stretch", 6)):
            continue  # (a blip: a single step, not motion)
        if best > int(check.get("max_run", 4)):
            why.append(f"pace_check: {best} frames in a row unchanged in the motion from frame {st[0] + 1} "
                       f"({len(st)} frames; at most {check.get('max_run', 4)})")
        if check.get("max_still") is not None and share > float(check["max_still"]):
            why.append(f"pace_check: {share:.0%} of the frames unchanged in the motion from frame {st[0] + 1} "
                       f"(at most {float(check['max_still']):.0%})")
        if check.get("max_cv") is not None and cv > float(check["max_cv"]):
            why.append(f"pace_check: uneven steps in the motion from frame {st[0] + 1}: spread {cv:.2f} of their "
                       f"mean (at most {check['max_cv']})")
        # jitter: over each window of frames, the mean change between one frame's step and the next's against the
        # mean step; the worst window (a fade stepping 3.5, 0, 3.5, 0, 0: 1.4; blended, even steps: 0.2)
        win = int(check.get("window", 24))
        worst, at = 0.0, st[0]
        for k in range(0, max(1, len(vals) - win + 1)):
            w = vals[k:k + win]
            m = sum(w) / len(w)
            if len(w) > 2 and m >= moving:
                j = sum(abs(w[q] - w[q - 1]) for q in range(1, len(w))) / (len(w) - 1) / m
                if j > worst:
                    worst, at = j, st[k]
        rows[-1]["jitter"] = round(worst, 3)
        if check.get("max_jitter") is not None and worst > float(check["max_jitter"]):
            why.append(f"pace_check: uneven steps from frame {at + 1}: jitter {worst:.2f} over {win} frames "
                       f"(at most {check['max_jitter']}; the steps of 2 and 3 frames shown a game frame)")
    if moved < int(check.get("min_moving", 10)):
        why.append(f"pace_check: {moved} frames move in the box, {check.get('min_moving', 10)} wanted")
    return {"frames": frames, "moving": moved, "stretches": rows[:12]}, why


def edge_verdict(burst_dir, check):
    """edge_check: every frame shown of a burst (TTYD_USER_SHOT_INBETWEEN=1, bmp) has the same picture rectangle,
    centred, with the bars around it the clear colour (black) in every frame, and no frame with rows or columns at
    the picture's edges cleared that others draw (a bar or line there that flashes). Returns (summary, [failures])."""
    files = sorted(glob.glob(os.path.join(burst_dir, "*.bmp")))
    why = []
    if len(files) < check.get("frames", 2):
        return {"frames": len(files)}, [f"edge_check: {len(files)} frames in {burst_dir}, {check.get('frames', 2)} wanted"]
    clear = bytes(check.get("clear", [0, 0, 0]))
    depth = check.get("rows", 8)
    rects = []
    for f in files:
        w, h, bpp, rows = bmp_rows(f)
        blank = bytes(clear[::-1]) * w if bpp == 3 else None

        def row_clear(y):
            r = rows[y]
            return r == blank if blank is not None else all(r[x:x + 3] == clear[::-1] for x in range(0, len(r), bpp))

        def col_clear(x, y0, y1):
            px = clear[::-1]
            return all(rows[y][x * bpp:x * bpp + 3] == px for y in range(y0, y1 + 1, 3))

        drawn = [y for y in range(h) if not row_clear(y)]
        if not drawn:
            why.append(f"{os.path.basename(f)}: all clear")
            continue
        t, b = drawn[0], drawn[-1]
        lc = [x for x in range(w) if not col_clear(x, t, b)]
        rects.append((os.path.basename(f), w, h, t, b, lc[0], lc[-1]))
    if not rects:
        return {"frames": len(files)}, why
    shapes = {r[3:] for r in rects}
    _, w, h, *_ = rects[0]
    t = min(r[3] for r in rects)
    b = max(r[4] for r in rects)
    left = min(r[5] for r in rects)
    right = max(r[6] for r in rects)
    summary = {"frames": len(rects), "size": [w, h], "picture": [left, t, right - left + 1, b - t + 1],
               "shapes": len(shapes)}
    # the picture centred in the window (the present viewport: bars equal within a pixel)
    if abs(t - (h - 1 - b)) > 1 or abs(left - (w - 1 - right)) > 1:
        why.append(f"edge_check: the picture {summary['picture']} is not centred in {w}x{h}")
    # every frame drawn to the same edges: a frame whose picture starts lower (rows clear at its top) has a bar
    # there the others haven't
    for name, _, _, rt, rb, rl, rr in rects:
        inset = [rt - t, b - rb, rl - left, right - rr]
        if any(0 < v <= depth for v in inset):
            why.append(f"edge_check: {name}: {inset} rows/columns clear inside the picture's edges (top, bottom, "
                       f"left, right) that other frames draw")
            if len(why) > 8:
                break
    return summary, why


# the game's 608 x 480 frame drawn squeezed into a widened one keeps its shape: its sides at this share of the
# capture's height either side of the middle (608 / 480 / 2); a 4:3 picture's at 4 / 3 / 2
WIDE_EDGES = (608.0 / 480.0 / 2.0, 4.0 / 3.0 / 2.0)


def wide_verdict(path, check):
    """wide_check: a capture of a widened frame (wider than 4:3) with an effect, overlay or screen-space pass still
    drawn at 4:3: a straight vertical edge where the 4:3 picture's side would be, down much of the frame's height,
    one side of it flat (a black or coloured bar, a fade or a backdrop that stops there, the uncovered sides of a
    wipe). Per row (every second), a strip just outside that edge and one just inside it, a few pixels wide each:
    the row counts when their colours differ (more than "diff" in a channel) and one strip is flat (within "flat").
    A side fails when its longest run of such rows is "rows" of the height or more (0.35). Returns
    (summary, [failures]); a capture no wider than about 4:3 passes as it is."""
    w, h, px = png_read(path)
    summary = {"aspect": round(w / float(h), 3)}
    if w < h * 1.4:
        return summary, []
    diff = check.get("diff", 28)
    flat = check.get("flat", 10)
    need = check.get("rows", 0.35)
    strip = max(2, h // 160)
    gap = max(2, h // 240)  # (the edge's own antialiased pixel, and a hair either way)
    cx = w / 2.0

    def strip_stats(x0, x1, y):
        lo, hi, tot = [255] * 3, [0] * 3, [0] * 3
        n = 0
        for x in range(max(0, x0), min(w, x1)):
            o = (y * w + x) * 4
            for c in range(3):
                v = px[o + c]
                tot[c] += v
                lo[c] = min(lo[c], v)
                hi[c] = max(hi[c], v)
            n += 1
        if not n:
            return None, 0
        return [t / n for t in tot], max(hi[c] - lo[c] for c in range(3))

    why = []
    for side, sgn in (("left", -1), ("right", 1)):
        best = (0.0, None)
        for share in WIDE_EDGES:
            ex = int(cx + sgn * share * h)
            if sgn < 0:
                outer, inner = (ex - gap - strip, ex - gap), (ex + gap, ex + gap + strip)
            else:
                outer, inner = (ex + gap, ex + gap + strip), (ex - gap - strip, ex - gap)
            if outer[0] < 0 or outer[1] > w:
                continue
            # the flat side is flat well away from the edge (a bar, a fade's sheet), not a stripe of a curtain's
            # pleats or a wall that happens to end there
            wide = max(strip, h // 16)
            wo = (outer[0] - wide + strip, outer[1]) if sgn < 0 else (outer[0], outer[0] + wide)
            wi = (inner[0], inner[0] + wide) if sgn < 0 else (inner[1] - wide, inner[1])
            run = top = 0
            for y in range(0, h, 2):
                mo, _ = strip_stats(outer[0], outer[1], y)
                mi, _ = strip_stats(inner[0], inner[1], y)
                edge = mo is not None and mi is not None and max(abs(mo[c] - mi[c]) for c in range(3)) > diff
                if edge:
                    edge = min(strip_stats(wo[0], wo[1], y)[1], strip_stats(wi[0], wi[1], y)[1]) <= flat
                run = run + 2 if edge else 0
                top = max(top, run)
            if top / float(h) > best[0]:
                best = (top / float(h), "608" if share == WIDE_EDGES[0] else "4:3")
        summary[side] = {"run": round(best[0], 3), "edge": best[1]}
        if best[0] >= need:
            why.append(f"{side}: a straight edge at the {best[1]} picture's side down {best[0]:.0%} of the height "
                       "(an effect still drawn at 4:3)")
    # a black bar at a side, short of the 4:3 picture's side (the black past a set's walls a camera shows, a
    # backdrop or fade drawn a little short): per row, the black run from the frame's edge inward; a side fails
    # when its rows' runs stand as a straight, upright edge (within a pixel) "rows" of the height or more, the run between
    # "bar" of the width (1.5%) and the 4:3 picture's side (wider, the picture itself is dark: a fade, a hole); not when the
    # top or bottom row is black across the middle (the picture drawn inset: a page crumpling away)
    dark = check.get("dark", 10)
    least = max(4, int(w * check.get("bar", 0.015)))
    most = int((w - h * 4.0 / 3.0) / 2.0 + w * 0.02)

    def black_row(y):  # the middle of a row black: the picture itself drawn inset (a page crumpling, a hole, a fade)
        x0, x1 = int(w / 2 - h * 0.6), int(w / 2 + h * 0.6)
        dk = sum(1 for x in range(x0, x1, 2) if max(px[(y * w + x) * 4:(y * w + x) * 4 + 3]) <= dark)
        return dk >= 0.9 * (x1 - x0) / 2
    inset = black_row(1) or black_row(h - 2)
    for side, sgn in (("left", 1), ("right", -1)):
        if inset:
            summary[side]["bar"] = None
            continue
        runs = []
        for y in range(0, h, 2):
            n = 0
            x = 0 if sgn > 0 else w - 1
            while 0 <= x < w and n <= most:
                o = (y * w + x) * 4
                if max(px[o], px[o + 1], px[o + 2]) > dark:
                    break
                n += 1
                x += sgn
            runs.append(n)
        top = run = 0
        at = None
        for n in runs:
            if least <= n <= most and at is not None and abs(n - at) <= 1:
                run += 2
            elif least <= n <= most:
                at, run = n, 2
            else:
                at, run = None, 0
            top = max(top, run)
        summary[side]["bar"] = round(top / float(h), 3)
        if top / float(h) >= need:
            why.append(f"{side}: a black bar at the frame's side down {top / float(h):.0%} of the height "
                       "(black past the set's side or a backdrop drawn short)")
    return summary, why


def hue_share(path, box=None, hue=(0, 360), sat=0.35, light=(0.15, 0.9)):
    """The share of a capture's box (fractions of the frame) whose pixels have that hue (degrees; wrapping when the
    first is the larger), at least that saturated and that light (HSL)."""
    import colorsys
    w, h, px = png_read(path)
    x0, y0, x1, y1 = box or (0.0, 0.0, 1.0, 1.0)
    xa, xb = max(0, int(x0 * w)), min(w, int(x1 * w + 0.5))
    ya, yb = max(0, int(y0 * h)), min(h, int(y1 * h + 0.5))
    h0, h1 = hue
    n = 0
    for y in range(ya, yb):
        o = (y * w + xa) * 4
        for _ in range(xa, xb):
            hh, ll, ss = colorsys.rgb_to_hls(px[o] / 255.0, px[o + 1] / 255.0, px[o + 2] / 255.0)
            o += 4
            if ss < sat or ll < light[0] or ll > light[1]:
                continue
            d = hh * 360.0
            if (h0 <= d <= h1) if h0 <= h1 else (d >= h0 or d <= h1):
                n += 1
    total = max(1, (xb - xa) * (yb - ya))
    return n / total


def hue_verdict(checks, shots_dir, shots):
    """hue_check over a game's captures: ({shot: {what: share}}, problems)."""
    got, bad = {}, []
    for name, rows in (checks or {}).items():
        files = [f for f in shots if f == name + ".png" or f.endswith("__" + name + ".png")]
        if not files:
            bad.append(f"hue_check: no capture {name}")
            continue
        got[name] = {}
        for i, row in enumerate(rows):
            what = row.get("what", f"row {i + 1}")
            share = hue_share(os.path.join(shots_dir, files[0]), row.get("box"), row.get("hue", (0, 360)),
                              row.get("sat", 0.35), row.get("light", (0.15, 0.9)))
            got[name][what] = round(share, 5)
            if "min" in row and share < row["min"]:
                bad.append(f"hue_check: {name}: {what}: {share:.2%} of the box, at least {row['min']:.2%} wanted")
            if "max" in row and share > row["max"]:
                bad.append(f"hue_check: {name}: {what}: {share:.2%} of the box, at most {row['max']:.2%} wanted")
    return got, bad


def frame_budget_verdict(fb, text):
    """frame_budget: each screen's frame work ($TTYD_FPS_LOG's "work N ms mean", a line a second) against the base
    screen's. A screen NAME is the log between its captures NAME_a and NAME_b ("shot NAME_a", "wait 360",
    "shot NAME_b"; the launcher's: its TTYD_LAUNCHER_SHOT captures, "launcher shot: .../NAME_a.png"); the first
    second's line of each is left out (it began before the screen). Fails a screen whose mean work is over the base's
    by more than max_extra_ms and over max_ratio times it. "base_ms": a fixed base in place of a screen's (the
    launcher has no play to measure against)."""
    lines = text.splitlines()

    def window(name):
        at = {}
        for i, ln in enumerate(lines):
            for end in ("a", "b"):
                if (ln.startswith("[shot] wrote ") or ln.startswith("launcher shot: ")) and \
                        re.search(rf"[/\\_]{re.escape(name)}_{end}\.png$", ln.strip()):
                    at.setdefault(end, i)
        if "a" not in at or "b" not in at:
            return None
        pattern = (r"^\[fps\] present \d+: [\d.]+ fps, ([\d.]+) ms mean" if fb.get("metric") == "interval"
                   else r"^\[fps\] present \d+: .*work ([\d.]+) ms mean")
        work = [float(m.group(1)) for ln in lines[at["a"]:at["b"]] if (m := re.match(pattern, ln))]
        work = work[1:]
        return sum(work) / len(work) if work else None

    got, bad = {}, []
    base = float(fb["base_ms"]) if fb.get("base_ms") is not None else window(fb["base"])
    got[fb["base"]] = base
    if base is None:
        return got, [f"frame_budget: no [fps] work lines between {fb['base']}_a and {fb['base']}_b"]
    for name in fb["screens"]:
        w = window(name)
        got[name] = w
        if w is None:
            bad.append(f"frame_budget: no [fps] work lines between {name}_a and {name}_b")
        elif w - base > fb.get("max_extra_ms", 2.0) and w > base * fb.get("max_ratio", 1.5):
            what = "between frames" if fb.get("metric") == "interval" else "of work a frame"
            bad.append(f"frame_budget: {name} {w:.2f} ms {what}, {fb['base']} {base:.2f} ms")
    return got, bad


def flat_bright_share(path, level=190, tolerance=6, step=4):
    """The share of a capture the largest flat, bright region covers (one colour, every channel at least level,
    neighbours within tolerance): a NaN polygon drawn across the screen ("white half"). Sampled every step pixels."""
    w, h, px = png_read(path)
    gw, gh = w // step, h // step
    col = [None] * (gw * gh)
    for gy in range(gh):
        for gx in range(gw):
            o = ((gy * step) * w + gx * step) * 4
            r, g, b = px[o], px[o + 1], px[o + 2]
            if min(r, g, b) >= level:
                col[gy * gw + gx] = (r, g, b)
    seen = bytearray(gw * gh)
    best = 0
    for start in range(gw * gh):
        if col[start] is None or seen[start]:
            continue
        seen[start] = 1
        stack, n = [start], 0
        while stack:
            i = stack.pop()
            n += 1
            c = col[i]
            x = i % gw
            for j in ((i - 1) if x > 0 else -1, (i + 1) if x < gw - 1 else -1, i - gw, i + gw):
                if 0 <= j < gw * gh and not seen[j] and col[j] is not None and \
                        max(abs(col[j][0] - c[0]), abs(col[j][1] - c[1]), abs(col[j][2] - c[2])) <= tolerance:
                    seen[j] = 1
                    stack.append(j)
        best = max(best, n)
    return best / float(gw * gh)


# the Tattle card's picture frame (w/<lang>/win.tpl's 0x37, 216 x 160): its drawn border on each side, and the soft
# paper edge inside it (port/src/aurora/tattle_view_aurora.c FRAME_*; the card's eight copies of the picture, the
# smallest 0.72 of it about the middle)
TATTLE_FRAME = (15, 16, 13, 9)
TATTLE_SOFT = 0.10


def tattle_fill(path, pic, tolerance=40, aspect=False):
    """The share of a Tattle card's picture (pic: x0, y0, x1, y1 on the card's 608 x 480 screen, as the game's
    "[tattle] card:" line gives it) that isn't the card's paper: the enemy drawn on it. The paper's colour is the
    picture's own inside edge (its commonest colour there); a pixel more than tolerance from it (summed over the
    channels) counts. None when the picture isn't inside the capture. aspect: the 608 x 480 screen kept at its
    shape in the middle of a wider (or taller) capture (widescreen, a phone's 20:9), not stretched over it."""
    w, h, px = png_read(path)
    x0, y0, x1, y1 = pic
    sx, sy = w / 608.0, h / 480.0
    ox = oy = 0.0
    if aspect:
        sx = sy = min(sx, sy)
        ox, oy = (w - 608.0 * sx) / 2, (h - 480.0 * sy) / 2
    pw, ph = x1 - x0, y1 - y0
    l, t, r, b = TATTLE_FRAME
    ix0, ix1 = x0 + l + pw * TATTLE_SOFT / 2, x1 - r - pw * TATTLE_SOFT / 2
    iy0, iy1 = y0 + t + ph * TATTLE_SOFT / 2, y1 - b - ph * TATTLE_SOFT / 2
    X0, X1, Y0, Y1 = int(ox + ix0 * sx), int(ox + ix1 * sx), int(oy + iy0 * sy), int(oy + iy1 * sy)
    if X0 < 0 or Y0 < 0 or X1 > w or Y1 > h or X1 - X0 < 8 or Y1 - Y0 < 8:
        return None

    def at(x, y):
        o = (y * w + x) * 4
        return px[o], px[o + 1], px[o + 2]

    edge = {}
    for x in range(X0, X1):
        for y in (Y0, Y1 - 1):
            c = tuple(v >> 3 for v in at(x, y))
            edge[c] = edge.get(c, 0) + 1
    for y in range(Y0, Y1):
        for x in (X0, X1 - 1):
            c = tuple(v >> 3 for v in at(x, y))
            edge[c] = edge.get(c, 0) + 1
    paper = tuple((v << 3) + 4 for v in max(edge, key=edge.get))
    n = drawn = 0
    for y in range(Y0, Y1, 2):
        for x in range(X0, X1, 2):
            c = at(x, y)
            n += 1
            if abs(c[0] - paper[0]) + abs(c[1] - paper[1]) + abs(c[2] - paper[2]) > tolerance:
                drawn += 1
    return drawn / float(n)


def tattle_verdict(s, text, out):
    """tattle_check: each Tattle card the game captured ($TTYD_TATTLE_SHOT's "[tattle] card:" lines) holds a
    picture, neither empty nor all garbage: its drawn share in [min, max]; at least count cards (default 1).
    -> ({capture: share}, [why])"""
    tc = s["tattle_check"]
    lo, hi, want = tc.get("min", 0.04), tc.get("max", 0.9), tc.get("count", 1)
    got, why = {}, []
    for m in re.finditer(r"^\[tattle\] card: kind (\d+) shot (\S+) picture (-?\d+) (-?\d+) (-?\d+) (-?\d+)", text,
                         re.M):
        shots = glob.glob(os.path.join(out, "shots", m.group(2) + ".png")) + \
            glob.glob(os.path.join(out, "shots", "*__" + m.group(2) + ".png"))
        if not shots:
            why.append(f"tattle_check: card {m.group(2)} (kind {m.group(1)}) was not captured")
            continue
        share = tattle_fill(shots[0], tuple(int(m.group(i)) for i in range(3, 7)), aspect=tc.get("aspect", False))
        got[m.group(2)] = None if share is None else round(share, 4)
        if share is None:
            why.append(f"tattle_check: {m.group(2)}: the picture is not inside the capture")
        elif not lo <= share <= hi:
            why.append(f"tattle_check: {m.group(2)} (kind {m.group(1)}): {share:.0%} of its picture drawn, not "
                       f"{lo:.0%} to {hi:.0%} ({'empty' if share < lo else 'garbage or overflowing'})")
    if len(got) < want:
        why.append(f"tattle_check: {len(got)} Tattle card(s) captured, {want} wanted")
    return got, why


# --- scenarios ---

def load_scenario(path):
    if path.endswith(".toml"):
        import tomllib
        with open(path, "rb") as f:
            s = tomllib.load(f)
    else:
        with open(path, encoding="utf-8") as f:
            s = json.load(f)
    s.setdefault("name", os.path.splitext(os.path.basename(path))[0])
    s["path"] = path
    # "start <catalog id>" as the script's first step: the same as "start": the savestate catalog's state
    # (tools/port/savestates.py)
    if isinstance(s.get("input"), list):
        first = next((i for i, ln in enumerate(s["input"]) if ln.strip() and not ln.lstrip().startswith("#")), None)
        if first is not None and s["input"][first].split()[0] == "start" and len(s["input"][first].split()) == 2:
            s["start"] = s["input"][first].split()[1]
            s["input"] = s["input"][:first] + s["input"][first + 1:]
    if s.get("transition") is not None and isinstance(s.get("input"), list):
        s["input_written"] = list(s["input"])
        s["input"] = expand_transitions(s["input"], s["transition"])
    return s


# --- played through (0.6.0): a "transition" block, the controls held through a move's end ---

# "transition": {"hold": "stick 127 0" | "KEYS", "lead": 30, "action": "l", "through": 60, "control_within": 45,
#                "motion": "run", "moved": 40, "then": ["jump", "hammer", "walk 60"], "release": true}
# (or a list of them). Each takes the place of a `transition` line of the input script (the Nth block the Nth
# line), else goes in before its last `end`. hold: what the player keeps holding the whole time (through ...);
# lead: frames of it before the action (a run-up); action: KEYS pressed with it still held; through: frames of
# the move played out, watched; control_within: expect control; motion / moved: expect motion NAME, expect moved
# D (in 30 frames); then: follow-ups, each watched with the hold kept (jump, hammer, partner, spin, walk N, or a
# raw step); release (default true): let go, watched, and control expected again.
TRANSITION_FIELDS = {"hold", "lead", "action", "through", "control_within", "motion", "moved", "then", "release"}
TRANSITION_THEN = {"jump": ["press a", "watch 60"], "hammer": ["press b", "watch 60"],
                   "partner": ["press x", "watch 120"], "spin": ["press l", "watch 60"]}


def transition_steps(t):
    """one transition block as input-script lines"""
    hold = str(t.get("hold", "")).split()
    out = []
    if hold and hold[0] == "stick":
        x, y = hold[1], hold[2]
        keys = hold[3] if len(hold) > 3 else ""
        if t.get("lead"):
            out.append(f"stick {x} {y} {int(t['lead'])}" + (f" {keys}" if keys else ""))
        out.append(f"through stick {x} {y}" + (f" {keys}" if keys else ""))
    elif hold:
        if t.get("lead"):
            out.append(f"hold {hold[0]} {int(t['lead'])}")
        out.append(f"through {hold[0]}")
    if t.get("action"):
        out.append(f"press {t['action']}")
    out.append(f"watch {int(t.get('through', 60))}")
    out.append(f"expect control {int(t.get('control_within', 45))}")
    if t.get("motion"):
        out.append(f"expect motion {t['motion']} 30")
    if t.get("moved"):
        out.append(f"expect moved {t['moved']} 30")
    for step in t.get("then", []):
        w = str(step).split()
        if w and w[0] in TRANSITION_THEN:
            out += TRANSITION_THEN[w[0]] + ["expect control 45"]
        elif w and w[0] == "walk":
            out += [f"watch {int(w[1]) if len(w) > 1 else 60}", "expect control 15"]
        else:
            out.append(str(step))
    if t.get("release", True):
        out += ["release", "watch 30", "expect control 30"]
    return out


def expand_transitions(lines, blocks):
    """an input script with its transition blocks written in (transition_steps)"""
    blocks = list(blocks) if isinstance(blocks, list) else [blocks]
    out = []
    for ln in lines:
        if str(ln).strip() == "transition" and blocks:
            out += transition_steps(blocks.pop(0))
        else:
            out.append(ln)
    if blocks:
        at = max((i for i, ln in enumerate(out) if str(ln).strip() == "end"), default=len(out))
        out[at:at] = [step for b in blocks for step in transition_steps(b)]
    return out


# the scenarios that test a move, a mode or a menu: they must play it through (hold the controls through its end and
# expect control back: a transition block, or a script's own `through` ... `expect control`), else say why not
TRANSITION_GROUPS = {"moves", "modes", "menus", "play_as", "partners", "pm64_spin", "pm64_field", "spring_jump",
                     "t_parasol", "luigi_jump", "luigi_jump_routes", "luigi_jump_frames", "firebreath"}


def plays_through(s):
    """whether a scenario's script holds the controls through and then expects control back"""
    if s.get("transition") is not None:
        return True
    lines = [ln.split("#")[0].strip() for ln in script_lines(s.get("input"))]
    held = [i for i, ln in enumerate(lines) if ln.startswith("through")]
    return bool(held) and any(ln.startswith("expect control") for ln in lines[held[0]:])


def transition_problems(s):
    """a transition block as written: [text] (errors)"""
    t = s.get("transition")
    if t is None:
        return []
    bad = []
    if "online" in s:
        bad.append("transition: a single game's (an online player's script has its own through / expect control)")
    if not isinstance(s.get("input_written", s.get("input")), list):
        bad.append("transition: written into an input script given as a list (not a file)")
    for b in (t if isinstance(t, list) else [t]):
        if not isinstance(b, dict):
            bad.append('transition is {"hold": ..., "action": ..., ...} or a list of them')
            continue
        if set(b) - TRANSITION_FIELDS:
            bad.append(f"transition: unknown fields {sorted(set(b) - TRANSITION_FIELDS)}")
        hold = str(b.get("hold", "")).split()
        if not hold:
            bad.append("transition: no hold (what the player keeps holding: \"stick X Y\" or KEYS)")
        elif hold[0] == "stick" and (len(hold) < 3 or not all(re.fullmatch(r"-?\d+", v) for v in hold[1:3])):
            bad.append(f"transition: hold {b['hold']!r} is \"stick X Y [KEYS]\"")
    if s.get("transition_exempt") is not None:
        bad.append("transition_exempt with a transition block: one or the other")
    return bad


def transition_warnings(s):
    """the play-through rule (warned, not failed, for now): a move, mode or menu scenario that never holds the
    controls through and expects control back, and gives no transition_exempt reason. [text]"""
    if "online" in s or not set(s.get("groups", [])) & TRANSITION_GROUPS:
        return []
    ex = s.get("transition_exempt")
    if ex is not None:
        return [] if isinstance(ex, str) and ex.strip() else ['transition_exempt is "<why it can\'t play through>"']
    if plays_through(s):
        return []
    return ["doesn't play through: hold the controls through the move's end and expect control back (a "
            "transition block, or through ... expect control), or give transition_exempt a reason"]


# files that failed to parse: {path: error}. Each is a FAIL row of every run and lint (never left out quietly:
# a broken file in a group dropped from its report, and the run passed without it)
BROKEN = {}


def all_scenarios():
    paths = sorted(glob.glob(os.path.join(SCENARIOS, "*.json")) + glob.glob(os.path.join(SCENARIOS, "*.toml")))
    # rows made elsewhere (the savestate catalog's generator and validator: tools/port/savestates.py), never committed
    for extra in filter(None, os.environ.get("TESTPASS_EXTRA_SCENARIOS", "").split(os.pathsep)):
        paths += sorted(glob.glob(os.path.join(extra, "*.json")))
    out = []
    from stashed_picks import needs_rooms, needs_ss  # (beside this file)
    for p in paths:
        # one broken file (a regex's "\(" unescaped in JSON, say) fails as itself, not the whole run
        try:
            s = load_scenario(p)
        except (ValueError, OSError) as e:
            BROKEN[p] = str(e)
            print(f"testpass: {os.path.basename(p)} does not parse: {e}", file=sys.stderr)
            continue
        # a row that needs Remake rooms while they are stashed (or the stash's own row while they are in) or Sticker
        # Star while it is stashed (both stashed_picks.py): kept, run as skipped
        if needs_rooms(s):
            HELD_060[s["name"]] = "Remake rooms (%s)" % needs_rooms(s)
        elif needs_ss(s):
            HELD_060[s["name"]] = "Sticker Star (%s), out of the next release" % needs_ss(s)
        out.append(s)
    return out


HELD_060 = {}  # the rows run as skipped, Remake rooms or Sticker Star being stashed: {name: why} (stashed_picks.py)


def broken_rows():
    return [{"scenario": os.path.splitext(os.path.basename(p))[0], "version": "-", "ok": False,
             "why": f"the scenario file does not parse: {e}"} for p, e in sorted(BROKEN.items())]


# --- what a scenario must have: lint (testpass.py lint) and every run's verdict ---

FIELDS = {"name", "path", "desc", "groups", "versions", "backend", "build", "env", "disc", "user_files", "user_from",
          "tree", "portable", "texpack_from", "texpack_scale", "library", "settings", "input", "shots", "ui_shots",
          "fingerprint", "timeout", "exit", "log_must", "log_must_not", "allow_failures", "flat_max", "compare",
          "online", "save_matches", "expect_shots", "file_must", "file_must_not", "new", "shots_partial",
          "shots_unchecked", "stereo_check", "user_gen", "user_dir_slash", "tattle_check", "library_last",
          "expected_fail", "clean_frame", "bloom_check", "edge_check", "flicker_check", "pace_check", "wide_check", "video_check", "clip",
          "livesplit", "transition", "transition_exempt", "hue_check", "strict_waits", "fresh_install",
          "input_written", "start", "start_settle", "catalog_id", "black_ok", "cold_pipelines", "mid_gen", "frame_budget",
          "handmade", "log_same_as", "needs_ap_rig", "audio_oracle", "detail_shots", "repeat_ok"}  # (handmade: a row gen_ftmap_scenarios.py leaves alone; input_written: the script as written, before its transition blocks: load_scenario)
LIVESPLIT_FIELDS = {"late", "drop_after"}
CLIP_FIELDS = {"from", "to", "frames", "step", "width", "max_mb", "dither", "feature", "shows", "window", "gif", "audio"}
ONLINE_FIELDS = {"link", "relay_args", "relay_go", "faults", "seed", "pace", "code", "players", "check", "budget",
                 "join_order"}
PLAYER_FIELDS = {"role", "env", "input", "settings", "version", "backend", "tree", "link", "checked", "log_must",
                 "log_must_not", "exit", "allow_failures", "expect_shots", "user_files", "start_delay", "disc",
                 "faults", "ui_shots", "shots", "build", "user_gen", "relaunch", "hue_check", "optional_build",
                 "repeat_ok"}
CHECK_FIELDS = {"linked", "drift", "progress", "names", "battle_ended", "same_hits", "same_where", "screen", "follow",
                "relay_per_min", "relay_last_min"}


def script_lines(script):
    """an input script's lines (a list, or a file under the repo); [] when it can't be read"""
    if script is None:
        return []
    if isinstance(script, list):
        return [str(x) for x in script]
    try:
        return open(os.path.join(REPO, script), encoding="utf-8").read().splitlines()
    except OSError:
        return []


def script_shots(script):
    """the names an input script's "shot NAME" lines capture (not "companion shot": the second screen's)"""
    return [m.group(1) for ln in script_lines(script) for m in [re.match(r"\s*shot\s+(\S+)", ln)] if m]


def positive_checks(s):
    """what in a scenario shows the game got somewhere (not only that nothing went wrong): a run with none passes
    when the game never started (a missing DLL, an instant exit with no crash line)"""
    got = []
    if "online" in s:
        o = s["online"]
        chk = dict(linked=True, progress=True, battle_ended=False)
        chk.update(o.get("check", {}))
        got += [k for k in ("linked", "progress", "battle_ended") if chk.get(k)]
        if s.get("log_must") or any(pl.get("log_must") for pl in o.get("players", [])):
            got.append("log_must")
        if any(pl.get("expect_shots") for pl in o.get("players", [])):
            got.append("expect_shots")
        if any(pl.get("hue_check") for pl in o.get("players", [])):
            got.append("hue_check")
        return got
    for k in ("log_must", "expect_shots", "save_matches", "fingerprint", "file_must", "stereo_check", "tattle_check",
              "bloom_check", "edge_check", "flicker_check", "pace_check", "wide_check", "video_check", "hue_check",
              "audio_oracle"):
        if s.get(k):
            got.append(k)
    return got


# Features whose Lab switch became their own settings row (settings_layout.cpp kOwnRow, a row off by default):
# $TTYD_LABS=<id> only lets the row show now, it no longer turns the feature on, so a row that names one in
# TTYD_LABS and never sets its row ran with it off (pm64_npcs, echoes; the pm64_npcs rows'
# partners were never there). The id: the row's key. A later LAB -> FEATURE flip of a row off by default adds here.
OWN_ROW_KEYS = {"pm64_npcs": "pm64_npcs", "echoes": "paper_echoes", "coop_badges": "coop_own_badges",
                "one_switch": "one_switch", "turn_order": "battle_order", "lan_find": "online_lan_show"}


def own_row_problems(s):
    """a game naming a kOwnRow feature in TTYD_LABS with the feature's own row never set: in "settings", by
    $TTYD_SET_<key>, or by the player (its TTYD_PAUSE_ROW row, or a settings click on it); "all" names none"""
    out = []
    players = (s.get("online") or {}).get("players") or []  # (online: the top's env and settings go to each game)
    games = [(p.get("role", "player"), p) for p in players] or [("", s)]
    for who, t in games:
        env = dict(s.get("env") or {}, **(t.get("env") or {}))
        sets = dict(s.get("settings") or {}, **(t.get("settings") or {}))
        named = [x.strip() for x in str(env.get("TTYD_LABS") or "").split(",")]
        # (the player turns it on: a game of the run is put on a Start menu settings row, TTYD_PAUSE_ROW)
        by_hand = any((g.get("env") or {}).get("TTYD_PAUSE_ROW") for g in [s] + [g for _, g in games])
        for lab in named:
            key = OWN_ROW_KEYS.get(lab)
            if key is None or key in sets or env.get(f"TTYD_SET_{key}") not in (None, "") or by_hand:
                continue
            out.append(f"TTYD_LABS names {lab}{' (' + who + ')' if who else ''}, whose switch is now its own row "
                       f"(kOwnRow): set \"{key}\" in settings (1 on, 0 for an off test), TTYD_LABS alone leaves it off")
    return out


_FEATURE_IDS = None


def feature_ids():
    """the graduated features (settings_layout.cpp's FEATURE lines): $TTYD_LABS only counts what it names of these"""
    global _FEATURE_IDS
    if _FEATURE_IDS is None:
        try:
            src = open(os.path.join(REPO, "port", "settings", "settings_layout.cpp"), encoding="utf-8").read()
            _FEATURE_IDS = set(re.findall(r'^\s*FEATURE\("([a-z0-9_]+)"', src, re.M))
        except OSError:
            _FEATURE_IDS = set()
    return _FEATURE_IDS


def near(desc, g):
    """the id and an off/hidden word within 40 characters of each other (not just both somewhere in a long text)"""
    off = r"\b(off|hidden|hide|not among|isn.t there|disabled)\b"
    for m in re.finditer(r"(?<![a-z0-9_])" + re.escape(g) + r"(?![a-z0-9_])", desc):
        if re.search(off, desc[max(0, m.start() - 40):m.end() + 40]):
            return True
    return False


_DEFAULT_OFF = None


def default_off_graduated():
    """graduated features that ship OFF: a kPlay (or kOptIn) switch, lab_<id> at 0, no own row (labs.h: a rule change
    as any other). $TTYD_LABS=all or an unset TTYD_LABS never turns one on (only naming it, "id", or a
    TTYD_SET_lab_<id>=1 does), so a row that needs one on must say so"""
    global _DEFAULT_OFF
    if _DEFAULT_OFF is not None:
        return _DEFAULT_OFF
    _DEFAULT_OFF = set()
    try:
        src = open(os.path.join(REPO, "port", "settings", "settings_layout.cpp"), encoding="utf-8").read()
    except OSError:
        return _DEFAULT_OFF

    def arr(name):
        m = re.search(name + r"\[\]\s*=\s*\{(.*?)\n\};", src, re.S)
        return set(re.findall(r'"([a-z0-9_]+)"', re.sub(r"//[^\n]*", "", m.group(1)))) if m else set()

    appear, optin = arr("kAppear"), arr("kOptIn")
    om = re.search(r"kOwnRow\[\]\s*=\s*\{(.*?)\n\};", src, re.S)
    own = set(re.findall(r'\{"([a-z0-9_]+)",\s*\{', om.group(1))) if om else set()
    for e in re.split(r"\n(?=\s{4}(?:FEATURE|LAB|TAG|EXPERIMENTAL)\()", src):
        m = re.match(r'\s{4}FEATURE\("([a-z0-9_]+)"', e)
        if not m:
            continue
        i = m.group(1)
        fl = re.search(r",\s*((?:k[A-Za-z]+|0)(?:\s*\|\s*k[A-Za-z]+)*)\)\s*,", e)
        play = bool(fl) and ("kPlay" in fl.group(1) or "kSaves" in fl.group(1))
        if i not in own and (i in optin or (play and i not in appear)):
            _DEFAULT_OFF.add(i)
    return _DEFAULT_OFF


def default_off_problems(s):
    """a row whose log_must or text names a default-off graduated feature (curtain_call, cards_stage, remix_v2,
    badge_stall, menu_search, recap ...) without turning it on: it runs with the feature off"""
    out = []
    text = " ".join([str(s.get("desc", ""))] + [str(x) for x in (s.get("log_must") or [])]).lower()
    if re.search(r"\b(off|hidden|hide|not among|disabled)\b", text):
        return out
    for t in [s] + ((s.get("online") or {}).get("players") or []):
        env = t.get("env") or {}
        sets = dict(s.get("settings") or {}, **(t.get("settings") or {}))
        items = [x.strip() for x in str(env.get("TTYD_LABS") or "").split(",") if x.strip()]
        if "none" in items:
            continue
        for g in sorted(default_off_graduated() - {"recap", "pm64_integration"}):  # (recap: the word is everywhere; pm64_integration: rows run it off on purpose)
            if ("lab_" + g + "\t0") in json.dumps(s.get("file_must") or {}):  # a fresh-install default check expects it at 0
                continue
            if g in items or ("-" + g) in items or ("lab_" + g) in sets or g in sets or \
                    env.get("TTYD_SET_lab_" + g) is not None:
                continue
            if re.search(r"(?<![a-z0-9_])" + re.escape(g) + r"(?![a-z0-9_])", text):
                out.append(f"the row's text names {g}, a graduated feature that ships off (its switch lab_{g} is 0 by "
                           f"default and TTYD_LABS=all no longer turns it on): set TTYD_SET_lab_{g}=1 in env, "
                           f"or name it in TTYD_LABS")
    return out


def labs_hide_problems(s):
    """a row whose text says a graduated feature is off/hidden while its $TTYD_LABS is a plain list that leaves the
    feature out: a graduated feature (FEATURE) is only hidden by $TTYD_LABS when it is named ("-id" or "none"), so
    leaving it out of a list hides nothing and the row tests the feature ON. Turn it off with $TTYD_SET_<setting>=0"""
    out = []
    desc = str(s.get("desc", "")).lower()
    if not re.search(r"\b(off|hidden|hide|not among|isn.t there|disabled)\b", desc):
        return out
    for t in [s] + ((s.get("online") or {}).get("players") or []):
        env = t.get("env") or {}
        items = [x.strip() for x in str(env.get("TTYD_LABS") or "").split(",") if x.strip()]
        if not items or "none" in items or "all" in items or any(x.startswith("-") for x in items):
            continue
        for g in sorted(feature_ids()):
            if g not in items and near(desc, g) and \
                    str(env.get("TTYD_SET_" + g, env.get("TTYD_SET_lab_" + g, "1"))) != "0":
                out.append(f"the text says {g} is off, but TTYD_LABS lists others and {g} is graduated (a FEATURE): "
                           f"the list hides nothing; set TTYD_SET_{g}=0 (or TTYD_SET_lab_{g}=0), or name -{g}")
    return out


def part_room_problems(s):
    """$TTYD_MAP naming an Excess Express car without its part letter (rsh_01 for rsh_01_a/_b/_c): the map warp
    (trace_pc.c) loads the name as given and the game has no map by it, so the load reads a null MapData
    (seq_mapchange.c _load, v3 rsh_0x_cov at story 405). The player's ways in (Practice's warp, fast travel)
    pick the part; a test names it (_a: morning, _b: afternoon, _c: night; rsh_05 to rsh_08 have _a only)"""
    out = []
    players = (s.get("online") or {}).get("players") or []
    for t in [s] + players:
        m = str((t.get("env") or {}).get("TTYD_MAP") or "")
        if re.match(r"^rsh_0\d(,|$)", m):
            out.append(f"TTYD_MAP {m}: no map by that name (the game has {m[:6]}_a/_b/_c); name the part")
    return out


def settings_place_problems(s):
    """the settings places the row names ($TTYD_PAUSE_ROW, $TTYD_SETTINGS_TAB/FOCUS, row:/srow:/sub: targets, tab=N,
    the "[pause] row/set" and "[s3] settings" lines it expects) that the game can't find today: tools/port/
    settings_paths.py against settings_layout.cpp's table (a stale path fails here in seconds, not after a run)"""
    if s.get("tree"):
        return []  # (another tree's build: its own settings)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import settings_paths
    return settings_paths.problems_for(s)


def lint_scenario(s, by_name):
    """problems with a scenario as written: [text]"""
    bad = []
    unknown = set(s) - FIELDS
    if unknown:
        bad.append(f"unknown fields {sorted(unknown)} (a typo is a check never made)")
    for v in s.get("versions", []):
        if v not in VERSIONS:
            bad.append(f"unknown version {v!r} (one of {', '.join(VERSIONS)})")
    if "livesplit" in s:
        if not isinstance(s["livesplit"], dict) or set(s["livesplit"]) - LIVESPLIT_FIELDS:
            bad.append('livesplit is {"late": seconds, "drop_after": commands} (either may be left out)')
        if "online" in s:
            bad.append("livesplit: a single game's stand-in, not an online run's")
    if not positive_checks(s):
        bad.append("no positive check: add log_must, expect_shots, file_must, save_matches or fingerprint "
                   "(online: keep linked or progress, or a player's log_must)")
    if s.get("exit") == "any" and not positive_checks(s):
        bad.append('exit "any" with no positive check passes a game that never started')
    bad += own_row_problems(s)
    bad += part_room_problems(s)
    bad += labs_hide_problems(s)
    bad += default_off_problems(s)
    if "expected_fail" in s:
        xf = s["expected_fail"]
        if not isinstance(xf, dict) or not xf.get("by") or not xf.get("why"):
            bad.append('expected_fail is {"by": "<the fix that fixes it>", "why": "<the bug>", "match": [regex]}')
        elif not isinstance(xf.get("match"), list) or not xf["match"]:
            # (with none, any failure was XFAIL: a crash, a timeout, a testpass error)
            bad.append('expected_fail needs "match": [regex, ...], the reasons the known bug fails it with')
        else:
            for rx in xf.get("match", []):
                try:
                    re.compile(rx)
                except re.error as e:
                    bad.append(f"expected_fail.match: /{rx}/ is no regular expression: {e}")
    for k in ("user_from", "texpack_from"):
        if s.get(k) and s[k] not in by_name:
            bad.append(f"{k} {s[k]!r} is no scenario")
    if "log_same_as" in s:
        same = s["log_same_as"]
        if not isinstance(same, dict) or not isinstance(same.get("scenario"), str) or \
                not isinstance(same.get("lines"), list) or not same["lines"]:
            bad.append('log_same_as is {"scenario": NAME, "lines": [regex, ...]}')
        else:
            if same["scenario"] not in by_name:
                bad.append(f"log_same_as {same['scenario']!r} is no scenario")
            for rx in same["lines"]:
                try:
                    re.compile(rx)
                except re.error as e:
                    bad.append(f"log_same_as: /{rx}/ is no regular expression: {e}")
    for f in s.get("shots") or []:
        if not isinstance(f, int):
            bad.append(f"shots: {f!r} is not a frame number")
    if "black_ok" in s and (not isinstance(s["black_ok"], list) or not all(isinstance(n, str) for n in s["black_ok"])):
        bad.append('black_ok is ["capture name", ...] (stills that may be black)')
    for k in ("log_must", "log_must_not", "repeat_ok"):
        for rx in s.get(k, []):
            try:
                re.compile(rx)
            except re.error as e:
                bad.append(f"{k}: /{rx}/ is no regular expression: {e}")
    for k in ("file_must", "file_must_not"):
        if k in s and not isinstance(s[k], dict):
            bad.append(f'{k} is {{"file under the run folder": [regular expressions]}}')
    if "online" in s:
        o = s["online"]
        if set(o) - ONLINE_FIELDS:
            bad.append(f"online: unknown fields {sorted(set(o) - ONLINE_FIELDS)}")
        if set(o.get("check", {})) - CHECK_FIELDS:
            bad.append(f"online.check: unknown fields {sorted(set(o['check']) - CHECK_FIELDS)}")
        for i, pl in enumerate(o.get("players", [])):
            if set(pl) - PLAYER_FIELDS:
                bad.append(f"online player {pl.get('role', i)}: unknown fields {sorted(set(pl) - PLAYER_FIELDS)}")
            if pl.get("version") and pl["version"] not in VERSIONS:
                bad.append(f"online player {pl.get('role', i)}: unknown version {pl['version']!r}")
        bad += online_timing_problems(o)
    bad += clip_problems(s)
    bad += transition_problems(s)
    bad += menu_at_problems(s)
    bad += headless_brothers_problems(s)
    bad += fallback_log_problems(s)
    bad += allowed_fail_problems(s)
    bad += settings_place_problems(s)
    if s.get("strict_waits"):  # (a row converted to event waits stays so)
        bad += fixed_wait_problems(s)
    return bad


def clip_problems(s):
    """a "clip" as written: its fields, its marks in the input script, an Aurora backend. [text]"""
    c = s.get("clip")
    if c is None:
        return []
    if not isinstance(c, dict):
        return ['clip is {"from": "@NAME"|frame, "to": "@NAME"|frame, "frames": N, "step": 3, ...}']
    bad = []
    if set(c) - CLIP_FIELDS:
        bad.append(f"clip: unknown fields {sorted(set(c) - CLIP_FIELDS)}")
    if "online" in s:
        # (an online clip: each Aurora player whose script has the marks records its own screen; the screens are
        # put side by side, online_clip_verdict. Online players are headless unless they say otherwise)
        players = s["online"].get("players", [])
        drawn = [pl for pl in players if pl.get("backend", s.get("backend", "headless")) != "headless"]
        if not drawn:
            bad.append('clip: every online player is headless (give the players to record "backend": "offscreen")')
        marks = set()
        for pl in drawn:
            marks |= set(script_shots(pl.get("input")))
    else:
        if s.get("backend") == "headless":
            bad.append("clip: the headless build draws nothing to record (an Aurora backend only)")
        marks = set(script_shots(s.get("input")))
    if (s.get("env") or {}).get("TTYD_BATTLE_SHOTS"):
        marks |= {"boss_start", "boss_end", "boss_won", "boss_turn01", "boss_turn03"}  # (the battle pictures hook's marks: port/include/port/story_test.h)
    if (s.get("env") or {}).get("TTYD_RAID_SHOTS"):
        # (a raid phase's start and 15 s on, the game's own: port/src/aurora/raid_aurora.c setPhase)
        marks |= {f"raid_phase{n}{e}" for n in (2, 3, 4) for e in ("", "_end")}
    for k in ("from", "to"):
        v = c.get(k)
        if v is None:
            if k == "from":
                bad.append('clip: no "from" (a frame, or "@NAME": the input script\'s `shot NAME`)')
            continue
        if isinstance(v, str) and v.startswith("@"):
            # (an achievement toast's marks, "achv_ID" as it comes up and "achv_ID_end" as it goes: the game's own
            # with $TTYD_ACHIEVEMENT_SHOTS, port/src/common/achievements_pc.c)
            toast = (s.get("env") or {}).get("TTYD_ACHIEVEMENT_SHOTS") and v.startswith("@achv_")
            if v[1:] not in marks and not toast:
                bad.append(f"clip.{k}: the input script has no `shot {v[1:]}`")
        elif not isinstance(v, int):
            bad.append(f"clip.{k}: {v!r} is neither a frame nor \"@NAME\"")
    if isinstance(c.get("from"), int) and isinstance(c.get("to"), int) and c["to"] <= c["from"]:
        bad.append("clip: \"to\" is not after \"from\"")
    step = c.get("step", CLIP_STEP)
    if not isinstance(step, int) or not 1 <= step <= 30:
        # (12 and the like: a long clip (the Pixls v2 battles, 5000+ frames) kept under the GIF cap)
        bad.append(f"clip.step: {step!r} (1 to 30 game frames between pictures: 3 is 20 fps, 4 is 15)")
    if c.get("window") and not re.fullmatch(r"\d+x\d+", str(c["window"])):
        bad.append(f"clip.window: {c['window']!r} is not WxH")
    return bad


BROTHERS_IN_BATTLE = re.compile(r"Luigi in the battle|brothers.{0,4}after the battle|Bros\.|bros_")


def headless_brothers_problems(s):
    """Brothers mode's Luigi joins a battle in the Aurora build only (port/src/aurora/brothers_aurora.c): a
    headless game with Brothers mode on fights without him. A scenario checking him in a battle (his log line,
    a Bros. move: TTYD_AUTO_DUO, a [duo] line) must run that game offscreen, else it fails on any run without
    --backend offscreen (pt1: online_brothers2_duo passed under --backend offscreen only). Brothers mode on by
    $TTYD_SET_brothers_mode or the row's (or a player's) settings; a Bros. Attack picked (TTYD_AUTO_BROS) or a
    [bros] line checked counts too (brosol1: three online Bros. rows ran headless, Mario jumped every turn)."""
    env0 = s.get("env") or {}
    sets0 = s.get("settings") or {}
    games = []
    if "online" in s:
        for i, pl in enumerate(s["online"].get("players", [])):
            env = dict(env0, **(pl.get("env") or {}))
            games.append((f"online player {pl.get('role', i)}", env, pl.get("backend", s.get("backend", "headless")),
                          list(s.get("log_must", [])) + list(pl.get("log_must", [])),
                          dict(sets0, **(pl.get("settings") or {}))))
    else:
        games.append(("the game", env0, s.get("backend", "offscreen"), list(s.get("log_must", [])), sets0))
    bad = []
    for who, env, backend, must, sets in games:
        on = env.get("TTYD_SET_brothers_mode", sets.get("brothers_mode", "0"))
        if backend != "headless" or str(on) in ("0", ""):
            continue
        wants = [m for m in must if BROTHERS_IN_BATTLE.search(m) or "[duo]" in m.replace("\\", "") or
                 "[bros]" in m.replace("\\", "")]
        auto = "TTYD_AUTO_DUO" if env.get("TTYD_AUTO_DUO") else "TTYD_AUTO_BROS" if env.get("TTYD_AUTO_BROS") else None
        if auto or wants:
            bad.append(f"{who}: Brothers mode headless, but it checks Luigi in a battle "
                       f"({auto or wants[0]}): headless battles have no "
                       "Luigi (brothers_aurora.c); give that game \"backend\": \"offscreen\"")
    return bad


MENU_AT_ROWS = 32  # statesync_pc.c's MENU_AT_ROWS


def menu_at_problems(s):
    """$TTYD_SYNC_MENU_AT runs its first MENU_AT_ROWS rows only (the rest logged as never run): a scenario
    listing more, checking only a later effect, would pass with a row never tried."""
    envs = [("", s.get("env") or {})]
    envs += [(f"online player {pl.get('role', i)}: ", pl.get("env") or {})
             for i, pl in enumerate((s.get("online") or {}).get("players", []))]
    bad = []
    for who, env in envs:
        v = env.get("TTYD_SYNC_MENU_AT") if isinstance(env, dict) else None
        rows = [r for r in str(v).split(",") if ":" in r] if v else []
        if len(rows) > MENU_AT_ROWS:
            bad.append(f"{who}TTYD_SYNC_MENU_AT has {len(rows)} rows: only the first {MENU_AT_ROWS} run")
    return bad


# --- fixed waits (0.6.0 test sweep): a bare count of frames before a press or a still stands in for an event (a
# menu open, Mario landed, a room heard, a flip applied), and a loaded machine's event came later than the count:
# the press landed on the wrong thing, the still caught the step before. `until COND [MAX]` (input_pc.c) waits for
# the event itself; a wait kept on purpose (a clip's dwell, a press timed into an animation) says so with a
# "# dwell" (or "# timed") comment on its line. ---
WAIT_LONG = 60
WAIT_LINE = re.compile(r"\s*(?:dev\s+)?wait\s+(\d+)\s*(?:#.*)?$")
WAIT_INTENT = re.compile(r"#\s*(dwell|timed|on purpose)", re.I)
WAIT_ACT = re.compile(r"\s*(shot|press|hold|stick|key|tap|hover|drag|back|wheel|rclick|ui_click|"
                      r"dev\s+(pad|key|touch|finger|click|text|hover|back|mash))\b")


def scenario_scripts(s):
    """(who, script) for a scenario's input script and each online player's"""
    out = [("", s.get("input"))]
    for i, pl in enumerate((s.get("online") or {}).get("players", []) or []):
        if isinstance(pl, dict) and pl.get("input") is not None:
            out.append((f"online player {pl.get('role', i)}: ", pl.get("input")))
    return [(w, sc) for w, sc in out if sc is not None]


def fixed_wait_problems(s):
    """bare fixed waits of more than WAIT_LONG frames (a run of them added up) right before a press or a shot, not
    marked as kept on purpose; a clip's wait after one of its marks (shot) is its dwell. [text]"""
    clip = bool(s.get("clip"))
    out = []
    for who, script in scenario_scripts(s):
        lines = script_lines(script)
        i = 0
        while i < len(lines):
            if not WAIT_LINE.match(lines[i]):
                i += 1
                continue
            j, total, intent = i, 0, False
            while j < len(lines) and (WAIT_LINE.match(lines[j]) or not lines[j].split("#")[0].strip()):
                if WAIT_LINE.match(lines[j]):
                    total += int(WAIT_LINE.match(lines[j]).group(1))
                    intent = intent or bool(WAIT_INTENT.search(lines[j]))
                j += 1
            nxt = lines[j].split("#")[0].strip() if j < len(lines) else ""
            prev = next((ln.split("#")[0].strip() for ln in reversed(lines[:i]) if ln.split("#")[0].strip()), "")
            if total > WAIT_LONG and not intent and WAIT_ACT.match(nxt) and not (clip and prev.startswith("shot")):
                out.append(f"{who}line {i + 1}: a fixed wait of {total} frames before '{nxt}' (after "
                           f"'{prev or 'the start'}'): until the event it stands in for, or '# dwell' if on purpose")
            i = j
    return out


def harness_fallback_lines(script):
    """the lines the harness prints for a script's own steps whatever the game did: a press by name that the press
    before already chose, an ifnot's way out (a step's own echo, "[input] frame F: STEP", shows the script got
    there: a fair check)"""
    out = []
    for ln in script_lines(script):
        t = ln.split("#")[0].strip()
        if not t:
            continue
        m = re.match(r"dev\s+(click|finger)\s+(\S+)", t)
        if m:
            out.append(f"[flows] {m.group(1)} {m.group(2)}: chosen by the press before (the page moved on)")
        m = re.match(r"dev\s+ifnot\s+(.*?)\s+then\s+(.*)", t)
        if m:
            out.append(f"[flows] {m.group(1)} doesn't hold: {m.group(2)}")
    return out


def fallback_log_problems(s):
    """log_must patterns a harness line (harness_fallback_lines) meets by itself: they pass whether the game did
    the thing or not (remakelook_field: its press "chosen by the press before" read as the page's answer). [text]"""
    checks = [("", s.get("log_must", []), s.get("input"))]
    for i, pl in enumerate((s.get("online") or {}).get("players", []) or []):
        if isinstance(pl, dict):
            checks.append((f"online player {pl.get('role', i)}: ", pl.get("log_must", []), pl.get("input")))
    out = []
    for who, musts, script in checks:
        lines = harness_fallback_lines(script)
        if not lines:
            continue
        text = "\n".join(lines)
        for rx in musts or []:
            try:
                r = re.compile(rx, re.M)
            except re.error:
                continue  # (said by lint_scenario)
            hit = next((ln for ln in lines if r.search(ln)), None) or (text[:100] if r.search(text) else None)
            if hit:
                out.append(f"{who}log_must /{rx}/ is met by the harness's own line '{hit[:100]}': check what the "
                           "game prints instead")
    return out


def allowed_fail_problems(s):
    """a "[flows] FAIL" (and the input script's own FAILs) always fails its row: allow_failures may not let one by"""
    out = []
    allowed = [("", s.get("allow_failures", []))]
    allowed += [(f"online player {pl.get('role', i)}: ", pl.get("allow_failures", []))
                for i, pl in enumerate((s.get("online") or {}).get("players", []) or []) if isinstance(pl, dict)]
    for who, names in allowed:
        for n in set(names or []) & {"flows", "input_stuck"}:
            out.append(f"{who}allow_failures lets '{n}' by: a [flows] FAIL or an input step's FAIL fails the row "
                       "(fix the step, or ifnot its way out)")
    return out


def online_timing_problems(o):
    """A shared start (battle, story) after fixed waits only, while another game's script is fixed waits only:
    both assume every game runs at the same rate. Under load one game's frames come slower and the other is
    gone (or not there yet) when it starts (t3: online_a_dm's guest left before the host's battle).
    The starter waits on the others first (wait_peer here/field), the idle ones on it (wait_peer battle)."""
    def steps(pl):
        inp = pl.get("input")
        return [str(x).split() for x in inp] if isinstance(inp, list) else None

    players = o.get("players", [])
    idle = [pl.get("role", str(i)) for i, pl in enumerate(players)
            if steps(pl) and all(st and st[0] == "wait" for st in steps(pl))]
    bad = []
    for i, pl in enumerate(players):
        for words in steps(pl) or []:
            if not words or words[0].startswith("wait_") or words[0].startswith("press_until"):
                break  # (waits on the others, or on its own game's state, before anything shared)
            if words[0] in ("battle", "story"):
                others = [r for r in idle if r != pl.get("role", str(i))]
                if others:
                    bad.append(f"online player {pl.get('role', i)}: '{' '.join(words)}' after fixed waits only, "
                               f"while {', '.join(others)} only wait fixed frames: wait_peer here/field first, "
                               "and the others wait_peer battle")
                break
    return bad


SOCKET_SEND = re.compile(r"(?<![\w.>])(?:::)?send\s*\(")



# build output under port/ (Android's app/build, .gradle and .cxx, a build-* folder): never scanned as source
BUILD_OUTPUT_DIRS = {"build", ".gradle", ".cxx", ".externalNativeBuild", "node_modules"}


def source_walk(top):
    """os.walk of REPO/top without the build output folders in it (BUILD_OUTPUT_DIRS, build-*)"""
    for d, dn, files in os.walk(os.path.join(REPO, top)):
        dn[:] = [x for x in dn if x not in BUILD_OUTPUT_DIRS and not x.startswith("build-")]
        yield d, dn, files


def source_files(top):
    """every file under REPO/top but the build output's (source_walk)"""
    for d, _, files in source_walk(top):
        for f in files:
            yield os.path.join(d, f)

def sigpipe_rows():
    """Every socket send in port/ passes SEND_FLAGS or MSG_NOSIGNAL (port/include/port/online_sock.h): on Linux
    and Android a send to a peer that reset its end raises SIGPIPE, whose default ends the game. A plain
    send(..., 0) is allowed only as the #else of an #ifdef MSG_NOSIGNAL (Apple: SO_NOSIGPIPE instead)."""
    bad = []
    for path in source_files("port"):
        if os.path.splitext(path)[1] not in (".c", ".cpp", ".h", ".inc", ".m", ".mm") or "relay" in path.split(os.sep):
            continue
        try:
            with open(path, encoding="utf-8", errors="replace") as f:
                lines = f.read().split("\n")
        except OSError:
            continue
        for i, line in enumerate(lines):
            code = line.split("//")[0]
            m = SOCKET_SEND.search(code)
            if m is None or code.strip().startswith(("*", "/*")):
                continue
            call = " ".join(lines[i:i + 3])
            # (the socket call's four arguments: a method of that name, a declaration, isn't one)
            depth, commas, j = 0, 0, call.find("(", call.find("send"))
            while 0 <= j < len(call):
                ch = call[j]
                depth += ch in "([{"
                depth -= ch in ")]}"
                commas += ch == "," and depth == 1
                if depth == 0:
                    break
                j += 1
            if commas != 3 or re.search(r"\b(?:const\s+)?(?:void|char|uint8_t|std::string)\b[\s\*&]*\w+\s*,", call[:j]):
                continue
            before = "\n".join(lines[max(0, i - 6):i])
            if "SEND_FLAGS" in call or "MSG_NOSIGNAL" in call or ("#else" in before and "MSG_NOSIGNAL" in before):
                continue
            bad.append(f"{os.path.relpath(path, REPO)}:{i + 1}: a send without SEND_FLAGS (SIGPIPE on Linux)")
    return [{"scenario": "source: socket sends", "version": "-", "ok": not bad, **({"why": bad} if bad else {})}]


THREAD_WAIT = re.compile(r"\bSDL_WaitThread\s*\(|\bpthread_join\s*\(|[.>]join\s*\(\s*\)|\bWaitForSingleObject\s*\(")
# the waits allowed, by file: none of them on a thread that does network I/O
THREAD_WAIT_OK = {
    "port/src/aurora/photo_gallery_aurora.c": "the photo loader reads files, and stops between them",
    "port/src/aurora/remake_movie_aurora.c": "a remake movie's decoder (CPU only, its file read before it starts, no "
                                             "sockets) joined after its stop flag: at most the frame it is decoding "
                                             "(tens of ms), once a movie, a frame or more after the movie stopped",
    "port/src/common/crash_pc.c": "the crash report's helper, waited for by the crashing thread",
    "port/settings/features/crowd_control.cpp": "the chat's thread joined from a detached helper, not the game",
    "port/settings/features/crowd_chat.cpp": "Pomf.tv's ping thread joined by the chat's own thread (never the "
                                             "game's): the pings share the socket, freed only after the join",
    "port/src/common/low_address_pc.c": "a launcher process waiting for the game process it started, no network",
    "port/src/aurora/quit_aurora.c": "a thread of its own waiting for Paper Cut.exe to end (a process handle, no "
                                     "network), to quit as the window's close does",
    "port/src/aurora/boot_fail_aurora.c": "waits for a stalled game process it just terminated (a process handle, not a thread; "
                                          "at most 5 s, no network, on the boot-failure window only)",
    "port/windows/papercut_start.c": "the Windows starter waiting for the game processes it started (its job object), no network",
    "port/settings/features/hd_textures.cpp": "HD texture workers (CPU only, no sockets) joined when a prepare "
                                              "ends: done, Cancel, the disc yielded or the game started; at most one "
                                              "texture's work, never per frame",
    "port/settings/features/texture_packs.cpp": "the pack folder watcher (file listings only, no sockets) joined by a "
                                                "static destructor when the game exits, after its stop flag and a "
                                                "wake: at most one folder scan, never during play",
    "port/settings/features/remake_icons.cpp": "the remake icons' one worker (CPU and its own files, no sockets) "
                                               "joined once it has finished, or on Cancel or the game's start "
                                               "after it stops at the next icon (a few milliseconds)",
    "port/settings/features/remake_ui.cpp":"the remake windows' one worker (CPU and its own files, no sockets) "
                                            "joined once it has finished, or on Cancel after it stops at the next "
                                            "row",
    "port/include/port/sdl_thread_shim.h": "the headless build's stand-in for SDL_WaitThread: no thread is ever made "
                                           "there (SDL_CreateThread gives NULL), so it waits for nothing",
    "port/settings/features/sample_prof.cpp": "the test profiler's sampler waiting on its own 1 ms timer (a timer "
                                              "handle, not a thread; $TTYD_SAMPLE_PROF only, no network)",
    "port/settings/features/warmup.cpp": "a game link's worker (the player's own files, no sockets) joined only "
                                         "after it has said it is done, so the join returns at once",
    "port/src/common/audio_mix_pc.c": "the resample's helper threads (CPU only, no sockets) joined when their "
                                      "share of one sound's resample is done (the caller does a share alongside)",
}


def thread_wait_rows():
    """No thread that talks to the network is waited for: a connection's thread can be stuck for tens of
    seconds or minutes in a name's lookup, a connect or a send (the OS's timeouts), and a wait for it on the
    game's thread freezes the game (Leave froze while the relay's thread was still connecting). Such threads
    are detached, with state they share by reference (online_ws_pc.c's Link, ap_client's Link,
    port/include/port/detach.h); a wait anywhere else in port/ needs its reason in THREAD_WAIT_OK."""
    bad = []
    for path in source_files("port"):
        if os.path.splitext(path)[1] not in (".c", ".cpp", ".h", ".inc", ".m", ".mm"):
            continue
        rel = os.path.relpath(path, REPO).replace(os.sep, "/")
        if rel.startswith("port/patches/") or rel in THREAD_WAIT_OK:
            continue
        try:
            with open(path, encoding="utf-8", errors="replace") as f:
                lines = f.read().split("\n")
        except OSError:
            continue
        for i, line in enumerate(lines):
            code = line.split("//")[0]
            if code.strip().startswith(("*", "/*")) or not THREAD_WAIT.search(code):
                continue
            bad.append(f"{rel}:{i + 1}: a thread waited for (detach it, or say why in THREAD_WAIT_OK)")
    for rel in THREAD_WAIT_OK:
        if not os.path.exists(os.path.join(REPO, rel)):
            bad.append(f"THREAD_WAIT_OK names {rel}, which isn't there")
    return [{"scenario": "source: thread waits", "version": "-", "ok": not bad, **({"why": bad} if bad else {})}]


# WGSL's reserved words and keywords (the spec's list): an identifier spelled as one makes the module invalid, and
# Aurora runs Dawn with skip_validation, so the bad module isn't refused: building a pipeline from it threw inside
# Dawn and the game aborted (the sun shadow's "let ref", every outdoor remake room at frame 620)
WGSL_RESERVED = set("""NULL Self abstract active alignas alignof as asm asm_fragment async attribute auto await become
cast catch class co_await co_return co_yield coherent column_major common compile compile_fragment concept const_cast
consteval constexpr constinit crate debugger decltype delete demote demote_to_helper do dynamic_cast enum explicit
export extends extern external fallthrough filter final finally friend from fxgroup get goto groupshared highp impl
implements import inline instanceof interface layout lowp macro macro_rules match mediump meta mod module move mut
mutable namespace new nil noexcept noinline nointerpolation non_coherent noncoherent noperspective null nullptr of
operator package packoffset partition pass patch pixelfragment precise precision premerge priv protected pub public
readonly ref regardless register reinterpret_cast require resource restrict self set shared sizeof smooth snorm static
static_assert static_cast std subroutine super target template this thread_local throw trait try type typedef typeid
typename typeof union unless unorm unsafe unsized use using varying virtual volatile wgsl where with writeonly yield
alias break case const const_assert continue continuing default diagnostic discard else enable false fn for if let
loop override requires return struct switch true var while""".split())
WGSL_DECL = re.compile(r"\b(?:let|var(?:<[^>]*>)?|const|override|fn|struct|alias)\s+([A-Za-z_]\w*)"
                       r"|[(,]\s*([A-Za-z_]\w*)\s*:\s*[A-Za-z]|^\s*([A-Za-z_]\w*)\s*:\s*[A-Za-z]", re.M)


def wgsl_rows():
    """Every WGSL source we ship (raw strings in port/ and in Aurora's custom draws, .wgsl files) names nothing
    with a WGSL reserved word: with Dawn's skip_validation such a module throws when a pipeline is built."""
    bad = []
    for top in ("port", "extern/aurora/lib", "extern/aurora/include"):
        for path in source_files(top):
            ext = os.path.splitext(path)[1]
            if ext not in (".c", ".cpp", ".h", ".hpp", ".inc", ".wgsl"):
                continue
            rel = os.path.relpath(path, REPO).replace(os.sep, "/")
            if rel.startswith("port/patches/"):
                continue
            try:
                with open(path, encoding="utf-8", errors="replace") as f:
                    text = f.read()
            except OSError:
                continue
            bodies = [(0, text)] if ext == ".wgsl" else \
                [(m.start(2), m.group(2)) for m in re.finditer(r'R"(\w*)\((.*?)\)\1"', text, re.S)]
            for at, body in bodies:
                if "fn " not in body or "@" not in body:
                    continue
                for d in WGSL_DECL.finditer(body):
                    name = d.group(1) or d.group(2) or d.group(3)
                    if name in WGSL_RESERVED:
                        line = text[:at + d.start()].count("\n") + 1
                        bad.append(f"{rel}:{line}: WGSL names something '{name}', a reserved word (rename it)")
    return [{"scenario": "source: WGSL reserved words", "version": "-", "ok": not bad, **({"why": bad} if bad else {})}]


# calls allowed in one file only, and why
ONE_PLACE_CALLS = {
    "psa_crypto_init": ("port/src/common/online_seal_pc.c",
                        "PSA set up once under a lock (portOnlinePsaInit): this Mbed TLS has no "
                        "MBEDTLS_THREADING_C, and the relay's thread and the game's both use it"),
    "WinHttpWebSocketClose": ("port/archipelago/websocket.cpp",
                              "waits on the server's close: only the socket's last user, never a stop "
                              "on the game's thread (interrupt() there)"),
}


def one_place_rows():
    """Calls that are safe in one place only (ONE_PLACE_CALLS): a second psa_crypto_init could race the
    relay thread's in this unthreaded Mbed TLS, and a WebSocket close on the game's thread froze it."""
    bad = []
    calls = re.compile(r"\b(" + "|".join(ONE_PLACE_CALLS) + r")\s*\(")
    for path in source_files("port"):
        if os.path.splitext(path)[1] not in (".c", ".cpp", ".h", ".inc", ".m", ".mm"):
            continue
        rel = os.path.relpath(path, REPO).replace(os.sep, "/")
        if rel.startswith("port/patches/"):
            continue
        try:
            with open(path, encoding="utf-8", errors="replace") as f:
                lines = f.read().split("\n")
        except OSError:
            continue
        for i, line in enumerate(lines):
            code = line.split("//")[0]
            m = calls.search(code)
            if m is None or code.strip().startswith(("*", "/*")) or ONE_PLACE_CALLS[m.group(1)][0] == rel:
                continue
            bad.append(f"{rel}:{i + 1}: {m.group(1)} outside {ONE_PLACE_CALLS[m.group(1)][0]} "
                       f"({ONE_PLACE_CALLS[m.group(1)][1]})")
    return [{"scenario": "source: one-place calls", "version": "-", "ok": not bad, **({"why": bad} if bad else {})}]


STATIC_DECL = re.compile(r"^(\s*)static\s+(?:(?:const|volatile|unsigned|signed|struct|enum)\s+)*[A-Za-z_][\w:<>]*"
                         r"[\s*]+(?:const\s+)?\*?\s*([A-Za-z_]\w*)\s*[\[=;,]")


def static_shadow_problems():
    """the port's C sources: a static in a function with the name of a file-level static hides it, and the
    file's one is never written (quick resume's sidecar said "map=" for every save that way): [text]"""
    bad = []
    for top in ("port/src", "port/mods", "port/settings"):
        for d, _, files in source_walk(top):
            for f in files:
                if not f.endswith((".c", ".cpp")):
                    continue
                p = os.path.join(d, f)
                try:
                    with open(p, encoding="utf-8", errors="replace") as fh:
                        lines = fh.read().splitlines()
                except OSError:
                    continue
                file_level, inner = {}, []
                for i, line in enumerate(lines, 1):
                    m = STATIC_DECL.match(line)
                    if m:
                        if m.group(1):
                            inner.append((m.group(2), i))
                        else:
                            file_level.setdefault(m.group(2), i)
                for n, i in inner:
                    if n in file_level:
                        bad.append(f"{os.path.relpath(p, REPO)}:{i}: static {n} hides the file's at :{file_level[n]}")
    return bad


EXTRA_PARTY_TEST = re.compile(r"marioGetExtraPartyId\s*\(\s*\)\s*(?:>=|<=|==|!=|<|>)")
PICKER_FILE = re.compile(r"portShowOpenFileDialog\s*\(|SDL_EVENT_DROP_FILE")
PATH_INFO_SIZE = re.compile(r"SDL_GetPathInfo\s*\(\s*[^,]+,\s*&\s*(\w+)\s*\)")


def picked_size_problems():
    """the port's sources that take files from the system's picker or a drop: a picked file's size comes from
    portfile::pickedInfo / readPicked (port/settings/file_util.h), never SDL_GetPathInfo's, which can't see the
    content:// URIs Android's picker gives (every Saves > Import was refused there). A size read from
    SDL_GetPathInfo in such a file needs "not a picked path" on its line or the one above: [text]"""
    bad = []
    for top in ("port/src", "port/mods", "port/settings"):
        for d, _, files in source_walk(top):
            for f in files:
                if not f.endswith((".c", ".cpp", ".inc")) or f == "file_links.cpp":
                    continue
                p = os.path.join(d, f)
                try:
                    with open(p, encoding="utf-8", errors="replace") as fh:
                        lines = fh.read().splitlines()
                except OSError:
                    continue
                if not any(PICKER_FILE.search(line) for line in lines):
                    continue
                for i, line in enumerate(lines):
                    m = PATH_INFO_SIZE.search(line)
                    if not m or "not a picked path" in line or (i > 0 and "not a picked path" in lines[i - 1]):
                        continue
                    size = re.compile(r"\b" + re.escape(m.group(1)) + r"\.size\b")
                    if any(size.search(near) for near in lines[i:i + 4]):
                        bad.append(f"{os.path.relpath(p, REPO)}:{i + 1}: a size from SDL_GetPathInfo in a file that "
                                   "takes picked or dropped files: portfile::pickedInfo/readPicked (Android's "
                                   "content:// URIs)")
    return bad


NOTES_CPP = os.path.join(REPO, "port", "settings", "features", "notes.cpp")
NOTES_LISTS = os.path.join(REPO, "tools", "port", "notes_lists.txt")


def notes_list(source, name):
    """notes.cpp's kPhrases or kWords, as written: its string literals in order, comments left out"""
    m = re.search(r"\b" + name + r"\[\]\s*=\s*\{(.*?)\n\};", source, re.S)
    if not m:
        return None
    body = "\n".join(line.split("//")[0] for line in m.group(1).splitlines())
    return re.findall(r'"((?:[^"\\]|\\.)*)"', body)


def notes_list_problems():
    """paper notes' phrases and words (port/settings/features/notes.cpp): the relay keeps a note as their two
    numbers, and older games skip numbers they don't know, so the lists only ever grow at the end. They must
    start with tools/port/notes_lists.txt ("phrase N <text>" / "word N <text>" lines, the lists as released;
    add new entries there too once they ship): none reordered, renamed or removed: [text]"""
    try:
        source = open(NOTES_CPP, encoding="utf-8").read()
        snapshot = open(NOTES_LISTS, encoding="utf-8").read().splitlines()
    except OSError as e:
        return [f"paper notes' lists: {e}"]
    bad = []
    lists = {"phrase": notes_list(source, "kPhrases"), "word": notes_list(source, "kWords")}
    for kind, got in lists.items():
        if got is None:
            bad.append(f"notes.cpp: no {'kPhrases' if kind == 'phrase' else 'kWords'} list found")
            continue
        want = []
        for line in snapshot:
            if line.startswith(kind + " "):
                _, n, text = line.split(" ", 2)
                if int(n) != len(want):
                    bad.append(f"notes_lists.txt: {kind} {n} out of order (expected {len(want)})")
                want.append(text)
        if len(got) < len(want):
            bad.append(f"notes.cpp: {len(got)} {kind}s, notes_lists.txt has {len(want)}: one was removed")
        for i, (w, g) in enumerate(zip(want, got)):
            if w != g:
                bad.append(f"notes.cpp: {kind} {i} is {g!r}, was {w!r}: only ever add at the end")
    return bad


RAW_OPEN_DIALOG = re.compile(r"\bSDL_ShowOpenFileDialog\s*\(")


def raw_open_dialog_problems():
    """the port's sources: a file picker is portShowOpenFileDialog (port/include/port/offscreen.h), never
    SDL_ShowOpenFileDialog: SDL has no dialog on iOS (it answers "unsupported" at once), and the wrapper shows
    the system's document picker there instead; "Link Paper Mario 64" did nothing on an iPhone: [text]"""
    bad = []
    for d, _, files in source_walk("port"):
        for f in files:
            if not f.endswith((".c", ".cpp", ".inc", ".h", ".m", ".mm")) or f == "offscreen.h":
                continue
            p = os.path.join(d, f)
            try:
                with open(p, encoding="utf-8", errors="replace") as fh:
                    lines = fh.read().splitlines()
            except OSError:
                continue
            for i, line in enumerate(lines, 1):
                if RAW_OPEN_DIALOG.search(line.split("//")[0]):
                    bad.append(f"{os.path.relpath(p, REPO)}:{i}: SDL_ShowOpenFileDialog (nothing on iOS): "
                               "portShowOpenFileDialog")
    return bad


RAW_SAVE_FOLDER_DIALOG = re.compile(r"\b(SDL_ShowSaveFileDialog|SDL_ShowOpenFolderDialog|SDL_ShowFileDialogWithProperties)"
                                    r"\s*\(")
PORT_SAVE_DIALOG = re.compile(r"\bportShowSaveFileDialog\s*\(")


def raw_save_folder_dialog_problems():
    """the port's sources: a "save as" is portfile::exportFile (port/settings/file_export.h: written first, then
    where it goes asked; iOS's export picker needs the file before it asks) and a folder picker is
    portShowOpenFolderDialog (port/include/port/offscreen.h: iOS's document picker, the folder under
    security-scoped access until portReleasePickedFolder), never SDL's own dialogs: SDL has none on iOS (it
    answers "unsupported" at once), so Saves > Export, presets and "Add a folder..." did nothing on an iPhone;
    portShowSaveFileDialog itself only in file_export.h: [text]"""
    bad = []
    for d, _, files in source_walk("port"):
        for f in files:
            if not f.endswith((".c", ".cpp", ".inc", ".h", ".m", ".mm")) or f == "offscreen.h":
                continue
            p = os.path.join(d, f)
            try:
                with open(p, encoding="utf-8", errors="replace") as fh:
                    lines = fh.read().splitlines()
            except OSError:
                continue
            for i, line in enumerate(lines, 1):
                code = line.split("//")[0]
                m = RAW_SAVE_FOLDER_DIALOG.search(code)
                if m:
                    bad.append(f"{os.path.relpath(p, REPO)}:{i}: {m.group(1)} (nothing on iOS): "
                               + ("portShowOpenFolderDialog" if "Folder" in m.group(1) else "portfile::exportFile"))
                elif PORT_SAVE_DIALOG.search(code) and f != "file_export.h":
                    bad.append(f"{os.path.relpath(p, REPO)}:{i}: portShowSaveFileDialog asks for a path before the "
                               "file is written (an error on iOS): portfile::exportFile")
    return bad


def follower_test_problems():
    """the port's sources: whether a story follower walks with Mario is portCoopStoryFollowerId() (port/players.h),
    never marioGetExtraPartyId() compared: co-op's player 3 companion is out in that same party slot, and every
    mode was refused as "someone following Mario" with three players on the couch: [text]"""
    bad = []
    for top in ("port/src", "port/mods", "port/settings"):
        for d, _, files in source_walk(top):
            for f in files:
                if not f.endswith((".c", ".cpp", ".inc")) or f == "second_player_pc.c":
                    continue
                p = os.path.join(d, f)
                try:
                    with open(p, encoding="utf-8", errors="replace") as fh:
                        lines = fh.read().splitlines()
                except OSError:
                    continue
                for i, line in enumerate(lines, 1):
                    if EXTRA_PARTY_TEST.search(line.split("//")[0]):
                        bad.append(f"{os.path.relpath(p, REPO)}:{i}: a follower test on marioGetExtraPartyId() "
                                   "(player 3's companion is there too): portCoopStoryFollowerId()")
    return bad


INPUT_PC = os.path.join(REPO, "port", "src", "common", "input_pc.c")
SCRIPT_CMD = re.compile(r'strcmp\(cmd, "([a-z_]+)"\)')
SCRIPT_CODE = re.compile(r"\bs->frames = (?:[^;]*\? )?(-\d+)(?: : (-\d+))?;")
# one code on purpose, told apart by the step's own fields: -13 sfx / maxbp / companion (its name); -5/-6 wait_seq /
# wait_map and press_until_seq / _map (the keys pressed meanwhile); -16 talk and talk_all / tattle_all (the name);
# -23 walk_to and fight (fight is walk_to npc into the nearest enemy: stickX 3, the same walker)
# -27 wait_hit and wait_npc (the name: "npc:"); -47 wait_lswf and press_until_lswf (the keys pressed meanwhile)
SCRIPT_CODE_SHARED = {"-13", "-5", "-6", "-16", "-23", "-27", "-47"}


def script_code_problems():
    """port/src/common/input_pc.c: each input-script command parses to a code of its own (s->frames = -N): two
    branches merged with the same new code made one command run as the other (int6: vfx's wait_vfx, rebind's
    wait_bindings and flows' dev all took -30, mpsuite's pad and flows' dev -32): [text]"""
    try:
        with open(INPUT_PC, encoding="utf-8", errors="replace") as fh:
            lines = fh.read().splitlines()
    except OSError as e:
        return [f"input_pc.c: {e}"]
    owner, bad, cmd = {}, [], None
    for i, line in enumerate(lines, 1):
        code = line.split("//")[0]
        m = SCRIPT_CMD.search(code)
        if m:
            cmd = m.group(1)
        m = SCRIPT_CODE.search(code)
        if not m or cmd is None:
            continue
        for c in (g for g in m.groups() if g):
            if c in SCRIPT_CODE_SHARED:
                continue
            if c in owner and owner[c][0] != cmd:
                bad.append(f"input_pc.c:{i}: {cmd} takes script code {c}, which {owner[c][0]} has "
                           f"(line {owner[c][1]}): give it a code no command uses")
            owner.setdefault(c, (cmd, i))
    return bad


def lint(names=(), rows_only=False):
    """every scenario (or those named) as written, then (all of them, not rows_only) the source checks. rows_only
    (lint --rows-only): the scenarios alone, no source or runner check, so its exit says only whether the rows
    pass (the fast lane's gate: a source check failing on the integration branch is not a tests-only hash's)"""
    every = all_scenarios()
    by_name = {s["name"]: s for s in every}
    source = not names and not rows_only
    rows = broken_rows() + (sigpipe_rows() + thread_wait_rows() + wgsl_rows() + one_place_rows() if source else [])
    for s in (pick(names) if names else every):
        bad = lint_scenario(s, by_name)
        warn = transition_warnings(s)
        waits = [] if s.get("strict_waits") else fixed_wait_problems(s)
        rows.append({"scenario": s["name"], "version": "-", "ok": not bad, **({"why": bad} if bad else {}),
                     **({"warn": warn} if warn else {}), **({"waits": waits} if waits else {})})
    if source:
        bad = static_shadow_problems()
        rows.append({"scenario": "(source: hidden statics)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # a macro a side library's sources test that only another target defines (CMake's PRIVATE)
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import target_defines
        bad = target_defines.problems()
        rows.append({"scenario": "(source: build defines per target)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # the online messages' layout under one PORT_SYNC_PROTOCOL (builds of one protocol play together)
        import sync_protocol
        bad = sync_protocol.problems()
        rows.append({"scenario": "(source: online protocol)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # every online refusal and relay note in every language (0.6.0)
        import online_notes
        bad = online_notes.problems()
        rows.append({"scenario": "(source: online notes translated)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # the game's font: no letter it lacks in the port's text drawn with it
        import font_chars
        bad = font_chars.problems()
        rows.append({"scenario": "(source: game-font characters)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # Paper Cut's text in the message windows: no page past the window's three lines or its edge, every language
        import msg_pages
        bad = msg_pages.problems()
        rows.append({"scenario": "(source: message pages fit the window)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # Paper Cut's help texts in the help boxes (the Start menu's, the lists', the battle menu's): inside, every language
        import help_box_lint
        bad = help_box_lint.problems()
        rows.append({"scenario": "(source: help texts fit their boxes)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # the settings paths the texts name ("Games and mods > Your games"): each tab, page and row exists, every language
        import help_path_lint
        bad = help_path_lint.problems()
        rows.append({"scenario": "(source: settings paths in texts exist)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # the modes' hosts in the world: each host's question, with the choice under it, in three lines, every language
        import host_questions
        bad = host_questions.problems()
        rows.append({"scenario": "(source: host questions fit the bubble)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # the message tags the C code asks for: answered on both backends, in every release's languages
        import msg_tags
        bad = msg_tags.problems()
        rows.append({"scenario": "(source: message tags per build and language)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # Recomp Achievements' list (packaging/recomp_achievements.json): every achievement of the game's own table,
        # the same ids, events, titles and points
        import gen_recomp_achievements
        lst, bad = gen_recomp_achievements.build()
        path = gen_recomp_achievements.OUT
        if not os.path.isfile(path) or open(path, encoding="utf-8").read().replace("\r\n", "\n") != \
                gen_recomp_achievements.text(lst):
            bad.append(f"packaging/recomp_achievements.json differs from achievements_pc.c's {len(lst['achievements'])} "
                       "achievements: run tools/port/gen_recomp_achievements.py")
        rows.append({"scenario": "(source: Recomp Achievements list matches the game's)", "version": "-",
                     "ok": not bad, **({"why": bad} if bad else {})})
        bad = manifest_merge_problems()
        rows.append({"scenario": "(runner: jobs.json across parts)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        bad = follower_test_problems()
        rows.append({"scenario": "(source: follower tests)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        bad = notes_list_problems()
        rows.append({"scenario": "(source: paper notes' lists append-only)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # every action a controller (or touch) player can do: a default binding or a menu way, no clashes
        import pad_parity
        bad = pad_parity.problems()
        rows.append({"scenario": "(source: controller parity of the actions)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        bad = picked_size_problems()
        rows.append({"scenario": "(source: picked files' sizes)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        bad = raw_open_dialog_problems()
        rows.append({"scenario": "(source: file pickers on iOS)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        bad = raw_save_folder_dialog_problems()
        rows.append({"scenario": "(source: save and folder pickers on iOS)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        bad = script_code_problems()
        rows.append({"scenario": "(source: input script codes)", "version": "-", "ok": not bad,
                     **({"why": bad} if bad else {})})
        # the full run's expected entries: each recorded from the script and start save there now
        import full_run
        stale, unhashed = full_run.stale_entries("us")
        bad = [f"{s} {n}: {w}" for s, n, w in stale]
        rows.append({"scenario": "(full run: expected entries match their script and start save)", "version": "us",
                     "ok": not bad, **({"why": bad} if bad else {}),
                     **({"warn": [f"{len(unhashed)} entries recorded before the inputs hash (not judged until "
                                  f"re-recorded)"]} if unhashed else {})})
        # the recorded chain one play: no checkpoint from another line of play (a generated start's bundles)
        breaks, gens = full_run.chain_breaks("us")
        warn = [f"{n}: {w}" for n, w in breaks] + [f"{n}: a generated start mid-chain" for n in gens]
        rows.append({"scenario": "(full run: the recorded chain is one play)", "version": "us", "ok": True,
                     **({"warn": warn} if warn else {})})
    return rows


def pick(names):
    every = all_scenarios()
    if not names:
        return every
    chosen = []
    for n in names:
        if os.path.isfile(n):
            try:
                chosen.append(load_scenario(n))
            except (ValueError, OSError) as e:  # (a FAIL row of the run: broken_rows)
                BROKEN[os.path.abspath(n)] = str(e)
            continue
        hit = [s for s in every if s["name"] == n or n in s.get("groups", []) or n == "all"]
        if not hit:
            sys.exit(f"no scenario or group {n!r} (testpass.py list)")
        chosen += [s for s in hit if s not in chosen]
    return chosen


# --- the window guard (Windows): no window of the game may ever be visible ---

VISIBLE_PID_IMAGE = {}  # pid -> its image (normcased), for visible_windows
VISIBLE_EVERY = 1.0     # seconds between the visible-window guard's looks (an EnumWindows pass costs CPU)


def visible_windows(exe):
    """Visible top-level windows of processes running this executable: [(pid, title, rect)]."""
    if os.name != "nt":
        return []
    import ctypes
    from ctypes import wintypes
    user32, kernel32 = ctypes.windll.user32, ctypes.windll.kernel32
    want = os.path.normcase(os.path.abspath(exe))
    found = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(hwnd, _):
        if not user32.IsWindowVisible(hwnd):
            return True
        pid = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(pid))
        image = VISIBLE_PID_IMAGE.get(pid.value)
        if image is None:  # (each process's image looked up once: the guard runs for every game, all run long)
            h = kernel32.OpenProcess(0x1000, False, pid.value)  # PROCESS_QUERY_LIMITED_INFORMATION
            if not h:
                return True
            buf = ctypes.create_unicode_buffer(1024)
            size = wintypes.DWORD(1024)
            ok = kernel32.QueryFullProcessImageNameW(h, 0, buf, ctypes.byref(size))
            kernel32.CloseHandle(h)
            image = os.path.normcase(buf.value) if ok else ""
            if len(VISIBLE_PID_IMAGE) > 4096:
                VISIBLE_PID_IMAGE.clear()
            VISIBLE_PID_IMAGE[pid.value] = image
        if image == want:
            title = ctypes.create_unicode_buffer(256)
            user32.GetWindowTextW(hwnd, title, 256)
            r = wintypes.RECT()
            user32.GetWindowRect(hwnd, ctypes.byref(r))
            found.append((pid.value, title.value, (r.left, r.top, r.right, r.bottom)))
        return True

    user32.EnumWindows(each, 0)
    return found


def kill_pid(pid):
    """the process and what it started (the timeout wrapper's game, the slot script's)"""
    if os.name == "nt":
        subprocess.run(["taskkill", "/F", "/T", "/PID", str(pid)], capture_output=True)
        return
    import signal
    try:  # (games are started in a session of their own: its group is the game and its children; never ours)
        group = os.getpgid(pid)
        if group == os.getpgrp():
            raise OSError("in testpass's own process group")
        os.killpg(group, signal.SIGKILL)
    except OSError:
        try:
            os.kill(pid, signal.SIGKILL)
        except OSError:
            pass


# --- running ---

# a scenario's "build": a build of its own beside the plain one, configured with options a player's build
# hasn't got (build-pc-<version>-aurora-<build>; BUILDS says how to make it)
BUILDS = {"touch": "-DTTYD_TOUCH_OVERLAY=ON (the on-screen touch controls)"}


def build_hash_of(exe, tree):
    """the commit a run's program was built from: a staged build's own (build-pc-<v>-<be>-bs_<h>, -bsn_<h>, -s_<h>,
    -touch-bs_<h>, -c2s_<h>), else $STAGED_HASH (the grad runs' own), else the tree's HEAD now, marked "~" (a plain
    build dir is the builder's: near, not exact)"""
    m = re.search(r"-(?:[a-z0-9]*s|bsn)_([0-9a-f]{7,40})$", os.path.basename(os.path.dirname(os.path.abspath(exe))))
    if m:
        return m.group(1)
    if re.fullmatch(r"[0-9a-f]{7,40}", os.environ.get("STAGED_HASH", "")):
        return os.environ["STAGED_HASH"]
    try:
        head = subprocess.run(["git", "-C", tree, "rev-parse", "--short=9", "HEAD"], capture_output=True,
                              text=True, timeout=30).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        head = ""
    return "~" + head if head else ""


def exe_of(tree, version, backend, build=None, ref=False):
    # (ref: a named reference checkout's own builds, REF_TREES: the suffixes name the tested tree's staged builds,
    # never the reference's, which has its plain build dirs)
    d = os.path.join(tree, f"build-pc-{version}-{'headless' if backend == 'headless' else 'aurora'}"
                     + (f"-{build}" if build else "")
                     + (os.environ.get("TESTPASS_HEADLESS_SUFFIX", "") if backend == "headless" and not build and not ref else "")
                     # (a second Aurora build beside the one a long run still uses: build-pc-us-aurora-b, -touch-b)
                     + (os.environ.get("TESTPASS_AURORA_SUFFIX", "") if backend != "headless" and not ref else ""))
    exe =os.path.join(d, f"ttyd-{version}" + (".exe" if os.name == "nt" else ""))
    if backend == "headless" and not build and "TESTPASS_HEADLESS_SUFFIX" not in os.environ:
        # (a headless game in a run on a staged Aurora build, -bs_<h>/-bsn_<h> (a build queue sets only
        # that suffix): the same commit's staged headless twin, build-pc-<v>-headless-s_<h>, when it is there. The
        # plain build dir is the builder's own: mid-build it has no program, and r62_d's streamer/spectate rows'
        # headless guests all failed "no build for us (headless)")
        m = re.match(r"^-bsn?_([0-9a-f]+)$", os.environ.get("TESTPASS_AURORA_SUFFIX", ""))
        twin = m and os.path.join(tree, f"build-pc-{version}-headless-s_{m.group(1)}",
                                  f"ttyd-{version}" + (".exe" if os.name == "nt" else ""))
        if twin and os.path.exists(twin):
            return twin
    return exe if os.path.exists(exe) else None


def disc_of(tree, version, iso_dir):
    for d in ([iso_dir] if iso_dir else []) + [os.path.join(tree, "orig", VERSIONS[version])]:
        isos = sorted(glob.glob(os.path.join(d, "*.iso")))
        if isos:
            return isos[0]
    return None


def bash():
    if os.name != "nt":
        return "bash"
    for p in (r"C:\Program Files\Git\usr\bin\bash.exe", r"C:\Program Files\Git\bin\bash.exe"):
        if os.path.exists(p):
            return p
    return "bash"


# each Pixl's partner's place (party.h ids), in the game's Pixl order (spm_pixl_party_pc.c kPixls): Tippi 1 ..
# Tiptron 13
PIXL_HOSTS = [1, 2, 3, 6, 3, 4, 5, 6, 7, 2, 4, 5, 1]
GSW_WORN_FIRST = 2012  # (members_pc.c: 2011 + place; 0 the partner itself, 8 + n Pixl n)
GSW_MEMBERS_LAYOUT = 2020


def pixl_worn_gsw(settings, env, loads_save):
    """A row's spm_pixl_on_<h> = k > 0 (the place's k-th Pixl) as that place's worn byte in the new file's save:
    $TTYD_GSW 2011+h = 8 + the Pixl's number, and the members layout 3 so the migration (which wears every place as
    itself) leaves it. The setting alone no longer puts a Pixl in a place (it was carried onto the file by the
    members layout 2, which the layout 3 undid). The row's own $TTYD_GSW values win; a row that loads an old save
    is left as it is (the migration's to handle). Returns the new $TTYD_GSW, or None for no change."""
    if loads_save:
        return None
    worn = {}
    for h in range(1, 8):
        try:
            k = int(str((settings or {}).get(f"spm_pixl_on_{h}", 0)))
        except ValueError:
            continue
        mine = [n for n, host in enumerate(PIXL_HOSTS, 1) if host == h]
        if k > 0 and mine:
            worn[GSW_WORN_FIRST + h - 1] = 8 + mine[min(k, len(mine)) - 1]
    if not worn:
        return None
    own = {}
    for part in str(env.get("TTYD_GSW") or "").split(","):
        w, colon, v = part.partition(":")
        if colon and w.strip().isdigit():
            own[int(w)] = v.strip()
    words = {GSW_MEMBERS_LAYOUT: 3, **worn, **own}
    return ",".join(f"{w}:{v}" for w, v in words.items())


def loads_old_save(env, *rows):
    """a row (or an online player) that starts from a save: $TTYD_LOAD_*, copied user files or another run's folder"""
    return any(k.startswith("TTYD_LOAD") for k in env) or \
        any(r.get("user_files") or r.get("user_from") for r in rows)


def apply_settings_over(user, wanted):
    # a scenario's own "settings" win over a settings.txt that user_files copied in (old data, a kept folder):
    # the copy keeps every other line, these keys take the scenario's values
    if not wanted:
        return
    path = os.path.join(user, "settings.txt")
    lines = open(path, encoding="utf-8", errors="replace").read().splitlines() if os.path.exists(path) else []
    keys = {str(k) for k in wanted}
    kept = [ln for ln in lines if ln.split("=", 1)[0].strip() not in keys]
    with open(path, "w", newline="\n", encoding="utf-8") as f:
        f.writelines(f"{ln}\n" for ln in kept)
        f.writelines(f"{k}={v}\n" for k, v in wanted.items() if v is not None)  # (null: no line, the default)


def allowed_failures(s, pl=None):
    """the FAILURES a row lets by: its allow_failures, and "pause_row" when its log_must asks for the row NOT to be
    found (a Lab's OFF rows: $TTYD_PAUSE_ROW names the row the Lab hides; its absence is the row's check, r64_adfix19)"""
    allowed = set(s.get("allow_failures", []) + (pl or {}).get("allow_failures", []))
    if any("': not found" in rx for rx in s.get("log_must", []) + (pl or {}).get("log_must", [])):
        allowed.add("pause_row")
    return allowed


def missing_captures(s, env, shots, backend):
    """captures asked for and not made: expect_shots, and on Aurora every frame in "shots" (shot_<frame>.png, or
    shot_<frame>_<k>.png with $TTYD_SHOT_INBETWEEN) and every "shot NAME" of the input script (<map>__NAME.png on
    a TTYD_MAP run); the headless build captures nothing. [why]"""
    def made(name):
        return any(f == name + ".png" or f.endswith("__" + name + ".png") for f in shots)
    why = [f"no capture {name}.png" for name in dict.fromkeys(s.get("expect_shots") or []) if not made(name)]
    if backend == "headless":
        return why
    if s.get("shots_unchecked"):
        return why
    k = str(env.get("TTYD_SHOT_INBETWEEN", "0")).strip()
    asked = [f"shot_{f}" + (f"_{k}" if k not in ("", "0") else "") for f in (s.get("shots") or [])]
    # (the launcher's TTYD_LAUNCHER_SHOT=<frame>:<name> aren't: some name a frame never reached on purpose, a
    # launcher kept up for a script; expect_shots names those that must be made)
    asked = list(dict.fromkeys(asked + script_shots(s.get("input"))))
    missing = [name for name in asked if not made(name)]
    if s.get("shots_partial"):
        # (captures a frame or two apart, a GIF's, or a sweep of frames past where the run ends: one asked for
        # while another is in flight is dropped, so only some are made; none at all is still a failure)
        if asked and len(missing) == len(asked):
            why.append(f"none of the {len(asked)} captures asked for was made")
        return why
    return why + [f"no capture {name}.png" for name in missing]


STILL_BLACK = 2.0  # a still whose mean brightness (of 255) is below this is black: nothing drawn yet, or a fade


def black_stills(s, out, shots):
    """the stills a reviewer looks at (clip_start, clip_end and every expect_shots name) that came out black: a
    "shot clip_start" taken before the first drawn frame or in a fade (r_b1119: the curtain call's, world_*'s).
    "black_ok": [NAME, ...] names the ones meant to be black. [why]"""
    # (and the frame-number captures, "shots": [N, ...] -> shot_N.png / shot_N_k.png: remaster_off_unchanged's 600
    #  still was all black and nothing said so; a fade or curtain meant to be black is named in black_ok as "shot_N")
    frames = [f"shot_{n}" for n in (s.get("shots") or []) if isinstance(n, int)]
    names = list(dict.fromkeys(["clip_start", "clip_end"] + list(s.get("expect_shots") or []) + frames))
    ok = set(s.get("black_ok") or [])
    why = []
    for name in names:
        if name in ok:
            continue
        for f in shots:
            if not (f == name + ".png" or f.endswith("__" + name + ".png")
                    or (name in frames and f.startswith(name + "_") and f.endswith(".png"))):
                continue
            try:
                from PIL import Image, ImageStat
                im = Image.open(os.path.join(out, "shots", f)).convert("L")
                im.thumbnail((160, 160))
                mean = ImageStat.Stat(im).mean[0]
            except Exception:  # (no PIL, or an unreadable file: missing_captures and the clip judge it)
                continue
            if mean < STILL_BLACK:
                why.append(f"black still: {name} ({f}, mean {mean:.2f}/255; \"black_ok\" if meant)")
    return why


STILL_DETAIL = 1.0  # (mean |left - right neighbour| of a 160-wide grey thumbnail: a flat or vertical-gradient frame ~0)


def empty_stills(s, out, shots):
    """the "detail_shots" stills that came out empty: one colour, or a background's vertical gradient with nothing
    over it (companion_dash_*'s pages, drawn to nowhere, passed on their log lines alone). [why]"""
    why = []
    for name in dict.fromkeys(s.get("detail_shots") or []):
        for f in shots:
            if not (f == name + ".png" or f.endswith("__" + name + ".png")):
                continue
            try:
                from PIL import Image
                im = Image.open(os.path.join(out, "shots", f)).convert("L")
                im.thumbnail((160, 160))
                w, h = im.size
                px = im.load()
                diff = sum(abs(px[x, y] - px[x + 1, y]) for y in range(h) for x in range(w - 1))
                detail = diff / max(1, (w - 1) * h)
            except Exception:  # (no PIL, or an unreadable file: missing_captures judges it)
                continue
            if detail < STILL_DETAIL:
                why.append(f"empty still: {name} ({f}, detail {detail:.2f}: nothing drawn over the background)")
    return why


def _mp4_boxes(data, start, end):
    """the boxes in data[start:end]: [(type, body start, body end)]"""
    out, at = [], start
    while at + 8 <= end:
        size, kind = struct.unpack(">I4s", data[at:at + 8])
        head = 8
        if size == 1:
            if at + 16 > end:
                break
            size = struct.unpack(">Q", data[at + 8:at + 16])[0]
            head = 16
        elif size == 0:
            size = end - at
        if size < head or at + size > end:
            break
        out.append((kind.decode("latin-1"), at + head, at + size))
        at += size
    return out


def mp4_tracks(path):
    """an MP4's tracks: [{"handler": "vide"/"soun", "seconds": float, "samples": int, "width": int,
    "height": int}] (from moov: each trak's hdlr, mdhd, stsz/stts and the visual sample entry's size)"""
    data = open(path, "rb").read()
    tracks = []
    for kind, a, b in _mp4_boxes(data, 0, len(data)):
        if kind != "moov":
            continue
        for tk, ta, tb in _mp4_boxes(data, a, b):
            if tk != "trak":
                continue
            t = {"handler": "", "seconds": 0.0, "samples": 0, "width": 0, "height": 0}
            for mk, ma, mb in _mp4_boxes(data, ta, tb):
                if mk != "mdia":
                    continue
                for dk, da, db in _mp4_boxes(data, ma, mb):
                    if dk == "hdlr":
                        t["handler"] = data[da + 8:da + 12].decode("latin-1")
                    elif dk == "mdhd":
                        if data[da] == 1:
                            scale, dur = struct.unpack(">IQ", data[da + 20:da + 32])
                        else:
                            scale, dur = struct.unpack(">II", data[da + 12:da + 20])
                        t["seconds"] = dur / scale if scale else 0.0
                    elif dk == "minf":
                        for sk, sa, sb in _mp4_boxes(data, da, db):
                            if sk != "stbl":
                                continue
                            for bk, ba, bb in _mp4_boxes(data, sa, sb):
                                if bk == "stsz":
                                    t["samples"] = struct.unpack(">I", data[ba + 8:ba + 12])[0]
                                elif bk == "stts" and not t["samples"]:
                                    n = struct.unpack(">I", data[ba + 4:ba + 8])[0]
                                    t["samples"] = sum(struct.unpack(">I", data[ba + 8 + 8 * i:ba + 12 + 8 * i])[0]
                                                       for i in range(n))
                                elif bk == "stsd" and bb - ba >= 16 + 32:
                                    # the first sample entry: its 8-byte head, 6 reserved, 2 index, then a
                                    # visual entry's 16 bytes before its width and height
                                    e = ba + 8
                                    t["width"], t["height"] = struct.unpack(">HH", data[e + 32:e + 36])
            tracks.append(t)
    return tracks


def video_verdict(s, out):
    """video_check (see the top): [why]"""
    vc = s.get("video_check")
    if not vc:
        return []
    path = os.path.join(out, vc["path"])
    folder = os.path.splitext(path)[0]
    if vc.get("absent"):  # a cancelled export: nothing left behind
        return [f"{os.path.relpath(p, out)} was left behind" for p in (path, folder) if os.path.exists(p)]
    frames, fps = int(vc["frames"]), int(vc.get("fps", 60))
    w, h = vc.get("width"), vc.get("height")
    why = []
    if os.path.isfile(path) and not vc.get("png"):
        try:
            tracks = mp4_tracks(path)
        except (OSError, struct.error, IndexError) as e:
            return [f"{vc['path']}: not an MP4 that can be read ({e})"]
        video = [t for t in tracks if t["handler"] == "vide"]
        sound = [t for t in tracks if t["handler"] == "soun"]
        if not video:
            return [f"{vc['path']}: no video track"]
        v = video[0]
        if v["samples"] != frames:
            why.append(f"{vc['path']}: {v['samples']} frames, not {frames}")
        if abs(v["seconds"] - frames / fps) > 1.5 / fps:
            why.append(f"{vc['path']}: the video lasts {v['seconds']:.3f} s, not {frames / fps:.3f} s")
        if w and h and (v["width"], v["height"]) != (w, h):
            why.append(f"{vc['path']}: {v['width']}x{v['height']}, not {w}x{h}")
        if not sound:
            why.append(f"{vc['path']}: no sound track")
        elif abs(sound[0]["seconds"] - frames / fps) > 0.15:
            why.append(f"{vc['path']}: the sound lasts {sound[0]['seconds']:.3f} s, not {frames / fps:.3f} s")
        return why
    if not os.path.isdir(folder):
        return [f"no {vc['path']}" + ("" if vc.get("png") else " nor its PNG sequence's folder")]
    pngs = sorted(f for f in os.listdir(folder) if re.match(r"frame_\d{6}\.png$", f))
    if len(pngs) != frames:
        why.append(f"{os.path.basename(folder)}: {len(pngs)} PNG frames, not {frames}")
    want = [f"frame_{i:06d}.png" for i in range(frames)]
    if pngs and pngs != want[:len(pngs)]:
        why.append(f"{os.path.basename(folder)}: the frames aren't numbered 0 to {frames - 1} in turn")
    if pngs and w and h:
        head = open(os.path.join(folder, pngs[0]), "rb").read(24)
        pw, ph = struct.unpack(">II", head[16:24]) if head[:8] == b"\x89PNG\r\n\x1a\n" else (0, 0)
        if (pw, ph) != (w, h):
            why.append(f"{pngs[0]}: {pw}x{ph}, not {w}x{h}")
    wav = os.path.join(folder, "audio.wav")
    if not os.path.isfile(wav):
        why.append(f"{os.path.basename(folder)}: no audio.wav")
    else:
        head = open(wav, "rb").read(44)
        if len(head) < 44 or head[:4] != b"RIFF" or head[8:12] != b"WAVE":
            why.append("audio.wav: not a WAV file")
        else:
            channels, rate = struct.unpack("<HI", head[22:28])
            data = struct.unpack("<I", head[40:44])[0]
            want_frames = frames * 48000 // fps
            if (channels, rate) != (2, 48000):
                why.append(f"audio.wav: {channels} channels at {rate} Hz, not stereo at 48000")
            elif data // 4 != want_frames:
                why.append(f"audio.wav: {data // 4} sound frames, not {want_frames} ({frames / fps:.3f} s)")
    return why


def file_checks(s, out):
    """file_must / file_must_not: {"file under the run folder": [regular expressions]}; a file_must file must be
    there (an empty list: there and not empty; a folder: not empty). [why]"""
    why = []
    for rel, rxs in (s.get("file_must") or {}).items():
        path = os.path.join(out, rel)
        if os.path.isdir(path):
            if not os.listdir(path):
                why.append(f"{rel}: an empty folder")
            continue
        if not os.path.isfile(path) or (not rxs and os.path.getsize(path) == 0):
            why.append(f"no {rel}" if not os.path.isfile(path) else f"{rel} is empty")
            continue
        text = open(path, encoding="utf-8", errors="replace").read()
        why += [f"{rel} lacks /{rx}/" for rx in rxs if not re.search(rx, text, re.M)]
    for rel, rxs in (s.get("file_must_not") or {}).items():
        path = os.path.join(out, rel)
        if os.path.isfile(path):
            text = open(path, encoding="utf-8", errors="replace").read()
            why += [f"{rel} has /{rx}/" for rx in rxs if re.search(rx, text, re.M)]
    return why


# --- review clips: a scenario's "clip" recorded as a burst and made a GIF (and an MP4) for review ---
#
# The burst is shot_aurora.c's $TTYD_USER_SHOT (the whole window as shown, every step-th game frame; no frame is
# dropped: the game waits for the writers). $TTYD_FAST changes only the wall clock: every game frame is still
# drawn, at 60 a second of game time, so a clip of every 3rd frame played at 50 ms a picture is real speed.

CLIP_STEP = 3          # game frames between pictures: 20 fps at 60 Hz
CLIP_FRAMES = 600      # the span (game frames) when no "to" is given; with a "to" mark, the most it may take
CLIP_UNTIL_MAX = 3600  # (a "to" mark's default cap: a minute)
CLIP_WIDTH = 480
CLIP_MAX_MB = 8.0
CLIP_GIF_MAX_PICTURES = 1500  # a longer clip gets no GIF by default (clip_wants_gif): the MP4 and the stills
CLIP_DARK = 10         # a picture whose mean brightness is below this (of 255) counts as black


def clip_burst_env(s, out):
    """the game environment that records s's clip into <out>/clip: {name: value}"""
    c = s["clip"]
    step = int(c.get("step", CLIP_STEP))
    start, end = c["from"], c.get("to")
    if isinstance(end, int) and isinstance(start, int):
        span = end - start + 1
    else:
        span = int(c.get("frames", CLIP_UNTIL_MAX if isinstance(end, str) else CLIP_FRAMES))
    count = max(1, (span + step - 1) // step)
    env = {"TTYD_USER_SHOT": f"{start}:{count}:{step}", "TTYD_USER_SHOT_DIR": os.path.join(out, "clip"),
           "TTYD_USER_SHOT_FORMAT": "qoi"}
    if isinstance(end, str):
        env["TTYD_USER_SHOT_UNTIL"] = end.lstrip("@")
    if clip_wants_audio(c):  # (the whole run's sound; the clip's part is cut from it: clip_audio_cut)
        env["TTYD_SURROUND_WAV"] = os.path.join(out, "clip_audio.wav")
    return env


def scenario_dep(s):
    """the scenario s is played after (and brings along): the one whose user folder it starts from (user_from), whose
    texture dumps it packs (texpack_from), whose log it matches (log_same_as), or whose sound effects its audio oracle
    judges it against (audio_oracle.sfx_baseline: the GameCube run of the same scenario, whose report must be there
    when its oracle runs; played side by side, the remake's and PM64's rows found none and failed)"""
    ao = s.get("audio_oracle") if isinstance(s.get("audio_oracle"), dict) else {}
    return (s.get("user_from") or s.get("texpack_from") or (s.get("log_same_as") or {}).get("scenario")
            or ao.get("sfx_baseline"))


def audio_oracle_verdict(out, spec):
    """audio_oracle: tools/port/audio_oracle.py check on the run's audio.wav and log (each window against its
    reference; twice, restarts, seams, stems, loudness, ducking, gaps, clipping, drift, the track, sound effects),
    run by $PAPERCUT_AUDIO_PY (a Python with numpy and scipy; default this one). Its report, pictures and phone
    clips are in <out>/audio_oracle"""
    py = os.environ.get("PAPERCUT_AUDIO_PY") or sys.executable
    spec = dict(spec) if isinstance(spec, dict) else {}
    for k in ("pm64_dump", "anchor"):
        if isinstance(spec.get(k), str):
            spec[k] = spec[k].replace("{out}", out).replace("{repo}", REPO)
    cmd = [py, os.path.join(REPO, "tools", "port", "audio_oracle.py"), "check", out, "--spec", json.dumps(spec)]
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=1800)
    except subprocess.TimeoutExpired:
        return {}, ["audio_oracle: over 30 min"]
    try:
        rep = json.load(open(os.path.join(out, "audio_oracle", "report.json"), encoding="utf-8"))
    except (OSError, ValueError):
        tail = (r.stderr or r.stdout or "").strip().splitlines()[-3:]
        return {}, [f"audio_oracle: no report ({' / '.join(tail)})"]
    why = [f"audio_oracle: {f['kind']} at {f['t']} s: {f['msg']}" for f in rep.get("fails", [])][:40]
    if len(rep.get("fails", [])) > 40:
        why.append(f"audio_oracle: and {len(rep['fails']) - 40} more (audio_oracle/report.json)")
    keep = {k: rep.get(k) for k in ("seconds", "windows", "matched", "seams", "levels", "stems", "ducks", "borderline",
                                    "warnings", "media", "sfx")}
    if isinstance(keep.get("sfx"), dict):
        keep["sfx"] = {k: v for k, v in keep["sfx"].items() if k != "rows"}
    return keep, why


def clip_wants_audio(c):
    """the clip's MP4 carries the game's sound: its "audio": true, or $PAPERCUT_CLIP_AUDIO=1 for every clip"""
    return bool(c.get("audio")) or os.environ.get("PAPERCUT_CLIP_AUDIO") == "1"


def clip_audio_cut(out, text, first_frame, field_rate=60):
    """(wav path, seconds into it where the clip's first picture is) when the run recorded its sound (hw_pc.c's
    "[audio] wav from frame N": the game frame of its first sample; each game frame is 1/field_rate s of it), else
    None"""
    wav = os.path.join(out, "clip_audio.wav")
    m = re.search(r"^\[audio\] wav from frame (\d+)", text, re.M)
    if first_frame is None or not m or not os.path.exists(wav) or os.path.getsize(wav) <= 44:
        return None
    return wav, max(0.0, (first_frame - int(m.group(1))) / field_rate)


def find_tool(name, env_name, fallbacks=()):
    p = os.environ.get(env_name) or shutil.which(name)
    for f in fallbacks:
        f = os.path.expanduser(os.path.expandvars(f))
        if not p and os.path.exists(f):
            p = f
    return p


def clip_ffmpeg():
    return find_tool("ffmpeg", "PAPERCUT_FFMPEG", [r"%LOCALAPPDATA%\Microsoft\WinGet\Links\ffmpeg.exe"])


def clip_gifsicle():
    return find_tool("gifsicle", "PAPERCUT_GIFSICLE", ["~/tools/gifsicle/gifsicle.exe", "~/tools/gifsicle/gifsicle"])


def clip_frames(folder):
    return sorted(glob.glob(os.path.join(folder, "burst_*.qoi")) + glob.glob(os.path.join(folder, "burst_*.bmp")) +
                  glob.glob(os.path.join(folder, "burst_*.png")))


def clip_feature(s):
    """the feature's name for the review queue: the clip's "feature", else the description's first clause"""
    c = s.get("clip") or {}
    if c.get("feature"):
        return c["feature"]
    d = re.split(r"[:;(]|\. ", s.get("desc", s["name"]), maxsplit=1)[0].strip().rstrip(".")
    return d[:70] or s["name"]


def gif_durations(kept, total, step, field_rate=60):
    """each kept picture's time in ms (kept: indices into the clip's total pictures, each step game frames
    apart): until the next kept one, the last until the clip's end. GIF delays are whole hundredths, so they
    are chosen to add up to the real time at every picture, not each rounded alike (step 4: 70, 60, 70 ms ...)"""
    out, shown = [], 0
    for j, i in enumerate(kept):
        nxt = kept[j + 1] if j + 1 < len(kept) else total
        due = round(nxt * step * 100 / field_rate)  # hundredths of a second by the end of this picture
        out.append(max(10, (due - shown) * 10))
        shown = max(due, shown + 1)
    return out


def clip_keep(n, share):
    """which of n pictures to keep for about share of them, evenly: [index]"""
    return [i for i in range(n) if int((i + 1) * share) > int(i * share)] or [0]


def clip_crop(files, level=8):
    """the box (x0, y0, x1, y1) inside the black bars every picture has (a 4:3 picture in a wider window, a wide
    one letterboxed), from pictures across the clip; None when there are no bars"""
    from PIL import Image
    box = None
    for im in qoi_read.pictures(files, max(1, len(files) // 24)):
        b = im.convert("L").point(lambda v: 255 if v > level else 0).getbbox()
        if b:
            box = b if box is None else (min(box[0], b[0]), min(box[1], b[1]), max(box[2], b[2]), max(box[3], b[3]))
    w, h = Image.open(files[0]).size
    if box is None or (box[2] - box[0] < w // 2) or (box[3] - box[1] < h // 2) or box == (0, 0, w, h):
        return None
    # (whole pairs of pixels, the same both sides: a picture moved a pixel isn't cut)
    x0, y0 = min(box[0], w - box[2]) // 2 * 2, min(box[1], h - box[3]) // 2 * 2
    # (a narrow band is the game's own: the 608-wide picture in its 640 frame at 4:3, where a battle's HUD, the party
    # count's box at the bottom left, reaches into it in pictures the sampling skipped; only real bars, a picture in
    # a wider or taller window, are cut)
    x0 = x0 if x0 >= w // 20 else 0
    y0 = y0 if y0 >= h // 20 else 0
    return (x0, y0, w - x0, h - y0) if x0 or y0 else None


def clip_decode_ffmpeg(files, crop, w, h):
    """every picture of the clip decoded, cropped and scaled (Lanczos) to w x h by one ffmpeg run: {index: RGB
    image}; {} when ffmpeg isn't there or its pictures don't come out one for one (Pillow then reads them)"""
    from PIL import Image
    ff = clip_ffmpeg()
    if not ff or not files:
        return {}
    folder, ext = os.path.dirname(files[0]), os.path.splitext(files[0])[1]
    start = int(re.search(r"(\d+)", os.path.basename(files[0])).group(1))
    cmd = [ff, "-hide_banner", "-loglevel", "error", "-start_number", str(start), "-i",
           os.path.join(folder, "burst_%05d" + ext), "-frames:v", str(len(files)), "-vf",
           (f"crop={crop[2] - crop[0]}:{crop[3] - crop[1]}:{crop[0]}:{crop[1]}," if crop else "")
           + f"scale={w}:{h}:flags=lanczos", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"]
    r = subprocess.run(cmd, capture_output=True)
    size = w * h * 3
    if r.returncode != 0 or len(r.stdout) != size * len(files):
        return {}
    return {i: Image.frombytes("RGB", (w, h), r.stdout[i * size:(i + 1) * size]) for i in range(len(files))}


def encode_clip_gif(files, path, step, width, max_mb, dither, crop=None):
    """the clip as a GIF: one palette made from pictures across the clip, cropped to crop (the black bars off),
    320 wide (or width, when narrower), lossy, no dithering, 15 fps; 10 fps when that is over max_mb (two tries at
    most). {what was made}"""
    from PIL import Image
    width = min(width, 320)  # (decoded once at the size the tries use)
    first = Image.open(files[0])
    src_w, src_h = (crop[2] - crop[0], crop[3] - crop[1]) if crop else first.size
    fps = 60 / step
    gifsicle = clip_gifsicle()
    slow = min(1.0, 15 / fps)
    plain = "none"
    # (two tries at most, the narrow and slower one first: eight full palette passes held a job slot for an hour;
    # the MP4 is the full-size, full-speed copy)
    tries = [(320, 80, slow, plain), (320, 80, min(1.0, 10 / fps), plain)]
    if not gifsicle:  # (no lossy pass: only the sizes and rates)
        tries = [(w, 0, s, d) for w, _, s, d in tries]
    # the pictures decoded, cropped and scaled once to the widest, kept while they fit in memory
    top_h = max(2, round(src_h * width / src_w / 2) * 2)
    cache = {} if len(files) * width * top_h * 3 < 1.5e9 else None
    if cache is not None:  # (ffmpeg decodes the pictures far faster than Pillow's QOI reader, a Python loop)
        cache.update(clip_decode_ffmpeg(files, crop, width, top_h))

    def picture(i, w, h):
        if cache is not None and i in cache:
            im = cache[i]
        else:
            im = qoi_read.open_picture(files[i]).convert("RGB")
            if crop:
                im = im.crop(crop)
            im = im.resize((width, top_h), Image.LANCZOS)
            if cache is not None:
                cache[i] = im
        return im if (w, h) == im.size else im.resize((w, h), Image.LANCZOS)
    info, seen = {}, set()
    for w, lossy, share, dith in tries:
        w = max(240, min(w, width))
        if (w, lossy, share, dith) in seen:
            continue
        seen.add((w, lossy, share, dith))
        h = max(2, round(src_h * w / src_w / 2) * 2)
        kept = clip_keep(len(files), share)
        pics = [picture(i, w, h) for i in kept]
        picks = pics[:: max(1, len(pics) // 16)][:16]
        sheet = Image.new("RGB", (w * len(picks), h))
        for i, p in enumerate(picks):
            sheet.paste(p, (i * w, 0))
        palette = sheet.quantize(colors=255, method=Image.Quantize.MEDIANCUT)
        d = Image.Dither.NONE if dith == "none" else Image.Dither.FLOYDSTEINBERG
        q = [p.quantize(palette=palette, dither=d) for p in pics]
        raw = path + ".pillow.gif"
        q[0].save(raw, save_all=True, append_images=q[1:], duration=gif_durations(kept, len(files), step), loop=0,
                  optimize=False, disposal=1)
        if gifsicle:
            subprocess.run([gifsicle, "-O3", f"--lossy={lossy}", "--no-warnings", "-o", path, raw], check=True)
            os.remove(raw)
        else:
            os.replace(raw, path)
        info = {"width": w, "height": h, "pictures": len(q), "fps": round(fps * len(kept) / len(files), 1),
                "bytes": os.path.getsize(path), "lossy": lossy if gifsicle else None, "dither": dith}
        if info["bytes"] <= max_mb * 1e6:
            break
    info["source_size"] = f"{first.size[0]}x{first.size[1]}"
    info["crop"] = list(crop) if crop else None
    return info


def clip_h264_args():
    """the MP4's encoder: $PAPERCUT_CLIP_NVENC=1 puts it on the GPU (h264_nvenc; the test PC is CPU-bound, its GPU
    mostly idle), else libx264 on the CPU"""
    if os.environ.get("PAPERCUT_CLIP_NVENC") == "1":
        return ["-c:v", "h264_nvenc", "-preset", "p4", "-cq", "26"]
    return ["-c:v", "libx264", "-preset", "medium", "-crf", "23"]


def clip_wants_gif(c, pictures=0, name=""):
    """$PAPERCUT_CLIP_GIF=0: no GIF (its palette passes are the dearest CPU step); the MP4 and the stills are judged
    instead, unless the scenario's clip asks for one ("gif": true). A clip of more than CLIP_GIF_MAX_PICTURES
    pictures gets no GIF either, unless it asks for one: its palette passes held a job slot for an hour
    (lab_boss_rush2_clip, 4199 pictures)"""
    if c.get("gif"):
        return True
    if os.environ.get("PAPERCUT_CLIP_GIF") == "0":
        return False
    if pictures > CLIP_GIF_MAX_PICTURES:
        print(f"[testpass] clip {name}: {pictures} pictures, over {CLIP_GIF_MAX_PICTURES}: no GIF, the MP4 and the "
              "stills only", flush=True)
        return False
    return True


def clip_no_gif(files, w, h):
    """encode_clip_gif's answer when no GIF is made"""
    why = (f"over {CLIP_GIF_MAX_PICTURES} pictures" if len(files) > CLIP_GIF_MAX_PICTURES
           and os.environ.get("PAPERCUT_CLIP_GIF") != "0" else "PAPERCUT_CLIP_GIF=0")
    return {"width": w, "height": h, "pictures": len(files), "fps": None, "bytes": 0, "lossy": None, "dither": None,
            "skipped": why}


def encode_clip_mp4(folder, files, path, step, crop=None, audio=None):
    """the clip as an MP4 (H.264, the window's size inside its black bars, made even), when ffmpeg is there: its
    path, else None. audio (clip_audio_cut's (wav, seconds)): its sound too, AAC stereo, as long as the pictures"""
    ff = clip_ffmpeg()
    if not ff:
        return None
    ext = os.path.splitext(files[0])[1]
    start = int(re.search(r"(\d+)", os.path.basename(files[0])).group(1))
    # (a picture the burst left out ("[burst] frame N: the writers made no room ... left out") is a gap in the
    # numbers, and ffmpeg's numbered-picture input ends at the first gap: lp_show_hayzee_moves's MP4 stopped at
    # 21 s of 66, mid-sweep. Each gap is filled with the picture before it, so the clip runs on, a frame held)
    nums = {int(re.search(r"(\d+)", os.path.basename(f)).group(1)) for f in files if os.path.splitext(f)[1] == ext}
    held = 0
    for n in range(start + 1, max(nums) + 1) if nums else ():
        if n not in nums:
            shutil.copyfile(os.path.join(folder, "burst_%05d%s" % (n - 1, ext)), os.path.join(folder, "burst_%05d%s" % (n, ext)))
            nums.add(n)
            held += 1
    files = files + [None] * held
    seconds = len(files) * step / 60
    cmd = [ff, "-hide_banner", "-loglevel", "error", "-y", "-framerate", f"{60 / step:g}", "-start_number",
           str(start), "-i", os.path.join(folder, "burst_%05d" + ext)]
    if audio:
        cmd += ["-ss", f"{audio[1]:.3f}", "-t", f"{seconds:.3f}", "-i", audio[0], "-map", "0:v", "-map", "1:a"]
    cmd += ["-frames:v", str(len(files)),
            "-vf", (f"crop={crop[2] - crop[0]}:{crop[3] - crop[1]}:{crop[0]}:{crop[1]}," if crop else "")
            + "scale=trunc(iw/2)*2:trunc(ih/2)*2"] + clip_h264_args() + ["-pix_fmt", "yuv420p", "-movflags", "+faststart"]
    # (phone-playable sound: AAC-LC stereo at 48 kHz; the sound padded with silence if the run ended first)
    cmd += (["-c:a", "aac", "-b:a", "160k", "-ac", "2", "-ar", "48000", "-af", "apad", "-t", f"{seconds:.3f}"]
            if audio else ["-an"]) + [path]
    r = subprocess.run(cmd, capture_output=True, text=True)
    return path if r.returncode == 0 and os.path.exists(path) else None


def clip_verdict(s, version, out, run, text, res, keep=False):
    """a scenario's clip (see "clip" at the top): its pictures made into <run>/gifs/<scenario>.gif (with the version
    after the name when not US), an MP4 beside it when ffmpeg is there, and <scenario>.json saying what it covers.
    [why]: no pictures, fewer than asked, the start mark never reached, most of it black"""
    c = s.get("clip")
    if not c:
        return []
    folder = os.path.join(out, "clip")
    files = clip_frames(folder)
    why = []
    step = int(c.get("step", CLIP_STEP))
    start, end = c["from"], c.get("to")
    asked = int(clip_burst_env(s, out)["TTYD_USER_SHOT"].split(":")[1])
    m_from = re.search(r"^\[burst\] (\S+): from frame (\d+)", text, re.M)
    m_to = re.search(r"^\[burst\] (\S+): until frame (\d+)", text, re.M)
    if isinstance(start, str) and not m_from:
        why.append(f"clip: the script's `shot {start[1:]}` (its start) never came")
    if isinstance(end, str) and m_from and not m_to:
        why.append(f"clip: the script's `shot {end[1:]}` (its end) never came within {asked * step} frames")
    if not files:
        return why + ["clip: no pictures recorded"]
    # (shot_aurora.c burstPending: a wanted frame the game never drew (no copy-out on it: a load, a skipped
    # retrace) leaves the burst short, said "[burst] N of M frames taken: the others' frames were never drawn;
    # ended". A frame or two that never existed is no capture fault (obs_overlay_page, pm64_paper_look_battle and
    # _field: 224 of 225 every run, the game running on to its end); a burst that fell behind, or a game that
    # ended first, still fails)
    m_short = re.search(r"^\[burst\] (\d+) of (\d+) frames taken: the others' frames were never drawn", text, re.M)
    undrawn = int(m_short.group(2)) - int(m_short.group(1)) if m_short else 0
    if 0 < undrawn <= max(1, asked // 100) and len(files) >= asked - undrawn:
        asked -= undrawn
    if not isinstance(end, str) and len(files) < asked:
        why.append(f"clip: {len(files)} pictures of {asked} (the game ended first, or the burst fell behind)")
    from PIL import Image, ImageStat
    dark = []
    small = clip_decode_ffmpeg(files, None, 64, 48)  # (one ffmpeg run; Pillow's QOI reader takes ~0.4 s a picture)
    for i, f in enumerate(files):
        im = small[i].convert("L") if i in small else qoi_read.open_picture(f).convert("L")
        im.thumbnail((64, 64))
        if ImageStat.Stat(im).mean[0] < CLIP_DARK:
            dark.append(i)
    # ("clip" in black_ok: a clip meant to be mostly black, the animation audit's mask: characters alone on black)
    if len(dark) > len(files) // 2 and "clip" not in (s.get("black_ok") or []):
        why.append(f"clip: {len(dark)} of {len(files)} pictures black (nothing drawn, or a fade held)")
    gifs = os.path.join(OUT_ROOT, run, "gifs")
    os.makedirs(gifs, exist_ok=True)
    base = os.path.join(gifs, s["name"] + ("" if version == "us" else f".{version}"))
    crop = clip_crop(files)
    if clip_wants_gif(c, len(files), s["name"]):
        info = encode_clip_gif(files, base + ".gif", step, int(c.get("width", CLIP_WIDTH)),
                               float(c.get("max_mb", CLIP_MAX_MB)), c.get("dither", "light"), crop)
    else:
        info = clip_no_gif(files, *(((crop[2] - crop[0]), (crop[3] - crop[1])) if crop else (0, 0)))
    first = int(m_from.group(2)) if m_from else (start if isinstance(start, int) else None)
    audio = clip_audio_cut(out, text, first) if clip_wants_audio(c) else None
    if clip_wants_audio(c) and audio is None:
        why.append("clip: its sound was asked for but the run recorded none (no \"[audio] wav from frame\" line)")
    mp4 = encode_clip_mp4(folder, files, base + ".mp4", step, crop, audio)
    meta = {"scenario": s["name"], "version": version, "run": run, "feature": clip_feature(s),
            "desc": s.get("desc", ""), "shows": c.get("shows") or s.get("desc", ""),
            "from": start, "to": end, "first_frame": first,
            "last_frame": (first + (len(files) - 1) * step) if first is not None else None,
            "step": step, "pictures_recorded": len(files), "seconds": round(len(files) * step / 60, 2),
            "black_pictures": len(dark), "black_at": [dark[0], dark[-1]] if dark else [],
            "gif": None if info.get("skipped") else base + ".gif", "mp4": mp4, "mp4_audio": bool(audio and mp4),
            **{f"gif_{k}": v for k, v in info.items()}}
    if info["bytes"] > float(c.get("max_mb", CLIP_MAX_MB)) * 1e6:
        why.append(f"clip: the GIF is {info['bytes'] / 1e6:.1f} MB even made smaller (a shorter clip)")
    meta["ok"] = not why
    meta["why"] = why
    with open(base + ".json", "w", encoding="utf-8") as fh:
        json.dump(meta, fh, indent=1)
    res["clip"] = {"gif": meta["gif"], "mp4": mp4, "mb": round(info["bytes"] / 1e6, 2), "pictures": info["pictures"],
                   "size": f"{info['width']}x{info['height']}", "seconds": meta["seconds"], "black": len(dark)}
    if not keep:
        for f in files:
            os.remove(f)
        try:
            os.rmdir(folder)
        except OSError:
            pass
        if audio:
            try:
                os.remove(audio[0])
            except OSError:
                pass
    return why


# --- online review clips: every screen of a room at once ---
#
# An online scenario's "clip" is recorded by each Aurora player ("backend": "offscreen") whose input script has the
# clip's start mark (or by every Aurora player when "from" is a frame), into <role>/clip. The screens are then put
# side by side (two) or in a 2 x 2 grid (three or four), each labelled with its role, picture i of every screen
# together: each screen's own pictures count game frames from that screen's own mark, so a mark placed after a
# wait_peer (both games at the same point) lines the screens up. A screen that ends sooner holds its last picture.
# The run leaves <run>/gifs/<scenario>.gif (and .mp4, .json, as a single game's clip) plus <scenario>.<role>.mp4,
# each screen whole at its own size, for a frame-by-frame look.

ONLINE_CLIP_LABEL_H = 18  # pixels of each tile's label strip


def online_clip_records(s, pl, backend):
    """whether this online player records its screen for s's clip"""
    c = s.get("clip")
    if not c or backend == "headless":
        return False
    start = c.get("from")
    return not isinstance(start, str) or start[1:] in script_shots(pl.get("input"))


def online_clip_tiles(n):
    """(columns, rows) for n screens"""
    return (n, 1) if n <= 2 else (2, (n + 1) // 2)


def online_clip_verdict(s, version, out, run, games, res, keep=False):
    """an online scenario's clip: each recording screen checked as a single game's is (its marks came, pictures,
    not mostly black), then all of them side by side into <run>/gifs/<scenario>.gif. [why]"""
    from PIL import Image, ImageDraw, ImageStat
    c = s["clip"]
    step = int(c.get("step", CLIP_STEP))
    start, end = c["from"], c.get("to")
    asked = int(clip_burst_env(s, out)["TTYD_USER_SHOT"].split(":")[1])
    why, screens = [], []
    for g in games:
        if not online_clip_records(s, g["pl"], g["backend"]):
            continue
        role = g["role"]
        folder = os.path.join(g["dir"], "clip")
        files = clip_frames(folder)
        text = open(os.path.join(g["dir"], "log.txt"), encoding="utf-8", errors="replace").read()
        m_from = re.search(r"^\[burst\] (\S+): from frame (\d+)", text, re.M)
        m_to = re.search(r"^\[burst\] (\S+): until frame (\d+)", text, re.M)
        if isinstance(start, str) and not m_from:
            why.append(f"clip: {role}: the script's `shot {start[1:]}` (its start) never came")
        if isinstance(end, str) and m_from and not m_to:
            why.append(f"clip: {role}: the script's `shot {end[1:]}` (its end) never came within {asked * step} frames")
        if not files:
            why.append(f"clip: {role}: no pictures recorded")
            continue
        dark = []
        for i, im in enumerate(qoi_read.pictures(files)):
            im = im.convert("L")
            im.thumbnail((64, 64))
            if ImageStat.Stat(im).mean[0] < CLIP_DARK:
                dark.append(i)
        if len(dark) > len(files) // 2:
            why.append(f"clip: {role}: {len(dark)} of {len(files)} pictures black (nothing drawn, or a fade held)")
        screens.append(dict(role=role, folder=folder, files=files, crop=clip_crop(files), dark=dark,
                            first=int(m_from.group(2)) if m_from else (start if isinstance(start, int) else None)))
    if not screens:
        return why + ["clip: no screen recorded (an Aurora player whose script has the start mark)"]
    gifs = os.path.join(OUT_ROOT, run, "gifs")
    os.makedirs(gifs, exist_ok=True)
    base = os.path.join(gifs, s["name"] + ("" if version == "us" else f".{version}"))
    # each screen whole, at its own size, for a frame-by-frame look (when ffmpeg is there)
    whole = {sc["role"]: encode_clip_mp4(sc["folder"], sc["files"], f"{base}.{sc['role']}.mp4", step, sc["crop"])
             for sc in screens}
    # the tiles: each screen cropped to its picture and scaled to the clip's width a screen, a label strip on top
    tile_w = int(c.get("width", CLIP_WIDTH))
    sizes = []
    for sc in screens:
        w, h = Image.open(sc["files"][0]).size
        if sc["crop"]:
            w, h = sc["crop"][2] - sc["crop"][0], sc["crop"][3] - sc["crop"][1]
        sizes.append(h / w)
    tile_h = max(2, round(tile_w * max(sizes) / 2) * 2)
    cols, rows = online_clip_tiles(len(screens))
    sheet_w, sheet_h = cols * tile_w, rows * (tile_h + ONLINE_CLIP_LABEL_H)
    count = max(len(sc["files"]) for sc in screens)
    joined = os.path.join(out, "clip_joined")
    shutil.rmtree(joined, ignore_errors=True)
    os.makedirs(joined)
    # (each screen's pictures streamed in order, the last one held once a screen has ended)
    streams = [qoi_read.pictures(sc["files"]) for sc in screens]
    held = [None] * len(screens)
    for i in range(count):
        sheet = Image.new("RGB", (sheet_w, sheet_h), (16, 16, 16))
        draw = ImageDraw.Draw(sheet)
        for k, sc in enumerate(screens):
            if i < len(sc["files"]):
                held[k] = next(streams[k])
            im = held[k].convert("RGB")
            if sc["crop"]:
                im = im.crop(sc["crop"])
            fit_h = max(2, round(tile_w * im.size[1] / im.size[0]))
            im = im.resize((tile_w, fit_h), Image.LANCZOS)
            x, y = (k % cols) * tile_w, (k // cols) * (tile_h + ONLINE_CLIP_LABEL_H)
            sheet.paste(im, (x, y + ONLINE_CLIP_LABEL_H + (tile_h - fit_h) // 2))
            label = re.sub(r"(\D)(\d)", r"\1 \2", sc["role"].capitalize()) + ("" if i < len(sc["files"]) else " (ended)")
            draw.text((x + 6, y + 3), label, fill=(240, 240, 240))
        sheet.save(os.path.join(joined, "burst_%05d.png" % i), compress_level=1)
    files = clip_frames(joined)
    # (the sheet is already at its size: no bars to cut, no narrower than its screens need)
    if clip_wants_gif(c, len(files), os.path.basename(base)):
        info = encode_clip_gif(files, base + ".gif", step, sheet_w, float(c.get("max_mb", CLIP_MAX_MB * 1.5)),
                               c.get("dither", "light"), None)
    else:
        info = clip_no_gif(files, sheet_w, 0)
    mp4 = encode_clip_mp4(joined, files, base + ".mp4", step, None)
    if info["bytes"] > float(c.get("max_mb", CLIP_MAX_MB * 1.5)) * 1e6:
        why.append(f"clip: the GIF is {info['bytes'] / 1e6:.1f} MB even made smaller (a shorter clip)")
    dark_total = sum(len(sc["dark"]) for sc in screens)
    meta = {"scenario": s["name"], "version": version, "run": run, "feature": clip_feature(s),
            "desc": s.get("desc", ""),
            "shows": (c.get("shows") or s.get("desc", "")) + " [" + ", ".join(sc["role"] for sc in screens) +
                     " side by side]",
            "from": start, "to": end, "first_frame": screens[0]["first"],
            "last_frame": (screens[0]["first"] + (len(screens[0]["files"]) - 1) * step)
            if screens[0]["first"] is not None else None,
            "step": step, "pictures_recorded": count, "seconds": round(count * step / 60, 2),
            "black_pictures": dark_total, "black_at": [],
            "screens": {sc["role"]: {"pictures": len(sc["files"]), "first_frame": sc["first"],
                                     "black_pictures": len(sc["dark"]), "mp4": whole.get(sc["role"])}
                        for sc in screens},
            "gif": None if info.get("skipped") else base + ".gif", "mp4": mp4, **{f"gif_{k}": v for k, v in info.items()}}
    meta["ok"] = not why
    meta["why"] = why
    with open(base + ".json", "w", encoding="utf-8") as fh:
        json.dump(meta, fh, indent=1)
    res["clip"] = {"gif": meta["gif"], "mp4": mp4, "mb": round(info["bytes"] / 1e6, 2), "pictures": info["pictures"],
                   "size": f"{info['width']}x{info['height']}", "seconds": meta["seconds"], "black": dark_total,
                   "screens": list(meta["screens"])}
    if not keep:
        for d in [joined] + [sc["folder"] for sc in screens]:
            shutil.rmtree(d, ignore_errors=True)
    else:
        shutil.rmtree(joined, ignore_errors=True)
    return why


def review_rows(run, release, queue, versions=None):
    """testpass.py review: a row per GIF of <run>/gifs appended to the review queue's table (# Release Feature
    GIF(s) What-it-shows Agent-pre-check Verdict), the last two left for the agent and the reviewer; a GIF already
    in the table is left as it is. Returns the rows added."""
    gdir = os.path.join(run if os.path.isdir(os.path.join(run, "gifs")) else os.path.join(OUT_ROOT, run), "gifs")
    metas = []
    for jp in sorted(glob.glob(os.path.join(gdir, "*.json"))):
        try:
            m = json.load(open(jp, encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if os.path.exists(m.get("gif") or "") and (not versions or m.get("version") in versions):
            metas.append(m)
    if not os.path.exists(queue):
        sys.exit(f"testpass review: no review queue at {queue} (use --queue)")
    lines = open(queue, encoding="utf-8").read().splitlines()
    head = next((i for i, ln in enumerate(lines) if ln.startswith("| # |")), None)
    if head is None or head + 1 >= len(lines) or not lines[head + 1].startswith("|---"):
        sys.exit(f"testpass review: {queue} has no table headed \"| # | Release | Feature | ...\"")
    end = head + 2
    while end < len(lines) and lines[end].startswith("|"):
        end += 1
    rows = lines[head + 2:end]
    have = "\n".join(rows)
    nums = [int(m.group(1)) for r in rows for m in [re.match(r"\|\s*(\d+)\s*\|", r)] if m]
    n = max(nums, default=0)

    def cell(t):
        return str(t).replace("|", "\\|").replace("\n", " ").strip()
    added = []
    for m in metas:
        gif = m["gif"].replace("\\", "/")
        if gif in have:
            continue
        n += 1
        files = f"[gif]({gif})" + (f" [mp4]({m['mp4'].replace(chr(92), '/')})" if m.get("mp4") else "")
        span = (f"{m['from']} to {m['to']}" if m.get("to") is not None else f"from {m['from']}")
        shows = (f"{m['shows']} ({m['version'].upper()}, {span}, {m['seconds']} s at {m['gif_fps']} fps, "
                 f"{m['gif_width']}x{m['gif_height']}, {m['gif_bytes'] / 1e6:.1f} MB"
                 + (f"; {m['black_pictures']} black pictures" if m.get("black_pictures") else "")
                 + ("" if m.get("ok", True) else "; RUN FLAGGED: " + "; ".join(m.get("why", []))) + ")")
        added.append(f"| {n} | {cell(release)} | {cell(m['feature'])} | {files} | {cell(shows)} |  |  |")
    lines[end:end] = added
    with open(queue, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    return added


def expected_fail_verdict(s, res):
    """A scenario's "expected_fail": {"by": "<the fix that fixes it>", "why": "...", "match": [regex, ...]}: a known
    bug it shows. Failing as expected (every reason matching one of "match", which it must have) it is XFAIL, not a
    failure of the run; failing otherwise, a failure as ever; passing, XPASS (the fix has landed: drop the field),
    which passes but is said. With no "match" it is never XFAIL (any failure, a crash or timeout too, would have
    hidden); nor is a crash, a timeout or a testpass error unless a pattern names it in so many words."""
    xf = s.get("expected_fail")
    if not xf or res.get("skipped"):
        return res
    res["expected_fail"] = xf.get("by")
    if res.get("ok"):
        res["xpass"] = True
        return res
    why = res.get("why")
    reasons = why if isinstance(why, list) else [why or "a capture or fingerprint differs"]
    pats = xf.get("match") or []

    def expected(r):
        r = str(r)
        m = re.match(r"(exit (?!0\b|5\b)-?\d+|testpass error|(?:%s):)" % "|".join(FAILURES), r)
        # (a crash, a timeout or another exit, a FAILURES line, testpass's own error: only when a pattern names it
        # in its own words, never a broad pattern that happens to match it too)
        lead = m.group(1).split(" ")[0].rstrip(":") if m else None
        return any(re.search(p, r) and (lead is None or lead in p) for p in pats)

    if pats and all(expected(r) for r in reasons):
        res["ok"] = res["xfail"] = True
        res["why"] = reasons
    return res


_CACHE_LEASES = {}  # thread id -> the lease folder its game holds (cache_lease)


def cache_lease(base):
    """the pipeline cache folder for this runner thread's game, leased: two testpass processes on one tree (two
    runs at once) have the same thread names, so their games shared one Dawn cache (dawn_cache.db: a launch
    pruning it while another started; 2D owner's "no frame for 60 s" before the first frame, 1 row in 5). The
    first of base, base-2, base-3 ... with no live lease ("<dir>.lease", made atomically; one older than 6 h is
    a dead run's); released when the row ends (run_one_safe)"""
    for k in range(1, 33):
        d = base if k == 1 else f"{base}-{k}"
        lease = d + ".lease"
        try:
            os.makedirs(os.path.dirname(lease), exist_ok=True)
            os.mkdir(lease)
        except FileExistsError:
            try:
                if time.time() - os.path.getmtime(lease) < 6 * 3600:
                    continue
                os.utime(lease)  # (a dead run's: taken over)
            except OSError:
                continue
        except OSError:
            return base
        _CACHE_LEASES[threading.get_ident()] = lease
        return d
    return base


CACHE_SEED_FILES = ("dawn_cache.db", "dawn_cache.db-wal", "dawn_cache.db-shm", "pipeline_cache.db",
                    "pipeline_cache.db-wal", "pipeline_cache.db-shm", "custom_pipelines.txt")


def warm_cache(d, kin=None):
    """A leased runner cache far colder than the warmest idle one of its kind (the same tree, version and backend;
    none of it leased now) is seeded from it: a cold cache holds the first room's fade in black while the custom
    draws' pipelines build (9-12 s, 52b6b5b0a), and stills at fixed frames came out black. Colder: its Dawn cache
    under half the warmest's. Only the cache's own files; nothing of the user folder. kin: the stem of the caches
    to seed from instead (an online player's: the single games' of its tree, version and backend, leased while in
    use; never another online player's, which may be running)"""
    base = re.sub(r"-\d+$", "", d) if re.search(r"-\d+-\d+$", d) else d
    stem = kin if kin is not None else re.sub(r"-\d+$", "", base)
    root = os.path.dirname(d)
    def size(x):
        try:
            return os.path.getsize(os.path.join(x, "dawn_cache.db"))
        except OSError:
            return 0
    best, best_size = None, 0
    try:
        names = os.listdir(root)
    except OSError:
        return False
    for n in names:
        x = os.path.join(root, n)
        if (not n.startswith(os.path.basename(stem) + "-") or n.endswith(".lease") or os.path.normpath(x) ==
                os.path.normpath(d) or os.path.exists(x + ".lease") or not os.path.isdir(x)):
            continue
        s = size(x)
        if s > best_size:
            best, best_size = x, s
    if best is None or size(d) * 2 >= best_size:
        return False
    for f in CACHE_SEED_FILES:
        try:
            os.remove(os.path.join(d, f))
        except OSError:
            pass
    for f in CACHE_SEED_FILES:
        src = os.path.join(best, f)
        if os.path.isfile(src):
            try:
                shutil.copy2(src, os.path.join(d, f))
            except OSError:
                return False
    print(f"[testpass] pipeline cache {os.path.basename(d)} seeded from {os.path.basename(best)} "
          f"({best_size // 2**20} MB Dawn cache)", flush=True)
    return True


def cache_release():
    lease = _CACHE_LEASES.pop(threading.get_ident(), None)
    if lease:
        try:
            os.rmdir(lease)
        except OSError:
            pass


def busy_game_slots():
    """the shared game slots in use now (game_slot.sh's .game-slots/N folders), or -1 when there are none"""
    d = os.path.join(os.path.dirname(REPO), ".game-slots")
    try:
        return sum(1 for n in os.listdir(d) if n.isdigit())
    except OSError:
        return -1


def boot_stalled(s, version, a, res):
    """whether a failed run is a boot stall: the game's stall watchdog fired ("no frame for 60 s") and no log of
    the run (one per player online) got as far as a scripted frame ("[input] frame N:")"""
    if "no frame for 60 s" not in str(res.get("why") or ""):
        return False
    out = os.path.join(OUT_ROOT, a.run, s["name"], version)
    logs = glob.glob(os.path.join(out, "log.txt")) + glob.glob(os.path.join(out, "*", "log.txt"))
    for lg in logs:
        try:
            with open(lg, encoding="utf-8", errors="replace") as f:
                text = f.read()
        except OSError:
            continue
        if "no frame for 60 s" in text and "[input] frame " not in text:
            return True
    return False


def run_one_safe(s, version, a):
    # one scenario's setup error (a missing local file, say) fails that scenario, not the whole run; either way its
    # result.json is (re)written with this run part's stamp, so summary tells it from an older run's (and never
    # finds a failure missing: run_one may have removed the folder before the error)
    # a boot stall (the game's "no frame for 60 s" before its first scripted frame: the machine, not the row; 29 in
    # 3 days of gapsint runs, half of them at 8+ games at once) is played again once, and said so in the result
    for attempt in (1, 2):
        AP_LOCAL.port = None
        try:
            res = run_one(s, version, a)
        except Exception as e:
            import traceback
            res = {"scenario": s["name"], "version": version, "ok": False, "why": f"testpass error: {e!r}",
                   "traceback": traceback.format_exc()}
        finally:
            cache_release()
            if getattr(AP_LOCAL, "port", None):
                ap_port_release(AP_LOCAL.port)
                AP_LOCAL.port = None
        if attempt == 1 and not res.get("ok") and boot_stalled(s, version, a, res):
            print(f"[testpass] {s['name']} {version}: boot stall (no first frame in 60 s, "
                  f"{busy_game_slots()} game slots busy): played again once", flush=True)
            continue
        if attempt == 2:
            res["boot_stall_retry"] = True
        break
    res = expected_fail_verdict(s, res)
    res["part"] = getattr(a, "part", None)
    out = os.path.join(OUT_ROOT, a.run, s["name"], version)
    try:
        os.makedirs(out, exist_ok=True)
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
    except (OSError, TypeError, ValueError) as e:
        res = dict(res, ok=False, why=f"testpass error: its result.json could not be written: {e!r}")
    return res


TEXPACK_LOCK = threading.Lock()
# named reference checkouts a scenario's "tree" can ask for (old builds: the old-data scenarios). Unset, one with
# no build is skipped (the tester has none); set, it must be there: a typo or a moved checkout fails the run
REF_TREE_ENV = {"ref041": "TTYD_REF041_TREE", "ref051": "TTYD_REF051_TREE"}
REF_TREES = {k: os.environ.get(v) or os.path.join(os.path.dirname(REPO), "ttyd-port-" + k) for k, v in REF_TREE_ENV.items()}
# host controllers kept out of test games: a real pad (asleep, unplugged, a button held) must not add input to a
# scripted run or hold it. SDL3 hints (SDL_hints.h of the SDL 3.4 build; SDL reads a hint from the environment):
# every joystick driver a real pad comes through is off (Windows: XInput, RawInput, WGI, DirectInput, GameInput,
# HIDAPI; macOS: MFi, IOKit), and SDL's virtual driver, which the bindings and one-handed tests' "Paper Cut test
# pad" uses (with real pads' VID/PIDs, so no VID/PID list would do), stays on. TTYD_PAD_UNPLUG and TTYD_P*_PRESS
# are the game's own and keep working. (Linux has no hint for its evdev driver: there, unplug pads.)
NO_HOST_PADS = {"SDL_XINPUT_ENABLED": "0", "SDL_JOYSTICK_RAWINPUT": "0", "SDL_JOYSTICK_WGI": "0",
                "SDL_JOYSTICK_DIRECTINPUT": "0", "SDL_JOYSTICK_GAMEINPUT": "0", "SDL_JOYSTICK_HIDAPI": "0",
                "SDL_JOYSTICK_MFI": "0", "SDL_JOYSTICK_IOKIT": "0"}
# no test game reaches the live relay or its services (players' paper notes, boards, daily, bingo, raid, the room
# list): both point at nothing on this computer (port 9: refused at once), so a run never depends on what players
# left there (a real note by Petal Meadows' pipe took the Spin Dash tests' L, t51o03) nor spends the relay's day.
# The rooms' tests have their own stand-in ($TTYD_SYNC_TEST_RELAY; the real tier through relay_bridge.py); a
# scenario's env can name others. The update check (GitHub) is off by the house settings (house_settings).
NO_LIVE_SERVICES = {"TTYD_ONLINE_RELAY": "wss://127.0.0.1:9", "TTYD_ONLINE_SERVICES": "https://127.0.0.1:9"}


def ref_tree_named(name):
    """whether the tester named that reference checkout ($TTYD_REF041_TREE): then a missing build is a failure"""
    return bool(os.environ.get(REF_TREE_ENV.get(name, ""), ""))


def pm64rom_problem(text):
    """(skip, why) for a scenario whose text names {pm64rom}: unset, a skip (nothing to run it with); set but no
    file (a typo, a moved ROM, a drive not mounted), a failure; None when it can run"""
    rom = os.environ.get("PAPERCUT_PM64_ROM", "")
    if "{pm64rom}" not in text or os.path.isfile(rom):
        return None
    if not rom:
        return True, "no Paper Mario ROM ($PAPERCUT_PM64_ROM)"
    return False, f"$PAPERCUT_PM64_ROM is set to {rom!r}, which is no file"


def spmdisc_problem(text):
    """(skip, why) for a scenario whose text names {spmdisc}: as pm64rom_problem, for $PAPERCUT_SPM_DISC (the
    tester's own Super Paper Mario: a Dolphin-extracted folder, or an RVZ/WIA file)"""
    disc = os.environ.get("PAPERCUT_SPM_DISC", "")
    if "{spmdisc}" not in text or os.path.exists(disc):
        return None
    if not disc:
        return True, "no Super Paper Mario ($PAPERCUT_SPM_DISC)"
    return False, f"$PAPERCUT_SPM_DISC is set to {disc!r}, which isn't there"


def ssdisc():
    """the tester's own Sticker Star ($PAPERCUT_SS_DISC: a decrypted .3ds/.cci/.cia or an extracted RomFS folder);
    unset, the first .3ds/.cci/.cia in a paper-ss folder beside the checkout's own folder, else none ("")"""
    disc = os.environ.get("PAPERCUT_SS_DISC", "")
    if disc:
        return disc
    near = os.path.join(os.path.dirname(REPO), "paper-ss")
    try:
        for name in sorted(os.listdir(near)):
            if name.lower().endswith((".3ds", ".cci", ".cia")):
                return os.path.join(near, name)
    except OSError:
        pass
    return ""


def ss_fill(text):
    """{ssdisc} (or ${ssdisc}; {ssgame} the same) in text made the tester's own Sticker Star"""
    text = str(text)
    for key in ("${ssdisc}", "{ssdisc}", "${ssgame}", "{ssgame}"):
        text = text.replace(key, ssdisc())
    return text


def ssdisc_problem(text):
    """(skip, why) for a scenario whose text names {ssdisc} or {ssgame}: as spmdisc_problem, for $PAPERCUT_SS_DISC
    (else a paper-ss folder beside the checkout's: ssdisc)"""
    disc = ssdisc()
    if ("{ssdisc}" not in text and "{ssgame}" not in text) or (disc and os.path.exists(disc)):
        return None
    if not os.environ.get("PAPERCUT_SS_DISC", ""):
        return True, "no Sticker Star dump ($PAPERCUT_SS_DISC)"
    return False, f"$PAPERCUT_SS_DISC is set to {disc!r}, which isn't there"


def remakedir_problem(text):
    """(skip, why) for a scenario whose text names {remakedir}: as pm64rom_problem, for $PAPERCUT_REMAKE_DIR (the
    tester's own extracted remake folder, the one with ui/ and item/ in it; read in place, nothing copied)"""
    d = os.environ.get("PAPERCUT_REMAKE_DIR", "")
    if "{remakedir}" not in text or os.path.isdir(os.path.join(d, "ui")):
        return None
    if not d:
        return True, "no extracted remake folder ($PAPERCUT_REMAKE_DIR)"
    return False, f"$PAPERCUT_REMAKE_DIR is set to {d!r}, which has no ui folder"


def testmods_dir():
    """the tester's own third-party test mods ($PAPERCUT_TEST_MODS, else local-docs/test-mods): downloaded by a
    person, never by a test, never committed (the modrows_real_* rows)"""
    return os.environ.get("PAPERCUT_TEST_MODS", "") or os.path.join(REPO, "local-docs", "test-mods")


def testmods_problem(s):
    """(True, why) for a scenario whose user_gen names {testmods}/<file> that isn't there: a skip (a tester without
    the files); None when it can run"""
    for g in s.get("user_gen", []):
        for x in g.get("args", []):
            if "{testmods}" in str(x) and not os.path.exists(str(x).replace("{testmods}", testmods_dir())):
                return True, f"no {str(x).replace('{testmods}', testmods_dir())} (the tester's own test mods)"
    return None


def aprig_dir():
    """the Archipelago test rig ($AP_RIG, else ../ap-rig beside this checkout): Archipelago's own source release run
    headless, the TTYD apworld and Paper Cut's, and the seeds made with them (ap-rig/gen.sh). Downloaded by a person
    once, never by a test, never committed (the ap_real_* rows)"""
    return os.environ.get("AP_RIG", "") or os.path.join(os.path.dirname(REPO), "ap-rig")


def aprig_problem(s):
    """(True, why) for a scenario with "needs_ap_rig": [seed, ...] when the rig or one of its generated seeds isn't
    there: a skip (a tester without the rig); None when it can run"""
    rig = aprig_dir()
    for seed in s.get("needs_ap_rig", []):
        if not glob.glob(os.path.join(rig, "out", seed, "AP_*.zip")):
            return True, f"no Archipelago seed {seed} in {rig}/out (the ap-rig folder: gen.sh {seed})"
    return None


def touch_device_window(spec):
    """$TTYD_TOUCH_DEVICE's window as the game makes it (layout_aurora.c's portTouchDevice): the device's pixels
    divided by the least d that fits 1600x1000; None when it doesn't parse"""
    m = re.match(r"\s*(\d+)x(\d+)@", str(spec))
    if not m:
        return None
    dw, dh = int(m.group(1)), int(m.group(2))
    d = 1
    while dw // d > 1600 or dh // d > 1000:
        d += 1
    return dw // d, dh // d


def real_size_window(env, settings):
    """the window a phone, touch or portrait row must be captured at, "WxH", or None for a desktop row: the touch
    device's own window ($TTYD_TOUCH_DEVICE, portrait or landscape), else a window taller than wide from the row's
    settings (window_w/window_h). The plain stills are the 640x480 EFB copy whatever the window: such a row's
    stills never showed its layout (J1, 2026-11-17: phone_port and touch_portrait rows all 4:3)"""
    if env.get("TTYD_WINDOW_SIZE"):
        if env.get("TTYD_TOUCH_DEVICE"):
            return env["TTYD_WINDOW_SIZE"]
        m = re.match(r"\s*(\d+)x(\d+)", str(env["TTYD_WINDOW_SIZE"]))
        return env["TTYD_WINDOW_SIZE"] if m and ultrawide(int(m.group(1)), int(m.group(2))) else None
    if env.get("TTYD_TOUCH_DEVICE"):
        wh = touch_device_window(env["TTYD_TOUCH_DEVICE"])
        if wh and wh[0] > 0 and wh[1] > 0:
            # (exactly the device's window, the size the game lays out for: a larger one, 640x1385, was cut to the
            # screen's height. An offscreen window keeps it from Aurora patch 0043 on; before, Aurora's 640x480
            # minimum widens a narrow one: 390x844 came up 640x844)
            return f"{wh[0]}x{wh[1]}"
    try:
        w, h = int(settings.get("window_w", 0)), int(settings.get("window_h", 0))
    except (TypeError, ValueError):
        return None
    return f"{w}x{h}" if (h > w >= 320 or ultrawide(w, h)) else None


def ultrawide(w, h):
    """a window wider than 16:10's bar of 2:1 (21:9's 1680x720, 32:9): its stills must be the window as presented.
    The EFB copy is the picture alone at its aspect after the room's scene limit (widescreen_aurora.c's wanted():
    gor_01's 1.9, battles' 16:9), so J1's *_219 rows came out 912x480 and grad_*_size_21x9 853x480, never 21:9"""
    return h > 0 and w / h >= 2.0


def real_size_stills(out):
    """a real-size row's stills: each NAME_ui.png (the whole window as presented, at its size: the layout, the touch
    controls) becomes shots/NAME.png, the 640x480 EFB copy kept in shots_efb/; a still with no _ui kept as it was
    (listed in result.json's efb_kept). (NAME_final.png is the game's picture alone, without the layout around it)"""
    sdir, kept = os.path.join(out, "shots"), []
    for f in sorted(glob.glob(os.path.join(sdir, "*_ui.png"))):
        plain = f[:-len("_ui.png")] + ".png"
        if os.path.exists(plain):
            os.makedirs(os.path.join(out, "shots_efb"), exist_ok=True)
            os.replace(plain, os.path.join(out, "shots_efb", os.path.basename(plain)))
        # (copied, the _ui still kept too: rows' expect_shots, clips and goldens name NAME_ui.png; r66_yourgames3's
        # phone rows failed "no capture walk_Your_games_0_ui.png" when it was moved)
        shutil.copyfile(f, plain)
    for f in sorted(glob.glob(os.path.join(sdir, "*.png"))):
        if f.endswith("_ui.png"):
            continue
        if not os.path.exists(os.path.join(out, "shots_efb", os.path.basename(f))):
            kept.append(os.path.basename(f))
    return kept


def log_same_as_verdict(s, version, a, text):
    """log_same_as: each regex's lines here and in the named scenario's log of this run alike (its failures)"""
    same = s.get("log_same_as")
    if not isinstance(same, dict) or not same.get("scenario"):
        return []
    other_path = os.path.join(OUT_ROOT, a.run, same["scenario"], version, "log.txt")
    try:
        other = open(other_path, encoding="utf-8", errors="replace").read()
    except OSError:
        return [f"log_same_as: no log from {same['scenario']} in run {a.run}"]
    why = []
    for rx in same.get("lines", []):
        here = [m.group(0) for m in re.finditer(rx, text, re.M)]
        there = [m.group(0) for m in re.finditer(rx, other, re.M)]
        if not here and not there:
            why.append(f"log_same_as: /{rx}/ in neither log")
        elif here != there:
            why.append(f"log_same_as: /{rx}/ differs from {same['scenario']}: {here[:3]} vs {there[:3]}")
    return why


AP_PORTS = set()  # the {aport}s taken by rows running now (held from the pick to the row's end)
AP_LOCAL = threading.local()


def ap_port_take():
    """A free port for a scenario's {aport}: 38400-39999 (clear of the older fixed 382xx-383xx rows), never one
    another running row holds, and nothing listening on it."""
    import random
    with PORT_LOCK:
        start = random.randrange(1600)
        for i in range(1600):
            port = 38400 + (start + i) % 1600
            if port not in AP_PORTS and port_free(port):
                AP_PORTS.add(port)
                return port
    raise RuntimeError("no free port for {aport}")


def ap_port_release(port):
    """The row ended: the stand-in server (asked to go: it does when no game is in it) or the rig's server on
    the port stops now, not at its --seconds."""
    import socket
    if not port_free(port):  # (something still listens: the rig's server, whose pid file is the wrapper's)
        try:
            rig = os.environ.get("AP_RIG") or os.path.join(os.path.dirname(REPO), "ap-rig")
            kill_pid(int(open(os.path.join(rig, f"server_{port}.pid")).read().strip()))
        except (OSError, ValueError):
            pass
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=1) as c:
            c.sendall(b"GET /standin-quit HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n")
            c.settimeout(1)
            c.recv(64)
    except OSError:
        pass
    with PORT_LOCK:
        AP_PORTS.discard(port)


def run_one(s, version, a):
    if "{aport}" in json.dumps(s):
        port = ap_port_take()
        AP_LOCAL.port = port
        s = json.loads(json.dumps(s).replace("{aport}", str(port)))
    if "online" in s:
        return run_online(s, version, a)
    backend = a.backend or s.get("backend", "offscreen")
    out = os.path.join(OUT_ROOT, a.run, s["name"], version)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(os.path.join(out, "shots"))
    tree = a.tree
    if s.get("tree"):
        tree = REF_TREES.get(s["tree"], s["tree"])
    res = {"scenario": s["name"], "version": version, "backend": backend, "tree": tree, "ok": False}
    if s["name"] in HELD_060:  # (stashed, labs.h PORT_REMAKE_ROOMS / PORT_STICKER_STAR: not run, not a failure)
        res["skipped"] = res["ok"] = True
        res["held_060"] = True
        res["why"] = f"skipped: needs {HELD_060[s['name']]} (stashed_picks.py)"
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
        return res
    build = s.get("build")
    exe = exe_of(tree, version, backend, build, ref=s.get("tree") in REF_TREES)
    iso = disc_of(tree, version, a.iso_dir)
    if s.get("tree") and (exe is None or iso is None):
        named = ref_tree_named(s["tree"])
        # (unset, not a failure: the reference checkout is the tester's own, not the repo's; set, it was meant to run)
        res["skipped"] = res["ok"] = not named
        res["why"] = (f"no {'build' if exe is None else 'disc'} for {version} ({backend}) in the {s['tree']} tree {tree} "
                      + (f"(${REF_TREE_ENV[s['tree']]} is set: it must have them)" if named else
                         f"(set ${REF_TREE_ENV.get(s['tree'], 'TTYD_REF041_TREE')} to that release's checkout with its builds)"))
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
        return res
    # {data_root}: --data-root, $TTYD_DATA_ROOT, this checkout's data/, else the main checkout's (a worktree has none
    # of its own: the player's saves, data/saves, are only there); the first that has every path the env names
    data_root = a.data_root or os.environ.get("TTYD_DATA_ROOT") or os.path.join(REPO, "data")
    named = [p for v in s.get("env", {}).values() for p in str(v).split(";") if "{data_root}" in p]
    if named and not a.data_root and not os.environ.get("TTYD_DATA_ROOT"):
        roots = [os.path.join(REPO, "data")]
        try:
            common = subprocess.run(["git", "-C", REPO, "rev-parse", "--path-format=absolute", "--git-common-dir"],
                                    capture_output=True, text=True).stdout.strip()
            if common:
                roots.append(os.path.join(os.path.dirname(common), "data"))
        except OSError:
            pass
        found = [r for r in roots if all(os.path.exists(p.replace("{data_root}", r)) for p in named)]
        if not found:
            res["skipped"] = res["ok"] = True  # (not a failure: the player's own files are not the repo's)
            res["why"] = (f"the files it names under {{data_root}} are in none of {roots} (the player's own saves, "
                          f"data/saves; --data-root or $TTYD_DATA_ROOT)")
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
        data_root = found[0]
    pm64rom = os.environ.get("PAPERCUT_PM64_ROM", "")
    if (rom := pm64rom_problem(" ".join([str(v) for v in s.get("env", {}).values()] + s.get("user_files", [])))
            or spmdisc_problem(" ".join(str(v) for v in s.get("env", {}).values()))
            or ssdisc_problem(" ".join(str(v) for v in s.get("env", {}).values()))
            or remakedir_problem(" ".join(str(v) for v in s.get("env", {}).values()))
            or testmods_problem(s) or aprig_problem(s)):
        res["skipped"] = res["ok"] = rom[0]  # (unset, not a failure: nothing to run it with; set and wrong, one)
        res["why"] = rom[1]
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
        return res
    # (a row that needs another release's disc in the launcher's library, "library": the text in German from the
    # European disc: none in the tree's orig/ is a skip that says so, not a failure; fin060r's remakelang_*_us_de)
    lib_missing = [v for v in s.get("library", []) if v != version and v in VERSIONS and not disc_of(a.tree, v, None)]
    if lib_missing:
        res["skipped"] = res["ok"] = True
        res["why"] = (f"needs the {', '.join(lib_missing)} disc in the launcher's library: none in "
                      f"{', '.join(os.path.join(a.tree, 'orig', VERSIONS[v]) for v in lib_missing)}")
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
        return res
    if exe is None and build:
        # (the staged twin is looked for: TESTPASS_AURORA_SUFFIX=-bs_<h> needs touch-bs_<h> beside bs_<h>; a job
        # whose suffix had no touch twin staged yet failed every touch row, r_b1117_2011_2_us chapters2_look_phone)
        sfx = os.environ.get("TESTPASS_AURORA_SUFFIX", "")
        res["why"] = (f"no {build} build for {version} in {tree}: build-pc-{version}-aurora-{build}{sfx}, the Aurora "
                      f"build configured with {BUILDS.get(build, '?')}" +
                      (f" (staged suffix {sfx}: stage the {build} twin too, or run on a suffix that has it)" if sfx else ""))
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
        return res
    if exe is None or iso is None:
        res["why"] = f"no {'build' if exe is None else 'disc'} for {version} ({backend}) in {tree}"
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
        return res
    res["exe_key"] = savestates.exe_key(exe)
    res["build_hash"] = build_hash_of(exe, tree)  # (golden.py labels accepted stills with it)
    if s.get("start"):  # the savestate catalog's state instead of the map warp (savestates.py apply_start)
        s, bad = savestates.apply_start(s, version, exe, a.run)
        if bad:
            res["why"] = bad
            res["catalog"] = "missing"
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
        res["start"] = s["start"]
        if not s["start_settled"]:
            res["start_settle"] = False  # (savestates.start_settles: a boot-started feature; no settle)
    user = os.path.join(out, "user")
    if s.get("env", {}).get("TTYD_USER_DIR"):
        # (a scenario's own user folder, a path to test: the house settings and user_files go there)
        user = os.path.normpath(str(s["env"]["TTYD_USER_DIR"]).replace("{out}", out))
    portable = os.path.join(out, "portable") if s.get("portable") else None
    if portable:  # (portable mode: its own folder stands for the program's, with portable.txt; User and Cache in it)
        os.makedirs(portable)
        open(os.path.join(portable, "portable.txt"), "w").close()
        user = os.path.join(portable, "User")
    if s.get("user_from"):
        # the user folder another scenario of this run left (run first: see main), as a second launch finds it
        src = os.path.join(OUT_ROOT, a.run, s["user_from"], version)
        try:
            before = json.load(open(os.path.join(src, "result.json")))
        except (OSError, ValueError):
            before = {}
        if before.get("skipped"):
            res["skipped"] = res["ok"] = True
            res["why"] = f"{s['user_from']} was skipped: {before.get('why')}"
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
        if not before.get("ok"):  # (a second launch from a first that failed shows nothing about the second)
            res["why"] = f"{s['user_from']}, which it starts from, failed: {before.get('why', 'no result')}"
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
        if not os.path.isdir(os.path.join(src, "user")):
            res["why"] = (f"no user folder from {s['user_from']} in run {a.run}"
                          + (f" ({s['user_from']} failed: {before.get('why')})" if before else ""))
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
        # (the run before ended by the test (portTestExit), which its flight record reads as "stopped on screen":
        # the next launch's "Paper Cut closed unexpectedly" window then eats key and pad input. Only the rows
        # that test that window keep the record: ti9wA, cov_pit1000_boss_floor_pad)
        keep_flight = re.search(r"crashsafe|flight_record|TTYD_RECOVERY_TEST|stopped-on-screen", json.dumps(s))
        shutil.copytree(os.path.join(src, "user"), user,
                        ignore=shutil.ignore_patterns("shots", *([] if keep_flight else ["flight_record_*.txt"])))
    else:
        os.makedirs(user)
    settings = house_settings(s)
    if not os.path.exists(os.path.join(user, "settings.txt")):
        settings.update(HOUSE_SETTINGS_NEW)  # (a fresh folder's file is this release's; old data keeps its own)
    try:  # (a second launch keeps the settings the first one left: old data; the house defaults fill the rest)
        for line in open(os.path.join(user, "settings.txt"), encoding="utf-8", errors="replace"):
            k, eq, v = line.strip().partition("=")
            if eq:
                settings[k] = v
    except OSError:
        pass
    if s.get("clip", {}).get("window"):  # (a clip's window: the size it is recorded at)
        cw, ch = str(s["clip"]["window"]).split("x")
        settings.update(window_w=cw, window_h=ch)
    livesplit = None
    if s.get("livesplit") is not None:  # LiveSplit Server's stand-in (LiveSplitStandin), started with the game
        ls_port = next_ports()[0]
        livesplit = LiveSplitStandin(os.path.join(out, "livesplit.txt"), ls_port, **s["livesplit"])
        settings.update(livesplit=1, livesplit_port=ls_port)
    settings.update(s.get("settings", {}))
    # (a row's remake_look without remake_rooms is the one Remake look from before the split: the rooms
    # as it says, whatever the user folder it starts from has. A row in the three rows' numbers, which sets the
    # mark remake_levels_060 itself, says each row it means)
    own = s.get("settings") or {}
    if own.get("remake_look") is not None and "remake_rooms" not in own and "remake_levels_060" not in own:
        settings["remake_rooms"] = 1 if int(own["remake_look"]) else 0
    # (and its old numbers carried over as a player's are, also from a user folder a run before marked: user_from)
    if ("remake_look" in own or "remake_rooms" in own) and "remake_levels_060" not in own:
        settings["remake_levels_060"] = 0
    settings = {k: v for k, v in settings.items() if v is not None}  # (a row's null: no line, the game's own default)
    with open(os.path.join(user, "settings.txt"), "w", newline="\n", encoding="utf-8") as f:  # (the game reads UTF-8)
        f.writelines(f"{k}={v}\n" for k, v in settings.items())
    # the discs in the library: the run's own version's is the disc the game runs ($TTYD_ISO, --iso-dir); other
    # versions' from the tree's orig/ (a worktree run with --iso-dir and no orig/ of its own had an empty library,
    # and "Choose your disc in the launcher's Library first": remake2d_prepare, cc1)
    library = [iso if v == version and iso else disc_of(a.tree, v, None) for v in s.get("library", [])]
    if library:
        with open(os.path.join(user, "library.txt"), "w", newline="\n", encoding="utf-8") as f:
            f.writelines(f"{d}\n" for d in library if d)
        if s.get("library_last") and library[0]:  # (the one "Skip the launcher" plays: launcher_ui.cpp's last_disc.txt)
            with open(os.path.join(user, "last_disc.txt"), "w", newline="", encoding="utf-8") as f:
                f.write(library[0])
    if s.get("texpack_from"):
        # a test texture pack made now from another scenario's texture dumps of this run (their names only: tinted
        # checkers, no game pixels; tools/port/gen_test_texpack.py), once per run and version, into user/textures
        src = os.path.join(OUT_ROOT, a.run, s["texpack_from"], version)
        dumps = os.path.join(src, "cache", "texture_dumps")
        if not os.path.isdir(dumps) or not os.listdir(dumps):
            try:
                before = json.load(open(os.path.join(src, "result.json")))
            except (OSError, ValueError):
                before = {}
            res["why"] = (f"no texture dumps from {s['texpack_from']} in run {a.run} ({dumps})"
                          + (f": it failed: {before.get('why')}" if before and not before.get("ok") else ""))
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
        pack = os.path.join(src, "texpack")
        with TEXPACK_LOCK:
            if not os.path.isfile(os.path.join(pack, ".done")):
                shutil.rmtree(pack, ignore_errors=True)
                r = subprocess.run([sys.executable, os.path.join(REPO, "tools", "port", "gen_test_texpack.py"), dumps, pack,
                                    str(s.get("texpack_scale", 8))], capture_output=True, text=True)
                if r.returncode != 0:
                    res["why"] = f"gen_test_texpack.py failed: {(r.stderr or r.stdout).strip()[-300:]}"
                    json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
                    return res
                open(os.path.join(pack, ".done"), "w").write(r.stdout)
        shutil.copytree(pack, os.path.join(user, "textures"), dirs_exist_ok=True, ignore=shutil.ignore_patterns(".done"))
    for src in s.get("user_files", []):  # saves, a card: copied into the fresh user folder
        # ({version} is this run's version, {run} its name; a folder ending in "/" has its contents copied, as another
        # run's kept user folder: --keep-user)
        # ({pm64rom}: the tester's Paper Mario ROM, as a player's left in the user folder, "{pm64rom}>pm64/x.z64")
        p = os.path.join(REPO, src.replace("{version}", version).replace("{run}", a.run).replace("{pm64rom}", pm64rom))
        if src.endswith("/"):
            if not os.path.isdir(p):
                res["why"] = f"no user folder {p} (make it first: its scenario with --keep-user)"
                json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
                return res
            shutil.copytree(p, user, dirs_exist_ok=True, ignore=shutil.ignore_patterns("shots"))
            continue
        copy_user_file(p, user)
    for g in s.get("user_gen", []):  # files made at test time (nothing of anyone's committed): a repo script's output
        dest = os.path.join(user, g["dest"])
        os.makedirs(os.path.dirname(dest), exist_ok=True)
        r = subprocess.run([sys.executable, os.path.join(REPO, g["script"]), dest] +
                           [str(x).replace("{repo}", REPO).replace("{version}", version).replace("{run}", a.run)
                            .replace("{tree}", tree).replace("{testmods}", testmods_dir())
                            .replace("{iso}", iso or "") for x in g.get("args", [])],
                           capture_output=True, text=True)
        if r.returncode != 0:
            res["why"] = f"{g['script']} failed: {(r.stderr or r.stdout).strip()[-300:]}"
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
    apply_settings_over(user, s.get("settings", {}))
    # Aurora's pipeline cache: one per build and runner thread (two games on one cache lock its database)
    slot = threading.current_thread().name.rsplit("_", 1)[-1]
    cache = cache_lease(os.path.join(OUT_ROOT, ".cache",
                                     f"{os.path.basename(os.path.normpath(tree))}-{version}-{backend}-{slot}"))
    os.makedirs(cache, exist_ok=True)
    if s.get("cold_pipelines"):  # (a fresh install's path: its own empty cache, the runner's kept warm)
        cache = os.path.join(out, "cache")
        os.makedirs(cache, exist_ok=True)
    else:
        warm_cache(cache)
    env = dict(os.environ)
    for k in [k for k in env if k.startswith("TTYD_") and k not in ("TTYD_GAME_SLOT",)]:
        del env[k]  # only the scenario's switches
    env.update(TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_SHOT_DIR=os.path.join(out, "shots"), TTYD_CACHE_DIR=cache,
               TTYD_NO_LAUNCHER="1", TTYD_LABS=HOUSE_LABS, TTYD_CLOCK_DATE=HOUSE_DATE, TTYD_WATCHDOG="60", TTYD_WINDOW_POS="-5000,-5000",
               SDL_WINDOW_ACTIVATE_WHEN_SHOWN="0", TTYD_SETUP_BASELINE=HOUSE_SETUP_BASELINE, **NO_HOST_PADS,
               **NO_LIVE_SERVICES)
    if not s.get("cold_pipelines"):
        # (as a player's start does behind Preparing graphics: the known pipelines built before the game starts.
        # Scripted runs skip that wait unless asked; without it the custom draws' ahead build (about 4 s) was still
        # going as the first room came, its fade in was held for them, and a row's fixed-frame still or Start press
        # met a black, unfinished fade: 94 rows on 26c5a139a)
        env["TTYD_WARMUP"] = "1"
    if s.get("user_dir_slash"):  # the user folder named with a separator at its end, as SDL_GetPrefPath's is
        env["TTYD_USER_DIR"] = user + os.sep
    if portable:  # (no user or cache folder named: the game finds both beside "the program", TTYD_PORTABLE_BASE)
        env["TTYD_PORTABLE_BASE"] = portable
        env.pop("TTYD_USER_DIR", None)
        env.pop("TTYD_CACHE_DIR", None)
    if s.get("clip") and backend != "headless":
        env.update(clip_burst_env(s, out))  # (a review clip: the burst it is made from; --env can still change it)
    if backend == "offscreen":
        env["TTYD_OFFSCREEN"] = "1"
    else:
        # headless builds before 0.5.0 read the extracted disc (tools/port/extract_disc.py), not the image
        for root in [a.data_root, os.environ.get("TTYD_DATA_ROOT"), os.path.join(tree, "data"),
                     os.path.join(REPO, "data")]:
            if root and os.path.isdir(os.path.join(root, VERSIONS[version], "files", "battle")):
                env["TTYD_DATA_DIR"] = os.path.join(root, VERSIONS[version])
                break
    for k, v in s.get("env", {}).items():
        if v is None:
            env.pop(k, None)
        else:
            # ({data_root}: chosen above, where the player's own files are: data/saves)
            env[k] = (ss_fill(v).replace("{iso}", iso).replace("{out}", out).replace("{repo}", REPO)
                      .replace("{pm64rom}", pm64rom).replace("{data_root}", data_root)
                      .replace("{spmdisc}", os.environ.get("PAPERCUT_SPM_DISC", ""))
                      .replace("{eudisc}", disc_of(REPO, "eu", None) or "")
                      .replace("{remakedir}", os.environ.get("PAPERCUT_REMAKE_DIR", ""))
                      .replace("{version}", version).replace("{run}", a.run)
                      .replace("{from_out}", os.path.join(OUT_ROOT, a.run, s.get("user_from") or s["name"], version)))
    gsw = pixl_worn_gsw(s.get("settings"), env, loads_old_save(env, s))
    if gsw is not None:
        env["TTYD_GSW"] = gsw
    if s.get("fresh_install"):
        # a new player's first start: no settings.txt at all (portSettingsFileFound() 0, so the one-time upgrade
        # steps and the Labs' carry-over see a new install: portLabsCarryOver zeroed graduated features there once).
        # The house's and the row's settings go in as this run's overrides ($TTYD_SET_<key>, never saved), and
        # no house TTYD_LABS: each feature's own default decides, as on a player's machine
        path = os.path.join(user, "settings.txt")
        fresh = {}
        for line in open(path, encoding="utf-8", errors="replace").read().splitlines() if os.path.exists(path) else []:
            k, eq, v = line.strip().partition("=")
            if eq and k not in HOUSE_SETTINGS_NEW:
                fresh[k] = v
        if os.path.exists(path):
            os.remove(path)
        for k, v in fresh.items():
            env.setdefault(f"TTYD_SET_{k}", str(v))
        if "TTYD_LABS" not in (s.get("env") or {}):
            env.pop("TTYD_LABS", None)
    real_size = backend != "headless" and real_size_window(env, settings)
    if real_size:  # a phone's or a portrait row: its own window, its stills the picture as presented (real_size_window)
        env.setdefault("TTYD_WINDOW_SIZE", real_size)
        env["TTYD_SHOT_UI"] = "1"  # (NAME_ui.png: the whole window as presented, the touch controls and all)
        res["real_size"] = env["TTYD_WINDOW_SIZE"]
    script = s.get("input")
    if script is not None:
        path = os.path.join(out, "input.txt")
        if isinstance(script, list):
            open(path, "w", newline="\n", encoding="utf-8").write("\n".join(script) + "\n")  # (NPC names: UTF-8)
        elif script.replace("\\", "/").startswith("tests/port/full_run/"):
            # the full run's segments as full_run.py gives them to the game: Japanese NPC names (walk_to npc 村長)
            # in Shift-JIS, as the game's own strings are (the files are UTF-8; copied as they are, 07/08/13's
            # walk_to npc found no such NPC)
            with open(os.path.join(REPO, script), encoding="utf-8") as fh:
                text = fh.read()
            open(path, "wb").write(text.encode("cp932", errors="replace"))
        else:
            shutil.copy(os.path.join(REPO, script), path)
        env["TTYD_INPUT"] = path
    if s.get("shots"):
        env["TTYD_SHOT"] = ",".join(str(f) for f in s["shots"])
    if s.get("ui_shots") or getattr(a, "ui_shots", False):
        env["TTYD_SHOT_UI"] = "1"  # each named shot also as <name>_ui.png, with the ImGui layer (port/ui_shot.h)
    if s.get("fingerprint"):
        env["TTYD_FINGERPRINT"] = os.path.join(out, "fingerprint.txt")
    timeout = int(s.get("timeout", 180) * a.timeout_scale)
    # the timeout is a hang's backstop, by the wall clock: a loaded machine runs a game at a few frames a second
    # (t51o00's bug_white_half_gor00_120, crump_harbour_all, cut off mid-script), so the game gets twice it, said in
    # its log when it ran past it. (Stopping one that stood still past it from here, by taskkill on the slot script's
    # tree, left the game itself running on Windows, holding its build's program: the timeout tool ends it)
    # "disc": false starts with no disc on the command line (the launcher)
    # (a scenario whose exit is "any" may end by the timeout on purpose: its timeout stays as it is)
    grace = s.get("exit", [0]) != "any"
    cmd = ["timeout", "-k", "10", str(timeout * 2 if grace else timeout), exe] + ([iso] if s.get("disc", True) else [])
    if GAME_SLOT and os.path.exists(GAME_SLOT):
        cmd = [bash(), GAME_SLOT] + cmd
    elif os.name == "nt":
        cmd = [bash(), "-c", 'exec "$@"', "_"] + cmd
    res["env"] = {k: env[k] for k in sorted(env) if k.startswith("TTYD_") and k not in ("TTYD_USER_DIR", "TTYD_SHOT_DIR",
                                                                                      "TTYD_CACHE_DIR")}
    started = time.time()
    windows = []
    log_path = os.path.join(out, "log.txt")
    # mid_gen: [{"when": <regex of a log line> or "when_file": <a file in the run's folder, a still>, "script": ..., "args": [...], "dest": <in the user folder>}]: once the
    # log has the line, the script runs as user_gen's does (a translator editing a file while the game is up)
    mids = [dict(g) for g in s.get("mid_gen", [])]
    mid_at = 0.0
    game_from = None  # (the game's start: its first output, after any wait for a game slot)
    extended = False
    if livesplit:
        open(livesplit.path, "w").close()  # (there, if empty, even when nothing connects: an off run's check)
        livesplit.start()
    with open(log_path, "w", encoding="utf-8", errors="replace") as log:
        p = subprocess.Popen(cmd, cwd=os.path.dirname(exe), env=env, stdout=log, stderr=subprocess.STDOUT,
                             start_new_session=os.name != "nt")
        # the guard: a visible window of this build is a failure, and the game is stopped at once
        looked = 0.0
        while p.poll() is None:
            if backend == "offscreen" and time.time() - looked >= VISIBLE_EVERY:
                looked = time.time()
                seen = visible_windows(exe)
                if seen:
                    windows += seen
                    for pid, _, _ in seen:
                        kill_pid(pid)
            now = time.time()
            if mids and now - mid_at >= 1.0:
                mid_at = now
                with open(log_path, encoding="utf-8", errors="replace") as lf:
                    seen_text = lf.read()
                for g in list(mids):
                    if (g.get("when") and re.search(g["when"], seen_text, re.M)) or \
                            (g.get("when_file") and os.path.exists(os.path.join(out, g["when_file"]))):
                        mids.remove(g)
                        dest = os.path.join(user, g["dest"])
                        os.makedirs(os.path.dirname(dest), exist_ok=True)
                        r = subprocess.run([sys.executable, os.path.join(REPO, g["script"]), dest] +
                                           [str(x).replace("{out}", out).replace("{user}", user)
                                            for x in g.get("args", [])], capture_output=True, text=True)
                        with open(os.path.join(out, "mid_gen.txt"), "a", encoding="utf-8") as lf:  # (not log.txt: the game's writes overwrite it)
                            lf.write(f"[testpass] mid_gen {g['script']}: exit {r.returncode} {(r.stderr or r.stdout).strip()[-200:]}\n")
            if game_from is None and os.path.getsize(log_path) > 0:
                game_from = now
            if grace and game_from is not None and now - game_from > timeout:
                extended = True
            time.sleep(0.25)
    if livesplit:
        livesplit.stop()
    if extended:
        with open(log_path, "a", encoding="utf-8") as log:
            log.write(f"[testpass] ran past its {timeout} s timeout (let go on, up to {timeout * 2} s: a loaded machine)\n")
    res["seconds"] = round(time.time() - started, 1)
    res["exit"] = p.returncode
    text = open(os.path.join(out, "log.txt"), encoding="utf-8", errors="replace").read()
    if windows:
        with open(os.path.join(out, "log.txt"), "a") as log:
            for w in windows:
                log.write(f"[testpass] visible window pid {w[0]} {w[1]!r} at {w[2]}\n")
        text += "".join(f"[testpass] visible window pid {w[0]}\n" for w in windows)
    if real_size:
        res["efb_kept"] = real_size_stills(out)
    res["shots"] = sorted(os.path.basename(f) for f in glob.glob(os.path.join(out, "shots", "*.png")))
    if real_size:  # (a capture asked for is made as NAME.png: its _ui twin is now that)
        res["shots"] = sorted(set(res["shots"]))
    fp = os.path.join(out, "fingerprint.txt")
    if os.path.exists(fp):
        res["fingerprint_frames"] = sum(1 for _ in open(fp))
    # the verdict
    why = []
    ok_exit = s.get("exit", [0])
    # (the game runs under bash and GNU timeout (and the slot script), whose exit status is the code's low 8 bits:
    # PORT_EXIT_GPU_START, 0x00475055, came back as 85. A code over 255 is compared by those bits; Paper Cut.exe
    # waits on the game itself and sees it whole)
    oks = [ok_exit] if isinstance(ok_exit, int) else ok_exit
    if ok_exit != "any" and isinstance(res["exit"], int) and res["exit"] not in oks and \
            any(isinstance(e, int) and e > 255 and (e & 0xFF) == res["exit"] for e in oks):
        res["exit_low8"] = res["exit"]
        res["exit"] = next(e for e in oks if isinstance(e, int) and e > 255 and (e & 0xFF) == res["exit"])
    if ok_exit != "any" and res["exit"] not in ([ok_exit] if isinstance(ok_exit, int) else ok_exit):
        why.append(f"exit {res['exit']}" + (" (timeout)" if res["exit"] == 124 else ""))
    allowed = allowed_failures(s)
    for name, rx in FAILURES.items():
        if name not in allowed and (m := re.search(rx, text, re.M)):
            why.append(f"{name}: {text[m.start():text.find(chr(10), m.start())][:160]}")
    for rx in s.get("log_must", []):
        if not re.search(rx, text, re.M):
            why.append(f"log lacks /{rx}/")
    for rx in s.get("log_must_not", []):
        if (m := re.search(rx, text, re.M)):
            why.append(f"log has /{rx}/: {text[m.start():text.find(chr(10), m.start())][:160]}")
    why += repeat_log_problems(text, s.get("repeat_ok", []))
    why += log_same_as_verdict(s, version, a, text)
    if s.get("start_meta"):  # arrived where the state was made: checked, and the validity kept per build
        bad = savestates.check_arrival(s, version, text, a.run)
        if bad:
            res["catalog"] = "not arrived"
        why += bad
    why += missing_captures(s, env, res["shots"], backend)
    why += black_stills(s, out, res["shots"])
    why += empty_stills(s, out, res["shots"])
    why += file_checks(s, out)
    why += video_verdict(s, out)
    if s.get("clip"):  # a review clip: its GIF (and MP4) into <run>/gifs (clip_verdict)
        if backend == "headless":
            why.append("clip: the headless build draws nothing to record")
        else:
            try:
                why += clip_verdict(s, version, out, a.run, text, res, keep=getattr(a, "keep_clip", False))
            except Exception as e:  # (an encoding error fails this run, not the whole pass)
                why.append(f"clip: could not be made into a GIF: {e!r}")
    if not positive_checks(s):  # (testpass.py lint: a run with nothing to show it got anywhere is no pass)
        why.append("no positive check (log_must, expect_shots, file_must, save_matches or fingerprint)")
    if s.get("fingerprint") and not res.get("fingerprint_frames"):
        why.append("no fingerprint written")
    if s.get("save_matches"):  # the run's last save, field by field against a reference (tools/port/save_diff.py)
        sm = s["save_matches"]
        ref = os.path.join(REPO, sm["ref"].replace("{version}", version))
        r = subprocess.run([sys.executable, os.path.join(REPO, "tools", "port", "save_diff.py"), user, ref, "--ignore"]
                           + sm.get("ignore", []), capture_output=True, text=True)
        open(os.path.join(out, "save_diff.txt"), "w").write(r.stdout + r.stderr)
        if r.returncode != 0:
            why.append("save differs from " + sm["ref"] + ": " + "; ".join(r.stdout.splitlines()[:4]))
    if portable:  # the caches went to Cache beside "the program" (the settings: User, written above)
        if not os.path.isdir(os.path.join(portable, "Cache")) or not os.listdir(os.path.join(portable, "Cache")):
            why.append("portable: nothing in Cache beside the program")
    if s.get("frame_budget"):  # a screen's frame work against plain play's (frame_budget_verdict)
        res["frame_budget"], bad = frame_budget_verdict(s["frame_budget"], text)
        why += bad
    if s.get("flat_max") is not None:  # no capture with a flat bright region over that share (a NaN polygon)
        res["flat"] = {}
        for f in res["shots"]:
            share = flat_bright_share(os.path.join(out, "shots", f))
            res["flat"][f] = round(share, 4)
            if share > s["flat_max"]:
                why.append(f"{f}: a flat bright region over {share:.0%} of the frame")
    if s.get("hue_check"):  # a hue's share of a box in named captures (hue_verdict)
        res["hue"], bad = hue_verdict(s["hue_check"], os.path.join(out, "shots"), res["shots"])
        why += bad
    if s.get("stereo_check"):  # depth between the two eyes in each named capture (stereo_verdict)
        sc = s["stereo_check"]
        res["stereo"] = {}
        names = sc.get("shots")
        for f in res["shots"]:
            if names and not any(f == n + ".png" or f.endswith("__" + n + ".png") for n in names):
                continue
            this = sc
            if sc.get("hud_shots") and not any(f == n + ".png" or f.endswith("__" + n + ".png")
                                               for n in sc["hud_shots"]):
                this = dict(sc, hud=[])  # (the HUD's places hold in those captures only)
            summary, bad = stereo_verdict(os.path.join(out, "shots", f), sc["layout"], this)
            res["stereo"][f] = summary
            why += [f"{f}: stereo: {b}" for b in bad]
        if not res["stereo"]:
            why.append("stereo_check: no capture to check")
    if s.get("bloom_check"):  # the glow centred on what glows, each pair of captures off / on (bloom_verdict)
        res["bloom"] = {}
        for pair in s["bloom_check"].get("pairs", []):
            def find(n):
                return next((f for f in res["shots"] if f == n + ".png" or f.endswith("__" + n + ".png")), None)
            fo, fn = find(pair[0]), find(pair[1])
            if fo is None or fn is None:
                why.append(f"bloom_check: no capture {pair[0] if fo is None else pair[1]}")
                continue
            # (a pair's third value: what glows, the preset's own threshold; Dreamy takes in more than Soft)
            this = dict(s["bloom_check"], level=pair[2]) if len(pair) > 2 else s["bloom_check"]
            summary, bad = bloom_verdict(os.path.join(out, "shots", fo), os.path.join(out, "shots", fn), this)
            res["bloom"][pair[1]] = summary
            why += [f"bloom_check {pair[1]}: {b}" for b in bad]
    if s.get("wide_check") is not None:  # widened frames: nothing still drawn at 4:3 (wide_verdict)
        wc = s["wide_check"]
        names = wc.get("shots")
        res["wide"] = {}
        for f in res["shots"]:
            if not f.endswith(".png") or f.endswith("_ui.png") or \
                    (names and not any(f == n + ".png" or f.endswith("__" + n + ".png") for n in names)):
                continue
            res["wide"][f], bad = wide_verdict(os.path.join(out, "shots", f), wc)
            why += [f"{f}: wide: {b}" for b in bad]
        if not res["wide"]:
            why.append("wide_check: no capture to check")
    if s.get("edge_check"):  # every frame shown: the same centred picture, clear bars, nothing flashing at its edges
        res["edges"], bad = edge_verdict(os.path.join(out, s["edge_check"].get("dir", "burst")), s["edge_check"])
        why += bad
    if s.get("audio_oracle"):  # the sound against references from each file's own data (tools/port/audio_oracle.py)
        res["audio_oracle"], bad = audio_oracle_verdict(out, s["audio_oracle"])
        why += bad
    if s.get("flicker_check"):  # no cell of the picture pops and comes back; no lamp set churn or light state flicker
        res["flicker"], bad = flicker_verdict(os.path.join(out, s["flicker_check"].get("dir", "burst")),
                                              s["flicker_check"], text)
        why += bad
    if s.get("pace_check"):  # what moves on screen moves on every frame shown, or on every game frame at least
        res["pace"], bad = pace_verdict(os.path.join(out, s["pace_check"].get("dir", "burst")), s["pace_check"])
        why += bad
    if s.get("tattle_check"):  # each Tattle card's picture neither empty nor garbage (tattle_verdict)
        res["tattle"], bad = tattle_verdict(s, text, out)
        why += bad
    res["ok"] = not why
    if why:
        res["why"] = why
    if not a.keep_user and s["name"] not in getattr(a, "user_sources", ()):  # (one a later run starts from: kept)
        shutil.rmtree(user, ignore_errors=True)
    json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
    return res


# --- online scenarios: two to four games playing together (docs/STATE_SYNC.md) ---
#
# "online": {"link": "address" | "relay", "relay_args": [...], "faults": "...", "pace": 300,
#            "players": [{"role": "host", "env": {...}, "input": [...], "settings": {...},
#                         "version": "jp", "backend": "offscreen", "tree": DIR, "link": false,
#                         "checked": false, "log_must": [...], "log_must_not": [...], "exit": [...],
#                         "relaunch": {"env": {...}, "input": [...], "delay": 1}}, ...],
#            "check": {"linked": true, "drift": true, "progress": true, "names": true,
#                      "battle_ended": false, "same_hits": false}}
# relaunch: when that game's program ends (a test hook's crash or kill: TTYD_SYNC_BACKGROUND_AT=F:MS:kill), it is
# started once more in the same user folder, as a player opening the app again, its env changed by the relaunch's
# (null drops one: the first start's TTYD_SYNC_HOST_ROOM, say; TTYD_SYNC_BACKGROUND_AT is always dropped unless the
# relaunch names it again) and its own input; its log goes on in the same log.txt,
# and the second program's exit is the one checked.
# optional_build: true (a player of another disc version, "version": "jp"): the row is skipped, not failed, when the
# tested tree has no build or disc of that version for it (a run that builds US only; refuse_disc's JP guest)
# same_hits: every checked game's "[story] damage:" lines (TTYD_SYNC_BATTLE_LOG) the same, in the same order:
# a shared battle's hits and the HP they met alike on every screen
# relay_go: {"role": ROLE, "log": REGEX} (a relay room): the stand-in relay's timed faults (--kill, --seconds) count
# from when that game's log first matches (sync_test_relay.py --go), never from the relay's start, so a loaded
# machine's slower join can't meet a drop meant for after it (online_host_world_held)
# relay_per_min: N (a relay room): every checked game sent the relay at most N messages a minute of play (3600
# frames), as its last "net: relay messages: ... in all" line says (statesync_net_pc.c countLog; each message in
# is a twentieth of a request of the relay's free day); relay.txt has the stand-in's own count by the wall clock
# relay_last_min: N (a relay room): every checked game's last "net: relay messages: N in the last minute of play"
# line (one a minute of play after the first message) is at most N: a steady state's rate without the join's burst
# that relay_per_min's whole-session count carries
# Every game is a fresh user folder, TTYD_FAST=1, paced (TTYD_SYNC_PACE) and named; the first is the
# host (by address on the IPv6 loopback, or a room on tools/port/sync_test_relay.py), the rest join.
# A group holds one game slot per game for as long as it plays (taken one group at a time, so two
# groups never each hold part of what they need).

SLOT_LOCK = threading.Lock()
PORT_LOCK = threading.Lock()
PORT_NEXT = [47600]
SYNC_PROGRESS = re.compile(r"progress ([0-9a-f]{16}/[0-9a-f]{16})")
SYNC_NAME = re.compile(r"peer: player (\d)'s name: \"")
RELAY_RATE = re.compile(r"net: relay messages: (\d+) in all over (\d+) frames, ([0-9.]+) a minute of play")
RELAY_MINUTE = re.compile(r"net: relay messages: (\d+) in the last minute of play")


def hold_slots(n):
    """n shared game slots, held until release_slots: [holder processes] (none without a slot script)."""
    if not (GAME_SLOT and os.path.exists(GAME_SLOT)):
        return []
    import random
    with SLOT_LOCK:
        while True:
            held, ok = [], True
            deadline = time.time() + 900
            for _ in range(n):
                p = subprocess.Popen([bash(), GAME_SLOT, sys.executable, "-c",
                                      "import sys; print('go', flush=True); sys.stdin.read()"],
                                     stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True)
                held.append(p)
                got = []
                t = threading.Thread(target=lambda: got.append(p.stdout.readline()), daemon=True)
                t.start()
                t.join(max(1, deadline - time.time()))
                if got and got[0].strip() != "go":
                    # (the slot script ended at once, an EOF, or said something else: no slot is held by it, and
                    # running anyway would bypass the cap on games at once; the scenario fails instead)
                    release_slots(held)
                    raise RuntimeError(f"the game slot script {GAME_SLOT} gave no slot: {got[0]!r}")
                if not got:
                    ok = False
                    break
            if ok:
                return held
            # (part of what's needed for 15 minutes: let it go, so two passes never hold each other up for good)
            release_slots(held)
            time.sleep(random.uniform(5, 30))


def release_slots(held):
    for p in held:
        try:
            p.stdin.close()
            p.wait(timeout=30)
        except (OSError, subprocess.TimeoutExpired):
            kill_pid(p.pid)


def port_free(port):
    import socket
    for fam, addr in ((socket.AF_INET6, "::"), (socket.AF_INET, "0.0.0.0")):
        s = socket.socket(fam, socket.SOCK_STREAM)
        try:
            if os.name == "nt":
                s.setsockopt(socket.SOL_SOCKET, getattr(socket, "SO_EXCLUSIVEADDRUSE", -5), 1)
            s.bind((addr, port))
        except OSError:
            return False
        finally:
            s.close()
    return True


def next_ports():
    """A pair of ports nobody listens on: the host's and the relay stand-in's. Each runner process starts
    at its own place in 47600-48599 (two passes at once never share a port), and skips ports in use."""
    import random
    with PORT_LOCK:
        if PORT_NEXT[0] == 47600:
            PORT_NEXT[0] = 47600 + 2 * random.Random(os.getpid()).randrange(500)
        for _ in range(500):
            port = PORT_NEXT[0]
            PORT_NEXT[0] = 47600 + (port - 47600 + 2) % 1000
            if port_free(port) and port_free(port + 1):
                return port, port + 1
    return port, port + 1


class LiveSplitStandin:
    """A stand-in for LiveSplit Server (a scenario's "livesplit"): listens on 127.0.0.1:port, `late` seconds after
    start(), and writes each command the game sends (its "\\r\\n"-ended text lines) as a line of `path`, each
    connection a "# connection N" line; with drop_after, the first connection is closed after that many commands
    (the game must connect again and send what it kept). No reply is sent: the game sends no queries."""

    def __init__(self, path, port, late=0, drop_after=0):
        import threading as _t
        self.path, self.port, self.late, self.drop_after = path, port, float(late), int(drop_after)
        self.stop_ev = _t.Event()
        self.thread = _t.Thread(target=self.serve, daemon=True)

    def start(self):
        self.thread.start()

    def stop(self):
        self.stop_ev.set()
        self.thread.join(5)

    def serve(self):
        import socket
        if self.stop_ev.wait(self.late):
            return
        srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        try:
            srv.bind(("127.0.0.1", self.port))
        except OSError as e:
            with open(self.path, "a", encoding="utf-8", newline="\n") as f:
                f.write(f"# stand-in could not listen on {self.port}: {e}\n")
            return
        srv.listen(1)
        srv.settimeout(0.25)
        connections = 0
        with open(self.path, "a", encoding="utf-8", newline="\n") as f:
            while not self.stop_ev.is_set():
                try:
                    conn, _ = srv.accept()
                except OSError:  # (socket.timeout: look at stop_ev again)
                    continue
                connections += 1
                f.write(f"# connection {connections}\n")
                f.flush()
                conn.settimeout(0.25)
                buf, got = b"", 0
                while not self.stop_ev.is_set():
                    try:
                        data = conn.recv(4096)
                    except socket.timeout:
                        continue
                    except OSError:
                        break
                    if not data:
                        break
                    buf += data
                    while b"\r\n" in buf:
                        line, buf = buf.split(b"\r\n", 1)
                        f.write(line.decode("utf-8", "replace") + "\n")
                        got += 1
                    f.flush()
                    if connections == 1 and self.drop_after and got >= self.drop_after:
                        f.write(f"# stand-in closed connection 1 after {got} commands\n")
                        f.flush()
                        break
                conn.close()
        srv.close()


def copy_user_file(p, user):
    """A user_files entry copied into the user folder: by its own name, or "SRC>DEST" to DEST there (a card
    put where the game reads it: "tests/port/upgrade/0.4.1/card1.gci>USA/Card A/01-G8ME-mariost_save_file.gci")."""
    dest = os.path.join(user, os.path.basename(p))
    if ">" in p:
        p, rel = p.split(">", 1)
        dest = os.path.join(user, rel)
        os.makedirs(os.path.dirname(dest), exist_ok=True)
    (shutil.copytree if os.path.isdir(p) else shutil.copy)(p, dest)


MP_WHERE = re.compile(r"^\[mp\] where: map '(?P<map>\w*)' story (?P<story>-?\d+) seq (?P<seq>\d+) battle (?P<battle>\d) "
                      r".*? partner (?P<partner>\d+) \| P1 Mario (?P<x>-?\d+) (?P<y>-?\d+) (?P<z>-?\d+) .*\| "
                      r"(?P<verdict>settled|NOT SETTLED: .*)$")


def same_where_problems(wheres, tolerance):
    """online check "same_where" (true, or Mario's distance allowed between games, default 80): every checked game's
    last "where coop" line ([mp] where:, port/players.h) in the same map, story and partner, Mario at the same place,
    and each one settled (nobody mid-move, no menu up, control back): [problem]"""
    tol = 80.0 if tolerance is True else float(tolerance)
    bad = [f"{r}: no '[mp] where:' line (its script needs a 'where coop' at the end)" for r, w in wheres.items()
           if w is None]
    got = {r: w for r, w in wheres.items() if w is not None}
    for r, w in got.items():
        if w["verdict"] != "settled":
            bad.append(f"{r}: {w['verdict']}")
    if len(got) > 1:
        first, w0 = next(iter(got.items()))
        for r, w in got.items():
            for k in ("map", "story", "partner", "battle"):
                if w[k] != w0[k]:
                    bad.append(f"{r}: {k} {w[k]}, {first}'s {w0[k]}")
            d = sum((float(w[k]) - float(w0[k])) ** 2 for k in "xyz") ** 0.5
            if w["map"] == w0["map"] and d > tol:
                bad.append(f"{r}: Mario {d:.0f} units from where {first}'s game has him (over {tol:.0f})")
    return bad


# every online game's own checks besides the scenario's (docs/TESTING.md, "Checks every online scenario gets"):
# the screen covered by a fade too long (statesync_pc.c's "[sync] screen:" lines: a stuck fade, the guests' black
# screen) fails; error and warning lines are counted and the first few kept in the result (not a failure alone)
SCREEN_COVERED_MAX = 1800  # frames: 30 s of game time with the whole screen covered (a scene's longest black is far less)
SCREEN_END_MAX = 600  # frames covered when the game ends (10 s): a run that ends in a fade's black is a stuck screen
SYNC_SCREEN = re.compile(r"^\[sync\] screen: (?:at the end, )?covered (\d+) frames")
LOG_PROBLEM = re.compile(r"(?i)(\berror\b|\bwarning\b|\bfailed\b|\bassert|\babort|\bcorrupt|\bdesync|\bmismatch"
                         r"|\bnot reached|\btimed? ?out)")
LOG_PROBLEM_NOISE = re.compile(r"(?i)^\[(netfaults|relay|bridge)\]|warp limit|^\[sync\] screen: shown")


def screen_problems(text):
    """the stuck-screen check over one game's log: [problem]"""
    bad = []
    worst = 0
    for ln in text.splitlines():
        m = SYNC_SCREEN.match(ln)
        if not m:
            continue
        n = int(m.group(1))
        if ln.startswith("[sync] screen: at the end,") and n >= SCREEN_END_MAX:
            bad.append(f"the screen ends covered by a fade for {n} frames: {ln[:160]}")
        worst = max(worst, n)
    if worst >= SCREEN_COVERED_MAX:
        bad.append(f"the screen was covered by a fade for {worst} frames (over {SCREEN_COVERED_MAX})")
    return bad


# A load that never stays made (0.7.0 playtest 3: the second screen's Party tab read the Pixls' names and icons from
# the disc every frame for 78 s, its log three lines a frame, till Android killed the game): an identical line
# repeating fails every row. The logs carry no clock, so a span of lines stands in for the time: a load's line
# ([spm], [pm64], [ss], [remake], [luigi], a texture, model, icon or file read, made or decoded: REPEAT_LOAD)
# REPEAT_MAX times within REPEAT_SPAN lines; any other line REPEAT_ANY_MAX times within REPEAT_ANY_SPAN (a player's
# own repeats, a jump's two lines each jump, come 30 times in 60 lines on the Thor's log; a line said every frame
# comes hundreds of times). The game's own repeat guard (port/log_repeat.h) prints such a line once a second with a
# count, so its "(again: N more times in the last second)" lines fail too.
REPEAT_MAX = 30
REPEAT_SPAN = 150
REPEAT_ANY_MAX = 200
REPEAT_ANY_SPAN = 600
REPEAT_LOAD = re.compile(r"(?i)^\[(spm|pm64|ss|sticker|remake\w*|luigi|pixl|faces?|icons?|texpack|tex|mods?|charpack)\]"
                         r"|\b(load(ed|ing)?|read|decod(ed|ing)|made|making)\b.*\b(texture|model|icon|picture|"
                         r"tpl|file|disc|rom|sheet|font|image|pack)|\b(texture|model|icon|tpl|font|image)s?\b.*"
                         r"\b(load(ed)?|read|decoded|made)\b")
# lines that are meant to come again and again: per-second status and pacing lines, the harness's own input echo
REPEAT_OK = re.compile(r"status:|^\[flows\]|^\[fps\]|^\[perf\]|^\[netfaults\]|^\[relay\]|^dev\s|^\s*$|^-+$|^=+$")
REPEAT_AGAIN = re.compile(r"\(again: \d+ more times in the last second")


def repeat_log_problems(text, ok=()):
    """one identical log line REPEAT_MAX times within REPEAT_SPAN lines (a load or log every frame), or the game's
    own repeat guard's "(again: N more times in the last second" line: [why]"""
    oks = [re.compile(rx) for rx in ok or []]
    seen = {}
    out = []
    flagged = set()
    for i, ln in enumerate(text.splitlines()):
        ln = ln.rstrip()
        if REPEAT_AGAIN.search(ln) and not any(r.search(ln) for r in oks):
            key = REPEAT_AGAIN.split(ln)[0]
            if key not in flagged:
                flagged.add(key)
                out.append(f"a line came every frame (the game's repeat guard): {ln[:160]}")
            continue
        if REPEAT_OK.search(ln) or ln in flagged:
            continue
        most, span = (REPEAT_MAX, REPEAT_SPAN) if REPEAT_LOAD.search(ln) else (REPEAT_ANY_MAX, REPEAT_ANY_SPAN)
        q = seen.setdefault(ln, [])
        q.append(i)
        if len(q) > most:
            del q[0]
        if len(q) == most and q[-1] - q[0] < span and not any(r.search(ln) for r in oks):
            flagged.add(ln)
            out.append(f"a line repeats {most} times within {q[-1] - q[0] + 1} log lines (a load or log "
                       f"every frame? repeat_ok allows it): {ln[:160]}")
        if len(out) >= 4:
            break
    return out


def log_problems(text, limit=8):
    """error and warning lines in one game's log (reported, not failed on): (count, [first few])"""
    hits = [ln for ln in text.splitlines() if LOG_PROBLEM.search(ln) and not LOG_PROBLEM_NOISE.search(ln)]
    return len(hits), [h[:200] for h in hits[:limit]]


# "link": "local": the real relay's own code (port/relay, the Cloudflare Worker and its Durable Objects) run on this
# computer by `wrangler dev`, one for the whole run, shared by every such row (each its own room code), and the
# games' shipped path to it: the relay's WebSocket and the rooms' sealing (online_ws_pc.c, online_seal_pc.c; the
# headless build has them too, port/net_sdl.h) over ws:// on the loopback. Never a deploy, never the live relay.
# $TESTPASS_LOCAL_RELAY=ws://host:port uses one already running instead.
LOCAL_RELAY = {"url": None, "proc": None, "lock": threading.Lock()}
WRANGLER_JS = os.path.expanduser("~/AppData/Local/npm-cache/_npx/32026684e21afda6/node_modules/wrangler/bin/wrangler.js")


def local_relay_url():
    """the local relay's ws:// address (started on first use), or None when it couldn't be"""
    with LOCAL_RELAY["lock"]:
        if LOCAL_RELAY["url"]:
            return LOCAL_RELAY["url"]
        if os.environ.get("TESTPASS_LOCAL_RELAY"):
            LOCAL_RELAY["url"] = os.environ["TESTPASS_LOCAL_RELAY"].rstrip("/")
            return LOCAL_RELAY["url"]
        import urllib.request
        # (a port nobody listens on from 8790, and a state folder of this run's own, removed at its end: a
        # wrangler left over from a killed run (its workerd answers nothing) never takes this run's rooms, and the
        # rooms' Durable Objects never pile up across runs: 700 MB after one full pass)
        # (12-09, os1209b's quiet links: the port is reserved by a lock file too, so two runs starting together
        # never pick the same free port. wrangler prints "Ready" even when its port was taken meanwhile, and the
        # other run's relay (or anything else there) then answered this run's /budget: two runs' games on one relay)
        port = int(os.environ.get("TESTPASS_LOCAL_RELAY_PORT", "8790"))
        while port < 8890 and not (port_free(port) and local_relay_port_lock(port)):
            port += 1
        state = os.path.join(OUT_ROOT, ".relay-state", str(os.getpid()))
        shutil.rmtree(state, ignore_errors=True)
        os.makedirs(state, exist_ok=True)
        LOCAL_RELAY["state"] = state
        # the relay's code as it is now, run from a copy: wrangler dev reloads on any change to its source, and a
        # merge into the tree mid-run closed every room's connections at once
        code = os.path.join(state, "relay")
        shutil.copytree(os.path.join(REPO, "port", "relay", "src"), os.path.join(code, "src"))
        shutil.copy2(os.path.join(REPO, "port", "relay", "wrangler.toml"), code)
        wrangler = os.environ.get("ONLINE_REAL_WRANGLER", WRANGLER_JS)
        local_bin = os.path.join(REPO, "port", "relay", "node_modules", "wrangler", "bin", "wrangler.js")
        if os.path.exists(local_bin):
            wrangler = local_bin
        log = open(os.path.join(OUT_ROOT, ".relay-state", "wrangler.log"), "a")
        # (the day's meter set high: test rooms on this computer only; the Worker's code is the live one's as it is.
        # Every game here is one address, 127.0.0.1: its room connections a minute set high too, or a run's
        # reconnects together were refused "slow". X_LOCAL_OBSERVABILITY / X_LOCAL_EXPLORER off: wrangler 4's local
        # trace store writes a row to its own SQLite for every WebSocket message, in the relay's process; while
        # the disk was busy (a build's link on D:) those writes stalled the whole relay for 5 to 56 s, every room
        # at once, with no close: the "quiet" links of the online story rows. Measured: a 12 GB write on D: froze a
        # relay with it on for 56 s, with it off 2 s at most)
        p = subprocess.Popen(["node", wrangler, "dev", "--local", "--ip", "127.0.0.1", "--port", str(port),
                              "--persist-to", state, "--var", "RELAY_DAY_REQUESTS:100000000",
                              "--var", "RELAY_HUB_DAY_REQUESTS:100000000",
                              "--var", "RELAY_ROOM_OPENS_A_MINUTE:100000"],
                             cwd=code, stdout=log, stderr=subprocess.STDOUT,
                             env=dict(os.environ, WRANGLER_SEND_METRICS="false", CI="1",
                                      X_LOCAL_OBSERVABILITY="false", X_LOCAL_EXPLORER="false"))
        LOCAL_RELAY["proc"] = p
        LOCAL_RELAY["port"] = port
        for _ in range(120):
            if p.poll() is not None:
                return None
            try:
                answer = urllib.request.urlopen("http://127.0.0.1:%d/budget" % port, timeout=2).read()
                if not answer.startswith(b"budget "):
                    # (something else on that port: never taken for this run's relay)
                    print("testpass: the local relay's port %d answers as something else: %r" % (port, answer[:40]))
                    local_relay_stop()
                    return None
                LOCAL_RELAY["url"] = "ws://127.0.0.1:%d" % port
                import atexit
                atexit.register(local_relay_stop)
                return LOCAL_RELAY["url"]
            except Exception:
                time.sleep(1)
        return None


def _pid_alive(pid):
    if os.name == "nt":
        import ctypes
        h = ctypes.windll.kernel32.OpenProcess(0x1000, False, pid)  # (PROCESS_QUERY_LIMITED_INFORMATION)
        if not h:
            return False
        code = ctypes.c_ulong()
        ok = ctypes.windll.kernel32.GetExitCodeProcess(h, ctypes.byref(code))
        ctypes.windll.kernel32.CloseHandle(h)
        return bool(ok) and code.value == 259  # (STILL_ACTIVE)
    try:
        os.kill(pid, 0)
        return True
    except OSError:
        return False


def local_relay_port_lock(port):
    """this run's claim on a local relay port (a lock file in the system's temp folder, shared by every tree's
    testpass): False when a live run holds it"""
    import tempfile
    d = os.path.join(tempfile.gettempdir(), "papercut-local-relay")
    os.makedirs(d, exist_ok=True)
    path = os.path.join(d, "%d.lock" % port)
    for _ in range(2):
        try:
            fd = os.open(path, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
            os.write(fd, str(os.getpid()).encode())
            os.close(fd)
            LOCAL_RELAY["port_lock"] = path
            return True
        except FileExistsError:
            try:
                pid = int(open(path).read().strip() or "0")
            except (OSError, ValueError):
                pid = 0
            if pid and _pid_alive(pid):
                return False
            try:
                os.remove(path)  # (a killed run's: free again)
            except OSError:
                return False
    return False


def local_relay_stop():
    p = LOCAL_RELAY["proc"]
    if p is not None and p.poll() is None:
        if os.name == "nt":
            subprocess.run(["taskkill", "/T", "/F", "/PID", str(p.pid)], capture_output=True)
        else:
            p.kill()
    LOCAL_RELAY["proc"] = None
    LOCAL_RELAY["url"] = None
    if LOCAL_RELAY.get("state"):
        shutil.rmtree(LOCAL_RELAY["state"], ignore_errors=True)
    if LOCAL_RELAY.get("port_lock"):
        try:
            os.remove(LOCAL_RELAY["port_lock"])
        except OSError:
            pass
        LOCAL_RELAY["port_lock"] = None


def fresh_room_code():
    """a room code no other row of this run plays (the local relay keeps rooms by their first half)"""
    import random
    chars = "23456789ABCDEFGHJKMNPQRSTUVWXYZ"
    r = random.SystemRandom()
    c = "".join(r.choice(chars) for _ in range(8))
    return c[:4] + "-" + c[4:]


def run_online(s, version, a):
    o = s["online"]
    out = os.path.join(OUT_ROOT, a.run, s["name"], version)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    res = {"scenario": s["name"], "version": version, "online": True, "tree": a.tree, "ok": False, "games": {}}
    if o.get("link") in ("real", "live") and not getattr(a, "real_relay", False):
        # (the real relay's requests are shared with players: only a run that asks for it, with its budget)
        res["skipped"] = res["ok"] = True
        res["why"] = "the real relay: run with --real-relay (tools/port/netmatrix.py real prints its cost first)"
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
        return res
    pm64rom = os.environ.get("PAPERCUT_PM64_ROM", "")
    if (rom := pm64rom_problem(json.dumps(o) + json.dumps(s.get("env", {})))
            or spmdisc_problem(json.dumps(o) + json.dumps(s.get("env", {})))
            or ssdisc_problem(json.dumps(o) + json.dumps(s.get("env", {})))):
        res["skipped"] = res["ok"] = rom[0]  # (unset, not a failure: nothing to run it with; set and wrong, one)
        res["why"] = rom[1]
        json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
        return res
    port, rport = next_ports()
    relay = o.get("link", "address") in ("relay", "real")  # (real: relay_bridge.py to the real relay)
    local = o.get("link") in ("local", "live")  # (the real relay's code on this computer, the shipped client path)
    code = o.get("code", "2TST-RXYM")
    local_url = None
    if o.get("link") == "live":
        # (the live relay itself, wss:// through Cloudflare: the shipped path end to end. Only with --real-relay, as
        # "real" rows: its requests are the players' day)
        local_url = "wss://papercut-relay.llcoolt.workers.dev"
        code = o.get("code") or fresh_room_code()
        res["relay"], res["code"] = local_url, code
    elif local:
        local_url = local_relay_url()
        if local_url is None:
            res["why"] = "the local relay (wrangler dev, port/relay) didn't start: local-docs/testpass/.relay-state/wrangler.log"
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
        code = o.get("code") or fresh_room_code()
        res["relay"] = local_url
        res["code"] = code
    timeout = int(s.get("timeout", 300) * a.timeout_scale)
    games = []
    for i, pl in enumerate(o["players"]):
        role = pl.get("role", "host" if i == 0 else "guest%d" % i)
        v = pl.get("version", version)
        backend = pl.get("backend", a.backend or s.get("backend", "headless"))
        tree = os.path.abspath(REF_TREES.get(pl.get("tree"), pl.get("tree", a.tree)))  # a REF_TREES name, a path, else --tree
        build = pl.get("build", s.get("build"))  # (a player's own: "touch", a handheld's game beside a desktop's)
        exe, iso = exe_of(tree, v, backend, build, ref=pl.get("tree") in REF_TREES), disc_of(tree, v, a.iso_dir)
        if exe is None or iso is None:
            res["why"] = f"{role}: no {'build' if exe is None else 'disc'} for {v} ({backend}" + \
                (f", build-pc-{v}-aurora-{build}: {BUILDS.get(build, build)}" if build else "") + f") in {tree}"
            if pl.get("tree") in REF_TREES and not ref_tree_named(pl["tree"]):
                # (as a single game's "tree": a reference checkout the tester hasn't is a skip; one named, a failure)
                res["skipped"] = res["ok"] = True
                res["why"] += f" (set ${REF_TREE_ENV[pl['tree']]} to a checkout with its builds)"
            elif pl.get("optional_build") and v != version:
                # (another disc version's player the run has no build or disc for: build it to run the row)
                res["skipped"] = res["ok"] = True
                res["why"] += f" (its {v} {backend} build is optional: build it to run this row)"
            json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
            return res
        d = os.path.join(out, role)
        user = os.path.join(d, "user")
        os.makedirs(os.path.join(d, "shots"))
        os.makedirs(user)
        settings = dict(house_settings(s), update_check=0)
        settings.update(s.get("settings", {}))
        settings.update(pl.get("settings", {}))
        with open(os.path.join(user, "settings.txt"), "w", newline="\n", encoding="utf-8") as f:
            f.writelines(f"{k}={v2}\n" for k, v2 in settings.items())
        for src in s.get("user_files", []) + pl.get("user_files", []):
            copy_user_file(os.path.join(REPO, src), user)
        for gen in s.get("user_gen", []) + pl.get("user_gen", []):  # (as a single game's: made at test time)
            dest = os.path.join(user, gen["dest"])
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            r = subprocess.run([sys.executable, os.path.join(REPO, gen["script"]), dest] +
                               [str(x).replace("{repo}", REPO).replace("{version}", v).replace("{run}", a.run)
                                for x in gen.get("args", [])],
                               capture_output=True, text=True)
            if r.returncode != 0:
                res["why"] = f"{role}: {gen['script']} failed: {(r.stderr or r.stdout).strip()[-300:]}"
                json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
                return res
        apply_settings_over(user, {**s.get("settings", {}), **pl.get("settings", {})})
        slot = threading.current_thread().name.rsplit("_", 1)[-1]
        cache = os.path.join(OUT_ROOT, ".cache", f"online-{os.path.basename(tree)}-{v}-{backend}-{slot}-{i}")
        os.makedirs(cache, exist_ok=True)
        if not s.get("cold_pipelines"):
            # (seeded from the warmest of its kind, as a single game's: a cold one held an offscreen watcher 90 s in
            # Preparing graphics while its host and guest gave up on it (wait_peer here2 6000), every still of
            # grad_spectate_in_mouse missing, RC 0.7.0 B rerun)
            warm_cache(cache, os.path.join(OUT_ROOT, ".cache", f"{os.path.basename(os.path.normpath(tree))}-{v}-{backend}"))
        env = {k: x for k, x in os.environ.items() if not k.startswith("TTYD_")}
        env.update(TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_SHOT_DIR=os.path.join(d, "shots"), TTYD_CACHE_DIR=cache,
                   TTYD_NO_LAUNCHER="1", TTYD_LABS=HOUSE_LABS, TTYD_CLOCK_DATE=HOUSE_DATE, TTYD_WATCHDOG="60", TTYD_WINDOW_POS="-5000,-5000",
                   SDL_WINDOW_ACTIVATE_WHEN_SHOWN="0", TTYD_WARP_LIMIT="120", TTYD_SETUP_BASELINE=HOUSE_SETUP_BASELINE,
                   TTYD_WARMUP="0" if s.get("cold_pipelines") else "1",
                   **NO_HOST_PADS, **NO_LIVE_SERVICES,
                   TTYD_SYNC_PACE=str(o.get("pace", 300)), TTYD_SYNC_LOG="60",
                   TTYD_SYNC_NAME="Test " + role.capitalize(),
                   # (house defaults: the direct connection (off by default for players too: online_direct), off unless a
                   # scenario plays it (TTYD_SYNC_DIRECT=force), and never a STUN server on the internet)
                   TTYD_SYNC_STUN="none")
        if not any("online_direct" in (q.get("settings") or {}) for q in o.get("players", [])):
            env["TTYD_SYNC_DIRECT"] = "off"  # (a scenario playing the setting itself goes by it)
        if backend == "offscreen":
            env["TTYD_OFFSCREEN"] = "1"
        else:
            # (a headless game has a controller 2 only when asked (second_player_pc.c's rawPad: $TTYD_P2_PRESS, a
            # script's "pad 2", $TTYD_PAD2); every online scenario so far was written and passed with one plugged
            # in on each headless game, so they keep it. A scenario's own "TTYD_PAD2": 0 takes it out.)
            env["TTYD_PAD2"] = "1"
        if pl.get("link", True):
            if local:
                env["TTYD_ONLINE_RELAY"] = local_url
                env["TTYD_SYNC_HOST_ROOM" if i == 0 else "TTYD_SYNC_JOIN_ROOM"] = code
            elif relay:
                env["TTYD_SYNC_TEST_RELAY"] = f"127.0.0.1:{rport}"
                env["TTYD_SYNC_HOST_ROOM" if i == 0 else "TTYD_SYNC_JOIN_ROOM"] = code
            elif i == 0:
                env["TTYD_SYNC_HOST"] = str(port)
            else:
                env["TTYD_SYNC_JOIN"] = f"[::1]:{port}"
        faults = pl.get("faults", o.get("faults"))
        if faults:
            env["TTYD_NET_FAULTS"] = faults
            env["TTYD_NET_FAULTS_SEED"] = str(o.get("seed", 1234) + i)
        if online_clip_records(s, pl, backend):
            env.update(clip_burst_env(s, d))  # (this screen's part of the review clip, <role>/clip)
        for k, x in list(s.get("env", {}).items()) + list(pl.get("env", {}).items()):
            if x is None:
                env.pop(k, None)
            else:
                env[k] = ss_fill(x).replace("{iso}", iso).replace("{out}", d).replace("{port}", str(port)) \
                    .replace("{relay}", str(rport)).replace("{repo}", REPO).replace("{pm64rom}", pm64rom) \
                    .replace("{spmdisc}", os.environ.get("PAPERCUT_SPM_DISC", "")) \
                    .replace("{remakedir}", os.environ.get("PAPERCUT_REMAKE_DIR", ""))
        gsw = pixl_worn_gsw({**(s.get("settings") or {}), **(pl.get("settings") or {})}, env,
                            loads_old_save(env, s, pl))
        if gsw is not None:
            env["TTYD_GSW"] = gsw
        if pl.get("shots"):
            env["TTYD_SHOT"] = ",".join(str(f) for f in pl["shots"])
        if s.get("ui_shots") or pl.get("ui_shots") or getattr(a, "ui_shots", False):
            env["TTYD_SHOT_UI"] = "1"  # (as one game's: each shot also as <name>_ui.png, with the ImGui layer)
        # (each game of a phone/touch/portrait/ultrawide row captured at its own real size, as one game's: J1,
        # g3x_portrait2: hub/handoff/lua_party/friends/spectate/lan_find/streamer portrait rows came out landscape)
        real_size = backend != "headless" and real_size_window(env, settings)
        if real_size:
            env.setdefault("TTYD_WINDOW_SIZE", real_size)
            env["TTYD_SHOT_UI"] = "1"
        script = pl.get("input")
        if script is not None:
            path = os.path.join(d, "input.txt")
            if isinstance(script, list):
                lines = list(script) + ([] if script and script[-1].strip() == "end" else ["end"])
                text = "\n".join(lines) + "\n"
                if any(ord(c) > 127 for c in text):
                    # (a netmatrix story segment is a full run's lines: its Japanese NPC names (walk_to npc 車掌) in
                    # Shift-JIS, as the game's own strings are and as one game's full run gets them; UTF-8 found
                    # "no such NPC", st51 004/024 on the Excess Express)
                    open(path, "wb").write(text.encode("cp932", errors="replace"))
                else:
                    open(path, "w", newline="\n", encoding="utf-8").write(text)
            elif script.replace("\\", "/").startswith("tests/port/full_run/"):
                with open(os.path.join(REPO, script), encoding="utf-8") as fh:
                    open(path, "wb").write(fh.read().encode("cp932", errors="replace"))
            else:
                shutil.copy(os.path.join(REPO, script), path)
            env["TTYD_INPUT"] = path
        games.append(dict(role=role, pl=pl, exe=exe, iso=iso, env=env, dir=d, user=user, backend=backend,
                          real_size=real_size))
        res["games"][role] = {"version": v, "backend": backend, "tree": tree,
                              "env": {k: env[k] for k in sorted(env) if k.startswith("TTYD_") and k not in
                                      ("TTYD_USER_DIR", "TTYD_SHOT_DIR", "TTYD_CACHE_DIR")}}
    held = hold_slots(len(games))
    procs, logs, windows, timed_out, unkilled = [], [], [], [], []
    relay_p = None
    started = time.time()
    try:
        if relay:
            real = o.get("link") == "real"
            relay_p = subprocess.Popen([sys.executable, os.path.join(REPO, "tools", "port",
                                                                     "relay_bridge.py" if real else "sync_test_relay.py"),
                                        str(rport), "--log", os.path.join(out, "relay.txt"), "--seconds",
                                        str(timeout + 30)] +
                                       (["--budget", str(o.get("budget", getattr(a, "real_budget", 2000))),
                                         "--counts", os.path.join(out, "bridge.json")] if real else []) +
                                       o.get("relay_args", []) +
                                       (["--go", os.path.join(out, "relay_go")] if o.get("relay_go") else []))
            time.sleep(1.0)
        for g in games:
            # a copy of the program per game (a build may link the original meanwhile), beside it for its data
            run_exe = os.path.join(os.path.dirname(g["exe"]), "%s-tp-%d-%s%s" % (
                os.path.splitext(os.path.basename(g["exe"]))[0], port, g["role"], ".exe" if os.name == "nt" else ""))
            shutil.copy2(g["exe"], run_exe)
            g["run_exe"] = run_exe
            log = open(os.path.join(g["dir"], "log.txt"), "w", encoding="utf-8", errors="replace")
            logs.append(log)
            cmd = [run_exe] + ([g["iso"]] if g["pl"].get("disc", True) else [])
            procs.append(subprocess.Popen(cmd, cwd=os.path.dirname(g["exe"]), env=g["env"], stdout=log,
                                          stderr=subprocess.STDOUT, start_new_session=os.name != "nt"))
            time.sleep(g["pl"].get("start_delay", 0.3))
            # the player numbers in role order (guest = player 2, guest2 = player 3, ...): the host numbers games
            # as they connect, and under load a later guest's first try could beat an earlier one's retry (r46:
            # guest2 was player 2 in own_seat3, own_seat_swap3, stall_peer_relay, companion_entry3; every seat
            # line then on the other game). The next guest starts once this one is numbered (at most 20 s),
            # unless a scenario times the starts itself (start_delay, or a later TTYD_SYNC_AT on the next guest
            # than on this one: it joins at its own frame, already after this one; waiting for this one's join
            # first put walk3/walk4's guest2 (TTYD_SYNC_AT 1400 after 1100) past the host's last frame) or says
            # "join_order": false. Games that never link ("check": {"linked": false}: the hub's walkers, no room
            # session) are never numbered: waiting for that held hub_walk3/hub_shards' guest2 back the whole 20 s,
            # and it came after the host had left
            k = len(procs) - 1
            nxt = games[k + 1] if k + 1 < len(games) else None
            # the host's room open on the relay before the first guest asks for it (m1209: the host took long to
            # start, guest1's asks came first, "No one is hosting", and its retries 4 then 8 s apart made it the
            # last numbered; every other guest's wait for it ran out, and the numbers were in the wrong order)
            if (k == 0 and nxt is not None and o.get("link") in ("relay", "local") and o.get("join_order", True) and
                    g["pl"].get("link", True) and "start_delay" not in g["pl"] and "start_delay" not in nxt["pl"]
                    and o.get("check", {}).get("linked", True) is not False):
                until = time.time() + 30.0
                while time.time() < until and procs[k].poll() is None:
                    try:
                        with open(os.path.join(g["dir"], "log.txt"), encoding="utf-8", errors="replace") as lf:
                            if "net: in the relay's room" in lf.read():
                                break
                    except OSError:
                        pass
                    time.sleep(0.1)

            def sync_at(x):
                try:
                    return int(x["pl"].get("env", {}).get("TTYD_SYNC_AT", 0))
                except (TypeError, ValueError):
                    return 0
            if (k >= 1 and nxt is not None and o.get("join_order", True) and g["pl"].get("link", True) and
                    nxt["pl"].get("link", True) and "start_delay" not in g["pl"] and "start_delay" not in nxt["pl"]
                    and not sync_at(nxt) > sync_at(g) and o.get("check", {}).get("linked", True) is not False):
                until = time.time() + 20.0
                while time.time() < until and procs[k].poll() is None:
                    try:
                        with open(os.path.join(g["dir"], "log.txt"), encoding="utf-8", errors="replace") as lf:
                            if "net: this game is player" in lf.read():
                                break
                    except OSError:
                        pass
                    time.sleep(0.1)
        relaunched = set()

        def relaunch_due():
            """a game with "relaunch" whose program ended: started again, once (1 when one was)"""
            for i, g in enumerate(games):
                rl = g["pl"].get("relaunch")
                if not rl or i in relaunched or procs[i].poll() is None:
                    continue
                relaunched.add(i)
                time.sleep(float(rl.get("delay", 1)))
                env = dict(g["env"])
                # (the hook that ended the first start isn't the player's: the app opened again plays on, never
                # crashed or killed again at the same frame; a relaunch's env can name it again)
                env.pop("TTYD_SYNC_BACKGROUND_AT", None)
                for k, x in rl.get("env", {}).items():
                    if x is None:
                        env.pop(k, None)
                    else:
                        env[k] = str(x).replace("{iso}", g["iso"]).replace("{out}", g["dir"]).replace(
                            "{port}", str(port)).replace("{relay}", str(rport)).replace("{repo}", REPO)
                if rl.get("input") is not None:
                    path = os.path.join(g["dir"], "input_relaunch.txt")
                    lines = list(rl["input"]) + ([] if rl["input"] and rl["input"][-1].strip() == "end" else ["end"])
                    open(path, "w", newline="\n", encoding="utf-8").write("\n".join(lines) + "\n")
                    env["TTYD_INPUT"] = path
                logs[i].write("[testpass] %s: the program ended (exit %s): started again\n" % (g["role"], procs[i].returncode))
                logs[i].flush()
                cmd = [g["run_exe"]] + ([g["iso"]] if g["pl"].get("disc", True) else [])
                procs[i] = subprocess.Popen(cmd, cwd=os.path.dirname(g["exe"]), env=env, stdout=logs[i],
                                            stderr=subprocess.STDOUT, start_new_session=os.name != "nt")
                return 1
            return 0

        go = o.get("relay_go") if relay else None
        go_game = next((k for k, g in enumerate(games) if go and g["role"] == go["role"]), None)
        go_re = re.compile(go["log"]) if go else None
        go_file = os.path.join(out, "relay_go")
        looked = 0.0
        while (any(p.poll() is None for p in procs) or relaunch_due()) and time.time() - started < timeout:
            relaunch_due()
            if go_game is not None and not os.path.exists(go_file):
                # (the relay's timed faults begin at that game's moment: its log read as it is so far)
                try:
                    with open(os.path.join(games[go_game]["dir"], "log.txt"), encoding="utf-8", errors="replace") as f:
                        if go_re.search(f.read()):
                            open(go_file, "w").close()
                except OSError:
                    pass
            look = time.time() - looked >= VISIBLE_EVERY
            if look:
                looked = time.time()
            for g in games:
                if look and g["backend"] == "offscreen":
                    seen = visible_windows(g["run_exe"])
                    if seen:
                        windows += [(g["role"],) + w for w in seen]
                        for pid, _, _ in seen:
                            kill_pid(pid)
            time.sleep(0.25)
        timed_out = [g["role"] for g, p in zip(games, procs) if p.poll() is None]
    finally:
        for p in procs:
            if p.poll() is None:
                kill_pid(p.pid)
                try:
                    p.wait(timeout=20)
                except subprocess.TimeoutExpired:
                    p.kill()  # (the last resort; a game still there holds its port and slot: said in the verdict)
                    try:
                        p.wait(timeout=10)
                    except subprocess.TimeoutExpired:
                        unkilled.append(p.pid)
        for log in logs:
            log.close()
        if relay_p is not None:
            relay_p.kill()
            relay_p.wait()
        release_slots(held)
        for g in games:
            if g.get("run_exe"):
                for _ in range(20):
                    try:
                        os.unlink(g["run_exe"])
                        break
                    except OSError:
                        time.sleep(0.5)
    res["seconds"] = round(time.time() - started, 1)
    # the verdict: each game's own (exit, crash, its log) and the session's (linked, no drift, the same progress)
    why = []
    chk = dict(linked=True, drift=True, progress=True, names=True, battle_ended=False, same_hits=False, screen=True)
    chk.update(o.get("check", {}))
    if o.get("link") == "real":
        try:
            res["relay_counts"] = json.load(open(os.path.join(out, "bridge.json"), encoding="utf-8"))
            if res["relay_counts"].get("cut"):
                why.append(f"the real relay's budget ran out ({res['relay_counts'].get('requests')} requests)")
        except (OSError, ValueError):
            why.append("the real relay's bridge wrote no counts (bridge.json)")
    hashes = {}
    hits = {}
    wheres = {}
    checked =[g for g in games if g["pl"].get("checked", True)]
    for g, p in zip(games, procs):
        role, pl = g["role"], g["pl"]
        gres = res["games"][role]
        gres["exit"] = p.returncode
        text = open(os.path.join(g["dir"], "log.txt"), encoding="utf-8", errors="replace").read()
        sync = [l for l in text.splitlines() if l.startswith("[sync]")]
        if pl.get("checked", True):
            hits[role] = [l for l in text.splitlines() if l.startswith("[story] damage: ")]
        gres["sync_lines"] = len(sync)
        if g.get("real_size"):
            gres["real_size"] = g["env"]["TTYD_WINDOW_SIZE"]
            gres["efb_kept"] = real_size_stills(g["dir"])
        gres["shots"] = sorted(os.path.basename(f) for f in glob.glob(os.path.join(g["dir"], "shots", "*.png")))
        ok_exit = pl.get("exit", s.get("exit", [0]))
        if role in timed_out:
            why.append(f"{role}: ran too long (killed)")
        elif ok_exit != "any" and p.returncode not in ([ok_exit] if isinstance(ok_exit, int) else ok_exit):
            why.append(f"{role}: exit {p.returncode}")
        allowed = allowed_failures(s, pl)
        for name, rx in FAILURES.items():
            if name not in allowed and (m := re.search(rx, text, re.M)):
                why.append(f"{role}: {name}: {text[m.start():text.find(chr(10), m.start())][:160]}")
        if chk.get("screen", True):
            why += [f"{role}: {w}" for w in screen_problems(text)]
        gres["log_problems"], gres["log_problem_lines"] = log_problems(text)
        for rx in s.get("log_must", []) + pl.get("log_must", []):
            if not re.search(rx, text, re.M):
                why.append(f"{role}: log lacks /{rx}/")
        for rx in s.get("log_must_not", []) + pl.get("log_must_not", []):
            if (m := re.search(rx, text, re.M)):
                why.append(f"{role}: log has /{rx}/: {text[m.start():text.find(chr(10), m.start())][:160]}")
        why += [f"{role}: {w}" for w in repeat_log_problems(text, s.get("repeat_ok", []) + pl.get("repeat_ok", []))]
        # (the scenario's settings under the player's, as the game got them: a scenario-wide msaa counts)
        seen = dict(pl, settings={**(s.get("settings") or {}), **(pl.get("settings") or {})})
        why += [f"{role}: {w}" for w in missing_captures(seen, g["env"], gres["shots"], g["backend"])]
        # (each player's own stills black-checked too: online rows' never were, so raid2_online_lobby's black
        # guest_after, a still outside its expect_shots, passed unseen)
        why += [f"{role}: {w}" for w in black_stills(seen, g["dir"], gres["shots"])]
        if pl.get("hue_check"):
            gres["hue"], bad = hue_verdict(pl["hue_check"], os.path.join(g["dir"], "shots"), gres["shots"])
            why += [f"{role}: {b}" for b in bad]
        if not pl.get("checked", True):
            continue  # (a game outside the session's checks: an older release, a refused one)
        if chk["drift"] and (d := sum(1 for l in sync if "DRIFT" in l)):
            why.append(f"{role}: {d} DRIFT lines")
        if chk["linked"] and not any("net: session with player" in l for l in sync):
            why.append(f"{role}: never linked")
        if chk["names"]:
            named = {m.group(1) for l in sync for m in [SYNC_NAME.search(l)] if m}
            if len(named) < len(checked) - 1:
                why.append(f"{role}: learned {len(named)} other players' names of {len(checked) - 1}")
        found = [m.group(1) for l in sync for m in [SYNC_PROGRESS.search(l)] if m]
        hashes[role] = found[-1] if found else None
        if chk.get("same_where"):
            wh = [m for l in text.splitlines() for m in [MP_WHERE.match(l)] if m]
            wheres[role] = wh[-1] if wh else None
        rates = [m for l in sync for m in [RELAY_RATE.search(l)] if m]
        if rates:
            gres["relay_per_min"] = float(rates[-1].group(3))  # (every relay room's, for the record)
        if chk.get("relay_per_min") is not None:
            if not rates:
                why.append(f"{role}: no 'net: relay messages: ... in all' line (relay_per_min needs a relay room)")
            elif float(rates[-1].group(3)) > float(chk["relay_per_min"]):
                why.append(f"{role}: {float(rates[-1].group(3)):.0f} relay messages a minute of play "
                           f"(over {chk['relay_per_min']})")
        if chk.get("relay_last_min") is not None:
            mins = [m for l in sync for m in [RELAY_MINUTE.search(l)] if m]
            if not mins:
                why.append(f"{role}: no 'net: relay messages: ... in the last minute of play' line "
                           "(relay_last_min needs a relay room and over two minutes of play)")
            elif int(mins[-1].group(1)) > int(chk["relay_last_min"]):
                gres["relay_last_min"] = int(mins[-1].group(1))
                why.append(f"{role}: {mins[-1].group(1)} relay messages in the last minute of play "
                           f"(over {chk['relay_last_min']})")
        if chk["battle_ended"] and g is checked[0] and \
                not any("the shared battle ends (back in the field)" in l for l in sync):
            why.append(f"{role}: the shared battle never ended back in the field")
    res["progress"] = hashes
    if chk.get("follow"):
        # (online co-op's follow check: every guest in the host's room, house, scene and battle as the host plays on,
        # from both games' [online-follow] lines; tools/port/online_follow.py)
        import online_follow
        logs = {g["role"]: online_follow.parse(open(os.path.join(g["dir"], "log.txt"), encoding="utf-8",
                                                    errors="replace").read()) for g in games}
        opts = chk["follow"] if isinstance(chk["follow"], dict) else {}
        ffails, fstats = online_follow.check_logs({r: v for r, v in logs.items() if not r.startswith("watch")},
                                                  **{k: v for k, v in opts.items() if k in ("min_frames", "grace")})
        res["follow"] = {"stats": fstats, "failures": ffails}
        with open(os.path.join(out, "follow.txt"), "w", encoding="utf-8") as ff:
            ff.write(json.dumps(fstats) + "\n" + "".join(online_follow.format_fail(f) + "\n" for f in ffails))
        why += ["follow: " + online_follow.format_fail(f) for f in ffails[:12]]
        if len(ffails) > 12:
            why.append(f"follow: {len(ffails) - 12} more (follow.txt)")
    if chk.get("same_where"):
        why += same_where_problems(wheres, chk["same_where"])
    if chk["same_hits"] and hits:
        first_role, want = next(iter(hits.items()))
        if not want:
            why.append(f"{first_role}: no [story] damage lines (same_hits needs TTYD_SYNC_BATTLE_LOG)")
        for role, got in hits.items():
            if got != want:
                at = next((i for i, (x, y) in enumerate(zip(want, got)) if x != y), min(len(want), len(got)))
                why.append(f"{role}: hits differ from {first_role}'s at #{at + 1}: "
                           f"{got[at] if at < len(got) else 'none'} | {want[at] if at < len(want) else 'none'}")
    if chk["progress"] and hashes:
        if len(set(hashes.values())) != 1 or None in hashes.values() or \
                next(iter(hashes.values())) == "0000000000000000/0000000000000000":
            why.append("progress differs: " + ", ".join(f"{r} {h}" for r, h in hashes.items()))
    for w in windows:
        why.append(f"{w[0]}: visible window pid {w[1]}")
    why += [f"pid {pid} could not be stopped (still running)" for pid in unkilled]
    why += file_checks(s, out)  # (a relay room's: relay.txt, the stand-in's log, among them)
    if s.get("clip"):  # every recording screen's GIF, and all of them side by side (online_clip_verdict)
        try:
            why += online_clip_verdict(s, version, out, a.run, games, res, keep=getattr(a, "keep_clip", False))
        except Exception as e:  # (a testpass error in the clip is the run's failure, never a pass without it)
            why.append(f"clip: {type(e).__name__}: {e}")
    if not positive_checks(s):  # (testpass.py lint)
        why.append("no positive check (linked, progress, or a log_must)")
    res["ok"] = not why
    if why:
        res["why"] = why
    if not a.keep_user:
        for g in games:
            shutil.rmtree(g["user"], ignore_errors=True)
    json.dump(res, open(os.path.join(out, "result.json"), "w"), indent=1)
    return res


def compare_one(s, version, run, ref):
    """This run's captures and fingerprint against the reference run's."""
    out = os.path.join(OUT_ROOT, run, s["name"], version)
    base = os.path.join(OUT_ROOT, ref, s["name"], version)
    res = {"scenario": s["name"], "version": version, "ok": True, "shots": {}}
    if not os.path.isdir(out):
        return dict(res, ok=False, why="not run")
    if not os.path.isdir(base):
        # the reference never ran it (a scenario newer than the reference, or a version it wasn't run on): nothing
        # to compare with, said as a skip and counted apart from those compared, never as a pass or a failure. A
        # reference folder with no result or a capture missing still fails (below)
        why = "no reference: " + ("a new scenario" if s.get("new") else
                                  "the reference never ran it" if not os.path.isdir(os.path.dirname(base)) else
                                  f"the reference never ran it on {version}")
        return dict(res, skipped=True, noref=True, why=why)
    results = {}
    for side, d in (("reference", base), ("this", out)):
        try:
            r = json.load(open(os.path.join(d, "result.json")))
        except (OSError, ValueError):
            r = {"ok": False, "why": "no result.json"}
        if not r.get("ok"):
            return dict(res, ok=False, why=f"the {side} run failed: {r.get('why')}")
        results[side] = r
    if results["this"].get("skipped"):  # (nothing to compare: said as a skip, never as a pass)
        return dict(res, skipped=True, why=f"this run was skipped: {results['this'].get('why')}")
    if results["reference"].get("skipped"):
        return dict(res, ok=False, why=f"the reference was skipped: {results['reference'].get('why')}")
    if s.get("fingerprint") and not os.path.exists(os.path.join(base, "fingerprint.txt")):
        return dict(res, ok=False, why="no reference fingerprint")
    opts = s.get("compare", {})
    os.makedirs(os.path.join(out, "diff"), exist_ok=True)
    # the captures: a game's in shots/, an online scenario's players' in <role>/shots/ (each compared with the same
    # role's), named by their path under the run folder ("guest/shots/x.png")
    dirs = ["shots"] if "online" not in s else sorted(
        {os.path.join(os.path.basename(os.path.dirname(d)), "shots") for root in (base, out)
         for d in glob.glob(os.path.join(root, "*", "shots")) if os.path.isdir(d)})

    def shots_in(root):
        return {os.path.relpath(f, root).replace(os.sep, "/") for d in dirs
                for f in glob.glob(os.path.join(root, d, "*.png"))}
    theirs, mine_all = shots_in(base), shots_in(out)

    def key(name):  # (a game's own captures by their file name, as before; a player's as role/x.png)
        return name[len("shots/"):] if name.startswith("shots/") else name.replace("/shots/", "/")
    for name in sorted(theirs):
        mine = os.path.join(out, name)
        if name not in mine_all:
            res["shots"][key(name)] = {"ok": False, "why": "missing"}
        else:
            res["shots"][key(name)] = image_diff(os.path.join(base, name), mine,
                                                 os.path.join(out, "diff", key(name).replace("/", "__")),
                                                 opts.get("tolerance", 8), opts.get("threshold", 0.002))
        res["ok"] &= res["shots"][key(name)]["ok"]
    for name in sorted(mine_all - theirs):
        # a capture the reference hasn't: compared with nothing, so no pass, unless the scenario is marked
        # "new": true (its first reference is being made) (a reference whose captures broke passed everything)
        res["shots"][key(name)] = {"ok": bool(s.get("new")), "why": "no reference" +
                                   (" (a new scenario)" if s.get("new") else "")}
        res["ok"] &= bool(s.get("new"))
    if s.get("fingerprint") and not os.path.exists(os.path.join(out, "fingerprint.txt")):
        res["ok"] = False
        res["fingerprint"] = {"ok": False, "why": "missing"}
    fa, fb = os.path.join(base, "fingerprint.txt"), os.path.join(out, "fingerprint.txt")
    if os.path.exists(fa):
        if not os.path.exists(fb):
            res["fingerprint"] = {"ok": False, "why": "missing"}
        else:
            la, lb = open(fa).read().splitlines(), open(fb).read().splitlines()
            first = next((i for i, (x, y) in enumerate(zip(la, lb)) if x.split()[:2] != y.split()[:2]), None)
            # a run that ends a frame or two sooner or later (how a build exits) is not a difference in play
            if first is None and abs(len(la) - len(lb)) > opts.get("fingerprint_slack", 2):
                first = min(len(la), len(lb))
            res["fingerprint"] = {"ok": first is None, "frames": len(lb), "reference_frames": len(la)}
            if first is not None:
                res["fingerprint"]["first_difference"] = {"line": first + 1,
                                                          "reference": la[first] if first < len(la) else None,
                                                          "this": lb[first] if first < len(lb) else None}
        res["ok"] &= res["fingerprint"]["ok"]
    json.dump(res, open(os.path.join(out, "compare.json"), "w"), indent=1)
    return res


def contact_sheet(run, cols=4, scale=2):
    """Every capture of a run, halved, in rows of cols (sheet_NN.png, 16 a sheet; sheets.txt says which is which)."""
    shots = sorted(glob.glob(os.path.join(OUT_ROOT, run, "*", "*", "shots", "*.png")))
    tw, th = 640 // scale, 480 // scale
    per = cols * 4
    index = []
    for n in range(0, len(shots), per):
        part = shots[n:n + per]
        rows = (len(part) + cols - 1) // cols
        W, H = cols * tw, rows * th
        img = bytearray(W * H * 4)
        for k, path in enumerate(part):
            w, h, px = png_read(path)
            ox, oy = (k % cols) * tw, (k // cols) * th
            sx = max(1, w // tw)
            sy = max(1, h // th)
            for y in range(min(th, h // sy)):
                src = (y * sy) * w * 4
                dst = ((oy + y) * W + ox) * 4
                for x in range(min(tw, w // sx)):
                    s = src + x * sx * 4
                    img[dst + x * 4:dst + x * 4 + 4] = px[s:s + 4]
            index.append(f"sheet_{n // per:02d} #{k}: {os.path.relpath(path, os.path.join(OUT_ROOT, run))}")
        png_write(os.path.join(OUT_ROOT, run, f"sheet_{n // per:02d}.png"), W, H, img)
    open(os.path.join(OUT_ROOT, run, "sheets.txt"), "w").write("\n".join(index) + "\n")
    print("\n".join(index))


def wanted_versions(a):
    """--versions, checked: a name that is no version (US, pal) gave no runs and a pass of 0 of 0"""
    want = [v.strip() for v in a.versions.split(",") if v.strip()] if a.versions else list(VERSIONS)
    bad = [v for v in want if v not in VERSIONS]
    if bad or not want:
        sys.exit(f"testpass: --versions {a.versions!r}: {', '.join(bad) or 'none'} is no version "
                 f"(one or more of {','.join(VERSIONS)})")
    return want


def versions_of(s, a):
    return [v for v in wanted_versions(a) if v in s.get("versions", list(VERSIONS))]


def compare_notes(cmp):
    """the compare's own count: how many were compared with a reference at all (a skip for "no reference" is no
    comparison), and a failure when none was: a compare of nothing is no pass. (notes, failed)"""
    noref = sum(1 for r in cmp if r.get("noref"))
    compared = sum(1 for r in cmp if not r.get("skipped"))
    notes = [f"{compared} of {len(cmp)} compared with the reference; {noref} the reference never ran (skipped)"]
    if cmp and compared == 0:
        notes.append("nothing was compared: a failure")
    return notes, bool(cmp) and compared == 0


def manifest_path(run):
    return os.path.join(OUT_ROOT, run, "jobs.json")


def manifest_merge(old, jobs, rows, chosen, existing, part):
    """jobs.json's jobs and failed_unrun after this part: the old ones, with this part's jobs (its stamp) and rows.
    The broken-file rows are a whole-tree check made again by every part, so only this part's stand (a file fixed
    since is no longer a failure); an old unknown-version row stays only for a scenario this part didn't select
    (one it did is judged again); a job or row of a scenario no file names any more (renamed, deleted) goes."""
    listed = {(j["scenario"], j["version"]): j for j in old.get("jobs", []) if j["scenario"] in existing}
    for name, v in jobs:
        listed[(name, v)] = {"scenario": name, "version": v, "part": part}
    fixed = {(r["scenario"], r["version"]): r for r in old.get("failed_unrun", [])
             if r["version"] != "-" and r["scenario"] in existing and r["scenario"] not in chosen}
    fixed.update({(r["scenario"], r["version"]): r for r in rows})
    return sorted(listed.values(), key=lambda j: (j["scenario"], j["version"])), list(fixed.values())


def manifest_merge_problems():
    """testpass.py lint's check of manifest_merge on made-up parts: [] when right"""
    old = {"jobs": [{"scenario": "a", "version": "us", "part": "p1"}, {"scenario": "gone", "version": "us",
                                                                        "part": "p1"}],
           "failed_unrun": [{"scenario": "b", "version": "-", "ok": False, "why": "does not parse"},
                            {"scenario": "c", "version": "xx", "ok": False, "why": "unknown version 'xx'"},
                            {"scenario": "d", "version": "yy", "ok": False, "why": "unknown version 'yy'"}]}
    jobs, failed = manifest_merge(old, [("b", "us"), ("c", "us")], [], {"b", "c"}, {"a", "b", "c", "d"}, "p2")
    problems = []
    if [(j["scenario"], j["part"]) for j in jobs] != [("a", "p1"), ("b", "p2"), ("c", "p2")]:
        problems.append(f"manifest_merge: jobs {jobs}")
    if [(r["scenario"], r["version"]) for r in failed] != [("d", "yy")]:
        problems.append(f"manifest_merge: failed_unrun {failed} (a fixed file or version must clear its row)")
    return problems


def write_manifest(a, jobs, rows, chosen=(), existing=None):
    """<run>/jobs.json, before any job starts: every scenario and version this run part selected, each with the
    part's stamp (its result.json gets the same one), and the rows that fail without running (broken files,
    unknown versions). A run made in parts (the same --run again) adds to it: a job rerun takes the new stamp
    (manifest_merge says what an earlier part's entries become)."""
    path = manifest_path(a.run)
    try:
        m = json.load(open(path, encoding="utf-8"))
    except (OSError, ValueError):
        m = {}
    if existing is None:
        existing = {j["scenario"] for j in m.get("jobs", [])} | {r["scenario"] for r in m.get("failed_unrun", [])}
    listed, fixed = manifest_merge(m, [(s["name"], v) for s, v in jobs], rows, set(chosen), set(existing), a.part)
    m = {"jobs": listed, "failed_unrun": fixed, "parts": m.get("parts", []) + [a.part]}
    tmp = path + ".tmp"
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(m, f, indent=1)
    os.replace(tmp, path)


def golden_after_run(run, names, strict=False):
    """golden.py compare over this run's rows: SAME (auto-pass), CHANGED (sheet + heatmap, and a contact sheet of
    the changed ones only), NEW, MISSING into <run>/golden_summary.txt; True when strict and anything changed"""
    rows_file = os.path.join(OUT_ROOT, run, "golden_rows.txt")  # (a wave's names past the command line's limit)
    with open(rows_file, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(names) + "\n")
    cmd = [sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), "golden.py"), "compare",
           os.path.join(OUT_ROOT, run), "--quiet", "--rows-file", rows_file]
    r = subprocess.run(cmd, capture_output=True, text=True)
    print((r.stdout or "").strip() or f"golden compare: failed ({(r.stderr or '').strip()[-300:]})", flush=True)
    try:
        counts = json.load(open(os.path.join(OUT_ROOT, run, "golden_summary.json"), encoding="utf-8"))["counts"]
    except (OSError, ValueError, KeyError):
        return strict
    return strict and bool(counts.get("changed") or counts.get("missing"))


def summary_rows(run):
    """the run's rows from its results, as its jobs.json lists them: a job with no result.json (not run, the runner
    killed, or still going) and one whose result is an older run's (another stamp) are failures; a result that no
    listed job made is left out, and said. Without a jobs.json (a run older than it), every result.json, and a note
    that jobs not run can't be told. (rows, notes)"""
    found = {}
    for p in sorted(glob.glob(os.path.join(OUT_ROOT, run, "*", "*", "result.json"))):
        try:
            r = json.load(open(p))
        except (OSError, ValueError) as e:
            parts = os.path.normpath(p).split(os.sep)
            r = {"scenario": parts[-3], "version": parts[-2], "ok": False, "why": f"result.json unreadable: {e!r}"}
        found[(r.get("scenario"), r.get("version"))] = r
    try:
        m = json.load(open(manifest_path(run), encoding="utf-8"))
    except OSError:
        return list(found.values()), ["(no jobs.json: a run made before it; a job that never ran or was cut off "
                                      "is missing here, not failed)"]
    except ValueError as e:
        return [{"scenario": "jobs.json", "version": "-", "ok": False, "why": f"unreadable: {e!r}"}], []
    rows = list(m.get("failed_unrun", []))
    for j in m.get("jobs", []):
        r = found.pop((j["scenario"], j["version"]), None)
        if r is None:
            rows.append(dict(j, ok=False, why="no result (not run, or the run was cut off or is still going)"))
        elif r.get("part") != j.get("part"):
            rows.append(dict(j, ok=False, why=f"stale result: from an earlier run ({r.get('part')}); this one "
                                              f"never finished it"))
        else:
            rows.append(r)
    notes = [f"({len(found)} result(s) no job of this run made, left out: "
             + ", ".join(f"{k[0]} {k[1]}" for k in sorted(found, key=str)[:10])
             + (" ..." if len(found) > 10 else "") + ")"] if found else []
    return rows, notes


def report(title, rows, path, notes=()):
    lines = [f"# {title}", ""]
    bad = [r for r in rows if not r["ok"]]
    skipped = [r for r in rows if r["ok"] and r.get("skipped")]
    xfail = [r for r in rows if r["ok"] and r.get("xfail")]
    xpass = [r for r in rows if r["ok"] and r.get("xpass")]
    lines.append(f"{len(rows) - len(bad) - len(skipped) - len(xfail)} of {len(rows)} passed"
                 + (f", {len(skipped)} skipped" if skipped else "")
                 + (f", {len(xfail)} failed as expected" if xfail else "")
                 + (f", {len(xpass)} expected to fail passed (drop their expected_fail)" if xpass else "")
                 + (f", {len(bad)} failed" if bad else "")
                 + ("" if rows else " (nothing was run: a failure)"))
    lines += list(notes)
    for r in rows:
        mark = ("SKIP" if r.get("skipped") else "XFAIL" if r.get("xfail") else "XPASS" if r.get("xpass")
                else "PASS" if r["ok"] else "FAIL")
        extra = f" - {r['why']}" if r.get("skipped") else ""
        if r.get("xfail"):
            extra = f" - expected until {r.get('expected_fail')}: " + "; ".join(str(w) for w in r.get("why") or [])
        elif r.get("xpass"):
            extra = f" - passes now: {r.get('expected_fail')}'s fix is in; drop its expected_fail"
        if not r["ok"]:
            why = r.get("why")
            if why is None:
                parts = [f"{n}: {v.get('why') or str(v.get('fraction', ''))}" for n, v in r.get("shots", {}).items()
                         if not v["ok"]]
                if r.get("fingerprint") and not r["fingerprint"]["ok"]:
                    parts.append(f"fingerprint at line {r['fingerprint'].get('first_difference', {}).get('line')}")
                why = parts
            extra = " - " + ("; ".join(why) if isinstance(why, list) else why)
        lines.append(f"{mark} {r['scenario']} {r['version']}{extra}")
    text = "\n".join(lines) + "\n"
    open(path, "w").write(text)
    print(text, end="")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("list")
    r = sub.add_parser("run")
    r.add_argument("names", nargs="*", help="scenarios or groups (default: every scenario)")
    r.add_argument("--run", required=True, help="the run's name: local-docs/testpass/<run>/")
    r.add_argument("--tree", default=REPO, help="the checkout whose builds are run (default: this one)")
    r.add_argument("--versions", help="us,jp,eu (default: each scenario's)")
    r.add_argument("--backend", choices=["offscreen", "headless"], help="over each scenario's own")
    r.add_argument("--iso-dir", help="where the disc images are (default: <tree>/orig/<game id>/)")
    r.add_argument("--data-root", help="extracted discs as <root>/<game id>/files (older headless builds; "
                                       "default $TTYD_DATA_ROOT, <tree>/data, this checkout's data/)")
    r.add_argument("--jobs", type=int, default=4, help="runs at once (the game slot caps them too)")
    r.add_argument("--ref", help="then compare with this run")
    r.add_argument("--keep-user", action="store_true", help="keep each run's user folder")
    r.add_argument("--keep-clip", action="store_true", help="keep a clip's recorded pictures (<scenario>/<version>/clip)")
    r.add_argument("--timeout-scale", type=float, default=1.0)
    r.add_argument("--env", action="append", metavar="KEY=VALUE", help="game environment over the scenarios' own")
    r.add_argument("--set", action="append", metavar="KEY=VALUE", help="a setting over the scenarios' own")
    r.add_argument("--clean-frame", action="store_true",
                   help="TTYD_CLEAN_FRAME=1: nothing drawn over the picture that a README shot doesn't ask for")
    r.add_argument("--no-skips", action="store_true",
                   help="a skipped scenario fails the run (a full pre-release round: no ROM, reference or data left out)")
    r.add_argument("--ui-shots", action="store_true",
                   help="each named shot also with the ImGui layer: <name>_ui.png (the full settings page, the map "
                        "editor's panel); a scenario's \"ui_shots\": true does it for that one")
    r.add_argument("--real-relay", action="store_true",
                   help="play online scenarios with \"link\": \"real\" on the real relay (relay_bridge.py; its requests "
                        "are shared with players: without this they are skipped)")
    r.add_argument("--no-golden", action="store_true",
                   help="no automatic comparison of the captures with their approved goldens (golden.py compare)")
    r.add_argument("--golden-strict", action="store_true",
                   help="a CHANGED or MISSING still (against its golden) fails the run")
    r.add_argument("--real-budget", type=int, default=2000,
                   help="each real-relay scenario's hard budget of the relay's requests (default 2000)")
    c = sub.add_parser("compare")
    c.add_argument("run")
    c.add_argument("names", nargs="*")
    c.add_argument("--ref", required=True)
    c.add_argument("--versions")
    sh = sub.add_parser("sheet", help="contact sheets of a run's captures, for looking them over")
    sh.add_argument("run")
    sm = sub.add_parser("summary", help="report.txt again from every result in a run (runs made in parts)")
    sm.add_argument("run")
    sm.add_argument("--no-skips", action="store_true", help="a skipped scenario fails it too")
    wd = sub.add_parser("wide", help="captures checked for an effect still drawn at 4:3 in a widened frame "
                                     "(wide_check's numbers)")
    wd.add_argument("pngs", nargs="+")
    fl = sub.add_parser("flicker", help="a burst folder's flicker events (flicker_check's numbers); with --log, its "
                                        "lamp set churn and light state flicker lines too")
    fl.add_argument("dir")
    fl.add_argument("--log")
    fl.add_argument("--jump", type=float, default=8)
    fl.add_argument("--back", type=int, default=8)
    pc = sub.add_parser("pace", help="a burst folder's frame pacing (pace_check's numbers): each frame's change and "
                                     "the stretches of motion")
    pc.add_argument("dir")
    pc.add_argument("--box", type=float, nargs=4, default=(0, 0, 1, 1))
    pc.add_argument("--moving", type=float, default=0.3)
    st = sub.add_parser("stereo", help="one stereo capture's disparity numbers (stereo_check's)")
    st.add_argument("png")
    st.add_argument("layout", choices=sorted(STEREO_LAYOUTS))
    li = sub.add_parser("lint", help="every scenario (or those named) as written: it parses, its fields and versions "
                                     "are known, and it has a positive check")
    li.add_argument("names", nargs="*")
    li.add_argument("--transitions", action="store_true",
                    help="list the move, mode and menu scenarios that don't play through (held through the end, "
                         "control expected back), by group")
    li.add_argument("--strict-transitions", action="store_true", help="those fail lint (a warning by default)")
    li.add_argument("--waits", action="store_true",
                    help="list each bare fixed wait over 60 frames before a press or a shot (until the event it "
                         "stands in for, or '# dwell')")
    li.add_argument("--strict-waits", action="store_true",
                    help="those fail lint (a warning by default; a row with \"strict_waits\": true always fails)")
    li.add_argument("--rows-only", action="store_true",
                    help="the scenarios alone, no source or runner check: the exit is 0 exactly when every row "
                         "linted passes (a tests-only merge's gate)")
    li.add_argument("--changed-since", metavar="REF",
                    help="lint the scenario files added or changed since git REF (tests/port/testpass/*.json, the "
                         "working tree included; with the names, if any); implies --rows-only")
    rv = sub.add_parser("review", help="a row per GIF of a run (its clips) appended to the review queue")
    rv.add_argument("run", help="the run's name (local-docs/testpass/<run>) or its folder")
    rv.add_argument("--release", required=True, help="the release the features are in (0.6.0)")
    rv.add_argument("--queue", default=os.environ.get("PAPERCUT_REVIEW_QUEUE") or
                    os.path.join(REPO, "local-docs", "REVIEW_QUEUE.md"),
                    help="the queue file (default: one in the git-ignored output folder)")
    rv.add_argument("--versions", help="only these versions' GIFs (us,jp,eu)")
    gf = sub.add_parser("gif", help="a run's kept clips (run --keep-clip) made into GIFs again (another width, step)")
    gf.add_argument("run")
    gf.add_argument("names", nargs="*", help="scenarios (default: every one of the run with a clip kept)")
    gf.add_argument("--versions")
    gf.add_argument("--width", type=int)
    gf.add_argument("--max-mb", type=float)
    a = ap.parse_args()

    if a.cmd == "gif":
        by_name = {s["name"]: s for s in all_scenarios()}
        bad = 0
        for d in sorted(glob.glob(os.path.join(OUT_ROOT, a.run, "*", "*", "clip"))):
            out = os.path.dirname(d)
            name, version = os.path.basename(os.path.dirname(out)), os.path.basename(out)
            if (a.names and name not in a.names) or (a.versions and version not in a.versions.split(",")) or \
                    not by_name.get(name, {}).get("clip"):
                continue
            s = dict(by_name[name])
            s["clip"] = dict(s["clip"], **({"width": a.width} if a.width else {}),
                             **({"max_mb": a.max_mb} if a.max_mb else {}))
            res = {}
            why = clip_verdict(s, version, out, a.run, open(os.path.join(out, "log.txt"), encoding="utf-8",
                                                            errors="replace").read(), res, keep=True)
            bad += bool(why)
            print(f"{'FAIL' if why else 'ok  '} {name} {version} {json.dumps(res.get('clip'))}" +
                  (f" - {'; '.join(why)}" if why else ""))
        return 1 if bad else 0

    if a.cmd == "review":
        added = review_rows(a.run, a.release, a.queue, a.versions.split(",") if a.versions else None)
        for row in added:
            print(row)
        print(f"testpass review: {len(added)} row(s) added to {a.queue}")
        return 0

    if a.cmd == "wide":
        bad_any = False
        for p in a.pngs:
            summary, bad = wide_verdict(p, {})
            print(f"{'FAIL' if bad else 'ok  '} {os.path.basename(p)} {json.dumps(summary)}")
            bad_any = bad_any or bool(bad)
        return 1 if bad_any else 0

    if a.cmd == "pace":
        summary, why = pace_verdict(a.dir, {"box": a.box, "moving": a.moving, "max_jitter": 0.5, "max_still": 0.1})
        frames, diffs, _ = pace_numbers(a.dir, {"box": a.box, "moving": a.moving})
        print("".join("." if d < 0.05 else ("%d" % min(9, int(d)) if d >= 1 else "o") for d in diffs))
        print(json.dumps(summary, indent=1))
        for w in why:
            print(w)
        return 0
    if a.cmd == "flicker":
        text = open(a.log, encoding="utf-8", errors="replace").read() if a.log else ""
        summary, bad = flicker_verdict(a.dir, {"jump": a.jump, "back": a.back}, text)
        print(json.dumps(summary))
        for b in bad:
            print("  " + b)
        return 1 if bad else 0

    if a.cmd == "stereo":
        summary, bad = stereo_verdict(a.png, a.layout, {})
        print(json.dumps(summary))
        for b in bad:
            print("  " + b)
        return 1 if bad else 0

    if a.cmd == "sheet":
        contact_sheet(a.run)
        return 0
    if a.cmd == "summary":
        rows, notes = summary_rows(a.run)
        report(f"run {a.run} (every scenario and version in it)", rows, os.path.join(OUT_ROOT, a.run, "report.txt"),
               notes)
        return 1 if not rows or any(not r["ok"] for r in rows) or (a.no_skips and any(r.get("skipped") for r in rows)) \
            else 0

    if a.cmd == "lint":
        names = list(a.names)
        if a.changed_since:
            # (the files themselves, by path: pick() loads a path as it is; added or changed vs REF in the working
            # tree, and new untracked ones; a deleted row has nothing to lint)
            git = ["git", "-C", REPO]
            spec = ["--", "tests/port/testpass/*.json"]
            try:
                changed = subprocess.run(git + ["diff", "--name-only", "--diff-filter=AMR", a.changed_since] + spec,
                                         capture_output=True, text=True, check=True).stdout.split()
                changed += subprocess.run(git + ["ls-files", "--others", "--exclude-standard"] + spec,
                                          capture_output=True, text=True, check=True).stdout.split()
            except subprocess.CalledProcessError as e:
                sys.exit(f"testpass lint --changed-since {a.changed_since}: {e.stderr.strip()}")
            names += sorted({os.path.join(REPO, p) for p in changed if os.path.isfile(os.path.join(REPO, p))})
            if not names:
                print(f"testpass lint: no scenario changed since {a.changed_since}")
                print("testpass lint: 0 of 0 scenarios pass")
                return 0
        rows = lint(names, rows_only=a.rows_only or bool(a.changed_since))
        try:  # (the Archipelago table's scripts unchanged since it was generated: tools/port/ap_drift.py)
            import ap_drift
            drift = ap_drift.check()
        except Exception as e:  # (a broken check is said, never a silent pass)
            drift = [f"ap_drift.py failed: {e!r}"]
        if drift:
            rows.append({"scenario": "archipelago_targets", "ok": False, "why": drift})
        warned = [r for r in rows if r.get("warn")]
        if a.strict_transitions:
            for r in warned:
                r["ok"] = False
                r["why"] = (r.get("why") or []) + r["warn"]
        waited = [r for r in rows if r.get("waits")]
        if a.strict_waits:
            for r in waited:
                r["ok"] = False
                r["why"] = (r.get("why") or []) + r["waits"]
        elif a.waits:
            for r in waited:
                for w in r["waits"]:
                    print(f"WAIT {r['scenario']} - {w}")
        bad = [r for r in rows if not r["ok"]]
        for r in bad:
            print(f"FAIL {r['scenario']} - {'; '.join(r['why']) if isinstance(r['why'], list) else r['why']}")
        if a.transitions and not a.strict_transitions:
            by_group = {}
            every = {s["name"]: s for s in all_scenarios()}
            for r in warned:
                for g in sorted(set(every.get(r["scenario"], {}).get("groups", [])) & TRANSITION_GROUPS):
                    by_group.setdefault(g, []).append(r["scenario"])
            for g in sorted(by_group):
                tagged = [s for s in every.values() if g in s.get("groups", [])]
                print(f"WARN group {g}: {len(by_group[g])} of {len(tagged)} don't play through")
                for n in by_group[g]:
                    print(f"WARN   {n}")
        if warned and not a.strict_transitions:
            print(f"testpass lint: {len(warned)} move, mode or menu scenarios don't play through (a warning for now; "
                  "lint --transitions lists them)")
        if waited and not a.strict_waits:
            print(f"testpass lint: {sum(len(r['waits']) for r in waited)} bare fixed waits in {len(waited)} scenarios "
                  "stand before a press or a shot (a warning for now; lint --waits lists them)")
        print(f"testpass lint: {len(rows) - len(bad)} of {len(rows)} scenarios pass")
        return 1 if bad or not rows else 0

    if a.cmd == "list":
        for s in all_scenarios():
            print(f"{s['name']:28} [{','.join(s.get('groups', []))}] {','.join(s.get('versions', VERSIONS))}"
                  f" {s.get('backend', 'offscreen')}: {s.get('desc', '')}")
        return 0
    chosen = pick(a.names)
    if a.cmd == "run":
        # a scenario that starts from another's user folder (user_from) or texture dumps (texpack_from) brings that
        # one along, and its own
        by_name = {s["name"]: s for s in all_scenarios()}
        for s in chosen:
            dep = scenario_dep(s)
            if dep and dep in by_name and by_name[dep] not in chosen:
                chosen.append(by_name[dep])  # (appended: the loop reaches it and its own user_from too)
        a.tree = os.path.abspath(a.tree)
        # this run's own switches over the chosen scenarios' (media captures: tools/port/media/capture.py): --env,
        # --set, --clean-frame; a scenario's "clean_frame": true is the same as the last
        over_env = dict(kv.split("=", 1) for kv in (a.env or []))
        over_set = dict(kv.split("=", 1) for kv in (a.set or []))
        for s in chosen:
            if s.get("clean_frame") or a.clean_frame:
                s["env"] = {**s.get("env", {}), "TTYD_CLEAN_FRAME": "1"}
            if over_env:
                s["env"] = {**s.get("env", {}), **over_env}
            if over_set:
                s["settings"] = {**s.get("settings", {}), **over_set}
            if over_env.get("TTYD_USER_SHOT"):
                s.pop("shots", None)  # (a capture in flight would hold up the burst's frames)
        # (a scenario naming a version that is none, or a file that doesn't parse, is a failure, never left out)
        rows = broken_rows() + [{"scenario": s["name"], "version": v, "ok": False, "why": f"unknown version {v!r}"}
                                for s in chosen for v in s.get("versions", []) if v not in VERSIONS]
        jobs = [(s, v) for s in chosen for v in versions_of(s, a)]
        if not jobs:  # (a pass of "0 of 0" is no pass)
            print(f"testpass: nothing to run: no scenario of {a.names or 'all'} is for --versions {a.versions}",
                  file=sys.stderr)
            for r in rows:
                print(f"FAIL {r['scenario']} {r['version']} - {r['why']}")
            return 1
        os.makedirs(os.path.join(OUT_ROOT, a.run), exist_ok=True)
        # (this part's stamp, in jobs.json and every result.json it writes: summary tells its results from older ones)
        a.part = f"{time.strftime('%Y%m%d-%H%M%S')}-{os.getpid()}"
        existing = set(by_name) | {r["scenario"] for r in broken_rows()}
        write_manifest(a, jobs, rows, {s["name"] for s in chosen}, existing)
        lock = threading.Lock()
        # (those that start from another's user folder, user_from, after the one they start from: a chain is played
        # in as many phases as it is long)
        a.user_sources = {j[0]["user_from"] for j in jobs if j[0].get("user_from")}
        names = {s["name"]: s for s in chosen}

        def depth(s, seen=()):
            dep = scenario_dep(s)
            if not dep or dep not in names or dep in seen:
                return 0
            return 1 + depth(names[dep], seen + (s["name"],))
        phases = {}
        for j in jobs:
            phases.setdefault(depth(j[0]), []).append(j)
        for phase in (phases[d] for d in sorted(phases)):
            with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
                for res in pool.map(lambda j: run_one_safe(j[0], j[1], a), phase):
                    with lock:
                        mark = "FAIL" if not res["ok"] else "SKIP" if res.get("skipped") else "PASS"
                        print(f"{mark} {res['scenario']} {res['version']} "
                              f"({res.get('seconds', '-')} s){'' if res['ok'] else ' - ' + str(res.get('why'))}",
                              flush=True)
                    rows.append(res)
        report(f"run {a.run}", rows, os.path.join(OUT_ROOT, a.run, "report.txt"))
        failed = any(not r["ok"] for r in rows) or (a.no_skips and any(r.get("skipped") for r in rows))
        if not a.no_golden:  # every capture against its approved golden before any judge looks (golden.py)
            failed |= golden_after_run(a.run, sorted({j[0]["name"] for j in jobs}), a.golden_strict)
        if a.ref:
            cmp = [compare_one(s, v, a.run, a.ref) for s, v in jobs]
            notes, none = compare_notes(cmp)
            report(f"{a.run} against {a.ref}", cmp,
                   os.path.join(OUT_ROOT, a.run, f"compare_{os.path.basename(os.path.normpath(a.ref))}.txt"), notes)
            failed |= none or any(not r["ok"] for r in cmp)
        return 1 if failed else 0
    if a.cmd == "compare":
        a.backend = None
        # (every scenario and version asked for: one this run hasn't is a "not run" row, not left out)
        jobs = [(s, v) for s in chosen for v in versions_of(s, a)]
        compared = [compare_one(s, v, a.run, a.ref) for s, v in jobs]
        notes, none = compare_notes(compared)
        cmp = broken_rows() + compared
        report(f"{a.run} against {a.ref}", cmp,
               os.path.join(OUT_ROOT, a.run, f"compare_{os.path.basename(os.path.normpath(a.ref))}.txt"), notes)
        return 1 if not cmp or none or any(not r["ok"] for r in cmp) else 0


if __name__ == "__main__":
    sys.exit(main())
