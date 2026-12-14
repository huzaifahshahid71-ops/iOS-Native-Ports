# The remake's soundtrack

Paper Cut can play the music of the remake of The Thousand-Year Door in place of the GameCube game's, from music you have already extracted from **your own copy** of the remake.

## The legal line

- Paper Cut ships **no** music, sound or other data from the remake, and never downloads any.
- It never decrypts anything and never asks for, reads or handles keys of any kind.
- It reads only the files in a folder you pick, where they are, on your own device. Nothing is copied, uploaded or shared, and nothing in the folder is changed.
- This page and Paper Cut give no steps for dumping or extracting a game. Where Paper Cut asks for the folder, it says only "pick the folder with the extracted music".

## Linking it

1. Games and mods > Remake > **Link the remake**: *Pick the remake's folder...*. This is the folder you extracted from your own copy of the remake (the whole extracted tree is fine: folders up to seven levels down are read). A folder whose sound files are 1.0.0's and 1.0.1's but whose other files are another release's (a later update that changed text or scripts) still plays the remake's music and sounds; its scripts, models and maps stay unread. A folder with only the update's own files says so. Make sure you extract the **full base game** (or the merged base game + 1.0.1 update), **not** the 1.0.1 update alone — an update-only dump only contains the few changed files and is missing the soundtrack and other assets.
   - Windows, Linux and macOS: the system's folder picker.
   - Android: Android's own folder picker. Paper Cut keeps read access to that folder only.
   - iPhone and iPad: the document picker. Paper Cut keeps access to that folder for the next launch.
2. It then says what it found: how many music files, and how many of the game's tracks they match. In the game a notice in the game's own window says the same. The remake splits many tracks into parts (an intro, a battle menu's layer, a win, stems played together), so it has far more files than the tracks they match; *Tracks matched* counts the game's tracks, out of all of them: a few names in the game's own table have no music on the disc (they play nothing) and aren't counted, and a track the game has under two names counts with the one whose music it is. Folder and file names are found in any case.
3. *Remake soundtrack*: **Everywhere**, or **In about half the areas** (the game's own music in the rest), or Off. The same choices are on Audio > Soundtrack > **Soundtrack** (*The remake's*, *The remake's and the game's, by area*).

The same rows are on the Start menu's Settings tab (*Pick the remake's folder...*, Folder, Tracks matched, Remake soundtrack, Look again, Forget the folder), in the game's own windows, so a controller, the keyboard, the mouse or touch all work. Audio > Soundtrack > *Remake music* has the folder rows too.

If you have no folder picked, a folder named `remake_music` in Paper Cut's user folder is used when it is there.

[Your games](YOUR_GAMES.md) (Settings > Games and mods > Your games) has the same folder link with everything it
unlocks (the music, the models and maps, the 2D art), and says what is missing when a folder isn't the right one.

## What it reads

Paper Cut reads, from public format notes, with code of its own:

- **Opus in Nintendo's container** (`.lopus`, sometimes `.opus`): Nintendo's SDK container around Opus audio, decoded with the reference decoder from RFC 6716 (in `libs/opus_rfc6716`, under the BSD licence: see [THIRD_PARTY.md](THIRD_PARTY.md)).
- **BFSTM** (`.bfstm`): a stream file, either byte order, PCM8, PCM16 or DSP-ADPCM.
- **BWAV** (`.bwav`): a wave file, PCM16 or DSP-ADPCM.
- **BARS** (`.bars`): an archive of sounds; each of its BWAVs is a track of its own, named by the name in its AMTA. A BWAV there that holds only a stream's first seconds is left out; the whole stream in its own `.bwav` file plays instead.

- **WAV, OGG, FLAC and MP3** (`.wav`, `.ogg`, `.flac`, `.mp3`): a rip converted with the usual tools, read as the music folder's own files are (OGG, FLAC and MP3 when the build has their readers). The names are matched as the remake's are, with the original extension kept or not: `BGM_STG1_NOK1_opus.wav`, `BGM_STG1_NOK1_opus.opus.wav`, `BGM_STG1_NOK1.lopus.flac`. A `.opus` file that is Ogg Opus (a converter's, not the remake's container) isn't read: the folder check says so for that file.

The remake's own music is Opus in that container, one file per track, in its `sound/stream` folder; the BFSTM, BWAV and BARS readers are there for other releases and for files converted to them. The remake's second, "original sound" set (its remakes of the GameCube's tracks, `BGM_O_...` in `stream/BGM/O/`, which the remake swaps in for its own in its original-sound mode) and its sound-effect streams (`SE_...`, `..._opus_f.opus`) are left out: the game's own music already plays where that set would, so a rip of both sets counts only the remake's own. A file's or sound's loop comes from its own header; the remake's Opus files carry none: their loops are in the remake's sound archive, `sound/sound.bfsar` (see *Loops*), counted in 48 kHz samples from the first sample after the Opus pre-skip. Folders up to seven levels down are read, so a whole extracted tree, its `romfs`, its `sound` folder or the `stream` folder alone all work. Files of any other kind in the folder are left alone. Packed game files (`.nsp`, `.xci`, `.nca`) are never opened: the check only says they aren't what Paper Cut reads.

The folder check says plainly when the folder doesn't look right:

| What it says | Why |
|---|---|
| No folder picked. | Nothing picked yet. |
| That folder can't be read. Pick it again. | The folder is gone, or the system no longer lets Paper Cut read it. |
| No remake music in that folder. | No music files in it. |
| That folder has packed game files, which Paper Cut never opens. | Only packed files: pick the folder with the music already extracted. |
| The files in that folder aren't music Paper Cut can read. | Files with those names, but none it can play (another codec, cut short). |
| Music found, but none of it matches one of the game's tracks yet. | See *Which file plays where*. |

## Which file plays where

Each file is matched to the GameCube game's tracks (`BGM_STG1_NOK1` is Petalburg's, for example):

1. **`remake_tracks.txt`** in Paper Cut's user folder, when a line names the file: `BGM_STG1_NOK1 = <the file's name>`, optionally followed by the loop's start and end. `BGM_ZAKO_BATTLE1@hei,tik = <file>` plays it for that track only in those areas (a room name's first three letters); a room's whole name (`@las_09`) names that room only. The first line that fits wins. Paper Cut writes this file the first time it finds music, listing every track of the game with the file it matched, the matches by title, and at the end the files nothing matched yet, so you can change it.
2. Otherwise **Paper Cut's map**, by the remake's own file name (as its `sound/stream` folder names it) or by its track title: a file named after a track of the remake's Sound Gallery plays where the map puts it (below). Case, spaces, punctuation and a leading track number don't matter: `Battle - Chapter 1.bfstm`, `047 battle_chapter_1.bwav`.
3. Otherwise the **file's name**: a file named after the game's track plays for it. A `BGM_` in front, an `_opus` behind and `BTL` for `BATTLE` are allowed (`BGM_STG1_NOK1_opus.lopus` plays for `BGM_STG1_NOK1`).

The titles work in your own music folder too (Soundtrack *Your music*): music you converted yourself, named by the remake's titles, plays in the same places, the chapter battle themes by area included.

A track the game has under two names for the same music (the `BGM_M_...` copies of the places' tracks, a jingle two moments share) plays the same file as its other name when it has none of its own. Your own music (the music folder) still plays in place of a track it is named after.

### Paper Cut's map

Our map (`port/src/common/remake_tracks_pc.c`): our own pick of the remake's file for each of the game's tracks, by place and moment; the remake's file names are kept in it as keys (one-way hashes), matched against the player's own files on the device. Where a piece has parts by progress or party size (A/B/C... variants), the first part is mapped and the rest are in the jukebox:

- **The usual battles** (`BGM_ZAKO_BATTLE1`, and their win fanfares, `BGM_BATTLE_WIN1` and `WIN2`) by area, as the remake does: Battle - Chapter 1 in Rogueport's underground, Petal Meadows, Shhwonk Fortress and the Palace of Shadow; Chapter 2 in Boggly Woods and the Great Tree; Chapter 3 in Glitzville; Chapter 4 on Twilight Trail and in Creepy Steeple; Chapter 5 on Keelhaul Key and in the Pirate's Grotto; Chapter 6 at Riverside Station; Chapter 7 on the way to Fahr Outpost; The Moon on the moon and in the X-Naut Fortress; Extra in Hooktail Castle, the Pit of 100 Trials, Poshley Heights and the Palace's courtyard and tower. Elsewhere the game's own battle music plays.
- **Battles in parts**: a fight's remake music plays its `_Intro` first (`_Intro_Mario` after a first strike by Mario or a partner, `_Intro_Enemy` after the enemy's), its `_Think` layer while a battle menu is up (swapped in at the same place, faded across a moment), and after the fight its own `_Win` (each boss's) for the win fanfare.
- **Bosses**: Hooktail (Gloomtail in the Palace, Bonetail in the Pit), Magnus von Grapple (2.0 in the X-Naut Fortress), Lord Crump on Keelhaul Key, the Three Shadows, the Champ, Macho Grubba, Doopliss, Impostor Mario, Cortez, the Smorg, Grodus, Bowser (Bowser Butts In at Glitzville), the Shadow Queen (her first battle, her full glory and the final battle), the Atomic Boo, Dark Bones and the other mini-bosses, Level Up!.
- **Places**: Rogueport, Rogueport - Sublevel One, the Thousand-Year Door, the Pit's upper levels, Petal Meadows, Petalburg, Shhwonk Fortress, Hooktail Castle, Boggly Woods, the Great Tree, the Punies, Glitzville, the Glitz Pit and its Seven Wonders, Twilight Town, Twilight Trail, Creepy Steeple, Keelhaul Key, the Pirates' Cave, the Excess Express (day, evening, night), Riverside Station (platform, premises), Poshley Heights and Sanctum, Fahr Outpost, the moon, the X-Naut Fortress, the Palace of Shadow (parts 1 and 2, the depths), Bowser's castle and all his fields. The Pianta Parlor.
- **The title, the Grand Opening, the demos, the endings, the staff roll and the game over**; the get-item, badge, key-item, partner, Star Piece, Crystal Star and Glitz Pit fanfares, Merlon's and Chet Rippo's power-up and power-down, the mail, and the other short jingles the remake names plainly.
- **Scenes**: the lecture, the Thwomp quizzes and their thinking time (the "Again!" ones in the X-Naut Fortress), the danger themes (each chapter's where the remake has one), Ms. Mowz, the reunions, Professor Frankly, Flurrie, the Punies, Catch That Egg!, Grubba, Doopliss Drops In, the Excess Express's departure, Pennington, Flavio's log, the black chests, the Pirate King's ghost, Cortez, Magnus's entrance, Peach's experiment, the Shadow Queen's return, Chapter Clear!, the music box, Super Luigi, the waltz with TEC, Mario's house, the voices from afar.

Left to the game: the title sequence's digest, the file menu and Peach's disc-set jingle (no remake music file for them), the unused station theme and crisis jingle (the game never plays them), Zess T.'s cooking (six versions, by the dish) and the usual battles in Rogueport, Twilight Town and on the Excess Express. A line in `remake_tracks.txt` places any of them. The remake's own tracks with no place in this game (the Pit's lower levels, the bigger Puni parties...) are in the jukebox.

## Loops

A track loops at:

1. the file's own loop, when it has one (an Opus file's "context" chunk, a BFSTM's or BWAV's loop, a WAV's sampler loop, `LOOPSTART` with `LOOPLENGTH` or `LOOPEND` tags in an OGG or FLAC);
2. otherwise `remake_tracks.txt`'s loop points for it: `BGM_STG1_NOK1 = <file> 123456 2345678`, in samples at 48 kHz (or as times, `m:ss.s`);
3. otherwise a `.txtp` file of the same name beside it, the play-list text some players use for loop points (its `#I start end`);
4. otherwise the remake's own loop for it, from its sound archive (`sound/sound.bfsar`), as the remake plays it. It is found in the folder picked, its `romfs` or `sound` folder, or (but on Android, which only lets Paper Cut read the folder picked) a folder up to three above it; `sound.bfsar` copied beside the music works too. This is where nearly all the remake's loops are: with the `stream` folder alone picked on Android, pick the `sound` folder (or one above it) instead, or copy `sound.bfsar` in;
5. otherwise the whole file.

Each look at the folder logs one `[remake] scan:` line: how many music files, how many play for one of the game's tracks, how many are parts played with them (intros, battle menu layers, wins), how many are the remake's own with no place in this game, how many have names nothing matches, how many can't be read, and what was left out (sound effects, other files, packed game files), and one `[remake] music loops:` line saying whether the sound archive was found.

Some of the remake's music plays in layers (stems: several files started together, such as Rogueport's town theme and its underground's), with each piece's own volume and its ducking. Those come from the remake's sound data (`sound/data`), read from the folder picked, its `sound` folder, or the `sound` folder itself picked. With the `stream` folder alone, the music plays but each layered piece plays only its first part: Paper Cut says so on screen once (`[remake] music stems: none` in the log). Pick the `sound` folder or one above it instead.

Jingles and fanfares play once.

The remake's piece volumes, stems and ducking are cached in the user folder (`remake_sound_tables.txt`) only when the music's own table was read: a cache without stems (0.6.0 could write one before the remake's names were made) is made again, and Rogueport's street always plays its B stem with A, tables or not.

## Stems

A few pieces are several files that the remake plays together, one per group of instruments: Rogueport's theme is four stems, `_A` to `_D`, where `_A` is the lead line alone and goes silent for bars at a time. When a track's file is such a stem, Paper Cut plays it with its other stems, in step and at about one file's loudness. Files that stand on their own (a family's variants, whole mixes of the same music) play alone.

## The jukebox

With the soundtrack on and a folder set, the jukebox's track list (Settings > Audio > Soundtrack > **Tracks**, with Jukebox on) lists **the remake's tracks**: every music file found, with the game's track it plays for. Picking one plays it until the next room's music, as the jukebox's other tracks do. On the Start menu's Jukebox page, the *Remake track* row goes through them with left and right, and A plays one.

## Online

Only you hear it: the soundtrack is each player's own choice, never the host's.

## For testers

`tools/port/make_nx_opus_test.py` makes a tiny Opus file in that container from nothing (random CELT packets, no game audio and no encoder), and `tools/port/make_nx_audio_test.py` tiny BFSTM, BWAV and BARS files (a tone or random DSP-ADPCM frames), for the `remake_music_*` and `remake_link_*` scenarios in `tests/port/testpass`. `TTYD_REMAKE_PICK=<folder>` answers the folder picker in tests. `tools/port/remake_music_audit.py` (the `remake_music_audit` row) checks every remake music file against what the game mixes for it: `TTYD_REMAKE_MUSIC_AUDIT=<file>` has the game write each file's loop and the files mixed with it, and the tool compares that with the remake's own data read on its own (the Sound Gallery's groups in `sound/data/voice`, the loops in `sound.bfsar`). `tests/port/nx_audio_test.c` checks the readers sample by sample against files it makes in memory (build target `nx_audio_test`; give it file paths to read those too). The log lines start `[remake]`.
