#ifndef OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_SOUNDSDL_H
#define OPENBLOOD_PORT_ENGINE_AUDIO_SOUNDENGINE__SDL_SOUNDSDL_H

#include "engine/audio/soundengine/sound.h"

class ZDllSoundSDL : public ZDllSound {
public:
    ZDllSoundSDL();
    virtual ~ZDllSoundSDL();
    virtual bool InstallSynthesizer();
    virtual void InstallWavesWait();
    virtual int32 IsDVDReady();
    virtual void SendDVDReadyRequest();
    virtual void SendDVDUnlockRequest();
    virtual bool SendCmdFrameBuffer();
    virtual void MuteAllWaves(float fFadeTime);
    virtual void AddSourceCommand(ZSoundObject *pSndObj, SStartSoundBase *pCmd);
    virtual void BuildFrame(LINKSORTREFTAB &rtPrioritized, REFTAB32 &rtStoppedSources, REFTAB32 &rtDeletedSources);
    virtual void AddListenerCommands();
    virtual void FreeSynth();
    virtual char *GetSynthCmdArray();
    virtual bool SynthModuleReady();
    virtual void ResetSynthReady();
    virtual void SignalSoundEngineReady();
    virtual bool FrameReady();
    virtual bool InstallWaves(int32 lSize, const char *pszFilename);
    virtual bool InstallWaveHeaders(int32 lSize, const char *pszFilename);
    virtual bool InstallStreamWaves(int32 lSize, const char *pszFilename);
    virtual void SetMasterVolume(int32 lVolume);
    virtual void SetFmvVolume(int32 lVolume);
    virtual void PopScene();

    void ReplyStreamStarted(uint32 lSoundRef, const struct SPcStreamEntry *entry);

    uint32 m_lReplySize;
};

// Called by the platform movie player: the synthesizer is silent while a
// cutscene owns the screen, and every voice resumes afterwards.
void SoundMoviePause(bool bPause);

// Writes 16-bit PCM samples as a WAV file (the sound and movie dumps). False
// when the file cannot be created.
bool SoundWriteWaveFile(const char *pszPath, const void *pPcm, uint32 lDataSize, uint32 lChannels, uint32 lRate);

// Custom mod audio playback (.wav from memory/ModVFS) mixed alongside game voices.
bool SoundModPlayWav(const void *pWavData, size_t lSize, float fVolume, bool bLoop, const char *pszEmitter = 0);
bool SoundModPlayWav3D(const void *pWavData, size_t lSize, float x, float y, float z, float fRange, float fVolume, bool bLoop, const char *pszEmitter = 0);
bool SoundModSetMusicLayer(const char *pszLayer, const void *pWavData, size_t lSize, float fTargetVolume, float fFadeSeconds);
void SoundModSetPitchScale(float fPitchScale);
// The game's sounds with their highs at fGainHF (1 is unchanged): a shelf above
// about 5 kHz, as OpenAL's low-pass filter's high-frequency gain, eased there over
// 0.05 s (Reprisal's Instinct mode, 0.67).
void SoundModSetHighGain(float fGainHF);
bool SoundModEmitterGain(const char *pszEmitter, float fVolume, float fSeconds, bool bStop);
// Moves the named voice to a world position (obm.audio.attach); a voice that
// was not positional becomes so. False when no such voice plays.
bool SoundModSetEmitterPos(const char *pszEmitter, float x, float y, float z);
void SoundModStopEmitters();
void SoundModStopAll();

#endif
