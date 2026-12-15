/* Practice and speedrun tools, the game's side (port/include/port/practice.h):
 * the timer and its splits, LiveSplit's commands, frame advance and the RNG.
 * Off until a setting says otherwise; nothing here changes what the game does
 * except the RNG seeding the player asks for. */
#include "port/file_pc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver/seqdrv.h"
#include "port/statesync.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "port/resume.h"
#include "mario/mariost.h"
#include "port/platform.h"
#include "port/practice.h"
int portPracticeCanEdit(void); /* port/include/port/practice_tools.h (whose stat names are stats.h's too) */
#include "port/stats.h"
#include "port/costume.h"
#include "port/area_maps.h"
#include "port/sound_guide.h"
#include "port/explore_aids.h"
#include "port/pm64_media.h"
#include "port/members.h" /* portMemberFileLoaded */
#include "port/spm.h" /* portSpmPixlFileLoaded */
#include "port/coop_mobj_hit.h" /* portKoopsBackFileLoaded */
#include "port/settings.h"
#include "port/shared_storage.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/journal_quests.h"
#endif
#define makeDir(p) portMkdir(p) /* (UTF-8 paths: port/file_pc.h) */

extern SequenceWork seqWork;

/* --- settings ----------------------------------------------------------- */

static int* sTimerCorner;  /* speedrun_timer: 0 off, 1-4 a corner (TL TR BL BR) */
static int* sLoadRemoval;  /* timer_load_removal */
static int* sAutoStart;    /* timer_autostart: start on a new file, reset at the title */
static int* sCategory;     /* split_category */
static int* sLiveSplit;    /* livesplit */
static int* sLiveSplitPort; /* livesplit_port */
static int* sRngFixed;     /* rng_fixed: rand() set to rng_seed at each room and battle */
static int* sRngSeed;

#define CATEGORY_ANY 0
#define CATEGORY_STEPS 1
#define CATEGORY_CUSTOM 2
#define CATEGORY_COUNT 3

void portPracticeDeclare(void) {
    if (sTimerCorner != NULL) {
        return;
    }
    sTimerCorner = portSettingsDeclare("speedrun_timer", 0, 0, 4);
    sLoadRemoval = portSettingsDeclare("timer_load_removal", 1, 0, 1);
    sAutoStart = portSettingsDeclare("timer_autostart", 1, 0, 1);
    sCategory = portSettingsDeclare("split_category", 0, 0, CATEGORY_COUNT - 1);
    sLiveSplit = portSettingsDeclare("livesplit", 0, 0, 1);
    sLiveSplitPort = portSettingsDeclare("livesplit_port", 16834, 1, 65535);
    sRngFixed = portSettingsDeclare("rng_fixed", 0, 0, 1);
    sRngSeed = portSettingsDeclare("rng_seed", 1, 0, 0x7FFFFFFF);
    portSettingsDeclare("frame_advance", 0, 0, 1);
    portSettingsDeclare("memory_watch", 0, 0, 4);
    portSettingsDeclare("achievements", 1, 0, 1);
}

const char* portPracticeUserDir(void) {
#ifdef TTYD_BACKEND_AURORA
    return portSettingsUserPath();
#else
    const char* dir = getenv("TTYD_USER_DIR");
    return dir != NULL && dir[0] != '\0' ? dir : ".";
#endif
}

void portPracticeGameDir(const char* sub) {
    char dir[1024];
    snprintf(dir, sizeof(dir), "%s/%s", portPracticeUserDir(), sub);
    makeDir(dir);
    snprintf(dir, sizeof(dir), "%s/%s/%s", portPracticeUserDir(), sub, PORT_GAME_ID);
    makeDir(dir);
}

const PortNamedValue* portStoryName(int value) {
    int lo = 0, hi = portStoryNamesCount - 1;
    while (lo <= hi) { /* the table is sorted by value */
        const int mid = (lo + hi) / 2;
        if (portStoryNames[mid].value == value) {
            return &portStoryNames[mid];
        }
        if (portStoryNames[mid].value < value) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return NULL;
}

/* --- splits --------------------------------------------------------------- */

typedef struct Split {
    int story; /* split when GSW 0 reaches it */
    char name[48];
    double time; /* game time it was made at, <0 not yet */
    double real; /* and the real time */
} Split;

#define SPLIT_MAX 512
static Split sSplits[SPLIT_MAX];
static int sSplitCount, sNext;
static int sLoadedCategory = -1;
static int sLastStory = -1; /* "Every story step": the value split at last */

/* Any%: each chapter ends when the next one's title card comes */
static const struct {
    int story;
    const char* name;
} kAnyPercent[] = {
    {STORY_STG1_00_PETAL_MEADOWS, "Prologue"},
    {STORY_STG2_00_BOGGLY_WOODS, "Chapter 1"},
    {STORY_STG3_00_WELCOME_TO_GLITZVILLE, "Chapter 2"},
    {STORY_STG4_00_WELCOME_TO_STAGE_4, "Chapter 3"},
    {STORY_STG5_00_LOGBOOK, "Chapter 4"},
    {STORY_STG6_00_START, "Chapter 5"},
    {STORY_STG7_00_START, "Chapter 6"},
    {STORY_STG8_00_START, "Chapter 7"},
    {STORY_STG8_END_AFTER_THE_BATTLE, "Shadow Queen"},
};

static const char* const kCategoryNames[CATEGORY_COUNT] = {"Any%", "Every story step", "Custom (splits.txt)"};

int portSplitCategoryCount(void) {
    return CATEGORY_COUNT;
}

const char* portSplitCategoryName(int i) {
    return i >= 0 && i < CATEGORY_COUNT ? kCategoryNames[i] : "";
}

static void addSplit(int story, const char* name) {
    if (sSplitCount < SPLIT_MAX) {
        Split* s = &sSplits[sSplitCount++];
        s->story = story;
        snprintf(s->name, sizeof(s->name), "%s", name);
        s->time = -1.0;
    }
}

/* splits.txt: a line per split, "<story value or STORY_ name> [its name]";
 * '#' starts a comment */
static void readCustom(void) {
    char path[1024], line[256];
    FILE* f;
    snprintf(path, sizeof(path), "%s/splits.txt", portPracticeUserDir());
    f = portFopen(path, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* p = line;
        char word[96];
        int story = -1, i, n = 0;
        char* hash = strchr(p, '#');
        if (hash != NULL) {
            *hash = '\0';
        }
        while (*p == ' ' || *p == '\t') {
            p++;
        }
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n' && n < (int)sizeof(word) - 1) {
            word[n++] = *p++;
        }
        word[n] = '\0';
        if (n == 0) {
            continue;
        }
        if (word[0] >= '0' && word[0] <= '9') {
            story = atoi(word);
        } else {
            for (i = 0; i < portStoryNamesCount; i++) {
                if (strcmp(portStoryNames[i].name, word) == 0) {
                    story = portStoryNames[i].value;
                    break;
                }
            }
        }
        if (story < 0) {
            continue;
        }
        while (*p == ' ' || *p == '\t') {
            p++;
        }
        p[strcspn(p, "\r\n")] = '\0';
        if (*p == '\0') {
            const PortNamedValue* v = portStoryName(story);
            p = v != NULL && v->note[0] != '\0' ? (char*)v->note : word;
        }
        addSplit(story, p);
    }
    fclose(f);
}

void portSplitsReload(void) {
    size_t i;
    portPracticeDeclare();
    sSplitCount = 0;
    sNext = 0;
    sLoadedCategory = *sCategory;
    switch (*sCategory) {
    case CATEGORY_ANY:
        for (i = 0; i < sizeof(kAnyPercent) / sizeof(kAnyPercent[0]); i++) {
            addSplit(kAnyPercent[i].story, kAnyPercent[i].name);
        }
        break;
    case CATEGORY_CUSTOM:
        readCustom();
        break;
    default: /* every step: made as the story moves */
        break;
    }
    printf("[splits] category %d: %d splits\n", *sCategory, (int)sSplitCount);
}

int portSplitCount(void) {
    return sSplitCount;
}

const char* portSplitName(int i) {
    return i >= 0 && i < sSplitCount ? sSplits[i].name : "";
}

double portSplitTime(int i) {
    return i >= 0 && i < sSplitCount ? sSplits[i].time : -1.0;
}

double portSplitRealTime(int i) {
    return i >= 0 && i < sSplitCount && sSplits[i].time >= 0.0 ? sSplits[i].real : -1.0;
}

int portSplitCategory(void) {
    return sLoadedCategory;
}

int portSplitNext(void) {
    return sNext;
}

/* --- the timer ------------------------------------------------------------ */

static int sState;
static unsigned long long sFrames; /* game frames counted */
static double sRealStart, sRealEnd;
static int sLoading;
static double sLastSync;

int portTimerState(void) {
    return sState;
}

double portTimerGameSeconds(void) {
    return (double)sFrames / (double)portFieldRate();
}

double portTimerRealSeconds(void) {
    if (sState == PORT_TIMER_IDLE) {
        return 0.0;
    }
    return (sState == PORT_TIMER_DONE ? sRealEnd : portHostSeconds()) - sRealStart;
}

int portTimerLoading(void) {
    return sLoading;
}

void portTimerFormat(double seconds, char* out, int size) {
    const long long cs = seconds > 0.0 ? (long long)(seconds * 100.0) : 0;
    const int h = (int)(cs / 360000), m = (int)(cs / 6000 % 60), s = (int)(cs / 100 % 60), c = (int)(cs % 100);
    if (h > 0) {
        snprintf(out, (size_t)size, "%d:%02d:%02d.%02d", h, m, s, c);
    } else {
        snprintf(out, (size_t)size, "%d:%02d.%02d", m, s, c);
    }
}

/* LiveSplit's game time (its TimeSpan text: h:mm:ss.ff) */
static void syncGameTime(void) {
    char cmd[64];
    const long long cs = (long long)(portTimerGameSeconds() * 100.0);
    snprintf(cmd, sizeof(cmd), "setgametime %d:%02d:%02d.%02d", (int)(cs / 360000), (int)(cs / 6000 % 60),
             (int)(cs / 100 % 60), (int)(cs % 100));
    portLiveSplitSend(cmd);
    sLastSync = portHostSeconds();
}

void portTimerReset(void) {
    int i;
    if (sState == PORT_TIMER_RUNNING) {
        portSplitsSaveRun(0); /* an attempt not finished: counted, its golds kept */
    }
    if (sState != PORT_TIMER_IDLE) {
        portLiveSplitSend("reset");
    }
    sState = PORT_TIMER_IDLE;
    sFrames = 0;
    sNext = 0;
    for (i = 0; i < sSplitCount; i++) {
        sSplits[i].time = -1.0;
    }
    if (sLoadedCategory == CATEGORY_STEPS) {
        sSplitCount = 0;
    }
}

void portTimerStart(void) {
    portPracticeDeclare();
    if (sLoadedCategory != *sCategory || *sCategory == CATEGORY_CUSTOM) {
        portSplitsReload(); /* splits.txt read at each start: edits apply to the next run */
    }
    portTimerReset();
    sState = PORT_TIMER_RUNNING;
    sRealStart = portHostSeconds();
    sLastStory = gp != NULL ? swByteGet(GSW_STORY_PROGRESS) : -1;
    portLiveSplitSend("initgametime");
    portLiveSplitSend("starttimer");
    if (*sLoadRemoval) {
        syncGameTime();
    }
}

static void finish(void) {
    sState = PORT_TIMER_DONE;
    sRealEnd = portHostSeconds();
    portSplitsSaveRun(1); /* LiveSplit's splits file (splits_lss_pc.c) */
}

void portTimerSplit(void) {
    if (sState != PORT_TIMER_RUNNING) {
        return;
    }
    if (*sLoadRemoval) {
        syncGameTime();
    }
    portLiveSplitSend("split");
    if (sLoadedCategory == CATEGORY_STEPS) {
        return; /* split by hand: no row of its own */
    }
    if (sNext < sSplitCount) {
        sSplits[sNext].real = portTimerRealSeconds();
        sSplits[sNext++].time = portTimerGameSeconds();
    }
    if (sNext >= sSplitCount && sSplitCount > 0) {
        finish();
    }
}

/* the story moved: the splits it reached */
static void checkSplits(int story) {
    if (sLoadedCategory == CATEGORY_STEPS) {
        if (story != sLastStory && story > 0) {
            const PortNamedValue* v = portStoryName(story);
            char name[48];
            snprintf(name, sizeof(name), "%d %s", story, v != NULL ? v->note : "");
            if (sSplitCount == SPLIT_MAX) { /* the oldest out */
                memmove(sSplits, sSplits + 1, sizeof(Split) * (SPLIT_MAX - 1));
                sSplitCount--;
            }
            addSplit(story, name);
            sSplits[sSplitCount - 1].time = portTimerGameSeconds();
            sSplits[sSplitCount - 1].real = portTimerRealSeconds();
            sNext = sSplitCount;
            if (*sLoadRemoval) {
                syncGameTime();
            }
            portLiveSplitSend("split");
            if (story >= STORY_STG8_END_AFTER_THE_BATTLE) {
                finish();
            }
        }
        sLastStory = story;
        return;
    }
    while (sState == PORT_TIMER_RUNNING && sNext < sSplitCount && story >= sSplits[sNext].story) {
        sSplits[sNext].real = portTimerRealSeconds();
        sSplits[sNext++].time = portTimerGameSeconds();
        if (*sLoadRemoval) {
            syncGameTime();
        }
        portLiveSplitSend("split");
        if (sNext >= sSplitCount) {
            finish();
        }
    }
}

/* a load: a map change, or a battle's set-up (seq_battle states 1-4: the
 * curtain, the audience's textures, the stage, battle_init) */
static int loadingNow(SequenceType seq) {
    return seq == SEQ_MAP_CHANGE || (seq == SEQ_BATTLE && seqWork.state >= 1 && seqWork.state <= 4);
}

/* --- frame advance and the RNG -------------------------------------------- */

static int sHold, sSteps;

void portFrameAdvanceHold(int hold) {
    sHold = hold;
    sSteps = 0;
}

int portFrameAdvanceHeld(void) {
    return sHold;
}

void portFrameAdvanceStep(void) {
    if (!sHold) {
        sHold = 1;
    } else {
        sSteps++;
    }
}

int portFrameAdvanceWait(void) {
    if (!sHold || portStateSyncSharedBattle()) {
        return 0; /* a shared battle online: the other games can't hold (port/include/port/statesync.h) */
    }
    if (sSteps > 0) {
        sSteps--;
        return 0;
    }
    {
        /* $TTYD_HOLD_TEST=<n> (tests): a hold's redraws counted; the picture "held" taken at n / 2 and the hold let
           go at n. A scenario's own input runs in game frames, so it can't end a hold itself (uis18_frame_advance:
           what the kit draws over a held frame) */
        static int sRedraws;
        const char* test = getenv("TTYD_HOLD_TEST");
        const int n = test != NULL ? atoi(test) : 0;
        if (n > 0) {
            sRedraws++;
            if (sRedraws == n / 2) {
                portShotRequest("held");
            } else if (sRedraws >= n) {
                sRedraws = 0;
                sHold = 0;
                printf("[practice] hold test: let go after %d redraws\n", n);
                fflush(stdout);
                return 0;
            }
        }
    }
    return 1;
}

unsigned int portPracticeRand(void) {
    return portRandState();
}

void portPracticeSetRand(unsigned int state) {
    if (!portPracticeCanEdit()) {
        return; /* online, in a replay (port/include/port/practice_tools.h) */
    }
    portRandSetState(state);
}

static int sTainted;

void portPracticeTaint(void) {
    sTainted = 1;
}

int portPracticeTainted(void) {
    return sTainted;
}

static int sFileLoads;

int portPracticeFileLoads(void) {
    return sFileLoads;
}

void portPracticeFileLoaded(void) {
    sFileLoads++;
    sTainted = 0; /* its achievements, without the practice tools' changes */
    portGlitzMatchPendingDrop(); /* (a match booked with no guard coming: port/resume.h) */
    portStateSyncHostWorldGone("a file loaded"); /* (a co-op guest's: the host's world no longer in memory) */
    portAchievementsFileLoaded();
    portStickersFileLoaded(); /* its stickers (sticker_pc.c) */
    portStatsFileLoaded(); /* its lifetime stats (port/include/port/stats.h) */
    portAreaMapsFileLoaded(); /* the area maps' rooms seen (port/include/port/area_maps.h) */
    portPm64FoodFileLoaded(); /* the Paper Mario dishes it has cooked (pm64_food_pc.c) */
    portSpmPixlFileLoaded();  /* a save from before the Pixls were won from bosses keeps those it had (spm.h) */
    portMemberFileLoaded();   /* a 0.6.0 save keeps the looks it showed (members.h) */
    portSharedStorageFileLoaded(); /* the shared box as last saved, and the file's place in it (shared_storage.h) */
    portKoopsBackFileLoaded(); /* a file whose way to Hooktail Castle opened without Koops gets him (coop_mobj_hit.h) */
#ifdef TTYD_BACKEND_AURORA
    portJournalPinsFileLoaded(); /* its map pins, its own and no other save's (journal_quests.h) */
#endif
}

/* --- each frame ----------------------------------------------------------- */

void portPracticeFrame(void) {
    static SequenceType sPrevSeq = SEQ_UNDEFINED;
    static int sPrevBattleState;
    const SequenceType seq = seqGetSeq();
    const int story = gp != NULL ? swByteGet(GSW_STORY_PROGRESS) : 0;
    int loading;
    portPracticeDeclare();
    if (seq == SEQ_TITLE || seq == SEQ_LOGO) {
        portStateSyncHostWorldGone("the title");
    }
    portLiveSplitTick(*sLiveSplit, *sLiveSplitPort);
    if (sPrevSeq == SEQ_LOAD && seq != SEQ_LOAD && seq != SEQ_TITLE) {
        portPracticeFileLoaded(); /* the file select's new game or continue */
    }
    /* the RNG fixed: set again as each room and battle starts */
    if (*sRngFixed) {
        const int battleStart = seq == SEQ_BATTLE && seqWork.state == 5 && sPrevBattleState != 5;
        if ((sPrevSeq == SEQ_MAP_CHANGE && seq == SEQ_GAME) || battleStart) {
            portRandSetState((unsigned int)*sRngSeed);
            printf("[practice] rng fixed: seed %d (%s)\n", *sRngSeed, battleStart ? "battle" : "room");
        }
    }
    sPrevBattleState = seq == SEQ_BATTLE ? seqWork.state : -1;
    loading = loadingNow(seq);
    if (sState == PORT_TIMER_IDLE && sLoadedCategory != *sCategory) {
        portSplitsReload(); /* the page lists the category's splits before a run */
    }
    if (*sTimerCorner == 0 && !*sLiveSplit) {
        if (sState != PORT_TIMER_IDLE) {
            portTimerReset();
        }
    } else {
        if (*sAutoStart && sPrevSeq == SEQ_LOAD && seq != SEQ_LOAD && seq != SEQ_TITLE && story == 0) {
            portTimerStart(); /* a new file */
            printf("[timer] started: a new file\n");
        } else if (*sAutoStart && sState == PORT_TIMER_RUNNING && (seq == SEQ_TITLE || seq == SEQ_LOGO)) {
            portTimerReset();
        }
        if (sState == PORT_TIMER_RUNNING) {
            if (*sLoadRemoval && loading != sLoading) {
                syncGameTime();
                portLiveSplitSend(loading ? "pausegametime" : "unpausegametime");
                printf("[timer] load removal: %s\n", loading ? "paused for a load" : "running again");
            }
            if (!(loading && *sLoadRemoval)) {
                sFrames++;
            }
            checkSplits(story);
            if (*sLoadRemoval && portHostSeconds() - sLastSync >= 1.0) {
                syncGameTime();
            }
        }
    }
    sLoading = loading;
    sPrevSeq = seq;
    portAchievementsFrame();
    portAreaMapsFrame();
    portSoundGuideFrame(); /* Find your way by sound (port/include/port/sound_guide.h) */
    portExploreAidsFrame(); /* Exploring the world's helpers (port/include/port/explore_aids.h) */
}
