// Exploring the world (port/include/port/explore_aids.h): the seven helpers' rows, and the corner map, drawn over the
// picture in the game's own look (port/settings/game_look.h; the rooms from area_maps.cpp). The game side is
// port/src/common/explore_aids_pc.c; the floor's marks port/src/aurora/explore_aids_aurora.c.
#include "port/area_maps.h"
#include "port/explore_aids.h"
#include "port/overlay_place.h"
#include "port/mode_hud.h"
#include "port/layout.h"
#include "port/pou.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <imgui.h>
#include "../game_look.h"
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

/// --- the corner map ---------------------------------------------------------------------------------------------
// Drawn in the game's own look (port/settings/game_look.h): the game's white window (msgWindow's frame, see-through
// as a field counter's), its font for the place's name and the rooms' numbers, the rooms as the game's small tiles (a
// key's face; Mario's the chosen tile's cream, with the status bar's own picture of his face on it), the ways between
// them in the window's ink, the ways not walked yet as the game's map dots. It stands under the room the status bar's
// rows take when the bar is open (port/hud.h), so it never moves with the bar's slide and never covers the coins, and
// under the modes' boxes (port/mode_hud.h).

const ImU32 kInk = IM_COL32(0, 0, 0, 255);
const ImU32 kFaint = IM_COL32(0, 0, 0, 90);
const ImU32 kTile = IM_COL32(0xFA, 0xF8, 0xF0, 255);   // a key's face (port/ui_kit.h PORT_UI_KEY)
const ImU32 kUnseen = IM_COL32(0xD8, 0xD4, 0xC8, 255); // a room a way leads to, not seen yet (solid: a way's line
                                                         // ends at its edge, never shows through it)
const ImU32 kHere = IM_COL32(0xFF, 0xE8, 0x90, 255);   // the chosen tile's cream (PORT_UI_CHOSEN)
const ImU32 kPipe = IM_COL32(0x1E, 0x8A, 0x2E, 255);   // (the kit's green)

// the exits' directions as steps on the grid (1 north, clockwise; area_maps.cpp's)
const float kDir[9][2] = {{1, 0}, {0, -1}, {0.7f, -0.7f}, {1, 0}, {0.7f, 0.7f}, {0, 1}, {-0.7f, 0.7f}, {-1, 0}, {-0.7f, -0.7f}};

ImU32 faded(ImU32 c, float a) {
  const unsigned alpha = static_cast<unsigned>(static_cast<float>((c >> IM_COL32_A_SHIFT) & 0xFF) * a);
  return (c & ~IM_COL32_A_MASK) | (std::min(alpha, 255u) << IM_COL32_A_SHIFT);
}

// a way not walked yet: round dots, spaced, as the game's maps draw a path
void dotted(ImDrawList* dl, ImVec2 a, ImVec2 b, ImU32 c, float r, float step) {
  const float dx = b.x - a.x, dy = b.y - a.y;
  const float len = std::sqrt(dx * dx + dy * dy);
  if (len < 1.f) {
    return;
  }
  for (float t = step * 0.5f; t < len; t += step) {
    dl->AddCircleFilled(ImVec2(a.x + dx * t / len, a.y + dy * t / len), r, c, 8);
  }
}

// with A ImU32 colours faded by the map's alpha
struct Pen {
  float a;
  ImU32 operator()(ImU32 c) const { return faded(c, a); }
};

void drawCorner(int pageOpen) {
  static float sAlpha = 0.f;
  static int sAway = 0;               // draws since it last could show (a short scene keeps it up)
  static PortAreaView sView;          // the last area shown (it fades out with it)
  static PortCornerRoom sRoom;
  static int sTold = 0;
  const int corner = portCornerMapCorner();
  if (corner == 0 || pageOpen || ImGui::GetCurrentContext() == nullptr) {
    sAlpha = 0.f;
    return;
  }
  PortCornerRoom room;
  const bool can = portCornerMapRoom(&room) != 0;
  if (can) {
    sAway = 0;
    sRoom = room;
    if (!portAreaMapBuild(nullptr, &sView)) {
      sView.roomCount = 0;
    }
  } else {
    sAway++;
  }
  const bool show = (can || sAway < 30) && sView.roomCount > 0;
  sAlpha += ((show ? 1.f : 0.f) - sAlpha) * 0.18f;
  if (sAlpha < 0.02f || sView.roomCount == 0) {
    return;
  }
  PortLayout l;
  if (!portLayoutGet(&l) || l.picW <= 0.f || l.picH <= 0.f) {
    return;
  }
  float inset[4] = {0.f, 0.f, 0.f, 0.f};
  portLayoutSafeInsets(inset);
  // a 2D unit of the game's (its picture is 480 of them high): the box 120 x 92 of them, under the HUD's open rows
  const float u = l.picH / 480.f;
  const float boxW = 120.f * u, boxH = 92.f * u;
  const float margin = 8.f * u;
  const float left = corner == 2 ? l.picX + l.picW * inset[0] + margin
                                 : l.picX + l.picW * (1.f - inset[2]) - margin - boxW;
  // (the box's span in the 2D units' x: what stands at the top over it, the status bar's rows open and the modes'
  // boxes, keeps the box under it)
  const float ux0 = (left - (l.picX + l.picW * 0.5f)) / u, ux1 = ux0 + boxW / u;
  const float under = std::max({portHudStatusRowsBottomOpen(), portModeHudBottomOver(ux0, ux1), inset[1]});
  const float top = l.picY + l.picH * under + margin;
  const ImVec2 p0(std::floor(left), std::floor(top)), p1(std::floor(left + boxW), std::floor(top + boxH));
  ImDrawList* dl = ImGui::GetForegroundDrawList();
  const Pen pen{sAlpha};
  gamelook::frame(dl, p0, p1, pen(IM_COL32(255, 255, 255, 0xF4)), 16.f * u); // (solid, as the game's windows)
  const float fs = 13.f * u; // the place's name in the game's font
  char here[8] = "";
  const PortAreaViewRoom* at = nullptr;
  for (int i = 0; i < sView.roomCount; i++) {
    if (sView.rooms[i].here) {
      at = &sView.rooms[i];
      std::snprintf(here, sizeof(here), "%s", sView.rooms[i].map);
    }
  }
  {
    const char* name = portAreaPlaceName(here[0] != '\0' ? here : sView.area);
    dl->PushClipRect(ImVec2(p0.x + 6.f * u, p0.y), ImVec2(p1.x - 6.f * u, p1.y), true);
    const float tw = gamelook::measure(fs, name).x;
    gamelook::text(dl, ImVec2(std::max(p0.x + 7.f * u, std::floor((p0.x + p1.x - tw) * 0.5f)), p0.y + 6.f * u), fs,
                   pen(kInk), name);
    dl->PopClipRect();
  }
  const float titleH = fs + 10.f * u;
  const ImVec2 m0(p0.x + 7.f * u, p0.y + titleH), m1(p1.x - 7.f * u, p1.y - 6.f * u);
  // the rooms shown: those visited, Mario's, and every room their ways lead to (not seen yet: faint);
  // at most two cells either side of Mario's, so a big area keeps its rooms readable
  bool shown[PORT_AREA_VIEW_ROOMS] = {};
  for (int i = 0; i < sView.roomCount && i < PORT_AREA_VIEW_ROOMS; i++) {
    shown[i] = sView.rooms[i].visited || sView.rooms[i].here;
  }
  for (int i = 0; i < sView.linkCount; i++) {
    const PortAreaViewLink& k = sView.links[i];
    if (k.b < 0) {
      continue;
    }
    const bool av = sView.rooms[k.a].visited || sView.rooms[k.a].here;
    const bool bv = sView.rooms[k.b].visited || sView.rooms[k.b].here;
    shown[k.a] = shown[k.a] || bv;
    shown[k.b] = shown[k.b] || av;
  }
  auto inReach = [&](const PortAreaViewRoom& r) {
    return at == nullptr || (std::abs(r.x - at->x) <= 2 && std::abs(r.y - at->y) <= 2);
  };
  int x0 = 1 << 20, x1 = -(1 << 20), y0 = 1 << 20, y1 = -(1 << 20);
  for (int i = 0; i < sView.roomCount; i++) {
    const PortAreaViewRoom& r = sView.rooms[i];
    if (shown[i] && inReach(r)) {
      x0 = std::min(x0, r.x), x1 = std::max(x1, r.x), y0 = std::min(y0, r.y), y1 = std::max(y1, r.y);
    }
  }
  if (x0 > x1) {
    x0 = x1 = at != nullptr ? at->x : 0;
    y0 = y1 = at != nullptr ? at->y : 0;
  }
  // the cells fill the map's space (a lone room no wider than half of it)
  const float mapW = m1.x - m0.x, mapH = m1.y - m0.y;
  const float cell = std::min({mapW / static_cast<float>(x1 - x0 + 1), mapH / static_cast<float>(y1 - y0 + 1),
                               mapW * 0.5f});
  const ImVec2 origin(m0.x + (mapW - cell * static_cast<float>(x1 - x0 + 1)) * 0.5f,
                      m0.y + (mapH - cell * static_cast<float>(y1 - y0 + 1)) * 0.5f);
  auto centre = [&](const PortAreaViewRoom& r) {
    return ImVec2(origin.x + (static_cast<float>(r.x - x0) + 0.5f) * cell,
                  origin.y + (static_cast<float>(r.y - y0) + 0.5f) * cell);
  };
  dl->PushClipRect(ImVec2(p0.x + 4.f * u, m0.y - 2.f * u), ImVec2(p1.x - 4.f * u, p1.y - 4.f * u), true);
  const float thick = std::max(1.5f * u, cell * 0.06f);
  const float dot = std::max(0.9f * u, cell * 0.035f);
  for (int i = 0; i < sView.linkCount; i++) {
    const PortAreaViewLink& k = sView.links[i];
    const PortAreaViewRoom& a = sView.rooms[k.a];
    if (!shown[k.a] || (!a.visited && !a.here && k.b < 0)) {
      continue;
    }
    const ImVec2 ca = centre(a);
    ImVec2 cb;
    if (k.b >= 0) {
      if (!shown[k.b]) {
        continue;
      }
      cb = centre(sView.rooms[k.b]);
    } else {
      // a way out of the area: a short stub ending in a small arrowhead
      const float* d = kDir[k.dir >= 0 && k.dir <= 8 ? k.dir : 0];
      cb = ImVec2(ca.x + d[0] * cell * 0.6f, ca.y + d[1] * cell * 0.6f);
      const float s = std::max(2.5f * u, cell * 0.09f);
      dl->AddTriangleFilled(ImVec2(cb.x + d[0] * s, cb.y + d[1] * s), ImVec2(cb.x - d[1] * s, cb.y + d[0] * s),
                            ImVec2(cb.x + d[1] * s, cb.y - d[0] * s), pen(k.taken ? kInk : kFaint));
    }
    if (k.taken) {
      dl->AddLine(ca, cb, pen(kInk), thick);
    } else {
      dotted(dl, ca, cb, pen(kFaint), dot, std::max(4.f * u, cell * 0.14f));
    }
  }
  // the other rooms: the game's small tiles (visited) or grey ones (a way leads there)
  const float card = cell * 0.7f;
  const float tileCurve = std::max(3.f * u, card * 0.22f);
  for (int i = 0; i < sView.roomCount; i++) {
    const PortAreaViewRoom& r = sView.rooms[i];
    if (!shown[i] || r.here) {
      continue;
    }
    const ImVec2 c = centre(r);
    const ImVec2 a(c.x - card * 0.5f, c.y - card * 0.4f), b(c.x + card * 0.5f, c.y + card * 0.4f);
    gamelook::frame(dl, a, b, pen(r.visited ? kTile : kUnseen), tileCurve);
    // (no room numbers: the game's own maps have none, and "03" means nothing to a player)
  }
  // Mario's room, the largest tile: the chosen cream, its ways out where they are, and Mario's face where he stands
  if (at != nullptr) {
    float cw = cell * 0.92f, ch = cell * 0.74f;
    const float w = sRoom.maxX - sRoom.minX, d = sRoom.maxZ - sRoom.minZ;
    if (sRoom.valid) {
      const float aspect = std::clamp(w / std::max(1.f, d), 0.6f, 2.2f);
      ch = cw / aspect;
      if (ch > cell * 0.92f) {
        ch = cell * 0.92f;
        cw = ch * aspect;
      }
    }
    const ImVec2 c = centre(*at);
    const ImVec2 a(c.x - cw * 0.5f, c.y - ch * 0.5f), b(c.x + cw * 0.5f, c.y + ch * 0.5f);
    gamelook::frame(dl, a, b, pen(kHere), std::max(4.f * u, std::min(cw, ch) * 0.2f));
    if (sRoom.valid) {
      const float pad = std::min(5.f * u, cw * 0.12f);
      auto onCard = [&](float x, float z) {
        return ImVec2(a.x + pad + (cw - 2.f * pad) * std::clamp((x - sRoom.minX) / std::max(1.f, w), 0.f, 1.f),
                      a.y + pad + (ch - 2.f * pad) * std::clamp((z - sRoom.minZ) / std::max(1.f, d), 0.f, 1.f));
      };
      const float er = std::clamp(cw * 0.05f, 1.6f * u, 2.6f * u);
      for (int i = 0; i < sRoom.exitCount; i++) {
        const ImVec2 e = onCard(sRoom.exits[i].x, sRoom.exits[i].z);
        const ImU32 col = sRoom.exits[i].kind == 2 ? kPipe : kInk;
        if (!sRoom.exits[i].open) {
          dl->AddCircle(e, er, pen(kFaint), 0, 1.f * u);
        } else if (sRoom.exits[i].taken) {
          dl->AddCircleFilled(e, er, pen(col));
        } else {
          dl->AddCircleFilled(e, er, pen(IM_COL32(255, 255, 255, 255)));
          dl->AddCircle(e, er, pen(col), 0, 1.f * u);
        }
      }
      // (Mario where he stands: the status bar's own picture of his face; steady, no pulse)
      const ImVec2 m = onCard(sRoom.marioX, sRoom.marioZ);
      int iw = 0, ih = 0;
      const ImTextureID face =
          gamelook::ready() ? gamelook::icon(portUiHudIcon(PORT_UI_HUD_MARIO), &iw, &ih) : ImTextureID{};
      const float fsz = std::clamp(std::min(cw, ch) * 0.55f, 10.f * u, 16.f * u);
      if (face != ImTextureID{} && iw > 0 && ih > 0) {
        const float big = static_cast<float>(std::max(iw, ih));
        const float fw = fsz * static_cast<float>(iw) / big, fh = fsz * static_cast<float>(ih) / big;
        dl->AddImage(face, ImVec2(std::floor(m.x - fw * 0.5f), std::floor(m.y - fh * 0.5f)),
                     ImVec2(std::floor(m.x - fw * 0.5f) + fw, std::floor(m.y - fh * 0.5f) + fh), ImVec2(0, 0),
                     ImVec2(1, 1), pen(IM_COL32(255, 255, 255, 255)));
      } else {
        dl->AddCircleFilled(m, er * 1.6f, pen(IM_COL32(255, 255, 255, 255)));
        dl->AddCircleFilled(m, er * 1.15f, pen(IM_COL32(0xD0, 0x20, 0x20, 255)));
      }
    }
  }
  dl->PopClipRect();
  if (sTold != corner) {
    sTold = corner;
    std::printf("[explore] corner map drawn: %s, %d rooms in %s\n", portAreaPlaceName(here), sView.roomCount,
                sView.area);
    std::fflush(stdout);
  }
  // a click or a tap on it: its Options (port/include/port/pou.h)
  portPouOfferPoints("corner_map", p0.x, p0.y, p1.x, p1.y);
}
// --- the rows ----------------------------------------------------------------------------------------------------

const bool sAdded = [] {
  static const char* const kCorners[] = {"Off", "Top right", "Top left"};
  portSettingsDeclare("landing_marker", 1, 0, 1);
  portSettingsDeclare("corner_map", 0, 0, 2);
  portSettingsDeclare("signposts", 1, 0, 1);
  portSettingsDeclare("partner_aids", 1, 0, 1);
  portSettingsDeclare("stay_beaten", 0, 0, 1);
  portSettingsDeclare("quick_moments", 0, 0, 1);
  portSettingsDeclare("quick_itemget", 1, 0, 1);
  portSettingsDeclare("quick_chest", 1, 0, 1);
  portSettingsDeclare("quick_saveblock", 1, 0, 1);
  portSettingsDeclare("quick_pipe", 1, 0, 1);
  portSettingsDeclare("wheel_abilities", 1, 0, 1);
  // Accessibility > Finding your way
  portSettingsAddToggle("Accessibility", "Landing marker",
                        "While Mario is in the air, a small paper dot on the floor under him shows where he comes "
                        "down.",
                        0, "landing_marker",
                        "landing marker dot shadow jump depth platform fall where land spring jump plane");
  portSettingsAddChoice("Accessibility", "Corner map",
                        "A small map of the area in a corner: the rooms you've been in, the ways between them, and "
                        "where Mario is in his room.",
                        0, "corner_map", kCorners, 3, "corner map minimap mini map area rooms where am i navigation");
  portSettingsAddToggle("Accessibility", "Signposts",
                        "Pipes and doors you've used show a small label saying where they lead while Mario is near.",
                        0, "signposts", "signposts signs labels pipes doors where leads exits sewers maze");
  portSettingsAddToggle("Accessibility", "Partner aids",
                        "Guides on the floor for partner moves that are hard to judge: Bobbery's fuse, Yoshi's "
                        "flutter, Flurrie's gust and Koops's shell.",
                        0, "partner_aids", "partner aids guides bobbery fuse yoshi flutter flurrie gust koops shell");
  // Adventure > Twists
  portSettingsAddToggle("Adventure", "Foes stay beaten",
                        "Field enemies you beat stay away for your next three visits to their room, instead of "
                        "coming back so soon. Story fights are never kept away.",
                        PORT_SETTING_CHANGES_PLAY | PORT_SETTING_CHANGES_SAVES, "stay_beaten",
                        "foes enemies stay beaten defeated respawn come back backtracking fights");
  // Helpers > Speed: one switch, its four moments in its panel
  portSettingsAddToggle("Helpers", "Quicker moments",
                        "Small waits the game repeats go by faster: Mario's item-get pose, chests opening, a Save "
                        "Block's jump and pipe trips.",
                        PORT_SETTING_CHANGES_PLAY, "quick_moments",
                        "quicker moments faster speed item get chest save block pipe waits");
  portSettingsAddToggle("Helpers", "Item-get pose", "Mario's pose as he gets an item, and its window opening.",
                        PORT_SETTING_CHANGES_PLAY, "quick_itemget", "quicker item get pose faster");
  portSettingsAddToggle("Helpers", "Chests", "A treasure chest's lid opening.", PORT_SETTING_CHANGES_PLAY,
                        "quick_chest", "quicker chest treasure open faster");
  portSettingsAddToggle("Helpers", "Save Block jump", "A Save Block's jump before the save.",
                        PORT_SETTING_CHANGES_PLAY, "quick_saveblock", "quicker save block jump faster");
  portSettingsAddToggle("Helpers", "Pipe trips", "Going down a pipe and coming out of the other.",
                        PORT_SETTING_CHANGES_PLAY, "quick_pipe", "quicker pipe trip faster warp");
  portSettingsSetInside("Item-get pose", "Quicker moments");
  portSettingsSetInside("Chests", "Quicker moments");
  portSettingsSetInside("Save Block jump", "Quicker moments");
  portSettingsSetInside("Pipe trips", "Quicker moments");
  // Controls: in the Partner wheel's panel
  portSettingsAddToggle("Controls", "Wheel abilities",
                        "On the partner wheel, point at a partner and press {X}: they come out and use their "
                        "ability at once.",
                        0, "wheel_abilities", "partner wheel ability abilities use x yoshi bobbery one move");
  portSettingsSetInside("Wheel abilities", "Partner wheel");
  portSettingsAddOverlay(drawCorner, nullptr);
  return true;
}();

} // namespace
