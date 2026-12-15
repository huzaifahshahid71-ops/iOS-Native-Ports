#ifndef PORT_REMIX2_H
#define PORT_REMIX2_H

/* Remix (v2, 0.6.0, Experimental: kLabs "remix_v2"; port/src/common/remix2_pc.c): the story's Master Quest
 * and Remix modes as one mode with presets (Off, Remix, Master Quest, Custom), each part a setting:
 *
 *   remix2_fights      0 as the game, 1 Remixed (remix2_sets.inc: each area's own enemies in new groups of
 *                      about the game's size), 2 Master Quest (the curated set's bigger groups), 3 a custom
 *                      Master Quest set (master_quest_set names it)
 *   remix2_traits      0/1 the area's enemy traits (the curated set's enemy lines: statuses, a little HP)
 *   remix2_bosses      0 as the game, 1 the boss rush 2.0 remix in the story's boss rooms (Normal), 2 at Hard
 *   remix_badge_draft  0/1 the badge draft at each chapter's title card (remix_aurora.c, as before)
 *   remix2_notes       0/1 (1) tell what changed: an area's card on entering it, the remix's line in a Tattle
 *   remix_seed         0..99999 (as before)
 *
 * The old switches stay readable (challenges, the daily seed and old settings files set them) but have no
 * rows: master_quest is Master Quest's fights and traits (or its custom set), remix_enemies the Remixed
 * fights. Remix v1's swap of the whole fight (its stage with it: a castle's rocks over a meadow) is gone:
 * every remixed fight goes through Master Quest's formations (master_quest_aurora.c), which change the NPC's
 * group and never its stage, from the area's own units only.
 *
 * Every choice comes from these settings, the room and the game's random numbers: online the host's world
 * decides (state sync); replays keep the settings. */

#include "port/master_quest.h"

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_RX_OFF, PORT_RX_REMIX, PORT_RX_MASTER, PORT_RX_CUSTOM, PORT_RX_PRESETS };
enum { PORT_RX_FIGHTS_GAME, PORT_RX_FIGHTS_REMIXED, PORT_RX_FIGHTS_MASTER, PORT_RX_FIGHTS_CUSTOM };

void portRemix2Declare(void);
/* the parts as they are now (the old switches counted) */
int portRemix2Fights(void);
int portRemix2Traits(void);
int portRemix2Bosses(void); /* 0, 1 Normal, 2 Hard */
int portRemix2Draft(void);
int portRemix2Notes(void);
unsigned portRemix2Seed(void);
/* anything remixed */
int portRemix2On(void);

/* the preset the parts make now (PORT_RX_CUSTOM when none), and setting one (not Custom: the old
 * switches cleared, the seed kept) */
int portRemix2Preset(void);
void portRemix2SetPreset(int preset);
const char* portRemix2PresetName(int preset); /* English */

/* The set for the fights and traits now (NULL: none); master_quest_pc.c, from portMasterQuestActive. */
const PortMqSet* portRemix2Set(void);
/* the Remixed fights' text (remix2_sets.inc) */
const char* portRemix2RemixedText(void);

/* An area's theme (English, a portTr key, no names in it) for its card and the page; NULL when it has none;
 * its chapter (0 the prologue, -1 none), and the kinds of foe its Remixed fights have (the card names them
 * with the game's own names, in the release's language). */
const char* portRemix2AreaNote(const char* area);
int portRemix2AreaChapter(const char* area);
int portRemix2AreaUnits(const char* area, short* units, int max);
int portRemix2AreaCount(void);
const char* portRemix2AreaAt(int i);
/* said after an area's note while traits are on (English) */
#define PORT_RX_TRAITS_NOTE "Its enemies have traits of their own: Tattle them to see."

/* The remix code: every part and the seed, "RX1-" and base 36 (out at least 16 bytes). Apply: 0 when it
 * isn't one. */
void portRemix2Code(char* out, int size);
int portRemix2ApplyCode(const char* code);
/* The seed check: four of the game's items (ItemType) from the code, the same for the same remix. */
void portRemix2Check(int items[4]);

/* The remix's sentences for an enemy's Tattle (UTF-8 in the menu language's game-font form, portTrMessage;
 * valid until the next call); "" when its line changes nothing told. */
const char* portRemix2TattleText(const PortMqEnemy* e);

/* The area card, each frame (remix2_aurora.c, from portRemixFrame). */
void portRemix2Frame(void);
/* The "What's remixed" page's lines (game encoding, 96 bytes each: PORT_PAUSE_LINE; remix2_aurora.c): the code,
 * the seed check's items, the parts, each area's change. */
int portRemix2InfoLines(char (*out)[96], int max);

#ifdef __cplusplus
}
#endif

#endif
