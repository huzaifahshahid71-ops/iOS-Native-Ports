/* Adventure setup on the headless build (port/include/port/adventure_setup.h): the page, its tiles and the chips
 * are Aurora's (port/src/aurora/adventure_setup_aurora.c, port/settings/features/save_files.cpp), so no page is
 * ever up here, a new file starts as it always did and no file has chips. */
#include "port/adventure_setup.h"
#include <stddef.h>

int portAdventureSetupOpen(int slot) {
    (void)slot;
    return 0;
}

int portAdventureSetup(unsigned trg, unsigned dir) {
    (void)trg;
    (void)dir;
    return 0;
}

int portAdventureSetupUp(void) {
    return 0;
}

void portAdventureSetupForget(void) {}

int portAdventureTileAt(const char* name, float* gx, float* gy) {
    (void)name;
    (void)gx;
    (void)gy;
    return 0;
}

int portAdventureChips(int slot, const char** out, int max) {
    (void)slot;
    (void)out;
    (void)max;
    return 0;
}

int portAdventureChipParts(int slot, const char** shown, const char** names, const char** rests, int max) {
    (void)slot;
    (void)shown;
    (void)names;
    (void)rests;
    (void)max;
    return 0;
}

void portAdventureRecord(int slot, const char* lines) {
    (void)slot;
    (void)lines;
}

int portAdventureRandoPending(void) {
    return 0;
}

int portAdventureChipsDraw(int slot, float cx, float top, float w, int dim) {
    (void)slot;
    (void)cx;
    (void)top;
    (void)w;
    (void)dim;
    return 0;
}

int portRemakeFileSelectChips(int slot, float cx, float cy, float k, int dim) {
    (void)slot;
    (void)cx;
    (void)cy;
    (void)k;
    (void)dim;
    return 0;
}
