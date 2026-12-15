/* Sorry, Mario (port/include/port/sorry.h): after the story, Doopliss on Creepy Steeple's top floor and Beldam and
 * Marilyn in Twilight Town, each with an apology of Paper Cut's own and Goombella's Tattle of them. Both backends
 * (the field's NPCs and talks are the game's). */
#include "port/sorry.h"

#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/mode_leave.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/superluigi.h"
#include "port/superluigi_lang.h" /* portSlSetMessage */
#include "port/tr.h"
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
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "party.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

enum { DOOPLISS, BELDAM, MARILYN, WHO_COUNT };

#define NPC_DOOPLISS "pc_sorry_doopliss"
#define NPC_BELDAM "pc_sorry_beldam"
#define NPC_MARILYN "pc_sorry_marilyn"

typedef struct Who {
    const char* npc;
    const char* map;
    const char* model;
    const char* tribe; /* the game's own (npc_data.c), in its Shift-JIS: the poses, sounds and talk reach */
    int x, y, z;       /* where it stands (on the floor found under it) */
    int ry;            /* the way it faces until talked to (90 east, 270 west) */
    const char* stand; /* its poses while it waits and talks (its tribe's own) */
    const char* talk;
    int flag;          /* the apology heard on this file */
    const char* env;   /* tests: "x,y,z" elsewhere */
} Who;

static const Who kWho[WHO_COUNT] = {
    /* Creepy Steeple's top floor (jin_04): on his own rug, before the gravestone and beside his rocking chair, a step
       from the stairs where he first stood and spoke to Mario (jin_04.c ranperu_init: 110 695 -85; there he stood in
       the chair, the stills); Mario comes up by the jump stand (-75 670 50). His stage pose S_2/T_2, as he talked
       there */
    {NPC_DOOPLISS, "jin_04", "c_ranpel", "\x83\x89\x83\x93\x83\x79\x83\x8B" /* ランペル */, 70, 670, -30, 270, "S_2",
     "T_2", PORT_GSWF_PG_SORRY_DOOPLISS, "TTYD_SORRY_SPOT_DOOPLISS"},
    /* Twilight Town's west square (usu_00): the sisters side by side east of the middle, off the way across it (at
       the epilogue's spots, 75 0 120 and 60 0 80, Marilyn hid a villager and stood in the way to Beldam; at 130 and
       190 the square's front tree hid Marilyn's talk), clear of the newsletter's reader (60 0 120), Vivian at home
       (-300 0 0) and the villagers' walks */
    {NPC_BELDAM, "usu_00", "c_majyorin", "\x83\x7D\x83\x57\x83\x87\x83\x8A\x83\x93" /* マジョリン */, 80, 0, 40, 270,
     "MJR_S_1", "MJR_T_1", PORT_GSWF_PG_SORRY_BELDAM, "TTYD_SORRY_SPOT_BELDAM"},
    {NPC_MARILYN, "usu_00", "c_maririn", "\x83\x7D\x83\x8A\x83\x8A\x83\x93" /* マリリン */, 135, 0, 40, 270, "MRR_S_1",
     "MRR_T_1", PORT_GSWF_PG_SORRY_MARILYN, "TTYD_SORRY_SPOT_MARILYN"},
};

/* --- where things stand ------------------------------------------------------------------------------------- */

static int mapHasAny(const char* map) {
    int i;
    for (i = 0; i < WHO_COUNT; i++) {
        if (strcmp(kWho[i].map, map) == 0) {
            return 1;
        }
    }
    return 0;
}

/* why not now (English, the log's), or NULL: they're due */
static const char* notDue(void) {
    const MarioWork* mario = marioGetPtr();
    if (gp == NULL || swByteGet(0) < STORY_STG9_02_RETURN_TO_ROGUEPORT) {
        return "not yet (the story)";
    }
    if (portReplayActive()) {
        return "off (a replay)";
    }
    if (portStateSyncOn()) {
        return "off (online)";
    }
#ifdef PORT_MODS
    if (portModeLeaveName() != NULL) { /* (the modes are Aurora's: headless runs none) */
        return "off (a mode runs)";
    }
#endif
    if (mario == NULL || mario->characterId != 0) {
        return "off (not Mario's own turn)";
    }
    return NULL;
}

static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

/* --- texts (Paper Cut's own; translated by the lang tables, port/assets/lang/<code>/sorry.txt) ----------------- */

#define TATTLE_DOOPLISS_EN                                                                                            \
    "That's Doopliss. He's the one who stole your name and your body, and took your place on our adventure!<p>"       \
    "Looks like he's been hiding up here ever since, rehearsing an apology.<p>Honestly? I think he means it. He's "  \
    "just way too dramatic to say it like a normal person.<k>"
#define TATTLE_BELDAM_EN                                                                                              \
    "That's Beldam, the oldest of the Shadow Sirens. She bossed Vivian around and tried to stop us everywhere we "   \
    "went!<p>She promised Vivian she'd never be mean to her again. I guess saying sorry to you is part of the "       \
    "deal.<p>She's trying SO hard not to look like she means it... but I think she kinda does!<k>"
#define TATTLE_MARILYN_EN                                                                                             \
    "That's Marilyn, the middle Shadow Siren. She's super strong and super quiet. She mostly just grunts.<p>She "    \
    "zapped us with lightning plenty of times, but look at her now! She can't even look you in the eye.<p>I think "  \
    "that's a Marilyn apology, Mario. From her, that's a lot!<k>"

static const char* const kLines[][2] = {
    /* Doopliss: sulky first, then the big theatrical apology. (Vivian's lines: evt_msg_print_party reads the tag with
       her suffix, "_viv") */
    {"pc_sorry_dp_00",
     "Oh. It's you. The REAL Mario. Great. Just great.<p>Go on, then. Laugh at the guy who lost his big starring "
     "role.<k>"},
    {"pc_sorry_dp_01",
     "...You're not laughing? Hmph. Then I suppose I'll have to say it.<p>Ahem! I, the great Doopliss, am... am... "
     "SORRY! For stealing your name, your body, your friends and your whole show!<p>There! I said it! And I'm never "
     "saying it again, so don't ask for an encore!<k>"},
    {"pc_sorry_dp_viv",
     "And you, Vivian... I called you a traitor back there. That was a cheap line, even for me.<k>"},
    {"pc_sorry_dp_r_viv", "...Thank you, Doopliss. That's the nicest thing you've ever said.<k>"},
    {"pc_sorry_dp_02",
     "What, you want an encore? Forget it! That apology was a one-night-only show!<p>...OK, fine. I'm still sorry. "
     "Now shoo! I'm rehearsing!<k>"},
    /* Beldam: grudging, haughty */
    {"pc_sorry_bd_00",
     "Well, well. If it isn't the mustached meddler himself.<p>Hmph! Don't look at me like that. I'm only here "
     "because Vivian made me promise to be... nicer.<k>"},
    {"pc_sorry_bd_01",
     "So. I am... s-s... sor... Ugh! SORRY! There! For the ice, the Super Bombomb, the Shadow Queen... all of "
     "it.<p>And if you tell anyone I said that, I'll freeze your mustache solid!<k>"},
    {"pc_sorry_bd_viv",
     "And Vivian, darling... I haven't been mean to you once all week. Not even a tiny bit. You saw that, didn't "
     "you?<k>"},
    {"pc_sorry_bd_r_viv", "I saw, Beldam. Keep it up, OK?<k>"},
    {"pc_sorry_bd_02",
     "What? I've already apologized! Once is more than any meddler deserves.<p>...Hmph. Are you eating well? Not "
     "that I care.<k>"},
    /* Marilyn: grunts */
    {"pc_sorry_mr_00", "Nnnngh...<p>Nngh. Nnnngh nngh...<p>...S-sowwy.<k>"},
    {"pc_sorry_mr_r_viv",
     "Marilyn means it, Mario. She told me she felt bad about zapping you. ...Well, she grunted it. I could "
     "tell.<k>"},
    {"pc_sorry_mr_02", "Nngh! Nnngh nngh!<k>"},
    /* (Goombella's field Tattle of an NPC of ours: its name as the tag, qol.h) */
    {NPC_DOOPLISS, TATTLE_DOOPLISS_EN},
    {NPC_BELDAM, TATTLE_BELDAM_EN},
    {NPC_MARILYN, TATTLE_MARILYN_EN},
};

/* a message of ours: the mods' table laid out as the game's (Aurora); headless keeps it in the friends' table, which
   msgSearch also reads (dark_boo_pc.c's) */
static void setMessage(const char* tag, const char* text) {
#ifdef PORT_MODS
    portModsSetMessage(tag, text);
#else
    portSlSetMessage(tag, text);
#endif
}

/* every text, in the menu language now (set again at each talk: a language changed meanwhile) */
static void setTexts(void) {
    size_t i;
    for (i = 0; i < sizeof(kLines) / sizeof(kLines[0]); i++) {
#ifdef PORT_MODS
        setMessage(kLines[i][0], portGameLayout(portTrMessage(kLines[i][1]), 30, 3));
#else
        setMessage(kLines[i][0], portTrMessage(kLines[i][1]));
#endif
    }
}

/* --- the talks ---------------------------------------------------------------------------------------------- */

static int sTalking;

static int whoByNpc(const char* name) {
    int i;
    for (i = 0; i < WHO_COUNT; i++) {
        if (strcmp(kWho[i].npc, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* in: who; out: 0 the apology (its first talk on this file), 1 said already; 1 Vivian is the partner out (hers,
   not one of Luigi's partners in her place) */
static USER_FUNC(evt_sorry_talk) {
    const int who = evtGetValue(event, event->args[0]);
    const int said = who >= 0 && who < WHO_COUNT && swGet(kWho[who].flag);
    const int vivian = marioGetParty() == PARTY_MEMBER_VIVIAN && portSlFriendInSlot(PARTY_MEMBER_VIVIAN) == NULL;
    (void)isFirstCall;
    setTexts();
    sTalking = 1;
    evtSetValue(event, event->args[1], said);
    evtSetValue(event, event->args[2], vivian);
    printf("[sorry] talk: %s: %s%s\n", who >= 0 && who < WHO_COUNT ? kWho[who].npc : "?",
           said ? "said already" : "the apology", vivian ? ", Vivian out" : "");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: who; the apology heard (kept on the file) */
static USER_FUNC(evt_sorry_said) {
    const int who = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (who >= 0 && who < WHO_COUNT) {
        swSet(kWho[who].flag);
        printf("[sorry] apology heard: %s\n", kWho[who].npc);
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* in: who; the talk is over (its poses back to its own) */
static USER_FUNC(evt_sorry_end) {
    const int who = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    sTalking = 0;
    printf("[sorry] talk over: %s\n", who >= 0 && who < WHO_COUNT ? kWho[who].npc : "?");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* Doopliss: sulking where he sits (the pose he was left in, beaten: jin_04.c, las_09.c D_2/T_4), then up on his
   stairs for the show (his stage pose there, S_2/T_2) */
static EVT_BEGIN(dp_talk)
    CALL(evt_sorry_talk, DOOPLISS, LW(1), LW(2))
    IF_INT_EQUAL(LW(1), 0)
        CALL(evt_npc_set_autotalkpose, STRING(NPC_DOOPLISS), STRING("D_2"), STRING("T_4"))
        CALL(evt_npc_set_anim, STRING(NPC_DOOPLISS), STRING("D_2"))
        CALL(evt_msg_print, 0, STRING("pc_sorry_dp_00"), 0, STRING(NPC_DOOPLISS))
        CALL(evt_npc_set_autotalkpose, STRING(NPC_DOOPLISS), STRING("S_2"), STRING("T_2"))
        CALL(evt_npc_set_anim, STRING(NPC_DOOPLISS), STRING("S_2"))
        CALL(evt_msg_print, 0, STRING("pc_sorry_dp_01"), 0, STRING(NPC_DOOPLISS))
        IF_INT_EQUAL(LW(2), 1)
            CALL(evt_msg_print, 0, STRING("pc_sorry_dp_viv"), 0, STRING(NPC_DOOPLISS))
            CALL(evt_msg_print_party, STRING("pc_sorry_dp_r"))
        END_IF
        CALL(evt_sorry_said, DOOPLISS)
    ELSE
        CALL(evt_msg_print, 0, STRING("pc_sorry_dp_02"), 0, STRING(NPC_DOOPLISS))
    END_IF
    CALL(evt_sorry_end, DOOPLISS)
    RETURN
EVT_END()

static EVT_BEGIN(bd_talk)
    CALL(evt_sorry_talk, BELDAM, LW(1), LW(2))
    IF_INT_EQUAL(LW(1), 0)
        CALL(evt_msg_print, 0, STRING("pc_sorry_bd_00"), 0, STRING(NPC_BELDAM))
        CALL(evt_msg_print, 0, STRING("pc_sorry_bd_01"), 0, STRING(NPC_BELDAM))
        IF_INT_EQUAL(LW(2), 1)
            CALL(evt_msg_print, 0, STRING("pc_sorry_bd_viv"), 0, STRING(NPC_BELDAM))
            CALL(evt_msg_print_party, STRING("pc_sorry_bd_r"))
        END_IF
        CALL(evt_sorry_said, BELDAM)
    ELSE
        CALL(evt_msg_print, 0, STRING("pc_sorry_bd_02"), 0, STRING(NPC_BELDAM))
    END_IF
    CALL(evt_sorry_end, BELDAM)
    RETURN
EVT_END()

static EVT_BEGIN(mr_talk)
    CALL(evt_sorry_talk, MARILYN, LW(1), LW(2))
    IF_INT_EQUAL(LW(1), 0)
        CALL(evt_msg_print, 0, STRING("pc_sorry_mr_00"), 0, STRING(NPC_MARILYN))
        IF_INT_EQUAL(LW(2), 1)
            CALL(evt_msg_print_party, STRING("pc_sorry_mr_r"))
        END_IF
        CALL(evt_sorry_said, MARILYN)
    ELSE
        CALL(evt_msg_print, 0, STRING("pc_sorry_mr_02"), 0, STRING(NPC_MARILYN))
    END_IF
    CALL(evt_sorry_end, MARILYN)
    RETURN
EVT_END()

static EvtWord* const kTalks[WHO_COUNT] = {dp_talk, bd_talk, mr_talk};

/* --- the NPCs ------------------------------------------------------------------------------------------------ */

static USER_FUNC(evt_sorry_setup);
static int sSpawns;

/* LW(0) the name, LW(1) the model, LW(2) the tribe, LW(3..5) where, LW(6) the way it faces, LW(7) its stand pose,
   LW(8) its talk pose */
static EVT_BEGIN(sorry_spawn)
    CALL(evt_npc_entry, LW(0), LW(1))
    CALL(evt_npc_set_tribe, LW(0), LW(2))
    CALL(evt_npc_set_position, LW(0), LW(3), LW(4), LW(5))
    CALL(evt_npc_set_ry, LW(0), LW(6))
    CALL(evt_npc_set_autotalkpose, LW(0), LW(7), LW(8))
    CALL(evt_npc_set_anim, LW(0), LW(7))
    CALL(evt_sorry_setup, LW(0))
    RETURN
EVT_END()

/* set up by hand (dark_boo_pc.c's: the talk and flags; the tribe gives its body and reach) */
static USER_FUNC(evt_sorry_setup) {
    const char* name = (const char*)evtGetValue(event, event->args[0]);
    NpcEntry* npc = name != NULL ? npcNameToPtr_NoAssert(name) : NULL;
    const int who = name != NULL ? whoByNpc(name) : -1;
    (void)isFirstCall;
    if (npc == NULL || who < 0) {
        return EVT_RETURN_DONE;
    }
    npc->flags |= NPC_FLAG_NO_WALL_HIT | NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_MOVE_ANIM | NPC_FLAG_TALK_ANIM;
    npc->talkEvt = kTalks[who];
    printf("[sorry] set %s in %s at %.0f %.0f %.0f (%d this visit)\n", kWho[who].npc, gp->currentMapName,
           npc->position.x, npc->position.y, npc->position.z, ++sSpawns);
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

static void spawn(int who) {
    const Who* w = &kWho[who];
    const char* test = getenv(w->env);
    int x = w->x, y = w->y, z = w->z;
    float floorY;
    EventEntry* e;
    if (test != NULL && sscanf(test, "%d,%d,%d", &x, &y, &z) != 3) {
        x = w->x, y = w->y, z = w->z;
    }
    floorY = floorAt((float)x, (float)y, (float)z);
    if (floorY < -1e8f) {
        printf("[sorry] no floor at %d %d %d in %s: %s not set\n", x, y, z, w->map, w->npc);
        fflush(stdout);
        return;
    }
    e = evtEntry(sorry_spawn, 10, 0);
    if (e == NULL) {
        return;
    }
    e->lwData[0] = (EvtWord)w->npc;
    e->lwData[1] = (EvtWord)w->model;
    e->lwData[2] = (EvtWord)w->tribe;
    e->lwData[3] = x;
    e->lwData[4] = (EvtWord)(int)floorY;
    e->lwData[5] = z;
    e->lwData[6] = w->ry;
    e->lwData[7] = (EvtWord)w->stand;
    e->lwData[8] = (EvtWord)w->talk;
}

/* --- the frame ---------------------------------------------------------------------------------------------- */

static char sMap[16];
static int sAsked, sRoomFrames;

/* the field's frame (marioStMain's post hook) */
static void frameHook(void) {
    int i;
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        if (gp == NULL || seqGetSeq() != SEQ_BATTLE) {
            sMap[0] = '\0'; /* (a file left, a map change: the next room starts afresh; a battle keeps the room) */
        }
        return;
    }
    if (!inField()) {
        return;
    }
    if (strcmp(sMap, gp->currentMapName) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sAsked = 0;
        sTalking = 0;
        sSpawns = 0;
        sRoomFrames = 0;
        if (mapHasAny(sMap)) {
            const char* why = notDue();
            printf("[sorry] in %s: %s\n", sMap, why != NULL ? why : "they wait here");
            fflush(stdout);
        }
    }
    sRoomFrames++;
    if (sAsked || !mapHasAny(sMap)) {
        return;
    }
    /* (a moment after the room's own NPCs are in, Mario free: not over a scene of the room's) */
    if (sRoomFrames < 30 || seqCheckSeq() || !marioChkCtrl()) {
        return;
    }
    sAsked = 1;
    if (notDue() != NULL) {
        return;
    }
    setTexts();
    for (i = 0; i < WHO_COUNT; i++) {
        if (strcmp(kWho[i].map, sMap) == 0 && npcNameToPtr_NoAssert(kWho[i].npc) == NULL) {
            spawn(i);
        }
    }
}

void portSorryRegister(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
