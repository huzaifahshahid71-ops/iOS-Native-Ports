# The audio oracle

A way to prove the game's sound right without listening: `tools/port/audio_oracle.py` compares a headless run's
48 kHz mix with references built from each music file's own data, and fails a test row on what a listener would
hear wrong.

## What it needs

- A headless build and a row with `TTYD_AUDIO_WAV={out}/audio.wav`, `TTYD_AUDIO_RATE=48000` and
  `TTYD_MUSIC_LOG=1` (`TTYD_SFX_LOG=1` for sound effects).
- Python with numpy and scipy (Pillow for the pictures, ffmpeg on the PATH). testpass runs the oracle with
  `$PAPERCUT_AUDIO_PY`, default its own Python. A venv: `python -m venv V; V/Scripts/pip install numpy scipy pillow`.
- The player's own files for the sources tested, read in place: `$PAPERCUT_REMAKE_DIR`, `$PAPERCUT_SPM_DISC`,
  `$PAPERCUT_SS_DISC` (else a .3ds in a `paper-ss` folder beside the checkout), `$PAPERCUT_PM64_ROM`. Rows for a
  source that isn't there are skipped.
- References are decoded once and cached in `$PAPERCUT_AUDIO_REFS`, else the folder named on the first line of
  `papercut-audio-refs.txt` beside the checkout (refs on another drive for every caller), else `papercut-audio-refs`
  beside the checkout; outside the repo either way. Nothing of any game goes into the repo.

## References

| Source | Files | Loop points from | Decoder |
|---|---|---|---|
| Switch remake | `sound/stream/*.opus` | `sound/sound.bfsar` stream info | ffmpeg's libopus |
| Super Paper Mario | `sound/*.brstm` | the RSTM HEAD chunk | ffmpeg's brstm demuxer; a stream marked 44100 Hz is heard at 22050, as SPM's own BGM player sets it (its music is stored at twice its speed) |
| Sticker Star | `sound/stream/*.bcstm` inside the .3ds (the oracle's own NCSD/NCCH/RomFS reader) | the CSTM INFO block | ffmpeg's bfstm demuxer |
| Player's own music, other soundtracks' folders | WAV, OGG, FLAC, MP3, BFSTM | WAV `smpl`, `LOOPSTART`/`LOOPLENGTH`/`LOOPEND` tags, BFSTM INFO | ffmpeg |
| Paper Mario 64 | the ROM's BGM sequences | the composition's endless loop | the port's own player, rendered offline (`TTYD_PM64_LOUDNESS` + `TTYD_PM64_SONG_DUMP`): there is no second N64 synth, so PM64 references are not independent of the port. A tour row's renders are kept in the refs folder's `pm64/` for every other row |
| GameCube | the game's own streams | | no reference; the GameCube tour is the loudness anchor |

Every reference is resampled to 48 kHz with its loop scaled; the port's loop (from the log) must equal the file's
own. Across a seam the ideal is made as the port plays it: a file at another rate is spliced at its own rate (loop
end, then loop start: the decode at its own rate is cached beside the 48 kHz one) and only then resampled, one
continuous conversion; splicing the 48 kHz copy put the loop points between frames and joined two filter edges. A
decode that stops short of the file's loop end (ffmpeg drops a CSTM's last part-block) gets silence up to it, so the
loop wraps where the port's does; its seams are placed and counted but not judged. A 32 kHz run's audio (the
offscreen build's surround WAV) is brought to 48 kHz before anything is read. A PM64 song's seam is its render's own jump read straight through: a sequencer doesn't splice (the notes before the
jump ring on, and the jump lands on a tick, so its loops differ by a few frames). A PM64 reference is never folded at
a loop: the render, read straight through past its jumps, is the truth, and a place in it maps to the song's place
by pass (the jumps the dump recorded); a song held past its render's end is not judged there (noted once).

A remake file's stems (the town's layers, the shops') play with it at the same place, each at its own gain: each is
searched for as `<file> [stem i]`, and a stem found counts as its file found. Their names come from the log's
`its stem` lines and the file's letter family in its folder (a stem the port adds late, once the remake's sound
tables are read on a fresh user folder, is logged after the open: `its late stems`).

## Running it

```
audio_oracle.py check RUN_DIR [--spec JSON] [--anchor FILE] [--pm64-dump DIR]   one run (testpass does this)
audio_oracle.py seams remake|spm|ss [--md OUT]                                every file's own seam, offline
audio_oracle.py seams pm64 DUMP_DIR [--md OUT]                                PM64's rendered songs
audio_oracle.py anchor RUN_DIR                                                each tour track's LUFS
audio_oracle.py selftest RUN_DIR --out DIR [--spec JSON]                      faults put into a clean run's mix: each must fail as its kind
```

A row asks for it with `"audio_oracle": {...}`; any threshold below can be set there, and:
`seams_min` (seams that must be heard right), `expect` (`[{"track": regex, "file": regex}]`), `anchor`
(`"gc"`: the refs folder's `gc_anchor.json`, written by `aoracle_tour_gc`), `sfx` / `sfx_expect` / `sfx_ignore`,
`restart_ok` (a restart the game asked for is allowed), `other_sounds` (the mix has more than the music),
`music: false` (no music checks), `write_anchor`, `pm64_dump`, `sfx_baseline` (the GameCube row of the same scenario,
whose report says which effects an onset can show at all).

The report is `<run>/audio_oracle/report.json`. Every failing or borderline window also gets a PNG (reference and
game spectrograms side by side) and a 720p H.264 faststart MP4 of it with the game's sound, a short gap, then the
reference's, for listening on a phone.

## How it decides

The mix is cut into 1 s windows every 0.5 s. For each, the files the log says are heard are searched for
(normalised cross-correlation at 12 kHz: near where the last window put the file, else the whole file), refined at
48 kHz, their gain fitted by least squares and taken out; the search repeats on what is left, so a second copy of
the same file shows (a second place in a file counts only if, fitted with everything found, it takes 1.5 dB more of
the window: a correlation's side lobe beside another sound does not). From window to window each file's place must
move by the window's step, or back by its loop's length at its loop end; a far place that matches only a little
better than going on is the music repeating itself, and going on wins. Gaps and unexplained windows are only judged
where what the log says is heard holds all through the window, away from a heard file's loop seam and from the
game's own GameCube streams (the log's `plays the game's own stream` spans: the win jingle under a PM64 field).
Windows under `judge_db` are not placed (gaps are still checked there). A place must persist: a second copy needs
`twice_corr` and the next window holding it too; a jump needs the file to go on from its new place in a following
window where the file is still heard (else it is a misfit beside the next track, skipped). A place where the game's
own open put the file (its top, or the near-loop frame, played on) is allowed and noted. A window holding a file's
first frame can place it before that frame (its head, zero before), so a file opening mid-window fits.

| Check | Fails when | Default |
|---|---|---|
| twice | two copies of one file in a window, the second at least `twice_gain` of the first and matching at `twice_corr`, held into the next windows; or the log's `TWICE` | 0.2, 0.7 |
| restart / jump | a file's place moves by anything but the step or its loop (`cont_ms`) | 6 ms |
| seam | the loop lands off its loop start (`seam_pos_ms`); the mix around the seam is not the ideal splice (`seam_resid_db`, and `seam_resid_drop` worse than around it); a click: unexplained high frequencies at the seam within `click_db` of the ideal's own in the same 2.5 ms frame, that share `click_excess_db` over its level around (frame by frame: a loop start opening on a hit raises the residual with the music, and that is no click); the port's loop not the file's | 2 ms, 12 dB, 6 dB, -10 dB, 12 dB |
| stems | a stem the remake's table plays with the file under `stem_present` of the file's gain, or another member above `stem_absent` | 0.3, 0.12 |
| loudness | a track's integrated loudness (BS.1770) more than `lufs_tol` LU from the GameCube anchor of the same game track; the tracks' median more than `lufs_median_tol`. Against the anchor these are warnings (`warnings` in the report, `WARN` lines): the soundtracks' levels are a choice, not a fault. A level the row states itself still fails | 4 LU, 2 LU |
| duck | a remake duck (the log's `duck kinds`) bringing the music down by other than its rule's volume (`duck_tol_db`) | 3 dB |
| gap | a window under `gap_db` while the file's reference there is above `gap_ref_db` | -60, -40 dBFS |
| unexplained / track | the log says a file is heard but the mix matches none of it; a started file not what the mix plays; the row's `expect` | |
| clip | runs of 3+ samples at full scale beyond `clip_runs` | 0 |
| drift | a file's place against the mix's clock over a run (`drift_ppm`, `drift_ms`); the log's own clock moving between two of a file's clock lines (`log_drift_ms`) | 300 ppm, 30 ms, 50 ms |
| sfx | with `sfx_baseline`: an effect heard in the GameCube run of the same scenario and never here; without: logged effects with no onset (spectral flux) or 6 dB rise within -40..+90 ms, more than `sfx_missing_share` of them; either way one effect whose 15-250 ms self-correlation passes `sfx_double_corr` with no second event logged (heard twice). Where the run dumped the remake's waves, an effect with no onset is heard if its own wave, with the effects started near it fitted and taken out, matches the mix at `sfx_wave_corr` | 10 %, 0.7, 0.5 |
| muffle / squash | (with `"tone": true`) in each window at least `tone_level_db` loud, inside an unbroken stretch of the same files at a steady gain (no track change in the last 2 s, no duck, no seam): the mix against the placed files at their fitted gains, band by band. muffle: its highs (5 kHz to `tone_hi_hz`) more than `tone_hf_db` under the files' own, against its mids (0.5-2 kHz). squash: the files explain less than `tone_snr_db` of the mix (a limiter bending a loud chorus, a filter, a second copy). The report's `tone` lists each file's worst and median | -40 dBFS, 16 kHz, 3 dB, 20 dB |
| sfx_like | (with `"sfx_not_like": {"like": [names], "events": regex, "corr": 0.5}`) at each logged effect the regex names, none of the `like` effects' dumped remake waves is in the mix at `corr` (an attack that plays a jump). Each `like` wave, laid into a copy of the mix at its median-level 2 s at -25 dBFS, must be found there at `corr` (the check can hear it) | 0.5 |

A value within 75% of its limit is reported as borderline and drawn. `judge_db` (-45 dBFS) is the quietest window
placed. A reference silent in part of a search span scores 0 there (a correlation normalised by near-zero energy
blew up past 1).

The selftest puts each fault inside an unbroken run of one file (at least 14 s, 6 s clear either side): a fault over
a jingle or a track change proves nothing.

## The test hooks it uses

- `TTYD_MUSIC_TOUR=<first frame>,<hold>[,<from id>,<to id>[,<keep>]]` (it waits, up to a minute, while the remake's sound tables are still being made on a fresh user folder): every BGM track played in turn through the
  Jukebox (the Sound test's own play), each held `hold` frames; `TTYD_MUSIC_TOUR_MATCH` limits it to name prefixes.
- `TTYD_MUSIC_NEAR_LOOP=<seconds>`: each looping file opens that long before its loop end.
- The music log's `open`, `its loop`, `its file`, `near its loop`, `frame N is retrace R`, `duck kinds` lines, and
  `[audio] wav from frame R` (the retrace of the WAV's first sample).
- `TTYD_SFX_LOG=1`: `[sfx log] frame N: NAME, delay D ms (retrace R)` for each effect the game starts.
- `TTYD_PM64_SONG_DUMP=<dir>` with `TTYD_PM64_LOUDNESS=<s>`: each PM64 song rendered to `<dir>` with its loop jumps.
- The music log's `stream N plays the game's own stream` / `stopped: the game's own stream` (a GameCube stream under
  another soundtrack) and `its stem: <path>` (a remake file's stems, before its open line).
- `TTYD_REMAKE_SFX_DUMP=<dir>`: each remake effect's decoded wave written once as `<dir>/<key>.wav`, for
  ground-truthing an effect in the mix against its own wave.

The remake and PM64 effect rows name `sfx_baseline`: testpass plays them after that GameCube row (side by side its
report wasn't there yet and they found none).

## Coverage rows

`tools/port/gen_audio_oracle_rows.py` writes `tests/port/testpass/aoracle_*.json`: a seam tour per source (the remake,
SPM, Sticker Star and PM64 in four chunks of the BGM table; the remake's battle themes in each area), a scene row per
source (room changes, a fight with its intro, Think, win and the field back, the Start menu, a pause), a
soundtrack-switch row per source, the GameCube anchor tour and one GameCube sanity scene, and the common sound
effects (field and battle) with the GameCube's, the remake's and PM64's. The player's own music and the Color Splash
and Origami King folders use stand-in files made at test time (`gen_test_music_wav.py`: seeded notes over a seeded
noise bed, so every place in the file is unique to a correlation). Group: `audio_oracle`.
