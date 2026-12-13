// Metal renderer options Mass Effect 3 uses on every host.
#pragma once

#include <cstdlib>
#include <string>

namespace masseffect3 {

// Where the app's Background shader compilation switch starts. Off is what the next paragraph
// describes. On builds a shader that is not in the store behind the game: fewer pauses, but until
// it is ready a draw may still wait, be left out or go through a stand-in.
inline constexpr bool kBackgroundByDefault = false;

// Each new shader is compiled before its first draw rather than in the background, so a draw is
// never skipped or sent through the renderer's vertex-only placeholder while its shader builds:
// no black flashes or wrong colours the first time a level, cutscene, weapon or effect appears.
// The cost is a pause the first time an unrecorded shader is drawn.
//
// Everything already in the shader store (shaders and pipelines recorded in earlier sessions, or
// shipped with the app) is rebuilt before the first draw instead, on all the compile threads, so
// recorded menus, chapters and cutscenes have no first-use pauses at all; the app shows the
// progress meanwhile.
//
// xenos_sample_positions: places the host's multisampling samples where the console's are, so depth
// written multisampled and tested again by later passes agrees. metal-driver/patches adds the
// option to the Metal renderer. An earlier game on the same engine lost triangles of character
// lighting without it; in this game's Prologue the picture looks the same with it on or off, and
// it is kept on as the console's behaviour.
//
// Call before the app initializes, so the driver sees it; options already in REX_METAL_OPTIONS
// are kept and come after, so they can override these.
inline void ConfigureShaders(bool background = kBackgroundByDefault) {
  std::string options = "--async_shader_compilation=";
  options += background ? "true" : "false";
  options += " --metal_prebuild_stored_pipelines=true "
             "--xenos_sample_positions=true";
  if (const char* given = std::getenv("REX_METAL_OPTIONS"); given && *given) {
    options += std::string(" ") + given;
  }
  setenv("REX_METAL_OPTIONS", options.c_str(), 1);
}

}  // namespace masseffect3
