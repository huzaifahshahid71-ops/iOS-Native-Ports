#ifndef PORT_NOSTALGIC_H
#define PORT_NOSTALGIC_H

/* Nostalgic Tunes (ballot #75; port/src/common/nostalgic_pc.c): a badge that puts the disc's own music back while
 * it is worn, as the remake's badge of that name does. With another game's soundtrack on (Audio > Soundtrack: the
 * remake's, Paper Mario 64's, Super Paper Mario's, another Paper Mario's), Dazzle in Rogueport's underground adds it
 * to his Star Piece list, free (his own 15 badges take every Star Piece the game has: a price would leave one of them
 * out of reach), one a file. Worn (0 BP), every track plays as the disc has it: no other soundtrack, no music
 * folder files; a boss's own theme from a linked game (a Paper Mario 64 or Super Paper Mario boss) still plays.
 * Taken off, the soundtrack chosen is back at once (music_pc.c's settings signature). Its switch: "nostalgic_tunes"
 * (Audio > Soundtrack, on by default): off, Dazzle doesn't offer it and a badge worn does nothing. Not offered
 * online or in a replay (each player's music is their own; the badge never crosses: it is a Paper Cut item).
 * Tests: $TTYD_NOSTALGIC=wear puts one on (the file's first field frame); logs "[nostalgic] ...". */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_BADGE_NOSTALGIC 0x16C /* past the Paper Cut badge set (port/battlex.h), before the badge maker's */

/* the switch is on (Audio > Soundtrack, "Nostalgic Tunes") */
int portNostalgicOn(void);
/* another game's soundtrack is the one chosen (Audio > Soundtrack) */
int portNostalgicOtherSoundtrack(void);
/* the badge is worn now, with its switch on: the disc's music plays */
int portNostalgicWorn(void);
/* Dazzle offers it now: the switch on, another soundtrack chosen, not owned yet, not online or in a replay */
int portNostalgicOffered(void);
/* its item table entry (battlex_pc.c portItemsInit) */
void portNostalgicFill(void);
/* once a game frame (field): $TTYD_NOSTALGIC's test, and the worn state's change logged */
void portNostalgicFrame(void);
/* Its icon of its own, PORT_ICON_NOSTALGIC: Attack FX R's frame (portNostalgicIconBin: that badge's icon id; any
 * other id as it is), its picture Attack FX R's in an old photograph's sepia (portNostalgicIcon, from the game's
 * own texture of it, gameTex fmt w x h: a w x h GX RGBA8 texture; NULL another id or a format it can't read). The
 * UI vet: the two badges looked the same */
#define PORT_ICON_NOSTALGIC 0x7E70
unsigned portNostalgicIconBin(unsigned iconId);
const void* portNostalgicIcon(unsigned iconId, const void* gameTex, int gameFmt, int gameW, int gameH, int* w, int* h);

#ifdef __cplusplus
}
#endif

#endif
