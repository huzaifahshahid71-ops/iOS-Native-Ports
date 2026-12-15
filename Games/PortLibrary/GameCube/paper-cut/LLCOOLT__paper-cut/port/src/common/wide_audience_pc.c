/* A wider audience (port/include/port/wide_audience.h): copies of the stands' fans in the wings of a wide picture. */
#include "port/wide_audience.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/settings.h"
#include "port/widescreen.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "battle/battle_stage.h"
#include <stdio.h>
#include <string.h>

#define ROWS 10
#define SEATS 20        /* a row's seats (BattleAudience_Entry: x = column * 25 - 235, and 0-10 more) */
#define COLS_MAX 16     /* a wing's columns at most (32:9: past them the hall's side walls) */
#define FADE_STEP 16    /* alpha a frame: about a quarter of a second, in or out */

typedef struct WingSeat {
    BattleAudienceMember snap; /* its fan as last seen in its seat */
    unsigned char has;          /* snap holds a seated fan */
    unsigned char alpha;
    unsigned char kind;         /* the fan's kind when snap was taken: a new fan in the seat fades in anew */
} WingSeat;

static WingSeat sSeat[2][COLS_MAX][ROWS];
static BattleAudienceMember sDraw;
static int sCols; /* each wing's columns now (0: none drawn) */
static int sLogged; /* (tests: the wings' first full showing in a battle, logged once) */

static int wantedCols(void) {
    const int* v = portSettingsFind("wide_audience");
    float extra;
    int cols;
    if ((v != NULL && *v == 0) || !portLabOn("wide_audience") || !portWidescreenWide()) {
        return 0;
    }
    /* the stands' own twenty seats reach a 16:9 battle picture's edges (and battles stop at 16:9 while "Bars where
       a scene ends" is on, its default): the wings show only past it */
    if (!(portWidescreenAspect() > 16.0f / 9.0f + 0.02f)) {
        return 0;
    }
    /* the stands' 4:3 half-width (about 245) widened as the picture is, and one more for the seats' edge */
    extra = portWidescreenAspect() / (4.0f / 3.0f) - 1.0f;
    cols = (int)(245.0f * extra / 25.0f + 0.999f) + 1;
    return cols > COLS_MAX ? COLS_MAX : cols;
}

void portWideAudienceReset(void) {
    memset(sSeat, 0, sizeof(sSeat));
    sCols = 0;
    sLogged = 0;
}

/* a fixed hash: the wing seat's fan (a column of the same row) and its place's jitter */
static unsigned seatHash(int side, int col, int row) {
    unsigned h = (unsigned)(side * 7919 + col * 104729 + row * 1299709) ^ 0x9E3779B9u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    return h;
}

/* the seat in the stands whose fan wing seat (side, col, row) shows: from the far half of the row (the left
   wing copies the right half's fans and the other way round), so a copy never sits beside its fan */
static int seatSource(int side, int col, int row) {
    const unsigned h = seatHash(side, col, row);
    const int half = (int)((h >> 3) % (SEATS / 2));
    return row * SEATS + (side == 0 ? SEATS / 2 + half : half);
}

/* a fan a copy can show: in its seat (no wide two-seat kind, no special guest of the story) */
static int copyable(const BattleAudienceMember* m) {
    if (!(m->flags & MEMBER_FLAG_ACTIVE) || !(m->flags & MEMBER_FLAG_VISIBLE) ||
        (m->flags & (MEMBER_FLAG_REMOVED | MEMBER_FLAG_WIDE | MEMBER_FLAG_WIDE_TAIL))) {
        return 0;
    }
    return m->type < AUDIENCE_LUIGI; /* (Luigi, in Brothers mode's crowd, is one of a kind) */
}

static int seated(const BattleAudienceMember* m) {
    const float dx = m->position.x - m->homePosition.x;
    const float dy = m->position.y - m->homePosition.y;
    const float dz = m->position.z - m->homePosition.z;
    return dx > -2.0f && dx < 2.0f && dy > -2.0f && dy < 2.0f && dz > -2.0f && dz < 2.0f &&
           m->rotation.x == 0.0f && m->rotation.z == 0.0f;
}

void portWideAudienceFrame(void) {
    static unsigned sTick;
    int side, col, row, shown = 0;
    if (BattleAudienceBaseGetPtr() == NULL) {
        sCols = 0;
        return;
    }
    {
        const int want = wantedCols();
        if (want != sCols) {
            /* (the picture's shape changed: the wing's new seats start faded out, the old keep theirs) */
            sCols = want;
        }
    }
    for (side = 0; side < 2; side++) {
        for (col = 0; col < sCols; col++) {
            for (row = 0; row < ROWS; row++) {
                WingSeat* w = &sSeat[side][col][row];
                const BattleAudienceMember* m = BattleAudienceGetPtr(seatSource(side, col, row));
                const int there = m != NULL && copyable(m);
                if (there && seated(m)) {
                    if (w->has && w->kind != m->type) {
                        w->alpha = 0; /* (another kind of fan took the seat: in anew, never a swap) */
                    }
                    w->snap = *m;
                    w->has = 1;
                    w->kind = m->type;
                }
                if (there && w->has) {
                    w->alpha = w->alpha > 255 - FADE_STEP ? 255 : (unsigned char)(w->alpha + FADE_STEP);
                } else {
                    w->alpha = w->alpha < FADE_STEP ? 0 : (unsigned char)(w->alpha - FADE_STEP);
                    if (w->alpha == 0) {
                        w->has = 0;
                    }
                }
                shown += w->alpha == 255;
            }
        }
    }
    if (shown && (sTick++ % 120u) == 0) {
        portDiscoverReady("wide_audience"); /* Things to try: once fans sit in the wings */
    }
    if (shown >= 8 && !sLogged) {
        sLogged = 1;
        printf("[wide_audience] %d columns a side at %.2f:1, %d fans in the wings\n", sCols,
               (double)portWidescreenAspect(), shown);
        fflush(stdout);
    }
}

int portWideAudienceCount(void) {
    const BattleAudience* a = BattleAudienceBaseGetPtr();
    if (a == NULL || (a->flags & AUDIENCE_FLAG_HIDDEN)) {
        return 0;
    }
    return 2 * sCols * ROWS;
}

BattleAudienceMember* portWideAudienceMember(int k, int* src) {
    int side, col, row;
    WingSeat* w;
    const BattleStage* stage = (const BattleStage*)BattleStageGetPtr();
    unsigned h;
    float x, z, homeY;
    if (sCols <= 0 || k < 0 || k >= 2 * sCols * ROWS) {
        return NULL;
    }
    side = k / (sCols * ROWS);
    col = k / ROWS % sCols;
    row = k % ROWS;
    w = &sSeat[side][col][row];
    if (!w->has || w->alpha == 0) {
        return NULL;
    }
    h = seatHash(side, col, row);
    *src = seatSource(side, col, row);
    /* its seat: the next column out from the stands (BattleAudience_Entry's spacing and 0-10 jitter), the row's
       depth (BattleAudience_Entry_Sub's, a tenth less a column outwards on the left for a steady draw order) */
    x = (side == 0 ? (float)(-(col + 1) * 25 - 235) : (float)((SEATS + col) * 25 - 235)) + (float)(h % 11u);
    z = 0.1f * (float)(side == 0 ? -(col + 1) : SEATS + col) + (float)(row * 30 + 0x73);
    homeY = stage != NULL ? stage->audienceSizeY : w->snap.homePosition.y;
    sDraw = w->snap;
    sDraw.position.x = x + (w->snap.position.x - w->snap.homePosition.x);
    sDraw.position.y = homeY + (w->snap.position.y - w->snap.homePosition.y);
    sDraw.position.z = z + (w->snap.position.z - w->snap.homePosition.z);
    sDraw.homePosition.x = x;
    sDraw.homePosition.y = homeY;
    sDraw.homePosition.z = z;
    sDraw.colorA = (unsigned char)((unsigned)w->snap.colorA * w->alpha / 255u);
    return sDraw.colorA != 0 ? &sDraw : NULL;
}
