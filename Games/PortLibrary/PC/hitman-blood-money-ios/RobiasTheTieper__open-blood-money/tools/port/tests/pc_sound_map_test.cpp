// Checks the pairing that lets the PS2 game play its banked sound effects
// from the PC install (pc_sound_effects; docs/development/port/pc-assets.md,
// "Sound effects"), and measures what the PC banks add.
//
// For every scene that both discs have:
// - reads the PS2 .SND (unzipped PS2 corpus) with the disc's .WHD and .WAV,
//   and the PC .SND (unzipped PC corpus) with the install's .WHD and .WAV;
// - pairs the two Wave tables with PcSoundPairWaves, the function the port
//   uses, and counts the banked PS2 waves that get a PC wave;
// - decodes both sides of every banked pair (PS2 SPU ADPCM, mu-law or PCM;
//   PC IMA ADPCM or PCM with pcdata/pcsound.cpp) and compares them: the
//   normalised waveform correlation at the best lag within 64 samples after
//   resampling the PC wave to the PS2 rate, and the correlation of the two
//   10 ms loudness envelopes (PcSoundEnvelopeCorrelation). A pair made by
//   position is kept only when the port would keep it
//   (PcSoundPositionPairAccepted); any pair whose waveforms and envelopes
//   both correlate below 0.8 is reported as a probable wrong pair;
// - measures the PC side: sample rates and codecs, and the share of each PC
//   wave's energy above the PS2 copy's Nyquist frequency (what the PS2 rate
//   cannot carry).
// Exit status 1 when a scene has a probable wrong pair, or a pair whose PC
// wave does not decode.
//
// usage: pc_sound_map_test PC_CORPUS PC_INSTALL PS2_CORPUS PS2_ROOT [-v] [scene...]
//   PC_CORPUS  build/pc-only/corpus-pc, PS2_CORPUS build/pc-only/corpus-ps2
//   PC_INSTALL the Steam install, PS2_ROOT the disc's files (SCENES/...)
//   scene      only scenes whose path contains one of these (M00/M00_main)
//
// Build: zig c++ (or clang++) -std=c++17 -O2 -Isrc -Iport tools/port/tests/pc_sound_map_test.cpp
//        port/engine/system/_sdl/pcdata/pcsound.cpp port/engine/system/_sdl/pcdata/pcsoundmap.cpp
//        -o build/assets-sound/pc_sound_map_test.exe
#include "engine/system/_sdl/pcdata/pcsound.h"
#include "engine/system/_sdl/pcdata/pcsoundmap.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <complex>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

typedef std::vector<uint8> Bytes;
bool g_bVerbose;

bool ReadFile(const fs::path &Path, Bytes *pOut) {
    FILE *pFile = fopen(Path.string().c_str(), "rb");
    if (!pFile)
        return false;
    fseek(pFile, 0, SEEK_END);
    const long lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    pOut->resize(lSize > 0 ? static_cast<size_t>(lSize) : 0);
    const bool bOk = pOut->empty() || fread(pOut->data(), 1, pOut->size(), pFile) == pOut->size();
    fclose(pFile);
    return bOk;
}

std::string Lower(std::string s) {
    for (char &c : s)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

// The entry of Folder named like sName, ignoring case.
bool FindNoCase(const fs::path &Folder, const std::string &sName, fs::path *pOut) {
    std::error_code Error;
    for (const fs::directory_entry &Entry : fs::directory_iterator(Folder, Error)) {
        if (Lower(Entry.path().filename().string()) == Lower(sName)) {
            *pOut = Entry.path();
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------- PS2 decoding (as soundsdl.cpp does)

const int32 s_aaSpu[5][2] = { { 0, 0 }, { 60, 0 }, { 115, -52 }, { 98, -55 }, { 122, -60 } };

std::vector<int16> DecodeSpu(const uint8 *pData, uint32 lSize, uint32 lSamples) {
    std::vector<int16> Out;
    int32 p1 = 0, p2 = 0;
    for (uint32 b = 0; b + 16 <= lSize; b += 16) {
        const uint32 lShift = pData[b] & 0xf;
        uint32 lFilter = (pData[b] >> 4) & 0xf;
        if (lFilter > 4)
            lFilter = 4;
        for (uint32 i = 0; i != 28; i++) {
            const uint8 lByte = pData[b + 2 + i / 2];
            int32 n = (i & 1) ? lByte >> 4 : lByte & 0xf;
            if (n >= 8)
                n -= 16;
            int32 s = ((n * 4096) >> lShift) + ((p1 * s_aaSpu[lFilter][0] + p2 * s_aaSpu[lFilter][1]) >> 6);
            s = std::max(-32768, std::min(32767, s));
            p2 = p1;
            p1 = s;
            Out.push_back(static_cast<int16>(s));
        }
    }
    if (lSamples && lSamples < Out.size())
        Out.resize(lSamples);
    return Out;
}

int16 MuLaw(uint8 u) {
    u = static_cast<uint8>(~u);
    int32 v = ((u & 0x0f) << 3) + 0x84;
    v <<= (u & 0x70) >> 4;
    return static_cast<int16>((u & 0x80) ? (0x84 - v) : (v - 0x84));
}

bool DecodePs2Banked(const Bytes &Bank, const SWaveHeaderFields &F, std::vector<int16> *pOut) {
    if (F.lChannels != 1 || static_cast<uint64>(F.lOffset) + F.lSize > Bank.size())
        return false;
    const uint8 *p = &Bank[F.lOffset];
    if (F.lBits == 4) {
        if (F.lSize <= 16)
            return false;
        *pOut = DecodeSpu(p + 16, F.lSize - 16, F.lSamples);
    } else if (F.lBits == 8) {
        pOut->resize(std::min(F.lSize, F.lSamples ? F.lSamples : F.lSize));
        for (size_t i = 0; i != pOut->size(); i++)
            (*pOut)[i] = F.wFormat == 6 ? MuLaw(p[i]) : static_cast<int16>(static_cast<int8>(p[i]) * 256);
    } else if (F.lBits == 16) {
        pOut->resize(F.lSize / 2);
        memcpy(pOut->data(), p, pOut->size() * 2);
    } else {
        return false;
    }
    return !pOut->empty();
}

// ---------------------------------------------------------------- comparison

std::vector<float> Resample(const int16 *pB, uint32 lFramesB, uint32 lRateB, uint32 lRateA, size_t lFrames) {
    std::vector<float> R(lFrames);
    const double dStep = static_cast<double>(lRateB) / lRateA;
    for (size_t i = 0; i != lFrames; i++) {
        const double dPos = i * dStep;
        const uint32 lIndex = static_cast<uint32>(dPos);
        if (lIndex + 1 >= lFramesB) {
            R[i] = lIndex < lFramesB ? pB[lIndex] : 0.0f;
            continue;
        }
        const double dFraction = dPos - lIndex;
        R[i] = static_cast<float>(pB[lIndex] + (pB[lIndex + 1] - pB[lIndex]) * dFraction);
    }
    return R;
}

double Correlate(const std::vector<int16> &A, const std::vector<float> &R) {
    const int32 lMaxLag = 64;
    const size_t lWindow = std::min<size_t>(A.size(), 4 * 22050);
    double dBest = -2.0;
    for (int32 lLag = -lMaxLag; lLag <= lMaxLag; lLag++) {
        double dAB = 0.0, dAA = 0.0, dBB = 0.0;
        for (size_t i = 0; i < lWindow; i++) {
            const int64 j = static_cast<int64>(i) + lLag;
            if (j < 0 || j >= static_cast<int64>(R.size()))
                continue;
            const double a = A[i], b = R[static_cast<size_t>(j)];
            dAB += a * b;
            dAA += a * a;
            dBB += b * b;
        }
        if (dAA <= 0.0 || dBB <= 0.0)
            continue;
        dBest = std::max(dBest, dAB / sqrt(dAA * dBB));
    }
    return dBest;
}

void Fft(std::vector<std::complex<double> > &a) {
    const size_t n = a.size();
    for (size_t i = 1, j = 0; i < n; i++) {
        size_t lBit = n >> 1;
        for (; j & lBit; lBit >>= 1)
            j ^= lBit;
        j ^= lBit;
        if (i < j)
            std::swap(a[i], a[j]);
    }
    for (size_t lLength = 2; lLength <= n; lLength <<= 1) {
        const double dAngle = -2.0 * 3.14159265358979323846 / lLength;
        const std::complex<double> w(cos(dAngle), sin(dAngle));
        for (size_t i = 0; i < n; i += lLength) {
            std::complex<double> v(1.0, 0.0);
            for (size_t k = 0; k < lLength / 2; k++) {
                const std::complex<double> x = a[i + k], y = a[i + k + lLength / 2] * v;
                a[i + k] = x + y;
                a[i + k + lLength / 2] = x - y;
                v *= w;
            }
        }
    }
}

// The share of the wave's energy above dCutoff Hz: Hann-windowed 1024-point
// frames, at most 64 of them, spread over the wave.
double EnergyAbove(const int16 *pPcm, uint32 lFrames, uint32 lRate, double dCutoff, double *pdTotal) {
    const size_t N = 1024;
    *pdTotal = 0.0;
    if (lFrames < N)
        return -1.0;
    const size_t lCount = std::min<size_t>(64, lFrames / N);
    const size_t lStride = (lFrames - N) / std::max<size_t>(1, lCount - 1);
    double dAbove = 0.0, dTotal = 0.0;
    std::vector<std::complex<double> > a(N);
    for (size_t f = 0; f != lCount; f++) {
        const size_t lStart = lCount > 1 ? f * lStride : 0;
        for (size_t i = 0; i != N; i++) {
            const double dWindow = 0.5 - 0.5 * cos(2.0 * 3.14159265358979323846 * i / (N - 1));
            a[i] = std::complex<double>(pPcm[lStart + i] * dWindow, 0.0);
        }
        Fft(a);
        for (size_t k = 1; k <= N / 2; k++) {
            const double dPower = std::norm(a[k]);
            dTotal += dPower;
            if (static_cast<double>(k) * lRate / N > dCutoff)
                dAbove += dPower;
        }
    }
    *pdTotal = dTotal;
    return dTotal > 0.0 ? dAbove / dTotal : -1.0;
}

// ---------------------------------------------------------------- scenes

struct SScene {
    std::string sName;
    fs::path PcSnd, PcWhd, PcWav, Ps2Snd, Ps2Whd, Ps2Wav;
};

struct STally {
    uint32 lScenes, lFailures;
    uint32 lPs2Waves, lPcWaves, lPairs;
    uint32 lPs2Banked, lPs2BankedRecords, lBankedPaired, lBankedRecordsMapped, lBankedUnpaired, lMixedConflicts;
    uint32 lStreamedPs2, lStreamedPaired;
    uint32 lByPosition, lByPositionAccepted, lEnvelopeMeasured, lKeptPs2Rate;
    uint32 lCompared, lAbove99, lAbove95, lAbove90, lEnvelopeAbove90, lProbablyWrong, lPcDecodeFailures;
    uint32 lPcIma, lPcPcm, lPcHigherRate, lPcSameRate, lPcLowerRate;
    double dSumCorrelation, dSumEnvelope, dSumPs2Rate, dSumPcRate, dSumEnergyAbove;
    double dPs2Seconds, dPs2Bytes, dPcBytes;
    uint32 lEnergyMeasured, lEnergyAbove1, lEnergyAbove5;
    std::map<uint32, uint32> Ps2Rates, PcRates;
};

uint32 RateBand(uint32 lRate) {
    if (lRate <= 11025)
        return 11025;
    if (lRate <= 16000)
        return 16000;
    if (lRate <= 22050)
        return 22050;
    if (lRate <= 32000)
        return 32000;
    return 44100;
}

void Add(STally &T, const STally &S) {
    T.lPs2Waves += S.lPs2Waves;
    T.lPcWaves += S.lPcWaves;
    T.lPairs += S.lPairs;
    T.lPs2Banked += S.lPs2Banked;
    T.lPs2BankedRecords += S.lPs2BankedRecords;
    T.lBankedPaired += S.lBankedPaired;
    T.lBankedRecordsMapped += S.lBankedRecordsMapped;
    T.lBankedUnpaired += S.lBankedUnpaired;
    T.lMixedConflicts += S.lMixedConflicts;
    T.lStreamedPs2 += S.lStreamedPs2;
    T.lStreamedPaired += S.lStreamedPaired;
    T.lByPosition += S.lByPosition;
    T.lKeptPs2Rate += S.lKeptPs2Rate;
    T.lEnvelopeMeasured += S.lEnvelopeMeasured;
    T.lByPositionAccepted += S.lByPositionAccepted;
    T.lCompared += S.lCompared;
    T.lAbove99 += S.lAbove99;
    T.lAbove95 += S.lAbove95;
    T.lAbove90 += S.lAbove90;
    T.lEnvelopeAbove90 += S.lEnvelopeAbove90;
    T.lProbablyWrong += S.lProbablyWrong;
    T.lPcDecodeFailures += S.lPcDecodeFailures;
    T.lPcIma += S.lPcIma;
    T.lPcPcm += S.lPcPcm;
    T.lPcHigherRate += S.lPcHigherRate;
    T.lPcSameRate += S.lPcSameRate;
    T.lPcLowerRate += S.lPcLowerRate;
    T.dSumCorrelation += S.dSumCorrelation;
    T.dSumEnvelope += S.dSumEnvelope;
    T.dSumPs2Rate += S.dSumPs2Rate;
    T.dSumPcRate += S.dSumPcRate;
    T.dSumEnergyAbove += S.dSumEnergyAbove;
    T.dPs2Seconds += S.dPs2Seconds;
    T.dPs2Bytes += S.dPs2Bytes;
    T.dPcBytes += S.dPcBytes;
    T.lEnergyMeasured += S.lEnergyMeasured;
    T.lEnergyAbove1 += S.lEnergyAbove1;
    T.lEnergyAbove5 += S.lEnergyAbove5;
    for (const auto &R : S.Ps2Rates)
        T.Ps2Rates[R.first] += R.second;
    for (const auto &R : S.PcRates)
        T.PcRates[R.first] += R.second;
}

void Print(const char *pszName, const STally &S) {
    const double c = S.lCompared ? S.lCompared : 1;
    printf("%s: waves PS2 %u PC %u, paired %u; banked PS2 waves %u (%u records), paired %u (%u records), "
           "unpaired %u; streamed %u, paired %u\n",
        pszName, S.lPs2Waves, S.lPcWaves, S.lPairs, S.lPs2Banked, S.lPs2BankedRecords, S.lBankedPaired,
        S.lBankedRecordsMapped, S.lBankedUnpaired, S.lStreamedPs2, S.lStreamedPaired);
    printf("  paired by position %u, accepted by their envelope %u; pairs left to the PS2 for its higher rate %u\n",
        S.lByPosition, S.lByPositionAccepted, S.lKeptPs2Rate);
    printf("  compared %u records: waveform r mean %.3f (>=0.99 %u, >=0.95 %u, >=0.90 %u), envelope mean %.3f "
           "(>=0.90 %u), probable wrong pairs %u, PC decode failures %u, PS2 record shared by different PC waves %u\n",
        S.lCompared, S.dSumCorrelation / c, S.lAbove99, S.lAbove95, S.lAbove90,
        S.lEnvelopeMeasured ? S.dSumEnvelope / S.lEnvelopeMeasured : 0.0,
        S.lEnvelopeAbove90, S.lProbablyWrong, S.lPcDecodeFailures, S.lMixedConflicts);
    printf("  PC: IMA %u, PCM16 %u; rate higher than PS2 %u, same %u, lower %u; mean rate PS2 %.0f Hz, PC %.0f Hz\n",
        S.lPcIma, S.lPcPcm, S.lPcHigherRate, S.lPcSameRate, S.lPcLowerRate, S.dSumPs2Rate / c, S.dSumPcRate / c);
    printf("  PC energy above the PS2 Nyquist: mean %.2f %% over %u waves with a higher PC rate; >1 %% in %u, "
           ">5 %% in %u\n",
        S.lEnergyMeasured ? 100.0 * S.dSumEnergyAbove / S.lEnergyMeasured : 0.0, S.lEnergyMeasured, S.lEnergyAbove1,
        S.lEnergyAbove5);
    printf("  %.1f s of banked sound; bytes PS2 %.0f, PC %.0f\n", S.dPs2Seconds, S.dPs2Bytes, S.dPcBytes);
    printf("  rates PS2:");
    for (const auto &R : S.Ps2Rates)
        printf(" <=%u:%u", R.first, R.second);
    printf("\n  rates PC: ");
    for (const auto &R : S.PcRates)
        printf(" <=%u:%u", R.first, R.second);
    printf("\n");
}

STally g_Tally;

void CheckScene(const SScene &Scene) {
    Bytes Ps2Snd, Ps2Whd, Ps2Wav, PcSnd, PcWhd, PcWav;
    if (!ReadFile(Scene.Ps2Snd, &Ps2Snd) || !ReadFile(Scene.Ps2Whd, &Ps2Whd) || !ReadFile(Scene.Ps2Wav, &Ps2Wav) || !ReadFile(Scene.PcSnd, &PcSnd) || !ReadFile(Scene.PcWhd, &PcWhd) || !ReadFile(Scene.PcWav, &PcWav)) {
        printf("%s: unreadable\n", Scene.sName.c_str());
        g_Tally.lFailures++;
        return;
    }
    std::vector<SSoundMapWave> Ps2(PcSoundWaveTableCount(Ps2Snd.data(), Ps2Snd.size()));
    std::vector<SSoundMapWave> Pc(PcSoundWaveTableCount(PcSnd.data(), PcSnd.size()));
    Ps2.resize(PcSoundReadWaveTable(Ps2Snd.data(), Ps2Snd.size(), Ps2Whd.data(), Ps2Whd.size(), Ps2.data(),
        static_cast<uint32>(Ps2.size())));
    Pc.resize(PcSoundReadWaveTable(PcSnd.data(), PcSnd.size(), PcWhd.data(), PcWhd.size(), Pc.data(),
        static_cast<uint32>(Pc.size())));
    std::vector<int32> Index(Ps2.size(), -1);
    std::vector<uint8> Kind(Ps2.size(), SOUND_PAIR_NONE);
    STally S = STally();
    S.lPs2Waves = static_cast<uint32>(Ps2.size());
    S.lPcWaves = static_cast<uint32>(Pc.size());
    S.lPairs = PcSoundPairWaves(Ps2.data(), static_cast<uint32>(Ps2.size()), Pc.data(), static_cast<uint32>(Pc.size()),
        Index.data(), Kind.data());
    // The port keeps the first PC wave paired with a PS2 record.
    std::map<uint32, std::string> Mapped;
    std::map<uint32, bool> BankedRecords, UnpairedRecords;
    bool bFailed = false;
    for (size_t i = 0; i != Ps2.size(); i++) {
        if (!Ps2[i].bHasHeader)
            continue;
        if (Ps2[i].bStreamed) {
            S.lStreamedPs2++;
            if (Index[i] >= 0)
                S.lStreamedPaired++;
            continue;
        }
        S.lPs2Banked++;
        BankedRecords[Ps2[i].lHeaderOffset] = true;
        if (Index[i] < 0) {
            S.lBankedUnpaired++;
            UnpairedRecords[Ps2[i].lHeaderOffset] = true;
            if (g_bVerbose)
                printf("  unpaired PS2 wave %zu (record %06x, group %u, %.4f s)\n", i, Ps2[i].lHeaderOffset,
                    Ps2[i].bGroup, Ps2[i].fDuration);
            continue;
        }
        S.lBankedPaired++;
        const SSoundMapWave &PcWave = Pc[static_cast<size_t>(Index[i])];
        const char *pszName = PcSoundWaveHeaderName(PcWhd.data(), PcWhd.size(), PcWave.lHeaderOffset);
        const std::string sName = pszName ? pszName : "?";
        auto It = Mapped.find(Ps2[i].lHeaderOffset);
        if (It != Mapped.end()) {
            if (Lower(It->second) != Lower(sName)) {
                S.lMixedConflicts++;
                if (g_bVerbose)
                    printf("  PS2 record %06x: %s, also %s\n", Ps2[i].lHeaderOffset, It->second.c_str(), sName.c_str());
            }
            continue;
        }
        Mapped[Ps2[i].lHeaderOffset] = sName;
        S.lBankedRecordsMapped++;

        SWaveHeaderFields A, B;
        std::vector<int16> Ps2Pcm;
        int16 *pPcPcm = 0;
        uint32 lPcFrames = 0;
        if (!PcSoundReadWaveHeader(Ps2Whd.data(), Ps2Whd.size(), Ps2[i].lHeaderOffset, &A) || !DecodePs2Banked(Ps2Wav, A, &Ps2Pcm))
            continue;
        if (!PcSoundReadWaveHeader(PcWhd.data(), PcWhd.size(), PcWave.lHeaderOffset, &B) || !PcSoundDecodeBankedWave(PcWav.data(), PcWav.size(), B, &pPcPcm, &lPcFrames) || B.lChannels != 1) {
            S.lPcDecodeFailures++;
            bFailed = true;
            printf("  PC wave %s (record %06x) does not decode\n", sName.c_str(), PcWave.lHeaderOffset);
            free(pPcPcm);
            continue;
        }
        const std::vector<float> R = Resample(pPcPcm, lPcFrames, B.lRate, A.lRate, Ps2Pcm.size());
        const double dCorrelation = Correlate(Ps2Pcm, R);
        const double dEnvelope = PcSoundEnvelopeCorrelation(Ps2Pcm.data(), static_cast<uint32>(Ps2Pcm.size()), A.lRate,
            pPcPcm, lPcFrames, B.lRate);
        if (Kind[i] == SOUND_PAIR_BY_POSITION) {
            const bool bAccepted = PcSoundPositionPairAccepted(dEnvelope, Ps2[i], PcWave);
            S.lByPosition++;
            S.lByPositionAccepted += bAccepted;
            printf("  by position %s: PS2 wave %zu (%u Hz, group %u, %.4f s) with %s (%u Hz, group %u, %.4f s): "
                   "envelope %.3f, r %.3f\n",
                bAccepted ? "accepted" : "rejected", i, A.lRate, Ps2[i].bGroup, Ps2[i].fDuration, sName.c_str(),
                B.lRate, PcWave.bGroup, PcWave.fDuration, dEnvelope, dCorrelation);
            if (!bAccepted) {
                // The PS2 wave plays.
                Mapped.erase(Ps2[i].lHeaderOffset);
                S.lBankedRecordsMapped--;
                S.lBankedPaired--;
                S.lBankedUnpaired++;
                UnpairedRecords[Ps2[i].lHeaderOffset] = true;
                free(pPcPcm);
                continue;
            }
        }
        if (!PcSoundPreferPc(A.lRate, B.lRate, Ps2[i].fDuration, PcWave.fDuration)) {
            // The PS2 wave plays.
            S.lKeptPs2Rate++;
            Mapped.erase(Ps2[i].lHeaderOffset);
            S.lBankedRecordsMapped--;
            S.lBankedPaired--;
            S.lBankedUnpaired++;
            UnpairedRecords[Ps2[i].lHeaderOffset] = true;
            free(pPcPcm);
            continue;
        }
        S.lCompared++;
        S.lPcIma += B.wFormat == WAVE_FORMAT_TAG_IMA_ADPCM;
        S.lPcPcm += B.wFormat == WAVE_FORMAT_TAG_PCM;
        S.lPcHigherRate += B.lRate > A.lRate;
        S.lPcSameRate += B.lRate == A.lRate;
        S.lPcLowerRate += B.lRate < A.lRate;
        S.dSumPs2Rate += A.lRate;
        S.dSumPcRate += B.lRate;
        S.Ps2Rates[RateBand(A.lRate)]++;
        S.PcRates[RateBand(B.lRate)]++;
        S.dPs2Seconds += static_cast<double>(Ps2Pcm.size()) / A.lRate;
        S.dPs2Bytes += A.lSize;
        S.dPcBytes += B.lSize;
        S.dSumCorrelation += dCorrelation;
        if (dEnvelope != PC_SOUND_ENVELOPE_UNMEASURED) {
            S.lEnvelopeMeasured++;
            S.dSumEnvelope += dEnvelope;
        }
        S.lAbove99 += dCorrelation >= 0.99;
        S.lAbove95 += dCorrelation >= 0.95;
        S.lAbove90 += dCorrelation >= 0.90;
        S.lEnvelopeAbove90 += dEnvelope >= 0.90;
        if (dEnvelope != PC_SOUND_ENVELOPE_UNMEASURED && dEnvelope < 0.8 && dCorrelation < 0.8) {
            S.lProbablyWrong++;
            bFailed = true;
            printf("  probable wrong pair: PS2 wave %zu (record %06x, %u Hz, %.4f s) with %s (%u Hz): r %.3f, "
                   "envelope %.3f\n",
                i, Ps2[i].lHeaderOffset, A.lRate, Ps2[i].fDuration, sName.c_str(), B.lRate, dCorrelation, dEnvelope);
        } else if (g_bVerbose && dCorrelation < 0.9) {
            printf("  low waveform r %.3f (envelope %.3f): %s, PS2 %u Hz, PC %u Hz\n", dCorrelation, dEnvelope,
                sName.c_str(), A.lRate, B.lRate);
        }
        if (B.lRate > A.lRate) {
            double dTotal = 0.0;
            const double dAbove = EnergyAbove(pPcPcm, lPcFrames, B.lRate, A.lRate / 2.0, &dTotal);
            if (dAbove >= 0.0) {
                S.lEnergyMeasured++;
                S.dSumEnergyAbove += dAbove;
                S.lEnergyAbove1 += dAbove > 0.01;
                S.lEnergyAbove5 += dAbove > 0.05;
            }
        }
        free(pPcPcm);
    }
    S.lPs2BankedRecords = static_cast<uint32>(BankedRecords.size());
    // A record some table entries pair and others do not still plays the PC wave.
    for (const auto &R : UnpairedRecords) {
        if (Mapped.count(R.first))
            S.lBankedUnpaired--;
    }
    Print(Scene.sName.c_str(), S);
    g_Tally.lScenes++;
    if (bFailed)
        g_Tally.lFailures++;
    Add(g_Tally, S);
}

std::vector<SScene> FindScenes(const fs::path &PcCorpus, const fs::path &PcInstall, const fs::path &Ps2Corpus,
    const fs::path &Ps2Root) {
    // PS2 .SND members by "folder/name" in lower case.
    std::map<std::string, fs::path> Ps2Snds;
    for (const fs::directory_entry &E : fs::recursive_directory_iterator(Ps2Corpus)) {
        if (!E.is_regular_file() || Lower(E.path().extension().string()) != ".snd")
            continue;
        const std::string s = E.path().generic_string();
        const size_t lPos = Lower(s).find("/scenes/");
        if (lPos != std::string::npos)
            Ps2Snds[Lower(s.substr(lPos + 8))] = E.path();
    }
    std::vector<SScene> Scenes;
    for (const fs::directory_entry &E : fs::recursive_directory_iterator(PcCorpus)) {
        if (!E.is_regular_file() || Lower(E.path().extension().string()) != ".snd")
            continue;
        const std::string s = E.path().generic_string();
        const size_t lPos = Lower(s).find("/scenes/");
        if (lPos == std::string::npos)
            continue;
        const std::string sRel = s.substr(lPos + 8);
        auto It = Ps2Snds.find(Lower(sRel));
        if (It == Ps2Snds.end())
            continue;
        SScene Scene;
        Scene.sName = sRel.substr(0, sRel.size() - 4);
        Scene.PcSnd = E.path();
        Scene.Ps2Snd = It->second;
        Scene.PcWhd = PcInstall / "Scenes" / (Scene.sName + ".WHD");
        Scene.PcWav = PcInstall / "Scenes" / (Scene.sName + ".WAV");
        // The disc names are 8.3 and upper case.
        const size_t lSlash = Scene.sName.rfind('/');
        std::string sFolder = lSlash == std::string::npos ? "" : Scene.sName.substr(0, lSlash);
        std::string sStem = lSlash == std::string::npos ? Scene.sName : Scene.sName.substr(lSlash + 1);
        sStem = sStem.substr(0, 8);
        fs::path Folder;
        if (!FindNoCase(Ps2Root, "SCENES", &Folder))
            continue;
        if (!sFolder.empty() && !FindNoCase(Folder, sFolder, &Folder))
            continue;
        if (!FindNoCase(Folder, sStem + ".WHD", &Scene.Ps2Whd) || !FindNoCase(Folder, sStem + ".WAV", &Scene.Ps2Wav))
            continue;
        Scenes.push_back(Scene);
    }
    std::sort(Scenes.begin(), Scenes.end(), [](const SScene &a, const SScene &b) { return a.sName < b.sName; });
    return Scenes;
}

} // namespace

int main(int argc, char **argv) {
    std::vector<std::string> Args, Filters;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-v"))
            g_bVerbose = true;
        else
            Args.push_back(argv[i]);
    }
    if (Args.size() < 4) {
        fprintf(stderr, "usage: pc_sound_map_test PC_CORPUS PC_INSTALL PS2_CORPUS PS2_ROOT [-v] [scene...]\n");
        return 2;
    }
    Filters.assign(Args.begin() + 4, Args.end());
    const std::vector<SScene> Scenes = FindScenes(Args[0], Args[1], Args[2], Args[3]);
    for (const SScene &Scene : Scenes) {
        bool bWanted = Filters.empty();
        for (const std::string &f : Filters)
            bWanted = bWanted || Lower(Scene.sName).find(Lower(f)) != std::string::npos;
        if (bWanted)
            CheckScene(Scene);
    }
    Print("all", g_Tally);
    printf("%u scenes, %u with failures\n", g_Tally.lScenes, g_Tally.lFailures);
    return g_Tally.lFailures ? 1 : 0;
}
