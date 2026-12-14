/* The partner wheel's game side (port/settings/features/partner_wheel.cpp):
 * who can be chosen now. The choice itself goes into the controller's input
 * as the second screen's partner tap (port/include/port/companion.h), and
 * the field takes it where the Start menu could open (win_main.c,
 * portQuickSwapPoll), as it takes any partner switch. */
#include "port/gameplus.h"
#include "port/members.h"
#include "port/pm64.h"
#include "port/spm.h"
#include "port/superluigi.h"
#include "port/player_menu.h"
#include "port/save_words.h"
#include "port/wheel_options.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "battle/battle.h" /* the stress test's battle rows (BattleTransPartyId) */
#include "battle/battle_unit.h"
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Options on the wheel (port/include/port/wheel_options.h): the wheel's player's Y while it is open, counted once a
 * press for partner_wheel.cpp (which closes the ring and opens the window) and kept from the game until it is let
 * go, as the wheel's X is (gameplus_pc.c's portPartnerWheelPad) */
volatile int gPortPartnerWheelOptionsPresses;

void portPartnerWheelOptionsPad(PADStatus* pads) {
    static int sYPort = -1; /* the port whose Y the wheel took */
    if (gPortPartnerWheelOpen && gPortPartnerWheelPort >= 0 && gPortPartnerWheelPort < 4 &&
        (pads[gPortPartnerWheelPort].button & PAD_BUTTON_Y) && sYPort != gPortPartnerWheelPort) {
        gPortPartnerWheelOptionsPresses++;
        sYPort = gPortPartnerWheelPort;
    }
    if (sYPort >= 0) {
        if (pads[sYPort].button & PAD_BUTTON_Y) {
            pads[sYPort].button &= (u16)~PAD_BUTTON_Y;
        } else {
            sYPort = -1;
        }
    }
}

static int wheelFree(PouchData** pouch) {
    const MarioWork* mario;
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && (mario = marioGetPtr()) != NULL &&
           mario->characterId == 0 && (*pouch = pouchGetPtr()) != NULL;
}

static int here(const PouchData* pouch, int id) {
    const unsigned flags = pouch->partyData[id].flags;
    return (flags & POUCH_PARTY_FLAG_JOINED) && !(flags & POUCH_PARTY_FLAG_AWAY);
}

int portPartnerWheelSetList(int set, int* ids, int max, int* current) {
    PouchData* pouch;
    int i, k, n = 0, out, look;
    *current = 0;
    if (!wheelFree(&pouch)) {
        return 0;
    }
    out = marioGetParty();
    look = out >= 1 && out <= 7 ? portPartnerLookNow(out) : 0;
    switch (set) {
        case PORT_WHEEL_SET_TTYD:
            /* the partners themselves (a pick takes off a PM64 partner, Pixl, or Luigi's partner worn in the place); each
               host is always on its own set, whoever of Luigi's partners is out */
            for (i = 0; i < PORT_PARTNER_MENU_COUNT && n < max; i++) {
                const int pid = gPortPartnerMenuOrder[i];
                /* (Ms. Mowz's slot held by Watt alone: she is in the Paper Mario 64 set) */
                if (here(pouch, pid) && !portPm64SlotStandIn(pid)) {
                    ids[n++] = pid;
                }
            }
            *current = look == 0 && !(out >= 1 && out <= 7 && portMemberWorn(out) >= PORT_MEMBER_LUIGI_FIRST) ? out : 0;
            break;
        case PORT_WHEEL_SET_PM64:
            /* the Paper Mario 64 partners met (port/include/port/pm64.h) */
            for (i = 1; i < PM64_PARTNER_COUNT && n < max; i++) {
                if (portPm64PartnerAvailable(i)) {
                    ids[n++] = PM64_WHEEL_BASE + i;
                }
            }
            *current = look > 0 && look < PM64_PARTNER_COUNT ? PM64_WHEEL_BASE + look : 0;
            break;
        case PORT_WHEEL_SET_PIXLS:
            /* the Pixls available, in the partner menu's order (port/include/port/spm.h) */
            for (i = 0; i < PORT_PARTNER_MENU_COUNT; i++) {
                for (k = 1; k <= PORT_SPM_PIXLS && n < max; k++) {
                    if (portSpmPixlHost(k) == gPortPartnerMenuOrder[i] && portSpmPixlAvailable(k)) {
                        ids[n++] = PORT_PIXL_WHEEL_BASE + k;
                    }
                }
            }
            *current = look > PORT_LOOK_PIXL && look < PORT_LOOK_LUIGI ? PORT_PIXL_WHEEL_BASE + (look - PORT_LOOK_PIXL) : 0;
            break;
        case PORT_WHEEL_SET_LUIGI:
            /* Luigi's partners (Blooey, Jerry, Torque, Hayzee, Screamy, Patty) who have joined (members 29..34: joined,
               his host needn't have, the setting on, not AP-locked, not in a replay: portMemberAvailable) */
            for (i = 1; i < PORT_SL_FRIENDS && n < max; i++) {
                if (portMemberAvailable(portMemberOfLuigi(i))) {
                    ids[n++] = LUIGI_WHEEL_BASE + i;
                }
            }
            if (out >= 1 && out <= 7) {
                const int worn = portMemberWorn(out);
                *current = worn >= PORT_MEMBER_LUIGI_FIRST ? LUIGI_WHEEL_BASE + portMemberLuigi(worn) : 0;
            }
            break;
    }
    return n;
}

int portPartnerWheelList(int* ids, int max, int* current) {
    int set, n = 0, cur;
    *current = 0;
    for (set = 0; set < PORT_WHEEL_SETS; set++) {
        n += portPartnerWheelSetList(set, ids + n, max - n, &cur);
        if (cur != 0) {
            *current = cur;
        }
    }
    return n;
}

/* the field could take a switch now (no scene, no menu) */
int portPartnerWheelFieldFree(void) {
    const int guest = portPlayerMenuWheelField(); /* (an online co-op guest playing the partner: the host's field) */
    if (guest >= 0) {
        return guest;
    }
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !marioCheckMenuDisable();
}

const char* portPartnerWheelWhyNot(void) {
    const MarioWork* mario = marioGetPtr();
    if (gp != NULL && gp->inBattle) {
        return "Quick swap: not in battle.";
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME || mario == NULL) {
        return "Quick swap: only in the field.";
    }
    if (mario->characterId != 0) {
        return "Quick swap: only Mario has partners.";
    }
    if (!portPartnerWheelFieldFree()) {
        return "Quick swap: not right now.";
    }
    return "Quick swap: no partner to swap to.";
}

/* --- $TTYD_PARTNER_STRESS=<seed>,<swaps>: a test's random partner swaps across the games (headless: portQuickSwapPoll
 * asks at each free field frame). Each swap is one of the player's ways: a wheel pick (any set, any one listed), the
 * Party tab's Y (the next look on a joined partner's place), the Party tab's swap (a joined partner out) or a battle
 * Change Partner row (its look put on, portPm64BattleChangeKind, then that partner out). Before each, the last one
 * is checked: the file's joined partners unchanged, the one out joined and the one asked for, the look asked for worn
 * (a look offered must go on), every wheel row one who is here (no unjoined partner, PM64 partner or Pixl shown)
 * and everyone here on the wheel. "[stress] FAIL" lines; "[stress] done: N swaps, F failures" at the end. */
static unsigned sStressRng;
static int sStressLeft = -1, sStressDone, sStressFails, sStressPolls, sStressJoined = -1;
static int sStressOut, sStressHost, sStressLook; /* the last swap's: partner to be out (-1 any), host and look (-1 none) */
static int sStressMember; /* the member a wheel pick of Luigi's partners should have worn on its host (0 none) */
static const char* sStressWay = "";

static unsigned stressRand(unsigned n) {
    sStressRng = sStressRng * 1103515245u + 12345u;
    return n != 0 ? (sStressRng >> 8) % n : 0;
}

static void stressFail(const char* what, int a, int b) {
    sStressFails++;
    printf("[stress] FAIL swap %d (%s): %s (%d, %d)\n", sStressDone, sStressWay, what, a, b);
    fflush(stdout);
}

static int stressJoinedMask(const PouchData* pouch) {
    int i, m = 0;
    for (i = 1; i <= 7; i++) {
        m |= (pouch->partyData[i].flags & POUCH_PARTY_FLAG_JOINED) ? 1 << i : 0;
    }
    return m;
}

static int stressHere(const PouchData* pouch, int host) {
    return host >= 1 && host <= 7 && here(pouch, host);
}

static void stressCheck(const PouchData* pouch, int current) {
    int set, ids[64], n, i, cur, k, p;
    if (stressJoinedMask(pouch) != sStressJoined) {
        stressFail("joined partners changed", sStressJoined, stressJoinedMask(pouch));
        sStressJoined = stressJoinedMask(pouch);
    }
    if (current != 0 && !stressHere(pouch, current) && !portLuigiEngineCarried(current)) {
        /* (one of Luigi's partners may be out on a host who hasn't joined: superluigi.h, sec. 1.3a) */
        stressFail("partner out hasn't joined (or is away)", current, pouch->partyData[current].flags);
    }
    if (sStressOut > 0 && current != sStressOut) {
        stressFail("partner out isn't the one picked", sStressOut, current);
    }
    if (sStressHost > 0 && sStressLook >= 0 && portPartnerLookNow(sStressHost) != sStressLook) {
        stressFail("look picked isn't worn", sStressLook, portPartnerLookNow(sStressHost));
    }
    if (sStressHost > 0 && sStressMember > 0 && portMemberWorn(sStressHost) != sStressMember) {
        stressFail("Luigi's partner picked isn't worn", sStressMember, portMemberWorn(sStressHost));
    }
    for (i = 1; i <= 7; i++) {
        int looks[PORT_LOOKS_MAX];
        const int m = portPartnerLooks(i, looks, PORT_LOOKS_MAX);
        for (k = 0; stressHere(pouch, i) && k < m; k++) {
            if (looks[k] == 0 && portPm64SlotStandIn(i)) {
                stressFail("an unjoined partner's own look offered", i, 0);
            }
            if (looks[k] > PORT_LOOK_LUIGI) {
                /* (each game's partners on their own page and set: never among a TTYD partner's looks) */
                stressFail("a Luigi's partner offered among a partner's looks", i, looks[k]);
            } else if (looks[k] > PORT_LOOK_PIXL && portSpmPixlHost(looks[k] - PORT_LOOK_PIXL) != i) {
                stressFail("a Pixl offered on another's place", i, looks[k]);
            }
        }
    }
    for (set = 0; set < PORT_WHEEL_SETS; set++) {
        int seen[64] = {0};
        n = portPartnerWheelSetList(set, ids, 64, &cur);
        for (i = 0; i < n; i++) {
            const int id = ids[i];
            int host = id;
            if (id > LUIGI_WHEEL_BASE) {
                const int m = portMemberOfLuigi(id - LUIGI_WHEEL_BASE);
                host = portMemberEngine(m);
                if (!portMemberJoined(m) || !portMemberAvailable(m)) {
                    stressFail("wheel shows a Luigi's partner who hasn't joined", id, m);
                }
            } else if (id > PORT_PIXL_WHEEL_BASE) {
                host = portSpmPixlHost(id - PORT_PIXL_WHEEL_BASE);
                if (!portSpmPixlAvailable(id - PORT_PIXL_WHEEL_BASE) || portPm64SlotStandIn(host)) {
                    stressFail("wheel shows a Pixl whose partner hasn't joined", id, host);
                }
            } else if (id >= PM64_WHEEL_BASE) {
                host = portPm64PartnerHost(id - PM64_WHEEL_BASE);
            } else if (portPm64SlotStandIn(id)) {
                stressFail("wheel shows an unjoined partner", id, set);
            }
            if (!stressHere(pouch, host)) {
                stressFail("wheel row's partner isn't here", id, host);
            }
            if (id >= 0 && id < 64) {
                seen[id] = 1;
            }
        }
        for (i = 1; i <= 7 && set == PORT_WHEEL_SET_TTYD; i++) {
            if (stressHere(pouch, i) && !portPm64SlotStandIn(i) && !seen[i]) {
                stressFail("joined partner missing from the wheel", i, set);
            }
        }
        for (p = 1; p < PM64_PARTNER_COUNT && set == PORT_WHEEL_SET_PM64; p++) {
            if (portPm64PartnerAvailable(p) && !seen[PM64_WHEEL_BASE + p]) {
                stressFail("PM64 partner met missing from the wheel", p, set);
            }
        }
        for (k = 1; k <= PORT_SPM_PIXLS && set == PORT_WHEEL_SET_PIXLS; k++) {
            if (portSpmPixlAvailable(k) && stressHere(pouch, portSpmPixlHost(k)) && !seen[PORT_PIXL_WHEEL_BASE + k]) {
                stressFail("Pixl missing from the wheel", k, set);
            }
        }
        for (k = 1; k < PORT_SL_FRIENDS && set == PORT_WHEEL_SET_LUIGI; k++) {
            if (portMemberAvailable(portMemberOfLuigi(k)) && !seen[LUIGI_WHEEL_BASE + k]) {
                stressFail("joined Luigi's partner missing from the wheel", k, set);
            }
        }
    }
}

/* a joined partner here, at random (0 none) */
static int stressPickHere(const PouchData* pouch) {
    int ids[8], n = 0, i;
    for (i = 1; i <= 7; i++) {
        if (stressHere(pouch, i)) {
            ids[n++] = i;
        }
    }
    return n > 0 ? ids[stressRand((unsigned)n)] : 0;
}

int portPartnerStressPoll(int current) {
    PouchData* pouch = pouchGetPtr();
    int host, look, n, ids[64], cur, set;
    if (sStressLeft < 0) {
        const char* v = getenv("TTYD_PARTNER_STRESS");
        const char* c = v != NULL ? strchr(v, ',') : NULL;
        sStressLeft = v != NULL && c != NULL ? atoi(c + 1) : 0;
        sStressRng = v != NULL ? (unsigned)strtoul(v, NULL, 10) : 0;
        if (sStressLeft > 0) {
            portSpmPixlDeclare(); /* (the Pixls' places, as on Aurora) */
        }
    }
    if (sStressLeft <= 0 || pouch == NULL || marioGetPtr() == NULL || marioGetPtr()->characterId != 0 ||
        ++sStressPolls < 12) {
        return 0;
    }
    sStressPolls = 0;
    if (sStressJoined < 0) {
        const char* v = getenv("TTYD_PARTNER_STRESS");
        if (v != NULL && strstr(v, ",watt") != NULL && !(pouch->partyData[7].flags & POUCH_PARTY_FLAG_JOINED)) {
            /* <seed>,<swaps>,watt: Watt alone in Ms. Mowz's slot, as the Aurora build's stand-in leaves a save after
               chapter 4 without her (pm64_partner_pc.c standInFrame: GSW 2019 bit 7, her slot's joined flag, Watt
               worn on it; the headless build has no PM64 field frame to do it) */
            swByteSet(PORT_GSW_PM64_LAST, swByteGet(PORT_GSW_PM64_LAST) | 0x80);
            swByteSet(PORT_GSW_PM64_LAST - 1, 5);
            pouch->partyData[7].flags |= POUCH_PARTY_FLAG_JOINED;
            printf("[stress] Watt alone in Ms. Mowz's slot\n");
        }
        sStressJoined = stressJoinedMask(pouch);
        sStressOut = sStressHost = 0;
        sStressLook = -1;
        printf("[stress] start: joined 0x%02x, partner %d out\n", sStressJoined, current);
        fflush(stdout);
    }
    stressCheck(pouch, current);
    if (sStressDone >= sStressLeft) {
        printf("[stress] done: %d swaps, %d failures\n", sStressDone, sStressFails);
        fflush(stdout);
        sStressLeft = 0;
        return 0;
    }
    sStressDone++;
    sStressOut = -1;
    sStressHost = 0;
    sStressLook = -1;
    sStressMember = 0;
    switch (stressRand(4)) {
        case 0: /* the wheel: a set, one of its rows */
            set = (int)stressRand(PORT_WHEEL_SETS);
            n = portPartnerWheelSetList(set, ids, 64, &cur);
            if (n == 0) {
                set = PORT_WHEEL_SET_TTYD;
                n = portPartnerWheelSetList(set, ids, 64, &cur);
            }
            sStressWay = set == PORT_WHEEL_SET_TTYD  ? "wheel TTYD"
                         : set == PORT_WHEEL_SET_PM64 ? "wheel PM64"
                         : set == PORT_WHEEL_SET_PIXLS ? "wheel Pixl"
                                                       : "wheel Luigi";
            if (n == 0) {
                return 0;
            }
            look = ids[stressRand((unsigned)n)];
            if (look > LUIGI_WHEEL_BASE) {
                sStressMember = portMemberOfLuigi(look - LUIGI_WHEEL_BASE);
                sStressHost = portMemberEngine(sStressMember);
                sStressLook = -1; /* (the member worn is checked: sStressMember) */
            } else if (look > PORT_PIXL_WHEEL_BASE) {
                sStressHost = portSpmPixlHost(look - PORT_PIXL_WHEEL_BASE);
                sStressLook = PORT_LOOK_PIXL + look - PORT_PIXL_WHEEL_BASE;
            } else if (look >= PM64_WHEEL_BASE) {
                sStressHost = portPm64PartnerHost(look - PM64_WHEEL_BASE);
                sStressLook = look - PM64_WHEEL_BASE;
            } else {
                sStressHost = look;
                sStressLook = 0;
            }
            sStressOut = sStressHost;
            printf("[stress] %d: %s pick %d\n", sStressDone, sStressWay, look);
            fflush(stdout);
            return look;
        case 1: /* the Party tab's Y on a partner's row (winPartyMain's path) */
            sStressWay = "Party tab Y";
            host = stressPickHere(pouch);
            look = host > 0 ? portPartnerLookNext(host) : -1;
            sStressOut = current;
            if (look >= 0) {
                portPartnerLookWear(host, look);
                sStressHost = host;
                sStressLook = look;
            }
            printf("[stress] %d: %s on %d: look %d\n", sStressDone, sStressWay, host, look);
            fflush(stdout);
            return 0;
        case 2: /* the Party tab's swap: a partner out, its look kept */
            sStressWay = "Party tab swap";
            host = stressPickHere(pouch);
            sStressOut = host > 0 ? host : current;
            printf("[stress] %d: %s to %d\n", sStressDone, sStressWay, host);
            fflush(stdout);
            if (host > 0 && host != current) {
                portQuickSwapPickCoop(host); /* (a plain swap, the look kept: not the wheel's TTYD pick) */
            }
            return 0;
        default: { /* a battle's Change Partner row (_btlcmd_MakePartyTable's rows): its look put on, then it out */
            int looks[PORT_LOOKS_MAX + PM64_PARTNER_COUNT], m = 0, kind, k;
            sStressWay = "battle Change Partner";
            host = stressPickHere(pouch);
            if (host <= 0) {
                return 0;
            }
            for (kind = UNIT_GOOMBELLA; kind < UNIT_MS_MOWZ && BattleTransPartyId((BattleUnitType)kind) != host; kind++) {
            }
            if (!portPm64SlotStandIn(host)) {
                looks[m++] = PM64_LOOK_TTYD; /* (the battle shows no row of an unjoined Ms. Mowz's) */
            }
            for (k = 1; k < PM64_PARTNER_COUNT; k++) {
                if (portPm64PartnerHost(k) == host && portPm64PartnerAvailable(k)) {
                    looks[m++] = k;
                }
            }
            for (k = 1; k <= portSpmPixlCountOn(host) && PM64_LOOK_PIXL + k < PM64_LOOK_TTYD; k++) {
                if (portSpmPixlAvailable(portSpmPixlNthOn(host, k))) {
                    looks[m++] = PM64_LOOK_PIXL + k;
                }
            }
            if (m == 0) {
                return 0;
            }
            look = looks[stressRand((unsigned)m)];
            portPm64BattleChangeKind(PM64_BTL_KIND(kind, look));
            sStressHost = host;
            sStressLook = look == PM64_LOOK_TTYD ? 0
                          : look > PM64_LOOK_PIXL ? PORT_LOOK_PIXL + portSpmPixlNthOn(host, look - PM64_LOOK_PIXL)
                                                  : look;
            sStressOut = host;
            printf("[stress] %d: %s: %d's row look %d\n", sStressDone, sStressWay, host, look);
            fflush(stdout);
            if (host != current) {
                portQuickSwapPickCoop(host); /* (the unit swapped in, its look as put on) */
            }
            return 0;
        }
    }
}
