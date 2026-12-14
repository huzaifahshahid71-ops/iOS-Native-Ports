#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/drawtracesdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/old/particle_asmps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zparticle.h"
#include "engine/geomsbase/zparticlebox.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/debug/_sdl/tracesdl.h"

enum {
    PARTICLES_PER_PACKET = 41,
    PARTICLE_PACKET_SPARE = 8,
    PARTICLE_COLOR_LAST = PARTICLE_COLOR_SEGMENTS,
    QUAD_CORNERS = 4,
    QUAD_VERTICES = 6,
    PRIMINST_CONTROL_LOCAL_TRANSFER = 0x4,
    BOX_MASK_BITS = 0xffff,
    BOX_COLOR_BITS = 0x7f,
    GS_COLOR_BITS = 0xff
};

static const float PARTICLE_NEAR = 50.0f;
static const float PARTICLE_FAR = 10000.0f;
static const float GS_COORDINATE_MIN = 0.0f;
static const float GS_COORDINATE_MAX = 4095.9375f;
static const float PARTICLE_TIME_UNITS = 4096.0f;
static const float PARTICLE_ANGLE_UNITS = 651.8986f;
static const float PARTICLE_HALF_ANGLE_UNITS = 325.9493f;
static const float PARTICLE_HALF = 0.5f;
static const float BOX_SCALE_RADIUS = 100.0f;
static const float TURN = 6.28318548f;

static const uint32 QuadCorner[QUAD_VERTICES] = { 0, 1, 2, 1, 3, 2 };
static const float ParticleUV[QUAD_CORNERS][2] = { { 1.0f, 1.0f }, { 0.0f, 1.0f }, { 1.0f, 0.0f }, { 0.0f, 0.0f } };
static const float ParticleAcross[QUAD_CORNERS] = { 1.0f, -1.0f, 1.0f, -1.0f };
static const float ParticleAlong[QUAD_CORNERS] = { 1.0f, 1.0f, -1.0f, -1.0f };

struct SSpriteBatchSDL {
    SDrawStateSDL State;
    SDL_GPUTexture *pTexture;
    uint32 lSampler;
    uint32 lUniforms;
    uint32 lFixAlpha;
};

struct SParticleSetupSDL {
    const float *pToScreen;
    float vGravity[3];
    float fFriction;
    float fFrameTime;
    float afScale[3];
    float afAngleSpeed[3];
    float fFocal;
    float fAspect;
    float fMotionStretch;
    float ObjectToCamera[16];
    const float *pColorTable;
};

struct SBoxSpaceSDL {
    float ObjectToScreen[16];
    float ObjectToCamera[16];
    const float *pCameraToScreen;
    float Right[3];
    float Up[3];
    float View[3];
    float fLeft;
    float fTop;
    float fRight;
    float fBottom;
    float fHalfHeight;
    float fPixelAspect;
    float fFocalY;
};

static ZCameraViewEntrySDL *SpriteCamera(const ZPrimInstViewEntry *pPrimInst)
{
    return static_cast<ZCameraViewEntrySDL *>(pPrimInst->m_pGeomViewEntry->m_pCameraViewEntry);
}

static bool IsLocalTransfer(const ZPrimInstViewEntry *pPrimInst)
{
    return (pPrimInst->m_lControl & PRIMINST_CONTROL_LOCAL_TRANSFER) != 0;
}

static ZMatrix *SpriteMatrix(const ZPrimInstViewEntry *pPrimInst)
{
    if (pPrimInst->m_pOverrideMatrix)
        return pPrimInst->m_pOverrideMatrix;
    return &pPrimInst->m_pGeomViewEntry->DrawEntry()->m_RootMatrix;
}

static void RowTransform(float *pOut, const float *pPoint, const float *pMatrix)
{
    for (uint32 i = 0; i != 4; i++)
        pOut[i] = pPoint[0] * pMatrix[i] + pPoint[1] * pMatrix[4 + i] + pPoint[2] * pMatrix[8 + i] + pMatrix[12 + i];
}

static void RowRotate(float *pOut, const float *pVector, const float *pMatrix)
{
    for (uint32 i = 0; i != 3; i++)
        pOut[i] = pVector[0] * pMatrix[i] + pVector[1] * pMatrix[4 + i] + pVector[2] * pMatrix[8 + i];
}

static void ClearTranslation(float *pMatrix)
{
    pMatrix[12] = 0.0f;
    pMatrix[13] = 0.0f;
    pMatrix[14] = 0.0f;
    pMatrix[15] = 1.0f;
}

static void SetScreenVertex(SDrawVertexSDL *pVertex, float fX, float fY, float fZ, float fW, float fU, float fV, const uint8 *pColor)
{
    pVertex->Position[0] = fX * fW;
    pVertex->Position[1] = fY * fW;
    pVertex->Position[2] = fZ * fW;
    pVertex->Position[3] = fW;
    pVertex->UV[0] = fU;
    pVertex->UV[1] = fV;
    SDL_memcpy(pVertex->Color, pColor, 4);
}

static void BeginSpriteBatch(ZOldViewSDL *pView, const ZSortEntry *pEntry, SSpriteBatchSDL *pBatch)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    SGsStateSDL Gs;
    pView->SpriteState(pEntry, &Gs);
    ZTextureDrawEntry *pTextureDrawEntry = pPrimInst->DrawEntry()->TextureDrawEntry();
    bool bLinear = true;
    pBatch->pTexture = 0;
    if (pTextureDrawEntry && Gs.bTextured)
        pBatch->pTexture = TextureForDraw(pView->DrawList(), pTextureDrawEntry->m_pTexture, &bLinear);
    pBatch->lSampler = GsSampler(&Gs, bLinear);
    pBatch->lUniforms = pView->SpriteUniforms(SpriteCamera(pPrimInst), &Gs, &pBatch->State, &pBatch->lFixAlpha);
}

static bool AddQuad(ZOldViewSDL *pView, const SSpriteBatchSDL *pBatch, const SDrawVertexSDL *pCorners)
{
    SDrawVertexSDL *pQuad = DrawListAddVertices(pView->DrawList(), &pBatch->State, pBatch->pTexture, pBatch->lSampler,
        pBatch->lUniforms, pBatch->lFixAlpha, QUAD_VERTICES);
    if (!pQuad)
        return false;
    for (uint32 i = 0; i != QUAD_VERTICES; i++)
        pQuad[i] = pCorners[QuadCorner[i]];
    return true;
}

static void ParticleMotionMatrix(const ZPrimInstViewEntry *pPrimInst, float *pObjectToCamera)
{
    float LocalToRoot[16];
    mload44(LocalToRoot, SpriteMatrix(pPrimInst));
    ClearTranslation(LocalToRoot);
    if (IsLocalTransfer(pPrimInst)) {
        SDL_memcpy(pObjectToCamera, LocalToRoot, sizeof(LocalToRoot));
        return;
    }
    float RootToCamera[16];
    SDL_memcpy(RootToCamera, SpriteCamera(pPrimInst)->m_RootToCamera44, sizeof(RootToCamera));
    ClearTranslation(RootToCamera);
    mmmul44(pObjectToCamera, LocalToRoot, RootToCamera);
}

static void ParticleSetup(const SSpriteArrayParticle *pHeader, const ZPrimInstViewEntry *pPrimInst, SParticleSetupSDL *pSetup)
{
    ZCameraViewEntrySDL *pCamera = SpriteCamera(pPrimInst);
    pSetup->pToScreen = IsLocalTransfer(pPrimInst) ? pCamera->m_CameraToScreen : pCamera->m_RootToScreen;
    for (uint32 c = 0; c != 3; c++)
        pSetup->vGravity[c] = pHeader->vScaledGravity[c];
    pSetup->fFriction = pHeader->fFriction;
    pSetup->fFrameTime = g_pSysInterface->FrameTime;
    pSetup->afScale[0] = pHeader->fScale;
    pSetup->afScale[1] = pHeader->fScaleVel;
    pSetup->afScale[2] = pHeader->fScaleAcc * PARTICLE_HALF;
    pSetup->afAngleSpeed[0] = pHeader->fAngleSpeed * PARTICLE_ANGLE_UNITS;
    pSetup->afAngleSpeed[1] = pHeader->fAngleSpeedVel * PARTICLE_ANGLE_UNITS;
    pSetup->afAngleSpeed[2] = pHeader->fAngleSpeedAcc * PARTICLE_HALF_ANGLE_UNITS;
    pSetup->fFocal = pCamera->m_CameraToScreen[0];
    pSetup->fAspect = -pCamera->m_CameraToScreen[5] / pCamera->m_CameraToScreen[0];
    pSetup->fMotionStretch = pHeader->fMotionStretch;
    pSetup->pColorTable = pHeader->pfColorTable;
    if (pSetup->fMotionStretch != 0.0f)
        ParticleMotionMatrix(pPrimInst, pSetup->ObjectToCamera);
}

static float RotationDirection(float fColorRate)
{
    uint32 lBits;
    SDL_memcpy(&lBits, &fColorRate, sizeof(lBits));
    return (lBits & 1) ? -1.0f : 1.0f;
}

static void ParticleColor(const SParticleSetupSDL *pSetup, const SParticleVU1 *pRecord, float fAge, uint8 *pColor)
{
    float fPosition = pRecord->fColorRate * fAge * PARTICLE_TIME_UNITS;
    int32 lIndex = 0;
    float fFraction = 0.0f;
    if (fPosition >= PARTICLE_COLOR_LAST) {
        lIndex = PARTICLE_COLOR_LAST;
    } else if (fPosition > -1.0f) {
        lIndex = static_cast<int32>(fPosition);
        fFraction = fPosition - static_cast<float>(lIndex);
    }
    int32 lNext = lIndex < PARTICLE_COLOR_LAST ? lIndex + 1 : lIndex;
    const float *pFrom = &pSetup->pColorTable[lIndex * 4];
    const float *pTo = &pSetup->pColorTable[lNext * 4];
    for (uint32 c = 0; c != 4; c++)
        pColor[c] = static_cast<uint8>(static_cast<int32>(pFrom[c] + (pTo[c] - pFrom[c]) * fFraction) & GS_COLOR_BITS);
}

static void ParticleRotatedAxes(const SParticleSetupSDL *pSetup, const SParticleVU1 *pRecord, int16 lStartAngle, float fAge,
    float fHalf, float *pAcross, float *pAlong)
{
    const float *pSpeed = pSetup->afAngleSpeed;
    float fSpin = (pSpeed[0] + pSpeed[1] * fAge + pSpeed[2] * fAge * fAge) * fAge * RotationDirection(pRecord->fColorRate);
    float fTurns = (static_cast<float>(lStartAngle) + fSpin) / PARTICLE_TIME_UNITS;
    float fCos = SDL_cosf(fTurns * TURN);
    float fSin = SDL_sinf(fTurns * TURN);
    pAcross[0] = fHalf * fCos;
    pAcross[1] = fHalf * pSetup->fAspect * fSin;
    pAlong[0] = -fHalf * fSin;
    pAlong[1] = fHalf * pSetup->fAspect * fCos;
}

static bool ParticleStretchedAxes(const SParticleSetupSDL *pSetup, const SParticleVU1 *pRecord, float fDecay, float fHalf,
    float *pAcross, float *pAlong)
{
    float Velocity[3];
    for (uint32 c = 0; c != 3; c++)
        Velocity[c] = pSetup->vGravity[c] - pRecord->vC2[c] * pSetup->fFriction * fDecay;
    float CameraVelocity[3];
    RowRotate(CameraVelocity, Velocity, pSetup->ObjectToCamera);
    float fSpeed2 = CameraVelocity[0] * CameraVelocity[0] + CameraVelocity[1] * CameraVelocity[1];
    if (!(fSpeed2 > 0.0f))
        return false;
    float fInverse = 1.0f / SDL_sqrtf(fSpeed2);
    float fDirX = CameraVelocity[0] * fInverse;
    float fDirY = CameraVelocity[1] * fInverse;
    float fStretch = 1.0f + pSetup->fMotionStretch * pSetup->fMotionStretch * fSpeed2;
    pAcross[0] = fHalf * fDirY;
    pAcross[1] = fHalf * pSetup->fAspect * fDirX;
    pAlong[0] = fHalf * fStretch * fDirX;
    pAlong[1] = -fHalf * fStretch * pSetup->fAspect * fDirY;
    return true;
}

static bool ParticleCorners(const SParticleSetupSDL *pSetup, const SParticleVU1 *pRecord, int16 lStartAngle, SDrawVertexSDL *pCorners)
{
    float fAge = pSetup->fFrameTime - pRecord->fStartTime;
    float fDecay = SDL_expf(-pSetup->fFriction * fAge);
    float Position[3];
    for (uint32 c = 0; c != 3; c++)
        Position[c] = pRecord->vC1[c] + pSetup->vGravity[c] * fAge + pRecord->vC2[c] * fDecay;
    float Clip[4];
    RowTransform(Clip, Position, pSetup->pToScreen);
    float fW = Clip[3];
    if (!(fW >= PARTICLE_NEAR) || !(fW <= PARTICLE_FAR)) {
        DrawTraceReason("particles: outside near or far");
        return false;
    }
    float fSize = pSetup->afScale[0] + pSetup->afScale[1] * fAge + pSetup->afScale[2] * fAge * fAge;
    float fHalf = PARTICLE_HALF * pSetup->fFocal * fSize;
    float Across[2];
    float Along[2];
    if (pSetup->fMotionStretch != 0.0f) {
        if (!ParticleStretchedAxes(pSetup, pRecord, fDecay, fHalf, Across, Along))
            return false;
    } else {
        ParticleRotatedAxes(pSetup, pRecord, lStartAngle, fAge, fHalf, Across, Along);
    }
    uint8 Color[4];
    ParticleColor(pSetup, pRecord, fAge, Color);
    float fQ = 1.0f / fW;
    float fDepth = Clip[2] * fQ;
    for (uint32 k = 0; k != QUAD_CORNERS; k++) {
        float fX = (Clip[0] + Across[0] * ParticleAcross[k] + Along[0] * ParticleAlong[k]) * fQ;
        float fY = (Clip[1] + Across[1] * ParticleAcross[k] + Along[1] * ParticleAlong[k]) * fQ;
        if (!(fX >= GS_COORDINATE_MIN && fX <= GS_COORDINATE_MAX && fY >= GS_COORDINATE_MIN && fY <= GS_COORDINATE_MAX)) {
            DrawTraceReason("particles: outside the GS coordinate range");
            return false;
        }
        SetScreenVertex(&pCorners[k], fX, fY, fDepth, 1.0f, ParticleUV[k][0], ParticleUV[k][1], Color);
    }
    return true;
}

static bool WeatherTraceEnabled();

enum {
    PARTICLE_TRACE_PERIOD = 300
};

void ZOldViewSDL::DrawSpritesParticles(const ZSortEntry *pEntry, const SSpriteArray *pArray)
{
    const SSpriteArrayParticle *pHeader = static_cast<const SSpriteArrayParticle *>(pArray);
    if (!pHeader->pfColorTable)
        return;
    SSpriteBatchSDL Batch;
    BeginSpriteBatch(this, pEntry, &Batch);
    SParticleSetupSDL Setup;
    ParticleSetup(pHeader, pEntry->m_pPrimInstViewEntry, &Setup);
    SParticleVU1 Packet[PARTICLES_PER_PACKET + PARTICLE_PACKET_SPARE];
    const SSpriteArrayElementParticle *pSprite = pHeader->pSpritesParticle;
    uint32 lNrSprites = pHeader->lNumSprites;
    uint32 lDrawn = 0;
    while (lNrSprites) {
        uint32 lPacketNrSprites = lNrSprites < PARTICLES_PER_PACKET ? lNrSprites : PARTICLES_PER_PACKET;
        pSprite = ParticleCalc(pSprite, Packet, lPacketNrSprites, 0);
        const int16 *pAngles = reinterpret_cast<const int16 *>(reinterpret_cast<const uint64 *>(&Packet[lPacketNrSprites]) + 1);
        for (uint32 i = 0; i != lPacketNrSprites; i++) {
            SDrawVertexSDL Corners[QUAD_CORNERS];
            if (!ParticleCorners(&Setup, &Packet[i], pAngles[i], Corners))
                continue;
            if (!AddQuad(this, &Batch, Corners))
                return;
            lDrawn++;
        }
        lNrSprites -= lPacketNrSprites;
    }
    if (WeatherTraceEnabled()) {
        static uint32 s_lCalls;
        if (!(s_lCalls++ % PARTICLE_TRACE_PERIOD))
            SDL_Log("weather: particles: sprites %u, drawn %u, scale %g, motion stretch %g", static_cast<uint32>(pHeader->lNumSprites),
                lDrawn, pHeader->fScale, pHeader->fMotionStretch);
    }
}

static void BoxSpace(const ZOldViewSDL *pView, const ZPrimInstViewEntry *pPrimInst, SBoxSpaceSDL *pSpace)
{
    ZCameraViewEntrySDL *pCamera = SpriteCamera(pPrimInst);
    bool bLocal = IsLocalTransfer(pPrimInst);
    float ObjectToRoot[16];
    mload44(ObjectToRoot, SpriteMatrix(pPrimInst));
    mmmul44(pSpace->ObjectToScreen, ObjectToRoot, bLocal ? pCamera->m_CameraToScreen : pCamera->m_RootToScreen);
    if (bLocal)
        SDL_memcpy(pSpace->ObjectToCamera, ObjectToRoot, sizeof(ObjectToRoot));
    else
        mmmul44(pSpace->ObjectToCamera, ObjectToRoot, pCamera->m_RootToCamera44);
    pSpace->pCameraToScreen = pCamera->m_CameraToScreen;
    for (uint32 a = 0; a != 3; a++) {
        const float *pAxis = &ObjectToRoot[a * 4];
        float Axis[3];
        if (bLocal)
            SDL_memcpy(Axis, pAxis, sizeof(Axis));
        else
            RowRotate(Axis, pAxis, pCamera->m_RootToCamera44);
        pSpace->Right[a] = Axis[0];
        pSpace->Up[a] = Axis[1];
        pSpace->View[a] = Axis[2];
    }
    const uint32 *pViewPort = pView->Viewport();
    int32 lHalfWidth = static_cast<int32>(pViewPort[2] - pViewPort[0]) >> 1;
    int32 lHalfHeight = static_cast<int32>(pViewPort[3] - pViewPort[1]) >> 1;
    float fCenterX = pCamera->m_CameraToScreen[8];
    float fCenterY = pCamera->m_CameraToScreen[9];
    // In widescreen a view across the whole 4:3 picture reaches the wider
    // picture's edges: bounded by the 4:3 viewport, the snow and rain stopped
    // at its sides.
    float fViewLeft = static_cast<float>(pViewPort[0]);
    float fViewRight = static_cast<float>(pViewPort[2]);
    GpuWidenScreenEdges(&fViewLeft, &fViewRight);
    pSpace->fLeft = fCenterX - lHalfWidth + (fViewLeft - static_cast<float>(pViewPort[0]));
    pSpace->fTop = fCenterY - lHalfHeight;
    pSpace->fRight = fCenterX + lHalfWidth - 1.0f + (fViewRight - static_cast<float>(pViewPort[2]));
    pSpace->fBottom = fCenterY + lHalfHeight - 1.0f;
    pSpace->fHalfHeight = static_cast<float>(lHalfHeight);
    pSpace->fFocalY = -pCamera->m_CameraToScreen[5];
    pSpace->fPixelAspect = pSpace->fFocalY != 0.0f ? pCamera->m_CameraToScreen[0] / pSpace->fFocalY : 1.0f;
}

static void BoxPoint(const SSpriteBox *pBox, const float *pFraction, float *pPoint)
{
    for (uint32 c = 0; c != 3; c++) {
        float fBottom0 = pBox->vCornerBot0[c] + pBox->vDirectionBot0[c] * pFraction[0];
        float fBottom1 = pBox->vCornerBot1[c] + pBox->vDirectionBot1[c] * pFraction[0];
        float fTop0 = pBox->vCornerTop0[c] + pBox->vDirectionTop0[c] * pFraction[0];
        float fTop1 = pBox->vCornerTop1[c] + pBox->vDirectionTop1[c] * pFraction[0];
        float fBottom = fBottom0 + (fBottom1 - fBottom0) * pFraction[2];
        float fTop = fTop0 + (fTop1 - fTop0) * pFraction[2];
        pPoint[c] = fBottom + (fTop - fBottom) * pFraction[1];
    }
}

static bool BoxMaskPasses(uint32 lBoxMask, const SSpriteArrayElementBox *pSprite)
{
    uint32 lLow = pSprite->lMask1 & BOX_MASK_BITS;
    uint32 lHigh = pSprite->lMask2 & BOX_MASK_BITS;
    return (lLow & lBoxMask) == lLow && (lHigh & (lBoxMask >> 16)) == lHigh;
}

static void BoxColor(uint32 lColor, uint8 *pColor)
{
    pColor[0] = static_cast<uint8>(lColor >> 17 & BOX_COLOR_BITS);
    pColor[1] = static_cast<uint8>(lColor >> 9 & BOX_COLOR_BITS);
    pColor[2] = static_cast<uint8>(lColor >> 1 & BOX_COLOR_BITS);
    pColor[3] = static_cast<uint8>(lColor >> 26);
}

static bool SnowCorners(const SBoxSpaceSDL *pSpace, const SSpriteArrayBox *pArrayBox, const SSpriteBox *pBox,
    const SSpriteArrayElementBox *pSprite, const uint8 *pColor, SDrawVertexSDL *pCorners)
{
    if (!BoxMaskPasses(pBox->lMask, pSprite))
        return false;
    float Center[3];
    BoxPoint(pBox, pSprite->p, Center);
    float TopRight[3];
    float BottomLeft[3];
    for (uint32 c = 0; c != 3; c++) {
        float fOffset = (pSpace->Up[c] + pSpace->Right[c]) * pSprite->fScale;
        TopRight[c] = Center[c] + fOffset;
        BottomLeft[c] = Center[c] - fOffset;
    }
    float ClipA[4];
    float ClipB[4];
    RowTransform(ClipA, TopRight, pSpace->ObjectToScreen);
    RowTransform(ClipB, BottomLeft, pSpace->ObjectToScreen);
    float fW = ClipA[3];
    if (!(fW > pArrayBox->fNear) || fW > pArrayBox->fFar)
        return false;
    float fQ = 1.0f / fW;
    float fRight = ClipA[0] * fQ;
    float fTop = ClipA[1] * fQ;
    float fLeft = ClipB[0] * fQ;
    float fBottom = ClipB[1] * fQ;
    if (!(fLeft > pSpace->fLeft) || fRight > pSpace->fRight || !(fTop > pSpace->fTop) || fBottom > pSpace->fBottom)
        return false;
    float fDepth = ClipB[2] * fQ;
    SetScreenVertex(&pCorners[0], fRight, fTop, fDepth, 1.0f, pSprite->fULeft, 0.0f, pColor);
    SetScreenVertex(&pCorners[1], fLeft, fTop, fDepth, 1.0f, pSprite->fURight, 0.0f, pColor);
    SetScreenVertex(&pCorners[2], fRight, fBottom, fDepth, 1.0f, pSprite->fULeft, 1.0f, pColor);
    SetScreenVertex(&pCorners[3], fLeft, fBottom, fDepth, 1.0f, pSprite->fURight, 1.0f, pColor);
    return true;
}

// The PC release's snow and rain (rendermaterialspritesd3d.cpp: the instances
// ZRenderObjectInstanceSpritesArraySnowD3D, PC 0x49a760, and ...RainD3D,
// 0x49aec0, with Sprite.fx's AmbientSpritesSnow and AmbientSpritesRain). The
// box arrays are the PS2's (ZParticleBox and ZCubeGridParticles are shared
// code); only the drawing differs:
// - every size is the PC's fScale, twice the PS2's (PC_PARTICLE_SIZE_SCALE);
// - a snow flake is a billboard of half size fScale in clip units, so on
//   screen its half height is fScale / depth of the view's half height (the
//   PS2 projects a world square of half size fScale / 2, which is
//   1 / (2 tan(half the vertical field of view)) times that), and it is drawn
//   even where it crosses the view's edge;
// - a rain streak is centred on its particle (the PS2's starts there) and
//   reaches fScale either side, across the plane of the eye ray and the
//   streak;
// - the colour is the array's lColor in D3D units (byte / 255, doubled by the
//   pixel shader's 2 × diffuse × texel), where the PS2 halves the colour and
//   quarters the alpha (ZOldViewPS2::DrawSpritesBox, 0x2b0d80);
// - both fade out over the last tenth of the array's fFar.
// The blend is the PS2's (source alpha, one): the PC's binder (PC 0x495070)
// sets SrcAlpha/One for the draw mode of M02's snow and M12's rain (0x4c002).
enum {
    PC_WEATHER_SNOW = 0,
    PC_WEATHER_RAIN = 1,
    PC_WEATHER_KINDS = 2,
    PC_WEATHER_TRACE_PERIOD = 600
};

static const float PC_WEATHER_FADE_SPAN = 0.1f;
// ZParticleBox::ClassInit halves m_fParticleSize into each sprite's fScale on
// the PS2 (0x18a538); the PC's (0x4f1750) stores it whole.
static const float PC_PARTICLE_SIZE_SCALE = 2.0f;
// The port's fragment program takes a vertex byte of 0x80 as 1.0 and a texel's
// alpha byte of 255 as 2.0 (general.hlsl); the PC takes both as byte / 255 and
// doubles the product of the vertex colour and the texel.
static const float PC_COLOR_TO_GS = 2.0f * 128.0f / 255.0f;
static const float PC_ALPHA_TO_GS = 2.0f * 128.0f * 128.0f / (255.0f * 255.0f);

static bool PcWeatherActive()
{
    static int s_lForced = -2;
    if (s_lForced == -2) {
        const char *pszValue = SDL_getenv("OPENBLOOD_PC_WEATHER");
        s_lForced = pszValue ? SDL_atoi(pszValue) : -1;
    }
    if (s_lForced >= 0)
        return s_lForced != 0;
    return PcDataActive();
}

static bool WeatherTraceEnabled()
{
    return TraceLevelSDL(TRACE_WEATHER) != 0;
}

static void WeatherTrace(uint32 lKind, bool bPc, const ZSortEntry *pEntry, const SSpriteArrayBox *pArrayBox, const SBoxSpaceSDL *pSpace, uint32 lDrawn)
{
    static uint32 s_alCalls[PC_WEATHER_KINDS];
    if (s_alCalls[lKind]++ % PC_WEATHER_TRACE_PERIOD)
        return;
    const SSpriteArrayElementBox *pFirst = reinterpret_cast<const SSpriteArrayElementBox *>(pArrayBox->pSprites);
    const SPrimSpritesArray *pPrim = static_cast<const SPrimSpritesArray *>(pEntry->m_pPrimInstViewEntry->DrawEntry()->m_pPrimDrawEntry->m_pPrim);
    SDL_Log("weather: %s (%s) boxes %u, sprites %u, drawn %u, colour %08x, near %g, far %g, scale %g, direction scale %g, focal y / half height %g, texture %u, draw mode %08x",
        lKind == PC_WEATHER_SNOW ? "snow" : "rain", bPc ? "PC" : "PS2", pArrayBox->lNrBoxes, static_cast<uint32>(pArrayBox->lNumSprites),
        lDrawn, pArrayBox->lColor, pArrayBox->fNear, pArrayBox->fFar, pArrayBox->lNumSprites ? pFirst->fScale : 0.0f,
        pArrayBox->fDirectionScale, pSpace->fFocalY / pSpace->fHalfHeight, static_cast<uint32>(pPrim->lTextureId), static_cast<uint32>(pPrim->lDrawMode));
}

static float PcWeatherFade(const SSpriteArrayBox *pArrayBox, float fDepth)
{
    float fFar = pArrayBox->fFar;
    float fFade = (fFar - fDepth) / (fFar * PC_WEATHER_FADE_SPAN);
    return fFade < 0.0f ? 0.0f : (fFade > 1.0f ? 1.0f : fFade);
}

static uint8 PcWeatherByte(float fValue)
{
    return static_cast<uint8>(fValue >= 255.0f ? 255.0f : fValue + 0.5f);
}

static void PcWeatherColor(uint32 lColor, float fFade, uint8 *pColor)
{
    pColor[0] = PcWeatherByte(static_cast<float>(lColor >> 16 & GS_COLOR_BITS) * PC_COLOR_TO_GS * fFade);
    pColor[1] = PcWeatherByte(static_cast<float>(lColor >> 8 & GS_COLOR_BITS) * PC_COLOR_TO_GS * fFade);
    pColor[2] = PcWeatherByte(static_cast<float>(lColor & GS_COLOR_BITS) * PC_COLOR_TO_GS * fFade);
    pColor[3] = PcWeatherByte(static_cast<float>(lColor >> 24) * PC_ALPHA_TO_GS * fFade);
}

static bool SnowCornersPc(const SBoxSpaceSDL *pSpace, const SSpriteArrayBox *pArrayBox, const SSpriteBox *pBox,
    const SSpriteArrayElementBox *pSprite, SDrawVertexSDL *pCorners)
{
    if (!BoxMaskPasses(pBox->lMask, pSprite))
        return false;
    float Center[3];
    BoxPoint(pBox, pSprite->p, Center);
    float Clip[4];
    RowTransform(Clip, Center, pSpace->ObjectToScreen);
    float fW = Clip[3];
    if (!(fW > pArrayBox->fNear) || !(fW < pArrayBox->fFar))
        return false;
    float fQ = 1.0f / fW;
    float fX = Clip[0] * fQ;
    float fY = Clip[1] * fQ;
    float fHalfY = pSprite->fScale * PC_PARTICLE_SIZE_SCALE * fQ * pSpace->fHalfHeight;
    float fHalfX = fHalfY * pSpace->fPixelAspect;
    float fLeft = fX - fHalfX;
    float fRight = fX + fHalfX;
    float fTop = fY - fHalfY;
    float fBottom = fY + fHalfY;
    if (fRight < pSpace->fLeft || fLeft > pSpace->fRight || fBottom < pSpace->fTop || fTop > pSpace->fBottom)
        return false;
    uint8 Color[4];
    PcWeatherColor(pArrayBox->lColor, PcWeatherFade(pArrayBox, fW), Color);
    if (!Color[3])
        return false;
    float fDepth = Clip[2] * fQ;
    SetScreenVertex(&pCorners[0], fRight, fTop, fDepth, 1.0f, pSprite->fURight, 0.0f, Color);
    SetScreenVertex(&pCorners[1], fLeft, fTop, fDepth, 1.0f, pSprite->fULeft, 0.0f, Color);
    SetScreenVertex(&pCorners[2], fRight, fBottom, fDepth, 1.0f, pSprite->fURight, 1.0f, Color);
    SetScreenVertex(&pCorners[3], fLeft, fBottom, fDepth, 1.0f, pSprite->fULeft, 1.0f, Color);
    return true;
}

void ZOldViewSDL::DrawSpritesBox(const ZSortEntry *pEntry, const SSpriteArray *pArray)
{
    const SSpriteArrayBox *pArrayBox = static_cast<const SSpriteArrayBox *>(pArray);
    const SSpriteArrayElementBox *pSprites = reinterpret_cast<const SSpriteArrayElementBox *>(pArrayBox->pSprites);
    SSpriteBatchSDL Batch;
    BeginSpriteBatch(this, pEntry, &Batch);
    SBoxSpaceSDL Space;
    BoxSpace(this, pEntry->m_pPrimInstViewEntry, &Space);
    uint8 Color[4];
    BoxColor(pArrayBox->lColor, Color);
    bool bPc = PcWeatherActive();
    uint32 lDrawn = 0;
    for (uint32 b = 0; b != pArrayBox->lNrBoxes; b++) {
        const SSpriteBox *pBox = pArrayBox->pBoxes[b];
        for (uint32 i = 0; i != pArrayBox->lNumSprites; i++) {
            SDrawVertexSDL Corners[QUAD_CORNERS];
            bool bVisible = bPc ? SnowCornersPc(&Space, pArrayBox, pBox, &pSprites[i], Corners) : SnowCorners(&Space, pArrayBox, pBox, &pSprites[i], Color, Corners);
            if (!bVisible)
                continue;
            if (!AddQuad(this, &Batch, Corners))
                return;
            lDrawn++;
        }
    }
    if (WeatherTraceEnabled())
        WeatherTrace(PC_WEATHER_SNOW, bPc, pEntry, pArrayBox, &Space, lDrawn);
}

static bool StreakCorners(const SBoxSpaceSDL *pSpace, const SSpriteArrayBox *pArrayBox, const SSpriteBox *pBox,
    const SSpriteArrayElementBoxDirection *pSprite, const uint8 *pColor, SDrawVertexSDL *pCorners)
{
    if (!BoxMaskPasses(pBox->lMask, pSprite))
        return false;
    float Head[3];
    float Tail[3];
    float TailFraction[3];
    for (uint32 c = 0; c != 3; c++)
        TailFraction[c] = pSprite->p[c] + pSprite->vDirection[c];
    BoxPoint(pBox, pSprite->p, Head);
    BoxPoint(pBox, TailFraction, Tail);
    float Direction[3];
    for (uint32 c = 0; c != 3; c++)
        Direction[c] = Tail[c] - Head[c];
    float Across[3];
    Across[0] = Direction[1] * pSpace->View[2] - pSpace->View[1] * Direction[2];
    Across[1] = Direction[2] * pSpace->View[0] - pSpace->View[2] * Direction[0];
    Across[2] = Direction[0] * pSpace->View[1] - pSpace->View[0] * Direction[1];
    float fLength = SDL_sqrtf(Across[0] * Across[0] + Across[1] * Across[1] + Across[2] * Across[2]);
    if (!(fLength > 0.0f))
        return false;
    float fWidth = pSprite->fScale / fLength;
    for (uint32 c = 0; c != 3; c++)
        Across[c] *= fWidth;
    const float *pEnds[QUAD_CORNERS] = { Head, Head, Tail, Tail };
    const float Side[QUAD_CORNERS] = { -1.0f, 1.0f, -1.0f, 1.0f };
    float Clip[QUAD_CORNERS][4];
    float fMinW = 0.0f;
    float fMinX = 0.0f;
    float fMinY = 0.0f;
    float fMaxX = 0.0f;
    float fMaxY = 0.0f;
    for (uint32 k = 0; k != QUAD_CORNERS; k++) {
        float Corner[3];
        for (uint32 c = 0; c != 3; c++)
            Corner[c] = pEnds[k][c] + Across[c] * Side[k];
        RowTransform(Clip[k], Corner, pSpace->ObjectToScreen);
        float fQ = 1.0f / Clip[k][3];
        float fX = Clip[k][0] * fQ;
        float fY = Clip[k][1] * fQ;
        if (k == 0 || Clip[k][3] < fMinW)
            fMinW = Clip[k][3];
        if (k == 0 || fX < fMinX)
            fMinX = fX;
        if (k == 0 || fY < fMinY)
            fMinY = fY;
        if (k == 0 || fX > fMaxX)
            fMaxX = fX;
        if (k == 0 || fY > fMaxY)
            fMaxY = fY;
    }
    if (!(fMinW > BOX_SCALE_RADIUS) || fMinW > pArrayBox->fFar)
        return false;
    if (fMinX > pSpace->fRight || fMinY > pSpace->fBottom || fMaxX < pSpace->fLeft || fMaxY < pSpace->fTop)
        return false;
    for (uint32 k = 0; k != QUAD_CORNERS; k++) {
        float fQ = 1.0f / Clip[k][3];
        float fU = k < 2 ? pSprite->fULeft : pSprite->fURight;
        float fV = (k & 1) ? 1.0f : 0.0f;
        SetScreenVertex(&pCorners[k], Clip[k][0] * fQ, Clip[k][1] * fQ, Clip[k][2] * fQ, Clip[k][3], fU, fV, pColor);
    }
    return true;
}

// Ambient_SpritesRain_VS11: the particle and the end of its direction go
// through the box, the streak runs from half the direction before the particle
// to half after it, and its width is fScale either side, across the plane of
// the eye ray and the streak (cross(p0, v0) in view space). Each corner fades
// by its own depth.
static bool StreakCornersPc(const SBoxSpaceSDL *pSpace, const SSpriteArrayBox *pArrayBox, const SSpriteBox *pBox,
    const SSpriteArrayElementBoxDirection *pSprite, SDrawVertexSDL *pCorners)
{
    if (!BoxMaskPasses(pBox->lMask, pSprite))
        return false;
    float Center[3];
    float End[3];
    float EndFraction[3];
    for (uint32 c = 0; c != 3; c++)
        EndFraction[c] = pSprite->p[c] + pSprite->vDirection[c];
    BoxPoint(pBox, pSprite->p, Center);
    BoxPoint(pBox, EndFraction, End);
    float Direction[3];
    for (uint32 c = 0; c != 3; c++)
        Direction[c] = End[c] - Center[c];
    float CenterView[4];
    float DirectionView[3];
    RowTransform(CenterView, Center, pSpace->ObjectToCamera);
    RowRotate(DirectionView, Direction, pSpace->ObjectToCamera);
    float Across[3];
    Across[0] = CenterView[1] * DirectionView[2] - CenterView[2] * DirectionView[1];
    Across[1] = CenterView[2] * DirectionView[0] - CenterView[0] * DirectionView[2];
    Across[2] = CenterView[0] * DirectionView[1] - CenterView[1] * DirectionView[0];
    float fLength = SDL_sqrtf(Across[0] * Across[0] + Across[1] * Across[1] + Across[2] * Across[2]);
    if (!(fLength > 0.0f))
        return false;
    float fWidth = pSprite->fScale * PC_PARTICLE_SIZE_SCALE / fLength;
    static const float Along[QUAD_CORNERS] = { -PARTICLE_HALF, -PARTICLE_HALF, PARTICLE_HALF, PARTICLE_HALF };
    static const float Side[QUAD_CORNERS] = { -1.0f, 1.0f, -1.0f, 1.0f };
    float Clip[QUAD_CORNERS][4];
    float fMinX = 0.0f;
    float fMinY = 0.0f;
    float fMaxX = 0.0f;
    float fMaxY = 0.0f;
    for (uint32 k = 0; k != QUAD_CORNERS; k++) {
        float Corner[3];
        for (uint32 c = 0; c != 3; c++)
            Corner[c] = CenterView[c] + DirectionView[c] * Along[k] + Across[c] * fWidth * Side[k];
        RowTransform(Clip[k], Corner, pSpace->pCameraToScreen);
        if (!(Clip[k][3] > pArrayBox->fNear))
            return false;
        float fQ = 1.0f / Clip[k][3];
        float fX = Clip[k][0] * fQ;
        float fY = Clip[k][1] * fQ;
        if (k == 0 || fX < fMinX)
            fMinX = fX;
        if (k == 0 || fY < fMinY)
            fMinY = fY;
        if (k == 0 || fX > fMaxX)
            fMaxX = fX;
        if (k == 0 || fY > fMaxY)
            fMaxY = fY;
    }
    if (fMinX > pSpace->fRight || fMinY > pSpace->fBottom || fMaxX < pSpace->fLeft || fMaxY < pSpace->fTop)
        return false;
    bool bAny = false;
    for (uint32 k = 0; k != QUAD_CORNERS; k++) {
        uint8 Color[4];
        PcWeatherColor(pArrayBox->lColor, PcWeatherFade(pArrayBox, Clip[k][3]), Color);
        bAny |= Color[3] != 0;
        float fQ = 1.0f / Clip[k][3];
        float fU = k < 2 ? pSprite->fULeft : pSprite->fURight;
        float fV = (k & 1) ? 1.0f : 0.0f;
        SetScreenVertex(&pCorners[k], Clip[k][0] * fQ, Clip[k][1] * fQ, Clip[k][2] * fQ, Clip[k][3], fU, fV, Color);
    }
    return bAny;
}

void ZOldViewSDL::DrawSpritesBoxScale(const ZSortEntry *pEntry, const SSpriteArray *pArray)
{
    const SSpriteArrayBox *pArrayBox = static_cast<const SSpriteArrayBox *>(pArray);
    const SSpriteArrayElementBoxDirection *pSprites = reinterpret_cast<const SSpriteArrayElementBoxDirection *>(pArrayBox->pSprites);
    SSpriteBatchSDL Batch;
    BeginSpriteBatch(this, pEntry, &Batch);
    SBoxSpaceSDL Space;
    BoxSpace(this, pEntry->m_pPrimInstViewEntry, &Space);
    uint8 Color[4];
    BoxColor(pArrayBox->lColor, Color);
    bool bPc = PcWeatherActive();
    uint32 lDrawn = 0;
    for (uint32 b = 0; b != pArrayBox->lNrBoxes; b++) {
        const SSpriteBox *pBox = pArrayBox->pBoxes[b];
        for (uint32 i = 0; i != pArrayBox->lNumSprites; i++) {
            SDrawVertexSDL Corners[QUAD_CORNERS];
            bool bVisible = bPc ? StreakCornersPc(&Space, pArrayBox, pBox, &pSprites[i], Corners) : StreakCorners(&Space, pArrayBox, pBox, &pSprites[i], Color, Corners);
            if (!bVisible)
                continue;
            if (!AddQuad(this, &Batch, Corners))
                return;
            lDrawn++;
        }
    }
    if (WeatherTraceEnabled())
        WeatherTrace(PC_WEATHER_RAIN, bPc, pEntry, pArrayBox, &Space, lDrawn);
}
