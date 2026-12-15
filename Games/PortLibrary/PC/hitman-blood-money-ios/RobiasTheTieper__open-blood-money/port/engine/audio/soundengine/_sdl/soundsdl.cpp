// SDL sound backend.
//
// The PS2 game talks to an IOP synthesizer: the engine writes start/stop
// commands into a frame buffer and loads a per-scene wave bank (.WAV, PS2 SPU
// ADPCM) with a header table (.WHD). This unit replaces the synthesizer with a
// small software mixer: it loads the bank, decodes the wave a command names and
// mixes the active voices into an SDL audio stream.
//
// Two PC-release features are optional (docs/development/port/sound-and-movies.md): the
// streamed speech and music can come from the PC install's pc_eng.str
// (pcstreamsdl.cpp), and positional sounds can get the PC's per-room reverb
// (reverbsdl.cpp, roomeffectsdl.cpp). With both off the mix is the PS2 one.
//
// With pc_sound_effects the banked effects of a PS2 scene come from the PC
// scene's bank where the two scenes' Wave tables pair up (pceffectssdl.cpp).
//
// The unit also plays the PC release's own scene sound when the scene data is
// the PC's (docs/internals/formats/snd.md, "PC version"): the PC .WHD has the
// same records with the wave's name in front of each, banked waves are IMA
// ADPCM (format tag 0x11, decoded by pcdata/pcsound.cpp) or PCM, and streamed
// ones are entries of pc_eng.str, which the engine then installs as its stream
// file. Each record's format tag and the stream file's own header decide which
// decoder runs, so PS2 and PC data need no switch.
#include "engine/audio/soundengine/_sdl/soundsdl.h"
#include "engine/audio/soundengine/_sdl/pceffectssdl.h"
#include "engine/audio/soundengine/_sdl/pcstreamsdl.h"
#include "engine/audio/soundengine/_sdl/reverbsdl.h"
#include "engine/audio/soundengine/_sdl/roomeffectsdl.h"
#include "engine/system/_sdl/pcdata/pcsound.h"
#include "audiolib/audiotypes/audiotype_wave.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/_sdl/portbytes.h"
#include "engine/system/_sdl/portstring.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/audio/soundengine/soundgraph.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zroom.h"
#include "engine/system/sysfile.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <math.h>

extern ZSysFile *g_pSysFile;
extern ZSysInterface *g_pSysInterface;
extern ZEngineDataBase *g_pEngineData;

namespace {

enum {
    MOD_SOUND_VOICES = 16
};

struct SModSoundVoice {
    int16 *pPcm;
    uint32 lFrames;
    uint32 lChannels;
    double dPos;
    double dStep;
    float fVolume;
    float fTargetVolume;
    float fFadePerSec;
    bool bLoop;
    bool bActive;
    bool bPositional;
    float vPos[3];
    float fRange;
    char szLayer[32];
    char szEmitter[64];
    bool bStopping;
};

SModSoundVoice s_aModVoices[MOD_SOUND_VOICES];
float s_fModPitchScale = 1.0f;
// SoundModSetHighGain: the target, the gain now, and the low band's state.
static float s_fHighGainTarget = 1.0f;
static float s_fHighGain = 1.0f;
static float s_afHighShelfLow[2];
float s_vModListenerPos[3] = { 0.0f, 0.0f, 0.0f };
float s_mModListener[9] = { 1, 0, 0, 0, 1, 0, 0, 0, 1 };

bool DecodeWavToS16(const void *pWavData, size_t lSize, int16 **ppOutPcm, uint32 *plOutFrames,
    uint32 *plOutRate, uint32 *plOutChannels)
{
    if (!pWavData || lSize < 16)
        return false;
    SDL_IOStream *pIo = SDL_IOFromConstMem(pWavData, lSize);
    if (!pIo)
        return false;
    SDL_AudioSpec SrcSpec;
    Uint8 *pSrcBuf = 0;
    Uint32 lSrcLen = 0;
    bool bLoaded = SDL_LoadWAV_IO(pIo, true, &SrcSpec, &pSrcBuf, &lSrcLen);
    if (!bLoaded || !pSrcBuf || !lSrcLen || SrcSpec.freq <= 0 || SrcSpec.channels <= 0) {
        SDL_free(pSrcBuf);
        return false;
    }
    SDL_AudioSpec DstSpec;
    DstSpec.format = SDL_AUDIO_S16;
    DstSpec.channels = SrcSpec.channels >= 2 ? 2 : 1;
    DstSpec.freq = SrcSpec.freq;
    Uint8 *pDstBuf = 0;
    int lDstLen = 0;
    bool bConverted = SDL_ConvertAudioSamples(&SrcSpec, pSrcBuf, static_cast<int>(lSrcLen), &DstSpec, &pDstBuf, &lDstLen);
    SDL_free(pSrcBuf);
    if (!bConverted || !pDstBuf || lDstLen <= 0) {
        SDL_free(pDstBuf);
        return false;
    }
    *ppOutPcm = reinterpret_cast<int16 *>(pDstBuf);
    *plOutChannels = static_cast<uint32>(DstSpec.channels);
    *plOutRate = static_cast<uint32>(DstSpec.freq);
    *plOutFrames = static_cast<uint32>(lDstLen) / (DstSpec.channels * sizeof(int16));
    return *plOutFrames > 0;
}

void ModSoundSceneKey(char *pszOut, size_t lSize)
{
    pszOut[0] = 0;
    if (!g_pEngineData)
        return;
    const char *pszScene = g_pEngineData->GetSceneName();
    if (!pszScene)
        return;
    const char *pszBase = PortBaseName(pszScene);
    size_t n = 0;
    while (pszBase[n] && pszBase[n] != '.' && pszBase[n] != ';' && n + 1 < lSize) {
        pszOut[n] = static_cast<char>(SDL_tolower(static_cast<unsigned char>(pszBase[n])));
        n++;
    }
    pszOut[n] = 0;
}

enum {
    SYNTH_CMD_START_SOUND = 0x01,
    MIX_OUTPUT_RATE = 48000,
    MIX_VOICE_COUNT = 48,
    WAVE_CACHE_COUNT = 32,
    // Decoded music tracks run to tens of megabytes, so the cache is bounded
    // by size as well as by count.
    WAVE_CACHE_BYTES = 192 * 1024 * 1024,
    // The PC's music is 44.1 kHz stereo, up to 79.5 MB decoded per track
    // (M02_Wonderous), so PC streams get more room and a larger single-wave
    // limit than the PS2 record size check allows.
    WAVE_CACHE_BYTES_PC = 448 * 1024 * 1024,
    PC_WAVE_MAX_BYTES = 256 * 1024 * 1024,
    // PC stream frames decoded per game frame across all PC entries being
    // read: about two seconds of 44.1 kHz audio, some sixty times the rate the
    // entries play at 30 frames per second, and a few milliseconds of work.
    PC_STREAM_PUMP_FRAMES = 96000,
    // Audio kept queued ahead of the device (60 ms). The device's consumption
    // is the mixer's clock; mixing the wall-clock time since the last call
    // left a single game frame buffered and any jitter underran.
    MIX_TARGET_FRAMES = 2880,
    VOICE_FADE_FRAMES = 128,
    // EAX occlusion filter updates (MixVoices): every 64 samples.
    OCCLUSION_BLOCK = 64,
    SPU_BLOCK_SIZE = 16,
    // Streamed PCM entries are laid out in 0x1000-byte blocks; a voice entry
    // carries a LIP block at a fixed period among them.
    STREAM_BLOCK_SIZE = 0x1000,
    // A streamed entry is read in STREAM_PUMP_BYTES pieces: the first in the
    // frame it starts, the rest one piece per game frame while it plays.
    STREAM_PUMP_BYTES = 0x80000,
    // A 16-bit block of real near-silence has tiny samples; the table bytes of
    // a LIP block read as samples this large.
    LIP_BLOCK_MIN_PEAK = 0x1000
};

// The WHD record layout used by the PS2 bank. The header table is a series of
// 0x40-byte records; the packed .SND data stores the offset of the record that
// describes each wave. A PC record has the same layout (SWaveHeaderFields in
// pcdata/pcsound.h names its PC-only words).
struct SWaveHeaderRecord {
    uint32 lFlags;       // 0x00 (small: scene wave, 0x4f40c0: streamed)
    uint32 lEntry;       // 0x04
    uint16 wFormat;      // 0x08
    uint16 wDataInStreams; // 0x0a
    uint32 lRate;        // 0x0c
    uint32 lBits;        // 0x10 (4 = SPU ADPCM)
    uint32 lPcmSize;     // 0x14
    uint32 lSize;        // 0x18 compressed bytes
    uint32 lChannels;    // 0x1c
    uint32 lOffset;      // 0x20 data offset
    uint32 lSamples;     // 0x24 samples per channel
    uint32 lUnknown28;   // 0x28
    uint32 lUnknown2c;   // 0x2c
    uint32 lPad[4];      // 0x30
};

struct SDecodedWave {
    uint32 lHeaderOffset;
    int16 *pPcm;
    // Frames decoded so far; the whole wave once bComplete is set.
    uint32 lFrames;
    // Frames pPcm has room for: the expected length while a streamed entry is
    // still being read.
    uint32 lCapacityFrames;
    uint32 lRate;
    uint32 lChannels;
    uint32 lBits;
    bool bComplete;
    bool bStreamed;
    // The entry starts with a LIP chunk, so more LIP blocks follow at a fixed
    // period: block lLipPeriod, 2 * lLipPeriod, ... counting the first chunk
    // as block 0. The period is learnt from the first one.
    bool bCompact;
    uint32 lLipPeriod;
    uint32 lBlockIndex;
    // The part of a streamed entry still to be read.
    uint32 lSourceOffset;
    uint32 lSourceLeft;
    // A PC stream entry still being decoded; null for PS2 data.
    SPcStreamReader *pPcReader;
    const SPcStreamEntry *pLipEntry;
    SDecodedWave *pNext;
};

struct SVoice {
    bool bActive;
    bool bPaused;
    bool bLoop;
    // The engine has removed the source: the voice no longer answers to its
    // REF, which the engine can hand to a new sound object from the next
    // frame on, and only finishes or fades out.
    bool bDetached;
    // A positional source: it also feeds the room reverb.
    bool bReverbSend;
    // Frames left of a stop fade; zero when the voice is not stopping.
    uint32 lFadeOut;
    uint32 lSerial;
    uint64 lStartTicks;
    uint32 lRef;
    SDecodedWave *pWave;
    double dPos;
    double dStep;
    float fGainLeft;
    float fGainRight;
    // EAX occlusion in mB (OcclusionFilter), 0 or below: the frame's value and
    // the one the filter has glided to; the filter's state.
    float fOcclusionTarget;
    float fOcclusion;
    float afOcclusionState[2];
    // An EAX source's reverb send (bEaxSend): its level before distance
    // (0..1), its distance and minimum distance in metres (ReverbSendGain),
    // and the pan law's two channel gains. Without it the send is the
    // direct gains.
    bool bEaxSend;
    float fSendVolume;
    float fSendDistance;
    float fSendMinDistance;
    float fPanLeft;
    float fPanRight;
};

// What the PC's EAX does with a positional source, from the frame being built
// to the voice that plays it (AddSourceCommand to ApplyStartSound, by REF):
// its occlusion, the volume it has without the level drop EAX replaces, and
// what its reverb send is made from.
struct SEaxSource {
    uint32 lRef;
    int32 lOpenVolume;
    float fOcclusion;
    float fSendVolume;
    float fDistance;
    float fMinDistance;
};
enum { EAX_SOURCE_MAX = 256 };
SEaxSource s_aEaxSources[EAX_SOURCE_MAX];
uint32 s_lEaxSources;
// How fast a voice's filter follows its occlusion: one closed door (4500 mB)
// in 50 ms.
const float OCCLUSION_GLIDE = 4500.0f / (0.05f * MIX_OUTPUT_RATE);

const SEaxSource *FindEaxSource(uint32 lRef)
{
    for (uint32 i = 0; i != s_lEaxSources; i++) {
        if (s_aEaxSources[i].lRef == lRef)
            return &s_aEaxSources[i];
    }
    return 0;
}

void RememberEaxSource(const SEaxSource &Source)
{
    SEaxSource *pEntry = const_cast<SEaxSource *>(FindEaxSource(Source.lRef));
    if (!pEntry) {
        if (s_lEaxSources == EAX_SOURCE_MAX)
            return;
        pEntry = &s_aEaxSources[s_lEaxSources++];
    }
    *pEntry = Source;
}

// A 0..100 volume as the synth's, with a non-finite one silent.
int32 SynthVolume(float fVolume)
{
    if (!(fVolume >= 0.0f))
        fVolume = 0.0f;
    else if (fVolume > 100.0f)
        fVolume = 100.0f;
    return static_cast<int32>(fVolume * SYNTH_VOLUME_FULL_SCALE / 100.0f);
}

// The PC's EAX source filter for an occlusion of fOcclusion mB, as
// _ZSoundBufferDS (0x004d3740) sets it: flOcclusionLFRatio 0.25,
// flOcclusionDirectRatio 1 and flOcclusionRoomRatio 2. The direct sound loses
// a quarter of the occlusion below the 5 kHz reference and all of it above, a
// high shelf at 5 kHz over a broadband gain (OpenAL Soft's EAX low pass). The
// room send loses (room ratio - 1) times the occlusion more on top of that:
// 1.25 times it low and twice it high, as OpenAL Soft's EAX room filter has it.
struct SOcclusionFilter {
    float b0, b1, b2, a1, a2;
    float fGain;
    float fSend;
};

void OcclusionFilter(float fOcclusion, SOcclusionFilter *pFilter)
{
    const float fLow = fOcclusion * 0.25f;
    const float fA = SDL_powf(10.0f, (fOcclusion - fLow) / 4000.0f);
    const float fW0 = 6.2831853f * 5000.0f / static_cast<float>(MIX_OUTPUT_RATE);
    const float fCos = SDL_cosf(fW0);
    const float fAlpha = SDL_sinf(fW0) * 0.70710678f;
    const float fRootA = SDL_sqrtf(fA);
    const float fA0 = (fA + 1.0f) - (fA - 1.0f) * fCos + 2.0f * fRootA * fAlpha;
    pFilter->b0 = fA * ((fA + 1.0f) + (fA - 1.0f) * fCos + 2.0f * fRootA * fAlpha) / fA0;
    pFilter->b1 = -2.0f * fA * ((fA - 1.0f) + (fA + 1.0f) * fCos) / fA0;
    pFilter->b2 = fA * ((fA + 1.0f) + (fA - 1.0f) * fCos - 2.0f * fRootA * fAlpha) / fA0;
    pFilter->a1 = 2.0f * ((fA - 1.0f) - (fA + 1.0f) * fCos) / fA0;
    pFilter->a2 = ((fA + 1.0f) - (fA - 1.0f) * fCos - 2.0f * fRootA * fAlpha) / fA0;
    pFilter->fGain = SDL_powf(10.0f, fLow / 2000.0f);
    pFilter->fSend = SDL_powf(10.0f, fOcclusion / 2000.0f);
}

char s_CmdFrameBuffer[SYNTH_CMD_FRAME_SIZE];
SSynthReplyBuffer s_SynthReplies;
uint32 s_aPoseOwners[SYNTH_METADATA_BUFFER_COUNT];

uint8 *s_pWaveData;
uint32 s_lWaveDataSize;
uint8 *s_pWaveHeaderData;
uint32 s_lWaveHeaderDataSize;
char s_szStreamFile[260];
// The wave header table the engine installed last, which names the scene.
char s_szWaveHeaderFile[260];

SDecodedWave *s_pWaveCache;
uint32 s_lWaveCacheEntries;
size_t s_lWaveCacheBytes;
uint8 *s_pStreamScratch;
SVoice s_aVoices[MIX_VOICE_COUNT];
uint32 s_lVoiceSerial;

SDL_AudioStream *s_pAudioStream;
int16 *s_pMixBuffer;
float s_fMasterVolume = 1.0f;
uint32 s_lPlayingMovies;
SDL_IOStream *s_pDump;
uint32 s_lDumpFrames;
uint32 s_lDecodedWaves;
uint64 s_lDumpAppStart;
bool s_bDumpChecked;
bool s_bDumpDone;

// Room reverb (Settings().lReverb), read every frame. The wet bus collects the
// positional voices for it.
bool s_bReverb;
float s_afWetBus[MIX_TARGET_FRAMES * 2];
// The reverb of every room of the scene, worked out on the first frame the
// listener is in one. Room pointers are only valid within a scene.
enum { SCENE_ROOM_MAX = 1024 };
struct SRoomReverb {
    const ZROOM *pRoom;
    const SRoomEffectSDL *pEffect;
};
SRoomReverb s_aRoomReverbs[SCENE_ROOM_MAX];
uint32 s_lRoomReverbs;
bool s_bRoomReverbsReady;
const ZROOM *s_pLoggedReverbRoom;

// PS2 SPU ADPCM: every 16-byte block carries one shift/filter byte and 28
// 4-bit samples. The filter coefficients are the console's fixed table.
const int32 s_aaSpuCoefficients[5][2] = {
    { 0, 0 }, { 60, 0 }, { 115, -52 }, { 98, -55 }, { 122, -60 }
};

// OPENBLOOD_SOUND_LOG, read once: log the commands, voices and waves.
bool SoundLogEnabled()
{
    static const bool s_bLog = SDL_getenv("OPENBLOOD_SOUND_LOG") != 0;
    return s_bLog;
}

void WriteEndMarker(char *pBuffer)
{
    SSynthCmdBase *pEnd = reinterpret_cast<SSynthCmdBase *>(pBuffer);
    pEnd->m_lType = SYNTH_CMD_END_MARKER;
    pEnd->m_lSize = sizeof(SSynthCmdBase);
}

bool EnsureAudioStream()
{
    if (s_pAudioStream)
        return true;
    if (!SDL_WasInit(SDL_INIT_AUDIO))
        SDL_InitSubSystem(SDL_INIT_AUDIO);
    SDL_AudioSpec Spec;
    SDL_zero(Spec);
    Spec.format = SDL_AUDIO_S16LE;
    Spec.channels = 2;
    Spec.freq = MIX_OUTPUT_RATE;
    s_pAudioStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &Spec, 0, 0);
    if (!s_pAudioStream) {
        SDL_Log("sound: %s", SDL_GetError());
        return false;
    }
    SDL_ResumeAudioStreamDevice(s_pAudioStream);
    return true;
}

void ForgetRoomReverbs()
{
    s_lRoomReverbs = 0;
    s_bRoomReverbsReady = false;
    s_pLoggedReverbRoom = 0;
}

size_t WaveBytes(const SDecodedWave *pWave)
{
    return static_cast<size_t>(pWave->lCapacityFrames) * pWave->lChannels * sizeof(int16);
}

// The wave's full length in frames. A streamed entry still being read is
// assumed to fill its buffer; the LIP blocks it drops make it slightly shorter.
uint32 WaveTotalFrames(const SDecodedWave *pWave)
{
    return pWave->bComplete ? pWave->lFrames : pWave->lCapacityFrames;
}

void FreeWave(SDecodedWave *pWave)
{
    PcStreamClose(pWave->pPcReader);
    SDL_free(pWave->pPcm);
    SDL_free(pWave);
}

size_t WaveCacheLimit()
{
    return static_cast<size_t>(PcStreamsActive() ? WAVE_CACHE_BYTES_PC : WAVE_CACHE_BYTES);
}

void FreeWaveCache()
{
    SDecodedWave *pWave = s_pWaveCache;
    while (pWave) {
        SDecodedWave *pNext = pWave->pNext;
        FreeWave(pWave);
        pWave = pNext;
    }
    s_pWaveCache = 0;
    s_lWaveCacheEntries = 0;
    s_lWaveCacheBytes = 0;
}

void StopAllVoices()
{
    for (uint32 i = 0; i != MIX_VOICE_COUNT; i++)
        s_aVoices[i].bActive = false;
    // No tail of the old voices may ring on into the next scene.
    ReverbReset();
}

// G.711 mu-law, the companding the streamed 8-bit voice entries use. A
// mu-law silence is 0xFF, which as linear PCM is full scale: playing the raw
// bytes gave a constant 8 kHz buzz under the dialogue.
int16 DecodeMuLaw(uint8 uValue)
{
    uValue = ~uValue;
    int32 lValue = ((uValue & 0x0f) << 3) + 0x84;
    lValue <<= (uValue & 0x70) >> 4;
    return static_cast<int16>((uValue & 0x80) ? (0x84 - lValue) : (lValue - 0x84));
}

int16 *DecodeSpuAdpcm(const uint8 *pData, uint32 lSize, uint32 lChannels, uint32 *pFrames, uint32 lSamples)
{
    const uint32 lBlocks = lSize / SPU_BLOCK_SIZE;
    if (!lBlocks || lChannels == 0 || lChannels > 2)
        return 0;
    uint32 lFrames = (lBlocks / lChannels) * 28;
    if (lSamples && lSamples < lFrames)
        lFrames = lSamples;
    if (!lFrames)
        return 0;
    int16 *pPcm = static_cast<int16 *>(SDL_malloc(lFrames * lChannels * sizeof(int16)));
    if (!pPcm)
        return 0;
    int32 lPrev1[2] = { 0, 0 };
    int32 lPrev2[2] = { 0, 0 };
    for (uint32 b = 0; b != lBlocks; b++) {
        const uint32 lFirstFrame = (b / lChannels) * 28;
        if (lFirstFrame >= lFrames)
            break;
        const uint32 lChannel = b % lChannels;
        const uint8 *pBlock = pData + b * SPU_BLOCK_SIZE;
        const uint8 lHeader = pBlock[0];
        const uint32 lShift = lHeader & 0xf;
        uint32 lFilter = (lHeader >> 4) & 0xf;
        if (lFilter > 4)
            lFilter = 4;
        const int32 lCoefficient1 = s_aaSpuCoefficients[lFilter][0];
        const int32 lCoefficient2 = s_aaSpuCoefficients[lFilter][1];
        // Byte 1 carries the block flags; the 28 samples start at byte 2, low
        // nibble first.
        for (uint32 i = 0; i < 28 && lFirstFrame + i < lFrames; i++) {
            const uint8 lByte = pBlock[2 + i / 2];
            int32 lNibble = (i & 1) ? (lByte >> 4) : (lByte & 0xf);
            if (lNibble >= 8)
                lNibble -= 16;
            int32 lSample = (lNibble * 4096) >> lShift;
            lSample += (lPrev1[lChannel] * lCoefficient1 + lPrev2[lChannel] * lCoefficient2) >> 6;
            if (lSample > 32767)
                lSample = 32767;
            else if (lSample < -32768)
                lSample = -32768;
            lPrev2[lChannel] = lPrev1[lChannel];
            lPrev1[lChannel] = lSample;
            pPcm[(lFirstFrame + i) * lChannels + lChannel] = static_cast<int16>(lSample);
        }
    }
    *pFrames = lFrames;
    return pPcm;
}

// A voice keeps a pointer into its wave's decoded PCM, so a wave may only be
// freed once no voice is still reading it.
bool IsWavePlaying(const SDecodedWave *pWave)
{
    for (uint32 i = 0; i != MIX_VOICE_COUNT; i++) {
        if (s_aVoices[i].bActive && s_aVoices[i].pWave == pWave)
            return true;
    }
    return false;
}

void WriteWaveDump(const SDecodedWave *pWave)
{
    char szPath[512];
    SDL_snprintf(szPath, sizeof(szPath), "%s/wave_%06x.wav", SDL_getenv("OPENBLOOD_WAVE_DUMP_DIR"), pWave->lHeaderOffset);
    SoundWriteWaveFile(szPath, pWave->pPcm, pWave->lFrames * pWave->lChannels * 2, pWave->lChannels, pWave->lRate);
}

// Makes room for lBytes more decoded PCM. Only waves no voice is playing are
// evicted, oldest first; freeing one a voice still reads would play as clicks
// and garbage, so with every wave in use the cache grows past its limits.
void EvictWaves(size_t lBytes)
{
    while (s_lWaveCacheEntries >= WAVE_CACHE_COUNT || s_lWaveCacheBytes + lBytes > WaveCacheLimit()) {
        SDecodedWave *pPrev = 0;
        SDecodedWave *pEvict = 0;
        SDecodedWave *pEvictPrev = 0;
        for (SDecodedWave *pOld = s_pWaveCache; pOld; pOld = pOld->pNext) {
            if (!IsWavePlaying(pOld)) {
                pEvict = pOld;
                pEvictPrev = pPrev;
            }
            pPrev = pOld;
        }
        if (!pEvict)
            return;
        if (pEvictPrev)
            pEvictPrev->pNext = pEvict->pNext;
        else
            s_pWaveCache = pEvict->pNext;
        s_lWaveCacheBytes -= WaveBytes(pEvict);
        s_lWaveCacheEntries--;
        FreeWave(pEvict);
    }
}

// The wave keeps the record's stream flag; its format is the decoded one
// (a PC stream's rate and channels can differ from the PS2 record's).
SDecodedWave *AddWaveAs(uint32 lHeaderOffset, const SWaveHeaderRecord *pRecord, int16 *pPcm, uint32 lFrames,
    uint32 lCapacityFrames, uint32 lRate, uint32 lChannels, uint32 lBits)
{
    EvictWaves(static_cast<size_t>(lCapacityFrames) * lChannels * sizeof(int16));
    SDecodedWave *pWave = static_cast<SDecodedWave *>(SDL_calloc(1, sizeof(SDecodedWave)));
    if (!pWave)
        return 0;
    pWave->lHeaderOffset = lHeaderOffset;
    pWave->pPcm = pPcm;
    pWave->lFrames = lFrames;
    pWave->lCapacityFrames = lCapacityFrames;
    pWave->lRate = lRate;
    pWave->lChannels = lChannels;
    pWave->lBits = lBits;
    pWave->bComplete = true;
    pWave->bStreamed = (pRecord->wDataInStreams & WAVE_HEADER_IN_STREAM) != 0;
    pWave->pNext = s_pWaveCache;
    s_pWaveCache = pWave;
    s_lWaveCacheEntries++;
    s_lWaveCacheBytes += WaveBytes(pWave);
    s_lDecodedWaves++;
    return pWave;
}

SDecodedWave *AddWave(uint32 lHeaderOffset, const SWaveHeaderRecord *pRecord, int16 *pPcm, uint32 lFrames,
    uint32 lCapacityFrames)
{
    return AddWaveAs(lHeaderOffset, pRecord, pPcm, lFrames, lCapacityFrames, pRecord->lRate, pRecord->lChannels,
        pRecord->lBits);
}

// Frees a wave AddWaveAs has just put at the head of the cache.
void DiscardNewWave(SDecodedWave *pWave)
{
    s_pWaveCache = pWave->pNext;
    s_lWaveCacheEntries--;
    s_lWaveCacheBytes -= WaveBytes(pWave);
    FreeWave(pWave);
}

// Whether a 0x1000-byte block looks like one of the LIP blocks a voice entry
// carries between its samples: a lip-sync table padded with zeros. Played as
// audio its table bytes are the glitch heard between sentences. A mu-law zero
// byte is a full-scale sample, so a mostly-zero 8-bit block cannot be speech.
// In 16-bit PCM zeros are silence, but the table bytes read as samples far
// louder than any near-silent block (on the disc they reach 11,000 to 32,768,
// while the mostly-zero blocks of real audio stay below 40).
bool IsLipBlock(const uint8 *pBlock, uint32 lBits)
{
    if (memcmp(pBlock, "LIP ", 4) == 0)
        return true;
    uint32 lZeros = 0;
    for (uint32 i = 0; i != STREAM_BLOCK_SIZE; i++) {
        if (pBlock[i] == 0)
            lZeros++;
    }
    if (lZeros <= STREAM_BLOCK_SIZE / 2)
        return false;
    if (lBits != 16)
        return true;
    for (uint32 i = 0; i + 1 < STREAM_BLOCK_SIZE; i += 2) {
        const int32 lSample = static_cast<int16>(PortReadU16LE(pBlock + i));
        if (lSample >= LIP_BLOCK_MIN_PEAK || lSample <= -LIP_BLOCK_MIN_PEAK)
            return true;
    }
    return false;
}

// Decodes the next lSize bytes of a streamed 8-bit (mu-law) or 16-bit entry
// onto the end of the wave. pSource starts on one of the entry's blocks.
// Returns how many LIP blocks it dropped.
uint32 AppendStreamedBlocks(SDecodedWave *pWave, const uint8 *pSource, uint32 lSize)
{
    const uint32 lFrameBytes = (pWave->lBits == 16 ? 2 : 1) * pWave->lChannels;
    uint32 lDropped = 0;
    for (uint32 lPos = 0; lPos < lSize; lPos += STREAM_BLOCK_SIZE) {
        uint32 lBlock = lSize - lPos;
        if (lBlock > STREAM_BLOCK_SIZE)
            lBlock = STREAM_BLOCK_SIZE;
        const uint8 *pBlock = pSource + lPos;
        const uint32 lIndex = pWave->lBlockIndex++;
        // The LIP blocks sit at multiples of one period (every 13th or 17th
        // block in the 8-bit lines, every 33rd in the 16-bit ones). Only those
        // positions are tested: elsewhere a block that turns from silence to
        // loud speech can look like one.
        if (pWave->bCompact && lBlock == STREAM_BLOCK_SIZE &&
            (pWave->lLipPeriod ? lIndex % pWave->lLipPeriod == 0 : true) && IsLipBlock(pBlock, pWave->lBits)) {
            if (!pWave->lLipPeriod)
                pWave->lLipPeriod = lIndex;
            lDropped++;
            continue;
        }
        uint32 lFrames = lBlock / lFrameBytes;
        if (lFrames > pWave->lCapacityFrames - pWave->lFrames)
            lFrames = pWave->lCapacityFrames - pWave->lFrames;
        int16 *pOut = pWave->pPcm + static_cast<size_t>(pWave->lFrames) * pWave->lChannels;
        const uint32 lCount = lFrames * pWave->lChannels;
        if (pWave->lBits == 16) {
            memcpy(pOut, pBlock, lCount * sizeof(int16));
        } else {
            for (uint32 i = 0; i != lCount; i++)
                pOut[i] = DecodeMuLaw(pBlock[i]);
        }
        pWave->lFrames += lFrames;
    }
    return lDropped;
}

void FinishStreamedWave(SDecodedWave *pWave, uint32 lSamples)
{
    pWave->bComplete = true;
    pWave->lSourceLeft = 0;
    // A short entry has no extra LIP blocks, so its record's sample count is
    // exact.
    if (!pWave->bCompact && pWave->lBits == 8 && lSamples && lSamples < pWave->lFrames)
        pWave->lFrames = lSamples;
    if (pWave->lFrames && pWave->lFrames < pWave->lCapacityFrames) {
        // The mixer runs on this thread, so moving the PCM is safe here.
        int16 *pShrunk = static_cast<int16 *>(
            SDL_realloc(pWave->pPcm, static_cast<size_t>(pWave->lFrames) * pWave->lChannels * sizeof(int16)));
        if (pShrunk) {
            s_lWaveCacheBytes -= WaveBytes(pWave);
            pWave->pPcm = pShrunk;
            pWave->lCapacityFrames = pWave->lFrames;
            s_lWaveCacheBytes += WaveBytes(pWave);
        }
    }
    if (SoundLogEnabled())
        SDL_Log("sound: wave %06x read, %u frames", pWave->lHeaderOffset, pWave->lFrames);
    if (SDL_getenv("OPENBLOOD_WAVE_DUMP_DIR"))
        WriteWaveDump(pWave);
}

// Reads and decodes up to lBudget bytes of a streamed entry that is still
// being read. Returns the bytes taken from the budget.
uint32 PumpStreamedWave(SDecodedWave *pWave, uint32 lBudget, uint32 lSamples)
{
    uint32 lRead = pWave->lSourceLeft;
    if (lRead > lBudget) {
        // Stop on a block boundary so the next piece starts on one too.
        lRead = lBudget - lBudget % STREAM_BLOCK_SIZE;
        if (!lRead)
            return 0;
    }
    if (!s_pStreamScratch)
        s_pStreamScratch = static_cast<uint8 *>(SDL_malloc(STREAM_PUMP_BYTES));
    if (!s_pStreamScratch || lRead > STREAM_PUMP_BYTES ||
        g_pSysFile->Load(s_szStreamFile, s_pStreamScratch, lRead, pWave->lSourceOffset, false) !=
            static_cast<long int>(lRead)) {
        SDL_Log("sound: wave %06x read failed at %u (%u bytes)", pWave->lHeaderOffset, pWave->lSourceOffset, lRead);
        FinishStreamedWave(pWave, lSamples);
        return lRead;
    }
    const uint32 lDropped = AppendStreamedBlocks(pWave, s_pStreamScratch, lRead);
    pWave->lSourceOffset += lRead;
    // The record's size counts the samples only, so every LIP block among
    // them moves the end of the entry one block further; reading just the
    // record's size cut that much (up to a second and more) off the line.
    pWave->lSourceLeft -= lRead;
    pWave->lSourceLeft += lDropped * STREAM_BLOCK_SIZE;
    if (!pWave->lSourceLeft || pWave->lFrames >= pWave->lCapacityFrames)
        FinishStreamedWave(pWave, lSamples);
    return lRead;
}

void FinishPcStreamedWave(SDecodedWave *pWave)
{
    PcStreamClose(pWave->pPcReader);
    pWave->pPcReader = 0;
    FinishStreamedWave(pWave, 0);
}

// Decodes up to lBudget more frames of a PC stream entry. Returns the frames
// taken from the budget.
uint32 PumpPcStreamedWave(SDecodedWave *pWave, uint32 lBudget)
{
    uint32 lFrames = pWave->lCapacityFrames - pWave->lFrames;
    if (lFrames > lBudget)
        lFrames = lBudget;
    bool bEnd = false;
    const uint64 lStart = SDL_GetTicksNS();
    const uint32 lRead = PcStreamRead(pWave->pPcReader, pWave->pPcm + static_cast<size_t>(pWave->lFrames) * pWave->lChannels,
        lFrames, &bEnd);
    pWave->lFrames += lRead;
    if (SoundLogEnabled()) {
        const double dMilliseconds = static_cast<double>(SDL_GetTicksNS() - lStart) / 1e6;
        if (dMilliseconds > 2.0)
            SDL_Log("sound: wave %06x decoded %u frames in %.1f ms", pWave->lHeaderOffset, lRead, dMilliseconds);
    }
    if (bEnd || pWave->lFrames >= pWave->lCapacityFrames)
        FinishPcStreamedWave(pWave);
    return lRead;
}

// Continues reading the streamed entries that are already playing, one
// STREAM_PUMP_BYTES piece per game frame in all: about thirty times faster
// than the entries play, so a voice never catches up with the read. PC
// entries have their own budget, in decoded frames.
void PumpStreamedWaves()
{
    uint32 lBudget = STREAM_PUMP_BYTES;
    uint32 lPcBudget = PC_STREAM_PUMP_FRAMES;
    for (SDecodedWave *pWave = s_pWaveCache; pWave && (lBudget || lPcBudget); pWave = pWave->pNext) {
        if (pWave->bComplete)
            continue;
        if (pWave->pPcReader) {
            if (lPcBudget)
                lPcBudget -= PumpPcStreamedWave(pWave, lPcBudget);
        } else if (lBudget) {
            lBudget -= PumpStreamedWave(pWave, lBudget, 0);
        }
    }
}

// The record's size counts the samples only. A streamed voice entry puts a
// 4 KB LIP chunk in front of them, which carries the line's lip-sync data;
// taking the record's offset literally played that chunk and cut 4 KB (a
// quarter second) off the end of every line.
uint32 StreamChunkHeader(const SWaveHeaderRecord *pRecord)
{
    uint8 aMagic[4];
    if (g_pSysFile->Load(s_szStreamFile, aMagic, 4, pRecord->lOffset, false) == 4 && memcmp(aMagic, "LIP ", 4) == 0)
        return STREAM_BLOCK_SIZE;
    return 0;
}

// A streamed 8- or 16-bit entry names a byte range of the shared .STR
// container. The first piece is read now and the rest over the next frames,
// so a long music track does not stall the frame it starts in.
SDecodedWave *StartStreamedWave(uint32 lHeaderOffset, const SWaveHeaderRecord *pRecord)
{
    if (!s_szStreamFile[0]) {
        if (SoundLogEnabled())
            SDL_Log("sound: wave %06x is streamed and no stream file is installed", lHeaderOffset);
        return 0;
    }
    const uint32 lChunkHeader = StreamChunkHeader(pRecord);
    const uint32 lFrameBytes = (pRecord->lBits == 16 ? 2 : 1) * pRecord->lChannels;
    const uint32 lCapacity = pRecord->lSize / lFrameBytes;
    if (!lCapacity)
        return 0;
    int16 *pPcm = static_cast<int16 *>(SDL_malloc(static_cast<size_t>(lCapacity) * pRecord->lChannels * sizeof(int16)));
    if (!pPcm)
        return 0;
    SDecodedWave *pWave = AddWave(lHeaderOffset, pRecord, pPcm, 0, lCapacity);
    if (!pWave) {
        SDL_free(pPcm);
        return 0;
    }
    pWave->bComplete = false;
    // Only the voice entries, which start with a LIP chunk, have LIP blocks
    // among their samples; music and effects are plain PCM throughout.
    pWave->bCompact = lChunkHeader != 0;
    pWave->lLipPeriod = 0;
    pWave->lBlockIndex = 1;
    pWave->lSourceOffset = pRecord->lOffset + lChunkHeader;
    pWave->lSourceLeft = pRecord->lSize;
    if (SoundLogEnabled())
        SDL_Log("sound: wave %06x strm flags=%x rate=%u bits=%u ch=%u size=%u samples=%u lip=%u", lHeaderOffset,
            pRecord->lFlags, pRecord->lRate, pRecord->lBits, pRecord->lChannels, pRecord->lSize,
            pRecord->lSamples, lChunkHeader);
    PumpStreamedWave(pWave, STREAM_PUMP_BYTES, pRecord->lSamples);
    if (pWave->bComplete && !pWave->lFrames) {
        DiscardNewWave(pWave);
        return 0;
    }
    return pWave;
}

// How many of the table's streamed waves have a PC entry. The table is a
// series of 16-byte aligned groups after a 16-byte header whose first word
// is the end of the groups; a group is one 0x38-byte record, or two when the
// first is a stereo stream with a mono alternative (format bit 31).
uint32 CountPcStreams(const uint8 *pTable, uint32 lSize, uint32 *plStreamed)
{
    enum { TABLE_HEADER = 0x10,
        RECORD_STRIDE = 0x38 };
    const uint32 FORMAT_HAS_ALTERNATIVE = 0x80000000u;
    *plStreamed = 0;
    if (lSize < TABLE_HEADER)
        return 0;
    uint32 lEnd = PortReadU32LE(pTable);
    if (lEnd > lSize)
        lEnd = lSize;
    uint32 lMapped = 0;
    for (uint32 lPos = TABLE_HEADER; lPos + RECORD_STRIDE <= lEnd && lPos + sizeof(SWaveHeaderRecord) <= lSize;) {
        const SWaveHeaderRecord *pRecord = reinterpret_cast<const SWaveHeaderRecord *>(pTable + lPos);
        const uint32 lFormat = PortReadU32LE(&pRecord->wFormat);
        if (pRecord->wDataInStreams & WAVE_HEADER_IN_STREAM) {
            (*plStreamed)++;
            if (PcStreamsFind(pRecord->lOffset, pRecord->lChannels, pRecord->lRate))
                lMapped++;
        }
        lPos = (lPos + RECORD_STRIDE * ((lFormat & FORMAT_HAS_ALTERNATIVE) ? 2 : 1) + 15) & ~15u;
    }
    return lMapped;
}

// The same count for a PC table, whose records sit behind their names and
// cannot be walked as a series: the scene's wave records name them instead.
uint32 CountNativePcStreams(ZDllSound *pSound, const uint8 *pTable, uint32 lSize, uint32 *plStreamed)
{
    *plStreamed = 0;
    uint32 lMapped = 0;
    const uint32 lWaves = pSound->GetPackedObjectTypeCount(ZAudioTypes::Wave);
    for (uint32 i = 0; i != lWaves; i++) {
        const SWave *pWave = static_cast<const SWave *>(pSound->GetPackedObjectTypeAt(ZAudioTypes::Wave, i));
        SWaveHeaderFields Fields;
        if (!pWave || !PcSoundReadWaveHeader(pTable, lSize, pWave->m_lHeaderOffset & ~1u, &Fields) ||
            !(Fields.wDataInStreams & WAVE_HEADER_IN_STREAM))
            continue;
        (*plStreamed)++;
        if (PcStreamsFind(Fields.lOffset, Fields.lChannels, Fields.lRate,
                PcSoundWaveHeaderName(pTable, lSize, pWave->m_lHeaderOffset & ~1u)))
            lMapped++;
    }
    return lMapped;
}

// The PC entry of a streamed record, decoded at its own rate and channel
// count. Its first frames are decoded now and the rest over the next frames.
// Returns 0 when the entry cannot be read, and the PS2 data plays instead.
SDecodedWave *StartPcStreamedWave(uint32 lHeaderOffset, const SWaveHeaderRecord *pRecord, const SPcStreamEntry *pEntry)
{
    const size_t lBytes = static_cast<size_t>(pEntry->lFrames) * pEntry->lChannels * sizeof(int16);
    if (lBytes > static_cast<size_t>(PC_WAVE_MAX_BYTES))
        return 0;
    const uint64 lOpenStart = SDL_GetTicksNS();
    SPcStreamReader *pReader = PcStreamOpen(pEntry);
    static const bool s_bTraceOpen = SDL_getenv("OPENBLOOD_TRACE_STREAM_OPEN") != 0;
    if (s_bTraceOpen)
        SDL_Log("sound: opened %s (codec %u, %u frames) in %.2f ms", pEntry->pszName, pEntry->lCodec, pEntry->lFrames,
            static_cast<double>(SDL_GetTicksNS() - lOpenStart) / 1e6);
    if (!pReader)
        return 0;
    int16 *pPcm = static_cast<int16 *>(SDL_malloc(lBytes));
    if (!pPcm) {
        PcStreamClose(pReader);
        return 0;
    }
    SDecodedWave *pWave = AddWaveAs(lHeaderOffset, pRecord, pPcm, 0, pEntry->lFrames, pEntry->lRate,
        pEntry->lChannels, 16);
    if (!pWave) {
        SDL_free(pPcm);
        PcStreamClose(pReader);
        return 0;
    }
    pWave->bComplete = false;
    pWave->pPcReader = pReader;
    pWave->pLipEntry = pEntry->bLip ? pEntry : 0;
    if (SoundLogEnabled())
        SDL_Log("sound: wave %06x from pc_eng.str: %s (codec %u, %u Hz, %u ch, %u frames; PS2 %u Hz, %u ch)",
            lHeaderOffset, pEntry->pszName, pEntry->lCodec, pEntry->lRate, pEntry->lChannels, pEntry->lFrames,
            pRecord->lRate, pRecord->lChannels);
    PumpPcStreamedWave(pWave, PC_STREAM_PUMP_FRAMES);
    if (pWave->bComplete && !pWave->lFrames) {
        DiscardNewWave(pWave);
        return 0;
    }
    return pWave;
}

// A banked PC wave (IMA ADPCM) of the scene's .WAV, decoded whole.
SDecodedWave *DecodePcBankedWave(uint32 lHeaderOffset, const SWaveHeaderRecord *pRecord)
{
    SWaveHeaderFields Fields;
    int16 *pDecoded = 0;
    uint32 lFrames = 0;
    if (!PcSoundReadWaveHeader(s_pWaveHeaderData, s_lWaveHeaderDataSize, lHeaderOffset, &Fields) ||
        !PcSoundDecodeBankedWave(s_pWaveData, s_lWaveDataSize, Fields, &pDecoded, &lFrames)) {
        if (SoundLogEnabled())
            SDL_Log("sound: wave %06x PC bank decode failed (format %x, size %u at %u)", lHeaderOffset,
                pRecord->wFormat, pRecord->lSize, pRecord->lOffset);
        return 0;
    }
    // The decoder allocates with malloc and the cache frees with SDL_free.
    const size_t lBytes = static_cast<size_t>(lFrames) * pRecord->lChannels * sizeof(int16);
    int16 *pPcm = static_cast<int16 *>(SDL_malloc(lBytes));
    if (pPcm)
        memcpy(pPcm, pDecoded, lBytes);
    free(pDecoded);
    if (!pPcm)
        return 0;
    SDecodedWave *pWave = AddWave(lHeaderOffset, pRecord, pPcm, lFrames, lFrames);
    if (!pWave) {
        SDL_free(pPcm);
        return 0;
    }
    if (SoundLogEnabled()) {
        const char *pszName = PcSoundWaveHeaderName(s_pWaveHeaderData, s_lWaveHeaderDataSize, lHeaderOffset);
        SDL_Log("sound: wave %06x bank ima rate=%u ch=%u frames=%u (%s)", lHeaderOffset, pRecord->lRate,
            pRecord->lChannels, lFrames, pszName ? pszName : "?");
    }
    if (SDL_getenv("OPENBLOOD_WAVE_DUMP_DIR"))
        WriteWaveDump(pWave);
    return pWave;
}

// A banked wave of the PS2 bank, mono S16, for the PC effects' check of a
// pair made by position (PcEffectsDecodePs2Fn).
int16 *DecodePs2BankedWave(uint32 lHeaderOffset, uint32 *plFrames, uint32 *plRate)
{
    *plFrames = 0;
    *plRate = 0;
    if (!s_pWaveHeaderData || !s_pWaveData ||
        static_cast<uint64>(lHeaderOffset) + sizeof(SWaveHeaderRecord) > s_lWaveHeaderDataSize)
        return 0;
    const SWaveHeaderRecord *pRecord = reinterpret_cast<const SWaveHeaderRecord *>(s_pWaveHeaderData + lHeaderOffset);
    if ((pRecord->wDataInStreams & WAVE_HEADER_IN_STREAM) || pRecord->lChannels != 1 || !pRecord->lRate ||
        static_cast<uint64>(pRecord->lOffset) + pRecord->lSize > s_lWaveDataSize)
        return 0;
    const uint8 *pSource = s_pWaveData + pRecord->lOffset;
    int16 *pPcm = 0;
    uint32 lFrames = 0;
    if (pRecord->lBits == 4 && pRecord->wFormat != WAVE_FORMAT_TAG_IMA_ADPCM) {
        if (pRecord->lSize > SPU_BLOCK_SIZE)
            pPcm = DecodeSpuAdpcm(pSource + SPU_BLOCK_SIZE, pRecord->lSize - SPU_BLOCK_SIZE, 1, &lFrames, pRecord->lSamples);
    } else if (pRecord->lBits == 8) {
        lFrames = pRecord->lSamples && pRecord->lSamples < pRecord->lSize ? pRecord->lSamples : pRecord->lSize;
        pPcm = static_cast<int16 *>(SDL_malloc((lFrames ? lFrames : 1) * sizeof(int16)));
        for (uint32 i = 0; pPcm && i != lFrames; i++)
            pPcm[i] = pRecord->wFormat == 6 ? DecodeMuLaw(pSource[i]) : static_cast<int16>(static_cast<int8>(pSource[i]) * 256);
    } else if (pRecord->lBits == 16) {
        lFrames = pRecord->lSize / 2;
        pPcm = static_cast<int16 *>(SDL_malloc((lFrames ? lFrames : 1) * sizeof(int16)));
        if (pPcm)
            memcpy(pPcm, pSource, lFrames * sizeof(int16));
    }
    if (!pPcm || !lFrames) {
        SDL_free(pPcm);
        return 0;
    }
    *plFrames = lFrames;
    *plRate = pRecord->lRate;
    return pPcm;
}

// The PC wave paired with a banked PS2 record (pc_sound_effects), at the PC
// rate and channel count; 0 when it has none.
SDecodedWave *DecodePcEffect(uint32 lHeaderOffset, const SWaveHeaderRecord *pRecord)
{
    int16 *pPcm = 0;
    uint32 lFrames = 0, lRate = 0, lChannels = 0;
    const char *pszName = 0;
    if (!PcEffectsDecode(lHeaderOffset, &pPcm, &lFrames, &lRate, &lChannels, &pszName))
        return 0;
    SDecodedWave *pWave = AddWaveAs(lHeaderOffset, pRecord, pPcm, lFrames, lFrames, lRate, lChannels, 16);
    if (!pWave) {
        SDL_free(pPcm);
        return 0;
    }
    if (SoundLogEnabled())
        SDL_Log("sound: wave %06x from the PC bank: %s (%u Hz, %u frames; PS2 %u Hz, %u frames)", lHeaderOffset,
            pszName ? pszName : "?", lRate, lFrames, pRecord->lRate, pRecord->lSamples);
    if (SDL_getenv("OPENBLOOD_WAVE_DUMP_DIR"))
        WriteWaveDump(pWave);
    return pWave;
}

SDecodedWave *FindOrDecodeWave(uint32 lHeaderOffset)
{
    for (SDecodedWave *pWave = s_pWaveCache; pWave; pWave = pWave->pNext) {
        if (pWave->lHeaderOffset == lHeaderOffset)
            return pWave;
    }
    if (!s_pWaveHeaderData || static_cast<uint64>(lHeaderOffset) + sizeof(SWaveHeaderRecord) > s_lWaveHeaderDataSize) {
        if (SoundLogEnabled())
            SDL_Log("sound: wave %06x outside header table (%u bytes)", lHeaderOffset, s_lWaveHeaderDataSize);
        return 0;
    }
    const SWaveHeaderRecord *pRecord = reinterpret_cast<const SWaveHeaderRecord *>(s_pWaveHeaderData + lHeaderOffset);
    if (!pRecord->lSize || !pRecord->lRate || pRecord->lRate > 192000) {
        if (SoundLogEnabled())
            SDL_Log("sound: wave %06x header rejected (size %u rate %u bits %u ch %u)", lHeaderOffset,
                pRecord->lSize, pRecord->lRate, pRecord->lBits, pRecord->lChannels);
        return 0;
    }
    if (pRecord->lChannels == 0 || pRecord->lChannels > 2)
        return 0;
    if (SoundLogEnabled())
        SDL_Log("sound: rec %06x bits=%u ch=%u rate=%u size=%u flags=%x", lHeaderOffset, pRecord->lBits,
            pRecord->lChannels, pRecord->lRate, pRecord->lSize, pRecord->lFlags);
    // Check active mod VFS for replacement .wav by scene + header offset (or global).
    if (ModVfsHasPrefix("assets/sounds/")) {
        char szScene[64];
        ModSoundSceneKey(szScene, sizeof(szScene));
        char szRel[160];
        void *pModWav = 0;
        size_t lModSize = 0;
        if (szScene[0]) {
            SDL_snprintf(szRel, sizeof(szRel), "assets/sounds/%s/%06x.wav", szScene, lHeaderOffset);
            pModWav = ModVfsReadFile(szRel, &lModSize);
        }
        if (!pModWav) {
            SDL_snprintf(szRel, sizeof(szRel), "assets/sounds/global/%06x.wav", lHeaderOffset);
            pModWav = ModVfsReadFile(szRel, &lModSize);
        }
        if (pModWav) {
            int16 *pPcm = 0;
            uint32 lFrames = 0, lRate = 0, lChannels = 0;
            bool bOk = DecodeWavToS16(pModWav, lModSize, &pPcm, &lFrames, &lRate, &lChannels);
            SDL_free(pModWav);
            if (bOk) {
                SDecodedWave *pWave = AddWaveAs(lHeaderOffset, pRecord, pPcm, lFrames, lFrames, lRate, lChannels, 16);
                if (pWave) {
                    SDL_Log("sound: wave %06x replaced by mod '%s' (%u Hz, %u ch, %u frames)",
                        lHeaderOffset, szRel, lRate, lChannels, lFrames);
                    return pWave;
                }
                SDL_free(pPcm);
            }
        }
    }
    // A streamed record whose line or track the PC install has plays the PC
    // entry; the PS2 data remains the fallback. With PC scene data the record
    // is the PC's own and names its pc_eng.str entry directly.
    const bool bStreamedRecord = (pRecord->wDataInStreams & WAVE_HEADER_IN_STREAM) != 0;
    if (bStreamedRecord && PcStreamsActive()) {
        const char *pszName = PcSoundWaveHeaderName(s_pWaveHeaderData, s_lWaveHeaderDataSize, lHeaderOffset);
        const SPcStreamEntry *pEntry = PcStreamsFind(pRecord->lOffset, pRecord->lChannels, pRecord->lRate, pszName);
        SDecodedWave *pWave = pEntry ? StartPcStreamedWave(lHeaderOffset, pRecord, pEntry) : 0;
        if (pWave)
            return pWave;
        if (PcStreamsNative()) {
            if (SoundLogEnabled())
                SDL_Log("sound: wave %06x (%s) has no playable entry at %u of the PC stream file", lHeaderOffset,
                    pszName ? pszName : "?", pRecord->lOffset);
            return 0;
        }
    }
    // The PC's IMA ADPCM and Vorbis streams only play through the PC stream
    // reader; the PS2 stream reader would play their bytes as PCM.
    if (bStreamedRecord &&
        (pRecord->wFormat == WAVE_FORMAT_TAG_IMA_ADPCM || pRecord->wFormat == WAVE_FORMAT_TAG_VORBIS))
        return 0;
    // A banked PC wave: IMA ADPCM (the PS2 bank's SPU ADPCM also says 4 bits,
    // so the format tag decides) or 16-bit PCM.
    if (!bStreamedRecord && pRecord->wFormat == WAVE_FORMAT_TAG_IMA_ADPCM)
        return DecodePcBankedWave(lHeaderOffset, pRecord);
    // A banked PS2 wave the PC bank has too (pc_sound_effects).
    if (!bStreamedRecord) {
        SDecodedWave *pWave = DecodePcEffect(lHeaderOffset, pRecord);
        if (pWave)
            return pWave;
    }
    // 4 = SPU ADPCM, 8 = mu-law or signed PCM, 16 = PCM. Long music tracks are
    // tens of megabytes, so the size cap has to allow them.
    if ((pRecord->lBits != 4 && pRecord->lBits != 8 && pRecord->lBits != 16) || pRecord->lSize > 0x4000000)
        return 0;

    // WHD offsets are relative to the start of the selected file. A banked
    // SPU entry includes one silent predictor block in its compressed size.
    const bool bInBank = !(pRecord->wDataInStreams & WAVE_HEADER_IN_STREAM);
    const uint32 lData = pRecord->lOffset;
    if (bInBank && (!s_pWaveData || static_cast<uint64>(lData) + pRecord->lSize > s_lWaveDataSize))
        return 0;
    if (pRecord->wFormat == 0x1000)
        return 0;
    if (!bInBank && pRecord->lBits != 4)
        return StartStreamedWave(lHeaderOffset, pRecord);

    const uint8 *pSource = 0;
    uint8 *pStreamed = 0;
    if (bInBank) {
        pSource = s_pWaveData + lData;
    } else if (s_szStreamFile[0]) {
        const uint32 lChunkHeader = StreamChunkHeader(pRecord);
        pStreamed = static_cast<uint8 *>(SDL_malloc(pRecord->lSize));
        long int lRead = pStreamed ? g_pSysFile->Load(s_szStreamFile, pStreamed, pRecord->lSize,
                                         pRecord->lOffset + lChunkHeader, false)
                                   : -1;
        if (lRead == static_cast<long int>(pRecord->lSize))
            pSource = pStreamed;
    }
    if (!pSource) {
        if (SoundLogEnabled())
            SDL_Log("sound: wave %06x load failed (size %u at %u, bits %d ch %d rate %d)", lHeaderOffset,
                pRecord->lSize, pRecord->lOffset, pRecord->lBits, pRecord->lChannels, pRecord->lRate);
        SDL_free(pStreamed);
        return 0;
    }
    if (pRecord->lSize >= 4 && SoundLogEnabled())
        SDL_Log("sound: wave %06x %s flags=%x rate=%d bits=%d ch=%d size=%d samples=%d head=%02x%02x%02x%02x",
            lHeaderOffset, bInBank ? "bank" : "strm", pRecord->lFlags, pRecord->lRate, pRecord->lBits,
            pRecord->lChannels, pRecord->lSize, pRecord->lSamples, pSource[0], pSource[1], pSource[2], pSource[3]);

    uint32 lFrames = 0;
    int16 *pPcm = 0;
    if (pRecord->lBits == 4) {
        const uint32 lLead = bInBank ? SPU_BLOCK_SIZE * pRecord->lChannels : 0;
        if (pRecord->lSize > lLead)
            pPcm = DecodeSpuAdpcm(pSource + lLead, pRecord->lSize - lLead, pRecord->lChannels, &lFrames, pRecord->lSamples);
    } else if (pRecord->lBits == 8) {
        // The disc also contains a banked 8-bit voice with the stream codec.
        lFrames = pRecord->lSize / pRecord->lChannels;
        if (pRecord->lSamples && pRecord->lSamples < lFrames)
            lFrames = pRecord->lSamples;
        pPcm = static_cast<int16 *>(SDL_malloc(lFrames * pRecord->lChannels * sizeof(int16)));
        if (pPcm) {
            for (uint32 i = 0; i != lFrames * pRecord->lChannels; i++)
                pPcm[i] = pRecord->wFormat == 6 ? DecodeMuLaw(pSource[i]) : static_cast<int16>(static_cast<int8>(pSource[i]) * 256);
        }
    } else {
        lFrames = pRecord->lSize / (2 * pRecord->lChannels);
        pPcm = static_cast<int16 *>(SDL_malloc(lFrames * pRecord->lChannels * sizeof(int16)));
        if (pPcm)
            memcpy(pPcm, pSource, lFrames * pRecord->lChannels * sizeof(int16));
    }
    SDL_free(pStreamed);
    if (!pPcm || !lFrames) {
        if (SoundLogEnabled())
            SDL_Log("sound: wave %06x decode failed (data %u, bits %d ch %d, frames %u)", lHeaderOffset,
                pRecord->lSize, pRecord->lBits, pRecord->lChannels, lFrames);
        SDL_free(pPcm);
        return 0;
    }
    SDecodedWave *pWave = AddWave(lHeaderOffset, pRecord, pPcm, lFrames, lFrames);
    if (!pWave) {
        SDL_free(pPcm);
        return 0;
    }
    if (SDL_getenv("OPENBLOOD_WAVE_DUMP_DIR"))
        WriteWaveDump(pWave);
    return pWave;
}

// Voices that still answer to their REF; a detached voice is finishing a
// source the engine has already removed.
SVoice *FindVoice(uint32 lRef)
{
    for (uint32 i = 0; i != MIX_VOICE_COUNT; i++) {
        if (s_aVoices[i].bActive && !s_aVoices[i].bDetached && s_aVoices[i].lRef == lRef)
            return &s_aVoices[i];
    }
    return 0;
}

SVoice *ApplyStartSound(const SStartSoundBase *pCmd)
{
    if (SoundLogEnabled())
        SDL_Log("sound: apply ref=%x wave=%06x", pCmd->m_lSndRef, pCmd->m_lHeaderOffset);
    if (!pCmd->m_lHeaderOffset)
        return 0;
    SVoice *pVoice = FindVoice(pCmd->m_lSndRef);
    const bool bUpdating = pVoice && pVoice->pWave->lHeaderOffset == pCmd->m_lHeaderOffset;
    // SYNTHCD only allocates a missing voice for a start or a reacquired loop.
    if (!bUpdating && !(pCmd->m_lFlags & 1) && !pCmd->m_bLooping)
        return 0;
    SDecodedWave *pWave = bUpdating ? pVoice->pWave : FindOrDecodeWave(pCmd->m_lHeaderOffset);
    if (!pWave)
        return 0;
    // PC DirectSound (_ZSoundBufferDS, 0x004d38a0 / 0x004d4340) and OpenAL
    // (ZSoundBufferOpenAL, 0x004d5550) attach 3D + EAX reverb only to mono
    // Base sources. LocationSounds use 2D stereo panning without EAX, and
    // stereo buffers, music, direct streams and interface sounds stay dry.
    const bool bReverbSend = pCmd->m_lBufferType == ZAudioTypes::Base && pWave->lChannels == 1;
    // With EAX such a source is occluded by its EAX filter in place of the
    // level drop (0x004d3740 takes one branch or the other).
    const SEaxSource *pEax = bReverbSend && Settings().lReverb == REVERB_ROOM ? FindEaxSource(pCmd->m_lSndRef) : 0;
    const int32 lVolume = pEax ? pEax->lOpenVolume : pCmd->m_lVolume;
    const float fOcclusion = pEax ? pEax->fOcclusion : 0.0f;
    float fVolume = static_cast<float>(lVolume) / SYNTH_VOLUME_FULL_SCALE;
    // m_lAngleH is atan2(x, z) of the source in listener space, where +x is
    // the right of the screen (ZCameraSpace::Proj2D) and +z is ahead, so a
    // source on the right is at 90 degrees and pans right.
    float fPan = sinf(static_cast<float>(pCmd->m_lAngleH) * 3.14159265f / 180.0f);
    double dStep = (static_cast<double>(pWave->lRate) / MIX_OUTPUT_RATE) * (static_cast<double>(pCmd->m_lPitch) / 4096.0);
    // A distance or group calculation can leave a non-finite value; a NaN
    // step or volume would turn the voice into a random-memory reader.
    if (!(fVolume >= 0.0f && fVolume <= 1.0f))
        fVolume = 0.0f;
    if (!(fPan >= -1.0f && fPan <= 1.0f))
        fPan = 0.0f;
    if (!(dStep > 0.0 && dStep < 64.0))
        dStep = 1.0;
    if (!(pCmd->m_lPitch > 0))
        dStep = 0.0;
    const bool bPositional = pCmd->m_lBufferType == ZAudioTypes::Base ||
        pCmd->m_lBufferType == ZAudioTypes::LocationSounds;
    // SYNTHCD routes non-positional streams directly to both stereo channels;
    // PC DirectSound plays all non-positional 2D buffers at unity on both channels
    // and uses a 0 dB-center stereo pan law for 3D sources (the nearer channel
    // stays at 0 dB instead of attenuating center sources by -3 dB).
    const bool bPc = Settings().lVersion == GAME_VERSION_PC;
    const bool bDirect = !bPositional && (pWave->bStreamed || bPc);
    float fPanLeft;
    float fPanRight;
    if (bDirect) {
        fPanLeft = 1.0f;
        fPanRight = 1.0f;
    } else if (bPc) {
        fPanLeft = fPan <= 0.0f ? 1.0f : 1.0f - fPan;
        fPanRight = fPan >= 0.0f ? 1.0f : 1.0f + fPan;
    } else {
        fPanLeft = sqrtf(0.5f * (1.0f - fPan));
        fPanRight = sqrtf(0.5f * (1.0f + fPan));
    }
    const float fLeft = fVolume * fPanLeft;
    const float fRight = fVolume * fPanRight;
    // The EAX source's reverb send (ReverbSendGain); a non-finite one is dry.
    float fSendVolume = pEax ? pEax->fSendVolume : 0.0f;
    if (!(fSendVolume >= 0.0f && fSendVolume <= 1.0f))
        fSendVolume = 0.0f;
    const auto SetSend = [&](SVoice *pTo) {
        pTo->bEaxSend = pEax != 0;
        pTo->fSendVolume = fSendVolume;
        pTo->fSendDistance = pEax ? pEax->fDistance : 0.0f;
        pTo->fSendMinDistance = pEax ? pEax->fMinDistance : 0.0f;
        pTo->fPanLeft = fPanLeft;
        pTo->fPanRight = fPanRight;
    };
    if (bUpdating) {
        SetSend(pVoice);
        pVoice->bReverbSend = bReverbSend;
        if (SoundLogEnabled() && SDL_fabsf(fOcclusion - pVoice->fOcclusionTarget) >= 100.0f)
            SDL_Log("sound: occlusion ref=%x %.0f to %.0f mB", pCmd->m_lSndRef, pVoice->fOcclusionTarget, fOcclusion);
        pVoice->fOcclusionTarget = fOcclusion;
        pVoice->fGainLeft = fLeft;
        pVoice->fGainRight = fRight;
        pVoice->bLoop = pCmd->m_bLooping != 0;
        pVoice->dStep = dStep;
        pVoice->bPaused = pCmd->m_lPause != 0;
        return 0;
    }
    // The EE sends the start time in 1/256 seconds. The mixer cursor is in frames.
    double dStart = static_cast<int32>(pCmd->m_lStartOffset) * (pWave->lRate / 256.0);
    if (dStart < 0.0)
        dStart = 0.0;
    if (dStart >= WaveTotalFrames(pWave)) {
        if (!pCmd->m_bLooping || !WaveTotalFrames(pWave))
            return 0;
        dStart = fmod(dStart, WaveTotalFrames(pWave));
    }
    if (!pVoice) {
        for (uint32 i = 0; i != MIX_VOICE_COUNT; i++) {
            if (!s_aVoices[i].bActive) {
                pVoice = &s_aVoices[i];
                break;
            }
        }
    }
    if (!pVoice) {
        // Steal the voice that has been playing longest. Slot zero is not
        // necessarily old: stealing it cut off a freshly started line while a
        // dozen stale ambience voices kept running.
        pVoice = &s_aVoices[0];
        for (uint32 i = 1; i != MIX_VOICE_COUNT; i++) {
            if (s_aVoices[i].lSerial < pVoice->lSerial)
                pVoice = &s_aVoices[i];
        }
    }
    if (SoundLogEnabled() && pVoice->bActive)
        SDL_Log("sound: steal ref=%x after %.2fs", pVoice->lRef,
            static_cast<double>(SDL_GetTicksNS() - pVoice->lStartTicks) / 1e9);
    pVoice->bActive = true;
    pVoice->bDetached = false;
    pVoice->bReverbSend = bReverbSend;
    pVoice->lFadeOut = 0;
    pVoice->lSerial = ++s_lVoiceSerial;
    pVoice->lStartTicks = SDL_GetTicksNS();
    pVoice->bPaused = pCmd->m_lPause != 0;
    pVoice->bLoop = pCmd->m_bLooping != 0;
    pVoice->lRef = pCmd->m_lSndRef;
    pVoice->pWave = pWave;
    pVoice->dPos = dStart;
    pVoice->dStep = dStep;
    pVoice->fGainLeft = fLeft;
    pVoice->fGainRight = fRight;
    SetSend(pVoice);
    // A sound that starts behind a closed door starts muffled.
    pVoice->fOcclusionTarget = fOcclusion;
    pVoice->fOcclusion = fOcclusion;
    pVoice->afOcclusionState[0] = 0.0f;
    pVoice->afOcclusionState[1] = 0.0f;
    if (SoundLogEnabled())
        SDL_Log("sound: start ref=%x wave=%06x step=%.3f vol=%.2f pan=%.2f occlusion=%.0f", pCmd->m_lSndRef,
            pCmd->m_lHeaderOffset, dStep, fVolume, fPan, fOcclusion);
    return pVoice;
}

void ApplyRemoveSound(uint32 lRef)
{
    SVoice *pVoice = FindVoice(lRef);
    if (SoundLogEnabled()) {
        if (pVoice)
            SDL_Log("sound: remove ref=%x after %.2fs", lRef,
                static_cast<double>(SDL_GetTicksNS() - pVoice->lStartTicks) / 1e9);
        else
            SDL_Log("sound: remove ref=%x miss", lRef);
    }
    if (!pVoice)
        return;
    // The engine can give the REF to a new sound object from the next frame
    // on, so the voice stops answering to it whatever it does next.
    pVoice->bDetached = true;
    // A voice the mixer is not advancing would never finish its fade.
    if (pVoice->bPaused || s_lPlayingMovies || !(pVoice->dStep > 0.0))
        pVoice->bActive = false;
    else
        pVoice->lFadeOut = VOICE_FADE_FRAMES;
}

void ApplyPauseSound(uint32 lRef)
{
    SVoice *pVoice = FindVoice(lRef);
    if (pVoice)
        pVoice->bPaused = true;
}

// Whether the PS2 room tree gives the room an audio environment (a RoomRef
// in the scene's sound data); the PC has a RoomEffect for each of those.
bool HasAudioEnvironment(const ZROOM *pRoom)
{
    return pRoom != g_pEngineData->m_pRoot && pRoom->GetAudioFilter();
}

// Works out every room's reverb for the scene. The rooms are those reachable
// through exits from the root and from the listener's room.
//
// The PC's RoomEffect table has about one entry per room with an audio
// environment, in descending m_lSoundGraphId order, and rooms that share an
// effect point to one object, named after the first of them (M01: 25 entries
// for 25 such rooms, 12 distinct names, each on its own room's position).
// The named rooms anchor the order and the rooms between two anchors take the
// entries between them. A room without PC settings gets a default room if it
// is indoors, and outdoor sections and the root stay dry.
void PrepareRoomReverbs(const ZROOM *pListenerRoom)
{
    s_bRoomReverbsReady = true;
    s_lRoomReverbs = 0;
    const ZROOM *apStart[2] = { g_pEngineData->m_pRoot, pListenerRoom };
    for (uint32 s = 0; s != 2; s++) {
        const ZROOM *pStart = apStart[s];
        bool bSeen = !pStart;
        for (uint32 j = 0; j != s_lRoomReverbs && !bSeen; j++)
            bSeen = s_aRoomReverbs[j].pRoom == pStart;
        // The root's walk can fill the table; the listener's room is then
        // looked up by RoomReverb's fallback.
        if (bSeen || s_lRoomReverbs == SCENE_ROOM_MAX)
            continue;
        uint32 lNext = s_lRoomReverbs;
        s_aRoomReverbs[s_lRoomReverbs++].pRoom = pStart;
        for (; lNext != s_lRoomReverbs; lNext++) {
            const ZROOM *pRoom = s_aRoomReverbs[lNext].pRoom;
            for (uint32 i = 0; i != pRoom->m_lNrExits; i++) {
                const ZROOM *pNeighbour = pRoom->m_pExits[i].m_pNeighbor;
                bool bKnown = !pNeighbour;
                for (uint32 j = 0; j != s_lRoomReverbs && !bKnown; j++)
                    bKnown = s_aRoomReverbs[j].pRoom == pNeighbour;
                if (!bKnown && s_lRoomReverbs < SCENE_ROOM_MAX)
                    s_aRoomReverbs[s_lRoomReverbs++].pRoom = pNeighbour;
            }
        }
    }

    // The rooms with an audio environment, in table order.
    static uint32 s_alOrdered[SCENE_ROOM_MAX];
    uint32 lOrdered = 0;
    for (uint32 i = 0; i != s_lRoomReverbs; i++) {
        s_aRoomReverbs[i].pEffect = 0;
        if (!HasAudioEnvironment(s_aRoomReverbs[i].pRoom))
            continue;
        uint32 lAt = lOrdered++;
        while (lAt && s_aRoomReverbs[s_alOrdered[lAt - 1]].pRoom->m_lSoundGraphId < s_aRoomReverbs[i].pRoom->m_lSoundGraphId) {
            s_alOrdered[lAt] = s_alOrdered[lAt - 1];
            lAt--;
        }
        s_alOrdered[lAt] = i;
    }
    // Anchors: rooms whose name is on a table entry, the first one with that
    // name, in increasing table order. Between two anchors the rooms take the
    // entries in order when there are as many of each; a gap whose counts
    // differ (a room the PC lacks, or one more on its side) is left alone.
    const uint32 lTable = RoomEffectsCount();
    int32 lLastRoom = -1;
    int32 lLastEntry = -1;
    uint32 lConflicts = 0;
    for (uint32 i = 0; i <= lOrdered; i++) {
        int32 lEntry = static_cast<int32>(lTable);
        if (i != lOrdered) {
            lEntry = RoomEffectsIndexOf(s_aRoomReverbs[s_alOrdered[i]].pRoom->Name());
            if (lEntry < 0)
                continue;
            if (lEntry <= lLastEntry) {
                lConflicts++;
                continue;
            }
        }
        const int32 lGap = static_cast<int32>(i) - lLastRoom - 1;
        if (lGap > 0 && lGap == lEntry - lLastEntry - 1) {
            for (int32 k = 1; k <= lGap; k++) {
                const char *pszTableRoom = "";
                s_aRoomReverbs[s_alOrdered[lLastRoom + k]].pEffect = RoomEffectsAt(static_cast<uint32>(lLastEntry + k), &pszTableRoom);
            }
        }
        if (i != lOrdered) {
            const char *pszTableRoom = "";
            s_aRoomReverbs[s_alOrdered[i]].pEffect = RoomEffectsAt(static_cast<uint32>(lEntry), &pszTableRoom);
        }
        lLastRoom = static_cast<int32>(i);
        lLastEntry = lEntry;
    }
    uint32 lByName = 0;
    uint32 lFromOrder = 0;
    uint32 lDefault = 0;
    const bool bLog = SoundLogEnabled();
    for (uint32 i = 0; i != s_lRoomReverbs; i++) {
        SRoomReverb &Room = s_aRoomReverbs[i];
        const char *pszSource = "PC, by table order";
        if (Room.pEffect && RoomEffectsFind(Room.pRoom->Name()) == Room.pEffect) {
            pszSource = "PC";
            lByName++;
        } else if (Room.pEffect) {
            lFromOrder++;
        } else if ((Room.pEffect = RoomEffectsFind(Room.pRoom->Name())) != 0) {
            pszSource = "PC";
            lByName++;
        } else if (HasAudioEnvironment(Room.pRoom) && !Room.pRoom->IsOutside()) {
            Room.pEffect = &ReverbDefaultIndoorRoom();
            pszSource = "default";
            lDefault++;
        } else {
            pszSource = "dry";
        }
        if (bLog)
            SDL_Log("reverb: room %s (graph %d, %s): %s", Room.pRoom->Name(), Room.pRoom->m_lSoundGraphId,
                Room.pRoom->IsOutside() ? "outside" : "inside", pszSource);
    }
    SDL_Log("reverb: %u rooms: %u with PC room effects (%u by name, %u by table order; %u of %u with an "
            "environment, %u table entries, %u names out of order), %u default, %u dry",
        s_lRoomReverbs, lByName + lFromOrder, lByName, lFromOrder, lByName + lFromOrder, lOrdered, lTable,
        lConflicts, lDefault, s_lRoomReverbs - lByName - lFromOrder - lDefault);
}

// The reverb a room gets; 0 for none.
const SRoomEffectSDL *RoomReverb(const ZROOM *pRoom)
{
    if (!pRoom)
        return 0;
    if (!s_bRoomReverbsReady)
        PrepareRoomReverbs(pRoom);
    for (uint32 i = 0; i != s_lRoomReverbs; i++) {
        if (s_aRoomReverbs[i].pRoom == pRoom)
            return s_aRoomReverbs[i].pEffect;
    }
    // A room no exit leads to.
    const SRoomEffectSDL *pEffect = RoomEffectsFind(pRoom->Name());
    if (!pEffect && HasAudioEnvironment(pRoom) && !pRoom->IsOutside())
        pEffect = &ReverbDefaultIndoorRoom();
    if (s_lRoomReverbs < SCENE_ROOM_MAX) {
        s_aRoomReverbs[s_lRoomReverbs].pRoom = pRoom;
        s_aRoomReverbs[s_lRoomReverbs].pEffect = pEffect;
        s_lRoomReverbs++;
    }
    return pEffect;
}

// Moves the reverb towards the listener's room. Near an open exit the room
// beyond it is blended in with the curve of ZSoundGraph::GetEnvMorph, which
// the PC uses for its EAX environment morph: half each in the exit, the
// listener's room alone from 200 units away.
void UpdateRoomReverb(const ZROOM *pRoom, const float *vListener)
{
    const ZROOM *pNeighbour = 0;
    float fClosest = 1e38f;
    for (uint32 i = 0; pRoom && i != pRoom->m_lNrExits; i++) {
        const ZROOM::ZExit &Exit = pRoom->m_pExits[i];
        if (!Exit.IsGateOpen() || !Exit.m_pNeighbor)
            continue;
        M33 mBound;
        V3 vCentre;
        V3 vSize;
        mreset(mBound);
        ZROOM::CalcBoundFromExit(&Exit, mBound, vCentre, vSize);
        const float fDistance2 = vdist2(vListener, vCentre);
        if (fDistance2 < fClosest) {
            fClosest = fDistance2;
            pNeighbour = Exit.m_pNeighbor;
        }
    }
    float fMorph = 0.0f;
    if (pNeighbour) {
        const float fPart = sqrtf(fClosest) * 0.005f;
        if (fPart <= 1.0f)
            fMorph = (1.0f - fPart * fPart) * 0.5f;
        else
            pNeighbour = 0;
    }
    if (pRoom != s_pLoggedReverbRoom && pRoom && SoundLogEnabled())
        SDL_Log("reverb: listener in %s", pRoom->Name());
    s_pLoggedReverbRoom = pRoom;
    ReverbSetTarget(RoomReverb(pRoom), pNeighbour ? RoomReverb(pNeighbour) : 0, fMorph);
}

void MixVoices(int16 *pOut, uint32 lFrames)
{
    int32 aMix[MIX_TARGET_FRAMES * 2];
    memset(aMix, 0, lFrames * 2 * sizeof(int32));
    // The wet bus is only filled while the reverb runs, so with it off (or
    // decayed in a dry room) the mix is exactly the dry one.
    const bool bWet = s_bReverb && !ReverbIsIdle();
    if (bWet)
        memset(s_afWetBus, 0, lFrames * 2 * sizeof(float));
    for (uint32 v = 0; v != MIX_VOICE_COUNT; v++) {
        SVoice &Voice = s_aVoices[v];
        if (!Voice.bActive || Voice.bPaused || !Voice.pWave)
            continue;
        SDecodedWave *pWave = Voice.pWave;
        const float fLeft = Voice.fGainLeft * s_fMasterVolume;
        const float fRight = Voice.fGainRight * s_fMasterVolume;
        const bool bSend = bWet && Voice.bReverbSend;
        // An EAX source sends its level before distance, attenuated the way
        // EAX attenuates the room path (ReverbSendGain); otherwise the send is
        // the direct sound.
        float fSendLeft = fLeft;
        float fSendRight = fRight;
        if (bSend && Voice.bEaxSend) {
            const float fWet = Voice.fSendVolume * ReverbSendGain(Voice.fSendDistance, Voice.fSendMinDistance) * s_fMasterVolume;
            fSendLeft = fWet * Voice.fPanLeft;
            fSendRight = fWet * Voice.fPanRight;
        }
        // EAX occlusion (mono voices only): the filter follows the frame's
        // value at OCCLUSION_GLIDE mB a sample, its coefficients every
        // OCCLUSION_BLOCK samples, so a door swinging shut sweeps smoothly.
        const bool bOccluded = Voice.bReverbSend && pWave->lChannels == 1 &&
            (Voice.fOcclusion != 0.0f || Voice.fOcclusionTarget != 0.0f);
        SOcclusionFilter Occlusion = SOcclusionFilter();
        float fSendGain = 1.0f;
        if (!bOccluded)
            Voice.afOcclusionState[0] = Voice.afOcclusionState[1] = 0.0f;
        for (uint32 i = 0; i != lFrames; i++) {
            if (bOccluded && (i % OCCLUSION_BLOCK) == 0) {
                const float fStep = OCCLUSION_GLIDE * OCCLUSION_BLOCK;
                if (Voice.fOcclusion < Voice.fOcclusionTarget)
                    Voice.fOcclusion = SDL_min(Voice.fOcclusionTarget, Voice.fOcclusion + fStep);
                else
                    Voice.fOcclusion = SDL_max(Voice.fOcclusionTarget, Voice.fOcclusion - fStep);
                if (!(Voice.fOcclusion >= -10000.0f && Voice.fOcclusion <= 0.0f))
                    Voice.fOcclusion = Voice.fOcclusionTarget;
                OcclusionFilter(Voice.fOcclusion, &Occlusion);
                fSendGain = Occlusion.fSend;
                // Silence decays the state into denormals.
                for (int s = 0; s != 2; s++) {
                    if (!(SDL_fabsf(Voice.afOcclusionState[s]) > 1e-6f))
                        Voice.afOcclusionState[s] = 0.0f;
                }
            }
            if (!(Voice.dPos >= 0.0)) {
                Voice.bActive = false;
                break;
            }
            if (Voice.dPos >= static_cast<double>(pWave->lFrames)) {
                // A streamed entry still being read: wait for the next piece.
                if (!pWave->bComplete)
                    break;
                if (Voice.bLoop && pWave->lFrames) {
                    Voice.dPos = fmod(Voice.dPos, pWave->lFrames);
                } else {
                    Voice.bActive = false;
                    break;
                }
            }
            const uint32 lIndex = static_cast<uint32>(Voice.dPos);
            const double dFraction = Voice.dPos - lIndex;
            const uint32 lNext = (lIndex + 1 < pWave->lFrames) ? lIndex + 1 : lIndex;
            int32 lSampleL;
            int32 lSampleR;
            if (pWave->lChannels == 1) {
                lSampleL = pWave->pPcm[lIndex];
                lSampleR = lSampleL;
                if (dFraction > 0.0)
                    lSampleL = lSampleR = static_cast<int32>(lSampleL + (pWave->pPcm[lNext] - lSampleL) * dFraction);
            } else {
                lSampleL = pWave->pPcm[lIndex * 2];
                lSampleR = pWave->pPcm[lIndex * 2 + 1];
                if (dFraction > 0.0) {
                    lSampleL = static_cast<int32>(lSampleL + (pWave->pPcm[lNext * 2] - lSampleL) * dFraction);
                    lSampleR = static_cast<int32>(lSampleR + (pWave->pPcm[lNext * 2 + 1] - lSampleR) * dFraction);
                }
            }
            // A few milliseconds of fade at both ends of every voice: lines
            // are separate waves and starting or stopping one on a non-zero
            // sample clicks (a short high-pitched pop between sentences).
            float fFade = 1.0f;
            if (Voice.dPos < VOICE_FADE_FRAMES) {
                fFade = static_cast<float>(Voice.dPos / VOICE_FADE_FRAMES);
            } else if (pWave->bComplete) {
                const double dLeft = static_cast<double>(pWave->lFrames) - Voice.dPos;
                if (dLeft < VOICE_FADE_FRAMES)
                    fFade = static_cast<float>(dLeft / VOICE_FADE_FRAMES);
            }
            if (Voice.lFadeOut)
                fFade *= static_cast<float>(Voice.lFadeOut) / VOICE_FADE_FRAMES;
            if (!(fFade >= 0.0f))
                fFade = 0.0f;
            else if (fFade > 1.0f)
                fFade = 1.0f;
            if (bOccluded) {
                // Transposed direct form II; the voice is mono, so one pass.
                const float fIn = static_cast<float>(lSampleL);
                const float fOut = Occlusion.b0 * fIn + Voice.afOcclusionState[0];
                Voice.afOcclusionState[0] = Occlusion.b1 * fIn - Occlusion.a1 * fOut + Voice.afOcclusionState[1];
                Voice.afOcclusionState[1] = Occlusion.b2 * fIn - Occlusion.a2 * fOut;
                const float fDry = fOut * Occlusion.fGain * fFade;
                aMix[i * 2] += static_cast<int32>(fDry * fLeft);
                aMix[i * 2 + 1] += static_cast<int32>(fDry * fRight);
                if (bSend) {
                    s_afWetBus[i * 2] += fDry * fSendLeft * fSendGain;
                    s_afWetBus[i * 2 + 1] += fDry * fSendRight * fSendGain;
                }
            } else {
                aMix[i * 2] += static_cast<int32>(lSampleL * fLeft * fFade);
                aMix[i * 2 + 1] += static_cast<int32>(lSampleR * fRight * fFade);
                if (bSend) {
                    s_afWetBus[i * 2] += lSampleL * fSendLeft * fFade;
                    s_afWetBus[i * 2 + 1] += lSampleR * fSendRight * fFade;
                }
            }
            Voice.dPos += Voice.dStep * static_cast<double>(s_fModPitchScale);
            if (Voice.lFadeOut && --Voice.lFadeOut == 0) {
                Voice.bActive = false;
                break;
            }
        }
    }
    if (bWet)
        ReverbProcess(s_afWetBus, aMix, lFrames);
    // The game's sounds' highs at SoundModSetHighGain's gain: a one-pole low band
    // at 5 kHz, the rest scaled, the gain moving 1 in 0.05 s.
    if (s_fHighGain != 1.0f || s_fHighGainTarget != 1.0f) {
        const float fCoef = 1.0f - SDL_expf(-6.2831853f * 5000.0f / static_cast<float>(MIX_OUTPUT_RATE));
        const float fStep = 1.0f / (0.05f * static_cast<float>(MIX_OUTPUT_RATE));
        for (uint32 i = 0; i != lFrames; i++) {
            if (s_fHighGain < s_fHighGainTarget)
                s_fHighGain = SDL_min(s_fHighGainTarget, s_fHighGain + fStep);
            else if (s_fHighGain > s_fHighGainTarget)
                s_fHighGain = SDL_max(s_fHighGainTarget, s_fHighGain - fStep);
            for (int c = 0; c != 2; c++) {
                const float fIn = static_cast<float>(aMix[i * 2 + c]);
                s_afHighShelfLow[c] += fCoef * (fIn - s_afHighShelfLow[c]);
                aMix[i * 2 + c] = static_cast<int32>(s_afHighShelfLow[c] + (fIn - s_afHighShelfLow[c]) * s_fHighGain);
            }
        }
    } else {
        s_afHighShelfLow[0] = s_afHighShelfLow[1] = 0.0f;
    }
    // Mix active custom mod sound voices (obm.audio.play / play_3d / music_layer).
    const float fFrameSec = static_cast<float>(lFrames) / static_cast<float>(MIX_OUTPUT_RATE);
    for (uint32 m = 0; m != MOD_SOUND_VOICES; m++) {
        SModSoundVoice &V = s_aModVoices[m];
        if (!V.bActive || !V.pPcm || !V.lFrames)
            continue;
        if (V.fFadePerSec > 0.0f) {
            float fStepVol = V.fFadePerSec * fFrameSec;
            if (V.fVolume < V.fTargetVolume)
                V.fVolume = SDL_min(V.fTargetVolume, V.fVolume + fStepVol);
            else if (V.fVolume > V.fTargetVolume)
                V.fVolume = SDL_max(V.fTargetVolume, V.fVolume - fStepVol);
        }
        if (V.bStopping && V.fVolume <= 0) {
            SDL_free(V.pPcm);
            SDL_zero(V);
            continue;
        }
        float fGainL = V.fVolume * s_fMasterVolume;
        float fGainR = fGainL;
        if (V.bPositional) {
            float dx = V.vPos[0] - s_vModListenerPos[0];
            float dy = V.vPos[1] - s_vModListenerPos[1];
            float dz = V.vPos[2] - s_vModListenerPos[2];
            float fDist = SDL_sqrtf(dx * dx + dy * dy + dz * dz);
            float fAtten = V.fRange > 1.0f ? SDL_clamp(1.0f - (fDist / V.fRange), 0.0f, 1.0f) : 1.0f;
            fAtten *= fAtten;
            // Project onto the listener's right axis for stereo pan. The
            // engine stores M33 rows z, y, x (vmtmul), so the right axis is
            // the last row, m_mListener[6..8].
            float fPan = 0.0f;
            if (fDist > 1.0f) {
                float fRight = (dx * s_mModListener[6] + dy * s_mModListener[7] + dz * s_mModListener[8]) / fDist;
                fPan = SDL_clamp(fRight, -1.0f, 1.0f);
            }
            fGainL *= fAtten * SDL_clamp(1.0f - fPan * 0.65f, 0.15f, 1.25f);
            fGainR *= fAtten * SDL_clamp(1.0f + fPan * 0.65f, 0.15f, 1.25f);
        }
        const double dStepPitch = V.dStep * (V.szLayer[0] ? 1.0 : static_cast<double>(s_fModPitchScale));
        for (uint32 i = 0; i != lFrames; i++) {
            if (V.dPos >= static_cast<double>(V.lFrames)) {
                if (V.bLoop) {
                    V.dPos = fmod(V.dPos, static_cast<double>(V.lFrames));
                } else {
                    SDL_free(V.pPcm);
                    SDL_zero(V);
                    break;
                }
            }
            const uint32 lIdx = static_cast<uint32>(V.dPos);
            const int32 lL = V.lChannels == 1 ? V.pPcm[lIdx] : V.pPcm[lIdx * 2];
            const int32 lR = V.lChannels == 1 ? lL : V.pPcm[lIdx * 2 + 1];
            aMix[i * 2] += static_cast<int32>(lL * fGainL);
            aMix[i * 2 + 1] += static_cast<int32>(lR * fGainR);
            V.dPos += dStepPitch;
        }
    }
    for (uint32 i = 0; i != lFrames * 2; i++)
        pOut[i] = static_cast<int16>(SDL_clamp(aMix[i], -32768, 32767));
}

void RenderAudio()
{
    if (!EnsureAudioStream())
        return;
    if (SoundLogEnabled()) {
        static uint64 s_lClockLog;
        const uint64 lNow = SDL_GetTicksNS();
        static uint32 s_lCalls;
        s_lCalls++;
        if (lNow - s_lClockLog > 2000000000ull) {
            SDL_Log("clock: calls=%u mult=%.3f realDelta=%.4f engine=%.2f queued=%d", s_lCalls,
                g_pSysInterface->m_fTimeMultiplier, g_pSysInterface->m_fRealTimeDelta,
                static_cast<double>(g_pSysInterface->m_fRealTime.secs) / 1024.0,
                SDL_GetAudioStreamQueued(s_pAudioStream));
            s_lClockLog = lNow;
            s_lCalls = 0;
        }
    }
    if (s_lPlayingMovies)
        return;
    // Top the queue up to MIX_TARGET_FRAMES. The voices then advance at the
    // rate the device plays, and a frame that runs long only costs the part of
    // its delay beyond the queued 60 ms.
    const int lQueuedBytes = SDL_GetAudioStreamQueued(s_pAudioStream);
    if (lQueuedBytes < 0)
        return;
    const uint32 lQueued = static_cast<uint32>(lQueuedBytes) / (2 * sizeof(int16));
    if (lQueued >= MIX_TARGET_FRAMES)
        return;
    const uint32 lFrames = MIX_TARGET_FRAMES - lQueued;
    if (!s_pMixBuffer)
        s_pMixBuffer = static_cast<int16 *>(SDL_malloc(MIX_TARGET_FRAMES * 2 * sizeof(int16)));
    if (!s_pMixBuffer)
        return;
    MixVoices(s_pMixBuffer, lFrames);
    SDL_PutAudioStreamData(s_pAudioStream, s_pMixBuffer, lFrames * 2 * sizeof(int16));
    if (!s_bDumpChecked) {
        s_bDumpChecked = true;
        s_lDumpAppStart = SDL_GetTicksNS();
    }
    // One dump per run: reopening the file after it closed truncated it, and
    // only the last, partial period survived.
    if (!s_pDump && s_lDecodedWaves && !s_bDumpDone) {
        const char *pszDump = SDL_getenv("OPENBLOOD_SOUND_DUMP");
        if (pszDump) {
            const char *pszDelay = SDL_getenv("OPENBLOOD_SOUND_DUMP_DELAY");
            const double dDelay = pszDelay ? atof(pszDelay) : 0.0;
            const double dElapsed = static_cast<double>(SDL_GetTicksNS() - s_lDumpAppStart) / 1000000000.0;
            if (dElapsed >= dDelay && dDelay >= 0.0) {
                s_pDump = SDL_IOFromFile(pszDump, "wb");
                s_lDumpFrames = 0;
            }
        } else {
            s_bDumpChecked = false;
        }
    }
    if (s_pDump) {
        SDL_WriteIO(s_pDump, s_pMixBuffer, lFrames * 2 * sizeof(int16));
        s_lDumpFrames += lFrames;
        uint32 lDumpSeconds = 10;
        const char *pszSeconds = SDL_getenv("OPENBLOOD_SOUND_DUMP_SECONDS");
        if (pszSeconds && atoi(pszSeconds) > 0)
            lDumpSeconds = static_cast<uint32>(atoi(pszSeconds));
        if (s_lDumpFrames >= MIX_OUTPUT_RATE * lDumpSeconds) {
            SDL_CloseIO(s_pDump);
            s_pDump = 0;
            s_bDumpDone = true;
        }
    }
}

} // namespace

bool SoundWriteWaveFile(const char *pszPath, const void *pPcm, uint32 lDataSize, uint32 lChannels, uint32 lRate)
{
    SDL_IOStream *pFile = SDL_IOFromFile(pszPath, "wb");
    if (!pFile)
        return false;
    uint8 aHeader[44];
    SDL_memcpy(aHeader, "RIFF", 4);
    PortWriteU32LE(aHeader + 4, 36 + lDataSize);
    SDL_memcpy(aHeader + 8, "WAVEfmt ", 8);
    PortWriteU32LE(aHeader + 16, 16);
    PortWriteU16LE(aHeader + 20, 1);
    PortWriteU16LE(aHeader + 22, lChannels);
    PortWriteU32LE(aHeader + 24, lRate);
    PortWriteU32LE(aHeader + 28, lRate * lChannels * 2);
    PortWriteU16LE(aHeader + 32, lChannels * 2);
    PortWriteU16LE(aHeader + 34, 16);
    SDL_memcpy(aHeader + 36, "data", 4);
    PortWriteU32LE(aHeader + 40, lDataSize);
    SDL_WriteIO(pFile, aHeader, sizeof(aHeader));
    SDL_WriteIO(pFile, pPcm, lDataSize);
    SDL_CloseIO(pFile);
    return true;
}

void SoundMoviePause(bool bPause)
{
    if (bPause) {
        // The gameplay mix stops for the movie, its reverb tail with it.
        if (s_lPlayingMovies == 0)
            ReverbReset();
        if (s_lPlayingMovies++ == 0 && s_pAudioStream)
            SDL_ClearAudioStream(s_pAudioStream);
    } else if (s_lPlayingMovies) {
        s_lPlayingMovies--;
    }
}

static SModSoundVoice *StartModSound(const void *pWavData, size_t lSize, float fVolume, bool bLoop, const char *pszEmitter)
{
    if (pszEmitter && (!pszEmitter[0] || SDL_strlen(pszEmitter) >= sizeof(s_aModVoices[0].szEmitter)))
        return 0;
    SModSoundVoice *pVoice = 0;
    for (SModSoundVoice &Voice : s_aModVoices) {
        if (pszEmitter && Voice.bActive && SDL_strcmp(Voice.szEmitter, pszEmitter) == 0) {
            pVoice = &Voice;
            break;
        }
        if (!Voice.bActive && !pVoice)
            pVoice = &Voice;
    }
    if (!pVoice && !pszEmitter) {
        // Steal a one-shot, never an emitter's voice or a music layer.
        for (SModSoundVoice &Voice : s_aModVoices) {
            if (!Voice.szEmitter[0] && !Voice.szLayer[0]) {
                pVoice = &Voice;
                break;
            }
        }
    }
    if (!pVoice)
        return 0;
    int16 *pPcm = 0;
    uint32 lFrames = 0, lRate = 0, lChannels = 0;
    if (!DecodeWavToS16(pWavData, lSize, &pPcm, &lFrames, &lRate, &lChannels))
        return 0;
    SDL_free(pVoice->pPcm);
    SDL_zerop(pVoice);
    pVoice->pPcm = pPcm;
    pVoice->lFrames = lFrames;
    pVoice->lChannels = lChannels;
    pVoice->dStep = static_cast<double>(lRate) / static_cast<double>(MIX_OUTPUT_RATE);
    pVoice->fVolume = SDL_clamp(fVolume, 0.0f, 2.0f);
    pVoice->fTargetVolume = pVoice->fVolume;
    pVoice->bLoop = bLoop;
    pVoice->bActive = true;
    if (pszEmitter)
        SDL_strlcpy(pVoice->szEmitter, pszEmitter, sizeof(pVoice->szEmitter));
    return pVoice;
}

bool SoundModPlayWav(const void *pWavData, size_t lSize, float fVolume, bool bLoop, const char *pszEmitter)
{
    return StartModSound(pWavData, lSize, fVolume, bLoop, pszEmitter) != 0;
}

bool SoundModPlayWav3D(const void *pWavData, size_t lSize, float x, float y, float z, float fRange, float fVolume, bool bLoop, const char *pszEmitter)
{
    SModSoundVoice *pVoice = StartModSound(pWavData, lSize, fVolume, bLoop, pszEmitter);
    if (!pVoice)
        return false;
    pVoice->bPositional = true;
    pVoice->vPos[0] = x;
    pVoice->vPos[1] = y;
    pVoice->vPos[2] = z;
    pVoice->fRange = fRange > 10.0f ? fRange : 1200.0f;
    return true;
}

bool SoundModEmitterGain(const char *pszEmitter, float fVolume, float fSeconds, bool bStop)
{
    if (!pszEmitter || !pszEmitter[0])
        return false;
    for (SModSoundVoice &Voice : s_aModVoices) {
        if (!Voice.bActive || SDL_strcmp(Voice.szEmitter, pszEmitter) != 0)
            continue;
        Voice.fTargetVolume = SDL_clamp(fVolume, 0.0f, 2.0f);
        Voice.bStopping = bStop;
        if (fSeconds > 0 && Voice.fTargetVolume != Voice.fVolume)
            Voice.fFadePerSec = SDL_fabsf(Voice.fTargetVolume - Voice.fVolume) / fSeconds;
        else if (bStop) {
            SDL_free(Voice.pPcm);
            SDL_zero(Voice);
        } else {
            Voice.fFadePerSec = 0;
            Voice.fVolume = Voice.fTargetVolume;
        }
        return true;
    }
    return false;
}

bool SoundModSetEmitterPos(const char *pszEmitter, float x, float y, float z)
{
    if (!pszEmitter || !pszEmitter[0])
        return false;
    for (SModSoundVoice &Voice : s_aModVoices) {
        if (!Voice.bActive || SDL_strcmp(Voice.szEmitter, pszEmitter) != 0)
            continue;
        // A voice started with play() becomes positional, with play_3d's
        // default range.
        if (!Voice.bPositional) {
            Voice.bPositional = true;
            Voice.fRange = 1200.0f;
        }
        Voice.vPos[0] = x;
        Voice.vPos[1] = y;
        Voice.vPos[2] = z;
        return true;
    }
    return false;
}

void SoundModStopEmitters()
{
    for (SModSoundVoice &Voice : s_aModVoices) {
        if (Voice.szEmitter[0]) {
            SDL_free(Voice.pPcm);
            SDL_zero(Voice);
        }
    }
}

bool SoundModSetMusicLayer(const char *pszLayer, const void *pWavData, size_t lSize, float fTargetVolume, float fFadeSeconds)
{
    if (!pszLayer || !pszLayer[0])
        return false;
    const float fTarget = SDL_clamp(fTargetVolume, 0.0f, 2.0f);
    const float fFadeRate = fFadeSeconds > 0.05f ? (1.0f / fFadeSeconds) : 20.0f;
    for (int32 i = 0; i < MOD_SOUND_VOICES; i++) {
        if (s_aModVoices[i].bActive && s_aModVoices[i].szLayer[0] &&
            SDL_strcasecmp(s_aModVoices[i].szLayer, pszLayer) == 0) {
            s_aModVoices[i].fTargetVolume = fTarget;
            s_aModVoices[i].fFadePerSec = fFadeRate;
            return true;
        }
    }
    if (!pWavData || !lSize)
        return false;
    int16 *pPcm = 0;
    uint32 lFrames = 0, lRate = 0, lChannels = 0;
    if (!DecodeWavToS16(pWavData, lSize, &pPcm, &lFrames, &lRate, &lChannels))
        return false;
    int32 lSlot = -1;
    for (int32 i = 0; i < MOD_SOUND_VOICES; i++) {
        if (!s_aModVoices[i].bActive) {
            lSlot = i;
            break;
        }
    }
    if (lSlot < 0) {
        SDL_free(pPcm);
        return false;
    }
    SModSoundVoice &V = s_aModVoices[lSlot];
    SDL_zero(V);
    V.pPcm = pPcm;
    V.lFrames = lFrames;
    V.lChannels = lChannels;
    V.dPos = 0.0;
    V.dStep = static_cast<double>(lRate) / static_cast<double>(MIX_OUTPUT_RATE);
    V.fVolume = fFadeSeconds > 0.05f ? 0.0f : fTarget;
    V.fTargetVolume = fTarget;
    V.fFadePerSec = fFadeRate;
    V.bLoop = true;
    V.bActive = true;
    SDL_strlcpy(V.szLayer, pszLayer, sizeof(V.szLayer));
    return true;
}

void SoundModSetPitchScale(float fPitchScale)
{
    s_fModPitchScale = SDL_clamp(fPitchScale, 0.25f, 2.5f);
}

void SoundModSetHighGain(float fGainHF)
{
    s_fHighGainTarget = SDL_clamp(fGainHF, 0.0f, 1.0f);
}

void SoundModStopAll()
{
    // The mods are going: their filter on the game's sounds ends with them.
    s_fHighGainTarget = 1.0f;
    s_fModPitchScale = 1.0f;
    for (int32 i = 0; i < MOD_SOUND_VOICES; i++) {
        SDL_free(s_aModVoices[i].pPcm);
        SDL_zero(s_aModVoices[i]);
    }
}

ZDllSoundSDL::ZDllSoundSDL()
{
    m_lReplySize = 0;
    m_lCmdFrameSize = SYNTH_CMD_FRAME_SIZE;
    m_pCmdFrameBuffer = s_CmdFrameBuffer;
    m_bMemStream = false;
    WriteEndMarker(s_SynthReplies.commands);
}

ZDllSoundSDL::~ZDllSoundSDL()
{
    StopAllVoices();
    SoundModStopAll();
    // The cached waves may still hold PC stream readers.
    FreeWaveCache();
    PcStreamsShutdown();
    PcEffectsShutdown();
    RoomEffectsShutdown();
    ForgetRoomReverbs();
    if (s_pAudioStream) {
        SDL_DestroyAudioStream(s_pAudioStream);
        s_pAudioStream = 0;
    }
    SDL_free(s_pMixBuffer);
    s_pMixBuffer = 0;
    SDL_free(s_pStreamScratch);
    s_pStreamScratch = 0;
    if (s_pDump) {
        SDL_CloseIO(s_pDump);
        s_pDump = 0;
        s_bDumpDone = true;
    }
    SDL_free(s_pWaveData);
    s_pWaveData = 0;
    s_lWaveDataSize = 0;
    SDL_free(s_pWaveHeaderData);
    s_pWaveHeaderData = 0;
    s_lWaveHeaderDataSize = 0;
}

bool ZDllSoundSDL::InstallSynthesizer()
{
    return true;
}

void ZDllSoundSDL::InstallWavesWait() {}

int32 ZDllSoundSDL::IsDVDReady()
{
    return 1;
}

void ZDllSoundSDL::SendDVDReadyRequest() {}

void ZDllSoundSDL::SendDVDUnlockRequest() {}

bool ZDllSoundSDL::InstallWaves(int32 lSize, const char *pszFilename)
{
    SDL_free(s_pWaveData);
    s_pWaveData = 0;
    s_lWaveDataSize = 0;
    StopAllVoices();
    // Cached waves are keyed by header offset, which a new bank reuses.
    FreeWaveCache();
    if (lSize <= 0 || !pszFilename)
        return false;
    s_pWaveData = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lSize)));
    if (!s_pWaveData)
        return false;
    if (g_pSysFile->Load(pszFilename, s_pWaveData, lSize, 0, false) != lSize) {
        SDL_free(s_pWaveData);
        s_pWaveData = 0;
        return false;
    }
    s_lWaveDataSize = static_cast<uint32>(lSize);
    SDL_Log("sound: wave bank %s, %d bytes", pszFilename, lSize);
    // The engine installs the sound data, the header table and then the bank.
    PcEffectsInstall(this, s_szWaveHeaderFile, s_pWaveHeaderData, s_lWaveHeaderDataSize, DecodePs2BankedWave);
    return true;
}

bool ZDllSoundSDL::InstallWaveHeaders(int32 lSize, const char *pszFilename)
{
    SDL_free(s_pWaveHeaderData);
    s_pWaveHeaderData = 0;
    s_lWaveHeaderDataSize = 0;
    s_szWaveHeaderFile[0] = 0;
    FreeWaveCache();
    StopAllVoices();
    // The PC pairs are per scene; InstallWaves makes the new scene's.
    PcEffectsShutdown();
    if (lSize <= 0 || !pszFilename)
        return false;
    s_pWaveHeaderData = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lSize)));
    if (!s_pWaveHeaderData)
        return false;
    if (g_pSysFile->Load(pszFilename, s_pWaveHeaderData, lSize, 0, false) != lSize) {
        SDL_free(s_pWaveHeaderData);
        s_pWaveHeaderData = 0;
        return false;
    }
    s_lWaveHeaderDataSize = static_cast<uint32>(lSize);
    SDL_strlcpy(s_szWaveHeaderFile, pszFilename, sizeof(s_szWaveHeaderFile));
    SDL_Log("sound: wave header table %s, %d bytes", pszFilename, lSize);
    if (PcStreamsNative()) {
        uint32 lStreamed = 0;
        const uint32 lMapped = CountNativePcStreams(this, s_pWaveHeaderData, s_lWaveHeaderDataSize, &lStreamed);
        SDL_Log("pc audio: %u of %u streamed waves of %s playable from the PC stream file", lMapped, lStreamed,
            pszFilename);
    } else if (PcStreamsActive()) {
        uint32 lStreamed = 0;
        const uint32 lMapped = CountPcStreams(s_pWaveHeaderData, s_lWaveHeaderDataSize, &lStreamed);
        SDL_Log("pc audio: %u of %u streams of %s from pc_eng.str", lMapped, lStreamed, pszFilename);
    }
    // Rooms are per scene; their reverb is worked out again on the first
    // frame. With the reverb on, the PC data is read now, while the scene
    // loads, rather than in that frame; with it off the scene is only named,
    // so turning it on from the Sound menu (UseEAX) reads it then.
    ForgetRoomReverbs();
    RoomEffectsSetScene(pszFilename);
    if (Settings().lReverb == REVERB_ROOM)
        RoomEffectsCount();
    return true;
}

bool ZDllSoundSDL::InstallStreamWaves(int32, const char *pszFilename)
{
    if (pszFilename) {
        // A cached PC wave still being read points into the stream indexes.
        if (PcStreamsActive() && SDL_strcmp(s_szStreamFile, pszFilename) != 0) {
            StopAllVoices();
            FreeWaveCache();
        }
        SDL_strlcpy(s_szStreamFile, pszFilename, sizeof(s_szStreamFile));
        SDL_Log("sound: stream file %s", s_szStreamFile);
        PcStreamsInstall(s_szStreamFile);
    }
    return true;
}

void ZDllSoundSDL::SetMasterVolume(int32 lVolume)
{
    if (lVolume < 0)
        lVolume = 0;
    else if (lVolume > 100)
        lVolume = 100;
    ZDllSound::SetMasterVolume(lVolume);
    s_fMasterVolume = m_fMasterVolume;
}

// The PS2 synthesizer mixes the movie audio and takes its level from the
// frame's SYNTH_CMD_FMV_VOLUME. The port's movie player has its own SDL stream
// and applies the movie volume when it opens (MovieVolume, the Sound menu's
// Audio_Volume_Movie, which the original ZPS2Video constructor reads for this
// call), so only the engine's copy of the value is kept here.
void ZDllSoundSDL::SetFmvVolume(int32 lVolume)
{
    if (lVolume < 0)
        lVolume = 0;
    else if (lVolume > 100)
        lVolume = 100;
    ZDllSound::SetFmvVolume(lVolume);
}

void ZDllSoundSDL::PopScene()
{
    StopAllVoices();
    FreeWaveCache();
    ForgetRoomReverbs();
    ZDllSound::PopScene();
}

bool ZDllSoundSDL::SendCmdFrameBuffer()
{
    if (SoundLogEnabled()) {
        // Every sound object the script keeps alive, whether or not it ever
        // reaches the mixer: a line that the game waits for can exist here
        // without a wave or without becoming audible.
        static uint64 s_lLastDump;
        const uint64 lNow = SDL_GetTicksNS();
        if (lNow - s_lLastDump > 2000000000ull) {
            s_lLastDump = lNow;
            ZGEOM *pListenerGeom = GetListener();
            ZGROUP *pListenerRoom = GetCurrentRoom(pListenerGeom);
            SDL_Log("sound: listener room=%p root=%p pos=%.0f,%.0f,%.0f", static_cast<void *>(pListenerRoom),
                static_cast<void *>(g_pEngineData->m_pRoot), m_vListener[0], m_vListener[1], m_vListener[2]);
            RefRun RRun;
            m_rtSources.RunInitNxtRef(&RRun);
            for (REF rSource = m_rtSources.RunNxtRef(&RRun); RRun._RunPtr;
                rSource = m_rtSources.RunNxtRef(&RRun)) {
                ZSoundObject *pSnd = g_pEngineData->SRefToPtr(rSource);
                if (!pSnd)
                    continue;
                const SWave *pWave = pSnd->GetWave();
                const V3 &vPos = pSnd->GetPosition();
                const float fDx = vPos[0] - m_vListener[0];
                const float fDy = vPos[1] - m_vListener[1];
                const float fDz = vPos[2] - m_vListener[2];
                const float fDist = sqrtf(fDx * fDx + fDy * fDy + fDz * fDz);
                SDL_Log("sound: src ref=%x state=%d wave=%06x type=%d vol=%.1f len=%.2f con=%x dist=%.0f pos=%.0f,%.0f,%.0f max=%d min=%.0f", static_cast<uint32>(rSource),
                    static_cast<int32>(pSnd->GetState()), pWave ? pWave->m_lHeaderOffset : 0,
                    static_cast<int32>(pSnd->GetSourceType()), pSnd->GetCurrentVolume(), pSnd->GetWaveLength(),
                    pSnd->SoundCon, fDist,
                    vPos[0], vPos[1], vPos[2], pSnd->m_iMaxDistModel, pSnd->GetMinDistance());
            }
        }
    }
    if (!ZDllSound::SendCmdFrameBuffer())
        return false;
    PumpStreamedWaves();
    char *pFrame = GetCmdFrameBuffer();
    uint32 lOffset = 0;
    while (lOffset + sizeof(SSynthCmdBase) <= SYNTH_CMD_FRAME_SIZE) {
        const SSynthCmdBase *pCmd = reinterpret_cast<const SSynthCmdBase *>(pFrame + lOffset);
        if (pCmd->m_lType == SYNTH_CMD_END_MARKER || pCmd->m_lSize < sizeof(SSynthCmdBase))
            break;
        switch (pCmd->m_lType) {
        case SYNTH_CMD_START_SOUND: {
            const SStartSoundBase *pStart = reinterpret_cast<const SStartSoundBase *>(pCmd);
            SVoice *pStarted = ApplyStartSound(pStart);
            // SYNTHCD reserves these replies for streams. The EE adds two
            // seconds while a stream is pending and subtracts them on start.
            if (pStarted && pStarted->pWave->bStreamed && (pStart->m_lFlags & 1)) {
                ReplyStreamStarted(pStart->m_lSndRef, pStarted->pWave->pLipEntry);
            }
            break;
        }
        case SYNTH_CMD_REMOVE_SOUND:
            ApplyRemoveSound(reinterpret_cast<const SCmdRemoveSound *>(pCmd)->m_lGeomRef);
            break;
        case SYNTH_CMD_PAUSE_SOUND:
            ApplyPauseSound(reinterpret_cast<const SCmdPauseSound *>(pCmd)->m_lSndRef);
            break;
        default:
            break;
        }
        lOffset += pCmd->m_lSize;
    }
    s_lEaxSources = 0;
    const bool bReverb = Settings().lReverb == REVERB_ROOM;
    // Switched in game: no tail left from before it was turned off.
    if (bReverb != s_bReverb)
        ReverbReset();
    s_bReverb = bReverb;
    if (s_bReverb)
        UpdateRoomReverb(static_cast<ZROOM *>(GetCurrentRoom(GetListener())), m_vListener);
    RenderAudio();
    return true;
}

void ZDllSoundSDL::MuteAllWaves(float)
{
    StopAllVoices();
}

void ZDllSoundSDL::BuildFrame(LINKSORTREFTAB &rtPrioritized, REFTAB32 &rtStoppedSources,
    REFTAB32 &rtDeletedSources)
{
    // The sound timer counts down by one frame delta per BuildFrame call, so a
    // second call in the same game frame takes another delta off every voice.
    // Scene transitions do exactly that, which drained a line's timer to zero
    // before it had played and made the dialogue advance early.
    static int32 s_lLastBuild;
    const int32 lNow = g_pSysInterface->m_fRealTime.secs;
    if (lNow == s_lLastBuild) {
        if (SoundLogEnabled()) {
            static uint32 s_lSkipped;
            if ((s_lSkipped++ % 10) == 0)
                SDL_Log("sound: duplicate frame build skipped");
        }
        // Leave out only the source commands. The removes for this pass's
        // deleted sources must still go out (the engine does not offer them
        // again), and the frame must end in an end marker: RenderFrame has
        // already written its pause commands, and SendCmdFrameBuffer breaks
        // into the debugger when the frame does not end where m_pCmdDat
        // points.
        LINKSORTREFTAB rtNoSources;
        ZDllSound::BuildFrame(rtNoSources, rtStoppedSources, rtDeletedSources);
        return;
    }
    s_lLastBuild = lNow;
    ZDllSound::BuildFrame(rtPrioritized, rtStoppedSources, rtDeletedSources);
}

void ZDllSoundSDL::AddSourceCommand(ZSoundObject *pSndObj, SStartSoundBase *pCmd)
{
    pCmd->m_lType = SYNTH_CMD_START_SOUND;
    pCmd->m_lSize = sizeof(SStartSoundBase);

    // The PS2 build's AddSourceCommand gives positional sources the cone
    // volume from the listener, attenuates them past their minimum distance
    // and halves them. Skipping that step left the ambience at twice its
    // intended level and buried the dialogue under it.
    float fChannelVolume;
    const ZAudioTypes::EType eType = pSndObj->GetSourceType();
    float fVolume;
    // The volume without the occlusion's level drop, which EAX replaces with
    // its filter for the sources that have one (ApplyStartSound).
    float fOpenVolume;
    // What the EAX source would be (ApplyStartSound and MixVoices use it).
    SEaxSource Eax;
    SDL_zero(Eax);
    Eax.lRef = pCmd->m_lSndRef;
    const int32 lOcclusion = m_pSoundGraph ? m_pSoundGraph->GetPathOcclusion(pCmd->m_lPathIdx) : 0;
    const bool bPcVersion = Settings().lVersion == GAME_VERSION_PC;
    if (eType == ZAudioTypes::Base || eType == ZAudioTypes::LocationSounds) {
        ZGEOM *pPlayer = GetPlayerListener();
        if (!m_bMultiListener && pPlayer && eType == ZAudioTypes::Base &&
            pSndObj->GetInnerConeAngle() != 360.0f) {
            M33 mPlayerRot;
            V3 vPlayerPos;
            pPlayer->GetRootTM(mPlayerRot, vPlayerPos);
            vPlayerPos[1] += 180.0f;
            fVolume = GetSndVolume(vPlayerPos, pSndObj);
        } else {
            fVolume = GetSndVolume(m_vListener, pSndObj);
        }
        fChannelVolume = fVolume;
        fOpenVolume = fVolume;
        // PC _ZSoundBufferDS (0x004d3740) subtracts linear exit occlusion from
        // the buffer base volume (0..100) before DirectSound3D applies distance
        // attenuation, and sets DSBCAPS_MUTE3DATMAXDISTANCE (0x004d2940).
        if (bPcVersion && lOcclusion > 0) {
            fVolume -= static_cast<float>(lOcclusion) * (100.0f / 16383.0f);
            if (fVolume < 0.0f)
                fVolume = 0.0f;
        }
        V3 vDistance;
        vsub(vDistance, pSndObj->GetPosition(), m_vListener);
        const float fDistance = vlen(vDistance);
        const float fMinDistance = pSndObj->GetMinDistance();
        const float fMaxDistSq = pSndObj->GetMaxDistSquared();
        float fScale = 1.0f;
        if (bPcVersion && fMaxDistSq > 0.0f && fDistance * fDistance >= fMaxDistSq) {
            fScale = 0.0f;
        } else if (fDistance > fMinDistance && fDistance > 0.0f) {
            fScale = fMinDistance / fDistance;
        }
        // PS2 halves positional sources (soundps2.cpp:509); PC DirectSound3D
        // (ZDllSoundWintel::AddSourceCommand, 0x004d6ff0) keeps full volume.
        if (!bPcVersion)
            fScale *= 0.5f;
        // The reverb send starts from the level before distance; a buffer
        // muted at its maximum distance sends nothing either. DirectSound 3D
        // takes the game's units as centimetres (distance factor 0.01 in
        // ZSoundListenerDS, 0x004d4020).
        Eax.fSendVolume = fScale > 0.0f ? fOpenVolume * (bPcVersion ? 1.0f : 0.5f) / 100.0f : 0.0f;
        Eax.fDistance = fDistance * 0.01f;
        Eax.fMinDistance = fMinDistance * 0.01f;
        fVolume *= fScale;
        fOpenVolume *= fScale;
    } else {
        fVolume = pSndObj->GetConeVolume();
        fChannelVolume = fVolume;
        fOpenVolume = fVolume;
    }
    const int32 lVolume = SynthVolume(fVolume);
    // PC _ZSoundBufferDS (0x004d3740), with EAX: -(1 - openness) * 4500 mB of
    // lOcclusion for each exit on the source's path.
    if (Settings().lReverb == REVERB_ROOM) {
        Eax.lOpenVolume = SynthVolume(fOpenVolume);
        Eax.fOcclusion = m_pSoundGraph ? m_pSoundGraph->GetPathEaxOcclusion(pCmd->m_lPathIdx) : 0.0f;
        RememberEaxSource(Eax);
    }
    const int32 lChannelVolume = fChannelVolume > 0.0f ? static_cast<int32>(SDL_min(fChannelVolume, 100.0f) * SYNTH_VOLUME_FULL_SCALE / 100.0f) : 0;
    pCmd->m_lVolume = bPcVersion ? lVolume : SDL_max(0, lVolume - lOcclusion);
    pCmd->m_lVolumeL = lChannelVolume;
    pCmd->m_lVolumeR = lChannelVolume;
    pCmd->m_lVolumeS = lChannelVolume;
    pCmd->m_lVolumeLS = lChannelVolume;
    pCmd->m_lVolumeRS = lChannelVolume;

    s_vModListenerPos[0] = m_vRealListenerPos[0];
    s_vModListenerPos[1] = m_vRealListenerPos[1];
    s_vModListenerPos[2] = m_vRealListenerPos[2];
    SDL_memcpy(s_mModListener, m_mListener, sizeof(s_mModListener));

    pCmd->m_lAngleH = 0;
    if (eType == ZAudioTypes::Base || eType == ZAudioTypes::LocationSounds) {
        V3 vDirection;
        vsub(vDirection, pSndObj->GetPosition(), m_vRealListenerPos);
        if (vDirection[0] != 0.0f || vDirection[1] != 0.0f || vDirection[2] != 0.0f) {
            vmtmul(vDirection, m_mListener);
            pCmd->m_lAngleH = static_cast<int32>(RadToDeg(GetAngle(vDirection[2], vDirection[0])));
        }
    }

    int32 lPitch = pSndObj->GetPitch();
    if (pSndObj->GetGroup())
        lPitch += static_cast<int32>(pSndObj->GetGroup()->GetPitch());
    if (lPitch < 0) {
        const float fMagnitude = static_cast<float>(-lPitch);
        lPitch = static_cast<int32>(4096.0f * (1.0f / (fMagnitude / 1200.0f + 1.0f)));
    } else {
        lPitch = static_cast<int32>(4096.0f * (1.0f + static_cast<float>(lPitch) / 1200.0f));
    }
    pCmd->m_lPitch = lPitch;
    if (SoundLogEnabled() && pSndObj->GetTimeLeft() > 5.0f) {
        static uint32 s_lTrace;
        if ((s_lTrace++ % 30) == 0)
            SDL_Log("sound: left ref=%x left=%.2f delta=%d pitch=%d engine=%.2f", pCmd->m_lSndRef,
                pSndObj->GetTimeLeft(), pSndObj->m_lDeltaPitch, pSndObj->m_lPitch,
                static_cast<double>(g_pSysInterface->m_fRealTime.secs) / 1024.0);
    }
    // Keep the engine's remaining-time counter tied to what the mixer has
    // actually played. During scene transitions and engine pauses the counter
    // is decremented extra times, which made a line report itself finished
    // seconds early and the dialogue advance to the next line over the top of
    // the previous one.
    SVoice *pVoice = FindVoice(pCmd->m_lSndRef);
    if (pVoice && pVoice->pWave->lHeaderOffset == pCmd->m_lHeaderOffset && !pVoice->bLoop && pVoice->dStep > 0.0) {
        const double dLeft = (static_cast<double>(WaveTotalFrames(pVoice->pWave)) - pVoice->dPos) /
            (pVoice->dStep * MIX_OUTPUT_RATE);
        pSndObj->SetTimeLeft(dLeft > 0.0 ? static_cast<float>(dLeft) : 0.0f);
    }
    if (SoundLogEnabled() && (pCmd->m_lFlags & 1))
        SDL_Log("sound: cmd ref=%x wave=%06x dur=%.2f loops=%d timeleft=%.2f pitch=%d offset=%.2f",
            pCmd->m_lSndRef, pCmd->m_lHeaderOffset, pSndObj->GetWaveLength(), pCmd->m_bLooping,
            pSndObj->GetTimeLeft(), pCmd->m_lPitch, static_cast<float>(pCmd->m_lStartOffset) / 256.0f);
}

// The EE emits one occlusion filter per exit. SYNTHCD subtracts one third
// of each filter amount from the source level before calculating stereo gains.
int32 ZSoundGraph::GetPathOcclusion(int32 lPath) const
{
    if (lPath < 0 || lPath >= m_lNumPathes || lPath >= static_cast<int32>(SDL_arraysize(m_Pathes)))
        return 0;
    const SPath &Path = m_Pathes[lPath];
    // PC _ZSoundBufferDS (0x004d3740, non-EAX path) subtracts (1 - openness) * 50
    // linearly from the 0..100 buffer volume per closed exit.
    if (Settings().lVersion == GAME_VERSION_PC) {
        float fOcclusion = 0.0f;
        for (int32 i = 0; i < Path.m_lNumConnections && i < static_cast<int32>(SDL_arraysize(Path.m_Filters)); i++) {
            const SFilter &Filter = Path.m_Filters[i];
            if (Filter.m_lType == FILTER_TYPE_OCCLUSION && Filter.m_lIdx < m_lNumExits)
                fOcclusion += (1.0f - m_pExits[Filter.m_lIdx].m_fOpenness) * 50.0f;
        }
        return static_cast<int32>(SDL_clamp(fOcclusion, 0.0f, 100.0f) * (16383.0f / 100.0f));
    }
    int32 lOcclusion = 0;
    for (int32 i = 0; i < Path.m_lNumConnections && i < static_cast<int32>(SDL_arraysize(Path.m_Filters)); i++) {
        const SFilter &Filter = Path.m_Filters[i];
        if (Filter.m_lType == FILTER_TYPE_OCCLUSION && Filter.m_lIdx < m_lNumExits) {
            const float fClosed = 1.0f - m_pExits[Filter.m_lIdx].m_fOpenness;
            lOcclusion += static_cast<int32>(fClosed * fClosed * 16384.0f) / 3;
        }
    }
    return SDL_min(lOcclusion, 16384);
}

// The PC's EAX lOcclusion for a path (_ZSoundBufferDS, 0x004d3740): each
// occlusion filter adds -(1 - openness) * 4500 mB; the frame builder
// (0x004d6be0) sends the exit's openness as it is. EAX takes -10000 at most.
float ZSoundGraph::GetPathEaxOcclusion(int32 lPath) const
{
    if (lPath < 0 || lPath >= m_lNumPathes || lPath >= static_cast<int32>(SDL_arraysize(m_Pathes)))
        return 0.0f;
    const SPath &Path = m_Pathes[lPath];
    float fOcclusion = 0.0f;
    for (int32 i = 0; i < Path.m_lNumConnections && i < static_cast<int32>(SDL_arraysize(Path.m_Filters)); i++) {
        const SFilter &Filter = Path.m_Filters[i];
        if (Filter.m_lType == FILTER_TYPE_OCCLUSION && Filter.m_lIdx < m_lNumExits)
            fOcclusion -= (1.0f - m_pExits[Filter.m_lIdx].m_fOpenness) * 4500.0f;
    }
    return SDL_clamp(fOcclusion, -10000.0f, 0.0f);
}

void ZDllSoundSDL::AddListenerCommands() {}

void ZDllSoundSDL::FreeSynth()
{
    SDL_zeroa(s_aPoseOwners);
}

char *ZDllSoundSDL::GetSynthCmdArray()
{
    return reinterpret_cast<char *>(&s_SynthReplies);
}

bool ZDllSoundSDL::SynthModuleReady()
{
    return true;
}

void ZDllSoundSDL::ResetSynthReady() {}

void ZDllSoundSDL::SignalSoundEngineReady()
{
    m_lReplySize = 0;
    WriteEndMarker(s_SynthReplies.commands);
}

bool ZDllSoundSDL::FrameReady()
{
    return m_lReplySize != 0;
}

bool SoundAdvanceSpeechPose(uint32 soundRef, uint32 block, uint32 poses, char *buffer)
{
    SVoice *voice = FindVoice(soundRef);
    if (!voice || !voice->pWave->pLipEntry)
        return false;
    for (uint32 i = 0; i < SYNTH_METADATA_BUFFER_COUNT; ++i) {
        if (s_aPoseOwners[i] == soundRef && buffer == s_SynthReplies.metadata[i])
            return PcStreamReadLipBlock(*voice->pWave->pLipEntry, block, poses, buffer);
    }
    return false;
}

void ZDllSoundSDL::ReplyStreamStarted(uint32 lSoundRef, const SPcStreamEntry *entry)
{
    if (m_lReplySize + 2 * sizeof(SCmdSourceRef) + sizeof(SSynthCmdBase) > sizeof(s_SynthReplies.commands))
        return;
    // The metadata notification uses the started-listeners chain. The
    // SOURCE_STARTED reply frees that chain, so publish the poses first.
    if (entry && m_lReplySize + sizeof(SCmdSourceMetadata) + 2 * sizeof(SCmdSourceRef) + sizeof(SSynthCmdBase) <= sizeof(s_SynthReplies.commands)) {
        for (uint32 i = 0; i < SYNTH_METADATA_BUFFER_COUNT; ++i) {
            if (s_aPoseOwners[i] && g_pEngineData->SRefToPtr(s_aPoseOwners[i]))
                continue;
            if (PcStreamReadLipBlock(*entry, 0, 0, s_SynthReplies.metadata[i])) {
                s_aPoseOwners[i] = lSoundRef;
                SCmdSourceMetadata *meta = reinterpret_cast<SCmdSourceMetadata *>(s_SynthReplies.commands + m_lReplySize);
                meta->m_lType = SYNTH_CMD_SOURCE_METADATA_READY;
                meta->m_lSize = sizeof(*meta);
                meta->m_lGeomRef = lSoundRef;
                meta->m_lBufferIndex = i;
                m_lReplySize += sizeof(*meta);
            }
            break;
        }
    }
    SCmdSourceRef *pReply = reinterpret_cast<SCmdSourceRef *>(s_SynthReplies.commands + m_lReplySize);
    pReply[0].m_lType = SYNTH_CMD_SOURCE_UPDATED;
    pReply[0].m_lSize = sizeof(SCmdSourceRef);
    pReply[0].m_lGeomRef = lSoundRef;
    pReply[1] = pReply[0];
    pReply[1].m_lType = SYNTH_CMD_SOURCE_STARTED;
    m_lReplySize += 2 * sizeof(SCmdSourceRef);
    WriteEndMarker(s_SynthReplies.commands + m_lReplySize);
}
