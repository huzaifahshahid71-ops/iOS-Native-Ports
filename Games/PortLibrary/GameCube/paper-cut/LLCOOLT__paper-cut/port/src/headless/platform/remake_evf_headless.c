/* The remake look's event screen filters on the headless build: the core (port/settings/features/
 * room_eventfilter.cpp) is Aurora's only and the deferred path is off here, so the game's side
 * (port/src/common/remake_evf_pc.c) never draws a filter; these only let it link. */
#include "port/remake_evf.h"

void portRemakeEvfCmd(int cmd, float a, float b, float c) {
    (void)cmd;
    (void)a;
    (void)b;
    (void)c;
}
int portRemakeEvfFeedbackOwns(void) {
    return 0;
}
int portRemakeEvfMarkWanted(int what) {
    (void)what;
    return 0;
}
unsigned char portRemakeEvfMaskAlpha(void) {
    return 0;
}
