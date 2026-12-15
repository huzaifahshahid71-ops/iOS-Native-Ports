/* The trophy room (port/include/port/postgame.h): a room under Rogueport
 * that fills as the file plays. The Crystal Stars the file has stand on the
 * pedestals they stood on when the Thousand-Year Door opened, the bosses it
 * has beaten stand round them as paper cut-outs (their own models, small),
 * and the achievements' plaques show while Mario stands on the pedestal.
 *
 * How the room is added (the safest way): a map of the host's own,
 * "tik_t0", reading the Thousand-Year Door room's files (tik_05: its
 * geometry, the pedestal and the seven sockets) with a script of its own
 * (portModsAddHostMap, as the modes' maps do), so nothing of the game's
 * tik_05 runs: no story scenes, no door, no save block. The Door itself
 * stays shut. Entered from the Modes tab or the Start menu's form
 * (portTrophyRoomVisit), from any field room; either side way leads back to
 * that room, Mario where he stood (a visit is a trip from wherever he was:
 * r40 left him in the sewers' tik_04 after a visit from Rogueport's plaza).
 * With no room to go back to, the ways go where tik_05's do (tik_06, tik_04).
 *
 * Draw-only: the room changes no flags, items or stats, but visiting moves
 * Mario, so it's off in replays, and online it goes from the Start menu's
 * form (lockstep: every game of a session in the same frame), never from the
 * settings page (one game's alone). The room is the file's (its stars, its
 * story): the same in every game; the plaques are each player's own
 * achievements, drawn over the picture. */
#include "port/tr.h"
#include "port/postgame.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/playmodes.h"
#include "port/replay.h"
#include "port/widescreen.h"
#include "port/labs.h"
#include "port/practice.h"
#include "port/art_gallery.h"
#include "port/platform.h"
#include "port/menu_tap.h"
#include "port/button_markup.h"
#include "port/ui_kit.h"
#include "port/playbill.h"
#include "port/screening.h"
#include "port/tr.h"
#include "driver/camdrv.h"
#include "driver/casedrv.h"
#include "driver/effdrv.h"
#include "driver/hitdrv.h"
#include "driver/mapdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/animdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "eff/eff_starstone.h"
#include "evt/evt_bero.h"
#include "evt/evt_case.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_map.h"
#include "evt/evt_mario.h"
#include "evt/evt_npc.h"
#include "evt/evt_snd.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include <dolphin/pad.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TROPHY_MAP "tik_t0"

static int sVisitAsked;  /* __atomic */
static int sOnPedestal;  /* Mario stands on the pedestal (a_dai) */
static int sStars;       /* the Crystal Stars set out this visit (bits) */

/* --- the cut-outs ------------------------------------------------------------ */

/* The bosses, each with its battle model's idle pose (the units' pose
 * tables, rels/<area>/src/unit/unit_boss_*.c), small, the boss refights'
 * index (modes_aurora.c kBosses) that says it's beaten (-1: below), and its
 * own place in the room.
 *
 * The places: a horseshoe of two rings round the pedestal, in story order
 * (the long ones, the dragons and Blooper, a step aside so they don't hide
 * the others), open to the camera so nothing stands between it and the
 * pedestal: up the room's left side (the ground floor, beside the pedestal),
 * along the raised floor before the Door (the Door's middle left clear), and
 * down the right side. Each place is clear of its neighbours as the camera
 * sees them from the front of the room (checked from TTYD_TROPHY_TEST's
 * screenshots). Each boss has its own place, so a file that hasn't beaten
 * them all has gaps, not a crowd. Their height is the floor's under them
 * (hitCheckFilter).
 *
 * They are solid, as the game's own townsfolk are (npcCheckHitMarioSide: Mario is pushed round one, never
 * through it; he walked through Hooktail on his way in), each as wide as it stands (the model's own size is the
 * battle's, many times this), and nothing more: no hammer, no breath, no first strike. */
#define CUT_WIDE(scale) ((scale) <= 0.2f ? 52.0f : 32.0f) /* the long ones (the dragons, Blooper, Smorg) */
#define CUT_TALL 44.0f
typedef struct CutOut {
    const char* model;
    const char* pose;
    float scale;
    int refight; /* portModeBossBeaten's boss, or -1 */
    int flag;    /* for refight -1: a GSWF that says so, or a story value (flag < 0: -story) */
    float x, z;  /* its place */
} CutOut;

static const CutOut kCutOuts[] = {
    {"c_gesso", "GSO_N2_1", 0.16f, 1, 0, -205, -110}, /* Blooper */
    {"c_chorobon_k", "CBN_N_1", 1.0f, 2, 0, -330, -150}, /* Gold Fuzzy */
    {"c_gonbaba", "GNB_N_1", 0.16f, 3, 0, -360, -300}, /* Hooktail */
    {"c_majyorin", "MJR_N_1", 0.55f, 4, 0, -290, -235}, /* Beldam (the Shadow Sirens) */
    {"c_maririn", "MRR_N_1", 0.5f, 4, 0, -215, -345}, /* Marilyn */
    {"c_mb_robo_1b", "MGN_S_1", 0.3f, 5, 0, -320, -440}, /* Magnus von Grapple */
    {"c_m_gansu", "N_1", 0.45f, 6, 0, -150, -450}, /* Macho Grubba */
    {"c_ranpel", "N_1", 0.6f, 7, 0, -240, -540}, /* Doopliss */
    {"c_korutesu1", "KRT_S_1", 0.3f, 8, 0, -70, -520}, /* Cortez (his battle stand: KRT_N_1 is the heap of bones) */
    {"c_kanbu", "N_1", 0.55f, 9, 0, 70, -520}, /* Lord Crump */
    {"c_g_moamoa_b", "S_1_1", 0.2f, 10, 0, 240, -540}, /* Smorg (his battle stand: S_1_3 is his weak pose) */
    {"c_mb_robo_2b", "MGN_S_1", 0.3f, 11, 0, 150, -450}, /* Magnus von Grapple 2.0 */
    /* (Gloomtail is c_gonbaba_b, standing as in battle, las's unit_boss_bunbaba; c_gonbaba_z is the
     * Pit's Bonetail, whose GNB_N_1 lay flat on its side) */
    {"c_gonbaba_b", "GNB_S_3", 0.16f, 12, 0, 320, -440}, /* Gloomtail */
    {"c_shuryo", "N_1", 0.55f, 13, 0, 215, -345}, /* Sir Grodus */
    {"c_koopa", "KPA_N_3", 0.45f, 14, 0, 360, -300}, /* Bowser */
    {"c_kamek_bb", "N_1", 0.65f, 14, 0, 290, -235}, /* Kammy Koopa */
    {"c_b_peach_b", "KRT_S_1", 0.5f, 15, 0, 195, -95}, /* the Shadow Queen */
    {"c_honezuka", "KRT_Z_1", 0.16f, -1, GSWF_JON_BONETAIL_DEFEATED, 330, -150}, /* Bonetail */
};
#define CUTOUTS ((int)(sizeof(kCutOuts) / sizeof(kCutOuts[0])))

static int cutOutEarned(const CutOut* c) {
    if (c->refight >= 0) {
        return portModeBossBeaten(c->refight);
    }
    return c->flag > 0 ? swGet(c->flag) != 0 : swStoryPeek() >= -c->flag;
}

/* The Crystal Stars' pedestals (tik_05's own places for them, round the
 * pedestal at (0, -250)) */
static const float kStarAt[7][3] = {
    {0, 50, -390}, {112, 50, -340}, {140, 50, -220}, {62, 50, -120},
    {-62, 50, -120}, {-140, 50, -220}, {-112, 50, -340},
};

/* the floor's height under a place (the room's ground, or the raised floor
 * before the Door) */
static float floorAt(float x, float z) {
    f32 hx, hy, hz, d = 1000.0f, nx, ny, nz;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &d, &nx, &ny, &nz, x, 400.0f, z, 0.0f, -1.0f, 0.0f) != NULL) {
        return hy;
    }
    return 0.0f;
}

/* --- the room's script ------------------------------------------------------ */

USER_FUNC(evt_trophy_setup);
USER_FUNC(evt_trophy_next);
USER_FUNC(evt_trophy_pedestal);
USER_FUNC(evt_trophy_gallery_setup); /* (the gallery's, below) */

static int sCutList[CUTOUTS]; /* the earned cut-outs, kCutOuts indices */
static int sCutCount, sCutNext;
static char sCutName[16];

static BeroEntry sBeros[] = {
    {"w_bero", 0, 0, BERO_DIR_AUTO, BERO_POS_AUTO, 0, 0, -1, NULL, -1, NULL, "tik_06", "e_bero", 1, 1, 0, 0},
    {"e_bero", 0, 0, BERO_DIR_AUTO, BERO_POS_AUTO, 0, 0, -1, NULL, -1, NULL, "tik_04", "w_bero", 1, 1, 0, 0},
    {0},
};

/* where the visit began: both ways lead back there (no entrance: the room's own start, then Mario put back) */
static char sFromMap[16];
static Vec sFromPos;
static int sFromAsked; /* 1: on the way back to sFromMap */

static void waysBack(void) {
    int i;
    for (i = 0; i < 2; i++) {
        sBeros[i].nextMapName = sFromMap[0] != '\0' ? sFromMap : (i == 0 ? "tik_06" : "tik_04");
        sBeros[i].nextBeroName = sFromMap[0] != '\0' ? NULL : (i == 0 ? "e_bero" : "w_bero");
    }
}

/* back in the room the visit began in: Mario and his partner where he stood, as the room comes up */
static void backToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sFromAsked || gp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle ||
        strcmp(gp->currentMapName, TROPHY_MAP) == 0 || portScreeningRoomHere() || portScreeningActive() >= 0) {
        return; /* (the screening room, off this one, and a screening's trip: not the way back yet) */
    }
    sFromAsked = 0;
    if (strcmp(gp->currentMapName, sFromMap) != 0) {
        return; /* (somewhere else: a file loaded, a warp) */
    }
    marioGetPtr()->position = sFromPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? partyCtrlNo : 1)) != NULL) {
            party->position = sFromPos;
        }
    }
    printf("[trophy] back at %.0f %.0f %.0f in %s\n", sFromPos.x, sFromPos.y, sFromPos.z, sFromMap);
    fflush(stdout);
}

static EVT_BEGIN(trophy_on_pedestal)
    CALL(evt_trophy_pedestal, 1)
    RETURN
EVT_END()

static EVT_BEGIN(trophy_off_pedestal)
    CALL(evt_trophy_pedestal, 0)
    RETURN
EVT_END()

static EVT_BEGIN(trophy_map_init)
    SET_VALUE(LW(0), PTR(sBeros))
    CALL(evt_bero_get_info)
    CALL_CHILD(evt_bero_info_run)
    CALL(evt_snd_bgmon_f, PSND_FADE_IN | PSND_FADE_OUT, STRING("BGM_STG0_TIK2"), 3000)
    CALL(evt_snd_envon, PSND_FADE_RESTART | PSND_FADE_IN, STRING("ENV_STG0_TIK1"))
    CALL(evt_snd_set_rev_mode, 2)
    CALL(evt_mapobj_trans, 1, STRING("hosi_1"), 0, -5, 0)
    /* as tik_05's own script: the left way's surround and the columns always drawn (culled by their boxes, the
       void showed as a black wedge at the picture's left edge on the way in) */
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("S_doa_l"), MAPOBJ_FLAG_BBOX_CULL)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("hasira"), MAPOBJ_FLAG_BBOX_CULL)
    CALL(evt_run_case_evt, CASE_COND_STAND_ON, 1, STRING("a_dai"), 0, PTR(trophy_on_pedestal), 0)
    CALL(evt_run_case_evt, CASE_COND_NOT_STAND_ON, 1, STRING("a_dai"), 0, PTR(trophy_off_pedestal), 0)
    CALL(evt_trophy_setup)
    /* each earned cut-out: the game's own NPC, its model and idle pose, small, standing still */
    LOOP(0)
        CALL(evt_trophy_next, LW(0), LW(1), LW(2), LW(3), LW(4), LW(5), LW(6), LW(7))
        IF_INT_EQUAL(LW(0), 0)
            BREAK_LOOP
        END_IF
        CALL(evt_npc_entry, LW(0), LW(1))
        CALL(evt_npc_flag_onoff, 1, LW(0), NPC_FLAG_NO_FIELD_ATTACK)
        CALL(evt_npc_set_width, LW(0), LW(7))
        CALL(evt_npc_set_height, LW(0), FLOAT(CUT_TALL))
        CALL(evt_npc_set_anim, LW(0), LW(2))
        CALL(evt_npc_set_position, LW(0), LW(3), LW(4), LW(5))
        CALL(evt_npc_set_scale, LW(0), LW(6), LW(6), LW(6))
    END_LOOP
    CALL(evt_trophy_gallery_setup) /* (the Lab trophy_gallery: the cut-outs and the pedestal looked at) */
    CALL_CHILD(portScreeningTrophyUsher) /* (the screening room's usher, while it is on: port/screening.h) */
    RETURN
EVT_END()

/* The stars and the cut-outs, as the file has earned them (the map is in). */
USER_FUNC(evt_trophy_setup) {
    PouchData* p = pouchGetPtr();
    int i, n = 0;
    (void)event;
    (void)isFirstCall;
    sStars = p != NULL ? (p->starPowersObtained >> 1) & 0x7F : 0;
    for (i = 0; i < 7; i++) {
        char name[16];
        EffectEntry* e;
        if (!(sStars & (1 << i))) {
            continue;
        }
        e = effStarStoneEntry(i, kStarAt[i][0], kStarAt[i][1], kStarAt[i][2], 1.0f);
        if (e != NULL) {
            snprintf(name, sizeof(name), "pc_trophy%d", i);
            effSetName(e, name);
            ((EffStarStoneWork*)e->userdata)->flags &= (u16)~STARSTONE_FLAG_SHINE_SFX; /* silent, as tik_05's */
        }
    }
    sCutCount = sCutNext = 0;
    for (i = 0; i < CUTOUTS; i++) {
        if (cutOutEarned(&kCutOuts[i])) {
            sCutList[sCutCount++] = i;
        }
    }
    n = sCutCount;
    printf("[trophy] stars %02x, %d cut-outs\n", sStars, n);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* out: the next cut-out's NPC name (0 when none is left), model, pose, x, y, z, scale, width */
USER_FUNC(evt_trophy_next) {
    EvtWord* args = event->args;
    (void)isFirstCall;
    if (sCutNext >= sCutCount) {
        evtSetValue(event, args[0], 0);
        return EVT_RETURN_DONE;
    }
    {
        const int k = sCutNext++;
        const CutOut* c = &kCutOuts[sCutList[k]];
        snprintf(sCutName, sizeof(sCutName), "pc_cut%02d", k);
        evtSetValue(event, args[0], (EvtWord)sCutName); /* evt_npc_entry copies the name */
        evtSetValue(event, args[1], (EvtWord)c->model);
        evtSetValue(event, args[2], (EvtWord)c->pose);
        evtSetFloat(event, args[3], c->x);
        evtSetFloat(event, args[4], floorAt(c->x, c->z));
        evtSetFloat(event, args[5], c->z);
        evtSetFloat(event, args[6], c->scale);
        evtSetFloat(event, args[7], CUT_WIDE(c->scale));
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_trophy_pedestal) {
    (void)isFirstCall;
    const int on = evtGetValue(event, event->args[0]) != 0;
    /* (the stand-on cases run every frame: said only as it changes; r24's log had 6000 lines of it) */
    if (on != sOnPedestal) {
        printf("[trophy] %s the pedestal\n", on ? "on" : "off");
        fflush(stdout);
    }
    sOnPedestal = on;
    return EVT_RETURN_DONE;
}

/* --- the gallery (Lab "trophy_gallery") ----------------------------------
 *
 * Looking at what the room holds. Each cut-out is talked to as the game's townsfolk are (its "!", A, the talk):
 * the EXHIBIT view opens on it: the room's camera glides in until its model fills about half the picture, and a
 * card of the game's (the list window with its blue title tab: the chapter) gives its name, its place and
 * Goombella's Tattle Log words, paged. X plays the next of the model's own animations ("Pose 3 of 17"), Left/Right
 * (L/R) tour to the one before or after in story order (the Crystal Stars among them: their names and words), B
 * goes back. The pedestal (its front, "!" and A; or the Start menu's form) opens the PLAQUE WALL: every plaque,
 * a page at a time, the chosen one's words, its date or its progress; Y turns it to the EXHIBITS list, every
 * exhibit (the missing ones "?"), A on one opens its view. The card's keys take a click or a tap; the wheel and a
 * right click are the stick and B (the menu layer).
 *
 * Read-only: nothing is written; the views hold this game's Mario (a talk or the pedestal's case) and close on a
 * map change, a battle or a scene. Each player's own, online too. Tests: $TTYD_TROPHY_GALLERY_TEST=wall|exhibit[:N]
 * (opens one once the room is in). Logs "[trophy-gallery] ...". */

#define GV_TAN_HALF 0.2217f /* tan(12.5 degrees): the field camera's fovY 25 */

/* the chapter of each cut-out (kCutOuts' order): 0 the prologue, -1 the Pit */
static const signed char kCutChapter[CUTOUTS] = {0, 1, 1, 2, 2, 2, 3, 4, 5, 5, 6, 7, 8, 8, 8, 8, 8, -1};
/* its unit kind, for the Tattle Log's name, place and words */
static const int kCutKind[CUTOUTS] = {
    UNIT_BLOOPER,         UNIT_GOLD_FUZZY,     UNIT_HOOKTAIL,     UNIT_BELDAM_CHAPTER2,          UNIT_MARILYN_CHAPTER2,
    UNIT_MAGNUS,          UNIT_MACHO_GRUBBA,   UNIT_DOOPLISS_CHAPTER4_FIGHT1, UNIT_CORTEZ, UNIT_LORD_CRUMP_CHAPTER5,
    UNIT_SMORG,           UNIT_MAGNUS2_0,      UNIT_GLOOMTAIL,    UNIT_GRODUS,                   UNIT_BOWSER_CHAPTER8,
    UNIT_KAMMY_KOOPA,     UNIT_SHADOW_QUEEN_PEACH, UNIT_BONETAIL,
};

enum { EX_STAR, EX_BOSS };
typedef struct Exhibit {
    int type;
    int index;   /* EX_STAR: the star (0-6); EX_BOSS: kCutOuts' */
    int chapter;
    int earned;  /* set out in the room (a missing one is a "?" in the list) */
    char npc[16]; /* EX_BOSS: its cut-out's NPC */
} Exhibit;

#define EXHIBITS (7 + CUTOUTS)
static Exhibit sEx[EXHIBITS];
static int sExCount, sExEarned;

static int sLabGallery; /* the Lab, as the room came up */

static int exOrder(int chapter) {
    return chapter < 0 ? 100 : chapter * 4;
}

/* every exhibit in story order: each chapter's bosses, then its Crystal Star; the Pit's last */
static void exhibitsBuild(void) {
    int c, i, k;
    sExCount = sExEarned = 0;
    for (c = 0; c <= 9; c++) {
        const int chapter = c == 9 ? -1 : c;
        for (i = 0; i < CUTOUTS; i++) {
            Exhibit* e;
            if (kCutChapter[i] != chapter) {
                continue;
            }
            e = &sEx[sExCount++];
            memset(e, 0, sizeof(*e));
            e->type = EX_BOSS;
            e->index = i;
            e->chapter = chapter;
            for (k = 0; k < sCutCount; k++) {
                if (sCutList[k] == i) {
                    e->earned = 1;
                    snprintf(e->npc, sizeof(e->npc), "pc_cut%02d", k);
                }
            }
        }
        if (chapter >= 1 && chapter <= 7) {
            Exhibit* e = &sEx[sExCount++];
            memset(e, 0, sizeof(*e));
            e->type = EX_STAR;
            e->index = chapter - 1;
            e->chapter = chapter;
            e->earned = (sStars >> (chapter - 1)) & 1;
        }
    }
    for (i = 0; i < sExCount; i++) {
        sExEarned += sEx[i].earned;
    }
    (void)exOrder;
}

/* --- the words ---------------------------------------------------------------- */

/* a text of the game's as running words: its tags and line breaks single spaces (the game's encoding kept) */
static void flatWords(const char* s, char* out, size_t size) {
    size_t n = 0;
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
        out[n++] = c;
    }
    while (n > 0 && out[n - 1] == ' ') {
        n--;
    }
    out[n] = '\0';
}

static const char* chapterWords(int chapter) {
    if (chapter == 0) {
        return portUiGameText("Prologue");
    }
    if (chapter < 0) {
        return portUiGameText("The Pit of 100 Trials");
    }
    return portUiGameFormat("Chapter %d", chapter);
}

/* an exhibit's name, place and words (the game's encoding) */
static void exhibitText(const Exhibit* e, char* name, size_t nameSize, char* place, size_t placeSize, char* words,
                        size_t wordsSize) {
    name[0] = place[0] = words[0] = '\0';
    if (e->type == EX_STAR) {
        const ItemData* it = &itemDataTable[ITEM_DIAMOND_STAR + e->index];
        flatWords(it->name != NULL ? msgSearch(it->name) : NULL, name, nameSize);
        flatWords(it->description != NULL ? msgSearch(it->description) : NULL, words, wordsSize);
        snprintf(place, placeSize, "%s", portUiGameText("A Crystal Star"));
        return;
    }
    {
        const TattleEntry* t = battleGetUnitMonosiriPtr(kCutKind[e->index]);
        if (t == NULL) {
            return;
        }
        flatWords(t->enemyTag != NULL ? msgSearch(t->enemyTag) : NULL, name, nameSize);
        flatWords(t->locationTag != NULL ? msgSearch(t->locationTag) : NULL, place, placeSize);
        flatWords(t->tattleLogTag != NULL ? msgSearch(t->tattleLogTag) : NULL, words, wordsSize);
    }
}

/* --- the views' state ------------------------------------------------------------ */

enum { GV_OFF, GV_EXHIBIT, GV_WALL, GV_ART };
static int sGv;           /* the view up */
static int sGvEx;         /* the exhibit (sEx) shown */
static int sGvPose;       /* its animation (the model's list), 0 its stand */
static int sGvPoseCount;
static int sGvPage, sGvPages;
static int sGvAge;        /* frames the view has been up */
static int sGvFromWall;   /* the exhibit view was opened from the wall's list: B goes back there */
static int sGvAsk;        /* __atomic: the wall asked for from the Start menu's form */
static int sWallTab;      /* 0 the plaques, 1 the exhibits, 2 the remake's art (port/art_gallery.h) */
static int sArtSel;       /* GV_ART: the piece shown */
static int sWallSel, sWallTop;
static PortUiOpen sGvUi;

#define WORDS_MAX 1024
#define PAGES_MAX 12
static char sGvName[96], sGvPlace[96], sGvWords[WORDS_MAX];
static short sGvPageAt[PAGES_MAX + 1]; /* each page's first byte in sGvWords */

static NpcEntry* exhibitNpc(const Exhibit* e) {
    return e->type == EX_BOSS && e->earned ? npcNameToPtr_NoAssert(e->npc) : NULL;
}

/* the model's animations (its file's list) */
static const AnimationPoseData* exhibitAnims(const Exhibit* e) {
    const NpcEntry* npc = exhibitNpc(e);
    return npc != NULL && npc->poseId >= 0 ? animPoseGetAnimBaseDataPtr(npc->poseId) : NULL;
}

static void exhibitPose(const Exhibit* e, int pose) {
    NpcEntry* npc = exhibitNpc(e);
    const AnimationPoseData* d = exhibitAnims(e);
    const char* name;
    if (npc == NULL || d == NULL || d->anims == NULL || d->animCount <= 0) {
        return;
    }
    name = pose <= 0 ? kCutOuts[e->index].pose : d->anims[(pose - 1) % d->animCount].name;
    snprintf(npc->currentAnim, sizeof(npc->currentAnim), "%s", name);
    animPoseSetAnim(npc->poseId, npc->currentAnim, TRUE);
    printf("[trophy-gallery] pose %d of %d: %s\n", pose + 1, sGvPoseCount, name);
    fflush(stdout);
}

/* the words cut into pages of lines lines at width */
static void pagesBuild(float width, int lines) {
    int n = 0, at = 0;
    const int len = (int)strlen(sGvWords);
    sGvPageAt[0] = 0;
    while (at < len && n < PAGES_MAX) {
        /* the most words from at that fit the page */
        int end = at, best = -1;
        char buf[WORDS_MAX];
        while (end <= len) {
            int next = end;
            while (next < len && sGvWords[next] != ' ') {
                next++;
            }
            memcpy(buf, sGvWords + at, (size_t)(next - at));
            buf[next - at] = '\0';
            if (portUiTextLines(0.62f, width, buf) > lines && best >= 0) {
                break;
            }
            best = next;
            if (next >= len) {
                break;
            }
            end = next + 1;
        }
        at = best < 0 ? len : best;
        while (at < len && sGvWords[at] == ' ') {
            at++;
        }
        sGvPageAt[++n] = (short)at;
    }
    sGvPages = n > 0 ? n : 1;
    if (n == 0) {
        sGvPageAt[1] = 0;
    }
}

static int sGvLayoutWide; /* the card beside the exhibit (16:9 and wider) or under it */

static void exhibitShow(int i) {
    const Exhibit* e;
    const AnimationPoseData* d;
    if (i < 0 || i >= sExCount) {
        return;
    }
    sGvEx = i;
    e = &sEx[i];
    exhibitText(e, sGvName, sizeof(sGvName), sGvPlace, sizeof(sGvPlace), sGvWords, sizeof(sGvWords));
    sGvPage = 0;
    sGvPages = 0; /* (paged as it is first drawn: the font's widths) */
    sGvPose = 0;
    d = exhibitAnims(e);
    sGvPoseCount = d != NULL && d->anims != NULL ? d->animCount + 1 : 1;
    printf("[trophy-gallery] exhibit %d of %d: %s (%s)\n", i + 1, sExCount, e->type == EX_STAR ? "star" : "boss",
           e->type == EX_STAR ? "-" : kCutOuts[e->index].model);
    fflush(stdout);
}

static void viewClose(void) {
    if (sGv == GV_EXHIBIT && sGvEx >= 0 && sGvEx < sExCount) {
        exhibitPose(&sEx[sGvEx], 0); /* (back to its stand) */
    }
    portArtGalleryRelease(); /* (the remake's art read for the wall: let go) */
    printf("[trophy-gallery] closed\n");
    fflush(stdout);
    sGv = GV_OFF;
}

static void viewOpen(int kind, int exhibit) {
    sGv = kind;
    sGvAge = 0;
    if (kind == GV_EXHIBIT) {
        exhibitShow(exhibit);
    } else {
        sWallSel = sWallSel < 0 ? 0 : sWallSel;
        printf("[trophy-gallery] the wall: %s\n", sWallTab == 0 ? "plaques" : "exhibits");
        fflush(stdout);
    }
}

/* --- the scripts ------------------------------------------------------------------ */

USER_FUNC(evt_trophy_view);
USER_FUNC(evt_trophy_gallery_setup);

/* a cut-out's talk: its exhibit */
static EVT_BEGIN(trophy_exhibit_talk)
    CALL(evt_trophy_view, 1)
    RETURN
EVT_END()

/* the pedestal's front (A): the wall */
static EVT_BEGIN(trophy_wall_case)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_trophy_view, 2)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* in: 1 the talked-to cut-out's exhibit, 2 the wall, 3 the wall from the Start menu (already keyed off); blocks
   while the view is up */
USER_FUNC(evt_trophy_view) {
    if (isFirstCall) {
        const int kind = evtGetValue(event, event->args[0]);
        int i, at = -1;
        if (kind == 1) {
            const NpcEntry* npc = event->ownerNPC;
            for (i = 0; npc != NULL && i < sExCount; i++) {
                if (sEx[i].type == EX_BOSS && sEx[i].earned && strcmp(sEx[i].npc, npc->description) == 0) {
                    at = i;
                }
            }
            if (at < 0) {
                return EVT_RETURN_DONE;
            }
            sGvFromWall = 0;
            viewOpen(GV_EXHIBIT, at);
        } else {
            viewOpen(GV_WALL, 0);
        }
    }
    return sGv != GV_OFF ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

/* the Lab on: each cut-out talked to, the pedestal's front looked at */
USER_FUNC(evt_trophy_gallery_setup) {
    int k;
    (void)event;
    (void)isFirstCall;
    sLabGallery = portLabOn("trophy_gallery");
    exhibitsBuild();
    if (!sLabGallery) {
        return EVT_RETURN_DONE;
    }
    for (k = 0; k < sCutCount; k++) {
        char name[16];
        NpcEntry* npc;
        snprintf(name, sizeof(name), "pc_cut%02d", k);
        npc = npcNameToPtr_NoAssert(name);
        if (npc != NULL) {
            npc->talkEvt = (EvtWord*)trophy_exhibit_talk;
            npc->flags |= NPC_FLAG_NO_TURN_TO_MARIO;
        }
    }
    (void)evtRunCaseEntry(CASE_COND_FRONT_A, TRUE, "a_dai", 0, (void*)trophy_wall_case, NULL);
    printf("[trophy-gallery] %d exhibits, %d out; the cut-outs and the pedestal can be looked at\n", sExCount,
           sExEarned);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* --- the camera ---------------------------------------------------------------------- */

/* where the camera looks at an exhibit from (and at): its model's size framed (about half the picture's height),
   from the room's front, a little above; the card's side kept clear */
static void exhibitFrame(const Exhibit* e, Vec* pos, Vec* at) {
    const float aspect = portWidescreenAspect() > 1.0f ? portWidescreenAspect() : 1.3333f;
    float x, y, z, h, w, d, dw, dx, dz, len;
    if (e->type == EX_STAR) {
        x = kStarAt[e->index][0];
        y = kStarAt[e->index][1];
        z = kStarAt[e->index][2];
        h = 34.0f;
        w = 34.0f;
    } else {
        const CutOut* c = &kCutOuts[e->index];
        const NpcEntry* npc = exhibitNpc(e);
        const float mh = npc != NULL && npc->poseId >= 0 ? animPoseGetHeight(npc->poseId) : 0.0f;
        const float mr = npc != NULL && npc->poseId >= 0 ? animPoseGetRadius(npc->poseId) : 0.0f;
        x = c->x;
        z = c->z;
        y = npc != NULL ? npc->position.y : floorAt(x, z);
        h = mh > 1.0f ? mh * c->scale : CUT_TALL;
        w = mr > 1.0f ? 2.0f * mr * c->scale : CUT_WIDE(c->scale);
    }
    d = h / (2.0f * GV_TAN_HALF * 0.5f);
    dw = w / (2.0f * GV_TAN_HALF * aspect * (sGvLayoutWide ? 0.4f : 0.7f));
    d = d > dw ? d : dw;
    d = d < 110.0f ? 110.0f : d > 560.0f ? 560.0f : d;
    /* from the room's front-middle's way (0, 300): the back row is seen over the pedestal, not through a wall */
    dx = 0.0f - x;
    dz = 300.0f - z;
    len = sqrtf(dx * dx + dz * dz);
    dx = len > 1.0f ? dx / len : 0.0f;
    dz = len > 1.0f ? dz / len : 1.0f;
    at->x = x;
    at->y = y + h * 0.55f;
    at->z = z;
    pos->x = x + dx * d;
    pos->y = at->y + d * 0.28f;
    pos->z = z + dz * d;
    if (sGvLayoutWide) {
        /* the card on the right half: the camera and its look-at moved right, so the exhibit stands left of the
           middle (about a third of the half-width) */
        const float s = d * GV_TAN_HALF * aspect * 0.42f;
        pos->x += dz * s;
        pos->z -= dx * s;
        at->x += dz * s;
        at->z -= dx * s;
    } else {
        /* the card under it: the look-at lowered, the exhibit in the picture's upper half */
        at->y -= d * GV_TAN_HALF * 0.42f;
        pos->y -= d * GV_TAN_HALF * 0.42f;
    }
}

static int sGvCam;          /* the camera's own pos/at held (the views' glide is running) */
static Vec sGvCamPos, sGvCamAt;

/* after the room's camera (in its callback): eased to the exhibit while its view is up, and back to the road's
   camera after; each frame a seventh of the way (about half a second in all) */
static void galleryCamera(CameraEntry* camera) {
    Vec pos = camera->cameraPos, at = camera->cameraAt;
    const float k = 0.14f;
    if (sGv == GV_EXHIBIT && sGvEx >= 0 && sGvEx < sExCount) {
        exhibitFrame(&sEx[sGvEx], &pos, &at);
    } else if (!sGvCam) {
        return;
    }
    if (!sGvCam) {
        sGvCamPos = camera->cameraPos;
        sGvCamAt = camera->cameraAt;
        sGvCam = 1;
    }
    sGvCamPos.x += (pos.x - sGvCamPos.x) * k;
    sGvCamPos.y += (pos.y - sGvCamPos.y) * k;
    sGvCamPos.z += (pos.z - sGvCamPos.z) * k;
    sGvCamAt.x += (at.x - sGvCamAt.x) * k;
    sGvCamAt.y += (at.y - sGvCamAt.y) * k;
    sGvCamAt.z += (at.z - sGvCamAt.z) * k;
    camera->cameraPos = sGvCamPos;
    camera->cameraAt = sGvCamAt;
    if (sGv != GV_EXHIBIT) {
        const float dx = sGvCamPos.x - pos.x, dy = sGvCamPos.y - pos.y, dz = sGvCamPos.z - pos.z;
        if (dx * dx + dy * dy + dz * dz < 1.0f) {
            sGvCam = 0; /* (back on the road's camera) */
        }
    }
}

/* --- drawing ------------------------------------------------------------------------ */

typedef struct GKey {
    float x, y, w, h;
    int id;
} GKey;
enum { KEY_PREV = 1, KEY_POSE, KEY_NEXT, KEY_BACK, KEY_TAB, KEY_PAGE_UP, KEY_PAGE_DOWN, KEY_OPEN, KEY_ROW = 100 };
#define GKEYS 32
static GKey sKeys[GKEYS];
static int sKeyCount;
static int sKeyHover = -1;

static void keyAdd(float x, float y, float w, float h, int id) {
    if (sKeyCount < GKEYS) {
        sKeys[sKeyCount++] = (GKey){x, y, w, h, id};
    }
}

static void keyDraw(float x, float y, float w, float h, int id, const char* label, float a) {
    const int chosen = sKeyHover == id;
    const float keepText = portButtonsGameTextScale(0.6f), keepIcon = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    portUiKey(x, y, w, h, chosen, (unsigned char)(255.0f * a));
    portUiText(x + w * 0.5f, y - (h - 24.0f * 0.6f) * 0.5f - 1.0f, 0.6f, portUiFade(PORT_UI_INK, a),
               PORT_UI_CENTRE | PORT_UI_SQUEEZE, w - 12.0f, label);
    portButtonsGameIconScale(keepIcon);
    portButtonsGameTextScale(keepText);
    keyAdd(x, y, w, h, id);
}

static void iconAt(float x, float y, int icon, float scale, float a) {
    Vec at = {x, y, 0.0f};
    if (icon >= 0) {
        iconDispGxAlpha(&at, ICON_DISP_2D, (u16)icon, (u8)(255.0f * a), scale);
    }
}

/* the exhibit's card */
static void exhibitDisp(float a) {
    const Exhibit* e = &sEx[sGvEx];
    const float half = portUiSafeHalfWidth();
    const float top0 = portUiSafeTop(), bottom0 = portUiSafeBottom();
    float x, y, w, h, inner;
    int lines, p;
    char page[WORDS_MAX];
    sGvLayoutWide = portWidescreenAspect() >= 1.6f;
    if (sGvLayoutWide) {
        /* the right half, top to bottom (the exhibit stands left of the middle) */
        w = half - 24.0f < 340.0f ? half - 24.0f : 340.0f;
        x = half - 12.0f - w;
        y = top0 - 40.0f;
        h = y - (bottom0 + 16.0f);
        lines = 7;
    } else {
        /* under it: the lower part, the width of the picture */
        w = 2.0f * half - 32.0f < 560.0f ? 2.0f * half - 32.0f : 560.0f;
        x = -w * 0.5f;
        y = -20.0f;
        h = y - (bottom0 + 12.0f);
        lines = 3;
    }
    inner = w - 40.0f;
    if (sGvPages == 0) {
        pagesBuild(inner, lines);
    }
    a *= portUiDialogFade(&sGvUi, 1, x, y, w, h, 0);
    if (a <= 0.0f) {
        return;
    }
    portUiTitleTab(x + w * 0.5f, y + 14.0f, 200.0f, chapterWords(e->chapter), (unsigned char)(255.0f * a));
    {
        float ty = y - 22.0f;
        if (e->type == EX_STAR) {
            iconAt(x + 34.0f, ty - 14.0f, itemDataTable[ITEM_DIAMOND_STAR + e->index].icon_id, 0.8f, a);
        }
        portUiText(x + (e->type == EX_STAR ? 60.0f : 20.0f), ty, 1.0f, portUiFade(PORT_UI_INK, a),
                   PORT_UI_LEFT | PORT_UI_SQUEEZE, inner - (e->type == EX_STAR ? 40.0f : 0.0f), sGvName);
        ty -= 28.0f;
        portUiText(x + 20.0f, ty, 0.6f, portUiFade(PORT_UI_GOLD, a), PORT_UI_LEFT | PORT_UI_SQUEEZE, inner, sGvPlace);
        ty -= 22.0f;
        p = sGvPage < sGvPages ? sGvPage : 0;
        {
            const int from = sGvPageAt[p], to = sGvPageAt[p + 1] > from ? sGvPageAt[p + 1] : (int)strlen(sGvWords);
            memcpy(page, sGvWords + from, (size_t)(to - from));
            page[to - from] = '\0';
        }
        portUiText(x + 20.0f, ty, 0.62f, portUiFade(PORT_UI_HEAD, a), PORT_UI_LEFT, inner, page);
    }
    /* the foot: the page, the pose and the count, then the keys */
    {
        const float keyY = y - h + 40.0f, kw = (inner - 18.0f) / 4.0f;
        const float footY = keyY + 22.0f;
        char foot[96];
        if (sGvPages > 1) {
            snprintf(foot, sizeof(foot), "%d/%d", p + 1, sGvPages);
            portUiText(x + w - 20.0f, footY + 2.0f, 0.55f, portUiFade(PORT_UI_DIM, a), PORT_UI_RIGHT, 0.0f, foot);
            keyDraw(x + w - 92.0f, footY + 4.0f, 30.0f, 22.0f, KEY_PAGE_UP, "{DPAD}", a);
        }
        portUiText(x + 20.0f, footY + 2.0f, 0.55f, portUiFade(PORT_UI_DIM, a), PORT_UI_LEFT | PORT_UI_SQUEEZE,
                   inner * 0.7f,
                   e->type == EX_BOSS && sGvPoseCount > 1
                       ? portUiGameFormat("Pose %d of %d - Exhibit %d of %d", sGvPose + 1, sGvPoseCount, sGvEx + 1,
                                          sExCount)
                       : portUiGameFormat("Exhibit %d of %d", sGvEx + 1, sExCount));
        keyDraw(x + 20.0f, keyY, kw, 28.0f, KEY_PREV, portUiGameText("{L} Previous"), a);
        if (e->type == EX_BOSS && sGvPoseCount > 1) {
            keyDraw(x + 20.0f + (kw + 6.0f), keyY, kw, 28.0f, KEY_POSE, portUiGameText("{X} Pose"), a);
        }
        keyDraw(x + 20.0f + 2.0f * (kw + 6.0f), keyY, kw, 28.0f, KEY_NEXT, portUiGameText("{R} Next"), a);
        keyDraw(x + 20.0f + 3.0f * (kw + 6.0f), keyY, kw, 28.0f, KEY_BACK, portUiGameText("{B} Back"), a);
    }
}

/* --- the remake's art (port/include/port/art_gallery.h): the wall's third page and its full view --- */

/* the Star Pieces found on this file: their flags (every one the world has, as the achievements count them) */
int portArtGalleryStarPieces(int* total) {
    int i, n = 0;
    *total = 0;
    for (i = 0; i < portGswfNamesCount; i++) {
        const PortNamedValue* v = &portGswfNames[i];
        if (strstr(v->name, "STAR_PIECE") == NULL || strncmp(v->name, "GSWF_", 5) != 0) {
            continue;
        }
        (*total)++;
        n += gp != NULL && swGet(v->value) ? 1 : 0;
    }
    /* (the world has 100 Star Pieces; the flags count a panel more: the last piece opens with the 100th) */
    if (*total > 100) {
        *total = 100;
    }
    return n < *total ? n : *total;
}

static int sArtAll = -1; /* tests ($TTYD_ART_GALLERY_TEST=<n>:all): every piece open */

/* piece i of count: open once the Star Pieces found reach its share of them (the last with the last one) */
int portArtGalleryOpen(int i, int count, int* more) {
    int total, found, need;
    if (more != NULL) {
        *more = 0;
    }
    if (sArtAll < 0) {
        const char* t = getenv("TTYD_ART_GALLERY_TEST");
        sArtAll = t != NULL && strstr(t, ":all") != NULL;
    }
    if (i < 0 || i >= count || count <= 0) {
        return 0;
    }
    if (sArtAll) {
        return 1;
    }
    found = portArtGalleryStarPieces(&total);
    if (total <= 0) {
        total = 100;
    }
    need = ((i + 1) * total + count - 1) / count; /* (rounded up: the last piece needs them all) */
    if (found >= need) {
        return 1;
    }
    if (more != NULL) {
        *more = need - found;
    }
    return 0;
}

/* the art page is there: its switch on, the remake linked and pieces found in it */
static int artTab(void) {
    return portArtGalleryOn() && portArtGalleryCount() > 0;
}

static int artCount(void) {
    const int n = portArtGalleryCount();
    return n > 0 ? n : 0;
}

static int artOpened(void) {
    int i, n = 0;
    const int count = artCount();
    for (i = 0; i < count; i++) {
        n += portArtGalleryOpen(i, count, NULL);
    }
    return n;
}

/* a piece's name: its chapter's (the prologue, the specials) and its number there */
static const char* artName(int i) {
    const int g = portArtGalleryGroup(i), k = portArtGalleryNumber(i);
    if (g == 0) {
        return portUiGameFormat("Prologue - %d", k);
    }
    if (g >= 9) {
        return portUiGameFormat("Specials - %d", k);
    }
    return portUiGameFormat("Chapter %d - %d", g, k);
}

/* a GX RGBA8 picture over the 2D camera, its middle at (cx, cy), w x h, smooth */
static void artQuad(const void* tex, int texW, int texH, int picW, int picH, float cx, float cy, float w, float h,
                    float a) {
    GXTexObj obj;
    Mtx m;
    const float u = (float)picW / (float)texW, v = (float)picH / (float)texH;
    const GXColor c = {0xFF, 0xFF, 0xFF, (u8)(255.0f * a)};
    GXInitTexObj(&obj, (void*)tex, (u16)texW, (u16)texH, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumIndStages(0);
    GXSetNumTevStages(1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    PSMTXTrans(m, cx, cy, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w / 2, h / 2, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-w / 2, -h / 2, 0.0f);
    GXTexCoord2f32(0.0f, v);
    GXPosition3f32(w / 2, -h / 2, 0.0f);
    GXTexCoord2f32(u, v);
    GXPosition3f32(w / 2, h / 2, 0.0f);
    GXTexCoord2f32(u, 0.0f);
    GXEnd();
}

/* a piece fitted into the box (cx, cy, the middle; bw x bh), its shape kept; 0 while it is still being read */
static int artFit(int i, int thumb, float cx, float cy, float bw, float bh, float a) {
    int w, h, tw, th;
    const void* tex = portArtGalleryTexture(i, thumb, &w, &h, &tw, &th);
    float s;
    if (tex == NULL || w <= 0 || h <= 0) {
        return 0;
    }
    s = bw / (float)w < bh / (float)h ? bw / (float)w : bh / (float)h;
    portUiFlat(cx - (float)w * s * 0.5f - 4.0f, cy + (float)h * s * 0.5f + 4.0f, (float)w * s + 8.0f,
               (float)h * s + 8.0f, portUiFade(0xF8F2E2FFu, a), 4.0f); /* (a paper mount round it) */
    artQuad(tex, tw, th, w, h, cx, cy, (float)w * s, (float)h * s, a);
    return 1;
}

/* the next open piece from i, step +1 or -1 (i itself when none other is) */
static int artStep(int i, int step) {
    const int count = artCount();
    int k = i;
    if (count <= 0) {
        return i;
    }
    do {
        k = (k + step + count) % count;
    } while (!portArtGalleryOpen(k, count, NULL) && k != i);
    return k;
}

/* GV_ART: the piece full screen, its name and keys under it */
static void artDisp(float a0) {
    const float half = portUiSafeHalfWidth();
    const float top = portUiSafeTop(), bottom = portUiSafeBottom();
    const float footH = 44.0f;
    const float a = a0 * portUiDialogFade(&sGvUi, 1, -half, top, 2.0f * half, top - bottom, 200);
    const int count = artCount();
    const float midY = (top + bottom + footH) * 0.5f, boxW = 2.0f * half - 24.0f, boxH = top - bottom - footH - 16.0f;
    float kw, keyY;
    if (a <= 0.0f) {
        return;
    }
    /* (still being read: its thumbnail meanwhile, then the word) */
    if (!artFit(sArtSel, 0, 0.0f, midY, boxW, boxH, a) && !artFit(sArtSel, 1, 0.0f, midY, boxW, boxH, a)) {
        portUiText(0.0f, midY, 0.7f, portUiFade(PORT_UI_DIM, a), PORT_UI_CENTRE, 0.0f,
                   portUiGameText("Unfolding..."));
    }
    keyY = bottom + footH - 6.0f;
    kw = 120.0f;
    portUiText(-half + 20.0f, keyY - 4.0f, 0.62f, portUiFade(PORT_UI_HEAD, a), PORT_UI_LEFT | PORT_UI_SQUEEZE,
               2.0f * half - 3.0f * kw - 60.0f, portUiGameFormat("%s (%d of %d)", artName(sArtSel), sArtSel + 1, count));
    keyDraw(half - 20.0f - 3.0f * kw - 12.0f, keyY, kw, 28.0f, KEY_PREV, portUiGameText("{L} Previous"), a);
    keyDraw(half - 20.0f - 2.0f * kw - 6.0f, keyY, kw, 28.0f, KEY_NEXT, portUiGameText("{R} Next"), a);
    keyDraw(half - 20.0f - kw, keyY, kw, 28.0f, KEY_BACK, portUiGameText("{B} Back"), a);
}

/* the art page's row, and the chosen piece beside the list */
static void artRow(int row, float x, float ry, float listW, float a) {
    const int open = portArtGalleryOpen(row, artCount(), NULL);
    portUiText(x + 54.0f, ry - 4.0f, 0.58f, portUiFade(open ? PORT_UI_INK : PORT_UI_GREY, a),
               PORT_UI_LEFT | PORT_UI_SQUEEZE, listW - 44.0f, open ? artName(row) : "?");
}

static void artDetail(float detX, float dy, float detW, float bottomY, float a) {
    const int count = artCount();
    int more = 0, total = 0, found;
    const int open = portArtGalleryOpen(sWallSel, count, &more);
    float box;
    found = portArtGalleryStarPieces(&total);
    portUiText(detX, dy, 0.55f, portUiFade(PORT_UI_GOLD, a), PORT_UI_LEFT | PORT_UI_SQUEEZE, detW,
               portUiGameFormat("Star Pieces found: %d of %d", found, total));
    dy -= 22.0f;
    if (!open) {
        portUiText(detX, dy, 0.8f, portUiFade(PORT_UI_GREY, a), PORT_UI_LEFT, detW, "?");
        dy -= 30.0f;
        portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_DIM, a), PORT_UI_LEFT, detW,
                   more == 1 ? portUiGameText("Find 1 more Star Piece to open it.")
                             : portUiGameFormat("Find %d more Star Pieces to open it.", more));
        return;
    }
    portUiText(detX, dy, 0.7f, portUiFade(PORT_UI_INK, a), PORT_UI_LEFT | PORT_UI_SQUEEZE, detW, artName(sWallSel));
    dy -= 28.0f;
    box = dy - bottomY - 76.0f;
    box = box < detW ? box : detW;
    if (box > 40.0f && !artFit(sWallSel, 1, detX + detW * 0.5f, dy - box * 0.5f, box, box, a)) {
        portUiText(detX + detW * 0.5f, dy - box * 0.5f, 0.6f, portUiFade(PORT_UI_DIM, a), PORT_UI_CENTRE, 0.0f,
                   portUiGameText("Unfolding..."));
    }
    keyDraw(detX, bottomY + 72.0f, detW < 200.0f ? detW : 200.0f, 28.0f, KEY_OPEN, portUiGameText("{A} Look closer"),
            a);
}

static void artOpen(int i) {
    sArtSel = i;
    sGv = GV_ART;
    sGvAge = 0;
    printf("[art] piece %d of %d: %s\n", i + 1, artCount(), artName(i));
    fflush(stdout);
}

#define WALL_ROWS 8
#define WALL_ROW_H 30.0f

/* the wall's rows: the plaques (listed ones, earned first) or the exhibits */
static int wallCount(void) {
    int i, n = 0;
    if (sWallTab == 2) {
        return artCount();
    }
    if (sWallTab == 1) {
        return sExCount + portPlaybillModeCount(); /* (the Playbill's modes after the exhibits: their ranks) */
    }
    for (i = 0; i < portAchievementCount(); i++) {
        n += portAchievementHidden(i) ? 0 : 1;
    }
    return n;
}

/* the k-th plaque row's achievement: earned first, in the list's order, then the rest */
static int wallPlaque(int k) {
    int pass, i, n = 0;
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < portAchievementCount(); i++) {
            if (portAchievementHidden(i) || (portAchievementEarned(i) != NULL) != (pass == 0)) {
                continue;
            }
            if (n++ == k) {
                return i;
            }
        }
    }
    return -1;
}

static void wallDisp(float a0) {
    const float half = portUiSafeHalfWidth();
    const float w = 2.0f * half - 32.0f < 600.0f ? 2.0f * half - 32.0f : 600.0f;
    const float x = -w * 0.5f, y = portUiSafeTop() - 34.0f;
    const float h = y - (portUiSafeBottom() + 14.0f);
    const float listW = w * 0.5f - 24.0f, detX = x + w * 0.5f + 4.0f, detW = w * 0.5f - 24.0f;
    const int count = wallCount();
    int earned = 0, i, k;
    float a = a0 * portUiDialogFade(&sGvUi, 1, x, y, w, h, 96);
    if (a <= 0.0f) {
        return;
    }
    for (i = 0; i < portAchievementCount(); i++) {
        earned += !portAchievementHidden(i) && portAchievementEarned(i) != NULL ? 1 : 0;
    }
    portUiTitleTab(0.0f, y + 14.0f, 240.0f,
                   sWallTab == 0   ? portUiGameFormat("Plaques: %d of %d", earned, count)
                   : sWallTab == 2 ? portUiGameFormat("Art: %d of %d", artOpened(), count)
                                   : portUiGameFormat("Exhibits: %d of %d", sExEarned, sExCount),
                   (unsigned char)(255.0f * a));
    /* the meter, and the other page's key */
    portUiBar(x + 20.0f, y - 20.0f, w - 200.0f,
              sWallTab == 0   ? (count > 0 ? (float)earned / (float)count : 0.0f)
              : sWallTab == 2 ? (count > 0 ? (float)artOpened() / (float)count : 0.0f)
                              : (sExCount > 0 ? (float)sExEarned / (float)sExCount : 0.0f),
              0xE8C060FFu, 1, a);
    /* (the next page's key: plaques, exhibits, then the remake's art when it is there) */
    keyDraw(x + w - 168.0f, y - 12.0f, 148.0f, 26.0f, KEY_TAB,
            sWallTab == 0   ? portUiGameText("{Y} Exhibits")
            : sWallTab == 1 ? (artTab() ? portUiGameText("{Y} Art") : portUiGameText("{Y} Plaques"))
                            : portUiGameText("{Y} Plaques"),
            a);
    /* the list */
    if (sWallSel >= count) {
        sWallSel = count > 0 ? count - 1 : 0;
    }
    if (sWallSel < sWallTop) {
        sWallTop = sWallSel;
    } else if (sWallSel >= sWallTop + WALL_ROWS) {
        sWallTop = sWallSel - WALL_ROWS + 1;
    }
    for (k = 0; k < WALL_ROWS && sWallTop + k < count; k++) {
        const int row = sWallTop + k;
        const float ry = y - 50.0f - (float)k * WALL_ROW_H;
        const int chosen = row == sWallSel;
        portUiFlat(x + 20.0f, ry, listW, WALL_ROW_H - 4.0f, portUiFade(chosen ? PORT_UI_CHOSEN : 0xF0F0F0FFu, a), 6.0f);
        keyAdd(x + 20.0f, ry, listW, WALL_ROW_H - 4.0f, KEY_ROW + row);
        if (sWallTab == 2) {
            artRow(row, x, ry, listW, a);
        } else if (sWallTab == 0) {
            const int ach = wallPlaque(row);
            const int got = ach >= 0 && portAchievementEarned(ach) != NULL;
            const int secret = ach >= 0 && portAchievementSecret(ach) && !got;
            if (got) {
                iconAt(x + 36.0f, ry - 13.0f, portAchievementIcon(ach), 0.45f, a);
            }
            portUiText(x + 54.0f, ry - 4.0f, 0.58f, portUiFade(got ? PORT_UI_INK : PORT_UI_GREY, a),
                       PORT_UI_LEFT | PORT_UI_SQUEEZE, listW - 44.0f,
                       ach < 0 || secret ? "?" : portUiGameText(portAchievementName(ach)));
        } else if (row >= sExCount) {
            /* a mode of the Playbill (port/include/port/playbill.h): its name and the rank it has reached */
            const int m = row - sExCount, rank = portPlaybillRankOf(portPlaybillModeId(m));
            portUiText(x + 54.0f, ry - 4.0f, 0.58f, portUiFade(rank >= 5 ? PORT_UI_GOLD : rank > 0 ? PORT_UI_INK : PORT_UI_GREY, a),
                       PORT_UI_LEFT | PORT_UI_SQUEEZE, listW - 44.0f,
                       rank > 0 ? portUiGameFormat("%s - %s", portTrGame(portPlaybillModeName(m)),
                                                   portTrGame(portPlaybillRankName(rank)))
                                : portUiGameText(portPlaybillModeName(m)));
        } else {
            const Exhibit* e = &sEx[row];
            char name[96], place[96], words[8];
            if (e->earned) {
                exhibitText(e, name, sizeof(name), place, sizeof(place), words, sizeof(words));
            }
            if (e->type == EX_STAR && e->earned) {
                iconAt(x + 36.0f, ry - 13.0f, itemDataTable[ITEM_DIAMOND_STAR + e->index].icon_id, 0.45f, a);
            }
            portUiText(x + 54.0f, ry - 4.0f, 0.58f, portUiFade(e->earned ? PORT_UI_INK : PORT_UI_GREY, a),
                       PORT_UI_LEFT | PORT_UI_SQUEEZE, listW - 44.0f, e->earned ? name : "?");
        }
        if (chosen) {
            portUiCursor(x + 6.0f, ry - (WALL_ROW_H - 4.0f) * 0.5f);
        }
    }
    if (count > WALL_ROWS) {
        portUiText(x + 20.0f + listW, y - 50.0f - WALL_ROWS * WALL_ROW_H - 2.0f, 0.55f, portUiFade(PORT_UI_DIM, a),
                   PORT_UI_RIGHT, 0.0f,
                   portUiGameFormat("%d-%d / %d", sWallTop + 1,
                                    sWallTop + WALL_ROWS < count ? sWallTop + WALL_ROWS : count, count));
    }
    /* the chosen one, at the right */
    {
        float dy = y - 52.0f;
        if (sWallTab == 2) {
            artDetail(detX, dy, detW, y - h, a);
        } else if (sWallTab == 0) {
            const int ach = wallPlaque(sWallSel);
            const char* when = ach >= 0 ? portAchievementEarned(ach) : NULL;
            const int secret = ach >= 0 && portAchievementSecret(ach) && when == NULL;
            int goal = 0, now;
            if (ach >= 0) {
                dy -= 28.0f * (float)portUiText(detX, dy, 0.8f, portUiFade(PORT_UI_INK, a), PORT_UI_LEFT, detW,
                                                secret ? "?" : portUiGameText(portAchievementName(ach)));
                dy -= 6.0f;
                dy -= 19.0f * (float)portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_HEAD, a), PORT_UI_LEFT, detW,
                                                secret ? portUiGameText("A secret plaque.")
                                                       : portUiGameText(portAchievementNote(ach)));
                dy -= 12.0f;
                if (when != NULL) {
                    char shown[32];
                    portDateShown(when, shown, sizeof(shown)); /* (the language's date order) */
                    portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_GOOD, a), PORT_UI_LEFT, detW,
                               portUiGameFormat("Earned %s", shown));
                } else if ((now = portAchievementProgress(ach, &goal)) >= 0 && goal > 1) {
                    portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_GOLD, a), PORT_UI_LEFT, detW,
                               portUiGameFormat("%d of %d", now < goal ? now : goal, goal));
                    portUiBar(detX, dy - 22.0f, detW, (float)(now < goal ? now : goal) / (float)goal, 0xE8C060FFu, 1,
                              a);
                } else {
                    portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_DIM, a), PORT_UI_LEFT, detW,
                               portUiGameText("Not earned yet"));
                }
            }
        } else if (sWallSel >= sExCount && sWallSel < sExCount + portPlaybillModeCount()) {
            /* a mode's rank on the Playbill: what it is for, its rank, its goals met */
            const int m = sWallSel - sExCount;
            const char* id = portPlaybillModeId(m);
            const int rank = portPlaybillRankOf(id);
            portUiText(detX, dy, 0.55f, portUiFade(PORT_UI_GOLD, a), PORT_UI_LEFT, detW,
                       portUiGameFormat("The Playbill: %d%% complete", portPlaybillPercent()));
            dy -= 20.0f;
            dy -= 28.0f * (float)portUiText(detX, dy, 0.8f, portUiFade(PORT_UI_INK, a), PORT_UI_LEFT, detW,
                                            portUiGameText(portPlaybillModeName(m)));
            dy -= 19.0f * (float)portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_HEAD, a), PORT_UI_LEFT, detW,
                                            portUiGameText(portPlaybillModePurpose(m)));
            dy -= 10.0f;
            portUiText(detX, dy, 0.6f, portUiFade(rank >= 5 ? PORT_UI_GOOD : PORT_UI_GOLD, a), PORT_UI_LEFT, detW,
                       rank > 0 ? portUiGameText(portPlaybillRankName(rank)) : portUiGameText("Not played yet"));
            dy -= 22.0f;
            portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_DIM, a), PORT_UI_LEFT, detW,
                       portUiGameFormat("Goals %d of %d", portPlaybillGoalsMet(id), portPlaybillGoalCount(id)));
            portUiBar(detX, dy - 22.0f, detW, (float)rank / 5.0f, 0xE8C060FFu, 5, a);
        } else if (sWallSel >= 0 && sWallSel < sExCount) {
            const Exhibit* e = &sEx[sWallSel];
            char name[96], place[96], words[WORDS_MAX];
            portUiText(detX, dy, 0.55f, portUiFade(PORT_UI_GOLD, a), PORT_UI_LEFT, detW, chapterWords(e->chapter));
            dy -= 20.0f;
            if (e->earned) {
                exhibitText(e, name, sizeof(name), place, sizeof(place), words, sizeof(words));
                dy -= 28.0f * (float)portUiText(detX, dy, 0.8f, portUiFade(PORT_UI_INK, a), PORT_UI_LEFT, detW, name);
                portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_HEAD, a), PORT_UI_LEFT | PORT_UI_SQUEEZE, detW, place);
                dy -= 30.0f;
                keyDraw(detX, dy, detW < 200.0f ? detW : 200.0f, 28.0f, KEY_OPEN, portUiGameText("{A} Look closer"), a);
            } else {
                portUiText(detX, dy, 0.6f, portUiFade(PORT_UI_DIM, a), PORT_UI_LEFT, detW,
                           e->type == EX_STAR ? portUiGameText("Not found yet.") : portUiGameText("Not beaten yet."));
            }
        }
    }
    keyDraw(x + w - 140.0f, y - h + 40.0f, 120.0f, 28.0f, KEY_BACK, portUiGameText("{B} Back"), a);
}

static void galleryDisp(CameraId cam, void* param) {
    const u32 seed = portRandState();
    (void)cam;
    (void)param;
    sKeyCount = 0;
    if (sGv == GV_EXHIBIT && sGvEx >= 0 && sGvEx < sExCount) {
        exhibitDisp(1.0f);
    } else if (sGv == GV_WALL) {
        wallDisp(1.0f);
    } else if (sGv == GV_ART) {
        artDisp(1.0f);
    } else if (sGvUi.live || sGvUi.closing) {
        (void)portUiDialogFade(&sGvUi, 0, sGvUi.x, sGvUi.y, sGvUi.w, sGvUi.h, 0); /* (its close) */
    }
    portRandSetState(seed);
}

/* --- input ----------------------------------------------------------------------------- */

static unsigned sGvPressed; /* this frame's presses (PAD_BUTTON_*; the stick as the d-pad) */

static void galleryAct(int id) {
    if (sGv == GV_EXHIBIT) {
        switch (id) {
        case KEY_PREV:
        case KEY_NEXT: {
            const int step = id == KEY_NEXT ? 1 : -1;
            int i = sGvEx;
            exhibitPose(&sEx[sGvEx], 0);
            do {
                i = (i + step + sExCount) % sExCount;
            } while (!sEx[i].earned && i != sGvEx);
            portUiSfx(PORT_UI_SFX_MOVE);
            exhibitShow(i);
            break;
        }
        case KEY_POSE:
            if (sGvPoseCount > 1) {
                sGvPose = (sGvPose + 1) % sGvPoseCount;
                exhibitPose(&sEx[sGvEx], sGvPose);
                portUiSfx(PORT_UI_SFX_OK);
            }
            break;
        case KEY_PAGE_UP:
        case KEY_PAGE_DOWN:
            if (sGvPages > 1) {
                sGvPage = (sGvPage + (id == KEY_PAGE_DOWN ? 1 : sGvPages - 1)) % sGvPages;
                portUiSfx(PORT_UI_SFX_MOVE);
            }
            break;
        case KEY_BACK:
            portUiSfx(PORT_UI_SFX_BACK);
            exhibitPose(&sEx[sGvEx], 0);
            if (sGvFromWall) {
                sWallTab = 1;
                sWallSel = sGvEx;
                sGv = GV_WALL;
                printf("[trophy-gallery] back to the exhibits list\n");
                fflush(stdout);
            } else {
                viewClose();
            }
            break;
        default:
            break;
        }
        return;
    }
    if (sGv == GV_ART) {
        switch (id) {
        case KEY_PREV:
        case KEY_NEXT: {
            const int i = artStep(sArtSel, id == KEY_NEXT ? 1 : -1);
            if (i != sArtSel) {
                portUiSfx(PORT_UI_SFX_MOVE);
                artOpen(i);
            }
            break;
        }
        case KEY_BACK:
            portUiSfx(PORT_UI_SFX_BACK);
            sWallTab = 2;
            sWallSel = sArtSel;
            sGv = GV_WALL;
            printf("[art] back to the list\n");
            fflush(stdout);
            break;
        default:
            break;
        }
        return;
    }
    if (sGv == GV_WALL) {
        if (id >= KEY_ROW) {
            const int row = id - KEY_ROW;
            if (row == sWallSel && sWallTab == 2 && portArtGalleryOpen(row, artCount(), NULL)) {
                id = KEY_OPEN; /* (a second click on the chosen piece looks closer) */
            } else if (row == sWallSel && sWallTab == 1 && row < sExCount && sEx[row].earned) {
                id = KEY_OPEN; /* (a second click on the chosen exhibit looks closer) */
            } else {
                sWallSel = row;
                portUiSfx(PORT_UI_SFX_MOVE);
                return;
            }
        }
        switch (id) {
        case KEY_TAB:
            sWallTab = sWallTab == 0 ? 1 : sWallTab == 1 && artTab() ? 2 : 0;
            sWallSel = sWallTop = 0;
            portUiSfx(PORT_UI_SFX_MOVE);
            printf("[trophy-gallery] the wall: %s\n", sWallTab == 0 ? "plaques" : sWallTab == 1 ? "exhibits" : "art");
            fflush(stdout);
            break;
        case KEY_OPEN:
            if (sWallTab == 2) {
                if (portArtGalleryOpen(sWallSel, artCount(), NULL)) {
                    portUiSfx(PORT_UI_SFX_OK);
                    artOpen(sWallSel);
                } else {
                    portUiSfx(PORT_UI_SFX_CANT);
                }
            } else if (sWallTab == 1 && sWallSel < sExCount && sEx[sWallSel].earned) {
                portUiSfx(PORT_UI_SFX_OK);
                sGvFromWall = 1;
                sGv = GV_EXHIBIT;
                exhibitShow(sWallSel);
            } else {
                portUiSfx(PORT_UI_SFX_CANT);
            }
            break;
        case KEY_BACK:
            portUiSfx(PORT_UI_SFX_BACK);
            viewClose();
            break;
        default:
            break;
        }
    }
}

/* the controllers (DEMOPad, after the pad is read): ours while a view is up, nothing for the game */
void portTrophyGalleryPad(PADStatus* pads) {
    static u16 sHeld;
    static int sStickHeld;
    u16 now = 0;
    int i, sx = 0, sy = 0, stick = 0;
    if (sGv == GV_OFF) {
        sHeld = 0xFFFF; /* (what's held as a view opens isn't a press in it: the A that opened it) */
        sStickHeld = 1;
        return;
    }
    portMenuMark(0xF);
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (pads[i].err == PAD_ERR_NONE) {
            now |= pads[i].button;
            sx = abs(pads[i].stickX) > abs(sx) ? pads[i].stickX : sx;
            sy = abs(pads[i].stickY) > abs(sy) ? pads[i].stickY : sy;
        }
        pads[i].button = 0;
        pads[i].stickX = pads[i].stickY = 0;
        pads[i].substickX = pads[i].substickY = 0;
        pads[i].triggerLeft = pads[i].triggerRight = 0;
        pads[i].analogA = pads[i].analogB = 0;
    }
    stick = sx > 48 ? PAD_BUTTON_RIGHT : sx < -48 ? PAD_BUTTON_LEFT : sy > 48 ? PAD_BUTTON_UP : sy < -48 ? PAD_BUTTON_DOWN : 0;
    sGvPressed |= (unsigned)(now & (u16)~sHeld);
    if (stick != 0 && !sStickHeld) {
        sGvPressed |= (unsigned)stick;
    }
    sStickHeld = stick != 0;
    sHeld = now;
}

/* the frame's presses and clicks, acted on */
static void galleryInput(void) {
    const unsigned p = sGvPressed;
    float gx, gy;
    int i, click;
    sGvPressed = 0;
    /* the mouse and touch: the key under the pointer is lit; a click or a tap presses it */
    click = portMenuPoint(&gx, &gy);
    sKeyHover = -1;
    if (click != 0) {
        for (i = 0; i < sKeyCount; i++) {
            const GKey* k = &sKeys[i];
            if (gx >= k->x && gx <= k->x + k->w && gy <= k->y && gy >= k->y - k->h) {
                sKeyHover = k->id;
                if (click == 1) {
                    galleryAct(k->id);
                    return;
                }
            }
        }
    }
    if (sGv == GV_EXHIBIT) {
        if (p & (PAD_BUTTON_B | PAD_BUTTON_START)) {
            galleryAct(KEY_BACK);
        } else if (p & (PAD_BUTTON_LEFT | PAD_TRIGGER_L)) {
            galleryAct(KEY_PREV);
        } else if (p & (PAD_BUTTON_RIGHT | PAD_TRIGGER_R)) {
            galleryAct(KEY_NEXT);
        } else if (p & (PAD_BUTTON_X | PAD_BUTTON_A)) {
            galleryAct(KEY_POSE);
        } else if (p & PAD_BUTTON_DOWN) {
            galleryAct(KEY_PAGE_DOWN);
        } else if (p & PAD_BUTTON_UP) {
            galleryAct(KEY_PAGE_UP);
        }
    } else if (sGv == GV_ART) {
        if (p & (PAD_BUTTON_B | PAD_BUTTON_START)) {
            galleryAct(KEY_BACK);
        } else if (p & (PAD_BUTTON_LEFT | PAD_TRIGGER_L | PAD_BUTTON_UP)) {
            galleryAct(KEY_PREV);
        } else if (p & (PAD_BUTTON_RIGHT | PAD_TRIGGER_R | PAD_BUTTON_DOWN)) {
            galleryAct(KEY_NEXT);
        }
    } else if (sGv == GV_WALL) {
        const int count = wallCount();
        if (p & (PAD_BUTTON_B | PAD_BUTTON_START)) {
            galleryAct(KEY_BACK);
        } else if (p & (PAD_BUTTON_Y | PAD_BUTTON_X)) {
            galleryAct(KEY_TAB);
        } else if (p & PAD_BUTTON_A) {
            galleryAct(KEY_OPEN);
        } else if (count > 0 && (p & (PAD_BUTTON_UP | PAD_BUTTON_DOWN | PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT |
                                      PAD_TRIGGER_L | PAD_TRIGGER_R))) {
            const int step = (p & PAD_BUTTON_UP) ? -1 : (p & PAD_BUTTON_DOWN) ? 1
                             : (p & (PAD_BUTTON_LEFT | PAD_TRIGGER_L)) ? -WALL_ROWS : WALL_ROWS;
            int sel = sWallSel + step;
            sel = sel < 0 ? (step == -1 ? count - 1 : 0) : sel >= count ? (step == 1 ? 0 : count - 1) : sel;
            if (sel != sWallSel) {
                sWallSel = sel;
                portUiSfx(PORT_UI_SFX_MOVE);
            }
        }
    }
}

/* the frame: the views' input, the counts' notice as the room comes up, the test asks; drawn on the 2D */
static int sRoomFrames;
static int sTestKey; /* the test's exhibit view keyed Mario off */

static void galleryFrame(void) {
    if (!sLabGallery) {
        return;
    }
    sRoomFrames++;
    if (sGv == GV_OFF && __atomic_load_n(&sGvAsk, __ATOMIC_SEQ_CST) && !seqCheckSeq() &&
        marioStGetSystemLevel() == 0 && marioChkKey()) {
        __atomic_store_n(&sGvAsk, 0, __ATOMIC_SEQ_CST);
        evtEntry((EvtWord*)trophy_wall_case, 0, 0);
    }
    {
        static int sTested;
        const char* test = getenv("TTYD_TROPHY_GALLERY_TEST");
        if (test != NULL && !sTested && sRoomFrames == 150 && sGv == GV_OFF) {
            sTested = 1;
            if (strncmp(test, "exhibit", 7) == 0) {
                int n = test[7] == ':' ? atoi(test + 8) : 0, i;
                for (i = 0; i < sExCount; i++) {
                    if (sEx[i].earned && n-- <= 0) {
                        break;
                    }
                }
                if (i < sExCount) {
                    marioKeyOff();
                    sTestKey = 1;
                    sGvFromWall = 0;
                    viewOpen(GV_EXHIBIT, i);
                }
            } else {
                evtEntry((EvtWord*)trophy_wall_case, 0, 0);
            }
            printf("[trophy-gallery] test: %s\n", test);
            fflush(stdout);
        }
    }
    if (sGv == GV_WALL && sWallTab == 2 && !artTab()) {
        sWallTab = 0; /* (the art switched off or the remake unlinked while the page was up) */
        sWallSel = sWallTop = 0;
    }
    {
        /* tests: $TTYD_ART_GALLERY_TEST=<piece>[:all] opens that piece once the wall is up and the pieces found */
        static int sArtTested;
        const char* test = getenv("TTYD_ART_GALLERY_TEST");
        if (test != NULL && !sArtTested && sGv == GV_WALL && sGvAge > 30 && artTab()) {
            const int n = atoi(test);
            sArtTested = 1;
            sWallTab = 2;
            sWallSel = n >= 0 && n < artCount() ? n : 0;
            sWallTop = 0;
            printf("[art] test: %d pieces, %d open\n", artCount(), artOpened());
            fflush(stdout);
            if (portArtGalleryOpen(sWallSel, artCount(), NULL)) {
                artOpen(sWallSel);
            }
        }
    }
    if (sGv != GV_OFF) {
        sGvAge++;
        galleryInput();
        if (sGv == GV_OFF && sTestKey) {
            sTestKey = 0;
            marioKeyOn(); /* (the test's own key-off) */
        }
    } else if (sRoomFrames > 20 && sRoomFrames < 260) {
        /* the counts, for a few seconds as the room comes up */
        int i, count = 0, earned = 0, stars = 0, bosses = 0;
        for (i = 0; i < portAchievementCount(); i++) {
            count += portAchievementHidden(i) ? 0 : 1;
            earned += !portAchievementHidden(i) && portAchievementEarned(i) != NULL ? 1 : 0;
        }
        for (i = 0; i < 7; i++) {
            stars += (sStars >> i) & 1;
        }
        bosses = sCutCount;
        portUiPostNotice("trophy-gallery-counts", PORT_UI_AT_TOP, 0,
                         portUiGameFormat("Crystal Stars %d of 7 - Bosses %d of %d - Plaques %d of %d", stars,
                                          bosses, CUTOUTS, earned, count));
    }
    dispEntry(CAMERA_2D, 0.0f, 2, galleryDisp, NULL);
}

/* the room left (a map change, a file loaded): the views down, nothing held */
static void galleryLeft(void) {
    if (sGv != GV_OFF) {
        printf("[trophy-gallery] closed: out of the room\n");
        fflush(stdout);
    }
    if (sGv != GV_OFF || sWallTab == 2) {
        portArtGalleryRelease();
    }
    sGv = GV_OFF;
    sGvCam = 0;
    sRoomFrames = 0;
    sLabGallery = 0;
}

int portTrophyGalleryUp(void) {
    return sGv != GV_OFF;
}

int portTrophyGalleryOn(void) {
    return portTrophyRoomHere() && sLabGallery;
}

int portTrophyGalleryAsk(const char** why) {
    if (!portTrophyGalleryOn()) {
        *why = "Mario is not in the trophy room.";
        return 0;
    }
    __atomic_store_n(&sGvAsk, 1, __ATOMIC_SEQ_CST);
    return 1;
}

/* --- the game's frame ------------------------------------------------------- */

int portTrophyRoomHere(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, TROPHY_MAP) == 0;
}

int portTrophyRoomFull(void) {
    return portTrophyRoomHere() && sStars == 0x7F && sCutCount == CUTOUTS;
}

int portTrophyRoomOnPedestal(void) {
    return portTrophyRoomHere() && sOnPedestal;
}

/* The room's two camera-side columns (tik_05's display objects, by name: the left one whole, the right one's
 * standing parts; its fallen pieces further in stay) and their middles (x, z). The field camera follows Mario
 * from the front of the room, so walking to either side put a column straight between it and him, filling the
 * picture. Each goes, as the walls of the game's houses do, only while it really stands between the camera and
 * Mario or his partner (seen from above: within its own half-width, ~30, and theirs, ~20, of the line from the
 * camera to them), and comes back as they walk out from behind it. It goes all the way (alpha 0: not drawn): a
 * column left half see-through cut the cut-outs behind it along its edge, and one faded from 220 away was half
 * see-through for the whole walk past it. (The story never brings the camera there: its scenes hold it.) */
static const struct {
    const char* name;
    float x, z;
} kNearColumns[] = {
    {"hasira_06", -270.0f, 430.0f},
    {"group4", 270.0f, 430.0f},
    {"group5", 270.0f, 430.0f},
};
#define NEAR_COLUMNS (int)(sizeof(kNearColumns) / sizeof(kNearColumns[0]))
/* (r40: the road keeps the camera at z ~617, ~190 short of the columns: never inside one, but a column that
   close fills a third of the picture, and its fade, lagging the line by ~20 frames, swept a see-through band
   across the party. Gone a little earlier now (70, the column's half-width and Mario's with room), back at 90,
   and quicker: 32 a frame, 8 frames end to end) */
#define NEAR_IN 70.0f    /* the line within this much of its middle: in the way, gone */
#define NEAR_CLEAR 90.0f /* this much or more: whole (between: part-way, a short band) */
#define NEAR_STEP 32     /* alpha a frame */
#define CAM_TAN_HALF_V 0.2217f /* tan(12.5 degrees): the 3D camera's fovY 25 */

static int sNearFresh = 1; /* out of the room since: the next visit's columns start whole */

/* how much a column at (x, z) stands in the way of the camera's line to (tx, tz): 255 not at all, 0 fully */
static int nearColumnWant(const CameraEntry* cam, float x, float z, float tx, float tz) {
    const float cx = cam->cameraPos.x, cz = cam->cameraPos.z;
    const float dx = tx - cx, dz = tz - cz;
    const float len2 = dx * dx + dz * dz;
    const float t = len2 > 1.0f ? ((x - cx) * dx + (z - cz) * dz) / len2 : -1.0f;
    float px, pz, d;
    if (!(t > 0.0f && t < 1.0f)) {
        return 255; /* (not between the camera and them) */
    }
    px = cx + dx * t - x;
    pz = cz + dz * t - z;
    d = sqrtf(px * px + pz * pz);
    return d <= NEAR_IN ? 0 : d >= NEAR_CLEAR ? 255 : (int)(255.0f * (d - NEAR_IN) / (NEAR_CLEAR - NEAR_IN));
}

static void nearColumnsFade(void) {
    static int sAlpha[NEAR_COLUMNS];
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    MarioWork* mp = marioGetPtr();
    const PartyEntry* party = partyGetPtr(marioGetPartyId());
    int i, fresh = 0;
    if (sNearFresh) {
        sNearFresh = 0;
        fresh = 1; /* (the visit's first frame: each column as it should be, no fade under the room's own) */
    }
    if (cam == NULL || mp == NULL) {
        return;
    }
    for (i = 0; i < NEAR_COLUMNS; i++) {
        int want = nearColumnWant(cam, kNearColumns[i].x, kNearColumns[i].z, mp->position.x, mp->position.z);
        if (party != NULL) {
            const int forParty =
                nearColumnWant(cam, kNearColumns[i].x, kNearColumns[i].z, party->position.x, party->position.z);
            want = forParty < want ? forParty : want;
        }
        {
            /* a front column in the picture at all: ~190 in front of the camera it fills a third of a wide one
               (r44 at 21:9: the room opened with one, opaque, over the middle right). Gone while any of it is in
               the frame (the half-frame's width at its depth, and its own half-width), whole again 30 past */
            const float depth = cam->cameraPos.z - kNearColumns[i].z;
            const float seen = (depth > 0.0f ? depth : 0.0f) * portWidescreenAspect() * CAM_TAN_HALF_V + 40.0f;
            const float off = fabsf(cam->cameraPos.x - kNearColumns[i].x);
            const int inView = off <= seen ? 0 : off >= seen + 30.0f ? 255 : (int)(255.0f * (off - seen) / 30.0f);
            want = inView < want ? inView : want;
        }
        /* eased, about an eighth of a second end to end */
        if (fresh) {
            sAlpha[i] = want;
        }
        sAlpha[i] = want > sAlpha[i] ? (sAlpha[i] + NEAR_STEP < want ? sAlpha[i] + NEAR_STEP : want)
                                     : (sAlpha[i] - NEAR_STEP > want ? sAlpha[i] - NEAR_STEP : want);
        mapGrpSetColor(kNearColumns[i].name, (GXColor){255, 255, 255, (u8)sAlpha[i]});
    }
}

/* The camera kept out of the two front columns (tik_05's road follows Mario along the front of the room, and on
 * the way in from the west ledge it swung through hasira_06: the picture from inside a column, r31's mm_trophy).
 * The camera's own callback (cam3dMain: the road, worked out afresh every frame) runs first; then, in tik_t0 only,
 * a camera closer than CAM_CLEAR to a front column's middle (seen from above) is moved straight out from it to
 * CAM_CLEAR, its look-at point kept: no jump (a circle's edge), nothing kept from frame to frame. Logged as it
 * starts and ends, and the camera every 30 frames of a visit's first 600 (where the road puts it, for the clip's
 * judge). */
#define CAM_CLEAR 90.0f /* a column's half-width (~33) and the near plane's room round it */

/* A wider frame kept inside the room's walls: the road takes the camera to x -504 at the west ledge, where the
 * void past the wall starts right at the 4:3 picture's edge (r42 at 16:9: its left ~15% black on the way in, and
 * the same on the right by the east way; the room is symmetric about x 0). The wider frame's extra half-width
 * (tan of its half-angle past where the void's edge is seen, at its depth) is taken off the camera's reach on
 * each side. r44: 16:9 and 21:9 clean at depth 1.4; 4:3 still showed a 20-24 px strip of 640 at the left (the
 * void's edge is inside even the 4:3 picture at -504: tan ~0.274 where 4:3's half-frame is 0.296), so the edge
 * is measured as a tan (CAM_VOID_TAN, a little inside that), and every aspect, 4:3 included, is kept within it.
 * Camera and look-at move together (the angle kept). */
#define CAM_X_REACH 504.0f   /* the road's own reach, either side */
#define CAM_VOID_DEPTH 1.4f  /* the void's edge, as a multiple of the camera's distance to Mario's row */
#define CAM_VOID_TAN 0.262f  /* the void's edge at x -504, as the tan from the picture's middle (with a margin) */

static CameraCallback sCamOwn; /* the 3D camera's callback before the room's */
static int sCamFrames;         /* frames into this visit */
static int sCamClamped;        /* the last frame's camera was moved */

static float sCamXClamp; /* the last frame's x shift (0: none), for the log */

static void trophyCameraWide(CameraEntry* camera) {
    const float aspect = portWidescreenAspect(); /* (4:3 when not wide) */
    const float half = aspect * CAM_TAN_HALF_V;
    const float extra = half > CAM_VOID_TAN ? half - CAM_VOID_TAN : 0.0f;
    const float depth = fabsf(camera->cameraPos.z - camera->cameraAt.z) * CAM_VOID_DEPTH;
    const float reach = CAM_X_REACH - extra * depth;
    float dx = 0.0f;
    if (extra <= 0.0f) {
        sCamXClamp = 0.0f;
        return;
    }
    if (reach <= 0.0f) {
        dx = -camera->cameraPos.x; /* (wider than the room: the middle) */
    } else if (camera->cameraPos.x < -reach) {
        dx = -reach - camera->cameraPos.x;
    } else if (camera->cameraPos.x > reach) {
        dx = reach - camera->cameraPos.x;
    }
    camera->cameraPos.x += dx;
    camera->cameraAt.x += dx;
    if ((dx != 0.0f) != (sCamXClamp != 0.0f)) {
        printf("[trophy] camera %s the walls at %.2f:1 (frame %d): reach %.0f, shift %.0f\n",
               dx != 0.0f ? "kept inside" : "free of", aspect, sCamFrames, reach, dx);
        fflush(stdout);
    }
    sCamXClamp = dx;
}

static void trophyCamera(CameraEntry* camera) {
    int i, moved = 0;
    if (sCamOwn != NULL) {
        sCamOwn(camera);
    }
    if (!portTrophyRoomHere()) {
        return;
    }
    trophyCameraWide(camera);
    galleryCamera(camera); /* (an exhibit's view: eased to it, and back) */
    if (sGvCam) {
        return; /* (the views' camera: the columns' push leaves it be) */
    }
    for (i = 0; i < NEAR_COLUMNS; i++) {
        const float dx = camera->cameraPos.x - kNearColumns[i].x, dz = camera->cameraPos.z - kNearColumns[i].z;
        const float d = sqrtf(dx * dx + dz * dz);
        if (d < CAM_CLEAR) {
            const float ux = d > 0.01f ? dx / d : 0.0f, uz = d > 0.01f ? dz / d : 1.0f; /* (dead centre: outwards) */
            camera->cameraPos.x = kNearColumns[i].x + ux * CAM_CLEAR;
            camera->cameraPos.z = kNearColumns[i].z + uz * CAM_CLEAR;
            moved = 1;
        }
    }
    if (moved != sCamClamped) {
        printf("[trophy] camera %s a column at frame %d: %.0f %.0f %.0f\n", moved ? "kept out of" : "clear of",
               sCamFrames, camera->cameraPos.x, camera->cameraPos.y, camera->cameraPos.z);
        fflush(stdout);
        sCamClamped = moved;
    }
}

/* in the room: the room's callback on the 3D camera (and its log); out of it: the game's own back */
static void trophyCameraHook(int here) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    if (cam == NULL) {
        return;
    }
    if (!here) {
        if (cam->callback == trophyCamera) {
            cam->callback = sCamOwn;
        }
        sCamFrames = 0;
        sCamClamped = 0;
        return;
    }
    if (cam->callback != trophyCamera) {
        sCamOwn = cam->callback;
        cam->callback = trophyCamera;
    }
    if (sCamFrames < 600 && sCamFrames % 30 == 0) {
        printf("[trophy] camera at frame %d: %.0f %.0f %.0f, looking at %.0f %.0f %.0f\n", sCamFrames, cam->cameraPos.x,
               cam->cameraPos.y, cam->cameraPos.z, cam->cameraAt.x, cam->cameraAt.y, cam->cameraAt.z);
        fflush(stdout);
    }
    sCamFrames++;
}

int portTrophyRoomVisit(const char** why) {
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle || pouchGetPtr() == NULL) {
        *why = "Visit it from the field, with a file loaded.";
        return 0;
    }
    if (portReplayActive()) { /* (online: from the Start menu's form, every game in the same frame) */
        *why = "Not during a replay.";
        return 0;
    }
    if (portTrophyRoomHere()) {
        *why = "Mario is in the trophy room.";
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

void portTrophyRoomFrame(void) {
    static int sTestAsked;
    int i;
    if (!sTestAsked && seqGetSeq() == SEQ_GAME && getenv("TTYD_TROPHY_TEST") != NULL) {
        /* tests: a visit once a game runs (docs/TECHNICAL.md) */
        const char* why = "";
        sTestAsked = 1;
        if (!portTrophyRoomVisit(&why)) {
            printf("[trophy] test visit refused: %s\n", why);
        }
    }
    backToSpot();
    if (__atomic_load_n(&sVisitAsked, __ATOMIC_SEQ_CST) && seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle &&
        !seqCheckSeq() && marioStGetSystemLevel() == 0) { /* a scene or a menu (the Start menu's form): after it */
        __atomic_store_n(&sVisitAsked, 0, __ATOMIC_SEQ_CST);
        sOnPedestal = 0;
        snprintf(sFromMap, sizeof(sFromMap), "%s", gp->currentMapName);
        sFromPos = marioGetPtr()->position;
        sFromAsked = 1;
        waysBack();
        printf("[trophy] visit from %s\n", gp->currentMapName);
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, TROPHY_MAP, "w_bero");
        return;
    }
    if (!portTrophyRoomHere()) {
        sOnPedestal = 0;
        sNearFresh = 1;
        trophyCameraHook(0);
        /* (the room left: another map. Not the map change into it: the room's own setup, evt_trophy_gallery_setup,
           runs before the game's sequence is back, and a frame then took the gallery's Lab off again, so
           "Plaques and exhibits" was never offered in the room, test infra ti4_trophy_wvs2) */
        if (gp == NULL || strcmp(gp->currentMapName, TROPHY_MAP) != 0) {
            galleryLeft();
        }
        return;
    }
    trophyCameraHook(1);
    nearColumnsFade();
    galleryFrame();
    /* the stars turn on their pedestals, as when the Door opened */
    for (i = 0; i < 7; i++) {
        char name[16];
        EffectEntry* e;
        if (!(sStars & (1 << i))) {
            continue;
        }
        snprintf(name, sizeof(name), "pc_trophy%d", i);
        e = effNameToPtr(name);
        if (e != NULL && e->userdata != NULL) {
            EffStarStoneWork* w = (EffStarStoneWork*)e->userdata;
            w->rotY = w->rotY + 2.0f >= 360.0f ? w->rotY + 2.0f - 360.0f : w->rotY + 2.0f;
        }
    }
}

void portTrophyRoomRegisterMap(void) {
    portModsAddHostMap(TROPHY_MAP, trophy_map_init, "tik_05");
}
