#ifndef PORT_REMAKE_TRACKS_H
#define PORT_REMAKE_TRACKS_H

/* Which of the Switch remake's tracks plays for each of the game's (docs/REMAKE_MUSIC.md), by the remake's own file
 * names (its extracted music's, each kept as its key: port/remake_names.h) and the game's BGM names: our map, not
 * the remake's data. Track titles are not in it: they are read at run time from the player's own remake files (its Sound
 * Gallery's table and text) through the source given to portRemakeTrackSetTitleSource; with none, no titles.
 * port/src/common/remake_tracks_pc.c.
 *
 * - A file named as the remake names it (as in its sound/stream folder) or after a title as the player's remake
 *   files give it ("<title>.ogg", "047 <title>.flac": case, spaces, punctuation and a leading number don't matter)
 *   plays where the map says, in the music folder (Your music) and in the remake's folder alike.
 * - Some of the game's tracks play a different remake track by area: the usual battles' music is the remake's
 *   chapter battle theme (BGM_ZAKO_BATTLE1 in Petal Meadows: chapter 1's).
 * - Only what is sure is mapped. A track whose match isn't sure is left to the game (and listed in the doc), and
 *   the remake's own tracks with no place in this game (Think variants...) are listed for the jukebox.
 * Pure C, no game state: tests build it alone. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortRemakeTrack {
    const char* bgm;   /* the game's track (BGM_STG1_NOK1), or NULL: the remake's own, with no place here */
    const char* title; /* the remake's track title as the player's files give it, or NULL (none read, or not sure) */
    const char* areas; /* NULL: everywhere; else areas (a room name's first three letters) or rooms
                          ("las_09"), comma-separated ("hei,tik,las_09"): only there */
    const char* file;  /* the remake's own file name for it, without "_opus" and the extension, as its key (its name:
                          rtNameOf), or NULL */
} PortRemakeTrack;

int portRemakeTrackCount(void);
const PortRemakeTrack* portRemakeTrackAt(int i);

/* A name as titles are compared: lower-case letters and digits only, a leading track number left out
 * ("047 Field - Area 1" -> "fieldarea1") */
void portRemakeTitleKey(const char* name, char* out, size_t size);

/* Where titles come from: the title of the remake's file `file` (its name without "_opus" and the extension) as the
 * player's remake files give it, or NULL. Setting a source (again, or NULL) drops the titles read before; they are
 * read on the next ask */
typedef const char* (*PortRemakeTitleSource)(const char* file);
void portRemakeTrackSetTitleSource(PortRemakeTitleSource source);

/* The keys' names (port/remake_names.h rtNameOf; the game sets it): with none, or before the player's names are
 * known, a file matches a row by its name's hash */
typedef const char* (*PortRemakeNameOf)(const char* s);
void portRemakeTrackSetNameOf(PortRemakeNameOf nameOf);

/* The key of file (a key, or a plain name) with tail after it ("_opus", "_Think_opus") into out */
void portRemakeFileKeyTail(const char* file, const char* tail, char out[20]);

/* 1 if map (a room's name, "hei_01") is in areas ("hei,tik": its first three letters; "las_09": that room, or
 * longer starts of names); NULL areas: everywhere */
int portRemakeAreaHas(const char* areas, const char* map);

/* The remake's title for the game's track bgm in room map: areaOnly 1 only one for that area (NULL none), 0 only
 * the plain one (NULL none) */
const char* portRemakeTitleFor(const char* bgm, const char* map, int areaOnly);

/* The map's entry for the game's track bgm in room map (areaOnly as above), or NULL */
const PortRemakeTrack* portRemakeEntryFor(const char* bgm, const char* map, int areaOnly);

/* 1 if a file's name (without its extension) is entry t's: its remake file name (with or without "_opus"; or the
 * key of its whole name) or its title, as portRemakeTitleKey compares them */
int portRemakeNameIs(const PortRemakeTrack* t, const char* name);

/* A remake file's name as titles are compared: portRemakeTitleKey's, without its "_opus" ("BGM_X_Win_opus" ->
 * "bgmxwin") */
void portRemakeFileKey(const char* name, char* out, size_t size);

/* The map's first entry name is (portRemakeNameIs), or NULL */
const PortRemakeTrack* portRemakeTrackTitled(const char* name);

#ifdef __cplusplus
}
#endif

#endif
