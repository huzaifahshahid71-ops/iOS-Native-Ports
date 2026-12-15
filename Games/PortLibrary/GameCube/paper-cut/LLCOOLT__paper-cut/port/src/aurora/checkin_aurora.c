/* The first hour's check-in (Settings > Accessibility > Check-in, checkin, on by default; Experimental): after about
 * an hour of play on a new install, one card asks "How's it going?" (port/include/port/ask_card.h): Too hard turns
 * on the easier difficulty and the wider action command windows, Too slow the faster text and battles, Just right
 * nothing. Only what is still at its default is changed, and a second card says what and offers Undo.
 *
 * Once ever, kept in <user>/checkin.txt (the minutes played, and asked once it was answered): not settings.txt, so a
 * minute's count is no settings change (the crash undo's list, a preset). An install that already had a settings.txt
 * when this came (a player from before) is marked asked at once: the question is for new players. Never while a mode
 * runs, online or in a replay; not in tests ($TTYD_FAST, $TTYD_MAP) unless $TTYD_CHECKIN=<frames> asks for it after
 * that many frames of play. "[checkin] ..." lines in the log. */
#include "port/ask_card.h"
#include "port/mode_leave.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/soft_crash.h" /* (portSettingsFieldValue) */
#include "port/statesync.h"
#include "port/file_write.h"
#include "port/ui_kit.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HOUR_SECONDS 3600

static int* sOn;
static int sLoaded, sAsked, sSeconds, sFrames, sAsking, sTestFrames = -1, sTestRule = -1;

typedef struct Tweak {
    const char* key;
    const char* label; /* English: the row's name, said on the second card */
    int to;
} Tweak;
static const Tweak kHard[] = {
    {"difficulty", "Difficulty", 1},              /* Easy */
    {"ac_attack_assist", "Action commands: attacks", 1}, /* Wider windows */
    {"ac_guard_assist", "Action commands: guards", 1},
};
static const Tweak kSlow[] = {
    {"text_speed", "Text speed", 1}, /* Fast (2x) */
    {"battle_speed", "Faster battles", 1},
    {"fast_field_text", "Faster text outside battle", 1},
};
#define TWEAKS 3

static struct {
    int* value;
    int was;
} sDone[TWEAKS];
static int sDoneN;

static void path(char* out, size_t size) {
    const char* dir = portPracticeUserDir();
    snprintf(out, size, "%s/checkin.txt", dir != NULL && dir[0] != '\0' ? dir : ".");
}

static void save(void) {
    char p[512];
    FILE* f;
    path(p, sizeof(p));
    f = portFileWriteOpen(p, "w"); /* (to .tmp, renamed over it once whole) */
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut: the first hour's check-in\nplayed=%d\nasked=%d\n",
            sSeconds, sAsked);
    portFileWriteClose(f, p); /* (a full disk keeps the old file) */
}

static void load(void) {
    char p[512], line[128];
    FILE* f;
    sLoaded = 1;
    path(p, sizeof(p));
    f = fopen(p, "r");
    if (f == NULL) {
        /* (no file: a new install, or a player from before this came, who isn't asked) */
        sAsked = portSettingsFileFound() ? 1 : 0;
        save();
        printf("[checkin] %s\n", sAsked ? "a settings file from before: not asked" : "counting the first hour");
        fflush(stdout);
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        sscanf(line, "played=%d", &sSeconds);
        sscanf(line, "asked=%d", &sAsked);
    }
    fclose(f);
}

static int* valueOf(const char* key) {
    int* v = portSettingsFind(key);
    return v != NULL ? v : portSettingsFieldValue(key);
}

static void undoAnswered(int answer) {
    int i;
    sAsking = 0;
    if (answer == 1) {
        for (i = 0; i < sDoneN; i++) {
            *sDone[i].value = sDone[i].was;
        }
        portSettingsApply();
        portSettingsSave();
        printf("[checkin] undone (%d settings)\n", sDoneN);
    } else {
        printf("[checkin] kept\n");
    }
    fflush(stdout);
}

static void answered(int answer) {
    static PortAskCard card;
    static char names[320];
    const Tweak* t = answer == 0 ? kHard : answer == 1 ? kSlow : NULL;
    int i;
    sAsking = 0;
    if (answer < 0) {
        return; /* (no quiet moment came: asked again later) */
    }
    sAsked = 1;
    save();
    printf("[checkin] answer %d\n", answer);
    fflush(stdout);
    if (t == NULL) {
        return; /* (Just right: nothing changes) */
    }
    sDoneN = 0;
    names[0] = '\0';
    for (i = 0; i < TWEAKS; i++) {
        int def;
        int* v = valueOf(t[i].key);
        if (v == NULL || !portSettingsDefault(t[i].key, &def) || *v != def || def == t[i].to) {
            continue; /* (the player's own choice, or nothing to turn on: left alone) */
        }
        sDone[sDoneN].value = v;
        sDone[sDoneN].was = *v;
        sDoneN++;
        *v = t[i].to;
        printf("[checkin] %s: %d -> %d\n", t[i].key, def, t[i].to);
        if (names[0] != '\0') {
            strncat(names, ", ", sizeof(names) - strlen(names) - 1);
        }
        strncat(names, portUiGameText(t[i].label), sizeof(names) - strlen(names) - 1);
    }
    fflush(stdout);
    memset(&card, 0, sizeof(card));
    card.id = "checkin_done";
    card.title = "How's it going?";
    card.waitFrames = 60 * 60;
    if (sDoneN == 0) {
        card.answers[0] = "OK";
        card.count = 1;
        card.back = 0;
        card.done = NULL;
        portAskCardOpen(&card, portUiGameText("Those are on already. Settings, Helpers and Accessibility have more."));
        return;
    }
    portSettingsApply();
    portSettingsSave();
    card.answers[0] = "Keep";
    card.answers[1] = "Undo";
    card.count = 2;
    card.back = 0;
    card.done = undoAnswered;
    if (portAskCardOpen(&card, portUiGameFormat("Changed: %s.", names))) {
        sAsking = 1;
    }
}

static void ask(void) {
    static PortAskCard card;
    memset(&card, 0, sizeof(card));
    card.id = "checkin";
    card.title = "How's it going?";
    card.answers[0] = "Too hard";
    card.answers[1] = "Too slow";
    card.answers[2] = "Just right";
    card.count = 3;
    card.back = 2;  /* (B: Just right, nothing changes) */
    card.first = 2;
    card.waitFrames = 10 * 60 * 60;
    card.done = answered;
    if (portAskCardOpen(&card, portUiGameText("You've played about an hour. How's it going?"))) {
        sAsking = 1;
        printf("[checkin] asking after %d s of play\n", sSeconds);
        fflush(stdout);
    }
}

void portCheckinFrame(void) {
    if (sOn == NULL) {
        const char* test = getenv("TTYD_CHECKIN");
        sOn = portSettingsDeclare("checkin", 1, 0, 1);
        sTestFrames = test != NULL ? atoi(test) : -1;
        /* (as the feature notices: tests that warp to a map, or run fast, see none unless they ask) */
        sTestRule = test == NULL && (getenv("TTYD_MAP") != NULL || getenv("TTYD_FAST") != NULL);
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME || portStateSyncOn() || portReplayActive() || sTestRule) {
        return;
    }
    if (!sLoaded) {
        load();
    }
    if (sAsked && sTestFrames < 0) {
        return;
    }
    if (++sFrames % (60 * 60) == 0 && sTestFrames < 0) {
        sSeconds += 60;
        save();
    }
    if (sAsking || !*sOn || portAskCardState() != 0 || portModeLeaveName() != NULL) {
        return;
    }
    if (sTestFrames >= 0 ? sFrames >= sTestFrames : sSeconds >= HOUR_SECONDS) {
        sTestFrames = sTestFrames >= 0 ? -2 : sTestFrames; /* (a test's: once) */
        ask();
    }
}
