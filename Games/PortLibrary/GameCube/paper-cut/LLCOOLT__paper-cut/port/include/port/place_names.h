/* Place names (GitHub #84; the Remake tab's "Scenes and text" group, the Experimental "place_names"):
 *
 *  - "area_banner_every" (off by default): the game's area name banner (evt_telop.c's, the remake's place
 *    scroll when its UI look is on) comes up on every entry into an area, not only the first time a few
 *    areas show it: once Mario is free in the new area's first room, for about three seconds. Every area has
 *    one: the game's own name where its text has one (menu_monosiri_<area>), else Paper Cut's.
 *    port/src/aurora/place_names_aurora.c.
 *  - "remake_place_names" (off by default): the remake's names for places the GameCube game names otherwise.
 *    Today one: the Rogueport Sewers are "Rogueport Underground", in the banner, the area map, fast travel's
 *    map, the Journal and Paper Cut's own text (Discord, Archipelago, Player Troubles). The game's own
 *    dialogue keeps its words.
 */
#ifndef PORT_PLACE_NAMES_H
#define PORT_PLACE_NAMES_H

#ifdef __cplusplus
extern "C" {
#endif

/* the two settings now (0 off) */
int portAreaBannerEvery(void);
int portRemakePlaceNames(void);
/* A place's English name as Paper Cut shows it: the remake's ("Rogueport Underground") for one it renames,
 * with "remake_place_names" on; else english itself. Translate the result (portTr / portTrGame). */
const char* portPlaceNameEnglish(const char* english);
/* The same for an area code ("tik"): the remake's English name when it renames that area and the setting is
 * on, else NULL (use the area's usual name). */
const char* portPlaceNameRemakeArea(const char* area);

/* port/src/aurora/place_names_aurora.c: the banner's frame hook (Aurora's init list, modes_aurora.c) */
void portAreaBannerInit(void);

/* src/event/evt_telop.c (PC): the game's banner shown with text (the game's encoding, kept by the caller
 * until it is down), for about three seconds; and whether a banner (the game's own or this) is up now. */
void portTelopShow(const char* gameText);
int portTelopUp(void);
/* its step, once a game frame (the banner's hook calls it) */
void portTelopFrame(void);

#ifdef __cplusplus
}
#endif

#endif
