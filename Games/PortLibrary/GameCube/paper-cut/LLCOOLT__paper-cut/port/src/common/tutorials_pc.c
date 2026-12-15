/* Skip the tutorials (port/include/port/tutorials.h). */
#include <stdio.h>
#include "port/tutorials.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mariost.h"

int portTutorialsSkipped(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("skip_tutorials", 0, 0, 1);
    }
    return sOn != NULL && *sOn != 0 && !portStateSyncOn() && !portReplayActive();
}

int portTutorialsSkip(const char* what) {
    const int skip = portTutorialsSkipped();
    if (skip && what != NULL) {
        printf("[tutorials] %s left out (map '%s')\n", what, gp != NULL ? gp->currentMapName : "");
        fflush(stdout);
    }
    return skip;
}

int portEvtTutorialSkip(struct EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], portTutorialsSkip("a lesson"));
    return EVT_RETURN_DONE;
}
