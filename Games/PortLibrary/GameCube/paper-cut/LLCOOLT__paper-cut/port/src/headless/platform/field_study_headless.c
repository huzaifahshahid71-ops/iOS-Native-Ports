/* Field studies on the headless build (port/include/port/field_study.h): they are Aurora-only, so Frankly never
 * offers one there; his talk (gor_02.c) runs this at its end and it returns at once. */
#include "evt/evt_cmd.h"
#include "port/field_study.h"

EVT_BEGIN(portFieldStudyFrankly)
    RETURN
EVT_END()

/* the Tattle Log's own flag for a unit (heads_up_aurora.c's, for guard_notes_pc.c on the headless build) */
#include "battle/battle_unit.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "port/heads_up.h"

int portTattleLogHas(int unit) {
    return unit > 0 && unit < UNIT_MAX && swGet(unit + GSWF_TATTLE_BASE) != 0;
}
