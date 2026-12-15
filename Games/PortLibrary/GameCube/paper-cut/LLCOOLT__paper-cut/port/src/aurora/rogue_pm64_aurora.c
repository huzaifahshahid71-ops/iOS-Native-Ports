/* The roguelike with a linked Paper Mario 64 ROM (docs/ROGUELIKE.md; read on the player's device only, through the
 * PM64 link's own calls): R6, Paper Mario 64's partners in the draft's pool (one in its TTYD host's place, as the
 * "pm64_partners" setting puts them: the host joins wearing him), the file's own looks kept and given back at the
 * run's end; R12, the run's Paper Mario 64 floors (rogue_meta_aurora.c plans them): every enemy of a battle that has
 * a Paper Mario 64 counterpart fights as one (port/include/port/pm64_enemy.h's variants, HP scaled to the depth as
 * the story's are), and PM64's songs for the floor's tracks. Nothing changes without a ROM. */
#include "rogue_internal.h"
#include "port/enemy_variant.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/pm64.h"
#include "port/pm64_enemy.h"
#include "port/pm64_foes.h"
#include "port/pm64_music.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "battle/battle_unit.h"
#include "driver/npcdrv.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int roguePm64Ready(void) {
    return portPm64Linked() != PM64_NONE && !portReplayActive() && !portStateSyncOn();
}

int roguePm64PartnersReady(void) {
    return roguePm64Ready() && portPm64PartnersActive();
}

/* --- R6: the partners --- */

static unsigned char sFileWorn[8];
static int sKept;

void roguePm64Lend(void) {
    static const unsigned char kNone[8] = {0};
    if (gp == NULL || sKept) {
        return;
    }
    portPm64WornGet(sFileWorn);
    sKept = 1;
    portPm64WornSet(kNone); /* (the run's partners as themselves, until one of Paper Mario's is picked) */
}

void roguePm64Return(void) {
    if (sKept && gp != NULL) {
        portPm64WornSet(sFileWorn);
    }
    sKept = 0;
}

int rogueMetaPartnerDraw(PortSeedRand* r, RoguePick* out) {
    int cand[PM64_PARTNER_COUNT], n = 0, p;
    if (!roguePm64PartnersReady()) {
        return 0; /* (no draw taken from r: a run without the ROM is the same run) */
    }
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        const int host = portPm64PartnerHost(p);
        if (host >= 1 && host <= 7 && !partyChkJoin((PartyId)host)) {
            cand[n++] = p;
        }
    }
    /* one partner pick in two, while a host is free ($TTYD_ROGUE_PM64_PARTNER=1, tests: every one) */
    if (n == 0 || (portSeedRandNext(r, 2) == 0 && getenv("TTYD_ROGUE_PM64_PARTNER") == NULL)) {
        return 0;
    }
    out->kind = PICK_PM64;
    out->id = (short)cand[portSeedRandNext(r, (unsigned)n)];
    return 1;
}

int rogueMetaPickHost(const RoguePick* p) {
    const int host = p->kind == PICK_PM64 ? portPm64PartnerHost(p->id) : 0;
    return host >= 1 && host <= 7 ? host : 1;
}

void rogueMetaPickName(const RoguePick* p, char* out, int size) {
    const char* name = p->kind == PICK_PM64 ? portPm64PartnerGameName(p->id) : NULL;
    snprintf(out, (size_t)size, "%s", name != NULL ? name : "?");
}

const char* rogueMetaPickDescription(const RoguePick* p) {
    static char sText[256];
    char host[64];
    const RoguePick h = {PICK_PARTNER, (short)rogueMetaPickHost(p)};
    roguePickName(&h, host, sizeof(host));
    snprintf(sText, sizeof(sText), portTrGame("A partner from Paper Mario, in %s's place, with Paper Mario's moves."),
             host);
    return sText;
}

void rogueMetaGive(const RoguePick* p) {
    int host;
    if (p->kind != PICK_PM64) {
        return;
    }
    host = rogueMetaPickHost(p);
    if (!partyChkJoin((PartyId)host)) {
        const RoguePick h = {PICK_PARTNER, (short)host};
        rogueGive(&h); /* (the host joins, out at once if none is) */
    }
    portPm64PartnerWear(host, p->id);
    portPm64WornGet(rogueMetaRun()->worn);
    printf("[rogue] Paper Mario partner %d joins in partner %d's place\n", p->id, host);
}

/* --- R12: the floors --- */

/* Btl_UnitSetup, before (after pm64_media_aurora.c's, whose Pit arming this replaces on the run's PM64 floors) */
static int unitSetupPre(BOOL* result, BattleWork** wpp) {
    BattleWork* wp = *wpp;
    const NpcBattleInfo* info = wp != NULL && wp->fbatInfo != NULL ? wp->fbatInfo->setup : NULL;
    const BattleGroupSetup* g = info != NULL ? info->groupSetup : NULL;
    PortEnemyVariant list[PORT_VARIANT_ARMED_MAX];
    PortSeedRand r;
    const int floor = portRogueFloor(), floors = portRogueFloors();
    int n = 0, i, k, chapter;
    (void)result;
    if (g == NULL || g->enemyData == NULL || !portRogueActive() || !portRogueFloorPm64()) {
        return 0;
    }
    /* the depth as a chapter (the story's PM64 enemies' HP rule, port/include/port/pm64_foes.h) */
    chapter = 1 + floor * 7 / (floors < 10 ? 10 : floors);
    chapter = chapter > 8 ? 8 : chapter;
    portSeedRandInit(&r, portRogueSeed() ^ ((unsigned)floor * 0x2545F491u) ^ 0x64u);
    for (i = 0; i < g->numEnemies && n < PORT_VARIANT_ARMED_MAX; i++) {
        const BattleUnitSetup* u = &g->enemyData[i];
        int kind, options = 0, pick = -1, dup = 0, hp;
        if (u->unitKindParams == NULL || u->alliance != 1) {
            continue;
        }
        kind = (int)u->unitKindParams->unitType;
        for (k = 0; k < n; k++) {
            dup |= list[k].baseKind == kind;
        }
        for (k = 0; k < portPm64EnemyCount(); k++) {
            options += portPm64EnemyInfo(k)->host == kind;
        }
        if (dup || options == 0) {
            continue;
        }
        options = (int)portSeedRandNext(&r, (unsigned)options);
        for (k = 0; k < portPm64EnemyCount() && pick < 0; k++) {
            if (portPm64EnemyInfo(k)->host == kind && options-- == 0) {
                pick = k;
            }
        }
        if (pick < 0 || !portPm64EnemyVariant(pick, &list[n])) {
            continue;
        }
        hp = portPm64FoeHp(pick, chapter);
        list[n].hpPercent = 100;
        list[n].hpAdd = hp - portPm64EnemyInfo(pick)->hp;
        printf("[rogue] floor %d: %s for kind %d (HP %d)\n", floor, portPm64EnemyInfo(pick)->english, kind, hp);
        n++;
    }
    if (n > 0) {
        portEnemyVariantArm(list, n);
    }
    printf("[rogue] floor %d: a Paper Mario 64 floor, %d kinds armed\n", floor, n);
    fflush(stdout);
    return 0;
}

/* pm64_music_pc.c: on the run's Paper Mario 64 floors, PM64's song for each track (its area mapping) */
int portPm64MusicForced(const char* track) {
    return track != NULL && portRogueFloorPm64() ? portPm64SongForTrack(track) : -1;
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void roguePm64Init(void) {
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
}
