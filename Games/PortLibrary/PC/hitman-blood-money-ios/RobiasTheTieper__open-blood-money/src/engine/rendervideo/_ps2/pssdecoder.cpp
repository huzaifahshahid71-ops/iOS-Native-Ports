#include "engine/rendervideo/_ps2/pssdecoder.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_ps2/ps2registers.h"
#include "engine/system/_ps2/uncached.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/system/debugbreak.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/crt.h"

enum {
    PSS_BUFFER_ALIGNMENT = 0x40,
    PSS_MUX_BUFFER_BYTES = 0x10000,
    PSS_DEMUX_BUFFER_BYTES = 0x30000,
    PSS_IPU_TRANSFER_BYTES = 0x1000,
    PSS_AUDIO_PACKET_PREFIX_BYTES = 4,
    MPEG_MACROBLOCK_EDGE = 16,
    MPEG_MACROBLOCK_PIXELS = MPEG_MACROBLOCK_EDGE * MPEG_MACROBLOCK_EDGE,
    MPEG_RGB32_MACROBLOCK_BYTES = MPEG_MACROBLOCK_PIXELS * sizeof(uint32)
};

extern "C" int sceGsSyncPath(int lMode, uint32 lTimeout);
typedef int32 (*ZPssMpegCallback)(sceMpeg *pMpeg, sceMpegCbDataStr *pStr, void *pData);
extern "C" int sceMpegInit();
extern "C" int sceMpegCreate(sceMpeg *pMpeg, void *pImage, int iSize);
extern "C" int sceMpegReset(sceMpeg *pMpeg);
extern "C" int sceMpegDelete(sceMpeg *pMpeg);
extern "C" int sceMpegAddCallback(sceMpeg *pMpeg, sceMpegCbType type, ZPssMpegCallback pfnCallback, void *pData);
extern "C" int sceMpegAddStrCallback(sceMpeg *pMpeg, int iStreamType, int iBufferSize, ZPssMpegCallback pfnCallback, void *pData);
extern "C" int sceMpegDemuxPss(sceMpeg *pMpeg, void *pData, int iSize);
extern "C" int sceMpegGetPicture(sceMpeg *pMpeg, void *pPicture, int iMbCount);

// 0x0023d4d8: ZPssDecoder::ZPssDecoder (80 bytes)
ZPssDecoder::ZPssDecoder() : m_pMuxBuffer(0), m_iMuxBufferSize(0) {
    m_bAbortMission = false;
    m_bLastFrame = false;
    m_pMpegBuff = 0;
    m_iMpegBuffSize = 0;
    m_pAudioBuff = 0;
    m_iBgDuration = 0;
    m_pDemuxBuff = 0;
    m_iDemuxBuffSize = 0;
}

// 0x0023d528: ZPssDecoder::~ZPssDecoder (100 bytes)
ZPssDecoder::~ZPssDecoder() {
    sceMpegReset(&m_Mpeg);
    sceMpegDelete(&m_Mpeg);
    FreeBuffers();
}

// 0x0023d58c: ZPssDecoder::AllocAligned (24 bytes)
void *ZPssDecoder::AllocAligned(int32 iSize, int32 iAlignment) {
    return m_Allocator.Alloc(iSize);
}

// 0x0023d5a4: ZPssDecoder::FreeAligned (24 bytes)
void ZPssDecoder::FreeAligned(void *p) {
    m_Allocator.Free(p);
}

// 0x0023d5bc: ZPssDecoder::AllocBuffers (360 bytes)
bool ZPssDecoder::AllocBuffers() {
    m_Allocator.Initialize(MpegBufferSize());
    m_pMpegBuff = static_cast<uint8 *>(AllocAligned(MpegBufferSize(), PSS_BUFFER_ALIGNMENT));
    m_iMpegBuffSize = MpegBufferSize();
    if (g_pSysInterface->m_pSoundDll) {
        m_pAudioBuff = static_cast<char *>(AllocAligned(g_pSysInterface->m_pSoundDll->MemStreamBufferSize(), PSS_BUFFER_ALIGNMENT));
        g_pSysInterface->m_pSoundDll->MemStreamCreate(m_pAudioBuff);
    }
    m_pDemuxBuff = static_cast<char *>(AllocAligned(PSS_DEMUX_BUFFER_BYTES, PSS_BUFFER_ALIGNMENT));
    m_iDemuxBuffSize = PSS_DEMUX_BUFFER_BYTES;
    m_pMuxBuffer = static_cast<char *>(AllocAligned(PSS_MUX_BUFFER_BYTES, PSS_BUFFER_ALIGNMENT));
    m_iMuxBufferSize = PSS_MUX_BUFFER_BYTES;
    m_pDemuxBuffPast = m_pDemuxBuff + DMA_QUAD_BYTES;
    m_pDemuxBuffFuture = m_pDemuxBuff + DMA_QUAD_BYTES;
    m_iMuxBufferReceive = 0;
    m_pDemuxBuffPresent = m_pDemuxBuff;
    m_iMuxBufferSend = 0;
    m_iMuxBufferReceiveSize = PSS_MUX_BUFFER_BYTES;
    m_iMuxBufferSendSize = 0;
}

// 0x0023d724: ZPssDecoder::FreeBuffers (156 bytes)
void ZPssDecoder::FreeBuffers() {
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->MemStreamDestroy();
    }
    FreeAligned(m_pMpegBuff);
    m_pMpegBuff = 0;
    FreeAligned(m_pDemuxBuff);
    m_pDemuxBuff = 0;
    if (m_pAudioBuff) {
        FreeAligned(m_pAudioBuff);
    }
    m_pAudioBuff = 0;
    FreeAligned(m_pMuxBuffer);
    m_pMuxBuffer = 0;
    m_iMpegBuffSize = 0;
    m_iDemuxBuffSize = 0;
    m_Allocator.Deinitialize();
}

// 0x0023d7c0: ZPssDecoder::GetVideoBufferSizeX (8 bytes)
uint32 ZPssDecoder::GetVideoBufferSizeX() {
    return m_Mpeg.width;
}

// 0x0023d7c8: ZPssDecoder::GetVideoBufferSizeY (8 bytes)
uint32 ZPssDecoder::GetVideoBufferSizeY() {
    return m_Mpeg.height;
}

// 0x0023d7d0: ZPssDecoder::GetVideoBufferByteSize (52 bytes)
uint32 ZPssDecoder::GetVideoBufferByteSize() {
    return (m_iMaxWidth / MPEG_MACROBLOCK_EDGE) * (m_iMaxHeight / MPEG_MACROBLOCK_EDGE) * MPEG_RGB32_MACROBLOCK_BYTES;
}

// 0x0023d804: ZPssDecoder::GetVideoBuffer (248 bytes)
bool ZPssDecoder::GetVideoBuffer(uint32 *pRGB32) {
    if (m_bLastFrame) {
        memset(pRGB32, 0, GetVideoBufferByteSize());
        m_bLastFrame = false;
        return true;
    }
    if (m_bAbortMission) {
        return false;
    }
    WriteTimerMode(0x83);
    WriteTimerCount(0);
    if (sceMpegGetPicture(&m_Mpeg, pRGB32, (m_iMaxWidth / MPEG_MACROBLOCK_EDGE) * (m_iMaxHeight / MPEG_MACROBLOCK_EDGE)) < 0) {
        return false;
    }
    if (m_Mpeg.frameCount == 0) {
        m_iBgDuration = static_cast<int32>(static_cast<float>(m_Mpeg.width) * static_cast<float>(m_Mpeg.height) * 0.000151f);
    }
    return true;
}

// 0x0023d8fc: ZPssDecoder::Init (332 bytes)
void ZPssDecoder::Init(int16 iVideoMode, int (*pfnFileRead)(void *pBuffer, int iSize, int iBlocking)) {
    if (iVideoMode == 1) {
        m_iMaxWidth = 512;
        m_iMaxHeight = 480;
    } else {
        m_iMaxWidth = 512;
        m_iMaxHeight = 448;
    }
    m_iVideoMode = iVideoMode;
    AllocBuffers();
    m_pfnFileRead = pfnFileRead;
    sceMpegInit();
    sceMpegCreate(&m_Mpeg, m_pMpegBuff, m_iMpegBuffSize);
    sceMpegAddStrCallback(&m_Mpeg, 0, 0, _VideoCallback, this);
    sceMpegAddStrCallback(&m_Mpeg, 4, 0, _DataCallback, this);
    sceMpegAddCallback(&m_Mpeg, sceMpegCbNodata, _NoDataCallback, this);
    sceMpegAddCallback(&m_Mpeg, sceMpegCbBackground, _BackgroundCallback, this);
    sceMpegAddCallback(&m_Mpeg, sceMpegCbError, _ErrorCallback, this);
    sceMpegAddStrCallback(&m_Mpeg, 2, 0, _AudioCallback, this);
    ClearBackground(0);
    m_iMuxBuffFullness = 0;
    while (FillBuff(1)) {
    }
}

// 0x0023da48: ZPssDecoder::ClearBackground (88 bytes)
void ZPssDecoder::ClearBackground(uint32 val) {
    static uint32 backTile[MPEG_MACROBLOCK_PIXELS];
    int32 i;
    uint32 *pBackTile = reinterpret_cast<uint32 *>((reinterpret_cast<uint32>(backTile) & Z_EE_PHYSICAL_MASK) | Z_EE_UNCACHED_BASE);
    for (i = MPEG_MACROBLOCK_PIXELS - 1; i >= 0; --i) {
        *pBackTile++ = val;
    }
    sceGsSyncPath(0, 0);
}

// 0x0023daa0: ZPssDecoder::_VideoCallback (24 bytes)
int32 ZPssDecoder::_VideoCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data) {
    return static_cast<ZPssDecoder *>(data)->VideoCallback(cbstr);
}

// 0x0023dab8: ZPssDecoder::_DataCallback (24 bytes)
int32 ZPssDecoder::_DataCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data) {
    return static_cast<ZPssDecoder *>(data)->DataCallback(cbstr);
}

// 0x0023dad0: ZPssDecoder::_AudioCallback (24 bytes)
int32 ZPssDecoder::_AudioCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data) {
    return static_cast<ZPssDecoder *>(data)->AudioCallback(cbstr);
}

// 0x0023dae8: ZPssDecoder::_NoDataCallback (24 bytes)
int32 ZPssDecoder::_NoDataCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data) {
    return static_cast<ZPssDecoder *>(data)->NoDataCallback(cbstr);
}

// 0x0023db00: ZPssDecoder::_BackgroundCallback (24 bytes)
int32 ZPssDecoder::_BackgroundCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data) {
    return static_cast<ZPssDecoder *>(data)->BackgroundCallback(cbstr);
}

// 0x0023db18: ZPssDecoder::_ErrorCallback (24 bytes)
int32 ZPssDecoder::_ErrorCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data) {
    return static_cast<ZPssDecoder *>(data)->ErrorCallback(cbstr);
}

// 0x0023db30: ZPssDecoder::VideoCallback (280 bytes)
int32 ZPssDecoder::VideoCallback(sceMpegCbDataStr *cbstr) {
    int availableBytes = m_pDemuxBuffPresent - m_pDemuxBuffPast;
    if (availableBytes < 0) {
        availableBytes += m_iDemuxBuffSize;
    }
    if (availableBytes == 0) {
        if (m_pDemuxBuffPresent == m_pDemuxBuffFuture) {
            availableBytes = m_iDemuxBuffSize;
        }
    }
    if (availableBytes < cbstr->len) {
        return 0;
    }
    int wrapBytes = m_pDemuxBuffPast - m_pDemuxBuff + cbstr->len - m_iDemuxBuffSize;
    if (wrapBytes > 0) {
        memcpy(reinterpret_cast<void *>(ZUncachedAddress(reinterpret_cast<uint32>(m_pDemuxBuffPast))), cbstr->data, cbstr->len - wrapBytes);
        memcpy(reinterpret_cast<void *>(ZUncachedAddress(reinterpret_cast<uint32>(m_pDemuxBuff))), cbstr->data + (cbstr->len - wrapBytes), wrapBytes);
        m_pDemuxBuffPast = m_pDemuxBuff + wrapBytes;
    } else {
        memcpy(reinterpret_cast<void *>(ZUncachedAddress(reinterpret_cast<uint32>(m_pDemuxBuffPast))), cbstr->data, cbstr->len);
        m_pDemuxBuffPast += cbstr->len;
    }
    return 1;
}

// 0x0023dc48: ZPssDecoder::DataCallback (8 bytes)
int32 ZPssDecoder::DataCallback(sceMpegCbDataStr *cbstr) {
}

// 0x0023dc50: ZPssDecoder::AudioCallback (76 bytes)
int32 ZPssDecoder::AudioCallback(sceMpegCbDataStr *cbstr) {
    ZDllSound *pSoundDll = g_pSysInterface->m_pSoundDll;
    if (pSoundDll != 0) {
        return pSoundDll->MemStreamPushData(reinterpret_cast<char *>(cbstr->data) + PSS_AUDIO_PACKET_PREFIX_BYTES, cbstr->len - PSS_AUDIO_PACKET_PREFIX_BYTES);
    } else {
        return 1;
    }
}

// 0x0023dc9c: ZPssDecoder::NoDataCallback (268 bytes)
int32 ZPssDecoder::NoDataCallback(sceMpegCbDataStr *cbstr) {
    int transferBytes;
    int bufferedBytes;

    m_pDemuxBuffPresent = m_pDemuxBuffFuture;
    bufferedBytes = m_pDemuxBuffPast - m_pDemuxBuffPresent;
    if (bufferedBytes < 0) {
        bufferedBytes += m_iDemuxBuffSize;
    }
    while (bufferedBytes < PSS_IPU_TRANSFER_BYTES) {
        if (FillBuff(1) == 0) {
            bufferedBytes += DMA_QUAD_BYTES - 1;
            m_bAbortMission = true;
            m_bLastFrame = true;
            break;
        }
        bufferedBytes = m_pDemuxBuffPast - m_pDemuxBuffFuture;
        if (bufferedBytes < 0) {
            bufferedBytes += m_iDemuxBuffSize;
        }
    }
    transferBytes = bufferedBytes & ~(DMA_QUAD_BYTES - 1);
    if (transferBytes > PSS_IPU_TRANSFER_BYTES) {
        transferBytes = PSS_IPU_TRANSFER_BYTES;
    }
    if (m_pDemuxBuffPresent + transferBytes > m_pDemuxBuff + m_iDemuxBuffSize) {
        transferBytes = m_pDemuxBuff + m_iDemuxBuffSize - m_pDemuxBuffPresent;
    }
    *reinterpret_cast<volatile uint32 *>(DMA_TO_IPU_QWC) = transferBytes / DMA_QUAD_BYTES;
    *reinterpret_cast<volatile uint32 *>(DMA_TO_IPU_MADR) = static_cast<uint32>(reinterpret_cast<uintptr>(m_pDemuxBuffPresent));
    *reinterpret_cast<volatile uint32 *>(DMA_TO_IPU_CHCR) = DMA_CHCR_FROM_MEMORY | DMA_CHCR_STR;
    m_pDemuxBuffFuture = m_pDemuxBuffPresent + transferBytes;
    if (m_pDemuxBuffFuture >= m_pDemuxBuff + m_iDemuxBuffSize) {
        m_pDemuxBuffFuture -= m_iDemuxBuffSize;
    }
    return 1;
}

// 0x0023dda8: ZPssDecoder::BackgroundCallback (108 bytes)
int32 ZPssDecoder::BackgroundCallback(sceMpegCbDataStr *cbstr) {
    int dueTime = ReadTimerCount() + m_iBgDuration;
    while (ReadTimerCount() < static_cast<uint32>(dueTime)) {
        FillBuff(0);
    }
    return 1;
}

// 0x0023de14: ZPssDecoder::ErrorCallback (20 bytes)
int32 ZPssDecoder::ErrorCallback(sceMpegCbDataStr *cbstr) {
    m_bAbortMission = true;
    m_bLastFrame = true;
    return 1;
}

// 0x0023de28: ZPssDecoder::FillBuff (156 bytes)
int32 ZPssDecoder::FillBuff(int blocking) {
    char *pReadCursor;
    int consumedBytes;
    if (m_iMuxBuffFullness != 0) {
        pReadCursor = m_pMuxBuffer - m_iMuxBuffFullness + PSS_MUX_BUFFER_BYTES;
    } else {
        do {
            m_iMuxBuffFullness = m_pfnFileRead(m_pMuxBuffer, PSS_MUX_BUFFER_BYTES, blocking);
            if (m_iMuxBuffFullness == 0 && blocking == 0) {
                return 0;
            }
        } while (m_iMuxBuffFullness == 0);
        pReadCursor = m_pMuxBuffer;
    }
    consumedBytes = sceMpegDemuxPss(&m_Mpeg, pReadCursor, m_iMuxBuffFullness);
    m_iMuxBuffFullness -= consumedBytes;
    return consumedBytes;
}

// 0x0023dec4: ZPssMemory::Alloc (296 bytes)
void *ZPssMemory::Alloc(uint32 iSize) {
    void *pMemory;
    SAllocInfo *pInfo;
    EAllocType eType;
    int32 iOffset;

    iSize += PSS_BUFFER_ALIGNMENT;
    pMemory = 0;
    iOffset = m_AnimAlloc.Alloc(iSize, true);
    if (iOffset != -1) {
        eType = RENDERPRIMACCESS_MEM;
        pMemory = g_pEngineData->GetAnimBuffer() + iOffset;
    }
    if (pMemory == 0) {
        if (g_pSysInterface->WindowFirst->GetDrawBase()->GetLargestFreeBlock() >= iSize) {
            eType = RENDERCPU_MEM;
            pMemory = g_pSysInterface->WindowFirst->GetDrawBase()->Alloc(iSize, 0, 0);
        }
        if (pMemory == 0) {
            eType = DEFAULT_MEM;
            pMemory = new char[iSize];
        }
    }
    // The header sits in the last 0xc bytes before the aligned block that the
    // caller receives.
    pInfo = reinterpret_cast<SAllocInfo *>((reinterpret_cast<uint32>(pMemory) + PSS_BUFFER_ALIGNMENT) & ~(PSS_BUFFER_ALIGNMENT - 1));
    pInfo--;
    if (reinterpret_cast<char *>(pInfo) < static_cast<char *>(pMemory)) {
        ZDebugBreak();
    }
    pInfo->eType = eType;
    pInfo->pAddress = pMemory;
    pInfo->iSize = iSize;
    return pInfo + 1;
}

// 0x0023dfec: ZPssMemory::Free (180 bytes)
void ZPssMemory::Free(void *p) {
    SAllocInfo *pInfo = static_cast<SAllocInfo *>(p) - 1;
    switch (pInfo->eType) {
    case RENDERCPU_MEM:
        g_pSysInterface->WindowFirst->GetDrawBase()->Free(pInfo->pAddress, pInfo->iSize);
        break;
    case RENDERPRIMACCESS_MEM:
        m_AnimAlloc.Free(static_cast<char *>(pInfo->pAddress) - static_cast<char *>(m_pTexMem), pInfo->iSize);
        break;
    case DEFAULT_MEM:
        operator delete(pInfo->pAddress);
        break;
    default:
        ZDebugBreak();
        break;
    }
}

// 0x0023e0a0: ZPssMemory::Initialize (440 bytes)
bool ZPssMemory::Initialize(int32 lNeeded) {
    uint32 iCurrentOffset;
    uint32 iAnimSpace;
    uint32 iBlockSize;
    SMovedAlloc *pMoved;

    lNeeded += PSS_BUFFER_ALIGNMENT;
    g_pSysInterface->WindowFirst->GetDrawBase()->Flush();
    iCurrentOffset = 0;
    iAnimSpace = g_pEngineData->m_lPackedAnimsLength;
    m_rtMovedAnimBlocks.Clear();
    if (iAnimSpace < lNeeded) {
        return true;
    }
    if (lNeeded != 0 && iAnimSpace != 0) {
        do {
            iBlockSize = g_pSysInterface->WindowFirst->GetDrawBase()->GetLargestFreeBlock();
            if (iBlockSize <= PSS_BUFFER_ALIGNMENT) {
                Deinitialize();
                return false;
            }
            if (iBlockSize + iCurrentOffset > iAnimSpace) {
                iBlockSize = iAnimSpace - iCurrentOffset;
            }
            if (iBlockSize > lNeeded + PSS_BUFFER_ALIGNMENT) {
                iBlockSize = lNeeded + PSS_BUFFER_ALIGNMENT;
            }
            pMoved = reinterpret_cast<SMovedAlloc *>(m_rtMovedAnimBlocks.Add(0));
            pMoved->iOffset = iCurrentOffset;
            pMoved->iSize = iBlockSize;
            pMoved->pTempAddress = g_pSysInterface->WindowFirst->GetDrawBase()->Alloc(iBlockSize, 0, 0);
            memcpy(pMoved->pTempAddress, g_pEngineData->GetAnimBuffer() + iCurrentOffset, iBlockSize);
            iCurrentOffset += iBlockSize;
        } while (iCurrentOffset < lNeeded && iCurrentOffset < iAnimSpace);
    }
    m_AnimAlloc.Reset(0, iCurrentOffset);
    // The original falls through this path without returning a value.
}

// 0x0023e258: ZPssMemory::Deinitialize (268 bytes)
void ZPssMemory::Deinitialize() {
    REF *pRef;
    RefRun RRun;
    SMovedAlloc *pMoved;

    if (&m_rtMovedAnimBlocks) {
        (&m_rtMovedAnimBlocks)->RunInitNxtRef(&RRun);
        pRef = (&m_rtMovedAnimBlocks)->RunNxtRefPtr(&RRun);
        while (pRef != 0) {
            // RunNxtRefPtr addresses the element's REF handle; the moved-block
            // record follows it.
            pMoved = reinterpret_cast<SMovedAlloc *>(pRef + 1);
            memcpy(g_pEngineData->GetAnimBuffer() + pMoved->iOffset, pMoved->pTempAddress, pMoved->iSize);
            g_pSysInterface->WindowFirst->GetDrawBase()->Free(pMoved->pTempAddress, pMoved->iSize);
            pRef = (&m_rtMovedAnimBlocks)->RunNxtRefPtr(&RRun);
        }
    }
    m_AnimAlloc.Reset(0, 1);
    m_rtMovedAnimBlocks.Clear();
}

// 0x0023e364: ZPssMemory::ZPssMemory (80 bytes)
ZPssMemory::ZPssMemory()
    : m_AnimAlloc(0, 1, 0x10, 0), m_pTexMem(0), m_pMovedAllocs(0),
      m_rtMovedAnimBlocks(0x10, 3) {
}

