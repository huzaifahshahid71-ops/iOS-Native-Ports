/* Star Haven: a room of its own (port/include/port/pm64_media.h), where the Paper Mario 64 partners wait (the Lab
 * "pm64_integration", with the player's PM64 ROM linked) and Super Paper Mario's bosses are fought again
 * (spm_bosses_aurora.c, with the player's SPM disc; the room needs no ROM).
 *
 * The map "tik_hv" is ours: a plaza of starred cream tiles floating on clouds under a twilight sky, a round dais at
 * its back bearing the great star (map object "hosi", turned here each frame), a colonnade and balustrade round its
 * back half, a walkway out of each side with star lamps. Its map file is written by tools/port/gen_haven_room.py from
 * geometry of our own, its textures made from the player's disc by an art recipe (haven_room_aurora.c,
 * star_haven.recipe), its camera the disc's straight road of tik_05; the game's own map driver draws and collides
 * it (files m/tik_hvp/, PORT_PM64_HAVEN_FILES). A script of its own (portModsAddHostMap). Entered from Rogueport's
 * plaza: a gold pipe in the Star Haven corner (gor_01) where the boss board stood, the game's own green pipe drawn
 * gold (the map edits' pipe, port/map_edits.h), a twinkle over it, gone down as any pipe (stand on it, down); and the
 * Journal map's Special places once Mario has been (fast travel). Both of the room's walkways lead back to the plaza. In it the partners
 * Mario has met wait as NPCs on their own TTYD models (pm64_models_pc.c), on an arc before the dais, each of whom
 * comes along when talked to (the partner wheel's pick at the field's next free frame); Rowf and the boss list's
 * board stand there too (pm64_badges_aurora.c, pm64_board_aurora.c ask portPm64HavenMap). The first visit has an
 * arrival scene in the game's message window (GSW PM64_HAVEN b0). With neither the Lab nor Super Paper Mario's
 * bosses on, or a disc the room's textures can't be made from, nothing here: the corner as before. Not in replays. */
#include "port/area_maps.h"
#include "port/companion.h"
#include "port/discover.h"
#include "port/fast_travel.h"
#include "port/hook_list.h"
#include "port/map_edits.h"
#include "port/place_names.h"
#include "port/players.h"
#include "port/special_places.h"
#include "port/world_npc_clear.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/pm64.h"
#include "port/pm64_music.h"
#include "port/pm64_media.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/spm_bosses.h"
#include "port/ss_bosses.h"
#include "port/ss_things.h"
#include "port/tr.h"
#include "port/who_speaks.h"
#include "driver/animdrv.h"
#include "driver/hitdrv.h"
#include "eff/eff_stardust.h"
#include "driver/mapdrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_bero.h"
#include "evt/evt_cam.h"
#include "evt/evt_cmd.h"
#include "evt/evt_hit.h"
#include "evt/evt_map.h"
#include "evt/evt_mario.h"
#include "evt/evt_mobj.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_party.h"
#include "evt/evt_snd.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "pmario_sound.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define HAVEN_MAP "tik_hv"
#define SIGN "pc_hv_sign"

/* --- texts (Paper Cut's own words): UTF-8, the JP release's Shift-JIS as written for its font --- */

static int jp(void) {
    return PORT_GAME_ID[3] == 'J';
}

static const char* tx(const char* english) {
    return jp() ? portTrGameNoPlayAs(english) : portTrNoPlayAs(english);
}

static void setLaidOut(const char* tag, const char* text) {
    portModsSetMessage(tag, jp() ? text : portGameLayout(text, 30, 3));
}

static void setHeaded(const char* tag, const char* text) {
    const char* nl = strchr(text, '\n');
    char out[512];
    if (jp() || nl == NULL) {
        setLaidOut(tag, text);
        return;
    }
    snprintf(out, sizeof(out), "%.*s\n%s", (int)(nl - text), text, portGameLayout(nl + 1, 30, 2));
    portModsSetMessage(tag, out);
}

static void setRows(const char* tag, const char* a, const char* b) {
    char text[300];
    snprintf(text, sizeof(text), "<select 0 1 %d 89>\n%s\n%s", 300, a, b);
    portModsSetMessage(tag, text);
}

static void setTexts(void) {
    /* (open for Super Paper Mario's bosses alone, without a ROM: no old friends there) */
    setHeaded("pc_hv_sign_ask", portPm64Linked() == PM64_NONE
                                    ? tx("STAR HAVEN\nA quiet plaza above the clouds, where old rivals wait. Go there now?<o>")
                                    : tx("STAR HAVEN\nA quiet room where your old friends wait. Go there now?<o>"));
    setRows("pc_hv_sign_rows", tx("Go there"), tx("Not now"));
    setLaidOut("pc_hv_arrive_0",
               tx("Starlight falls softly on a quiet plaza, high above the clouds.<k>"));
    setLaidOut("pc_hv_arrive_1",
               tx("Mario! You found us! This is our Star Haven, where we wait for you.<k>"));
    setLaidOut("pc_hv_arrive_2", tx("Talk to any of us and we'll come along. Rowf and the old fights' board are "
                                    "here too!<k>"));
    setLaidOut("pc_hv_talk", tx("Ready when you are, Mario! Shall I come along?<o>"));
    setRows("pc_hv_talk_rows", tx("Come along"), tx("Not now"));
    setLaidOut("pc_hv_go", tx("Off we go!<k>"));
    setLaidOut("pc_hv_here", tx("I'm right here with you, Mario!<k>"));
}

/* --- where things stand --- */

/* (also open for Super Paper Mario's bosses, without a ROM: spm_bosses_aurora.c) */
int portPm64HavenOn(void) {
    return ((portLabOn("pm64_integration") && portPm64Linked() != PM64_NONE && !portReplayActive() &&
             swByteGet(0) >= STORY_STG1_00_PETAL_MEADOWS) ||
            portSpmBossesHaven() || portSsBossesHaven() ||
            portSsThingsHaven()) && /* (Sticker Star's bosses and Thing collector: ss_bosses_aurora.c, ss_things_aurora.c) */
           portPm64HavenRoomMake();
}

const char* portPm64HavenMap(void) {
    return portPm64HavenOn() ? HAVEN_MAP : "gor_01";
}

int portPm64HavenHere(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, HAVEN_MAP) == 0;
}

/* The room's layout (tools/port/gen_haven_room.py, which checks these places are clear floor). The plaza is an
 * ellipse round (0, -190), 600 out east and west, 430 north and south; the dais stands at (0, -330), its tiers 178
 * and 132 out (10 and 20 up, their steps slopes), the pedestal and the great star in its middle. Mario comes in by
 * the east walkway (z -50..110; its exit at x 600), the camera's straight road following him along x. The partners
 * wait on an arc 240 round the dais's middle, on its gold ring, from the west round the front to the east in the
 * partners' order, each facing the middle (ry 90 on the west, 270 on the east); Rowf and the board stand further
 * out on either side: Rowf on the east, the first one Mario meets walking in. The bosses' spots, clear of all these,
 * are by game (spotCheck below): Sticker Star's the back, Super Paper Mario's the west, Paper Mario 64's the east. */
#define ARRIVE_BERO "e_bero"
static const float kAt[PM64_PARTNER_COUNT][2] = {
    {0, 0}, {-222, -239}, {-180, -171}, {-116, -120}, {-40, -93}, {41, -94}, {117, -121}, {180, -171}, {223, -240},
};

static float floorAt(float x, float z) {
    f32 hx, hy, hz, d = 1000.0f, nx, ny, nz;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &d, &nx, &ny, &nz, x, 400.0f, z, 0.0f, -1.0f, 0.0f) != NULL) {
        return hy;
    }
    return 0.0f;
}

void portPm64HavenRowfAt(float* x, float* y, float* z, float* ry) {
    /* (the plaza's east front, where the walkway comes in: at 330 -150 he stood among the bosses' spots, Bowser,
       Dimentio and Mr. L round him, placement rows place_tik_hv) */
    *x = 380.0f;
    *z = 100.0f;
    *y = floorAt(*x, *z);
    *ry = 270.0f;
}

void portPm64HavenBoardAt(float* x, float* y, float* z) {
    *x = -330.0f;
    *z = -150.0f;
    *y = floorAt(*x, *z);
}

/* --- the room's script --- */

static char sNames[PM64_PARTNER_COUNT][16];
static NpcSetupInfo sSetup[PM64_PARTNER_COUNT];

/* the speaker tag's name for a partner waiting here (who_speaks.h): the ROM's name for him; the room's other NPCs of
 * ours (the sign, the pipe) no tag; NULL another NPC */
static const char* speakerName(const char* npc) {
    int p;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        if (sNames[p][0] != '\0' && strcmp(npc, sNames[p]) == 0) {
            return portPm64PartnerGameName(p);
        }
    }
    return strncmp(npc, "pc_hv_", 6) == 0 ? "" : NULL;
}
static int sSpawnNext, sFirst;

USER_FUNC(evt_hv_talk_done);
USER_FUNC(evt_hv_partner_out);
USER_FUNC(evt_hv_title_on);
USER_FUNC(evt_hv_title_off);

/* LW(0) the partner talked to */
static EVT_BEGIN(hv_talk_common)
    CALL(evt_hv_partner_out, LW(0), LW(1))
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_msg_print, 0, STRING("pc_hv_here"), 0, LW(2))
        RETURN
    END_IF
    CALL(evt_hv_title_on)
    CALL(evt_msg_print, 0, STRING("pc_hv_talk"), 0, LW(2))
    CALL(evt_msg_select, 0, STRING("pc_hv_talk_rows"))
    CALL(evt_msg_continue)
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_msg_print, 0, STRING("pc_hv_go"), 0, LW(2))
        CALL(evt_hv_talk_done, LW(3))
    END_IF
    CALL(evt_hv_title_off)
    RETURN
EVT_END()

#define TALK(n)                                    \
    static EVT_BEGIN(hv_talk_##n)                  \
        SET_VALUE(LW(3), n)                        \
        SET_VALUE(LW(0), n)                        \
        CALL_CHILD(hv_talk_common)              \
        RETURN                                     \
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
static EvtWord* const kTalks[PM64_PARTNER_COUNT] = {NULL,       hv_talk_1, hv_talk_2, hv_talk_3, hv_talk_4,
                                                    hv_talk_5, hv_talk_6, hv_talk_7, hv_talk_8};

/* With Paper Mario 64's music on: while a partner is talked to, Paper Mario 64's title theme plays on the second
 * music channel over the room's own (held), and the room's music fades back at the end of the talk. The talk's
 * event is watched each frame (titleWatch): one that ends any other way (a battle, a room change, a reset) lets the
 * theme go too. */
static int sTitleEvt = -1;

static void titleOff(int resume) {
    if (sTitleEvt < 0) {
        return;
    }
    sTitleEvt = -1;
    psndBGMOff(PSND_FADE_OUT | PSND_CH(1));
    if (resume) {
        psndBGMOn(PSND_FADE_RESUME | PSND_FADE_IN, NULL);
    }
    portPm64MusicTitleHold(0);
}

static void titleWatch(void) {
    if (sTitleEvt < 0) {
        return;
    }
    if (seqGetSeq() != SEQ_GAME || gp->inBattle || strcmp(gp->currentMapName, HAVEN_MAP) != 0) {
        titleOff(0); /* (the next room's or the fight's music is its own) */
    } else if (!evtCheckID(sTitleEvt)) {
        titleOff(1);
    }
}

USER_FUNC(evt_hv_title_on) {
    (void)isFirstCall;
    if (sTitleEvt < 0 && portPm64MusicTitleReady()) {
        portPm64MusicTitleHold(1);
        psndBGMOff(PSND_FADE_HOLD); /* (the room's own held on channel 0) */
        psndBGMOn(PSND_CH(1) | PSND_FADE_RESTART, "BGM_TITLE1");
        sTitleEvt = event->eventId;
        printf("[pm64] haven: the title theme for the talk\n");
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_hv_title_off) {
    (void)event;
    (void)isFirstCall;
    titleOff(1);
    return EVT_RETURN_DONE;
}

/* in: the partner; out: 1 he is out with Mario now, and his NPC's name (the speaker) */
USER_FUNC(evt_hv_partner_out) {
    EvtWord* args = event->args;
    const int p = evtGetValue(event, args[0]);
    const int host = p > 0 && p < PM64_PARTNER_COUNT ? portPm64PartnerHost(p) : 0;
    (void)isFirstCall;
    evtSetValue(event, args[1], host > 0 && marioGetParty() == host && portPm64PartnerOn(host) == p);
    if (p > 0 && p < PM64_PARTNER_COUNT) {
        evtSetValue(event, LW(2), (EvtWord)sNames[p]);
    }
    return EVT_RETURN_DONE;
}

/* p is out with Mario now (following him, as the partner) */
static int partnerOut(int p) {
    const int host = p > 0 && p < PM64_PARTNER_COUNT ? portPm64PartnerHost(p) : 0;
    return host > 0 && marioGetParty() == host && portPm64PartnerOn(host) == p;
}

/* each frame: the partner out with Mario doesn't also wait on the ring (two Goombarios, the waiting one in his
 * neighbour's place); the one he leaves for another is back in his place. Hidden and passed through, not removed:
 * the room's talks and the setup keep their NPCs. */
USER_FUNC(evt_hv_sync_out) {
    static int sLogged[PM64_PARTNER_COUNT];
    int p;
    (void)event;
    (void)isFirstCall;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        NpcEntry* npc = sNames[p][0] != '\0' ? npcNameToPtr_NoAssert(sNames[p]) : NULL;
        const int out = partnerOut(p);
        if (npc == NULL) {
            continue;
        }
        if (out) {
            npc->flags |= NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE;
        } else {
            npc->flags &= ~(NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE);
        }
        if (sLogged[p] != out + 1) {
            sLogged[p] = out + 1;
            printf("[pm64] haven: %s %s\n", sNames[p], out ? "out with Mario: not on the ring" : "on the ring");
            fflush(stdout);
        }
    }
    return EVT_RETURN_DONE;
}

/* in: the partner who said yes: put on his host at the field's next free frame (the quick swap's own pick) */
USER_FUNC(evt_hv_talk_done) {
    const int p = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    printf("[pm64] haven: %s comes along\n", p > 0 && p < PM64_PARTNER_COUNT ? sNames[p] : "?");
    fflush(stdout);
    if (p > 0 && p < PM64_PARTNER_COUNT) {
        portQuickSwapPickWheel(PM64_WHEEL_BASE + p); /* (at the field's next free frame: portQuickSwapPoll) */
    }
    return EVT_RETURN_DONE;
}

/* out: the next partner to stand here (LW(0) 0: none), his NPC name, model, place */
USER_FUNC(evt_hv_next) {
    EvtWord* args = event->args;
    (void)isFirstCall;
    while (++sSpawnNext < PM64_PARTNER_COUNT) {
        const int p = sSpawnNext;
        const char* model = portPm64PartnerModelMade(p);
        if (model == NULL || !portPm64PartnerMet(p)) {
            continue;
        }
        snprintf(sNames[p], sizeof(sNames[p]), "pc_hv_%d", p);
        evtSetValue(event, args[0], (EvtWord)sNames[p]);
        evtSetValue(event, args[1], (EvtWord)model);
        evtSetFloat(event, args[2], kAt[p][0]);
        evtSetFloat(event, args[3], floorAt(kAt[p][0], kAt[p][1]));
        evtSetFloat(event, args[4], kAt[p][1]);
        if (sFirst == 0) {
            sFirst = p;
        }
        return EVT_RETURN_DONE;
    }
    evtSetValue(event, args[0], 0);
    return EVT_RETURN_DONE;
}

/* the setup of the partners who stand here (their talks) */
USER_FUNC(evt_hv_setup) {
    int p, n = 0;
    (void)isFirstCall;
    memset(sSetup, 0, sizeof(sSetup));
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        if (sNames[p][0] != '\0' && npcNameToPtr_NoAssert(sNames[p]) != NULL) {
            sSetup[n].name = sNames[p];
            /* (no NPC_FLAG_MOVE_ANIM: it plays the tribe's own stand, the Toads' KNP_S_1, which the partners'
               models don't have; they stand still anyway) */
            sSetup[n].flags = NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM;
            sSetup[n].talkEvent = kTalks[p];
            n++;
        }
    }
    evtSetValue(event, event->args[0], (EvtWord)sSetup);
    printf("[pm64] haven: %d partners waiting\n", n);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* after evt_npc_setup (which puts the tribe's animations back): the partners' own stand and talk, S_1 and T_1 (the
 * Toad tribe's are KNP_S_1 and KNP_T_1: "pose name not found" and the model's first animation, in the talk too),
 * and each faces the pedestal's middle (ry 90 on the west, 270 on the east, as Rowf's 270 on the east) */
USER_FUNC(evt_hv_poses) {
    int p;
    (void)event;
    (void)isFirstCall;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        NpcEntry* npc = sNames[p][0] != '\0' ? npcNameToPtr_NoAssert(sNames[p]) : NULL;
        if (npc == NULL) {
            continue;
        }
        strcpy(npc->stayAnim, "S_1");
        strcpy(npc->talkAnim, "T_1");
        strcpy(npc->currentAnim, "S_1");
        animPoseSetAnim(npc->poseId, npc->currentAnim, TRUE);
        npc->direction = kAt[p][0] < 0.0f ? 90.0f : 270.0f;
    }
    return EVT_RETURN_DONE;
}

/* evt_npc_set_tribe (NPC args[0], tribe args[1]) with a copy of the tribe whose stand, talk and first pose are the
 * partners' own S_1 and T_1: the Toad tribe's KNP_S_1, set by evt_npc_set_tribe and again by evt_npc_setup, isn't on
 * a partner's model ("pose name not found", its first animation for a frame). Size and sounds stay the tribe's. */
USER_FUNC(evt_hv_set_tribe) {
    static NpcTribeInfo sTribe;
    EvtWord* args = event->args;
    NpcEntry* npc = npcNameToPtr_NoAssert((const char*)evtGetValue(event, args[0]));
    NpcTribeInfo* tribe = npcGetTribe((const char*)evtGetValue(event, args[1]));
    (void)isFirstCall;
    if (npc == NULL || tribe == NULL) {
        return EVT_RETURN_DONE;
    }
    sTribe = *tribe;
    sTribe.initialAnim = "S_1";
    sTribe.stayAnim = "S_1";
    sTribe.talkAnim = "T_1";
    npc->tribe = &sTribe;
    npc->width = sTribe.width;
    npc->height = sTribe.height;
    strcpy(npc->stayAnim, sTribe.stayAnim);
    strcpy(npc->talkAnim, sTribe.talkAnim);
    strcpy(npc->currentAnim, sTribe.initialAnim);
    animPoseSetAnim(npc->poseId, npc->currentAnim, TRUE);
    npc->footstepSfxA = sTribe.footstepSfxA;
    npc->footstepSfxB = sTribe.footstepSfxB;
    npc->jumpSfx = sTribe.jumpSfx;
    npc->landSfx = sTribe.landSfx;
    npc->footstepStride = sTribe.footstepStride;
    npc->footstepToggle = TRUE;
    npc->footstepAccum = 0.0f;
    return EVT_RETURN_DONE;
}

/* waits for Mario's walk-in to end: his controls back from it (evt_bero_info_run_road's key_onoff(1)), or
 * BeroEXEC's bit 1 (set last by evt_bero_mario_enter: on the east way in it never came, 0x10000 left set, and the
 * scene waited for good), at most 10 s; logs which */
USER_FUNC(evt_hv_walkin_wait) {
    static int sFrames;
    const s32 exec = bero_get_BeroEXEC();
    const BOOL keys = marioChkKey();
    (void)event;
    if (isFirstCall) {
        sFrames = 0;
    }
    if (!(exec & 1) && !keys && ++sFrames < 600) {
        return EVT_RETURN_BLOCK;
    }
    printf("[pm64] haven: walk-in %s (BeroEXEC 0x%x, %d frames)\n",
           (exec & 1) || keys ? "over" : "not over after 10 s, going on", (unsigned)exec, sFrames);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* The area-name banner "Star Haven": up once Mario has arrived in the room and is free there (after the walk-in, and
 * after the first visit's arrival scene), as the other areas' banners come up (place_names_aurora.c); never in the
 * plaza or on the way down the pipe (playtest 12-13: it came up on the pipe's top). */
static void havenBanner(void) {
    if (portTelopUp()) {
        return;
    }
    portTelopShow(portTrGame("Star Haven"));
    printf("[pm64] haven: Mario is in Star Haven, the banner: Star Haven\n");
    fflush(stdout);
}

/* out: 1 the arrival scene is due (first visit, someone to say it), and the first partner's NPC name */
USER_FUNC(evt_hv_arrival) {
    EvtWord* args = event->args;
    const int due = !(swByteGet(PORT_GSW_PM64_HAVEN_FIRST) & 1);
    (void)isFirstCall;
    setTexts();
    evtSetValue(event, args[0], due);
    evtSetValue(event, args[1], sFirst > 0 ? (EvtWord)sNames[sFirst] : 0);
    portDiscoverUsed("haven_pipe"); /* (here: the plaza's way in found, whichever way he came) */
    if (due) {
        swByteSet(PORT_GSW_PM64_HAVEN_FIRST, swByteGet(PORT_GSW_PM64_HAVEN_FIRST) | 1);
        printf("[pm64] haven: the arrival scene\n");
        fflush(stdout);
    } else {
        printf("[pm64] haven: no arrival scene (seen before on this file)\n");
        fflush(stdout);
        havenBanner();
    }
    return EVT_RETURN_DONE;
}

/* tests (TTYD_PM64_LOG or not): the arrival scene's last message closed and Mario has the controls again */
USER_FUNC(evt_hv_arrival_over) {
    const char* test = getenv("TTYD_PM64_HAVEN_TEST");
    (void)event;
    (void)isFirstCall;
    printf("[pm64] haven: the arrival scene is over\n");
    havenBanner();
    if (test != NULL && atoi(test) == 2 && sFirst > 0) {
        /* tests (pm64int_haven_talk): Mario set down beside the first partner, on the ring's inner side (the
           partner faces him), so one step towards him and A talks */
        NpcEntry* npc = npcNameToPtr_NoAssert(sNames[sFirst]);
        MarioWork* mp = marioGetPtr();
        if (npc != NULL && mp != NULL) {
            const float x = npc->position.x + (npc->position.x < 0.0f ? 40.0f : -40.0f);
            mp->position.x = x;
            mp->position.z = npc->position.z;
            mp->position.y = floorAt(x, npc->position.z);
            printf("[pm64] haven test: Mario beside %s (%.0f, %.0f)\n", sNames[sFirst], x, npc->position.z);
        }
    }
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static BeroEntry sBeros[] = {
    {"w_bero", 0, 0, BERO_DIR_AUTO, BERO_POS_AUTO, 0, 0, -1, NULL, -1, NULL, "gor_01", "e_bero", 1, 1, 0, 0},
    {"e_bero", 0, 0, BERO_DIR_AUTO, BERO_POS_AUTO, 0, 0, -1, NULL, -1, NULL, "gor_01", "e_bero", 1, 1, 0, 0},
    {0},
};

/* The arrival scene. Each message takes two presses of A: the first only finishes the typing (msgdrv.c's
 * msgCheckSkip), the second closes it; a scene that got one press a message kept its last window open, and Mario
 * stood still in the way in. The scene waits for Mario's walk-in to end first (evt_hv_walkin_wait), so the
 * walk-in's own key_onoff(1) can't hand Mario the controls under an open message. */
static EVT_BEGIN(hv_arrive_evt)
    WAIT_FRAMES(40)
    CALL(evt_hv_walkin_wait)
    CALL(evt_hv_arrival, LW(0), LW(1))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_mario_key_onoff, 0)
        CALL(evt_mario_normalize)
        /* far back from the plaza's front and low: the great star under the message window, the partners above the scene's bars */
        CALL(evt_cam3d_evt_set, 0, 150, 1100, 0, 225, -330, 1000, 11)
        WAIT_MS(1000)
        CALL(evt_msg_print, 0, STRING("pc_hv_arrive_0"), 0, 0)
        IF_INT_NOT_EQUAL(LW(1), 0)
            CALL(evt_msg_print, 0, STRING("pc_hv_arrive_1"), 0, LW(1))
            CALL(evt_msg_print, 0, STRING("pc_hv_arrive_2"), 0, LW(1))
        END_IF
        CALL(evt_cam3d_evt_off, 500, 11)
        WAIT_MS(500)
        CALL(evt_mario_key_onoff, 1)
        CALL(evt_hv_arrival_over)
    END_IF
    RETURN
EVT_END()

static EVT_BEGIN(hv_sync_out_evt)
    LOOP(0)
        CALL(evt_hv_sync_out)
        WAIT_FRAMES(1)
    END_LOOP
    RETURN
EVT_END()

static EVT_BEGIN(hv_map_init)
    SET_VALUE(LW(0), PTR(sBeros))
    CALL(evt_bero_get_info)
    CALL_CHILD(evt_bero_info_run)
    /* (the Thousand-Year Door's chamber's theme; with Paper Mario 64's music on and a ROM linked, its own Star
       Haven theme in its place: portPm64MusicPick) */
    CALL(evt_snd_bgmon_f, PSND_FADE_IN | PSND_FADE_OUT, STRING("BGM_STG0_TIK2"), 3000)
    LOOP(0)
        CALL(evt_hv_next, LW(0), LW(1), LW(2), LW(3), LW(4))
        IF_INT_EQUAL(LW(0), 0)
            BREAK_LOOP
        END_IF
        CALL(evt_npc_entry, LW(0), LW(1))
        /* (a townsperson's tribe, as Rowf's: キノピオ, without its KNP_ animations: the models' own S_1 and T_1) */
        CALL(evt_hv_set_tribe, LW(0), STRING("\x83\x4C\x83\x6D\x83\x73\x83\x49"))
        CALL(evt_npc_set_position, LW(0), LW(2), LW(3), LW(4))
        CALL(evt_npc_set_anim, LW(0), STRING("S_1"))
    END_LOOP
    CALL(evt_hv_setup, LW(0))
    CALL(evt_npc_setup, LW(0))
    CALL(evt_hv_poses)
    SPAWN_EVENT(hv_sync_out_evt)
    SPAWN_EVENT(hv_arrive_evt)
    RETURN
EVT_END()

/* --- the plaza's way in: a gold pipe where the board stood (a signboard if the pipe can't be placed) --- */

USER_FUNC(evt_hv_sign_texts) {
    (void)event;
    (void)isFirstCall;
    setTexts();
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_hv_go) {
    (void)event;
    (void)isFirstCall;
    printf("[pm64] haven: going down from the plaza\n");
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, HAVEN_MAP, ARRIVE_BERO);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(sign_read)
    CALL(evt_npc_stop_for_event)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_mario_normalize)
    CALL(evt_hv_sign_texts)
    CALL(evt_msg_print, 0, STRING("pc_hv_sign_ask"), 0, 0)
    CALL(evt_msg_select, 0, STRING("pc_hv_sign_rows"))
    CALL(evt_msg_continue)
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_hv_go)
        RETURN
    END_IF
    CALL(evt_mario_key_onoff, 1)
    CALL(evt_npc_start_for_event)
    RETURN
EVT_END()

static EVT_BEGIN(sign_spawn)
    CALL(evt_mobj_signboard, STRING(SIGN), 270, 0, 405, PTR(sign_read), 0)
    RETURN
EVT_END()

static int sSignAsked; /* the corner's way in set up for this visit of the plaza (the pipe, else the sign) */

/* The way in: a gold pipe, the map edits' green pipe drawn gold (port/map_edits.h's PORT_MT_PIPE with
 * PORT_MT_TINT_GOLD: the game's own pipe model, its texture's brightness on a warm gold ramp; its top 30 over the
 * floor as the rooms' own pipes'), gone down as the game's are: stood on and down, CASE_COND_STAND_ON_STICK_DOWN, so
 * the stick, the d-pad, the keyboard's down and the touch controls' stick alike, to the room's east way in (its
 * walk-in and, the first time, the arrival scene). Its place: in the corner's back row, where Rowf stands while
 * Star Haven is closed (with it open he is in the room: pm64_badges_aurora.c), the first of these with floor under
 * it that passes the world's spot check (port/world_npc_clear.h: no way out, door, A spot, person, block or item
 * near), clear of the plaza's walk, the guide (150, 420) and the story's scenes in the corner (180, 420 and 470, 290:
 * pm64_story_aurora.c). Placed for this visit (portMapEditsPlaceNow: gone with the room), only while Star Haven is
 * open, and taken away when it closes in the room. The field items' twinkle (itemdrv.c's stardust) over it now and
 * then. (The game's area-name banner, "Star Haven", comes up in the room itself, once Mario is free there: haven_banner.) The signboard of
 * before (A, "Go there") only stands in its place if the pipe couldn't be placed. */
#define PIPE_ID "pc_hv_pipe"
#define PIPE_TOP 30.0f
static const float kPipeSpots[][2] = {{350.0f, 410.0f}, {350.0f, 365.0f}, {300.0f, 410.0f}};
#define PIPE_SPOTS ((int)(sizeof(kPipeSpots) / sizeof(kPipeSpots[0])))
static int sPipePlaced, sPipeFrames, sOffCheck;
static float sPipeAt[3];

static void pipePlace(void) {
    PortMapThing t;
    char what[96];
    float d = 0.0f;
    int i, pick = -1;
    for (i = 0; i < PIPE_SPOTS && pick < 0; i++) {
        const float x = kPipeSpots[i][0], z = kPipeSpots[i][1], y = floorAt(x, z);
        what[0] = '\0';
        if (fabsf(y) > 12.0f) {
            printf("[pm64] haven pipe: no floor at (%.0f, %.0f) (%.0f)\n", x, z, y);
        } else if (portWorldSpotBlocks(x, y, z, PIPE_ID, what, sizeof(what), &d)) {
            printf("[pm64] haven pipe: (%.0f, %.0f) blocks %s (%.0f away)\n", x, z, what, d);
        } else {
            pick = i;
        }
    }
    if (pick < 0) {
        pick = 0;
        printf("[pm64] haven pipe: no spot clear, the first\n");
    }
    sPipeAt[0] = kPipeSpots[pick][0];
    sPipeAt[2] = kPipeSpots[pick][1];
    sPipeAt[1] = floorAt(sPipeAt[0], sPipeAt[2]);
    portMapEditsRemoveNow(PIPE_ID); /* (never two: one left from before a battle or a scene in the room) */
    portMapThingInit(&t, PORT_MT_PIPE);
    snprintf(t.id, sizeof(t.id), "%s", PIPE_ID);
    t.pos[0] = sPipeAt[0];
    t.pos[1] = sPipeAt[1];
    t.pos[2] = sPipeAt[2];
    t.tint = PORT_MT_TINT_GOLD;
    snprintf(t.to, sizeof(t.to), "%s", HAVEN_MAP);
    snprintf(t.entrance, sizeof(t.entrance), "%s", ARRIVE_BERO);
    sPipePlaced = portMapEditsPlaceNow(&t);
    sPipeFrames = 0;
    printf("[pm64] haven pipe: %s at (%.0f, %.0f, %.0f) in gor_01, gold, down to %s %s\n",
           sPipePlaced ? "placed" : "NOT placed", sPipeAt[0], sPipeAt[1], sPipeAt[2], HAVEN_MAP, ARRIVE_BERO);
    fflush(stdout);
}

/* each field frame in the plaza: the pipe's twinkle, and its name once Mario stands on it */
static void pipeFrame(void) {
    if (sPipeFrames % 50 == 0) {
        effStardustEntry(1, 3, 30, sPipeAt[0], sPipeAt[1] + PIPE_TOP + 25.0f, sPipeAt[2], 16.0f, 16.0f);
    }
    sPipeFrames++;
}

/* Star Haven closed while Mario is in the plaza (a setting, a game unlinked): the pipe (or the sign) goes */
static void cornerOff(void) {
    if (sPipePlaced) {
        portMapEditsRemoveNow(PIPE_ID);
    }
    if (mobjNameToPtrNoAssert(SIGN) != NULL) {
        mobjDelete(SIGN);
    }
    sPipePlaced = 0;
    sSignAsked = 0;
    printf("[pm64] haven: closed: the way in taken away\n");
    fflush(stdout);
}

static void corner(void) {
    if (seqCheckSeq()) {
        return;
    }
    if (sSignAsked) {
        if (++sOffCheck >= 30 && marioChkCtrl()) { /* (twice a second; never under Mario mid-pipe or in a scene) */
            sOffCheck = 0;
            if (!portPm64HavenOn()) {
                cornerOff();
                return;
            }
        }
        if (sPipePlaced) {
            pipeFrame();
        }
        return;
    }
    if (!portPm64HavenOn()) {
        return;
    }
    pipePlace();
    if (!sPipePlaced && mobjNameToPtrNoAssert(SIGN) == NULL) {
        evtEntry(sign_spawn, 10, 0); /* (no pipe: the sign, so the way in is still there) */
        printf("[pm64] haven: the sign in the pipe's place\n");
        fflush(stdout);
    }
    sSignAsked = 1;
    sOffCheck = 0;
    portDiscoverReady("haven_pipe");
}

/* --- fast travel: Star Haven on the Journal map's Special places (warp_map_aurora.c) --- */

static int sTravelAsked;

int portPm64HavenTravelShown(void) {
    return portPm64HavenOn() && (swByteGet(PORT_GSW_PM64_HAVEN_FIRST) & 1);
}

const char* portPm64HavenTravel(void) {
    const MarioWork* mp = marioGetPtr();
    const char* why;
    if (!portPm64HavenTravelShown()) {
        return "Not seen in the story yet.";
    }
    if (portPm64HavenHere()) {
        return "Mario is in Star Haven.";
    }
    if ((why = portTravelDepartRefusal()) != NULL) {
        return why;
    }
    if (portSpecialVisiting() >= 0) {
        return "Not during a Special places visit.";
    }
    if (portCoopStoryFollowerId() >= 0) {
        return "Not while someone is following Mario.";
    }
    if (mp == NULL || mp->currMotionId == MARIO_MOTION_SHIP) {
        return "Only in the field.";
    }
    sTravelAsked = 1;
    printf("[pm64] haven: fast travel asked\n");
    fflush(stdout);
    return NULL;
}

/* the trip asked for, once Mario has his controls in the field (the Journal closed): 1 when it went */
static int travelFrame(void) {
    const char* why;
    if (!sTravelAsked) {
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE && seqGetSeq() != SEQ_MAP_CHANGE) {
        sTravelAsked = 0; /* (the title, a Game Over: dropped) */
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle || marioStGetSystemLevel() != 0 || !marioChkKey() ||
        !marioChkCtrl()) {
        return 0;
    }
    sTravelAsked = 0;
    why = !portPm64HavenOn() ? "Star Haven is closed." : portTravelDepartRefusal();
    if (why != NULL) {
        printf("[pm64] haven: fast travel dropped: %s\n", why);
        fflush(stdout);
        return 0;
    }
    printf("[pm64] haven: fast travel to %s %s\n", HAVEN_MAP, ARRIVE_BERO);
    fflush(stdout);
    portAreaMapsJumped();
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, HAVEN_MAP, ARRIVE_BERO);
    return 1;
}

/* the great star over the dais turns slowly, a turn in 12 s, while the field runs */
static void starTurn(void) {
    static float sAngle;
    if (seqGetSeq() != SEQ_GAME || gp->inBattle || strcmp(gp->currentMapName, HAVEN_MAP) != 0 ||
        mapGetMapObj("hosi") == NULL) {
        return;
    }
    sAngle += 0.5f;
    if (sAngle >= 360.0f) {
        sAngle -= 360.0f;
    }
    mapObjRotate("hosi", 0.0f, sAngle, 0.0f);
}

/* --- the bosses' groups ---
 * Each linked game's bosses stand together, one part of the plaza each: Sticker Star's the back
 * (round behind the dais, z -395 and further back, west of x 140), Super Paper Mario's the west side (x -140 and
 * further out, in front of the back), Paper Mario 64's the east side, x 140 and further out, its back corner too
 * (the east group still piled up at the right of the room's wide view; with the corner behind
 * the east side theirs the big ones stand deep and apart). Their spots: pm64_story_aurora.c's Star Haven rows, spm_bosses_aurora.c's and
 * ss_bosses_aurora.c's kBoss (their own) and kSpots (the shared ones, each game's in its own part);
 * tools/port/gen_haven_room.py's SPOTS holds them all and checks the same parts, their floor and their walls.
 * (A playtest: Mizzter Blizzard stood on the west among Super Paper Mario's: his own spot too near Gooper Blooper's,
 * and the shared spots all west of the dais; Petey Piranha and Bowser Jr. stood there by design, and two of Paper
 * Mario 64's among Super Paper Mario's on the west.)
 * Within a group each boss stands clear of the others by its size as drawn (half its width, each, and IN_GAP
 * between), so each reads as its own figure from the room's camera: before, Super Paper Mario's stood in a pile on the
 * west (O'Chunks before Count Bleck, the board before Mr. L) and Paper Mario 64's big ones (Huff N. Puff, Bowser,
 * Tubba Blubba) in one crowd by the east way in, where Mario and Kersti arrive. The way in from each side is kept
 * clear (ARRIVE_CLEAR from where Mario arrives, nothing in the walkway's lane, z WALK_Z0 and forward).
 * $TTYD_HAVEN_SPOTS (tests, the row place_haven_groups): once a visit, 300 frames in (Paper Mario 64's sizes as
 * drawn: once each has been drawn, 900 at the most), each boss standing in the room is listed with its game, its
 * spot, its width as drawn, its part, its floor and anything it stands in or crowds, then the verdict. */
#define GROUP_BACK_Z (-395.0f)
#define GROUP_SIDE_X 140.0f
#define GROUP_GAP 100.0f   /* the least between two games' bosses */
#define IN_GAP 15.0f       /* the least between two bosses as drawn (their half widths and this) */
#define NPC_GAP 15.0f      /* the least between a boss as drawn and another NPC (Rowf, a partner, the collector) */
#define ARRIVE_CLEAR 150.0f /* from where Mario (and Kersti at his shoulder) comes in, either way */
#define WALK_Z0 (-50.0f)   /* the walkways' back edge: the lane from each way in along the plaza's front */
#define WALK_X 140.0f      /* (out of the middle: there the plaza's open front) */

static const char* bossGame(const char* name) {
    if (strncmp(name, "pc_pm64_sb", 10) == 0) {
        return "pm64";
    }
    if (strncmp(name, "pc_spmb_", 8) == 0 && name[8] >= '0' && name[8] <= '9' && name[9] == '\0') {
        return "spm";
    }
    if (strncmp(name, "pc_ssb_", 7) == 0 && name[7] >= '0' && name[7] <= '9' && name[8] == '\0') {
        return "ss";
    }
    return NULL;
}

static int groupOf(const char* game) {
    return strcmp(game, "ss") == 0 ? 0 : strcmp(game, "spm") == 0 ? 1 : 2; /* the back, the west, the east */
}

static int inGroup(int group, float x, float z) {
    return group == 0 ? z <= GROUP_BACK_Z && x < GROUP_SIDE_X
           : group == 1 ? x <= -GROUP_SIDE_X && z > GROUP_BACK_Z
                        : x >= GROUP_SIDE_X;
}

/* half a boss's width as drawn, the field's units: Paper Mario 64's its sprite's visible pixels (0: not drawn yet),
 * Super Paper Mario's and Sticker Star's their model's box (their NPC's width is 0.8 of it: spm_bosses_aurora.c's
 * evt_spmb_set_tribe, ss_bosses_aurora.c's) */
static float bossHalf(const NpcEntry* n, const char* game) {
    float half, bottom, top;
    if (strcmp(game, "pm64") == 0) {
        return portPm64FieldLookBounds(atoi(n->description + 10), &half, &bottom, &top) ? half : 0.0f;
    }
    return n->width / 1.6f;
}

static void spotCheck(void) {
    static const char* const kPart[3] = {"the back", "the west", "the east"};
    static int sFrames, sDone;
    NpcWork* nw;
    int i, j, count[3] = {0, 0, 0}, bad = 0;
    float half[NPC_FIELD_MAX_COUNT];
    if (getenv("TTYD_HAVEN_SPOTS") == NULL) {
        return;
    }
    if (!portPm64HavenHere() || seqCheckSeq()) {
        if (strcmp(gp->currentMapName, HAVEN_MAP) != 0) {
            sFrames = sDone = 0;
        }
        return;
    }
    if (gp->inBattle || sDone || ++sFrames < 300 || (nw = npcGetWorkPtr()) == NULL) {
        return;
    }
    for (i = 0; i < nw->total && i < NPC_FIELD_MAX_COUNT; i++) {
        const NpcEntry* n = &nw->entries[i];
        const char* game = (n->flags & NPC_FLAG_USED) ? bossGame(n->description) : NULL;
        half[i] = game != NULL ? bossHalf(n, game) : n->width * 0.5f;
        if (game != NULL && half[i] <= 0.0f) {
            if (sFrames < 900) {
                return; /* (not drawn yet: wait) */
            }
            half[i] = 15.0f;
        }
    }
    sDone = 1;
    for (i = 0; i < nw->total && i < NPC_FIELD_MAX_COUNT; i++) {
        const NpcEntry* n = &nw->entries[i];
        const char* game = (n->flags & NPC_FLAG_USED) ? bossGame(n->description) : NULL;
        const float x = n->position.x, y = n->position.y, z = n->position.z;
        const float wall = half[i] > 15.0f ? half[i] : 15.0f;
        f32 hx, hy, hz, d, nx, ny, nz;
        char what[256];
        int k, g, ok = 1;
        if (game == NULL) {
            continue;
        }
        g = groupOf(game);
        count[g]++;
        what[0] = '\0';
        if (!inGroup(g, x, z)) {
            snprintf(what + strlen(what), sizeof(what) - strlen(what), ", STRAY: not in %s", kPart[g]);
            ok = 0;
        }
        if (hypotf(x - 490.0f, z - 30.0f) < ARRIVE_CLEAR || hypotf(x + 490.0f, z - 30.0f) < ARRIVE_CLEAR ||
            (fabsf(x) >= WALK_X && z + half[i] > WALK_Z0)) {
            snprintf(what + strlen(what), sizeof(what) - strlen(what), ", IN THE WAY IN");
            ok = 0;
        }
        d = 1000.0f;
        if (hitCheckFilter(NULL, &hx, &hy, &hz, &d, &nx, &ny, &nz, x, 400.0f, z, 0.0f, -1.0f, 0.0f) == NULL ||
            fabsf(hy - y) > 3.0f) {
            snprintf(what + strlen(what), sizeof(what) - strlen(what), ", OFF THE FLOOR");
            ok = 0;
        }
        for (k = 0; k < 8; k++) {
            const float a = (float)k * 0.7853982f;
            d = wall;
            if (hitCheckFilter(NULL, &hx, &hy, &hz, &d, &nx, &ny, &nz, x, y + 15.0f, z, sinf(a), 0.0f, cosf(a)) !=
                NULL) {
                snprintf(what + strlen(what), sizeof(what) - strlen(what), ", IN A WALL");
                ok = 0;
                break;
            }
        }
        for (j = 0; j < nw->total && j < NPC_FIELD_MAX_COUNT; j++) {
            const NpcEntry* o = &nw->entries[j];
            const char* og;
            float apart;
            if (j == i || !(o->flags & NPC_FLAG_USED)) {
                continue;
            }
            apart = hypotf(o->position.x - x, o->position.z - z);
            og = bossGame(o->description);
            if (apart < (n->width + o->width) * 0.5f) {
                snprintf(what + strlen(what), sizeof(what) - strlen(what), ", INSIDE %s", o->description);
                ok = 0;
            } else if (og != NULL && groupOf(og) != g && apart < GROUP_GAP) {
                snprintf(what + strlen(what), sizeof(what) - strlen(what), ", AMONG %s's: %s %.0f away", og,
                         o->description, apart);
                ok = 0;
            } else if (apart < half[i] + half[j] + (og != NULL ? IN_GAP : NPC_GAP)) {
                snprintf(what + strlen(what), sizeof(what) - strlen(what), ", CROWDS %s: %.0f away, %.0f the least",
                         o->description, apart, half[i] + half[j] + (og != NULL ? IN_GAP : NPC_GAP));
                ok = 0;
            }
        }
        printf("[haven] boss %s %s at %.0f %.0f %.0f, %.0f wide: %s%s\n", game, n->description, x, y, z,
               half[i] * 2.0f, kPart[g], ok ? ", on the floor, clear" : what);
        bad += !ok;
    }
    printf("[haven] boss groups: %s: ss %d in the back, spm %d in the west, pm64 %d in the east\n",
           bad ? "FAIL" : "ok", count[0], count[1], count[2]);
    fflush(stdout);
}

static void frameHook(void) {
    static int sTestAsked;
    if (gp == NULL) {
        return;
    }
    titleWatch();
    starTurn();
    spotCheck();
    if (travelFrame()) {
        return;
    }
    if (!sTestAsked && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && getenv("TTYD_PM64_HAVEN_TEST") != NULL &&
        portPm64HavenOn() && marioStGetSystemLevel() == 0) {
        /* tests: straight to the room once a game runs, by the east way in (3: the west's) */
        sTestAsked = 1;
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, HAVEN_MAP, atoi(getenv("TTYD_PM64_HAVEN_TEST")) == 3 ? "w_bero" : ARRIVE_BERO);
        return;
    }
    if (seqGetSeq() != SEQ_GAME || gp->inBattle || strcmp(gp->currentMapName, "gor_01") != 0) {
        /* (out of the plaza, or another sequence than the field and a battle in it: its pipe or sign went with
           it; a battle's field keeps its things) */
        if (strcmp(gp->currentMapName, "gor_01") != 0 || (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE)) {
            sSignAsked = 0;
            sPipePlaced = 0;
        }
        return;
    }
    corner();
}

/* (each map load starts the partners' list again) */
static void mapStart(void) {
    sSpawnNext = 0;
    sFirst = 0;
    memset(sNames, 0, sizeof(sNames));
}

static EVT_BEGIN(hv_map_init_wrap)
    CALL(evt_hv_sign_texts)
    CALL_CHILD(hv_map_init)
    RETURN
EVT_END()

USER_FUNC(evt_hv_map_start) {
    (void)event;
    (void)isFirstCall;
    mapStart();
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(hv_init)
    CALL(evt_hv_map_start)
    CALL_CHILD(hv_map_init_wrap)
    RETURN
EVT_END()

void portPm64HavenInit(void) {
    /* (the room's files made now, before the mods' first apply hands them to the game; tik_05's text, as before) */
    portModsAddHostMap(HAVEN_MAP, hv_init, portPm64HavenRoomMake() ? PORT_PM64_HAVEN_FILES : "tik_05");
    portModsSetHostMapText(HAVEN_MAP, "tik_05");
    portWhoSpeaksAddNamer(speakerName);
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
