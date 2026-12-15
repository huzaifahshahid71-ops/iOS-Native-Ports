// The PC release's scene sound: wave header records and banked waves
// (pcsound.h, docs/internals/formats/snd.md "PC version").
#include "engine/system/_sdl/pcdata/pcsound.h"
#include "engine/system/_sdl/portbytes.h"
#include <stdlib.h>
#include <string.h>

namespace {

enum {
    IMA_MAX_STEP_INDEX = 88,
    // The PC writes 0x400-byte blocks; a record with no block size gets it.
    IMA_DEFAULT_BLOCK = 0x400,
    // Longer than any source name on the PC (the longest is under 140).
    WAVE_NAME_MAX = 512,
    // Larger than any banked wave on either disc (the largest PC bank is 9 MB).
    BANKED_WAVE_MAX_BYTES = 64 * 1024 * 1024
};

const int32 s_aImaSteps[IMA_MAX_STEP_INDEX + 1] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97,
    107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796,
    876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871,
    5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623,
    27086, 29794, 32767
};
const int32 s_aImaIndexStep[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };

struct SImaChannel {
    int32 lPredictor;
    int32 lIndex;
};

int16 ImaStep(SImaChannel *pChannel, uint32 lCode)
{
    const int32 lStep = s_aImaSteps[pChannel->lIndex];
    int32 lDelta = lStep >> 3;
    if (lCode & 4)
        lDelta += lStep;
    if (lCode & 2)
        lDelta += lStep >> 1;
    if (lCode & 1)
        lDelta += lStep >> 2;
    pChannel->lPredictor += (lCode & 8) ? -lDelta : lDelta;
    if (pChannel->lPredictor > 32767)
        pChannel->lPredictor = 32767;
    else if (pChannel->lPredictor < -32768)
        pChannel->lPredictor = -32768;
    pChannel->lIndex += s_aImaIndexStep[lCode & 7];
    if (pChannel->lIndex < 0)
        pChannel->lIndex = 0;
    else if (pChannel->lIndex > IMA_MAX_STEP_INDEX)
        pChannel->lIndex = IMA_MAX_STEP_INDEX;
    return static_cast<int16>(pChannel->lPredictor);
}

} // namespace

bool PcSoundReadWaveHeader(const uint8 *pTable, size_t lTableSize, uint32 lOffset, SWaveHeaderFields *pFields)
{
    // The records at 52- and 60-byte strides (a stereo track and its mono
    // alternative) still have their first 0x30 bytes in the table.
    if (!pTable || static_cast<uint64>(lOffset) + 0x30 > lTableSize)
        return false;
    const uint8 *p = pTable + lOffset;
    pFields->lId = PortReadU32LE(p + 0x00);
    pFields->lEntry = PortReadU32LE(p + 0x04);
    pFields->wFormat = PortReadU16LE(p + 0x08);
    pFields->wDataInStreams = PortReadU16LE(p + 0x0a);
    pFields->lRate = PortReadU32LE(p + 0x0c);
    pFields->lBits = PortReadU32LE(p + 0x10);
    pFields->lPcmSize = PortReadU32LE(p + 0x14);
    pFields->lSize = PortReadU32LE(p + 0x18);
    pFields->lChannels = PortReadU32LE(p + 0x1c);
    pFields->lOffset = PortReadU32LE(p + 0x20);
    pFields->lSamples = PortReadU32LE(p + 0x24);
    pFields->lBlockAlign = PortReadU32LE(p + 0x28);
    pFields->lSamplesPerBlock = PortReadU32LE(p + 0x2c);
    return true;
}

const char *PcSoundWaveHeaderName(const uint8 *pTable, size_t lTableSize, uint32 lOffset)
{
    SWaveHeaderFields Fields;
    if (!PcSoundReadWaveHeader(pTable, lTableSize, lOffset, &Fields))
        return 0;
    // The table's 16-byte header comes first, and the name sits before its
    // record (a composite record's second name is still before both).
    const uint32 lName = Fields.lEntry;
    if (lName < 0x10 || lName >= lOffset)
        return 0;
    uint32 lLength = 0;
    while (lName + lLength < lOffset && pTable[lName + lLength] && lLength < WAVE_NAME_MAX) {
        const uint8 c = pTable[lName + lLength];
        if (c < 0x20 || c > 0x7e)
            return 0;
        lLength++;
    }
    if (!lLength || lName + lLength >= lOffset || pTable[lName + lLength])
        return 0;
    return reinterpret_cast<const char *>(pTable + lName);
}

uint32 PcSoundImaFramesPerBlock(uint32 lBlockBytes, uint32 lChannels)
{
    if (!lChannels || lBlockBytes < IMA_ADPCM_BLOCK_HEADER * lChannels)
        return 0;
    // The header's sample, then two samples per byte of each channel's data.
    return 1 + (lBlockBytes - IMA_ADPCM_BLOCK_HEADER * lChannels) * 2 / lChannels;
}

uint32 PcSoundDecodeImaBlock(const uint8 *pBlock, uint32 lBytes, uint32 lChannels, int16 *pOut)
{
    if (lChannels == 0 || lChannels > 2 || lBytes < IMA_ADPCM_BLOCK_HEADER * lChannels)
        return 0;
    SImaChannel aChannels[2];
    for (uint32 c = 0; c != lChannels; c++) {
        const uint8 *pHeader = pBlock + c * IMA_ADPCM_BLOCK_HEADER;
        aChannels[c].lPredictor = static_cast<int16>(PortReadU16LE(pHeader));
        aChannels[c].lIndex = pHeader[2] > IMA_MAX_STEP_INDEX ? IMA_MAX_STEP_INDEX : pHeader[2];
        pOut[c] = static_cast<int16>(aChannels[c].lPredictor);
    }
    uint32 lFrames = 1;
    const uint8 *pData = pBlock + IMA_ADPCM_BLOCK_HEADER * lChannels;
    const uint32 lDataBytes = lBytes - IMA_ADPCM_BLOCK_HEADER * lChannels;
    if (lChannels == 1) {
        // Two 4-bit codes per byte, low nibble first.
        for (uint32 i = 0; i != lDataBytes; i++) {
            pOut[lFrames++] = ImaStep(&aChannels[0], pData[i] & 0xf);
            pOut[lFrames++] = ImaStep(&aChannels[0], pData[i] >> 4);
        }
        return lFrames;
    }
    // Stereo: four bytes (eight samples) of the left channel, then four of the
    // right, and so on.
    for (uint32 lGroup = 0; lGroup + 8 <= lDataBytes; lGroup += 8) {
        for (uint32 c = 0; c != 2; c++) {
            const uint8 *pCodes = pData + lGroup + c * 4;
            for (uint32 i = 0; i != 8; i++) {
                const uint32 lCode = (i & 1) ? pCodes[i / 2] >> 4 : pCodes[i / 2] & 0xf;
                pOut[(lFrames + i) * 2 + c] = ImaStep(&aChannels[c], lCode);
            }
        }
        lFrames += 8;
    }
    return lFrames;
}

bool PcSoundDecodeBankedWave(const uint8 *pBank, size_t lBankSize, const SWaveHeaderFields &Fields, int16 **ppPcm,
    uint32 *plFrames)
{
    *ppPcm = 0;
    *plFrames = 0;
    const uint32 lChannels = Fields.lChannels;
    if (!pBank || lChannels == 0 || lChannels > 2 || !Fields.lSize || Fields.lSize > BANKED_WAVE_MAX_BYTES ||
        static_cast<uint64>(Fields.lOffset) + Fields.lSize > lBankSize)
        return false;
    const uint8 *pData = pBank + Fields.lOffset;
    uint32 lFrames = 0;
    int16 *pPcm = 0;
    if (Fields.wFormat == WAVE_FORMAT_TAG_IMA_ADPCM) {
        const uint32 lBlock = Fields.lBlockAlign ? Fields.lBlockAlign : static_cast<uint32>(IMA_DEFAULT_BLOCK);
        const uint32 lPerBlock = PcSoundImaFramesPerBlock(lBlock, lChannels);
        if (!lPerBlock || lBlock > Fields.lSize * 2 + IMA_DEFAULT_BLOCK)
            return false;
        const uint32 lBlocks = (Fields.lSize + lBlock - 1) / lBlock;
        const uint32 lCapacity = lBlocks * lPerBlock;
        pPcm = static_cast<int16 *>(malloc(static_cast<size_t>(lCapacity) * lChannels * sizeof(int16)));
        if (!pPcm)
            return false;
        for (uint32 b = 0; b != lBlocks; b++) {
            uint32 lBytes = Fields.lSize - b * lBlock;
            if (lBytes > lBlock)
                lBytes = lBlock;
            lFrames += PcSoundDecodeImaBlock(pData + b * lBlock, lBytes, lChannels, pPcm + static_cast<size_t>(lFrames) * lChannels);
        }
    } else if (Fields.wFormat == WAVE_FORMAT_TAG_PCM && Fields.lBits == 16) {
        lFrames = Fields.lSize / (2 * lChannels);
        pPcm = static_cast<int16 *>(malloc(static_cast<size_t>(lFrames ? lFrames : 1) * lChannels * sizeof(int16)));
        if (!pPcm)
            return false;
        // Little-endian S16 as the PC stores it.
        for (uint32 i = 0; i != lFrames * lChannels; i++)
            pPcm[i] = static_cast<int16>(PortReadU16LE(pData + i * 2));
    } else {
        return false;
    }
    // The last IMA block is padded past the wave's end.
    if (Fields.lSamples && Fields.lSamples < lFrames)
        lFrames = Fields.lSamples;
    if (!lFrames) {
        free(pPcm);
        return false;
    }
    *ppPcm = pPcm;
    *plFrames = lFrames;
    return true;
}
