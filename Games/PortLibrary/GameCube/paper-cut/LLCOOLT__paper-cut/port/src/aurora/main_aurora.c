/* Entry point for the Aurora backend: initialize Aurora (window, WebGPU,
 * input, disc image), open the first frame, then run the game's main(). */
#include <aurora/aurora.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_timer.h>
#include <aurora/event.h>
#include <aurora/dvd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dolphin/dvd.h>
#include <dolphin/pad.h>
#include <dolphin/gx/GXAurora.h>
#include "port/bg_write.h"
#include "port/handheld.h"
#include "port/mem_guard.h"
#include "port/flight.h"
#include "port/safe_graphics.h"
#include "port/replay.h"
#include "port/tr.h"
#include "port/widescreen.h"
#include <stdbool.h>
#include "port/aurora_pc.h"
#include "port/settings.h"
#include "port/file_pc.h"
#include "port/rel_pc.h"
#include "port/platform.h"
#include "port/mods.h"
#include "port/luigi.h"
#include "port/pm64.h"
#include "port/spm.h"          /* portSpmLinkPath: --link-spm */
#include "port/sticker_star.h" /* portSsLinkPath: --link-ss */
#include "port/remake_music.h"  /* portRemakeLinkFolderNow: --link-remake */
#include "port/costume.h"
#include "port/update_install.h"
#include "port/restart.h"
#include "port/art_recipe.h"
#include "port/build_id.h"
#include "port/offscreen.h"
#include "port/gpu_start.h"
#include "port/gpu_driver.h"
#include "port/linux_start.h"
#include "port/boot_fail.h"

void portOnlineInviteArgs(int* argc, char** argv); /* invite.cpp */
void portControllersInit(const char* userPath); /* port/settings/features/controllers.cpp */
void portPortableInit(void); /* portable_aurora.c: portable.txt beside the program */
void portLauncherLogsStart(void); /* portable_aurora.c: RecompLauncher's logs folder */
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#if defined(TARGET_OS_IOS) && TARGET_OS_IOS
#include "port/ios_pc.h"
#endif
#if defined(__APPLE__) && TARGET_OS_OSX
#include <CoreFoundation/CoreFoundation.h>
#endif
#ifdef __ANDROID__
#include "port/android_pc.h"
#endif
#if defined(__linux__) && !defined(__ANDROID__)
#include <unistd.h> /* access: the GPU's device node */
#endif

int ttyd_main(void); /* src/main.c, compiled with -Dmain=ttyd_main */

static void logCallback(AuroraLogLevel level, const char* module, const char* message, unsigned int len) {
    static const char* const sNames[] = {"DEBUG", "INFO", "WARNING", "ERROR", "FATAL"};
    /* (every line to stdout, the port's own stream: one buffered stream and an unbuffered second one in the same
       captured log split lines mid-line where stdout's buffer went out, and the tests' patterns missed them,
       ws_room_*_219_off's "[wide] cam" line; an error's line is flushed at once) */
    FILE* out = stdout;
    fprintf(out, "[%s: %s] %.*s\n", sNames[level], module, (int)len, message);
    if (level >= LOG_ERROR) {
        fflush(out);
    }
    /* no graphics device at all while starting: Paper Cut's message box instead of Aurora's, then its end
       (port/include/port/boot_fail.h; never returns then) */
    portBootFailAuroraLog((int)level, message, len);
    {
        /* the crash report's last lines, and its graphics adapter (crash_pc.c) */
        char line[240];
        snprintf(line, sizeof(line), "[%s: %s] %.*s", sNames[level], module, (int)len, message);
        portCrashLogLine(line);
        portFlightLog((int)level, message, len); /* its warnings, the adapter and driver (flight.h) */
        portLinuxStartAuroraLog((int)level, message, len); /* while starting (linux_start.h) */
        if (len > 16 && strncmp(message, "Graphics adapter", 16) == 0) {
            char full[600], gpu[160];
            const char* device;
            const char* api;
            snprintf(full, sizeof(full), "%.*s", (int)len, message);
            device = strstr(full, "Device: ");
            api = strstr(full, "API: ");
            if (device != NULL) {
                snprintf(gpu, sizeof(gpu), "%.*s%s%.*s", (int)strcspn(device + 8, "\r\n"), device + 8,
                         api != NULL ? ", " : "", api != NULL ? (int)strcspn(api + 5, "\r\n") : 0,
                         api != NULL ? api + 5 : "");
                portCrashSetGpu(gpu);
            }
        }
    }
    if (level == LOG_FATAL) {
        char text[400];
        snprintf(text, sizeof(text), "[%s] %.*s", module, (int)len, message);
        portCrashSetMessage(text); /* into the crash report (crash_pc.c) */
        fflush(stdout); /* the trace and Aurora's warnings before it */
        fflush(out);
        abort();
    }
}

/* SDL's log (the port's SDL_Log lines) into the crash report's last lines too */
static SDL_LogOutputFunction sSdlLog;
static void* sSdlLogData;

static void sdlLog(void* data, int category, SDL_LogPriority priority, const char* message) {
    (void)data;
    portCrashLogLine(message);
#if defined(__ANDROID__) || (defined(TARGET_OS_IOS) && TARGET_OS_IOS) || defined(__EMSCRIPTEN__)
    if (sSdlLog != NULL) {
        sSdlLog(sSdlLogData, category, priority, message); /* (logcat, the device's console, the browser's) */
    }
#else
    /* (stdout, as every port line: SDL's own writer is stderr, which split stdout's buffered lines mid-line in a
       captured log: sharp_text's SDL_Log inside a "[wide] cam" line, ws_room_*_219_off) */
    (void)category;
    printf("%s: %s\n", priority >= SDL_LOG_PRIORITY_ERROR ? "ERROR" : priority >= SDL_LOG_PRIORITY_WARN ? "WARN" : "INFO",
           message);
    if (priority >= SDL_LOG_PRIORITY_ERROR) {
        fflush(stdout);
    }
#endif
}

/* $TTYD_OFFSCREEN=1 (port/include/port/offscreen.h); off on phones, whose app is always on screen */
int portOffscreen(void) {
    static int sOffscreen = -1;
    if (sOffscreen < 0) {
#if defined(__ANDROID__) || (defined(TARGET_OS_IOS) && TARGET_OS_IOS) || defined(__EMSCRIPTEN__)
        sOffscreen = 0;
#else
        const char* v = getenv("TTYD_OFFSCREEN");
        sOffscreen = v != NULL && v[0] != '\0' && v[0] != '0';
#endif
    }
    return sOffscreen;
}

/* --game <path> or --game=<path>: the disc image, as the first argument gives it (the spelling launchers and
 * scripts use: RecompLauncher's recomplauncher.json starts the game so). Taken out and put first, where
 * portAuroraOpenDisc (disc_aurora.c), a restart and an update's start look for the disc; the last one given wins. */
static void gameOption(int* argc, char** argv) {
    char* path = NULL;
    int i = 1;
    while (i < *argc) {
        int taken = 0;
        if (strcmp(argv[i], "--game") == 0 && i + 1 < *argc) {
            path = argv[i + 1];
            taken = 2;
        } else if (strncmp(argv[i], "--game=", 7) == 0) {
            path = argv[i] + 7;
            taken = 1;
        } else if (strcmp(argv[i], "--game") == 0) {
            taken = 1; /* (a --game left with no path after it: dropped, never taken for the disc) */
        }
        if (taken == 0) {
            i++;
            continue;
        }
        memmove(&argv[i], &argv[i + taken], (size_t)(*argc - i - taken + 1) * sizeof(char*)); /* (with argv's NULL) */
        *argc -= taken;
    }
    if (path != NULL) {
        memmove(&argv[2], &argv[1], (size_t)*argc * sizeof(char*)); /* argv[1..argc], its NULL too, one on */
        argv[1] = path;
        (*argc)++;
    }
}

/* --prepare (with --game <path>): the setup step RecompLauncher runs after the copy is checked ("prepare" in
 * recomplauncher.json): no window (the hidden offscreen window, the sound to no device) and no launcher; the disc
 * checked as a start does, the art recipes' images made from it into the user folder's art_cache (what a first start's
 * "Preparing graphics" makes first), a marker left, and the end: status 0, or 1 with the reason on stderr (a disc that
 * can't be read, another game's). Taken out of the arguments, so --game still goes first. Nothing is downloaded,
 * and nothing is written outside the user folder. Returns whether it was given. */
static int prepareOption(int* argc, char** argv) {
    int i = 1, given = 0;
    while (i < *argc) {
        if (strcmp(argv[i], "--prepare") == 0) {
            given = 1;
            memmove(&argv[i], &argv[i + 1], (size_t)(*argc - i) * sizeof(char*)); /* (with argv's NULL) */
            (*argc)--;
        } else {
            i++;
        }
    }
    return given;
}

/* --link-pm64=<path>, --link-spm=<path>, --link-ss=<path>, --link-remake=<folder>: the player's own Paper Mario 64
 * ROM, Super Paper Mario (an RVZ or WIA file, or a Dolphin-extracted folder), Sticker Star (a decrypted .3ds/.cci/.cia
 * or a RomFS folder) and the Switch remake (the folder extracted from it: never a packed NSP/XCI/NCA), linked by the
 * setup step as Games and mods links them (port/include/port/pm64.h, spm.h, sticker_star.h, remake_music.h).
 * RecompLauncher's Easy Setup asks for them as optional add-ons (recomplauncher.json's inputs pm64, spm, ss and
 * remake, passed to --prepare); one not chosen leaves its whole argument out, and the link already made stays.
 * Taken out of the arguments wherever they are (never read as the disc); acted on with --prepare only. */
#define LINK_COUNT 4
static const char* sLinkPath[LINK_COUNT];
static const char* const kLinkFlags[LINK_COUNT] = {"--link-pm64=", "--link-spm=", "--link-ss=", "--link-remake="};
static const char* const kLinkInputs[LINK_COUNT] = {"pm64", "spm", "ss", "remake"};

static void linkOptions(int* argc, char** argv) {
    int i = 1;
    while (i < *argc) {
        int k, taken = 0;
        for (k = 0; k < LINK_COUNT && !taken; k++) {
            const size_t n = strlen(kLinkFlags[k]);
            if (strncmp(argv[i], kLinkFlags[k], n) == 0) {
                sLinkPath[k] = argv[i][n] != '\0' ? argv[i] + n : NULL; /* (an empty one: nothing to link) */
                taken = 1;
            }
        }
        if (!taken) {
            i++;
            continue;
        }
        memmove(&argv[i], &argv[i + 1], (size_t)(*argc - i) * sizeof(char*)); /* (with argv's NULL) */
        (*argc)--;
    }
}

/* the setup step's links (above), each said as RecompLauncher reads it: progress lines, and a file that isn't the
 * game it should be as "wrong-input <input> <reason>" (its Easy Setup row marked, the player asked again). 1 when
 * every one given linked */
static int prepareLinks(void) {
    static const char* const kNames[LINK_COUNT] = {"Paper Mario 64", "Super Paper Mario", "Paper Mario: Sticker Star",
                                                   "Paper Mario: The Thousand-Year Door for Nintendo Switch"};
    int k;
    for (k = 0; k < LINK_COUNT; k++) {
        char why[512] = "";
        int ok;
        if (sLinkPath[k] == NULL) {
            continue;
        }
        printf("progress 0.05 Linking your %s\n", kNames[k]);
        fflush(stdout);
        if (k == 0) {
            ok = portPm64LinkFile(sLinkPath[k], why, sizeof(why)) != PM64_NONE;
        } else if (k == 1) {
            ok = portSpmLinkPath(sLinkPath[k], why, sizeof(why)) == PORT_SPM_LINKED;
        } else if (k == 2) {
            ok = portSsLinkPath(sLinkPath[k], why, sizeof(why)) == PORT_SS_LINKED;
        } else {
            ok = portRemakeLinkFolderNow(sLinkPath[k], why, sizeof(why));
        }
        if (!ok) {
            size_t c;
            for (c = 0; why[c] != '\0'; c++) {
                if (why[c] == '\n' || why[c] == '\r' || why[c] == '\t') {
                    why[c] = ' '; /* (the reason on the one line) */
                }
            }
            fprintf(stderr, "%s: %s\n", kNames[k], why);
            fflush(stderr);
            printf("wrong-input %s %s\n", kLinkInputs[k], why[0] != '\0' ? why : "That file couldn't be linked.");
            fflush(stdout);
            return 0;
        }
        printf("[prepare] %s linked\n", kNames[k]);
        fflush(stdout);
    }
    return 1;
}

/* the prepare step's marker, <user folder>/art_cache/prepared.txt (recomplauncher.json's prepare "done"): one line
 * for each game id prepared, "<game id> <Paper Cut version>", the build version RecompLauncher's guide asks for (a
 * new release prepares again). Its text into text (cap bytes), its path into path; the art_cache folder made */
static void prepareMarkerRead(const char* userPath, char* path, size_t pathCap, char* text, size_t cap) {
    FILE* f;
    size_t n = 0;
    const size_t u = userPath != NULL ? strlen(userPath) : 0;
    snprintf(path, pathCap, "%s%sart_cache", userPath != NULL ? userPath : ".",
             u > 0 && (userPath[u - 1] == '/' || userPath[u - 1] == '\\') ? "" : "/");
    SDL_CreateDirectory(path);
    snprintf(path + strlen(path), pathCap - strlen(path), "/prepared.txt");
    text[0] = '\0';
    f = portFopen(path, "rb");
    if (f != NULL) {
        n = fread(text, 1, cap - 1, f);
        text[n] = '\0';
        fclose(f);
    }
}

/* 1 when the marker has this game's line for this version: prepared already, nothing to do */
static int prepareBuilt(const char* userPath) {
    char path[4096], text[1024], all[1032], line[128];
    prepareMarkerRead(userPath, path, sizeof(path), text, sizeof(text));
    snprintf(all, sizeof(all), "\n%s", text); /* (each line after a newline, the first one too) */
    snprintf(line, sizeof(line), "\n%s %s\n", PORT_GAME_ID, portBuildVersion());
    return strstr(all, line) != NULL;
}

/* the marker without this game's line, then (done) with it for this version: taken out before the images are made
 * and written only once they are, so a run cut short never reads as prepared. 1 if written */
static int prepareMarkerSet(const char* userPath, int done) {
    char path[4096], text[1024], kept[1024];
    const size_t id = strlen(PORT_GAME_ID);
    size_t k = 0;
    FILE* f;
    prepareMarkerRead(userPath, path, sizeof(path), text, sizeof(text));
    for (char* line = text; *line != '\0';) {
        char* end = strchr(line, '\n');
        const size_t len = end != NULL ? (size_t)(end - line) + 1 : strlen(line);
        const int mine = strncmp(line, PORT_GAME_ID, id) == 0 && (line[id] == ' ' || line[id] == '\n' ||
                                                                  line[id] == '\r' || line[id] == '\0');
        if (!mine && k + len < sizeof(kept)) {
            memcpy(kept + k, line, len);
            k += len;
        }
        line += len;
    }
    kept[k] = '\0';
    f = portFopen(path, "wb");
    if (f == NULL) {
        return 0;
    }
    fputs(kept, f);
    if (done) {
        fprintf(f, "%s %s\n", PORT_GAME_ID, portBuildVersion());
    }
    return fclose(f) == 0;
}

int aurora_main(int argc, char* argv[]) {
    AuroraInfo info;
    int prepare;
    const char* pos = getenv("TTYD_WINDOW_POS");
    AuroraConfig config = {
        .appName = "ttyd",
        .logCallback = &logCallback,
        /* MEM1, the game's arena: 128 MiB like the headless backend (os_pc.c),
         * as the PC heaps are sized up for 8-byte pointers (memory.c). */
        .mem1Size = 128 * 1024 * 1024,
        /* ARAM (16 MiB, as on the GameCube): MusyX sample memory, see ar_aurora.c. */
        .mem2Size = 16 * 1024 * 1024,
    };
    /* the waiter a restart leaves in an AppImage or a Flatpak (port/include/port/restart.h):
     * it only waits for the game it started, then ends */
    portWaitForStartedIfAsked();
    portUtf8EnvInit(); /* (the user folder from $TTYD_USER_DIR as UTF-8 on Windows too: port/file_pc.h) */
    /* portable mode: the user folder and caches beside the program, as
     * $TTYD_USER_DIR and $TTYD_CACHE_DIR below (portable_aurora.c) */
    portPortableInit();
    /* --version: the build's version and nothing else (no window, no network):
     * what packagers and the release's own checks run (tools/port/linux_packages.py) */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--version") == 0) {
            printf("Paper Cut %s\n", portBuildVersion());
            return 0;
        }
        /* --settings-layout-check: every setting has its place on the settings page, no tab has more than 6
         * pages and no page more than 8 rows (the build's own check after linking, CMakeLists.txt;
         * port/settings/settings_ui.cpp portSettingsLayoutCheck, which names each on stderr); fails on any */
        if (strcmp(argv[i], "--settings-layout-check") == 0) {
            const int problems = portSettingsLayoutCheck();
            printf("settings layout: %d problem(s) (a setting without a place, a tab with more than 6 pages, "
                   "a page with more than 8 rows)\n",
                   problems);
            return problems == 0 ? 0 : 1;
        }
        /* --boot-fail <kind> [pid]: the message box for a start that died before its first frame, shown by this
         * program started again (port/include/port/boot_fail.h): no window, no GPU */
        if (strcmp(argv[i], "--boot-fail") == 0) {
            return portBootFailRun(i + 1 < argc ? argv[i + 1] : "crash",
                                   i + 2 < argc ? strtoul(argv[i + 2], NULL, 10) : 0, NULL);
        }
    }
    prepare = prepareOption(&argc, argv); /* --prepare: RecompLauncher's setup step, no window */
    linkOptions(&argc, argv);             /* --link-pm64= and the rest: the setup step's add-ons */
    /* under RecompLauncher, the output into its logs folder, the last runs kept (after the options above, whose
     * answers stay on stdout). Not the setup step's: the launcher reads its progress and wrong-input lines from
     * stdout, and keeps what it printed itself */
    if (!prepare) {
        portLauncherLogsStart();
    }
    portLogPipeStart(); /* (a log on disk written by a thread of its own: port/bg_write.h) */
    /* an invite link among the arguments (papercut://join/<CODE>): taken out, for
     * the launcher's Online tab; on Windows, those links pointed at this exe
     * (port/settings/features/invite.cpp) */
    portOnlineInviteArgs(&argc, argv);
    if (prepare) {
        /* RecompLauncher's setup step: "progress <0-1> <text>" lines on stdout, shown under the step */
        printf("progress 0 Checking your disc\n");
        fflush(stdout);
        /* the window never shown, no launcher, the disc straight in; a bad one ends on stderr (disc_aurora.c) */
        static const char* const kNames[] = {"TTYD_OFFSCREEN", "TTYD_NO_LAUNCHER", "TTYD_DISC_DIRECT", "TTYD_PREPARE"};
        for (size_t k = 0; k < sizeof(kNames) / sizeof(kNames[0]); k++) {
            portSetEnvUtf8(kNames[k], "1");
            SDL_SetEnvironmentVariable(SDL_GetEnvironment(), kNames[k], "1", true);
        }
    }
    gameOption(&argc, argv); /* --game <path>: the disc, as argv[1] */

    /* an update downloaded last time (port/include/port/update_install.h): in
     * place before anything else, then the new program started instead */
    portUpdateApplyStaged(argc, argv);

#ifdef __ANDROID__
    /* logcat, env.txt (Android has no environment to set the switches below) */
    portAndroidEarlyInit();
    pos = getenv("TTYD_WINDOW_POS");
#endif
#if defined(TARGET_OS_IOS) && TARGET_OS_IOS
    portIosLoadEnv(); /* Documents/env.txt: the switches below, for debugging on a device */
    /* any way up until the settings are read (their Orientation narrows it,
     * port/src/aurora/layout_aurora.c); Aurora's default is landscape only */
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight Portrait");
#endif
    /* $TTYD_WINDOW_POS=x,y: e.g. off-screen for unattended runs (map_sweep
     * with captures); rendering and captures go on as usual. */
    /* $TTYD_CACHE_DIR: Aurora's pipeline/shader caches elsewhere than the
     * user's app data (map_sweep gives each run its own). */
    if (getenv("TTYD_CACHE_DIR") != NULL && getenv("TTYD_CACHE_DIR")[0] != '\0') {
        config.cachePath = getenv("TTYD_CACHE_DIR");
        /* made if it isn't there: Aurora opens its databases in it and doesn't make it, and without the pipeline
           cache open the bundled seed (merged into it) went unused, every pipeline built on demand */
        SDL_CreateDirectory(config.cachePath);
    }
    /* $TTYD_USER_DIR: memory card images and settings elsewhere (map_sweep:
     * parallel runs sharing one card image can block each other). */
    if (getenv("TTYD_USER_DIR") != NULL) {
        config.userPath = getenv("TTYD_USER_DIR");
        if (config.cachePath == NULL) {
            /* the caches with it (its "cache" folder), never the player's own app data: a run with a folder of its
               own used and pruned the player's pipeline cache */
            static char sCache[1024];
            const char* u = config.userPath;
            const size_t n = strlen(u);
            snprintf(sCache, sizeof(sCache), "%s%scache", u, n > 0 && (u[n - 1] == '/' || u[n - 1] == '\\') ? "" : "/");
            SDL_CreateDirectory(sCache);
            config.cachePath = sCache;
        }
    }
    /* $TTYD_PAUSE_UNFOCUSED: also pause while another window has the focus
     * (minimized or hidden always pauses, port/src/common/pause_pc.c). */
    config.pauseOnFocusLost = getenv("TTYD_PAUSE_UNFOCUSED") != NULL;
    /* $TTYD_OFFSCREEN=1: the window never shown, the sound to no device
     * (port/include/port/offscreen.h) */
    if (portOffscreen()) {
        config.offscreen = true;
        SDL_SetHintWithPriority(SDL_HINT_AUDIO_DRIVER, "dummy", SDL_HINT_OVERRIDE);
        printf("[offscreen] the window stays hidden; sound to the dummy device\n");
    }
#if defined(TARGET_OS_IOS) && TARGET_OS_IOS
    /* iOS: memory cards and settings in Documents/Saves (in the Files app, so
     * .gci saves can be exchanged with Dolphin), caches in Library/Caches (not
     * backed up). Aurora's default for both is Library/Application Support. */
    if (config.userPath == NULL) {
        config.userPath = portIosSavesDir();
        /* before anything reads the folder: a change left part way finished, a restore or a move from an older
         * Paper Cut app done, the first start's backup (port/settings/features/app_move.cpp) */
        portIosAppDataAtStart();
    }
    if (config.cachePath == NULL) {
        config.cachePath = portIosCacheDir();
    }
#endif
    /* the window's saved size and place, and full screen from the start
     * (port/settings/features/window.cpp). -1: anywhere, as Aurora takes it
     * (0, 0 put the window in the screen's corner). */
    config.windowPosX = config.windowPosY = -1;
    if (pos != NULL && strchr(pos, ',') != NULL) {
        config.windowPosX = atoi(pos);
        config.windowPosY = atoi(strchr(pos, ',') + 1);
    }
    /* RecompLauncher's Big Picture ($RECOMPLAUNCHER_MODE=bigpicture, Play pressed there): full screen for this run
     * ($TTYD_SET_fullscreen, the full-screen kind last chosen), settings.txt keeping the player's display mode;
     * the launcher's controller look from its first frame (launcher_ui.cpp) */
    {
        const char* mode = getenv("RECOMPLAUNCHER_MODE");
        if (mode != NULL && strcmp(mode, "bigpicture") == 0 && getenv("TTYD_SET_fullscreen") == NULL &&
            portSettingsPeek(config.userPath, "fullscreen", portSteamDeck()) == 0) {
            const char* kind = portSettingsPeek(config.userPath, "fullscreen_kind", 1) == 2 ? "2" : "1";
            portSetEnvUtf8("TTYD_SET_fullscreen", kind);
            SDL_SetEnvironmentVariable(SDL_GetEnvironment(), "TTYD_SET_fullscreen", kind, true);
            printf("[launcher] Big Picture: full screen for this run (fullscreen=%s), the saved display mode kept\n",
                   kind);
        }
    }
    {
        int full = 0;
        portWindowConfig(config.userPath, &config.windowPosX, &config.windowPosY, &config.windowWidth,
                         &config.windowHeight, &full);
        config.startFullscreen = full != 0 && !config.offscreen;
    }
    {
        /* $TTYD_WINDOW_SIZE=<w>x<h> (tests: a set size for full-size captures, $TTYD_SHOT_FINAL; offscreen too) */
        const char* ws = getenv("TTYD_WINDOW_SIZE");
        int w = 0, h = 0;
        if (ws != NULL && sscanf(ws, "%dx%d", &w, &h) == 2 && w >= 320 && h >= 240) {
            config.windowWidth = (uint32_t)w;
            config.windowHeight = (uint32_t)h;
            config.startFullscreen = false;
        }
    }
    /* Texture dumps for pack makers ($TTYD_DUMP_TEXTURES, the settings' Mods
     * tab): Aurora takes the option only at its start. */
    config.allowTextureDumps = getenv("TTYD_DUMP_TEXTURES") != NULL ||
                               portSettingsPeek(config.userPath, "dump_textures", 0) != 0;
    /* 4x anti-aliasing (the msaa setting; $TTYD_MSAA=0/1 overrides): the count
     * at start; a change while playing applies at once (display_aurora.c) */
    {
        const char* msaa = getenv("TTYD_MSAA");
        config.msaa = (msaa != NULL ? atoi(msaa) : portSettingsPeek(config.userPath, "msaa", 0)) ? 4 : 1;
    }
    /* vsync as set (settings_aurora.c's default, on), so the window's first surface has its present mode: Aurora
     * took vsync off (the config's zero) and the settings' first apply configured it again, a flash as the game
     * opened (GitHub #86) */
    config.vsync = portSettingsPeek(config.userPath, "vsync", 1) != 0;
    /* Safe graphics and the graphics API chosen (port/include/port/safe_graphics.h) */
    portSafeGraphicsConfig(&config);
    /* a Linux handheld (port/include/port/handheld.h): OpenGL ES, smaller graphics buffers, full screen */
    portHandheldConfig(&config);
    /* Aurora holds a frame at most a second for pipelines it waits on (no pop-in), then builds the rest in the
     * background (a slow CPU's new room held for many seconds, whitened by Windows as not responding). Tests
     * ($TTYD_FAST) wait without a limit, so a loaded machine never changes what they capture. */
    if (getenv("TTYD_FAST") != NULL && SDL_getenv("AURORA_BLOCKING_BUDGET_MS") == NULL) {
        SDL_SetEnvironmentVariable(SDL_GetEnvironment(), "AURORA_BLOCKING_BUDGET_MS", "0", true);
    }
    /* $TTYD_GPU=d3d12|d3d11|vulkan|metal|opengles: that graphics API first
     * (the others if it fails), to reproduce a player's report on another
     * API (a Steam Deck's Vulkan on a Windows PC) */
    {
        static const struct {
            const char* name;
            AuroraBackend backend;
        } apis[] = {
            {"d3d12", BACKEND_D3D12}, {"d3d11", BACKEND_D3D11},       {"vulkan", BACKEND_VULKAN},
            {"metal", BACKEND_METAL}, {"opengles", BACKEND_OPENGLES},
        };
        const char* gpu = getenv("TTYD_GPU");
        size_t i;
        for (i = 0; gpu != NULL && i < sizeof(apis) / sizeof(apis[0]); i++) {
            if (strcmp(gpu, apis[i].name) == 0) {
                config.desiredBackend = apis[i].backend;
                break;
            }
        }
        if (gpu != NULL && i == sizeof(apis) / sizeof(apis[0])) {
            printf("[gpu] TTYD_GPU=%s is not d3d12, d3d11, vulkan, metal or opengles: ignored\n", gpu);
        }
    }
    /* the crash report's place known before anything can crash (Aurora's start, a graphics driver's),
     * the last run's report kept for the recovery screen (settings_aurora.c) */
    portCrashReportEarly(config.userPath);
    /* until the first frame: a crash or a stalled start shows a plain message box (port/include/port/boot_fail.h);
     * a last start that ended so is noted for the Safe graphics offer */
    portBootFailStart(config.userPath);
    portCrashBootBegin();
    portCrashInit();
    /* the flight recorder: on storage as the run goes, the last run's kept (port/include/port/flight.h) */
    portFlightStart(config.userPath);
    /* Linux: the package, session, display sockets, GPU and Vulkan drivers, to the log and start_linux.txt
       (port/include/port/linux_start.h) */
    portLinuxStartBegin(config.userPath);
#if defined(__APPLE__) && TARGET_OS_OSX
    /* No window restoration: after a crash or a killed run, macOS would ask
     * "reopen windows?" in a modal alert before the game starts (blocking
     * unattended runs behind an off-screen window). SDL registers the same
     * default, but only once launching has finished, after that alert. */
    CFPreferencesSetAppValue(CFSTR("ApplePersistenceIgnoreState"), kCFBooleanTrue, kCFPreferencesCurrentApplication);
    CFPreferencesAppSynchronize(kCFPreferencesCurrentApplication);
#endif
#if defined(__linux__) && !defined(__ANDROID__)
    /* A Linux machine with no GPU at all (no /dev/dri render node: a virtual
     * machine, a container, the AppImage catalog's test) draws with Mesa's
     * software Vulkan (lavapipe) rather than not at all: Aurora passes over a
     * CPU adapter and ends on its Null backend, which can't draw the launcher
     * and stops. Where there is a GPU, it is used as before.
     * $TTYD_ALLOW_CPU_GPU=1 / 0 forces either way. */
    {
        const char* cpu = getenv("TTYD_ALLOW_CPU_GPU");
        if (cpu != NULL && cpu[0] != '\0') {
            config.allowCpuAdapter = cpu[0] != '0';
        } else {
            char node[32];
            int n;
            config.allowCpuAdapter = true;
            for (n = 128; n < 136; n++) {
                snprintf(node, sizeof(node), "/dev/dri/renderD%d", n);
                if (access(node, F_OK) == 0) {
                    config.allowCpuAdapter = false;
                    break;
                }
            }
        }
        if (config.allowCpuAdapter) {
            printf("[gpu] no GPU device (/dev/dri): a software adapter is allowed\n");
        }
    }
#endif
    /* a GPU driver of the player's own (Android on arm64; port/include/port/gpu_driver.h): decided and loaded
     * before the graphics start, and before gpu_start reads its record (a crash with that driver is its own) */
    portGpuDriverConfig(&config);
    /* a graphics API that ended the last start while it started: passed over (port/include/port/gpu_start.h) */
    portGpuStartConfig(&config);
    {
        /* tests (port/include/port/boot_fail.h): a start held as in a hung driver, or Aurora's no-device end */
        const char* test = getenv("TTYD_CRASH_TEST");
        if (test != NULL && strcmp(test, "boot_stall") == 0) {
            printf("[crash test] boot_stall: the start held as a graphics driver that never answers\n");
            fflush(stdout);
            portCrashSetGpuStarting("Direct3D 12 (test)");
            for (;;) {
                SDL_Delay(1000);
            }
        }
        if (test != NULL && strcmp(test, "no_device") == 0) {
            static const char kText[] = "ttyd found no graphics device it can draw with.\n\n(simulated: "
                                        "$TTYD_CRASH_TEST=no_device)";
            printf("[crash test] no_device\n");
            logCallback(LOG_ERROR, "aurora", kText, (unsigned int)(sizeof(kText) - 1));
        }
    }
    {
        /* The pipelines kept built (GXAurora.h AuroraSetPipelineBudget), set before Aurora warms them: a phone keeps
         * 3000, the ones unused for 30 s let go past it, and warms only the earliest used 750 configurations. Every
         * configuration the pipeline cache had seen was built at every layout the scene had and kept for the run, a
         * compiled shader and its GPU state each: 18,276 on an iPhone 17 Pro, its 3.4 GB limit reached at gor_04
         * (flight record 11-30). $TTYD_PIPELINE_BUDGET=N (0: none) says; $TTYD_REMAKE_PHONE=1 measures a phone's */
        unsigned budget = 0;
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
        budget = 3000;
#endif
        {
            const char* p = getenv("TTYD_REMAKE_PHONE");
            if (p != NULL && p[0] != '\0') {
                budget = p[0] != '0' ? 3000 : budget;
            }
            const char* b = getenv("TTYD_PIPELINE_BUDGET");
            if (b != NULL && b[0] != '\0') {
                budget = (unsigned)strtoul(b, NULL, 10);
            }
        }
        if (budget != 0) {
            AuroraSetPipelineBudget(budget, 1800);
        }
    }
    info = aurora_initialize(argc, argv, &config);
    portGpuStartDeviceUp(); /* (until the first frame, nothing here is the driver's: no disc never marks an API) */
    portGpuDriverAfterInit(); /* (a custom driver that made no Vulkan device: the system driver next start) */
    portLinuxStartVideo(); /* the video driver SDL picked and the window */
    portFlightMark("phase: graphics up");
    {
        extern uintptr_t OSBaseAddress; /* Aurora's MEM1 (dolphin/os.h) */
        if (OSBaseAddress != 0) {
            portCheckHostAddress((const void*)OSBaseAddress, "the game's memory (MEM1)");
        }
    }
    /* SIGTERM, SIGINT, SIGHUP (Steam's Exit game, a logout, Ctrl+C): the normal quit, never a
     * crash report (crash_pc.c); after SDL's own handlers, which it chains to */
    portCrashQuitSignalsInit();
    {
        void portHeadlessProfileStart(void); /* $TTYD_PROFILE (port/src/headless/platform/profile_pc.c) */
        portHeadlessProfileStart();
    }
    SDL_GetLogOutputFunction(&sSdlLog, &sSdlLogData);
    SDL_SetLogOutputFunction(sdlLog, NULL);
#ifdef __ANDROID__
    portAndroidInit(); /* crash reports to logcat, background pause */
#endif
#if defined(TARGET_OS_IOS) && TARGET_OS_IOS
    portIosLifecycleInit(); /* online play through the background (ios_app.m) */
#endif
    portRelInit(argv[0]);
    /* the port's name and logo on the window (Aurora's appName "ttyd" names
     * the user folder, which keeps the saves), and its fonts for the launcher
     * and the settings page (port/settings/launcher_style.cpp) */
    if (aurora_get_window() != NULL) {
        extern const unsigned char portIcon64[];
        SDL_Surface* icon = SDL_CreateSurfaceFrom(64, 64, SDL_PIXELFORMAT_RGBA32, (void*)portIcon64, 64 * 4);
        SDL_SetWindowTitle(aurora_get_window(), "Paper Cut");
        if (icon != NULL) {
            SDL_SetWindowIcon(aurora_get_window(), icon);
            SDL_DestroySurface(icon);
        }
    }
    {
        extern void portWorkerPipelinesInit(const char* cacheDir); /* port/worker_pipelines.h: built ahead */
        portWorkerPipelinesInit(info.cachePath);
    }
    portControllersInit(info.userPath); /* every kind of controller: the mappings (controllers.cpp) */
    portTrInit(info.userPath); /* the language packs, for the fonts (port/include/port/tr.h) */
    portUiInit();
    portKeyboardDefaults(); /* before PADInit: the default keys (settings_ui.cpp) */
    /* the controllers and keyboard up now, so the launcher's Settings tab
     * shows the keys and can change them (the game's own PADInit, in
     * DEMOPadInit, then finds it done) */
    PADInit();
    portKeyboardActivate();
    /* The 4:3 picture keeps its shape in any window or screen (bars beside it
     * on a phone, a resized or full-screen desktop window). Aurora starts
     * with FIT as its GX state but sizes the framebuffer to the window until
     * a policy is set, which stretched the picture (1.6x wide on a 19.5:9
     * iPhone). */
    AuroraSetViewportPolicy(AURORA_VIEWPORT_FIT);
    portWidescreenInit();
    /* $TTYD_FAST (tests, map_sweep captures): draws wait for their pipeline
     * instead of being skipped while it compiles, so every frame is complete
     * and runs are repeatable. Interactive play: the settings' "no pop-in"
     * (on by default, port/src/aurora/settings_aurora.c). */
    if (getenv("TTYD_FAST") != NULL && getenv("TTYD_DRAWS_NOWAIT") == NULL) {
        AuroraSetDrawsBlocking(true);
    }

    portSettingsLoad(info.userPath); /* settings.txt (port/include/port/settings.h); the launcher shows them */
    portHandheldPreset(); /* a handheld's first start: the Handheld preset (handheld_aurora.c) */
    portSafeGraphicsStart(); /* Safe graphics' settings for the run (port/include/port/safe_graphics.h) */
    /* phones and tablets: the graphics capped by the device's memory, the memory watched, and the note when
     * the system closed the last run (port/include/port/mem_guard.h) */
    portMemGuardStart(info.userPath);
    portWindowRestore(pos != NULL); /* inside a screen, maximized as it was (window.cpp) */
    {
        /* an offscreen run's $TTYD_WINDOW_SIZE under Aurora's 640x480 floor (a phone held sideways in points,
         * 874x402): set again now the window is made, as Aurora made it at least 640x480 */
        const char* ws = getenv("TTYD_WINDOW_SIZE");
        int w = 0, h = 0;
        if (portOffscreen() && aurora_get_window() != NULL && ws != NULL && sscanf(ws, "%dx%d", &w, &h) == 2 &&
            w >= 320 && h >= 240 && (w < 640 || h < 480)) {
            SDL_SetWindowSize(aurora_get_window(), w, h);
        }
    }
    /* the setup step's add-ons Easy Setup asked for (above), linked before the disc is looked at: the links are the
     * user folder's, the same for every version, and a disc of another version hands the step to that version's
     * build with the disc alone (portLauncherPrepareOtherVersion). A pick that changed is linked again on a rerun */
    if (prepare && !prepareLinks()) {
        aurora_shutdown();
        return 1;
    }
    /* The user's own disc image (disc_aurora.c): the argument, or the launcher. */
    if (!portAuroraOpenDisc(argc, argv, info.userPath)) {
        aurora_shutdown();
        return 1;
    }
    if (prepare) {
        /* this version prepared by this release already (a rerun: RecompLauncher runs the step after each update) */
        if (prepareBuilt(info.userPath)) {
            printf("progress 1 Already built\n");
            fflush(stdout);
            aurora_shutdown();
            return 0;
        }
        printf("progress 0.1 Making Paper Cut's graphics from your disc\n");
        fflush(stdout);
        if (!prepareMarkerSet(info.userPath, 0)) {
            fprintf(stderr, "Paper Cut couldn't write to its data folder (art_cache/prepared.txt). Check that the "
                            "drive has room and isn't read-only.\n");
            aurora_shutdown();
            return 2;
        }
        portArtPrepare(info.userPath); /* the images the recipes make from the disc, kept in art_cache */
        if (!prepareMarkerSet(info.userPath, 1)) {
            fprintf(stderr, "Paper Cut couldn't write to its data folder (art_cache/prepared.txt). Check that the "
                            "drive has room and isn't read-only.\n");
            aurora_shutdown();
            return 2;
        }
        printf("[prepare] done: the art recipes' images for %s are in the user folder's art_cache\n", PORT_GAME_ID);
        printf("progress 1 Done\n");
        fflush(stdout);
        aurora_shutdown();
        return 0;
    }

    portFlightMark("phase: disc opened");
    portLuigiModelInit(); /* Luigi's model with our animations, from the disc (docs/LUIGI_ANIMS.md) */
    portPm64CacheRepair(); /* an older PM64 cache's new parts, from the linked ROM (port/include/port/pm64.h) */
    portPm64ModelsInit(); /* the PM64 partners' own TTYD models, from the disc (pm64_models_pc.c) */
    portSkinsInit(info.userPath); /* partner skins from the user folder's skins/ (docs/COSTUMES.md) */
    portArtPrepare(info.userPath); /* "Preparing graphics": the art recipes run on the disc (art/RECIPES.md) */
    portLuigiFacesInit(); /* Play as Luigi's faces the recipes made; before the mods apply */
    portPeachParasolInit(); /* Peach's parasol the recipe made, on her models (docs/PLAY_AS.md) */
    portReplayEarly(); /* a playback's randomizer settings, before the mods apply the randomizer (replay.cpp) */
    portModsInit(info.userPath, info.cachePath); /* the mods folder, loose textures (port/mods/mods.cpp) */
    portFlightMark("phase: preparing graphics");
    {
        /* port/worker_pipelines.h: the custom draws' built ahead, counted by the wait below (after the art
           recipes: their GPU work waited behind these builds, 2.5 s to 21 s) */
        extern void portWorkerPipelinesAhead(void);
        portWorkerPipelinesAhead();
    }
    portPipelineWarmupWait(); /* "Preparing graphics": every known pipeline built first */
    portReplayStartup();   /* a replay's recording or playback, asked for by the restart (replay.cpp) */
    portFlightMark("phase: the game starts");
    portAuroraBeginFrame();
    return ttyd_main();
}
