// Metal renderer options for Battlefield 3 on every host. They come from Battlefield 4, the same
// engine family, where the comparison below was measured; Battlefield 3 was run with them from the
// start.
#pragma once

#include <cstdlib>
#include <string>

namespace bf3 {

// Where the app's Background shader compilation switch starts. Off is what the next paragraph
// describes. On builds a shader that is not in the store behind the game: fewer pauses, but until
// it is ready a draw may still wait, be left out or go through a stand-in.
inline constexpr bool kBackgroundByDefault = false;

// With asynchronous shader compilation, a draw whose vertex shader is still building is skipped
// and one whose pixel shader is still building goes through a vertex-only placeholder. In
// Battlefield 4, on a cold shader cache, this made outdoor scenes flash black (a skipped
// full-screen pass) and objects blink. Compiling at first use removed both, and its hitches on
// entering the level were shorter (412 ms worst against 1008 ms).
//
// Everything already in the shader store (shaders and pipelines recorded in earlier sessions, or
// shipped with the app) is rebuilt before the first draw instead, on all the compile threads, so
// recorded areas have no first-use pauses at all; the app shows the progress meanwhile.
//
// Call before the app initializes, so the driver sees it; options already in REX_METAL_OPTIONS
// are kept and come after, so they can override these.
inline void ConfigureShaders(bool background = kBackgroundByDefault) {
  std::string options = "--async_shader_compilation=";
  options += background ? "true" : "false";
  options += " --metal_prebuild_stored_pipelines=true";
  if (const char* given = std::getenv("REX_METAL_OPTIONS"); given && *given) {
    options += std::string(" ") + given;
  }
  setenv("REX_METAL_OPTIONS", options.c_str(), 1);
}

}  // namespace bf3
