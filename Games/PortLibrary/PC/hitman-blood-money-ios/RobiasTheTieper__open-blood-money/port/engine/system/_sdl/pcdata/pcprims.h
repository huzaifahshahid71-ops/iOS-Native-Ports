#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCPRIMS_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCPRIMS_H

// PC scene prims (.PRM) for the PS2 engine (docs/internals/formats/prm.md,
// "PC version"; the materials are docs/internals/formats/mat.md).
//
// The PC member keeps the PS2 container (SPrimBufferHeader, blocks, the
// SHandleTableEntry table) but its meshes are object headers (type 7) whose
// object table lists mesh objects (type 8) that name a material and point at
// indexed triangle lists with Direct3D vertex buffers. PcConvertPrims writes
// the buffer ZRenderBaseDll::InstallPrimBuffer installs on the PS2:
//
//   - every object header becomes a PS2 prim chain at the same handle: strips
//     (type 0, pack 0, or pack 4 for sky and background), rigid-bone chains (a
//     zero-chunk bone strips root, pack 8, then pack 8 strips with
//     lRigidBoneId) or skinned bone strips (type 1, pack 7, VU1 weight blocks
//     and copy-bone lists, plus a variant array when the PC objects carry
//     several variant ids). Key-framed (tweened) objects get SPrimKeyHeader
//     keys. Texture ids, draw modes, alpha cutoffs and diffuse colours come
//     from the material, with the z bias; collision bits and LOD masks from the object;
//     lColiId and the bounds from the header.
//   - every object keeps its handle too, holding its first converted sub-prim;
//   - lights (type 12) get the PS2 light extension ZPrimControlPS2::Modify*Light
//     computes; particle sprite arrays get a PS2 draw destination;
//   - every other block (bone data, sprite data, GUI picture resources,
//     handles the .PRP, .GMS and .BUF name) is kept byte for byte at its
//     handle;
//   - the handles of the PC vertex and index buffers, mesh lists, mesh records
//     and object tables, which only the converted objects used, are reused for
//     the new blocks before the table grows.
//
// Static shadow objects (0x80-byte subtype 0 objects with 16-byte vertices)
// become SPrimShadowMesh records (type 10) with a VUStaticShadowDraw VIF
// stream. Water patches (type 11) become PS2 water records with the PC
// WaterSurface terms appended (pcwater.h). A header holding one scatter object
// (type 9) becomes a PS2 SScatterHeader followed by its packed tile grid, with
// the master tiles and the distribution in blocks of their own.
//
// Deterministic and 64-bit clean; SDL is used only to log. State: the
// pc_shading switch (PcPrimsSetPcShading), the per-prim tables of the last
// conversion (PcPrimMaterialDescription, PcPrimPcObject), two environment
// switches read once (OPENBLOOD_TRACE_MATERIAL, OPENBLOOD_SCATTER_FADE) and
// one read per scatter field (OPENBLOOD_TRACE_SCATTER).

#include "openblood/engine_types.h"
#include <stddef.h>

struct SPcPrimsReport {
    uint32 lHandlesIn;              // PC handle table entries
    uint32 lHandlesOut;             // converted handle table entries
    uint32 lHandlesReused;          // freed PC internals reused for new blocks
    uint32 lHandlesFreed;           // freed PC internals left empty (reference count 0)
    uint32 lHeaders;                // object headers converted
    uint32 lObjects;                // mesh objects converted
    uint32 lObjectsStatic;          // by PC subtype
    uint32 lObjectsTweened;
    uint32 lObjectsRigid;
    uint32 lObjectsWeighted;
    uint32 lObjectsShadow;          // static shadow objects (become SPrimShadowMesh, type 10)
    uint32 lObjectsScatter;         // scatter objects left out
    uint32 lScatterConverted;       // scatter fields that became PS2 SScatterHeader records
    uint32 lDot3SubPrims;           // bump-mapped sub-prims written as dot3 strips (type 6)
    uint32 lPcMaterialFx;           // dot3 sub-prims given the PC material terms (pc_shading, pcmaterialfx.h)
    uint32 lPcStripFx;              // plain strips sub-prims given them (Glow, Glass, GlassSurface, Mirror, Anisotropic, blends)
    uint32 lMirrors;                // chains made PS2 planar mirrors (Mirror class, pc_shading)
    uint32 lMirrorsDropped;         // Mirror-class records of bone chains drawn without the mirror
    uint32 lObjectsWater;           // water patches left out
    uint32 lObjectsOther;           // objects of another kind left out
    uint32 lObjectsFailed;          // objects that could not be converted (left out)
    uint32 lPlaceholders;           // headers that became an empty hidden prim
    uint32 lSubPrims;               // PS2 sub-prim records written (chains)
    uint32 lChunks;
    uint32 lStripVertices;          // elements over all chunks
    uint32 lTriangles;              // triangles the strips draw
    uint32 lTrianglesIn;            // triangles of the converted PC objects
    uint32 lKeys;                   // keys of key-framed sub-prims
    uint32 lVariantArrays;
    uint32 lLights;
    uint32 lSprites;
    uint32 lInsideBounds;           // InsideBound sub-prims given plane lists
    uint32 lMaterialsMissing;       // objects naming a material the MAT lacks
    uint32 lLengthBlocks;           // distinct strip-length blocks
    uint32 lLengthsShared;          // chunks that share one
    uint32 lColorStreams;           // sub-prims with a colour stream
    uint32 lBytesOut;
    char szError[160];              // why the member was rejected
};

// Converts a PC .PRM member (pPrm) with its scene's .MAT member (pMat) into
// a malloc'd PS2 prim buffer. pOct is the scene's PC .OCT: the collision
// trees are rebuilt for the converted strips (PcConvertCollision, which must
// convert the same OCT), so the roots' lColiId name the rebuilt trees. With
// pOct 0 the roots keep the PC lColiId values, which only the PC OCT matches.
// pPrp is the scene's PC .PRP: one decal prim per mark of its decal systems
// is appended after the PC handles (pcdecals.h), for PcConvertProperties to
// name. The layout of every later handle depends on it, so PcConvertCollision
// must be given the same .PRP. With pPrp 0 no decal prims are made.
// pReport may be 0. Returns false, with a reason in pReport->szError, when a
// member is malformed or the result would not fit the engine's 0xa000-entry
// handle table.
bool PcConvertPrims(const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize, const uint8 *pOct, size_t lOctSize,
    const uint8 *pPrp, size_t lPrpSize, uint8 **ppOut, size_t *plOut, SPcPrimsReport *pReport);

// pc_shading: dot3 records carry the PC Standard material terms
// (SPcMaterialExtension, pcmaterialfx.h), and Standard materials that reflect
// or self-illuminate, and blended (TRANS) bump-mapped ones, become dot3
// records as well. Off by default (the conversion the PS2 dot3 passes draw).
// The only state the converter keeps: set it before converting a scene.
void PcPrimsSetPcShading(bool bPcShading);

// The same without a .PRP: no decal prims. Pair it with the PcConvertCollision
// that takes no .PRP.
bool PcConvertPrims(const uint8 *pPrm, size_t lPrmSize, const uint8 *pMat, size_t lMatSize, const uint8 *pOct, size_t lOctSize,
    uint8 **ppOut, size_t *plOut, SPcPrimsReport *pReport);

// Per-prim collision/footstep surface material description (+0x18 in .MAT,
// PC ZCollisionBase::FindMaterialDescriptor 0x004bba00) recorded for each
// converted prim handle in the active scene, or 0 when not recorded.
uint32 PcPrimMaterialDescription(uint32 lPrim);

// The place of the prim's PC mesh object in its header's object table (the
// sub-object number Reprisal's Instinct data and debug UI use) for each
// converted prim handle in the active scene, or -1 when not recorded.
int32 PcPrimPcObject(uint32 lPrim);

#endif
