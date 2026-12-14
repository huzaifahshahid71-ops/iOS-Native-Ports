/* The curtain call and the Wrapped card (port/include/port/wrapped.h).
 *
 * The curtain call is a battle of its own: on a map the mode adds in Rogueport's area ("gor_cc", with the
 * harbour's files: gor_00), whose script starts a battle from a hidden stand-in NPC, as the exhibition rings do
 * (exhibition_aurora.c). The battle is Lord Crump's prologue stage with the audience, no enemies, and the
 * credits' music. Once Mario and the partner have come on (the battle's first act), the battle's turns never
 * start (BattleSequenceManager held at its step 2; BattleCheckConcluded says no: an empty enemy side isn't a
 * win) and the show runs instead: Mario bows; each partner the file has steps out from the back of the stage,
 * bows to the audience and steps back (the partner already on stage bows where it stands); then each boss the
 * file has beaten (the trophy room's, with their own idle, walk and bow animations: the models without a bow
 * tip forward instead); then the partners come out together and everyone bows. The audience cheers each bow.
 * Then the battle ends interrupted (result 5: no reward, nothing counted) and the map's script goes on: back to
 * the room it was played from, or, after the credits, the Wrapped card and the title.
 *
 * The performers are the game's own models (animPoseEntry, the battle's pool), drawn by us on the battle's 3D
 * camera, at most two at a time (then the six partners of the finale); each is let go as it leaves, and all of
 * them when the show ends or is skipped. A (or a click or tap) brings on the next performer; B, Start or a click
 * or tap on the Skip key skips to the end (v2); the controllers' input is ours
 * while it runs (portCurtainPad). Never online or in a replay.
 *
 * The Wrapped card (2D, the game's font and window frame, so a picture taken of it has it): this file's
 * numbers (the lifetime stats and the Wrapped counters). After the curtain call that followed the credits, and
 * on demand in the field (the game paused under it). A or B closes it, X (or its button) saves a picture: the
 * buttons are hidden for the frames the picture is taken in. */
#include "port/wrapped.h"
#include "port/text_scale.h"
#include "port/labs.h"
#include "port/stats.h"
#include "port/costume.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/widescreen.h"
#include "port/remake_3d.h" /* portRemakeMapsOn: the remake stage's front fence */
#include "port/playbill.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/button_markup.h"
#include "port/ui_kit.h"
#include "port/map_edits.h" /* portMapEditsPutMario: back at the spot it began from */
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "battle/battle_camera.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_party.h"
#include "battle/battle_unit.h"
#include "unit/unit_mario.h"
#include "data/item_data.h"
#include "data/mapdata.h"
#include "driver/animdrv.h"
#include "system.h" /* irand: Smorg's swarm's stir */
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "driver/windowdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_fade.h"
#include "evt/evt_npc.h"
#include "evt/evt_seq.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "win/win_main.h"
#include <dolphin/mtx.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */

#define CC_MAP "gor_cc"
#define CC_FILES "gor_00"
#define CC_AREA "gor"
#define CC_SETUP 2 /* btlsetup_gor_tbl's Lord Crump in the prologue: his stage */
#define CC_MUSIC "BGM_STAFF_ROLL1"

enum { CC_OFF, CC_GOING, CC_BATTLE };
static int sState;
static int sFromCredits; /* after the credits: the Wrapped card and the title follow */
static int sSkip;
static int sNext; /* (v2) A, a click or a tap: the next performer now */
static char sReturn[16];
static float sReturnPos[3]; /* Mario's spot in sReturn as it began */
static int sReturnPut;      /* goBack asked: Mario to sReturnPos once the room is up */
static int sAsk; /* __atomic: the curtain call asked for from a menu */

/* --- the performers ---------------------------------------------------------- */

enum { ACT_MODEL, ACT_UNIT };
typedef struct Act {
    int kind;      /* ACT_MODEL: a model of ours; ACT_UNIT: the partner on stage, which bows where it stands */
    const char* model;
    const char* idle;
    const char* walk; /* NULL: it glides on its idle */
    const char* bow;  /* NULL: it tips forward */
    float scale;      /* 0: the stage's own (its model's height brought to STAGE_H, at most 1) */
    char name[64];
    /* the cast card (v2): its role over the name ("Partner", "Chapter 2"), the line under it (a partner's
       party-menu words, a boss's place from the Tattle Log), both in the game's encoding */
    char role[32];
    char line[160];
    /* the role's kind, so the card says it in the language of the moment (r62: a language changed during the show
       left "Partner" English): 'p' a partner, 'b' a boss (its chapter), 'c' the whole company (the Playbill's line) */
    char roleKind;
    int chapter;
    /* its battle size (BattleUnitKind's height and width), 0: the model's own box (Smorg's box says 10 tall) */
    float sizeH, sizeW;
    float frame; /* the camera's room round it, times its size (1: as measured) */
} Act;

#define MAX_ACTS 32
static Act sActs[MAX_ACTS];
static int sActCount;

/* the bosses, as the trophy room has them (trophy_room_aurora.c kCutOuts: the models' idle poses and sizes
 * checked there), with their walks and bows where the model has one (its animations' W_1 and O_1) */
typedef struct BossAct {
    const char* model;
    const char* idle;
    const char* walk;
    const char* bow;
    float scale; /* the trophy room's (small, for the field); the stage works out its own (Act.scale 0) */
    int refight; /* portModeBossBeaten's boss, or -1: Bonetail (his flag) */
    int kind;    /* the unit kind its name is the Tattle log's */
    int chapter; /* its chapter on the cast card: 0 the prologue, -1 the Pit */
    float sizeH, sizeW; /* its battle size when the model's box is no guide (0: the box) */
    float stageScale;   /* its scale on the stage (0: worked out from its size) */
    float frame;        /* the camera's room round it, times its size (0: 1) */
} BossAct;

static const BossAct kBossActs[] = {
    {"c_gesso", "GSO_N2_1", NULL, NULL, 0.16f, 1, UNIT_BLOOPER, 0},
    {"c_chorobon_k", "CBN_N_1", "CBN_W_1", NULL, 1.0f, 2, UNIT_GOLD_FUZZY, 1},
    /* (her stand leans her head out past the measured box: cut at the picture's left edge where Gloomtail's
       stand fitted, r62) */
    {"c_gonbaba", "GNB_N_1", NULL, NULL, 0.16f, 3, UNIT_HOOKTAIL, 1, 0.0f, 0.0f, 0.0f, 1.15f},
    {"c_majyorin", "MJR_N_1", "MJR_W_1", NULL, 0.55f, 4, UNIT_BELDAM_CHAPTER2, 2},
    {"c_maririn", "MRR_N_1", "MRR_W_1", NULL, 0.5f, 4, UNIT_MARILYN_CHAPTER2, 2},
    {"c_mb_robo_1b", "MGN_S_1", "MGN_W_1", NULL, 0.3f, 5, UNIT_MAGNUS, 2},
    {"c_m_gansu", "N_1", "W_1", NULL, 0.45f, 6, UNIT_MACHO_GRUBBA, 3},
    /* (his second fight's kind: the first's Tattle name is "?????", his name not guessed yet, r62_adfix14) */
    {"c_ranpel", "N_1", "W_1", "O_1", 0.6f, 7, UNIT_DOOPLISS_CHAPTER4_FIGHT2, 4},
    /* (his battle's stand: KRT_N_1 the heap. Framed by the box he was a close-up of bones filling the picture,
       r62: the model's reach is past its box) */
    {"c_korutesu1", "KRT_S_1", NULL, NULL, 0.3f, 8, UNIT_CORTEZ, 5, 0.0f, 0.0f, 0.0f, 1.2f},
    {"c_kanbu", "N_1", "W_1", NULL, 0.55f, 9, UNIT_LORD_CRUMP_CHAPTER5, 5},
    /* (his battle stand S_1_1, framed by his battle size 80x160: S_1_3 is his weak pose and the model's box says 10
       tall, so the camera came in on an empty spot, r62) */
    /* (his model is only his swarm's joints: the swarm drawn on them (SMORG_MODEL), sized and centred by them, at
       the stage's own scale; 80x160 only if they can't be read) */
    {"c_g_moamoa_b", "S_1_1", NULL, NULL, 0.2f, 10, UNIT_SMORG, 6, 80.0f, 160.0f, 0.0f, 1.15f},
    {"c_mb_robo_2b", "MGN_S_1", "MGN_W_1", NULL, 0.3f, 11, UNIT_MAGNUS2_0, 7},
    {"c_gonbaba_b", "GNB_S_3", NULL, NULL, 0.16f, 12, UNIT_GLOOMTAIL, 8},
    {"c_shuryo", "N_1", "W_1", "O_1", 0.55f, 13, UNIT_GRODUS, 8},
    {"c_koopa", "KPA_N_3", "KPA_W_1", "KPA_O_1", 0.45f, 14, UNIT_BOWSER_CHAPTER8, 8},
    {"c_kamek_bb", "N_1", "W_1", NULL, 0.65f, 14, UNIT_KAMMY_KOOPA, 8},
    {"c_b_peach_b", "KRT_S_1", "KRT_W_1", NULL, 0.5f, 15, UNIT_SHADOW_QUEEN_PEACH, 8},
    {"c_honezuka", "KRT_Z_1", NULL, NULL, 0.16f, -1, UNIT_BONETAIL, -1},
};

/* the partners' party-menu words (win_party.c's winPartyDt), by partner id */
static const char* const kPartyMenuTag[8] = {NULL,
                                              "msg_menu_party_kuri",
                                              "msg_menu_party_noko",
                                              "msg_menu_party_bom",
                                              "msg_menu_party_yoshi",
                                              "msg_menu_party_cloud",
                                              "msg_menu_party_vivi",
                                              "msg_menu_party_chu"};

/* a role's words on the card: "Prologue", "Chapter 3", "The Pit of 100 Trials" (English keys, portTrGame'd) */
static void chapterRole(int chapter, char* out, size_t size) {
    if (chapter == 0) {
        snprintf(out, size, "%s", portTrGame("Prologue"));
    } else if (chapter < 0) {
        snprintf(out, size, "%s", portTrGame("The Pit of 100 Trials"));
    } else {
        snprintf(out, size, portTrGame("Chapter %d"), chapter);
    }
}
#define BOSS_ACTS ((int)(sizeof(kBossActs) / sizeof(kBossActs[0])))

/* the partners in the order they join */
static const int kPartyOrder[7] = {PARTNER_GOOMBELLA, PARTNER_KOOPS, PARTNER_FLURRIE, PARTNER_YOSHI,
                                   PARTNER_VIVIAN, PARTNER_BOBBERY, PARTNER_MSMOWZ};

/* a text of the game's with its control tags and line breaks left out */
static void plainText(const char* s, char* out, size_t size) {
    size_t n = 0;
    out[0] = '\0';
    if (s == NULL) {
        return;
    }
    for (; *s != '\0' && n + 1 < size; s++) {
        if (*s == '<') {
            while (*s != '\0' && *s != '>') {
                s++;
            }
            if (*s == '\0') {
                break;
            }
            continue;
        }
        if (*s == '\n') {
            continue;
        }
        out[n++] = *s;
    }
    out[n] = '\0';
}

/* a text of the game's as one running line: its control tags and line breaks as single spaces, and, when long, cut
   after its first sentence (the cast card's one or two lines) */
static void flatText(const char* s, char* out, size_t size, size_t cutPast) {
    size_t n = 0, cut = 0;
    out[0] = '\0';
    if (s == NULL || size == 0) {
        return;
    }
    for (; *s != '\0' && n + 1 < size; s++) {
        char c = *s;
        if (c == '<') {
            while (*s != '\0' && *s != '>') {
                s++;
            }
            if (*s == '\0') {
                break;
            }
            c = ' ';
        } else if (c == '\n' || c == '\r') {
            c = ' ';
        }
        if (c == ' ' && (n == 0 || out[n - 1] == ' ')) {
            continue;
        }
#if VERSION < VERSION_US
        /* (the Japanese release's text is Shift-JIS: a two-byte letter kept whole, and its sentence ends 。！？
           (81 42, 81 49, 81 48) cut as the period does; the Yoshi card ran on past its first sentence into the
           next one's button icon, shown as a blank, and stopped mid-sentence, J1 g3a_1_ja lab_curtain_call_look_ja) */
        if (((u8)c >= 0x81 && (u8)c <= 0x9F) || ((u8)c >= 0xE0 && (u8)c <= 0xFC)) {
            if (s[1] == '\0' || n + 2 >= size) {
                break;
            }
            out[n++] = c;
            out[n++] = *++s;
            if (cut == 0 && n >= 24 && (u8)c == 0x81 && ((u8)*s == 0x42 || (u8)*s == 0x49 || (u8)*s == 0x48)) {
                cut = n;
            }
            continue;
        }
#endif
        out[n++] = c;
        /* (a sentence's end only past its first 24 letters: Ms. Mowz's line was cut to "Ms.", r62) */
        if (cut == 0 && n >= 24 && (c == '.' || c == '!' || c == '?') && (s[1] == ' ' || s[1] == '\n' || s[1] == '<')) {
            cut = n;
        }
    }
    while (n > 0 && out[n - 1] == ' ') {
        n--;
    }
    out[n] = '\0';
    if (cutPast > 0 && n > cutPast && cut > 0) {
        out[cut] = '\0';
    }
}

static void partnerName(int pid, char* out, size_t size) {
    char tag[16];
    if (pid == PARTNER_YOSHI) {
        plainText(pouchGetYoshiName(), out, size);
        return;
    }
    snprintf(tag, sizeof(tag), "name_party%d", pid - 1);
    plainText(msgSearch(tag), out, size);
}

static void unitName(int kind, char* out, size_t size) {
    const TattleEntry* t = kind > 0 ? battleGetUnitMonosiriPtr(kind) : NULL;
    plainText(t != NULL && t->enemyTag != NULL ? msgSearch(t->enemyTag) : NULL, out, size);
}

static const char* poseOf(const PoseTableEntry* t, int type) {
    int i;
    for (i = 0; t != NULL && i < 64; i++) {
        if (t[i].poseType == type) {
            return t[i].poseName;
        }
        if (t[i].poseType >= BTL_POSE_STAY_DEFAULT) {
            break;
        }
    }
    return NULL;
}

static const BattleUnitKindPart* bodyPart(const BattleUnitKind* k) {
    int i;
    if (k == NULL || k->parts == NULL || k->numParts <= 0) {
        return NULL;
    }
    for (i = 0; i < k->numParts; i++) {
        if (k->parts[i].attributes & PART_ATTR_MAIN) {
            return &k->parts[i];
        }
    }
    return &k->parts[0];
}

static int partnerOnStage(BattleWork* wp) {
    BattleUnit* u = wp != NULL ? BattleGetPartyPtr(wp) : NULL;
    int p;
    for (p = 1; u != NULL && p <= 7; p++) {
        if (BattleTransPartyIdToUnitKind(p) == u->currentKind) {
            return p;
        }
    }
    return 0;
}

static int bossEarned(const BossAct* b) {
    return b->refight >= 0 ? portModeBossBeaten(b->refight) : swGet(GSWF_JON_BONETAIL_DEFEATED) != 0;
}

static int partnerAct(int pid, int onStage, Act* a) {
    const BattleUnitType kind = BattleTransPartyIdToUnitKind(pid);
    const BattleUnitKindPart* part;
    memset(a, 0, sizeof(*a));
    partnerName(pid, a->name, sizeof(a->name));
    snprintf(a->role, sizeof(a->role), "%s", portTrGame("Partner"));
    a->roleKind = 'p';
    if (pid > 0 && pid < 8) {
        flatText(msgSearch(kPartyMenuTag[pid]), a->line, sizeof(a->line), 90);
    }
    if (pid == onStage) {
        a->kind = ACT_UNIT;
        return 1;
    }
    if (kind < TYPE_PARTNER_MIN || kind >= TYPE_PARTNER_MAX) {
        return 0;
    }
    part = bodyPart(entryunit_party[kind - UNIT_GOOMBELLA].unitKindParams);
    if (part == NULL || part->modelName == NULL) {
        return 0;
    }
    a->kind = ACT_MODEL;
    a->model = part->modelName;
    a->idle = poseOf(part->poseTable, BTL_POSE_NORMAL);
    if (a->idle == NULL) {
        a->idle = poseOf(part->poseTable, BTL_POSE_STAY_DEFAULT);
    }
    a->walk = poseOf(part->poseTable, BTL_POSE_WALK);
    a->bow = poseOf(part->poseTable, BTL_POSE_APPEAL);
    a->scale = 1.0f;
    return a->idle != NULL;
}

/* the acts: the partners, then the bosses; and the partners of the finale (those not on stage) */
static Act sFinale[7];
static int sFinaleCount;

static void buildActs(BattleWork* wp) {
    PouchData* pouch = pouchGetPtr();
    const int onStage = partnerOnStage(wp);
    int i;
    sActCount = 0;
    sFinaleCount = 0;
    for (i = 0; pouch != NULL && i < 7 && sActCount < MAX_ACTS; i++) {
        const int pid = kPartyOrder[i];
        if (!(pouch->partyData[pid].flags & POUCH_PARTY_FLAG_JOINED)) {
            continue;
        }
        if (partnerAct(pid, onStage, &sActs[sActCount])) {
            if (sActs[sActCount].kind == ACT_MODEL) {
                sFinale[sFinaleCount++] = sActs[sActCount];
            }
            sActCount++;
        }
    }
    for (i = 0; i < BOSS_ACTS && sActCount < MAX_ACTS; i++) {
        const BossAct* b = &kBossActs[i];
        Act* a = &sActs[sActCount];
        if (!bossEarned(b)) {
            continue;
        }
        memset(a, 0, sizeof(*a));
        a->kind = ACT_MODEL;
        a->model = b->model;
        a->idle = b->idle;
        a->walk = b->walk;
        a->bow = b->bow;
        a->scale = b->stageScale; /* (0: the stage's own, worked out from the model's height as it comes on) */
        a->frame = b->frame > 0.0f ? b->frame : 1.0f;
        unitName(b->kind, a->name, sizeof(a->name));
        chapterRole(b->chapter, a->role, sizeof(a->role));
        a->roleKind = 'b';
        a->chapter = b->chapter;
        a->sizeH = b->sizeH;
        a->sizeW = b->sizeW;
        {
            const TattleEntry* t = battleGetUnitMonosiriPtr(b->kind);
            flatText(t != NULL && t->locationTag != NULL ? msgSearch(t->locationTag) : NULL, a->line, sizeof(a->line),
                     90);
        }
        sActCount++;
    }
    printf("[curtain] %d performers (%d partners in the finale)\n", sActCount, sFinaleCount);
    fflush(stdout);
}

/* --- the stage ----------------------------------------------------------------- */

/* where they stand: the bow at the front, right of centre (Mario's side is the left); they come from the back */
#define FRONT_X 70.0f
/* (the remake's stage draws its front fence (18 tall) at z 45, 20 in front of a performer at 25, and
   the low camera looked through its chain and posts at their lower half: the Gold Fuzzy half hidden. With the remake's
   stage drawn they stand at -5 and the camera comes in from at least 90 up, which clears it; the GameCube's stage (its
   rail at z 71) keeps 25 and 70) */
static float frontZ(void) {
    return portRemakeMapsOn() ? -5.0f : 25.0f;
}
#define FRONT_Z frontZ()
#define BACK_Z (-90.0f)
#define ROW_X 10.0f
#define ROW_STEP 34.0f
#define ROW_Z (-30.0f)
#define BOW_TILT 0.45f /* radians, a model without a bow */

/* an act's frames (v2, the performer's turn): in at the back, forward to the mark, their signature pose (T_SIG), the
   bow (T_BOW), back and out (fading as it goes); the next one starts once it has gone (T_NEXT). A ("Next") sends the
   one out to T_BOW at once. */
/* (the next one came on at T_BACK while the one before still walked back: the camera closed on the newcomer through
   Hooktail's and Gloomtail's backs, a lurch, and Cortez's bones stood behind Lord Crump, r62_adfix14) */
#define T_IN 30
#define T_FWD 75
#define T_SIG 75
#define T_BOW 150
#define T_BACK 205
#define T_OUT 240
#define T_NEXT T_OUT
#define T_CARD_OFF (T_OUT - 14) /* the card down as it is mostly faded (at T_BACK it stood on the mark without one) */
#define T_UNIT_NEXT 120 /* the partner on stage */
#define T_INTRO 110
#define T_FINALE_BOW 40
#define T_FINALE_UP 110
#define T_FINALE_END 190

/* the stage's sizes: a boss's model brought to STAGE_H tall (never past its own size), so the dragons and the
   giants read on the stage and the small ones stay as they are; the battle's 3D camera's fovY is 25 */
#define STAGE_H 100.0f
#define STAGE_W 180.0f /* the widest a performer stands on the stage */
#define STAGE_MIN_SCALE 0.12f
#define DRAW_K 2.0f /* animPoseDrawMtx's scale for the performers, the battle's own (battle_disp.c) */
#define CAM_TAN_HALF 0.2217f

typedef struct Actor {
    int pose; /* -1: none */
    const Act* act;
    const char* anim;
    const char* sig; /* its signature: the model's first attack animation (".._A.."), or NULL */
    float x, z, alpha, tilt, scale, height, width;
    float ox, oz; /* its body's middle off the model's origin (at its stage scale): drawn that much back, so the
                     body stands on the mark (Smorg's swarm stands well off his) */
    int t;
    int carded; /* its cast card has been put up */
    int swarm;  /* Smorg: his swarm's pose + 1 (0: none), smorgSwarm */
} Actor;

/* Smorg's model (c_g_moamoa_b) is only the joints his swarm hangs from: the battle and the Tattle Log draw his body
   as c_n_moa_a's along g_moamoa_chain_tbl's links (win_log.c). Alone on the stage it was nothing, the stage empty
   whatever its scale (r62_adfix14 lab_curtain_call_play 62 s) */
#define SMORG_MODEL "c_g_moamoa_b"
#define SMORG_SWARM_MODEL "c_n_moa_a"
#define CORTEZ_MODEL "c_korutesu1"
#define SMORG_SWARM 300 /* (the Tattle Log's 500 at a portrait's size; fewer read the same at the stage's) */

static void letGoSwarm(Actor* a, int release) {
    if (a->swarm > 0 && release) {
        animPoseRelease(a->swarm - 1);
    }
    a->swarm = 0;
}

#define MAX_OUT 8
static Actor sOut[MAX_OUT];
enum { SHOW_NONE, SHOW_INTRO, SHOW_ACTS, SHOW_FINALE, SHOW_OVER };
static int sShow, sShowT, sNextAct, sUnitT = -1;
static char sCaption[64];
static int sCaptionT; /* frames left */

static void releaseAll(void) {
    int i;
    for (i = 0; i < MAX_OUT; i++) {
        if (sOut[i].pose >= 0) {
            animPoseRelease(sOut[i].pose);
        }
        letGoSwarm(&sOut[i], 1);
        sOut[i].pose = -1;
        sOut[i].act = NULL;
    }
}

/* forgotten, never let go (the battle's pool is gone: a reset, a Game Over) */
static void forgetAll(void) {
    int i;
    for (i = 0; i < MAX_OUT; i++) {
        letGoSwarm(&sOut[i], 0);
        sOut[i].pose = -1;
        sOut[i].act = NULL;
    }
}

static void setAnim(Actor* a, const char* name) {
    if (a->pose >= 0 && name != NULL && a->anim != name) {
        animPoseSetAnim(a->pose, name, 1);
        a->anim = name;
    }
}

/* An animation's kind: the last part of its name that starts with a letter ("GNB_A_1" A, "N_1" N, "GSO_N2_1" N2,
 * "S_1_3" S). The game's models name them so: N/S stand, W walk, R run, A attack, D damage, O bow, T talk. */
static char animKind(const char* name) {
    char kind = 0;
    const char* p = name;
    while (p != NULL && *p != '\0') {
        if ((*p >= 'A' && *p <= 'Z') && (p == name || p[-1] == '_')) {
            kind = *p;
        }
        p++;
    }
    return kind;
}

/* the performer's signature for its turn: the first attack animation its model has (kind A), or NULL */
static const char* signatureOf(int pose) {
    const AnimationPoseData* d = pose >= 0 ? animPoseGetAnimBaseDataPtr(pose) : NULL;
    int i;
    if (d == NULL || d->anims == NULL) {
        return NULL;
    }
    for (i = 0; i < d->animCount; i++) {
        if (animKind(d->anims[i].name) == 'A') {
            return d->anims[i].name;
        }
    }
    return NULL;
}

static Actor* bringOut(const Act* act, float x, float z) {
    int i, pose;
    i = 0;
    while (i < MAX_OUT && sOut[i].act != NULL) {
        i++;
    }
    if (i >= MAX_OUT || !portCosmeticPoolRoom()) {
        printf("[curtain] no room for %s\n", act->model);
        fflush(stdout);
        return NULL;
    }
    pose = animPoseEntry(act->model, 1);
    if (pose < 0) {
        printf("[curtain] %s didn't load\n", act->model);
        fflush(stdout);
        return NULL;
    }
    memset(&sOut[i], 0, sizeof(sOut[i]));
    sOut[i].pose = pose;
    sOut[i].act = act;
    sOut[i].x = x;
    sOut[i].z = z;
    {
        /* its stage size: the model's own height (and its radius, for the long ones) brought to STAGE_H */
        /* (the file's own box: its height/radius fields say 5 for every boss model, r60: all "10 tall", so the
           dragons filled the picture and the small ones were framed from the closest the camera comes) */
        const AnimationPoseData* d = animPoseGetAnimBaseDataPtr(pose);
        float h = animPoseGetHeight(pose), r = animPoseGetRadius(pose);
        float s = act->scale;
        if (d != NULL) {
            const float bh = d->bboxMax.y - d->bboxMin.y, bx = d->bboxMax.x - d->bboxMin.x,
                        bz = d->bboxMax.z - d->bboxMin.z;
            if (bh > h && bh < 5000.0f) {
                h = bh;
            }
            if ((bx > bz ? bx : bz) * 0.5f > r && (bx > bz ? bx : bz) < 5000.0f) {
                r = (bx > bz ? bx : bz) * 0.5f;
            }
        }
        /* (the model's own units: drawn at the battle's DRAW_K (actorDisp), so on the stage DRAW_K times that. Taken
           as the stage's they were half the drawn size: Flurrie measured 25 tall stood twice Goombella's size and
           was framed far too tight, Bowser, Hooktail and the Shadow Queen cropped, r62_adfix14) */
        h *= DRAW_K;
        r *= DRAW_K;
        if (act->sizeH > 0.0f && h < act->sizeH * 0.5f) {
            h = act->sizeH;
            r = act->sizeW * 0.5f;
        }
        if (strcmp(act->model, SMORG_MODEL) == 0) {
            /* his swarm (SMORG_MODEL): its pose, and his size and middle from his links' joints, posed */
            /* (the joints as a draw would place them, model space: portAnimPoseGroupMatrices. The pose's own world
               positions are only written by a draw) */
            static Mtx sGroups[256];
            Vec lo = {1e9f, 1e9f, 1e9f}, hi = {-1e9f, -1e9f, -1e9f};
            Mtx id;
            int k, swarm, groups;
            animPoseSetAnim(pose, act->idle, 1);
            animPoseWorldPositionEvalOn(pose); /* (actorDisp: the links' ends, each draw) */
            animPoseMain(pose);
            PSMTXIdentity(id);
            groups = portAnimPoseGroupMatrices(pose, id, sGroups, 256);
            for (k = 0; groups > 0 && k < g_moamoa_chain_max * 2; k++) {
                const MoaChain* c = &g_moamoa_chain_tbl[k / 2];
                const int gi = animPoseGetGroupIdx(pose, (k & 1) ? c->to : c->from);
                Vec p;
                if (gi < 0 || gi >= groups) {
                    continue;
                }
                p.x = sGroups[gi][0][3];
                p.y = sGroups[gi][1][3];
                p.z = sGroups[gi][2][3];
                lo.x = p.x < lo.x ? p.x : lo.x;
                lo.y = p.y < lo.y ? p.y : lo.y;
                lo.z = p.z < lo.z ? p.z : lo.z;
                hi.x = p.x > hi.x ? p.x : hi.x;
                hi.y = p.y > hi.y ? p.y : hi.y;
                hi.z = p.z > hi.z ? p.z : hi.z;
            }
            if (hi.y > lo.y) {
                /* (from the floor; a link's swarm stands about 5 round it. Model units, DRAW_K on the stage) */
                h = (hi.y + 10.0f) * DRAW_K;
                r = (((hi.x - lo.x) > (hi.z - lo.z) ? (hi.x - lo.x) : (hi.z - lo.z)) * 0.5f + 10.0f) * DRAW_K;
                sOut[i].ox = (lo.x + hi.x) * 0.5f * DRAW_K;
                sOut[i].oz = (lo.z + hi.z) * 0.5f * DRAW_K;
            }
            swarm = animPoseEntry(SMORG_SWARM_MODEL, 1);
            if (swarm >= 0) {
                animPoseSetAnim(swarm, "S_1", 1);
                sOut[i].swarm = swarm + 1;
            }
            printf("[curtain] Smorg's swarm %s: joints %.0f..%.0f x, %.0f..%.0f y, %.0f..%.0f z\n",
                   swarm >= 0 ? "on" : "didn't load", lo.x, hi.x, lo.y, hi.y, lo.z, hi.z);
            fflush(stdout);
        } else if (strcmp(act->model, CORTEZ_MODEL) == 0) {
            /* Cortez: his box holds his attacks' reach (the swords swung out), so sized by it he stood at 0.23, a
               small heap of bones under a wide camera among bosses that fill the picture (r62_adfix17 16/24). His
               size and middle from his joints in his stand, posed, a little room round them for the bones' ends */
            static Mtx sJoints[256];
            Vec lo = {1e9f, 1e9f, 1e9f}, hi = {-1e9f, -1e9f, -1e9f};
            Mtx id;
            int k, groups;
            animPoseSetAnim(pose, act->idle, 1);
            animPoseMain(pose);
            PSMTXIdentity(id);
            groups = portAnimPoseGroupMatrices(pose, id, sJoints, 256);
            for (k = 0; k < groups; k++) {
                const float px = sJoints[k][0][3], py = sJoints[k][1][3], pz = sJoints[k][2][3];
                if (px < -2000.0f || px > 2000.0f || py < -2000.0f || py > 2000.0f || pz < -2000.0f || pz > 2000.0f) {
                    continue; /* (a part parked out of sight) */
                }
                lo.x = px < lo.x ? px : lo.x;
                lo.y = py < lo.y ? py : lo.y;
                lo.z = pz < lo.z ? pz : lo.z;
                hi.x = px > hi.x ? px : hi.x;
                hi.y = py > hi.y ? py : hi.y;
                hi.z = pz > hi.z ? pz : hi.z;
            }
            if (hi.y > lo.y && hi.x > lo.x) {
                h = (hi.y + 10.0f) * DRAW_K;
                r = (((hi.x - lo.x) > (hi.z - lo.z) ? (hi.x - lo.x) : (hi.z - lo.z)) * 0.5f + 10.0f) * DRAW_K;
                sOut[i].ox = (lo.x + hi.x) * 0.5f * DRAW_K;
                sOut[i].oz = (lo.z + hi.z) * 0.5f * DRAW_K;
            }
            printf("[curtain] Cortez by his joints (%d): %.0f..%.0f x, %.0f..%.0f y, %.0f..%.0f z\n", groups, lo.x,
                   hi.x, lo.y, hi.y, lo.z, hi.z);
            fflush(stdout);
        }
        if (s <= 0.0f) {
            s = h > STAGE_H ? STAGE_H / h : 1.0f;
            if (2.0f * r * s > STAGE_W) { /* (the long ones too: a dragon's length, Blooper's tentacles) */
                s = STAGE_W / (2.0f * r);
            }
            s = s < STAGE_MIN_SCALE ? STAGE_MIN_SCALE : s;
        }
        sOut[i].scale = s;
        sOut[i].ox *= s;
        sOut[i].oz *= s;
        sOut[i].height = (h > 1.0f ? h : 40.0f) * s;
        sOut[i].width = (r > 1.0f ? 2.0f * r : 40.0f) * s;
    }
    /* (its attack only for the small ones: a big one's lunges at the camera, Hooktail and Gloomtail filled the
       picture and Blooper and Bowser were cropped in theirs, r62) */
    sOut[i].sig = sOut[i].height < 90.0f && act->frame <= 1.0f ? signatureOf(pose) : NULL; /* (none for one framed
                                                                                            wider: a big one shrunk) */
    setAnim(&sOut[i], act->idle);
    printf("[curtain] on stage: %s, %.0f tall at scale %.2f%s%s\n", act->model, sOut[i].height, sOut[i].scale,
           sOut[i].sig != NULL ? ", its turn " : "", sOut[i].sig != NULL ? sOut[i].sig : "");
    fflush(stdout);
    return &sOut[i];
}

static void letGo(Actor* a) {
    if (a->pose >= 0) {
        animPoseRelease(a->pose);
    }
    letGoSwarm(a, 1);
    a->pose = -1;
    a->act = NULL;
}

static void cheer(int ending) {
    if (ending) {
        BattleAudienceJoyEnding();
    }
    BattleAudienceJoySACLecture(); /* (a cheer, and the crowd jumps) */
}

/* the cast card: the act it is for (NULL: Mario's, the overture) */
static const Act* sCardAct;
static int sCardNo; /* its place in the running order, 1-based (0: none) */

static void caption(const char* name) {
    snprintf(sCaption, sizeof(sCaption), "%s", name);
    sCaptionT = name[0] != '\0' ? 0x7FFFFFFF : 0; /* (up until the next one or the finale) */
    if (name[0] != '\0') {
        printf("[curtain] bow: %s\n", name);
        fflush(stdout);
    }
}

/* the camera: free (mode 3), gliding in frames to frame something h tall and w wide standing at (x, 0, z), big; or
   the battle's own wide view (focusWide). Logged as it goes, for the clip's judge. */
#define CAM_GLIDE 32
static void focusOnIn(float x, float z, float h, float w, int glide) {
    const float aspect = portWidescreenAspect() > 1.0f ? portWidescreenAspect() : 1.3333f;
    float d = h / (2.0f * CAM_TAN_HALF * 0.5f);           /* its height half the picture's */
    const float dw = w / (2.0f * CAM_TAN_HALF * aspect * 0.7f); /* its width at most 70% of it */
    float atY;
    d = d > dw ? d : dw;
    d = d < 190.0f ? 190.0f : d > 720.0f ? 720.0f : d; /* (from 150 Flurrie filled the picture, r62) */
    /* the look-at three quarters up it: it stands in the picture's lower half, its head under the cast card (from
       h * 0.6 the card covered Koops', Magnus's, Grodus's and the Shadow Queen's heads, r62) */
    atY = h * 0.75f + 4.0f;
    if (_battleWorkPointer == NULL) {
        return;
    }
    btl_camera_set_mode(0, 3);
    {
        /* (from at least 70 up (90 with the remake's stage), over the stage's front rail: r60's short casts, Koops, Yoshi, the Gold Fuzzy, stood
           behind it when the camera came in at their own height) */
        float eyeY = atY + d * 0.16f;
        {
            const float minY = portRemakeMapsOn() ? 90.0f : 70.0f;
            eyeY = eyeY < minY ? minY : eyeY;
        }
        btl_camera_set_moveto(0, x, eyeY, z + d, x, atY, z, glide, 4);
    }
    printf("[curtain] camera on %.0f %.0f: %.0f tall, %.0f wide, from %.0f away in %d frames\n", x, z, h, w, d, glide);
    fflush(stdout);
}

static void focusOn(float x, float z, float h, float w) {
    focusOnIn(x, z, h, w, CAM_GLIDE);
}

static void focusWide(void) {
    if (_battleWorkPointer != NULL) {
        btl_camera_set_mode(0, 3);
        btl_camera_set_moveto(0, 0.0f, 110.0f, 750.0f, 0.0f, 60.0f, 0.0f, 45, 4);
    }
}

static void focusUnit(BattleUnit* u) {
    f32 x, y, z;
    if (u == NULL) {
        return;
    }
    BtlUnit_GetPos(u, &x, &y, &z);
    focusOn(x, z, (float)BtlUnit_GetHeight(u) > 8.0f ? (float)BtlUnit_GetHeight(u) : 40.0f, 50.0f);
}

static void unitBow(BattleUnit* u, int on) {
    if (u != NULL) {
        BtlUnit_SetBodyAnimType(u, on ? BTL_POSE_APPEAL : BTL_POSE_STAY_DEFAULT);
    }
}

/* Mario and the partner on stage step out of the picture while the others take their turns: a big one's camera
   (Hooktail's, Cortez's) stands far enough back to show Mario beside it, r62_adfix14 34 s. Faded by their parts'
   colour (battle_disp.c: dispColor.a = baseAlpha * color.a), then hidden, shadow and all; back for their own turns
   and the finale. */
static float sGuestsA = 1.0f;
static int sGuestsHid;

static void unitFade(BattleUnit* u, float alpha) {
    BattleUnitPart* p;
    if (u == NULL) {
        return;
    }
    for (p = u->parts; p != NULL; p = p->nextPart) {
        p->color.a = (u8)(alpha * 255.0f);
    }
}

static void guestsShow(BattleWork* wp, float target) {
    BattleUnit* units[2];
    int k;
    units[0] = wp != NULL ? BattleGetMarioPtr(wp) : NULL;
    units[1] = wp != NULL ? BattleGetPartyPtr(wp) : NULL;
    sGuestsA += target > sGuestsA ? 1.0f / 15.0f : target < sGuestsA ? -1.0f / 15.0f : 0.0f;
    sGuestsA = sGuestsA < 0.0f ? 0.0f : sGuestsA > 1.0f ? 1.0f : sGuestsA;
    for (k = 0; k < 2; k++) {
        BattleUnit* u = units[k];
        if (u == NULL) {
            continue;
        }
        unitFade(u, sGuestsA);
        if (sGuestsA <= 0.0f) {
            u->attributeFlags |= UNIT_ATTR_HIDDEN | UNIT_ATTR_NO_SHADOW;
        } else if (sGuestsHid) {
            u->attributeFlags &= ~(UNIT_ATTR_HIDDEN | UNIT_ATTR_NO_SHADOW);
        }
    }
    if ((sGuestsA <= 0.0f) != sGuestsHid) {
        sGuestsHid = sGuestsA <= 0.0f;
        printf("[curtain] Mario and the partner %s\n", sGuestsHid ? "out of the picture" : "back on stage");
        fflush(stdout);
    }
}

static float ease(float t) {
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    return t * t * (3.0f - 2.0f * t);
}

static int othersOnStage(const Actor* a) {
    int i;
    for (i = 0; i < MAX_OUT; i++) {
        if (&sOut[i] != a && sOut[i].act != NULL && sOut[i].t > 0 && sOut[i].t < T_OUT) {
            return 1;
        }
    }
    return 0;
}

static float frameOf(const Act* act) {
    return act->frame > 0.0f ? act->frame : 1.0f; /* (0: a partner's, the company's) */
}

/* one performer's turn (v2): in at the back (the camera closing on its mark), forward, its signature pose (the
   card up, a cheer), the bow, back, out */
static void actorStep(Actor* a) {
    const Act* act = a->act;
    const int t = a->t++;
    /* the camera on it where it comes in, then along with it to its mark (r60: framed on the mark from the start,
       the empty stage first and a clipped close-up of it walking into the shot) */
    /* (each glide done before the next starts: the second cut into the first, a lurch, r62_adfix14 37 s; the second
       as long as its walk, so the camera goes along with it) */
    if (t == 0) {
        focusOnIn(a->x, BACK_Z, a->height * frameOf(act), a->width * frameOf(act), T_IN);
    } else if (t == T_IN) {
        focusOnIn(a->x, FRONT_Z, a->height * frameOf(act), a->width * frameOf(act), T_FWD - T_IN);
    }
    /* its card as it walks forward (from its mark on, a shot between turns caught Yoshi there with none), once the
       one before it has left the stage (r62: Beldam's card up while Hooktail was still walking off) */
    if (!a->carded && t >= T_IN && t < T_CARD_OFF && !othersOnStage(a)) {
        a->carded = 1;
        sCardAct = act;
        caption(act->name);
    }
    if (t < T_IN) {
        a->alpha = (float)t / T_IN;
        a->z = BACK_Z;
    } else if (t < T_FWD) {
        setAnim(a, act->walk != NULL ? act->walk : act->idle);
        a->alpha = 1.0f;
        a->z = BACK_Z + (FRONT_Z - BACK_Z) * ease((float)(t - T_IN) / (T_FWD - T_IN));
    } else if (t < T_BOW) {
        if (t == T_SIG) {
            setAnim(a, a->sig != NULL ? a->sig : act->idle);
            cheer(0);
        } else if (t == T_SIG + 50 && a->sig != NULL) {
            setAnim(a, act->idle); /* (an attack is a one-shot: back to its stand for the rest of the turn) */
        }
        a->alpha = 1.0f;
        a->z = FRONT_Z;
        a->tilt = 0.0f;
    } else if (t < T_BACK) {
        if (t == T_BOW) {
            setAnim(a, act->bow != NULL ? act->bow : act->idle);
            cheer(0);
        }
        a->alpha = 1.0f;
        a->z = FRONT_Z;
        a->tilt = act->bow != NULL ? 0.0f : BOW_TILT * sinf(3.14159265f * (float)(t - T_BOW) / (T_BACK - T_BOW));
    } else if (t < T_OUT) {
        if (t == T_CARD_OFF && sCardAct == act) {
            sCardAct = NULL;
            caption(""); /* (the card goes with them) */
        }
        setAnim(a, act->walk != NULL ? act->walk : act->idle);
        a->tilt = 0.0f;
        a->z = FRONT_Z + (BACK_Z - FRONT_Z) * ease((float)(t - T_BACK) / (T_OUT - T_BACK));
        a->alpha = 1.0f - ease((float)(t - T_BACK) / (T_OUT - T_BACK)); /* (gone by T_OUT, when the next comes on) */
    } else {
        letGo(a);
    }
}

/* "Next": the one on stage goes straight to its bow (and the next one comes on as it does) */
static void hurry(void) {
    int i;
    for (i = 0; i < MAX_OUT; i++) {
        Actor* a = &sOut[i];
        if (a->act != NULL && a->t < T_BOW) {
            if (a->t < T_SIG) {
                /* (not at the mark yet: its card and its cheer first, the bow next frame) */
                sCardAct = a->act;
                caption(a->act->name);
                a->carded = 1;
                a->z = FRONT_Z;
                a->alpha = 1.0f;
            }
            a->t = T_BOW;
        }
    }
}

static void actorDisp(CameraId cam, void* param) {
    Actor* a = (Actor*)param;
    Mtx m, r, s;
    const u8 alpha = (u8)(a->alpha * 255.0f);
    (void)cam;
    if (a->pose < 0 || a->act == NULL || alpha == 0) {
        return;
    }
    PSMTXTrans(m, a->x - a->ox, 0.0f, a->z - a->oz); /* (its body's middle on the mark) */
    PSMTXRotRad(r, 'x', a->tilt);
    PSMTXConcat(m, r, m);
    PSMTXScale(s, a->scale, a->scale, a->scale);
    PSMTXConcat(m, s, m);
    animPoseSetMaterialEvtColor(a->pose, (GXColor){0xFF, 0xFF, 0xFF, alpha});
    animPoseSetMaterialFlagOn(a->pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
    animPoseDrawMtx(a->pose, m, 1, 0.0f, DRAW_K);
    animPoseDrawMtx(a->pose, m, 2, 0.0f, DRAW_K);
    animPoseDrawMtx(a->pose, m, 3, 0.0f, DRAW_K);
    if (a->swarm > 0) {
        /* Smorg's body: his swarm along his links, as win_log.c's Tattle picture draws it; the links' ends are the
           pose's world positions, which the draw above just wrote under m (the stage's place and scale) */
        const int sw = a->swarm - 1;
        Vec** wpos = animPoseGetAnimPosePtr(a->pose)->worldPositions;
        static int sCnt[64], sIdx[SMORG_SWARM];
        int i, k;
        if (wpos == NULL || *wpos == NULL || g_moamoa_chain_max <= 0 || g_moamoa_chain_max > 64) {
            return;
        }
        memset(sCnt, 0, sizeof(sCnt));
        for (i = 0; i < SMORG_SWARM; i++) {
            sIdx[i] = sCnt[i % g_moamoa_chain_max]++;
        }
        animPoseSetMaterialEvtColor(sw, (GXColor){0xFF, 0xFF, 0xFF, alpha});
        animPoseSetMaterialFlagOn(sw, ANIM_MATERIAL_FLAG_EVT_COLOR);
        for (i = 0; i < SMORG_SWARM; i++) {
            const MoaChain* c;
            const Vec *pa, *pb;
            Mtx t;
            float f, j;
            int ga, gb;
            k = i % g_moamoa_chain_max;
            c = &g_moamoa_chain_tbl[k];
            ga = animPoseGetGroupIdx(a->pose, c->from);
            gb = animPoseGetGroupIdx(a->pose, c->to);
            if (ga < 0 || gb < 0) {
                continue;
            }
            pa = &(*wpos)[ga];
            pb = &(*wpos)[gb];
            f = (float)sIdx[i] / (float)sCnt[k];
            j = 5.0f * a->scale * DRAW_K; /* (the Tattle picture's stir, at the stage's scale) */
            PSMTXTrans(t, pa->x * f + pb->x * (1.0f - f) + j * (float)(5 - irand(10)) / 5.0f,
                       pa->y * f + pb->y * (1.0f - f) + j * (float)(5 - irand(10)) / 5.0f,
                       pa->z * f + pb->z * (1.0f - f) + j * (float)(5 - irand(10)) / 5.0f);
            PSMTXConcat(t, s, t);
            animPoseDrawMtx(sw, t, 1, 0.0f, DRAW_K);
            animPoseDrawMtx(sw, t, 2, 0.0f, DRAW_K);
            animPoseDrawMtx(sw, t, 3, 0.0f, DRAW_K);
        }
    }
}

/* --- the 2D: the performer's name, the title and the skip ---------------------------- */

static const GXColor kInk = {0x20, 0x20, 0x20, 0xFF};
static const GXColor kSoft = {0x60, 0x58, 0x50, 0xFF};

static float textWidth(const char* s, float scale) {
    return (float)FontGetMessageWidth(s) * scale;
}

static void text(float x, float y, float scale, GXColor c, const char* s) {
    FontDrawStart_alpha(c.a);
    FontDrawScale(scale);
    c.a = 0xFF; /* (the alpha once: FontDrawStart_alpha scales the colour's, a fade went as its square) */
    FontDrawColor(c);
    FontDrawString(x, y, s);
}

/* a text in a room: narrowed to fit */
static void textIn(float x, float y, float scale, float room, GXColor c, const char* s) {
    const float w = textWidth(s, scale);
    if (w > room && w > 0.0f) {
        FontDrawStart_alpha(c.a);
        FontDrawScaleVec((Vec){scale * room / w, scale, scale});
        c.a = 0xFF;
        FontDrawColor(c);
        FontDrawString(x, y, s);
        return;
    }
    text(x, y, scale, c, s);
}

/* a button: a frame with its text, (x, y) its top left; and whether a point is in it */
typedef struct Box {
    float x, y, w, h;
} Box;

/* kind: the kit's window for where it stands (port/ui_kit.h): PORT_UI_WIN_BATTLE over the show (the battle's own
   label), 0 on the card (a key of the card's window) */
static void button(const Box* b, const char* label, int kind, u8 a) {
    /* its button's picture ({A}: port/button_markup.h) centred on the capitals, a little over their height */
    const float keepText = portButtonsGameTextScale(0.6f), keepIcon = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    if (kind != 0) {
        portUiWindowKind(kind, b->x, b->y, b->w, b->h, PORT_UI_WHITE, (float)a / 255.0f);
    } else {
        portUiKey(b->x, b->y, b->w, b->h, 0, a);
    }
    textIn(b->x + (b->w - (textWidth(label, 0.6f) < b->w - 16.0f ? textWidth(label, 0.6f) : b->w - 16.0f)) / 2.0f,
           b->y - 4.0f, 0.6f, b->w - 16.0f, (GXColor){kInk.r, kInk.g, kInk.b, a}, label);
    portButtonsGameIconScale(keepIcon);
    portButtonsGameTextScale(keepText);
}

static int inBox(const Box* b, float x, float y) {
    return x >= b->x && x <= b->x + b->w && y <= b->y && y >= b->y - b->h;
}

/* the keys along the top right (v2): Next and Skip, each the battle's own label; where they stand this frame */
#define KEY_W 116.0f
#define KEY_H 28.0f
static Box sNextBox, sSkipBox;
static float sKeysDrop; /* how far keysPlace moved them down off the touch controls (the cast card goes with them) */

static float keyWidth(const char* label) {
    /* (as wide as its label: de "Überspringen" was squeezed into KEY_W, its B icon shrunk below A's, review
       r64_adfix19) */
    const float w = textWidth(label, 0.6f) + 24.0f;
    return w > KEY_W ? w : KEY_W;
}

static void keysPlace(void) {
    const float edge = portUiSafeHalfWidth() < 304.0f ? portUiSafeHalfWidth() : 304.0f;
    const float skipW = keyWidth(portTrGame("{B} Skip")), nextW = keyWidth(portTrGame("{A} Next"));
    float top = portUiSafeTop() - 24.0f;
    float x = edge - 14.0f - skipW - nextW - 8.0f;
    /* (off the touch controls on a phone, the two together: in from the side, or under the top middle's row of
       buttons when they stand over them, the cast card under them moved down as much: J1 g1a
       lab_curtain_call_phone_land 02_stage_ui, the top strip over Next) */
    portUiTouchPlace(&x, &top, skipW + nextW + 8.0f, KEY_H);
    sKeysDrop = portUiSafeTop() - 24.0f - top;
    sNextBox = (Box){x, top, nextW, KEY_H};
    sSkipBox = (Box){x + nextW + 8.0f, top, skipW, KEY_H};
}

/* the cast card's line, cut to two lines at its width (the rest of the words are the Journal's) */
static void twoLines(const char* line, float width, char* out, size_t size) {
    snprintf(out, size, "%s", line);
    while (portUiTextLines(0.6f, width, out) > 2 && strlen(out) > 8) {
        char* sp = strrchr(out, ' ');
        if (sp == NULL) {
            break;
        }
        *sp = '\0';
    }
}

static void showDisp2D(CameraId cam, void* param) {
    const u32 seed = portRandState();
    const float edge = portUiSafeHalfWidth() < 304.0f ? portUiSafeHalfWidth() : 304.0f;
    (void)cam;
    (void)param;
    if (sState != CC_BATTLE || sShow == SHOW_NONE || sShow == SHOW_OVER) {
        return;
    }
    keysPlace();
    {
        /* the show's name, top left, and Next and Skip, top right: the battle's own labels (its command names'
           box), at the picture's safe edges */
        const char* title = portTrGame("Curtain call");
        const float tw = textWidth(title, 0.75f) + 28.0f;
        portUiWindowKind(PORT_UI_WIN_BATTLE, -edge + 16.0f, portUiSafeTop() - 24.0f, tw, 32.0f, PORT_UI_WHITE, 1.0f);
        text(-edge + 30.0f, portUiSafeTop() - 24.0f - 6.0f, 0.75f, kInk, title);
        if (sShow != SHOW_FINALE) {
            button(&sNextBox, portTrGame("{A} Next"), PORT_UI_WIN_BATTLE, 0xFF);
        }
        button(&sSkipBox, portTrGame("{B} Skip"), PORT_UI_WIN_BATTLE, 0xFF);
    }
    if (sCaptionT > 0 && sCaption[0] != '\0') {
        /* The cast card (v2): high, under the title row, never over the stage's floor where the performer stands
           (it was at y -120, low over the boards); the battle's announcement window: the role small over the name,
           the name big, the line under it (two lines at most), the running order's count at its right */
        const Act* act = sCardAct;
        char roleNow[32], lineNow[160];
        const char* role = act != NULL ? act->role : portTrGame("Starring");
        const char* line = act != NULL ? act->line : "";
        if (act != NULL && act->roleKind == 'p') {
            role = portTrGame("Partner");
        } else if (act != NULL && act->roleKind == 'b') {
            chapterRole(act->chapter, roleNow, sizeof(roleNow));
            role = roleNow;
        } else if (act != NULL && act->roleKind == 'c') {
            role = portTrGame("The whole company");
            /* (the Playbill's share only once there is one: "0% complete" read as a fault, r62) */
            lineNow[0] = '\0';
            if (portPlaybillPercent() > 0) {
                snprintf(lineNow, sizeof(lineNow), portTrGame("The Playbill: %d%% complete"), portPlaybillPercent());
            }
            line = lineNow;
        }
        const float maxW = 2.0f * edge - 40.0f < 520.0f ? 2.0f * edge - 40.0f : 520.0f;
        const float nameW = textWidth(sCaption, 1.0f);
        const float lineW = line[0] != '\0' ? textWidth(line, 0.6f) : 0.0f;
        const float top = portUiSafeTop() - 64.0f - sKeysDrop;
        float w = nameW + 48.0f;
        int lines = 0;
        char count[16], two[160];
        count[0] = '\0';
        two[0] = '\0';
        if (sCardNo > 0 && sActCount > 0) {
            snprintf(count, sizeof(count), "%d / %d", sCardNo, sActCount);
        }
        w = lineW + 48.0f > w ? lineW + 48.0f : w;
        w = w < 300.0f ? 300.0f : w > maxW ? maxW : w;
        if (line[0] != '\0') {
            twoLines(line, w - 40.0f, two, sizeof(two));
            lines = portUiTextLines(0.6f, w - 40.0f, two);
        }
        portUiWindowKind(PORT_UI_WIN_ANNOUNCE, -w / 2.0f, top, w, 64.0f + 17.0f * (float)lines, PORT_UI_WHITE, 1.0f);
        portUiText(-w / 2.0f + 20.0f, top - 6.0f, 0.55f, PORT_UI_GOLD, PORT_UI_LEFT | PORT_UI_SQUEEZE, w * 0.6f, role);
        if (count[0] != '\0') {
            portUiText(w / 2.0f - 20.0f, top - 6.0f, 0.55f, PORT_UI_DIM, PORT_UI_RIGHT, 0.0f, count);
        }
        textIn(-(nameW < w - 40.0f ? nameW : w - 40.0f) / 2.0f, top - 24.0f, 1.0f, w - 40.0f, kInk, sCaption);
        if (lines > 0) {
            portUiText(0.0f, top - 56.0f, 0.6f, PORT_UI_HEAD, PORT_UI_CENTRE, w - 40.0f, two);
        }
    }
    portRandSetState(seed);
}

/* the finale's card: the title the player wears (else the file's name) and how much of the Playbill is done
   (port/include/port/playbill.h; read only) */
static Act sFinaleAct;
static void finaleCard(void) {
    const char* title = portPlaybillTitleName(portTrGame);
    memset(&sFinaleAct, 0, sizeof(sFinaleAct));
    snprintf(sFinaleAct.role, sizeof(sFinaleAct.role), "%s", portTrGame("The whole company"));
    if (title != NULL && title[0] != '\0') {
        snprintf(sFinaleAct.name, sizeof(sFinaleAct.name), "%s", title);
    } else {
        plainText(gp != NULL ? (const char*)gp->playerName : "", sFinaleAct.name, sizeof(sFinaleAct.name));
    }
    sFinaleAct.roleKind = 'c'; /* (its role and the Playbill's line made as the card draws: showDisp2D) */
    sCardAct = &sFinaleAct;
    caption(sFinaleAct.name[0] != '\0' ? sFinaleAct.name : portTrGame("Mario"));
    printf("[curtain] finale card: %s, playbill %d%%\n", sFinaleAct.name, portPlaybillPercent());
    fflush(stdout);
}

/* --- the show's frames (the battle's step 2, held) --------------------------------------- */

static void endBattle(BattleWork* wp) {
    BattleUnit* mario = BattleGetMarioPtr(wp);
    releaseAll();
    sGuestsA = 1.0f;
    guestsShow(wp, 1.0f); /* (seen again, whatever the show was at) */
    unitBow(mario, 0);
    unitBow(BattleGetPartyPtr(wp), 0);
    wp->flags |= BATTLE_FLAG_INTERRUPTED;
    BattleSetSeq(wp, SEQ_UNKNOWN, 3);
    BattleSetSeq(wp, SEQ_END, 0x7000000);
    printf("[curtain] %s\n", sSkip ? "skipped" : "done");
    fflush(stdout);
    sShow = SHOW_OVER;
}

static int anyOut(void) {
    int i;
    for (i = 0; i < MAX_OUT; i++) {
        if (sOut[i].act != NULL) {
            return 1;
        }
    }
    return 0;
}

static void showStep(BattleWork* wp) {
    BattleUnit* mario = BattleGetMarioPtr(wp);
    BattleUnit* partner = BattleGetPartyPtr(wp);
    int i;
    if (sShow == SHOW_NONE) {
        buildActs(wp);
        memset(sOut, 0, sizeof(sOut));
        forgetAll();
        sShow = SHOW_INTRO;
        sShowT = 0;
        sNextAct = 0;
        sUnitT = -1;
        sCaptionT = 0;
        sGuestsA = 1.0f;
        sGuestsHid = 0;
    }
    if (sSkip) {
        endBattle(wp);
        return;
    }
    if (sNext) {
        /* "Next": the overture to its end, the performer out there to their bow, the partner on stage to the next,
           the finale to its end */
        sNext = 0;
        printf("[curtain] next\n");
        fflush(stdout);
        if (sShow == SHOW_INTRO) {
            unitBow(mario, 0);
            sShowT = T_INTRO - 1;
        } else if (sShow == SHOW_ACTS) {
            hurry();
            if (sUnitT >= 0) {
                unitBow(partner, 0);
                sUnitT = T_UNIT_NEXT - 1;
            }
        } else if (sShow == SHOW_FINALE && sShowT < T_FINALE_UP) {
            sShowT = T_FINALE_UP - 1;
        }
    }
    sShowT++;
    if (sCaptionT > 0) {
        sCaptionT--;
    }
    switch (sShow) {
    case SHOW_INTRO:
        if (sShowT == 1) {
            /* the overture: the camera on Mario and the partner beside him (on Mario alone Goombella stood half out
               of the picture, r62), the card "Starring" and the file's name at once */
            f32 mx, my, mz, px, py, pz;
            char who[64];
            if (mario != NULL && partner != NULL) {
                BtlUnit_GetPos(mario, &mx, &my, &mz);
                BtlUnit_GetPos(partner, &px, &py, &pz);
                focusOn((mx + px) * 0.5f, (mz + pz) * 0.5f, 40.0f, fabsf(mx - px) + 60.0f);
            } else {
                focusUnit(mario);
            }
            plainText(gp != NULL ? (const char*)gp->playerName : "", who, sizeof(who));
            sCardAct = NULL;
            sCardNo = 0;
            caption(who[0] != '\0' ? who : portTrGame("Mario"));
        } else if (sShowT == 10) {
            cheer(1);
        } else if (sShowT == 20) {
            unitBow(mario, 1);
        } else if (sShowT == 85) {
            unitBow(mario, 0);
        } else if (sShowT >= T_INTRO) {
            caption("");
            sShow = SHOW_ACTS;
            sShowT = 0;
        }
        break;
    case SHOW_ACTS: {
        int ready = 1, finaleNow = 0;
        /* the one before far enough along */
        for (i = 0; i < MAX_OUT; i++) {
            if (sOut[i].act != NULL && sOut[i].t < T_NEXT) {
                ready = 0;
            }
        }
        if (sUnitT >= 0) {
            if (++sUnitT == 95) {
                unitBow(partner, 0);
            }
            if (sUnitT < T_UNIT_NEXT) {
                ready = 0;
            } else {
                sUnitT = -1;
                if (sCardAct != NULL && sCardAct->kind == ACT_UNIT) {
                    sCardAct = NULL;
                    caption("");
                }
            }
        }
        if (ready && sNextAct < sActCount) {
            const Act* act = &sActs[sNextAct++];
            sCardNo = sNextAct;
            if (act->kind == ACT_UNIT) {
                /* the partner on stage: its turn where it stands, the camera on it */
                focusUnit(partner);
                unitBow(partner, 1);
                cheer(0);
                sCardAct = act;
                caption(act->name);
                sUnitT = 0;
            } else {
                (void)bringOut(act, FRONT_X, BACK_Z); /* (not loaded: the next one's turn) */
            }
        } else if (ready && sNextAct >= sActCount && !anyOut()) {
            /* (the company stays where bringOut puts it, the camera wide: the acts' step below took each to the back
               row and the camera onto the last of them, the finale's card over an empty stage, r62) */
            finaleNow = 1;
            sShow = SHOW_FINALE;
            sShowT = 0;
            sCardAct = NULL;
            sCardNo = 0;
            caption("");
            finaleCard();
            focusWide(); /* (the whole company: the stage's own wide view) */
            for (i = 0; i < sFinaleCount; i++) {
                (void)bringOut(&sFinale[i], ROW_X + ROW_STEP * (float)i, ROW_Z); /* (the finale's own steps) */
            }
        }
        for (i = 0; i < MAX_OUT && !finaleNow; i++) {
            if (sOut[i].act != NULL) {
                actorStep(&sOut[i]);
            }
        }
        break;
    }
    case SHOW_FINALE:
        for (i = 0; i < MAX_OUT; i++) {
            Actor* a = &sOut[i];
            if (a->act == NULL) {
                continue;
            }
            a->alpha = sShowT < 20 ? (float)sShowT / 20.0f : 1.0f;
            if (sShowT == T_FINALE_BOW) {
                setAnim(a, a->act->bow != NULL ? a->act->bow : a->act->idle);
            } else if (sShowT == T_FINALE_UP) {
                setAnim(a, a->act->idle);
            }
            a->tilt = sShowT >= T_FINALE_BOW && sShowT < T_FINALE_UP && a->act->bow == NULL
                          ? BOW_TILT * sinf(3.14159265f * (float)(sShowT - T_FINALE_BOW) / (T_FINALE_UP - T_FINALE_BOW))
                          : 0.0f;
        }
        if (sShowT == T_FINALE_BOW) {
            unitBow(mario, 1);
            unitBow(partner, 1);
            cheer(1);
            printf("[curtain] the finale: everyone bows\n");
            fflush(stdout);
        } else if (sShowT == T_FINALE_UP) {
            unitBow(mario, 0);
            unitBow(partner, 0);
        } else if (sShowT >= T_FINALE_END) {
            endBattle(wp);
            return;
        }
        break;
    default:
        return;
    }
    guestsShow(wp, sShow == SHOW_ACTS && sUnitT < 0 && anyOut() ? 0.0f : 1.0f);
    for (i = 0; i < MAX_OUT; i++) {
        Actor* a = &sOut[i];
        if (a->act != NULL && a->pose >= 0) {
            Vec at = {a->x, 0.0f, a->z};
            animPoseMain(a->pose);
            if (a->swarm > 0) {
                animPoseMain(a->swarm - 1);
            }
            dispEntry(CAMERA_3D, dispCalcZ(&at), 2, actorDisp, a);
        }
    }
    dispEntry(CAMERA_2D, 0.0f, 2, showDisp2D, NULL);
}

/* --- the hooks ------------------------------------------------------------------ */

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* BattleSequenceManager, before: our battle's turns never start; the show runs in their place */
static int seqManagerPre(void) {
    BattleWork* wp = _battleWorkPointer;
    if (sState != CC_BATTLE || wp == NULL || sShow == SHOW_OVER || BattleGetSeq(wp, SEQ_UNKNOWN) != 2) {
        return 0;
    }
    BattleStatusWindowSystemOff();
    BattleStatusWindowEventOff();
    showStep(wp);
    {
        float gx, gy;
        if (portMenuPoint(&gx, &gy) == 1) {
            /* the mouse and touch (v2): Skip's key skips the show, a click or tap anywhere else is Next */
            if (inBox(&sSkipBox, gx, gy)) {
                if (!sSkip) {
                    portUiSfx(PORT_UI_SFX_BACK);
                }
                sSkip = 1;
            } else if (!sSkip) {
                portUiSfx(PORT_UI_SFX_OK);
                sNext = 1;
            }
        }
    }
    return 1;
}

/* BattleCheckConcluded, before: no enemies isn't a win here */
static int concludedPre(BOOL* r, BattleWork** wp) {
    (void)wp;
    if (sState != CC_BATTLE || sShow == SHOW_OVER) {
        return 0;
    }
    *r = FALSE;
    return 1;
}

/* --- the map ------------------------------------------------------------------ */

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;

static int ccMap(void) {
    return gp != NULL && strcmp(gp->currentMapName, CC_MAP) == 0;
}

static void goBack(void) {
    /* back where it began (the map's own entry put Mario under gor_01's noose, the loop round his head: review's
       04_back/06_field); after the credits, the plaza's front, clear of the gallows (as the Glitz Pit career's) */
    if (sReturn[0] == '\0') {
        sReturnPos[0] = -170.0f;
        sReturnPos[1] = 0.0f;
        sReturnPos[2] = 160.0f;
    }
    sReturnPut = 1;
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturn[0] != '\0' ? sReturn : "gor_01", NULL);
}

/* the field again after goBack: Mario at the spot he left from */
static void returnToSpot(void) {
    const char* map = sReturn[0] != '\0' ? sReturn : "gor_01";
    if (!sReturnPut || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp == NULL || gp->inBattle || ccMap()) {
        return;
    }
    if (strcmp(gp->currentMapName, map) != 0) {
        sReturnPut = 0; /* (somewhere else) */
        return;
    }
    if (!marioChkCtrl()) {
        return;
    }
    sReturnPut = 0;
    portMapEditsPutMario(sReturnPos, 0.0f);
    printf("[curtain] back at %.0f %.0f %.0f in %s\n", sReturnPos[0], sReturnPos[1], sReturnPos[2], map);
    fflush(stdout);
}

USER_FUNC(evt_cc_fight);
USER_FUNC(evt_cc_after);

static EVT_BEGIN(cc_evt)
    WAIT_FRAMES(20)
    CALL(evt_npc_entry, STRING("cc_host"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("cc_host"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("cc_host"), 0, -1000, 0)
    CALL(evt_cc_fight, STRING("cc_host"), LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_npc_battle_start, STRING("cc_host"))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_cc_after, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_fade_set_mapchange_type, 1, FADE_OUT_WHITE, 2000, -1, -1)
        CALL(evt_seq_set_seq, SEQ_MAP_CHANGE, STRING("title"), 0)
    END_IF
    RETURN
EVT_END()

static EVT_BEGIN(cc_map_init)
    SPAWN_EVENT(cc_evt)
    RETURN
EVT_END()

/* in: the stand-in's name; out: 1 when the battle is set */
USER_FUNC(evt_cc_fight) {
    EvtWord* args = event->args;
    NpcEntry* npc = npcNameToPtr_NoAssert((const char*)evtGetValue(event, args[0]));
    AreaData* ad = areaDataPtr(CC_AREA);
    const NpcSetupBattleInfo* tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    (void)isFirstCall;
    evtSetValue(event, args[1], 0);
    if (sState != CC_GOING || npc == NULL || !ccMap()) {
        /* (here with no curtain call: a save or state from this room loaded. Back to the town) */
        printf("[curtain] in %s with no curtain call: back\n", gp != NULL ? gp->currentMapName : "?");
        fflush(stdout);
        sState = CC_OFF;
        sFromCredits = 0;
        goBack();
        return EVT_RETURN_DONE;
    }
    if (tbl == NULL || tbl[CC_SETUP].select == NULL) {
        printf("[curtain] no stage in %s's table\n", CC_AREA);
        fflush(stdout);
        sState = CC_OFF;
        if (sFromCredits) {
            sFromCredits = 0;
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, "title", NULL);
        } else {
            goBack();
        }
        return EVT_RETURN_DONE;
    }
    sInfo = tbl[CC_SETUP];
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.battleFlags = NPC_BATTLE_LOSS_OK | NPC_BATTLE_NO_COINS | NPC_BATTLE_NO_HEARTS | NPC_BATTLE_NO_FLOWERS |
                        NPC_BATTLE_NO_ITEM;
    sInfo.bgmName = CC_MUSIC;
    memset(&sGroup, 0, sizeof(sGroup));
    sGroup.numEnemies = 0;
    /* no enemies, but npcSetupBattleInfo still reads the first unit's kind for its coins (NULL crashed it): a
       unit never entered, as versus_aurora.c's */
    {
        static BattleUnitSetup sNoEnemy;
        memset(&sNoEnemy, 0, sizeof(sNoEnemy));
        sNoEnemy.unitKindParams = &unitdata_Mario;
        sGroup.enemyData = &sNoEnemy;
    }
    sGroup.noItemWeight = 1;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sGroup;
    sSelect[0].stageData = tbl[CC_SETUP].select[0].stageData;
    sInfo.select = sSelect;
    npcSetupBattleInfo(npc, &sInfo);
    sState = CC_BATTLE;
    sShow = SHOW_NONE;
    sSkip = 0;
    sNext = 0;
    sCardAct = NULL;
    sCardNo = 0;
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

/* --- the Wrapped card ------------------------------------------------------------- */

enum { CARD_OFF, CARD_FIELD, CARD_END };
static int sCard, sCardAge, sOwnLevel, sHide, sSaved;
static int sCardAsk; /* __atomic */

#define CARD_ROWS 8
typedef struct CardRow {
    const char* label; /* English: translated as drawn */
    char value[80];
    int icon; /* an item's icon beside the value, or -1 */
} CardRow;
static CardRow sRows[CARD_ROWS];
static char sCardName[24];

#define CARD_W 440.0f
/* (Large text and a phone's floor, port/include/port/text_scale.h: the card's letters, rows and height grow by CK, to
   a quarter: 425 of the screen's 480, still in its middle) */
#define CK portUiGameScaleK(0.62f, 0.775f)
#define CARD_H (340.0f * CK)
#define CARD_X (-CARD_W / 2.0f)
#define CARD_Y (2.0f + CARD_H / 2.0f)
/* the card's two keys' row: from x0 to x1 (the card's inner edges; on a phone, short of the touch controls at
   either end: J1 g1a lab_curtain_call_phone_land 05_wrapped_ui, C over Close), Save 200 and Close 170 as wide
   with the room between them, or both narrower by their shares when the row is short */
static void keyRow(Box* save, Box* close) {
    const float y = CARD_Y - CARD_H + 44.0f * CK, h = 30.0f, gap = 18.0f;
    const float x0 = portUiTouchLeft(CARD_X + 26.0f, y, CARD_W - 52.0f, h);
    const float x1 = portUiTouchRight(CARD_X + 26.0f, y, CARD_W - 52.0f, h);
    const float room = x1 - x0, want = 200.0f + 170.0f + gap;
    const float k = room < want ? (room - gap) / (want - gap) : 1.0f;
    *save = (Box){x0, y, 200.0f * k, h};
    *close = (Box){x1 - 170.0f * k, y, 170.0f * k, h};
}
static const Box* saveBox(void) {
    static Box b;
    Box c;
    keyRow(&b, &c);
    return &b;
}
static const Box* closeBox(void) {
    static Box b;
    Box s;
    keyRow(&s, &b);
    return &b;
}

/* tests (flows' "wrapped:Close" / "wrapped:Save"): the card's key's middle, where a click takes it (the same
   boxes as the pointer's test below); 0 while no card is up */
int portWrappedKeyAt(const char* name, float* gx, float* gy) {
    const Box* b = NULL;
    if (sCard == CARD_OFF || sHide != 0 || name == NULL) {
        return 0;
    }
    b = strcmp(name, "Close") == 0 ? closeBox() : strcmp(name, "Save") == 0 ? saveBox() : NULL;
    if (b == NULL) {
        return 0;
    }
    *gx = b->x + b->w * 0.5f;
    *gy = b->y - b->h * 0.5f;
    return 1;
}

static int sCardLang = -1; /* the menu language its rows were made in */

static void cardBuild(void) {
    const PortStats* s = portStatsFile();
    char buf[80];
    int n, who, i;
    long long minutes;
    memset(sRows, 0, sizeof(sRows));
    for (i = 0; i < CARD_ROWS; i++) {
        sRows[i].icon = -1;
    }
    plainText(gp != NULL ? (const char*)gp->playerName : "", sCardName, sizeof(sCardName));
    minutes = s != NULL ? s->v[PORT_STAT_PLAY_FRAMES] / (60 * 60) : 0;
    sRows[0].label = "Time played";
    snprintf(sRows[0].value, sizeof(sRows[0].value), "%lld:%02lld", minutes / 60, minutes % 60);
    sRows[1].label = "Battles won";
    snprintf(sRows[1].value, sizeof(sRows[1].value), "%lld", s != NULL ? s->v[PORT_STAT_BATTLES_WON] : 0LL);
    sRows[2].label = "Superguards";
    snprintf(sRows[2].value, sizeof(sRows[2].value), "%lld", s != NULL ? s->v[PORT_STAT_SUPERGUARDS] : 0LL);
    sRows[3].label = "Coins gained";
    snprintf(sRows[3].value, sizeof(sRows[3].value), "%lld", s != NULL ? s->v[PORT_STAT_COINS] : 0LL);
    sRows[4].label = "Game Overs";
    snprintf(sRows[4].value, sizeof(sRows[4].value), "%d", portWrappedGameOvers());
    sRows[5].label = "Favorite partner";
    who = portWrappedFavouritePartner(&n);
    if (who > 0) {
        partnerName(who, sRows[5].value, sizeof(sRows[5].value));
    } else {
        snprintf(sRows[5].value, sizeof(sRows[5].value), "%s", portTrGame("None yet"));
    }
    sRows[6].label = "Most-used badge";
    who = portWrappedTopBadge(&n);
    if (who > 0) {
        plainText(msgSearch(itemDataTable[who].name), sRows[6].value, sizeof(sRows[6].value));
        sRows[6].icon = itemDataTable[who].icon_id;
    } else {
        snprintf(sRows[6].value, sizeof(sRows[6].value), "%s", portTrGame("None yet"));
    }
    sRows[7].label = "Toughest boss";
    who = portWrappedTopBoss(&n);
    if (who < 0) {
        snprintf(sRows[7].value, sizeof(sRows[7].value), "%s", portTrGame("None yet"));
    } else if (n <= 1) {
        snprintf(sRows[7].value, sizeof(sRows[7].value), "%s", portTrGame("First try, every time!"));
    } else {
        unitName(portWrappedBossKind(who), buf, sizeof(buf));
        snprintf(sRows[7].value, sizeof(sRows[7].value), portTrGame("%s (%d tries)"), buf, n);
    }
    printf("[wrapped] card: time %s, battles won %s, superguards %s, coins %s, game overs %s, partner %d, "
           "badge %d, boss %d\n",
           sRows[0].value, sRows[1].value, sRows[2].value, sRows[3].value, sRows[4].value,
           portWrappedFavouritePartner(NULL), portWrappedTopBadge(NULL), portWrappedTopBoss(NULL));
    fflush(stdout);
}

static PortUiOpen sCardUi; /* the window opening and closing as the game's, its contents with it (port/ui_kit.h) */

static void cardDisp(CameraId cam, void* param) {
    const u32 seed = portRandState();
    const char* title = portTrGame("Your TTYD Wrapped");
    float fade;
    u8 a;
    GXColor gold;
    float lk;
    int i;
    (void)cam;
    (void)param;
    sCardUi.sound = 1;
    if (sCard != CARD_OFF && sCardLang != portTrLanguage()) {
        /* (its values are words too: made again in the menu language just set, r60's es card read "Noch keine") */
        sCardLang = portTrLanguage();
        cardBuild();
    }
    /* (closed: the card fades out where it stood with its rows on it, kept from its last open) */
    fade = portUiDialogFade(&sCardUi, sCard != CARD_OFF, CARD_X, CARD_Y, CARD_W, CARD_H, 0);
    a = (u8)(255.0f * fade);
    if (a == 0) {
        portRandSetState(seed);
        return;
    }
    gold = (GXColor){0xC8, 0x8A, 0x10, a};
    textIn(-textWidth(title, 0.95f * CK) / 2.0f, CARD_Y - 14.0f * CK, 0.95f * CK, CARD_W - 40.0f, gold, title);
    if (sCardName[0] != '\0') {
        text(-textWidth(sCardName, 0.65f * CK) / 2.0f, CARD_Y - 48.0f * CK, 0.65f * CK, (GXColor){kSoft.r, kSoft.g, kSoft.b, a},
             sCardName);
    }
    /* the labels' column narrowed by one factor, the widest label's (one row squeezed alone read as a smaller font,
       the scrapbook's card the same) */
    lk = 1.0f;
    for (i = 0; i < CARD_ROWS; i++) {
        const float lw = sRows[i].label != NULL ? textWidth(portTrGame(sRows[i].label), 0.62f * CK) : 0.0f;
        if (lw > CARD_W * 0.4f && CARD_W * 0.4f / lw < lk) {
            lk = CARD_W * 0.4f / lw;
        }
    }
    for (i = 0; i < CARD_ROWS; i++) {
        const CardRow* r = &sRows[i];
        const float y = CARD_Y - (80.0f + 26.0f * (float)i) * CK;
        float vw = textWidth(r->value, 0.68f * CK);
        const float room = CARD_W * 0.55f;
        if (r->label == NULL) {
            continue;
        }
        textIn(CARD_X + 26.0f, y, 0.62f * CK, textWidth(portTrGame(r->label), 0.62f * CK) * lk,
               (GXColor){kSoft.r, kSoft.g, kSoft.b, a}, portTrGame(r->label));
        vw = vw > room ? room : vw;
        textIn(CARD_X + CARD_W - 26.0f - vw, y, 0.68f * CK, room, (GXColor){kInk.r, kInk.g, kInk.b, a}, r->value);
        if (r->icon >= 0) {
            Vec at = {CARD_X + CARD_W - 26.0f - vw - 16.0f, y - 10.0f, 0.0f};
            iconDispGxAlpha(&at, ICON_DISP_2D, (u16)r->icon, a, 0.5f);
        }
    }
    if (sHide == 0) {
        button(saveBox(), portTrGame("{X} Save a picture"), 0, a);
        button(closeBox(), portTrGame("{A} Close"), 0, a);
        if (sSaved > 0) {
            const char* saved = portTrGame("Picture saved");
            text(-textWidth(saved, 0.55f) / 2.0f, CARD_Y - CARD_H + 8.0f, 0.55f, gold, saved);
        }
    }
    portRandSetState(seed);
}

static void cardOpen(int kind) {
    sCard = kind;
    sCardAge = 0;
    sHide = 0;
    sSaved = 0;
    sCardLang = portTrLanguage();
    cardBuild();
    if (kind == CARD_FIELD && marioStGetSystemLevel() == 0) {
        marioStSystemLevel(1); /* (the field waits under it) */
        sOwnLevel = 1;
    }
    statusWinForceClose();
}

static void cardClose(void) {
    if (sOwnLevel) {
        marioStSystemLevel(0);
        sOwnLevel = 0;
    }
    statusWinForceCloseClear();
    sCard = CARD_OFF;
    printf("[wrapped] closed\n");
    fflush(stdout);
}

static void cardSave(void) {
    if (sHide > 0) {
        return;
    }
    sHide = 12; /* (the buttons out of the picture: asked for once they're gone) */
    printf("[wrapped] picture asked for\n");
    fflush(stdout);
}

static void cardFrame(void) {
    if (sCard == CARD_OFF) {
        if (sCardUi.live || sCardUi.closing) {
            dispEntry(CAMERA_2D, 0.0f, 2, cardDisp, NULL); /* (closing: its rows fade out with it) */
        }
        return;
    }
    sCardAge++;
    if (sHide > 0) {
        if (--sHide == 9) {
            portShotRequestUser();
        } else if (sHide == 0) {
            sSaved = 150;
        }
    } else if (sSaved > 0) {
        sSaved--;
    }
    {
        float gx, gy;
        const Box* keys[2] = {saveBox(), closeBox()};
        int k;
        for (k = 0; k < 2 && sHide == 0; k++) {
            /* (a finger on the touch C-stick over a key is the key's: C is nothing here; on a phone held sideways
               C sat on Close) */
            portMenuKeyZone(keys[k]->x, keys[k]->y - keys[k]->h, keys[k]->x + keys[k]->w, keys[k]->y);
        }
        if (sHide == 0 && portMenuPoint(&gx, &gy) == 1) {
            if (inBox(saveBox(), gx, gy)) {
                portUiSfx(PORT_UI_SFX_OK);
                cardSave();
            } else if (inBox(closeBox(), gx, gy)) {
                portUiSfx(PORT_UI_SFX_OK);
                cardClose(); /* (drawn on below this frame: its close starts with no gap for the kit) */
            }
        }
    }
    dispEntry(CAMERA_2D, 0.0f, 2, cardDisp, NULL);
}

/* after the battle: the card and the title after the credits, else back to the room */
USER_FUNC(evt_cc_after) {
    (void)isFirstCall;
    if (isFirstCall) {
        sState = CC_OFF;
        if (!sFromCredits) {
            evtSetValue(event, event->args[0], 0);
            goBack();
            return EVT_RETURN_DONE;
        }
        cardOpen(CARD_END);
    }
    if (sCard != CARD_OFF) {
        return EVT_RETURN_BLOCK;
    }
    sFromCredits = 0;
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* --- the controllers ---------------------------------------------------------------- */

void portCurtainPad(PADStatus* pads) {
    static u16 sHeld, sSwallow;
    u16 now = 0, pressed;
    int i;
    const int ours = sCard != CARD_OFF || sState == CC_BATTLE || (sState == CC_GOING && ccMap());
    if (!ours) {
        if (sSwallow != 0) {
            u16 still = 0;
            for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
                if (pads[i].err == PAD_ERR_NONE) {
                    still |= pads[i].button & sSwallow;
                    pads[i].button &= (u16)~sSwallow;
                }
            }
            sSwallow = still; /* (the A that closed it isn't the field's too) */
        }
        sHeld = 0xFFFF;
        return;
    }
    portMenuMark(0xF); /* (anyone's, every controller's confirm and back: port/include/port/menu_buttons.h) */
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (pads[i].err == PAD_ERR_NONE) {
            now |= pads[i].button;
        }
    }
    pressed = now & (u16)~sHeld;
    sHeld = now;
    if (sCard != CARD_OFF) {
        if (sHide == 0 && (pressed & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START))) {
            sSwallow = now & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START);
            portUiSfx((pressed & PAD_BUTTON_A) ? PORT_UI_SFX_OK : PORT_UI_SFX_BACK);
            cardClose();
        } else if (pressed & PAD_BUTTON_X) {
            portUiSfx(sHide > 0 ? PORT_UI_SFX_CANT : PORT_UI_SFX_OK);
            cardSave();
        }
    } else if (sState == CC_BATTLE && (pressed & (PAD_BUTTON_B | PAD_BUTTON_START))) {
        /* (v2) B or Start: the show skipped to its end */
        if (!sSkip) {
            portUiSfx(PORT_UI_SFX_BACK);
        }
        sSkip = 1;
        sSwallow = now & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START);
    } else if (sState == CC_BATTLE && (pressed & PAD_BUTTON_A)) {
        /* (v2) A: the next performer */
        if (!sSkip) {
            portUiSfx(PORT_UI_SFX_OK);
            sNext = 1;
        }
        sSwallow = now & PAD_BUTTON_A;
    }
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        pads[i].button = 0;
        pads[i].stickX = pads[i].stickY = 0;
        pads[i].substickX = pads[i].substickY = 0;
        pads[i].triggerLeft = pads[i].triggerRight = 0;
        pads[i].analogA = pads[i].analogB = 0;
        pads[i].extButton = 0;
    }
}

/* --- asking for them ------------------------------------------------------------------ */

int portCurtainOpen(void) {
    return gp != NULL && pouchGetPtr() != NULL && swStoryPeek() >= STORY_STG9_01_END_CREDITS;
}

static int fieldAllowed(const char** why) {
    if (gp == NULL || pouchGetPtr() == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (portStateSyncOn() || portReplayActive()) {
        *why = "Not online or in a replay.";
        return 0;
    }
    if (portModeLending() != 0 || sState != CC_OFF) {
        *why = "Not while another mode runs.";
        return 0;
    }
    return 1;
}

int portCurtainReplay(const char** why) {
    if (!fieldAllowed(why)) {
        return 0;
    }
    if (!portCurtainOpen()) {
        *why = "Once the file has seen the credits.";
        return 0;
    }
    __atomic_store_n(&sAsk, 1, __ATOMIC_SEQ_CST);
    return 1;
}

int portWrappedShow(const char** why) {
    if (gp == NULL || pouchGetPtr() == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (portReplayActive()) {
        *why = "Not online or in a replay.";
        return 0;
    }
    __atomic_store_n(&sCardAsk, 1, __ATOMIC_SEQ_CST);
    return 1;
}

/* the end script's: after the credits, the curtain call (1: it took over; 0: the title as the game has it) */
USER_FUNC(evt_curtain_after_credits);
USER_FUNC(evt_curtain_after_credits) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (gp == NULL || pouchGetPtr() == NULL || portReplayActive() || portStateSyncOn() || sState != CC_OFF ||
        !portLabOn("curtain_call")) {
        return EVT_RETURN_DONE;
    }
    sFromCredits = 1;
    sState = CC_GOING;
    sReturn[0] = '\0';
    printf("[curtain] start (after the credits)\n");
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, CC_MAP, NULL);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* the field can take it: no scene, menu or window, Mario's controls his */
static int fieldIdle(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() &&
           marioStGetSystemLevel() == 0 && !winCheck() && marioChkKey() && marioChkCtrl();
}

static void testAsks(void) {
    static int sDone;
    const char* test = getenv("TTYD_CURTAIN_TEST");
    const char* why = "";
    if (sDone || test == NULL || !fieldIdle()) {
        return;
    }
    sDone = 1;
    if (strcmp(test, "credits") == 0) {
        /* as the end script's call does, from here */
        sFromCredits = 1;
        sState = CC_GOING;
        sReturn[0] = '\0';
        printf("[curtain] start (after the credits, a test)\n");
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, CC_MAP, NULL);
    } else if (strcmp(test, "wrapped") == 0) {
        if (!portWrappedShow(&why)) {
            printf("[wrapped] test refused: %s\n", why);
        }
    } else if (!portCurtainReplay(&why)) {
        printf("[curtain] test refused: %s\n", why);
    }
    fflush(stdout);
}

/* the stage's own room in black: gor_cc is the harbour's files, and its field showed for the frames between the
   map's fade-in and the battle's start, and again between the battle's end and the way back (the theatre front's
   flash, r62). Under the 2D windows (the Wrapped card after the credits) and under the fades */
static void coverDisp(CameraId cam, void* param) {
    (void)cam;
    (void)param;
    portUiFlat(-2000.0f, 1000.0f, 4000.0f, 2000.0f, 0x000000FFu, 0.0f);
}

static void frameHook(void) {
    const SequenceType seq = seqGetSeq();
    if (seq == SEQ_GAME && gp != NULL && !gp->inBattle && ccMap()) {
        dispEntry(CAMERA_2D, -1000.0f, 2, coverDisp, NULL);
    }
    if (seq == SEQ_TITLE || seq == SEQ_GAME_OVER || gp == NULL) {
        if (sState != CC_OFF || sCard != CARD_OFF) {
            forgetAll();
            sState = CC_OFF;
            sFromCredits = 0;
            sCard = CARD_OFF;
            sOwnLevel = 0;
        }
        sReturnPut = 0;
        return;
    }
    if (sState == CC_BATTLE && seq == SEQ_GAME && !gp->inBattle && !ccMap()) {
        sState = CC_OFF; /* (left some other way) */
    }
    returnToSpot();
    testAsks();
    if (sCard == CARD_OFF && __atomic_load_n(&sCardAsk, __ATOMIC_SEQ_CST) && fieldIdle()) {
        __atomic_store_n(&sCardAsk, 0, __ATOMIC_SEQ_CST);
        cardOpen(CARD_FIELD);
    }
    if (sState == CC_OFF && __atomic_load_n(&sAsk, __ATOMIC_SEQ_CST) && fieldIdle()) {
        __atomic_store_n(&sAsk, 0, __ATOMIC_SEQ_CST);
        sFromCredits = 0;
        sState = CC_GOING;
        snprintf(sReturn, sizeof(sReturn), "%s", gp->currentMapName);
        sReturnPos[0] = marioGetPtr()->position.x;
        sReturnPos[1] = marioGetPtr()->position.y;
        sReturnPos[2] = marioGetPtr()->position.z;
        printf("[curtain] start (again) from %s\n", gp->currentMapName);
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, CC_MAP, NULL);
        return;
    }
    cardFrame();
}

void portCurtainInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModsAddHostMap(CC_MAP, cc_map_init, CC_FILES);
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_BattleSequenceManager, (void*)seqManagerPre);
    portModHostAddHook(0, kSlot_BattleCheckConcluded, (void*)concludedPre);
}
