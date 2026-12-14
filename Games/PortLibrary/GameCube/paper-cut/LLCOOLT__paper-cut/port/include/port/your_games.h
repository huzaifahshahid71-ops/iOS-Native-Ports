#ifndef PORT_YOUR_GAMES_H
#define PORT_YOUR_GAMES_H

/* Your games (Games and mods > Your games; port/settings/features/your_games.cpp, docs/YOUR_GAMES.md): one page for
 * linking the player's own other games (their Paper Mario ROM, their Super Paper Mario, the folder they extracted
 * from their own copy of the Switch remake), a card each: what is linked, what it unlocks with each feature's state,
 * the pickers, and help when a pick can't be used. Each link keeps its own pickers and logic (pm64_link.cpp,
 * spm_link.cpp, music.cpp, remake_icons.cpp, remake_ui.cpp): these are their doors for the page. Everything is read
 * on this device only. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The old link sections (Link Paper Mario 64, Link Super Paper Mario, Link the Switch remake): a line and a button
 * there that opens Your games (id keeps the button's ImGui id apart) */
void portYourGamesPointer(const char* id);
/* The settings page (or the launcher's Settings tab) on Your games */
void portYourGamesOpen(void);
/* A section's heading just drawn (settings_ui.cpp): under Link your games in the launcher, where Play's page has the
 * pickers, the line that says so (first, over the section's own rows) */
void portYourGamesSectionLead(const char* section);

/* Paper Mario 64 (pm64_link.cpp; its picker, found ROMs and poll: port/include/port/pm64.h): the settings page's
 * words on the last try (translated; "" none), and Unlink (not while online: the words say so) */
const char* portPm64LinkMessage(void);
void portPm64LinkUnlinkNow(void);

/* Super Paper Mario (spm_link.cpp): its two pickers, their answers taken (each frame the page shows), the last try's
 * words (English, for portTr) and its code (PORT_SPM_LINKED, a WII_DISC_* or PORT_SPM_* code; -1 none yet) with what
 * was picked for it, what was found ready to link (NULL past the last), a link now, Unlink, and its music */
void portSpmLinkPickFolder(void);
void portSpmLinkPickFile(void);
void portSpmLinkWork(void);
const char* portSpmLinkOutcome(void);
int portSpmLinkLastCode(const char** path);
const char* portSpmLinkFound(int i);
void portSpmLinkNow(const char* path);
void portSpmLinkUnlinkNow(void);
void portSpmLinkSetMusic(int on);

/* Paper Mario: Sticker Star (ss_link.cpp): the same doors, its code a PORT_SS_* outcome (sticker_star.h) */
void portSsLinkPickFolder(void);
void portSsLinkPickFile(void);
void portSsLinkWork(void);
const char* portSsLinkOutcome(void);
int portSsLinkLastCode(const char** path);
const char* portSsLinkFound(int i);
void portSsLinkNow(const char* path);
void portSsLinkUnlinkNow(void);
void portSsLinkSetMusic(int on);

/* The Switch remake (music.cpp): its folder picker and the answer taken (gameFrame: in the game's frame, where the
 * link's notice is posted; else the page says it itself), why the picker couldn't show ("" none), the folder
 * check's words (English, for portTr), and the remake soundtrack (0 off, 1 everywhere, 2 in about half the areas) */
void portRemakeLinkPick(void);
void portRemakeLinkTake(int gameFrame);
const char* portRemakeLinkPickError(void);
const char* portRemakeLinkStatus(void);
int portRemakeLinkMusicUse(void);
void portRemakeLinkSetMusicUse(int use);

/* Add a game (the launcher's one door for all four; your_games.cpp): a file or folder the player picked or dropped,
 * known by what is in it, never by its name:
 *  - Paper Mario: The Thousand-Year Door: a GameCube disc image (G8ME01, G8MJ01, G8MP01 and the demos), read as the
 *    launcher's disc list reads one;
 *  - Super Paper Mario: the Wii disc's game ID R8P* (an RVZ or WIA file, a folder Dolphin extracted; a plain .iso or
 *    .wbfs is known by its header's ID, never decrypted, and said to need converting);
 *  - Paper Mario 64: the N64 header's game code NMQ*, in any byte order (.z64, .n64, .v64);
 *  - the Switch remake: the folder extracted from it, known by its folders (sound, ui, character, map).
 * Each is then linked by its own link's code (spm_link.cpp, pm64_link.cpp, music.cpp's folder); a disc of the game is
 * the caller's to list. Read on this device only. */
enum {
    PORT_GAME_NONE,  /* not one of them (or unreadable) */
    PORT_GAME_TTYD,  /* the game's disc: the caller adds it to its list */
    PORT_GAME_SPM,
    PORT_GAME_PM64,
    PORT_GAME_REMAKE,
    PORT_GAME_PENDING, /* a folder, looked at and linked behind the link's stage at the next frame (link_wait.h):
                          portYourGamesAddMessage says what it was once it's done */
};
struct PortVersionInfo;
typedef struct PortGameFound {
    int kind;    /* PORT_GAME_* */
    int plain;   /* Super Paper Mario as a plain (encrypted) .iso/.wbfs: known, can't be linked */
    int partial; /* some of the remake's folders, not the right one (kind PORT_GAME_NONE) */
    int n64;     /* an N64 ROM (its boot word, in any byte order), Paper Mario's or another game's */
    int pm64;    /* Paper Mario 64's release (PM64_*) */
    char id[8];  /* the disc's game ID, when known ("" not) */
    const struct PortVersionInfo* ttyd; /* the game's release (NULL: not the game) */
} PortGameFound;
/* What path is (opened and read a little: not every frame); the kind */
int portYourGamesIdentify(const char* path, PortGameFound* out);
/* path identified, then linked by its own link (a disc of the game only identified: the caller lists it); the kind.
 * Logs "[add a game] ..." and leaves a plain sentence for portYourGamesAddMessage. A folder (Android's picker gives a
 * whole tree to list) and a link that reads a while (Super Paper Mario, the remake's files) are done behind the
 * link's stage at the next frame (PORT_GAME_PENDING for a folder; its sentence, state 2, until then). */
int portYourGamesAdd(const char* path);
/* Each frame the launcher shows (a Paper Mario 64 ROM is read on a thread): the last Add's sentence, translated (""
 * none yet), and its state: 1 linked or added, 0 not (the sentence says why), 2 still working */
const char* portYourGamesAddMessage(int* state);
/* The sentence cleared (another action on the page) */
void portYourGamesAddClear(void);

#ifdef __cplusplus
}
#endif

#endif
