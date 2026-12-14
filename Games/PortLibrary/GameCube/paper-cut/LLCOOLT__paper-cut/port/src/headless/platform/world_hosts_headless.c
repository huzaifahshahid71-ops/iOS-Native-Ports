/* The game's own hosts' offers on the headless build (port/include/port/world_entrances.h): Modes in the world
 * (port/src/aurora/world_entrances_aurora.c) and the modes it opens are Aurora-only, so no host ever offers there;
 * the game's talk (gor_02.c, gor_irai.c) runs these at its end and they return at once, the game's talk all
 * there is. */
#include "evt/evt_cmd.h"
#include "port/world_entrances.h"

EVT_BEGIN(portWorldHostStallSeller)
    RETURN
EVT_END()

EVT_BEGIN(portWorldHostGlitzFan)
    RETURN
EVT_END()

EVT_BEGIN(portWorldHostMerlon)
    RETURN
EVT_END()

EVT_BEGIN(portWorldHostFrankly)
    RETURN
EVT_END()

EVT_BEGIN(portWorldHostClerk)
    RETURN
EVT_END()

EVT_BEGIN(portWorldHostQuiz)
    RETURN
EVT_END()
