/* The roguelike's tour map (docs/ROGUELIKE.md, "The tour"): the run's route, drawn as the game's own maps are, in
 * the game's window, font and item pictures. Each floor is a column of one to three stops in up to three lanes
 * (top, middle, bottom); from a stop the way goes on to the same lane or a neighbouring one in the next column.
 * After each floor's reward the map opens on the next column and the player picks a stop they can reach: up and
 * down (or left and right) and A on a controller or the keyboard, the mouse's pointer and click or a tap. A stop
 * makes its floor a fight, a tough fight, a shop, a Toad inn, an event or a treasure chest; the bosses, the inns
 * before them and the chapter areas are the plan's own, a column of one. The map comes from the seed with draws of
 * its own, so a seed (the daily run, versus, race) is the same tour for everyone; the lanes taken are kept in the
 * run file (RogueMetaRun.lane). */
#include "rogue_internal.h"
#include "port/date_seed.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/mode_hud.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/rogue.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "mario/mario_pouch.h"
#include "system.h"

#include <demo/DEMOPad.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { STOP_NONE, STOP_FIGHT, STOP_ELITE, STOP_SHOP, STOP_INN, STOP_EVENT, STOP_TREASURE, STOP_AREA, STOP_BOSS,
       STOPS };

typedef struct Stop {
    unsigned char kind;  /* STOP_* (STOP_NONE: no stop in that lane) */
    unsigned char event; /* an event stop's EVENT_* */
} Stop;

static Stop sStop[ROGUE_MAX_FLOORS + 1][3];
static int sFloors;


static int stopCount(int f) {
    return (sStop[f][0].kind != 0) + (sStop[f][1].kind != 0) + (sStop[f][2].kind != 0);
}

/* the lane taken on floor f (0-2), or -1 */
static int taken(int f) {
    const int l = f >= 1 && f <= ROGUE_MAX_FLOORS ? (int)rogueMetaRun()->lane[f] - 1 : -1;
    return l >= 0 && l < 3 ? l : -1;
}

/* a stop of floor f can be reached from the one taken before it */
static int reachable(int f, int lane) {
    const int from = f > 1 ? taken(f - 1) : 1;
    if (lane < 0 || lane > 2 || sStop[f][lane].kind == STOP_NONE) {
        return 0;
    }
    return from < 0 || abs(lane - from) <= 1;
}

static int stopOfKind(int kind) {
    switch (kind) {
    case ROGUE_ELITE:
        return STOP_ELITE;
    case ROGUE_SHOP:
        return STOP_SHOP;
    case ROGUE_EVENT:
        return STOP_EVENT;
    case ROGUE_REST:
        return STOP_INN;
    case ROGUE_TREASURE:
        return STOP_TREASURE;
    case ROGUE_AREA:
        return STOP_AREA;
    case ROGUE_BOSS:
        return STOP_BOSS;
    default:
        return STOP_FIGHT;
    }
}

static int kindOfStop(int stop) {
    switch (stop) {
    case STOP_ELITE:
        return ROGUE_ELITE;
    case STOP_SHOP:
        return ROGUE_SHOP;
    case STOP_EVENT:
        return ROGUE_EVENT;
    case STOP_INN:
        return ROGUE_REST;
    case STOP_TREASURE:
        return ROGUE_TREASURE;
    default:
        return ROGUE_BATTLE;
    }
}

/* a free stop's kind by weight: fights 46, tough fights 14 (Easy 8, encore 1 ten more), events 20, shops 10, inns
   10; no tough fight or inn before floor 3 */
static int drawKind(PortSeedRand* r, int f, int difficulty) {
    const unsigned elite = f < 3 ? 0u : (difficulty == ROGUE_EASY ? 8u : 14u) + (rogueEncore() >= 1 ? 10u : 0u);
    const unsigned inn = f < 3 ? 0u : 10u;
    unsigned x = portSeedRandNext(r, 46u + elite + 20u + 10u + inn);
    if (x < 46u) {
        return STOP_FIGHT;
    }
    x -= 46u;
    if (x < elite) {
        return STOP_ELITE;
    }
    x -= elite;
    if (x < 20u) {
        return STOP_EVENT;
    }
    x -= 20u;
    return x < 10u ? STOP_SHOP : STOP_INN;
}

static int special(int k) {
    return k == STOP_SHOP || k == STOP_INN || k == STOP_ELITE;
}

void rogueRoutePlan(unsigned seed, int floors, int difficulty) {
    RogueMetaRun* m = rogueMetaRun();
    PortSeedRand r;
    int f, l, lastEvent = -1;
    char line[256];
    size_t used;
    sFloors = floors;
    memset(sStop, 0, sizeof(sStop));
    portSeedRandInit(&r, seed ^ 0x70C2u);
    for (f = 1; f <= floors; f++) {
        const int base = rogueFloorBaseKindAt(f);
        const int forced = taken(f) < 0 && (m->kind[f] != 0 || rogueMetaForced(f)); /* (tests: $TTYD_ROGUE_FLOORS) */
        const int act = (f - 1) % 10;
        const int treasure = floors > 5 ? act == 3 : f == 3;
        int n, lanes[3], k;
        if (f == 1 || base != ROGUE_BATTLE || forced) {
            sStop[f][1].kind = (unsigned char)stopOfKind(forced ? m->kind[f] : base);
            sStop[f][1].event = m->event[f];
            portSeedRandNext(&r, 2); /* (a draw a column all the same: a forced one moves nothing after it) */
            continue;
        }
        n = f == 2 ? 2 : treasure ? 3 : 2 + (int)portSeedRandNext(&r, 2);
        if (n == 2) {
            lanes[0] = 0;
            lanes[1] = 2;
        } else {
            lanes[0] = 0;
            lanes[1] = 1;
            lanes[2] = 2;
        }
        for (k = 0; k < n; k++) {
            const int lane = lanes[k];
            int kind, tries;
            if (treasure && lane == 1) {
                sStop[f][1].kind = STOP_TREASURE; /* (the act's middle: a chest every way reaches) */
                portSeedRandNext(&r, 2);
                continue;
            }
            for (tries = 0; tries < 12; tries++) {
                int clash = 0, j;
                kind = drawKind(&r, f, difficulty);
                for (j = 0; j < 3; j++) {
                    clash |= sStop[f][j].kind == kind; /* (a column's stops all differ) */
                }
                /* (no shop, inn or tough fight twice in a row along a way) */
                for (j = lane - 1; j <= lane + 1; j++) {
                    clash |= j >= 0 && j <= 2 && special(kind) && sStop[f - 1][j].kind == kind;
                }
                if (!clash) {
                    break;
                }
            }
            sStop[f][lane].kind = (unsigned char)kind;
            if (kind == STOP_EVENT) {
                int e = (int)portSeedRandNext(&r, (unsigned)rogueMetaEventCount());
                if (e == lastEvent) {
                    e = (e + 1) % rogueMetaEventCount();
                }
                sStop[f][lane].event = (unsigned char)e;
                lastEvent = e;
            }
        }
    }
    /* each act holds a shop: one of its free columns' stops made one when none came */
    for (f = 1; f <= floors; f += 10) {
        int g, shop = 0, cand[10], n = 0;
        for (g = f; g < f + 10 && g <= floors; g++) {
            for (l = 0; l < 3; l++) {
                shop |= sStop[g][l].kind == STOP_SHOP;
            }
            if (stopCount(g) >= 2 && g > 2) {
                cand[n++] = g;
            }
        }
        if (!shop && n > 0) {
            const int g2 = cand[portSeedRandNext(&r, (unsigned)n)];
            const int lane = sStop[g2][0].kind != STOP_TREASURE ? 0 : 2;
            sStop[g2][lane].kind = STOP_SHOP;
        }
    }
    /* the route taken so far (a continued run): a stop shown as the kind its floor was made */
    for (f = 1; f <= floors; f++) {
        const int t = taken(f);
        if (t >= 0) {
            if (sStop[f][t].kind == STOP_NONE || (m->kind[f] != 0 && sStop[f][t].kind != stopOfKind(m->kind[f]))) {
                sStop[f][t].kind = (unsigned char)stopOfKind(m->kind[f] != 0 ? m->kind[f] : rogueFloorBaseKindAt(f));
            }
        }
    }
    used = (size_t)snprintf(line, sizeof(line), "[rogue] tour:");
    for (f = 1; f <= floors && used < sizeof(line) - 16; f++) {
        used += (size_t)snprintf(line + used, sizeof(line) - used, " %d", sStop[f][0].kind * 100 + sStop[f][1].kind * 10 +
                                                                              sStop[f][2].kind);
    }
    printf("%s\n", line);
    fflush(stdout);
}

int rogueRouteChosen(int floor) {
    return taken(floor) >= 0;
}

/* the stop of floor (lane) chosen: its floor made so */
static void apply(int f, int lane) {
    RogueMetaRun* m = rogueMetaRun();
    const Stop* s = &sStop[f][lane];
    m->lane[f] = (unsigned char)(lane + 1);
    if (rogueFloorBaseKindAt(f) == ROGUE_BATTLE && m->kind[f] == 0 && s->kind != STOP_FIGHT) {
        m->kind[f] = (unsigned char)kindOfStop(s->kind);
        m->event[f] = s->event;
        rogueFloorSetKind(f, m->kind[f]);
    }
    printf("[rogue] tour: floor %d, lane %d, stop %d (floor kind %d)\n", f, lane, s->kind, rogueFloorKindAt(f));
    fflush(stdout);
}

/* --- the window --- */

static int sUp, sFloor, sCursor, sFrames, sLook; /* sLook: the stop already chosen (a sitting's start): look, go on */
static int sAutoPick = -2;
static PortUiOpen sUi;
static float sX0, sTop, sW, sH; /* as last drawn (the pointer's hit tests) */
static int sCol0, sCols;         /* the act's first floor and its columns */

#define ROUTE_H 318.0f
#define LANE_DY 54.0f
#define BOX_Y0 150.0f

static float colX(int f) {
    /* (room for the hand left of the first column, inside the frame: at 66 it lay across the panel's left edge in
       every first act, r62_adfix14 w01) */
    const float in = 80.0f;
    return sCols <= 1 ? 0.0f : sX0 + in + (sW - 2.0f * in) * (float)(f - sCol0) / (float)(sCols - 1);
}

static float laneY(int lane) {
    return sTop - 72.0f - LANE_DY - LANE_DY * (float)(lane - 1);
}

static void layout(void) {
    const float bottom = portModeHudBottom();
    const float under = bottom > 0.0f ? 240.0f - bottom * 480.0f - 10.0f : BOX_Y0;
    const float half = portUiSafeHalfWidth();
    sW = 2.0f * half - 24.0f;
    sW = sW > 600.0f ? 600.0f : sW;
    sX0 = -sW * 0.5f;
    sTop = under < BOX_Y0 ? under : BOX_Y0;
    sH = ROUTE_H;
    sCol0 = (sFloor - 1) / 10 * 10 + 1;
    sCols = sFloors - sCol0 + 1;
    sCols = sCols > 10 ? 10 : sCols;
}

static u16 stopIcon(int f, int kind) {
    switch (kind) {
    case STOP_ELITE:
        return itemDataTable[ITEM_FRIGHT_MASK].icon_id;
    case STOP_SHOP:
        return itemDataTable[ITEM_COIN].icon_id;
    case STOP_INN:
        return itemDataTable[ITEM_SLEEPY_SHEEP].icon_id;
    case STOP_EVENT:
        return itemDataTable[ITEM_MYSTERY].icon_id;
    case STOP_TREASURE:
        return itemDataTable[ITEM_GOLD_BAR].icon_id;
    case STOP_AREA:
        return itemDataTable[ITEM_MAGICAL_MAP].icon_id;
    case STOP_BOSS:
        /* a star (the Crystal Stars' own pictures are their key items' models, no icon) */
        return itemDataTable[ITEM_SHOOTING_STAR].icon_id;
    default:
        return itemDataTable[ITEM_HAMMER].icon_id;
    }
}

static const char* stopName(int kind) {
    switch (kind) {
    case STOP_ELITE:
        return "A tough fight";
    case STOP_SHOP:
        return "A shop";
    case STOP_INN:
        return "A Toad inn";
    case STOP_EVENT:
        return "Something odd";
    case STOP_TREASURE:
        return "A treasure chest";
    case STOP_AREA:
        return "On location";
    case STOP_BOSS:
        return "A Crystal Star boss";
    default:
        return "A fight";
    }
}

static const char* stopNote(int kind) {
    switch (kind) {
    case STOP_ELITE:
        return "Stronger foes from deeper in the Pit: twice the coins, and a better pick after.";
    case STOP_SHOP:
        return "A merchant's stand: wares for coins.";
    case STOP_INN:
        return "Stay the night (HP and FP back) or train (a pick of partners and upgrades).";
    case STOP_EVENT:
        return "Who knows? A fountain, a game of chance, a stranger with an offer...";
    case STOP_TREASURE:
        return "A treasure chest: choose one of three badges, rarer than the depth's.";
    case STOP_AREA:
        return "On location: a few rooms of one of the chapters, its foes, and its boss.";
    case STOP_BOSS:
        return "The act's last stage: one of the Crystal Star bosses.";
    default:
        return "A fight with the Pit's foes of this depth, then a pick of one of three.";
    }
}

/* the reachable stops in lane order: their lanes, how many */
static int choices(int out[3]) {
    int n = 0, l;
    for (l = 0; l < 3; l++) {
        if (sLook ? l == taken(sFloor) : reachable(sFloor, l)) {
            out[n++] = l;
        }
    }
    return n;
}

static void dots(float ax, float ay, float bx, float by, unsigned rgba, float size) {
    const int n = 6;
    int i;
    for (i = 1; i < n; i++) {
        const float t = (float)i / (float)n;
        const float x = ax + (bx - ax) * t, y = ay + (by - ay) * t;
        portUiFlat(x - size * 0.5f, y + size * 0.5f, size, size, rgba, size * 0.5f);
    }
}

static void disp(CameraId cam, void* param) {
    const u32 seed = portRandState(); /* (the game's font takes random numbers per letter) */
    char title[96], line[96];
    float a01;
    u8 a;
    int f, l, c;
    (void)cam;
    (void)param;
    sUi.sound = 1;
    a01 = portUiDialogFade(&sUi, sUp, sX0, sTop, sW, sH, 0);
    a = (u8)(255.0f * a01);
    if (a == 0) {
        portRandSetState(seed);
        return;
    }
    snprintf(title, sizeof(title), "%s", portUiGameFormat("The tour: act %d", (sFloor - 1) / 10 + 1));
    portUiTitleTab(0.0f, sTop + 14.0f, portUiMeasure(title, 0.75f) + 60.0f, title, a);
    /* the floors' numbers over their columns */
    for (f = sCol0; f < sCol0 + sCols; f++) {
        snprintf(line, sizeof(line), "%d", f);
        portUiText(colX(f), sTop - 24.0f, 0.55f, portUiFade(f == sFloor ? PORT_UI_GOLD : PORT_UI_DIM, a01),
                   PORT_UI_CENTRE, 0.0f, line);
    }
    /* the ways: dotted as the game's world map's, the route taken solid red, the ways on from here grey */
    for (f = sCol0; f < sCol0 + sCols - 1; f++) {
        for (l = 0; l < 3; l++) {
            int l2;
            if (sStop[f][l].kind == STOP_NONE) {
                continue;
            }
            for (l2 = l - 1; l2 <= l + 1; l2++) {
                int onRoute, ahead;
                if (l2 < 0 || l2 > 2 || sStop[f + 1][l2].kind == STOP_NONE) {
                    continue;
                }
                onRoute = taken(f) == l && taken(f + 1) == l2 && f + 1 < sFloor + (sLook ? 1 : 0);
                ahead = f + 1 >= sFloor && (f + 1 > sFloor || taken(f) == l || (f + 1 == sFloor && taken(f) < 0));
                dots(colX(f), laneY(l), colX(f + 1), laneY(l2),
                     portUiFade(onRoute ? PORT_UI_RED : ahead ? 0x8C8C8CFFu : 0xD0D0D0FFu, a01), onRoute ? 6.0f : 4.0f);
            }
        }
    }
    /* the stops */
    {
        int list[3];
        const int n = choices(list);
        const int focus = n > 0 ? list[sCursor < n ? sCursor : 0] : 1;
        for (f = sCol0; f < sCol0 + sCols; f++) {
            for (l = 0; l < 3; l++) {
                const int kind = sStop[f][l].kind;
                const int past = f < sFloor;
                const int onRoute = taken(f) == l;
                const int here = f == sFloor && l == focus;
                Vec pos;
                float fade;
                if (kind == STOP_NONE) {
                    continue;
                }
                pos.x = colX(f);
                pos.y = laneY(l);
                pos.z = 0.0f;
                if (here) {
                    portUiKey(pos.x - 25.0f, pos.y + 25.0f, 50.0f, 50.0f, 1, a);
                }
                if (past && onRoute) {
                    portUiFlat(pos.x - 22.0f, pos.y + 22.0f, 44.0f, 44.0f, portUiFade(0xF2D8D8FFu, a01), 22.0f);
                }
                fade = past && !onRoute ? 0.3f : f == sFloor && !here && !(sLook ? onRoute : reachable(f, l)) ? 0.35f
                                                                                                             : 1.0f;
                iconDispGxAlpha(&pos, ICON_DISP_2D, stopIcon(f, kind), (u8)((float)a * fade), here ? 0.8f : 0.62f);
            }
        }
        /* the hand at the focused stop, its name and what it is under the map */
        if (n > 0) {
            const float lx = sX0 + 24.0f, ly = sTop - sH + 84.0f;
            portUiCursor(colX(sFloor) - 40.0f, laneY(focus)); /* (its middle 26 in from the frame) */
            c = sStop[sFloor][focus].kind;
            snprintf(line, sizeof(line), "%s", portUiGameText(stopName(c)));
            portUiText(lx, ly, 0.75f, portUiFade(PORT_UI_GOLD, a01), PORT_UI_SQUEEZE, sW * 0.5f, line);
            snprintf(line, sizeof(line), "%s", portUiGameFormat("Floor %d of %d", sFloor, sFloors));
            portUiText(sX0 + sW - 24.0f, ly, 0.62f, portUiFade(PORT_UI_DIM, a01), PORT_UI_RIGHT, 0.0f, line);
            portUiText(lx, ly - 26.0f, 0.62f, portUiFade(PORT_UI_INK, a01), 0, sW - 48.0f,
                       portUiGameText(stopNote(c)));
            portUiText(sX0 + sW - 24.0f, sTop - sH + 26.0f, 0.6f, portUiFade(PORT_UI_HEAD, a01), PORT_UI_RIGHT, 0.0f,
                       portUiGameText(sLook || n == 1 ? (sFloor == 1 && !sLook ? "{A} Curtain up!" : "{A} Go on")
                                                      : "{A} Go this way"));
        }
    }
    portRandSetState(seed);
}

void rogueRouteOpen(int floor) {
    int list[3], n, i;
    if (floor < 1 || floor > sFloors || portRogueNetFollowing()) {
        return;
    }
    sFloor = floor;
    sLook = taken(floor) >= 0;
    n = choices(list);
    sCursor = 0;
    for (i = 0; i < n; i++) {
        if (list[i] == 1) {
            sCursor = i; /* (straight on: the middle when it can be reached) */
        }
    }
    if (!sLook && taken(floor - 1) >= 0) {
        for (i = 0; i < n; i++) {
            if (list[i] == taken(floor - 1)) {
                sCursor = i; /* (straight on: the lane Mario is in) */
            }
        }
    }
    sFrames = 0;
    sUp = 1;
    layout();
    printf("[rogue] tour map up on floor %d (%d stops to reach%s)\n", floor, n, sLook ? ", looking" : "");
    fflush(stdout);
}

int rogueRouteUp(void) {
    return sUp;
}

int portRogueRouteUp(void) {
    return portRogueActive() && sUp;
}

void rogueRouteClose(void) {
    sUp = 0;
}

static void go(int i, const char* how) {
    int list[3];
    const int n = choices(list);
    if (n == 0) {
        sUp = 0;
        return;
    }
    i = i < 0 || i >= n ? 0 : i;
    if (!sLook) {
        apply(sFloor, list[i]);
    }
    printf("[rogue] tour map: on (%s)\n", how);
    fflush(stdout);
    sUp = 0;
}

/* tests: $TTYD_ROGUE_ROUTE=<stop names in order of liking> (fight, tough, shop, inn, odd, treasure), else the first
   reachable stop straight on */
static int autoChoice(void) {
    const char* want = getenv("TTYD_ROGUE_ROUTE");
    static const char* kNames[STOPS] = {"", "fight", "tough", "shop", "inn", "odd", "treasure", "area", "boss"};
    int list[3], n = choices(list), i, best = sCursor, bestAt = 1 << 30;
    for (i = 0; want != NULL && i < n; i++) {
        const char* at = strstr(want, kNames[sStop[sFloor][list[i]].kind]);
        if (at != NULL && (int)(at - want) < bestAt) {
            bestAt = (int)(at - want);
            best = i;
        }
    }
    return best;
}

int rogueRouteChoiceAt(int i, float* gx, float* gy) {
    int list[3];
    const int n = choices(list);
    if (!sUp) {
        return 0;
    }
    i = i < 0 ? n - 1 : i;
    if (i >= n) {
        return 0;
    }
    *gx = colX(sFloor);
    *gy = laneY(list[i]);
    return 1;
}

void rogueRouteFrame(void) {
    int list[3], n, i, point;
    u32 trg;
    float gx, gy;
    if (!sUp) {
        if (sUi.live || sUi.closing) {
            dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL); /* (closing: the map fades out with it) */
        }
        return;
    }
    layout();
    n = choices(list);
    if (sAutoPick == -2) {
        sAutoPick = rogueTestPick();
    }
    sFrames++;
    if (sAutoPick >= 0 && sFrames >= sAutoPick) {
        go(autoChoice(), "test");
        dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
        return;
    }
    if (sFrames <= ROGUE_OPEN_GUARD) { /* (opening: no press goes on unseen) */
        dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
        return;
    }
    trg = portMenuButtons(0, keyGetButtonTrg(0));
    /* the stick (the keyboard's arrows and WASD) as the d-pad; up and down along the column, left and right too */
    trg |= ((keyGetDirTrg(0) & DEMO_STICK_UP) ? PAD_BUTTON_UP : 0u) |
           ((keyGetDirTrg(0) & DEMO_STICK_DOWN) ? PAD_BUTTON_DOWN : 0u) |
           ((keyGetDirTrg(0) & DEMO_STICK_LEFT) ? PAD_BUTTON_LEFT : 0u) |
           ((keyGetDirTrg(0) & DEMO_STICK_RIGHT) ? PAD_BUTTON_RIGHT : 0u);
    if (n > 1 && (trg & (PAD_BUTTON_UP | PAD_BUTTON_LEFT))) {
        sCursor = (sCursor + n - 1) % n;
        portUiSfx(PORT_UI_SFX_MOVE);
    } else if (n > 1 && (trg & (PAD_BUTTON_DOWN | PAD_BUTTON_RIGHT))) {
        sCursor = (sCursor + 1) % n;
        portUiSfx(PORT_UI_SFX_MOVE);
    } else if (trg & PAD_BUTTON_A) {
        portUiSfx(PORT_UI_SFX_OK);
        go(sCursor, "A");
        dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
        return;
    }
    /* the mouse's pointer and click, a finger's tap: a stop it can reach (none in a replay: the pointer isn't
       recorded) */
    point = portReplayActive() ? 0 : portMenuPoint(&gx, &gy);
    if (point != 0) {
        for (i = 0; i < n; i++) {
            if (fabsf(gx - colX(sFloor)) < 30.0f && fabsf(gy - laneY(list[i])) < 27.0f) {
                if (point == 1) {
                    sCursor = i;
                    portUiSfx(PORT_UI_SFX_OK);
                    go(i, "pointer");
                    dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
                    return;
                }
                if (sCursor != i) {
                    portUiSfx(PORT_UI_SFX_MOVE);
                }
                sCursor = i;
            }
        }
        /* (the hint's corner: a click there goes on with the stop in focus, as A) */
        if (point == 1 && gx > sX0 + sW * 0.5f && gx < sX0 + sW && gy < sTop - sH + 44.0f && gy > sTop - sH) {
            portUiSfx(PORT_UI_SFX_OK);
            go(sCursor, "pointer");
            dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
            return;
        }
    }
    dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
}
