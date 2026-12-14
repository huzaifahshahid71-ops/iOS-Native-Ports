#ifndef PORT_RANDO_SEEDS_H
#define PORT_RANDO_SEEDS_H

/* The randomizer's finds and seeds (port/src/common/rando_finds_pc.c, the game's side; port/archipelago/
 * rando_tracker.cpp and ttyd_rando.cpp, the seed's; port/settings/features/rando_seeds.cpp, the pages).
 *
 * Importance colours (the setting "rando_importance", on by default; Experimental "rando_importance"): a place
 * the seed shuffled, found, gets a notice after the game's own "You got" window: its title tab says what the item
 * means for the seed (Needed to win: a key item or partner of the open world, a Shine Sprite of its hunt; Useful:
 * a badge, a Star Piece, a Shine Sprite; Filler: the rest), and its window is tinted to match, as Archipelago
 * colours its items (progression plum, useful blue, filler cyan, trap salmon). Archipelago's own items as they
 * come in get the same, by the flags the server sends.
 *
 * Seeds you've played (Experimental "seeds_played"): every save file played on a seed (the open world's stamp,
 * or the classic randomizer's run) is kept in <user>/randomizer/played.txt: the day first played, its permalink,
 * the file, how far it got (chapters done, Crystal Stars, the end) and the file's play time. The Randomizer page
 * lists them, newest first; one press puts a seed's settings in place to play again, another copies its code. */

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_RANDO_FILLER = 0, PORT_RANDO_USEFUL = 1, PORT_RANDO_NEEDED = 2, PORT_RANDO_TRAP = 3 };

/* --- the finds (rando_tracker.cpp) --- */
/* the places of the seed in play found since the last call: their items (Archipelago ids) and kinds (PORT_RANDO_*);
 * how many (at most max). The first call for a seed or after portRandoFindsForget reports none (what was found
 * before is not new). */
int portRandoNewFinds(long long* items, int* kinds, int max);
/* a file loaded (or the title): nothing found so far is new */
void portRandoFindsForget(void);
/* the game's item an Archipelago item gives (0: none of the game's) */
int portRandoGameItem(long long item);
/* the item's Archipelago name (English): for a find with no game item of its own (a partner, a coin bundle) */
const char* portRandoItemApName(long long item);
/* the importance notice (rando_finds_pc.c): kind PORT_RANDO_*, name in UTF-8 (the menu language's); queued */
void portRandoImportanceNotice(int kind, const char* name);
/* the setting on (and its Experimental tag) */
int portRandoImportanceOn(void);
/* the game's frame (system.c) */
void portRandoFindsFrame(void);

/* --- the seeds played (rando_tracker.cpp) --- */
typedef struct PortRandoPlayed {
    char first[16];  /* the day first played, YYYY-MM-DD (local) */
    long long last;  /* when last played (seconds since 1970) */
    char link[100];  /* its permalink */
    int open;        /* Paper Cut's open world (else the classic randomizer) */
    int slot;        /* the save file, 1..4 (0 unknown) */
    int chapters;    /* chapters done */
    int stars;       /* Crystal Stars held */
    int finished;    /* the Shadow Queen beaten */
    int seconds;     /* the file's play time */
} PortRandoPlayed;
#define PORT_RANDO_PLAYED_MAX 60
int portRandoPlayedCount(void);
/* newest first; 0 past the end */
int portRandoPlayedAt(int i, PortRandoPlayed* out);
/* the game's: the entry of (link, slot) updated (how far, the time, last played) or added */
void portRandoPlayedNote(const PortRandoPlayed* now);
/* the seed in play as a permalink ("" none: not randomized, an Archipelago file, a replay); open: 1 the open world */
const char* portRandoPlayedLink(int* open);

#ifdef __cplusplus
}
#endif

#endif
