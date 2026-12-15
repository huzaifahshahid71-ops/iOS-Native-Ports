/* The port's settings (port/include/port/settings.h): settings.txt in
 * Aurora's user folder, read at start, written by the settings page. */
#include <SDL3/SDL.h>
#include "port/bindings.h" /* portBindingsCarryOver */
#include "port/labs.h"
#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <dolphin/gx/GXAurora.h>
#include <dolphin/vi.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port/settings.h"
#include "port/luigi_setting.h"
#include "port/spm.h" /* portSpmPixlSpreadCarryOver */
#include "port/tr.h"
#include "port/widescreen.h"
#include "port/ac_cue.h"
#include "port/cloud.h"
#include "manager/cardmgr.h"
#include "port/gameplay.h"
#include "port/speed.h"
#include "port/toggles.h"
#include "port/layout.h"
#include "port/platform.h"
#include "port/audio_mix.h"
#include "port/scene_skip.h"
#include "port/handheld.h"
#include "port/handheld_pc.h"
#include "port/soft_crash.h"
#include "port/badge_builder.h"
#include "port/party.h"
#if defined(__ANDROID__)
#include "port/android_pc.h" /* portAndroidFrameRate */
#endif
#include "port/story_recap.h"
void portRemakeRulesCarryOver(void); /* port/settings/features/remake_rules_merge.cpp */
#include "port/pm64.h"
#include "port/remake_look.h"
#include "port/save_files.h"
#include "port/worker_pipelines.h" /* portWorkerPipelinesWaiting */
#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif
#if defined(__APPLE__) && TARGET_OS_IPHONE
#include <CoreFoundation/CoreFoundation.h>
#define SETTINGS_APP_PREFS 1
#endif

void portInterpSetRate(const char* rate); /* interp_aurora.c */
void salPcSetVolume(float gain);          /* hw_pc.c */

static PortSettings sSettings = {
    "60", /* framerate */
    1,    /* vsync */
    0,    /* fullscreen */
    -1,   /* widescreen: not in the file yet */
    0,    /* resolution */
    0,    /* fps */
    1,    /* overlayFps */
    0,    /* overlayClock */
    0,    /* overlayBattery */
    1,    /* noPopIn */
    0,    /* texFilter */
    0,    /* msaa */
    0,    /* sideBars */
    1,    /* wideHud: the HUD at a wide frame's edges */
    100,  /* volume */
    0,    /* muteUnfocused */
    0,    /* pauseUnfocused */
    0,    /* backgroundInput */
    0,    /* cloudSync */
    1,    /* rumble */
    100,  /* rumbleStrength */
    1,    /* phoneRumble */
    1,    /* touchHaptics */
    100,  /* touchOpacity */
    100,  /* touchSize */
    0,    /* autoRun */
    0,    /* stickFixed */
    0,    /* tapA */
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    1,    /* orientation: landscape on phones and tablets (Settings > Display turns it) */
#else
    0,    /* orientation */
#endif
    0,    /* safeArea */
    3,    /* ffSpeed */
    0,    /* ffToggle */
    0,    /* textSpeed */
    0,    /* skipIntro */
    100,  /* runSpeed */
    0,    /* acCue */
    0,    /* language */
    0,    /* pal50Hz */
    0,    /* launcherSkip */
    0,    /* dumpTextures */
};
static char sUserPath[1024];
static const char* cardRegion(void);
void portSettingsCloudPush(int wait);
static char sPath[1100];
static int sFocused = 1;

typedef struct {
    const char* key;
    int* value; /* NULL: the frame rate, a string */
    int min, max;
} Field;

static const Field kFields[] = {
    {"framerate", NULL, 0, 0},
    {"vsync", &sSettings.vsync, 0, 1},
    {"fullscreen", &sSettings.fullscreen, 0, 2}, /* 0 a window, 1 borderless, 2 full screen (window.cpp) */
    {"widescreen", &sSettings.widescreen, 0, 1},
    {"resolution", &sSettings.resolution, 0, 8},
    {"fps", &sSettings.fps, 0, 4},
    {"overlay_fps", &sSettings.overlayFps, 0, 1},
    {"overlay_clock", &sSettings.overlayClock, 0, 1},
    {"overlay_battery", &sSettings.overlayBattery, 0, 1},
    {"no_pop_in", &sSettings.noPopIn, 0, 1},
    {"tex_filter", &sSettings.texFilter, 0, 1},
    {"msaa", &sSettings.msaa, 0, 1},
    {"side_bars", &sSettings.sideBars, 0, 1},
    {"wide_hud", &sSettings.wideHud, 0, 1},
    {"volume", &sSettings.volume, 0, 100},
    {"mute_unfocused", &sSettings.muteUnfocused, 0, 1},
    {"pause_unfocused", &sSettings.pauseUnfocused, 0, 1},
    {"background_input", &sSettings.backgroundInput, 0, 1},
    {"cloud_sync", &sSettings.cloudSync, 0, 1},
    {"rumble", &sSettings.rumble, 0, 1},
    {"rumble_strength", &sSettings.rumbleStrength, 0, 100},
    {"phone_rumble", &sSettings.phoneRumble, 0, 1},
    {"touch_haptics", &sSettings.touchHaptics, 0, 1},
    {"touch_opacity", &sSettings.touchOpacity, 20, 100},
    {"touch_size", &sSettings.touchSize, 50, 200},
    {"auto_run", &sSettings.autoRun, 0, 1},
    {"stick_fixed", &sSettings.stickFixed, 0, 1},
    {"tap_a", &sSettings.tapA, 0, 1},
    {"orientation", &sSettings.orientation, 0, 2},
    {"safe_area", &sSettings.safeArea, 0, 1},
    {"ff_speed", &sSettings.ffSpeed, 2, 8},
    {"ff_toggle", &sSettings.ffToggle, 0, 1},
    {"text_speed", &sSettings.textSpeed, 0, 3},
    {"skip_intro", &sSettings.skipIntro, 0, 1},
    {"run_speed", &sSettings.runSpeed, 100, 150},
    {"ac_cue", &sSettings.acCue, 0, 2},
    {"language", &sSettings.language, 0, 5},
    {"pal_50hz", &sSettings.pal50Hz, 0, 1},
    {"launcher_skip", &sSettings.launcherSkip, 0, 1},
    {"dump_textures", &sSettings.dumpTextures, 0, 1},
};
#define FIELD_COUNT (sizeof(kFields) / sizeof(kFields[0]))

PortSettings* portSettings(void) {
    return &sSettings;
}

const char* portSettingsUserPath(void) {
    return sUserPath;
}

static void set(const Field* f, const char* value) {
    if (f->value == NULL) {
        snprintf(sSettings.framerate, sizeof(sSettings.framerate), "%s", value);
    } else {
        int v = atoi(value);
        *f->value = v < f->min ? f->min : v > f->max ? f->max : v;
    }
}

#ifdef SETTINGS_APP_PREFS
/* iOS: the Settings app's page (port/ios/Settings.bundle) uses the same keys.
 * Its values override settings.txt at launch and when the game comes back to
 * the foreground; the in-game page's saves are written back to it. */
static int isToggle(const char* key) {
    return strcmp(key, "vsync") == 0 || strcmp(key, "fullscreen") == 0 || strcmp(key, "widescreen") == 0 ||
           strcmp(key, "mute_unfocused") == 0 || strcmp(key, "pause_unfocused") == 0 ||
           strcmp(key, "background_input") == 0 || strcmp(key, "rumble") == 0 ||
           strcmp(key, "phone_rumble") == 0 || strcmp(key, "touch_haptics") == 0 ||
           strcmp(key, "auto_run") == 0 || strcmp(key, "stick_fixed") == 0 || strcmp(key, "tap_a") == 0 ||
           strcmp(key, "safe_area") == 0 || strcmp(key, "no_pop_in") == 0 || strcmp(key, "msaa") == 0 || strcmp(key, "cloud_sync") == 0 || strcmp(key, "overlay_fps") == 0 ||
           strcmp(key, "overlay_clock") == 0 || strcmp(key, "overlay_battery") == 0 ||
           strcmp(key, "side_bars") == 0 || strcmp(key, "wide_hud") == 0 || strcmp(key, "ff_toggle") == 0 || strcmp(key, "skip_intro") == 0 || strcmp(key, "pal_50hz") == 0 ||
           strcmp(key, "launcher_skip") == 0;
}

static int syncFromPreferences(void);

static void writePreferences(void);
#endif

/* the settings changed for this run only ($TTYD_SET_<key>, portSettingsSetForRun), their saved values and the
 * run's: settings.txt keeps the saved one while the setting is still at the run's (the player changing it makes
 * their value theirs, saved from then on). The frame rate, a string, alike. */
static char sOverridden[FIELD_COUNT];
static int sFileValue[FIELD_COUNT];
static int sRunValue[FIELD_COUNT];
static char sFramerateOverridden;
static char sFramerateFile[16];
static char sFramerateRun[16];

/* what settings.txt (and the iOS Settings app) gets for field i */
static int savedValue(size_t i) {
    if (sOverridden[i] && *kFields[i].value != sRunValue[i]) {
        sOverridden[i] = 0; /* (the player's own now) */
    }
    return sOverridden[i] ? sFileValue[i] : *kFields[i].value;
}

static const char* savedFramerate(void) {
    if (sFramerateOverridden && strcmp(sSettings.framerate, sFramerateRun) != 0) {
        sFramerateOverridden = 0;
    }
    return sFramerateOverridden ? sFramerateFile : sSettings.framerate;
}

/* tests: $TTYD_SETTINGS_DUMP's fixed fields (port/src/common/settings_extra.c) */
void portSettingsDumpFields(void* file) {
    size_t i;
    for (i = 0; i < FIELD_COUNT; i++) {
        if (kFields[i].value != NULL) {
            fprintf((FILE*)file, "field\t%s\t%d\t%d\t%d\n", kFields[i].key, *kFields[i].value, kFields[i].min,
                    kFields[i].max);
        }
    }
}

static const Field* field(const char* key) {
    size_t i;
    for (i = 0; i < FIELD_COUNT; i++) {
        if (strcmp(key, kFields[i].key) == 0) {
            return &kFields[i];
        }
    }
    return NULL;
}

/* Crash reports (port/src/common/crash_pc.c): written to crash_report.txt;
 * one found at start is the last run's, kept as last_crash.txt, shown once
 * by the next start's recovery screen (crash_report.cpp) and offered for
 * copying by the settings page. Only a report counts: a run killed or a
 * power cut writes none, so it brings no screen (quick resume's Continue is
 * on the launcher as ever), and a phone's system ending an app in the
 * background is never called a crash. */
static char sLastCrash[1100];
static char sCrashDir[1024];
static int sCrashPending;
static int sCrashFound; /* a report found at this start, whatever became of its notice (portCrashReportFound) */

static void crashReportInit(const char* dir) {
    char current[1100], norm[1024];
    size_t n;
    snprintf(norm, sizeof(norm), "%s", dir);
    n = strlen(norm);
    while (n > 1 && (norm[n - 1] == '/' || norm[n - 1] == '\\')) {
        norm[--n] = '\0';
    }
    if (strcmp(norm, sCrashDir) == 0) {
        return; /* (portCrashReportEarly found it already: the same folder) */
    }
    snprintf(sCrashDir, sizeof(sCrashDir), "%s", norm);
    snprintf(current, sizeof(current), "%s/crash_report.txt", norm);
    snprintf(sLastCrash, sizeof(sLastCrash), "%s/last_crash.txt", norm);
    if (SDL_GetPathInfo(current, NULL)) {
        SDL_RemovePath(sLastCrash);
        if (SDL_RenamePath(current, sLastCrash)) {
            sCrashPending = 1;
            sCrashFound = 1;
            printf("[crash] the last run's report kept as last_crash.txt\n");
            fflush(stdout);
        }
    }
    portCrashSetReportPath(current);
}

/* main_aurora.c, before portCrashInit and aurora_initialize: the report's place from the start, so a crash
 * in Aurora's start (the graphics adapter, its driver) has one too. userPath: Aurora's (NULL: its default) */
void portCrashReportEarly(const char* userPath) {
    char* pref = NULL;
    if (userPath == NULL) {
        pref = SDL_GetPrefPath(NULL, "ttyd"); /* Aurora's default (its appName) */
        userPath = pref;
    }
    if (userPath != NULL && userPath[0] != '\0') {
        crashReportInit(userPath);
    }
    SDL_free(pref);
}

const char* portCrashReportLast(void) {
    return SDL_GetPathInfo(sLastCrash, NULL) ? sLastCrash : NULL;
}

int portCrashReportPending(void) {
    /* (Crash notice at start off, crash_report.cpp: the report kept for the settings page only) */
    const int* notice = sCrashPending ? portSettingsFind("crash_notice") : NULL;
    return sCrashPending && (notice == NULL || *notice != 0);
}

int portCrashReportFound(void) {
    return sCrashFound;
}

void portCrashReportDismiss(void) {
    sCrashPending = 0;
}

/* key=value lines (settings.txt's), each set: a fixed field or a feature's own */
static void readLines(char* text) {
    char* line = text;
    /* (a UTF-8 byte-order mark first, as some editors save one: skipped, else the first line's key was the mark and
       its key, and that setting was lost: skip_intro in a file written by PowerShell's Set-Content, gw12 11-21) */
    if ((unsigned char)line[0] == 0xEF && (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF) {
        line += 3;
    }
    while (*line != '\0') {
        char* end = line + strcspn(line, "\r\n");
        char* eq = strchr(line, '=');
        char saved = *end;
        *end = '\0';
        if (eq != NULL && eq < end) {
            const Field* f;
            *eq = '\0';
            if ((f = field(line)) != NULL) {
                set(f, eq + 1);
            } else {
                portSettingsExtraSet(line, eq + 1); /* a feature's own (settings_extra.c) */
            }
        }
        *end = saved;
        line = end + strspn(end, "\r\n");
    }
}

int portSteamDeck(void) {
    const char* test = getenv("TTYD_STEAM_DECK");
    if (test != NULL) {
        return atoi(test) != 0;
    }
#if defined(__linux__) && !defined(__ANDROID__)
    {
        /* Steam sets SteamDeck=1 for what it starts on one; started otherwise
         * (desktop mode), the board says: Valve's Jupiter (LCD) or Galileo (OLED) */
        const char* steam = getenv("SteamDeck");
        char* vendor;
        char* product;
        int deck;
        if (steam != NULL && atoi(steam) != 0) {
            return 1;
        }
        vendor = SDL_LoadFile("/sys/devices/virtual/dmi/id/board_vendor", NULL);
        product = SDL_LoadFile("/sys/devices/virtual/dmi/id/product_name", NULL);
        deck = vendor != NULL && product != NULL && strncmp(vendor, "Valve", 5) == 0 &&
               (strncmp(product, "Jupiter", 7) == 0 || strncmp(product, "Galileo", 7) == 0);
        SDL_free(vendor);
        SDL_free(product);
        return deck;
    }
#else
    return 0;
#endif
}

/* the fixed fields' values before settings.txt: their defaults (settings presets) */
static PortSettings sDefaults;
static int sDefaultsTaken;

int portSettingsDefault(const char* key, int* value) {
    const Field* f = field(key);
    if (f == NULL) {
        return portSettingsExtraDefault(key, value);
    }
    if (f->value == NULL || !sDefaultsTaken) {
        return 0;
    }
    *value = *(const int*)((const char*)&sDefaults + ((const char*)f->value - (const char*)&sSettings));
    return 1;
}

/* a setting changed by key, kept (settings presets): a field's or a declared one's */
int portSettingsSetKey(const char* key, const char* value) {
    const Field* f = field(key);
    if (f != NULL) {
        set(f, value);
        sOverridden[f - kFields] = 0;
        if (f->value == NULL) {
            sFramerateOverridden = 0;
        }
        return 1;
    }
    return portSettingsExtraSet(key, value);
}

static int sFileFound;
static char* sWritten; /* settings.txt as a write now would make it, after the load or the last write (soft_crash.h) */

/* "Skip the launcher" off (its default too): a start with a disc on its command line (a catalog app such as
 * RecompLauncher) opens the launcher with that disc chosen, as a plain start does (disc_aurora.c). Only an off the
 * player chose once counted (launcher_skip_chosen, 0.6.0 before playtest 2): the box read off and such a start
 * still went straight in (Discord #support, 11-22). launcher_skip_chosen in older files is ignored. */
int portLauncherSkipTurnedOff(void) {
    return !sSettings.launcherSkip;
}

/* settings.txt's lines into io: 1 when all were written */
static int writeLines(SDL_IOStream* io) {
    size_t i;
    int ok = 1;
    for (i = 0; i < FIELD_COUNT; i++) {
        if (kFields[i].value == NULL) {
            ok = ok && SDL_IOprintf(io, "%s=%s\n", kFields[i].key, savedFramerate()) > 0;
        } else {
            ok = ok && SDL_IOprintf(io, "%s=%d\n", kFields[i].key, savedValue(i)) > 0;
        }
    }
    for (i = 0; i < (size_t)portSettingsExtraCount(); i++) {
        int value;
        const char* key = portSettingsExtraAt((int)i, &value);
        if (portSettingsExtraWritten((int)i)) { /* the changed ones (settings.h) */
            ok = ok && SDL_IOprintf(io, "%s=%d\n", key, value) > 0;
        }
    }
    return ok;
}

/* the text a write would make now (SDL_malloc'd), or NULL: what the changes are told against, so a value the
   file left out or the load put in place (a first start's, an upgrade's) is never taken for the player's */
static char* composeText(void) {
    SDL_IOStream* m = SDL_IOFromDynamicMem();
    char* text = NULL;
    Sint64 size;
    if (m == NULL) {
        return NULL;
    }
    if (writeLines(m) && (size = SDL_TellIO(m)) >= 0 && SDL_SeekIO(m, 0, SDL_IO_SEEK_SET) == 0 &&
        (text = (char*)SDL_malloc((size_t)size + 1)) != NULL) {
        if (SDL_ReadIO(m, text, (size_t)size) != (size_t)size) {
            SDL_free(text);
            text = NULL;
        } else {
            text[size] = '\0';
        }
    }
    SDL_CloseIO(m);
    return text;
}

/* a fixed field's value address (soft_crash.h), NULL for the frame rate or another key */
int* portSettingsFieldValue(const char* key) {
    const Field* f = field(key);
    return f != NULL ? f->value : NULL;
}

int portSettingsFileFound(void) {
    return sFileFound;
}

static bool SDLCALL lifecycleWatch(void* userdata, SDL_Event* event); /* (below: the app leaving) */
static char sHandheldProfile[256]; /* (a handheld PC's first-start settings: readLines writes into its text) */

void portSettingsLoad(const char* userPath) {
    char* text;
    if (!sDefaultsTaken) {
        /* a weak computer (port/handheld.h): pipelines compile in the background by default, a moment of
         * pop-in rather than the frame held for each new one */
        if (portLowEndPc()) {
            sSettings.noPopIn = 0;
        }
        sDefaults = sSettings;
        sDefaultsTaken = 1;
    }
    snprintf(sUserPath, sizeof(sUserPath), "%s", userPath != NULL ? userPath : ".");
    /* no trailing separator (SDL_GetPrefPath ends in one): every "<user>/<name>" join
     * then has exactly one. A root ("/", "C:/") keeps its own. */
    {
        size_t n = strlen(sUserPath);
        while (n > 1 && (sUserPath[n - 1] == '/' || sUserPath[n - 1] == '\\') && sUserPath[n - 2] != ':') {
            sUserPath[--n] = '\0';
        }
    }
    snprintf(sPath, sizeof(sPath), "%s/settings.txt", sUserPath);
    crashReportInit(sUserPath);
    text = SDL_LoadFile(sPath, NULL);
    sFileFound = text != NULL;
    if (text != NULL) {
        /* a settings.txt RecompLauncher's settings page made before the game's first start: its keys only, none
         * of the marks every write of the game has had since 0.5.0. A first start, not a file from an earlier
         * release: no upgrade step below changes what the page chose (and it's written whole at once, below) */
        const char* rl = getenv("RECOMPLAUNCHER");
        if (rl != NULL && strcmp(rl, "1") == 0 && strstr((const char*)text, "wide_hud_050=") == NULL) {
            sFileFound = 0;
            printf("[settings] settings.txt from RecompLauncher's page before the first start: read as a first "
                   "start\n");
        }
        readLines(text);
        SDL_free(text);
    } else if (portHandheldPcProfile(sHandheldProfile, (int)sizeof(sHandheldProfile))) {
        /* the first start on another handheld PC (an Ally, a Legion Go, a Claw...): its own, as the Deck's below
         * (port/include/port/handheld_pc.h); before the Deck's, as SteamOS-like systems on them say SteamDeck=1 */
        readLines(sHandheldProfile);
        SDL_Log("settings: the %s's first-start settings", portHandheldPcName());
    } else if (portSteamDeck()) {
        /* the first start on a Steam Deck (no settings.txt yet): its screen's
         * settings, which the page changes like any other. Fullscreen, the
         * 16:10 picture with the HUD at its edges, the message windows a
         * little larger for the 7-inch screen. */
        char profile[] = "fullscreen=1\nwidescreen=1\naspect_ratio=3\nwide_hud=1\ntext_scale=115\n";
        readLines(profile);
        SDL_Log("settings: the Steam Deck's first-start settings");
    }
#ifdef SETTINGS_APP_PREFS
    syncFromPreferences();
#endif
    /* 0.5.0: the widescreen HUD at the edges is on by default, and 0.4.x wrote wide_hud=0 (its default then)
     * into every settings.txt, chosen or not: on once for a file from before (no wide_hud_050 in it); the
     * player's choice from then on is kept (tests/port/upgrade/upgrade_test.c's exemption) */
    {
        const int before050 = portSettingsUpgradeOnce("wide_hud_050", sFileFound);
        if (before050 && !sSettings.wideHud) {
            sSettings.wideHud = 1;
            printf("[settings] wide_hud: on, once, for a settings file from before 0.5.0\n");
            fflush(stdout);
#ifdef SETTINGS_APP_PREFS
            writePreferences(); /* (the Settings app's page too: its old 0 would come back at the next foreground) */
#endif
        }
        /* and on a weak computer, no_pop_in off once (0.4.x wrote its 1, the default, into every file; its
         * blocking compiles are seconds of stalls on a 2-core CPU, a community report's "lags at the start") */
        if (before050 && portLowEndPc() && sSettings.noPopIn) {
            sSettings.noPopIn = 0;
            printf("[settings] no_pop_in: off, once, on a low-end computer, for a settings file from before 0.5.0\n");
            fflush(stdout);
        }
    }
    portSettingsCarryBegin(); /* (the presets' migrations judge the file as it was before the steps below) */
    portLabsCarryOver(); /* (a graduated feature's one switch: port/include/port/labs.h) */
    portRemakeLookCarryOver(); /* (the remake look's one switch and its parts: port/include/port/remake_look.h) */
    portPm64PartnersCarryOver(); /* (Paper Mario 64 partners' one choice: port/include/port/pm64.h) */
    portCardsCarryOver(); /* (Tattle cards' Classic duels: port/include/port/party.h) */
    portBadgeStallCarryOver(); /* (the badge folder's stall: port/include/port/badge_builder.h) */
    portStoryRecapCarryOver(); /* (Story recap's one choice: port/include/port/story_recap.h) */
    portRemakeRulesCarryOver(); /* (Remake rules' categories: port/settings/features/remake_rules_merge.cpp) */
    portSpmPixlSpreadCarryOver(); /* (the Pixls spread from Koops' place: port/src/common/spm_pixl_party_pc.c) */
    portLuigiPartnersCarryOver(); /* (Luigi's partners' one switch: port/include/port/luigi_setting.h) */
    portBindingsCarryOver(); /* (0.7.0's new default keys: port/include/port/bindings.h) */
    portSettingsCarryEnd();
    /* files nothing reads any more, left by earlier builds in the user folder: the remake sounds' first levels (now
     * remake_sfx_levels3.txt, learned again) and the removed link guard's two */
    {
        static const char* const kStale[] = {"remake_sfx_levels.txt", "remake_sfx_levels2.txt", "link_guard_held.txt",
                                             "link_guard_start.txt"};
        size_t i;
        char stale[1200];
        for (i = 0; i < sizeof(kStale) / sizeof(kStale[0]); i++) {
            snprintf(stale, sizeof(stale), "%s/%s", sUserPath, kStale[i]);
            if (SDL_GetPathInfo(stale, NULL) && SDL_RemovePath(stale)) {
                printf("[settings] %s: removed (an earlier build's, read no more)\n", kStale[i]);
            }
        }
    }
    /* this run's overrides: $TTYD_SET_<key> for any setting (tests, as the
     * features' own take it, settings_extra.c), kept out of settings.txt */
    {
        size_t i;
        const char* over;
        for (i = 0; i < FIELD_COUNT; i++) {
            if (kFields[i].value != NULL && (over = portSettingsRunOverride(kFields[i].key)) != NULL) {
                sFileValue[i] = *kFields[i].value;
                sOverridden[i] = 1;
                set(&kFields[i], over);
                sRunValue[i] = *kFields[i].value;
            }
        }
    }
    if (getenv("TTYD_FRAMERATE") != NULL) {
        set(field("framerate"), getenv("TTYD_FRAMERATE"));
    }
    if (getenv("TTYD_PAUSE_UNFOCUSED") != NULL) {
        sSettings.pauseUnfocused = 1;
    }
    if (sSettings.widescreen < 0 || getenv("TTYD_WIDESCREEN") != NULL) {
        sSettings.widescreen = portWidescreenEnabled(); /* the variable, or Apple's preference */
    }
    portSettingsApply();
    {
        static int sWatching;
        if (!sWatching) {
            sWatching = SDL_AddEventWatch(lifecycleWatch, NULL) ? 1 : 0;
        }
    }
    /* the settings as loaded, as a write would put them: the player's changes from here on are noted against
       this (port/include/port/soft_crash.h) */
    SDL_free(sWritten);
    sWritten = composeText();
    /* RecompLauncher's first start (no settings.txt yet): written at once, so its settings page shows what this
     * start chose instead of recomplauncher.json's defaults, which can't differ by system (a Steam Deck's first
     * start is full screen, the page said Windowed) */
    if (!sFileFound && getenv("RECOMPLAUNCHER") != NULL && strcmp(getenv("RECOMPLAUNCHER"), "1") == 0) {
        printf("[settings] RecompLauncher's first start: settings.txt written now, for its settings page\n");
        portSettingsSave();
    }
    /* the per-file settings as loaded: what a change in the launcher, before any write, is told against
       (save_files.cpp) */
    portSaveFilesSettingsWritten();
#ifdef PORT_CLOUD_SYNC
    if (sSettings.cloudSync) {
        portCloudSync(sUserPath, cardRegion(), 1); /* before the game mounts the card */
        portSettingsCloudPush(0);                  /* and what only this device has */
    }
#endif
}

/* The card's folder, by the game's region (Aurora's GCI folder card) */
static const char* cardRegion(void) {
    const char id = PORT_GAME_ID[3];
    return id == 'J' ? "JAP" : id == 'P' ? "EUR" : "USA";
}

/* the card folder's newest modification time (0: none) */
static Sint64 cardStamp(void) {
    char dir[1200];
    Sint64 newest = 0;
    int count = 0;
    char** names;
    int i;
    snprintf(dir, sizeof(dir), "%s/%s/Card A", sUserPath, cardRegion());
    names = SDL_GlobDirectory(dir, "*.gci", 0, &count);
    for (i = 0; names != NULL && i < count; i++) {
        char path[1500];
        SDL_PathInfo info;
        snprintf(path, sizeof(path), "%s/%s", dir, names[i]);
        if (SDL_GetPathInfo(path, &info) && info.modify_time > newest) {
            newest = info.modify_time;
        }
    }
    SDL_free(names);
    return newest + count; /* a file gone or added changes it too */
}

static Sint64 sPushedStamp = -1;

void portSettingsCloudPush(int wait) {
#ifdef PORT_CLOUD_SYNC
    if (sSettings.cloudSync && sUserPath[0] != '\0') {
        sPushedStamp = cardStamp();
        portCloudSync(sUserPath, cardRegion(), 0);
        if (wait) {
            portCloudFlush();
        }
    }
#else
    (void)wait;
#endif
}

void portSettingsCloudTick(void) {
#ifdef PORT_CLOUD_SYNC
    static Uint64 sNext;
    const Uint64 now = SDL_GetTicks();
    if (!sSettings.cloudSync || now < sNext || cardIsExec()) {
        return;
    }
    sNext = now + 2000; /* every 2 s: a stat of each save file */
    if (sPushedStamp < 0) {
        sPushedStamp = cardStamp(); /* as pulled at launch */
    } else if (cardStamp() != sPushedStamp) {
        portSettingsCloudPush(0);
    }
#endif
}

int portSettingsPeek(const char* userPath, const char* key, int def) {
    char path[1100];
    char* pref = NULL;
    char* text;
    int value = def;
    size_t keyLen = strlen(key);
    if (userPath == NULL) {
        pref = SDL_GetPrefPath(NULL, "ttyd"); /* Aurora's default (its appName) */
        userPath = pref;
    }
    if (userPath != NULL) {
        snprintf(path, sizeof(path), "%s%ssettings.txt", userPath,
                 userPath[0] != '\0' && userPath[strlen(userPath) - 1] == '/' ? "" : "/");
        text = (char*)SDL_LoadFile(path, NULL);
        if (text != NULL) {
            const char* line = text;
            while (*line != '\0') {
                if (strncmp(line, key, keyLen) == 0 && line[keyLen] == '=') {
                    value = atoi(line + keyLen + 1);
                }
                line += strcspn(line, "\n");
                line += *line == '\n';
            }
            SDL_free(text);
        }
    }
    SDL_free(pref);
#ifdef SETTINGS_APP_PREFS
    {
        CFStringRef k = CFStringCreateWithCString(NULL, key, kCFStringEncodingUTF8);
        CFPropertyListRef v = CFPreferencesCopyAppValue(k, kCFPreferencesCurrentApplication);
        if (v != NULL) {
            if (CFGetTypeID(v) == CFBooleanGetTypeID()) {
                value = CFBooleanGetValue((CFBooleanRef)v) ? 1 : 0;
            } else if (CFGetTypeID(v) == CFNumberGetTypeID()) {
                CFNumberGetValue((CFNumberRef)v, kCFNumberIntType, &value);
            }
            CFRelease(v);
        }
        CFRelease(k);
    }
#endif
    {
        /* the run's override, as portSettingsLoad takes it */
        const char* over = portSettingsRunOverride(key);
        if (over != NULL) {
            value = atoi(over);
        }
    }
    return value;
}

/* online co-op's guest plays on the host's settings: nothing written while
 * that lasts (online_lobby.cpp) */
static int sHoldSaves;
static Uint64 sSaveFailedAt; /* the last write's failure (SDL_GetTicks), 0 when it was written */

/* each holder its own bit (port/settings.h's PORT_HOLD_SAVES_*): one holder's release never lets another's held
   values be written (a shared battle's end released a replay's or the device check's hold, whose for-the-run values
   then went to settings.txt as the player's) */
void portSettingsHoldSavesFor(int who, int hold) {
    if (hold) {
        sHoldSaves |= who;
    } else {
        sHoldSaves &= ~who;
    }
}

void portSettingsHoldSaves(int hold) {
    portSettingsHoldSavesFor(PORT_HOLD_SAVES_ANY, hold);
}

/* the fixed fields one by one ("sync what matters" online's battle settings, statesync_battle_pc.c):
 * key i and its value now, "" for one with no number (the frame rate), NULL past the last */
const char* portSettingsFieldAt(int i, int* value) {
    if (i < 0 || i >= (int)FIELD_COUNT) {
        return NULL;
    }
    if (kFields[i].value == NULL) {
        *value = 0;
        return "";
    }
    *value = *kFields[i].value;
    return kFields[i].key;
}

/* a setting's value for this run, never saved (online co-op's guest, a replay, the graphics watchdog):
 * settings.txt keeps the player's value until they change the setting themselves */
void portSettingsSetForRun(const char* key, const char* value) {
    const Field* f = field(key);
    if (f != NULL) {
        const size_t i = (size_t)(f - kFields);
        if (f->value == NULL) {
            if (!sFramerateOverridden) {
                snprintf(sFramerateFile, sizeof(sFramerateFile), "%s", sSettings.framerate);
                sFramerateOverridden = 1;
            }
            set(f, value);
            snprintf(sFramerateRun, sizeof(sFramerateRun), "%s", sSettings.framerate);
            return;
        }
        if (!sOverridden[i]) {
            sFileValue[i] = *f->value;
            sOverridden[i] = 1;
        }
        set(f, value);
        sRunValue[i] = *f->value;
    } else {
        portSettingsExtraForce(key, value);
    }
}

/* the file's text to io in one write (text: composeText's), else line by line: each line was a write of its own,
 * hundreds of them, and on a PC whose scanner looks at each write a save held the game thread up to a second (Star
 * Haven 12-08: the Pixls' ranks and the discoveries there changed settings while Mario walked) */
static int writeAll(SDL_IOStream* io, const char* text) {
    if (text == NULL) {
        return writeLines(io);
    }
    return SDL_WriteIO(io, text, strlen(text)) == strlen(text);
}

/* one write at a time: the game's thread, and the system's last word on another thread (lifecycleWatch) */
static SDL_Mutex* writeLock(void) {
    static SDL_Mutex* sLock;
    if (sLock == NULL) {
        sLock = SDL_CreateMutex();
    }
    return sLock;
}

/* text to settings.txt whole or not at all: to settings.txt.tmp, then renamed over it (a process killed half way,
   on a phone in the background or a flat battery, leaves the old file, not a cut-short one). 1 written */
static int writeText(const char* text) {
    SDL_IOStream* io;
    char tmp[sizeof(sPath) + 8];
    int ok = 1;
    snprintf(tmp, sizeof(tmp), "%s.tmp", sPath);
    io = SDL_IOFromFile(tmp, "w");
    if (io != NULL) {
        ok = writeAll(io, text);
        ok = SDL_CloseIO(io) && ok;
        if (ok && !SDL_RenamePath(tmp, sPath)) {
            SDL_Log("settings: could not rename %s over %s (%s): written in place", tmp, sPath, SDL_GetError());
            SDL_RemovePath(tmp);
            ok = (io = SDL_IOFromFile(sPath, "w")) != NULL && writeAll(io, text);
            ok = io != NULL && SDL_CloseIO(io) && ok;
        }
    } else {
        ok = 0;
    }
    if (!ok) {
        SDL_RemovePath(tmp);
    }
    return ok;
}

/* the system ending or suspending the app, said on a thread of its own (Android: low memory, the process ending;
   the game's thread may never run again): settings.txt as it should be, written from here. The bookkeeping
   (sWritten, the undo notes) stays the game thread's: its next look writes the same text again */
static void saveFromOtherThread(const char* why) {
    char* now;
    SDL_Mutex* lock = writeLock();
    if (sHoldSaves || sPath[0] == 0 || sWritten == NULL) {
        return;
    }
    if (lock != NULL) {
        SDL_LockMutex(lock);
    }
    now = composeText();
    if (now != NULL && strcmp(now, sWritten) != 0) {
        const int ok = writeText(now);
        printf("[settings] settings.txt %s (%s, off the game's thread)\n", ok ? "written" : "NOT written", why);
        fflush(stdout);
    }
    SDL_free(now);
    if (lock != NULL) {
        SDL_UnlockMutex(lock);
    }
}

void portSettingsSave(void) {
    SDL_IOStream* io;
    char tmp[sizeof(sPath) + 8];
    char* text;
    int ok = 1;
    SDL_Mutex* lock;
    portSettingsApply();
    portTrSettingsSync(); /* the menu language's pack, by its code */
    if (sHoldSaves || sPath[0] == 0) {
        return; /* (held: a replay's, an online guest's; or before the load: no file named yet) */
    }
    lock = writeLock();
    if (lock != NULL) {
        SDL_LockMutex(lock);
    }
    /* written whole or not at all: to settings.txt.tmp, then renamed over it (a process killed half way,
       on a phone in the background or a flat battery, leaves the old file, not a cut-short one) */
    snprintf(tmp, sizeof(tmp), "%s.tmp", sPath);
    text = composeText(); /* (what writeLines writes, made in memory) */
    if (text != NULL && sWritten != NULL && strcmp(text, sWritten) != 0) {
        /* (said, so a log shows every write that changed the file: a row's own save was silent before) */
        printf("[settings] settings.txt written\n");
        fflush(stdout);
    }
    io = SDL_IOFromFile(tmp, "w");
    if (io != NULL) {
        ok = writeAll(io, text);
        ok = SDL_CloseIO(io) && ok;
        if (ok && !SDL_RenamePath(tmp, sPath)) {
            /* a rename refused (a file system without it over an existing file, the old file held open by
               another program): written in place instead, rather than not at all */
            SDL_Log("settings: could not rename %s over %s (%s): written in place", tmp, sPath, SDL_GetError());
            SDL_RemovePath(tmp);
            ok = (io = SDL_IOFromFile(sPath, "w")) != NULL && writeAll(io, text);
            ok = io != NULL && SDL_CloseIO(io) && ok;
        }
    } else {
        ok = 0;
    }
    if (!ok) {
        /* said, never silent: the settings stay in memory and the next change (or the check once a second)
           tries again */
        SDL_RemovePath(tmp);
        printf("[settings] FAILED to write %s: %s\n", sPath, SDL_GetError());
        fflush(stdout);
        SDL_Log("settings: FAILED to write %s: %s", sPath, SDL_GetError());
        sSaveFailedAt = SDL_GetTicks();
        SDL_free(text);
    } else {
        sSaveFailedAt = 0;
        /* what this write changed, for the undo offer after a crash (port/include/port/soft_crash.h): the text
           written (nothing changes the settings between) */
        char* now = text != NULL ? text : composeText();
        if (now != NULL) {
            portSettingsChangesNote(sWritten, now);
            SDL_free(sWritten);
            sWritten = now;
        }
        portSaveFilesSettingsWritten(); /* (a per-file setting changed while a file is played: kept for it) */
    }
    if (lock != NULL) {
        SDL_UnlockMutex(lock);
    }
#ifdef SETTINGS_APP_PREFS
    writePreferences();
#endif
}

/* settings.txt as it should be now, written when it isn't. Every row of the settings page saves as it is
 * changed, but a value set elsewhere without a save (a feature's own menu, the game's Start menu, a test) was
 * written only by the next change's save: lost when the app was closed, killed or suspended first. A phone's
 * app is never quit, only sent to the background and killed there, so that was most of the changes on iOS and
 * Android ("settings don't persist between reloads"). */
int portSettingsSaveIfChanged(void) {
    char* now;
    int differs;
    if (sHoldSaves || sWritten == NULL || sPath[0] == 0) {
        return 0;
    }
    if ((now = composeText()) == NULL) {
        return 0;
    }
    differs = strcmp(now, sWritten) != 0;
    SDL_free(now);
    if (!differs) {
        return 0;
    }
    printf("[settings] changed since the last write: settings.txt written\n");
    fflush(stdout);
    portSettingsSave();
    return sSaveFailedAt == 0;
}

/* once a frame (portAuroraBeginFrame: the launcher's and the game's): the check above once a second, a failed
 * write tried again every ten */
static Uint64 sNextSaveLook;

/* a page or menu closed (or another moment worth it): the look at the next frame, not up to a second later */
void portSettingsSaveSoon(void) {
    sNextSaveLook = 0;
}

void portSettingsAutoSaveTick(void) {
    const Uint64 now = SDL_GetTicks();
    if (now < sNextSaveLook) {
        return;
    }
    sNextSaveLook = now + (sSaveFailedAt != 0 ? 10000 : 1000);
    portSettingsSaveIfChanged();
}

/* the app leaving: written before it can be suspended or killed (iOS: the home gesture, the app switcher, a
 * call; Android: onPause, the recents screen; desktop: the window closed, the session ending). From SDL's
 * event watch, as the system sends them: an event read from the queue later may come after the app is gone. */
static bool SDLCALL lifecycleWatch(void* userdata, SDL_Event* event) {
    (void)userdata;
    switch (event->type) {
    case SDL_EVENT_WILL_ENTER_BACKGROUND:
    case SDL_EVENT_DID_ENTER_BACKGROUND:
    case SDL_EVENT_TERMINATING:
    case SDL_EVENT_LOW_MEMORY:
    case SDL_EVENT_QUIT:
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        if (SDL_IsMainThread()) {
            portSettingsSaveIfChanged();
        } else if (event->type == SDL_EVENT_TERMINATING || event->type == SDL_EVENT_LOW_MEMORY ||
                   event->type == SDL_EVENT_WILL_ENTER_BACKGROUND || event->type == SDL_EVENT_DID_ENTER_BACKGROUND) {
            /* (Android sends low memory and the end from the activity's thread: the game's may never run again,
               a low-memory kill comes next. Skipped before, so a change made just then was lost) */
            saveFromOtherThread(event->type == SDL_EVENT_TERMINATING   ? "the app ending"
                                : event->type == SDL_EVENT_LOW_MEMORY ? "low memory"
                                                                      : "to the background");
            portSettingsSaveSoon();
        }
        break;
    default:
        break;
    }
    return true;
}

/* The master volume's gain: the slider's 0-100 on an audio taper (portVolumeGain,
 * so half way sounds about half as loud), silent while muted (the mute
 * setting: the speaker button on the Audio tab, or the mute key) or, with
 * "mute while in the background", while another window has the focus. */
static float masterGain(void) {
    static int* sMute;
    if (sMute == NULL) {
        sMute = portSettingsDeclare("mute", 0, 0, 1);
    }
    if (*sMute || (!sFocused && sSettings.muteUnfocused)) {
        return 0.0f;
    }
    if (portSceneSkipMuted()) {
        return 0.0f; /* a scene skipped runs silent (port/scene_skip.h; speed_aurora.c applies it) */
    }
    return portVolumeGain(sSettings.volume);
}

/* A test's virtual controller attached (tests' flow pads, the bindings, one-handed and seat tests: SDL's
 * SDL_AttachVirtualJoystick, never a player's controller): its presses must come with the window unfocused, as an
 * offscreen run's always is. Each such test turns SDL's background events on as it plugs one in, and every settings
 * change applied "Controllers in the background" over it (off by default), so after a row changed in the Start menu
 * the pad's B never came again (grad_lua_dev_*: the menu never closed by the pad; the Esc key and touch did). */
static int virtualPadAttached(void) {
    int n = 0, i, any = 0;
    SDL_JoystickID* ids = SDL_GetJoysticks(&n);
    for (i = 0; ids != NULL && i < n && !any; i++) {
        any = SDL_IsJoystickVirtual(ids[i]) ? 1 : 0;
    }
    SDL_free(ids);
    return any;
}

float portRemakeResolution(int resolution); /* remake_perf.cpp */

/* Whether draws wait for their pipelines: $TTYD_FAST (tests) always, so every frame is complete; $TTYD_DRAWS_NOWAIT=1
 * (the flicker sweep) never, as a phone with no_pop_in off: a draw whose pipeline is still building is skipped. A
 * remake room's cover (remake_3d.cpp) holds them off while the room loads behind the black, so its new pipelines
 * build side by side on the compile threads instead of one at a time on the GX worker, and waits for them */
static int sDrawsHeld = 0;
static void drawsBlockingApply(void) {
    AuroraSetDrawsBlocking(!sDrawsHeld && getenv("TTYD_DRAWS_NOWAIT") == NULL &&
                           (sSettings.noPopIn != 0 || getenv("TTYD_FAST") != NULL));
}
void portDrawsBlockingHold(int hold) {
    if (sDrawsHeld != (hold != 0)) {
        sDrawsHeld = hold != 0;
        drawsBlockingApply();
    }
}
/* (an Aurora FIFO command, in order with the draws: only the capture's own draws wait) */
void portDrawsWaitBegin(void) {
    AuroraSetDrawsBlocking(true);
}
/* Whether the last picture's draws all had their pipelines: its draws processed, nothing still queued or building
 * (Aurora's draws', the custom draws'). Aurora's waits share a budget a frame ($AURORA_BLOCKING_BUDGET_MS: a phone's
 * 100 ms, safe_graphics_aurora.c), and the frame Earth Tremor starts spends it on its own new pipelines: past it a
 * waiting draw is skipped all the same, and the kept floor was black on phones (draws waiting or not). One queued by
 * another draw this frame counts too: the picture is only taken again */
static int sDrawsWaitWhole = 1;
void portDrawsWaitEnd(void) {
    drawsBlockingApply();
    AuroraGXSync();
    sDrawsWaitWhole = AuroraPipelinesWaiting() == 0 && portWorkerPipelinesWaiting() == 0;
}
int portDrawsWaitWhole(void) {
    return sDrawsWaitWhole;
}

void portSettingsApply(void) {
    static int sFullscreen = -1;
    static float sResolution = -1.0f;
    portSettingsSyncChoicesOf(); /* a row made of other settings, changed: into their keys */
    portInterpSetRate(portBatteryFramerate(sSettings.framerate)); /* (battery saver: port/toggles.h) */
    aurora_enable_vsync(portSpeedVsync(sSettings.vsync != 0));
#if defined(__ANDROID__)
    {
        /* Android: SDL's full screen is the immersive one (the status and
         * navigation bars hidden, TtydActivity.java); system_bars keeps them
         * (port/settings/features/window.cpp). The window starts as the key
         * says (portWindowConfig), so only a change is passed on. */
        static int* sBars;
        static int sLastBars = -1;
        if (sBars == NULL) {
            sBars = portSettingsDeclare("system_bars", 0, 0, 1);
        }
        if (sLastBars >= 0 && sLastBars != *sBars) {
            VISetWindowFullscreen(*sBars == 0);
        }
        sLastBars = *sBars;
        sFullscreen = sSettings.fullscreen; /* (the desktop's display mode: not on Android) */
        /* the display's refresh asked to fit Frame rate (a phone left at 30 or 60 Hz shows fewer frames) */
        portAndroidFrameRate(portBatteryFramerate(sSettings.framerate));
    }
#endif
    if (sFullscreen != sSettings.fullscreen) {
        /* only on a change: the window's own toggles (F11) stay in charge */
        if (sFullscreen >= 0 || sSettings.fullscreen) {
            portWindowSetDisplayMode(sSettings.fullscreen);
        }
        sFullscreen = sSettings.fullscreen;
    }
    {
        /* the battery saver's half, or with the remake on a phone its tier's lines (remake_perf.cpp; the
         * resolution a hot phone steps down to too) */
        const float res = portBatterySaving() ? (float)portBatteryResolution(sSettings.resolution)
                                              : portRemakeResolution(sSettings.resolution);
        if (sResolution != res) {
            sResolution = res;
            VISetFrameBufferScale(res);
        }
    }
    portWidescreenSet(sSettings.widescreen);
    portLayoutOrientation(sSettings.orientation);
    drawsBlockingApply(); /* (draws wait for their pipelines: no_pop_in, $TTYD_FAST) */
    /* A texture pack's picture (the HD packs, the remake's own icons and windows) drawn whole from its first draw: its
     * small mip tail first with the full picture streamed in after was a blurry texture sharpening on screen, and
     * again whenever the pack's memory let it go (the rule: nothing on screen pops or swaps). With
     * no_pop_in, as the pipelines; $TTYD_PACK_STREAM=1: streamed */
    AuroraSetTextureReplacementsAtOnce(getenv("TTYD_PACK_STREAM") == NULL &&
                                       (sSettings.noPopIn != 0 || getenv("TTYD_FAST") != NULL));
    AuroraSetSharpTextures(sSettings.texFilter != 0);
    AuroraSetPresentBackdrop(sSettings.sideBars != 0);
    gPortWideHud = sSettings.wideHud;
    gPortAcCue = sSettings.acCue;
    {
        static const int kTextSpeeds[] = {100, 200, 400, 10000};
        gPortTextSpeed = kTextSpeeds[sSettings.textSpeed];
        gPortSkipIntro = sSettings.skipIntro;
        gPortRunSpeed = sSettings.runSpeed / 100.0f;
    }
    aurora_set_pause_on_focus_lost(sSettings.pauseUnfocused != 0);
    aurora_set_background_input(sSettings.backgroundInput != 0 || virtualPadAttached());
    salPcSetVolume(masterGain());
    {
        u32 port;
        const u16 level = (u16)(0xFFFFu * (u32)sSettings.rumbleStrength / 100u);
        for (port = 0; port < 4; port++) {
            PADSetRumbleIntensity(port, level, level);
        }
    }
}

/* Where a port's rumble goes: the controller's own motors, or the device's
 * vibrator (Android, iPhone: Aurora uses it on port 0 with no controller, or
 * for a controller without motors). A controller that says nothing of its
 * motors is taken by Aurora as having them, and its rumble then goes nowhere:
 * the built-in controls of an Android handheld (AYN Thor and Odin, Retroid,
 * Anbernic) are an InputDevice with no vibrator of their own, and SDL marks
 * only a controller that has one (SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN: on
 * Android from its vibrators or SDL's HIDAPI driver, on Apple from its handle
 * haptics), so any other is given the device's vibrator (padHasMotors below;
 * PADSetForceDeviceRumble, offered only where there is one: never on desktop,
 * nor for a GameCube adapter). */
enum { RUMBLE_NONE, RUMBLE_PAD, RUMBLE_DEVICE, RUMBLE_STALLS };
static const char* const kRumbleRoutes[] = {
    "no motor", "the controller's motors", "the device's vibrator",
    "no motor: a Switch 2 controller, whose rumble stalls its input (rumble_switch2=1 sends it)"};
static SDL_Gamepad* sRumblePad[4];
static int sRumbleRoute[4] = {-1, -1, -1, -1};

/* A Switch 2 controller (the NSO GameCube controller, Pro Controller 2,
 * Joy-Con 2) gets no rumble unless settings.txt says rumble_switch2=1 (#105).
 * SDL 3.4's Switch 2 driver sends a rumble report every 12 ms while a motor
 * runs, and SDL's rumble thread holds the device's lock through each write
 * (SDL_hidapi_rumble.c), while the input poll only try-locks it and skips the
 * device while it is held (HIDAPI_UpdateDevices). Where that controller's
 * writes are slow (Windows), its input stops for seconds after a rumble: the
 * buttons and stick keep the state they had, a held direction walking Mario
 * on, until the writes drain or the controller is plugged in again. (Every
 * hammer's field swing rumbles through its quake, the Super and Ultra
 * Hammer's for longer: 110 and 140 ms to 90.) Nothing on the game's side can
 * avoid it: for that driver SDL_RumbleGamepad only stores the motor levels and
 * the stall is in SDL's own thread, so the motors are left alone there.
 * $TTYD_RUMBLE_TEST_PAD=vvvv:pppp (tests) takes port 0 as that controller. */
static int rumbleSwitch2(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("rumble_switch2", 0, 0, 1);
    }
    return *sOn;
}

static int stallsOnRumble(unsigned int chan, SDL_Gamepad* pad) {
    unsigned vid = 0, pid = 0;
    const char* test = chan == 0 ? getenv("TTYD_RUMBLE_TEST_PAD") : NULL;
    if (test != NULL && *test != '\0') {
        if (sscanf(test, "%x:%x", &vid, &pid) != 2) {
            return 0;
        }
    } else if (pad != NULL) {
        vid = SDL_GetGamepadVendor(pad);
        pid = SDL_GetGamepadProduct(pad);
    }
    if (vid != 0x057E) {
        return 0;
    }
    /* Joy-Con 2 (R, L), Pro Controller 2, the NSO GameCube controller */
    return (pid == 0x2066 || pid == 0x2067 || pid == 0x2069 || pid == 0x2073) && !rumbleSwitch2();
}

/* Whether a controller's own motors take rumble: SDL says so
 * (SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN), or, where it says nothing, a rumble
 * too faint to feel (one 65535th, 1 ms) is accepted (SDL_RumbleGamepad fails
 * on a controller its driver can't rumble). Asked once per connected controller.
 * On Android a USB Xbox, PlayStation or Switch controller is opened by SDL's
 * HIDAPI drivers once the player allows the app the USB device (Android's
 * prompt at the first connection), and those mark their motors; any other
 * controller, and every Bluetooth one, is the system's InputDevice, which SDL
 * marks from its vibrators (Android 12+: VibratorManager; Android 9 to 11:
 * getVibrator, port/android/app/sdl_patches). Only one with no motor at all
 * gets the device's vibrator instead, so touch play keeps its rumble too. */
static SDL_JoystickID sMotorPadId[4];
static int sMotorPad[4];

static int padHasMotors(unsigned int chan, SDL_Gamepad* pad) {
    const SDL_JoystickID id = SDL_GetGamepadID(pad);
    if (id != sMotorPadId[chan]) {
        sMotorPadId[chan] = id;
        if (SDL_GetBooleanProperty(SDL_GetGamepadProperties(pad), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false)) {
            sMotorPad[chan] = 1;
        } else {
            sMotorPad[chan] = SDL_RumbleGamepad(pad, 0, 1, 1) ? 1 : 0;
            if (sMotorPad[chan]) {
                SDL_RumbleGamepad(pad, 0, 0, 0);
            }
        }
    }
    return sMotorPad[chan];
}

/* Which of SDL's drivers has a controller, for the route line: HIDAPI (its own
 * USB/Bluetooth drivers) or the system's (Android InputDevice, XInput, ...). */
static const char* padDriver(SDL_Gamepad* pad) {
    const SDL_GUID guid = SDL_GetJoystickGUID(SDL_GetGamepadJoystick(pad));
    return guid.data[14] == 'h' ? "SDL HIDAPI" : "system input";
}

static int rumbleRoute(unsigned int chan) {
    const s32 index = PADGetIndexForPort(chan);
    SDL_Gamepad* pad = index >= 0 ? PADGetSDLGamepadForIndex((u32)index) : NULL;
    const int stalls = stallsOnRumble(chan, pad);
    const int motors = pad != NULL && !stalls ? padHasMotors(chan, pad) : 0;
    int route;
    /* the device's vibrator for a controller with no motor, its own motors for
     * one that has them (set both ways: Aurora keeps the choice with the
     * controller's bindings, and an older build gave it to a controller whose
     * motors it could not yet see) */
    if (pad != NULL && !stalls && PADCanForceDeviceRumble(chan) &&
        (PADGetForceDeviceRumble(chan) ? 1 : 0) == motors) {
        PADSetForceDeviceRumble(chan, motors ? FALSE : TRUE);
    }
    if (stalls) {
        route = RUMBLE_STALLS;
    } else if (pad == NULL) {
        route = PADSupportsRumbleIntensity(chan) ? RUMBLE_DEVICE : RUMBLE_NONE;
    } else if (PADGetForceDeviceRumble(chan)) {
        route = RUMBLE_DEVICE;
    } else {
        route = motors && PADSupportsRumbleIntensity(chan) ? RUMBLE_PAD : RUMBLE_NONE;
    }
    if (pad != sRumblePad[chan] || route != sRumbleRoute[chan]) {
        /* a controller connected since the settings were applied gets Rumble strength too */
        const u16 level = (u16)(0xFFFFu * (u32)sSettings.rumbleStrength / 100u);
        const char* name = pad != NULL ? SDL_GetGamepadName(pad) : NULL;
        PADSetRumbleIntensity(chan, level, level);
        sRumblePad[chan] = pad;
        sRumbleRoute[chan] = route;
        if (pad == NULL) {
            printf("[rumble] port %u: %s (no controller)\n", chan, kRumbleRoutes[route]);
        } else {
            printf("[rumble] port %u: %s (%s, %s, %s)\n", chan, kRumbleRoutes[route], name != NULL ? name : "a controller",
                   padDriver(pad), stalls ? "motors not asked" : motors ? "has motors" : "no motors of its own");
        }
        fflush(stdout);
    }
    return route;
}

int portRumbleOnDevice(unsigned int chan) { return chan < 4 && rumbleRoute(chan) == RUMBLE_DEVICE; }
int portRumbleStallsInput(unsigned int chan) { return chan < 4 && rumbleRoute(chan) == RUMBLE_STALLS; }

#undef PADControlMotor
void portPADControlMotor(unsigned int chan, unsigned int cmd) {
    static int sLog = -1;
    const char* off = NULL;
    if (chan >= 4) {
        return;
    }
    if (sLog < 0) {
        sLog = getenv("TTYD_RUMBLE_LOG") != NULL; /* every motor command the game sends (docs/TECHNICAL.md) */
    }
    if (cmd == PAD_MOTOR_RUMBLE) {
        const int route = rumbleRoute(chan);
        if (!sSettings.rumble || sSettings.rumbleStrength == 0) {
            off = "Rumble is off in Settings";
        } else if (route == RUMBLE_DEVICE && sRumblePad[chan] == NULL && !sSettings.phoneRumble) {
            off = "no controller, and the device's vibration is off in Settings";
        } else if (route == RUMBLE_STALLS) {
            off = "a Switch 2 controller: its rumble stalls its input";
        }
        if (off != NULL) {
            cmd = PAD_MOTOR_STOP;
        }
    }
    if (sLog) {
        printf("[rumble] port %u: %s%s%s%s\n", chan,
               cmd == PAD_MOTOR_RUMBLE ? "rumble" : cmd == PAD_MOTOR_STOP_HARD ? "hard stop" : "stop",
               off != NULL ? " (" : "", off != NULL ? off : "", off != NULL ? ")" : "");
        fflush(stdout);
    }
    PADControlMotor(chan, cmd);
}

void portSettingsFocus(int focused) {
#ifdef SETTINGS_APP_PREFS
    if (focused && !sFocused && syncFromPreferences()) {
        portSettingsApply(); /* changed in the Settings app while away */
        portSettingsSave();
    }
#endif
    if (sFocused != focused) {
        sFocused = focused;
        salPcSetVolume(masterGain());
    }
}

#ifdef SETTINGS_APP_PREFS
/* Returns 1 if a value changed. */
static int syncFromPreferences(void) {
    size_t i;
    int changed = 0;
    CFPreferencesAppSynchronize(kCFPreferencesCurrentApplication);
    for (i = 0; i < FIELD_COUNT; i++) {
        CFStringRef key = CFStringCreateWithCString(NULL, kFields[i].key, kCFStringEncodingUTF8);
        CFPropertyListRef v = CFPreferencesCopyAppValue(key, kCFPreferencesCurrentApplication);
        char text[32] = "";
        CFRelease(key);
        if (v == NULL) {
            continue;
        }
        if (CFGetTypeID(v) == CFStringGetTypeID()) {
            CFStringGetCString((CFStringRef)v, text, sizeof(text), kCFStringEncodingUTF8);
        } else if (CFGetTypeID(v) == CFBooleanGetTypeID()) {
            snprintf(text, sizeof(text), "%d", CFBooleanGetValue((CFBooleanRef)v) ? 1 : 0);
        } else if (CFGetTypeID(v) == CFNumberGetTypeID()) {
            double d = 0;
            CFNumberGetValue((CFNumberRef)v, kCFNumberDoubleType, &d);
            snprintf(text, sizeof(text), "%d", (int)(d + 0.5));
        }
        CFRelease(v);
        /* a setting set for this run keeps the run's value while the page still has the saved one */
        if (kFields[i].value == NULL ? sFramerateOverridden && strcmp(text, sFramerateFile) == 0
                                     : sOverridden[i] && atoi(text) == sFileValue[i]) {
            continue;
        }
        if (text[0] != '\0') {
            char before[32];
            if (kFields[i].value == NULL) {
                snprintf(before, sizeof(before), "%s", sSettings.framerate);
            } else {
                snprintf(before, sizeof(before), "%d", *kFields[i].value);
            }
            set(&kFields[i], text);
            if (kFields[i].value == NULL ? strcmp(before, sSettings.framerate) != 0
                                         : atoi(before) != *kFields[i].value) {
                changed = 1;
            }
        }
    }
    return changed;
}

static void writePreferences(void) {
    size_t i;
    for (i = 0; i < FIELD_COUNT; i++) {
        CFStringRef key = CFStringCreateWithCString(NULL, kFields[i].key, kCFStringEncodingUTF8);
        CFPropertyListRef v;
        if (kFields[i].value == NULL) {
            v = CFStringCreateWithCString(NULL, savedFramerate(), kCFStringEncodingUTF8);
        } else if (isToggle(kFields[i].key)) {
            v = CFRetain(savedValue(i) ? kCFBooleanTrue : kCFBooleanFalse);
        } else {
            int n = savedValue(i);
            v = CFNumberCreate(NULL, kCFNumberIntType, &n);
        }
        CFPreferencesSetAppValue(key, v, kCFPreferencesCurrentApplication);
        CFRelease(v);
        CFRelease(key);
    }
    CFPreferencesAppSynchronize(kCFPreferencesCurrentApplication);
}
#endif
