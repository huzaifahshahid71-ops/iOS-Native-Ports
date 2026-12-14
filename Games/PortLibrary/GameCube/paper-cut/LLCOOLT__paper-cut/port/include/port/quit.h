#ifndef PORT_QUIT_H
#define PORT_QUIT_H

/* Quitting on purpose (Aurora backend, port/src/aurora/quit_aurora.c): the window's close (its X, Alt+F4, the
 * system's SDL_EVENT_QUIT: logging off, Steam's Exit game, a Linux SIGTERM), the launcher's Quit and the Start
 * menu's Quit tab all end the game the same clean way, and never as a failed start or a crash.
 *
 * A player closed Paper Cut with Alt+F4 and found "an error", and the next start on another graphics API: what
 * the next start reads about this one (the flight record, the memory record, gpu_start.txt's graphics API
 * "starting", mods' first-start check) was only written as the process ended (atexit), after Aurora's teardown,
 * which can fault or hang in the graphics driver. A fault there ends the process at once (no atexit), a hang left
 * the window "not responding" for the player to end. So now, first thing:
 *  - portQuitMark: those records say "a clean exit" at once (the flight record synced to storage), a graphics
 *    API still starting is not passed over next time (only a crash or a hang inside the driver is), and mods'
 *    start counts as a good one;
 *  - portQuitNow: that, then what the game keeps (quick resume, the settings, online play left, the second
 *    screen), then Aurora's teardown with a watchdog: should it not end within a few seconds, the process ends
 *    there with status 0.
 *
 * Tests: $TTYD_QUIT_AT=<frame> asks to quit as the window's close does (SDL_EVENT_QUIT) at that frame begun (1:
 * before the first one is drawn, while the graphics API still starts); $TTYD_QUIT_TEARDOWN_HANG=1 makes the
 * teardown hang (the watchdog's end). */

#ifdef __cplusplus
extern "C" {
#endif

/* the records above say this run ended cleanly (why: "the window closed", ...); once */
void portQuitMark(const char* why);
/* Windows: Paper Cut.exe's "a clean quit" event ($TTYD_QUIT_EVENT, port/windows/papercut_start.c) set (1: this run
 * quits on purpose, so Paper Cut.exe ends with status 0 whatever the teardown's own status is: a launcher such as
 * RecompLauncher reads any other status as a crash) or cleared (0: a handover to another program, whose own end
 * decides). portQuitMark sets it. Elsewhere nothing. */
void portQuitEventSet(int on);
/* everything above, then the end (status 0); vi_aurora.c's AURORA_EXIT */
void portQuitNow(const char* why);
/* the Start menu's Quit (pause_quit_aurora.c): as the window's close once the memory card is idle (a save
 * under way finishes first); 0 refused (why in English: a replay's playback) */
int portQuitRequest(const char** why);
/* a request waiting for the card */
int portQuitBusy(void);
/* each frame begun (vi_aurora.c's portAuroraBeginFrame): a request whose card is idle, $TTYD_QUIT_AT */
void portQuitFrame(void);
/* "Preparing graphics" under way (1) or over (0): its frames are not counted toward $TTYD_QUIT_AT */
void portQuitFramesPause(int on);

#ifdef __cplusplus
}
#endif

#endif
