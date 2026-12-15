/* Pixl standalone members' battle unit kinds, stats, and move list (port/include/port/members.h). */
#include "port/members.h"
#include "port/pixl.h"
#include "port/spm.h"

#include <string.h>

#include "battle/battle_database_common.h"
#include "battle/battle_party.h"
#include "battle/battle_unit.h"

static const int kEngineSetupIdx[8] = {-1, 0, 1, 5, 2, 3, 4, 6};

typedef struct {
    short hp[3];
    int defense;
    int spikyTop;
} PixlStats;

static const PixlStats kPixlStats[PORT_SPM_PIXLS + 1] = {
    {{0, 0, 0}, 0, 0},
    {{10, 15, 25}, 0, 0}, /* 1 Tippi */
    {{10, 20, 30}, 0, 0}, /* 2 Thoreau */
    {{15, 20, 30}, 0, 0}, /* 3 Boomer */
    {{10, 15, 25}, 0, 0}, /* 4 Slim */
    {{20, 30, 40}, 1, 0}, /* 5 Thudley */
    {{15, 25, 35}, 0, 0}, /* 6 Carrie */
    {{10, 20, 30}, 0, 0}, /* 7 Fleep */
    {{15, 25, 35}, 0, 0}, /* 8 Cudge */
    {{10, 15, 25}, 0, 0}, /* 9 Dottie */
    {{15, 25, 35}, 1, 1}, /* 10 Barry: spiky top */
    {{10, 20, 30}, 0, 0}, /* 11 Dashell */
    {{10, 20, 30}, 0, 0}, /* 12 Piccolo */
    {{10, 20, 30}, 0, 0}, /* 13 Tiptron */
};

static BattleUnitSetup sSetups[PORT_SPM_PIXLS + 1];
static BattleUnitKind sKinds[PORT_SPM_PIXLS + 1];
static BattleUnitKindPart sParts[PORT_SPM_PIXLS + 1][2];
static BattleUnitDefense sDefs[PORT_SPM_PIXLS + 1];
static BattleUnitDefenseAttr sDefAttrs[PORT_SPM_PIXLS + 1];

static int pixlMovesCallback(int m, int rank, struct BattleWeapon** out, const char** names, int max) {
    const int i = portMemberPixl(m);
    if (i <= 0 || i > PORT_SPM_PIXLS) {
        return 0;
    }
    return portSpmPixlMemberMoves(i, rank, out, names, max);
}

void portPixlUnitsInit(void) {
    static int sInited;
    int i;
    if (sInited) {
        return;
    }
    sInited = 1;
    for (i = 1; i <= PORT_SPM_PIXLS; i++) {
        const int m = portMemberOfPixl(i);
        const int eng = portMemberEngine(m);
        const int idx = kEngineSetupIdx[eng];
        const BattleUnitSetup* baseSetup = &entryunit_party[idx];
        const BattleUnitKind* baseKind = baseSetup->unitKindParams;
        const PixlStats* st = &kPixlStats[i];
        int k, nParts;

        portMemberRegisterStats(m, st->hp, st->defense);

        sSetups[i] = *baseSetup;
        sKinds[i] = *baseKind;
        sKinds[i].name = portMemberNameTag(m); /* (a message tag: the game prints a unit's name through msgSearch) */
        sKinds[i].attributeFlags |= UNIT_ATTR_FLOATING;

        memset(&sDefs[i], 0, sizeof(sDefs[i]));
        for (k = 0; k < 5; k++) {
            sDefs[i].defenses[k] = (s8)st->defense;
        }
        memset(&sDefAttrs[i], 0, sizeof(sDefAttrs[i]));

        nParts = baseKind->numParts;
        if (nParts > 2) {
            nParts = 2;
        }
        for (k = 0; k < nParts; k++) {
            sParts[i][k] = baseKind->parts[k];
            sParts[i][k].defense = &sDefs[i];
            sParts[i][k].defenseAttr = &sDefAttrs[i];
            sParts[i][k].attributes &= ~PART_ATTR_SHELLED;
            if (st->spikyTop) {
                sParts[i][k].counterAttributes |= COUNTER_ATTR_TOP_SPIKY;
            }
        }
        sKinds[i].numParts = (s8)nParts;
        sKinds[i].parts = sParts[i];
        sSetups[i].unitKindParams = &sKinds[i];
        portMemberRegisterUnit(m, &sSetups[i]);
    }
    portMemberRegisterMoves(PORT_MEMBER_PIXL_FIRST, PORT_MEMBER_LUIGI_FIRST - 1, pixlMovesCallback);
}
