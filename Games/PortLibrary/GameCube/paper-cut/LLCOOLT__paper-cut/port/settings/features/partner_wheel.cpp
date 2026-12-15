// The partner wheel (port/include/port/gameplus.h): hold the quick-swap
// control (V, the left stick pressed in, or the on-screen swap button) and a
// ring of the partners who have joined opens in the field; point at one (a
// stick, the movement keys, the mouse, or the finger dragged from the button)
// and let go to switch to them. A quick tap is still the quick swap.
//
// The choice goes into the controller's input as the second screen's partner
// tap (port/include/port/companion.h): online lockstep and replays carry it
// like any input, and the field takes it where the Start menu could open, as
// it takes every partner switch. While the wheel is open the stick chooses
// instead of walking (portPartnerWheelPad, before online's exchange). The
// ring is drawn by the game in its own look (port/ui_kit.h: windows with the
// partners' faces, the game's font; the kit keeps the random numbers).
#include "port/alone.h"
#include "port/bindings.h"
#include "port/text_scale.h"
#include "port/companion.h"
#include "port/explore_aids.h"
#include "port/gameplus.h"
#include "port/layout.h"
#include "port/luigi.h"
#include "port/members.h"
#include "port/pm64.h"
#include "port/pou.h"
#include "port/remake_partywheel.h"
#include "port/wheel_options.h"
#include "port/wheel_preview.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/superluigi.h"
#include "port/tr.h"
#include "port/ui_kit.h"
extern "C" {
#include "port/screen_live.h"
}
#include <SDL3/SDL.h>
#include <aurora/aurora.h>
#include <dolphin/os.h>
#include <dolphin/pad.h>
#include <imgui.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <iterator>

extern "C" int portPlayerMenuWheelPick(int id); // port/include/port/player_menu.h (C, no C++ guard)
extern "C" int portPlayerMenuWheelField(void);
extern "C" int psndSFXOn(const char* name);     // pmario_sound.h (C, no C++ guard)
extern "C" long long portLockstepClock(void);  // os_time_aurora.c (port/platform.h, C only)

namespace {

constexpr Uint64 kHoldMs = 250; // held this long: the wheel, not a quick swap
constexpr float kPi = 3.14159265f;

int* sOn; // partner_wheel

struct Wheel {
  bool down = false;    // the control is held
  bool open = false;    // the ring is up
  Uint64 since = 0;     // held since
  int choice = 0;       // the partner pointed at (0 none)
  float mouseX = 0.f, mouseY = 0.f; // where the mouse was as it opened
  bool touchSet = false;
  float touchX0 = 0.f, touchY0 = 0.f, touchX = 0.f, touchY = 0.f; // the finger's drag
  bool told = false; // this hold's "can't open" said (once a hold)
  int port = 0;      // the player who holds it (0-3): its stick points, its walk is the one stilled
  int set = PORT_WHEEL_SET_TTYD; // the game whose partners it shows (X: the next; kept from one opening to the next)
  int presses = 0;               // gPortPartnerWheelSetPresses taken
  // Options on the wheel (port/include/port/wheel_options.h): Y, or a click or a tap on its prompt
  int optionPresses = 0;   // gPortPartnerWheelOptionsPresses taken
  bool optionsAsk = false; // the prompt clicked or tapped
  bool options = false;    // the prompt is drawn: its box in window points (left, top, right, bottom)
  float optionsBox[4] = {0.f, 0.f, 0.f, 0.f};
  bool spent = false; // this hold opened Options: the ring stays shut until the control is let go
  // Wheel abilities (port/include/port/explore_aids.h): the "{X} Use" prompt drawn (its box in window points), a
  // click or a tap on it asked
  bool ability = false;
  float abilityBox[4] = {0.f, 0.f, 0.f, 0.f};
  bool abilityAsk = false;
  // the games' pills (the game shown, and X with the next game's): drawn, their box in window points, clicked or tapped
  bool setPills = false;
  float setBox[4] = {0.f, 0.f, 0.f, 0.f};
  bool setAsk = false;
  int openFrames = 0; // drawn frames since it opened (the remake ring's opening)
  int lastChoice = 0; // the one pointed at last frame (the cursor sound as it moves)
  // the GameCube ring's motion (drawRing)
  Uint64 openedAt = 0;  // it opened (its eased opening)
  Uint64 lastDraw = 0;  // the last drawn frame (the faces' easing)
  Uint64 choiceAt = 0;  // the one pointed at was first pointed at (its grow's log)
  int grownLogged = 0;  // the last whose full grow was logged
  bool closing = false; // let go: easing shut over kCloseMs from closeAt, the one picked (pick) popping
  Uint64 closeAt = 0;
  int pick = 0;
  int closeIds[7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS + PORT_SL_FRIENDS] = {};
  int closeN = 0, closeCurrent = 0;
  // the preview beside Mario: the one shown (since shownAt), the one fading out, the last that had none (logged)
  int shown = 0, faded = 0, noPreview = 0;
  Uint64 shownAt = 0;
} sWheel;

// the wheel's games in turn, in the Start menu Party tab's order and names (src/window/win_party.c's strip):
// Thousand-Year Door, Paper Mario 64, Super Paper Mario (the Pixls); only the ones with someone in them now
const char* kSetHint[PORT_WHEEL_SETS] = {"{X} Thousand-Year Door", "{X} Paper Mario 64",
                                         "{X} Super Paper Mario", "{X} Luigi's partners"};
const char* kSetName[PORT_WHEEL_SETS] = {"Thousand-Year Door", "Paper Mario 64", "Super Paper Mario", "Luigi's partners"};
// a set's ring: its partners (partner_wheel_pc.c), and on the Thousand-Year Door's, last, Alone (port/alone.h: the
// partner out rests, Mario goes on alone; the one "out" while he is)
int wheelSetList(int set, int* ids, int max, int* current) {
  int n = portPartnerWheelSetList(set, ids, max, current);
  if (set == PORT_WHEEL_SET_TTYD && n < max && portAloneOffered()) {
    ids[n++] = PORT_ALONE_WHEEL_ID;
    if (portAloneOn()) {
      *current = PORT_ALONE_WHEEL_ID;
    }
  }
  return n;
}
int setCount(int set) {
  int ids[7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS + PORT_SL_FRIENDS], current = 0;
  return wheelSetList(set, ids, 7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS + PORT_SL_FRIENDS, &current);
}
// the next set after set with someone in it (set itself when it's the only one; -1 none)
int nextSet(int set) {
  for (int k = 1; k <= PORT_WHEEL_SETS; k++) {
    const int s = (set + k) % PORT_WHEEL_SETS;
    if (setCount(s) > 0) {
      return s;
    }
  }
  return -1;
}

// a partner's name in the game's encoding, for the ring's tiles (drawn in the game's font). (A UTF-8 name put in
// as it is drew the JP release's font's replacement glyph for every byte: tre_t1_ja ac_auto_pm64_*, Sushie's.)
const char* partnerGameName(int id) {
  if (id == PORT_ALONE_WHEEL_ID) {
    return portUiGameText("Alone"); // (Mario alone: port/alone.h)
  }
  static const char* const kNames[8] = {"", "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian", "Ms. Mowz"};
  if (id > PM64_WHEEL_BASE && id < PM64_WHEEL_BASE + PM64_PARTNER_COUNT) {
    // a Paper Mario 64 partner (port/include/port/pm64.h): Shift-JIS on the JP release, else Latin-1
    return portPm64PartnerGameName(id - PM64_WHEEL_BASE);
  }
  if (id > LUIGI_WHEEL_BASE && id < LUIGI_WHEEL_BASE + PORT_SL_FRIENDS) {
    return portUiGameFormat("%s", portMemberGameName(portMemberOfLuigi(id - LUIGI_WHEEL_BASE)));
  }
  if (id > PORT_PIXL_WHEEL_BASE && id <= PORT_PIXL_WHEEL_BASE + PORT_SPM_PIXLS) {
    // a Super Paper Mario Pixl (port/include/port/spm.h): the linked disc's own text
    return portUiGameFormat("%s", portSpmPixlName(id - PORT_PIXL_WHEEL_BASE));
  }
  if (id == 4) {
    return portUiGameFormat("%s", portSpmPartnerName(4)); // (Yoshi: the name the player gave him)
  }
  return id >= 1 && id <= 7 ? portUiGameText(kNames[id]) : "";
}

// a stick of the opener's controller held over the dead zone: its direction (screen axes, y down). Only that
// port's: another player's stick, walking their own character, never points this wheel (before, the first
// stick SDL listed did, player 2's walking one included)
bool stickDirection(int port, float* dx, float* dy) {
  const s32 index = PADGetIndexForPort(static_cast<u32>(port));
  SDL_Gamepad* const pad = index >= 0 ? PADGetSDLGamepadForIndex(static_cast<u32>(index)) : nullptr;
  if (pad == nullptr) {
    return false;
  }
  const SDL_GamepadAxis kAxes[2][2] = {{SDL_GAMEPAD_AXIS_LEFTX, SDL_GAMEPAD_AXIS_LEFTY},
                                        {SDL_GAMEPAD_AXIS_RIGHTX, SDL_GAMEPAD_AXIS_RIGHTY}};
  for (const auto& a : kAxes) {
    const float x = SDL_GetGamepadAxis(pad, a[0]) / 32767.f, y = SDL_GetGamepadAxis(pad, a[1]) / 32767.f;
    if (x * x + y * y > 0.25f) {
      *dx = x;
      *dy = y;
      return true;
    }
  }
  return false;
}

// the player whose quick-swap control is held (-1 none): ports 0-3, each its own controller (the keyboard its
// seat's); one held on no seated controller is player 1's, as before
int heldPort() {
  for (int p = 0; p < 4; p++) {
    if (portBindingsHeldOn(PORT_BIND_QUICK_SWAP, p)) {
      return p;
    }
  }
  return portBindingsHeld(PORT_BIND_QUICK_SWAP) ? 0 : -1;
}

// the movement keys: the stick's as the player bound them (WASD and the arrows by default; a player who moved the
// stick to other keys points the wheel with those, not with keys that may be something else of theirs now)
bool keyDirection(float* dx, float* dy) {
  auto held = [](int row) { return portBindingsGameRowKeyHeld(row) != 0 ? 1.f : 0.f; };
  const float x = held(PORT_GAME_ROW_STICK_RIGHT) - held(PORT_GAME_ROW_STICK_LEFT);
  const float y = held(PORT_GAME_ROW_STICK_DOWN) - held(PORT_GAME_ROW_STICK_UP);
  *dx = x;
  *dy = y;
  return x != 0.f || y != 0.f;
}

// the GameCube look's ring in motion (with Remake menus off; the remake's ring keeps its own layouts' motion):
// opening, it grows out from a little inside its place and settles, eased out as the game's windows open; the face
// pointed at grows (eased, about 150 ms) over a soft glow; let go, the ring eases shut a little and fades while the
// one picked pops and settles
constexpr Uint64 kOpenMs = 220;  // the opening's ease
constexpr Uint64 kCloseMs = 220; // the shutting's
constexpr float kGrowMs = 45.f;  // a face's grow toward the one pointed at: its time constant (95% in ~140 ms)
constexpr float kGrowBy = 0.26f; // the one pointed at, that much bigger at full grow
constexpr Uint64 kPreviewMs = 170; // the preview's fade from one partner to the next
constexpr unsigned kGlow = 0xFFE080D8u; // the glow's tint: the gold tile's, warm
constexpr int kMaxIds = 7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS;
float sGrow[64]; // each wheel id's grow, 0..1

// the motion's clock in ms: the game's own (virtual under $TTYD_FAST and in replays, so a capture shows the motion
// at its speed; real otherwise), never slowed or sped with the game's speed
Uint64 uiMs() {
  return static_cast<Uint64>(portLockstepClock() / (OS_TIMER_CLOCK / 1000));
}

float easeOut(float t) {
  t = std::clamp(t, 0.f, 1.f);
  return 1.f - (1.f - t) * (1.f - t) * (1.f - t);
}
float easeInOut(float t) {
  t = std::clamp(t, 0.f, 1.f);
  return t * t * (3.f - 2.f * t);
}

// the preview let go (its models freed)
void endPreview() {
  portWheelPreviewRelease();
  sWheel.shown = 0;
  sWheel.faded = 0;
}

void close() {
  sWheel.open = false;
  sWheel.choice = 0;
  sWheel.touchSet = false;
  sWheel.options = false;
  sWheel.optionsAsk = false;
  gPortPartnerWheelOpen = 0;
  if (!sWheel.closing) {
    endPreview();
  }
}

// the preview (port/include/port/wheel_preview.h): the one pointed at, small beside Mario in the ring's middle on the
// side away from the partner out, fading from one to the next; none for the one out already (standing there) or one
// whose set has no model of them. inner: the ring's open middle's radius across (2D units)
void preview(int choice, int current, bool live, float fade, float inner, Uint64 now) {
  portWheelPreviewArm();
  if (live) {
    const int target =
        choice > 0 && choice != current && choice != PORT_ALONE_WHEEL_ID && portWheelPreviewCan(choice) ? choice : 0;
    if (target != sWheel.shown) {
      sWheel.faded = sWheel.shown;
      sWheel.shown = target;
      sWheel.shownAt = now;
      if (target > 0) {
        std::printf("[wheel] preview: %d shown beside Mario\n", target);
        std::fflush(stdout);
      }
    }
    if (choice > 0 && choice != current && choice != PORT_ALONE_WHEEL_ID && target == 0 && sWheel.noPreview != choice) {
      sWheel.noPreview = choice;
      std::printf("[wheel] preview: %d none (no model of it in its set)\n", choice);
      std::fflush(stdout);
    }
  }
  float mx = 0.f, foot = 0.f, k = 0.f;
  int side = 1;
  if ((sWheel.shown == 0 && sWheel.faded == 0) || !portWheelPreviewSpot(&mx, &foot, &k, &side)) {
    return;
  }
  // (a little smaller than in the field, beside his feet; never past the ring's middle)
  const float sc = k * 0.78f;
  float px = mx + static_cast<float>(side) * 36.f * k;
  const float edge = std::max(inner - 18.f * k, 0.f);
  px = std::clamp(px, -edge, edge);
  const float t = easeInOut(static_cast<float>(now - sWheel.shownAt) / static_cast<float>(kPreviewMs));
  if (sWheel.faded > 0 && t < 1.f) {
    portUiPostModel("partnerwheel", sWheel.faded, px, foot, sc, (1.f - t) * fade, side);
  }
  if (sWheel.shown > 0) {
    portUiPostModel("partnerwheel", sWheel.shown, px, foot, sc, t * fade, side);
  }
}

// The ring drawn by the game (port/ui_kit.h; 2D units, y up, about the picture's middle): ids its partners (n), current
// the one out now, choice the one pointed at; live: open (else the GameCube ring shutting after a let-go, sWheel.pick
// the one picked). Each partner a small window with their face from the battle menu (a Paper Mario 64 partner: his own
// face from the ROM, as the battle menu's partner list shows it; the name only when the ROM's face can't be made), the
// one pointed at bigger and gold, the one out now light blue; the ring opens as the game's windows do
void drawRing(const int* ids, int n, int current, int choice, bool live, bool logGeom) {
  PortLayout l;
  if (n <= 0 || !portLayoutGet(&l) || l.picW <= 0.f || ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  const float radius = std::min(l.picW, l.picH) * 0.3f;
  PortRemakePartyWheelGeom rg{};
  const bool remake = portRemakePartyWheelOn() && portRemakePartyWheelGeom(&rg);
  const Uint64 now = uiMs();
  // the GameCube ring's motion (none on the remake's: its layouts' In animation is its opening)
  const float dt = sWheel.lastDraw != 0 ? std::clamp(static_cast<float>(now - sWheel.lastDraw), 0.f, 100.f) : 16.f;
  sWheel.lastDraw = now;
  float ringK = 1.f, fade = 1.f, closeT = 0.f;
  if (!remake && live) {
    ringK = 0.86f + 0.14f * easeOut(static_cast<float>(now - sWheel.openedAt) / static_cast<float>(kOpenMs));
  } else if (!remake) {
    closeT = std::clamp(static_cast<float>(now - sWheel.closeAt) / static_cast<float>(kCloseMs), 0.f, 1.f);
    ringK = 1.f - 0.1f * easeInOut(closeT);
    fade = 1.f - easeInOut(closeT);
  }
  {
    // each face eased toward its size (the one pointed at: grown)
    const float k = 1.f - std::exp(-dt / kGrowMs);
    for (int i = 0; i < n; i++) {
      if (ids[i] > 0 && ids[i] < 64) {
        sGrow[ids[i]] += ((ids[i] == choice ? 1.f : 0.f) - sGrow[ids[i]]) * k;
      }
    }
    if (live && !remake && choice > 0 && choice < 64 && sGrow[choice] >= 0.95f && sWheel.grownLogged != choice) {
      sWheel.grownLogged = choice;
      std::printf("[wheel] grow: %d pointed at, grown in %u ms\n", choice,
                  static_cast<unsigned>(now - sWheel.choiceAt));
      std::fflush(stdout);
    }
  }
  const float toX = 2.f * portUiHalfWidth() / l.picW, toY = 480.f / l.picH;
  const bool wide = n > 8; // (the Paper Mario 64 partners too: up to 14, a wider ring)
  float ring = (wide ? std::min(l.picW, l.picH) * 0.38f : radius) * toY;
  if (wide) {
    // (its top tile under the HUD's rows, never over them: 14 Pixls' ring put the top one under the HP and FP bar;
    // a tile's half with its grow is about 32, and never so small a ring its tiles don't fit)
    ring = std::min(ring, std::max(120.f, portUiTopClear(8.f) - 32.f));
  }
  // the remake's ring: its layout's ellipse at the wheel's width (k: 2D units a remake unit), so it is pointed at
  // as the wheel's own; up and down its ellipse's height
  const float rk = remake ? ring / rg.rx : 0.f, ringY = remake ? rg.ry * rk : ring;
  // the wheel's own tiles (also on the remake's ring, for a partner the remake has no face of); slot: a face's
  const float tile = std::min(wide ? 50.f : 60.f, 2.f * ring * std::sin(kPi / n) - 8.f);
  float slot = tile;
  float grow = 1.18f; // the one pointed at, that much bigger
  if (remake) {
    // a face at the remake's size, never touching its neighbours (the ellipse's nearest two places apart); the one
    // pointed at grows as the remake's Select does, short of covering the next ones
    float gap = 1e9f;
    for (int i = 0; i < n; i++) {
      const float a0 = -kPi * 0.5f + 2.f * kPi * i / n, a1 = -kPi * 0.5f + 2.f * kPi * (i + 1) / n;
      gap = std::min(gap, std::hypot((std::cos(a1) - std::cos(a0)) * ring * (toX / toY),
                                     (std::sin(a1) - std::sin(a0)) * ringY));
    }
    slot = std::min(rg.face * rk, gap - 6.f);
    grow = std::min(rg.faceChosen / rg.face, 1.4f);
  }
  if (logGeom) {
    std::printf("[wheel] test: ring %.0f, slot %.0f (%s)%s\n", ring, slot, slot >= 30.f ? "fits" : "TOO SMALL",
                remake ? ", the remake's ring" : "");
    std::fflush(stdout);
  }
  // slot i's middle and its size as drawn
  auto place = [&](int i, float* x, float* y) {
    const float a = -kPi * 0.5f + 2.f * kPi * i / n;
    *x = std::cos(a) * ring * (toX / toY) * ringK;
    *y = -std::sin(a) * ringY * ringK;
  };
  // the remake's face of slot i (-1: none, the wheel's own tile: one the remake and the player's files have no face of)
  auto faceOf = [&](int i, bool smile) { return remake ? portRemakePartyWheelFace(ids[i], smile ? 1 : 0) : -1; };
  // a slot's size for the layout of the words about the ring (the pointed one's full grow: they don't move as it grows)
  auto sizeOf = [&](int i) {
    const bool chosen = ids[i] == choice;
    return faceOf(i, chosen) >= 0 ? slot * (chosen ? grow : 1.f) : tile * (chosen ? 1.18f : 1.f);
  };
  // as drawn: on the GameCube ring each tile at its eased grow, the one picked popping as the ring shuts
  auto drawnSize = [&](int i) {
    const int id = ids[i];
    if (remake || faceOf(i, id == choice) >= 0) {
      return sizeOf(i);
    }
    float s = tile * (1.f + kGrowBy * (id > 0 && id < 64 ? sGrow[id] : 0.f));
    if (!live && id == sWheel.pick) {
      s *= 1.f + 0.16f * std::sin(kPi * std::min(closeT / 0.55f, 1.f));
    }
    return s;
  };
  // the name tiles' (a partner with no face to show) one size, the longest name's in a tile, so they don't
  // come out in as many sizes as names (pm64_field_goombario)
  float nameScale = 0.5f;
  for (int i = 0; i < n; i++) {
    const float w = portUiPartnerIcon(ids[i]) < 0 ? portUiMeasure(partnerGameName(ids[i]), 1.f) : 0.f;
    if (w > 0.f && w * nameScale > tile - 8.f) {
      nameScale = (tile - 8.f) / w;
    }
  }
  nameScale = std::max(nameScale, PORT_UI_TEXT_MIN * 0.8f); // (past that a long name is narrowed alone)
  if (live && choice != sWheel.lastChoice && choice > 0 && sWheel.openFrames > 1) {
    // the cursor's move: the remake's ring turning (its slide, the remake's where linked); on the GameCube ring the
    // game's own cursor sound, as its lists' hand moves
    if (remake) {
      psndSFXOn("SFX_BTL_POS_CHANGE1");
    } else {
      portUiSfx(PORT_UI_SFX_MOVE);
    }
  }
  if (live) {
    sWheel.lastChoice = choice;
  }
  const float half = tile * 1.18f * 0.5f + 12.f;
  if (remake) {
    // the remake's ring (opening as its In animation does: grown up from its middle line), its picture's box
    // about the ellipse's middle; no dimming (the remake's hangs over the field as it is)
    const float open = portRemakePartyWheelOpen(static_cast<float>(sWheel.openFrames - 1));
    const float kx = toX / toY;
    portUiPostPic("partnerwheel", PORT_RMPW_RING, (rg.box[0] + rg.box[2]) * 0.5f * rk * kx,
                  (rg.box[1] + rg.box[3]) * 0.5f * rk * open, (rg.box[2] - rg.box[0]) * rk * kx,
                  (rg.box[3] - rg.box[1]) * rk * open, 1.f);
  } else {
    // behind the tiles a ring of the game's window, so they read as one wheel; its middle open, Mario in it
    portUiPostRing("partnerwheel", 0.f, 0.f, (ring + half) * ringK, std::max(ring - half, 0.f) * ringK, toX / toY,
                   portUiFade(PORT_UI_WHEEL_RING, fade), static_cast<unsigned char>(PORT_UI_WHEEL_DIM * fade));
    // the one pointed at beside Mario in the ring's middle (over the dimming, under the tiles)
    preview(choice, current, live, fade, std::max(ring - half, 0.f) * ringK * (toX / toY), now);
  }
  // (on the remake's ring the farther ones first, the nearer over them, the one pointed at over all; on the GameCube
  // ring the one pointed at over its neighbours too, as it grows over their edges)
  int order[kMaxIds];
  for (int i = 0; i < n; i++) {
    order[i] = i;
  }
  std::stable_sort(order, order + n, [&](int p, int q) {
    float px, py, qx, qy;
    place(p, &px, &py);
    place(q, &qx, &qy);
    const bool pc = ids[p] == choice, qc = ids[q] == choice;
    return pc != qc ? qc : remake && py > qy + 0.01f;
  });
  for (int k = 0; k < n; k++) {
    const int i = order[k];
    float x, y;
    place(i, &x, &y);
    const bool chosen = ids[i] == choice;
    const float s = drawnSize(i);
    // the remake's face (the one pointed at smiling, its glow behind it); one it has none of in the wheel's tile
    const int rface = faceOf(i, chosen);
    if (rface >= 0) {
      if (chosen) {
        const float g = s * rg.glow / rg.faceChosen;
        portUiPostPic("partnerwheel", PORT_RMPW_GLOW, x, y, g, g, 1.f);
      }
      portUiPostPic("partnerwheel", rface, x, y, s, s, 1.f);
      continue;
    }
    float a = fade; // (the one picked stays as it pops, then fades with the rest)
    if (!live && ids[i] == sWheel.pick) {
      a = 1.f - easeInOut((closeT - 0.45f) / 0.55f);
    }
    const float g = !remake && ids[i] > 0 && ids[i] < 64 ? sGrow[ids[i]] : 0.f;
    if (g > 0.02f && a > 0.f) {
      // its glow: the game's own (the Charge move's), the gold tile's warm tint, as strong as it has grown
      portUiPostGlow("partnerwheel", x, y, s * 2.2f, portUiFade(kGlow, g * a));
    }
    portUiPostWindow("partnerwheel", x - s * 0.5f, y + s * 0.5f, s, s,
                     portUiFade(chosen ? 0xFFE890FFu : ids[i] == current ? 0xD8ECFFFFu : PORT_UI_WHITE, a));
    const int face = portUiPartnerIcon(ids[i]);
    if (face >= 0) {
      // (a Paper Mario 64 face: his head about two thirds of the ROM face's square, so drawn bigger to fill the
      // tile as the Thousand-Year Door's faces fill theirs)
      const float fk = ids[i] > PM64_WHEEL_BASE && ids[i] < PORT_PIXL_WHEEL_BASE ? 1.2f : 1.f;
      portUiPostIcon("partnerwheel", x, y, face, fk * s / 58.f, static_cast<unsigned>(255.f * a + 0.5f));
    } else {
      portUiPostText("partnerwheel", x, y + 12.f * nameScale, nameScale, portUiFade(PORT_UI_INK, a),
                     PORT_UI_CENTRE | PORT_UI_SQUEEZE, s - 8.f, partnerGameName(ids[i]));
    }
    {
      const int m = ids[i] == PORT_ALONE_WHEEL_ID ? 0 // (Alone: no rank)
                    : ids[i] <= 7 ? ids[i]
                    : ids[i] < PORT_PIXL_WHEEL_BASE ? portMemberOfPm64(ids[i] - PM64_WHEEL_BASE)
                    : ids[i] > LUIGI_WHEEL_BASE ? portMemberOfLuigi(ids[i] - LUIGI_WHEEL_BASE)
                                                    : portMemberOfPixl(ids[i] - PORT_PIXL_WHEEL_BASE);
      const int r = portMemberRank(m);
      for (int p = 0; p < r && p < 2; p++) {
        const float px = x + (p - (r - 1) * 0.5f) * 10.f;
        portUiPostText("partnerwheel", px, y - s * 0.5f + 6.f, 0.45f, portUiFade(0xFFE030FFu, a),
                       PORT_UI_CENTRE, 12.f, "*");
      }
    }
  }
  // the game's hand at the one pointed at, as on every list of the game's; not on the wide ring (the Paper
  // Mario 64 partners too), where the slots touch and it lay on the neighbour's tile: there the chosen one's
  // gold, bigger tile and its name in the middle say it (nor on the remake's ring: its smile and glow say it)
  for (int i = 0; i < n && !wide && !remake && live; i++) {
    if (ids[i] == choice) {
      float x, y;
      place(i, &x, &y);
      portUiPostCursor("partnerwheel", x - drawnSize(i) * 0.5f + 4.f, y);
    }
  }
  const char* middle = choice > 0 ? partnerGameName(choice) : portUiGameText("Point at a partner, then let go");
  // one line under Mario's feet, above the ring's lower slots (in the ring's middle it hid Mario)
  constexpr float kScale = 0.6f; // (under the party's feet, not on them)
  float top = -76.f;
  const float h = 24.f * kScale + 14.f;
  const float need = std::max(portUiMeasure(middle, kScale), 90.f);
  // between the slots beside it at its height ("Bobbery"'s pill lay on the Vivian and Yoshi slots' tops); when
  // the gap is too narrow for the words, under those slots instead (u12_fx3: squeezed or on the slots)
  float halfW = ring * 0.75f + 12.f, below = top;
  for (int i = 0; i < n; i++) {
    float x, y;
    place(i, &x, &y);
    const float s = sizeOf(i);
    if (y + s * 0.5f > top - h && y - s * 0.5f < top && std::fabs(x) > s * 0.5f) {
      halfW = std::min(halfW, std::fabs(x) - s * 0.5f - 4.f);
      below = std::min(below, y - s * 0.5f - 8.f);
    }
  }
  if (2.f * halfW - 24.f < need) {
    top = below;
    halfW = ring * 0.75f + 12.f;
    for (int i = 0; i < n; i++) { // (and under a slot straight below, when it would land on one)
      float x, y;
      place(i, &x, &y);
      const float s = sizeOf(i);
      if (std::fabs(x) < (need + 24.f + s) * 0.5f && y + s * 0.5f > top - h && y - s * 0.5f < top) {
        top = y - s * 0.5f - 8.f;
      }
    }
  }
  for (int i = 0; i < n && remake; i++) {
    // (the remake's ring is lower than the wheel's: a face or tile straight below the line sits on it, so the line
    // goes under it, pixl set's Barry)
    float x, y;
    place(i, &x, &y);
    const float s = sizeOf(i);
    if (std::fabs(x) < (std::min(2.f * halfW - 24.f, need) + 24.f + s) * 0.5f && y + s * 0.5f > top - h &&
        y - s * 0.5f < top) {
      top = y - s * 0.5f - 8.f;
    }
  }
  const float room = 2.f * halfW - 24.f;
  const float w = std::min(room, need) + 24.f;
  portUiPostWindow("partnerwheel", -w * 0.5f, top, w, h, portUiFade(PORT_UI_WHITE, fade));
  portUiPostText("partnerwheel", 0.f, top - 6.f, kScale, portUiFade(PORT_UI_INK, fade),
                 PORT_UI_CENTRE | PORT_UI_SQUEEZE, room, middle);
  if (!live) {
    return; // (shutting: the hint and the Options prompt are gone with the let-go)
  }
  // the game shown (in the chosen cream, as a tab) and under it X and the next game's partners: only when another
  // game's set has someone in it; a click or a tap on either is X
  const int next = nextSet(sWheel.set);
  const bool sets = next >= 0 && next != sWheel.set;
  constexpr float kHint = 0.5f;
  const float hh = 24.f * kHint + 12.f;
  sWheel.setPills = false;
  // (with "{X} Use" up, X uses: the next game's pill then carries no X, only its name, still clicked or tapped)
  const bool useUp =
      choice > 0 && sWheel.port == 0 && portWheelAbilitiesOn() && portPlayerMenuWheelField() < 0;
  if (sets) {
    const char* hint = portUiGameText(useUp ? kSetName[next] : kSetHint[next]);
    const char* shown = portUiGameText(kSetName[sWheel.set]);
    // (in the picture's lower right corner, clear of the ring at any width: under the middle line it lay on the
    // ring's lowest slot, pixl_cycle_wheel_pad)
    const float hw = std::min(portUiMeasure(hint, kHint), 220.f) + 24.f;
    const float x = portUiHalfWidth() - 20.f - hw, y = -240.f + 20.f + hh;
    const float sw = std::min(portUiMeasure(shown, kHint), 220.f) + 24.f;
    const float sx = portUiHalfWidth() - 20.f - sw, sy = y + hh + 6.f;
    portUiPostWindow("partnerwheel", sx, sy, sw, hh, PORT_UI_CHOSEN);
    portUiPostText("partnerwheel", sx + sw * 0.5f, sy - 5.f, kHint, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   sw - 24.f, shown);
    portUiPostWindow("partnerwheel", x, y, hw, hh, PORT_UI_WHITE);
    portUiPostText("partnerwheel", x + hw * 0.5f, y - 5.f, kHint, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_SQUEEZE, hw - 24.f,
                   hint);
    float a[4], b[4];
    if (portUiHitRect(x, y, hw, hh, a) != 0 && portUiHitRect(sx, sy, sw, hh, b) != 0) {
      sWheel.setBox[0] = std::min(a[0], b[0]);
      sWheel.setBox[1] = std::min(a[1], b[1]);
      sWheel.setBox[2] = std::max(a[2], b[2]);
      sWheel.setBox[3] = std::max(a[3], b[3]);
      sWheel.setPills = true;
    }
  }
  // Wheel abilities (port/include/port/explore_aids.h): with a partner pointed at, "{X} Use" in the lower right corner
  // (over the next game's hint when there is one); X, or a click or a tap on it, picks them and uses their ability
  sWheel.ability = false;
  if (useUp) {
    const char* use = portUiGameText("{X} Use");
    const float hw = std::min(portUiMeasure(use, kHint), 220.f) + 24.f;
    const float x = portUiHalfWidth() - 20.f - hw;
    const float y = -240.f + 20.f + hh + (sets ? 2.f * hh + 14.f : 0.f); // (over the games' two pills)
    portUiPostWindow("partnerwheel", x, y, hw, hh, PORT_UI_WHITE);
    portUiPostText("partnerwheel", x + hw * 0.5f, y - 5.f, kHint, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   hw - 24.f, use);
    sWheel.ability = portUiHitRect(x, y, hw, hh, sWheel.abilityBox) != 0;
  }
  // Options, where the wheel is met (port/include/port/wheel_options.h): the prompt in the lower left corner
  sWheel.options = portWheelOptionsPrompt("partnerwheel", sWheel.optionsBox) != 0;
}

// Wheel abilities (port/include/port/explore_aids.h): the one pointed at picked, as letting go picks, and their
// ability asked for once they are out; the ring shut until the control is let go. false: not here (the setting off,
// nobody pointed at, another player's wheel, an online guest's): X shows the next game's partners as before
bool abilityPick(bool button) {
  if (!portWheelAbilitiesOn() || sWheel.choice <= 0 || sWheel.choice == PORT_ALONE_WHEEL_ID || sWheel.port != 0 ||
      portPlayerMenuWheelField() >= 0) {
    return false;
  }
  int ids[kMaxIds], current = 0;
  wheelSetList(sWheel.set, ids, kMaxIds, &current);
  if (!portWheelAbilityAsk(sWheel.choice, 0, button ? 1 : 0)) {
    return false;
  }
  portUiSfx(PORT_UI_SFX_OK);
  if (sWheel.choice != current) {
    portCompanionTap(PORT_COMPANION_TAP_PARTNER, sWheel.choice, 0);
  }
  std::printf("[wheel] partner %d chosen for their ability (%s)\n", sWheel.choice, button ? "X" : "prompt");
  std::fflush(stdout);
  if (!portRemakePartyWheelOn()) {
    sWheel.closing = true; // (the GameCube ring eases shut, the one picked popping, as a let-go's)
    sWheel.closeAt = uiMs();
    sWheel.pick = sWheel.choice;
    sWheel.closeN = wheelSetList(sWheel.set, sWheel.closeIds, kMaxIds, &sWheel.closeCurrent);
  }
  sWheel.spent = true;
  close();
  return true;
}

void draw(int pageOpen) {
  if (sOn == nullptr) {
    return;
  }
  gPortPartnerWheelOwns = *sOn != 0;
  if (*sOn == 0) {
    sWheel.down = false;
    sWheel.closing = false;
    close();
    return;
  }
  // tests (docs/TECHNICAL.md): TTYD_WHEEL_TEST=<id>[,<frames>] holds the wheel open that many drawn frames
  // (default 90) once the field is free, pointing at partner id (a Paper Mario 64 partner: 8 + 1..7, PM64_WHEEL_BASE), then
  // lets go; the list is logged as it opens
  // (a third number: the set it opens on, 0 TTYD, 1 Paper Mario 64, 2 the Pixls; an id of -1: none pointed at,
  // so it closes on nobody, for a still of a set)
  static int sTestId = -2, sTestFrames = 90, sTestHeld = 0, sTestSet = -1;
  if (sTestId < -1) {
    const char* t = SDL_getenv("TTYD_WHEEL_TEST");
    sTestId = 0;
    if (t != nullptr && std::sscanf(t, "%d,%d,%d", &sTestId, &sTestFrames, &sTestSet) < 1) {
      sTestId = 0;
    }
  }
  // (a scene that closes it while it's held: it opens again once the field is free, below)
  bool testHeld = false;
  // (and the field on screen, its fades done: a fresh pipeline cache holds a room's fade in closed for seconds, and a
  // pick let go behind it was refused, the battle after fought with the host partner: pm64ac_auto_*)
  // (10 drawn frames running: a direct boot is live a frame before the room's own fade in begins)
  static int sTestLive = 0;
  char live[96];
  sTestLive = portPartnerWheelFieldFree() && portScreenLive(live, sizeof(live)) ? sTestLive + 1 : 0;
  if (sTestId != 0 && sTestHeld >= 0 && (sTestHeld > 0 || sTestLive >= 10)) {
    testHeld = ++sTestHeld <= sTestFrames;
    if (sTestHeld == 1) {
      sWheel.since = SDL_GetTicks() - kHoldMs; // (opens at once)
      sWheel.down = true;
    } else if (!testHeld) {
      sTestHeld = -1; // once
    }
  }
  // held: by whoever took it first, and from then on by that player's control only (their stick points it,
  // their walk is stilled: gPortPartnerWheelPort, portPartnerWheelPad). Before, any controller's control
  // opened player 1's wheel, and player 1's stick was the one zeroed
  bool held;
  if (testHeld) {
    held = true;
  } else if (pageOpen || portPouShowing()) {
    held = false; // (the settings page, or the Options window: the game beneath takes no input)
  } else if (!sWheel.down) {
    const int p = gPortQuickSwapTouch ? 0 : heldPort();
    held = p >= 0;
    if (held) {
      sWheel.port = p;
    }
  } else {
    held = portBindingsHeldOn(PORT_BIND_QUICK_SWAP, sWheel.port) ||
           (sWheel.port == 0 && (gPortQuickSwapTouch || heldPort() == 0));
  }
  if (testHeld && !sWheel.down) {
    sWheel.port = 0;
  }
  gPortPartnerWheelPort = sWheel.port;
  const Uint64 now = SDL_GetTicks();
  if (held && !sWheel.down) {
    sWheel.down = true;
    sWheel.told = false;
    sWheel.spent = false;
    sWheel.since = now;
    SDL_GetMouseState(&sWheel.mouseX, &sWheel.mouseY);
    sWheel.touchSet = false;
    if (sWheel.port != 0) {
      std::printf("[wheel] held by player %d\n", sWheel.port + 1);
      std::fflush(stdout);
    }
  }
  if (!held && sWheel.down) {
    sWheel.down = false;
    if (sWheel.open && !portRemakePartyWheelOn()) {
      // (the GameCube ring: it eases shut over the next frames, the one picked popping and settling, its preview
      // fading; the game's own OK sound for the pick, as its menus' choosing)
      sWheel.closing = true;
      sWheel.closeAt = uiMs();
      sWheel.pick = sWheel.choice;
      sWheel.closeN = wheelSetList(sWheel.set, sWheel.closeIds, kMaxIds, &sWheel.closeCurrent);
      if (sWheel.choice > 0) {
        portUiSfx(PORT_UI_SFX_OK);
        std::printf("[wheel] pick: %d pops as the ring eases shut\n", sWheel.choice);
        std::fflush(stdout);
      }
    }
    if (sWheel.open) {
      if (sWheel.choice > 0 && sWheel.port != 0) {
        // (another player's wheel: the partner they walk, as their own pick does (player 2's: the party's
        // partner, a partner of this game's seven); players 3 and 4 pick theirs with L and R)
        if (sWheel.port == 1 && sWheel.choice <= 7) {
          portQuickSwapPickCoop(sWheel.choice);
        }
        std::printf("[wheel] player %d's partner %d chosen\n", sWheel.port + 1, sWheel.choice);
        std::fflush(stdout);
      } else if (sWheel.choice > 0) {
        // (an online co-op guest playing the partner: its pick, sent as the Character strip's is; the host's
        // game has the party. Anywhere else the field takes the tap)
        if (!portPlayerMenuWheelPick(sWheel.choice)) {
          portCompanionTap(PORT_COMPANION_TAP_PARTNER, sWheel.choice, 0);
        }
        std::printf("[wheel] partner %d chosen\n", sWheel.choice);
        std::fflush(stdout);
      }
    } else if (now - sWheel.since < kHoldMs && !pageOpen) {
      // a tap: the quick swap, as without the wheel (player 2's: co-op's, the partner they walk)
      if (sWheel.port == 0) {
        portQuickSwapPress();
      } else if (sWheel.port == 1) {
        portQuickSwapPressCoop();
      }
    }
    close();
    return;
  }
  // the set shown: the one last shown while it has someone, else the next that does (a PM64 partner or Pixl out:
  // their set as it opens). X while open: the next game's (portPartnerWheelPad counts it, the game never sees it)
  if (!sWheel.open && sWheel.down && now - sWheel.since >= kHoldMs) {
    // (opening: the set of the one out now, a PM64 partner's or a Pixl's when one is worn)
    int ids2[7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS];
    for (int s = 0; s < PORT_WHEEL_SETS; s++) {
      int cur = 0;
      wheelSetList(s, ids2, 7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS, &cur);
      if (cur != 0) {
        sWheel.set = s;
      }
    }
    sWheel.presses = gPortPartnerWheelSetPresses;
    sWheel.optionPresses = gPortPartnerWheelOptionsPresses;
    sWheel.optionsAsk = false;
  }
  if (setCount(sWheel.set) == 0) {
    const int s = nextSet(sWheel.set);
    sWheel.set = s >= 0 ? s : PORT_WHEEL_SET_TTYD;
  }
  if (sTestSet >= 0 && testHeld && sTestHeld == 1) {
    sWheel.set = sTestSet; // (tests: the set to open on)
  } else if (sTestId > 0 && testHeld && sTestHeld == 1) {
    // (tests: no set named, the one the partner pointed at is in; since the wheel shows one set at a time and its
    // pick is only ever of the set shown, an id of another set was dropped: every PM64 row's "9,90" chose nobody)
    for (int s = 0; s < PORT_WHEEL_SETS; s++) {
      int idsT[7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS], curT = 0;
      const int nT = wheelSetList(s, idsT, 7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS, &curT);
      for (int i = 0; i < nT; i++) {
        if (idsT[i] == sTestId) {
          sWheel.set = s;
          s = PORT_WHEEL_SETS;
          break;
        }
      }
    }
  }
  if (sWheel.open && sWheel.abilityAsk) {
    sWheel.abilityAsk = false; // ("{X} Use" clicked or tapped)
    if (abilityPick(false)) {
      return;
    }
  }
  const bool pillAsk = sWheel.open && sWheel.setAsk;
  sWheel.setAsk = false;
  if ((sWheel.open && gPortPartnerWheelSetPresses != sWheel.presses) || pillAsk) {
    sWheel.presses = gPortPartnerWheelSetPresses;
    if (!pillAsk && abilityPick(true)) {
      return; // (X with a partner pointed at: Wheel abilities)
    }
    const int s = nextSet(sWheel.set);
    if (s >= 0 && s != sWheel.set) {
      sWheel.set = s;
      sWheel.choice = 0;
      std::printf("[wheel] set %d shown (%s)%s\n", s, kSetName[s], pillAsk ? " (the pills)" : "");
      std::fflush(stdout);
    }
  }
  int ids[7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS], current = 0;
  const int n = wheelSetList(sWheel.set, ids, 7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS, &current);
  if (sWheel.down && !sWheel.open && !sWheel.spent && now - sWheel.since >= kHoldMs && n > 0 &&
      portPartnerWheelFieldFree()) {
    sWheel.open = true;
    sWheel.choice = 0;
    sWheel.openFrames = 0;
    sWheel.lastChoice = 0;
    sWheel.closing = false; // (held again while it was shutting: it opens afresh)
    sWheel.openedAt = uiMs();
    sWheel.lastDraw = 0;
    sWheel.grownLogged = 0;
    sWheel.choiceAt = uiMs();
    std::fill(std::begin(sGrow), std::end(sGrow), 0.f);
    if (portRemakePartyWheelOn()) {
      psndSFXOn("SFX_PARTY_WINDOW_OPEN1"); // (the remake's ring opening: its own sound, the remake's where linked)
    }
    if (testHeld) {
      // (every set's, as the one ring listed them before the sets; then the set shown)
      int all[7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS], allCurrent = 0;
      const int total = portPartnerWheelList(all, 7 + PM64_PARTNER_COUNT + PORT_SPM_PIXLS, &allCurrent);
      std::printf("[wheel] test: %d entries:", total);
      for (int i = 0; i < total; i++) {
        std::printf(" %d", all[i]);
      }
      std::printf("\n[wheel] test: set %d, %d shown\n", sWheel.set, n);
      std::fflush(stdout);
    }
  }
  if (sWheel.down && !sWheel.open && !sWheel.told && !sWheel.spent && !testHeld && now - sWheel.since >= kHoldMs) {
    // held for the wheel, and it can't open: why, once a hold (a battle, Peach or Bowser, a scene, no partner)
    sWheel.told = true;
    portSaveStateNotice(portPartnerWheelWhyNot());
  }
  if (!sWheel.open) {
    if (sWheel.closing && uiMs() - sWheel.closeAt < kCloseMs) {
      drawRing(sWheel.closeIds, sWheel.closeN, sWheel.closeCurrent, sWheel.pick, false, false);
    } else if (sWheel.closing) {
      sWheel.closing = false; // (shut: the preview's models freed)
      endPreview();
    }
    return;
  }
  if (n == 0 || !portPartnerWheelFieldFree()) {
    close(); // a scene began: the wheel goes, and letting go does nothing
    if (testHeld) {
      sTestHeld = 0; // (the test's hold: again once the field is free)
      sWheel.down = false;
    }
    return;
  }
  gPortPartnerWheelOpen = 1;
  if (gPortPartnerWheelOptionsPresses != sWheel.optionPresses || sWheel.optionsAsk) {
    // Options (its player's Y, or a click or a tap on the prompt): the ring closed with nobody chosen, shut
    // until the control is let go, and the wheel's Options window opened
    sWheel.optionPresses = gPortPartnerWheelOptionsPresses;
    sWheel.spent = true;
    close();
    std::printf("[s3] wheel: options\n");
    std::fflush(stdout);
    portPouOpenFor("partner_wheel");
    return;
  }
  sWheel.options = false;
  PortLayout l;
  if (n <= 0 || !portLayoutGet(&l) || l.picW <= 0.f || ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  const ImVec2 c(l.picX + l.picW * 0.5f, l.picY + l.picH * 0.5f);
  const float radius = std::min(l.picW, l.picH) * 0.3f;
  // with Remake menus on: the remake's partner ring (port/include/port/remake_partywheel.h), an ellipse, its
  // partners at the same turns about the same middle as the wheel's own; pointing finds them on it (below)
  PortRemakePartyWheelGeom rg{};
  const bool remake = portRemakePartyWheelOn() && portRemakePartyWheelGeom(&rg);
  sWheel.openFrames++;

  // where it points: its player's stick, then (player 1's) the keys, the finger's drag, the mouse
  float dx = 0.f, dy = 0.f;
  const bool p1 = sWheel.port == 0;
  bool pointing = stickDirection(sWheel.port, &dx, &dy) || (p1 && keyDirection(&dx, &dy));
  if (!p1) {
    // (no keys, finger or mouse for another player's wheel: they're player 1's)
  } else if (!pointing && sWheel.touchSet) {
    dx = sWheel.touchX - sWheel.touchX0;
    dy = sWheel.touchY - sWheel.touchY0;
    pointing = dx * dx + dy * dy > 24.f * 24.f;
  }
  if (!pointing && p1) {
    float mx = 0.f, my = 0.f;
    SDL_GetMouseState(&mx, &my);
    const bool onUse = sWheel.ability && mx >= sWheel.abilityBox[0] && mx <= sWheel.abilityBox[2] &&
                       my >= sWheel.abilityBox[1] && my <= sWheel.abilityBox[3];
    const bool onSets = sWheel.setPills && mx >= sWheel.setBox[0] && mx <= sWheel.setBox[2] &&
                        my >= sWheel.setBox[1] && my <= sWheel.setBox[3];
    if (onUse || onSets) {
      pointing = false; // (the mouse on its way to "{X} Use" or the games' pills: the one pointed at stays)
    } else if (std::fabs(mx - sWheel.mouseX) + std::fabs(my - sWheel.mouseY) > 20.f) {
      dx = mx - c.x;
      dy = my - c.y;
      pointing = dx * dx + dy * dy > radius * radius * 0.09f;
    }
  }
  if (pointing) {
    // the slot nearest the direction: slot 0 at the top, clockwise (on the remake's ellipse: the turn of the
    // ellipse's point in that direction, so the one pointed at is the one seen there)
    float a = std::atan2(remake ? dy * rg.rx / rg.ry : dy, dx) + kPi * 0.5f;
    while (a < 0.f) {
      a += 2.f * kPi;
    }
    const int slot = static_cast<int>(std::floor(a / (2.f * kPi / n) + 0.5f)) % n;
    sWheel.choice = ids[slot];
  }
  if (testHeld && sTestId > 0) {
    sWheel.choice = sTestId;
  }
  // the one pointed at is always of the set shown (a test's pick, or one from the set before X, named nothing in
  // this set's middle: pixl_cycle_wheel's "Barry" under the PM64 partners)
  {
    bool inSet = false;
    for (int i = 0; i < n; i++) {
      inSet = inSet || ids[i] == sWheel.choice;
    }
    if (!inSet) {
      sWheel.choice = 0;
    }
  }
  if (sWheel.choice != sWheel.lastChoice) {
    sWheel.choiceAt = uiMs(); // (its grow's start, for the log)
  }
  drawRing(ids, n, current, sWheel.choice, true, testHeld && sTestHeld == 2);
}

// a click or a tap on the Options prompt (the event taken); anything else goes on as it would
int event(const void* sdlEvent) {
  const SDL_Event* ev = static_cast<const SDL_Event*>(sdlEvent);
  if (!sWheel.open || (!sWheel.options && !sWheel.ability && !sWheel.setPills)) {
    return 0;
  }
  float x = 0.f, y = 0.f;
  if (ev->type == SDL_EVENT_MOUSE_BUTTON_DOWN && ev->button.button == SDL_BUTTON_LEFT &&
      ev->button.which != SDL_TOUCH_MOUSEID) {
    x = ev->button.x;
    y = ev->button.y;
  } else if (ev->type == SDL_EVENT_FINGER_DOWN) {
    SDL_Window* w = SDL_GetWindowFromID(ev->tfinger.windowID);
    int ww = 0, wh = 0;
    if (w == nullptr || !SDL_GetWindowSize(w, &ww, &wh)) {
      return 0;
    }
    x = ev->tfinger.x * static_cast<float>(ww);
    y = ev->tfinger.y * static_cast<float>(wh);
  } else {
    return 0;
  }
  if (sWheel.ability && x >= sWheel.abilityBox[0] && x <= sWheel.abilityBox[2] && y >= sWheel.abilityBox[1] &&
      y <= sWheel.abilityBox[3]) {
    sWheel.abilityAsk = true; // (Wheel abilities' "{X} Use")
    return 1;
  }
  if (sWheel.setPills && x >= sWheel.setBox[0] && x <= sWheel.setBox[2] && y >= sWheel.setBox[1] &&
      y <= sWheel.setBox[3]) {
    sWheel.setAsk = true; // (the games' pills: the next game's partners, as X)
    return 1;
  }
  if (!sWheel.options || x < sWheel.optionsBox[0] || x > sWheel.optionsBox[2] || y < sWheel.optionsBox[1] ||
      y > sWheel.optionsBox[3]) {
    return 0;
  }
  sWheel.optionsAsk = true;
  return 1;
}

const bool sAdded = [] {
  sOn = portSettingsDeclare("partner_wheel", 1, 0, 1);
  portSettingsAddToggle("Controls", "Partner wheel",
                        "Hold Partner quick-swap ({SWAP}, or the on-screen swap button) for a "
                        "ring of your partners; point at one with a stick, the movement keys, the mouse or your "
                        "finger, and let go. A quick tap still swaps to the next one (with Partner quick-swap on).",
                        0, "partner_wheel", "partner wheel ring radial swap switch quick select");
  portSettingsAddOverlay(draw, event);
  return true;
}();

} // namespace

// tests (flows_pc.c's "slot:99", through item_wheel.cpp): the Options prompt's middle as a window fraction
extern "C" int portPartnerWheelOptionsAt(float* fx, float* fy) {
  SDL_Window* w = aurora_get_window();
  int ww = 0, wh = 0;
  if (!sWheel.open || !sWheel.options || w == nullptr || !SDL_GetWindowSize(w, &ww, &wh) || ww <= 0 || wh <= 0) {
    return 0;
  }
  *fx = (sWheel.optionsBox[0] + sWheel.optionsBox[2]) * 0.5f / static_cast<float>(ww);
  *fy = (sWheel.optionsBox[1] + sWheel.optionsBox[3]) * 0.5f / static_cast<float>(wh);
  return 1;
}

extern "C" void portPartnerWheelPointer(float x, float y) {
  if (!sWheel.touchSet) {
    sWheel.touchSet = true;
    sWheel.touchX0 = x;
    sWheel.touchY0 = y;
  }
  sWheel.touchX = x;
  sWheel.touchY = y;
}
