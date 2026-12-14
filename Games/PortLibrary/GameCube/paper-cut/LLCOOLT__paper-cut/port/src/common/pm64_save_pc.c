/* The Paper Mario 64 save bonus (port/include/port/pm64_save.h): a save file of the player's own, read once
 * on this device for Paper Mario's save block; only "found" is kept. */
#include "port/pm64_save.h"
#include "port/file_pc.h"
#include "port/pm64_gift.h"
#include "port/pm64_rom_id.h"
#include "port/settings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int* setting(void) {
    static int* sFound;
    static int sNone;
    if (sFound == NULL) {
        sFound = portSettingsDeclare("achievements_pm64_save", 0, 0, 1);
    }
    return sFound != NULL ? sFound : &sNone; /* (never NULL: a read of none, a write kept nowhere) */
}

/* Tests: TTYD_PM64_SAVE=<file> checks that file at the first look; "forget" forgets */
static void envCheck(void) {
    static int sDone;
    const char* path;
    if (sDone) {
        return;
    }
    sDone = 1;
    if ((path = getenv("TTYD_PM64_SAVE")) == NULL || path[0] == '\0') {
        return;
    }
    if (!strcmp(path, "forget")) {
        portPm64SaveForget();
    } else {
        portPm64SaveCheckFile(path);
    }
}

int portPm64SaveFound(void) {
    envCheck();
    return *setting() != 0;
}

int portPm64SaveCheck(const uint8_t* data, size_t size) {
    const int blocks = portPm64SaveScan(data, size);
    printf("[pm64] save: %s (%d save block%s, %u bytes)\n", blocks > 0 ? "a Paper Mario save found" : "not a Paper Mario save",
           blocks, blocks == 1 ? "" : "s", (unsigned)size);
    fflush(stdout);
    if (blocks <= 0) {
        return 0;
    }
    if (*setting() == 0) {
        *setting() = 1;
        portSettingsSave();
    }
    portPm64GiftScan(data, size); /* (Rowf's parcel: which of his badges it owned, port/include/port/pm64_gift.h) */
    return 1;
}

int portPm64SaveCheckFile(const char* path) {
    FILE* f;
    long long size = portFileSize(path);
    uint8_t* data;
    int found = -1;
    if (size <= 0 || size > PM64_SAVE_FILE_MAX || (f = portFopen(path, "rb")) == NULL) {
        printf("[pm64] save: the file couldn't be read, or is too big to be a save\n");
        fflush(stdout);
        return -1;
    }
    if ((data = (uint8_t*)malloc((size_t)size)) != NULL && fread(data, 1, (size_t)size, f) == (size_t)size) {
        found = portPm64SaveCheck(data, (size_t)size);
    }
    fclose(f);
    free(data);
    return found;
}

void portPm64SaveForget(void) {
    if (*setting() != 0) {
        *setting() = 0;
        portSettingsSave();
    }
    portPm64GiftForget();
    printf("[pm64] save: forgotten\n");
    fflush(stdout);
}
