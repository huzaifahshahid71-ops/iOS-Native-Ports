// PC release streams (pc_eng.str) for the SDL sound backend.
//
// The PS2 disc's streamed speech is 16 kHz mu-law and its music 32 kHz; the
// PC release has the same lines and tracks at up to 44.1 kHz as IMA ADPCM,
// PCM or Ogg Vorbis. soundsdl.cpp asks this unit for the PC entry behind a
// PS2 stream record and, when there is one, decodes it instead of the PS2
// bytes. Every failure leaves the PS2 data in use.
//
// When the scene data itself is the PC's, the engine installs pc_eng.str as
// its stream file and the wave header records name PC entries by their
// offset; the unit then reads that one index and serves every streamed record
// from it (PcStreamsNative).
#include "engine/audio/soundengine/_sdl/pcstreamsdl.h"
#include "engine/system/_sdl/pczip.h"
#include "engine/system/_sdl/portbytes.h"
#include "engine/system/_sdl/portstring.h"
#include "engine/system/_sdl/pcdata/pcsound.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/sysfile.h"
#include <SDL3/SDL.h>

#if defined(OPENBLOOD_HAVE_FFMPEG)
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
}
#endif

extern ZSysFile *g_pSysFile;

namespace {

enum {
    // "IOISNDSTREAM", version, index offset, entry count, data start, 0,
    // platform, 1.
    STREAM_HEADER_SIZE = 0x28,
    STREAM_INDEX_OFFSET = 0x10,
    STREAM_ENTRY_COUNT = 0x14,
    STREAM_ENTRY_SIZE = 0x48,
    // The format records and names sit between the sample data and the index.
    // Both containers keep them under 300 KB; anything far larger is not an
    // index this unit understands.
    STREAM_MAX_ENTRIES = 0x10000,
    STREAM_MAX_METADATA = 0x1000000,
    // Index word +0x38 is 4 when the entry carries LIP blocks.
    STREAM_LIP_FLAG = 4,
    // Header word +0x20: the platform the container was built for.
    STREAM_PLATFORM = 0x20,
    STREAM_PLATFORM_PC = 1,
    STREAM_PLATFORM_PS2 = 2,
    STREAM_BLOCK_SIZE = 0x1000,
    IMA_BLOCK_SIZE = 0x400,
    // The file is read in pieces of this many 0x1000-byte blocks.
    RAW_CHUNK_BLOCKS = 16,
    // Decoded frames held between reads: four IMA blocks (4 x 2041), or one
    // Vorbis packet (at most 4096 frames).
    CARRY_FRAMES = 8192,
    VORBIS_IO_BUFFER = 32768,
    MAX_STREAM_RATE = 192000
};

// The values every container entry shares; the PS2 and PC indexes use the
// same layout and only the PC entries leave this unit.
struct SStreamIndex {
    uint32 lCount;
    SPcStreamEntry *pEntries;
    char *pNames;
    // PS2: the entries in offset order. PC: in name order.
    SPcStreamEntry **ppSorted;
};

typedef bool (*FReadAt)(void *pContext, uint64 lOffset, void *pBuffer, uint32 lSize);

SStreamIndex s_Ps2Index;
SStreamIndex s_PcIndex;
// The PC container: a host file, or (s_szSysPcFile) a file of g_pSysFile.
SDL_IOStream *s_pPcFile;
char s_szSysPcFile[260];
// The engine's own stream file is the PC container (PC scene data): the PC
// index is sorted by offset and there is no PS2 index.
bool s_bNative;
char s_szInstalledFor[260];
bool s_bInstallTried;

uint64 ReadU64(const uint8 *p)
{
    return static_cast<uint64>(PortReadU32LE(p)) | (static_cast<uint64>(PortReadU32LE(p + 4)) << 32);
}

void FreeIndex(SStreamIndex *pIndex)
{
    SDL_free(pIndex->pEntries);
    SDL_free(pIndex->pNames);
    SDL_free(pIndex->ppSorted);
    SDL_zerop(pIndex);
}

bool ReadPs2At(void *pContext, uint64 lOffset, void *pBuffer, uint32 lSize)
{
    // ZSysFile offsets are a long, 32 bits on Windows; PS2_ENG.STR is 1.8 GB.
    if (lOffset + lSize > 0x7fffffffull)
        return false;
    const char *pszFile = static_cast<const char *>(pContext);
    return g_pSysFile->Load(pszFile, pBuffer, static_cast<long int>(lSize), static_cast<long int>(lOffset), false) ==
        static_cast<long int>(lSize);
}

bool ReadHostAt(void *pContext, uint64 lOffset, void *pBuffer, uint32 lSize)
{
    SDL_IOStream *pFile = static_cast<SDL_IOStream *>(pContext);
    if (SDL_SeekIO(pFile, static_cast<Sint64>(lOffset), SDL_IO_SEEK_SET) < 0)
        return false;
    return SDL_ReadIO(pFile, pBuffer, lSize) == lSize;
}

// Up to lSize bytes of the PC container at lOffset; fewer at its end.
size_t ReadPcData(uint64 lOffset, void *pBuffer, uint32 lSize)
{
    if (s_pPcFile) {
        if (SDL_SeekIO(s_pPcFile, static_cast<Sint64>(lOffset), SDL_IO_SEEK_SET) < 0)
            return 0;
        return SDL_ReadIO(s_pPcFile, pBuffer, lSize);
    }
    if (!s_szSysPcFile[0])
        return 0;
    if (ReadPs2At(s_szSysPcFile, lOffset, pBuffer, lSize))
        return lSize;
    // A read past the end of the file fails as a whole: take what is there,
    // one stream block at a time.
    size_t lRead = 0;
    while (lRead < lSize) {
        uint32 lPiece = lSize - static_cast<uint32>(lRead);
        if (lPiece > STREAM_BLOCK_SIZE)
            lPiece = STREAM_BLOCK_SIZE;
        if (!ReadPs2At(s_szSysPcFile, lOffset + lRead, static_cast<uint8 *>(pBuffer) + lRead, lPiece))
            break;
        lRead += lPiece;
    }
    return lRead;
}

// Index entry: +0x00 id, +0x08 data offset, +0x10 data size, +0x18 format
// record offset, +0x20 format record size, +0x24 sort key, +0x28 name length,
// +0x30 name offset, +0x38 LIP flag, +0x3c LIP spacing (in bytes / 0x400),
// +0x40 line of a two-line pair. A format record is codec, total samples
// (all channels), channels, rate, bits, then codec words.
bool ReadIndex(FReadAt pfnRead, void *pContext, SStreamIndex *pIndex)
{
    uint8 aHeader[STREAM_HEADER_SIZE];
    if (!pfnRead(pContext, 0, aHeader, sizeof(aHeader)) || SDL_memcmp(aHeader, "IOISNDSTREAM", 12) != 0)
        return false;
    const uint32 lIndexOffset = PortReadU32LE(aHeader + STREAM_INDEX_OFFSET);
    const uint32 lCount = PortReadU32LE(aHeader + STREAM_ENTRY_COUNT);
    if (!lCount || lCount > STREAM_MAX_ENTRIES)
        return false;
    uint8 *pTable = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lCount) * STREAM_ENTRY_SIZE));
    if (!pTable)
        return false;
    bool bOk = pfnRead(pContext, lIndexOffset, pTable, lCount * STREAM_ENTRY_SIZE);
    uint64 lMetaStart = lIndexOffset;
    size_t lNameBytes = 0;
    for (uint32 i = 0; bOk && i != lCount; i++) {
        const uint8 *pEntry = pTable + i * STREAM_ENTRY_SIZE;
        const uint64 lFormat = ReadU64(pEntry + 0x18);
        const uint64 lName = ReadU64(pEntry + 0x30);
        const uint64 lNameLength = ReadU64(pEntry + 0x28);
        if (lFormat < lMetaStart)
            lMetaStart = lFormat;
        if (lName < lMetaStart)
            lMetaStart = lName;
        if (lNameLength > 1024)
            bOk = false;
        lNameBytes += static_cast<size_t>(lNameLength) + 1;
    }
    if (lIndexOffset - lMetaStart > STREAM_MAX_METADATA)
        bOk = false;
    const uint32 lMetaSize = static_cast<uint32>(lIndexOffset - lMetaStart);
    uint8 *pMeta = bOk ? static_cast<uint8 *>(SDL_malloc(lMetaSize ? lMetaSize : 1)) : 0;
    bOk = pMeta && pfnRead(pContext, lMetaStart, pMeta, lMetaSize);
    if (bOk) {
        pIndex->pEntries = static_cast<SPcStreamEntry *>(SDL_calloc(lCount, sizeof(SPcStreamEntry)));
        pIndex->pNames = static_cast<char *>(SDL_malloc(lNameBytes));
        pIndex->ppSorted = static_cast<SPcStreamEntry **>(SDL_malloc(lCount * sizeof(SPcStreamEntry *)));
        bOk = pIndex->pEntries && pIndex->pNames && pIndex->ppSorted;
    }
    char *pNameOut = pIndex->pNames;
    for (uint32 i = 0; bOk && i != lCount; i++) {
        const uint8 *pEntry = pTable + i * STREAM_ENTRY_SIZE;
        SPcStreamEntry &Entry = pIndex->pEntries[i];
        const uint64 lFormat = ReadU64(pEntry + 0x18) - lMetaStart;
        const uint32 lFormatSize = PortReadU32LE(pEntry + 0x20);
        const uint64 lName = ReadU64(pEntry + 0x30) - lMetaStart;
        const uint32 lNameLength = static_cast<uint32>(ReadU64(pEntry + 0x28));
        Entry.lOffset = ReadU64(pEntry + 0x08);
        Entry.lSize = ReadU64(pEntry + 0x10);
        Entry.bLip = PortReadU32LE(pEntry + 0x38) == STREAM_LIP_FLAG;
        Entry.lLipSpacing = PortReadU32LE(pEntry + 0x3c) / 4;
        if (lName + lNameLength <= lMetaSize)
            SDL_memcpy(pNameOut, pMeta + lName, lNameLength);
        else
            SDL_memset(pNameOut, 0, lNameLength);
        pNameOut[lNameLength] = 0;
        Entry.pszName = pNameOut;
        pNameOut += lNameLength + 1;
        if (lFormatSize >= 5 * 4 && lFormat + lFormatSize <= lMetaSize) {
            const uint8 *pRecord = pMeta + lFormat;
            Entry.lCodec = PortReadU32LE(pRecord);
            Entry.lChannels = PortReadU32LE(pRecord + 8);
            Entry.lRate = PortReadU32LE(pRecord + 12);
            Entry.lFrames = Entry.lChannels ? PortReadU32LE(pRecord + 4) / Entry.lChannels : 0;
        }
        pIndex->ppSorted[i] = &Entry;
    }
    SDL_free(pTable);
    SDL_free(pMeta);
    if (!bOk) {
        FreeIndex(pIndex);
        return false;
    }
    pIndex->lCount = lCount;
    return true;
}

int SDLCALL CompareByOffset(const void *pA, const void *pB)
{
    const SPcStreamEntry *pEntryA = *static_cast<SPcStreamEntry *const *>(pA);
    const SPcStreamEntry *pEntryB = *static_cast<SPcStreamEntry *const *>(pB);
    if (pEntryA->lOffset != pEntryB->lOffset)
        return pEntryA->lOffset < pEntryB->lOffset ? -1 : 1;
    return 0;
}

int SDLCALL CompareByName(const void *pA, const void *pB)
{
    return SDL_strcasecmp((*static_cast<SPcStreamEntry *const *>(pA))->pszName,
        (*static_cast<SPcStreamEntry *const *>(pB))->pszName);
}

const SPcStreamEntry *FindPcByName(const char *pszName)
{
    uint32 lLow = 0;
    uint32 lHigh = s_PcIndex.lCount;
    while (lLow < lHigh) {
        const uint32 lMiddle = (lLow + lHigh) / 2;
        const int iOrder = SDL_strcasecmp(s_PcIndex.ppSorted[lMiddle]->pszName, pszName);
        if (iOrder == 0)
            return s_PcIndex.ppSorted[lMiddle];
        if (iOrder < 0)
            lLow = lMiddle + 1;
        else
            lHigh = lMiddle;
    }
    return 0;
}

bool HasWavSuffix(const char *pszName)
{
    return SDL_strlen(pszName) > 4 && PortEndsWithNoCase(pszName, ".wav");
}

// Whether this build can decode the PC entry. Composite (codec 17) entries
// never reach here: only names that end in ".wav" are looked up, and those are
// single lines.
bool IsPlayable(const SPcStreamEntry *pEntry)
{
    if (!pEntry->lFrames || !pEntry->lSize || pEntry->lChannels == 0 || pEntry->lChannels > 2 ||
        pEntry->lRate < 1000 || pEntry->lRate > MAX_STREAM_RATE)
        return false;
    switch (pEntry->lCodec) {
    case PC_STREAM_CODEC_PCM16:
        return true;
    case PC_STREAM_CODEC_IMA_ADPCM:
        return pEntry->lChannels == 1;
    case PC_STREAM_CODEC_VORBIS:
#if defined(OPENBLOOD_HAVE_FFMPEG)
        return true;
#else
        return false;
#endif
    default:
        return false;
    }
}

bool FindPcStreamFile(char *pszPath, size_t lPathSize)
{
    return PcInstallFind(SettingsPcInstall(), "pc_eng.str", pszPath, lPathSize);
}

} // namespace

struct SPcStreamReader {
    const SPcStreamEntry *pEntry;
    uint32 lFramesOut;
    bool bEnd;
    // PCM and IMA ADPCM: the file is read in raw chunks, LIP blocks included.
    uint8 *pRaw;
    uint32 lRawPos;
    uint32 lRawCount;
    uint64 lRawOffset;
    uint64 lAudioLeft;
    uint32 lBlockIndex;
    int16 aCarry[CARRY_FRAMES * 2];
    uint32 lCarryPos;
    uint32 lCarryFrames;
#if defined(OPENBLOOD_HAVE_FFMPEG)
    AVFormatContext *pFormat;
    AVIOContext *pIo;
    AVCodecContext *pCodec;
    AVPacket *pPacket;
    AVFrame *pFrame;
    int32 iStream;
    uint64 lIoPos;
    bool bFlushed;
#endif
};

namespace {

// One Microsoft IMA ADPCM mono block (pcdata/pcsound.cpp, which the banked PC
// waves share).
uint32 DecodeImaBlock(const uint8 *pBlock, uint32 lBytes, int16 *pOut)
{
    return PcSoundDecodeImaBlock(pBlock, lBytes, 1, pOut);
}

// The index says where the LIP blocks are: the first block of the entry, then
// one after every lLipSpacing audio blocks. The entry's size counts only the
// audio blocks, so the reader walks past the LIP blocks it skips.
bool IsLipBlock(const SPcStreamEntry *pEntry, uint32 lBlockIndex)
{
    if (!pEntry->bLip)
        return false;
    if (lBlockIndex == 0)
        return true;
    return pEntry->lLipSpacing && lBlockIndex % (pEntry->lLipSpacing + 1) == 0;
}

// The next block of audio bytes (at most 0x1000), or false at the end.
bool NextAudioBlock(SPcStreamReader *pReader, const uint8 **ppBlock, uint32 *plBytes)
{
    while (pReader->lAudioLeft) {
        if (pReader->lRawPos >= pReader->lRawCount) {
            const uint32 lChunk = RAW_CHUNK_BLOCKS * STREAM_BLOCK_SIZE;
            const size_t lRead = ReadPcData(pReader->pEntry->lOffset + pReader->lRawOffset, pReader->pRaw, lChunk);
            if (!lRead)
                return false;
            pReader->lRawOffset += lRead;
            pReader->lRawPos = 0;
            pReader->lRawCount = static_cast<uint32>(lRead);
        }
        const uint8 *pBlock = pReader->pRaw + pReader->lRawPos;
        uint32 lAvailable = pReader->lRawCount - pReader->lRawPos;
        if (lAvailable > STREAM_BLOCK_SIZE)
            lAvailable = STREAM_BLOCK_SIZE;
        pReader->lRawPos += lAvailable;
        if (IsLipBlock(pReader->pEntry, pReader->lBlockIndex++))
            continue;
        uint32 lBytes = lAvailable;
        if (lBytes > pReader->lAudioLeft)
            lBytes = static_cast<uint32>(pReader->lAudioLeft);
        pReader->lAudioLeft -= lBytes;
        *ppBlock = pBlock;
        *plBytes = lBytes;
        return true;
    }
    return false;
}

bool FillCarryFromBlocks(SPcStreamReader *pReader)
{
    const uint8 *pBlock;
    uint32 lBytes;
    if (!NextAudioBlock(pReader, &pBlock, &lBytes))
        return false;
    const SPcStreamEntry *pEntry = pReader->pEntry;
    uint32 lFrames = 0;
    if (pEntry->lCodec == PC_STREAM_CODEC_IMA_ADPCM) {
        // A 0x1000-byte block holds four IMA blocks; the last one of the
        // entry may be short.
        for (uint32 lPos = 0; lPos < lBytes; lPos += IMA_BLOCK_SIZE) {
            uint32 lImaBytes = lBytes - lPos;
            if (lImaBytes > IMA_BLOCK_SIZE)
                lImaBytes = IMA_BLOCK_SIZE;
            lFrames += DecodeImaBlock(pBlock + lPos, lImaBytes, pReader->aCarry + lFrames);
        }
    } else {
        lFrames = lBytes / (2 * pEntry->lChannels);
        SDL_memcpy(pReader->aCarry, pBlock, static_cast<size_t>(lFrames) * pEntry->lChannels * sizeof(int16));
    }
    pReader->lCarryPos = 0;
    pReader->lCarryFrames = lFrames;
    return true;
}

#if defined(OPENBLOOD_HAVE_FFMPEG)
// The Vorbis demuxer reads the entry's byte range of pc_eng.str.
int VorbisRead(void *pOpaque, uint8_t *pBuffer, int iSize)
{
    SPcStreamReader *pReader = static_cast<SPcStreamReader *>(pOpaque);
    const uint64 lLeft = pReader->pEntry->lSize - pReader->lIoPos;
    if (!lLeft || iSize <= 0)
        return AVERROR_EOF;
    uint32 lWanted = static_cast<uint32>(iSize);
    if (lWanted > lLeft)
        lWanted = static_cast<uint32>(lLeft);
    const size_t lRead = ReadPcData(pReader->pEntry->lOffset + pReader->lIoPos, pBuffer, lWanted);
    if (!lRead)
        return AVERROR_EOF;
    pReader->lIoPos += lRead;
    return static_cast<int>(lRead);
}

// SDL's seek origins have the stdio values FFmpeg passes.
int64_t VorbisSeek(void *pOpaque, int64_t lOffset, int iWhence)
{
    SPcStreamReader *pReader = static_cast<SPcStreamReader *>(pOpaque);
    const int64_t lSize = static_cast<int64_t>(pReader->pEntry->lSize);
    if (iWhence & AVSEEK_SIZE)
        return lSize;
    iWhence &= ~AVSEEK_FORCE;
    int64_t lTarget;
    if (iWhence == SDL_IO_SEEK_SET)
        lTarget = lOffset;
    else if (iWhence == SDL_IO_SEEK_CUR)
        lTarget = static_cast<int64_t>(pReader->lIoPos) + lOffset;
    else if (iWhence == SDL_IO_SEEK_END)
        lTarget = lSize + lOffset;
    else
        return -1;
    if (lTarget < 0 || lTarget > lSize)
        return -1;
    pReader->lIoPos = static_cast<uint64>(lTarget);
    return lTarget;
}

bool OpenVorbis(SPcStreamReader *pReader)
{
    pReader->iStream = -1;
    pReader->pFormat = avformat_alloc_context();
    uint8 *pIoBuffer = static_cast<uint8 *>(av_malloc(VORBIS_IO_BUFFER));
    if (!pReader->pFormat || !pIoBuffer) {
        av_free(pIoBuffer);
        return false;
    }
    pReader->pIo = avio_alloc_context(pIoBuffer, VORBIS_IO_BUFFER, 0, pReader, VorbisRead, 0, VorbisSeek);
    if (!pReader->pIo) {
        av_free(pIoBuffer);
        return false;
    }
    pReader->pFormat->pb = pReader->pIo;
    if (avformat_open_input(&pReader->pFormat, 0, av_find_input_format("ogg"), 0) < 0)
        return false;
    if (avformat_find_stream_info(pReader->pFormat, 0) < 0)
        return false;
    pReader->iStream = av_find_best_stream(pReader->pFormat, AVMEDIA_TYPE_AUDIO, -1, -1, 0, 0);
    if (pReader->iStream < 0)
        return false;
    const AVCodecParameters *pParameters = pReader->pFormat->streams[pReader->iStream]->codecpar;
    const AVCodec *pDecoder = avcodec_find_decoder(pParameters->codec_id);
    if (!pDecoder)
        return false;
    pReader->pCodec = avcodec_alloc_context3(pDecoder);
    if (!pReader->pCodec || avcodec_parameters_to_context(pReader->pCodec, pParameters) < 0 ||
        avcodec_open2(pReader->pCodec, pDecoder, 0) < 0)
        return false;
    pReader->pPacket = av_packet_alloc();
    pReader->pFrame = av_frame_alloc();
    return pReader->pPacket && pReader->pFrame;
}

void CloseVorbis(SPcStreamReader *pReader)
{
    av_frame_free(&pReader->pFrame);
    av_packet_free(&pReader->pPacket);
    avcodec_free_context(&pReader->pCodec);
    if (pReader->pFormat)
        avformat_close_input(&pReader->pFormat);
    if (pReader->pIo) {
        av_freep(&pReader->pIo->buffer);
        avio_context_free(&pReader->pIo);
    }
}

int16 FloatToS16(float fSample)
{
    if (!(fSample > -1.0f))
        return -32768;
    if (fSample >= 1.0f)
        return 32767;
    return static_cast<int16>(fSample * 32767.0f);
}

// Copies one decoded frame into the carry buffer as interleaved S16. A
// channel the entry has and the stream lacks repeats the stream's last one.
void CarryVorbisFrame(SPcStreamReader *pReader, const AVFrame *pFrame)
{
    const uint32 lChannels = pReader->pEntry->lChannels;
    const int32 iSourceChannels = pFrame->ch_layout.nb_channels;
    uint32 lFrames = pFrame->nb_samples > 0 ? static_cast<uint32>(pFrame->nb_samples) : 0;
    if (lFrames > CARRY_FRAMES)
        lFrames = CARRY_FRAMES;
    if (iSourceChannels <= 0)
        lFrames = 0;
    for (uint32 c = 0; c != lChannels; c++) {
        const int32 iSource = static_cast<int32>(c) < iSourceChannels ? static_cast<int32>(c) : iSourceChannels - 1;
        int16 *pOut = pReader->aCarry + c;
        for (uint32 i = 0; i != lFrames; i++) {
            int16 wSample = 0;
            switch (pFrame->format) {
            case AV_SAMPLE_FMT_FLTP:
                wSample = FloatToS16(reinterpret_cast<const float *>(pFrame->extended_data[iSource])[i]);
                break;
            case AV_SAMPLE_FMT_FLT:
                wSample = FloatToS16(reinterpret_cast<const float *>(pFrame->extended_data[0])[i * iSourceChannels + iSource]);
                break;
            case AV_SAMPLE_FMT_S16P:
                wSample = reinterpret_cast<const int16 *>(pFrame->extended_data[iSource])[i];
                break;
            case AV_SAMPLE_FMT_S16:
                wSample = reinterpret_cast<const int16 *>(pFrame->extended_data[0])[i * iSourceChannels + iSource];
                break;
            default:
                break;
            }
            pOut[i * lChannels] = wSample;
        }
    }
    pReader->lCarryPos = 0;
    pReader->lCarryFrames = lFrames;
}

bool FillCarryFromVorbis(SPcStreamReader *pReader)
{
    for (;;) {
        const int iReceived = avcodec_receive_frame(pReader->pCodec, pReader->pFrame);
        if (iReceived == 0) {
            CarryVorbisFrame(pReader, pReader->pFrame);
            av_frame_unref(pReader->pFrame);
            return true;
        }
        if (iReceived != AVERROR(EAGAIN) || pReader->bFlushed)
            return false;
        const int iRead = av_read_frame(pReader->pFormat, pReader->pPacket);
        if (iRead < 0) {
            // Drain the decoder's last frames.
            pReader->bFlushed = true;
            avcodec_send_packet(pReader->pCodec, 0);
            continue;
        }
        if (pReader->pPacket->stream_index == pReader->iStream)
            avcodec_send_packet(pReader->pCodec, pReader->pPacket);
        av_packet_unref(pReader->pPacket);
    }
}
#endif

bool FillCarry(SPcStreamReader *pReader)
{
#if defined(OPENBLOOD_HAVE_FFMPEG)
    if (pReader->pEntry->lCodec == PC_STREAM_CODEC_VORBIS)
        return FillCarryFromVorbis(pReader);
#endif
    return FillCarryFromBlocks(pReader);
}

// The first entry of an offset-sorted index at or after lOffset.
uint32 LowerBoundByOffset(const SStreamIndex &Index, uint64 lOffset)
{
    uint32 lLow = 0;
    uint32 lHigh = Index.lCount;
    while (lLow < lHigh) {
        const uint32 lMiddle = (lLow + lHigh) / 2;
        if (Index.ppSorted[lMiddle]->lOffset < lOffset)
            lLow = lMiddle + 1;
        else
            lHigh = lMiddle;
    }
    return lLow;
}

// Whether the engine's stream file name is the PC's ("pc_Eng.str", maybe with
// a device or directory in front).
bool IsPcStreamName(const char *pszStreamFile)
{
    const char *pszBase = PortBaseName(pszStreamFile);
    return SDL_strncasecmp(pszBase, "pc_eng.str", 10) == 0 && (pszBase[10] == 0 || pszBase[10] == ';');
}

// The engine's stream file is the PC container: the scene data is the PC's,
// and every streamed wave header names a PC entry by its offset. The file is
// read on the host when the PC install has it (one handle, 64-bit offsets),
// otherwise through g_pSysFile under the engine's name.
bool InstallNative(const char *pszStreamFile, const uint8 *pHeader)
{
    s_bNative = true;
    char szPcFile[SETTINGS_PATH_MAX + 32];
    if (SettingsPcInstall()[0] && FindPcStreamFile(szPcFile, sizeof(szPcFile))) {
        s_pPcFile = SDL_IOFromFile(szPcFile, "rb");
        uint8 aHostHeader[STREAM_HEADER_SIZE];
        if (s_pPcFile && (!ReadHostAt(s_pPcFile, 0, aHostHeader, sizeof(aHostHeader)) || SDL_memcmp(aHostHeader, pHeader, STREAM_HEADER_SIZE) != 0)) {
            // Not the file the engine reads.
            SDL_CloseIO(s_pPcFile);
            s_pPcFile = 0;
        }
    }
    if (!s_pPcFile)
        SDL_strlcpy(s_szSysPcFile, pszStreamFile, sizeof(s_szSysPcFile));
    const bool bRead = s_pPcFile ? ReadIndex(ReadHostAt, s_pPcFile, &s_PcIndex)
                                 : ReadIndex(ReadPs2At, s_szSysPcFile, &s_PcIndex);
    if (!bRead) {
        SDL_Log("pc audio: cannot read the stream index of %s", pszStreamFile);
        PcStreamsShutdown();
        return false;
    }
    SDL_qsort(s_PcIndex.ppSorted, s_PcIndex.lCount, sizeof(SPcStreamEntry *), CompareByOffset);
    uint32 lPlayable = 0;
    for (uint32 i = 0; i != s_PcIndex.lCount; i++) {
        if (IsPlayable(&s_PcIndex.pEntries[i]))
            lPlayable++;
    }
    SDL_Log("pc audio: %s is the PC stream container (%s), %u entries, %u playable by this build", pszStreamFile,
        s_pPcFile ? "read on the host" : "read through the file system", s_PcIndex.lCount, lPlayable);
    return true;
}

} // namespace

bool PcStreamsInstall(const char *pszStreamFile)
{
    if (!pszStreamFile || !pszStreamFile[0])
        return false;
    // The indexes cover the whole disc, so one read serves every scene.
    if (s_bInstallTried && SDL_strcmp(s_szInstalledFor, pszStreamFile) == 0)
        return PcStreamsActive();
    PcStreamsShutdown();
    s_bInstallTried = true;
    SDL_strlcpy(s_szInstalledFor, pszStreamFile, sizeof(s_szInstalledFor));
    // Which container the engine installed decides the mode, not a setting:
    // the PS2 SND names PS2_Eng.str, the PC SND pc_Eng.str.
    uint8 aHeader[STREAM_HEADER_SIZE];
    bool bHeader = ReadPs2At(const_cast<char *>(pszStreamFile), 0, aHeader, sizeof(aHeader)) &&
        SDL_memcmp(aHeader, "IOISNDSTREAM", 12) == 0;
    if (!bHeader && SettingsPcInstall()[0] && IsPcStreamName(pszStreamFile)) {
        // The file system does not serve the PC stream file the PC SND names,
        // but the PC install has it.
        char szPcFile[SETTINGS_PATH_MAX + 32];
        SDL_IOStream *pFile = FindPcStreamFile(szPcFile, sizeof(szPcFile)) ? SDL_IOFromFile(szPcFile, "rb") : 0;
        bHeader = pFile && ReadHostAt(pFile, 0, aHeader, sizeof(aHeader)) && SDL_memcmp(aHeader, "IOISNDSTREAM", 12) == 0;
        if (pFile)
            SDL_CloseIO(pFile);
    }
    if (bHeader && PortReadU32LE(aHeader + STREAM_PLATFORM) == STREAM_PLATFORM_PC)
        return InstallNative(pszStreamFile, aHeader);
    if (!Settings().bPcAudio || !SettingsPcInstall()[0])
        return false;
    const char *pszPs2StreamFile = pszStreamFile;
    char szPcFile[SETTINGS_PATH_MAX + 32];
    if (!FindPcStreamFile(szPcFile, sizeof(szPcFile))) {
        SDL_Log("pc audio: no pc_eng.str in %s, PS2 streams used", SettingsPcInstall());
        return false;
    }
    s_pPcFile = SDL_IOFromFile(szPcFile, "rb");
    if (!s_pPcFile || !ReadIndex(ReadHostAt, s_pPcFile, &s_PcIndex) ||
        !ReadIndex(ReadPs2At, const_cast<char *>(pszPs2StreamFile), &s_Ps2Index)) {
        SDL_Log("pc audio: cannot read the stream indexes of %s and %s, PS2 streams used", szPcFile,
            pszPs2StreamFile);
        PcStreamsShutdown();
        return false;
    }
    SDL_qsort(s_Ps2Index.ppSorted, s_Ps2Index.lCount, sizeof(SPcStreamEntry *), CompareByOffset);
    SDL_qsort(s_PcIndex.ppSorted, s_PcIndex.lCount, sizeof(SPcStreamEntry *), CompareByName);
    uint32 lLines = 0;
    uint32 lPaired = 0;
    for (uint32 i = 0; i != s_Ps2Index.lCount; i++) {
        if (!HasWavSuffix(s_Ps2Index.pEntries[i].pszName))
            continue;
        lLines++;
        const SPcStreamEntry *pPc = FindPcByName(s_Ps2Index.pEntries[i].pszName);
        if (pPc && IsPlayable(pPc))
            lPaired++;
    }
    SDL_Log("pc audio: %s, %u entries; %u of %u PS2 stream entries have a playable PC entry", szPcFile,
        s_PcIndex.lCount, lPaired, lLines);
    return true;
}

bool PcStreamsActive()
{
    if (!s_PcIndex.lCount)
        return false;
    return s_bNative || (s_pPcFile && s_Ps2Index.lCount);
}

bool PcStreamsNative()
{
    return s_bNative && s_PcIndex.lCount;
}

void PcStreamsShutdown()
{
    FreeIndex(&s_Ps2Index);
    FreeIndex(&s_PcIndex);
    if (s_pPcFile) {
        SDL_CloseIO(s_pPcFile);
        s_pPcFile = 0;
    }
    s_szSysPcFile[0] = 0;
    s_bNative = false;
    s_bInstallTried = false;
    s_szInstalledFor[0] = 0;
}

const SPcStreamEntry *PcStreamsFind(uint32 lOffset, uint32 lChannels, uint32 lRate, const char *pszName)
{
    if (!PcStreamsActive())
        return 0;
    if (s_bNative) {
        // A PC record names its entry by offset. Several entries share an
        // offset where a record has an alternative (a stereo track and its mono
        // version, a line and its radio copy, the two-line codec 17 entries):
        // the record's own name decides, then its format.
        const SPcStreamEntry *pBest = 0;
        for (uint32 i = LowerBoundByOffset(s_PcIndex, lOffset);
            i < s_PcIndex.lCount && s_PcIndex.ppSorted[i]->lOffset == lOffset; i++) {
            const SPcStreamEntry *pEntry = s_PcIndex.ppSorted[i];
            if (pszName && SDL_strcasecmp(pEntry->pszName, pszName) == 0)
                return IsPlayable(pEntry) ? pEntry : 0;
            if (!pBest && HasWavSuffix(pEntry->pszName) && pEntry->lChannels == lChannels && pEntry->lRate == lRate)
                pBest = pEntry;
        }
        return pBest && IsPlayable(pBest) ? pBest : 0;
    }
    // Of the lines at this offset, the one with the record's format; a line
    // with lip-sync data before its radio version, which is the same line
    // without it.
    const SPcStreamEntry *pBest = 0;
    for (uint32 i = LowerBoundByOffset(s_Ps2Index, lOffset);
        i < s_Ps2Index.lCount && s_Ps2Index.ppSorted[i]->lOffset == lOffset; i++) {
        const SPcStreamEntry *pPs2 = s_Ps2Index.ppSorted[i];
        if (!HasWavSuffix(pPs2->pszName) || pPs2->lChannels != lChannels || pPs2->lRate != lRate)
            continue;
        if (!pBest || (pPs2->bLip && !pBest->bLip))
            pBest = pPs2;
    }
    if (!pBest)
        return 0;
    const SPcStreamEntry *pPc = FindPcByName(pBest->pszName);
    return pPc && IsPlayable(pPc) ? pPc : 0;
}

bool PcStreamReadLipBlock(const SPcStreamEntry &entry, uint32 block, uint32 poses, void *out)
{
    if (!entry.bLip || !entry.lSize || (block && (!entry.lLipSpacing || block > (entry.lSize - 1) / STREAM_BLOCK_SIZE / entry.lLipSpacing)))
        return false;
    uint64 offset = entry.lOffset + static_cast<uint64>(block) * (static_cast<uint64>(entry.lLipSpacing) + 1) * STREAM_BLOCK_SIZE;
    uint8 data[STREAM_BLOCK_SIZE];
    if (offset < entry.lOffset || ReadPcData(offset, data, sizeof(data)) != sizeof(data))
        return false;
    uint32 pos = 0;
    if (!block) {
        if (SDL_memcmp(data, "LIP ", 4) != 0)
            return false;
        poses = PortReadU16LE(data + 8);
        const float period = PortReadF32LE(data + 10);
        if (!poses || poses > 255 || (SDL_isnan(period) || SDL_isinf(period)) || period < 0)
            return false;
        pos = 16;
    }
    for (uint32 i = 0; i < poses; ++i) {
        if (pos + 4 > sizeof(data))
            return false;
        uint32 keys = PortReadU16LE(data + pos + 2);
        pos += 4 + keys * 3;
        if (pos > sizeof(data))
            return false;
    }
    SDL_memcpy(out, data, sizeof(data));
    return true;
}

SPcStreamReader *PcStreamOpen(const SPcStreamEntry *pEntry)
{
    if (!pEntry || !PcStreamsActive() || !IsPlayable(pEntry))
        return 0;
    SPcStreamReader *pReader = static_cast<SPcStreamReader *>(SDL_calloc(1, sizeof(SPcStreamReader)));
    if (!pReader)
        return 0;
    pReader->pEntry = pEntry;
    pReader->lAudioLeft = pEntry->lSize;
#if defined(OPENBLOOD_HAVE_FFMPEG)
    if (pEntry->lCodec == PC_STREAM_CODEC_VORBIS) {
        if (!OpenVorbis(pReader)) {
            SDL_Log("pc audio: cannot open the Vorbis stream of %s", pEntry->pszName);
            PcStreamClose(pReader);
            return 0;
        }
        return pReader;
    }
#endif
    pReader->pRaw = static_cast<uint8 *>(SDL_malloc(RAW_CHUNK_BLOCKS * STREAM_BLOCK_SIZE));
    if (!pReader->pRaw) {
        PcStreamClose(pReader);
        return 0;
    }
    return pReader;
}

uint32 PcStreamRead(SPcStreamReader *pReader, int16 *pOut, uint32 lMaxFrames, bool *pbEnd)
{
    const uint32 lChannels = pReader->pEntry->lChannels;
    uint32 lWritten = 0;
    while (lWritten < lMaxFrames && !pReader->bEnd) {
        if (pReader->lCarryPos >= pReader->lCarryFrames) {
            if (!FillCarry(pReader)) {
                pReader->bEnd = true;
                break;
            }
            continue;
        }
        uint32 lFrames = pReader->lCarryFrames - pReader->lCarryPos;
        if (lFrames > lMaxFrames - lWritten)
            lFrames = lMaxFrames - lWritten;
        // The index's sample count is exact; the last IMA block and the
        // Vorbis decoder can pad beyond it.
        if (lFrames > pReader->pEntry->lFrames - pReader->lFramesOut)
            lFrames = pReader->pEntry->lFrames - pReader->lFramesOut;
        SDL_memcpy(pOut + static_cast<size_t>(lWritten) * lChannels,
            pReader->aCarry + static_cast<size_t>(pReader->lCarryPos) * lChannels,
            static_cast<size_t>(lFrames) * lChannels * sizeof(int16));
        pReader->lCarryPos += lFrames;
        pReader->lFramesOut += lFrames;
        lWritten += lFrames;
        if (pReader->lFramesOut >= pReader->pEntry->lFrames)
            pReader->bEnd = true;
    }
    *pbEnd = pReader->bEnd;
    return lWritten;
}

void PcStreamClose(SPcStreamReader *pReader)
{
    if (!pReader)
        return;
#if defined(OPENBLOOD_HAVE_FFMPEG)
    CloseVorbis(pReader);
#endif
    SDL_free(pReader->pRaw);
    SDL_free(pReader);
}
