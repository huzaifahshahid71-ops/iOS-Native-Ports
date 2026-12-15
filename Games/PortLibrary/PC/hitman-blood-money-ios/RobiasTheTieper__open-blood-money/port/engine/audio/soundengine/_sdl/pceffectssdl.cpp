// The PC release's banked sound effects for the PS2 game (pceffectssdl.h).
#include "engine/audio/soundengine/_sdl/pceffectssdl.h"
#include "engine/audio/soundengine/_sdl/roomeffectsdl.h"
#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiotypes/audiotype_wave.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcsound.h"
#include "engine/system/_sdl/pcdata/pcsoundmap.h"
#include "engine/system/_sdl/settingssdl.h"
#include <SDL3/SDL.h>
#include <stdlib.h>

namespace {

enum {
    SCENE_PATH_MAX = 260,
    PATH_MAX_BYTES = SETTINGS_PATH_MAX + SCENE_PATH_MAX
};

// A PS2 wave header record and the PC record that replaces it.
struct SEffectPair {
    uint32 lPs2;
    uint32 lPc;
};

uint8 *s_pPcWhd;
size_t s_lPcWhdSize;
uint8 *s_pPcWav;
size_t s_lPcWavSize;
SEffectPair *s_pPairs;
uint32 s_lPairs;

int SDLCALL ComparePairs(const void *pA, const void *pB)
{
    const uint32 a = static_cast<const SEffectPair *>(pA)->lPs2, b = static_cast<const SEffectPair *>(pB)->lPs2;
    return a < b ? -1 : a > b ? 1
                              : 0;
}

const SEffectPair *FindPair(uint32 lPs2)
{
    uint32 lLow = 0, lHigh = s_lPairs;
    while (lLow < lHigh) {
        const uint32 lMid = (lLow + lHigh) / 2;
        if (s_pPairs[lMid].lPs2 < lPs2)
            lLow = lMid + 1;
        else
            lHigh = lMid;
    }
    return lLow < s_lPairs && s_pPairs[lLow].lPs2 == lPs2 ? &s_pPairs[lLow] : 0;
}

bool HasPair(uint32 lPs2)
{
    for (uint32 i = 0; i != s_lPairs; i++) {
        if (s_pPairs[i].lPs2 == lPs2)
            return true;
    }
    return false;
}

// The PC wave of record lPc, decoded with pcsound.cpp (malloc'd).
bool DecodePc(uint32 lPc, SWaveHeaderFields *pFields, int16 **ppPcm, uint32 *plFrames)
{
    return PcSoundReadWaveHeader(s_pPcWhd, s_lPcWhdSize, lPc, pFields) && !(pFields->wDataInStreams & WAVE_HEADER_IN_STREAM) &&
        PcSoundDecodeBankedWave(s_pPcWav, s_lPcWavSize, *pFields, ppPcm, plFrames);
}

// The rates of the two records, for PcSoundPreferPc.
bool PcWaveIsBetter(const SSoundMapWave &Ps2, const SSoundMapWave &Pc, const uint8 *pPs2Whd, uint32 lPs2WhdSize)
{
    SWaveHeaderFields A, B;
    if (!PcSoundReadWaveHeader(pPs2Whd, lPs2WhdSize, Ps2.lHeaderOffset, &A) ||
        !PcSoundReadWaveHeader(s_pPcWhd, s_lPcWhdSize, Pc.lHeaderOffset, &B))
        return false;
    return PcSoundPreferPc(A.lRate, B.lRate, Ps2.fDuration, Pc.fDuration);
}

// A pair made by position is used only when the PC wave sounds like the PS2
// one: their loudness over the PS2 wave's length correlates
// (PcSoundPositionPairAccepted).
bool SoundsAlike(const SSoundMapWave &Ps2, const SSoundMapWave &Pc, PcEffectsDecodePs2Fn pfnDecodePs2,
    double *pdEnvelope)
{
    *pdEnvelope = PC_SOUND_ENVELOPE_UNMEASURED;
    uint32 lPs2Frames = 0, lPs2Rate = 0;
    int16 *pPs2 = pfnDecodePs2 ? pfnDecodePs2(Ps2.lHeaderOffset, &lPs2Frames, &lPs2Rate) : 0;
    if (!pPs2)
        return false;
    SWaveHeaderFields Fields;
    int16 *pPc = 0;
    uint32 lPcFrames = 0;
    bool bAlike = false;
    if (DecodePc(Pc.lHeaderOffset, &Fields, &pPc, &lPcFrames) && Fields.lChannels == 1) {
        *pdEnvelope = PcSoundEnvelopeCorrelation(pPs2, lPs2Frames, lPs2Rate, pPc, lPcFrames, Fields.lRate);
        bAlike = PcSoundPositionPairAccepted(*pdEnvelope, Ps2, Pc);
    }
    free(pPc);
    SDL_free(pPs2);
    return bAlike;
}

} // namespace

void PcEffectsShutdown()
{
    SDL_free(s_pPcWhd);
    SDL_free(s_pPcWav);
    SDL_free(s_pPairs);
    s_pPcWhd = 0;
    s_pPcWav = 0;
    s_pPairs = 0;
    s_lPcWhdSize = 0;
    s_lPcWavSize = 0;
    s_lPairs = 0;
}

void PcEffectsInstall(ZDllSound *pSound, const char *pszWaveHeaderFile, const uint8 *pPs2Whd, uint32 lPs2WhdSize,
    PcEffectsDecodePs2Fn pfnDecodePs2)
{
    PcEffectsShutdown();
    const SSettingsSDL &S = Settings();
    if (!S.bPcSoundEffects || !SettingsPcInstall()[0] || PcDataActive() || !pSound || !pPs2Whd)
        return;
    const uint64 lStart = SDL_GetTicksNS();
    char szZip[PATH_MAX_BYTES], szWhd[PATH_MAX_BYTES], szWav[PATH_MAX_BYTES];
    if (!PcSceneZipPath(pszWaveHeaderFile, szZip, sizeof(szZip)) ||
        !PcSceneSiblingPath(szZip, ".whd", szWhd, sizeof(szWhd)) ||
        !PcSceneSiblingPath(szZip, ".wav", szWav, sizeof(szWav))) {
        SDL_Log("pc effects: no PC scene for %s", pszWaveHeaderFile ? pszWaveHeaderFile : "?");
        return;
    }
    uint32 lSndSize = 0;
    uint8 *pPcSnd = PcSceneZipMember(szZip, ".snd", &lSndSize);
    s_pPcWhd = static_cast<uint8 *>(SDL_LoadFile(szWhd, &s_lPcWhdSize));
    s_pPcWav = static_cast<uint8 *>(SDL_LoadFile(szWav, &s_lPcWavSize));
    const uint32 lPs2Count = pSound->GetPackedObjectTypeCount(ZAudioTypes::Wave);
    const uint32 lPcCount = pPcSnd ? PcSoundWaveTableCount(pPcSnd, lSndSize) : 0;
    SSoundMapWave *pPs2 = static_cast<SSoundMapWave *>(SDL_calloc(lPs2Count + 1, sizeof(SSoundMapWave)));
    SSoundMapWave *pPc = static_cast<SSoundMapWave *>(SDL_calloc(lPcCount + 1, sizeof(SSoundMapWave)));
    int32 *pIndex = static_cast<int32 *>(SDL_calloc(lPs2Count + 1, sizeof(int32)));
    uint8 *pKind = static_cast<uint8 *>(SDL_calloc(lPs2Count + 1, 1));
    s_pPairs = static_cast<SEffectPair *>(SDL_calloc(lPs2Count + 1, sizeof(SEffectPair)));
    if (!pPcSnd || !s_pPcWhd || !s_pPcWav || !lPcCount || !pPs2 || !pPc || !pIndex || !pKind || !s_pPairs) {
        SDL_Log("pc effects: cannot read the PC scene %s", szZip);
        SDL_free(pPcSnd);
        SDL_free(pPs2);
        SDL_free(pPc);
        SDL_free(pIndex);
        SDL_free(pKind);
        PcEffectsShutdown();
        return;
    }
    for (uint32 i = 0; i != lPs2Count; i++) {
        const SWave *pWave = static_cast<const SWave *>(pSound->GetPackedObjectTypeAt(ZAudioTypes::Wave, i));
        if (pWave)
            PcSoundDescribeWave(pWave->m_lHeaderOffset, pWave->m_fDuration, pWave->m_Filler1, pPs2Whd, lPs2WhdSize,
                &pPs2[i]);
    }
    PcSoundReadWaveTable(pPcSnd, lSndSize, s_pPcWhd, s_lPcWhdSize, pPc, lPcCount);
    SDL_free(pPcSnd);
    PcSoundPairWaves(pPs2, lPs2Count, pPc, lPcCount, pIndex, pKind);

    // Pairs of the same duration first; a record several table entries share
    // takes its first pair.
    uint32 lBanked = 0, lSame = 0, lByPosition = 0, lRejected = 0, lRetimed = 0, lLowerRate = 0;
    for (uint32 i = 0; i != lPs2Count; i++) {
        if (!pPs2[i].bHasHeader || pPs2[i].bStreamed)
            continue;
        lBanked++;
        if (pKind[i] != SOUND_PAIR_SAME || HasPair(pPs2[i].lHeaderOffset))
            continue;
        if (!PcWaveIsBetter(pPs2[i], pPc[pIndex[i]], pPs2Whd, lPs2WhdSize)) {
            lLowerRate++;
            continue;
        }
        s_pPairs[s_lPairs].lPs2 = pPs2[i].lHeaderOffset;
        s_pPairs[s_lPairs].lPc = pPc[pIndex[i]].lHeaderOffset;
        s_lPairs++;
        lSame++;
    }
    const bool bLog = SDL_getenv("OPENBLOOD_SOUND_LOG") != 0;
    for (uint32 i = 0; i != lPs2Count; i++) {
        if (!pPs2[i].bHasHeader || pPs2[i].bStreamed || pKind[i] != SOUND_PAIR_BY_POSITION ||
            HasPair(pPs2[i].lHeaderOffset))
            continue;
        const SSoundMapWave &Pc = pPc[pIndex[i]];
        if (!PcWaveIsBetter(pPs2[i], Pc, pPs2Whd, lPs2WhdSize)) {
            lLowerRate++;
            continue;
        }
        double dEnvelope = 0.0;
        const bool bAlike = SoundsAlike(pPs2[i], Pc, pfnDecodePs2, &dEnvelope);
        if (bLog) {
            const char *pszName = PcSoundWaveHeaderName(s_pPcWhd, s_lPcWhdSize, Pc.lHeaderOffset);
            SDL_Log("pc effects: wave %06x (%.3f s) by position with %s (%.3f s): envelope %.3f, %s",
                pPs2[i].lHeaderOffset, pPs2[i].fDuration, pszName ? pszName : "?", Pc.fDuration, dEnvelope,
                bAlike ? "used" : "rejected");
        }
        if (!bAlike) {
            lRejected++;
            continue;
        }
        s_pPairs[s_lPairs].lPs2 = pPs2[i].lHeaderOffset;
        s_pPairs[s_lPairs].lPc = Pc.lHeaderOffset;
        s_lPairs++;
        lByPosition++;
        // The engine keeps a source for its Wave's duration
        // (ZDllSound::AddNewPlayBuffer): give every entry of this record the
        // PC wave's, so a longer PC shot is not cut off.
        if (Pc.fDuration != pPs2[i].fDuration) {
            for (uint32 k = 0; k != lPs2Count; k++) {
                SWave *pWave = static_cast<SWave *>(pSound->GetPackedObjectTypeAt(ZAudioTypes::Wave, k));
                if (pWave && (pWave->m_lHeaderOffset & ~1u) == pPs2[i].lHeaderOffset) {
                    pWave->m_fDuration = Pc.fDuration;
                    lRetimed++;
                }
            }
        }
    }
    SDL_qsort(s_pPairs, s_lPairs, sizeof(SEffectPair), ComparePairs);
    uint32 lMapped = 0;
    for (uint32 i = 0; i != lPs2Count; i++)
        lMapped += pPs2[i].bHasHeader && !pPs2[i].bStreamed && FindPair(pPs2[i].lHeaderOffset);
    SDL_free(pPs2);
    SDL_free(pPc);
    SDL_free(pIndex);
    SDL_free(pKind);
    SDL_Log("pc effects: %u of %u banked waves of %s from %s (%u records of the same length, %u paired by position "
            "and checked, %u rejected by their sound, %u kept for their higher PS2 rate, %u durations from the PC; "
            "%.0f ms)",
        lMapped, lBanked, pszWaveHeaderFile, szWav, lSame, lByPosition, lRejected, lLowerRate, lRetimed,
        static_cast<double>(SDL_GetTicksNS() - lStart) / 1e6);
}

bool PcEffectsDecode(uint32 lHeaderOffset, int16 **ppPcm, uint32 *plFrames, uint32 *plRate, uint32 *plChannels,
    const char **ppszName)
{
    const SEffectPair *pPair = s_lPairs ? FindPair(lHeaderOffset & ~1u) : 0;
    if (!pPair)
        return false;
    SWaveHeaderFields Fields;
    int16 *pDecoded = 0;
    uint32 lFrames = 0;
    if (!DecodePc(pPair->lPc, &Fields, &pDecoded, &lFrames)) {
        free(pDecoded);
        return false;
    }
    // The decoder allocates with malloc and the wave cache frees with SDL_free.
    const size_t lBytes = static_cast<size_t>(lFrames) * Fields.lChannels * sizeof(int16);
    int16 *pPcm = static_cast<int16 *>(SDL_malloc(lBytes));
    if (pPcm)
        SDL_memcpy(pPcm, pDecoded, lBytes);
    free(pDecoded);
    if (!pPcm)
        return false;
    *ppPcm = pPcm;
    *plFrames = lFrames;
    *plRate = Fields.lRate;
    *plChannels = Fields.lChannels;
    *ppszName = PcSoundWaveHeaderName(s_pPcWhd, s_lPcWhdSize, pPair->lPc);
    return true;
}
