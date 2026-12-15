/* Enhancements battle feedback pop-ups ("battle_popups", port/include/port/gameplus.h):
 * "GUARD!" / "SUPERGUARD!" over Mario or the partner, and a resisted status's
 * icon bouncing off the unit with "Resisted", drawn with the game's own font
 * and status-icon textures for about a second. */
#include "port/gameplus.h"
#include "port/text_scale.h"
#include "port/lua_mods.h"
#include "port/rules.h"
#include "battle/battle.h"
#include "battle/battle_disp.h"
#include "battle/battle_unit.h"
#include "driver/dispdrv.h"
#include "manager/fontmgr.h"
#include "port/platform.h"
#include "port/tr.h"
#include "port/together.h"
#include "port/ui_kit.h"
#include <string.h>

#define POPUP_MAX 8
#define POPUP_FRAMES 60
/* (Large text and a phone's floor: port/include/port/text_scale.h) */
#define POPUP_SCALE portUiGameScale(0.8f, 1.1f)
/* above the unit's hit point: clear of the game's own "Nice!" / "Great!" that stands over the guarding unit */
#define GUARD_RISE 100.0f
/* the game's own "Nice!" for a guard stands at the hit point's x - 60, y + 45 (battle_damage.c effNiceEntry, at
   0.75): the word goes over it, centred on it, not on its right half */
#define GUARD_LEFT 60.0f
/* never higher than this (2D units): a battle camera drawn in close put the box behind the status bar's FP */
#define POPUP_TOP_MAX 120.0f

typedef struct Popup {
    const char* text;
    s32 icon;  /* a status icon's texture (battle_status_icon.c's table), or -1 */
    Vec world; /* where it starts, in the battle's world */
    s32 age;   /* frames shown */
    GXColor color;
} Popup;

static Popup sPopups[POPUP_MAX];

s32 portStatusIconId(s32 statusType); /* battle_status_icon.c */

static void add(const char* text, s32 icon, const Vec* at, GXColor color) {
    s32 i, oldest = 0;
    for (i = 0; i < POPUP_MAX; i++) {
        if (sPopups[i].text == NULL) {
            oldest = i;
            break;
        }
        if (sPopups[i].age > sPopups[oldest].age) {
            oldest = i;
        }
    }
    sPopups[oldest].text = text;
    sPopups[oldest].icon = icon;
    sPopups[oldest].world = *at;
    sPopups[oldest].age = 0;
    sPopups[oldest].color = color;
}

void portPopupGuard(BattleUnit* unit, BattleUnitPart* part, int super) {
    Vec at;
    portLuaGuard(unit, super); /* Lua mods' "guard" (port/include/port/lua_mods.h), popups on or off */
    portRuleTrace("battle_popups", portGameplus("battle_popups"), "a %s: %s", super ? "Superguard" : "Guard",
                  portGameplus("battle_popups") ? "its pop-up shown" : "no pop-up");
    if (!portGameplus("battle_popups") || unit == NULL) {
        return;
    }
    BtlUnit_GetHitPos(unit, part, &at.x, &at.y, &at.z);
    at.x -= GUARD_LEFT;
    at.y += GUARD_RISE;
    add(portTrGame(super ? "SUPERGUARD!" : "GUARD!"), -1, &at, /* (the menu language's own words) */
        super ? (GXColor){0xB0, 0x5A, 0x00, 0xFF} : (GXColor){0x20, 0x50, 0xB0, 0xFF}); /* (PORT_UI_GOLD, _BLUE) */
}

void portPopupResisted(BattleUnit* unit, int statusType) {
    Vec at;
    portRuleTrace("battle_popups", portGameplus("battle_popups"), "a status resisted (%d): %s", statusType,
                  portGameplus("battle_popups") ? "its pop-up shown" : "no pop-up");
    if (!portGameplus("battle_popups") || unit == NULL) {
        return;
    }
    BtlUnit_GetPos(unit, &at.x, &at.y, &at.z);
    at.x += unit->statusIconOffset[0] * unit->sizeMultiplier;
    at.y += unit->statusIconOffset[1] * unit->sizeMultiplier;
    add(portTrGame("Resisted"), portStatusIconId(statusType), &at, (GXColor){0x00, 0x00, 0x00, 0xFF}); /* (ink) */
}

/* the team bonus (port/include/port/together.h): over Mario, gold, popups on or off */
void portPopupTeamBonus(void) {
    BattleUnit* unit;
    Vec at;
    if (_battleWorkPointer == NULL || (unit = BattleGetMarioPtr(_battleWorkPointer)) == NULL) {
        return;
    }
    BtlUnit_GetPos(unit, &at.x, &at.y, &at.z);
    at.y += 70.0f;
    add(portTrGame("Team bonus!"), -1, &at, (GXColor){0xB0, 0x5A, 0x00, 0xFF}); /* (PORT_UI_GOLD) */
}

/* the game's font takes two of its random numbers a letter (fontmgr.c): kept as they
 * were, so popups (a setting of each player's own) don't put an online game out of step */
static void disp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    s32 i;
    (void)camId;
    (void)param;
    /* the boxes drawn so far this frame: one that would land on another (Sleepy Sheep's "Resisted" over each of
       a row of foes side by side) stands on top of it instead */
    f32 boxes[POPUP_MAX][4];
    s32 n = 0, k;
    for (i = 0; i < POPUP_MAX; i++) {
        Popup* p = &sPopups[i];
        Vec screen;
        f32 rise, w, top, h, x0;
        u8 alpha;
        if (p->text == NULL) {
            continue;
        }
        btlGetScreenPoint(&p->world, &screen);
        /* a hop up, a small bounce, then a fade */
        rise = p->age < 12 ? p->age * 2.5f : 30.0f + (p->age < 20 ? (20 - p->age) * 0.6f : 0.0f);
        alpha = p->age < POPUP_FRAMES - 15 ? 0xFF : (u8)(0xFF * (POPUP_FRAMES - p->age) / 15);
        /* the word in a battle box of the kit's (the game's own command-name windows: port/ui_kit.h), in its
           ink tone: bare pale letters read as nothing beside the game's "Nice!"; a status's icon over it */
        top = screen.y + rise + 12.0f - (p->icon >= 0 ? 18.0f : 0.0f);
        top = top > POPUP_TOP_MAX ? POPUP_TOP_MAX : top;
        w = portUiTextWidth(p->text, POPUP_SCALE);
        h = 24.0f * POPUP_SCALE + 8.0f;
        x0 = screen.x - w * 0.5f - 10.0f;
        {
            const f32 edge = portUiSafeHalfWidth() - 4.0f; /* (kept on the picture at any aspect) */
            if (x0 + w + 20.0f > edge) {
                x0 = edge - w - 20.0f;
            }
            if (x0 < -edge) {
                x0 = -edge;
            }
        }
        {
            const f32 above = p->icon >= 0 ? 48.0f : 0.0f; /* (its icon over it is part of it) */
            for (k = 0; k < n; k++) {
                if (x0 < boxes[k][1] && x0 + w + 20.0f > boxes[k][0] && top + 4.0f + above > boxes[k][3] &&
                    top + 4.0f - h < boxes[k][2]) {
                    top = boxes[k][2] + h + 2.0f - 4.0f; /* (its bottom on the other's top) */
                    k = -1;                           /* (and clear of the rest again) */
                }
            }
            if (n < POPUP_MAX) {
                boxes[n][0] = x0;
                boxes[n][1] = x0 + w + 20.0f;
                boxes[n][2] = top + 4.0f + above;
                boxes[n][3] = top + 4.0f - h;
                n++;
            }
        }
        if (p->icon >= 0) {
            Mtx m, s;
            const f32 tilt = p->age < 24 ? (24 - p->age) * 1.5f : 0.0f; /* knocked off at an angle */
            PSMTXScale(s, 0.8f, 0.8f, 1.0f);
            PSMTXRotRad(m, 'z', 0.017453292f * tilt);
            PSMTXConcat(m, s, m);
            m[0][3] = screen.x + 13.0f + tilt;
            m[1][3] = top + 40.0f; /* (clear above its box: at + 25 it lay on the box's first letters) */
            m[2][3] = screen.z;
            btlDispTexPlane2(m, (u32)p->icon, (GXColor){0xFF, 0xFF, 0xFF, alpha}, 0);
        }
        {
            const unsigned ink = ((unsigned)p->color.r << 24 | (unsigned)p->color.g << 16 | (unsigned)p->color.b << 8) |
                                 alpha;
            portUiWindowKind(PORT_UI_WIN_BATTLE, x0, top + 4.0f, w + 20.0f, h, PORT_UI_WHITE, (f32)alpha / 255.0f);
            portUiText(x0 + 10.0f + w * 0.5f, top, POPUP_SCALE, ink, PORT_UI_CENTRE, 0.0f, p->text);
        }
    }
    portRandSetState(seed);
}

void portPopupFrame(void) {
    static unsigned sSeen; /* online: the host's world's team bonuses (port/include/port/together.h) */
    const unsigned given = portStateSyncTeamBonusCount();
    s32 i, any = 0;
    if (given != sSeen) {
        if (given > sSeen) {
            portPopupTeamBonus();
        }
        sSeen = given;
    }
    for (i = 0; i < POPUP_MAX; i++) {
        if (sPopups[i].text != NULL && ++sPopups[i].age >= POPUP_FRAMES) {
            sPopups[i].text = NULL;
        }
        any |= sPopups[i].text != NULL;
    }
    if (any) {
        /* (900: after the game's status icons at 901, a translucent mode drawing its higher orders first, so a
           sleeping neighbour's bubble no longer covers a "Resisted" box's first letters) */
        dispEntry(CAMERA_2D, 900.0f, 1, disp, NULL);
    }
}

void portPopupClear(void) {
    memset(sPopups, 0, sizeof(sPopups));
}
