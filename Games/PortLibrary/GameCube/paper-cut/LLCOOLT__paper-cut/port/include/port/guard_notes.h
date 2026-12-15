#ifndef PORT_GUARD_NOTES_H
#define PORT_GUARD_NOTES_H

/* Guard notes in the Tattle Log (port/src/common/guard_notes_pc.c, ballot 2 #9). Once Goombella has tattled a foe,
 * its card in the Journal's Tattle Log gets a page of notes beside it: each move of that foe you've seen it use on
 * Mario or the partner, with its damage (the most a hit of it has done), whether it can be Superguarded (and
 * whether a Superguard hits back), its element and the status it can leave, and how your guards against it went
 * (guarded and Superguarded of its hits). It fills in from your own fights: a move never seen isn't listed, so
 * nothing is spoiled. Hooktail's bite or the Shadow Queen's hands become something to study.
 *
 * The moves are told apart by their weapons' numbers (portGuardNotesSignature), named by tools/port/
 * gen_guard_notes.py's table (guard_notes_gen.c, the decomp's units and tools/port/guard_notes_names.txt: the
 * game never names its foes' moves, so the names are Paper Cut's own); a move the table hasn't (a remix's copy, a
 * mod's foe) is described by its kind ("An attack", "A fire attack"). What was seen is the device's, in
 * <user>/guard_notes.txt (as the dojo's results), never the save's: it reads the same on every file, and a card
 * only opens once that file's Goombella has tattled the foe.
 *
 * The setting "guard_notes" (Accessibility > Action commands; on by default), Experimental (labs "guard_notes").
 * The dojo's boss attacks (port/include/port/dojo.h) list the bosses' moves from these notes. */

#ifdef __cplusplus
extern "C" {
#endif

/* guard_notes_gen.c's rows: a foe kind's move by its weapon's signature */
typedef struct PortGuardNoteName {
    short kind;         /* BattleUnitType */
    unsigned signature; /* portGuardNotesSignature */
    const char* name;   /* English, a portTr key */
} PortGuardNoteName;
extern const PortGuardNoteName gPortGuardNoteNames[];
extern const int gPortGuardNoteNamesCount;

struct BattleWeapon;
struct BattleUnit;
struct BattleUnitPart;

/* the weapon's signature (gen_guard_notes.py's fnv over the same numbers) */
unsigned portGuardNotesSignature(const struct BattleWeapon* weapon);
/* the move's English name for a foe kind, or NULL when the table hasn't it */
const char* portGuardNotesName(int kind, unsigned signature);

/* --- the game's calls --- */
/* BattleCheckDamage: attacker's weapon about to hit target (a hit of a move on Mario's side is noted) */
void portGuardNotesHit(struct BattleUnit* attacker, struct BattleUnit* target, struct BattleUnitPart* part,
                       struct BattleWeapon* weapon);
/* the hit's guard as judged (0 none, 1 a guard, 2 a Superguard) */
void portGuardNotesGuard(struct BattleUnit* attacker, struct BattleUnit* target, int guard);
/* BattleEnd: what was seen is written to the file */
void portGuardNotesBattleEnd(void);
/* a retried battle (portBattleRetryLoaded): the hit being judged is forgotten (the notes stay) */
void portGuardNotesRetried(void);

/* --- the notes --- */
int portGuardNotesOn(void);
/* a foe kind's seen moves (the Tattle Log's kind: battleGetUnitMonosiriPtr's entries share theirs) */
typedef struct PortGuardNote {
    int kind;
    unsigned signature;
    const char* english; /* its name (English), or NULL: describe it */
    int damage;          /* the most a hit has done (before guards), -1 none seen (a status move) */
    int superguard;      /* the weapon's superguardsAllowed (0 no; 1 and a counter; 2-4 no counter), -1 unguardable */
    int element;         /* BattleWeaponElement */
    int status;          /* the status it can leave (PORT_GUARD_NOTE_ST_*), 0 none */
    int hits, guarded, superguarded;
} PortGuardNote;
enum {
    PORT_GUARD_NOTE_ST_NONE,
    PORT_GUARD_NOTE_ST_SLEEP,
    PORT_GUARD_NOTE_ST_STOP,
    PORT_GUARD_NOTE_ST_DIZZY,
    PORT_GUARD_NOTE_ST_POISON,
    PORT_GUARD_NOTE_ST_CONFUSE,
    PORT_GUARD_NOTE_ST_ELECTRIC,
    PORT_GUARD_NOTE_ST_BURN,
    PORT_GUARD_NOTE_ST_FREEZE,
    PORT_GUARD_NOTE_ST_TINY,
    PORT_GUARD_NOTE_ST_ATK_DOWN,
    PORT_GUARD_NOTE_ST_DEF_DOWN,
    PORT_GUARD_NOTE_ST_ALLERGIC,
    PORT_GUARD_NOTE_ST_SLOW,
    PORT_GUARD_NOTE_ST_FRIGHT,
    PORT_GUARD_NOTE_ST_KO,
    PORT_GUARD_NOTE_ST_COUNT
};
/* the English word of a status (a portTr key) */
const char* portGuardNoteStatusName(int status);
/* how many moves of kind were seen, and the i-th (in the order first seen) */
int portGuardNotesCount(int kind);
int portGuardNotesGet(int kind, int i, PortGuardNote* out);
/* the same over every kind (the dojo's list of a boss's moves) */
int portGuardNotesAll(void);
int portGuardNotesAt(int i, PortGuardNote* out);
/* a note's name in the game's encoding for its window (its own, or its description) */
const char* portGuardNoteTitle(const PortGuardNote* n);
/* the same in UTF-8 for the settings page (the menu language) */
const char* portGuardNoteTitleUtf8(const PortGuardNote* n);

/* win_log.c, each frame a Tattle card stands open in the Journal: the notes' window beside it (kind: the card's) */
void portGuardNotesCard(int kind, float cardX, float cardY, int closing);
/* the Tattle card's input: L/R (or a click on the window's arrows) page through the moves; 1 when it used them */
int portGuardNotesCardInput(unsigned buttonTrg);

/* battle_damage.c: 1 while a boss's hit on everyone plays (its guard judged once for the party): the guard's clank
   and "Nice" sound once for the hit, not again on each target; 0 when it ends */
void portBattleGuardSoundOnce(int on);

#ifdef __cplusplus
}
#endif

#endif
