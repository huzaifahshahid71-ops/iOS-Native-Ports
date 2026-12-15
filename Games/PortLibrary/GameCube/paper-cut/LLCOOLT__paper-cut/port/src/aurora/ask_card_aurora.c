/* One question over the field, in the game's own window: port/include/port/ask_card.h */
#include "port/ask_card.h"
#include "port/button_markup.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/mode_leave.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "win/win_main.h"
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* (Large text and a phone's floor, port/include/port/text_scale.h: the letters and the card grow together) */
#define SG portUiGameScaleK(0.8f, 1.0f)
#define CARD_W 500.0f
#define TEXT_S (0.8f * SG)
#define KEY_H (34.0f * SG)
#define KEY_GAP 14.0f
#define MARGIN 28.0f
#define QUIET_FRAMES 60

static PortAskCard sCard;
static char sText[512];
static int sState;  /* 0 none, 1 up, 2 waiting */
static int sWaited, sQuiet, sAge, sChosen, sOwnLevel;
static int sTestAnswer = -1, sTestAt;

int portAskCardState(void) {
    return sState;
}

int portAskCardOpen(const PortAskCard* card, const char* text) {
    const char* test = getenv("TTYD_ASK_TEST");
    if (sState != 0 || card == NULL || card->count <= 0 || card->count > PORT_ASK_MAX_ANSWERS) {
        return 0;
    }
    sCard = *card;
    snprintf(sText, sizeof(sText), "%s", text != NULL ? text : "");
    sState = 2;
    sWaited = sQuiet = sAge = 0;
    sChosen = card->first >= 0 && card->first < card->count ? card->first : 0;
    sTestAnswer = -1;
    if (test != NULL) {
        const char* at = strchr(test, '@');
        sTestAnswer = atoi(test);
        sTestAt = at != NULL ? atoi(at + 1) : 60;
    }
    printf("[ask] %s: waiting for a quiet moment\n", sCard.id);
    fflush(stdout);
    return 1;
}

/* the field can take it: no scene, menu, window or mode's screen, the hero's controls his */
static int fieldIdle(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() &&
           marioStGetSystemLevel() == 0 && !winCheck() && marioChkKey() && marioChkCtrl() &&
           !portMenuLayerOn(0) && !marioCheckMenuDisable();
}

static int allowed(void) {
    return !portStateSyncOn() && !portReplayActive();
}

/* --- its look ---------------------------------------------------------------------------- */

static float cardH(void) {
    const int lines = portUiTextLines(TEXT_S, CARD_W - 2.0f * MARGIN, sText);
    return 44.0f * SG + (float)(lines > 0 ? lines : 1) * 24.0f * TEXT_S + 22.0f * SG + KEY_H + 22.0f * SG;
}
#define CARD_X (-CARD_W / 2.0f)
#define CARD_Y (cardH() / 2.0f + 10.0f)

/* answer i's key: left, top (y up), width */
static void keyBox(int i, float* x, float* y, float* w) {
    const float room = CARD_W - 2.0f * MARGIN - KEY_GAP * (float)(sCard.count - 1);
    *w = room / (float)sCard.count;
    *x = CARD_X + MARGIN + (float)i * (*w + KEY_GAP);
    *y = CARD_Y - cardH() + 22.0f * SG + KEY_H;
}

static int keyAt(float gx, float gy) {
    int i;
    for (i = 0; i < sCard.count; i++) {
        float x, y, w;
        keyBox(i, &x, &y, &w);
        if (gx >= x && gx <= x + w && gy <= y && gy >= y - KEY_H) {
            return i;
        }
    }
    return -1;
}

static void disp(CameraId cam, void* param) {
    static PortUiOpen sUi;
    const u32 seed = portRandState();
    const float h = cardH();
    unsigned char a;
    int i;
    (void)cam;
    (void)param;
    if (sState != 1) {
        portRandSetState(seed);
        return;
    }
    sUi.sound = 1;
    portUiDialog(&sUi, CARD_X, CARD_Y, CARD_W, h, 0x40);
    a = (unsigned char)(255.0f * portUiDialogAlpha(&sUi));
    if (a == 0) {
        portRandSetState(seed);
        return;
    }
    {
        const char* title = portUiGameText(sCard.title);
        const float tw = portUiTextWidth(title, 0.8f) + 48.0f;
        portUiTitleTab(0.0f, CARD_Y + 14.0f, tw > CARD_W - 80.0f ? CARD_W - 80.0f : tw, title, a);
    }
    portUiText(CARD_X + MARGIN, CARD_Y - 40.0f * SG, TEXT_S, portUiFade(PORT_UI_INK, (float)a / 255.0f), PORT_UI_LEFT,
               CARD_W - 2.0f * MARGIN, sText);
    for (i = 0; i < sCard.count; i++) {
        float x, y, w;
        const float iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
        keyBox(i, &x, &y, &w);
        portUiKey(x, y, w, KEY_H, i == sChosen, a);
        portUiText(x + w / 2.0f, y - 6.0f * SG, 0.7f * SG, portUiFade(PORT_UI_INK, (float)a / 255.0f),
                   PORT_UI_CENTRE | PORT_UI_SQUEEZE, w - 16.0f, portUiGameText(sCard.answers[i]));
        portButtonsGameIconScale(iconWas);
        if (i == sChosen) {
            portUiCursor(x - 30.0f, y - KEY_H / 2.0f);
        }
    }
    portRandSetState(seed);
}

/* --- showing it -------------------------------------------------------------------------- */

static void finish(int answer, const char* how) {
    void (*done)(int) = sCard.done;
    const int was = sState;
    sState = 0;
    if (sOwnLevel) {
        marioStSystemLevel(0);
        sOwnLevel = 0;
    }
    if (was == 1) {
        statusWinForceCloseClear();
        portUiSfx(answer >= 0 && answer != sCard.back ? PORT_UI_SFX_OK : PORT_UI_SFX_BACK);
    }
    printf("[ask] %s: %s %d (%s)\n", sCard.id, answer >= 0 ? "answered" : "dropped", answer,
           answer >= 0 ? sCard.answers[answer] : how);
    fflush(stdout);
    if (done != NULL) {
        done(answer);
    }
}

static void show(void) {
    sState = 1;
    sAge = 0;
    if (marioStGetSystemLevel() == 0) {
        marioStSystemLevel(1); /* (the field waits under it) */
        sOwnLevel = 1;
    }
    statusWinForceClose();
    printf("[ask] %s: shown\n", sCard.id);
    fflush(stdout);
}

void portAskCardFrame(void) {
    portTryChangesFrame();
    portCheckinFrame();
    if (sState == 0) {
        return;
    }
    if (gp == NULL || seqGetSeq() == SEQ_TITLE || seqGetSeq() == SEQ_GAME_OVER || !allowed()) {
        finish(-1, "left the game");
        return;
    }
    if (sState == 2) {
        const int most = sCard.waitFrames > 0 ? sCard.waitFrames : 5 * 60 * 60;
        if (++sWaited > most) {
            finish(-1, "no quiet moment");
            return;
        }
        /* (a mode running: Try changes keeps waiting, the check-in's own frame drops it) */
        sQuiet = fieldIdle() ? sQuiet + 1 : 0;
        if (sQuiet < QUIET_FRAMES) {
            return;
        }
        show();
    }
    sAge++;
    {
        float gx, gy;
        const int point = portMenuPoint(&gx, &gy);
        const int key = point != 0 ? keyAt(gx, gy) : -1;
        if (key >= 0 && point == 2) {
            sChosen = key; /* (a pointer over a key: chosen) */
        } else if (key >= 0 && point == 1 && sAge > 8) {
            sChosen = key;
            finish(key, "pointer");
            return;
        }
    }
    if (sTestAnswer >= 0 && sAge >= sTestAt) {
        const int answer = sTestAnswer < sCard.count ? sTestAnswer : sCard.count - 1;
        sTestAnswer = -1;
        finish(answer, "test");
        return;
    }
    dispEntry(CAMERA_2D, 900.0f, 2, disp, NULL);
}

void portAskCardPad(PADStatus* pads) {
    static u16 sHeld = 0xFFFF, sSwallow;
    u16 now = 0, pressed;
    int i;
    if (sState != 1) {
        if (sSwallow != 0) {
            u16 still = 0;
            for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
                if (pads[i].err == PAD_ERR_NONE) {
                    still |= pads[i].button & sSwallow;
                    pads[i].button &= (u16)~sSwallow;
                }
            }
            sSwallow = still; /* (the A that answered isn't the field's too) */
        }
        sHeld = 0xFFFF; /* (what's held as it opens doesn't count until let go) */
        return;
    }
    portMenuMark(0xF); /* (anyone's, every controller's confirm and back: port/include/port/menu_buttons.h) */
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (pads[i].err == PAD_ERR_NONE) {
            now |= pads[i].button;
            if (pads[i].stickX > 48) {
                now |= PAD_BUTTON_RIGHT;
            } else if (pads[i].stickX < -48) {
                now |= PAD_BUTTON_LEFT;
            }
        }
    }
    pressed = now & (u16)~sHeld;
    sHeld = now;
    if (sAge > 8) {
        if ((pressed & (PAD_BUTTON_B | PAD_BUTTON_START)) && sCard.back >= 0) {
            sSwallow = now & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START);
            finish(sCard.back, "B");
        } else if (pressed & PAD_BUTTON_A) {
            sSwallow = now & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_START);
            finish(sChosen, "A");
        } else if (pressed & PAD_BUTTON_RIGHT) {
            if (sChosen + 1 < sCard.count) {
                sChosen++;
                portUiSfx(PORT_UI_SFX_MOVE);
            }
        } else if (pressed & PAD_BUTTON_LEFT) {
            if (sChosen > 0) {
                sChosen--;
                portUiSfx(PORT_UI_SFX_MOVE);
            }
        }
    }
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        pads[i].button = 0;
        pads[i].stickX = pads[i].stickY = 0;
        pads[i].substickX = pads[i].substickY = 0;
        pads[i].triggerLeft = pads[i].triggerRight = 0;
        pads[i].analogA = pads[i].analogB = 0;
        pads[i].extButton = 0;
    }
}
