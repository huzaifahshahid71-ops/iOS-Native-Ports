/* Try changes (port/include/port/try_changes.h): a change to how the game looks or sounds, made in the Start menu
 * or on the settings page over the game, is played with for a few seconds once the menu closes, then one card asks
 * Keep or Undo (port/include/port/ask_card.h). */
#include "port/try_changes.h"
#include "port/ask_card.h"
#include "port/discover.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/ui_kit.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int portSettingsPageIsOpen(void); /* port/settings/settings_ui.cpp */

#define MAX_SNAP 512
#define PLAY_FRAMES (5 * 60) /* the change played with this long before the card (then a quiet moment) */

typedef struct Snap {
    int* value;
    int was;
    const char* label; /* English */
} Snap;

static Snap sSnap[MAX_SNAP]; /* the values as the menu opened */
static int sSnapN, sSnapped;
static Snap sAsk[MAX_SNAP]; /* what the card asks about */
static int sAskN, sPending, sAsking;
static int sMenuWas;
static int* sOn;

/* the tabs whose changes show at once in play: how it looks and sounds */
static int previewable(const PortSettingsControl* c) {
    PortSettingsPlaceInfo p;
    if (c->value == NULL || c->label == NULL || (c->flags & PORT_SETTING_NEXT_START) || c->value == sOn) {
        return 0; /* (one used at start can't be tried now: its row says "next start") */
    }
    if (!portSettingsPlaceByLabel(c->tab, c->label, &p)) { /* (by its label: c->tab may be its shown tab already) */
        return 0;
    }
    return p.tab != NULL &&
           (strcmp(p.tab, "Display") == 0 || strcmp(p.tab, "Graphics") == 0 || strcmp(p.tab, "Audio") == 0);
}

static void snapshot(void) {
    static PortSettingsControl all[1024];
    const int n = portSettingsControls(all, 1024);
    int i;
    sSnapN = 0;
    for (i = 0; i < n && sSnapN < MAX_SNAP; i++) {
        int k, seen = 0;
        if (!previewable(&all[i])) {
            continue;
        }
        for (k = 0; k < sSnapN && !seen; k++) {
            seen = sSnap[k].value == all[i].value;
        }
        if (!seen) {
            sSnap[sSnapN].value = all[i].value;
            sSnap[sSnapN].was = *all[i].value;
            sSnap[sSnapN].label = all[i].label;
            sSnapN++;
        }
    }
    sSnapped = 1;
}

static int diff(void) {
    int i;
    sAskN = 0;
    for (i = 0; i < sSnapN; i++) {
        if (*sSnap[i].value != sSnap[i].was) {
            sAsk[sAskN++] = sSnap[i];
        }
    }
    return sAskN;
}

static void answered(int answer) {
    int i;
    sAsking = 0;
    portDiscoverUsed("try_changes");
    if (answer == 1) { /* Undo */
        for (i = 0; i < sAskN; i++) {
            printf("[try] undone: %s back to %d\n", sAsk[i].label, sAsk[i].was);
            *sAsk[i].value = sAsk[i].was;
        }
        portSettingsApply();
        portSettingsSave();
    } else if (answer == 2) { /* Don't ask again */
        if (sOn != NULL) {
            *sOn = 0;
            portSettingsSave();
        }
        printf("[try] kept, and Try changes off\n");
    } else {
        printf("[try] kept (%d)\n", answer);
    }
    fflush(stdout);
    sAskN = 0;
}

static void ask(void) {
    static PortAskCard card;
    const char* text;
    card.id = "try_changes";
    card.title = "Try it";
    card.answers[0] = "Keep";
    card.answers[1] = "Undo";
    card.answers[2] = "Don't ask again";
    card.count = 3;
    card.back = 0; /* (B: kept, as it was chosen) */
    card.first = 0;
    card.waitFrames = 2 * 60 * 60;
    card.done = answered;
    if (sAskN == 1) {
        text = portUiGameFormat("Keep the change to %s?", portUiGameText(sAsk[0].label));
    } else {
        text = portUiGameFormat("Keep these %d changes?", sAskN);
    }
    if (portAskCardOpen(&card, text)) {
        sAsking = 1;
        printf("[try] asking: %d change%s, first %s\n", sAskN, sAskN == 1 ? "" : "s", sAsk[0].label);
        fflush(stdout);
    }
}

int portTryChangesOffered(const int* value) {
    int i;
    if (value == NULL || !sSnapped || sOn == NULL || !*sOn || !portSettingsPageIsOpen() || gp == NULL) {
        return 0;
    }
    for (i = 0; i < sSnapN; i++) {
        if (sSnap[i].value == value) {
            return *value != sSnap[i].was;
        }
    }
    return 0;
}

void portTryChangesFrame(void) {
    int up;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("try_changes", 1, 0, 1);
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        sMenuWas = 0;
        sPending = 0;
        sSnapped = 0;
        return;
    }
    up = winCheck() || portSettingsPageIsOpen();
    if (up && !sMenuWas) {
        if (sPending) {
            sPending = 0; /* (back in a menu before the card: its changes are asked about with the next close) */
        } else if (!sAsking) {
            snapshot();
        }
    } else if (!up && sMenuWas && sSnapped && !sAsking) {
        if (*sOn && !portStateSyncOn() && !portReplayActive() && diff() > 0) {
            sPending = PLAY_FRAMES;
            printf("[try] %d change%s to try\n", sAskN, sAskN == 1 ? "" : "s");
            fflush(stdout);
        } else {
            sSnapped = 0;
        }
    }
    sMenuWas = up;
    if (sPending > 0 && --sPending == 0) {
        sSnapped = 0;
        if (diff() > 0 && portAskCardState() == 0) { /* (again: a change put back meanwhile isn't asked about) */
            ask();
        }
    }
}
