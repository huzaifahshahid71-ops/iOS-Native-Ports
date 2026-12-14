#ifndef PORT_PLACE_MUSIC_H
#define PORT_PLACE_MUSIC_H

/* Places' music (ballot #80; port/src/common/place_music_pc.c, the page port/settings/features/place_music.cpp):
 * with another game's soundtrack on (Audio > Soundtrack: Paper Mario 64's, Super Paper Mario's or the remake's),
 * each of the game's places (its field tracks, by area: Rogueport, Petalburg...) lists the track that soundtrack
 * plays there, and any one can be changed: another of that soundtrack's tracks, or the game's own track there.
 * A list can be copied as a code and pasted on another device (the same game's tracks there: a remake or Super
 * Paper Mario track by its name, a Paper Mario 64 song by its number).
 *
 * Kept beside the settings, never in a save: <user>/place_music.txt, a line a pick:
 *     <soundtrack> <the place's track> = <pick>     ("pm64 BGM_STG1_NOK1 = 0x13", "remake BGM_STG0_GOR1 = =")
 * the pick a Paper Mario 64 song's number, a remake or Super Paper Mario track's name, or "=" the game's own.
 * The soundtracks' own players ask for a place's track's pick first (pm64_music_pc.c, spm_pc.c,
 * remake_music_pc.c); a muffled copy (BGM_M_...) follows its place. Its switch: "place_music" (on by default):
 * off, every pick is kept but none is used. Logs "[places] ...". */

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_PLACE_MUSIC_PM64, PORT_PLACE_MUSIC_SPM, PORT_PLACE_MUSIC_REMAKE, PORT_PLACE_MUSIC_GAMES };
#define PORT_PLACE_MUSIC_NONE (-1) /* no pick: the soundtrack's own */
#define PORT_PLACE_MUSIC_GAME (-2) /* the game's own track there */

/* the places: the game's field tracks ("BGM_STG1_NOK1"), each with its area ("nok") and its number among its
 * area's (1 the first) */
int portPlaceMusicCount(void);
const char* portPlaceMusicTrack(int i);
const char* portPlaceMusicArea(int i);
int portPlaceMusicNumber(int i);
/* how many places share i's area */
int portPlaceMusicInArea(int i);

/* the pick for track (a place's, or its muffled copy) in game's soundtrack: NULL none (the soundtrack's own); ""
 * the game's own; else the pick's name (PM64: its song's number, "0x13"; the others: the track's name). */
const char* portPlaceMusicPicked(int game, const char* track);
/* Paper Mario 64's as a number: PORT_PLACE_MUSIC_NONE, PORT_PLACE_MUSIC_GAME or the song */
int portPlaceMusicPick(int game, const char* track);
/* a pick set (pick NULL: none, "" the game's own) and written to the file */
void portPlaceMusicSet(int game, const char* track, const char* pick);
/* every pick of game's soundtrack taken away */
void portPlaceMusicClear(int game);
/* how many places of game's have a pick */
int portPlaceMusicPicks(int game);
/* changes each time a pick does (the music follows it at once: music_pc.c's settings signature) */
unsigned portPlaceMusicSerial(void);

/* the soundtrack the page shows now (the one chosen in Audio > Soundtrack), or -1 (none of the three) */
int portPlaceMusicActive(void);
/* its short name ("pm64", "spm", "remake") */
const char* portPlaceMusicGameKey(int game);

/* The code: "PCPLACES1 <game> <track>=<pick>|..." (the track without its "BGM_"); length written, 0 none */
int portPlaceMusicCode(int game, char* out, int size);
/* a code read: its picks put in place of that soundtrack's (the rest of its places none); the count, -1 not a code */
int portPlaceMusicFromCode(const char* code, int* game);

#ifdef __cplusplus
}
#endif

#endif
