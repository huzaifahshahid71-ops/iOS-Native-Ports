/* The screening room's place in the world (port/include/port/screening.h): its map, the projectionist and his
 * programme, the trophy room's usher, the curtains over the picture and the leave key. The screenings themselves
 * (the file kept and put back, the trip, the end) are port/src/common/screening_pc.c's.
 *
 * The room is a map of the host's own, "tik_t1", reading the files of the room west of the Thousand-Year Door
 * (tik_06: its walls and its three pipes, none of them a way anywhere here) with a script of its own
 * (portModsAddHostMap, as the trophy room's tik_t0), so nothing of the game's tik_06 runs: no Trouble, no signs,
 * no Star Piece, no way down to the Pit. Its east way leads back: to the trophy room (its usher showed Mario in),
 * or to where the visit began, Mario where he stood (as the trophy room's ways). */
#include "port/screening.h"
#include "port/discover.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/modes.h"
#include "port/playbill.h"
#include "port/playmodes.h"
#include "port/postgame.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/special_places.h"
#include "port/statesync.h"
#include "port/theatre_frame.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/world_npc_clear.h"
#ifdef PORT_TOUCH_OVERLAY
#include "port/touch_overlay.h" /* portTouchPlayerOne: the leave key's words on a touch screen */
#endif
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_bero.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "pmario_sound.h"
#include "system.h"
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define ROOM PORT_SCREENING_MAP
#define TROPHY_MAP "tik_t0"
#define TOAD "\x83\x4C\x83\x6D\x83\x73\x83\x49" /* キノピオ */
#define PROJ "pc_sc_proj"   /* the projectionist (tik_t1) */
#define USHER "pc_sc_usher" /* the trophy room's usher (tik_t0) */
#define PAGE 5 /* the programme's cards on a page (with More..., Never mind: seven rows, as the hosts' longest) */

/* --- texts: UTF-8 for portModsSetMessage; the JP release's own Japanese (as world_entrances_aurora.c's) --- */

static int jp(void) {
    return PORT_GAME_ID[3] == 'J';
}

static const char* tx(const char* english) {
    return jp() ? portTrGameNoPlayAs(english) : portTrNoPlayAs(english);
}

/* a speech: laid out for the game's window (the JP release's text is laid out by hand), end its last tag */
static void setLine(const char* tag, const char* text, const char* end) {
    char out[1024];
    snprintf(out, sizeof(out), "%s%s", jp() ? text : portGameLayout(text, 30, 3), end);
    portModsSetMessage(tag, out);
}

/* the game's choice window: rows (UTF-8, already the language's), the last one B's */
static void setSelect(const char* tag, char rows[][96], int n) {
    static char sText[2][1024];
    static int sWhich;
    char* text = sText[sWhich ^= 1];
    int i, widest = 0, at;
    for (i = 0; i < n; i++) {
        const int w = (int)portModsMessageWidth(rows[i]);
        widest = w > widest ? w : widest;
    }
    /* (its top 999: msgdrv's portSelectPlace puts it clear of the speaker's bubble) */
    at = snprintf(text, sizeof(sText[0]), "<select 0 %d %d 999>", n - 1, widest + 110 > 620 ? 620 : widest + 110);
    for (i = 0; i < n && at < (int)sizeof(sText[0]); i++) {
        at += snprintf(text + at, sizeof(sText[0]) - (size_t)at, "\n%s", rows[i]);
    }
    portModsSetMessage(tag, text);
}

/* --- the programme ------------------------------------------------------------------------------------------- */

static const char* const kChapterName[PORT_SCREENING_CHAPTERS] = {
    "Prologue", "Chapter 1", "Chapter 2", "Chapter 3", "Chapter 4", "Chapter 5", "Chapter 6", "Chapter 7",
    "Chapter 8",
};

#define ROW_MORE -2
#define ROW_NEVER -1
static int sCards[PORT_SCREENING_CHAPTERS]; /* the chapters with a scene this file has seen */
static int sCardCount, sCardPage;
static int sCardRow[PAGE + 2];  /* the cards' rows: a chapter, ROW_MORE or ROW_NEVER */
static int sCardRows;
static int sChapter = -1;        /* the card picked */
static int sSceneRow[PAGE + 2];  /* its scenes' rows: a scene, ROW_MORE or ROW_NEVER */
static int sSceneRows, sScenePage;

static void cardsFind(void) {
    int c;
    sCardCount = 0;
    for (c = 0; c < PORT_SCREENING_CHAPTERS; c++) {
        if (portScreeningChapterCount(c, NULL) > 0) {
            sCards[sCardCount++] = c;
        }
    }
}

/* the cards' choice: a page of them (more than seven: two pages), each "Chapter 2 (1/3)": watched of seen */
static void setCards(void) {
    char rows[PAGE + 2][96];
    const int paged = sCardCount > PAGE + 1;
    const int from = paged ? sCardPage * PAGE : 0;
    const int to = paged ? (from + PAGE < sCardCount ? from + PAGE : sCardCount) : sCardCount;
    int i, n = 0;
    for (i = from; i < to; i++) {
        int watched = 0;
        const int seen = portScreeningChapterCount(sCards[i], &watched);
        snprintf(rows[n], sizeof(rows[n]), "%s (%d/%d)", tx(kChapterName[sCards[i]]), watched, seen);
        sCardRow[n++] = sCards[i];
    }
    if (paged) {
        snprintf(rows[n], sizeof(rows[n]), "%s", tx(sCardPage == 0 ? "Later chapters..." : "Earlier chapters..."));
        sCardRow[n++] = ROW_MORE;
    }
    snprintf(rows[n], sizeof(rows[n]), "%s", tx("Never mind"));
    sCardRow[n++] = ROW_NEVER;
    sCardRows = n;
    setSelect("pc_sc_cards", rows, n);
}

/* the card's scenes, in story order (only the ones this file has seen): more than six, pages of five with "More
 * scenes..." going round them */
static void setScenes(int chapter) {
    char rows[PAGE + 2][96];
    char line[256];
    int i, k = 0, n = 0, watched = 0, pages;
    const int seen = portScreeningChapterCount(chapter, &watched);
    const int paged = seen > PAGE + 1;
    pages = paged ? (seen + PAGE - 1) / PAGE : 1;
    if (sScenePage >= pages) {
        sScenePage = 0;
    }
    for (i = 0; i < portScreeningCount() && n < PAGE + 1; i++) {
        if (portScreeningChapter(i) == chapter && portScreeningSeen(i)) {
            if (!paged || (k >= sScenePage * PAGE && n < PAGE)) {
                snprintf(rows[n], sizeof(rows[n]), "%s", tx(portScreeningName(i)));
                sSceneRow[n++] = i;
            }
            k++;
        }
    }
    if (paged) {
        snprintf(rows[n], sizeof(rows[n]), "%s", tx("More scenes..."));
        sSceneRow[n++] = ROW_MORE;
    }
    snprintf(rows[n], sizeof(rows[n]), "%s", tx("Never mind"));
    sSceneRow[n++] = ROW_NEVER;
    sSceneRows = n;
    setSelect("pc_sc_scenes", rows, n);
    snprintf(line, sizeof(line), jp() ? portTrGameNoPlayAs("Which scene? You've watched %d of %d on this card.")
                                      : portTrNoPlayAs("Which scene? You've watched %d of %d on this card."),
             watched, seen);
    setLine("pc_sc_ask", line, "<o>");
}

/* out: 1 the programme has a card (its texts set), 0 nothing seen yet */
USER_FUNC(evt_sc_texts) {
    (void)isFirstCall;
    cardsFind();
    sCardPage = 0;
    sChapter = -1;
    setLine("pc_sc_line",
            tx("Welcome to the screening room! Any scene you've seen, played again on our paper stage, and your own "
               "story put back after. Which chapter's card?"),
            "<o>");
    setLine("pc_sc_which", tx("Which chapter's card?"), "<o>");
    setLine("pc_sc_empty", tx("Nothing's on the programme yet. Come back once you've seen more of the story!"), "");
    setCards();
    printf("[screening] the programme: %d cards, %d of %d scenes watched\n", sCardCount, portScreeningWatchedCount(),
           portScreeningCount());
    fflush(stdout);
    evtSetValue(event, event->args[0], sCardCount > 0);
    return EVT_RETURN_DONE;
}

/* in: the card's row; out: 0 Never mind, 1 its scenes set, 3 the page turned (ask again) */
USER_FUNC(evt_sc_card) {
    const int row = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (row < 0 || row >= sCardRows || sCardRow[row] == ROW_NEVER) {
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    }
    if (sCardRow[row] == ROW_MORE) {
        sCardPage ^= 1;
        setCards();
        evtSetValue(event, event->args[1], 3);
        return EVT_RETURN_DONE;
    }
    sChapter = sCardRow[row];
    sScenePage = 0;
    setScenes(sChapter);
    printf("[screening] card: %s\n", kChapterName[sChapter]);
    fflush(stdout);
    evtSetValue(event, event->args[1], 1);
    return EVT_RETURN_DONE;
}

/* in: the scene's row; out: 0 Never mind, 1 asked for (the curtains next), 3 the page turned (ask again), 5 refused
 * (why said) */
USER_FUNC(evt_sc_scene) {
    const int row = evtGetValue(event, event->args[0]);
    const char* why;
    char text[512];
    (void)isFirstCall;
    if (row < 0 || row >= sSceneRows || sSceneRow[row] == ROW_NEVER) {
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    }
    if (sSceneRow[row] == ROW_MORE) {
        sScenePage++;
        setScenes(sChapter);
        evtSetValue(event, event->args[1], 3);
        return EVT_RETURN_DONE;
    }
    why = portScreeningRequest(sSceneRow[row]);
    if (why == NULL) {
        setLine("pc_sc_go", tx("Lights down! Enjoy the show."), "");
        evtSetValue(event, event->args[1], 1);
        return EVT_RETURN_DONE;
    }
    snprintf(text, sizeof(text), "%s", tx(why));
    setLine("pc_sc_why", text, "");
    evtSetValue(event, event->args[1], 5);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(proj_talk)
    CALL(evt_sc_texts, LW(10))
    IF_INT_EQUAL(LW(10), 0)
        CALL(evt_msg_print, 0, STRING("pc_sc_empty"), 0, STRING(PROJ))
        RETURN
    END_IF
    CALL(evt_msg_print, 0, STRING("pc_sc_line"), 0, STRING(PROJ))
    LABEL(1)
    CALL(evt_msg_select, 0, STRING("pc_sc_cards"))
    CALL(evt_msg_continue)
    CALL(evt_sc_card, LW(0), LW(3))
    IF_INT_EQUAL(LW(3), 3)
        CALL(evt_msg_print, 0, STRING("pc_sc_which"), 0, STRING(PROJ))
        GOTO(1)
    END_IF
    IF_INT_EQUAL(LW(3), 1)
        LABEL(2)
        CALL(evt_msg_print, 0, STRING("pc_sc_ask"), 0, STRING(PROJ))
        CALL(evt_msg_select, 0, STRING("pc_sc_scenes"))
        CALL(evt_msg_continue)
        CALL(evt_sc_scene, LW(0), LW(3))
        IF_INT_EQUAL(LW(3), 3)
            GOTO(2)
        END_IF
        IF_INT_EQUAL(LW(3), 1)
            CALL(evt_msg_print, 0, STRING("pc_sc_go"), 0, STRING(PROJ))
        END_IF
        IF_INT_EQUAL(LW(3), 5)
            CALL(evt_msg_print, 0, STRING("pc_sc_why"), 0, STRING(PROJ))
        END_IF
    END_IF
    RETURN
EVT_END()

/* --- the usher, in the trophy room --------------------------------------------------------------------------- */

USER_FUNC(evt_sc_usher_texts) {
    char rows[2][96];
    (void)isFirstCall;
    (void)event;
    setLine("pc_sc_usher_line",
            tx("The screening room's through here! Any scene you've already seen, played again on a paper stage. "
               "Shall I show you in?"),
            "<o>");
    snprintf(rows[0], sizeof(rows[0]), "%s", tx("Go in"));
    snprintf(rows[1], sizeof(rows[1]), "%s", tx("Never mind"));
    setSelect("pc_sc_usher_rows", rows, 2);
    setLine("pc_sc_usher_go", tx("Right this way!"), "");
    printf("[screening] the usher: talk\n");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the row; out: 0 Never mind, 1 the visit asked for, 5 refused (why said) */
USER_FUNC(evt_sc_usher_pick) {
    const int row = evtGetValue(event, event->args[0]);
    const char* why = "";
    (void)isFirstCall;
    if (row != 0) {
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    }
    if (portScreeningRoomVisit(&why)) {
        evtSetValue(event, event->args[1], 1);
        return EVT_RETURN_DONE;
    }
    setLine("pc_sc_usher_why", tx(why), "");
    evtSetValue(event, event->args[1], 5);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(usher_talk)
    CALL(evt_sc_usher_texts)
    CALL(evt_msg_print, 0, STRING("pc_sc_usher_line"), 0, STRING(USHER))
    CALL(evt_msg_select, 0, STRING("pc_sc_usher_rows"))
    CALL(evt_msg_continue)
    CALL(evt_sc_usher_pick, LW(0), LW(3))
    IF_INT_EQUAL(LW(3), 1)
        CALL(evt_msg_print, 0, STRING("pc_sc_usher_go"), 0, STRING(USHER))
    END_IF
    IF_INT_EQUAL(LW(3), 5)
        CALL(evt_msg_print, 0, STRING("pc_sc_usher_why"), 0, STRING(USHER))
    END_IF
    RETURN
EVT_END()

/* --- the people: the usher, the projectionist, the audience ----------------------------------------------------- */

/* the audience's line, any of them */
USER_FUNC(evt_sc_hush_texts) {
    (void)isFirstCall;
    (void)event;
    setLine("pc_sc_hush", tx("Shh! The picture's about to start."), "");
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(hush_talk)
    CALL(evt_sc_hush_texts)
    CALL(evt_msg_print, 0, STRING("pc_sc_hush"), 0, STRING("me"))
    RETURN
EVT_END()

#define TOAD_GIRL "\x83\x4C\x83\x6D\x83\x73\x83\x49\x8E\x71" /* キノピオ子 */
#define SAILOR "\x90\x85\x95\x76"                            /* 水夫 */
#define SPOTS 2

/* each one's spots, in order of choice, each a place the game's own data stands someone or something on the floor
 * of that room's files (the first that the room's collision confirms is taken: the floor within 12 under it, and
 * port/world_npc_clear.h's check, no way out, door, A spot, person or block near) */
typedef struct Person {
    const char* map;
    const char* name;
    const char* model;
    const char* tribe;
    const char* anim; /* NULL: the tribe's own */
    int ry;
    EvtWord* talk;
    float spot[SPOTS][3];
} Person;

static Person kPeople[] = {
    /* the usher: the stage manager's spot in tik_05's hall (world_entrances_aurora.c DOOR_XYZ), else Frankly's
       own at the pedestal's foot in tik_05 (tik_05.c:329 kurihakase_init) */
    {TROPHY_MAP, USHER, "c_kinopio", TOAD, "KNP_S_1", 90, NULL, {{-200, 0, 300}, {-30, 23, -170}}},
    /* the projectionist: the Pit attendant's spot by tik_06's back wall (world_entrances_aurora.c PIT_XYZ), else
       Kino's (tik_06.c:236 iri_12_init) */
    {ROOM, PROJ, "c_kinopio", TOAD, "KNP_S_1", 90, NULL, {{-175, 0, -150}, {60, 0, -70}}},
    /* the audience, each where tik_06 stands one of its own (the signboards, tik_06.c:310-311; Makkino, :249),
       facing the back wall's picture */
    {ROOM, "pc_sc_aud1", "c_kokinopio", TOAD_GIRL, NULL, 270, NULL, {{-50, 0, 50}, {0, 0, 0}}},
    {ROOM, "pc_sc_aud2", "c_suifu_k", SAILOR, NULL, 270, NULL, {{50, 0, -250}, {0, 0, 0}}},
    {ROOM, "pc_sc_aud3", "c_kinopio", TOAD, "KNP_S_1", 270, NULL, {{90, 0, -70}, {0, 0, 0}}},
};
#define PEOPLE ((int)(sizeof(kPeople) / sizeof(kPeople[0])))
static NpcSetupInfo sSetup[PEOPLE][2];

/* the floor's height within 12 of (x, y, z), or 0 when none there */
static int floorAt(float x, float y, float z, float* out) {
    f32 hx, hy, hz, d = 300.0f, nx, ny, nz;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &d, &nx, &ny, &nz, x, y + 30.0f, z, 0.0f, -1.0f, 0.0f) == NULL ||
        hy < y - 12.0f || hy > y + 12.0f) {
        return 0;
    }
    *out = hy;
    return 1;
}

/* in: the room's map; LW(0): the person's index to look from. out: LW(0) the next one's index (-1: none left), its
 * name, model, tribe, x, y, z, ry, setup, animation (0: the tribe's) */
USER_FUNC(evt_sc_person) {
    EvtWord* args = event->args;
    int i = evtGetValue(event, args[0]);
    (void)isFirstCall;
    for (; i >= 0 && i < PEOPLE; i++) {
        Person* p = &kPeople[i];
        int s;
        if (gp == NULL || strcmp(gp->currentMapName, p->map) != 0 ||
            (strcmp(p->map, TROPHY_MAP) == 0 && (!portScreeningOn() || portConsoleAccurate()))) {
            continue;
        }
        for (s = 0; s < SPOTS; s++) {
            char what[96];
            float y, d = 0.0f;
            if (p->spot[s][0] == 0.0f && p->spot[s][2] == 0.0f) {
                continue; /* (no second spot) */
            }
            if (!floorAt(p->spot[s][0], p->spot[s][1], p->spot[s][2], &y)) {
                printf("[screening] %s: no floor at (%.0f, %.0f, %.0f)\n", p->name, p->spot[s][0], p->spot[s][1],
                       p->spot[s][2]);
                continue;
            }
            if (portWorldSpotBlocks(p->spot[s][0], y, p->spot[s][2], p->name, what, sizeof(what), &d)) {
                printf("[screening] %s: (%.0f, %.0f, %.0f) is near %s (%.0f away)\n", p->name, p->spot[s][0], y,
                       p->spot[s][2], what, d);
                continue;
            }
            memset(sSetup[i], 0, sizeof(sSetup[i]));
            sSetup[i][0].name = p->name;
            sSetup[i][0].flags = NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM;
            sSetup[i][0].talkEvent = strcmp(p->name, USHER) == 0 ? usher_talk
                                     : strcmp(p->name, PROJ) == 0 ? proj_talk
                                                                  : hush_talk;
            evtSetValue(event, args[0], i + 1);
            evtSetValue(event, args[1], (EvtWord)p->name);
            evtSetValue(event, args[2], (EvtWord)p->model);
            evtSetValue(event, args[3], (EvtWord)p->tribe);
            evtSetValue(event, args[4], (EvtWord)(int)p->spot[s][0]);
            evtSetValue(event, args[5], (EvtWord)(int)y);
            evtSetValue(event, args[6], (EvtWord)(int)p->spot[s][2]);
            evtSetValue(event, args[7], p->ry);
            evtSetValue(event, args[8], (EvtWord)sSetup[i]);
            evtSetValue(event, args[9], (EvtWord)p->anim);
            printf("[screening] %s in %s at (%.0f, %.0f, %.0f)%s\n", p->name, p->map, p->spot[s][0], y, p->spot[s][2],
                   s > 0 ? " (its second spot)" : "");
            fflush(stdout);
            return EVT_RETURN_DONE;
        }
        printf("[screening] %s: no clear spot in %s, not placed\n", p->name, p->map);
        fflush(stdout);
    }
    evtSetValue(event, args[0], -1);
    return EVT_RETURN_DONE;
}

/* the room's people (the screening room's, or the trophy room's usher): each on the first spot its room confirms */
static EVT_BEGIN(people_spawn)
    SET_VALUE(LW(0), 0)
    LOOP(0)
        CALL(evt_sc_person, LW(0), LW(1), LW(2), LW(3), LW(4), LW(5), LW(6), LW(7), LW(8), LW(9))
        IF_INT_EQUAL(LW(0), -1)
            BREAK_LOOP
        END_IF
        CALL(evt_npc_entry, LW(1), LW(2))
        CALL(evt_npc_set_tribe, LW(1), LW(3))
        CALL(evt_npc_set_position, LW(1), LW(4), LW(5), LW(6))
        CALL(evt_npc_set_ry, LW(1), LW(7))
        CALL(evt_npc_setup, LW(8))
        IF_INT_NOT_EQUAL(LW(9), 0)
            CALL(evt_npc_set_anim, LW(1), LW(9))
        END_IF
    END_LOOP
    RETURN
EVT_END()

EVT_BEGIN(portScreeningTrophyUsher)
    CALL_CHILD(people_spawn)
    RETURN
EVT_END()

/* --- the room ------------------------------------------------------------------------------------------------ */

static BeroEntry sBeros[] = {
    {"e_bero", 0, 0, BERO_DIR_AUTO, BERO_POS_AUTO, 0, 0, -1, NULL, -1, NULL, TROPHY_MAP, "w_bero", 1, 1, 0, 0},
    {0},
};

static int sVisitAsked; /* __atomic */
static char sFromMap[16]; /* where the visit began ("": the trophy room's way, its west door) */
static Vec sFromPos;
static int sFromAsked; /* 1: on the way back to sFromMap */

static void wayBack(void) {
    const int trophy = sFromMap[0] == '\0' || strcmp(sFromMap, TROPHY_MAP) == 0;
    sBeros[0].nextMapName = trophy ? TROPHY_MAP : sFromMap;
    sBeros[0].nextBeroName = trophy ? "w_bero" : NULL;
}

USER_FUNC(evt_sc_room_setup) {
    (void)isFirstCall;
    (void)event;
    wayBack();
    printf("[screening] the room: its way out to %s\n", sBeros[0].nextMapName);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(screening_map_init)
    CALL(evt_sc_room_setup)
    SET_VALUE(LW(0), PTR(sBeros))
    CALL(evt_bero_get_info)
    CALL_CHILD(evt_bero_info_run)
    CALL(evt_snd_bgmon_f, PSND_FADE_IN | PSND_FADE_OUT, STRING("BGM_STG0_TIK1"), 3000)
    CALL(evt_snd_envon, PSND_FADE_RESTART | PSND_FADE_IN, STRING("ENV_STG0_TIK1"))
    CALL(evt_snd_set_rev_mode, 2)
    CALL_CHILD(people_spawn)
    RETURN
EVT_END()

int portScreeningRoomHere(void) {
    return gp != NULL && strcmp(gp->currentMapName, ROOM) == 0;
}

int portScreeningRoomVisit(const char** why) {
    if (!portScreeningOn()) {
        *why = "The screening room is off (Settings, Modes).";
        return 0;
    }
    if (portConsoleAccurate()) {
        *why = "Off in Console-accurate mode.";
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle || pouchGetPtr() == NULL) {
        *why = "Visit it from the field, with a file loaded.";
        return 0;
    }
    if (portStateSyncOn() || portReplayActive()) {
        *why = "Not online or in a replay.";
        return 0;
    }
    if (portScreeningRoomHere()) {
        *why = "Mario is in the screening room.";
        return 0;
    }
    if (portScreeningActive() >= 0) {
        *why = "A scene is showing.";
        return 0;
    }
    if (portSpecialVisiting() >= 0) {
        *why = "Not during a Special places visit.";
        return 0;
    }
    if (portPitCoopActive() || portChapterActive() || portTowerActive() ||
        (portModeStatus()->mode != PORT_MODE_NONE && !portModeStatus()->finished)) {
        *why = "Not while another mode runs.";
        return 0;
    }
    __atomic_store_n(&sVisitAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

/* back in the room the visit began in (not the trophy room's way): Mario and his partner where he stood */
static void backToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sFromAsked || gp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle ||
        portScreeningRoomHere() || portScreeningActive() >= 0) {
        return; /* (a screening's trip passes through other rooms: not a way back) */
    }
    sFromAsked = 0;
    if (strcmp(gp->currentMapName, sFromMap) != 0 || strcmp(sFromMap, TROPHY_MAP) == 0) {
        return; /* (somewhere else: a file loaded, a warp; or the trophy room, entered by its own door) */
    }
    marioGetPtr()->position = sFromPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? marioGetPartyId() : marioGetExtraPartyId())) != NULL) {
            party->position = sFromPos;
        }
    }
    printf("[screening] back at %.0f %.0f %.0f in %s\n", sFromPos.x, sFromPos.y, sFromPos.z, sFromMap);
    fflush(stdout);
}

/* --- over the picture: the curtains and the leave key -------------------------------------------------------- */

#define KEY_W 220.0f
#define KEY_H 40.0f

/* the leave key's place (2D units, top-left, y up): the top right, inside the safe area */
static void keyAt(float* x, float* y) {
    *x = portUiSafeHalfWidth() - KEY_W - 16.0f;
    *y = portUiSafeTop() - 16.0f;
}

static void curtainsDisp(CameraId camId, void* param) {
    (void)camId;
    (void)param;
    portTheatreFrameCurtains(portScreeningCurtain(), portUiHalfWidth());
}

/* player 1 plays on the touch screen now */
static int onScreen(void) {
#ifdef PORT_TOUCH_OVERLAY
    return portTouchPlayerOne();
#else
    return 0;
#endif
}

static void keyDisp(CameraId camId, void* param) {
    const float hold = portScreeningLeaveHold();
    float x, y;
    char line[128];
    (void)camId;
    (void)param;
    if (hold <= 0.0f) {
        return;
    }
    keyAt(&x, &y);
    portUiKey(x, y, KEY_W, KEY_H, hold > 0.001f, 0xFF);
    if (onScreen()) {
        /* on a touch screen the plate is the tap's: the game's hand pointing at it, never a key's name (it said
           "Hold [Q]" on a phone) */
        snprintf(line, sizeof(line), "%s", portUiGameText("Tap here: leave the scene"));
        portUiCursor(x + 26.0f, y - KEY_H / 2.0f);
        portUiText(x + KEY_W / 2.0f + 12.0f, y - 8.0f, 0.6f, 0x000000FFu, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   KEY_W - 48.0f, line);
    } else {
        snprintf(line, sizeof(line), "%s", portUiGameText("Hold {Z}: leave the scene"));
        portUiText(x + KEY_W / 2.0f, y - 8.0f, 0.6f, 0x000000FFu, PORT_UI_CENTRE | PORT_UI_SQUEEZE, KEY_W - 16.0f,
                   line);
    }
    if (hold > 0.001f) {
        portUiBar(x + 12.0f, y - KEY_H + 4.0f, KEY_W - 24.0f, hold, 0xE04040FFu, 1, 1.0f);
    }
}

/* the leave key's input: {Z} held, or a click or a tap on it (a finger's tap there is the key's, not A) */
static void keyInput(void) {
    float x, y, gx, gy;
    int clicked = 0;
    const int held = (keyGetButton(0) & PAD_TRIGGER_Z) != 0;
    if (portScreeningLeaveHold() <= 0.0f) {
        portScreeningLeaveInput(0, 0);
        return;
    }
    keyAt(&x, &y);
    portMenuTapZone(x, y - KEY_H, x + KEY_W, y);
    if (portMenuTapPeek(&gx, &gy) && gx >= x && gx <= x + KEY_W && gy <= y && gy >= y - KEY_H) {
        portMenuTapTake();
        clicked = 1;
    }
    portScreeningLeaveInput(held, clicked);
}

/* --- each frame ---------------------------------------------------------------------------------------------- */

static int chapterCardFull(void) {
    int c, i;
    for (c = 0; c < PORT_SCREENING_CHAPTERS; c++) {
        int all = 0, watched = 0;
        for (i = 0; i < portScreeningCount(); i++) {
            if (portScreeningChapter(i) == c) {
                all++;
                watched += portScreeningWatched(i);
            }
        }
        if (all > 0 && watched == all) {
            return 1;
        }
    }
    return 0;
}

/* each scene's first watch: the Playbill's goals, Things to try's mark */
static void goalsFrame(void) {
    static unsigned sSerial;
    const unsigned now = portScreeningWatchSerial();
    if (now == sSerial) {
        return;
    }
    sSerial = now;
    portDiscoverUsed("screening_room");
    portModeGoal(PB_CHAPTERS, "screen_first");
    if (chapterCardFull()) {
        portModeGoal(PB_CHAPTERS, "screen_card");
    }
    if (portScreeningWatchedCount() >= portScreeningCount()) {
        portModeGoal(PB_CHAPTERS, "screen_all");
    }
}

static void frameHook(void) {
    static int sTestAsked, sReady;
    if (!sTestAsked && seqGetSeq() == SEQ_GAME && gp != NULL && marioStGetSystemLevel() == 0) {
        const char* env = getenv("TTYD_SCREENING_ROOM");
        sTestAsked = 1;
        if (env != NULL && env[0] == '1') { /* tests: a visit once a game runs */
            const char* why = "";
            if (!portScreeningRoomVisit(&why)) {
                printf("[screening] test visit refused: %s\n", why);
                fflush(stdout);
            }
        }
    }
    if (!sReady && seqGetSeq() == SEQ_GAME && !portConsoleAccurate()) { /* (ready with a scene seen: on or off) */
        int i;
        for (i = 0; i < portScreeningCount(); i++) {
            if (portScreeningSeen(i)) {
                sReady = 1;
                portDiscoverReady("screening_room");
                break;
            }
        }
    }
    goalsFrame();
    backToSpot();
    if (__atomic_load_n(&sVisitAsked, __ATOMIC_SEQ_CST) && seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle &&
        !seqCheckSeq() && marioStGetSystemLevel() == 0) { /* a talk or a menu: after it */
        __atomic_store_n(&sVisitAsked, 0, __ATOMIC_SEQ_CST);
        snprintf(sFromMap, sizeof(sFromMap), "%s", gp->currentMapName);
        sFromPos = marioGetPtr()->position;
        sFromAsked = 1;
        wayBack();
        printf("[screening] visit from %s\n", gp->currentMapName);
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, ROOM, "e_bero");
        return;
    }
    if (seqGetSeq() != SEQ_GAME) {
        return;
    }
    keyInput();
    if (portScreeningCurtain() > 0.0f) {
        dispEntry(CAMERA_2D, 950.0f, 2, curtainsDisp, NULL); /* (over the HUD and the windows: the house goes dark) */
    }
    if (portScreeningLeaveHold() > 0.0f) {
        dispEntry(CAMERA_2D, 955.0f, 2, keyDisp, NULL);
    }
}

void portScreeningRoomInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModsAddHostMap(ROOM, screening_map_init, "tik_06");
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
