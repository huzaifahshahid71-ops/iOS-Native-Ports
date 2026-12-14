/* PM64 standalone members' battle unit kinds, stats, and move list (port/include/port/members.h). */
#include "port/members.h"
#include "port/pm64.h"

#include <string.h>

#include "battle/battle_database_common.h"
#include "battle/battle_party.h"
#include "battle/battle_unit.h"

static const int kEngineSetupIdx[8] = {-1, 0, 1, 5, 2, 3, 4, 6};

typedef struct {
    short hp[3];
    int defense;
    int airborne;
    int electricBody;
    int electricImmune;
    int shelled;
} Pm64Stats;

static const Pm64Stats kPm64Stats[9] = {
    {{0, 0, 0}, 0, 0, 0, 0, 0},
    {{10, 20, 30}, 0, 0, 0, 0, 0}, /* 1 Goombario */
    {{10, 15, 25}, 1, 0, 0, 0, 1}, /* 2 Kooper: shell */
    {{15, 25, 35}, 0, 0, 0, 0, 0}, /* 3 Bombette */
    {{10, 20, 30}, 0, 1, 0, 0, 0}, /* 4 Parakarry: airborne */
    {{10, 15, 25}, 0, 1, 1, 1, 0}, /* 5 Watt: airborne, electric body + electric immune */
    {{15, 20, 30}, 0, 0, 0, 0, 0}, /* 6 Sushie */
    {{15, 25, 35}, 0, 1, 0, 0, 0}, /* 7 Lakilester: airborne */
    {{10, 20, 30}, 0, 1, 0, 0, 0}, /* 8 Bow: airborne */
};

static BattleUnitSetup sSetups[9];
static BattleUnitKind sKinds[9];
static BattleUnitKindPart sParts[9][2];
static BattleUnitDefense sDefs[9];
static BattleUnitDefenseAttr sDefAttrs[9];

static int pm64MovesCallback(int m, int rank, struct BattleWeapon** out, const char** names, int max) {
    const int p = portMemberPm64(m);
    if (p <= 0 || p >= PM64_PARTNER_COUNT) {
        return 0;
    }
    return portPm64MemberMoves(p, rank, out, names, max);
}

void portPm64UnitsInit(void) {
    static int sInited;
    int p;
    if (sInited) {
        return;
    }
    sInited = 1;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        const int m = portMemberOfPm64(p);
        const int eng = portMemberEngine(m);
        const int idx = kEngineSetupIdx[eng];
        const BattleUnitSetup* baseSetup = &entryunit_party[idx];
        const BattleUnitKind* baseKind = baseSetup->unitKindParams;
        const Pm64Stats* st = &kPm64Stats[p];
        int k, nParts;

        portMemberRegisterStats(m, st->hp, st->defense);

        sSetups[p] = *baseSetup;
        sKinds[p] = *baseKind;
        sKinds[p].name = portMemberNameTag(m); /* (a message tag: the game prints a unit's name through msgSearch) */
        if (st->airborne) {
            sKinds[p].attributeFlags |= UNIT_ATTR_FLOATING;
        } else {
            sKinds[p].attributeFlags &= ~UNIT_ATTR_FLOATING;
        }

        memset(&sDefs[p], 0, sizeof(sDefs[p]));
        for (k = 0; k < 5; k++) {
            sDefs[p].defenses[k] = (s8)st->defense;
        }
        memset(&sDefAttrs[p], 0, sizeof(sDefAttrs[p]));
        if (st->electricImmune) {
            sDefAttrs[p].defenseAttrs[ELEMENT_ELECTRIC] = 2;
        }

        nParts = baseKind->numParts;
        if (nParts > 2) {
            nParts = 2;
        }
        for (k = 0; k < nParts; k++) {
            sParts[p][k] = baseKind->parts[k];
            sParts[p][k].defense = &sDefs[p];
            sParts[p][k].defenseAttr = &sDefAttrs[p];
            if (st->shelled) {
                sParts[p][k].attributes |= PART_ATTR_SHELLED;
            } else {
                sParts[p][k].attributes &= ~PART_ATTR_SHELLED;
            }
            /* electricBody: no TTYD electric counter on the part. That counter stops the toucher's hit (the
               attack cancelled, Watt untouched); PM64's electrified body lets the hit land and shocks the toucher
               for 1: portPm64ShockingBody (battle_damage.c's BattleCheckCounter), which reads Watt worn */
        }
        sKinds[p].numParts = (s8)nParts;
        sKinds[p].parts = sParts[p];
        sSetups[p].unitKindParams = &sKinds[p];
        portMemberRegisterUnit(m, &sSetups[p]);
    }
    portMemberRegisterMoves(PORT_MEMBER_PM64_FIRST, PORT_MEMBER_PM64_FIRST + 7, pm64MovesCallback);
}
