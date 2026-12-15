#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCDECALS_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCDECALS_H

// Decal prims for the PC scenes' decal systems (docs/internals/formats/prm.md,
// "Decal prims").
//
// A decal system (ZBloodTrails, ZBloodSplatters, ZBloodStains, ZBulletMarks)
// hands its m_PreCalcPrims property to IDraw::AddPrimArray: the first
// m_lMaxNrMarks entries must be strip prims with room for one mark (32
// triangles), which ZGeometryDecal fills with SetPrimExtraData. The PS2 tool
// stored such prims in the .PRM and their handles in the .PRP. The PC engine
// makes its decal prims at run time, so the PC .PRM has none and the PC .PRP's
// arrays hold whatever memory the tool wrote (5195856, 1, 2, 20, ...).
//
// The conversion recreates the PS2 arrangement: PcConvertPrims, given the
// scene's .PRP, appends one PS2 decal prim per mark right after the PC handle
// table, and PcConvertProperties writes their handles into the .PRP. Both
// derive the layout from the same two inputs (the .PRP's decal systems and
// the PC .PRM's handle count), so they agree without seeing each other's
// output.
//
// No globals, no SDL; deterministic; 64-bit clean.

#include "openblood/engine_types.h"
#include <stddef.h>

enum {
    PC_MAX_DECAL_SYSTEMS = 16,          // ZGeometryDecal holds 16 prim arrays
    PC_DECAL_PRIM_HANDLES = 7           // per mark: two length blocks, UVs, vertices, chunks, temp header, the prim
};

struct SPcDecalSystem {
    uint32 lMaxNrMarksOffset;           // PRP offset of the m_lMaxNrMarks Int32 payload
    int32 lPcMaxNrMarks;                // the PC value
    uint32 lArrayOffset;                // PRP offset of the first m_PreCalcPrims element tag
    uint32 lArraySize;                  // m_PreCalcPrims elements (32 or 64)
    uint32 lMarks;                      // marks given prims (the PS2 count: half the PC one)
    uint32 lFirstMark;                  // index of this system's first mark over the scene
};

struct SPcDecalSystems {
    uint32 lCount;
    uint32 lMarks;                      // over all systems
    SPcDecalSystem aSystems[PC_MAX_DECAL_SYSTEMS];
};

// Finds the decal systems of a .PRP (an IOPacked level-file stream) without
// the class schema: a decal system is the only object whose 13 values are
// ZGEOM's five properties, Invisible, m_lMaxNrMarks, m_fFade, m_fRemove and
// m_PreCalcPrims (Int32 array) with m_bMakeVisible and two floats on either
// side of it. Returns false, with a reason in pszError, for a malformed
// stream or more than PC_MAX_DECAL_SYSTEMS systems.
bool PcFindDecalSystems(const uint8 *pPrp, size_t lPrpSize, SPcDecalSystems *pSystems, char *pszError, size_t lErrorSize);

// The handle of the converted .PRM's decal prim for a mark, where
// lPcHandles is the PC .PRM's handle count.
inline uint32 PcDecalPrimHandle(uint32 lPcHandles, uint32 lMark)
{
    return lPcHandles + lMark * PC_DECAL_PRIM_HANDLES + (PC_DECAL_PRIM_HANDLES - 1);
}

struct SPcPropertiesReport {
    uint32 lDecalSystems;
    uint32 lDecalMarks;                 // m_PreCalcPrims entries pointed at decal prims
    uint32 lFirstDecalHandle;           // the first decal prim's handle
    uint32 lBytesOut;
    char szError[160];
};

// Converts a PC .PRP member: a copy whose decal systems name the decal prims
// PcConvertPrims appends (pPrm is the scene's PC .PRM; only its handle count
// is read), with m_lMaxNrMarks set to the number of marks and the rest of
// each m_PreCalcPrims array zeroed. Everything else is unchanged. The result
// is malloc'd. pReport may be 0.
bool PcConvertProperties(const uint8 *pPrp, size_t lPrpSize, const uint8 *pPrm, size_t lPrmSize, uint8 **ppOut, size_t *plOut,
    SPcPropertiesReport *pReport);

#endif
