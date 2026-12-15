/* The Paper Mario 64 partners about the world (GitHub #82; Experimental "pm64_npcs", its one switch the setting
 * "pm64_npcs" on the Paper Mario 64 page, off by default): each PM64 partner who has joined but isn't in the party now (not worn on his TTYD
 * partner's place: the Partner wheel's choice) stands as an NPC in one fitting place of TTYD's world, drawn as
 * himself (his sprite from the linked ROM, his paper look and per-part poses: portPm64DrawPose), idling on his own
 * rows and now and then glad. Talking to him: a line of his, then "Shall I come along?" (Come along puts him in his
 * TTYD partner's place and out, at the field's next free frame, the quick swap's own pick). One in the party is never
 * standing out here too: his NPC is hidden while Mario isn't free, and gone once he is.
 *
 * Each is an NPC of Paper Cut's own (a Toad's model and tribe underneath, as the story bosses' and Rowf's), spawned
 * in a marioStMain hook and deleted in its pre hook (pm64_story_aurora.c's pattern). The places (kSpots, one per
 * partner): a room of the chapter that fits him, on open floor off its paths, from a point in
 * the story after which no scene of that chapter plays there (most of them the chapter's end), only while Mario is
 * the one playing (not Peach's or Bowser's turns), no mode's run on, not in a replay. Goombella's Tattle of one is
 * PM64's own text of him from the ROM (its partner menu's), where the ROM has the game's language. */
#include "port/companion.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/pm64.h"
#include "port/postgame_extra.h"
#include "port/qol.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/who_speaks.h"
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
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* Where each stands: the room, x y z (y: the floor is looked up from 60 over it), the story value from which (GSW
 * 0), and the place in words (the log). Each faces the room's middle (90 on its west side, 270 on its east). */
typedef struct NpcSpot {
    const char* map;
    short x, y, z;
    short story;
    const char* where;
} NpcSpot;

static const NpcSpot kSpots[PM64_PARTNER_COUNT] = {
    {NULL, 0, 0, 0, 0, ""},
    /* (each spot captured from the room's camera, the pm64_npcs_* scenarios: in view, on the room's floor, off its
       walks, doors and pipes, 70 or more from its NPCs and 120 or more from a story boss's spot in the same room) */
    /* Goombario: Petalburg, after chapter 1, where GitHub #82's video has a blue-capped Goomba: the grass south of
       the inn's path (Kooper's spot before #82's move, captured then) */
    /* (moved, placement rows place_nok_00: at -450 0 220, the front corner, the camera cut him off) */
    {"nok_00", -250, 0, 150, STORY_STG1_END_TO_STAGE_2, "Petalburg, the grass south of the inn's path"},
    /* Kooper: Keelhaul Key's camp, after chapter 5, where #82's video has a red-shelled Koopa (captured: the
       placement rows place_muj_01, kooper_shop_muj_01_rm) */
    /* (moved, place_muj_01: at -175 0 15 he stood among the sailors, his talk taken by the audit) */
    /* (moved, playtest 12-05: at 20 0 -110 he stood at the shop counter's front, in one line with the clerk (31 0 -199)
       as the camera looks; the stand check's walk over the camp: its Bob-omb paces z 0 from x -349 to 350, a Toad
       roams x -61..108 z 96..194, so the camp's way in from the west, before the barrels, clear of them all) */
    {"muj_01", -410, 0, -60, STORY_STG5_END_THE_TRAIN_LEAVES, "Keelhaul Key, the camp's way in, by the barrels"},
    /* Bombette: Fahr Outpost, the Bob-ombs' town, after its story (chapter 7's end there) */
    /* (moved, place_bom_01: at 150 0 320 the front wall hid her from the way in) */
    {"bom_01", 330, 0, -150, STORY_STG7_50_A_WAITING_PROF_FRANKLY, "Fahr Outpost, by the north-east fence"},
    /* Parakarry: Rogueport's east side (TTYD has no post office: the street where the town's letters go round),
       once his chapter is over (he joins with Yoshi); before the fence under Merlon's house, between the barrels
       and the pipe down (behind the barrels he was hidden from the camera) */
    {"gor_02", -340, 0, 270, STORY_STG3_END_TO_STAGE_4, "Rogueport's east side, before the fence under Merlon's"},
    /* Watt: Twilight Town, the town that needs a light, after chapter 4 (she joins then): by the fence east of the
       inn (not in front of a house, nor behind the tree in the camera's way) */
    /* (moved, place_usu_00: at 400 0 -40 he met Mario at the town's way in, before the inn's door) */
    /* (moved, the stand check 12-05: at 420 0 -130 he stood behind that fence, out of Mario's walk) */
    {"usu_00", 300, 0, -70, STORY_STG4_31_FRANKLYS_HOUSE, "Twilight Town, before the fence east of the inn"},
    /* Sushie: outside the Great Tree (mri_00), by its waterfalls, where #82's video has a Cheep Cheep; after
       chapter 2 (the Punies' scenes there done). West of the Punies' spots (x -34..50, z 121..214). NOT YET
       CAPTURED: try others with $TTYD_PM64_NPC_AT */
    /* (moved, place_mri_00: at -150 0 60 she stood in the middle of the walk to the tree) */
    {"mri_00", -420, 0, 160, STORY_STG2_END_TO_GLITZVILLE, "outside the Great Tree, off the walk by the water"},
    /* Lakilester: Glitzville, the town floating in the clouds, after chapter 4 (no scene of chapter 3 or Bowser's
       flight there after it): on the star before the stage, off the walk to the arena's steps */
    /* (moved, place_tou_01: at -150 0 380 he floated in the middle of the star, in the walk from the blimp) */
    {"tou_01", -450, 0, 250, STORY_STG4_16_LEAVING_TWILIGHT_TOWN, "Glitzville's plaza, the west side by the shops"},
    /* Bow: Creepy Steeple, a gloomy old house as her mansion, after chapter 4 (east, by the star pedestal, she
       stood hidden behind it; the west side is Tubba Blubba's, pm64_story_aurora.c's placement check's best spot
       there: the middle's south-east, floor 0, reached on foot, gw12_sp3) */
    {"jin_00", 100, 0, 100, STORY_STG4_16_LEAVING_TWILIGHT_TOWN, "Creepy Steeple's hall, the middle's south-east"},
};

/* Bow while the hall's Boos still swarm (the Atomic Boo unbeaten: an optional fight, and the swarm takes the hall on
 * every visit until it's won): at the steeple's doorstep instead, Twilight Trail's end (gra_06) below its gate, on
 * the open ground east of the way in from the trail (sw_bero to the gate) and off the blocks (save -125 235,
 * heart -270 270). Before, she stood nowhere until that fight was won (a tester never found her, 11-26). */
static const NpcSpot kBowDoorstep = {"gra_06", 100, 0, 330, STORY_STG4_16_LEAVING_TWILIGHT_TOWN,
                                     "Twilight Trail's end, before Creepy Steeple's gate (the hall's Boos swarm yet)"};

static const NpcSpot* spotOf(int p) {
    if (p == PM64_PARTNER_BOW && !swGet(GSWF_JIN00_ATOMIC_BOO_DEFEATED)) {
        return &kBowDoorstep;
    }
    return &kSpots[p];
}

/* --- texts (Paper Cut's own words where PM64 has none to fit) --- */

static int jp(void) {
    return PORT_GAME_ID[3] == 'J';
}

static const char* tx(const char* english) {
    return jp() ? portTrGameNoPlayAs(english) : portTrNoPlayAs(english);
}

static void setLaidOut(const char* tag, const char* text) {
    portModsSetMessage(tag, jp() ? text : portGameLayout(text, 30, 3));
}

static const char* const kHello[PM64_PARTNER_COUNT] = {
    "",
    "Hi, Mario! A quiet town, just like Goomba Village. Grandpa would love it here!<k>",
    "Hey, Mario! Just stocking up for our next adventure. Can't have too many shells!<k>",
    "Mario! A whole town of Bob-ombs! I feel right at home. Don't get me fired up!<k>",
    "Mail call! Oh, Mario! No post office here, so I help out with the letters.<k>",
    "Mario! This town is so gloomy... Good thing I'm here to light it up!<k>",
    "Oh, Mario, dear! The water by this great tree is so fresh. I could swim all day!<k>",
    "Yo, Mario. A town floating up in the clouds? Now this is my kind of place.<k>",
    "Mario! This old steeple is almost as gloomy as my mansion. I adore it.<k>",
};

static void setTexts(void) {
    char tag[24];
    int p;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        snprintf(tag, sizeof(tag), "pc_np_hello%d", p);
        setLaidOut(tag, tx(kHello[p]));
    }
    /* (Star Haven's own question and rows: the same words, already in every language) */
    setLaidOut("pc_np_ask", tx("Ready when you are, Mario! Shall I come along?<o>"));
    {
        char rows[300];
        snprintf(rows, sizeof(rows), "<select 0 1 %d 89>\n%s\n%s", 300, tx("Come along"), tx("Not now"));
        portModsSetMessage("pc_np_rows", rows);
    }
    setLaidOut("pc_np_go", tx("Off we go!<k>"));
}

/* --- who stands where --- */

static int npcsOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("pm64_npcs", 0, 0, 1); /* (pm64_link.cpp's toggle, off by default) */
    }
    return sOn != NULL && *sOn && portLabOn("pm64_npcs") && portPm64PartnersActive() && !portReplayActive();
}

static char sName[PM64_PARTNER_COUNT][16]; /* its NPC's name: "pc_pm64_np<p>" */

static const char* npcName(int p) {
    if (sName[p][0] == '\0') {
        snprintf(sName[p], sizeof(sName[p]), "pc_pm64_np%d", p);
    }
    return sName[p];
}

/* the speaker tag's name for one of them (who_speaks.h): the ROM's name for him, NULL another NPC */
static const char* speakerName(const char* npc) {
    int p;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        if (strcmp(npc, npcName(p)) == 0) {
            return portPm64PartnerGameName(p);
        }
    }
    return NULL;
}

static int inField(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle;
}

/* in the party now: worn in his TTYD partner's place (out with Mario or not) */
static int inParty(int p) {
    const int host = portPm64PartnerHost(p);
    return host > 0 && portPm64PartnerOn(host) == p;
}

/* the room's own scene would take him over: Creepy Steeple's hall runs the 1000 Boos (senteresa_evt) on every
 * visit until the Atomic Boo is beaten, which a player can skip; Bow waits there only after it, until then at the
 * doorstep (spotOf; her talk and come along ran inside the swarm, lgb_pm64_npcs__pm64_npcs_bow on jin_00.s405) */
static int sceneDue(const NpcSpot* s) {
    return strcmp(s->map, "jin_00") == 0 && !swGet(GSWF_JIN00_ATOMIC_BOO_DEFEATED);
}

/* he should stand in this room now */
static int wanted(int p) {
    const NpcSpot* s = spotOf(p);
    const PortModeStatus* m = portModeStatus();
    const MarioWork* mario = marioGetPtr();
    return s->map != NULL && npcsOn() && strcmp(gp->currentMapName, s->map) == 0 &&
           (m->mode == PORT_MODE_NONE || m->finished) && mario != NULL && mario->characterId == 0 &&
           swByteGet(0) >= s->story && !sceneDue(s) && portPm64PartnerAvailable(p) && !inParty(p);
}

/* --- the talk --- */

USER_FUNC(evt_np_texts) {
    const int p = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    setTexts();
    if (p > 0 && p < PM64_PARTNER_COUNT) {
        evtSetValue(event, LW(2), (EvtWord)npcName(p));
    }
    return EVT_RETURN_DONE;
}

/* in: the partner who said yes: put on his host at the field's next free frame (the quick swap's own pick; the talk runs
   in replays too, and online syncs the party) */
USER_FUNC(evt_np_come_along) {
    const int p = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (p > 0 && p < PM64_PARTNER_COUNT) {
        printf("[pm64] npcs: %s comes along\n", portPm64PartnerName(p));
        fflush(stdout);
        portQuickSwapPickWheel(PM64_WHEEL_BASE + p); /* (at the field's next free frame: portQuickSwapPoll) */
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_np_talk_log) {
    const int p = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    printf("[pm64] npcs: talking to %s\n", p > 0 && p < PM64_PARTNER_COUNT ? portPm64PartnerName(p) : "?");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* LW(3) the partner */
static EVT_BEGIN(np_talk_common)
    CALL(evt_np_talk_log, LW(3))
    CALL(evt_np_texts, LW(3))
    IF_INT_EQUAL(LW(3), 1)
        CALL(evt_msg_print, 0, STRING("pc_np_hello1"), 0, LW(2))
    END_IF
    IF_INT_EQUAL(LW(3), 2)
        CALL(evt_msg_print, 0, STRING("pc_np_hello2"), 0, LW(2))
    END_IF
    IF_INT_EQUAL(LW(3), 3)
        CALL(evt_msg_print, 0, STRING("pc_np_hello3"), 0, LW(2))
    END_IF
    IF_INT_EQUAL(LW(3), 4)
        CALL(evt_msg_print, 0, STRING("pc_np_hello4"), 0, LW(2))
    END_IF
    IF_INT_EQUAL(LW(3), 5)
        CALL(evt_msg_print, 0, STRING("pc_np_hello5"), 0, LW(2))
    END_IF
    IF_INT_EQUAL(LW(3), 6)
        CALL(evt_msg_print, 0, STRING("pc_np_hello6"), 0, LW(2))
    END_IF
    IF_INT_EQUAL(LW(3), 7)
        CALL(evt_msg_print, 0, STRING("pc_np_hello7"), 0, LW(2))
    END_IF
    IF_INT_EQUAL(LW(3), 8)
        CALL(evt_msg_print, 0, STRING("pc_np_hello8"), 0, LW(2))
    END_IF
    CALL(evt_msg_print, 0, STRING("pc_np_ask"), 0, LW(2))
    CALL(evt_msg_select, 0, STRING("pc_np_rows"))
    CALL(evt_msg_continue)
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_msg_print, 0, STRING("pc_np_go"), 0, LW(2))
        CALL(evt_np_come_along, LW(3))
    END_IF
    RETURN
EVT_END()

#define TALK(n)                         \
    static EVT_BEGIN(np_talk_##n)       \
        SET_VALUE(LW(3), n)             \
        CALL_CHILD(np_talk_common)      \
        RETURN                          \
    EVT_END()
TALK(1)
TALK(2)
TALK(3)
TALK(4)
TALK(5)
TALK(6)
TALK(7)
TALK(8)
#undef TALK
static EvtWord* const kTalks[PM64_PARTNER_COUNT] = {NULL,       np_talk_1, np_talk_2, np_talk_3, np_talk_4,
                                                    np_talk_5, np_talk_6, np_talk_7, np_talk_8};

/* --- the NPCs --- */

static NpcSetupInfo sSetup[PM64_PARTNER_COUNT][2];

/* LW(0) its name, LW(1..3) where, LW(4) its turn, LW(5) its setup */
static EVT_BEGIN(np_spawn)
    CALL(evt_npc_entry, LW(0), STRING("c_kinopio"))
    /* (a Toad's tribe, as Rowf's: its stand and talk, KNP_S_1 and KNP_T_1, are his own standing and talking rows) */
    CALL(evt_npc_set_tribe, LW(0), STRING("\x83\x4C\x83\x6D\x83\x73\x83\x49"))
    CALL(evt_npc_set_position, LW(0), LW(1), LW(2), LW(3))
    CALL(evt_npc_set_ry, LW(0), LW(4))
    CALL(evt_npc_setup, LW(5))
    RETURN
EVT_END()

static int sAsked[PM64_PARTNER_COUNT]; /* this visit's spawn asked for */
static int sClock[PM64_PARTNER_COUNT]; /* frames standing: his glad moments */

/* the floor under the spot: from 60 over it, down 140; -1e9 none */
static float floorAt(const NpcSpot* s) {
    float hx, hy, hz, nx, ny, nz, dist = 140.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, (float)s->x, (float)s->y + 60.0f, (float)s->z,
                       0.0f, -1.0f, 0.0f) == NULL) {
        return -1e9f;
    }
    return hy;
}

/* the nearest other NPC standing in the room (the log: one in his way, or he in theirs) */
static float nearestNpc(int p, float x, float z, const char** who) {
    NpcWork* wp = npcGetWorkPtr();
    float best = 1e9f;
    int k;
    *who = "none";
    for (k = 0; wp != NULL && k < wp->total; k++) {
        const NpcEntry* e = &wp->entries[k];
        float dx, dz, d;
        if (!(e->flags & NPC_FLAG_USED) || strcmp(e->description, npcName(p)) == 0) {
            continue;
        }
        dx = e->position.x - x;
        dz = e->position.z - z;
        d = sqrtf(dx * dx + dz * dz);
        if (d < best) {
            best = d;
            *who = e->description;
        }
    }
    return best;
}

static void spawn(int p) {
    NpcSpot at = *spotOf(p);
    const NpcSpot* s = &at;
    const char* test = getenv("TTYD_PM64_NPC_AT");
    float y;
    EventEntry* e;
    int x, yy, z;
    if (test != NULL && sscanf(test, "%d,%d,%d", &x, &yy, &z) == 3) {
        /* tests: another spot tried (choosing the table's) */
        at.x = (short)x;
        at.y = (short)yy;
        at.z = (short)z;
    }
    y = floorAt(s);
    if (y < -1e8f) {
        printf("[pm64] npcs: no floor at %d %d %d in %s: %s stays away\n", s->x, s->y, s->z, s->map,
               portPm64PartnerName(p));
        fflush(stdout);
        return;
    }
    memset(sSetup[p], 0, sizeof(sSetup[p]));
    sSetup[p][0].name = npcName(p);
    sSetup[p][0].flags = NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM;
    sSetup[p][0].talkEvent = kTalks[p];
    e = evtEntry(np_spawn, 10, 0);
    if (e == NULL) {
        return;
    }
    e->lwData[0] = (EvtWord)npcName(p);
    e->lwData[1] = s->x;
    e->lwData[2] = (EvtWord)(int)y;
    e->lwData[3] = s->z;
    e->lwData[4] = s->x < 0 ? 90 : 270;
    e->lwData[5] = (EvtWord)sSetup[p];
    sClock[p] = 0;
    printf("[pm64] npcs: %s waits in %s at %d %.0f %d (%s)\n", portPm64PartnerName(p), s->map, s->x, y, s->z,
           s->where);
    fflush(stdout);
}

/* Before the frame (marioStMain's pre hook): one no longer wanted here (in the party now, the setting off, the ROM
 * unlinked) gone; hidden while Mario isn't free (a talk's end, the swap's), deleted once he is */
static int preHook(void) {
    int p;
    if (!inField()) {
        return 0;
    }
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        NpcEntry* npc = npcNameToPtr_NoAssert(npcName(p));
        if (npc == NULL || wanted(p)) {
            continue;
        }
        if (marioChkCtrl()) {
            printf("[pm64] npcs: %s leaves %s (%s)\n", portPm64PartnerName(p), gp->currentMapName,
                   inParty(p) ? "in the party now" : "not wanted here");
            fflush(stdout);
            gPortPm64NpcPose[p] = -1;
            npcDeleteGroup(npc);
        } else {
            npc->flags |= NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW;
        }
    }
    return 0; /* (a pre hook: nonzero would skip marioStMain) */
}

/* Goombella's Tattle of one: PM64's own words of him (its partner menu's description), else hers for one she
 * can't place; the story bosses' hook goes on for the rest. The same for the partners waiting in Star Haven
 * (pm64_haven_aurora.c's "pc_hv_<p>"), who had none: her "I don't know anything about this one" (a playtest
 * report: some PM64 partners had no Tattle) */
static const char* (*sTattleNext)(const char* name);

static const char* npcTattle(const char* name) {
    static char sTag[24];
    const int p = portPm64PartnerOfNpc(name);
    if (p > 0) {
        snprintf(sTag, sizeof(sTag), "pc_np_tattle%d", p);
        const char* line = portPm64PartnerMenuLine(p, 6, sTag);
        if (line != NULL) {
            return line;
        }
        /* (PM64's words not to be had: Paper Cut's own short one of each) */
        snprintf(sTag, sizeof(sTag), "pc_np_home%d", p);
        return sTag;
    }
    return sTattleNext != NULL ? sTattleNext(name) : NULL;
}

/* tests ($TTYD_PM64_NPC_TEST=1): Mario set down 32 from the first one standing, on the side he faces, once he has
 * stood 10 s (the walk-in over: Glitzville's walked Mario on to its stage from a spot set at 4 s) */
static void testBeside(int p, NpcEntry* npc) {
    static int sDone;
    MarioWork* mp = marioGetPtr();
    float hx, hy, hz, nx, ny, nz, dist = 140.0f, x;
    if (sDone && sDone++ < 400 && sDone % 40 == 0 && mp != NULL) {
        /* (where both stand, a few times after: the walk up to him) */
        printf("[pm64] npcs test: Mario at %.0f %.0f %.0f, %s at %.0f %.0f %.0f\n", mp->position.x, mp->position.y,
               mp->position.z, npcName(p), npc->position.x, npc->position.y, npc->position.z);
        fflush(stdout);
    }
    if (sDone || getenv("TTYD_PM64_NPC_TEST") == NULL || mp == NULL || !marioChkCtrl() || sClock[p] < 600) {
        return;
    }
    sDone = 1;
    x = npc->position.x + (npc->position.x < 0.0f ? 32.0f : -32.0f);
    mp->position.x = x;
    mp->position.z = npc->position.z;
    mp->position.y = npc->position.y;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, npc->position.y + 60.0f, npc->position.z, 0.0f,
                       -1.0f, 0.0f) != NULL) {
        mp->position.y = hy;
    }
    printf("[pm64] npcs test: Mario beside %s (%.0f, %.0f)\n", npcName(p), x, npc->position.z);
    fflush(stdout);
}

static void frameHook(void) {
    int p;
    (void)portPm64PartnerMenuLine(0, 0, NULL); /* ($TTYD_PM64_NPC_MSGDUMP) */
    if (!inField()) {
        for (p = 1; p < PM64_PARTNER_COUNT; p++) {
            sAsked[p] = 0;
            if (gp == NULL || gp->inBattle) {
                gPortPm64NpcPose[p] = -1; /* (a battle frees the field's poses: made new after it) */
            }
        }
        return;
    }
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        const NpcSpot* s = spotOf(p);
        NpcEntry* npc;
        if (s->map == NULL || strcmp(gp->currentMapName, s->map) != 0) {
            sAsked[p] = 0;
            gPortPm64NpcPose[p] = -1;
            continue;
        }
        npc = npcNameToPtr_NoAssert(npcName(p));
        if (npc != NULL) {
            gPortPm64NpcPose[p] = npc->poseId;
            if (!wanted(p)) {
                continue; /* (hidden or gone at the next frame's start: preHook) */
            }
            npc->flags &= ~(NPC_FLAG_HIDDEN | NPC_FLAG_NO_SHADOW);
            /* his own idle, and every 9 s or so a moment glad (1.5 s), not while he talks */
            sClock[p]++;
            gPortPm64NpcMove[p] = marioStGetSystemLevel() == 0 && (sClock[p] + p * 70) % 540 < 90
                                      ? PM64_NPC_MOVE_GLAD
                                      : -1;
            if (sClock[p] == 30) {
                const char* who;
                const float d = nearestNpc(p, npc->position.x, npc->position.z, &who);
                printf("[pm64] npcs placement: %s in %s at %.0f %.0f %.0f, nearest NPC %s at %.0f\n",
                       portPm64PartnerName(p), gp->currentMapName, npc->position.x, npc->position.y, npc->position.z,
                       who, d);
                fflush(stdout);
            }
            testBeside(p, npc);
            continue;
        }
        gPortPm64NpcPose[p] = -1;
        if (!wanted(p)) {
            sAsked[p] = 0; /* (wanted again in the room: he comes) */
            continue;
        }
        if (!sAsked[p] && !seqCheckSeq()) {
            sAsked[p] = 1;
            spawn(p);
        }
    }
}

/* once a visit to a room of theirs: who stands in it and why not (the tests' record) */
static void logRoom(void) {
    static char sLogged[16];
    int p;
    if (!inField() || seqCheckSeq() || strcmp(sLogged, gp->currentMapName) == 0) {
        return;
    }
    snprintf(sLogged, sizeof(sLogged), "%s", gp->currentMapName);
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        if (spotOf(p)->map != NULL && strcmp(spotOf(p)->map, gp->currentMapName) == 0) {
            printf("[pm64] npcs in %s: %s %s\n", gp->currentMapName, portPm64PartnerName(p),
                   wanted(p)                              ? "stands here"
                   : !npcsOn()                            ? "off (the setting, the Lab, the ROM or a replay)"
                   : swByteGet(0) < spotOf(p)->story       ? "not yet (the story)"
                   : sceneDue(spotOf(p))                 ? "not yet (the room's scene: the Atomic Boo)"
                   : !portPm64PartnerAvailable(p)         ? "not joined yet"
                   : inParty(p)                           ? "in the party"
                                                          : "not now (a mode, or not Mario's turn)");
        }
    }
    fflush(stdout);
}

static void frameHookAll(void) {
    frameHook();
    logRoom();
}

void portPm64NpcsInit(void) {
    (void)npcsOn(); /* (its setting declared) */
    sTattleNext = gPortTattleTagHook;
    gPortTattleTagHook = npcTattle;
    portWhoSpeaksAddNamer(speakerName);
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHookAll);
    portModHostAddHook(0, kSlot_marioStMain, (void*)preHook);
}
