/* HUD scale: port/include/port/hud.h. */
#include <aurora/display.h>
#include "driver/camdrv.h"
#include "driver/windowdrv.h"
#include "port/hud.h"
#include "port/split_screen.h"
#include "port/settings.h"
#include "port/widescreen.h"
#include "wide_x.h"
#include <dolphin/vi.h>

/* battle/battle_seq_command.c: the menus' draws (not the target cursors,
 * which point at the units) */
void BattleCommandDisplay_ActMenuDisp(CameraId camId, void* param);
void BattleCommandDisplay_WeaponSelectMenuDisp(CameraId camId, void* param);
void BattleCommandDisplay_OperationMenuDisp(CameraId camId, void* param);
void BattleCommandDisplay_ChangePartySelectMenuDisp(CameraId camId, void* param);
void BattleCommandDisplay_MultiItemMenuDisp(CameraId camId, void* param);
void BattleCommandDisplay_WeaponMultiItemCancelCheckDisp(CameraId camId, void* param);

static int* sScale; /* settings: hud_scale, % */
static int sTransformed;

static int isBattleMenu(DispCallback cb) {
    return cb == BattleCommandDisplay_ActMenuDisp || cb == BattleCommandDisplay_WeaponSelectMenuDisp ||
           cb == BattleCommandDisplay_OperationMenuDisp || cb == BattleCommandDisplay_ChangePartySelectMenuDisp ||
           cb == BattleCommandDisplay_MultiItemMenuDisp || cb == BattleCommandDisplay_WeaponMultiItemCancelCheckDisp;
}

/* Scaled by s about (px, py) in the game's NDC (the 4:3 frame: x -1..1 over
 * its 608 units, y -1..1 over 480, up). */
static void about(float s, float px, float py) {
    GXSetProjectionTransform(s, s, (1.0f - s) * px, (1.0f - s) * py);
    sTransformed = 1;
}

/* The middle of [lo, hi] once scaled by s, kept inside [-edge, edge]. */
static float keepInside(float s, float lo, float hi, float edge) {
    const float c = (lo + hi) * 0.5f, half = (hi - lo) * 0.5f * s;
    if (half >= edge) {
        return 0.0f;
    }
    return c < -edge + half ? -edge + half : c > edge - half ? edge - half : c;
}

/* The offsets that scale a box (NDC) by s about its middle and move it back
 * inside the frame where it would leave it. */
static void boxOffsets(float s, float x0, float x1, float y0, float y1, float* tx, float* ty) {
    const float edge = portWidescreenEdgeScale(); /* the frame's x edge in the game's NDC */
    *tx = keepInside(s, x0, x1, edge) - s * (x0 + x1) * 0.5f;
    *ty = keepInside(s, y0, y1, 1.0f) - s * (y0 + y1) * 0.5f;
}

static void box(float s, float x0, float x1, float y0, float y1) {
    float tx, ty;
    boxOffsets(s, x0, x1, y0, y1, &tx, &ty);
    GXSetProjectionTransform(s, s, tx, ty);
    sTransformed = 1;
}

static float scaleNow(void) {
    if (sScale == NULL) {
        sScale = portSettingsDeclare("hud_scale", 100, 50, 150);
    }
    return (float)*sScale / 100.0f;
}

/* The battle menus' transform: the command ring about the left edge (it sits
 * over the unit, on the left); a sub-menu's list (its bubble from about x
 * -135, the rows' bar to 255, y -95 to 135 in the 2D units) about its own
 * middle, kept inside the frame, since about the left edge it would leave the
 * right one past ~110 %. */
static void battleMenuXf(int list, float s, float* tx, float* ty) {
    if (list == 0) {
        *tx = (1.0f - s) * -1.0f;
        *ty = 0.0f;
    } else {
        boxOffsets(s, -135.0f / 304.0f, 255.0f / 304.0f, -95.0f / 240.0f, 135.0f / 240.0f, tx, ty);
    }
}

void portHudBattleMenuPoint(int list, float* gx, float* gy) {
    const float s = scaleNow();
    float tx, ty;
    if (s == 1.0f) {
        return;
    }
    battleMenuXf(list, s, &tx, &ty);
    *gx = (*gx / 304.0f - tx) / s * 304.0f;
    *gy = (*gy / 240.0f - ty) / s * 240.0f;
}

/* the other way: a place in the menu as drawn to where the pointer comes in (tests: flows_pc.c's battle places) */
void portHudBattleMenuUnpoint(int list, float* gx, float* gy) {
    const float s = scaleNow();
    float tx, ty;
    if (s == 1.0f) {
        return;
    }
    battleMenuXf(list, s, &tx, &ty);
    *gx = (*gx / 304.0f * s + tx) * 304.0f;
    *gy = (*gy / 240.0f * s + ty) * 240.0f;
}

static int sBattleMenu; /* a battle menu's draw is under way, with this transform */
static float sBattleTx, sBattleTy;

void portHudBattleHelpWin(int begin, float x, float y, float w, float h) {
    const float s = scaleNow();
    if (!sBattleMenu || s == 1.0f) {
        return;
    }
    if (begin) {
        box(s, x / 304.0f, (x + w) / 304.0f, (y - h) / 240.0f, y / 240.0f);
    } else {
        GXSetProjectionTransform(s, s, sBattleTx, sBattleTy);
    }
}

/* Message size (Accessibility; text_scale, 100-150 %): the message and
 * choice windows larger again, on top of the HUD size. Their text can't flow
 * into more lines (the game's messages break their own lines), so a window
 * grows only while it fits the frame: in 4:3 a little (a message window is
 * about 560 of the 608 units across), in widescreen up to about 145 %. */
static int* sText;

static float messageScale(float s, float x0, float x1, float y0, float y1) {
    float m, fit;
    if (sText == NULL) {
        sText = portSettingsDeclare("text_scale", 100, 100, 150);
    }
    m = s * (float)*sText / 100.0f;
    if (m > s) { /* grown for the text: never past the frame's edges */
        fit = 2.0f * portWidescreenEdgeScale() / (x1 - x0);
        fit = fit < 2.0f / (y1 - y0) ? fit : 2.0f / (y1 - y0);
        m = m < fit ? m : (fit > s ? fit : s);
    }
    return m;
}

/* The status bar's own scale: the HUD size, but larger only while its row still fits the frame's width. Its two
 * groups go to the frame's edges (widescreen_pc.c statusShift): the left one (HP, FP; the game's xpos 19 to 365)
 * from the left, the right one (Star Points, coins; 383 to 589) from the right; past this they overlapped (a
 * 150 % HUD at 4:3 drew the coins over the HP bar and hid FP). About 102 % at 4:3, 137 % at 16:9. */
static float statusScale(float s) {
    float tx, ty, half;
    const int split = portHudSplitPlace(&tx, &ty, &half) && half < portWidescreenEdgeScale();
    const float edge = split ? half : gPortWideHud ? portWidescreenEdgeScale() : 1.0f;
    const float fit = (608.0f * edge - 8.0f) / ((365.0f - 19.0f) + (589.0f - 383.0f) + 19.0f + 19.0f);
    if (split) {
        /* (side by side: smaller too, to fit player 1's half: port/hud.h portHudSplitPlace) */
        return s < fit ? s : fit;
    }
    if (s <= 1.0f || s <= fit) {
        return s;
    }
    return fit > 1.0f ? fit : 1.0f;
}

/* Split screen: a draw kept to its view's half (the 2D camera's scissor halved as split_aurora.c halves the scene
 * cameras'), until the next draw (portHudDraw puts the camera's back) */
static int sScissored;

static void halfScissor(int view) {
    const CameraEntry* cam = camGetPtr(CAMERA_2D);
    const int side = portSplitScreenSide(view);
    const u32 x = cam->scissor[0], y = cam->scissor[1], w = cam->scissor[2], h = cam->scissor[3];
    if (portSplitScreenVertical()) {
        GXSetScissor(side < 0 ? x : x + w / 2, y, side < 0 ? w / 2 : w - w / 2, h);
    } else {
        GXSetScissor(x, side > 0 ? y : y + h / 2, w, side > 0 ? h / 2 : h - h / 2); /* (the EFB's y runs down) */
    }
    sScissored = 1;
}

static u32 sBattleMenuAt; /* the retrace a battle menu last drew (0 never) */

int portHudBattleMenuShown(void) {
    return sBattleMenuAt != 0 && VIGetRetraceCount() - sBattleMenuAt < 3;
}

void portHudDraw(CameraId camId, DispCallback callback, void* param) {
    float s, tx, ty;
    if (sScissored) {
        /* (the split bar's half, for its draw alone: the 2D camera's own after it, whatever comes next) */
        const CameraEntry* cam = camGetPtr(CAMERA_2D);
        GXSetScissor(cam->scissor[0], cam->scissor[1], cam->scissor[2], cam->scissor[3]);
        sScissored = 0;
    }
    if (callback != NULL && isBattleMenu(callback)) {
        sBattleMenuAt = VIGetRetraceCount();
    }
    s = scaleNow();
    gPortHudStatusScale = statusScale(s);
    sBattleMenu = 0;
    if (camId == CAMERA_2D && callback != NULL && portHudIsMessage(callback) && param != NULL &&
        ((const WindowEntry*)param)->type == WINDOW_TYPE_CLEAR) {
        /* a <clear> window: text with no frame of its own, set by the game
         * over art it draws itself (the opening's caption paper, the
         * ending's credits), which no scale here reaches. Scaled, or moved
         * back inside the frame, the text would leave its paper (the Steam
         * Deck's first-start Message size of 115 % put the opening's
         * narration on the paper's top edge), so it stays where the game
         * set it. */
    } else if (camId == CAMERA_2D && callback != NULL && portHudIsMessage(callback) && param != NULL) {
        /* the window's middle (its x, y are the top left in the 2D
         * camera's units, centred; its "height" is the width) */
        const WindowEntry* w = param;
        const float x0 = w->x / 304.0f, x1 = (w->x + w->height) / 304.0f;
        const float y0 = (w->y - w->width) / 240.0f, y1 = w->y / 240.0f;
        const float m = messageScale(s, x0, x1, y0, y1);
        if (m != 1.0f) {
            box(m, x0, x1, y0, y1);
            return;
        }
    }
    if (camId == CAMERA_2D && callback != NULL && (portHudIsStatusBar(callback) || portHudIsSplitBar(callback))) {
        float sx, sy, edge;
        const int view = portHudIsSplitBar(callback) ? 1 : 0;
        if (portHudSplitPlaceOf(view, &sx, &sy, &edge)) {
            /* split screen: in its view (player 1's the game's bar, the other the other players' bar), about that
               half's top middle (port/hud.h portHudSplitPlace) */
            const float k = gPortHudStatusScale;
            GXSetProjectionTransform(k, k, sx, (1.0f - k) + sy);
            sTransformed = 1;
            if (view == 1) {
                halfScissor(view); /* (it slides in from its half's top: never over player 1's view) */
            }
            return;
        }
        if (s != 1.0f) {
            about(gPortHudStatusScale, 0.0f, 1.0f); /* the top of the screen (statusScale: kept to the width) */
            return;
        }
    }
    if (camId == CAMERA_2D && callback != NULL && s != 1.0f) {
        if (isBattleMenu(callback)) {
            battleMenuXf(callback != BattleCommandDisplay_ActMenuDisp, s, &tx, &ty);
            GXSetProjectionTransform(s, s, tx, ty);
            sTransformed = 1;
            sBattleMenu = 1;
            sBattleTx = tx;
            sBattleTy = ty;
            return;
        }
    }
    if (sTransformed) {
        GXSetProjectionTransform(1.0f, 1.0f, 0.0f, 0.0f);
        sTransformed = 0;
    }
}
