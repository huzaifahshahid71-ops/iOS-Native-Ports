#ifndef PORT_REMAKE_BRIDGE_H
#define PORT_REMAKE_BRIDGE_H
/* Remake bridge: the one place that answers "what is the remake's equivalent of this GameCube thing?" for every
 * remake area (rooms and their transform, map parts, MOBJ kinds, actors, anims, items, icons, effects, BGM, SE,
 * story flags, cameras, collision, text), with a confidence per answer and a coverage count per category.
 *
 * The table is remake_bridge.tsv, built on the player's machine (portRemakeBridgeBuild) from the committed layer
 * (remake_bridge_keys.inc: GameCube keys, use counts, our own hand rows; tools/port/gen_remake_bridge.py --keys) and
 * the remake's own tables read from the player's remake files, and cached in the user folder (rebuilt when its stamp
 * differs). Never committed: it copies the remake's data. The Python generator makes the same table for dev.
 * Looked for in order: $TTYD_REMAKE_BRIDGE (a file), $TTYD_REMAKE_ROOT/remake_bridge.tsv, <user folder>/
 * remake_bridge.tsv (built there when missing or stale). No table: every lookup misses.
 *
 * A miss is a DEFECT, not a fallback: portRemakeBridgeGet logs "REMAKE MISSING: <category> <scope>:<key>" once per
 * key and counts it ($TTYD_REMAKE_BRIDGE_LOG=0 silences the log, never the count). The caller may keep the GameCube
 * behaviour as a dev-only safety; the release bar is zero misses on the main story and modes.
 *
 * Scope: a lookup tries (scope, key) first, then the key's scope-free row. Scopes per category:
 *   room, mobj, item, se, flag, gsw, camera, text   ""  (text: the GameCube room for msg_kuri_map)
 *   stage      the remake area ("aji")                 part, collision   the GameCube room ("gor_01")
 *   actor      the anim prefix of a shared file ("PTK_") or ""
 *   anim       the GameCube model file ("c_kuribo")    effect   "<type>|<any|field|battle>|<area>" or ""
 *   bgm        the room/area list of a hand row ("win,mri"), "#original" for the original-soundtrack voice
 *   gsw        "#sequence": the GameCube story step number -> the remake EventFlg name
 * Values: room = remake file ("las_02"), extra = "scale tx ty tz rotY"; actor = model path ("character/pera/<code>"),
 * extra = "back=<path> fit=<f> [tex=] [also=]"; part = remake model path, "bone:<name>", "rec:<data_Mobj record>",
 * or "@hidden"; anim = remake clip, extra "battle loop=<0|1> frames=<n>"; effect = "<FILE>:<set>", "model:",
 * "prop:", "backdrop:", "@hide"; text = "<msbt file>#<label>"; collision = "<room>.csb", "link:<locator>", "@gc". */
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum PortRemakeBridgeCat {
    PORT_RB_ROOM,
    PORT_RB_STAGE,
    PORT_RB_PART,
    PORT_RB_MOBJ,
    PORT_RB_ACTOR,
    PORT_RB_ANIM,
    PORT_RB_ITEM,
    PORT_RB_ICON,
    PORT_RB_EFFECT,
    PORT_RB_BGM,
    PORT_RB_SE,
    PORT_RB_FLAG,
    PORT_RB_GSW,
    PORT_RB_CAMERA,
    PORT_RB_COLLISION,
    PORT_RB_TEXT,
    PORT_RB_CAT_COUNT
} PortRemakeBridgeCat;

/* how sure an answer is, weakest first; PORT_RB_NONE = no answer (a miss) */
typedef enum PortRemakeBridgeConf {
    PORT_RB_NONE = 0,
    PORT_RB_NOEQUIV = 1, /* decided: the remake has no equivalent (the reason is in extra) */
    PORT_RB_GUESS = 2,
    PORT_RB_POSITION = 3, /* paired by order or place */
    PORT_RB_NAME = 4,     /* the same or a derived name */
    PORT_RB_EXACT = 5     /* the remake's own table, or a hand row an owner verified */
} PortRemakeBridgeConf;

typedef struct PortRemakeBridgeHit {
    const char* key;    /* the GameCube key (for a reverse lookup: the answer) */
    const char* scope;
    const char* value;  /* the remake's equivalent ("" for noequiv) */
    const char* extra;  /* the category's extras (header comment), or "" */
    const char* source; /* where the row came from ("hand:remake_3d_rooms_gor.inc", "table:items.csv" ...) */
    int conf;           /* PortRemakeBridgeConf */
    int uses;           /* how often the GameCube game names the key (decomp scan) */
} PortRemakeBridgeHit;

/* loads the table (NULL: the default places above); the number of rows, 0 when there is none. Lookups load it on
 * first use, so calling this is only needed to pick another file */
int portRemakeBridgeLoad(const char* path);
/* 1 the lookups answer from the table (read, or there is none); 0 not yet: a first launch builds it on a thread of
 * its own (seconds; every lookup misses meanwhile). A caller whose answer is kept for the room asks this first and
 * tries again on a later frame. Loads the table on first use, as the lookups do; game thread */
int portRemakeBridgeReady(void);
/* the category's name ("room") / its number from a name (-1: none) */
const char* portRemakeBridgeCatName(int cat);
int portRemakeBridgeCatFromName(const char* name);

/* the best answer for (scope, key), then (any scope, key); its conf (PORT_RB_NONE: *out is cleared). Silent */
int portRemakeBridgeFind(int cat, const char* scope, const char* key, PortRemakeBridgeHit* out);
/* the remake value for the key, or NULL: a miss or a noequiv. A miss is logged once and counted */
const char* portRemakeBridgeGet(int cat, const char* scope, const char* key);
/* the reverse: the GameCube key whose best answer is `value` (flags: GSWF_* name -> GC name); its conf */
int portRemakeBridgeFindRemake(int cat, const char* value, PortRemakeBridgeHit* out);
/* records a miss found by the caller's own logic (logged once per key, counted) */
void portRemakeBridgeMissing(int cat, const char* scope, const char* key);
/* map parts paired at room load (remake_3d.cpp's keep sweep, claims, door follow): GameCube room + part -> value
 * ("rec:<data_Mobj/Aobj record>", "bone:<room bone>", "@room" a room piece, "@kept" stays the GameCube's), conf
 * PORT_RB_POSITION (paired by box/distance), PORT_RB_EXACT (claimed, door leaf), PORT_RB_NOEQUIV (decided: kept).
 * Answered by portRemakeBridgeFind(PORT_RB_PART, room, part) over a weaker table row, counted in the part coverage,
 * and kept in <user folder>/remake_bridge_parts.tsv for the next loads (dropped when the table is rebuilt). Repeating
 * the same answer costs nothing; game thread */
void portRemakeBridgeRoomPart(const char* gcRoom, const char* part, const char* value, int conf);

/* rooms: a point of GameCube room `gcMap` in its remake room's units and back (the room row's fit: scale, move,
 * turn about y). 1 when the room has a fitted transform, else 0 (out untouched). *remakeName may be NULL */
int portRemakeBridgeRoomToRemake(const char* gcMap, const float gc[3], float remake[3], const char** remakeName);
int portRemakeBridgeRoomToGc(const char* gcMap, const float remake[3], float gc[3]);
/* flags: the remake's name of GameCube GSWF/GSW `gcName` ("GSWF_TIK00_WONKY_FIRST_TALK"), and back */
const char* portRemakeBridgeFlagToRemake(const char* gcName);
const char* portRemakeBridgeFlagToGc(const char* remakeName); /* an array member answers "<BASE>+<i>" */
/* a GameCube flag array member (GSWF_TATTLE_BASE + unit id, GSWF_TOU_FIGHTER_BELOW_BASE + fighter, GSW byte arrays
 * by byte offset from the base): the remake's name (its tattle flag, its match-win flag, ...), or NULL */
const char* portRemakeBridgeFlagIndexed(const char* gcBase, int index);

/* every story flag / word row of the loaded table that is its key's best (scope "" or "#array"; remake "" for a
 * decided none): fn(user, gsw, scope, GameCube key, remake name, conf). The count; -1 no table read (ask Ready first,
 * or call it from the load hook) */
typedef void (*PortRbFlagPairFn)(void* user, int gsw, const char* scope, const char* gcKey, const char* remake,
                                 int conf);
int portRemakeBridgeFlagPairs(PortRbFlagPairFn fn, void* user);
/* the player's own story flag and word names the table was made with (<table>.names, the user folder's): fn(user,
 * name) for each; the count, -1 none (no table read, or no names file) */
int portRemakeBridgeNames(void (*fn)(void* user, const char* name), void* user);
/* called after every table read (offThread 1: on the bridge's own build thread, a first launch; 0 the caller's) */
typedef void (*PortRbLoadHook)(int offThread);
void portRemakeBridgeOnLoad(PortRbLoadHook hook);

/* the table's coverage of a category: keys in its universe, mapped (exact..guess), decided (noequiv), missed,
 * missed keys the game uses, and misses logged at run time so far. 0 when no table is loaded */
int portRemakeBridgeCoverage(int cat, int* keys, int* mapped, int* decided, int* missed, int* missedUsed,
                             int* missedLive);
/* prints the coverage table and the top misses by use (stdout) */
void portRemakeBridgePrintCoverage(int topMisses);
/* $TTYD_REMAKE_BRIDGE_TEST=1 (headless, before the disc): loads, prints coverage, checks sample lookups; exit code */
int portRemakeBridgeSelfTest(void);

/* builds the table on this machine (remake_bridge_build_pc.c): the committed layer (remake_bridge_keys.inc) joined
 * with the remake's own tables from the player's remake files (remakeRoot NULL: the remake folder the port uses),
 * written to outPath (NULL: <userDir>/remake_bridge.tsv). The number of rows; 0 when there are no remake files.
 * portRemakeBridgeLoad(NULL) calls it when the user folder's table is missing or its stamp differs */
int portRemakeBridgeBuild(const char* remakeRoot, const char* userDir, const char* outPath);
/* the stamp a built table carries: builder + committed layer versions and the remake's main tables' sizes */
void portRemakeBridgeStamp(char* out, size_t size);

#ifdef __cplusplus
}
#endif
#endif
