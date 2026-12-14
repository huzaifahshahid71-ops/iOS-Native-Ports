// Characters' static-shadow multiplier and projected static shadows with the
// PC version's lighting (pc_lighting; docs/guide/enhancements.md "PC
// lighting", docs/development/pc-differences/platform-and-audio.md
// "ZOldDrawBase and static shadows"), kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md).
//
// ComputeStaticShadowMultiplier (PS2 0x13fb64, PC 0x473310) samples the room's
// static shadow data at a character's root and stores 1 - intensity in its
// draw entry; CalcBoneLightSources scales the environment light by it. With
// pc_lighting the port does what the PC does instead:
//
// - The sampler is the PC's (PC 0x473100, its block reader 0x472b10). It
//   reads the ordinary blocks as the PS2 does. A block with flags 8 and 0x10
//   (0x19 and 0x1d, 36 in M00 and 57 in M01; the disc has none) is a
//   projected shadow: where the block says shadow and nothing darker was
//   found before it, it hands back the projection record that follows its
//   grid, and PC 0x473030 adds it to the draw entry's four projections. Each
//   projection fades towards 1 while the character is in it and towards 0
//   when not, by twice the frame time (PC 0x472a10). The character's
//   meshes are then drawn again with each projection (staticprojectionsdl.cpp,
//   the PC's TextureProjection pass), which darkens them where the
//   projected texture is in shadow.
// - While the entry holds any projection the multiplier is 1 (PC 0x473370;
//   the PS2 source has the same test on its own count, which its sampler
//   never raises).
// - The PC eases the multiplier: each call moves it 0.15 of the way from the
//   last value to the new one (fld 0.15 at 0x4733d9), and only the first call
//   for a draw entry (byte 0xff, "not computed yet") stores the new value
//   outright. The port eases by 0.15 per 1/30 s (PS2FrameLerp), so the time
//   it takes does not depend on the frame rate.
//
// Without pc_lighting the multiplier is the PS2's.
#include "engine/drawing/renderstaticshadowsampling.h"
#include "engine/drawing/_sdl/pclightingsdl.h"
#include "engine/drawing/old/_sdl/ptrtablesdl.h"
#include "openblood/replaceable.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_sdl/frameratesdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include <SDL3/SDL.h>

// renderstaticshadowsampling.cpp (OBM_STATIC): the scene's
// StaticShadowSampleHeightLimit.
extern float g_fStaticShadowSampleHeightLimit;

enum {
    STATIC_SHADOW_FLAG_FULL = 0x2,
    STATIC_SHADOW_FLAG_CONSTANT = 0x4,
    STATIC_SHADOW_FLAG_SKIP = 0x8,
    STATIC_SHADOW_FLAG_PROJECTED = 0x10,
    STATIC_SHADOW_EASED_SLOTS = 512
};

// The PC's ease: 0.15 of the way per call (PC 0x76196c).
static const float STATIC_SHADOW_EASE = 0.15f;
static const float STATIC_SHADOW_SAMPLE_INTERVAL = 50.0f;
static const float STATIC_SHADOW_INV_SAMPLE_INTERVAL = 0.02f;
// PC 0x473030: a projection added to an entry whose multiplier was computed
// before starts at 0.001 (0x3a83126f) and fades in; on the entry's first
// computation it starts at 1.
static const float STATIC_SHADOW_FADE_START = 0.001f;
// PC 0x472a10: twice the frame time.
static const float STATIC_SHADOW_FADE_RATE = 2.0f;

bool PcLightingActive()
{
    switch (Settings().lPcLighting) {
    case PC_LIGHTING_ON:
        return true;
    case PC_LIGHTING_OFF:
        return false;
    default:
        return PcDataActive();
    }
}

static uint32 GridBytes(const uint8 *pBlockData)
{
    const int32 iW = pBlockData[0] | pBlockData[1] << 8;
    const int32 iH = pBlockData[2] | pBlockData[3] << 8;
    return static_cast<uint32>((iW * iH / 8 + 4) & ~3);
}

const uint8 *StaticShadowProjectionRecord(const uint8 *pData, const ZStaticShadowSample *pBlock)
{
    const uint8 lFlags = pBlock->m_iFlags;
    if (!(lFlags & STATIC_SHADOW_FLAG_SKIP) || !(lFlags & STATIC_SHADOW_FLAG_PROJECTED))
        return 0;
    const uint8 *pBlockData = pData + pBlock->m_iDataOffset;
    if (lFlags & (STATIC_SHADOW_FLAG_FULL | STATIC_SHADOW_FLAG_CONSTANT))
        return (lFlags & STATIC_SHADOW_FLAG_CONSTANT) ? pBlockData + 4 : 0;
    return pBlockData + 4 + GridBytes(pBlockData);
}

bool StaticShadowProjectionSamplesGrid(const uint8 *pData, uint32 lSize, const ZStaticShadowSample *pBlock)
{
    const uint8 *pWord = reinterpret_cast<const uint8 *>(pBlock) + GridBytes(pData + pBlock->m_iDataOffset) + STATIC_SHADOW_RECORD_WORD;
    if (pWord < pData || pWord + 4 > pData + lSize)
        return false;
    uint32 lWord;
    SDL_memcpy(&lWord, pWord, sizeof(lWord));
    return (lWord & (STATIC_SHADOW_WORD_WRAP_U | STATIC_SHADOW_WORD_WRAP_V)) != 0;
}

static float GridBit(const uint8 *pBits, int32 iW, int32 iH, int32 x, int32 z)
{
    if (x < 0 || x >= iW || z < 0 || z >= iH)
        return 0.0f;
    const int32 iOffset = iW * z + x;
    return (pBits[iOffset / 8] >> (iOffset % 8)) & 1 ? 1.0f : 0.0f;
}

// PC 0x472b10: one block. Returns true when the caller passes
// *ppProjection on to AddProjection (0 for an ordinary block). The
// projection out-value is the caller's, kept from block to block as the PC
// keeps it: a block that misses its box, and an ordinary block that samples 0,
// leave it alone.
static bool SampleBlock(const uint8 *pData, uint32 lSize, const ZStaticShadowSample *pBlock, const float *pfPos, float &fCol,
    const uint8 **ppProjection)
{
    if (!(pfPos[0] > pBlock->m_vMin[0] && pfPos[0] < pBlock->m_vMax[0] && pfPos[2] > pBlock->m_vMin[2] && pfPos[2] < pBlock->m_vMax[2] &&
            pBlock->m_vMin[1] - 10.0f <= pfPos[1] && pfPos[1] <= pBlock->m_vMax[1] + 10.0f &&
            pfPos[1] - pBlock->m_vMin[1] < g_fStaticShadowSampleHeightLimit))
        return false;
    const float fX = SDL_ceilf(pBlock->m_vMin[0] * STATIC_SHADOW_INV_SAMPLE_INTERVAL) * STATIC_SHADOW_SAMPLE_INTERVAL;
    const float fZ = SDL_ceilf(pBlock->m_vMin[2] * STATIC_SHADOW_INV_SAMPLE_INTERVAL) * STATIC_SHADOW_SAMPLE_INTERVAL;
    const int32 x = static_cast<int32>(SDL_floorf((pfPos[0] - fX) * STATIC_SHADOW_INV_SAMPLE_INTERVAL));
    const int32 z = static_cast<int32>(SDL_floorf((pfPos[2] - fZ) * STATIC_SHADOW_INV_SAMPLE_INTERVAL));
    const uint8 lFlags = pBlock->m_iFlags;
    const float fMaxAlpha = pBlock->m_iAlpha / 255.0f;
    const uint8 *pBlockData = pData + pBlock->m_iDataOffset;
    const int32 iW = pBlockData[0] | pBlockData[1] << 8;
    const int32 iH = pBlockData[2] | pBlockData[3] << 8;
    const uint8 *pBits = pBlockData + 4;
    const float fdX = (pfPos[0] - (fX + x * STATIC_SHADOW_SAMPLE_INTERVAL)) * STATIC_SHADOW_INV_SAMPLE_INTERVAL;
    const float fdZ = (pfPos[2] - (fZ + z * STATIC_SHADOW_SAMPLE_INTERVAL)) * STATIC_SHADOW_INV_SAMPLE_INTERVAL;
    const float fTop = (1.0f - fdX) * GridBit(pBits, iW, iH, x, z) + fdX * GridBit(pBits, iW, iH, x + 1, z);
    const float fBottom = (1.0f - fdX) * GridBit(pBits, iW, iH, x, z + 1) + fdX * GridBit(pBits, iW, iH, x + 1, z + 1);
    const float fGrid = (1.0f - fdZ) * fTop + fdZ * fBottom;
    float fShadow = 0.0f;
    if (lFlags & STATIC_SHADOW_FLAG_SKIP) {
        // No shadow; a projected block hands back its record where it is in
        // shadow (flag 4: everywhere in its box) and nothing was found yet.
        *ppProjection = 0;
        if (lFlags & STATIC_SHADOW_FLAG_PROJECTED) {
            const uint8 *pRecord = StaticShadowProjectionRecord(pData, pBlock);
            bool bHit = false;
            if (!(lFlags & (STATIC_SHADOW_FLAG_FULL | STATIC_SHADOW_FLAG_CONSTANT)))
                bHit = (StaticShadowProjectionSamplesGrid(pData, lSize, pBlock) ? fGrid : 1.0f) > 0.0f;
            else
                bHit = (lFlags & STATIC_SHADOW_FLAG_CONSTANT) != 0;
            if (bHit && fCol == 0.0f && pRecord && pRecord + STATIC_SHADOW_RECORD_SIZE <= pData + lSize)
                *ppProjection = pRecord;
        }
    } else if (!(lFlags & (STATIC_SHADOW_FLAG_FULL | STATIC_SHADOW_FLAG_CONSTANT))) {
        fShadow = fGrid;
        if (fShadow > 0.0f)
            *ppProjection = 0;
    } else if (lFlags & STATIC_SHADOW_FLAG_FULL) {
        // Flags 2 and 4: the PC takes the alpha byte itself (the PS2 leaves
        // the value unset); with the alpha factor it clamps to 1.
        if (lFlags & STATIC_SHADOW_FLAG_CONSTANT) {
            fShadow = static_cast<float>(pBlock->m_iAlpha);
            if (fShadow > 0.0f)
                *ppProjection = 0;
        }
    } else {
        fShadow = 1.0f;
        *ppProjection = 0;
    }
    fShadow *= fMaxAlpha;
    if (fShadow <= fCol && !*ppProjection)
        return false;
    fCol = fShadow > 1.0f ? 1.0f : fShadow;
    return true;
}

// The state the PC keeps in each draw entry: the eased multiplier (byte
// +0x2f) and the projections (+0x04 to +0x24). An entry not seen in the last
// frames (new, or reused for another geom) starts again, as the PC's 0xff
// does.
// The PC keeps a pointer to each record; the port keeps the record's address
// only to tell projections apart, and a copy to draw with, so that an entry
// that outlives its scene never reads the scene's freed data.
struct SEasedShadowSDL {
    const ZGeomDrawEntry *pEntry;
    const ZBaseGeom *pBaseGeom;
    uint32 lFrame;
    float fValue;
    float fSampled;
    uint32 lNrProjections;
    const uint8 *apProjections[STATIC_SHADOW_MAX_PROJECTIONS];
    float afFade[STATIC_SHADOW_MAX_PROJECTIONS];
    float aaRecords[STATIC_SHADOW_MAX_PROJECTIONS][STATIC_SHADOW_RECORD_SIZE / 4];
};

static SEasedShadowSDL s_aEased[STATIC_SHADOW_EASED_SLOTS];

static uint32 CurrentFrame()
{
    return g_pSysInterface ? g_pSysInterface->m_lFrameCount : 0;
}

static SEasedShadowSDL *FindSlot(const ZGeomDrawEntry *pEntry, bool bCreate, bool *pbNew)
{
    const uint32 lFrame = CurrentFrame();
    const uint32 lHash = PtrHashSDL(pEntry);
    SEasedShadowSDL *pFree = 0;
    *pbNew = false;
    for (uint32 i = 0; i != 16; i++) {
        SEasedShadowSDL *pSlot = &s_aEased[(lHash + i) % STATIC_SHADOW_EASED_SLOTS];
        const bool bStale = !pSlot->pEntry || lFrame - pSlot->lFrame > 2;
        if (pSlot->pEntry == pEntry && !bStale && pSlot->pBaseGeom == pEntry->m_pBaseGeom)
            return pSlot;
        if (bStale && !pFree)
            pFree = pSlot;
    }
    if (!bCreate)
        return 0;
    if (!pFree)
        pFree = &s_aEased[lHash % STATIC_SHADOW_EASED_SLOTS];
    SDL_zerop(pFree);
    pFree->pEntry = pEntry;
    pFree->pBaseGeom = pEntry->m_pBaseGeom;
    pFree->lFrame = lFrame - 1;
    *pbNew = true;
    return pFree;
}

// PC 0x472a10, except that a fade at its target stays there: the PC adds the
// step when the fade equals the target, so a faded-out projection would
// alternate between 0 and twice the frame time.
static void FadeProjection(SEasedShadowSDL *pSlot, uint32 i, float fTarget)
{
    const float fStep = STATIC_SHADOW_FADE_RATE * (g_pSysInterface ? g_pSysInterface->DeltaFrameTime : 0.0f);
    float fFade = pSlot->afFade[i];
    if (fFade == fTarget)
        return;
    fFade = fFade < fTarget ? fFade + fStep : fFade - fStep;
    pSlot->afFade[i] = SDL_clamp(fFade, 0.0f, 1.0f);
}

// PC 0x473030.
static void AddProjection(SEasedShadowSDL *pSlot, const uint8 *pRecord, bool bFirst, uint32 *pSeen)
{
    if (!pRecord)
        return;
    for (uint32 i = 0; i != pSlot->lNrProjections; i++) {
        if (pSlot->apProjections[i] == pRecord) {
            FadeProjection(pSlot, i, 1.0f);
            *pSeen |= 1u << i;
            return;
        }
    }
    if (pSlot->lNrProjections == STATIC_SHADOW_MAX_PROJECTIONS)
        return;
    const uint32 i = pSlot->lNrProjections++;
    pSlot->apProjections[i] = pRecord;
    SDL_memcpy(pSlot->aaRecords[i], pRecord, STATIC_SHADOW_RECORD_SIZE);
    pSlot->afFade[i] = bFirst ? 1.0f : STATIC_SHADOW_FADE_START;
    *pSeen |= 1u << i;
}

// PC 0x473100: the room's blocks at the position, through its grid when it
// has one, as GetStaticShadowSampleIntensity finds them.
static float SampleRoom(SEasedShadowSDL *pSlot, ZROOM *pRoom, const float *pfPos, bool bFirst)
{
    const ZStaticShadowSampleData *pData = pRoom ? static_cast<const ZStaticShadowSampleData *>(pRoom->m_StaticShadowSampleData.m_Data) : 0;
    if (!pData)
        return 0.0f;
    const uint8 *pBase = reinterpret_cast<const uint8 *>(pData);
    const uint32 lSize = pRoom->m_StaticShadowSampleData.m_Size;
    float fCol = 0.0f;
    const uint8 *pProjection = 0;
    uint32 lSeen = 0;
    if (!pData->m_lGridOffset) {
        for (uint32 i = 0; i != pData->m_lNrBlocks; i++) {
            if (SampleBlock(pBase, lSize, reinterpret_cast<const ZStaticShadowSample *>(&pData->m_aBlocks[i]), pfPos, fCol, &pProjection))
                AddProjection(pSlot, pProjection, bFirst, &lSeen);
        }
    } else {
        const ZStaticShadowSampleBlock *pGrid = reinterpret_cast<const ZStaticShadowSampleBlock *>(pBase + pData->m_lGridOffset);
        if (pGrid->m_vMin[0] < pfPos[0] && pfPos[0] < pGrid->m_vMax[0] && pfPos[2] > pGrid->m_vMin[2] && pfPos[2] < pGrid->m_vMax[2] &&
            pGrid->m_vMin[1] - 10.0f <= pfPos[1] && pfPos[1] <= pGrid->m_vMax[1] + 10.0f) {
            const int32 iGridX = static_cast<int32>((pfPos[0] - pGrid->m_vMin[0]) / (pGrid->m_vMax[0] - pGrid->m_vMin[0]) * pGrid->m_iGridSizeX);
            const int32 iGridZ = static_cast<int32>((pfPos[2] - pGrid->m_vMin[2]) / (pGrid->m_vMax[2] - pGrid->m_vMin[2]) * pGrid->m_iGridSizeZ);
            const uint8 *pGridBegin = reinterpret_cast<const uint8 *>(pGrid->m_aGridCellOffsets);
            const uint16 iCellOffset = reinterpret_cast<const uint16 *>(pGridBegin)[iGridZ * pGrid->m_iGridSizeX + iGridX];
            if (iCellOffset) {
                for (const uint8 *pIndex = pGridBegin + iCellOffset; *pIndex != 0xff; pIndex++) {
                    if (SampleBlock(pBase, lSize, reinterpret_cast<const ZStaticShadowSample *>(&pData->m_aBlocks[*pIndex]), pfPos, fCol, &pProjection))
                        AddProjection(pSlot, pProjection, bFirst, &lSeen);
                }
            }
        }
    }
    for (uint32 i = 0; i != pSlot->lNrProjections; i++) {
        if (!(lSeen & (1u << i)))
            FadeProjection(pSlot, i, 0.0f);
    }
    return fCol;
}

uint32 StaticShadowProjections(const ZGeomDrawEntry *pEntry, SStaticShadowProjectionSDL *pOut)
{
    bool bNew;
    const SEasedShadowSDL *pSlot = pEntry ? FindSlot(pEntry, false, &bNew) : 0;
    if (!pSlot || !PcLightingActive())
        return 0;
    for (uint32 i = 0; i != pSlot->lNrProjections; i++) {
        const uint8 *pRecord = reinterpret_cast<const uint8 *>(pSlot->aaRecords[i]);
        pOut[i].pMatrix = reinterpret_cast<const float *>(pRecord);
        SDL_memcpy(&pOut[i].lWord, pRecord + STATIC_SHADOW_RECORD_WORD, sizeof(uint32));
        pOut[i].pLight = reinterpret_cast<const float *>(pRecord + STATIC_SHADOW_RECORD_LIGHT);
        SDL_memcpy(&pOut[i].lColor, pRecord + STATIC_SHADOW_RECORD_COLOR, sizeof(uint32));
        pOut[i].fFade = pSlot->afFade[i];
    }
    return pSlot->lNrProjections;
}

// Port copy of 0x0013fb64: ComputeStaticShadowMultiplier (196 bytes) (src/engine/drawing/renderstaticshadowsampling.cpp)
void ComputeStaticShadowMultiplier(ZGeomDrawEntry *pRenderEntryBones, uint32 &lMaxProjections)
{
    // Port: with PC lighting, the PC's sampler, projections and ease.
    const bool bPcLighting = PcLightingActive();
    ZBaseGeom *pDynamic = pRenderEntryBones->m_pBaseGeom->GetDynamicParent();
    float fMultiplier = 1.0f;
    float fRaw = 1.0f;
    if (bPcLighting) {
        bool bNew;
        SEasedShadowSDL *pSlot = FindSlot(pRenderEntryBones, true, &bNew);
        if (pSlot->lFrame != CurrentFrame()) {
            // Once a frame, however many views draw the entry.
            pSlot->lFrame = CurrentFrame();
            float fTarget = 1.0f;
            if (pDynamic) {
                ZBaseGeomRoomList *pRoomList = pDynamic->GetRoomListPtr();
                ZROOM *pRoom = pRoomList && pRoomList->m_cNrRooms ? pRoomList->GetRoom(0) : g_pEngineData->m_pRoot;
                const float fI = SampleRoom(pSlot, pRoom, pRenderEntryBones->m_RootMatrix.p0, bNew);
                fTarget = pSlot->lNrProjections ? 1.0f : 1.0f - fI;
                pSlot->fSampled = 1.0f - fI;
            }
            pSlot->fValue = bNew ? fTarget : pSlot->fValue + (fTarget - pSlot->fValue) * PS2FrameLerp(STATIC_SHADOW_EASE);
        }
        fMultiplier = pSlot->fValue;
        fRaw = pSlot->fSampled;
    } else if (pDynamic) {
        const ZMatrix &ObjectMatrix = pRenderEntryBones->m_RootMatrix;
        ZBaseGeomRoomList *pRoomList = pDynamic->GetRoomListPtr();
        ZROOM *pRoom = pRoomList && pRoomList->m_cNrRooms ? pRoomList->GetRoom(0) : g_pEngineData->m_pRoot;
        uint32 lNumProj = 0;
        float fI = GetStaticShadowSampleIntensity(&lNumProj, pRoom, ObjectMatrix.p0);
        fRaw = 1.0f - fI;
        float fShadow = 1.0f - fI;
        if (lNumProj) {
            fShadow = 1.0f;
        }
        fMultiplier = fShadow;
    }
    // lMaxProjections: the PC raises it to the entry's count for its
    // projection passes (PC 0x47337a); the PS2's caller never reads it, and
    // the port's pass takes each entry's own count, so it is left alone.
    (void)lMaxProjections;
    pRenderEntryBones->m_MulColor = fMultiplier * 255.0f;
    // OPENBLOOD_TRACE_STATIC_SHADOW=NAME logs every 30 frames (or every
    // OPENBLOOD_TRACE_STATIC_SHADOW_EVERY) the multiplier and projections of
    // the characters whose bone geom's name holds NAME (they are all
    // "Ground", the root bone, so Ground logs every character).
    static int32 s_lTraceEvery = -1;
    if (s_lTraceEvery < 0) {
        const char *pszEvery = SDL_getenv("OPENBLOOD_TRACE_STATIC_SHADOW_EVERY");
        s_lTraceEvery = pszEvery && SDL_atoi(pszEvery) > 0 ? SDL_atoi(pszEvery) : 30;
    }
    static const char *const s_pszTraceName = SDL_getenv("OPENBLOOD_TRACE_STATIC_SHADOW");
    if (s_pszTraceName && g_pSysInterface && g_pSysInterface->m_lFrameCount % s_lTraceEvery == 0 && pDynamic) {
        const char *pszName = pRenderEntryBones->m_pBaseGeom->Name();
        if (pszName && SDL_strcasestr(pszName, s_pszTraceName)) {
            char szProjections[160];
            szProjections[0] = 0;
            SStaticShadowProjectionSDL aProjections[STATIC_SHADOW_MAX_PROJECTIONS];
            const uint32 lCount = StaticShadowProjections(pRenderEntryBones, aProjections);
            for (uint32 i = 0; i != lCount; i++)
                SDL_snprintf(szProjections + SDL_strlen(szProjections), sizeof(szProjections) - SDL_strlen(szProjections), " [texture %u fade %.3f]",
                    aProjections[i].lWord & STATIC_SHADOW_WORD_TEXTURE, aProjections[i].fFade);
            SDL_Log("static shadow: %s (entry %p) at %.0f %.0f %.0f, sampled %.3f, multiplier %.3f (byte %u)%s, %u projections%s", pszName,
                static_cast<const void *>(pRenderEntryBones), pRenderEntryBones->m_RootMatrix.p0[0], pRenderEntryBones->m_RootMatrix.p0[1],
                pRenderEntryBones->m_RootMatrix.p0[2], fRaw, fMultiplier, pRenderEntryBones->m_MulColor, bPcLighting ? ", PC lighting" : "", lCount,
                szProjections);
        }
    }
}
