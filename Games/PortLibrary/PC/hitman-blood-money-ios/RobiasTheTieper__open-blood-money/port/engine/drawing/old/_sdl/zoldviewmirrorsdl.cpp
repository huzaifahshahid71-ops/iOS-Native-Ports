#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/pcmaterialsdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcmaterialfx.h"
#include "engine/system/_sdl/pcdata/pcwater.h"
#include "engine/drawing/old/_sdl/watersdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/highlightsdl.h"
#include "engine/drawing/old/_sdl/staticprojectionsdl.h"
#include "engine/drawing/old/_sdl/shadowmapsdl.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/zdrawidlist.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/debug/_sdl/tracesdl.h"

enum {
    MIRROR_SUBLIST_NONE = 0xf,
    MIRROR_LAYER_DOT3 = 0x4,
    MIRROR_LAYER_STATIC_SHADOWS = 0x6,
    MIRROR_LAYER_DEST_ALPHA = 0x10,
    MIRROR_MATERIAL_STRIPS = 0x0,
    MIRROR_MATERIAL_BONES = 0x1,
    MIRROR_MATERIAL_SPRITES = 0x2,
    MIRROR_MATERIAL_WIRE_STRIPS = 0x3,
    MIRROR_MATERIAL_SPLINES = 0x4,
    MIRROR_MATERIAL_BONE_VARIANT = 0x5,
    MIRROR_MATERIAL_NORMAL_MAP = 0x6,
    MIRROR_MATERIAL_SCATTER = 0x9,
    MIRROR_MATERIAL_WATER = 0xb,
    MIRROR_MATERIAL_NONE = 0xf,
    MIRROR_PRIM_TYPE_BONE_STRIPS = 1,
    MIRROR_PRIM_TYPE_BONE_VARIANT = 5,
    MIRROR_DRAWMODE_SURFACE = 0x10000,
    MIRROR_DRAWMODE_NO_CHARACTERS = 0x2000000,
    MIRROR_COLOR_MASK_RGB = 0x7
};

struct SCameraSaveSDL {
    ZMatrix RootToCamera;
    ZMatrix CameraToRoot;
    float RootToCamera44[16];
    float CameraToScreen[16];
    float RootToScreen[16];
    float RootToClip[16];
    float fDrawDistanceScale;
    float fSkyDepth;
    float fFogScale;
    float fFogAdd;
    uint32 lFogColor;
};

static void CameraSave(SCameraSaveSDL *pSave, const ZCameraViewEntrySDL *pCamera)
{
    pSave->RootToCamera = pCamera->m_RootToCamera;
    pSave->CameraToRoot = pCamera->m_CameraToRoot;
    SDL_memcpy(pSave->RootToCamera44, pCamera->m_RootToCamera44, sizeof(pSave->RootToCamera44));
    SDL_memcpy(pSave->CameraToScreen, pCamera->m_CameraToScreen, sizeof(pSave->CameraToScreen));
    SDL_memcpy(pSave->RootToScreen, pCamera->m_RootToScreen, sizeof(pSave->RootToScreen));
    SDL_memcpy(pSave->RootToClip, pCamera->m_RootToClip, sizeof(pSave->RootToClip));
    pSave->fDrawDistanceScale = pCamera->m_fDrawDistanceScale;
    pSave->fSkyDepth = pCamera->m_fSkyDepth;
    pSave->fFogScale = pCamera->m_fFogScale;
    pSave->fFogAdd = pCamera->m_fFogAdd;
    pSave->lFogColor = pCamera->m_lFogColor;
}

static void CameraRestore(ZCameraViewEntrySDL *pCamera, const SCameraSaveSDL *pSave)
{
    pCamera->m_RootToCamera = pSave->RootToCamera;
    pCamera->m_CameraToRoot = pSave->CameraToRoot;
    SDL_memcpy(pCamera->m_RootToCamera44, pSave->RootToCamera44, sizeof(pSave->RootToCamera44));
    SDL_memcpy(pCamera->m_CameraToScreen, pSave->CameraToScreen, sizeof(pSave->CameraToScreen));
    SDL_memcpy(pCamera->m_RootToScreen, pSave->RootToScreen, sizeof(pSave->RootToScreen));
    SDL_memcpy(pCamera->m_RootToClip, pSave->RootToClip, sizeof(pSave->RootToClip));
    pCamera->m_fDrawDistanceScale = pSave->fDrawDistanceScale;
    pCamera->m_fSkyDepth = pSave->fSkyDepth;
    pCamera->m_fFogScale = pSave->fFogScale;
    pCamera->m_fFogAdd = pSave->fFogAdd;
    pCamera->m_lFogColor = pSave->lFogColor;
}

// The reflected view keeps what lies this far (root units, about 1 cm) in
// front of the mirror plane. A mirror sits almost on its wall (the plane is
// only 0.01 in front of the mirror's centre), and the clip-space plane loses
// more than that to rounding once the camera is a few metres away: the wall
// then survives the clip and covers the whole reflection (the M10 washroom
// mirrors seen head-on in third person).
static const float MIRROR_CLIP_MARGIN = 1.0f;
// PC-data mode: the PC mirrors' glass sits up to about 2 units behind their
// wall's surface as the bound gives the plane (M12's toilets: the wall
// survives a 1-unit margin and covers the reflection; 3 units clears it). The
// PC renderer culls the wall there (every material but TwoSided culls back
// faces), which the converted records cannot say.
static const float MIRROR_CLIP_MARGIN_PC = 3.0f;

static void MirrorClipPlane(float *pClipPlane, const float *pRootToClip, const float *pMirrorPlane)
{
    float ClipToRoot[16];
    SDL_zeroa(ClipToRoot);
    RenderInvert44(ClipToRoot, pRootToClip);
    float fMargin = PcDataActive() ? MIRROR_CLIP_MARGIN_PC : MIRROR_CLIP_MARGIN;
    static const char *const s_pszMargin = SDL_getenv("OPENBLOOD_MIRROR_MARGIN");
    if (s_pszMargin)
        fMargin = static_cast<float>(SDL_atof(s_pszMargin));
    float Keep[4] = { -pMirrorPlane[0], -pMirrorPlane[1], -pMirrorPlane[2], -pMirrorPlane[3] - fMargin };
    for (uint32 r = 0; r != 4; r++)
        pClipPlane[r] = ClipToRoot[r * 4] * Keep[0] + ClipToRoot[r * 4 + 1] * Keep[1] + ClipToRoot[r * 4 + 2] * Keep[2] + ClipToRoot[r * 4 + 3] * Keep[3];
}

static void MirrorCameraFromSpace(ZOldViewBase *pView, ZCameraViewEntrySDL *pCamera, const ZCameraSpace *pCameraSpace)
{
    pCamera->m_CameraToRoot = pCameraSpace->m_CameraToRoot;
    tmat(pCamera->m_RootToCamera.m0[0], pCamera->m_CameraToRoot.m0[0]);
    vmmul(pCamera->m_RootToCamera.p0, pCamera->m_CameraToRoot.p0, pCamera->m_RootToCamera.m0[0]);
    vneg(pCamera->m_RootToCamera.p0);
    // The mirrored matrix must not be replaced by a mod's camera override, nor
    // recorded as the pose mods read.
    pCamera->UpdateMatrices(pView, pCameraSpace, false);
}

// The fog of a reflected view: its range and its 0xRRGGBB colour.
struct SReflectedFogSDL {
    float fNear;
    float fFar;
    uint32 lColor;
};

// Starts a reflected view (DrawMirror, DrawWaterReflectedView): saves the
// camera to pSaved and mirrors it to pCameraSpace, then draws with a clip
// plane at pMirrorPlane, lStencil, flipped culling and pFog (0: the camera's
// own fog), without recording shadows, highlights or static projections.
static void BeginReflectedView(ZOldViewBase *pView, SDrawListSDL *pList, ZCameraViewEntrySDL *pCamera, const ZCameraSpace *pCameraSpace,
    const float *pMirrorPlane, uint8 lStencil, const SReflectedFogSDL *pFog, SCameraSaveSDL *pSaved)
{
    CameraSave(pSaved, pCamera);
    MirrorCameraFromSpace(pView, pCamera, pCameraSpace);
    SDrawOverrideSDL Override;
    SDL_zero(Override);
    MirrorClipPlane(Override.ClipPlane, pCamera->m_RootToClip, pMirrorPlane);
    Override.lStencil = lStencil;
    Override.bOpaqueDestAlpha = true;
    Override.bFlipCull = true;
    if (pFog) {
        float fRange = pFog->fFar - pFog->fNear;
        pCamera->m_fFogScale = fRange > 0.0f ? 1.0f / fRange : 0.0f;
        pCamera->m_fFogAdd = fRange > 0.0f ? -pFog->fNear / fRange : 0.0f;
        Override.bFogColor = true;
        RenderUnpackRGB(Override.FogColor, pFog->lColor);
    }
    DrawListSetOverride(pList, &Override);
    ShadowMapSuspendRecording(true);
    HighlightSuspendRecording(true);
    StaticProjectionSuspendRecording(true);
}

static void EndReflectedView(SDrawListSDL *pList, ZCameraViewEntrySDL *pCamera, const SCameraSaveSDL *pSaved)
{
    ShadowMapSuspendRecording(false);
    HighlightSuspendRecording(false);
    StaticProjectionSuspendRecording(false);
    DrawListClearOverride(pList);
    CameraRestore(pCamera, pSaved);
}

static const SPrimHeaderStripMirror *MirrorHeader(ZGeomViewEntry *pMirrorGeomViewEntry)
{
    ZPrimInstViewEntry *pPrimInst = pMirrorGeomViewEntry ? pMirrorGeomViewEntry->m_pFirstPrim : 0;
    if (!pPrimInst || !pPrimInst->DrawEntry() || !pPrimInst->DrawEntry()->m_pPrimDrawEntry)
        return 0;
    const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(pPrimInst->DrawEntry()->m_pPrimDrawEntry->m_pPrim);
    if (pPrim->lType == MIRROR_PRIM_TYPE_BONE_VARIANT)
        pPrim = static_cast<const SPrimDrawSetup *>(ResolvePrim(static_cast<const SPrimBoneStripVariant *>(pPrim)->lPrim));
    if (!pPrim)
        return 0;
    return static_cast<const SPrimHeaderStripMirror *>(static_cast<const void *>(ResolvePrim(pPrim->lTempHeader)));
}

static bool MirrorNoCharacters(ZGeomViewEntry *pMirrorGeomViewEntry)
{
    ZPrimInstViewEntry *pPrimInst = pMirrorGeomViewEntry ? pMirrorGeomViewEntry->m_pFirstPrim : 0;
    if (!pPrimInst || !pPrimInst->DrawEntry() || !pPrimInst->DrawEntry()->m_pPrimDrawEntry)
        return false;
    const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(pPrimInst->DrawEntry()->m_pPrimDrawEntry->m_pPrim);
    return (pPrim->lDrawMode & MIRROR_DRAWMODE_NO_CHARACTERS) != 0;
}

static void MirrorStepState(SDrawStateSDL *pState, uint32 lStep)
{
    DrawStateOpaque(pState);
    if (lStep == MIRROR_STEP_MASK) {
        pState->bDepthWrite = 0;
        pState->lColorMask = MIRROR_COLOR_MASK_RGB;
        pState->lStencil = DRAW_STENCIL_WRITE;
    } else if (lStep == MIRROR_STEP_CLEAR_DEPTH) {
        pState->lDepthTest = DRAW_DEPTH_ALWAYS;
        pState->lColorMask = 0;
        pState->lStencil = DRAW_STENCIL_EQUAL;
    } else {
        pState->lDepthTest = DRAW_DEPTH_ALWAYS;
        pState->lColorMask = 0;
        pState->lStencil = DRAW_STENCIL_CLEAR;
    }
}

void ZOldViewSDL::DrawMirrorSurface(ZGeomViewEntry *pMirrorGeomViewEntry, ZCameraViewEntrySDL *pCamera, uint32 lStep, uint32 lFogColor)
{
    SDrawListSDL *pList = DrawList();
    for (ZPrimInstViewEntry *pPrimInst = pMirrorGeomViewEntry->m_pFirstPrim; pPrimInst; pPrimInst = pPrimInst->m_pNextGeomPrim) {
        ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst->DrawEntry();
        if (!pPrimInstDraw || !pPrimInstDraw->m_pPrimDrawEntry)
            continue;
        const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(pPrimInstDraw->m_pPrimDrawEntry->m_pPrim);
        if (!pPrim || pPrim->lType != MIRROR_MATERIAL_STRIPS || !(pPrim->lDrawMode & MIRROR_DRAWMODE_SURFACE))
            continue;
        const SMeshSDL *pMesh = MeshForDraw(pList, pPrim);
        if (!pMesh)
            continue;
        SDrawUniformsSDL Vertex;
        StripsUniforms(pMirrorGeomViewEntry, pCamera, pPrim, 0, &Vertex);
        SFragmentUniformsSDL Fragment;
        SDL_zero(Fragment);
        if (lStep == MIRROR_STEP_MASK) {
            Vertex.FogDepth[0] = 0.0f;
            Vertex.FogDepth[1] = 1.0f;
            RenderUnpackRGB(Fragment.FogColor, lFogColor);
            Fragment.FogColor[3] = 1.0f;
        } else if (lStep == MIRROR_STEP_CLEAR_DEPTH) {
            for (uint32 r = 0; r != 4; r++)
                Vertex.ObjectToClip[r * 4 + 2] = 0.0f;
        }
        SDrawStateSDL State;
        MirrorStepState(&State, lStep);
        uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
        for (uint32 i = 0; i != pMesh->lNrSubMeshes; i++) {
            const SPrimDecodeSubMesh *pSubMesh = &pMesh->pSubMeshes[i];
            if (pSubMesh->lFlags & PRIMDECODE_HIDDEN || !pSubMesh->lNrIndices)
                continue;
            DrawListAddMesh(pList, &State, 0, DRAW_SAMPLER_POINT_CLAMP, lUniforms, 0, pMesh->pVertexBuffer, pMesh->pIndexBuffer, true,
                pSubMesh->lFirstIndex, pSubMesh->lNrIndices, pSubMesh->lFirstVertex);
        }
    }
}

void ZOldViewSDL::DrawMirrorEntry(const ZSortEntry *pEntry, bool bNoCharacters)
{
    uint32 lLayer = pEntry->Layer();
    uint32 lMaterial = pEntry->MaterialType();
    if (lLayer == MIRROR_LAYER_STATIC_SHADOWS || lLayer == MIRROR_LAYER_DEST_ALPHA)
        return;
    if (lMaterial == MIRROR_MATERIAL_WATER || lMaterial == MIRROR_MATERIAL_SCATTER || lMaterial == MIRROR_MATERIAL_NONE)
        return;
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    if (!pPrimInst || !pPrimInst->DrawEntry() || !pPrimInst->DrawEntry()->m_pPrimDrawEntry || !pPrimInst->m_pGeomViewEntry)
        return;
    if (lMaterial == MIRROR_MATERIAL_SPRITES) {
        DrawSprites(pEntry);
        return;
    }
    const SPrims *pPrim = pPrimInst->DrawEntry()->m_pPrimDrawEntry->m_pPrim;
    if (pPrim->lType == MIRROR_MATERIAL_WATER || pPrim->lType == MIRROR_MATERIAL_SCATTER)
        return;
    if (bNoCharacters && (pPrim->lType == MIRROR_PRIM_TYPE_BONE_STRIPS || pPrim->lType == MIRROR_PRIM_TYPE_BONE_VARIANT || pPrimInst->m_pGeomViewEntry->DrawEntry()->Owner()))
        return;
    if (lMaterial == MIRROR_MATERIAL_BONES || lMaterial == MIRROR_MATERIAL_BONE_VARIANT) {
        DrawBoneStrips(pEntry);
        return;
    }
    if (PcDataActive()) {
        if (const SPcMaterialExtension *pExt = PcMaterialExtension(pPrim)) {
            if (pExt->lTechnique == PCMATFX_TECH_MIRROR)
                return;
            if (pExt->lTechnique != PCMATFX_TECH_GLASS && pExt->lTechnique != PCMATFX_TECH_GLASS_SURFACE) {
                DrawPcMaterial(pEntry);
                return;
            }
        }
    }
    if (lLayer == MIRROR_LAYER_DOT3 || lMaterial == MIRROR_MATERIAL_NORMAL_MAP || lMaterial == MIRROR_MATERIAL_WIRE_STRIPS ||
        lMaterial == MIRROR_MATERIAL_SPLINES) {
        DrawStrips(pEntry);
        return;
    }
    if (lMaterial == MIRROR_MATERIAL_STRIPS && !DrawLitStrips(pEntry))
        DrawStrips(pEntry);
}

void ZOldViewSDL::DrawMirror(ZOldDrawIdListMirror *pMirror, ZCameraViewEntrySDL *pCamera, const ZSortEntry *pDrawEntries, uint32 lNrEntries)
{
    ZGeomViewEntry *pMirrorGeomViewEntry = pMirror->GetGeomViewEntry();
    if (!pMirrorGeomViewEntry || !pMirrorGeomViewEntry->m_pFirstPrim || !pMirrorGeomViewEntry->m_pFirstPrim->IsActive())
        return;
    ZCameraSpace CameraSpace;
    CameraSpace = pCamera->DrawEntry()->m_pCamera;
    bool bVisible = pMirror->UpdateCameraSpace(&CameraSpace);
    // OPENBLOOD_TRACE_MIRRORS=1: every 100 frames, each mirror drawn and its
    // sub-list (the PC-data Mirror class, pc_shading, is drawn this way).
    if (TraceLevelSDL(TRACE_MIRRORS) && g_pSysInterface->m_lFrameCount % 100 == 0) {
        ZGeomDrawEntry *pGeomDraw = pMirrorGeomViewEntry->DrawEntry();
        float Plane[4];
        pMirror->GetMirrorPlane(Plane);
        SDL_Log("mirror: frame %u %s: %u entries, %s, plane %.2f %.2f %.2f %.0f", g_pSysInterface->m_lFrameCount,
            pGeomDraw && pGeomDraw->m_pBaseGeom ? pGeomDraw->m_pBaseGeom->Name() : "?", lNrEntries, bVisible ? "visible" : "not visible", Plane[0],
            Plane[1], Plane[2], Plane[3]);
    }
    if (!bVisible)
        return;
    const SPrimHeaderStripMirror *pHeader = MirrorHeader(pMirrorGeomViewEntry);
    bool bMirrorFog = pHeader && pHeader->m_fFOGFar != 0.0f;
    uint32 lMirrorFogColor = bMirrorFog ? pHeader->m_lFOGColor : 0;
    SDrawListSDL *pList = DrawList();
    DrawMirrorSurface(pMirrorGeomViewEntry, pCamera, MIRROR_STEP_MASK, lMirrorFogColor);
    DrawMirrorSurface(pMirrorGeomViewEntry, pCamera, MIRROR_STEP_CLEAR_DEPTH, 0);
    float MirrorPlane[4];
    pMirror->GetMirrorPlane(MirrorPlane);
    static const bool s_bMirrorDebug = SDL_getenv("OPENBLOOD_MIRROR_DEBUG") != 0;
    SReflectedFogSDL Fog;
    SDL_zero(Fog);
    if (bMirrorFog) {
        Fog.fNear = pHeader->m_fFOGNear;
        Fog.fFar = pHeader->m_fFOGFar;
        Fog.lColor = lMirrorFogColor;
    }
    bool bNoCharacters = MirrorNoCharacters(pMirrorGeomViewEntry);
    SCameraSaveSDL Saved;
    BeginReflectedView(this, pList, pCamera, &CameraSpace, MirrorPlane, s_bMirrorDebug ? DRAW_STENCIL_OFF : DRAW_STENCIL_EQUAL, bMirrorFog ? &Fog : 0,
        &Saved);
    for (uint32 a = 0; a != lNrEntries; a++) {
        DrawMirrorEntry(&pDrawEntries[a], bNoCharacters);
        if (TraceLevelSDL(TRACE_MIRRORS) && g_pSysInterface->m_lFrameCount % 100 == 0) {
            ZPrimInstViewEntry *pPrimInst = pDrawEntries[a].m_pPrimInstViewEntry;
            ZGeomViewEntry *pGeomViewEntry = pPrimInst ? pPrimInst->m_pGeomViewEntry : 0;
            ZGeomDrawEntry *pGeomDraw = pGeomViewEntry ? pGeomViewEntry->DrawEntry() : 0;
            const SPrimDrawSetup *pPrim = pPrimInst && pPrimInst->DrawEntry() && pPrimInst->DrawEntry()->m_pPrimDrawEntry
                ? static_cast<const SPrimDrawSetup *>(pPrimInst->DrawEntry()->m_pPrimDrawEntry->m_pPrim)
                : 0;
            float p0[3] = { 0.0f, 0.0f, 0.0f };
            if (pGeomDraw)
                SDL_memcpy(p0, pGeomDraw->m_RootMatrix.p0, sizeof(p0));
            SDL_Log("mirror:   entry %s at %.0f %.0f %.0f: material %u layer %u, draw mode 0x%x", pGeomDraw && pGeomDraw->m_pBaseGeom ? pGeomDraw->m_pBaseGeom->Name() : "?",
                p0[0], p0[1], p0[2], pDrawEntries[a].MaterialType(), pDrawEntries[a].Layer(), pPrim ? static_cast<uint32>(pPrim->lDrawMode) : 0);
        }
    }
    EndReflectedView(pList, pCamera, &Saved);
    DrawMirrorSurface(pMirrorGeomViewEntry, pCamera, MIRROR_STEP_RESTORE, 0);
}

uint32 ZOldViewSDL::DrawMirrors(ZCameraViewEntrySDL *pCamera, const ZSortEntry *pDrawEntries, uint32 lNrEntries)
{
    uint32 a = 0;
    while (a != lNrEntries && pDrawEntries[a].SubListId() != MIRROR_SUBLIST_NONE) {
        uint32 lListId = pDrawEntries[a].SubListId();
        uint32 b = a;
        while (b != lNrEntries && pDrawEntries[b].SubListId() == lListId)
            b++;
        ZOldDrawIdList *pList = FindDrawIdList(lListId);
        if (pList && pList->m_lType == ZOldDrawIdList::MIRROR)
            DrawMirror(static_cast<ZOldDrawIdListMirror *>(pList), pCamera, &pDrawEntries[a], b - a);
        // A water mirror group's reflected view is drawn with its water
        // (DrawWater), as ZOldViewPS2::Draw keeps m_pMirrorStartIndices for
        // DrawWaterMirrors. Only PC-data water patches make mirror groups.
        else if (pList && pList->m_lType == ZOldDrawIdList::MIRRORGROUP)
            WaterRecordMirrorGroup(static_cast<ZOldDrawIdListMirrorGroup *>(pList), &pDrawEntries[a], b - a);
        a = b;
    }
    return a;
}

// The reflected view of a water mirror group's sub-list, drawn with the
// mirrored camera and a clip plane at the water (the PC's
// ZRenderEntryReflectorD3D, PC 0x4b7710, renders it the same way into
// mapReflection2D).
void ZOldViewSDL::DrawWaterReflectedView(ZOldDrawIdListMirrorGroup *pGroup, ZCameraViewEntrySDL *pCamera, ZCameraSpace *pCameraSpace,
    const ZSortEntry *pDrawEntries, uint32 lNrEntries, uint8 lStencil, const SPcWaterExtension *pPc)
{
    SDrawListSDL *pList = DrawList();
    float MirrorPlane[4];
    pGroup->GetMirrorPlane(MirrorPlane);
    // PC reflector fog (FUN_004b8290:6079-6083): PROPERTY_REFLECTION2D stores
    // near/far as fractions of ZCAMERA::Far and fog colour as 0xAARRGGBB.
    ZCAMERA *pZCamera = pCamera->DrawEntry() ? pCamera->DrawEntry()->m_pCamera : 0;
    bool bFog = pPc && pPc->fMirrorFogFar != 0.0f && pZCamera;
    SReflectedFogSDL Fog;
    SDL_zero(Fog);
    if (bFog) {
        Fog.fNear = pZCamera->Far * pPc->fMirrorFogNear;
        Fog.fFar = pZCamera->Far * pPc->fMirrorFogFar;
        Fog.lColor = pPc->lMirrorFogColor;
    }
    SCameraSaveSDL Saved;
    BeginReflectedView(this, pList, pCamera, pCameraSpace, MirrorPlane, lStencil, bFog ? &Fog : 0, &Saved);
    for (uint32 a = 0; a != lNrEntries; a++)
        DrawMirrorEntry(&pDrawEntries[a], false);
    EndReflectedView(pList, pCamera, &Saved);
}

// The PC clears mapReflection2D with the camera's background colour before it
// draws the reflected views (FUN_004b8a50, PC 0x4b8a50: the clear command
// FUN_004b1bb0 with ZCAMERA::BackCol, +0x54, as the frame's clear uses it).
uint32 WaterReflectionClearColor(ZCameraViewEntrySDL *pCamera)
{
    ZCAMERA *pZCamera = pCamera && pCamera->DrawEntry() ? pCamera->DrawEntry()->m_pCamera : 0;
    if (!pZCamera)
        return GsRoomFogColor();
    return pZCamera->BackCol == 1 ? 0 : pZCamera->BackCol & 0xffffff;
}

// A water mirror group's reflection for the PC water surface.
//
// By default the reflected view covers the whole view, as the PC's planar
// reflection target does: it is drawn into the reflection target with a depth
// target of its own, over the camera's background colour
// (WaterReflectionClearColor), so a bump offset that reaches
// past a patch's edge still samples the reflection.
//
// With OPENBLOOD_WATER_STENCIL_REFLECTION=1 it is the first version
// (ZOldViewPS2::DrawWaterMirrors with BeginWaterMirrors): the reflected view is
// drawn into the frame only where the group's water surfaces are visible, the
// frame is copied to the reflection target for the water to sample, and the
// water depth is put back. The steps are DrawMirror's: a stencil mask in the
// mirror fog colour (here the room fog), depth cleared inside it, the mirrored
// camera with a clip plane at the water, then the surfaces' depth restored and
// the stencil cleared. The water draw that follows covers every masked pixel.
bool ZOldViewSDL::DrawWaterMirrorGroup(ZOldDrawIdListMirrorGroup *pGroup, ZCameraViewEntrySDL *pCamera, const ZSortEntry *pWater,
    uint32 lNrWater, const ZSortEntry *pDrawEntries, uint32 lNrEntries, const SPcWaterExtension *pPc)
{
    ZCameraSpace CameraSpace;
    CameraSpace = pCamera->DrawEntry()->m_pCamera;
    if (!pGroup->UpdateCameraSpace(&CameraSpace))
        return false;
    uint8 lGroup = pGroup->GetGroupId();
    uint32 lFogColor = GsRoomFogColor();
    uint32 lClearColor = WaterReflectionClearColor(pCamera);
    SDrawListSDL *pList = DrawList();
    static int32 s_lStencilReflection = -1;
    if (s_lStencilReflection < 0)
        s_lStencilReflection = SDL_getenv("OPENBLOOD_WATER_STENCIL_REFLECTION") && SDL_atoi(SDL_getenv("OPENBLOOD_WATER_STENCIL_REFLECTION")) ? 1 : 0;
    SDL_GPUTexture *pTarget = s_lStencilReflection ? 0 : GpuReflectTarget(pList->pGpu);
    SDL_GPUTexture *pDepth = pTarget ? GpuReflectDepthTarget(pList->pGpu) : 0;
    if (pTarget && pDepth) {
        DrawListAddTargetPass(pList, pTarget, true, pDepth, true);
        DrawListFillRect(pList, 0.0f, 0.0f, static_cast<float>(GPU_TARGET_WIDTH), static_cast<float>(GPU_TARGET_HEIGHT), lClearColor, true, false);
        DrawWaterReflectedView(pGroup, pCamera, &CameraSpace, pDrawEntries, lNrEntries, DRAW_STENCIL_OFF, pPc);
        DrawListAddPass(pList, 0, 0, 0, false);
        return true;
    }
    DrawWaterSurfaces(pWater, lNrWater, lGroup, MIRROR_STEP_MASK, lFogColor);
    DrawWaterSurfaces(pWater, lNrWater, lGroup, MIRROR_STEP_CLEAR_DEPTH, 0);
    DrawWaterReflectedView(pGroup, pCamera, &CameraSpace, pDrawEntries, lNrEntries, DRAW_STENCIL_EQUAL, pPc);
    WaterCopyFrame(pList, true);
    DrawWaterSurfaces(pWater, lNrWater, lGroup, MIRROR_STEP_RESTORE, 0);
    return true;
}

void MirrorSurfaceState(SDrawStateSDL *pState, uint32 lStep)
{
    MirrorStepState(pState, lStep);
}
