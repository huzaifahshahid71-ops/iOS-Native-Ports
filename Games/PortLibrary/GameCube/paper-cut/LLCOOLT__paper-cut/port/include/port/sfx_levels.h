#ifndef PORT_SFX_LEVELS_H
#define PORT_SFX_LEVELS_H
/* The game's own sound effects measured once on the player's device (port/src/common/sfx_levels_pc.c), so a sound
 * that takes one's place (the remake's, port/src/common/remake_sfx_pc.c) plays at the game's loudness from its very
 * first play. At the start, once the game's sounds are loaded and before anything plays, each sound effect is played
 * by MusyX into a mix no one hears, at its entry's volume and pitch, for up to SFX_LEVELS_MAX_MS, and its loudness
 * taken: the RMS of its loudest SFX_LEVELS_WINDOW_MS (the louder side, on the main mix, as the mixer measures a slot;
 * a whole chime's loudest part, not its first note, and a long tail doesn't count as louder). Kept in the user
 * folder (sfx_levels_game.txt) until the game's sound table changes; made only when the remake's sounds are on.
 * Measured behind the first start's stage in the "Preparing graphics" look (Remake sound effects, Preparing: n of
 * total and its bar; link_wait.h), on a thread of its own while the window keeps drawing and answering; any press
 * stops it (the sounds measured so far used, the rest learnt as they first play, measured again at the next start). */

#ifdef __cplusplus
extern "C" {
#endif

#define SFX_LEVELS_WINDOW_MS 250
#define SFX_LEVELS_MAX_MS 3000

/* pmario_sound.c, at the start (the last sound group loaded): reads the levels, or asks for them to be measured at
 * the next frame's start (portLinkLater; at once without a window) */
void portSfxLevelsScan(void);
/* sound list index i's loudness (0..32767 as an RMS level, at its entry's volume); 0 not measured, -1 measured and
 * silent */
float portSfxGameLevel(int i);
/* the same loudness of n frames of interleaved stereo at rate (louder side each frame, a loop from loopStart to
 * loopEnd followed when loopEnd > 0), for at most SFX_LEVELS_MAX_MS of it as played (rate * pitch frames a second) */
float portSfxLevelOf(const short* pcm, unsigned n, unsigned loopStart, unsigned loopEnd, double framesPerSecond);

#ifdef __cplusplus
}
#endif
#endif
