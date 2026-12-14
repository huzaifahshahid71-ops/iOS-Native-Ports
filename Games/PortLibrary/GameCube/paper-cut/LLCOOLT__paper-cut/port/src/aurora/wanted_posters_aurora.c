/* Rogueport's wanted posters (port/include/port/b2_adventure.h; the setting "wanted_posters", Experimental).
 *
 * A Toad stands by the wanted posters on the plaza's east houses (gor_01) and reads out the next poster once its
 * chapter is finished: one of the game's field enemies, much tougher and tinted, roaming a real room of a finished
 * chapter. The bounty is made as the roguelike's area rooms make their field enemies (rogue_chapters_aurora.c's
 * placeFoe: the enemy's tribe by its model and first pose, its own AI from npc_ai_type_table, a territory round its
 * place on the line between two of the room's ways), with a battle of that area's own table: the first group with
 * its kind, that kind alone. As the battle sets up (Btl_UnitSetup, before the game's), the field NPC whose battle it
 * is being the bounty, its variant is armed (the Enemy maker's, port/include/port/enemy_variant.h: HP, attack,
 * defence, colour, size, a borrowed move, its name and Tattle). Won, the poster is marked beaten; the Toad pays.
 * Fled or lost (the loss is a plain one: Mario keeps 1 HP, NPC_BATTLE_LOSS_OK), it roams on.
 *
 * The bounty is never counted as one of the room's own enemies (no NPC_FLAG_RECORD_DEFEAT: the room's setup index
 * bits are untouched). */
#include "port/b2_adventure.h"
#include "port/side_jobs.h"
#include "side_jobs_int.h"
#include "port/achievements.h"
#include "port/discover.h"
#include "port/enemy_variant.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/tr.h"
#include "port/world_npc_clear.h"
#include "battle/battle.h"
#include "battle/battle_information.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/mapdata.h"
#include "data/npc_data.h"
#include "driver/animdrv.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_item.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "data/item_data.h"
#include "npc_event.h"

#include <stdio.h>
#include <string.h>

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define KEY "wanted_posters"
#define TOAD_NPC "pc_wp_toad"
#define BOUNTY "pc_wp_bounty"
#define BOUNTY_ITEM "pc_wp_item" /* the bounty's item, held up as it is handed over */
#define TOAD_TRIBE "\x83\x4C\x83\x6D\x83\x73\x83\x49" /* キノピオ */

typedef struct Poster {
    const char* name;  /* English: the bounty's own name */
    const char* area;  /* its area (the game names it menu_monosiri_<area>) */
    const char* map;   /* the room it roams */
    const char* from;  /* the room's ways: it roams round a point on the line between them */
    const char* to;
    float t;
    const char* model; /* its field look: the tribe's model and first pose, its AI's init script */
    const char* pose;
    const EvtWord* ai;
    int kind;          /* its battle unit (BattleUnitType) */
    int story;         /* posted from this story point (its chapter finished) */
    int hpAdd, attack, defense;
    unsigned color;
    int size, move;
    int coins, item;   /* the bounty */
} Poster;

/* each one a field enemy of its room's area (the roguelike's area rooms' tables, rogue_chapters_aurora.c, where each
 * model, pose, AI and battle were seen working), stronger for each chapter: a fight for the Mario of the chapter
 * after it, at a mini-boss's pace (its HP about five turns of his usual hits) */
static const Poster kPosters[] = {
    {"Grand Goomba", "hei", "hei_03", "w_bero", "e_bero", 0.5f, "c_kuribo", "KUR_S_1", kuriboo_init_event,
     UNIT_GOOMBA, STORY_STG1_END_TO_STAGE_2, 13, 2, 1, 0xC0703CFFu, 150, PORT_VARIANT_MOVE_NONE, 40, ITEM_GOLD_BAR},
    {"Storm Puff", "win", "win_00", "w_bero", "e_bero", 0.5f, "c_kmoon_wb", "S_1", dokugassun_init_event,
     UNIT_DARK_PUFF, STORY_STG2_END_TO_GLITZVILLE, 17, 2, 0, 0x7050C8FFu, 160, PORT_VARIANT_MOVE_ELECTRIC, 60,
     ITEM_THUNDER_RAGE},
    {"Ghost Piranha", "mri", "mri_11", "w_bero", "e_bero", 0.5f, "c_pakflwr_t", "PKF_S_1", pakkun_init_event,
     UNIT_PALE_PIRANHA, STORY_STG3_END_TO_STAGE_4, 20, 3, 0, 0x98C0FFFFu, 160, PORT_VARIANT_MOVE_FREEZE, 80,
     ITEM_POWER_PUNCH},
    {"Hyper Brute", "gra", "gra_00", "e_bero", "w_bero", 0.5f, "c_kuribo_h", "KUR_S_1", kuriboo_init_event,
     UNIT_HYPER_GOOMBA, STORY_STG4_END_OFF_TO_THE_KEYS, 24, 3, 1, 0x5060E0FFu, 170, PORT_VARIANT_MOVE_DIZZY, 100,
     ITEM_COURAGE_SHELL},
    {"Rot Piranha", "muj", "muj_03", "e_bero", "w_bero", 0.6f, "c_pakflwr_p", "PKF_S_1", pakkun_init_event,
     UNIT_PUTRID_PIRANHA, STORY_STG5_END_THE_TRAIN_LEAVES, 27, 3, 1, 0x88C040FFu, 170, PORT_VARIANT_MOVE_POISON, 120,
     ITEM_JAMMIN_JELLY},
    {"Scarlet Parabuzzy", "dou", "dou_00", "e_bero", "w_bero", 0.5f, "c_met", "PMT_S_1", patamet_init_event,
     UNIT_PARABUZZY, STORY_STG6_END_ULTRA_HAMMER, 30, 3, 0, 0xE03028FFu, 160, PORT_VARIANT_MOVE_BURN, 150,
     ITEM_SHOOTING_STAR},
    {"Bloom Fuzzy", "muj", "muj_05", "e_bero", "w_bero", 0.5f, "c_chorobon_f", "CBN_S_1", chorobon_init_event,
     UNIT_FLOWER_FUZZY, STORY_STG7_END_TO_THE_LAST_DUNGEON, 34, 3, 1, 0xF0A0D0FFu, 170, PORT_VARIANT_MOVE_SLEEP, 180,
     ITEM_ULTRA_SHROOM},
    {"Night Swoopula", "las", "las_01", "w_bero", "e_bero", 0.5f, "c_cyuru", "CYU_S_1", basabasa2_init_event,
     UNIT_SWOOPULA, STORY_STG8_END_AFTER_THE_BATTLE, 44, 4, 1, 0x403058FFu, 170, PORT_VARIANT_MOVE_CONFUSE, 250,
     ITEM_LIFE_SHROOM},
};
#define POSTERS ((int)(sizeof(kPosters) / sizeof(kPosters[0])))
_Static_assert(POSTERS <= 8, "the poster flags (PORT_B2AF_WANTED_*: 8 each)");

static int on(void) {
    return portSideJobOn(KEY);
}

static int story(void) {
    return swByteGet(0);
}

static int paid(int p) {
    return swGet(PORT_B2AF_WANTED_PAID + p) != 0;
}

static int beaten(int p) {
    return swGet(PORT_B2AF_WANTED_BEATEN + p) != 0;
}

static int paidCount(void) {
    int p, n = 0;
    for (p = 0; p < POSTERS; p++) {
        n += paid(p);
    }
    return n;
}

/* the poster being hunted, or -1 */
static int hunted(void) {
    const int p = swByteGet(PORT_B2A_WANTED_ON) - 1;
    return p >= 0 && p < POSTERS && !paid(p) ? p : -1;
}

/* the next poster up (its chapter finished, not paid), or -1 */
static int nextPoster(void) {
    int p;
    for (p = 0; p < POSTERS; p++) {
        if (!paid(p) && story() >= kPosters[p].story) {
            return p;
        }
    }
    return -1;
}

/* the game's own name of an item (its tags out) */
static void itemName(int item, char* out, size_t size) {
    const char* s = item > 0 ? msgSearch(itemDataTable[item].name) : NULL;
    char game[160];
    size_t n = 0;
    while (s != NULL && *s != '\0' && n + 1 < sizeof(game)) {
        if (*s == '<' && strchr(s, '>') != NULL) {
            s = strchr(s, '>') + 1;
            continue;
        }
        game[n++] = *s == '\n' ? ' ' : *s;
        s++;
    }
    game[n] = '\0';
    portTextFromGame(game, out, size);
}

static const char* placeOf(int p, char* out, int size) {
    const char* place = sjPlaceName(kPosters[p].area, out, size);
    if (place == NULL) {
        snprintf(out, (size_t)size, "%s", kPosters[p].map);
    }
    return out;
}

/* --- the variant ------------------------------------------------------------------------------------------------ */

static PortEnemyVariant sVariant;

static void makeVariant(int p, int baseHp) {
    const Poster* w = &kPosters[p];
    char kind[96] = "";
    const TattleEntry* t = battleGetUnitMonosiriPtr(w->kind);
    char text[600];
    portEnemyVariantInit(&sVariant, w->kind);
    sVariant.hpPercent = 100;
    sVariant.hpAdd = w->hpAdd;
    sVariant.attack = w->attack;
    sVariant.defense = w->defense;
    sVariant.color = w->color;
    sVariant.sizePercent = w->size;
    sVariant.move = w->move;
    snprintf(sVariant.name, sizeof(sVariant.name), "%s", sjTr(w->name));
    if (t != NULL && t->enemyTag != NULL) {
        portTextFromGame(msgSearch(t->enemyTag), kind, sizeof(kind));
    }
    snprintf(text, sizeof(text),
             sjTr("That's the %s from Rogueport's wanted posters! A much tougher %s than any we've met.<p>Max HP is %d, "
                  "and its hits are %d stronger.<p>Beat it, and the bounty's ours!"),
             sjTr(w->name), kind, baseHp + w->hpAdd, w->attack);
    snprintf(sVariant.tattle, sizeof(sVariant.tattle), "%s<k>", portGameLayout(text, 30, 3));
}

/* --- the bounty in its room ------------------------------------------------------------------------------------- */

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;
static BattleUnitSetup sUnit;
static int sPlaced = -1; /* the poster whose bounty is in this room, -1 none */
static int sFought = -1; /* the poster whose bounty's battle is on, -1 none */
static int sBaseHp;

static int groupKind(const BattleGroupSetup* g, int kind) {
    int k;
    for (k = 0; g != NULL && k < g->numEnemies; k++) {
        const BattleUnitKind* u = g->enemyData[k].unitKindParams;
        if (u != NULL && (int)u->unitType == kind && g->enemyData[k].alliance == 1) {
            return k;
        }
    }
    return -1;
}

/* the area's first fight with the kind in it, that kind alone; 1 when set */
static int makeBattle(int p) {
    AreaData* ad = areaDataPtr(kPosters[p].area);
    const NpcSetupBattleInfo* tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    int i, j, l;
    for (i = 0; tbl != NULL && tbl[i].name != NULL && i < 400; i++) {
        const NpcBattleSelect* lists[2] = {tbl[i].select, tbl[i].altSelect};
        for (l = 0; l < 2; l++) {
            for (j = 0; lists[l] != NULL && lists[l][j].weight != 0 && j < 16; j++) {
                const BattleGroupSetup* g = lists[l][j].groupSetup;
                const int k = groupKind(g, kPosters[p].kind);
                if (k < 0 || lists[l][j].stageData == NULL) {
                    continue;
                }
                sGroup = *g;
                sUnit = g->enemyData[k];
                sGroup.numEnemies = 1;
                sGroup.enemyData = &sUnit;
                memset(sSelect, 0, sizeof(sSelect));
                sSelect[0].weight = 1;
                sSelect[0].groupSetup = &sGroup;
                sSelect[0].stageData = lists[l][j].stageData;
                sInfo = tbl[i];
                sInfo.name = BOUNTY;
                sInfo.fixedItem = 0;
                sInfo.swFlag = -1;
                sInfo.altSelect = NULL;
                sInfo.select = sSelect;
                sInfo.battleFlags |= NPC_BATTLE_LOSS_OK;
                sInfo.bgmName = "BGM_CHUBOSS_BATTLE1";
                sBaseHp = sUnit.unitKindParams->maxHp;
                return 1;
            }
        }
    }
    return 0;
}

static NpcTribeInfo* tribeOf(const char* model, const char* pose) {
    NpcTribeInfo *t, *found = NULL;
    for (t = npcTribe; t->nameJp != NULL; t++) {
        if (t->modelName != NULL && strcmp(t->modelName, model) == 0 && t->initialAnim != NULL &&
            strcmp(t->initialAnim, pose) == 0) {
            found = t; /* (the last: the enemy's, after the NPCs of the same model) */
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

/* in: the poster; blocks until its model is in; out: 1 placed */
USER_FUNC(evt_wp_place) {
    const int p = evtGetValue(event, event->args[0]);
    const Poster* w;
    NpcTribeInfo* tribe;
    NpcAiInfo* ai;
    NpcEntry* npc;
    Vec from, to, pos;
    float hx, hy, hz, dist = 600.0f, nx, ny, nz;
    (void)isFirstCall;
    evtSetValue(event, event->args[1], 0);
    if (p < 0 || p >= POSTERS || strcmp(gp->currentMapName, kPosters[p].map) != 0) {
        return EVT_RETURN_DONE;
    }
    w = &kPosters[p];
    tribe = tribeOf(w->model, w->pose);
    ai = aiOf(w->ai);
    if (tribe == NULL || ai == NULL) {
        printf("[wanted] %s: no %s for %s %s\n", w->name, tribe == NULL ? "tribe" : "AI", w->model, w->pose);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    if (!animGroupBaseAsync(tribe->modelName, 0, NULL)) {
        return EVT_RETURN_BLOCK; /* (its model on its way in) */
    }
    if (hitNameToPtr(w->from) == NULL || hitNameToPtr(w->to) == NULL || !makeBattle(p)) {
        printf("[wanted] %s in %s: no ways %s/%s or no battle with its kind\n", w->name, w->map, w->from, w->to);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    hitObjGetPos(w->from, &from);
    hitObjGetPos(w->to, &to);
    pos.x = from.x + (to.x - from.x) * w->t;
    pos.z = from.z + (to.z - from.z) * w->t;
    pos.y = from.y + (to.y - from.y) * w->t + 30.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, pos.x, pos.y, pos.z, 0.0f, -1.0f, 0.0f) == NULL ||
        ny < 0.5f) {
        printf("[wanted] %s: no ground below %.0f %.0f %.0f\n", w->name, pos.x, pos.y, pos.z);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    pos.y = hy;
    npcEntry(BOUNTY, tribe->modelName);
    if ((npc = npcNameToPtr_NoAssert(BOUNTY)) == NULL) {
        return EVT_RETURN_DONE;
    }
    npc->setupIndex = 0;
    npc->position = pos;
    npc->direction = to.x < from.x ? 90.0f : 270.0f;
    npc->tribe = tribe;
    npc->width = tribe->width;
    npc->height = tribe->height;
    npc->flags &= ~NPC_FLAG_ACTIVE;
    npc->flags |= ai->flags;
    npc->flags &= ~NPC_FLAG_RECORD_DEFEAT; /* (not one of the room's own: its defeat is ours to keep) */
    npc->initEvent = ai->initEvent;
    npc->moveEvent = ai->moveEvent;
    npc->deadEvent = ai->deadEvent;
    npc->findEvent = ai->findEvent;
    npc->lostEvent = ai->lostEvent;
    npc->returnEvent = ai->returnEvent;
    npc->blowEvent = ai->blowEvent;
    npc->territoryType = NPC_TERRITORY_TYPE_SQUARE;
    npc->territoryBase = pos;
    npc->territoryLoiter = (Vec){100.0f, 50.0f, 80.0f};
    npc->territoryHoming = (Vec){260.0f, 100.0f, 260.0f};
    npc->searchRange = 220.0f;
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
    npcSetupBattleInfo(npc, &sInfo);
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
    /* (placed after the map's load: its init event is started here as npcExecAllInitEvt does; look() activates it
       when that is done, as npcWaitAllInitEvtEnd, and starts its move event, as npcExecAllReglEvt) */
    npc->initEvtId = 0;
    if (npc->initEvent != NULL) {
        EventEntry* ev = evtEntry(npc->initEvent, 0, 0);
        ev->wNpcEventType = 0;
        ev->ownerNPC = npc;
        npc->initEvtId = ev->eventId;
    }
    sPlaced = p;
    printf("[wanted] %s placed in %s at %.0f %.0f %.0f (battle %s)\n", w->name, w->map, pos.x, pos.y, pos.z,
           sInfo.name);
    fflush(stdout);
    {
        char line[200];
        snprintf(line, sizeof(line), sjTr("WANTED: the %s is in this area!"), sjTr(w->name));
        sjNotice(line);
    }
    evtSetValue(event, event->args[1], 1);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(wp_place_evt)
    CALL(evt_wp_place, LW(0), LW(1))
    RETURN
EVT_END()

/* the bounty's field look: its colour and size (kept each frame: the AI's own poses don't touch them) */
static void look(void) {
    NpcEntry* npc;
    const Poster* w;
    float s;
    if (sPlaced < 0 || (npc = npcNameToPtr_NoAssert(BOUNTY)) == NULL) {
        return;
    }
    if ((npc->flags & NPC_FLAG_ACTIVE) == 0 && (npc->initEvtId == 0 || !evtCheckID(npc->initEvtId))) {
        npc->initEvtId = 0;
        npc->flags |= NPC_FLAG_ACTIVE;
        if (npc->moveEvent != NULL) {
            EventEntry* ev = evtEntry(npc->moveEvent, 0, 0x20);
            ev->wNpcEventType = 1;
            ev->ownerNPC = npc;
            npc->regularEvtId = ev->eventId;
        }
        printf("[wanted] %s: awake\n", kPosters[sPlaced].name);
        fflush(stdout);
    }
    w = &kPosters[sPlaced];
    s = (float)w->size / 100.0f;
    npc->color = (GXColor){(u8)(w->color >> 24), (u8)(w->color >> 16), (u8)(w->color >> 8), 0xFF};
    npc->scale = (Vec){s, s, s};
}

/* --- the battle ------------------------------------------------------------------------------------------------- */

static int unitSetupPre(BOOL* result, BattleWork** wpp) {
    BattleWork* wp = *wpp;
    const NpcBattleInfo* info = wp != NULL && wp->fbatInfo != NULL ? wp->fbatInfo->setup : NULL;
    NpcWork* w;
    PortEnemyVariant list[PORT_VARIANT_ARMED_MAX];
    const PortEnemyVariant* armed;
    int i, n, at;
    (void)result;
    sFought = -1;
    if (info == NULL || sPlaced < 0 || gp == NULL || !on()) {
        return 0;
    }
    w = portNpcFieldWork();
    for (i = 0; w != NULL && w->entries != NULL && i < w->total; i++) {
        NpcEntry* e = &w->entries[i];
        if ((e->flags & NPC_FLAG_USED) != 0 && &e->battleInfo == info) {
            if (e->description == NULL || strcmp(e->description, BOUNTY) != 0) {
                return 0;
            }
            break;
        }
    }
    if (w == NULL || i >= w->total) {
        return 0;
    }
    makeVariant(sPlaced, sBaseHp);
    /* alongside what another mode armed: its entry for the same kind replaced */
    n = portEnemyVariantArmed(&armed);
    n = n > PORT_VARIANT_ARMED_MAX ? PORT_VARIANT_ARMED_MAX : n;
    memcpy(list, armed, sizeof(PortEnemyVariant) * (size_t)n);
    for (at = 0; at < n && list[at].baseKind != sVariant.baseKind; at++) {
    }
    if (at == PORT_VARIANT_ARMED_MAX) {
        at = PORT_VARIANT_ARMED_MAX - 1;
    }
    list[at] = sVariant;
    portEnemyVariantArm(list, at >= n ? at + 1 : n);
    sFought = sPlaced;
    printf("[wanted] the %s's battle: armed (HP +%d, attack +%d)\n", kPosters[sPlaced].name, kPosters[sPlaced].hpAdd,
           kPosters[sPlaced].attack);
    fflush(stdout);
    return 0;
}

/* --- the Toad by the posters ------------------------------------------------------------------------------------ */

static void bountyLine(char* out, size_t size, const char* fmt, int p) {
    char place[96], item[96];
    placeOf(p, place, sizeof(place));
    itemName(kPosters[p].item, item, sizeof(item));
    snprintf(out, size, sjTr(fmt), sjTr(kPosters[p].name), place, kPosters[p].coins, item);
}

/* out: the bounty's item to hand over with the game's item get after the line (0 none); its rest of the talk is
 * then pc_wp_after */
USER_FUNC(evt_wp_talk) {
    char text[900], line[400], after[600];
    int p = hunted();
    (void)isFirstCall;
    portDiscoverUsed(KEY);
    evtSetValue(event, event->args[0], 0);
    if (p >= 0 && beaten(p)) {
        char item[96];
        const int bountyItem = kPosters[p].item;
        const int isBadge = bountyItem >= BADGE_MIN && bountyItem < BADGE_MAX;
        const int room = isBadge ? pouchGetHaveBadgeCnt() < MAX_BADGES : pouchGetEmptyHaveItemCnt() > 0;
        itemName(bountyItem, item, sizeof(item));
        swSet(PORT_B2AF_WANTED_PAID + p);
        swByteSet(PORT_B2A_WANTED_ON, 0);
        pouchAddCoin(kPosters[p].coins);
        snprintf(text, sizeof(text), sjTr("You got the %s! Here's the bounty: %d coins and one %s."),
                 sjTr(kPosters[p].name), kPosters[p].coins, item);
        after[0] = '\0';
        if (room) {
            /* the item as chests and shops give one: held up in the game's "You got ...!" window, with its fanfare
               (toad_talk), then the rest of the talk */
            evtSetValue(event, event->args[0], bountyItem);
        } else {
            const int instead = itemDataTable[bountyItem].sell_price > 0 ? itemDataTable[bountyItem].sell_price : 20;
            pouchAddCoin(instead);
            snprintf(line, sizeof(line), sjTr("You can't carry one %s, so here's %d coins more instead."), item, instead);
            snprintf(after, sizeof(after), "%s", line);
        }
        portAchievementCounterAdd("wanted_bounties", 1);
        if (paidCount() == POSTERS) {
            snprintf(after + strlen(after), sizeof(after) - strlen(after), "%s%s", after[0] ? "<p>" : "",
                     sjTr("That's every poster on the wall! Rogueport's a little safer, thanks to you."));
        } else {
            snprintf(line, sizeof(line), sjTr("Bounties collected: %d of %d."), paidCount(), POSTERS);
            snprintf(after + strlen(after), sizeof(after) - strlen(after), "%s%s", after[0] ? "<p>" : "", line);
            if (nextPoster() >= 0) {
                snprintf(after + strlen(after), sizeof(after) - strlen(after), " %s",
                         sjTr("And there's a new poster up already. Talk to me again to read it!"));
            }
        }
        if (room) {
            sjSay("pc_wp_text", text, "<k>");
            sjSay("pc_wp_after", after, "<k>");
        } else {
            snprintf(text + strlen(text), sizeof(text) - strlen(text), "<p>%s", after);
            sjSay("pc_wp_text", text, "<k>");
        }
        printf("[wanted] the %s's bounty paid: %d coins%s\n", kPosters[p].name, kPosters[p].coins,
               room ? ", its item handed over" : ", coins for its item");
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    if (p >= 0) {
        bountyLine(text, sizeof(text), "The %s is still out there, somewhere in %s. The bounty: %d coins and one %s.", p);
        sjSay("pc_wp_text", text, "<k>");
        return EVT_RETURN_DONE;
    }
    p = nextPoster();
    if (p < 0) {
        sjSay("pc_wp_text",
              paidCount() == POSTERS
                  ? sjTr("Every poster's down, thanks to you! Rogueport's never been so quiet.")
              : story() < kPosters[0].story
                  ? sjTr("These are Rogueport's wanted posters. No bounty worth the paper yet. Come back once you've seen "
                         "more of the world!")
                  : sjTr("No new posters for now. Check back after your next chapter!"),
              "<k>");
        return EVT_RETURN_DONE;
    }
    swSet(PORT_B2AF_WANTED_READ + p);
    swByteSet(PORT_B2A_WANTED_ON, p + 1);
    bountyLine(text, sizeof(text),
               "A new wanted poster! WANTED: the %s. Last seen in %s.<p>It's much tougher than the usual kind. Beat it, "
               "and the bounty's yours: %d coins and one %s.",
               p);
    sjSay("pc_wp_text", text, "<k>");
    printf("[wanted] poster %d read: the %s, in %s\n", p, kPosters[p].name, kPosters[p].map);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(toad_talk)
    CALL(evt_wp_talk, LW(0))
    CALL(evt_msg_print, 0, STRING("pc_wp_text"), 0, STRING(TOAD_NPC))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(evt_item_entry, STRING(BOUNTY_ITEM), LW(0), 0, -1000, 0, ITEM_ENTRY_FIXED, -1, 0)
        CALL(evt_item_flag_on, STRING(BOUNTY_ITEM), ITEM_FLAG_NO_TOUCH)
        CALL(evt_item_get_item, STRING(BOUNTY_ITEM))
        CALL(evt_msg_print, 0, STRING("pc_wp_after"), 0, STRING(TOAD_NPC))
    END_IF
    RETURN
EVT_END()

static NpcSetupInfo sToadSetup[] = {
    {TOAD_NPC, NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM, 0, NULL, NULL, toad_talk},
    {NULL},
};

static EVT_BEGIN(toad_spawn)
    CALL(evt_npc_entry, STRING(TOAD_NPC), STRING("c_kinopio"))
    CALL(evt_npc_set_tribe, STRING(TOAD_NPC), STRING(TOAD_TRIBE))
    CALL(evt_npc_set_position, STRING(TOAD_NPC), LW(0), LW(1), LW(2))
    CALL(evt_npc_set_ry, STRING(TOAD_NPC), 270)
    CALL(evt_npc_setup, PTR(sToadSetup))
    CALL(evt_npc_set_anim, STRING(TOAD_NPC), STRING("KNP_S_1"))
    RETURN
EVT_END()

/* by the wanted posters on the east houses, clear of the walk and of the Playbill's sign at (425, 0, 0) */
static const int kSpots[][3] = {{440, 0, 85}, {440, 0, -85}, {345, 0, 70}};

/* --- the frame -------------------------------------------------------------------------------------------------- */

void portWantedFrame(void) {
    static char sMap[16];
    static int sAsked, sWas;
    const int isOn = on();
    if (gp == NULL) {
        return;
    }
    if (isOn && nextPoster() >= 0) {
        static unsigned sTick;
        if ((++sTick % 300) == 0) {
            portDiscoverReady(KEY);
        }
    }
    /* a battle of the bounty's over: won, its poster is marked */
    /* (on the field again: the frame hook may not run inside the battle, so no was-in-battle edge is needed) */
    if (sFought >= 0 && !gp->inBattle && seqGetSeq() == SEQ_GAME && !seqCheckSeq()) {
        const int result = (int)BattleInformationGetResult(&fbatGetPointer()->info);
        if (result == 1) {
            char line[200];
            swSet(PORT_B2AF_WANTED_BEATEN + sFought);
            snprintf(line, sizeof(line), sjTr("You beat the wanted %s! Collect the bounty by the posters in Rogueport."),
                     sjTr(kPosters[sFought].name));
            sjNotice(line);
            sPlaced = -1;
        }
        printf("[wanted] the %s's battle over: %s\n", kPosters[sFought].name,
               result == 1 ? "won" : result == 4 ? "fled" : "lost");
        fflush(stdout);
        sFought = -1;
    }
    if (gp->inBattle || seqCheckSeq() || marioStGetSystemLevel() != 0) {
        return;
    }
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sAsked = 0;
        sPlaced = -1;
    }
    look();
    if (sAsked && isOn != sWas) {
        /* the setting turned in the room: the Toad and the bounty taken away (once Mario is free), or set now */
        if (!marioChkCtrl()) {
            return;
        }
        if (!isOn) {
            NpcEntry* npc;
            if ((npc = npcNameToPtr_NoAssert(TOAD_NPC)) != NULL) {
                npcDeleteGroup(npc);
            }
            if ((npc = npcNameToPtr_NoAssert(BOUNTY)) != NULL) {
                npcDeleteGroup(npc);
            }
            sPlaced = -1;
            printf("[wanted] taken away\n");
            fflush(stdout);
        }
        sAsked = 0;
    }
    if (sAsked || !marioChkCtrl()) {
        return;
    }
    sAsked = 1;
    sWas = isOn;
    if (!isOn) {
        return;
    }
    if (strcmp(sMap, "gor_01") == 0 && npcNameToPtr_NoAssert(TOAD_NPC) == NULL) {
        int i;
        for (i = 0; i < (int)(sizeof(kSpots) / sizeof(kSpots[0])); i++) {
            char what[64];
            float dist = 0.0f;
            EventEntry* e;
            if (portWorldSpotBlocks((float)kSpots[i][0], (float)kSpots[i][1], (float)kSpots[i][2], TOAD_NPC, what,
                                    sizeof(what), &dist)) {
                printf("[wanted] spot %d %d %d: %s %.0f away\n", kSpots[i][0], kSpots[i][1], kSpots[i][2], what, dist);
                continue;
            }
            if ((e = evtEntry(toad_spawn, 10, 0)) != NULL) {
                e->lwData[0] = kSpots[i][0];
                e->lwData[1] = kSpots[i][1];
                e->lwData[2] = kSpots[i][2];
                printf("[wanted] the Toad set in gor_01 at %d %d %d\n", kSpots[i][0], kSpots[i][1], kSpots[i][2]);
            }
            break;
        }
        fflush(stdout);
    }
    {
        /* the hunted poster's bounty, in its room, not beaten yet */
        const int p = hunted();
        if (p >= 0 && !beaten(p) && strcmp(sMap, kPosters[p].map) == 0 && npcNameToPtr_NoAssert(BOUNTY) == NULL) {
            EventEntry* e = evtEntry(wp_place_evt, 10, 0);
            if (e != NULL) {
                e->lwData[0] = p;
            }
        }
    }
}

void portWantedInit(void) {
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
}

const PortPgText kWantedTexts[] = {
    {"pc_wp_text", "WANTED<k>", 1},
};
const int kWantedTextCount = (int)(sizeof(kWantedTexts) / sizeof(kWantedTexts[0]));
