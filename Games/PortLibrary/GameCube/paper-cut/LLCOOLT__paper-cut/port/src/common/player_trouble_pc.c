/* Player Troubles (port/include/port/player_trouble.h): the lists, the codes, <user>/troubles.txt, and the game
 * side: the Trouble Center board's "Player Troubles", the requester and the hidden item set in their rooms, the
 * goal's progress and the reward. Everything said in the game is made of set phrases from the lists.
 *
 * The game side is off online and in replays (the save's words stay as they are) and while "player_troubles"
 * is off. $TTYD_TROUBLE_TEST=deliver|defeat|reach|find: once in the field, a Trouble of that goal made, its
 * code written to troubles.txt (exported), read back from the code and the file (imported) and taken, as the
 * board takes one, for a test script to complete ("[trouble] ..." lines). */
#include "port/place_names.h"
#include "port/player_trouble.h"
#include "port/labs.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/itemdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_item.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_sub.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#ifdef PORT_MODS
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- the lists (they only grow at their ends: a code keeps indices into them) --------------------------- */

typedef struct Requester {
    const char* name;
    const char* model;
    const char* tribe; /* the game's Shift-JIS */
    const char* anim;
    const char* map;
    int x, y, z;
} Requester;

#define TOAD "\x83\x4C\x83\x6D\x83\x73\x83\x49"     /* キノピオ */
/* (キノピオ女, npc_data.c's own tribe for c_kinopiko: キノピコ is none, so evt_npc_set_tribe read NULL and the game
   crashed as a Toadette's Trouble was taken, placement rows place_req_*_toadette) */
#define TOADETTE "\x83\x4C\x83\x6D\x83\x73\x83\x49\x8F\x97" /* キノピオ女 */
#define BOO "\x83\x65\x83\x8C\x83\x54"              /* テレサ */
#define PIANTA "\x83\x7D\x83\x74\x83\x42\x83\x41"   /* マフィア */

/* 90 or more from Paper Cut's other townsfolk (postgame_more_aurora.c's readers, battlex_aurora.c's merchant, the
 * newsletter's editor) and the game's own people: at 45 from them each stood in the other's talk, and the Pianta
 * stood on Don Pianta himself at his desk (placement rows, tests/port/testpass/place_*.json); the Toadettes out in the
 * open (Rogueport's by the fence's skulls and the merchant was lost among them, and nearer the steps the Goomba pacing
 * z 390 walked into her talk; Petalburg's at -60 120 stood in the stream's bed under the bridge, and
 * at 260 160 behind the front fence's posts) */
static const Requester kRequesters[] = {
    {"A Toad in Rogueport", "c_kinopio", TOAD, "KNP_S_1", "gor_01", 300, 0, 330},
    {"A Toadette in Rogueport", "c_kinopiko", TOADETTE, "KNF_S_1", "gor_01", -430, 0, 250},
    /* (Petalburg's Toad at 150 0 150 stood in one line with Koopa C toward the camera, the stand check, 12-05) */
    {"A Toad in Petalburg", "c_kinopio", TOAD, "KNP_S_1", "nok_00", 115, 0, 150},
    {"A Toadette in Petalburg", "c_kinopiko", TOADETTE, "KNF_S_1", "nok_00", 300, 0, 60},
    {"A Toad in Glitzville", "c_kinopio", TOAD, "KNP_S_1", "tou_01", 200, 0, 160},
    {"A Toad in Twilight Town", "c_kinopio", TOAD, "KNP_S_1", "usu_00", 150, 0, 150},
    {"A Boo in Creepy Steeple", "c_teresa", BOO, "S_1", "jin_00", -140, 20, 40},
    {"A Pianta in the Pianta Parlor", "c_m_buka", PIANTA, "S_1", "gor_03", -270, 155, -180},
};

typedef struct Named {
    const char* name;
    int id;
} Named;

static const Named kItems[] = {
    {"Mushroom", ITEM_MUSHROOM},       {"Super Shroom", ITEM_SUPER_SHROOM}, {"Honey Syrup", ITEM_HONEY_SYRUP},
    {"Maple Syrup", ITEM_MAPLE_SYRUP}, {"Fire Flower", ITEM_FIRE_FLOWER},   {"Ice Storm", ITEM_ICE_STORM},
    {"Thunder Rage", ITEM_THUNDER_RAGE}, {"POW Block", ITEM_POW_BLOCK},
};

static const Named kEnemies[] = {
    {"Goomba", UNIT_GOOMBA},         {"Paragoomba", UNIT_PARAGOOMBA}, {"Spiky Goomba", UNIT_SPIKY_GOOMBA},
    {"Koopa Troopa", UNIT_KOOPA_TROOPA}, {"Paratroopa", UNIT_PARATROOPA}, {"Fuzzy", UNIT_FUZZY},
    {"Bandit", UNIT_BANDIT},         {"Pale Piranha", UNIT_PALE_PIRANHA}, {"Cleft", UNIT_CLEFT},
    {"Boo", UNIT_BOO},
};

static const Named kBadges[] = {
    {"Close Call", ITEM_CLOSE_CALL}, {"Pretty Lucky", ITEM_PRETTY_LUCKY}, {"Happy Heart", ITEM_HAPPY_HEART},
    {"Happy Flower", ITEM_HAPPY_FLOWER}, {"Charge", ITEM_CHARGE}, {"Multibounce", ITEM_MULTIBOUNCE},
    {"Power Bounce", ITEM_POWER_BOUNCE}, {"Quake Hammer", ITEM_QUAKE_HAMMER},
};

typedef struct Place {
    const char* name;
    const char* map;
    int spot; /* a spot of its own for a hidden item (beside one of the game's NPCs' places) */
    int x, y, z;
} Place;

static const Place kPlaces[] = {
    {"Petal Meadows", "hei_00", 0, 0, 0, 0},
    {"Petalburg", "nok_00", 1, -260, 0, 130},
    {"Hooktail Castle", "gon_00", 0, 0, 0, 0},
    {"Boggly Woods", "win_00", 0, 0, 0, 0},
    {"The Great Tree", "mri_00", 1, 135, 0, -30},
    {"Glitzville", "tou_01", 1, 100, 0, 390},
    {"Twilight Town", "usu_00", 1, -180, 0, 40},
    {"Creepy Steeple", "jin_00", 1, -640, 0, 0},
    {"Keelhaul Key", "muj_00", 1, 1386, 35, 40},
    {"Poshley Heights", "pik_00", 1, -195, 0, 310},
    {"Fahr Outpost", "bom_02", 1, 120, 0, 225},
    {"Rogueport Sewers", "tik_01", 1, -65, 0, 105},
};

static const char* const kGreetings[] = {
    "Hello there!",
    "Oh, a hero! Just who I needed!",
    "Excuse me, do you have a moment?",
    "Psst! Over here!",
    "Hi! I'm so glad you came!",
    "Ahem. I have a favor to ask.",
    "Oh, thank goodness! Help!",
    "Good day to you!",
};

static const char* const kReasons[] = {
    "I'd do it myself, but I'm busy.",
    "It's for a friend.",
    "It's a long story.",
    "I'd owe you one!",
    "Please don't tell anyone.",
    "I just can't do it alone.",
    "It's very important to me.",
    "I've been waiting all day.",
};

static const char* const kThanks[] = {
    "Thank you so much!",
    "You're a real hero!",
    "I knew I could count on you!",
    "Wow, that was fast!",
    "You're the best!",
    "Thanks a bunch!",
    "I won't forget this!",
    "My hero!",
};

static const char* const kGoals[] = {"Bring an item", "Defeat enemies", "Reach a place", "Find a hidden item"};
static const char* const kRewards[] = {"Coins", "An item", "A badge"};

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

int portTroubleListCount(int list) {
    switch (list) {
    case PORT_TROUBLE_LIST_REQUESTERS: return COUNT(kRequesters);
    case PORT_TROUBLE_LIST_ITEMS: return COUNT(kItems);
    case PORT_TROUBLE_LIST_ENEMIES: return COUNT(kEnemies);
    case PORT_TROUBLE_LIST_PLACES: return COUNT(kPlaces);
    case PORT_TROUBLE_LIST_BADGES: return COUNT(kBadges);
    case PORT_TROUBLE_LIST_GREETINGS: return COUNT(kGreetings);
    case PORT_TROUBLE_LIST_REASONS: return COUNT(kReasons);
    case PORT_TROUBLE_LIST_THANKS: return COUNT(kThanks);
    case PORT_TROUBLE_LIST_GOALS: return COUNT(kGoals);
    case PORT_TROUBLE_LIST_REWARDS: return COUNT(kRewards);
    default: return 0;
    }
}

const char* portTroubleListName(int list, int i) {
    if (i < 0 || i >= portTroubleListCount(list)) {
        return "?";
    }
    switch (list) {
    case PORT_TROUBLE_LIST_REQUESTERS: return kRequesters[i].name;
    case PORT_TROUBLE_LIST_ITEMS: return kItems[i].name;
    case PORT_TROUBLE_LIST_ENEMIES: return kEnemies[i].name;
    case PORT_TROUBLE_LIST_PLACES: return portPlaceNameEnglish(kPlaces[i].name); /* (place_names.h) */
    case PORT_TROUBLE_LIST_BADGES: return kBadges[i].name;
    case PORT_TROUBLE_LIST_GREETINGS: return kGreetings[i];
    case PORT_TROUBLE_LIST_REASONS: return kReasons[i];
    case PORT_TROUBLE_LIST_THANKS: return kThanks[i];
    case PORT_TROUBLE_LIST_GOALS: return kGoals[i];
    case PORT_TROUBLE_LIST_REWARDS: return kRewards[i];
    default: return "?";
    }
}

const char* portTroublePlaceMap(int place) {
    return place >= 0 && place < COUNT(kPlaces) ? kPlaces[place].map : "";
}

int portTroublePlaceHasSpot(int place) {
    return place >= 0 && place < COUNT(kPlaces) && kPlaces[place].spot;
}

int portTroublePlaceOfMap(const char* map) {
    int i;
    for (i = 0; map != NULL && i < COUNT(kPlaces); i++) {
        if (strcmp(kPlaces[i].map, map) == 0) {
            return i;
        }
    }
    return -1;
}

/* --- the codes ---------------------------------------------------------------------------------------- */

static int inList(int v, int list) {
    return v >= 0 && v < portTroubleListCount(list);
}

int portTroubleNormalize(PortTrouble* t) {
    if (!inList(t->requester, PORT_TROUBLE_LIST_REQUESTERS) || !inList(t->goal, PORT_TROUBLE_LIST_GOALS) ||
        !inList(t->reward, PORT_TROUBLE_LIST_REWARDS) || !inList(t->greet, PORT_TROUBLE_LIST_GREETINGS) ||
        !inList(t->reason, PORT_TROUBLE_LIST_REASONS) || !inList(t->thanks, PORT_TROUBLE_LIST_THANKS)) {
        return 0;
    }
    switch (t->goal) {
    case PORT_TROUBLE_DELIVER:
    case PORT_TROUBLE_FIND:
        if (!inList(t->target, PORT_TROUBLE_LIST_ITEMS)) {
            return 0;
        }
        break;
    case PORT_TROUBLE_DEFEAT:
        if (!inList(t->target, PORT_TROUBLE_LIST_ENEMIES)) {
            return 0;
        }
        break;
    default:
        if (!inList(t->target, PORT_TROUBLE_LIST_PLACES)) {
            return 0;
        }
        break;
    }
    if (t->goal == PORT_TROUBLE_DEFEAT) {
        t->count = t->count < 1 ? 1 : t->count > PORT_TROUBLE_COUNT_MAX ? PORT_TROUBLE_COUNT_MAX : t->count;
    } else {
        t->count = 0;
    }
    if (t->goal == PORT_TROUBLE_FIND) {
        if (!inList(t->place, PORT_TROUBLE_LIST_PLACES)) {
            return 0;
        }
        t->spot = t->spot != 0;
        if (!t->spot) {
            if (!kPlaces[t->place].spot) {
                return 0; /* (no spot of its own: the editor places it where Mario stands) */
            }
            t->x = t->y = t->z = 0;
        } else if (abs(t->x) > PORT_TROUBLE_SPOT_MAX || abs(t->y) > PORT_TROUBLE_SPOT_MAX ||
                   abs(t->z) > PORT_TROUBLE_SPOT_MAX) {
            return 0;
        }
    } else {
        t->place = t->spot = t->x = t->y = t->z = 0;
    }
    if (t->reward == PORT_TROUBLE_COINS) {
        t->value = t->value < PORT_TROUBLE_COINS_MIN   ? PORT_TROUBLE_COINS_MIN
                   : t->value > PORT_TROUBLE_COINS_MAX ? PORT_TROUBLE_COINS_MAX
                                                       : t->value;
    } else if (!inList(t->value, t->reward == PORT_TROUBLE_ITEM ? PORT_TROUBLE_LIST_ITEMS : PORT_TROUBLE_LIST_BADGES)) {
        return 0;
    }
    return 1;
}

static void toBytes(const PortTrouble* t, unsigned char* b) {
    b[0] = 1; /* the layout's version */
    b[1] = (unsigned char)t->requester;
    b[2] = (unsigned char)t->goal;
    b[3] = (unsigned char)t->target;
    b[4] = (unsigned char)t->count;
    b[5] = (unsigned char)t->place;
    b[6] = (unsigned char)t->spot;
    b[7] = (unsigned char)(t->x & 0xFF);
    b[8] = (unsigned char)((t->x >> 8) & 0xFF);
    b[9] = (unsigned char)(t->y & 0xFF);
    b[10] = (unsigned char)((t->y >> 8) & 0xFF);
    b[11] = (unsigned char)(t->z & 0xFF);
    b[12] = (unsigned char)((t->z >> 8) & 0xFF);
    b[13] = (unsigned char)t->reward;
    b[14] = (unsigned char)t->value;
    b[15] = (unsigned char)t->greet;
    b[16] = (unsigned char)t->reason;
    b[17] = (unsigned char)t->thanks;
}

/* 0 when the bytes aren't a sound Trouble of this layout */
static int fromBytes(const unsigned char* b, PortTrouble* t) {
    if (b[0] != 1) {
        return 0;
    }
    t->requester = b[1];
    t->goal = b[2];
    t->target = b[3];
    t->count = b[4];
    t->place = b[5];
    t->spot = b[6];
    t->x = (short)(b[7] | (b[8] << 8));
    t->y = (short)(b[9] | (b[10] << 8));
    t->z = (short)(b[11] | (b[12] << 8));
    t->reward = b[13];
    t->value = b[14];
    t->greet = b[15];
    t->reason = b[16];
    t->thanks = b[17];
    return portTroubleNormalize(t);
}

static unsigned crc16(const unsigned char* b, int n) {
    unsigned crc = 0xFFFF;
    int i, k;
    for (i = 0; i < n; i++) {
        crc ^= (unsigned)b[i] << 8;
        for (k = 0; k < 8; k++) {
            crc = (crc & 0x8000) ? ((crc << 1) ^ 0x1021) : (crc << 1);
            crc &= 0xFFFF;
        }
    }
    return crc;
}

static const char kPrefix[] = "PCTROUBLE1:";
static const char kB64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
#define CODE_BYTES (PORT_TROUBLE_DEF_BYTES + 2)

int portTroubleEncode(const PortTrouble* in, char* out, int size) {
    PortTrouble t = *in;
    unsigned char b[CODE_BYTES];
    unsigned v = 0, crc;
    int bits = 0, n, i;
    if (!portTroubleNormalize(&t)) {
        return 0;
    }
    toBytes(&t, b);
    crc = crc16(b, PORT_TROUBLE_DEF_BYTES);
    b[PORT_TROUBLE_DEF_BYTES] = (unsigned char)(crc >> 8);
    b[PORT_TROUBLE_DEF_BYTES + 1] = (unsigned char)(crc & 0xFF);
    n = (int)strlen(kPrefix);
    if (size < n + (CODE_BYTES * 8 + 5) / 6 + 1) {
        return 0;
    }
    memcpy(out, kPrefix, (size_t)n);
    for (i = 0; i < CODE_BYTES; i++) {
        v = (v << 8) | b[i];
        bits += 8;
        while (bits >= 6) {
            out[n++] = kB64[(v >> (bits - 6)) & 63];
            bits -= 6;
        }
    }
    if (bits > 0) {
        out[n++] = kB64[(v << (6 - bits)) & 63];
    }
    out[n] = '\0';
    return n;
}

int portTroubleDecode(const char* text, PortTrouble* out) {
    unsigned char b[CODE_BYTES + 4];
    const char* at;
    unsigned v = 0;
    int bits = 0, n = 0;
    if (text == NULL || (at = strstr(text, kPrefix)) == NULL) {
        return 0;
    }
    for (at += strlen(kPrefix); *at != '\0'; at++) {
        const char* c;
        if (*at == ' ' || *at == '\n' || *at == '\r' || *at == '\t') {
            continue;
        }
        c = strchr(kB64, *at);
        if (c == NULL) {
            break; /* the code's end (other text after it) */
        }
        v = (v << 6) | (unsigned)(c - kB64);
        bits += 6;
        if (bits >= 8) {
            if (n >= CODE_BYTES) {
                return 0; /* too long */
            }
            b[n++] = (unsigned char)((v >> (bits - 8)) & 0xFF);
            bits -= 8;
        }
    }
    if (n != CODE_BYTES ||
        crc16(b, PORT_TROUBLE_DEF_BYTES) != ((unsigned)b[PORT_TROUBLE_DEF_BYTES] << 8 | b[PORT_TROUBLE_DEF_BYTES + 1])) {
        return 0;
    }
    return fromBytes(b, out);
}

int portTroubleEqual(const PortTrouble* a, const PortTrouble* b) {
    unsigned char x[PORT_TROUBLE_DEF_BYTES], y[PORT_TROUBLE_DEF_BYTES];
    PortTrouble s = *a, t = *b;
    if (!portTroubleNormalize(&s) || !portTroubleNormalize(&t)) {
        return 0;
    }
    toBytes(&s, x);
    toBytes(&t, y);
    return memcmp(x, y, sizeof(x)) == 0;
}

/* --- the page's summaries (UTF-8, the menu language) ---------------------------------------------------- */

static const char* targetName(const PortTrouble* t) {
    return portTroubleListName(t->goal == PORT_TROUBLE_DEFEAT  ? PORT_TROUBLE_LIST_ENEMIES
                               : t->goal == PORT_TROUBLE_REACH ? PORT_TROUBLE_LIST_PLACES
                                                               : PORT_TROUBLE_LIST_ITEMS,
                               t->target);
}

void portTroubleGoalText(const PortTrouble* t, char* out, int size) {
    const char* name = portTr(targetName(t));
    switch (t->goal) {
    case PORT_TROUBLE_DELIVER: snprintf(out, (size_t)size, portTr("Bring %s"), name); break;
    case PORT_TROUBLE_DEFEAT: snprintf(out, (size_t)size, portTr("Defeat %s x%d"), name, t->count); break;
    case PORT_TROUBLE_REACH: snprintf(out, (size_t)size, portTr("Go to %s"), name); break;
    default: snprintf(out, (size_t)size, portTr("Find %s"), name); break;
    }
}

void portTroubleRewardText(const PortTrouble* t, char* out, int size) {
    if (t->reward == PORT_TROUBLE_COINS) {
        snprintf(out, (size_t)size, portTr("%d coins"), t->value);
    } else {
        snprintf(out, (size_t)size, "%s",
                 portTr(portTroubleListName(t->reward == PORT_TROUBLE_ITEM ? PORT_TROUBLE_LIST_ITEMS
                                                                           : PORT_TROUBLE_LIST_BADGES,
                                            t->value)));
    }
}

/* --- <user>/troubles.txt -------------------------------------------------------------------------------- */

static void listPath(char* out, size_t size) {
    snprintf(out, size, "%s/troubles.txt", portSettingsUserPath());
}

int portTroubleFileRead(PortTrouble* out, int max) {
    char path[1024], line[512];
    int n = 0;
    FILE* f;
    listPath(path, sizeof(path));
    f = portFopen(path, "r");
    if (f == NULL) {
        return 0;
    }
    while (n < max && fgets(line, sizeof(line), f) != NULL) {
        if (line[0] != '#' && portTroubleDecode(line, &out[n])) {
            n++;
        }
    }
    fclose(f);
    return n;
}

int portTroubleFileWrite(const PortTrouble* list, int count) {
    char path[1024], code[64];
    int i;
    FILE* f;
    listPath(path, sizeof(path));
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return 0;
    }
    fprintf(f, "# Paper Cut's Player Troubles: Modes > Your Troubles (a code a line)\n");
    for (i = 0; i < count; i++) {
        if (portTroubleEncode(&list[i], code, (int)sizeof(code)) > 0) {
            fprintf(f, "%s\n", code);
        }
    }
    return portFileWriteClose(f, path);
}

/* --- where Mario stands (the game's frame keeps it for the page) ---------------------------------------- */

static volatile int sHereValid, sHerePlace, sHereX, sHereY, sHereZ;

int portTroubleHere(int* place, int* x, int* y, int* z) {
    if (!sHereValid) {
        return 0;
    }
    *place = sHerePlace;
    *x = sHereX;
    *y = sHereY;
    *z = sHereZ;
    return 1;
}

/* --- the game side -------------------------------------------------------------------------------------- */

#define CLIENT "pc_ptr_client"
#define HIDDEN "pc_ptr_hidden"
#define REWARD "pc_ptr_reward"
#define LIST_MAX 64  /* your Troubles kept (<user>/troubles.txt) */
#define BOARD_PAGE 4 /* the board's choice has room for 8 rows: the requests, 4 of these, More, Write, Close */

static int on(void) {
    int* v = portSettingsDeclare("player_troubles", 0, 0, 1);
    return v != NULL && *v != 0 && portLabOn("troubles") && !portStateSyncOn() && !portReplayActive();
}

static int gswByte(int i) {
    return swByteGet(i) & 0xFF;
}

/* the Trouble taken, from the save: 1 when one is and it's sound */
static int taken(PortTrouble* t) {
    unsigned char b[PORT_TROUBLE_DEF_BYTES];
    int i;
    if (gswByte(PORT_GSW_TROUBLE_STATE) != 1) {
        return 0;
    }
    for (i = 0; i < PORT_TROUBLE_DEF_BYTES; i++) {
        b[i] = (unsigned char)gswByte(PORT_GSW_TROUBLE_DEF + i);
    }
    return fromBytes(b, t);
}

static unsigned hashOf(const PortTrouble* t) {
    unsigned char b[PORT_TROUBLE_DEF_BYTES];
    toBytes(t, b);
    return crc16(b, PORT_TROUBLE_DEF_BYTES);
}

/* the Playbill's hook (player_trouble.h) */
void (*gPortTroublePlaybill)(int ev, unsigned hash);

unsigned portTroubleHash(const PortTrouble* t) {
    return hashOf(t);
}

void portTroubleTell(int ev, const PortTrouble* t) {
    if (gPortTroublePlaybill != NULL && t != NULL) {
        gPortTroublePlaybill(ev, hashOf(t));
    }
}

static int paid(unsigned hash) {
    const int n = gswByte(PORT_GSW_TROUBLE_PAID);
    int i;
    for (i = 0; i < n && i < PORT_TROUBLE_PAID_MAX; i++) {
        if ((unsigned)(gswByte(PORT_GSW_TROUBLE_PAID_LIST + 2 * i) << 8 | gswByte(PORT_GSW_TROUBLE_PAID_LIST + 2 * i + 1)) ==
            hash) {
            return 1;
        }
    }
    return 0;
}

static int goalMet(const PortTrouble* t) {
    switch (t->goal) {
    case PORT_TROUBLE_DELIVER: return pouchCheckItem((u32)kItems[t->target].id) > 0;
    case PORT_TROUBLE_DEFEAT: return gswByte(PORT_GSW_TROUBLE_DEFEATS) >= t->count;
    case PORT_TROUBLE_REACH: return (gswByte(PORT_GSW_TROUBLE_FLAGS) & 1) != 0;
    default: return swGet(PORT_GSWF_PLAYER_TROUBLE_FIRST) != 0;
    }
}

static const char* const kGoalNames[] = {"deliver", "defeat", "reach", "find"};

static unsigned sSerial; /* a Trouble taken or given up: the room's NPC and item asked for again */

static void take(const PortTrouble* t) {
    unsigned char b[PORT_TROUBLE_DEF_BYTES];
    char code[64];
    int i;
    toBytes(t, b);
    for (i = 0; i < PORT_TROUBLE_DEF_BYTES; i++) {
        swByteSet(PORT_GSW_TROUBLE_DEF + i, b[i]);
    }
    swByteSet(PORT_GSW_TROUBLE_FLAGS, 0);
    swByteSet(PORT_GSW_TROUBLE_DEFEATS, 0);
    swClear(PORT_GSWF_PLAYER_TROUBLE_FIRST);
    swByteSet(PORT_GSW_TROUBLE_STATE, 1);
    sSerial++;
    portTroubleEncode(t, code, (int)sizeof(code));
    printf("[trouble] taken: %s %s (requester %d in %s)\n", kGoalNames[t->goal], code, t->requester,
           kRequesters[t->requester].map);
    fflush(stdout);
}

/* --- the game's text: the menu language (English online and in replays), the game's encoding where it must
 * be (the JP release's Shift-JIS); the items' and enemies' names are the disc's own ---------------------- */

#ifdef PORT_MODS
static int sjis(void) {
    return PORT_GAME_ID[3] == 'J';
}

static const char* gt(const char* english) {
    if (portStateSyncOn() || portReplayActive()) {
        return english;
    }
    if (sjis()) {
        return portTrGameNoPlayAs(english);
    }
    if (portTrLanguage() == 5) { /* (the US and EU releases' font has no Japanese) */
        return english;
    }
    return portTrNoPlayAs(english);
}

/* a game message's text (an item's or enemy's name) as the messages here are written: the JP release's as it
 * is, else UTF-8; its tags left out */
static void discName(const char* tag, char* out, size_t size) {
    char raw[128];
    const char* text = tag != NULL ? msgSearch(tag) : NULL;
    size_t n = 0;
    if (text == NULL) {
        snprintf(out, size, "?");
        return;
    }
    for (; *text != '\0' && n + 1 < sizeof(raw); text++) {
        if (*text == '<') {
            while (*text != '\0' && *text != '>') {
                text++;
            }
            if (*text == '\0') {
                break;
            }
            continue;
        }
        if (*text != '\n') {
            raw[n++] = *text;
        }
    }
    raw[n] = '\0';
    if (sjis()) {
        snprintf(out, size, "%s", raw);
    } else {
        portTextFromGame(raw, out, size);
    }
}

static void itemName(int id, char* out, size_t size) {
    discName(id > 0 && id < BADGE_MAX ? itemDataTable[id].name : NULL, out, size);
}

static void targetText(const PortTrouble* t, char* out, size_t size) {
    if (t->goal == PORT_TROUBLE_DEFEAT) {
        const TattleEntry* e = battleGetUnitMonosiriPtr(kEnemies[t->target].id);
        discName(e != NULL ? e->enemyTag : NULL, out, size);
    } else if (t->goal == PORT_TROUBLE_REACH) {
        snprintf(out, size, "%s", gt(kPlaces[t->target].name));
    } else {
        itemName(kItems[t->target].id, out, size);
    }
}

static void goalShort(const PortTrouble* t, char* out, size_t size) {
    char name[96];
    targetText(t, name, sizeof(name));
    switch (t->goal) {
    case PORT_TROUBLE_DELIVER: snprintf(out, size, gt("Bring %s"), name); break;
    case PORT_TROUBLE_DEFEAT: snprintf(out, size, gt("Defeat %s x%d"), name, t->count); break;
    case PORT_TROUBLE_REACH: snprintf(out, size, gt("Go to %s"), name); break;
    default: snprintf(out, size, gt("Find %s"), name); break;
    }
}

static void goalSentence(const PortTrouble* t, char* out, size_t size) {
    char name[96];
    targetText(t, name, sizeof(name));
    switch (t->goal) {
    case PORT_TROUBLE_DELIVER: snprintf(out, size, gt("Please bring me %s."), name); break;
    case PORT_TROUBLE_DEFEAT: snprintf(out, size, gt("Please defeat %s for me, %d times."), name, t->count); break;
    case PORT_TROUBLE_REACH: snprintf(out, size, gt("Please go to %s for me."), name); break;
    default: snprintf(out, size, gt("I lost %s in %s. Please find it!"), name, gt(kPlaces[t->place].name)); break;
    }
}

static void rewardText(const PortTrouble* t, char* out, size_t size) {
    char name[96];
    if (t->reward == PORT_TROUBLE_COINS) {
        snprintf(out, size, gt("%d coins"), t->value);
        return;
    }
    itemName(t->reward == PORT_TROUBLE_ITEM ? kItems[t->value].id : kBadges[t->value].id, name, sizeof(name));
    snprintf(out, size, "%s", name);
}

/* kind 1: speech, laid out in pages; ends as given (<k> or <o>) */
static void setSpeech(const char* tag, const char* text) {
    portModsSetMessage(tag, sjis() ? text : portGameLayout(text, 30, 3));
}

/* a choice: the options, the last one the cancel (B) */
static void setChoice(const char* tag, const char* const* options, int n) {
    static char sChoice[768];
    int i, widest = 0, at;
    for (i = 0; i < n; i++) {
        /* (measured in the game's font, as cards_journey's choices: 13 a letter left "Not now" past its frame,
           J1 lab_troubles_touch_portrait) */
        const int w = (int)portModsMessageWidth(options[i]);
        if (w > widest) {
            widest = w;
        }
    }
    at = snprintf(sChoice, sizeof(sChoice), "<select 0 %d %d %d>", n - 1, widest + 110 > 400 ? 400 : widest + 110,
                  999); /* (the top 999: placed clear of the question, msgdrv.c portSelectPlace) */
    for (i = 0; i < n && at > 0 && at < (int)sizeof(sChoice); i++) {
        at += snprintf(sChoice + at, sizeof(sChoice) - (size_t)at, "\n%s", options[i]);
    }
    portModsSetMessage(tag, sChoice);
}
#endif /* (headless: no messages of Paper Cut's own; the game's error text stands in) */

/* --- the board ------------------------------------------------------------------------------------------ */

static PortTrouble sList[LIST_MAX];
static int sListCount;
static int sBoardPage; /* the board's page of Player Troubles (BOARD_PAGE a page) */
enum { BR_REQUESTS, BR_TROUBLE, BR_MORE, BR_WRITE, BR_CLOSE, BR_GIVEUP };
static int sBoardRow[8];   /* each row of the board's choice: BR_* */
static int sBoardIndex[8]; /* a BR_TROUBLE row's Trouble (sList) */

/* --- ratings: <user>/troubles_rated.txt, "<hash> <stars>" a line: how this device's player liked a Trouble
 * they finished (1 not really, 2 fine, 3 loved it). Local only: the board shows liked ones first. ------------- */

#define RATED_MAX 256
static unsigned sRatedHash[RATED_MAX];
static int sRatedStars[RATED_MAX];
static int sRatedCount, sRatedRead;

static void ratedPath(char* out, size_t size) {
    snprintf(out, size, "%s/troubles_rated.txt", portSettingsUserPath());
}

static void ratingsRead(void) {
    char p[1024], line[64];
    FILE* f;
    sRatedRead = 1;
    sRatedCount = 0;
    ratedPath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f == NULL) {
        return;
    }
    while (sRatedCount < RATED_MAX && fgets(line, sizeof(line), f) != NULL) {
        unsigned hash;
        int stars;
        if (line[0] != '#' && sscanf(line, "%x %d", &hash, &stars) == 2 && stars >= 1 && stars <= 3) {
            sRatedHash[sRatedCount] = hash;
            sRatedStars[sRatedCount++] = stars;
        }
    }
    fclose(f);
}

static int ratingOf(unsigned hash) {
    int i;
    if (!sRatedRead) {
        ratingsRead();
    }
    for (i = 0; i < sRatedCount; i++) {
        if (sRatedHash[i] == hash) {
            return sRatedStars[i];
        }
    }
    return 0;
}

static void rate(unsigned hash, int stars) {
    char p[1024];
    FILE* f;
    int i;
    if (!sRatedRead) {
        ratingsRead();
    }
    for (i = 0; i < sRatedCount && sRatedHash[i] != hash; i++) {
    }
    if (i == sRatedCount) {
        if (sRatedCount == RATED_MAX) {
            memmove(sRatedHash, sRatedHash + 1, sizeof(sRatedHash[0]) * (RATED_MAX - 1)); /* (the oldest goes) */
            memmove(sRatedStars, sRatedStars + 1, sizeof(sRatedStars[0]) * (RATED_MAX - 1));
            i = RATED_MAX - 1;
        } else {
            sRatedCount++;
        }
    }
    sRatedHash[i] = hash;
    sRatedStars[i] = stars;
    ratedPath(p, sizeof(p));
    f = portFileWriteOpen(p, "w"); /* (to .tmp, renamed over it once whole) */
    if (f != NULL) {
        fprintf(f, "# Player Troubles finished here and how they were liked: hash, 1-3\n");
        for (i = 0; i < sRatedCount; i++) {
            fprintf(f, "%04x %d\n", sRatedHash[i], sRatedStars[i]);
        }
        portFileWriteClose(f, p);
    }
    printf("[trouble] rated %04x: %d\n", hash, stars);
    fflush(stdout);
}

/* the board's order: those not done here first, the liked ones (a friend's, finished on another file) first */
static int boardRank(const PortTrouble* t) {
    const unsigned h = hashOf(t);
    return (paid(h) ? 8 : 0) + (3 - ratingOf(h));
}

static void listRead(void) {
    int i, j;
    sListCount = portTroubleFileRead(sList, LIST_MAX);
    for (i = 1; i < sListCount; i++) { /* (a stable insertion sort: the file's order within a rank) */
        const PortTrouble t = sList[i];
        const int r = boardRank(&t);
        for (j = i; j > 0 && boardRank(&sList[j - 1]) > r; j--) {
            sList[j] = sList[j - 1];
        }
        sList[j] = t;
    }
}

static USER_FUNC(evt_ptr_board_open) {
    (void)isFirstCall;
    (void)event;
    sBoardPage = 0;
    sRatedRead = 0;
    return EVT_RETURN_DONE;
}

/* out: 0 nothing for the board (the game's requests as they are), 1 the Player Troubles (or a way to write the
 * first one), 2 one is taken */
static USER_FUNC(evt_ptr_board) {
    PortTrouble t;
    int mode = 0, rows = 0;
    memset(&t, 0, sizeof(t));
    (void)isFirstCall;
    if (on()) {
        if (taken(&t)) {
            mode = 2;
        } else {
            listRead();
            mode = 1;
        }
    }
    if (mode == 2) {
        sBoardRow[rows++] = BR_REQUESTS;
        sBoardRow[rows++] = BR_GIVEUP;
        sBoardRow[rows++] = BR_CLOSE;
    } else if (mode == 1) {
        const int pages = (sListCount + BOARD_PAGE - 1) / BOARD_PAGE;
        int i;
        if (sBoardPage >= pages) {
            sBoardPage = 0;
        }
        sBoardRow[rows++] = BR_REQUESTS;
        for (i = sBoardPage * BOARD_PAGE; i < sListCount && i < (sBoardPage + 1) * BOARD_PAGE; i++) {
            sBoardIndex[rows] = i;
            sBoardRow[rows++] = BR_TROUBLE;
        }
        if (pages > 1) {
            sBoardRow[rows++] = BR_MORE;
        }
        sBoardRow[rows++] = BR_WRITE;
        sBoardRow[rows++] = BR_CLOSE;
    }
#ifdef PORT_MODS
    if (mode != 0) {
        static char sTitles[8][128];
        char text[512];
        const char* opts[8];
        int i;
        if (mode == 2) {
            char goal[128];
            goalShort(&t, goal, sizeof(goal));
            snprintf(text, sizeof(text), gt("Your Player Trouble: %s. What would you like to do?"), goal);
        } else if (sListCount == 0) {
            snprintf(text, sizeof(text), "%s",
                     gt("Player Troubles are posted here too: requests made by players. None are up yet. Would you "
                        "like to write one?"));
        } else {
            snprintf(text, sizeof(text), "%s",
                     gt("Player Troubles are posted here too: requests made by players. Which ones would you like "
                        "to read?"));
        }
        strncat(text, "<o>", sizeof(text) - strlen(text) - 1);
        setSpeech("pc_ptr_board", text);
        for (i = 0; i < rows; i++) {
            switch (sBoardRow[i]) {
            case BR_REQUESTS: opts[i] = gt("The Trouble Center's requests"); break;
            case BR_GIVEUP: opts[i] = gt("Give up the Player Trouble"); break;
            case BR_MORE: opts[i] = gt("More Player Troubles"); break;
            case BR_WRITE: opts[i] = gt("Write a request"); break;
            case BR_CLOSE: opts[i] = gt("Close"); break;
            default: {
                const PortTrouble* s = &sList[sBoardIndex[i]];
                const unsigned h = hashOf(s);
                char goal[112];
                goalShort(s, goal, sizeof(goal));
                if (paid(h)) {
                    snprintf(sTitles[i], sizeof(sTitles[i]), gt("%s (done)"), goal);
                } else if (ratingOf(h) == 3) {
                    snprintf(sTitles[i], sizeof(sTitles[i]), gt("%s (liked)"), goal);
                } else {
                    snprintf(sTitles[i], sizeof(sTitles[i]), "%s", goal);
                }
                opts[i] = sTitles[i];
                break;
            }
            }
        }
        setChoice("pc_ptr_board_sel", opts, rows);
    }
#endif
    printf("[trouble] board: %s (%d rows, page %d)\n",
           mode == 2   ? "one taken"
           : mode == 1 ? (sListCount > 0 ? "Player Troubles listed" : "none yet: write one")
                       : "none",
           rows, sBoardPage + 1);
    fflush(stdout);
    evtSetValue(event, event->args[0], mode);
    return EVT_RETURN_DONE;
}

/* in: the board's mode and the row picked; out: 0 the game's requests, 1 closed, 2 a Player Trouble's
 * details (its index next), 3 give up the one taken, 4 write a request, 5 the next page */
static USER_FUNC(evt_ptr_board_pick) {
    const int mode = evtGetValue(event, event->args[0]);
    const int pick = evtGetValue(event, event->args[1]);
    const int row = pick >= 0 && pick < 8 ? sBoardRow[pick] : BR_CLOSE;
    int action = 1, index = 0;
    (void)isFirstCall;
    (void)mode;
    switch (row) {
    case BR_REQUESTS: action = 0; break;
    case BR_GIVEUP: action = 3; break;
    case BR_WRITE: action = 4; break;
    case BR_MORE:
        action = 5;
        sBoardPage++;
        break;
    case BR_TROUBLE:
        action = 2;
        index = sBoardIndex[pick];
#ifdef PORT_MODS
        {
            const PortTrouble* t = &sList[index];
            char text[768], goal[256], reward[128];
            const char* opts[2];
            goalSentence(t, goal, sizeof(goal));
            rewardText(t, reward, sizeof(reward));
            snprintf(text, sizeof(text), "%s %s %s<p>", gt(kGreetings[t->greet]), goal, gt(kReasons[t->reason]));
            snprintf(text + strlen(text), sizeof(text) - strlen(text), gt("From: %s"), gt(kRequesters[t->requester].name));
            strncat(text, "<p>", sizeof(text) - strlen(text) - 1);
            snprintf(text + strlen(text), sizeof(text) - strlen(text), gt("Reward: %s"), reward);
            strncat(text, "<p>", sizeof(text) - strlen(text) - 1);
            strncat(text, gt("Take this Player Trouble?"), sizeof(text) - strlen(text) - 1);
            strncat(text, "<o>", sizeof(text) - strlen(text) - 1);
            setSpeech("pc_ptr_detail", text);
            opts[0] = gt("Take it");
            opts[1] = gt("Not now");
            setChoice("pc_ptr_take_sel", opts, 2);
            snprintf(text, sizeof(text), gt("You took the Player Trouble! Go see: %s."), gt(kRequesters[t->requester].name));
            strncat(text, "<k>", sizeof(text) - strlen(text) - 1);
            setSpeech("pc_ptr_taken", text);
        }
#endif
        break;
    default: action = 1; break;
    }
#ifdef PORT_MODS
    if (action == 3) {
        char text[256];
        snprintf(text, sizeof(text), "%s<k>", gt("You gave up the Player Trouble."));
        setSpeech("pc_ptr_gaveup", text);
    }
#endif
    evtSetValue(event, event->args[2], action);
    evtSetValue(event, event->args[3], index);
    return EVT_RETURN_DONE;
}

static USER_FUNC(evt_ptr_take) {
    const int i = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (i >= 0 && i < sListCount) {
        take(&sList[i]);
    }
    return EVT_RETURN_DONE;
}

static USER_FUNC(evt_ptr_giveup) {
    (void)isFirstCall;
    (void)event;
    swByteSet(PORT_GSW_TROUBLE_STATE, 0);
    sSerial++;
    printf("[trouble] given up\n");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* --- writing a request at the board: the game's own message and select windows, every word from the fixed
 * lists (nothing typed, so nothing to moderate; each player reads it in their own language) ----------------- */

enum { W_WHO, W_GOAL, W_TARGET, W_COUNT, W_PLACE, W_REWARD, W_VALUE, W_GREET, W_REASON, W_THANKS, W_READ };
#define W_PAGE 6 /* entries a page: with More and Back, the 8 rows the choice has */
static PortTrouble sDraft;
static int sWStep, sWPage;
static int sWRow[8]; /* each row: an entry (0..), -1 Back or Cancel, -2 More, -3 Post it, -4 Start over */
static const int kCounts[] = {1, 2, 3, 5, 10, 20};
static const int kCoins[] = {5, 10, 20, 30, 50, 100};
#define COUNTS ((int)(sizeof(kCounts) / sizeof(kCounts[0])))

/* the places a hidden item can be left at the board: those with a spot of their own */
static int spotPlace(int k) {
    int i, n = 0;
    for (i = 0; i < portTroubleListCount(PORT_TROUBLE_LIST_PLACES); i++) {
        if (portTroublePlaceHasSpot(i) && n++ == k) {
            return i;
        }
    }
    return -1;
}

static int wTargetList(void) {
    return sDraft.goal == PORT_TROUBLE_DEFEAT  ? PORT_TROUBLE_LIST_ENEMIES
           : sDraft.goal == PORT_TROUBLE_REACH ? PORT_TROUBLE_LIST_PLACES
                                               : PORT_TROUBLE_LIST_ITEMS;
}

static int wCount(int step) {
    switch (step) {
    case W_WHO: return portTroubleListCount(PORT_TROUBLE_LIST_REQUESTERS);
    case W_GOAL: return PORT_TROUBLE_GOALS;
    case W_TARGET: return portTroubleListCount(wTargetList());
    case W_COUNT: return COUNTS;
    case W_PLACE: {
        int n = 0;
        while (spotPlace(n) >= 0) {
            n++;
        }
        return n;
    }
    case W_REWARD: return PORT_TROUBLE_REWARDS;
    case W_VALUE:
        return sDraft.reward == PORT_TROUBLE_COINS  ? COUNTS
               : sDraft.reward == PORT_TROUBLE_ITEM ? portTroubleListCount(PORT_TROUBLE_LIST_ITEMS)
                                                    : portTroubleListCount(PORT_TROUBLE_LIST_BADGES);
    case W_GREET: return portTroubleListCount(PORT_TROUBLE_LIST_GREETINGS);
    case W_REASON: return portTroubleListCount(PORT_TROUBLE_LIST_REASONS);
    case W_THANKS: return portTroubleListCount(PORT_TROUBLE_LIST_THANKS);
    default: return 0;
    }
}

static void wSet(int step, int e) {
    switch (step) {
    case W_WHO: sDraft.requester = e; break;
    case W_GOAL:
        if (sDraft.goal != e) {
            sDraft.target = 0;
        }
        sDraft.goal = e;
        break;
    case W_TARGET: sDraft.target = e; break;
    case W_COUNT: sDraft.count = kCounts[e]; break;
    case W_PLACE:
        sDraft.place = spotPlace(e);
        sDraft.spot = 0;
        break;
    case W_REWARD:
        if (sDraft.reward != e) {
            sDraft.value = 0;
        }
        sDraft.reward = e;
        break;
    case W_VALUE: sDraft.value = sDraft.reward == PORT_TROUBLE_COINS ? kCoins[e] : e; break;
    case W_GREET: sDraft.greet = e; break;
    case W_REASON: sDraft.reason = e; break;
    case W_THANKS: sDraft.thanks = e; break;
    default: break;
    }
}

static int wNext(int step) {
    switch (step) {
    case W_TARGET:
        return sDraft.goal == PORT_TROUBLE_DEFEAT ? W_COUNT : sDraft.goal == PORT_TROUBLE_FIND ? W_PLACE : W_REWARD;
    case W_COUNT:
    case W_PLACE: return W_REWARD;
    default: return step + 1;
    }
}

static int wPrev(int step) {
    switch (step) {
    case W_WHO: return -1;
    case W_REWARD:
        return sDraft.goal == PORT_TROUBLE_DEFEAT ? W_COUNT : sDraft.goal == PORT_TROUBLE_FIND ? W_PLACE : W_TARGET;
    case W_PLACE: return W_TARGET;
    default: return step - 1;
    }
}

#ifdef PORT_MODS
static void wName(int step, int e, char* out, size_t size) {
    switch (step) {
    case W_WHO: snprintf(out, size, "%s", gt(kRequesters[e].name)); break;
    case W_GOAL: snprintf(out, size, "%s", gt(kGoals[e])); break;
    case W_TARGET:
        if (sDraft.goal == PORT_TROUBLE_DEFEAT) {
            const TattleEntry* t = battleGetUnitMonosiriPtr(kEnemies[e].id);
            discName(t != NULL ? t->enemyTag : NULL, out, size);
        } else if (sDraft.goal == PORT_TROUBLE_REACH) {
            snprintf(out, size, "%s", gt(kPlaces[e].name));
        } else {
            itemName(kItems[e].id, out, size);
        }
        break;
    case W_COUNT: snprintf(out, size, "%d", kCounts[e]); break;
    case W_PLACE: snprintf(out, size, "%s", gt(kPlaces[spotPlace(e)].name)); break;
    case W_REWARD: snprintf(out, size, "%s", gt(kRewards[e])); break;
    case W_VALUE:
        if (sDraft.reward == PORT_TROUBLE_COINS) {
            snprintf(out, size, gt("%d coins"), kCoins[e]);
        } else {
            itemName(sDraft.reward == PORT_TROUBLE_ITEM ? kItems[e].id : kBadges[e].id, out, size);
        }
        break;
    case W_GREET: snprintf(out, size, "%s", gt(kGreetings[e])); break;
    case W_REASON: snprintf(out, size, "%s", gt(kReasons[e])); break;
    case W_THANKS: snprintf(out, size, "%s", gt(kThanks[e])); break;
    default: snprintf(out, size, "?"); break;
    }
}

static const char* wQuestion(int step) {
    switch (step) {
    case W_WHO: return "Write a request for the board. Who is asking?";
    case W_GOAL: return "What's the job?";
    case W_TARGET:
        return sDraft.goal == PORT_TROUBLE_DEFEAT  ? "Which enemy?"
               : sDraft.goal == PORT_TROUBLE_REACH ? "Where should Mario go?"
               : sDraft.goal == PORT_TROUBLE_FIND  ? "Which item was lost?"
                                                   : "Which item should Mario bring?";
    case W_COUNT: return "How many times?";
    case W_PLACE: return "Where was it lost?";
    case W_REWARD: return "What's the reward?";
    case W_VALUE:
        return sDraft.reward == PORT_TROUBLE_COINS  ? "How many coins?"
               : sDraft.reward == PORT_TROUBLE_ITEM ? "Which item?"
                                                    : "Which badge?";
    case W_GREET: return "How does the request begin?";
    case W_REASON: return "And why?";
    case W_THANKS: return "And when the job is done?";
    default: return "";
    }
}
#endif

static USER_FUNC(evt_ptr_write_begin) {
    (void)isFirstCall;
    (void)event;
    memset(&sDraft, 0, sizeof(sDraft));
    sDraft.count = 1;
    sDraft.value = kCoins[1];
    sWStep = W_WHO;
    sWPage = 0;
    printf("[trouble] write: begin\n");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the step's question and choice, as messages pc_ptr_w_q / pc_ptr_w_sel */
static USER_FUNC(evt_ptr_write_ask) {
    int rows = 0;
    (void)isFirstCall;
    (void)event;
    if (sWStep == W_READ) {
        sWRow[rows++] = -3;
        sWRow[rows++] = -4;
        sWRow[rows++] = -1;
    } else {
        const int n = wCount(sWStep);
        const int pages = (n + W_PAGE - 1) / W_PAGE;
        int e;
        if (sWPage >= pages) {
            sWPage = 0;
        }
        for (e = sWPage * W_PAGE; e < n && e < (sWPage + 1) * W_PAGE; e++) {
            sWRow[rows++] = e;
        }
        if (pages > 1) {
            sWRow[rows++] = -2;
        }
        sWRow[rows++] = -1;
    }
#ifdef PORT_MODS
    {
        static char sNames[8][96];
        const char* opts[8];
        char text[1024];
        int i;
        if (sWStep == W_READ) {
            char goal[256], reward[128];
            PortTrouble t = sDraft;
            portTroubleNormalize(&t);
            goalSentence(&t, goal, sizeof(goal));
            rewardText(&t, reward, sizeof(reward));
            snprintf(text, sizeof(text), "%s %s %s<p>", gt(kGreetings[t.greet]), goal, gt(kReasons[t.reason]));
            snprintf(text + strlen(text), sizeof(text) - strlen(text), gt("From: %s"), gt(kRequesters[t.requester].name));
            strncat(text, "<p>", sizeof(text) - strlen(text) - 1);
            snprintf(text + strlen(text), sizeof(text) - strlen(text), gt("Reward: %s"), reward);
            strncat(text, "<p>", sizeof(text) - strlen(text) - 1);
            snprintf(text + strlen(text), sizeof(text) - strlen(text), "%s<p>", gt(kThanks[t.thanks]));
            strncat(text, gt("Post this request on the board?"), sizeof(text) - strlen(text) - 1);
        } else {
            snprintf(text, sizeof(text), "%s", gt(wQuestion(sWStep)));
        }
        strncat(text, "<o>", sizeof(text) - strlen(text) - 1);
        setSpeech("pc_ptr_w_q", text);
        for (i = 0; i < rows; i++) {
            switch (sWRow[i]) {
            case -1: opts[i] = gt(sWStep == W_WHO || sWStep == W_READ ? "Cancel" : "Back"); break;
            case -2: opts[i] = gt("More..."); break;
            case -3: opts[i] = gt("Post it"); break;
            case -4: opts[i] = gt("Start over"); break;
            default:
                wName(sWStep, sWRow[i], sNames[i], sizeof(sNames[i]));
                opts[i] = sNames[i];
                break;
            }
        }
        setChoice("pc_ptr_w_sel", opts, rows);
    }
#endif
    return EVT_RETURN_DONE;
}

/* in: the row picked; out: 1 go on asking, 0 done (pc_ptr_w_end says how) */
static USER_FUNC(evt_ptr_write_pick) {
    const int pick = evtGetValue(event, event->args[0]);
    const int row = pick >= 0 && pick < 8 ? sWRow[pick] : -1;
    const char* end = NULL;
    (void)isFirstCall;
    if (row == -2) {
        sWPage++;
    } else if (row == -4) {
        sWStep = W_WHO;
        sWPage = 0;
    } else if (row == -1) {
        sWStep = sWStep == W_READ ? -1 : wPrev(sWStep);
        sWPage = 0;
        if (sWStep < 0) {
            end = "You put the pen down. Nothing was posted.";
        }
    } else if (row == -3) {
        PortTrouble t = sDraft;
        if (!portTroubleNormalize(&t)) {
            end = "Something about the request didn't work out. Nothing was posted.";
        } else {
            int i, same = 0;
            sListCount = portTroubleFileRead(sList, LIST_MAX);
            for (i = 0; i < sListCount; i++) {
                same |= portTroubleEqual(&sList[i], &t);
            }
            if (same) {
                end = "That request is on the board already.";
            } else if (sListCount >= LIST_MAX) {
                end = "The board is full. Take a request down first: Start menu, Settings, Modes, Your Troubles.";
            } else {
                char code[64];
                sList[sListCount++] = t;
                if (portTroubleFileWrite(sList, sListCount)) {
                    portTroubleEncode(&t, code, (int)sizeof(code));
                    printf("[trouble] write: posted %s\n", code);
                    /* the Playbill (its hook, the Aurora build's): the first request made */
                    portTroubleTell(PORT_TROUBLE_EV_MADE, &t);
                    fflush(stdout);
                    end = "Your request is on the board! Share its code from the Start menu: Settings, Modes, "
                          "Your Troubles.";
                } else {
                    end = "The board couldn't be written. Nothing was posted.";
                }
            }
        }
        sWStep = -1;
    } else if (row >= 0) {
        wSet(sWStep, row);
        sWStep = wNext(sWStep);
        sWPage = 0;
    }
    if (sWStep < 0) {
        printf("[trouble] write: %s\n", end != NULL ? end : "done");
        fflush(stdout);
#ifdef PORT_MODS
        {
            char text[512];
            snprintf(text, sizeof(text), "%s<k>", gt(end != NULL ? end : "Done."));
            setSpeech("pc_ptr_w_end", text);
        }
#endif
    }
    evtSetValue(event, event->args[1], sWStep >= 0 ? 1 : 0);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(write_request)
    CALL(evt_ptr_write_begin)
    LOOP(0)
        CALL(evt_ptr_write_ask)
        CALL(evt_msg_print, 0, STRING("pc_ptr_w_q"), 0, 0)
        CALL(evt_msg_select, 0, STRING("pc_ptr_w_sel"))
        CALL(evt_msg_continue)
        CALL(evt_ptr_write_pick, LW(0), LW(5))
        IF_INT_EQUAL(LW(5), 0)
            BREAK_LOOP
        END_IF
    END_LOOP
    CALL(evt_msg_print, 0, STRING("pc_ptr_w_end"), 0, 0)
    RETURN
EVT_END()

EVT_BEGIN(portPlayerTroubleBoard)
    CALL(evt_ptr_board_open)
    LABEL(0)
    CALL(evt_ptr_board, LW(1))
    IF_INT_EQUAL(LW(1), 0)
        SET_VALUE(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_msg_print, 0, STRING("pc_ptr_board"), 0, 0)
    CALL(evt_msg_select, 0, STRING("pc_ptr_board_sel"))
    CALL(evt_msg_continue)
    CALL(evt_ptr_board_pick, LW(1), LW(0), LW(2), LW(3))
    IF_INT_EQUAL(LW(2), 5)
        GOTO(0)
    END_IF
    SWITCH(LW(2))
        CASE_EQUAL(0)
            CALL(evt_mario_key_onoff, 1)
            SET_VALUE(LW(0), 0)
            RETURN
        CASE_EQUAL(2)
            CALL(evt_msg_print, 0, STRING("pc_ptr_detail"), 0, 0)
            CALL(evt_msg_select, 0, STRING("pc_ptr_take_sel"))
            CALL(evt_msg_continue)
            IF_INT_EQUAL(LW(0), 0)
                CALL(evt_ptr_take, LW(3))
                CALL(evt_msg_print, 0, STRING("pc_ptr_taken"), 0, 0)
            END_IF
        CASE_EQUAL(3)
            CALL(evt_ptr_giveup)
            CALL(evt_msg_print, 0, STRING("pc_ptr_gaveup"), 0, 0)
        CASE_EQUAL(4)
            CALL_CHILD(write_request)
    END_SWITCH
    CALL(evt_mario_key_onoff, 1)
    SET_VALUE(LW(0), 1)
    RETURN
EVT_END()

/* --- the requester -------------------------------------------------------------------------------------- */

/* out: 0 nothing taken (a word of hello), 1 the goal not met yet, 2 met now: the reward's kind (-1 none: paid
 * before, or every reward of the file paid) and its coins or item */
static unsigned sRateHash; /* the Trouble just finished, for its rating */

static USER_FUNC(evt_ptr_talk) {
    PortTrouble t;
    int mode = 0, kind = -1, value = 0;
    (void)isFirstCall;
    memset(&t, 0, sizeof(t));
    if (on() && taken(&t) && strcmp(kRequesters[t.requester].map, gp->currentMapName) == 0) {
        mode = goalMet(&t) ? 2 : 1;
    }
    if (mode == 2) {
        const unsigned hash = hashOf(&t);
        const int n = gswByte(PORT_GSW_TROUBLE_PAID);
        if (t.goal == PORT_TROUBLE_DELIVER) {
            pouchRemoveItem((ItemType)kItems[t.target].id);
        }
        if (!paid(hash) && n < PORT_TROUBLE_PAID_MAX) {
            swByteSet(PORT_GSW_TROUBLE_PAID_LIST + 2 * n, (s32)(hash >> 8));
            swByteSet(PORT_GSW_TROUBLE_PAID_LIST + 2 * n + 1, (s32)(hash & 0xFF));
            swByteSet(PORT_GSW_TROUBLE_PAID, n + 1);
            kind = t.reward == PORT_TROUBLE_COINS ? 0 : 1;
            value = t.reward == PORT_TROUBLE_COINS ? t.value
                    : t.reward == PORT_TROUBLE_ITEM ? kItems[t.value].id
                                                    : kBadges[t.value].id;
        }
        swByteSet(PORT_GSW_TROUBLE_STATE, 0);
        sSerial++;
        sRateHash = hash;
        printf("[trouble] goal met: %s\n", kGoalNames[t.goal]);
        portTroubleTell(PORT_TROUBLE_EV_FINISHED, &t); /* (the Playbill's hook: a Trouble played to its end) */
        printf("[trouble] reward: %s %d%s\n", kind < 0 ? "none" : t.reward == PORT_TROUBLE_COINS ? "coins" : "item",
               value, kind < 0 ? " (paid before, or every reward paid)" : "");
        fflush(stdout);
    } else if (mode == 1) {
        printf("[trouble] not yet: %s (defeats %d)\n", kGoalNames[t.goal], gswByte(PORT_GSW_TROUBLE_DEFEATS));
        fflush(stdout);
    }
#ifdef PORT_MODS
    {
        char text[768];
        if (mode == 1) {
            char goal[256];
            goalSentence(&t, goal, sizeof(goal));
            snprintf(text, sizeof(text), "%s %s", gt(kGreetings[t.greet]), goal);
            if (t.goal == PORT_TROUBLE_DEFEAT) {
                strncat(text, " ", sizeof(text) - strlen(text) - 1);
                snprintf(text + strlen(text), sizeof(text) - strlen(text), gt("So far: %d of %d."),
                         gswByte(PORT_GSW_TROUBLE_DEFEATS), t.count);
            }
        } else if (mode == 2) {
            snprintf(text, sizeof(text), "%s ", gt(kThanks[t.thanks]));
            strncat(text,
                    gt(kind >= 0 ? "Here's your reward!"
                                 : "You were rewarded for this one before, so I have nothing more to give."),
                    sizeof(text) - strlen(text) - 1);
        } else {
            snprintf(text, sizeof(text), "%s",
                     gt("Hello! Have a look at the Trouble Center's board. Maybe a Player Trouble is waiting there."));
        }
        strncat(text, "<k>", sizeof(text) - strlen(text) - 1);
        setSpeech("pc_ptr_talk", text);
        if (mode == 2) {
            const char* opts[4];
            snprintf(text, sizeof(text), "%s<o>", gt("Was my request a fun one?"));
            setSpeech("pc_ptr_rate", text);
            opts[0] = gt("Loved it!");
            opts[1] = gt("It was fine.");
            opts[2] = gt("Not really.");
            opts[3] = gt("Rather not say.");
            setChoice("pc_ptr_rate_sel", opts, 4);
        }
    }
#endif
    evtSetValue(event, event->args[0], mode);
    evtSetValue(event, event->args[1], kind);
    evtSetValue(event, event->args[2], value);
    return EVT_RETURN_DONE;
}

/* in: the row picked of pc_ptr_rate_sel (Loved it, It was fine, Not really, B: rather not say) */
static USER_FUNC(evt_ptr_rate) {
    const int pick = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (pick >= 0 && pick <= 2) {
        rate(sRateHash, 3 - pick);
    }
#ifdef PORT_MODS
    {
        char text[256];
        snprintf(text, sizeof(text), "%s<k>", gt(pick >= 0 && pick <= 2 ? "I'll tell the Trouble Center!" : "Fair enough!"));
        setSpeech("pc_ptr_rated", text);
    }
#endif
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(client_talk)
    CALL(evt_ptr_talk, LW(0), LW(1), LW(2))
    CALL(evt_msg_print, 0, STRING("pc_ptr_talk"), 0, STRING(CLIENT))
    IF_INT_EQUAL(LW(0), 2)
        SWITCH(LW(1))
            CASE_EQUAL(0)
                CALL(evt_sub_get_coin, LW(2))
            CASE_EQUAL(1)
                CALL(evt_item_entry, STRING(REWARD), LW(2), 0, -1000, 0, ITEM_ENTRY_FIXED, -1, 0)
                CALL(evt_item_flag_on, STRING(REWARD), ITEM_FLAG_NO_TOUCH)
                CALL(evt_item_get_item, STRING(REWARD))
        END_SWITCH
        /* how the player liked it (this device's own mark: liked ones first on the board) */
        CALL(evt_msg_print, 0, STRING("pc_ptr_rate"), 0, STRING(CLIENT))
        CALL(evt_msg_select, 0, STRING("pc_ptr_rate_sel"))
        CALL(evt_msg_continue)
        CALL(evt_ptr_rate, LW(0))
        CALL(evt_msg_print, 0, STRING("pc_ptr_rated"), 0, STRING(CLIENT))
    END_IF
    RETURN
EVT_END()

static NpcSetupInfo sClientSetup[] = {
    {CLIENT, NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM, 0, NULL, NULL, client_talk},
    {NULL},
};

/* LW(0) the model, LW(1) the tribe, LW(2)-LW(4) the place, LW(5) its standing animation */
static EVT_BEGIN(client_spawn)
    CALL(evt_npc_entry, STRING(CLIENT), LW(0))
    CALL(evt_npc_set_tribe, STRING(CLIENT), LW(1))
    CALL(evt_npc_set_position, STRING(CLIENT), LW(2), LW(3), LW(4))
    CALL(evt_npc_setup, PTR(sClientSetup))
    CALL(evt_npc_set_anim, STRING(CLIENT), LW(5))
    RETURN
EVT_END()

/* LW(0) the item, LW(1)-LW(3) the spot (above it: it settles on the floor) */
static EVT_BEGIN(hidden_spawn)
    CALL(evt_item_entry, STRING(HIDDEN), LW(0), LW(1), LW(2), LW(3), ITEM_ENTRY_STAY,
         GSWF(PORT_GSWF_PLAYER_TROUBLE_FIRST), 0)
    RETURN
EVT_END()

/* --- the frame ------------------------------------------------------------------------------------------ */

static char sMap[16];
static int sAsked;
static unsigned sAskedSerial;

static void roomFrame(const PortTrouble* t) {
    EventEntry* e;
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sAsked = 0;
    }
    if (sAsked && sAskedSerial == sSerial) {
        return;
    }
    sAsked = 1;
    sAskedSerial = sSerial;
    if (t == NULL) {
        return;
    }
    if (strcmp(kRequesters[t->requester].map, sMap) == 0 && npcNameToPtr_NoAssert(CLIENT) == NULL &&
        npcGetTribe(kRequesters[t->requester].tribe) != NULL && /* (none: nobody stands, never a crash) */
        (e = evtEntry(client_spawn, 10, 0)) != NULL) {
        const Requester* r = &kRequesters[t->requester];
        e->lwData[0] = (EvtWord)r->model;
        e->lwData[1] = (EvtWord)r->tribe;
        e->lwData[2] = r->x;
        e->lwData[3] = r->y;
        e->lwData[4] = r->z;
        e->lwData[5] = (EvtWord)r->anim;
        printf("[trouble] requester %d set in %s\n", t->requester, sMap);
        fflush(stdout);
    }
    if (t->goal == PORT_TROUBLE_FIND && !swGet(PORT_GSWF_PLAYER_TROUBLE_FIRST) &&
        strcmp(kPlaces[t->place].map, sMap) == 0 && itemNameToPtr((char*)HIDDEN) == NULL &&
        (e = evtEntry(hidden_spawn, 10, 0)) != NULL) {
        const Place* p = &kPlaces[t->place];
        e->lwData[0] = kItems[t->target].id;
        e->lwData[1] = t->spot ? t->x : p->x;
        e->lwData[2] = (t->spot ? t->y : p->y) + 20;
        e->lwData[3] = t->spot ? t->z : p->z;
        printf("[trouble] hidden item set in %s at %d %d %d\n", sMap, (int)e->lwData[1], (int)e->lwData[2],
               (int)e->lwData[3]);
        fflush(stdout);
    }
}

static void testFrame(void);

void portPlayerTroubleFrame(void) {
    PortTrouble t;
    int have;
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        sHereValid = 0;
        /* (a map change, a file loaded, a battle: the room's NPCs and items may be new, even in a room of the same
           name (a save loaded where the requester stands lost them), so the room is asked again after it; the
           requester and the hidden item aren't set twice: roomFrame looks for them first) */
        sMap[0] = '\0';
        return;
    }
    if (!gp->inBattle && marioChkCtrl()) {
        MarioWork* mario = marioGetPtr();
        sHerePlace = portTroublePlaceOfMap(gp->currentMapName);
        sHereX = (int)mario->position.x;
        sHereY = (int)mario->position.y;
        sHereZ = (int)mario->position.z;
        sHereValid = 1;
    } else {
        sHereValid = 0;
    }
    if (gp->inBattle || seqCheckSeq() || marioStGetSystemLevel() != 0) {
        return;
    }
    testFrame();
    if (!on()) {
        return;
    }
    have = taken(&t);
    if (have && t.goal == PORT_TROUBLE_REACH && (gswByte(PORT_GSW_TROUBLE_FLAGS) & 1) == 0 &&
        strcmp(kPlaces[t.target].map, gp->currentMapName) == 0) {
        swByteSet(PORT_GSW_TROUBLE_FLAGS, gswByte(PORT_GSW_TROUBLE_FLAGS) | 1);
        printf("[trouble] goal reached: %s\n", gp->currentMapName);
        fflush(stdout);
    }
    roomFrame(have ? &t : NULL);
}

void portPlayerTroubleDefeated(int kind) {
    PortTrouble t;
    int n;
    if (!on() || !taken(&t) || t.goal != PORT_TROUBLE_DEFEAT || kEnemies[t.target].id != kind) {
        return;
    }
    n = gswByte(PORT_GSW_TROUBLE_DEFEATS);
    if (n < 255) {
        swByteSet(PORT_GSW_TROUBLE_DEFEATS, n + 1);
    }
    printf("[trouble] defeated: %d of %d\n", n + 1, t.count);
    fflush(stdout);
}

/* --- $TTYD_TROUBLE_TEST ---------------------------------------------------------------------------------- */

static void testFrame(void) {
    static int sDone;
    const char* kind = getenv("TTYD_TROUBLE_TEST");
    PortTrouble t, back, file[16];
    char code[64], bad[64];
    int goal, n;
    if (sDone || kind == NULL || *kind == '\0' || !marioChkCtrl()) {
        return;
    }
    sDone = 1;
    for (goal = 0; goal < PORT_TROUBLE_GOALS && strcmp(kGoalNames[goal], kind) != 0; goal++) {
    }
    if (goal == PORT_TROUBLE_GOALS) {
        printf("[trouble] test: no goal \"%s\" (deliver, defeat, reach, find)\n", kind);
        fflush(stdout);
        return;
    }
    /* made: the requester a Toad in Rogueport's plaza; the goals of the scenarios
     * (tests/port/testpass/trouble_*.json) */
    memset(&t, 0, sizeof(t));
    t.requester = 0;
    if (getenv("TTYD_TROUBLE_REQUESTER") != NULL) { /* (another requester's room and spot: the placement rows) */
        t.requester = atoi(getenv("TTYD_TROUBLE_REQUESTER"));
        t.requester = t.requester < 0 || t.requester >= COUNT(kRequesters) ? 0 : t.requester;
    }
    t.goal = goal;
    t.greet = 1;
    t.reason = 3;
    t.thanks = 2;
    switch (goal) {
    case PORT_TROUBLE_DELIVER: /* a Mushroom, for 10 coins */
        t.target = 0;
        t.reward = PORT_TROUBLE_COINS;
        t.value = 10;
        break;
    case PORT_TROUBLE_DEFEAT: /* a Goomba (the sewers'), for a Honey Syrup */
        t.target = 0;
        t.count = 1;
        t.reward = PORT_TROUBLE_ITEM;
        t.value = 2;
        break;
    case PORT_TROUBLE_REACH: /* Petalburg, for a Close Call */
        t.target = 1;
        t.reward = PORT_TROUBLE_BADGE;
        t.value = 0;
        break;
    default: /* a Mushroom hidden at Petalburg's own spot, for 20 coins */
        t.target = 0;
        t.place = 1;
        t.spot = 0;
        t.reward = PORT_TROUBLE_COINS;
        t.value = 20;
        break;
    }
    if (portTroubleEncode(&t, code, (int)sizeof(code)) == 0) {
        printf("[trouble] test: the Trouble couldn't be made\n");
        fflush(stdout);
        return;
    }
    printf("[trouble] made %s: %s\n", kind, code);
    /* exported: the code a line of troubles.txt, as the page's Save writes it */
    n = portTroubleFileRead(file, 15);
    file[n++] = t;
    printf("[trouble] exported: %s (%d in troubles.txt)\n", portTroubleFileWrite(file, n) ? "written" : "NOT written",
           n);
    /* imported: the code read back as typed (with spaces and a line break in it), and the file read back */
    snprintf(bad, sizeof(bad), "  %.*s \n%s ", 14, code, code + 14);
    printf("[trouble] imported: %s\n",
           portTroubleDecode(bad, &back) && portTroubleEqual(&back, &t) ? "the same Trouble" : "NOT the same");
    n = portTroubleFileRead(file, 16);
    printf("[trouble] file read back: %s\n", n > 0 && portTroubleEqual(&file[n - 1], &t) ? "the same Trouble" : "NOT");
    /* a code with one letter changed is refused (the check) */
    snprintf(bad, sizeof(bad), "%s", code);
    bad[strlen(bad) - 3] = bad[strlen(bad) - 3] == 'A' ? 'B' : 'A';
    printf("[trouble] a wrong code: %s\n", portTroubleDecode(bad, &back) ? "ACCEPTED" : "refused");
    fflush(stdout);
    take(&t);
}
