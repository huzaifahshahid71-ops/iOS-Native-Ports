/* What online play supports, and what is in Labs (port/include/port/online_labs.h). Plain C, every build. One
 * gate: the Labs framework's portLabOn (port/include/port/labs.h); this only adds the engine's log line. */
#include "port/online_labs.h"
#include "port/labs.h"
#include "port/statesync.h"
#include "port/together.h"

#include <stddef.h>

int portOnlineLabOr(const char* id, const char* what) {
    static unsigned sSaid[8];
    static const char* sIds[8];
    unsigned h = 2166136261u;
    const char* c;
    int i;
    if (portLabOn(id)) {
        return 1;
    }
    /* (once per Lab and way in: a refused start tried again each frame says it once) */
    for (i = 0; i < 8 && sIds[i] != NULL && sIds[i] != id; i++) {
    }
    for (c = what != NULL ? what : ""; *c != '\0'; c++) {
        h = (h ^ (unsigned char)*c) * 16777619u;
    }
    h = 1u << (h % 32u);
    if (i < 8) {
        sIds[i] = id;
        if (sSaid[i] & h) {
            return 0;
        }
        sSaid[i] |= h;
    }
    ssLog("labs: %s off: %s refused (supported online: co-op; turn the Lab on to try it)", id,
          what != NULL ? what : "it");
    return 0;
}

const char* portOnlineLabOfPick(int pick) {
    if (pick == PORT_PICK_NONE || pick == PORT_PICK_TOGETHER) {
        return NULL;
    }
    if (pick < 0) {
        return "online_own"; /* (tests: each player in their own game) */
    }
    return "online_party";
}
