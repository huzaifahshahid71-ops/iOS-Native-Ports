/* Puzzle help (port/include/port/puzzle_help.h): the partner's side. Each of the story's room puzzles it knows has two
 * hints, written for it: the first a nudge, the second the answer (or the room showing it: the lit way again). After
 * 3 tries gone wrong the partner offers the first, after 5 the second, after 7 to solve it; every offer is a question
 * in the game's own window, answered Yes or Not now, asked once, at a quiet moment (the field, Mario free for a
 * second and a half). The Partner hint key asks at once: the best hint the tries have reached (the first at least),
 * or the offer to solve it. Saying yes to "solve it" runs the room's own ending (its scene, its reward, the story on).
 * Each puzzle's words are Paper Cut's own messages ("pc_ph_..."), set in the menu's language (portPgAddTexts). */
#include "port/puzzle_help.h"
#include "port/discover.h"
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "driver/msgdrv.h"
#include "port/tr.h"

#include <stdio.h>
#include <string.h>

/* tries before each offer: the first hint, the second, solving it */
static const int kOfferAt[3] = {3, 5, 7};
/* a while in the room with the puzzle open counts as a try (frames, Mario free) */
#define FRAMES_PER_TRY (60 * 90)
/* Mario free this long before an offer (frames) */
#define QUIET_FRAMES 90

typedef struct PuzzleWords {
    const char* hint1; /* tags */
    const char* hint2;
    const char* hint2English; /* the second hint's English when it has numbers (%d) the room fills in; NULL none */
} PuzzleWords;

static const PuzzleWords kWords[PORT_PUZZLE_COUNT] = {
    {"pc_ph_eki06_1", "pc_ph_eki06_2", NULL},
    {"pc_ph_mri09_1", "pc_ph_mri09_2", "Hits each switch still needs, from the left: %d, %d, %d and %d.<k>"},
    {"pc_ph_muj05_1", "pc_ph_muj05_2", NULL},
    {"pc_ph_aji02_1", "pc_ph_aji02_2", NULL},
    {"pc_ph_aji05_1", "pc_ph_aji05_2", NULL},
    {"pc_ph_aji12_1", "pc_ph_aji12_2", NULL},
    {"pc_ph_las08_1", "pc_ph_las08_2", NULL},
    {"pc_ph_las13_1", "pc_ph_las13_2", NULL},
    {"pc_ph_las17_1", "pc_ph_las17_2", "Beat the weakest first: the %s, then the %s, then the %s, and the %s last.<k>"},
    {"pc_ph_las20_1", "pc_ph_las20_2", NULL},
};

/* The words (kind 1: speech, laid out in the game's pages; 2: the Yes / Not now choice) */
static const PortPgText kTexts[] = {
    {"pc_ph_offer1", "Stuck on this one? I think I can help. Want a hint?<o>", 1},
    {"pc_ph_offer2", "Still stuck? I've got a better idea now. Want a bigger hint?<o>", 1},
    {"pc_ph_offer3", "This one's a real head-scratcher. Want me to just solve it?<o>", 1},
    {"pc_ph_yesno", "Yes|Not now", 2},
    {"pc_ph_later", "OK! If you change your mind, just ask me.<k>", 1},
    {"pc_ph_solve", "Leave it to me!<k>", 1},
    {"pc_ph_floor", "There! The floor's safe now. The chest is all yours.<k>", 1},
    {"pc_ph_eki06_1",
     "Those three switches count every hit. Each one wants just the right number, and one hit too many starts it "
     "over.<k>",
     1},
    {"pc_ph_eki06_2",
     "The switch on the right wants one hit, the middle one ten and the left one three. Too many on one starts that "
     "one over.<k>",
     1},
    {"pc_ph_mri09_1", "Each red switch turns one of the panels on the wall. Turn them until they match the pattern.<k>",
     1},
    {"pc_ph_mri09_2", "Hits each switch still needs, from the left: %d, %d, %d and %d.<k>", 1},
    {"pc_ph_muj05_1",
     "The skull rock wants its eyes woken in the right order: the red one a few times, then the blue one. A wrong "
     "order starts a fight!<k>",
     1},
    {"pc_ph_muj05_2",
     "Spin Jump on the rock with the red eye three times. Then hit the rock with the blue eye four times with your "
     "hammer.<k>",
     1},
    {"pc_ph_aji02_1",
     "When we came in, a path of floor panels lit up. Those are the safe ones: step only where the light was.<k>", 1},
    {"pc_ph_aji02_2", "Watch the floor. I'll light up the safe way for you again!<k>", 1},
    {"pc_ph_aji05_1",
     "This floor only lights up under your feet. Some panels shock you and some don't. Go one step at a time and "
     "remember the safe ones.<k>",
     1},
    {"pc_ph_aji05_2", "Watch the floor. I'll light up every safe panel for a moment!<k>", 1},
    {"pc_ph_aji12_1", "Stand on the first panel of the path. A little light starts walking the safe way: follow it!<k>",
     1},
    {"pc_ph_aji12_2",
     "Stay right on the moving light, one step at a time. If you lose it, go back to the first panel and start "
     "again.<k>",
     1},
    {"pc_ph_las08_1", "This hall keeps going round and round. Did you see that one torch is lit? A different one each "
                      "time.<k>",
     1},
    {"pc_ph_las08_2",
     "The lit torch marks the right door. Take the door by it, seven times in a row. A wrong door sends you back to "
     "the start.<k>",
     1},
    {"pc_ph_las13_1",
     "With these two switches, the order counts, and so does the number of hits. If a try goes wrong, leave the room "
     "and come back to start over.<k>",
     1},
    {"pc_ph_las13_2", "Hit the left switch three times first. Then hit the right switch twice.<k>", 1},
    {"pc_ph_las17_1",
     "These four Bones have to be beaten in a certain order. If it goes wrong, leave the room and come back, and "
     "they'll all be here again.<k>",
     1},
    {"pc_ph_las17_2", "Beat the weakest first: the %s, then the %s, then the %s, and the %s last.<k>", 1},
    {"pc_ph_las20_1", "Each switch lights up one of the stars or puts it out. Only one pattern of lit stars is right.<k>",
     1},
    {"pc_ph_las20_2", "Counting from the left, light the first, third, fourth and sixth stars, and leave the rest dark.<k>",
     1},
};

/* the puzzle is over (solved, by the player or the partner): no more help with it */
static int solved(int id) {
    const int story = swStoryPeek();
    switch (id) {
        case PORT_PUZZLE_EKI06: return story >= STORY_STG6_35_ORIGAMI_STAIRS;
        case PORT_PUZZLE_MRI09: return story >= STORY_STG2_21_02_MATCHING_THE_PATTERNS;
        case PORT_PUZZLE_MUJ05: return swGet(GSWF_MUJ05_SKULL_ROCK_OPENED);
        case PORT_PUZZLE_AJI02: return story >= STORY_STG7_09_ELEVATOR_KEY_A_LIT_FLOOR;
        case PORT_PUZZLE_AJI05: return swGet(GSWF_AJI05_CARD_KEY_TAKEN);
        case PORT_PUZZLE_AJI12: return swGet(GSWF_AJI12_CARD_KEY_TAKEN);
        case PORT_PUZZLE_LAS08: return story != STORY_STG8_01_02_LOCK;
        case PORT_PUZZLE_LAS13: return swGet(GSWF_LAS13_RED_SWITCHES_SOLVED);
        case PORT_PUZZLE_LAS17: return swGet(GSWF_LAS17_ENEMIES_BEATEN_IN_ORDER);
        case PORT_PUZZLE_LAS20: return story >= STORY_STG8_11_STAR_PUZZLE;
    }
    return 1;
}

/* the puzzle can be tried now (the skull rock's eyes only once the Skull Gem is in place) */
static int ready(int id) {
    return id != PORT_PUZZLE_MUJ05 || swGet(GSWF_MUJ05_SKULL_GEM_PLACED);
}

/* the floor puzzles' "solve it" leaves the chest to open: the partner says so after */
static int leavesChest(int id) {
    return id == PORT_PUZZLE_AJI02 || id == PORT_PUZZLE_AJI05 || id == PORT_PUZZLE_AJI12;
}

/* --- the talk ------------------------------------------------------------------------------------------------------- */

static struct {
    int id;
    int stage;      /* 1 the first hint, 2 the second, 3 solving it */
    int ask;        /* 1: an offer (a question first); 0: the Partner hint key's answer */
} sTalk;
static EventEntry* sEvt;
static int sOffered[PORT_PUZZLE_COUNT]; /* the highest stage offered this session (asked once each) */
static int sClock;                      /* frames toward the next try from time */
static int sQuiet;                      /* frames Mario has been free */
static char sNumbers[512];

/* an enemy's name as the game gives it in its language (UTF-8) */
static void enemyName(int unit, char* out, size_t size) {
    const TattleEntry* t = battleGetUnitMonosiriPtr(unit);
    out[0] = 0;
    if (t != NULL && t->enemyTag != NULL) {
        portTextFromGame(msgSearch(t->enemyTag), out, size);
    }
}

/* the bigger hint's words with the room's numbers (or the game's own names) in them now */
static void fillNumbers(int id, const PortPuzzleRoom* room) {
    int n[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    char text[384];
    if (kWords[id].hint2English == NULL) {
        return;
    }
    if (id == PORT_PUZZLE_LAS17) {
        /* (the four Bones by the game's own names: Riddle Tower's fights, battle_database_las.c's las_17_01..04) */
        char a[64], b[64], c[64], d[64];
        enemyName(UNIT_DULL_BONES, a, sizeof(a));
        enemyName(UNIT_RED_BONES, b, sizeof(b));
        enemyName(UNIT_DRY_BONES, c, sizeof(c));
        enemyName(UNIT_DARK_BONES, d, sizeof(d));
        snprintf(text, sizeof(text), portPgTr(kWords[id].hint2English), a, b, c, d);
    } else {
        if (room->numbers == NULL) {
            return;
        }
        room->numbers(n, 8);
        snprintf(text, sizeof(text), portPgTr(kWords[id].hint2English), n[0], n[1], n[2], n[3], n[4], n[5], n[6],
                 n[7]);
    }
    printf("[puzzle-help] bigger hint: %s\n", text);
    fflush(stdout);
    snprintf(sNumbers, sizeof(sNumbers), "%s", portGameLayout(text, 30, 3));
    portModsSetMessage(kWords[id].hint2, sNumbers);
}

/* out: LW(0) the question's tag (0: none), LW(1) who says it, LW(2) the answer's tag, LW(3) 1: solving it */
static USER_FUNC(phPrepare) {
    EvtWord* args = event->args;
    const char* offer = NULL;
    const char* answer;
    (void)isFirstCall;
    if (sTalk.ask || sTalk.stage == 3) {
        offer = sTalk.stage == 1 ? "pc_ph_offer1" : sTalk.stage == 2 ? "pc_ph_offer2" : "pc_ph_offer3";
    }
    answer = sTalk.stage == 1 ? kWords[sTalk.id].hint1 : sTalk.stage == 2 ? kWords[sTalk.id].hint2 : "pc_ph_solve";
    if (sTalk.stage == 2) {
        fillNumbers(sTalk.id, portPuzzleHelpRoom());
    }
    evtSetValue(event, args[0], (EvtWord)offer);
    evtSetValue(event, args[1], (EvtWord)(marioGetParty() > 0 ? "party" : "mario"));
    evtSetValue(event, args[2], (EvtWord)answer);
    evtSetValue(event, args[3], sTalk.stage == 3);
    return EVT_RETURN_DONE;
}

/* in: 1 the answer was Yes. out: LW(4) the room's script to run now (the bigger hint's showing, or the solve; 0
   none), LW(5) the tag said after it (0 none) */
static USER_FUNC(phAnswer) {
    EvtWord* args = event->args;
    const int yes = (int)evtGetValue(event, args[0]);
    const PortPuzzleRoom* room = portPuzzleHelpRoom();
    void* script = NULL;
    const char* after = NULL;
    (void)isFirstCall;
    printf("[puzzle-help] puzzle %d, %s %d: %s\n", sTalk.id, sTalk.ask ? "offer" : "asked", sTalk.stage,
           yes ? "yes" : "not now");
    fflush(stdout);
    if (yes) {
        portDiscoverUsed("puzzle_help");
        if (room->id == sTalk.id) {
            if (sTalk.stage == 2) {
                script = room->show;
            } else if (sTalk.stage == 3) {
                script = room->solve;
                after = leavesChest(sTalk.id) ? "pc_ph_floor" : NULL;
                /* (done with before it runs: a solve that changes the room never comes back here) */
                portPuzzleHelpForget(sTalk.id);
                sOffered[sTalk.id] = 0;
                portPuzzleHelpClose();
                printf("[puzzle-help] puzzle %d solved by the partner\n", sTalk.id);
                fflush(stdout);
            }
        }
    }
    evtSetValue(event, args[1], (EvtWord)script);
    evtSetValue(event, args[2], (EvtWord)after);
    return EVT_RETURN_DONE;
}

/* (MSG tags all: Paper Cut's own messages, set in the menu's language; LW(0) is evt_msg_select's answer) */
static EVT_BEGIN(ph_talk)
    CALL(evt_mario_key_onoff, 0)
    CALL(phPrepare, LW(6), LW(1), LW(2), LW(3))
    IF_INT_NOT_EQUAL(LW(6), 0)
        CALL(evt_msg_print, 0, LW(6), 0, LW(1))
        CALL(evt_msg_select, 0, STRING("pc_ph_yesno"))
        CALL(evt_msg_continue)
        IF_INT_NOT_EQUAL(LW(0), 0)
            CALL(phAnswer, 0, LW(4), LW(5))
            CALL(evt_msg_print, 0, STRING("pc_ph_later"), 0, LW(1))
            CALL(evt_mario_key_onoff, 1)
            RETURN
        END_IF
    END_IF
    CALL(phAnswer, 1, LW(4), LW(5))
    CALL(evt_msg_print, 0, LW(2), 0, LW(1))
    IF_INT_NOT_EQUAL(LW(4), 0)
        EVT_CMD(1, OPCODE_RUN_CHILD_EVENT), LW(4),
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 0)
        CALL(evt_msg_print, 0, LW(5), 0, LW(1))
    END_IF
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* Mario is free in the field: no scene, message or menu; not online or in a replay */
static int marioFree(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioStGetSystemLevel() == 0 &&
           marioChkKey() && !portStateSyncOn() && !portReplayActive();
}

static int talking(void) {
    if (sEvt != NULL && !evtCheckID(sEvt->eventId)) {
        sEvt = NULL;
    }
    return sEvt != NULL;
}

static void talk(int id, int stage, int ask) {
    sTalk.id = id;
    sTalk.stage = stage;
    sTalk.ask = ask;
    sQuiet = 0;
    printf("[puzzle-help] puzzle %d: %s %d\n", id, ask ? "offer" : "asked, stage", stage);
    fflush(stdout);
    sEvt = evtEntry(ph_talk, 0, 0);
}

/* the stage the tries have reached (0 none yet) */
static int due(int id) {
    const int tries = portPuzzleHelpTries(id);
    return tries >= kOfferAt[2] ? 3 : tries >= kOfferAt[1] ? 2 : tries >= kOfferAt[0] ? 1 : 0;
}

static int sAsked; /* __atomic: the Partner hint key, pressed on the settings' thread */

int portPuzzleHelpAsk(void) {
    const PortPuzzleRoom* room = portPuzzleHelpRoom();
    if (!portPuzzleHelpOn() || room->id < 0 || gp == NULL || solved(room->id) || !ready(room->id)) {
        return 0;
    }
    __atomic_store_n(&sAsked, 1, __ATOMIC_SEQ_CST);
    return 1; /* (taken: the hint key never says "where next" in a puzzle's room) */
}

/* the key's answer, on the game's thread */
static void askNow(void) {
    const PortPuzzleRoom* room = portPuzzleHelpRoom();
    int stage;
    if (room->id < 0 || solved(room->id) || !ready(room->id) || talking() || !marioFree()) {
        return;
    }
    stage = due(room->id);
    talk(room->id, stage < 1 ? 1 : stage, 0);
    if (stage > sOffered[room->id]) {
        sOffered[room->id] = stage; /* (asked for: not offered again) */
    }
}

void portPuzzleHelpFrame(void) {
    static int sTexts;
    static int sLastId = -1;
    const PortPuzzleRoom* room;
    int id, stage;
    if (!sTexts) {
        sTexts = 1;
        portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        __atomic_store_n(&sAsked, 0, __ATOMIC_SEQ_CST);
        return;
    }
    {
        /* a save file loaded since (the title, the file select, a save warp): the offers made were the last
           file's, so this one is offered each stage again, as its tries start from none (puzzle_help_pc.c) */
        static int sLoads = -1;
        const int loads = portPracticeFileLoads();
        if (loads != sLoads) {
            sLoads = loads;
            memset(sOffered, 0, sizeof(sOffered));
            sClock = 0;
            sQuiet = 0;
        }
    }
    room = portPuzzleHelpRoom();
    id = room->id;
    if (id != sLastId) {
        sLastId = id;
        sClock = 0;
        sQuiet = 0;
    }
    if (id < 0 || !portPuzzleHelpOn()) {
        __atomic_store_n(&sAsked, 0, __ATOMIC_SEQ_CST);
        return;
    }
    if (solved(id)) {
        portPuzzleHelpForget(id);
        sOffered[id] = 0;
        portPuzzleHelpClose();
        printf("[puzzle-help] puzzle %d solved\n", id);
        fflush(stdout);
        return;
    }
    if (!ready(id)) {
        return;
    }
    portDiscoverReady("puzzle_help");
    if (__atomic_exchange_n(&sAsked, 0, __ATOMIC_SEQ_CST)) {
        askNow();
    }
    if (talking() || !marioFree()) {
        sQuiet = 0;
        return;
    }
    sQuiet++;
    if (++sClock >= FRAMES_PER_TRY) {
        sClock = 0;
        portPuzzleHelpAddTry(id);
    }
    stage = due(id);
    /* an offer: a partner out to make it (alone, Mario keeps his thoughts to himself), once per stage */
    if (stage > sOffered[id] && sQuiet >= QUIET_FRAMES && marioGetParty() > 0) {
        sOffered[id] = stage;
        talk(id, stage, 1);
    }
}
