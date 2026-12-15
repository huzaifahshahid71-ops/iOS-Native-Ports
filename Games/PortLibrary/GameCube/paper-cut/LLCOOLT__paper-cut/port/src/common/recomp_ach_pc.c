/* Recomp Achievements (port/include/port/achievements.h): every achievement Paper Cut gives, told to
 * RecompLauncher when it started the game, so its list (Beaten, Mastered, the leaderboards) follows the game's own.
 *
 * Through Recomp Achievements' own library (libs/rl_achievements, github.com/elripalda/RecompAchievements v1.2.0):
 * it is inert unless RecompLauncher started the game ($RL_SESSION: its local pipe on Windows, a unix socket on Linux
 * and macOS; on Android the RL_SESSION extra of the intent, a local TCP port and key, read through SDL). Nothing
 * else is opened: no network, no file. What goes out is the launcher's own protocol: hello (this game's id and
 * version), save_loaded, an event per achievement earned (its name key: "chapter1"; "earlier" for one the loaded
 * file already had), lboard (a board's id and a value), casual (the practice tools changed the game). The library
 * keeps the lines that matter while the launcher can't be reached and sends them once it can, and never waits on
 * the game's thread. From the launcher only "quiet" is used (it shows the notices itself: the game's toast stands
 * down).
 *
 * The launcher's list maps each event to its achievement. It is generated from achievements_pc.c's kList and
 * kBoards by tools/port/gen_recomp_achievements.py (packaging/recomp_achievements.json, uploaded in RecompLauncher's
 * developer hub), and tools/port/gen_recomp_achievements.py --check fails when the two differ.
 *
 * On under the "achievements_recomp" setting (Journal > Progress; on by default: without RecompLauncher it does
 * nothing). Turned off, the library is shut down; turned on again, it starts over and tells the loaded file's
 * record again. A save's record is told as it loads (save_loaded, then each achievement it has as "earlier"), so
 * what was earned before RecompLauncher was used counts too (as Casual, the launcher's rule for those).
 *
 * Test Mode (the library's): $RL_ACH_TEST=<a list .json> and no launcher writes every message to stderr and
 * $RL_ACH_TEST_LOG ("[Recomp Achievements] Unlocked #2 ..."), with PROBLEM for an event not on the list. iPhone,
 * iPad and the web build have no RecompLauncher: compiled out there (each call does nothing). */
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#if defined(__EMSCRIPTEN__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
#define PORT_RECOMP 0
#else
#define PORT_RECOMP 1
#endif

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "port/achievements.h"
#include "port/build_id.h"
#include "port/practice.h"
#include "port/settings.h"

#if PORT_RECOMP

#include <rl_achievements.h>

/* the game's id in hello (its RecompLauncher catalog id; the list's "game") */
#define RECOMP_GAME "paper-cut"

static int* sOn;
static int sStarted;    /* rl_ach_init ran (and rl_ach_shutdown not since) */
static int sConnected;  /* the last frame's rl_ach_connected, for the log */
static int sCasualSaid; /* casual told since the last load */

static int on(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("achievements_recomp", 1, 0, 1);
    }
    return *sOn != 0;
}

/* what the loaded file has earned: a save loaded, then each as "earlier" (kept, never Ranked) */
static void sendRecord(void) {
    int i, n = 0;
    if (portAchievementFile()[0] == '\0') {
        return;
    }
    rl_ach_save_loaded();
    for (i = 0; i < portAchievementCount(); i++) {
        if (portAchievementEarned(i) != NULL) {
            rl_ach_event_earlier(portAchievementSlug(i));
            n++;
        }
    }
    printf("[recomp] a save loaded: %d earned told\n", n);
    fflush(stdout);
}

static void start(void) {
    char version[64];
    snprintf(version, sizeof(version), "%s", portBuildVersion());
    version[strcspn(version, "+")] = '\0'; /* (a dev build's commit isn't a version) */
    rl_ach_set_info(RECOMP_GAME, version);
    rl_ach_init("", NULL, NULL); /* (no console memory: Paper Cut tells each achievement itself, by event) */
    sStarted = 1;
    sConnected = 0;
    sCasualSaid = 0;
    sendRecord(); /* (a file already loaded when the setting was turned on) */
}

void portRecompAchFrame(void) {
    if (!on()) {
        if (sStarted) {
            rl_ach_shutdown();
            sStarted = 0;
            printf("[recomp] off\n");
            fflush(stdout);
        }
        return;
    }
    if (!sStarted) {
        start();
    }
    rl_ach_frame();
    if (rl_ach_connected() != sConnected) {
        sConnected = rl_ach_connected();
        printf("[recomp] %s\n", sConnected ? "connected to RecompLauncher" : "RecompLauncher has gone");
        fflush(stdout);
    }
}

void portRecompAchRecordLoaded(void) {
    sCasualSaid = 0;
    if (sStarted) {
        sendRecord();
    }
}

void portRecompAchEarned(int i, int earlier) {
    if (!sStarted) {
        return;
    }
    if (earlier) {
        rl_ach_event_earlier(portAchievementSlug(i));
    } else {
        rl_ach_event(portAchievementSlug(i));
    }
}

void portRecompAchCasual(const char* reason) {
    if (sCasualSaid || !sStarted) {
        return;
    }
    sCasualSaid = 1;
    rl_ach_casual(reason != NULL ? reason : "");
}

void portRecompAchBoard(int id, int value) {
    if (sStarted) {
        rl_ach_lboard((uint32_t)id, (int32_t)value);
    }
}

int portRecompAchQuietToasts(void) {
    return sStarted && rl_ach_connected() && rl_ach_quiet_toasts();
}

#else /* no RecompLauncher on this platform */

void portRecompAchFrame(void) {
}
void portRecompAchRecordLoaded(void) {
}
void portRecompAchEarned(int i, int earlier) {
    (void)i;
    (void)earlier;
}
void portRecompAchCasual(const char* reason) {
    (void)reason;
}
void portRecompAchBoard(int id, int value) {
    (void)id;
    (void)value;
}
int portRecompAchQuietToasts(void) {
    return 0;
}

#endif
