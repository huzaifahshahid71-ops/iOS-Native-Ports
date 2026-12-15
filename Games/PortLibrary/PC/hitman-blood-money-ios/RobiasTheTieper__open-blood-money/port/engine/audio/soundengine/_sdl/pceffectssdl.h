#ifndef OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_PCEFFECTSSDL_H
#define OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_PCEFFECTSSDL_H

// The PC release's banked sound effects for the PS2 game (pc_sound_effects;
// docs/development/port/pc-assets.md, "Sound effects").
//
// A PS2 scene's banked waves (footsteps, impacts, doors, weapons, the menu
// sounds) are SPU ADPCM at 8 to 22 kHz. The PC scene has the same sounds as
// IMA ADPCM or 16-bit PCM at up to 44.1 kHz, the PS2's being decimated copies
// of them, and some longer (the weapon shots, which the PS2 cut short). When
// the setting is on and a PC install is set, each PS2 scene's Wave table is
// paired with the PC scene's (pcdata/pcsoundmap.h), and a banked PS2 wave
// with a PC partner is decoded from the PC bank instead.

#include "openblood/engine_types.h"

class ZDllSound;

// Decodes a banked wave of the PS2 bank for the check of a pair made by
// position: S16 mono, SDL_malloc'd. Returns 0 when it cannot.
typedef int16 *(*PcEffectsDecodePs2Fn)(uint32 lHeaderOffset, uint32 *plFrames, uint32 *plRate);

// Pairs the scene the engine has just installed: its packed sound data
// (pSound's Wave table), its wave header table and its bank, with the PC
// scene of pszWaveHeaderFile. Waves paired by position are checked by their
// sound, and a checked pair whose PC wave is longer or shorter gives the PS2
// Wave record the PC duration, so the engine keeps the source for as long as
// the PC wave plays. Logs the coverage. Does nothing when the setting is off,
// no PC install is set or the scene data is the PC's own.
void PcEffectsInstall(ZDllSound *pSound, const char *pszWaveHeaderFile, const uint8 *pPs2Whd, uint32 lPs2WhdSize,
    PcEffectsDecodePs2Fn pfnDecodePs2);

// The PC wave paired with the PS2 record at lHeaderOffset, decoded:
// interleaved S16, SDL_malloc'd. False when the record has no PC partner or
// it does not decode; the PS2 wave then plays.
bool PcEffectsDecode(uint32 lHeaderOffset, int16 **ppPcm, uint32 *plFrames, uint32 *plRate, uint32 *plChannels,
    const char **ppszName);

void PcEffectsShutdown();

#endif
