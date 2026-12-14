#pragma once
#include <cstdint>
#include <vector>
#include "shader_cache.h"

namespace renut::gpu {
const ShaderCacheEntry *FindRuntimeShaderEntry(uint64_t hash);
const ShaderVertexInput *GetShaderVertexInputs(const ShaderCacheEntry &entry);
bool LoadRuntimeVulkanSpirv(const ShaderCacheEntry &entry, std::vector<uint8_t> &spirv_out);
void CompileMissingShaderOnDevice(const uint8_t *container, size_t container_size, bool pixel_shader, uint64_t hash);
} // namespace renut::gpu
