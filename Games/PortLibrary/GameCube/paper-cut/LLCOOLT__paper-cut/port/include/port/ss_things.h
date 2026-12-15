#ifndef PORT_SS_THINGS_H
#define PORT_SS_THINGS_H

/* Sticker Star's Things as battle items (port/src/common/ss_things_pc.c: the items, their attacks; port/src/aurora/
 * ss_things_aurora.c: their names and words, the Thing collector in Star Haven; the setting "ss_things", on by
 * default, Experimental, in Games and mods > Sticker Star).
 *
 * With the player's own Sticker Star linked (port/include/port/sticker_star.h), a Toad who collects Things waits in
 * Star Haven and sells eleven of them, one of each per file (GSWF SS_THINGS: bought), more as the story goes on:
 * every one is there after chapter 7, so the whole set can always be had (420 coins in all). Each is a held item
 * (PORT_SS_THING_MIN..) used once in battle: the Thing's own model from the linked game plays its animation on the
 * stage (with its music cue, when the game has one) while the attack lands, an attack of Paper Cut's own made for
 * TTYD's battles (damage, an element, a status, one foe or all). A save that holds one keeps it with the game
 * unlinked: the attack still works, with TTYD's effects only. */

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_SS_THING_FAN,
    PORT_SS_THING_SCISSORS,
    PORT_SS_THING_TRUMPET,
    PORT_SS_THING_LIGHTBULB,
    PORT_SS_THING_BOWLING_BALL,
    PORT_SS_THING_SPONGE,
    PORT_SS_THING_BASEBALL_BAT,
    PORT_SS_THING_LIGHTER,
    PORT_SS_THING_SHAVED_ICE,
    PORT_SS_THING_BATTERY,
    PORT_SS_THING_POCKET_WATCH,
    PORT_SS_THINGS
};

/* id is one of the Things (held items: the bag, the battle menu; with or without the game linked, so a save keeps
 * them): its index, else -1 */
int portSsThingIndex(int id);
int portSsThingIs(int id);
/* Thing i's item id; its English name and description (for portTr); the story point it's sold from; its price */
int portSsThingId(int i);
const char* portSsThingEnglish(int i);
const char* portSsThingDescription(int i);
int portSsThingStory(int i);
int portSsThingPrice(int i);
/* Bought on this file (GSWF SS_THINGS), and marking it so */
int portSsThingBought(int i);
void portSsThingSetBought(int i);
/* The item table's entries (battlex_pc.c portItemsInit): prices, icons (each its own), their attacks */
void portSsThingsFill(void);
/* Each Thing's own icon, PORT_ICON_SS_THING_BASE + its index: icondrv.c draws it in its TTYD look-alike's frame
 * (portSsThingIconBin: that look-alike's icon id; any other id as it is) with the picture portSsThingIcon makes from
 * the linked game's sticker of it (a w x h GX RGBA8 texture; NULL: not linked or none, the look-alike's picture) */
#define PORT_ICON_SS_THING_BASE 0x7E60
unsigned portSsThingIconBin(unsigned iconId);
const void* portSsThingIcon(unsigned iconId, int* w, int* h);
/* The collector's stock now: the Things not yet bought whose story point is reached (item ids, at most max: the
 * count); how many are still to come later in the story (unbought, not yet sold) */
int portSsThingsStock(int* out, int max);
int portSsThingsLater(void);
/* "ss_things" on, the game linked, not online or in a replay */
int portSsThingsOn(void);
/* ...and the story far enough for Star Haven (chapter 1): pm64_haven_aurora.c opens the room for it */
int portSsThingsHaven(void);
/* Aurora, once (pm64_media_aurora.c): the texts, the collector */
void portSsThingsInit(void);

#ifdef __cplusplus
}
#endif

#endif
