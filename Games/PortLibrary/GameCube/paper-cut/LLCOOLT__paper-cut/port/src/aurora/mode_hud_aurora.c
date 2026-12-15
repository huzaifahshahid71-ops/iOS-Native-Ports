/* The modes' boxes at the top of the picture, in the game's look (port/include/port/mode_hud.h): posted by the
 * features' overlay functions in the ImGui pass, drawn by the game's 2D camera with its window frame and font. */
#include "port/mode_hud.h"
#include "port/modes.h"
#include "port/hook_list.h"
#include "port/hud.h"
#include "port/mod_host.h"
#include "port/platform.h"
#include "port/speech.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle.h"
#include "driver/dispdrv.h"
#include "driver/fadedrv.h"
#include "driver/seqdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include "wide_x.h"
#include <dolphin/vi.h>
#include <stdio.h>
#include <string.h>

extern BinaryFontHeader* pfh; /* fontmgr.c: the font, NULL until the logos load it */
float portHudStatusBarBottom(void); /* statuswindow.c: the bar's rows alone (no BINGO cards), units under the top */
float portHudCardsBottom(void);     /* statuswindow.c: the BINGO cards' small row's bottom, units under the top; 0 none */
int portHudMenuHints(float* right, float* top); /* statuswindow.c (port/hud.h): the D-pad's menu hints low left */
int portAudienceWinRect(float out[4]);          /* battle_audience.c: the audience count's plate, low left */

#define BOXES 8
#define ROWS 24
#define TEXT 160

enum { KIND_TEXT, KIND_BAR };

typedef struct Row {
    int box;
    int kind;
    int size;
    char left[TEXT];
    char right[64];
    int leftTone, rightTone;
    float fill;
    int open, parts;
} Row;

typedef struct Box {
    int at;
    float minWidth;
} Box;

static Box sBoxes[BOXES];
static Row sRows[ROWS];
static int sBoxCount, sRowCount;

static float sBottom;      /* the boxes' bottom as last drawn, 2D units under the top (0: none) */
static u32 sBottomFrame;   /* when */
static float sLowTop = -1000.0f; /* the low boxes' top as last drawn (2D y), -1000 none: the kit's low notices stand on it */
/* each top box as last drawn: its x span and its bottom (2D units, y up), for what stands beside it rather than
   under it (portModeHudBottomOver: the replay's and a board run's labels at the left sat under the right's box) */
static float sSpanX0[BOXES], sSpanX1[BOXES], sSpanLow[BOXES];
static int sSpanCount;
static float sReserve;     /* the bar's open rows' bottom, a share of the height (kept from the last bar drawn) */
static int sBattleSeen;    /* this battle's status bar has come in: the boxes stay */
static int sBattleArmed;   /* this battle's own bar seen away (not the field's last one, still counted) */
static int sBattleFrames;  /* frames of this battle before its bar came in */
static int sBattleCalm;    /* of those, frames in a row with no fade running and no run's black held */
#define BATTLE_CALM 20
static int sArmedFrame;          /* the frame they were armed at, */
static const char* sArmedWhy;    /* and why (NULL once told) */
#define BATTLE_OPEN_CAP 600 /* (a fade that never reports finished: the boxes come anyway) */
/* BOX_SOLID: in a battle the boxes are in or out with the status bar, never half: their alpha followed the bar's
   slide, so for a second they stood see-through and the Pit's hanging spike pins read through the floor pill
   ("Pit of 1000: floor 11" faint, half hidden, r62_adfix_d3 at 425 s). They come in over BOX_IN's few frames
   once the bar is half in, and stand solid from then. */
#define BOX_IN 0.25f
static int sEnding;        /* the battle's end (its results: the Star Points) */
static u32 sEndingFrame;   /* when */
static float sAlpha = 1.0f;
/* the bottom's boxes in a battle (a raid's bar) wait for the first command menu: a boss's opening (Gloomtail's
   zoom and speech) is the game's own show; r31's raid bar was up for the zoom, away for the speech, back for the
   zoom's end. In over 10 frames once the menu has been up */
static float sAlphaIntro = 1.0f;
static int sCommandSeen; /* this battle's command menu has been up */
static int sCommandUp;   /* the command menu is up now (its weapon icons over Mario, high on the left half) */
#define COMMAND_CLEAR_X (-20.0f) /* the right's boxes' left edge while it's up: the screen's middle, about */
/* the top's boxes in a battle, once in: they come and go with the status bar (away during an action, as the
   game's own HUD is), so they never cover an action command's "Nice!", the damage or a jump's arc; the bottom's
   (a raid's bar) stay */
static float sAlphaTop = 1.0f;
/* in the field: the boxes come in once the room has (its fade in over), and go as it fades out: a room's hint
   stood at full strength over the black of the room still fading in */
static float sAlphaField = 1.0f;
static int sFieldCalm; /* frames of the room up with no fade running */
#define FIELD_CALM 4   /* (the way in's fade starts a frame or two into the room) */

/* the Star Points banner's bottom at a battle's end, 2D units under the picture's top (its letters' centre at
   y 60, US; the shadow and the bigger languages' letters included) */
#define BANNER_BOTTOM (240.0f - 60.0f + 30.0f)
/* the top's boxes' top through a battle's end: under that banner's band and under the game's window of the
   Star Points earned (battle_seq_end.c: y 21 to -3, in the middle) */
#define ENDING_TOP -10.0f
/* the right's boxes there instead: right under the band, beside that window (which ends at x 89), narrowed to
   fit: lower, a box's foot sat on Mario's cap (he stands in the middle as the battle ends) */
#define ENDING_TOP_RIGHT (240.0f - BANNER_BOTTOM - GAP)
#define ENDING_RIGHT_W 190.0f
#define ENDING_WINDOW_RIGHT 89.0f /* the Star Points window's right end */
#define ENDING_ORB_GAP 36.0f      /* the air kept between it and the box */

#define PAD_X 10.0f
#define PAD_Y 6.0f
#define GAP 6.0f   /* between stacked boxes */
#define EDGE 16.0f /* from the frame's right edge (8 read as touching it: the game's own HUD keeps more) */
#define MAX_W 560.0f
/* the font's cell keeps room under the letters: drawn this much lower in their row, the box's padding reads the
   same above and below (the text sat high, its bottom padding twice the top's) */
#define TEXT_DROP 2.5f

static float scaleOf(int size) {
    return size == PORT_MODE_HUD_SMALL ? 0.58f : size == PORT_MODE_HUD_BIG ? 0.9f : 0.68f;
}

/* the kit's ink-on-white tones (port/ui_kit.h) */
static unsigned toneOf(int tone, float alpha) {
    static const unsigned kTones[] = {
        PORT_UI_INK, PORT_UI_GOLD, PORT_UI_GOOD, PORT_UI_RED,
        0x505050FFu, /* (a quiet note: the kit's 808080 read faint on the see-through white over a light room, r62's
                        ghost race split line) */
        PORT_UI_BLUE,
        PORT_UI_INK, /* (a heading: ink as the game's own labels; dark grey on the see-through white read as off) */
    };
    return portUiFade(kTones[tone >= 0 && tone < (int)(sizeof(kTones) / sizeof(kTones[0])) ? tone : 0], alpha);
}

void portModeHudPass(void) {
    sBoxCount = 0;
    sRowCount = 0;
}

void portModeHudBox(int at, float minWidth) {
    if (sBoxCount >= BOXES) {
        return;
    }
    sBoxes[sBoxCount].at = at;
    sBoxes[sBoxCount].minWidth = minWidth;
    sBoxCount++;
}

static Row* newRow(void) {
    Row* r;
    if (sBoxCount == 0 || sRowCount >= ROWS) {
        return NULL;
    }
    r = &sRows[sRowCount++];
    memset(r, 0, sizeof(*r));
    r->box = sBoxCount - 1;
    return r;
}

/* the longest start of text (game encoding) ending before a space that fits room font units; -1 when none */
static int breakAt(char* text, float room) {
    int cut = -1, i;
    for (i = 1; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            text[i] = '\0';
            if ((float)FontGetMessageWidth(text) <= room) {
                cut = i;
            }
            text[i] = ' ';
        }
    }
    return cut;
}

void portModeHudRow(const char* left, int leftTone, const char* right, int rightTone, int size) {
    char text[TEXT] = "";
    const char* at;
    if (left != NULL) {
        portTextForGame(left, text, sizeof(text));
    }
    at = text;
    for (;;) {
        Row* r = newRow();
        char line[TEXT];
        int cut = -1;
        if (r == NULL) {
            return;
        }
        r->kind = KIND_TEXT;
        r->size = size;
        r->leftTone = leftTone;
        r->rightTone = rightTone;
        snprintf(line, sizeof(line), "%s", at);
        /* a line alone too long for the widest box: broken between words onto rows of its own (a language's
           longer words); a text with no spaces (Japanese) is narrowed to fit instead (rowWidth) */
        if (right == NULL && pfh != NULL && (float)FontGetMessageWidth(line) * scaleOf(size) > MAX_W - PAD_X * 2.0f) {
            /* (into rows of about the same width: Boss Rush 2.0's phase line left "hit!" alone on its second row,
               and the box as wide as the picture) */
            const float room = (MAX_W - PAD_X * 2.0f) / scaleOf(size), all = (float)FontGetMessageWidth(line);
            const int rows = (int)(all / room) + 1;
            cut = breakAt(line, all / (float)rows + 40.0f);
            if (cut <= 0) {
                cut = breakAt(line, room);
            }
        }
        if (cut > 0) {
            line[cut] = '\0';
        }
        snprintf(r->left, sizeof(r->left), "%s", line);
        if (cut <= 0) {
            if (right != NULL) {
                portTextForGame(right, r->right, sizeof(r->right));
            }
            return;
        }
        at += cut + 1;
    }
}

void portModeHudBar(float fill, int open, int parts) {
    Row* r = newRow();
    if (r == NULL) {
        return;
    }
    r->kind = KIND_BAR;
    r->fill = fill < 0.0f ? 0.0f : fill > 1.0f ? 1.0f : fill;
    r->open = open;
    r->parts = parts;
}

float portModeHudTop(void) {
    /* (under the status bar a clear line of air: GAP alone left the rogue run's box 3 px under the coin row) */
    const float below = sReserve > 0.0f ? sReserve * 480.0f + GAP * 2.0f : 10.0f;
    return 240.0f - below;
}

/* keys a mode draws itself just under its box (a level's Start again / Leave): the room they take, so the kit's
   notices at the top go under them too (the Playbill's "+10 tickets" toast lay under the level's keys, its words
   showing between them: r64_levelslua level_timer_ui) */
static float sUnderX0, sUnderX1, sUnderLow; /* 2D units, y up */
static u32 sUnderFrame;
static int sUnderSet;

void portModeHudReserveUnder(float x0, float x1, float bottomY) {
    sUnderX0 = x0;
    sUnderX1 = x1;
    sUnderLow = bottomY;
    sUnderFrame = (u32)VIGetRetraceCount();
    sUnderSet = 1;
}

static float underBelow(float x0, float x1) {
    if (!sUnderSet || (u32)VIGetRetraceCount() - sUnderFrame > 3u || sUnderX0 >= x1 || sUnderX1 <= x0) {
        return 0.0f;
    }
    return 240.0f - sUnderLow;
}

float portModeHudBoxesBottom(void) {
    if (sBottom > 0.0f && (u32)VIGetRetraceCount() - sBottomFrame <= 3u) {
        return sBottom >= 480.0f ? 1.0f : sBottom / 480.0f;
    }
    return 0.0f;
}

float portModeHudBottom(void) {
    float below = 0.0f;
    if (sBottom > 0.0f && (u32)VIGetRetraceCount() - sBottomFrame <= 3u) {
        below = sBottom;
    }
    if (underBelow(-10000.0f, 10000.0f) > below) {
        below = underBelow(-10000.0f, 10000.0f);
    }
    if (sEnding && (u32)VIGetRetraceCount() - sEndingFrame <= 3u && below < BANNER_BOTTOM) {
        /* a battle's end: "You got N Star Points!" (eff_pointget.c, the 2D camera's y 60, about 40 tall) flies
           across under the status bar; a toast then goes under it, not through it */
        below = BANNER_BOTTOM;
    }
    if (below <= 0.0f) {
        return 0.0f;
    }
    return below >= 480.0f ? 1.0f : below / 480.0f;
}

float portModeHudLowTop(void) {
    return sLowTop > -1000.0f && (u32)VIGetRetraceCount() - sBottomFrame <= 3u ? sLowTop : -1000.0f;
}

float portModeHudBottomOver(float x0, float x1) {
    float below = 0.0f;
    int i;
    if (sBottom > 0.0f && (u32)VIGetRetraceCount() - sBottomFrame <= 3u) {
        for (i = 0; i < sSpanCount; i++) {
            if (sSpanX0[i] < x1 && sSpanX1[i] > x0 && 240.0f - sSpanLow[i] > below) {
                below = 240.0f - sSpanLow[i];
            }
        }
    }
    if (underBelow(x0, x1) > below) {
        below = underBelow(x0, x1);
    }
    if (sEnding && (u32)VIGetRetraceCount() - sEndingFrame <= 3u && below < BANNER_BOTTOM) {
        below = BANNER_BOTTOM; /* (the Star Points banner flies across the whole width) */
    }
    if (below <= 0.0f) {
        return 0.0f;
    }
    return below >= 480.0f ? 1.0f : below / 480.0f;
}

/* --- a run's result ----------------------------------------------------------------------------------- */

#define RESULTS 6
#define RESULT_FRAMES 480u /* 8 s */

int portModeHudResult(const char* id, unsigned serial, const char* gameText) {
    static struct {
        char id[24];
        unsigned serial;
        int waiting;
        u32 since;
    } sResults[RESULTS];
    const u32 now = (u32)VIGetRetraceCount();
    int i;
    if (serial == 0 || id == NULL || gameText == NULL) {
        return 2;
    }
    for (i = 0; i < RESULTS && sResults[i].id[0] != '\0' && strcmp(sResults[i].id, id) != 0; i++) {
    }
    if (i == RESULTS) {
        return 2;
    }
    if (sResults[i].id[0] == '\0') {
        snprintf(sResults[i].id, sizeof(sResults[i].id), "%s", id);
    }
    if (sResults[i].serial != serial) {
        sResults[i].serial = serial;
        sResults[i].waiting = 1;
    }
    if (sResults[i].waiting) {
        if (gp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || !fadeIsFinish() || portModeHoldingBlack()) {
            return 0;
        }
        sResults[i].waiting = 0;
        sResults[i].since = now;
        printf("[mode-hud] result card %s\n", id);
        fflush(stdout);
    }
    if (now - sResults[i].since >= RESULT_FRAMES) {
        return 2;
    }
    portUiPostNotice(id, PORT_UI_AT_TOP, PORT_UI_SOUND, gameText);
    return 1;
}

/* --- drawing ------------------------------------------------------------------------------------------ */

static float rowHeight(const Row* r) {
    return r->kind == KIND_BAR ? 14.0f : 24.0f * scaleOf(r->size) + 2.0f;
}

static float textWidth(const char* s, float scale) {
    return s[0] != '\0' ? portUiTextWidth(s, scale) : 0.0f;
}

/* a row's width at its size; *squeeze: the scale that fits it in MAX_W */
static float rowWidth(const Row* r, float* scale) {
    float w;
    *scale = scaleOf(r->size);
    if (r->kind == KIND_BAR) {
        return 0.0f;
    }
    w = textWidth(r->left, *scale) + (r->right[0] != '\0' ? 16.0f + textWidth(r->right, *scale) : 0.0f);
    if (w > MAX_W - PAD_X * 2.0f) {
        *scale *= (MAX_W - PAD_X * 2.0f) / w;
        w = MAX_W - PAD_X * 2.0f;
    }
    return w;
}

/* a battle's end beside the Star Points: a run's line on its own row over its clock, as large as fits the room
 * (ENDING_RIGHT_W), never under the kit's smallest letters */
static float sEndingW = ENDING_RIGHT_W; /* the room this frame (disp: clear of the Star Points window) */

static float clockLabelScale(const Row* r) {
    const float room = sEndingW - PAD_X * 2.0f;
    const float full = textWidth(r->left, 1.0f);
    float s = scaleOf(r->size);
    if (full > 0.0f && full * s > room) {
        s = room / full;
        s = s < PORT_UI_TEXT_MIN ? PORT_UI_TEXT_MIN : s;
    }
    return s;
}

static void text(float x, float y, float scale, unsigned rgba, const char* s) {
    if (s[0] != '\0') {
        portUiText(x, y, scale, rgba, PORT_UI_LEFT, 0.0f, s);
    }
}

static void disp(CameraId camId, void* param) {
    const u32 seed = portRandState(); /* (the font takes the game's random numbers: kept, for online play) */
    const float right = 304.0f + portWideHudEdgeDx(1) - EDGE;
    /* the right's box at a battle's end: never closer than ENDING_ORB_GAP to the Star Points window (to x 89), so
       at 4:3 it is narrower than ENDING_RIGHT_W (r31: the refight's box butted against the window's orbs) */
    sEndingW = right - (ENDING_WINDOW_RIGHT + ENDING_ORB_GAP);
    sEndingW = sEndingW > ENDING_RIGHT_W ? ENDING_RIGHT_W : sEndingW;
    /* a battle's end: the top's boxes lower, clear of "You got N Star Points!" (a run's clock is the recorded
       one, still running until the fight's script ends: it showed 0:04.6 as the box went and the result said
       0:06.9; now it is seen running on to the result's time) */
    const float top = sEnding && portModeHudTop() > ENDING_TOP ? ENDING_TOP : portModeHudTop();
    float topRight = sEnding && portModeHudTop() > ENDING_TOP_RIGHT ? ENDING_TOP_RIGHT : top, topCentre = top,
          topLeft = top, low = 240.0f, bottomUp = -240.0f + 16.0f;
    sSpanCount = 0;
    /* A battle's BINGO cards (battle_break_slot.c: the small row at the right, under the Star Power gauge, from
       the first card won to the battle's end): the right's boxes stand under the row, not under its cards (a
       card's star sat on a box's first line). Eased down as the first card comes, so the box doesn't jump. */
    static float sCardDrop;
    const float cards = portHudCardsBottom();
    /* (the row's foot as the game reports it is the cards' middle line: half a card, 18, more) */
    const float cardTop = cards > 0.0f ? 240.0f - cards - 18.0f - GAP : 240.0f;
    const float wantDrop = topRight > cardTop ? topRight - cardTop : 0.0f;
    int b, i;
    sCardDrop = wantDrop > sCardDrop + 4.0f ? sCardDrop + 4.0f : wantDrop < sCardDrop - 4.0f ? sCardDrop - 4.0f : wantDrop;
    topRight -= sCardDrop;
    (void)camId;
    (void)param;
    for (b = 0; b < sBoxCount; b++) {
        float w = sBoxes[b].minWidth, h = PAD_Y * 2.0f, x, y, s, narrow = 1.0f;
        int clock = 0; /* a battle's end: the rows' right texts (the clock) alone */
        const float alpha = sBoxes[b].at == PORT_MODE_HUD_BOTTOM ? sAlpha * sAlphaIntro : sAlphaTop;
        int any = 0;
        for (i = 0; i < sRowCount; i++) {
            if (sRows[i].box == b) {
                const float rw = rowWidth(&sRows[i], &s);
                w = rw > w ? rw : w;
                h += rowHeight(&sRows[i]);
                any = 1;
            }
        }
        if (!any || alpha <= 0.02f) {
            continue; /* (nothing in it, or away: a toast needn't clear it either) */
        }
        if (sEnding && sBoxes[b].at != PORT_MODE_HUD_BOTTOM) {
            /* a battle's end is the game's own show: the Star Points gathered, "You got N Star Points!". Only a
               run's clock (a row with its time at the right, ink) stays there, beside them; any other top box waits
               for the field. The Roguelike's "floor 5/5" box lay across the points and the banner, and a box narrowed
               beside them came out an empty grey pill (lab_rogue_play 62-65 s, gc2_play_pad 72 s, r62_adfix14) */
            int timed = 0;
            for (i = 0; i < sRowCount; i++) {
                if (sRows[i].box == b && sRows[i].kind == KIND_TEXT && sRows[i].right[0] != '\0' &&
                    sRows[i].rightTone == PORT_MODE_HUD_INK) {
                    timed = 1;
                }
            }
            if (!timed) {
                continue;
            }
        }
        w += PAD_X * 2.0f;
        w = w > MAX_W ? MAX_W : w;
        if (sEnding && sBoxes[b].at == PORT_MODE_HUD_RIGHT && w > sEndingW) {
            /* too wide for the room beside the Star Points: a row with a clock at its right (ink: a run's
               line and time) keeps the clock alone, at its own size (the whole row narrowed to fit had the
               smallest letters on the screen); any other is narrowed, as a long row is */
            float clockW = 0.0f;
            int clockOnly = 1;
            for (i = 0; i < sRowCount; i++) {
                const Row* r = &sRows[i];
                if (r->box != b) {
                    continue;
                }
                if (r->kind == KIND_TEXT && r->right[0] == '\0' && r->size == PORT_MODE_HUD_SMALL) {
                    continue; /* (a small row under the run's line: a condition, a phase's line; left out) */
                }
                if (r->kind != KIND_TEXT || r->right[0] == '\0' || r->rightTone != PORT_MODE_HUD_INK) {
                    clockOnly = 0;
                } else if (textWidth(r->right, scaleOf(r->size)) > clockW) {
                    clockW = textWidth(r->right, scaleOf(r->size));
                }
            }
            if (clockOnly && clockW > 0.0f && clockW + PAD_X * 2.0f <= sEndingW) {
                /* the line over its clock, two rows: the clock at its own size, the line as large as fits
                   (never under the kit's smallest). The clock alone was a bare "0:09.4" pill: what it timed gone */
                clock = 1;
                w = clockW;
                h = PAD_Y * 2.0f;
                for (i = 0; i < sRowCount; i++) {
                    if (sRows[i].box == b && sRows[i].right[0] != '\0') {
                        const float lw = textWidth(sRows[i].left, clockLabelScale(&sRows[i]));
                        w = lw > w ? lw : w;
                        h += rowHeight(&sRows[i]) * (sRows[i].left[0] != '\0' ? 2.0f : 1.0f);
                    }
                }
                w += PAD_X * 2.0f;
            } else {
                /* (narrowed, but no letters under the kit's smallest size: wider than the room instead) */
                float smallest = 1.0f;
                for (i = 0; i < sRowCount; i++) {
                    if (sRows[i].box == b && sRows[i].kind == KIND_TEXT) {
                        rowWidth(&sRows[i], &s);
                        smallest = s < smallest ? s : smallest;
                    }
                }
                narrow = (sEndingW - PAD_X * 2.0f) / (w - PAD_X * 2.0f);
                if (smallest * narrow < PORT_UI_TEXT_MIN) {
                    narrow = PORT_UI_TEXT_MIN / smallest;
                    narrow = narrow > 1.0f ? 1.0f : narrow;
                }
                w = (w - PAD_X * 2.0f) * narrow + PAD_X * 2.0f;
                if (w > sEndingW + 1.0f && topRight > ENDING_TOP) {
                    /* still wider than the room beside the Star Points window (the kit's smallest letters
                       reached): under that window instead, not over its orbs (mm_pit1000's floor box) */
                    topRight = ENDING_TOP;
                }
            }
        }
        if (sBoxes[b].at == PORT_MODE_HUD_BOTTOM) {
            float hintsRight, hintsTop, plate[4];
            x = -w * 0.5f;
            y = bottomUp + h;
            bottomUp += h + GAP;
            /* the D-pad's menu hints low on the left (the bar opened by Z or by standing still): the box steps
               right of them ("Journal" sat on the trophy room's hint's corner), as far as the frame's edge lets */
            if (portHudMenuHints(&hintsRight, &hintsTop) && y - h < hintsTop && x < hintsRight + GAP) {
                x = hintsRight + GAP;
                x = x + w > right ? right - w : x;
            }
            /* a battle's audience count low on the left (battle_audience.c, drawn after the boxes): the box
               starts right of its plate, narrowed to the room left there. Boss Rush 2.0's phase line ran from
               under the plate ("Lord Crump" hidden by it) across the whole width */
            if (portAudienceWinRect(plate) && y - h < plate[3] && y > plate[1] && x < plate[2] + GAP) {
                const float from = plate[2] + GAP, room = right - from;
                if (w > room && w > PAD_X * 2.0f) {
                    float smallest = 1.0f, k;
                    for (i = 0; i < sRowCount; i++) {
                        if (sRows[i].box == b && sRows[i].kind == KIND_TEXT) {
                            rowWidth(&sRows[i], &s);
                            smallest = s < smallest ? s : smallest;
                        }
                    }
                    k = (room - PAD_X * 2.0f) / (w - PAD_X * 2.0f);
                    if (smallest * k < PORT_UI_TEXT_MIN) {
                        k = PORT_UI_TEXT_MIN / smallest; /* (never under the kit's smallest letters) */
                    }
                    k = k > 1.0f ? 1.0f : k;
                    narrow *= k;
                    w = (w - PAD_X * 2.0f) * k + PAD_X * 2.0f;
                }
                /* (centred in the room right of the plate, as it was in the whole width) */
                x = from + (room - w) * 0.5f;
                x = x < from ? from : x;
            }
        } else if (sBoxes[b].at == PORT_MODE_HUD_LEFT) {
            x = -right;
            y = topLeft;
            topLeft -= h + GAP;
        } else if (sBoxes[b].at == PORT_MODE_HUD_CENTRE) {
            x = -w * 0.5f;
            y = topCentre;
            topCentre -= h + GAP;
        } else {
            if (sCommandUp && !sEnding && right - w < COMMAND_CLEAR_X && w > PAD_X * 2.0f) {
                /* a battle's command menu up: the box kept right of the middle, its rows narrowed (never under the
                   kit's smallest letters). The menu's weapon icons stood over "Boss rush 1/16: Lord Crump"
                   (J2, rf_boss_rush2.reach__rm 02_first_boss) */
                const float room = right - COMMAND_CLEAR_X;
                float smallest = 1.0f, k;
                for (i = 0; i < sRowCount; i++) {
                    if (sRows[i].box == b && sRows[i].kind == KIND_TEXT) {
                        rowWidth(&sRows[i], &s);
                        smallest = s * narrow < smallest ? s * narrow : smallest;
                    }
                }
                k = (room - PAD_X * 2.0f) / (w - PAD_X * 2.0f);
                if (smallest * k < PORT_UI_TEXT_MIN) {
                    k = PORT_UI_TEXT_MIN / smallest;
                }
                k = k > 1.0f ? 1.0f : k;
                narrow *= k;
                w = (w - PAD_X * 2.0f) * k + PAD_X * 2.0f;
            }
            x = right - w;
            y = topRight;
            topRight -= h + GAP;
        }
        /* (a dialog of the kit's over its place, a roguelike shop's or event's: the box stood inside the window's top
           corner; the window says the floor itself). A top box goes for a dialog anywhere across its band, not
           only over it: at 21:9 the roguelike's tour and pick windows stood beside the box, at 16:9 over it, so it
           was up on one and away on the other (r60_a) */
        if (sBoxes[b].at == PORT_MODE_HUD_BOTTOM ? portUiDialogCovers(x, y - h, x + w, y)
                                                 : portUiDialogCovers(-1000.0f, y - h, 1000.0f, y)) {
            continue;
        }
        /* the kit's window for its place: the battle's label in a battle, the field's counter out of one */
        portUiWindowKind(PORT_UI_WIN_AUTO, x, y, w, h, PORT_UI_WHITE, alpha);
        y -= PAD_Y;
        for (i = 0; i < sRowCount; i++) {
            const Row* r = &sRows[i];
            if (r->box != b || (clock && r->right[0] == '\0')) {
                continue;
            }
            if (r->kind == KIND_BAR) {
                portUiBar(x + PAD_X, y - 3.0f, w - PAD_X * 2.0f, r->fill, r->open ? 0xD83030FFu : 0x8890B0FFu,
                          r->parts, alpha);
            } else {
                rowWidth(r, &s);
                s *= narrow;
                if (clock) {
                    s = scaleOf(r->size);
                    if (r->left[0] != '\0') { /* (the line, then the clock on the row under it) */
                        text(x + PAD_X, y - TEXT_DROP, clockLabelScale(r), toneOf(r->leftTone, alpha), r->left);
                        y -= rowHeight(r);
                    }
                } else {
                    text(x + PAD_X, y - TEXT_DROP, s, toneOf(r->leftTone, alpha), r->left);
                }
                if (r->right[0] != '\0') {
                    text(x + w - PAD_X - textWidth(r->right, s), y - TEXT_DROP, s, toneOf(r->rightTone, alpha),
                         r->right);
                }
            }
            y -= rowHeight(r);
        }
        /* (the top's boxes: what a toast clears; at a battle's end the banner's band is what it clears) */
        if (sBoxes[b].at != PORT_MODE_HUD_BOTTOM && !sEnding && y - PAD_Y < low) {
            low = y - PAD_Y;
        }
        if (sBoxes[b].at != PORT_MODE_HUD_BOTTOM && !sEnding && sSpanCount < BOXES) {
            sSpanX0[sSpanCount] = x;
            sSpanX1[sSpanCount] = x + w;
            sSpanLow[sSpanCount] = y - PAD_Y;
            sSpanCount++;
        }
    }
    sBottom = 240.0f - low;
    sBottomFrame = (u32)VIGetRetraceCount();
    sLowTop = bottomUp > -240.0f + 16.0f ? bottomUp - GAP : -1000.0f;
    portRandSetState(seed);
}

/* after marioStMain, each game frame: the draw entered while there is something to draw */
static void frameHook(void) {
    const int seq = seqGetSeq();
    const float open = portHudStatusRowsBottomOpen();
    BattleWork* const wp = seq == SEQ_BATTLE ? _battleWorkPointer : NULL;
    const int ending = wp != NULL && BattleGetSeq(wp, SEQ_UNKNOWN) >= 3; /* (3 its end, 4 over) */
    /* a Glitz Pit condition's banner before turn 1 (battle_seq.c _rule_disp, its first 120 frames or until A/B:
       "Don't use any items!" across the middle of the top, x 277-575, y 147-177 at 853x480): the top's boxes
       wait for it to go. The Pit's round box stood over its right half. (The banner kept for the match with the
       Glitz Pit kindness enhancement is higher, above the boxes.) */
    const int ruleUp = wp != NULL && !ending && wp->fbatInfo != NULL && wp->fbatInfo->ruleType != 0 &&
                       (BattleGetSeq(wp, SEQ_TURN) == 0x3000003 || BattleGetSeq(wp, SEQ_TURN) == 0x3000004) &&
                       wp->turnCount == 1;
    if (open > 0.0f) {
        sReserve = open;
    }
    sEnding = ending;
    sEndingFrame = (u32)VIGetRetraceCount();
    if (wp == NULL) {
        sCommandSeen = 0;
        sAlphaIntro = 1.0f; /* (the field's bottom boxes as ever) */
    } else {
        sCommandSeen |= (wp->flags & BATTLE_FLAG_COMMAND_INPUT) != 0;
        sCommandUp = (wp->flags & BATTLE_FLAG_COMMAND_INPUT) != 0;
        sAlphaIntro = !sCommandSeen ? 0.0f : sAlphaIntro < 0.9f ? sAlphaIntro + 0.1f : 1.0f;
    }
    if (seq != SEQ_BATTLE) {
        sBattleSeen = 0;
        sBattleArmed = 0;
        sBattleFrames = 0;
        /* (sys_01 is the chapter's title card, a map of its own with no fade running: the card's big number
           and the run's clock were drawn through each other) */
        if (seq != SEQ_GAME || seqCheckSeq() || !fadeIsFinish() || gp == NULL ||
            strncmp(gp->currentMapName, "sys_", 4) == 0) {
            sFieldCalm = 0;
            sAlphaField = sAlphaField > 0.25f ? sAlphaField - 0.25f : 0.0f;
        } else if (++sFieldCalm > FIELD_CALM) {
            sAlphaField = sAlphaField < 0.9f ? sAlphaField + 0.1f : 1.0f;
        }
        sAlpha = sAlphaField;
        sAlphaTop = sAlphaField;
    } else if (ending) {
        /* the battle's end: the bottom's out (the battle's recap card comes there); the top's stay, lower (the
           Star Points' "You got N Star Points!" flies through where they stood) */
        /* (out in 3 frames: over 10 it stood through the recap's bar coming in at the same place, the raid's) */
        sAlpha = sAlpha > 0.34f ? sAlpha - 0.34f : 0.0f;
        /* (the top's: in again at their place under the band; they were away for the last blow) */
        sAlphaTop = sAlphaTop < 0.9f ? sAlphaTop + 0.1f : 1.0f;
    } else if (sBattleSeen) {
        /* the top's boxes with the bar from here on: out as it slides away for an action, in as it comes back */
        const float now = portHudStatusBarBottom() / 480.0f;
        float want = open > 0.0f ? (now - open * 0.5f) / (open * 0.5f) : 0.0f;
        want = want < 0.0f ? 0.0f : want > 1.0f ? 1.0f : want;
        want = ruleUp ? 0.0f : want;
        want = want >= 0.5f ? 1.0f : 0.0f; /* (BOX_SOLID) */
        /* (away at once, with the bar; back in over BOX_IN frames: they popped in whole as the bar came back while
           the camera still moved) */
        sAlphaTop = want > sAlphaTop + BOX_IN ? sAlphaTop + BOX_IN : want;
    } else {
        /* in with the battle's status bar: faded in over the second half of its slide in, then for good (its
           slide out during the attacks no longer moves or hides the boxes). Its rows alone, not the BINGO
           cards' row (drawn from the start, over the curtain), and only once this battle's bar has been seen
           away: the field's last bar, a few frames old as the battle begins, had them up over the curtain */
        const float now = portHudStatusBarBottom() / 480.0f;
        const int calm = fadeIsFinish() && !portModeHoldingBlack();
        float want;
        sBattleFrames++;
        sBattleCalm = calm ? sBattleCalm + 1 : 0;
        /* (really away, and past the frames the field's last bar still counts for: a bar still sliding in as
           the battle began, low but not gone, armed them at once and they came up under the rising curtain.
           A run's fight held black over its first frames never shows its bar away (it is in when the black
           lifts): BATTLE_CALM frames with the curtain up and no black arm them too; boss rush had no box 215
           frames into its fight, waiting on the 600-frame backstop) */
        if (!sBattleArmed && (open <= 0.0f || (sBattleFrames > 4 && now <= 0.0f) || sBattleCalm > BATTLE_CALM ||
                              sBattleFrames > BATTLE_OPEN_CAP)) {
            sBattleArmed = 1;
            /* (told once a box is there to draw: every battle arms, a plain one outside any mode logged it too) */
            sArmedFrame = sBattleFrames;
            sArmedWhy = open <= 0.0f || now <= 0.0f ? "bar away" : sBattleCalm > BATTLE_CALM ? "curtain up" : "backstop";
        }
        want = sBattleArmed && open > 0.0f ? (now - open * 0.5f) / (open * 0.5f) : 0.0f;
        want = want < 0.0f ? 0.0f : want > 1.0f ? 1.0f : want;
        if (!fadeIsFinish() && sBattleFrames <= BATTLE_OPEN_CAP) {
            want = 0.0f; /* (the curtain still on its way up: a box showed through its fringe for a frame) */
        }
        want = ruleUp ? 0.0f : want;
        want = want >= 0.5f ? 1.0f : 0.0f; /* (BOX_SOLID) */
        /* (in over BOX_IN frames: armed with the bar already in, they would pop in whole) */
        sAlpha = want > sAlpha + BOX_IN ? sAlpha + BOX_IN : want;
        if (sAlpha >= 0.95f) {
            sBattleSeen = 1;
            sAlpha = 1.0f;
        }
        sAlphaTop = sAlpha;
    }
    if (sBoxCount == 0 || sRowCount == 0 || (sAlpha * sAlphaIntro <= 0.02f && sAlphaTop <= 0.02f) || gp == NULL ||
        seqCheckSeq() ||
        (seq != SEQ_GAME && seq != SEQ_BATTLE) || (seq == SEQ_GAME && winCheck()) || portSpeechWindowUp() ||
        portModeHoldingBlack()) {
        return;
    }
    if (sArmedWhy != NULL && seq == SEQ_BATTLE && sBattleArmed) {
        printf("[mode-hud] battle boxes armed at frame %d (%s)\n", sArmedFrame, sArmedWhy);
        fflush(stdout);
    }
    sArmedWhy = NULL;
    dispEntry(CAMERA_2D, 510.0f, 1, disp, NULL);
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portModeHudInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
