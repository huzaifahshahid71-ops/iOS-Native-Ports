/* Tippi, a full partner of her own (Pixls v2: the framework in
 * port/include/port/pixl.h). Owned by her Pixl writer: only this file,
 * port/assets/lang/<code>/pixl-tippi.txt and her rows change for her.
 *
 * In Super Paper Mario she is the guide: the Wii remote's pointer. She never fights; she points, shows what is
 * hidden and tells what she knows. So:
 * - Field (the partner button): Tippi's Pointer. Mario stands still, the room holds still, and she flies where the
 *   stick (pad, keys, the touch stick) sends her (a mouse click / tap: the game's ping spot, once PIXL_PING is in).
 *   In her light TTYD's hidden blocks spark; hovering on one (or A) marks it for the rest of the visit (it keeps its
 *   game behaviour: hit it from below as ever). Her own gates (PIXL_GATE_HINT) are solved the same way. A on a
 *   person: their Tattle, said where she points; A on nothing: the room's. B or the partner button: back.
 * - Battle (Goombella's place): Tattle (her pointer: line up the sight), Rainbow Flutter (dizzy), Revelation (all
 *   foes: tattle, unveil), Heartlight (heals Mario, cures him). No damage anywhere: she never strikes.
 * - Her own words: on an English game with the linked disc, her Super Paper Mario tattle for the enemies both games
 *   share (a curated list, numbers filled from TTYD), else the game's Tattle text. Never disc text in here.
 *
 * Animations (FRY_infom, US disc; lengths in frames): S_1 140 stand, S_2 60 lively, S_3 60, S_4 140, W_1 48 fly,
 * R_1 36 fast, N_1 140 asleep, T_1 / T_2 60 talk, O_1 325 once (the long flourish), O_2 12 fast flutter, O_3 8 once
 * (flinch), O_4a 8 once (point in), O_4b 40 (pointing), O_4c 60 once (found it), O_4d 120 (explaining),
 * O_4e 30 once (point out). She has no A_ (never O_1 for an ability). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "evt/evt_cmd.h"
#include "port/pixl.h"
#include "battle/battle.h"
#include "battle/battle_attack_audience.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/mobjdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "eff/eff_spark.h"
#include "eff/eff_stardust.h"
#include "evt/evt_audience.h"
#include "evt/evt_eff.h"
#include "evt/evt_msg.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "system.h"
#include "port/qol.h"
#include "port/spm.h"
#include "port/flip3d.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <dolphin/pad.h>

MapObjectWork* portMobjGetWork(void);        /* mobjdrv.c */
extern EvtWord christine_dictionary_event[]; /* unit_party_christine.c: the game's tattle card (its bookkeeping) */

#define ME PIXL_TIPPI

/* ================================================================ the field: Tippi's Pointer */

#define TP_REACH 260.0f /* how far from Mario she may point */
#define TP_SPEED 4.0f   /* units a frame at a full stick */
#define TP_LIGHT 70.0f  /* her light: hidden things in it spark */
#define TP_HOVER 45     /* frames held over a hidden thing to show it */
#define TP_PERSON 50.0f /* a person "under" her */
#define TP_HIGH 38.0f   /* her height over Mario's feet */

enum { TP_OUT, TP_POINT, TP_FOUND, TP_TALK, TP_BACK, TP_HOLD };
/* Flip to 3D (port/include/port/flip3d.h): the partner button held this long flips the view; a tap points (or,
   flipped, flips back) */
#define TP_HOLD_FLIP 18

/* hidden blocks she has marked this visit (they spark till hit) */
#define TP_MARKS 16
static struct {
    char map[16];
    MapObjectEntry* m[TP_MARKS];
} sMarks;
static int sTalkId = -1;    /* the tattle message's event */
static int sLevelSet;       /* we froze the room (marioStSystemLevel) */
static int sKeysOff;        /* we took Mario's keys (marioKeyOff: a count, given back once) */
static int sPassiveTimer;   /* passive: frames to the next look around */
static int sPassiveFlutter; /* passive: frames of fast flutter left */
/* SPM's search sounds (SEQ, from the linked disc): the pointer's hum while she's out (_START1, loops), the nearer
   one while something hidden is in her light (_NEAR1, loops), _DESIDE1 when she shows it, _END1 as she comes back */
static int sHum, sNear;
/* her light while she points ("made the top and bottom black and did nothing"): the game's
   own sparkles falling from her to the spot under her, so where she points reads at a glance (SPM's EFF_light,
   kept on the ground, drew as a black shape: its material isn't the field's); and the controls' line under the
   picture */
static int sGlow = -1; /* frames to the next sparkle; -1 not shining */
static int sHintSaid;

static void glowAt(const PixlField* f) {
    if (sGlow < 0) {
        sGlow = 0;
        pixlLog(ME, "pointer: her light on the ground at %.0f %.0f", f->pos[0], f->pos[2]);
    }
    if (sGlow-- > 0) {
        return;
    }
    /* (itemdrv.c's stardust, a few at a time: it marks the spot and doesn't swarm) */
    sGlow = 12;
    effStardustEntry(1, 3, 30, f->pos[0], f->mario->position.y + 4.0f, f->pos[2], 16.0f, 16.0f);
}

static void glowEnd(void) {
    sGlow = -1;
}

static void pointerHint(void) {
    portUiPostNotice("tippi_pointer", PORT_UI_AT_BOTTOM, 0,
                     portTrGame("{STICK}: move Tippi   {A}: Tattle   {B}: Back"));
    if (!sHintSaid) {
        sHintSaid = 1;
        pixlLog(ME, "pointer: the controls shown");
    }
}

static void searchSounds(int near) {
    if (near && sNear == 0) {
        sNear = pixlSfx("SFX_F_SEARCH_NEAR1", NULL);
    } else if (!near && sNear != 0) {
        pixlSfxStop(sNear);
        sNear = 0;
    }
}

static void searchSoundsEnd(void) {
    searchSounds(0);
    pixlSfxStop(sHum);
    sHum = 0;
}

static const char* curMap(void) {
    return gp != NULL ? gp->currentMapName : "";
}

static void marksForRoom(void) {
    if (strcmp(sMarks.map, curMap()) != 0) {
        memset(&sMarks, 0, sizeof(sMarks));
        snprintf(sMarks.map, sizeof(sMarks.map), "%s", curMap());
    }
}

static int marked(const MapObjectEntry* m) {
    int k;
    for (k = 0; k < TP_MARKS; k++) {
        if (sMarks.m[k] == m) {
            return 1;
        }
    }
    return 0;
}

static float dist2xz(const float a[3], const Vec* b) {
    const float dx = a[0] - b->x, dz = a[2] - b->z;
    return dx * dx + dz * dz;
}

/* the nearest still-hidden TTYD block within r (xz) of p (unmarked ones only if asked); NULL none */
static MapObjectEntry* hiddenNear(const float p[3], float r, int unmarkedOnly) {
    MapObjectWork* wp = portMobjGetWork();
    MapObjectEntry* best = NULL;
    float bestD = r * r;
    int i;
    marksForRoom();
    if (wp == NULL || wp->entries == NULL) {
        return NULL;
    }
    for (i = 0; i < wp->count; i++) {
        MapObjectEntry* m = &wp->entries[i];
        float d;
        if (!(m->flags & MOBJ_FLAG_USED) || !(m->flags & MOBJ_FLAG_HIDDEN) || (unmarkedOnly && marked(m))) {
            continue;
        }
        if (fabsf(m->position.y - p[1]) > 140.0f) {
            continue;
        }
        d = dist2xz(p, &m->position);
        if (d < bestD) {
            bestD = d;
            best = m;
        }
    }
    return best;
}

static void markBlock(MapObjectEntry* m) {
    const float at[3] = {m->position.x, m->position.y + 12.0f, m->position.z};
    int k;
    marksForRoom();
    for (k = 0; k < TP_MARKS; k++) {
        if (sMarks.m[k] == NULL) {
            sMarks.m[k] = m;
            break;
        }
    }
    portSparkOnceEntry(1, at[0], at[1], at[2]);
    pixlFxModel("EFF_light", "A_1", at, 1.0f, 0.0f);
    pixlSfxAt("SFX_F_SEARCH_DESIDE1", "SFX_ITEM_KIRAKIRA_FALL1", at);
    pixlLog(ME, "a hidden block shows at %.0f %.0f %.0f (%s), marked till hit", m->position.x, m->position.y,
            m->position.z, m->animName);
}

/* the marks' sparks, every 40 frames, until the block is hit (its hidden flag goes) or the room changes */
static void marksSpark(int frame) {
    int k;
    marksForRoom();
    for (k = 0; k < TP_MARKS; k++) {
        MapObjectEntry* m = sMarks.m[k];
        if (m == NULL) {
            continue;
        }
        if (!(m->flags & MOBJ_FLAG_USED) || !(m->flags & MOBJ_FLAG_HIDDEN)) {
            sMarks.m[k] = NULL; /* hit: the game's own block now */
            continue;
        }
        if ((frame + k * 7) % 40 == 0) {
            portSparkOnceEntry(0, m->position.x, m->position.y + 12.0f, m->position.z);
        }
    }
}

/* the person nearest her within TP_PERSON (an NPC or a field foe with a name), NULL none */
static NpcEntry* personNear(const float p[3]) {
    NpcWork* wp = npcGetWorkPtr();
    NpcEntry* best = NULL;
    float bestD = TP_PERSON * TP_PERSON;
    int i;
    if (wp == NULL || wp->entries == NULL) {
        return NULL;
    }
    for (i = 0; i < wp->total; i++) {
        NpcEntry* n = &wp->entries[i];
        float d;
        if ((n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE)) != (NPC_FLAG_USED | NPC_FLAG_ACTIVE) ||
            (n->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_NO_DISPLAY)) || n->description[0] == '\0') {
            continue;
        }
        if (p[1] < n->position.y - 20.0f || p[1] > n->position.y + n->height + 80.0f) {
            continue;
        }
        d = dist2xz(p, &n->position);
        if (d < bestD) {
            bestD = d;
            best = n;
        }
    }
    return best;
}

/* her tattle, said in the party balloon (she is where she points) */
static EVT_BEGIN(sTattleMsgEvt)
    CALL(evt_msg_print, 0, LW(0), 0, STRING("party"))
    RETURN
EVT_END()

static void say(const char* tag) {
    EventEntry* e = evtEntryType(sTattleMsgEvt, 0, 0, 26);
    if (e == NULL) {
        sTalkId = -1;
        return;
    }
    e->lwData[0] = (EvtWord)tag;
    sTalkId = e->eventId;
}

/* her own words for the field (below: a foe, a person, the room) */
const char* pixlTippiFieldWords(NpcEntry* n, int machine);
const char* pixlTippiRoomWords(void);

/* Mario's facing: 1 left (the paper's displayDirection past 180), else 0 */
static int marioLeft(const PixlField* f) {
    return f->mario != NULL && f->mario->displayDirection > 180.0f;
}

static int pointerStart(PixlField* f) {
    marioKeyOff();
    sKeysOff = 1;
    marioStSystemLevel(1);
    sLevelSet = 1;
    sTalkId = -1;
    f->pos[0] = f->party->position.x;
    f->pos[1] = f->party->position.y;
    f->pos[2] = f->party->position.z;
    /* out in front of Mario, the way he faces */
    f->work[0] = f->mario->position.x + (marioLeft(f) ? -40.0f : 40.0f);
    f->work[1] = f->mario->position.z + 10.0f;
    f->iwork[0] = 0; /* hover frames on the current hidden thing */
    f->iwork[1] = 0; /* her W_1 / O_4b grace */
    f->iwork[2] = 0; /* frames left flying to a clicked spot */
    f->iwork[4] = 0; /* held at the picture's edge (said once) */
    f->step = TP_OUT;
    pixlFieldAnim(f, "O_4a", 0);
    sHum = pixlSfx("SFX_F_SEARCH_START1", "SFX_AC_CURSOR_MOVE1");
    pixlLog(ME, "pointer out");
    return 1;
}

static int tippiStart(PixlField* f) {
    if (f->mario == NULL || f->party == NULL) {
        return 0;
    }
    if (portFlip3dReady()) {
        /* (Flip to 3D on: held, the flip; a tap, her pointer, or back to 2D when flipped) */
        f->step = TP_HOLD;
        f->iwork[5] = 0;
        return 1;
    }
    return pointerStart(f);
}

/* move her toward (tx, tz) at speed; 1 when there */
static int flyTo(PixlField* f, float tx, float tz, float speed) {
    const float dx = tx - f->pos[0], dz = tz - f->pos[2];
    const float d = sqrtf(dx * dx + dz * dz);
    if (d <= speed) {
        f->pos[0] = tx;
        f->pos[2] = tz;
        return 1;
    }
    f->pos[0] += dx / d * speed;
    f->pos[2] += dz / d * speed;
    if (fabsf(dx) > 0.5f) {
        f->party->displayDirection = dx < 0.0f ? 270.0f : 90.0f;
    }
    return 0;
}

static void place(PixlField* f) {
    const float y = f->mario->position.y + TP_HIGH + 3.0f * sinf((float)f->frame * 0.1f); /* a soft bob */
    f->pos[1] = y;
    f->party->position.x = f->pos[0];
    f->party->position.y = y;
    f->party->position.z = f->pos[2];
}

/* 1 when she, floating at (x, z), is in the picture with a margin (2D units, y up): inside its sides, under the
   Pointer's top bar, and above its bottom bar and the controls' line (portUiNoticeRect: last frame's) */
#define TP_MARGIN 24.0f
#define TP_BAR 60.0f /* (marioStSystemLevel's black bars, top and bottom) */
static int onPicture(const PixlField* f, float x, float z) {
    Vec at = {x, f->mario->position.y + TP_HIGH, z}, screen;
    float notice[4], floor = -240.0f + TP_BAR + TP_MARGIN;
    getScreenPoint(&at, &screen);
    if (portUiNoticeRect("tippi_pointer", notice) && notice[3] + TP_MARGIN > floor) {
        floor = notice[3] + TP_MARGIN;
    }
    return fabsf(screen.x) <= portUiHalfWidth() - TP_MARGIN && screen.y <= 240.0f - TP_BAR - TP_MARGIN &&
           screen.y >= floor;
}

static int pointFrame(PixlField* f, unsigned press) {
    float sx = (float)keyGetStickX(0) / 72.0f, sy = (float)keyGetStickY(0) / 72.0f, was[2];
    int moving;
    const PixlGate* g;
    MapObjectEntry* hb;
    if (press & (PAD_BUTTON_B | PAD_BUTTON_X)) {
        f->step = TP_BACK;
        pixlFieldAnim(f, "O_4e", 0);
        glowEnd();
        searchSoundsEnd();
        pixlSfx("SFX_F_SEARCH_END1", NULL);
        pixlLog(ME, "pointer back");
        return PIXL_RUN;
    }
    sx = fabsf(sx) < 0.15f ? 0.0f : sx > 1.0f ? 1.0f : sx < -1.0f ? -1.0f : sx;
    sy = fabsf(sy) < 0.15f ? 0.0f : sy > 1.0f ? 1.0f : sy < -1.0f ? -1.0f : sy;
    moving = sx != 0.0f || sy != 0.0f;
    was[0] = f->pos[0];
    was[1] = f->pos[2];
    f->pos[0] += sx * TP_SPEED;
    f->pos[2] -= sy * TP_SPEED; /* (up on the stick: into the picture) */
    if (sx != 0.0f) {
        f->party->displayDirection = sx < 0.0f ? 270.0f : 90.0f;
    }
#ifdef PIXL_PING
    {
        /* a click or a tap on the picture: the game's ping spot (carried in the pad: online and replays see it) */
        float spot[3];
        if (pixlPing(spot)) {
            f->work[0] = spot[0];
            f->work[1] = spot[2];
            f->iwork[2] = 90;
        }
    }
#endif
    if (f->iwork[2] > 0 && !moving) {
        f->iwork[2]--;
        moving = !flyTo(f, f->work[0], f->work[1], 6.0f);
        if (!moving) {
            f->iwork[2] = 0;
        }
    } else if (moving) {
        f->iwork[2] = 0;
    }
    {
        /* within her reach of Mario */
        const float dx = f->pos[0] - f->mario->position.x, dz = f->pos[2] - f->mario->position.z;
        const float d = sqrtf(dx * dx + dz * dz);
        if (d > TP_REACH) {
            f->pos[0] = f->mario->position.x + dx * TP_REACH / d;
            f->pos[2] = f->mario->position.z + dz * TP_REACH / d;
        }
    }
    /* and in the picture: a step that would take her off it, or under the controls' line, is
       held on that axis, so she slides along the edge (from off it already, any step: she can always come back) */
    if (!onPicture(f, f->pos[0], f->pos[2]) && onPicture(f, was[0], was[1])) {
        if (!f->iwork[4]) {
            f->iwork[4] = 1;
            pixlLog(ME, "pointer: held at the picture's edge");
        }
        /* (at a side, a step toward the camera widens the view of her outward: drawn in along the side instead) */
        const float in = f->pos[0] > f->mario->position.x ? -TP_SPEED : TP_SPEED;
        if (f->pos[2] != was[1] && onPicture(f, was[0], f->pos[2])) {
            f->pos[0] = was[0];
        } else if (f->pos[2] != was[1] && onPicture(f, was[0] + in, f->pos[2])) {
            f->pos[0] = was[0] + in;
        } else if (onPicture(f, f->pos[0], was[1])) {
            f->pos[2] = was[1];
        } else {
            f->pos[0] = was[0];
            f->pos[2] = was[1];
        }
    }
    /* W_1 while she flies, O_4b while she points (a few frames' grace, so it doesn't flicker) */
    f->iwork[1] = moving ? 8 : (f->iwork[1] > 0 ? f->iwork[1] - 1 : 0);
    pixlFieldAnim(f, f->iwork[1] > 0 ? "W_1" : "O_4b", 1);
    place(f);
    glowAt(f);
    pointerHint();
    /* what's in her light */
    g = pixlGateNear(PIXL_GATE_HINT, f->pos, TP_LIGHT);
    hb = g == NULL ? hiddenNear(f->pos, TP_LIGHT, 1) : NULL;
    searchSounds(g != NULL || hb != NULL);
    if (g != NULL || hb != NULL) {
        if (f->frame % 20 == 0) {
            if (g != NULL) {
                portSparkOnceEntry(0, g->x, g->y + 12.0f, g->z);
            } else {
                portSparkOnceEntry(0, hb->position.x, hb->position.y + 12.0f, hb->position.z);
            }
        }
        f->iwork[0] += moving ? 0 : 1;
        if (f->iwork[0] >= TP_HOVER || (press & PAD_BUTTON_A)) {
            f->iwork[0] = 0;
            if (g != NULL) {
                const float at[3] = {g->x, g->y + 12.0f, g->z};
                if (pixlGateHit(PIXL_GATE_HINT, at, 30.0f) > 0) {
                    pixlFxModel("EFF_light", "A_1", at, 1.2f, 0.0f);
                    pixlLog(ME, "gate %d in %s shown", g->bit, curMap());
                }
            } else {
                markBlock(hb);
            }
            pixlFieldAnim(f, "O_4c", 0);
            f->step = TP_FOUND;
            f->iwork[3] = 0;
        }
        return PIXL_RUN;
    }
    f->iwork[0] = 0;
    if (press & PAD_BUTTON_A) {
        NpcEntry* who = personNear(f->pos);
        const char* tag;
        if (who != NULL) {
            portTattleHeard(who->description, 1);
            tag = pixlTippiFieldWords(who, 0);
            f->pos[0] = who->position.x + (f->pos[0] < who->position.x ? -24.0f : 24.0f);
            f->pos[2] = who->position.z + 8.0f;
            pixlLog(ME, "tattle: %s", who->description);
        } else {
            tag = pixlTippiRoomWords();
            pixlLog(ME, "tattle: the room (%s)", curMap());
        }
        pixlFieldAnim(f, "O_4c", 0);
        f->step = TP_TALK;
        f->iwork[3] = 0;
        f->work[2] = 0.0f;
        say(tag);
    }
    return PIXL_RUN;
}

static int tippiFrame(PixlField* f) {
    const unsigned press = pixlPadPressed();
    marksSpark(f->frame);
    switch (f->step) {
        case TP_HOLD:
            if (pixlPadHeld() & PAD_BUTTON_X) {
                if (++f->iwork[5] >= TP_HOLD_FLIP) {
                    portFlip3dToggle("Tippi: the partner button held");
                    return PIXL_DONE;
                }
                return PIXL_RUN;
            }
            if (portFlip3dFlipped()) {
                portFlip3dToggle("Tippi: the partner button");
                return PIXL_DONE;
            }
            pointerStart(f);
            return PIXL_RUN;
        case TP_OUT:
            if (flyTo(f, f->work[0], f->work[1], 6.0f) || f->frame > 40) {
                f->step = TP_POINT;
                pixlFieldAnim(f, "O_4b", 1);
            } else if (pixlFieldAnimDone(f)) {
                pixlFieldAnim(f, "W_1", 1);
            }
            place(f);
            return PIXL_RUN;
        case TP_POINT:
            return pointFrame(f, press);
        case TP_FOUND:
            place(f);
            if (pixlFieldAnimDone(f) || ++f->iwork[3] > 70) {
                pixlFieldAnim(f, "O_4b", 1);
                f->step = TP_POINT;
            }
            return PIXL_RUN;
        case TP_TALK:
            place(f);
            if (pixlFieldAnimDone(f) && f->work[2] == 0.0f) {
                pixlFieldAnim(f, "O_4d", 1); /* explaining while the text is up */
                f->work[2] = 1.0f;
            }
            if (sTalkId < 0 || !evtCheckID(sTalkId)) {
                sTalkId = -1;
                pixlFieldAnim(f, "O_4b", 1);
                f->step = TP_POINT;
            }
            return PIXL_RUN;
        case TP_BACK:
        default: {
            const float tx = f->mario->position.x + (marioLeft(f) ? 24.0f : -24.0f);
            if (pixlFieldAnimDone(f)) {
                pixlFieldAnim(f, "W_1", 1);
            }
            if (flyTo(f, tx, f->mario->position.z - 10.0f, 7.0f) || f->frame > 600) {
                return PIXL_DONE;
            }
            place(f);
            return PIXL_RUN;
        }
    }
}

static void tippiEnd(PixlField* f) {
    if (sTalkId >= 0 && evtCheckID(sTalkId)) {
        evtDeleteID(sTalkId);
    }
    sTalkId = -1;
    glowEnd();
    sHintSaid = 0;
    searchSoundsEnd();
    if (sLevelSet) {
        marioStSystemLevel(0);
        sLevelSet = 0;
    }
    if (sKeysOff) {
        marioKeyOn();
        sKeysOff = 0;
    }
    pixlFieldAnim(f, NULL, 0);
    pixlLog(ME, "pointer done");
}

/* out with Mario: when something hidden is near him, she flutters fast for a moment ("something's here"); her
 * marks keep sparking */
static void tippiPassive(PixlField* f) {
    float at[3];
    marksSpark(f->frame);
    if (sPassiveFlutter > 0) {
        if (--sPassiveFlutter == 0) {
            pixlFieldAnim(f, NULL, 0);
        }
        return;
    }
    if (--sPassiveTimer > 0 || f->mario == NULL) {
        return;
    }
    sPassiveTimer = 180;
    at[0] = f->mario->position.x;
    at[1] = f->mario->position.y;
    at[2] = f->mario->position.z;
    if (pixlGateNear(PIXL_GATE_HINT, at, 200.0f) != NULL || hiddenNear(at, 200.0f, 1) != NULL) {
        sPassiveFlutter = 24;
        pixlFieldAnim(f, "O_2", 1);
        if (f->party != NULL) {
            portSparkOnceEntry(0, f->party->position.x, f->party->position.y + 20.0f, f->party->position.z);
        }
        pixlLog(ME, "senses something hidden near Mario");
    }
}

/* ================================================================ her gates: hidden ? blocks only her light shows
 * (coordinates: guesses from each room's anchors, see tippi.md; a placement row fixes them) */

#define TP_GATE(map, bit, x, y, z, reward)                                                                    \
    {map, bit, PIXL_GATE_HINT, 0, 0, x, y, z, 30.0f, 40.0f, 0.0f, 0.0f, "MOBJ_hidden_hatena_block", "S_1",    \
     "A_1", 1, reward, -1, -1, NULL}
static const PixlGate kGates[] = {
    TP_GATE("hei_00", 0, 300.0f, 60.0f, 0.0f, ITEM_HONEY_SYRUP),
    TP_GATE("nok_00", 1, 40.0f, 60.0f, -60.0f, -10), /* 60 over the east bank's grass (0); -40 was over the river */
    TP_GATE("tik_01", 2, -300.0f, 135.0f, -60.0f, ITEM_SUPER_SHROOM),
    TP_GATE("mri_00", 3, 400.0f, 60.0f, 110.0f, ITEM_FIRE_FLOWER),
    TP_GATE("muj_01", 4, 350.0f, 60.0f, 100.0f, ITEM_MAPLE_SYRUP),
    TP_GATE("bom_01", 5, -60.0f, 65.0f, 450.0f, ITEM_ICE_STORM),
};

/* ================================================================ battle */

/* her words for a foe: the linked disc's Super Paper Mario tattle for an enemy both games share (English game),
 * the numbers TTYD's (Max HP from the unit, Attack and Defense read from the game's own tattle of it); else the
 * game's text. Curated: only lines whose advice holds in TTYD. */
static const struct {
    int kind;
    const char* key;
} kOwnLines[] = {
    {UNIT_GOOMBA, "anna_ehelp_000"},         {UNIT_GOOMBA_GLITZVILLE, "anna_ehelp_000"},
    {UNIT_PARAGOOMBA, "anna_ehelp_003"},     {UNIT_GLOOMBA, "anna_ehelp_004"},
    {UNIT_KOOPA_TROOPA, "anna_ehelp_008"},   {UNIT_KOOPATROL, "anna_ehelp_012"},
    {UNIT_PARATROOPA, "anna_ehelp_016"},     {UNIT_BUZZY_BEETLE, "anna_ehelp_022"},
    {UNIT_PARABUZZY, "anna_ehelp_028"},      {UNIT_SPINY, "anna_ehelp_031"},
    {UNIT_DRY_BONES, "anna_ehelp_038"},      {UNIT_BOOMERANG_BRO, "anna_ehelp_042"},
    {UNIT_FIRE_BRO, "anna_ehelp_044"},       {UNIT_MAGIKOOPA, "anna_ehelp_052"},
    {UNIT_PUTRID_PIRANHA, "anna_ehelp_073"}, {UNIT_FROST_PIRANHA, "anna_ehelp_076"},
    {UNIT_CRAZEE_DAYZEE, "anna_ehelp_079"},  {UNIT_AMAZY_DAYZEE, "anna_ehelp_081"},
    {UNIT_FUZZY, "anna_ehelp_085"},          {UNIT_POKEY, "anna_ehelp_091"},
    {UNIT_POISON_POKEY, "anna_ehelp_093"},   {UNIT_SWOOPER, "anna_ehelp_095"},
    {UNIT_RUFF_PUFF, "anna_ehelp_103"},      {UNIT_DARK_BOO, "anna_ehelp_116"},
    {UNIT_LAVA_BUBBLE, "anna_ehelp_119"},    {UNIT_RED_CHOMP, "anna_ehelp_121"},
    {UNIT_BULLET_BILL, "anna_ehelp_135"},    {UNIT_BILL_BLASTER, "anna_ehelp_136"},
};

/* the first number after label in text (before the sentence ends), or -1 */
static int numberAfter(const char* text, const char* label) {
    const char* p = text != NULL ? strstr(text, label) : NULL;
    int n = 0;
    if (p == NULL) {
        return -1;
    }
    p += strlen(label);
    while (*p != '\0' && (*p < '0' || *p > '9') && n++ < 24) {
        if (*p == '.' || *p == '<') {
            return -1;
        }
        p++;
    }
    return *p >= '0' && *p <= '9' ? atoi(p) : -1;
}

/* the disc's line made TTYD's: only <k>, <p> and <wait n> kept, the %d's filled (Max HP, Attack), "Defense is n" /
 * "Defense n" set to TTYD's; 0 if it can't be made honest (a number missing) */
static int ownLine(const char* src, int hp, int atk, int def, char* out, size_t size) {
    size_t o = 0;
    int nums = 0;
    const char* p = src;
    while (*p != '\0' && o + 16 < size) {
        if (*p == '<') {
            const char* e = strchr(p, '>');
            if (e == NULL) {
                break;
            }
            if (!strncmp(p, "<k>", 3) || !strncmp(p, "<p>", 3) || !strncmp(p, "<wait ", 6)) {
                const size_t n = (size_t)(e - p + 1);
                if (o + n + 1 >= size) {
                    break;
                }
                memcpy(out + o, p, n);
                o += n;
            }
            p = e + 1;
            continue;
        }
        if (p[0] == '%' && p[1] == 'd') {
            const int v = nums == 0 ? hp : atk;
            if (v < 0) {
                return 0;
            }
            o += (size_t)snprintf(out + o, size - o, "%d", v);
            nums++;
            p += 2;
            continue;
        }
        if (!strncmp(p, "Defense is ", 11) || !strncmp(p, "Defense ", 8)) {
            const size_t n = !strncmp(p, "Defense is ", 11) ? 11 : 8;
            if (p[n] >= '0' && p[n] <= '9') {
                if (def < 0) {
                    return 0;
                }
                memcpy(out + o, p, n);
                o += n;
                o += (size_t)snprintf(out + o, size - o, "%d", def);
                p += n;
                while (*p >= '0' && *p <= '9') {
                    p++;
                }
                continue;
            }
        }
        out[o++] = *p++;
    }
    out[o] = '\0';
    if (o < 3 || strcmp(out + o - 3, "<k>") != 0) { /* a message ends waiting for the button */
        snprintf(out + o, size - o, "<k>");
    }
    return nums >= 1;
}

/* -- her own words for every other foe (and in every language): never Goombella's Tattle. Built from what the
 * game knows of the unit (its Max HP, Defense, spikes, fire, wings, shell...), in Tippi's voice: an opener, the
 * numbers, one or two things she notices, a closing thought. Every sentence translated (pixl-tippi.txt). The
 * choice of opener and closer follows the foe's kind (never random: replays and online rooms agree). */

static const char* const kOpen[4] = {
    "Mario... that's %s.",
    "Oh... %s. I've seen its kind before.",
    "Look, Mario. That's %s.",
    "Hmm... %s. Let me see...",
};
static const char* const kClose[4] = {
    "Be careful, Mario.",
    "Its heart feels heavy... Let's end this quickly.",
    "I believe in you, Mario.",
    "There's something sad about it, isn't there?",
};
enum {
    TR_TOP_SPIKY, TR_FRONT_SPIKY, TR_FIERY, TR_ICY, TR_ELECTRIC, TR_POISON, TR_EXPLOSIVE, TR_CEILING, TR_WINGED,
    TR_SHELL, TR_VEILED, TR_REVIVES, TR_HARD, TR_PLAIN, TR_COUNT
};
static const char* const kTrait[TR_COUNT] = {
    "There are spikes on its back. Don't jump on it, Mario. Your hammer is safer.",
    "Its front is spiky... A hammer would hurt you. Jump on it instead.",
    "It burns to the touch. Something icy would hurt it most.",
    "It's freezing cold to touch. Fire should melt it down.",
    "It crackles with electricity. Touching it will shock you.",
    "Touching it could poison you. Please be careful.",
    "It might explode. Don't stay too close!",
    "It clings to the ceiling, out of your hammer's reach.",
    "It flies. Knock it out of the air and it gets much weaker.",
    "That shell is its strength. Flip it over and its Defense is gone.",
    "It can fade from sight... but my light can find it.",
    "Even when it falls, it may get back up again.",
    "It's very hard. Attacks that pierce Defense will work best.",
    "I don't sense any tricks. Just a foe to be faced.",
};
#define TP_OWN_STATS "Its max HP is %d, and its Defense is %d."
#define TP_OWN_ATK "Its Attack is %d."
#define TP_SCAN_HEAD "SCAN COMPLETE: %s. HP %d. ATK %s. DEF %d."
#define TP_SCAN_DONE "SCAN COMPLETE."

static const BattleUnitKindPart* mainPart(const BattleUnitKind* k) {
    int i;
    if (k == NULL || k->parts == NULL || k->numParts <= 0) {
        return NULL;
    }
    for (i = 0; i < k->numParts; i++) {
        if (k->parts[i].attributes & PART_ATTR_MAIN) {
            return &k->parts[i];
        }
    }
    return &k->parts[0];
}

/* the things she notices (up to two, the most useful first) */
static int traitsOf(const BattleUnitKind* k, int def, int out[2]) {
    const BattleUnitKindPart* p = mainPart(k);
    const unsigned ca = p != NULL ? (unsigned)p->counterAttributes : 0;
    const unsigned pa = p != NULL ? (unsigned)p->attributes : 0;
    const unsigned ua = k != NULL ? k->attributeFlags : 0;
    int n = 0, t;
    for (t = 0; t < TR_PLAIN && n < 2; t++) {
        int has = 0;
        switch (t) {
            case TR_TOP_SPIKY: has = (ca & COUNTER_ATTR_TOP_SPIKY) != 0; break;
            case TR_FRONT_SPIKY: has = (ca & (COUNTER_ATTR_FRONT_SPIKY | COUNTER_ATTR_PREEMPTIVE_FRONT_SPIKY)) != 0; break;
            case TR_FIERY: has = (ca & (COUNTER_ATTR_FIERY | COUNTER_ATTR_FIERY_STATUS)) != 0; break;
            case TR_ICY: has = (ca & (COUNTER_ATTR_ICY | COUNTER_ATTR_ICY_STATUS)) != 0; break;
            case TR_ELECTRIC: has = (ca & (COUNTER_ATTR_ELECTRIC | COUNTER_ATTR_ELECTRIC_STATUS)) != 0; break;
            case TR_POISON: has = (ca & (COUNTER_ATTR_POISON | COUNTER_ATTR_POISON_STATUS)) != 0; break;
            case TR_EXPLOSIVE: has = (ca & (COUNTER_ATTR_EXPLOSIVE | COUNTER_ATTR_VOLATILE_EXPLOSIVE)) != 0; break;
            case TR_CEILING: has = (ua & UNIT_ATTR_CEILING) != 0; break;
            case TR_WINGED: has = (pa & PART_ATTR_WINGED) != 0; break;
            case TR_SHELL: has = (pa & PART_ATTR_SHELLED) != 0; break;
            case TR_VEILED: has = (ua & (UNIT_ATTR_VEILED | UNIT_ATTR_INTANGIBLE)) != 0; break;
            case TR_REVIVES: has = (ua & UNIT_ATTR_REVIVES_AFTER_KO) != 0; break;
            case TR_HARD: has = def >= 3; break;
            default: break;
        }
        if (has) {
            out[n++] = t;
        }
    }
    if (n == 0) {
        out[n++] = TR_PLAIN;
    }
    return n;
}

#ifdef PORT_MODS
#include "port/mod_host.h"
#include "port/tr.h"
#include "port/area_maps.h" /* portAreaPlaceName: a place's name in the game's language (UTF-8) */
const char* portGameLayout(const char* in, int cols, int pageLines); /* battlex_aurora.c */

static void cat(char* out, size_t size, const char* text) {
    const size_t at = strlen(out);
    if (text != NULL && text[0] != '\0') {
        snprintf(out + at, size - at, "%s%s", at > 0 ? " " : "", text);
    }
}

/* the foe's name in UTF-8 (the game's own, in the game's language) */
static void nameOf(const TattleEntry* te, char* out, size_t size) {
    const char* game = te != NULL && te->enemyTag != NULL ? msgSearch(te->enemyTag) : NULL;
    out[0] = '\0';
    if (game != NULL) {
        portTextFromGame(game, out, size);
    }
}

/* her own words for a foe of kind (its BattleUnitKind k, Max HP hp), set as tag (machine: Tiptron's data header
 * first); 1 set */
static int composeOwn(const BattleUnitKind* k, int kind, int hp, const TattleEntry* te, int atk, int machine,
                      const char* tag) {
    static char sPage1[400], sPage2[600], sOut[1400];
    const BattleUnitKindPart* p = mainPart(k);
    const int def = p != NULL && p->defense != NULL ? p->defense->defenses[ELEMENT_NORMAL] : 0;
    const int pick = (kind * 7 + 3) & 3;
    char name[96], buf[300];
    int seen[2], n, i;
    nameOf(te, name, sizeof(name));
    if (name[0] == '\0') {
        return 0;
    }
    sPage1[0] = sPage2[0] = '\0';
    if (machine) {
        char a[16];
        snprintf(a, sizeof(a), atk >= 0 ? "%d" : "?", atk);
        snprintf(buf, sizeof(buf), portTrMessage(TP_SCAN_HEAD), name, hp, a, def);
        cat(sPage1, sizeof(sPage1), buf);
    } else {
        snprintf(buf, sizeof(buf), portTrMessage(kOpen[pick]), name);
        cat(sPage1, sizeof(sPage1), buf);
        snprintf(buf, sizeof(buf), portTrMessage(TP_OWN_STATS), hp, def);
        cat(sPage1, sizeof(sPage1), buf);
        if (atk >= 0) {
            snprintf(buf, sizeof(buf), portTrMessage(TP_OWN_ATK), atk);
            cat(sPage1, sizeof(sPage1), buf);
        }
    }
    n = traitsOf(k, def, seen);
    for (i = 0; i < n; i++) {
        cat(sPage2, sizeof(sPage2), portTrMessage(kTrait[seen[i]]));
    }
    cat(sPage2, sizeof(sPage2), portTrMessage(kClose[(pick + 1) & 3]));
    snprintf(sOut, sizeof(sOut), "%s\n<k>\n<p>\n", portGameLayout(sPage1, 30, 3));
    {
        const size_t at = strlen(sOut);
        char p2[640];
        snprintf(p2, sizeof(p2), "%s<k>", sPage2);
        snprintf(sOut + at, sizeof(sOut) - at, "%s", portGameLayout(p2, 30, 3));
    }
    return portModsSetMessage(tag, sOut);
}

/* one page of her own words (machine: Tiptron's "SCAN COMPLETE." before them; a name, UTF-8, for its %s), set as
 * tag; 1 set */
static int composePage(const char* english, int machine, const char* tag, const char* name) {
    static char sOut[800];
    char text[600] = "", line[400];
    if (machine) {
        cat(text, sizeof(text), portTrMessage(TP_SCAN_DONE));
    }
    if (name != NULL) {
        snprintf(line, sizeof(line), portTrMessage(english), name);
    } else {
        snprintf(line, sizeof(line), "%s", portTrMessage(english));
    }
    cat(text, sizeof(text), line);
    strncat(text, "<k>", sizeof(text) - strlen(text) - 1);
    snprintf(sOut, sizeof(sOut), "%s", portGameLayout(text, 30, 3));
    return portModsSetMessage(tag, sOut);
}
#endif

/* the message for a foe of kind in her words (machine: Tiptron's, a data header first): the disc's line for a shared
 * foe on an English game, else her own composed words, else (no mods layer: the headless build) the game's text.
 * own: the tag her words are set under. */
static const char* wordsForKind(const BattleUnitKind* kp, int kind, int hp, int machine, const char* own) {
    static char sLine[1024];
    const TattleEntry* te = kind > 0 ? battleGetUnitMonosiriPtr(kind) : NULL;
    const char* tag = te != NULL ? te->tattleBtlTag : "msg_kuri_map";
    const char* game = te != NULL ? msgSearch(te->tattleBtlTag) : NULL;
    const int english = game != NULL && strstr(game, "Max HP") != NULL;
    const int atk = english ? numberAfter(game, "Attack") : -1;
    size_t k;
    if (te == NULL) {
        return tag;
    }
    if (english && portSpmLinked()) {
        for (k = 0; k < sizeof(kOwnLines) / sizeof(kOwnLines[0]); k++) {
            const char* disc;
            if (kOwnLines[k].kind != kind) {
                continue;
            }
            disc = portSpmText(kOwnLines[k].key, 1);
            if (disc != NULL && ownLine(disc, hp, atk, numberAfter(game, "Defense"), sLine, sizeof(sLine))) {
                if (machine) {
                    /* (her header on its own page before Tippi's line) */
                    char head[200], name[96] = "";
                    const char* g = te->enemyTag != NULL ? msgSearch(te->enemyTag) : NULL;
                    char a[16];
                    const size_t used = strlen(sLine);
                    if (g != NULL) {
                        snprintf(name, sizeof(name), "%s", g);
                    }
                    snprintf(a, sizeof(a), atk >= 0 ? "%d" : "?", atk);
                    snprintf(head, sizeof(head), TP_SCAN_HEAD "\n<k>\n<p>\n", name, hp, a,
                             numberAfter(game, "Defense") < 0 ? 0 : numberAfter(game, "Defense"));
                    if (strlen(head) + used + 1 < sizeof(sLine)) {
                        memmove(sLine + strlen(head), sLine, used + 1);
                        memcpy(sLine, head, strlen(head));
                    }
                }
                pixlMsg(own, sLine);
                pixlLog(machine ? PIXL_TIPTRON : ME, "her own words for unit kind %d (%s)", kind, kOwnLines[k].key);
                return own;
            }
            break;
        }
    }
#ifdef PORT_MODS
    if (composeOwn(kp, kind, hp, te, atk, machine, own)) {
        pixlLog(machine ? PIXL_TIPTRON : ME, "her own words for unit kind %d (composed)", kind);
        return own;
    }
#else
    (void)kp;
#endif
    return tag;
}

static const char* tippiWordsFor(BattleUnit* unit, int machine) {
    if (unit == NULL) {
        return "msg_kuri_map";
    }
    return wordsForKind(unit->kindParams, (int)unit->currentKind,
                        unit->kindParams != NULL ? unit->kindParams->maxHp : unit->maxHp, machine,
                        machine ? "pixl_tiptron_own_line" : "pixl_tippi_own_line");
}

/* pixlTippiSays(unit, OUT tag): the message Tippi says for the unit (her own words, never Goombella's) */
USER_FUNC(pixlTippiSays) {
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    evtSetValue(event, event->args[1], (EvtWord)tippiWordsFor(unit, 0));
    return EVT_RETURN_DONE;
}

/* pixlTiptronSays(unit, OUT tag): Tiptron's: Tippi's words after her data header (pixl_tiptron_pc.c) */
USER_FUNC(pixlTiptronSays) {
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    evtSetValue(event, event->args[1], (EvtWord)tippiWordsFor(unit, 1));
    return EVT_RETURN_DONE;
}

/* -- the field's Tattles in her words too (never Goombella's text in a Tippi/Tiptron place).
 * A field foe: its battle's first unit, as in battle. A person: what she feels of their heart (SPM's Tippi reads
 * hearts), one of her lines chosen by the person (the same one every time). The room: her feeling for the place, by
 * its area. Without the mods layer (headless): the game's text. */
static const char* const kHeart[12] = {
    "Their heart feels warm, Mario. I think we can trust them.",
    "There's a lot on their mind, I think.",
    "They seem cheerful... though hearts can hide things.",
    "Their heart feels a little lonely.",
    "They're braver than they look.",
    "So busy... I don't think they even noticed me.",
    "Their heart is kind. Be gentle with them, Mario.",
    "They seem nervous. I wonder why.",
    "Such a proud heart! It's almost bright.",
    "They're curious about you, Mario. I can tell.",
    "Something sad lingers in their heart.",
    "Hmm... they're hard to read. Talk with them, Mario.",
};
static const struct {
    const char* area;
    const char* english;
} kPlaces[] = {
    {"gor", "%s... so many hearts here, Mario, and not all of them honest."}, /* (%s: the place, at run time) */
    {"tik", "It's so dark down here. Something old sleeps under this town... I can feel it."},
    {"hei", "What a peaceful meadow. The flowers almost seem to be smiling."},
    {"nok", "The people here are gentle. Their hearts feel calm, Mario."},
    {"gon", "This castle is cold... A great, hungry heart lives here."},
    {"win", "These woods are so quiet. Even the trees seem to be holding their breath."},
    {"mri", "This tree is alive, Mario. I can feel its heart beating, slow and old."},
    {"tou", "So much noise and light! Everyone here wants to be seen."},
    {"usu", "This town is full of fear. Every heart here trembles."},
    {"gra", "A lonely road... I wouldn't want to walk it alone."},
    {"jin", "Something in this steeple is watching us. Stay close, Mario."},
    {"muj", "This island is wild. The air smells of salt and old secrets."},
    {"dou", "Water and darkness... and a heart that has waited a very long time."},
    {"rsh", "The train hums like a heartbeat. Someone aboard is hiding something."},
    {"eki", "This station is empty and rusted. Only the wind is waiting for a train."},
    {"pik", "Such fine houses. But gold doesn't make a heart any richer, does it?"},
    {"bom", "It's freezing! Even so, the people here have warm hearts."},
    {"moo", "The Moon... It's so silent here. I can see the whole world."},
    {"aji", "Machines everywhere... No warmth at all. I don't like it, Mario."},
    {"las", "This place is full of shadows. Whatever waits at the end is very old and very angry."},
    {"jon", "Deeper and deeper... Mario, how far down does this go?"},
};
#define TP_PLACE_ANY "Hmm... I can't read this place yet, Mario. Let's look around."

/* the field Tattle of n in her words (machine: Tiptron's): the tag to print */
const char* pixlTippiFieldWords(NpcEntry* n, int machine) {
    const char* own = machine ? "pixl_tiptron_field_line" : "pixl_tippi_field_line";
    const BattleGroupSetup* g = n != NULL && (n->flags & NPC_FLAG_ENEMY) ? n->battleInfo.groupSetup : NULL;
    if (n == NULL) {
        return "msg_kuri_map";
    }
    if (g != NULL && g->numEnemies > 0 && g->enemyData != NULL && g->enemyData[0].unitKindParams != NULL) {
        const BattleUnitKind* k = g->enemyData[0].unitKindParams;
        const char* tag = wordsForKind(k, (int)k->unitType, k->maxHp, machine, own);
        if (tag == own) {
            return tag;
        }
    }
#ifdef PORT_MODS
    {
        unsigned h = 5381;
        const char* c;
        for (c = n->description; *c != '\0'; c++) {
            h = h * 33u + (unsigned char)*c;
        }
        if (composePage(kHeart[h % 12u], machine, own, NULL)) {
            pixlLog(machine ? PIXL_TIPTRON : ME, "her own words for %s (heart %u)", n->description, h % 12u);
            return own;
        }
    }
#endif
    return portTattleTag(n->description);
}

/* the room's Tattle in her words: the tag to print */
const char* pixlTippiRoomWords(void) {
#ifdef PORT_MODS
    const char* map = gp != NULL ? gp->currentMapName : "";
    const char* english = TP_PLACE_ANY;
    size_t k;
    for (k = 0; k < sizeof(kPlaces) / sizeof(kPlaces[0]); k++) {
        if (strncmp(map, kPlaces[k].area, 3) == 0) {
            english = kPlaces[k].english;
            break;
        }
    }
    if (composePage(english, 0, "pixl_tippi_room_line", strstr(english, "%s") != NULL ? portAreaPlaceName(map) : NULL)) {
        pixlLog(ME, "her own words for the room %s", map);
        return "pixl_tippi_room_line";
    }
#endif
    return portTattleMapTag(portMsgHas("msg_kuri_map") ? "msg_kuri_map" : "pc_tattle_map");
}

/* pixlTippiTattled(unit): the game's Tattle bookkeeping (the log, and its HP shown from now on) */
USER_FUNC(pixlTippiTattled) {
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    if (unit != NULL) {
        battleSetUnitMonosiriFlag(unit->currentKind);
    }
    return EVT_RETURN_DONE;
}

static BattleWeapon sWTattle, sWFlutter, sWReveal, sWHeart;
/* working copies, filled per use (the command's outcome and her rank) */
static BattleWeapon sWeakSpot, sFlutterHit, sRevealHit;

/* tippiWeapon(kind, a, OUT weapon): 0 the weak spot (DEF -1 1 turn; Super 2 turns; Ultra -2), 1 Flutter's dizzy
 * (a: beats hit: 40 / 70 / 100%, 1 turn, Super and up 2), 2 Revelation's DEF -1 for 1 turn (a: the release good) */
static USER_FUNC(tippiWeapon) {
    const int kind = evtGetValue(event, event->args[0]);
    const int a = evtGetValue(event, event->args[1]);
    const int rank = pixlRank(ME);
    BattleWeapon* w;
    if (kind == 0) {
        w = &sWeakSpot;
        *w = sWTattle;
        w->defChangeChance = 100;
        w->defChangeTime = (s8)(rank >= 1 ? 2 : 1);
        w->defChangeStrength = (s8)(rank >= 2 ? -2 : -1);
    } else if (kind == 1) {
        w = &sFlutterHit;
        *w = sWFlutter;
        w->dizzyChance = (u8)(a >= 3 ? 100 : a == 2 ? 70 : a == 1 ? 40 : 0);
        w->dizzyTime = (s8)(rank >= 1 ? 2 : 1);
    } else {
        w = &sRevealHit;
        *w = sWReveal;
        w->defChangeChance = (u8)(a ? 100 : 0);
        w->defChangeTime = 1;
        w->defChangeStrength = -1;
    }
    evtSetValue(event, event->args[2], (EvtWord)w);
    return EVT_RETURN_DONE;
}

/* tippiUnveil(unit): Invisible and Dodgy off (her light shows what hides) */
static USER_FUNC(tippiUnveil) {
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    if (unit != NULL) {
        BtlUnit_SetStatus(unit, STATUS_INVISIBLE, 0, 0);
        BtlUnit_SetStatus(unit, STATUS_DODGY, 0, 0);
    }
    return EVT_RETURN_DONE;
}

/* tippiHeal(OUT hp, fill 0..100): Heartlight's HP by the gauge (3 / 5 / 7 / 10) */
static USER_FUNC(tippiHeal) {
    const int fill = evtGetValue(event, event->args[1]);
    evtSetValue(event, event->args[0], fill > 99 ? 10 : fill >= 66 ? 7 : fill >= 33 ? 5 : 3);
    return EVT_RETURN_DONE;
}

/* tippiCure(unit): every bad status off (Heartlight) */
static USER_FUNC(tippiCure) {
    static const StatusEffectType kBad[] = {STATUS_SLEEP, STATUS_STOP, STATUS_DIZZY, STATUS_POISON,
                                            STATUS_CONFUSE, STATUS_BURN, STATUS_FREEZE, STATUS_SLOW,
                                            STATUS_TINY, STATUS_ATTACK_DOWN, STATUS_DEFENSE_DOWN};
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    size_t k;
    for (k = 0; unit != NULL && k < sizeof(kBad) / sizeof(kBad[0]); k++) {
        BtlUnit_SetStatus(unit, kBad[k], 0, 0);
    }
    return EVT_RETURN_DONE;
}

/* the start of a move: target, weapon (LW(12)), declared (declare), paid */
#define TP_BEGIN(declare)                                                                                     \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare                                                                                                   \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)                                                       \
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("PKR_S_1")) /* (the host's pose: never drawn) */
#define TP_DECLARE_ONE                                                                                        \
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))                                                \
    CALL(btlevtcmd_WaitGuardMove)
#define TP_DECLARE_ALL                                                                                        \
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)                                                           \
    CALL(btlevtcmd_WaitGuardMove)

/* home, her own idle again, the after-move badges, the wait */
#define TP_HOME_END                                                                                           \
    CALL(evt_audience_ap_recovery)                                                                            \
    CALL(btlevtcmd_InviteApInfoReport)                                                                        \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                       \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_off_posoffset_manual, 0)                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)                                                           \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))                                                  \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)                                \
    LABEL(99)                                                                                                 \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN

/* fly to the foe LW(3)/LW(4): before its hit point, a little above (her pointing spot) */
#define TP_FLY_TO_FOE(anim, speed)                                                                            \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))                       \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))                                                \
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                              \
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 42)                                                \
    ADD(LW(1), 22)                                                                                            \
    ADD(LW(2), 8)                                                                                             \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR(anim), 1)                                                            \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(speed))                                                 \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)

/* the command's rating (LW(6) its result): the success effect on LW(3) and the audience's cheer, or their sigh */
#define TP_RATE                                                                                               \
    CALL(btlevtcmd_GetResultAC, LW(6))                                                                        \
    IF_BITS_SET(LW(6), 2)                                                                                     \
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(7))                                           \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))                                                \
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                          \
        CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))                                           \
    ELSE                                                                                                      \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)                                                   \
    END_IF

/* the dodge a pre-check gave (LW(5)): the foe's own avoid */
#define TP_AVOID                                                                                              \
    IF_INT_EQUAL(LW(5), 3)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 38)                                                                 \
    END_IF                                                                                                    \
    IF_INT_EQUAL(LW(5), 6)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 39)                                                                 \
    END_IF                                                                                                    \
    IF_INT_EQUAL(LW(5), 2)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 40)                                                                 \
    END_IF

/* -- 1. Tattle: her pointer. She flies before the foe and points (O_4a, O_4b) while the sight is lined up
 * (ShotTarget: Flurrie's Body Slam's kind of command); the shot: O_4c and a glint (EFF_light) on it, and a weak
 * spot (DEF down); then the game's card and her words (O_4d, T_1). A miss still tells (her flinch, O_3), with no
 * weak spot. */
static EVT_BEGIN(sTattleEvt)
    TP_BEGIN()
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Tattle: she points"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 260)
    TP_FLY_TO_FOE("W_1", 5.0f)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_4a"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_4b"), 1)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    CALL(btlevtcmd_AcSetParamAll, LW(3), LW(4), 180, LW(0), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 8, 1, 0)
    WAIT_FRAMES(20)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_StopAC)
    TP_RATE
    IF_BITS_SET(LW(6), 2)
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_4c"), 0)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_light"), PTR("A_1"), LW(0), LW(1), LW(2), FLOAT(1.0f))
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ITEM_KIRAKIRA_FALL1"))
        CALL(tippiWeapon, 0, 0, LW(13))
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Tattle: a weak spot (DEF down)"))
        CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    ELSE
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_3"), 0)
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLINCH)
        CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Tattle: missed the point"))
    END_IF
    /* the game's card (its unit work 0: the card's steps) and her words */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_4d"), 1)
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 0)
    SPAWN_EVENT(christine_dictionary_event)
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 1)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    LABEL(10)
    CALL(btlevtcmd_GetUnitWork, BTL_UNIT_SELF, 0, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 3)
        WAIT_FRAMES(1)
        GOTO(10)
    END_IF
    CALL(pixlTippiSays, LW(3), LW(0))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("T_1"), 1)
    CALL(evt_msg_print, 2, LW(0), 0, BTL_UNIT_SELF)
    CALL(pixlTippiTattled, LW(3))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Tattle: told"))
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 4)
    LABEL(20)
    CALL(btlevtcmd_GetUnitWork, BTL_UNIT_SELF, 0, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        WAIT_FRAMES(1)
        GOTO(20)
    END_IF
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_4e"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    TP_HOME_END
EVT_END()

/* -- 2. Rainbow Flutter: she darts to the foe's face (R_1) and flutters there; timed presses on her wing beats
 * (TimingA, Headbonk's kind, on while they're good, up to three); each beat a fast spin of her wings and a burst of
 * stars; the dizzy chance by the beats hit (40 / 70 / 100%), 1 turn (Super and up: 2). No damage, no contact. */
static EVT_BEGIN(sFlutterEvt)
    TP_BEGIN(TP_DECLARE_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Rainbow Flutter: out"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 240)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    TP_FLY_TO_FOE("R_1", 8.0f)
    CALL(btlevtcmd_StartAC, 1)
    SET_VALUE(LW(10), 0)
    LABEL(10)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("S_2"), 1)
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)
    CALL(btlevtcmd_ResultAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("small_star"), 3, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ITEM_KIRAKIRA_FALL1"))
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_SET(LW(6), 2)
        ADD(LW(10), 1)
        IF_INT_LESS(LW(10), 3)
            WAIT_FRAMES(6)
            GOTO(10)
        END_IF
    END_IF
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    IF_INT_GREATER(LW(10), 0)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(7))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(tippiWeapon, 1, LW(10), LW(13))
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 1)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Rainbow Flutter: it hits (the dizzy roll)"))
    ELSE
        TP_AVOID
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Rainbow Flutter: dodged"))
    END_IF
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_2"), 1)
    WAIT_FRAMES(20)
    TP_HOME_END
EVT_END()

/* -- 3. Revelation (Super): she rises over the stage and shines (O_4d, a flash every 30 frames) while the light is
 * held and let go in the zone (GaugeTiming, the stick held left: Shell Toss's kind); then foe by foe a glint
 * (EFF_light): tattled (log, HP), Invisible and Dodgy stripped; a good release also DEF -1 for 1 turn on each. */
static EVT_BEGIN(sRevealEvt)
    TP_BEGIN(TP_DECLARE_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Revelation: she rises"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, 0, 90, 10, 0, -1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_4d"), 1)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(0), 360)
        SET_VALUE(LW(1), 100)
        CASE_EQUAL(-2)
        SET_VALUE(LW(0), 280)
        SET_VALUE(LW(1), 150)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 240)
        SET_VALUE(LW(1), 200)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 200)
        SET_VALUE(LW(1), 250)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 200)
        SET_VALUE(LW(1), 360)
        CASE_EQUAL(2)
        SET_VALUE(LW(0), 200)
        SET_VALUE(LW(1), 600)
        CASE_DEFAULT
        SET_VALUE(LW(0), 200)
        SET_VALUE(LW(1), 960)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 2, LW(0), 0, 1, LW(1), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 3)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 19, 1, 60)
    BEGIN_SIBLING_EVENT_GET_ID(LW(11))
        LOOP(0)
            CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLASH)
            WAIT_FRAMES(30)
        END_LOOP
    END_SIBLING_EVENT
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(11))
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    SET_VALUE(LW(9), 0)
    IF_BITS_SET(LW(6), 2)
        SET_VALUE(LW(9), 1)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(7))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_4c"), 0)
    CALL(tippiWeapon, 2, LW(9), LW(13))
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(30)
    IF_INT_NOT_EQUAL(LW(3), -1)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_light"), PTR("A_1"), LW(0), LW(1), LW(2), FLOAT(1.0f))
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ITEM_KIRAKIRA_FALL1"))
        CALL(pixlTippiTattled, LW(3))
        CALL(tippiUnveil, LW(3))
        IF_INT_EQUAL(LW(9), 1)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        END_IF
        WAIT_FRAMES(6)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        GOTO(30)
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Revelation: every foe tattled and unveiled"))
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    TP_HOME_END
EVT_END()

/* -- 4. Heartlight (Ultra): she flies to Mario's head (W_1), and while A is mashed (RepeatedlyLv: Bob-ombast's
 * kind) her wings shine (T_2, a flash every 8 frames); the gauge gives 3 / 5 / 7 / 10 HP and every bad status on
 * him lifts. */
static EVT_BEGIN(sHeartEvt)
    TP_BEGIN()
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Heartlight: to Mario"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(1), 8)
    ADD(LW(0), 18)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("T_2"), 1)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(0), 300)
        SET_VALUE(LW(1), 20)
        SET_VALUE(LW(2), 20)
        CASE_EQUAL(-2)
        SET_VALUE(LW(0), 270)
        SET_VALUE(LW(1), 18)
        SET_VALUE(LW(2), 22)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 255)
        SET_VALUE(LW(1), 17)
        SET_VALUE(LW(2), 23)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 225)
        SET_VALUE(LW(1), 16)
        SET_VALUE(LW(2), 24)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 210)
        SET_VALUE(LW(1), 15)
        SET_VALUE(LW(2), 26)
        CASE_EQUAL(2)
        SET_VALUE(LW(0), 180)
        SET_VALUE(LW(1), 14)
        SET_VALUE(LW(2), 28)
        CASE_DEFAULT
        SET_VALUE(LW(0), 150)
        SET_VALUE(LW(1), 13)
        SET_VALUE(LW(2), 28)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 1, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)
    CALL(btlevtcmd_AcSetFlag, 64)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)
    BEGIN_SIBLING_EVENT_GET_ID(LW(11))
        LOOP(0)
            CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLASH)
            WAIT_FRAMES(8)
        END_LOOP
    END_SIBLING_EVENT
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(11))
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(8))
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_SET(LW(6), 2)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(7))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(tippiHeal, LW(9), LW(8))
    CALL(btlevtcmd_RecoverHp, LW(3), LW(4), LW(9))
    CALL(tippiCure, LW(3))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    ADD(LW(1), LW(5))
    CALL(evt_eff, 0, STRING("recovery"), 0, LW(0), LW(1), LW(2), LW(9), 0, 0, 0, 0, 0, 0, 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_HP_RECOVER_SHINE2"))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Heartlight: Mario healed and cured"))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("S_2"), 1)
    WAIT_FRAMES(40)
    TP_HOME_END
EVT_END()

/* the weapons (name / description: tags the framework registers moves[k].nameEn / descEn under) */
#define TP_FOE_ONE                                                                                            \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |            \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)
#define TP_FOE_ALL                                                                                            \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |            \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS)
#define TP_ALLY                                                                                               \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OPPOSING_ALLIANCE |       \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)

static void weapon(BattleWeapon* w, const char* tag, const char* desc, int fp, unsigned cls, unsigned prop,
                   const char* help, unsigned special, EvtWord* script) {
    memset(w, 0, sizeof(*w));
    w->name = tag;
    w->description = desc;
    w->baseAccuracy = 100;
    w->baseFpCost = (s8)fp;
    w->reserved_14 = 1.0f;
    w->stylishCommandMultiplier = 1;
    w->reserved_19 = 5;
    w->bingoSlotChance = 100;
    w->reserved_1B = 50;
    w->targetClassFlags = cls;
    w->targetPropertyFlags = prop;
    w->element = ELEMENT_NORMAL;
    w->acLevel = 3;
    w->reserved_6F = 2;
    w->acHelpMsg = help;
    w->special = (BattleWeaponSpecialFlags)special;
    w->counterResistFlags = COUNTER_RESIST_ALL;
    w->targetWeightFlags = TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM;
    w->attackEvtScript = script;
    w->stageEffectRates[3] = 100;
}

static void tippiInit(void) {
    weapon(&sWTattle, "pixl_tippi_tattle", "pixl_tippi_tattle_desc", 0, TP_FOE_ONE,
           TARGET_PROP_TATTLE | TARGET_PROP_START_OPPOSING_SIDE, "pixl_ac_aim",
           SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE, sTattleEvt);
    weapon(&sWFlutter, "pixl_tippi_flutter", "pixl_tippi_flutter_desc", 2, TP_FOE_ONE,
           TARGET_PROP_START_OPPOSING_SIDE, "pixl_ac_press", SPECIAL_UNGUARDABLE, sFlutterEvt);
    weapon(&sWReveal, "pixl_tippi_reveal", "pixl_tippi_reveal_desc", 3, TP_FOE_ALL,
           TARGET_PROP_START_OPPOSING_SIDE, "pixl_ac_left_gauge", SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE,
           sRevealEvt);
    weapon(&sWHeart, "pixl_tippi_heart", "pixl_tippi_heart_desc", 5, TP_ALLY, TARGET_PROP_START_OWN_SIDE,
           "pixl_ac_mash_a", SPECIAL_ALWAYS_HITS | SPECIAL_IGNORE_STATUS_VULNERABILITY | SPECIAL_UNGUARDABLE,
           sHeartEvt);
}

/* her look for the host's (Goombella's) kinds: first match wins over the shared alias table. Her idle is S_2, as
   Super Paper Mario's guide.c (Tippi's own code, not fairy.c's) plays it: her wings beat 66 degrees every 60
   frames. FRY_infom's S_1 is a rest pose, the wings swinging 5 degrees in 140 frames: played for standing (the
   field's and the battle's idle) she hovered with her wings held still ("Tippi doesn't flap") */
static const PixlAnimMap kAnims[] = {
    {"S", "S_2", PIXL_FX_BOB},     {"Z", "S_2", 0},            {"W", "W_1", 0},
    {"J", "W_1", PIXL_FX_STRETCH}, {"F", "W_1", 0},            {"R", "R_1", 0},
    {"T", "T_1", 0},               {"N", "N_1", PIXL_FX_SWAY}, {"D", "O_3", PIXL_FX_FLINCH},
    {"G", "S_2", 0},               {"C", "O_2", 0},            {"I", "T_2", 0},
    {"O", "O_2", 0},               {"X", "S_2", PIXL_FX_SPIN}, {"Y", "S_2", PIXL_FX_SPIN},
    {"U", "O_4c", 0},              {"A", "O_4b", 0},           {"E", "S_2", 0},
    {"H", "S_2", 0},               {"K", "S_2", 0},            {"L", "S_2", 0},
    {"B", "S_2", 0},               {"M", "S_2", 0},
};

const PixlDef gPixl_tippi = {
    .which = PIXL_TIPPI,
    .name = "tippi",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = tippiStart,
    .fieldFrame = tippiFrame,
    .fieldEnd = tippiEnd,
    .fieldPassive = tippiPassive,
    .stateWhileUsing = 0,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves = {{"pixl_tippi_tattle", "Tattle", "Point at an enemy to learn about it. A perfect point finds a weak spot.",
               &sWTattle},
              {"pixl_tippi_flutter", "Rainbow Flutter", "Flutter in an enemy's face. It may get dizzy.", &sWFlutter},
              {"pixl_tippi_reveal", "Revelation", "Light up every enemy: learn about them all and strip their veils.",
               &sWReveal},
              {"pixl_tippi_heart", "Heartlight", "Tippi's warm light heals Mario and cures what ails him.", &sWHeart}},
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "Tippi, the Pixl who guides. Point her at people, foes and hidden things.",
    .fieldHelpEn = "Tippi points: steer her light to find hidden blocks and hear what she knows.",
    .init = tippiInit,
    /* players 3 and 4: her pointer freezes the room and takes Mario's keys: from a companion, the buzzer */
    .companionOk = 0,
};
