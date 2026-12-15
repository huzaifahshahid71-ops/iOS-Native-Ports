#ifndef PORT_REMAKE_MOVIE_H
#define PORT_REMAKE_MOVIE_H

/* The Switch remake's movies (packet V1 of the remake work): the remake has six pre-rendered scenes in its
 * movie folder as VP9 video with Opus or Vorbis sound in WebM files, read from the player's own dump (the folder
 * linked for the remake, port/include/port/remake_music.h's portRemakeFolderFile) on the device, never shipped.
 * With the remake's look on (a look part chosen, the GameCube look not held: port/remake_toggle.h) and the file
 * in the dump, the game's scene plays the movie where the remake plays it; otherwise the GameCube scene, as ever.
 *
 *   opening                        the storybook prologue (dmo_00): in place of the desk, book and pictures; its
 *                                  sound track (music and book sounds) in place of BGM_DEMO1; the narration still
 *                                  the game's windows, each page's lines at the movie's page
 *   Flurrie's two                  her entrance (win_04 clouda_nakama): the door to the wink, then her rose
 *                                  petals over the room (the blue of the movie keyed out)
 *   TEC's two                      his last mail and his deletion (aji_17, peach_aji_314): on his screen
 *   TEC's third                    not played: a sheet of pieces for the remake's monitor model (no picture)
 *   ending                         the book closing on the last picture (aaa_00's epilogue, its end)
 *
 * The game's scripts run on underneath as ever (a movie only covers the picture, and adds its sound), so
 * whatever a scene gives or sets is given and set. A movie ends by itself, when its room changes (the opening's
 * A or Start to the title), and when "Skip any scene" starts skipping (port/scene_skip.h). The sound is mixed at
 * the music volume (the movies' tracks are scores); the picture is fitted to the frame, black around it.
 *
 * The player (port/src/aurora/remake_movie_aurora.c): the WebM read here (port/src/common/webm_pc.c), the VP9
 * frames decoded by libvpx (libs/libvpx, BSD), the Opus by the RFC 6716 decoder (libs/opus_rfc6716) and the
 * Vorbis by stb_vorbis (libs/audio_decoders), on a thread of its own; the frames are timed by the sound the mixer
 * has played (by the clock when the sound can't be used). Headless has none of it: the GameCube scenes play.
 *
 * Logs: "[movie] <name>: playing (WxH, N s)", "[movie] <name>: ended|skipped|stopped", "[movie] <name>: not in the
 * dump (the GameCube scene)". $TTYD_REMAKE_MOVIES=0 holds every movie off (the GameCube scenes). */

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_MOVIE_KEY_BLUE = 1, /* the movie's pure blue is see-through (Flurrie's petals over the room) */
    PORT_MOVIE_NO_BLACK = 2, /* no black around the picture (the room shows past its edges) */
    PORT_MOVIE_FADE_OUT = 4, /* the last half second fades to the room under it */
    PORT_MOVIE_HOLD = 8,     /* its last picture stays up after its end (no longer "playing") until it is
                                stopped or the room changes: a fade can close over it first (the ending) */
};

/* 1: name (the file's name without .webm) would play now: the remake's look on and the file in the dump. */
int portRemakeMovieAvailable(const char* name);
/* Starts name (another one playing is stopped): 1 started, 0 the GameCube scene (not available, or the file
 * couldn't be read: logged). */
int portRemakeMovieStart(const char* name, int flags);
/* 1 while a movie plays (from its start until it ends or is stopped). */
int portRemakeMoviePlaying(void);
/* The playing movie's time in milliseconds (-1 none). */
int portRemakeMovieTimeMs(void);
void portRemakeMovieStop(void);

/* marioStMain, each game frame: the frame shown chosen, the draw queued; the end, a room change and a scene
 * skip noticed. */
void portRemakeMovieFrame(void);
/* camDraw, once a drawn frame: 1 when this frame's movie picture covers the whole frame opaquely (black around
 * it, no blue keyed out, not fading out), so the cameras under the 2D one can be left undrawn (the opening's
 * storybook over gor_01); 0 from the frame it no longer does (ended, stopped, fading), the room drawn again. */
int portRemakeMovieCoversFrame(void);
/* The mixer (portAudioMixExtra, the audio thread): the movie's sound on top of frames stereo frames at 32 kHz. */
void portRemakeMovieMix(short* out, unsigned frames);

/* Event commands for the game's scripts (port/src/common/remake_movie_pc.c):
 * CALL(evt_port_movie_start, STRING(name), flags, LW(n)): LW(n) = 1 when the movie started, 0 when the GameCube
 *     scene plays instead.
 * CALL(evt_port_movie_wait): waits while a movie plays.
 * CALL(evt_port_movie_wait_ms, ms): waits until the movie is ms in (or has ended).
 * CALL(evt_port_movie_stop): stops it. */
struct EventEntry;
int evt_port_movie_start(struct EventEntry* event, int isFirstCall);
int evt_port_movie_wait(struct EventEntry* event, int isFirstCall);
int evt_port_movie_wait_ms(struct EventEntry* event, int isFirstCall);
int evt_port_movie_stop(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

#endif
