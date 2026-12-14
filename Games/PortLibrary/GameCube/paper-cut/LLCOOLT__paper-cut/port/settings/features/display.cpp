// The v0.2 display options' controls (Display tab): their settings are
// declared where they apply (port/src/aurora/widescreen_aurora.c, hud_aurora.c,
// display_aurora.c; port/include/port/display.h). Off or as before by default.
#include "port/settings.h"
#include "port/tr.h"
#include "port/display.h"
#include "port/pause_forms.h"
#include "port/widescreen.h"
#include <imgui.h>

#include <algorithm>
#include <cstdio>

namespace {

constexpr const char* kAspects[] = {"Follow Widescreen", "4:3", "16:9", "16:10 (Steam Deck)",
                                    "21:9 (ultrawide)", "32:9 (super ultrawide)", "The window's"};
constexpr const char* kAspectMax[] = {"No limit", "16:9", "21:9"};
constexpr const char* kAniso[] = {"Off (the game's)", "2x", "4x", "8x", "16x"};
constexpr const char* kLodBias[] = {"The game's", "Sharper", "Sharper still", "Sharpest",
                                    "Softer"};
constexpr const char* kSupersample[] = {"Off", "2x", "3x", "4x"};
constexpr const char* kPost[] = {"Off", "CRT", "Paper grain", "Sharpen", "Cut-paper outline", "Folding light"};
constexpr const char* kPerf[] = {"Off", "Frame-time graph", "Graph and timings"};

// HDR output: the switch and its two sliders, greyed out (with why) where the display or the graphics
// backend cannot show HDR; a switch left on from elsewhere can still be turned off
void hdrSection(int) {
  int* on = portSettingsFind("hdr");
  int* white = portSettingsFind("hdr_paper_white");
  int* boost = portSettingsFind("hdr_boost");
  if (on == nullptr || white == nullptr || boost == nullptr) {
    return;
  }
  const bool supported = portHdrSupported() != 0;
  bool edited = false;
  ImGui::BeginDisabled(!supported && *on == 0);
  bool v = *on != 0;
  if (ImGui::Checkbox(portTrLabel("HDR output"), &v)) {
    *on = v ? 1 : 0;
    edited = true;
  }
  ImGui::EndDisabled();
  ImGui::BeginDisabled(!supported || *on == 0);
  // the value follows the slider as it moves (portDisplayFrame gives it to Aurora); saved when let go
  ImGui::SliderInt(portTrLabel("Paper white"), white, 80, 400, "%d nits");
  edited |= ImGui::IsItemDeactivatedAfterEdit();
  ImGui::SliderInt(portTrLabel("Highlight boost"), boost, 0, 50, "+%d%%");
  edited |= ImGui::IsItemDeactivatedAfterEdit();
  ImGui::EndDisabled();
  if (!supported) {
    ImGui::TextDisabled("%s", portTr("Not available here."));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", portTr("Needs a display with HDR turned on (on Windows: Settings, System, Display, Use HDR) and "
                       "the Direct3D or Metal graphics backend. Vulkan and OpenGL, as on Linux and Android, show "
                       "SDR only."));
    ImGui::PopStyleColor();
  } else if (portHdrActive()) {
    ImGui::TextDisabled("%s", portTr("Showing in HDR."));
  }
  if (edited) {
    portSettingsSave();
    portHdrApply();
  }
}

// The Start menu's form (port/include/port/pause_forms.h): the switch and its two numbers, dimmed as the page has them
enum { kHdrOn, kHdrWhite, kHdrBoost };

int hdrRows(PortPauseRow* out, int max) {
  int* on = portSettingsFind("hdr");
  int* white = portSettingsFind("hdr_paper_white");
  int* boost = portSettingsFind("hdr_boost");
  if (on == nullptr || white == nullptr || boost == nullptr || max < 3) {
    return 0;
  }
  const bool supported = portHdrSupported() != 0;
  const char* why = supported ? (portHdrActive() ? "Showing in HDR." : "On an HDR display, the picture at the brightness you choose for white.")
                              : "Not available here: needs a display with HDR turned on and the Direct3D or Metal graphics backend.";
  out[0] = portPauseRow("HDR output", why, *on ? "On" : "Off", kHdrOn, !supported && *on == 0 ? PORT_PAUSE_ROW_DIM : 0);
  const unsigned dim = !supported || *on == 0 ? PORT_PAUSE_ROW_DIM : 0;
  out[1] = portPauseRow("Paper white", "How bright white is, in nits: left and right change it.", nullptr, kHdrWhite, dim);
  std::snprintf(out[1].value, sizeof(out[1].value), portTrGame("%d nits"), *white);
  out[2] = portPauseRow("Highlight boost", "The brightest highlights a little brighter still.", nullptr, kHdrBoost, dim);
  std::snprintf(out[2].value, sizeof(out[2].value), "+%d%%", *boost);
  return 3;
}

const char* hdrAct(int id, int dir) {
  int* on = portSettingsFind("hdr");
  int* white = portSettingsFind("hdr_paper_white");
  int* boost = portSettingsFind("hdr_boost");
  if (on == nullptr || white == nullptr || boost == nullptr) {
    return nullptr;
  }
  const bool supported = portHdrSupported() != 0;
  if (id == kHdrOn) {
    if (!supported && *on == 0) {
      return "Not available here.";
    }
    *on = !*on;
  } else if (!supported || *on == 0) {
    return supported ? "Turn on HDR output first." : "Not available here.";
  } else if (id == kHdrWhite) {
    *white = std::clamp(*white + (dir < 0 ? -20 : 20), 80, 400);
  } else {
    *boost = std::clamp(*boost + (dir < 0 ? -5 : 5), 0, 50);
  }
  portSettingsSave();
  portHdrApply();
  return nullptr;
}

const PortPauseForm kHdrForm = {"Display", "HDR output", hdrRows, hdrAct, PORT_PAUSE_FORM_OWN};

const bool sAdded = [] {
  // declared here too, at start, with their defaults, so the launcher's Settings tab has them before
  // the game first draws (where they apply declares them again: one value)
  portSettingsDeclare("aspect_ratio", PORT_ASPECT_SWITCH, 0, PORT_ASPECT_WINDOW);
  portSettingsDeclare("aspect_max", 0, 0, 2);
  portSettingsDeclare("aspect_scene_limits", 1, 0, 1);
  portSettingsDeclare("hud_scale", 100, 50, 150);
  portSettingsDeclare("text_scale", 100, 100, 150);
  portSettingsDeclare("aniso", PORT_ANISO_DEFAULT, 0, 4);
  portSettingsDeclare("lod_bias", PORT_LOD_GAME, 0, PORT_LOD_COUNT - 1);
  portSettingsDeclare("texture_upscale", 0, 0, 2);
  portSettingsDeclare("supersample", 0, 0, 3);
  portSettingsDeclare("post_filter", 0, 0, 5);
  portSettingsDeclare("vrr", 0, 0, 1);
  portSettingsDeclare("perf_overlay", 0, 0, 2);
  portSettingsDeclare("hdr", 0, 0, 1);
  portSettingsDeclare("hdr_paper_white", 200, 80, 400);
  portSettingsDeclare("hdr_boost", 0, 0, 50);
  portSettingsAddChoice("Display", "Aspect ratio",
                        "Wider shows more of the sides of each scene; much of the game was built for 4:3, so rooms "
                        "and scenes can end before the screen's edges.",
                        0, "aspect_ratio", kAspects, 7, "ultrawide 21:9 32:9 16:10 steam deck widescreen");
  portSettingsAddChoice("Display", "Widest picture",
                        "The widest the picture gets; past it, wider screens show bars at the sides.", 0, "aspect_max",
                        kAspectMax, 3, "ultrawide limit clamp pillarbox");
  // port/src/aurora/widescreen_aurora.c
  portSettingsAddToggle("Display", "Bars where a scene ends",
                        "Where a room's or battle's scenery ends before a wide screen's edges, bars cover the empty "
                        "space past it.",
                        0, "aspect_scene_limits", "ultrawide room void black edges pillarbox battle");
  portSettingsAddSlider("Interface", "HUD size",
                        "The status bar, message windows and battle menus, larger or smaller than the game's. The "
                        "status bar grows only while it fits the screen's width (little in 4:3). The Start "
                        "menu keeps its size.",
                        0,
                        "hud_scale", 50, 150, "%d%%", "hud scale ui interface status bar text size");
  // port/src/aurora/hud_aurora.c
  portSettingsAddChoice("Graphics", "Anisotropic filtering", "Textures seen at an angle (floors, paths) stay sharp.", 0,
                        "aniso", kAniso, 5, "aniso texture filtering af");
  portSettingsAddChoice("Graphics", "Texture detail",
                        "How sharp textures look in the distance; sharper can shimmer as the camera moves.", 0,
                        "lod_bias", kLodBias, 5, "lod bias mipmap texture sharp");
  // port/src/aurora/upscale_aurora.c: Texture upscaling (texture_upscale) is the HD textures row's "Sharper as they
  // load" (hd_textures.cpp, settings merge 6)
  portSettingsAddChoice("Graphics", "Supersampling",
                        "Draws the picture several times larger than the window and shrinks it: smoother edges, "
                        "much more work for the graphics card.",
                        0, "supersample", kSupersample, 4, "ssaa anti-aliasing downsample resolution");
  portSettingsAddChoice("Graphics", "Picture filter",
                        "An effect over the whole picture. CRT: an old TV's scan lines. Paper grain: paper fibres "
                        "over it, a little warmer. Sharpen: crisper edges. Cut-paper outline: an ink line and a pale "
                        "cut edge round each shape, as pieces of paper laid on each other. Folding light: the picture "
                        "on a folded sheet, a slow light moving across its panels.",
                        0, "post_filter", kPost, 6,
                        "crt scanlines paper grain sharpen post-processing shader cut paper outline ink fold "
                        "folding light crease");
  // Paper grain's strength (display_aurora.c: Aurora's post filter, patch 0104), shown while it is the filter
  portSettingsDeclare("paper_grain", 100, 10, 250);
  portSettingsAddSlider("Graphics", "Grain",
                        "How strong Paper grain is: low, a whisper of fibres; high, a thick page with coarser "
                        "fibres and a warmer tint. 100% is as it always was.",
                        0, "paper_grain", 10, 250, "%d%%", "paper grain strength fibres texture page filter amount");
  portSettingsSetShown("paper_grain", [] {
    const int* filter = portSettingsFind("post_filter");
    return filter != nullptr && *filter == 2 ? 1 : 0;
  });
  portSettingsAddToggle("Display", "Variable refresh rate",
                        "For G-Sync and FreeSync screens: each frame shows as soon as it's ready, for less delay. "
                        "Other screens may tear. Best with Frame rate on the display's rate.",
                        0, "vrr", "vrr gsync freesync adaptive sync tearing pacing");
  portSettingsAddSection("Display", "HDR output",
                         "On an HDR display, the picture at the brightness you choose for white (paper white), "
                         "with the brightest highlights optionally a little brighter. The game itself is SDR; this "
                         "does not add detail it does not have.",
                         0, hdrSection, "hdr high dynamic range nits brightness paper white edr scrgb hdr10");
  portPauseAddForm(&kHdrForm);
  portSettingsAddChoice("Interface", "Performance overlay",
                        "A graph of how long each frame takes, to spot stutters, with the exact times if you want "
                        "them.",
                        0, "perf_overlay", kPerf, 3, "frame time graph pacing stutter performance fps");
  return true;
}();

} // namespace
