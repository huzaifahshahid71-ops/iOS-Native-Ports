/* Side jobs on the headless build (port/include/port/side_jobs.h): they are Aurora-only (port/src/aurora/
 * side_jobs_aurora.c and the jobs' files), so the game's scripts that call in (gor_03.c, tik_00.c, gor_01.c) find
 * these, which return at once (LW(13) 0: the game's own talk goes on), and a Parlor result records nothing. */
#include "evt/evt_cmd.h"
#include "port/side_jobs.h"
#include "port/b2_adventure.h"

void portParlorLeagueResult(int game, int score, int max) {
    (void)game;
    (void)score;
    (void)max;
}

EVT_BEGIN(portParlorLeagueBoard)
    RETURN
EVT_END()

EVT_BEGIN(portMerluvleeReadings)
    SET_VALUE(LW(13), 0)
    RETURN
EVT_END()

EVT_BEGIN(portZessOrders)
    SET_VALUE(LW(13), 0)
    RETURN
EVT_END()

/* the weekly treasure map's shop talk hook (port/include/port/b2_adventure.h; Aurora-only): the shop's talk goes on */
EVT_BEGIN(portTreasureMapShopTalk)
    SET_VALUE(LW(0), 0)
    RETURN
EVT_END()
