#ifndef PORT_REMAKE_TOGGLE_H
#define PORT_REMAKE_TOGGLE_H

/* Remake look, live (Experimental, with the remake looks it switches): one input flips the picture between the
 * Switch remake's look and the GameCube's while the game runs, and back, for showing the remake off and for
 * side-by-side checks. The parts: Remake models (and the remake's effects, which follow them), Remake maps (its
 * rooms, battle stages, lighting and post look), the remake's 2D art (Remake icons, Remake menus and windows) and
 * its soundtrack ("remake_music": the game's own music at once, port/music.h portMusicFollowSettings, and back
 * the same way).
 *
 * It is a run-only override: the GameCube look holds every part off without touching a setting, and flipping back
 * shows the player's own choices again. settings.txt never changes, nothing is synced online (each player sees
 * their own), and replays, save states and play are the same either way: collision, NPCs, items and scripts are
 * always the GameCube game's.
 *
 * Instant: the remake room, stage and models stay loaded while the GameCube look holds (remake_3d.cpp loads by the
 * chosen settings, draws by the held ones), so a flip shows on the next frame; the 2D sets are registered again
 * (a short reload of their pictures, never the room). A flip asked during a room change, a battle's start or end,
 * or the title waits there and is done the first frame after.
 *
 * The ways in: the "Remake look" binding (Controls > Bindings: no key or button by default), the Start menu's
 * Settings front page button (A, a click or a tap), each shown only while the toggle is available: a remake folder
 * linked and one of its look parts chosen on. A short notice says which look is now shown.
 *
 * Tests: $TTYD_REMAKE_LOOK_HELD=1 starts held (the GameCube look); the input script's "key NAME" reaches the
 * binding as a key would. Each flip logs "[remake look] remake|gamecube (frame N, seq S, map M)", a wait logs
 * "[remake look] waiting: <why>" once. */

#ifdef __cplusplus
extern "C" {
#endif

/* 1: the GameCube look is held now (every remake look part draws as off): by the toggle, or the whole time
 * Console-accurate mode is on (port/include/port/toggles.h), which changes no setting either: the
 * remake rows are locked meanwhile (console_accurate.cpp) and the player's choices show again when it is off. Every
 * remake part reads this, a part added later (the remake's sound effects, its movies) too. */
int portRemakeLookHeld(void);
/* 1: the toggle can be used: a remake folder linked and a look part chosen on (checked about once a second) */
int portRemakeLookAvailable(void);
/* a flip asked (the binding, the Start menu): done at the first safe frame; 1 if taken (the toggle available) */
int portRemakeLookRequest(void);
/* 1: a quiet frame for the 2D sets to be registered or let go while the game runs (remake_art_auto.cpp): the
 * logos (nothing of the sets on screen yet), the title, or a room running with no room change asked and no menu up */
int portRemakeLookQuietFrame(void);
/* trace_pc.c, each game frame: a waiting flip done, the notice posted */
void portRemakeLookFrame(void);

/* The settings side (port/settings/features/remake_toggle.cpp, Aurora): which parts are chosen now (bits: 1 models,
 * 2 maps, 4 the 2D sets, 8 the remake soundtrack) and the 2D sets registered again after a flip. Set at start;
 * without them (headless) the toggle is never available. */
typedef struct PortRemakeLookHooks {
    int (*parts)(void);
    void (*applied)(int held);
} PortRemakeLookHooks;
void portRemakeLookSetHooks(const PortRemakeLookHooks* hooks);

#ifdef __cplusplus
}
#endif

#endif
