/* Grodus's reply (port/include/port/grodus_reply.h): the original game's English choice before the Grodus fight
 * answered with the other option's reply; each choice gets its own. */
#include "port/grodus_reply.h"

#include <stdio.h>
#include <string.h>

#include "port/settings.h"
#include "driver/msgdrv.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"

/* the stock English choice (US and the European release's English): "Attack!" first, the order the script's replies
 * don't follow */
static const char kEnglishChoice[] = "<select 0 -1 0 80>\nAttack!\nDon't attack.";

static int* sOn; /* the switch (grodus_reply_fix) */

int portEvtGrodusReply(struct EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    if (sOn == NULL) {
        sOn = portSettingsDeclare(PORT_GRODUS_REPLY_KEY, 1, 0, 1);
    }
    const int picked = evtGetValue(event, event->args[0]);
    const char* text = portMsgHas("stg8_las_82_yesno") ? msgSearch("stg8_las_82_yesno") : NULL;
    const int english = text != NULL && strcmp(text, kEnglishChoice) == 0;
    const int swap = *sOn != 0 && english && (picked == 0 || picked == 1);
    printf("[grodus-reply] picked %d, switch %d, English choice %d: reply stg8_las_%s\n", picked, *sOn, english,
           (swap ? 1 - picked : picked) == 0 ? "83" : "84");
    fflush(stdout);
    if (swap) {
        evtSetValue(event, event->args[0], 1 - picked);
    }
    return EVT_RETURN_DONE;
}
