// OPENBLOOD_MODELS_LOG=N: every N frames, the skinned characters the main view
// drew in that frame, with their distance from the camera, the LOD level and
// the triangles drawn (pc_models; docs/development/port/pc-assets.md).
#include "engine/drawing/old/_sdl/modelstracesdl.h"
#include "engine/drawing/old/zoldviewentry.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/system/sysinterface.h"
#include <SDL3/SDL.h>
#include <math.h>

namespace {

enum {
    TRACE_GEOMS = 64
};

struct STraceGeom {
    const ZGeomDrawEntry *pGeom;
    const void *pCamera;
    uint32 lTriangles;
    uint32 lSubPrims;
    uint8 lLODLevel;
    float fDistance;
};

int32 s_lInterval = -1;
uint32 s_lFrame;
STraceGeom s_aGeoms[TRACE_GEOMS];
uint32 s_lNrGeoms;

const char *GeomName(const ZBaseGeom *pBase)
{
    const char *pszName = pBase ? pBase->Name() : 0;
    // Character meshes are named "Ground"; their actor is the parent.
    if (pBase && pszName && SDL_strcasecmp(pszName, "Ground") == 0 && pBase->ParentGroup() && pBase->ParentGroup()->m_pBaseGeom)
        pszName = pBase->ParentGroup()->m_pBaseGeom->Name();
    return pszName ? pszName : "?";
}

uint32 LODLevel(uint8 lMask)
{
    for (uint32 k = 0; k != 8; k++) {
        if (lMask == (1u << k))
            return k;
    }
    return 0xff;
}

void Flush()
{
    if (!s_lNrGeoms)
        return;
    // The main view: the camera that drew the most characters.
    const void *pMain = 0;
    uint32 lBest = 0;
    for (uint32 i = 0; i != s_lNrGeoms; i++) {
        uint32 n = 0;
        for (uint32 j = 0; j != s_lNrGeoms; j++)
            n += s_aGeoms[j].pCamera == s_aGeoms[i].pCamera;
        if (n > lBest) {
            lBest = n;
            pMain = s_aGeoms[i].pCamera;
        }
    }
    for (uint32 i = 0; i != s_lNrGeoms; i++) {
        const STraceGeom &G = s_aGeoms[i];
        if (G.pCamera != pMain)
            continue;
        uint32 lLevel = LODLevel(G.lLODLevel);
        SDL_Log("models: frame %u %-24s prim %5u %6.0f cm LOD %s%u (mask %02x) %5u triangles in %u sub-prims", s_lFrame, GeomName(G.pGeom->m_pBaseGeom),
            G.pGeom->m_pBaseGeom ? G.pGeom->m_pBaseGeom->GetPrimHandle() : 0, static_cast<double>(G.fDistance), lLevel == 0xff ? "any " : "",
            lLevel == 0xff ? 0u : lLevel, G.lLODLevel, G.lTriangles, G.lSubPrims);
    }
    s_lNrGeoms = 0;
}

} // namespace

void ModelsTraceDraw(const ZGeomDrawEntry *pGeom, const ZGeomViewEntry *pView, const void *pCamera, const float *pCameraPosition, uint32 lTriangles)
{
    if (s_lInterval < 0) {
        const char *pszValue = SDL_getenv("OPENBLOOD_MODELS_LOG");
        s_lInterval = pszValue ? SDL_atoi(pszValue) : 0;
    }
    if (s_lInterval <= 0 || !pGeom || !pView || !g_pSysInterface)
        return;
    uint32 lFrame = g_pSysInterface->m_lFrameCount;
    if (lFrame != s_lFrame) {
        if (s_lFrame % static_cast<uint32>(s_lInterval) == 0)
            Flush();
        s_lNrGeoms = 0;
        s_lFrame = lFrame;
    }
    if (lFrame % static_cast<uint32>(s_lInterval) != 0)
        return;
    uint32 i = 0;
    while (i != s_lNrGeoms && (s_aGeoms[i].pGeom != pGeom || s_aGeoms[i].pCamera != pCamera))
        i++;
    if (i == s_lNrGeoms) {
        if (s_lNrGeoms == TRACE_GEOMS)
            return;
        STraceGeom &G = s_aGeoms[s_lNrGeoms++];
        SDL_zero(G);
        G.pGeom = pGeom;
        G.pCamera = pCamera;
        const float *p = pGeom->m_RootMatrix.p0;
        float d[3] = { p[0] - pCameraPosition[0], p[1] - pCameraPosition[1], p[2] - pCameraPosition[2] };
        G.fDistance = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        G.lLODLevel = pView->m_lLODLevelNew;
    }
    s_aGeoms[i].lTriangles += lTriangles;
    s_aGeoms[i].lSubPrims++;
}
