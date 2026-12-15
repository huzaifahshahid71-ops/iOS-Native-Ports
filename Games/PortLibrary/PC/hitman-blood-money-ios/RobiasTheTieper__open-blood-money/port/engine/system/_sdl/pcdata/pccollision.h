#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCCOLLISION_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCCOLLISION_H

// PC scene collision trees (.OCT) for the converted prims
// (docs/internals/formats/oct.md, "PC version").
//
// The PC .OCT has the PS2 layout, but its per-mesh collision trees index the
// PC meshes: a sub-strip table entry is (PC mesh object handle, first
// triangle in its index buffer, in steps of 32), and each tree leaf covers
// those 32 triangles. The engine reads every entry as a window of a PS2 strip
// (ZCollisionPS2::GetVerticesFromId: sub-prim, chunk, first element, vertex
// count). PcConvertCollision converts the scene's prims as PcConvertPrims does
// and rebuilds each collision tree over the converted strips of the PC objects
// the tree covered: one entry per 16-vertex window (overlapping by two, as
// GetStripsFromPrim cuts them), leaf bounds from the window's decoded
// vertices in the PC tree's own frame, the tree laid out by the tool's rules.
// The header, the bound-tree blocks (leaf ids are geom REFs) and the record
// order stay as they are; the records' offsets change, and PcConvertPrims
// (given the same OCT) writes the new lColiId values into the roots.
//
// No globals, no SDL; deterministic; 64-bit clean.

#include "openblood/engine_types.h"
#include <stddef.h>

struct SPcPrimsObjectMap;

struct SPcCollisionReport {
    uint32 lBoundBlocks;            // ZTreeGroup bound-tree blocks (copied)
    uint32 lTrees;                  // collision tree records
    uint32 lPcEntries;              // PC sub-strip table entries
    uint32 lPcObjects;              // PC objects the trees cover
    uint32 lObjectsMissing;         // covered PC objects with no converted strips (their leaves are dropped)
    uint32 lSubPrims;               // converted sub-prims the trees cover
    uint32 lWindows;                // sub-strip entries written
    uint32 lTriangles;              // triangles in those windows
    uint32 lRootsPatched;           // converted roots whose lColiId was rewritten
    uint32 lRootsCleared;           // odd PC lColiIds that named no tree (set to 0)
    uint32 lMaxNodeObjects;         // largest object count in one tree node (at most 4095)
    uint32 lMaxTreeObjects;         // largest object count in one tree (at most 65535)
    uint32 lBytesOut;
    char szError[160];
};

// Rebuilds the PC .OCT (pOct) for a buffer PcConvertPrimsMapped wrote
// (pPrims, with its object map). With bPatchPrims the roots' lColiId in
// pPrims are rewritten to the new record offsets. The new OCT is malloc'd.
bool PcRebuildCollision(const uint8 *pOct, size_t lOctSize, uint8 *pPrims, size_t lPrimsSize, const SPcPrimsObjectMap *pMap,
    uint8 **ppOut, size_t *plOut, bool bPatchPrims, SPcCollisionReport *pReport);

// Converts a PC .OCT member for the scene's converted prims: pPrm, pMat and
// pPrp are the scene's PC .PRM, .MAT and .PRP, converted internally exactly
// as PcConvertPrims converts them (the .PRP's decal prims shift the handles). The result is malloc'd. pReport may be 0.
bool PcConvertCollision(const uint8 *pOct, size_t lOctSize, const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize,
    const uint8 *pPrp, size_t lPrpSize, uint8 **ppOut, size_t *plOut, SPcCollisionReport *pReport);

// The same without a .PRP, for prims converted without one.
bool PcConvertCollision(const uint8 *pOct, size_t lOctSize, const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize,
    uint8 **ppOut, size_t *plOut, SPcCollisionReport *pReport);

#endif
