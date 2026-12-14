#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODGLBPARSE_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODGLBPARSE_H

#include "openblood/engine_types.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include <stddef.h>

// Binary glTF 2.0 (.glb) parsing for mod models, separate from the GPU upload
// in modglb.cpp so it can be tested without a device.
enum {
    // Vertices of one model: the mesh indices are 16-bit.
    MOD_GLB_MAX_VERTICES = 65535,
    // Indices of one model.
    MOD_GLB_MAX_INDICES = 1 << 20,
    // Primitives of the first mesh.
    MOD_GLB_MAX_PRIMITIVES = 256,
    // Largest embedded texture, each side.
    MOD_GLB_MAX_TEXTURE_SIZE = 4096
};

// Finds the JSON and BIN chunks of a .glb. Both must exist and lie inside the
// file.
bool ModGlbSplitChunks(const uint8 *pBytes, size_t lSize, const uint8 **ppJson, uint32 *plJsonSize,
    const uint8 **ppBin, uint32 *plBinSize);

// Decodes the first mesh into a prim-decode mesh. Every accessor must lie in
// its bufferView and the view in the BIN chunk, strides must hold an element,
// totals must stay within MOD_GLB_MAX_VERTICES and MOD_GLB_MAX_INDICES, and
// every index must name a vertex of its primitive; otherwise nothing is
// returned. The arrays are SDL_calloc'd; free them with ModGlbFreeMesh.
bool ModGlbParseMesh(const uint8 *pBytes, size_t lSize, const SPrimDecodeSubMesh *pFallbackSub,
    SPrimDecodeMesh *pOut, float *pBoundsMin, float *pBoundsMax);
void ModGlbFreeMesh(SPrimDecodeMesh *pMesh);

// The bytes of the first embedded image (images[0].bufferView), if any.
bool ModGlbFindEmbeddedImage(const uint8 *pBytes, size_t lSize, const uint8 **ppImage, size_t *plImageSize);

// Reads a PNG's size from its IHDR chunk without decoding it. False when the
// bytes are not a PNG or either side is 0 or past MOD_GLB_MAX_TEXTURE_SIZE.
bool ModGlbPngSizeAllowed(const uint8 *pPng, size_t lSize, uint32 *plWidth, uint32 *plHeight);

#endif
