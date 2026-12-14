/* Modes in the world (port/include/port/world_entrances.h): the hosts in the game's rooms, their talk, and the
 * Start menu opened on the mode picked. Each host stands in a room that fits its mode. */
#include "port/world_entrances.h"
#include "port/world_npc_clear.h"
#include "port/battlex.h"
#include "port/glitz_career.h"
#include "port/modes.h"
#include "port/party.h"
#include "port/pit1000.h"
#include "port/playmodes.h"
#include "port/postgame.h"
#include "port/raid.h"
#include "port/remix2.h"
#include "port/rogue.h"
#include "port/versus.h"
#include "port/settings.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/menu3.h"
#include "port/mod_host.h"
#include "port/modes_hub.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "port/pause_settings.h"
#include "driver/casedrv.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_bero.h"
#include "evt/evt_case.h"
#include "evt/evt_cmd.h"
#include "evt/evt_mario.h"
#include "evt/evt_mobj.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* --- the entrances --------------------------------------------------------------------------------------- */

#define JOURNAL "@journal" /* a pick's group: the Journal's Progress book, not the Modes hub */
#define STORY_PROLOGUE STORY_STG1_00_PETAL_MEADOWS
#define STORY_CH1 STORY_STG2_00_BOGGLY_WOODS
#define STORY_CH3 STORY_STG3_END_TO_STAGE_4
#define STORY_CLEARED STORY_STG8_END_AFTER_THE_BATTLE
#define PICKS 7

/* how a pick starts: the host asks its key question in its own windows and starts the mode (More options...: the
 * Start menu's form), or (S_FORM) the form at once: an editor, a list to choose from, a page */
enum {
    S_FORM,
    S_RUSH,    /* the boss rush: the loadout */
    S_ENDLESS, /* the endless Glitz Pit: the loadout */
    S_RUSH2,   /* the boss rush, Remixed: the tier */
    S_ROGUE,   /* the roguelike: today's run or a new one */
    S_PIT1000,
    S_TOWER,
    S_CHAPTER, /* chapter select: the chapter (two pages of four) */
    S_TROPHY,
    S_CAREER, /* continue the career or a new one */
    S_RAID,   /* quick join (Showdown), or play here */
    S_QUIZ,
    S_PUZZLE, /* today's puzzle */
    S_VERSUS, /* a fight with the last set-up */
    S_EXHIB,  /* the champions' gauntlet (Champions' medals), else the form */
    S_REMIX,  /* Remix's preset for the story's fights */
};

typedef struct Pick {
    const char* label;   /* the choice's row (English) */
    const char* group;   /* the Modes hub's group, or JOURNAL */
    const char* row;     /* the Start menu's row there (its label) */
    const char* lab;     /* its feature's switch (portLabOn), or NULL */
    int story;           /* from this story point, or 0 */
    int start;           /* S_* */
    const char* section; /* the Modes tab's row it hides with, when not row (NULL: row) */
    const char* tag;     /* the feature tagged Experimental, when not lab (NULL: lab) */
    const char* says;    /* a sign's: the sentence it adds while this pick is on (English), or NULL */
} Pick;

typedef struct Entrance {
    const char* id;   /* a short name: the NPC's or the sign's (15 letters at most), the logs' */
    const char* map;
    const char* model; /* the NPC's model, NULL: a signboard, or GAME: one of the game's own (below) */
    const char* tribe; /* the game's Shift-JIS; a GAME host's: who speaks ("me", or COUNTER: nobody, the balloon's
                          tail at the counter as the game points it) */
    const char* anim;  /* its standing animation */
    int x, y, z, ry;
    int story; /* the host appears from this story point */
    const char* line; /* English: the host's speech, or the sign's heading, a line break, its text */
    Pick picks[PICKS];
    int leadX, leadZ; /* a start here walks Mario there first (the Pit's pipe, the arena's door); 0, 0 none */
} Entrance;

#define PIT_PIPE -45, 0   /* (beside the Pit's pipe, at (0, 0) in tik_06) */
#define ARENA_DOOR 0, -180 /* (before the arena's doors, at (0, -230) in tou_02) */
#define TOAD "\x83\x4C\x83\x6D\x83\x73\x83\x49" /* キノピオ */
/* a host who is one of the game's own people (or its counter, its statue): nothing placed; its own talk, untouched,
 * runs the offer at its end (the game's script calls portWorldHost<name>, port/include/port/world_entrances.h),
 * only while a pick of it is on. Its place is the game's: x, y, z unused. (A natural character over
 * a sign wherever the game has one.) */
#define GAME "@game"
#define COUNTER "@counter"

/* the placed hosts' spots (x, y, z): each passes blocksAt (no way out, door, counter, person, block or item near)
 * and a sign stands flat on a wall */
/* (beside the plaza's stage, the gallows, west of it, facing it: building its sets; at 375 0 225 against the east
   fence the stalls' corner and the Star Haven sign hemmed him in, a walk up to him stuck, place_gor_01) */
#define STAGE_XYZ -110, 0, 300
#define STAGE_RY 90
#define PIT_XYZ -175, 0, -150    /* by the back wall, clear of the pipe */
#define PIT_RY 90
/* (the hall's open floor, south-west of the pedestal's walk, facing in: at -400 0 100 he stood in the west ledge's
   wall behind its block, out of reach, placement rows place_tik_05) */
#define DOOR_XYZ -200, 0, 300
#define DOOR_RY 90
/* (the lobby's east half, before the side stairs, facing the doors in: at 575 0 -75 he stood in the east wall,
   half off the picture and out of reach, place_tou_02) */
#define CLERK_XYZ 250, 0, 60
#define CLERK_RY 270

/* (not const: $TTYD_WORLD_AT moves a placed host for a test, portWorldEntrancesInit) */
static Entrance kEntrances[] = {
    /* 0: the plaza's second stall seller, at the end of his own talk (gor_01.c's roten2_talk; ballot 2 #29: the
       playbill sign stood in the walk, playtest 11-23, so its modes are his talk's choices now; he stands on the
       plaza's ground with no other job: no Trouble, no cards, no port offer) */
    {"pc_we_bill", "gor_01", GAME, "me", NULL, 0, 0, 0, 0, STORY_PROLOGUE,
     "Looking for something to do? Folks at my stall talk about every show in town.",
     /* (Bingo and the daily seed: modes with no place of their own, beside the week's bill; each comes and goes
        with its own Show switch, his offer with them, G6) */
     {{"This week", "Every day", "Play the raid", "this_week", 0, S_FORM, "This week", NULL,
       "This week's bill has three modes: a run in each pays a bonus. Tickets at the usher by the Pianta Parlor."},
      {"Bingo", "Party games", "Bingo", NULL, 0, S_FORM, NULL, NULL,
       "Bingo night: a card of goals to fill in, alone or racing friends for every square."},
      {"Daily seed", "Every day", "Daily seed", NULL, 0, S_FORM, NULL, NULL,
       "Today's seed: one shuffled adventure, the same for everyone all day, and a board for the times."}}},
    /* 1: Merlon's battle school: Merlon himself, at his table (gor_02's powerupya_table_talk, after his own talk:
       the rank-ups as ever) */
    {"pc_we_merlon", "gor_02", GAME, "me", NULL, 0, 0, 0, 0, STORY_PROLOGUE,
     "My battle school is open as well, Mario. Puzzles of battle, and a dojo for your timing. Care for a lesson?",
     {{"Battle puzzles", "Battles", "Battle puzzles", NULL, 0, S_PUZZLE},
      {"Action-command dojo", "Battles", "Action-command dojo", NULL, 0, S_FORM}}},
    /* 2: the stagehand, by the east wall of the plaza, out of the walk */
    {"pc_we_stage", "gor_01", "c_kinopio", TOAD, "KNP_S_1", STAGE_XYZ, STAGE_RY, STORY_PROLOGUE,
     "We're building new sets for the stage! Want to build a room of your own, or play one somebody made?",
     /* (no switch of their own: they hide only as their Modes rows do, $TTYD_LABS; tagged Experimental) */
     {{"Map editor", "Just for fun", "Map editor", NULL, 0, S_FORM, NULL, "map_editor"},
      {"Your levels", "Just for fun", "Your levels", NULL, 0, S_FORM, NULL, "levels"},
      /* (the story's battles as a show another player runs: the enemies' side, G6) */
      {"Dungeon master", "Party games", "Dungeon master", NULL, 0, S_FORM}}},
    /* 3: the Trouble Center's clerk, at his counter (gor_irai.c's gor_irai_tenshu_main, after his own talk) */
    {"pc_we_notices", "gor_02", GAME, COUNTER, NULL, 0, 0, 0, 0, STORY_PROLOGUE,
     "We post more than the town's Troubles, you know: your own, and races against ghosts and the clock. "
     "Anything catch your eye?",
     {{"Your Troubles", "After the story", "Add from a code", "troubles", 0, S_FORM, "Your Troubles"},
      {"Ghost races", "Battles", "Ghost races", "ghost_races", 0, S_FORM},
      {"Time trials", "Battles", "Start the trial", "ghost_races", 0, S_FORM, "Time trials"}}},
    /* 4: Professor Frankly himself, in his house (gor_02's kurihakase_talk, after his own line; not at the story's
       steps, frankly_quiet) */
    {"pc_we_frankly", "gor_02", GAME, "me", NULL, 0, 0, 0, 0, STORY_PROLOGUE,
     "Before you go, Mario: I keep notes on all you've done, and a few records besides. Care to look them over?",
     {{"Progress", JOURNAL, NULL, "progress_hub", 0, S_FORM},
      /* (the boards pinned beside the notes: the runs a replay proves, G6) */
      {"Leaderboards", "Battles", "Leaderboards", NULL, 0, S_FORM, NULL, NULL,
       "Leaderboards: post your best runs, proved by their replays, and race the best ghosts."}}},
    /* 6: the Pit's attendant, by its pipe in the sewers */
    /* (out in front of the back wall: at z -225 he stood inside it, unseen, his balloon's tail at bare stone,
       world_mode_rogue r62_adfix17) */
    {"pc_we_pit", "tik_06", "c_kinopio", TOAD, "KNP_S_1", PIT_XYZ, PIT_RY, STORY_PROLOGUE,
     "Down this pipe, the Pit of 100 Trials. Looking for something deeper? Or a tour of the old floors?",
     {{"Pit of 1000", "Battles", "Pit of 1000", "pit1000", 0, S_PIT1000},
      {"Roguelike", "Battles", "Roguelike", "rogue", 0, S_ROGUE},
      {"The Paper Tower", "After the story", "The Paper Tower", NULL, STORY_CLEARED, S_TOWER},
      /* (the Pit itself with friends: co-op's run from floor 1, G6) */
      {"Pit of 100 Trials in co-op", "Party games", "Pit of 100 Trials in co-op", NULL, 0, S_FORM}},
     PIT_PIPE},
    /* 7: the stage manager, on the west ledge of the Thousand-Year Door's hall (also the story told anew): a
       person, no sign (ballot 2 #29; nobody of the game's stands here after the story) */
    {"pc_we_door", "tik_05", "c_kinopio", TOAD, "KNP_S_1", DOOR_XYZ, DOOR_RY, STORY_CLEARED,
     "The Door opened onto every chapter, Mario. Play one again, take a bow, or visit your trophies?",
     {{"Chapter select", "After the story", "Chapter select", NULL, 0, S_CHAPTER},
      {"Curtain call", "After the story", "Curtain call and Wrapped", "curtain_call", 0, S_FORM},
      {"Trophy room", "After the story", "Trophy room", NULL, 0, S_TROPHY},
      {"Remix", "Story twists", "Remix", "remix_v2", 0, S_REMIX}}},
    /* 8: the Glitz Pit's clerk, in the lobby */
    {"pc_we_clerk", "tou_02", "c_kinopio", TOAD, "KNP_S_1", CLERK_XYZ, CLERK_RY, STORY_CH3,
     "Welcome to the Glitz Pit! Booking a fight? The career, the endless ring, the bosses, or a friend?",
     {{"Glitz Pit career", "Battles", "Glitz Pit career", "glitz_career", 0, S_CAREER},
      {"Endless Glitz Pit", "Battles", "Endless Glitz Pit", NULL, 0, S_ENDLESS},
      {"Boss rush", "Battles", "Boss rush", NULL, 0, S_RUSH},
      {"Remixed rush", "Battles", "Boss rush", "boss_rush2", 0, S_RUSH2}, /* (Boss rush's Remixed bosses) */
      {"Boss refights", "Battles", "Boss refights", NULL, 0, S_FORM},
      {"Versus battle", "Party games", "Versus battle", NULL, 0, S_VERSUS},
      {"Exhibition matches", "After the story", "Exhibition matches", NULL, STORY_CLEARED, S_EXHIB}},
     ARENA_DOOR},
    /* 9: a Toad fan outside the Glitz Pit, at the end of his own talk (tou_01.c's talk_kino_1; ballot 2 #29: the
       raid's poster is his talk's choice now) */
    {"pc_we_raid", "tou_01", GAME, "me", NULL, 0, 0, 0, 0, STORY_CH3,
     "Did you hear? This week's showdown is everyone against one boss! Bring friends, or go it alone.",
     {{"Raid boss", "Party games", "Raid boss", NULL, 0, S_RAID}}},
    /* 10: quiz night: the quiz Thwomp himself, the statue of Shhwonk Fortress's quiz room, once its own quiz is
       won (hei_07.c registers portWorldHostQuiz on the moved statue) */
    {"pc_we_quiz", "hei_07", GAME, NULL, NULL, 0, 0, 0, 0, STORY_STG1_06_QUIZ + 1,
     "Back for more, are you? Bring up to three friends, and I'll quiz you all at once! Fastest right answer "
     "wins!",
     {{"Quiz party", "Party games", "Quiz party", "quiz_show", 0, S_QUIZ}}},
};
#define ENTRANCES ((int)(sizeof(kEntrances) / sizeof(kEntrances[0])))

/* who and where each host is, as a mode's own page says it under "Also at" (English; in kEntrances' order) */
static const char* const kWho[] = {
    "the stall seller in the plaza",
    "Merlon, in his house",
    "the stagehand in the plaza",
    "the Trouble Center's clerk",
    "Professor Frankly, in his house",
    "the Pit's attendant",
    "the stage manager by the Thousand-Year Door",
    "the Glitz Pit's clerk",
    "a Toad fan outside the Glitz Pit",
    "the quiz Thwomp, Shhwonk Fortress",
};
_Static_assert(sizeof(kWho) / sizeof(kWho[0]) == sizeof(kEntrances) / sizeof(kEntrances[0]), "a line of kWho for each host");

/* a pick whose row is not on the Modes tab's strip: its row in Settings (portPauseSettingsOpenAt's path) */
static const struct {
    const char* label;
    const char* path;
} kInSettings[] = {
    {"Remix", "Adventure/Twists/Remix"},
    {"Map editor", "Tools/Editors/Map editor"},
    {"Your levels", "Tools/Editors/Your levels"},
};

/* the choice's rows that are no pick */
#define ROW_NEVER (-1)
#define ROW_HIDE (-2)

/* --- the gate --------------------------------------------------------------------------------------------- */

static int settingOn(void) {
    int v = 1;
    return !portSettingsExtraRaw("world_entrances", &v) || v != 0;
}

int portWorldEntrancesOn(void) {
    return portLabOn("world_entrances") && settingOn() && !portStateSyncOn() && !portReplayActive() &&
           !portConsoleAccurate();
}

/* the pick's Modes row is hidden now (its feature's switch off: settings_layout.cpp's .lab), as the Start menu's
 * Modes hub hides it: the host offers what the hub does */
static int rowHidden(const Pick* p) {
    PortSettingsPlaceInfo at;
    const char* row = p->section != NULL ? p->section : p->row;
    return row != NULL && strcmp(p->group, JOURNAL) != 0 && portSettingsPlace("Modes", row, &at) &&
           portSettingsPlaceHidden(&at);
}

/* the pick's mode (port/include/port/labs.h's PortModeInfo: the pick's label is the mode's name), or NULL: the
 * Journal's Progress book */
static const char* pickMode(const Pick* p) {
    int i;
    for (i = 0; p->label != NULL && i < portModeCount(); i++) {
        const PortModeInfo* m = portModeAt(i);
        if (m != NULL && strcmp(m->label, p->label) == 0) {
            return m->id;
        }
    }
    return NULL;
}

/* (the mode's own on/off asked itself too, portModeOn: its row may be on a page the layout no longer lists under
   Modes, and "Hide this mode" must take the pick away wherever its row is) */
static int pickOn(const Pick* p) {
    const char* mode = p->label != NULL ? pickMode(p) : NULL;
    return p->label != NULL && (p->lab == NULL || portLabOn(p->lab)) && !rowHidden(p) &&
           (mode == NULL || portModeOn(mode)) && (p->story == 0 || swByteGet(0) >= p->story);
}

/* the host's short name for the logs ("clerk") */
static const char* hostName(int e) {
    return strncmp(kEntrances[e].id, "pc_we_", 6) == 0 ? kEntrances[e].id + 6 : kEntrances[e].id;
}

const char* portWorldEntranceHostOf(const char* modeId) {
    int e, i;
    if (modeId == NULL || gp == NULL || !portLabOn("world_entrances") || !settingOn()) {
        return NULL;
    }
    for (e = 0; e < ENTRANCES; e++) {
        if (swByteGet(0) < kEntrances[e].story) {
            continue; /* (not standing yet on this file: the clerk from chapter 3, the stage door after the story) */
        }
        for (i = 0; i < PICKS; i++) {
            const Pick* p = &kEntrances[e].picks[i];
            const char* mode = p->label != NULL ? pickMode(p) : NULL;
            if (mode != NULL && strcmp(mode, modeId) == 0 && (p->lab == NULL || portLabOn(p->lab)) &&
                (p->story == 0 || swByteGet(0) >= p->story)) {
                return kWho[e];
            }
        }
    }
    return NULL;
}

/* the pick's feature is still tagged Experimental */
static int pickTagged(const Pick* p) {
    const char* id = p->tag != NULL ? p->tag : p->lab;
    return id != NULL && portExperimental(id);
}

static int picksOn(int e, int* which) {
    int i, n = 0;
    for (i = 0; i < PICKS; i++) {
        if (pickOn(&kEntrances[e].picks[i])) {
            if (which != NULL) {
                which[n] = i;
            }
            n++;
        }
    }
    return n;
}

static int wanted(int e) {
    return portWorldEntrancesOn() && swByteGet(0) >= kEntrances[e].story && picksOn(e, NULL) > 0;
}

/* --- texts: UTF-8 for portModsSetMessage; the JP release's own Japanese --------------------------------- */

static int jp(void) {
    return PORT_GAME_ID[3] == 'J';
}

static const char* tx(const char* english) {
    return jp() ? portTrGameNoPlayAs(english) : portTrNoPlayAs(english);
}

static void setLaidOut(const char* tag, const char* text, int headed, const char* end) {
    const char* nl = headed ? strchr(text, '\n') : NULL;
    char out[1024];
    if (jp()) {
        snprintf(out, sizeof(out), "%s%s", text, end);
    } else if (nl != NULL) {
        snprintf(out, sizeof(out), "%.*s\n%s%s", (int)(nl - text), text, portGameLayout(nl + 1, 30, 2), end);
    } else {
        const char* laid = portGameLayout(text, 30, 3);
        const char* last = NULL;
        const char* cut = NULL; /* (where the sentence before the question ends) */
        const char* p;
        /* (a speech of more than one page: its last sentence, the host's question, starts a page of its own, so
           the choice under it shows the whole question; laid out as it came, the page break fell inside it and
           the choice showed only 'bosses, or a friend?', J1 r71_adfix2 world_mode_* host_on) */
        /* (and a Japanese, Chinese or Korean one's, ended by a full-width ！ ？ or 。 with no space after it: the
           question had run on from the page before, split where the page filled) */
        for (p = text; strstr(laid, "<p>") != NULL && p[0] != '\0' && p[1] != '\0'; p++) {
            if ((p[0] == '.' || p[0] == '!' || p[0] == '?') && p[1] == ' ' && p[2] != '\0') {
                cut = p + 1;
                last = p + 2;
            } else if (p[2] != '\0' && p[3] != '\0' &&
                       ((strncmp(p, "\xEF\xBC\x81", 3) == 0 || strncmp(p, "\xEF\xBC\x9F", 3) == 0 ||
                         strncmp(p, "\xE3\x80\x82", 3) == 0))) { /* font_chars: not drawn (a sentence's end, matched) */
                cut = p + 3;
                last = p + 3;
            }
        }
        if (last != NULL && (strchr(last, '?') != NULL || strstr(last, "\xEF\xBC\x9F") != NULL)) {
            char split[1024];
            snprintf(split, sizeof(split), "%.*s<p>%s", (int)(cut - text), text, last);
            laid = portGameLayout(split, 30, 3);
        }
        snprintf(out, sizeof(out), "%s%s", laid, end);
    }
    portModsSetMessage(tag, out);
}

/* the game's choice window: rows (English, translated here; tagged[i]: "(Experimental)" after it), the last one
 * B's */
static void setSelect(const char* tag, const char* const* rows, int n, const int* tagged) {
    static char sText[2][1024];
    static int sWhich;
    char* text = sText[sWhich ^= 1];
    char row[PICKS + 4][96];
    int i, widest = 0, at;
    for (i = 0; i < n; i++) {
        int w;
        snprintf(row[i], sizeof(row[i]), "%s", tx(rows[i]));
        if (tagged != NULL && tagged[i]) {
            const size_t len = strlen(row[i]);
            snprintf(row[i] + len, sizeof(row[i]) - len, " (%s)", tx(PORT_EXPERIMENTAL_WORD));
        }
        w = (int)portModsMessageWidth(row[i]); /* (as set: the game's encoding, not the UTF-8) */
        widest = w > widest ? w : widest;
    }
    /* (its top 999: msgdrv's portSelectPlace puts it clear of the host's bubble, whatever its lines: a fixed 105 sat
       over the third line of a three-line question, "...run the story's battles as dungeon master?", J1
       must64t world_mode_* host_off) */
    at = snprintf(text, sizeof(sText[0]), "<select 0 %d %d 999>", n - 1, widest + 110 > 620 ? 620 : widest + 110);
    for (i = 0; i < n && at < (int)sizeof(sText[0]); i++) {
        at += snprintf(text + at, sizeof(sText[0]) - (size_t)at, "\n%s", row[i]);
    }
    portModsSetMessage(tag, text);
}

static int sCur = -1;           /* the entrance talked to */
static int sRowPick[PICKS + 2]; /* the choice's rows: their picks, then ROW_HIDE (when a pick can be hidden) and
                                   ROW_NEVER */
static int sRowCount;
static int sHidePick[PICKS + 1]; /* "Hide...": its list's rows, their picks, then ROW_NEVER */
static int sHideCount;
static int sPick = -1; /* the pick asked about */
static int sPage;      /* chapter select's page (0: chapters 1-4) */

/* the stagehand's speech by what he offers (bit 0 the map editor, 1 Your levels, 2 Dungeon master): he speaks only
 * of what's on (with Your levels off he promised a room "somebody made" that his list didn't have,
 * world_mode_levels host_off, r62_adfix17) */
static const char* const kStageLine[8] = {
    NULL,
    "We're building new sets for the stage! Want to build a room of your own?",
    "We're building new sets for the stage! Want to play a room somebody made?",
    NULL, /* (the entrance's own line) */
    "We're building new sets for the stage! Want to play the enemies' side of the story's battles, as dungeon "
    "master?",
    "We're building new sets for the stage! Build a room of your own, or run the story's battles as dungeon "
    "master?",
    "We're building new sets for the stage! Play a room somebody made, or run the story's battles as dungeon "
    "master?",
    /* (the question, the bubble's last page with the choice under it, in three lines: "play one somebody made" ran
       it to four and the choice showed only "master?", J1 must64t world_mode_dungeon_master) */
    "We're building new sets for the stage! Build a room, play somebody's, or run the story's battles as dungeon "
    "master?",
};

/* the host's speech (translated) for the picks on: a sign's text gains each on pick's own sentence (its heading
 * kept when none of its first picks is on); the stagehand and the Pit's attendant speak of what they offer */
static const char* hostLine(int e, const int* which, int n) {
    static char sLine[1024];
    const Entrance* en = &kEntrances[e];
    const char* line = en->line;
    int i, mask = 0, own = 0, at;
    for (i = 0; i < n; i++) {
        mask |= 1 << which[i];
        own |= en->picks[which[i]].says == NULL;
    }
    if (strcmp(en->id, "pc_we_stage") == 0 && (mask & 7) != 0 && kStageLine[mask & 7] != NULL) {
        line = kStageLine[mask & 7];
    } else if (strcmp(en->id, "pc_we_pit") == 0 && (mask & (1 << 3)) != 0) {
        line = n == 1 ? "Down this pipe, the Pit of 100 Trials. Want to take it on together, with your friends?"
                      : "Down this pipe, the Pit of 100 Trials, alone or with friends. Looking for something "
                        "deeper? Or a tour of the old floors?";
    } else if (strcmp(en->id, "pc_we_clerk") == 0 && (mask & ((1 << 1) | (1 << 5))) != ((1 << 1) | (1 << 5))) {
        /* (the endless ring, picks[1], and a friend, Versus battle at picks[5], named only while offered: with their
           mode switches off he asked about modes he no longer had, grad070_modesw_off_clerk) */
        line = (mask & (1 << 1)) != 0 ? "Welcome to the Glitz Pit! Booking a fight? The career, the endless ring, or "
                                        "the bosses?"
               : (mask & (1 << 5)) != 0 ? "Welcome to the Glitz Pit! Booking a fight? The career, the bosses, or a "
                                          "friend?"
                                        : "Welcome to the Glitz Pit! Booking a fight? The career or the bosses?";
    }
    line = tx(line);
    {
        /* (a person whose picks bring sentences of their own, as a sign's do: the plaza's old Toad) */
        int says = 0;
        for (i = 0; i < n; i++) {
            says |= en->picks[which[i]].says != NULL;
        }
        if (en->model != NULL && !says) {
            return line;
        }
    }
    if (own) {
        at = snprintf(sLine, sizeof(sLine), "%s", line);
    } else {
        const char* nl = strchr(line, '\n');
        at = snprintf(sLine, sizeof(sLine), "%.*s", nl != NULL ? (int)(nl - line) : (int)strlen(line), line);
    }
    for (i = 0; i < n && at > 0 && at < (int)sizeof(sLine); i++) {
        const char* says = en->picks[which[i]].says;
        if (says != NULL) {
            /* (after the heading alone, its line break; else the JP release's text, laid out by hand three lines
               a page, gives each sentence a page of its own, and the others' run on, laid out by setLaidOut) */
            const char* gap = !own ? (en->model == NULL ? "\n" : " ") : jp() ? "<p>" : " ";
            own = 1;
            at += snprintf(sLine + at, sizeof(sLine) - (size_t)at, "%s%s", gap, tx(says));
        }
    }
    return sLine;
}

static void setTexts(int e) {
    const char* rows[PICKS + 2];
    int which[PICKS], tagged[PICKS + 2], i, n, hideable = 0;
    n = picksOn(e, which);
    {
        const char* line = hostLine(e, which, n);
        printf("[world] %s says: %s\n", kEntrances[e].id, line); /* (tests: the line for the picks on) */
        setLaidOut("pc_we_line", line, kEntrances[e].model == NULL, "<o>");
    }
    for (i = 0; i < n; i++) {
        rows[i] = kEntrances[e].picks[which[i]].label;
        tagged[i] = pickTagged(&kEntrances[e].picks[which[i]]);
        sRowPick[i] = which[i];
    }
    printf("[world] %s offers:", kEntrances[e].id);
    for (i = 0; i < n; i++) {
        printf("%s %s%s", i > 0 ? "," : "", rows[i], tagged[i] ? " (Experimental)" : "");
        hideable |= pickMode(&kEntrances[e].picks[which[i]]) != NULL;
    }
    printf("\n");
    if (hideable) { /* (after the modes, before Never mind: a list of them, the one picked hidden) */
        rows[n] = "Hide...";
        tagged[n] = 0;
        sRowPick[n++] = ROW_HIDE;
    }
    rows[n] = "Never mind";
    tagged[n] = 0;
    sRowPick[n] = ROW_NEVER;
    sRowCount = n + 1;
    setSelect("pc_we_rows", rows, n + 1, tagged);
    setLaidOut("pc_we_go", tx("Right this way!"), 0, "");
}

/* "Hide...": the host's modes that are on, then Never mind; the one picked is hidden (evt_we_hide) */
static void setHide(int e) {
    const char* rows[PICKS + 1];
    int which[PICKS], i, n, m = 0;
    n = picksOn(e, which);
    for (i = 0; i < n; i++) {
        if (pickMode(&kEntrances[e].picks[which[i]]) != NULL) {
            rows[m] = kEntrances[e].picks[which[i]].label;
            sHidePick[m++] = which[i];
        }
    }
    rows[m] = "Never mind";
    sHidePick[m] = ROW_NEVER;
    sHideCount = m + 1;
    setLaidOut("pc_we_hideask", tx("Hide which mode?"), 0, "<o>");
    setSelect("pc_we_hiderows", rows, m + 1, NULL);
    printf("[s3] modes: host %s asks which to hide (%d)\n", hostName(e), m);
    fflush(stdout);
}

/* --- the question a start asks (its rows, then More options... and Never mind) --------------------------- */

static const char* const kLoadouts[] = {"As you are", "Mid-game loadout", "Late game loadout"};
static const char* const kTiers[] = {"Normal", "Hard", "Expert"};
static const char* const kRogue[] = {"Today's run", "A new run"};
static const char* const kCareer[] = {"Continue my career", "A new career"};
static const char* const kCareerNew[] = {"A new career"};

/* a kept career to carry on (port/glitz_career.h): not finished, not under way */
static int careerKept(void) {
    PortGlitzCareerInfo i;
    memset(&i, 0, sizeof(i));
    return portGlitzCareerInfo(&i) && i.kept && !i.finished && !i.active;
}
static const char* const kStart[] = {"Start"};
static const char* const kPuzzle[] = {"Today's puzzle"};
static const char* const kChapters[2][5] = {{"Chapter 1", "Chapter 2", "Chapter 3", "Chapter 4", "Chapters 5 to 8..."},
                                            {"Chapter 5", "Chapter 6", "Chapter 7", "Chapter 8", "Chapters 1 to 4..."}};

/* Boss modes 2.0 (portModeV2On): the boss rush asks its badge kit, rest and twists after the loadout (modes.cpp's
 * choices, in their order) */
static const char* const kKits[] = {"Your badges", "Power", "Guard", "Flower", "Showtime"};
static const char* const kRests[] = {"Half", "Full", "None"};
static const char* const kTwists[] = {"No twists", "No items", "Double Pain", "Both"};
static const char* const kRaidV2[] = {"Quick join", "Play here"};
static const char* const kRaid[] = {"Play here"};
static const char* const kVersus[] = {"Fight now"};
static const char* const kGauntlet[] = {"Champions' gauntlet"};
static const char* const kRemix[] = {"Remix", "Master Quest", "As the game"};
static const int kRemixPreset[] = {PORT_RX_REMIX, PORT_RX_MASTER, PORT_RX_OFF};
static int sStep;                    /* the boss rush's question: 0 the loadout, 1 the kit, 2 the rest, 3 twists */
static int sLoadout, sKit, sRest, sTwists, sV2; /* its answers (sV2: the kit, rest and twists were asked) */

/* the question's line and rows for start kind k; its answers before More options... (0: none, the form at once) */
static int question(int k, const char** line, const char* const** rows) {
    switch (k) {
    case S_RUSH:
        if (sStep == 1) {
            *line = "Which badge kit?";
            *rows = kKits;
            return 5;
        } else if (sStep == 2) {
            *line = "Rest between fights?";
            *rows = kRests;
            return 3;
        } else if (sStep == 3) {
            *line = "Any twists?";
            *rows = kTwists;
            return 4;
        }
        *line = "How will you fight?";
        *rows = kLoadouts;
        return 3;
    case S_ENDLESS: *line = "How will you fight?"; *rows = kLoadouts; return 3;
    case S_RAID:
        if (portRaidV2On()) { /* (lobbies are Showdown's) */
            *line = "Join a raid somebody opened, or play here?";
            *rows = kRaidV2;
            return 2;
        }
        *line = "Ready?";
        *rows = kRaid;
        return 1;
    case S_VERSUS: *line = "Fight now with the last set-up?"; *rows = kVersus; return 1;
    case S_EXHIB:
        *line = "The champions' gauntlet, or a team of your choice?";
        *rows = kGauntlet;
        return portExhibitionMedalsOn() && portExhibitionGauntletOpen() ? 1 : 0;
    case S_REMIX: *line = "How should the story's fights play?"; *rows = kRemix; return 3;
    case S_RUSH2: *line = "How hard a remix?"; *rows = kTiers; return 3;
    case S_ROGUE: *line = "Which run will it be?"; *rows = kRogue; return 2;
    case S_CAREER:
        if (!careerKept()) {
            *line = "Ready?";
            *rows = kCareerNew;
            return 1;
        }
        *line = "Your career: carry on, or start over?";
        *rows = kCareer;
        return 2;
    case S_CHAPTER: *line = "Which chapter?"; *rows = kChapters[sPage]; return 5;
    case S_PUZZLE: *line = "Today's puzzle, or pick one from the list?"; *rows = kPuzzle; return 1;
    default: *line = "Ready?"; *rows = kStart; return 1;
    }
}

static void setQuestion(int k) {
    const char* line;
    const char* const* answers;
    const char* rows[8];
    const int n = question(k, &line, &answers);
    int i;
    for (i = 0; i < n; i++) {
        rows[i] = answers[i];
    }
    rows[n] = "More options...";
    rows[n + 1] = "Never mind";
    setLaidOut("pc_we_ask", tx(line), 0, "<o>");
    setSelect("pc_we_q", rows, n + 2, NULL);
}

/* --- the pick: a start once the talk is over, or the Start menu ---------------------------------------------- */

static int sWantFrames; /* frames left for the request (the menu opens once Mario is free again) */
static int sWantTab;
static const Pick* sWant;
static int sWantEntrance;
static int sStartKind = -1, sStartArg, sStartEntrance; /* a start asked for (S_*), its answer */
static int sLeading;                                   /* the walk to the start's door is under way */

/* Mario is in a house the game shows on walking in (Merlon's, Frankly's, the Trouble Center): a mode can't start
   from there (modes_aurora.c portModeStartRefusal: come back to without its door, the inside is hidden), so a start
   asked of a host inside one waits until he steps out (startFrame), and so does a form whose Start takes him away
   (kAway: its Start menu opens once he's out); a page to read opens at once */
static int indoors(void) {
    return (psndGetFlag() & PSND_FLAG_MUTE_DOOR_SFX) != 0;
}

static const char* const kAway[] = {"Action-command dojo", "Ghost races", "Time trials"};
static int sWantHeld; /* the form asked waits for Mario outside */

static int awayForm(const Pick* p) {
    int i;
    for (i = 0; i < (int)(sizeof(kAway) / sizeof(kAway[0])); i++) {
        if (strcmp(kAway[i], p->label) == 0) {
            return 1;
        }
    }
    return 0;
}

static void requestForm(int e, int pick) {
    const Pick* p = &kEntrances[e].picks[pick];
    const char* mode = pickMode(p);
    int i;
    if (strcmp(p->group, JOURNAL) != 0 && (mode == NULL || portModeStripPage(mode) == NULL)) {
        /* (not on the Modes tab's strip: its row in Settings, the Start menu opened on it as for any row asked
           for from the field, port/include/port/pause_settings.h) */
        for (i = 0; i < (int)(sizeof(kInSettings) / sizeof(kInSettings[0])); i++) {
            if (strcmp(kInSettings[i].label, p->label) == 0) {
                portPauseSettingsOpenAt(kInSettings[i].path);
                printf("[world] %s: %s, the Start menu next\n", kEntrances[e].id, p->label);
                printf("[s3] modes: host %s opens Settings at %s\n", hostName(e), kInSettings[i].path);
                fflush(stdout);
                return;
            }
        }
    }
    sWant = p;
    sWantEntrance = e;
    sWantTab = strcmp(p->group, JOURNAL) == 0 ? 4 : PORT_PAUSE_SETTINGS_TAB;
    sWantFrames = 300;
    sWantHeld = indoors() && awayForm(p);
    if (sWantHeld) {
        setLaidOut("pc_we_go", tx("Right this way! It starts as soon as you step outside."), 0, "");
        printf("[world] %s: %s, the Start menu once Mario steps outside\n", kEntrances[e].id, p->label);
    } else {
        printf("[world] %s: %s, the Start menu next\n", kEntrances[e].id, p->label);
    }
    fflush(stdout);
}

static void requestStart(int e, int pick, int arg) {
    if (indoors()) {
        setLaidOut("pc_we_go", tx("Right this way! It starts as soon as you step outside."), 0, "");
    }
    sStartKind = kEntrances[e].picks[pick].start;
    sStartArg = arg;
    sStartEntrance = e;
    printf("[world] %s: %s (answer %d) to start\n", kEntrances[e].id, kEntrances[e].picks[pick].label, arg);
    fflush(stdout);
}

int portWorldEntrancePoll(void) {
    if (sWantHeld && sWant != NULL && indoors()) {
        return 0; /* (held: requestForm) */
    }
    return sWantFrames > 0 && sWant != NULL ? sWantTab : 0;
}

int portWorldEntranceTakeModes(void) {
    const Pick* p = sWant;
    if (sWantFrames <= 0 || p == NULL || sWantTab != PORT_PAUSE_SETTINGS_TAB) {
        return 0;
    }
    sWantFrames = 0;
    sWant = NULL;
    {
        /* the Modes tab on the mode's strip page and its row (port/include/port/menu3.h) */
        const char* mode = pickMode(p);
        const char* page = mode != NULL ? portModeStripPage(mode) : NULL;
        const char* row = mode != NULL ? portModeStripRow(mode) : NULL;
        const int found = page != NULL && portMenu3OpenModes(page, row);
        printf("[s3] modes: host %s opens %s, %s%s\n", hostName(sWantEntrance), page != NULL ? page : p->group,
               row != NULL ? row : p->label, found ? "" : " (not found)");
        if (found) { /* (the line the Start menu's own opener printed, kept for the logs' readers) */
            printf("[world] the Start menu on Modes, %s, %s\n", page, row);
        }
        fflush(stdout);
        if (!found) {
            portPauseSettingsOpenModesAt(p->group, p->row); /* (a row the strip doesn't list: as before) */
        }
    }
    return 1;
}

void portWorldEntranceJournal(WindowWork* wp) {
    int i;
    if (sWantFrames <= 0 || sWant == NULL || sWantTab != 4) {
        return;
    }
    sWantFrames = 0;
    sWant = NULL;
    for (i = 0; i < wp->log.count; i++) {
        if (wp->log.menu[i].id == 11) { /* (the Scrapbook's entry: the Progress book with its Lab on) */
            wp->log.cursor = i;
            printf("[world] the Journal on its Progress book\n");
            fflush(stdout);
            return;
        }
    }
}

/* --- the talk --------------------------------------------------------------------------------------------- */

/* in: the entrance */
static s32 sTalkId = -1; /* the talk under way (its event): its host stays until it ends (frameHook) */

USER_FUNC(evt_we_begin) {
    (void)isFirstCall;
    sCur = evtGetValue(event, event->args[0]);
    sTalkId = event->eventId;
    return EVT_RETURN_DONE;
}

static int isGame(int e) {
    return kEntrances[e].model != NULL && strcmp(kEntrances[e].model, GAME) == 0;
}

/* out: 1 a sign (Mario held for its reading), the speaker (the NPC's name, "me" or 0), 1 the balloon's tail at the
 * counter (evt_msg_toge, as the game's own clerk's) */
USER_FUNC(evt_we_texts) {
    EvtWord* args = event->args;
    const Entrance* en;
    (void)isFirstCall;
    if (sCur < 0 || sCur >= ENTRANCES) {
        sCur = 0;
    }
    en = &kEntrances[sCur];
    setTexts(sCur);
    evtSetValue(event, args[0], en->model == NULL);
    if (isGame(sCur)) {
        const int counter = en->tribe != NULL && strcmp(en->tribe, COUNTER) == 0;
        evtSetValue(event, args[1], en->tribe != NULL && !counter ? (EvtWord)en->tribe : 0);
        evtSetValue(event, args[2], counter);
    } else {
        evtSetValue(event, args[1], en->model != NULL ? (EvtWord)en->id : 0);
        evtSetValue(event, args[2], 0);
    }
    printf("[world] %s: talk\n", kEntrances[sCur].id);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* tests (flows_pc.c "hostrow=NAME"): a host's offers are up with the cursor on the row NAME ("Never mind" too): a
 * row reached by name, not by a count of presses that a hidden pick throws off (world_door_remix: Curtain call
 * hidden on one build, so three downs landed on Never mind) */
int portMsgWaiting(int* sel, int* numSel, const char** tag); /* driver/msgdrv.c */
int portWorldHostRowIs(const char* want) {
    int sel = 0, num = 0, pick;
    const char* tag = NULL;
    if (portMsgWaiting(&sel, &num, &tag) != 2 || tag == NULL || sCur < 0 || sel < 0) {
        return 0;
    }
    if (strcmp(tag, "pc_we_hiderows") == 0 && sel < sHideCount) { /* (the "Hide..." list's rows too) */
        pick = sHidePick[sel];
    } else if (strcmp(tag, "pc_we_rows") == 0 && sel < sRowCount) {
        pick = sRowPick[sel];
    } else {
        return 0;
    }
    return strcmp(pick == ROW_HIDE ? "Hide..." : pick < 0 ? "Never mind" : kEntrances[sCur].picks[pick].label,
                  want) == 0;
}

/* in: the row chosen; out: 0 nothing (Never mind), 1 done (the form asked for), 2 a question to ask, 4 "Hide...":
 * its list to show */
USER_FUNC(evt_we_pick) {
    EvtWord* args = event->args;
    const int row = evtGetValue(event, args[0]);
    const char* line;
    const char* const* rows;
    int k;
    (void)isFirstCall;
    sPick = -1;
    sPage = 0;
    sStep = 0;
    sV2 = 0;
    if (row >= 0 && row < sRowCount && sRowPick[row] == ROW_HIDE && sCur >= 0) {
        setHide(sCur);
        evtSetValue(event, args[1], 4);
        return EVT_RETURN_DONE;
    }
    if (row < 0 || row >= sRowCount || sRowPick[row] < 0 || sCur < 0) {
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    k = kEntrances[sCur].picks[sRowPick[row]].start;
    if (k == S_FORM || question(k, &line, &rows) == 0) {
        requestForm(sCur, sRowPick[row]);
        evtSetValue(event, args[1], 1);
    } else {
        sPick = sRowPick[row];
        setQuestion(k);
        evtSetValue(event, args[1], 2);
    }
    return EVT_RETURN_DONE;
}

/* in: the question's row; out: 0 nothing, 1 done (a start or the form asked for), 3 the page turned (ask again) */
USER_FUNC(evt_we_answer) {
    EvtWord* args = event->args;
    const int row = evtGetValue(event, args[0]);
    const char* line;
    const char* const* rows;
    int k, n;
    (void)isFirstCall;
    if (sCur < 0 || sPick < 0) {
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    k = kEntrances[sCur].picks[sPick].start;
    n = question(k, &line, &rows);
    if (k == S_CHAPTER && row == 4) {
        sPage ^= 1;
        setQuestion(k);
        evtSetValue(event, args[1], 3);
    } else if (k == S_RUSH && portModeV2On() && sStep < 3 && row >= 0 && row < n) {
        /* (Boss modes 2.0: the loadout, the kit, the rest asked; the next question) */
        if (sStep == 0) {
            sLoadout = row;
        } else if (sStep == 1) {
            sKit = row;
        } else {
            sRest = row;
        }
        sStep++;
        setQuestion(k);
        evtSetValue(event, args[1], 3);
    } else if (k == S_RUSH && sStep == 3 && row >= 0 && row < n) {
        sV2 = 1;
        sTwists = row;
        requestStart(sCur, sPick, sLoadout);
        evtSetValue(event, args[1], 1);
    } else if (row >= 0 && row < n) {
        requestStart(sCur, sPick,
                     k == S_CHAPTER                 ? sPage * 4 + row + 1
                     : k == S_CAREER && n == 1      ? 1
                     : k == S_RAID && !portRaidV2On() ? row + 1 /* (Play here alone) */
                                                      : row);
        evtSetValue(event, args[1], 1);
    } else if (row == n) {
        requestForm(sCur, sPick);
        evtSetValue(event, args[1], 1);
    } else {
        evtSetValue(event, args[1], 0);
    }
    return EVT_RETURN_DONE;
}

/* in: the "Hide..." list's row; out: 0 nothing (Never mind), 5 hidden (said in the game's window). The mode's own
 * on/off, off: the key the Modes shown checklist sets (portModeShownSet). The pick leaves this host's rows, and the
 * host itself once none is left (frameHook: wanted) */
USER_FUNC(evt_we_hide) {
    EvtWord* args = event->args;
    const int row = evtGetValue(event, args[0]);
    const char* mode;
    char text[256];
    (void)isFirstCall;
    if (sCur < 0 || row < 0 || row >= sHideCount || sHidePick[row] < 0 ||
        (mode = pickMode(&kEntrances[sCur].picks[sHidePick[row]])) == NULL ||
        !portModeShownSet(mode, 0, hostName(sCur))) {
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    snprintf(text, sizeof(text), "%s<k>", tx("Hidden. Turn it back on in the Start menu: Modes, then Shown."));
    setLaidOut("pc_we_hid", text, 0, "");
    evtSetValue(event, args[1], 5);
    return EVT_RETURN_DONE;
}

/* (the counter's balloon tail, set before each print as gor_irai.c's clerk does) */
#define TOGE                                       \
    IF_INT_EQUAL(LW(4), 1)                         \
        CALL(evt_msg_toge, 2, 150, 12, -156)       \
    END_IF

static EVT_BEGIN(talk_common)
    CALL(evt_we_texts, LW(1), LW(2), LW(4))
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_npc_stop_for_event)
        CALL(evt_mario_key_onoff, 0)
        CALL(evt_mario_normalize)
    END_IF
    TOGE
    CALL(evt_msg_print, 0, STRING("pc_we_line"), 0, LW(2))
    CALL(evt_msg_select, 0, STRING("pc_we_rows"))
    CALL(evt_msg_continue)
    CALL(evt_we_pick, LW(0), LW(3))
    IF_INT_EQUAL(LW(3), 2)
        LABEL(1)
        TOGE
        CALL(evt_msg_print, 0, STRING("pc_we_ask"), 0, LW(2))
        CALL(evt_msg_select, 0, STRING("pc_we_q"))
        CALL(evt_msg_continue)
        CALL(evt_we_answer, LW(0), LW(3))
        IF_INT_EQUAL(LW(3), 3)
            GOTO(1)
        END_IF
    END_IF
    IF_INT_EQUAL(LW(3), 4)
        TOGE
        CALL(evt_msg_print, 0, STRING("pc_we_hideask"), 0, LW(2))
        CALL(evt_msg_select, 0, STRING("pc_we_hiderows"))
        CALL(evt_msg_continue)
        CALL(evt_we_hide, LW(0), LW(3))
        IF_INT_EQUAL(LW(3), 5)
            TOGE
            CALL(evt_msg_print, 0, STRING("pc_we_hid"), 0, LW(2))
        END_IF
    END_IF
    IF_INT_EQUAL(LW(3), 1)
        IF_INT_EQUAL(LW(1), 0)
            TOGE
            CALL(evt_msg_print, 0, STRING("pc_we_go"), 0, LW(2))
        END_IF
    END_IF
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_mario_key_onoff, 1)
        CALL(evt_npc_start_for_event)
    END_IF
    RETURN
EVT_END()

#define TALK(n)                    \
    static EVT_BEGIN(talk_##n)     \
        CALL(evt_we_begin, n)      \
        CALL_CHILD(talk_common)    \
        RETURN                     \
    EVT_END()
TALK(0)
TALK(1)
TALK(2)
TALK(3)
TALK(4)
TALK(5)
TALK(6)
TALK(7)
TALK(8)
TALK(9)
TALK(10)
static EvtWord* const kTalk[] = {talk_0, talk_1, talk_2, talk_3, talk_4, talk_5,
                                 talk_6, talk_7, talk_8, talk_9, talk_10};

/* --- the game's own hosts: the offer after their own talk ------------------------------------------------------- */

/* Frankly at a step of the story (the Door's: he stands at (-140, -225) to see Mario off; the chapter 6 visit's
   letterbox and timer): his talk is the story's, so no offer after it */
static int franklyQuiet(const EventEntry* event) {
    const NpcEntry* n = event->ownerNPC;
    return swByteGet(0) == STORY_STG6_71_FRANKLYS_HOUSE || n == NULL || n->position.z > -240.0f;
}

/* in: the entrance; out: 1 its offer is on now (a pick of it on, the setting, its story point, its room) */
USER_FUNC(evt_we_host) {
    EvtWord* args = event->args;
    const int e = evtGetValue(event, args[0]);
    int on;
    (void)isFirstCall;
    on = e >= 0 && e < ENTRANCES && isGame(e) && gp != NULL && strcmp(gp->currentMapName, kEntrances[e].map) == 0 &&
         wanted(e) && !(strcmp(kEntrances[e].id, "pc_we_frankly") == 0 && franklyQuiet(event));
    if (e >= 0 && e < ENTRANCES) {
        printf("[world] %s in %s: the game's own host, its talk over: %s\n", kEntrances[e].id, kEntrances[e].map,
               on ? "the offer" : "no offer");
        fflush(stdout);
    }
    evtSetValue(event, args[1], on);
    return EVT_RETURN_DONE;
}

#define GAME_HOST(name, n)                    \
    EVT_BEGIN(portWorldHost##name)            \
        CALL(evt_we_host, n, LW(15))          \
        IF_INT_EQUAL(LW(15), 1)               \
            CALL(evt_we_begin, n)             \
            CALL_CHILD(talk_common)           \
        END_IF                                \
        RETURN                                \
    EVT_END()
GAME_HOST(StallSeller, 0)
GAME_HOST(Merlon, 1)
GAME_HOST(Clerk, 3)
GAME_HOST(Frankly, 4)
GAME_HOST(GlitzFan, 8)
#define QUIZ 9 /* pc_we_quiz's place in kEntrances */

/* the quiz Thwomp: a case event of its own (A in front of the moved statue), Mario held for it as the game's own
   quiz holds him; nothing happens while no pick of it is on */
EVT_BEGIN(portWorldHostQuiz)
    CALL(evt_we_host, QUIZ, LW(15))
    IF_INT_EQUAL(LW(15), 1)
        CALL(evt_mario_key_onoff, 0)
        CALL(evt_we_begin, QUIZ)
        CALL_CHILD(talk_common)
        CALL(evt_mario_key_onoff, 1)
    END_IF
    RETURN
EVT_END()

/* the quiz won (hei_07's init turns a_sekizou_2 on): A in front of the moved statue asks the quiz Thwomp, its "!"
   shown, registered and taken away as quiz night goes on and off (frameHook; the talk itself asks again) */
static s32 sQuizCase = -1;
static CaseSetup sQuizSetup;

static void quizCase(int on) {
    if (on && sQuizCase < 0) {
        memset(&sQuizSetup, 0, sizeof(sQuizSetup));
        sQuizSetup.conditionId = CASE_COND_FRONT_A | CASE_COND_FLAG_BALLOON;
        sQuizSetup.hitObjName = "a_sekizou_2";
        sQuizSetup.evtCode = portWorldHostQuiz;
        sQuizCase = caseEntry(&sQuizSetup);
    } else if (!on && sQuizCase >= 0) {
        caseDelete(sQuizCase);
        sQuizCase = -1;
    }
}

/* --- placing them ------------------------------------------------------------------------------------------- */

static NpcSetupInfo sSetup[ENTRANCES][2];

/* LW(0) the name, LW(1) the model, LW(2) the tribe, LW(3)-LW(5) the place, LW(6) the setup, LW(7) the
 * animation, LW(8) the facing */
static EVT_BEGIN(npc_spawn)
    CALL(evt_npc_entry, LW(0), LW(1))
    CALL(evt_npc_set_tribe, LW(0), LW(2))
    CALL(evt_npc_set_position, LW(0), LW(3), LW(4), LW(5))
    CALL(evt_npc_set_ry, LW(0), LW(8))
    CALL(evt_npc_setup, LW(6))
    CALL(evt_npc_set_anim, LW(0), LW(7))
    RETURN
EVT_END()

/* the Glitz Pit clerk stands behind a bench: from its south side Mario's talk reach fell short of him, so it gets
 * CLERK_TALK_EXTRA more reach (port/world_npc_clear.h: the reach a width of 60 gave). Its body stays a Toad's, the
 * tribe's 30 (playtest 4, "This toad hitbox is too big": the width of 60 that gave the reach was also the cylinder
 * Mario bumped into, empty air around it); portWorldNpcAuditFrame still narrows any reach that meets the story's A */
#define CLERK_TALK_EXTRA 15.0f

/* LW(0) the name, LW(1)-LW(3) the place, LW(4) its reading */
static EVT_BEGIN(sign_spawn)
    CALL(evt_mobj_signboard, LW(0), LW(1), LW(2), LW(3), LW(4), 0)
    RETURN
EVT_END()

static float floorGap(float x, float y, float z) {
    HitCheckQuery q;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + 30.0f, z};
    q.targetDir = (Vec){0.0f, -1.0f, 0.0f};
    q.targetDistance = 300.0f;
    return hitCheckVecFilter(&q, NULL) != NULL ? q.hitPos.y - y : 9999.0f;
}

/* a wall along (dx, dz) from (x, y + 20, z) within d */
static int wallWithin(float x, float y, float z, float dx, float dz, float d) {
    HitCheckQuery q;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + 20.0f, z};
    q.targetDir = (Vec){dx, 0.0f, dz};
    q.targetDistance = d;
    return hitCheckVecFilter(&q, NULL) != NULL;
}

/* the nearest other NPC's distance on the ground (9999 none) */
static float nearestNpc(float x, float z, const char* self) {
    NpcWork* w = npcGetWorkPtr();
    float best = 9999.0f;
    int i;
    for (i = 0; w != NULL && i < w->total; i++) {
        const NpcEntry* n = &w->entries[i];
        float d;
        if (!(n->flags & 1) || (self != NULL && strcmp(n->description, self) == 0) || n->position.y < -500.0f) {
            continue;
        }
        d = hypotf(n->position.x - x, n->position.z - z);
        best = d < best ? d : best;
    }
    return best;
}

/* --- blocks nothing (playtest1 11-23: two signs stood on gor_01's walk, one before a door) ----------------------- */

/* the spot passes port/world_npc_clear.h's check (no way out, door or counter, person, block or item near: the
 * same for every person of ours placed in the story's rooms) */
static int blocksAt(float x, float y, float z, const char* self, char* what, size_t size, float* dist) {
    return portWorldSpotBlocks(x, y, z, self, what, size, dist);
}

/* a sign stands flat on a wall: one within 50 behind it (its back: -z at ry 0) */
static int signOnWall(const Entrance* en) {
    const float a = (float)en->ry * 3.14159265f / 180.0f;
    return wallWithin((float)en->x, (float)en->y, (float)en->z, -sinf(a), -cosf(a), 50.0f);
}

/* the spot passes: the floor there, it blocks nothing, a sign on its wall */
static int spotOk(int e) {
    const Entrance* en = &kEntrances[e];
    const float gap = floorGap((float)en->x, (float)en->y, (float)en->z);
    char what[96];
    float d;
    if (fabsf(gap) > 12.0f) {
        printf("[world] %s in %s: no floor at (%d, %d, %d) (%.0f off), not placed\n", en->id, en->map, en->x, en->y,
               en->z, gap);
        return 0;
    }
    if (blocksAt((float)en->x, (float)en->y, (float)en->z, en->id, what, sizeof(what), &d)) {
        printf("[world] %s in %s: blocks %s (%.0f away) at (%d, %d, %d), not placed\n", en->id, en->map, what, d,
               en->x, en->y, en->z);
        return 0;
    }
    if (en->model == NULL && !signOnWall(en)) {
        printf("[world] %s in %s: no wall behind the sign at (%d, %d, %d), not placed\n", en->id, en->map, en->x,
               en->y, en->z);
        return 0;
    }
    printf("[world] %s in %s: clear (nearest thing %.0f away)\n", en->id, en->map, d);
    return 1;
}

static void spawn(int e) {
    const Entrance* en = &kEntrances[e];
    EventEntry* ev;
    if (en->model != NULL) {
        if (npcNameToPtr_NoAssert(en->id) != NULL) {
            return;
        }
        sSetup[e][0].name = en->id;
        sSetup[e][0].flags = NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM;
        sSetup[e][0].talkEvent = kTalk[e];
        portNpcSetTalkExtra(en->id, strcmp(en->id, "pc_we_clerk") == 0 ? CLERK_TALK_EXTRA : 0.0f);
        ev = evtEntry(npc_spawn, 10, 0);
        if (ev == NULL) {
            return;
        }
        ev->lwData[0] = (EvtWord)en->id;
        ev->lwData[1] = (EvtWord)en->model;
        ev->lwData[2] = (EvtWord)en->tribe;
        ev->lwData[3] = (EvtWord)en->x;
        ev->lwData[4] = (EvtWord)en->y;
        ev->lwData[5] = (EvtWord)en->z;
        ev->lwData[6] = (EvtWord)sSetup[e];
        ev->lwData[7] = (EvtWord)en->anim;
        ev->lwData[8] = (EvtWord)en->ry;
    } else {
        if (mobjNameToPtrNoAssert(en->id) != NULL) {
            return;
        }
        ev = evtEntry(sign_spawn, 10, 0);
        if (ev == NULL) {
            return;
        }
        ev->lwData[0] = (EvtWord)en->id;
        ev->lwData[1] = (EvtWord)en->x;
        ev->lwData[2] = (EvtWord)en->y;
        ev->lwData[3] = (EvtWord)en->z;
        ev->lwData[4] = (EvtWord)kTalk[e];
    }
    printf("[world] %s in %s: placed at (%d, %d, %d)\n", en->id, en->map, en->x, en->y, en->z);
    fflush(stdout);
}

static void unspawn(int e) {
    const Entrance* en = &kEntrances[e];
    if (en->model != NULL) {
        NpcEntry* n = npcNameToPtr_NoAssert(en->id);
        if (n != NULL) {
            npcDeleteGroup(n);
        }
    } else if (mobjNameToPtrNoAssert(en->id) != NULL) {
        mobjDelete(en->id);
    }
    printf("[world] %s taken away in %s\n", en->id, en->map);
    fflush(stdout);
}

/* $TTYD_WORLD_SCAN: the free spots by a wall in this room, on a 25-unit grid at Mario's floor's height: floor
 * there and 60 in front, a wall within 40 behind, none within 80 in front, nobody within 60 */
static void scan(void) {
    static const float kDir[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}}; /* the wall: north, east, south, west */
    static const char* kName[4] = {"N", "E", "S", "W"};
    MarioWork* m = marioGetPtr();
    const float y = m != NULL ? m->position.y : 0.0f;
    /* (only the spots Mario can walk to from where he stands: a flood over the grid, a step taken where the floor
     * goes on level and no wall or shut door is in the way, so the houses' insides are left out) */
    enum { W = 73, H = 57 }; /* x -900..900, z -700..700 */
    static unsigned char reach[H][W];
    static short queue[W * H][2];
    int head = 0, tail = 0, x, z, d, n = 0;
    printf("[world] scan %s at y %.0f (Mario at %.0f, %.0f)\n", gp->currentMapName, y,
           m != NULL ? m->position.x : 0.0f, m != NULL ? m->position.z : 0.0f);
    memset(reach, 0, sizeof(reach));
    if (m != NULL) {
        const int sx = (int)lroundf((m->position.x + 900.0f) / 25.0f), sz = (int)lroundf((m->position.z + 700.0f) / 25.0f);
        if (sx >= 0 && sx < W && sz >= 0 && sz < H) {
            reach[sz][sx] = 1;
            queue[tail][0] = (short)sx;
            queue[tail++][1] = (short)sz;
        }
    }
    while (head < tail) {
        const int cx = queue[head][0], cz = queue[head++][1];
        for (d = 0; d < 4; d++) {
            const int nx = cx + (int)kDir[d][0], nz = cz + (int)kDir[d][1];
            const float wx = cx * 25.0f - 900.0f, wz = cz * 25.0f - 700.0f;
            if (nx < 0 || nx >= W || nz < 0 || nz >= H || reach[nz][nx] ||
                fabsf(floorGap(nx * 25.0f - 900.0f, y, nz * 25.0f - 700.0f)) > 10.0f ||
                wallWithin(wx, y, wz, kDir[d][0], kDir[d][1], 25.0f)) {
                continue;
            }
            reach[nz][nx] = 1;
            queue[tail][0] = (short)nx;
            queue[tail++][1] = (short)nz;
        }
    }
    printf("[world] scan %s: %d cells reachable\n", gp->currentMapName, tail);
    for (z = -700; z <= 700; z += 25) {
        for (x = -900; x <= 900; x += 25) {
            char what[96];
            float clear;
            if (!reach[(z + 700) / 25][(x + 900) / 25] || fabsf(floorGap((float)x, y, (float)z)) > 3.0f ||
                nearestNpc((float)x, (float)z, NULL) < 60.0f ||
                blocksAt((float)x, y, (float)z, NULL, what, sizeof(what), &clear)) {
                continue; /* (blocksAt: only the spots a host may take, clear of the ways out, doors and people) */
            }
            for (d = 0; d < 4; d++) {
                const float bx = kDir[d][0], bz = kDir[d][1];
                if (wallWithin((float)x, y, (float)z, bx, bz, 40.0f) &&
                    !wallWithin((float)x, y, (float)z, -bx, -bz, 80.0f) &&
                    fabsf(floorGap(x - bx * 60.0f, y, z - bz * 60.0f)) <= 3.0f) {
                    printf("[world] free %d %d wall %s clear %.0f\n", x, z, kName[d], clear);
                    n++;
                    break;
                }
            }
        }
    }
    printf("[world] scan %s: %d spots\n", gp->currentMapName, n);
    fflush(stdout);
}

static char sMap[16];

/* --- the start, once the talk is over ------------------------------------------------------------------------- */

static const char* sSaid; /* a start that is a choice made (Remix's preset): what the host says of it (English) */

/* Remix's preset (remix2.cpp's own row: the same refusals), saved */
static int remixPreset(int answer, const char** why) {
    static const char* const kSaid[] = {"From now on, the story's fights are remixed.",
                                        "From now on, the story's fights are Master Quest's.",
                                        "From now on, the story's fights are as the game made them."};
    if (answer < 0 || answer > 2) {
        *why = "Not now.";
        return 0;
    }
    if (portReplayActive()) {
        *why = "Not during online play or a replay.";
        return 0;
    }
    if ((*why = portSettingWhyLocked(portSettingsFind("remix2_fights"))) != NULL) {
        return 0;
    }
    portRemix2SetPreset(kRemixPreset[answer]);
    portSettingsSave();
    sSaid = kSaid[answer];
    printf("[world] Remix's preset: %d\n", kRemixPreset[answer]);
    return 1;
}

/* the start asked for, made now (Mario free): 0 and why when the mode can't start now */
static int startNow(int k, int arg, const char** why) {
    switch (k) {
    case S_RUSH:
        if (sV2 && portModeV2On()) {
            portModeV2Set(sKit, sRest, sTwists); /* (Boss modes 2.0: the answers, as the form's rows set them) */
            printf("[world] the boss rush's kit %d, rest %d, twists %d\n", sKit, sRest, sTwists);
        }
        return portModeStart(PORT_MODE_BOSS_RUSH, arg, why);
    case S_VERSUS: return portVersusStart(why);
    case S_EXHIB: return portExhibitionGauntletStart(why);
    case S_REMIX: return remixPreset(arg, why);
    case S_RAID:
        if (arg == 0) {
            return portRaidLobbyQuick(0, why); /* (none open: the player's own lobby opens) */
        }
        return portRaidStart(why);
    case S_ENDLESS: return portModeStart(PORT_MODE_ENDLESS_PIT, arg, why);
    case S_RUSH2: return portModeStartRemix(arg + 1, arg == 0 ? PORT_LOADOUT_MID : PORT_LOADOUT_LATE, why);
    case S_ROGUE: return arg == 0 ? portRogueStartDaily(why) : portRogueStart(why);
    case S_PIT1000: return portPit1000Start(why);
    case S_TOWER: return portTowerStart(why);
    case S_CHAPTER: return portChapterStart(arg, why);
    case S_TROPHY: return portTrophyRoomVisit(why);
    case S_CAREER: return portGlitzCareerStart(arg, why);
    case S_QUIZ: return portQuizStart(why);
    case S_PUZZLE: return portPuzzleStart(portPuzzleDaily(), 1, why);
    default: *why = "Not now."; return 0;
    }
}

/* the mode couldn't start: its reason said in the game's window */
static EVT_BEGIN(why_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_msg_print, 0, STRING("pc_we_why"), 0, 0)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

USER_FUNC(evt_we_led) {
    (void)event;
    (void)isFirstCall;
    sLeading = 2;
    return EVT_RETURN_DONE;
}

/* the walk to the start's door (LW(0), LW(1)): Mario's own steps, then the mode's own fade */
static EVT_BEGIN(lead_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_mario_mov_pos, LW(0), LW(1), 900)
    WAIT_FRAMES(10)
    CALL(evt_mario_key_onoff, 1)
    CALL(evt_we_led)
    RETURN
EVT_END()

static void startFrame(void) {
    static int sSettle; /* free frames before the start */
    const Entrance* en;
    const char* why = NULL;
    if (sStartKind < 0) {
        sSettle = 0;
        return;
    }
    en = &kEntrances[sStartEntrance];
    if (strcmp(en->map, sMap) != 0) {
        sStartKind = -1; /* (left the room meanwhile) */
        sLeading = 0;
        return;
    }
    if (sLeading == 0 && (en->leadX != 0 || en->leadZ != 0)) {
        EventEntry* ev = evtEntry(lead_evt, 10, 0);
        if (ev != NULL) {
            ev->lwData[0] = (EvtWord)en->leadX;
            ev->lwData[1] = (EvtWord)en->leadZ;
            sLeading = 1;
            printf("[world] %s: Mario led to (%d, %d)\n", en->id, en->leadX, en->leadZ);
            fflush(stdout);
            return;
        }
    }
    if (sLeading == 1) {
        return; /* (still walking) */
    }
    if (indoors()) { /* (a start asked indoors: held until Mario steps outside, requestStart) */
        static int sTold;
        if (sTold != sStartEntrance + 1) {
            printf("[world] %s: starts once Mario steps outside\n", en->id);
            fflush(stdout);
            sTold = sStartEntrance + 1;
        }
        sSettle = 0;
        return;
    }
    if (++sSettle < 20) {
        return; /* (the talk's window gone for good first: the quiz show draws over a field with none) */
    }
    sSettle = 0;
    {
        const int k = sStartKind, arg = sStartArg;
        sStartKind = -1;
        sLeading = 0;
        sSaid = NULL;
        if (startNow(k, arg, &why)) {
            printf("[world] %s: the mode started\n", en->id);
            if (sSaid != NULL) { /* (a choice made, not a mode: said in the game's window) */
                char text[256];
                snprintf(text, sizeof(text), "%s<k>", tx(sSaid));
                setLaidOut("pc_we_why", text, 0, "");
                evtEntry(why_evt, 10, 0);
            }
        } else {
            char text[256];
            snprintf(text, sizeof(text), "%s<k>", tx(why != NULL ? why : "Not now."));
            setLaidOut("pc_we_why", text, 0, "");
            evtEntry(why_evt, 10, 0);
            printf("[world] %s: not started: %s\n", en->id, why != NULL ? why : "?");
        }
        fflush(stdout);
    }
}

static int sPlaced[ENTRANCES]; /* placed in this visit */
static int sScanned;

static void frameHook(void) {
    int e, any = 0;
    if (sWantHeld && sWant != NULL && gp != NULL && strcmp(sMap, gp->currentMapName) != 0) {
        sWantHeld = 0; /* (left the room some other way: the request lapses as ever) */
    }
    if (sWantHeld && sWant != NULL && indoors()) {
        sWantFrames = 300; /* (held until Mario is out of the house) */
    } else if (sWantFrames > 0 && --sWantFrames == 0) {
        sWant = NULL;
        printf("[world] the request lapsed\n");
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return;
    }
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        memset(sPlaced, 0, sizeof(sPlaced));
        sScanned = 0;
        sQuizCase = -1; /* (the room's cases went with the room) */
    }
    if (seqCheckSeq() || marioStGetSystemLevel() != 0 || !marioChkCtrl()) {
        return; /* (the room's scenes first: hosts come once Mario has the controls) */
    }
    startFrame();
    if (!sScanned && getenv("TTYD_WORLD_SCAN") != NULL) {
        sScanned = 1;
        scan();
    }
    for (e = 0; e < ENTRANCES; e++) {
        if (strcmp(kEntrances[e].map, sMap) != 0) {
            continue;
        }
        any = 1;
        if (isGame(e)) { /* (nothing to place: the game's own, its offer asked for at the end of its talk) */
            const int w = wanted(e);
            if (w != (sPlaced[e] == 1)) {
                printf("[world] %s in %s: the game's own host, its offer %s\n", kEntrances[e].id, sMap,
                       w ? "on" : "off");
                fflush(stdout);
            }
            sPlaced[e] = w;
            if (e == QUIZ) {
                quizCase(w);
            }
            continue;
        }
        if (sPlaced[e] == 1 && !wanted(e)) {
            if (e == sCur && sTalkId >= 0 && evtCheckID(sTalkId)) {
                continue; /* (hidden from its own talk: taken away once the talk is over, or a sign's reading
                             ended with it and Mario's keys stayed off) */
            }
            unspawn(e); /* (the setting turned off, or online began) */
            sPlaced[e] = 3; /* (3: taken away, its spot passed in this visit) */
        } else if ((sPlaced[e] == 0 || sPlaced[e] == 3) && wanted(e)) {
            /* (2: the spot failed, said once. Back in the same visit it stands where it passed: tou_02's fans
               crowd round Mario, so a setting turned on beside the clerk found a fan in his spot, not placed) */
            sPlaced[e] = sPlaced[e] == 3 || spotOk(e) ? 1 : 2;
            if (sPlaced[e] == 1) {
                spawn(e);
            }
        }
    }
    (void)any;
    {
        static int sTold;
        const char* talk = getenv("TTYD_WORLD_TALK");
        if (talk != NULL && !sTold) {
            for (e = 0; e < ENTRANCES; e++) {
                int which[PICKS];
                if (strcmp(kEntrances[e].id, talk) == 0 && sPlaced[e] == 1 && picksOn(e, which) > 0) {
                    sTold = 1;
                    requestForm(e, which[0]);
                }
            }
        }
    }
}

void portWorldEntrancesInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    /* (the game's hosts' scripts name their entrance by its place in kEntrances: GAME_HOST, portWorldHostQuiz) */
    if (!isGame(0) || strcmp(kEntrances[0].id, "pc_we_bill") != 0 || !isGame(8) ||
        strcmp(kEntrances[8].id, "pc_we_raid") != 0 ||
        !isGame(1) || strcmp(kEntrances[1].id, "pc_we_merlon") != 0 || !isGame(3) ||
        strcmp(kEntrances[3].id, "pc_we_notices") != 0 || !isGame(4) || strcmp(kEntrances[4].id, "pc_we_frankly") != 0 ||
        !isGame(QUIZ) || strcmp(kEntrances[QUIZ].id, "pc_we_quiz") != 0) {
        printf("[world] error: the game's hosts' entrances moved in kEntrances\n");
    }
    {
        /* tests: $TTYD_WORLD_AT=<id>:<x>,<y>,<z>[;...] a placed host stands there instead (a spot tried out, its
           checks and its still, before it goes in the table) */
        const char* at = getenv("TTYD_WORLD_AT");
        while (at != NULL && *at) {
            char id[32];
            int x, y, z, e;
            if (sscanf(at, "%31[^:]:%d,%d,%d", id, &x, &y, &z) == 4) {
                for (e = 0; e < ENTRANCES; e++) {
                    if (strcmp(kEntrances[e].id, id) == 0 && !isGame(e)) {
                        kEntrances[e].x = x;
                        kEntrances[e].y = y;
                        kEntrances[e].z = z;
                        printf("[world] %s moved to (%d, %d, %d) ($TTYD_WORLD_AT)\n", id, x, y, z);
                    }
                }
            }
            at = strchr(at, ';') != NULL ? strchr(at, ';') + 1 : NULL;
        }
    }
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
