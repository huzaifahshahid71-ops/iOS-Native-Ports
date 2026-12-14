#ifndef PORT_BOOT_FAIL_H
#define PORT_BOOT_FAIL_H

/* When the game dies before its first frame (FIRST_HOUR_ASSESSMENT fix 10; #33, #45, #46, #108 and the Discord
 * reports: "it won't start" with nothing on screen). Aurora backend only; the headless one never starts it.
 *
 * From the start (portCrashBootBegin, main_aurora.c before portCrashInit) to the first frame drawn
 * (portCrashBootDone, gpu_start_aurora.c's portGpuStartFrame), crash_pc.c knows the game is starting:
 *   - a crash (an exception, a signal, abort: Aurora's fatal errors, a device lost at start) writes its report as
 *     ever, with "when: starting, before the first frame", then starts this same program as a small helper,
 *     "<exe> --boot-fail crash <pid>", which shows the message box (no GPU: the system's own box);
 *   - a graphics API that stays starting (gpu_start.h's two stretches) for 60 s ($TTYD_BOOT_STALL_SECS; never
 *     under $TTYD_FAST unless that is set) starts the helper with "stall", the game left as it is;
 *   - no graphics device at all (Aurora's exit_without_graphics, seen in the log callback) shows it in the game's
 *     own process ("nodevice"), then ends as Aurora would;
 *   - Paper Cut.exe (Windows), after every graphics API ended the game while it started, runs
 *     "ttyd-us.exe --boot-fail gpu-all". Under it ($TTYD_START_TRIES) a crash while an API starts starts no
 *     helper: Paper Cut.exe starts the game again without that API first (gpu_start.h).
 * The box (portBootFailRun): what failed in plain words, the version, where the crash report is, Discord and
 * GitHub as plain text, and Try Safe graphics (safe_graphics=1 in settings.txt, then the game started again:
 * port/include/port/safe_graphics.h; a stalled game ended first), Open the log folder, Close. In the menu
 * language (settings.txt's, else the computer's: the tables are built in, so nothing has to load). The same
 * text, in English, goes to stderr, stdout and <user>/boot_fail.txt (a handheld with no box: PortMaster).
 * Phones and tablets: no helper (one app); their crash report says it, and the next start offers Safe graphics.
 *
 * The next start: boot_fail.txt kept as boot_fail_last.txt (portBootFailStart), and the recovery screen
 * (crash_report.cpp) or, with no crash report, the Safe graphics offer (safe_graphics.cpp) offers Safe graphics
 * if it isn't on.
 *
 * Tests: $TTYD_CRASH_TEST=early (a crash before Aurora starts), =gpu_start (while the first API starts),
 * =boot_stall (the start held, as a hung driver), =no_device (Aurora's no-device end, simulated);
 * $TTYD_BOOT_FAIL_PRESS=safe|folder|close answers the box without showing it (offscreen, with none: the text
 * only). "[boot-fail] ..." log lines. */

#ifdef __cplusplus
extern "C" {
#endif

/* crash_pc.c: the start begins (the helper's path made ready, the stall watch started), and its first frame drawn */
void portCrashBootBegin(void);
void portCrashBootDone(void);
/* still before the first frame */
int portCrashBooting(void);

/* the helper's work (main_aurora.c's --boot-fail <kind> [pid], or in-process for "nodevice"): the box and what
 * the player picks; returns the exit code */
int portBootFailRun(const char* kind, unsigned long pid, const char* detail);
/* main_aurora.c, after portCrashReportEarly: the last start's boot_fail.txt kept as boot_fail_last.txt */
void portBootFailStart(const char* userPath);
/* the last start died before its first frame (its boot_fail.txt, or last_crash.txt's "when:" line) */
int portBootFailedLast(void);
/* logCallback (main_aurora.c): Aurora's no-device text, the box shown here, then the end; 0 for any other line */
int portBootFailAuroraLog(int level, const char* message, unsigned int len);

#ifdef __cplusplus
}
#endif

#endif
