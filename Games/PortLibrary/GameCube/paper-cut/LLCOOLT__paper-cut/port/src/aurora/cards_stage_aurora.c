/* Tattle cards 2.0 (the Lab "cards_stage"; port/include/port/party.h): the duel as a show on the battle stage.
 *
 * A duel asked for (a Westside card player, the Modes page, the second controller, online) goes to a map of its
 * own in Rogueport's area ("gor_td", the harbour's files), whose script starts a battle on Lord Crump's prologue
 * stage, the curtain and the audience with it, with no enemies (curtain_call_aurora.c's recipe). The battle's
 * turns never start (BattleSequenceManager held at its step 2); the duel runs in their place, and the battle ends
 * interrupted (nothing counted) to go back to the room it was asked from.
 *
 * The rules: two duelists of 10 HP. Star Power grows by one a turn up to 5 and
 * fills each turn; a card costs its stars (portCardStars). The deck is the built one twice over, shuffled; a hand
 * of 3 (the second player 4), one more each turn, 6 at most. Three rows a side; a card played stands in an empty
 * row as the enemy's own model, walking on. "Curtain!" ends a turn: each unit that was already on stage attacks
 * across its row, back first: Attack less Defense (0 at least), the duelist when the row across is empty. Its
 * abilities are its kind's own (tattle_card_traits_gen.c). Down to 0 HP loses; after each side's 8th turn the
 * higher HP wins.
 *
 * The state (Duel) is all the duel is: the host's game plays it and sends it whole (online: PORT_PARTY_CARDS,
 * its size telling it from the old duel's), a guest's goes to its own stage and draws it, sending its presses.
 * What is drawn (the models, their walks and hits) follows the state's events (fx, numbered). */
#include "port/party.h"
#include "port/cards_journey.h"
#include "port/pm64_enemy.h"
#include "port/spm_foes.h"
#include "port/enemy_variant.h"
#include "port/achievements.h"
#include "port/costume.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/platform.h"
#include "port/hook_list.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "battle/battle_disp.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_unit.h"
#include "data/mapdata.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "eff/eff_damage_star.h"
#include "eff/eff_hit.h"
#include "eff/eff_kemuri.h"
#include "eff/eff_miss_star.h"
#include "eff/eff_small_star.h"
#include "icon_ids.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "party.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "unit/unit_mario.h"
#include "win/win_log.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */
s32 portStatusIconId(s32 statusType);                               /* battle_status_icon.c */
void portCoopNotice(const char* english);                           /* second_player_pc.c */

#define TD_MAP "gor_td"
#define TD_FILES "gor_00"
#define TD_AREA "gor"
#define TD_SETUP 2 /* btlsetup_gor_tbl's Lord Crump in the prologue: his stage, the curtain and the audience */

#define HP_START 10
#define ROWS 3
#define HAND_MAX 6
#define DECK_MAX 16
#define LAST_TURN 8 /* each side's */
#define SP_MAX 5
#define FX_RING 8
#define NET_MAGIC 0x54435632u /* "TCV2" */

/* --- the state --------------------------------------------------------------------------------- */

typedef struct Unit {
    short card; /* 0: an empty row */
    signed char hp, maxHp, atk, def;
    signed char burn, poison, stun, charge, faded, fresh;
} Unit;

typedef struct Side {
    short deck[DECK_MAX];
    short hand[HAND_MAX];
    signed char deckN, deckAt, handN, hp, sp, spMax, turns;
    signed char pad;    /* the controller playing it, -1 the computer, 2 online player 2 */
    signed char cursor; /* the hand's (handN: Curtain!) */
    signed char mode;   /* 0 the hand, 1 a row for the card picked */
    signed char row;    /* the row's cursor */
    signed char fallen, bestHit, plays;
    Unit rows[ROWS];
} Side;

enum { PH_OFF, PH_INTRO, PH_START, PH_MAIN, PH_ATTACK, PH_OVER };
enum { FX_NONE, FX_PLAY, FX_HIT, FX_MISS, FX_SPIKE, FX_FALL, FX_TICK, FX_FACE, FX_STUNNED };

typedef struct Fx {
    unsigned short seq;
    signed char kind, side, row, target, amount, what; /* target: the row hit, -1 the duelist */
} Fx;

typedef struct Duel {
    unsigned magic;
    signed char phase, active, opponent, winner, step, halfTurns, prize, pad_;
    short clock;
    unsigned short fxSeq;
    Fx fx[FX_RING];
    Side side[2];
    unsigned long long rand;
} Duel;

static Duel sD;
static int sRemote;    /* a guest: the host's duel, drawn here */
static int sGuestLeft; /* a guest that left the host's duel: not shown again until it is over */
static int sEndOwed;   /* the host: a duel against player 2 ended with no link in the room: its end said on relinking */

/* --- the cards' numbers and abilities ------------------------------------------------------------ */

unsigned portCardTraits(int unit) {
    int i, n = 0;
    unsigned all = 0, out = 0;
    if (portCardsJourneyIndex(unit) >= 0) {
        return portCardsJourneyTraits(unit); /* (a card player's signature card: cards_journey.h) */
    }
    if (unit >= PORT_CARDS_PM64) {
        return 0; /* (Paper Mario 64's: their numbers only) */
    }
    for (i = 0; i < gPortCardTraitsCount; i++) {
        if (gPortCardTraits[i].unit == unit) {
            all = gPortCardTraits[i].traits;
            break;
        }
    }
    for (i = 0; i < 16 && n < 2; i++) {
        if (all & (1u << i)) {
            out |= 1u << i;
            n++;
        }
    }
    return out;
}

static unsigned traitsOf(const Unit* u) {
    return u->card > 0 ? portCardTraits(u->card) : 0;
}

static unsigned rnd(Duel* d, unsigned n) {
    d->rand = d->rand * 6364136223846793005ull + 1442695040888963407ull;
    return n > 0 ? (unsigned)(d->rand >> 33) % n : 0;
}

static void fxPush(Duel* d, int kind, int side, int row, int target, int amount, int what) {
    Fx* f = &d->fx[d->fxSeq % FX_RING];
    d->fxSeq++;
    f->seq = d->fxSeq;
    f->kind = (signed char)kind;
    f->side = (signed char)side;
    f->row = (signed char)row;
    f->target = (signed char)target;
    f->amount = (signed char)amount;
    f->what = (signed char)what;
}

/* --- the rules ------------------------------------------------------------------------------------ */

static int clampC(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

static void fall(Duel* d, int s, int r);

static void hurtUnit(Duel* d, int s, int r, int amount, int kind, int what) {
    Unit* u = &d->side[s].rows[r];
    if (u->card <= 0) {
        return;
    }
    u->hp = (signed char)(u->hp - amount);
    fxPush(d, kind, s, r, r, amount, what);
    if (u->hp <= 0) {
        fall(d, s, r);
    }
}

static void hurtDuelist(Duel* d, int s, int amount, int from) {
    Side* o = &d->side[s];
    o->hp = (signed char)(o->hp - amount < 0 ? 0 : o->hp - amount);
    fxPush(d, FX_FACE, s, from, -1, amount, 0);
}

static void fall(Duel* d, int s, int r) {
    Unit* u = &d->side[s].rows[r];
    const unsigned t = traitsOf(u);
    u->card = 0;
    d->side[s].fallen++;
    fxPush(d, FX_FALL, s, r, r, 0, 0);
    if (t & PORT_CARD_TRAIT_BLAST) {
        /* (a blast's 2 across: a unit there, else the duelist) */
        Unit* across = &d->side[1 - s].rows[r];
        if (across->card > 0) {
            hurtUnit(d, 1 - s, r, 2, FX_HIT, PORT_CARD_TRAIT_BLAST);
        } else {
            hurtDuelist(d, 1 - s, 2, r);
        }
    }
}

/* side s's unit in row r attacks */
static void attack(Duel* d, int s, int r) {
    Side* me = &d->side[s];
    Side* them = &d->side[1 - s];
    Unit* u = &me->rows[r];
    Unit* v = &them->rows[r];
    const unsigned t = traitsOf(u);
    int dmg;
    if (u->card <= 0 || u->fresh) {
        return;
    }
    if (u->stun > 0) {
        u->stun--;
        fxPush(d, FX_STUNNED, s, r, r, 0, 0);
        return;
    }
    dmg = u->atk + u->charge;
    if (v->card <= 0 || ((t & PORT_CARD_TRAIT_FLYING) && !(traitsOf(v) & PORT_CARD_TRAIT_FLYING))) {
        hurtDuelist(d, 1 - s, dmg, r);
        me->bestHit = (signed char)(dmg > me->bestHit ? dmg : me->bestHit);
        return;
    }
    if ((traitsOf(v) & PORT_CARD_TRAIT_FADE) && !v->faded) {
        v->faded = 1;
        fxPush(d, FX_MISS, 1 - s, r, r, 0, PORT_CARD_TRAIT_FADE);
        return;
    }
    if (!(t & PORT_CARD_TRAIT_PIERCE)) {
        dmg -= v->def;
    }
    dmg = dmg < 0 ? 0 : dmg;
    me->bestHit = (signed char)(dmg > me->bestHit ? dmg : me->bestHit);
    {
        const unsigned vt = traitsOf(v);
        if (t & PORT_CARD_TRAIT_FIERY) {
            v->burn = 2;
        }
        if (t & (PORT_CARD_TRAIT_ICY | PORT_CARD_TRAIT_SLEEPY)) {
            v->stun = 1;
        }
        if (t & PORT_CARD_TRAIT_POISON) {
            v->poison = 1;
        }
        hurtUnit(d, 1 - s, r, dmg, FX_HIT, (int)(t & (PORT_CARD_TRAIT_FIERY | PORT_CARD_TRAIT_ICY |
                                                       PORT_CARD_TRAIT_SLEEPY | PORT_CARD_TRAIT_POISON)));
        if ((vt & (PORT_CARD_TRAIT_SPIKY | PORT_CARD_TRAIT_SHOCK)) && u->card > 0) {
            hurtUnit(d, s, r, 1, FX_SPIKE, (int)(vt & (PORT_CARD_TRAIT_SPIKY | PORT_CARD_TRAIT_SHOCK)));
        }
    }
}

static int over(const Duel* d) {
    return d->side[0].hp <= 0 || d->side[1].hp <= 0;
}

static void decide(Duel* d) {
    const int a = d->side[0].hp, b = d->side[1].hp;
    d->winner = (signed char)(a > b ? 0 : b > a ? 1 : -1);
    d->phase = PH_OVER;
    d->clock = 0;
}

static void draw(Duel* d, int s) {
    Side* p = &d->side[s];
    if (p->deckAt < p->deckN && p->handN < HAND_MAX) {
        p->hand[p->handN++] = p->deck[p->deckAt++];
    }
}

static int canPlay(const Duel* d, int s, int h, int r);

/* the start of side s's turn: its Star Power, its units' statuses, a card */
static void turnStart(Duel* d, int s) {
    Side* p = &d->side[s];
    int r;
    p->turns++;
    p->spMax = (signed char)clampC(p->turns, 1, SP_MAX);
    p->sp = p->spMax;
    p->plays = 0;
    for (r = 0; r < ROWS; r++) {
        Unit* u = &p->rows[r];
        if (u->card <= 0) {
            continue;
        }
        u->fresh = 0;
        if (traitsOf(u) & PORT_CARD_TRAIT_CHARGE) {
            u->charge = (signed char)clampC(u->charge + 1, 0, 2);
        }
        if (u->burn > 0) {
            u->burn--;
            hurtUnit(d, s, r, 1, FX_TICK, PORT_CARD_TRAIT_FIERY);
        }
        if (u->card > 0 && u->poison > 0) {
            hurtUnit(d, s, r, 1, FX_TICK, PORT_CARD_TRAIT_POISON);
        }
    }
    draw(d, s);
    p->mode = 0;
    /* the cursor on the first card that can be played (Curtain! only when none can): left on Curtain! by the last
       turn's end, the turn's first A ended it again with cards in hand (grad lead #9, 11-19) */
    p->cursor = (signed char)p->handN;
    for (r = 0; r < p->handN && p->cursor == p->handN; r++) {
        int row;
        for (row = 0; row < ROWS; row++) {
            if (canPlay(d, s, r, row)) {
                p->cursor = (signed char)r;
                break;
            }
        }
    }
}

static int cardCost(int card) {
    const int s = portCardStars(card);
    return s < 1 ? 1 : s;
}

static int canPlay(const Duel* d, int s, int h, int r) {
    const Side* p = &d->side[s];
    return h >= 0 && h < p->handN && r >= 0 && r < ROWS && p->rows[r].card <= 0 && cardCost(p->hand[h]) <= p->sp;
}

static void play(Duel* d, int s, int h, int r) {
    Side* p = &d->side[s];
    Unit* u = &p->rows[r];
    const PortCardStats c = portCardStats(p->hand[h]);
    int i;
    memset(u, 0, sizeof(*u));
    u->card = p->hand[h];
    u->hp = u->maxHp = (signed char)clampC(c.hp, 1, 99);
    u->atk = (signed char)clampC(c.atk, 0, 99);
    u->def = (signed char)clampC(c.def, 0, 99);
    u->fresh = 1;
    p->sp = (signed char)(p->sp - cardCost(u->card));
    for (i = h; i + 1 < p->handN; i++) {
        p->hand[i] = p->hand[i + 1];
    }
    p->handN--;
    p->plays++;
    p->cursor = (signed char)clampC(p->cursor, 0, p->handN);
    p->mode = 0;
    fxPush(d, FX_PLAY, s, r, r, 0, 0);
}

/* the attacks of side s, all at once (the computer's look ahead; the shown duel steps them) */
static void attackAll(Duel* d, int s) {
    int r;
    for (r = 0; r < ROWS && !over(d); r++) {
        attack(d, s, r);
    }
}

/* --- the computer -------------------------------------------------------------------------------- */

static int unitValue(const Unit* u) {
    return u->card > 0 ? 2 * (u->atk + u->charge) + u->hp + 2 * u->def + (u->fresh ? 0 : 1) : 0;
}

static int judge(const Duel* d, int s) {
    int r, v = 3 * (d->side[s].hp - d->side[1 - s].hp);
    if (d->side[1 - s].hp <= 0) {
        return 10000;
    }
    if (d->side[s].hp <= 0) {
        return -10000;
    }
    for (r = 0; r < ROWS; r++) {
        v += unitValue(&d->side[s].rows[r]) - unitValue(&d->side[1 - s].rows[r]);
    }
    return v;
}

/* the board after this turn's attacks and the other's reply */
static int lookAhead(const Duel* now, int s) {
    static Duel sCopy;
    int r;
    sCopy = *now;
    attackAll(&sCopy, s);
    for (r = 0; r < ROWS; r++) {
        sCopy.side[1 - s].rows[r].fresh = 0;
    }
    attackAll(&sCopy, 1 - s);
    return judge(&sCopy, s);
}

/* the computer's next play (1, *h and *r) or Curtain! (0) */
static int aiChoose(Duel* d, int s, int* outH, int* outR) {
    static Duel sTry;
    const int level = d->opponent; /* 0 rookie .. 2 champion */
    const int noise = level == 0 ? 12 : level == 1 ? 4 : 0;
    const int maxPlays = level == 0 ? 1 : level == 1 ? 2 : HAND_MAX;
    int best = lookAhead(d, s) + (noise ? (int)rnd(d, (unsigned)noise) : 0), found = 0, h, r;
    if (d->side[s].plays >= maxPlays) {
        return 0;
    }
    for (h = 0; h < d->side[s].handN; h++) {
        for (r = 0; r < ROWS; r++) {
            int v;
            if (!canPlay(d, s, h, r)) {
                continue;
            }
            sTry = *d;
            play(&sTry, s, h, r);
            v = lookAhead(&sTry, s) + 1 + (noise ? (int)rnd(d, (unsigned)noise) : 0);
            if (v > best) {
                best = v;
                *outH = h;
                *outR = r;
                found = 1;
            }
        }
    }
    return found;
}

/* --- the flow ------------------------------------------------------------------------------------ */

#define T_INTRO 100
#define T_START 50
#define T_PLAY 46
#define T_ROW 48

static void shuffleDeck(Duel* d, Side* p, int n, const int* deck) {
    int i;
    p->deckN = 0;
    for (i = 0; i < n * 2 && p->deckN < DECK_MAX; i++) {
        p->deck[p->deckN++] = (short)deck[i % n];
    }
    for (i = p->deckN - 1; i > 0; i--) {
        const int k = (int)rnd(d, (unsigned)i + 1);
        const short t = p->deck[i];
        p->deck[i] = p->deck[k];
        p->deck[k] = t;
    }
}

static void duelSetup(int opponent, int n, const int* deck, unsigned long long seed) {
    int k, i;
    int theirs[PORT_CARDS_DECK];
    memset(&sD, 0, sizeof(sD));
    sEndOwed = 0;
    sD.magic = NET_MAGIC;
    sD.opponent = (signed char)opponent;
    sD.winner = -1;
    sD.rand = seed | 1u;
    shuffleDeck(&sD, &sD.side[0], n, deck);
    if (opponent < PORT_DUEL_PLAYER) {
        const int m = portCardsDealt(opponent, theirs, seed);
        shuffleDeck(&sD, &sD.side[1], m > 0 ? m : n, m > 0 ? theirs : deck);
    } else {
        shuffleDeck(&sD, &sD.side[1], n, deck); /* (two players: the same deck, each shuffled) */
    }
    for (k = 0; k < 2; k++) {
        sD.side[k].hp = HP_START;
        sD.side[k].pad = (signed char)(k == 0 ? 0 : opponent < PORT_DUEL_PLAYER ? -1
                                               : portStateSyncPartyRole() == 1 ? 2 : 1);
        for (i = 0; i < 3 + k; i++) {
            draw(&sD, k);
        }
    }
    if (getenv("TTYD_CARDS_AUTO") != NULL) {
        sD.side[0].pad = -1; /* (tests and clips: the computer plays both sides) */
    }
    sD.phase = PH_INTRO;
}

/* one frame of the duel's own clock (the host's, or the game's own) */
static void humanInput(Duel* d, int s, unsigned short cmd);
static unsigned short sideCommand(int s);

static void duelStep(void) {
    Duel* d = &sD;
    Side* p = &d->side[d->active];
    d->clock++;
    switch (d->phase) {
    case PH_INTRO:
        if (d->clock >= T_INTRO) {
            d->phase = PH_START;
            d->clock = 0;
            turnStart(d, d->active);
        }
        break;
    case PH_START:
        if (over(d)) {
            decide(d);
        } else if (d->clock >= T_START) {
            d->phase = PH_MAIN;
            d->clock = 0;
        }
        break;
    case PH_MAIN:
        if (d->clock < T_PLAY && p->plays > 0) {
            break; /* (the card just played walks on) */
        }
        if (p->pad < 0) {
            int h = 0, r = 0;
            if (d->clock < 40) {
                break; /* (the computer "thinks") */
            }
            if (aiChoose(d, d->active, &h, &r)) {
                play(d, d->active, h, r);
                d->clock = 0;
            } else {
                d->phase = PH_ATTACK;
                d->step = 0;
                d->clock = 0;
            }
        } else {
            humanInput(d, d->active, sideCommand(d->active));
        }
        break;
    case PH_ATTACK:
        if (d->clock == 1) {
            /* (a row with no unit ready to attack takes no time) */
            while (d->step < ROWS && (p->rows[d->step].card <= 0 || p->rows[d->step].fresh)) {
                d->step++;
            }
            if (d->step < ROWS) {
                attack(d, d->active, d->step);
            }
        }
        if (d->step >= ROWS || d->clock >= T_ROW) {
            d->step++;
            d->clock = 0;
            if (over(d)) {
                decide(d);
            } else if (d->step >= ROWS) {
                d->halfTurns++;
                if (d->halfTurns >= LAST_TURN * 2) {
                    decide(d);
                } else {
                    d->active = (signed char)(1 - d->active);
                    d->phase = PH_START;
                    turnStart(d, d->active);
                }
            }
        }
        break;
    default:
        break;
    }
}

/* --- input: each side's command this frame ------------------------------------------------------- */

/* a command word: the pad's buttons, or a pointer's pick: CMD_POINT | (CMD_HOVER) | target */
#define CMD_POINT 0x8000u
#define CMD_HOVER 0x4000u
#define TGT_ROW 8      /* 8..10 a row */
#define TGT_CURTAIN 15 /* the Curtain! key */

static unsigned short sPointCmd; /* this frame's pointer pick (this screen's) */
static unsigned short sGuestCmd; /* online: player 2's, from their game */
static int sLookAte;             /* this frame's press went to looking at the stage (lookInput): no further */

static int localSide(void); /* the side this screen plays (-1 none) */

static unsigned short sideCommand(int s) {
    const Side* p = &sD.side[s];
    unsigned short c = 0;
    if (p->pad == 2) {
        c = sGuestCmd;
        sGuestCmd = 0;
        return c;
    }
    if (p->pad >= 0 && !(sLookAte && localSide() == s)) {
        c = portPartyPressed(p->pad);
    }
    if (sPointCmd != 0 && (localSide() == s || (sD.opponent == PORT_DUEL_PLAYER && p->pad >= 0 && p->pad < 2))) {
        c = sPointCmd; /* (the pointer is the turn's player's: both share it on one screen) */
    }
    return c;
}

static void humanInput(Duel* d, int s, unsigned short cmd) {
    Side* p = &d->side[s];
    int i;
    if (cmd == 0) {
        return;
    }
    if (cmd & CMD_POINT) {
        const int t = cmd & 0xF;
        if (t < HAND_MAX && t < p->handN) {
            if (cmd & CMD_HOVER) {
                if (p->mode == 0 && p->cursor != t) {
                    p->cursor = (signed char)t;
                    portUiSfx(PORT_UI_SFX_MOVE);
                }
                return;
            }
            p->cursor = (signed char)t;
            cmd = PAD_BUTTON_A;
            p->mode = 0;
        } else if (t >= TGT_ROW && t < TGT_ROW + ROWS) {
            if (p->mode != 1) {
                return;
            }
            p->row = (signed char)(t - TGT_ROW);
            if (cmd & CMD_HOVER) {
                return;
            }
            cmd = PAD_BUTTON_A;
        } else if (t == TGT_CURTAIN) {
            if (cmd & CMD_HOVER) {
                if (p->mode == 0) {
                    p->cursor = p->handN;
                }
                return;
            }
            p->mode = 0;
            p->cursor = p->handN;
            cmd = PAD_BUTTON_A;
        } else {
            return;
        }
    }
    if (cmd & PAD_BUTTON_Y) {
        p->mode = 0;
        p->cursor = p->handN;
        cmd = PAD_BUTTON_A;
    }
    if (p->mode == 0) {
        if (cmd & (PAD_BUTTON_LEFT | PAD_BUTTON_UP)) {
            p->cursor = (signed char)((p->cursor + p->handN) % (p->handN + 1));
            portUiSfx(PORT_UI_SFX_MOVE);
        } else if (cmd & (PAD_BUTTON_RIGHT | PAD_BUTTON_DOWN)) {
            p->cursor = (signed char)((p->cursor + 1) % (p->handN + 1));
            portUiSfx(PORT_UI_SFX_MOVE);
        } else if (cmd & PAD_BUTTON_A) {
            if (p->cursor >= p->handN) {
                portUiSfx(PORT_UI_SFX_OK);
                d->phase = PH_ATTACK;
                d->step = 0;
                d->clock = 0;
                printf("[cards2] side %d: curtain (turn %d)\n", s, p->turns);
                fflush(stdout);
                return;
            }
            for (i = 0; i < ROWS && !canPlay(d, s, p->cursor, i); i++) {
            }
            if (i >= ROWS) {
                portUiSfx(PORT_UI_SFX_CANT);
                return;
            }
            p->mode = 1;
            if (!canPlay(d, s, p->cursor, p->row)) {
                p->row = (signed char)i;
            }
            portUiSfx(PORT_UI_SFX_OK);
        }
        return;
    }
    if (cmd & PAD_BUTTON_B) {
        p->mode = 0;
        portUiSfx(PORT_UI_SFX_BACK);
    } else if (cmd & (PAD_BUTTON_UP | PAD_BUTTON_DOWN | PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
        const int step = (cmd & (PAD_BUTTON_UP | PAD_BUTTON_LEFT)) ? ROWS - 1 : 1;
        for (i = 0; i < ROWS; i++) {
            p->row = (signed char)((p->row + step) % ROWS);
            if (p->rows[p->row].card <= 0) {
                break;
            }
        }
        portUiSfx(PORT_UI_SFX_MOVE);
    } else if (cmd & PAD_BUTTON_A) {
        if (canPlay(d, s, p->cursor, p->row)) {
            printf("[cards2] side %d plays %s in row %d\n", s, portCardsName(p->hand[p->cursor]), p->row);
            fflush(stdout);
            play(d, s, p->cursor, p->row);
            d->clock = 0;
            portUiSfx(PORT_UI_SFX_OK);
        } else {
            portUiSfx(PORT_UI_SFX_CANT);
        }
    }
}

static int sDecided; /* the duel begun last is decided (portCardsStageTest) */

int portCardsStageTest(int s, int what) {
    const Side* p;
    int r, h, any;
    if (sDecided || what == 2) {
        return sDecided;
    }
    if (s < 0 || s > 1 || sD.phase != PH_MAIN || sD.active != s) {
        return 0;
    }
    p = &sD.side[s];
    if (p->pad < 0 || (p->plays > 0 && sD.clock < T_PLAY)) {
        return 0; /* (the computer's side, or the card just played still walking on: keys not read) */
    }
    if (what == 0) {
        return 1;
    }
    if (p->mode != 0) {
        return 0;
    }
    if (what == 3) {
        return p->cursor == p->handN; /* (the Curtain! key chosen) */
    }
    for (h = 0, any = 0; h < p->handN && !any; h++) {
        for (r = 0; r < ROWS && !any; r++) {
            any = canPlay(&sD, s, h, r);
        }
    }
    if (!any) {
        return 1; /* (nothing in the hand it can play: no card to walk to, the turn's Curtain is all) */
    }
    if (p->cursor < 0 || p->cursor >= p->handN) {
        return 0;
    }
    for (r = 0; r < ROWS; r++) {
        if (canPlay(&sD, s, p->cursor, r)) {
            return 1;
        }
    }
    return 0;
}

/* --- the stage: the map, the battle and its hooks ------------------------------------------------- */

enum { ST_OFF, ST_GOING, ST_BATTLE, ST_ENDING };
static int sStage;
static char sReturn[16];
static Vec sReturnPos; /* where Mario stood in it (put back once he's free there again, as modes_aurora.c) */
static int sReturnPosAsked;
static int sOwnBattle; /* the battle's step 2 reached: the duel shows */

int portCardsStageOn(void) {
    /* (no switch since settings merge 5: the old duel is Tattle cards' Classic duels, cards.cpp) */
    const int* classic = portSettingsFind("cards_classic");
    return portLabOn("cards_stage") && (classic == NULL || *classic == 0);
}

int portCardsStageActive(void) {
    return sStage != ST_OFF;
}

static int tdMap(void) {
    return gp != NULL && strcmp(gp->currentMapName, TD_MAP) == 0;
}

static void goToStage(void) {
    snprintf(sReturn, sizeof(sReturn), "%s", gp != NULL ? gp->currentMapName : "gor_02");
    if (strcmp(sReturn, TD_MAP) == 0) {
        snprintf(sReturn, sizeof(sReturn), "gor_02");
    }
    sStage = ST_GOING;
    sOwnBattle = 0;
    if (gp != NULL && marioGetPtr() != NULL) {
        sReturnPos = marioGetPtr()->position;
        sReturnPosAsked = 1;
    }
    printf("[cards2] to the stage from %s\n", sReturn);
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, TD_MAP, NULL);
}

/* the duel asked for, kept for a rematch (the results screen's Rematch) */
static int sLastOpp, sLastDeck[PORT_CARDS_DECK], sLastDeckN;
static unsigned long long sLastSeed;
static int sResultsShown, sRematch;

void portCardsStageBegin(int opponent, int deckCount, const int* deck, unsigned long long seed) {
    sLastOpp = opponent;
    sLastDeckN = deckCount < 0 ? 0 : deckCount > PORT_CARDS_DECK ? PORT_CARDS_DECK : deckCount;
    memcpy(sLastDeck, deck, sizeof(int) * (size_t)sLastDeckN);
    sLastSeed = seed;
    sResultsShown = 0;
    sRematch = 0;
    sRemote = 0;
    sDecided = 0;
    duelSetup(opponent, deckCount, deck, seed);
    printf("[cards2] duel against %s (%d cards each)\n", portCardsOpponent(opponent), sD.side[0].deckN);
    fflush(stdout);
    goToStage();
}

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;

USER_FUNC(evt_td_fight);
USER_FUNC(evt_td_after);

static EVT_BEGIN(td_evt)
    WAIT_FRAMES(10)
    CALL(evt_npc_entry, STRING("td_host"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("td_host"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("td_host"), 0, -1000, 0)
    CALL(evt_td_fight, STRING("td_host"), LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_npc_battle_start, STRING("td_host"))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_td_after)
    RETURN
EVT_END()

static EVT_BEGIN(td_map_init)
    SPAWN_EVENT(td_evt)
    RETURN
EVT_END()

static void goBack(void) {
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturn[0] != '\0' ? sReturn : "gor_02", NULL);
}

USER_FUNC(evt_td_fight) {
    EvtWord* args = event->args;
    NpcEntry* npc = npcNameToPtr_NoAssert((const char*)evtGetValue(event, args[0]));
    AreaData* ad = areaDataPtr(TD_AREA);
    const NpcSetupBattleInfo* tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    (void)isFirstCall;
    evtSetValue(event, args[1], 0);
    if (sStage != ST_GOING || npc == NULL || !tdMap() || tbl == NULL || tbl[TD_SETUP].select == NULL) {
        printf("[cards2] in %s with no duel: back\n", gp != NULL ? gp->currentMapName : "?");
        fflush(stdout);
        sStage = ST_OFF;
        sD.phase = PH_OFF;
        goBack();
        return EVT_RETURN_DONE;
    }
    sInfo = tbl[TD_SETUP];
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.battleFlags = NPC_BATTLE_LOSS_OK | NPC_BATTLE_NO_COINS | NPC_BATTLE_NO_HEARTS | NPC_BATTLE_NO_FLOWERS |
                        NPC_BATTLE_NO_ITEM;
    memset(&sGroup, 0, sizeof(sGroup));
    {
        static BattleUnitSetup sNoEnemy; /* (never entered: npcSetupBattleInfo reads its kind for the coins) */
        memset(&sNoEnemy, 0, sizeof(sNoEnemy));
        sNoEnemy.unitKindParams = &unitdata_Mario;
        sGroup.enemyData = &sNoEnemy;
    }
    sGroup.noItemWeight = 1;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sGroup;
    sSelect[0].stageData = tbl[TD_SETUP].select[0].stageData;
    sInfo.select = sSelect;
    npcSetupBattleInfo(npc, &sInfo);
    sStage = ST_BATTLE;
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_td_after) {
    (void)event;
    (void)isFirstCall;
    printf("[cards2] the show is over: back to %s\n", sReturn);
    fflush(stdout);
    sStage = ST_OFF;
    sD.phase = PH_OFF;
    goBack();
    return EVT_RETURN_DONE;
}

/* --- the performers: each row's unit as its enemy's own model ----------------------------------- */

#define ACTORS 10
typedef struct Actor {
    int pose; /* -1 none */
    short card;
    signed char side, row, falling, attacking, hurt, leaving, land, flash;
    const char *idle, *walk, *atk, *dmg;
    float x, z, scale, alpha, tilt, lunge, height, width, spin, sx, sy;
    int t;
} Actor;
static Actor sAct[ACTORS];
static unsigned short sFxSeen;

/* the rows: from the middle of the stage out (row 0 the inner pair, face to face), the outer ones further back; 58
   apart, so the units (brought to about 40 tall) and the plates under them stand clear of each other */
static float rowX(int side, int row) {
    const float x = 38.0f + 58.0f * (float)row;
    return side == 0 ? -x : x;
}

static float rowZ(int row) {
    return 24.0f - 30.0f * (float)row;
}

/* the model's animation whose name is its idle's with another letter (KUR_N_1 -> KUR_W_1), else the first
   one starting so */
static const char* animLike(int pose, const char* idle, char letter) {
    AnimationPoseData* d = animPoseGetAnimBaseDataPtr(pose);
    char want[64];
    const char* us;
    int i, pre;
    if (d == NULL || idle == NULL) {
        return NULL;
    }
    us = strchr(idle, '_');
    pre = us != NULL && strchr(us + 1, '_') != NULL ? (int)(us - idle) + 1 : 0;
    snprintf(want, sizeof(want), "%.*s%c_", pre, idle, letter);
    for (i = 0; i < d->animCount; i++) {
        if (strncmp(d->anims[i].name, want, strlen(want)) == 0) {
            return d->anims[i].name;
        }
    }
    return NULL;
}

/* a PM64 card's enemy (port/include/port/pm64_enemy.h: PORT_CARDS_PM64 + i), -1 another card */
static int pm64Of(int card) {
    const int i = card - PORT_CARDS_PM64;
    return card >= PORT_CARDS_PM64 && card < PORT_CARDS_JOURNEY && i < portPm64EnemyCount() &&
                   portPm64EnemyInfo(i) != NULL
               ? i
               : -1;
}

/* a Super Paper Mario card's enemy (port/include/port/spm_foes.h: PORT_CARDS_SPM + i), -1 another card */
static int spmOf(int card) {
    return portSpmFoeOfCard(card);
}

static int modelKind(int card) {
    const int i = pm64Of(card);
    if (spmOf(card) >= 0) {
        /* a Super Paper Mario card: its host kind's model, drawn as the disc's model (portSpmFoesPoseAs, each frame) */
        return portSpmFoeHost(spmOf(card));
    }
    card = portCardsHost(card); /* (a signature card stands as its host kind: cards_journey.h) */
    if (i >= 0) {
        /* a PM64 card: its host kind's model, drawn as the enemy's sprite (portPm64EnemyPoseAs, each frame) */
        return portPm64EnemyInfo(i)->host;
    }
    return card >= PORT_CARDS_PM64 ? 1 : card; /* (an unknown PM64 card: a Goomba) */
}

static void actorFree(Actor* a) {
    if (a->pose >= 0) {
        portPm64EnemyPoseAs(a->pose, -1); /* (the pose id goes back to the pool) */
        portSpmFoesPoseAs(a->pose, -1);
        animPoseRelease(a->pose);
    }
    memset(a, 0, sizeof(*a));
    a->pose = -1;
}

static void actorsForget(void) {
    int i;
    for (i = 0; i < ACTORS; i++) {
        memset(&sAct[i], 0, sizeof(sAct[i]));
        sAct[i].pose = -1;
    }
}

static void actorsFree(void) {
    int i;
    for (i = 0; i < ACTORS; i++) {
        if (sAct[i].card != 0) {
            actorFree(&sAct[i]);
        }
    }
}

static Actor* actorAt(int side, int row) {
    int i;
    for (i = 0; i < ACTORS; i++) {
        if (sAct[i].card != 0 && sAct[i].side == side && sAct[i].row == row && !sAct[i].falling) {
            return &sAct[i];
        }
    }
    return NULL;
}

static void setAnim(Actor* a, const char* name) {
    if (a->pose >= 0 && name != NULL) {
        animPoseSetAnim(a->pose, name, 1);
    }
}

static void actorEnter(int side, int row, int card) {
    const TattleEntry* t = battleGetUnitMonosiriPtr(modelKind(card));
    Actor* a = NULL;
    int i;
    for (i = 0; i < ACTORS && a == NULL; i++) {
        if (sAct[i].card == 0) {
            a = &sAct[i];
        }
    }
    if (a == NULL || t == NULL || t->modelName == NULL) {
        return;
    }
    memset(a, 0, sizeof(*a));
    a->pose = portCosmeticPoolRoom() ? animPoseEntry(t->modelName, 1) : -1;
    a->card = (short)card;
    a->side = (signed char)side;
    a->row = (signed char)row;
    a->x = (side == 0 ? -1.0f : 1.0f) * 232.0f; /* (from the wings) */
    a->z = rowZ(row);
    a->scale = 1.0f;
    a->height = 30.0f;
    a->width = 30.0f;
    a->sx = a->sy = 1.0f;
    if (a->pose >= 0) {
        AnimData* ad;
        a->idle = t->poseName;
        setAnim(a, a->idle);
        animPoseMain(a->pose);
        a->walk = animLike(a->pose, a->idle, 'W');
        a->atk = animLike(a->pose, a->idle, 'A');
        a->dmg = animLike(a->pose, a->idle, 'D');
        ad = animPoseGetAnimDataPtr(a->pose);
        if (ad != NULL) {
            const float h = ad->bboxMax.y - ad->bboxMin.y, w = ad->bboxMax.x - ad->bboxMin.x;
            const float big = h > w ? h : w;
            /* every unit about 40 across or tall: a boss brought down to a row's size, a small one (a Yux, a
               Gloomba) up to it by a third at most, so each reads at a glance next to the cards */
            a->scale = big > 1.0f ? 40.0f / big : 1.0f;
            a->scale = a->scale > 1.35f ? 1.35f : a->scale;
            a->height = h * a->scale;
            a->width = w * a->scale;
            if (pm64Of(card) >= 0) {
                /* a PM64 card: its sprite at PM64's size beside Mario, as in a battle (not its host's box) */
                a->scale = 1.0f;
                a->height = 36.0f;
                a->width = 30.0f;
                printf("[cards2] %s on stage: PM64 %s as its sprite\n", side == 0 ? "left" : "right",
                       portPm64EnemyInfo(pm64Of(card))->english);
            }
            printf("[cards2] %s on stage: %s (box %.0f x %.0f, scale %.2f; walk %s, attack %s, hurt %s)\n",
                   side == 0 ? "left" : "right", t->modelName, w, h, a->scale, a->walk ? a->walk : "-",
                   a->atk ? a->atk : "-", a->dmg ? a->dmg : "-");
            fflush(stdout);
        }
        setAnim(a, a->walk != NULL ? a->walk : a->idle);
    } else {
        printf("[cards2] %s didn't load\n", t->modelName);
        fflush(stdout);
    }
}

static void cheer(int big) {
    if (big) {
        BattleAudienceJoyEnding();
    }
    BattleAudienceJoySACLecture();
}

/* --- the show's touches: what each event adds on this screen (never in the state) -------------------- */

/* a word or number that pops up: over a unit (world: its point on the stage) or by a duelist's box */
#define POPS 8
#define POP_LIFE 54
typedef struct Pop {
    int on, t, world, side;
    float x, y, z;
    unsigned rgba;
    float size;
    char text[16];
} Pop;
static Pop sPop[POPS];
static int sHpHit[2];     /* frames left of a duelist's box shaking from a hit */
static float sShownHp[2]; /* the HP the box shows, counting down to the real one */
/* the card just played, flying from the hand (or the other's box) to its row */
#define FLY_FRAMES 18
typedef struct Fly {
    int on, t, card, side, row;
} Fly;
static Fly sFly[2];

static void popAdd(int world, int side, float x, float y, float z, unsigned rgba, float size, const char* text) {
    int i, k = 0;
    for (i = 0; i < POPS; i++) {
        if (!sPop[i].on) {
            k = i;
            break;
        }
        if (sPop[i].t > sPop[k].t) {
            k = i; /* (all up: the oldest goes) */
        }
    }
    memset(&sPop[k], 0, sizeof(sPop[k]));
    sPop[k].on = 1;
    sPop[k].world = world;
    sPop[k].side = side;
    sPop[k].x = x;
    sPop[k].y = y;
    sPop[k].z = z;
    sPop[k].rgba = rgba;
    sPop[k].size = size;
    snprintf(sPop[k].text, sizeof(sPop[k].text), "%s", text);
}

static void juiceForget(void) {
    memset(sPop, 0, sizeof(sPop));
    memset(sFly, 0, sizeof(sFly));
    sHpHit[0] = sHpHit[1] = 0;
    sShownHp[0] = sShownHp[1] = (float)HP_START;
}

/* the battle's own hit: its spark (the element's), its damage star with the number (battle_damage.c) */
static void hitEffects(const Actor* a, int side, int amount, int what) {
    const u32 seed = portRandState(); /* (the effects' randomness stays out of the game's) */
    const int type = what & PORT_CARD_TRAIT_FIERY ? 1 : what & PORT_CARD_TRAIT_SHOCK ? 2
                     : what & PORT_CARD_TRAIT_ICY ? 3 : what & PORT_CARD_TRAIT_BLAST ? 1 : 0;
    effHitEntry(type, 3, a->x, a->height * 0.6f, a->z + 4.0f, 1.0f);
    if (amount > 0) {
        effDamageStarEntry(0, amount, a->x + (side == 0 ? -8.0f : 0.0f), a->height + 10.0f, a->z + 6.0f, 10.0f,
                           side == 0 ? 30.0f : -30.0f);
    } else {
        popAdd(1, side, a->x, a->height + 14.0f, a->z, 0xFFFFFFFFu, 1.0f, "0"); /* (all of it stopped by Defense) */
    }
    portRandSetState(seed);
}

/* the events the state has that this screen hasn't shown */
static void fxShow(void) {
    int n;
    if ((unsigned short)(sD.fxSeq - sFxSeen) > FX_RING) {
        sFxSeen = (unsigned short)(sD.fxSeq - FX_RING); /* (too far behind: the last few shown) */
    }
    for (n = 0; n < FX_RING; n++) {
        const unsigned short want = (unsigned short)(sFxSeen + 1);
        const Fx* f = &sD.fx[(unsigned)(want - 1) % FX_RING];
        Actor* a;
        if (f->seq != want || sD.fxSeq == sFxSeen) {
            break;
        }
        sFxSeen = want;
        switch (f->kind) {
        case FX_PLAY:
            if (sD.side[f->side].rows[f->row].card > 0 && actorAt(f->side, f->row) == NULL) {
                actorEnter(f->side, f->row, sD.side[f->side].rows[f->row].card);
            }
            if (sD.side[f->side].rows[f->row].card > 0) {
                sFly[f->side].on = 1;
                sFly[f->side].t = 0;
                sFly[f->side].card = sD.side[f->side].rows[f->row].card;
                sFly[f->side].side = f->side;
                sFly[f->side].row = f->row;
            }
            psndSFXOn("SFX_BTL_SAC_START1");
            break;
        case FX_HIT:
        case FX_TICK:
        case FX_SPIKE:
            if ((a = actorAt(f->side, f->row)) != NULL) {
                a->hurt = 24;
                a->flash = 12;
                setAnim(a, a->dmg != NULL ? a->dmg : a->idle);
                hitEffects(a, f->side, f->amount, f->what);
            }
            psndSFXOn(f->what & PORT_CARD_TRAIT_FIERY ? "SFX_BTL_DAMAGE_FIRE1"
                      : f->what & PORT_CARD_TRAIT_ICY ? "SFX_BTL_DAMAGE_ICE1"
                      : f->what & PORT_CARD_TRAIT_SHOCK ? "SFX_BTL_DAMAGE_BIRIBIRI1"
                                                         : "SFX_ENM_KURI_DAMAGED1");
            if (f->kind == FX_HIT && f->amount >= 4) {
                cheer(0);
            }
            break;
        case FX_MISS:
        case FX_STUNNED:
            psndSFXOn("SFX_BTL_ATTACK_MISS2");
            if ((a = actorAt(f->side, f->row)) != NULL) {
                if (f->kind == FX_MISS) {
                    const u32 seed = portRandState();
                    effMissStarEntry(0, 1, a->x, a->height * 0.6f, a->z, f->side == 0 ? -1 : 1);
                    portRandSetState(seed);
                }
                popAdd(1, f->side, a->x, a->height + 14.0f, a->z, f->kind == FX_MISS ? 0xFFFFFFFFu : 0xA8D8FFFFu,
                       1.0f, f->kind == FX_MISS ? portTrGame("Miss!") : "Zzz");
            }
            break;
        case FX_FACE: {
            char num[16];
            psndSFXOn(f->side == 0 ? "SFX_VOICE_MARIO_DAMAGED1" : "SFX_BTL_STAGE_DAMAGE_TUB1");
            sHpHit[f->side] = 26;
            snprintf(num, sizeof(num), "-%d", f->amount);
            popAdd(0, f->side, 0.0f, 0.0f, 0.0f, 0xFF4848FFu, 1.3f, num);
            if (f->side == 0) {
                /* (Mario takes it: the battle's damage star over him) */
                const u32 seed = portRandState();
                effHitEntry(0, 3, -200.0f, 22.0f, -56.0f, 1.0f);
                effDamageStarEntry(0, f->amount, -208.0f, 44.0f, -54.0f, 10.0f, 30.0f);
                portRandSetState(seed);
            }
            if (f->amount >= 3) {
                cheer(0);
            }
            break;
        }
        case FX_FALL:
            if ((a = actorAt(f->side, f->row)) != NULL) {
                const u32 seed = portRandState();
                a->falling = 1;
                a->t = 0;
                setAnim(a, a->dmg != NULL ? a->dmg : a->idle);
                /* (a paper turn and a puff of the battle's smoke, a few stars) */
                effKemuriEntry(0, a->x, 4.0f, a->z + 6.0f, 0.0f);
                effSmallStarEntry(0, 4, a->x, a->height * 0.5f, a->z + 6.0f, 0.0f, -1.0f, 0.0f);
                portRandSetState(seed);
                psndSFXOn("SFX_BTL_ENEMY_DIE1_1");
            }
            cheer(0);
            break;
        default:
            break;
        }
        if ((f->kind == FX_HIT || f->kind == FX_FACE || f->kind == FX_MISS) && sD.phase == PH_ATTACK &&
            f->what != PORT_CARD_TRAIT_BLAST) {
            /* (the attacker lunges: the other side's unit in the row) */
            Actor* at = actorAt(1 - f->side, f->row);
            if (at != NULL) {
                at->attacking = 30;
                setAnim(at, at->atk != NULL ? at->atk : at->idle);
            }
        }
    }
}

static void actorStep(Actor* a) {
    const float home = rowX(a->side, a->row);
    const float pi = 3.14159265f;
    a->t++;
    a->sx = a->sy = 1.0f;
    if (a->flash > 0) {
        a->flash--;
    }
    if (a->falling) {
        /* a paper cut-out's fall: it turns on its edge faster and faster, shrinking, and is gone */
        const float k = (float)a->t / 30.0f;
        a->spin += 0.18f + 0.5f * k;
        a->sx = a->sy = 1.0f - 0.55f * k;
        a->alpha = 1.0f - k * k;
        if (a->t >= 30) {
            actorFree(a);
        }
        return;
    }
    a->alpha = a->t < 12 ? (float)a->t / 12.0f : 1.0f;
    if (fabsf(a->x - home) > 1.0f) {
        a->x += (home - a->x) * 0.12f;
        if (fabsf(a->x - home) <= 1.0f) {
            a->x = home;
            a->land = 12; /* (it plants its feet: a squash) */
            setAnim(a, a->idle);
        }
    }
    if (a->land > 0) {
        const float s = sinf(pi * (float)(12 - a->land) / 12.0f);
        a->sx *= 1.0f + 0.12f * s;
        a->sy *= 1.0f - 0.16f * s;
        a->land--;
    }
    if (a->attacking > 0) {
        /* a wind-up (leaning back, squashed), then the lunge across (stretched), then home */
        const float p = (float)(30 - a->attacking) / 30.0f;
        a->attacking--;
        if (p < 0.25f) {
            const float w = p / 0.25f;
            a->lunge = -8.0f * w;
            a->sx *= 1.0f - 0.08f * w;
            a->sy *= 1.0f + 0.08f * w;
        } else {
            const float q = (p - 0.25f) / 0.75f;
            const float s = sinf(pi * q);
            a->lunge = -8.0f * (1.0f - q) + 40.0f * s;
            a->sx *= 1.0f + 0.10f * s;
            a->sy *= 1.0f - 0.08f * s;
        }
        if (a->attacking == 0) {
            a->lunge = 0.0f;
            setAnim(a, a->idle);
        }
    }
    if (a->hurt > 0) {
        a->sy *= 1.0f - 0.10f * sinf(pi * (float)a->hurt / 24.0f);
        if (--a->hurt == 0) {
            setAnim(a, a->idle);
        }
    }
}

static void actorDisp(CameraId cam, void* param) {
    Actor* a = (Actor*)param;
    Mtx m, r, s;
    const u8 alpha = (u8)(clampC((int)(a->alpha * 255.0f), 0, 255));
    const float shake = a->hurt > 0 ? 2.0f * sinf((float)a->hurt * 1.7f) : 0.0f;
    (void)cam;
    if (a->pose < 0 || a->card == 0 || alpha == 0) {
        return;
    }
    PSMTXTrans(m, a->x + (a->side == 0 ? a->lunge : -a->lunge) + shake, 0.0f, a->z);
    /* (the left side's face the right; a falling one turns on its edge) */
    PSMTXRotRad(r, 'y', (a->side == 0 ? 3.14159265f : 0.0f) + a->spin);
    PSMTXConcat(m, r, m);
    PSMTXScale(s, a->scale * a->sx, a->scale * a->sy, a->scale * a->sx);
    PSMTXConcat(m, s, m);
    /* (a hit flashes it red, as the battle's units blink when hurt) */
    animPoseSetMaterialEvtColor(a->pose, (a->flash & 2) ? (GXColor){0xFF, 0x80, 0x80, alpha}
                                                         : (GXColor){0xFF, 0xFF, 0xFF, alpha});
    animPoseSetMaterialFlagOn(a->pose, ANIM_MATERIAL_FLAG_EVT_COLOR);
    if (spmOf(a->card) >= 0 && portSpmFoesDrawPose(a->pose, m, 1, 0.0f, 2.0f)) {
        /* a Super Paper Mario card: the disc's model in its host's place (spm_foes.h) */
        portSpmFoesDrawPose(a->pose, m, 2, 0.0f, 2.0f);
        portSpmFoesDrawPose(a->pose, m, 3, 0.0f, 2.0f);
        return;
    }
    animPoseDrawMtx(a->pose, m, 1, 0.0f, 2.0f); /* (the battle's own units: battle_disp.c) */
    animPoseDrawMtx(a->pose, m, 2, 0.0f, 2.0f);
    animPoseDrawMtx(a->pose, m, 3, 0.0f, 2.0f);
}

/* the actors kept to the state (a guest joining late, a rewind): each row's unit stands */
static void actorsSync(void) {
    int s, r, i;
    for (i = 0; i < ACTORS; i++) {
        Actor* a = &sAct[i];
        if (a->card != 0 && !a->falling && sD.side[a->side].rows[a->row].card != a->card) {
            a->falling = 1;
            a->t = 0;
        }
    }
    for (s = 0; s < 2; s++) {
        for (r = 0; r < ROWS; r++) {
            if (sD.side[s].rows[r].card > 0 && actorAt(s, r) == NULL) {
                actorEnter(s, r, sD.side[s].rows[r].card);
            }
        }
    }
}

/* --- the cards' pictures: the game's own Tattle picture (win_log.c's monosiri capture) ------------ */

#define PICS 8
typedef struct Pic {
    short card;
    unsigned short used; /* the frame it was last wanted */
    MonosiriWork* m;
} Pic;
static Pic sPic[PICS];
static unsigned short sPicFrame;

static void picsFree(int all) {
    int i;
    for (i = 0; i < PICS; i++) {
        if (sPic[i].m != NULL && (all || (unsigned short)(sPicFrame - sPic[i].used) > 120)) {
            portPm64EnemyPoseAs(sPic[i].m->pose1, -1); /* (the pose id goes back to the pool) */
            portSpmFoesPoseAs(sPic[i].m->pose1, -1);
            monosiriExit(sPic[i].m);
            sPic[i].m = NULL;
            sPic[i].card = 0;
        }
    }
}

static void picsForget(void) {
    memset(sPic, 0, sizeof(sPic));
}

/* the card's picture (NULL while it loads), asked for each frame it shows */
static MonosiriWork* pic(int card) {
    /* (a signature card: its host kind's picture; a PM64 card: its host's, captured as the enemy's sprite) */
    const int kind = pm64Of(card) >= 0  ? portPm64EnemyInfo(pm64Of(card))->host
                     : spmOf(card) >= 0 ? portSpmFoeHost(spmOf(card))
                                        : portCardsHost(card);
    int i, free = -1;
    for (i = 0; i < PICS; i++) {
        if (sPic[i].m != NULL && sPic[i].card == card) {
            sPic[i].used = sPicFrame;
            return sPic[i].m->state == 1 && sPic[i].m->pose1 >= 0 && sPic[i].m->alpha > 0 ? sPic[i].m : NULL;
        }
        if (sPic[i].m == NULL && free < 0) {
            free = i;
        }
    }
    if (free < 0 || kind >= PORT_CARDS_PM64) {
        return NULL;
    }
    sPic[free].card = (short)card;
    sPic[free].used = sPicFrame;
    sPic[free].m = monosiriInit(kind, 2000.0f, -2000.0f); /* (its own card off the picture: only the capture) */
    sPic[free].m->curX = 2000.0f;
    sPic[free].m->curY = -2000.0f;
    return NULL;
}

static void picsMain(void) {
    int i;
    sPicFrame++;
    for (i = 0; i < PICS; i++) {
        if (sPic[i].m != NULL) {
            sPic[i].m->x = 2000.0f;
            sPic[i].m->y = -2000.0f;
            monosiriMain(sPic[i].m);
            if (pm64Of(sPic[i].card) >= 0 && sPic[i].m->pose1 >= 0) {
                /* a PM64 card: the capture (this frame's, once the model loads) draws the enemy's sprite */
                portPm64EnemyPoseAs(sPic[i].m->pose1, pm64Of(sPic[i].card));
            }
            if (spmOf(sPic[i].card) >= 0 && sPic[i].m->pose1 >= 0) {
                /* a Super Paper Mario card: the capture draws the disc's model */
                portSpmFoesPoseAs(sPic[i].m->pose1, spmOf(sPic[i].card));
            }
        }
    }
    picsFree(0);
}

static void quadState(int textured, GXColor c) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    if (textured) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    } else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetNumTexGens(0);
    }
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    if (textured) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    }
}

/* the picture in the box (x, y top left, y up), its middle part (the capture's model fills its middle) */
static void picDraw(MonosiriWork* m, float x, float y, float w, float h, u8 alpha) {
    GXTexObj tex;
    u16 tw, th;
    float u0, u1, v0, v1, aspect;
    TEXGetGXTexObjFromPalette(*(TEXPalette**)m->file1->data, &tex, 0x37);
    tw = GXGetTexObjWidth(&tex);
    th = GXGetTexObjHeight(&tex);
    GXInitTexObj(&tex, m->smart->address, tw, th, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    /* the box's shape cut from the middle of the capture */
    aspect = (w / h) / ((float)tw / (float)th);
    u0 = aspect < 1.0f ? 0.5f - 0.5f * aspect : 0.0f;
    u1 = 1.0f - u0;
    v0 = aspect > 1.0f ? 0.5f - 0.5f / aspect : 0.0f;
    v1 = 1.0f - v0;
    quadState(1, (GXColor){0xFF, 0xFF, 0xFF, alpha});
    GXLoadTexObj(&tex, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(u0, v0);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(u0, v1);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(u1, v1);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(u1, v0);
    GXEnd();
}

/* --- the 2D: the duelists, the hand, the units' numbers, the banners --------------------------------- */

static int localSide(void) {
    if (sRemote) {
        return portStateSyncMe() == 2 ? 1 : -1;
    }
    if (sD.opponent == PORT_DUEL_PLAYER && portStateSyncPartyRole() != 1) {
        return sD.side[sD.active].pad >= 0 ? sD.active : 0; /* (two on one screen: the turn's player's hand) */
    }
    return 0;
}

static const char* sideName(int s) {
    static char sName[2][48];
    if (sD.opponent == PORT_DUEL_PLAYER) {
        if (sRemote || portStateSyncPartyRole() == 1) {
            snprintf(sName[s], sizeof(sName[s]), "%s",
                     portTrGame(s == (sRemote ? 1 : 0) ? "You" : "The other player"));
        } else {
            snprintf(sName[s], sizeof(sName[s]), portTrGame("Player %d"), s + 1);
        }
    } else {
        snprintf(sName[s], sizeof(sName[s]), "%s", portTrGame(s == 0 ? "You" : portCardsOpponent(sD.opponent)));
    }
    return sName[s];
}

static void statusIcon(float x, float y, int status, float scale) {
    Mtx m;
    const s32 id = portStatusIconId(status);
    if (id < 0) {
        return;
    }
    PSMTXScale(m, scale, scale, 1.0f);
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = 0.0f;
    btlDispTexPlane2(m, (u32)id, (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, 0);
}

static void heart(float x, float y, float scale) {
    Vec at = {x, y, 0.0f};
    iconDispGx(&at, ICON_DISP_2D, ICON_19F, scale);
}

/* an ability's icon (the battle's status pictures) and name */
static int traitStatus(unsigned t) {
    switch (t) {
    case PORT_CARD_TRAIT_SPIKY: return STATUS_PAYBACK;
    case PORT_CARD_TRAIT_SHOCK: return STATUS_ELECTRIC;
    case PORT_CARD_TRAIT_FLYING: return STATUS_FAST;
    case PORT_CARD_TRAIT_FIERY: return STATUS_BURN;
    case PORT_CARD_TRAIT_ICY: return STATUS_FREEZE;
    case PORT_CARD_TRAIT_SLEEPY: return STATUS_SLEEP;
    case PORT_CARD_TRAIT_POISON: return STATUS_POISON;
    case PORT_CARD_TRAIT_CHARGE: return STATUS_CHARGE;
    case PORT_CARD_TRAIT_FADE: return STATUS_DODGY;
    case PORT_CARD_TRAIT_PIERCE: return STATUS_ATTACK_UP;
    case PORT_CARD_TRAIT_BLAST: return STATUS_HUGE;
    }
    return -1;
}

static const char* traitName(unsigned t) {
    switch (t) {
    case PORT_CARD_TRAIT_SPIKY: return "Spiky";
    case PORT_CARD_TRAIT_SHOCK: return "Shock";
    case PORT_CARD_TRAIT_FLYING: return "Flying";
    case PORT_CARD_TRAIT_FIERY: return "Fiery";
    case PORT_CARD_TRAIT_ICY: return "Icy";
    case PORT_CARD_TRAIT_SLEEPY: return "Sleepy";
    case PORT_CARD_TRAIT_POISON: return "Poison";
    case PORT_CARD_TRAIT_CHARGE: return "Charge";
    case PORT_CARD_TRAIT_FADE: return "Fade";
    case PORT_CARD_TRAIT_PIERCE: return "Pierce";
    case PORT_CARD_TRAIT_BLAST: return "Blast";
    }
    return "";
}

static const char* traitHelp(unsigned t) {
    switch (t) {
    case PORT_CARD_TRAIT_SPIKY: return "Spiky: whoever hits it takes 1.";
    case PORT_CARD_TRAIT_SHOCK: return "Shock: whoever hits it takes 1.";
    case PORT_CARD_TRAIT_FLYING: return "Flying: its hit flies over a unit on the ground to the duelist.";
    case PORT_CARD_TRAIT_FIERY: return "Fiery: what it hits burns, 1 a turn for 2 turns.";
    case PORT_CARD_TRAIT_ICY: return "Icy: what it hits freezes and misses its next attack.";
    case PORT_CARD_TRAIT_SLEEPY: return "Sleepy: what it hits falls asleep and misses its next attack.";
    case PORT_CARD_TRAIT_POISON: return "Poison: what it hits loses 1 HP every turn.";
    case PORT_CARD_TRAIT_CHARGE: return "Charge: +1 Attack each turn, +2 at most.";
    case PORT_CARD_TRAIT_FADE: return "Fade: the first hit on it misses.";
    case PORT_CARD_TRAIT_PIERCE: return "Pierce: its hits ignore Defense.";
    case PORT_CARD_TRAIT_BLAST: return "Blast: when it falls, 2 damage to what stands across.";
    }
    return "";
}

/* The look (2.1): a card game's clarity in the game's own pieces.
 *  - Whose is whose: the left is the battle menu's blue, the right a curtain red: the duelists' boxes carry it
 *    as a strip, each unit stands on a plate of it, and the turn's box is the chosen cream with the blue tab
 *    ("Your turn!") hanging under it.
 *  - The three numbers are coloured chips everywhere (a card, a plate, the detail box): Attack red, HP pink,
 *    Defense blue, with the words under them on a card and beside them in the box.
 *  - Star Power is the cards' money: the cost is the Star Power star (the status window's) with its number,
 *    and the box's row of stars is the same star, lit for what is left, the cost of the card pointed at
 *    blinking in it.
 *  - A card's state: a soft green glow when it can be played now, gold and lifted when chosen, grey with a red
 *    cost when it can't (not the SP, or no empty row).
 *  - Curtain! is a big key of its own beside the hand, its button's picture on it, glowing when nothing more
 *    can be played.
 *  - A detail box over the stage for whatever is pointed at: a card's numbers and abilities in words; a unit's
 *    (X, or the mouse over it, or a tap on it) with its Tattle picture and the Tattle Log's words.
 *  - The battle's own hits (the element's spark, the damage star with its number), a paper turn and a puff for
 *    a fall, the played card flying to its row, cards sliding in from the deck, the turn banner opening as the
 *    game's windows do. */

#define CARD_W 100.0f
#define CARD_H 124.0f
#define CARD_LIFT 18.0f
#define CURTAIN_W 136.0f
#define CURTAIN_H 54.0f
#define PANEL_W 228.0f
#define PANEL_H 70.0f
#define PLATE_W 70.0f
#define PLATE_H 26.0f
#define DETAIL_MAX_W 470.0f

/* the numbers' colours: the same on the cards, the plates and the detail box */
#define COL_ATK 0xD8502CFFu
#define COL_HP 0xD83A6EFFu
#define COL_HP_LOW 0x8C1C40FFu
#define COL_DEF 0x3C6CC8FFu
#define COL_NONE 0xA8A8A8FFu
#define COL_GLOW_GOLD 0xFFD040FFu
#define COL_GLOW_GREEN 0x60E060FFu
#define COL_ART 0xE9DFC4FFu

static unsigned sUiFrame; /* (the look's own clock: glows, blinks) */

/* the side's colour: the left (you) the battle menu's blue, the right a curtain red */
static unsigned sideColour(int s, unsigned char alpha) {
    return (s == 0 ? 0x2F6FD800u : 0xC83C3C00u) | alpha;
}

static float pulse(float speed) {
    return 0.5f + 0.5f * sinf((float)sUiFrame * speed);
}

/* the Star Power star (the status window's, ICON_1B2), lit or greyed */
static void star(float x, float y, float scale, int lit, unsigned char alpha) {
    Vec at = {x, y, 0.0f};
    iconDispGxAlpha(&at, (s16)(ICON_DISP_2D | (lit ? 0 : ICON_FLAG_GRAYSCALE)), ICON_1B2, alpha, scale);
}

/* a number in a coloured chip (its middle at y - h / 2) */
static void chip(float x, float y, float w, float h, unsigned rgba, int value, float scale, float alpha) {
    char buf[8];
    portUiFlat(x, y, w, h, portUiFade(rgba, alpha), h / 2.0f);
    snprintf(buf, sizeof(buf), "%d", value);
    portUiText(x + w / 2.0f, y - h / 2.0f + 16.0f * scale, scale, portUiFade(PORT_UI_WHITE, alpha),
               PORT_UI_CENTRE | PORT_UI_EDGE, 0.0f, buf);
}

/* a message's words on one line, its tags and breaks out (trophy_room_aurora.c's) */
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

/* the Tattle Log's words on the card's kind, cut to whole sentences in 3 lines at most (the game's language) */
static const char* tattleWords(int card, float width) {
    static char sWords[512];
    static int sCard = -1;
    static float sWidth;
    const TattleEntry* t;
    if (card == sCard && width == sWidth) {
        return sWords;
    }
    sCard = card;
    sWidth = width;
    sWords[0] = '\0';
    if (pm64Of(card) >= 0) {
        /* a PM64 card: Goombario's Tattle from the linked ROM (as the Tattle Log's PM64 page) */
        char rom[512];
        flatWords(portPm64EnemyTattle(pm64Of(card), rom, (int)sizeof(rom)), sWords, sizeof(sWords));
    } else if (spmOf(card) >= 0) {
        /* a Super Paper Mario card: Tippi's Tattle from the linked disc, the card's numbers in it */
        char disc[PORT_VARIANT_TATTLE_MAX];
        const PortCardStats st = portCardStats(card);
        portSpmFoeTattle(spmOf(card), st.hp, st.atk, disc, (int)sizeof(disc));
        flatWords(disc, sWords, sizeof(sWords));
    } else {
        card = card > 0 ? portCardsHost(card) : card; /* (a signature card: its host kind's words) */
        if (card <= 0 || card >= PORT_CARDS_PM64 || (t = battleGetUnitMonosiriPtr(card)) == NULL ||
            t->tattleLogTag == NULL) {
            return sWords;
        }
        flatWords(msgSearch(t->tattleLogTag), sWords, sizeof(sWords));
    }
    while (sWords[0] != '\0' && portUiTextLines(0.5f, width, sWords) > 3) {
        int n = (int)strlen(sWords) - 2, cut = -1;
        for (; n > 0 && cut < 0; n--) {
            if ((sWords[n] == '.' || sWords[n] == '!' || sWords[n] == '?') && sWords[n + 1] == ' ' &&
                !(sWords[n] == '.' && portUiDotInSentence(sWords, sWords + n))) { /* (not at "Huff N.") */
                cut = n + 1;
            }
        }
        if (cut > 0) {
            sWords[cut] = '\0';
        } else {
            sWords[0] = '\0'; /* (one sentence too long for the box: none) */
        }
    }
    return sWords;
}

static void rowPoint(int side, int row, float* x, float* y) {
    Vec at = {rowX(side, row), 0.0f, rowZ(row)}, out;
    btlGetScreenPoint(&at, &out);
    *x = out.x;
    *y = out.y;
}

/* --- a card ------------------------------------------------------------------------------------------ */

enum { CS_PLAIN, CS_PLAYABLE, CS_POOR };

/* a card: the game's window; its art (the Tattle picture) across the top, the cost (the star with its number)
   over the art's corner and the abilities' icons over the other; the name; Attack, HP and Defense as chips
   with their words under */
static void cardDraw(int card, float x, float y, int state, int chosen, float alpha) {
    const PortCardStats c = portCardStats(card);
    const unsigned t = portCardTraits(card);
    const int cost = cardCost(card);
    const int poor = state == CS_POOR;
    MonosiriWork* m = pic(card);
    static const char* const kWord[3] = {"ATK", "HP", "DEF"};
    char buf[16];
    int i, k = 0;
    if (alpha <= 0.0f) {
        return;
    }
    if (chosen || state == CS_PLAYABLE) {
        const float g = chosen ? 6.0f : 4.0f;
        portUiFlat(x - g, y + g, CARD_W + 2.0f * g, CARD_H + 2.0f * g,
                   portUiFade(chosen ? COL_GLOW_GOLD : COL_GLOW_GREEN,
                              alpha * (chosen ? 0.95f : 0.35f + 0.35f * pulse(0.12f))),
                   16.0f);
    }
    portUiWindow(x, y, CARD_W, CARD_H, portUiFade(poor ? 0xBEBEBEFFu : PORT_UI_WHITE, alpha), 1.0f, 0.0f);
    /* the art */
    portUiFlat(x + 6.0f, y - 6.0f, CARD_W - 12.0f, 60.0f, portUiFade(COL_ART, alpha), 6.0f);
    if (m != NULL) {
        picDraw(m, x + 6.0f, y - 6.0f, CARD_W - 12.0f, 60.0f, (u8)(alpha * (poor ? 128.0f : 255.0f)));
    }
    /* the cost */
    star(x + 15.0f, y - 15.0f, 0.8f, !poor, (u8)(alpha * 255.0f));
    snprintf(buf, sizeof(buf), "%d", cost);
    portUiText(x + 15.0f, y - 15.0f + 16.0f * 0.62f, 0.62f, portUiFade(poor ? 0xFF6060FFu : PORT_UI_WHITE, alpha),
               PORT_UI_CENTRE | PORT_UI_EDGE, 0.0f, buf);
    /* the abilities: their icons on white discs over the art's other corner */
    for (i = 0; i < 16; i++) {
        if (t & (1u << i)) {
            const float cx = x + CARD_W - 16.0f - 22.0f * (float)k, cy = y - 16.0f;
            portUiFlat(cx - 11.0f, cy + 11.0f, 22.0f, 22.0f, portUiFade(0xFFFFFFE0u, alpha), 11.0f);
            statusIcon(cx, cy, traitStatus(1u << i), 0.36f);
            k++;
        }
    }
    /* the name */
    portUiText(x + CARD_W / 2.0f, y - 69.0f, 0.5f, portUiFade(PORT_UI_INK, alpha), PORT_UI_CENTRE | PORT_UI_SQUEEZE,
               CARD_W - 10.0f, portCardsName(card));
    /* Attack, HP, Defense */
    {
        const int v[3] = {c.atk, c.hp, c.def};
        const unsigned col[3] = {COL_ATK, COL_HP, c.def > 0 ? COL_DEF : COL_NONE};
        for (i = 0; i < 3; i++) {
            const float cx = x + 6.0f + 30.0f * (float)i;
            chip(cx, y - 87.0f, 28.0f, 18.0f, col[i], v[i], 0.55f, alpha);
            portUiText(cx + 14.0f, y - 106.0f, 0.5f, portUiFade(PORT_UI_HEAD, alpha), PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                       30.0f, portTrGame(kWord[i]));
        }
    }
}

/* --- the hand and Curtain! ------------------------------------------------------------------------------ */

/* the hand's layout: card i's top left (before it lifts), and Curtain!'s key */
static float sHandX0, sHandStep, sHandY, sHandRight, sCurtainX, sCurtainY;

static void handLayout(const Side* p) {
    const float edge = portUiSafeHalfWidth();
    const float bottom = portUiSafeBottom();
    const int n = p->handN > 0 ? p->handN : 1;
    float room;
    sCurtainX = edge - 14.0f - CURTAIN_W;
    sCurtainY = bottom + 6.0f + (CARD_H + CURTAIN_H) / 2.0f; /* (its middle at the hand's) */
    sHandX0 = -edge + 14.0f;
    sHandY = bottom + 6.0f + CARD_H;
    sHandRight = sCurtainX - 10.0f;
    if (portUiTouchOn()) {
        /* (a phone's controls: the key moves off them, up over the hand if it must, and the hand gives way) */
        sCurtainX += portUiTouchShiftX(sCurtainX, sCurtainY, CURTAIN_W, CURTAIN_H);
        sCurtainY += portUiTouchLift(sCurtainX, sCurtainY, CURTAIN_W, CURTAIN_H);
        sHandRight = sCurtainY - CURTAIN_H > sHandY + CARD_LIFT ? edge - 14.0f : sCurtainX - 10.0f;
        room = portUiTouchRight(sHandX0, sHandY, sHandRight - sHandX0, CARD_H);
        sHandRight = room < sHandRight ? room : sHandRight;
    }
    room = sHandRight - sHandX0;
    sHandStep = CARD_W + 6.0f;
    if (sHandStep * (float)n - 6.0f > room) {
        sHandStep = (room - CARD_W) / (float)(n > 1 ? n - 1 : 1); /* (the cards overlap, fanned) */
    }
}

/* where each card of the hand is drawn: it slides to its place (a card drawn from the deck in from the right, the
   rest closing up after a play) and the chosen one lifts */
static float sCardX[HAND_MAX], sCardLift[HAND_MAX];
static short sCardId[HAND_MAX];
static int sCardN = -1, sCardOwner = -1;

static void handAnim(const Side* p, int owner, int focus) {
    float nx[HAND_MAX], nl[HAND_MAX];
    int used[HAND_MAX];
    const int fresh = owner != sCardOwner || sCardN < 0;
    int i, j, arrived = 0;
    memset(used, 0, sizeof(used));
    for (i = 0; i < p->handN; i++) {
        const float tx = sHandX0 + sHandStep * (float)i;
        int found = -1;
        for (j = 0; !fresh && j < sCardN && found < 0; j++) {
            if (!used[j] && sCardId[j] == p->hand[i]) {
                found = j;
            }
        }
        if (found >= 0) {
            used[found] = 1;
            nx[i] = sCardX[found];
            nl[i] = sCardLift[found];
        } else {
            nx[i] = fresh ? tx : portUiSafeHalfWidth() + 24.0f;
            nl[i] = 0.0f;
            arrived |= !fresh;
        }
        nx[i] += (tx - nx[i]) * 0.25f;
        nl[i] += ((i == focus ? CARD_LIFT : 0.0f) - nl[i]) * 0.35f;
    }
    for (i = 0; i < p->handN; i++) {
        sCardX[i] = nx[i];
        sCardLift[i] = nl[i];
        sCardId[i] = p->hand[i];
    }
    sCardN = p->handN;
    sCardOwner = owner;
    if (arrived) {
        psndSFXOn("SFX_EVT_FORTUNE_CARD_MOVE1");
    }
}

/* Curtain!: a big key of the game's beside the hand, a curtain's red at its sides, the button's picture, the
   word and what it does; it glows when nothing more can be played */
static void curtainDraw(int mine, int chosen, int nothingLeft) {
    const unsigned char a = mine ? 0xFF : 0x88;
    const float fa = (float)a / 255.0f;
    if (mine && (chosen || nothingLeft)) {
        portUiFlat(sCurtainX - 5.0f, sCurtainY + 5.0f, CURTAIN_W + 10.0f, CURTAIN_H + 10.0f,
                   portUiFade(COL_GLOW_GOLD, chosen ? 0.95f : 0.4f + 0.5f * pulse(0.15f)), 16.0f);
    }
    portUiKey(sCurtainX, sCurtainY, CURTAIN_W, CURTAIN_H, mine && chosen, a);
    portUiFlat(sCurtainX + 5.0f, sCurtainY - 5.0f, 9.0f, CURTAIN_H - 10.0f, portUiFade(0xC03030FFu, fa), 4.0f);
    portUiFlat(sCurtainX + CURTAIN_W - 14.0f, sCurtainY - 5.0f, 9.0f, CURTAIN_H - 10.0f,
               portUiFade(0xC03030FFu, fa), 4.0f);
    portUiText(sCurtainX + CURTAIN_W / 2.0f, sCurtainY - 6.0f, 0.7f, mine ? PORT_UI_INK : PORT_UI_GREY,
               PORT_UI_CENTRE | PORT_UI_SQUEEZE, CURTAIN_W - 34.0f, portTrGame("Curtain!"));
    {
        char line[96];
        snprintf(line, sizeof(line), "{Y} %s", portTrGame("End turn"));
        portUiText(sCurtainX + CURTAIN_W / 2.0f, sCurtainY - 30.0f, 0.5f, mine ? PORT_UI_HEAD : PORT_UI_GREY,
                   PORT_UI_CENTRE | PORT_UI_SQUEEZE, CURTAIN_W - 34.0f, line);
    }
}

/* --- the duelists' boxes ------------------------------------------------------------------------------ */

/* each box's width: PANEL_W, wider toward the middle (up to 40 short of it) when its name and Deck/Hand need it,
   so a long name ("Habitue du Quartier Ouest") keeps its size instead of squeezing */
static float sPanelW[2] = {PANEL_W, PANEL_W};

static void panelBox(int s, float* x, float* y) {
    const float edge = portUiSafeHalfWidth();
    *x = s == 0 ? -edge + 14.0f : edge - 14.0f - sPanelW[s];
    *y = portUiSafeTop() - 18.0f;
}

static const char* sideName(int s);

static void panelFit(int s, float right) {
    const float most = portUiSafeHalfWidth() - 14.0f - 40.0f;
    float w = 18.0f + portUiTextWidth(sideName(s), 0.55f) + 18.0f + right + 4.0f;
    w = w < PANEL_W ? PANEL_W : w;
    sPanelW[s] = w > most ? (most > PANEL_W ? most : PANEL_W) : w;
}

/* a duelist's box: the side's strip, the name, the deck (and the other's hand), HP (the heart, the number, a
   bar) and Star Power as the stars (cost: the stars a card pointed at would spend, blinking) */
static void duelistPanel(int s, int me, int cost) {
    const Side* p = &sD.side[s];
    const int active = s == sD.active && sD.phase != PH_OVER && sD.phase != PH_INTRO && sD.phase != PH_OFF;
    char buf[64];
    float x, y, right, pw;
    int i;
    /* the deck (and, for the other side, its hand), right; the name, left, in what is left */
    snprintf(buf, sizeof(buf), portTrGame("Deck %d"), p->deckN - p->deckAt);
    if (s != me) {
        char more[32];
        snprintf(more, sizeof(more), portTrGame("Hand %d"), p->handN);
        snprintf(buf + strlen(buf), sizeof(buf) - strlen(buf), "  %s", more);
    }
    right = portUiTextWidth(buf, 0.5f);
    panelFit(s, right);
    pw = sPanelW[s];
    panelBox(s, &x, &y);
    if (sHpHit[s] > 0) {
        x += 4.0f * sinf((float)sHpHit[s] * 1.9f) * (float)sHpHit[s] / 26.0f;
        sHpHit[s]--;
    }
    if ((float)p->hp >= sShownHp[s]) {
        sShownHp[s] = (float)p->hp;
    } else {
        sShownHp[s] -= 0.15f;
    }
    portUiWindowKind(PORT_UI_WIN_BATTLE, x, y, pw, PANEL_H, active ? PORT_UI_CHOSEN : PORT_UI_WHITE, 1.0f);
    if (sHpHit[s] > 0) {
        portUiFlat(x, y, pw, PANEL_H, portUiFade(0xFF3030FFu, 0.35f * (float)sHpHit[s] / 26.0f), 10.0f);
    }
    portUiFlat(x + 6.0f, y - 7.0f, 6.0f, PANEL_H - 14.0f, sideColour(s, 0xFF), 3.0f);
    portUiText(x + pw - 10.0f, y - 7.0f, 0.5f, PORT_UI_HEAD, PORT_UI_RIGHT, 0.0f, buf);
    portUiText(x + 18.0f, y - 5.0f, 0.55f, active ? PORT_UI_BLUE : PORT_UI_HEAD, PORT_UI_LEFT | PORT_UI_SQUEEZE,
               pw - 36.0f - right, sideName(s));
    /* HP */
    heart(x + 30.0f, y - 44.0f, 0.62f);
    snprintf(buf, sizeof(buf), "%d", (int)(sShownHp[s] + 0.99f));
    portUiText(x + 46.0f, y - 44.0f + 16.0f * 0.8f, 0.8f, p->hp <= 3 ? PORT_UI_RED : PORT_UI_INK, PORT_UI_LEFT, 0.0f,
               buf);
    portUiBar(x + 76.0f, y - 40.0f, 54.0f, sShownHp[s] / (float)HP_START, 0xE04040FFu, HP_START / 2, 1.0f);
    /* Star Power */
    for (i = 0; i < SP_MAX; i++) {
        const float sx = x + pw - 22.0f - 18.0f * (float)(SP_MAX - 1 - i);
        const int lit = i < p->sp;
        const int spend = lit && cost > 0 && i >= p->sp - cost;
        unsigned char al = lit ? 0xFF : i < p->spMax ? 0xB0 : 0x48;
        if (spend) {
            al = (unsigned char)(90.0f + 165.0f * pulse(0.25f));
        }
        star(sx, y - 44.0f, 0.55f, lit, al);
    }
    (void)active; /* (its tab: turnTab, after the flying card) */
}

/* the turn's tab under the active box, drawn after the card flying from that box (over it, never under it) */
static void turnTab(int me) {
    const int s = sD.active;
    const char* tab;
    float x, y;
    if (s < 0 || s > 1 || sD.phase == PH_OVER || sD.phase == PH_INTRO || sD.phase == PH_OFF) {
        return;
    }
    panelBox(s, &x, &y);
    if (sHpHit[s] > 0) {
        x += 4.0f * sinf((float)sHpHit[s] * 1.9f) * (float)sHpHit[s] / 26.0f;
    }
    tab = portTrGame(s == me ? "Your turn!" : "Their turn");
    portUiTitleTab(x + sPanelW[s] / 2.0f, y - PANEL_H + 14.0f, portUiTextWidth(tab, 0.6f) + 40.0f, tab, 0xFF);
}

/* --- the stage's plates -------------------------------------------------------------------------------- */

static int sHoverSlot = -1; /* the stage's unit under the mouse (side * ROWS + row), -1 none */
static int sLook, sLookAt;  /* X (or a tap on a unit): looking at the stage's units, at that one */

/* under each row's spot on the stage, a plate of its side's colour: an empty row's number, or the unit's Attack
   and HP chips with its statuses over them; the rows a picked card can go to glow (the hand's at the chosen one,
   the other side's across from it red), as do the rows attacking now and the unit looked at */
static void stageMarks(int me, float floorMin, const Side* picking) {
    char buf[8];
    int s, r;
    for (s = 0; s < 2; s++) {
        for (r = 0; r < ROWS; r++) {
            const Unit* u = &sD.side[s].rows[r];
            const Actor* a = actorAt(s, r);
            const int slot = s * ROWS + r;
            const int focus = (sLook && sLookAt == slot) || (!sLook && sHoverSlot == slot);
            const int attacking = sD.phase == PH_ATTACK && sD.step == r && sD.step < ROWS;
            const int across = picking != NULL && s != me && picking->row == r;
            float x, y, top, al;
            rowPoint(s, r, &x, &y);
            top = y - 6.0f;
            if (top - PLATE_H < floorMin) {
                top = floorMin + PLATE_H;
            }
            if (across) {
                portUiFlat(x - PLATE_W / 2.0f - 6.0f, top + 6.0f, PLATE_W + 12.0f, PLATE_H + 12.0f,
                           portUiFade(0xFF6040FFu, 0.45f + 0.35f * pulse(0.15f)), 14.0f);
            }
            if (u->card <= 0) {
                const int pick = picking != NULL && s == me;
                const int cur = pick && picking->row == r;
                if (cur) {
                    portUiFlat(x - 34.0f, top + 5.0f, 68.0f, 28.0f, portUiFade(COL_GLOW_GOLD, 0.95f), 14.0f);
                    portUiCursor(x - 34.0f - 26.0f, top - 9.0f);
                }
                portUiFlat(x - 26.0f, top, 52.0f, 18.0f,
                           sideColour(s, (unsigned char)(pick ? 0x70 + (int)(0x70 * pulse(0.15f)) : 0x50)), 9.0f);
                snprintf(buf, sizeof(buf), "%d", r + 1);
                portUiText(x, top - 9.0f + 16.0f * 0.5f, 0.5f, portUiFade(PORT_UI_WHITE, pick ? 1.0f : 0.6f),
                           PORT_UI_CENTRE | PORT_UI_EDGE, 0.0f, buf);
                continue;
            }
            al = a != NULL ? a->alpha : 1.0f;
            if (focus || attacking) {
                portUiFlat(x - PLATE_W / 2.0f - 5.0f, top + 5.0f, PLATE_W + 10.0f, PLATE_H + 10.0f,
                           portUiFade(focus ? COL_GLOW_GOLD : 0xFFFFFFFFu, focus ? 0.95f : 0.45f + 0.4f * pulse(0.3f)),
                           14.0f);
            }
            portUiFlat(x - PLATE_W / 2.0f, top, PLATE_W, PLATE_H, sideColour(s, (unsigned char)(0xF0 * al)), 11.0f);
            chip(x - 31.0f, top - 4.0f, 30.0f, 18.0f, COL_ATK, u->atk + u->charge, 0.55f, al);
            chip(x + 1.0f, top - 4.0f, 30.0f, 18.0f, u->hp * 2 <= u->maxHp ? COL_HP_LOW : COL_HP, u->hp, 0.55f, al);
            /* its statuses over the plate: Defense, just on stage (can't attack yet), burning, poisoned, asleep */
            {
                float ix = x - PLATE_W / 2.0f + 8.0f;
                const float iy = top + 10.0f;
                if (u->def > 0) {
                    statusIcon(ix, iy, STATUS_DEFENSE_UP, 0.3f);
                    snprintf(buf, sizeof(buf), "%d", u->def);
                    portUiText(ix + 9.0f, iy + 8.0f, 0.5f, portUiFade(PORT_UI_WHITE, al), PORT_UI_LEFT | PORT_UI_EDGE, 0.0f,
                               buf);
                    ix += 24.0f;
                }
                if (u->fresh) {
                    statusIcon(ix, iy, STATUS_STOP, 0.3f);
                    ix += 16.0f;
                }
                if (u->burn > 0) {
                    statusIcon(ix, iy, STATUS_BURN, 0.3f);
                    ix += 16.0f;
                }
                if (u->poison > 0) {
                    statusIcon(ix, iy, STATUS_POISON, 0.3f);
                    ix += 16.0f;
                }
                if (u->stun > 0) {
                    statusIcon(ix, iy, STATUS_SLEEP, 0.3f);
                }
            }
            if (focus) {
                portUiCursor(x - PLATE_W / 2.0f - 30.0f, top - PLATE_H / 2.0f);
            }
        }
    }
}

/* --- pops, the card in flight, banners, the detail box -------------------------------------------------- */

static void popsDraw(void) {
    int i;
    for (i = 0; i < POPS; i++) {
        Pop* p = &sPop[i];
        float x, y, sc, al;
        if (!p->on) {
            continue;
        }
        if (++p->t > POP_LIFE) {
            p->on = 0;
            continue;
        }
        if (p->world) {
            Vec at = {p->x, p->y, p->z}, out;
            btlGetScreenPoint(&at, &out);
            x = out.x;
            y = out.y + 0.5f * (float)p->t;
        } else {
            panelBox(p->side, &x, &y);
            x += sPanelW[p->side] / 2.0f;
            y -= PANEL_H + 18.0f - 0.3f * (float)p->t;
        }
        sc = p->size * (p->t < 8 ? 1.0f + 0.6f * (1.0f - (float)p->t / 8.0f) : 1.0f);
        al = p->t > POP_LIFE - 12 ? (float)(POP_LIFE - p->t) / 12.0f : 1.0f;
        portUiText(x, y + 16.0f * sc, sc, portUiFade(p->rgba, al), PORT_UI_CENTRE | PORT_UI_EDGE, 0.0f, p->text);
    }
}

/* the card just played flies from the hand (the other side's: from its box) to its row, shrinking, turning */
static void flyDraw(int me) {
    int k;
    for (k = 0; k < 2; k++) {
        Fly* f = &sFly[k];
        float sx, sy, ex, ey, p, e, cx, cy, sc, w, h, bx, by;
        MonosiriWork* m;
        if (!f->on) {
            continue;
        }
        if (++f->t > FLY_FRAMES) {
            f->on = 0;
            continue;
        }
        if (f->side == me) {
            sx = (sHandX0 + sHandRight) / 2.0f;
            sy = sHandY - CARD_H / 2.0f + CARD_LIFT;
        } else {
            panelBox(f->side, &sx, &sy);
            sx += sPanelW[f->side] / 2.0f;
            sy -= PANEL_H;
        }
        rowPoint(f->side, f->row, &ex, &ey);
        ey += 30.0f;
        p = (float)f->t / (float)FLY_FRAMES;
        e = 1.0f - (1.0f - p) * (1.0f - p);
        cx = sx + (ex - sx) * e;
        cy = sy + (ey - sy) * e + 50.0f * sinf(3.14159265f * p);
        sc = 1.0f - 0.7f * e;
        w = CARD_W * sc * (p > 0.6f ? fabsf(cosf((p - 0.6f) / 0.4f * 1.5707963f)) : 1.0f); /* (it turns edge-on) */
        h = CARD_H * sc;
        bx = cx - w / 2.0f;
        by = cy + h / 2.0f;
        if (w < 4.0f) {
            continue;
        }
        portUiWindow(bx, by, w, h, PORT_UI_WHITE, 1.0f, 0.0f);
        if ((m = pic(f->card)) != NULL) {
            picDraw(m, bx + 6.0f * sc, by - 6.0f * sc, w - 12.0f * sc, 60.0f * sc, 0xFF);
        }
    }
}

/* a banner over the stage, opening and closing as the game's windows; side >= 0: its colour at both ends */
static void banner(const char* text, int side, int age, int closing, float y) {
    const float sc = 0.9f;
    const float w = portUiTextWidth(text, sc) + 64.0f, h = 46.0f;
    if (!portUiOpenStill(age, closing)) {
        /* (opening or closing: its words fade with it, never an empty window) */
        const float open = portUiOpenScale(age, closing);
        portUiWindow(-w / 2.0f, y, w, h, PORT_UI_WHITE, open, portUiOpenTurn(age, closing));
        if (open > 0.3f) {
            portUiText(0.0f, y - 8.0f, sc,
                       portUiFade(side == 0 ? PORT_UI_BLUE : side == 1 ? PORT_UI_RED : PORT_UI_INK,
                                  (open - 0.3f) / 0.7f),
                       PORT_UI_CENTRE, 0.0f, text);
        }
        return;
    }
    portUiWindow(-w / 2.0f, y, w, h, PORT_UI_WHITE, 1.0f, 0.0f);
    if (side >= 0) {
        portUiFlat(-w / 2.0f + 9.0f, y - 9.0f, 9.0f, h - 18.0f, sideColour(side, 0xFF), 4.0f);
        portUiFlat(w / 2.0f - 18.0f, y - 9.0f, 9.0f, h - 18.0f, sideColour(side, 0xFF), 4.0f);
    }
    portUiText(0.0f, y - 8.0f, sc, side == 0 ? PORT_UI_BLUE : side == 1 ? PORT_UI_RED : PORT_UI_INK, PORT_UI_CENTRE,
               0.0f, text);
}

static float detailTop(void) {
    return portUiSafeTop() - 18.0f - PANEL_H - 24.0f;
}

static float detailWidth(void) {
    const float w = 2.0f * portUiSafeHalfWidth() - 28.0f;
    return w < DETAIL_MAX_W ? w : DETAIL_MAX_W;
}

/* one line of help in the detail box's place */
static void help(const char* text) {
    const float w = detailWidth();
    const int lines = portUiTextLines(0.5f, w - 24.0f, text);
    const float h = 14.0f + 13.0f * (float)lines;
    const float y = detailTop();
    portUiWindowKind(PORT_UI_WIN_BATTLE, -w / 2.0f, y, w, h, PORT_UI_WHITE, 1.0f);
    portUiText(0.0f, y - 6.0f, 0.5f, PORT_UI_INK, PORT_UI_CENTRE, w - 24.0f, text);
}

/* The detail box: a card's (or a unit's: u) name and cost, its numbers in chips with their words, each ability's
   icon and words, and (full: a unit looked at) its Tattle picture and the Tattle Log's words; extra (a warning, who
   stands across) and the keys' hint under them. */
static void detailBox(int card, const Unit* u, int side, int full, const char* extra, unsigned extraRgba,
                      const char* hint) {
    static const char* const kWord[3] = {"ATK", "HP", "DEF"};
    const float w = detailWidth();
    const float x = -w / 2.0f, y = detailTop();
    const unsigned t = portCardTraits(card);
    const PortCardStats c = portCardStats(card);
    MonosiriWork* m = full ? pic(card) : NULL;
    const float tx = x + (full ? 98.0f : 20.0f);
    const float tw = x + w - 14.0f - tx;
    const char* words = full ? tattleWords(card, tw) : "";
    const char* fresh = u != NULL && u->fresh ? portTrGame("Just on stage: it attacks from the next turn.") : NULL;
    float h = 12.0f + 26.0f + 24.0f, ly;
    char buf[16];
    int i, n;
    for (i = 0; i < 16; i++) {
        if (t & (1u << i)) {
            h += 13.0f * (float)portUiTextLines(0.5f, tw - 24.0f, portTrGame(traitHelp(1u << i))) + 3.0f;
        }
    }
    h += t == 0 ? 16.0f : 0.0f;
    h += fresh != NULL ? 13.0f * (float)portUiTextLines(0.5f, tw, fresh) + 3.0f : 0.0f;
    h += extra != NULL ? 13.0f * (float)portUiTextLines(0.5f, tw, extra) + 3.0f : 0.0f;
    h += words[0] != '\0' ? 13.0f * (float)portUiTextLines(0.5f, tw, words) + 5.0f : 0.0f;
    h += hint != NULL ? 13.0f * (float)portUiTextLines(0.5f, w - 24.0f, hint) + 6.0f : 0.0f;
    if (full && h < 96.0f) {
        h = 96.0f;
    }
    portUiWindowKind(PORT_UI_WIN_BATTLE, x, y, w, h, PORT_UI_WHITE, 1.0f);
    portUiFlat(x + 6.0f, y - 7.0f, 6.0f, h - 14.0f, sideColour(side, 0xFF), 3.0f);
    if (full) {
        portUiFlat(x + 18.0f, y - 10.0f, 74.0f, 74.0f, COL_ART, 8.0f);
        if (m != NULL) {
            picDraw(m, x + 20.0f, y - 12.0f, 70.0f, 70.0f, 0xFF);
        }
    }
    ly = y - 6.0f;
    portUiText(tx, ly, 0.62f, PORT_UI_INK, PORT_UI_LEFT | PORT_UI_SQUEEZE, tw - 44.0f, portCardsName(card));
    star(x + w - 28.0f, ly - 12.0f, 0.7f, 1, 0xFF);
    snprintf(buf, sizeof(buf), "%d", cardCost(card));
    portUiText(x + w - 28.0f, ly - 12.0f + 16.0f * 0.6f, 0.6f, PORT_UI_WHITE, PORT_UI_CENTRE | PORT_UI_EDGE, 0.0f, buf);
    ly -= 26.0f;
    {
        const int v[3] = {u != NULL ? u->atk + u->charge : c.atk, u != NULL ? u->hp : c.hp, u != NULL ? u->def : c.def};
        const unsigned col[3] = {COL_ATK, u != NULL && u->hp * 2 <= u->maxHp ? COL_HP_LOW : COL_HP,
                                 v[2] > 0 ? COL_DEF : COL_NONE};
        for (i = 0; i < 3; i++) {
            const float cx = tx + 92.0f * (float)i;
            chip(cx, ly, 30.0f, 18.0f, col[i], v[i], 0.55f, 1.0f);
            portUiText(cx + 35.0f, ly - 9.0f + 16.0f * 0.5f, 0.5f, PORT_UI_HEAD, PORT_UI_LEFT | PORT_UI_SQUEEZE, 54.0f,
                       portTrGame(kWord[i]));
        }
    }
    ly -= 24.0f;
    for (i = 0; i < 16; i++) {
        if (t & (1u << i)) {
            statusIcon(tx + 8.0f, ly - 7.0f, traitStatus(1u << i), 0.32f);
            n = portUiText(tx + 22.0f, ly, 0.5f, PORT_UI_INK, PORT_UI_LEFT, tw - 24.0f, portTrGame(traitHelp(1u << i)));
            ly -= 13.0f * (float)n + 3.0f;
        }
    }
    if (t == 0) {
        portUiText(tx, ly, 0.5f, PORT_UI_DIM, PORT_UI_LEFT, tw, portTrGame("No ability: plain numbers."));
        ly -= 16.0f;
    }
    if (fresh != NULL) {
        n = portUiText(tx, ly, 0.5f, PORT_UI_GOLD, PORT_UI_LEFT, tw, fresh);
        ly -= 13.0f * (float)n + 3.0f;
    }
    if (extra != NULL) {
        n = portUiText(tx, ly, 0.5f, extraRgba, PORT_UI_LEFT, tw, extra);
        ly -= 13.0f * (float)n + 3.0f;
    }
    if (words[0] != '\0') {
        portUiText(tx, ly - 2.0f, 0.5f, PORT_UI_DIM, PORT_UI_LEFT, tw, words);
    }
    if (hint != NULL) {
        const int hl = portUiTextLines(0.5f, w - 24.0f, hint);
        portUiText(0.0f, y - h + 6.0f + 13.0f * (float)hl, 0.5f, PORT_UI_HEAD, PORT_UI_CENTRE, w - 24.0f, hint);
    }
}

/* --- the frame's 2D ------------------------------------------------------------------------------------- */

static int anyPlayable(const Side* p, int s) {
    int h, r;
    for (h = 0; h < p->handN; h++) {
        for (r = 0; r < ROWS; r++) {
            if (canPlay(&sD, s, h, r)) {
                return 1;
            }
        }
    }
    return 0;
}

static int hasEmptyRow(const Side* p) {
    int r;
    for (r = 0; r < ROWS; r++) {
        if (p->rows[r].card <= 0) {
            return 1;
        }
    }
    return 0;
}

static void disp2D(CameraId cam, void* param) {
    static int sLastPhase, sAttackAge;
    const u32 seed = portRandState();
    const int me = localSide();
    const Side* hand = me >= 0 ? &sD.side[me] : NULL;
    const int handShown = hand != NULL && sD.phase != PH_OVER && sD.phase != PH_INTRO;
    const int mine = hand != NULL && sD.active == me && sD.phase == PH_MAIN && hand->pad >= 0;
    const int focus = mine && hand->cursor < hand->handN ? hand->cursor : -1;
    int bannerUp = 0, cost = 0, i;
    char buf[160];
    (void)cam;
    (void)param;
    if (sD.phase == PH_OFF) {
        sLastPhase = PH_OFF;
        return;
    }
    sAttackAge = sD.phase == PH_ATTACK && sLastPhase != PH_ATTACK ? 0 : sAttackAge + 1;
    sLastPhase = sD.phase;
    if (hand != NULL) {
        handLayout(hand);
    }
    if (focus >= 0 && cardCost(hand->hand[focus]) <= hand->sp) {
        cost = cardCost(hand->hand[focus]);
    }
    duelistPanel(0, me, me == 0 ? cost : 0);
    duelistPanel(1, me, me == 1 ? cost : 0);
    stageMarks(me < 0 ? 0 : me, handShown ? sHandY + 4.0f : -1000.0f, mine && hand->mode == 1 ? hand : NULL);
    popsDraw();
    /* the banners */
    if (sD.phase == PH_INTRO) {
        snprintf(buf, sizeof(buf), portTrGame("Tattle cards: %s"), portTrGame(portCardsOpponent(sD.opponent)));
        banner(buf, -1, sD.clock, sD.clock > T_INTRO - 8, 112.0f);
        bannerUp = 1;
    } else if (sD.phase == PH_START) {
        const int closing = sD.clock > T_START - 8;
        const int age = closing ? sD.clock - (T_START - 8) : sD.clock;
        if (sD.side[sD.active].pad >= 0 && sD.active == me) {
            snprintf(buf, sizeof(buf), portTrGame("Turn %d: your turn"), sD.side[sD.active].turns);
        } else {
            snprintf(buf, sizeof(buf), portTrGame("Turn %d: %s"), sD.side[sD.active].turns, sideName(sD.active));
        }
        banner(buf, sD.active, age, closing, 112.0f);
        if (sD.side[sD.active].turns >= LAST_TURN) {
            banner(portTrGame("Last turn!"), -1, age, closing, 60.0f);
        }
        bannerUp = 1;
    } else if (sD.phase == PH_ATTACK && sAttackAge < 34) {
        const int closing = sAttackAge > 26;
        banner(portTrGame("Curtain!"), sD.active, closing ? sAttackAge - 26 : sAttackAge, closing, 112.0f);
        bannerUp = 1;
    } else if (sD.phase == PH_OVER) {
        if (sD.winner < 0) {
            snprintf(buf, sizeof(buf), "%s", portTrGame("The duel is a draw."));
        } else if (sD.opponent == PORT_DUEL_PLAYER && !sRemote && portStateSyncPartyRole() != 1) {
            snprintf(buf, sizeof(buf), portTrGame("Player %d wins the duel!"), sD.winner + 1);
        } else {
            snprintf(buf, sizeof(buf), "%s", portTrGame(sD.winner == (sRemote ? 1 : 0) ? "You win the duel!"
                                                                                          : "You lose the duel."));
        }
        banner(buf, sD.winner, sD.clock, 0, 112.0f);
        bannerUp = 1;
    }
    /* the detail box: a unit looked at (X, a tap), the one under the mouse, else the hand's choice */
    if (!bannerUp) {
        const int slot = sLook ? sLookAt : sHoverSlot;
        if (slot >= 0 && sD.side[slot / ROWS].rows[slot % ROWS].card > 0) {
            const Unit* u = &sD.side[slot / ROWS].rows[slot % ROWS];
            detailBox(u->card, u, slot / ROWS, 1, NULL, 0,
                      sLook ? portTrGame("Left and right: another unit. {B} back.") : NULL);
        } else if (mine && hand->mode == 1 && focus >= 0) {
            const Unit* v = &sD.side[1 - me].rows[hand->row];
            snprintf(buf, sizeof(buf), portTrGame("Across: %s"), v->card > 0 ? portCardsName(v->card) : sideName(1 - me));
            detailBox(hand->hand[focus], NULL, me, 0, buf, PORT_UI_GOLD,
                      portTrGame("Pick a row on the stage for the card: {A} play it, {B} back."));
        } else if (focus >= 0) {
            const int card = hand->hand[focus];
            const char* why = cardCost(card) > hand->sp ? portTrGame("Not enough SP.")
                              : !hasEmptyRow(hand)      ? portTrGame("No empty row for it.")
                                                        : NULL;
            detailBox(card, NULL, me, 0, why, PORT_UI_RED, portTrGame("{A} Play this card   {X} Look at the stage"));
        } else if (mine) {
            help(portTrGame("End your turn: your units on stage attack across their rows."));
        } else if (sD.phase == PH_MAIN && sD.side[sD.active].pad < 0) {
            /* (the side thinking can be this screen's own "You": its own line, a verb that agrees with it) */
            if (strcmp(sideName(sD.active), portTrGame("You")) == 0) {
                snprintf(buf, sizeof(buf), "%s", portTrGame("You are thinking..."));
            } else {
                snprintf(buf, sizeof(buf), portTrGame("%s is thinking..."), sideName(sD.active));
            }
            help(buf);
        }
    }
    flyDraw(me);
    turnTab(me);
    if (handShown) {
        const int nothingLeft = mine && !anyPlayable(hand, me);
        handAnim(hand, me, focus);
        for (i = 0; i <= hand->handN; i++) {
            /* (the chosen card last: over its neighbours) */
            const int k = i < hand->handN ? (i == focus ? -1 : i) : focus;
            int state = CS_PLAIN;
            if (k < 0) {
                continue;
            }
            if (mine) {
                state = cardCost(hand->hand[k]) <= hand->sp && hasEmptyRow(hand) ? CS_PLAYABLE : CS_POOR;
            }
            cardDraw(hand->hand[k], sCardX[k], sHandY + sCardLift[k], state, k == focus, 1.0f);
        }
        if (focus >= 0 && hand->mode == 0) {
            portUiCursor(sCardX[focus] - 6.0f, sHandY + sCardLift[focus] - CARD_H / 2.0f);
        }
        curtainDraw(mine, mine && hand->cursor >= hand->handN, nothingLeft);
        if (mine && hand->cursor >= hand->handN && hand->mode == 0) {
            portUiCursor(sCurtainX - 22.0f, sCurtainY - CURTAIN_H / 2.0f);
        }
    }
    (void)traitName;
    portRandSetState(seed);
}

/* --- the pointer and X: looking at the stage --------------------------------------------------------------- */

static const int kSlotOrder[2 * ROWS] = {2, 1, 0, ROWS + 0, ROWS + 1, ROWS + 2}; /* (the stage left to right) */

static int slotFilled(int slot) {
    return slot >= 0 && slot < 2 * ROWS && sD.side[slot / ROWS].rows[slot % ROWS].card > 0;
}

/* the next unit on stage from slot (dir: +1 right, -1 left), -1 none */
static int lookStep(int slot, int dir) {
    int i, at = 0;
    for (i = 0; i < 2 * ROWS; i++) {
        if (kSlotOrder[i] == slot) {
            at = i;
        }
    }
    for (i = 1; i <= 2 * ROWS; i++) {
        const int k = kSlotOrder[(at + dir * i + 4 * ROWS) % (2 * ROWS)];
        if (slotFilled(k)) {
            return k;
        }
    }
    return -1;
}

/* the unit whose body or plate is at (gx, gy), -1 none */
static int unitUnder(float gx, float gy) {
    int s, r;
    for (s = 0; s < 2; s++) {
        for (r = 0; r < ROWS; r++) {
            const Actor* a = actorAt(s, r);
            Vec at, top, o1, o2;
            float hw;
            if (a == NULL || sD.side[s].rows[r].card <= 0) {
                continue;
            }
            at.x = top.x = a->x;
            at.y = 0.0f;
            top.y = a->height;
            at.z = top.z = a->z;
            btlGetScreenPoint(&at, &o1);
            btlGetScreenPoint(&top, &o2);
            hw = 0.75f * a->width;
            hw = hw < PLATE_W / 2.0f ? PLATE_W / 2.0f : hw;
            if (gx >= o1.x - hw && gx <= o1.x + hw && gy >= o1.y - 6.0f - PLATE_H && gy <= o2.y + 6.0f) {
                return s * ROWS + r;
            }
        }
    }
    return -1;
}

/* X (or B, A) on this screen's controller while looking: the unit looked at changes, or looking ends; its
   presses go no further (sideCommand, a guest's to the host) */
static void lookInput(void) {
    const int me = localSide();
    int pad;
    unsigned short b;
    sLookAte = 0;
    if (sLook && (sD.phase == PH_OVER || sD.phase == PH_OFF)) {
        sLook = 0;
    }
    if (sLook && !slotFilled(sLookAt)) {
        const int n = lookStep(sLookAt, 1); /* (it fell: the next) */
        sLook = n >= 0;
        sLookAt = n;
    }
    if (me < 0) {
        return;
    }
    pad = sRemote ? 0 : sD.side[me].pad;
    if (pad < 0 || pad > 1) {
        return;
    }
    b = portPartyPressed(pad);
    if (b == 0) {
        return;
    }
    sHoverSlot = -1; /* (a controller's press: the mouse's unit no longer shown) */
    if (!sLook) {
        if ((b & PAD_BUTTON_X) && sD.phase >= PH_START && sD.phase < PH_OVER) {
            const int first = lookStep(kSlotOrder[ROWS - 1], 1); /* (the other side's front first) */
            if (first >= 0) {
                sLook = 1;
                sLookAt = first;
                portUiSfx(PORT_UI_SFX_OK);
            } else {
                portUiSfx(PORT_UI_SFX_CANT);
            }
            sLookAte = 1;
        }
        return;
    }
    sLookAte = 1;
    if (b & (PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_A)) {
        sLook = 0;
        portUiSfx(PORT_UI_SFX_BACK);
    } else if (b & (PAD_BUTTON_LEFT | PAD_BUTTON_UP | PAD_BUTTON_RIGHT | PAD_BUTTON_DOWN)) {
        const int n = lookStep(sLookAt, (b & (PAD_BUTTON_LEFT | PAD_BUTTON_UP)) ? -1 : 1);
        if (n >= 0 && n != sLookAt) {
            sLookAt = n;
            portUiSfx(PORT_UI_SFX_MOVE);
        }
    }
}

/* the pointer: what it is over (a hand card, a row, Curtain!) as a command for this screen's side; a unit on
   the stage shows in the detail box while the mouse is over it, and a click or tap on one looks at it */
static void pointer(void) {
    float gx, gy;
    const int me = localSide();
    const int kind = portMenuPoint(&gx, &gy);
    const Side* p;
    int i, t = -1, unit, mine;
    sPointCmd = 0;
    if (kind == 0 || me < 0 || sD.phase == PH_OFF || sD.phase == PH_OVER) {
        return;
    }
    p = &sD.side[me];
    mine = sD.phase == PH_MAIN && sD.active == me;
    handLayout(p);
    if (sD.phase != PH_INTRO) {
        for (i = p->handN - 1; i >= 0 && t < 0; i--) {
            const float x = sHandX0 + sHandStep * (float)i;
            const float lift = i == p->cursor ? CARD_LIFT : 0.0f;
            if (gx >= x && gx <= x + (i == p->handN - 1 ? CARD_W : sHandStep) && gy <= sHandY + lift &&
                gy >= sHandY - CARD_H) {
                t = i;
            }
        }
        if (t < 0 && gx >= sCurtainX && gx <= sCurtainX + CURTAIN_W && gy <= sCurtainY &&
            gy >= sCurtainY - CURTAIN_H) {
            t = TGT_CURTAIN;
        }
    }
    for (i = 0; i < ROWS && t < 0 && mine && p->mode == 1; i++) {
        float x, y;
        rowPoint(me, i, &x, &y);
        if (fabsf(gx - x) < 34.0f && gy > y - 14.0f - PLATE_H && gy < y + 64.0f) {
            t = TGT_ROW + i;
        }
    }
    unit = t < 0 || (t >= TGT_ROW && t < TGT_ROW + ROWS) ? unitUnder(gx, gy) : -1;
    if (kind != 1) {
        sHoverSlot = unit;
    } else {
        if (sLook && t < 0 && unit < 0) {
            sLook = 0; /* (a tap off the units: looking ends) */
            portUiSfx(PORT_UI_SFX_BACK);
            return;
        }
        sLook = 0;
        if (t < 0 && unit >= 0) {
            sLook = 1;
            sLookAt = unit;
            portUiSfx(PORT_UI_SFX_OK);
            return;
        }
    }
    if (t < 0 || !mine) {
        return;
    }
    sPointCmd = (unsigned short)(CMD_POINT | (kind == 1 ? 0 : CMD_HOVER) | (unsigned)t);
}

/* --- the battle's frames ---------------------------------------------------------------------------- */

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static void endBattle(BattleWork* wp) {
    actorsFree();
    picsFree(1);
    wp->flags |= BATTLE_FLAG_INTERRUPTED;
    BattleSetSeq(wp, SEQ_UNKNOWN, 3);
    BattleSetSeq(wp, SEQ_END, 0x7000000);
    sStage = ST_ENDING;
}

static void netSend(void);

static int resultsAct(unsigned action) {
    if (action == PORT_RESULTS_RETRY) {
        sRematch = 1;
        return 1;
    }
    return 0;
}

/* the end on the shared results screen (port/include/port/results.h): who won, the turns, the units fallen, the
   best hit, the prize; Rematch plays the same duel again on the stage */
static void showResults(void) {
    const int me = sRemote ? 1 : 0;
    const Side* mine = &sD.side[me];
    const Side* theirs = &sD.side[1 - me];
    /* (side 1 on pad 2: online, the host's duel against player 2's game, even with the room's link gone) */
    const int twoHere =
        sD.opponent == PORT_DUEL_PLAYER && !sRemote && portStateSyncPartyRole() != 1 && sD.side[1].pad != 2;
    const int outcome = twoHere ? PORT_RESULTS_WON
                        : sD.winner == me ? PORT_RESULTS_WON
                                          : sD.winner < 0 ? PORT_RESULTS_LEFT : PORT_RESULTS_LOST;
    char line[96];
    portResultsBegin("cards.duel", "Tattle cards", outcome,
                     /* (bests only from a win against a card player: a loss's few turns are no record) */
                     sD.opponent == PORT_DUEL_PLAYER || outcome != PORT_RESULTS_WON ? PORT_RESULTS_NO_RECORDS : 0);
    if (twoHere) {
        if (sD.winner < 0) {
            snprintf(line, sizeof(line), "%s", portTrGame("The duel is a draw."));
        } else {
            snprintf(line, sizeof(line), portTrGame("Player %d wins the duel!"), sD.winner + 1);
        }
    } else {
        snprintf(line, sizeof(line), portTrGame("Tattle cards: %s"), sideName(1 - me));
    }
    portResultsSubtitle(line);
    portResultsStatInt("Turns", (sD.halfTurns + 1) / 2, PORT_RESULTS_LOWER);
    snprintf(line, sizeof(line), "%d - %d", mine->hp, theirs->hp);
    portResultsStat("HP left", line);
    snprintf(line, sizeof(line), "%d - %d", theirs->fallen, mine->fallen);
    portResultsStat("Units fallen", line);
    portResultsStatInt("Best hit", mine->bestHit, PORT_RESULTS_HIGHER);
    if (sD.prize > 0) {
        snprintf(line, sizeof(line), portTrGame("A prize of %d coins."), sD.prize);
        portResultsRewardMade(-1, line); /* (portTrGame's already) */
    }
    if (sRemote) {
        portResultsActions(PORT_RESULTS_LEAVE, NULL); /* (the host's game plays on or ends it) */
    } else if (sD.opponent == PORT_DUEL_PLAYER && sD.side[1].pad == 2 && !portStateSyncPlayerInRoom(2)) {
        /* (online, the other player gone from the room: no rematch against nobody, which waited on their turns for
           ever on the stage) */
        portResultsActions(PORT_RESULTS_LEAVE, NULL);
    } else {
        portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_LEAVE, resultsAct);
        portResultsRetryLabel("Rematch");
    }
    portResultsShow(PORT_RESULTS_NOW);
    sResultsShown = 1;
}

static void finish(void) {
    static int sDone;
    const int me = sRemote ? 1 : 0;
    if (sD.phase != PH_OVER) {
        sDone = 0;
        return;
    }
    sDecided = 1;
    if (sDone) {
        return;
    }
    sDone = 1;
    if (sD.winner == 0 && sD.opponent < PORT_DUEL_PLAYER && !sRemote) {
        static const int kPrize[] = {10, 30, 60};
        sD.prize = (signed char)kPrize[sD.opponent];
        portCardsStageWon(sD.opponent, sD.prize);
    }
    if (sD.winner == me && (sD.opponent < PORT_DUEL_PLAYER || sRemote || portStateSyncPartyRole() == 1)) {
        portAchievementCounterMax("cards_won", 1); /* (Card Shark) */
    }
    BattleAudienceJoyEnding();
    BattleAudienceJoySACLecture();
    portCardsPlaybill(sD.opponent, sD.winner == 0 && sD.opponent < PORT_DUEL_PLAYER && !sRemote);
    showResults();
    printf("[cards2] the duel is over: %s (HP %d to %d, %d half-turns)\n",
           sD.winner < 0 ? "a draw" : sD.winner == 0 ? "side 0 wins" : "side 1 wins", sD.side[0].hp, sD.side[1].hp,
           sD.halfTurns);
    fflush(stdout);
}

static void placeHosts(BattleWork* wp) {
    BattleUnit* mario = BattleGetMarioPtr(wp);
    BattleUnit* partner = BattleGetPartyPtr(wp);
    if (mario != NULL) {
        /* (upstage of the left side's outer row, watching his units) */
        BtlUnit_SetPos(mario, -200.0f, 0.0f, -60.0f);
        BtlUnit_SetHomePos(mario, -200.0f, 0.0f, -60.0f);
    }
    if (partner != NULL) {
        BtlUnit_SetPos(partner, -214.0f, 0.0f, -96.0f);
        BtlUnit_SetHomePos(partner, -214.0f, 0.0f, -96.0f);
    }
}

static int seqManagerPre(void) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if ((sStage != ST_BATTLE && sStage != ST_ENDING) || wp == NULL || BattleGetSeq(wp, SEQ_UNKNOWN) != 2) {
        return 0;
    }
    if (sStage == ST_ENDING) {
        return 0;
    }
    BattleStatusWindowSystemOff();
    BattleStatusWindowEventOff();
    if (!sOwnBattle) {
        sOwnBattle = 1;
        actorsForget();
        picsForget();
        juiceForget();
        sCardN = -1;
        sLook = 0;
        sHoverSlot = -1;
        sFxSeen = sD.fxSeq;
        placeHosts(wp);
        cheer(1);
        printf("[cards2] on stage\n");
        fflush(stdout);
    }
    picsMain();
    sUiFrame++;
    lookInput();
    pointer();
    if (!sRemote) {
        if (sD.phase == PH_OVER) {
            sD.clock++;
            if (sD.clock > 40 && sResultsShown && !portResultsUp()) {
                if (sRematch) {
                    /* Rematch: the same duel again, the stage cleared */
                    sRematch = 0;
                    sResultsShown = 0;
                    actorsFree();
                    sLastSeed = sLastSeed * 6364136223846793005ull + 1442695040888963407ull;
                    duelSetup(sLastOpp, sLastDeckN, sLastDeck, sLastSeed);
                    sFxSeen = sD.fxSeq;
                    juiceForget();
                    sCardN = -1;
                    sLook = 0;
                    printf("[cards2] rematch against %s\n", portCardsOpponent(sLastOpp));
                    fflush(stdout);
                } else {
                    sD.phase = PH_OFF;
                    netSend();
                    if (sD.opponent == PORT_DUEL_PLAYER && sD.side[1].pad == 2 && portStateSyncPartyRole() != 1) {
                        sEndOwed = 1; /* (not sent: the room had no link; said once a guest is back) */
                    }
                    endBattle(wp);
                    return 1;
                }
            }
        } else {
            if (portPartyPressed(0) & PAD_TRIGGER_Z) {
                /* (the first controller leaves: a loss) */
                psndSFXOn((const char*)0x20013);
                sD.side[0].hp = 0;
                decide(&sD);
            } else {
                duelStep();
            }
        }
        finish();
        netSend();
    } else if (sD.phase == PH_OFF) {
        endBattle(wp);
        return 1;
    } else if (portPartyPressed(0) & PAD_TRIGGER_Z) {
        /* a guest leaves on its own: the host's game ends the duel (a loss for this side) */
        psndSFXOn((const char*)0x20013);
        portStateSyncPartyLeave(PORT_PARTY_CARDS);
        sGuestLeft = 1;
        sD.phase = PH_OFF;
        endBattle(wp);
        return 1;
    } else {
        finish(); /* (a guest's win: Card Shark) */
    }
    fxShow();
    actorsSync();
    for (i = 0; i < ACTORS; i++) {
        Actor* a = &sAct[i];
        if (a->card != 0) {
            actorStep(a);
        }
        if (a->card != 0 && a->pose >= 0) {
            Vec at = {a->x, 0.0f, a->z};
            if (pm64Of(a->card) >= 0) {
                portPm64EnemyPoseAs(a->pose, pm64Of(a->card)); /* (its host's model drawn as the PM64 sprite) */
            }
            animPoseMain(a->pose);
            if (spmOf(a->card) >= 0) {
                portSpmFoesPoseAs(a->pose, spmOf(a->card)); /* (its stand-in follows the host's step) */
            }
            dispEntry(CAMERA_3D, dispCalcZ(&at), 2, actorDisp, a);
        }
    }
    dispEntry(CAMERA_2D, 0.0f, 2, disp2D, NULL);
    return 1;
}

static int concludedPre(BOOL* r, BattleWork** wp) {
    (void)wp;
    if (sStage != ST_BATTLE) {
        return 0;
    }
    *r = FALSE;
    return 1;
}

/* --- online --------------------------------------------------------------------------------------- */

static void netSend(void) {
    static int sSentAt;
    static unsigned short sSentSeq;
    static signed char sSentPhase, sSentCursor, sSentMode, sSentRow;
    const Side* p = &sD.side[sD.active];
    if (portStateSyncPartyRole() != 1 || sD.opponent != PORT_DUEL_PLAYER || sRemote) {
        return;
    }
    sSentAt++;
    if (sSentAt < 20 && sSentSeq == sD.fxSeq && sSentPhase == sD.phase && sSentCursor == p->cursor &&
        sSentMode == p->mode && sSentRow == p->row) {
        return;
    }
    portStateSyncPartyState(PORT_PARTY_CARDS, &sD, sizeof(sD));
    sSentAt = 0;
    sSentSeq = sD.fxSeq;
    sSentPhase = sD.phase;
    sSentCursor = p->cursor;
    sSentMode = p->mode;
    sSentRow = p->row;
}

int portCardsStageGuest(const void* data, int size, unsigned version) {
    static unsigned sSeen;
    Duel n;
    (void)version;
    if (size != (int)sizeof(Duel)) {
        return 0;
    }
    memcpy(&n, data, sizeof(n));
    if (n.magic != NET_MAGIC || n.phase < PH_OFF || n.phase > PH_OVER || n.active < 0 || n.active > 1) {
        return 1;
    }
    {
        int k;
        for (k = 0; k < 2; k++) {
            const Side* s = &n.side[k];
            if (s->handN < 0 || s->handN > HAND_MAX || s->deckN < 0 || s->deckN > DECK_MAX || s->deckAt < 0 ||
                s->deckAt > s->deckN) {
                return 1;
            }
        }
    }
    if (version == sSeen) {
        return 1;
    }
    sSeen = version;
    if (n.phase == PH_OFF) {
        sD.phase = PH_OFF; /* (the stage's frame ends the battle) */
        sGuestLeft = 0;
        return 1;
    }
    if (sGuestLeft) {
        return 1;
    }
    if (portStateSyncMe() != 2) {
        return 1; /* (players 3 and 4: the duel is the two's own) */
    }
    sD = n;
    if (!sRemote && sStage == ST_OFF && gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle) {
        sRemote = 1;
        goToStage();
    }
    return 1;
}

/* --- the frame (cards_aurora.c's) ----------------------------------------------------------------- */

static void returnToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sReturnPosAsked || sStage != ST_OFF || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle) {
        return;
    }
    if (strcmp(gp->currentMapName, sReturn) != 0) {
        if (!tdMap()) {
            sReturnPosAsked = 0; /* (somewhere else) */
        }
        return;
    }
    if (!marioChkCtrl()) {
        return;
    }
    sReturnPosAsked = 0;
    marioGetPtr()->position = sReturnPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? partyCtrlNo : 1)) != NULL) {
            party->position = sReturnPos; /* (a step to Mario's left, not inside him: rogue_aurora.c) */
            party->position.x -= 30.0f;
            party->position.z -= 10.0f;
        }
    }
    printf("[cards2] back at the table (%.0f %.0f %.0f)\n", sReturnPos.x, sReturnPos.y, sReturnPos.z);
    fflush(stdout);
}

void portCardsStageFrame(void) {
    const SequenceType seq = seqGetSeq();
    if (gp != NULL) {
        returnToSpot();
    }
    if (seq == SEQ_TITLE || seq == SEQ_GAME_OVER || gp == NULL) {
        if (sStage != ST_OFF) {
            actorsForget();
            picsForget();
            sStage = ST_OFF;
            sD.phase = PH_OFF;
            sRemote = 0;
        }
        return;
    }
    if (sStage == ST_ENDING && seq == SEQ_GAME && !gp->inBattle && !tdMap()) {
        sStage = ST_OFF;
    }
    if (sStage == ST_BATTLE && seq == SEQ_GAME && !gp->inBattle && !tdMap() && sOwnBattle) {
        sStage = ST_OFF; /* (left some other way) */
        sD.phase = PH_OFF;
    }
    if (sRemote && portStateSyncPartyRole() != 2 && sD.phase > PH_OFF) {
        /* a guest whose link to the host ended mid-duel: the host's duel is gone with it, as if its end had
           come (else this game waited on the host's turns for ever) */
        printf("[cards2] the host's duel is gone with the link: over\n");
        fflush(stdout);
        sD.phase = PH_OFF;
        sGuestLeft = 1; /* (its states coming again once the link is back: not shown until the host's is over) */
    }
    if (sEndOwed && sStage == ST_OFF && portStateSyncPartyRole() == 1) {
        sEndOwed = 0;
        sD.phase = PH_OFF;
        netSend(); /* (the duel's end to the guest back in the room, which still waits for it) */
        printf("[cards2] the duel's end said to the room again (it ended while no one was linked)\n");
        fflush(stdout);
    }
    /* (side 1 on pad 2: the host's duel against player 2's game; still that once the room has no link left,
       its party role 0 then, and player 2's turns never come: their leave) */
    if ((portStateSyncPartyRole() == 1 || (!sRemote && sD.side[1].pad == 2)) && sStage != ST_OFF &&
        sD.opponent == PORT_DUEL_PLAYER) {
        const unsigned short b = portStateSyncPartyRole() == 1 ? portStateSyncPartyPressed(2) : 0;
        const unsigned left = portStateSyncPartyRole() == 1 ? portStateSyncPartyLeft(PORT_PARTY_CARDS) : 0;
        if (b != 0) {
            sGuestCmd = b;
        }
        if (sD.phase > PH_OFF && sD.phase < PH_OVER && ((left >> 2 & 1u) || !portStateSyncPlayerInRoom(2))) {
            /* the other player left (their Z, or gone from the room): their loss */
            printf("[cards2] player 2 left the duel\n");
            fflush(stdout);
            portCoopNotice("The other player left the duel.");
            sD.side[1].hp = 0;
            decide(&sD);
        }
    }
    if (sRemote && sStage == ST_BATTLE && sOwnBattle && seq == SEQ_GAME && gp->inBattle) {
        /* a guest's presses (its pointer as a command word) to the host's game */
        const unsigned short b = sPointCmd != 0 ? sPointCmd : sLookAte ? 0 : portPartyPressed(0);
        if (b != 0) {
            portStateSyncPartyPress(PORT_PARTY_CARDS, b);
        }
    }
    if (sStage == ST_OFF) {
        sRemote = 0;
    }
}

void portCardsStageInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    actorsForget();
    portModsAddHostMap(TD_MAP, td_map_init, TD_FILES);
    portModHostAddHook(0, kSlot_BattleSequenceManager, (void*)seqManagerPre);
    portModHostAddHook(0, kSlot_BattleCheckConcluded, (void*)concludedPre);
}
