// Metal renderer options for NFS The Run on every host, the Mac test build and the phone alike,
// so both run the renderer the same way.
#pragma once

#include <cstdlib>
#include <string>

namespace nfsrun {

// Where the app's Background shader compilation switch starts. Off is what the next paragraph
// describes. On builds a shader that is not in the store behind the game: fewer pauses, but until
// it is ready a draw may still wait, be left out or go through a stand-in.
inline constexpr bool kBackgroundByDefault = false;

// Shaders compile at their first use, before the draw that needs them, rather than in the
// background: with background compilation a draw whose shader is still building is skipped or
// drawn through a vertex-only placeholder, which in other Frostbite games (Battlefield 4) showed
// as black flashes and blinking objects the first time an area was seen.
//
// Every shader and pipeline already in the shader store (recorded in earlier sessions, or
// shipped with the app) is rebuilt before the game's first draw instead, on all the compile
// threads, while the app shows a progress screen; recorded areas then never pause.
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

}  // namespace nfsrun
