#ifndef OPENBLOOD_INCLUDE_ENGINE_RENDERVIDEO_BASEVIDEO_H
#define OPENBLOOD_INCLUDE_ENGINE_RENDERVIDEO_BASEVIDEO_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zstring.h"

struct ZCAMERA;

// One entry of the subtitle list: the visible interval and the overlay text.
struct SSubtitle {
    TIMETYPE tStart;                              // 0x00
    TIMETYPE tEnd;                                // 0x04
    char szName[32];                              // 0x08
};

enum EVMode {
    eVMAuto = 0,
    eNTSC = 1,
    ePAL = 2
};

extern TIMETYPE g_ttLastVideoEndTime;

// Base movie player. The virtual slot order follows the reference vtable
// _ZTV10ZBaseVideo: the destructor pair, then EndOfFile, SetFileName,
// SetSubtitleFolder, Init, OnBeginPlay, OnEndPlay, ShowNextFrame, SetSize,
// IsLastFrame and UpdateSubtitles. The three pure slots are the entries the
// reference fills with __cxa_pure_virtual; the platform subclass supplies them.
struct ZBaseVideoLayoutCheck;

class ZBaseVideo {
public:
    friend struct ZBaseVideoLayoutCheck;
    friend class ZPS2Video;
    friend class ZVideoPlayer;

    ZBaseVideo();
    virtual ~ZBaseVideo();
    virtual bool EndOfFile() const;
    virtual void SetFileName(const char *szFileName) = 0;
    virtual void SetSubtitleFolder(const char *szFolder);
    virtual void Init();
    virtual void OnBeginPlay();
    virtual void OnEndPlay();
    virtual void ShowNextFrame() = 0;
    virtual void SetSize(int w, int h);
    virtual bool IsLastFrame() = 0;
    virtual void UpdateSubtitles(const TIMETYPE &tCurrentTime);

    const char *FileName() const;
    const char *GetFileName() const { return m_szFileName; }
    void SetVMode(EVMode eMode);
    EVMode VMode() const;
    void SetEndOfFile(bool bEndOfFile);

protected:
    bool Initialized() const;
    void SetInitialized(bool bInitialized);
    void SetFileNameRaw(const char *szFileName);

private:
    void SetVModeFromFileName();
    ZCAMERA *FindSubtitleCamera() const;
    void NormalizeFilePath(char *pszFilePath);

    int32 m_iNumSubtitles;                        // 0x004
    int32 m_iCurrentSubtitle;                     // 0x008
    SSubtitle *m_pSubtitles;                      // 0x00c
    REFTAB m_rtDisabledCameras;                   // 0x010
    MYSTR m_sSubtitleFolder;                      // 0x02c
    char m_szFileName[256];                       // 0x0ac stream file requested by the level
    EVMode m_eVMode;                              // 0x1ac
    bool m_bInitialized;                          // 0x1b0
    bool m_bWriteDemoOnScreen;                    // 0x1b1
    bool m_bEOF;                                  // 0x1b2
    unsigned char unknown_1b3;                    // 0x1b3
    int32 m_lRemMaxFrameInterval;                 // 0x1b4
    int64 m_lVideoSize[2];                        // 0x1b8
    int64 m_lResolution[2];                       // 0x1c8
};

typedef char check_zbasevideo_size[(sizeof(void *) != 4 || (sizeof(ZBaseVideo) == 0x1d8)) ? 1 : -1];
typedef char check_zbasevideo_align[(__alignof__(ZBaseVideo) == 8) ? 1 : -1];

// The private members are checked through a befriended probe; the nonzero fake
// object address keeps GCC 3.2 from diagnosing the null-member offset idiom.
#define OPENBLOOD_MEMBER_OFFSET(type, member) \
    (static_cast<unsigned int>((char *)&(((type *)0x1000)->member) - (char *)0x1000))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZBaseVideoLayoutCheck {
    typedef char check_zbasevideo_num_subtitles_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_iNumSubtitles) == 0x04) ? 1 : -1];
    typedef char check_zbasevideo_subtitles_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_pSubtitles) == 0x0c) ? 1 : -1];
    typedef char check_zbasevideo_disabled_cameras_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_rtDisabledCameras) == 0x10) ? 1 : -1];
    typedef char check_zbasevideo_folder_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_sSubtitleFolder) == 0x2c) ? 1 : -1];
    typedef char check_zbasevideo_filename_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_szFileName) == 0xac) ? 1 : -1];
    typedef char check_zbasevideo_vmode_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_eVMode) == 0x1ac) ? 1 : -1];
    typedef char check_zbasevideo_initialized_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_bInitialized) == 0x1b0) ? 1 : -1];
    typedef char check_zbasevideo_write_demo_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_bWriteDemoOnScreen) == 0x1b1) ? 1 : -1];
    typedef char check_zbasevideo_eof_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_bEOF) == 0x1b2) ? 1 : -1];
    typedef char check_zbasevideo_frame_interval_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_lRemMaxFrameInterval) == 0x1b4) ? 1 : -1];
    typedef char check_zbasevideo_video_size_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_lVideoSize) == 0x1b8) ? 1 : -1];
    typedef char check_zbasevideo_resolution_offset[(OPENBLOOD_MEMBER_OFFSET(ZBaseVideo, m_lResolution) == 0x1c8) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

#endif
