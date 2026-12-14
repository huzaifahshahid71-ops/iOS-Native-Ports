#ifndef PORT_GAME_TABLES_H
#define PORT_GAME_TABLES_H

/* Where the game's things are, read from the tables the randomizer already carries (port/archipelago/
 * ttyd_ap_data.h: every location of the story and the item the game itself puts there; ttyd_ap_enemies.h:
 * every battle group's units and the area whose code defines it), for the features that point the player at
 * what is left: the Journal's album (port/include/port/album.h), the Tattle heads-up and Professor Frankly's
 * field studies (port/include/port/field_study.h). port/settings/features/game_tables.cpp. Read only; the
 * game's own items and battles, never a seed's. */

#ifdef __cplusplus
extern "C" {
#endif

/* how a location gives its item */
enum {
    PORT_WHERE_FOUND, /* lying in a room, from a block, a scene's */
    PORT_WHERE_SHOP,  /* sold on a shop's shelf */
    PORT_WHERE_CHEST, /* in a treasure chest */
    PORT_WHERE_PLANT, /* in a bush, a tree or a plant */
    PORT_WHERE_GIFT,  /* given by someone */
};

typedef struct PortItemWhere {
    const char* region; /* the randomizer's room name (English, "Petal Meadows Field") */
    char area[4];       /* the area's three letters ("hei"), "" when not known */
    int kind;           /* PORT_WHERE_* */
    int flagKind;       /* 0 a GSW (reached once >= flagValue), 1 a GSWF; -1 no flag the game itself sets */
    int flagIndex, flagValue;
} PortItemWhere;

/* the game's own locations of item (its ItemType): how many, and the n-th (0: none) */
int portItemWhereCount(int item);
int portItemWhereAt(int item, int n, PortItemWhere* out);

/* a battle unit (BattleUnitType) met in no ordinary fight: a boss's or a mini-boss's, or only the Glitz Pit's
 * ring (whose matches end with chapter 3) */
int portEnemyOneTime(int unit);
/* the area (its three letters) of an ordinary fight with unit in it (the field's, the Pit of 100's, the Glitz
 * Pit's), or NULL: met only in a boss's fight */
const char* portEnemyFightArea(int unit);

#ifdef __cplusplus
}
#endif

#endif
