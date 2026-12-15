#ifndef PORT_GPU_START_H
#define PORT_GPU_START_H

/* A graphics API that ended the game while it started is passed over at the next start
 * (port/src/aurora/gpu_start_aurora.c; Aurora patch 0080 passes over one whose device creation reported a
 * failure, in the same run).
 *
 * Before Aurora tries each graphics API (Direct3D 12, Vulkan, Direct3D 11, ...) its name goes into
 * <user>/gpu_start.txt as "starting=<api>"; that line goes once the device is made (portGpuStartDeviceUp), comes
 * back while the first frame is drawn (portGpuStartFrameBegin) and goes once it is (portGpuStartFrame). Only those
 * two stretches are the driver's: what runs between them (the disc opened or missing, the launcher's set-up, mods,
 * recipes) never marks an API, and neither does any exit on purpose (quit.h, or main returning: an atexit). A
 * start that finds the line there (the last run ended inside the graphics driver while that API started: a crash,
 * a hang ended by the player) adds "skip=<api> <time>": that API is passed over (said in the log, and once in a
 * message box with the next step: update the graphics driver). The list is shown under Settings > Graphics >
 * Graphics API (Safe graphics where there is no such row) with Try it again; it is also cleared by choosing
 * another Graphics API, by a new version (version=), after 30 days, by every API of this platform being on it, and
 * an API on it that starts well anyway ($TTYD_GPU's, never passed over) comes off it.
 *
 * A crash while an API starts ends the process with PORT_EXIT_GPU_START (Windows, crash_pc.c), so Paper Cut.exe
 * (port/windows/papercut_start.c) starts the game again, which then passes that API over, and after the last
 * one says plainly what to do instead.
 *
 * Tests: $TTYD_CRASH_TEST=gpu_start crashes while the first API starts (after its line is written);
 * $AURORA_FAIL_BACKEND=d3d12 makes Direct3D 12's start report a device-creation failure. "[gpu] ..." log lines. */

/* The exit code of a crash while a graphics API started (Windows): "GPU" */
#define PORT_EXIT_GPU_START 0x00475055
/* The exit code of a start that ended before its first frame with the message box that says so (boot_fail.h: no
 * graphics device, every graphics API crashed, a start that never drew), once the box is closed: "BOT". Its own
 * code, so a launcher that reads exit codes (recomplauncher.json's exit_codes) tells it from a disc that
 * couldn't be opened (1). Under 256, so it stays the same on Linux and macOS, whose exit statuses are a byte
 * (sysexits.h's EX_OSERR) */
#define PORT_EXIT_BOOT_FAIL 71
/* Paper Cut.exe's code when the game's own program (ttyd-us.exe) isn't beside it to start: "MIS" */
#define PORT_EXIT_GAME_MISSING 0x004D4953

#ifndef PORT_GPU_START_EXIT_ONLY
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

/* main_aurora.c, just before aurora_initialize: the last start's record read, the callback put in the config
 * (an AuroraConfig*) */
void portGpuStartConfig(void* config);
/* main_aurora.c, just after aurora_initialize: the device made, the "starting" line gone until the first frame */
void portGpuStartDeviceUp(void);
/* portAuroraBeginFrame (vi_aurora.c): the first frame begins, its API "starting" again until it is drawn */
void portGpuStartFrameBegin(void);
/* the APIs passed over this start: how many, their names ("Direct3D 12, Vulkan") into names */
int portGpuStartPassedOver(char* names, size_t size);
/* Settings' Try it again: the list emptied, every API tried from the next start */
void portGpuStartReset(void);
/* after each aurora_end_frame (the launcher's, Preparing graphics', the game's): the first clears the record */
void portGpuStartFrame(void);
/* ending on purpose (port/include/port/quit.h: the window closed before the first frame, a restart, the
 * system's end): the record cleared as a first frame does, so the API starting now isn't passed over next time
 * (only a crash or a hang inside the driver while it starts is) */
void portGpuStartQuit(void);

/* crash_pc.c: the API starting now (NULL: none), for the report and the exit code */
void portCrashSetGpuStarting(const char* api);

#ifdef __cplusplus
}
#endif
#endif

#endif
