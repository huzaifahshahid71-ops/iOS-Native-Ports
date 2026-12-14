#include "engine/rendervideo/_ps2/ps2video.h"
#include "engine/rendervideo/_ps2/pssdecoder.h"
#include "engine/system/_ps2/cdread.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/drawing/old/zoldviewbase.h"
#include "engine/system/_ps2/sysinterfaceps2.h"
#include "engine/system/sysfile.h"
#include "engine/zstdlib/zstring.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/crt.h"

extern "C" int sceGsSyncPath(int lMode, uint32 lTimeout);
extern "C" void FlushCache(int lMode);
int32 ZCDASClose(int32 lHandle);
int32 ZCDASOpen(char *pszFilename);
int32 ZCDASRead(char *pDest, uint32 lSize);

static int32 g_hStreamFile = -1;
static bool g_iRunning = false;
static int32 g_iSize = 0;

// 0x0023cb14: WaitFile (48 bytes)
// Poll the asynchronous CD stream until it is no longer busy and report the
// number of polls. The file handle is part of the recovered signature but is
// not used by the PS2 path.
static int WaitFile(int32 iFile) {
    int32 iCnt = 0;
    do {
        iCnt++;
    } while (ZCDASStatus());
    return iCnt;
}

// 0x0023cb44: ReadStreamFile (128 bytes)
// Start one asynchronous CD read, then either wait for it (blocking) or
// report whether it is still in flight. The stream file handle is kept in the
// translation unit's state and shared by every video object.
static int ReadStreamFile(void *buff, int size, int iBlocking) {
    if (!g_iRunning) {
        g_iSize = ZCDASRead(static_cast<char *>(buff), size);
        g_iRunning = true;
    }
    if (iBlocking) {
        WaitFile(g_hStreamFile);
        g_iRunning = false;
        return g_iSize;
    }
    if (!ZCDASStatus()) {
        g_iRunning = false;
        return g_iSize;
    }
    return 0;
}

// 0x0023cbc4: ZPS2Video::ZPS2Video (348 bytes)
ZPS2Video::ZPS2Video() : m_tStart(0), m_tCurrentTime(0) {
    SysInput::ZInterface *pInput = SysInput::instance;
    if (pInput) {
        pInput->IsDialogAllowed(false);
    }
    m_pDecoder = 0;
    m_pRGB32 = 0;
    ZSysInterface *pSys = g_pSysInterface;
    m_bFlipWasDisabled = pSys->WindowFirst->m_bFlipDisabled;
    m_tStart = 0;
    if (pSys->m_pSoundDll) {
        pSys->m_pSoundDll->InitAudioStream();
        float fVolume = 100.0f;
        char *szVolume;
        if (g_pSysInterface->GetOption("Audio_Volume_Movie", &szVolume)) {
            fVolume = static_cast<float>(atof(szVolume));
        }
        fVolume -= static_cast<float>(static_cast<uint8>(static_cast<int32>(powf(10.0f, -0.64999992f) * 100.0f)));
        fVolume = fVolume > 0.0f ? fVolume : 0.0f;
        g_pSysInterface->m_pSoundDll->SetFmvVolume(static_cast<int32>(fVolume));
    }
}

// 0x0023cd20: ZPS2Video::~ZPS2Video (228 bytes)
ZPS2Video::~ZPS2Video() {
    if (SysInput::instance) {
        SysInput::instance->IsDialogAllowed(true);
    }
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->StopAudioStream();
    }
    g_pSysInterface->WindowFirst->m_bFlipDisabled = m_bFlipWasDisabled;
    if (m_pRGB32) {
        m_pDecoder->FreeAligned(m_pRGB32);
    }
    ZCDASClose(g_hStreamFile);
    g_hStreamFile = -1;
    g_iRunning = false;
    g_iSize = 0;
    delete m_pDecoder;
}

// 0x0023ceec: ZPS2Video::IsLastFrame (8 bytes)
bool ZPS2Video::IsLastFrame() {
    return false;
}

// 0x0023cef4: ZPS2Video::Init (476 bytes)
// Open the stream file the level asked for. A movie that is not on the disc is
// retried with '-' replaced by '_', which is how the shipped file names differ
// from the scripted ones. The RGB32 frame buffer is only allocated when the
// renderer's texture buffer cannot cover it.
void ZPS2Video::Init() {
    ZBaseVideo::Init();
    MYSTR sFile = GetFileName();
    char *szBackslash;
    while ((szBackslash = strchr(sFile, '\\')) != 0) {
        *szBackslash = '/';
    }
    sFile = g_pSysFile->ConvertFilename(sFile);
    char *szFilename = sFile;
    g_hStreamFile = ZCDASOpen(szFilename);
    if (g_hStreamFile < 0) {
        char temp[512];
        strcpy(temp, szFilename);
        for (int32 a = 0; a < strlen(temp); a++) {
            if (temp[a] == '-') {
                temp[a] = '_';
            }
        }
        g_hStreamFile = ZCDASOpen(temp);
        if (g_hStreamFile < 0) {
            return;
        }
    }
    m_pDecoder = new ZPssDecoder;
    m_pDecoder->Init(static_cast<ZSysInterfacePS2 *>(g_pSysInterface)->m_iVideoMode, ReadStreamFile);
    char *pTextures = g_pRenderDll->m_pTextureBuffer;
    bool bAllocBuffer = true;
    if (pTextures) {
        uint32 lTexturesSize = g_pEngineData->m_lPackedAnimsLength;
        if (m_pDecoder->GetVideoBufferByteSize() + 0x400 < lTexturesSize) {
            bAllocBuffer = false;
        }
    }
    if (bAllocBuffer) {
        m_pRGB32 = static_cast<uint32 *>(m_pDecoder->AllocAligned(m_pDecoder->GetVideoBufferByteSize(), 64));
    }
    m_bInitialized = true;
    m_tStart = 0;
}

// 0x0023d0d0: ZPS2Video::Play (84 bytes)
// Playback needs the decoder open first; the play request is only forwarded
// when initialisation actually succeeded.
void ZPS2Video::Play() {
    if (!m_bInitialized) {
        Init();
    }
    if (m_bInitialized) {
        PlayMovie();
    }
}

// 0x0023d124: ZPS2Video::PlayMovie (28 bytes)
// The PS2 movie path is the new playback request; PlayMovie is the entry
// point used by the generic video interface and forwards its result.
bool ZPS2Video::PlayMovie() {
    return PlayMovieNew();
}

// 0x0023d140: ZPS2Video::PlayMovieNew (8 bytes)
bool ZPS2Video::PlayMovieNew() {
    return true;
}

// 0x0023d148: ZPS2Video::DecodeFrame (20 bytes)
// Static decode callback: p is the ZPS2Video object passed as a void* context.
// It forwards to the no-argument frame decoder.
void ZPS2Video::DecodeFrame(void *p) {
    static_cast<ZPS2Video *>(p)->DecodeFrame();
}

// 0x0023d15c: ZPS2Video::DecodeFrame (516 bytes)
void ZPS2Video::DecodeFrame() {
    uint32 *pVideoPictureBuffer = m_pRGB32;
    uint32 lSizeKB = (m_pDecoder->GetVideoBufferByteSize() + 0x3ff) >> 10;
    const char *pTextures = 0;

    if (!m_pRGB32) {
        ZRenderPS2 *pRenderDraw = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
        pRenderDraw->WaitVU0Done();
        pRenderDraw->WaitVU1Done();
        pTextures = g_pRenderDll->m_pTextureBuffer;
        // Decode the frame into the texture buffer, rounded up to a 64-byte boundary.
        pTextures = reinterpret_cast<const char *>((reinterpret_cast<uintptr>(pTextures) + 0x3f) & ~static_cast<uintptr>(0x3f));
        pVideoPictureBuffer = reinterpret_cast<uint32 *>(const_cast<char *>(pTextures));
        sceGsSyncPath(0, 0);
        CMagicMemSave s;
        s.Upload(const_cast<char *>(pTextures), lSizeKB, 0);
    }
    if (!m_pDecoder->GetVideoBuffer(pVideoPictureBuffer)) {
        m_bEOF = true;
    } else {
        uint32 lSizeX;
        uint32 lSizeY;
        ZOldViewBase *pView;

        if (g_pSysInterface->m_pSoundDll) {
            g_pSysInterface->m_pSoundDll->RunAudioStream();
            g_pSysInterface->m_pSoundDll->SetMovieRunningAndFrameIsShown(true);
        }
        lSizeX = m_pDecoder->GetVideoBufferSizeX();
        lSizeY = m_pDecoder->GetVideoBufferSizeY();
        pView = static_cast<ZOldViewBase *>(g_pSysInterface->WindowFirst->FindView(0));
        if (m_tStart == 0) {
            m_tStart = g_pSysInterface->m_fRealTime;
        }
        m_tCurrentTime = g_pSysInterface->m_fRealTime - m_tStart;
        if (pView) {
            pView->UploadToBackBuffer(pVideoPictureBuffer, lSizeX, lSizeY);
        }
    }
    if (!m_pRGB32) {
        CMagicMemSave s;
        s.Download(const_cast<char *>(pTextures), lSizeKB, 0);
        sceGsSyncPath(0, 0);
        FlushCache(0);
    }
}

// 0x0023d360: ZPS2Video::ShowNextFrame (140 bytes)
// A frame is only presented once the decoder is running and has not reached
// the end of the stream. The first few frames of a level are skipped so the
// movie does not cover the loading screen.
void ZPS2Video::ShowNextFrame() {
    ZRenderPS2 *pRender;
    if (!m_bInitialized) {
        m_bEOF = true;
        return;
    }
    if (EndOfFile()) {
        return;
    }
    pRender = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    if (g_pSysInterface->m_lFrameCount < 5) {
        return;
    }
    pRender->AddFlipCallBack(DecodeFrame, this);
    UpdateSubtitles(m_tCurrentTime);
}

// 0x0023d3ec: ZPS2Video::SetFileName (236 bytes)
// Build the stream path from the requested movie name. A name that already
// contains the "Movies" directory is split into its root and the file inside
// it, so the PAL/NTSC subdirectory can be inserted.
void ZPS2Video::SetFileName(const char *szFilename) {
    char szBfr[256];
    char *szDirectory;
    const char *szVidMode;
    char szRoot[256];
    uint32 iRootLen;

    szDirectory = stristr(szFilename, "Movies");
    if (static_cast<ZSysInterfacePS2 *>(g_pSysInterface)->m_iVideoMode == ZPS2Setup::PAL) {
        szVidMode = "PAL";
    } else {
        szVidMode = "NTSC";
    }
    if (szDirectory) {
        iRootLen = szDirectory - szFilename;
        memcpy(szRoot, szFilename, iRootLen);
        szRoot[iRootLen] = 0;
        sprintf(szBfr, "%sMovies/%s/%s.pss", szRoot, szVidMode, szDirectory + 7);
    } else {
        sprintf(szBfr, "%s.pss", szFilename);
    }
    ZBaseVideo::SetFileNameRaw(szBfr);
}

// 0x00451658: ZBaseVideo::EndOfFile (8 bytes)
// The end-of-file flag is a bool byte, so the unsigned byte load already
// produces the returned value and needs no truncation.
bool ZBaseVideo::EndOfFile() const {
    return m_bEOF;
}

// 0x00451660: ZBaseVideo::SetSize (8 bytes)
void ZBaseVideo::SetSize(int w, int h) {
}

