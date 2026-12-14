// Checks the PC release's scene sound against what the port's sound DLL
// reads, and against the PS2 disc's copy of the same sounds
// (docs/internals/formats/snd.md, "PC version").
//
// For every PC scene (each .SND under the unzipped PC corpus):
// - the .SND has the PS2 container (header 3, 4; the info block; 25 type
//   tables) and every Wave record names a record of the scene's PC .WHD;
// - every banked record decodes with pcdata/pcsound.cpp (IMA ADPCM or PCM)
//   to the record's sample count and the Wave's duration;
// - every streamed record names an entry of pc_eng.str at its offset, with its
//   own name, channels and rate, in a codec the port's stream reader plays;
// - with the PS2 scene: the Wave records are paired in table order (with
//   their durations as the guide where a table has an extra record), and
//   banked pairs are decoded on both sides (PS2 SPU ADPCM or mu-law) and
//   compared: sample rate, length, and the waveform's normalised correlation
//   at the best small lag after resampling the PC wave to the PS2 rate (and
//   the correlation of their 10 ms loudness envelopes); streamed pairs
//   compare the PC entry's length with the PS2 Wave's duration.
// Exit status 1 when a PC scene fails one of the first three checks; the PS2
// comparison only reports.
//
// usage: pc_sound_test PC_CORPUS PC_INSTALL [PS2_CORPUS PS2_SCENES] [-v] [-dump DIR]
//   PC_CORPUS  build/pc-only/corpus-pc (one directory per archive, members under Scenes/)
//   PC_INSTALL the Steam install (Scenes/**.WHD, .WAV and pc_eng.str)
//   PS2_CORPUS build/pc-only/corpus-ps2, PS2_SCENES the disc's SCENES directory
//
// Build: zig c++ (or clang++) -std=c++17 -O2 -Isrc -Iport tools/port/tests/pc_sound_test.cpp
//        port/engine/system/_sdl/pcdata/pcsound.cpp -o build/pc-only/sound/pc_sound_test.exe
#include "engine/system/_sdl/pcdata/pcsound.h"
#include <algorithm>
#include <cctype>
#include <cmath>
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
// -dump DIR: the banked IMA waves are also written as IMA ADPCM RIFF files
// with this decoder's output beside them, for an independent decoder to check
// (docs/internals/formats/snd.md: ffmpeg's adpcm_ima_wav gives the same samples).
std::string g_sDumpDir;
uint32 g_lDumped;
enum { DUMP_LIMIT = 2000 };

void PutU32(FILE *pFile, uint32 lValue) { fwrite(&lValue, 4, 1, pFile); }
void PutU16(FILE *pFile, uint16 wValue) { fwrite(&wValue, 2, 1, pFile); }

void DumpIma(const uint8 *pData, const SWaveHeaderFields &F, const int16 *pPcm, uint32 lFrames) {
    char szPath[1024];
    snprintf(szPath, sizeof(szPath), "%s/%05u.wav", g_sDumpDir.c_str(), g_lDumped);
    FILE *pFile = fopen(szPath, "wb");
    if (!pFile)
        return;
    // WAVEFORMATEX for WAVE_FORMAT_IMA_ADPCM with cbSize 2 (samples per block),
    // then a fact chunk with the sample count.
    const uint32 lBlock = F.lBlockAlign ? F.lBlockAlign : 0x400;
    fwrite("RIFF", 1, 4, pFile);
    PutU32(pFile, 4 + 8 + 20 + 8 + 4 + 8 + F.lSize);
    fwrite("WAVEfmt ", 1, 8, pFile);
    PutU32(pFile, 20);
    PutU16(pFile, 0x11);
    PutU16(pFile, static_cast<uint16>(F.lChannels));
    PutU32(pFile, F.lRate);
    PutU32(pFile, F.lRate * lBlock / (F.lSamplesPerBlock ? F.lSamplesPerBlock : 2041));
    PutU16(pFile, static_cast<uint16>(lBlock));
    PutU16(pFile, 4);
    PutU16(pFile, 2);
    PutU16(pFile, static_cast<uint16>(F.lSamplesPerBlock));
    fwrite("fact", 1, 4, pFile);
    PutU32(pFile, 4);
    PutU32(pFile, lFrames);
    fwrite("data", 1, 4, pFile);
    PutU32(pFile, F.lSize);
    fwrite(pData, 1, F.lSize, pFile);
    fclose(pFile);
    snprintf(szPath, sizeof(szPath), "%s/%05u.s16", g_sDumpDir.c_str(), g_lDumped);
    pFile = fopen(szPath, "wb");
    if (pFile) {
        fwrite(pPcm, sizeof(int16), static_cast<size_t>(lFrames) * F.lChannels, pFile);
        fclose(pFile);
    }
    g_lDumped++;
}

Bytes ReadFile(const fs::path &Path) {
    Bytes Data;
    FILE *pFile = fopen(Path.string().c_str(), "rb");
    if (!pFile)
        return Data;
    fseek(pFile, 0, SEEK_END);
    const long lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    Data.resize(lSize > 0 ? static_cast<size_t>(lSize) : 0);
    if (!Data.empty() && fread(Data.data(), 1, Data.size(), pFile) != Data.size())
        Data.clear();
    fclose(pFile);
    return Data;
}

uint32 U32(const Bytes &Data, size_t lOffset) {
    if (lOffset + 4 > Data.size())
        return 0;
    uint32 lValue;
    memcpy(&lValue, &Data[lOffset], 4);
    return lValue;
}

float F32(const Bytes &Data, size_t lOffset) {
    uint32 lBits = U32(Data, lOffset);
    float fValue;
    memcpy(&fValue, &lBits, 4);
    return fValue;
}

std::string Lower(std::string s) {
    for (char &c : s)
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

// A child of Dir whose name matches Name ignoring case.
bool FindChild(const fs::path &Dir, const std::string &Name, fs::path *pOut) {
    std::error_code Error;
    if (!fs::is_directory(Dir, Error))
        return false;
    for (const fs::directory_entry &Entry : fs::directory_iterator(Dir, Error)) {
        if (Lower(Entry.path().filename().string()) == Lower(Name)) {
            *pOut = Entry.path();
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------------- .SND

enum {
    TYPE_SOUND = 1,
    TYPE_WAVE = 4,
    TYPE_COUNT = 25,
    INFO_SIZE = 0xd4,
    WAVE_HEADER_UNSET = 0xcdcdcdcc
};

struct SSoundFile {
    Bytes Data;
    bool bValid;
    uint32 alCount[TYPE_COUNT];
    std::vector<uint32> Waves; // Wave table: record offsets
    std::string sStreamFile;
};

bool ParseSound(SSoundFile *pSound, std::string *pError) {
    const Bytes &D = pSound->Data;
    pSound->bValid = false;
    if (D.size() < 0x20 || U32(D, 4) != D.size() || U32(D, 8) != 3 || U32(D, 12) != 4) {
        *pError = "header";
        return false;
    }
    const uint32 lInfo = U32(D, 0);
    if (lInfo < 16 || lInfo + INFO_SIZE > D.size()) {
        *pError = "info block";
        return false;
    }
    const uint32 lStream = U32(D, lInfo + 4);
    if (lStream && lStream < D.size())
        pSound->sStreamFile = reinterpret_cast<const char *>(&D[lStream]);
    for (uint32 t = 0; t != TYPE_COUNT; t++) {
        pSound->alCount[t] = U32(D, lInfo + 0x0c + t * 4);
        const uint32 lTable = U32(D, lInfo + 0x70 + t * 4);
        if (pSound->alCount[t] && static_cast<uint64>(lTable) + pSound->alCount[t] * 4ull > D.size()) {
            *pError = "type table outside the file";
            return false;
        }
        for (uint32 i = 0; i != pSound->alCount[t]; i++) {
            const uint32 lRecord = U32(D, lTable + i * 4);
            if (!lRecord || lRecord + 0x14 > D.size()) {
                *pError = "type table entry outside the file";
                return false;
            }
            if (t == TYPE_WAVE)
                pSound->Waves.push_back(lRecord);
        }
    }
    pSound->bValid = true;
    return true;
}

uint32 WaveHeaderOffset(const SSoundFile &Sound, uint32 lWave) {
    return U32(Sound.Data, lWave + 0x14);
}

float WaveDuration(const SSoundFile &Sound, uint32 lWave) {
    return F32(Sound.Data, lWave + 0x18);
}

bool WaveIsStreamed(const SSoundFile &Sound, uint32 lWave) {
    return (U32(Sound.Data, lWave + 0x0c) & 1) != 0;
}

bool HeaderUnset(uint32 lHeader) {
    return lHeader == 0 || (lHeader & ~1u) == WAVE_HEADER_UNSET;
}

// ---------------------------------------------------------------- pc_eng.str index

struct SStreamEntry {
    uint64 lOffset;
    uint64 lSize;
    uint32 lCodec;
    uint32 lTotalSamples;
    uint32 lChannels;
    uint32 lRate;
    std::string sName;
};

struct SStreamIndex {
    uint32 lPlatform;
    std::multimap<uint64, SStreamEntry> ByOffset;
};

bool ReadAt(FILE *pFile, uint64 lOffset, void *pBuffer, size_t lSize) {
#if defined(_WIN32)
    const bool bSeek = _fseeki64(pFile, static_cast<int64>(lOffset), SEEK_SET) == 0;
#else
    const bool bSeek = fseeko(pFile, static_cast<off_t>(lOffset), SEEK_SET) == 0;
#endif
    return bSeek && fread(pBuffer, 1, lSize, pFile) == lSize;
}

bool ReadStreamIndex(const fs::path &Path, SStreamIndex *pIndex) {
    FILE *pFile = fopen(Path.string().c_str(), "rb");
    if (!pFile)
        return false;
    uint8 aHeader[0x28];
    bool bOk = ReadAt(pFile, 0, aHeader, sizeof(aHeader)) && memcmp(aHeader, "IOISNDSTREAM", 12) == 0;
    uint32 lIndex = 0, lCount = 0;
    if (bOk) {
        memcpy(&lIndex, aHeader + 0x10, 4);
        memcpy(&lCount, aHeader + 0x14, 4);
        memcpy(&pIndex->lPlatform, aHeader + 0x20, 4);
    }
    Bytes Table(static_cast<size_t>(lCount) * 0x48);
    bOk = bOk && ReadAt(pFile, lIndex, Table.data(), Table.size());
    uint64 lMeta = lIndex;
    for (uint32 i = 0; bOk && i != lCount; i++) {
        uint64 lFormat, lName;
        memcpy(&lFormat, &Table[i * 0x48 + 0x18], 8);
        memcpy(&lName, &Table[i * 0x48 + 0x30], 8);
        lMeta = std::min(lMeta, std::min(lFormat, lName));
    }
    Bytes Meta(static_cast<size_t>(lIndex - lMeta));
    bOk = bOk && ReadAt(pFile, lMeta, Meta.data(), Meta.size());
    for (uint32 i = 0; bOk && i != lCount; i++) {
        const uint8 *p = &Table[i * 0x48];
        SStreamEntry Entry;
        uint64 lFormat, lName, lNameLength;
        uint32 lFormatSize;
        memcpy(&Entry.lOffset, p + 0x08, 8);
        memcpy(&Entry.lSize, p + 0x10, 8);
        memcpy(&lFormat, p + 0x18, 8);
        memcpy(&lFormatSize, p + 0x20, 4);
        memcpy(&lNameLength, p + 0x28, 8);
        memcpy(&lName, p + 0x30, 8);
        Entry.sName.assign(reinterpret_cast<const char *>(&Meta[lName - lMeta]), static_cast<size_t>(lNameLength));
        const uint8 *pFormat = &Meta[lFormat - lMeta];
        memcpy(&Entry.lCodec, pFormat, 4);
        memcpy(&Entry.lTotalSamples, pFormat + 4, 4);
        memcpy(&Entry.lChannels, pFormat + 8, 4);
        memcpy(&Entry.lRate, pFormat + 12, 4);
        (void)lFormatSize;
        pIndex->ByOffset.insert(std::make_pair(Entry.lOffset, Entry));
    }
    fclose(pFile);
    return bOk;
}

// The entry the port's PcStreamsFind (native mode) chooses.
const SStreamEntry *FindStreamEntry(const SStreamIndex &Index, uint32 lOffset, uint32 lChannels, uint32 lRate,
    const char *pszName) {
    const SStreamEntry *pBest = 0;
    auto Range = Index.ByOffset.equal_range(lOffset);
    for (auto It = Range.first; It != Range.second; ++It) {
        const SStreamEntry &Entry = It->second;
        if (pszName && Lower(Entry.sName) == Lower(pszName))
            return &Entry;
        const bool bWav = Entry.sName.size() > 4 && Lower(Entry.sName.substr(Entry.sName.size() - 4)) == ".wav";
        if (!pBest && bWav && Entry.lChannels == lChannels && Entry.lRate == lRate)
            pBest = &Entry;
    }
    return pBest;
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

// A banked PS2 wave, mono (every banked PS2 record has one channel).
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

// B resampled from lRateB to lRateA by linear interpolation. (The PS2 copies
// were made from the same sources by plain decimation, with no low-pass: a
// box filter over each PS2 sample period lowers the correlation, mean 0.88
// against 0.94.)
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

// Normalised correlation of A with B at the best lag within +-64 samples of
// A, over A's first four seconds or so (B resampled to A's rate).
double Correlate(const std::vector<int16> &A, uint32 lRateA, const int16 *pB, uint32 lFramesB, uint32 lRateB,
    int32 *plLag) {
    const std::vector<float> R = Resample(pB, lFramesB, lRateB, lRateA, A.size());
    const int32 lMaxLag = 64;
    const size_t lWindow = std::min<size_t>(A.size(), 4 * 22050);
    double dBest = -2.0;
    *plLag = 0;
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
        const double dCorrelation = dAB / sqrt(dAA * dBB);
        if (dCorrelation > dBest) {
            dBest = dCorrelation;
            *plLag = lLag;
        }
    }
    return dBest;
}

// Correlation of the two loudness envelopes (RMS over 10 ms windows), which
// ADPCM noise, aliasing and small phase shifts hardly change: the measure of
// "the same sound" where the waveforms are too noisy to line up sample by
// sample.
double EnvelopeCorrelation(const std::vector<int16> &A, uint32 lRateA, const int16 *pB, uint32 lFramesB, uint32 lRateB) {
    const std::vector<float> R = Resample(pB, lFramesB, lRateB, lRateA, A.size());
    const size_t lWindow = std::max<size_t>(1, lRateA / 100);
    std::vector<double> Ea, Eb;
    for (size_t i = 0; i + lWindow <= A.size(); i += lWindow) {
        double a = 0.0, b = 0.0;
        for (size_t k = i; k != i + lWindow; k++) {
            a += static_cast<double>(A[k]) * A[k];
            b += static_cast<double>(R[k]) * R[k];
        }
        Ea.push_back(sqrt(a / lWindow));
        Eb.push_back(sqrt(b / lWindow));
    }
    if (Ea.size() < 2)
        return 1.0;
    double ma = 0.0, mb = 0.0;
    for (size_t i = 0; i != Ea.size(); i++) {
        ma += Ea[i];
        mb += Eb[i];
    }
    ma /= Ea.size();
    mb /= Eb.size();
    double ab = 0.0, aa = 0.0, bb = 0.0;
    for (size_t i = 0; i != Ea.size(); i++) {
        ab += (Ea[i] - ma) * (Eb[i] - mb);
        aa += (Ea[i] - ma) * (Ea[i] - ma);
        bb += (Eb[i] - mb) * (Eb[i] - mb);
    }
    return aa > 0.0 && bb > 0.0 ? ab / sqrt(aa * bb) : 1.0;
}

double Peak(const std::vector<int16> &A) {
    int32 lPeak = 0;
    for (int16 s : A)
        lPeak = std::max(lPeak, std::abs(static_cast<int32>(s)));
    return lPeak;
}

struct STally {
    uint32 lScenes, lSceneFailures;
    uint32 lWaves, lNoHeader, lBadHeader, lUnnamed, lFlagMismatch;
    uint32 lBanked, lBankedIma, lBankedPcm, lBankedOther, lBankedDecoded, lBankedFailed, lBankedLengthOff;
    uint32 lStreamed, lStreamResolved, lStreamByName, lStreamUnresolved, lStreamUnplayable;
    uint32 lPairs, lPairsBanked, lPairsSameRate, lPairsCorrelated, lPairsLow, lPairsSilent, lPairsMixed;
    uint32 lPairsReordered, lPairsAbove99, lPairsAbove95, lPairsLengthOff, lEnvelopeAbove90;
    uint32 lStreamPairs, lStreamPairsLengthOff;
    double dStreamSumLength;
    double dSumEnvelope;
    double dWorstCorrelation, dSumCorrelation, dWorstLength, dSumLength;
    std::map<uint32, uint32> CodecCounts;
};

STally g_Tally;

struct SScene {
    std::string sName;
    fs::path PcSnd, PcWhd, PcWav, Ps2Snd, Ps2Whd, Ps2Wav;
};

// Pairs the two Wave tables: in order, skipping a record on one side when its
// duration does not match and the next one does (one table has an extra).
std::vector<std::pair<size_t, size_t> > PairWaves(const SSoundFile &Ps2, const SSoundFile &Pc) {
    std::vector<std::pair<size_t, size_t> > Pairs;
    size_t i = 0, j = 0;
    auto Close = [&](size_t a, size_t b) {
        const float da = WaveDuration(Ps2, Ps2.Waves[a]), db = WaveDuration(Pc, Pc.Waves[b]);
        return std::fabs(da - db) <= 0.02f + 0.01f * std::max(da, db);
    };
    while (i < Ps2.Waves.size() && j < Pc.Waves.size()) {
        if (Close(i, j)) {
            Pairs.push_back(std::make_pair(i, j));
            i++;
            j++;
            continue;
        }
        bool bSkipped = false;
        for (size_t k = 1; k <= 3 && !bSkipped; k++) {
            if (j + k < Pc.Waves.size() && Close(i, j + k)) {
                j += k;
                bSkipped = true;
            } else if (i + k < Ps2.Waves.size() && Close(i + k, j)) {
                i += k;
                bSkipped = true;
            }
        }
        if (!bSkipped) {
            // Same position, different length: still the same sound (a PC
            // re-edit); pair it and let the comparison report it.
            Pairs.push_back(std::make_pair(i, j));
            i++;
            j++;
        }
    }
    return Pairs;
}

void CheckScene(const SScene &Scene, const SStreamIndex &PcIndex) {
    STally &T = g_Tally;
    T.lScenes++;
    uint32 lFailures = 0;
    SSoundFile Pc;
    Pc.Data = ReadFile(Scene.PcSnd);
    const Bytes PcWhd = ReadFile(Scene.PcWhd);
    const Bytes PcWav = ReadFile(Scene.PcWav);
    std::string sError;
    if (!ParseSound(&Pc, &sError) || PcWhd.size() < 16 || PcWav.size() < 16) {
        printf("%s: FAIL cannot read (%s)\n", Scene.sName.c_str(), sError.c_str());
        T.lSceneFailures++;
        return;
    }
    uint32 lBankFailures = 0, lStreamFailures = 0;
    for (uint32 lWave : Pc.Waves) {
        T.lWaves++;
        const uint32 lHeader = WaveHeaderOffset(Pc, lWave) & ~1u;
        if (HeaderUnset(lHeader)) {
            T.lNoHeader++;
            continue;
        }
        SWaveHeaderFields F;
        if (!PcSoundReadWaveHeader(PcWhd.data(), PcWhd.size(), lHeader, &F)) {
            T.lBadHeader++;
            lFailures++;
            continue;
        }
        const char *pszName = PcSoundWaveHeaderName(PcWhd.data(), PcWhd.size(), lHeader);
        if (!pszName)
            T.lUnnamed++;
        // SWave::IsStreamed and the record's stream bit agree.
        if (WaveIsStreamed(Pc, lWave) != ((F.wDataInStreams & WAVE_HEADER_IN_STREAM) != 0))
            T.lFlagMismatch++;
        if (F.wDataInStreams & WAVE_HEADER_IN_STREAM) {
            T.lStreamed++;
            const SStreamEntry *pEntry = FindStreamEntry(PcIndex, F.lOffset, F.lChannels, F.lRate, pszName);
            if (!pEntry) {
                T.lStreamUnresolved++;
                lStreamFailures++;
                if (g_bVerbose)
                    printf("  %s: stream %06x %s not in pc_eng.str at %u\n", Scene.sName.c_str(), lHeader,
                        pszName ? pszName : "?", F.lOffset);
                continue;
            }
            T.lStreamResolved++;
            if (pszName && Lower(pEntry->sName) == Lower(pszName))
                T.lStreamByName++;
            T.CodecCounts[pEntry->lCodec]++;
            // The port's stream reader plays PCM16, mono IMA ADPCM and Vorbis.
            const bool bPlayable = pEntry->lChannels >= 1 && pEntry->lChannels <= 2 && (pEntry->lCodec == 2 || (pEntry->lCodec == 3 && pEntry->lChannels == 1) || pEntry->lCodec == 4);
            if (!bPlayable) {
                T.lStreamUnplayable++;
                lStreamFailures++;
            }
            continue;
        }
        T.lBanked++;
        if (F.wFormat == WAVE_FORMAT_TAG_IMA_ADPCM)
            T.lBankedIma++;
        else if (F.wFormat == WAVE_FORMAT_TAG_PCM)
            T.lBankedPcm++;
        else
            T.lBankedOther++;
        int16 *pPcm = 0;
        uint32 lFrames = 0;
        if (!PcSoundDecodeBankedWave(PcWav.data(), PcWav.size(), F, &pPcm, &lFrames)) {
            T.lBankedFailed++;
            lBankFailures++;
            if (g_bVerbose)
                printf("  %s: bank %06x %s format %x does not decode\n", Scene.sName.c_str(), lHeader,
                    pszName ? pszName : "?", F.wFormat);
            continue;
        }
        T.lBankedDecoded++;
        if (!g_sDumpDir.empty() && g_lDumped < DUMP_LIMIT && F.wFormat == WAVE_FORMAT_TAG_IMA_ADPCM && (T.lBankedDecoded % 5) == 0)
            DumpIma(&PcWav[F.lOffset], F, pPcm, lFrames);
        // The record's sample count and the Wave's duration agree with the data.
        const float fSeconds = static_cast<float>(lFrames) / F.lRate;
        if (lFrames != F.lSamples || std::fabs(fSeconds - WaveDuration(Pc, lWave)) > 0.001f) {
            T.lBankedLengthOff++;
            if (g_bVerbose)
                printf("  %s: bank %06x %s %u frames, record %u, duration %.4f vs %.4f\n", Scene.sName.c_str(),
                    lHeader, pszName ? pszName : "?", lFrames, F.lSamples, fSeconds, WaveDuration(Pc, lWave));
        }
        free(pPcm);
    }
    lFailures += lBankFailures + lStreamFailures;

    // Against the PS2 copy.
    uint32 lLow = 0;
    if (!Scene.Ps2Snd.empty()) {
        SSoundFile Ps2;
        Ps2.Data = ReadFile(Scene.Ps2Snd);
        const Bytes Ps2Whd = ReadFile(Scene.Ps2Whd);
        const Bytes Ps2Wav = ReadFile(Scene.Ps2Wav);
        if (ParseSound(&Ps2, &sError) && Ps2Whd.size() >= 16 && Ps2Wav.size() >= 16) {
            // Decoded PS2 banked waves by table index (empty: not banked or not decodable).
            std::map<size_t, std::vector<int16> > Ps2Decoded;
            auto Ps2Wave = [&](size_t i, SWaveHeaderFields *pFields) -> const std::vector<int16> * {
                const uint32 lHeader = WaveHeaderOffset(Ps2, Ps2.Waves[i]) & ~1u;
                if (HeaderUnset(lHeader) || !PcSoundReadWaveHeader(Ps2Whd.data(), Ps2Whd.size(), lHeader, pFields) || (pFields->wDataInStreams & WAVE_HEADER_IN_STREAM))
                    return 0;
                std::map<size_t, std::vector<int16> >::iterator It = Ps2Decoded.find(i);
                if (It == Ps2Decoded.end()) {
                    std::vector<int16> Pcm;
                    if (!DecodePs2Banked(Ps2Wav, *pFields, &Pcm))
                        Pcm.clear();
                    It = Ps2Decoded.insert(std::make_pair(i, Pcm)).first;
                }
                return It->second.empty() ? 0 : &It->second;
            };
            for (const std::pair<size_t, size_t> &Pair : PairWaves(Ps2, Pc)) {
                T.lPairs++;
                const uint32 lPcHeader = WaveHeaderOffset(Pc, Pc.Waves[Pair.second]) & ~1u;
                const uint32 lPs2Header = WaveHeaderOffset(Ps2, Ps2.Waves[Pair.first]) & ~1u;
                SWaveHeaderFields A, B;
                if (HeaderUnset(lPs2Header) || HeaderUnset(lPcHeader) || !PcSoundReadWaveHeader(Ps2Whd.data(), Ps2Whd.size(), lPs2Header, &A) || !PcSoundReadWaveHeader(PcWhd.data(), PcWhd.size(), lPcHeader, &B))
                    continue;
                const bool bA = !(A.wDataInStreams & WAVE_HEADER_IN_STREAM);
                const bool bB = !(B.wDataInStreams & WAVE_HEADER_IN_STREAM);
                if (bA != bB) {
                    T.lPairsMixed++;
                    if (g_bVerbose)
                        printf("  %s: %06x/%06x %s banked on the %s only\n", Scene.sName.c_str(), lPs2Header,
                            lPcHeader, PcSoundWaveHeaderName(PcWhd.data(), PcWhd.size(), lPcHeader),
                            bA ? "PS2" : "PC");
                    continue;
                }
                if (!bA) {
                    // Both streamed: the PC entry the port plays lasts as long as
                    // the PS2 record (the engine's timers come from the SND).
                    const SStreamEntry *pEntry = FindStreamEntry(PcIndex, B.lOffset, B.lChannels, B.lRate,
                        PcSoundWaveHeaderName(PcWhd.data(), PcWhd.size(), lPcHeader));
                    if (!pEntry || !A.lRate || !A.lChannels || !pEntry->lRate || !pEntry->lChannels)
                        continue;
                    T.lStreamPairs++;
                    // The SND's duration: a stereo record's lSamples counts both
                    // channels on both discs.
                    const double dPs2 = WaveDuration(Ps2, Ps2.Waves[Pair.first]);
                    const double dPc = static_cast<double>(pEntry->lTotalSamples) / pEntry->lChannels / pEntry->lRate;
                    const double dDifference = std::fabs(dPs2 - dPc);
                    T.dStreamSumLength += dDifference;
                    if (dDifference > 0.05 && dDifference > 0.02 * std::max(dPs2, dPc)) {
                        T.lStreamPairsLengthOff++;
                        if (g_bVerbose)
                            printf("  %s: stream %06x/%06x %s %.3f s on the PS2, %.3f s on the PC\n", Scene.sName.c_str(),
                                lPs2Header, lPcHeader, pEntry->sName.c_str(), dPs2, dPc);
                    }
                    continue;
                }
                T.lPairsBanked++;
                int16 *pPcPcm = 0;
                uint32 lPcFrames = 0;
                const std::vector<int16> *pPs2Pcm = Ps2Wave(Pair.first, &A);
                if (!pPs2Pcm || !PcSoundDecodeBankedWave(PcWav.data(), PcWav.size(), B, &pPcPcm, &lPcFrames))
                    continue;
                if (Peak(*pPs2Pcm) < 64) {
                    // Silence (a placeholder wave) has no waveform to compare.
                    T.lPairsSilent++;
                    free(pPcPcm);
                    continue;
                }
                int32 lLag = 0;
                double dCorrelation = Correlate(*pPs2Pcm, A.lRate, pPcPcm, lPcFrames, B.lRate, &lLag);
                // Sets of near-identical variations (impacts_concrete_1 to 3)
                // are not always in the same order on the two discs: a pair
                // that does not match is also tried against the PS2 waves of
                // a similar length near it in the table.
                size_t lMatched = Pair.first;
                if (dCorrelation < 0.9) {
                    const float fPcSeconds = static_cast<float>(lPcFrames) / B.lRate;
                    const size_t lFirst = Pair.first > 12 ? Pair.first - 12 : 0;
                    for (size_t k = lFirst; k < Ps2.Waves.size() && k <= Pair.first + 12; k++) {
                        SWaveHeaderFields C;
                        const std::vector<int16> *pOther = k == Pair.first ? 0 : Ps2Wave(k, &C);
                        if (!pOther)
                            continue;
                        const float fSeconds = static_cast<float>(pOther->size()) / C.lRate;
                        if (std::fabs(fSeconds - fPcSeconds) > 0.05f * fPcSeconds + 0.01f)
                            continue;
                        int32 lOtherLag = 0;
                        const double dOther = Correlate(*pOther, C.lRate, pPcPcm, lPcFrames, B.lRate, &lOtherLag);
                        if (dOther > dCorrelation) {
                            dCorrelation = dOther;
                            lLag = lOtherLag;
                            lMatched = k;
                            A = C;
                            pPs2Pcm = pOther;
                        }
                    }
                    if (lMatched != Pair.first)
                        T.lPairsReordered++;
                }
                if (A.lRate == B.lRate)
                    T.lPairsSameRate++;
                const double dLength = std::fabs(static_cast<double>(pPs2Pcm->size()) / A.lRate - static_cast<double>(lPcFrames) / B.lRate);
                T.dWorstLength = std::max(T.dWorstLength, dLength);
                T.dSumLength += dLength;
                // A pair whose lengths differ by more than 2 % (and 20 ms) is a
                // different edit of the sound on the PC: counted, not compared.
                const double dLonger = std::max(static_cast<double>(pPs2Pcm->size()) / A.lRate,
                    static_cast<double>(lPcFrames) / B.lRate);
                if (dLength > 0.02 && dLength > 0.02 * dLonger) {
                    T.lPairsLengthOff++;
                    free(pPcPcm);
                    continue;
                }
                T.lPairsCorrelated++;
                T.dSumCorrelation += dCorrelation;
                if (T.lPairsCorrelated == 1 || dCorrelation < T.dWorstCorrelation)
                    T.dWorstCorrelation = dCorrelation;
                if (dCorrelation >= 0.99)
                    T.lPairsAbove99++;
                if (dCorrelation >= 0.95)
                    T.lPairsAbove95++;
                const double dEnvelope = EnvelopeCorrelation(*pPs2Pcm, A.lRate, pPcPcm, lPcFrames, B.lRate);
                T.dSumEnvelope += dEnvelope;
                if (dEnvelope >= 0.9)
                    T.lEnvelopeAbove90++;
                else if (g_bVerbose)
                    printf("  %s: %06x/%06x %s envelope correlation %.3f\n", Scene.sName.c_str(), lPs2Header,
                        lPcHeader, PcSoundWaveHeaderName(PcWhd.data(), PcWhd.size(), lPcHeader), dEnvelope);
                if (dCorrelation < 0.9) {
                    T.lPairsLow++;
                    lLow++;
                    if (g_bVerbose)
                        printf("  %s: %06x/%06x %s correlation %.3f (lag %d), %u Hz %zu vs %u Hz %u frames\n",
                            Scene.sName.c_str(), lPs2Header, lPcHeader,
                            PcSoundWaveHeaderName(PcWhd.data(), PcWhd.size(), lPcHeader), dCorrelation, lLag,
                            A.lRate, pPs2Pcm->size(), B.lRate, lPcFrames);
                }
                free(pPcPcm);
            }
        }
    }
    if (lFailures)
        T.lSceneFailures++;
    printf("%s: %s (%zu waves; %u bank and %u stream failures; %u PS2 pairs below 0.9)\n", Scene.sName.c_str(),
        lFailures ? "FAIL" : "ok", Pc.Waves.size(), lBankFailures, lStreamFailures, lLow);
}

// The PS2 counterparts of a PC scene: the corpus SND in the same Scenes
// subdirectory, and the loose files under their 8.3 name.
void FindPs2(const fs::path &Ps2Corpus, const fs::path &Ps2Scenes, const fs::path &Relative, SScene *pScene) {
    const std::string sBase = Lower(Relative.stem().string());
    const std::string sDir = Lower(Relative.parent_path().string());
    std::error_code Error;
    for (const fs::directory_entry &Archive : fs::directory_iterator(Ps2Corpus, Error)) {
        fs::path Scenes;
        if (!FindChild(Archive.path(), "Scenes", &Scenes))
            continue;
        fs::path Dir = Scenes;
        if (!sDir.empty() && !FindChild(Scenes, sDir, &Dir))
            continue;
        fs::path Snd;
        if (FindChild(Dir, sBase + ".snd", &Snd)) {
            pScene->Ps2Snd = Snd;
            break;
        }
    }
    if (pScene->Ps2Snd.empty())
        return;
    fs::path Dir = Ps2Scenes;
    if (!sDir.empty() && !FindChild(Ps2Scenes, sDir, &Dir))
        return;
    const std::string sShort = sBase.substr(0, 8);
    if (!FindChild(Dir, sShort + ".whd", &pScene->Ps2Whd) || !FindChild(Dir, sShort + ".wav", &pScene->Ps2Wav))
        pScene->Ps2Snd.clear();
}

} // namespace

int main(int argc, char **argv) {
    std::vector<std::string> Args;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0)
            g_bVerbose = true;
        else if (strcmp(argv[i], "-dump") == 0 && i + 1 < argc)
            g_sDumpDir = argv[++i];
        else
            Args.push_back(argv[i]);
    }
    if (Args.size() != 2 && Args.size() != 4) {
        printf("usage: %s PC_CORPUS PC_INSTALL [PS2_CORPUS PS2_SCENES] [-v]\n", argv[0]);
        return 2;
    }
    const fs::path PcCorpus = Args[0], PcInstall = Args[1];
    fs::path PcScenes, PcStream;
    if (!FindChild(PcInstall, "Scenes", &PcScenes) || !FindChild(PcInstall, "pc_eng.str", &PcStream)) {
        printf("no Scenes or pc_eng.str in %s\n", PcInstall.string().c_str());
        return 2;
    }
    SStreamIndex PcIndex;
    if (!ReadStreamIndex(PcStream, &PcIndex) || PcIndex.lPlatform != 1) {
        printf("cannot read the PC stream index of %s\n", PcStream.string().c_str());
        return 2;
    }
    printf("pc_eng.str: %zu entries, platform %u\n", PcIndex.ByOffset.size(), PcIndex.lPlatform);
    std::vector<SScene> Scenes;
    std::error_code Error;
    for (const fs::directory_entry &Entry : fs::recursive_directory_iterator(PcCorpus, Error)) {
        if (!Entry.is_regular_file() || Lower(Entry.path().extension().string()) != ".snd")
            continue;
        // <archive>/Scenes/<relative>.SND
        fs::path Relative;
        bool bAfterScenes = false;
        for (const fs::path &Part : Entry.path()) {
            if (bAfterScenes)
                Relative /= Part;
            else if (Lower(Part.string()) == "scenes")
                bAfterScenes = true;
        }
        SScene Scene;
        Scene.sName = Relative.generic_string();
        Scene.PcSnd = Entry.path();
        fs::path Dir = PcScenes;
        if (Relative.has_parent_path() && !FindChild(PcScenes, Relative.parent_path().string(), &Dir))
            continue;
        const std::string sBase = Relative.stem().string();
        if (!FindChild(Dir, sBase + ".whd", &Scene.PcWhd) || !FindChild(Dir, sBase + ".wav", &Scene.PcWav)) {
            printf("%s: no WHD/WAV in the install\n", Scene.sName.c_str());
            continue;
        }
        if (Args.size() == 4)
            FindPs2(Args[2], Args[3], Relative, &Scene);
        Scenes.push_back(Scene);
    }
    std::sort(Scenes.begin(), Scenes.end(), [](const SScene &a, const SScene &b) { return a.sName < b.sName; });
    for (const SScene &Scene : Scenes)
        CheckScene(Scene, PcIndex);
    const STally &T = g_Tally;
    printf("\nscenes %u, failing %u\n", T.lScenes, T.lSceneFailures);
    printf("waves %u: %u without a header, %u bad header offsets, %u records without a name, %u whose stream flag "
           "differs from the record's\n",
        T.lWaves, T.lNoHeader, T.lBadHeader, T.lUnnamed, T.lFlagMismatch);
    printf("banked %u (IMA %u, PCM %u, other %u): %u decode, %u fail, %u with a length off the record\n", T.lBanked,
        T.lBankedIma, T.lBankedPcm, T.lBankedOther, T.lBankedDecoded, T.lBankedFailed, T.lBankedLengthOff);
    printf("streamed %u: %u resolve in pc_eng.str (%u by their own name), %u do not, %u in a codec the port cannot "
           "play;",
        T.lStreamed, T.lStreamResolved, T.lStreamByName, T.lStreamUnresolved, T.lStreamUnplayable);
    for (const std::pair<const uint32, uint32> &Codec : T.CodecCounts)
        printf(" codec %u: %u", Codec.first, Codec.second);
    printf("\nPS2 pairs %u: %u banked on both (%u at the same rate), %u banked on one side only\n", T.lPairs,
        T.lPairsBanked, T.lPairsSameRate, T.lPairsMixed);
    if (T.lPairsBanked)
        printf("  length difference: mean %.2f ms, worst %.2f ms; %u pairs differ by over 2 %% and 20 ms (PC re-edits, "
               "not compared)\n",
            1000.0 * T.dSumLength / T.lPairsBanked, 1000.0 * T.dWorstLength, T.lPairsLengthOff);
    if (T.lPairsCorrelated)
        printf("  waveform correlation over %u pairs of the same length (%u silent skipped, %u matched to a neighbour): mean %.4f, worst "
               "%.4f, %u at 0.99 or more, %u below 0.9\n",
            T.lPairsCorrelated, T.lPairsSilent, T.lPairsReordered, T.dSumCorrelation / T.lPairsCorrelated,
            T.dWorstCorrelation, T.lPairsAbove99, T.lPairsLow);
    if (T.lPairsCorrelated)
        printf("  %u at 0.95 or more; loudness envelope correlation: mean %.4f, %u at 0.9 or more\n", T.lPairsAbove95,
            T.dSumEnvelope / T.lPairsCorrelated, T.lEnvelopeAbove90);
    if (T.lStreamPairs)
        printf("  streamed on both: %u pairs, length difference mean %.2f ms, %u differ by over 2 %% and 50 ms\n",
            T.lStreamPairs, 1000.0 * T.dStreamSumLength / T.lStreamPairs, T.lStreamPairsLengthOff);
    return T.lSceneFailures ? 1 : 0;
}
