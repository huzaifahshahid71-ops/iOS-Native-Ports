/* The Atomic Dark Boo (port/include/port/dark_boo.h): its NPC in Creepy Steeple's hall, the talk and the fight, the
 * reward, Goombella's Tattle of it and its Tattle Log entry, the trip there. Both backends (the field and the fight
 * are the game's; the Tattle Log page is Aurora's). The unit and its battle are the jin rel's
 * (rels/jin/src/unit/unit_atmic_teresa.c, battle_database_jin.c). */
#include "port/dark_boo.h"

#include "port/discover.h"
#include "port/fast_travel.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/superluigi_lang.h" /* portSlSetMessage */
#include "port/tr.h"
#ifdef PORT_MODS
#include "port/tattles_plus.h"
#endif
#include "battle/battle.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_item.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_snd.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "win/win_main.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define KEY "pg_dark_boo"
#define NPC "pc_darkboo"
#define MAP "jin_00"
#define BATTLE_INFO 25 /* BTLNO_JIN_00_DARK: the last of the Steeple's battle table */
#define MODEL "c_atmic_trs_p"
/* the Atomic Boo's tribe ("アトミックテレサ"): its poses and sounds, the purple model's the same */
#define TRIBE "\x83\x41\x83\x67\x83\x7E\x83\x62\x83\x4E\x83\x65\x83\x8C\x83\x54"
#define TATTLE_LOG_KEY "dark atomic boo"

/* where it floats: the hall's middle, where the Atomic Boo came together, back from the quiz Boo (50 20 -60) and
   Bow (60 20 40), facing the west door Mario comes in by */
static const int kSpot[3] = {-130, 0, -20};

/* --- where things stand ------------------------------------------------------------------------------------- */

static int setting(void) {
    const int* v = portSettingsDeclare(KEY, 0, 0, 1);
    return v != NULL && *v != 0;
}

int portDarkBooOn(void) {
    return setting() && !portReplayActive();
}

int portDarkBooDue(void) {
    return portDarkBooOn() && gp != NULL && swByteGet(0) >= STORY_STG8_END_AFTER_THE_BATTLE &&
           swGet(GSWF_JIN00_ATOMIC_BOO_DEFEATED);
}

int portDarkBooBeaten(void) {
    return gp != NULL && swGet(PORT_GSWF_PG_DARKBOO_WON);
}

static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

/* --- texts (Paper Cut's own; translated by the lang tables, port/assets/lang/<code>/dark-boo.txt) ------------- */

#define NAME_EN "Atomic Dark Boo"
#define TATTLE_EN                                                                                                     \
    "That's an Atomic Dark Boo. It's a giant Boo made of nothing but Dark Boos, the kind that haunt the Pit's deep "  \
    "floors!<p>Max HP is 80, Attack is 7, and Defense is 2.<p>It fights just like the Atomic Boo did, but every "   \
    "hit packs a lot more punch. And those little Boos still go right through your Defense.<p>It can stop you or "  \
    "confuse you, so keep a cure handy... and hit it with everything we've got!<k>"
#define FIELD_TATTLE_EN                                                                                               \
    "Whoa... That's an Atomic Boo, but made of Dark Boos! I didn't know they could do that.<p>It looks way tougher " \
    "than the one we beat. Let's heal up before we talk to it, Mario.<k>"

static const char* const kLines[][2] = {
    {"pc_db_ask",
     "Heh heh heh... So YOU'RE the one who scattered the Atomic Boo.<p>Down in the Pit, we Dark Boos gather too. "
     "And we don't scatter so easily.<p>Want to see what WE can make?<o>"},
    {"pc_db_ask2", "Back for more? We Dark Boos never stay scattered for long. Heh heh heh...<o>"},
    {"pc_db_no", "Heh... Run along, then. We'll be right here. We're ALWAYS right here.<k>"},
    {"pc_db_win",
     "Nooo! Scattered... again...<p>Hmph. Take it, then. It fell out of one of us when you hit so hard.<k>"},
    {"pc_db_win2", "Gah! Fine, fine! We'll pull ourselves together... eventually.<k>"},
    {"pc_db_lost", "Heh heh heh! The dark always wins. Come back when you're braver, Mario.<k>"},
    {"pc_db_guest", "Heh... Not you. Bring the one in the lead, and we'll take all of you at once.<k>"},
    {"pc_db_tattle", TATTLE_EN},
    {NPC, FIELD_TATTLE_EN}, /* (Goombella's field Tattle of an NPC of ours: its name as the tag, qol.h) */
};

/* a message of ours: the mods' table laid out as the game's (Aurora); headless keeps it in the friends' table, which
   msgSearch also reads (luigi_join_pc.c's setMessage) */
static void setMessage(const char* tag, const char* text) {
#ifdef PORT_MODS
    portModsSetMessage(tag, text);
#else
    portSlSetMessage(tag, text);
#endif
}

static void setText(const char* tag, const char* english) {
#ifdef PORT_MODS
    setMessage(tag, portGameLayout(portTrMessage(english), 30, 3));
#else
    setMessage(tag, portTrMessage(english));
#endif
}

/* every text, in the menu language now (set again at each talk and fight: a language changed meanwhile) */
static void setTexts(void) {
    char rows[200];
    size_t i;
    for (i = 0; i < sizeof(kLines) / sizeof(kLines[0]); i++) {
        setText(kLines[i][0], kLines[i][1]);
    }
    setMessage("btl_un_dark_atmic_teresa", portTrMessage(NAME_EN));
    /* (the choice: the game's select list, two rows) */
    snprintf(rows, sizeof(rows), "<select 0 1 %d 89>\n%s\n%s", 300, portTrMessage("Bring it on!"),
             portTrMessage("Not now"));
    setMessage("pc_db_rows", rows);
}

/* --- the fight --------------------------------------------------------------------------------------------- */

static TattleEntry sTattleKept; /* the Atomic Boo's own Tattle entry while the fight has it */
static int sTattleHeld;
static int sFighting; /* the unit is in a fight now: its result read once the field is back */

static void tattleGiveBack(void) {
    TattleEntry* t;
    if (sTattleHeld && (t = battleGetUnitMonosiriPtr(UNIT_ATOMIC_BOO)) != NULL) {
        *t = sTattleKept;
    }
    sTattleHeld = 0;
}

int portDarkBooFighting(void) {
    return sTattleHeld;
}

void portDarkBooEntered(BattleUnit* unit, int press, int bikkuri, int surprise, int breath, int def) {
    TattleEntry* t = battleGetUnitMonosiriPtr(UNIT_ATOMIC_BOO);
    setTexts();
    /* its name and Goombella's Tattle: the Atomic Boo's unit type's entry, ours while it fights (given back as the
       field comes back: portDarkBooFrame) */
    if (t != NULL && !sTattleHeld) {
        sTattleKept = *t;
        sTattleHeld = 1;
        t->enemyTag = "btl_un_dark_atmic_teresa";
        t->tattleBtlTag = "pc_db_tattle";
        t->modelName = MODEL;
    }
#ifdef PORT_MODS
    portTattlesPlusFoe(UNIT_ATOMIC_BOO, TATTLE_LOG_KEY); /* (its Tattle Log entry once Goombella tattles it) */
#endif
    sFighting = 1;
    portDiscoverUsed(KEY);
    printf("[darkboo] battle: %s: HP %d/%d, Attack %d %d %d %d (press, bikkuri, surprise, breath), Defense %d, "
           "level %d, model %s\n",
           NAME_EN, unit->currentHp, unit->maxHp, press, bikkuri, surprise, breath, def,
           unit->kindParams != NULL ? unit->kindParams->level : 0, MODEL);
    fflush(stdout);
}

/* --- the NPC's talk ---------------------------------------------------------------------------------------- */

static int sScattered; /* beaten on this visit: blown away until Mario comes back */
static int sTalking;   /* its talk runs (the fight in it): it stays, whatever, until the talk is over */

/* out: 0 its first challenge, 1 a refight's, 2 a co-op guest's (the one in the lead fights it: one shared battle) */
static USER_FUNC(evt_db_talk_kind) {
    (void)isFirstCall;
    setTexts();
    sTalking = 1;
    evtSetValue(event, event->args[0], portStateSyncCoopGuest() ? 2 : portDarkBooBeaten() ? 1 : 0);
    printf("[darkboo] talk: %s\n", portStateSyncCoopGuest() ? "a guest (the host fights it)"
                                   : portDarkBooBeaten()     ? "a refight offered"
                                                             : "its challenge");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* out: 1 its battle is set on the NPC */
static USER_FUNC(evt_db_battle) {
    NpcEntry* npc = npcNameToPtr_NoAssert(NPC);
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (npc == NULL || !portDarkBooDue()) {
        return EVT_RETURN_DONE;
    }
    npcSetBattleInfo(npc, BATTLE_INFO);
    if (npc->battleInfo.groupSetup == NULL || npc->battleInfo.stageData == NULL) {
        printf("[darkboo] no battle set up (the Steeple's table has no entry %d)\n", BATTLE_INFO);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    printf("[darkboo] the fight starts\n");
    fflush(stdout);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* in: the battle's result (1 won); out: 1 the first win on this file (its badge given now) */
static USER_FUNC(evt_db_end) {
    const int result = evtGetValue(event, event->args[0]);
    int first = 0;
    (void)isFirstCall;
    if (result == 1) {
        first = !portDarkBooBeaten();
        swSet(PORT_GSWF_PG_DARKBOO_WON);
    }
    printf("[darkboo] %s (battle result %d)%s\n", result == 1 ? "won" : result == 3 ? "lost" : "left", result,
           first ? ": the first win, a Lucky Day" : "");
    fflush(stdout);
    evtSetValue(event, event->args[1], first);
    return EVT_RETURN_DONE;
}

/* out: where its badge drops (between it and Mario, on his side) */
static USER_FUNC(evt_db_reward_at) {
    NpcEntry* npc = npcNameToPtr_NoAssert(NPC);
    MarioWork* mario = marioGetPtr();
    float x = mario != NULL ? mario->position.x : 0.0f, y = mario != NULL ? mario->position.y : 0.0f;
    float z = mario != NULL ? mario->position.z : 0.0f;
    (void)isFirstCall;
    if (npc != NULL && mario != NULL) {
        x = (npc->position.x + mario->position.x) * 0.5f;
        z = (npc->position.z + mario->position.z) * 0.5f;
    }
    evtSetValue(event, event->args[0], (EvtWord)(int)x);
    evtSetValue(event, event->args[1], (EvtWord)(int)(y + 30.0f));
    evtSetValue(event, event->args[2], (EvtWord)(int)z);
    return EVT_RETURN_DONE;
}

/* the talk is over; in: 1 it was beaten (blown away for this visit) */
static USER_FUNC(evt_db_talk_end) {
    (void)isFirstCall;
    sTalking = 0;
    if (evtGetValue(event, event->args[0]) == 1) {
        sScattered = 1;
    }
    return EVT_RETURN_DONE;
}

/* the badge handed over (logged: the tests' record) */
static USER_FUNC(evt_db_rewarded) {
    (void)isFirstCall;
    printf("[darkboo] reward: Lucky Day given\n");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(db_talk)
    CALL(evt_db_talk_kind, LW(1))
    IF_INT_EQUAL(LW(1), 2)
        CALL(evt_msg_print, 0, STRING("pc_db_guest"), 0, STRING(NPC))
        CALL(evt_db_talk_end, 0)
        RETURN
    END_IF
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_msg_print, 0, STRING("pc_db_ask2"), 0, STRING(NPC))
    ELSE
        CALL(evt_msg_print, 0, STRING("pc_db_ask"), 0, STRING(NPC))
    END_IF
    CALL(evt_msg_select, 0, STRING("pc_db_rows"))
    CALL(evt_msg_continue)
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(evt_msg_print, 0, STRING("pc_db_no"), 0, STRING(NPC))
        CALL(evt_db_talk_end, 0)
        RETURN
    END_IF
    CALL(evt_db_battle, LW(1))
    IF_INT_EQUAL(LW(1), 0)
        CALL(evt_db_talk_end, 0)
        RETURN
    END_IF
    CALL(evt_snd_sfxon, STRING("SFX_BOSS_ATMTLSA_MOVE2"), 0)
    CALL(evt_npc_battle_start, STRING(NPC))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_db_end, LW(0), LW(1))
    IF_INT_EQUAL(LW(0), 1)
        IF_INT_EQUAL(LW(1), 1)
            CALL(evt_msg_print, 0, STRING("pc_db_win"), 0, STRING(NPC))
            CALL(evt_db_reward_at, LW(5), LW(6), LW(7))
            /* (handed to Mario at once: the win is already saved, so a badge left on the floor would be lost) */
            CALL(evt_item_entry, STRING("pc_db_item"), ITEM_LUCKY_DAY, LW(5), LW(6), LW(7), ITEM_ENTRY_FIXED, -1, 0)
            CALL(evt_item_flag_on, STRING("pc_db_item"), ITEM_FLAG_NO_TOUCH)
            CALL(evt_item_get_item, STRING("pc_db_item"))
            CALL(evt_db_rewarded)
        ELSE
            CALL(evt_msg_print, 0, STRING("pc_db_win2"), 0, STRING(NPC))
        END_IF
        /* (blown away, as the Atomic Boo's Boos were: back on the next visit) */
        CALL(evt_snd_sfxon, STRING("SFX_BOSS_ATMTLSA_FACE_HIDE1"), 0)
        CALL(evt_npc_flag_onoff, 1, STRING(NPC), NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW)
    ELSE
        CALL(evt_msg_print, 0, STRING("pc_db_lost"), 0, STRING(NPC))
    END_IF
    CALL(evt_db_talk_end, LW(0))
    RETURN
EVT_END()

/* --- the NPC in the hall ----------------------------------------------------------------------------------- */

static USER_FUNC(evt_db_setup);
static int sSpawns; /* set this visit (the tests: off and on again in the room) */

/* LW(0..2) where it floats */
static EVT_BEGIN(db_spawn)
    CALL(evt_npc_entry, STRING(NPC), STRING(MODEL))
    CALL(evt_npc_set_tribe, STRING(NPC), STRING(TRIBE))
    CALL(evt_npc_set_position, STRING(NPC), LW(0), LW(1), LW(2))
    CALL(evt_npc_set_ry_lr, STRING(NPC), 0)
    CALL(evt_db_setup)
    RETURN
EVT_END()

/* set up by hand (luigi_join_pc.c's wait NPCs: the talk, flags and poses; its battle set as the talk starts it) */
static USER_FUNC(evt_db_setup) {
    NpcEntry* npc = npcNameToPtr_NoAssert(NPC);
    (void)isFirstCall;
    if (npc == NULL) {
        return EVT_RETURN_DONE;
    }
    npc->flags |= NPC_FLAG_NO_WALL_HIT | NPC_FLAG_MOVE_ANIM | NPC_FLAG_TALK_ANIM;
    npc->talkEvt = db_talk;
    /* (its body: a big Boo, so Mario talks to it from its edge, not from inside it) */
    npc->width = 70.0f;
    npc->height = 90.0f;
    printf("[darkboo] set in %s at %.0f %.0f %.0f (%d this visit)\n", gp->currentMapName, npc->position.x,
           npc->position.y, npc->position.z, ++sSpawns);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the floor under x y z: from 60 over it, down 200; -1e9 none */
static float floorAt(float x, float y, float z) {
    float hx, hy, hz, nx, ny, nz, dist = 200.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y + 60.0f, z, 0.0f, -1.0f, 0.0f) == NULL) {
        return -1e9f;
    }
    return hy;
}

static char sMap[16];
static int sAsked, sRoomFrames;

static void spawn(void) {
    const char* test = getenv("TTYD_DARKBOO_SPOT");
    int x = kSpot[0], y = kSpot[1], z = kSpot[2];
    float floorY;
    EventEntry* e;
    if (test != NULL && sscanf(test, "%d,%d,%d", &x, &y, &z) != 3) {
        x = kSpot[0], y = kSpot[1], z = kSpot[2];
    }
    floorY = floorAt((float)x, (float)y, (float)z);
    if (floorY < -1e8f) {
        printf("[darkboo] no floor at %d %d %d in %s: not set\n", x, y, z, MAP);
        fflush(stdout);
        return;
    }
    setTexts();
    e = evtEntry(db_spawn, 10, 0);
    if (e == NULL) {
        return;
    }
    e->lwData[0] = x;
    e->lwData[1] = (EvtWord)(int)(floorY + 10.0f); /* (floating, as the Atomic Boo does: a little off the floor) */
    e->lwData[2] = z;
}

static int wanted(void) {
    return portDarkBooDue() && !sScattered;
}

/* Before the frame (marioStMain's pre hook): no longer wanted (the setting off, blown away), hidden while Mario isn't
   free and gone once he is (no talk, no body) */
static int preHook(void) {
    NpcEntry* npc;
    if (!inField() || sTalking || strcmp(sMap, gp->currentMapName) != 0 || (npc = npcNameToPtr_NoAssert(NPC)) == NULL ||
        wanted()) {
        return 0;
    }
    if (npc->talkEvt != db_talk || portStateSyncNpcFollowed(npc)) {
        return 0; /* (online: the room owner's stand-in or one following it; its game takes it away, then this) */
    }
    if (marioChkCtrl()) {
        printf("[darkboo] taken away from %s (%s)\n", gp->currentMapName, sScattered ? "beaten this visit" : "off");
        fflush(stdout);
        npcDeleteGroup(npc);
        sAsked = 0;
    } else {
        npc->flags |= NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW;
    }
    return 0;
}

/* --- the trip (the second way in) -------------------------------------------------------------------------- */

static int sTripAsked; /* __atomic */

static const char* tripRefusal(void) {
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return "Use it in the field, with a file loaded.";
    }
    if (!setting()) {
        return "The Atomic Dark Boo is off.";
    }
    if (swByteGet(0) < STORY_STG8_END_AFTER_THE_BATTLE || !swGet(GSWF_JIN00_ATOMIC_BOO_DEFEATED)) {
        return "It waits once the story is over and the Atomic Boo is beaten.";
    }
    if (portStateSyncOn() || portReplayActive()) {
        return "Not online or in a replay: walk there together.";
    }
    if (strcmp(gp->currentMapName, MAP) == 0) {
        return "It's right here in the hall.";
    }
    if (portTravelStoryKeeps() != NULL) {
        return portTravelStoryKeeps();
    }
    return NULL;
}

int portDarkBooTripReady(void) {
    return tripRefusal() == NULL;
}

int portDarkBooTripGo(const char** why) {
    *why = tripRefusal();
    if (*why != NULL) {
        return 0;
    }
    __atomic_store_n(&sTripAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

static void tripFrame(void) {
    if (!__atomic_exchange_n(&sTripAsked, 0, __ATOMIC_SEQ_CST)) {
        return;
    }
    if (tripRefusal() == NULL && !seqCheckSeq() && marioChkCtrl()) {
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, MAP, "w_bero");
        printf("[darkboo] trip: to %s\n", MAP);
    } else {
        printf("[darkboo] trip: dropped (%s)\n", tripRefusal() != NULL ? tripRefusal() : "Mario not free");
    }
    fflush(stdout);
}

/* --- the frame ---------------------------------------------------------------------------------------------- */

/* the field's frame (marioStMain's post hook) */
static void frameHook(void) {
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        if (gp == NULL || seqGetSeq() != SEQ_BATTLE) {
            sMap[0] = '\0'; /* (a file left, a map change: the next room starts afresh; a battle keeps the room) */
        }
        return;
    }
    if (gp->inBattle) {
        return;
    }
    if (sTattleHeld) {
        tattleGiveBack();
    }
    if (sFighting) {
        /* (a shared battle joined online runs no talk script here: its result read from the field's) */
        sFighting = 0;
        if (!sTalking && fbatGetPointer() != NULL && fbatGetPointer()->info.result == 1) {
            sScattered = 1;
        }
    }
    tripFrame();
    {
        static int sReadySaid;
        if (!sReadySaid && portDarkBooDue()) {
            sReadySaid = 1;
            portDiscoverReady(KEY); /* (its notice and Things to try once it can be met: after the story) */
        }
    }
    if (strcmp(sMap, gp->currentMapName) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sAsked = 0;
        sScattered = 0;
        sTalking = 0;
        sSpawns = 0;
        sRoomFrames = 0;
        if (strcmp(sMap, MAP) == 0) {
            printf("[darkboo] in %s: %s\n", MAP,
                   !setting()                                   ? "off (the setting)"
                   : portReplayActive()                         ? "off (a replay)"
                   : swByteGet(0) < STORY_STG8_END_AFTER_THE_BATTLE ? "not yet (the story)"
                   : !swGet(GSWF_JIN00_ATOMIC_BOO_DEFEATED)     ? "not yet (the Atomic Boo unbeaten)"
                                                                : "waits here");
            fflush(stdout);
        }
    }
    sRoomFrames++;
    {
        /* tests: $TTYD_DARKBOO_TRIP=1 asks for the trip once, the field calm (as its menu rows do) */
        static int sTestTrip = -1;
        if (sTestTrip < 0) {
            sTestTrip = getenv("TTYD_DARKBOO_TRIP") != NULL && atoi(getenv("TTYD_DARKBOO_TRIP")) != 0;
        }
        if (sTestTrip == 1 && sRoomFrames >= 60 && !seqCheckSeq() && marioChkCtrl()) {
            const char* why = NULL;
            sTestTrip = 0;
            if (portDarkBooTripGo(&why)) {
                printf("[darkboo] trip: asked\n");
            } else {
                printf("[darkboo] trip: refused (%s)\n", why != NULL ? why : "?");
            }
            fflush(stdout);
        }
    }
    if (strcmp(sMap, MAP) != 0) {
        return;
    }
    if (npcNameToPtr_NoAssert(NPC) != NULL) {
        if (wanted()) {
            npcNameToPtr_NoAssert(NPC)->flags &= ~(NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW);
        }
        return;
    }
    if (!wanted()) {
        if (!sScattered) {
            sAsked = 0; /* (wanted again in the room, the setting on: it comes back) */
        }
        return;
    }
    /* (a moment after the room's own NPCs are in, Mario free) */
    if (!sAsked && sRoomFrames >= 30 && !seqCheckSeq() && marioChkCtrl()) {
        sAsked = 1;
        spawn();
    }
}

void portDarkBooRegister(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    (void)setting(); /* (its setting declared) */
#ifdef PORT_MODS
    portTattlesPlusAddEntry(TATTLE_LOG_KEY, NAME_EN, TATTLE_EN, NULL);
#endif
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_marioStMain, (void*)preHook);
}
