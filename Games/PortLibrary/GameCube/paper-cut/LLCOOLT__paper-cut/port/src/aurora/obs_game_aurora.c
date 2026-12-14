/* The OBS overlay's run stats (port/include/port/obs_overlay.h): read from the game, never changed. */
#include "port/obs_overlay.h"
#include "port/area_maps.h"
#include "port/practice_tools.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include <stdio.h>
#include <string.h>

void portObsRun(PortObsRun* out) {
    const PouchData* pouch;
    memset(out, 0, sizeof(*out));
    if (!portPracticeInGame()) {
        return;
    }
    pouch = pouchGetPtr();
    out->in = 1;
    out->battle = gp->inBattle ? 1 : 0;
    snprintf(out->map, sizeof(out->map), "%.15s", gp->currentMapName);
    {
        const char* area = portAreaName(out->map);
        snprintf(out->area, sizeof(out->area), "%s", area != NULL ? area : "");
    }
    out->story = (int)swStoryPeek(); /* (no side effects: read from the page's thread) */
    out->coins = portPracticeStat(PORT_STAT_COINS);
    out->hp = portPracticeStat(PORT_STAT_HP);
    out->fp = portPracticeStat(PORT_STAT_FP);
    out->maxHp = pouch->maximumHP;
    out->maxFp = pouch->maximumFP;
    out->level = portPracticeStat(PORT_STAT_LEVEL);
    out->starPoints = portPracticeStat(PORT_STAT_STAR_POINTS);
    out->starPieces = portPracticeStat(PORT_STAT_STAR_PIECES);
    out->shines = portPracticeStat(PORT_STAT_SHINE_SPRITES);
    {
        const PartyEntry* party = partyGetPtr(marioGetPartyId());
        out->partner = party != NULL ? (int)party->currentMemberId : 0;
    }
}
