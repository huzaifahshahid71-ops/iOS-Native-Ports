/* Fight preview (port/include/port/battle_notes.h): near a foe in the field whose kind the Tattle Log has, a small
 * card over it names the group its fight brings. The group is the one the foe was set up with
 * (npcSetupBattleInfo picks it from the battle's list as the room loads, Archipelago's lineup put in), so it is the
 * fight's own; units a fight adds as it starts or calls in later are not in it, and a group with a foe that calls
 * more says "may bring more". Draw only. */
#include "port/battle_notes.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/view.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define REACH 170.0f   /* how near Mario comes (in the room's units: a few steps) */
#define FADE 8         /* frames the card takes to come and go */

static int previewOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("fight_preview", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0 && portLabOn("fight_preview");
}

/* the Tattle Log has the unit's entry: it, or a unit sharing its entry (the Glitz Pit's Goombas are the Goomba's) */
static int tattled(int unit) {
    const TattleEntry* t;
    int u;
    if (unit <= 0 || unit >= UNIT_MAX) {
        return 0;
    }
    if (swGet(unit + GSWF_TATTLE_BASE)) {
        return 1;
    }
    t = battleGetUnitMonosiriPtr(unit);
    if (t == NULL || t->tattleLogTag == NULL || t->tattleLogTag[0] == '\0') {
        return 0;
    }
    for (u = 1; u < UNIT_MAX; u++) {
        const TattleEntry* o = battleGetUnitMonosiriPtr(u);
        if (u != unit && o != NULL && o->tattleLogTag != NULL && strcmp(o->tattleLogTag, t->tattleLogTag) == 0 &&
            swGet(u + GSWF_TATTLE_BASE)) {
            return 1;
        }
    }
    return 0;
}

/* foes that bring more into their fight (summons, clones, calls for help, segments) */
static int callsMore(int unit) {
    switch (unit) {
        case UNIT_KOOPATROL:
        case UNIT_DARK_KOOPATROL:
        case UNIT_MAGIKOOPA:
        case UNIT_RED_MAGIKOOPA:
        case UNIT_WHITE_MAGIKOOPA:
        case UNIT_GREEN_MAGIKOOPA:
        case UNIT_LAKITU:
        case UNIT_DARK_LAKITU:
        case UNIT_YUX:
        case UNIT_Z_YUX:
        case UNIT_X_YUX:
        case UNIT_POKEY:
        case UNIT_POISON_POKEY:
        case UNIT_WIZZERD:
        case UNIT_DARK_WIZZERD:
        case UNIT_ELITE_WIZZERD:
            return 1;
        default:
            return 0;
    }
}

/* the group's foes as the card says them, "Hyper Goomba, Hyper Paragoomba x2" (the game's encoding); 0 when the
   first foe's kind isn't in the Tattle Log (or there is no group) */
static int groupWords(const BattleGroupSetup* g, char* out, size_t size) {
    int kinds[8], counts[8], n = 0, i, k, more = 0, first = -1;
    size_t used = 0;
    out[0] = '\0';
    if (g == NULL || g->enemyData == NULL || g->numEnemies <= 0) {
        return 0;
    }
    for (i = 0; i < g->numEnemies && i < 16; i++) {
        const BattleUnitSetup* s = &g->enemyData[i];
        int unit;
        if (s->unitKindParams == NULL || s->alliance != 1) {
            continue; /* (stage props, the system's units) */
        }
        unit = (int)s->unitKindParams->unitType;
        if (first < 0) {
            first = unit;
        }
        more |= callsMore(unit);
        for (k = 0; k < n && kinds[k] != unit; k++) {
        }
        if (k == n && n < 8) {
            kinds[n] = unit;
            counts[n++] = 0;
        }
        if (k < 8) {
            counts[k]++;
        }
    }
    if (first < 0 || !tattled(first)) {
        return 0;
    }
    for (k = 0; k < n && used + 8 < size; k++) {
        const BattleUnitKind* kind = NULL;
        const char* name;
        for (i = 0; i < g->numEnemies; i++) {
            if (g->enemyData[i].unitKindParams != NULL && (int)g->enemyData[i].unitKindParams->unitType == kinds[k]) {
                kind = g->enemyData[i].unitKindParams;
                break;
            }
        }
        name = kind != NULL && kind->name != NULL ? msgSearch(kind->name) : "?";
        if (counts[k] > 1) {
            used += (size_t)snprintf(out + used, size - used, "%s%s x%d", k > 0 ? ", " : "", name, counts[k]);
        } else {
            used += (size_t)snprintf(out + used, size - used, "%s%s", k > 0 ? ", " : "", name);
        }
    }
    if (more && used + 4 < size) {
        snprintf(out + used, size - used, "%s", portTrGame(", may bring more"));
    }
    return 1;
}

static struct {
    int npc;        /* the card's foe (its NPC slot), -1 none */
    int age;        /* frames shown; counts down to 0 once gone */
    int leaving;
    char text[256];
    Vec at;         /* over its head */
    Vec marioFeet, marioHead; /* the card never stands over Mario */
    char said[256]; /* the last read aloud */
} sCard = {-1};
static float sCardRect[4]; /* the card as last drawn (2D: left, bottom, right, top); right <= left: none */

static void cardDisp(CameraId camId, void* param) {
    Vec screen, at = sCard.at;
    const float a = (float)(sCard.age > FADE ? FADE : sCard.age) / (float)FADE;
    const char* head = portUiGameText("In this fight");
    float scale, w, wHead, h, x, y;
    (void)camId;
    (void)param;
    if (sCard.text[0] == '\0' || a <= 0.0f) {
        return;
    }
    getScreenPoint(&at, &screen);
    if (portViewMirrored()) {
        screen.x = -screen.x;
    }
    scale = 0.6f * portUiReadScale();
    w = portUiTextWidth(sCard.text, scale);
    wHead = portUiTextWidth(head, scale * 0.85f);
    w = (w > wHead ? w : wHead) + 24.0f;
    if (w > 320.0f) {
        w = 320.0f;
    }
    h = 24.0f * scale * (float)(portUiTextLines(scale, w - 24.0f, sCard.text) + 1) + 18.0f;
    x = screen.x - w * 0.5f;
    y = screen.y + h + 6.0f;
    if (x < -portUiSafeHalfWidth() + 8.0f) {
        x = -portUiSafeHalfWidth() + 8.0f;
    } else if (x + w > portUiSafeHalfWidth() - 8.0f) {
        x = portUiSafeHalfWidth() - 8.0f - w;
    }
    {
        /* (kept to the foe's side: where the edge pushed it across Mario, it goes up over his head instead of
           over his face) */
        Vec feet = sCard.marioFeet, top = sCard.marioHead, sf, st;
        getScreenPoint(&feet, &sf);
        getScreenPoint(&top, &st);
        if (portViewMirrored()) {
            sf.x = -sf.x;
            st.x = -st.x;
        }
        if (sf.x + 24.0f > x && sf.x - 24.0f < x + w && y - h < st.y + 6.0f && y > sf.y) {
            y = st.y + 6.0f + h;
        }
    }
    if (y > portUiSafeTop() - 8.0f) {
        y = portUiSafeTop() - 8.0f;
    }
    sCardRect[0] = x;
    sCardRect[1] = y - h;
    sCardRect[2] = x + w;
    sCardRect[3] = y;
    portUiWindowKind(PORT_UI_WIN_HUD, x, y, w, h, PORT_UI_WHITE, a);
    portUiText(x + 12.0f, y - 8.0f, scale * 0.85f, portUiFade(PORT_UI_DIM, a), PORT_UI_LEFT, w - 24.0f, head);
    portUiText(x + 12.0f, y - 8.0f - 24.0f * scale * 0.85f, scale, portUiFade(PORT_UI_INK, a), PORT_UI_LEFT,
               w - 24.0f, sCard.text);
}

void portFightPreviewFrame(void) {
    NpcWork* wp;
    MarioWork* mario;
    int i, best = -1;
    float bestD = REACH * REACH;
    char text[256];
    /* tests: $TTYD_FIGHT_PREVIEW_TEST=1: once calm, Mario is put a few steps from the room's nearest foe (any
       distance), so a row needs no walk to it */
    static int sTest = -1;
    if (sTest < 0) {
        const char* e = getenv("TTYD_FIGHT_PREVIEW_TEST");
        sTest = e != NULL && atoi(e) > 0;
    }
    if (sTest) {
        bestD = 1.0e12f;
    }
    const int calm = previewOn() && gp != NULL && !gp->inBattle && seqGetSeq() == SEQ_GAME &&
                     marioCtrlOffChk() == 0 && marioKeyOffChk() == 0 && !portSpeechWindowUp();
    if (calm && (wp = npcGetWorkPtr()) != NULL && wp->entries != NULL && (mario = marioGetPtr()) != NULL) {
        for (i = 0; i < wp->total; i++) {
            NpcEntry* n = &wp->entries[i];
            float dx, dz, d;
            if ((n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_HAS_BATTLE_INFO)) !=
                    (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_HAS_BATTLE_INFO) ||
                (n->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_NO_DISPLAY)) || n->battleInfo.groupSetup == NULL ||
                n->talkEvt != NULL) {
                /* (one Mario talks to is no foe: Keelhaul Key's camp folk carry the room's battle info, and the
                   card named "Ember x3" over the shop's clerk, playtest 12-05) */
                continue;
            }
            dx = n->position.x - mario->position.x;
            dz = n->position.z - mario->position.z;
            d = dx * dx + dz * dz;
            if (d < bestD && fabsf(n->position.y - mario->position.y) < 120.0f) {
                bestD = d;
                best = i;
            }
        }
    }
    if (gp != NULL && !gp->inBattle && seqGetSeq() == SEQ_GAME) {
        /* (tests: what the preview sees of the room, a line each time it changes) */
        static char sLast[320];
        char now[320];
        char first[112] = "none";
        int used = 0, active = 0, info = 0, group = 0, enemy = 0, n;
        NpcWork* w = npcGetWorkPtr();
        if (w != NULL && w->entries != NULL) {
            for (n = 0; n < w->total; n++) {
                const unsigned f = w->entries[n].flags;
                if ((f & NPC_FLAG_USED) && (f & NPC_FLAG_HAS_BATTLE_INFO) && strcmp(first, "none") == 0) {
                    snprintf(first, sizeof(first), "%s flags %08x%s", w->entries[n].description, f,
                             w->entries[n].position.y < -500.0f ? " (parked under the floor)" : "");
                }
                used += (f & NPC_FLAG_USED) != 0;
                active += (f & NPC_FLAG_USED) && (f & NPC_FLAG_ACTIVE);
                enemy += (f & NPC_FLAG_USED) && (f & NPC_FLAG_ENEMY);
                info += (f & NPC_FLAG_USED) && (f & NPC_FLAG_HAS_BATTLE_INFO);
                group += (f & NPC_FLAG_USED) && w->entries[n].battleInfo.groupSetup != NULL;
            }
        }
        snprintf(now, sizeof(now),
                 "on %d, ctrl off %d, keys off %d, speech %d; npcs %d, active %d, enemy flag %d, battle info %d, "
                 "group %d; nearest %d; first foe %s",
                 previewOn(), (int)marioCtrlOffChk(), (int)marioKeyOffChk(), portSpeechWindowUp(), used, active,
                 enemy, info, group, best, first);
        if (strcmp(now, sLast) != 0) {
            snprintf(sLast, sizeof(sLast), "%s", now);
            printf("[fight preview] room: %s\n", now);
            fflush(stdout);
        }
    }
    if (sTest && calm && best >= 0) {
        NpcEntry* n = &wp->entries[best];
        sTest = 0;
        mario->position.x = n->position.x + 110.0f;
        mario->position.y = n->position.y;
        mario->position.z = n->position.z;
        printf("[fight preview] test: Mario put by %s\n", n->description);
        fflush(stdout);
        return;
    }
    /* beside the kit's notices: a top notice (a costume found, a Things to try line) and the card over the foe stand
       in different places and share the screen; only one over the card's own place (as last drawn) makes it wait,
       and it comes once that has gone (a whole-screen wait starved it: costume notices outlasted the approach) */
    const int waiting = sCardRect[2] > sCardRect[0] &&
                        portUiNoticeCovers(sCardRect[0], sCardRect[1], sCardRect[2], sCardRect[3], NULL);
    if (waiting && sCard.age > 0) {
        sCard.age--;
    }
    if (best >= 0 && !waiting && groupWords(wp->entries[best].battleInfo.groupSetup, text, sizeof(text))) {
        NpcEntry* n = &wp->entries[best];
        if (best != sCard.npc || strcmp(text, sCard.text) != 0) {
            sCard.npc = best;
            snprintf(sCard.text, sizeof(sCard.text), "%s", text);
            if (sCard.leaving) {
                sCard.age = 0;
            }
            printf("[fight preview] %s: %s\n", n->description, text);
            fflush(stdout);
            portDiscoverUsed("fight_preview");
            if (strcmp(sCard.said, text) != 0) {
                char line[300];
                snprintf(sCard.said, sizeof(sCard.said), "%s", text);
                snprintf(line, sizeof(line), "%s: %s", portTrGame("In this fight"), text);
                portSpeechMenu(line);
            }
        }
        sCard.leaving = 0;
        sCard.at = n->position;
        sCard.at.y += (n->height > 10.0f ? n->height : 30.0f) + 12.0f;
        sCard.marioFeet = mario->position;
        sCard.marioHead = mario->position;
        sCard.marioHead.y += 48.0f;
        if (sCard.age < FADE) {
            sCard.age++;
        }
    } else if (!waiting) {
        sCard.leaving = 1;
        sCard.npc = -1;
        if (sCard.age > 0) {
            sCard.age--;
        }
        if (best < 0) {
            sCard.said[0] = '\0';
        }
    }
    if (sCard.age > 0 && calm) {
        dispEntry(CAMERA_2D, 512.0f, 1, cardDisp, NULL);
    }
}
