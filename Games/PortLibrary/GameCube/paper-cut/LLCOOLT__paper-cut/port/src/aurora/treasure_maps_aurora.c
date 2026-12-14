/* Weekly treasure maps (port/include/port/b2_adventure.h; the setting "treasure_maps", Experimental).
 *
 * Each calendar week (Monday to Sunday, the device's clock: side_jobs_aurora.c's sjWeek) the Rogueport shop's keeper
 * (gor_01's item shop: its ShopperData's talk hook, which the game runs before the keeper's own talk) shows a torn
 * map pinned by the counter: an X on one spot of a real room. The spots are on the walk between two of a room's ways
 * (the line the roguelike's area rooms walk Mario across, rogue_chapters_aurora.c: ground all the way, no ability
 * needed), in areas of chapters the file has finished, so every spot can be reached when its map is offered. The
 * week picks one from those this file can reach: the same spot for everyone at that point of the story that week.
 * The X is drawn on the Journal's map too (win_log.c calls portTreasureMapDisp beside the map's pins).
 *
 * In the spot's room, a hammer swing, a Spin Jump or a Spring Jump landing on it digs up the week's prize: coins at
 * once and an item that hops out of the ground. Near the spot a notice says the X is close. Once a week. */
#include "port/b2_adventure.h"
#include "port/side_jobs.h"
#include "side_jobs_int.h"
#include "port/achievements.h"
#include "port/discover.h"
#include "port/pause_settings.h"
#include "port/remake_worldmap.h"
#include "port/tr.h"
#include "data/item_data.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"

#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define KEY "treasure_maps"
#define DIG_REACH 48.0f   /* a hammer's or a landing's reach of the spot */
#define NEAR_REACH 160.0f /* the "close by" notice */

typedef struct Spot {
    const char* area;
    const char* map;
    const char* from; /* the room's ways: the spot is on the line between them, t of the way from the first */
    const char* to;
    float t;
    int story; /* offered from this story point (the area's chapter finished) */
} Spot;

/* off the wanted posters' bounties' places (wanted_posters_aurora.c: their t), so a dig never starts a fight */
static const Spot kSpots[] = {
    {"hei", "hei_03", "w_bero", "e_bero", 0.3f, STORY_STG1_END_TO_STAGE_2},
    {"hei", "hei_04", "w_bero", "e_bero", 0.65f, STORY_STG1_END_TO_STAGE_2},
    {"hei", "hei_05", "w_bero", "e_bero", 0.4f, STORY_STG1_END_TO_STAGE_2},
    {"win", "win_00", "w_bero", "e_bero", 0.75f, STORY_STG2_END_TO_GLITZVILLE},
    {"win", "win_04", "w_bero", "e_bero", 0.35f, STORY_STG2_END_TO_GLITZVILLE},
    {"mri", "mri_08", "e_bero", "w_bero", 0.65f, STORY_STG2_END_TO_GLITZVILLE},
    {"gra", "gra_00", "e_bero", "w_bero", 0.25f, STORY_STG4_END_OFF_TO_THE_KEYS},
    {"gra", "gra_00", "e_bero", "w_bero", 0.75f, STORY_STG4_END_OFF_TO_THE_KEYS},
    {"dou", "dou_00", "e_bero", "w_bero", 0.3f, STORY_STG5_END_THE_TRAIN_LEAVES},
    {"muj", "muj_05", "e_bero", "w_bero", 0.75f, STORY_STG5_END_THE_TRAIN_LEAVES},
    {"muj", "muj_03", "e_bero", "w_bero", 0.3f, STORY_STG5_END_THE_TRAIN_LEAVES},
    {"las", "las_00", "w_bero", "e_bero", 0.6f, STORY_STG8_END_AFTER_THE_BATTLE},
    {"las", "las_04", "w_bero", "e_bero", 0.3f, STORY_STG8_END_AFTER_THE_BATTLE},
};
#define SPOTS ((int)(sizeof(kSpots) / sizeof(kSpots[0])))

/* the prizes, one a week (the coins grow with the spot's chapter) */
static const int kPrizes[] = {
    ITEM_GOLD_BAR,    ITEM_ULTRA_SHROOM,  ITEM_JAMMIN_JELLY, ITEM_SHOOTING_STAR, ITEM_MAPLE_SYRUP,
    ITEM_LIFE_SHROOM, ITEM_THUNDER_RAGE,  ITEM_COURAGE_SHELL, ITEM_POWER_PUNCH,  ITEM_GOLD_BAR_X3,
};
#define PRIZES ((int)(sizeof(kPrizes) / sizeof(kPrizes[0])))

static int on(void) {
    return portSideJobOn(KEY);
}

static unsigned mix(unsigned v) {
    v ^= v >> 16;
    v *= 0x7FEB352Du;
    v ^= v >> 15;
    v *= 0x846CA68Bu;
    v ^= v >> 16;
    return v;
}

/* this week's spot for this file (-1: none it can reach yet) */
static int weekSpot(void) {
    const int story = swByteGet(0);
    int reach[SPOTS], n = 0, i;
    const char* forced = getenv("TTYD_TREASURE_SPOT"); /* (tests: this spot, in reach or not) */
    if (forced != NULL && forced[0] != '\0' && atoi(forced) >= 0 && atoi(forced) < SPOTS) {
        return atoi(forced);
    }
    for (i = 0; i < SPOTS; i++) {
        if (story >= kSpots[i].story) {
            reach[n++] = i;
        }
    }
    return n > 0 ? reach[mix((unsigned)sjWeek() * 2654435761u + 0x5452u) % (unsigned)n] : -1;
}

static int weekPrize(void) {
    return kPrizes[mix((unsigned)sjWeek() + 0x4D41u) % PRIZES];
}

static int weekCoins(int spot) {
    return spot < 0 ? 0 : 20 + 20 * (int)(kSpots[spot].story / 80);
}

static int dugThisWeek(void) {
    return sjWord(PORT_B2A_MAP_DUG) == ((sjWeek() + 1) & 0xFFFF);
}

static int seenThisWeek(void) {
    static int sTestSeen = -1;
    if (sTestSeen < 0) {
        const char* v = getenv("TTYD_TREASURE_SEEN"); /* (tests: this week's map as shown, without the shop's talk) */
        sTestSeen = v != NULL && v[0] == '1';
        if (sTestSeen) {
            printf("[treasure] test: this week's map as shown\n");
            fflush(stdout);
        }
    }
    if (sTestSeen) {
        return 1;
    }
    return sjWord(PORT_B2A_MAP_SEEN) == ((sjWeek() + 1) & 0xFFFF);
}

/* the map can be had: on, a spot in reach, and the keeper has shown it this week */
static int mapHeld(void) {
    return on() && weekSpot() >= 0 && seenThisWeek() && !dugThisWeek();
}

static void itemName(int item, char* out, size_t size) {
    const char* s = item > 0 ? msgSearch(itemDataTable[item].name) : NULL;
    char game[160];
    size_t n = 0;
    while (s != NULL && *s != '\0' && n + 1 < sizeof(game)) {
        if (*s == '<' && strchr(s, '>') != NULL) {
            s = strchr(s, '>') + 1;
            continue;
        }
        game[n++] = *s == '\n' ? ' ' : *s;
        s++;
    }
    game[n] = '\0';
    portTextFromGame(game, out, size);
}

/* the way a hit name says it leads (w_bero: west...) */
static const char* wayWord(const char* hit) {
    switch (hit != NULL ? hit[0] : '\0') {
    case 'w': return "west";
    case 'e': return "east";
    case 'n': return "north";
    default: return "south";
    }
}

static const char* fractionWord(float t) {
    return t < 0.42f ? "a third" : t < 0.58f ? "half" : "two thirds";
}

/* --- the keeper's talk ------------------------------------------------------------------------------------------- */

USER_FUNC(evt_tm_shop) {
    const int s = weekSpot();
    char text[900], line[400], place[96];
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (!on() || s < 0 || dugThisWeek()) {
        return EVT_RETURN_DONE;
    }
    if (sjPlaceName(kSpots[s].area, place, sizeof(place)) == NULL) {
        snprintf(place, sizeof(place), "%s", kSpots[s].map);
    }
    if (seenThisWeek()) {
        snprintf(text, sizeof(text), sjTr("This week's treasure map is still by the counter. The X is in %s."), place);
        sjSay("pc_tm_text", text, "<k>");
        evtSetValue(event, event->args[0], 1);
        return EVT_RETURN_DONE;
    }
    sjSetWord(PORT_B2A_MAP_SEEN, (sjWeek() + 1) & 0xFFFF);
    portDiscoverUsed(KEY);
    snprintf(text, sizeof(text),
             sjTr("See the torn map pinned by the counter? That's this week's treasure map. The X marks a spot in %s."),
             place);
    snprintf(line, sizeof(line), sjTr("Come in by the %s way, and it's about %s of the way across."),
             sjTr(wayWord(kSpots[s].from)), sjTr(fractionWord(kSpots[s].t)));
    snprintf(text + strlen(text), sizeof(text) - strlen(text), "<p>%s<p>%s", line,
             sjTr("Swing your hammer there, or land a Spin Jump on it, and what's buried is yours. I've marked it on "
                  "your Journal's map too."));
    sjSay("pc_tm_text", text, "<k>");
    printf("[treasure] week %d: the map shown, %s (%s t %.2f)\n", sjWeek(), kSpots[s].map, kSpots[s].from, kSpots[s].t);
    fflush(stdout);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

EVT_BEGIN(portTreasureMapShopTalk)
    CALL(evt_tm_shop, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_msg_print, 0, STRING("pc_tm_text"), 0, STRING("me"))
    END_IF
    SET_VALUE(LW(0), 0)
    RETURN
EVT_END()

/* --- the dig ----------------------------------------------------------------------------------------------------- */

static Vec sSpotPos;
static int sSpotHere = -1; /* the spot in this room, found on the ground (-1 none) */
static int sNearSaid;

static void findSpot(void) {
    const int s = weekSpot();
    Vec from, to, p;
    float hx, hy, hz, dist = 600.0f, nx, ny, nz;
    sSpotHere = -1;
    sNearSaid = 0;
    if (s < 0 || strcmp(gp->currentMapName, kSpots[s].map) != 0 || hitNameToPtr(kSpots[s].from) == NULL ||
        hitNameToPtr(kSpots[s].to) == NULL) {
        return;
    }
    hitObjGetPos(kSpots[s].from, &from);
    hitObjGetPos(kSpots[s].to, &to);
    p.x = from.x + (to.x - from.x) * kSpots[s].t;
    p.z = from.z + (to.z - from.z) * kSpots[s].t;
    p.y = from.y + (to.y - from.y) * kSpots[s].t + 30.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, p.x, p.y, p.z, 0.0f, -1.0f, 0.0f) == NULL ||
        ny < 0.5f) {
        printf("[treasure] %s: no ground at the spot\n", kSpots[s].map);
        fflush(stdout);
        return;
    }
    p.y = hy;
    sSpotPos = p;
    sSpotHere = s;
    printf("[treasure] the X in %s at %.0f %.0f %.0f\n", kSpots[s].map, p.x, p.y, p.z);
    fflush(stdout);
    {
        /* (tests: Mario set on the X, to swing the hammer there) */
        const char* go = getenv("TTYD_TREASURE_GOTO");
        MarioWork* mario = marioGetPtr();
        if (go != NULL && go[0] == '1' && mario != NULL) {
            mario->position = p;
            printf("[treasure] test: Mario set on the X\n");
            fflush(stdout);
        }
    }
}

static void dig(void) {
    const int item = weekPrize(), coins = weekCoins(sSpotHere);
    char name[96], line[300];
    sjSetWord(PORT_B2A_MAP_DUG, (sjWeek() + 1) & 0xFFFF);
    pouchAddCoin(coins);
    itemEntry(sSpotPos.x, sSpotPos.y + 10.0f, sSpotPos.z, "pc_tm_prize", item, ITEM_ENTRY_LAUNCH, -1, NULL);
    psndSFXOn("SFX_VOICE_MARIO_FIND1");
    itemName(item, name, sizeof(name));
    snprintf(line, sizeof(line), sjTr("Treasure! You dug up %d coins and one %s."), coins, name);
    sjNotice(line);
    portAchievementCounterAdd("treasure_maps", 1);
    printf("[treasure] week %d: dug up in %s (%d coins, item %d)\n", sjWeek(), gp->currentMapName, coins, item);
    fflush(stdout);
    sSpotHere = -1;
}

void portTreasureMapsFrame(void) {
    static char sMap[16];
    MarioWork* mario;
    float dx, dz, d;
    int motion;
    if (gp == NULL) {
        return;
    }
    if (on() && weekSpot() >= 0 && !dugThisWeek() && !seenThisWeek()) {
        static unsigned sTick;
        if ((++sTick % 300) == 0) {
            portDiscoverReady(KEY);
        }
    }
    if (gp->inBattle || seqCheckSeq()) {
        return;
    }
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sSpotHere = -2; /* (found once Mario is free in the room) */
    }
    if (!mapHeld()) {
        return;
    }
    if (sSpotHere == -2) {
        if (!marioChkCtrl()) {
            return;
        }
        findSpot();
    }
    if (sSpotHere < 0 || (mario = marioGetPtr()) == NULL) {
        return;
    }
    dx = mario->position.x - sSpotPos.x;
    dz = mario->position.z - sSpotPos.z;
    d = sqrtf(dx * dx + dz * dz);
    if (!sNearSaid && d < NEAR_REACH && marioChkCtrl()) {
        sNearSaid = 1;
        sjNotice(sjTr("The treasure map's X is close by!"));
    }
    motion = (int)mario->currMotionId;
    if (d < DIG_REACH && fabsf(mario->position.y - sSpotPos.y) < 40.0f &&
        (motion == MARIO_MOTION_HAMMER || motion == MARIO_MOTION_HAMMER_2 || motion == MARIO_MOTION_HIP ||
         motion == MARIO_MOTION_HIP_2 || motion == MARIO_MOTION_JABARA)) {
        dig();
    }
}

/* --- the Journal's map ------------------------------------------------------------------------------------------- */

void portTreasureMapDisp(float mx, float my) {
    const int s = mapHeld() ? weekSpot() : -1;
    float x, y;
    if (s < 0 || !portLogAreaDot(kSpots[s].area, &x, &y)) {
        return;
    }
    if (portRemakeWorldMapOn()) {
        portRemakeWorldMapFromGame(x, y, &x, &y);
    }
    x += mx + 14.0f; /* (beside the place's dot, clear of Mario's marker on it) */
    y += my + 18.0f;
    /* the game's own map (the Magical Map's picture, small) with the red X on it in the game's font, edged (a flat
       cream square with an X read as a close button) */
    winIconInit();
    winIconSet(itemDataTable[ITEM_MAGICAL_MAP].icon_id, (Vec){x + 11.0f, y - 11.0f, 0.0f}, (Vec){0.55f, 0.55f, 0.55f},
               (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    winFontInit();
    winFontSetEdge((Vec){x + 4.0f, y - 1.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, (GXColor){0xD0, 0x20, 0x18, 0xFF}, "X");
}

const PortPgText kTreasureTexts[] = {
    {"pc_tm_text", "A map<k>", 1},
};
const int kTreasureTextCount = (int)(sizeof(kTreasureTexts) / sizeof(kTreasureTexts[0]));
