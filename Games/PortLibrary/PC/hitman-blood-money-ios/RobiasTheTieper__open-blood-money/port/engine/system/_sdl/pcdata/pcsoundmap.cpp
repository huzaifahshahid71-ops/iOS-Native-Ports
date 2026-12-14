// Pairs a PS2 scene's Wave records with the PC scene's (pcsoundmap.h).
#include "engine/system/_sdl/pcdata/pcsoundmap.h"
#include "engine/system/_sdl/pcdata/pcsound.h"
#include "engine/system/_sdl/portbytes.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace {

enum {
    // The packed sound file: word 0 is the offset of its info block, which
    // has a count at +0x0c and a table offset at +0x70 for each of the 25
    // object types (snd.md). Wave is type 4.
    SND_INFO_COUNTS = 0x0c,
    SND_INFO_OFFSETS = 0x70,
    SND_TYPE_COUNT = 25,
    SND_TYPE_WAVE = 4,
    // SWave (audiotype_wave.h): m_Filler1 at 0x04, m_lHeaderOffset at 0x14,
    // m_fDuration at 0x18.
    SND_WAVE_GROUP = 0x04,
    SND_WAVE_HEADER = 0x14,
    SND_WAVE_DURATION = 0x18,
    SND_WAVE_SIZE = 0x1c,
    // A WHD record's first 0x30 bytes are always in the table; 0x0a holds
    // wDataInStreams, 0x0c the rate and 0x18 the size.
    WHD_RECORD_MIN = 0x30,
    WHD_DATA_IN_STREAMS = 0x0a,
    WHD_RATE = 0x0c,
    WHD_SIZE = 0x18,
    // More waves than any scene has (the largest has 1,783).
    WAVE_TABLE_MAX = 16384,
    // How far from its expected place a reordered record is looked for.
    REORDER_WINDOW = 16
};

enum EStep {
    STEP_PAIR = 0,
    STEP_SKIP_PS2 = 1,
    STEP_SKIP_PC = 2
};

// The Wave table's offset and count, or false.
bool WaveTable(const uint8 *pSnd, size_t lSndSize, uint32 *plTable, uint32 *plCount)
{
    if (!pSnd || lSndSize < 4)
        return false;
    const uint32 lInfo = PortReadU32LE(pSnd);
    if (static_cast<uint64>(lInfo) + SND_INFO_OFFSETS + SND_TYPE_COUNT * 4 > lSndSize)
        return false;
    const uint32 lCount = PortReadU32LE(pSnd + lInfo + SND_INFO_COUNTS + SND_TYPE_WAVE * 4);
    const uint32 lTable = PortReadU32LE(pSnd + lInfo + SND_INFO_OFFSETS + SND_TYPE_WAVE * 4);
    if (lCount > WAVE_TABLE_MAX || static_cast<uint64>(lTable) + static_cast<uint64>(lCount) * 4 > lSndSize)
        return false;
    *plTable = lTable;
    *plCount = lCount;
    return true;
}

} // namespace

uint32 PcSoundWaveTableCount(const uint8 *pSnd, size_t lSndSize)
{
    uint32 lTable = 0, lCount = 0;
    return WaveTable(pSnd, lSndSize, &lTable, &lCount) ? lCount : 0;
}

void PcSoundDescribeWave(uint32 lHeaderField, float fDuration, uint8 bGroup, const uint8 *pWhd, size_t lWhdSize,
    SSoundMapWave *pOut)
{
    memset(pOut, 0, sizeof(*pOut));
    pOut->bGroup = bGroup;
    pOut->fDuration = fDuration;
    // Bit 0 marks a wave played as mono; the rest is the record offset.
    // Waves with no record hold 0 or the 0xcdcdcdcd fill.
    const uint32 lHeader = lHeaderField & ~1u;
    pOut->lHeaderOffset = lHeader;
    if (!lHeader || !pWhd || static_cast<uint64>(lHeader) + WHD_RECORD_MIN > lWhdSize)
        return;
    const uint8 *pRecord = pWhd + lHeader;
    if (!PortReadU32LE(pRecord + WHD_RATE) || !PortReadU32LE(pRecord + WHD_SIZE))
        return;
    pOut->bHasHeader = true;
    pOut->bStreamed = (pRecord[WHD_DATA_IN_STREAMS] & WAVE_HEADER_IN_STREAM) != 0;
}

uint32 PcSoundReadWaveTable(const uint8 *pSnd, size_t lSndSize, const uint8 *pWhd, size_t lWhdSize,
    SSoundMapWave *pOut, uint32 lMax)
{
    uint32 lTable = 0, lCount = 0;
    if (!WaveTable(pSnd, lSndSize, &lTable, &lCount))
        return 0;
    if (lCount > lMax)
        lCount = lMax;
    for (uint32 i = 0; i != lCount; i++) {
        SSoundMapWave &Wave = pOut[i];
        memset(&Wave, 0, sizeof(Wave));
        const uint32 lRecord = PortReadU32LE(pSnd + lTable + i * 4);
        if (static_cast<uint64>(lRecord) + SND_WAVE_SIZE > lSndSize)
            continue;
        const uint8 *p = pSnd + lRecord;
        PcSoundDescribeWave(PortReadU32LE(p + SND_WAVE_HEADER), PortReadF32LE(p + SND_WAVE_DURATION), p[SND_WAVE_GROUP], pWhd,
            lWhdSize, &Wave);
    }
    return lCount;
}

namespace {

bool SameLength(const SSoundMapWave &Ps2, const SSoundMapWave &Pc)
{
    if (!Ps2.bHasHeader || !Pc.bHasHeader || Ps2.bStreamed != Pc.bStreamed)
        return false;
    const float fA = Ps2.fDuration, fB = Pc.fDuration;
    if (!(fA > 0.0f) || !(fB > 0.0f))
        return false;
    const float fLonger = fA > fB ? fA : fB;
    return fabsf(fA - fB) <= 0.0015f + 0.005f * fLonger;
}

} // namespace

bool PcSoundWavesAgree(const SSoundMapWave &Ps2, const SSoundMapWave &Pc)
{
    return Ps2.bGroup == Pc.bGroup && SameLength(Ps2, Pc);
}

bool PcSoundPreferPc(uint32 lPs2Rate, uint32 lPcRate, float fPs2Duration, float fPcDuration)
{
    return lPcRate >= lPs2Rate || fPcDuration > fPs2Duration * 1.02f + 0.0015f;
}

bool PcSoundPositionPairAccepted(double dEnvelope, const SSoundMapWave &Ps2, const SSoundMapWave &Pc)
{
    if (dEnvelope >= PC_SOUND_PAIR_MIN_ENVELOPE)
        return true;
    return dEnvelope == PC_SOUND_ENVELOPE_UNMEASURED && SameLength(Ps2, Pc);
}

uint32 PcSoundPairWaves(const SSoundMapWave *paPs2, uint32 lPs2, const SSoundMapWave *paPc, uint32 lPc,
    int32 *paPcIndex, uint8 *pabKind)
{
    for (uint32 i = 0; i != lPs2; i++) {
        paPcIndex[i] = -1;
        pabKind[i] = SOUND_PAIR_NONE;
    }
    if (!lPs2 || !lPc)
        return 0;
    // Longest common subsequence: two rows of lengths and one step per cell.
    uint8 *pSteps = static_cast<uint8 *>(malloc(static_cast<size_t>(lPs2) * lPc));
    uint32 *pRows = static_cast<uint32 *>(malloc(sizeof(uint32) * 2 * (lPc + 1)));
    uint8 *pUsed = static_cast<uint8 *>(calloc(lPc, 1));
    if (!pSteps || !pRows || !pUsed) {
        free(pSteps);
        free(pRows);
        free(pUsed);
        return 0;
    }
    uint32 *pPrevious = pRows;
    uint32 *pCurrent = pRows + lPc + 1;
    memset(pPrevious, 0, sizeof(uint32) * (lPc + 1));
    for (uint32 i = 0; i != lPs2; i++) {
        pCurrent[0] = 0;
        uint8 *pRowSteps = pSteps + static_cast<size_t>(i) * lPc;
        for (uint32 j = 0; j != lPc; j++) {
            const uint32 lUp = pPrevious[j + 1];
            const uint32 lLeft = pCurrent[j];
            uint32 lBest = lUp;
            uint8 bStep = STEP_SKIP_PS2;
            if (lLeft > lBest) {
                lBest = lLeft;
                bStep = STEP_SKIP_PC;
            }
            if (PcSoundWavesAgree(paPs2[i], paPc[j]) && pPrevious[j] + 1 >= lBest) {
                lBest = pPrevious[j] + 1;
                bStep = STEP_PAIR;
            }
            pCurrent[j + 1] = lBest;
            pRowSteps[j] = bStep;
        }
        uint32 *pSwap = pPrevious;
        pPrevious = pCurrent;
        pCurrent = pSwap;
    }
    uint32 lPairs = 0;
    int64 i = static_cast<int64>(lPs2) - 1, j = static_cast<int64>(lPc) - 1;
    while (i >= 0 && j >= 0) {
        const uint8 bStep = pSteps[static_cast<size_t>(i) * lPc + static_cast<size_t>(j)];
        if (bStep == STEP_PAIR) {
            paPcIndex[i] = static_cast<int32>(j);
            pabKind[i] = SOUND_PAIR_SAME;
            pUsed[j] = 1;
            lPairs++;
            i--;
            j--;
        } else if (bStep == STEP_SKIP_PS2) {
            i--;
        } else {
            j--;
        }
    }
    free(pSteps);
    free(pRows);

    // A set of variations in another order leaves some records unpaired:
    // look for each near where the paired record before it says it should be.
    int64 lOffset = 0;
    for (uint32 k = 0; k != lPs2; k++) {
        if (paPcIndex[k] >= 0) {
            lOffset = static_cast<int64>(paPcIndex[k]) - k;
            continue;
        }
        if (!paPs2[k].bHasHeader)
            continue;
        const int64 lExpected = static_cast<int64>(k) + lOffset;
        int32 lFound = -1;
        for (int64 d = 0; d <= REORDER_WINDOW && lFound < 0; d++) {
            for (int s = 0; s != 2 && lFound < 0; s++) {
                const int64 c = s ? lExpected - d : lExpected + d;
                if ((s && !d) || c < 0 || c >= static_cast<int64>(lPc) || pUsed[c])
                    continue;
                if (PcSoundWavesAgree(paPs2[k], paPc[c]))
                    lFound = static_cast<int32>(c);
            }
        }
        if (lFound >= 0) {
            paPcIndex[k] = lFound;
            pabKind[k] = SOUND_PAIR_SAME;
            pUsed[lFound] = 1;
            lPairs++;
        }
    }

    // What is left between two pairs, when both tables have as many records
    // there with the same storage in the same order, is paired by position:
    // the PC re-edited these (longer weapon shots and loops) or retuned their
    // group byte. The caller checks their sound.
    uint32 lGapPs2 = 0;
    int64 lGapPc = 0;
    for (uint32 k = 0; k <= lPs2; k++) {
        if (k != lPs2 && paPcIndex[k] < 0)
            continue;
        const int64 lPcEnd = k == lPs2 ? static_cast<int64>(lPc) : paPcIndex[k];
        // PS2 [lGapPs2, k) against PC [lGapPc, lPcEnd).
        uint32 lCountPs2 = 0, lCountPc = 0;
        for (uint32 a = lGapPs2; a < k; a++)
            lCountPs2 += paPs2[a].bHasHeader;
        for (int64 b = lGapPc; b < lPcEnd; b++)
            lCountPc += paPc[b].bHasHeader && !pUsed[b];
        if (lCountPs2 && lCountPs2 == lCountPc && lPcEnd >= lGapPc) {
            bool bSameStorage = true;
            int64 b = lGapPc;
            for (uint32 a = lGapPs2; a < k && bSameStorage; a++) {
                if (!paPs2[a].bHasHeader)
                    continue;
                while (!paPc[b].bHasHeader || pUsed[b])
                    b++;
                bSameStorage = paPs2[a].bStreamed == paPc[b].bStreamed;
                b++;
            }
            b = lGapPc;
            for (uint32 a = lGapPs2; a < k && bSameStorage; a++) {
                if (!paPs2[a].bHasHeader)
                    continue;
                while (!paPc[b].bHasHeader || pUsed[b])
                    b++;
                paPcIndex[a] = static_cast<int32>(b);
                pabKind[a] = SOUND_PAIR_BY_POSITION;
                pUsed[b] = 1;
                lPairs++;
                b++;
            }
        }
        if (k != lPs2) {
            lGapPs2 = k + 1;
            lGapPc = paPcIndex[k] + 1;
        }
    }
    free(pUsed);
    return lPairs;
}

double PcSoundEnvelopeCorrelation(const int16 *pA, uint32 lFramesA, uint32 lRateA, const int16 *pB, uint32 lFramesB,
    uint32 lRateB)
{
    if (!pA || !pB || !lRateA || !lRateB || !lFramesA || !lFramesB)
        return PC_SOUND_ENVELOPE_UNMEASURED;
    // 10 ms windows of A; B is read at A's rate by linear interpolation.
    const uint32 lWindow = lRateA / 100 ? lRateA / 100 : 1;
    const uint32 lWindows = lFramesA / lWindow;
    if (lWindows < 3)
        return PC_SOUND_ENVELOPE_UNMEASURED;
    double *pEnvelopes = static_cast<double *>(malloc(sizeof(double) * 2 * lWindows));
    if (!pEnvelopes)
        return PC_SOUND_ENVELOPE_UNMEASURED;
    const double dStep = static_cast<double>(lRateB) / lRateA;
    for (uint32 w = 0; w != lWindows; w++) {
        double a = 0.0, b = 0.0;
        for (uint32 k = w * lWindow; k != (w + 1) * lWindow; k++) {
            a += static_cast<double>(pA[k]) * pA[k];
            const double dPos = k * dStep;
            const uint32 lIndex = static_cast<uint32>(dPos);
            double v = 0.0;
            if (lIndex + 1 < lFramesB)
                v = pB[lIndex] + (pB[lIndex + 1] - pB[lIndex]) * (dPos - lIndex);
            else if (lIndex < lFramesB)
                v = pB[lIndex];
            b += v * v;
        }
        pEnvelopes[w] = sqrt(a / lWindow);
        pEnvelopes[lWindows + w] = sqrt(b / lWindow);
    }
    double ma = 0.0, mb = 0.0;
    for (uint32 w = 0; w != lWindows; w++) {
        ma += pEnvelopes[w];
        mb += pEnvelopes[lWindows + w];
    }
    ma /= lWindows;
    mb /= lWindows;
    double ab = 0.0, aa = 0.0, bb = 0.0;
    for (uint32 w = 0; w != lWindows; w++) {
        const double x = pEnvelopes[w] - ma, y = pEnvelopes[lWindows + w] - mb;
        ab += x * y;
        aa += x * x;
        bb += y * y;
    }
    free(pEnvelopes);
    // A flat envelope (a steady loop) says nothing about the pairing.
    if (aa <= 0.0 || bb <= 0.0)
        return aa <= 0.0 && bb <= 0.0 ? 1.0 : 0.0;
    return ab / sqrt(aa * bb);
}
