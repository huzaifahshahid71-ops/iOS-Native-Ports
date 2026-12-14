/* remake_names_pc.c's scan before play: which of the player's remake files are read for names (folders of its RomFS;
 * tools/port/remake_names.py's PREP is the same list). Model, map and object files are not read here (thousands
 * of them): their readers hand the names they meet to rtNameSeen when they load one, as the sound archive's reader
 * does with its sound names. */
#include "port/remake_music.h"

static const char* const kScanDirs[] = {"data/", "script/", "sound/data/", "effect/", "msg/US_English_Final/", "ui/"};
static const char* const kScanSkip[] = {"ui/gallery/", "ui/demo/"};

typedef struct RnScan {
    int files;
} RnScan;

static void rnScanFile(const char* rel, void* user) {
    RnScan* sc = (RnScan*)user;
    size_t i, n = 0;
    int want = 0;
    void* d;
    for (i = 0; i < sizeof(kScanDirs) / sizeof(kScanDirs[0]); i++) {
        want |= strncmp(rel, kScanDirs[i], strlen(kScanDirs[i])) == 0;
    }
    for (i = 0; i < sizeof(kScanSkip) / sizeof(kScanSkip[0]); i++) {
        want &= strncmp(rel, kScanSkip[i], strlen(kScanSkip[i])) != 0;
    }
    lockTake();
    scanBytes((const unsigned char*)rel, strlen(rel)); /* (every file's path: its folders' and its own names) */
    lockGive();
    if (!want) {
        return;
    }
    d = rtRemakeReadFile(rel, &n);
    if (d == NULL) {
        return;
    }
    lockTake();
    scanBytes((const unsigned char*)d, n);
    lockGive();
    free(d);
    sc->files++;
}

/* every file of the scan list; how many were read */
static int rnScanAll(void) {
    RnScan sc = {0};
    lockTake();
    slotsInit();
    lockGive();
    portRemakeFolderEach(rtRemakeRootDir(), rnScanFile, &sc);
    return sc.files;
}
