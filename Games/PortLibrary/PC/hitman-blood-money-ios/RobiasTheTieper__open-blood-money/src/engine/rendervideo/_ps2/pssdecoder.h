#ifndef OPENBLOOD_INCLUDE_ENGINE_RENDERVIDEO__PS2_PSSDECODER_H
#define OPENBLOOD_INCLUDE_ENGINE_RENDERVIDEO__PS2_PSSDECODER_H

#include "openblood/engine_types.h"
#include "engine/drawing/old/_ps2/MagicMemSave.h"
#include "engine/system/offsetalloc.h"
#include "engine/zstdlib/reftab.h"
#include "engine/system/allocators.h"

// Header the pooled allocator stores immediately before each block it hands
// out; Free recovers it from the pointer it was given.
struct SAllocInfo {
    EAllocType eType;                   // 0x0
    void *pAddress;                     // 0x4
    uint32 iSize;                       // 0x8
};

typedef char check_sallocinfo_size[(sizeof(SAllocInfo) == 0xc) ? 1 : -1];

// Allocation request the decoder tracks while it relocates a block inside
// the shared MPEG memory pool.
struct SMovedAlloc {
    uint32 iSize;                       // 0x0
    uint32 iOffset;                     // 0x4
    void *pTempAddress;                 // 0x8
};

typedef char check_smovedalloc_size[(sizeof(SMovedAlloc) == 0xc) ? 1 : -1];

// Offset allocator over the memory block libmpeg hands back for image data.
// The 0x44-byte layout is recovered from HITMAN3.ELF debug information.
struct ZPssMemory {
public:
    ZPssMemory();
    bool Initialize(int32 lNeeded);
    void Deinitialize();
    void *Alloc(uint32 iSize);
    void Free(void *p);

private:
    ZOffsetAlloc m_AnimAlloc;           // 0x00
    void *m_pTexMem;                    // 0x14
    CMagicMemSave m_MemSaver;           // 0x18
    SMovedAlloc *m_pMovedAllocs;        // 0x24
    REFTAB m_rtMovedAnimBlocks;         // 0x28
};

typedef char check_zpssmemory_size[(sizeof(ZPssMemory) == 0x44) ? 1 : -1];

// Libmpeg decoder descriptor embedded in ZPssDecoder. Field names and the
// 0x48-byte layout are recovered from HITMAN3.ELF debug information; the
// 64-bit long fields are aligned to 8 bytes by the EE ABI.
struct sceMpeg {
    int width;                      // 0x00
    int height;                     // 0x04
    int frameCount;                 // 0x08
    long pts;                       // 0x10
    long dts;                       // 0x18
    unsigned long flags;            // 0x20
    long pts2nd;                    // 0x28
    long dts2nd;                    // 0x30
    unsigned long flags2nd;         // 0x38
    void *sys;                      // 0x40
};

typedef char check_sce_mpeg_size[(sizeof(sceMpeg) == 0x48) ? 1 : -1];
typedef char check_sce_mpeg_align[(__alignof__(sceMpeg) == 8) ? 1 : -1];

enum sceMpegCbType {
    sceMpegCbError = 0,
    sceMpegCbNodata = 1,
    sceMpegCbStopDMA = 2,
    sceMpegCbRestartDMA = 3,
    sceMpegCbBackground = 4,
    sceMpegCbTimeStamp = 5,
    sceMpegCbStr = 6
};

// Payload libmpeg hands to the stream callbacks. The 64-bit pts/dts fields
// give the structure 8-byte alignment on the EE ABI.
struct sceMpegCbDataStr {
    sceMpegCbType type;         // 0x00
    unsigned char *header;      // 0x04
    unsigned char *data;        // 0x08
    unsigned int len;           // 0x0c
    long pts;                   // 0x10
    long dts;                   // 0x18
};

typedef char check_sce_mpeg_cb_data_str_size[(sizeof(sceMpegCbDataStr) == 0x20) ? 1 : -1];
typedef char check_sce_mpeg_cb_data_str_align[(__alignof__(sceMpegCbDataStr) == 8) ? 1 : -1];

struct sceGsDispEnv {
    uint64 pmode;                       // 0x00
    uint64 smode2;                      // 0x08
    uint64 dispfb;                      // 0x10
    uint64 display;                     // 0x18
    uint64 bgcolor;                     // 0x20
};

typedef char check_sce_gs_dispenv_size[(sizeof(sceGsDispEnv) == 0x28) ? 1 : -1];

struct ZPssDecoder {
public:
    ZPssDecoder();
    ~ZPssDecoder();

    // Dimensions of the decoded picture held by the libmpeg descriptor.
    uint32 GetVideoBufferSizeX();
    uint32 GetVideoBufferSizeY();

    // Byte size of the RGB32 frame buffer allocated for the maximum picture
    // dimensions: 16x16 macroblocks of 1024 bytes each.
    uint32 GetVideoBufferByteSize();

    // Stream callback; the original handler performs no work.
    int32 DataCallback(sceMpegCbDataStr *cbstr);

    // libmpeg hands the decoder itself through the callback's user-data
    // argument; the static trampolines recover it and forward the payload.
    static int32 _VideoCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data);
    int32 VideoCallback(sceMpegCbDataStr *cbstr);
    static int32 _DataCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data);
    static int32 _AudioCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data);
    int32 AudioCallback(sceMpegCbDataStr *cbstr);
    static int32 _NoDataCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data);
    int32 NoDataCallback(sceMpegCbDataStr *cbstr);
    static int32 _BackgroundCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data);
    int32 BackgroundCallback(sceMpegCbDataStr *cbstr);
    static int32 _ErrorCallback(sceMpeg *m_Mpeg, sceMpegCbDataStr *cbstr, void *data);
    int32 ErrorCallback(sceMpegCbDataStr *cbstr);

    // Pool allocations inside the allocator, kept 16-byte aligned for the
    // DMA'd image data.
    void *AllocAligned(int32 iSize, int32 iAlignment);
    void FreeAligned(void *p);

public:
    bool AllocBuffers();
    void FreeBuffers();
    bool GetVideoBuffer(uint32 *pRGB32);
    void ClearBackground(uint32 val);
    void Init(int16 iVideoMode, int (*pfnFileRead)(void *pBuffer, int iSize, int iBlocking));
    int32 FillBuff(int blocking);

    // Image buffer the libmpeg decoder works in, derived from the maximum
    // picture size.
    int32 MpegBufferSize() const {
        return m_iMaxWidth * m_iMaxHeight * 9 / 2 + 0x2800;
    }

private:
    short m_iVideoMode;                 // 0x000
    int32 m_iMaxWidth;                  // 0x004
    int32 m_iMaxHeight;                 // 0x008
    char *m_pMuxBuffer;                 // 0x00c
    int32 m_iMuxBufferSize;             // 0x010
    int32 m_iMuxBufferReceive;          // 0x014
    int32 m_iMuxBufferReceiveSize;      // 0x018
    int32 m_iMuxBufferSend;             // 0x01c
    int32 m_iMuxBufferSendSize;         // 0x020
    int32 m_iMuxBuffFullness;           // 0x024
    sceMpeg m_Mpeg;                     // 0x028
    sceGsDispEnv m_DispEnv;             // 0x070
    ZPssMemory m_Allocator;             // 0x098
    bool m_bAudioIsStarted;             // 0x0dc
    bool m_bAbortMission;               // 0x0dd
    bool m_bLastFrame;                  // 0x0de
    unsigned char m_Pad[1];             // 0x0df padding
    unsigned char *m_pMpegBuff;         // 0x0e0
    int32 m_iMpegBuffSize;              // 0x0e4
    char *m_pAudioBuff;                 // 0x0e8
    int32 m_iBgDuration;                // 0x0ec
    char *m_pDemuxBuff;                 // 0x0f0
    char *m_pDemuxBuffPast;             // 0x0f4
    char *m_pDemuxBuffPresent;          // 0x0f8
    char *m_pDemuxBuffFuture;           // 0x0fc
    int32 m_iDemuxBuffSize;             // 0x100
    int (*m_pfnFileRead)(void *pBuffer, int iSize, int iBlocking); // 0x104

    friend struct ZPssDecoderLayoutCheck;
};

typedef char check_zpssdecoder_size[(sizeof(ZPssDecoder) == 0x108) ? 1 : -1];
typedef char check_zpssdecoder_align[(__alignof__(ZPssDecoder) == 8) ? 1 : -1];

struct ZPssDecoderLayoutCheck {
    typedef char check_zpssdecoder_video_mode_offset[((unsigned int)&(((ZPssDecoder *)0)->m_iVideoMode) == 0x000) ? 1 : -1];
    typedef char check_zpssdecoder_max_width_offset[((unsigned int)&(((ZPssDecoder *)0)->m_iMaxWidth) == 0x004) ? 1 : -1];
    typedef char check_zpssdecoder_max_height_offset[((unsigned int)&(((ZPssDecoder *)0)->m_iMaxHeight) == 0x008) ? 1 : -1];
    typedef char check_zpssdecoder_mpeg_offset[((unsigned int)&(((ZPssDecoder *)0)->m_Mpeg) == 0x028) ? 1 : -1];
    typedef char check_zpssdecoder_mpeg_width_offset[((unsigned int)&(((ZPssDecoder *)0)->m_Mpeg.width) == 0x028) ? 1 : -1];
    typedef char check_zpssdecoder_mpeg_height_offset[((unsigned int)&(((ZPssDecoder *)0)->m_Mpeg.height) == 0x02c) ? 1 : -1];
    typedef char check_zpssdecoder_mpeg_frame_count_offset[((unsigned int)&(((ZPssDecoder *)0)->m_Mpeg.frameCount) == 0x030) ? 1 : -1];
    typedef char check_zpssdecoder_audio_started_offset[((unsigned int)&(((ZPssDecoder *)0)->m_bAudioIsStarted) == 0x0dc) ? 1 : -1];
    typedef char check_zpssdecoder_mpeg_buff_offset[((unsigned int)&(((ZPssDecoder *)0)->m_pMpegBuff) == 0x0e0) ? 1 : -1];
    typedef char check_zpssdecoder_bg_duration_offset[((unsigned int)&(((ZPssDecoder *)0)->m_iBgDuration) == 0x0ec) ? 1 : -1];
    typedef char check_zpssdecoder_demux_size_offset[((unsigned int)&(((ZPssDecoder *)0)->m_iDemuxBuffSize) == 0x100) ? 1 : -1];
    typedef char check_zpssdecoder_file_read_offset[((unsigned int)&(((ZPssDecoder *)0)->m_pfnFileRead) == 0x104) ? 1 : -1];
};

#endif
