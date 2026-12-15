#ifndef PORT_MORE_MUSIC_H
#define PORT_MORE_MUSIC_H

/* More soundtracks (Settings > Audio > Soundtrack, "Other soundtracks": port/settings/features/more_music.cpp):
 * the music of another Paper Mario the player owns, from files they extracted from their own copy, in place of
 * the game's. Nothing of those games is in Paper Cut: the player puts the files in a folder of the music
 * folder (portMusicFolder()), one per game:
 *
 *   music/color_splash    Paper Mario: Color Splash (Wii U): its .bfstm streams
 *   music/origami_king    Paper Mario: The Origami King (Switch): its .bwav / .bfstm / .opus streams
 *   music/sticker_star    Paper Mario: Sticker Star (3DS): its .bcstm streams
 *
 * (Or any of them re-encoded as .ogg, .wav, .mp3 or .flac.) The folder's tracks.txt (written the first time it is
 * picked) pairs a game track with a file ("BGM_STG1_NOK1 = Town_01.bfstm"); a track left blank gets one of the
 * folder's files by its kind: one whose name says battle, boss, btl or fight (or in the folder's battle folder)
 * for a battle, any other for a place, the same file every time for the same track. Jingles, scenes and events
 * keep the game's unless tracks.txt names a file for them.
 *
 * The setting "more_music": 0 off, 1 Color Splash, 2 The Origami King, 3 Sticker Star. Experimental:
 * portLabOn("more_music"). TTYD_MORE_MUSIC=log lists the folder's files and pairs as it reads them. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The file the picked soundtrack plays for game track id (portBgmName) in map: its path and its name for the log.
   0: the game's own (off, no file for it, or a jingle left blank). */
int portMoreMusicFor(int id, const char* map, char* path, size_t pathSize, char* name, size_t nameSize);

/* The picked game's name ("Paper Mario: Color Splash"), or NULL when off */
const char* portMoreMusicGame(void);

/* The picked game's folder (made if missing, its tracks.txt written), or NULL when off */
const char* portMoreMusicFolder(void);

/* How many playable files the picked game's folder has (read again now) */
int portMoreMusicRescan(void);

/* Any of the three games' folders holds a playable file (looked at once a minute at most; Things to try) */
int portMoreMusicAnyFiles(void);

#ifdef __cplusplus
}
#endif

#endif
