/* Stylish cue (port/include/port/battle_notes.h): a star over Mario or the partner while a Stylish press would
 * count: the game's own Stylish star, the Star Power sparkle a Stylish move sends from the crowd to the gauge
 * (ICON_1B2, battle_audience.c). The window is the game's own for the move (btlevtcmd_ACRStart's frames, already
 * widened by the dojo's timing assist in BattleAcrobatStart), read where the game judges it (BattleAcrobatMain: a press counts on a frame
 * after windowStart, up to windowEnd). A human can't react to a flash at the window's first frame, so the star
 * shows from the check's start, small and faint, growing toward the window; in it, full size and bright, it
 * blinks. Draw only: nothing the battle reads is touched. */
#include "port/battle_notes.h"
#include "port/labs.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/view.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/dispdrv.h"
#include "driver/camdrv.h"
#include "driver/icondrv.h"
#include "icon_ids.h"
#include <stdio.h>
#include <stdlib.h>

static int cueOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("stylish_cue", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0 && portLabOn("stylish_cue");
}

static struct {
    BattleUnit* unit;
    int frame, start, end, last;
} sDraw;

static void cueDisp(CameraId camId, void* param) {
    BattleUnit* unit = sDraw.unit;
    Vec pos, screen;
    f32 scale;
    u8 alpha;
    const int f = sDraw.frame;
    (void)camId;
    (void)param;
    if (unit == NULL) {
        return;
    }
    /* In the 2D layer, drawn after the stage's own effects: the game's "Nice!" letters and its damage stars stand
       round the unit at the very frames the window opens, and in the 3D layer the star stood behind them, small and
       pale. It stands high over the unit's head and a little left (the enemies are to the right), clear of the
       "Nice!" letters, which rise beside the unit: the HUD's green Star Points coin first used here sat on their "N"
       and read as a Star Points pickup */
    BtlUnit_GetPos(unit, &pos.x, &pos.y, &pos.z);
    pos.y += (f32)BtlUnit_GetHeight(unit);
    getScreenPoint(&pos, &screen);
    if (portViewMirrored()) {
        screen.x = -screen.x;
    }
    screen.x -= (f32)BtlUnit_GetWidth(unit) * 0.25f + 6.0f;
    screen.y += 34.0f;
    screen.z = 0.0f;
    if (f > sDraw.start && f <= sDraw.end) {
        /* the window: full size, blinking (two frames large, two a little smaller) */
        scale = ((f - sDraw.start) & 2) ? 1.15f : 1.45f;
        alpha = 0xFF;
    } else {
        /* on its way: from a small star at the check's start to nearly full at the window's edge */
        const f32 t = sDraw.start > 0 ? (f32)(f > sDraw.start ? sDraw.start : f) / (f32)sDraw.start : 1.0f;
        scale = 0.55f + 0.45f * t;
        alpha = (u8)(130 + 100 * t);
    }
    iconDispGxAlpha(&screen, ICON_DISP_2D, ICON_1B2, alpha, scale);
}

int portStylishAutoTest(void) {
    static int sAuto = -1;
    if (sAuto < 0) {
        const char* v = getenv("TTYD_STYLISH_AUTO");
        sAuto = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    return sAuto;
}

void portStylishCueFrame(BattleWork* wp, BattleUnit* unit) {
    static int sArmedStart = -1, sArmedEnd = -1;
    int f;
    if (wp == NULL || unit == NULL || !cueOn()) {
        return;
    }
    f = wp->stylishCurFrame;
    if (unit->alliance != 0 || unit->badgesEquipped.AutoCommand || (unit->tokenFlags & TOKEN_FLAG_CONFUSED_ACTION) ||
        f > wp->stylishWindowEnd) {
        return; /* (not the player's, pressed for them, or past it: no star) */
    }
    if (f <= 1 || sArmedStart != wp->stylishWindowStart || sArmedEnd != wp->stylishWindowEnd) {
        sArmedStart = wp->stylishWindowStart;
        sArmedEnd = wp->stylishWindowEnd;
        portRuleTrace("stylish_cue", 1, "a Stylish window shown");
        printf("[stylish cue] unit kind %d: window frames %d-%d (of %d)\n", (int)unit->currentKind,
               (int)wp->stylishWindowStart + 1, (int)wp->stylishWindowEnd, (int)wp->stylishEndFrame);
        fflush(stdout);
    }
    sDraw.unit = unit;
    sDraw.frame = f;
    sDraw.start = wp->stylishWindowStart;
    sDraw.end = wp->stylishWindowEnd;
    {
        dispEntry(CAMERA_2D, 512.0f, 1, cueDisp, NULL);
    }
}
