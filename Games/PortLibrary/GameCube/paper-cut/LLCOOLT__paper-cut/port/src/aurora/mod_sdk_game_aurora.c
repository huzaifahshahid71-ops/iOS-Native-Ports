/* The game side of the stable mod API (tools/mod_sdk/include/papercut_mod_api.h,
 * docs/MOD_SDK.md): its reads and writes of the game's state (PcModGameApi),
 * each checked, and the host hooks behind its battle-end, damage and item
 * events. The API itself (the tables, the events' dispatch) is
 * port/mods/mod_api.cpp's, which has no game headers: everything crosses as
 * ints, floats and strings, so a mod's library doesn't depend on the game's
 * structs and runs on every version. */
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/save_words.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_shop.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include "papercut_mod_api.h"

#include <math.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* --- the state --- */

int portModGameReady(void) {
    const SequenceType seq = seqGetSeq();
    return gp != NULL && pouchGetPtr() != NULL &&
           (seq == SEQ_GAME || seq == SEQ_MAP_CHANGE || seq == SEQ_BATTLE || seq == SEQ_GAME_OVER);
}

static int clampInt(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

int portModGameStat(int stat) {
    const PouchData* p;
    if (!portModGameReady()) {
        return -1;
    }
    p = pouchGetPtr();
    switch (stat) {
    case PCMOD_STAT_COINS: return p->coins;
    case PCMOD_STAT_HP: return p->currentHP;
    case PCMOD_STAT_MAX_HP: return p->maximumHP;
    case PCMOD_STAT_FP: return p->currentFP;
    case PCMOD_STAT_MAX_FP: return p->maximumFP;
    case PCMOD_STAT_STAR_PIECES: return p->starPieceCount;
    case PCMOD_STAT_SHINE_SPRITES: return p->shineSpriteCount;
    case PCMOD_STAT_LEVEL: return p->level;
    case PCMOD_STAT_STAR_POINTS: return p->starPoints;
    case PCMOD_STAT_SP: return p->currentSP;
    case PCMOD_STAT_MAX_SP: return p->maximumSP;
    case PCMOD_STAT_BP: return p->availableBP;
    case PCMOD_STAT_MAX_BP: return p->maximumBP;
    default: return -1;
    }
}

int portModGameSetStat(int stat, int value) {
    PouchData* p;
    if (!portModGameReady()) {
        return -1;
    }
    p = pouchGetPtr();
    switch (stat) {
    case PCMOD_STAT_COINS: pouchSetCoin(clampInt(value, 0, 9999)); return 0; /* (the pouch caps it as it does its own) */
    case PCMOD_STAT_HP: pouchSetHP((s16)clampInt(value, 0, p->maximumHP)); return 0;
    case PCMOD_STAT_MAX_HP: pouchSetMaxHP((s16)clampInt(value, 1, 999)); return 0;
    case PCMOD_STAT_FP: pouchSetFP((s16)clampInt(value, 0, p->maximumFP)); return 0;
    case PCMOD_STAT_MAX_FP: pouchSetMaxFP((s16)clampInt(value, 0, 999)); return 0;
    case PCMOD_STAT_STAR_PIECES: p->starPieceCount = (s16)clampInt(value, 0, 999); return 0;
    case PCMOD_STAT_SHINE_SPRITES: p->shineSpriteCount = (s16)clampInt(value, 0, 999); return 0;
    default: return -1; /* read only, or no such stat */
    }
}

static int itemOk(int item) {
    return item > 0 && item < ITEM_TYPE_MAX;
}

int portModGameItemCount(int item) {
    return portModGameReady() && itemOk(item) ? (int)pouchCheckItem((u32)item) : -1;
}

int portModGameItemGive(int item) {
    return portModGameReady() && itemOk(item) && pouchGetItem((ItemType)item) ? 1 : 0;
}

int portModGameItemTake(int item) {
    return portModGameReady() && itemOk(item) && pouchRemoveItem((ItemType)item) ? 1 : 0;
}

/* The words and flags Paper Cut keeps for its own features (save_words.h):
 * a mod's write there is refused. */
static int portOwnsGsw(int id) {
#define PORT_OWNS_(kind, name, first, last, what) \
    if (strcmp(#kind, "GSW") == 0 && id >= (first) && id <= (last)) { \
        return 1; \
    }
    PORT_SAVE_WORDS(PORT_OWNS_)
#undef PORT_OWNS_
    return 0;
}

static int portOwnsGswf(int id) {
#define PORT_OWNS_(kind, name, first, last, what) \
    if (strcmp(#kind, "GSWF") == 0 && id >= (first) && id <= (last)) { \
        return 1; \
    }
    PORT_SAVE_WORDS(PORT_OWNS_)
#undef PORT_OWNS_
    return 0;
}

int portModGameFlag(int id) {
    return portModGameReady() && id >= 0 && id < PORT_GSWF_COUNT && swGet(id) ? 1 : 0;
}

int portModGameSetFlag(int id, int on) {
    if (!portModGameReady() || id < 0 || id >= PORT_GSWF_COUNT || portOwnsGswf(id)) {
        return -1;
    }
    if (on) {
        swSet(id);
    } else {
        swClear(id);
    }
    return 0;
}

int portModGameWord(int id) {
    if (!portModGameReady() || id < 0 || id >= PORT_GSW_COUNT) {
        return -1;
    }
    return id == 0 ? (int)swStoryPeek() : (int)swByteGet(id); /* (the story: read without side effects) */
}

int portModGameSetWord(int id, int value) {
    if (!portModGameReady() || id < 0 || id >= PORT_GSW_COUNT || portOwnsGsw(id)) {
        return -1;
    }
    swByteSet(id, id == 0 ? clampInt(value, 0, 255) : value);
    return 0;
}

int portModGamePosition(float xyz[3]) {
    const MarioWork* m;
    if (!portModGameReady() || xyz == NULL || (m = marioGetPtr()) == NULL) {
        return 0;
    }
    xyz[0] = m->position.x;
    xyz[1] = m->position.y;
    xyz[2] = m->position.z;
    return 1;
}

int portModGameSetPosition(float x, float y, float z) {
    MarioWork* m;
    if (!portModGameReady() || !isfinite(x) || !isfinite(y) || !isfinite(z) || (m = marioGetPtr()) == NULL) {
        return -1;
    }
    m->position.x = x;
    m->position.y = y;
    m->position.z = z;
    return 0;
}

const char* portModGameMap(void) {
    return gp != NULL ? gp->currentMapName : "";
}

const char* portModGameArea(void) {
    return gp != NULL ? gp->currentAreaName : "";
}

int portModGameInBattle(void) {
    return _battleWorkPointer != NULL;
}

void portModGameShopGet(const void* items, int i, int* item, int* price) {
    const ShopItem* s = (const ShopItem*)items + i;
    *item = s->id;
    *price = s->price;
}

void portModGameShopSet(void* items, int i, int item, int price) {
    ShopItem* s = (ShopItem*)items + i;
    s->id = item;
    s->price = price;
}

/* --- the events' hooks --- */

static int battleEndPre(void) {
    portModsBattleEndEvent();
    return 0;
}

/* each hit's damage, after the game's own and Lua's (their hooks are added first) */
static void damagePost(s32* result, BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part,
                       BattleWeapon* weapon, u32* resultFlags, u32 flags) {
    int d;
    (void)part;
    (void)weapon;
    (void)resultFlags;
    (void)flags;
    d = portModsDamageEvent((int)*result, attacker != NULL ? attacker->alliance : 2,
                            target != NULL ? target->alliance : 2);
    *result = d < 0 ? 0 : d;
}

static void itemGetPost(BOOL* result, ItemType type) {
    if (*result) {
        portModsItemEvent((int)type);
    }
}

void portModSdkGameInit(void) {
    portModHostAddHook(0, kSlot_BattleEnd, (void*)battleEndPre);
    portModHostAddHook(1, kSlot_BattleCalculateDamage, (void*)damagePost);
    portModHostAddHook(1, kSlot_pouchGetItem, (void*)itemGetPost);
}
