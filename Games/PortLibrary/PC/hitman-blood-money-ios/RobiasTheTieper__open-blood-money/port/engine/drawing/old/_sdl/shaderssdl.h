#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_SHADERSSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_SHADERSSDL_H

#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

struct SShaderBlobSDL {
    const char *pszName;
    const char *pszVertexEntry;
    const uint8 *pVertexCode;
    uint32 lVertexSize;
    const char *pszVertexMSL;
    const uint8 *pVertexDXIL;
    uint32 lVertexDXILSize;
    uint32 lVertexSamplers;
    uint32 lVertexStorageTextures;
    uint32 lVertexStorageBuffers;
    uint32 lVertexUniformBuffers;
    const char *pszFragmentEntry;
    const uint8 *pFragmentCode;
    uint32 lFragmentSize;
    const char *pszFragmentMSL;
    const uint8 *pFragmentDXIL;
    uint32 lFragmentDXILSize;
    uint32 lFragmentSamplers;
    uint32 lFragmentStorageTextures;
    uint32 lFragmentStorageBuffers;
    uint32 lFragmentUniformBuffers;
};

extern const SShaderBlobSDL g_aShaderBlobs[];
extern const uint32 g_lNrShaderBlobs;

struct SShaderWgslSDL {
    const char *pszVertex;
    const char *pszFragment;
};

extern const SShaderWgslSDL g_aShaderWgsl[];

// The program named pszName in port/shaders/shaders.json, or 0.
const SShaderBlobSDL *ShaderBlobSDL(const char *pszName);
// Its position in the manifest, which numbers the draw list's programs
// (SDrawStateSDL::lShader); 0, the general program, when there is none.
uint8 ShaderIndexSDL(const char *pszName);
// The program's vertex or fragment stage, as SPIR-V, DXIL or MSL for the device,
// with the resource counts the manifest gives.
SDL_GPUShader *ShaderCreateSDL(SDL_GPUDevice *pDevice, const SShaderBlobSDL *pBlob, SDL_GPUShaderStage Stage);

#endif
