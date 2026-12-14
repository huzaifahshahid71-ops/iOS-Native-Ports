#ifndef PORT_MUSIC_H
#define PORT_MUSIC_H

/* Music shuffle and the player's own music (Audio > Soundtrack, one choice
 * that sets the three settings below; port/src/common/music_pc.c,
 * port/settings/features/music.cpp). Both are
 * only what is heard: the game's own track still plays on its stream channel
 * (silenced while the player's file plays in its place), psbgm keeps the
 * track the game asked for, and the shuffle's choices come from a random
 * source of its own, never ttyd_rand, so two games in lockstep stay the same
 * whatever each player hears.
 *
 * Music shuffle ("music_shuffle"): a room's field music is played as another
 * field track, its battle music as another battle track, chosen once per room;
 * event music, jingles and fanfares are left alone.
 * Your music ("custom_music", on by default): a file in the music folder in
 * the user folder named after a track (BGM_STG1_NOK1.ogg; music/tracks.txt
 * lists the names, written there the first time) plays in place of it, looped
 * (at its LOOPSTART/LOOPLENGTH or LOOPEND tags, or a WAV's sampler loop, else
 * the whole file), at the music volume. WAV always; OGG, MP3 and FLAC when
 * their decoders are in libs/audio_decoders (stb_vorbis.c, dr_mp3.h,
 * dr_flac.h; music_pc.c uses each one that is there).
 * "Shuffle includes your music" ("music_shuffle_custom"): the shuffle also
 * picks the music folder's files: ones named after a field or battle track
 * join that track's kind, any others the field tracks (in music/battle/, the
 * battle tracks). */
#ifdef __cplusplus
extern "C" {
#endif

/* pmario_sound.c psndBGMOn_f_d: BGM id is about to start on BGM channel ch;
 * returns the disc track to stream in its place (id itself unless Music
 * shuffle picked another). */
int portMusicPick(int id, int ch);
/* ... and, just before its SoundSSPlayCh, the track it streams: the next
 * stream to start plays the player's file for it when there is one. */
void portMusicNext(int id);
/* sound.c: stream channel chan starts (after any stop of what played there)
 * in mix category cat (port/audio_mix.h); returns the category for its voices:
 * PORT_MIX_SILENT when the player's file plays in its place. */
int portMusicStreamStart(int chan, int cat);
/* The Journal map's music (niceties_pc.c). portMusicPark, as a place's track replaces the room's: the room's file
 * (the one heard) is kept paused where it stops, not closed. portMusicParkTake(1), as the room's track is asked
 * back: the next stream start takes it back where it was when it is the same file (as Music carries on does the
 * game's own streams), and drops it otherwise; portMusicParkTake(0) drops it (a trip leaving with the map). */
void portMusicPark(void);
void portMusicParkTake(int take);
/* sound.c: stream channel chan stopped. */
void portMusicStreamStop(int chan);
/* sound.c, each frame: stream channel chan's volume (0-1) while it plays,
 * or -1 while it is paused (the file waits at its place). */
void portMusicStreamVolume(int chan, float volume);
/* sound.c, each frame once its header is read: whether the game's own stream on chan loops. A file
 * that plays once in place of a looping stream (the remake plays some scenes' music once) loops whole,
 * so the scene the game keeps running never falls silent. */
void portMusicStreamGameLoops(int chan, int loops);
/* sound.c, each frame before the volumes: the files follow a save-state load or
 * rewind. gPortMusicBound (sound.c, in the save-state data) names each channel's
 * binding; one that differs from what is bound now is opened again (from its
 * start) or stopped. What it opens is in gPortMusicBinding, in the state too: a
 * state however old brings its own file or song back (a list of recent ones
 * ran out after a few rooms, and the channel went quiet). */
void portMusicSync(void);
extern int gPortMusicBound[3];
typedef struct PortMusicBinding {
    int song;       /* a Paper Mario 64 song, or -1: path */
    int loop;
    char path[512];
    char name[64];
} PortMusicBinding;
extern PortMusicBinding gPortMusicBinding[3];
/* The mixer (portAudioMixExtra, audio thread): the player's files on top of
 * frames stereo frames at 32 kHz. The files above 32 kHz skip it when the
 * output is 48 kHz: hw_pc.c hands them the 48 kHz frames instead (music_pc.c
 * mix48 on salPcMix48Hook, port/audio_mix.h). */
void portMusicMix(short* out, unsigned frames);

/* seq_battleInit, after it asked for the battle's track (bgmName, NULL for
 * none): no fight is silent. With neither BGM channel playing (a name the
 * game's list hasn't, none at all), it logs "[music] battle with no music" and
 * plays TTYD's own battle theme on the battle's channel: the boss theme
 * (BGM_CHUBOSS_BATTLE1) for a fight that can't be fled, else the ordinary one
 * (BGM_ZAKO_BATTLE1). The field's music comes back as after any battle.
 * Fights the game keeps the field's music for (the Great Tree's time bomb, the
 * end after the last battle, Glitzville's) pass: that music plays. */
void portMusicBattleCheck(const char* bgmName, int battleFlags);

/* battle_seq_command.c BattleCommandDisplay, each frame the command ring or one of its lists is up (Mario's, or
 * the partner's: partner 1). A battle's music with a Think layer (the remake's) turns to it as the remake does: once
 * the menu has been up for BTL_CMD_CHANGE_TIME_MARIO/_PARTY ms, crossfading over BTL_BGM_CROSSFADE_TIME ms, and
 * back over the same crossfade when the menu goes (remake_music.h portRemakeMusicThinkTimes, read from the player's
 * files). Without those values: 2000 ms and 1000 ms, plainly chosen. Tests: $TTYD_MUSIC_THINK_MS "delay,fade" (ms)
 * over both. */
void portMusicBattleMenuUp(int partner);

/* pmario_sound.c psndMain, each frame: a soundtrack setting changed (Audio > Soundtrack, the area battle themes,
 * Link the remake / Paper Mario 64 / Super Paper Mario, the remake look's hold, the music folder's files), from the
 * settings page, a Start menu form or the launcher: each BGM channel still heard plays its track again from the new
 * source at once (a short fade), instead of at the next room. Fanfares play out; a held or fading one waits until it
 * is back. Sound only, as the rest: the game's track, volume, dip and start time stay. Logs "[music] soundtrack
 * changed: <track> on BGM channel <n> plays again from the new source". */
void portMusicFollowSettings(void);
/* pmario_sound.c: BGM channel idx (0, 1) started again on the track it plays, through psndBGMOn's own path (the
 * source picked anew), keeping its psbgm state but the stream; 1 if it did. */
int portPsndBgmRestart(int idx);

/* The settings page: the music folder, and the files in it again (count). */
const char* portMusicFolder(void);
int portMusicRescan(void);
/* The track a file plays for now on a stream channel (its file name), or NULL. */
const char* portMusicPlaying(void);
/* Where the file playing on a stream channel whose name has named in it is: 1 with ms (milliseconds into the part
 * playing) and intro (1 while its intro plays before it), 0 none playing. Any thread. */
int portMusicPlaceMs(const char* named, float* ms, int* intro);
/* Which of OGG, MP3, FLAC this build reads (bits 1, 2, 4; WAV always). */
int portMusicFormats(void);
/* The loop finder (port/settings/features/loop_finder.cpp; Experimental: lab "loop_finder"): a whole file decoded
 * (stereo, interleaved, malloc'd: the caller frees *pcm), at most maxFrames, with its own loop tags (0, 0: none):
 * 1, or 0 when it can't be read. Any thread. */
int portMusicDecodeAll(const char* path, short** pcm, unsigned* frames, int* rate, unsigned* loopStart,
                       unsigned* loopEnd, unsigned maxFrames);
/* The loop finder's loop for a file it was kept for (1, in the file's frames), over the file's own tags; NULL:
 * none (set once by the finder). Called as a file opens, on the audio thread. */
extern int (*gPortMusicLoopOverride)(const char* path, unsigned* loopStart, unsigned* loopEnd);

/* Tests: $TTYD_MUSIC_LOG=1 logs ("[music log] ...") every stream channel's bind, stop and volume step (with who set
 * it: pmario_sound.c's BGM mix, an SFX stream) and every file's loop seam with its sample positions;
 * $TTYD_REMAKE_MUSIC_DUMP=<folder> also writes each file's output around its first loop seams (2 s before to 2 s
 * after, at the file's own rate) as <folder>/<track>_seam<N>_<from>_<to>.wav, for tools/port/remake_music_check.py
 * to compare with its own decode of the same file. */
int portMusicLogOn(void);
/* sound.c's SoundSSSetVolCh: stream channel chan's volume set from -> to (0-127) by who (the caller's note, or
 * NULL: the last one portMusicLogWho gave) */
void portMusicLogVol(int chan, int from, int to);
void portMusicLogWho(const char* who);
/* Tests: $TTYD_SFX_LOG=1 logs each sound effect the game starts ("[sfx log] frame N: NAME, delay D ms"; the frame is
 * the music log's game frame), for tools/port/audio_oracle.py's onsets */
void portMusicSfxLog(const char* name, int delayMs);

/* A map change the port makes from the field (fast travel, a practice warp, a mode's, a special place's or online's
 * warp: seqdrv.c seqSetSeq, every SEQ_MAP_CHANGE but the game's own doors and falls): a room's music laid over its
 * held track on channel 1 (the Pianta Parlor's, a quiz's) goes out and the held track comes back, as the room's own
 * way out does; else it played on over every room after, the next room's music beside it */
void portMusicPortMapChange(void);
/* Tests ("where bgm"): the BGM channels heard now (a track on them, not fading out or held), their names joined
   into out; returns how many */
int portMusicBgmHeard(char* out, int size);

#ifdef __cplusplus
}
#endif

#endif
