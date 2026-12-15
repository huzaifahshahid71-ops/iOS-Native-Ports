#ifndef OPENBLOOD_INCLUDE_ENGINE_RENDERVIDEO_VIDEO_H
#define OPENBLOOD_INCLUDE_ENGINE_RENDERVIDEO_VIDEO_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/system/actions_new.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/rendervideo/basevideo.h"

class ZBoxPrimitive;

struct ZDVDSync {
    ZDVDSync();
    void Start(const void *pOwner);
    bool Ready(const void *pOwner);
    void Reset(bool bRestartSound);

    const void *m_pOwner;                         // 0x0
    bool m_bRunning;                              // 0x4
    TIMETYPE m_lStartFrameTime;                   // 0x8
};

typedef char check_zdvdsync_size[(sizeof(void *) != 4 || (sizeof(ZDVDSync) == 0xc)) ? 1 : -1];

enum eDisplayMode {
    FULL = 0,
    KEEPASPECT = 1,
    FREE = 2
};

enum EDisableRender {
    NO = 0,
    BEFORE = 1,
    AFTER = 2,
    BOTH = 3
};

class ZVideoPlayer : public CBaseEvent<ZBoxPrimitive> {
protected:
    static ZPropertyInfo Info;
public:
    static const char *FactoryName;
private:
    ZBaseVideo *m_pPlayer;                        // 0x030
    REFTAB32 m_rtDisabledCameras;                 // 0x034
    Action::ZHandle m_ahCancel;                   // 0x0e0
    Action::ZHandle m_ahCancel2;                  // 0x0ec
    static ZMessageResolver m_msgStart;
    static ZMessageResolver m_msgStartScene;
    static ZMessageResolver m_msgEnd;
    static ZMessageResolver m_msgLastFrame;
    static ZMessageResolver m_msgSetDisableRender;
    REF m_rActivater;                             // 0x0f8
    bool m_bPushSceneAfterEthernetMessage;        // 0x0fc
    bool m_bStartMovieAfterEthernetMessage;       // 0x0fd
public:
    bool m_bVideoHasPlayed;                       // 0x0fe
    ZRTString m_pszFilename;                      // 0x100
    bool m_bAutoStart;                            // 0x104
    bool m_bLoop;                                 // 0x105
    ZRTString m_pszPushSceneOnEnd;                // 0x108
    eDisplayMode DisplayMode;                     // 0x10c
    float m_fXFactor;                             // 0x110
    float m_fYFactor;                             // 0x114
    bool m_bMustFinish;                           // 0x118
    REF m_rEndMessageTarget;                      // 0x11c
    ZMSG m_msgEndMessage;                         // 0x120
    ZRTString m_sSubtitleFolder;                  // 0x124
    EDisableRender m_eDisableRender;              // 0x128
    EDisableRender m_eDisableRenderChange;        // 0x12c
    bool m_bChangeDisableRender;                  // 0x130

    ZVideoPlayer();
    virtual ~ZVideoPlayer();
    REFTAB &DisabledCameras() { return m_rtDisabledCameras; }
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void PostInit();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    virtual bool PostLoad(ISerializerStream &stream);

private:
    void PushScene();
    void PreparePlaying();
    void BeginPlaying();
    void StopPlaying();
};

typedef char check_zvideoplayer_size[(sizeof(void *) != 4 || (sizeof(ZVideoPlayer) == 0x134)) ? 1 : -1];

#endif
