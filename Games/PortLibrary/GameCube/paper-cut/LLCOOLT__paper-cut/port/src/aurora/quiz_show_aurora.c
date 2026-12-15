/* Thwomp's Quiz Show (port/include/port/party.h, docs/MODES.md): the quiz party as a quiz show hosted by the
 * Thwomp, TTYD's own quiz host (the stone Thwomp of Shhwonk Fortress, rels/hei/src/hei_07.c, and the X-Naut
 * Fortress, rels/aji/src/aji_04.c), with its music (BGM_EVT_QUIZ1 for the show, BGM_EVT_QUIZ2 while a question
 * is up, on BGM channel 1 with the room's own held on channel 0, as those rooms do) and its sounds.
 *
 * A lobby (player 1 in already; the others press A; Length, Difficulty, Spoiler-safe; Start), then with two
 * players or more a show of rounds: Warm-up, Pictures and tunes, Closest number, and the final (the first right
 * answer takes it, a wrong one costs points and locks that player out; the player in last place holds the
 * Underdog Star: their first right answer there counts double). One player alone plays Thwomp's Trial, the
 * game's own rule: five right before three wrong, then on for a record until the third wrong answer.
 *
 * Every question comes from the game's own data and is put in words by each game from what it is about (item,
 * badge, enemy, tune, partner ids and numbers: QDesc), so every language reads it in its own words, online too:
 * the items' table, the item shops' shelves (quiz_shops.inc), the enemies' battle units
 * (tattle_cards_gen.c), Goombella's Tattles and the Tattle Log's places (battle_monosiri.c), the areas' music,
 * the Crystal Stars, the partners. Pictures are the game's own icons (an item's or badge's, drawn black for a
 * silhouette; the partners' faces of the battle menu).
 *
 * Input: each player's own controller (A, B, X, Y the answers; the stick or d-pad and A for the dial), and a
 * click or a tap on an answer, a dial key or a lobby row for player 1 at this computer (an online guest: its own
 * player; the click becomes the button press it stands for, so the online messages are the old quiz's).
 *
 * Online, each player in their own game ("sync what matters", port/statesync.h): the host's game runs the show
 * and sends ShowNet on the quiz's channel (PORT_PARTY_QUIZ); its size tells it from the old quiz's state
 * (quiz_aurora.c, kept to show an older host's quiz). The field stands still while it is up. */
#include "port/achievements.h"
#include "port/menu_tap.h"
#include "port/party.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/statesync.h"
#include "port/playbill.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle_monosiri.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <dolphin/os.h>
#include <dolphin/pad.h>

#include <SDL3/SDL_timer.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "quiz_shops.inc"

#define PLAYERS 4
#define CARD_FRAMES 170
#define REVEAL_FRAMES 170
#define DIAL_FRAMES 900
#define TRIAL_GATE 5
#define TRIAL_STRIKES 3

enum { Z_OFF, Z_LOBBY, Z_CARD, Z_ASK, Z_REVEAL, Z_RESULTS };
enum { SH_CHOICE, SH_TRUEFALSE, SH_ORDER, SH_DIAL };
enum { R_WARMUP, R_PICTURES, R_NUMBERS, R_FINAL, R_COUNT };

/* the question kinds (what QDesc's numbers mean) */
enum {
    QK_HP,          /* subject item; opt numbers */
    QK_FP,
    QK_SELL,        /* subject item: what a shop gives for it */
    QK_BP,          /* subject badge */
    QK_DEAREST,     /* opt items */
    QK_BADGE,       /* opt items: the one badge */
    QK_MOSTHP,      /* opt units */
    QK_DEF,         /* subject unit; opt numbers */
    QK_ATK,
    QK_SILHOUETTE,  /* subject item (its icon black); opt items */
    QK_ICON,        /* subject item named; opt items as icons */
    QK_DESCRIBED,   /* subject item's description; opt items */
    QK_TATTLE,      /* subject unit's Tattle; opt units */
    QK_WHERE,       /* subject unit; opt places (kPlaces index) */
    QK_TUNE,        /* subject tune (kTunes index); opt places */
    QK_ORDER_STARS, /* opt items (Crystal Stars) */
    QK_ORDER_PALS,  /* opt partners (PartyId) */
    QK_TF_HP,       /* subject, subject2 items */
    QK_TF_EHP,      /* units */
    QK_TF_BP,       /* badges */
    QK_DIAL_SELL,   /* subject item; value */
    QK_DIAL_EHP,    /* subject unit */
    QK_DIAL_HP,     /* subject item */
    QK_COUNT
};

/* a question as sent: what it is about, never its words */
typedef struct QDesc {
    unsigned char kind, shape, count, silhouette;
    signed char right;     /* the right answer (choice, true/false) */
    signed char order[4];  /* SH_ORDER: the answers' indices in the right order */
    signed char pad[3];
    short subject, subject2;
    short opt[4];
    int value; /* SH_DIAL: the right number */
} QDesc;

typedef struct ShowNet {
    unsigned magic;
    int state, round, inRound, number, total, clock, limit, trial;
    unsigned joined, underdog, underdogUsed, locked, answered;
    int score[PLAYERS], pick[PLAYERS], gain[PLAYERS], streak[PLAYERS], dial[PLAYERS], orderN[PLAYERS];
    signed char order[PLAYERS][4];
    int winner, winnerScore;
    int strikes, rights, best;
    int line, lineArg, shake;
    int row, length, difficulty, spoilers;
    int fastest[PLAYERS], bestStreak[PLAYERS], closest[PLAYERS];
    QDesc q;
} ShowNet;
#define SHOW_MAGIC 0x51534832u /* "QSH2" */

static ShowNet S; /* the show (the host's own; a guest's copy of the host's) */
static int sAsked, sOwnLevel, sLeft;
static PortPartyRand sRand;
static int sLastWinner = -1, sLastScore;
static int sTrialRecord;
static int sTick; /* frames while up: the shake and the drawing's own time */
static unsigned short sUsed[64];
static int sUsedN;

int portQuizShowActive(void) {
    return S.state != Z_OFF;
}

int portQuizShowLastWinner(int* score) {
    *score = sLastScore;
    return sLastWinner;
}

int portQuizShowStart(const char** why) {
    if (portReplayActive()) {
        *why = "Not during a replay.";
        return 0;
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (S.state != Z_OFF || portCardsActive()) {
        *why = "A party game is already up.";
        return 0;
    }
    if (portStateSyncPartyRole() == 2) {
        *why = "Online, the host starts the quiz: it shows here too.";
        return 0;
    }
    sAsked = 1;
    return 1;
}

/* --- the Thwomp's lines (English portTr keys; the translations in port/assets/lang/<code>/quiz_show.txt) ---- */

enum {
    L_WELCOME, L_TRIAL, L_R1, L_R2, L_R3, L_FINAL, L_UNDERDOG, L_ASK1, L_ASK2, L_ASK3, L_ASK4, L_TUNE,
    L_RIGHT1, L_RIGHT2, L_RIGHT3, L_WRONG1, L_WRONG2, L_WRONG3, L_NOBODY, L_GATE, L_STRIKE, L_OUT, L_WIN,
    L_DRAW, L_EXACT, L_SOLO_END, L_COUNT
};
static const char* const kLines[L_COUNT] = {
    "Welcome to THWOMP'S QUIZ SHOW! Answer right, or get STOMPED!",
    "Alone? Then it's my trial: five right before three wrong!",
    "Round one: a warm-up. Don't embarrass yourselves!",
    "Round two: pictures and tunes. Eyes AND ears open!",
    "Round three: closest number wins. Guess, but guess WELL!",
    "The final! The first right answer takes it. A wrong one costs you!",
    "Player %d, you're last... Take the Underdog Star. Don't waste it!",
    "Think fast!",
    "Well? WELL?",
    "Hmph. An easy one.",
    "Let's see you get THIS one!",
    "Listen closely...",
    "CORRECT! ...Hmph. Lucky.",
    "RIGHT! I'm almost impressed!",
    "Correct! The crowd goes wild! ...I'm the crowd.",
    "WRONG! STOMP!",
    "Nope! Not even close!",
    "WRONG! Do you even play this game?",
    "Nobody? NOBODY?! Unbelievable!",
    "FIVE RIGHT! My gate opens... but can you keep going?",
    "Strike %d! Three and you're OUT!",
    "Three strikes! OUT! Come back when you've studied!",
    "Player %d wins! Take your applause and GO!",
    "A draw?! I demand a rematch!",
    "EXACTLY right! Who told you?!",
    "Not bad... for a solo act.",
};

static void say(int line, int arg, int shake) {
    S.line = line;
    S.lineArg = arg;
    S.shake = shake;
    if (shake) {
        sTick = 0; /* (the shake runs from now) */
    }
}

/* --- the data: places and tunes ---------------------------------------------------------------------------- */

/* The Tattle Log's places (the location tags of the listed enemies, one each), by first appearance in the
 * unit table: the same order in every game of a build. "menu_monosiri_nara" is left out: it is the catch-all
 * of the enemies met all over (Goombas, Koopas, the X-Nauts, the bosses' second forms). */
#define PLACES_MAX 32
static const char* sPlaces[PLACES_MAX];
static int sPlaceCount = -1;

static const char* placeTagOf(int unit) {
    const TattleEntry* t = unit > 0 && unit < PORT_PARTY_UNITS ? battleGetUnitMonosiriPtr(unit) : NULL;
    if (t == NULL || t->locationTag == NULL || strcmp(t->locationTag, "menu_monosiri_nara") == 0 ||
        msgSearch(t->locationTag) == NULL) {
        return NULL;
    }
    return t->locationTag;
}

static int placeIndex(const char* tag) {
    int i;
    for (i = 0; tag != NULL && i < sPlaceCount; i++) {
        if (strcmp(sPlaces[i], tag) == 0) {
            return i;
        }
    }
    return -1;
}

static void placesInit(void) {
    int u;
    if (sPlaceCount >= 0) {
        return;
    }
    sPlaceCount = 0;
    for (u = 1; u < PORT_PARTY_UNITS && sPlaceCount < PLACES_MAX; u++) {
        const char* tag = portPartyEnemyListed(u) ? placeTagOf(u) : NULL;
        if (tag != NULL && placeIndex(tag) < 0) {
            sPlaces[sPlaceCount++] = tag;
        }
    }
}

static const char* placeText(int i) {
    const char* t = i >= 0 && i < sPlaceCount ? msgSearch(sPlaces[i]) : NULL;
    return t != NULL ? t : "?";
}

/* the areas' music and their place in the Tattle Log's words; chapter: when the story gets there */
typedef struct Tune {
    const char* bgm;
    const char* place;
    int chapter;
} Tune;
static const Tune kTunes[] = {
    {"BGM_STG0_GOR1", "menu_monosiri_gor", 0}, {"BGM_STG0_TIK1", "menu_monosiri_tik", 0},
    {"BGM_STG1_HEI1", "menu_monosiri_hei", 1}, {"BGM_STG1_GON1", "menu_monosiri_gon", 1},
    {"BGM_STG2_WIN1", "menu_monosiri_win", 2}, {"BGM_STG2_MRI1", "menu_monosiri_mri", 2},
    {"BGM_STG4_GRA1", "menu_monosiri_gra", 4}, {"BGM_STG4_JIN1", "menu_monosiri_jin", 4},
    {"BGM_STG5_MUJ1", "menu_monosiri_muj", 5}, {"BGM_STG5_DOU1", "menu_monosiri_dou", 5},
    {"BGM_STG6_RSH1", "menu_monosiri_rsh", 6}, {"BGM_STG6_EKI1", "menu_monosiri_eki", 6},
    {"BGM_STG6_PIK1", "menu_monosiri_pik", 6}, {"BGM_STG7_BOM1", "menu_monosiri_bom", 7},
    {"BGM_STG7_DUN1", "menu_monosiri_aji", 7}, {"BGM_STG8_LST1", "menu_monosiri_las", 8},
};
#define TUNES ((int)(sizeof(kTunes) / sizeof(kTunes[0])))

/* the partners in the order they join (PartyId), each with its chapter */
static const int kPals[6] = {PARTNER_GOOMBELLA, PARTNER_KOOPS, PARTNER_FLURRIE, PARTNER_YOSHI, PARTNER_VIVIAN,
                             PARTNER_BOBBERY};
static const int kStars[7] = {ITEM_DIAMOND_STAR, ITEM_EMERALD_STAR, ITEM_GOLD_STAR,  ITEM_RUBY_STAR,
                              ITEM_SAPPHIRE_STAR, ITEM_GARNET_STAR, ITEM_CRYSTAL_STAR};

static const char* palName(int pal) {
    static const char* const kTags[8] = {NULL,          "name_party0", "name_party1", "name_party2",
                                         "name_party3", "name_party4", "name_party5", "name_party6"};
    const char* t;
    if (pal < 1 || pal > 7) {
        return "?";
    }
    t = msgSearch(kTags[pal]);
    return t != NULL ? t : "?";
}

/* the chapters this file has finished (its Crystal Stars' powers: Sweet Treat ... Showstopper) */
static int chaptersDone(void) {
    unsigned bits = gp != NULL ? (unsigned)(pouchGetPtr()->starPowersObtained & 0x7Fu) : 0x7Fu;
    int n = 0;
    while (bits) {
        n += (int)(bits & 1u);
        bits >>= 1;
    }
    return n;
}

static int palJoined(int pal) {
    return gp != NULL && (pouchGetPtr()->partyData[pal].flags & POUCH_PARTY_FLAG_JOINED) != 0;
}

/* --- the data: items and enemies (the old quiz's rules) ------------------------------------------------------ */

static int itemOk(int id) {
    return id > 0 && id < ITEM_TYPE_MAX && itemDataTable[id].name != NULL && itemDataTable[id].type_sort_order != -1 &&
           msgSearch(itemDataTable[id].name) != NULL;
}

static const char* itemName(int id) {
    const char* t = id > 0 && id < ITEM_TYPE_MAX && itemDataTable[id].name != NULL ? msgSearch(itemDataTable[id].name)
                                                                                    : NULL;
    return t != NULL ? t : "?";
}

static int itemIcon(int id) {
    return id > 0 && id < ITEM_TYPE_MAX ? (int)itemDataTable[id].icon_id : -1;
}

static int pickItem(int badge, int (*want)(int id)) {
    int tries;
    for (tries = 0; tries < 400; tries++) {
        const int id = badge ? BADGE_MIN + portPartyBelow(&sRand, BADGE_COUNT)
                             : ITEM_THUNDER_BOLT + portPartyBelow(&sRand, ITEM_MAX - ITEM_THUNDER_BOLT);
        if (itemOk(id) && (want == NULL || want(id))) {
            return id;
        }
    }
    return 0;
}

static int wantsHp(int id) {
    return itemDataTable[id].hp_restored > 0;
}
static int wantsFp(int id) {
    return itemDataTable[id].fp_restored > 0;
}
static int wantsDesc(int id) {
    return itemDataTable[id].description != NULL && msgSearch(itemDataTable[id].description) != NULL;
}
static int wantsSell(int id) {
    int k;
    if (itemDataTable[id].sell_price == 0) {
        return 0;
    }
    for (k = 0; k < (int)(sizeof(kQuizShopTrades) / sizeof(kQuizShopTrades[0])); k++) {
        if (kQuizShopTrades[k].item == id && kQuizShopTrades[k].coins != itemDataTable[id].sell_price) {
            return 0;
        }
    }
    return 1;
}
static int shopPrice(int id, int* most) {
    int k, least = 0;
    *most = 0;
    for (k = 0; k < (int)(sizeof(kQuizShopGoods) / sizeof(kQuizShopGoods[0])); k++) {
        if (kQuizShopGoods[k].item == id) {
            const int c = kQuizShopGoods[k].coins;
            least = least == 0 || c < least ? c : least;
            *most = c > *most ? c : *most;
        }
    }
    return least;
}
static int wantsBuy(int id) {
    int most;
    return shopPrice(id, &most) > 0;
}

/* an enemy the show may ask about: listed in the Tattle Log, named, with numbers; spoiler-safe: this file has
   tattled it */
static int unitOk(int u) {
    return portPartyEnemyListed(u) && portPartyEnemyName(u)[0] != '\0' && (!S.spoilers || portPartyEnemyTattled(u));
}

static int pickUnits(int* out, int count, int distinctHp) {
    int tries, n = 0;
    for (tries = 0; tries < 3000 && n < count; tries++) {
        const int u = 1 + portPartyBelow(&sRand, PORT_PARTY_UNITS - 1);
        int k, clash = !unitOk(u);
        for (k = 0; k < n && !clash; k++) {
            clash = strcmp(portPartyEnemyName(out[k]), portPartyEnemyName(u)) == 0 ||
                    (distinctHp && portPartyStats(out[k])->hp == portPartyStats(u)->hp);
        }
        if (!clash) {
            out[n++] = u;
        }
    }
    return n == count;
}

/* a subject not asked about yet this show (kind and id) */
static int fresh(int kind, int id) {
    const unsigned short key = (unsigned short)((kind & 0x1F) << 11 | (id & 0x7FF));
    int i;
    for (i = 0; i < sUsedN; i++) {
        if (sUsed[i] == key) {
            return 0;
        }
    }
    return 1;
}
static void use(int kind, int id) {
    if (sUsedN < (int)(sizeof(sUsed) / sizeof(sUsed[0]))) {
        sUsed[sUsedN++] = (unsigned short)((kind & 0x1F) << 11 | (id & 0x7FF));
    }
}

/* --- the words (each game its own) ---------------------------------------------------------------------------- */

/* a message's words as one block: its tags left out, a page break and a line break a space; up to pages pages */
static void plain(const char* in, char* out, size_t cap, int pages) {
    size_t n = 0;
    int page = 1;
    while (in != NULL && *in && n + 1 < cap) {
        if (*in == '<') {
            const char* end = strchr(in, '>');
            if (end == NULL) {
                break;
            }
            if ((end - in == 2 && (in[1] == 'p' || in[1] == 'k')) && ++page > pages) {
                break;
            }
            in = end + 1;
            if (n > 0 && out[n - 1] != ' ') {
                out[n++] = ' ';
            }
            continue;
        }
        if (*in == '\n' || *in == '\r') {
            if (n > 0 && out[n - 1] != ' ') {
                out[n++] = ' ';
            }
            in++;
            continue;
        }
        out[n++] = *in++;
    }
    while (n > 0 && out[n - 1] == ' ') {
        n--;
    }
    out[n] = '\0';
}

/* every place the name stands (letters of either case alike; the game's other characters as they are) made "???";
   0 when the name still shows after (a part of it, a word over four letters) */
static int blank(char* text, size_t cap, const char* name) {
    const size_t nl = strlen(name);
    char out[640];
    size_t i = 0, n = 0;
    if (nl == 0) {
        return 0;
    }
    while (text[i] && n + 4 < sizeof(out)) {
        size_t k = 0;
        while (k < nl && text[i + k] &&
               ((unsigned char)name[k] < 0x80 ? tolower((unsigned char)text[i + k]) == tolower((unsigned char)name[k])
                                               : text[i + k] == name[k])) {
            k++;
        }
        if (k == nl) {
            memcpy(out + n, "???", 3);
            n += 3;
            i += nl;
            continue;
        }
        if ((unsigned char)text[i] >= 0x80 && text[i + 1]) { /* (a two-byte letter whole: Shift-JIS) */
            out[n++] = text[i++];
        }
        out[n++] = text[i++];
    }
    out[n] = '\0';
    snprintf(text, cap, "%s", out);
    /* the name's first long word left in it (a plural, a case the folding missed): not asked */
    {
        char word[32];
        size_t w = 0;
        while (name[w] && name[w] != ' ' && w + 1 < sizeof(word)) {
            word[w] = name[w];
            w++;
        }
        word[w] = '\0';
        if (w > 4 && strstr(text, word) != NULL) {
            return 0;
        }
    }
    return 1;
}

/* the block shown above the answers (a Tattle, a description), or "" */
static int quoteOf(const QDesc* q, char* out, size_t cap) {
    out[0] = '\0';
    if (q->kind == QK_TATTLE) {
        const TattleEntry* t = battleGetUnitMonosiriPtr(q->subject);
        if (t == NULL || t->tattleBtlTag == NULL) {
            return 0;
        }
        plain(msgSearch(t->tattleBtlTag), out, cap, 1);
        return out[0] != '\0' && blank(out, cap, portPartyEnemyName(q->subject));
    }
    if (q->kind == QK_DESCRIBED) {
        if (!itemOk(q->subject) || !wantsDesc(q->subject)) {
            return 0;
        }
        plain(msgSearch(itemDataTable[q->subject].description), out, cap, 2);
        return out[0] != '\0' && blank(out, cap, itemName(q->subject));
    }
    return 1;
}

static void questionOf(const QDesc* q, char* out, size_t cap) {
    switch (q->kind) {
    case QK_HP:
    case QK_DIAL_HP:
        snprintf(out, cap, portTrGame("How much HP does %s restore?"), itemName(q->subject));
        break;
    case QK_FP:
        snprintf(out, cap, portTrGame("How much FP does %s restore?"), itemName(q->subject));
        break;
    case QK_SELL:
    case QK_DIAL_SELL:
        snprintf(out, cap, portTrGame("How many coins does a shop give for %s?"), itemName(q->subject));
        break;
    case QK_BP:
        snprintf(out, cap, portTrGame("How many BP does %s cost to wear?"), itemName(q->subject));
        break;
    case QK_DEAREST:
        snprintf(out, cap, "%s", portTrGame("Which of these costs the most in a shop?"));
        break;
    case QK_BADGE:
        snprintf(out, cap, "%s", portTrGame("Which of these is a badge?"));
        break;
    case QK_MOSTHP:
        snprintf(out, cap, "%s", portTrGame("Which of these enemies has the most HP?"));
        break;
    case QK_DEF:
        snprintf(out, cap, portTrGame("What is the Defense of %s?"), portPartyEnemyName(q->subject));
        break;
    case QK_ATK:
        snprintf(out, cap, portTrGame("How much damage does the strongest plain attack of %s do?"),
                 portPartyEnemyName(q->subject));
        break;
    case QK_SILHOUETTE:
        snprintf(out, cap, "%s", portTrGame("Whose silhouette is this?"));
        break;
    case QK_ICON:
        snprintf(out, cap, portTrGame("Which one is %s?"), itemName(q->subject));
        break;
    case QK_DESCRIBED:
        snprintf(out, cap, "%s", portTrGame("Which item is described here?"));
        break;
    case QK_TATTLE:
        snprintf(out, cap, "%s", portTrGame("Whose Tattle is this?"));
        break;
    case QK_WHERE:
        snprintf(out, cap, portTrGame("Where does the Tattle Log say %s is found?"), portPartyEnemyName(q->subject));
        break;
    case QK_TUNE:
        snprintf(out, cap, "%s", portTrGame("Where does this tune play?"));
        break;
    case QK_ORDER_STARS:
        snprintf(out, cap, "%s", portTrGame("Put the Crystal Stars in the order Mario finds them."));
        break;
    case QK_ORDER_PALS:
        snprintf(out, cap, "%s", portTrGame("Put these partners in the order they join Mario."));
        break;
    case QK_TF_HP:
        snprintf(out, cap, portTrGame("True or false: %s restores more HP than %s."), itemName(q->subject),
                 itemName(q->subject2));
        break;
    case QK_TF_EHP:
        snprintf(out, cap, portTrGame("True or false: %s has more HP than %s."), portPartyEnemyName(q->subject),
                 portPartyEnemyName(q->subject2));
        break;
    case QK_TF_BP:
        snprintf(out, cap, portTrGame("True or false: %s costs more BP than %s."), itemName(q->subject),
                 itemName(q->subject2));
        break;
    case QK_DIAL_EHP:
        snprintf(out, cap, portTrGame("How much HP does %s have?"), portPartyEnemyName(q->subject));
        break;
    default:
        snprintf(out, cap, "?");
        break;
    }
}

/* answer k's words ("" for a picture alone) */
static void optionOf(const QDesc* q, int k, char* out, size_t cap) {
    const int v = q->opt[k];
    switch (q->kind) {
    case QK_HP:
    case QK_FP:
    case QK_SELL:
    case QK_BP:
    case QK_DEF:
    case QK_ATK:
        snprintf(out, cap, "%d", v);
        break;
    case QK_DEAREST:
    case QK_BADGE:
    case QK_SILHOUETTE:
    case QK_DESCRIBED:
    case QK_ORDER_STARS:
        snprintf(out, cap, "%s", itemName(v));
        break;
    case QK_ICON:
        out[0] = '\0';
        break;
    case QK_MOSTHP:
    case QK_TATTLE:
        snprintf(out, cap, "%s", portPartyEnemyName(v));
        break;
    case QK_WHERE:
    case QK_TUNE:
        snprintf(out, cap, "%s", placeText(v));
        break;
    case QK_ORDER_PALS:
        snprintf(out, cap, "%s", palName(v));
        break;
    case QK_TF_HP:
    case QK_TF_EHP:
    case QK_TF_BP:
        snprintf(out, cap, "%s", portTrGame(k == 0 ? "True" : "False"));
        break;
    default:
        out[0] = '\0';
        break;
    }
}

/* answer k's picture, or -1 */
static int optionIcon(const QDesc* q, int k) {
    switch (q->kind) {
    case QK_DEAREST:
    case QK_ICON:
    case QK_ORDER_STARS:
        return itemIcon(q->opt[k]);
    case QK_ORDER_PALS:
        return portUiPartnerIcon(q->opt[k]);
    default:
        return -1;
    }
}

/* the question's own picture, or -1 */
static int bigIcon(const QDesc* q) {
    switch (q->kind) {
    case QK_HP:
    case QK_FP:
    case QK_SELL:
    case QK_BP:
    case QK_SILHOUETTE:
    case QK_DIAL_SELL:
    case QK_DIAL_HP:
        return itemIcon(q->subject);
    default:
        return -1;
    }
}

/* --- making a question (the host) ------------------------------------------------------------------------------ */

/* the right number and others near it (step apart, from lo up) */
static void numbers(QDesc* q, int value, int lo, int step) {
    int cand[24], n = 0, i, k, others[3];
    for (i = -8; i <= 8 && n < 24; i++) {
        const int v = value + i * step;
        if (i != 0 && v >= lo) {
            cand[n++] = v;
        }
    }
    for (k = 0; k < 3; k++) {
        const int window = n < 6 ? n : 6;
        const int j = portPartyBelow(&sRand, window);
        others[k] = cand[j];
        cand[j] = cand[--n];
    }
    q->right = (signed char)portPartyBelow(&sRand, 4);
    for (k = 0, i = 0; k < 4; k++) {
        q->opt[k] = (short)(k == q->right ? value : others[i++]);
    }
    q->count = 4;
}

/* the right one at a random place among three others (ids) */
static void placeRight(QDesc* q, int right, const int* others) {
    int k, o = 0;
    q->right = (signed char)portPartyBelow(&sRand, 4);
    for (k = 0; k < 4; k++) {
        q->opt[k] = (short)(k == q->right ? right : others[o++]);
    }
    q->count = 4;
}

/* three other items (badges when badge) with names unlike each other's and the right one's */
static int otherItems(int badge, int right, int* out, int (*want)(int)) {
    int n = 0, tries;
    for (tries = 0; tries < 300 && n < 3; tries++) {
        const int id = pickItem(badge, want);
        int j, clash = id == 0 || id == right || strcmp(itemName(id), itemName(right)) == 0 ||
                       itemIcon(id) == itemIcon(right);
        for (j = 0; j < n && !clash; j++) {
            clash = id == out[j] || strcmp(itemName(id), itemName(out[j])) == 0 || itemIcon(id) == itemIcon(out[j]);
        }
        if (!clash) {
            out[n++] = id;
        }
    }
    return n == 3;
}

static void shuffleOrder(QDesc* q, const int* ids, int n) {
    int k, perm[4] = {0, 1, 2, 3};
    for (k = n - 1; k > 0; k--) {
        const int j = portPartyBelow(&sRand, k + 1), t = perm[k];
        perm[k] = perm[j];
        perm[j] = t;
    }
    /* answer k holds ids[perm[k]]; the right order is ids' own: answer of ids[i] first */
    for (k = 0; k < n; k++) {
        q->opt[k] = (short)ids[perm[k]];
        q->order[perm[k]] = (signed char)k;
    }
    q->count = (unsigned char)n;
}

static int make(QDesc* q, int kind) {
    int id, k, u[4], ids[4];
    memset(q, 0, sizeof(*q));
    q->kind = (unsigned char)kind;
    q->shape = SH_CHOICE;
    switch (kind) {
    case QK_HP:
    case QK_FP:
        id = pickItem(0, kind == QK_HP ? wantsHp : wantsFp);
        if (id == 0 || !fresh(kind, id)) {
            return 0;
        }
        q->subject = (short)id;
        k = kind == QK_HP ? itemDataTable[id].hp_restored : itemDataTable[id].fp_restored;
        numbers(q, k, 1, k >= 10 ? 5 : 1);
        return 1;
    case QK_SELL:
        id = pickItem(0, wantsSell);
        if (id == 0 || !fresh(kind, id)) {
            return 0;
        }
        q->subject = (short)id;
        numbers(q, itemDataTable[id].sell_price, 1, itemDataTable[id].sell_price >= 20 ? 5 : 1);
        return 1;
    case QK_BP:
        id = pickItem(1, NULL);
        if (id == 0 || !fresh(kind, id)) {
            return 0;
        }
        q->subject = (short)id;
        numbers(q, itemDataTable[id].bp_cost, 0, 1);
        return 1;
    case QK_DEAREST: {
        int least[4], most[4], best = 0, n = 0, tries;
        for (tries = 0; tries < 200 && n < 4; tries++) {
            const int c = pickItem(0, wantsBuy);
            int j, clash = c == 0;
            for (j = 0; j < n && !clash; j++) {
                clash = ids[j] == c || strcmp(itemName(ids[j]), itemName(c)) == 0;
            }
            if (clash) {
                continue;
            }
            least[n] = shopPrice(c, &most[n]);
            ids[n++] = c;
        }
        if (n < 4) {
            return 0;
        }
        for (k = 1; k < 4; k++) {
            best = least[k] > least[best] ? k : best;
        }
        for (k = 0; k < 4; k++) {
            if (k != best && most[k] >= least[best]) {
                return 0; /* no clear answer */
            }
            q->opt[k] = (short)ids[k];
        }
        q->right = (signed char)best;
        q->count = 4;
        return 1;
    }
    case QK_BADGE:
        id = pickItem(1, NULL);
        if (id == 0 || !otherItems(0, id, ids, NULL)) {
            return 0;
        }
        placeRight(q, id, ids);
        return 1;
    case QK_MOSTHP: {
        int best = 0;
        if (!pickUnits(u, 4, 1)) {
            return 0;
        }
        for (k = 0; k < 4; k++) {
            best = portPartyStats(u[k])->hp > portPartyStats(u[best])->hp ? k : best;
            q->opt[k] = (short)u[k];
        }
        q->right = (signed char)best;
        q->count = 4;
        return 1;
    }
    case QK_DEF:
    case QK_ATK:
        if (!pickUnits(u, 1, 0) || !fresh(kind, u[0]) || (kind == QK_ATK && portPartyStats(u[0])->atk <= 0)) {
            return 0;
        }
        q->subject = (short)u[0];
        numbers(q, kind == QK_DEF ? portPartyStats(u[0])->def : portPartyStats(u[0])->atk, kind == QK_DEF ? 0 : 1, 1);
        return 1;
    case QK_SILHOUETTE:
    case QK_ICON:
    case QK_DESCRIBED: {
        const int badge = kind != QK_DESCRIBED && portPartyBelow(&sRand, 3) == 0;
        id = pickItem(badge, kind == QK_DESCRIBED ? wantsDesc : NULL);
        if (id == 0 || !fresh(QK_SILHOUETTE, id) || itemIcon(id) <= 0 ||
            !otherItems(badge, id, ids, kind == QK_DESCRIBED ? wantsDesc : NULL)) {
            return 0;
        }
        q->subject = (short)id;
        q->silhouette = kind == QK_SILHOUETTE;
        placeRight(q, id, ids);
        if (kind == QK_DESCRIBED) {
            char text[640];
            if (!quoteOf(q, text, sizeof(text))) {
                return 0;
            }
        }
        use(QK_SILHOUETTE, id);
        return 1;
    }
    case QK_TATTLE: {
        char text[640];
        if (!pickUnits(u, 4, 0) || !fresh(kind, u[0])) {
            return 0;
        }
        q->subject = (short)u[0];
        placeRight(q, u[0], u + 1);
        if (!quoteOf(q, text, sizeof(text))) {
            return 0;
        }
        use(kind, u[0]);
        return 1;
    }
    case QK_WHERE: {
        int right, others[3], n = 0, tries;
        placesInit();
        if (sPlaceCount < 4 || !pickUnits(u, 1, 0) || !fresh(kind, u[0]) || (right = placeIndex(placeTagOf(u[0]))) < 0) {
            return 0;
        }
        for (tries = 0; tries < 100 && n < 3; tries++) {
            const int p = portPartyBelow(&sRand, sPlaceCount);
            int j, clash = p == right || strcmp(placeText(p), placeText(right)) == 0;
            for (j = 0; j < n && !clash; j++) {
                clash = others[j] == p || strcmp(placeText(p), placeText(others[j])) == 0;
            }
            if (!clash) {
                others[n++] = p;
            }
        }
        if (n < 3) {
            return 0;
        }
        q->subject = (short)u[0];
        placeRight(q, right, others);
        use(kind, u[0]);
        return 1;
    }
    case QK_TUNE: {
        int t, right, others[3], n = 0, tries;
        const int upTo = S.spoilers ? chaptersDone() + 1 : 9;
        placesInit();
        t = portPartyBelow(&sRand, TUNES);
        right = placeIndex(kTunes[t].place);
        if (kTunes[t].chapter > upTo || right < 0 || !fresh(kind, t)) {
            return 0;
        }
        for (tries = 0; tries < 100 && n < 3; tries++) {
            const int o = portPartyBelow(&sRand, TUNES), p = placeIndex(kTunes[o].place);
            int j, clash = p < 0 || o == t || strcmp(placeText(p), placeText(right)) == 0;
            for (j = 0; j < n && !clash; j++) {
                clash = strcmp(placeText(p), placeText(others[j])) == 0;
            }
            if (!clash) {
                others[n++] = p;
            }
        }
        if (n < 3) {
            return 0;
        }
        q->subject = (short)t;
        placeRight(q, right, others);
        use(kind, t);
        return 1;
    }
    case QK_ORDER_STARS: {
        const int known = S.spoilers ? chaptersDone() : 7;
        int pick[7], n = 0, i;
        if (known < 4 || !fresh(kind, 0)) {
            return 0;
        }
        for (i = 0; i < known; i++) {
            pick[n++] = kStars[i];
        }
        while (n > 4) { /* four of them, in chapter order */
            const int j = portPartyBelow(&sRand, n);
            for (i = j; i + 1 < n; i++) {
                pick[i] = pick[i + 1];
            }
            n--;
        }
        q->shape = SH_ORDER;
        shuffleOrder(q, pick, 4);
        use(kind, 0);
        return 1;
    }
    case QK_ORDER_PALS: {
        int pick[6], n = 0, i;
        for (i = 0; i < 6; i++) {
            if (!S.spoilers || palJoined(kPals[i])) {
                pick[n++] = kPals[i];
            }
        }
        if (n < 4 || !fresh(kind, 0)) {
            return 0;
        }
        while (n > 4) {
            const int j = portPartyBelow(&sRand, n);
            for (i = j; i + 1 < n; i++) {
                pick[i] = pick[i + 1];
            }
            n--;
        }
        q->shape = SH_ORDER;
        shuffleOrder(q, pick, 4);
        use(kind, 0);
        return 1;
    }
    case QK_TF_HP:
    case QK_TF_BP: {
        const int badge = kind == QK_TF_BP;
        const int a = pickItem(badge, badge ? NULL : wantsHp), b = pickItem(badge, badge ? NULL : wantsHp);
        int va, vb;
        if (a == 0 || b == 0 || a == b || strcmp(itemName(a), itemName(b)) == 0) {
            return 0;
        }
        va = badge ? itemDataTable[a].bp_cost : itemDataTable[a].hp_restored;
        vb = badge ? itemDataTable[b].bp_cost : itemDataTable[b].hp_restored;
        if (va == vb) {
            return 0; /* (neither more: not a fair true or false) */
        }
        q->shape = SH_TRUEFALSE;
        q->subject = (short)a;
        q->subject2 = (short)b;
        q->right = va > vb ? 0 : 1;
        q->count = 2;
        return 1;
    }
    case QK_TF_EHP:
        if (!pickUnits(u, 2, 1)) {
            return 0;
        }
        q->shape = SH_TRUEFALSE;
        q->subject = (short)u[0];
        q->subject2 = (short)u[1];
        q->right = portPartyStats(u[0])->hp > portPartyStats(u[1])->hp ? 0 : 1;
        q->count = 2;
        return 1;
    case QK_DIAL_SELL:
    case QK_DIAL_HP:
        id = pickItem(0, kind == QK_DIAL_SELL ? wantsSell : wantsHp);
        if (id == 0 || !fresh(kind, id)) {
            return 0;
        }
        q->shape = SH_DIAL;
        q->subject = (short)id;
        q->value = kind == QK_DIAL_SELL ? itemDataTable[id].sell_price : itemDataTable[id].hp_restored;
        use(kind, id);
        return 1;
    case QK_DIAL_EHP:
        if (!pickUnits(u, 1, 0) || !fresh(kind, u[0]) || portPartyStats(u[0])->hp <= 1) {
            return 0;
        }
        q->shape = SH_DIAL;
        q->subject = (short)u[0];
        q->value = portPartyStats(u[0])->hp;
        use(kind, u[0]);
        return 1;
    default:
        return 0;
    }
}

/* the kinds each round draws from (easy: no Tattles, places, orders or enemy numbers) */
static const unsigned char kWarmup[] = {QK_HP, QK_FP, QK_SELL, QK_BP, QK_DEAREST, QK_BADGE, QK_MOSTHP,
                                        QK_DEF, QK_ATK, QK_TF_HP, QK_TF_EHP, QK_TF_BP};
static const unsigned char kPictures[] = {QK_SILHOUETTE, QK_ICON, QK_DESCRIBED, QK_TATTLE, QK_WHERE,
                                          QK_TUNE, QK_ORDER_STARS, QK_ORDER_PALS};
static const unsigned char kDials[] = {QK_DIAL_SELL, QK_DIAL_HP, QK_DIAL_EHP};
static const unsigned char kFinal[] = {QK_HP, QK_FP, QK_SELL, QK_BP, QK_DEAREST, QK_MOSTHP, QK_SILHOUETTE,
                                       QK_ICON, QK_DESCRIBED, QK_TATTLE, QK_WHERE, QK_TUNE};

static int easyOut(int kind) {
    return kind == QK_TATTLE || kind == QK_WHERE || kind == QK_ORDER_STARS || kind == QK_ORDER_PALS ||
           kind == QK_DEF || kind == QK_ATK || kind == QK_TF_EHP;
}

static int fromPool(QDesc* q, const unsigned char* pool, int n) {
    int tries;
    for (tries = 0; tries < 200; tries++) {
        const int kind = pool[portPartyBelow(&sRand, n)];
        if (S.difficulty == 0 && easyOut(kind)) {
            continue;
        }
        if (S.difficulty == 2 && tries < 40 && portPartyBelow(&sRand, 3) == 0 &&
            (kind == QK_HP || kind == QK_TF_HP || kind == QK_BADGE)) {
            continue; /* (hard: the easiest kinds less often) */
        }
        if (make(q, kind)) {
            return 1;
        }
    }
    return make(q, QK_HP) || make(q, QK_SELL);
}

/* easy: three answers, one wrong one taken out */
static void easier(QDesc* q) {
    int drop, k;
    if (S.difficulty != 0 || q->shape != SH_CHOICE || q->count != 4) {
        return;
    }
    do {
        drop = portPartyBelow(&sRand, 4);
    } while (drop == q->right);
    for (k = drop; k < 3; k++) {
        q->opt[k] = q->opt[k + 1];
    }
    if (q->right > drop) {
        q->right--;
    }
    q->count = 3;
}

/* --- the show's plan ------------------------------------------------------------------------------------------- */

static int roundSize(int round) {
    static const int kQuick[R_COUNT] = {3, 2, 1, 2}, kFull[R_COUNT] = {4, 4, 2, 3};
    return S.length ? kFull[round] : kQuick[round];
}

static int answerFrames(void) {
    static const int kLimit[3] = {900, 600, 480};
    if (S.q.shape == SH_DIAL) {
        return DIAL_FRAMES;
    }
    if (S.trial) { /* (harder every five right) */
        const int f = kLimit[S.difficulty] - S.rights / TRIAL_GATE * 60;
        return f < 300 ? 300 : f;
    }
    return kLimit[S.difficulty] + (S.q.shape == SH_ORDER ? 300 : 0);
}

static int joinedCount(void) {
    int p, n = 0;
    for (p = 0; p < PLAYERS; p++) {
        n += (int)(S.joined >> p & 1u);
    }
    return n;
}

static void logTiles(void);

static void ask(void) {
    int p;
    const unsigned char* pool;
    int n;
    if (S.trial) {
        if (portPartyBelow(&sRand, 3) == 0 || S.rights >= TRIAL_GATE) {
            pool = kFinal;
            n = (int)sizeof(kFinal);
        } else {
            pool = kWarmup;
            n = (int)sizeof(kWarmup);
        }
    } else if (S.round == R_WARMUP) {
        pool = kWarmup;
        n = (int)sizeof(kWarmup);
    } else if (S.round == R_PICTURES) {
        pool = kPictures;
        n = (int)sizeof(kPictures);
    } else if (S.round == R_NUMBERS) {
        pool = kDials;
        n = (int)sizeof(kDials);
    } else {
        pool = kFinal;
        n = (int)sizeof(kFinal);
    }
    fromPool(&S.q, pool, n);
    easier(&S.q);
    S.number++;
    S.inRound++;
    S.clock = 0;
    S.limit = answerFrames();
    S.locked = 0;
    S.answered = 0;
    for (p = 0; p < PLAYERS; p++) {
        S.pick[p] = -1;
        S.gain[p] = 0;
        S.orderN[p] = 0;
        memset(S.order[p], -1, sizeof(S.order[p]));
        S.dial[p] = 0;
    }
    S.state = Z_ASK;
    say(S.q.kind == QK_TUNE ? L_TUNE : L_ASK1 + portPartyBelow(&sRand, 4), 0, 0);
    {
        char text[300], o[4][96];
        int k;
        questionOf(&S.q, text, sizeof(text));
        for (k = 0; k < 4; k++) {
            if (k < S.q.count) {
                optionOf(&S.q, k, o[k], sizeof(o[k]));
            } else {
                o[k][0] = '\0';
            }
        }
        /* the log (tests): the question, its answers, the right one */
        printf("[quiz] %d: %s | A %s | B %s | X %s | Y %s | right %c | kind %d round %d\n", S.number, text, o[0], o[1],
               o[2], o[3], S.q.shape == SH_DIAL ? '#' : S.q.shape == SH_ORDER ? 'O' : "ABXY"[S.q.right], S.q.kind,
               S.trial ? -1 : S.round);
        if (S.q.shape == SH_DIAL) {
            printf("[quiz] dial: the number is %d\n", S.q.value);
        }
        fflush(stdout);
    }
    logTiles();
    psndSFXOn("SFX_QUIZ_START1");
}

static void card(int round) {
    S.round = round;
    S.inRound = 0;
    S.state = Z_CARD;
    S.clock = 0;
    say(L_R1 + round, 0, 1);
    printf("[quiz] round %d\n", round + 1);
    fflush(stdout);
    psndSFXOn("SFX_QUESTION_MARK1");
}

/* the final's Underdog Star: whoever is last alone or tied (not when everyone is level) */
static void underdog(void) {
    int p, low = 0x7FFFFFFF, high = -0x7FFFFFFF;
    S.underdog = 0;
    S.underdogUsed = 0;
    for (p = 0; p < PLAYERS; p++) {
        if (S.joined >> p & 1u) {
            low = S.score[p] < low ? S.score[p] : low;
            high = S.score[p] > high ? S.score[p] : high;
        }
    }
    if (low == high) {
        return;
    }
    for (p = 0; p < PLAYERS; p++) {
        if ((S.joined >> p & 1u) && S.score[p] == low) {
            S.underdog |= 1u << p;
        }
    }
}

static void lowestUnderdog(int* who) {
    int p;
    *who = 0;
    for (p = 0; p < PLAYERS; p++) {
        if (S.underdog >> p & 1u) {
            *who = p + 1;
            return;
        }
    }
}

/* --- the music (each game its own: the host's and the guests') ------------------------------------------------- */

static const char* sMusic; /* playing on channel 1 now (NULL: the room's own) */

static void music(void) {
    const char* want = NULL;
    if (S.state != Z_OFF) {
        want = "BGM_EVT_QUIZ1";
        if ((S.state == Z_ASK || S.state == Z_REVEAL) && S.q.kind == QK_TUNE && S.q.subject >= 0 &&
            S.q.subject < TUNES) {
            want = kTunes[S.q.subject].bgm;
        } else if (S.state == Z_ASK) {
            want = "BGM_EVT_QUIZ2";
        }
    }
    if (want == sMusic) {
        return;
    }
    if (want == NULL) {
        psndBGMOff(PSND_FADE_OUT | PSND_CH(1));
        psndBGMOn(PSND_FADE_RESUME | PSND_FADE_IN, NULL); /* (the room's own back, as the Thwomp's rooms do) */
    } else {
        if (sMusic == NULL) {
            psndBGMOff(PSND_FADE_HOLD); /* (the room's own held on channel 0) */
        }
        psndBGMOn(PSND_CH(1) | PSND_FADE_RESTART, (char*)want);
    }
    sMusic = want;
}

/* --- online --------------------------------------------------------------------------------------------------- */

static unsigned short sNow[PLAYERS];

static void netSend(void) {
    static ShowNet sSent;
    static int sSentAt;
    if (portStateSyncPartyRole() != 1) {
        return;
    }
    S.magic = SHOW_MAGIC;
    sSentAt++;
    if (sSentAt < 30 && memcmp(&S, &sSent, sizeof(S)) == 0) {
        return;
    }
    if (sSentAt < 30 && S.state == sSent.state) { /* (the clock alone: every half second) */
        ShowNet a = S, b = sSent;
        a.clock = b.clock = 0;
        if (memcmp(&a, &b, sizeof(a)) == 0) {
            return;
        }
    }
    portStateSyncPartyState(PORT_PARTY_QUIZ, &S, sizeof(S));
    sSent = S;
    sSentAt = 0;
}

/* the host's state kept in range before it is used */
static int netCheck(ShowNet* n) {
    int p, k;
    if (n->magic != SHOW_MAGIC || n->state < Z_OFF || n->state > Z_RESULTS) {
        return 0;
    }
    n->joined &= 0xFu;
    n->underdog &= 0xFu;
    if (n->q.kind >= QK_COUNT || n->q.shape > SH_DIAL || n->q.count > 4 || n->q.right < 0 || n->q.right > 3) {
        memset(&n->q, 0, sizeof(n->q));
        n->q.kind = QK_HP;
        n->q.subject = 0;
    }
    for (k = 0; k < 4; k++) {
        if (n->q.order[k] < 0 || n->q.order[k] > 3) {
            n->q.order[k] = 0;
        }
    }
    for (p = 0; p < PLAYERS; p++) {
        if (n->pick[p] < -1 || n->pick[p] > 3) {
            n->pick[p] = -1;
        }
        if (n->orderN[p] < 0 || n->orderN[p] > 4) {
            n->orderN[p] = 0;
        }
        for (k = 0; k < 4; k++) {
            if (n->order[p][k] < -1 || n->order[p][k] > 3) {
                n->order[p][k] = -1;
            }
        }
    }
    if (n->line < 0 || n->line >= L_COUNT) {
        n->line = L_ASK1;
    }
    if (n->round < 0 || n->round >= R_COUNT) {
        n->round = 0;
    }
    n->difficulty = n->difficulty < 0 || n->difficulty > 2 ? 1 : n->difficulty;
    n->row = n->row < 0 || n->row > 3 ? 0 : n->row;
    if (n->limit <= 0) {
        n->limit = 600;
    }
    return 1;
}

static void levelOn(void) {
    if (!sOwnLevel) {
        marioStSystemLevel(1); /* the field stands still */
        statusWinForceClose();
        sOwnLevel = 1;
    }
}

static void levelOff(void) {
    if (sOwnLevel) {
        marioStSystemLevel(0);
        statusWinForceCloseClear();
        sOwnLevel = 0;
    }
}

/* --- the pointer: clicks and taps on what was drawn ----------------------------------------------------------- */

typedef struct Hit {
    float x, y, w, h; /* the 2D units' box, y up, top-left */
    unsigned short buttons;
    signed char row; /* the lobby: the row it belongs to (-1 none) */
} Hit;
#define HITS 16
static Hit sHit[HITS];
static int sHitN, sHover = -1;
static unsigned short sHoverBtn; /* the key under the pointer (its buttons), for the drawing */
static int sDrawnState = -1;

static void hitAdd(float x, float y, float w, float h, unsigned short buttons, int row) {
    if (sHitN < HITS) {
        sHit[sHitN].x = x;
        sHit[sHitN].y = y;
        sHit[sHitN].w = w;
        sHit[sHitN].h = h;
        sHit[sHitN].buttons = buttons;
        sHit[sHitN].row = (signed char)row;
        sHitN++;
    }
}

/* this frame's click or tap on a key: its buttons (0 none); a lobby row's own row taken */
static unsigned short pointer(int* row) {
    float gx, gy;
    int i, kind;
    *row = -1;
    if (S.state == Z_OFF || sDrawnState != S.state || portReplayActive()) {
        sHover = -1;
        sHoverBtn = 0;
        return 0;
    }
    for (i = 0; i < sHitN; i++) {
        /* (the touch controls hand a tap there over instead of pressing A; a finger on the C-stick over a key is
           the key's too: C is nothing here) */
        portMenuKeyZone(sHit[i].x, sHit[i].y - sHit[i].h, sHit[i].x + sHit[i].w, sHit[i].y);
    }
    kind = portMenuPoint(&gx, &gy);
    if (kind == 0) {
        return 0;
    }
    sHover = -1;
    for (i = 0; i < sHitN; i++) {
        if (gx >= sHit[i].x && gx <= sHit[i].x + sHit[i].w && gy <= sHit[i].y && gy >= sHit[i].y - sHit[i].h) {
            sHover = i;
            break;
        }
    }
    sHoverBtn = sHover >= 0 ? sHit[sHover].buttons : 0;
    if (kind != 1 || sHover < 0) {
        return 0;
    }
    *row = sHit[sHover].row;
    printf("[quiz] pointer: key %d (buttons %04x)\n", sHover, sHit[sHover].buttons);
    fflush(stdout);
    return sHit[sHover].buttons;
}

/* --- the host's game ----------------------------------------------------------------------------------------- */

static void readPresses(void) {
    int p, row;
    unsigned short click;
    memset(sNow, 0, sizeof(sNow));
    if (S.state == Z_OFF) {
        return;
    }
    for (p = 0; p < PLAYERS; p++) {
        sNow[p] = portStateSyncPartyRole() == 1 && p >= 1 ? portStateSyncPartyPressed(p + 1) : portPartyPressed(p);
    }
    click = pointer(&row);
    if (click) {
        if (row >= 0 && S.state == Z_LOBBY) {
            S.row = row; /* (a lobby row's arrow: that row's change) */
        }
        sNow[0] |= click;
    }
}

static void end(void);

static int sHosted; /* the host: this show began online (its other players' games) */

static void hostLeft(void) {
    unsigned left;
    int p;
    if ((portStateSyncPartyRole() != 1 && !sHosted) || S.state == Z_OFF) {
        return;
    }
    /* (a show begun online: still that once the room has no link left, its party role 0 then, every guest gone) */
    left = portStateSyncPartyRole() == 1 ? portStateSyncPartyLeft(PORT_PARTY_QUIZ) : 0;
    for (p = 1; p < PLAYERS; p++) {
        if ((S.joined >> p & 1u) && !portStateSyncPlayerInRoom(p + 1)) {
            left |= 1u << (p + 1);
        }
    }
    for (p = 1; p < PLAYERS; p++) {
        if ((left >> (p + 1) & 1u) && (S.joined >> p & 1u)) {
            static const char* const kLeft[PLAYERS] = {NULL, "Player 2 left the quiz.", "Player 3 left the quiz.",
                                                        "Player 4 left the quiz."};
            void portCoopNotice(const char* english);
            S.joined &= ~(1u << p);
            portCoopNotice(kLeft[p]);
            printf("[quiz] player %d left the quiz\n", p + 1);
            fflush(stdout);
        }
    }
    if (left != 0 && S.joined == 0 && S.state != Z_LOBBY) {
        end();
    }
}

static void end(void) {
    levelOff();
    S.state = Z_OFF;
    music();
    printf("[quiz] over\n");
    fflush(stdout);
    netSend();
}

static void showResults(void);

static void finish(void) {
    int p, best = -1, bestScore = -0x7FFFFFFF, draw = 0, players = 0, won;
    S.state = Z_RESULTS;
    S.clock = 0;
    if (S.trial) {
        const int record = S.rights > sTrialRecord;
        sTrialRecord = record ? S.rights : sTrialRecord;
        S.best = sTrialRecord;
        S.winner = -1;
        S.winnerScore = S.rights;
        sLastWinner = -1;
        sLastScore = S.score[0];
        printf("[quiz] result: trial, %d right, %d strikes, best %d%s\n", S.rights, S.strikes, sTrialRecord,
               record ? " (a record)" : "");
        fflush(stdout);
        say(S.rights >= TRIAL_GATE ? L_SOLO_END : L_OUT, 0, S.rights < TRIAL_GATE);
        psndSFXOn(S.rights >= TRIAL_GATE ? "SFX_GOOD_SOUND2" : "SFX_BAD_SOUND1");
        showResults();
        return;
    }
    for (p = 0; p < PLAYERS; p++) {
        if (!(S.joined >> p & 1u)) {
            continue;
        }
        players++;
        if (S.score[p] > bestScore) {
            best = p;
            bestScore = S.score[p];
            draw = 0;
        } else if (S.score[p] == bestScore) {
            draw = 1;
        }
    }
    S.winner = draw ? 0 : best + 1;
    S.winnerScore = bestScore;
    sLastWinner = S.winner;
    sLastScore = bestScore;
    won = S.winner > 0 && players >= 2 && bestScore > 0;
    if (won && (!portStateSyncLinked() || S.winner == portStateSyncMe())) {
        portAchievementCounterMax("quiz_won", 1); /* (Quiz Whiz) */
    }
    printf("[quiz] result: %d player%s,", players, players == 1 ? "" : "s");
    for (p = 0; p < PLAYERS; p++) {
        if (S.joined >> p & 1u) {
            printf(" P%d %d", p + 1, S.score[p]);
        }
    }
    printf(won ? "; player %d wins\n" : "; a draw\n", S.winner);
    fflush(stdout);
    say(won ? L_WIN : L_DRAW, S.winner, 1);
    psndSFXOn("SFX_GOOD_SOUND2");
    showResults();
}

/* --- the results: the shared results screen (port/results.h), on every game from its own copy of the show --- */

static int sResultsShown, sResultsAt;
static unsigned sResultsAct; /* the screen's pick, taken on the next frame (RETRY or LEAVE) */

static int resultsAct(unsigned action) {
    sResultsAct = action;
    return 1; /* (handled: the show plays again or closes) */
}

/* the Playbill (port/playbill.h; per device, so on every game of an online show): a show finished here, won by this
   game's player (any player at this computer when not online), every question but the dials right. Alone, Thwomp's
   Trial is the goal: its gate opened, and its ranks by the answers right before the third strike (10, 20, 30). */
static void playbill(void) {
    const int me = portStateSyncPartyRole() != 0 ? portStateSyncMe() - 1 : 0;
    portModePlayed(PB_QUIZ);
    portModeGoal(PB_QUIZ, "played");
    if (S.trial && S.rights >= TRIAL_GATE) {
        portModeGoal(PB_QUIZ, "trial");
        portModeRank(PB_QUIZ, S.rights >= 30 ? 5 : S.rights >= 20 ? 4 : S.rights >= 10 ? 2 : 1);
    }
    if (!S.trial && S.winner > 0 && (portStateSyncPartyRole() == 0 || S.winner == me + 1)) {
        portModeGoal(PB_QUIZ, "won");
        portModeRank(PB_QUIZ, 1); /* (a win) */
    }
    if (!S.trial && me >= 0 && me < PLAYERS && S.number > 0 && S.bestStreak[me] >= S.number - roundSize(R_NUMBERS)) {
        portModeGoal(PB_QUIZ, "perfect");
        portModeRank(PB_QUIZ, 3); /* (a perfect round) */
    }
}

static void showResults(void) {
    char line[160];
    int p, order[PLAYERS], n = 0, i, j;
    const int host = portStateSyncPartyRole() != 2;
    playbill();
    if (S.trial) {
        portResultsBegin("quiz_trial", portTr("Thwomp's Trial"),
                         S.rights >= TRIAL_GATE ? PORT_RESULTS_WON : PORT_RESULTS_LOST, PORT_RESULTS_QUIET);
        portResultsSubtitle(S.rights >= TRIAL_GATE ? "The gate opened!" : "The gate stayed shut."); /* (drawn translated) */
        portResultsStatInt("Right answers", S.rights, PORT_RESULTS_HIGHER);
        portResultsStatInt("Longest streak", S.bestStreak[0], PORT_RESULTS_HIGHER);
        snprintf(line, sizeof(line), "%d", S.score[0]);
        portResultsStat("Points", line);
    } else {
        portResultsBegin("quiz", portTr("Thwomp's Quiz Show"), S.winner > 0 ? PORT_RESULTS_WON : PORT_RESULTS_LEFT,
                         PORT_RESULTS_QUIET | PORT_RESULTS_NO_RECORDS);
        if (S.winner > 0) {
            portResultsSubtitleInts("Player %d wins!", S.winner, 0);
        } else {
            portResultsSubtitle("A draw!"); /* (translated where it is drawn) */
        }
        for (p = 0; p < PLAYERS; p++) {
            if (S.joined >> p & 1u) {
                order[n++] = p;
            }
        }
        for (i = 0; i < n; i++) {
            for (j = i + 1; j < n; j++) {
                if (S.score[order[j]] > S.score[order[i]]) {
                    const int t = order[i];
                    order[i] = order[j];
                    order[j] = t;
                }
            }
        }
        for (i = 0; i < n; i++) {
            char label[48];
            snprintf(label, sizeof(label), portTr("Player %d"), order[i] + 1);
            snprintf(line, sizeof(line), portTr("%d points"), S.score[order[i]]);
            portResultsStat(label, line);
        }
        { /* the awards: the fastest right answer, the longest streak, the closest guess */
            int fast = -1, streak = -1, close = -1;
            for (p = 0; p < PLAYERS; p++) {
                if (!(S.joined >> p & 1u)) {
                    continue;
                }
                if (S.fastest[p] > 0 && (fast < 0 || S.fastest[p] < S.fastest[fast])) {
                    fast = p;
                }
                if (S.bestStreak[p] > 1 && (streak < 0 || S.bestStreak[p] > S.bestStreak[streak])) {
                    streak = p;
                }
                if (S.closest[p] >= 0 && (close < 0 || S.closest[p] < S.closest[close])) {
                    close = p;
                }
            }
            if (fast >= 0) {
                portResultsRewardMade(-1, portUiGameFormat("Fastest finger: player %d (%d.%d s)", fast + 1,
                                                           S.fastest[fast] / 60, S.fastest[fast] % 60 / 6));
            }
            if (streak >= 0) {
                portResultsRewardMade(-1, portUiGameFormat("Longest streak: player %d (%d in a row)", streak + 1,
                                                           S.bestStreak[streak]));
            }
            if (close >= 0) {
                portResultsRewardMade(-1, portUiGameFormat("Closest guess: player %d (off by %d)", close + 1,
                                                           S.closest[close]));
            }
        }
    }
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_LEAVE, resultsAct);
    portResultsRetryLabel(host ? "Play again" : "Back to the show"); /* (a guest's: the host's next show) */
    portResultsShow(PORT_RESULTS_NOW);
    sResultsShown = 1;
    sResultsAt = 0;
    sResultsAct = 0;
}

static void begin(void) {
    int p;
    S.trial = joinedCount() == 1;
    S.number = 0;
    S.total = 0;
    S.strikes = S.rights = 0;
    S.underdog = S.underdogUsed = 0;
    sUsedN = 0;
    for (p = 0; p < PLAYERS; p++) {
        S.score[p] = S.streak[p] = S.bestStreak[p] = 0;
        S.fastest[p] = 0;
        S.closest[p] = -1;
    }
    if (S.trial) {
        S.total = 0;
        S.round = 0;
        S.state = Z_CARD;
        S.clock = 0;
        say(L_TRIAL, 0, 1);
        printf("[quiz] trial begins (difficulty %d, spoiler-safe %d)\n", S.difficulty, S.spoilers);
    } else {
        for (p = 0; p < R_COUNT; p++) {
            S.total += roundSize(p);
        }
        printf("[quiz] show begins: %d players, %d questions (difficulty %d, spoiler-safe %d)\n", joinedCount(),
               S.total, S.difficulty, S.spoilers);
        card(R_WARMUP);
        say(L_WELCOME, 0, 1);
    }
    fflush(stdout);
}

/* a right answer of p's, frames in: its points (100, up to 50 more for speed, the streak's +10s) */
static int rightGain(int p, int at) {
    const int speed = 50 * (S.limit - at) / (S.limit > 0 ? S.limit : 1);
    const int streak = S.streak[p] * 10 > 30 ? 30 : S.streak[p] * 10;
    return 100 + (speed > 0 ? speed : 0) + streak;
}

static void rightFor(int p, int at) {
    S.streak[p]++;
    S.bestStreak[p] = S.streak[p] > S.bestStreak[p] ? S.streak[p] : S.bestStreak[p];
    if (S.fastest[p] == 0 || at < S.fastest[p]) {
        S.fastest[p] = at > 0 ? at : 1;
    }
}

/* the log (tests): each player's answer to the question, once it is scored:
 *   [quiz] Q<n> kind <k>: player <p> picked <A|B|X|Y|none|order|#<number>>, right|wrong, <+/-points>
 * (gain: the points the answer moved the score by, 0 for a wrong answer in the rounds where it costs nothing) */
static void answerLog(int p, int right, int gain) {
    char picked[16];
    if (S.q.shape == SH_DIAL) {
        snprintf(picked, sizeof(picked), "#%d", S.dial[p]);
    } else if (S.q.shape == SH_ORDER) {
        snprintf(picked, sizeof(picked), "%s", (S.answered >> p & 1u) ? "order" : "none");
    } else if (S.pick[p] >= 0 && S.pick[p] < 4) {
        snprintf(picked, sizeof(picked), "%c", "ABXY"[S.pick[p]]);
    } else {
        snprintf(picked, sizeof(picked), "none");
    }
    printf("[quiz] Q%d kind %d: player %d picked %s, %s, %+d\n", S.number, S.q.kind, p + 1, picked,
           right ? "right" : "wrong", gain);
    fflush(stdout);
}

static void reveal(int anyRight) {
    S.state = Z_REVEAL;
    S.clock = 0;
    if (S.trial) {
        if (anyRight) {
            S.rights++;
            if (S.rights == TRIAL_GATE) {
                say(L_GATE, 0, 1);
                psndSFXOn("SFX_GOOD_SOUND2");
                return;
            }
        } else {
            S.strikes++;
            say(S.strikes >= TRIAL_STRIKES ? L_OUT : L_STRIKE, S.strikes, 1);
            psndSFXOn("SFX_BAD_SOUND1");
            return;
        }
    }
    if (anyRight) {
        say(L_RIGHT1 + portPartyBelow(&sRand, 3), 0, 0);
        psndSFXOn("SFX_GOOD_SOUND1");
    } else {
        say(joinedCount() > 1 ? L_NOBODY : L_WRONG1 + portPartyBelow(&sRand, 3), 0, 1);
        psndSFXOn("SFX_BAD_SOUND1");
    }
}

/* the dial: each player's number scored by how close (exact 200; then 150, 100, 50 by distance, ties alike) */
static void scoreDial(void) {
    int p, dist[PLAYERS], rankPts[3] = {150, 100, 50}, used = 0, exact = 0;
    for (p = 0; p < PLAYERS; p++) {
        dist[p] = -1;
        if (S.joined >> p & 1u) {
            dist[p] = abs(S.dial[p] - S.q.value);
            if (S.closest[p] < 0 || dist[p] < S.closest[p]) {
                S.closest[p] = dist[p];
            }
            if (dist[p] == 0) {
                S.gain[p] = 200;
                exact = 1;
            }
        }
    }
    while (used < 3) { /* the nearest distance left gets the next rank's points */
        int best = 0x7FFFFFFF;
        for (p = 0; p < PLAYERS; p++) {
            if (dist[p] > 0 && dist[p] < best && S.gain[p] == 0) {
                best = dist[p];
            }
        }
        if (best == 0x7FFFFFFF || best > (S.q.value > 5 ? S.q.value : 5)) {
            break; /* (off by more than the number itself: nothing) */
        }
        for (p = 0; p < PLAYERS; p++) {
            if (dist[p] == best) {
                S.gain[p] = rankPts[used];
            }
        }
        used++;
    }
    for (p = 0; p < PLAYERS; p++) {
        S.score[p] += S.gain[p];
        if (S.joined >> p & 1u) {
            answerLog(p, dist[p] == 0, S.gain[p]);
        }
    }
    S.state = Z_REVEAL;
    S.clock = 0;
    say(exact ? L_EXACT : L_RIGHT1 + portPartyBelow(&sRand, 3), 0, 0);
    psndSFXOn(exact ? "SFX_GOOD_SOUND2" : "SFX_GOOD_SOUND1");
}

static void askFrame(void) {
    int p, k, all = 1;
    S.clock++;
    if (S.q.shape == SH_DIAL) {
        for (p = 0; p < PLAYERS; p++) {
            const unsigned short b = sNow[p];
            if (!(S.joined >> p & 1u)) {
                continue;
            }
            if (!(S.locked >> p & 1u)) {
                const int was = S.dial[p];
                S.dial[p] += (b & PAD_BUTTON_UP ? 1 : 0) - (b & PAD_BUTTON_DOWN ? 1 : 0) +
                             (b & PAD_BUTTON_RIGHT ? 10 : 0) - (b & PAD_BUTTON_LEFT ? 10 : 0);
                S.dial[p] = S.dial[p] < 0 ? 0 : S.dial[p] > 999 ? 999 : S.dial[p];
                if (S.dial[p] != was) {
                    psndSFXOn((const char*)PORT_UI_SFX_MOVE);
                }
                if (b & PAD_BUTTON_A) {
                    S.locked |= 1u << p;
                    psndSFXOn((const char*)PORT_UI_SFX_OK);
                }
            }
            all &= (int)(S.locked >> p & 1u);
        }
        if (all || S.clock >= S.limit) {
            scoreDial();
        }
        return;
    }
    if (!S.trial && S.round == R_FINAL) { /* the first right answer takes it; a wrong one costs 100 and locks out */
        int taken = -1, waiting = 0;
        for (k = 0; k < 2 && taken < 0; k++) { /* (the Underdog first on a tie in one frame) */
            for (p = 0; p < PLAYERS && taken < 0; p++) {
                int a;
                const int dog = (int)(S.underdog >> p & 1u);
                if (!(S.joined >> p & 1u) || (S.locked >> p & 1u) || (k == 0) != dog) {
                    continue;
                }
                for (a = 0; a < S.q.count; a++) {
                    if (sNow[p] & (a == 0 ? PAD_BUTTON_A : a == 1 ? PAD_BUTTON_B : a == 2 ? PAD_BUTTON_X : PAD_BUTTON_Y)) {
                        break;
                    }
                }
                if (a == S.q.count) {
                    continue;
                }
                S.pick[p] = a;
                if (a == S.q.right) {
                    int g = 300;
                    if (dog && !(S.underdogUsed >> p & 1u)) {
                        g *= 2;
                        S.underdogUsed |= 1u << p;
                    }
                    S.gain[p] = g;
                    S.score[p] += g;
                    answerLog(p, 1, g);
                    rightFor(p, S.clock);
                    taken = p;
                } else {
                    S.gain[p] = -100;
                    answerLog(p, 0, S.score[p] >= 100 ? -100 : -S.score[p]);
                    S.score[p] = S.score[p] >= 100 ? S.score[p] - 100 : 0;
                    S.streak[p] = 0;
                    S.locked |= 1u << p;
                    say(L_WRONG1 + portPartyBelow(&sRand, 3), 0, 1);
                    psndSFXOn("SFX_BAD_SOUND1");
                }
            }
        }
        for (p = 0; p < PLAYERS; p++) {
            waiting += (S.joined >> p & 1u) && !(S.locked >> p & 1u);
        }
        if (taken >= 0 || waiting == 0 || S.clock >= S.limit) {
            reveal(taken >= 0);
        }
        return;
    }
    for (p = 0; p < PLAYERS; p++) {
        if (!(S.joined >> p & 1u)) {
            continue;
        }
        if (S.q.shape == SH_ORDER) {
            for (k = 0; k < S.q.count && S.orderN[p] < S.q.count; k++) {
                int j, dup = 0;
                if (!(sNow[p] & (k == 0 ? PAD_BUTTON_A : k == 1 ? PAD_BUTTON_B : k == 2 ? PAD_BUTTON_X : PAD_BUTTON_Y))) {
                    continue;
                }
                for (j = 0; j < S.orderN[p]; j++) {
                    dup |= S.order[p][j] == k;
                }
                if (!dup) {
                    S.order[p][S.orderN[p]++] = (signed char)k;
                    psndSFXOn((const char*)PORT_UI_SFX_MOVE);
                }
            }
            if (S.orderN[p] == S.q.count && !(S.answered >> p & 1u)) {
                S.answered |= 1u << p;
                S.pick[p] = 0;
                S.dial[p] = S.clock; /* (when it was done) */
            }
        } else if (S.pick[p] < 0) {
            for (k = 0; k < S.q.count; k++) {
                if (sNow[p] & (k == 0 ? PAD_BUTTON_A : k == 1 ? PAD_BUTTON_B : k == 2 ? PAD_BUTTON_X : PAD_BUTTON_Y)) {
                    S.pick[p] = k;
                    S.dial[p] = S.clock;
                    S.answered |= 1u << p;
                    psndSFXOn((const char*)PORT_UI_SFX_MOVE);
                    break;
                }
            }
        }
        all &= (int)(S.answered >> p & 1u);
    }
    if (all || S.clock >= S.limit) {
        int anyRight = 0;
        for (p = 0; p < PLAYERS; p++) {
            int right;
            if (!(S.joined >> p & 1u)) {
                continue;
            }
            if (S.q.shape == SH_ORDER) {
                int i, at = 0;
                for (i = 0; i < S.q.count; i++) {
                    at += S.order[p][i] >= 0 && S.q.order[(int)S.order[p][i]] == i;
                }
                right = (S.answered >> p & 1u) && at == S.q.count;
                S.gain[p] = right ? 0 : at * 20; /* (a part right: 20 a place) */
            } else {
                right = S.pick[p] == S.q.right;
            }
            if (right) {
                S.gain[p] = rightGain(p, S.dial[p]);
                rightFor(p, S.dial[p]);
                anyRight = 1;
            } else {
                S.streak[p] = 0;
            }
            S.score[p] += S.gain[p];
            answerLog(p, right, S.gain[p]);
        }
        reveal(anyRight);
    }
}

static void next(void) {
    if (S.trial) {
        if (S.strikes >= TRIAL_STRIKES) {
            finish();
        } else {
            ask();
        }
        return;
    }
    if (S.inRound < roundSize(S.round)) {
        ask();
    } else if (S.round + 1 < R_COUNT) {
        card(S.round + 1);
        if (S.round == R_FINAL) {
            int who;
            underdog();
            lowestUnderdog(&who);
            if (who > 0) {
                say(L_UNDERDOG, who, 1);
                printf("[quiz] the Underdog Star: player %d\n", who);
                fflush(stdout);
            }
        }
    } else {
        finish();
    }
}

static void lobbyFrame(void) {
    int p;
    const unsigned short b0 = sNow[0];
    for (p = 1; p < PLAYERS; p++) {
        const int there = portStateSyncPartyRole() != 0 ? portStateSyncPlayerHere(p + 1)
                                                        : (int)(portPartyConnected() >> p & 1u);
        if ((sNow[p] & PAD_BUTTON_A) && !(S.joined >> p & 1u) && there) {
            S.joined |= 1u << p;
            psndSFXOn((const char*)PORT_UI_SFX_OK);
        } else if ((sNow[p] & PAD_BUTTON_B) && (S.joined >> p & 1u)) {
            S.joined &= ~(1u << p);
            psndSFXOn((const char*)PORT_UI_SFX_BACK);
        }
    }
    if (b0 & PAD_BUTTON_UP) {
        S.row = S.row > 0 ? S.row - 1 : 3;
        psndSFXOn((const char*)PORT_UI_SFX_MOVE);
    } else if (b0 & PAD_BUTTON_DOWN) {
        S.row = S.row < 3 ? S.row + 1 : 0;
        psndSFXOn((const char*)PORT_UI_SFX_MOVE);
    }
    if (b0 & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
        const int d = b0 & PAD_BUTTON_RIGHT ? 1 : -1;
        if (S.row == 0) {
            S.length = !S.length;
        } else if (S.row == 1) {
            S.difficulty = (S.difficulty + d + 3) % 3;
        } else if (S.row == 2) {
            S.spoilers = !S.spoilers;
        }
        if (S.row < 3) {
            psndSFXOn((const char*)PORT_UI_SFX_MOVE);
        }
    }
    if ((b0 & PAD_BUTTON_START) || ((b0 & PAD_BUTTON_A) && S.row == 3)) {
        psndSFXOn((const char*)PORT_UI_SFX_OK);
        begin();
    } else if (b0 & PAD_BUTTON_B) {
        psndSFXOn((const char*)PORT_UI_SFX_BACK);
        end();
    }
}

static void disp(CameraId camId, void* param);

static void guestFrame(void);

void portQuizShowFrame(void) {
    if (portStateSyncPartyRole() == 2) {
        guestFrame();
        return;
    }
    readPresses();
    hostLeft();
    if (S.state == Z_OFF) {
        if (!sAsked) {
            return;
        }
        if (portReplayActive() || seqGetSeq() != SEQ_GAME) {
            sAsked = 0;
            return;
        }
        if (!portPartyFieldReady()) {
            return;
        }
        sAsked = 0;
        {
            const char* seed = getenv("TTYD_QUIZ_SEED"); /* (tests: the same questions every run) */
            sRand.s = seed != NULL && *seed ? (unsigned long long)strtoull(seed, NULL, 10)
                                            : (unsigned long long)time(NULL) ^ ((unsigned long long)SDL_GetTicks() << 20);
        }
        {
            const int length = S.length, difficulty = S.difficulty;
            memset(&S, 0, sizeof(S));
            S.length = length; /* (the last show's picks kept) */
            S.difficulty = difficulty == 0 && sTick == 0 ? 1 : difficulty;
        }
        S.joined = 1u; /* player 1, who started it */
        S.spoilers = chaptersDone() < 7;
        S.row = 3;
        S.winner = -1;
        S.state = Z_LOBBY;
        S.line = L_WELCOME;
        sHosted = portStateSyncPartyRole() == 1;
        sTick = 1;
        levelOn();
        psndSFXOn("SFX_QUIZ_START1");
        printf("[quiz] up\n");
        fflush(stdout);
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        end();
        return;
    }
    sTick++;
    if (sNow[0] & PAD_TRIGGER_Z) {
        psndSFXOn((const char*)PORT_UI_SFX_BACK);
        end();
        return;
    }
    if (S.state == Z_LOBBY || S.state == Z_RESULTS) {
        portMenuMark(0xF); /* (B backs out here on every controller; the questions keep B as an answer) */
    }
    switch (S.state) {
    case Z_LOBBY:
        lobbyFrame();
        break;
    case Z_CARD:
        if (++S.clock >= CARD_FRAMES || (S.clock > 30 && (sNow[0] & (PAD_BUTTON_A | PAD_BUTTON_START)))) {
            ask();
        }
        break;
    case Z_ASK:
        askFrame();
        break;
    case Z_REVEAL:
        if (++S.clock >= REVEAL_FRAMES || (S.clock > 40 && (sNow[0] & (PAD_BUTTON_START | PAD_BUTTON_A)))) {
            next();
        }
        break;
    case Z_RESULTS: /* the results screen has the pads: its pick comes through resultsAct */
        if (sResultsAct == PORT_RESULTS_RETRY) {
            sResultsAct = 0;
            sResultsShown = 0;
            begin(); /* (the same players again) */
        } else if (sResultsAct != 0 || (!portResultsUp() && ++sResultsAt > 30)) {
            sResultsAct = 0;
            sResultsShown = 0;
            end(); /* (Leave, or the screen gone without a pick) */
        }
        break;
    }
    music();
    if (S.state != Z_OFF) {
        dispEntry(CAMERA_2D, 904.0f, 1, disp, NULL);
    }
    netSend();
}

/* --- a guest's game: the host's show ------------------------------------------------------------------------- */

static void guestFrame(void) {
    static unsigned sSeen;
    ShowNet n;
    unsigned version = 0;
    const int was = S.state;
    if (portStateSyncPartyStateGet(PORT_PARTY_QUIZ, &n, sizeof(n), &version) == (int)sizeof(n) && version != sSeen) {
        sSeen = version;
        if (netCheck(&n)) {
            if (sLeft) {
                if (n.state == Z_OFF) {
                    sLeft = 0;
                }
            } else {
                if (n.number != S.number && n.state == Z_ASK) {
                    psndSFXOn("SFX_QUIZ_START1");
                }
                if (n.shake && (n.line != S.line || n.state != S.state)) {
                    sTick = 0;
                }
                if (n.winner != S.winner && n.state == Z_RESULTS && n.winner > 0 && n.winner == portStateSyncMe() &&
                    joinedCount() >= 2 && n.winnerScore > 0) {
                    portAchievementCounterMax("quiz_won", 1);
                }
                S = n;
                sLastWinner = n.trial ? -1 : n.winner;
                sLastScore = n.winnerScore;
            }
        }
    }
    if (S.state != Z_OFF && (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle)) {
        return;
    }
    if (S.state != Z_OFF && !sLeft) {
        levelOn();
    } else if ((S.state == Z_OFF && was != Z_OFF) || sLeft) {
        levelOff();
    }
    if (sLeft) {
        if (sMusic != NULL) {
            const int st = S.state;
            S.state = Z_OFF;
            music();
            S.state = st;
        }
        return;
    }
    music();
    if (S.state == Z_RESULTS && !sResultsShown) {
        showResults(); /* (this game's own copy of the host's results) */
    } else if (S.state != Z_RESULTS) {
        sResultsShown = 0;
    }
    if (sResultsAct == PORT_RESULTS_RETRY) {
        sResultsAct = 0; /* (back to the show: the host's next one shows here) */
    } else if (sResultsAct != 0) { /* the guest's Leave on the results screen */
        sResultsAct = 0;
        portStateSyncPartyLeave(PORT_PARTY_QUIZ);
        sLeft = 1;
        levelOff();
        printf("[quiz] this player left the host's show (results)\n");
        fflush(stdout);
        return;
    }
    if (S.state != Z_OFF) {
        int row;
        unsigned short b = portPartyPressed(0);
        sTick++;
        b |= pointer(&row);
        if ((b & PAD_TRIGGER_Z) || ((S.state == Z_LOBBY || S.state == Z_RESULTS) && (b & PAD_BUTTON_B) &&
                                    !(S.joined >> (portStateSyncMe() - 1) & 1u))) {
            psndSFXOn((const char*)PORT_UI_SFX_BACK);
            portStateSyncPartyLeave(PORT_PARTY_QUIZ);
            sLeft = 1;
            levelOff();
            printf("[quiz] this player left the host's show\n");
            fflush(stdout);
            return;
        }
        if (S.state == Z_LOBBY || S.state == Z_RESULTS) {
            portMenuMark(0xF);
        }
        portStateSyncPartyPress(PORT_PARTY_QUIZ, b);
        dispEntry(CAMERA_2D, 904.0f, 1, disp, NULL);
    }
}

/* --- drawing ------------------------------------------------------------------------------------------------- */

static const unsigned short kAnswerButtons[4] = {PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X, PAD_BUTTON_Y};
static const char* const kTokens[4] = {"{A}", "{B}", "{X}", "{Y}"};

/* the window's box this frame (4:3 to 21:9, a phone's safe area, clear of the touch controls) */
static void box(float* x, float* y, float* w, float* h) {
    float half = portUiSafeHalfWidth() - 12.0f, top = portUiSafeTop() - 34.0f, bottom = portUiSafeBottom() + 10.0f;
    float bw = 2.0f * half < 720.0f ? 2.0f * half : 720.0f;
    float bx = -bw * 0.5f;
    top = top > 206.0f ? 206.0f : top;
    bottom = bottom < -230.0f ? -230.0f : bottom;
    if (portUiTouchOn()) {
        /* the foot above the touch controls' icon row along the screen's bottom middle (fast-forward, START, the
           menu: the time bar and the scores clear of it, the stick and C beside it then measured above it); never
           under 330 tall */
        const float lift = portUiTouchLift(bx + bw * 0.25f, bottom + 48.0f, bw * 0.5f, 48.0f);
        if (lift > 0.0f) {
            const float room = top - bottom - 330.0f > 0.0f ? top - bottom - 330.0f : 0.0f;
            bottom += lift + 4.0f < room ? lift + 4.0f : room;
        }
    }
    if (portUiTouchOn()) {
        const float l = portUiTouchLeft(bx, top, bw, top - bottom), r = portUiTouchRight(bx, top, bw, top - bottom);
        if (r - l >= 420.0f) {
            bx = l;
            bw = r - l;
        }
    }
    *x = bx;
    *y = top;
    *w = bw;
    *h = top - bottom;
}

static const char* playerLabel(int p) {
    static char s[4][24];
    snprintf(s[p], sizeof(s[p]), portTrGame("P%d"), p + 1);
    return s[p];
}

/* the foot's width (the time bar, the players' scores): the window's whole width; never shortened for the touch
   controls (content never moves or shrinks for them) */
static float footWidth(float x, float yFoot, float w) {
    (void)x;
    (void)yFoot;
    return w;
}

static void footRow(float x, float yFoot, float w, float rs) {
    char line[96];
    int p, slot = 0;
    const int me = portStateSyncPartyRole() != 0 ? portStateSyncMe() - 1 : -1;
    const float cell = (w - 48.0f) / 4.0f;
    for (p = 0; p < PLAYERS; p++) {
        unsigned c = PORT_UI_HEAD;
        const char* mark = "";
        char extra[32] = "";
        if (!(S.joined >> p & 1u)) {
            continue;
        }
        if (S.state == Z_ASK) {
            if (S.q.shape == SH_DIAL) {
                if (S.locked >> p & 1u) {
                    snprintf(extra, sizeof(extra), " %s", portTrGame("locked"));
                } else {
                    snprintf(extra, sizeof(extra), " %d", S.dial[p]);
                }
            } else if (S.q.shape == SH_ORDER) {
                snprintf(extra, sizeof(extra), " %d/%d", S.orderN[p], S.q.count);
            } else if (S.locked >> p & 1u) {
                mark = " x";
            } else if (S.answered >> p & 1u) {
                mark = " !";
            }
            c = (S.answered >> p & 1u) || (S.locked >> p & 1u) ? PORT_UI_INK : PORT_UI_HEAD;
        } else if (S.state == Z_REVEAL) {
            snprintf(extra, sizeof(extra), " %+d", S.gain[p]);
            c = S.gain[p] > 0 ? PORT_UI_GOOD : S.gain[p] < 0 ? PORT_UI_RED : PORT_UI_HEAD;
        }
        if (S.q.shape == SH_DIAL && S.state == Z_REVEAL) {
            char d[16];
            snprintf(d, sizeof(d), " (%d)", S.dial[p]);
            strncat(extra, d, sizeof(extra) - strlen(extra) - 1);
        }
        snprintf(line, sizeof(line), "%s %d%s%s%s", playerLabel(p), S.score[p], (S.underdog >> p & 1u) ? "*" : "",
                 mark, extra);
        portPartyText(x + 24.0f + slot * cell, yFoot, 0.6f * rs, p == me ? PORT_UI_BLUE : c, cell - 6.0f, line);
        slot++;
    }
}

static void drawIcon(int icon, float cx, float cy, float scale, int black, float alpha) {
    const u8 a = (u8)(alpha * 255.0f);
    if (icon <= 0) {
        return;
    }
    winIconInit(); /* (the icon's vertex set-up: the text before left the font's) */
    winIconSet(icon, (Vec){cx, cy, 0.0f}, (Vec){scale, scale, scale},
               black ? (GXColor){0x00, 0x00, 0x00, a} : (GXColor){0xFF, 0xFF, 0xFF, a});
}

/* the answers: a 2 x 2 grid of keys (2 for true or false), the button's picture and the answer's words or picture;
   on the reveal the right one in green, a wrong pick in red */
static void answers(float x, float top, float w, float bottom, float rs) {
    const int n = S.q.count;
    const int cols = n <= 2 ? 2 : 2, rows = (n + 1) / 2;
    const float gap = 10.0f, kw = (w - 48.0f - gap) / cols;
    float kh = (top - bottom - gap * (rows - 1)) / rows;
    const int me = portStateSyncPartyRole() != 0 ? portStateSyncMe() - 1 : 0;
    int k;
    char words[160];
    kh = kh > 92.0f ? 92.0f : kh;
    for (k = 0; k < n; k++) {
        const float kx = x + 24.0f + (k % cols) * (kw + gap), ky = top - (k / cols) * (kh + gap);
        int chosen = sHoverBtn == kAnswerButtons[k];
        if (S.q.shape == SH_ORDER && me >= 0) {
            int j;
            for (j = 0; j < S.orderN[me]; j++) {
                chosen |= S.order[me][j] == k;
            }
        } else if (me >= 0 && S.pick[me] == k) {
            chosen = 1;
        }
        portUiKey(kx, ky, kw, kh, chosen, 255);
        if (S.state == Z_ASK) {
            hitAdd(kx, ky, kw, kh, kAnswerButtons[k], -1);
        }
    }
    for (k = 0; k < n; k++) {
        const float kx = x + 24.0f + (k % cols) * (kw + gap), ky = top - (k / cols) * (kh + gap);
        const int icon = optionIcon(&S.q, k);
        const int revealed = S.state == Z_REVEAL;
        unsigned c = PORT_UI_INK;
        float tx = kx + 50.0f;
        if (revealed && S.q.shape != SH_ORDER) {
            c = k == S.q.right ? PORT_UI_GOOD : (me >= 0 && S.pick[me] == k) ? PORT_UI_RED : PORT_UI_GREY;
        }
        portPartyText(kx + 12.0f, ky - kh * 0.5f + 12.0f * rs, 0.75f * rs, c, 0.0f, kTokens[k]);
        if (icon > 0) {
            tx += 40.0f;
        }
        optionOf(&S.q, k, words, sizeof(words));
        if (S.q.shape == SH_ORDER && revealed) { /* (the right place's number before it) */
            char t[200];
            snprintf(t, sizeof(t), "%d. %s", S.q.order[k] + 1, words);
            snprintf(words, sizeof(words), "%s", t);
        }
        if (words[0]) {
            const float tw = kx + kw - 10.0f - tx;
            const int lines = portPartyTextLines(0.66f * rs, tw, words);
            portPartyText(tx, ky - kh * 0.5f + 12.0f * rs * (float)lines, 0.66f * rs, c, tw, words);
        }
    }
    for (k = 0; k < n; k++) {
        const float kx = x + 24.0f + (k % cols) * (kw + gap), ky = top - (k / cols) * (kh + gap);
        const int icon = optionIcon(&S.q, k);
        if (icon > 0) {
            const int alone = S.q.kind == QK_ICON;
            drawIcon(icon, alone ? kx + kw * 0.5f + 10.0f : kx + 66.0f, ky - kh * 0.5f, alone ? 1.5f : 1.0f, 0, 1.0f);
        }
    }
}

static void dial(float x, float top, float w, float bottom, float rs) {
    static const unsigned short kKeys[5] = {PAD_BUTTON_LEFT, PAD_BUTTON_DOWN, PAD_BUTTON_UP, PAD_BUTTON_RIGHT,
                                            PAD_BUTTON_A};
    static const char* const kWords[5] = {"-10", "-1", "+1", "+10", NULL};
    const int me = portStateSyncPartyRole() != 0 ? portStateSyncMe() - 1 : 0;
    const float mid = x + w * 0.5f, kh = 56.0f, kw = 74.0f;
    const float rowY = top - 6.0f;
    char line[64];
    int k;
    const int locked = me >= 0 && (S.locked >> me & 1u);
    for (k = 0; k < 4; k++) {
        const float kx = k < 2 ? mid - 110.0f - (2 - k) * (kw + 8.0f) + 8.0f : mid + 110.0f + (k - 2) * (kw + 8.0f);
        portUiKey(kx, rowY, kw, kh, sHoverBtn == kKeys[k], 255);
        if (S.state == Z_ASK && !locked) {
            hitAdd(kx, rowY, kw, kh, kKeys[k], -1);
        }
    }
    {
        const float lw = 200.0f, ly = rowY - kh - 14.0f;
        portUiKey(mid - lw * 0.5f, ly, lw, 50.0f, locked, 255);
        if (S.state == Z_ASK && !locked) {
            hitAdd(mid - lw * 0.5f, ly, lw, 50.0f, PAD_BUTTON_A, -1);
        }
        snprintf(line, sizeof(line), "{A} %s", portTrGame(locked ? "locked" : "Lock it in"));
        portUiText(mid, ly - 25.0f + 12.0f * rs, 0.66f * rs, locked ? PORT_UI_GOOD : PORT_UI_INK, PORT_UI_CENTRE, 0.0f,
                   line);
    }
    for (k = 0; k < 4; k++) {
        const float kx = k < 2 ? mid - 110.0f - (2 - k) * (kw + 8.0f) + 8.0f : mid + 110.0f + (k - 2) * (kw + 8.0f);
        portUiText(kx + kw * 0.5f, rowY - kh * 0.5f + 12.0f * rs, 0.7f * rs, PORT_UI_INK, PORT_UI_CENTRE, 0.0f,
                   kWords[k]);
    }
    if (S.state == Z_REVEAL) {
        snprintf(line, sizeof(line), portTrGame("The answer: %d"), S.q.value);
        portUiText(mid, rowY - 4.0f, 1.0f * rs, PORT_UI_GOOD, PORT_UI_CENTRE, 0.0f, line);
    } else {
        snprintf(line, sizeof(line), "%d", me >= 0 ? S.dial[me] : 0);
        portUiText(mid, rowY - 2.0f, 1.4f * rs, locked ? PORT_UI_GOOD : PORT_UI_BLUE, PORT_UI_CENTRE, 0.0f, line);
    }
    (void)bottom;
}

static void lobby(float x, float y, float w, float h, float rs) {
    static const char* const kLength[2] = {"Quick (8 questions)", "Full (13 questions)"};
    static const char* const kLevel[3] = {"Easy", "Normal", "Hard"};
    static const char* const kRowName[3] = {"Length", "Difficulty", "Spoiler-safe"};
    char line[160];
    int r, p;
    const int host = portStateSyncPartyRole() != 2;
    const int online = portStateSyncPartyRole() != 0;
    const int mine = online ? portStateSyncMe() - 1 : -1;
    float yy = y - 70.0f;
    for (p = 0; p < PLAYERS; p++) {
        const int in = S.joined >> p & 1u;
        const int there = online ? portStateSyncPlayerHere(p + 1) : (int)(portPartyConnected() >> p & 1u);
        snprintf(line, sizeof(line),
                 portTrGame(in ? "Player %d: in!" : there ? "Player %d: press {A}" : "Player %d: -"), p + 1);
        portPartyText(x + 40.0f + (p % 2) * (w * 0.5f - 20.0f), yy - (p / 2) * 30.0f * rs, 0.66f * rs,
                      in ? PORT_UI_GOOD : p == mine ? PORT_UI_BLUE : PORT_UI_HEAD, w * 0.5f - 50.0f, line);
    }
    yy -= 30.0f * rs * 2.0f + 14.0f;
    for (r = 0; r < 3; r++) {
        const float ry = yy - r * 50.0f * rs;
        const char* value = r == 0 ? kLength[S.length ? 1 : 0] : r == 1 ? kLevel[S.difficulty] : S.spoilers ? "On" : "Off";
        const float aw = 44.0f, ax = x + w - 40.0f - aw * 2.0f - 220.0f * rs;
        if (host && S.row == r) {
            portUiCursor(x + 40.0f, ry - 12.0f);
        }
        portPartyText(x + 70.0f, ry, 0.7f * rs, PORT_UI_INK, ax - x - 80.0f, portTrGame(kRowName[r]));
        portUiKey(ax, ry + 8.0f, aw, 36.0f, 0, 255);
        portUiKey(x + w - 40.0f - aw, ry + 8.0f, aw, 36.0f, 0, 255);
        if (host) {
            hitAdd(ax, ry + 8.0f, aw, 36.0f, PAD_BUTTON_LEFT, r);
            hitAdd(x + w - 40.0f - aw, ry + 8.0f, aw, 36.0f, PAD_BUTTON_RIGHT, r);
        }
        /* (portTrGame: the font's look-alikes; a bare "<" is a message tag's start with no end) */
        portUiText(ax + aw * 0.5f, ry, 0.7f, PORT_UI_INK, PORT_UI_CENTRE, 0.0f, portTrGame("<"));
        portUiText(x + w - 40.0f - aw * 0.5f, ry, 0.7f, PORT_UI_INK, PORT_UI_CENTRE, 0.0f, portTrGame(">"));
        portUiText((ax + aw + x + w - 40.0f - aw) * 0.5f, ry, 0.66f * rs, PORT_UI_BLUE, PORT_UI_CENTRE,
                   x + w - 40.0f - aw - ax - aw - 8.0f, portTrGame(value));
    }
    {
        const float sy = yy - 3.0f * 50.0f * rs - 4.0f, sw = 260.0f;
        const char* label = joinedCount() == 1 ? "Start Thwomp's Trial" : "Start the show!";
        if (host && S.row == 3) {
            portUiCursor(x + w * 0.5f - sw * 0.5f - 30.0f, sy - 25.0f);
        }
        portUiKey(x + w * 0.5f - sw * 0.5f, sy, sw, 50.0f, host && S.row == 3, 255);
        if (host) {
            hitAdd(x + w * 0.5f - sw * 0.5f, sy, sw, 50.0f, PAD_BUTTON_START, 3);
        } else if (mine >= 0 && !(S.joined >> mine & 1u)) {
            hitAdd(x + w * 0.5f - sw * 0.5f, sy, sw, 50.0f, PAD_BUTTON_A, -1); /* (a guest: Join) */
        }
        snprintf(line, sizeof(line), "{START} %s",
                 portTrGame(host ? label : (mine >= 0 && !(S.joined >> mine & 1u)) ? "Join" : "The host starts it"));
        portUiText(x + w * 0.5f, sy - 25.0f + 12.0f * rs, 0.7f * rs, PORT_UI_INK, PORT_UI_CENTRE, sw - 10.0f, line);
    }
    portPartyTextAbove(x + 24.0f, y - h + 20.0f, 0.55f, PORT_UI_HEAD, w - 48.0f,
                       portTrGame(host ? "{A}: join (each controller)   Up/Down, Left/Right: pick   {B}: leave"
                                       : "{A}: join   {B} or {Z}: leave"));
}

static void disp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    static PortUiOpen sUi;
    char line[640], title[96];
    float x, y, w, h, shakeX = 0.0f;
    const float rs = portUiReadScale() > 1.25f ? 1.25f : portUiReadScale();
    (void)camId;
    (void)param;
    sHitN = 0;
    if (S.state == Z_OFF || S.state == Z_RESULTS) {
        return; /* (the results: the shared results screen draws them) */
    }
    box(&x, &y, &w, &h);
    if (S.shake && sTick < 14) { /* (the Thwomp's stomp: the window shakes as it lands) */
        shakeX = (float)((sTick & 2) ? 6 - sTick / 3 : -(6 - sTick / 3));
        x += shakeX;
    }
    sUi.sound = 1;
    portUiDim(0x50);
    if (!portPartyWindowOpen(&sUi, x, y, w, h)) {
        portRandSetState(seed);
        return;
    }
    sDrawnState = S.state;
    /* the title tab: the show's name, the round, or the trial */
    if (S.state == Z_LOBBY) {
        snprintf(title, sizeof(title), "%s", portTrGame("Thwomp's Quiz Show"));
    } else if (S.trial) {
        snprintf(title, sizeof(title), portTrGame("Thwomp's Trial: %d right, %d of 3 strikes"), S.rights, S.strikes);
    } else if (S.state == Z_RESULTS) {
        snprintf(title, sizeof(title), "%s", portTrGame("The results"));
    } else {
        static const char* const kRound[R_COUNT] = {"Round 1: Warm-up", "Round 2: Pictures and tunes",
                                                    "Round 3: Closest number", "The final: Thwomp Stomp"};
        snprintf(title, sizeof(title), "%s", portTrGame(kRound[S.round]));
    }
    portUiTitleTab(x + w * 0.5f, y + 14.0f, portPartyTextWidth(title, 0.7f) + 60.0f, title, 255);
    /* the Thwomp's line */
    if (S.line == L_UNDERDOG || S.line == L_STRIKE || S.line == L_WIN) {
        snprintf(line, sizeof(line), portTrGame(kLines[S.line]), S.lineArg);
    } else {
        snprintf(line, sizeof(line), "%s", portTrGame(kLines[S.line]));
    }
    {
        char said[700];
        snprintf(said, sizeof(said), portTrGame("Thwomp: %s"), line);
        portPartyText(x + 24.0f, y - 26.0f, 0.62f * rs, PORT_UI_GOLD, w - 48.0f, said);
    }
    if (S.state == Z_LOBBY) {
        lobby(x, y, w, h, rs);
    } else if (S.state == Z_CARD) {
        static const char* const kRules[R_COUNT] = {
            "Everyone answers at once: 100 points a right answer, up to 50 more for speed, more for a streak.",
            "Pictures, music and Tattles. The same points.",
            "Dial in a number: spot on is 200 points, the nearest 150, then 100 and 50.",
            "The first right answer takes 300 points. A wrong one costs 100 and you're out of that question."};
        const char* rule = S.trial ? "Five right before three wrong opens the gate. Then keep going for a record!"
                                   : kRules[S.round];
        portUiText(x + w * 0.5f, y - h * 0.40f, 1.0f * rs, PORT_UI_BLUE, PORT_UI_CENTRE, w - 80.0f, title);
        portUiText(x + w * 0.5f, y - h * 0.40f - 50.0f * rs, 0.7f * rs, PORT_UI_INK, PORT_UI_CENTRE, w - 100.0f,
                   portTrGame(rule));
        hitAdd(x, y, w, h, PAD_BUTTON_A, -1); /* (a click or tap anywhere: on) */
        footRow(x, y - h + 40.0f, footWidth(x, y - h + 40.0f, w), rs);
    } else {
        /* the question, its picture, its quote; the answers; the time; the players */
        const int icon = bigIcon(&S.q);
        const int pic = icon > 0 || S.q.kind == QK_TUNE;
        float yy = y - 26.0f - 24.0f * 0.62f * rs * (float)portPartyTextLines(0.62f * rs, w - 48.0f, line) - 8.0f;
        const float textW = w - 48.0f - (pic ? 120.0f : 0.0f);
        const float footY = y - h + 40.0f;
        const float footW = footWidth(x, footY, w);
        float ansTop;
        questionOf(&S.q, line, sizeof(line));
        yy -= 24.0f * 0.78f * rs * (float)portPartyText(x + 24.0f, yy, 0.78f * rs, PORT_UI_INK, textW, line) + 6.0f;
        if (S.q.kind == QK_TATTLE || S.q.kind == QK_DESCRIBED) {
            const int lines = quoteOf(&S.q, line, sizeof(line)) ? portPartyTextLines(0.6f * rs, w - 72.0f, line) : 0;
            if (lines > 0) {
                const int shown = lines > 5 ? 5 : lines;
                portUiFlat(x + 24.0f, yy + 4.0f, w - 48.0f, 24.0f * 0.6f * rs * shown + 12.0f, 0xEFEAD8FFu, 8.0f);
                portPartyText(x + 36.0f, yy - 2.0f, 0.6f * rs, PORT_UI_HEAD, w - 72.0f, line);
                yy -= 24.0f * 0.6f * rs * shown + 18.0f;
            }
        }
        if (pic && yy > y - 150.0f) {
            yy = y - 150.0f; /* (room under the picture) */
        }
        ansTop = yy;
        if (S.q.shape == SH_DIAL) {
            dial(x, ansTop, w, footY + 34.0f, rs);
        } else {
            answers(x, ansTop, w, footY + 34.0f, rs);
        }
        if (S.state == Z_ASK) {
            const float left = 1.0f - (float)S.clock / (float)(S.limit > 0 ? S.limit : 1);
            portUiBar(x + 24.0f, footY + 26.0f, footW - 48.0f, left < 0.0f ? 0.0f : left,
                      left < 0.3f ? PORT_UI_RED : 0x2BA4FFFFu, 1, 1.0f);
        }
        footRow(x, footY, footW, rs);
        if (S.state == Z_REVEAL) {
            hitAdd(x, y, w, ansTop - y + h > 0 ? y - ansTop : 60.0f, PAD_BUTTON_A, -1); /* (a tap on the top: on) */
        }
        if (S.q.kind == QK_TUNE) { /* the tune's picture: the music note, as the game's own sound test has it */
            portUiText(x + w - 84.0f, y - 70.0f, 2.2f, PORT_UI_BLUE, PORT_UI_CENTRE, 0.0f, "~");
        }
        if (icon > 0) {
            drawIcon(icon, x + w - 84.0f, y - 96.0f, 2.0f, S.q.silhouette && S.state == Z_ASK, 1.0f);
        }
    }
    portRandSetState(seed);
}

/* tests: where the answer keys stand (0-1 across and down the picture), for a tap on one */
static void logTiles(void) {
    float x, y, w, h;
    box(&x, &y, &w, &h);
    printf("[quiz] keys: shape %d count %d window %.0f %.0f %.0f %.0f half %.0f\n", S.q.shape, S.q.count, x, y, w, h,
           portUiHalfWidth());
    fflush(stdout);
}
