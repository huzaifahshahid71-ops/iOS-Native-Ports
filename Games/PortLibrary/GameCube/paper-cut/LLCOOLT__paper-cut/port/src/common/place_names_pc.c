/* Place names (port/include/port/place_names.h, GitHub #84): the two settings, and the remake's names for the
 * places it renames. */
#include "port/labs.h"
#include "port/place_names.h"
#include "port/settings.h"

#include <string.h>

typedef struct Renamed {
    const char* area;   /* the area code */
    const char* gc;     /* Paper Cut's English for the GameCube game's name */
    const char* remake; /* the remake's English name */
} Renamed;

/* (only the one the GitHub issue asked for so far; more go here) */
static const Renamed kRenamed[] = {
    {"tik", "Rogueport Sewers", "Rogueport Underground"},
};
#define RENAMED ((int)(sizeof(kRenamed) / sizeof(kRenamed[0])))

/* (a setting's say only while the Experimental feature place_names is on: with it off, as if both were off) */
static int setting(int** slot, const char* key) {
    if (*slot == NULL) {
        *slot = portSettingsDeclare(key, 0, 0, 1);
    }
    return *slot != NULL && **slot != 0 && portLabOn("place_names");
}

int portAreaBannerEvery(void) {
    static int* sOn;
    return setting(&sOn, "area_banner_every");
}

int portRemakePlaceNames(void) {
    static int* sOn;
    return setting(&sOn, "remake_place_names");
}

const char* portPlaceNameEnglish(const char* english) {
    int i;
    if (english == NULL || !portRemakePlaceNames()) {
        return english;
    }
    for (i = 0; i < RENAMED; i++) {
        if (strcmp(english, kRenamed[i].gc) == 0) {
            return kRenamed[i].remake;
        }
    }
    return english;
}

const char* portPlaceNameRemakeArea(const char* area) {
    int i;
    if (area == NULL || !portRemakePlaceNames()) {
        return NULL;
    }
    for (i = 0; i < RENAMED; i++) {
        if (strncmp(area, kRenamed[i].area, 3) == 0) {
            return kRenamed[i].remake;
        }
    }
    return NULL;
}
