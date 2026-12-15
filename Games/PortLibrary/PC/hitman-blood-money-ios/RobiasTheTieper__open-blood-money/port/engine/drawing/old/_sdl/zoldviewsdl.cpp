#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/viewportsdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/mods/_sdl/modglb.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/drawing/old/_sdl/litmeshsdl.h"
#include "engine/drawing/old/_sdl/postfiltersdl.h"
#include "engine/drawing/old/_sdl/ptrtablesdl.h"
#include "engine/drawing/old/_sdl/enhancesdl.h"
#include "engine/drawing/old/_sdl/blobshadowsdl.h"
#include "engine/drawing/old/_sdl/highlightsdl.h"
#include "engine/drawing/old/_sdl/shadowmapsdl.h"
#include "engine/drawing/old/_sdl/drawtracesdl.h"
#include "engine/drawing/old/_sdl/watersdl.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/zoldviewps2.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/zolddrawarray.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "hitman3/camera/_sdl/overlaywidescreensdl.h"
#include "hitman3/gui/_sdl/pchudsdl.h"
#include "engine/debug/_sdl/tracesdl.h"

// A sprite quad larger than this many pixels cannot be meaningful for a
// 512x448 picture and comes from a transform that is not set up yet.
enum { SPRITE_MAX_EXTENT = 8192 };

enum {
    MATERIAL_STRIPS = 0x0,
    MATERIAL_BONES = 0x1,
    MATERIAL_SPRITES = 0x2,
    MATERIAL_WIRE_STRIPS = 0x3,
    MATERIAL_SPLINES = 0x4,
    MATERIAL_BONE_VARIANT = 0x5,
    MATERIAL_NORMAL_MAP = 0x6,
    MATERIAL_SCATTER = 0x9,
    MATERIAL_WATER = 0xb,
    VIEW_DEFERRED_WATER_MAX = 16,
    LAYER_STATIC_SHADOWS = 0x6,
    MATERIAL_POST_EFFECT = 0xd,
    PRIM_TYPE_STRIPS = 0,
    PRIM_TYPE_WIRE_STRIPS = 3,
    PRIM_TYPE_SPLINES = 4,
    PRIM_TYPE_STRIPS_DOT3 = 6,
    PRIM_DRAWMODE_HIDDEN = 0x800000,
    PRIM_DRAWMODE_MIRROR = 0x10000,
    LIGHT_WHITE = 0x80,
    LIGHT_ALPHA = 0x7f,
    MATERIAL_BREAK = 0xf,
    CAMERA_2D_OVERLAY = 0x8000,
    CAMERA_TYPE_PERSPECTIVE = 0,
    CAMERA_TYPE_LETTERBOX = 4,
    CAMERA_TYPE_ORTHO_2D = 5,
    PRIMINST_CONTROL_LOCAL_TRANSFER = 0x4,
    MATERIAL_TYPE_COUNT = 16,
    SORT_TEXTURE_NONE = 0x7ff,
    SORT_SUBLIST_LAST = 0xf,
    POST_EFFECT_TEXTURE_PRIORITY = 23,
    POST_EFFECT_USER_PRIORITY = 9,
    // ZOldViewPS2::AddAlwaysDrawMaterials sorts its shadow break at layer 7,
    // user priority 7.
    SHADOW_BREAK_PRIORITY = 7,
    // CalcTexturePrioity's first layer of blended or additive geometry,
    // sprites and grass, after the opaque scenery and the characters.
    LAYER_FIRST_BLENDED = 15,
    PRIMINST_IN_MAIN_LIST = 0x8000
};

static const float GS_SCREEN_CENTER = 2048.0f;
static const float SPRITE_HALF = 0.5f;
static const float SPRITE_NEAR = 4.99997f;
static const float SPRITE_FAR = 1000000.0f;
static bool s_bReportedMaterial[MATERIAL_TYPE_COUNT];
static bool s_bReportedSpriteType[8];

static const float GS_SCREEN_LEFT = GS_SCREEN_CENTER - GPU_TARGET_WIDTH / 2;

void GsScreenToClip(float *pScreenToClip)
{
    GpuScreenToClip(pScreenToClip, GS_SCREEN_LEFT, GS_SCREEN_CENTER - GPU_TARGET_HEIGHT / 2);
}

// In widescreen a flat-coloured sprite covering the whole 4:3 picture (a fade,
// a dimmed background) covers the whole wider picture. Textured ones keep their
// size, so 2D art is not stretched.
static void WidenFullScreenSprite(float *pfLeft, float *pfRight)
{
    float *pfMin = *pfLeft <= *pfRight ? pfLeft : pfRight;
    float *pfMax = *pfLeft <= *pfRight ? pfRight : pfLeft;
    float fMin = *pfMin - GS_SCREEN_LEFT;
    float fMax = *pfMax - GS_SCREEN_LEFT;
    if (fMin > 0.0f || fMax < static_cast<float>(GPU_TARGET_WIDTH))
        return;
    GpuWidenScreenEdges(&fMin, &fMax);
    *pfMin = fMin + GS_SCREEN_LEFT;
    *pfMax = fMax + GS_SCREEN_LEFT;
}

bool DebugColors()
{
    static int s_lDebug = -1;
    if (s_lDebug < 0)
        s_lDebug = SDL_getenv("OPENBLOOD_DEBUG_COLORS") ? 1 : 0;
    return s_lDebug != 0;
}

void DebugColor(uint8 *pColor, const void *pKey)
{
    const uint32 lHash = PtrHashSDL(pKey);
    pColor[0] = static_cast<uint8>(0x40 | (lHash >> 24 & 0x7f));
    pColor[1] = static_cast<uint8>(0x40 | (lHash >> 16 & 0x7f));
    pColor[2] = static_cast<uint8>(0x40 | (lHash >> 8 & 0x7f));
    pColor[3] = 0x40;
}

static void TransformPoint(float *pOut, const float *pPoint, const float *pMatrix)
{
    for (uint32 i = 0; i != 4; i++)
        pOut[i] = pPoint[0] * pMatrix[i] + pPoint[1] * pMatrix[4 + i] + pPoint[2] * pMatrix[8 + i] + pMatrix[12 + i];
}

ZCameraViewEntrySDL::ZCameraViewEntrySDL()
{
    SDL_zero(m_RootToCamera44);
    SDL_zero(m_CameraToScreen);
    SDL_zero(m_RootToScreen);
    SDL_zero(m_RootToClip);
    SDL_zero(m_lScissor);
    m_fDrawDistanceScale = 1.0f;
    m_fSkyDepth = 0.0f;
    m_fFogScale = 0.0f;
    m_fFogAdd = 0.0f;
    m_lFogColor = 0;
    m_lBlendedFirstCall = 0;
    m_lBlendedFrame = 0xffffffff;
}

void ZCameraViewEntrySDL::Update(ZOldViewBase *pViewBase)
{
    ZCameraViewEntry::Update(pViewBase);
    ZCameraSpace CameraSpace;
    CameraSpace = DrawEntry()->m_pCamera;
    UpdateMatrices(pViewBase, &CameraSpace);
}

void ZCameraViewEntrySDL::UpdateMatrices(ZOldViewBase *pViewBase, const ZCameraSpace *pCameraSpace, bool bModCamera)
{
    float CameraToView[16];
    float ScreenToClip[16];
    // Only the GPU projection and fog use the extended range. Room traversal,
    // camera messages and draw callbacks receive the original camera.
    m_fDrawDistanceScale = PortDrawDistanceScale(pCameraSpace);
    ZCameraSpace projection = *pCameraSpace;
    projection.m_fFar *= m_fDrawDistanceScale;
    ZCAMERA *pCam = DrawEntry() ? DrawEntry()->m_pCamera : 0;
    const bool bMainPersp = bModCamera && pCam && !(pCam->CameraCon & CAMERA_2D_OVERLAY) && pCam->CameraType == CAMERA_TYPE_PERSPECTIVE;
    if (bMainPersp) {
        if (PortModGetCameraOverride(m_CameraToRoot.p0, m_CameraToRoot.m0[0])) {
            tmat(m_RootToCamera.m0[0], m_CameraToRoot.m0[0]);
            vmmul(m_RootToCamera.p0, m_CameraToRoot.p0, m_RootToCamera.m0[0]);
            vneg(m_RootToCamera.p0);
        }
        PortModRecordCameraPose(m_CameraToRoot.p0, m_CameraToRoot.m0[0]);
    }
    CalcCameraToView(CameraToView, pViewBase->Viewport(), &projection, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT, 0, 1);
    GsScreenToClip(ScreenToClip);
    SDL_memcpy(m_CameraToScreen, CameraToView, sizeof(m_CameraToScreen));
    if (PortIsOverlayCamera(pCam)) {
        // The overlay camera's masks (binoculars, keyhole, closet, scope) and
        // the picture-in-picture border are modelled for the PS2's 512 x 448,
        // where the GS samples a pixel at its top left corner: the inset's
        // border ends at y 447.5, which still covers row 447 there. Drawn
        // larger, the last half row falls outside, and the bottom row or two
        // of the screen showed the picture behind (M02's security camera
        // inset). The view is grown about the screen's centre by a little
        // over half a pixel at each edge, as the native sampling reaches.
        const float fGrowX = (GPU_TARGET_WIDTH + 1.25f) / GPU_TARGET_WIDTH;
        const float fGrowY = (GPU_TARGET_HEIGHT + 1.25f) / GPU_TARGET_HEIGHT;
        for (uint32 k = 0; k != 4; k++) {
            float *pRow = &m_CameraToScreen[k * 4];
            pRow[0] = fGrowX * pRow[0] + (1.0f - fGrowX) * GS_SCREEN_CENTER * pRow[3];
            pRow[1] = fGrowY * pRow[1] + (1.0f - fGrowY) * GS_SCREEN_CENTER * pRow[3];
        }
    }
    float fHudLeft, fHudScaleX, fHudScaleY;
    if (PortPcHudCameraScale(pCam, &fHudLeft, &fHudScaleX, &fHudScaleY)) {
        // The PC version's HUD size (pchudsdl.h): the HUD camera's unit becomes
        // one window pixel, counted from the HUD area's top left.
        // The game places its HUD half a pixel up and left (ZWINOBJ::Draw,
        // ZOSD's sprites), which on the PC's Direct3D 9, whose pixel centres
        // are whole numbers, puts each texel on one pixel; here pixel centres
        // are at halves, so half a window pixel is added back to keep the
        // pictures and the text sharp.
        const float fTop = GS_SCREEN_CENTER - GPU_TARGET_HEIGHT / 2;
        const float fAddX = GS_SCREEN_LEFT + fHudLeft - fHudScaleX * GS_SCREEN_LEFT + 0.5f * fHudScaleX;
        const float fAddY = fTop - fHudScaleY * fTop + 0.5f * fHudScaleY;
        for (uint32 k = 0; k != 4; k++) {
            float *pRow = &m_CameraToScreen[k * 4];
            pRow[0] = fHudScaleX * pRow[0] + fAddX * pRow[3];
            pRow[1] = fHudScaleY * pRow[1] + fAddY * pRow[3];
        }
    } else if (PortPcMenuCameraScale(pCam, &fHudScaleX, &fHudScaleY)) {
        // PC-sized 2D menus: 1 menu unit = 1 square window pixel, centred about
        // the screen centre (GS_SCREEN_CENTER, GS_SCREEN_CENTER).
        const float fCx = GS_SCREEN_CENTER;
        const float fCy = GS_SCREEN_CENTER;
        const float fAddX = fCx * (1.0f - fHudScaleX) + 0.5f * fHudScaleX;
        const float fAddY = fCy * (1.0f - fHudScaleY) + 0.5f * fHudScaleY;
        for (uint32 k = 0; k != 4; k++) {
            float *pRow = &m_CameraToScreen[k * 4];
            pRow[0] = fHudScaleX * pRow[0] + fAddX * pRow[3];
            pRow[1] = fHudScaleY * pRow[1] + fAddY * pRow[3];
        }
    }
    mload44(m_RootToCamera44, &m_RootToCamera);
    mmmul44(m_RootToScreen, m_RootToCamera44, m_CameraToScreen);
    mmmul44(m_RootToClip, m_RootToScreen, ScreenToClip);
    m_fSkyDepth = 0.0f;
    if (!projection.m_bIsOrthogonal && projection.m_fFar > projection.m_fNear && projection.m_fNear > 0.0f) {
        // The depth a camera-space point (0, 0, z) gets, and the clip w of
        // the near plane: the sky pack's depth c / w stays below the scenery's
        // depth at 99.9 % of the far plane for everything past the near plane.
        float CameraToClip[16];
        mmmul44(CameraToClip, m_CameraToScreen, ScreenToClip);
        const float fZ = projection.m_fFar * 0.999f;
        const float fFarW = fZ * CameraToClip[11] + CameraToClip[15];
        const float fNearW = projection.m_fNear * CameraToClip[11] + CameraToClip[15];
        const float fFarDepth = fFarW > 0.0f ? (fZ * CameraToClip[10] + CameraToClip[14]) / fFarW : 0.0f;
        if (fNearW > 0.0f && fFarDepth > 0.0f)
            m_fSkyDepth = 0.5f * fFarDepth * fNearW;
    }
    // In PC-data mode, scene fog ranges are authored for PC view distances;
    // scaling fog near/far by draw_distance wipes out atmospheric haze.
    const float fFogDistanceScale = PcDataActive() ? 1.0f : m_fDrawDistanceScale;
    float fFogNear = pCameraSpace->GetFogNear() * fFogDistanceScale;
    float fFogFar = pCameraSpace->GetFogFar() * fFogDistanceScale;
    float fRange = fFogFar - fFogNear;
    m_fFogScale = fRange > 0.0f ? 1.0f / fRange : 0.0f;
    m_fFogAdd = fRange > 0.0f ? -fFogNear / fRange : 0.0f;
    m_lFogColor = pCameraSpace->m_lFogColor;
    // OPENBLOOD_TRACE_FOG=N: every Nth camera update, its fog.
    static uint32 s_lTraceFogCount;
    const int32 lTraceFog = TraceLevelSDL(TRACE_FOG);
    if (lTraceFog > 0 && s_lTraceFogCount++ % static_cast<uint32>(lTraceFog) == 0)
        SDL_Log("fog: camera near %.0f far %.0f colour %08x, root colour %08x, draw distance x %.2f, eye %.0f %.0f %.0f, axis z %.2f %.2f %.2f",
            pCameraSpace->GetFogNear(), pCameraSpace->GetFogFar(), pCameraSpace->m_lFogColor, GsRoomFogColor(), m_fDrawDistanceScale,
            m_CameraToRoot.p0[0], m_CameraToRoot.p0[1], m_CameraToRoot.p0[2], m_CameraToRoot.m0[2][0], m_CameraToRoot.m0[2][1],
            m_CameraToRoot.m0[2][2]);
}

void ZCameraViewEntrySDL::CalcScissor(ZOldViewBase *pViewBase)
{
    ZCameraSpace CameraSpace;
    CameraSpace = DrawEntry()->m_pCamera;
    float View[4];
    CameraSpace.GetViewport(View);
    const uint32 *pViewPort = pViewBase->Viewport();
    const uint32 *pScissorOverride = pViewBase->GetScissorOverride();
    const bool bScissorOverride = pScissorOverride[2] != pScissorOverride[0];
    if (bScissorOverride)
        pViewPort = pScissorOverride;
    int32 lWidth = static_cast<int32>(static_cast<float>(pViewPort[2] - pViewPort[0]) - 1.0f);
    int32 lHeight = static_cast<int32>(static_cast<float>(pViewPort[3] - pViewPort[1]) - 1.0f);
    m_lScissor[0] = static_cast<int32>(View[0] * lWidth + 0.5f) + pViewPort[0];
    m_lScissor[1] = static_cast<int32>((View[0] + View[2]) * lWidth + 0.5f) + pViewPort[0];
    m_lScissor[2] = static_cast<int32>(View[1] * lHeight + 0.5f) + pViewPort[1];
    m_lScissor[3] = static_cast<int32>((View[1] + View[3]) * lHeight + 0.5f) + pViewPort[1];
    float fMenuScaleX, fMenuScaleY;
    ZCAMERA *pCam = DrawEntry() ? DrawEntry()->m_pCamera : 0;
    if (!bScissorOverride && PortPcMenuCameraScale(pCam, &fMenuScaleX, &fMenuScaleY)) {
        // Clip PC-scaled 2D menu cameras to the scaled 512x448 logical screen
        // so off-screen scene template objects (e.g. "Hejsa") stay hidden.
        const float fCx = static_cast<float>(pViewPort[0] + pViewPort[2]) * 0.5f;
        const float fCy = static_cast<float>(pViewPort[1] + pViewPort[3]) * 0.5f;
        m_lScissor[0] = static_cast<int32>(fCx + (static_cast<float>(m_lScissor[0]) - fCx) * fMenuScaleX + 0.5f);
        m_lScissor[1] = static_cast<int32>(fCx + (static_cast<float>(m_lScissor[1]) - fCx) * fMenuScaleX + 0.5f);
        m_lScissor[2] = static_cast<int32>(fCy + (static_cast<float>(m_lScissor[2]) - fCy) * fMenuScaleY + 0.5f);
        m_lScissor[3] = static_cast<int32>(fCy + (static_cast<float>(m_lScissor[3]) - fCy) * fMenuScaleY + 0.5f);
    }
}

ZOldViewSDL::ZOldViewSDL(ZRender *pRender, ZOldDrawBase *pDrawBase, uint32 lViewNumber, uint32 lViewId)
    : ZOldViewBase(pRender, pDrawBase, lViewNumber, lViewId)
{
    m_lLastSortValue = 0xffffffff;
    m_lRGBAMask = GS_FRAME_MASK_ALPHA;
    m_bStaticShadowDisableAdd = false;
}

SDrawListSDL *ZOldViewSDL::DrawList() const
{
    return &static_cast<ZRenderSDL *>(m_pRender)->m_DrawList;
}

void ZOldViewSDL::CreateTables()
{
    uint8 lArrayIndex = m_lViewNumber + 1;
    if (!m_pCameras)
        m_pCameras = new ZOldDrawArray<ZCameraViewEntrySDL, ZCameraViewEntry, ZArrayBlock>(lArrayIndex, &m_pDrawBase->m_Allocator);
    ZOldViewBase::CreateTables();
}

void ZOldViewSDL::BeginCamera(ZCameraViewEntry *pCameraViewEntry)
{
    static_cast<ZCameraViewEntrySDL *>(pCameraViewEntry)->CalcScissor(this);
    ZOldViewBase::BeginCamera(pCameraViewEntry);
}

void ZOldViewSDL::UpdateDynamic()
{
    ZOldViewBase::UpdateDynamic();
    for (uint32 i = 0; i != m_Cameras.TotalNrEntries();) {
        ZCameraViewEntry *pCameraViewEntry = m_Cameras[i++];
        ZCAMERA *pCamera = pCameraViewEntry->DrawEntry()->m_pCamera;
        if (pCamera && pCamera->IsActive())
            pCameraViewEntry->Update(this);
    }
}

void ZOldViewSDL::SetCameraScissor(ZCameraViewEntrySDL *pCamera)
{
    DrawListSetScissor(DrawList(), pCamera->m_lScissor[0], pCamera->m_lScissor[2], pCamera->m_lScissor[1] + 1, pCamera->m_lScissor[3] + 1);
}

void ZOldViewSDL::Clear(ZCameraViewEntry *pCameraViewEntry)
{
    if (!pCameraViewEntry)
        return;
    ZCameraViewEntrySDL *pCamera = static_cast<ZCameraViewEntrySDL *>(pCameraViewEntry);
    if (pCamera->m_lLastClearFrame == g_pSysInterface->m_lFrameCount) {
        SetCameraScissor(pCamera);
        return;
    }
    pCamera->m_lLastClearFrame = g_pSysInterface->m_lFrameCount;
    ZCAMERA *pZCamera = pCamera->Camera();
    if (PortOverlayCoversPicture(pZCamera)) {
        // In widescreen a full mask (binoculars, keyhole, closet) covers the 4:3
        // picture only; black the sides before it is drawn, as the mask would.
        SDrawListSDL *pList = DrawList();
        DrawListSetScissor(pList, m_lViewPort[0], m_lViewPort[1], m_lViewPort[2], m_lViewPort[3]);
        DrawListFillRect(pList, 0.0f, 0.0f, 0.0f, static_cast<float>(GPU_TARGET_HEIGHT), 0, true, false);
        DrawListFillRect(pList, static_cast<float>(GPU_TARGET_WIDTH), 0.0f, static_cast<float>(GPU_TARGET_WIDTH), static_cast<float>(GPU_TARGET_HEIGHT), 0, true, false);
    }
    if (!(pZCamera->CameraCon & CAMERA_2D_OVERLAY)) {
        SDrawListSDL *pList = DrawList();
        uint32 lColor = pZCamera->BackCol == 1 ? 0 : pZCamera->BackCol & 0xffffff;
        const int32 *pScissor = pCamera->m_lScissor;
        float fLeft = static_cast<float>(pScissor[0]);
        float fRight = static_cast<float>(pScissor[1] + 1);
        float fTop = static_cast<float>(pScissor[2]);
        float fBottom = static_cast<float>(pScissor[3] + 1);
        DrawListSetScissor(pList, m_lViewPort[0], m_lViewPort[1], m_lViewPort[2], m_lViewPort[3]);
        // The original clears inside a per-camera-type switch: letterbox
        // cameras paint their bars and centre, perspective cameras clear both
        // colour and depth (GS_TEST_NO_ALPHA), and ortho-2D cameras clear with
        // GS_TEST_CLEAR_COLOR (0x32001: ATST=NEVER, AFAIL=ZB_ONLY, ZTST=ALWAYS),
        // which rejects colour so the frame underneath survives (the blurred
        // main view behind the inventory's ItemViewCamera) while still clearing
        // depth so world geometry (e.g. a nearby wall) cannot occlude overlay
        // 3D models.
        if (pZCamera->CameraType == CAMERA_TYPE_LETTERBOX) {
            DrawListFillRect(pList, 0.0f, 0.0f, fRight, fTop, 0, true, true);
            DrawListFillRect(pList, 0.0f, fTop, fRight, fBottom, lColor, true, true);
            DrawListFillRect(pList, 0.0f, fBottom, fRight, static_cast<float>(m_lViewPort[3]), 0, true, true);
        } else if (pZCamera->CameraType == CAMERA_TYPE_PERSPECTIVE) {
            if (TraceLevelSDL(TRACE_DRAW))
                SDL_Log("clear: frame %u cam %p type %d back %06x rect %.0f,%.0f-%.0f,%.0f viewport %u,%u-%u,%u",
                    g_pSysInterface->m_lFrameCount, static_cast<void *>(pZCamera), static_cast<int32>(pZCamera->CameraType),
                    lColor, fLeft, fTop, fRight, fBottom, m_lViewPort[0], m_lViewPort[1], m_lViewPort[2], m_lViewPort[3]);
            DrawListFillRect(pList, fLeft, fTop, fRight, fBottom, lColor, true, true);
        } else if (pZCamera->CameraType == CAMERA_TYPE_ORTHO_2D) {
            DrawListFillRect(pList, fLeft, fTop, fRight, fBottom, 0, false, true);
        }
    }
    SetCameraScissor(pCamera);
}

ZCameraViewEntrySDL *EntryCamera(const ZSortEntry *pEntry)
{
    ZGeomViewEntry *pGeomViewEntry = pEntry->m_pPrimInstViewEntry ? pEntry->m_pPrimInstViewEntry->m_pGeomViewEntry : 0;
    return pGeomViewEntry ? static_cast<ZCameraViewEntrySDL *>(pGeomViewEntry->m_pCameraViewEntry) : 0;
}

// The camera's eye in the object's space (the object's rotation is orthonormal).
static void EyeInObject(float *pEye, const ZCameraViewEntrySDL *pCamera, const ZMatrix *pObject)
{
    float Delta[3];
    for (uint32 c = 0; c != 3; c++)
        Delta[c] = pCamera->m_CameraToRoot.p0[c] - pObject->p0[c];
    vmtmul(pEye, Delta, pObject->m0[0]);
}

// ZOldDrawPS2::GetNormalPlanes: a strip prim whose temp header resolves to a
// pair of object-space planes (first float below 2) sends them with its chain.
// VColClip (0x523 to 0x538) and VU_dot3render (normplanes) put the camera in
// object space and skip every chunk of the prim when it lies behind both
// planes. Level floors are often one slab whose underside is the ceiling of
// the room below; drawn from above, that ceiling fought the floor over depth
// in patches that moved with the camera.
static bool NormalPlanesFaceAway(const ZSortEntry *pEntry)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst ? pPrimInst->DrawEntry() : 0;
    const SPrimDrawSetup *pPrim = pPrimInstDraw && pPrimInstDraw->m_pPrimDrawEntry
        ? static_cast<const SPrimDrawSetup *>(pPrimInstDraw->m_pPrimDrawEntry->m_pPrim)
        : 0;
    if (!pPrim || (pPrim->lType != PRIM_TYPE_STRIPS && pPrim->lType != PRIM_TYPE_STRIPS_DOT3) || !pPrim->lTempHeader)
        return false;
    const float *pPlanes = reinterpret_cast<const float *>(ResolvePrim(pPrim->lTempHeader));
    if (!(pPlanes[0] < 2.0f))
        return false;
    ZGeomViewEntry *pGeomViewEntry = pPrimInst->m_pGeomViewEntry;
    ZGeomDrawEntry *pGeomDraw = pGeomViewEntry ? pGeomViewEntry->DrawEntry() : 0;
    ZCameraViewEntrySDL *pCamera = EntryCamera(pEntry);
    if (!pGeomDraw || !pCamera || pGeomViewEntry->IsLocal())
        return false;
    ZMatrix Aligned;
    const ZMatrix *pMatrix = PlaneAlignedMatrix(pGeomDraw->m_pOverrideMatrix ? pGeomDraw->m_pOverrideMatrix : &pGeomDraw->m_RootMatrix,
        pPrim->lDrawMode, pCamera, false, &Aligned);
    float Eye[3];
    EyeInObject(Eye, pCamera, pMatrix);
    for (uint32 i = 0; i != 2; i++) {
        const float *pPlane = &pPlanes[i * 4];
        if (!(pPlane[0] * Eye[0] + pPlane[1] * Eye[1] + pPlane[2] * Eye[2] + pPlane[3] < 0.0f))
            return false;
    }
    return true;
}

uint32 ZOldViewSDL::DrawEntry(const ZSortEntry *pEntry, uint32 lNrLeft, ZCameraViewEntrySDL *pCamera)
{
    uint32 lMaterial = pEntry->MaterialType();
    if ((lMaterial == MATERIAL_STRIPS || lMaterial == MATERIAL_NORMAL_MAP) && pEntry->SubListId() == SORT_SUBLIST_LAST &&
        pEntry->Layer() != LAYER_STATIC_SHADOWS && NormalPlanesFaceAway(pEntry)) {
        DrawTraceReason("strips: behind normal planes");
        return 1;
    }
    if (pEntry->SubListId() != SORT_SUBLIST_LAST)
        return DrawMirrors(pCamera, pEntry, lNrLeft);
    if (pEntry->Layer() == LAYER_STATIC_SHADOWS)
        return DrawStaticShadows(pEntry, lNrLeft);
    if (lMaterial == MATERIAL_WATER)
        return DrawWater(pEntry, lNrLeft);
    if (lMaterial == MATERIAL_POST_EFFECT) {
        DrawPostFilter(pCamera);
    } else if (lMaterial == MATERIAL_SPRITES) {
        DrawSprites(pEntry);
    } else if (lMaterial == MATERIAL_NORMAL_MAP) {
        DrawNormalMapped(pEntry);
    } else if (lMaterial == MATERIAL_WIRE_STRIPS || lMaterial == MATERIAL_SPLINES) {
        DrawStrips(pEntry);
    } else if (lMaterial == MATERIAL_SCATTER) {
        DrawGrass(pEntry);
    } else if (lMaterial == MATERIAL_STRIPS) {
        // PC-data mode with pc_shading: the PC classes and blends a plain
        // strips record carries (zoldviewpcmaterialsdl.cpp).
        uint32 lUsed = DrawPcMaterialStrips(pEntry, lNrLeft);
        if (lUsed)
            return lUsed;
        if (!DrawLitStrips(pEntry))
            DrawStrips(pEntry);
    } else if (lMaterial == MATERIAL_BONES || lMaterial == MATERIAL_BONE_VARIANT) {
        DrawBoneStrips(pEntry);
    } else if (!s_bReportedMaterial[lMaterial]) {
        s_bReportedMaterial[lMaterial] = true;
        SDL_Log("SDL view: material %u not drawn yet", lMaterial);
    }
    return 1;
}

static uint32 DrawTraceCount(const SDrawListSDL *pList)
{
    return pList->lNrCalls + pList->lNrVertices + pList->lNrPasses;
}

static const char *EntryGeomName(const ZSortEntry *pEntry)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZGeomViewEntry *pGeomViewEntry = pPrimInst ? pPrimInst->m_pGeomViewEntry : 0;
    ZGeomDrawEntry *pGeomDraw = pGeomViewEntry ? pGeomViewEntry->DrawEntry() : 0;
    return pGeomDraw && pGeomDraw->m_pBaseGeom ? pGeomDraw->m_pBaseGeom->Name() : 0;
}

static void DrawTraceEntries(const ZSortEntry *pEntries, uint32 lNrEntries, bool bDrawn)
{
    for (uint32 i = 0; i != lNrEntries; i++)
        DrawTraceEntry(pEntries[i].MaterialType(), EntryGeomName(&pEntries[i]), bDrawn);
}

bool ZOldViewSDL::Draw()
{
    ZSortEntry *pEntries = m_pCurrentDrawEntry;
    ZSortEntry *pEnd = m_pCurrentDrawSortList->EntriesEnd();
    // Without a GPU (a headless run) the draw list was never opened: the
    // view is done at once, its visibility and updates having run before.
    if (!DrawList()->pGpu) {
        m_pCurrentDrawEntry = pEnd;
        return false;
    }
    if (TraceLevelSDL(TRACE_VIEWS) && (g_pSysInterface->m_lFrameCount % 60) == 0) {
        uint32 lActive = 0;
        for (uint32 c = 0; c != m_Cameras.TotalNrEntries(); c++) {
            ZCAMERA *pCamera = m_Cameras[c]->DrawEntry()->m_pCamera;
            if (pCamera && pCamera->IsActive()) {
                lActive++;
            }
        }
        const int32 *pScissor = m_Cameras.TotalNrEntries() ? static_cast<ZCameraViewEntrySDL *>(m_Cameras[0])->m_lScissor : 0;
        int lPostEffects = 0;
        int lPrio[8] = { 0 };
        for (ZSortEntry *pEntry = pEntries; pEntry != pEnd; pEntry++) {
            if (pEntry->MaterialType() == MATERIAL_POST_EFFECT)
                lPostEffects++;
            lPrio[pEntry->CameraPriority() & 7]++;
        }
        char szCameras[128];
        int lCameraOffset = 0;
        szCameras[0] = 0;
        for (uint32 c = 0; c != m_Cameras.TotalNrEntries() && c != 3; c++) {
            ZCAMERA *pCamera = m_Cameras[c]->DrawEntry()->m_pCamera;
            if (!pCamera) {
                continue;
            }
            lCameraOffset += SDL_snprintf(szCameras + lCameraOffset, sizeof(szCameras) - lCameraOffset, " %s(back %06x%s)",
                pCamera->m_pBaseGeom ? pCamera->m_pBaseGeom->Name() : "?", pCamera->BackCol & 0xffffff,
                pCamera->IsActive() ? ",on" : "");
        }
        SDL_Log("view %u (number %u): viewport %d,%d..%d,%d, %d draw entries, %u cameras (%u active), scissor %d,%d..%d,%d, "
                "default %p, %d post effects, prio %d/%d/%d/%d, cameras:%s",
            static_cast<unsigned>(m_lViewId), static_cast<unsigned>(m_lViewNumber), Viewport()[0], Viewport()[1],
            Viewport()[2], Viewport()[3], static_cast<int>(pEnd - pEntries), static_cast<unsigned>(m_Cameras.TotalNrEntries()),
            lActive, pScissor ? pScissor[0] : -1, pScissor ? pScissor[1] : -1, pScissor ? pScissor[2] : -1,
            pScissor ? pScissor[3] : -1, (void *)m_DefaultGeomViewEntry.m_pCameraViewEntry, lPostEffects, lPrio[1], lPrio[2],
            lPrio[3], lPrio[4], szCameras);
    }
    bool bTrace = DrawTraceEnabled();
    if (bTrace)
        DrawTraceFrame(g_pSysInterface->m_lFrameCount);
    // PC-data mode: the PC draws its water in the Refraction pass, after the
    // Ambient pass of every other object (the blended ones included), the
    // shadows and the lights, from a copy of that frame (mat.md "Water surface
    // materials"). The PS2 sorts a water patch with the blended strips
    // (texture priority 19), so the blended objects after it were missing from
    // the refraction and the ones under the water hidden by its depth. PC
    // water runs are kept here and drawn at the end of their camera's list,
    // before its post filter (OPENBLOOD_PC_WATER_IN_SORT=1 draws them in the
    // PS2's place, for comparisons).
    static int s_iWaterInSort = -1;
    if (s_iWaterInSort < 0)
        s_iWaterInSort = SDL_getenv("OPENBLOOD_PC_WATER_IN_SORT") && SDL_atoi(SDL_getenv("OPENBLOOD_PC_WATER_IN_SORT")) ? 1 : 0;
    const ZSortEntry *apDeferredWater[VIEW_DEFERRED_WATER_MAX];
    uint32 alDeferredWater[VIEW_DEFERRED_WATER_MAX];
    uint32 lNrDeferredWater = 0;
    for (ZSortEntry *pEntry = pEntries; pEntry != pEnd; pEntry++) {
        uint32 lMaterial = pEntry->MaterialType();
        if (lNrDeferredWater &&
            (lMaterial == MATERIAL_BREAK || lMaterial == MATERIAL_POST_EFFECT || lMaterial == MATERIAL_SPRITES ||
                ((m_lLastSortValue >> 28) & 7) != pEntry->CameraPriority())) {
            for (uint32 i = 0; i != lNrDeferredWater; i++)
                DrawWater(apDeferredWater[i], alDeferredWater[i]);
            lNrDeferredWater = 0;
        }
        if (lMaterial == MATERIAL_BREAK) {
            m_pCurrentDrawEntry = pEntry + 1;
            m_lLastSortValue = 0xffffffff;
            return m_pCurrentDrawEntry != pEnd;
        }
        ZCameraViewEntrySDL *pCamera = EntryCamera(pEntry);
        if (!pCamera) {
            if (bTrace) {
                DrawTraceReason("no camera view entry");
                DrawTraceEntries(pEntry, 1, false);
            }
            continue;
        }
        if (m_lLastSortValue == 0xffffffff || ((m_lLastSortValue >> 28) & 7) != pEntry->CameraPriority())
            Clear(pCamera);
        m_lLastSortValue = pEntry->m_lValue;
        // The main camera's first blended, additive or sprite entry (its
        // water included) ends its opaque geometry (DrawPostFilter).
        if (pCamera == m_DefaultGeomViewEntry.m_pCameraViewEntry && pEntry->SubListId() == SORT_SUBLIST_LAST &&
            pEntry->Layer() >= LAYER_FIRST_BLENDED && lMaterial != MATERIAL_POST_EFFECT &&
            pCamera->m_lBlendedFrame != g_pSysInterface->m_lFrameCount) {
            pCamera->m_lBlendedFrame = g_pSysInterface->m_lFrameCount;
            pCamera->m_lBlendedFirstCall = DrawList()->lNrCalls;
        }
        // OPENBLOOD_HIDE_ENTRY=TEXT leaves out every draw entry of the geoms
        // whose name contains TEXT, from every list (the frame, the bloom).
        static const char *s_pszHideEntry = SDL_getenv("OPENBLOOD_HIDE_ENTRY");
        if (s_pszHideEntry) {
            const char *pszName = EntryGeomName(pEntry);
            if (pszName && SDL_strstr(pszName, s_pszHideEntry))
                continue;
        }
        if (!s_iWaterInSort && lMaterial == MATERIAL_WATER && pEntry->SubListId() == SORT_SUBLIST_LAST &&
            lNrDeferredWater != VIEW_DEFERRED_WATER_MAX) {
            uint32 lNrWater = WaterPcRunLength(pEntry, static_cast<uint32>(pEnd - pEntry));
            if (lNrWater) {
                apDeferredWater[lNrDeferredWater] = pEntry;
                alDeferredWater[lNrDeferredWater++] = lNrWater;
                pEntry += lNrWater - 1;
                continue;
            }
        }
        uint32 lBefore = DrawTraceCount(DrawList());
        uint32 lNrDrawn = DrawEntry(pEntry, static_cast<uint32>(pEnd - pEntry), pCamera);
        if (bTrace)
            DrawTraceEntries(pEntry, lNrDrawn, DrawTraceCount(DrawList()) != lBefore);
        pEntry += lNrDrawn - 1;
    }
    for (uint32 i = 0; i != lNrDeferredWater; i++)
        DrawWater(apDeferredWater[i], alDeferredWater[i]);
    m_pCurrentDrawEntry = pEnd;
    m_lLastSortValue = 0xffffffff;
    return false;
}

void ZOldViewSDL::CreatePostfilter()
{
    if (!m_bPostfilterEnabled || m_pPostFilter)
        return;
    ZPostFilterSDL *pPostFilter = new ZPostFilterSDL;
    m_pPostFilter = pPostFilter;
    pPostFilter->Init();
    // Seed the effect's area from the view's viewport: the camera's own
    // SetViewport call may have run before this filter existed.
    pPostFilter->SetViewport(m_lViewPort[0], m_lViewPort[1], m_lViewPort[2] - m_lViewPort[0],
        m_lViewPort[3] - m_lViewPort[1]);
}

void ZOldViewSDL::AddAlwaysDrawMaterials()
{
    // The PS2 version's shadow break (ZOldViewPS2::AddAlwaysDrawMaterials):
    // Draw stops after the opaque geometry, ZOldDrawBase::Draw runs
    // HandleShadows, and the transparent geometry and post filter follow.
    g_pSysInterface->m_lShadowDetail = Settings().lShadowDetail;
    if (Settings().lShadowDetail != SHADOW_DETAIL_NONE) {
        m_ShadowBreakPrimInstViewEntry.UserActivate();
        m_ShadowBreakPrimInstViewEntry.m_pGeomViewEntry = &m_DefaultGeomViewEntry;
        ZSortEntry *pBreak = m_DrawSortList.Add();
        pBreak->m_pPrimInstViewEntry = &m_ShadowBreakPrimInstViewEntry;
        m_ShadowBreakPrimInstViewEntry.m_lActiveIdLists |= PRIMINST_IN_MAIN_LIST;
        if (m_DefaultGeomViewEntry.m_pCameraViewEntry) {
            pBreak->Set(MATERIAL_BREAK, SORT_TEXTURE_NONE, SHADOW_BREAK_PRIORITY, SHADOW_BREAK_PRIORITY, SORT_SUBLIST_LAST,
                m_ShadowBreakPrimInstViewEntry.GetCameraPriority());
        } else {
            // Overlay / UI / menu views have no main 3D scene camera and never
            // receive HandleShadows(). Place the break before all of their own
            // entries so opaque UI quads (such as PC HitmanBackground in
            // BackgroundCam) wait for Pass 2 instead of clearing/drawing
            // between view 0's opaque and transparent passes.
            pBreak->Set(MATERIAL_BREAK, 0, 0, 0, 0, 0);
        }
    }
    if (m_DefaultGeomViewEntry.m_pCameraViewEntry) {
        ZPrimInstViewEntry *pPostEffectEntry = &m_PostEffectFixupPrimInstViewEntry;
        pPostEffectEntry->UserActivate();
        pPostEffectEntry->m_pGeomViewEntry = &m_DefaultGeomViewEntry;
        ZSortEntry *pSortEntry = m_DrawSortList.Add();
        pSortEntry->m_pPrimInstViewEntry = pPostEffectEntry;
        pPostEffectEntry->m_lActiveIdLists = PRIMINST_IN_MAIN_LIST;
        pSortEntry->Set(MATERIAL_POST_EFFECT, SORT_TEXTURE_NONE, POST_EFFECT_TEXTURE_PRIORITY, POST_EFFECT_USER_PRIORITY, SORT_SUBLIST_LAST,
            pPostEffectEntry->GetCameraPriority());
    }
    m_DrawSortList.Validate();
}

static ZTextureBase *SafeViewTexture(uint32 lTextureId)
{
    if (!lTextureId)
        return 0;
    if (lTextureId >= 0x800)
        lTextureId -= 0x800;
    return lTextureId ? g_pRenderDll->GetTexture(lTextureId) : 0;
}

bool ZOldViewSDL::PrimCreate(ZPrimViewEntry *pPrimViewEntry)
{
    // ZOldViewBase::PrimCreate enters a dot3 record's diffuse, normal and
    // specular textures without null checks because PS2 dot3 records always
    // carry valid IDs. PC materials (e.g. opaque bumped surfaces without a
    // diffuse map in M00, or materials naming a texture absent from TEX) can
    // resolve to null here.
    ZPrimDrawEntry *pPrimDrawEntry = static_cast<ZPrimDrawEntry *>(pPrimViewEntry->m_pDrawEntry);
    const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
    if (pPrim->lType == PRIMTYPE_WATER_PATCH && pPrim->lTextureId == 0xffff)
        return true;
    ZTextureBase *pTexture = SafeViewTexture(pPrim->lTextureId);
    if (pPrim->lType != PRIMTYPE_STRIPS_DOT3 && !pTexture)
        return true;
    if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        const SPrimStripsDot3PS2 *pStrips = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
        if (pStrips->lNormalMapId)
            TextureCreate(SafeViewTexture(pStrips->lNormalMapId));
        if (pStrips->lSpecularMapId)
            TextureCreate(SafeViewTexture(pStrips->lSpecularMapId));
    }
    ZTextureViewEntry *pTextureViewEntry = TextureCreate(pTexture);
    if (pTextureViewEntry)
        pPrimDrawEntry->m_pTextureDrawEntry = static_cast<ZTextureDrawEntry *>(pTextureViewEntry->m_pDrawEntry);
    else if (!pTexture)
        pPrimDrawEntry->m_pTextureDrawEntry = 0;
    return true;
}

void ZOldViewSDL::PrimEnter(ZPrimViewEntry *pPrimViewEntry)
{
    Enter(pPrimViewEntry);
    ZPrimDrawEntry *pPrimDrawEntry = static_cast<ZPrimDrawEntry *>(pPrimViewEntry->m_pDrawEntry);
    TextureEnter(pPrimDrawEntry->m_pTextureDrawEntry);
    const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
    if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        const SPrimStripsDot3PS2 *pStrips = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
        if (pStrips->lNormalMapId) {
            ZTextureBase *pNormalMap = SafeViewTexture(pStrips->lNormalMapId);
            if (pNormalMap && IsViewEntryValid(pNormalMap->m_lDrawEntryId))
                TextureEnter(static_cast<ZTextureDrawEntry *>(GetViewEntry(pNormalMap->m_lDrawEntryId)->m_pDrawEntry));
        }
        if (pStrips->lSpecularMapId) {
            ZTextureBase *pSpecularMap = SafeViewTexture(pStrips->lSpecularMapId);
            if (pSpecularMap && IsViewEntryValid(pSpecularMap->m_lDrawEntryId))
                TextureEnter(static_cast<ZTextureDrawEntry *>(GetViewEntry(pSpecularMap->m_lDrawEntryId)->m_pDrawEntry));
        }
    }
}

void ZOldViewSDL::PrimLeave(ZPrimViewEntry *pPrimViewEntry)
{
    Leave(pPrimViewEntry);
    ZPrimDrawEntry *pPrimDrawEntry = static_cast<ZPrimDrawEntry *>(pPrimViewEntry->m_pDrawEntry);
    if (pPrimDrawEntry->m_pTextureDrawEntry)
        TextureLeave(pPrimDrawEntry->m_pTextureDrawEntry);
    const SPrims *pPrim = pPrimDrawEntry->m_pPrim;
    if (pPrim->lType == PRIMTYPE_STRIPS_DOT3) {
        const SPrimStripsDot3PS2 *pStrips = static_cast<const SPrimStripsDot3PS2 *>(pPrim);
        if (pStrips->lNormalMapId) {
            ZTextureBase *pNormalMap = SafeViewTexture(pStrips->lNormalMapId);
            if (pNormalMap && IsViewEntryValid(pNormalMap->m_lDrawEntryId))
                TextureLeave(static_cast<ZTextureDrawEntry *>(GetViewEntry(pNormalMap->m_lDrawEntryId)->m_pDrawEntry));
        }
        if (pStrips->lSpecularMapId) {
            ZTextureBase *pSpecularMap = SafeViewTexture(pStrips->lSpecularMapId);
            if (pSpecularMap && IsViewEntryValid(pSpecularMap->m_lDrawEntryId))
                TextureLeave(static_cast<ZTextureDrawEntry *>(GetViewEntry(pSpecularMap->m_lDrawEntryId)->m_pDrawEntry));
        }
    }
}

ZTextureViewEntry *ZOldViewSDL::TextureCreate(ZTextureBase *pTexture)
{
    if (!pTexture)
        return 0;
    return ZOldViewBase::TextureCreate(pTexture);
}

void ZOldViewSDL::CameraViewport(const ZCameraViewEntrySDL *pCamera, uint32 *pOut) const
{
    pOut[0] = m_lViewPort[0];
    pOut[1] = m_lViewPort[1];
    pOut[2] = m_lViewPort[2];
    pOut[3] = m_lViewPort[3];
    if (pCamera && pCamera->m_lScissor[1] >= pCamera->m_lScissor[0] && pCamera->m_lScissor[3] >= pCamera->m_lScissor[2]) {
        uint32 lX0 = static_cast<uint32>(SDL_max(pCamera->m_lScissor[0], static_cast<int32>(m_lViewPort[0])));
        uint32 lY0 = static_cast<uint32>(SDL_max(pCamera->m_lScissor[2], static_cast<int32>(m_lViewPort[1])));
        uint32 lX1 = static_cast<uint32>(SDL_min(pCamera->m_lScissor[1] + 1, static_cast<int32>(m_lViewPort[2])));
        uint32 lY1 = static_cast<uint32>(SDL_min(pCamera->m_lScissor[3] + 1, static_cast<int32>(m_lViewPort[3])));
        if (lX1 > lX0 && lY1 > lY0) {
            pOut[0] = lX0;
            pOut[1] = lY0;
            pOut[2] = lX1;
            pOut[3] = lY1;
        }
    }
}

void ZOldViewSDL::DrawPostFilter(ZCameraViewEntrySDL *pCamera)
{
    // Scope shadows, post-filter passes and enhancements to the active camera's
    // scissor rect (matching PS2 GS scissor and PC per-camera post-filter): when
    // split-screen PIP is open, the main camera's viewport shrinks while
    // m_lViewPort stays full-screen.
    uint32 aViewport[4];
    CameraViewport(pCamera, aViewport);
    // The launcher's enhancements run with the post filter: after the 3D
    // scene, before the 2D drawn over it.
    float ScreenToClip[16];
    GsScreenToClip(ScreenToClip);
    float CameraToClip[16];
    mmmul44(CameraToClip, pCamera->m_CameraToScreen, ScreenToClip);
    float RootToClip[16];
    mmmul44(RootToClip, pCamera->m_RootToScreen, ScreenToClip);
    SDrawListSDL *pList = DrawList();
    BlobShadowDraw(pList, g_pSysInterface->m_lFrameCount, pCamera, RootToClip, pCamera->m_fFogScale, pCamera->m_fFogAdd);
    ModPropsDraw3D(pList, RootToClip, pCamera->m_fFogScale, pCamera->m_fFogAdd);
    ShadowMapFlush(pList, pCamera->m_RootToClip, aViewport);
    // The ambient occlusion is taken from the depth of everything that writes
    // it, and multiplied into the picture before the blended geometry that
    // does not (haze, glows, glass, particles), so what is behind those does
    // not darken them: the calls since the camera's first blended entry
    // (ZOldViewSDL::Draw) that write depth, such as wicker chairs and the
    // mods' props, move ahead of the occlusion, the rest after it. Without
    // the occlusion the calls keep their order.
    const uint32 lFirst = pCamera->m_lBlendedFrame == g_pSysInterface->m_lFrameCount ? pCamera->m_lBlendedFirstCall : pList->lNrCalls;
    const uint32 lSplit = pList->lNrCalls;
    EnhanceBeforePostFilter(pList, CameraToClip, pCamera->m_fFogScale, pCamera->m_fFogAdd, aViewport);
    DrawListHoistDepthWriters(pList, lFirst, lSplit);
    if (!m_pPostFilter) {
        HighlightFlush(DrawList(), pCamera->m_RootToClip, aViewport);
        EnhanceAfterPostFilter(DrawList(), aViewport);
        return;
    }
    m_pPostFilter->SetViewport(aViewport[0], aViewport[1], aViewport[2] - aViewport[0], aViewport[3] - aViewport[1]);
    m_pPostFilter->Update(this);
    // Instinct's highlights after the post filter, so its grey picture leaves
    // them their colours; the scene's depth is still as the characters left it.
    HighlightFlush(DrawList(), pCamera->m_RootToClip, aViewport);
    EnhanceAfterPostFilter(DrawList(), aViewport);
    if (pCamera->Camera()->CameraCon & CAMERA_FULL_VIEWPORT)
        FillCameraViewBorder(pCamera);
    m_lLastSortValue = 0xffffffff;
}

void ZOldViewSDL::FillCameraViewBorder(ZCameraViewEntrySDL *pCamera)
{
    float View[4];
    pCamera->Camera()->GetViewport(View);
    if (View[0] == 0.0f && View[1] == 0.0f && View[2] == 1.0f && View[3] == 1.0f)
        return;
    SDrawListSDL *pList = DrawList();
    const int32 *pScissor = pCamera->m_lScissor;
    float fWidth = static_cast<float>(GPU_TARGET_WIDTH);
    float fHeight = static_cast<float>(GPU_TARGET_HEIGHT);
    DrawListSetScissor(pList, 0, 0, GPU_TARGET_WIDTH, GPU_TARGET_HEIGHT);
    if (View[1] != 0.0f)
        DrawListFillRect(pList, 0.0f, 0.0f, fWidth, static_cast<float>(pScissor[2]), 0, true, false);
    if (View[3] != 1.0f)
        DrawListFillRect(pList, 0.0f, static_cast<float>(pScissor[3]), fWidth, fHeight, 0, true, false);
    if (View[0] != 0.0f)
        DrawListFillRect(pList, 0.0f, static_cast<float>(pScissor[2]), static_cast<float>(pScissor[0]), static_cast<float>(pScissor[3]), 0, true, false);
    if (View[2] != 1.0f)
        DrawListFillRect(pList, static_cast<float>(pScissor[1]), static_cast<float>(pScissor[2]), fWidth, static_cast<float>(pScissor[3]), 0, true, false);
    SetCameraScissor(pCamera);
}

static SDL_GPUTexture *EntryTexture(SDrawListSDL *pList, ZPrimInstViewEntry *pPrimInst, const SGsStateSDL *pGs, uint32 *pSampler)
{
    ZTextureDrawEntry *pTextureDrawEntry = pPrimInst->DrawEntry()->TextureDrawEntry();
    bool bLinear = true;
    SDL_GPUTexture *pTexture = 0;
    if (pTextureDrawEntry && pGs->bTextured && !DebugColors())
        pTexture = TextureForDraw(pList, pTextureDrawEntry->m_pTexture, &bLinear);
    *pSampler = GsSampler(pGs, bLinear);
    return pTexture;
}

void ZOldViewSDL::SpriteState(const ZSortEntry *pEntry, SGsStateSDL *pGs)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    const SPrimSpritesArray *pPrim = static_cast<const SPrimSpritesArray *>(pPrimInst->DrawEntry()->m_pPrimDrawEntry->m_pPrim);
    ZCameraViewEntrySDL *pCamera = EntryCamera(pEntry);
    GsCalcMaterialState(pGs, pCamera->m_lFogColor, pPrim->lDrawMode, pPrim->lType, pPrim->lTextureId, 0xff, true);
    uint32 lRequestedMask = pPrimInst->m_pSpriteArray->lDrawMask;
    pGs->lFrameMask = lRequestedMask ? lRequestedMask : m_lRGBAMask;
    // The security camera's picture-in-picture overlay (ZOSD::UpdateSecOverlay,
    // the only multiply sprite) is drawn with the frame mask 0xff00ff00: on
    // the PS2 it scales red and blue by the texel's alpha and leaves green,
    // which from the PC installation's texture made the picture bright green.
    // The PC game's picture is dark with a faint green in every channel (its
    // floor about (11, 23, 16)): the frame times the texel colour times the
    // sprite's grey 0x80 (texture 1093, mean (69, 158, 110), halved: 0.14,
    // 0.31, 0.22, the same proportions), so the PC multiplies by the colour
    // and writes red, green and blue (pc-rendering.md "Picture-in-picture").
    if (PcDataActive() && (pPrim->lDrawMode & PRIMDRAWMODE_MULTIPLY)) {
        pGs->lBlendFactors = DRAW_BLEND_MODULATE;
        pGs->lFrameMask = GS_FRAME_MASK_ALPHA;
    }
}

void ZOldViewSDL::SpriteTransforms(ZPrimInstViewEntry *pPrimInst, float *pObjectToScreen, float *pRight, float *pUp)
{
    ZMatrix *pMatrix = pPrimInst->m_pOverrideMatrix;
    if (!pMatrix)
        pMatrix = &pPrimInst->m_pGeomViewEntry->DrawEntry()->m_RootMatrix;
    ZCameraViewEntrySDL *pCamera = static_cast<ZCameraViewEntrySDL *>(pPrimInst->m_pGeomViewEntry->m_pCameraViewEntry);
    bool bLocal = (pPrimInst->m_lControl & PRIMINST_CONTROL_LOCAL_TRANSFER) != 0;
    float ObjectToRoot[16];
    mload44(ObjectToRoot, pMatrix);
    mmmul44(pObjectToScreen, ObjectToRoot, bLocal ? pCamera->m_CameraToScreen : pCamera->m_RootToScreen);
    float Axes[3][3];
    for (uint32 a = 0; a != 3; a++) {
        const float *pAxis = &ObjectToRoot[a * 4];
        for (uint32 c = 0; c != 3; c++)
            Axes[a][c] = bLocal ? pAxis[c] : pAxis[0] * pCamera->m_RootToCamera44[c] + pAxis[1] * pCamera->m_RootToCamera44[4 + c] + pAxis[2] * pCamera->m_RootToCamera44[8 + c];
        float fLength = SDL_sqrtf(Axes[a][0] * Axes[a][0] + Axes[a][1] * Axes[a][1] + Axes[a][2] * Axes[a][2]);
        float fScale = fLength > 0.0f ? 1.0f / fLength : 0.0f;
        for (uint32 c = 0; c != 3; c++)
            Axes[a][c] *= fScale;
    }
    for (uint32 a = 0; a != 3; a++) {
        pRight[a] = Axes[a][0];
        pUp[a] = Axes[a][1];
    }
}

uint32 ZOldViewSDL::SpriteUniforms(ZCameraViewEntrySDL *pCamera, const SGsStateSDL *pGs, SDrawStateSDL *pState, uint32 *pFixAlpha)
{
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    GsScreenToClip(Vertex.ObjectToClip);
    SFragmentUniformsSDL Fragment;
    GsToDrawState(pGs, pState, &Fragment, pFixAlpha);
    return DrawListAddUniforms(DrawList(), &Vertex, &Fragment);
}

static void SpriteColor(uint8 *pColor, uint32 lColor, bool bHalve)
{
    if (bHalve) {
        pColor[0] = static_cast<uint8>(lColor >> 17 & 0x7f);
        pColor[1] = static_cast<uint8>(lColor >> 9 & 0x7f);
        pColor[2] = static_cast<uint8>(lColor >> 1 & 0x7f);
    } else {
        pColor[0] = static_cast<uint8>(lColor >> 16);
        pColor[1] = static_cast<uint8>(lColor >> 8);
        pColor[2] = static_cast<uint8>(lColor);
    }
    pColor[3] = static_cast<uint8>(bHalve ? lColor >> 26 : lColor >> 25);
}

static void SetVertex(SDrawVertexSDL *pVertex, float fX, float fY, float fZ, float fU, float fV, const uint8 *pColor)
{
    pVertex->Position[0] = fX;
    pVertex->Position[1] = fY;
    pVertex->Position[2] = fZ;
    pVertex->Position[3] = 1.0f;
    pVertex->UV[0] = fU;
    pVertex->UV[1] = fV;
    SDL_memcpy(pVertex->Color, pColor, 4);
}

void ZOldViewSDL::DrawSpriteQuads(const ZSortEntry *pEntry, const SSpriteArray *pArray, uint32 lSpriteType)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZCameraViewEntrySDL *pCamera = EntryCamera(pEntry);
    SGsStateSDL Gs;
    SpriteState(pEntry, &Gs);
    float ObjectToScreen[16];
    float Right[3];
    float Up[3];
    SpriteTransforms(pPrimInst, ObjectToScreen, Right, Up);
    SDrawStateSDL State;
    uint32 lFixAlpha;
    uint32 lSampler;
    SDL_GPUTexture *pTexture = EntryTexture(DrawList(), pPrimInst, &Gs, &lSampler);
    if (DebugColors())
        Gs.bTextured = false;
    uint32 lUniforms = SpriteUniforms(pCamera, &Gs, &State, &lFixAlpha);
    uint32 lNrSprites = pArray->lNumSprites;
    for (uint32 i = 0; i != lNrSprites; i++) {
        float Position[3];
        float fHalfWidth;
        float fHalfHeight;
        float UV[4];
        uint32 lColor;
        bool bHalve = true;
        if (lSpriteType == SPRITETYPE_ARRAY_UV) {
            const SSpriteArrayElementUV *pSprite = &pArray->pSpritesUV[i];
            Position[0] = pSprite->p[0];
            Position[1] = pSprite->p[1];
            Position[2] = pSprite->p[2];
            fHalfWidth = pSprite->fScale[0] * SPRITE_HALF;
            fHalfHeight = pSprite->fScale[1] * SPRITE_HALF;
            UV[0] = pSprite->u[0];
            UV[1] = pSprite->v[0];
            UV[2] = pSprite->u[1];
            UV[3] = pSprite->v[1];
            lColor = pSprite->lColor;
        } else {
            const SSpriteArrayElement *pSprite = &pArray->pSprites[i];
            Position[0] = pSprite->p[0];
            Position[1] = pSprite->p[1];
            Position[2] = pSprite->p[2];
            fHalfWidth = pSprite->fScale * SPRITE_HALF;
            fHalfHeight = fHalfWidth;
            UV[0] = 0.0f;
            UV[1] = 0.0f;
            UV[2] = 1.0f;
            UV[3] = 1.0f;
            lColor = pSprite->lColor;
            bHalve = Gs.bTextured;
        }
        float Offset[3];
        for (uint32 c = 0; c != 3; c++)
            Offset[c] = Up[c] * fHalfHeight + Right[c] * fHalfWidth;
        float CornerA[3] = { Position[0] + Offset[0], Position[1] + Offset[1], Position[2] + Offset[2] };
        float CornerB[3] = { Position[0] - Offset[0], Position[1] - Offset[1], Position[2] - Offset[2] };
        float ScreenA[4];
        float ScreenB[4];
        TransformPoint(ScreenA, CornerA, ObjectToScreen);
        TransformPoint(ScreenB, CornerB, ObjectToScreen);
        float fW = ScreenA[3];
        if (!(fW > SPRITE_NEAR) || fW > SPRITE_FAR) {
            DrawTraceReason(fW > SPRITE_FAR ? "sprites: beyond far" : "sprites: behind near");
            continue;
        }
        float fQ = 1.0f / fW;
        float fRight = ScreenA[0] * fQ;
        float fTop = ScreenA[1] * fQ;
        float fLeft = ScreenB[0] * fQ;
        float fBottom = ScreenB[1] * fQ;
        float fDepth = ScreenB[2] * fQ;
        // A sprite scaled from a size that is not set yet becomes enormous for
        // one frame. Rasterising that many screens stalls the GPU, so drop any
        // quad that spans far more than the target.
        const float fQuadW = fRight - fLeft;
        const float fQuadH = fBottom - fTop;
        if (!(fQuadW == fQuadW) || !(fQuadH == fQuadH) || fQuadW > SPRITE_MAX_EXTENT ||
            fQuadH > SPRITE_MAX_EXTENT) {
            DrawTraceReason("sprites: degenerate extent");
            continue;
        }
        if (!pTexture)
            WidenFullScreenSprite(&fLeft, &fRight);
        uint8 Color[4];
        SpriteColor(Color, lColor, bHalve);
        if (DebugColors())
            DebugColor(Color, pArray);
        SDrawVertexSDL *pQuad = DrawListAddVertices(DrawList(), &State, pTexture, lSampler, lUniforms, lFixAlpha, 6);
        if (!pQuad)
            return;
        SetVertex(&pQuad[0], fLeft, fTop, fDepth, UV[0], UV[3], Color);
        SetVertex(&pQuad[1], fRight, fTop, fDepth, UV[2], UV[3], Color);
        SetVertex(&pQuad[2], fLeft, fBottom, fDepth, UV[0], UV[1], Color);
        pQuad[3] = pQuad[1];
        SetVertex(&pQuad[4], fRight, fBottom, fDepth, UV[2], UV[1], Color);
        pQuad[5] = pQuad[2];
    }
}

void ZOldViewSDL::DrawSpriteRaw(const ZSortEntry *pEntry, const SSpriteArray *pArray)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZCameraViewEntrySDL *pCamera = EntryCamera(pEntry);
    SGsStateSDL Gs;
    SpriteState(pEntry, &Gs);
    float ObjectToScreen[16];
    float Right[3];
    float Up[3];
    SpriteTransforms(pPrimInst, ObjectToScreen, Right, Up);
    SDrawStateSDL State;
    uint32 lFixAlpha;
    uint32 lSampler;
    SDL_GPUTexture *pTexture = EntryTexture(DrawList(), pPrimInst, &Gs, &lSampler);
    if (DebugColors())
        Gs.bTextured = false;
    uint32 lUniforms = SpriteUniforms(pCamera, &Gs, &State, &lFixAlpha);
    static const uint32 CornerVertex[4] = { 0, 1, 3, 2 };
    static const uint32 CornerUV[4] = { 0, 2, 6, 4 };
    static const uint32 QuadCorner[6] = { 0, 1, 2, 1, 3, 2 };
    for (uint32 i = 0; i != pArray->lNumSprites; i++) {
        const SSpriteArrayElementRaw *pSprite = &pArray->pSpritesRaw[i];
        float Screen[4][4];
        for (uint32 j = 0; j != 4; j++) {
            const float *pVertex = pSprite->vertex[CornerVertex[j]];
            float Corner[3] = { pSprite->p[0] + pVertex[0] * pSprite->fScale[0], pSprite->p[1] + pVertex[1] * pSprite->fScale[1], pSprite->p[2] + pVertex[2] };
            TransformPoint(Screen[j], Corner, ObjectToScreen);
        }
        if (Screen[3][3] < SPRITE_NEAR) {
            DrawTraceReason("sprites raw: behind near");
            continue;
        }
        float fQ = 1.0f / Screen[0][3];
        SDrawVertexSDL Corners[4];
        for (uint32 j = 0; j != 4; j++) {
            uint8 Color[4];
            SpriteColor(Color, pSprite->lColor[j], true);
            if (DebugColors())
                DebugColor(Color, pArray);
            SetVertex(&Corners[j], Screen[j][0] * fQ, Screen[j][1] * fQ, Screen[j][2] * fQ, pSprite->uv[CornerUV[j]], pSprite->uv[CornerUV[j] + 1], Color);
        }
        SDrawVertexSDL *pQuad = DrawListAddVertices(DrawList(), &State, pTexture, lSampler, lUniforms, lFixAlpha, 6);
        if (!pQuad)
            return;
        for (uint32 j = 0; j != 6; j++)
            pQuad[j] = Corners[QuadCorner[j]];
    }
}

void ZOldViewSDL::DrawSprites(const ZSortEntry *pEntry)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimDrawEntry *pPrimDraw = pPrimInst->DrawEntry()->m_pPrimDrawEntry;
    const SPrimSpritesArray *pPrim = static_cast<const SPrimSpritesArray *>(pPrimDraw->m_pPrim);
    const SSpriteArray *pArray = pPrimInst->m_pSpriteArray;
    if (!pArray || !pArray->lNumSprites || pPrimDraw->m_lChildViewId) {
        DrawTraceReason(!pArray ? "sprites: no array" : (!pArray->lNumSprites ? "sprites: empty" : "sprites: child view"));
        return;
    }
    uint32 lSpriteType = pPrim->lSpriteType;
    switch (lSpriteType) {
    case SPRITETYPE_ARRAY:
    case SPRITETYPE_ARRAY_UV:
        DrawSpriteQuads(pEntry, pArray, lSpriteType);
        break;
    case SPRITETYPE_ARRAY_RAW:
        DrawSpriteRaw(pEntry, pArray);
        break;
    case SPRITETYPE_ARRAY_BOX:
        DrawSpritesBox(pEntry, pArray);
        break;
    case SPRITETYPE_ARRAY_BOX_SCALE:
        DrawSpritesBoxScale(pEntry, pArray);
        break;
    case SPRITETYPE_ARRAY_PARTICLE:
        DrawSpritesParticles(pEntry, pArray);
        break;
    default:
        DrawTraceReason("sprites: unknown type");
        if (lSpriteType < SDL_arraysize(s_bReportedSpriteType) && !s_bReportedSpriteType[lSpriteType]) {
            s_bReportedSpriteType[lSpriteType] = true;
            SDL_Log("SDL view: sprite type %u not drawn yet", lSpriteType);
        }
        break;
    }
}

float BiasToScale(uint8 lBias, uint32 lDrawMode)
{
    float fScale = static_cast<float>(lBias);
    if (lDrawMode & 0x2000)
        fScale = 8.0f;
    fScale = fScale < 10.0f ? fScale : 10.0f;
    fScale = 10.0f - fScale;
    fScale = g_zbiaspercent * fScale / 255.0f + 1.0f;
    if ((lDrawMode & 0x10000) && !lBias) {
        fScale = g_mirrorbiaspercent * (10.0f - g_mirrorbiaslimit) / 255.0f + 1.0f;
        if (lDrawMode & 0x2000000)
            fScale = 100000.0f;
    }
    return fScale;
}

// The PS2's dot3 program projects with m_TransferMatrixHomogeneousScaleBias
// and takes no bias, while every ordinary strip (bias 0 included) is drawn
// about 0.8% farther away. A poster or picture frame hung a centimetre off a
// normal-mapped wall therefore sank into the wall beyond about 1.3 metres and
// popped back in close up (M03's corridors). The port draws dot3 surfaces at
// the bias 0 depth less a quarter of one bias step: coplanar with a bias 0
// strip the dot3 surface still wins, as on the PS2, but anything in front of
// it by more than 0.02% of the distance stays in front.
// PC data is different: the converter makes every bump-mapped PC material a
// dot3 record (a quarter of the sub-prims, where the disc has 2%), and lBias
// is the material's ZBIA. M05's lawn strips (bias 1) lie level with the
// pavement slab under them (bias 0); without the bias the two fought. A PC
// dot3 surface therefore takes its bias, still a quarter step nearer than a
// strip with the same bias.
static float Dot3BiasScale(uint8 lBias)
{
    const float fSteps = Settings().lVersion == GAME_VERSION_PC ? static_cast<float>(SDL_min(lBias, 10)) : 0.0f;
    return g_zbiaspercent * (9.75f - fSteps) / 255.0f + 1.0f;
}

void ApplyDepthBias(float *pToScreen, const float *pSource, float fScale, float fDepthConstant)
{
    for (uint32 i = 0; i != 16; i++)
        pToScreen[i] = pSource[i] * fScale;
    pToScreen[14] = fDepthConstant + fScale * (pSource[14] - fDepthConstant);
}

static void MaterialColorScale(float *pScale, uint32 lDiffuse, uint32 lLight)
{
    for (uint32 c = 0; c != 3; c++)
        pScale[c] = static_cast<float>(lLight * ((lDiffuse >> (c * 8)) & 0xff)) / 32768.0f;
    pScale[3] = static_cast<float>(LIGHT_ALPHA * (lDiffuse >> 24)) / 32768.0f;
}

// VColClip (0x49c to 0x4a6) builds the object rows Z, Y and X (TOPS+3..5)
// from the camera rows of m_RootToCamera44 (TOPS+45..47): the camera's
// forward, up and right axes in root space, which are the rows of the
// camera-to-root ZMatrix. The position stays. The PC data carries the same
// bits in its mesh objects' byte 0x0d (pcprims.cpp ReadObject).
// OPENBLOOD_NO_PLANE_ALIGN=1 draws the prims with their own rotation, as the
// port did before, for comparisons.
const ZMatrix *PlaneAlignedMatrix(const ZMatrix *pObject, uint32 lDrawMode, const ZCameraViewEntrySDL *pCamera, bool bLocal, ZMatrix *pStorage)
{
    static int32 s_lDisabled = -1;
    if (s_lDisabled < 0)
        s_lDisabled = SDL_getenv("OPENBLOOD_NO_PLANE_ALIGN") ? 1 : 0;
    if (!(lDrawMode & PRIMDRAWMODE_PLANE_ALIGN) || bLocal || !pCamera || s_lDisabled)
        return pObject;
    SDL_memcpy(pStorage->m0, pCamera->m_CameraToRoot.m0, sizeof(pStorage->m0));
    SDL_memcpy(pStorage->p0, pObject->p0, sizeof(pStorage->p0));
    return pStorage;
}

// The PS2's angle blend (draw mode 0x40, VU1 control 0x400, Apply_AlphaEffect
// in VColClip), distance part: ZOldDrawPS2::AddPrimToDMAChain uploads
// -near1 / (near2 - near1) and 1 / (near2 - near1), -far2 / (far1 - far2)
// and 1 / (far1 - far2) from the prim's SPrimHeaderStripDestinationAngleBlend,
// so the alpha rises from 0 at near1 to 1 at near2 and falls from 1 at far1 to
// 0 at far2, by the vertex's distance from the eye. Every angle-blend header
// of the glows (M09: Glow*, Glow01_Large, GlowSystem02_Cone*, Al20_Dust*) has
// both angles 0, where the PC's conversion of the same headers (Glow
// materials' gm_vAlphaFadeAngleScaleOffset (0, 1, opacity 1, opacity 2))
// keeps opacity 1; that case is applied. The angle ramp between two
// different angles is not drawn, as before. general.hlsl VSMain reads
// Material[0] (near scale, near offset, far scale, far offset) and Material[1]
// (the eye in object space, the opacity; w 0 leaves the alpha alone).
static void StripsAngleBlendFade(const SPrimDrawSetup *pPrim, ZGeomViewEntry *pGeomViewEntry, ZCameraViewEntrySDL *pCamera, SDrawUniformsSDL *pVertex)
{
    if (!(pPrim->lDrawMode & PRIMDRAWMODE_ANGLE_BLEND) || !pPrim->lTempHeader || pGeomViewEntry->IsLocal() || pPrim->lType != PRIM_TYPE_STRIPS)
        return;
    const SPrimHeaderStripDestinationAngleBlend *pHeader =
        reinterpret_cast<const SPrimHeaderStripDestinationAngleBlend *>(ResolvePrim(pPrim->lTempHeader));
    if (!pHeader)
        return;
    float fNear1 = pHeader->m_fNear1;
    float fNear2 = pHeader->m_fNear2;
    float fFar1 = pHeader->m_fFar1;
    float fFar2 = pHeader->m_fFar2;
    // AddPrimToDMAChain's ordering: far1 < far2, near2 < far1, near1 < near2.
    if (fFar1 > fFar2 - 0.0000001f)
        fFar1 = fFar2 - 0.0000001f;
    if (fNear2 > fFar1 - 0.0000001f)
        fNear2 = fFar1 - 0.0000001f;
    if (fNear1 > fNear2 - 0.0000001f)
        fNear1 = fNear2 - 0.0000001f;
    pVertex->Material[0][0] = 1.0f / (fNear2 - fNear1);
    pVertex->Material[0][1] = -fNear1 / (fNear2 - fNear1);
    pVertex->Material[0][2] = 1.0f / (fFar1 - fFar2);
    pVertex->Material[0][3] = -fFar2 / (fFar1 - fFar2);
    ZGeomDrawEntry *pGeomDraw = pGeomViewEntry->DrawEntry();
    ZMatrix Aligned;
    const ZMatrix *pMatrix = PlaneAlignedMatrix(pGeomDraw->m_pOverrideMatrix ? pGeomDraw->m_pOverrideMatrix : &pGeomDraw->m_RootMatrix,
        pPrim->lDrawMode, pCamera, false, &Aligned);
    float Eye[3];
    EyeInObject(Eye, pCamera, pMatrix);
    const float fOpacity = pHeader->m_fAngle1 == pHeader->m_fAngle2 ? pHeader->m_fOpacity1 / 100.0f : 1.0f;
    pVertex->Material[1][0] = Eye[0];
    pVertex->Material[1][1] = Eye[1];
    pVertex->Material[1][2] = Eye[2];
    pVertex->Material[1][3] = fOpacity > 0.0f ? fOpacity : 0.000001f;
}

// The sky pack (PRIMPACK_SKY_BACKGROUND: sky domes, clouds, fog planes) is
// drawn without the far plane: the PS2 hands it ...NoFar planes (VU far
// plane at 1,000,000), and backdrop rooms are gathered past the far plane
// (GROUP_CONTROL_NO_FAR_CLIP). Through the camera's own projection the
// layers past the far plane were clipped on GPUs without depth clamping
// (the Retroid Pocket's Adreno), and clamped to the far depth elsewhere,
// where nearer layers then covered them: M02's camera far is 20,000 and its
// sky dome 35,000 away, so the sky had straight-edged triangular holes.
// Depth c / w is an infinite far plane: the layers keep their order and are
// never clipped, and m_fSkyDepth keeps c / w below the depth of any scenery
// inside the far plane, so the scenery stays in front of them.
static void SkyPackDepth(float *pObjectToClip, ZGeomViewEntry *pGeomViewEntry, const ZCameraViewEntrySDL *pCamera, const SPrimDrawSetup *pPrim)
{
    if (pPrim->lPackType != PRIMPACK_SKY_BACKGROUND || pGeomViewEntry->IsLocal() || pCamera->m_fSkyDepth <= 0.0f)
        return;
    pObjectToClip[2] = 0.0f;
    pObjectToClip[6] = 0.0f;
    pObjectToClip[10] = 0.0f;
    pObjectToClip[14] = pCamera->m_fSkyDepth;
}

void ZOldViewSDL::StripsUniforms(ZGeomViewEntry *pGeomViewEntry, ZCameraViewEntrySDL *pCamera, const SPrimDrawSetup *pPrim, ZTextureDrawEntry *pTextureDrawEntry,
    SDrawUniformsSDL *pVertex, bool bDot3)
{
    ZGeomDrawEntry *pGeomDraw = pGeomViewEntry->DrawEntry();
    ZMatrix Aligned;
    const ZMatrix *pMatrix = PlaneAlignedMatrix(pGeomDraw->m_pOverrideMatrix ? pGeomDraw->m_pOverrideMatrix : &pGeomDraw->m_RootMatrix,
        pPrim->lDrawMode, pCamera, pGeomViewEntry->IsLocal(), &Aligned);
    float ObjectToRoot[16];
    mload44(ObjectToRoot, pMatrix);
    float ScreenToClip[16];
    GsScreenToClip(ScreenToClip);
    float ToScreen[16];
    ApplyDepthBias(ToScreen, pGeomViewEntry->IsLocal() ? pCamera->m_CameraToScreen : pCamera->m_RootToScreen,
        bDot3 ? Dot3BiasScale(pPrim->lBias) : BiasToScale(pPrim->lBias, pPrim->lDrawMode), pCamera->m_CameraToScreen[14]);
    float ObjectToScreen[16];
    mmmul44(ObjectToScreen, ObjectToRoot, ToScreen);
    DrawUniformsDefault(pVertex);
    mmmul44(pVertex->ObjectToClip, ObjectToScreen, ScreenToClip);
    SkyPackDepth(pVertex->ObjectToClip, pGeomViewEntry, pCamera, pPrim);
    pVertex->FogDepth[0] = pCamera->m_fFogScale;
    pVertex->FogDepth[1] = pCamera->m_fFogAdd;
    if (Settings().lVersion == GAME_VERSION_PC && !pGeomViewEntry->IsLocal()) {
        float Eye[3];
        EyeInObject(Eye, pCamera, pMatrix);
        pVertex->Material[1][0] = Eye[0];
        pVertex->Material[1][1] = Eye[1];
        pVertex->Material[1][2] = Eye[2];
        pVertex->FogDepth[3] = 1.0f;
    }
    MaterialColorScale(pVertex->ColorScale, pPrim->lDiffuseColor, LIGHT_WHITE);
    if (pTextureDrawEntry && pTextureDrawEntry->m_pTexture) {
        pVertex->UVOffset[0] = pTextureDrawEntry->m_pTexture->GetOffsetX();
        pVertex->UVOffset[1] = pTextureDrawEntry->m_pTexture->GetOffsetY();
    }
}

void ZOldViewSDL::DrawStrips(const ZSortEntry *pEntry)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst->DrawEntry();
    if (!pPrimInstDraw || !pPrimInstDraw->m_pPrimDrawEntry) {
        DrawTraceReason("strips: no prim draw entry");
        return;
    }
    const SPrimDrawSetup *pPrim = static_cast<const SPrimDrawSetup *>(pPrimInstDraw->m_pPrimDrawEntry->m_pPrim);
    if (!pPrim || (pPrim->lDrawMode & PRIM_DRAWMODE_HIDDEN)) {
        DrawTraceReason("strips: hidden");
        return;
    }
    if (pPrim->lType != PRIM_TYPE_STRIPS && pPrim->lType != PRIM_TYPE_STRIPS_DOT3 && pPrim->lType != PRIM_TYPE_WIRE_STRIPS && pPrim->lType != PRIM_TYPE_SPLINES) {
        DrawTraceReason("strips: prim type");
        return;
    }
    if (pPrim->lDrawMode & PRIM_DRAWMODE_MIRROR) {
        DrawTraceReason("strips: mirror glass");
        return;
    }
    const SMeshSDL *pMesh = MeshForDraw(DrawList(), pPrim);
    ZGeomViewEntry *pGeomViewEntry = pPrimInst->m_pGeomViewEntry;
    ZGeomDrawEntry *pGeomDraw = pGeomViewEntry ? pGeomViewEntry->DrawEntry() : 0;
    ZCameraViewEntrySDL *pCamera = EntryCamera(pEntry);
    if (!pMesh || !pGeomDraw || !pCamera) {
        DrawTraceReason(!pMesh ? "strips: no mesh" : "strips: no geom or camera");
        return;
    }
    const bool bModGlb = ModModelsHasOverride(pPrim);
    const SPrimStripsPS2 *pStrips = reinterpret_cast<const SPrimStripsPS2 *>(pPrim);
    SGsStateSDL Gs;
    GsCalcMaterialState(&Gs, GsRoomFogColor(), pPrim->lDrawMode, pPrim->lType, pPrim->lTextureId, pStrips->lAlphaCutoff, true);
    uint32 lSampler = DRAW_SAMPLER_LINEAR_REPEAT;
    SDL_GPUTexture *pTexture = 0;
    if (bModGlb) {
        pTexture = ModModelsTextureForPrim(DrawList()->pGpu->pDevice, pPrim);
        Gs.bTextured = pTexture != 0;
    } else {
        pTexture = EntryTexture(DrawList(), pPrimInst, &Gs, &lSampler);
    }
    SDL_GPUBuffer *pLitBuffer = (DebugColors() || bModGlb) ? 0 : LitMeshVertexBuffer(DrawList(), pPrimInstDraw, pPrim);
    SDrawUniformsSDL Vertex;
    StripsUniforms(pGeomViewEntry, pCamera, pPrim, pPrimInstDraw->TextureDrawEntry(), &Vertex);
    StripsAngleBlendFade(pPrim, pGeomViewEntry, pCamera, &Vertex);
    MaterialColorScale(Vertex.ColorScale, pPrim->lDiffuseColor, pLitBuffer ? LIGHT_WHITE : LitMeshStaticLight(pPrim, pGeomDraw));
    float afLightTint[3];
    if (PortModLightTint(afLightTint)) {
        Vertex.ColorScale[0] *= afLightTint[0];
        Vertex.ColorScale[1] *= afLightTint[1];
        Vertex.ColorScale[2] *= afLightTint[2];
    }
    const ZMatrix *pLightMat = pGeomDraw->m_pOverrideMatrix ? pGeomDraw->m_pOverrideMatrix : &pGeomDraw->m_RootMatrix;
    bool bSurface = PortModApplyDynamicLights(pLightMat->p0, Vertex.ColorScale) && !pGeomViewEntry->IsLocal() && !DebugColors();
    if (bSurface)
        mload44(Vertex.ObjectToWorld, pLightMat);
    if (DebugColors()) {
        Gs.bTextured = false;
        pTexture = 0;
        uint8 Color[4];
        DebugColor(Color, pPrim);
        for (uint32 c = 0; c != 3; c++)
            Vertex.ColorScale[c] = Color[c] / 128.0f;
        Vertex.ColorScale[3] = 1.0f;
    }
    SFragmentUniformsSDL Fragment;
    SDrawStateSDL State;
    uint32 lFixAlpha;
    GsToDrawState(&Gs, &State, &Fragment, &lFixAlpha);
    if (bSurface)
        State.lShader = DrawSurfaceLightShader();
    uint32 lUniforms = DrawListAddUniforms(DrawList(), &Vertex, &Fragment);
    SDL_GPUBuffer *pVertexBuffer = pLitBuffer ? pLitBuffer : pMesh->pVertexBuffer;
    for (uint32 i = 0; i != pMesh->lNrSubMeshes; i++) {
        const SPrimDecodeSubMesh *pSubMesh = &pMesh->pSubMeshes[i];
        if (pSubMesh->lFlags & PRIMDECODE_HIDDEN || !pSubMesh->lNrIndices)
            continue;
        if (DrawListAddMesh(DrawList(), &State, pTexture, lSampler, lUniforms, lFixAlpha, pVertexBuffer, pMesh->pIndexBuffer, true,
                pSubMesh->lFirstIndex, pSubMesh->lNrIndices, pSubMesh->lFirstVertex) &&
            !pGeomViewEntry->IsLocal() && !DrawStateOnlyDarkens(&State))
            HighlightRecordMesh(DrawList(), pGeomDraw->m_pBaseGeom, Vertex.ObjectToClip, pSubMesh->lFirstIndex, pSubMesh->lNrIndices,
                pSubMesh->lFirstVertex, pCamera->m_RootToClip, pVertexBuffer, pMesh->pIndexBuffer, false, pPrim);
    }
}

bool ZOldViewSDL::ExitVsExitChck(SRenderExit *pView, const float *pCorners, const SRenderExit &exit) const
{
    return ClipRenderExit(pView, pCorners, exit);
}

bool ZOldViewSDL::InitializeExit(float *pFarCorners, float *pPlane, float *pCorners, const float *m0, const float *p0, const ZROOM::ZExit *pExit) const
{
    return TransformRenderExit(pFarCorners, pPlane, pCorners, m0, p0, pExit);
}
