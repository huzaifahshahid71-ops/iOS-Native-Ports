/* Link your Super Paper Mario (port/include/port/spm.h): the player's own extracted folder or RVZ/WIA file,
 * opened through port/src/common/wii_disc_pc.c, identified by its game ID, and read where it is. What's kept is
 * under <user>/spm/: where it is (source.txt) and the track map (tracks.txt). */
#include "port/spm.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/file_write.h"
#include "port/gameplus.h"
#include "port/labs.h"
#include "port/practice.h"
#include "port/settings.h"
#include "port/place_music.h"
#include "port/nostalgic.h"
#include "port/statesync.h"
#include "port/wii_disc.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#define strcasecmp _stricmp
#define strncasecmp _strnicmp
static SRWLOCK sLock = SRWLOCK_INIT;
#define LOCK() AcquireSRWLockExclusive(&sLock)
#define UNLOCK() ReleaseSRWLockExclusive(&sLock)
#else
#include <pthread.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
static pthread_mutex_t sLock = PTHREAD_MUTEX_INITIALIZER;
#define LOCK() pthread_mutex_lock(&sLock)
#define UNLOCK() pthread_mutex_unlock(&sLock)
#endif
#ifdef __ANDROID__
#include "port/android_pc.h"
#endif
#if defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#include "port/ios_pc.h" /* portIosStorePath, portIosFolderBookmark, portIosImportPicked */
#define SPM_IOS 1
#endif
#endif

#define MAX_TRACKS 1024
#define STORED_MAX 8192 /* source.txt's line (iOS: a folder's security-scoped bookmark is over a thousand characters) */
#define MUSIC_PREFIX "spm:"

typedef struct Track {
    char name[64];
    char path[256]; /* in the disc */
    int bgm;        /* the game's track it plays for (0 none) */
    int pool;       /* by its name (POOL_*): which of the game's tracks it may stand in for by default */
} Track;

/* SPM's streams by their names (a US disc, /sound/: map_* field themes, btl_* battles, btl_boss_* bosses,
   evt_* scenes, ff_* fanfares, sys_* and dummy*): the default map takes field themes for field tracks and
   battles for battles; short fanfares and system cues stand in for nothing. Names only, nothing else assumed. */
enum { POOL_NONE, POOL_FIELD, POOL_MAP, POOL_BATTLE, POOL_BOSS };

static int sReady;
static WiiDisc* sDisc;
static char sSource[1024];
static char sRegion[16];
static Track* sTracks;
static int sTrackCount;
static int sModels;
static int* sMusic;
static int sLastFile = -1; /* (portSpmReadAt's last path) */
static char sLastPath[256];

/* ---- Files ---- */

static FILE* openUtf8(const char* path, const char* mode) {
#ifdef _WIN32
    wchar_t w[1024], m[8];
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1024) <= 0 || MultiByteToWideChar(CP_UTF8, 0, mode, -1, m, 8) <= 0) {
        return NULL;
    }
    return _wfopen(w, m);
#else
    return fopen(path, mode);
#endif
}

static FILE* openRead(const char* path) {
#ifdef __ANDROID__
    if (PORT_ANDROID_IS_CONTENT_URI(path)) {
        const int fd = portAndroidOpenFd(path);
        FILE* f = fd >= 0 ? fdopen(fd, "rb") : NULL;
        if (f == NULL && fd >= 0) {
            close(fd);
        }
        return f;
    }
#endif
    return openUtf8(path, "rb");
}

static void userFile(char* out, size_t size, const char* name) {
    snprintf(out, size, "%s/spm/%s", portPracticeUserDir(), name);
}

static void makeDir(void) {
    char dir[1100];
    snprintf(dir, sizeof(dir), "%s/spm", portPracticeUserDir());
#ifdef _WIN32
    {
        wchar_t w[1100];
        if (MultiByteToWideChar(CP_UTF8, 0, dir, -1, w, 1100) > 0) {
            CreateDirectoryW(w, NULL);
        }
    }
#else
    mkdir(dir, 0755);
#endif
}

static void removeFile(const char* path) {
#ifdef _WIN32
    wchar_t w[1100];
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, w, 1100) > 0) {
        DeleteFileW(w);
    }
#else
    remove(path);
#endif
}

/* ---- Its music ---- */

enum { KIND_NONE, KIND_FIELD, KIND_BATTLE, KIND_JINGLE };

/* the game's track's kind (as music_pc.c's shuffle: field, battle, the rest stays the game's) */
static int kindOf(const char* name) {
    if (strncmp(name, "BGM_STG", 7) == 0 || strncmp(name, "BGM_M_STG", 9) == 0) {
        return KIND_FIELD;
    }
    if (strncmp(name, "BGM_ZAKO_BATTLE", 15) == 0 || strncmp(name, "BGM_KOBOSS_BATTLE", 17) == 0 ||
        strncmp(name, "BGM_CHUBOSS_BATTLE", 18) == 0 || strncmp(name, "BGM_BOSS_", 9) == 0) {
        return KIND_BATTLE;
    }
    if (strncmp(name, "BGM_FF_", 7) == 0 || strncmp(name, "BGM_BATTLE_", 11) == 0) {
        return KIND_JINGLE;
    }
    return KIND_NONE;
}

static int containsNoCase(const char* s, const char* part) {
    const size_t n = strlen(part);
    for (; *s != '\0'; s++) {
        if (strncasecmp(s, part, n) == 0) {
            return 1;
        }
    }
    return 0;
}

static unsigned hashName(const char* s) {
    unsigned h = 2166136261u;
    for (; *s != '\0'; s++) {
        h = (h ^ (unsigned char)*s) * 16777619u;
    }
    return h;
}

static int bgmNamed(const char* name) {
    int i;
    for (i = 1; i < portBgmCount(); i++) {
        if (strcasecmp(portBgmName(i), name) == 0) {
            return i;
        }
    }
    return 0;
}

static Track* trackNamed(const char* name) {
    int i;
    for (i = 0; i < sTrackCount; i++) {
        if (strcasecmp(sTracks[i].name, name) == 0) {
            return &sTracks[i];
        }
    }
    return NULL;
}

/* tracks.txt: "BGM_STG1_NOK1 = <stream name>" ("#" comments); a track named twice plays the last.
   "BGM_STG7_DUN1@aji = <stream name>" plays it for that track only in those places (comma-separated: an area's
   three letters, or a room's whole name, tou_03); a room's line wins over its area's, both over the plain one. */
static int sMap[2048]; /* the game's track -> its stream + 1, 0 none */

#define MAX_SCOPED 64
static struct {
    int bgm;
    char where[64];
    int track; /* its stream + 1 */
} sScoped[MAX_SCOPED];
static int sScopedCount;

/* The places a player asked to sound like one of Super Paper Mario's (playtest 11-25): each of their tracks, in its
   area (or room), plays that area's own theme; the boss and scene music there stays the map's. Written into
   tracks.txt with the line below, so a tracks.txt made before them gets them once and stays the player's after;
   a pin added later (its "since") is added the same way to a tracks.txt marked with an older line. */
#define PINS_MARK "# (places 1207)"
#define PINS_MARK_1205 "# (places 1205)"
#define PINS_MARK_1204 "# (places 1204)"
#define PINS_MARK_1129 "# (places 1129)"
#define PINS_MARK_1128 "# (places 1128)"
#define PINS_MARK_1127 "# (places 1127)"
#define PINS_MARK_1126 "# (places 1126)"
#define PINS_MARK_1125 "# (places 1125)"
static const struct {
    const char* bgm;
    const char* where; /* NULL everywhere */
    const char* stream;
    int since; /* 1126: added to a tracks.txt marked 1125 too; 1127, 1128, 1129, 1204: to one marked with an older line */
    int had;   /* moved to a later since: a tracks.txt marked with this line may hold it already (its line there kept) */
    const char* old; /* the stream an older pin gave it: a line holding exactly that one (never the player's own) is replaced */
} kPins[] = {
    /* Petal Meadows and the Shhwonk Fortress: the Bitlands */
    {"BGM_STG1_HEI1", "hei", "map_stg3_1_e6_44k_lp"},
    {"BGM_M_STG1_HEI1", "hei", "map_stg3_1_e6_44k_lp"},
    {"BGM_STG1_TORIDE1", "hei", "map_stg3_1_e6_44k_lp"},
    {"BGM_M_STG1_TORIDE1", "hei", "map_stg3_1_e6_44k_lp"},
    /* Glitzville and the Glitz Pit: Sammer's Kingdom; the arena (its own music and its fights): a Sammer Guy duel */
    {"BGM_STG3_TOU2", "tou_03", "map_stg6_2_44k_lp"},
    {"BGM_ZAKO_BATTLE1", "tou_03", "map_stg6_2_44k_lp"},
    {"BGM_CHUBOSS_BATTLE1", "tou_03", "map_stg6_2_44k_lp"},
    {"BGM_STG3_URN1", "tou", "map_stg6_44k_lp"},
    {"BGM_M_STG3_URN1", "tou", "map_stg6_44k_lp"},
    {"BGM_STG3_TOU1", "tou", "map_stg6_44k_lp"},
    {"BGM_M_STG3_TOU1", "tou", "map_stg6_44k_lp"},
    {"BGM_STG3_TOU2", "tou", "map_stg6_44k_lp"},
    {"BGM_M_STG3_TOU2", "tou", "map_stg6_44k_lp"},
    /* the Moon: Outer Space */
    {"BGM_STG7_MON1", "moo", "map_stg4_44k_lp"},
    {"BGM_M_STG7_MON1", "moo", "map_stg4_44k_lp"},
    /* the X-Naut Fortress: the Whoa Zone (BGM_STG7_DUN1 elsewhere, the Moon's and Rogueport's scenes, stays) */
    {"BGM_STG7_DUN1", "aji", "map_stg4_4d1_44k_lp"},
    {"BGM_M_STG7_DUN1", "aji", "map_stg4_4d1_44k_lp"},
    {"BGM_STG7_DUN2", "aji", "map_stg4_4d1_44k_lp"},
    {"BGM_M_STG7_DUN2", "aji", "map_stg4_4d1_44k_lp"},
    /* the Palace of Shadow: Castle Bleck; its depths (LST2 las_10..18, LST3 las_19..26 after the moving planets)
       In the Darkness, the Peach and Luigi interludes' theme (evt_peach_hen1; tester 11-26: not Lineland Road) */
    {"BGM_STG8_LST1", "las", "map_stg8_1_44k_lp"},
    {"BGM_M_STG8_LST1", "las", "map_stg8_1_44k_lp"},
    {"BGM_STG8_LST2", "las", "evt_peach_hen1_44k_lp", 1126},
    {"BGM_M_STG8_LST2", "las", "evt_peach_hen1_44k_lp", 1126},
    {"BGM_STG8_LST3", "las", "evt_peach_hen1_44k_lp", 1126},
    {"BGM_M_STG8_LST3", "las", "evt_peach_hen1_44k_lp", 1126},
    /* Bowser's fights (his one battle track: the Palace of Shadow's; the Glitz Pit's keeps the scene's, music_pc.c):
       SPM's own Bowser Battle (coordinator 11-26) */
    {"BGM_BOSS_STG8_KOOPA", NULL, "btl_koopa1_44k_lp", 1126},
    /* a chapter's start, the curtain on its title (rels/sys evt_start): its level-start fanfare */
    {"BGM_FF_STG_START1", NULL, "ff_areastart_44k_lp"},
    /* Mario's house: SPM's own Mario Bros.' house theme (the prologue's; not Lineland Road, 12-04) */
    {"BGM_EVT_MARIO_HOUSE1", "aaa", "evt_mario_house1_44k_lp", 1204},
    {"BGM_EVT_MARIO_HOUSE2", "aaa", "evt_mario_house1_44k_lp", 1204},
    /* Bowser's side-scrolling stages (rels/kpa kpa_bgm_change: FIELD1 the first stage, its UP1/UP2 the hurry; FIELD3
       the second, its UP1; FIELD2 while he's invincible): Lineland Road, the Tile Pool, the Mega Star's theme */
    {"BGM_STGK_FIELD1", "kpa", "map_stg1_1_44k_e_lp", 1128, 1127},
    {"BGM_STGK_FIELD1_UP1", "kpa", "map_stg1_1_44k_e_lp", 1128, 1127},
    {"BGM_STGK_FIELD1_UP2", "kpa", "map_stg1_1_44k_e_lp", 1128, 1127},
    {"BGM_STGK_FIELD3", "kpa", "map_stg3_water1_22k_lp", 1128, 1127},
    {"BGM_STGK_FIELD3_UP1", "kpa", "map_stg3_water1_22k_lp", 1128, 1127},
    {"BGM_STGK_FIELD2", "kpa", "evt_star1_44k_lp", 1128, 1127},
    /* a stage cleared (its goal jingle, FF_KUPPA_GOAL1): SPM's chapter clear */
    {"BGM_FF_KUPPA_GOAL1", "kpa", "sys_stage_clear_E3_lp", 1128, 1127},
    /* Bowser's Castle (the interlude's pan across it and its rooms: STGK_CASTLE1, kpa_07's EVT_KUPPA1): SPM's Bowser's Castle */
    {"BGM_STGK_CASTLE1", "kpa", "evt_koopa_catsle_44k_lp", 1128, 1127},
    {"BGM_EVT_KUPPA1", "kpa", "evt_koopa_catsle_44k_lp", 1128, 1127},
    /* Bowser downed in a stage (kpa_bgm_change case 8, FF_KUPPA_DOWN1): SPM's game over */
    {"BGM_FF_KUPPA_DOWN1", "kpa", "sys_gameover1_44k_lp", 1128, 1127},
    /* the Pit of 100 Trials (its floors' one track): the Flipside Pit's */
    {"BGM_STG0_100DN1", "jon", "map_100f_44k_lp", 1128, 1127},
    /* the Pianta Parlor's games: the Flipside Arcade */
    {"BGM_EVT_MINIGAME1", "yuu", "map_yuugizyou1_e4_32k_lp", 1128, 1127},
    /* the Pianta Parlor's hall in Rogueport (gor_03: its slots, token exchange and lottery; BGM_STG0_CSN1 and its
       BGM_M_ twin): the Parlor's own theme, SPM's other Flipside Arcade stream, map_yuugizyou_e8 (playtest 12-05: a
       tester picked it for the Parlor; the arcade games' rooms, yuu, keep map_yuugizyou1_e4) */
    {"BGM_STG0_CSN1", "gor_03", "map_yuugizyou_e8_lp_32k", 1205, 1128, "map_yuugizyou1_e4_32k_lp"},
    {"BGM_M_STG0_CSN1", "gor_03", "map_yuugizyou_e8_lp_32k", 1205, 1128, "map_yuugizyou1_e4_32k_lp"},
    /* Twilight Town (usu): Outer Space's calm, eerie theme, not an opening track */
    {"BGM_STG4_USU1", "usu", "map_stg4_44k_lp", 1128},
    {"BGM_M_STG4_USU1", "usu", "map_stg4_44k_lp", 1128},
    /* Riverside Station (eki; its field music is BGM_STG6_HOM1, eki_03 and the rooms' map data): SPM's one chapter-1
       field theme, which its Mount Lineland shares with Lineland Road (it has no stream of its own) */
    {"BGM_STG6_HOM1", "eki", "map_stg1_1_44k_e_lp", 1129},
    {"BGM_M_STG6_HOM1", "eki", "map_stg1_1_44k_e_lp", 1129},
    /* inns and beds (evt_kinopio, Mario's house, Excess Express, Glitz Pit locker room): SPM's inn/sleep jingle */
    {"BGM_FF_GO_SLEEPING1", NULL, "ff_yado1_44k_lp", 1207},
};

static void addScoped(int bgm, const char* where, int track) {
    int i;
    for (i = 0; i < sScopedCount; i++) {
        if (sScoped[i].bgm == bgm && strcasecmp(sScoped[i].where, where) == 0) {
            sScoped[i].track = track;
            return;
        }
    }
    if (sScopedCount < MAX_SCOPED) {
        sScoped[sScopedCount].bgm = bgm;
        snprintf(sScoped[sScopedCount].where, sizeof(sScoped[0].where), "%s", where);
        sScoped[sScopedCount].track = track;
        sScopedCount++;
    }
}

/* tracks.txt already has a line for bgm in exactly these places (read before the pins: the player's own, or a pin an
   older mark already put in) */
static int hasScoped(int bgm, const char* where) {
    int i;
    for (i = 0; i < sScopedCount; i++) {
        if (sScoped[i].bgm == bgm && strcasecmp(sScoped[i].where, where) == 0) {
            return 1;
        }
    }
    return 0;
}

static int scopedTrack(int bgm, const char* where) {
    int i;
    for (i = 0; i < sScopedCount; i++) {
        if (sScoped[i].bgm == bgm && strcasecmp(sScoped[i].where, where) == 0) {
            return sScoped[i].track;
        }
    }
    return 0;
}

/* the pins above (those since `since` on), over whatever the map says (a stream the disc hasn't: left as it is). A
   pin moved to a later mark (its `had`: the 1127 ones renumbered 1128) reaching a file marked `had` or later is put
   in only where that file has no line for its track in those places: one there came from the pin already, or is the
   player's change since (a file marked 1127 before those pins existed still gets them) */
static void applyPins(int since) {
    size_t i;
    for (i = 0; i < sizeof(kPins) / sizeof(kPins[0]); i++) {
        const int bgm = bgmNamed(kPins[i].bgm);
        const Track* t = trackNamed(kPins[i].stream);
        if (kPins[i].since < since || bgm <= 0 || bgm >= (int)(sizeof(sMap) / sizeof(sMap[0])) || t == NULL) {
            continue;
        }
        if (kPins[i].where == NULL) {
            sMap[bgm] = (int)(t - sTracks) + 1;
        } else if (kPins[i].had == 0 || since <= kPins[i].had || !hasScoped(bgm, kPins[i].where)) {
            addScoped(bgm, kPins[i].where, (int)(t - sTracks) + 1);
        } else if (kPins[i].old != NULL && trackNamed(kPins[i].old) != NULL) {
            /* the older pin's own line, still its stream (never the player's change): moved on to this one */
            int cur = 0, k;
            for (k = 0; k < sScopedCount; k++) {
                if (sScoped[k].bgm == bgm && strcasecmp(sScoped[k].where, kPins[i].where) == 0) {
                    cur = sScoped[k].track;
                }
            }
            if (cur == (int)(trackNamed(kPins[i].old) - sTracks) + 1) {
                addScoped(bgm, kPins[i].where, (int)(t - sTracks) + 1);
            }
        }
    }
}

/* how well where ("hei,tou_03") fits map: 2 a room named, 1 its area, 0 not */
static int placeFits(const char* where, const char* map) {
    int best = 0;
    while (map != NULL && *where != '\0') {
        const size_t n = strcspn(where, ",");
        if (n == strlen(map) && strncasecmp(where, map, n) == 0) {
            best = 2;
        } else if (n == 3 && strncasecmp(where, map, 3) == 0 && best < 1) {
            best = 1;
        }
        where += n;
        where += *where == ',';
    }
    return best;
}

/* 1 a tracks.txt was read; *pinned: 8 it has the pins' mark, 7 the 1205 one, 6 the 1204 one, 5 the 1129 one, 4 the 1128 one, 3 the 1127 one, 2 the 1126 one, 1 the 1125 one */
static int readMap(int* pinned) {
    char file[1100], line[512];
    FILE* f;
    *pinned = 0;
    userFile(file, sizeof(file), "tracks.txt");
    f = openUtf8(file, "r");
    if (f == NULL) {
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char gc[64], name[128];
        char *eq, *at;
        Track* t;
        int bgm;
        if (strncmp(line, PINS_MARK, sizeof(PINS_MARK) - 1) == 0) {
            *pinned = 8;
        } else if (strncmp(line, PINS_MARK_1205, sizeof(PINS_MARK_1205) - 1) == 0 && *pinned < 7) {
            *pinned = 7;
        } else if (strncmp(line, PINS_MARK_1204, sizeof(PINS_MARK_1204) - 1) == 0 && *pinned < 6) {
            *pinned = 6;
        } else if (strncmp(line, PINS_MARK_1129, sizeof(PINS_MARK_1129) - 1) == 0 && *pinned < 5) {
            *pinned = 5;
        } else if (strncmp(line, PINS_MARK_1128, sizeof(PINS_MARK_1128) - 1) == 0 && *pinned < 4) {
            *pinned = 4;
        } else if (strncmp(line, PINS_MARK_1127, sizeof(PINS_MARK_1127) - 1) == 0 && *pinned < 3) {
            *pinned = 3;
        } else if (strncmp(line, PINS_MARK_1126, sizeof(PINS_MARK_1126) - 1) == 0 && *pinned < 2) {
            *pinned = 2;
        } else if (strncmp(line, PINS_MARK_1125, sizeof(PINS_MARK_1125) - 1) == 0 && *pinned == 0) {
            *pinned = 1;
        }
        line[strcspn(line, "#\r\n")] = '\0';
        eq = strchr(line, '=');
        if (eq == NULL || sscanf(line, " %63[^= \t]", gc) != 1 || sscanf(eq + 1, " %127s", name) != 1) {
            continue;
        }
        at = strchr(gc, '@');
        if (at != NULL) {
            *at++ = '\0';
        }
        bgm = bgmNamed(gc);
        t = trackNamed(name);
        if (bgm > 0 && bgm < (int)(sizeof(sMap) / sizeof(sMap[0])) && t != NULL) {
            if (at != NULL && *at != '\0') {
                addScoped(bgm, at, (int)(t - sTracks) + 1);
            } else {
                sMap[bgm] = (int)(t - sTracks) + 1;
            }
        }
    }
    fclose(f);
    return 1;
}

static int startsNoCase(const char* s, const char* part) {
    return strncasecmp(s, part, strlen(part)) == 0;
}

static int poolOf(const char* name) {
    if (containsNoCase(name, "btl") || containsNoCase(name, "battle") || containsNoCase(name, "boss")) {
        return containsNoCase(name, "boss") ? POOL_BOSS : POOL_BATTLE;
    }
    if (startsNoCase(name, "map_")) {
        return POOL_MAP;
    }
    if (startsNoCase(name, "ff_") || startsNoCase(name, "sys_") || startsNoCase(name, "dummy") ||
        startsNoCase(name, "b_mini")) {
        return POOL_NONE;
    }
    return POOL_FIELD;
}

/* the streams of one pool (and, when it has none, of the next one asked) */
static int collectPool(int* out, int first, int second, int third) {
    const int want[3] = {first, second, third};
    int k, i, n = 0;
    for (k = 0; k < 3 && n == 0; k++) {
        for (i = 0; i < sTrackCount && want[k] != POOL_NONE; i++) {
            if (sTracks[i].pool == want[k]) {
                out[n++] = i;
            }
        }
    }
    return n;
}

/* none written yet: each field track a field theme (map_*, else any scene theme), each battle a battle stream
   (a boss track a boss theme), picked the same way every time by the track's name */
static void defaultMap(void) {
    static int field[MAX_TRACKS], battle[MAX_TRACKS], boss[MAX_TRACKS];
    const int nf = collectPool(field, POOL_MAP, POOL_FIELD, POOL_NONE);
    const int nb = collectPool(battle, POOL_BATTLE, POOL_BOSS, POOL_NONE);
    const int nboss = collectPool(boss, POOL_BOSS, POOL_BATTLE, POOL_NONE);
    int i;
    for (i = 1; i < portBgmCount() && i < (int)(sizeof(sMap) / sizeof(sMap[0])); i++) {
        const char* n = portBgmName(i);
        const int kind = kindOf(n);
        const int isBoss = kind == KIND_BATTLE && strstr(n, "BOSS") != NULL;
        const int* pool = kind == KIND_FIELD ? field : isBoss ? boss : battle;
        const int count = kind == KIND_FIELD ? nf : isBoss ? nboss : nb;
        if ((kind == KIND_FIELD || kind == KIND_BATTLE) && count > 0) {
            sMap[i] = pool[hashName(n) % (unsigned)count] + 1;
        } else if (kind == KIND_BATTLE && nf > 0) {
            sMap[i] = field[hashName(n) % (unsigned)nf] + 1; /* a disc with no battle stream at all */
        }
    }
}

static void writeMap(void) {
    char file[1100];
    FILE* f;
    int i, k;
    makeDir();
    userFile(file, sizeof(file), "tracks.txt");
    f = portFileWriteOpen(file, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: which of Super Paper Mario's streams plays for each of the game's tracks\n"
               "# (Settings > Audio > Soundtrack: Super Paper Mario's). A line: BGM_STG1_NOK1 = <stream name>.\n"
               "# BGM_STG7_DUN1@aji = <stream name>: for that track in those places only (comma-separated: an\n"
               "# area's first three letters, or a room's whole name, tou_03); a room's line wins, then its area's.\n"
               "# Lines starting # are left out. Delete this file to have it made again.\n" PINS_MARK
               "\n\n");
    for (k = 0; k < sScopedCount; k++) {
        fprintf(f, "%s@%s = %s\n", portBgmName(sScoped[k].bgm), sScoped[k].where,
                sTracks[sScoped[k].track - 1].name);
    }
    if (sScopedCount > 0) {
        fprintf(f, "\n");
    }
    for (i = 1; i < portBgmCount() && i < (int)(sizeof(sMap) / sizeof(sMap[0])); i++) {
        const char* n = portBgmName(i);
        if (n[0] == '\0') {
            continue;
        }
        if (sMap[i] != 0) {
            fprintf(f, "%s = %s\n", n, sTracks[sMap[i] - 1].name);
        } else {
            fprintf(f, "# %s = \n", n);
        }
    }
    fprintf(f, "\n# Its streams:\n");
    for (k = 0; k < sTrackCount; k++) {
        fprintf(f, "#   %s\n", sTracks[k].name);
    }
    portFileWriteClose(f, file);
}

static void indexMusic(void) {
    int i, n = wiiDiscCount(sDisc), pinned = 0;
    sTrackCount = 0;
    sModels = 0;
    memset(sMap, 0, sizeof(sMap));
    if (sTracks == NULL) {
        sTracks = (Track*)calloc(MAX_TRACKS, sizeof(Track));
        if (sTracks == NULL) {
            return;
        }
    }
    for (i = 0; i < n && sTrackCount < MAX_TRACKS; i++) {
        const char* p = wiiDiscPath(sDisc, i);
        const size_t len = strlen(p);
        const char* base = strrchr(p, '/');
        base = base != NULL ? base + 1 : p;
        if (strncasecmp(p, "/a/", 3) == 0) {
            sModels++;
        }
        if (len > 6 && strcasecmp(p + len - 6, ".brstm") == 0 && strlen(p) < sizeof(sTracks[0].path)) {
            Track* t = &sTracks[sTrackCount++];
            snprintf(t->name, sizeof(t->name), "%.*s", (int)(strlen(base) - 6), base);
            snprintf(t->path, sizeof(t->path), "%s", p);
            t->bgm = 0;
            t->pool = poolOf(t->name);
        }
    }
    sScopedCount = 0;
    if (!readMap(&pinned)) {
        defaultMap();
        applyPins(0);
        if (sTrackCount > 0) {
            writeMap();
        }
    } else if (pinned < 8 && sTrackCount > 0) {
        applyPins(pinned == 7 ? 1207 : pinned == 6 ? 1205 : pinned == 5 ? 1204 : pinned == 4 ? 1129 : pinned == 3 ? 1128 : pinned == 2 ? 1127 : pinned == 1 ? 1126 : 0); /* (a tracks.txt from before them: once, then it is the player's again) */
        writeMap();
        printf("[spm] tracks.txt: the places' own themes added\n");
    }
    for (i = 1; i < (int)(sizeof(sMap) / sizeof(sMap[0])); i++) {
        if (sMap[i] != 0 && sTracks[sMap[i] - 1].bgm == 0) {
            sTracks[sMap[i] - 1].bgm = i;
        }
    }
    for (i = 0; i < sScopedCount; i++) {
        if (sTracks[sScoped[i].track - 1].bgm == 0) {
            sTracks[sScoped[i].track - 1].bgm = sScoped[i].bgm;
        }
    }
}

/* ---- The link ---- */

static const char* regionOf(const char* id) {
    if (strlen(id) < 4) {
        return "";
    }
    switch (id[3]) {
    case 'E':
        return "US";
    case 'P':
        return "Europe";
    case 'J':
        return "Japan";
    case 'K':
        return "Korea";
    default:
        return "";
    }
}

/* the opened disc is Super Paper Mario: its ID, else (a folder without sys) a file every release has */
static int isSpm(WiiDisc* d) {
    const char* id = wiiDiscGameId(d);
    if (id[0] != '\0') {
        return strncmp(id, "R8P", 3) == 0;
    }
    return wiiDiscFind(d, "rel/relF.bin") >= 0;
}

#ifdef __ANDROID__
/* a picked folder (a content:// tree): its files listed, by name */
static WiiDisc* openTree(const char* tree) {
    char* list = portAndroidListTree(tree);
    const char** names;
    const char** docs;
    int count = 0, cap = 0;
    char* line;
    WiiDisc* d;
    if (list == NULL) {
        return NULL;
    }
    for (line = list; *line != '\0'; line++) {
        cap += *line == '\n';
    }
    names = (const char**)calloc((size_t)cap + 1, sizeof(char*));
    docs = (const char**)calloc((size_t)cap + 1, sizeof(char*));
    for (line = list; names != NULL && docs != NULL && *line != '\0';) {
        char* nl = strchr(line, '\n');
        char* tab;
        if (nl != NULL) {
            *nl = '\0';
        }
        tab = strchr(line, '\t');
        if (tab != NULL && count <= cap) {
            char* rel = strchr(tab + 1, '\t'); /* (its path under the folder, a third column: not used here) */
            *tab = '\0';
            if (rel != NULL) {
                *rel = '\0';
            }
            names[count] = line;
            docs[count] = tab + 1;
            count++;
        }
        if (nl == NULL) {
            break;
        }
        line = nl + 1;
    }
    d = names != NULL && docs != NULL ? wiiDiscOpenList(names, docs, count) : NULL;
    free(names);
    free(docs);
    free(list);
    return d;
}
#endif

static WiiDisc* openSource(const char* path, int* err) {
#ifdef __ANDROID__
    if (PORT_ANDROID_IS_CONTENT_URI(path) && strstr(path, "/tree/") != NULL) {
        WiiDisc* d = openTree(path);
        *err = d != NULL ? WII_DISC_OK : WII_DISC_UNREADABLE;
        return d;
    }
#endif
    return wiiDiscOpen(path, err);
}

#ifndef SPM_IOS
/* the user folder's length without its trailing separators */
static size_t userDirLength(const char* user) {
    size_t n = strlen(user);
    while (n > 1 && (user[n - 1] == '/' || user[n - 1] == '\\')) {
        n--;
    }
    return n;
}

/* path starts with the user folder's first n characters, then a separator ('/' and '\\' alike: Windows takes both,
 * and a path made by joining with '/' meets a folder given with '\\'; Windows' letters in either case) */
static int underUserDir(const char* path, const char* user, size_t n) {
    size_t i;
    for (i = 0; i < n; i++) {
        char a = path[i], b = user[i];
        if (a == '\0') {
            return 0;
        }
        a = a == '\\' ? '/' : a;
        b = b == '\\' ? '/' : b;
#ifdef _WIN32
        a = (char)(a >= 'A' && a <= 'Z' ? a + 32 : a);
        b = (char)(b >= 'A' && b <= 'Z' ? b + 32 : b);
#endif
        if (a != b) {
            return 0;
        }
    }
    return path[n] == '/' || path[n] == '\\';
}
#endif

/* What source.txt keeps for path, so the link outlives a moved folder (playtest2, iPhone 11-25: linked, the
 * app closed and opened again, not linked). iOS: a path in the app's container relative to it ("~/Documents/
 * x.rvz": the container moves with an update or a reinstall), a picked folder outside it as a security-scoped
 * bookmark ("bookmark:<base64>": its access ends with the app otherwise); elsewhere a path in the user folder
 * relative to it ("{user}/spm_disc": a portable install or a copied user folder), any other as it is. */
static void storedForm(const char* path, char* out, size_t size) {
#ifdef SPM_IOS
    struct stat st;
    portIosStorePath(path, out, size);
    if (strncmp(out, "~/", 2) != 0 && stat(path, &st) == 0 && S_ISDIR(st.st_mode)) {
        static char mark[STORED_MAX];
        if (portIosFolderBookmark(path, mark, sizeof(mark) - 10)) {
            snprintf(out, size, "bookmark:%s", mark);
        } else {
            printf("[spm] no bookmark for the folder: it reads now, but must be picked again after a restart\n");
        }
    }
#else
    const char* user = portPracticeUserDir();
    const size_t n = user != NULL ? userDirLength(user) : 0;
    if (n > 0 && underUserDir(path, user, n)) {
        snprintf(out, size, "{user}%s", path + n);
    } else {
        snprintf(out, size, "%s", path);
    }
#endif
}

/* source.txt's line back to a path today, into out: 1, 2 when it should be written again (iOS: a stale bookmark),
 * 0 when it can't be (iOS: the folder's access is gone) */
static int resolveStored(const char* stored, char* out, size_t size) {
#ifdef SPM_IOS
    if (strncmp(stored, "bookmark:", 9) == 0) {
        return portIosFolderResolve(stored + 9, out, size);
    }
    portIosResolvePath(stored, out, size);
    return 1;
#else
    const char* user = portPracticeUserDir();
    if (strncmp(stored, "{user}", 6) == 0 && user != NULL) {
        snprintf(out, size, "%.*s%s", (int)userDirLength(user), user, stored + 6);
    } else {
        snprintf(out, size, "%s", stored);
    }
    return 1;
#endif
}

static void saveSource(void) {
    static char stored[STORED_MAX]; /* (LOCK held) */
    char file[1100];
    FILE* f;
    makeDir();
    storedForm(sSource, stored, sizeof(stored));
    userFile(file, sizeof(file), "source.txt");
    f = portFileWriteOpen(file, "w");
    if (f != NULL) {
        fprintf(f, "%s", stored);
        portFileWriteClose(f, file);
    }
    printf("[spm] the link kept as: %s\n", strncmp(stored, "bookmark:", 9) == 0 ? "(the folder's bookmark)" : stored);
}

/* path opened, checked and made the link (LOCK held): its outcome */
static int linkLocked(const char* path, char* why, size_t whySize, int save) {
    int err = WII_DISC_UNREADABLE;
    WiiDisc* d = openSource(path, &err);
    if (d == NULL) {
        snprintf(why, whySize, "%s", wiiDiscError(err));
        return err;
    }
    if (!isSpm(d)) {
        wiiDiscClose(d);
        snprintf(why, whySize, "That isn't Super Paper Mario.");
        return PORT_SPM_NOT_SPM;
    }
    wiiDiscClose(sDisc);
    sDisc = d;
    sLastFile = -1;
    snprintf(sSource, sizeof(sSource), "%s", path);
    snprintf(sRegion, sizeof(sRegion), "%s", regionOf(wiiDiscGameId(d)));
    indexMusic();
    if (save) {
        saveSource();
    }
    snprintf(why, whySize, "Linked.");
    printf("[spm] linked: %s %s%s%s v%d, %d files, %d models, %d music tracks\n", portSpmKindName(),
           wiiDiscGameId(d)[0] != '\0' ? wiiDiscGameId(d) : "(no ID)", sRegion[0] != '\0' ? " " : "", sRegion,
           wiiDiscVersion(d), wiiDiscCount(d), sModels, sTrackCount);
    fflush(stdout);
    return PORT_SPM_LINKED;
}

static void ensure(void) {
    char file[1100], why[256];
    const char* env;
    if (sReady) {
        return;
    }
    sReady = 1;
    if (sMusic == NULL) {
        sMusic = portSettingsDeclare("spm_music", 0, 0, 1);
    }
    wiiDiscSetOpener(openRead);
    env = getenv("TTYD_SPM_SOURCE");
    LOCK();
    if (env != NULL && env[0] != '\0') {
        if (strcmp(env, "unlink") == 0) {
            userFile(file, sizeof(file), "source.txt");
            removeFile(file);
            printf("[spm] TTYD_SPM_SOURCE: unlinked\n");
        } else if (linkLocked(env, why, sizeof(why), 1) == PORT_SPM_LINKED) {
            printf("[spm] TTYD_SPM_SOURCE: linked\n");
        } else {
            printf("[spm] TTYD_SPM_SOURCE: refused: %s\n", why);
        }
        fflush(stdout);
    }
    if (sDisc == NULL) {
        FILE* f;
        userFile(file, sizeof(file), "source.txt");
        f = openUtf8(file, "rb");
        if (f != NULL) {
            static char stored[STORED_MAX], now[STORED_MAX]; /* (LOCK held) */
            char path[1024];
            const size_t n = fread(stored, 1, sizeof(stored) - 1, f);
            int got;
            fclose(f);
            stored[n] = '\0';
            stored[strcspn(stored, "\r\n")] = '\0';
            got = stored[0] != '\0' ? resolveStored(stored, path, sizeof(path)) : -1;
            if (got == 0) {
                printf("[spm] the linked Super Paper Mario folder's access was lost: pick it again\n");
                fflush(stdout);
            } else if (got > 0 && linkLocked(path, why, sizeof(why), 0) != PORT_SPM_LINKED) {
                printf("[spm] the linked Super Paper Mario can't be read now: %s\n", why);
                fflush(stdout);
                snprintf(sSource, sizeof(sSource), "%s", path); /* (still shown: pick it again or unlink) */
            } else if (got > 0) {
                printf("[spm] the link read back: %s\n", path);
                /* an older build's absolute path (or a stale bookmark): kept as it is kept now */
                if (got == 2) {
                    saveSource();
                } else if (strncmp(stored, "bookmark:", 9) != 0) {
                    storedForm(sSource, now, sizeof(now));
                    if (strcmp(now, stored) != 0) {
                        saveSource();
                    }
                }
                fflush(stdout);
            }
        }
    }
    UNLOCK();
}

void portSpmInit(void) {
    ensure();
}

int portSpmLinked(void) {
    ensure();
    return sDisc != NULL;
}

const char* portSpmRegion(void) {
    ensure();
    return sDisc != NULL ? sRegion : "";
}

const char* portSpmGameId(void) {
    ensure();
    return sDisc != NULL ? wiiDiscGameId(sDisc) : "";
}

const char* portSpmKindName(void) {
    switch (wiiDiscKind(sDisc)) {
    case WII_DISC_FOLDER:
    case WII_DISC_LIST:
        return "Dolphin folder";
    case WII_DISC_RVZ:
        return "RVZ";
    case WII_DISC_WIA:
        return "WIA";
    default:
        return "";
    }
}

const char* portSpmSource(void) {
    ensure();
    return sSource;
}

int portSpmLinkPath(const char* path, char* why, size_t whySize) {
    int r;
    char tmp[256];
    if (why == NULL || whySize == 0) {
        why = tmp;
        whySize = sizeof(tmp);
    }
    ensure();
    if (portStateSyncOn()) {
        snprintf(why, whySize, "Not while playing online: link or unlink once the session is over.");
        return PORT_SPM_ONLINE;
    }
    if (path == NULL || path[0] == '\0') {
        snprintf(why, whySize, "%s", wiiDiscError(WII_DISC_UNREADABLE));
        return WII_DISC_UNREADABLE;
    }
#ifdef SPM_IOS
    {
        /* a file the picker gave is its copy in tmp/, which iOS purges while the app isn't running: a Super Paper
           Mario one is moved into Documents first and read there (playtest2, iPhone 11-25: unlinked on reopening) */
        static char kept[1024];
        if (portSpmIsCandidate(path) && portIosImportPicked(path, kept, sizeof(kept))) {
            printf("[spm] the picked file kept in Documents\n");
            path = kept;
        }
    }
#endif
    LOCK();
    r = linkLocked(path, why, whySize, 1);
    UNLOCK();
    if (r != PORT_SPM_LINKED) {
        printf("[spm] link refused: %s\n", why);
        fflush(stdout);
#ifdef SPM_IOS
        portIosPickedDone(path); /* (the picker's copy of what wasn't Super Paper Mario: gone; any other left) */
#endif
    }
    return r;
}

int portSpmIsCandidate(const char* path) {
    int err = WII_DISC_UNREADABLE, ok;
    WiiDisc* d;
    ensure();
    if (path == NULL || *path == 0) {
        return 0;
    }
    d = openSource(path, &err);
    ok = d != NULL && isSpm(d);
    wiiDiscClose(d);
    return ok;
}

void portSpmUnlink(void) {
    char file[1100];
    ensure();
    LOCK();
    wiiDiscClose(sDisc);
    sDisc = NULL;
    sSource[0] = sRegion[0] = '\0';
    sTrackCount = sModels = 0;
    sLastFile = -1;
    userFile(file, sizeof(file), "source.txt");
    removeFile(file);
    UNLOCK();
    printf("[spm] unlinked\n");
    fflush(stdout);
}

int portSpmFileCount(void) {
    ensure();
    return wiiDiscCount(sDisc);
}

const char* portSpmFilePath(int i) {
    ensure();
    return wiiDiscPath(sDisc, i);
}

int portSpmModelCount(void) {
    ensure();
    return sDisc != NULL ? sModels : 0;
}

int portSpmTrackCount(void) {
    ensure();
    return sDisc != NULL ? sTrackCount : 0;
}

const char* portSpmTrackName(int i) {
    return sDisc != NULL && i >= 0 && i < sTrackCount ? sTracks[i].name : "";
}

int portSpmTrackBgm(int i) {
    return sDisc != NULL && i >= 0 && i < sTrackCount ? sTracks[i].bgm : 0;
}

int portSpmMusicOn(void) {
    ensure();
    return sDisc != NULL && *sMusic != 0 && portLabOn("spm_link");
}

/* tests ($TTYD_SPM_MUSIC_CHECK="hei_01:BGM_STG1_HEI1,tou_03:BGM_ZAKO_BATTLE1"): what each track plays in each room,
   logged once at the first track asked for ("[spm] music check: ...") */
static void musicCheck(void) {
    static int sDone;
    const char* e = getenv("TTYD_SPM_MUSIC_CHECK");
    char list[1024], *item, *next;
    if (sDone || e == NULL) {
        return;
    }
    sDone = 1;
    snprintf(list, sizeof(list), "%s", e);
    for (item = list; item != NULL; item = next) {
        char path[300], name[64];
        char* colon;
        next = strchr(item, ',');
        if (next != NULL) {
            *next++ = '\0';
        }
        colon = strchr(item, ':');
        if (colon == NULL) {
            continue;
        }
        *colon = '\0';
        printf("[spm] music check: %s in %s: %s\n", colon + 1, item,
               portSpmMusicFor(bgmNamed(colon + 1), item, path, sizeof(path), name, sizeof(name)) ? name
                                                                                                  : "(the game's)");
    }
    fflush(stdout);
}

int portSpmMusicFor(int id, const char* map, char* path, size_t pathSize, char* name, size_t nameSize) {
    const Track* t;
    int i, track = 0, fit = 0;
    musicCheck();
    if (!portSpmMusicOn() || id <= 0 || id >= (int)(sizeof(sMap) / sizeof(sMap[0]))) {
        return 0;
    }
    {
        /* a place's own pick (port/place_music.h: Audio > Soundtrack, Places' music): a track by its name, or the
           game's own */
        const char* pick = portPlaceMusicPicked(PORT_PLACE_MUSIC_SPM, portBgmName(id));
        if (pick != NULL && pick[0] == '\0') {
            return 0;
        }
        for (i = 0; pick != NULL && i < sTrackCount; i++) {
            if (strcmp(sTracks[i].name, pick) == 0) {
                track = i + 1;
            }
        }
    }
    for (i = 0; track == 0 && i < sScopedCount; i++) {
        const int f = sScoped[i].bgm == id ? placeFits(sScoped[i].where, map) : 0;
        if (f > fit) {
            fit = f;
            track = sScoped[i].track;
        }
    }
    if (track == 0) {
        track = sMap[id];
    }
    if (track == 0) {
        return 0;
    }
    t = &sTracks[track - 1];
    snprintf(path, pathSize, MUSIC_PREFIX "%s", t->path);
    snprintf(name, nameSize, "%s", t->name);
    return 1;
}

int portSpmIsMusicPath(const char* path) {
    return path != NULL && strncmp(path, MUSIC_PREFIX, sizeof(MUSIC_PREFIX) - 1) == 0;
}

/* The player's own files for these streams (music_pc.c, docs/SOUND.md "Paper Mario 64 and Super Paper Mario"): the
   streams Paper Cut picks itself (the bosses' themes, the places' pins above) by a name of their own, every stream
   also by SPM_ and its name. A boss's theme by the start of its stream's name (as spm_bosses_aurora.c finds it), the
   others by the whole name. Kept as they are: renaming one renames the player's file */
static const struct {
    const char* stream;
    int prefix; /* 1: the start of the stream's name, up to an _ or its end */
    const char* file;
} kSpmFileNames[] = {
    {"btl_boss_stg1", 1, "SPM_FRACKTAIL_BATTLE"},
    {"btl_dodontas", 1, "SPM_OCHUNKS_BATTLE"},
    {"btl_boss_stg3", 1, "SPM_FRANCIS_BATTLE"},
    {"btl_manera", 1, "SPM_MIMI_BATTLE"},
    {"btl_boss_stg4", 1, "SPM_MR_L_BATTLE"},
    {"btl_demen1", 1, "SPM_DIMENTIO_BATTLE"},
    {"btl_boss_stg7", 1, "SPM_BONECHILL_BATTLE"},
    {"btl_mr_zigen1", 1, "SPM_COUNT_BLECK_BATTLE"},
    {"btl_koopa1", 1, "SPM_BOWSER_BATTLE"},
    {"map_stg1_1_44k_e_lp", 0, "SPM_LINELAND_ROAD"},
    {"map_stg3_1_e6_44k_lp", 0, "SPM_THE_BITLANDS"},
    {"map_stg3_water1_22k_lp", 0, "SPM_TILE_POOL"},
    {"map_stg4_44k_lp", 0, "SPM_OUTER_SPACE"},
    {"map_stg4_4d1_44k_lp", 0, "SPM_WHOA_ZONE"},
    {"map_stg6_44k_lp", 0, "SPM_SAMMERS_KINGDOM"},
    {"map_stg6_2_44k_lp", 0, "SPM_SAMMER_GUY_DUEL"},
    {"map_stg8_1_44k_lp", 0, "SPM_CASTLE_BLECK"},
    {"map_100f_44k_lp", 0, "SPM_FLIPSIDE_PIT"},
    {"map_yuugizyou1_e4_32k_lp", 0, "SPM_FLIPSIDE_ARCADE"},
    {"map_yuugizyou_e8_lp_32k", 0, "SPM_FLIPSIDE_ARCADE_HALL"},
    {"evt_peach_hen1_44k_lp", 0, "SPM_IN_THE_DARKNESS"},
    {"evt_mario_house1_44k_lp", 0, "SPM_MARIO_BROS_HOUSE"},
    {"evt_koopa_catsle_44k_lp", 0, "SPM_BOWSERS_CASTLE"},
    {"evt_star1_44k_lp", 0, "SPM_MEGA_STAR"},
    {"ff_areastart_44k_lp", 0, "SPM_LEVEL_START"},
    {"ff_yado1_44k_lp", 0, "SPM_INN"},
    {"sys_stage_clear_E3_lp", 0, "SPM_CHAPTER_CLEAR"},
    {"sys_gameover1_44k_lp", 0, "SPM_GAME_OVER"},
};

int portSpmMusicFileNames(const char* stream, char* named, size_t namedSize, char* plain, size_t plainSize) {
    size_t i, k;
    if (named != NULL && namedSize > 0) {
        named[0] = '\0';
    }
    if (plain != NULL && plainSize > 0) {
        plain[0] = '\0';
    }
    if (stream == NULL || stream[0] == '\0') {
        return 0;
    }
    for (i = 0; named != NULL && i < sizeof(kSpmFileNames) / sizeof(kSpmFileNames[0]); i++) {
        const size_t n = strlen(kSpmFileNames[i].stream);
        if (kSpmFileNames[i].prefix ? strncasecmp(stream, kSpmFileNames[i].stream, n) == 0 &&
                                          (stream[n] == '\0' || stream[n] == '_')
                                    : strcasecmp(stream, kSpmFileNames[i].stream) == 0) {
            snprintf(named, namedSize, "%s", kSpmFileNames[i].file);
            break;
        }
    }
    if (plain != NULL && plainSize > 4) {
        snprintf(plain, plainSize, "SPM_");
        for (k = 4; *stream != '\0' && k + 1 < plainSize; stream++) {
            plain[k++] = (char)(*stream >= 'a' && *stream <= 'z' ? *stream - 32 : *stream);
        }
        plain[k] = '\0';
    }
    return 1;
}

int portSpmMusicFileNameCount(void) {
    return (int)(sizeof(kSpmFileNames) / sizeof(kSpmFileNames[0]));
}

const char* portSpmMusicFileNameAt(int i, const char** stream) {
    if (i < 0 || i >= portSpmMusicFileNameCount()) {
        return NULL;
    }
    if (stream != NULL) {
        *stream = kSpmFileNames[i].stream;
    }
    return kSpmFileNames[i].file;
}

void* portSpmLoad(const char* path, size_t max, size_t* size) {
    unsigned char* data;
    size_t n = 0, out = 0;
    ensure();
    LOCK();
    data = sDisc != NULL ? (unsigned char*)wiiDiscLoad(sDisc, path, max, &n) : NULL;
    UNLOCK();
    if (data != NULL && wiiLzIs(data, n, max, &out)) {
        unsigned char* plain = (unsigned char*)malloc(out);
        if (plain == NULL || !wiiLzDecompress(data, n, plain, out)) {
            free(plain);
            free(data);
            return NULL;
        }
        free(data);
        data = plain;
        n = out;
    }
    if (data != NULL && size != NULL) {
        *size = n;
    }
    return data;
}

size_t portSpmReadAt(const char* path, unsigned long long off, void* buf, size_t n) {
    size_t got = 0;
    if (portSpmIsMusicPath(path)) {
        path += sizeof(MUSIC_PREFIX) - 1;
    }
    ensure();
    LOCK();
    if (sDisc != NULL) {
        if (sLastFile < 0 || strcmp(sLastPath, path) != 0) {
            sLastFile = wiiDiscFind(sDisc, path);
            snprintf(sLastPath, sizeof(sLastPath), "%s", path);
        }
        got = sLastFile >= 0 ? wiiDiscRead(sDisc, sLastFile, off, buf, n) : 0;
    }
    UNLOCK();
    return got;
}

/* Its own text (msg/<language>/global.txt: key\0value\0 ..., as TTYD's): the game's language's folder, else the
 * first the disc has (a US disc: US only). Read once a link; kept until the link changes. */
static struct {
    char source[1100]; /* the link it was read from */
    char* text;
    size_t size;
    int tried, language;
    struct {
        char key[40];
        const char* value;
    } asked[16]; /* (the keys asked for: the menu asks each frame) */
    int askedCount;
} sText;

const char* portSpmText(const char* key, int language) {
    static const char* const kDirs[6][3] = {{"JP", "JA", NULL}, {"US", "UK", "EN"}, {"GE", "DE", NULL},
                                            {"FR", NULL, NULL}, {"SP", "ES", NULL}, {"IT", NULL, NULL}};
    size_t at;
    const char* found = NULL;
    if (key == NULL || !portSpmLinked()) {
        return NULL;
    }
    if (language < 0 || language >= 6) {
        language = 1;
    }
    if (strcmp(sText.source, portSpmSource()) != 0 || language != sText.language) {
        free(sText.text);
        memset(&sText, 0, sizeof(sText));
        snprintf(sText.source, sizeof(sText.source), "%s", portSpmSource());
        sText.language = language;
    }
    if (!sText.tried) {
        const int lang = language;
        char path[64];
        int i, n;
        sText.tried = 1;
        for (i = 0; i < 3 && sText.text == NULL && kDirs[lang][i] != NULL; i++) {
            snprintf(path, sizeof(path), "/msg/%s/global.txt", kDirs[lang][i]);
            sText.text = portSpmLoad(path, 4u << 20, &sText.size);
        }
        n = portSpmFileCount();
        for (i = 0; i < n && sText.text == NULL; i++) {
            const char* p = portSpmFilePath(i);
            const size_t len = strlen(p);
            if (!strncmp(p, "/msg/", 5) && len > 16 && !strcmp(p + len - 11, "/global.txt")) {
                sText.text = portSpmLoad(p, 4u << 20, &sText.size);
            }
        }
    }
    {
        int i;
        for (i = 0; i < sText.askedCount; i++) {
            if (!strcmp(sText.asked[i].key, key)) {
                return sText.asked[i].value;
            }
        }
    }
    for (at = 0; sText.text != NULL && at < sText.size;) {
        const char* k = sText.text + at;
        const char* v;
        size_t kl = 0, vl = 0;
        while (at + kl < sText.size && k[kl] != '\0') {
            kl++;
        }
        if (at + kl + 1 >= sText.size) {
            break;
        }
        v = k + kl + 1;
        while (at + kl + 1 + vl < sText.size && v[vl] != '\0') {
            vl++;
        }
        if (at + kl + 1 + vl >= sText.size) {
            break; /* (the last value runs off the end: not a whole one) */
        }
        if (!strcmp(k, key)) {
            found = v;
            break;
        }
        at += kl + 1 + vl + 1;
    }
    {
        if (sText.askedCount < 16 && strlen(key) < sizeof(sText.asked[0].key)) {
            snprintf(sText.asked[sText.askedCount].key, sizeof(sText.asked[0].key), "%s", key);
            sText.asked[sText.askedCount++].value = found;
        }
        return found;
    }
}
