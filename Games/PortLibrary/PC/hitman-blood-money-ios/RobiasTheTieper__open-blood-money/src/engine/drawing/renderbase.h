#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_RENDERBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_RENDERBASE_H

class ZBitmap;
class ZBaseGeom;
class ZLNKOBJ;
class ZCAMERA;
class ZBoneModifyBase;
class ISerializerStream;

#include "openblood/engine_types.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/dllbase.h"
#include "engine/drawing/renderviewbase.h"

class ZRenderDrawBase;
class ZOldDrawBase;

class SPrims;
enum GLOBALMESSAGE {
    NONE = 0,
    INSERTDISC = 1,
    READRETRY = 2,
    READERROR = 3,
    WAITSTABLE = 4
};
typedef GLOBALMESSAGE (*GLOBALMESSAGECALLBACK)(void *pData);

struct ZRStatCounters {
    uint32 m_lTriangleCount;
    uint32 m_lTriangleCountBones;
    uint32 m_lStripCount;
    uint32 m_lPrimitiveCount;
    uint32 m_lSubPrimitiveCount;
    uint32 m_lTextureCount;
    uint32 m_lTextureSize;
    uint32 m_lBoneCount;
    uint32 m_lSubBoneCount;
    uint32 m_lDegenerateCount;
    uint32 m_lDegenerateCountBones;
    uint32 m_lMaterialCount;
    void Clear() {
        m_lTriangleCount = 0;
        m_lTriangleCountBones = 0;
        m_lStripCount = 0;
        m_lPrimitiveCount = 0;
        m_lSubPrimitiveCount = 0;
        m_lTextureCount = 0;
        m_lTextureSize = 0;
        m_lBoneCount = 0;
        m_lSubBoneCount = 0;
        m_lDegenerateCount = 0;
        m_lDegenerateCountBones = 0;
        m_lMaterialCount = 0;
    }
};

// Header of the packed texture buffer the engine data layer loads and hands to
// CompactTextureBuffer. The handle table follows at lHandleTableOffset and holds
// lNumHandles 16-byte entries; the word stored directly behind the table is the
// location of the per-texture offset table. In the packed file that location is
// written as a handle-table chunk index, and CompactTextureBuffer replaces the
// first header word with the byte offset that InstallTextureBuffer reads back.
struct ZTextureBufferHeader {
    uint32 lTextureOffsets;    // 0x0
    uint32 lHandleTableOffset; // 0x4
    uint32 lUsedSize;          // 0x8
    uint32 lNumHandles;        // 0xc
};

class ZDrawDebugRender;

class __attribute__((aligned(8))) ZRender {
public:
    ZRender(long hInstance, void *ParenthWnd);
    virtual ~ZRender();
    virtual void Close();
    virtual void CrashClose();
    virtual void SetWideScreen(bool bWide);
    virtual void SetLetterBox(bool bLetterBox);
    virtual void SetSurroundGaming(bool bSurroundGaming);
    virtual bool ShadowMode() const;
    virtual void SetCopyToFrontAlpha(uint32 lAlpha);
    virtual ZRenderDrawBase *GetDrawBase();
    virtual bool BeginScene();
    virtual bool EndScene();
    virtual void ForceAllLeave();
    virtual void SetLOD(uint8 *pLODTable, uint32 lLOD, uint32 lMaxLOD);
    virtual void AllocateDrawBuffers();
    virtual void FreeDrawBuffers();
    virtual void InvalidateDraw();
    virtual void FadeScreen(float fTime, uint32 lColor);
    virtual uint32 LockDrawBaseGeomsBuffer(void **pBuffer);
    virtual void UnlockDrawBaseGeomsBuffer();
    virtual void Flip() = 0;
    virtual void CopyFrontToBack();
    virtual void GetClippedPrimTriangles(REFTAB *prtTriangles, uint32 lNrClipPlanes, float *pClipPlanes, uint32 lPrim, const float *m0, const float *p0, ZCAMERA *pCamera, ZBoneModifyBase *pBoneModify);
    virtual void DrawMemory(const uint32 *pData, uint32 lNumData);
    virtual void DrawMemory(uint32 lData);
    virtual void DrawDebugObjectPrim(const SPrims *pPrim, float *mWorld, float *vWorld, uint32 lColor, uint32 lDrawMode);
    virtual void ToggleMode(int eMode);
    virtual void ResetFadeingLights(ZLNKOBJ *pLnkObj);
    virtual void SetKeepInside(bool Inside);
    virtual bool GetKeepInside() const;
    virtual void Dump(const char *Name);
    virtual LINKSORTREFTAB *GetCameraList();
    virtual IView *CreateView(uint32 lViewId, ZDrawSurface::TARGET lTarget);
    virtual IView *FindView(uint32 lViewId);
    virtual IView *GetViewByIndex(int32 iViewIndex);
    virtual bool RemoveView(IView *pIView);
    virtual void AddCamera(ZCAMERA *inCamera, uint32 lViewId, float fPrio);
    virtual void InitCamera(ZCAMERA *inCamera);
    virtual REF GetCamera(int32 lIndex);
    virtual void RemoveCamera(ZCAMERA *inCamera, uint32 lViewId);
    virtual void RemoveCameras();
    virtual bool ChkCamera(ZCAMERA *inCamera) const;
    virtual void SetCameraPrio(ZCAMERA *pCamera, float fPrio);
    virtual void Update();
    virtual void UpdateCameras();
    virtual void HandleShadows();
    virtual int32 GetSizeX() const;
    virtual int32 GetSizeY() const;
    virtual void SetSize(int32 SizeX, int32 SizeY);
    virtual float ScreenAspectXY() const;
    virtual float PixelAspectXY() const;
    virtual int32 GetTextSizeX() const;
    virtual int32 GetTextSizeY() const;
    virtual float GetLetterSizeX() const;
    virtual float GetLetterSizeY() const;
    virtual void SetFontSize(const float *fFontSize);
    virtual void GetFontSize(float *fFontSize) const;
    virtual void SetEnvironment(float dGamma, int32 lBCol);
    virtual void PlotStatCounters(int32 y);
    virtual void GetMouse(float *MousePos) const;
    virtual void GetMouse3D(float *MousePos) const;
    virtual void GetMouseButtons(bool &bLeft, bool &bMiddle, bool &bRight) const;
    virtual void DrawMouse(int iMouse) = 0;
    virtual void UPlotF(int32 XPos, int32 YPos, const char *str);
    virtual void UPlotFNxt(const char *str);
    virtual void SetViewport(float x, float y, float w, float h);
    virtual void ClearViewport(uint32 dwFlags, uint32 dwColor);
    virtual void SetState();
    virtual void ResetState();
    virtual void PushState();
    virtual void PopState();
    virtual void SetProjection(const float fLeft, const float fRight, const float fTop, const float fBottom, const float fNear, const float fFar, const bool bOrthogonal);
    virtual void SetModelView(const float *pMatrix, const float *pPosition, float fA, float fB);
    virtual void SetFog(float fNear, float fFar, uint32 dwColor);
    virtual const char *GetRenderName();
    virtual void ProgressBar(float fPercent, uint32 dwColor1, uint32 dwColor2);
    virtual void RemoveBaseGeom(ZBaseGeom *pBaseGeom);
    virtual void UpdateBaseGeom(ZBaseGeom *pBaseGeom);
    virtual void ChangePrim(ZBaseGeom *pBaseGeom, uint32 lOldPrim);
    virtual void BeginShadows();
    virtual void AddShadow(ZBaseGeom *pCamera, ZBaseGeom *pLight, ZBaseGeom *pCaster, ZBaseGeom **pCasters, uint32 lCount);
    virtual void EndShadows();
    virtual void SetEditCursor(int OnOff);
    virtual int GetEditCursor();
    virtual uint32 SetMaxFrameInterval(uint32 lMaxFrameInterval);
    virtual void UpdateShortCuts();

    void Initialize(long hInstance, void *ParenthWnd);
    void AddCameraToView(ZCAMERA *pCamera, uint32 lViewId);
    bool ConsoleDrawEnabled() const;
    bool TextDisplayEnabled() const;
    bool GetInCutSequence() const { return m_lInCutSequence != 0; }
    bool MemoryDisplayEnabled() const;

    ZRender *SubChain; // 0x04
    ZRender *Nxt; // 0x08
    ZRender *Bef; // 0x0c
    uint8 m_LODTableBackground[256]; // 0x10
    uint8 m_LODTableCharacters[256]; // 0x110
    bool m_bFlipDisabled; // 0x210
    bool m_bEnable4_3CutOff; // 0x211
    bool m_bForceLightUpdate; // 0x212
    float m_fLightMultiplier; // 0x214
    int32 m_FPS; // 0x218
    bool m_bShadowMode; // 0x21c
    void *m_pLockDrawBaseMemory; // 0x220
    int32 m_lLockDrawBaseSize; // 0x224
    ZCAMERA *m_pCamera; // 0x228
    float m_fCameraFarInv; // 0x22c
    uint32 m_lEnvironmentLightDrawId; // 0x230
    bool m_bInitialized; // 0x234
    ZRStatCounters m_StatCounters; // 0x238
    uint32 m_lTriangleCount; // 0x268
    uint32 m_lTriangleCountBones; // 0x26c
    uint32 m_lStripCount; // 0x270
    uint32 m_lPrimitiveCount; // 0x274
    uint32 m_lSpriteCount; // 0x278
    uint32 m_lSubPrimitiveCount; // 0x27c
    uint32 m_lTextureCount; // 0x280
    uint32 m_lTextureSize; // 0x284
    uint32 m_lBoneCount; // 0x288
    uint32 m_lSubBoneCount; // 0x28c
    uint32 m_lMaxFrameInterval; // 0x290
    float m_MouseX; // 0x294
    float m_MouseY; // 0x298
    float m_MouseZ; // 0x29c
    int32 m_ScrMouseX; // 0x2a0
    int32 m_ScrMouseY; // 0x2a4
    bool m_bLeftMouseButtonDown; // 0x2a8
    bool m_bMiddleMouseButtonDown; // 0x2a9
    bool m_bRightMouseButtonDown; // 0x2aa
    float m_fShowEditCursor; // 0x2ac
    int32 m_NxtLine; // 0x2b0
    int32 m_RemNxtLine; // 0x2b4
    bool m_bConsoleKey; // 0x2b8
    bool m_bWideScreen; // 0x2b9
    bool m_bLetterBox; // 0x2ba
    bool m_bSurroundGaming; // 0x2bb
    int32 m_Size[2]; // 0x2bc, X at [0], Y at [1]
    LINKSORTREFTAB m_Camera; // 0x2c4
    int32 m_lLockCount; // 0x2f0
    float m_fFontSize[2]; // 0x2f4
    ZOldDrawBase *m_pRenderDraw; // 0x2fc
    uint32 m_lInCutSequence; // 0x300
    bool m_bUseSWLight; // 0x304
    bool m_bMovieRunning; // 0x305
    ZDrawDebugRender *m_pDrawDebugRender; // 0x308
    bool m_bLockCount; // 0x30c
    unsigned char unknown_30d[3];
    uint32 m_Pad[3];
};

// C++98 compatible compile-time checks for the historical compiler.
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zrender_size[(sizeof(ZRender) == 0x320) ? 1 : -1];
typedef char check_zrender_align[(__alignof__(ZRender) == 8) ? 1 : -1];
typedef char check_zrender_drawbase_offset[((unsigned int)&((ZRender *)0)->m_pRenderDraw == 0x2fc) ? 1 : -1];
#endif

class ZRagdollContainer;

class ZPrimControlBase;
class ZRenderMaterialBuffer;

class ZTextureBase;
class ZTexturePackBase;
class ZRenderMaterialPacker;

// The renderer DLL owns this texture container, so its vtable is not in the
// game executable. GetTexture reaches the lookup at slot 2 with a zero second
// argument; the destructor is what fills the two slots ahead of it.
class DLLTEXCON {
public:
    virtual ~DLLTEXCON();
    virtual ZTextureBase *GetTexture(uint32 lTextureId, uint32 lFlags);
};

class ZRenderBaseDll : public ZDllBase {
public:
    ZRenderBaseDll();
    virtual ~ZRenderBaseDll();
    virtual bool CleanupBeforeCloseDown();
    virtual void Init();
    virtual void End();
    virtual void PushScene(const char *pszName);
    virtual void PopScene();
    virtual void FinalizeTextureBuffer();
    virtual uint32 CalcTextureBufferLength();
    virtual void *CalcTextureBuffer();
    virtual void ParseOptions();
    virtual void *PackPrimBuffer(uint32 *pAvailSize, char *pPackBuffer, uint32 lPackBufferSize);
    virtual void RestorePrimBuffer(char *pPackBuffer);
    virtual ZRender *SetupWindow(void *Parent);
    virtual void SetActiveAxis(uint32 lActiveAxis);
    virtual void Cleanup();
    virtual void InitPrimPack();
    virtual void CreatePrimControl();
    virtual uint32 CompactPrimBuffer(void *pPrimBuffer, uint32 lPrimBufferSize);
    virtual void InstallPrimBuffer(void *pPrimBuffer, uint32 lAllocatedPrimBufferSize);
    virtual void SetGlobalMessage(GLOBALMESSAGECALLBACK CallBack, void *pData);
    virtual void InitTexturePack();
    virtual uint32 CompactTextureBuffer(void *pTextureBuffer, uint32 lTextureBufferSize);
    virtual void InstallTextureBuffer(void *pTextureBuffer, uint32 lAllocatedTextureBufferSize);
    virtual void FreeTextureData(uint32 lTextureId);
    virtual void InitMaterialPack();
    virtual void InstallShaders(void *pShadersBuffer, uint32 lShadersBufferSize, unsigned long lFileTime);
    virtual void InstallMaterialBuffer(void *pMaterialBuffer, uint32 lMaterialBufferSize, uint32 lAllocatedMaterialBufferSize);
    virtual void SetPopSceneFade(float fFadeTime, uint32 lFadeColor);
    virtual ZTextureBase *GetTexture(uint32 lTextureId);
    virtual uint32 ReserveTexture(const uint32 lSizeX, const uint32 lSizeY);
    virtual void UpdateTexture(uint32 lTextureId, const ZBitmap *pBitmap);
    virtual ZBoneModifyBase *CreateBoneModifier(uint32 lNrBones);
    virtual void InitBoneModifier();
    virtual ZRagdollContainer *GetRagdollContainer();
    virtual void CalcRoutsTable();
    virtual void SetTextureLevel(int32 lSceneDepth);
    virtual const void *GetTextureData(uint32 lTextureId);

    void ExchangeObject(ISerializerStream &stream);

public:
    uint32 m_lActiveAxis; // 0xc
    int32 m_lDrawConAnd; // 0x10
    DLLTEXCON *m_pTexCon; // 0x14
    ZPrimControlBase *m_pPrimControl; // 0x18
    ZRenderMaterialBuffer *m_pMaterialBuffer; // 0x1c
    char *m_pPrimBuffer; // 0x20
    char *m_pPrimBufferEnd; // 0x24
    char *m_pCurrentPrimBuffer; // 0x28
    char *m_pCurrentPrimBufferBack; // 0x2c
    char *m_pTextureBuffer; // 0x30
    char *m_pTextureBufferEnd; // 0x34
    char *m_pCurrentTextureBuffer; // 0x38
    ZRagdollContainer *m_pRagdollContainer;       // 0x3c
    int32 m_lSceneDepth; // 0x40
    LINKREFTAB m_rtSceneStack; // 0x44
    ZTexturePackBase *m_pTexturePack; // 0x6c
    ZRenderMaterialPacker *m_pMaterialPack; // 0x70
    bool m_bStereoView; // 0x74
    bool m_bDisableDXT; // 0x75
    bool m_bDisablePAL; // 0x76
    bool m_bDisableWBuffer; // 0x77
    bool m_bDisableMultiTexture; // 0x78
    bool m_bTextureCompression; // 0x79
    bool m_bTrilinearFiltering; // 0x7a
    bool m_bDisableHWTnL; // 0x7b
    bool m_bDisableEMBM; // 0x7c
    bool m_bEnableTripleBuffering; // 0x7d
    bool m_bDebugVideo; // 0x7e
    bool m_bDisableNVExt; // 0x7f
    bool m_bDisableVSync; // 0x80
    bool m_bShowFrameRate; // 0x81
    unsigned char unknown_082[0x84 - 0x82];
    float m_fPostFilterLOD; // 0x84
    float m_fShowULL; // 0x88
    bool m_bLightDynamicHW; // 0x8c
    unsigned char unknown_08d[0x90 - 0x8d];
    uint32 m_lBackColor; // 0x90
    uint32 m_lFadeEndColor; // 0x94
    float m_fFadeTime; // 0x98
    bool m_bFadeInPopScene; // 0x9c
    unsigned char unknown_09d[0xa0 - 0x9d];
    uint32 m_lAntialias; // 0xa0
    uint32 m_lAnisotropy; // 0xa4
    float m_fGammaValue; // 0xa8
    unsigned char unknown_0ac[0xb0 - 0xac];
    uint32 m_Pad[4]; // 0xb0
};

// C++98 compatible compile-time checks against the historical compiler.
typedef char check_zrenderbasedll_size[(sizeof(void *) != 4 || (sizeof(ZRenderBaseDll) == 0xc0)) ? 1 : -1];
typedef char check_zrenderbasedll_align[(sizeof(void *) != 4 || (__alignof__(ZRenderBaseDll) == 4)) ? 1 : -1];

#if !defined(OPENBLOOD_TARGET_PS2)
void AddRenderFlipCallBack(void (*pCallBack)(void *pData), void *pData);
#endif

#endif
