#ifndef PORT_COOP_MOBJ_HIT_H
#define PORT_COOP_MOBJ_HIT_H

/* A co-op character's hit on a map object (port/src/common/coop_mobj_hit_pc.c): player 2's (or 3's, 4's) B and
 * Brothers mode's Luigi (his hammer, his head from below). The object is hit as Mario's own A, hammer or jump would
 * hit it: its kind's main function runs its sequence with its own checks (a chest's talk, the key picked, then the
 * opening; a switch's press), never its script on its own. A pair worked together (a timer switch's two switches)
 * is Mario's and his partner's puzzle and is never hit by one.
 *
 * Before 0.6.0 these ran the object's script directly: Hooktail Castle's black chest took the Black Key and stayed
 * shut (a softlock), and Petal Meadows' timer switch opened the way to the castle from the start, past Shhwonk
 * Fortress and Koops's joining (Cherry, Discord 2026-11-19). */

#ifdef __cplusplus
extern "C" {
#endif

struct MapObjectEntry;

enum {
    PORT_COOP_HIT_ANY = 0, /* B: what the object takes, Mario's A in front of it first, then a hammer, then from below */
    PORT_COOP_HIT_HAMMER = 1,
    PORT_COOP_HIT_BELOW = 2,
};

/* the hit kind (a MOBJ_HIT_* flag) that object m takes for a co-op hit of this kind; 0 none (not in use, no
   such hit, a pair, already hit) */
int portCoopMobjHitKind(const struct MapObjectEntry* m, int kind);
/* hit m that way (who: "player 2's character", "Luigi", for the log); 1 when it was */
int portCoopMobjHit(struct MapObjectEntry* m, int kind, const char* who);

/* gon_06's init, before its black chest is placed (CALL(portEvtBlackKeyBack)): a file left by that softlock (the
 * Black Key's chest in gon_07 opened, the black chest still shut, the story before the Paper Curse, and neither the
 * key nor the curse in the bag) gets the Black Key back, so the chest can be opened. Not on an open-world or
 * Archipelago file (their chests hold the seed's items), an online guest's game (the host's file is the world) or a
 * replay. */
struct EventEntry;
int portEvtBlackKeyBack(struct EventEntry* event, int isFirstCall);
/* gon_06's init too (CALL(portEvtKoopsBack)), and hei_00's (its init, and as its timer switch opens the way): a file
 * whose way to the castle opened before Koops joined (a co-op B on one of Petal Meadows' timer switches before
 * 0.6.0, Sprint reaching the second switch in time before 0.7.0; the letter scene only lends him) gets Koops into
 * the party: the story from Opening the Path to chapter 2, Koops never joined. Same exceptions as the key. */
int portEvtKoopsBack(struct EventEntry* event, int isFirstCall);
/* the same check as a save loads (practice_pc.c portPracticeFileLoaded: the file select, a save warp), so a file
   left that way has Koops back wherever it was saved */
void portKoopsBackFileLoaded(void);

#ifdef __cplusplus
}
#endif

#endif
