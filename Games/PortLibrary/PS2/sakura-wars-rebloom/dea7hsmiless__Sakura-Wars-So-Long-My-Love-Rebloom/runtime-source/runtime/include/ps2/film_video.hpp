#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Replaces a film the game plays with one of ours (a cutscene upscaled off the console).
//
// The boards cannot carry this: a film's pictures are decoded by the console's video decoder into
// the 4 MiB of graphics memory, and a 4x picture of a 640x448 film is 18 MiB. So an upscaled film
// never goes through the console at all. It is decoded here, on the host, and drawn over the game's
// picture in the present pass, where the window has room for it.
//
// Two things have to agree for that to look right rather than like two films at once:
//   * when a film is playing, which the video decoder's command count already tells (pace.hpp's
//     kFilmRefreshes uses the same signal for the same reason), and
//   * where in its own film the game is, so ours stays in step with it.
namespace ps2::video {

// PS2_FILM_VIDEO=file plays `file` over a film the game starts, in place of the game's own pictures.
// Empty or "0" turns it off. Called once at start.
void init();
bool enabled();

// Called once per guest frame, after the video decoder has been given this frame's work. Starts our
// film when the game starts one, keeps it in step while it plays and stops it when the game's ends.
// `frame` is the guest's frame count.
void frame(std::uint64_t frame);

// Hands the picture to draw over the game's own to `out`, with where it goes in window pixels.
// False when no film of ours is playing, or the picture has not changed since `seen` (the caller's
// stamp, updated here), so a picture shown twice is not copied twice.
bool take_frame(std::vector<std::uint32_t> &out, std::uint32_t &width, std::uint32_t &height,
                std::uint64_t &seen);

}  // namespace ps2::video
