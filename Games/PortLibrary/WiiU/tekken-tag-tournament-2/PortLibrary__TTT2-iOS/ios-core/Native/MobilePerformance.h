#pragma once
#include "host/display_settings.h"
#include <cstdlib>
namespace cafe::host {
// Apply once, before guest initialization; environment overrides for diagnostics.
inline void configure_mobile_performance(bool memory_saver) {
    setenv("TTT2_NX_FS_CACHE", memory_saver ? "32" : "64", 0);
    setenv("TTT2_NX_DIRECT_LOOKUP", memory_saver ? "0" : "1", 0);
    setenv("TTT2_NX_OSTIME_MONO", "1", 0);
    setenv("TTT2_IOS_UPLOAD_MIB", memory_saver ? "128" : "256", 0);
    auto active = display::active();
    active.scale = 1.0f;
    active.fps = 60;
    display::set_active(active);
}
}
