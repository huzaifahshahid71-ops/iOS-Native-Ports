// The performance overlay (settings: perf_overlay; port/include/port/display.h):
// a frame-time graph in the frame-rate overlay's corner (top left without it),
// under that overlay's line at the top, over it at the bottom. Bars: the time
// between presents (light) and the part of it spent computing and drawing
// (orange); lines at 60 and 120 Hz. Aurora times the GPU only in Tracy builds,
// so there is no GPU split.
//
// Drawn by the UI kit (port/include/port/ui_kit.h) in the game's look: a dark
// HUD window with the graph (one kit graph item for all its bars), its lines
// named in the game's font and, with timings, two outlined lines under it.
#include "port/display.h"
#include "port/menu_tap.h"
#include "port/pou.h"
#include "port/text_scale.h"
#include "port/settings.h"
#include "port/ui_kit.h"

#include "../launcher_style.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>

namespace {

void poster() {
  const int mode = portPerfOverlay();
  if (mode == 0) {
    return;
  }
  static float interval[PORT_PERF_SAMPLES], work[PORT_PERF_SAMPLES];
  const int n = std::min(portPerfSamples(interval, work, PORT_PERF_SAMPLES), int(PORT_UI_GRAPH_MAX));
  if (n < 2) {
    return;
  }
  // the timings: the mean, the slowest 1% and the spread (jitter) of the frame times
  char line1[96] = "", line2[96] = "";
  if (mode == 2) {
    float sum = 0.f, sumWork = 0.f;
    float sorted[PORT_PERF_SAMPLES];
    for (int i = 0; i < n; i++) {
      sum += interval[i];
      sumWork += work[i];
      sorted[i] = interval[i];
    }
    const float mean = sum / n;
    float var = 0.f;
    for (int i = 0; i < n; i++) {
      var += (interval[i] - mean) * (interval[i] - mean);
    }
    std::sort(sorted, sorted + n);
    const float p99 = sorted[std::min(n - 1, n * 99 / 100)];
    std::snprintf(line1, sizeof(line1), "%.2f ms  %.0f FPS  work %.2f ms", mean, mean > 0.f ? 1000.f / mean : 0.f,
                  sumWork / n);
    std::snprintf(line2, sizeof(line2), "1%% low %.1f ms  jitter %.2f ms", p99, std::sqrt(var / n));
  }
  // 0-50 ms on the graph, newest at the right (a graph not yet full starts part way across)
  // (its labels and lines bigger on a small screen and with Large text: the kit's read scale, port/ui_kit.h; the
  // graph with them, the box as wide as its widest line)
  const float k = portUiReadScale();
  constexpr float kTop = 50.f, kPad = 16.f;
  const float kW = 160.f * k, kH = 44.f * k, kMargin = 8.f * k, kLabel = 0.5f * k, kText = 0.55f * k;
  static unsigned char a[PORT_UI_GRAPH_MAX], b[PORT_UI_GRAPH_MAX];
  const auto level = [&](float ms) { return static_cast<unsigned char>(std::clamp(ms, 0.f, kTop) / kTop * 255.f + 0.5f); };
  for (int i = 0; i < n; i++) {
    a[i] = level(interval[i]);
    b[i] = level(work[i]);
  }
  const float labelW = portUiMeasure("120 Hz", kLabel) + 6.f * k;
  const float textH = line1[0] != '\0' ? 2.f * 24.f * kText + 4.f * k : 0.f;
  const float linesW = line1[0] != '\0' ? std::max(portUiMeasure(line1, kText), portUiMeasure(line2, kText)) : 0.f;
  const float boxW = std::max(kW + labelW, linesW) + 2.f * kMargin, boxH = kH + textH + 2.f * kMargin;
  // the frame-rate overlay's corner (1-4: TL TR BL BR) and its line's room there (settings_ui.cpp drawFps: 0.7)
  const PortSettings* s = portSettings();
  const int corner = s->fps != 0 ? s->fps : 1;
  const bool left = corner == 1 || corner == 3, top = corner <= 2;
  const float fpsLine = s->fps != 0 ? 24.f * 0.7f * k + 6.f : 0.f; // (drawFps's 0.7 x the read scale)
  if (top && portMenuOpen()) {
    return; // (a top corner's graph lay over the Start menu's tabs, J1 r60_ui sp_set_perf_overlay: away while it's up)
  }
  const float x = left ? -portUiSafeHalfWidth() + kPad : portUiSafeHalfWidth() - kPad - boxW;
  const float y = top ? portUiTopClearCorner(left, 8.f * k) - fpsLine : portUiSafeBottom() + kPad + fpsLine + boxH;
  portUiPostWindowKind("perf", PORT_UI_WIN_HUD, x, y, boxW, boxH, 0x303040FFu);
  // a click or a tap on it: the overlays' Options (port/include/port/pou.h). No button: it shows all the time, and
  // the field's buttons stay the field's
  portPouOffer("overlay", x, y, boxW, boxH, PORT_POU_NO_BUTTON);
  const float gx = x + kMargin, gy = y - kMargin;
  // the 60 and 120 Hz frame times marked, and named in the game's font
  for (const float hz : {60.f, 120.f}) {
    const float at = gy - kH + std::min(1000.f / hz, kTop) / kTop * kH;
    portUiPostFlat("perf", gx, at + 0.5f, kW, 1.f, 0xFFFFFF5Au, 0.f);
    portUiPostText("perf", gx + kW + 4.f * k, at + 12.f * kLabel, kLabel, 0xE6E6F0FFu, PORT_UI_LEFT, 0.f,
                   hz > 100.f ? "120 Hz" : "60 Hz");
  }
  const float bar = kW / PORT_PERF_SAMPLES;
  portUiPostGraph("perf", gx + kW - n * bar, gy, n * bar, kH, a, b, n, 0xC8DCFF96u, 0xFF963CD2u);
  if (line1[0] != '\0') {
    // its two lines in the game's font, outlined as the HUD's numbers
    portUiPostText("perf", gx, gy - kH - 2.f * k, kText, 0xFFFFFFF0u, PORT_UI_EDGE | PORT_UI_LEFT, 0.f, line1);
    portUiPostText("perf", gx, gy - kH - 2.f * k - 24.f * kText, kText, 0xFFFFFFF0u, PORT_UI_EDGE | PORT_UI_LEFT, 0.f,
                   line2);
  }
}

const bool sAdded = (portUiAddPoster(poster), true); // (posted in the game's frame)

} // namespace
