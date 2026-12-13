// Metal renderer options FIFA Street uses on every host.
#pragma once

#include <cstdlib>
#include <string>

namespace fifastreet {

// With background compilation, a draw whose pixel shader is still building goes through a
// vertex-only placeholder that writes no colour. The crowd's first draws in a match did, and the
// crowd stayed magenta for the whole match until the shaders were cached. Compiling at first use
// instead draws it correctly the first time, so the app's Background shader compilation switch
// starts off.
inline constexpr bool kBackgroundByDefault = false;

// Call before the app initializes, so the driver sees it; options already in REX_METAL_OPTIONS
// are kept and come after, so they can override these.
inline void ConfigureShaders(bool background = kBackgroundByDefault) {
  std::string options = "--async_shader_compilation=";
  options += background ? "true" : "false";
  if (const char* given = std::getenv("REX_METAL_OPTIONS"); given && *given) {
    options += std::string(" ") + given;
  }
  setenv("REX_METAL_OPTIONS", options.c_str(), 1);
}

}  // namespace fifastreet
