#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCPRIMSMAP_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCPRIMSMAP_H

// Shared between the prim and collision converters (pcprims.cpp,
// pccollision.cpp): which PS2 sub-prims of the converted buffer draw each PC
// mesh object. The collision converter needs it to turn the PC collision
// trees' leaves (PC object, triangle range) into windows of the converted
// strips. Both converters run the same deterministic prim conversion, so the
// handles agree.

#include "openblood/engine_types.h"
#include <stddef.h>

struct SPcPrimsReport;

struct SPcPrimsObjectMap {
    uint32 lNumPcHandles;
    uint32 *pFirst;         // per PC handle: first entry in pHandles
    uint32 *pCount;         // per PC handle: sub-prims of that PC object (0: not a converted object)
    uint32 *pHandles;       // converted sub-prim handles, in the object's order
    uint32 lNumHandles;
    uint32 *pHeaders;       // the PC object headers, whose handles hold the converted chain roots
    uint32 lNumHeaders;
};

// PcConvertPrims without collision, also filling pMap (which may be 0). The
// roots keep the PC lColiId values.
bool PcConvertPrimsMapped(const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize, const uint8 *pPrp, size_t lPrpSize,
    uint8 **ppOut, size_t *plOut, SPcPrimsReport *pReport, SPcPrimsObjectMap *pMap);
void PcFreePrimsObjectMap(SPcPrimsObjectMap *pMap);

#endif
