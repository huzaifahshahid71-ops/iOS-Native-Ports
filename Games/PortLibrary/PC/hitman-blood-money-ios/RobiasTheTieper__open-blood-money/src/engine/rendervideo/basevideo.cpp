#include "engine/rendervideo/basevideo.h"
#include "openblood/engine_types.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/enginedata/locale.h"
#include "engine/drawing/renderviewbase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/cconfiguration.h"
#include "openblood/crt.h"

TIMETYPE g_ttLastVideoEndTime = 0;

// 0x0023e3b4: ZBaseVideo::ZBaseVideo (100 bytes)
// The base player owns no resource yet; only the subtitle bookkeeping, the
// disabled-camera table and the empty name are set up here. The plain field
// stores keep the original's order.
ZBaseVideo::ZBaseVideo()
    : m_iNumSubtitles(0), m_iCurrentSubtitle(-1), m_pSubtitles(0),
      m_rtDisabledCameras(16, 0) {
    m_bInitialized = false;
    m_bEOF = false;
    m_lRemMaxFrameInterval = 0;
    m_szFileName[0] = 0;
}

// 0x0023e418: ZBaseVideo::~ZBaseVideo (216 bytes)
// Tear down the frame pacing, the subtitle list and the movie state the
// player turned on, and leave the time the last movie stopped for the
// systems that pace themselves against it.
ZBaseVideo::~ZBaseVideo() {
    if (m_lRemMaxFrameInterval)
        g_pSysInterface->WindowFirst->SetMaxFrameInterval(m_lRemMaxFrameInterval);
    if (m_pSubtitles) {
        delete[] m_pSubtitles;
        m_pSubtitles = 0;
    }
    g_pSysInterface->WindowFirst->m_bMovieRunning = false;
    if (g_pSysInterface->m_pSoundDll)
        g_pSysInterface->m_pSoundDll->Pause(false, true);
    // The copy is deliberate: the original keeps a TIMETYPE temporary here.
    g_ttLastVideoEndTime = TIMETYPE(g_pSysInterface->m_fActualTime);
}

// 0x0023e6a8: ZBaseVideo::SetFileNameRaw (60 bytes)
// The raw name is the stream path already resolved by the subclass; it is
// stored and then brought into the engine's own separator form.
void ZBaseVideo::SetFileNameRaw(const char *szFileName) {
    strcpy(m_szFileName, szFileName);
    NormalizeFilePath(m_szFileName);
}

// 0x0023e6e4: ZBaseVideo::NormalizeFilePath (192 bytes)
// Rewrite the path in place with forward slashes. The copy is built first
// because the rewritten text can never be longer than the original.
void ZBaseVideo::NormalizeFilePath(char *pszFilePath) {
    int32 iStrLen = strlen(pszFilePath);
    char *pszNorm = new char[iStrLen + 1];
    int32 i = 0;
    if (*pszFilePath) {
        char *pszSrc = pszFilePath;
        char *pszDest = pszNorm;
        while (*pszSrc) {
            if (*pszSrc != '\\')
                *pszDest = *pszSrc;
            else
                *pszDest = '/';
            pszSrc++;
            pszDest++;
            i++;
        }
    }
    pszNorm[i] = 0;
    strcpy(pszFilePath, pszNorm);
    if (pszNorm)
        delete[] pszNorm;
}

// 0x0023e7a4: ZBaseVideo::Init (152 bytes)
// The movie runs on the renderer's slowest allowed pacing, with the sound
// engine paused so its own stream is the only audio source.
void ZBaseVideo::Init() {
    m_lRemMaxFrameInterval = g_pSysInterface->WindowFirst->SetMaxFrameInterval(2);
    if (g_pSysInterface->m_pSoundDll) {
        g_pSysInterface->m_pSoundDll->Pause(true, true);
        g_pSysInterface->m_pSoundDll->InitAudioStream();
    }
    g_pSysInterface->WindowFirst->m_bMovieRunning = true;
}

// 0x0023e83c: ZBaseVideo::FindSubtitleCamera (216 bytes)
// The subtitle camera is the camera the level linked into the scene as
// "SubtitleWindow"; the player walks that group for the camera object.
ZCAMERA *ZBaseVideo::FindSubtitleCamera() const {
    REF rWindow = CComRead(g_pEngineData->GetSceneCom(), "SubtitleWindow");
    ZGEOM *pWindow = ZGEOM::RefToPtr(rWindow);
    if (pWindow) {
        ZBaseGeom *p = static_cast<ZGROUP *>(pWindow)->m_pGroupFirst;
        while (p) {
            if (IsGeomType<ZCAMERA>(p))
                return static_cast<ZCAMERA *>(p->m_pExtraGeom);
            p = p->Next();
        }
    }
    return 0;
}

// 0x0023e914: IsCameraInView (120 bytes)
// Walk the renderer's views until one reports the camera visible. A null view
// ends the list.
bool IsCameraInView(ZCAMERA *pCam) {
    int32 iView = 0;
    IView *pView;
    for (;;) {
        pView = g_pSysInterface->WindowFirst->GetViewByIndex(iView++);
        if (!pView)
            break;
        if (pView->IsCameraInView(pCam->m_pBaseGeom))
            return true;
    }
    return false;
}

// Camera control bits the subtitle window needs: it is drawn as an overlay,
// ignores the fog and the gate clipping, and is flagged as a subtitle window.
static const int32 CAMERA_SUBTITLE_WINDOW = 0x8000;

// 0x0023e98c: ZBaseVideo::OnBeginPlay (428 bytes)
// A movie takes over the cut-sequence rendering and hides every camera that
// is currently active, remembering them so OnEndPlay can restore the state.
// The subtitle camera is then pointed at the movie's own overlay and made the
// only camera of the first view unless it is already visible.
void ZBaseVideo::OnBeginPlay() {
    ZCAMERA *pCam = FindSubtitleCamera();
    g_pSysInterface->WindowFirst->m_lInCutSequence++;
    if (!pCam)
        return;
    for (int32 iView = 0;; iView++) {
        IView *pView = g_pSysInterface->WindowFirst->GetViewByIndex(iView);
        if (!pView)
            break;
        for (int32 iCamera = 0;; iCamera++) {
            ZCAMERA *pCamera = pView->GetCamera(iCamera);
            if (!pCamera)
                break;
            if (pCamera->CameraCon & CAMERA_ACTIVE) {
                pCamera->DeactivateCam();
                m_rtDisabledCameras.Add(pCamera->GetRef());
            }
        }
    }
    REF rValue = CComRead(g_pEngineData->GetSceneCom(), "SubtitleWindow");
    pCam->SetCameraRoot(rValue);
    pCam->CameraCon |= CAMERA_OVERLAY | CAMERA_FOG_DISABLED | CAMERA_DISABLE_GATES
        | CAMERA_SUBTITLE_WINDOW;
    pCam->ActivateCam();
    if (!IsCameraInView(pCam))
        g_pSysInterface->WindowFirst->GetViewByIndex(0)->AddCamera(pCam);
}

// 0x0023eb38: ZBaseVideo::OnEndPlay (528 bytes)
// Undo OnBeginPlay: drop the subtitle camera from the view, clear the overlay
// texts, restore every camera the movie disabled and give the cut sequence
// count back.
void ZBaseVideo::OnEndPlay() {
    g_pSysInterface->WindowFirst->m_lInCutSequence--;
    ZCAMERA *pCam = FindSubtitleCamera();
    if (pCam) {
        IView *pView = g_pSysInterface->WindowFirst->GetViewByIndex(0);
        pView->RemoveCamera(pCam);
    }
    ZCHAROBJ *pSubtitles = static_cast<ZCHAROBJ *>(
        ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "FMVSubtitles")));
    if (pSubtitles)
        pSubtitles->SetText("");
    ZGEOM *pOverlay = ZGEOM::RefToPtr(
        CComRead(g_pEngineData->GetSceneCom(), "FMVTextOverlay"));
    if (pOverlay) {
        ZBaseGeom *pBase = static_cast<ZGROUP *>(pOverlay)->m_pGroupFirst;
        while (pBase) {
            if (IsGeomType<ZCHAROBJ>(pBase))
                static_cast<ZCHAROBJ *>(pBase->m_pExtraGeom)->SetText("");
            pBase = pBase->Next();
        }
    }
    // The restore walk goes through the table's address so the REFTAB calls
    // dispatch virtually, as the original does; the guard is the address test
    // the original source wrote around the walk.
    if (&m_rtDisabledCameras) {
        RefRun RRun;
        (&m_rtDisabledCameras)->RunInitNxtRef(&RRun);
        REF rCam = (&m_rtDisabledCameras)->RunNxtRef(&RRun);
        while (RRun._RunPtr) {
            static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCam))->ActivateCam();
            rCam = (&m_rtDisabledCameras)->RunNxtRef(&RRun);
        }
    }
    m_rtDisabledCameras.Clear();
}

// Subtitle timing is stored in frames of a 30 Hz clip; the player's time unit
// is 1024 ticks per second, so a frame is 1/30 of a second.
static const float SUBTITLE_FRAME_TIME = 1.0f / 30.0f;

// 0x0023ed48: ZBaseVideo::SetSubtitleFolder (904 bytes)
// Read every subtitle of a locale folder. Each entry is named
// "<start frame>-<end frame>" inside the folder; the text is the entry key.
void ZBaseVideo::SetSubtitleFolder(const char *szFolder) {
    m_sSubtitleFolder = "";
    m_iCurrentSubtitle = -1;
    if (m_pSubtitles) {
        delete[] m_pSubtitles;
        m_pSubtitles = 0;
    }
    m_iNumSubtitles = 0;
    int32 iNumElems = g_pEngineData->m_pLocaleResources->GetNumElements(szFolder);
    if (iNumElems > 0) {
        m_pSubtitles = new SSubtitle[iNumElems];
        int32 iSubtitle = 0;
        for (int32 i = 0; i < iNumElems;) {
            Resource LocaleResource;
            g_pEngineData->m_pLocaleResources->GetElementResource(szFolder, i++, &LocaleResource);
            const char *szName = strrchr(LocaleResource.GetKey(), '/') + 1;
            if (strlen(szName) < 33) {
                const char *szDash = strchr(szName, '-');
                if (szDash && szDash <= szName + 31) {
                    char szNumber[32];
                    memcpy(szNumber, szName, szDash - szName);
                    szNumber[szDash - szName] = 0;
                    float fFrameStart = atof(szNumber);
                    float fFrameEnd = atof(szDash + 1);
                    if (fFrameEnd < fFrameStart)
                        continue;
                    m_pSubtitles[iSubtitle].tStart = fFrameStart * SUBTITLE_FRAME_TIME;
                    m_pSubtitles[iSubtitle].tEnd = fFrameEnd * SUBTITLE_FRAME_TIME;
                    strcpy(m_pSubtitles[iSubtitle].szName, szName);
                    iSubtitle++;
                }
            }
        }
        m_sSubtitleFolder = szFolder;
        m_iNumSubtitles = iSubtitle;
        ZGEOM *pSubtitles = ZGEOM::RefToPtr(
            CComRead(g_pEngineData->GetSceneCom(), "FMVSubtitles"));
        if (pSubtitles) {
            static_cast<ZWINOBJ *>(pSubtitles)->SetAlignment(ALIGNFLAG_BOTTOM | ALIGNFLAG_CENTER);
            static_cast<ZWINOBJ *>(pSubtitles)->SetPos(static_cast<float>(g_pSysInterface->m_lResolution[0] / 2), static_cast<float>(g_pSysInterface->m_lResolution[1] - 0x28), 0.0f);
            if (IsGeomType<ZLINEOBJ>(pSubtitles))
                static_cast<ZLINEOBJ *>(pSubtitles)->SetWidth(g_pSysInterface->m_lResolution[0] - 0x60);
        }
    }
}

// 0x0023f0d0: ZBaseVideo::UpdateSubtitles (1276 bytes)
void ZBaseVideo::UpdateSubtitles(const TIMETYPE &tCurrentTime) {
    ZCHAROBJ *pSubtitles = static_cast<ZCHAROBJ *>(
        ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "FMVSubtitles")));
    if (pSubtitles) {
        if (m_pSubtitles && CConfiguration::AreSubtitlesEnabled()) {
            if (m_iCurrentSubtitle >= 0
                && tCurrentTime > m_pSubtitles[m_iCurrentSubtitle].tEnd)
                pSubtitles->SetText("");
            if (m_iCurrentSubtitle + 1 < m_iNumSubtitles
                && tCurrentTime > m_pSubtitles[m_iCurrentSubtitle + 1].tStart) {
                m_iCurrentSubtitle++;
                pSubtitles->SetTextId(m_sSubtitleFolder,
                    m_pSubtitles[m_iCurrentSubtitle].szName);
            }
        } else
            pSubtitles->SetText("");
    }
    const TIMETYPE tDelay = 1.0f;
    const TIMETYPE tFadeIn = 1.0f;
    const TIMETYPE tDisplay = 4.0f;
    const TIMETYPE tFadeOut = 1.0f;
    const TIMETYPE tEnd = tDelay + tFadeIn + tDisplay + tFadeOut;
    ZWINGROUP *pOverlayFolder = static_cast<ZWINGROUP *>(
        ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "FMVTextOverlay")));
    if (!pOverlayFolder)
        return;
    char szOverlayResource[256];
    const char *pSlash = strrchr(m_szFileName, '/');
    const char *pBackslash = strrchr(m_szFileName, '\\');
    const char *pName = pBackslash < pSlash ? pSlash : pBackslash;
    sprintf(szOverlayResource, "/FMVSubtitles/DateOnAvi/%s", pName + 1);
    char *pDot = strchr(szOverlayResource, '.');
    if (pDot)
        *pDot = 0;
    if (!g_pEngineData->m_pLocaleResources->HasResource(szOverlayResource))
        return;
    TIMETYPE tTime = tCurrentTime - tDelay;
    float fVisibility = 1.0f;
    if (tTime < 0 || tTime > tEnd)
        fVisibility = 0.0f;
    else if (tTime < tFadeIn)
        fVisibility = static_cast<float>(tTime) / static_cast<float>(tFadeIn);
    else if (tTime > tFadeIn + tDisplay) {
        tTime -= tFadeIn + tDisplay;
        fVisibility -= static_cast<float>(tTime) / static_cast<float>(tFadeOut);
    }
    pOverlayFolder->SetPos(static_cast<float>(g_pSysInterface->m_lResolution[0] / 2),
        static_cast<float>(g_pSysInterface->m_lResolution[1]) * 0.6f, 0.0f);
    bool bFirst = true;
    ZBaseGeom *pBase = pOverlayFolder->m_pGroupFirst;
    while (pBase) {
        if (IsGeomType<ZCHAROBJ>(pBase)) {
            ZCHAROBJ *pChar = static_cast<ZCHAROBJ *>(pBase->m_pExtraGeom);
            if (fVisibility <= 0.0f) {
                pChar->SetText("");
            } else {
                pChar->SetTextId("", szOverlayResource);
                pChar->SetAlignment(ALIGNFLAG_CENTER);
                tTime -= tDelay;
                pChar->SetAlpha(fVisibility * 255.0f);
            }
            if (bFirst) {
                bFirst = false;
                fVisibility *= 0.3f;
            }
        }
        pBase = pBase->Next();
    }
}

// 0x0023f5cc: __static_initialization_and_destruction_0 (40 bytes)

// 0x0023f5f4: global constructors keyed to g_ttLastVideoEndTime (28 bytes)
