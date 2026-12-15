/* The party modes' shared game side (port/include/port/party.h): one hook on
 * marioStMain runs each mode's frame, the pad hook hands the controllers to
 * a party game that's up, and a small generator of their own (the game's
 * random numbers are never touched, so drawing and dealing change nothing in
 * the game). Nothing happens until a mode is started. */
#include "port/party.h"
#include "port/moderun.h"
#include "port/button_markup.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/platform.h"
#include "port/text_scale.h"
#include "port/ui_kit.h"
#include "battle/battle_monosiri.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "driver/icondrv.h"
#include "driver/windowdrv.h"
#include "evt/evt_story.h"
#include "icon_ids.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/pad.h>

#include <math.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

unsigned long long portPartyHash(const char* text) {
    unsigned long long h = 1469598103934665603ull;
    if (text == NULL) {
        return h;
    }
    while (*text != '\0') {
        h ^= (unsigned char)*text++;
        h *= 1099511628211ull;
    }
    return h;
}

/* splitmix64 */
unsigned portPartyNext(PortPartyRand* r) {
    unsigned long long z = (r->s += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return (unsigned)((z ^ (z >> 31)) >> 32);
}

int portPartyBelow(PortPartyRand* r, int n) {
    return n <= 1 ? 0 : (int)(portPartyNext(r) % (unsigned)n);
}

int portPartyFieldReady(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && marioStGetSystemLevel() == 0 &&
           marioChkKey() && marioChkCtrl();
}

/* --- drawing --------------------------------------------------------------- */

/* the game's menu window (winmgr's white paper, ink text: the role of a board the player reads and picks from,
   port/ui_kit.h PORT_UI_WIN_MENU), not the navy system window the save prompts use */
void portPartyWindow(float x, float y, float w, float h) {
    portUiWindow(x, y, w, h, PORT_UI_WHITE, 1.0f, 0.0f);
}

void portPartyWindowTurned(float x, float y, float w, float h, float scale, float turn) {
    portUiWindow(x, y, w, h, PORT_UI_WHITE, scale, turn);
}

/* the system windows opened lately: closed (shrinking, turning away) once no longer drawn */
#define OPEN_MAX 8
static PortUiOpen* sOpen[OPEN_MAX];

static unsigned frameNow(void) {
    return gp != NULL ? (unsigned)gp->retraceCount : 0;
}

int portPartyWindowOpen(PortUiOpen* o, float x, float y, float w, float h) {
    const unsigned now = frameNow();
    int age, i, spare = -1;
    if (!o->live || now - o->last > 2) {
        portUiOpenStart(o, o->sound); /* (drawn again after a gap: opens again) */
    }
    o->last = now;
    o->x = x;
    o->y = y;
    o->w = w;
    o->h = h;
    for (i = 0; i < OPEN_MAX && sOpen[i] != o; i++) {
        if (sOpen[i] == NULL && spare < 0) {
            spare = i;
        }
    }
    if (i == OPEN_MAX && spare >= 0) {
        sOpen[spare] = o;
    }
    age = portUiOpenAge(o);
    portPartyWindowTurned(x, y, w, h, portUiOpenScale(age, 0), portUiOpenTurn(age, 0));
    return portUiOpenStill(age, 0);
}

static void closingDisp(CameraId camId, void* param) {
    const PortUiOpen* o = (const PortUiOpen*)param;
    const int age = (int)(frameNow() - o->start);
    (void)camId;
    if (!o->live && o->w > 0.0f) {
        portPartyWindowTurned(o->x, o->y, o->w, o->h, portUiOpenScale(age, 1), portUiOpenTurn(age, 1));
    }
}

void portPartyWindowsTick(void) {
    static unsigned sTicked = 0xFFFFFFFFu;
    const unsigned now = frameNow();
    int i;
    if (now == sTicked) {
        return; /* (once a frame, whoever calls first) */
    }
    sTicked = now;
    for (i = 0; i < OPEN_MAX; i++) {
        PortUiOpen* o = sOpen[i];
        if (o == NULL) {
            continue;
        }
        if (o->live && now - o->last >= 2) {
            o->live = 0; /* no longer drawn: it closes */
            o->start = now;
            if (o->sound) {
                portUiSfx(PORT_UI_SFX_CLOSE);
            }
        }
        if (o->live) {
            continue;
        }
        if (o->w > 0.0f && now - o->start < PORT_UI_OPEN_FRAMES) {
            dispEntry(CAMERA_2D, 904.0f, 1, closingDisp, o);
        } else {
            o->w = 0.0f;
            sOpen[i] = NULL;
        }
    }
}

/* The party games' letters at their size times Large text and a phone's floor (port/include/port/text_scale.h),
 * to a fifth larger: measured, wrapped and drawn alike, so a game's own lists (laid out from
 * portPartyTextWidth and portPartyTextLines) follow, and its fixed row steps still hold them. */
static float grown(float scale) {
    return portUiGameScale(scale, scale * 1.2f);
}

static float widthAt(const char* text, float scale) {
    return (float)FontGetMessageWidth(text) * scale;
}

float portPartyTextWidth(const char* text, float scale) {
    return widthAt(text, grown(scale));
}

static GXColor colour(unsigned rgba) {
    GXColor c;
    c.r = (u8)(rgba >> 24);
    c.g = (u8)(rgba >> 16);
    c.b = (u8)(rgba >> 8);
    c.a = (u8)rgba;
    return c;
}

void portPartyCursor(float x, float y, float scale) {
    /* (as winmgr.c's select lists draw theirs: flipped to point right; bobbing as the file menu's) */
    const float bob = gp != NULL ? 2.0f * sinf((float)gp->retraceCount * 0.25f) : 0.0f;
    iconDispGx(&(Vec){x + bob, y, 1.0f}, (ICON_DISP_2D | ICON_DISP_FLIP_X), ICON_1F0, scale);
    winFontInit(); /* (the font's set-up again for the text after it) */
}

static int sMeasure; /* portPartyTextAbove: count the lines, draw nothing */

int portPartyTextLines(float scale, float width, const char* text) {
    int lines;
    sMeasure = 1;
    lines = portPartyText(0.0f, 0.0f, scale, 0, width, text);
    sMeasure = 0;
    return lines;
}

int portPartyTextAbove(float x, float y, float scale, unsigned rgba, float width, const char* text) {
    const int lines = portPartyTextLines(scale, width, text);
    return portPartyText(x, y + (float)(lines > 0 ? lines - 1 : 0) * 24.0f * grown(scale), scale, rgba, width, text);
}

int portPartyText(float x, float y, float scale, unsigned rgba, float width, const char* text) {
    char line[256];
    const char* p = text;
    int lines = 0;
    const float textWas = portButtonsGameTextScale(grown(scale));
    /* a {A} in it: centred on the capitals at this text's size (button_markup.h; measured and drawn alike) */
    scale = grown(scale); /* (Large text: above) */
    if (!sMeasure) {
        winFontInit();
    }
    while (p != NULL && *p != '\0' && lines < 12) {
        size_t len = strlen(p), fit = len, k;
        if (len >= sizeof(line)) {
            len = fit = sizeof(line) - 1;
        }
        memcpy(line, p, len);
        line[len] = '\0';
        if (width > 0.0f && widthAt(line, scale) > width) {
            fit = 0;
            for (k = 1; k <= len; k++) {
                if (p[k] == ' ' || p[k] == '\0') {
                    line[k] = '\0';
                    if (widthAt(line, scale) <= width) {
                        fit = k;
                    }
                    memcpy(line, p, len);
                    line[len] = '\0';
                }
            }
            if (fit == 0) {
                fit = len;
            }
            line[fit] = '\0';
        }
        if (!sMeasure) {
            winFontSet((Vec){x, y - (float)lines * 24.0f * scale, 0.0f}, (Vec){scale, scale, scale}, colour(rgba),
                       "%s", line);
        }
        lines++;
        p += fit;
        while (*p == ' ') {
            p++;
        }
    }
    portButtonsGameTextScale(textWas);
    return lines;
}

/* --- the controllers --------------------------------------------------------- */

static unsigned short sPressed[PAD_MAX_CONTROLLERS], sHeld[PAD_MAX_CONTROLLERS];
static unsigned sConnected;

unsigned short portPartyPressed(int pad) {
    return pad >= 0 && pad < PAD_MAX_CONTROLLERS ? sPressed[pad] : 0;
}

unsigned portPartyConnected(void) {
    return sConnected;
}

static int padsTaken(void) {
    return portQuizPad() || portCardsPad();
}

void portPartyPad(struct PADStatus* pads) {
    static unsigned short sSwallow[PAD_MAX_CONTROLLERS]; /* held as a party game ended: not the game's until let go */
    static int sWasTaken;
    int i;
    if (!padsTaken()) {
        for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
            if (sWasTaken) {
                sSwallow[i] = sHeld[i] & (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y |
                                          PAD_TRIGGER_Z | PAD_BUTTON_START);
            }
            sSwallow[i] &= pads[i].button; /* (the A that left a duel would talk to the card player again) */
            pads[i].button &= (unsigned short)~sSwallow[i];
            sHeld[i] = pads[i].button; /* what's held as a game starts doesn't count until let go */
            sPressed[i] = 0;
        }
        sWasTaken = 0;
        return;
    }
    sWasTaken = 1;
    sConnected = 0;
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        unsigned short now = 0;
        if (pads[i].err == PAD_ERR_NONE) {
            sConnected |= 1u << i;
            now = pads[i].button;
            if (pads[i].stickY > 48) {
                now |= PAD_BUTTON_UP;
            } else if (pads[i].stickY < -48) {
                now |= PAD_BUTTON_DOWN;
            }
            if (pads[i].stickX > 48) {
                now |= PAD_BUTTON_RIGHT;
            } else if (pads[i].stickX < -48) {
                now |= PAD_BUTTON_LEFT;
            }
        }
        sPressed[i] = (unsigned short)(now & ~sHeld[i]);
        sHeld[i] = now;
        /* the game gets nothing while a party game is up */
        pads[i].button = 0;
        pads[i].stickX = pads[i].stickY = pads[i].substickX = pads[i].substickY = 0;
        pads[i].triggerLeft = pads[i].triggerRight = pads[i].analogA = pads[i].analogB = 0;
#ifdef TARGET_PC
        pads[i].extButton = 0;
#endif
    }
}

/* --- the enemies --------------------------------------------------------------- */

const PortCardStats* portPartyStats(int unit) {
    int lo = 0, hi = gPortCardStatsCount - 1;
    while (lo <= hi) { /* sorted by kind */
        const int mid = (lo + hi) / 2;
        if (gPortCardStats[mid].unit == unit) {
            return &gPortCardStats[mid];
        }
        if (gPortCardStats[mid].unit < unit) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return NULL;
}

int portPartyEnemyListed(int unit) {
    const TattleEntry* t;
    if (unit <= 0 || unit >= PORT_PARTY_UNITS) {
        return 0;
    }
    /* as the Journal lists them (win_log.c): the second forms of a few are the same entry */
    if (unit == UNIT_BELDAM_CHAPTER2 || unit == UNIT_MARILYN_CHAPTER2 || unit == UNIT_DOOPLISS_CHAPTER4_FIGHT1 ||
        unit == UNIT_BOWSER_CHAPTER3) {
        return 0;
    }
    t = battleGetUnitMonosiriPtr(unit);
    return t != NULL && t->tattleLogTag != NULL && t->enemyTag != NULL && portPartyStats(unit) != NULL;
}

int portPartyEnemyTattled(int unit) {
    return gp != NULL && portPartyEnemyListed(unit) && swGet(unit + GSWF_TATTLE_BASE) != 0;
}

const char* portPartyEnemyName(int unit) {
    const TattleEntry* t;
    const char* text;
    if (unit <= 0 || unit >= PORT_PARTY_UNITS) {
        return "";
    }
    t = battleGetUnitMonosiriPtr(unit);
    if (t == NULL || t->enemyTag == NULL) {
        return "";
    }
    text = msgSearch(t->enemyTag);
    return text != NULL ? text : "";
}

/* --- the frame ------------------------------------------------------------------ */

static void frameHook(void) {
    portPartyWindowsTick(); /* (the system windows no longer drawn close) */
    portModeRunPartyFrame(); /* (tests: $TTYD_MODERUN's party runs, port/include/port/moderun.h) */
    portBingoFrame();
    portQuizFrame();
    portCardsFrame();
    portDailyFrame();
}

void portPartyInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portCardsStageInit(); /* (Tattle cards 2.0's stage map and battle hooks) */
}
