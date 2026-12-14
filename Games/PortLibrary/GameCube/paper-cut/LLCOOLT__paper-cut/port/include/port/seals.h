#ifndef PORT_SEALS_H
#define PORT_SEALS_H

/* Challenge seals (the setting "challenge_seals", on by default; Experimental "challenge_seals";
 * port/src/aurora/seals_aurora.c, Aurora builds).
 *
 * Challenges had no record. Now finishing a chapter, beating a boss or finishing the story with a challenge rule
 * on (One-hit KO, No items in battle, restricted guarding, harder attack commands, a hardcore file, the Hard
 * difficulty) held from the chapter's start (the story's: from the new game) stamps a seal on the file: a notice
 * names the rules, the achievements' plaques hold it (the trophy room's wall, the Journal's Progress), and the
 * file select's card shows "Seals: N". A rule turned off part way loses that chapter's seal; a chapter not seen
 * begun (a save from before, a story jump) earns none. A rule set shared as a code sets the same rules, so it
 * shares the seals it earns. Draw and record only: the game's state is untouched. */

#ifdef __cplusplus
extern "C" {
#endif

/* the frame hook (battlex_aurora.c, beside the Scrapbook's) */
void portSealsInit(void);
/* the file select: slot 0-3's seals (chapters, bosses and the story), from its record; 0 with the setting off */
int portSealsCount(int slot);

#ifdef __cplusplus
}
#endif

#endif
