#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/fysix/ragdoll.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/animation/animation.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "openblood/crt.h"

void SetStaticShadowSampleHeightLimit(float fL);

static inline void FreePrimData(uint32 lPrimHandle) {
    ZPrimControlBase::Instance().FreePrimData(lPrimHandle);
}

static inline const char *GetGeomName(const ZBaseGeom *pBaseGeom) {
    const char *pName = pBaseGeom->m_Name;
    if (pName) {
        return pName;
    }
    return "<NONAME>";
}

// 0x00134b20: ZRender::ZRender (112 bytes)
ZRender::ZRender(long hInstance, void *ParenthWnd)
    : m_bFlipDisabled(false), m_bShadowMode(false), m_Camera(8, 0) {
    m_bMovieRunning = false;
    m_pDrawDebugRender = 0;
    Initialize(hInstance, ParenthWnd);
}

// 0x00134b90: ZRender::Initialize (420 bytes)
void ZRender::Initialize(long hInstance, void *ParenthWnd) {
    char *Data;
    m_bInitialized = false;
    m_lMaxFrameInterval = 1;
    m_MouseX = 0.0f;
    m_MouseY = 0.0f;
    m_MouseZ = 0.0f;
    m_ScrMouseX = 0;
    m_ScrMouseY = 0;
    m_bLeftMouseButtonDown = false;
    m_bMiddleMouseButtonDown = false;
    m_bRightMouseButtonDown = false;
    m_NxtLine = 10;
    m_RemNxtLine = 10;
    m_FPS = 60;
    m_bConsoleKey = false;
    m_lLockCount = 0;
    m_lInCutSequence = 0;
    m_fShowEditCursor = 0.0f;
    m_bEnable4_3CutOff = false;
    m_fFontSize[0] = 1.0f;
    m_fFontSize[1] = 1.0f;
    m_StatCounters.Clear();
    Bef = 0;
    Nxt = g_pSysInterface->WindowFirst;
    if (g_pSysInterface->WindowFirst) {
        g_pSysInterface->WindowFirst->Bef = this;
    }
    g_pSysInterface->WindowFirst = this;
    SubChain = 0;
    uint32 lLevelOfDetail = 1;
    if (g_pSysInterface->GetOption("LevelOfDetail", &Data)) {
        lLevelOfDetail = atoi(Data);
        lLevelOfDetail = lLevelOfDetail < 3 ? lLevelOfDetail : 1;
    }
    SetLOD(m_LODTableBackground, lLevelOfDetail, 7);
    g_pSysInterface->GetOption("DisableCharacterLOD", 0);
    SetLOD(m_LODTableCharacters, 4, 6);
    m_bLockCount = false;
    m_fLightMultiplier = 1.0f;
    m_bForceLightUpdate = false;
    m_bUseSWLight = false;
    m_pRenderDraw = 0;
    m_bWideScreen = false;
    m_bLetterBox = false;
    m_bSurroundGaming = false;
}

// 0x00134d34: ZRender::Close (56 bytes)
void ZRender::Close() {
    m_pRenderDraw->RemoveViewsUsingRender(this);
    m_bInitialized = false;
}

// 0x00134d6c: ZRender::LockDrawBaseGeomsBuffer (152 bytes)
uint32 ZRender::LockDrawBaseGeomsBuffer(void **pBuffer) {
    InvalidateDraw();
    m_pRenderDraw->Flush();
    m_lLockDrawBaseSize = m_pRenderDraw->GetLargestFreeBlock() - 0x32000;
    void *pMemory = m_pRenderDraw->Alloc(m_lLockDrawBaseSize, 0, 0);
    *pBuffer = pMemory;
    m_pLockDrawBaseMemory = pMemory;
    return m_lLockDrawBaseSize;
}

// 0x00134e04: ZRender::UnlockDrawBaseGeomsBuffer (60 bytes)
void ZRender::UnlockDrawBaseGeomsBuffer() {
    m_pRenderDraw->Free(m_pLockDrawBaseMemory, m_lLockDrawBaseSize);
    m_pLockDrawBaseMemory = 0;
}

// 0x00134e40: ZRender::SetWideScreen (12 bytes)
void ZRender::SetWideScreen(bool bWide) {
    m_bWideScreen = bWide;
}

// 0x00134e4c: ZRender::SetLetterBox (12 bytes)
void ZRender::SetLetterBox(bool bLetterBox) {
    m_bLetterBox = bLetterBox;
}

// 0x00134e58: ZRender::SetSurroundGaming (12 bytes)
void ZRender::SetSurroundGaming(bool bSurroundGaming) {
    m_bSurroundGaming = bSurroundGaming;
}

// 0x00134e64: ZRender::InvalidateDraw (40 bytes)
void ZRender::InvalidateDraw() {
    m_pRenderDraw->Flush();
}

// 0x00134e8c: ZRender::AllocateDrawBuffers (312 bytes)
void ZRender::AllocateDrawBuffers() {
    FreeDrawBuffers();
    if (!m_pRenderDraw->m_bInitialized) {
        m_pRenderDraw->Init();
        if (!FindView(0)) {
            if (&m_Camera) {
                RefRun run;
                (&m_Camera)->RunInitNxtRef(&run);
                REF rCamera = (&m_Camera)->RunNxtRef(&run);
                while (run._RunPtr) {
                    ZCAMERA *pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCamera));
                    if (pCamera) {
                        AddCameraToView(pCamera, 0);
                    }
                    rCamera = (&m_Camera)->RunNxtRef(&run);
                }
            }
        }
    }
    float fHeightLimit = CComRead(g_pEngineData->GetSceneCom(), "StaticShadowSampleHeightLimit");
    if (fHeightLimit < 100.0f) {
        fHeightLimit = 10000.0f;
    }
    SetStaticShadowSampleHeightLimit(fHeightLimit);
}

// 0x00134fc4: ZRender::FreeDrawBuffers (48 bytes)
void ZRender::FreeDrawBuffers() {
    if (m_pRenderDraw) {
        m_pRenderDraw->End();
    }
}

// 0x00134ff4: ZRender::~ZRender (116 bytes)
ZRender::~ZRender() {
    if (Bef) {
        Bef->Nxt = Nxt;
    } else {
        g_pSysInterface->WindowFirst = Nxt;
    }
    if (Nxt) {
        Nxt->Bef = Bef;
    }
    FreeDrawBuffers();
}

// 0x00135154: ZRender::SetLOD (152 bytes)
void ZRender::SetLOD(uint8 *pLODTable, uint32 lLOD, uint32 lMaxLOD) {
    static const float fLODRangeTables[5][8] = {
        { 0.5f, 1.0f, 2.0f, 4.0f, 8.0f, 16.0f, 32.0f, 128.0f },
        { 3.0f, 6.0f, 12.0f, 24.0f, 48.0f, 96.0f, 192.0f, 384.0f },
        { 6.0f, 12.0f, 24.0f, 48.0f, 96.0f, 192.0f, 384.0f, 384.0f },
        { 100000.0f, 100000.0f, 100000.0f, 100000.0f, 100000.0f, 100000.0f, 100000.0f, 100000.0f },
        { 3.0f, 8.0f, 12.0f, 24.0f, 48.0f, 96.0f, 192.0f, 384.0f }
    };
    const float *pRanges = fLODRangeTables[lLOD];
    uint32 lIndex = 0;
    while (lIndex < 256) {
        uint32 lDistance = lIndex + 1;
        float fDistance = static_cast<float>(lDistance);
        uint32 lLevel = 0;
        while (lLevel < 8) {
            if (fDistance <= pRanges[lLevel]) {
                pLODTable[lIndex] = lLevel;
                break;
            }
            lLevel++;
        }
        if (lMaxLOD < lLevel) {
            pLODTable[lIndex] = lMaxLOD;
        }
        lIndex = lDistance;
    }
}

// 0x001351ec: ZRender::SetEditCursor (28 bytes)
void ZRender::SetEditCursor(int OnOff) {
    m_fShowEditCursor = OnOff ? 1.0f : 0.0f;
}

// 0x00135208: ZRender::GetEditCursor (32 bytes)
int ZRender::GetEditCursor() {
    return m_fShowEditCursor != 0.0f;
}

// 0x00135228: ZRender::DrawMemory (8 bytes)
void ZRender::DrawMemory(uint32) {}

// 0x00135230: ZRender::InitCamera (48 bytes)
void ZRender::InitCamera(ZCAMERA *inCamera) {
    inCamera->Init(this);
}

// 0x00135260: ZRender::GetCamera (176 bytes)
REF ZRender::GetCamera(int32 lIndex) {
    if (&m_Camera) {
        RefRun run;
        (&m_Camera)->RunInitNxtRef(&run);
        REF rCamera = (&m_Camera)->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!ZGEOM::RefToPtr(rCamera)) {
                (&m_Camera)->RunDelRef(&run);
            }
            rCamera = (&m_Camera)->RunNxtRef(&run);
        }
    }
    return m_Camera.GetRefNr(lIndex);
}

// 0x00135310: ZRender::AddCamera (276 bytes)
void ZRender::AddCamera(ZCAMERA *inCamera, uint32 lViewId, float fPrio) {
    if (strcasecmp(GetGeomName(inCamera->m_pBaseGeom), "mousecamera") != 0) {
        inCamera->CameraListPri = static_cast<int32>(fPrio);
        if (!m_Camera.Exists(inCamera->GetRef())) {
            m_Camera.AddSort(inCamera->GetRef(), fPrio, 0);
            InitCamera(inCamera);
            if (m_pRenderDraw && m_pRenderDraw->m_bInitialized) {
                AddCameraToView(inCamera, lViewId);
            }
        }
    }
}

// 0x00135424: ZRender::AddCameraToView (420 bytes)
void ZRender::AddCameraToView(ZCAMERA *pCamera, uint32 lViewId) {
    IView *pIView = FindView(lViewId);
    if (!pIView) {
        uint32 lNrViewsX = 1;
        uint32 lNrViewsY = 1;
        uint32 lSizeX = g_pSysInterface->WindowFirst->GetSizeX();
        uint32 lSizeY = g_pSysInterface->WindowFirst->GetSizeY();
        for (uint32 y = 0; y != lNrViewsY; ++y) {
            for (uint32 x = 0; x != lNrViewsX; ++x) {
                uint32 ViewPort[4];
                ViewPort[0] = x * lSizeX / lNrViewsX;
                ViewPort[1] = y * lSizeY / lNrViewsY;
                ViewPort[2] = (x + 1) * lSizeX / lNrViewsX;
                ViewPort[3] = (y + 1) * lSizeY / lNrViewsY;
                pIView = CreateView(0, ZDrawSurface::SCREEN);
                pIView->EnablePostfilter();
                pIView->SetViewport(ViewPort);
                pIView->AddCamera(pCamera);
            }
        }
    } else {
        pIView->AddCamera(pCamera);
    }
}

// 0x001355c8: ZRender::CreateView (56 bytes)
IView *ZRender::CreateView(uint32 lViewId, ZDrawSurface::TARGET lTarget) {
    return m_pRenderDraw->CreateView(this, lViewId, lTarget);
}

// 0x00135600: ZRender::FindView (40 bytes)
IView *ZRender::FindView(uint32 lViewId) {
    return m_pRenderDraw->FindView(lViewId);
}

// 0x00135628: ZRender::GetViewByIndex (40 bytes)
IView *ZRender::GetViewByIndex(int32 iViewIndex) {
    return m_pRenderDraw->GetViewByIndex(iViewIndex);
}

// 0x00135650: ZRender::RemoveView (40 bytes)
bool ZRender::RemoveView(IView *pIView) {
    return m_pRenderDraw->RemoveView(pIView);
}

// 0x00135678: ZRender::RemoveCamera (164 bytes)
void ZRender::RemoveCamera(ZCAMERA *inCamera, uint32 lViewId) {
    if (m_Camera.Exists(inCamera->GetRef())) {
        m_Camera.Remove(inCamera->GetRef());
        IView *pView = FindView(lViewId);
        if (pView) {
            pView->RemoveCamera(inCamera);
        }
    }
}

// 0x0013571c: ZRender::RemoveCameras (24 bytes)
void ZRender::RemoveCameras() {
    m_Camera.Clear();
}

// 0x00135734: ZRender::ChkCamera (56 bytes)
bool ZRender::ChkCamera(ZCAMERA *inCamera) const {
    return m_Camera.Exists(inCamera->GetRef());
}

// 0x0013576c: ZRender::SetCameraPrio (148 bytes)
void ZRender::SetCameraPrio(ZCAMERA *pCamera, float fPrio) {
    if (m_Camera.Exists(pCamera->GetRef())) {
        REF *pRef = m_Camera.Find(pCamera->GetRef());
        if (pRef) {
            m_Camera.SetSortNr(pRef, fPrio);
        }
    }
}

// 0x00135800: ZRender::GetMouse (20 bytes)
void ZRender::GetMouse(float *MousePos) const {
    *MousePos = m_MouseX;
    MousePos[1] = m_MouseY;
}

// 0x00135814: ZRender::GetMouse3D (28 bytes)
void ZRender::GetMouse3D(float *MousePos) const {
    *MousePos = m_MouseX;
    MousePos[1] = m_MouseY;
    MousePos[2] = m_MouseZ;
}

// 0x00135830: ZRender::GetMouseButtons (28 bytes)
void ZRender::GetMouseButtons(bool &bLeft, bool &bMiddle, bool &bRight) const {
    bLeft = m_bLeftMouseButtonDown;
    bMiddle = m_bMiddleMouseButtonDown;
    bRight = m_bRightMouseButtonDown;
}

// 0x0013584c: ZRender::GetSizeX (8 bytes)
int ZRender::GetSizeX() const {
    return m_Size[0];
}

// 0x00135854: ZRender::GetSizeY (8 bytes)
int ZRender::GetSizeY() const {
    return m_Size[1];
}

// 0x0013585c: ZRender::SetSize (12 bytes)
void ZRender::SetSize(int32 SizeX, int32 SizeY) {
    m_Size[0] = SizeX;
    m_Size[1] = SizeY;
}

// 0x00135868: ZRender::ConsoleDrawEnabled (8 bytes)
// The shipping build reports console drawing as unavailable, which also keeps
// the text and memory display overlays disabled.
bool ZRender::ConsoleDrawEnabled() const {
    return false;
}

// 0x00135870: ZRender::TextDisplayEnabled (32 bytes)
// Debug text is disabled in the shipping build. The console-draw query is
// still performed before the constant false result, as in the original.
bool ZRender::TextDisplayEnabled() const {
    ConsoleDrawEnabled();
    return false;
}

// 0x00135890: ZRender::MemoryDisplayEnabled (92 bytes)
bool ZRender::MemoryDisplayEnabled() const {
    if (ConsoleDrawEnabled()) {
        return false;
    }
    if (TextDisplayEnabled()) {
        if (g_pSysInterface->m_bDisplayMemory) {
            return true;
        }
    }
    return false;
}

// 0x001358ec: ZRender::UpdateCameras (92 bytes)
void ZRender::UpdateCameras() {
    m_pRenderDraw->BeginFrame();
    m_pRenderDraw->Update(this);
    m_pRenderDraw->EndFrame();
}

// 0x00135948: ZRender::SetMaxFrameInterval (12 bytes)
uint32 ZRender::SetMaxFrameInterval(uint32 lMaxFrameInterval) {
    uint32 lPrevious = m_lMaxFrameInterval;
    m_lMaxFrameInterval = lMaxFrameInterval;
    return lPrevious;
}

// 0x00135954: ZRender::Update (448 bytes)
void ZRender::Update() {
    if (!g_pSysInterface->m_bInitialized || !m_bInitialized || !g_pRenderDll->m_pPrimBuffer)
        return;
    m_lTriangleCount = 0;
    m_lStripCount = 0;
    m_lTriangleCountBones = 0;
    m_lSpriteCount = 0;
    m_lPrimitiveCount = 0;
    m_lSubPrimitiveCount = 0;
    m_lTextureCount = 0;
    m_lTextureSize = 0;
    m_lBoneCount = 0;
    m_lSubBoneCount = 0;
    if (BeginScene()) {
        UpdateCameras();
        if (g_pEngineData->m_AnimationManager && g_pEngineData->m_AnimationManager->m_Cache)
            g_pEngineData->m_AnimationManager->m_Cache->Update();
        if (TextDisplayEnabled()) {
            for (int32 line = m_NxtLine; line < m_RemNxtLine; ++line)
                UPlotFNxt(" ");
            PlotStatCounters(GetTextSizeY() - 1);
        }
        m_RemNxtLine = m_NxtLine;
        m_NxtLine = 10;
        UpdateShortCuts();
        EndScene();
    }
    if (!m_bFlipDisabled)
        Flip();
    m_StatCounters.Clear();
}

// 0x00135b14: ZRender::BeginScene (108 bytes)
bool ZRender::BeginScene() {
    g_pSysInterface->m_lFrameCount++;
    if (m_pRenderDraw->ShouldFlush()) {
        m_pRenderDraw->Flush();
    }
    return true;
}

// 0x00135b80: ZRender::GetLetterSizeX (16 bytes)
float ZRender::GetLetterSizeX() const {
    return 1.0f;
}

// 0x00135b90: ZRender::GetLetterSizeY (16 bytes)
float ZRender::GetLetterSizeY() const {
    return 1.0f;
}

// 0x00135ba0: ZRender::GetTextSizeX (96 bytes)
int32 ZRender::GetTextSizeX() const {
    return static_cast<int32>(static_cast<float>(GetSizeX()) / GetLetterSizeX());
}

// 0x00135c00: ZRender::GetTextSizeY (96 bytes)
int32 ZRender::GetTextSizeY() const {
    return static_cast<int32>(static_cast<float>(GetSizeY()) / GetLetterSizeY());
}

// 0x00135c60: ZRender::PixelAspectXY (16 bytes)
float ZRender::PixelAspectXY() const {
    return 1.0f;
}

// 0x00135c70: ZRender::UPlotF (8 bytes)
void ZRender::UPlotF(int32 XPos, int32 YPos, const char *str) {}

// 0x00135c78: ZRender::SetFontSize (56 bytes)
void ZRender::SetFontSize(const float *fFontSize) {
    if (fFontSize[0] <= 0.0f || fFontSize[1] <= 0.0f) {
        return;
    }
    v2copy(m_fFontSize, fFontSize);
}

// 0x00135cb0: ZRender::GetFontSize (20 bytes)
void ZRender::GetFontSize(float *fFontSize) const {
    v2copy(fFontSize, m_fFontSize);
}

// 0x00135cc4: ZRender::UPlotFNxt (56 bytes)
void ZRender::UPlotFNxt(const char *str) {
    UPlotF(0, m_NxtLine++, str);
}

// 0x00135cfc: ZRender::ForceAllLeave (40 bytes)
void ZRender::ForceAllLeave() {
    m_pRenderDraw->Invalidate();
}

// 0x00135d24: ZRender::RemoveBaseGeom (40 bytes)
void ZRender::RemoveBaseGeom(ZBaseGeom *pBaseGeom) {
    m_pRenderDraw->RemoveBaseGeom(pBaseGeom, true);
}

// 0x00135d4c: ZRender::UpdateBaseGeom (40 bytes)
void ZRender::UpdateBaseGeom(ZBaseGeom *pBaseGeom) {
    m_pRenderDraw->UpdateBaseGeom(pBaseGeom);
}

// 0x00135d74: ZRender::ChangePrim (40 bytes)
void ZRender::ChangePrim(ZBaseGeom *pBaseGeom, uint32 lPrim) {
    m_pRenderDraw->ChangePrim(pBaseGeom, lPrim);
}

// 0x00135d9c: ZRenderBaseDll::ZRenderBaseDll (264 bytes)
ZRenderBaseDll::ZRenderBaseDll() : m_rtSceneStack(8, 7) {
    m_pRagdollContainer = 0;
    m_lSceneDepth = -1;
    SetTextureLevel(0);
    m_lActiveAxis = 0;
    m_pPrimControl = 0;
    m_pPrimBuffer = 0;
    m_fGammaValue = 1.0f;
    m_fPostFilterLOD = 2.0f;
    m_lBackColor = 0xff202030;
    m_bTrilinearFiltering = true;
    m_bDisableVSync = true;
    m_pPrimBufferEnd = 0;
    m_pTexturePack = 0;
    m_pTextureBuffer = 0;
    m_pMaterialPack = 0;
    m_pMaterialBuffer = 0;
    m_pCurrentPrimBuffer = 0;
    m_pCurrentPrimBufferBack = 0;
    m_pCurrentTextureBuffer = 0;
    m_pTexCon = 0;
    m_bTextureCompression = false;
    m_bDisableWBuffer = false;
    m_bDisableMultiTexture = false;
    m_bDisableHWTnL = false;
    m_bDisableEMBM = false;
    m_bEnableTripleBuffering = false;
    m_bDisableNVExt = false;
    m_bStereoView = false;
    m_lAntialias = 0;
    m_lAnisotropy = 0;
    m_bDisableDXT = false;
    m_bDisablePAL = false;
    m_bDebugVideo = false;
    m_bShowFrameRate = false;
    m_fShowULL = 0.0f;
    m_bLightDynamicHW = false;
    m_lFadeEndColor = 0;
    m_bFadeInPopScene = false;
}

// 0x00135ea4: ZRenderBaseDll::~ZRenderBaseDll (140 bytes)
ZRenderBaseDll::~ZRenderBaseDll() {
    if (m_pPrimControl) {
        delete m_pPrimControl;
    }
    if (m_pPrimBuffer) {
        delete m_pPrimBuffer;
    }
    if (m_pTextureBuffer) {
        delete m_pTextureBuffer;
    }
    SetTextureLevel(-1);
}

// 0x00135f30: ZRenderBaseDll::~ZRenderBaseDll (140 bytes)

// 0x00135fbc: ZRenderBaseDll::~ZRenderBaseDll (144 bytes)

// 0x0013604c: ZRenderBaseDll::ParseOptions (784 bytes)
void ZRenderBaseDll::ParseOptions() {
    char *pszArgs;
    if (g_pSysInterface->GetOption("Anisotropy", &pszArgs)) {
        m_lAnisotropy = atol(pszArgs);
        if (m_lAnisotropy >= 3) {
            m_lAnisotropy = 2;
        }
        if (m_lAnisotropy == 1) {
            m_lAnisotropy = 2;
        }
    }
    if (g_pSysInterface->GetOption("Antialias", &pszArgs)) {
        m_lAntialias = atol(pszArgs);
    }
    if (g_pSysInterface->GetOption("DebugVideo", &pszArgs)) {
        m_bDebugVideo = true;
    }
    if (g_pSysInterface->GetOption("DisableDXT", &pszArgs)) {
        m_bDisableDXT = true;
    }
    if (g_pSysInterface->GetOption("DisableHWTnL", &pszArgs)) {
        bool bDisable = true;
        if (*pszArgs) {
            bDisable = atol(pszArgs) != 0;
        }
        m_bDisableHWTnL = bDisable;
    }
    if (g_pSysInterface->GetOption("DisableMultiTexture", &pszArgs)) {
        m_bDisableMultiTexture = true;
    }
    if (g_pSysInterface->GetOption("DisableNVExt", &pszArgs)) {
        m_bDisableNVExt = true;
    }
    if (g_pSysInterface->GetOption("DisablePAL", &pszArgs)) {
        m_bDisablePAL = true;
    }
    if (g_pSysInterface->GetOption("EnableVSync", &pszArgs)) {
        m_bDisableVSync = true;
    }
    if (g_pSysInterface->GetOption("DisableWBuffer", &pszArgs)) {
        m_bDisableWBuffer = true;
    }
    if (g_pSysInterface->GetOption("DisableEMBM", &pszArgs)) {
        m_bDisableEMBM = true;
    }
    if (g_pSysInterface->GetOption("EnableTripleBuffering", &pszArgs)) {
        m_bEnableTripleBuffering = true;
    }
    if (g_pSysInterface->GetOption("GammaValue", &pszArgs)) {
        m_fGammaValue = static_cast<float>(atof(pszArgs));
    }
    if (g_pSysInterface->GetOption("ShowFrameRate", &pszArgs)) {
        m_bShowFrameRate = true;
    }
    if (g_pSysInterface->GetOption("PostFilterLOD", &pszArgs)) {
        m_fPostFilterLOD = static_cast<float>(atol(pszArgs));
    }
    if (g_pSysInterface->GetOption("StereoView", &pszArgs)) {
        m_bStereoView = true;
    }
    if (g_pSysInterface->GetOption("DisableTrilinearFiltering", &pszArgs)) {
        m_bTrilinearFiltering = false;
    }
    if (!striwcmp(g_pSysInterface->m_sProjectPath, "*Hitman2*")) {
        m_bLightDynamicHW = true;
    }
}

// 0x0013635c: ZRenderBaseDll::Init (36 bytes)
void ZRenderBaseDll::Init() {
    ParseOptions();
}

// 0x00136380: ZRenderBaseDll::ExchangeObject (372 bytes)
void ZRenderBaseDll::ExchangeObject(ISerializerStream &stream) {
    char *pRunTimePrims = m_pPrimBuffer + reinterpret_cast<const SPrimBufferHeader *>(m_pPrimBuffer)->lUsedSize;
    uint32 lExchangedLength = m_pCurrentPrimBuffer - pRunTimePrims;
    stream.Exchange("lRunTimePrimsLength", lExchangedLength);
    uint32 lRunTimePrimsLength = lExchangedLength;
    m_pCurrentPrimBuffer = pRunTimePrims + lRunTimePrimsLength;
    if (lRunTimePrimsLength != 0) {
        stream.ExchangeRaw(stream.GetToken("RunTimePrims"), pRunTimePrims, lRunTimePrimsLength);
    }
    uint32 lFirstHandle = reinterpret_cast<const SPrimBufferHeader *>(m_pPrimBuffer)->lNumHandles;
    stream.Exchange("firstHandle", lFirstHandle);
    uint32 lHandleCount = g_lPrimHandleToPointerFreeFront - lFirstHandle;
    stream.Exchange("handleCount", lHandleCount);
    g_lPrimHandleToPointerFreeFront = lFirstHandle + lHandleCount;
    for (uint32 lHandle = lFirstHandle; lHandle < lFirstHandle + lHandleCount; lHandle++) {
        uintptr lOffset = reinterpret_cast<uintptr>(g_apPrimHandleToPointerTable[lHandle]) - reinterpret_cast<uintptr>(m_pPrimBuffer);
        stream.Exchange("offset", lOffset);
        lOffset += reinterpret_cast<uintptr>(m_pPrimBuffer);
        g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(lOffset);
    }
}

// 0x001364f4: ZRenderBaseDll::CleanupBeforeCloseDown (8 bytes)
bool ZRenderBaseDll::CleanupBeforeCloseDown() {
    return false;
}

// 0x001364fc: ZRenderBaseDll::Cleanup (112 bytes)
void ZRenderBaseDll::Cleanup() {
    if (m_pPrimBuffer) {
        delete m_pPrimBuffer;
    }
    m_pPrimBuffer = 0;
    if (m_pPrimControl) {
        delete m_pPrimControl;
    }
    m_pPrimControl = 0;
    if (m_pTextureBuffer) {
        delete m_pTextureBuffer;
    }
    m_pTextureBuffer = 0;
}

// 0x0013656c: ZRenderBaseDll::InitTexturePack (56 bytes)
void ZRenderBaseDll::InitTexturePack() {
    if (m_pTextureBuffer) {
        delete m_pTextureBuffer;
    }
    m_pTextureBuffer = 0;
}

// 0x001365a4: ZRenderBaseDll::InitPrimPack (56 bytes)
void ZRenderBaseDll::InitPrimPack() {
    if (m_pPrimBuffer) {
        delete m_pPrimBuffer;
    }
    m_pPrimBuffer = 0;
}

// 0x001365dc: ZRenderBaseDll::InitMaterialPack (8 bytes)
void ZRenderBaseDll::InitMaterialPack() {}

// 0x001365e4: ZRenderBaseDll::CompactPrimBuffer (2248 bytes)
uint32 ZRenderBaseDll::CompactPrimBuffer(void *pPrimBuffer, uint32 lPrimBufferSize) {
    char *pOrgPrimBuffer;
    uint32 lPrimTextures[128];
    if (g_lPrimToFreeCount == 0) {
        return lPrimBufferSize;
    }
    pOrgPrimBuffer = m_pPrimBuffer;
    m_pPrimBuffer = static_cast<char *>(pPrimBuffer);
    g_pPrimHandleTable = reinterpret_cast<SHandleTableEntry *>(m_pPrimBuffer + static_cast<SPrimBufferHeader *>(pPrimBuffer)->lHandleTableOffset);
    memset(g_apPrimHandleToPointerTable, 0, sizeof(g_apPrimHandleToPointerTable));
    g_lPrimHandleToPointerCount = static_cast<SPrimBufferHeader *>(pPrimBuffer)->lNumHandles;
    for (uint32 lHandle = 0; lHandle < g_lPrimHandleToPointerCount; lHandle++) {
        if (g_pPrimHandleTable[lHandle].lRefCount) {
            g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(m_pPrimBuffer + g_pPrimHandleTable[lHandle].lOffset);
        }
    }
    for (uint32 i = 0; i < g_lPrimToFreeCount; i++) {
        uint32 lPrim = g_lPrimToFreeList[i];
        switch (ResolvePrim(lPrim)->lType) {
        case PRIMTYPE_STRIPS:
        case PRIMTYPE_STRIPS_DOT3: {
            bool bFirst = true;
            uint32 hStrip = lPrim;
            while (hStrip) {
                const SPrimStripsPS2 *pPrim = static_cast<const SPrimStripsPS2 *>(ResolvePrim(hStrip));
                if (bFirst) {
                    FreePrimData(pPrim->lTempHeader);
                }
                if (pPrim->lDrawMode & PRIMDRAWMODE_SHARED_VERTICES) {
                    FreePrimData(pPrim->lColors);
                } else {
                    FreePrimData(pPrim->lVertices);
                    FreePrimData(pPrim->lColors);
                    FreePrimData(pPrim->lKeys);
                    FreePrimData(pPrim->lInsideCheckData);
                    FreePrimData(pPrim->lUVCds);
                    uint32 lPrimChunks = pPrim->lPrimChunks;
                    FreePrimData(reinterpret_cast<const ZPrimChunk *>(ResolvePrim(lPrimChunks))->m_lLengths);
                    FreePrimData(lPrimChunks);
                    if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
                        const SPrimStripsDot3PS2 *pDot3 = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
                        FreePrimData(pDot3->lTangents);
                        FreePrimData(pDot3->lBiNormals);
                    }
                }
                FreeTextureData(pPrim->lTextureId);
                FreePrimData(hStrip);
                bFirst = false;
                hStrip = pPrim->lNextPrim;
            }
            break;
        }
        case PRIMTYPE_BONE_STRIPS: {
            uint32 hStrip = lPrim;
            bool bFirst = true;
            while (hStrip) {
                const SPrimStripsPS2 *pPrim = static_cast<const SPrimStripsPS2 *>(ResolvePrim(hStrip));
                if (pPrim->lPackType == PRIMPACK_RIGID_BONE) {
                    if (bFirst) {
                        FreePrimData(pPrim->lTempHeader);
                    } else {
                        if (pPrim->lDrawMode & PRIMDRAWMODE_SHARED_VERTICES) {
                            FreePrimData(pPrim->lColors);
                        } else {
                            FreePrimData(pPrim->lVertices);
                            FreePrimData(pPrim->lColors);
                            if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
                                const SPrimStripsDot3PS2 *pDot3 = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
                                FreePrimData(pDot3->lTangents);
                                FreePrimData(pDot3->lBiNormals);
                            }
                            FreePrimData(pPrim->lKeys);
                            FreePrimData(pPrim->lInsideCheckData);
                        }
                    }
                } else {
                    if (bFirst) {
                        FreePrimData(pPrim->lTempHeader);
                    }
                    FreePrimData(pPrim->lVertices);
                    FreePrimData(pPrim->lColors);
                    FreePrimData(pPrim->lKeys);
                    FreePrimData(pPrim->lInsideCheckData);
                    FreePrimData(pPrim->lUVCds);
                    uint32 lPrimChunks = pPrim->lPrimChunks;
                    const ZPrimChunkBones *pChunk = reinterpret_cast<const ZPrimChunkBones *>(ResolvePrim(lPrimChunks));
                    FreePrimData(pChunk->m_lLengths);
                    FreePrimData(pChunk->m_lWeights);
                    FreePrimData(lPrimChunks);
                }
                if (pPrim->lType == PRIMTYPE_BONE_STRIPS) {
                    const SPrimBoneStripsPS2 *pBones = static_cast<const SPrimBoneStripsPS2 *>(ResolvePrim(hStrip));
                    if (bFirst) {
                        FreePrimData(pBones->lLocalBonesQuats);
                        FreePrimData(pBones->lLocalBones);
                        FreePrimData(pBones->lGlobalBones);
                        FreePrimData(pBones->lParentBones);
                        FreePrimData(pBones->lInvertGlobalBones);
                        FreePrimData(pBones->lConvBones);
                        FreePrimData(pBones->lBoneDefinitions);
                        FreePrimData(pBones->lBoneIdToIndexLookup);
                        FreePrimData(pBones->lBoneIdToIndexLookup2);
                        FreePrimData(pBones->lBoneIndexToIdLookup2);
                        FreePrimData(pBones->lBoneIdToPosLookup);
                        FreePrimData(pBones->lParentLookup);
                        FreePrimData(pBones->lVariantArray);
                        FreePrimData(pBones->lBonePoseHeader);
                        FreePrimData(pBones->lCopyBones);
                    }
                    FreePrimData(pBones->lVU1Weights);
                }
                FreeTextureData(pPrim->lTextureId);
                bFirst = false;
                FreePrimData(hStrip);
                hStrip = pPrim->lNextPrim;
            }
            break;
        }
        case PRIMTYPE_LIGHT:
            break;
        default:
            ZDebugBreak();
            break;
        }
    }
    uint32 lHandleCount = static_cast<SPrimBufferHeader *>(pPrimBuffer)->lNumHandles;
    uint32 lOffset = 0;
    for (uint32 lHandle = 0; lHandle < lHandleCount; lHandle++) {
        SHandleTableEntry &Entry = g_pPrimHandleTable[lHandle];
        if (Entry.lRefCount) {
#if defined(OPENBLOOD_TARGET_PS2)
            memcpy(m_pPrimBuffer + lOffset, m_pPrimBuffer + Entry.lOffset, Entry.lSize);
#else
            memmove(m_pPrimBuffer + lOffset, m_pPrimBuffer + Entry.lOffset, Entry.lSize);
#endif
            Entry.lOffset = lOffset;
            lOffset += Entry.lSize;
        }
    }
    static_cast<SPrimBufferHeader *>(pPrimBuffer)->lHandleTableOffset = lOffset;
    uint32 lHandleTableSize = lHandleCount * sizeof(SHandleTableEntry);
#if defined(OPENBLOOD_TARGET_PS2)
    memcpy(m_pPrimBuffer + lOffset, g_pPrimHandleTable, lHandleTableSize);
#else
    memmove(m_pPrimBuffer + lOffset, g_pPrimHandleTable, lHandleTableSize);
#endif
    lOffset += lHandleTableSize;
    static_cast<SPrimBufferHeader *>(pPrimBuffer)->lUsedSize = lOffset;
    g_pPrimHandleTable = 0;
    m_pPrimBuffer = pOrgPrimBuffer;
    g_lPrimToFreeCount = 0;
    return lOffset;
}

// 0x00136eac: ZRenderBaseDll::InstallPrimBuffer (276 bytes)
void ZRenderBaseDll::InstallPrimBuffer(void *pPrimBuffer, uint32 lAllocatedPrimBufferSize) {
    if (m_pPrimBuffer) {
        delete m_pPrimBuffer;
    }
    char *pBuffer = static_cast<char *>(pPrimBuffer);
    const SPrimBufferHeader *pHeader = static_cast<const SPrimBufferHeader *>(pPrimBuffer);
    m_pPrimBuffer = pBuffer;
    m_pPrimBufferEnd = pBuffer + lAllocatedPrimBufferSize;
    m_pCurrentPrimBuffer = pBuffer + pHeader->lUsedSize;
    m_pCurrentPrimBufferBack = pBuffer + lAllocatedPrimBufferSize;
    g_pPrimHandleTable = reinterpret_cast<SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    memset(g_apPrimHandleToPointerTable, 0, sizeof(g_apPrimHandleToPointerTable));
    uint32 lNumHandles = pHeader->lNumHandles;
    g_lPrimHandleToPointerCount = lNumHandles;
    g_lPrimHandleToPointerFreeFront = lNumHandles;
    g_lPrimHandleToPointerFreeBack = 0x9fff;
    for (uint32 lHandle = 0; lHandle < g_lPrimHandleToPointerCount; lHandle++) {
        if (g_pPrimHandleTable[lHandle].lRefCount) {
            g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(m_pPrimBuffer + g_pPrimHandleTable[lHandle].lOffset);
        }
    }
    g_apPrimHandleToPointerTable[0] = 0;
    g_pPrimHandleTable = 0;
}

// 0x00136fc0: ZRenderBaseDll::GetTexture (40 bytes)
ZTextureBase *ZRenderBaseDll::GetTexture(uint32 lTextureId) {
    return m_pTexCon->GetTexture(lTextureId, 0);
}

// 0x00136fe8: ZRenderBaseDll::InstallTextureBuffer (100 bytes)
void ZRenderBaseDll::InstallTextureBuffer(void *pTextureBuffer, uint32 lAllocatedTextureBufferSize) {
    if (m_pTextureBuffer) {
        delete m_pTextureBuffer;
    }
    char *pBuffer = static_cast<char *>(pTextureBuffer);
    const ZTextureBufferHeader *pHeader = static_cast<const ZTextureBufferHeader *>(pTextureBuffer);
    m_pTextureBuffer = pBuffer;
    m_pTextureBufferEnd = pBuffer + lAllocatedTextureBufferSize;
    m_pCurrentTextureBuffer = pBuffer + pHeader->lUsedSize;
}

// 0x0013704c: ZRenderBaseDll::InstallMaterialBuffer (8 bytes)
void ZRenderBaseDll::InstallMaterialBuffer(void *pMaterialBuffer, uint32 lMaterialBufferSize, uint32 lAllocatedMaterialBufferSize) {}

// 0x00137054: ZRenderBaseDll::FinalizeTextureBuffer (8 bytes)
// InstallTextureBuffer already leaves the texture buffer in its final state on
// this renderer, so the original body returns immediately. The mangled symbol
// is the non-const member form despite the debug export's const this.
void ZRenderBaseDll::FinalizeTextureBuffer() {}

// 0x0013705c: ZRenderBaseDll::CalcTextureBufferLength (8 bytes)
// This renderer keeps no texture bounce buffer of its own, so there is no
// length to report. The mangled symbol is the non-const member form despite the
// debug export's const this.
uint32 ZRenderBaseDll::CalcTextureBufferLength() {
    return 0;
}

// 0x00137064: ZRenderBaseDll::CalcTextureBuffer (8 bytes)
void *ZRenderBaseDll::CalcTextureBuffer() { return 0; }

// 0x0013706c: ZRenderBaseDll::SetActiveAxis (8 bytes)
void ZRenderBaseDll::SetActiveAxis(uint32 lActiveAxis) { m_lActiveAxis = lActiveAxis; }

// 0x00137074: ZRenderBaseDll::PushScene (68 bytes)
void ZRenderBaseDll::PushScene(const char *pszName) {
    InitBoneModifier();
    SetTextureLevel(m_lSceneDepth + 1);
}

// 0x001370b8: ZRenderBaseDll::PopScene (164 bytes)
void ZRenderBaseDll::PopScene() {
    if (m_pRagdollContainer) {
        delete m_pRagdollContainer;
    }
    m_pRagdollContainer = 0;
    if (m_bFadeInPopScene) {
        g_pSysInterface->WindowFirst->FadeScreen(m_fFadeTime, m_lFadeEndColor);
    }
    ZRender *pRender = g_pSysInterface->WindowFirst;
    if (pRender) {
        pRender->m_lMaxFrameInterval = 1;
    }
    m_bFadeInPopScene = false;
    SetTextureLevel(m_lSceneDepth - 1);
}

// 0x0013715c: ZRenderBaseDll::SetPopSceneFade (40 bytes)
void ZRenderBaseDll::SetPopSceneFade(float fFadeTime, uint32 lFadeColor) {
    m_lFadeEndColor = lFadeColor;
    m_fFadeTime = fFadeTime;
    if (fFadeTime != 0.0f) {
        m_bFadeInPopScene = true;
    } else {
        m_bFadeInPopScene = false;
    }
}

// 0x00137184: ZRenderBaseDll::SetTextureLevel (8 bytes)
void ZRenderBaseDll::SetTextureLevel(int32 lSceneDepth) {}

// 0x0013718c: ZRenderBaseDll::GetTextureData (12 bytes)
const void *ZRenderBaseDll::GetTextureData(uint32 lTextureId) {
    ZDebugBreak();
    return 0;
}

// 0x00137198: ZRenderBaseDll::CreateBoneModifier (68 bytes)
ZBoneModifyBase *ZRenderBaseDll::CreateBoneModifier(uint32 lNrBones) {
    return new ZBoneModifyBase(lNrBones);
}

// 0x001371dc: ZRenderBaseDll::InitBoneModifier (76 bytes)
void ZRenderBaseDll::InitBoneModifier() {
    if (m_pRagdollContainer) {
        ZDebugBreak();
    }
    m_pRagdollContainer = new ZRagdollContainer();
}

// 0x00137228: ZRenderBaseDll::GetRagdollContainer (8 bytes)
ZRagdollContainer *ZRenderBaseDll::GetRagdollContainer() {
    return m_pRagdollContainer;
}

// 0x0043b520: ZRender::CrashClose (36 bytes)
void ZRender::CrashClose() {
    Close();
}

// 0x0043b544: ZRender::ShadowMode (8 bytes)
bool ZRender::ShadowMode() const {
    return m_bShadowMode;
}

// 0x0043b54c: ZRender::SetCopyToFrontAlpha (8 bytes)
void ZRender::SetCopyToFrontAlpha(uint32 lAlpha) {}

// 0x0043b554: ZRender::GetDrawBase (8 bytes)
ZRenderDrawBase *ZRender::GetDrawBase() {
    return m_pRenderDraw;
}

// 0x0043b55c: ZRender::EndScene (8 bytes)
bool ZRender::EndScene() { return true; }

// 0x0043b564: ZRender::FadeScreen (8 bytes)
void ZRender::FadeScreen(float fTime, uint32 lColor) {}

// 0x0043b56c: ZRender::CopyFrontToBack (8 bytes)
void ZRender::CopyFrontToBack() {}

// 0x0043b574: ZRender::GetClippedPrimTriangles (8 bytes)
void ZRender::GetClippedPrimTriangles(REFTAB *prtTriangles, uint32 lNrClipPlanes, float *pClipPlanes, uint32 lPrim, const float *m0, const float *p0, ZCAMERA *pCamera, ZBoneModifyBase *pBoneModify) {}

// 0x0043b57c: ZRender::DrawMemory (8 bytes)
void ZRender::DrawMemory(const uint32 *pData, uint32 lNumData) {}

// 0x0043b584: ZRender::DrawDebugObjectPrim (8 bytes)
void ZRender::DrawDebugObjectPrim(const SPrims *pPrim, float *mWorld, float *vWorld, uint32 lColor, uint32 lDrawMode) {}

// 0x0043b58c: ZRender::ToggleMode (8 bytes)
void ZRender::ToggleMode(int eMode) {}

// 0x0043b594: ZRender::ResetFadeingLights (8 bytes)
void ZRender::ResetFadeingLights(ZLNKOBJ *pLnkObj) {}

// 0x0043b59c: ZRender::SetKeepInside (8 bytes)
void ZRender::SetKeepInside(bool Inside) {}

// 0x0043b5a4: ZRender::GetKeepInside (8 bytes)
bool ZRender::GetKeepInside() const {
    return false;
}

// 0x0043b5ac: ZRender::Dump (8 bytes)
void ZRender::Dump(const char *Name) {}

// 0x0043b5b4: ZRender::GetCameraList (12 bytes)
LINKSORTREFTAB *ZRender::GetCameraList() {
    return &m_Camera;
}

// 0x0043b5c0: ZRender::HandleShadows (8 bytes)
void ZRender::HandleShadows() {}

// 0x0043b5c8: ZRender::ScreenAspectXY (36 bytes)
float ZRender::ScreenAspectXY() const {
    return static_cast<float>(m_Size[0]) / static_cast<float>(m_Size[1]);
}

// 0x0043b5ec: ZRender::SetEnvironment (8 bytes)
void ZRender::SetEnvironment(float dGamma, int32 lBCol) {}

// 0x0043b5f4: ZRender::PlotStatCounters (8 bytes)
void ZRender::PlotStatCounters(int32 y) {}

// 0x0043b5fc: ZRender::SetViewport (8 bytes)
void ZRender::SetViewport(float x, float y, float w, float h) {}

// 0x0043b604: ZRender::ClearViewport (8 bytes)
void ZRender::ClearViewport(uint32 dwFlags, uint32 dwColor) {}

// 0x0043b60c: ZRender::SetState (8 bytes)
void ZRender::SetState() {}

// 0x0043b614: ZRender::ResetState (8 bytes)
void ZRender::ResetState() {}

// 0x0043b61c: ZRender::PushState (8 bytes)
void ZRender::PushState() {}

// 0x0043b624: ZRender::PopState (8 bytes)
void ZRender::PopState() {}

// 0x0043b62c: ZRender::SetProjection (8 bytes)
void ZRender::SetProjection(const float fLeft, const float fRight, const float fTop, const float fBottom, const float fNear, const float fFar, const bool bOrthogonal) {}

// 0x0043b634: ZRender::SetModelView (8 bytes)
void ZRender::SetModelView(const float *pMatrix, const float *pPosition, float fOffset, float fBias) {}

// 0x0043b63c: ZRender::SetFog (8 bytes)
void ZRender::SetFog(float fNear, float fFar, uint32 dwColor) {}

// 0x0043b644: ZRender::GetRenderName (8 bytes)
// The mangled symbol has no const qualifier. The original body only returns a
// null string pointer.
const char *ZRender::GetRenderName() {
    return 0;
}

// 0x0043b64c: ZRender::ProgressBar (8 bytes)
void ZRender::ProgressBar(float fPercent, uint32 dwColor1, uint32 dwColor2) {}

// 0x0043b654: ZRender::BeginShadows (8 bytes)
void ZRender::BeginShadows() {}

// 0x0043b65c: ZRender::AddShadow (8 bytes)
void ZRender::AddShadow(ZBaseGeom *pCamera, ZBaseGeom *pLight, ZBaseGeom *pCaster, ZBaseGeom **pReceivers, uint32 lNumReceivers) {}

// 0x0043b664: ZRender::EndShadows (8 bytes)
void ZRender::EndShadows() {}

// 0x0043b66c: ZRender::UpdateShortCuts (8 bytes)
void ZRender::UpdateShortCuts() {}

// 0x0043b674: ZRenderBaseDll::End (8 bytes)
void ZRenderBaseDll::End() {}

// 0x0043b67c: ZRenderBaseDll::PackPrimBuffer (12 bytes)
void *ZRenderBaseDll::PackPrimBuffer(uint32 *pAvailSize, char *pPackBuffer, uint32 lPackBufferSize) {
    *pAvailSize = 0;
    return 0;
}

// 0x0043b688: ZRenderBaseDll::RestorePrimBuffer (8 bytes)
void ZRenderBaseDll::RestorePrimBuffer(char *pPackBuffer) {}

// 0x0043b690: ZRenderBaseDll::SetupWindow (8 bytes)
ZRender *ZRenderBaseDll::SetupWindow(void *Parent) { return 0; }

// 0x0043b698: ZRenderBaseDll::CreatePrimControl (8 bytes)
void ZRenderBaseDll::CreatePrimControl() {}

// 0x0043b6a0: ZRenderBaseDll::SetGlobalMessage (8 bytes)
void ZRenderBaseDll::SetGlobalMessage(GLOBALMESSAGECALLBACK CallBack, void *pData) {}

// 0x0043b6a8: ZRenderBaseDll::CompactTextureBuffer (8 bytes)
uint32 ZRenderBaseDll::CompactTextureBuffer(void *pTextureBuffer, uint32 lTextureBufferSize) {
    return lTextureBufferSize;
}

// 0x0043b6b0: ZRenderBaseDll::FreeTextureData (8 bytes)
void ZRenderBaseDll::FreeTextureData(uint32 lTextureId) {}

// 0x0043b6b8: ZRenderBaseDll::InstallShaders (8 bytes)
void ZRenderBaseDll::InstallShaders(void *pShadersBuffer, uint32 lShadersBufferSize, unsigned long lFileTime) {}

// 0x0043b6c0: ZRenderBaseDll::ReserveTexture (8 bytes)
uint32 ZRenderBaseDll::ReserveTexture(const uint32 lSizeX, const uint32 lSizeY) {
    return 0;
}

// 0x0043b6c8: ZRenderBaseDll::UpdateTexture (8 bytes)
void ZRenderBaseDll::UpdateTexture(uint32 lTextureId, const ZBitmap *pBitmap) {}

// 0x0043b6d0: ZRenderBaseDll::CalcRoutsTable (8 bytes)
void ZRenderBaseDll::CalcRoutsTable() {}

