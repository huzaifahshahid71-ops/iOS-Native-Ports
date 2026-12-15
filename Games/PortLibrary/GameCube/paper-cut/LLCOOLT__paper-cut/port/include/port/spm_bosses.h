#ifndef PORT_SPM_BOSSES_H
#define PORT_SPM_BOSSES_H

/* Super Paper Mario's bosses in Star Haven (port/src/aurora/spm_bosses_aurora.c; the setting "spm_bosses", on by
 * default, tagged Experimental; Games and mods > Super Paper Mario). With the player's own Super Paper Mario linked
 * (port/include/port/spm.h), eight of its bosses wait in Star Haven (pm64_haven_aurora.c's room, open with this on
 * even without a Paper Mario 64 ROM), one more after each chapter: Fracktail, O'Chunks, Francis, Mimi, Mr. L (and his
 * Brobot), Dimentio, Bonechill, and Count Bleck after the last. Talk to one for a turn-based fight on Rogueport's
 * underground stage, a design
 * of Paper Cut's own (their Super Paper Mario fights are platforming: nothing of that game's code or data is used),
 * drawn from the linked disc's own models (portSpmModelInstall), with their own sounds and battle themes from it.
 * A loss is no Game Over; the first win of each gives a badge (GSW SPM_BOSSES, save_words.h), every win its coins
 * and Star Points. Off online and in replays. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the bosses, by their bit in GSW SPM_BOSSES (the first three are 0.6.x's first version's); each one's first win
 * frees its Pixls (spm.h portSpmPixlJoinByBoss) */
enum {
    PORT_SPMB_OCHUNKS, PORT_SPMB_MIMI, PORT_SPMB_DIMENTIO, PORT_SPMB_FRACKTAIL, PORT_SPMB_FRANCIS, PORT_SPMB_MRL,
    PORT_SPMB_BONECHILL, PORT_SPMB_BLECK, PORT_SPMB_COUNT
};
/* boss's first win on this file (spm_pixl_party_pc.c: common code, no Aurora needed) */
int portSpmBossBeaten(int boss);

/* the setting on, Super Paper Mario linked, not online or in a replay */
int portSpmBossesOn(void);
/* portSpmBossesOn and the story far enough for Star Haven (chapter 1): pm64_haven_aurora.c opens the room for it */
int portSpmBossesHaven(void);
/* start-up (pm64_media_aurora.c): the texts, the room's hooks */
void portSpmBossesInit(void);
/* music_pc.c: while one of these fights starts, its battle track (BGM id) as the linked disc's own boss theme
 * ("spm:<path>", what portSpmMusicOpen takes) and its name; 0: the game's */
int portSpmBossMusicFor(int id, char* path, size_t pathSize, char* name, size_t nameSize);
/* win_log.c's Tattle card: unit type kind is one of these bosses in its fight now (its card shows its name alone,
 * not the stand-in unit type's number) */
int portSpmBossTattleCardIs(int kind);

#ifdef __cplusplus
}
#endif

#endif
