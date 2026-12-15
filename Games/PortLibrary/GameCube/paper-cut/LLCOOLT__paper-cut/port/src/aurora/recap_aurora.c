/* The battle recap (port/include/port/stats.h, docs/BATTLE_EXTRAS.md): each
 * battle won, one card low on the picture with the battle grade (when
 * grades are on) and, as "battle_recap" says, the battle's numbers: a line
 * (short) or two columns of them (full). It comes up as the battle ends,
 * stays a few seconds and goes; A or B puts it away sooner.
 *
 * Draw-only, and the same on both machines online: it never holds the game
 * (nothing waits on it), counts its time in the game's frames (no clock),
 * reads the button presses both players' games share, and keeps the game's
 * random numbers as they were (the game's font takes two a letter). Its
 * texts are in each player's own menu language, which is why.
 *
 * Also the frame hook that counts the lifetime stats (stats_pc.c). */
#include "port/menu_buttons.h"
#include "port/battlex.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/platform.h"
#include "port/pou.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/stats.h"
#include "port/title_menu.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/seqdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "system.h"
#include "win/win_main.h"
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>

#define ENTER 14  /* frames it takes to come down */
#define LEAVE 12  /* and to go */
/* frames before a press can put it away: long enough to read the line (the battle's own A presses, its last
   attack and the Star Points, never count: a press puts it away only on the field) */
#define SETTLE 90

static int* sMode;   /* "battle_recap": 0 off, 1 short, 2 full */
static unsigned sSeen;
static PortBattleRecap sCard;
static int sStyle;      /* the card shown: 0 the grade alone, 1 short, 2 full */
static int sAge = -1;   /* frames shown, -1 none */
static int sLife;       /* frames it stays */
static int sLeave = -1; /* frames into going, -1 not yet */
static float sRect[4];  /* the card's window at rest, as last drawn (x, top, w, h); w 0: not yet drawn */
static int sOptions;    /* its Options button counts now (port/include/port/pou.h): the prompt is drawn */

/* --- drawing --- */

static const GXColor kInk = {0x20, 0x20, 0x20, 0xFF};
static const GXColor kSoft = {0x50, 0x50, 0x50, 0xFF}; /* (labels: the kit's heading tone, PORT_UI_HEAD; read on white) */

static GXColor gradeColor(int grade) {
    static const GXColor k[PORT_GRADE_COUNT] = {
        {0x80, 0x80, 0x80, 0xFF}, /* D */
        {0x30, 0x90, 0x48, 0xFF}, /* C */
        {0x30, 0x60, 0xC8, 0xFF}, /* B */
        {0xD8, 0x30, 0x30, 0xFF}, /* A */
        {0xF0, 0xB0, 0x10, 0xFF}, /* S */
    };
    return grade >= 0 && grade < PORT_GRADE_COUNT ? k[grade] : kInk;
}

/* the colour as the card fades: the font's own alpha (FontDrawStart_alpha) already scales every colour it is
 * given (fontmgr.c FontDrawColor), so the colour keeps its own. (Scaled here too, the text faded by the square
 * of the window's alpha: nearly gone on the window's first and last frames, a frame behind it to the eye.) */
static GXColor faded(GXColor c, u8 a) {
    (void)a;
    return c;
}

/* (Large text and a phone's floor, port/include/port/text_scale.h: the card's letters, measured and drawn alike,
   and its rows and height grow by sK, to a third; its width stays, long labels narrowed into it) */
static f32 sK = 1.0f;

static void text(f32 x, f32 y, f32 scale, GXColor c, u8 a, const char* s) {
    FontDrawStart_alpha(a);
    FontDrawScale(scale);
    FontDrawColor(faded(c, a));
    FontDrawString(x, y, s);
}

static f32 width(const char* s, f32 scale) {
    return (f32)FontGetMessageWidth(s) * scale * sK;
}

/* the grade's letter, stamped down onto the card as it arrives (big, then its size) */
static void gradeLetter(f32 cx, f32 cy, f32 size, u8 a) {
    const char* letter = portBattleGradeLetter(sCard.grade);
    const int t = sAge - ENTER / 2;
    f32 scale = size;
    if (t < 0) {
        return;
    }
    if (t < 8) {
        scale = size * (1.0f + 0.9f * (f32)(8 - t) / 8.0f);
        a = (u8)(a * t / 8);
    }
    FontDrawStart_alpha(a);
    FontDrawEdge();
    FontDrawScale(scale);
    FontDrawColor(faded(gradeColor(sCard.grade), a));
    /* (the font's letters sit on their line: about 0.8 of the scale above it, centred on cy) */
    FontDrawString(cx - width(letter, scale) / 2.0f, cy + 13.0f * scale, letter);
    FontDrawEdgeOff();
}

/* a coin and its count, from (x, y) at the text's top */
static void coins(f32 x, f32 y, int n, u8 a) {
    char buf[16];
    Vec at = {x + 8.0f, y - 9.0f, 0.0f};
    if (n <= 0) {
        return;
    }
    iconDispGxAlpha(&at, ICON_DISP_2D, itemDataTable[ITEM_COIN].icon_id, a, 0.55f); /* (fading with the card) */
    snprintf(buf, sizeof(buf), "+%d", n);
    text(x + 20.0f, y, 0.6f, kInk, a, buf);
}

/* label and value as a pair in a column: the label left, the value right */
static void cell(f32 x, f32 y, f32 w, const char* label, int value, u8 a) {
    char buf[16];
    const f32 s = 0.6f;
    f32 lw = width(label, s);
    snprintf(buf, sizeof(buf), "%d", value);
    portTextFit("recap-label", label, lw, w - 40.0f, 1);
    if (lw > w - 40.0f) {
        FontDrawStart_alpha(a);
        FontDrawScaleVec((Vec){s * sK * (w - 40.0f) / lw, s * sK, s * sK});
        FontDrawColor(faded(kSoft, a));
        FontDrawString(x, y, label);
    } else {
        text(x, y, s, kSoft, a, label);
    }
    text(x + w - width(buf, 0.65f), y, 0.65f, kInk, a, buf);
}

static void cardDraw(void) {
    const int hasGrade = sCard.grade >= 0;
    f32 w, h, x0, y0, slide;
    sK = portUiGameScaleK(0.6f, 0.78f);
    u8 a;
    /* coming down, going up */
    if (sAge < ENTER) {
        const f32 t = (f32)sAge / ENTER;
        slide = (1.0f - t) * (1.0f - t) * 60.0f;
        a = (u8)(0xFF * t);
    } else if (sLeave >= 0) {
        const f32 t = (f32)sLeave / LEAVE;
        slide = t * t * 40.0f;
        a = (u8)(0xFF * (1.0f - t));
    } else {
        slide = 0.0f;
        a = 0xFF;
    }
    if (sStyle == 2) {
        const char* title = portTrGame("Battle recap");
        char turns[48];
        const f32 left = hasGrade ? 96.0f : 22.0f, colW = 168.0f, gap = 22.0f, row = 19.0f * sK;
        const char* labels[10] = {
            portTrGame("Damage dealt"), portTrGame("Damage taken"), portTrGame("Best hit"),
            portTrGame("Enemies defeated"), portTrGame("Superguards"), portTrGame("Guards"),
            portTrGame("Stylish moves"), portTrGame("Turns"), portTrGame("FP used"), portTrGame("Items used"),
        };
        const int values[10] = {
            sCard.damageDealt, sCard.damageTaken, sCard.bestHit, sCard.enemies, sCard.superguards,
            sCard.guards, sCard.stylish, sCard.turns, sCard.fpUsed, sCard.itemsUsed,
        };
        int i;
        w = left + colW * 2.0f + gap + 22.0f;
        h = 40.0f * sK + row * 5.0f + 6.0f;
        x0 = -w / 2.0f;
        y0 = -94.0f - slide; /* (low on the picture, under the HUD and the Star Points: over the audience) */
        sRect[0] = x0, sRect[1] = y0 + slide, sRect[2] = w, sRect[3] = h;
        /* the game's list window (winmgr.c: solid white, corner 20) with its name on the blue title tab, as the
           kit's other dialogs (port/ui_kit.h); the Star Points where the name stood */
        portUiWindowKind(PORT_UI_WIN_MENU, x0, y0, w, h, PORT_UI_WHITE, (float)a / 255.0f);
        portUiTitleTab(x0 + w / 2.0f, y0 + 14.0f, width(title, 0.75f) + 48.0f, title, a);
        snprintf(turns, sizeof(turns), portTrGame("%d Star Points"), sCard.starPoints);
        text(x0 + left, y0 - 14.0f, 0.6f, kSoft, a, turns);
        for (i = 0; i < 10; i++) {
            cell(x0 + left + (i % 2) * (colW + gap), y0 - 40.0f * sK - (i / 2) * row, colW, labels[i], values[i], a);
        }
        if (hasGrade) {
            const char* word = portTrGame("Grade");
            gradeLetter(x0 + 50.0f, y0 - 56.0f, 2.2f, a);
            text(x0 + 50.0f - width(word, 0.55f) / 2.0f, y0 - 98.0f * sK, 0.55f, kSoft, a, word);
            coins(x0 + 28.0f, y0 - 114.0f * sK, sCard.bonusCoins, a);
        }
    } else {
        /* one line: the grade and, short, the main numbers; the grade alone, what it was made of */
        char line[200];
        const f32 left = hasGrade ? 64.0f : 22.0f;
        f32 lw;
        if (sStyle == 1) {
            snprintf(line, sizeof(line), portTrGame("Dealt %d   Taken %d   Best hit %d   Turns %d"), sCard.damageDealt,
                     sCard.damageTaken, sCard.bestHit, sCard.turns);
            if (sCard.superguards > 0) {
                char more[64];
                snprintf(more, sizeof(more), portTrGame("   Superguards %d"), sCard.superguards);
                strncat(line, more, sizeof(line) - strlen(line) - 1);
            }
        } else {
            snprintf(line, sizeof(line), portTrGame("%d Stylish, %d Superguards, %d damage taken, %d turns"),
                     sCard.stylish, sCard.superguards, sCard.damageTaken, sCard.turns);
        }
        lw = width(line, 0.65f);
        portTextFit("recap-line", line, lw, 470.0f, 1);
        if (lw > 470.0f) {
            lw = 470.0f;
        }
        w = left + lw + (hasGrade && sCard.bonusCoins > 0 ? 58.0f : 0.0f) + 22.0f;
        if (w > 468.0f) { /* (from x -172 to the 4:3 picture's right, 296: its letters narrower) */
            lw -= w - 468.0f;
            w = 468.0f;
        }
        h = 44.0f * sK;
        /* (clear of the audience's count, the game's plate at the lower left, x -266 to -180 at this height: a
           long line's card lay over its number) */
        x0 = -w / 2.0f > -172.0f ? -w / 2.0f : -172.0f;
        y0 = -172.0f - slide;
        sRect[0] = x0, sRect[1] = y0 + slide, sRect[2] = w, sRect[3] = h;
        portUiWindowKind(PORT_UI_WIN_MENU, x0, y0, w, h, PORT_UI_WHITE, (float)a / 255.0f); /* (the game's window) */
        FontDrawStart_alpha(a);
        FontDrawScaleVec((Vec){0.65f * sK * lw / width(line, 0.65f), 0.65f * sK, 0.65f * sK}); /* (narrower letters when long) */
        FontDrawColor(faded(kInk, a));
        FontDrawString(x0 + left, y0 - 13.0f * sK, line);
        if (hasGrade) {
            gradeLetter(x0 + 34.0f, y0 - 22.0f, 1.3f, a);
            coins(x0 + left + lw + 12.0f, y0 - 13.0f * sK, sCard.bonusCoins, a);
        }
    }
    /* Options are here (port/include/port/pou.h: Battle recap, Battle grades, Battle pop-ups): the prompt in the
       full card's free top right corner; the one-line card has no room in its line, so the prompt stands just over
       its right end, outlined as the HUD's numbers. A click or a tap on the card opens them too (frameHook). */
    if (sOptions && sLeave < 0) {
        const char* prompt = portPouPrompt();
        if (sStyle == 2) {
            portUiText(x0 + w - 20.0f, y0 - 14.0f, 0.6f, (PORT_UI_HEAD & 0xFFFFFF00u) | a,
                       PORT_UI_RIGHT | PORT_UI_SQUEEZE, 150.0f, prompt);
        } else {
            portUiText(x0 + w - 8.0f, y0 + 24.0f * 0.6f + 2.0f, 0.6f, 0xFFFFFF00u | a,
                       PORT_UI_RIGHT | PORT_UI_EDGE | PORT_UI_SQUEEZE, 200.0f, prompt);
        }
    }
}

/* the game's font takes two of its random numbers a letter (fontmgr.c): kept as they were, so this
 * player's own card doesn't put an online game out of step */
static void cardDisp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    (void)camId;
    (void)param;
    if (sAge < 0) {
        return; /* (queued before a save state or rewind put this frame back, and since closed) */
    }
    cardDraw();
    portRandSetState(seed);
}

/* --- each frame --- */

static int recapPuzzle(void) {
    int daily, turn, maxTurns;
    /* (and the title menu's file for the modes: no file of the player's to count for, title_menu.h) */
    return portPuzzleActive(&daily, &turn, &maxTurns) >= 0 || portTitleTempFile();
}

/* DEMOPad.c, each read (port/stats.h): the card settled over the field, a fresh confirm or back puts it away and
 * is the card's alone, held back from the game until let go (it made Mario jump, or talk to whoever he faced) */
void portRecapPad(PADStatus* pads) {
    static u16 sHeldPad[2], sSwallow;
    u16 now = 0;
    int i;
    for (i = 0; i < 2; i++) {
        if (pads[i].err == PAD_ERR_NONE) {
            now |= pads[i].button;
        }
    }
    if (sSwallow != 0) {
        sSwallow &= now; /* (let go: the game's again) */
        for (i = 0; i < 2; i++) {
            pads[i].button &= (u16)~sSwallow;
        }
    }
    for (i = 0; i < 2; i++) {
        const u16 btn = pads[i].err == PAD_ERR_NONE ? pads[i].button : 0;
        const u16 fresh = btn & (u16)~sHeldPad[i];
        sHeldPad[i] = btn;
        if (fresh != 0 && sAge > SETTLE && sAge < sLife && sLeave < 0 && gp != NULL && seqGetSeq() == SEQ_GAME &&
            !gp->inBattle && !seqCheckSeq() && !winCheck() &&
            (portMenuButtons(i, fresh) & (PAD_BUTTON_A | PAD_BUTTON_B))) {
            const u16 take = fresh & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y);
            portUiSfx(PORT_UI_SFX_CLOSE); /* (put away by the player: the game's window closing) */
            sLeave = 0;
            sSwallow |= take;
            pads[i].button &= (u16)~take;
        }
    }
}

static void frameHook(void) {
    PortBattleRecap r;
    const unsigned serial = portBattleRecapLast(&r);
    const SequenceType seq = seqGetSeq();
    portStatsFrame();
    if (serial != sSeen) {
        sSeen = serial;
        sStyle = *sMode < 0 ? 0 : *sMode > 2 ? 2 : *sMode;
        if (serial != 0) {
            portRuleTrace("battle_recap", sStyle != 0, "a battle's recap: %s",
                          sStyle == 2 ? "full" : sStyle == 1 ? "short" : "none");
        }
        if (serial != 0 && (sStyle > 0 || r.grade >= 0)) {
            sCard = r;
            sAge = 0;
            sLeave = -1;
            sRect[2] = 0.0f;
            sLife = sStyle == 2 ? 480 : sStyle == 1 ? 270 : 300;
        }
    }
    if (sAge < 0) {
        return;
    }
    if (portModeHoldingBlack()) {
        /* a run's black between fights (boss rush, endless Pit): the card was up through the Star Points; not
           carried over the next fight's curtain */
        sAge = -1;
        sLeave = -1;
        return;
    }
    if (gp == NULL || (seq != SEQ_GAME && seq != SEQ_BATTLE) || seqCheckSeq() || winCheck()) {
        return; /* (not drawn: a load, the battle's fade out, the Start menu: its time runs only while it shows) */
    }
    sAge++;
    if (sLeave >= 0) {
        if (++sLeave > LEAVE) {
            sAge = -1;
            sLeave = -1;
            return;
        }
    } else if (sAge >= sLife) {
        sLeave = 0;
    } /* (the field's confirm and back put it away: portRecapPad, before the game reads them) */
    /* its Options (port/include/port/pou.h): a click or a tap on the card whenever it shows; the button once it
       has settled on the field (never a battle's button) */
    sOptions = 0;
    if (sRect[2] > 0.0f && sLeave < 0) {
        sOptions = portPouOffer("battle_popups", sRect[0], sRect[1], sRect[2], sRect[3],
                                seq != SEQ_BATTLE && sAge > SETTLE ? PORT_POU_IN_FIELD : PORT_POU_NO_BUTTON);
    }
    {
        dispEntry(CAMERA_2D, 0.0f, 2, cardDisp, NULL); /* (blended, after the 2D picture: over the HUD and its icons) */
    }
}

int portRecapRect(float* x, float* top, float* w, float* h) {
    if (sAge < 0 || sRect[2] <= 0.0f) {
        return 0;
    }
    *x = sRect[0];
    *top = sRect[1];
    *w = sRect[2];
    *h = sRect[3];
    return 1;
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portRecapInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    sMode = portSettingsDeclare("battle_recap", 1, 0, 2); /* Short, as its row (battlex.cpp) declares it */
    gPortStatsSkip = recapPuzzle;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
