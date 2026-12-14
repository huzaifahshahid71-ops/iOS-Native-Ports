#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_ZOLDVIEWSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_ZOLDVIEWSDL_H

#include "engine/drawing/old/zoldviewbase.h"
#include "engine/drawing/old/_sdl/drawlistsdl.h"

class ZOldDrawBase;
class ZOldDrawIdListMirror;
class ZOldDrawIdListMirrorGroup;
struct ZCameraSpace;
struct SGsStateSDL;
struct SSpriteArray;
struct SShadowEntrySDL;
struct SDot3MeshSDL;
struct SDot3VertexSDL;
struct SPcWaterExtension;

class ZCameraViewEntrySDL : public ZCameraViewEntry {
public:
    ZCameraViewEntrySDL();
    // Virtual, as the entry arrays (zolddrawarray.h) destroy their entries as
    // this class; the engine's ZCameraViewEntry has no virtual destructor.
    virtual ~ZCameraViewEntrySDL() {}
    virtual void Update(ZOldViewBase *pViewBase);
    void CalcScissor(ZOldViewBase *pViewBase);
    // bModCamera: the main camera's mod hooks (a camera override, the pose
    // mods read) apply; a mirrored camera passes false.
    void UpdateMatrices(ZOldViewBase *pViewBase, const ZCameraSpace *pCameraSpace, bool bModCamera = true);

    float m_RootToCamera44[16];
    float m_CameraToScreen[16];
    float m_RootToScreen[16];
    float m_RootToClip[16];
    int32 m_lScissor[4];
    float m_fDrawDistanceScale;
    // The sky pack's depth numerator (SkyPackDepth in zoldviewsdl.cpp), 0
    // for a camera without perspective.
    float m_fSkyDepth;
    float m_fFogScale;
    float m_fFogAdd;
    uint32 m_lFogColor;
    // The draw list's first call of this camera's blended geometry, and the
    // frame it was taken in (ZOldViewSDL::Draw, DrawPostFilter).
    uint32 m_lBlendedFirstCall;
    uint32 m_lBlendedFrame;
};

// The PS2's "plane align" (draw mode 0x10000000): VColClip's InitPODRegs
// (0x497 to 0x4a6, VU1 control 0x100) replaces the object's rotation with
// the camera's, so the prim faces the screen (glows, glow-system discs,
// dust). Returns pObject, or pStorage holding the aligned matrix.
enum { PRIMDRAWMODE_PLANE_ALIGN = 0x10000000 };
const ZMatrix *PlaneAlignedMatrix(const ZMatrix *pObject, uint32 lDrawMode, const ZCameraViewEntrySDL *pCamera, bool bLocal, ZMatrix *pStorage);

// Shared by the view's draw files (zoldviewsdl.cpp).
// The camera view entry of a sort entry's geom, or 0.
ZCameraViewEntrySDL *EntryCamera(const ZSortEntry *pEntry);
// OPENBLOOD_DEBUG_COLORS: draws every prim untextured in a colour of its own
// (DebugColor, keyed by an address).
bool DebugColors();
void DebugColor(uint8 *pColor, const void *pKey);
// The PS2's screen (centred on 2048, 2048) to the GPU target's clip space.
void GsScreenToClip(float *pScreenToClip);
// The PS2's depth bias of a strips prim, as a scale of the depth about the
// camera's depth constant (ApplyDepthBias).
float BiasToScale(uint8 lBias, uint32 lDrawMode);
void ApplyDepthBias(float *pToScreen, const float *pSource, float fScale, float fDepthConstant);

class ZOldViewSDL : public ZOldViewBase {
public:
    virtual bool ExitVsExitChck(SRenderExit *pView, const float *pCorners, const SRenderExit &exit) const;
    virtual bool InitializeExit(float *pFarCorners, float *pPlane, float *pCorners, const float *m0, const float *p0, const ZROOM::ZExit *pExit) const;
    ZOldViewSDL(ZRender *pRender, ZOldDrawBase *pDrawBase, uint32 lViewNumber, uint32 lViewId);
    virtual void Init();
    virtual void CreateTables();
    virtual void BeginCamera(ZCameraViewEntry *pCameraViewEntry);
    virtual void UpdateDynamic();
    virtual void Clear(ZCameraViewEntry *pCameraViewEntry);
    virtual bool Draw();
    virtual void CreatePostfilter();
    virtual void AddAlwaysDrawMaterials();
    using ZOldViewBase::TextureCreate;
    virtual bool PrimCreate(ZPrimViewEntry *pPrimViewEntry);
    virtual void PrimEnter(ZPrimViewEntry *pPrimViewEntry);
    virtual void PrimLeave(ZPrimViewEntry *pPrimViewEntry);
    virtual ZTextureViewEntry *TextureCreate(ZTextureBase *pTexture);

    SDrawListSDL *DrawList() const;
    uint32 DrawEntry(const ZSortEntry *pEntry, uint32 lNrLeft, ZCameraViewEntrySDL *pCamera);
    void SetCameraScissor(ZCameraViewEntrySDL *pCamera);
    void CameraViewport(const ZCameraViewEntrySDL *pCamera, uint32 *pOut) const;
    void DrawPostFilter(ZCameraViewEntrySDL *pCamera);
    void FillCameraViewBorder(ZCameraViewEntrySDL *pCamera);
    void DrawSprites(const ZSortEntry *pEntry);
    void DrawStrips(const ZSortEntry *pEntry);
    void DrawBoneStrips(const ZSortEntry *pEntry);
    void DrawBoneArrays(const ZSortEntry *pEntry);
    bool DrawLitStrips(const ZSortEntry *pEntry);
    void StripsUniforms(ZGeomViewEntry *pGeomViewEntry, ZCameraViewEntrySDL *pCamera, const SPrimDrawSetup *pPrim, ZTextureDrawEntry *pTextureDrawEntry,
        SDrawUniformsSDL *pVertex, bool bDot3 = false);
    void SpriteState(const ZSortEntry *pEntry, SGsStateSDL *pGs);
    void SpriteTransforms(ZPrimInstViewEntry *pPrimInst, float *pObjectToScreen, float *pRight, float *pUp);
    void DrawSpriteQuads(const ZSortEntry *pEntry, const SSpriteArray *pArray, uint32 lSpriteType);
    void DrawSpriteRaw(const ZSortEntry *pEntry, const SSpriteArray *pArray);
    void DrawSpritesParticles(const ZSortEntry *pEntry, const SSpriteArray *pArray);
    void DrawSpritesBox(const ZSortEntry *pEntry, const SSpriteArray *pArray);
    void DrawSpritesBoxScale(const ZSortEntry *pEntry, const SSpriteArray *pArray);
    uint32 SpriteUniforms(ZCameraViewEntrySDL *pCamera, const SGsStateSDL *pGs, SDrawStateSDL *pState, uint32 *pFixAlpha);
    uint32 DrawStaticShadows(const ZSortEntry *pDrawEntries, uint32 lNrEntries);
    int32 ChooseShadowColors(SShadowEntrySDL *pEntries, int32 iNrShadows, uint32 *pColors, int32 iMaxColors);
    void DrawShadowsOfType(const SShadowEntrySDL *pEntries, int32 iNrEntries, uint32 lBlend, uint32 lColorMask, bool bLerp);
    void MergeShadows(uint32 lColor, uint32 lChannel);
    int32 DrawPcStaticShadows(SShadowEntrySDL *pEntries, int32 iNrShadows);
    void MergePcShadows(uint32 lChannel);
    void DrawNormalMapped(const ZSortEntry *pEntry);
    bool DrawPcMaterial(const ZSortEntry *pEntry);
    uint32 DrawPcMaterialStrips(const ZSortEntry *pEntry, uint32 lNrLeft);
    uint32 DrawWater(const ZSortEntry *pDrawEntries, uint32 lNrEntries);
    void DrawGrass(const ZSortEntry *pEntry);
    uint32 DrawMirrors(ZCameraViewEntrySDL *pCamera, const ZSortEntry *pDrawEntries, uint32 lNrEntries);
    void DrawMirror(ZOldDrawIdListMirror *pMirror, ZCameraViewEntrySDL *pCamera, const ZSortEntry *pDrawEntries, uint32 lNrEntries);
    void DrawMirrorSurface(ZGeomViewEntry *pMirrorGeomViewEntry, ZCameraViewEntrySDL *pCamera, uint32 lStep, uint32 lFogColor);
    void DrawMirrorEntry(const ZSortEntry *pEntry, bool bNoCharacters);
    void DrawWaterPatch(const ZSortEntry *pEntry);
    uint32 DrawWaterPc(const ZSortEntry *pDrawEntries, uint32 lNrWater);
    void DrawWaterPatchPc(const ZSortEntry *pEntry, SDL_GPUTexture *pReflection);
    void DrawWaterSurfaces(const ZSortEntry *pWater, uint32 lNrWater, uint8 lGroup, uint32 lStep, uint32 lFogColor);
    bool DrawWaterMirrorGroup(ZOldDrawIdListMirrorGroup *pGroup, ZCameraViewEntrySDL *pCamera, const ZSortEntry *pWater, uint32 lNrWater,
        const ZSortEntry *pDrawEntries, uint32 lNrEntries, const SPcWaterExtension *pPc = 0);
    void DrawWaterReflectedView(ZOldDrawIdListMirrorGroup *pGroup, ZCameraViewEntrySDL *pCamera, ZCameraSpace *pCameraSpace,
        const ZSortEntry *pDrawEntries, uint32 lNrEntries, uint8 lStencil, const SPcWaterExtension *pPc = 0);
    void DrawDot3Pass(const ZSortEntry *pEntry, const SDot3MeshSDL *pMesh, const SDot3VertexSDL *pLit, uint32 lPass, SDL_GPUTexture *pTexture, uint32 lSampler);

    uint32 m_lLastSortValue;
    uint32 m_lRGBAMask;
    bool m_bStaticShadowDisableAdd;
    ZPrimInstViewEntry m_PostEffectFixupPrimInstViewEntry;
};

#endif
