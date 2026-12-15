/* Paper notes in the room (port/include/port/notes.h, docs/PAPER_NOTES.md):
 * each note the relay kept for this map stands on the ground as a written
 * sheet, as the game draws an item lying in the field: the game's own Vital
 * Paper icon (portNoteIcon), lifted a little off the ground and leaning back
 * toward the camera, bobbing and swaying gently, with a soft shadow under it
 * and now and then a glint at its corner. Gold once rated +3 or more, blue for
 * this device's own.
 *
 * Standing by one (a reach measured across the screen and into it, wider for
 * a bigger pick: Bowser's), its text comes up over it in the game's speech
 * balloon (windowdrv.c's), its tail at the note.
 *
 * By default (0.5.1's way) "{NOTE}: Read" is under it:
 * the notes' own button (Controls > Bindings' "Paper notes": C on the
 * keyboard, a controller's left shoulder, LB or L1, and the game's L, which
 * Mario doesn't use in the field), drawn as the controller in hand shows it,
 * opens it as it goes down. A is never a note's: by a note it jumps (or
 * talks, checks, opens a door) as anywhere else.
 *
 * With "Read paper notes with A" on (portNotesReadByA), it opens as an NPC
 * talks: with Mario facing it (the game's own test for an NPC: his paper's
 * side toward it), the game's own "!" spins over it (eff_mario_balloon.c's
 * drawing; the one over Mario stays down) and A opens it. An NPC nearer
 * than the note keeps A (the game gives A to the nearest of two talkable
 * things), and so does anything in front of Mario or under him that A
 * already acts on (a sign, a chest, a door, a pipe: portMarioAThing); facing
 * away, A jumps as anywhere. The notes' own button opens the near one too,
 * faced or not, with a tap (the game's L too, unless Paper Mario's Spin Dash
 * is on: then a tap of L is always the spin).
 *
 * Either way, on a touch screen (and with the
 * mouse) a tap on the sheet or its balloon opens it, and the balloon says
 * "Tap: Read". Opened, the balloon grows its rating and "Rate up / Rate
 * down / Close" (the Start menu's rating, for that one note: A or a tap
 * chooses, B or the notes' button again closes; one's own "Take back /
 * Close"), Mario and the room's NPCs held meanwhile.
 *
 * It never clips into a fence or a wall it was left against: it stands a
 * little toward the camera from where it was left, and is drawn pulled
 * toward the camera along its line of sight (pullMtx: the same on the
 * screen, nearer in depth), so only what stands well in front of it hides it.
 * Nor behind the one playing (Bowser is wide): a note right behind them
 * slides out to their side while they stand there.
 *
 * Drawn only, and opened by A only where the game has no use for it then:
 * nothing else of the game is read but where Mario, his facing, the NPC A
 * would talk to and the camera are, and the
 * font's random numbers are put back after the text (as second_player_pc.c's
 * tags). So online co-op shows the notes too, each game its own, and there
 * none opens (no "Read" under it: the games stay the same); a replay shows
 * none (portNotesOn). The near one's balloon makes way while the game holds
 * Mario (a talk, a sign, a scene). */
#define PORT_NOTES_DRAWING
#include "port/notes.h"
#include "port/bindings.h"
#include "port/button_markup.h"
#include "port/hud.h"
#include "port/luigi.h"
#include "port/menu_tap.h"
#include "port/player_menu.h"
#include "port/platform.h"
#include "port/pm64_spin.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tips.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/view.h"
#ifdef PORT_TOUCH_OVERLAY
#include "port/touch_overlay.h"
#endif
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/windowdrv.h"
#include "eff/eff_mario_balloon.h"
#include "icon_ids.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include "pmario_sound.h"
#include "system.h"
#include "wide_x.h"
#include "port/menu_tap.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOTES_MAX 16
#define NOTE_SEEN 700.0f   /* drawn this near Mario */
#define NOTE_READ_X 30.0f  /* its text shown this far across the screen from the one playing's edge */
#define NOTE_READ_Z 56.0f  /* and this far into it (the eye judges depth worst) */
#define NOTE_READ_Y 80.0f  /* and this far up or down */
#define NOTE_LIFT 6.0f     /* the letter's foot this far off the ground */
#define NOTE_TOWARD 14.0f  /* and this far toward the camera from where it was left (off a fence or wall) */
#define NOTE_SCALE 0.9f    /* the icon's size (1: a field item's) */
#define NOTE_PULL 40.0f    /* drawn this much nearer the camera (pullMtx) */
#define NOTE_LEAN 18.0f    /* degrees leaning back, its face up toward the camera */
#define NOTE_HIDDEN 30.0f  /* a note this far or more behind the one playing (and across them) slides out */
#define GLINT_EVERY 170    /* frames between a note's glints */
#define GLINT_LEN 26       /* a glint's frames */

extern BinaryFontHeader* pfh; /* fontmgr.c: the font, NULL until the logos load it */

static PortNote sNotes[NOTES_MAX];
static Vec sAt[NOTES_MAX]; /* where each is drawn this frame (standAt, slid out from behind the one playing) */
static int sSlidOut[NOTES_MAX]; /* (slid out of the way more than a little: for the tests' log) */
static int sCount;
static int sNear = -1; /* the note Mario stands by (one he faces first), or -1 */
static int sFaced = -1; /* sNear when A opens it now (faced, nothing of the game's nearer for A): its "!" up */
static float sMarkTurn; /* the "!"'s turn, 4 degrees a frame as the game's */
static const char* sFacedWhy; /* why a faced near one's A is the game's (the log, once each change) */
static int sAge;       /* frames the near one has been near (its text fades in) */
static int sBusy;      /* the game holds Mario (a talk, an event): the near one's balloon stays away */
static int sNearShown; /* frames the near one's balloon may show (none over the wheel or the notice: it fades in again) */
static char sNearId[16];
static unsigned sTick; /* frames drawn (the bob, the sway, the glint) */

/* a note slid out from behind the one playing: by id (the list is made again each frame), eased */
static struct {
    char id[16];
    float shift;
    unsigned seen;
} sSlide[NOTES_MAX];

/* the note opened (the notes' button, a tap): its own copy, kept while the view is up */
enum { OPT_UP, OPT_DOWN, OPT_TAKE, OPT_HIDE, OPT_CLOSE, OPT_COUNT };
static struct {
    int open;
    PortNote note;
    int age;         /* frames open */
    int cursor;      /* OPT_* */
    int asked;       /* a rating or a take sent, waiting for its answer */
    int taking;      /* what was asked is a take (one's own note taken back) */
    int serial;      /* portNotesAnswer's serial when it was sent */
    const char* answer; /* the answer (English, translated when drawn) */
    int held;        /* Mario and the NPCs held: given back a frame after it closes (the closing A is no jump) */
    /* where each choice was drawn (taps; x1 <= x0: not shown): x across, y its text's top, h its row's height */
    float optX0[OPT_COUNT], optX1[OPT_COUNT], optY[OPT_COUNT], optH;
    int release;     /* frames until they are */
    char heldMap[16];
} sView;

/* an A at a note, the game's as anywhere (a jump, a talk): logged once Mario's motion shows what it did */
static struct {
    int frames;
    char id[16];
} sGameA;

/* Tests ($TTYD_NOTES_TEST): what the notes drew in a frame, logged as "[notes] drawn: ..." each time it
   changes: each sheet ("sheet t0"), the balloon ("balloon t0" / "opened t0"), each text ("'Close'") and the
   arrow; so a scenario sees there is no "!" (or anything else) drawn over a note */
static char sDrawn[640], sDrawnLast[640];
static int sDrawLog = -1;

static void drawn(const char* what, const char* text) {
    size_t n;
    if (sDrawLog < 0) {
        sDrawLog = getenv("TTYD_NOTES_TEST") != NULL;
    }
    n = strlen(sDrawn);
    if (!sDrawLog || n + 4 >= sizeof(sDrawn)) {
        return;
    }
    snprintf(sDrawn + n, sizeof(sDrawn) - n, text != NULL ? "%s%s '%s'" : "%s%s", n > 0 ? "; " : "", what,
             text != NULL ? text : "");
}

/* a note's part drawn: "sheet t0" */
static void drawnOf(const char* what, const char* id) {
    char one[48];
    snprintf(one, sizeof(one), "%s %s", what, id);
    drawn(one, NULL);
}

static void drawnFlush(void) {
    if (sDrawLog > 0 && strcmp(sDrawn, sDrawnLast) != 0) {
        printf("[notes] drawn: %s\n", sDrawn[0] != '\0' ? sDrawn : "nothing");
        fflush(stdout);
        memcpy(sDrawnLast, sDrawn, sizeof(sDrawn));
    }
    sDrawn[0] = '\0';
}

/* the one playing's half width on the screen, in the field's units (Bowser is broad) */
static float bodyHalf(void) {
    switch (portPlayAs()) {
        case PORT_PLAY_AS_BOWSER: return 32.0f;
        case PORT_PLAY_AS_PEACH: return 16.0f;
        default: return 14.0f;
    }
}

/* a note's own phase, so a room's notes don't bob together */
static float phaseOf(const PortNote* n) {
    unsigned h = 2166136261u;
    const char* c;
    for (c = n->id; *c != '\0'; c++) {
        h = (h ^ (unsigned char)*c) * 16777619u;
    }
    return (float)(h % 628u) * 0.01f;
}

/* across the screen (right) and into it (forward), on the ground, from the 3D camera toward p */
static void camAxes(const Vec* p, float* rx, float* rz, float* fx, float* fz) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    float x = p->x - cam->cameraPos.x, z = p->z - cam->cameraPos.z;
    const float d = sqrtf(x * x + z * z);
    if (d > 1.0f) {
        x /= d;
        z /= d;
    } else {
        x = 0.0f;
        z = -1.0f;
    }
    *fx = x;
    *fz = z;
    *rx = -z;
    *rz = x;
}

/* where it stands: where it was left, lifted, a little toward the camera on the ground */
static Vec standAt(const PortNote* n) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    Vec at;
    float tx = cam->cameraPos.x - (float)n->x, tz = cam->cameraPos.z - (float)n->z;
    const float d = sqrtf(tx * tx + tz * tz);
    at.x = (float)n->x;
    at.y = (float)n->y + NOTE_LIFT;
    at.z = (float)n->z;
    if (d > 1.0f) {
        at.x += tx / d * NOTE_TOWARD;
        at.z += tz / d * NOTE_TOWARD;
    }
    return at;
}

u16 portNoteIcon(void) {
    return itemDataTable[ITEM_VITAL_PAPER].icon_id; /* a written sheet, lined */
}

GXColor portNoteTint(int mine, int score) {
    return mine ? (GXColor){0x9C, 0xC8, 0xFF, 0xFF}
           : score >= 3 ? (GXColor){0xFF, 0xD8, 0x60, 0xFF}
                        : (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
}

static GXColor tintOf(const PortNote* n) {
    return portNoteTint(n->mine, n->score);
}

/* The note drawn toward the camera along its line of sight, smaller by as much: it looks the same, at the
 * same place on the screen, but a fence or a wall it was left right against (NOTE_PULL units or less in
 * front of it) no longer cuts into it; what stands well in front of it still hides it. P = the pull. */
static void pullMtx(Mtx p, const Vec* at) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    const Vec eye = cam->cameraPos;
    const float dx = at->x - eye.x, dy = at->y - eye.y, dz = at->z - eye.z;
    const float d = sqrtf(dx * dx + dy * dy + dz * dz);
    float k = d > 1.0f ? (d - NOTE_PULL) / d : 1.0f;
    Mtx t;
    if (k < 0.3f) {
        k = 0.3f;
    }
    PSMTXTrans(p, -eye.x, -eye.y, -eye.z);
    PSMTXScale(t, k, k, k);
    PSMTXConcat(t, p, p);
    PSMTXTrans(t, eye.x, eye.y, eye.z);
    PSMTXConcat(t, p, p);
}

/* the GX state for the untextured shapes (the shadow, the glint): vertex colours, the depth tested, not written */
static void flatState(int additive) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, additive ? GX_BL_ONE : GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

/* the soft shadow on the ground: an ellipse, dark in the middle, gone at its edge */
static void shadowDraw(const PortNote* n, const Vec* at, float bob, Mtx pull) {
    const CameraEntry* cam = camGetCurPtr();
    const float k = 1.0f - bob * 0.04f;
    const float rx = 14.0f * k * NOTE_SCALE, rz = 8.0f * k * NOTE_SCALE;
    const float y = (float)n->y + 0.6f;
    const u8 a = (u8)(0x78 * k);
    Mtx m;
    int i;
    flatState(0);
    PSMTXConcat((MtxPtr)cam->view, pull, m);
    GXLoadPosMtxImm(m, 0);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 18);
    GXPosition3f32(at->x, y, at->z);
    GXColor4u8(0x10, 0x0C, 0x08, a);
    for (i = 0; i <= 16; i++) {
        const float t = (float)i * (6.2831853f / 16.0f);
        GXPosition3f32(at->x + cosf(t) * rx, y, at->z + sinf(t) * rz);
        GXColor4u8(0x10, 0x0C, 0x08, 0);
    }
}

/* now and then a glint at the sheet's top corner: a small four-pointed star in the sheet's own plane (m: the
   sheet's, the icon's units: its foot's middle at 0, about 32 tall), added on, white fading out at its points */
static void glintDraw(Mtx m, float ph) {
    const CameraEntry* cam = camGetCurPtr();
    const unsigned t = (sTick + (unsigned)(ph * 27.0f)) % GLINT_EVERY;
    const float cx = 9.0f, cy = 25.0f, cz = 0.5f;
    float s, len, w;
    u8 a;
    Mtx v;
    int k;
    if (t >= GLINT_LEN) {
        return;
    }
    s = sinf((float)t * (3.14159265f / (float)GLINT_LEN));
    len = 4.0f + 8.0f * s;
    w = 1.4f + 0.8f * s;
    a = (u8)(0xF0 * s);
    flatState(1);
    PSMTXConcat((MtxPtr)cam->view, m, v);
    GXLoadPosMtxImm(v, 0);
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 12);
    for (k = 0; k < 2; k++) { /* the across arm, then the up one: two thin diamonds */
        const float ax = k == 0 ? len : 0.0f, ay = k == 0 ? 0.0f : len;
        const float bx = k == 0 ? 0.0f : w, by = k == 0 ? w : 0.0f;
        int side;
        for (side = -1; side <= 1; side += 2) {
            GXPosition3f32(cx - ax, cy - ay, cz);
            GXColor4u8(0xFF, 0xFF, 0xF0, 0);
            GXPosition3f32(cx + bx * side, cy + by * side, cz);
            GXColor4u8(0xFF, 0xFF, 0xF0, a);
            GXPosition3f32(cx + ax, cy + ay, cz);
            GXColor4u8(0xFF, 0xFF, 0xF0, 0);
        }
    }
}

/* one note: its shadow, then the letter (the game's icon) standing on it, then its glint */
static void noteDisp(CameraId camId, void* param) {
    const int i = (int)(intptr_t)param;
    const CameraEntry* cam = camGetPtr(camId);
    const PortNote* n;
    float ph, bob, sway;
    Vec at;
    Mtx m, t, pull;
    if (i < 0 || i >= sCount) {
        return;
    }
    n = &sNotes[i];
    ph = phaseOf(n);
    at = sAt[i];
    bob = 1.0f + sinf((float)sTick * 0.06f + ph) * (i == sNear ? 2.2f : 1.4f);
    sway = sinf((float)sTick * 0.035f + ph * 1.7f) * 6.0f;
    pullMtx(pull, &at);
    shadowDraw(n, &at, bob, pull);
    PSMTXTrans(m, at.x, at.y + bob, at.z);
    PSMTXRotRad(t, 'y', -cam->viewYaw * 0.017453292f);
    PSMTXConcat(m, t, m);
    PSMTXRotRad(t, 'x', -NOTE_LEAN * 0.017453292f);
    PSMTXConcat(m, t, m);
    PSMTXRotRad(t, 'z', sway * 0.017453292f);
    PSMTXConcat(m, t, m);
    PSMTXScale(t, NOTE_SCALE, NOTE_SCALE, NOTE_SCALE);
    PSMTXConcat(m, t, m);
    PSMTXConcat(pull, m, m);
    iconDispGxCol(m, ICON_FLAG_ITEM_NO_BLEND, portNoteIcon(), tintOf(n));
    glintDraw(m, ph);
    drawnOf(sSlidOut[i] ? "sheet (slid out)" : "sheet", n->id);
}

/* the game's "!" over the note A opens now: its own drawing (eff_mario_balloon.c, the one over Mario or an NPC),
   this far over where the note stands (the sheet's top, about 37 with its lift and bob, and the game's 10 over it) */
#define NOTE_MARK_UP 46.0f
/* the near one's balloon's tail this far over the note: under the "!" when it is up, else at the sheet */
#define NOTE_TAIL_LOW 20.0f
#define NOTE_TAIL_HIGH 68.0f
static float sTailUp = NOTE_TAIL_LOW;

static void markDisp(CameraId camId, void* param) {
    const int i = (int)(intptr_t)param;
    Vec at;
    if (i < 0 || i >= sCount) {
        return;
    }
    at = sAt[i];
    at.y += NOTE_MARK_UP;
    portMarioBalloonDraw(camId, 0, &at, sMarkTurn);
    drawnOf("mark", sNotes[i].id);
}

/* a spot over a note on the screen: the 2D camera's units, as the speech balloons use */
static void screenOf(const Vec* where, float up, Vec* out) {
    Vec at = *where;
    at.y += up;
    getScreenPoint(&at, out);
    if (portViewMirrored()) {
        out->x = -out->x;
    }
}

/* the game's list arrow turned to point right, (x, y) its middle (pause_notes_aurora.c's) */
static void arrowRight(float x, float y, float scale) {
    Mtx m, t;
    PSMTXTrans(m, x, y, 0.0f);
    PSMTXRotRad(t, 'z', -1.57079633f);
    PSMTXConcat(m, t, m);
    PSMTXScale(t, scale, scale, 1.0f);
    PSMTXConcat(m, t, m);
    PSMTXTrans(t, 0.0f, -12.0f, 0.0f);
    PSMTXConcat(m, t, m);
    iconDispGxCol(m, ICON_DISP_2D, ICON_1B5, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    drawn("arrow", NULL);
}

/* (Hide paper notes: the Settings row's own key, paper_notes, turned off right where a note is met: a
   player couldn't find how to turn them off) */
static const char* const kOptText[OPT_COUNT] = {"Rate up", "Rate down", "Take back", "Hide paper notes", "Close"};

static int sCanRead; /* a note can be opened now (portNotesFrame: canRead): on a touch screen "Tap: Read" under the near
                         one's text */
static struct {
    float x0, x1, y0, y1; /* the near one's balloon as drawn (taps: x1 <= x0 none) */
} sBalloon;

/* what the near one's balloon says opens it: on a touch screen, a tap; else the notes' button as the controller in
   hand shows it ({NOTE}, button_markup.h), or with "Read paper notes with A" on nothing (A opens it as it opens an
   NPC's talk, the game's "!" over it saying so, as over Mario for an NPC) */
static const char* readPrompt(void) {
#ifdef PORT_TOUCH_OVERLAY
    if (portTouchPlayerOne()) {
        return portTrGame("Tap: Read");
    }
#endif
    return portNotesReadByA() ? NULL : portTrGame("{NOTE}: Read");
}

/* can this note still be rated from here (not one's own, not rated already) */
static int rateable(const PortNote* n) {
    return !n->mine && n->rated == 0;
}

/* whether the open note's balloon offers choice k (OPT_*): Rate up and down for one still to be rated, Take back
   for one's own, Hide paper notes and Close always; nothing but Close while an answer is awaited or shown */
static int optShown(const PortNote* n, int k) {
    if (k == OPT_CLOSE) {
        return 1;
    }
    if (sView.asked || sView.answer != NULL) {
        return 0;
    }
    if (k == OPT_HIDE) {
        return 1;
    }
    return k == OPT_TAKE ? n->mine : rateable(n);
}

/* frames left of the "hidden" notice (Hide paper notes: where to turn them back on) */
static int sHiddenSaid;

/* The balloon: the near one's text, its tail at the note; opened, its rating and the choice under it. Laid out as
   content first (the text broken between words to a width, its score at the right of its first line, the second
   line, the choice in rows), then the game's balloon sized round it (portUiBalloonFit: its picture is two ovals,
   so the box's corners are outside it; the text was placed by the box's and ran over the outline, 0.6.0) */
static void balloonDraw(const PortNote* n, const Vec* where, int age, int opened) {
    const float fade = opened ? 1.0f : age < 12 ? (float)age / 12.0f : 1.0f;
    const u8 a = (u8)(0xFF * fade);
    const unsigned ink = 0x28201800u | a, quiet = 0x70605000u | a;
    const unsigned scoreInk = (n->mine ? 0x3070D000u : n->score > 0 ? 0xA8600000u /* (a darker gold: the pale one barely read) */
                                                                     : 0x70707000u) |
                              a;
    const float rs = portUiReadScale();
    const float sT = 0.8f * rs, sS = 0.72f * rs, sP = 0.62f * rs, sL = 0.66f * rs, sO = 0.72f * rs;
    const float gapS = 14.0f * rs, gapO = 18.0f * rs, arrowRoom = 22.0f * rs;
    const float edge = portUiSafeHalfWidth() - 8.0f;
    const float maxC = portUiBalloonContentMax(2.0f * edge); /* (the widest content: the widest balloon's) */
    const char* prompt = !opened && sCanRead ? readPrompt() : NULL;
    const char* line = NULL;
    const char* opt[OPT_COUNT];
    char text[160], score[16];
    float ow[OPT_COUNT], rowW[OPT_COUNT];
    int ids[OPT_COUNT], rowOf[OPT_COUNT], count = 0, rows = 0, tLines = 1, lLines = 0, k;
    float tW, sW, wrapT, cw, ch, hT, w, h, dx, dy, x, y, cx, cy;
    Vec s;
    portNoteText(n->phrase, n->word, 1, text, sizeof(text));
    snprintf(score, sizeof(score), "%+d", n->score);
    sW = portUiTextWidth(score, sS);
    if (opened) {
        /* the choice: Rate up, Rate down, Close (Take back and Close for one's own; Close alone for one rated), in
           rows as wide as the balloon may be (German's three ran past it in one) */
        for (k = 0; k < OPT_COUNT; k++) {
            float iw;
            if (!optShown(n, k)) {
                continue;
            }
            ids[count] = k;
            opt[count] = portTrGame(kOptText[k]);
            ow[count] = portUiTextWidth(opt[count], sO);
            iw = arrowRoom + ow[count];
            if (rows == 0 || rowW[rows - 1] + gapO + iw > maxC) {
                rowW[rows++] = iw;
            } else {
                rowW[rows - 1] += gapO + iw;
            }
            rowOf[count] = rows - 1;
            count++;
        }
    }
    /* the text: a line up to about the game's message width (or as wide as the choice's rows already make the
       balloon), broken between words past it (never made smaller) */
    wrapT = 420.0f * rs;
    for (k = 0; k < rows; k++) {
        wrapT = rowW[k] - sW - gapS > wrapT ? rowW[k] - sW - gapS : wrapT;
    }
    if (wrapT > maxC - sW - gapS) {
        wrapT = maxC - sW - gapS;
    }
    tW = portUiTextWidest(sT, wrapT, text, &tLines);
    hT = (float)tLines * 24.0f * sT;
    cw = tW + gapS + sW;
    ch = hT;
    if (prompt != NULL) { /* "Tap: Read" (its icon measured at the size it is drawn: portUiTextWidth) */
        const float pW = portUiTextWidest(sP, maxC, prompt, NULL);
        cw = pW > cw ? pW : cw;
        ch += 6.0f + 24.0f * sP;
    }
    if (opened) {
        /* the second line: whose, or how it was rated, or the answer to the rating */
        line = sView.asked             ? portTrGame(sView.taking ? "Taking it back..." : "Rating it...")
               : sView.answer != NULL ? portTrGame(sView.answer)
               : n->mine              ? portTrGame("yours")
               : n->rated > 0         ? portTrGame("rated up")
               : n->rated < 0         ? portTrGame("rated down")
                                      : NULL;
        if (line != NULL) {
            const float lW = portUiTextWidest(sL, maxC, line, &lLines);
            cw = lW > cw ? lW : cw;
            ch += 6.0f + (float)lLines * 24.0f * sL;
        }
        for (k = 0; k < rows; k++) {
            cw = rowW[k] > cw ? rowW[k] : cw;
        }
        ch += 12.0f * rs + (float)rows * 24.0f * sO + (float)(rows > 0 ? rows - 1 : 0) * 8.0f * rs;
    }
    portUiBalloonFit(cw, ch, 150.0f, 62.0f, &w, &h, &dx, &dy);
    if (w > 2.0f * edge) {
        w = 2.0f * edge;
    }
    screenOf(where, sTailUp, &s);
    x = s.x - w * 0.38f;                           /* (the tail leaves from 0.38 of the way along) */
    y = s.y + 18.0f + 1.2f * h + 6.0f * (1.0f - fade); /* (its tip 1.2 h under the top: just over the note) */
    if (x < -edge) {
        x = -edge;
    }
    if (x + w > edge) {
        x = edge - w;
    }
    {
        /* under the HUD's rows while they're out (they slide away as a note opens: it rises with them) */
        const float rows480 = portHudStatusRowsBottom();
        const float top = rows480 > 0.0f ? 240.0f - rows480 * 480.0f - 8.0f : 220.0f;
        if (y > (top < 220.0f ? top : 220.0f)) {
            y = top < 220.0f ? top : 220.0f;
        }
    }
    windowDispGX_Message(WINDOW_TYPE_NORMAL, 1, a, x, y, w, h, s.x, s.y);
    drawnOf(opened ? "opened" : "balloon", n->id);
    sBalloon.x0 = x;
    sBalloon.x1 = x + w;
    sBalloon.y0 = y - h;
    sBalloon.y1 = y;
    cx = x + dx;
    cy = y - dy;
    portUiText(cx, cy, sT, ink, PORT_UI_LEFT, wrapT, text);
    drawn("text", text);
    portUiText(cx + cw - sW, cy - (24.0f * sT - 24.0f * sS) * 0.5f, sS, scoreInk, PORT_UI_LEFT, 0.0f, score);
    drawn("text", score);
    cy -= hT;
    if (prompt != NULL) {
        cy -= 6.0f;
        portUiText(cx, cy, sP, quiet, PORT_UI_LEFT, maxC, prompt);
        drawn("prompt", portButtonsWords(prompt, 1));
    }
    if (!opened) {
        return;
    }
    if (line != NULL) {
        cy -= 6.0f;
        portUiText(cx, cy, sL, quiet, PORT_UI_LEFT, maxC, line);
        drawn("text", line);
        cy -= (float)lLines * 24.0f * sL;
    }
    { /* the choice, the chosen one with the game's arrow at its left */
        int chosen = 0, r;
        for (k = 0; k < count; k++) { /* (the cursor's place among those shown) */
            if (ids[k] == sView.cursor) {
                chosen = k;
            }
        }
        for (k = 0; k < OPT_COUNT; k++) {
            sView.optX0[k] = sView.optX1[k] = 0.0f;
        }
        sView.optH = 24.0f * sO + 10.0f;
        cy -= 12.0f * rs;
        for (r = 0; r < rows; r++) {
            float ox = cx + (cw - rowW[r]) * 0.5f + arrowRoom;
            for (k = 0; k < count; k++) {
                const int on = k == chosen;
                if (rowOf[k] != r) {
                    continue;
                }
                sView.optX0[ids[k]] = ox - arrowRoom; /* (the arrow's place too) */
                sView.optX1[ids[k]] = ox + ow[k] + 10.0f;
                sView.optY[ids[k]] = cy;
                if (on) {
                    arrowRight(ox - 16.0f * rs, cy - 14.0f * sO, 0.42f * rs);
                }
                portUiText(ox, cy, sO, on ? (0x2050B000u | a) : ink, PORT_UI_LEFT, 0.0f, opt[k]);
                drawn("text", opt[k]);
                ox += ow[k] + gapO + arrowRoom;
            }
            cy -= 24.0f * sO + 8.0f * rs;
        }
    }
}

/* --- The quick wheel: the notes' button held about half a second, a note nearby or not (the "Paper notes"
   binding: C, a controller's left shoulder; the game's L, the touch controls' L held) puts up a wheel of eight
   common notes round Mario, drawn as the emote wheel is (player_menu_pc.c's: the round frame, the stick pointing
   from the top round to the right). The stick points at one; letting go of the button leaves it where Mario
   stands. Let go with the stick at rest, the wheel stays: the stick and A (or a tap on one) leave one, B or the
   notes' button again closes it. Mario and the room's NPCs are held meanwhile, as when a note is open. The Start
   menu's page still builds any note. --- */
#define WHEEL_HOLD 30 /* frames held (longer than a tap, PORT_SPIN_L_TAP: a hold is never a tap too) */
#define WHEEL_SLOTS 8
#define WHEEL_R 118.0f
static const struct {
    int phrase, word;
} kQuick[WHEEL_SLOTS] = {
    {12, 0},  /* Thank you! */
    {3, 3},   /* Treasure here! */
    {0, 2},   /* A boss ahead */
    {14, 0},  /* Don't give up! */
    {1, 18},  /* Try the hammer */
    {10, 32}, /* Be wary of a trap */
    {3, 11},  /* A shortcut here! */
    {13, 0},  /* I did it! */
};
static struct {
    int open;
    int down;    /* the button that opened it still held: its release leaves the one pointed at */
    int sel;      /* the one pointed at (-1 none yet) */
    int age;      /* frames open */
    float cx, cy; /* its middle on the screen (2D), as opened */
    float slotX[WHEEL_SLOTS], slotY[WHEEL_SLOTS], slotW[WHEEL_SLOTS]; /* each one as drawn (taps) */
    int saidFor;  /* frames left of "Leaving your note..." / the answer over Mario */
    int serial;   /* portNotesAnswer's serial when one was left */
    const char* answer;
} sWheel = {.sel = -1};

/* the stick's slot (0 at the top, round to the right), -1 at rest */
static int wheelSlot(int sx, int sy) {
    float a;
    if (sx * sx + sy * sy < 36 * 36) {
        return -1;
    }
    a = atan2f((float)sx, (float)sy) * (180.0f / 3.14159265f);
    if (a < 0.0f) {
        a += 360.0f;
    }
    return (int)((a + 180.0f / WHEEL_SLOTS) / (360.0f / WHEEL_SLOTS)) % WHEEL_SLOTS;
}

/* the wheel's and its notice's windows opening and closing as the game's, their contents with them (port/ui_kit.h;
   the wheel's own sounds) */
static PortUiOpen sWheelUi, sSaidUi;

static void wheelDraw(void) {
    const int shown = sWheel.open; /* (closed: its notes fade out where it stood) */
    u8 alpha;
    int i;
    alpha = (u8)(255.0f * portUiDialogFade(&sWheelUi, shown, sWheel.cx - WHEEL_R - 72.0f, sWheel.cy + WHEEL_R + 28.0f,
                                           2.0f * WHEEL_R + 144.0f, 2.0f * WHEEL_R + 56.0f, 0));
    if (alpha == 0) {
        return;
    }
    if (shown) {
        drawn("wheel", NULL);
    }
    for (i = 0; i < WHEEL_SLOTS; i++) {
        const float a = (float)i * (6.28318531f / WHEEL_SLOTS);
        const int on = i == sWheel.sel;
        const float sy = sWheel.cy + WHEEL_R * cosf(a) * 0.82f;
        const float scale = on ? 0.62f : 0.54f;
        const float inner = WHEEL_R + 72.0f - 10.0f; /* (the window's half width less a margin) */
        float sx = sWheel.cx + WHEEL_R * sinf(a);
        char text[160];
        float tw;
        portNoteText(kQuick[i].phrase, kQuick[i].word, 1, text, sizeof(text));
        tw = portUiTextWidth(text, scale);
        if (tw > 150.0f) { /* (a long one in another language: narrowed across, never made smaller) */
            tw = 150.0f;
        }
        /* (a side one kept inside the window: the chosen one, grown, ran past its right edge) */
        if (sx + tw * 0.5f + 12.0f > sWheel.cx + inner) {
            sx = sWheel.cx + inner - tw * 0.5f - 12.0f;
        } else if (sx - tw * 0.5f - 12.0f < sWheel.cx - inner) {
            sx = sWheel.cx - inner + tw * 0.5f + 12.0f;
        }
        if (shown) { /* (taps only on an open wheel) */
            sWheel.slotX[i] = sx;
            sWheel.slotY[i] = sy;
            sWheel.slotW[i] = tw + 24.0f;
        }
        /* (the kit's key: the chosen one the kit's cream with ink, as every page's; it was a blue pill) */
        portUiKey(sx - tw * 0.5f - 12.0f, sy + 14.0f, tw + 24.0f, 28.0f, on, alpha);
        portUiText(sx - tw * 0.5f, sy + 9.0f, scale, 0x28201800u | alpha, PORT_UI_SQUEEZE, 150.0f, text);
        if (shown) {
            drawn("text", text); /* (closing: not logged as drawn for the tests) */
        }
    }
}

/* "Leaving your note..." then the relay's answer, over Mario for a moment */
static void wheelSaidDraw(void) {
    const MarioWork* m = marioGetPtr();
    const char* line = sWheel.answer != NULL ? portTrGame(sWheel.answer) : portTrGame("Leaving your note...");
    const int shown = sWheel.saidFor > 0 && !sWheel.open && !sView.open; /* (a note opened: the notice gives way) */
    /* (closing: its text stays where the window stood, not following Mario) */
    static float sLastX, sLastY, sLastW, sLastH;
    /* the window sized round its measured text, broken between words inside the picture's safe edges (it was one
       line as wide as the text, past the picture's edge for a long answer in German or French) */
    const float scale = 0.66f * portUiReadScale(), edge = portUiSafeHalfWidth() - 8.0f;
    const float wrap = 2.0f * edge - 40.0f;
    u8 alpha;
    Vec s = {0.0f, 0.0f, 0.0f};
    if (shown) {
        int lines = 1;
        float w;
        if (m == NULL) {
            return;
        }
        screenOf(&m->position, 70.0f, &s);
        w = portUiTextWidest(scale, wrap, line, &lines) + 40.0f;
        sLastW = w;
        sLastH = (float)lines * 24.0f * scale + 14.0f;
        sLastX = s.x - w * 0.5f;
        if (sLastX < -edge) {
            sLastX = -edge;
        }
        if (sLastX + w > edge) {
            sLastX = edge - w;
        }
        sLastY = s.y + 30.0f;
    }
    alpha = (u8)(255.0f * portUiDialogFade(&sSaidUi, shown, sLastX, sLastY, sLastW, sLastH, 0));
    if (alpha == 0) {
        return;
    }
    portUiText(sLastX + 20.0f, sLastY - 7.0f, scale, 0x28201800u | alpha, PORT_UI_LEFT, wrap, line);
    if (shown) {
        drawn("text", line); /* (closing: not logged as drawn for the tests) */
    }
}

static void textDisp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    (void)camId;
    (void)param;
    sBalloon.x0 = sBalloon.x1 = 0.0f; /* (until drawn again) */
    if (pfh == NULL) {
        return;
    }
    wheelDraw();     /* (every frame, open or not: closing, its notes fade out with it) */
    wheelSaidDraw(); /* (the same; a note opened: its balloon alone, the notice gives way) */
    if (sView.open) {
        int i;
        Vec where = standAt(&sView.note);
        for (i = 0; i < sCount; i++) { /* (where it is drawn now, when still in the list) */
            if (strcmp(sNotes[i].id, sView.note.id) == 0) {
                where = sAt[i];
            }
        }
        balloonDraw(&sView.note, &where, 99, 1);
    } else if (sNear >= 0 && !sBusy && !sWheel.open && sWheel.saidFor <= 0) {
        /* (not over the game's own talk, a sign, a cutscene: Mario held; nor over the quick wheel's notes or the
           notice of the one just left over Mario: it comes back as they go) */
        balloonDraw(&sNotes[sNear], &sAt[sNear], sAge < sNearShown ? sAge : sNearShown, 0);
    }
    portRandSetState(seed);
}

/* in front of the 3D camera */
static int inView(const PortNote* n) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    const float z = cam->view[2][0] * (float)n->x + cam->view[2][1] * (float)n->y + cam->view[2][2] * (float)n->z +
                    cam->view[2][3];
    return z < -1.0f;
}

/* how far into the reach of the one playing: under 1 near enough to read */
static float reachOf(const PortNote* n, const MarioWork* mario) {
    const float half = bodyHalf();
    const float dx = (float)n->x - mario->position.x, dz = (float)n->z - mario->position.z;
    float rx, rz, fx, fz, across, into;
    camAxes(&mario->position, &rx, &rz, &fx, &fz);
    across = (dx * rx + dz * rz) / (NOTE_READ_X + half);
    into = (dx * fx + dz * fz) / (NOTE_READ_Z + half);
    if (fabsf((float)n->y - mario->position.y) >= NOTE_READ_Y) {
        return 99.0f;
    }
    return across * across + into * into;
}

f32 marioGetDispDir(void); /* mario_sbr.c: his paper's facing (degrees) */

/* Mario faces the note: the game's own test for an NPC (npcdrv.c's talk target): his paper's side on the screen, left
   or right of the camera's view, toward the note's middle or either edge (a sheet about 24 across) */
static int faces(const PortNote* n, const MarioWork* mario) {
    const float yaw = camGetPtr(CAMERA_3D)->viewYaw;
    const float dir = reviseAngle(marioGetDispDir() - yaw);
    int j;
    for (j = 0; j < 3; j++) {
        const float x = (float)n->x + (j == 1 ? 12.0f : j == 2 ? -12.0f : 0.0f);
        const float a = reviseAngle(angleABf(mario->position.x, mario->position.z, x, (float)n->z) - yaw);
        if (a < 180.0f ? !(dir > 180.0f) : !(dir < 180.0f)) {
            return 1;
        }
    }
    return 0;
}

/* across the ground from Mario to (x, z), as the game measures an NPC's talking distance */
static float groundDist(const MarioWork* mario, float x, float z) {
    const float dx = x - mario->position.x, dz = z - mario->position.z;
    return sqrtf(dx * dx + dz * dz);
}

/* where note i is drawn: where it stands, slid out to the side of the one playing while it would be behind them */
static Vec slideAt(int i, const MarioWork* mario) {
    const PortNote* n = &sNotes[i];
    const float half = bodyHalf() + 12.0f;
    Vec at = standAt(n);
    float rx, rz, fx, fz, across, into, want = 0.0f;
    int k, slot = -1, oldest = 0;
    camAxes(&mario->position, &rx, &rz, &fx, &fz);
    across = (at.x - mario->position.x) * rx + (at.z - mario->position.z) * rz;
    into = (at.x - mario->position.x) * fx + (at.z - mario->position.z) * fz;
    if (into > NOTE_HIDDEN - NOTE_TOWARD && into < 260.0f && fabsf(across) < half &&
        fabsf(at.y - mario->position.y) < NOTE_READ_Y) {
        want = (across >= 0.0f ? half : -half) - across; /* (to the nearer side) */
    }
    for (k = 0; k < NOTES_MAX; k++) {
        if (strcmp(sSlide[k].id, n->id) == 0) {
            slot = k;
            break;
        }
        if (sSlide[k].seen < sSlide[oldest].seen) {
            oldest = k;
        }
    }
    if (slot < 0) {
        slot = oldest;
        snprintf(sSlide[slot].id, sizeof(sSlide[slot].id), "%s", n->id);
        sSlide[slot].shift = want;
    }
    sSlide[slot].shift += (want - sSlide[slot].shift) * 0.18f;
    sSlide[slot].seen = sTick + 1;
    sSlidOut[i] = fabsf(sSlide[slot].shift) > 8.0f;
    at.x += rx * sSlide[slot].shift;
    at.z += rz * sSlide[slot].shift;
    return at;
}

static int sLetterOwn; /* the cutscene bars held out by this hold (never another's) */

/* Mario and the NPCs held while a note is open; given back where they were held, else left. Mario's keys off would
   bring the cutscene's black bars in over the picture (a note is no scene): they are held out meanwhile */
static void hold(int on) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    if (on && !sView.held) {
        if (cam != NULL && !(cam->flags & CAM_FLAG_LETTER_BOX_DISABLE)) {
            cam->flags |= CAM_FLAG_LETTER_BOX_DISABLE;
            sLetterOwn = 1;
        }
        marioKeyOff();
        npcStopForEvent();
        snprintf(sView.heldMap, sizeof(sView.heldMap), "%s", gp->currentMapName);
        sView.held = 1;
    } else if (!on && sView.held) {
        MarioWork* mario = marioGetPtr();
        sView.held = 0;
        if (sLetterOwn) {
            sLetterOwn = 0;
            if (cam != NULL) {
                cam->flags &= ~CAM_FLAG_LETTER_BOX_DISABLE;
            }
        }
        if (gp != NULL && !gp->inBattle && strcmp(sView.heldMap, gp->currentMapName) == 0) {
            if (mario != NULL && mario->keyOffCount > 0) {
                marioKeyOn();
            }
            npcStartForEvent();
            printf("[notes] Mario and the NPCs go on (keys held %d)\n", mario != NULL ? (int)mario->keyOffCount : -1);
            fflush(stdout);
        }
    }
}

static void viewClose(const char* why) {
    printf("[notes] closed %s (%s)\n", sView.note.id, why);
    fflush(stdout);
    sView.open = 0;
    sView.asked = 0;
    sView.answer = NULL;
    sView.release = 1; /* (the next frame: the A or B that closed it is no jump or hammer) */
}

/* a tap waiting on one of the open note's choices: the choice (OPT_*), taken; -1 none (a tap elsewhere is left) */
static int optionTapped(void) {
    float gx, gy;
    int k;
    if (!portMenuTapPeek(&gx, &gy)) {
        return -1;
    }
    for (k = 0; k < OPT_COUNT; k++) {
        if (sView.optX1[k] > sView.optX0[k] && gx >= sView.optX0[k] && gx <= sView.optX1[k] &&
            gy <= sView.optY[k] + 6.0f && gy >= sView.optY[k] - sView.optH) {
            portMenuTapTake();
            return k;
        }
    }
    return -1;
}

/* the open note's frame: its copy kept fresh, the answer to its rating, the choice; read: the notes' button
   pressed this frame (it closes it, as B does) */
static void viewFrame(int read) {
    const u32 trg = keyGetButtonTrg(0), dir = keyGetDirTrg(0);
    int i, serial, tapped;
    const char* answer;
    portMenuMark(1); /* B closes it on every controller (port/include/port/menu_buttons.h) */
    for (i = 0; i < sCount; i++) {
        if (strcmp(sNotes[i].id, sView.note.id) == 0) {
            sView.note = sNotes[i];
        }
    }
    answer = portNotesAnswer(&serial);
    if (sView.asked && answer != NULL && serial != sView.serial) {
        sView.asked = 0;
        sView.answer = answer;
        sView.cursor = OPT_CLOSE;
        printf("[notes] %s %s: %s\n", sView.taking ? "taking back" : "rated", sView.note.id, answer);
        fflush(stdout);
    }
    if (sView.age++ == 0) {
        return; /* (the press or tap that opened it) */
    }
    if (trg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        viewClose("B");
        return;
    }
    if (read) {
        psndSFXOn((const char*)0x20013);
        viewClose("the notes' button");
        return;
    }
    tapped = sView.asked ? -1 : optionTapped();
    if (!optShown(&sView.note, sView.cursor)) {
        sView.cursor = OPT_CLOSE;
    } else if (dir & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) { /* the next one shown that way */
        const int step = (dir & DEMO_STICK_LEFT) ? -1 : 1;
        int k;
        for (k = sView.cursor + step; k >= 0 && k < OPT_COUNT; k += step) {
            if (optShown(&sView.note, k)) {
                sView.cursor = k;
                psndSFXOn((const char*)0x20005);
                break;
            }
        }
    }
    if (tapped >= 0) {
        sView.cursor = tapped;
    } else if (!(trg & PAD_BUTTON_A) || sView.asked) {
        return;
    }
    if (sView.cursor == OPT_CLOSE) {
        psndSFXOn((const char*)0x20013);
        viewClose(tapped >= 0 ? "a tap" : "A");
        return;
    }
    if (sView.cursor == OPT_HIDE) {
        int* on = portSettingsFind("paper_notes"); /* (the Multiplayer row's key: the row shows Off now too) */
        psndSFXOn((const char*)0x20012);
        if (on != NULL) {
            *on = 0;
            portSettingsSave();
        }
        printf("[notes] hidden from a note by %s: paper_notes 0\n", tapped >= 0 ? "a tap" : "A");
        fflush(stdout);
        viewClose("hidden");
        sHiddenSaid = 240;
        return;
    }
    psndSFXOn((const char*)0x20012);
    portNotesAnswer(&sView.serial);
    sView.asked = 1;
    sView.taking = sView.cursor == OPT_TAKE;
    if (sView.taking) {
        printf("[notes] take back %s\n", sView.note.id);
        fflush(stdout);
        portNotesTake(sView.note.map, sView.note.id);
        return;
    }
    printf("[notes] rate %s %s\n", sView.note.id, sView.cursor == OPT_UP ? "up" : "down");
    fflush(stdout);
    portNotesRate(sView.note.map, sView.note.id, sView.cursor == OPT_UP ? 1 : -1);
}

/* A note can be opened now: Mario in the field, his controls his and on his feet (standing, walking or running:
   the notes' button is no move of his), no menu, card, talk or scene up; not online (the games stay the same: none
   opens, as the page's rating waits) */
static int canRead(const MarioWork* mario) {
    const WindowWork* win = winGetPtr();
    if (mario == NULL || gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle || !portNotesOn()) {
        return 0;
    }
    if (portStateSyncOn() && portStateSyncPhase() != PORT_SYNC_OFF) {
        return 0;
    }
    if (mario->currMotionId != MARIO_MOTION_STAY && mario->currMotionId != MARIO_MOTION_WALK &&
        mario->currMotionId != MARIO_MOTION_DASH) {
        return 0;
    }
    if (mario->keyOffCount > 0 || !marioChkKey() || !marioChkCtrl() || marioStGetSystemLevel() != 0) {
        return 0;
    }
    if (portSpinDashMoving()) {
        return 0; /* (mid-spin: A and the notes' button are the spin's, its end, a jump) */
    }
    return (win == NULL || win->menuState == 0) && !portPlayerMenuOpen(0) && !portMenuOpen();
}

int portNotesBusy(void) {
    return portNotesOn() && (sWheel.open || sView.open || sView.release != 0);
}

int portNoteNear(void) {
    return portNotesOn() && (sNear >= 0 || portNotesBusy());
}

int portNoteTakesA(void) {
    return portNotesOn() && sFaced >= 0 && !sView.open && !sWheel.open;
}

/* The notes' button (player 1's, as Mario reads them): the "Paper notes" binding (C, a controller's left
   shoulder: Controls > Bindings) or the game's L, which Mario doesn't use in the field (a GameCube controller's, the
   touch controls'). Its press closes an open note or the wheel. By default (0.5.1's way) its press opens the near
   note, and a hold of WHEEL_HOLD frames where no note is near puts up the quick wheel (a tap of the game's L there
   being the Spin Dash's, pm64_spin_pc.c). With "Read paper notes with A" on, a tap of it (let go within
   PORT_SPIN_L_TAP frames) opens the near note, a hold puts up the wheel, a note nearby or not, and with Paper Mario's
   Spin Dash on a tap of the game's L is the spin's, never a note's. */
static struct {
    int bound;  /* the binding held last frame */
    int l;      /* the game's L held last frame */
    int frames; /* frames this hold has lasted */
    int spent;  /* this hold opens nothing more (it closed a note or the wheel, or put the wheel up) */
    int byL;    /* this hold began with the game's L, not the binding */
} sBtn = {1, 1, 0, 1, 0}; /* (held as the game starts: nothing until let go) */

/* this frame's: the press (returned), a tap let go (*tap), and which the hold is (*how, for the log) */
static int buttonFrame(int* tap, const char** how) {
    const int bound = portBindingsHeldOn(PORT_BIND_NOTE_READ, 0) != 0;
    const int l = (keyGetButton(0) & PAD_TRIGGER_L) != 0;
    const int was = sBtn.bound || sBtn.l, now = bound || l;
    const int press = (bound && !sBtn.bound) || (l && !sBtn.l);
    *tap = 0;
    if (now && !was) {
        sBtn.frames = 0;
        sBtn.spent = portNotesBusy();
        sBtn.byL = l && !bound;
    } else if (now) {
        sBtn.frames++;
    } else if (was) {
        *tap = !sBtn.spent && sBtn.frames < PORT_SPIN_L_TAP;
    }
    sBtn.bound = bound;
    sBtn.l = l;
    *how = sBtn.byL ? "L" : "the binding";
    return press;
}

/* a tap (or a click) waiting on a drawn note's sheet, or on the near one's balloon: that note, the tap taken; -1 */
static int noteTapped(void) {
    float gx, gy;
    int i;
    if (!portMenuTapPeek(&gx, &gy)) {
        return -1;
    }
    for (i = 0; i < sCount; i++) {
        Vec at;
        screenOf(&sAt[i], 14.0f, &at); /* (the sheet's middle: it stands about 30 tall) */
        if (fabsf(gx - at.x) <= 26.0f && fabsf(gy - at.y) <= 28.0f) {
            portMenuTapTake();
            return i;
        }
    }
    if (sNear >= 0 && sBalloon.x1 > sBalloon.x0 && gx >= sBalloon.x0 && gx <= sBalloon.x1 && gy >= sBalloon.y0 &&
        gy <= sBalloon.y1) {
        portMenuTapTake();
        return sNear;
    }
    return -1;
}

/* note i opened: its copy, Mario and the NPCs held */
static void viewOpen(int i, const char* how) {
    memset(&sView.note, 0, sizeof(sView.note));
    sView.note = sNotes[i];
    sView.open = 1;
    sView.age = 0;
    sView.asked = 0;
    sView.taking = 0;
    sView.answer = NULL;
    sView.release = 0;
    sView.cursor = rateable(&sView.note) ? OPT_UP : OPT_CLOSE;
    hold(1);
    printf("[notes] read %s by %s\n", sView.note.id, how);
    printf("[notes] open %s (%+d%s)\n", sView.note.id, sView.note.score,
           sView.note.mine ? ", yours" : sView.note.rated != 0 ? ", rated" : "");
    fflush(stdout);
    sGameA.frames = 0;
}

/* the notes' button held now (player 1's: the binding, or the game's L) */
static int notesHeld(void) {
    return portBindingsHeldOn(PORT_BIND_NOTE_READ, 0) || (keyGetButton(0) & PAD_TRIGGER_L) != 0;
}

static void wheelClose(const char* why) {
    printf("[notes] wheel closed (%s)\n", why);
    fflush(stdout);
    sWheel.open = 0;
    sView.release = 2; /* (Mario and the NPCs go on a frame later: the closing A is no jump) */
}

static void wheelOpen(const MarioWork* mario) {
    Vec s;
    screenOf(&mario->position, 40.0f, &s);
    sWheel.open = 1;
    sWheel.down = 1;
    sWheel.sel = -1;
    sWheel.age = 0;
    for (int i = 0; i < WHEEL_SLOTS; i++) {
        sWheel.slotW[i] = 0.0f; /* (no taps on last time's places while it opens: they're set as drawn) */
    }
    sWheel.cx = s.x;
    sWheel.cy = s.y;
    {
        /* (inside the picture, its labels too) */
        const float edgeX = 300.0f * portWidescreenEdgeScale() - WHEEL_R - 80.0f;
        sWheel.cx = sWheel.cx < -edgeX ? -edgeX : sWheel.cx > edgeX ? edgeX : sWheel.cx;
        sWheel.cy = sWheel.cy < -240.0f + WHEEL_R + 40.0f ? -240.0f + WHEEL_R + 40.0f
                    : sWheel.cy > 240.0f - WHEEL_R - 40.0f ? 240.0f - WHEEL_R - 40.0f
                                                           : sWheel.cy;
    }
    hold(1);
    psndSFXOn((const char*)0x20012);
    printf("[notes] wheel open\n");
    fflush(stdout);
}

/* The note just left from the wheel lies at Mario's feet, so he'd always face it and stand nearest it: until he
   walks off its spot it isn't the near one (no "!" over it, A and the notes' button pick the note he faces, else the
   nearest other one). Walk away and back to open it (to take it back). */
static struct {
    int on;
    char map[16];
    int x, z; /* where it was left, as portNotesAdd was given it */
} sLeft;
#define LEFT_CLEAR 72.0f /* off its spot: this far across the ground (past any note's reach, NOTE_READ_Z + a body) */

static int leftHere(const PortNote* n) {
    return sLeft.on && n->mine && n->x == sLeft.x && n->z == sLeft.z; /* (another room: sLeft is off) */
}

/* the one pointed at left where Mario stands */
static void wheelLeave(const MarioWork* mario, int slot, const char* how) {
    char text[160];
    portNoteText(kQuick[slot].phrase, kQuick[slot].word, 0, text, sizeof(text));
    portNotesAnswer(&sWheel.serial);
    portNotesAdd(gp->currentMapName, (int)floorf(mario->position.x + 0.5f), (int)floorf(mario->position.y + 0.5f),
                 (int)floorf(mario->position.z + 0.5f), kQuick[slot].phrase, kQuick[slot].word);
    sLeft.on = 1;
    snprintf(sLeft.map, sizeof(sLeft.map), "%s", gp->currentMapName);
    sLeft.x = (int)floorf(mario->position.x + 0.5f);
    sLeft.z = (int)floorf(mario->position.z + 0.5f);
    printf("[notes] wheel: left \"%s\" by %s\n", text, how);
    fflush(stdout);
    psndSFXOn((const char*)0x20012);
    sWheel.answer = NULL;
    sWheel.saidFor = 150;
    wheelClose("left one");
}

/* a tap on one of the wheel's notes, or -1 */
static int wheelTapped(void) {
    float gx, gy;
    int i;
    if (!portMenuTapPeek(&gx, &gy)) {
        return -1;
    }
    for (i = 0; i < WHEEL_SLOTS; i++) {
        if (fabsf(gx - sWheel.slotX[i]) <= sWheel.slotW[i] * 0.5f && gy <= sWheel.slotY[i] + 16.0f &&
            gy >= sWheel.slotY[i] - 16.0f) {
            portMenuTapTake();
            return i;
        }
    }
    return -1;
}

/* the wheel's frame: the stick points, the button's release (or A, or a tap) leaves one, B closes */
static void wheelFrame(const MarioWork* mario, int read) {
    const u32 trg = keyGetButtonTrg(0);
    const int at = wheelSlot(keyGetStickX(0), keyGetStickY(0));
    const int held = notesHeld();
    int i, tapped;
    portMenuMark(1); /* (B closes it on every controller, as the open note's choice) */
    if (at >= 0 && at != sWheel.sel) {
        sWheel.sel = at;
        psndSFXOn((const char*)0x20005);
    }
    for (i = 0; i < WHEEL_SLOTS; i++) {
        if (sWheel.slotW[i] > 0.0f) {
            portMenuTapZone(sWheel.slotX[i] - sWheel.slotW[i] * 0.5f, sWheel.slotY[i] - 16.0f,
                            sWheel.slotX[i] + sWheel.slotW[i] * 0.5f, sWheel.slotY[i] + 16.0f);
        }
    }
    if (sWheel.age++ == 0) {
        return;
    }
    tapped = wheelTapped();
    if (tapped >= 0) {
        wheelLeave(mario, tapped, "a tap");
        return;
    }
    if (sWheel.down) {
        if (!held) {
            sWheel.down = 0;
            if (at >= 0) {
                wheelLeave(mario, at, "the button's release");
            }
            /* (let go at rest: it stays, for the stick and A or a tap) */
        }
        return;
    }
    if (trg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        wheelClose("B");
    } else if (read) {
        psndSFXOn((const char*)0x20013);
        wheelClose("the notes' button");
    } else if ((trg & PAD_BUTTON_A) && sWheel.sel >= 0) {
        wheelLeave(mario, sWheel.sel, "A");
    }
}

void portNotesFrame(void) {
    MarioWork* mario;
    const char* readHow = "";
    int i, total, near = -1, readOn, tapOn, byA;
    float best = 2.0f, dist[NOTES_MAX];
    drawnFlush(); /* (the last frame's drawing, for the tests) */
    if (sHiddenSaid > 0) {
        /* (at the top by the screen alone, never moved for touch controls: PORT_UI_FIXED) */
        sHiddenSaid--;
        portUiPostNotice("notes_hidden", PORT_UI_AT_TOP, PORT_UI_ENGLISH | PORT_UI_FIXED,
                         "Paper notes hidden. Turn them back on in Settings: Multiplayer.");
    }
    if (sView.release > 0 && --sView.release == 0) {
        hold(0);
    }
    if (sWheel.saidFor > 0) { /* (the answer to the note left from the wheel, when it comes) */
        int serial;
        const char* answer = portNotesAnswer(&serial);
        if (answer != NULL && serial != sWheel.serial && sWheel.answer == NULL) {
            sWheel.answer = answer;
            sWheel.saidFor = 120;
            printf("[notes] wheel: %s\n", answer);
            fflush(stdout);
        }
        sWheel.saidFor--;
    }
    if (gp == NULL || !portNotesOn() || seqGetSeq() != SEQ_GAME || gp->inBattle || (mario = marioGetPtr()) == NULL) {
        if (sWheel.open) {
            wheelClose("left the field");
        }
        if (sView.open) {
            viewClose("left the field");
        }
        sFaced = -1;
        sView.release = 0;
        hold(0);
        sCount = 0;
        sNear = -1;
        return;
    }
    {
        /* tests: the test's notes placed round Mario once the field has run $TTYD_NOTES_TEST_AFTER frames (an
           entrance's walk in done first) */
        static int sAfter = -1, sFrames;
        if (sAfter < 0) {
            const char* e = getenv("TTYD_NOTES_TEST_AFTER");
            sAfter = e != NULL ? atoi(e) : 0;
        }
        if (++sFrames > sAfter) {
            portNotesTestAnchor(gp->currentMapName, mario->position.x, mario->position.y, mario->position.z);
        }
    }
    portNotesWant(gp->currentMapName);
    total = portNotesCount(gp->currentMapName);
    sCount = 0;
    for (i = 0; i < total; i++) { /* the nearest NOTES_MAX in view of all the room's */
        PortNote n;
        float dx, dz, d;
        int k, at;
        if (!portNotesGet(gp->currentMapName, i, &n)) {
            break;
        }
        dx = (float)n.x - mario->position.x;
        dz = (float)n.z - mario->position.z;
        d = dx * dx + dz * dz;
        if (d > NOTE_SEEN * NOTE_SEEN || !inView(&n)) {
            continue;
        }
        at = sCount;
        if (sCount == NOTES_MAX) { /* full: in the farthest one's place, when nearer */
            for (at = 0, k = 1; k < NOTES_MAX; k++) {
                if (dist[k] > dist[at]) {
                    at = k;
                }
            }
            if (dist[at] <= d) {
                continue;
            }
        } else {
            sCount++;
        }
        sNotes[at] = n;
        dist[at] = d;
    }
    if (sLeft.on && (strcmp(sLeft.map, gp->currentMapName) != 0 ||
                     groundDist(mario, (float)sLeft.x, (float)sLeft.z) > LEFT_CLEAR)) {
        sLeft.on = 0; /* (off the spot of the one just left: it's a note like any other again) */
    }
    for (i = 0; i < sCount; i++) { /* the one most within reach, one Mario faces first (not one just left) */
        float r = reachOf(&sNotes[i], mario);
        if (r >= 1.0f || leftHere(&sNotes[i])) {
            continue;
        }
        if (!faces(&sNotes[i], mario)) {
            r += 1.0f;
        }
        if (r < best) {
            best = r;
            near = i;
        }
    }
    if (near >= 0 && strcmp(sNotes[near].id, sNearId) == 0) {
        sAge++;
    } else {
        sAge = 0;
    }
    if (near >= 0 && sAge == 0) {
        char text[160];
        portNoteText(sNotes[near].phrase, sNotes[near].word, 0, text, sizeof(text));
        printf("[notes] near %s: %s (%+d)\n", sNotes[near].id, text, sNotes[near].score);
        fflush(stdout);
    }
    snprintf(sNearId, sizeof(sNearId), "%s", near >= 0 ? sNotes[near].id : "");
    sNear = near;
    sBusy = !sView.held && mario->keyOffCount > 0;
    sNearShown = near >= 0 && !sBusy && !sWheel.open && sWheel.saidFor <= 0 && !sView.open ? sNearShown + 1 : 0;
    sTick++;
    readOn = buttonFrame(&tapOn, &readHow);
    for (i = 0; i < sCount; i++) {
        sAt[i] = slideAt(i, mario);
    }
    if (near >= 0 && sAge == 0 && getenv("TTYD_NOTES_TEST") != NULL) { /* tests: where its sheet is, as a tap's place (0-1 across) */
        Vec at;
        screenOf(&sAt[near], 14.0f, &at);
        printf("[notes] %s on screen at %.3f %.3f\n", sNotes[near].id,
               at.x / (608.0f * portWidescreenEdgeScale()) + 0.5f, 0.5f - at.y / 480.0f);
        fflush(stdout);
    }
    /* With "Read paper notes with A" on, A opens the near one as it opens an NPC's talk: Mario facing it, nothing of
       the game's for A nearer (an NPC A would talk to farther off than the note, nothing A acts on in front of him or
       under him: the game's own choice between two talkable things); else A is the game's, as anywhere (a jump, a
       talk: logged once Mario's motion shows what it did). A tap of the notes' button or a tap on it opens one too.
       Off (the default, 0.5.1's way), A is never a note's: the notes' button's press or a tap on it opens one. */
    sCanRead = canRead(mario);
    byA = portNotesReadByA();
    {
        static char sWasId[16]; /* (the log's: the note A opened last frame, "" none) */
        const char* why = NULL;
        sFaced = -1;
        if (byA && near >= 0 && sCanRead && !sWheel.open && !sView.open && sView.release == 0 &&
            faces(&sNotes[near], mario)) {
            const NpcEntry* npc = fbatNpcTalkCheck();
            const float d = groundDist(mario, (float)sNotes[near].x, (float)sNotes[near].z);
            if (portMarioAThing()) {
                why = "something A acts on in front of Mario or under him";
            } else if (npc != NULL && groundDist(mario, npc->position.x, npc->position.z) <= d) {
                why = "an NPC nearer";
            } else {
                sFaced = near;
            }
        }
        if (strcmp(sWasId, sFaced >= 0 ? sNotes[sFaced].id : "") != 0 || (why != NULL && sFacedWhy != why)) {
            if (sFaced >= 0) {
                printf("[notes] A opens %s (faced)\n", sNotes[sFaced].id);
            } else if (why != NULL) {
                printf("[notes] A at %s is the game's: %s\n", sNotes[near].id, why);
            } else {
                printf("[notes] A opens no note\n");
            }
            fflush(stdout);
        }
        snprintf(sWasId, sizeof(sWasId), "%s", sFaced >= 0 ? sNotes[sFaced].id : "");
        sFacedWhy = why;
    }
    /* the quick wheel: the notes' button held (by default where no note is near, its press opening that one; with
       "Read paper notes with A" on, a note nearby or not, a tap of it being a note's, or the spin's) */
    if (!sWheel.open && !sView.open && sView.release == 0 && sCanRead && (sBtn.bound || sBtn.l) && !sBtn.spent &&
        sBtn.frames >= WHEEL_HOLD && (byA || near < 0)) {
        sBtn.spent = 1;
        sFaced = -1;
        wheelOpen(mario);
    }
    if (sWheel.open) {
        wheelFrame(mario, readOn);
    } else if (sView.open) {
        viewFrame(readOn);
    } else if (sView.release == 0 && sCanRead) {
        const int tapped = noteTapped();
        if (tapped >= 0) {
            viewOpen(tapped, "a tap");
        } else if (!byA) {
            if (readOn && near >= 0) { /* (0.5.1's: its press, L too, the Spin Dash on or not: L is the notes' here) */
                sBtn.spent = 1; /* (this hold opens no wheel once the note is closed) */
                viewOpen(near, readHow);
            }
        } else if (sFaced >= 0 && (keyGetButtonTrg(0) & PAD_BUTTON_A)) {
            viewOpen(sFaced, "A");
        } else if (tapOn && near >= 0 && !(sBtn.byL && portSpinDashOn())) {
            viewOpen(near, readHow); /* (with the Spin Dash on, a tap of the game's L is the spin's) */
        }
    }
    if (sView.open || sWheel.open) {
        sFaced = -1;
    }
    if (sFaced >= 0) { /* the "!" over it; the near one's balloon's tail over the "!" */
        sMarkTurn += 4.0f;
    }
    if (!sView.open) {
        const float want = sFaced >= 0 ? NOTE_TAIL_HIGH : NOTE_TAIL_LOW;
        sTailUp += (want - sTailUp) * 0.3f;
    }
    if (!sView.open && near >= 0 && sView.release == 0 && (keyGetButtonTrg(0) & PAD_BUTTON_A) &&
        !mario->keyOffCount) {
        sGameA.frames = 8;
        snprintf(sGameA.id, sizeof(sGameA.id), "%s", sNotes[near].id);
    } else if (sGameA.frames > 0 && --sGameA.frames == 0) {
        printf("[notes] A by %s was the game's: motion %d\n", sGameA.id, (int)mario->currMotionId);
        fflush(stdout);
    }
    /* where a tap is wanted (on a touch screen a tap on the picture is the notes' only there, else it is A): the
       sheets and the near one's balloon while one can be opened, the open one's choices (noteTapped, optionTapped) */
    if (sView.open) {
        int k;
        for (k = 0; k < OPT_COUNT && !sView.asked; k++) {
            if (sView.optX1[k] > sView.optX0[k]) {
                portMenuTapZone(sView.optX0[k], sView.optY[k] - sView.optH, sView.optX1[k], sView.optY[k] + 6.0f);
            }
        }
    } else if (sView.release == 0 && sCanRead) {
        for (i = 0; i < sCount; i++) {
            Vec at;
            screenOf(&sAt[i], 14.0f, &at);
            portMenuTapZone(at.x - 26.0f, at.y - 28.0f, at.x + 26.0f, at.y + 28.0f);
        }
        if (sNear >= 0 && sBalloon.x1 > sBalloon.x0) {
            portMenuTapZone(sBalloon.x0, sBalloon.y0, sBalloon.x1, sBalloon.y1);
        }
    }
    for (i = 0; i < sCount; i++) { /* each in the room's depth order, after the room itself (translucent) */
        dispEntry(CAMERA_3D, dispCalcZ(&sAt[i]), 1, noteDisp, (void*)(intptr_t)i);
    }
    if (sFaced >= 0 && !sBusy) { /* (the game's own "!" as an effect draws it: its render kind 8) */
        Vec at = sAt[sFaced];
        at.y += NOTE_MARK_UP;
        dispEntry(CAMERA_3D, dispCalcZ(&at), 8, markDisp, (void*)(intptr_t)sFaced);
    }
    if (sCount > 0 || sView.open || sWheel.open || sWheel.saidFor > 0 || sWheelUi.live || sWheelUi.closing ||
        sSaidUi.live || sSaidUi.closing) { /* (and while the wheel or its notice closes) */
        dispEntry(CAMERA_2D, 900.0f, 1, textDisp, NULL);
        /* the first note this install shows: the tip (once; not in a replay, which shows none anyway) */
        if (sCount > 0 && !portTipSeen(PORT_TIP_NOTES)) {
            portTipOffer(PORT_TIP_NOTES);
        }
    }
}
