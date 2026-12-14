#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/gui/mainmenu.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderviewbase.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "openblood/crt.h"

static const int32 g_iCameraActivationList[15] = { 0, 1, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 6 };

ZROUTCLASSINFO ZGROUP_MainMenu_ClassInfo("ZGROUP_MainMenu", sizeof(CMainMenu), 0, "MainMenu", "ZGROUP", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<CMainMenu> CMainMenu_Producer("ZGROUP_MainMenu", ZGROUP_MainMenu_ClassInfo);
ZFactoryProducer<CMainMenu> CMainMenu_Producer2("MainMenu", ZGROUP_MainMenu_ClassInfo);
TypeID ZSTDOBJPRIO::m_Id = 0;
TypeID ZSTDOBJPRIO::m_Mask = 0;
ZFactoryProducer<ZSTDOBJPRIO> ZSTDOBJPRIO_Producer(0x200463,
    ZGEOMCLASSINFO("ZSTDOBJPRIO", sizeof(ZSTDOBJPRIO), 0, 0x200463, 0, "ZSTDOBJ",
        ZGeomValidator<ZSTDOBJPRIO>::SetTypeIDAndMask, &ZSTDOBJPRIO::m_Id, &ZSTDOBJPRIO::m_Mask));
ZGEOMCLASSINFO &ZSTDOBJPRIO::m_OldClassInfo = ZSTDOBJPRIO_Producer.m_Data;

// 0x003b8f60: CMainMenu::CMainMenu (100 bytes)
CMainMenu::CMainMenu() : m_pAnimCamera(0), m_rtCameras(16, 0), m_rtTargets(16, 0), m_rtOverlays(16, 0) {
}

// 0x003b8fc4: CMainMenu::GetCurrentLevelNum (96 bytes)
int32 CMainMenu::GetCurrentLevelNum() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    for (int32 iLevel = 0; iLevel < CAMPAIGN_LEVEL_COUNT; iLevel++) {
        if (!pLevelLinking->IsCompleted(iLevel)) {
            return iLevel;
        }
    }
    return CAMPAIGN_LEVEL_COUNT;
}

static inline void StopMenuMusic(REF rMusic) {
    ZSNDOBJ *pMusicObj = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(rMusic));
    if (pMusicObj) {
        ZSoundObject *pMusic = pMusicObj->GetSoundObject();
        if (pMusic) {
            delete pMusic;
        }
    }
}

// 0x003b9024: CMainMenu::SetCurrentLevel (1044 bytes)
void CMainMenu::SetCurrentLevel(int32 iLevel, bool bRemoveMusicNotSupposedToPlayHACK) {
    int32 iCameraIndex = g_iCameraActivationList[iLevel];
    if (m_pAnimCamera) {
        g_pSysInterface->WindowFirst->RemoveCamera(m_pAnimCamera, 0);
        while (m_pView1->IsCameraInView(m_pAnimCamera->m_pBaseGeom)) {
            m_pView1->RemoveCamera(m_pAnimCamera);
        }
    }
    REF rCamera = m_rtCameras.GetRefNr(iCameraIndex);
    m_pAnimCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCamera));
    m_pAnimCamera->CameraCon |= CAMERA_HM3_CLASS;
    m_pView1->AddCamera(m_pAnimCamera);
    if (CComRead(g_pEngineData->GetGlobalCom(), "bHM3OpenMenuOpenMessageReceived")) {
        m_pAnimCamera->ActivateCam();
    }
    if (&m_rtOverlays) {
        RefRun RRun;
        (&m_rtOverlays)->RunInitNxtRef(&RRun);
        REF rOverlay = (&m_rtOverlays)->RunNxtRef(&RRun);
        int32 iOverlayIndex = 0;
        while (RRun._RunPtr) {
            ZGEOM *pOverlay = ZGEOM::RefToPtr(rOverlay);
            pOverlay->Hide(iOverlayIndex != iCameraIndex);
            iOverlayIndex++;
            rOverlay = (&m_rtOverlays)->RunNxtRef(&RRun);
        }
    }
    ZLevelLinking *pLink = GetHM3GameData()->GetLevelLinking();
    if (&m_rtTargets) {
        RefRun RRun;
        (&m_rtTargets)->RunInitNxtRef(&RRun);
        REF rGroup = (&m_rtTargets)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            ZGEOM *pGroup = ZGEOM::RefToPtr(rGroup);
            const char *szRealName = pGroup->m_pBaseGeom->Name();
            const char *szMark = strchr(szRealName, '!');
            const char *szName = szMark ? szMark : szRealName - 1;
            int32 iLevelNum = pLink->LevelNameToNum(szName + 1);
            pGroup->Hide(iLevel >= iLevelNum);
            rGroup = (&m_rtTargets)->RunNxtRef(&RRun);
        }
    }
    if (bRemoveMusicNotSupposedToPlayHACK) {
        if (iCameraIndex == 0) {
            REF rMusic = CComRead(g_pEngineData->GetSceneCom(), "TitleMusic");
            StopMenuMusic(rMusic);
            rMusic = CComRead(g_pEngineData->GetSceneCom(), "MariaMusic");
            g_pEngineData->GetSceneCom()->SetVal("TitleMusic", rMusic, CCOM_TYPE_INT32);
        } else {
            StopMenuMusic(CComRead(g_pEngineData->GetSceneCom(), "MariaMusic"));
        }
    }
}

// 0x003b9438: CMainMenu::OnProfileLoaded (68 bytes)
void CMainMenu::OnProfileLoaded() {
    GetHM3GameData()->GetLevelLinking()->ClearSuitcase();
    SetCurrentLevel(GetCurrentLevelNum(), false);
}

// 0x003b947c: CMainMenu::Init2 (696 bytes)
void CMainMenu::Init2() {
    g_pEngineData->GetSceneCom()->SetVal("rLoadProfileMonitor", m_pBaseGeom->GetRef(), CCOM_TYPE_REF);
    REF rCamera = CComRead(g_pEngineData->GetSceneCom(), "rLoadProfileMonitor");
    if (&m_rtCameras) {
        RefRun RRun;
        (&m_rtCameras)->RunInitNxtRef(&RRun);
        REF rCamera = (&m_rtCameras)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCamera))->DeactivateCam();
            rCamera = (&m_rtCameras)->RunNxtRef(&RRun);
        }
    }
    g_pEngineData->GetSceneCom()->SetVal("3dBackgroundCamExists", true, CCOM_TYPE_BOOL);
    m_pView1 = g_pSysInterface->WindowFirst->CreateView(0, ZDrawSurface::SCREEN);
    m_pView2 = g_pSysInterface->WindowFirst->CreateView(1, ZDrawSurface::SCREEN);
    m_pView3 = g_pSysInterface->WindowFirst->CreateView(2, ZDrawSurface::SCREEN);
    m_pView1->EnablePostfilter();
    m_pOverlayCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rScopeCamera));
    ZGEOM::RefToPtr(m_rScopeGroup);
    m_pOverlayCamera->CameraListPri = 1000;
    m_pOverlayCamera->SetCameraRoot(m_rScopeGroup);
    m_pOverlayCamera->DeactivateCam();
    m_pOverlayCamera->CameraCon |= CAMERA_OVERLAY | CAMERA_FOG_DISABLED | CAMERA_DISABLE_GATES | CAMERA_NO_CLEAR;
    m_pView2->AddCamera(m_pOverlayCamera);
    m_pLogoCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rLogoCamera));
    ZGEOM::RefToPtr(m_rLogoGroup);
    m_pLogoCamera->CameraListPri = 1000;
    m_pLogoCamera->SetCameraRoot(m_rLogoGroup);
    m_pLogoCamera->DeactivateCam();
    m_pLogoCamera->CameraType = 5;
    m_pLogoCamera->CameraCon |= CAMERA_OVERLAY | CAMERA_FOG_DISABLED | CAMERA_DISABLE_GATES;
    m_pView3->AddCamera(m_pLogoCamera);
    int32 iCurrentLevel = GetCurrentLevelNum();
    SetCurrentLevel(iCurrentLevel, true);
    GetHM3GameData()->GetLevelLinking()->ClearSuitcase();
}

// 0x003b9734: CMainMenu::Command (112 bytes)
int32 CMainMenu::Command(ZMSG Msg, void *pData) {
    if (Msg == g_pEngineData->RegisterZMsg("ProfileLoaded", 0, 0, 0)) {
        OnProfileLoaded();
    }
    return 0;
}

// 0x003b97a4: CMainMenu::FrameUpdate (168 bytes)
void CMainMenu::FrameUpdate() {
    bool bIntroMovieDone = CComRead(g_pEngineData->GetGlobalCom(), "bHM3OpenMenuOpenMessageReceived");
    if (bIntroMovieDone) {
        m_pAnimCamera->ActivateCam();
        m_pOverlayCamera->ActivateCam();
        m_pLogoCamera->ActivateCam();
        DeactivateFrameUpdate();
    }
}

// 0x003b984c: ZSTDOBJPRIO::ZSTDOBJPRIO (56 bytes)
ZSTDOBJPRIO::ZSTDOBJPRIO(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_iDrawPriority = 7;
}

// 0x003b9884: ZSTDOBJPRIO::GetSortPriority (8 bytes)
uint8 ZSTDOBJPRIO::GetSortPriority() {
    return m_iDrawPriority;
}

// 0x003b988c: ZSTDOBJPRIO::CopyData (100 bytes)
void ZSTDOBJPRIO::CopyData(const ZGEOM *pSource) {
    ZGEOM::CopyData(pSource);
    if ((pSource->GetObjectId() & m_Mask) == m_Id) {
        m_iDrawPriority = static_cast<const ZSTDOBJPRIO *>(pSource)->m_iDrawPriority;
    }
}

// 0x003b98f0: __static_initialization_and_destruction_0 (928 bytes)

// 0x003b9c90: global constructors keyed to ZGROUP_MainMenu_ClassInfo (28 bytes)

// 0x003b9cac: global destructors keyed to ZGROUP_MainMenu_ClassInfo (28 bytes)

// 0x0046b260: CMainMenu::~CMainMenu (88 bytes)
CMainMenu::~CMainMenu() {}

// 0x0046b2b8: CMainMenu::~CMainMenu (104 bytes)

// 0x0046b320: ZSTDOBJPRIO::~ZSTDOBJPRIO (36 bytes)
ZSTDOBJPRIO::~ZSTDOBJPRIO() {}

// 0x0046b344: ZSTDOBJPRIO::~ZSTDOBJPRIO (52 bytes)

// 0x0046b378: CMainMenu::GetProperties (12 bytes)
const ZPropertyInfo &CMainMenu::GetProperties() const {
    return Info;
}

// 0x0046b384: ZSTDOBJPRIO::GetProperties (12 bytes)
const ZPropertyInfo &ZSTDOBJPRIO::GetProperties() const {
    return Info;
}

// 0x0046b390: ZSTDOBJPRIO::GetObjectId (12 bytes)
TypeID ZSTDOBJPRIO::GetObjectId() const {
    return m_Id;
}

// 0x0046b39c: ZSTDOBJPRIO::GetObjectIdAndMask (28 bytes)
void ZSTDOBJPRIO::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0046b3b8: ZSTDOBJPRIO::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSTDOBJPRIO::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

template void ZGeomValidator<ZSTDOBJPRIO>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0046b3d8: ZFactoryProducer<CMainMenu>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<CMainMenu>::Create(ZROUTCLASSINFO &);

// 0x0046b434: ZFactoryProducer<ZSTDOBJPRIO>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSTDOBJPRIO>::Create(ZGEOMCLASSINFO &);

// 0x0046b47c: znew_placement<ZSTDOBJPRIO, char const*, ZBaseGeom*> (48 bytes)
template ZSTDOBJPRIO *znew_placement<ZSTDOBJPRIO, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
