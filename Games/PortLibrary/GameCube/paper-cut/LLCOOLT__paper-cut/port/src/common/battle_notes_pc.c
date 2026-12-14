/* Battle notes' shared pieces (port/include/port/battle_notes.h): their Tactics entries' texts, the frame, and
 * Things to try's readiness. */
#include "port/battle_notes.h"
#include "port/discover.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <dolphin/vi.h>
#include <string.h>

const char* portCrowdNotesMsg(const char* tag); /* crowd_notes_pc.c */
const char* portBattleLogMsg(const char* tag);  /* battle_log_pc.c */
void portCrowdNotesFrame(void);

const char* portBattleNotesMsg(const char* tag) {
    const char* s;
    if (tag == NULL || strncmp(tag, "pc_btlaid_", 10) != 0) {
        return NULL;
    }
    s = portCrowdNotesMsg(tag);
    return s != NULL ? s : portBattleLogMsg(tag);
}

void portBattleNotesFrame(void) {
    static unsigned sAt;
    const unsigned now = VIGetRetraceCount();
    portCrowdNotesFrame();
    if (now - sAt < 120u || gp == NULL) {
        return;
    }
    sAt = now;
    /* Things to try: each once it can be seen at work */
    if (gp->inBattle && _battleWorkPointer != NULL) {
        const PouchData* pouch = pouchGetPtr();
        portDiscoverReady("battle_log");
        if (pouch != NULL && pouch->starPowersObtained != 0) {
            portDiscoverReady("stylish_cue"); /* (Stylish moves fill Star Power: once there is some) */
        }
        if (BattleAudienceBaseGetPtr() != NULL && BattleAudience_GetAudienceNum() > 0) {
            portDiscoverReady("audience_notes");
        }
    } else if (seqGetSeq() == SEQ_GAME) {
        const PouchData* pouch = pouchGetPtr();
        if (pouch != NULL && (pouch->partyData[PARTNER_GOOMBELLA].flags & POUCH_PARTY_FLAG_JOINED)) {
            portDiscoverReady("fight_preview"); /* (Goombella's Tattles fill the log it reads) */
        }
    }
}
