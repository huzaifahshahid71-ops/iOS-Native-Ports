/* The dojo from Paper Mario 64 (port/include/port/pm64_media.h; the setting "pm64_dojo", on by default, Experimental
 * "pm64_dojo"): The Master and his students Chan and Lee, come from Toad Town, stand in Star Haven's front-west corner
 * (pm64_haven_aurora.c's room) once Star Haven is open, with a Paper Mario 64 ROM linked (not online or in a replay).
 * Talk to any of them: The Master offers the next fight, in PM64's order: Chan, Lee, then The Master's three rounds,
 * each stronger (pm64_bosses/dojo.c, the boss engine's fights, scaled to Mario's level up to PM64's own numbers). A
 * fight is an ordinary battle on its fighter's NPC, in a ring (the Glitz Pit's stage: PM64_BOSS_FLAG_RING); a loss is
 * no Game Over, Run Away works. Each first win gives a rank as PM64's did (the First to Fourth Degree, then the
 * Diploma), said in The Master's line; the Diploma also gives a badge once (Power Rush) and two achievements mark the
 * way (the First Degree, the Diploma). Each fight won may be fought again, a Star Haven refight as its other bosses'
 * (no reward again): Chan and Lee offer theirs, The Master a choice of his rounds won (below, "the talk"). Goombella's
 * Tattle of each: npc_tattles_aurora.c, under its NPC's name; in battle, the ROM's own (pm64_bosses/dojo.c). GSW PM64_DOJO (save_words.h): b0..b4 each fight's first win, b5 the welcome heard, b6 the badge given.
 *
 * Each of the three is an NPC of Paper Cut's own (a Toad's model underneath, drawn as its PM64 sprite: the field looks
 * PM64_FIELD_LOOK_DOJO.. of gPortPm64FieldLooks), spawned in a marioStMain hook as the story's bosses are
 * (pm64_story_aurora.c) and deleted in its pre hook once the setting is off or the ROM unlinked. */
#include "port/achievements.h"
#include "port/discover.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/pm64.h"
#include "port/pm64_foes.h"
#include "port/platform.h"
#include "port/pm64_media.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/who_speaks.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/gameplus.h"
#include "data/item_data.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "system.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define DOJO_MAP "tik_hv"
#define DOJO_KEY "pm64_dojo" /* (the setting, the Experimental id, the discover id, the achievements' counter) */
#define DOJO_BADGE ITEM_POWER_RUSH
_Static_assert(PORT_GSW_PM64_DOJO_LAST == PORT_GSW_PM64_DOJO_FIRST, "the dojo's word: save_words.h");
#define BIT_WELCOMED 0x20
#define BIT_BADGE 0x40

/* the three, in Star Haven's front-west corner, on open floor clear of the walkway (z -50..110 out past the plaza's
 * edge), the partners' arc and the other games' bosses (tools/port/gen_haven_room.py SPOTS checks them): The Master
 * before his students, all facing east, the way Mario comes in */
enum { D_CHAN, D_LEE, D_MASTER, D_COUNT };
static const struct {
    const char* npc;
    short x, z, ry;
} kNpc[D_COUNT] = {
    {"pc_pm64_dj_chan", -300, 110, 90},
    {"pc_pm64_dj_lee", -225, 110, 90},
    {"pc_pm64_dj_master", -150, 110, 90},
};
_Static_assert(PM64_FIELD_LOOK_DOJO + D_COUNT <= PM64_FIELD_LOOKS, "a look for each");

/* --- the setting, the record --- */

static int settingOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare(DOJO_KEY, 1, 0, 1); /* (pm64_dojo.cpp's row) */
    }
    return sOn != NULL && *sOn && portLabOn(DOJO_KEY);
}

static int dojoOn(void) {
    return settingOn() && portPm64BossesReady() && portPm64HavenOn();
}

static int record(void) {
    return swByteGet(PORT_GSW_PM64_DOJO_FIRST);
}

static void recordSet(int bits) {
    swByteSet(PORT_GSW_PM64_DOJO_FIRST, record() | bits);
}

/* the next fight (0 Chan .. 4 The Master's third round); PM64_DOJO_FIGHTS: all won (rematches only) */
static int nextFight(void) {
    int k;
    for (k = 0; k < PM64_DOJO_FIGHTS && (record() >> k) & 1; k++) {
    }
    return k;
}

/* who fights fight k (its NPC) */
static int fighterOf(int k) {
    return k == 0 ? D_CHAN : k == 1 ? D_LEE : D_MASTER;
}

/* the fight an NPC is drawn as: Chan's, Lee's, and The Master as his next round (his Ascended stance from the
 * second) */
static int lookFight(int d) {
    const int next = nextFight();
    return d == D_CHAN ? 0 : d == D_LEE ? 1 : next >= 2 && next < PM64_DOJO_FIGHTS ? next : next >= PM64_DOJO_FIGHTS ? 4 : 2;
}

static const char* const kFightName[PM64_DOJO_FIGHTS] = {"Chan", "Lee", "The Master (first round)",
                                                         "The Master (second round)", "The Master (third round)"};

/* --- the talk ---
 * Talk to any of the three. The Master offers the next fight (Chan's and Lee's first ones too, in PM64's order); once
 * one of his rounds is won, he offers a choice: his next round first, then each round won again, newest first (after
 * the Diploma, all three). Chan and Lee, once beaten, offer their own rematch. A rematch is a refight as Star Haven's
 * other bosses are (pm64_story_aurora.c): the same battle, no rank, achievement or badge a second time (the Diploma's
 * badge excepted, while it is still owed: a full badge bag at the Diploma). */

/* a fight's code: 0..4 its first win's fight (the next), PM64_DOJO_FIGHTS + k a rematch of fight k */
#define REMATCH(k) (PM64_DOJO_FIGHTS + (k))
#define FIGHT_OF(code) ((code) % PM64_DOJO_FIGHTS)

static int sFighting = -1; /* the fight on (a code), -1 none */
static int sAsked[D_COUNT]; /* this visit's spawn asked for */
static int sRow[PM64_DOJO_FIGHTS + 1]; /* the choice offered: each row's fight code (the last row "Not now": -1) */
static int sChosen = -1;   /* the code picked */

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */
USER_FUNC(evt_pm64boss_battle);           /* pm64_bosses_aurora.c */

static int won(int k) {
    return (record() >> k) & 1;
}

/* which of the three the talk is with (its event's NPC), D_MASTER if none of them */
static int talkedTo(const EventEntry* event) {
    int d;
    for (d = 0; event->ownerNPC != NULL && d < D_COUNT; d++) {
        if (strcmp(event->ownerNPC->description, kNpc[d].npc) == 0) {
            return d;
        }
    }
    return D_MASTER;
}

/* out: 1 a fight offered (0: a line only), the speaker (its NPC), 1 the welcome first, the line's tag, the choice's
 * tag */
USER_FUNC(evt_pm64dj_offer) {
    static const char* const kAsk[PM64_DOJO_FIGHTS + 1] = {"pc_pm64dj_ask0", "pc_pm64dj_ask1", "pc_pm64dj_ask2",
                                                           "pc_pm64dj_ask3", "pc_pm64dj_ask4", "pc_pm64dj_ask5"};
    EvtWord* args = event->args;
    const int next = nextFight();
    const int d = talkedTo(event);
    const char* why = NULL;
    const char* ask;
    const char* rows = "pc_pm64dj_rows";
    int n = 0, k;
    (void)isFirstCall;
    sChosen = -1;
    evtSetValue(event, args[1], (EvtWord)kNpc[D_MASTER].npc);
    evtSetValue(event, args[2], (record() & BIT_WELCOMED) ? 0 : 1);
    recordSet(BIT_WELCOMED);
    if (sFighting >= 0) {
        why = "";
    } else if (!dojoOn() || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        why = "";
    } else {
        why = portModeStartRefusal(); /* (followers, story stretches, a mode on: their own words) */
    }
    if (why != NULL) {
        printf("[pm64] dojo: no fight now%s%s\n", why[0] != '\0' ? ": " : "", why);
        fflush(stdout);
        if (why[0] != '\0') {
            portCoopNotice(why);
        }
        evtSetValue(event, args[0], 0);
        evtSetValue(event, args[3], (EvtWord) "pc_pm64dj_later");
        evtSetValue(event, args[4], (EvtWord)rows);
        return EVT_RETURN_DONE;
    }
    if (d != D_MASTER && won(d)) {
        /* (Chan or Lee, beaten: their own rematch, in their own words) */
        sRow[n++] = REMATCH(d);
        ask = d == D_CHAN ? "pc_pm64dj_re0" : "pc_pm64dj_re1";
        evtSetValue(event, args[1], (EvtWord)kNpc[d].npc);
    } else {
        if (next < PM64_DOJO_FIGHTS) {
            sRow[n++] = next;
        }
        for (k = PM64_DOJO_FIGHTS - 1; k >= 2; k--) {
            if (won(k)) {
                sRow[n++] = REMATCH(k);
            }
        }
        ask = kAsk[next];
        rows = n >= 3 ? "pc_pm64dj_rounds3" : n == 2 ? "pc_pm64dj_rounds2" : "pc_pm64dj_rows";
    }
    sRow[n] = -1;
    printf("[pm64] dojo: offered %s%s%s", sRow[0] < PM64_DOJO_FIGHTS ? kFightName[sRow[0]] : "a rematch with ",
           sRow[0] < PM64_DOJO_FIGHTS ? "" : kFightName[FIGHT_OF(sRow[0])],
           (evtGetValue(event, args[2]) != 0) ? " (after the welcome)" : "");
    for (k = 1; k < n; k++) {
        printf("%s%s", k == 1 ? "; rematches: " : ", ", kFightName[FIGHT_OF(sRow[k])]);
    }
    printf(" (%s talked to)\n", d == D_CHAN ? "Chan" : d == D_LEE ? "Lee" : "The Master");
    fflush(stdout);
    evtSetValue(event, args[0], 1);
    evtSetValue(event, args[3], (EvtWord)ask);
    evtSetValue(event, args[4], (EvtWord)rows);
    return EVT_RETURN_DONE;
}

/* in: the choice's row; out: 1 a fight picked (0 "Not now") */
USER_FUNC(evt_pm64dj_pick) {
    EvtWord* args = event->args;
    const int row = evtGetValue(event, args[0]);
    int n;
    (void)isFirstCall;
    for (n = 0; n < PM64_DOJO_FIGHTS && sRow[n] >= 0; n++) {
    }
    sChosen = row >= 0 && row < n ? sRow[row] : -1;
    if (sChosen >= PM64_DOJO_FIGHTS) {
        printf("[pm64] dojo: rematch picked: %s\n", kFightName[FIGHT_OF(sChosen)]);
        fflush(stdout);
    }
    evtSetValue(event, args[1], sChosen >= 0 ? 1 : 0);
    return EVT_RETURN_DONE;
}

/* out: the fighter's NPC, the boss engine's fight, its flags */
USER_FUNC(evt_pm64dj_fight) {
    EvtWord* args = event->args;
    const int code = sChosen >= 0 ? sChosen : nextFight() < PM64_DOJO_FIGHTS ? nextFight() : REMATCH(PM64_DOJO_FIGHTS - 1);
    const int k = FIGHT_OF(code);
    (void)isFirstCall;
    sFighting = code;
    sChosen = -1;
    evtSetValue(event, args[0], (EvtWord)kNpc[fighterOf(k)].npc);
    evtSetValue(event, args[1], portPm64DojoFight(k));
    /* (scaled to Mario's level, never past PM64's own; a loss no Game Over; in the ring) */
    evtSetValue(event, args[2], PM64_BOSS_FLAG_SCALE | NPC_BATTLE_LOSS_OK | PM64_BOSS_FLAG_RING);
    portDiscoverUsed(DOJO_KEY);
    printf("[pm64] dojo: %s's fight starts (engine fight %d)%s\n", kFightName[k], portPm64DojoFight(k),
           code >= PM64_DOJO_FIGHTS ? ", a rematch" : "");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static const char* const kRank[PM64_DOJO_FIGHTS] = {"the First Degree", "the Second Degree", "the Third Degree",
                                                    "the Fourth Degree", "the Diploma"};

/* in: the battle's result (1 won, 3 lost, 4 fled, 5 not set); out: the line after it */
USER_FUNC(evt_pm64dj_end) {
    static const char* const kWin[PM64_DOJO_FIGHTS] = {"pc_pm64dj_win0", "pc_pm64dj_win1", "pc_pm64dj_win2",
                                                       "pc_pm64dj_win3", "pc_pm64dj_win4"};
    EvtWord* args = event->args;
    const int result = evtGetValue(event, args[0]);
    const int code = sFighting;
    const int k = code >= 0 ? FIGHT_OF(code) : -1;
    const char* line = "pc_pm64dj_lost";
    (void)isFirstCall;
    sFighting = -1;
    if (code < 0) {
        evtSetValue(event, args[1], (EvtWord)line);
        return EVT_RETURN_DONE;
    }
    printf("[pm64] dojo: %s%s %s (battle result %d)\n", code >= PM64_DOJO_FIGHTS ? "the rematch with " : "",
           kFightName[k], result == 1 ? "won" : result == 3 ? "lost" : result == 5 ? "not fought" : "left", result);
    if (result == 1 && code < PM64_DOJO_FIGHTS) {
        recordSet(1 << k);
        portAchievementCounterBit("pm64_dojo", k);
        line = kWin[k];
        printf("[pm64] dojo: rank earned: %s\n", kRank[k]);
    } else if (result == 1) {
        int b;
        for (b = 0; b < PM64_DOJO_FIGHTS; b++) {
            if (won(b)) {
                portAchievementCounterBit("pm64_dojo", b);
            }
        }
        line = "pc_pm64dj_win5";
        printf("[pm64] dojo: a rematch won: no reward again\n");
    } else if (result == 5) {
        line = "pc_pm64dj_later";
    } else if (result == 4) {
        /* fled: as from a field enemy (npcdrv.c's fbat end), 3 s untouchable and the coins dropped */
        marioSetMutekiTime(3000);
        if (!portGameplus("rules_flee_coins")) {
            marioGetPtr()->coinDropTimer = sysMsec2Frame(3000);
        }
    }
    /* the Diploma's badge, once, from The Master (a full badge bag: the next win over him gives it) */
    if (result == 1 && k >= 2 && won(PM64_DOJO_FIGHTS - 1) && !(record() & BIT_BADGE)) {
        if (pouchGetItem(DOJO_BADGE)) {
            recordSet(BIT_BADGE);
            line = code < PM64_DOJO_FIGHTS ? kWin[PM64_DOJO_FIGHTS - 1] : "pc_pm64dj_badge";
            printf("[pm64] dojo: the Diploma's badge given (%s)\n", "Power Rush");
        } else {
            printf("[pm64] dojo: the Diploma's badge not carried (the badges full): next time\n");
            line = code < PM64_DOJO_FIGHTS ? "pc_pm64dj_win4full" : line;
        }
    }
    fflush(stdout);
    evtSetValue(event, args[1], (EvtWord)line);
    return EVT_RETURN_DONE;
}

/* LW(13) the speaker: The Master for the welcome, then whoever offers the fight */
static EVT_BEGIN(dojo_talk)
    CALL(evt_pm64dj_offer, LW(0), LW(13), LW(1), LW(2), LW(3))
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_msg_print, 0, STRING("pc_pm64dj_intro"), 0, STRING("pc_pm64_dj_master"))
    END_IF
    CALL(evt_msg_print, 0, LW(2), 0, LW(13))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_msg_select, 0, LW(3))
    CALL(evt_msg_continue)
    CALL(evt_pm64dj_pick, LW(0), LW(1))
    IF_INT_EQUAL(LW(1), 0)
        CALL(evt_msg_print, 0, STRING("pc_pm64dj_no"), 0, LW(13))
        RETURN
    END_IF
    CALL(evt_pm64dj_fight, LW(10), LW(11), LW(12))
    CALL(evt_pm64boss_battle, LW(10), LW(11), 0, LW(12), LW(1))
    IF_INT_EQUAL(LW(1), 0)
        CALL(evt_pm64dj_end, 5, LW(2))
        CALL(evt_msg_print, 0, LW(2), 0, LW(13))
        RETURN
    END_IF
    CALL(evt_npc_battle_start, LW(10))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_pm64dj_end, LW(0), LW(2))
    CALL(evt_msg_print, 0, LW(2), 0, LW(13))
    RETURN
EVT_END()

/* --- the NPCs --- */

static NpcSetupInfo sSetup[D_COUNT][2];

/* LW(0) its name, LW(1..3) where, LW(4) its turn, LW(5) its setup */
static EVT_BEGIN(dojo_spawn)
    CALL(evt_npc_entry, LW(0), STRING("c_kinopio"))
    /* (a Toad's tribe, as Rowf's: evt_npc_setup reads its animations from it) */
    CALL(evt_npc_set_tribe, LW(0), STRING("\x83\x4C\x83\x6D\x83\x73\x83\x49"))
    CALL(evt_npc_set_position, LW(0), LW(1), LW(2), LW(3))
    CALL(evt_npc_set_ry, LW(0), LW(4))
    CALL(evt_npc_setup, LW(5))
    CALL(evt_npc_set_anim, LW(0), STRING("S_1"))
    RETURN
EVT_END()

static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

/* they stand in this room now: on, Star Haven's room, no mode's run, Mario the one playing */
static int wanted(void) {
    const PortModeStatus* s = portModeStatus();
    const MarioWork* mario = marioGetPtr();
    return dojoOn() && strcmp(gp->currentMapName, DOJO_MAP) == 0 && (s->mode == PORT_MODE_NONE || s->finished) &&
           mario != NULL && mario->characterId == 0;
}

/* a spot's floor: straight down from high over it (as the story's Star Haven bosses find theirs) */
static int floorAt(float x, float z, float* y) {
    float hx, hy, hz, nx, ny, nz, dist = 1000.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, 400.0f, z, 0.0f, -1.0f, 0.0f) == NULL) {
        return 0;
    }
    *y = hy;
    return 1;
}

static void spawn(int d) {
    EventEntry* e;
    float y;
    if (!floorAt(kNpc[d].x, kNpc[d].z, &y)) {
        printf("[pm64] dojo: no floor at %d %d in %s: %s stays away\n", kNpc[d].x, kNpc[d].z, DOJO_MAP, kNpc[d].npc);
        fflush(stdout);
        return;
    }
    memset(sSetup[d], 0, sizeof(sSetup[d]));
    sSetup[d][0].name = kNpc[d].npc;
    sSetup[d][0].flags = NPC_FLAG_SHADOW_NO_COLLISION;
    sSetup[d][0].talkEvent = dojo_talk;
    e = evtEntry(dojo_spawn, 10, 0);
    if (e == NULL) {
        return;
    }
    e->lwData[0] = (EvtWord)kNpc[d].npc;
    e->lwData[1] = kNpc[d].x;
    e->lwData[2] = (EvtWord)(int)y;
    e->lwData[3] = kNpc[d].z;
    e->lwData[4] = kNpc[d].ry;
    e->lwData[5] = (EvtWord)sSetup[d];
    printf("[pm64] dojo: %s waits in %s at %d %.0f %d (next fight: %s)\n",
           d == D_CHAN ? "Chan" : d == D_LEE ? "Lee" : "The Master", DOJO_MAP, kNpc[d].x, y, kNpc[d].z,
           nextFight() < PM64_DOJO_FIGHTS ? kFightName[nextFight()] : "rematches only");
    fflush(stdout);
    if (d == D_MASTER) {
        portDiscoverReady(DOJO_KEY);
    }
}

/* each one's look on its NPC's pose for as long as the NPC stands in the field's work, wherever the sequence is (a
 * battle's start before it loads, its end, a menu): never the Toad underneath (pm64_story_aurora.c holdLooks) */
static void holdLooks(void) {
    int d;
    for (d = 0; d < D_COUNT; d++) {
        Pm64FieldLook* l = &gPortPm64FieldLooks[PM64_FIELD_LOOK_DOJO + d];
        NpcEntry* npc = gp != NULL && !gp->inBattle && strcmp(gp->currentMapName, DOJO_MAP) == 0
                            ? npcNameToPtr_NoAssert(kNpc[d].npc)
                            : NULL;
        if (npc == NULL || npc->poseId < 0) {
            l->pose = -1;
            continue;
        }
        if (!portPm64BossFieldLook(portPm64DojoFight(lookFight(d)), 0, l)) {
            l->sprite = -1;
        }
        l->pose = npc->poseId;
    }
}

/* Before the frame (marioStMain's pre hook): no longer wanted (the setting off, the ROM unlinked) gone; hidden while
 * Mario isn't free, deleted once he is (not after npcMain: its draw is queued by then) */
static int preHook(void) {
    int d;
    if (!inField()) {
        return 0;
    }
    for (d = 0; d < D_COUNT; d++) {
        NpcEntry* npc = npcNameToPtr_NoAssert(kNpc[d].npc);
        if (npc == NULL || wanted()) {
            continue;
        }
        if (marioChkCtrl()) {
            gPortPm64FieldLooks[PM64_FIELD_LOOK_DOJO + d].pose = -1;
            npcDeleteGroup(npc);
            printf("[pm64] dojo: %s gone (the dojo off here)\n", kNpc[d].npc);
            fflush(stdout);
        } else {
            npc->flags |= NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW;
        }
    }
    return 0; /* (a pre hook: nonzero would skip marioStMain) */
}

static void namesFrame(void);

static void frameHook(void) {
    int d;
    namesFrame();
    if (sFighting >= 0 && gp != NULL && (seqGetSeq() == SEQ_GAME_OVER || seqGetSeq() == SEQ_TITLE ||
                                         (seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, DOJO_MAP) != 0))) {
        sFighting = -1; /* (its script gone with no end: a Game Over, the title, another room. Not by its event's id:
                           mid-battle the field's scripts are put aside and evtCheckID doesn't see it) */
    }
    if (!inField()) {
        for (d = 0; d < D_COUNT; d++) {
            sAsked[d] = 0;
        }
        holdLooks();
        return;
    }
    if (strcmp(gp->currentMapName, DOJO_MAP) != 0) {
        for (d = 0; d < D_COUNT; d++) {
            sAsked[d] = 0;
            gPortPm64FieldLooks[PM64_FIELD_LOOK_DOJO + d].pose = -1;
        }
        return;
    }
    for (d = 0; d < D_COUNT; d++) {
        Pm64FieldLook* l = &gPortPm64FieldLooks[PM64_FIELD_LOOK_DOJO + d];
        NpcEntry* npc = npcNameToPtr_NoAssert(kNpc[d].npc);
        if (npc != NULL) {
            if (!wanted() || !portPm64BossFieldLook(portPm64DojoFight(lookFight(d)), 0, l)) {
                /* (gone or hidden at the next frame's start, preHook: still itself, or nothing without a ROM) */
                if (portPm64Linked() == PM64_NONE) {
                    l->sprite = -1;
                }
                l->pose = npc->poseId;
                continue;
            }
            l->pose = npc->poseId;
            npc->flags &= ~(NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW);
            continue;
        }
        l->pose = -1;
        if (!wanted()) {
            sAsked[d] = 0; /* (wanted again in the room: they come) */
            continue;
        }
        if (!sAsked[d] && !seqCheckSeq()) {
            sAsked[d] = 1;
            spawn(d);
        }
    }
}

/* --- texts (Paper Cut's own words; the fights' own lines are the ROM's) --- */

/* --- the names, from the player's ROM ---
 * The three lines that name Chan and Lee (the welcome, the first two asks) say them as the linked PM64 ROM does:
 * PM64's enemy names, message section 0x29: 0x68 The Master, 0x69 Chan, 0x6A Lee (the US ROM prints "The Master",
 * "Chan", "Lee"; pm64_bosses/dojo.c has the same ids), in the ROM's text language where it is the game's
 * (portPm64TextLanguage: English on the US release, the European release's own German, French or Spanish, the
 * Japanese release's with a Japanese ROM) and the menu language is that language too. The texts' own names stand
 * without a ROM (English, or the language files' for the languages below), in another language, and online or in a
 * replay (every player the same). The Master is named by no line of these. */
typedef struct {
    const char* tag;
    const char* english;
} NamedText;

static const NamedText kNamed[] = {
    {"pc_pm64dj_intro",
     "Welcome to my dojo, Mario! My students and I have come all the way from Toad Town.<p>Beat Chan, then Lee, then "
     "me in three rounds. Each win earns you a rank, all the way to my Diploma!<k>"},
    {"pc_pm64dj_ask0", "First, Chan. Ready to fight?<o>"},
    {"pc_pm64dj_ask1", "Next, Lee. Ready to fight?<o>"},
};

/* the names as the texts have them without the ROM's, by the ROM's text language (0 English, 1 German, 2 French,
 * 3 Spanish: the same in all four) and, on the Japanese release, Japanese: the Japanese ones are UNVERIFIED (no
 * Japanese PM64 ROM has been read yet: they are what port/assets/lang/ja/pm64-dojo.txt and ja_game's say); a
 * Japanese ROM's own names replace them once linked */
static const char* const kFallbackChan[2] = {"Chan", "\xE3\x83\x81\xE3\x83\xA3\xE3\x83\xB3"}; /* Chan, Japanese: chan (unverified) */
static const char* const kFallbackLee[2] = {"Lee", "\xE3\x83\xAA\xE3\x83\xBC"}; /* Lee, Japanese: rii (unverified) */

static int japaneseGame(void) {
    return PORT_GAME_ID[3] == 'J';
}

/* the ROM's name (PM64_MSG(0x29, id)) as UTF-8 in the game's text language; 0 none */
static int romName(int id, char* out, size_t size) {
    char probe[64];
    const int lang = portPm64TextLanguage();
    if (lang < 0 || portPm64MessageText(PM64_MSG(0x29, id), lang, probe, sizeof(probe)) <= 0) {
        return 0; /* (no ROM, no text in the game's language, or a letter the game's font hasn't) */
    }
    return portPm64MessageUtf8(PM64_MSG(0x29, id), lang, out, size) > 0;
}

/* in with every from replaced by to, in out */
static void replaceAll(char* out, size_t size, const char* in, const char* from, const char* to) {
    size_t n = 0;
    const size_t fl = strlen(from), tl = strlen(to);
    while (*in != '\0' && n + 1 < size) {
        if (fl > 0 && strncmp(in, from, fl) == 0 && n + tl + 1 < size) {
            memcpy(out + n, to, tl);
            n += tl;
            in += fl;
        } else {
            out[n++] = *in++;
        }
    }
    out[n] = '\0';
}

static char sTag[D_COUNT][64]; /* the tag over each one's balloon (who_speaks.h), the game's encoding */

static void setNamed(void) {
    char chan[64], lee[64], master[64], a[2048], b[2048];
    const int ja = japaneseGame();
    const int online = portStateSyncOn() || portReplayActive();
    const int lang = portPm64TextLanguage();
    /* (the menu language is the ROM's text language: 0..3 English, German, French, Spanish; the Japanese release's
       is 5) */
    const int same = !online && lang >= 0 && portTrLanguage() == (ja ? 5 : lang);
    const char* fChan = kFallbackChan[ja ? 1 : 0];
    const char* fLee = kFallbackLee[ja ? 1 : 0];
    int i;
    const int fromChan = same && romName(0x69, chan, sizeof(chan));
    const int fromLee = same && romName(0x6A, lee, sizeof(lee));
    if (!fromChan) {
        snprintf(chan, sizeof(chan), "%s", fChan);
    }
    if (!fromLee) {
        snprintf(lee, sizeof(lee), "%s", fLee);
    }
    /* (the tags: the names the lines say; The Master's the ROM's where theirs are, else the language files') */
    portTextForGame(chan, sTag[D_CHAN], sizeof(sTag[D_CHAN]));
    portTextForGame(lee, sTag[D_LEE], sizeof(sTag[D_LEE]));
    if (same && romName(0x68, master, sizeof(master))) {
        portTextForGame(master, sTag[D_MASTER], sizeof(sTag[D_MASTER]));
    } else {
        snprintf(sTag[D_MASTER], sizeof(sTag[D_MASTER]), "%s", portTrGame("The Master"));
    }
    printf("[pm64] dojo: its lines name Chan \"%s\" (%s) and Lee \"%s\" (%s)\n", chan, fromChan ? "the ROM's" : "own",
           lee, fromLee ? "the ROM's" : "own");
    fflush(stdout);
    for (i = 0; i < (int)(sizeof(kNamed) / sizeof(kNamed[0])); i++) {
        replaceAll(a, sizeof(a), portPgTr(kNamed[i].english), fChan, chan);
        replaceAll(b, sizeof(b), a, fLee, lee);
        portModsSetMessage(kNamed[i].tag, portGameLayout(b, 30, 3));
    }
}

/* the speaker tag's name for one of the three (who_speaks.h), NULL another NPC */
static const char* speakerName(const char* npc) {
    int d;
    for (d = 0; d < D_COUNT; d++) {
        if (strcmp(npc, kNpc[d].npc) == 0) {
            return sTag[d];
        }
    }
    return NULL;
}

/* the names again when the language, the link or the mode changed */
static void namesFrame(void) {
    static int sKey = -1;
    const int key = portTrLanguage() | (portPm64Linked() << 8) | ((portPm64TextLanguage() + 1) << 12) |
                    ((portStateSyncOn() || portReplayActive()) << 16);
    if (key != sKey) {
        sKey = key;
        setNamed();
    }
}

static const PortPgText kTexts[] = {
    {"pc_pm64dj_ask2", "Now you face me, Mario. Ready for the first round?<o>", 1},
    {"pc_pm64dj_ask3", "The second round, then. I won't hold back this time. Ready?<o>", 1},
    {"pc_pm64dj_ask4", "The third and last round. Show me everything! Ready?<o>", 1},
    {"pc_pm64dj_ask5", "You hold my Diploma, Mario. Which round will it be?<o>", 1},
    {"pc_pm64dj_rows", "Fight!|Not now", 2},
    /* (The Master's choice: his next round first, then those won, newest first) */
    {"pc_pm64dj_rounds2", "Round 2|Round 1|Not now", 2},
    {"pc_pm64dj_rounds3", "Round 3|Round 2|Round 1|Not now", 2},
    /* (Chan's and Lee's rematches, in their own words) */
    {"pc_pm64dj_re0", "Back for a rematch? My shell spins faster than ever! Ready?<o>", 1},
    {"pc_pm64dj_re1", "A rematch? I've been practicing my disguises! Ready?<o>", 1},
    {"pc_pm64dj_no", "Train hard, and come back any time!<k>", 1},
    {"pc_pm64dj_later", "The dojo can't fight just now. Come back later!<k>", 1},
    {"pc_pm64dj_win0", "Well fought! That earns you the First Degree.<k>", 1},
    {"pc_pm64dj_win1", "Splendid! That earns you the Second Degree.<k>", 1},
    {"pc_pm64dj_win2", "You beat me! That earns you the Third Degree.<k>", 1},
    {"pc_pm64dj_win3", "Again! That earns you the Fourth Degree.<k>", 1},
    {"pc_pm64dj_win4", "Incredible! You have mastered my teachings. My Diploma is yours, and this badge with it.<k>",
     1},
    {"pc_pm64dj_win4full",
     "Incredible! You have mastered my teachings. My Diploma is yours.<p>I have a badge for you too, but you can't "
     "carry another. Beat me again for it!<k>",
     1},
    {"pc_pm64dj_win5", "Still sharp, Mario! Come back any time.<k>", 1},
    {"pc_pm64dj_badge", "Still sharp! And here is the badge that goes with my Diploma.<k>", 1},
    {"pc_pm64dj_lost", "Not bad! Rest up, and try again.<k>", 1},
};

void portPm64DojoInit(void) {
    (void)settingOn(); /* (its setting declared) */
    portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
    portWhoSpeaksAddNamer(speakerName);
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_marioStMain, (void*)preHook);
}
