/* Replays across versions: port/include/port/replay_compat.h. Plain C with no dependencies, so
 * tests/port/replay_compat_test.c checks it alone. */
#include "port/replay_compat.h"

#include <string.h>

/* The releases whose replays carry no VERS trailer, and the game logic each had. Every release
 * changed what the game does with the same input (fixes in its code and the port's, new settings on
 * by default), so each is its own. From 0.6.0 on the file says it itself: nothing is added here. */
static const struct {
    const char* version;
    int logic;
    int format;
} kShipped[] = {
    {"0.3.0", 1, PORT_REPLAY_FORMAT_030},
    {"0.4.0", 2, PORT_REPLAY_FORMAT_040},
    {"0.4.1", 3, PORT_REPLAY_FORMAT_040},
    {"0.5.0", 4, PORT_REPLAY_FORMAT_040},
    {"0.5.1", 5, PORT_REPLAY_FORMAT_040},
};

/* "0.4.1", "v0.4.1", "0.4.1-rc2", "0.4.1+abc" -> "0.4.1" in out; 0 when it isn't a release's number */
static int releaseNumber(const char* version, char* out, size_t size) {
    if (version == NULL) {
        return 0;
    }
    if (*version == 'v' || *version == 'V') {
        version++;
    }
    size_t n = 0;
    int parts = 0;
    int digits = 0;
    for (const char* p = version;; p++) {
        if (*p >= '0' && *p <= '9') {
            digits++;
        } else if (*p == '.' && digits > 0 && parts < 2) {
            parts++;
            digits = 0;
        } else if ((*p == '\0' || *p == '-' || *p == '+') && digits > 0 && parts == 2) {
            break;
        } else {
            return 0;
        }
        if (n + 1 >= size) {
            return 0;
        }
        out[n++] = *p;
    }
    out[n] = '\0';
    return 1;
}

int portReplayLogicOf(const char* version) {
    char number[32];
    if (!releaseNumber(version, number, sizeof(number))) {
        return 0;
    }
    for (size_t i = 0; i < sizeof(kShipped) / sizeof(kShipped[0]); i++) {
        if (strcmp(kShipped[i].version, number) == 0) {
            return kShipped[i].logic;
        }
    }
    return 0;
}

int portReplayFormatOf(const char* version) {
    char number[32];
    if (releaseNumber(version, number, sizeof(number))) {
        for (size_t i = 0; i < sizeof(kShipped) / sizeof(kShipped[0]); i++) {
            if (strcmp(kShipped[i].version, number) == 0) {
                return kShipped[i].format;
            }
        }
    }
    return PORT_REPLAY_FORMAT_040;
}

PortReplayCompat portReplayCompat(int format, int logic, const char* version, const char* thisVersion) {
    if (format > PORT_REPLAY_FORMAT) {
        return PORT_REPLAY_NEWER_FORMAT;
    }
    if (logic <= 0) {
        logic = portReplayLogicOf(version);
    }
    if (logic > PORT_GAME_LOGIC) {
        return PORT_REPLAY_NEWER_LOGIC;
    }
    if (logic == PORT_GAME_LOGIC) {
        return PORT_REPLAY_SAME;
    }
    /* this very build's file (its version string, with the commit for a dev build) plays as it was made,
     * whatever numbers it has */
    if (version != NULL && thisVersion != NULL && version[0] != '\0' && strcmp(version, thisVersion) == 0) {
        return PORT_REPLAY_SAME;
    }
    return logic == 0 ? PORT_REPLAY_UNKNOWN : PORT_REPLAY_OLDER_LOGIC;
}

int portReplayMagicNumber(const unsigned char* data, unsigned long size) {
    static const char kStem[7] = {'P', 'C', 'R', 'P', 'L', 'A', 'Y'};
    if (data == NULL || size < 8 || memcmp(data, kStem, sizeof(kStem)) != 0 || data[7] < '1' || data[7] > '9') {
        return 0;
    }
    return data[7] - '0';
}
