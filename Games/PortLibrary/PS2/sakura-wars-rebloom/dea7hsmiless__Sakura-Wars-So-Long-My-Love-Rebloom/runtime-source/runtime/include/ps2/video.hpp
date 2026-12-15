#pragma once
#include <cstdint>

namespace ps2 {
// Display-only options, independent of emulated GS state and save states.
// bit 0: edge antialiasing.
// bit 2: sharp enlargement (cubic plus light contrast-adaptive sharpening), the other two bits are not used with it.
// bit 1: soft enlargement (a smooth blend everywhere) instead of the sharp one (hard pixels, only their borders blend).
void set_video_options(std::uint32_t options);
std::uint32_t video_options();
void set_video_scale(std::uint32_t scale);
std::uint32_t video_scale();
// The shape of the picture inside the window: 0 automatic, 1 4:3, 2 16:9, 3 fill (stretch). PS2_ASPECT sets the start value.
void set_video_aspect(std::uint32_t mode);
std::uint32_t video_aspect();
}
