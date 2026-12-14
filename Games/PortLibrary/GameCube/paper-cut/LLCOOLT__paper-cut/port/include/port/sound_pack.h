#ifndef PORT_SOUND_PACK_H
#define PORT_SOUND_PACK_H

/* Sound packs (docs/MODDING.md "Sound packs"; port/src/common/sound_pack_pc.c): a mod's sounds/ folder replaces
 * the game's sound effects by name, as its textures/ folder replaces pictures. sounds/SFX_MARIO_JUMP1.wav plays
 * wherever the game plays SFX_MARIO_JUMP1 (the names the randomizer's sound editor lists; any case; subfolders are
 * fine, the file's own name is what counts). The game's own sound still runs, silent, so its timing and everything
 * that waits on it are the same; the file plays at the game's volume, pan and distance for it, under the Sound
 * effects (or Ambience) volume. The higher mod in the list wins where two replace one sound.
 *
 * The files are checked as they are first played: WAV (PCM 8, 16, 24 or 32 bits, or 32-bit float), mono or stereo,
 * any rate (made the mixer's 32 kHz), at most 30 seconds; a loop from the file's own "smpl" loop points, else once.
 * One too loud is made quieter (its peak to -1 dB, its loudness no louder than the game's loud effects); a file that
 * can't be played is named in the log and the game's own sound plays instead.
 *
 * Sound only: online and in replays each player hears their own mods. */
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The mods' side (port/mods/mods.cpp): has(name) says whether a mod on has a sound for the game's sound name (fast:
 * every sound the game plays asks); read(name, &size) its file's bytes (malloc'd; the caller frees), or NULL.
 * generation changes whenever the mods are read again (the sounds read before are dropped). */
typedef struct PortSoundPackSource {
    int (*has)(const char* name);
    unsigned char* (*read)(const char* name, size_t* size);
    unsigned generation;
} PortSoundPackSource;
void portSoundPackSetSource(const PortSoundPackSource* source);

/* Game thread, pmario_sound.c (as port/include/port/remake_sfx.h's): the sound name queued on effect slot (0..39)
 * with serial; nonzero when a mod's sound takes it (then Paper Mario 64's and the remake's aren't asked) */
int portSoundPackArm(int slot, unsigned serial, const char* name);
/* as the slot's sound starts, in category cat: PORT_MIX_SILENT when the pack's sound took it (it starts now) */
int portSoundPackCategory(int slot, unsigned serial, int cat);
/* each frame, a live slot's volume (0-127) and pan (0-127) */
void portSoundPackSlot(int slot, unsigned serial, int volume, int pan);
/* the slot's sound was stopped (psndSFXOff) */
void portSoundPackOff(int slot);
/* Audio thread: adds the packs' sounds to frames stereo 32 kHz frames */
void portSoundPackMix(short* out, unsigned frames);
/* tests and the Mods page: how many sounds the mods on replace (-1 not known yet), and the last one played */
int portSoundPackPlayed(void);

#ifdef __cplusplus
}
#endif

#endif
