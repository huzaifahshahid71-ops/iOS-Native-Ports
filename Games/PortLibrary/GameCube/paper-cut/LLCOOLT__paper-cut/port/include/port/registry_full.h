#ifndef PORT_REGISTRY_FULL_H
#define PORT_REGISTRY_FULL_H

/* A fixed-size registry of Paper Cut's own (hook slots, posters, pause forms, picks, duo moves, ...) with no room
 * for one more. Never silent: the frame hook slot once filled up and the last hooks added (the story test hooks
 * among them) never ran, with nothing in the log. Every such table calls this on overflow: one line in the log,
 * which the broad smoke scenarios fail on (tests/port/testpass: log_must_not "[registry] FULL"), and an assert in
 * a debug build (no NDEBUG). The fix is always a bigger cap, never fewer registrations. */

#include <stdio.h>
#include <stdlib.h>

#define PORT_REGISTRY_FULL_LINE "[registry] FULL"

/* (no <assert.h>: on Android it declares __assert2, which clashes with the game's own in system.h) */
static inline void portRegistryFull(const char* what, int cap) {
    fprintf(stderr, PORT_REGISTRY_FULL_LINE ": %s (cap %d): one more not added; raise the cap\n", what, cap);
    fflush(stderr);
#ifndef NDEBUG
    abort(); /* a fixed-size registry is full: raise its cap */
#endif
}

#endif
