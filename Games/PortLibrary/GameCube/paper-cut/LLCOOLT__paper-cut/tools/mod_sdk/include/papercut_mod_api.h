/* Paper Cut's mod API for native (C and C++) mods: a stable C ABI.
 * docs/MOD_SDK.md is the guide; tools/mod_sdk/template is a mod to start from.
 *
 * What keeps a mod working from one Paper Cut release to the next:
 *
 *  - The mod says which API it was built for: PCMOD_ENTRY exports
 *    PCMOD_API_VERSION with the entry point. A Paper Cut with that API or a
 *    newer one loads the mod; an older Paper Cut refuses it with a plain
 *    message on the Mods tab ("needs a newer Paper Cut").
 *  - Tables only grow. A function added later goes at the end of its table,
 *    nothing is ever moved or removed, and every table starts with its size,
 *    so PCMOD_HAS(Type, table, field) tells a mod whether the running game has it.
 *    A mod built for API N keeps loading on N+1, N+2...
 *  - Nothing here is the game's own memory layout: no game structs, only ints,
 *    floats and strings. One library runs on the JP, US and EU games alike.
 *    (The "advanced" table is the exception, and says so.)
 *
 * The smallest mod:
 *
 *     #include "papercut_mod_api.h"
 *
 *     static void frame(void* user) { ... }
 *
 *     PCMOD_ENTRY(host) {
 *         PcModEvents ev = {sizeof(PcModEvents)};
 *         ev.frame = frame;
 *         host->core->log(host, "hello from %s", host->modId);
 *         host->core->setEvents(host, &ev);
 *         return 0; // nonzero: the mod failed to start (what it registered is taken out)
 *     }
 *
 * Every function takes the host it was handed first: that is how the game
 * knows which mod is calling (its log prefix, its options, its hooks). Keep
 * the pointer; it stays valid while the game runs. Everything runs on the
 * game's thread, inside its frame (60 a second), except renderOverlay, which
 * runs on every frame shown. Text is UTF-8 (on the JP game, a message's text
 * is Shift-JIS, as the game's own). */
#ifndef PAPERCUT_MOD_API_H
#define PAPERCUT_MOD_API_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The API this header describes. 1 was the old ttyd_mod.h (built against the
 * game's own headers, one library per game version); 2 is the first stable
 * one. Raised whenever a table grows. */
#define PCMOD_API_VERSION 2
/* The API the mod needs at least (what PCMOD_ENTRY exports): this header's,
 * unless the mod sets it lower before including this file, to also load on
 * an older Paper Cut (and check with PCMOD_HAS before using anything newer). */
#ifndef PCMOD_API_VERSION_WANTED
#define PCMOD_API_VERSION_WANTED PCMOD_API_VERSION
#endif

/* Does the running game's table have this field? PCMOD_HAS(PcModGameApi,
 * host->game, inBattle). (A mod built for a newer API than the game's is
 * refused before it starts, so this is only for a mod that builds with
 * PCMOD_API_VERSION_WANTED set lower, to use something newer where it is there
 * and do without on an older game.) */
#define PCMOD_HAS(Type, table, field) \
    ((table) != NULL && (size_t)(table)->size >= offsetof(Type, field) + sizeof(((const Type*)0)->field))

typedef struct PcModHost PcModHost;

/* --- events: the mod's table of callbacks ------------------------------- */

/* Each one may be NULL. Fill it, then hand it to core->setEvents: the game
 * keeps its own copy (the mod's may go out of scope). size must be
 * sizeof(PcModEvents) as the mod was built ({sizeof(PcModEvents)} first). */
typedef struct PcModShopItem {
    int32_t item;  /* the item's id (game->itemId("ITEM_MUSHROOM")) */
    int32_t price; /* in coins */
} PcModShopItem;

typedef struct PcModEvents {
    uint32_t size;
    void* user; /* handed to every callback */

    /* Each game frame (60 a second, whatever the display's rate), before and
     * after the game's own. */
    void (*frame)(void* user);
    void (*frameEnd)(void* user);
    /* A room ("gor_01") entered, and the one left before it. */
    void (*mapLoad)(void* user, const char* map);
    void (*mapUnload)(void* user, const char* map);
    /* An area's code ("gor") linked (loaded 1) or about to be unlinked (0). */
    void (*area)(void* user, const char* area, int loaded);
    /* A battle starting (before its units are made), and ending. */
    void (*battleStart)(void* user);
    void (*battleEnd)(void* user);
    /* Each hit's damage, worked out: return the damage to use (the next mod
     * gets that). Sides: 0 Mario and his partner, 1 the enemies, 2 the stage. */
    int (*damage)(void* user, int damage, int attackerSide, int targetSide);
    /* The game looking up a message by its tag ("in_kinoko"): a text to use
     * instead (UTF-8; kept by the game, so a buffer of the mod's may change
     * after), or NULL for the game's own. Called often: return fast. */
    const char* (*messageLookup)(void* user, const char* tag);
    /* An item, badge or key item put in Mario's pouch (found, bought, given). */
    void (*itemGet)(void* user, int item);
    /* A shop being set up in map: its goods (count, usually 6) may be changed
     * in place, for this visit. */
    void (*shop)(void* user, const char* map, PcModShopItem* goods, int count);
    /* Drawing over the picture, every frame shown: draw->text and draw->rect
     * from here. */
    void (*renderOverlay)(void* user);
} PcModEvents;

/* --- what the game offers: tables in the host --------------------------- */

typedef struct PcModCoreApi {
    uint32_t size;
    /* The game's log (and console), as "[mod id] text". */
    void (*log)(const PcModHost* host, const char* fmt, ...);
    /* The mod's events (above): 0, or -1 if refused (a bad size, or after
     * its init failed). May be called again to add another table. */
    int (*setEvents)(const PcModHost* host, const PcModEvents* events);
    /* A message by tag, for every language, as a messages/ file would; NULL
     * text removes the mod's. 0 if refused (over 64 KB, or past the mods'
     * budget). */
    int (*setMessage)(const PcModHost* host, const char* tag, const char* text);
} PcModCoreApi;

/* In the game's 640x480 (scaled over the picture), from renderOverlay; size in
 * those units (the game's text is about 24), color 0xRRGGBBAA. */
typedef struct PcModDrawApi {
    uint32_t size;
    void (*text)(const PcModHost* host, float x, float y, float size, uint32_t rgba, const char* text);
    void (*rect)(const PcModHost* host, float x, float y, float w, float h, uint32_t rgba);
} PcModDrawApi;

/* Mario's pouch, read and written through these numbers. */
enum {
    PCMOD_STAT_COINS = 0,
    PCMOD_STAT_HP,
    PCMOD_STAT_MAX_HP,
    PCMOD_STAT_FP,
    PCMOD_STAT_MAX_FP,
    PCMOD_STAT_STAR_PIECES,
    PCMOD_STAT_SHINE_SPRITES,
    PCMOD_STAT_LEVEL,       /* read only */
    PCMOD_STAT_STAR_POINTS, /* read only */
    PCMOD_STAT_SP,          /* Star Power, in hundredths of a gauge: read only */
    PCMOD_STAT_MAX_SP,      /* read only */
    PCMOD_STAT_BP,          /* the badge points free: read only */
    PCMOD_STAT_MAX_BP,      /* read only */
    PCMOD_STAT_COUNT
};

/* Safe reads and writes of the game's state. Each checks its arguments and
 * whether the game has a file going (ready): a read before then gives -1 (or
 * 0 for a flag), a write is refused (-1). */
typedef struct PcModGameApi {
    uint32_t size;
    /* A file is being played (the pouch, the story and Mario are there). */
    int (*ready)(const PcModHost* host);
    /* PCMOD_STAT_*: the value, or -1. set: 0, or -1 if refused (read only, not
     * ready); the value is clamped as the game would (coins 0..999...). */
    int (*stat)(const PcModHost* host, int stat);
    int (*setStat)(const PcModHost* host, int stat, int value);
    /* Items by id. itemId: an id by its name in the game's headers
     * ("ITEM_MUSHROOM", "ITEM_POWER_BOUNCE"), or -1. count: how many Mario
     * has (held, stored, key items and badges). give/take: 1 if one was put
     * in or taken out (give fails with a full bag). */
    int (*itemId)(const PcModHost* host, const char* name);
    int (*itemCount)(const PcModHost* host, int item);
    int (*itemGive)(const PcModHost* host, int item);
    int (*itemTake)(const PcModHost* host, int item);
    /* The story: how far the file is (the game's story progress, 0..405 or
     * so; see the STORY_ names in the game's evt_story.h), and setting it. */
    int (*story)(const PcModHost* host);
    int (*setStory)(const PcModHost* host, int value);
    /* The save's flags and words. A name from the game's headers
     * ("GSWF_GOR01_BADGE_SHOP_FIRST_TALK", "GSW_STORY_PROGRESS") gives its
     * number (-1 if unknown); flag ids are 0..8191, word ids 0..2047. Writes
     * to the flags and words Paper Cut keeps for its own features (the
     * randomizer, Archipelago, the postgame) are refused (-1), so a mod can't
     * break them. */
    int (*flagId)(const PcModHost* host, const char* name);
    int (*flag)(const PcModHost* host, int id);
    int (*setFlag)(const PcModHost* host, int id, int on);
    int (*wordId)(const PcModHost* host, const char* name);
    int (*word)(const PcModHost* host, int id);
    int (*setWord)(const PcModHost* host, int id, int value);
    /* The player on the field: position (game units; y is up). 1 if xyz was
     * filled. setPosition moves them (no collision check). */
    int (*position)(const PcModHost* host, float xyz[3]);
    int (*setPosition)(const PcModHost* host, float x, float y, float z);
    /* The room and area now ("gor_01", "gor"), "" before a file; and whether
     * a battle is going. */
    const char* (*map)(const PcModHost* host);
    const char* (*area)(const PcModHost* host);
    int (*inBattle)(const PcModHost* host);
} PcModGameApi;

/* The mod's settings, on the Mods tab under the mod (with any mod.json
 * declares: a key there is used as it is). Add them from init. They are kept
 * in mods/options.txt and change while the game runs: read them with get
 * when they're needed. add*: 0, or -1 if refused (a key twice). */
typedef struct PcModSettingsApi {
    uint32_t size;
    int (*addBool)(const PcModHost* host, const char* key, const char* label, int fallback);
    int (*addInt)(const PcModHost* host, const char* key, const char* label, int min, int max, int fallback);
    int (*addChoice)(const PcModHost* host, const char* key, const char* label, const char* const* choices,
                     int count, int fallback);
    /* A setting's value now (a choice's index), or fallback without one. */
    int (*get)(const PcModHost* host, const char* key, int fallback);
} PcModSettingsApi;

/* NOT stable: the game's own functions, by their names in the decomp. What
 * they take is the game's own structs, which differ between JP, US and EU and
 * may change in any release, so a mod using these is built per game version
 * and may need rebuilding with each release. The events and the game table
 * above are the stable way; ask for what's missing there. */
typedef struct PcModAdvancedApi {
    uint32_t size;
    /* A game function or variable by name ("pouchGetPtr"), or NULL. */
    void* (*find)(const PcModHost* host, const char* name);
    /* A hook on a hookable game function (port/mods/hooks.spec in Paper Cut's
     * source lists them; port/include/ttyd_mod/hooks.h has each one's types):
     * pre runs before it and can skip it, post after it and can change its
     * result, replace instead of it (one mod). 0, or -1 if refused. */
    int (*hookPre)(const PcModHost* host, const char* function, void* fn);
    int (*hookPost)(const PcModHost* host, const char* function, void* fn);
    int (*hookReplace)(const PcModHost* host, const char* function, void* fn);
    /* The game's own function behind a hook (for a replacement to call). */
    void* (*original)(const PcModHost* host, const char* function);
} PcModAdvancedApi;

struct PcModHost {
    uint32_t size;       /* sizeof(PcModHost) in the running game */
    uint32_t apiVersion; /* the running game's PCMOD_API_VERSION */
    const char* gameId;  /* "G8MJ01" (JP), "G8ME01" (US) or "G8MP01" (EU) */
    const char* modId;   /* this mod's id (mod.json) */
    const char* dataDir; /* a folder this mod may keep its own files in */
    const PcModCoreApi* core;
    const PcModDrawApi* draw;
    const PcModGameApi* game;
    const PcModSettingsApi* settings;
    const PcModAdvancedApi* advanced;
    void* reserved; /* the game's: leave it alone */
};

/* --- the entry point ----------------------------------------------------- */

#ifdef __cplusplus
#define PCMOD_EXTERN_C extern "C"
#else
#define PCMOD_EXTERN_C
#endif
#if defined(_WIN32) && defined(_MSC_VER) && !defined(__clang__)
#define PCMOD_EXPORT __declspec(dllexport)
#elif defined(_WIN32)
#define PCMOD_EXPORT __attribute__((dllexport))
#else
#define PCMOD_EXPORT __attribute__((visibility("default")))
#endif

/* PCMOD_ENTRY(host) { ...; return 0; }: the mod's init, called once when the
 * game starts (a mod's code can't be unloaded: turning it off takes effect at
 * the next start). Built into the game (iOS, where code can't be loaded at run
 * time), the build names it after the mod (PCMOD_BUILTIN). */
#if defined(PCMOD_BUILTIN)
#define PCMOD_CAT2_(a, b) a##b
#define PCMOD_CAT_(a, b) PCMOD_CAT2_(a, b)
#define PCMOD_ENTRY(host)                                                                       \
    PCMOD_EXTERN_C uint32_t PCMOD_CAT_(papercut_mod_api_version_, PCMOD_BUILTIN)(void) {       \
        return PCMOD_API_VERSION_WANTED;                                                               \
    }                                                                                           \
    PCMOD_EXTERN_C int PCMOD_CAT_(papercut_mod_init_, PCMOD_BUILTIN)(const PcModHost* host)
#else
#define PCMOD_ENTRY(host)                                                                       \
    PCMOD_EXTERN_C PCMOD_EXPORT uint32_t papercut_mod_api_version(void) { return PCMOD_API_VERSION_WANTED; } \
    PCMOD_EXTERN_C PCMOD_EXPORT int papercut_mod_init(const PcModHost* host)
#endif

#ifdef __cplusplus
}
#endif

#endif
