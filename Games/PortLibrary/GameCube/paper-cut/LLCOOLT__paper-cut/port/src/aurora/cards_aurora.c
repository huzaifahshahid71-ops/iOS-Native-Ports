/* Tattle cards (port/include/port/party.h, docs/MODES.md): every enemy in
 * the Tattle Log is a card with its own numbers (HP, its strongest plain
 * attack and its Defense, from the decomp's battle units: port/src/common/
 * tattle_cards_gen.c; the strongest brought down to the top of the scale,
 * portCardStats) and a cost of 1 to 5 stars from them. A deck is up to
 * 8 cards and 20 stars, built on the Modes page from the enemies this file
 * has tattled (or made from them when none is built).
 *
 * A duel is best of five: each round both players play a card from their
 * hand at once, unseen, and the two fight it out: each hit does the
 * attacker's Attack less the other's Defense (1 at least), the cheaper card
 * strikes first (the same cost: both at once), and the first to fall loses
 * the round. Three rounds win the duel.
 *
 * Opponents: the card players at Rogueport's Westside (gor_02), three of
 * them, each harder (their decks are drawn from the whole Tattle Log, more
 * stars each), a few coins for a win; a second controller on this screen;
 * or online the other player. Against a player both draft five cards in
 * turn from the same twelve (the file's own tattles). Online the host's game
 * runs the duel and the other's shows it and sends its presses
 * (portStateSyncParty*, port/include/port/statesync.h). Only the drawing is
 * each player's own (their hand at the front).
 *
 * The field stands still while a duel is up (the system level the game's
 * item scenes use) and the game gets no input; the duel's random numbers are
 * our own. */
#include "port/labs.h"
#include "port/file_pc.h"
#include "port/title_menu.h"
#include "port/file_write.h"
#include "port/achievements.h"
#include "port/cards_journey.h"
#include "port/party.h"
#include "port/playbill.h"
#include "port/pm64.h"
#include "port/pm64_enemy.h"
#include "port/spm_foes.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "pmario_sound.h"
#include <dolphin/os.h>
#include <dolphin/pad.h>

#include <stdio.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */
#include <stdlib.h>
#include <string.h>
static int me(void); /* (below: this screen's side) */

#define ROUNDS_TO_WIN 3
#define POOL 12
#define STEP_FRAMES 26
#define MAX_CARDS PORT_CARDS_DECK

enum { D_OFF, D_DRAFT, D_PICK, D_CLASH, D_OVER };

typedef struct Side {
    int cards[MAX_CARDS];
    int count;
    unsigned used;
    int cursor, pick, score;
    int pad; /* the controller playing it, -1 the computer */
} Side;

static int sState, sAsk, sOpponent, sOwnLevel, sClock;
static Side sSide[2];
static PortPartyRand sRand;
static int sPool[POOL], sPoolCount, sPoolTaken, sPoolCursor, sDraftTurn;
/* the clash: the hit points after each exchange */
static short sStepHp[64][2];
static int sSteps, sRoundWinner, sRound, sWinner, sPrize;
static int sDeck[MAX_CARDS], sDeckCount = -1;
static int sWins[PORT_DUEL_NPCS];
static int sRead;

static const char* const kOpponents[] = {"Westside rookie", "Westside regular", "Westside champion"};

const char* portCardsOpponent(int opponent) {
    if (opponent >= 0 && opponent < PORT_DUEL_NPCS && portCardsJourneyCurrent() >= 0) {
        return portCardsJourneyName(); /* (a card player of the journey: cards_journey_aurora.c) */
    }
    if (opponent >= 0 && opponent < PORT_DUEL_NPCS) {
        return kOpponents[opponent];
    }
    return "Second player";
}

/* --- the cards ---------------------------------------------------------------- */

/* Paper Mario 64's enemies as cards (PORT_CARDS_PM64 + i, with a linked ROM):
 * their host's numbers with PM64's HP and the table's attack and defence on
 * top; owned once met in battle (portPm64EnemySeen). Online only when every
 * player has the ROM (the hello's pm64: portPm64PartnersActive). */
static int pm64Card(int unit) {
    const int i = unit - PORT_CARDS_PM64;
    if (i < 0 || i >= portPm64EnemyCount() || portPm64Linked() == PM64_NONE) {
        return -1;
    }
    if (portStateSyncOn() && !portPm64PartnersActive()) {
        return -1;
    }
    return i;
}

/* Super Paper Mario's enemies as cards (PORT_CARDS_SPM + i, with Super Paper Mario linked: port/include/port/
 * spm_foes.h): the Thousand-Year Door enemy they fight as, its numbers with Paper Cut's twist; owned once met in
 * battle (portSpmFoeSeen). Offline only: the other player may have no disc linked. */
static int spmCard(int unit) {
    const int i = portSpmFoeOfCard(unit);
    if (i < 0 || !portSpmFoesOn()) {
        return -1;
    }
    return i;
}

static const PortCardStats* rawStats(int unit) {
    static PortCardStats sPm64;
    const int i = pm64Card(unit);
    const Pm64EnemyInfo* e;
    const PortCardStats* host;
    if (portCardsJourneyIndex(unit) >= 0) {
        /* a card player's signature card: its host kind's numbers and its own bonus (cards_journey.h) */
        static PortCardStats sSig;
        short hp, atk, def;
        if ((host = portPartyStats(portCardsHost(unit))) == NULL) {
            return NULL;
        }
        portCardsJourneyBonus(unit, &hp, &atk, &def);
        sSig = *host;
        sSig.unit = (short)unit;
        sSig.hp = (short)(host->hp + hp);
        sSig.atk = (short)(host->atk + atk);
        sSig.def = (short)(host->def + def);
        return &sSig;
    }
    if (spmCard(unit) >= 0) {
        static PortCardStats sSpm;
        int atk, def;
        if ((host = portPartyStats(portSpmFoeHost(spmCard(unit)))) == NULL) {
            return NULL;
        }
        portSpmFoeTwist(spmCard(unit), &atk, &def);
        sSpm = *host;
        sSpm.unit = (short)unit;
        sSpm.atk = (short)(host->atk + atk);
        sSpm.def = (short)(host->def + def);
        return &sSpm;
    }
    if (i < 0) {
        return portPartyStats(unit);
    }
    e = portPm64EnemyInfo(i);
    if ((host = portPartyStats(e->host)) == NULL) {
        return NULL;
    }
    sPm64 = *host;
    sPm64.unit = (short)unit;
    sPm64.hp = (short)e->hp;
    sPm64.atk = (short)(host->atk + e->attack);
    sPm64.def = (short)(host->def + e->defense);
    return &sPm64;
}

static int cardListed(int unit) {
    const int i = pm64Card(unit);
    if (portCardsJourneyIndex(unit) >= 0) {
        return portPartyEnemyListed(portCardsHost(unit));
    }
    if (spmCard(unit) >= 0) {
        return portPartyStats(portSpmFoeHost(spmCard(unit))) != NULL;
    }
    return i >= 0 ? portPartyStats(portPm64EnemyInfo(i)->host) != NULL : portPartyEnemyListed(unit);
}

static int cardTattled(int unit) {
    const int i = pm64Card(unit);
    if (portCardsJourneyIndex(unit) >= 0) {
        return cardListed(unit) && portCardsJourneyOwned(unit); /* (won from its player) */
    }
    if (spmCard(unit) >= 0) {
        return cardListed(unit) && portSpmFoeSeen(spmCard(unit));
    }
    return i >= 0 ? cardListed(unit) && portPm64EnemySeen(i) : portPartyEnemyTattled(unit);
}

/* (a PM64 card's name is told from its TTYD cousin's: "Goomba (64)") */
static const char* cardName(int unit) {
    static char sNames[64][48];
    const int i = pm64Card(unit);
    char n[40];
    if (portCardsJourneyIndex(unit) >= 0) {
        return portTrGame(portCardsJourneyCardName(unit));
    }
    if (spmCard(unit) >= 0) {
        /* (a cousin told from its TTYD self as Paper Mario 64's are: "Goomba (SPM)"; its own by its name) */
        static char sSpmNames[64][48];
        const int k = spmCard(unit) % 64;
        portSpmFoeName(spmCard(unit), n, (int)sizeof(n));
        snprintf(sSpmNames[k], sizeof(sSpmNames[k]), portSpmFoeCousin(spmCard(unit)) ? "%s (SPM)" : "%s", n);
        return sSpmNames[k];
    }
    if (i < 0 || i >= 64) {
        return i < 0 ? portPartyEnemyName(unit) : "";
    }
    portPm64EnemyName(i, n, (int)sizeof(n));
    snprintf(sNames[i], sizeof(sNames[i]), "%s (64)", n);
    return sNames[i];
}

/* every card id there may be now: the kinds, then PM64's, then Super Paper Mario's */
#define CARD_IDS (PORT_PARTY_UNITS + 64 + 64 + PORT_CARDS_JOURNEY_MAX)
static int cardIds(int* out) {
    int n = 0, i;
    for (i = 1; i < PORT_PARTY_UNITS; i++) {
        out[n++] = i;
    }
    for (i = 0; i < portPm64EnemyCount() && i < 64; i++) {
        if (pm64Card(PORT_CARDS_PM64 + i) >= 0) {
            out[n++] = PORT_CARDS_PM64 + i;
        }
    }
    for (i = 0; i < portSpmFoeCount() && i < 64; i++) {
        if (spmCard(PORT_CARDS_SPM + i) >= 0) {
            out[n++] = PORT_CARDS_SPM + i;
        }
    }
    for (i = 0; i < portCardsJourneyCards() && i < PORT_CARDS_JOURNEY_MAX; i++) {
        out[n++] = PORT_CARDS_JOURNEY + i; /* (the card players' signature cards: owned once won) */
    }
    return n;
}

/* a card the computer may be dealt: any listed one but the card players' signature cards */
static int dealable(int unit) {
    return portCardsJourneyIndex(unit) < 0 && cardListed(unit);
}

static int power(const PortCardStats* s) {
    return s->hp + 3 * s->atk + 4 * s->def;
}

/* The most a card's numbers weigh (power): the top of the five-star band.
 * The strongest kinds (the bosses: the Shadow Queen's 150 HP, Bonetail's
 * 200; an Amazy Dayzee's 20 Attack) are brought down to it, so a five-star
 * card is one of a kind but no card wins every round: their HP first (to a
 * third of it at least), so they keep their Attack, then if need be their
 * Attack and Defense alike. Whole numbers only: an online duel plays out
 * the same. */
#define CARD_POWER_MAX 60

/* A card's numbers as it plays (and shows) them */
PortCardStats portCardStats(int unit) {
    const PortCardStats* raw = rawStats(unit);
    PortCardStats c = {0};
    if (raw == NULL) {
        return c;
    }
    c = *raw;
    if (power(&c) > CARD_POWER_MAX) {
        const int hits = 3 * c.atk + 4 * c.def;
        int hp = CARD_POWER_MAX - hits;
        hp = hp < CARD_POWER_MAX / 3 ? CARD_POWER_MAX / 3 : hp;
        c.hp = (short)(hp < c.hp ? hp : c.hp);
        if (c.hp + hits > CARD_POWER_MAX) {
            const int room = CARD_POWER_MAX - c.hp;
            c.atk = (short)(c.atk * room / hits);
            c.def = (short)(c.def * room / hits);
            c.atk = c.atk < 1 ? 1 : c.atk;
        }
    }
    return c;
}

static int cardPower(int unit) {
    const PortCardStats c = portCardStats(unit);
    return power(&c);
}

int portCardStars(int unit) {
    const PortCardStats* s;
    int p;
    if (!cardListed(unit)) {
        return 0;
    }
    s = rawStats(unit);
    if (s == NULL || s->hp <= 0) {
        return 0;
    }
    p = cardPower(unit);
    return p < 10 ? 1 : p < 18 ? 2 : p < 30 ? 3 : p < 50 ? 4 : 5;
}

int portCardsOwned(int unit) {
    return portCardStars(unit) > 0 && cardTattled(unit);
}

static void path(char* out, size_t size) {
    snprintf(out, size, "%s/cards.txt", portSettingsUserPath());
}

static void save(void) {
    char p[1024];
    FILE* f;
    int i;
    path(p, sizeof(p));
    f = portFileWriteOpen(p, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "deck");
    for (i = 0; i < sDeckCount; i++) {
        fprintf(f, " %d", sDeck[i]);
    }
    fprintf(f, "\nwins %d %d %d\n", sWins[0], sWins[1], sWins[2]);
    portFileWriteClose(f, p);
}

static void readSaved(void) {
    char p[1024], line[256];
    FILE* f;
    if (sRead) {
        return;
    }
    sRead = 1;
    sDeckCount = 0;
    path(p, sizeof(p));
    f = portFopen(p, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        if (strncmp(line, "deck", 4) == 0) {
            const char* q = line + 4;
            int n, at;
            while (sDeckCount < MAX_CARDS && sscanf(q, "%d%n", &n, &at) == 1) {
                sDeck[sDeckCount++] = n;
                q += at;
            }
        } else if (strncmp(line, "wins", 4) == 0) {
            sscanf(line + 4, "%d %d %d", &sWins[0], &sWins[1], &sWins[2]);
        }
    }
    fclose(f);
}

int portCardsBuilt(int* units) {
    readSaved();
    memcpy(units, sDeck, sizeof(int) * (size_t)sDeckCount);
    return sDeckCount;
}

void portCardsSetDeck(const int* units, int n) {
    readSaved();
    sDeckCount = n < 0 ? 0 : n > MAX_CARDS ? MAX_CARDS : n;
    memcpy(sDeck, units, sizeof(int) * (size_t)sDeckCount);
    save();
}

int portCardsWins(int opponent) {
    readSaved();
    return opponent >= 0 && opponent < PORT_DUEL_NPCS ? sWins[opponent] : 0;
}

/* Paper Mario 64 enemies in the modes ("pm64_enemies", port/include/port/pm64_enemy.h): a dealt deck's cards (the
 * card players') in the setting's mix of PM64 cards (the order they're taken in: one in four, two, three or all
 * first); without the setting, as they were shuffled. Offline only (the setting is). */
static int mixShare(void) {
    return portPm64EnemiesActive() ? portPm64ModeFoesMix() : -1;
}

static void mixPm64(int* cand, int n) {
    int pm[CARD_IDS], other[CARD_IDS], np = 0, no = 0, ip = 0, io = 0, k;
    const int share = mixShare();
    if (share < 0) {
        return;
    }
    for (k = 0; k < n; k++) {
        if (pm64Card(cand[k]) >= 0) {
            pm[np++] = cand[k];
        } else {
            other[no++] = cand[k];
        }
    }
    for (k = 0; k < n; k++) {
        /* a PM64 card while they're under their share of those taken so far */
        if (ip < np && (io >= no || ip * 100 < share * (k + 1))) {
            cand[k] = pm[ip++];
        } else {
            cand[k] = other[io++];
        }
    }
}

/* the strongest cards that fit, then the cheapest to fill it */
static int autoDeck(int* out, int (*can)(int unit), int stars, int maxStars, PortPartyRand* shuffle) {
    int ids[CARD_IDS], cand[CARD_IDS], n = 0, i, j, count = 0, used = 0;
    const int all = cardIds(ids);
    for (i = 0; i < all; i++) {
        if (can(ids[i]) && portCardStars(ids[i]) <= maxStars) {
            cand[n++] = ids[i];
        }
    }
    if (shuffle != NULL) {
        for (i = n - 1; i > 0; i--) {
            const int k = portPartyBelow(shuffle, i + 1);
            const int t = cand[i];
            cand[i] = cand[k];
            cand[k] = t;
        }
        mixPm64(cand, n);
    } else {
        for (i = 0; i < n; i++) {
            for (j = i + 1; j < n; j++) {
                if (cardPower(cand[j]) > cardPower(cand[i])) {
                    const int t = cand[i];
                    cand[i] = cand[j];
                    cand[j] = t;
                }
            }
        }
    }
    for (i = 0; i < n && count < MAX_CARDS; i++) {
        const int s = portCardStars(cand[i]);
        int dup = 0;
        for (j = 0; j < count; j++) {
            dup |= strcmp(cardName(out[j]), cardName(cand[i])) == 0;
        }
        /* room left for the rest at one star each */
        if (!dup && used + s + (MAX_CARDS - count - 1) <= stars) {
            out[count++] = cand[i];
            used += s;
        }
    }
    return count;
}

static int deckValid(const int* units, int n) {
    int i, stars = 0;
    if (n <= 0) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (!portCardsOwned(units[i])) {
            return 0;
        }
        stars += portCardStars(units[i]);
    }
    return stars <= PORT_CARDS_STARS;
}

const char* portCardsName(int unit) {
    return cardName(unit);
}

/* Tattle cards 2.0's decks: a cost curve (Star Power grows a star a turn, so a deck of five-star cards plays
 * nothing for four turns): for each slot's cost the strongest card of that cost (shuffle NULL) or a random one,
 * a cheaper one when there is none; no two of a name */
static int curveDeck(int* out, int (*can)(int unit), const int* costs, PortPartyRand* shuffle) {
    int ids[CARD_IDS], n = 0, i, k, count = 0;
    const int all = cardIds(ids);
    for (i = 0; i < all; i++) {
        if (can(ids[i]) && portCardStars(ids[i]) > 0) {
            ids[n++] = ids[i];
        }
    }
    for (k = 0; k < MAX_CARDS && n > 0; k++) {
        int want, best = -1, seen = 0;
        for (want = costs[k]; want >= 1 && best < 0; want--) {
            for (i = 0; i < n; i++) {
                int j, dup = 0;
                if (portCardStars(ids[i]) != want) {
                    continue;
                }
                for (j = 0; j < count; j++) {
                    dup |= strcmp(cardName(out[j]), cardName(ids[i])) == 0;
                }
                if (dup) {
                    continue;
                }
                seen++;
                if (shuffle != NULL ? portPartyBelow(shuffle, seen) == 0
                                    : best < 0 || cardPower(ids[i]) > cardPower(best)) {
                    best = ids[i];
                }
            }
        }
        if (best >= 0) {
            out[count++] = best;
        }
    }
    return count;
}

/* the player's deck on the stage: the one built when it is valid, else a curve of the file's strongest */
int portCardsStageDeck(int* out) {
    static const int kCurve[MAX_CARDS] = {1, 1, 2, 2, 3, 3, 4, 4};
    const char* force = getenv("TTYD_CARDS_DECK");
    if (force != NULL && force[0] != '\0') {
        /* (tests: the player's deck by card ids, "513,514,..." (PM64's from 512 with a linked ROM); the ones with
           no numbers here dropped, never the file's deck) */
        int n = 0;
        char* end;
        while (*force != '\0' && n < MAX_CARDS) {
            const long id = strtol(force, &end, 0);
            if (end == force) {
                break;
            }
            if (id > 0 && rawStats((int)id) != NULL) {
                out[n++] = (int)id;
            }
            force = *end == ',' ? end + 1 : end;
        }
        printf("[cards2] TTYD_CARDS_DECK: %d cards\n", n);
        fflush(stdout);
        if (n > 0) {
            return n;
        }
    }
    readSaved();
    if (deckValid(sDeck, sDeckCount)) {
        memcpy(out, sDeck, sizeof(int) * (size_t)sDeckCount);
        return sDeckCount;
    }
    return curveDeck(out, portCardsOwned, kCurve, NULL);
}

/* a Westside card player's deck on the stage: dealt on a curve from the whole Tattle Log, dearer each */
int portCardsDealt(int opponent, int* out, unsigned long long seed) {
    static const int kCurves[PORT_DUEL_NPCS][MAX_CARDS] = {
        {1, 1, 1, 1, 2, 2, 2, 2}, {1, 1, 2, 2, 3, 3, 4, 4}, {1, 2, 2, 3, 3, 4, 5, 5}};
    PortPartyRand deal;
    if (opponent < 0 || opponent >= PORT_DUEL_NPCS) {
        return 0;
    }
    if (portCardsJourneyCurrent() >= 0) {
        return portCardsJourneyDeal(out, seed); /* (a card player of the journey: their own deck) */
    }
    deal.s = seed ^ 0xC0FFEEull * (unsigned long long)(opponent + 1);
    return curveDeck(out, dealable, kCurves[opponent], &deal);
}

/* a duel finished: played, and against a Westside card player won, its goal and rank (the rookie 1, the
   regular 2, the champion 3); local to this device, so an online duel counts in each game alike */
void portCardsPlaybill(int opponent, int won) {
    static const char* const kGoal[PORT_DUEL_NPCS] = {"first_win", "regular", "champion"};
    portModePlayed(PB_CARDS);
    if (portCardsJourneyCurrent() >= 0 && opponent >= 0 && opponent < PORT_DUEL_NPCS) {
        /* a card player of the journey: their record, card and goals (cards_journey_aurora.c), not the Westside's */
        if (won) {
            portModeGoal(PB_CARDS, "first_win");
        }
        portCardsJourneyResult(won);
        return;
    }
    if (won && opponent >= 0 && opponent < PORT_DUEL_NPCS) {
        portModeGoal(PB_CARDS, "first_win");
        portModeGoal(PB_CARDS, kGoal[opponent]);
        portModeRank(PB_CARDS, opponent + 1);
    }
    /* past the champion, the collection (cards come from the adventure's tattles): half the Tattle Log's cards
       owned 4, every one 5 */
    if (portCardsWins(PORT_DUEL_NPCS - 1) > 0 || (won && opponent == PORT_DUEL_NPCS - 1)) {
        int i, listed = 0, owned = 0;
        for (i = 1; i < PORT_PARTY_UNITS; i++) {
            if (portCardStars(i) > 0) {
                listed++;
                owned += portCardsOwned(i) != 0;
            }
        }
        printf("[cards] playbill: %d of %d Tattle Log cards owned\n", owned, listed);
        if (listed > 0 && owned >= listed) {
            portModeRank(PB_CARDS, 5);
        } else if (listed > 0 && owned * 2 >= listed) {
            portModeRank(PB_CARDS, 4);
        }
    }
}

void portCardsStageWon(int opponent, int prize) {
    readSaved();
    if (opponent >= 0 && opponent < PORT_DUEL_NPCS && portCardsJourneyCurrent() < 0) {
        sWins[opponent]++;
        save();
    }
    pouchAddCoin(prize); /* the game's: in every game of a session alike */
}

int portCardsDeck(int* units) {
    const int* deck = sDeck;
    int count;
    readSaved();
    count = sDeckCount;
    if (deckValid(deck, count)) {
        memcpy(units, deck, sizeof(int) * (size_t)count);
        return count;
    }
    return autoDeck(units, portCardsOwned, PORT_CARDS_STARS, 5, NULL);
}

/* --- online, each player in their own game ("sync what matters", port/statesync.h) ---------------
 * A duel against the other player: the host's game plays it (side 0 the host's controller, side 1
 * player 2's presses from their game) and sends its state; player 2's game shows it from their
 * side (sRemote) and sends their presses. The card players' duels stay each game's own. */

static int sRemote;                /* a guest: the host's duel shown here */
static int sWatch;                 /* ...to a player who isn't in it (player 3 or 4): watched, its presses not sent */
static int sLeftDuel;              /* a guest that left the host's duel (Z): not shown again until it is over */
static int sHosted;                /* the host: this duel is against player 2's game (begun online) */
static int sEndOwed;               /* the host: such a duel ended while no one was linked: its end said on relinking */
static unsigned short sNow[2];    /* this frame's presses, each side's controller */

static int duelOnline(void) {
    return sRemote || (sOpponent == PORT_DUEL_PLAYER && portStateSyncPartyRole() == 1);
}

/* the presses read this frame (once: player 2's come once, taken as they're read) */
static void readPresses(void) {
    if (sState == D_OFF) {
        sNow[0] = sNow[1] = 0; /* (the other player's presses are taken only while a duel is on: quiz_aurora.c) */
        return;
    }
    sNow[0] = portPartyPressed(0);
    sNow[1] = sOpponent == PORT_DUEL_PLAYER && portStateSyncPartyRole() == 1 ? portStateSyncPartyPressed(2)
                                                                             : portPartyPressed(1);
}

static unsigned short pressedNow(int pad) {
    return pad >= 0 && pad < 2 ? sNow[pad] : 0;
}

typedef struct DuelNet {
    int state, opponent, clock;
    Side side[2];
    int pool[POOL], poolCount, poolTaken, poolCursor, draftTurn;
    short stepHp[64][2];
    int steps, roundWinner, round, winner, prize;
} DuelNet;

static void netFill(DuelNet* n) {
    memset(n, 0, sizeof(*n));
    n->state = sState;
    n->opponent = sOpponent;
    n->clock = sClock;
    memcpy(n->side, sSide, sizeof(n->side));
    memcpy(n->pool, sPool, sizeof(n->pool));
    n->poolCount = sPoolCount;
    n->poolTaken = sPoolTaken;
    n->poolCursor = sPoolCursor;
    n->draftTurn = sDraftTurn;
    memcpy(n->stepHp, sStepHp, sizeof(n->stepHp));
    n->steps = sSteps;
    n->roundWinner = sRoundWinner;
    n->round = sRound;
    n->winner = sWinner;
    n->prize = sPrize;
}

/* the host: a duel against the other player to their game when it changed (every half second at
   least, and its end) */
static void netSend(void) {
    static DuelNet sSent;
    static int sSentAt, sLive;
    DuelNet now;
    if (portStateSyncPartyRole() != 1 || (sOpponent != PORT_DUEL_PLAYER && !sLive)) {
        return;
    }
    netFill(&now);
    if (sState == D_OFF) {
        now.opponent = PORT_DUEL_PLAYER; /* (the end of the one shown there) */
    }
    sSentAt++;
    if (sSentAt < 30 && now.state == sSent.state && now.round == sSent.round && now.poolTaken == sSent.poolTaken &&
        !memcmp(now.side, sSent.side, sizeof(now.side)) && now.poolCursor == sSent.poolCursor) {
        return;
    }
    portStateSyncPartyState(PORT_PARTY_CARDS, &now, sizeof(now));
    sSent = now;
    sSentAt = 0;
    sLive = sState != D_OFF;
}

static void disp(CameraId camId, void* param);
static void end(void);

/* a host's duel that this game can show: every number from the network that indexes a table here in its
   range (a host on another build, or a bad packet, is refused instead of read past a table's end) */
static int netValid(const DuelNet* n) {
    int k;
    if (n->state < D_OFF || n->state > D_OVER || n->opponent < 0 || n->opponent > PORT_DUEL_PLAYER ||
        n->steps < 0 || n->steps >= (int)(sizeof(n->stepHp) / sizeof(n->stepHp[0])) || n->clock < 0 ||
        n->poolCount < 0 || n->poolCount > POOL || n->poolCursor < 0 || n->poolCursor >= POOL ||
        n->poolTaken < 0 || n->roundWinner < -2 || n->roundWinner > 1 || n->winner < -1 || n->winner > 1) {
        return 0;
    }
    for (k = 0; k < 2; k++) {
        const Side* s = &n->side[k];
        if (s->count < 0 || s->count > MAX_CARDS || s->pick < -1 || s->pick >= MAX_CARDS || s->cursor < 0 ||
            s->cursor >= MAX_CARDS || (s->pick >= 0 && s->pick >= s->count && s->count > 0)) {
            return 0;
        }
    }
    return 1;
}

/* a guest: the host's duel against this player shown here, this player's presses sent */
static int guestFrame(void) {
    static unsigned sSeen;
    DuelNet n;
    static unsigned char sBuf[4096];
    unsigned version = 0;
    const int got = portStateSyncPartyStateGet(PORT_PARTY_CARDS, sBuf, sizeof(sBuf), &version);
    if (got > 0 && got != (int)sizeof(n) && !sRemote && portCardsStageGuest(sBuf, got, version)) {
        return portCardsStageActive(); /* (Tattle cards 2.0: the host's duel on this game's stage) */
    }
    if (got == (int)sizeof(n)) {
        memcpy(&n, sBuf, sizeof(n));
    }
    if (got == (int)sizeof(n) && version != sSeen && (sState == D_OFF || sRemote)) {
        sSeen = version;
        if (sLeftDuel) {
            if (n.state == D_OFF) {
                sLeftDuel = 0; /* (the host's duel is over: its next one is shown here again) */
                printf("[cards] the host's duel this player left is over\n");
                fflush(stdout);
            }
            goto shown;
        }
        if (!netValid(&n)) {
            static int sWarned;
            if (!sWarned) {
                sWarned = 1;
                printf("[cards] a duel from the host this game can't show: left out\n");
                fflush(stdout);
            }
            goto shown; /* (the last good one stays) */
        }
        if (n.state == D_OFF) {
            if (sRemote) {
                sRemote = 0;
                end();
                printf("[cards] the host's duel is over\n");
                fflush(stdout);
            }
            return 1;
        }
        if (!sRemote && (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle)) {
            /* (shown once this game is in the field: a guest still loading the host's room took the field's
               system level for the duel, and the room's load waited under it for ever) */
            sSeen = 0;
            return 0;
        }
        if (!sRemote) {
            sRemote = 1;
            /* (the duel is the host's against player 2: player 3's and 4's games watch it) */
            sWatch = portStateSyncMe() != 2;
            marioStSystemLevel(1);
            statusWinForceClose();
            sOwnLevel = 1;
            printf(sWatch ? "[cards] the host's duel against player 2 watched here\n"
                          : "[cards] the host's duel against this player shown here\n");
            fflush(stdout);
        }
        sState = n.state;
        sOpponent = n.opponent;
        sClock = n.clock;
        memcpy(sSide, n.side, sizeof(sSide));
        memcpy(sPool, n.pool, sizeof(sPool));
        sPoolCount = n.poolCount;
        sPoolTaken = n.poolTaken;
        sPoolCursor = n.poolCursor;
        sDraftTurn = n.draftTurn;
        memcpy(sStepHp, n.stepHp, sizeof(sStepHp));
        sSteps = n.steps;
        sRoundWinner = n.roundWinner;
        sRound = n.round;
        if (n.winner != sWinner && n.winner >= 0 && !sWatch && n.winner == me()) {
            portAchievementCounterMax("cards_won", 1); /* (a guest's win: Card Shark) */
        }
        sWinner = n.winner;
        sPrize = n.prize;
    }
shown:
    if (!sRemote) {
        return 0;
    }
    if (gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle) {
        const unsigned short b = portPartyPressed(0);
        if (b & PAD_TRIGGER_Z) {
            /* this player's own leave (as the host's first controller's Z): the host's game ends the duel
               against them; a watcher only stops watching */
            psndSFXOn((const char*)0x20013);
            if (!sWatch) {
                portStateSyncPartyLeave(PORT_PARTY_CARDS);
            }
            printf(sWatch ? "[cards] this player stopped watching the host's duel\n"
                          : "[cards] this player left the host's duel\n");
            fflush(stdout);
            sRemote = 0;
            sLeftDuel = 1;
            end();
            return 0;
        }
        if (!sWatch) {
            portStateSyncPartyPress(PORT_PARTY_CARDS, b);
        }
        dispEntry(CAMERA_2D, 904.0f, 1, disp, NULL);
    }
    return 1;
}

int portCardsAtTable(void) {
    /* (or the title's Modes hub: a duel picked there is played at the Westside's table, title_menu.h) */
    return (gp != NULL && seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, "gor_02") == 0) ||
           portTitleModesOverTitle();
}

int portCardsActive(void) {
    return sState != D_OFF || portCardsStageActive();
}

int portCardsPad(void) {
    return sState != D_OFF || portCardsStageActive();
}

int portCardsDuel(int opponent, const char** why) {
    int deck[MAX_CARDS];
    const int journey = portCardsJourneyCurrent() >= 0 && opponent < PORT_DUEL_PLAYER;
    portCardsJourneyCancel(); /* (unless it is the journey's own ask: cards_journey_aurora.c) */
    if (portReplayActive()) {
        *why = "Not during a replay.";
        return 0;
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (sState != D_OFF || portCardsStageActive() || portQuizActive()) {
        *why = "A party game is already up.";
        return 0;
    }
    if (opponent == PORT_DUEL_PLAYER && portStateSyncPartyRole() == 2) {
        *why = "Online, the host starts a duel between players: it shows here too.";
        return 0;
    }
    if (opponent < PORT_DUEL_PLAYER) {
        if (!portCardsAtTable() && !journey) {
            *why = "The card players sit at Rogueport's Westside.";
            return 0;
        }
        if (portCardsDeck(deck) < ROUNDS_TO_WIN * 2 - 1) {
            *why = "Tattle at least five enemies for a deck first.";
            return 0;
        }
    }
    sAsk = opponent + 1;
    return 1;
}

/* gor_02.c (PORT_CARDS_TALK_ASK): a Westside card player asks before any duel (args[0]: which one); out:
 * args[1] 1 when one is offered (the texts set), 0 the talk only */
int portEvtCardsAsk(EventEntry* event, int isFirstCall) {
    const int* on = portSettingsFind("cards_talk");
    const int offered = (on == NULL || *on) && portModeOn("cards") && sAsk == 0;
    (void)isFirstCall;
    if (offered) {
        portCardsJourneyAskTexts();
        printf("[cards] %s asks: a duel?\n", portCardsOpponent(evtGetValue(event, event->args[0])));
    }
    evtSetValue(event, event->args[1], offered);
    return EVT_RETURN_DONE;
}

/* gor_02.c: a Westside card player's ask answered (args[0]: which one, args[1]: the row, 0 Yes); on Yes the
 * duel begins once Mario is free, as from the menu, when one can now (online
 * too: the talk is the game's, the same frame in every game of the session) */
int portEvtCardsTalk(EventEntry* event, int isFirstCall) {
    const int* on = portSettingsFind("cards_talk");
    const char* why = NULL;
    const int opponent = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (evtGetValue(event, event->args[1]) != 0) {
        printf("[cards] %s: no duel, No chosen\n", portCardsOpponent(opponent));
        return EVT_RETURN_DONE;
    }
    if ((on == NULL || *on) && portModeOn("cards") && sAsk == 0) { /* (Tattle cards switched off: talk only) */
        if (opponent >= 0 && opponent < PORT_DUEL_NPCS && !portCardsDuel(opponent, &why)) {
            printf("[cards] no duel on talking: %s\n", why);
            if (why != NULL) {
                portCoopNotice(why); /* (said, not only logged) */
            }
        }
    }
    return EVT_RETURN_DONE;
}

/* --- the duel ------------------------------------------------------------------ */

static int unused(const Side* s, int i) {
    return i >= 0 && i < s->count && !(s->used >> i & 1u);
}

static int fight(int a, int b, int record) {
    const PortCardStats ca = portCardStats(a), cb = portCardStats(b);
    const PortCardStats* sa = &ca;
    const PortCardStats* sb = &cb;
    const int starsA = portCardStars(a), starsB = portCardStars(b);
    int hpA = sa->hp, hpB = sb->hp;
    const int hitA = sa->atk - sb->def > 1 ? sa->atk - sb->def : 1; /* what A's hit does to B */
    const int hitB = sb->atk - sa->def > 1 ? sb->atk - sa->def : 1;
    int steps = 0;
    if (record) {
        sStepHp[0][0] = (short)hpA;
        sStepHp[0][1] = (short)hpB;
    }
    while (hpA > 0 && hpB > 0 && steps < 62) {
        if (starsA < starsB) {
            hpB -= hitA;
            if (hpB > 0) {
                hpA -= hitB;
            }
        } else if (starsB < starsA) {
            hpA -= hitB;
            if (hpA > 0) {
                hpB -= hitA;
            }
        } else {
            hpA -= hitB;
            hpB -= hitA;
        }
        steps++;
        if (record) {
            sStepHp[steps][0] = (short)(hpA > 0 ? hpA : 0);
            sStepHp[steps][1] = (short)(hpB > 0 ? hpB : 0);
        }
    }
    if (record) {
        sSteps = steps;
    }
    if (hpA <= 0 && hpB <= 0) {
        return -1;
    }
    if (hpA > 0 && hpB > 0) { /* (neither can fall: the tougher one stands) */
        return hpA * sb->hp >= hpB * sa->hp ? 0 : 1;
    }
    return hpA > 0 ? 0 : 1;
}

static int aiPick(void) {
    Side* me = &sSide[1];
    const Side* them = &sSide[0];
    int best = -1, bestScore = -1000, i, j;
    for (i = 0; i < me->count; i++) {
        int score = 0;
        if (!unused(me, i)) {
            continue;
        }
        if (sOpponent == PORT_DUEL_ROOKIE) {
            score = portPartyBelow(&sRand, 100);
        } else if (sOpponent == PORT_DUEL_REGULAR) {
            score = cardPower(me->cards[i]) + portPartyBelow(&sRand, 20);
        } else {
            for (j = 0; j < them->count; j++) { /* the card that beats most of what's left to the player */
                if (unused(them, j)) {
                    const int w = fight(me->cards[i], them->cards[j], 0);
                    score += w == 0 ? 10 : w < 0 ? 3 : 0;
                }
            }
            score = score * 4 - portCardStars(me->cards[i]) + portPartyBelow(&sRand, 4);
        }
        if (score > bestScore) {
            bestScore = score;
            best = i;
        }
    }
    return best;
}

static void firstFree(Side* s) {
    int i;
    for (i = 0; i < s->count; i++) {
        if (unused(s, i)) {
            s->cursor = i;
            return;
        }
    }
}

static void startRound(void) {
    int k;
    sRound++;
    for (k = 0; k < 2; k++) {
        sSide[k].pick = -1;
        if (!unused(&sSide[k], sSide[k].cursor)) {
            firstFree(&sSide[k]);
        }
    }
    sState = D_PICK;
    sClock = 0;
}

static void begin(int opponent) {
    int k;
    memset(sSide, 0, sizeof(sSide));
    sOpponent = opponent;
    sRound = 0;
    sWinner = -1;
    sPrize = 0;
    /* (the clock read without moving it: online the host's, in the same frame of every game) */
    sRand.s = (unsigned long long)portLockstepClock() ^ 0xC0FFEEull * (unsigned long long)(opponent + 1);
    sSide[0].pad = 0;
    sSide[1].pad = opponent == PORT_DUEL_PLAYER ? 1 : -1;
    sHosted = opponent == PORT_DUEL_PLAYER && portStateSyncPartyRole() == 1;
    sEndOwed = 0;
    if (opponent < PORT_DUEL_PLAYER) {
        static const int kStars[] = {14, 20, 26};
        static const int kMax[] = {2, 4, 5};
        sSide[0].count = portCardsDeck(sSide[0].cards);
        if (portCardsJourneyCurrent() >= 0) {
            sSide[1].count = portCardsJourneyDeal(sSide[1].cards, sRand.s); /* (a card player of the journey) */
        } else {
            PortPartyRand deal = sRand;
            sSide[1].count = autoDeck(sSide[1].cards, dealable, kStars[opponent], kMax[opponent], &deal);
        }
        if (mixShare() >= 0) {
            int pm = 0;
            for (k = 0; k < sSide[1].count; k++) {
                pm += pm64Card(sSide[1].cards[k]) >= 0;
            }
            printf("[cards] %s's deck: %d of %d Paper Mario 64 cards (mix %d%%)\n", portCardsOpponent(opponent), pm,
                   sSide[1].count, mixShare());
        }
        startRound();
    } else {
        /* the pool: the file's tattles first, then any enemy, the same in both games */
        int ids[CARD_IDS], cand[CARD_IDS], n = 0, i, pass, at;
        const int all = cardIds(ids);
        sPoolCount = 0;
        for (pass = 0; pass < 2 && sPoolCount < POOL; pass++) {
            n = 0;
            for (at = 0; at < all; at++) {
                int j, dup = 0;
                i = ids[at];
                if (portCardStars(i) == 0 || (pass == 0 && !portCardsOwned(i)) ||
                    (pass == 1 && portCardsJourneyIndex(i) >= 0)) {
                    continue;
                }
                for (j = 0; j < sPoolCount; j++) {
                    dup |= sPool[j] == i || strcmp(cardName(sPool[j]), cardName(i)) == 0;
                }
                if (!dup) {
                    cand[n++] = i;
                }
            }
            while (n > 0 && sPoolCount < POOL) {
                int j = portPartyBelow(&sRand, n);
                int d, dup = 0;
                if (mixShare() >= 0) {
                    /* Paper Mario 64's cards in the setting's share of the pool (the next of the kind wanted) */
                    int pm = 0, k;
                    for (d = 0; d < sPoolCount; d++) {
                        pm += pm64Card(sPool[d]) >= 0;
                    }
                    for (k = 0; k < n; k++) {
                        const int c = (j + k) % n;
                        if ((pm64Card(cand[c]) >= 0) == (pm * 100 < mixShare() * (sPoolCount + 1))) {
                            j = c;
                            break;
                        }
                    }
                }
                for (d = 0; d < sPoolCount; d++) {
                    dup |= strcmp(cardName(sPool[d]), cardName(cand[j])) == 0;
                }
                if (!dup) {
                    sPool[sPoolCount++] = cand[j];
                }
                cand[j] = cand[--n];
            }
        }
        sPoolTaken = 0;
        sPoolCursor = 0;
        sDraftTurn = 0;
        sState = D_DRAFT;
    }
    for (k = 0; k < 2; k++) {
        sSide[k].pick = -1;
    }
    marioStSystemLevel(1);
    statusWinForceClose(); /* the HUD out of the duel's way */
    sOwnLevel = 1;
    psndSFXOn("SFX_QUIZ_START1");
    printf("[cards] duel against %s\n", portCardsOpponent(opponent));
    fflush(stdout);
}

static void end(void) {
    if (sOwnLevel) {
        marioStSystemLevel(0);
        statusWinForceCloseClear(); /* the HUD back as the field has it */
        sOwnLevel = 0;
    }
    sState = D_OFF;
    netSend(); /* (online, each in their own game: the other player's game closes it too) */
    if (sHosted && portStateSyncPartyRole() != 1) {
        sEndOwed = 1; /* (not sent: the room had no link; a guest whose session resumes still shows it) */
    }
    sHosted = 0;
}

/* the snake draft: 1 2 2 1 1 2 2 1 1 2 */
static int drafter(int taken) {
    static const unsigned char kOrder[10] = {0, 1, 1, 0, 0, 1, 1, 0, 0, 1};
    return kOrder[taken % 10];
}

static void moveCursor(int* cursor, int count, unsigned short b, int columns, unsigned taken) {
    int step = 0, tries;
    if (b & PAD_BUTTON_UP) {
        step = -columns;
    } else if (b & PAD_BUTTON_DOWN) {
        step = columns;
    } else if (columns > 1 && (b & PAD_BUTTON_LEFT)) {
        step = -1;
    } else if (columns > 1 && (b & PAD_BUTTON_RIGHT)) {
        step = 1;
    }
    if (step == 0 || count <= 0) {
        return;
    }
    for (tries = 0; tries < count; tries++) {
        *cursor = (*cursor + step + count) % count;
        if (!(taken >> *cursor & 1u)) {
            break;
        }
    }
    psndSFXOn((const char*)0x20005);
}

/* --- drawing ------------------------------------------------------------------ */

#define WIN_X (-300.0f)
#define WIN_Y 212.0f
#define WIN_W 600.0f
#define WIN_H 424.0f

/* this screen's player: the guest's game puts the second side at the front
 * (a card player's duel online is the host's: the other games watch it) */
static int me(void) {
    if (sRemote && !sWatch) {
        return 1; /* (each in their own game: the host's duel, shown in the guest's) */
    }
    return 0; /* (a watcher: the host's side at the front) */
}

static void stars(char* out, size_t size, int n) {
    int i;
    for (i = 0; i < n && (size_t)i + 1 < size; i++) {
        out[i] = '*';
    }
    out[i < (int)size ? i : (int)size - 1] = '\0';
}

static void cardLine(float x, float y, int unit, unsigned rgba, int hp) {
    const PortCardStats c = portCardStats(unit);
    const PortCardStats* s = &c;
    char line[96], st[8];
    stars(st, sizeof(st), portCardStars(unit));
    portPartyText(x, y, 0.6f, rgba, 250.0f, cardName(unit));
    if (hp == 0) {
        /* a clash's card that fell: said so, in red ("HP 0" read as a wrong number) */
        snprintf(line, sizeof(line), portTrGame("Knocked out  ATK %d  DEF %d  %s"), s->atk, s->def, st);
        portPartyText(x + 10.0f, y - 17.0f, 0.55f, PORT_UI_RED, 0.0f, line);
        return;
    }
    snprintf(line, sizeof(line), portTrGame("HP %d  ATK %d  DEF %d  %s"), hp >= 0 ? hp : s->hp, s->atk, s->def, st);
    portPartyText(x + 10.0f, y - 17.0f, 0.55f, rgba == PORT_UI_INK ? PORT_UI_HEAD : rgba, 0.0f, line);
}

/* a hand from y down to no lower than bottom (the help's top): rows closer together when it's long, and past
 * that a window of rows that follows the cursor, "..." where more are above or below */
#define ROW_STEP 40.0f
#define ROW_STEP_MIN 34.0f
#define ROW_HEIGHT 30.0f /* a card's two lines */
static void handDisp(float x, float y, float bottom, const Side* s, int showCursor) {
    const float room = y - bottom - ROW_HEIGHT;
    float step = ROW_STEP;
    int i, first = 0, shown = s->count;
    if (s->count > 1 && room < ROW_STEP * (float)(s->count - 1)) {
        step = room / (float)(s->count - 1);
        if (step < ROW_STEP_MIN) {
            /* scrolled: a row of the room is kept for each "..." */
            step = ROW_STEP_MIN;
            shown = (int)((room - 2.0f * 14.0f) / step) + 1;
            shown = shown < 1 ? 1 : shown;
            first = s->cursor - shown / 2;
            first = first > s->count - shown ? s->count - shown : first;
            first = first < 0 ? 0 : first;
        }
    }
    if (shown < s->count) {
        y -= 14.0f;
        if (first > 0) {
            portPartyText(x, y + 12.0f, 0.5f, PORT_UI_HEAD, 0.0f, "...");
        }
        if (first + shown < s->count) {
            portPartyText(x, y - (float)(shown - 1) * step - ROW_HEIGHT - 2.0f, 0.5f, PORT_UI_HEAD, 0.0f, "...");
        }
    }
    for (i = first; i < first + shown; i++) {
        const float row = y - (float)(i - first) * step;
        unsigned c = unused(s, i) ? PORT_UI_INK : PORT_UI_GREY;
        if (showCursor && i == s->cursor && unused(s, i)) {
            c = s->pick >= 0 ? PORT_UI_GOOD : PORT_UI_BLUE;
            portPartyCursor(x - 14.0f, row - 8.0f, 0.6f);
        }
        cardLine(x, row, s->cards[i], c, -1);
    }
}

/* side k is this screen's player, named "You" (its lines take "you take", not "<name> takes") */
static int isYou(int k) {
    return sOpponent == PORT_DUEL_PLAYER ? duelOnline() && !(sRemote && sWatch) && k == me() : k == 0;
}

static const char* sideName(int k) {
    static char sName[2][48];
    if (sOpponent == PORT_DUEL_PLAYER) {
        if (duelOnline() && !(sRemote && sWatch)) {
            snprintf(sName[k], sizeof(sName[k]), "%s", portTrGame(k == me() ? "You" : "The other player"));
        } else {
            snprintf(sName[k], sizeof(sName[k]), portTrGame("Player %d"), k + 1);
        }
    } else {
        snprintf(sName[k], sizeof(sName[k]), "%s",
                 portTrGame(k == 0 ? "You" : portCardsOpponent(sOpponent)));
    }
    return sName[k];
}

static void disp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    const int front = me(), back = 1 - front;
    const int bothHere = sOpponent == PORT_DUEL_PLAYER && !duelOnline();
    const char* help = sRemote && sWatch ? portTrGame("{Z}: stop watching.") : portTrGame(sState == D_OVER ? "{A}: leave the table." :
                                  "Up and down (left and right): a card. {A}: take it or play it. {Z} on the first controller: leave.");
    /* the help's room: the window's, short of a touch control over its foot (the C disc on a phone held
       sideways sat on "take it or play it", J1 mm_cards_touch); three lines of it at most */
    const float helpW = portUiTouchRight(WIN_X + 26.0f, WIN_Y - WIN_H + 34.0f + 3.0f * 24.0f * 0.6f, WIN_W - 52.0f,
                                         3.0f * 24.0f * 0.6f + 6.0f) - (WIN_X + 26.0f);
    /* the help's top (it goes up a line for each it wraps to): the lists end above it */
    const float listBottom = WIN_Y - WIN_H + 34.0f + 12.0f + 6.0f +
                             (float)(portPartyTextLines(0.6f, helpW, help) - 1) * 24.0f * 0.6f;
    char line[160];
    static PortUiOpen sUi; /* the window opening and closing as the game's (port/ui_kit.h) */
    int i;
    (void)camId;
    if (sState == D_OFF) {
        return; /* (queued before a save state or rewind put this frame back, and since closed) */
    }
    (void)param;
    sUi.sound = 1;
    if (!portPartyWindowOpen(&sUi, WIN_X, WIN_Y, WIN_W, WIN_H)) { /* (opening as the game's windows: party.h) */
        portRandSetState(seed);
        return;
    }
    {
        /* the top line: the score at the right edge, the title before it made smaller to fit (a long
           opponent's name, a language's longer words) */
        float titleRoom = WIN_W - 52.0f, scale = 0.75f;
        if (sState != D_DRAFT) {
            float w;
            snprintf(line, sizeof(line), "%s %d - %d %s", sideName(front), sSide[front].score, sSide[back].score,
                     sideName(back));
            w = portPartyTextWidth(line, 0.6f);
            w = w > (WIN_W - 52.0f) * 0.5f ? (WIN_W - 52.0f) * 0.5f : w;
            portPartyText(WIN_X + WIN_W - 26.0f - w, WIN_Y - 28.0f, 0.6f, PORT_UI_INK, w + 1.0f, line);
            titleRoom -= w + 16.0f;
        }
        snprintf(line, sizeof(line), portTrGame("Tattle cards: %s"), portTrGame(portCardsOpponent(sOpponent)));
        if (portPartyTextWidth(line, scale) > titleRoom) {
            scale = titleRoom / portPartyTextWidth(line, 1.0f);
        }
        portPartyText(WIN_X + 26.0f, WIN_Y - 26.0f - (0.75f - scale) * 12.0f, scale, PORT_UI_BLUE, 0.0f, line);
    }
    if (sState == D_DRAFT) {
        const int who = drafter(sPoolTaken);
        unsigned taken = 0;
        for (i = 0; i < sSide[0].count; i++) {
            int j;
            for (j = 0; j < sPoolCount; j++) {
                taken |= (unsigned)(sPool[j] == sSide[0].cards[i]) << j;
            }
        }
        for (i = 0; i < sSide[1].count; i++) {
            int j;
            for (j = 0; j < sPoolCount; j++) {
                taken |= (unsigned)(sPool[j] == sSide[1].cards[i]) << j;
            }
        }
        if (isYou(who)) {
            snprintf(line, sizeof(line), portTrGame("The draft: you take a card (%d of %d each)"),
                     sSide[who].count + 1, PORT_CARDS_HAND);
        } else {
            snprintf(line, sizeof(line), portTrGame("The draft: %s takes a card (%d of %d each)"), sideName(who),
                     sSide[who].count + 1, PORT_CARDS_HAND);
        }
        portPartyText(WIN_X + 26.0f, WIN_Y - 56.0f, 0.6f, PORT_UI_INK, WIN_W - 52.0f, line);
        for (i = 0; i < sPoolCount; i++) {
            const float x = WIN_X + 40.0f + (i % 2) * 280.0f;
            const float y = WIN_Y - 90.0f - (i / 2) * 44.0f;
            unsigned c = (taken >> i & 1u) ? PORT_UI_GREY : PORT_UI_INK;
            if (i == sPoolCursor) {
                c = PORT_UI_BLUE;
                portPartyCursor(x - 14.0f, y - 8.0f, 0.6f);
            }
            cardLine(x, y, sPool[i], c, -1);
        }
    } else if (sState == D_PICK) {
        snprintf(line, sizeof(line), portTrGame("Round %d: play a card"), sRound);
        portPartyText(WIN_X + 26.0f, WIN_Y - 56.0f, 0.6f, PORT_UI_INK, 0.0f, line);
        handDisp(WIN_X + 46.0f, WIN_Y - 90.0f, listBottom, &sSide[front], 1);
        if (bothHere) {
            handDisp(WIN_X + 330.0f, WIN_Y - 90.0f, listBottom, &sSide[back], 1);
        } else {
            int left = 0;
            for (i = 0; i < sSide[back].count; i++) {
                left += unused(&sSide[back], i);
            }
            snprintf(line, sizeof(line), portTrGame("%s: %d cards left"), sideName(back), left);
            portPartyText(WIN_X + 330.0f, WIN_Y - 90.0f, 0.6f, PORT_UI_INK, 250.0f, line);
            portPartyText(WIN_X + 330.0f, WIN_Y - 120.0f, 0.6f, sSide[back].pick >= 0 ? PORT_UI_GOOD : PORT_UI_HEAD,
                          0.0f, portTrGame(sSide[back].pick >= 0 ? "Ready!" : "Choosing..."));
        }
    } else if (sState == D_CLASH || sState == D_OVER) {
        const int step = sClock / STEP_FRAMES < sSteps ? sClock / STEP_FRAMES : sSteps;
        if (sState == D_CLASH || sRoundWinner >= -1) {
            int k;
            for (k = 0; k < 2; k++) {
                const int side = k == 0 ? front : back;
                const Side* s = &sSide[side];
                const float x = WIN_X + 50.0f + k * 290.0f;
                if (s->pick < 0) {
                    continue;
                }
                portPartyText(x, WIN_Y - 70.0f, 0.6f, PORT_UI_HEAD, 0.0f, sideName(side));
                cardLine(x, WIN_Y - 96.0f, s->cards[s->pick], PORT_UI_INK, sStepHp[step][side]);
            }
            portPartyText(WIN_X + 280.0f, WIN_Y - 100.0f, 0.8f, PORT_UI_RED, 0.0f, "VS");
        }
        if (sState == D_CLASH && step >= sSteps) {
            if (sRoundWinner < 0) {
                snprintf(line, sizeof(line), "%s", portTrGame("Both fall: no one takes the round."));
            } else if (isYou(sRoundWinner)) {
                snprintf(line, sizeof(line), "%s", portTrGame("You take the round!"));
            } else {
                snprintf(line, sizeof(line), portTrGame("%s takes the round!"), sideName(sRoundWinner));
            }
            portPartyText(WIN_X + 40.0f, WIN_Y - 190.0f, 0.75f, PORT_UI_GOOD, WIN_W - 80.0f, line);
        }
        if (sState == D_OVER) {
            if (sWinner < 0) {
                snprintf(line, sizeof(line), "%s", portTrGame("The duel is a draw."));
            } else if (sOpponent == PORT_DUEL_PLAYER && (!duelOnline() || (sRemote && sWatch))) {
                snprintf(line, sizeof(line), portTrGame("Player %d wins the duel!"), sWinner + 1);
            } else {
                snprintf(line, sizeof(line), "%s", portTrGame(sWinner == front ? "You win the duel!" : "You lose the duel."));
            }
            portPartyText(WIN_X + 40.0f, WIN_Y - 230.0f, 0.9f, PORT_UI_BLUE, WIN_W - 80.0f, line);
            if (sPrize > 0) {
                snprintf(line, sizeof(line), portTrGame("A prize of %d coins."), sPrize);
                portPartyText(WIN_X + 40.0f, WIN_Y - 270.0f, 0.65f, PORT_UI_INK, 0.0f, line);
            }
        }
    }
    portPartyTextAbove(WIN_X + 26.0f, WIN_Y - WIN_H + 34.0f, 0.6f, PORT_UI_HEAD, helpW, help);
    portRandSetState(seed);
}

/* --- the game's frame ------------------------------------------------------------ */

static void sideInput(int k) {
    Side* s = &sSide[k];
    unsigned short b;
    unsigned taken = s->used;
    if (s->pick >= 0) {
        return;
    }
    if (s->pad < 0) {
        if (sClock > 40 + k * 10) { /* the computer "thinks" a moment */
            s->pick = aiPick();
            s->cursor = s->pick;
        }
        return;
    }
    b = pressedNow(s->pad);
    moveCursor(&s->cursor, s->count, b, 1, taken);
    if ((b & PAD_BUTTON_A) && unused(s, s->cursor)) {
        s->pick = s->cursor;
        psndSFXOn((const char*)0x20012);
    }
}

void portCardsFrame(void) {
    int k;
    static int sTestAsked;
    const char* test = getenv("TTYD_PARTY_GAME_TEST");
    if (!sTestAsked && gp != NULL && seqGetSeq() == SEQ_GAME && test != NULL && strncmp(test, "duel", 4) == 0) {
        /* tests: duelN (0 rookie .. 2 champion, 3 the other player) once a game runs (docs/TECHNICAL.md) */
        const char* why = "";
        sTestAsked = 1;
        if (!portCardsDuel(atoi(test + 4), &why)) {
            printf("[cards] test duel refused: %s\n", why);
        }
    }
    portCardsStageFrame();
    portCardsJourneyFrame(); /* (the card players of the journey: cards_journey_aurora.c) */
    if (portStateSyncPartyRole() == 2 && guestFrame()) {
        return; /* (online: the host's duel against this player, shown here) */
    }
    if (sRemote && portStateSyncPartyRole() != 2) {
        /* a guest whose link to the host ended with the host's duel shown: it is gone with the host (else this
           game took the shown duel as its own, side 1 on a controller no one holds, and waited for ever) */
        sRemote = 0;
        sLeftDuel = 0;
        end();
        printf("[cards] the host's duel is gone with the link: over\n");
        fflush(stdout);
        return;
    }
    if (portCardsStageActive()) {
        sAsk = 0;
        sNow[0] = sNow[1] = 0;
        return; /* (Tattle cards 2.0: the duel is on the stage, cards_stage_aurora.c) */
    }
    readPresses();
    if (sHosted || portStateSyncPartyRole() == 1) {
        /* online: the other player left the duel against them (their Z, or gone from the room): it ends here,
           and so on every guest's game (end's state). Gone with the room's last link too: the host is no longer
           linked then (a party role of 0, the room waiting), and side 1's presses would never come again */
        const unsigned left = portStateSyncPartyRole() == 1 ? portStateSyncPartyLeft(PORT_PARTY_CARDS) : 0;
        if (sState != D_OFF && sOpponent == PORT_DUEL_PLAYER &&
            ((left >> 2 & 1u) || !portStateSyncPlayerInRoom(2))) {
            printf("[cards] player 2 left the duel: over\n");
            fflush(stdout);
            portCoopNotice("The other player left the duel.");
            psndSFXOn((const char*)0x20013);
            end();
            return;
        }
    }
    if (sEndOwed && sState == D_OFF && portStateSyncPartyRole() == 1) {
        sEndOwed = 0;
        sOpponent = PORT_DUEL_PLAYER;
        netSend(); /* (the duel's end to the guest back in the room) */
        printf("[cards] the duel's end said to the room again (it ended while no one was linked)\n");
        fflush(stdout);
    }
    if (sState == D_OFF) {
        if (sAsk == 0) {
            return;
        }
        if (portReplayActive() || seqGetSeq() != SEQ_GAME ||
            (sAsk - 1 < PORT_DUEL_PLAYER && !portCardsAtTable() && portCardsJourneyCurrent() < 0)) {
            sAsk = 0;
            return;
        }
        if (!portPartyFieldReady()) {
            return; /* the menu closing, Mario free (the same frame in both games online) */
        }
        k = sAsk - 1;
        sAsk = 0;
        if (portCardsStageOn() && !sRemote) {
            int deck[MAX_CARDS];
            const int n = portCardsStageDeck(deck);
            if (n > 0) {
                portCardsStageBegin(k, n, deck, (unsigned long long)portLockstepClock() ^ 0x7A77E5ull);
                return;
            }
        }
        begin(k);
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        end();
        return;
    }
    if (pressedNow(0) & PAD_TRIGGER_Z) {
        psndSFXOn((const char*)0x20013);
        end();
        return;
    }
    sClock++;
    switch (sState) {
    case D_DRAFT: {
        const int who = drafter(sPoolTaken);
        const unsigned short b = pressedNow(sSide[who].pad);
        unsigned taken = 0;
        int i, j;
        for (k = 0; k < 2; k++) {
            for (i = 0; i < sSide[k].count; i++) {
                for (j = 0; j < sPoolCount; j++) {
                    taken |= (unsigned)(sPool[j] == sSide[k].cards[i]) << j;
                }
            }
        }
        if (taken >> sPoolCursor & 1u) {
            for (j = 0; j < sPoolCount; j++) {
                if (!(taken >> j & 1u)) {
                    sPoolCursor = j;
                    break;
                }
            }
        }
        moveCursor(&sPoolCursor, sPoolCount, b, 2, taken);
        if (sClock % 600 == 0) {
            /* (tests: who the draft waits on) */
            printf("[cards] draft: waiting on side %d (controller %d), %d of %d taken\n", who, sSide[who].pad,
                   sPoolTaken, sPoolCount);
            fflush(stdout);
        }
        if ((b & PAD_BUTTON_A) && !(taken >> sPoolCursor & 1u)) {
            Side* s = &sSide[who];
            s->cards[s->count++] = sPool[sPoolCursor];
            sPoolTaken++;
            printf("[cards] draft: side %d takes %s (%d of %d)\n", who, cardName(sPool[sPoolCursor]), sPoolTaken,
                   sPoolCount);
            fflush(stdout);
            psndSFXOn((const char*)0x20012);
            if (sPoolTaken >= PORT_CARDS_HAND * 2 || sPoolTaken >= sPoolCount) {
                startRound();
            }
        }
        break;
    }
    case D_PICK:
        sideInput(0);
        sideInput(1);
        if (sClock % 600 == 0) {
            printf("[cards] round %d: waiting on the picks (side 0 %d, side 1 %d)\n", sRound, sSide[0].pick,
                   sSide[1].pick);
            fflush(stdout);
        }
        if (sSide[0].pick >= 0 && sSide[1].pick >= 0) {
            printf("[cards] round %d: both cards played\n", sRound);
            fflush(stdout);
            sRoundWinner = fight(sSide[0].cards[sSide[0].pick], sSide[1].cards[sSide[1].pick], 1);
            sSide[0].used |= 1u << sSide[0].pick;
            sSide[1].used |= 1u << sSide[1].pick;
            sState = D_CLASH;
            sClock = 0;
            psndSFXOn("SFX_QUESTION_MARK1");
        }
        break;
    case D_CLASH:
        if (sClock == sSteps * STEP_FRAMES) {
            if (sRoundWinner >= 0) {
                sSide[sRoundWinner].score++;
            }
            psndSFXOn(sRoundWinner < 0 ? "SFX_BAD_SOUND1" :
                      (sRoundWinner == me() || (sOpponent == PORT_DUEL_PLAYER && !duelOnline())) ? "SFX_GOOD_SOUND1"
                                                                                                        : "SFX_BAD_SOUND1");
        }
        if (sClock >= sSteps * STEP_FRAMES + 100) {
            int left0 = 0, left1 = 0, i;
            for (i = 0; i < sSide[0].count; i++) {
                left0 += unused(&sSide[0], i);
            }
            for (i = 0; i < sSide[1].count; i++) {
                left1 += unused(&sSide[1], i);
            }
            if (sSide[0].score >= ROUNDS_TO_WIN || sSide[1].score >= ROUNDS_TO_WIN || left0 == 0 || left1 == 0 ||
                sRound >= ROUNDS_TO_WIN * 2 - 1) {
                sWinner = sSide[0].score > sSide[1].score ? 0 : sSide[1].score > sSide[0].score ? 1 : -1;
                if (sWinner == 0 && sOpponent < PORT_DUEL_PLAYER) {
                    static const int kPrize[] = {10, 30, 60};
                    readSaved();
                    if (portCardsJourneyCurrent() < 0) {
                        sWins[sOpponent]++; /* (the Westside's; a journey player's record is cards_journey's) */
                        save();
                    }
                    sPrize = kPrize[sOpponent];
                    pouchAddCoin(sPrize); /* the game's: in every game of a session alike */
                }
                portCardsPlaybill(sOpponent, sWinner == 0 && sOpponent < PORT_DUEL_PLAYER);
                if (sWinner == me()) {
                    portAchievementCounterMax("cards_won", 1); /* (Card Shark, port/include/port/achievements.h) */
                }
                sRoundWinner = -2; /* (the last cards stay up) */
                printf("[cards] the duel is over: %s (%d to %d)\n",
                       sWinner < 0 ? "a draw" : sWinner == 0 ? "side 0 wins" : "side 1 wins", sSide[0].score,
                       sSide[1].score);
                fflush(stdout);
                sState = D_OVER;
                sClock = 0;
                psndSFXOn(sWinner == me() ? "SFX_GOOD_SOUND2" : "SFX_BAD_SOUND2");
            } else {
                startRound();
            }
        }
        break;
    case D_OVER:
        if (sClock > 30 && ((pressedNow(0) | pressedNow(1)) & PAD_BUTTON_A)) {
            psndSFXOn((const char*)0x20013);
            end();
        }
        break;
    }
    if (sState != D_OFF) {
        dispEntry(CAMERA_2D, 904.0f, 1, disp, NULL);
    }
    netSend(); /* (online, each in their own game: the other player's game shows it) */
}
