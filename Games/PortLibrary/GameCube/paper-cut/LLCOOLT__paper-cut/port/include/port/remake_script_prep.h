#ifndef PORT_REMAKE_SCRIPT_PREP_H
#define PORT_REMAKE_SCRIPT_PREP_H
/* The one thread that reads the remake's room scripts (port/remake_script.h is single-threaded): it runs
 * rtScriptSetup(NULL, <user folder>) + rtScriptLoadAll() (cached in the user folder: ~1 s; ~5.6 s the first time on a
 * desktop), then the readers' hooks, each under the script lock. Every other use of rt* (rtScriptRoom,
 * rtScriptCamShots, ...) goes between portRemakeScriptLock/Unlock, and holds the lock while it reads the returned
 * pointers (valid only until the next Setup/Reset). Nobody else calls rtScriptSetup or rtScriptReset: a folder change
 * or remake mode turning off goes through portRemakeScriptRestart, which reruns them on this thread.
 * Never block a frame on it: check portRemakeScriptReady and keep the GameCube behaviour until it is 1. */
#ifdef __cplusplus
extern "C" {
#endif

/* starts the thread once the player's remake files are the supported release (rtRemakeVersion); cheap to call every
 * frame. 1 started (now or before), 0 not (no supported remake files yet) */
int portRemakeScriptPrepStart(void);
/* 1 the rows are read and the hooks added before that have run (a later hook runs soon after, on the thread);
 * 0 not yet (or not started); -1 the files can't be read */
int portRemakeScriptReady(void);
/* blocks until portRemakeScriptReady() != 0 (starting the thread when it can): the row count, or -1. Tools and tests
 * only, never on a frame */
int portRemakeScriptWait(void);
/* a room load's wait: up to ms for a load under way (none under way: at once); portRemakeScriptReady's value then */
int portRemakeScriptWaitMs(int ms);
/* the remake folder to read the scripts from (the models' tree: remake_3d's root, which honours $TTYD_REMAKE_ROOT;
 * "" or NULL: the remake music folder's); taken by the next load. Call before portRemakeScriptPrepStart, and only
 * with a folder already found to be the supported release (remake_3d's root() checks it): PrepStart then trusts it */
void portRemakeScriptSetRoot(const char* root);
/* Lock blocks while a load runs (seconds on the first boot): frame code uses portRemakeScriptReady() == 1 and
 * TryLock, and skips the frame's script work when TryLock returns 0 */
int portRemakeScriptTryLock(void);
/* TryLock again for up to ms (a one-off read at a load, never every frame): 1 taken, 0 not */
int portRemakeScriptTryLockMs(int ms);
void portRemakeScriptLock(void);
void portRemakeScriptUnlock(void);
/* for a long reader off the main thread, holding the lock, between its steps: when a TryLock came back 0 since the
 * lock was taken, it lets go for a moment (up to 50 ms) so that one gets it, then takes it again (blocking). The
 * reader's returned pointers are not valid across it */
void portRemakeScriptYield(void);
/* a reader's step run on the prep thread, under the lock, after every (re)load (and at once on that thread when the
 * rows are already read); one hook is added once however often this is called. A hook calls rt* directly and never
 * portRemakeScriptLock/TryLock/Wait/WaitMs/Restart (the lock is not recursive) */
typedef void (*PortRemakeScriptHook)(void);
void portRemakeScriptAddHook(PortRemakeScriptHook hook);
/* the remake folder changed or remake mode went off: Reset, then (when files are there) Setup + LoadAll + the hooks
 * again, on the prep thread; Ready reads 0 until then */
void portRemakeScriptRestart(void);

#ifdef __cplusplus
}
#endif
#endif
