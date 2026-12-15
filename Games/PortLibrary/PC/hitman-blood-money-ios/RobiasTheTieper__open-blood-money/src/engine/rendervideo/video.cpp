#include "engine/rendervideo/video.h"
#include "engine/rendervideo/_ps2/ps2video.h"
#include "engine/system/debugbreak.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/actions_new.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/renderbase.h"
#include "engine/zstdlib/zstring.h"
#include "engine/system/sysinput.h"
#include "engine/system/_ps2/newsysinputps2.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

static inline void SetEnginePause(ZEngineDataBase *pEngineData, bool bPause) {
    pEngineData->m_bPause = bPause;
}

typedef char check_zvideoplayer_size[(sizeof(void *) != 4 || (sizeof(ZVideoPlayer) == 0x134)) ? 1 : -1];

#if !defined(OPENBLOOD_HOST_TEST)
ZDVDSync g_DVDSync;
static const char *VideoActionMap = "Video={DropVideo=|hold(gc,cross) hold(gc,start);};";
static Action::ZStaticBinds VideoControlBinding(VideoActionMap);
static Action::ZHandle m_ahCancel("DropVideo");
static Action::ZHandle m_ahCancel2("DropVideo2");
OBM_STATIC bool g_bCancelKeyDown = false;
static int g_ElapsedTimeHack = 0;
static int g_StartTimeHack = 0;
ZROUTCLASSINFO ZBOXPRIMITIVE_VideoPlayer_ClassInfo("ZBOXPRIMITIVE_VideoPlayer", sizeof(ZVideoPlayer), 0, "VideoPlayer", "ZBOXPRIMITIVE", 0, 0x110, 0);
ZFactoryProducer<ZVideoPlayer> ZVideoPlayer_Producer("ZBOXPRIMITIVE_VideoPlayer", ZBOXPRIMITIVE_VideoPlayer_ClassInfo);
ZFactoryProducer<ZVideoPlayer> ZVideoPlayer_Producer2("VideoPlayer", ZBOXPRIMITIVE_VideoPlayer_ClassInfo);
ZMessageResolver ZVideoPlayer::m_msgStart("CutSequence_Start");
ZMessageResolver ZVideoPlayer::m_msgStartScene("CutSequence_StartScene");
ZMessageResolver ZVideoPlayer::m_msgEnd("CutSequence_End");
ZMessageResolver ZVideoPlayer::m_msgLastFrame("CutSequence_LastFrame");
ZMessageResolver ZVideoPlayer::m_msgSetDisableRender("SetDisableRender");
#endif

// 0x0023f610: ZDVDSync::ZDVDSync (28 bytes)
ZDVDSync::ZDVDSync() {
    m_bRunning = false;
    m_lStartFrameTime = 0;
    m_pOwner = 0;
}

// 0x0023f62c: ZDVDSync::Reset (136 bytes)
void ZDVDSync::Reset(bool bRestartSound) {
    if (m_pOwner) {
        if (g_pSysInterface->m_pSoundDll) {
            g_pSysInterface->m_pSoundDll->SendDVDUnlockRequest();
            g_pSysInterface->m_pSoundDll->Pause(false, true);
        }
        m_bRunning = false;
        m_lStartFrameTime = 0;
        m_pOwner = 0;
    }
}

// 0x0023f6b4: ZDVDSync::Start (56 bytes)
void ZDVDSync::Start(const void *pOwner) {
    if (m_pOwner && m_pOwner != pOwner)
        ZDebugBreak();
    m_pOwner = pOwner;
    m_bRunning = false;
    m_lStartFrameTime.secs = g_pSysInterface->m_fRealTime.secs + 1;
}

// 0x0023f6ec: ZDVDSync::Ready (500 bytes)
bool ZDVDSync::Ready(const void *pOwner) {
    if (m_pOwner != pOwner)
        return false;
    if (m_lStartFrameTime != 0.0f && g_pSysInterface->m_fRealTime >= m_lStartFrameTime) {
        m_lStartFrameTime = 0;
        if (stristr(g_pEngineData->GetSceneName(), "attractm") != 0) {
            g_ElapsedTimeHack = 0;
            g_StartTimeHack = g_pSysInterface->m_fRealTime.secs;
        }
        if (g_pSysInterface->m_pSoundDll) {
            g_pSysInterface->m_pSoundDll->Pause(true, true);
            g_pSysInterface->m_pSoundDll->SendDVDReadyRequest();
        }
        m_bRunning = true;
    }
#if defined(OPENBLOOD_TARGET_PS2)
    if (static_cast<ZSysInputPS2 *>(SysInput::instance)->IsDisconnected()
        && SysInput::instance->IsDialogAllowed())
#else
    if (IsInputDisconnected() && SysInput::instance->IsDialogAllowed())
#endif
        return false;
    if (!g_pSysInterface->m_pSoundDll
        || (m_bRunning && g_pSysInterface->m_pSoundDll->IsDVDReady())) {
        m_lStartFrameTime.secs = 0;
        m_bRunning = false;
        return true;
    }
    if (stristr(g_pEngineData->GetSceneName(), "attractm") != 0 && m_bRunning) {
        if (g_ElapsedTimeHack >= 4) {
            m_lStartFrameTime.secs = 0;
            g_ElapsedTimeHack = 0;
            m_bRunning = false;
            return true;
        }
        g_ElapsedTimeHack = (g_pSysInterface->m_fRealTime.secs - g_StartTimeHack) / 1000;
    }
    return false;
}

// 0x0023f8e0: ZVideoPlayer::ZVideoPlayer (120 bytes)
ZVideoPlayer::ZVideoPlayer()
    : m_ahCancel("DropVideo"), m_ahCancel2("DropVideo2"), m_bVideoHasPlayed(false), m_bChangeDisableRender(false) {
    m_pPlayer = 0;
    m_bPushSceneAfterEthernetMessage = false;
    m_bStartMovieAfterEthernetMessage = false;
}

// 0x0023f958: ZVideoPlayer::~ZVideoPlayer (352 bytes)
ZVideoPlayer::~ZVideoPlayer() {
    delete m_pPlayer;
}

// 0x0023fc28: ZVideoPlayer::PostInit (36 bytes)
void ZVideoPlayer::PostInit() {
    if (m_bAutoStart)
        PreparePlaying();
}

static const ZMSG ZMSG_StartMovieWithActivator = 0x80c;

// 0x0023fc4c: ZVideoPlayer::Command (204 bytes)
int32 ZVideoPlayer::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgStart || Msg == m_msgStartScene) {
        PreparePlaying();
        m_rActivater = (REF)pData;
    } else if (Msg == ZMSG_StartMovieWithActivator) {
        PreparePlaying();
        m_rActivater = 0;
        if (pData)
            m_rActivater = *static_cast<REF *>(pData);
    }

    if (Msg == m_msgEnd) {
        if (m_pPlayer)
            StopPlaying();
    }
    if (Msg == m_msgSetDisableRender) {
        m_eDisableRenderChange = *static_cast<EDisableRender *>(pData);
        m_bChangeDisableRender = true;
    }
    return 0;
}

// 0x0023fd18: ZVideoPlayer::FrameUpdate (416 bytes)
OBM_FN void ZVideoPlayer::FrameUpdate() {
    if (m_bStartMovieAfterEthernetMessage) {
        if (!g_pSysInterface->m_bEthernetCableMessageVisible) {
            m_bStartMovieAfterEthernetMessage = false;
            PreparePlaying();
        }
        return;
    }

    if (m_bPushSceneAfterEthernetMessage) {
        if (!g_pSysInterface->m_bEthernetCableMessageVisible) {
            m_bPushSceneAfterEthernetMessage = false;
            PushScene();
            return;
        }
    }

    if (m_bVideoHasPlayed && (m_eDisableRender & AFTER))
        g_pEngineData->m_lDontDrawFrame = 100;

    if (g_DVDSync.Ready(this))
        BeginPlaying();

    if (m_pPlayer) {
        g_pEngineData->m_lDontDrawFrame = 100;
        bool bCancelKeyDown = m_ahCancel.Digital();
        bool bCancel = bCancelKeyDown && !g_bCancelKeyDown;
        g_bCancelKeyDown = bCancelKeyDown;
        if (bCancel)
            Action::instance->DisableInputTimer(0.3f);

        if (!m_bMustFinish && bCancel) {
            StopPlaying();
        } else {
            g_pEngineData->m_lDontDrawFrame = -1;
            m_pPlayer->ShowNextFrame();
            if (m_pPlayer->EndOfFile())
                StopPlaying();
        }
    }
}

// 0x0023feb8: ZVideoPlayer::StopPlaying (456 bytes)
void ZVideoPlayer::StopPlaying() {
    m_bVideoHasPlayed = true;
    if (m_eDisableRender & AFTER)
        g_pEngineData->m_lDontDrawFrame = 100;
    else
        g_pEngineData->m_lDontDrawFrame = 0;

    m_pPlayer->OnEndPlay();
    delete m_pPlayer;
    m_pPlayer = 0;

    if (&m_rtDisabledCameras) {
        RefRun RRun;
        DisabledCameras().RunInitNxtRef(&RRun);
        for (REF rCam = DisabledCameras().RunNxtRef(&RRun); RRun._RunPtr; rCam = DisabledCameras().RunNxtRef(&RRun)) {
            ZCAMERA *pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCam));
            if (pCam)
                pCam->ActivateCam();
        }
    }
    m_rtDisabledCameras.Clear();

    g_DVDSync.Reset(m_eDisableRender != AFTER);
    SetEnginePause(g_pEngineData, false);

    if (m_rActivater) {
        ZGEOM *pBaseGeom = m_pBaseGeom;
        pBaseGeom->SendCommand(m_rActivater, m_msgEnd, reinterpret_cast<void *>(pBaseGeom->GetRef()));
        m_rActivater = 0;
    }

    OnlyUpdateMe(false);

    if (m_rEndMessageTarget && m_msgEndMessage) {
        ZGEOM *pBaseGeom = m_pBaseGeom;
        pBaseGeom->SendCommand(m_rEndMessageTarget, m_msgEndMessage, reinterpret_cast<void *>(pBaseGeom->GetRef()));
    }

    m_bPushSceneAfterEthernetMessage = true;
    g_pSysInterface->m_bMoviePlaying = false;
}

// 0x00240080: ZVideoPlayer::PushScene (116 bytes)
void ZVideoPlayer::PushScene() {
    if (strlen(m_pszPushSceneOnEnd) != 0) {
        g_pEngineData->UnloadScene();
        g_pEngineData->LoadScene(m_pszPushSceneOnEnd);
    }
}

// 0x002400f4: ZVideoPlayer::PreparePlaying (116 bytes)
void ZVideoPlayer::PreparePlaying() {
    if (g_pSysInterface->m_bEthernetCableMessageVisible) {
        m_bStartMovieAfterEthernetMessage = true;
        return;
    }
    g_pSysInterface->m_bMoviePlaying = true;
    if (m_eDisableRender & BEFORE) {
        g_pEngineData->m_lDontDrawFrame = 100;
    }
    if (g_DVDSync.m_pOwner != this)
        g_DVDSync.Start(this);
}

// 0x00240168: ZVideoPlayer::BeginPlaying (852 bytes)
void ZVideoPlayer::BeginPlaying() {
    if (m_eDisableRender & BEFORE)
        g_pEngineData->m_lDontDrawFrame = 0;
    Action::instance->AddBindings(VideoActionMap);
    m_bAutoStart = m_bLoop;
    if (m_pPlayer)
        StopPlaying();

    if (g_pSysInterface->WindowFirst->GetCameraList()) {
        RefRun RRun;
        static_cast<REFTAB *>(g_pSysInterface->WindowFirst->GetCameraList())->RunInitNxtRef(&RRun);
        REF rCam = static_cast<REFTAB *>(g_pSysInterface->WindowFirst->GetCameraList())->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZCAMERA *pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCam));
            if (pCam && (pCam->CameraCon & CAMERA_ACTIVE)) {
                m_rtDisabledCameras.Add(rCam);
                pCam->DeactivateCam();
            }
            rCam = static_cast<REFTAB *>(g_pSysInterface->WindowFirst->GetCameraList())->RunNxtRef(&RRun);
        }
    }

    g_pSysInterface->WindowFirst->SetEditCursor(0);
    SetEnginePause(g_pEngineData, true);
    OnlyUpdateMe(true);

    m_pPlayer = new ZPS2Video;
    m_pPlayer->SetFileName(g_pSysInterface->ProjectPath() + MYSTR(m_pszFilename));
    m_pPlayer->SetSubtitleFolder(m_sSubtitleFolder);

    m_pPlayer->Init();

    switch (DisplayMode) {
    case KEEPASPECT:
        m_pPlayer->SetSize(g_pSysInterface->m_lResolution[0], g_pSysInterface->m_lResolution[1]);
        break;
    case FULL:
        m_pPlayer->SetSize(g_pSysInterface->m_lResolution[0], g_pSysInterface->m_lResolution[1]);
        break;
    case FREE:
        m_pPlayer->SetSize(static_cast<int>(m_pPlayer->m_lVideoSize[0] * m_fYFactor),
            static_cast<int>(m_pPlayer->m_lVideoSize[1] * m_fYFactor));
        break;
    }

    m_pPlayer->OnBeginPlay();

    if (m_bChangeDisableRender) {
        m_bChangeDisableRender = false;
        m_eDisableRender = m_eDisableRenderChange;
    }
}

// 0x002404bc: ZVideoPlayer::PostLoad (44 bytes)
bool ZVideoPlayer::PostLoad(ISerializerStream &stream) {
    bool bLoaded = ZEventBase::PostLoad(stream);
    m_pPlayer = 0;
    m_rActivater = 0;
    return bLoaded;
}

// 0x002404e8: __static_initialization_and_destruction_0 (1272 bytes)

// 0x002409e0: global constructors keyed to g_DVDSync (28 bytes)

// 0x002409fc: global destructors keyed to g_DVDSync (28 bytes)

// 0x00451668: CBaseEvent<ZBoxPrimitive>::~CBaseEvent (64 bytes)
// Generated by the compiler from the virtual destructor of the instantiated template.

// 0x004516a8: CBaseEvent<ZBoxPrimitive>::~CBaseEvent (36 bytes)
// Generated by the compiler from the virtual destructor of the instantiated template.

// 0x004516cc: ZVideoPlayer::GetProperties (12 bytes)
const ZPropertyInfo &ZVideoPlayer::GetProperties() const {
    return Info;
}

// 0x004516d8: ZFactoryProducer<ZVideoPlayer>::Create (92 bytes)
// Generated by the compiler from the ZFactoryProducer template instantiation.

