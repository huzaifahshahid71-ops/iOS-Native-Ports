/* Tests: the per-draw lighting log (port/gxlog.h): $TTYD_GXLOG and $TTYD_GXLOG_FRAME read once, the frame
 * armed at a capture, each camera's view given to Aurora. Nothing runs while it is off but one check. */

#include "port/gxlog.h"

#include "driver/camdrv.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int sInit;
static int sOn;        /* a log file named */
static int sShotMode;  /* 1: armed at captures */
static char sShotName[64]; /* (shot mode) only this capture; "" any */

static void gxlogInit(void) {
    const char* path;
    const char* frame;
    if (sInit) {
        return;
    }
    sInit = 1;
    path = getenv("TTYD_GXLOG");
    if (path == NULL || path[0] == '\0' || !AuroraGxLogOpen(path)) {
        return;
    }
    sOn = 1;
    frame = getenv("TTYD_GXLOG_FRAME");
    if (frame != NULL && strncmp(frame, "shot", 4) == 0) {
        sShotMode = 1;
        if (frame[4] == ':') {
            snprintf(sShotName, sizeof sShotName, "%s", frame + 5);
        }
    } else if (frame != NULL && frame[0] >= '0' && frame[0] <= '9') {
        AuroraGxLogFrame((unsigned)strtoul(frame, NULL, 10));
    }
    printf("[gxlog] %s, %s%s\n", path, sShotMode ? "at captures " : "frame ",
           sShotMode ? (sShotName[0] != '\0' ? sShotName : "(all)") : (frame != NULL ? frame : "(none)"));
    fflush(stdout);
}

void portGxLogShot(const char* name) {
    gxlogInit();
    if (!sOn || !sShotMode || name == NULL) {
        return;
    }
    /* (a script's capture is named <map>__NAME: either matches; the frame line carries NAME) */
    {
        const char* bare = strstr(name, "__");
        bare = bare != NULL ? bare + 2 : name;
        if (sShotName[0] != '\0' && strcmp(sShotName, name) != 0 && strcmp(sShotName, bare) != 0) {
            return;
        }
        name = bare;
    }
    AuroraGxLogArm(name);
    printf("[gxlog] armed at capture %s\n", name);
    fflush(stdout);
}

void portGxLogCamera(int cameraId) {
    CameraEntry* cam;
    if (!sInit) {
        gxlogInit();
    }
    if (!AuroraGxLogArmed) {
        return;
    }
    cam = camGetPtr((CameraId)cameraId);
    AuroraGxLogCamera(cameraId, cam != NULL ? (const float(*)[4])cam->view : NULL);
}

void portGxLogEntry(void) {
    if (AuroraGxLogArmed) {
        AuroraGxLogName(NULL);
    }
}
