/* A test hook for the game's rumble (rows rumble_motor_calls*): with
 * $TTYD_RUMBLE_TEST=<frame>, the game's own rumble calls are made at that
 * frame of the game's input loop (makeKey): padRumbleOn(0), padRumbleOff(0) 30
 * frames later and padRumbleHardOff(0) 30 after that. They go the way any of
 * the game's rumble goes (makeKey's motor commands, the game's Rumble option,
 * then the backend's PADControlMotor), so the route and the motor commands
 * can be logged ($TTYD_RUMBLE_LOG) without reaching a scene that rumbles. Off
 * unless set. */
#include <stdio.h>
#include <stdlib.h>
#include "system.h"

void portRumbleTestFrame(void) {
    static int sAt = -2;
    static int sFrame;
    if (sAt == -2) {
        const char* e = getenv("TTYD_RUMBLE_TEST");
        sAt = e != NULL && *e != '\0' ? atoi(e) : -1;
    }
    if (sAt < 0) {
        return;
    }
    sFrame++;
    if (sFrame == sAt || sFrame == sAt + 30 || sFrame == sAt + 60) {
        printf("[rumble] test frame %d: %s\n", sFrame,
               sFrame == sAt ? "padRumbleOn(0)" : sFrame == sAt + 30 ? "padRumbleOff(0)" : "padRumbleHardOff(0)");
        fflush(stdout);
    }
    if (sFrame == sAt) {
        padRumbleOn(0);
    } else if (sFrame == sAt + 30) {
        padRumbleOff(0);
    } else if (sFrame == sAt + 60) {
        padRumbleHardOff(0);
    }
}
