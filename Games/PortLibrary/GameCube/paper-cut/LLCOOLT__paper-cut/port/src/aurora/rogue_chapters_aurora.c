/* The roguelike's chapter areas (R3, docs/ROGUELIKE.md): between blocks of floors the seed picks a short stretch of
 * one chapter's rooms, its enemies in them, and its boss at the end.
 *
 * Each room is a map of the run's own (portModsAddHostMap: the room's files and its area's REL, a script of the
 * run's), as the Paper Tower reads its corridor rooms, so none of the room's own scripts run: no story scene, no
 * NPC, no field enemy of its setup file, no story flag read or set. The ground only, and what the run puts there:
 *   - its ways (BeroEntry), the room's own hit objects: the way in leads back (the room before, or this one again),
 *     every other way on, to the next room or, from the last, the boss's room (the run's own boss map), so no way
 *     leaves the stretch;
 *   - a walking room: the chapter's enemies placed as field enemies (their tribe, their own AI, a battle of the
 *     area's own table), on the line from the way in to the way out; Mario walks across (the rooms are the Paper
 *     Tower's, each walked across with only its ground and no field ability: no hammer, Paper or Tube mode, jump
 *     stand or partner needed);
 *   - a fight room (rooms whose way across needs the story's objects, the Glitz Pit's arena): one of the area's
 *     battles as soon as Mario is in, then the next room.
 * The battles avoid enemies Mario can't hurt with the plain boots and hammer (Clefts, Moon Clefts, Iron Clefts,
 * spiked fliers). The boss's room is the run's boss floor map (rogue_aurora.c's evt_rogue_floor fights its battle and
 * the draft follows, as on a boss floor).
 *
 * The stretch for a floor comes from the run's seed and the floor (its own draws: the rest of the plan is the same as
 * without areas), from the chapters that suit the depth. Test: $TTYD_ROGUE_AREA=<chapter 1-8>[,<which>] makes the
 * run's first floor that chapter's stretch. */
#include "rogue_internal.h"
#include "port/date_seed.h"
#include "port/mods.h"
#include "port/statesync.h"
#include "data/npc_data.h"
#include "driver/animdrv.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_bero.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "npc_event.h"
#include "pmario_sound.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- the stretches --- */

#define FOES 2
#define WAYS 4
#define FIGHTS 3
#define ROOMS 4

/* a field enemy: its tribe by model and first pose (npcTribe's last such: the enemy's, not an NPC's), its AI by
   its init script (npc_ai_type_table), its battle (the area's btlsetup table) */
typedef struct AreaFoe {
    const char* model;
    const char* pose;
    const EvtWord* ai;
    short battle;
} AreaFoe;

typedef struct AreaRoom {
    const char* map;   /* the run's (its area's three letters first) */
    const char* files; /* the room whose ground it reads */
    const char* in;    /* the way Mario comes in by */
    const char* out;   /* the way he leaves by (a fight room: the way the room after it leads back to) */
    const char* ways[WAYS]; /* every way of the room (in and out among them) */
    const char* bgm;
    AreaFoe foes[FOES];     /* a walking room's */
    short fights[FIGHTS];   /* a fight room's battles, one by the seed (0 after the last) */
} AreaRoom;

typedef struct AreaStretch {
    int chapter;
    const char* name; /* the log's */
    int lowest;       /* the shallowest depth it comes at (the Pit's set, 0-9) */
    int highest;      /* the deepest */
    AreaRoom rooms[ROOMS];
    const char* bossMap; /* rogue_aurora.c's kBosses: the boss's map and battle */
    int bossBattle;
    const char* bossName;
} AreaStretch;

#define W2(a, b) {a, b, NULL, NULL}
#define NOFOE {NULL, NULL, NULL, 0}

static const AreaStretch kStretches[] = {
    /* chapter 1: Petal Meadows, west from the castle road (Goombas, Koopas), then the Gold Fuzzy */
    {1, "Petal Meadows", 0, 3,
     {{"hei_c0", "hei_05", "e_bero", "w_bero", W2("w_bero", "e_bero"), "BGM_STG1_HEI1",
       {{"c_nokoteki", "NKT_S_1", nokonoko_init_event, 12}, {"c_kuribo", "TGK_S_1", kuriboo_init_event, 25}}, {0}},
      {"hei_c1", "hei_04", "e_bero", "w_bero", W2("w_bero", "e_bero"), "BGM_STG1_HEI1",
       {{"c_kuribo", "PTK_S_1", patakuri_init_event, 9}, {"c_nokoteki", "NKT_S_1", nokonoko_init_event, 10}}, {0}},
      {"hei_c2", "hei_03", "e_bero", "w_bero", W2("w_bero", "e_bero"), "BGM_STG1_HEI1",
       {{"c_kuribo", "KUR_S_1", kuriboo_init_event, 24}, {"c_nokoteki", "NKT_S_1", nokonoko_init_event, 6}}, {0}}},
     "hei_g0", 19, "Gold Fuzzy"},
    /* chapter 1: Hooktail Castle (Paratroopas, Dull Bones), then Hooktail */
    {1, "Hooktail Castle", 1, 4,
     {{"gon_c0", "gon_02", "w_bero", "e_bero", {"w_bero", "e_bero", "w_bero2", NULL}, "BGM_STG1_GON1",
       {NOFOE, NOFOE}, {4, 5, 3}},
      {"gon_c1", "gon_03", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG1_GON1",
       {{"c_karon_g_h", "KRN_S_1", honenoko2_init_event, 8}, {"c_karon_g_h", "KRN_S_1", honenoko2_init_event, 7}},
       {0}}},
     "gon_g0", 20, "Hooktail"},
    /* chapter 2: Boggly Woods (Dark Puffs, Pale Piranhas), then the Shadow Sirens */
    {2, "Boggly Woods", 2, 5,
     {{"win_c0", "win_00", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG2_WIN1",
       {{"c_kmoon_wb", "S_1", dokugassun_init_event, 1}, {"c_pakflwr_t", "PKF_S_1", pakkun_init_event, 7}}, {0}},
      {"win_c1", "win_04", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG2_WIN1",
       {{"c_pakflwr_t", "PKF_S_1", pakkun_init_event, 7}, {"c_kmoon_wb", "S_1", dokugassun_init_event, 1}}, {0}}},
     "win_g0", 4, "the Shadow Sirens"},
    /* chapter 2: the Great Tree (X-Nauts, Pale Piranhas), then Magnus von Grapple */
    {2, "the Great Tree", 3, 6,
     {{"mri_c0", "mri_08", "e_bero", "w_bero", W2("e_bero", "w_bero"), "BGM_STG2_MRI1",
       {{"c_zako_n", "Z_1", kuriboo_init_event, 4}, {"c_zako_n", "Z_1", kuriboo_init_event, 6}}, {0}},
      {"mri_c1", "mri_11", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG2_MRI1",
       {{"c_pakflwr_t", "PKF_S_1", pakkun_init_event, 9}, {"c_zako_n", "Z_1", kuriboo_init_event, 5}}, {0}}},
     "mri_g0", 20, "Magnus von Grapple"},
    /* chapter 3: the Glitz Pit, two league matches in the arena, then Macho Grubba */
    {3, "the Glitz Pit", 4, 7,
     {{"tou_c0", "tou_03", "w_bero", "e_bero", {"w_bero", "e_bero", "s_bero_1", "s_bero_2"}, "BGM_STG3_TOU2",
       {NOFOE, NOFOE}, {2, 3, 4}},
      {"tou_c1", "tou_03", "e_bero", "w_bero", {"w_bero", "e_bero", "s_bero_1", "s_bero_2"}, "BGM_STG3_TOU2",
       {NOFOE, NOFOE}, {6, 8, 9}}},
     "tou_g0", 23, "Macho Grubba"},
    /* chapter 4: Twilight Trail (Hyper Goombas), the Creepy Steeple's hall (Boos, Buzzy Beetles), then Doopliss */
    {4, "Twilight Trail", 4, 7,
     {{"gra_c0", "gra_00", "w_bero", "e_bero", W2("e_bero", "w_bero"), "BGM_STG4_GRA1",
       {{"c_kuribo_h", "KUR_S_1", kuriboo_init_event, 4}, {"c_kuribo_h", "PTK_S_1", patakuri_init_event, 5}}, {0}},
      {"jin_c0", "jin_00", "w_bero", "n_bero_1", {"w_bero", "n_bero_1", "s_bero", "e_bero_1"}, "BGM_STG4_JIN1",
       {NOFOE, NOFOE}, {8, 10, 19}}},
     "jin_g0", 5, "Doopliss"},
    /* chapter 5: Pirate's Grotto's mouth and Keelhaul Key's jungle (Parabuzzies, Bulky Bob-ombs, Fuzzies, Putrid
       Piranhas), then Cortez */
    {5, "Keelhaul Key", 5, 8,
     {{"dou_c0", "dou_00", "e_bero", "w_bero", W2("w_bero", "e_bero"), "BGM_STG5_DOU1",
       {{"c_met", "PMT_S_1", patamet_init_event, 11}, {"c_heavy", "S_1", hbom_init_event, 8}}, {0}},
      {"muj_c0", "muj_05", "e_bero", "w_bero", W2("w_bero", "e_bero"), "BGM_STG5_MUJ1",
       {{"c_chorobon_g", "CBN_S_1", chorobon_init_event, 9}, {"c_chorobon_f", "CBN_S_1", chorobon_init_event, 10}},
       {0}},
      {"muj_c1", "muj_03", "e_bero", "w_bero", W2("w_bero", "e_bero"), "BGM_STG5_MUJ1",
       {{"c_pakflwr_p", "PKF_S_1", pakkun_init_event, 12}, {"c_chorobon_g", "CBN_S_1", chorobon_init_event, 11}},
       {0}}},
     "muj_g0", 4, "Cortez"},
    /* chapter 6: Riverside Station (Ruff Puffs, Poison Pokeys), then Smorg */
    {6, "Riverside Station", 6, 9,
     {{"eki_c0", "eki_02", "s_bero", "s_bero", {"s_bero", NULL, NULL, NULL}, "BGM_STG6_HOM1", {NOFOE, NOFOE},
       {5, 6, 0}},
      {"eki_c1", "eki_03", "w_bero_1", "w_bero_2", {"w_bero_1", "w_bero_2", NULL, NULL}, "BGM_STG6_HOM1",
       {NOFOE, NOFOE}, {8, 9, 10}}},
     "rsh_g0", 1, "Smorg"},
    /* chapter 7: the Moon, then the X-Naut Fortress (Elite X-Nauts, X-Nauts), then Magnus von Grapple 2.0 */
    {7, "the X-Naut Fortress", 7, 9,
     {{"moo_c0", "moo_01", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG7_MON1", {NOFOE, NOFOE}, {0}},
      {"aji_c0", "aji_00", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG7_DUN1",
       {{"c_zako_e", "Z_1", kuriboo_init_event, 6}, {"c_zako_n", "Z_1", kuriboo_init_event, 8}}, {0}},
      {"aji_c1", "aji_16", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG7_DUN1",
       {{"c_zako_n", "Z_1", kuriboo_init_event, 9}, {"c_zako_e", "Z_1", kuriboo_init_event, 7}}, {0}}},
     "aji_g0", 5, "Magnus von Grapple 2.0"},
    /* chapter 8: the Palace of Shadow (Dry Bones, Swoopulas, Phantom Embers), then Gloomtail */
    {8, "the Palace of Shadow", 8, 9,
     {{"las_c0", "las_00", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG8_LST1",
       {{"c_karon_h", "KRN_S_1", karon_init_event, 21}, {"c_karon_h", "KRN_S_1", karon_init_event, 24}}, {0}},
      {"las_c1", "las_01", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG8_LST1",
       {{"c_cyuru", "CYU_S_1", basabasa2_init_event, 18}, {"c_karon_h", "KRN_S_1", karon_init_event, 23}}, {0}},
      {"las_c2", "las_04", "w_bero", "e_bero", W2("w_bero", "e_bero"), "BGM_STG8_LST1",
       {{"c_phantom", "S_1", bubble_init_event, 31}, {"c_phantom", "S_1", bubble_init_event, 34}}, {0}}},
     "las_g0", 14, "Gloomtail"},
};
#define STRETCHES ((int)(sizeof(kStretches) / sizeof(kStretches[0])))

static int roomCount(const AreaStretch* s) {
    int n = 0;
    while (n < ROOMS && s->rooms[n].map != NULL) {
        n++;
    }
    return n;
}

static int fightRoom(const AreaRoom* r) {
    return r->foes[0].model == NULL && r->fights[0] > 0;
}

/* --- the plan --- */

static signed char sAreaOf[ROGUE_MAX_FLOORS + 1]; /* the stretch of each floor, -1 none */
static int sForced = -1;                          /* tests: $TTYD_ROGUE_AREA's stretch on floor 1 */

static void readForced(void) {
    static int sRead;
    const char* e;
    int chapter = 0, which = 0, i;
    if (sRead) {
        return;
    }
    sRead = 1;
    e = getenv("TTYD_ROGUE_AREA");
    if (e == NULL || *e == '\0' || sscanf(e, "%d,%d", &chapter, &which) < 1) {
        return;
    }
    for (i = 0; i < STRETCHES; i++) {
        if (kStretches[i].chapter == chapter && which-- == 0) {
            sForced = i;
            return;
        }
    }
    printf("[rogue] TTYD_ROGUE_AREA=%s: no such chapter area\n", e);
    fflush(stdout);
}

int rogueAreaPlan(unsigned seed, int f, int floors, int kind, int depth, const char** map, int* battle,
                  const char** name) {
    PortSeedRand r;
    int i, n = 0, k, pick = -1;
    readForced();
    if (f == 1) {
        memset(sAreaOf, -1, sizeof(sAreaOf));
    }
    if (f < 1 || f > ROGUE_MAX_FLOORS) {
        return 0;
    }
    if (f == 1 && sForced >= 0) {
        pick = sForced;
    } else if (kind == ROGUE_BATTLE && f % 10 == 5 && f < floors) {
        /* (a block's middle: the Pit's floors before it, a rest and a boss after it) */
        for (i = 0; i < STRETCHES; i++) {
            n += depth >= kStretches[i].lowest && depth <= kStretches[i].highest;
        }
        if (n == 0) {
            return 0;
        }
        portSeedRandInit(&r, seed * 2654435761u + 0x52330000u + (unsigned)f);
        k = (int)portSeedRandNext(&r, (unsigned)n);
        for (i = 0; i < STRETCHES; i++) {
            if (depth >= kStretches[i].lowest && depth <= kStretches[i].highest && k-- == 0) {
                pick = i;
                break;
            }
        }
    }
    if (pick < 0) {
        return 0;
    }
    sAreaOf[f] = (signed char)pick;
    *map = kStretches[pick].rooms[0].map;
    *battle = kStretches[pick].bossBattle;
    *name = kStretches[pick].name;
    printf("[rogue] area on floor %d: chapter %d, %s (%d rooms, then %s)\n", f, kStretches[pick].chapter,
           kStretches[pick].name, roomCount(&kStretches[pick]), kStretches[pick].bossName);
    fflush(stdout);
    return 1;
}

static const AreaStretch* stretchOf(int floor) {
    if (floor < 1 || floor > ROGUE_MAX_FLOORS || sAreaOf[floor] < 0) {
        return NULL;
    }
    return &kStretches[(int)sAreaOf[floor]];
}

const char* rogueAreaEnter(int floor, const char** bero) {
    const AreaStretch* s = stretchOf(floor);
    if (s == NULL) {
        *bero = NULL;
        return NULL;
    }
    *bero = s->rooms[0].in;
    return s->rooms[0].map;
}

const char* rogueAreaBossMap(int floor) {
    const AreaStretch* s = stretchOf(floor);
    return s != NULL ? s->bossMap : NULL;
}

int rogueAreaMap(const char* map) {
    int i, j;
    for (i = 0; i < STRETCHES; i++) {
        for (j = 0; j < ROOMS && kStretches[i].rooms[j].map != NULL; j++) {
            if (strcmp(map, kStretches[i].rooms[j].map) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* --- the rooms --- */

USER_FUNC(evt_rogue_area_room);
USER_FUNC(evt_rogue_area_setup);
USER_FUNC(evt_rogue_area_ready);
USER_FUNC(evt_rogue_area_music);
USER_FUNC(evt_rogue_area_fight);
USER_FUNC(evt_rogue_area_fight_end);

#define FOE_NAME "rogue_area_foe"

/* (an online co-op guest, -2: only the stand-in, hidden, which the host's shared battle's invitation names; the host
   runs the fight and moves on, and the guest's game follows it there) */
static EVT_BEGIN(rogue_area_fight_evt)
    CALL(evt_rogue_area_fight, LW(0))
    IF_INT_EQUAL(LW(0), -1)
        RETURN
    END_IF
    CALL(evt_npc_entry, STRING(FOE_NAME), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING(FOE_NAME), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING(FOE_NAME), 0, -1000, 0)
    IF_INT_EQUAL(LW(0), -2)
        RETURN
    END_IF
    CALL(evt_rogue_area_ready)
    CALL(evt_npc_set_battle_info, STRING(FOE_NAME), LW(0))
    CALL(evt_npc_battle_start, STRING(FOE_NAME))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(1))
    CALL(evt_rogue_area_fight_end, LW(1))
    RETURN
EVT_END()

static EVT_BEGIN(rogue_area_init)
    CALL(evt_rogue_area_room, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_bero_get_info)
    CALL_CHILD(evt_bero_info_run)
    CALL(evt_rogue_area_setup, LW(1), LW(2))
    CALL(evt_rogue_area_music, LW(2)) /* (evt_snd_bgmon takes its name as written, not a variable's) */
    IF_INT_EQUAL(LW(1), 1)
        SPAWN_EVENT(rogue_area_fight_evt)
    ELSE
        CALL(evt_npc_change_fbat_mode, 1)
    END_IF
    RETURN
EVT_END()

static BeroEntry sBeros[WAYS + 1];

static void beroSet(BeroEntry* b, const char* hit, const char* map, const char* bero) {
    memset(b, 0, sizeof(*b));
    b->hitName = hit;
    b->directionId = BERO_DIR_AUTO;
    b->centerPosition = BERO_POS_AUTO;
    b->length = -1;
    b->caseType = -1;
    b->nextMapName = map;
    b->nextBeroName = bero;
    b->enterAnimeType = 1;
    b->exitAnimeType = 1;
}

/* an online co-op guest following the host's run (rogue_net_aurora.c): it plans nothing, so its room is found by the
   map's name alone (each room's map is one stretch's own) */
static int coopGuest(void) {
    return !portRogueActive() && portRogueNetFollowing() && portStateSyncCoopGuest();
}

/* the floor's stretch and the room this map is of it (NULL: not a room of the run's area now) */
static const AreaStretch* roomHere(int* room) {
    const AreaStretch* s;
    int i, j;
    if (gp != NULL && coopGuest()) {
        for (i = 0; i < STRETCHES; i++) {
            for (j = 0; j < ROOMS && kStretches[i].rooms[j].map != NULL; j++) {
                if (strcmp(gp->currentMapName, kStretches[i].rooms[j].map) == 0) {
                    *room = j;
                    return &kStretches[i];
                }
            }
        }
        return NULL;
    }
    if (!portRogueActive() || portRogueFloorKind() != ROGUE_AREA || gp == NULL ||
        (s = stretchOf(portRogueFloor())) == NULL) {
        return NULL;
    }
    for (i = 0; i < ROOMS && s->rooms[i].map != NULL; i++) {
        if (strcmp(gp->currentMapName, s->rooms[i].map) == 0) {
            *room = i;
            return s;
        }
    }
    return NULL;
}

/* out: the room's ways (0: not a room of the run's area now) */
USER_FUNC(evt_rogue_area_room) {
    int room = 0, n, i, k = 0;
    const AreaStretch* s = roomHere(&room);
    const AreaRoom* r;
    (void)isFirstCall;
    if (s == NULL) {
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    n = roomCount(s);
    r = &s->rooms[room];
    memset(sBeros, 0, sizeof(sBeros));
    for (i = 0; i < WAYS && r->ways[i] != NULL; i++) {
        if (strcmp(r->ways[i], r->in) == 0) {
            /* the way in: back to the room before (by its way out), or this one again */
            const AreaRoom* back = room > 0 ? &s->rooms[room - 1] : r;
            beroSet(&sBeros[k++], r->ways[i], back->map, room > 0 ? back->out : r->in);
        } else if (room + 1 < n) {
            beroSet(&sBeros[k++], r->ways[i], s->rooms[room + 1].map, s->rooms[room + 1].in);
        } else {
            beroSet(&sBeros[k++], r->ways[i], s->bossMap, ""); /* (the boss floor's map, as the run goes there) */
        }
    }
    printf("[rogue] area room %d of %d: %s (%s), in by %s, %s%s\n", room + 1, n, r->map, r->files,
           gp->beroEnterName[0] ? gp->beroEnterName : "-", fightRoom(r) ? "a fight" : "walk across",
           coopGuest() ? " (following the host's run)" : "");
    fflush(stdout);
    evtSetValue(event, event->args[0], (EvtWord)sBeros);
    return EVT_RETURN_DONE;
}

/* the tribe of a model and first pose: npcTribe's last (the enemies' come after the NPCs of the same model) */
static NpcTribeInfo* tribeOf(const char* model, const char* pose) {
    NpcTribeInfo *t, *found = NULL;
    for (t = npcTribe; t->nameJp != NULL; t++) {
        if (t->modelName != NULL && strcmp(t->modelName, model) == 0 && t->initialAnim != NULL &&
            strcmp(t->initialAnim, pose) == 0) {
            found = t;
        }
    }
    return found;
}

static NpcAiInfo* aiOf(const EvtWord* init) {
    NpcAiInfo* ai;
    for (ai = npc_ai_type_table; ai->description != NULL; ai++) {
        if (ai->initEvent == init) {
            return ai;
        }
    }
    return NULL;
}

/* a field enemy as a setup file's is made (src/database.c's setupDataBase), at pos */
static void placeFoe(int i, const AreaFoe* f, NpcTribeInfo* tribe, NpcAiInfo* ai, const Vec* pos, float dir) {
    char name[16];
    NpcEntry* npc;
    snprintf(name, sizeof(name), "rogue_area_%d", i);
    npcEntry(name, tribe->modelName);
    if ((npc = npcNameToPtr_NoAssert(name)) == NULL) {
        return;
    }
    npc->setupIndex = (u8)i;
    npc->position = *pos;
    npc->direction = dir;
    npc->tribe = tribe;
    npc->width = tribe->width;
    npc->height = tribe->height;
    npc->flags &= ~NPC_FLAG_ACTIVE;
    npc->flags |= ai->flags;
    npc->initEvent = ai->initEvent;
    npc->moveEvent = ai->moveEvent;
    npc->deadEvent = ai->deadEvent;
    npc->findEvent = ai->findEvent;
    npc->lostEvent = ai->lostEvent;
    npc->returnEvent = ai->returnEvent;
    npc->blowEvent = ai->blowEvent;
    npc->territoryType = NPC_TERRITORY_TYPE_SQUARE;
    npc->territoryBase = *pos;
    npc->territoryLoiter = (Vec){80.0f, 50.0f, 80.0f};
    npc->territoryHoming = (Vec){250.0f, 100.0f, 250.0f};
    npc->searchRange = 200.0f;
    npc->searchAngle = 300.0f;
    npc->homingRange = 1000.0f;
    npc->homingAngle = 360.0f;
    npc->footstepSfxA = tribe->footstepSfxA;
    npc->footstepSfxB = tribe->footstepSfxB;
    npc->jumpSfx = tribe->jumpSfx;
    npc->landSfx = tribe->landSfx;
    npc->footstepStride = tribe->footstepStride;
    npc->footstepToggle = 1;
    npc->footstepAccum = 0.0f;
    npcSetBattleInfo(npc, f->battle);
    if (tribe->stayAnim) {
        strcpy(npc->stayAnim, tribe->stayAnim);
    }
    if (tribe->talkAnim) {
        strcpy(npc->talkAnim, tribe->talkAnim);
    }
    if (tribe->initialAnim) {
        strcpy(npc->currentAnim, tribe->initialAnim);
        animPoseSetAnim(npc->poseId, npc->currentAnim, 1);
    }
    printf("[rogue] area enemy %d: %s, battle %d, at %.0f %.0f %.0f\n", i, tribe->modelName, f->battle, pos->x, pos->y,
           pos->z);
    fflush(stdout);
}

/* the room's field enemies, on the way across (blocks until their models are in); out: 1 a fight room, the music */
USER_FUNC(evt_rogue_area_setup) {
    int room = 0, i, n = 0, loading = 0;
    const AreaStretch* s = roomHere(&room);
    const AreaRoom* r;
    NpcTribeInfo* tribes[FOES];
    NpcAiInfo* ais[FOES];
    Vec from, to;
    (void)isFirstCall;
    if (s == NULL) {
        evtSetValue(event, event->args[0], 0);
        evtSetValue(event, event->args[1], (EvtWord) "BGM_STG0_100DN1");
        return EVT_RETURN_DONE;
    }
    r = &s->rooms[room];
    evtSetValue(event, event->args[0], fightRoom(r));
    evtSetValue(event, event->args[1], (EvtWord)r->bgm);
    for (i = 0; i < FOES; i++) {
        tribes[i] = NULL;
        ais[i] = NULL;
        if (r->foes[i].model == NULL) {
            continue;
        }
        tribes[i] = tribeOf(r->foes[i].model, r->foes[i].pose);
        ais[i] = aiOf(r->foes[i].ai);
        if (tribes[i] == NULL || ais[i] == NULL) {
            printf("[rogue] area enemy %d: %s %s has no %s, left out\n", i, r->foes[i].model, r->foes[i].pose,
                   tribes[i] == NULL ? "tribe" : "AI");
            fflush(stdout);
            tribes[i] = NULL;
            continue;
        }
        n++;
        if (!animGroupBaseAsync(tribes[i]->modelName, gp->inBattle != 0, NULL)) {
            loading = 1;
        }
    }
    if (n == 0) {
        return EVT_RETURN_DONE;
    }
    if (loading) {
        return EVT_RETURN_BLOCK; /* (the models on their way in, as the map change waits for a setup file's) */
    }
    if (hitNameToPtr(r->in) == NULL || hitNameToPtr(r->out) == NULL) {
        printf("[rogue] area room %s: no %s, its enemies left out\n", r->map,
               hitNameToPtr(r->in) == NULL ? r->in : r->out);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    hitObjGetPos(r->in, &from);
    hitObjGetPos(r->out, &to);
    for (i = 0; i < FOES; i++) {
        /* on the line across: a third and two thirds of the way (one alone: the middle), on the ground below */
        const float t = n == 1 ? 0.5f : i == 0 ? 0.38f : 0.68f;
        float hx, hy, hz, dist = 600.0f, nx, ny, nz;
        Vec p;
        if (tribes[i] == NULL) {
            continue;
        }
        p.x = from.x + (to.x - from.x) * t;
        p.z = from.z + (to.z - from.z) * t;
        p.y = from.y + (to.y - from.y) * t + 30.0f;
        if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, p.x, p.y, p.z, 0.0f, -1.0f, 0.0f) == NULL ||
            ny < 0.5f) {
            printf("[rogue] area enemy %d: no ground below %.0f %.0f %.0f, left out\n", i, p.x, p.y, p.z);
            fflush(stdout);
            continue;
        }
        p.y = hy;
        placeFoe(i, &r->foes[i], tribes[i], ais[i], &p, to.x < from.x ? 90.0f : 270.0f);
    }
    return EVT_RETURN_DONE;
}

/* blocks until Mario has come in and is free a moment */
/* the room's music, its name a variable's (evt_rogue_area_setup's out); evt_snd_bgmon would take the variable's
   number itself for the name (it crashed in the first area room) */
USER_FUNC(evt_rogue_area_music) {
    const char* name = (const char*)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (name != NULL) {
        psndBGMOn(PSND_FADE_OUT, (char*)name);
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_rogue_area_ready) {
    static int sFree;
    (void)event;
    if (isFirstCall) {
        sFree = 0;
    }
    if (seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp == NULL || gp->inBattle || !marioChkKey()) {
        sFree = 0;
        return EVT_RETURN_BLOCK;
    }
    return ++sFree < 15 ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

static unsigned roomSeed(int floor, int room) {
    return portRogueSeed() * 40503u + (unsigned)floor * 977u + (unsigned)room * 131u + 0x52334631u;
}

/* out: the fight room's battle, one of its own by the seed (-1: none) */
USER_FUNC(evt_rogue_area_fight) {
    int room = 0, n = 0, b;
    const AreaStretch* s = roomHere(&room);
    PortSeedRand r;
    (void)isFirstCall;
    if (s == NULL || !fightRoom(&s->rooms[room])) {
        evtSetValue(event, event->args[0], -1);
        return EVT_RETURN_DONE;
    }
    if (coopGuest()) {
        printf("[rogue] area room %d: a co-op guest's stand-in for the host's battle\n", room + 1);
        fflush(stdout);
        evtSetValue(event, event->args[0], -2);
        return EVT_RETURN_DONE;
    }
    while (n < FIGHTS && s->rooms[room].fights[n] > 0) {
        n++;
    }
    portSeedRandInit(&r, roomSeed(portRogueFloor(), room));
    b = s->rooms[room].fights[portSeedRandNext(&r, (unsigned)n)];
    printf("[rogue] area room %d: battle %d\n", room + 1, b);
    fflush(stdout);
    evtSetValue(event, event->args[0], b);
    return EVT_RETURN_DONE;
}

/* in: the fight's result (1 won, 3 lost, 4 fled): on to the next room (or the boss), or this one again */
USER_FUNC(evt_rogue_area_fight_end) {
    const s32 result = evtGetValue(event, event->args[0]);
    int room = 0, n;
    const AreaStretch* s = roomHere(&room);
    (void)isFirstCall;
    if (s == NULL) {
        return EVT_RETURN_DONE;
    }
    n = roomCount(s);
    printf("[rogue] area room %d: battle over (%d)\n", room + 1, (int)result);
    fflush(stdout);
    if (result == 4) {
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, s->rooms[room].map, s->rooms[room].in);
    } else if (result == 1) {
        if (room + 1 < n) {
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, s->rooms[room + 1].map, s->rooms[room + 1].in);
        } else {
            printf("[rogue] area boss: %s\n", s->bossName);
            fflush(stdout);
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, s->bossMap, NULL);
        }
    } /* (lost: the Game Over ends the run) */
    return EVT_RETURN_DONE;
}

void rogueAreasInit(void) {
    int i, j;
    for (i = 0; i < STRETCHES; i++) {
        for (j = 0; j < ROOMS && kStretches[i].rooms[j].map != NULL; j++) {
            portModsAddHostMap(kStretches[i].rooms[j].map, rogue_area_init, kStretches[i].rooms[j].files);
        }
    }
    memset(sAreaOf, -1, sizeof(sAreaOf));
}
