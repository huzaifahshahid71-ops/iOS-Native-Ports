#ifndef PORT_DISCOVER_H
#define PORT_DISCOVER_H
/* Finding features ("Discoverability is a huge gap all over for everything"; an audit of
 * every feature). One registry of Paper Cut's features a player could miss, and one way
 * of telling them (port/src/common/discover_pc.c):
 *
 *  - The ready notice: when a feature becomes usable (a game linked, a story point, its switch on), one line in
 *    the game's own window at the top of the picture, by the screen and its safe area alone (PORT_UI_FIXED: never
 *    moved for touch controls), says what it is and where it is. Once per feature, ever. It waits for a quiet
 *    moment (the field, Mario's controls his, no scene, message, menu, tip or What's new, held so for a second and
 *    a half) and stays waiting, saved, until it is shown: a scene never eats it. Several ready at once (a disc
 *    linked) make one line ("3 new things to try...."), never a stack. Not online, not in a replay, not in tests
 *    ($TTYD_FAST or $TTYD_MAP, as What's new) unless $TTYD_DISCOVER=1 ($TTYD_DISCOVER=0: never). Off: Settings > General > Tips,
 *    "Feature notices" (discover_notices).
 *  - Things to try (port/settings/features/discover.cpp): a page of the Start menu's Settings tab (General) with
 *    every feature ready and not yet looked at, each with its line and Show me (A, a click or a tap: the Start
 *    menu goes to its row), then the ones not ready yet with what they need.
 *
 * Its state (ready, told, looked at, used) is its own file, discover.txt in the user folder, not settings.txt:
 * replays, presets and the online host's settings never carry it.
 *
 * A feature says it is ready with portDiscoverReady(id) (or the registry's poll asks it: portDiscoverPoll), and
 * that it was used with portDiscoverUsed(id). Tests: $TTYD_DISCOVER_READY="id,id@frames,..." marks features ready
 * (each at its frame of the field, default 1); every step is logged as "[discover] ...". */
#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortDiscoverInfo {
    const char* id;
    const char* line;  /* English (a portTr key): what it is and where, one sentence: the notice and the page's note */
    const char* tab;   /* Show me: the Start menu's Settings page (its English name), and the row's label there */
    const char* label; /* (or "Panel/Row": a row of that named panel, Modes shown's switches; shown as Row) */
    const char* needs; /* English: what it waits for, while it isn't ready ("Needs ... linked."), or NULL */
    const char* key;   /* its own setting, off by default: on (nonzero) counts as used; NULL none */
} PortDiscoverInfo;

int portDiscoverCount(void);
const PortDiscoverInfo* portDiscoverAt(int i);
int portDiscoverFind(const char* id); /* its index, or -1 */

/* the feature id can be used now: its notice waits for a quiet moment (once ever) and it joins Things to try */
void portDiscoverReady(const char* id);
/* the player used it (or turned it on from its row): it leaves Things to try */
void portDiscoverUsed(const char* id);
/* Show me was chosen on it (the page shows it as seen, after the new ones) */
void portDiscoverLooked(const char* id);
int portDiscoverIsReady(int i);
int portDiscoverIsUsed(int i);
int portDiscoverIsLooked(int i);
/* how many are ready and not yet looked at or used (the Journal's hint names Things to try while there are any) */
int portDiscoverNewCount(void);
/* "Show these again": every feature's told, looked and used marks cleared (ready kept) */
void portDiscoverReset(void);

/* each game frame (makeKey, src/system.c; both backends): the ready ones' notice, at a quiet moment */
void portDiscoverFrame(void);
/* the notice is up now */
int portDiscoverShowing(void);

/* The rest of the game's notices up now (a tip, the settings notice, What's new, a recap, a results screen):
 * the Aurora build's (tips_aurora.c); the headless build has none (0). */
int portDiscoverOthersUp(void);
/* Asked now and then (about every second) by the frame: each feature whose own check says it is ready
 * (a game linked...): the Aurora build's (port/settings/features/discover.cpp); the headless build's none. */
void portDiscoverPoll(void);

#ifdef __cplusplus
}
#endif

#endif
