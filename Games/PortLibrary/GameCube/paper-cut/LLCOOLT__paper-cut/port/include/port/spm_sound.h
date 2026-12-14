#ifndef PORT_SPM_SOUND_H
#define PORT_SPM_SOUND_H

/* Super Paper Mario's own sound effects, from the linked disc's sound/wiimario_snd.brsar (port/include/port/spm.h),
 * read where it is at run time: nothing of it is copied, kept or shipped. port/src/common/spm_sound_pc.c reads the
 * archive (RSAR 1.1: SYMB, INFO, FILE), a wave sound's RWSD (1.2: its DATA note and WAVE info) and its DSP-ADPCM
 * wave (brstm_pc.c's decoder), and plays it through the port's mixer (port/src/aurora/ai_dtk.c,
 * port/src/headless/sdk/audio_pc.c) at the Settings' sound effect volume. Written from the public format notes only.
 *
 * What plays: the archive's WAVE sounds (910 on a US disc) and its SEQ sounds (SEQ_*, 323: an RSEQ sequence on an
 * RBNK bank's instruments, run by a small NW4R-style sequencer in the mixer: notes, waits, jumps/calls/loops, tracks,
 * programs, volume/expression/pan/bend/transpose, ADSR, variables and conditions; no fx sends, modulation or
 * portamento). A SEQ sound that idles in a loop (Tippi's _SEARCH_START1 / _NEAR1 / _POINT1, winds) plays until
 * portSpmSfxStop. STRM sounds (the music, spm_pc.c) are not played here: portSpmSfxPlay answers 0, so the caller's TTYD
 * fallback plays (pixl_sound_pc.c).
 *
 * Labels: the archive's own (SE3_F_SPIN_DASH1) or the game's (SFX_F_SPIN_DASH1, through sound/wiimario_snd.dat:
 * the names SPM's code uses; prefer these). Fleep's are SFX_F_MEKURI_DRAW1 / SFX_F_MEKURI_TURN1, Carrie's
 * SFX_F_NORIMONO_MOVE1, Piccolo's shine SFX_F_PIKKYORON_SHINE1, Tippi's SFX_F_SEARCH_* (SEQ). Each Pixl's own
 * (the archive's labels):
 *   Thoreau  SE3_F_NAGE_FIRLING1 (thrown), SE4_P_MARIO_THROW_NPC1 (the throw)
 *   Boomer   SE1_F_BOMB_SET1, SE1_F_BOMB_FUSE1 (loops), SE1_F_BOMB_FIRE1
 *   Slim     SE3_F_SLIT_TURN1, SE3_F_SLIT_RETURN1
 *   Thudley  SE4_P_MARIO_HIPDROP1, SE4_P_MARIO_HIPDROP_ROLL1 (SPM runs Mario's own ground pound)
 *   Carrie   SE3_F_NORIMONO_MOVE2 (loops)
 *   Fleep    SFX_F_MEKURI_DRAW1 (sound 7), SFX_F_MEKURI_TURN1 (SE4_F_MAWASU_ROUND1)
 *   Cudge    SE4_F_HAMMER_SWING1, SE4_F_HAMMER_HIT1
 *   Dottie   SE3_F_MINI_SYUKUSYO1 (shrink), SE3_F_MINI_KAKUDAI1 (grow)
 *   Barry    SE3_F_COUNTER_TURN1, SE3_F_COUNTER_REBOUND1
 *   Dashell  SE3_F_SPIN_DASH1
 *   Piccolo  SE3_F_PIKKYORON_MARIO1 / _PEACH1 / _KUPPA1 / _LUIGI1 (the song, by who plays it), SE4_F_PKYO_SHINE1
 *   Tippi, Tiptron  SEQ_SE4_F_SEARCH_START1 / _NEAR1 / _POINT1 / _DESIDE1 / _END1 (SEQ; START/NEAR/POINT loop:
 *                   stop them) */

#ifdef __cplusplus
extern "C" {
#endif

/* The archive read (linked, and its SYMB/INFO parse): 1. Main thread; cheap after the first call. */
int portSpmSfxReady(void);
/* Its sounds: count, label of i, i of label (-1 none), kind of i (1 SEQ, 2 STRM, 3 WAVE; 0 unknown) */
int portSpmSfxCount(void);
const char* portSpmSfxName(int i);
int portSpmSfxFind(const char* label);
int portSpmSfxKind(int i);
/* 1 if label is a sound this plays (a WAVE sound whose wave decodes, a SEQ sound whose bank and waves load) */
int portSpmSfxPlayable(const char* label);

/* Plays label once (a looping wave loops until portSpmSfxStop). vol 0-127 (scaled by the sound's own volume, the
 * game's own volume for an SFX_ name and the Settings' sound effect volume; asked again within two frames of its
 * last start, the one playing is all: its handle), pan 0-127 (64 centre), pitch a rate factor (1 as is). A handle (> 0), or 0 if it
 * can't (not linked, no such label, a STRM sound, a bad wave or bank, eight sequences at once): then play the TTYD fallback. Main thread. */
int portSpmSfxPlay(const char* label, int vol, int pan, float pitch);
/* Changes a playing sound's volume/pan (e.g. following a position) */
void portSpmSfxSet(int handle, int vol, int pan);
/* Stops it (a 10 ms fade). 0 handle: every SPM sound. */
void portSpmSfxStop(int handle);
/* A wave sound's longer fade-out (ms; at least the stop's 10 ms): a voice handing over to the next one */
void portSpmSfxFadeOut(int handle, int ms);
/* 1 while it plays */
int portSpmSfxPlaying(int handle);
/* 1 if it plays until stopped: a looping wave, or a sequence still going (they idle in a loop) */
int portSpmSfxLoops(int handle);
/* Forgets the archive and its decoded waves (the link changed). Main thread. */
void portSpmSfxReset(void);

/* The mixer (audio thread): adds the playing sounds to frames of interleaved stereo at 32 kHz */
void portSpmSfxMix(short* out, unsigned frames);

#ifdef __cplusplus
}
#endif

#endif
