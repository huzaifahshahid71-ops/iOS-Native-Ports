#if !NIER_RENUT_RENDERER
#include <cstdint>

namespace renut::gpu {
float OutputAspect() { return 16.0f / 9.0f; }
void NierHideFound(int) {}
void NierHideTextures(bool) {}
void ForgetTextureMemory(uint32_t, uint32_t) {}
void NierHideTextureSizes(const uint32_t*, int, uint32_t, uint32_t) {}
}  // namespace renut::gpu
#endif
