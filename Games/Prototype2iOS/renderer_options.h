// Metal renderer options Prototype 2 needs on every host.
#pragma once

#include <cstdlib>
#include <string>

namespace prototype2 {

// Where the app's Background shader compilation switch starts. Off is what the next paragraph
// describes. On builds a shader that is not in the store behind the game: fewer pauses, but until
// it is ready a draw may still wait, be left out or go through a stand-in.
inline constexpr bool kBackgroundByDefault = false;

// Shaders are compiled before their first draw rather than in the background. With asynchronous
// compilation the renderer skips a draw whose vertex shader is still building and sends one whose
// pixel shader is still building through a vertex-only placeholder, which shows as black flashes
// and blinking objects the first time an area is seen. Compiling at first use pauses instead.
//
// Everything already in the shader store (shaders and pipelines recorded in earlier sessions, or
// shipped with the app) is rebuilt before the game's first draw, on all the compile threads, so
// recorded areas do not pause at all; the app shows the progress meanwhile.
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

}  // namespace prototype2
