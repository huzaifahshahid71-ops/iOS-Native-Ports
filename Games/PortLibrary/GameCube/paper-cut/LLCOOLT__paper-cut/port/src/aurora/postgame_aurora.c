/* The post-game places' and modes' game side (port/include/port/postgame.h):
 * their maps added to the host's (before the mods are read, from
 * modes_aurora.c's portModesRegisterMaps) and one hook on marioStMain for
 * their frames. Nothing happens in them until one is started or turned on. */
#include "port/postgame.h"
#include "port/postgame_extra.h"
#include "port/achievements.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "port/screening.h"

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static void frameHook(void) {
    portTrophyRoomFrame();
    portTrophyShelfFrame(); /* the trophy shelf in Mario's house (Lab trophy_shelf) */
    portTowerFrame();
    portAchievementsModesFrame(); /* the modes' achievements (achievements_modes_aurora.c) */
}

void portPostgameInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portTrophyRoomRegisterMap();
    portScreeningRoomInit(); /* (the screening room off the trophy room: port/screening.h) */
    portTowerRegisterMaps();
    portDailyShopInit();
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portPostgameExtraInit(); /* Whacka, exhibitions, the Gallery and the rest (postgame_extra.h) */
}
