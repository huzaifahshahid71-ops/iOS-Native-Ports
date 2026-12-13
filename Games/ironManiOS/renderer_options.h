// Metal renderer options Iron Man uses on every host.
#pragma once

#include <cstdlib>
#include <string>

namespace ironman {

// What happens when the game draws with a shader nobody has recorded yet. Off: the draw waits until
// its shader is compiled, so the picture is always right and the frame pauses once. On: shaders
// compile in the background, and meanwhile a draw may be left out or use a stand-in. The player
// chooses in the settings panel; this is the choice until they do.
inline constexpr bool kBackgroundByDefault = false;

// Everything already in the shader store (recorded in earlier sessions, or shipped with the app) is
// built before the first draw either way, on all the compile threads, while the app shows the
// progress.
//
// Call before the app initializes, so the driver sees it. Options already in REX_METAL_OPTIONS are
// kept and come after, so they can override these.
inline void ConfigureShaders(bool background = kBackgroundByDefault) {
  std::string options = "--async_shader_compilation=";
  options += background ? "true" : "false";
  options += " --metal_prebuild_stored_pipelines=true";
  if (const char* given = std::getenv("REX_METAL_OPTIONS"); given && *given) {
    options += std::string(" ") + given;
  }
  setenv("REX_METAL_OPTIONS", options.c_str(), 1);
}

}  // namespace ironman
