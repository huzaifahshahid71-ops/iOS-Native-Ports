/* How Luigi's partners join (port/luigi_join.h): in Rogueport, where
 * the game itself puts each friend beside Luigi in his story window (rels/gor/src/gor_0{0,1,3,4}.c luigi_npcEnt).
 *
 * - In his window, the game's own NPC stands there: his talk event is wrapped (the NPC's talkEvt swapped, once the
 *   room has set him up, for one of ours that runs the game's first: its luigi_npc_0N line plays unchanged), then
 *   his offer and the game's yes/no window. Yes: portLuigiJoin (the joined bit, the partner fanfare and "<name>
 *   joined your party!", put out at the field's next free frame). Join regardless: his host needn't
 *   have joined; until he has, the friend's host job opens no story gate (portLuigiHostJobAllowed). The not-yet
 *   line is left only for a friend who can't join with the setting on (an Archipelago lock). Once he has joined,
 *   the game's NPC of him steps away (as the game's own scenes put an NPC away: under the floor), and comes back
 *   with the setting off.
 * - After his window, until he joins: a wait NPC of ours at the same spot, in the same map, with the same NPC name
 *   and tribe (his disc model, S_1 and T_1), so Goombella's Tattle of him is the game's own text in every language;
 *   it talks as above (the game's line of him, then the offer). Spawned in a marioStMain hook, hidden while Mario
 *   isn't free and deleted once he is when no longer wanted (pm64_npcs_aurora.c's pattern). It is set up by hand,
 *   never through evt_npc_setup: a game name there gets the area's battle info 0, whose roll moves the random
 *   numbers of the fights after it (evt_npc.c's portWorldNpcIsOurs note).
 * - Blooey's second NPC (キック２, sooty, from STORY_STG7_20) gets the same offer while Blooey hasn't joined.
 * - Patty (the disc's unused sixth) has no window: his NPC (ours, pc_lp_patty) waits in tik_07 from the start; his
 *   Tattle is ours.
 * - Open world (open_world.h): every friend waits from the start.
 * - Luigi points at them: in a friend's window, after Luigi's own talk, one line of ours while that friend hasn't
 *   joined.
 * - "Luigi's partners from the start" (luigi_met_all): all join at once, quietly ("start").
 *
 * Nothing here with the setting off: the game's NPCs talk as on the disc and no wait NPC stands. Never in a replay,
 * a mode's lent loadout (portPm64JoinHeld) or an online guest's game (the host's world decides). */
#include "port/luigi_join.h"
#include "port/luigi_setting.h"
#include "port/discover.h"
#include "port/hook_list.h"
#include "port/luigi.h"
#include "port/members.h"
#include "port/mod_host.h"
#include "port/open_world.h"
#include "port/pm64.h"
#include "port/postgame_extra.h"
#include "port/qol.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/superluigi.h"
#include "port/superluigi_lang.h" /* portSlSetMessage */
#include "port/tr.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_snd.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* --- the friends' NPC names (Shift-JIS, as the game's are compiled on every release) --- */

#define NAME_KICK "\x83\x4C\x83\x62\x83\x4E"                       /* キック: Blooey */
#define NAME_KICK2 "\x83\x4C\x83\x62\x83\x4E\x82\x51"              /* キック２: Blooey, sooty (from STG7_20) */
#define NAME_CHERRY "\x83\x60\x83\x46\x83\x8A\x81\x5B"             /* チェリー: Jerry */
#define NAME_TORUKU "\x83\x67\x83\x8B\x83\x4E"                     /* トルク: Torque */
#define NAME_RAKUGAN "\x83\x89\x83\x4E\x83\x4B\x83\x93"            /* ラクガン: Hayzee */
#define NAME_SCREAM "\x83\x58\x81\x45\x83\x4E\x83\x8A\x81\x5B\x83\x7E" /* ス・クリーミ: Screamy */
#define NAME_LUIGI "\x83\x8B\x83\x43\x81\x5B\x83\x57"              /* ルイージ */
#define TRIBE_HANNYA "\x83\x6E\x83\x93\x83\x6A\x83\x83\x81\x5B"    /* ハンニャー: the Spania's tribe (Patty's rig) */
#define NAME_PATTY "pc_lp_patty"                                   /* (ours: the game has none for him) */

static const char* const kNames[PORT_SL_FRIENDS] = {"", "Blooey", "Jerry", "Torque", "Hayzee", "Screamy", "Patty"};

static const char* nameOf(int f) {
    return f > 0 && f < PORT_SL_FRIENDS ? kNames[f] : "?";
}

/* --- where each waits: kLuigiWaitSpots[] --- */

/* The room, x y z (y: the floor is looked up from 60 over it), facing (evt_npc_set_ry_lr: 0 left, 1 right), his
 * story window (the game's own NPC of him stands there from lo to hi; the wait NPC after hi), the NPC's name, model
 * and tribe, and the place in words (the log, the Party tab's card, the Journal's Show me).
 *
 * The five stand at the game's own spot of them (rels/gor/src/gor_0x.c, *_init). Each is checked against
 * every later scene in its map (gor_00/01/03/04: the ch8 crowd, the ending, the Shadow Sirens); a spot that collides
 * moves to the nearest clear floor in the same map, here, with a note. Patty's (tik_07, no game spot) is a first
 * pick on the room's open floor off its paths: west of the middle, clear of the chest (-550 0 100), the big block
 * (-300 100 -50) and the drop-in at 100 300 0. Checked headless: the first pick, -380 0 140, is up
 * a step Mario can't walk onto from the room's middle; -200 0 150 is reached from the entry on foot. */
typedef struct WaitSpot {
    const char* map;
    short x, y, z;
    signed char lr;
    short lo, hi;
    const char* npc;
    const char* model;
    const char* tribe;
    const char* where;
} WaitSpot;

static const WaitSpot kLuigiWaitSpots[PORT_SL_FRIENDS] = {
    {NULL, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, ""},
    {"gor_01", 420, 0, 300, 0, STORY_STG2_25_AFTER_THE_BOSS_BATTLE, STORY_STG3_31_GRUBBAS_PLANS, NAME_KICK,
     "c_lp_gesso", NAME_KICK, "Rogueport's plaza"},
    {"gor_03", 480, 0, -20, 0, STORY_STG3_32_BOSS_BATTLE, STORY_STG4_15_04_SHADOW_SIRENS_AND_DOOPLISS, NAME_CHERRY,
     "c_lp_bom", NAME_CHERRY, "Rogueport's west side"},
    {"gor_01", 160, 0, -240, 0, STORY_STG4_15_05_PEACH_X_NAUT_PHD_REPORT, STORY_STG5_42_PIRATES_VS_X_NAUTS, NAME_TORUKU,
     "c_lp_met", NAME_TORUKU, "Rogueport's plaza"},
    {"gor_00", 460, 15, -210, 0, STORY_STG5_43_X_NAUTS_RETREAT, STORY_STG6_53_THE_REAL_GARNET_STAR, NAME_RAKUGAN,
     "c_lp_pansy", NAME_RAKUGAN, "Rogueport Harbor"},
    {"gor_04", 105, 0, 120, 0, STORY_STG6_54_WELCOME_BACK, STORY_STG7_19_THE_DOOR_TO_LORD_CRUMP, NAME_SCREAM,
     "c_lp_moa", NAME_SCREAM, "Rogueport Station"},
    {"tik_07", -200, 0, 150, 1, 0, 0, NAME_PATTY, "c_lp_hannya", TRIBE_HANNYA, "Rogueport Sewers"},
};

/* the game's own NPCs whose talk is wrapped: each friend's in his window, and Luigi's beside them (his pointer) */
typedef struct GameNpc {
    const char* map;
    const char* name;
    signed char friendId; /* 0: Luigi */
} GameNpc;

static const GameNpc kGameNpcs[] = {
    {"gor_01", NAME_KICK, PORT_SL_FRIEND_BLOOEY},     {"gor_01", NAME_KICK2, PORT_SL_FRIEND_BLOOEY},
    {"gor_01", NAME_TORUKU, PORT_SL_FRIEND_TORQUE},   {"gor_03", NAME_CHERRY, PORT_SL_FRIEND_JERRY},
    {"gor_00", NAME_RAKUGAN, PORT_SL_FRIEND_HAYZEE},  {"gor_04", NAME_SCREAM, PORT_SL_FRIEND_SCREAMY},
    {"gor_00", NAME_LUIGI, 0},                        {"gor_01", NAME_LUIGI, 0},
    {"gor_03", NAME_LUIGI, 0},                        {"gor_04", NAME_LUIGI, 0},
};
#define GAME_NPCS ((int)(sizeof(kGameNpcs) / sizeof(kGameNpcs[0])))
#define WAIT_INDEX 100 /* a talk's index: 0.. a kGameNpcs entry, WAIT_INDEX + f a wait NPC of f */

/* --- the gate --- */

static int* metAllSetting(void) {
    static int* sAll;
    if (sAll == NULL) {
        sAll = portSettingsDeclare("luigi_met_all", 0, 0, 1); /* (luigi_partners.cpp's sub-row) */
    }
    return sAll;
}

/* the feature on in this game now: the setting, and not a replay, a lent loadout or an online guest */
static int on(void) {
    return portLuigiPartnersSetting() > 0 && !portReplayActive() && !portStateSyncCoopGuest() && !portPm64JoinHeld();
}

static int engineOf(int f) {
    return portMemberEngine(portMemberOfLuigi(f));
}

static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

static int story(void) {
    return swByteGet(0);
}

/* --- texts (Paper Cut's own; translated by the lang tables, port/assets/lang/<code>/luigi-join-070.txt) --- */

/* a message of ours under tag: the mods' table, laid out as the game's (Aurora); headless (no mods, nothing drawn)
   keeps it in the friends' own table, which msgSearch also reads (luigi_partners_pc.c portSlPartnerMsg) */
static void setMessage(const char* tag, const char* text) {
#ifdef PORT_MODS
    portModsSetMessage(tag, text);
#else
    portSlSetMessage(tag, text);
#endif
}

static void setText(const char* tag, const char* utf8) {
#ifdef PORT_MODS
    setMessage(tag, portGameLayout(utf8, 30, 3));
#else
    setMessage(tag, utf8);
#endif
}

/* his offer: Luigi the one playing (a reunion; no name in it: msgSearch swaps Luigi's and Mario's names in a
   message then), anyone else ("Mario" there: the pick's name put in by msgSearch, Peach's or Bowser's) */
static const char* const kAskLuigi[PORT_SL_FRIENDS] = {
    "",
    "Hey, it's you! You came back for me! Our trip through the Waffle Kingdom was the best. Can I come along "
    "this time too?<o>",
    "Hey, it's you! You came back for me! My fuse has been sizzling ever since our last adventure. Ready for "
    "another one?<o>",
    "Hey, it's you! You came back for me! This old shell still has plenty of spin in it. Shall I come along?<o>",
    "Oh, it's you! You came back for me! I've been blooming for another adventure. Shall I come along?<o>",
    "Boo! Ha ha, it's you! You came back for me! Ready to give everyone a fright again? Take me along!<o>",
    "Hey, it's you! You came back for me! This time, put me in the story, OK? Let me come along!<o>",
};
static const char* const kAskOther[PORT_SL_FRIENDS] = {
    "",
    "You're Luigi's pal, right? Hi, Mario! Any friend of his is a friend of mine. Mind if I tag along?<o>",
    "Hey there, Mario! Luigi's buddy is my buddy. I'm itching to blow something up. Take me with you?<o>",
    "Luigi's friend, huh? Then you're all right by me, Mario. My shell's tough. Need a hand?<o>",
    "Oh my, Luigi's friend! Hello, Mario! I've been rooted here so long... Could I come along?<o>",
    "Boo! Ha ha, got you! You're Luigi's pal Mario, right? Let me tag along. I'll keep things spooky!<o>",
    "You're Luigi's pal, Mario? Then let me spin along with you. I'll make it into a story yet!<o>",
};
/* when he can't join though the setting is on (join regardless: never for his host; his kind locked on
   an Archipelago slot) */
static const char* const kNotYet[PORT_SL_FRIENDS] = {
    "",
    "My tentacles aren't ready for the road yet. Come find me later!<k>",
    "My fuse isn't ready for the road yet. Come find me later!<k>",
    "My shell needs a little more polish first. Come find me later!<k>",
    "My petals aren't ready for the road yet. Come find me later!<k>",
    "I'm not ready to haunt the road yet. Come find me later!<k>",
    "I'm still getting my spin up. Come find me later!<k>",
};
static const char* const kGo[PORT_SL_FRIENDS] = {
    "",
    "Yippee! Let's go!<k>",
    "Kaboom! Let's roll!<k>",
    "All right! Let's get rolling!<k>",
    "Lovely! Off we go!<k>",
    "Hee hee! Let's go scare someone!<k>",
    "Whee! Let's spin!<k>",
};
/* Patty's own line before his offer (he has no game line), and Goombella's Tattle of him */
#define PATTY_HELLO                                                                                                   \
    "Luigi told everyone about the others... I was there too, you know! Nobody ever put me in his book.<k>"
#define PATTY_TATTLE                                                                                                  \
    "That's Patty. He's a Spania...\nsort of. All those colorful rings,\nstacked up like a burger!\n<k>\n<p>\n"   \
    "He says he went on an adventure\nwith Luigi, but he's not in any\nof Luigi's stories. Poor guy.\n<k>"
#define POINT_LINE "Oh, and my pal %s is hanging around here. Go say hi!<k>"
#define JOINED_LINE "%s joined your party!<k>"

/* f's name in the menu language, for a message (portTrMessage: UTF-8) */
static const char* nameShown(int f) {
    return portTrMessage(nameOf(f));
}

static void setAskTexts(int f) {
    char rows[300];
    setText("pc_lj_ask", portTrMessage(portLuigiJoinVariant() ? kAskLuigi[f] : kAskOther[f]));
    /* (PM64's partners' rows: the same words, already in every language) */
    snprintf(rows, sizeof(rows), "<select 0 1 %d 89>\n%s\n%s", 300, portTrMessage("Come along"),
             portTrMessage("Not now"));
    setMessage("pc_lj_rows", rows);
    setText("pc_lj_go", portTrMessage(kGo[f]));
}

static void setJoinedText(int f) {
    char line[160];
    snprintf(line, sizeof(line), portTrMessage(JOINED_LINE), nameShown(f));
    setText("pc_lj_joined", line);
}

/* --- the join itself: one place (talk, start, ap, editor) --- */

#define NOTICES 6
static int sNoticeQ[NOTICES], sNoticeN; /* "ap" joins: told at a calm moment */

void portLuigiJoin(int friendId, const char* how) {
    const int m = portMemberOfLuigi(friendId);
    if (m <= 0 || portLuigiJoined(friendId)) {
        return;
    }
    if (how == NULL) {
        how = "talk";
    }
    portMemberSetJoined(m);
    printf("[luigi] %s joined (%s)\n", nameOf(friendId), how);
    fflush(stdout);
    if (strcmp(how, "talk") == 0 || strcmp(how, "ap") == 0) {
        /* out at the field's next free frame (portQuickSwapPoll: the wheel's own pick, the PM64 NPCs' come along) */
        portQuickSwapPickWheel(LUIGI_WHEEL_BASE + friendId);
    }
    if (strcmp(how, "ap") == 0 && sNoticeN < NOTICES) {
        sNoticeQ[sNoticeN++] = friendId; /* (the talk plays its own fanfare; start and editor are quiet) */
    }
}

/* --- the room's state (reset on each room) --- */

static char sMap[16];
static int sRoomFrames;
static EvtWord* sOrig[GAME_NPCS];           /* the game's talk event of each wrapped NPC */
static NpcEntry* sOrigNpc[GAME_NPCS];       /* the NPC it was taken from */
static unsigned char sAway[GAME_NPCS];      /* stepped away (joined): put under the floor */
static float sAwayY[GAME_NPCS];             /* and where he stood */
static NpcEntry* sWaitNpc[PORT_SL_FRIENDS]; /* our wait NPC of f in this room */
static unsigned char sAsked[PORT_SL_FRIENDS];

static void roomReset(void) {
    memset(sOrig, 0, sizeof(sOrig));
    memset(sOrigNpc, 0, sizeof(sOrigNpc));
    memset(sAway, 0, sizeof(sAway));
    memset(sWaitNpc, 0, sizeof(sWaitNpc));
    memset(sAsked, 0, sizeof(sAsked));
    sRoomFrames = 0;
}

/* our wait NPC of f, still standing (its slot not taken by another since) */
static NpcEntry* waitNpc(int f) {
    NpcEntry* npc = sWaitNpc[f];
    if (npc != NULL && (!(npc->flags & NPC_FLAG_USED) || strcmp(npc->description, kLuigiWaitSpots[f].npc) != 0)) {
        sWaitNpc[f] = npc = NULL;
    }
    return npc;
}

/* the game's own NPC of entry i in this room (never our wait NPC of the same name), standing in view */
static NpcEntry* gameNpc(int i) {
    NpcEntry* npc;
    const int f = kGameNpcs[i].friendId;
    if (strcmp(gp->currentMapName, kGameNpcs[i].map) != 0) {
        return NULL;
    }
    npc = npcNameToPtr_NoAssert(kGameNpcs[i].name);
    if (npc == NULL || (f > 0 && npc == waitNpc(f))) {
        return NULL;
    }
    return npc;
}

/* stands in view (the game's kick2_init puts the sooty Blooey under the floor outside his window) */
static int standing(const NpcEntry* npc, int i) {
    return npc != NULL && (sAway[i] || npc->position.y > -500.0f);
}

/* f's game NPC in this room now (his window: our wait NPC is never wanted beside him) */
static int gamePresent(int f) {
    int i;
    for (i = 0; i < GAME_NPCS; i++) {
        if (kGameNpcs[i].friendId == f && standing(gameNpc(i), i)) {
            return 1;
        }
    }
    return 0;
}

/* the friend Luigi points at in this room: his game NPC beside Luigi, not joined */
static int pointFriend(void) {
    int i;
    for (i = 0; i < GAME_NPCS; i++) {
        const int f = kGameNpcs[i].friendId;
        if (f > 0 && !sAway[i] && standing(gameNpc(i), i) && !portLuigiJoined(f)) {
            return f;
        }
    }
    return 0;
}

/* the story lets his wait NPC stand: after his window (the game's own NPC of him stands in it); Patty and the open
   world from the start (join regardless: never waiting for the host) */
static int waitStory(int f) {
    if (f == PORT_SL_FRIEND_PATTY || portOpenOn()) {
        return 1;
    }
    return story() > kLuigiWaitSpots[f].hi;
}

/* --- his host's field job (join regardless) --- */

/* the in-character line when his job is held: logged only, never shown (a held job is quiet; partners talk only to
   Tattle) */
static const char* const kHeld[PORT_SL_FRIENDS] = {
    "",
    "Not strong enough for that yet!",
    "My fuse isn't hot enough for that yet!",
    "My shell's not tough enough for that yet!",
    "I can't blow that hard yet!",
    "I can't hide us in there yet!",
    "I can't spin that far yet!",
};

int portLuigiHostJobAllowed(int friendId) {
    if (friendId == PORT_SL_FRIEND_BLOOEY) {
        return 1; /* (his Tattle opens nothing) */
    }
    /* (the host's own pouch record: M1 never marks the host joined to let the friend ride his engine) */
    return friendId > 0 && friendId < PORT_SL_FRIENDS && portMemberJoined(engineOf(friendId));
}

const char* portLuigiHostJobHeld(int friendId) {
    if (friendId <= 0 || friendId >= PORT_SL_FRIENDS) {
        return NULL;
    }
    printf("[luigi] %s's field job held: his host hasn't joined\n", nameOf(friendId));
    fflush(stdout);
    return portTrGameNoPlayAs(kHeld[friendId]);
}

/* the room's own scene would take him over: tik_07's Peach e-mail on the way back from Twilight Town */
static int sceneDue(const WaitSpot* s) {
    return strcmp(s->map, "tik_07") == 0 && story() == STORY_STG4_16_LEAVING_TWILIGHT_TOWN;
}

/* his wait NPC should stand in this room now */
static int waitWanted(int f) {
    const WaitSpot* s = &kLuigiWaitSpots[f];
    const MarioWork* mario = marioGetPtr();
    return s->map != NULL && on() && strcmp(gp->currentMapName, s->map) == 0 && mario != NULL &&
           mario->characterId == 0 && !portLuigiJoined(f) && !gamePresent(f) && !sceneDue(s) && waitStory(f);
}

/* --- the talk --- */

/* the game's own line of each friend (the map's message file has it: his wait NPC stands in that map) */
#define LJ_LINE(n, tag)                                          \
    static EVT_BEGIN(lj_line_##n)                                \
        CALL(evt_msg_print, 0, STRING(tag), 0, STRING("me"))    \
        RETURN                                                   \
    EVT_END()
LJ_LINE(1, "luigi_npc_01")
LJ_LINE(2, "luigi_npc_02")
LJ_LINE(3, "luigi_npc_03")
LJ_LINE(4, "luigi_npc_04")
LJ_LINE(5, "luigi_npc_05")
LJ_LINE(6, "pc_lj_hello6")
#undef LJ_LINE
static EvtWord* const kLines[PORT_SL_FRIENDS] = {NULL,      lj_line_1, lj_line_2, lj_line_3,
                                                 lj_line_4, lj_line_5, lj_line_6};

static int friendOfIndex(int i) {
    if (i >= WAIT_INDEX && i < WAIT_INDEX + PORT_SL_FRIENDS) {
        return i - WAIT_INDEX;
    }
    return i >= 0 && i < GAME_NPCS ? kGameNpcs[i].friendId : -1;
}

/* in: the talk's index; out: the talk to run first (the game's own, or the wait NPC's line), 0 none */
static USER_FUNC(evt_lj_child) {
    const int i = evtGetValue(event, event->args[0]);
    EvtWord* child = NULL;
    (void)isFirstCall;
    if (i >= WAIT_INDEX) {
        const int f = friendOfIndex(i);
        if (f == PORT_SL_FRIEND_PATTY) {
            setText("pc_lj_hello6", portTrMessage(PATTY_HELLO));
        }
        child = f > 0 ? kLines[f] : NULL;
    } else if (i >= 0 && i < GAME_NPCS) {
        child = sOrig[i];
    }
    evtSetValue(event, event->args[1], (EvtWord)child);
    return EVT_RETURN_DONE;
}

/* after the game's line. in: the talk's index; out: 0 nothing more, 1 his offer, 2 his not-yet line, 3 Luigi's
   pointer (the texts set) */
static USER_FUNC(evt_lj_after) {
    const int i = evtGetValue(event, event->args[0]);
    int f = friendOfIndex(i);
    int what = 0;
    (void)isFirstCall;
    if (f == 0) {
        f = on() ? pointFriend() : 0;
        if (f > 0) {
            char line[200];
            snprintf(line, sizeof(line), portTrMessage(POINT_LINE), nameShown(f));
            setText("pc_lj_point", line);
            what = 3;
            printf("[luigi] join: Luigi points at %s\n", nameOf(f));
        }
    } else if (f > 0 && on() && !portLuigiJoined(f)) {
        if (portLuigiCanJoin(f)) {
            setAskTexts(f);
            what = 1;
        } else {
            setText("pc_lj_notyet", portTrMessage(kNotYet[f]));
            if (!portLuigiOffered(f)) {
                portLuigiSetOffered(f);
            }
            what = 2;
        }
        printf("[luigi] join: talking to %s (%s, %s NPC): %s\n", nameOf(f), gp->currentMapName,
               i >= WAIT_INDEX ? "wait" : "the game's", what == 1 ? "the offer" : "not yet, offered noted");
    }
    fflush(stdout);
    evtSetValue(event, event->args[1], what);
    return EVT_RETURN_DONE;
}

/* in: the talk's index, the row picked (0 Come along); out: 1 he joins now */
static USER_FUNC(evt_lj_answer) {
    const int i = evtGetValue(event, event->args[0]);
    const int pick = evtGetValue(event, event->args[1]);
    const int f = friendOfIndex(i);
    const int yes = f > 0 && pick == 0 && portLuigiCanJoin(f);
    (void)isFirstCall;
    printf("[luigi] join: %s: %s\n", nameOf(f), pick == 0 ? "Come along" : "Not now");
    fflush(stdout);
    evtSetValue(event, event->args[2], yes);
    return EVT_RETURN_DONE;
}

static USER_FUNC(evt_lj_join) {
    const int f = friendOfIndex(evtGetValue(event, event->args[0]));
    (void)isFirstCall;
    if (f > 0) {
        setJoinedText(f);
        portLuigiJoin(f, "talk");
    }
    return EVT_RETURN_DONE;
}

/* the game's partner-join presentation (rels/hei/src/event/evt_lect_hei.c all_party_lecture): its jingle on channel
   1 over the held music, and the window with no speaker */
static EVT_BEGIN(lj_fanfare)
    CALL(evt_snd_bgmoff, PSND_FADE_HOLD)
    CALL(evt_snd_bgmon, PSND_CH(1), STRING("BGM_FF_GET_PARTY1"))
    CALL(evt_msg_toge, 1, 0, 0, 0)
    CALL(evt_msg_print, 0, STRING("pc_lj_joined"), 0, 0)
    CALL(evt_snd_bgmoff, PSND_FADE_OUT | PSND_CH(1))
    CALL(evt_snd_bgmon, PSND_FADE_RESUME | PSND_FADE_IN, 0)
    RETURN
EVT_END()

/* LW(12) the talk's index (12..13: past what the game's talks use, luigi_gor_first_talk's LW 0-2 and 10) */
static EVT_BEGIN(lj_talk_common)
    CALL(evt_lj_child, LW(12), LW(13))
    IF_INT_NOT_EQUAL(LW(13), 0)
        CALL_CHILD(LW(13))
    END_IF
    CALL(evt_lj_after, LW(12), LW(13))
    IF_INT_EQUAL(LW(13), 3)
        CALL(evt_msg_print, 0, STRING("pc_lj_point"), 0, STRING("me"))
    END_IF
    IF_INT_EQUAL(LW(13), 2)
        CALL(evt_msg_print, 0, STRING("pc_lj_notyet"), 0, STRING("me"))
    END_IF
    IF_INT_EQUAL(LW(13), 1)
        CALL(evt_msg_print, 0, STRING("pc_lj_ask"), 0, STRING("me"))
        CALL(evt_msg_select, 0, STRING("pc_lj_rows"))
        CALL(evt_msg_continue)
        CALL(evt_lj_answer, LW(12), LW(0), LW(13))
        IF_INT_EQUAL(LW(13), 1)
            CALL(evt_msg_print, 0, STRING("pc_lj_go"), 0, STRING("me"))
            CALL(evt_lj_join, LW(12))
            CALL_CHILD(lj_fanfare)
        END_IF
    END_IF
    RETURN
EVT_END()

#define LJ_TALK(name, n)                \
    static EVT_BEGIN(name)              \
        SET_VALUE(LW(12), n)            \
        CALL_CHILD(lj_talk_common)      \
        RETURN                          \
    EVT_END()
LJ_TALK(lj_game_0, 0)
LJ_TALK(lj_game_1, 1)
LJ_TALK(lj_game_2, 2)
LJ_TALK(lj_game_3, 3)
LJ_TALK(lj_game_4, 4)
LJ_TALK(lj_game_5, 5)
LJ_TALK(lj_game_6, 6)
LJ_TALK(lj_game_7, 7)
LJ_TALK(lj_game_8, 8)
LJ_TALK(lj_game_9, 9)
LJ_TALK(lj_wait_1, WAIT_INDEX + 1)
LJ_TALK(lj_wait_2, WAIT_INDEX + 2)
LJ_TALK(lj_wait_3, WAIT_INDEX + 3)
LJ_TALK(lj_wait_4, WAIT_INDEX + 4)
LJ_TALK(lj_wait_5, WAIT_INDEX + 5)
LJ_TALK(lj_wait_6, WAIT_INDEX + 6)
#undef LJ_TALK
static EvtWord* const kGameTalks[] = {lj_game_0, lj_game_1, lj_game_2, lj_game_3, lj_game_4,
                                      lj_game_5, lj_game_6, lj_game_7, lj_game_8, lj_game_9};
_Static_assert(sizeof(kGameTalks) / sizeof(kGameTalks[0]) == GAME_NPCS, "one wrap a game NPC");
static EvtWord* const kWaitTalks[PORT_SL_FRIENDS] = {NULL,      lj_wait_1, lj_wait_2, lj_wait_3,
                                                     lj_wait_4, lj_wait_5, lj_wait_6};

/* an "ap" join told (Mario's keys off while it shows) */
static EVT_BEGIN(lj_notice)
    CALL(evt_mario_key_onoff, 0)
    CALL_CHILD(lj_fanfare)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* --- the game's NPCs: their talk wrapped, and a joined one steps away --- */

static void gameNpcsFrame(void) {
    int i;
    for (i = 0; i < GAME_NPCS; i++) {
        NpcEntry* npc = gameNpc(i);
        const int f = kGameNpcs[i].friendId;
        int away;
        if (npc == NULL) {
            continue;
        }
        if (on()) {
            if (npc->talkEvt != NULL && npc->talkEvt != kGameTalks[i]) {
                sOrig[i] = npc->talkEvt;
                sOrigNpc[i] = npc;
                npc->talkEvt = kGameTalks[i];
                printf("[luigi] join: %s's talk in %s wrapped\n", f > 0 ? nameOf(f) : "Luigi", gp->currentMapName);
                fflush(stdout);
            }
        } else if (npc->talkEvt == kGameTalks[i] && sOrigNpc[i] == npc && sOrig[i] != NULL) {
            npc->talkEvt = sOrig[i]; /* (the setting off: the game's talk as on the disc) */
            printf("[luigi] join: %s's talk in %s as the game's again\n", f > 0 ? nameOf(f) : "Luigi",
                   gp->currentMapName);
            fflush(stdout);
        }
        if (f <= 0) {
            continue;
        }
        /* joined: he is with Mario now, so the one standing here steps away (back with the setting off) */
        away = on() && portLuigiJoined(f);
        if (away && !sAway[i] && npc->position.y > -500.0f && marioChkCtrl()) {
            sAway[i] = 1;
            sAwayY[i] = npc->position.y;
            npc->position.y = -1000.0f;
            printf("[luigi] join: the game's %s steps away from %s (joined)\n", nameOf(f), gp->currentMapName);
            fflush(stdout);
        } else if (!away && sAway[i] && marioChkCtrl()) {
            sAway[i] = 0;
            npc->position.y = sAwayY[i];
            printf("[luigi] join: the game's %s back in %s\n", nameOf(f), gp->currentMapName);
            fflush(stdout);
        }
    }
}

/* --- the wait NPCs --- */

static USER_FUNC(evt_lj_wait_setup);

/* LW(0) its name, LW(1) model, LW(2) tribe, LW(3..5) where, LW(6) facing, LW(7) the friend */
static EVT_BEGIN(lj_spawn)
    CALL(evt_npc_entry, LW(0), LW(1))
    CALL(evt_npc_set_tribe, LW(0), LW(2))
    CALL(evt_npc_set_position, LW(0), LW(3), LW(4), LW(5))
    CALL(evt_npc_set_ry_lr, LW(0), LW(6))
    CALL(evt_lj_wait_setup, LW(0), LW(7))
    RETURN
EVT_END()

/* set up by hand (the setup table's talk, flags and poses, no battle info: the head note) */
static USER_FUNC(evt_lj_wait_setup) {
    const char* name = (const char*)evtGetValue(event, event->args[0]);
    const int f = evtGetValue(event, event->args[1]);
    NpcEntry* npc = npcNameToPtr_NoAssert(name);
    (void)isFirstCall;
    if (npc == NULL || f <= 0 || f >= PORT_SL_FRIENDS) {
        return EVT_RETURN_DONE;
    }
    npc->flags |= NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_MOVE_ANIM | NPC_FLAG_TALK_ANIM;
    npc->talkEvt = kWaitTalks[f];
    if (f == PORT_SL_FRIEND_PATTY) {
        /* (the Spania's tribe stands and talks on S_1; his own model has T_1 to talk on) */
        strcpy(npc->stayAnim, "S_1");
        strcpy(npc->talkAnim, "T_1");
    }
    sWaitNpc[f] = npc;
    printf("[luigi] join: %s waits in %s at %.0f %.0f %.0f (%s)\n", nameOf(f), gp->currentMapName, npc->position.x,
           npc->position.y, npc->position.z, kLuigiWaitSpots[f].where);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the floor under x y z: from 60 over it, down 140; -1e9 none */
static float floorAt(float x, float y, float z) {
    float hx, hy, hz, nx, ny, nz, dist = 140.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y + 60.0f, z, 0.0f, -1.0f, 0.0f) == NULL) {
        return -1e9f;
    }
    return hy;
}

static void spawn(int f) {
    const WaitSpot* s = &kLuigiWaitSpots[f];
    const char* test = getenv("TTYD_LUIGI_WAIT_AT");
    int x = s->x, y = s->y, z = s->z;
    float floorY;
    EventEntry* e;
    if (test != NULL && sscanf(test, "%d,%d,%d", &x, &y, &z) != 3) {
        x = s->x, y = s->y, z = s->z; /* (tests: another spot tried, choosing the table's) */
    }
    floorY = floorAt((float)x, (float)y, (float)z);
    if (floorY < -1e8f) {
        printf("[luigi] join: no floor at %d %d %d in %s: %s stays away\n", x, y, z, s->map, nameOf(f));
        fflush(stdout);
        return;
    }
    e = evtEntry(lj_spawn, 10, 0);
    if (e == NULL) {
        return;
    }
    e->lwData[0] = (EvtWord)s->npc;
    e->lwData[1] = (EvtWord)s->model;
    e->lwData[2] = (EvtWord)s->tribe;
    e->lwData[3] = x;
    e->lwData[4] = (EvtWord)(int)floorY;
    e->lwData[5] = z;
    e->lwData[6] = s->lr;
    e->lwData[7] = f;
}

/* Before the frame (marioStMain's pre hook): a wait NPC no longer wanted (joined now, the setting off, the story
 * moved on) is hidden while Mario isn't free and gone once he is */
static int preHook(void) {
    int f;
    if (!inField() || strcmp(sMap, gp->currentMapName) != 0) {
        return 0;
    }
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        NpcEntry* npc = waitNpc(f);
        if (npc == NULL || waitWanted(f)) {
            continue;
        }
        if (marioChkCtrl()) {
            printf("[luigi] join: %s leaves %s (%s)\n", nameOf(f), gp->currentMapName,
                   portLuigiJoined(f) ? "joined" : "not wanted here");
            fflush(stdout);
            sWaitNpc[f] = NULL;
            npcDeleteGroup(npc);
        } else {
            npc->flags |= NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW;
        }
    }
    return 0; /* (a pre hook: nonzero would skip marioStMain) */
}

static void waitNpcsFrame(void) {
    int f;
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        const WaitSpot* s = &kLuigiWaitSpots[f];
        NpcEntry* npc;
        if (strcmp(gp->currentMapName, s->map) != 0) {
            continue;
        }
        npc = waitNpc(f);
        if (npc != NULL) {
            if (waitWanted(f)) {
                npc->flags &= ~(NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW);
            }
            continue;
        }
        if (!waitWanted(f)) {
            sAsked[f] = 0; /* (wanted again in the room: he comes) */
            continue;
        }
        /* (a moment after the room's own NPCs are in, Mario free: never beside the game's own of him) */
        if (!sAsked[f] && sRoomFrames >= 30 && !seqCheckSeq() && marioChkCtrl()) {
            sAsked[f] = 1;
            spawn(f);
        }
    }
}

/* --- from the start, and the "ap" joins told --- */

static void metAllFrame(void) {
    const int* all = metAllSetting();
    int f;
    if (all == NULL || !*all || !on()) {
        return;
    }
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        if (!portLuigiJoined(f) && portLuigiCanJoin(f)) {
            portLuigiJoin(f, "start");
        }
    }
}

#define CALM_FRAMES 45
static int sCalm;

static void noticeFrame(void) {
    if (sNoticeN == 0) {
        sCalm = 0;
        return;
    }
    if (!marioChkCtrl() || !marioChkKey() || marioStGetSystemLevel() != 0 || winCheck()) {
        sCalm = 0;
        return;
    }
    if (++sCalm < CALM_FRAMES) {
        return;
    }
    sCalm = 0;
    setJoinedText(sNoticeQ[0]);
    printf("[luigi] join: notice: %s joined\n", nameOf(sNoticeQ[0]));
    fflush(stdout);
    memmove(sNoticeQ, sNoticeQ + 1, sizeof(sNoticeQ[0]) * (size_t)(--sNoticeN));
    evtEntry(lj_notice, 10, 0);
}

/* once a visit to a room of theirs: who stands in it and why not (the tests' record) */
static void logRoom(void) {
    int f;
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        const WaitSpot* s = &kLuigiWaitSpots[f];
        if (strcmp(s->map, gp->currentMapName) != 0) {
            continue;
        }
        printf("[luigi] join: in %s: %s %s\n", gp->currentMapName, nameOf(f),
               portLuigiPartnersSetting() <= 0 ? "off (the setting)"
               : !on()                         ? "off (a replay, a lent loadout or an online guest)"
               : portLuigiJoined(f)            ? "joined"
               : gamePresent(f)                ? "in his window (the game's own NPC)"
               : sceneDue(s)                   ? "not yet (the room's scene)"
               : !waitStory(f)                 ? "not yet (the story)"
                                               : "waits here");
    }
    fflush(stdout);
}

/* the field's frame (marioStMain's post hook) */
static void frameHook(void) {
    if (!inField()) {
        int f;
        for (f = 1; f < PORT_SL_FRIENDS; f++) {
            sAsked[f] = 0;
        }
        if (gp == NULL || (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE)) {
            /* (a file left, a map change: the next room starts afresh; a battle gives the room's NPCs back) */
            sMap[0] = '\0';
            sNoticeN = 0;
        }
        return;
    }
    if (strcmp(sMap, gp->currentMapName) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        roomReset();
    }
    sRoomFrames++;
    if (sRoomFrames == 30) {
        logRoom();
    }
    gameNpcsFrame();
    waitNpcsFrame();
    metAllFrame();
    noticeFrame();
}

/* --- Goombella's Tattle of Patty (ours); the five's wait NPCs keep the game's names, so theirs is the game's --- */

static const char* (*sTattleNext)(const char* name);

static const char* tattle(const char* name) {
    if (name != NULL && strcmp(name, NAME_PATTY) == 0) {
        setText("pc_lj_tattle6", portTrMessage(PATTY_TATTLE));
        return "pc_lj_tattle6";
    }
    return sTattleNext != NULL ? sTattleNext(name) : NULL;
}

/* --- the Party tab's card, the Journal's Show me --- */

int portLuigiJoinNext(const char** map, const char** where) {
    int f;
    for (f = 1; f < PORT_SL_FRIENDS; f++) {
        const WaitSpot* s = &kLuigiWaitSpots[f];
        /* (standing somewhere now: in his window, after it, or once his host has joined in the open world) */
        const int stands = f == PORT_SL_FRIEND_PATTY || portOpenOn() || story() >= s->lo;
        if (stands && portLuigiCanJoin(f)) {
            if (map != NULL) {
                *map = s->map;
            }
            if (where != NULL) {
                *where = s->where;
            }
            return f;
        }
    }
    return 0;
}

/* the place f waits, in English words (the Party tab's card: portTrGame), NULL none */
const char* portLuigiJoinPlace(int friendId) {
    return friendId > 0 && friendId < PORT_SL_FRIENDS ? kLuigiWaitSpots[friendId].where : NULL;
}

/* the card's Show me: where the next waits, logged, and the Journal's Things to try row made ready (its Show me
   names the place; the Journal map's mark of the room is still to come) */
void portLuigiShowMe(void) {
    const char* map = NULL;
    const char* where = NULL;
    const int f = portLuigiJoinNext(&map, &where);
    if (f == 0) {
        return;
    }
    printf("[luigi] Show me: %s waits at %s (%s)\n", nameOf(f), where, map);
    fflush(stdout);
    portDiscoverReady("luigi_friends");
}

void portLuigiJoinRegister(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    (void)metAllSetting(); /* (its setting declared) */
    sTattleNext = gPortTattleTagHook;
    gPortTattleTagHook = tattle;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_marioStMain, (void*)preHook);
}
