/* The remake look's parts as the three rows leave them (port/include/port/remake_look.h): what each reader asks
 * per draw, kept here (both backends) so the game's C (the field and battle draws, the items, the effects, the road
 * camera) reads them without the settings library. remake_look.cpp sets them whenever a row changes; until then
 * (and on the headless backend, which draws no remake) every part reads on and the room's light full, as before
 * the split. */
#include "port/remake_look.h"

static int sPart[PORT_RM_PART_COUNT] = {1, 1, 1, 1, 1, 1, 2, 1}; /* (shadows: 2 all) */
static int sRoomLight;  /* 0 full, 1 lighter, 2 off (the room's own base light) */
static int sDrawEnemy;  /* the field or battle draw under way is an enemy's */

void portRemakeLookPartsSet(const int* parts, int roomLight) {
    int i;
    for (i = 0; i < PORT_RM_PART_COUNT; i++) {
        sPart[i] = parts[i];
    }
    sRoomLight = roomLight < 0 ? 0 : roomLight > 2 ? 2 : roomLight;
}

int portRemakeLookPart(int part) {
    return part >= 0 && part < PORT_RM_PART_COUNT ? sPart[part] : 0;
}

int portRemakeRoomLight(void) {
    return sRoomLight;
}

void portRemakeDrawAsEnemy(int enemy) {
    sDrawEnemy = enemy != 0;
}

int portRemakeDrawingEnemy(void) {
    return sDrawEnemy;
}

static int sDrawThrown; /* the battle draw under way is a part thrown apart from its unit (a projectile) */

void portRemakeDrawAsThrown(int thrown) {
    sDrawThrown = thrown != 0;
}

int portRemakeDrawingThrown(void) {
    return sDrawThrown;
}
