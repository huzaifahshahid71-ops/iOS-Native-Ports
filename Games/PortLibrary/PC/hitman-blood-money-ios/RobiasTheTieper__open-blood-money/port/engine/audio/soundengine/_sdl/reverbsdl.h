#ifndef OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_REVERBSDL_H
#define OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_REVERBSDL_H

#include "openblood/engine_types.h"

// Room reverb for the SDL mixer (docs/development/port/sound-and-movies.md, "Room
// reverb"). The PS2 game never used the SPU2 effect unit; the PC release gives
// every room an EAX 3 listener environment, stored as a RoomEffect object in
// the scene's .SND file. This unit is an algorithmic reverb driven by those
// settings.

// One RoomEffect's EAX 3 listener properties, in EAX units: levels in mB
// (hundredths of a decibel), times in seconds, sizes in metres.
struct SRoomEffectSDL {
    int32 lEnvironment;
    float fEnvironmentSize;
    float fEnvironmentDiffusion;
    int32 lRoom;
    int32 lRoomHF;
    int32 lRoomLF;
    float fDecayTime;
    float fDecayHFRatio;
    float fDecayLFRatio;
    int32 lReflections;
    float fReflectionsDelay;
    int32 lReverb;
    float fReverbDelay;
    float fEchoTime;
    float fEchoDepth;
    float fModulationTime;
    float fModulationDepth;
    float fAirAbsorptionHF;
    float fHFReference;
    float fLFReference;
    float fRoomRolloffFactor;
    uint32 lFlags;
};

// A room without PC data: a small, fairly damped indoor room.
const SRoomEffectSDL &ReverbDefaultIndoorRoom();

// Clears the delay lines, so no tail carries over (scene change, movie).
void ReverbReset();

// The environment to move towards: pRoom blended with pNeighbour by fMorph
// (0 for pRoom alone, up to 0.5 in an open exit). A null room is dry: it
// keeps the other side's character at no level, so the reverb fades rather
// than changes. The reverb glides to a new target over about 150 ms.
void ReverbSetTarget(const SRoomEffectSDL *pRoom, const SRoomEffectSDL *pNeighbour, float fMorph);

// Adds the reverb of the wet bus (interleaved stereo, in S16 sample units) to
// the 32-bit mix. lFrames is at most REVERB_MAX_FRAMES.
enum { REVERB_MAX_FRAMES = 4096 };
void ReverbProcess(const float *pWet, int32 *pMix, uint32 lFrames);

// The send of a positional source fDistance metres away whose level is full
// up to fMinDistance metres, relative to that level, as the PC's EAX sources
// have it (room rolloff, EAXBUFFERFLAGS_ROOMAUTO). It follows the room the
// reverb is gliding to.
float ReverbSendGain(float fDistance, float fMinDistance);

// Whether the reverb has decayed to silence with a dry target, so the mixer
// may skip both the wet bus and ReverbProcess.
bool ReverbIsIdle();

#endif
