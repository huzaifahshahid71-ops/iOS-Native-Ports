#ifndef PORT_OBS_OVERLAY_H
#define PORT_OBS_OVERLAY_H

/* The OBS overlay (port/settings/features/obs_overlay.cpp, docs/OBS_OVERLAY.md): a small web server on this
 * computer (127.0.0.1 by default) serving a page for a streaming program's browser source, which polls
 * /state.json: the input display, the timer and its splits, the run's stats and the roguelike's run. Read
 * only: it changes nothing in the game. */

#ifdef __cplusplus
extern "C" {
#endif

/* The run's stats now, read from the game (port/src/aurora/obs_game_aurora.c; the page's thread reads them:
 * they are a frame's, never more). in: a game runs (the field, a battle). */
typedef struct PortObsRun {
    int in, battle;
    char map[16];
    char area[64]; /* UTF-8, "" when unknown */
    int story;     /* GSW 0 */
    int coins, hp, maxHp, fp, maxFp, level, starPoints, starPieces, shines;
    int partner;   /* PartyId out, 0 none */
} PortObsRun;
void portObsRun(PortObsRun* out);

#ifdef __cplusplus
}
#endif

#endif
