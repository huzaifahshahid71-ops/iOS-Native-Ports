// Paper Cut's own text, one size rule: the Dear ImGui side (port/include/port/text_scale.h).
#include "port/text_scale.h"
#include "port/large_text.h"
#include "port/layout.h"

#include <imgui.h>
#include <algorithm>

namespace {

float sWindowScale = 1.f; // this frame's window factor
float sMinPx = PORT_UI_TEXT_MIN_PX;
float sMaxPx = 1e6f;
float sDisplayW = 1280.f;

} // namespace

extern "C" void portUiTextFrame(void) {
  if (ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  const ImVec2 d = ImGui::GetIO().DisplaySize;
  if (d.x <= 0.f || d.y <= 0.f) {
    return;
  }
  sDisplayW = d.x;
  sWindowScale = std::min(d.y / 720.f, d.x / 960.f);
  const float mm = portLayoutPointsPerMm();
  sMinPx = std::max(PORT_UI_TEXT_MIN_PX, mm > 0.f ? PORT_UI_TEXT_MIN_MM * mm : 0.f);
  sMaxPx = std::min(d.x, d.y) / 12.f;
  PortLayout l;
  portUiGameTextPicture(portLayoutGet(&l) && l.picH > 0.f ? l.picH : 0.f, mm);
}

extern "C" float portUiWindowScale(void) {
  return sWindowScale;
}

extern "C" float portUiTextPx(float px) {
  const float user = portLargeTextScale();
  const float ratio = px / PORT_UI_TEXT_BASE_PX; // (a heading's 18 is 1.2, a note's 12 0.8)
  // the floor keeps the sizes' order (a note no smaller than 85 % of it) and follows Large text (a phone's
  // 14 points become 28 at 200 %); the ceiling gives way to it, so Large text always reads larger
  const float floor = sMinPx * std::max(ratio, 0.85f) * user;
  const float ceiling = sMaxPx * std::max(ratio, 1.f);
  return std::max(std::min(px * sWindowScale * user, ceiling), floor);
}

extern "C" float portUiTextK(void) {
  return portUiTextPx(PORT_UI_TEXT_BASE_PX) / PORT_UI_TEXT_BASE_PX;
}

extern "C" float portUiTextWrap(float want, float margin) {
  return std::max(1.f, std::min(want, sDisplayW - 2.f * margin));
}
