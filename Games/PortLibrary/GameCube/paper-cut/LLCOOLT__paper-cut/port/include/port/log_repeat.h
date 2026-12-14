/* A load's log line that would repeat: printed at most once a second, with how many times it came since.
 * A file read, decode or cache fill is meant to log once; one that comes back every frame is a bug (a cache that
 * never holds: 0.7.0 playtest 3, the second screen's Party tab re-read the Pixls' icons every frame till Android
 * killed the game), and the log must not grow with it. The testpass log check fails a row on such a repeat.
 *
 *   static PortLogRepeat sRep PORT_HOST_DATA;  (PORT_HOST_DATA in a save states' section file: never put back)
 *   portLogRepeat(&sRep, "[spm] Pixl names: ...");
 */
#ifndef PORT_LOG_REPEAT_H
#define PORT_LOG_REPEAT_H
#include <stdio.h>
#include <string.h>
#include <time.h>

typedef struct PortLogRepeat {
    char line[200];
    long long second; /* the second it was last printed */
    unsigned held;    /* times it came since, not printed */
} PortLogRepeat;

static inline void portLogRepeat(PortLogRepeat* r, const char* line) {
    const long long now = (long long)time(NULL);
    if (r->line[0] != '\0' && strncmp(r->line, line, sizeof(r->line) - 1) == 0) {
        if (now == r->second) {
            r->held++;
            return;
        }
        if (r->held > 0) { /* (it came within one second: a load that never stays loaded) */
            printf("%s (again: %u more times in the last second)\n", line, r->held + 1);
        } else { /* (said again, but seconds apart: as it is) */
            printf("%s\n", line);
        }
        fflush(stdout);
        r->second = now;
        r->held = 0;
        return;
    }
    if (r->held > 0) {
        printf("%s (again: %u more times)\n", r->line, r->held);
    }
    snprintf(r->line, sizeof(r->line), "%s", line);
    r->second = now;
    r->held = 0;
    printf("%s\n", line);
    fflush(stdout);
}

#endif
