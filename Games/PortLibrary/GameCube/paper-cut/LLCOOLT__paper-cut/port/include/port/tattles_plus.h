#ifndef PORT_TATTLES_PLUS_H
#define PORT_TATTLES_PLUS_H

/* Goombella's Tattles of Paper Cut's own content (port/src/aurora/tattles_plus_aurora.c), the Lab "tattles_plus"
 * (port/settings/settings_layout.cpp's kLabs). With it on:
 *   - in battle: the raid's bosses (raid_aurora.c) get a Tattle of the raid version (its raid HP for the party, the
 *     week's borrowed attacks, the phases), tattled apart from the story boss on the same unit type; the Paper
 *     Mario 64 bosses with no Tattle in the ROM (Kammy Koopa, the Light Bulb, Jr. Troopa's first fight:
 *     pm64_bosses_aurora.c) get one of Paper Cut's own, with their numbers from the boss table;
 *   - in the field: Paper Cut's own rooms where Mario walks (the Pit of 1000's floors, the roguelike's floors and
 *     chapter rooms, the Paper Tower's floors, the trophy room) have a room Tattle of their own (party_kuribo.c's
 *     map Tattle through portTattleMapTag, port/include/port/qol.h);
 *   - the Tattle Log's Paper Cut page (the settings' "Tattle Log: Paper Cut"): every foe Paper Cut adds with a
 *     Tattle (the raid's, Boss Rush 2.0's remixes, the Glitz Pit's champion, his Chomps and Nighttail), each its own
 *     entry once Goombella has tattled it, kept in <user>/pc_tattles.txt. A foe from a Lab's feature is listed only
 *     while that Lab is on.
 * The texts are English in the code, translated by portPgTr (English online and in replays); "Mario" in them follows
 * the Play as pick as every game message does (msgSearch). Numbers are filled in from the game's data: {HP}, {ATK},
 * {DEF}, {BOSS}, {MOVE1}, {MOVE2} and {FLOOR} in a text.
 *
 * Tests: each Tattle of these logs "[tattles+] battle: <entry> tattled" or "[tattles+] field: <map> <tag>"; with
 * $TTYD_TATTLE_SHOT=1 the text box is captured too ("tp_battle_<kind>_<n>" 45 and 100 frames after the card comes
 * to rest; "tp_field_<map>" 30 frames after the room's Tattle starts). $TTYD_RAID_WEEK=<n>: the raid of that week. */

#ifdef __cplusplus
extern "C" {
#endif

/* the Lab is on */
int portTattlesPlusOn(void);
/* start-up (postgame_extra_aurora.c): the texts, the hooks */
void portTattlesPlusInit(void);

/* --- the Tattle Log's Paper Cut page --------------------------------------------------------------------- */
/* a mode's foe with a Tattle (as the mode starts: its English name and Tattle, static strings; lab: the Lab its
   feature is behind, or NULL); key: unique, kept in pc_tattles.txt */
void portTattlesPlusAddEntry(const char* key, const char* english, const char* tattle, const char* lab);
/* the mode arms that foe (unit type kind) for the fight about to start: a Tattle of kind this fight is its entry's */
void portTattlesPlusFoe(int kind, const char* key);
int portTattlesPlusLogCount(void);
/* entry i is listed now (its Lab, if any, is on) */
int portTattlesPlusLogShown(int i);
int portTattlesPlusLogTattled(int i);
const char* portTattlesPlusLogName(int i); /* English */
int portTattlesPlusLogRaid(int i);         /* the raid's version of a boss (shown as "<name> (raid)") */
/* its Tattle in the menu language (game: 0 UTF-8 for the settings page, 1 the game's font and encoding), the
   numbers filled in, its pages as line breaks */
const char* portTattlesPlusLogTattle(int i, int game, char* out, int size);

/* --- the raid (raid_aurora.c's entryPost): its boss entered at its raid HP --------------------------------- */
void portTattlesPlusRaid(int kind, int boss, int hp, int borrowA, int borrowB);

/* --- Paper Mario 64 bosses with no Tattle in the ROM (pm64_bosses_aurora.c): Paper Cut's own, by the boss
   table's English name (the ROM's -1 units only); NULL: none, or the Lab is off ------------------------------- */
const char* portTattlesPlusPm64(const char* english);
/* that text (English, as portTattlesPlusPm64 gives it) translated and its numbers filled in (game: 0 UTF-8, 1 the
   game's font, 2 a game message: portPgTr) */
const char* portTattlesPlusFill(const char* english, int game, int hp, int atk, int def, char* out, int size);

/* tests: tattle_view_aurora.c's card for kind came to rest */
void portTattlesPlusCardShown(int kind);
/* tests: each frame that card stays at rest (its text box's later pages captured as each is typed out) */
void portTattlesPlusCardFrame(void);

#ifdef __cplusplus
}
#endif

#endif
