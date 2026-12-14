/* Link your Paper Mario: Sticker Star (port/include/port/sticker_star.h): the player's own decrypted .3ds/.cci/.cia
 * or extracted RomFS folder, opened through port/src/common/ctr_rom_pc.c, identified by its product code (a folder:
 * by files every release has), and read where it is. What's kept is under <user>/sticker_star/: where it is
 * (source.txt) and the track map (tracks.txt). The models are ss_models_pc.c's. */
#include "port/sticker_star.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/ctr_rom.h"
#include "port/file_write.h"
#include "port/gameplus.h"
#include "port/labs.h"
#include "port/nx_audio.h"
#include "port/practice.h"
#include "port/settings.h"
#include "port/statesync.h"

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
#define SS_IOS 1
#endif
#endif

#define MAX_TRACKS 512
#define STORED_MAX 8192 /* source.txt's line (iOS: a folder's security-scoped bookmark is over a thousand characters) */
#define MUSIC_PREFIX "ss:"
#define STREAM_MAX (96u << 20) /* (the longest, the staff roll, is 14 MB) */

typedef struct Track {
    char name[64];   /* the file's, without .bcstm */
    char path[128];
    char title[64];  /* Paper Cut's English title */
    int kind;        /* PORT_SS_TRACK_* */
    int bgm;         /* the game's track it plays for (0 none) */
} Track;

static int sReady;
static CtrRom* sRom;
static char sSource[1024];
static char sRegion[16];
static char sCode[16];
static uint64_t sTitle;
static Track* sTracks;
static int sTrackCount;
static int* sMusic;
static int sMap[2048]; /* the game's track -> its track + 1, 0 none */
static int sOverride = -1, sOverrideBattleOnly; /* portSsMusicOverride */
static int sForced = -1, sForcedBgm; /* the jukebox's pick, and the game's track that carries it */
static int sJukebox = -1;
static unsigned sGeneration; /* the link's: caches below are dropped when it changes */

/* ---- Files of this device ---- */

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
    snprintf(out, size, "%s/sticker_star/%s", portPracticeUserDir(), name);
}

static void makeDir(void) {
    char dir[1100];
    snprintf(dir, sizeof(dir), "%s/sticker_star", portPracticeUserDir());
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

/* Paper Cut's own English titles for the music streams (a name not here: made from the name itself) */
static const struct {
    const char* name;
    const char* title;
} kTitles[] = {
    {"STRM_BGM_TITLE", "Title Screen"},
    {"STRM_BGM_EVT_OPENING", "Opening: the Sticker Fest"},
    {"STRM_BGM_MAP_TOWN1", "Decalburg"},
    {"STRM_BGM_MAP_TOWN1_DESTROYED", "Decalburg in Ruins"},
    {"SEQ_BGM_FF_TOWN1", "Decalburg Fanfare"},
    {"STRM_BGM_MAP_PORTTOWN", "Port Prisma"},
    {"STRM_BGM_MAP_SHOP", "Shop"},
    {"STRM_BGM_MAP_MUSIUM", "Sticker Museum"},
    {"STRM_BGM_FF_MUSIUM", "Sticker Museum Fanfare"},
    {"SEQ_BGM_FF_MUSEUM_GOOD", "Sticker Museum: a Good Find"},
    {"STRM_BGM_WORLDMAP_GRASS", "World Map: Grasslands"},
    {"STRM_BGM_WORLDMAP_DESERT", "World Map: Desert"},
    {"STRM_BGM_WORLDMAP_FOREST", "World Map: Forest"},
    {"STRM_BGM_WORLDMAP_SNOW", "World Map: Snow"},
    {"STRM_BGM_WORLDMAP_JUNGLE", "World Map: Jungle"},
    {"STRM_BGM_WORLDMAP_KOOPA", "World Map: Bowser's Sky Castle"},
    {"STRM_BGM_MAP_FIELD_GRASS", "Grasslands"},
    {"STRM_BGM_MAP_FIELD_TORIDE", "Fortress"},
    {"STRM_BGM_MAP_FIELD_DESERT", "Desert"},
    {"STRM_BGM_MAP_DESERT_DIG", "Desert Dig"},
    {"STRM_BGM_MAP_OASIS", "Oasis"},
    {"STRM_BGM_MAP_FOREST", "Forest"},
    {"STRM_BGM_MAP_FOREST_CLEANUP", "Forest, Restored"},
    {"STRM_BGM_MAP_HORROR", "Gloomy Woods"},
    {"STRM_BGM_MAP_TERESA", "Enigmansion"},
    {"STRM_BGM_MAP_TERESA_CLEANUP", "Enigmansion, Quiet"},
    {"STRM_BGM_MAP_SNOW_MOUNTAIN", "Snow Mountain"},
    {"STRM_BGM_MAP_SNOW_MOUNTAIN2", "Snow Mountain Peak"},
    {"STRM_BGM_MAP_JUNGLE", "Jungle"},
    {"STRM_BGM_MAP_VOLCANO", "Volcano"},
    {"STRM_BGM_MAP_UNDERGROUND", "Underground"},
    {"STRM_BGM_MAP_LIFT", "Lift Ride"},
    {"STRM_BGM_MAP_TRUCK", "Mine Cart Ride"},
    {"STRM_BGM_MAP_WANWAN_DIG", "Chain Chomp Dig"},
    {"STRM_BGM_MAP_FIELD_KOOPAJR_SHIP", "Bowser Jr.'s Flotilla"},
    {"SEQ_BGM_MAP_PEPALYZE", "Paperize"},
    {"STRM_BGM_NORMAL_BATTLE_NORMAL", "Battle"},
    {"STRM_BGM_NORMAL_BATTLE_PINCH", "Battle, in a Pinch"},
    {"STRM_BGM_MIDDLE_BOSS_BATTLE_NORMAL", "Midboss Battle"},
    {"STRM_BGM_MIDDLE_BOSS_BATTLE_PINCH", "Midboss Battle, in a Pinch"},
    {"STRM_BGM_BOSS_BATTLE_NORMAL", "Boss Battle"},
    {"STRM_BGM_BOSS_BATTLE_PINCH", "Boss Battle, in a Pinch"},
    {"STRM_BGM_BOSS_BATTLE_2_NORMAL", "Boss Battle 2"},
    {"STRM_BGM_BOSS_BATTLE_2_PINCH", "Boss Battle 2, in a Pinch"},
    {"STRM_BGM_BOSS_BATTLE_3_INTRO", "Boss Battle 3: Intro"},
    {"STRM_BGM_BOSS_BATTLE_3_MARIO", "Boss Battle 3: Mario's Turn"},
    {"STRM_BGM_BOSS_BATTLE_3_NORMAL1", "Boss Battle 3, Part 1"},
    {"STRM_BGM_BOSS_BATTLE_3_NORMAL1_2", "Boss Battle 3, Part 1b"},
    {"STRM_BGM_BOSS_BATTLE_3_NORMAL2", "Boss Battle 3, Part 2"},
    {"STRM_BGM_BOSS_BATTLE_3_NORMAL3", "Boss Battle 3, Part 3"},
    {"STRM_BGM_BOSS_BATTLE_3_NORMAL4", "Boss Battle 3, Part 4"},
    {"STRM_BGM_BOSS_BATTLE4_NORMAL", "Boss Battle 4"},
    {"STRM_BGM_BOSS_BATTLE4_PINCH", "Boss Battle 4, in a Pinch"},
    {"STRM_BGM_BOSS_BATTLE_5_NORMAL", "Boss Battle 5"},
    {"STRM_BGM_BOSS_BATTLE_5_PINCH", "Boss Battle 5, in a Pinch"},
    {"STRM_BGM_HANACHAN_BATTLE_NORMAL", "Wiggler Battle"},
    {"STRM_BGM_HANACHAN_BATTLE_PINCH", "Wiggler Battle, in a Pinch"},
    {"STRM_BGM_KAMEK_BATTLE", "Kamek Battle"},
    {"STRM_BGM_KAMEK_BATTLE_PINCH", "Kamek Battle, in a Pinch"},
    {"STRM_BGM_KOOPA_JR_BATTLE", "Bowser Jr. Battle"},
    {"STRM_BGM_KOOPA_JR_BATTLE_PINCH", "Bowser Jr. Battle, in a Pinch"},
    {"STRM_BGM_KOOPA_BATTLE", "Bowser Battle"},
    {"STRM_BGM_KOOPA_BATTLE_PINCH", "Bowser Battle, in a Pinch"},
    {"STRM_BGM_KOOPA_BATTLE2", "Bowser Battle, Final"},
    {"STRM_BGM_KOOPA_BATTLE2_PINCH", "Bowser Battle, Final, in a Pinch"},
    {"STRM_BGM_BATTLE_WIN", "Victory"},
    {"STRM_BGM_BATTLE_WIN_PERFECT", "Perfect Victory"},
    {"STRM_BGM_NORMAL_BATTLE_N_INTRO1", "Battle Intro 1"},
    {"STRM_BGM_NORMAL_BATTLE_N_INTRO2", "Battle Intro 2"},
    {"STRM_BGM_NORMAL_BATTLE_F_INTRO1", "Battle Intro: First Strike 1"},
    {"STRM_BGM_NORMAL_BATTLE_F_INTRO2", "Battle Intro: First Strike 2"},
    {"STRM_BGM_NORMAL_BATTLE_E_INTRO1", "Battle Intro: Ambushed 1"},
    {"STRM_BGM_NORMAL_BATTLE_E_INTRO2", "Battle Intro: Ambushed 2"},
    {"STRM_BGM_EVT_LUCIE", "Kersti's Theme"},
    {"SEQ_BGM_FF_LUCY_SLOT_OPEN", "Kersti: a New Slot"},
    {"STRM_BGM_EVT_KOOPA", "Bowser's Theme"},
    {"STRM_BGM_EVT_KOOPA2", "Bowser Appears"},
    {"STRM_BGM_EVT_KOOPA_JR", "Bowser Jr.'s Theme"},
    {"SEQ_BGM_FF_PEPALYZE_KOOPA_JR", "Bowser Jr. Paperized"},
    {"STRM_BGM_EVT_KAMEK", "Kamek's Theme"},
    {"STRM_BGM_EVT_HANACHAN", "Wiggler's Theme"},
    {"STRM_BGM_EVT_HANACHAN_ADULT", "Wiggler, Grown Up"},
    {"STRM_BGM_EVT_HANACHAN_ANGRY", "Wiggler, Angry"},
    {"STRM_BGM_EVT_HANACHAN_DIARY", "Wiggler's Diary"},
    {"STRM_BGM_EVT_HANACHAN_ESCAPE", "Wiggler Runs Off"},
    {"STRM_BGM_FF_HANACHAN_PICK_UP", "Wiggler Found"},
    {"STRM_BGM_EVT_CATHERINE1", "Birdo's Theme"},
    {"STRM_BGM_EVT_CATHERINE_RECORD", "Birdo's Record"},
    {"STRM_BGM_EVT_GESSO_APPEAR", "Blooper Appears"},
    {"STRM_BGM_EVT_GESO_GUITAR", "Blooper's Guitar"},
    {"STRM_BGM_EVT_PUKUPUKU_APPEAR", "Cheep Cheep Appears"},
    {"STRM_BGM_EVT_PUKUPUKU_DOTABATA", "Cheep Cheep Chaos"},
    {"STRM_BGM_WANWAN_DOTABATA", "Chain Chomp Chaos"},
    {"STRM_BGM_EVT_DOTABATA", "Commotion"},
    {"STRM_BGM_EVT_KINPAKU", "Tension"},
    {"STRM_BGM_EVT_BAKUBAKU", "Gulp"},
    {"STRM_BGM_EVT_PATAPATA3", "Paratroopa"},
    {"STRM_BGM_EVT_TERESA_BOSS", "Boo Boss"},
    {"STRM_BGM_EVT_TERESA_PARTY", "Boo Party"},
    {"STRM_BGM_EVT_TEREXILE", "Boos Gone"},
    {"STRM_BGM_TERESA_BOOK", "The Boos' Book"},
    {"STRM_BGM_EVT_FF_TERESA_BOOK_GET", "The Boos' Book Found"},
    {"STRM_BGM_EVT_QUIZ", "Quiz Show"},
    {"STRM_BGM_EVT_QUIZ_INTERBAL", "Quiz Show Break"},
    {"STRM_BGM_EVT_QUIZ_QUESTION1", "Quiz Question 1"},
    {"STRM_BGM_EVT_QUIZ_QUESTION2", "Quiz Question 2"},
    {"STRM_BGM_EVT_QUIZ_QUESTION3", "Quiz Question 3"},
    {"STRM_BGM_FF_QUIZ1", "Quiz: Right"},
    {"STRM_BGM_FF_QUIZ2", "Quiz: Wrong"},
    {"STRM_BGM_FF_QUIZ3", "Quiz: Time"},
    {"STRM_BGM_EVT_MINIGAME", "Minigame"},
    {"STRM_BGM_EVT_PAGE_GET", "Royal Sticker Get"},
    {"STRM_BGM_KIRA_MARIO", "Sparkling Mario"},
    {"STRM_BGM_STAR", "Starman"},
    {"STRM_BGM_KINOPIO_ROLL_PUSH", "Toad Roll"},
    {"SEQ_BGM_EVT_KINOPIO_KURUKURU", "Toads Spinning"},
    {"SEQ_BGM_EVT_KURIBO5", "Goombas"},
    {"SEQ_BGM_EVT_MONOART", "Things Come Alive"},
    {"SEQ_BGM_KOOPA_CORP1", "Bowser's Troops"},
    {"STRM_BGM_EVT_ENDING", "Ending"},
    {"STRM_BGM_EVT_ENDING_CYM", "Ending, Cymbal"},
    {"STRM_BGM_STAFFROLL", "Staff Credits"},
    {"STRM_BGM_FF_WORLD_CLEAR", "World Clear"},
    {"SEQ_BGM_FF_STAGE_CLEAR", "Level Clear"},
    {"SEQ_BGM_FF_GAMEOVER", "Game Over"},
    {"STRM_BGM_FF_SEAL_GET", "Sticker Get"},
    {"STRM_BGM_FF_ITEMGET_BIG", "Big Find"},
    {"SEQ_BGM_FF_SKILL_GET", "New Skill"},
    {"STRM_BGM_FF_MARIO", "Mario Fanfare"},
    {"STRM_BGM_FF_KOOPA_CASTLE", "Bowser's Castle Fanfare"},
    {"STRM_BGM_FF_DISAPPOINTED", "Disappointed"},
    {"STRM_BGM_FF_SOLVE_RIDDLE", "Puzzle Solved"},
    {"SEQ_BGM_FF_SOLVE_RIDDLE", "Puzzle Solved, Short"},
    {"STRM_BGM_FF_SOLVE_RIDDLE_TOWER", "Puzzle Solved: the Tower"},
    {"STRM_BGM_EVT_FF_IMPACT1", "Shock 1"},
    {"STRM_BGM_EVT_FF_IMPACT2", "Shock 2"},
    {"STRM_BGM_EVT_FF_IMPACT3", "Shock 3"},
    {"STRM_BGM_EVT_FF_IMPACT_NEWSPAPER", "Shock: the News"},
    {"STRM_BGM_EVT_FF_IMPACT_TERESA", "Shock: a Boo"},
    {"STRM_BGM_BTL_ELECTRIC_FAN", "Thing: Fan"},
    {"STRM_EVT_CASTLE_APPEAR", "Bowser's Castle Appears"},
    {"STRM_EVT_KOOPA_2ND", "Bowser Returns"},
    {"STRM_W6_EVT_PEPERIZE", "Paperize: World 6"},
};

/* Japanese words in the Things' names, in English */
static const struct {
    const char* word;
    const char* english;
} kThingWords[] = {
    {"AIRCON", "Air Conditioner"}, {"BED_LULLABY", "Bed Lullaby"},   {"BOOMBOX", "Boombox"},
    {"CLEANER", "Vacuum"},         {"DRUMKAN", "Drum Can"},         {"DRYER", "Hair Dryer"},
    {"DUCK", "Rubber Duck"},       {"FIRE_LENS_IGN", "Magnifying Glass"}, {"FIRE_LIGHTER", "Lighter"},
    {"FIRE_MATCH", "Matches"},     {"FISHHOOK", "Fishhook"},        {"FUIGO", "Bellows"},
    {"HANDYCLEANER", "Hand Vacuum"}, {"HEEL", "High Heel"},         {"ITTOKAN", "Big Can"},
    {"OILHEATER", "Oil Heater"},   {"PILLOW_LULLABY", "Pillow Lullaby"}, {"PRINCE_LULLABY", "Lullaby"},
    {"REFRIGERATOR", "Refrigerator"}, {"TARAI", "Washtub"},         {"TOROPHI", "Trophy"},
    {"TRUMPETS", "Trumpet"},       {"VIBRATION_DRILL", "Drill"},    {"VIBRATION_MOBILE", "Phone"},
    {"WATERPISTOL", "Squirt Gun"}, {"WATERPOT", "Watering Can"},    {"WATERTAP", "Faucet"},
};

static int startsWith(const char* s, const char* part) {
    return strncmp(s, part, strlen(part)) == 0;
}

static int contains(const char* s, const char* part) {
    return strstr(s, part) != NULL;
}

/* 1 if a stream of sound/stream/ named name is music (not an ambience, a sound effect or a scene's noise) */
static int isMusic(const char* name) {
    return startsWith(name, "STRM_BGM_") || startsWith(name, "SEQ_BGM_") || startsWith(name, "STRM_BTL_M_ART_") ||
           startsWith(name, "STRM_EVT_") || startsWith(name, "STRM_FF_") || startsWith(name, "STRM_W6_EVT_");
}

static int kindOfName(const char* n) {
    if (contains(n, "_M_ART_") || contains(n, "ELECTRIC_FAN")) {
        return PORT_SS_TRACK_THING;
    }
    if (contains(n, "_FF_") || startsWith(n, "STRM_FF_") || startsWith(n, "STRM_EVT_") || contains(n, "_INTRO") ||
        contains(n, "BATTLE_WIN") || contains(n, "W6_EVT")) {
        return PORT_SS_TRACK_JINGLE;
    }
    if (contains(n, "NORMAL_BATTLE") || contains(n, "MIDDLE_BOSS")) {
        return PORT_SS_TRACK_BATTLE;
    }
    if (contains(n, "BATTLE")) {
        return PORT_SS_TRACK_BOSS;
    }
    if (contains(n, "_MAP_") || contains(n, "WORLDMAP")) {
        return PORT_SS_TRACK_FIELD;
    }
    return PORT_SS_TRACK_SCENE;
}

/* "BALLOON_1" -> "Balloon 1" (words capitalised, '_' a space) appended to out */
static void titleCase(const char* in, char* out, size_t size) {
    size_t n = strlen(out);
    int start = 1;
    for (; *in != '\0' && n + 1 < size; in++) {
        char c = *in;
        if (c == '_') {
            out[n++] = ' ';
            start = 1;
            continue;
        }
        out[n++] = start ? c : (char)(c >= 'A' && c <= 'Z' ? c + 32 : c);
        start = 0;
    }
    out[n] = '\0';
}

static void titleOf(const char* name, char* out, size_t size) {
    size_t i;
    const char* rest;
    for (i = 0; i < sizeof(kTitles) / sizeof(kTitles[0]); i++) {
        if (strcmp(kTitles[i].name, name) == 0) {
            snprintf(out, size, "%s", kTitles[i].title);
            return;
        }
    }
    out[0] = '\0';
    rest = strstr(name, "M_ART_");
    if (rest != NULL) {
        rest += 6;
        snprintf(out, size, "Thing: ");
        for (i = 0; i < sizeof(kThingWords) / sizeof(kThingWords[0]); i++) {
            const size_t k = strlen(kThingWords[i].word);
            if (strncmp(rest, kThingWords[i].word, k) == 0) {
                snprintf(out + strlen(out), size - strlen(out), "%s", kThingWords[i].english);
                rest += k;
                break;
            }
        }
        titleCase(rest, out, size);
        if (startsWith(name, "STRM_BTL_")) {
            snprintf(out + strlen(out), size - strlen(out), " (battle)");
        }
        return;
    }
    rest = startsWith(name, "STRM_BGM_") ? name + 9 : startsWith(name, "SEQ_BGM_") ? name + 8
         : startsWith(name, "STRM_") ? name + 5 : name;
    titleCase(rest, out, size);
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

static int trackNamed(const char* name) {
    int i;
    for (i = 0; i < sTrackCount; i++) {
        if (strcasecmp(sTracks[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* The default map: each of the game's places and fights with a Sticker Star track that fits it (the game's own plays
   for the rest). "M_" tracks (the same theme in its quieter form) as their own. */
static const struct {
    const char* bgm;
    const char* track;
} kDefaults[] = {
    /* Rogueport and under it */
    {"BGM_STG0_GOR1", "STRM_BGM_MAP_PORTTOWN"},
    {"BGM_STG0_TIK1", "STRM_BGM_MAP_UNDERGROUND"},
    {"BGM_STG0_TIK2", "STRM_BGM_MAP_UNDERGROUND"},
    {"BGM_STG0_CSN1", "STRM_BGM_EVT_MINIGAME"},
    {"BGM_STG0_100DN1", "STRM_BGM_MAP_WANWAN_DIG"},
    /* chapter 1: Petal Meadows, Petalburg, the Shhwonk Fortress, Hooktail Castle */
    {"BGM_STG1_HEI1", "STRM_BGM_MAP_FIELD_GRASS"},
    {"BGM_STG1_NOK1", "STRM_BGM_MAP_TOWN1"},
    {"BGM_STG1_TORIDE1", "STRM_BGM_MAP_FIELD_TORIDE"},
    {"BGM_STG1_GON1", "STRM_BGM_MAP_FIELD_TORIDE"},
    /* chapter 2: the Boggly Woods, the Great Tree */
    {"BGM_STG2_WIN1", "STRM_BGM_MAP_FOREST"},
    {"BGM_STG2_MRI1", "STRM_BGM_MAP_FOREST_CLEANUP"},
    {"BGM_STG2_MRI2", "STRM_BGM_MAP_FOREST_CLEANUP"},
    /* chapter 3: Glitzville and the Glitz Pit */
    {"BGM_STG3_TOU1", "STRM_BGM_MAP_OASIS"},
    {"BGM_STG3_TOU2", "STRM_BGM_EVT_QUIZ"},
    {"BGM_STG3_URN1", "STRM_BGM_MAP_DESERT_DIG"},
    /* chapter 4: Twilight Town, the trail, Creepy Steeple */
    {"BGM_STG4_USU1", "STRM_BGM_MAP_HORROR"},
    {"BGM_STG4_GRA1", "STRM_BGM_MAP_TERESA_CLEANUP"},
    {"BGM_STG4_JIN1", "STRM_BGM_MAP_TERESA"},
    /* chapter 5: Keelhaul Key, the Pirate's Grotto */
    {"BGM_STG5_MUJ1", "STRM_BGM_MAP_JUNGLE"},
    {"BGM_STG5_DOU1", "STRM_BGM_MAP_UNDERGROUND"},
    /* chapter 6: Riverside Station, the Excess Express, Poshley Heights */
    {"BGM_STG6_EKI1", "STRM_BGM_MAP_LIFT"},
    {"BGM_STG6_HOM1", "STRM_BGM_MAP_LIFT"},
    {"BGM_STG6_RSH1", "STRM_BGM_MAP_TRUCK"},
    {"BGM_STG6_RSH2", "STRM_BGM_MAP_TRUCK"},
    {"BGM_STG6_RSH3", "STRM_BGM_MAP_TRUCK"},
    {"BGM_STG6_PIK1", "STRM_BGM_MAP_SHOP"},
    {"BGM_STG6_PIK2", "STRM_BGM_MAP_SHOP"},
    /* chapter 7: Fahr Outpost, the Moon, the X-Naut Fortress */
    {"BGM_STG7_BOM1", "STRM_BGM_MAP_SNOW_MOUNTAIN"},
    {"BGM_STG7_MON1", "STRM_BGM_MAP_SNOW_MOUNTAIN2"},
    {"BGM_STG7_DUN1", "STRM_BGM_MAP_FIELD_KOOPAJR_SHIP"},
    {"BGM_STG7_DUN2", "STRM_BGM_MAP_FIELD_KOOPAJR_SHIP"},
    /* chapter 8: the Palace of Shadow */
    {"BGM_STG8_LST1", "STRM_BGM_MAP_VOLCANO"},
    {"BGM_STG8_LST2", "STRM_BGM_MAP_VOLCANO"},
    {"BGM_STG8_LST3", "STRM_BGM_MAP_VOLCANO"},
    /* Bowser's interludes */
    {"BGM_STGK_CASTLE1", "STRM_BGM_EVT_KOOPA"},
    {"BGM_STGK_FIELD1", "STRM_BGM_MAP_FIELD_GRASS"},
    {"BGM_STGK_FIELD1_UP1", "STRM_BGM_MAP_FIELD_GRASS"},
    {"BGM_STGK_FIELD1_UP2", "STRM_BGM_MAP_FIELD_GRASS"},
    {"BGM_STGK_FIELD2", "STRM_BGM_STAR"},
    {"BGM_STGK_FIELD3", "STRM_BGM_MAP_JUNGLE"},
    {"BGM_STGK_FIELD3_UP1", "STRM_BGM_MAP_JUNGLE"},
    {"BGM_STGK_FIELD4", "STRM_BGM_MAP_FIELD_DESERT"},
    {"BGM_STGK_FIELD4_UP1", "STRM_BGM_MAP_FIELD_DESERT"},
    /* fights */
    {"BGM_ZAKO_BATTLE1", "STRM_BGM_NORMAL_BATTLE_NORMAL"},
    {"BGM_KOBOSS_BATTLE1", "STRM_BGM_MIDDLE_BOSS_BATTLE_NORMAL"},
    {"BGM_CHUBOSS_BATTLE1", "STRM_BGM_BOSS_BATTLE_2_NORMAL"},
    {"BGM_BOSS_STG1_GONBABA1", "STRM_BGM_BOSS_BATTLE_NORMAL"},
    {"BGM_BOSS_STG3_3RDLEADER1", "STRM_BGM_BOSS_BATTLE4_NORMAL"},
    {"BGM_BOSS_STG3_3WOMEN1", "STRM_BGM_BOSS_BATTLE4_NORMAL"},
    {"BGM_BOSS_STG3_CHAMP1", "STRM_BGM_BOSS_BATTLE4_NORMAL"},
    {"BGM_BOSS_STG3_GANCE1", "STRM_BGM_BOSS_BATTLE_5_NORMAL"},
    {"BGM_BOSS_STG4_FAKEMARIO1", "STRM_BGM_BOSS_BATTLE_3_MARIO"},
    {"BGM_BOSS_STG4_RUNPELL1", "STRM_BGM_BOSS_BATTLE_3_MARIO"},
    {"BGM_BOSS_STG5_KORTESS1", "STRM_BGM_BOSS_BATTLE_5_NORMAL"},
    {"BGM_BOSS_STG5_SHIP1", "STRM_BGM_BOSS_BATTLE_5_NORMAL"},
    {"BGM_BOSS_STG6_GREAT_MOAMOA1", "STRM_BGM_BOSS_BATTLE_NORMAL"},
    {"BGM_BOSS_STG8_3RDHEAD1", "STRM_BGM_KAMEK_BATTLE"},
    {"BGM_BOSS_STG8_WITCH", "STRM_BGM_KAMEK_BATTLE"},
    {"BGM_BOSS_STG8_KOOPA", "STRM_BGM_KOOPA_BATTLE"},
    {"BGM_BOSS_STG8_LAST_BOSS1", "STRM_BGM_KOOPA_BATTLE"},
    {"BGM_BOSS_STG8_LAST_BOSS2", "STRM_BGM_KOOPA_BATTLE2"},
    {"BGM_BATTLE_WIN1", "STRM_BGM_BATTLE_WIN"},
    {"BGM_BATTLE_WIN2", "STRM_BGM_BATTLE_WIN_PERFECT"},
    {"BGM_BATTLE_WIN3", "STRM_BGM_BATTLE_WIN"},
    {"BGM_BATTLE_LOSE1", "SEQ_BGM_FF_GAMEOVER"},
    /* scenes and fanfares */
    {"BGM_TITLE1", "STRM_BGM_TITLE"},
    {"BGM_OPENING1", "STRM_BGM_EVT_OPENING"},
    {"BGM_STAFF_ROLL1", "STRM_BGM_STAFFROLL"},
    {"BGM_ENDING1", "STRM_BGM_EVT_ENDING"},
    {"BGM_EVT_KUPPA1", "STRM_BGM_EVT_KOOPA"},
    {"BGM_EVT_KUPPA2", "STRM_BGM_EVT_KOOPA2"},
    {"BGM_EVT_3RD_ENEMY", "STRM_BGM_EVT_KOOPA_JR"},
    {"BGM_EVT_WITCH1", "STRM_BGM_EVT_KAMEK"},
    {"BGM_EVT_QUIZ1", "STRM_BGM_EVT_QUIZ"},
    {"BGM_EVT_QUIZ2", "STRM_BGM_EVT_QUIZ_INTERBAL"},
    {"BGM_EVT_MINIGAME1", "STRM_BGM_EVT_MINIGAME"},
    {"BGM_EVT_DANGER1", "STRM_BGM_EVT_KINPAKU"},
    {"BGM_EVT_DANGER2", "STRM_BGM_EVT_KINPAKU"},
    {"BGM_EVT_DANGER3", "STRM_BGM_EVT_DOTABATA"},
    {"BGM_EVT_DANGER4", "STRM_BGM_EVT_DOTABATA"},
    {"BGM_EVT_STAGE_CLEAR1", "SEQ_BGM_FF_STAGE_CLEAR"},
    {"BGM_FF_GET_ITEM1", "STRM_BGM_FF_SEAL_GET"},
    {"BGM_FF_GET_IMPORTANT_ITEM1", "STRM_BGM_FF_ITEMGET_BIG"},
    {"BGM_FF_GET_KEYITEM1", "STRM_BGM_FF_ITEMGET_BIG"},
    {"BGM_FF_GET_STARSTONE1", "STRM_BGM_FF_WORLD_CLEAR"},
    {"BGM_FF_GET_PARTY1", "STRM_BGM_FF_MARIO"},
};

static void defaultMap(void) {
    size_t i;
    for (i = 0; i < sizeof(kDefaults) / sizeof(kDefaults[0]); i++) {
        const int bgm = bgmNamed(kDefaults[i].bgm);
        const int t = trackNamed(kDefaults[i].track);
        char quiet[64];
        int m;
        if (bgm <= 0 || bgm >= (int)(sizeof(sMap) / sizeof(sMap[0])) || t < 0) {
            continue;
        }
        sMap[bgm] = t + 1;
        snprintf(quiet, sizeof(quiet), "BGM_M_%s", kDefaults[i].bgm + 4); /* (its quieter form, BGM_M_STG1_HEI1) */
        m = bgmNamed(quiet);
        if (m > 0 && m < (int)(sizeof(sMap) / sizeof(sMap[0]))) {
            sMap[m] = t + 1;
        }
    }
}

/* tracks.txt: "BGM_STG1_HEI1 = STRM_BGM_MAP_FIELD_GRASS" ("#" comments); a track named twice plays the last */
static int readMap(void) {
    char file[1100], line[512];
    FILE* f;
    userFile(file, sizeof(file), "tracks.txt");
    f = openUtf8(file, "r");
    if (f == NULL) {
        return 0;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char gc[64], name[128];
        char* eq;
        int bgm, t;
        line[strcspn(line, "#\r\n")] = '\0';
        eq = strchr(line, '=');
        if (eq == NULL || sscanf(line, " %63[^= \t]", gc) != 1 || sscanf(eq + 1, " %127s", name) != 1) {
            continue;
        }
        bgm = bgmNamed(gc);
        t = trackNamed(name);
        if (bgm > 0 && bgm < (int)(sizeof(sMap) / sizeof(sMap[0])) && t >= 0) {
            sMap[bgm] = t + 1;
        }
    }
    fclose(f);
    return 1;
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
    fprintf(f, "# Paper Cut: which of Sticker Star's tracks plays for each of the game's tracks\n"
               "# (Settings > Audio > Soundtrack: Sticker Star's). A line: BGM_STG1_HEI1 = <track name>.\n"
               "# Lines starting # are left out. Delete this file to have it made again.\n\n");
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
    fprintf(f, "\n# Its tracks:\n");
    for (k = 0; k < sTrackCount; k++) {
        fprintf(f, "#   %-40s %s\n", sTracks[k].name, sTracks[k].title);
    }
    portFileWriteClose(f, file);
}

static int compareTracks(const void* a, const void* b) {
    const Track* x = (const Track*)a;
    const Track* y = (const Track*)b;
    return x->kind != y->kind ? x->kind - y->kind : strcasecmp(x->title, y->title);
}

static void indexMusic(void) {
    int i, n = ctrRomCount(sRom);
    sTrackCount = 0;
    memset(sMap, 0, sizeof(sMap));
    if (sTracks == NULL) {
        sTracks = (Track*)calloc(MAX_TRACKS, sizeof(Track));
        if (sTracks == NULL) {
            return;
        }
    }
    for (i = 0; i < n && sTrackCount < MAX_TRACKS; i++) {
        const char* p = ctrRomPath(sRom, i);
        const size_t len = strlen(p);
        const char* base = strrchr(p, '/');
        Track* t;
        char name[64];
        base = base != NULL ? base + 1 : p;
        if (strncasecmp(p, "/sound/stream/", 14) != 0 || len < 7 || strcasecmp(p + len - 6, ".bcstm") != 0 ||
            len >= sizeof(sTracks[0].path) || strlen(base) - 6 >= sizeof(name)) {
            continue;
        }
        snprintf(name, sizeof(name), "%.*s", (int)(strlen(base) - 6), base);
        if (!isMusic(name)) {
            continue;
        }
        t = &sTracks[sTrackCount++];
        snprintf(t->name, sizeof(t->name), "%s", name);
        snprintf(t->path, sizeof(t->path), "%s", p);
        titleOf(name, t->title, sizeof(t->title));
        t->kind = kindOfName(name);
        t->bgm = 0;
    }
    qsort(sTracks, (size_t)sTrackCount, sizeof(Track), compareTracks); /* (by kind, then title: the jukebox's order) */
    if (!readMap()) {
        defaultMap();
        if (sTrackCount > 0) {
            writeMap();
        }
    }
    for (i = 1; i < (int)(sizeof(sMap) / sizeof(sMap[0])); i++) {
        if (sMap[i] != 0 && sTracks[sMap[i] - 1].bgm == 0) {
            sTracks[sMap[i] - 1].bgm = i;
        }
    }
}

/* ---- The link ---- */

static const char* regionOfCode(const char* code) {
    /* "CTR-P-AG5E": the last letter */
    const size_t n = strlen(code);
    switch (n > 0 ? code[n - 1] : 0) {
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

/* a folder's release, from its text's folders ("US_English") */
static const char* regionOfFolder(CtrRom* r) {
    int i, n = ctrRomCount(r);
    for (i = 0; i < n; i++) {
        const char* p = ctrRomPath(r, i);
        if (strncasecmp(p, "/messages/", 10) == 0) {
            p += 10;
            return strncasecmp(p, "US_", 3) == 0   ? "US"
                   : strncasecmp(p, "EU_", 3) == 0 ? "Europe"
                   : strncasecmp(p, "JP_", 3) == 0 ? "Japan"
                   : strncasecmp(p, "KR_", 3) == 0 ? "Korea"
                                                   : "";
        }
    }
    return "";
}

/* the opened game is Sticker Star: its product code ("CTR-P-AG5E"), else (a folder) files every release has */
static int isSs(CtrRom* r) {
    const char* code = ctrRomProductCode(r);
    if (code[0] != '\0') {
        return strstr(code, "AG5") != NULL;
    }
    return ctrRomFind(r, "/sound/stream/STRM_BGM_TITLE.bcstm") >= 0 && ctrRomFind(r, "/Graphics/party/p_lucie02.bcrez") >= 0;
}

#ifdef __ANDROID__
/* a picked folder (a content:// tree): its files listed, by their paths under it */
static CtrRom* openTree(const char* tree) {
    char* list = portAndroidListTree(tree);
    const char** names;
    const char** docs;
    int count = 0, cap = 0;
    char* line;
    CtrRom* r;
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
            char* rel = strchr(tab + 1, '\t');
            *tab = '\0';
            if (rel != NULL) {
                *rel++ = '\0';
            }
            names[count] = rel != NULL && *rel != '\0' ? rel : line;
            docs[count] = tab + 1;
            count++;
        }
        if (nl == NULL) {
            break;
        }
        line = nl + 1;
    }
    r = names != NULL && docs != NULL ? ctrRomOpenList(names, docs, count) : NULL;
    free(names);
    free(docs);
    free(list);
    return r;
}
#endif

static CtrRom* openSource(const char* path, int* err) {
#ifdef __ANDROID__
    if (PORT_ANDROID_IS_CONTENT_URI(path) && strstr(path, "/tree/") != NULL) {
        CtrRom* r = openTree(path);
        *err = r != NULL ? CTR_ROM_OK : CTR_ROM_UNREADABLE;
        return r;
    }
#endif
    return ctrRomOpen(path, err);
}

static int outcomeOf(int err) {
    switch (err) {
    case CTR_ROM_ENCRYPTED:
        return PORT_SS_ENCRYPTED;
    case CTR_ROM_NOT_3DS:
        return PORT_SS_NOT_3DS;
    case CTR_ROM_DAMAGED:
        return PORT_SS_DAMAGED;
    default:
        return PORT_SS_UNREADABLE;
    }
}

const char* portSsError(int outcome) {
    switch (outcome) {
    case PORT_SS_LINKED:
        return "Linked.";
    case PORT_SS_ENCRYPTED:
        return "That file's game data is encrypted, so Paper Cut can't read it. Pick a decrypted .3ds or .cia made "
               "from your own game, or the RomFS folder you extracted from it.";
    case PORT_SS_NOT_3DS:
        return "That isn't a 3DS game file or a RomFS folder.";
    case PORT_SS_NOT_SS:
        return "That isn't Paper Mario: Sticker Star.";
    case PORT_SS_DAMAGED:
        return "That file is damaged or cut short.";
    case PORT_SS_ONLINE:
        return "Not while playing online: link or unlink once the session is over.";
    default:
        return "That can't be read.";
    }
}

#ifndef SS_IOS
static size_t userDirLength(const char* user) {
    size_t n = strlen(user);
    while (n > 1 && (user[n - 1] == '/' || user[n - 1] == '\\')) {
        n--;
    }
    return n;
}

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

/* What source.txt keeps for path, so the link outlives a moved folder (as spm_pc.c's): iOS a path in the app's
 * container relative to it, a picked folder outside it as a security-scoped bookmark; elsewhere a path in the user
 * folder relative to it ("{user}/sticker_star_romfs"), any other as it is. */
static void storedForm(const char* path, char* out, size_t size) {
#ifdef SS_IOS
    struct stat st;
    portIosStorePath(path, out, size);
    if (strncmp(out, "~/", 2) != 0 && stat(path, &st) == 0 && S_ISDIR(st.st_mode)) {
        static char mark[STORED_MAX];
        if (portIosFolderBookmark(path, mark, sizeof(mark) - 10)) {
            snprintf(out, size, "bookmark:%s", mark);
        } else {
            printf("[ss] no bookmark for the folder: it reads now, but must be picked again after a restart\n");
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

static int resolveStored(const char* stored, char* out, size_t size) {
#ifdef SS_IOS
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
    printf("[ss] the link kept as: %s\n", strncmp(stored, "bookmark:", 9) == 0 ? "(the folder's bookmark)" : stored);
}

/* path opened, checked and made the link (LOCK held): its outcome */
static int linkLocked(const char* path, char* why, size_t whySize, int save) {
    int err = CTR_ROM_UNREADABLE;
    CtrRom* r = openSource(path, &err);
    if (r == NULL) {
        snprintf(why, whySize, "%s", portSsError(outcomeOf(err)));
        return outcomeOf(err);
    }
    if (!isSs(r)) {
        ctrRomClose(r);
        snprintf(why, whySize, "%s", portSsError(PORT_SS_NOT_SS));
        return PORT_SS_NOT_SS;
    }
    ctrRomClose(sRom);
    sRom = r;
    sGeneration++;
    snprintf(sSource, sizeof(sSource), "%s", path);
    snprintf(sCode, sizeof(sCode), "%s", ctrRomProductCode(r));
    sTitle = ctrRomTitleId(r);
    snprintf(sRegion, sizeof(sRegion), "%s", sCode[0] != '\0' ? regionOfCode(sCode) : regionOfFolder(r));
    indexMusic();
    if (save) {
        saveSource();
    }
    snprintf(why, whySize, "%s", portSsError(PORT_SS_LINKED));
    printf("[ss] linked: %s %s %016llx%s%s v%d, %d files, %d music tracks\n", portSsKindName(),
           sCode[0] != '\0' ? sCode : "(no code)", (unsigned long long)sTitle, sRegion[0] != '\0' ? " " : "", sRegion,
           ctrRomVersion(r), ctrRomCount(r), sTrackCount);
    fflush(stdout);
    return PORT_SS_LINKED;
}

static void ensure(void) {
    char file[1100], why[256];
    const char* env;
    if (sReady) {
        return;
    }
    sReady = 1;
    if (sMusic == NULL) {
        sMusic = portSettingsDeclare("ss_music", 0, 0, 1);
    }
    if (portLabStashed("ss_link")) {
        /* (stashed, port/include/port/labs.h PORT_STICKER_STAR: never linked, whatever source.txt or
           $TTYD_SS_SOURCE say; $TTYD_STICKER_STAR_DEV=1 brings it back) */
        printf("[ss] Sticker Star is not in this build: not linked\n");
        fflush(stdout);
        return;
    }
    ctrRomSetOpener(openRead);
    env = getenv("TTYD_SS_SOURCE");
    LOCK();
    if (env != NULL && env[0] != '\0') {
        if (strcmp(env, "unlink") == 0) {
            userFile(file, sizeof(file), "source.txt");
            removeFile(file);
            printf("[ss] TTYD_SS_SOURCE: unlinked\n");
        } else if (linkLocked(env, why, sizeof(why), 1) == PORT_SS_LINKED) {
            printf("[ss] TTYD_SS_SOURCE: linked\n");
        } else {
            printf("[ss] TTYD_SS_SOURCE: refused: %s\n", why);
        }
        fflush(stdout);
    }
    if (sRom == NULL) {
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
                printf("[ss] the linked Sticker Star folder's access was lost: pick it again\n");
            } else if (got > 0 && linkLocked(path, why, sizeof(why), 0) != PORT_SS_LINKED) {
                printf("[ss] the linked Sticker Star can't be read now: %s\n", why);
                snprintf(sSource, sizeof(sSource), "%s", path); /* (still shown: pick it again or unlink) */
            } else if (got > 0) {
                printf("[ss] the link read back: %s\n", path);
                if (got == 2) {
                    saveSource();
                } else if (strncmp(stored, "bookmark:", 9) != 0) {
                    storedForm(sSource, now, sizeof(now));
                    if (strcmp(now, stored) != 0) {
                        saveSource();
                    }
                }
            }
            fflush(stdout);
        }
    }
    UNLOCK();
}

void portSsInit(void) {
    ensure();
}

int portSsLinked(void) {
    ensure();
    return sRom != NULL;
}

int portSsOn(void) {
    return portSsLinked() && portLabOn("ss_link");
}

const char* portSsRegion(void) {
    ensure();
    return sRom != NULL ? sRegion : "";
}

const char* portSsProductCode(void) {
    ensure();
    return sRom != NULL ? sCode : "";
}

uint64_t portSsTitleId(void) {
    ensure();
    return sRom != NULL ? sTitle : 0;
}

const char* portSsKindName(void) {
    switch (ctrRomKind(sRom)) {
    case CTR_ROM_NCSD:
    case CTR_ROM_NCCH:
        return "3DS file";
    case CTR_ROM_CIA:
        return "CIA";
    case CTR_ROM_FOLDER:
    case CTR_ROM_LIST:
        return "RomFS folder";
    default:
        return "";
    }
}

const char* portSsSource(void) {
    ensure();
    return sSource;
}

int portSsLinkPath(const char* path, char* why, size_t whySize) {
    int r;
    char tmp[256];
    if (why == NULL || whySize == 0) {
        why = tmp;
        whySize = sizeof(tmp);
    }
    ensure();
    if (portLabStashed("ss_link")) {
        snprintf(why, whySize, "%s", portSsError(PORT_SS_UNREADABLE)); /* (stashed: labs.h, never linked) */
        return PORT_SS_UNREADABLE;
    }
    if (portStateSyncOn()) {
        snprintf(why, whySize, "%s", portSsError(PORT_SS_ONLINE));
        return PORT_SS_ONLINE;
    }
    if (path == NULL || path[0] == '\0') {
        snprintf(why, whySize, "%s", portSsError(PORT_SS_UNREADABLE));
        return PORT_SS_UNREADABLE;
    }
#ifdef SS_IOS
    {
        /* a file the picker gave is its copy in tmp/, which iOS purges while the app isn't running: moved into
           Documents first and read there (as spm_pc.c's) */
        static char kept[1024];
        if (portSsIsCandidate(path) && portIosImportPicked(path, kept, sizeof(kept))) {
            printf("[ss] the picked file kept in Documents\n");
            path = kept;
        }
    }
#endif
    LOCK();
    r = linkLocked(path, why, whySize, 1);
    UNLOCK();
    if (r != PORT_SS_LINKED) {
        printf("[ss] link refused: %s\n", why);
        fflush(stdout);
#ifdef SS_IOS
        portIosPickedDone(path);
#endif
    }
    return r;
}

int portSsIsCandidate(const char* path) {
    int err = CTR_ROM_UNREADABLE, ok;
    CtrRom* r;
    ensure();
    if (path == NULL || *path == 0) {
        return 0;
    }
    r = openSource(path, &err);
    ok = r != NULL && isSs(r);
    ctrRomClose(r);
    return ok;
}

void portSsUnlink(void) {
    char file[1100];
    ensure();
    LOCK();
    ctrRomClose(sRom);
    sRom = NULL;
    sGeneration++;
    sSource[0] = sRegion[0] = sCode[0] = '\0';
    sTitle = 0;
    sTrackCount = 0;
    sOverride = sForced = sJukebox = -1;
    userFile(file, sizeof(file), "source.txt");
    removeFile(file);
    UNLOCK();
    printf("[ss] unlinked\n");
    fflush(stdout);
}

/* ---- Its files ---- */

int portSsFileCount(void) {
    int n;
    ensure();
    LOCK();
    n = sRom != NULL ? ctrRomCount(sRom) : 0;
    UNLOCK();
    return n;
}

const char* portSsFilePath(int i) {
    ensure();
    return sRom != NULL && i >= 0 && i < ctrRomCount(sRom) ? ctrRomPath(sRom, i) : "";
}

int portSsFilePathCopy(int i, char* buf, size_t size) {
    int ok = 0;
    if (buf == NULL || size == 0) {
        return 0;
    }
    buf[0] = '\0';
    ensure();
    LOCK();
    if (sRom != NULL && i >= 0 && i < ctrRomCount(sRom)) {
        snprintf(buf, size, "%s", ctrRomPath(sRom, i));
        ok = 1;
    }
    UNLOCK();
    return ok;
}

uint64_t portSsFileSize(int i) {
    uint64_t n;
    ensure();
    LOCK();
    n = sRom != NULL && i >= 0 && i < ctrRomCount(sRom) ? ctrRomSize(sRom, i) : 0;
    UNLOCK();
    return n;
}

/* (LOCK held) */
static int findLocked(const char* path) {
    int i, n;
    size_t len;
    if (sRom == NULL || path == NULL || path[0] == '\0') {
        return -1;
    }
    if (strchr(path, '/') != NULL) {
        return ctrRomFind(sRom, path);
    }
    len = strlen(path);
    n = ctrRomCount(sRom);
    for (i = 0; i < n; i++) {
        const char* p = ctrRomPath(sRom, i);
        const char* base = strrchr(p, '/');
        const char* dot;
        base = base != NULL ? base + 1 : p;
        dot = strrchr(base, '.');
        if (strncasecmp(p, "/Graphics/", 10) == 0 &&
            (strcasecmp(base, path) == 0 ||
             (dot != NULL && (size_t)(dot - base) == len && strncasecmp(base, path, len) == 0))) {
            return i;
        }
    }
    return -1;
}

int portSsFind(const char* path) {
    int i;
    ensure();
    LOCK();
    i = findLocked(path);
    UNLOCK();
    return i;
}

void* portSsLoad(const char* path, size_t max, size_t* size) {
    void* data = NULL;
    size_t n = 0;
    int i;
    ensure();
    LOCK();
    i = findLocked(path);
    if (i >= 0) {
        if (ctrRomSize(sRom, i) == 0) {
            unsigned char probe = 0;
            ctrRomRead(sRom, i, 0, &probe, 0);
        }
        if (ctrRomSize(sRom, i) <= (uint64_t)max) {
            n = (size_t)ctrRomSize(sRom, i);
            data = malloc(n > 0 ? n : 1);
            if (data != NULL && ctrRomRead(sRom, i, 0, data, n) != n) {
                free(data);
                data = NULL;
            }
        }
    }
    {
        /* packed only when its name says so: the game names its compressed files with a 'z' at the end
           (.bcrez, .arz, .bcfnz), and a plain file's first bytes can look like a packed one's */
        const char* p = i >= 0 ? ctrRomPath(sRom, i) : "";
        const size_t len = strlen(p);
        const int packed = len > 0 && (p[len - 1] == 'z' || p[len - 1] == 'Z');
        UNLOCK();
        if (data != NULL && packed) {
            data = ctrUnpackOwned(data, &n, max);
        }
    }
    if (data != NULL && size != NULL) {
        *size = n;
    }
    return data;
}

size_t portSsReadAt(const char* path, uint64_t off, void* buf, size_t n) {
    size_t got = 0;
    int i;
    if (portSsIsMusicPath(path)) {
        path += sizeof(MUSIC_PREFIX) - 1;
    }
    ensure();
    LOCK();
    i = findLocked(path);
    got = i >= 0 ? ctrRomRead(sRom, i, off, buf, n) : 0;
    UNLOCK();
    return got;
}

/* ---- Tracks ---- */

int portSsTrackCount(void) {
    ensure();
    return sRom != NULL ? sTrackCount : 0;
}

static const Track* trackAt(int i) {
    return sRom != NULL && i >= 0 && i < sTrackCount ? &sTracks[i] : NULL;
}

const char* portSsTrackName(int i) {
    const Track* t = trackAt(i);
    return t != NULL ? t->name : "";
}

const char* portSsTrackTitle(int i) {
    const Track* t = trackAt(i);
    return t != NULL ? t->title : "";
}

const char* portSsTrackPath(int i) {
    const Track* t = trackAt(i);
    return t != NULL ? t->path : "";
}

int portSsTrackKind(int i) {
    const Track* t = trackAt(i);
    return t != NULL ? t->kind : 0;
}

int portSsTrackBgm(int i) {
    const Track* t = trackAt(i);
    return t != NULL ? t->bgm : 0;
}

int portSsTrackFind(const char* name) {
    ensure();
    return sRom != NULL && name != NULL ? trackNamed(name) : -1;
}

/* ---- Streams ---- */

struct PortSsStream {
    NxAudio* a;
    PortSsStreamInfo info;
    unsigned pos;
    int loop; /* it goes on from its loop start by itself */
};

PortSsStream* portSsStreamOpen(const char* path, PortSsStreamInfo* info, char* why, size_t whySize) {
    char tmp[96];
    unsigned char* data;
    size_t n = 0;
    NxAudioInfo ni;
    PortSsStream* s;
    if (why == NULL || whySize == 0) {
        why = tmp;
        whySize = sizeof(tmp);
    }
    if (portSsIsMusicPath(path)) {
        path += sizeof(MUSIC_PREFIX) - 1;
    }
    data = (unsigned char*)portSsLoad(path, STREAM_MAX, &n);
    if (data == NULL) {
        snprintf(why, whySize, "%s", sRom != NULL ? "not in the linked game" : "no game linked");
        return NULL;
    }
    s = (PortSsStream*)calloc(1, sizeof(PortSsStream));
    if (s == NULL) {
        free(data);
        snprintf(why, whySize, "out of memory");
        return NULL;
    }
    s->a = portNxAudioOpenMem(data, n, &ni, why, whySize); /* (BCSTM: the BFSTM reader's, the same blocks) */
    if (s->a == NULL) {
        free(s);
        return NULL;
    }
    s->info.rate = ni.rate;
    s->info.channels = ni.channels;
    s->info.length = ni.length;
    s->info.loops = ni.hasLoop && ni.loopEnd > ni.loopStart;
    s->info.loopStart = s->info.loops ? ni.loopStart : 0;
    s->info.loopEnd = s->info.loops ? (ni.loopEnd < ni.length ? ni.loopEnd : ni.length) : ni.length;
    s->loop = s->info.loops;
    if (info != NULL) {
        *info = s->info;
    }
    return s;
}

void portSsStreamLoop(PortSsStream* s, int loop) {
    if (s != NULL) {
        s->loop = loop && s->info.loops;
    }
}

int portSsStreamRead(PortSsStream* s, short* out, int frames) {
    int done = 0;
    if (s == NULL || frames <= 0) {
        return 0;
    }
    while (done < frames) {
        int want = frames - done, got;
        if (s->loop && s->pos >= s->info.loopEnd) {
            if (!portNxAudioSeek(s->a, s->info.loopStart)) {
                break;
            }
            s->pos = s->info.loopStart;
        }
        if (s->loop && s->pos + (unsigned)want > s->info.loopEnd) {
            want = (int)(s->info.loopEnd - s->pos);
        }
        got = portNxAudioRead(s->a, out + done * 2, want);
        if (got <= 0) {
            if (s->loop && s->pos > s->info.loopStart) {
                s->pos = s->info.loopEnd; /* (short of its loop end: back to its start all the same) */
                continue;
            }
            break;
        }
        s->pos += (unsigned)got;
        done += got;
    }
    return done;
}

int portSsStreamSeek(PortSsStream* s, unsigned frame) {
    if (s == NULL || frame > s->info.length || !portNxAudioSeek(s->a, frame)) {
        return 0;
    }
    s->pos = frame;
    return 1;
}

void portSsStreamClose(PortSsStream* s) {
    if (s != NULL) {
        portNxAudioClose(s->a);
        free(s);
    }
}

/* ---- Music for the game ---- */

int portSsMusicOn(void) {
    ensure();
    return sRom != NULL && *sMusic != 0 && portLabOn("ss_link");
}

int portSsIsMusicPath(const char* path) {
    return path != NULL && strncmp(path, MUSIC_PREFIX, sizeof(MUSIC_PREFIX) - 1) == 0;
}

static int isBattleBgm(const char* n) {
    return startsWith(n, "BGM_ZAKO_BATTLE") || startsWith(n, "BGM_KOBOSS_BATTLE") ||
           startsWith(n, "BGM_CHUBOSS_BATTLE") || startsWith(n, "BGM_BOSS_");
}

/* tests ($TTYD_SS_MUSIC_CHECK="hei_01:BGM_STG1_HEI1,tou_03:BGM_ZAKO_BATTLE1"): what each track plays in each room,
   logged once at the first track asked for ("[ss] music check: ...") */
static void musicCheck(void) {
    static int sDone;
    const char* e = getenv("TTYD_SS_MUSIC_CHECK");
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
        printf("[ss] music check: %s in %s: %s\n", colon + 1, item,
               portSsMusicFor(bgmNamed(colon + 1), item, path, sizeof(path), name, sizeof(name)) ? name
                                                                                                : "(the game's)");
    }
    fflush(stdout);
}

int portSsMusicFor(int id, const char* map, char* path, size_t pathSize, char* name, size_t nameSize) {
    int track = -1;
    const int forced = sForced;
    (void)map;
    musicCheck();
    if (id <= 0 || id >= portBgmCount() || !portSsLinked() || !portLabOn("ss_link")) {
        return 0;
    }
    if (forced >= 0 && id == sForcedBgm) {
        track = forced; /* the jukebox's pick, on its carrier */
        sForced = -1;
        sJukebox = forced;
    } else if (sJukebox >= 0 && id == sForcedBgm && portJukeboxPlaying() == id) {
        track = sJukebox; /* (the same pick played again: a soundtrack setting changed) */
    } else if (sOverride >= 0 && (!sOverrideBattleOnly || isBattleBgm(portBgmName(id)))) {
        track = sOverride;
    } else if (portSsMusicOn() && id < (int)(sizeof(sMap) / sizeof(sMap[0])) && sMap[id] != 0) {
        track = sMap[id] - 1;
    }
    if (track < 0 || track >= sTrackCount) {
        return 0;
    }
    snprintf(path, pathSize, MUSIC_PREFIX "%s", sTracks[track].path);
    snprintf(name, nameSize, "%s", sTracks[track].name);
    return 1;
}

void portSsMusicOverride(const char* track, int battleOnly) {
    const int t = track != NULL ? portSsTrackFind(track) : -1;
    if (track != NULL && t < 0) {
        printf("[ss] music override: no track %s\n", track);
        fflush(stdout);
    }
    sOverride = t;
    sOverrideBattleOnly = battleOnly;
}

const char* portSsMusicOverrideTrack(int* battleOnly) {
    if (battleOnly != NULL) {
        *battleOnly = sOverrideBattleOnly;
    }
    return sOverride >= 0 && sOverride < sTrackCount ? sTracks[sOverride].name : NULL;
}

void portSsMusicJukeboxPlay(int i) {
    int carrier, k;
    if (trackAt(i) == NULL) {
        return;
    }
    carrier = sTracks[i].bgm;
    for (k = 1; carrier <= 0 && k < portBgmCount(); k++) {
        if (strncmp(portBgmName(k), "BGM_STG", 7) == 0) {
            carrier = k; /* (a track with no place of the game's: on a field track, which loops) */
        }
    }
    if (carrier <= 0) {
        return;
    }
    sForced = i;
    sForcedBgm = carrier;
    printf("[ss] jukebox: %s (%s)\n", sTracks[i].name, sTracks[i].title);
    fflush(stdout);
    portJukeboxPlay(carrier);
}

int portSsMusicJukeboxPlaying(void) {
    if (sJukebox >= 0 && portJukeboxPlaying() < 0) {
        sJukebox = -1; /* (back to the map's music) */
    }
    return sRom != NULL ? sJukebox : -1;
}

/* ---- Text ---- */

#define TEXT_CACHE 160 /* (every text file of three languages: what portSsText gives stays until the link changes) */
static struct {
    unsigned generation;
    char path[128];
    CtrMsbt* m;
} sText[TEXT_CACHE];
static int sTextNext;

/* the folder of messages/ for a language ("US_English"), else English's, else the first (LOCK held) */
static void textFolder(int language, char* out, size_t size) {
    static const char* const kLang[6] = {"Japanese", "English", "German", "French", "Spanish", "Italian"};
    const char* want[2];
    int k, i, n = ctrRomCount(sRom);
    out[0] = '\0';
    want[0] = kLang[language >= 0 && language < 6 ? language : 1];
    want[1] = kLang[1];
    for (k = 0; k < 2 && out[0] == '\0'; k++) {
        for (i = 0; i < n; i++) {
            const char* p = ctrRomPath(sRom, i);
            const char* slash;
            const char* under;
            if (strncasecmp(p, "/messages/", 10) != 0 || (slash = strchr(p + 10, '/')) == NULL) {
                continue;
            }
            under = memchr(p + 10, '_', (size_t)(slash - p - 10));
            if (under != NULL && (size_t)(slash - under - 1) == strlen(want[k]) &&
                strncasecmp(under + 1, want[k], strlen(want[k])) == 0) {
                snprintf(out, size, "%.*s", (int)(slash - p - 10), p + 10);
                return;
            }
        }
    }
    for (i = 0; i < n && out[0] == '\0'; i++) {
        const char* p = ctrRomPath(sRom, i);
        const char* slash;
        if (strncasecmp(p, "/messages/", 10) == 0 && (slash = strchr(p + 10, '/')) != NULL) {
            snprintf(out, size, "%.*s", (int)(slash - p - 10), p + 10);
        }
    }
}

static CtrMsbt* textFile(const char* file, int language) {
    char folder[64], path[128];
    size_t n = 0;
    void* data;
    CtrMsbt* m;
    int i;
    ensure();
    if (sRom == NULL || file == NULL) {
        return NULL;
    }
    LOCK();
    textFolder(language, folder, sizeof(folder));
    UNLOCK();
    snprintf(path, sizeof(path), "/messages/%s/%s%s", folder, file,
             strlen(file) > 5 && strcasecmp(file + strlen(file) - 5, ".msbt") == 0 ? "" : ".msbt");
    for (i = 0; i < TEXT_CACHE; i++) {
        if (sText[i].m != NULL && sText[i].generation == sGeneration && strcasecmp(sText[i].path, path) == 0) {
            return sText[i].m;
        }
    }
    data = portSsLoad(path, 8u << 20, &n);
    m = data != NULL ? ctrMsbtOpen(data, n) : NULL;
    free(data);
    if (m == NULL) {
        return NULL;
    }
    for (i = 0; i < TEXT_CACHE; i++) {
        if (sText[i].m != NULL && sText[i].generation != sGeneration) {
            ctrMsbtClose(sText[i].m); /* (an earlier link's) */
            sText[i].m = NULL;
        }
    }
    for (i = 0; i < TEXT_CACHE && sText[i].m != NULL; i++) {
    }
    if (i == TEXT_CACHE) {
        i = sTextNext; /* (full: the oldest goes) */
        sTextNext = (sTextNext + 1) % TEXT_CACHE;
        ctrMsbtClose(sText[i].m);
    }
    sText[i].m = m;
    sText[i].generation = sGeneration;
    snprintf(sText[i].path, sizeof(sText[i].path), "%s", path);
    return m;
}

const char* portSsText(const char* file, const char* label, int language) {
    CtrMsbt* m = textFile(file, language);
    const int i = m != NULL && label != NULL ? ctrMsbtFind(m, label) : -1;
    return i >= 0 ? ctrMsbtText(m, i) : NULL;
}

int portSsTextCount(const char* file, int language) {
    CtrMsbt* m = textFile(file, language);
    return m != NULL ? ctrMsbtCount(m) : -1;
}

const char* portSsTextLabel(const char* file, int language, int i) {
    CtrMsbt* m = textFile(file, language);
    return m != NULL && i >= 0 && i < ctrMsbtCount(m) ? ctrMsbtLabel(m, i) : "";
}
