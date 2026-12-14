#ifndef PORT_GXLOG_H
#define PORT_GXLOG_H

/* Tests: a per-draw log of one frame's lighting state as the GPU gets it (Aurora's aurora/gxlog.h, patch 0097),
 * compared between two builds by tools/port/gxlog_diff.py.
 *   $TTYD_GXLOG=<file>        where the log goes (unset: off, nothing logged or computed)
 *   $TTYD_GXLOG_FRAME=N       the frame logged (from 1 at the first frame drawn)
 *   $TTYD_GXLOG_FRAME=shot    the frame after each of the input script's captures (`shot NAME`), labelled NAME
 *   $TTYD_GXLOG_FRAME=shot:NAME   the frame after the capture NAME only
 * The game names the draws that follow (a map part's joint name, a pose's model file) and gives each camera's
 * view, so a draw's centre is in world space. Headless: nothing (the macro is empty). */

#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
#include <aurora/gxlog.h>
#define PORT_GXLOG_NAME(name)                                                                                          \
    do {                                                                                                               \
        if (AuroraGxLogArmed) {                                                                                        \
            AuroraGxLogName(name);                                                                                     \
        }                                                                                                              \
    } while (0)
#else
#define PORT_GXLOG_NAME(name) ((void)0)
#endif

#ifdef __cplusplus
extern "C" {
#endif
/* (Aurora builds: port/src/aurora/gxlog_aurora.c) */
void portGxLogShot(const char* name); /* a capture asked for (shot_aurora.c's portShotRequest) */
void portGxLogCamera(int cameraId);   /* the draws that follow are this camera's (camdrv/dispdrv) */
void portGxLogEntry(void);            /* a display entry begins: no name until one is given */
#ifdef __cplusplus
}
#endif

#endif
