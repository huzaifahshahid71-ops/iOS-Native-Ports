#include "engine/drawing/old/_sdl/zolddrawsdl.h"
#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/lightssdl.h"
#include "engine/drawing/old/_sdl/litmeshsdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/drawing/old/_sdl/shadowmapsdl.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/drawing/old/_sdl/watersdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"

bool g_CancelMaterialBreak = false;
float g_mirrorbiaslimit = 0.1f;
float g_mirrorbiaspercent = 0.19f;
float g_zbiaspercent = 0.2f;

ZOldDrawSDL::ZOldDrawSDL()
    : m_bDynamicUpdatedForDraw(false)
{
}

ZOldDrawSDL::~ZOldDrawSDL() {}

ZRenderViewBase *ZOldDrawSDL::NewView(ZRender *pRender, uint32 lViewNumber, uint32 lViewId)
{
    return new ZOldViewSDL(pRender, this, lViewNumber, lViewId);
}

void ZPrimDrawEntry::GetDrawInfo(ZOldDrawInfo *) const {}

static float WrapOffset(float fOffset)
{
    return fOffset - static_cast<float>(fOffset < 0.0f ? static_cast<int32>(fOffset) - 1 : static_cast<int32>(fOffset));
}

float ZTextureBase::GetOffsetX() const
{
    if (m_fMoveSpeed[0] == 0.0f)
        return m_fOffset[0];
    return WrapOffset(m_fOffset[0] + m_fMoveSpeed[0] * g_pSysInterface->FrameTime);
}

float ZTextureBase::GetOffsetY() const
{
    if (m_fMoveSpeed[1] == 0.0f)
        return m_fOffset[1];
    return WrapOffset(m_fOffset[1] + m_fMoveSpeed[1] * g_pSysInterface->FrameTime);
}

void ZOldDrawSDL::UpdateAnimatedTextures()
{
    for (uint32 i = 0; i != m_AnimTextures.Count(); i++) {
        ZTextureDrawEntry *pTextureDrawEntry = m_AnimTextures[i];
        uint32 lNrFrames = pTextureDrawEntry->m_pTexture->AnimData()[0];
        pTextureDrawEntry->m_lTextureFrameNr = static_cast<int32>(fast_mod(static_cast<float>(g_pSysInterface->FrameTime) * 25.0f, static_cast<float>(lNrFrames - 1)));
    }
}

enum {
    GEOMCONTROL_OWNER_BONES = 0x100
};

// Light sets and lit vertex colours are cached by draw entry address, and the
// draw entry pools hand a freed address to the next geom or prim instance that
// enters view. Forget what the previous owner left there, as the PS2 starts each
// instance from fresh light buffers, so nothing is drawn with another object's
// lights before UpdateLight gathers this one's.
bool ZOldDrawSDL::GeomCreate(ZGeomDrawEntry *pGeomDrawEntry)
{
    LightsForgetGeom(pGeomDrawEntry);
    return ZOldDrawBase::GeomCreate(pGeomDrawEntry);
}

void ZOldDrawSDL::GeomFree(ZGeomDrawEntry *pGeomDrawEntry)
{
    ZOldDrawBase::GeomFree(pGeomDrawEntry);
    LightsForgetGeom(pGeomDrawEntry);
}

bool ZOldDrawSDL::PrimInstanceCreate(ZPrimInstDrawEntry *pPrimInstDrawEntry, const SPrims *pPrim, ZGeomDrawEntry *pGeomDrawEntry)
{
    LitMeshForgetInstance(pPrimInstDrawEntry);
    if (!ZOldDrawBase::PrimInstanceCreate(pPrimInstDrawEntry, pPrim, pGeomDrawEntry))
        return false;
    // As ZOldDrawPS2::PrimInstanceCreate and PrimInstanceCreateDot3Mesh: lit
    // strips and every dot3 mesh ask UpdateLight for this geom's lights.
    if (LitMeshPrim(pPrim, pGeomDrawEntry) || pPrim->lType == PRIMTYPE_STRIPS_DOT3)
        pGeomDrawEntry->m_pBaseGeom->m_lControl |= BASEGEOM_LightDirty;
    if (pPrim->lType == WATER_PRIM_TYPE)
        return WaterPatchCreate(pPrimInstDrawEntry, pGeomDrawEntry, pPrim);
    return true;
}

void ZOldDrawSDL::CreatePrettyLightsBuffer(ZGeomDrawEntry *pGeomDrawEntry, ZBaseGeom **pLights, uint32 lNrLights, float *vAmbientColor, float *vDirectionColor,
    float *vDirection)
{
    LightsPrettyBuffer(this, pGeomDrawEntry, pLights, lNrLights, vAmbientColor, vDirectionColor, vDirection);
}

void ZOldDrawSDL::UpdateStaticLights(ZGeomDrawEntry *pGeomDrawEntry)
{
    const SLightSetSDL *pSet = LightsForGeom(pGeomDrawEntry);
    ZActivePrimInstance *pActive = pGeomDrawEntry->m_pActivePrimInstances;
    for (uint32 a = 0; a != pGeomDrawEntry->m_lNrActivePrimInstances; a++) {
        ZPrimInstDrawEntry *pInstance = pActive[a].m_pPrimInstDrawEntry;
        if (!pInstance || !pInstance->IsActive() || !pInstance->m_pPrimDrawEntry)
            continue;
        const SPrims *pPrim = pInstance->m_pPrimDrawEntry->m_pPrim;
        if (LitMeshLightEnabled(pPrim))
            LitMeshUpdate(pInstance, pPrim, pGeomDrawEntry, pSet);
    }
}

void ZOldDrawSDL::UpdateLight()
{
    ZOldDrawList<ZGeomDrawEntry *, ZArrayBlock>::iterator it = m_Geoms.begin();
    while (it != m_Geoms.end()) {
        ZGeomDrawEntry *pGeomDrawEntry = *it;
        if (!pGeomDrawEntry->m_pBaseGeom || !pGeomDrawEntry->IsActive()) {
            m_Geoms.erase(it);
            continue;
        }
        GeomDrawEntryUpdate(pGeomDrawEntry);
        ZBaseGeom *pBaseGeom = pGeomDrawEntry->m_pBaseGeom;
        if (!pBaseGeom || !pGeomDrawEntry->IsActive()) {
            m_Geoms.erase(it);
            continue;
        }
        ++it;
        bool bOwnerBones = pGeomDrawEntry->Owner() && (pGeomDrawEntry->m_lGeomControl & GEOMCONTROL_OWNER_BONES) && pGeomDrawEntry->Bones();
        if (!(pBaseGeom->m_lControl & BASEGEOM_LightDirty) && !bOwnerBones)
            continue;
        pBaseGeom->m_lControl &= ~BASEGEOM_LightDirty;
        if (!pBaseGeom->m_uListID)
            continue;
        if (pBaseGeom->m_lPotentialLightListChange)
            pBaseGeom->FixLightList();
        if (pBaseGeom->UpdateLight())
            pBaseGeom->UpdateLightListForGeom();
        if (pGeomDrawEntry->Bones() && !(pGeomDrawEntry->m_lGeomControl & GEOMCONTROL_OWNER_BONES))
            continue;
        if (SLightSetSDL *pSet = LightsStoreForGeom(pGeomDrawEntry))
            LightsGather(this, pGeomDrawEntry, pSet);
        if (!pGeomDrawEntry->Bones())
            UpdateStaticLights(pGeomDrawEntry);
    }
    // ZOldDrawBase::Update calls UpdateLight last before it builds the draw
    // list, so this is the hook between visibility and drawing.
    UpdateDynamicBeforeDraw();
}

// On the PS2, ZRenderPS2::Flip runs UpdateDynamic after the frame's DMA chain
// is built and before it is sent. The camera matrices, moving geometry
// matrices and deform bones it writes are only referenced by the chain, so the
// frame is drawn with the same poses its visibility was computed from. This
// port copies those matrices into the draw list while building it, so the
// update has to come first: run after Present, it left every frame drawn with
// the previous frame's camera while the sphere checks used the current one,
// and objects popped in and out at the trailing screen edge when turning.
//
// ZRenderPS2::Flip then runs the flip callbacks, still before the chain is
// sent. Geoms register them during visibility for data the chain only points
// at: ZHFlow::UpdateBones fills the crowd's bone buffers, which GetBones hands
// out afresh every frame, and places the attached accessories, and
// ZParticleBox moves its particles. This port reads that data while building
// the draw list, so the callbacks run here too. Run at Present, they left each
// crowd member skinned with whatever animation had its bone buffer the frame
// before, often another body, so the crowd swapped outfits every frame.
// Callbacks registered after this point still run in Flip.
void ZOldDrawSDL::UpdateDynamicBeforeDraw()
{
    m_bDynamicUpdatedForDraw = false;
    UpdateDynamic();
    m_bDynamicUpdatedForDraw = true;
    RenderUpdateFlipCallBacksSDL();
}

void ZOldDrawSDL::PrimInstanceFree(ZPrimInstDrawEntry *pPrimInstDrawEntry)
{
    ZPrimDrawEntry *pPrimDrawEntry = pPrimInstDrawEntry->m_pPrimDrawEntry;
    bool bWater = pPrimDrawEntry && pPrimDrawEntry->m_pPrim && pPrimDrawEntry->m_pPrim->lType == WATER_PRIM_TYPE;
    ZOldDrawBase::PrimInstanceFree(pPrimInstDrawEntry);
    LitMeshForgetInstance(pPrimInstDrawEntry);
    if (bWater)
        WaterPatchFree(pPrimInstDrawEntry);
}

struct SDebugCameraSDL {
    bool bParsed;
    bool bActive;
    float vPosition[3];
    float vTarget[3];
};

static const SDebugCameraSDL *DebugCamera()
{
    static SDebugCameraSDL s_Camera;
    if (s_Camera.bParsed)
        return &s_Camera;
    s_Camera.bParsed = true;
    const char *pszCamera = SDL_getenv("OPENBLOOD_CAMERA");
    float *pValues[6] = { &s_Camera.vPosition[0], &s_Camera.vPosition[1], &s_Camera.vPosition[2],
        &s_Camera.vTarget[0], &s_Camera.vTarget[1], &s_Camera.vTarget[2] };
    uint32 lNrValues = 0;
    while (pszCamera && *pszCamera && lNrValues != 6) {
        char *pszEnd = 0;
        *pValues[lNrValues] = static_cast<float>(SDL_strtod(pszCamera, &pszEnd));
        if (pszEnd == pszCamera)
            break;
        lNrValues++;
        pszCamera = *pszEnd ? pszEnd + 1 : pszEnd;
    }
    s_Camera.bActive = lNrValues == 6;
    return &s_Camera;
}

void ZOldDrawSDL::Update(ZRender *pUpdateRender)
{
    const SDebugCameraSDL *pDebugCamera = DebugCamera();
    if (pDebugCamera->bActive) {
        float vDirection[3];
        for (uint32 c = 0; c != 3; c++)
            vDirection[c] = pDebugCamera->vTarget[c] - pDebugCamera->vPosition[c];
        float vUp[3] = { 0.0f, 1.0f, 0.0f };
        float m0[9];
        createmat(m0, vDirection, vUp);
        for (uint32 a = 0; a != m_Views.Count(); a++) {
            ZCAMERA *pCamera = GetOldView(a)->GetDefaultCamera();
            if (pCamera)
                pCamera->SetRootTM(m0, pDebugCamera->vPosition);
        }
    }
    // A mod's free camera (obm.camera.set_override with move_camera, as the
    // built-in photo mode flies it).
    ZCAMERA *pRestore = 0;
    float mCamera[9], vCamera[3];
    for (uint32 a = 0; a != m_Views.Count(); a++) {
        ZCAMERA *pCamera = GetOldView(a)->GetDefaultCamera();
        if (PortModRenderOnlyCamera()) {
            if (!pCamera || !(pCamera->CameraCon & CAMERA_HM3_MAIN_CLASS))
                continue;
            pCamera->GetRootTM(mCamera, vCamera);
            if (PortModMoveMainCamera(pCamera)) {
                pRestore = pCamera;
                break;
            }
        } else {
            PortModMoveMainCamera(pCamera);
        }
    }
    ZOldDrawBase::Update(pUpdateRender);
    if (pRestore)
        pRestore->SetRootTM(mCamera, vCamera);
}

// The PS2 version's character shadows (ZOldDrawPS2::DrawShadow): HandleShadows
// picks up to eight caster and light pairs after the opaque geometry; the
// port draws them for the main view (shadowmapsdl.cpp). The receivers are
// found from the depth buffer rather than drawn again.
void ZOldDrawSDL::DrawShadow(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, const ZBaseGeom **pReceivers, uint32 lNrReceivers)
{
    (void)pReceivers;
    (void)lNrReceivers;
    QueueShadow(pLight, pCaster, 1.0f);
}

void ZOldDrawSDL::QueueShadow(const ZBaseGeom *pLight, const ZBaseGeom *pCaster, float fAlpha)
{
    if (!m_Views.Count() || !pCaster || !pCaster->m_lDrawId)
        return;
    ZOldViewSDL *pView = static_cast<ZOldViewSDL *>(GetOldView(0));
    // No GPU (a headless run): no draw list to draw into.
    if (!pView->DrawList()->pGpu)
        return;
    ShadowMapDraw(pView->DrawList(), pLight, pCaster, GetDrawEntry(pCaster->m_lDrawId), fAlpha);
}
