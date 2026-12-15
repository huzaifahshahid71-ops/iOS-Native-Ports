/* Hub lobbies (port/include/port/hub.h): the other walkers' name tags and their emotes' and set phrases'
 * balloons over their ghosts, and this player's own over Mario, drawn over the picture (the game's font and
 * window, as paper notes' balloons: notes_aurora.c). Draw-only; the font's random numbers put back. In
 * streamer mode no name is drawn (port/include/port/online_social.h). */
#include "port/hub.h"
#include "port/text_scale.h"
#include "port/notes.h"
#include "port/platform.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/view.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "wide_x.h"
#include <dolphin/gx.h>
#include <stdio.h>
#include <string.h>

extern BinaryFontHeader* pfh; /* fontmgr.c: the font, NULL until the logos load it */

#define TAG_UP 48.0f     /* a name tag this far over a walker's feet: just over the cap (58 floated a head over it) */
#define BALLOON_UP 70.0f /* a balloon's tail this far */
#define NAME_SCALE 0.6f
#define TEXT_SCALE 0.72f

static void screenOf(float x, float y, float z, Vec* out) {
    Vec at;
    at.x = x;
    at.y = y;
    at.z = z;
    getScreenPoint(&at, out);
    if (portViewMirrored()) {
        out->x = -out->x;
    }
}

/* in front of the 3D camera */
static int inView(const PortHubShown* s) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    return cam->view[2][0] * s->x + cam->view[2][1] * s->y + cam->view[2][2] * s->z + cam->view[2][3] < -1.0f;
}

static void balloon(const PortHubShown* s) {
    char text[160];
    const float fade = s->balloonFrames < 20 ? (float)s->balloonFrames / 20.0f : 1.0f;
    const u8 a = (u8)(0xFF * fade);
    const float edge = portUiSafeHalfWidth() - 8.0f;
    const float scale = TEXT_SCALE * portUiReadScale(); /* (a phone's read size and Large text: port/ui_kit.h) */
    float wrap, tw, w, h, dx, dy, x, y;
    int lines = 1;
    Vec p;
    if (s->emote >= 0) {
        snprintf(text, sizeof(text), "%s", portTrGame(portHubEmoteName(s->emote)));
    } else if (s->phrase >= 0) {
        portNoteText(s->phrase, s->word, 1, text, sizeof(text));
    } else {
        return;
    }
    /* the text broken between words past about the game's message width, the balloon sized round it (its picture
       is two ovals: text placed by the box's corners ran over its outline; notes_aurora.c's the same) */
    wrap = portUiBalloonContentMax(2.0f * edge);
    if (wrap > 420.0f * portUiReadScale()) {
        wrap = 420.0f * portUiReadScale();
    }
    tw = portUiTextWidest(scale, wrap, text, &lines);
    portUiBalloonFit(tw, (float)lines * 24.0f * scale, 120.0f, 52.0f, &w, &h, &dx, &dy);
    if (w > 2.0f * edge) {
        w = 2.0f * edge;
    }
    screenOf(s->x, s->y + BALLOON_UP, s->z, &p);
    x = p.x - w * 0.38f;
    y = p.y + 14.0f + 1.2f * h; /* (the tail's tip 1.2 h under the top: just over the head) */
    if (x < -edge) {
        x = -edge;
    }
    if (x + w > edge) {
        x = edge - w;
    }
    if (y > 220.0f) {
        y = 220.0f;
    }
    windowDispGX_Message(WINDOW_TYPE_NORMAL, 1, a, x, y, w, h, p.x, p.y);
    portUiText(x + dx, y - dy, scale, 0x28201800u | a, PORT_UI_LEFT, wrap, text);
}

static void nameTag(const PortHubShown* s) {
    Vec p;
    float w;
    if (s->name[0] == '\0') {
        return;
    }
    screenOf(s->x, s->y + TAG_UP, s->z, &p);
    const float ns = portUiGameScale(NAME_SCALE, NAME_SCALE * 1.4f); /* (port/include/port/text_scale.h) */
    w = FontGetMessageWidth(s->name) * ns;
    FontDrawStart_alpha(0xE0);
    FontDrawEdge();
    FontDrawColor((GXColor){0xFF, 0xFF, 0xFF, 0xE0});
    FontDrawScale(ns);
    FontDrawString(p.x - w * 0.5f, p.y + 10.0f, s->name);
}

static void hubDisp(CameraId camId, void* param) {
    const u32 seed = portRandState();
    int i;
    (void)camId;
    (void)param;
    if (pfh == NULL) {
        return;
    }
    for (i = 0; i < portHubShownCount(); i++) {
        PortHubShown s;
        if (portHubShownGet(i, &s) && inView(&s)) {
            nameTag(&s);
        }
    }
    for (i = 0; i < portHubShownCount(); i++) {
        PortHubShown s;
        if (portHubShownGet(i, &s) && inView(&s) && s.balloonFrames > 0) {
            balloon(&s);
        }
    }
    portRandSetState(seed);
}

void portHubBalloonsFrame(void) {
    if (portHubOnStreets()) {
        dispEntry(CAMERA_2D, 899.0f, 1, hubDisp, NULL);
    }
}
