#ifndef OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_ROOMEFFECTSDL_H
#define OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_ROOMEFFECTSDL_H

#include "engine/audio/soundengine/_sdl/reverbsdl.h"
#include <stddef.h>

// The PC release's per-room reverb settings. Every PC scene zip holds the
// scene's packed sound data (.SND), whose RoomEffect objects carry an EAX 3
// environment and, just before each object, its resource name
// ("audio:roomeffects/m00/m00_loc_ins_centrebuilding/m00_poker_room_01#roomeffect").
// The last part of that name is the name of the room it belongs to, which the
// PS2 scene's ZROOM has too; the PS2 .SND keeps no usable RoomEffects.

// Names the scene whose rooms are looked up next, by the PS2 wave header
// table the engine installed ("host0:SCENES\M06\M06_Main.whd"). The PC data is
// read on the first lookup.
void RoomEffectsSetScene(const char *pszWaveHeaderFile);
// The PC room effect named like the room, or 0.
const SRoomEffectSDL *RoomEffectsFind(const char *pszRoomName);
// The table position of the first entry named like the room, or -1.
int32 RoomEffectsIndexOf(const char *pszRoomName);
// The scene's RoomEffect table in its own order: about one entry per room
// that has an audio environment, in descending ZROOM::m_lSoundGraphId order.
// Rooms that share an effect have entries pointing to one object, named after
// the first of them, so the order is what assigns the others (the caller
// checks it against the names). *ppszRoom is "" for an unnamed object.
uint32 RoomEffectsCount();
const SRoomEffectSDL *RoomEffectsAt(uint32 lIndex, const char **ppszRoom);
void RoomEffectsShutdown();

// The PC scene of a PS2 scene, for the PC data the sound DLL takes from it
// (room effects here, banked sound effects in pceffectssdl.cpp).
//
// The PC install's zip of the PS2 scene whose wave header table is
// pszWaveHeaderFile ("host0:SCENES\M06\M06_Main.whd"). The ISO keeps 8.3
// names, so "M00_ALBI" is the PC's "M00_albino.ZIP": a PC name matches when it
// is the PS2 name or, for an eight-character PS2 name, starts with it. False
// when no PC install is set or it has no such scene.
bool PcSceneZipPath(const char *pszWaveHeaderFile, char *pszZip, size_t lZipSize);
// The file beside the zip with its stem and pszExtension (".whd"), ignoring
// case: the PC keeps a scene's .WHD and .WAV loose next to its zip.
bool PcSceneSiblingPath(const char *pszZip, const char *pszExtension, char *pszPath, size_t lPathSize);
// The first member of the zip whose name ends in pszSuffix, inflated; free
// with SDL_free.
uint8 *PcSceneZipMember(const char *pszZip, const char *pszSuffix, uint32 *plSize);

#endif
