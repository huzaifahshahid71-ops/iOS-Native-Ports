/* A heads-up before a one-time Tattle is missed (port/include/port/heads_up.h). */
#include "port/heads_up.h"
#include "port/dark_boo.h"
#include "port/labs.h"
#include "port/discover.h"
#include "port/field_study.h"
#include "port/game_tables.h"
#include "port/glitz_career.h"
#include "port/mode_leave.h"
#include "port/postgame_extra.h"
#include "port/raid.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

#define HU_WAIT 75  /* into the battle: its first turn's menu up */
#define SHOW_FRAMES 330 /* about five seconds and a half */

int portHeadsUpOn(void) {
    const int* v = portSettingsFind("missable_headsup");
    /* (its Experimental tag too: $TTYD_LABS=none turns it off) */
    return portLabOn("missable_headsup") && (v == NULL || *v != 0);
}

int portTattleLogHas(int unit) {
    return unit > 0 && unit < UNIT_MAX && swGet(unit + GSWF_TATTLE_BASE) != 0;
}

/* the unit's Tattle Log entry (its text's tag; units that share an entry share it: the Glitz Pit's Goombas are
   the Goomba's), or NULL */
static const char* logTag(int unit) {
    const TattleEntry* t = unit > 0 && unit < UNIT_MAX ? battleGetUnitMonosiriPtr(unit) : NULL;
    return t != NULL && t->tattleLogTag != NULL && t->tattleLogTag[0] != '\0' ? t->tattleLogTag : NULL;
}

/* the unit's entry: in the log already (any unit of it Tattled), and met only once (every unit of it one-time) */
static void entryOf(int unit, int* inLog, int* oneTime) {
    const char* tag = logTag(unit);
    int u;
    *inLog = 0;
    *oneTime = 1;
    for (u = 1; u < UNIT_MAX; u++) {
        const char* t = u == unit ? tag : logTag(u);
        if (t != NULL && strcmp(t, tag) == 0) {
            *inLog |= portTattleLogHas(u);
            *oneTime &= portEnemyOneTime(u) != 0;
        }
    }
}

static int goombella(void) {
    const PouchData* p = pouchGetPtr();
    return p != NULL && (p->partyData[PARTNER_GOOMBELLA].flags & POUCH_PARTY_FLAG_JOINED) != 0;
}

/* the fight can be had again: a mode's (the Start menu's Leave rows), a raid's (the week's boss, fought as often as
   liked), a Glitz Pit career's or an exhibition's (the Glitz Pit's own rematches). "You may never meet a foe here
   again" is not so there */
static int repeatable(void) {
    return portModeLeaveName() != NULL || portRaidActive() || portGlitzCareerActive() ||
           portExhibitionRunning() != NULL;
}

static int sFrames, sShown;
static char sText[400];

/* the battle's foes the Tattle Log will never get another go at: how many */
static int missable(BattleWork* wp) {
    int i, j, n = 0;
    int seen[BATTLE_UNIT_MAX];
    int seenCount = 0;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        int kind, dup = 0;
        if (u == NULL || u->alliance != 1) {
            continue;
        }
        kind = (int)u->currentKind;
        for (j = 0; j < seenCount; j++) {
            dup |= seen[j] == kind;
        }
        if (dup || logTag(kind) == NULL) {
            continue;
        }
        {
            int inLog, oneTime;
            entryOf(kind, &inLog, &oneTime);
            if (inLog || !oneTime) {
                continue;
            }
        }
        seen[seenCount++] = kind;
        printf("[headsup] one-time foe not in the Tattle Log: unit %d\n", kind);
        n++;
    }
    return n;
}

void portHeadsUpFrame(void) {
    BattleWork* wp = _battleWorkPointer;
    static int sTold;
    if (!sTold && gp != NULL && !gp->inBattle && portHeadsUpOn() && goombella()) {
        sTold = 1;
        portDiscoverReady("missable_headsup");
    }
    if (gp == NULL || !gp->inBattle || wp == NULL) {
        sFrames = 0;
        sShown = 0;
        return;
    }
    sFrames++;
    if (sFrames == HU_WAIT) {
        if (portHeadsUpOn() && !portReplayActive() && !portStateSyncOn() && !repeatable() &&
            !portFieldStudyActive() && !portDarkBooFighting() && goombella() && missable(wp) > 0) {
            snprintf(sText, sizeof(sText), "%s\n%s", portTrGame("Heads-up!"),
                     portTrGame("You may never meet a foe here again. Tattle it while you can!"));
            sShown = SHOW_FRAMES;
            portDiscoverUsed("missable_headsup");
            printf("[headsup] card shown\n");
        }
        fflush(stdout);
    }
    if (sShown > 0) {
        portUiPostNotice("tattle-headsup", PORT_UI_AT_TOP,
                         PORT_UI_TITLED | (sShown == SHOW_FRAMES ? PORT_UI_SOUND : 0), sText);
        sShown--;
    }
}
