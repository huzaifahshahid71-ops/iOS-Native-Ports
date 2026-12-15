#ifndef PORT_PRESETS_H
#define PORT_PRESETS_H

/* Setups (port/settings/features/enhancement_presets.cpp), for the code that shows them: the launcher's setup page
 * (first run, Change on the Play tab, Settings' Setup row: port/settings/launcher_ui.cpp), the settings page's Setup,
 * the Start menu's setup page (port/src/aurora/pause_presets_aurora.c) and Adventure setup's Style tiles.
 *
 * A setup is three choices: a base (one: Classic, the GameCube game, or Classic+, the original with comforts), rules
 * (one: Original, Remake, Story or Challenge) and packs (any: each turns on only its own content). Putting one in
 * place sets every setting that changes play and every content switch (Paper Cut's side jobs, modes, people in the
 * world, the Multiplayer tab's co-op) to the setup's value, so going from everything back to Classic really turns the
 * extras off. A setup is not stored: the settings are read and matched, and one that matches no setup is Custom.
 * Text is English (translate as shown: portTr, portTrGame). */

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_SETUP_CLASSIC, PORT_SETUP_CLASSIC_PLUS, PORT_SETUP_BASES };
enum { PORT_SETUP_ORIGINAL, PORT_SETUP_REMAKE, PORT_SETUP_STORY, PORT_SETUP_CHALLENGE, PORT_SETUP_RULES };
enum {
    PORT_PACK_PM64,
    PORT_PACK_SPM,
    PORT_PACK_SS,
    PORT_PACK_PARTY,
    PORT_PACK_BROTHERS,
    PORT_PACK_EXPLORER,
    PORT_PACK_RANDOMIZER,
    PORT_PACK_ACCESSIBLE,
    PORT_PACK_SPEEDRUN,
    PORT_PACK_LUIGI, /* (the next bit after the older packs: their bits never move; shown after Brothers, portSetupPackAt) */
    PORT_SETUP_PACKS
};
enum { PORT_QUICK_STORY, PORT_QUICK_PARTY, PORT_QUICK_RANDOMIZER, PORT_QUICK_SPEEDRUN, PORT_QUICK_EVERYTHING, PORT_SETUP_QUICK };

typedef struct PortSetup {
    int base;       /* PORT_SETUP_CLASSIC or PORT_SETUP_CLASSIC_PLUS */
    int rules;      /* PORT_SETUP_ORIGINAL ... PORT_SETUP_CHALLENGE */
    unsigned packs; /* 1 << PORT_PACK_... */
} PortSetup;

/* names and one line each (the line of a pack that can't be ticked now says why: link the game first) */
const char* portSetupBaseName(int base);
const char* portSetupBaseLine(int base);
const char* portSetupRulesName(int rules);
const char* portSetupRulesLine(int rules);
/* the pack shown in display slot i (0..PORT_SETUP_PACKS-1): the pages list packs by this, never by bit */
int portSetupPackAt(int slot);
const char* portSetupPackName(int pack);
const char* portSetupPackLine(int pack);
/* a pack can be ticked now (Paper Mario 64, Super Paper Mario and Sticker Star: only linked) */
int portSetupPackAvailable(int pack);
/* Tick all (Paper Cut): every pack of things to play that can be ticked now (not Accessible, not the Speedrun timer:
 * those change how the game is shown and timed, and are the player's own to tick) */
unsigned portSetupTickAll(void);
/* the quick picks: a name and the setup it fills in */
const char* portSetupQuickName(int quick);
PortSetup portSetupQuick(int quick);
/* the quick pick a setup is, or -1 */
int portSetupQuickOf(const PortSetup* s);
/* a new install's setup (Classic+, Original, no packs), also Skip's */
PortSetup portSetupDefault(void);
/* The setup the settings are nearest now in *out; returns how many settings differ from it (0: it is that setup;
 * more: Custom). */
int portSetupNow(PortSetup* out);
/* why no setup can be put in place now (English: Console-accurate mode is on), or NULL */
const char* portSetupWhyNot(void);
/* put in place, applied and saved; NULL when done, else why not (English) */
const char* portSetupUse(const PortSetup* s);
/* A pick on a setup page (every pick applies at once, 0.7.0): from the page's setup before it to *to, only the
 * settings the two differ on, so a setting changed on its own stays (Custom); applied and saved. NULL when done, else
 * why not (English). A quick pick is portSetupUse. */
const char* portSetupPick(const PortSetup* from, const PortSetup* to);
/* Undo on the setup pages: each page keeps every setting it can touch as the page opens (portSetupMark), and Undo
 * puts them back (applied and saved). portSetupChanged: how many differ from the kept ones now (0: Undo is grey). */
enum { PORT_SETUP_PAGE_START_MENU, PORT_SETUP_PAGE_LAUNCHER, PORT_SETUP_PAGE_SETTINGS, PORT_SETUP_PAGES };
void portSetupMark(int page);
int portSetupChanged(int page);
void portSetupUndo(int page);
/* a setting a setup puts in place applies from the next start and was changed this run (port/include/port/restart.h):
 * the page says so as that setting's own page does */
int portSetupRestartWanted(void);
/* "Classic+, Original" / "Classic+, Story, 2 packs": English (tr 0), the launcher's and settings page's
 * translation (tr 1) or the Start menu's (tr 2) */
void portSetupSummary(const PortSetup* s, char* out, int size, int tr);
/* A choice the setup now leaves out though some of its settings are on (kind 0: the base, Classic+; 1: rules; 2: a
 * pack): how many of them are on, of *total (the settings it would change); 0 when it is in place, off or all on. The
 * pages show it as partly on (a pack's box: the mixed mark). */
int portSetupPartly(int kind, int index, int* total);
/* Custom's settings: the i-th setting away from the setup now (portSetupNow's count), as its name, its value now
 * and the setup's, translated as portSetupSummary's tr; 0 past the last */
int portSetupAway(int i, char* name, int nameSize, char* now, int nowSize, char* want, int wantSize, int tr);
/* Custom's summary: the nearest setup, with what is only partly on, "Classic+, Original, Paper Mario 64 (partly)" */
void portSetupCustomSummary(char* out, int size, int tr);
/* one plain sentence of what the Start menu (and the world) will have with it (English) */
const char* portSetupTabsLine(const PortSetup* s);

/* Classic's values (Console-accurate mode's originals, console_accurate.cpp): every key a setup puts in place, with
 * Classic's value for it, into keys and values (up to max); returns how many */
int portSetupClassicValues(const char** keys, int* values, int max);

/* The Start menu's Modes and Multiplayer tabs: shown while something in them is on (src/window/win_root.c) */
int portSetupModesTabShown(void);
int portSetupMultiplayerTabShown(void);

/* --- Adventure setup's Style tiles (port/src/aurora/adventure_setup_aurora.c): Classic, Classic+ and Remake rules,
 * each a base and rules; the packs are kept as they are */
int portPresetCount(void);
const char* portPresetName(int i);
/* the style the settings are now (its base and rules, and nothing else differing), or -1 */
int portPresetNow(int* nearest, int* differ);
/* put in place with the packs as they are now; NULL when done, else why not (English) */
const char* portPresetUse(int i);

/* The Start menu's setup page, over the Settings tab (pause_presets_aurora.c) */
void portPresetsPageOpen(void);

#ifdef __cplusplus
}
#endif

#endif
