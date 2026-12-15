/* Partner field trials (port/include/port/field_trials.h): the trials, their start by save states (as the time
 * trials', port/src/aurora/courses_aurora.c), the targets, the medals, the rewards, the coach under Rogueport and
 * the files. Draws nothing: the box over the game, the Start menu's rows and the settings page's section are
 * port/settings/features/field_trials.cpp's. */
#include "port/field_trials.h"
#include "side_jobs_int.h"
#include "port/ap_native.h"
#include "port/courses.h"
#include "port/discover.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/mode_lending.h"
#include "port/playmodes.h"
#include "port/postgame_extra.h"
#include "port/practice_more.h"
#include "port/practice_tools.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/save_words.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/world_people.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party/party_yoshi.h"
#include <dolphin/vi.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define TARGETS 16
#define SECONDS(s) ((unsigned)(s) * 60u)

typedef struct Target {
    const char* room;
    int flag; /* the game's GSWF: set once it is done; RIDE: ridden across on Yoshi (the trial's own, below) */
} Target;

/* a target of the trial's own: Mario rides Yoshi RIDE_SPAN units across the room in one go (no flag: kept in S) */
#define RIDE (-1)
#define RIDE_SPAN 300.0f
/* a Tattle Log entry: the game's own flag (heads_up_aurora.c portTattleLogHas) */
#define TATTLE(unit) (GSWF_TATTLE_BASE + (unit))

typedef struct Trial {
    const char* key;
    const char* name;
    const char* brief;
    int partner; /* PartyId */
    const char* start; /* the start room (its safe spawn, as the warp map's) */
    int story;   /* the story at least this far */
    const char* storyWhy;
    unsigned times[3]; /* frames: gold, silver, bronze (PROVISIONAL until timed in real play) */
    int badge;   /* the gold medal's reward */
    int count;
    Target target[TARGETS];
} Trial;

/* Only ever grows at its end (the file's reward flags go by the index; field_trials.txt by the key). Each trial's
 * targets are puzzles the room's own script sets up from these flags alone (no story step), so clearing them
 * makes the puzzle fresh. */
static const Trial kTrials[] = {
    {"koops_grotto", "Koops: Grotto switches",
     "In Pirate's Grotto, hit both blue switches across the water with Koops's shell.", PARTNER_KOOPS, "dou_11",
     STORY_STG6_00_START, "Opens after chapter 5.", {SECONDS(25), SECONDS(40), SECONDS(60)}, ITEM_POWER_RUSH_P, 2,
     {{"dou_11", GSWF_DOU11_ISLAND_SWITCH_A_PRESSED}, {"dou_11", GSWF_DOU11_ISLAND_SWITCH_B_PRESSED}}},
    {"flurrie_posters", "Flurrie: Station posters",
     "In Riverside Station, blow all fifteen posters off the walls with Flurrie's gust.", PARTNER_FLURRIE, "eki_03",
     STORY_STG7_00_START, "Opens after chapter 6.", {SECONDS(60), SECONDS(90), SECONDS(130)}, ITEM_CLOSE_CALL_P, 15,
     {{"eki_03", GSWF_EKI03_POSTER_1_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_2_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_3_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_4_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_5_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_6_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_7_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_8_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_9_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_10_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_11_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_12_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_13_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_14_BLOWN},
      {"eki_03", GSWF_EKI03_POSTER_15_BLOWN}}},
    {"bobbery_sewers", "Bobbery: Sewer blasts",
     "Under Rogueport, blast the two cracked walls in the coach's room and the pillar in the underground town.",
     PARTNER_BOBBERY, "tik_01", STORY_STG6_00_START, "Opens after chapter 5.",
     {SECONDS(30), SECONDS(45), SECONDS(70)}, ITEM_LAST_STAND_P, 3,
     {{"tik_01", GSWF_TIK01_WALL1_BOMBED}, {"tik_01", GSWF_TIK01_WALL2_BOMBED}, {"tik_00", GSWF_TIK00_PILLAR_BOMBED}}},
    {"vivian_palace", "Vivian: Shadow switch",
     "In the Palace of Shadow's riddle room, hide in Vivian's shadow to find the hidden switch, then press it.",
     PARTNER_VIVIAN, "las_18", STORY_STG8_00_START, "Opens in chapter 8.", {SECONDS(15), SECONDS(25), SECONDS(40)},
     ITEM_PRETTY_LUCKY_P, 2,
     {{"las_18", GSWF_LAS18_HIDDEN_SWITCH_REVEALED}, {"las_18", GSWF_LAS18_SWITCH_PRESSED}}},
    {"mowz_meadows", "Ms. Mowz: Meadow finds",
     "In Petal Meadows, find the five things hidden in the bushes and trees with Ms. Mowz, and pick each one up.",
     PARTNER_MSMOWZ, "hei_01", STORY_STG2_00_BOGGLY_WOODS, "Opens after chapter 1.",
     {SECONDS(60), SECONDS(90), SECONDS(130)}, ITEM_DAMAGE_DODGE_P, 5,
     {{"hei_01", GSWF_HEI01_BUSH_COIN_A_TAKEN},
      {"hei_01", GSWF_HEI01_BUSH_MYSTERY_TAKEN},
      {"hei_01", GSWF_HEI01_BUSH_COIN_B_TAKEN},
      {"hei_00", GSWF_HEI00_STAR_PIECE_TREE},
      {"hei_00", GSWF_HEI00_TREE_MUSHROOM_TAKEN}}},
    /* Goombella: the Tattle Log's own flags, each foe's entry cleared for the trial (Leave puts the log back) */
    {"goombella_meadows", "Goombella: Meadow Tattles",
     "In Petal Meadows, Tattle a Goomba, a Spiky Goomba, a Paragoomba, a Koopa Troopa and a Bald Cleft in battle.",
     PARTNER_GOOMBELLA, "hei_01", STORY_STG2_00_BOGGLY_WOODS, "Opens after chapter 1.",
     {SECONDS(150), SECONDS(210), SECONDS(300)}, ITEM_FIRST_ATTACK, 5,
     {{"hei_01", TATTLE(UNIT_GOOMBA)},
      {"hei_01", TATTLE(UNIT_SPIKY_GOOMBA)},
      {"hei_01", TATTLE(UNIT_PARAGOOMBA)},
      {"hei_02", TATTLE(UNIT_KOOPA_TROOPA)},
      {"hei_03", TATTLE(UNIT_BALD_CLEFT)}}},
    {"goombella_sewers", "Goombella: Sewer Tattles",
     "Under Rogueport, Tattle a Spinia by the Thousand-Year Door's stairs and a Spania deeper in the sewers.",
     PARTNER_GOOMBELLA, "tik_04", STORY_STG2_00_BOGGLY_WOODS, "Opens after chapter 1.",
     {SECONDS(90), SECONDS(130), SECONDS(190)}, ITEM_SUPER_APPEAL_P, 2,
     {{"tik_04", TATTLE(UNIT_SPINIA)}, {"tik_07", TATTLE(UNIT_SPANIA)}}},
    /* Yoshi: a route of rooms, each ridden across on him (his speed; Mario can't ride anyone else) */
    {"yoshi_meadows", "Yoshi: Meadow road",
     "Ride Yoshi down Petal Meadows' road: across each of the next four fields to the fortress.", PARTNER_YOSHI,
     "hei_02", STORY_STG4_00_WELCOME_TO_STAGE_4, "Opens after chapter 3.", {SECONDS(50), SECONDS(70), SECONDS(100)},
     ITEM_POWER_RUSH, 4, {{"hei_03", RIDE}, {"hei_04", RIDE}, {"hei_05", RIDE}, {"hei_06", RIDE}}},
    {"yoshi_moon", "Yoshi: Moon lap",
     "Ride Yoshi round the moon: across each of its other five craters and back to the start.", PARTNER_YOSHI,
     "moo_00", STORY_STG8_00_START, "Opens after chapter 7.", {SECONDS(60), SECONDS(85), SECONDS(120)},
     ITEM_FIRE_DRIVE, 6,
     {{"moo_01", RIDE}, {"moo_05", RIDE}, {"moo_02", RIDE}, {"moo_06", RIDE}, {"moo_07", RIDE}, {"moo_00", RIDE}}},
    {"bobbery_moon", "Bobbery: Moon rocks",
     "On the moon, blast all ten rocks round its craters with Bobbery.", PARTNER_BOBBERY, "moo_00",
     STORY_STG8_00_START, "Opens after chapter 7.", {SECONDS(100), SECONDS(140), SECONDS(200)}, ITEM_ICE_SMASH, 10,
     {{"moo_00", GSWF_MOO00_ROCK_A_BOMBED},
      {"moo_00", GSWF_MOO00_ROCK_B_BOMBED},
      {"moo_01", GSWF_MOO01_ROCK_A_BOMBED},
      {"moo_01", GSWF_MOO01_ROCK_B_BOMBED},
      {"moo_05", GSWF_MOO05_ROCK_BOMBED},
      {"moo_02", GSWF_MOO02_ROCK_A_BOMBED},
      {"moo_02", GSWF_MOO02_ROCK_B_BOMBED},
      {"moo_06", GSWF_MOO06_ROCK_A_BOMBED},
      {"moo_06", GSWF_MOO06_ROCK_B_BOMBED},
      {"moo_07", GSWF_MOO07_ROCK_BOMBED}}},
    {"flurrie_sewers", "Flurrie: Sewer clouds",
     "Under Rogueport, blow the cloud off the wall by the Thousand-Year Door's stairs and the one off the window "
     "past the door.",
     PARTNER_FLURRIE, "tik_04", STORY_STG3_00_WELCOME_TO_GLITZVILLE, "Opens after chapter 2.",
     {SECONDS(45), SECONDS(65), SECONDS(95)}, ITEM_CLOSE_CALL, 2,
     {{"tik_04", GSWF_TIK04_CLOUD_BLOWN}, {"tik_18", GSWF_TIK18_CLOUD_BLOWN}}},
    {"mowz_keelhaul", "Ms. Mowz: Jungle finds",
     "On Keelhaul Key, find the five things hidden in the jungle's bushes and trees with Ms. Mowz, and pick each "
     "one up.",
     PARTNER_MSMOWZ, "muj_02", STORY_STG6_00_START, "Opens after chapter 5.", {SECONDS(60), SECONDS(90), SECONDS(130)},
     ITEM_DAMAGE_DODGE, 5,
     {{"muj_02", GSWF_MUJ02_KEEL_MANGO_TAKEN},
      {"muj_02", GSWF_MUJ02_BUSH_COIN_TAKEN},
      {"muj_02", GSWF_MUJ02_STAR_PIECE_BUSH},
      {"muj_03", GSWF_MUJ03_BUSH_MINI_MR_MINI_TAKEN},
      {"muj_03", GSWF_MUJ03_BUSH_COIN_TAKEN}}},
};
#define TRIALS ((int)(sizeof(kTrials) / sizeof(kTrials[0])))

enum { FT_FLAGS_PER_TRIAL = 3 };
_Static_assert(TRIALS * FT_FLAGS_PER_TRIAL <= PORT_GSWF_FIELD_TRIALS_LAST - PORT_GSWF_FIELD_TRIALS_FIRST + 1,
               "field trials' GSWFs");

static const char* const kPartnerJoin[] = {
    NULL, "Needs Goombella in the party.", "Needs Koops in the party.", "Needs Bobbery in the party.",
    "Needs Yoshi in the party.",
    "Needs Flurrie in the party.", "Needs Vivian in the party.", "Needs Ms. Mowz in the party.",
};

static void say(const char* what);

/* --- the files --------------------------------------------------------------------------------------------- */

static unsigned sBest[TRIALS];
static int sRead;

static void filePath(char* out, size_t size) {
    snprintf(out, size, "%s/field_trials.txt", portSettingsUserPath());
}

static void records(void) {
    char p[1024], line[256];
    FILE* f;
    if (sRead) {
        return;
    }
    sRead = 1;
    memset(sBest, 0, sizeof(sBest));
    filePath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char key[64];
        unsigned frames;
        int i;
        if (line[0] == '#' || sscanf(line, "%63s %u", key, &frames) != 2) {
            continue;
        }
        for (i = 0; i < TRIALS; i++) {
            if (strcmp(key, kTrials[i].key) == 0) {
                sBest[i] = frames;
            }
        }
    }
    fclose(f);
}

static void writeRecords(void) {
    char p[1024];
    FILE* f;
    int i;
    filePath(p, sizeof(p));
    f = portFileWriteOpen(p, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut's partner field trials: trial, best frames\n");
    for (i = 0; i < TRIALS; i++) {
        if (sBest[i] != 0) {
            fprintf(f, "%s %u\n", kTrials[i].key, sBest[i]);
        }
    }
    portFileWriteClose(f, p);
}

/* --- the list ---------------------------------------------------------------------------------------------- */

int portFieldTrialsOn(void) {
    const int* v = portSettingsDeclare("field_trials", 0, 0, 1);
    return v != NULL && *v != 0 && portLabOn("field_trials") && !portConsoleAccurate() && gp != NULL &&
           pouchGetPtr() != NULL && !portStateSyncOn() && !portReplayActive();
}

int portFieldTrialCount(void) {
    return TRIALS;
}

const char* portFieldTrialKey(int i) {
    return i >= 0 && i < TRIALS ? kTrials[i].key : "";
}

const char* portFieldTrialName(int i) {
    return i >= 0 && i < TRIALS ? kTrials[i].name : "";
}

const char* portFieldTrialBrief(int i) {
    return i >= 0 && i < TRIALS ? kTrials[i].brief : "";
}

static int partnerHere(int partner) {
    const PouchData* p = pouchGetPtr();
    if (p == NULL || partner <= 0 || partner > 7) {
        return 0;
    }
    return (p->partyData[partner].flags & POUCH_PARTY_FLAG_JOINED) != 0 &&
           (p->partyData[partner].flags & POUCH_PARTY_FLAG_AWAY) == 0;
}

const char* portFieldTrialClosed(int i) {
    if (i < 0 || i >= TRIALS) {
        return "No such trial.";
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || pouchGetPtr() == NULL) {
        return "Load a file first.";
    }
    if (swByteGet(GSW_STORY_PROGRESS) < kTrials[i].story) {
        return kTrials[i].storyWhy;
    }
    if (!partnerHere(kTrials[i].partner)) {
        return kPartnerJoin[kTrials[i].partner];
    }
    return NULL;
}

unsigned portFieldTrialMedalFrames(int i, int medal) {
    if (i < 0 || i >= TRIALS || medal < PORT_TRIAL_MEDAL_BRONZE || medal > PORT_TRIAL_MEDAL_GOLD) {
        return 0;
    }
    return kTrials[i].times[PORT_TRIAL_MEDAL_GOLD - medal];
}

unsigned portFieldTrialBest(int i) {
    records();
    return i >= 0 && i < TRIALS ? sBest[i] : 0;
}

int portFieldTrialMedalFor(int i, unsigned frames) {
    int medal;
    if (frames == 0) {
        return PORT_TRIAL_MEDAL_NONE;
    }
    for (medal = PORT_TRIAL_MEDAL_GOLD; medal >= PORT_TRIAL_MEDAL_BRONZE; medal--) {
        if (frames <= portFieldTrialMedalFrames(i, medal)) {
            return medal;
        }
    }
    return PORT_TRIAL_MEDAL_NONE;
}

const char* portFieldTrialMedalName(int medal) {
    switch (medal) {
    case PORT_TRIAL_MEDAL_BRONZE: return "Bronze medal";
    case PORT_TRIAL_MEDAL_SILVER: return "Silver medal";
    case PORT_TRIAL_MEDAL_GOLD: return "Gold medal";
    default: return "No medal";
    }
}

static int claimFlag(int i, int medal) {
    return PORT_GSWF_FIELD_TRIALS_FIRST + i * FT_FLAGS_PER_TRIAL + medal - 1;
}

int portFieldTrialClaimed(int i) {
    int medal, bits = 0;
    if (i < 0 || i >= TRIALS || gp == NULL) {
        return 0;
    }
    for (medal = PORT_TRIAL_MEDAL_BRONZE; medal <= PORT_TRIAL_MEDAL_GOLD; medal++) {
        bits |= swGet(claimFlag(i, medal)) ? 1 << (medal - 1) : 0;
    }
    return bits;
}

/* --- the run ----------------------------------------------------------------------------------------------- */

static struct {
    int state;
    int trial;
    int keepBefore; /* a trial started over another: the before state is the first one's */
    int step;       /* within STARTING: 0 before state, 1 warp asked, 2 warping, 3 settle and the partner, 4 start */
    unsigned seen;  /* the retrace count at the hook's last call (a map change skips it) */
    int changed;
    int wait;
    unsigned frames;
    float sx, sz;   /* where Mario stood at READY */
    char room[8];
    int pending[TRIALS]; /* medals earned (bits), their rewards paid on Leave */
    unsigned resultSerial;
    unsigned rode;  /* the RIDE targets done (a bit per target) */
    int riding;     /* on Yoshi since (ex, ez) in eroom */
    float ex, ez;
    char eroom[8];
} S = {PORT_TRIAL_OFF, -1};

static char sWarpFrom[8];

/* the story flags a start cleared (each once, first value kept, across trials started over another): put back as
   they were if Leave can't put the before state back, so no poster or bombed wall stays undone in the file */
static struct {
    int flag;
    int was;
} sCleared[TRIALS * TARGETS];
static int sClearedCount;

static void clearTarget(int flag) {
    int i;
    for (i = 0; i < sClearedCount && sCleared[i].flag != flag; i++) {
    }
    if (i == sClearedCount && sClearedCount < (int)(sizeof(sCleared) / sizeof(sCleared[0]))) {
        sCleared[sClearedCount].flag = flag;
        sCleared[sClearedCount].was = swGet(flag) != 0;
        sClearedCount++;
    }
    swClear(flag);
}

static void restoreCleared(void) {
    int i;
    for (i = 0; i < sClearedCount; i++) {
        if (sCleared[i].was) {
            swSet(sCleared[i].flag);
        } else {
            swClear(sCleared[i].flag);
        }
    }
    sClearedCount = 0;
}

static void say(const char* what) {
    printf("[trials] %s: %s\n", S.trial >= 0 ? kTrials[S.trial].key : "-", what);
    fflush(stdout);
}

int portFieldTrialLending(void) {
    return S.state != PORT_TRIAL_OFF ? PORT_LEND_MAP : 0;
}

static const char* refusal(void) {
    if (!portSaveStateSupported()) {
        return "Not here: field trials need save states (not online or in a replay).";
    }
    if (portStateSyncOn() || portReplayActive()) {
        return "Not during online play or a replay.";
    }
    if (portHardcoreActive()) {
        return "Not on a hardcore file.";
    }
    if (portApNativeOn()) {
        return "Not in an Archipelago game: items sent and received can't go back.";
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        return "Start a field trial in the field, with a file loaded.";
    }
    if (portCourseActive() >= 0 || portPracticeModeRefusal() != NULL || portChapterActive() || portGhostRacing()) {
        return "Not while a mode or a race runs.";
    }
    return NULL;
}

int portFieldTrialStart(int i, const char** why) {
    *why = NULL;
    if (i < 0 || i >= TRIALS) {
        *why = "No such trial.";
        return 0;
    }
    if (S.state != PORT_TRIAL_OFF && S.state != PORT_TRIAL_READY && S.state != PORT_TRIAL_RUNNING &&
        S.state != PORT_TRIAL_FINISHED) {
        *why = "Wait a moment: the trial is still setting up.";
        return 0;
    }
    if (S.state == PORT_TRIAL_OFF && (*why = refusal()) != NULL) {
        return 0;
    }
    if ((*why = portFieldTrialClosed(i)) != NULL) {
        return 0;
    }
    records();
    S.keepBefore = S.state != PORT_TRIAL_OFF;
    if (!S.keepBefore) {
        memset(S.pending, 0, sizeof(S.pending));
        sClearedCount = 0;
    }
    S.trial = i;
    S.state = PORT_TRIAL_STARTING;
    S.step = S.keepBefore ? 1 : 0;
    S.wait = 0;
    say(S.keepBefore ? "start (over another)" : "start");
    portDiscoverUsed("field_trials");
    return 1;
}

int portFieldTrialRestart(const char** why) {
    *why = NULL;
    if (S.state != PORT_TRIAL_READY && S.state != PORT_TRIAL_RUNNING && S.state != PORT_TRIAL_FINISHED) {
        *why = "No field trial to start again.";
        return 0;
    }
    if (!portSaveStateHas(PORT_SAVE_STATE_COURSE_START)) {
        *why = "The trial's start wasn't kept.";
        return 0;
    }
    S.state = PORT_TRIAL_RESTARTING;
    S.wait = 0;
    say("try again");
    return 1;
}

int portFieldTrialLeave(const char** why) {
    *why = NULL;
    if (S.state == PORT_TRIAL_OFF) {
        *why = "No field trial runs.";
        return 0;
    }
    S.state = PORT_TRIAL_LEAVING;
    S.wait = 0;
    say("leave");
    return 1;
}

int portFieldTrialState(void) {
    return S.state;
}

int portFieldTrialActive(void) {
    return S.state != PORT_TRIAL_OFF ? S.trial : -1;
}

unsigned portFieldTrialFrames(void) {
    return S.state == PORT_TRIAL_RUNNING || S.state == PORT_TRIAL_FINISHED ? S.frames : 0;
}

static int targetDone(int k) {
    const Target* t = &kTrials[S.trial].target[k];
    return t->flag == RIDE ? (S.rode >> k) & 1u : swGet(t->flag) != 0;
}

void portFieldTrialTargets(int* done, int* count, int* leftHere) {
    int k;
    *done = *count = *leftHere = 0;
    if (S.state == PORT_TRIAL_OFF || S.trial < 0 || gp == NULL) {
        return;
    }
    *count = kTrials[S.trial].count;
    for (k = 0; k < kTrials[S.trial].count; k++) {
        const Target* t = &kTrials[S.trial].target[k];
        if (targetDone(k)) {
            (*done)++;
        } else if (strncmp(gp->currentMapName, t->room, 6) == 0) {
            (*leftHere)++;
        }
    }
}

int portFieldTrialPending(void) {
    return S.trial >= 0 && S.trial < TRIALS ? S.pending[S.trial] : 0;
}

/* Mario free in the field: no menu, scene or message up */
static int freeInField(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() && marioStGetSystemLevel() == 0;
}

static void ready(void) {
    const MarioWork* mw = marioGetPtr();
    S.state = PORT_TRIAL_READY;
    S.frames = 0;
    snprintf(S.room, sizeof(S.room), "%.6s", gp->currentMapName);
    S.sx = mw->position.x;
    S.sz = mw->position.z;
    S.rode = 0;
    S.riding = 0;
    say("ready");
}

static int allDone(void) {
    int k;
    for (k = 0; k < kTrials[S.trial].count; k++) {
        if (!targetDone(k)) {
            return 0;
        }
    }
    return 1;
}

/* an item's own name in the game's encoding, its tags dropped */
static void itemNameGame(int item, char* out, size_t size) {
    const char* s = msgSearch(itemDataTable[item].name);
    size_t n = 0;
    while (s != NULL && *s != '\0' && n + 1 < size) {
        if (*s == '<' && strchr(s, '>') != NULL) {
            s = strchr(s, '>') + 1;
            continue;
        }
        out[n++] = *s == '\n' ? ' ' : *s;
        s++;
    }
    out[n] = '\0';
}

/* the same as UTF-8 */
static void itemName(int item, char* out, size_t size) {
    char raw[160];
    itemNameGame(item, raw, sizeof(raw));
    portTextFromGame(raw, out, size);
}

static const int kCoins[] = {0, 10, 20, 0};

static int resultAct(unsigned action) {
    const char* why = NULL;
    if (action == PORT_RESULTS_RETRY) {
        portFieldTrialRestart(&why);
        return 1;
    }
    if (action == PORT_RESULTS_NEXT) {
        int i;
        for (i = 1; i < TRIALS; i++) {
            const int next = (S.trial + i) % TRIALS;
            if (portFieldTrialClosed(next) == NULL) {
                portFieldTrialStart(next, &why);
                break;
            }
        }
        return 1;
    }
    portFieldTrialLeave(&why);
    return action == PORT_RESULTS_MODES ? 0 : 1;
}

static unsigned long long msOf(unsigned frames) {
    return (unsigned long long)frames * 1000ull / 60ull;
}

static void showResult(int medal, unsigned before) {
    const Trial* t = &kTrials[S.trial];
    char key[64], text[160];
    const int claimed = portFieldTrialClaimed(S.trial);
    int m;
    snprintf(key, sizeof(key), "trial.%s", t->key);
    portResultsBegin(key, t->name, PORT_RESULTS_WON, 0);
    portResultsSubtitle(portFieldTrialMedalName(medal));
    portResultsTime(msOf(S.frames), before != 0 ? msOf(before) : PORT_RESULTS_AUTO);
    for (m = PORT_TRIAL_MEDAL_GOLD; m >= PORT_TRIAL_MEDAL_BRONZE; m--) {
        const unsigned cs = portFieldTrialMedalFrames(S.trial, m) * 100u / 60u;
        snprintf(text, sizeof(text), "%u:%02u.%02u", cs / 6000u, cs / 100u % 60u, cs % 100u);
        portResultsStat(portFieldTrialMedalName(m), text);
    }
    for (m = PORT_TRIAL_MEDAL_BRONZE; m <= medal; m++) {
        if (claimed & (1 << (m - 1))) {
            continue; /* (this file has had it) */
        }
        /* (the game's encoding: the badge's own name as the game has it) */
        if (m == PORT_TRIAL_MEDAL_GOLD) {
            char name[96];
            itemNameGame(t->badge, name, sizeof(name));
            portResultsRewardMade(itemDataTable[t->badge].icon_id, portUiGameFormat("%s (paid as you leave)", name));
        } else {
            portResultsRewardMade(itemDataTable[ITEM_COIN].icon_id,
                                  portUiGameFormat("%d coins (paid as you leave)", kCoins[m]));
        }
    }
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_NEXT | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, resultAct);
    portResultsRetryLabel("Try again");
    portResultsNextLabel("Next trial");
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

static void finish(void) {
    const int i = S.trial;
    const unsigned before = sBest[i];
    const int medal = portFieldTrialMedalFor(i, S.frames);
    int m;
    if (sBest[i] == 0 || S.frames < sBest[i]) {
        sBest[i] = S.frames;
        writeRecords();
    }
    for (m = PORT_TRIAL_MEDAL_BRONZE; m <= medal; m++) {
        S.pending[i] |= 1 << (m - 1);
    }
    S.state = PORT_TRIAL_FINISHED;
    S.resultSerial++;
    showResult(medal, before);
    printf("[trials] %s: finished in %u frames (%.2f s), %s%s\n", kTrials[i].key, S.frames, S.frames / 60.0,
           portFieldTrialMedalName(medal), before == 0 || S.frames < before ? ", a new best" : "");
    fflush(stdout);
}

/* after Leave put the file back: each medal earned and not yet had on this file, paid once */
static void payRewards(void) {
    int i, m;
    for (i = 0; i < TRIALS; i++) {
        for (m = PORT_TRIAL_MEDAL_BRONZE; m <= PORT_TRIAL_MEDAL_GOLD; m++) {
            char line[256], name[96];
            if (!(S.pending[i] & (1 << (m - 1))) || swGet(claimFlag(i, m))) {
                continue;
            }
            if (m == PORT_TRIAL_MEDAL_GOLD) {
                itemName(kTrials[i].badge, name, sizeof(name));
                if (!pouchGetItem((ItemType)kTrials[i].badge)) {
                    snprintf(line, sizeof(line), sjTr("No room for %s: win gold again once you can carry it."), name);
                    sjNotice(line);
                    printf("[trials] %s: gold's badge not carried (no room)\n", kTrials[i].key);
                    continue;
                }
                snprintf(line, sizeof(line), sjTr("Field trial gold: %s!"), name);
            } else {
                pouchAddCoin(kCoins[m]);
                snprintf(line, sizeof(line), sjTr("Field trial medal: %d coins!"), kCoins[m]);
            }
            swSet(claimFlag(i, m));
            sjNotice(line);
            printf("[trials] %s: %s medal paid\n", kTrials[i].key, portFieldTrialMedalName(m));
        }
    }
    fflush(stdout);
    memset(S.pending, 0, sizeof(S.pending));
}

/* $TTYD_FIELD_TRIAL_TEST (only with the setting on, as the coach and the Start menu's rows) */
static void testFrame(void) {
    static int sAsked;
    const char* t = getenv("TTYD_FIELD_TRIAL_TEST");
    if (t != NULL && !sAsked && freeInField() && portFieldTrialsOn()) {
        int i;
        for (i = 0; i < TRIALS; i++) {
            if (strcmp(kTrials[i].key, t) == 0) {
                const char* why = NULL;
                static const char* sSaid;
                sAsked = portFieldTrialStart(i, &why);
                if (!sAsked && why != NULL && why != sSaid) {
                    printf("[trials] test not started: %s\n", why);
                    fflush(stdout);
                    sSaid = why;
                }
            }
        }
    }
}

/* a RIDE target: on Yoshi RIDE_SPAN units in one go within its room (a room change or getting off starts over) */
static void rideFrame(void) {
    const MarioWork* mw = marioGetPtr();
    float dx, dz;
    int k;
    if (yoshiGetStatus() != 1) {
        S.riding = 0;
        return;
    }
    if (!S.riding || strncmp(S.eroom, gp->currentMapName, 6) != 0) {
        S.riding = 1;
        snprintf(S.eroom, sizeof(S.eroom), "%.6s", gp->currentMapName);
        S.ex = mw->position.x;
        S.ez = mw->position.z;
        return;
    }
    dx = mw->position.x - S.ex;
    dz = mw->position.z - S.ez;
    if (dx * dx + dz * dz < RIDE_SPAN * RIDE_SPAN) {
        return;
    }
    for (k = 0; k < kTrials[S.trial].count; k++) {
        const Target* t = &kTrials[S.trial].target[k];
        if (t->flag == RIDE && !((S.rode >> k) & 1u) && strncmp(gp->currentMapName, t->room, 6) == 0) {
            S.rode |= 1u << k;
            printf("[trials] %s: rode across %s\n", kTrials[S.trial].key, t->room);
            fflush(stdout);
        }
    }
}

static void trialFrame(void) {
    const unsigned now = VIGetRetraceCount();
    const int gap = now - S.seen > 3;
    S.seen = now;
    testFrame();
    switch (S.state) {
    case PORT_TRIAL_STARTING:
        if (S.step == 0) {
            if (S.wait == 0) {
                if (!freeInField()) {
                    break; /* (the talk or the Start menu closed first: the state kept is the field's) */
                }
                portSaveStateRequest(PORT_SAVE_STATE_COURSE_BEFORE, 0);
                S.wait = 1;
            } else if (!portSaveStatePending()) {
                if (!portSaveStateLastDone()) {
                    say("the game as it was couldn't be kept: not started");
                    S.state = PORT_TRIAL_OFF;
                    return;
                }
                S.step = 1;
                S.wait = 0;
            }
        } else if (S.step == 1) {
            if (freeInField()) {
                const char* ways[1];
                const char* map = kTrials[S.trial].start;
                int k;
                /* the targets made fresh: the room's script sets each puzzle up from its flag as it loads (the
                   before state puts the file's own back on Leave) */
                for (k = 0; k < kTrials[S.trial].count; k++) {
                    if (kTrials[S.trial].target[k].flag != RIDE) {
                        clearTarget(kTrials[S.trial].target[k].flag);
                    }
                }
                snprintf(sWarpFrom, sizeof(sWarpFrom), "%.6s", gp->currentMapName);
                printf("[trials] %s: warp to %s, %d targets\n", kTrials[S.trial].key, map, kTrials[S.trial].count);
                fflush(stdout);
                marioStSystemLevel(0);
                seqSetSeq(SEQ_MAP_CHANGE, map, portRoomWarpEntrances(map, ways, 1) > 0 ? ways[0] : NULL);
                S.step = 2;
                S.changed = 0;
                S.wait = 0;
            }
        } else if (S.step == 2) {
            S.changed |= gap || (gp != NULL && strncmp(gp->currentMapName, sWarpFrom, 6) != 0);
            if (S.changed && seqGetSeq() == SEQ_GAME && gp != NULL &&
                strncmp(gp->currentMapName, kTrials[S.trial].start, 6) == 0) {
                S.step = 3;
                S.wait = 0;
            }
        } else if (S.step == 3) {
            /* past the entrance's walk in, Mario free: the trial's partner out */
            if (!seqCheckSeq() && marioStGetSystemLevel() == 0 && ++S.wait >= 30) {
                /* (the member out, marioGetParty: marioGetPartyId is its slot, never the member) */
                if (S.wait == 30 && marioGetParty() != kTrials[S.trial].partner) {
                    marioPartyKill(); /* (as the modes put a partner out: glitz_career_aurora.c) */
                    marioPartyEntry((PartyId)kTrials[S.trial].partner);
                    say("the trial's partner out");
                }
                if (S.wait >= 45) {
                    portSaveStateRequest(PORT_SAVE_STATE_COURSE_START, 0);
                    S.step = 4;
                    S.wait = 0;
                }
            }
        } else if (S.step == 4 && !portSaveStatePending()) {
            if (!portSaveStateLastDone()) {
                say("the trial's start couldn't be kept: Try again won't work");
            }
            ready();
        }
        break;
    case PORT_TRIAL_RESTARTING:
        if (S.wait == 0) {
            if (freeInField()) {
                portSaveStateRequest(PORT_SAVE_STATE_COURSE_START, 1);
                S.wait = 1;
            }
        } else if (!portSaveStatePending()) {
            ready();
        }
        break;
    case PORT_TRIAL_LEAVING:
        if (S.wait == 0) {
            if (freeInField()) {
                if (portSaveStateHas(PORT_SAVE_STATE_COURSE_BEFORE)) {
                    portSaveStateRequest(PORT_SAVE_STATE_COURSE_BEFORE, 1);
                    S.wait = 1;
                } else {
                    S.wait = 2;
                }
            }
        } else if (!portSaveStatePending()) {
            const int back = S.wait == 1 && portSaveStateLastDone();
            say(back ? "left: the game as it was" : "left (the game as it was couldn't be put back)");
            S.state = PORT_TRIAL_OFF;
            if (back) {
                sClearedCount = 0; /* (the before state has them as they were) */
                payRewards(); /* (only into the file as it was: never into the trial's state) */
            } else {
                restoreCleared(); /* (the targets' flags as the file had them: a save now keeps the story whole) */
                memset(S.pending, 0, sizeof(S.pending));
            }
            S.trial = -1;
        }
        break;
    case PORT_TRIAL_READY: {
        const MarioWork* mw = marioGetPtr();
        const float dx = mw->position.x - S.sx, dz = mw->position.z - S.sz;
        if (dx * dx + dz * dz > 4.0f || strncmp(gp->currentMapName, S.room, 6) != 0) {
            S.state = PORT_TRIAL_RUNNING;
            S.frames = 0;
            say("go");
        }
        break;
    }
    case PORT_TRIAL_RUNNING:
        if (gp == NULL) {
            break;
        }
        S.frames++; /* (battles too: a Tattle trial's are its point) */
        if (seqGetSeq() != SEQ_GAME || gp->inBattle) {
            S.riding = 0;
            break;
        }
        if (kTrials[S.trial].partner == PARTNER_YOSHI) {
            rideFrame();
        }
        if (allDone()) {
            finish();
        }
        break;
    default:
        break;
    }
}

/* --- the coach ----------------------------------------------------------------------------------------------- */

#define COACH "pc_trial_coach"
#define TOAD "\x83\x4C\x83\x6D\x83\x73\x83\x49" /* キノピオ */

static int sTalkTrial = -1;            /* the trial the talk is on */
static int sTalkRow[TRIALS + 2];       /* the first step's rows: a trial's index, or -1 medals, -2 never mind */
static int sTalkRows;

static int coachWanted(int id) {
    (void)id;
    return portFieldTrialsOn() && swByteGet(GSW_STORY_PROGRESS) >= STORY_STG2_00_BOGGLY_WOODS;
}

static void add(char* line, int size, const char* text) {
    const size_t at = strlen(line);
    if (at > 0 && at + 1 < (size_t)size) {
        strncat(line, " ", (size_t)size - at - 1);
    }
    strncat(line, text, (size_t)size - strlen(line) - 1);
}

static void medalsLine(char* line, int size) {
    int i, any = 0;
    char one[200];
    for (i = 0; i < TRIALS; i++) {
        const unsigned b = portFieldTrialBest(i);
        if (b == 0) {
            continue;
        }
        snprintf(one, sizeof(one), sjTr("%s: %s, %u.%02u s."), sjTr(kTrials[i].name),
                 sjTr(portFieldTrialMedalName(portFieldTrialMedalFor(i, b))), b / 60u, b % 60u * 100u / 60u);
        add(line, size, one);
        any = 1;
    }
    if (!any) {
        add(line, size, sjTr("No trial run yet. Gold times are tight, but every medal pays!"));
    }
}

static int coachStep(int id, int step, int answer, char* line, int lineSize, char* rows, int rowsSize, int* made) {
    int i;
    (void)id;
    if (step == 0) {
        sTalkRows = 0;
        sTalkTrial = -1;
        rows[0] = '\0';
        for (i = 0; i < TRIALS && sTalkRows < TRIALS; i++) {
            if (portFieldTrialClosed(i) == NULL) {
                if (rows[0] != '\0') {
                    strncat(rows, "|", (size_t)rowsSize - strlen(rows) - 1);
                }
                strncat(rows, kTrials[i].name, (size_t)rowsSize - strlen(rows) - 1);
                sTalkRow[sTalkRows++] = i;
            }
        }
        if (sTalkRows == 0) {
            snprintf(line, (size_t)lineSize, "%s",
                     "I'm the field trials coach! I time partners' field skills on courses all over the world. None "
                     "is open for you yet: the first opens after chapter 1.");
            return 0;
        }
        snprintf(line, (size_t)lineSize, "%s",
                 "I'm the field trials coach! Each trial times one partner's field skill. Bronze, silver and gold "
                 "each pay once on your file. Which one?");
        strncat(rows, "|My medals|Never mind", (size_t)rowsSize - strlen(rows) - 1);
        sTalkRow[sTalkRows] = -1;
        sTalkRow[sTalkRows + 1] = -2;
        return 1;
    }
    if (step == 1) {
        const int pick = answer >= 0 && answer < sTalkRows + 2 ? sTalkRow[answer] : -2;
        if (pick == -1) {
            *made = 1;
            line[0] = '\0';
            medalsLine(line, lineSize);
            return 0;
        }
        if (pick < 0) {
            snprintf(line, (size_t)lineSize, "%s", "Come back anytime. Keep those skills sharp!");
            return 0;
        }
        sTalkTrial = pick;
        snprintf(line, (size_t)lineSize, "%s", kTrials[pick].brief);
        snprintf(rows, (size_t)rowsSize, "%s", "Start the trial|Not now");
        return 1;
    }
    if (answer == 0 && sTalkTrial >= 0) {
        const char* why = NULL;
        if (portFieldTrialStart(sTalkTrial, &why)) {
            snprintf(line, (size_t)lineSize, "%s", "Off you go! The clock starts on your first step.");
        } else {
            snprintf(line, (size_t)lineSize, "%s", why != NULL ? why : "Not now.");
        }
        return 0;
    }
    snprintf(line, (size_t)lineSize, "%s", "Come back anytime. Keep those skills sharp!");
    return 0;
}

static void frameHook(void) {
    static unsigned sTick;
    const int seq = seqGetSeq();
    if (seq == SEQ_GAME_OVER || seq == SEQ_TITLE || seq == SEQ_LOAD) {
        S.state = PORT_TRIAL_OFF;
        S.trial = -1;
        memset(S.pending, 0, sizeof(S.pending));
        sClearedCount = 0; /* (the file is loaded again: its own flags) */
    }
    if (gp == NULL || seq != SEQ_GAME) {
        return;
    }
    trialFrame();
    if ((++sTick % 300) == 0 && portFieldTrialsOn()) {
        int i;
        for (i = 0; i < TRIALS; i++) {
            if (portFieldTrialClosed(i) == NULL) {
                portDiscoverReady("field_trials");
                break;
            }
        }
    }
}

void portFieldTrialsInit(void) {
    /* the first room under Rogueport: anchored where tik_01's own script stands the Goomba bullies on the floor
       ((-65, 0, 65), (-55, 0, 85): tik_01.c), the people's search then finding a free spot by a wall with floor
       under it (world_people_aurora.c spotOk: its floor and walls read from the room's collision) */
    /* (a spot of its own on the floor by the trench's west wall, facing east to the pipe from Rogueport: the search ran
       from Mario's height and stood him on the ledge at y 75 out of view, and (-60, 75) was by the Kururin block,
       place_tik_01) */
    static const PortPerson kCoach = {COACH, "tik_01", "c_kinopio", "KNP_S_1", TOAD, -170.0f, -25.0f,
                                      coachWanted, coachStep, 0, 1, 0.0f, 90};
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portPeopleAdd(&kCoach);
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
