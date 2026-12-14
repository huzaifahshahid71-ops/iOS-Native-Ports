#pragma once
// Bink decoder watch (debugging only, CMake option H3_WATCH_BINK).
#include <cstddef>
#include <cstdint>

struct PPCContext;

namespace h3::binkwatch
{
    extern const uint32_t kFunctions[];
    extern const size_t kFunctionCount;
    void Enter(size_t index, PPCContext& ctx);
    void Leave(size_t index);
}
