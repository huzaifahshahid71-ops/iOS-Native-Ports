/* Dusk rides on the Excess Express ("pg_express_dusk"; Modes > After the story, off by default,
 * Experimental; GitHub #95).
 *
 * In chapter 6 the train is walked at three times of day, each car a map of its own per part: rsh_0N_a
 * (morning), _b (dusk, the evening light) and _c (night, the lamps lit). After the chapter (rels/rsh/src/rsh.c's
 * _prolog: the "nidome" second-visit scripts from STORY_STG6_54_WELCOME_BACK) a ride from Rogueport (gor_04's
 * evt_train) or Poshley Heights (pik_00's) boards rsh_02_a at "nidome_start", the morning; sleeping on it goes
 * past the train (hom_11) to rsh_02_b at "nidome", which pulls in to Riverside Station at once
 * (rsh_02_b_init_evt_nidome); leaving Riverside is the night (rsh_02_c), and the last sleep the morning again
 * (hom_12, rsh_02_a "nidome"). So the dusk cars are only ever seen standing at Riverside.
 *
 * With the setting on, once chapter 6 is over and Mario is back in Rogueport (STORY_STG6_57_A_MAIL_FROM_PEACH:
 * the story's own ride home stays as it was), a ride starts at dusk: the boarding's map change to rsh_02_a
 * "nidome_start" goes to rsh_02_b instead. The cars' doors keep the part (each _b car's doors lead to the
 * other _b cars, and every car's second-visit init marks GSWF_RSH_REVISIT_VARIANT_B, which rsh_05 and rsh_08
 * read), the dusk music plays (BGM_STG6_RSH3, rsh_02_init_evt_nidome), and a sleep goes on as from the morning
 * car (hom_11, then Riverside Station: evt_nidome_bed), so the rest of the trip is the game's. The rsh_02
 * script pieces for a moving dusk car (its entrance, its music, its bed) are the game's own scripts' under
 * TARGET_PC, there whether or not the setting is on, so a file saved on a dusk ride plays on with it off.
 *
 * Not online (a shared world: the host's rides) or in a replay. */
#include <stdio.h>
#include <string.h>

#include "port/express_dusk.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"

int portExpressDuskOn(void) {
    int* v = portSettingsDeclare("pg_express_dusk", 0, 0, 1);
    return v != NULL && *v != 0 && !portStateSyncOn() && !portReplayActive();
}

void portExpressDuskMapChange(char* map, const char* bero) {
    if (map == NULL || bero == NULL || strcmp(map, "rsh_02_a") != 0 || strcmp(bero, "nidome_start") != 0) {
        return;
    }
    if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG6_57_A_MAIL_FROM_PEACH || !portExpressDuskOn()) {
        return;
    }
    strcpy(map, "rsh_02_b");
    printf("[express] dusk ride: rsh_02_a -> rsh_02_b (story %d, %s)\n", (int)swByteGet(GSW_STORY_PROGRESS),
           swGet(GSWF_TRAIN_RETURN_TRIP) ? "from Poshley Heights" : "from Rogueport");
    fflush(stdout);
}
