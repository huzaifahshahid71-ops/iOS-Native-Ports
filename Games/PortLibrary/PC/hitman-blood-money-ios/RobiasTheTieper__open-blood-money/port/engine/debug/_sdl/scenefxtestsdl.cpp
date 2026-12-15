// Test hooks for the water, static-shadow and lighting work
// (docs/development/port/pc-data.md "Water", docs/guide/enhancements.md
// "PC lighting"). Without the variables nothing here runs.
//
//   OPENBLOOD_SCENEFX_AT="x,y,z[,yaw[,pitch]]"  moves 47 there 60 frames after
//       he becomes active (repeated up to frame 90, so a collision push does not
//       move him off before the camera settles). With a yaw (and a pitch), the
//       current camera's angles (radians, as ZHM3CameraBaseFunc keeps them) are
//       set to it every frame from then on, so the view frames a surface for
//       captures.
//   OPENBLOOD_SCENEFX_TEST=shadowdata  once 10 frames after 47 becomes active,
//       logs each room's static shadow sample data: blocks, grid, and how many
//       blocks have each flag combination (renderstaticshadowsampling.h).
//   OPENBLOOD_SCENEFX_TEST=lights  once, logs every environment light: its
//       character light and character shadow bits (m_lLightCon bits 14 and 15),
//       and the colours and the word at 0x1c of its prim light record
//       (SPrimLight::lStaticShadowColor).
//   OPENBLOOD_SCENEFX_TEST=firstperson  switches the camera to first person at
//       frame 200 (47 drawing a gun at frame 150: his Hardballer, or the first
//       pistol or rifle template of the scene, so arms and gun are in view) and back at frame 300, and captures the four frames before
//       and the eight after each switch (with OPENBLOOD_CAPTURE_DIR), for the
//       spine change of ZBoneModifyBase::UpdateFirstPersonBones.
//   OPENBLOOD_SCENEFX_WALK="dx,dz,frames,every"  from frame 100 moves 47 on
//       from OPENBLOOD_SCENEFX_AT by (dx, dz) a frame for that many frames,
//       and captures every that many frames (with OPENBLOOD_CAPTURE_DIR): a
//       character walking through a projected static shadow.
//   OPENBLOOD_SCENEFX_DUMP=DIR  with shadowdata, also writes each projected
//       shadow's texture as DIR/shadowtex_ID.bmp.
//   OPENBLOOD_SCENEFX_LOG=1  logs 47's position and the camera's angles every 100 frames.
#include "engine/debug/_sdl/scenefxtestsdl.h"
#include "engine/debug/_sdl/debuggame.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/enginedata/gamedata.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/hm3itemtype.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/camera/hm3camerabase.h"
#include "engine/system/_sdl/portoverride.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/drawing/renderstaticshadowsampling.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/geomsbase/zenvironment.h"
#include "engine/drawing/_sdl/pclightingsdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/renderbase.h"
#include "engine/system/sysinterface.h"
#include <SDL3/SDL.h>

static uint32 s_lScenefxFrames;
static int32 s_lScenefxParsed = -1;
static float s_vScenefxAt[5];
// The place OPENBLOOD_SCENEFX_AT gives; the walk moves s_vScenefxAt, which goes
// back here at frame 60 of each run (a restart or another scene).
static float s_vScenefxStart[3];
static int32 s_lScenefxWalkParsed = -1;
static float s_vScenefxWalk[4];

OBM_PRIVATE_MEMBER(ScenefxCameraYaw, ZHM3CameraBaseFunc, float, m_fAngleYaw);
OBM_PRIVATE_MEMBER(ScenefxCameraPitch, ZHM3CameraBaseFunc, float, m_fAnglePitch);

// A projected shadow's texture (the record's word, PC 0x492470 binds the
// scene texture of that id): its name, size and mean colour in the log, and
// with OPENBLOOD_SCENEFX_DUMP=DIR its first level as DIR/shadowtex_ID.bmp.
static void ScenefxDumpShadowTexture(uint32 lId)
{
    static uint32 s_alDumped[64];
    static uint32 s_lNrDumped;
    for (uint32 i = 0; i != s_lNrDumped; i++) {
        if (s_alDumped[i] == lId)
            return;
    }
    if (s_lNrDumped != SDL_arraysize(s_alDumped))
        s_alDumped[s_lNrDumped++] = lId;
    ZTextureBase *pTexture = g_pRenderDll ? g_pRenderDll->GetTexture(lId) : 0;
    if (!pTexture) {
        SDL_Log("scenefx test:   shadow texture %u missing", lId);
        return;
    }
    STextureImageSDL Image;
    SDL_zero(Image);
    uint8 *pPixels = TextureDecodeImage(pTexture, &Image);
    if (!pPixels) {
        SDL_Log("scenefx test:   shadow texture %u %s not decoded", lId, pTexture->Name());
        return;
    }
    double aSum[4] = { 0.0, 0.0, 0.0, 0.0 };
    const uint32 lPixels = Image.lWidth * Image.lHeight;
    for (uint32 p = 0; p != lPixels; p++) {
        for (uint32 c = 0; c != 4; c++)
            aSum[c] += pPixels[Image.LevelOffset[0] + p * 4 + c];
    }
    SDL_Log("scenefx test:   shadow texture %u %s, %u x %u, %u levels, mean rgba %.0f %.0f %.0f %.0f", lId, pTexture->Name(), Image.lWidth, Image.lHeight,
        Image.lLevels, aSum[0] / lPixels, aSum[1] / lPixels, aSum[2] / lPixels, aSum[3] / lPixels);
    const char *pszDir = SDL_getenv("OPENBLOOD_SCENEFX_DUMP");
    if (pszDir) {
        SDL_Surface *pSurface = SDL_CreateSurfaceFrom(static_cast<int>(Image.lWidth), static_cast<int>(Image.lHeight), SDL_PIXELFORMAT_ABGR8888,
            pPixels + Image.LevelOffset[0], static_cast<int>(Image.lWidth * 4));
        if (pSurface) {
            char szPath[512];
            SDL_snprintf(szPath, sizeof(szPath), "%s/shadowtex_%u.bmp", pszDir, lId);
            SDL_SaveBMP(pSurface, szPath);
            SDL_DestroySurface(pSurface);
        }
    }
    SDL_free(pPixels);
}

// How well a projected block's grid agrees with its texture projected onto
// the block's floor: for each grid cell centre at the box's lowest height,
// the texel the record's matrix gives (shadow where above 127), counted as
// agreeing when the two say the same. The four mirrorings of the texture are
// tried as a check of the orientation the port samples it in.
static void ScenefxCompareGrid(const uint8 *pData, const ZStaticShadowSample *pSample, const uint8 *pRecord)
{
    if (pSample->m_iFlags & 6)
        return;
    const uint32 lWord = *reinterpret_cast<const uint32 *>(pRecord + STATIC_SHADOW_RECORD_WORD);
    ZTextureBase *pTexture = g_pRenderDll ? g_pRenderDll->GetTexture(lWord & STATIC_SHADOW_WORD_TEXTURE) : 0;
    STextureImageSDL Image;
    SDL_zero(Image);
    uint8 *pPixels = pTexture ? TextureDecodeImage(pTexture, &Image) : 0;
    if (!pPixels)
        return;
    const float *pM = reinterpret_cast<const float *>(pRecord);
    const uint8 *pBlockData = pData + pSample->m_iDataOffset;
    const int32 iW = pBlockData[0] | pBlockData[1] << 8, iH = pBlockData[2] | pBlockData[3] << 8;
    const float fX = SDL_ceilf(pSample->m_vMin[0] * 0.02f) * 50.0f, fZ = SDL_ceilf(pSample->m_vMin[2] * 0.02f) * 50.0f;
    uint32 aAgree[4] = { 0, 0, 0, 0 };
    uint32 aTexel[4] = { 0, 0, 0, 0 };
    uint32 aCovered[4] = { 0, 0, 0, 0 };
    uint32 lCells = 0, lSet = 0, lInside = 0;
    for (int32 z = 0; z < iH; z++) {
        for (int32 x = 0; x < iW; x++) {
            const float vP[3] = { fX + x * 50.0f, pSample->m_vMin[1], fZ + z * 50.0f };
            float vQ[4];
            for (uint32 c = 0; c != 4; c++)
                vQ[c] = vP[0] * pM[c] + vP[1] * pM[4 + c] + vP[2] * pM[8 + c] + pM[12 + c];
            if (vQ[3] <= 0.0f)
                continue;
            const float fU = vQ[0] / vQ[3], fV = vQ[1] / vQ[3];
            const int32 iOffset = iW * z + x;
            const bool bGrid = (pBlockData[4 + iOffset / 8] >> (iOffset % 8)) & 1;
            lCells++;
            lSet += bGrid;
            if (fU >= 0.0f && fU <= 1.0f && fV >= 0.0f && fV <= 1.0f)
                lInside++;
            for (uint32 k = 0; k != 4; k++) {
                float fSU = (k & 1) ? 1.0f - fU : fU, fSV = (k & 2) ? 1.0f - fV : fV;
                int32 tx = SDL_clamp(static_cast<int32>(fSU * Image.lWidth), 0, static_cast<int32>(Image.lWidth) - 1);
                int32 ty = SDL_clamp(static_cast<int32>(fSV * Image.lHeight), 0, static_cast<int32>(Image.lHeight) - 1);
                const bool bTexel = pPixels[Image.LevelOffset[0] + (ty * Image.lWidth + tx) * 4 + 1] > 127;
                aAgree[k] += bTexel == bGrid;
                aTexel[k] += bTexel;
                aCovered[k] += bTexel && bGrid;
            }
        }
    }
    // Small grids side by side with the texture as sampled (# shadow in
    // both, g grid only, t texture only).
    if (iW * iH <= 400 && SDL_getenv("OPENBLOOD_SCENEFX_GRIDART")) {
        for (int32 z = 0; z < iH; z++) {
            char szRow[128];
            int32 n = 0;
            for (int32 x = 0; x < iW && n < 120; x++) {
                const float vP[3] = { fX + x * 50.0f, pSample->m_vMin[1], fZ + z * 50.0f };
                float vQ[4];
                for (uint32 c = 0; c != 4; c++)
                    vQ[c] = vP[0] * pM[c] + vP[1] * pM[4 + c] + vP[2] * pM[8 + c] + pM[12 + c];
                const int32 tx = SDL_clamp(static_cast<int32>(vQ[0] / vQ[3] * Image.lWidth), 0, static_cast<int32>(Image.lWidth) - 1);
                const int32 ty = SDL_clamp(static_cast<int32>(vQ[1] / vQ[3] * Image.lHeight), 0, static_cast<int32>(Image.lHeight) - 1);
                const bool bTexel = pPixels[Image.LevelOffset[0] + (ty * Image.lWidth + tx) * 4 + 1] > 127;
                const int32 iOffset = iW * z + x;
                const bool bGrid = (pBlockData[4 + iOffset / 8] >> (iOffset % 8)) & 1;
                szRow[n++] = bGrid ? (bTexel ? '#' : 'g') : (bTexel ? 't' : '.');
            }
            szRow[n] = 0;
            SDL_Log("scenefx test:       %s", szRow);
        }
    }
    SDL_free(pPixels);
    SDL_Log("scenefx test:     grid against texture %u: %u cells (%u set, %u inside the texture), agree %u as sampled, %u mirrored in u, %u in v, %u in "
            "both; shadow texels on set cells %u/%u, %u/%u, %u/%u, %u/%u",
        lWord & STATIC_SHADOW_WORD_TEXTURE, lCells, lSet, lInside, aAgree[0], aAgree[1], aAgree[2], aAgree[3], aCovered[0], aTexel[0], aCovered[1],
        aTexel[1], aCovered[2], aTexel[2], aCovered[3], aTexel[3]);
}

// Flags of ZStaticShadowSample::m_iFlags as SampleStaticShadowData reads
// them (2, 4 and 6 select the constant cases, 8 a block the PS2 reads as no
// shadow) and as the PC's sampler (PC 0x472b10) reads them (8 with 0x10 a
// projected shadow texture).
static void ScenefxDumpShadowData()
{
    uint32 lRooms = 0, lRoomsWithData = 0;
    uint32 aFlags[256];
    SDL_zeroa(aFlags);
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZROOM>(pGeom))
            continue;
        ZROOM *pRoom = static_cast<ZROOM *>(pGeom);
        lRooms++;
        const ZStaticShadowSampleData *pData = static_cast<const ZStaticShadowSampleData *>(pRoom->m_StaticShadowSampleData.m_Data);
        if (!pData)
            continue;
        lRoomsWithData++;
        uint32 aRoomFlags[256];
        SDL_zeroa(aRoomFlags);
        for (uint32 i = 0; i != pData->m_lNrBlocks; i++) {
            const ZStaticShadowSample *pSample = reinterpret_cast<const ZStaticShadowSample *>(&pData->m_aBlocks[i]);
            aRoomFlags[pSample->m_iFlags]++;
            aFlags[pSample->m_iFlags]++;
            if (!(pSample->m_iFlags & 8))
                continue;
            // The PC's projected blocks (PC 0x472b10): the bit grid (none
            // with flag 4), then the projection record (StaticShadowProjectionRecord).
            const uint8 *pBlockData = reinterpret_cast<const uint8 *>(pData) + pSample->m_iDataOffset;
            uint32 lW = pBlockData[0] | pBlockData[1] << 8, lH = pBlockData[2] | pBlockData[3] << 8;
            uint32 lSet = 0;
            for (uint32 b = 0; b != lW * lH; b++)
                lSet += (pBlockData[4 + b / 8] >> (b % 8)) & 1;
            const uint8 *pRecord = StaticShadowProjectionRecord(reinterpret_cast<const uint8 *>(pData), pSample);
            if (!pRecord) {
                SDL_Log("scenefx test:   block %u flags %02x alpha %u, box (%.0f %.0f %.0f) to (%.0f %.0f %.0f), grid %u x %u (%u set), no projection",
                    i, pSample->m_iFlags, pSample->m_iAlpha, pSample->m_vMin[0], pSample->m_vMin[1], pSample->m_vMin[2], pSample->m_vMax[0],
                    pSample->m_vMax[1], pSample->m_vMax[2], lW, lH, lSet);
                continue;
            }
            const float *pM = reinterpret_cast<const float *>(pRecord);
            const uint32 lWord = *reinterpret_cast<const uint32 *>(pRecord + STATIC_SHADOW_RECORD_WORD);
            const float *pLight = reinterpret_cast<const float *>(pRecord + 0x44);
            const uint32 lColor = *reinterpret_cast<const uint32 *>(pRecord + 0x50);
            // The box centre through the matrix (row vectors): where in the
            // texture the middle of the block falls.
            float vCentre[3], vUV[4];
            for (uint32 c = 0; c != 3; c++)
                vCentre[c] = 0.5f * (pSample->m_vMin[c] + pSample->m_vMax[c]);
            for (uint32 c = 0; c != 4; c++)
                vUV[c] = vCentre[0] * pM[c] + vCentre[1] * pM[4 + c] + vCentre[2] * pM[8 + c] + pM[12 + c];
            SDL_Log("scenefx test:   block %u flags %02x alpha %u, box (%.0f %.0f %.0f) to (%.0f %.0f %.0f), grid %u x %u (%u set), PC grid test %s, "
                    "matrix %.4g %.4g %.4g %.4g / %.4g %.4g %.4g %.4g / %.4g %.4g %.4g %.4g / %.4g %.4g %.4g %.4g, word %08x, light (%.0f %.0f %.0f), "
                    "colour %08x, centre at uv (%.3f %.3f)",
                i, pSample->m_iFlags, pSample->m_iAlpha, pSample->m_vMin[0], pSample->m_vMin[1], pSample->m_vMin[2], pSample->m_vMax[0], pSample->m_vMax[1],
                pSample->m_vMax[2], lW, lH, lSet,
                (pSample->m_iFlags & 6) ? "none (whole box)"
                                        : (StaticShadowProjectionSamplesGrid(reinterpret_cast<const uint8 *>(pData), pRoom->m_StaticShadowSampleData.m_Size, pSample)
                                                  ? "grid"
                                                  : "whole box"),
                pM[0], pM[1], pM[2], pM[3], pM[4], pM[5], pM[6], pM[7], pM[8], pM[9], pM[10], pM[11], pM[12], pM[13], pM[14], pM[15], lWord, pLight[0],
                pLight[1], pLight[2], lColor, vUV[3] != 0.0f ? vUV[0] / vUV[3] : 0.0f, vUV[3] != 0.0f ? vUV[1] / vUV[3] : 0.0f);
            ScenefxDumpShadowTexture(lWord & STATIC_SHADOW_WORD_TEXTURE);
            ScenefxCompareGrid(reinterpret_cast<const uint8 *>(pData), pSample, pRecord);
        }
        char szFlags[512];
        szFlags[0] = 0;
        for (uint32 f = 0; f != 256; f++) {
            if (aRoomFlags[f])
                SDL_snprintf(szFlags + SDL_strlen(szFlags), sizeof(szFlags) - SDL_strlen(szFlags), " %02x:%u", f, aRoomFlags[f]);
        }
        SDL_Log("scenefx test: room %s, %u bytes of sample data, %u blocks, grid at %u, flags%s", pRoom->Name(), pRoom->m_StaticShadowSampleData.m_Size,
            pData->m_lNrBlocks, pData->m_lGridOffset, szFlags);
    }
    char szFlags[512];
    szFlags[0] = 0;
    for (uint32 f = 0; f != 256; f++) {
        if (aFlags[f])
            SDL_snprintf(szFlags + SDL_strlen(szFlags), sizeof(szFlags) - SDL_strlen(szFlags), " %02x:%u", f, aFlags[f]);
    }
    SDL_Log("scenefx test: %u rooms, %u with static shadow sample data, block flags%s", lRooms, lRoomsWithData, szFlags);
}

static void ScenefxDumpEnvironments()
{
    for (const ZBaseGeom *pBase = g_pEngineData->m_pRoot->m_pBaseGeom; pBase; g_pEngineData->m_pRoot->RecurGetNext(&pBase)) {
        ZGEOM *pGeom = pBase->m_pExtraGeom;
        if (!pGeom || !IsGeomType<ZENVIRONMENT>(pGeom))
            continue;
        ZENVIRONMENT *pEnvironment = static_cast<ZENVIRONMENT *>(pGeom);
        const SPrimLightEnvironment *pPrim = static_cast<const SPrimLightEnvironment *>(ResolvePrim(pBase->GetPrimHandle()));
        if (!pPrim)
            continue;
        ZENVIRONMENT *pShadow = pEnvironment->GetCharacterShadow();
        SDL_Log("scenefx test: environment %s, light con %08x (character light %u, character shadow %u), diffuse %08x back %08x x %.2f, control %04x, "
                "projector %08x, word 0x1c %08x, character shadow environment %s",
            pGeom->Name(), pEnvironment->LightCon(), (pEnvironment->LightCon() >> 14) & 1, (pEnvironment->LightCon() >> 15) & 1,
            static_cast<uint32>(pPrim->lDiffuseColor), static_cast<uint32>(pPrim->lDiffuseColorBack), static_cast<float>(pPrim->fMultiplier),
            static_cast<uint32>(pPrim->lLightControl), static_cast<uint32>(pPrim->lProjectorMap), static_cast<uint32>(pPrim->lStaticShadowColor),
            pShadow ? pShadow->Name() : "none");
    }
}

void ScenefxTestFrame()
{
    if (s_lScenefxParsed < 0) {
        const char *pszAt = SDL_getenv("OPENBLOOD_SCENEFX_AT");
        s_vScenefxAt[3] = 0.0f;
        s_vScenefxAt[4] = 0.0f;
        s_lScenefxParsed = pszAt ? SDL_sscanf(pszAt, "%f,%f,%f,%f,%f", &s_vScenefxAt[0], &s_vScenefxAt[1], &s_vScenefxAt[2], &s_vScenefxAt[3],
                                       &s_vScenefxAt[4])
                                 : 0;
        v3copy(s_vScenefxStart, s_vScenefxAt);
    }
    ZHM3GameData *pData = DebugGameData();
    ZHitman3 *pHitman = pData ? pData->GetHitman() : 0;
    if (!pHitman || !pData->GetLevelControl() || !pHitman->m_bActive) {
        s_lScenefxFrames = 0;
        return;
    }
    const uint32 lFrame = ++s_lScenefxFrames;
    const char *pszTest = SDL_getenv("OPENBLOOD_SCENEFX_TEST");
    if (lFrame == 10 && pszTest && SDL_strcmp(pszTest, "shadowdata") == 0)
        ScenefxDumpShadowData();
    if (lFrame == 10 && pszTest && SDL_strcmp(pszTest, "lights") == 0)
        ScenefxDumpEnvironments();
    if (pszTest && SDL_strcmp(pszTest, "firstperson") == 0 && pHitman->CameraControl()) {
        if (lFrame == 150) {
            ZItem *pGun = pHitman->GetItemInInventory(eHM3CustomHardballer);
            for (int32 i = 0; !pGun && i < pData->GetNumItemTemplates(); i++) {
                ZGEOM *pTemplate = pData->GetItemTemplate(i);
                if (pTemplate && pTemplate->Name() && (SDL_strcasestr(pTemplate->Name(), "hardballer") || SDL_strcasestr(pTemplate->Name(), "Gun_") || SDL_strcasestr(pTemplate->Name(), "Rifle_")))
                    pGun = pHitman->AddItemToInventory(pTemplate->Name(), true);
            }
            SDL_Log("scenefx test: gun %s", pGun ? pGun->Name() : "missing");
            if (pGun)
                pHitman->UseItem(pGun);
        }
        if (lFrame == 196 || lFrame == 296)
            g_lCaptureBurst = 12;
        if (lFrame == 200) {
            SDL_Log("scenefx test: first person on");
            pHitman->CameraControl()->PushCameraMode(ZHM3Camera::e1stPersonCamera);
        } else if (lFrame == 300) {
            SDL_Log("scenefx test: first person off");
            pHitman->CameraControl()->PopCameraMode(ZHM3Camera::eNoCamera);
        }
    }
    if (s_lScenefxWalkParsed < 0) {
        const char *pszWalk = SDL_getenv("OPENBLOOD_SCENEFX_WALK");
        s_lScenefxWalkParsed = pszWalk ? SDL_sscanf(pszWalk, "%f,%f,%f,%f", &s_vScenefxWalk[0], &s_vScenefxWalk[1], &s_vScenefxWalk[2],
                                             &s_vScenefxWalk[3])
                                       : 0;
    }
    if (s_lScenefxParsed >= 3 && s_lScenefxWalkParsed == 4 && lFrame >= 100 && lFrame < 100 + static_cast<uint32>(s_vScenefxWalk[2])) {
        s_vScenefxAt[0] += s_vScenefxWalk[0];
        s_vScenefxAt[2] += s_vScenefxWalk[1];
        DebugPlaceHitman(pHitman, s_vScenefxAt);
        const uint32 lEvery = s_vScenefxWalk[3] >= 1.0f ? static_cast<uint32>(s_vScenefxWalk[3]) : 1;
        if ((lFrame - 100) % lEvery == 0) {
            SDL_Log("scenefx test: walk frame %u, 47 at (%.0f %.0f %.0f)", lFrame, s_vScenefxAt[0], s_vScenefxAt[1], s_vScenefxAt[2]);
            g_lCaptureBurst = 1;
        }
    }
    if (s_lScenefxParsed >= 3 && lFrame >= 60 && lFrame <= 90) {
        if (lFrame == 60) {
            v3copy(s_vScenefxAt, s_vScenefxStart);
            SDL_Log("scenefx test: moving 47 to (%.0f %.0f %.0f)", s_vScenefxAt[0], s_vScenefxAt[1], s_vScenefxAt[2]);
        }
        DebugPlaceHitman(pHitman, s_vScenefxAt);
    }
    ZHM3CameraBase *pCamera = pHitman->CameraControl() ? pHitman->CameraControl()->GetCurrentCamera() : 0;
    if (s_lScenefxParsed >= 4 && lFrame >= 60 && pCamera) {
        ZHM3CameraBaseFunc *pAngles = pCamera;
        pAngles->*OBM_PRIVATE(ScenefxCameraYaw) = s_vScenefxAt[3];
        pAngles->*OBM_PRIVATE(ScenefxCameraPitch) = s_vScenefxAt[4];
    }
    if (SDL_getenv("OPENBLOOD_SCENEFX_LOG") && lFrame % 100 == 0) {
        V3 vPos;
        vreset(vPos);
        pHitman->GetRootPoint(vPos);
        SDL_Log("scenefx test: frame %u 47 at (%.0f %.0f %.0f), camera yaw %.2f pitch %.2f", lFrame, vPos[0], vPos[1], vPos[2],
            pCamera ? pCamera->GetYaw() : 0.0f, pCamera ? pCamera->GetPitch() : 0.0f);
    }
}
