// Item silhouettes (itemsilhouettesdl.h). The held item's shown parts are
// decoded on the CPU (PrimDecode), laid side on in the item's own frame, and
// rasterised white with 4 x 4 samples a pixel into a texture the HUD draws.

#include "hitman3/gui/_sdl/itemsilhouettesdl.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/fysix/_sdl/physicsportsdl.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsextend/zitem.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/mods/_sdl/modglb.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

enum {
    SILHOUETTE_MAX_ENTRIES = 48,
    SILHOUETTE_SAMPLES = 4,
    SILHOUETTE_MAX_SIZE = 768,
    SILHOUETTE_MAX_TRIANGLES = 65536,
    // Frames to wait before trying again an item that showed no parts.
    SILHOUETTE_RETRY_FRAMES = 30
};

struct SSilhouetteEntrySDL {
    char szTemplate[96];
    // The silhouette's triangles side on, three u, v pairs each, in the
    // item's units with v growing downwards.
    float *pTriangles;
    uint32 lNrTriangles;
    float vMin[2];
    float vMax[2];
    int32 lRetry;
    SItemSilhouetteSDL Image;
};

static SSilhouetteEntrySDL s_aEntries[SILHOUETTE_MAX_ENTRIES];
static uint32 s_lNrEntries;
// Set when a level ends: the next may give the same items other parts.
static bool s_bForget;

static SSilhouetteEntrySDL *FindEntry(const char *pszTemplate, bool bCreate)
{
    for (uint32 i = 0; i != s_lNrEntries; i++) {
        if (!SDL_strcmp(s_aEntries[i].szTemplate, pszTemplate))
            return &s_aEntries[i];
    }
    if (!bCreate || s_lNrEntries == SILHOUETTE_MAX_ENTRIES)
        return 0;
    SSilhouetteEntrySDL *pEntry = &s_aEntries[s_lNrEntries++];
    SDL_zerop(pEntry);
    SDL_strlcpy(pEntry->szTemplate, pszTemplate, sizeof(pEntry->szTemplate));
    return pEntry;
}

// A marker geom's position in its template's frame, which the item's parts
// share.
static void TemplatePoint(ZItemTemplate *pTemplate, ZGEOM *pMarker, float *pvOut)
{
    vsetzero(pvOut);
    pMarker->m_pBaseGeom->GetRootPoint(pvOut);
    pTemplate->m_pBaseGeom->GetLocalPoint(pvOut);
}

struct STriangleList {
    float *pPoints;
    uint32 lCount;
    uint32 lCapacity;
};

static bool AddTriangle(STriangleList *pList, const float *a, const float *b, const float *c)
{
    if (pList->lCount == SILHOUETTE_MAX_TRIANGLES)
        return false;
    if (pList->lCount == pList->lCapacity) {
        const uint32 lCapacity = pList->lCapacity ? pList->lCapacity * 2 : 1024;
        float *pPoints = static_cast<float *>(SDL_realloc(pList->pPoints, lCapacity * 9 * sizeof(float)));
        if (!pPoints)
            return false;
        pList->pPoints = pPoints;
        pList->lCapacity = lCapacity;
    }
    float *pOut = pList->pPoints + pList->lCount * 9;
    SDL_memcpy(pOut, a, 3 * sizeof(float));
    SDL_memcpy(pOut + 3, b, 3 * sizeof(float));
    SDL_memcpy(pOut + 6, c, 3 * sizeof(float));
    pList->lCount++;
    return true;
}

// A point of pPart's mesh in the frame of pRoot, the item: through the
// part's own transform and each of its parents' below the item (each matrix
// z row first).
static void ToItemFrame(float *pOut, const float *pPoint, const ZBaseGeom *pPart, const ZBaseGeom *pRoot)
{
    float v[3] = { pPoint[0], pPoint[1], pPoint[2] };
    for (const ZBaseGeom *pGeom = pPart; pGeom && pGeom != pRoot; pGeom = pGeom->m_pParent) {
        float t[3];
        vmmul(t, v, pGeom->m_mMat);
        vadd(t, pGeom->m_vPos);
        v[0] = t[0];
        v[1] = t[1];
        v[2] = t[2];
    }
    pOut[0] = v[0];
    pOut[1] = v[1];
    pOut[2] = v[2];
}

struct SPartTriangles {
    STriangleList *pList;
    const ZBaseGeom *pPart;
    const ZBaseGeom *pRoot;
};

static void AddSubMesh(const SPrimDecodeMesh &Mesh, const SPrimDecodeSubMesh &Sub, void *pContext)
{
    const SPartTriangles *pPart = static_cast<const SPartTriangles *>(pContext);
    for (uint32 i = 0; i + 2 < Sub.lNrIndices; i += 3) {
        float aCorners[3][3];
        bool bValid = true;
        for (uint32 k = 0; k != 3; k++) {
            const uint32 lVertex = Sub.lFirstVertex + Mesh.pIndices[Sub.lFirstIndex + i + k];
            if (lVertex >= Mesh.Used.lNrVertices) {
                bValid = false;
                break;
            }
            ToItemFrame(aCorners[k], Mesh.pVertices[lVertex].vPosition, pPart->pPart, pPart->pRoot);
        }
        if (bValid && !AddTriangle(pPart->pList, aCorners[0], aCorners[1], aCorners[2]))
            break;
    }
}

// The triangles of one part in the frame of pRoot, the item, with the
// sub-meshes the game would draw as solid (PortVisitSolidSubMeshes).
static void AddPart(STriangleList *pList, const ZBaseGeom *pPart, const ZBaseGeom *pRoot)
{
    SPartTriangles Part;
    Part.pList = pList;
    Part.pPart = pPart;
    Part.pRoot = pRoot;
    PortVisitSolidSubMeshes(pPart, AddSubMesh, &Part);
}

static float Dot(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static float Edge(float ax, float ay, float bx, float by, float px, float py)
{
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

// The triangles side on, u along vAcross and v down vUp, and their extent.
static void Project(const STriangleList *pList, const float *vAcross, const float *vUp, float *pOut, float *vMin, float *vMax)
{
    vMin[0] = vMin[1] = 1e30f;
    vMax[0] = vMax[1] = -1e30f;
    for (uint32 i = 0; i != pList->lCount * 3; i++) {
        const float *p = pList->pPoints + i * 3;
        const float u = Dot(p, vAcross), v = -Dot(p, vUp);
        pOut[i * 2] = u;
        pOut[i * 2 + 1] = v;
        vMin[0] = SDL_min(vMin[0], u);
        vMin[1] = SDL_min(vMin[1], v);
        vMax[0] = SDL_max(vMax[0], u);
        vMax[1] = SDL_max(vMax[1], v);
    }
}

// Marks the samples of an lSampleW by lSampleH grid that the triangles
// cover, fitted centred inside a margin of lMargin samples. Returns how many
// samples are covered.
static uint32 Cover(const float *pTriangles, uint32 lNrTriangles, const float *vMin, const float *vMax, uint8 *pCoverage, int32 lSampleW,
    int32 lSampleH, int32 lMargin)
{
    const float fSpanU = vMax[0] - vMin[0], fSpanV = vMax[1] - vMin[1];
    if (fSpanU <= 0.0f || fSpanV <= 0.0f)
        return 0;
    const float fScale = SDL_min((lSampleW - 2 * lMargin) / fSpanU, (lSampleH - 2 * lMargin) / fSpanV);
    const float fOffU = (lSampleW - fSpanU * fScale) * 0.5f, fOffV = (lSampleH - fSpanV * fScale) * 0.5f;
    for (uint32 t = 0; t != lNrTriangles; t++) {
        const float *pT = pTriangles + t * 6;
        float x[3], y[3];
        for (uint32 k = 0; k != 3; k++) {
            x[k] = (pT[k * 2] - vMin[0]) * fScale + fOffU;
            y[k] = (pT[k * 2 + 1] - vMin[1]) * fScale + fOffV;
        }
        const float fArea = Edge(x[0], y[0], x[1], y[1], x[2], y[2]);
        if (fArea == 0.0f)
            continue;
        const float fSign = fArea > 0.0f ? 1.0f : -1.0f;
        const int32 x0 = SDL_max(0, static_cast<int32>(SDL_floorf(SDL_min(x[0], SDL_min(x[1], x[2])))));
        const int32 x1 = SDL_min(lSampleW - 1, static_cast<int32>(SDL_ceilf(SDL_max(x[0], SDL_max(x[1], x[2])))));
        const int32 y0 = SDL_max(0, static_cast<int32>(SDL_floorf(SDL_min(y[0], SDL_min(y[1], y[2])))));
        const int32 y1 = SDL_min(lSampleH - 1, static_cast<int32>(SDL_ceilf(SDL_max(y[0], SDL_max(y[1], y[2])))));
        for (int32 sy = y0; sy <= y1; sy++) {
            const float py = sy + 0.5f;
            uint8 *pRow = pCoverage + static_cast<size_t>(sy) * lSampleW;
            for (int32 sx = x0; sx <= x1; sx++) {
                const float px = sx + 0.5f;
                if (Edge(x[0], y[0], x[1], y[1], px, py) * fSign >= 0.0f && Edge(x[1], y[1], x[2], y[2], px, py) * fSign >= 0.0f &&
                    Edge(x[2], y[2], x[0], y[0], px, py) * fSign >= 0.0f)
                    pRow[sx] = 1;
            }
        }
    }
    uint32 lCovered = 0;
    for (size_t i = 0; i != static_cast<size_t>(lSampleW) * lSampleH; i++)
        lCovered += pCoverage[i];
    return lCovered;
}

// Of the two views with the longest extent across, the one whose picture
// fills a box of fAspect (height over width) the more: a knife's flat side,
// the wire's two handles apart rather than one behind the other.
static uint32 FullestUp(const STriangleList *pList, uint32 lAcross, uint32 lUpA, uint32 lUpB, float fAspect)
{
    const int32 lTestW = 96, lTestH = SDL_clamp(static_cast<int32>(96.0f * fAspect + 0.5f), 8, 384);
    uint8 *pTest = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lTestW) * lTestH));
    float *pUV = static_cast<float *>(SDL_malloc(pList->lCount * 6 * sizeof(float)));
    uint32 lUp = lUpA, lBest = 0;
    if (pTest && pUV) {
        const uint32 aCandidates[2] = { lUpA, lUpB };
        for (uint32 c = 0; c != 2; c++) {
            float vAcross[3] = { 0.0f, 0.0f, 0.0f }, vUp[3] = { 0.0f, 0.0f, 0.0f }, vMin[2], vMax[2];
            vAcross[lAcross] = 1.0f;
            vUp[aCandidates[c]] = 1.0f;
            Project(pList, vAcross, vUp, pUV, vMin, vMax);
            SDL_memset(pTest, 0, static_cast<size_t>(lTestW) * lTestH);
            const uint32 lCovered = Cover(pUV, pList->lCount, vMin, vMax, pTest, lTestW, lTestH, 0);
            if (lCovered > lBest) {
                lBest = lCovered;
                lUp = aCandidates[c];
            }
        }
    }
    SDL_free(pTest);
    SDL_free(pUV);
    return lUp;
}

// Whether the item's end along +vAcross is the thinner one, measured as its
// depth along lDepth slice by slice: a blade rather than its handle, a needle
// rather than its plunger.
static bool ThinnerAhead(const STriangleList *pList, const float *vAcross, uint32 lDepth)
{
    enum { SLICES = 24 };
    float aLow[SLICES], aHigh[SLICES];
    for (uint32 i = 0; i != SLICES; i++) {
        aLow[i] = 1e30f;
        aHigh[i] = -1e30f;
    }
    float fMin = 1e30f, fMax = -1e30f;
    for (uint32 i = 0; i != pList->lCount * 3; i++) {
        const float u = Dot(pList->pPoints + i * 3, vAcross);
        fMin = SDL_min(fMin, u);
        fMax = SDL_max(fMax, u);
    }
    if (fMax <= fMin)
        return false;
    for (uint32 i = 0; i != pList->lCount * 3; i++) {
        const float *p = pList->pPoints + i * 3;
        const int32 lSlice = SDL_clamp(static_cast<int32>((Dot(p, vAcross) - fMin) / (fMax - fMin) * SLICES), 0, SLICES - 1);
        aLow[lSlice] = SDL_min(aLow[lSlice], p[lDepth]);
        aHigh[lSlice] = SDL_max(aHigh[lSlice], p[lDepth]);
    }
    float fBehind = 0.0f, fAhead = 0.0f;
    for (uint32 i = 0; i != SLICES; i++) {
        if (aHigh[i] >= aLow[i])
            (i < SLICES / 2 ? fBehind : fAhead) += aHigh[i] - aLow[i];
    }
    return fAhead < fBehind;
}

// Whether the far end along +vAcross narrows to a tip below the middle of
// that half's height: a blade with its back down. A blunt end (a case, a
// tank) is no tip, and leaves the item as modelled.
static bool TipBelow(const STriangleList *pList, const float *vAcross, const float *vUp)
{
    float fMinU = 1e30f, fMaxU = -1e30f, fMinV = 1e30f, fMaxV = -1e30f;
    for (uint32 i = 0; i != pList->lCount * 3; i++) {
        const float *p = pList->pPoints + i * 3;
        const float u = Dot(p, vAcross), v = Dot(p, vUp);
        fMinU = SDL_min(fMinU, u);
        fMaxU = SDL_max(fMaxU, u);
        fMinV = SDL_min(fMinV, v);
        fMaxV = SDL_max(fMaxV, v);
    }
    const float fHalf = (fMinU + fMaxU) * 0.5f, fEnd = fMaxU - (fMaxU - fMinU) * 0.03f;
    float fLow = 1e30f, fHigh = -1e30f, fTipLow = 1e30f, fTipHigh = -1e30f;
    for (uint32 i = 0; i != pList->lCount * 3; i++) {
        const float *p = pList->pPoints + i * 3;
        const float u = Dot(p, vAcross), v = Dot(p, vUp);
        if (u > fHalf) {
            fLow = SDL_min(fLow, v);
            fHigh = SDL_max(fHigh, v);
        }
        if (u >= fEnd) {
            fTipLow = SDL_min(fTipLow, v);
            fTipHigh = SDL_max(fTipHigh, v);
        }
    }
    const float fSpan = fMaxV - fMinV;
    if (fHigh < fLow || fTipHigh < fTipLow || fTipHigh - fTipLow > fSpan * 0.25f)
        return false;
    return (fTipLow + fTipHigh) * 0.5f < (fLow + fHigh) * 0.5f - fSpan * 0.05f;
}

// The held item's shown parts, side on, its longest extent across the
// picture. A gun shows its side with the muzzle to the right and the barrel
// above the hand; anything else the side that best fills a box of fAspect,
// the hand or its thicker end to the left and a tip upwards.
static bool Extract(ZItem *pItem, SSilhouetteEntrySDL *pEntry, float fAspect)
{
    STriangleList List;
    SDL_zero(List);
    for (const ZBaseGeom *pPart = pItem->m_pBaseGeom; pPart; pItem->RecurGetNext(&pPart)) {
        if (IsGeomType<ZGROUP>(pPart) || !pPart->GetPrimHandle() || !pPart->DrawId())
            continue;
        if (pPart->Control() & (BASEGEOM_NoDraw | BASEGEOM_Hidden | BASEGEOM_Inactive))
            continue;
        AddPart(&List, pPart, pItem->m_pBaseGeom);
    }
    if (!List.lCount) {
        SDL_free(List.pPoints);
        return false;
    }
    float vMin[3] = { 1e30f, 1e30f, 1e30f };
    float vMax[3] = { -1e30f, -1e30f, -1e30f };
    for (uint32 i = 0; i != List.lCount * 3; i++) {
        const float *p = List.pPoints + i * 3;
        for (uint32 k = 0; k != 3; k++) {
            vMin[k] = SDL_min(vMin[k], p[k]);
            vMax[k] = SDL_max(vMax[k], p[k]);
        }
    }
    // The item's own axes, longest first.
    uint32 aOrder[3] = { 0, 1, 2 };
    for (uint32 i = 0; i != 2; i++) {
        for (uint32 j = i + 1; j != 3; j++) {
            if (vMax[aOrder[j]] - vMin[aOrder[j]] > vMax[aOrder[i]] - vMin[aOrder[i]]) {
                const uint32 t = aOrder[i];
                aOrder[i] = aOrder[j];
                aOrder[j] = t;
            }
        }
    }
    float vCentre[3];
    for (uint32 k = 0; k != 3; k++)
        vCentre[k] = (vMin[k] + vMax[k]) * 0.5f;
    ZItemTemplate *pTemplate = pItem->GetItemTemplate();
    // A gun is drawn as one even without a muzzle to place: its model runs
    // along its longest extent, the next longest upright.
    const bool bGun = IsGeomType<ZItemWeapon>(pItem) && static_cast<ZItemWeapon *>(pItem)->GetWeaponTemplate() &&
        static_cast<ZItemWeapon *>(pItem)->GetWeaponTemplate()->CanFireProjectiles();
    bool bMuzzle = false, bHand = false;
    float vMuzzle[3], vHand[3];
    if (pTemplate) {
        ZGEOM *pHand = pTemplate->GetMainPos();
        if (pHand && pHand != pTemplate) {
            TemplatePoint(pTemplate, pHand, vHand);
            bHand = true;
        }
        if (IsGeomType<ZItemTemplateWeapon>(pTemplate)) {
            ZGEOM *pAlign = static_cast<ZItemTemplateWeapon *>(pTemplate)->GetProjectileAlign();
            if (pAlign && pAlign != pTemplate) {
                TemplatePoint(pTemplate, pAlign, vMuzzle);
                bMuzzle = true;
            }
        }
    }
    const uint32 lUp = bGun || bMuzzle ? aOrder[1] : FullestUp(&List, aOrder[0], aOrder[1], aOrder[2], fAspect);
    float vAcross[3] = { 0.0f, 0.0f, 0.0f };
    float vUp[3] = { 0.0f, 0.0f, 0.0f };
    vAcross[aOrder[0]] = 1.0f;
    vUp[lUp] = 1.0f;
    float vFromCentre[3];
    if (bMuzzle) {
        vsub(vFromCentre, vMuzzle, vCentre);
        if (Dot(vFromCentre, vAcross) < 0.0f)
            vneg(vAcross);
        if (bHand) {
            float vRise[3];
            vsub(vRise, vMuzzle, vHand);
            if (Dot(vRise, vUp) < 0.0f)
                vneg(vUp);
        }
    } else if (!bGun) {
        if (bHand) {
            vsub(vFromCentre, vHand, vCentre);
            if (Dot(vFromCentre, vAcross) > 0.0f)
                vneg(vAcross);
        } else if (!ThinnerAhead(&List, vAcross, 3 - aOrder[0] - lUp)) {
            vneg(vAcross);
        }
        if (TipBelow(&List, vAcross, vUp))
            vneg(vUp);
    }
    SDL_free(pEntry->pTriangles);
    pEntry->pTriangles = static_cast<float *>(SDL_malloc(List.lCount * 6 * sizeof(float)));
    if (!pEntry->pTriangles) {
        SDL_free(List.pPoints);
        pEntry->lNrTriangles = 0;
        return false;
    }
    pEntry->lNrTriangles = List.lCount;
    Project(&List, vAcross, vUp, pEntry->pTriangles, pEntry->vMin, pEntry->vMax);
    SDL_free(List.pPoints);
    return pEntry->vMax[0] > pEntry->vMin[0] && pEntry->vMax[1] > pEntry->vMin[1];
}

// The silhouette into a white texture of lWidth by lHeight with a one-pixel
// margin, each pixel's opacity the share of its samples a triangle covers.
static SDL_GPUTexture *Rasterise(SDL_GPUDevice *pDevice, const SSilhouetteEntrySDL *pEntry, int32 lWidth, int32 lHeight)
{
    const int32 S = SILHOUETTE_SAMPLES;
    const int32 lSampleW = lWidth * S, lSampleH = lHeight * S;
    uint8 *pCoverage = static_cast<uint8 *>(SDL_calloc(static_cast<size_t>(lSampleW) * lSampleH, 1));
    uint8 *pPixels = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lWidth) * lHeight * 4));
    if (!pCoverage || !pPixels) {
        SDL_free(pCoverage);
        SDL_free(pPixels);
        return 0;
    }
    Cover(pEntry->pTriangles, pEntry->lNrTriangles, pEntry->vMin, pEntry->vMax, pCoverage, lSampleW, lSampleH, S);
    for (int32 py = 0; py != lHeight; py++) {
        for (int32 px = 0; px != lWidth; px++) {
            uint32 lCount = 0;
            for (int32 sy = 0; sy != S; sy++) {
                const uint8 *pRow = pCoverage + static_cast<size_t>(py * S + sy) * lSampleW + px * S;
                for (int32 sx = 0; sx != S; sx++)
                    lCount += pRow[sx];
            }
            uint8 *pOut = pPixels + (static_cast<size_t>(py) * lWidth + px) * 4;
            pOut[0] = pOut[1] = pOut[2] = 255;
            pOut[3] = static_cast<uint8>(lCount * 255 / (S * S));
        }
    }
    SDL_GPUTexture *pTexture = ModUploadRgbaTexture(pDevice, pPixels, lWidth * 4, lWidth, lHeight);
    SDL_free(pCoverage);
    SDL_free(pPixels);
    return pTexture;
}

const SItemSilhouetteSDL *ItemSilhouette(SDL_GPUDevice *pDevice, ZItem *pItem, const char *pszTemplate, float fBoxW, float fBoxH)
{
    if (!pDevice || fBoxW < 4.0f || fBoxH < 4.0f)
        return 0;
    if (s_bForget) {
        // Released here, while the HUD draws, so no texture goes that a draw
        // still waiting to be submitted uses.
        ItemSilhouetteShutdown(pDevice);
        s_bForget = false;
    }
    ZItemTemplate *pTemplate = pItem ? pItem->GetItemTemplate() : 0;
    const char *pszKey = pTemplate ? pTemplate->m_pBaseGeom->Name() : pszTemplate;
    if (!pszKey || !pszKey[0])
        return 0;
    SSilhouetteEntrySDL *pEntry = FindEntry(pszKey, pItem != 0);
    if (!pEntry)
        return 0;
    if (!pEntry->lNrTriangles) {
        if (!pItem || pEntry->lRetry > 0) {
            if (pEntry->lRetry > 0)
                pEntry->lRetry--;
            return 0;
        }
        if (!Extract(pItem, pEntry, fBoxH / fBoxW)) {
            pEntry->lRetry = SILHOUETTE_RETRY_FRAMES;
            return 0;
        }
    }
    // Sized to the box at the silhouette's own proportions.
    const float fSpanU = pEntry->vMax[0] - pEntry->vMin[0], fSpanV = pEntry->vMax[1] - pEntry->vMin[1];
    const float fFit = SDL_min(fBoxW / fSpanU, fBoxH / fSpanV);
    const int32 lWidth = SDL_clamp(static_cast<int32>(SDL_ceilf(fSpanU * fFit)) + 2, 4, static_cast<int32>(SILHOUETTE_MAX_SIZE));
    const int32 lHeight = SDL_clamp(static_cast<int32>(SDL_ceilf(fSpanV * fFit)) + 2, 4, static_cast<int32>(SILHOUETTE_MAX_SIZE));
    SItemSilhouetteSDL *pImage = &pEntry->Image;
    if (pImage->pTexture && (SDL_abs(pImage->lWidth - lWidth) > 1 || SDL_abs(pImage->lHeight - lHeight) > 1)) {
        SDL_ReleaseGPUTexture(pDevice, pImage->pTexture);
        pImage->pTexture = 0;
    }
    if (!pImage->pTexture) {
        pImage->pTexture = Rasterise(pDevice, pEntry, lWidth, lHeight);
        pImage->lWidth = lWidth;
        pImage->lHeight = lHeight;
    }
    return pImage->pTexture ? pImage : 0;
}

void ItemSilhouetteForget()
{
    s_bForget = s_lNrEntries != 0;
}

void ItemSilhouetteShutdown(SDL_GPUDevice *pDevice)
{
    for (uint32 i = 0; i != s_lNrEntries; i++) {
        if (pDevice && s_aEntries[i].Image.pTexture)
            SDL_ReleaseGPUTexture(pDevice, s_aEntries[i].Image.pTexture);
        SDL_free(s_aEntries[i].pTriangles);
    }
    SDL_zero(s_aEntries);
    s_lNrEntries = 0;
}
