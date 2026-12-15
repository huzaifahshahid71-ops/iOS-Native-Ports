#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCMODELS_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCMODELS_H

// The PC release's finer character meshes for the PS2 scene prims
// (pc_models; docs/development/port/pc-assets.md "Character and prop meshes",
// docs/internals/formats/prm.md "PC character levels of detail").
//
// Every PC character has one more level of detail than the PS2's: where the
// PS2 draws one mesh for LOD 0 and 1 (LOD mask 3), the PC draws a finer mesh
// for LOD 0 (mask 1) and the PS2's mesh for LOD 1 (mask 2). PcMergeCharacter-
// Models adds the PC LOD 0 meshes to a PS2 .PRM:
//
//   - each PS2 skinned chain (bone strips, pack 7) is paired with a skinned PC
//     object header: the PS2 bones must all be on the PC under the same names
//     with the same bind pose (the PC adds a few "xtra_" muscle bones, which
//     are drawn with their nearest PS2 ancestor), the variant ids must agree,
//     and the PS2 LOD 1 sub-prims of each variant must lie on the vertices of
//     the PC LOD 1 meshes, material by material, with the same triangles;
//   - each PC mesh object of LOD 0 only (mask bit 0 without bit 1) is
//     converted with the PC-data converter (pcprims.cpp) and takes the draw
//     setup (texture id, draw mode, colour, alpha cutoff, bias) of the PS2
//     sub-prim that draws its material at LOD 1: the same material instance,
//     else the same diffuse map or name, else the LOD 1 material on whose
//     vertices it lies. PC-only shading layers (no diffuse map: the eyes'
//     outer shell; or blended with no LOD 1 counterpart: glasses lenses) are
//     left out. A character with an object none of these place stays the PS2's;
//   - the new sub-prims are appended to the PS2 chain and to the variant
//     lists of their variants, and the PS2 sub-prims and variant records
//     that the PC draws at LOD 1 only lose LOD bit 0.
//
// Everything else in the buffer is kept byte for byte at its handle; the new
// blocks get new handles after the PS2's.
//
// No globals, no SDL; deterministic; 64-bit clean.

#include "openblood/engine_types.h"
#include <stddef.h>

struct SPcModelsReport {
    uint32 lCharacters;             // PS2 skinned chains (bone strips roots, pack 7)
    uint32 lCandidates;             // of those, with a bone-compatible PC header that has LOD 0 meshes
    uint32 lMerged;                 // given the PC LOD 0 meshes
    uint32 lRejected;               // candidates that stay the PS2's
    uint32 lObjectsAdded;           // PC mesh objects converted (once each, shared by variants)
    uint32 lObjectsLeftOut;         // PC-only shading layers
    uint32 lSubPrimsAdded;
    uint32 lVariantRecordsAdded;
    uint32 lSubPrimsLod1;           // PS2 sub-prims and variant records that lost LOD bit 0
    uint32 lTrianglesPs2;           // LOD 0 triangles of the merged characters before (largest variant)
    uint32 lTrianglesPc;            // and after
    uint32 lHandlesIn;
    uint32 lHandlesOut;
    char szError[160];              // why the member was rejected
};

// One line per paired character and per rejected candidate, for the log.
typedef void (*PcModelsLogFn)(void *pContext, const char *pszLine);

// Merges the PC LOD 0 meshes of pPcPrm (a PC scene .PRM with its .MAT, pPcMat)
// into pPs2Prm (the PS2 .PRM of the same scene) and returns the merged buffer
// (malloc'd) in *ppOut. Returns false, with a reason in pReport->szError, when
// a member is malformed, nothing could be merged, or the result would not fit
// the handle table; the PS2 buffer is then used as it is. pReport and pfnLog
// may be 0.
bool PcMergeCharacterModels(const uint8 *pPs2Prm, size_t lPs2Size, const uint8 *pPcPrm, size_t lPcSize, const uint8 *pPcMat,
    size_t lPcMatSize, uint8 **ppOut, size_t *plOut, SPcModelsReport *pReport, PcModelsLogFn pfnLog, void *pLogContext);

#endif
