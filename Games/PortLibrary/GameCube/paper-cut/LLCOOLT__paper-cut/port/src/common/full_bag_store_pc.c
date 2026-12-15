/* Send it to storage (port/include/port/full_bag_store.h): the full bag's item left behind put in storage. */
#include "port/full_bag_store.h"
#include "port/discover.h"
#include "port/rules.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/tr.h"
#include "mario/mario_pouch.h"
#include "pmario_sound.h"
#include <stdio.h>

static int on(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("full_bag_store", 0, 0, 1);
    }
    return *sOn != 0;
}

int portFullBagStore(int itemId) {
    const int room = pouchGetEmptyKeepItemCnt() > 0;
    if (pouchGetPtr() == NULL || itemId < ITEM_MIN || itemId >= ITEM_MAX) {
        return 0; /* (a badge's or a key item's list: nowhere to store it) */
    }
    portRuleTrace("full_bag_store", on(), "a full bag, item %d to leave: %s", itemId,
                  !on() ? "the game's throw-away" : room ? "sent to storage" : "storage full: thrown away");
    if (!on() || !room || !pouchAddKeepItem((s16)itemId)) {
        return 0;
    }
    portSaveStateNotice(portTr("Your bag is full: the item was sent to storage."));
    psndSFXOn("SFX_SYS_MENU_DECIDE1");
    portDiscoverUsed("full_bag_store");
    printf("[qol] full bag: item %d sent to storage\n", itemId);
    fflush(stdout);
    return 1;
}
