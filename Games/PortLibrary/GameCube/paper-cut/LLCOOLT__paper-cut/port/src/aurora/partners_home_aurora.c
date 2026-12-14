/* Partners at home after the story (port/include/port/partners_home.h). */
#include "port/partners_home.h"
#include "port/labs.h"
#include "port/discover.h"
#include "port/mode_leave.h"
#include "port/postgame_extra.h"
#include "port/settings.h"
#include "port/world_people.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

/* port/include/port/gameplus.h's (not included: its PORT_LOADOUT_COUNT and modes.h's clash): the tracker's list */
int portCollectibleAt(int i, const char** map, int* sprite, int* found);

int portPartnersHomeOn(void) {
    const int* v = portSettingsDeclare("partners_home", 0, 0, 1);
    /* (its Experimental tag too: $TTYD_LABS=none turns it off) */
    return portLabOn("partners_home") && v != NULL && *v != 0;
}

static const struct {
    const char* name;
    const char* map;
    const char* model;
    const char* anim;
    const char* tribe; /* the game's own (npc_data.c): a person needs one (evt_npc_setup reads it) */
    float ax, az;
    const char* lines[3]; /* under half the world found, more, all */
} kHome[8] = {
    {NULL, NULL, NULL, NULL, NULL, 0, 0, {NULL, NULL, NULL}},
    {"pc_home_1", "gor_02", "c_pkr", "PKR_S_1",
     "\x83\x4E\x83\x8A\x83\x58\x83\x60\x81\x5B\x83\x6B" /* クリスチーヌ */, -250.0f, 75.0f,
     {"The Professor has me sorting notes all day. Honestly, I'd rather be out exploring with you!",
      "We've found so much since the Door! Our notes could fill a whole new book.",
      "Every last treasure... We really did it all, Mario. I'm so proud of us!"}},
    {"pc_home_2", "nok_01", "c_pnk", "PNK_S_1",
     "\x83\x6D\x83\x52\x83\x5E\x83\x8D\x83\x45" /* ノコタロウ */, 0.0f, 100.0f,
     {"I'm fixing up the house. It's nice to be home, but I miss the road.",
      "Folks here keep asking about our adventures. I tell them about the dragon every time!",
      "You found everything out there? Wow. I'm really glad I came along, Mario."}},
    {"pc_home_3", "gor_00", "c_bomt_n", "S_1",
     "\x83\x54\x83\x93\x83\x5F\x81\x5B\x83\x58" /* サンダース */, 0.0f, 150.0f,
     {"Ahoy, lad! I come down to the harbour to watch the ships. The sea still calls to an old sailor.",
      "To the island and back again, eh? We've had a fine voyage, you and I.",
      "Every treasure found! My dear wife would have loved to hear this tale."}},
    {"pc_home_4", "tou_01", "c_babyyoshi", "PYS_S_1",
     "\x83\x88\x83\x62\x83\x56\x81\x5B" /* ヨッシー */, 0.0f, 150.0f,
     {"This town's still the best! The crowd remembers me, you know. The champ and his buddy!",
      "Everybody wants to hear about the big final fight. I tell them I did most of the work!",
      "You found EVERYTHING? Even I can't top that. ...OK, maybe I can. Let's go see!"}},
    {"pc_home_5", "win_03", "c_windy", "PWD_S_1",
     "\x83\x4E\x83\x89\x83\x45\x83\x5F" /* クラウダ */, 0.0f, 0.0f,
     {"Darling! The woods are so peaceful now. Perfect for rehearsing my next performance.",
      "Our adventures would make a marvellous play, dear. I'd star, naturally. You'd be in it too!",
      "Every last treasure? Bravo, darling! A standing ovation for you!"}},
    {"pc_home_6", "usu_00", "c_vivian", "PTR_S_1",
     "\x83\x72\x83\x72\x83\x41\x83\x93" /* ビビアン */, 0.0f, 100.0f,
     {"This town is so quiet. I like it here. Nobody here calls me names.",
      "My sisters keep asking where I go. I tell them I'm with my best friend.",
      "You found everything... I knew you could, Mario. Thank you for taking me along."}},
    {"pc_home_7", "gor_03", "c_tyutyu", "PCH_S_1",
     "\x83\x60\x83\x85\x83\x60\x83\x85\x83\x8A\x81\x5B\x83\x69" /* チュチュリーナ */, 100.0f, 100.0f,
     {"Hello, sweetie. I hear this side of town has a few treasures. Purely professional interest.",
      "You're keeping busy, I see. A treasure hunter after my own heart.",
      "Every treasure taken already? Hmph! You leave a girl nothing to steal, Mario."}},
};

/* each one's own spot, picked by hand from the room's collision and stills from the way in (the placement rows,
 * tests/port/testpass/place_*.json): x y z and the way it faces (90 east, 270 west); spot 0: the search from the
 * anchor above. The search alone stood Bobbery on the docked ship's deck (y 114, out of reach), Vivian between two
 * doors and a villager, Koops in the middle of the path by the bridge, and found no spot at all for Yoshi in
 * Glitzville's open plaza. */
static const struct {
    int spot;
    float x, y, z;
    int ry;
} kSpot[8] = {
    {0, 0, 0, 0, 0},
    {1, -150.0f, 0.0f, 25.0f, 270},  /* Goombella: by Frankly's house, the east side's street */
    {1, 150.0f, 0.0f, -100.0f, 270}, /* Koops: before the houses, off the path to the bridge */
    {1, 350.0f, 15.0f, -230.0f, 270}, /* Bobbery: the harbour's pier, watching the ships */
    {1, 450.0f, 10.0f, 250.0f, 270}, /* Yoshi: Glitzville's east side, by the juice bar */
    {1, 290.0f, 0.0f, 40.0f, 0},     /* Flurrie: the glade's east nook toward her house (the search stood her mid-path) */
    {1, -300.0f, 0.0f, 0.0f, 90},    /* Vivian: by the west house, off the doors */
    {1, 125.0f, 0.0f, 125.0f, 90},   /* Ms. Mowz: the west side's street */
};

static int sJoin; /* the partner asked along at the talk's end */

/* how much of the world is found: 0 under half the Star Pieces and Shine Sprites, 1 more, 2 all */
static int tier(void) {
    const char* m;
    int i, sprite, found, all = 0, got = 0;
    for (i = 0; portCollectibleAt(i, &m, &sprite, &found); i++) {
        all++;
        got += found != 0;
    }
    return all == 0 || got * 2 < all ? 0 : got < all ? 1 : 2;
}

static int homeWanted(int id) {
    const PouchData* p = pouchGetPtr();
    return portPartnersHomeOn() && p != NULL && swByteGet(0) >= STORY_STG8_END_AFTER_THE_BATTLE &&
           (p->partyData[id].flags & POUCH_PARTY_FLAG_JOINED) != 0 && !(p->partyData[id].flags & POUCH_PARTY_FLAG_AWAY) &&
           marioGetParty() != id && sJoin != id && portModeLeaveName() == NULL;
}

static int homeStep(int id, int step, int answer, char* line, int lineSize, char* rows, int rowsSize, int* made) {
    if (step == 0) {
        const int t = tier();
        snprintf(line, (size_t)lineSize, "%s", kHome[id].lines[t]);
        snprintf(rows, (size_t)rowsSize, "Come along!|See you later");
        portDiscoverUsed("partners_home");
        printf("[home] %s talks (tier %d)\n", kHome[id].name, t);
        fflush(stdout);
        return 1;
    }
    if (answer == 0) {
        sJoin = id;
        snprintf(line, (size_t)lineSize, "%s", "Let's go!");
        printf("[home] %s joins Mario\n", kHome[id].name);
    } else {
        snprintf(line, (size_t)lineSize, "%s", "See you around, Mario!");
        if (id == 4) {
            /* Glitzville calls him by his ring name (the Yoshi kid does): translate, then swap the name in */
            char tr[200], tail[64];
            char* m;
            snprintf(tr, sizeof(tr), "%s", portPgTr(line));
            m = strstr(tr, "Mario");
            if (m != NULL) {
                snprintf(tail, sizeof(tail), "%s", m + 5);
                snprintf(m, sizeof(tr) - (size_t)(m - tr), "Gonzales%s", tail);
            }
            snprintf(line, (size_t)lineSize, "%s", tr);
            *made = 1;
        }
    }
    fflush(stdout);
    return 0;
}

void portPartnersHomeInit(void) {
    int i;
    for (i = 1; i < 8; i++) {
        PortPerson p;
        memset(&p, 0, sizeof(p));
        p.name = kHome[i].name;
        p.map = kHome[i].map;
        p.model = kHome[i].model;
        p.anim = kHome[i].anim;
        p.tribe = kHome[i].tribe;
        p.ax = kSpot[i].spot ? kSpot[i].x : kHome[i].ax;
        p.az = kSpot[i].spot ? kSpot[i].z : kHome[i].az;
        p.spot = kSpot[i].spot;
        p.ay = kSpot[i].y;
        p.ry = kSpot[i].ry;
        p.wanted = homeWanted;
        p.step = homeStep;
        p.id = i;
        portPeopleAdd(&p);
    }
}

void portPartnersHomeFrame(void) {
    static int sTold;
    if (!sTold && portPartnersHomeOn() && gp != NULL && swByteGet(0) >= STORY_STG8_END_AFTER_THE_BATTLE) {
        sTold = 1;
        portDiscoverReady("partners_home");
    }
    if (sJoin == 0 || gp == NULL || gp->inBattle || !marioChkCtrl() || marioStGetSystemLevel() != 0) {
        return;
    }
    portPeopleRemove(kHome[sJoin].name);
    marioPartyKill(); /* (as the modes put a partner out: glitz_career_aurora.c) */
    marioPartyEntry((PartyId)sJoin);
    printf("[home] %s is out with Mario\n", kHome[sJoin].name);
    fflush(stdout);
    sJoin = 0;
}
