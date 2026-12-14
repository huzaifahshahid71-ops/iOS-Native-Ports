/* Each member's own record (port/include/port/look_hp.h, port/include/port/members.h):
 * 34 members (0..6 TTYD 1..7, 7..14 PM64 1..8, 15..27 Pixls 1..13, 28..33 Luigi's partners 1..6).
 * Per member in the save: HP + 1 while put away, max HP then (GSW LOOK_HP and LOOK_HP_MAX for 0..27; GSWF
 * LOOK_HP_LUIGI's bytes for 28..33, the GSW space having no 12 free in a row: lookGet / lookSet), rank (members_pc.c);
 * per engine, which member's record the pouch holds + 1 (LOOK_HP_POUCH; 0: not seen yet). */
#include "port/look_hp.h"
#include "port/gameplus.h"
#include "port/legend_rank.h"
#include "port/members.h"
#include "port/pm64.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/spm.h"
#include "port/statesync.h"
#include "port/superluigi.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle/battle.h"
#include "driver/swdrv.h"
#include "battle/battle_unit.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

enum {
    LOOKS = PORT_MEMBER_COUNT - 1,           /* 34 */
    LOOKS_GSW = PORT_MEMBER_LUIGI_FIRST - 1, /* 28: the rest in GSWF LOOK_HP_LUIGI */
    LOOK_PM64 = 7,
    LOOK_PIXL = 15,
    GSW_CUR = PORT_GSW_LOOK_HP_FIRST,
    GSW_POUCH = PORT_GSW_LOOK_HP_POUCH_FIRST,
    GSW_MAX = PORT_GSW_LOOK_HP_MAX_FIRST,
};
_Static_assert(PORT_GSW_LOOK_HP_LAST - PORT_GSW_LOOK_HP_FIRST + 1 == LOOKS_GSW, "look_hp: one word a member");
_Static_assert(PORT_GSW_LOOK_HP_MAX_LAST - PORT_GSW_LOOK_HP_MAX_FIRST + 1 == LOOKS_GSW, "look_hp: one word a member");
_Static_assert(PORT_GSWF_LOOK_HP_LUIGI_LAST - PORT_GSWF_LOOK_HP_LUIGI_FIRST + 1 == (LOOKS - LOOKS_GSW) * 16,
               "look_hp: two bytes of flags a Luigi's partner");

enum { LOOK_CUR, LOOK_MAX };

/* member index i's (m - 1) word: LOOK_CUR its HP + 1 while put away (0 none), LOOK_MAX its max HP then */
static int lookGet(int i, int which) {
    int v = 0, b, base;
    if (i < 0 || i >= LOOKS) {
        return 0;
    }
    if (i < LOOKS_GSW) {
        return gp->gsw[(which == LOOK_MAX ? GSW_MAX : GSW_CUR) + i];
    }
    base = PORT_GSWF_LOOK_HP_LUIGI_FIRST + 16 * (i - LOOKS_GSW) + 8 * which;
    for (b = 0; b < 8; b++) {
        if (swGet(base + b)) {
            v |= 1 << b;
        }
    }
    return v;
}

static void lookSet(int i, int which, int v) {
    int b, base;
    if (i < 0 || i >= LOOKS) {
        return;
    }
    v = v < 0 ? 0 : v > 255 ? 255 : v;
    if (i < LOOKS_GSW) {
        gp->gsw[(which == LOOK_MAX ? GSW_MAX : GSW_CUR) + i] = (u8)v;
        return;
    }
    base = PORT_GSWF_LOOK_HP_LUIGI_FIRST + 16 * (i - LOOKS_GSW) + 8 * which;
    for (b = 0; b < 8; b++) {
        if (v & (1 << b)) {
            swSet(base + b);
        } else {
            swClear(base + b);
        }
    }
}
_Static_assert(PORT_GSW_LOOK_HP_POUCH_LAST - PORT_GSW_LOOK_HP_POUCH_FIRST + 1 == 7, "look_hp: one word an engine");
_Static_assert(PM64_PARTNER_COUNT == 9, "look_hp: 8 PM64 partners");

int portLookHpShared(void) {
    return portGameplus("shared_partner_hp") != 0;
}

static int memberFromLook(int host, int look) {
    if (host < 1 || host > 7 || look < 0) {
        return 0;
    }
    if (look == 0) {
        return host;
    }
    if (look < PM64_PARTNER_COUNT) {
        const int m = portMemberOfPm64(look);
        return portMemberEngine(m) == host ? m : 0;
    }
    if (look > PORT_LOOK_PIXL && look - PORT_LOOK_PIXL <= PORT_SPM_PIXLS) {
        const int m = portMemberOfPixl(look - PORT_LOOK_PIXL);
        return portMemberEngine(m) == host ? m : 0;
    }
    if (look > PORT_LOOK_LUIGI && look - PORT_LOOK_LUIGI < PORT_SL_FRIENDS) {
        const int m = portMemberOfLuigi(look - PORT_LOOK_LUIGI);
        return portMemberEngine(m) == host ? m : 0;
    }
    return 0;
}

static int memberMaxNow(int m) {
    const int rank = portMemberRank(m);
    const int hpPlus = pouchEquipCheckBadge(ITEM_HP_PLUS_P) * 5;
    int maxHp = portMemberMaxHp(m, rank) + hpPlus;
    if (m >= 1 && m <= 7 && portLegendRank(m)) {
        maxHp += portMemberMaxHp(m, 2) - portMemberMaxHp(m, 1);
    }
    return maxHp;
}

static int joined(const PouchPartyData* pd) {
    return (pd->flags & POUCH_PARTY_FLAG_JOINED) != 0;
}

/* the place has someone of its own: its partner joined, or a friend of Luigi's carried on it while its partner hasn't
   (sec. 1.3a: the host's joined flag is never set; superluigi.h portLuigiEngineCarried) */
static int placeIn(const PouchData* pouch, int host) {
    return joined(&pouch->partyData[host]) || portLuigiEngineCarried(host);
}

static int keptHpForMax(int i, int maxNow) {
    const int cur = lookGet(i, LOOK_CUR) - 1, was = lookGet(i, LOOK_MAX);
    int hp = cur;
    if (hp > 0 && maxNow > was) {
        hp += maxNow - was;
    }
    if (hp > maxNow) {
        hp = maxNow;
    }
    return hp < 0 ? 0 : hp;
}

static void putAway(int i, const PouchPartyData* pd) {
    const int hp = pd->currentHP < 0 ? 0 : pd->currentHP > 254 ? 254 : pd->currentHP;
    lookSet(i, LOOK_CUR, hp + 1);
    lookSet(i, LOOK_MAX, pd->maximumHP);
}

/* $TTYD_LOOK_HP_LOG (tests): in the field, each place's joined members and their HP, a line whenever one changes:
   "[lookhp] place 1: Goombella 6/10, Goombario 10/10, Tippi 4/25 (worn), ..." */
static int lookLogOn(void) {
    static int sOn = -1;
    if (sOn < 0) {
        const char* v = getenv("TTYD_LOOK_HP_LOG");
        sOn = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    return sOn;
}

static void logLooks(const PouchData* pouch) {
    static char sLast[7][256];
    int host;
    if (!lookLogOn()) {
        return;
    }
    for (host = 1; host <= 7; host++) {
        const PouchPartyData* pd = &pouch->partyData[host];
        const int worn = portMemberWorn(host);
        char line[256];
        size_t len = 0;
        int m;
        if (!placeIn(pouch, host)) {
            continue;
        }
        line[0] = '\0';
        for (m = 1; m < PORT_MEMBER_COUNT && len < sizeof(line) - 48; m++) {
            int hp, max;
            if (portMemberEngine(m) != host || !portMemberJoined(m)) {
                continue;
            }
            if (m == worn) {
                hp = pd->currentHP;
                max = pd->maximumHP;
            } else {
                portMemberHp(m, &hp, &max);
            }
            len += (size_t)snprintf(line + len, sizeof(line) - len, "%s%s %d/%d%s", len ? ", " : "", portMemberName(m),
                                    hp, max, m == worn ? " (worn)" : "");
        }
        if (strcmp(line, sLast[host - 1]) != 0) {
            snprintf(sLast[host - 1], sizeof(sLast[0]), "%s", line);
            printf("[lookhp] place %d%s: %s\n", host, portLookHpShared() ? " (shared)" : "", line);
            fflush(stdout);
        }
    }
}

void portLookHpSync(int force) {
    PouchData* pouch;
    int host;
    if (gp == NULL || (gp->inBattle && !force) || (pouch = pouchGetPtr()) == NULL) {
        return;
    }
    if (portStateSyncHostWorld() && !portStateSyncCoopHost()) {
        return;
    }
    for (host = 1; host <= 7; host++) {
        PouchPartyData* pd = &pouch->partyData[host];
        const int m = portMemberWorn(host);
        const int now = m - 1;
        const int in = gp->gsw[GSW_POUCH + host - 1] - 1;
        int i, rank;
        if (!placeIn(pouch, host) || now < 0 || now >= LOOKS || in == now) {
            continue;
        }
        if (in < 0 || in >= LOOKS || portMemberEngine(in + 1) != host) {
            /* (a place whose partner hasn't joined: its pouch HP is nobody's; the friend on it starts full) */
            const int fresh = !joined(pd);
            for (i = 0; i < LOOKS; i++) {
                if (portMemberEngine(i + 1) == host) {
                    const int maxM = memberMaxNow(i + 1);
                    const int hpM = i == now && !fresh ? pd->currentHP : maxM;
                    lookSet(i, LOOK_CUR, (hpM < 0 ? 0 : hpM > 254 ? 254 : hpM) + 1);
                    lookSet(i, LOOK_MAX, maxM);
                }
            }
            rank = portMemberRank(m);
            pd->HPLevel = pd->attackLevel = pd->techLevel = (s16)rank;
            gp->gsw[GSW_POUCH + host - 1] = (u8)(now + 1);
            pouchRevisePartyParam();
            if (fresh) {
                pd->currentHP = pd->maximumHP;
            }
            if (lookLogOn()) {
                printf("[lookhp] place %d: each member starts full, %s at %d/%d in the pouch\n", host,
                       portMemberName(m), (int)pd->currentHP, (int)pd->maximumHP);
                fflush(stdout);
            }
            continue;
        }
        if (in >= LOOK_PIXL && portReplayActive()) {
            continue;
        }
        if (!portLookHpShared()) {
            putAway(in, pd);
        }
        rank = portMemberRank(m);
        pd->HPLevel = pd->attackLevel = pd->techLevel = (s16)rank;
        gp->gsw[GSW_POUCH + host - 1] = (u8)(now + 1);
        pouchRevisePartyParam();
        if (!portLookHpShared()) {
            if (lookGet(now, LOOK_CUR) != 0) {
                pd->currentHP = (s16)keptHpForMax(now, pd->maximumHP);
            } else {
                pd->currentHP = pd->maximumHP;
            }
        }
        if (lookLogOn()) {
            printf("[lookhp] place %d: %s put away at %d/%d, %s in at %d/%d%s\n", host, portMemberName(in + 1),
                   lookGet(in, LOOK_CUR) - 1, lookGet(in, LOOK_MAX), portMemberName(m), (int)pd->currentHP,
                   (int)pd->maximumHP, force ? " (battle)" : "");
            fflush(stdout);
        }
    }
    if (!force) {
        logLooks(pouch);
    }
}

void portMemberHp(int m, int* hp, int* maxHp) {
    const PouchData* pouch = pouchGetPtr();
    int host, i;
    if (m <= 0 || m >= PORT_MEMBER_COUNT || pouch == NULL || gp == NULL) {
        *hp = 0;
        *maxHp = 10;
        return;
    }
    host = portMemberEngine(m);
    if (portLookHpInPouch(m)) {
        *hp = pouch->partyData[host].currentHP;
        *maxHp = pouch->partyData[host].maximumHP;
        return;
    }
    i = m - 1;
    *maxHp = memberMaxNow(m);
    if (lookGet(i, LOOK_CUR) != 0) {
        *hp = keptHpForMax(i, *maxHp);
    } else {
        *hp = *maxHp;
    }
}

int portLookHpOf(int host, int look, int* hp, int* maxHp) {
    const PouchData* pouch;
    const int m = memberFromLook(host, look);
    if (m <= 0 || gp == NULL || portLookHpShared() || (pouch = pouchGetPtr()) == NULL ||
        gp->gsw[GSW_POUCH + host - 1] == 0 || gp->gsw[GSW_POUCH + host - 1] == m) {
        return 0;
    }
    portMemberHp(m, hp, maxHp);
    return 1;
}

static void eachKept(int host, void (*fn)(int i, int maxNow, int arg), int arg) {
    PouchData* pouch;
    int i;
    if (gp == NULL || (pouch = pouchGetPtr()) == NULL) {
        return;
    }
    for (i = 0; i < LOOKS; i++) {
        const int m = i + 1;
        const int h = portMemberEngine(m);
        if (h < 1 || h > 7 || (host != 0 && h != host) || !placeIn(pouch, h) ||
            gp->gsw[GSW_POUCH + h - 1] == 0 || gp->gsw[GSW_POUCH + h - 1] == m || lookGet(i, LOOK_CUR) == 0) {
            continue;
        }
        fn(i, memberMaxNow(m), arg);
    }
}

static void setKept(int i, int maxNow, int hp) {
    hp = hp < 0 ? 0 : hp > maxNow ? maxNow : hp > 254 ? 254 : hp;
    lookSet(i, LOOK_CUR, hp + 1);
    lookSet(i, LOOK_MAX, maxNow);
}

static void healOne(int i, int maxNow, int arg) {
    (void)arg;
    setKept(i, maxNow, maxNow);
}

static void addOne(int i, int maxNow, int hp) {
    setKept(i, maxNow, keptHpForMax(i, maxNow) + hp);
}

static void reviveOne(int i, int maxNow, int arg) {
    (void)arg;
    if (keptHpForMax(i, maxNow) <= 0) {
        setKept(i, maxNow, 1);
    }
}

void portLookHpHeal(int host) {
    eachKept(host, healOne, 0);
}

void portLookHpAddAll(int hp) {
    if (hp > 0) {
        eachKept(0, addOne, hp);
    }
}

void portLookHpRevive(void) {
    eachKept(0, reviveOne, 0);
}

static int sAddSkip; /* (portLookHpAddAllBut's member, 0 none) */

static void addOneBut(int i, int maxNow, int hp) {
    if (i + 1 != sAddSkip) {
        addOne(i, maxNow, hp);
    }
}

void portLookHpAddAllBut(int skip, int hp) {
    if (hp > 0) {
        sAddSkip = skip;
        eachKept(0, addOneBut, hp);
        sAddSkip = 0;
    }
}

int portLookHpInPouch(int m) {
    int host, in;
    if (m <= 0 || m >= PORT_MEMBER_COUNT || gp == NULL || pouchGetPtr() == NULL) {
        return 0;
    }
    host = portMemberEngine(m);
    if (host < 1 || host > 7) {
        return 0;
    }
    if (portLookHpShared()) {
        return 1;
    }
    in = gp->gsw[GSW_POUCH + host - 1];
    /* (a place not seen yet: the pouch is the look worn's) */
    return in == m || (in == 0 && portMemberWorn(host) == m);
}

void portMemberAddHp(int m, int hp) {
    int i, maxNow, cur;
    if (m <= 0 || m >= PORT_MEMBER_COUNT || gp == NULL || pouchGetPtr() == NULL || hp == 0) {
        return;
    }
    if (portLookHpInPouch(m)) {
        const int host = portMemberEngine(m);
        pouchSetPartyHP(host, pouchGetPartyHP((PartyId)host) + hp);
        return;
    }
    i = m - 1;
    maxNow = memberMaxNow(m);
    cur = lookGet(i, LOOK_CUR) != 0 ? keptHpForMax(i, maxNow) : maxNow;
    setKept(i, maxNow, cur + hp);
}

void portLookHpTopUp(int m, int maxHp) {
    const int i = m - 1;
    if (m <= 0 || m >= PORT_MEMBER_COUNT || gp == NULL || lookGet(i, LOOK_CUR) == 0) {
        return;
    }
    if (maxHp > 254) {
        maxHp = 254;
    }
    lookSet(i, LOOK_CUR, maxHp + 1);
    lookSet(i, LOOK_MAX, maxHp);
}

int portLookHpSeed(int m) {
    const PouchData* pouch;
    int host, hp, maxHp;
    if (m <= 7 || m >= PORT_MEMBER_COUNT || gp == NULL || (pouch = pouchGetPtr()) == NULL ||
        lookGet(m - 1, LOOK_CUR) != 0 || portLookHpInPouch(m) || (host = portMemberEngine(m)) < 1 || host > 7 ||
        !joined(&pouch->partyData[host])) {
        return 0;
    }
    portMemberHp(host, &hp, &maxHp); /* (the place's own partner's: in the pouch or put away) */
    hp = hp < 0 ? 0 : hp > 254 ? 254 : hp;
    lookSet(m - 1, LOOK_CUR, hp + 1);
    lookSet(m - 1, LOOK_MAX, maxHp);
    return 1;
}

int portMemberItemTargets(int* out) {
    /* (win_party.c's winPartyDt order: Goombella, Koops, Flurrie, Yoshi, Vivian, Bobbery, Ms. Mowz) */
    static const signed char kTtyd[7] = {1, 2, 5, 4, 6, 3, 7};
    const MarioWork* mp = marioGetPtr();
    int n = 0, first = 0, engine, i, m;
    if (gp == NULL || pouchGetPtr() == NULL || mp == NULL) {
        return 0;
    }
    engine = !marioBgmodeChk() ? marioGetParty() : mp->prevPartyMemberId[0];
    if (engine >= 1 && engine <= 7) {
        first = portMemberWorn(engine);
        out[n++] = first;
    }
    for (i = 0; i < PORT_MEMBER_COUNT - 1; i++) {
        m = i < 7 ? kTtyd[i] : i + 1;
        if (m == first || !portMemberAvailable(m) ||
            (portLookHpShared() && portMemberWorn(portMemberEngine(m)) != m)) {
            continue;
        }
        out[n++] = m;
    }
    return n;
}

static BattleWorkPartyInfo sInfo[LOOKS];
static unsigned char sInfoSet[LOOKS];

void portLookHpBattleInit(void) {
    memset(sInfoSet, 0, sizeof(sInfoSet));
}

void portLookHpBattleChange(BattleWork* wp, int host, int lookBefore, int kind) {
    const int mBefore = memberFromLook(host, lookBefore);
    const int mAfter = portMemberWorn(host);
    const int before = mBefore - 1;
    const int after = mAfter - 1;
    BattleWorkPartyInfo* info;
    if (wp == NULL || before < 0 || after < 0 || before == after || kind < TYPE_PARTNER_MIN ||
        kind >= TYPE_PARTNER_MAX) {
        return;
    }
    info = &wp->partyInfo[kind - TYPE_PARTNER_MIN];
    sInfo[before] = *info;
    sInfoSet[before] = 1;
    if (sInfoSet[after]) {
        *info = sInfo[after];
    } else {
        memset(info, 0, sizeof(*info));
        info->sizeMultiplier = 1.0f;
    }
    portLookHpSync(1);
}
