#ifndef PORT_REMAKE_NAMES_H
#define PORT_REMAKE_NAMES_H
/* The remake's names, found on the player's device. The committed tables that pair the game's things with the
 * remake's (sounds, models, records, effects, clips, bones, text labels, script calls) keep no remake names: each
 * one is a one-way key, "#h" + the 64-bit FNV-1a of the name in hex (tools/port/remake_names.py writes them). Here
 * every identifier in the player's own remake files is hashed the same way and each key the tables hold becomes its
 * name again: built once (with the remake bridge, at the first launch with the remake linked) and kept in the user
 * folder (remake_names.tsv) until the remake files or the keys change. A key no name answers stays a key: every
 * lookup with it misses, as a row whose remake counterpart is gone would. */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* FNV-1a 64 of n bytes (the keys' hash) */
uint64_t rtNameHash(const char* s, size_t n);
/* 1 when s holds a key ("#h" + 16 hex digits) anywhere */
int rtNameHasKey(const char* s);
/* s with every key in it made the player's name again ("rec:#h..." -> "rec:<name>"); s itself when it holds no key
 * or the names are not known yet. The result is interned (it lives until exit; looked up by the text, so a buffer is fine); NULL stays NULL. */
const char* rtNameOf(const char* s);
/* 1 when the committed string (a key, a string holding keys, or a plain name) stands for name: each key is
 * checked against the part of name it hashes from, so this needs no names read (any time, any thread) */
int rtNameEq(const char* committed, const char* name);
/* 1 when name ends with what the committed string stands for ("::#h..." for a symbol's last part) */
int rtNameEndsWith(const char* name, const char* committed);
/* name's key ("#h" + 16 hex) in out: logs and rows name the remake's things by their keys */
const char* rtNameKey(const char* name, char out[20]);
/* 1 when name's first n bytes hash to key (a prefix the code tells the remake's names apart by; key "#p" +
 * 16 hex, the prefix's FNV-1a 64: tools/port/remake_names.py --prefix) */
int rtNamePrefixIs(const char* name, const char* key, size_t n);
/* a name a reader of the player's files met (script functions, model parts): it answers the keys too, from now on */
void rtNameSeen(const char* name, size_t n);
/* makes or reads the names (remake_names.tsv in userDir): the bridge build calls it on its thread; 1 when ready (a
 * second caller waits for the first one's scan) */
int rtNamesBuild(const char* userDir);
/* rtNamesBuild on a thread of its own (the launcher: its 2D art waits for the names); nothing when they are ready */
void rtNamesBuildAsync(const char* userDir);
/* reads remake_names.tsv from userDir when it is current (the game thread at start); 1 when ready */
int rtNamesLoad(const char* userDir);
/* 1 once the names are known (read from the user folder, or made by the first launch's scan) */
int rtNamesReady(void);
/* 1 while a scan for them runs (rtNamesBuildAsync's thread, or rtNamesBuild): a caller that needs them waits */
int rtNamesBusy(void);
/* how many keys the tables hold, and how many of them the player's files answered */
void rtNamesCount(int* keys, int* found);

#ifdef __cplusplus
}
#endif
#endif
