// Remake credits: the remake's own credits on its credits stage (port/include/port/remake_end.h), read from the
// player's own extracted remake folder at run time (nothing of it shipped).
//
// What Paper Cut draws (the names below are the remake's, kept as keys: port/remake_names.h):
//  - the remake's credits pictures (its snap layout's 840 x 490 planes, one a picture, by chapter), each Yoshi
//    picture in this save's Yoshi colour (.1-.7, the game's pouchGetPartyColor order) and the three with Ms. Mowz
//    in her copy or not (_TYUon / _TYUoff), faded in and out over 30 frames;
//  - when each shows: readPhotos reads the picture times from the player's own copy of the credits stage script
//    (nothing of it is in this file); with the GameCube's music, or when the script can't be read, the pictures
//    follow the GameCube roll's own picture requests instead (its 49 spread over the remake's);
//  - drawn on the stage's back screen (the remake's monitor record), as a 1920 x 1080 picture filling it: the dark
//    grey backdrop, the picture in the middle, the dark frame round a 1650 x 780 hole, and the iris that opens with
//    the curtain (1 to 200 times over 16 frames);
//  - after the last picture, the two logos and THE END in the text language, in the screen's middle;
//  - the roll's text from the player's staff-credit table (a headline, one name centred, two names in two columns, a
//    gap; a region mask per row; its message label in msg/<language>/staffcredit.msbt; a scale and x), scrolled at
//    90 units a second from 16.5 s in, rising from the screen's foot, with line heights 60, 60 and 50 (every
//    region's roll then comes out the same length, about 294 s). Drawn in MARIO-Outline, white names, gold
//    headlines (0.973 0.792 0.235), 40 and 50 units high. The GameCube's names are hidden then (their windows
//    still run, for the timing).
// $TTYD_REMAKE_GC_CREDITS=1: none of it (the empty stage with the GameCube's caption and names, as before).
// $TTYD_REMAKE_GC_CREDIT_NAMES=1: the remake's pictures, but the GameCube's names.
#include "remake_font.h"
#include "remake_tex.h"
#include "remake_ui.h" // uiName: the remake's names are keys here

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iterator>
#include <map>
#include <string>
#include <vector>

#include <dolphin/gx.h>
#include <dolphin/mtx.h>

#include "port/remake_elf.h"   // rtRemakeVersion: another remake release loads nothing
#include "port/remake_end.h"
#include "port/remake_names.h"
#include "port/remake_music.h" // portRemakeMusicFolder: where the player's remake folder is
#include "port/remake_script.h"      // readPhotos: the stage script's picture times
#include "port/remake_script_prep.h" // (its reader's lock)
#include "remake_3d_internal.h" // portRemake3dRecordPlace, portRemake3dLang

namespace {

namespace fs = std::filesystem;

constexpr const char* kSnapFile = "ui/demo/#hb2e4589a50db5d1d.bfres.zst";
constexpr const char* kBgFile = "ui/demo/#h666b474235deaa26.bfres.zst";
constexpr const char* kLogoFile = "ui/demo/#h99eb1e668e903275.bfres.zst";
constexpr const char* kTextFile = "ui/demo/#h548a85707dea465e.bfres.zst";
constexpr const char* kRollFile = "data/staffcredit/#hd5e800daf6a48270.tsv";
constexpr const char* kFontFile = "font/MARIO-Outline.bffnt.zst";
constexpr const char* kMonitor = "#h81f679d61661c2ad";

// the back screen's plane in its model (Screen: x -35..35, y 0..38, z 0), and the UI picture on it (1920 x 1080,
// its middle at the screen's); the planes drawn just in front of it (model units), so the stage's own screen is
// behind them and the curtain, nearer, still covers them
constexpr float kScrHalfW = 35.0f, kScrH = 38.0f, kScrZ = 0.2f;
constexpr float kUiW = 1920.0f, kUiH = 1080.0f;
// the backdrop's grey and the frame's and spot's (diffuse x 255)
constexpr uint8_t kBgGrey = 38, kFrameGrey = 15;
// a picture plane (stgN_k: 840 x 490 about the middle; stg9_1 at 0.9)
constexpr float kSnapHalfW = 420.0f, kSnapHalfH = 245.0f;
// In and Out: 30 frames of the remake's (taken at the game's 60 a second)
constexpr float kFadeFrames = 30.0f;
// the 2D layer (logos, THE END, the names): the remake's UI units (1080 high) to the game's 480-high screen
constexpr float kUiToGame = 480.0f / 1080.0f;
// the iris (StaffCredit_BG_IrisIn: Spot's scale at its frames, 30 a second, so two of the game's each), from when
// the curtain opens (end_00.c: a second in)
constexpr int kIrisStart = 60;
const float kIrisKeys[][2] = {{0, 1.0f},     {1, 1.0f},      {3, 1.78f},     {5, 6.48f},  {7, 15.88f},
                              {9, 34.69f},   {11, 63.67f},   {13, 105.98f}, {15, 163.96f}, {16, 200.0f}};
// the iris's round hole: 440 x 440 on its middle plane, 25 x 25 units at scale 1
constexpr float kSpotUnit = 25.0f;
// the roll: start, speed, line heights (PART, ONEPERSON, TWOPERSONS) and the panes' text heights and widths
constexpr float kRollStartSec = 16.5f, kRollSpeed = 90.0f;
constexpr float kLinePart = 60.0f, kLineOne = 60.0f, kLineTwo = 50.0f;
constexpr float kTextHead = 50.0f, kTextName = 40.0f, kHeadMaxW = 800.0f, kNameMaxW = 860.0f, kHalfMaxW = 390.0f;

struct Photo {
  std::string bone; // its bone in the snap layout (textures "Snap_<bone>[_TYUon|_TYUoff].<n>")
  float until;      // seconds into the roll it shows until (the stage script's time); 0: the last, it stays
};
// the pictures in the stage script's order with its times (readPhotos, from the player's files when the credits
// load); timed is false when the script couldn't be read: the pictures are then the snap file's, by chapter, and
// follow the GameCube roll's requests
std::vector<Photo> sPhotos;
bool sPhotosTimed = false;
int photoLast() { return int(sPhotos.size()) - 1; }
// the GameCube roll's pictures before its last (ending.tpl 0-48)
constexpr int kGcPictures = 49;

bool envSet(const char* name) {
  const char* e = std::getenv(name);
  return e != nullptr && e[0] != '\0' && e[0] != '0';
}
bool gcLook() { return envSet("TTYD_REMAKE_GC_CREDITS"); }

// the folder the player extracted (as remake_slots.cpp finds it: $TTYD_REMAKE_ROOT, or above the music folder)
std::string rootDir() {
  if (rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    return {};
  }
  for (const std::string& t : rtex::rootTries()) { // (a folder picked on Android too: remake_tex.h)
    const fs::path p(t);
    if (rtex::isFile((p / rtex::uiName(kSnapFile)).string())) {
      return p.string();
    }
  }
  return {};
}

// a picture as a GX texture: RGBA8 (4 x 4 tiles) or I8 from its alpha (8 x 4 tiles), its size rounded up to whole
// tiles (the edge texels repeated); u1, v1 the picture's own part
struct Tex {
  std::vector<uint8_t> texels;
  GXTexObj obj;
  int w = 0, h = 0;
  float u1 = 1.0f, v1 = 1.0f;
  bool ok = false;
};

void toGx(const hd::Image& img, bool alphaOnly, int step, Tex& t) {
  const int sw = img.w / step, sh = img.h / step; // (step 2: every other texel, for the big frame)
  const int tw = alphaOnly ? 8 : 4, th = 4;
  const int w = (sw + tw - 1) / tw * tw, h = (sh + th - 1) / th * th;
  t.w = w;
  t.h = h;
  t.u1 = float(sw) / float(w);
  t.v1 = float(sh) / float(h);
  const size_t bpp = alphaOnly ? 1 : 4;
  t.texels.assign(size_t(w) * size_t(h) * bpp, 0);
  const int tilesX = w / tw;
  for (int py = 0; py < h; py++) {
    for (int px = 0; px < w; px++) {
      const int sx = std::min(px, sw - 1) * step, sy = std::min(py, sh - 1) * step;
      const uint8_t* p = img.at(sx, sy);
      const size_t tile = size_t(py / th) * size_t(tilesX) + size_t(px / tw);
      if (alphaOnly) {
        t.texels[tile * 32 + size_t((py & 3) * 8 + (px & 7))] = p[3];
      } else {
        uint8_t* tl = t.texels.data() + tile * 64;
        const int at = ((py & 3) * 4 + (px & 3)) * 2;
        tl[at] = p[3];
        tl[at + 1] = p[0];
        tl[32 + at] = p[1];
        tl[32 + at + 1] = p[2];
      }
    }
  }
  GXInitTexObj(&t.obj, t.texels.data(), uint16_t(w), uint16_t(h), alphaOnly ? GX_TF_I8 : GX_TF_RGBA8, GX_CLAMP,
               GX_CLAMP, GX_FALSE);
  GXInitTexObjLOD(&t.obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
  t.ok = true;
}

// one remake UI file read whole: its textures by name
struct File {
  std::vector<uint8_t> bytes;
  std::vector<rtex::Bntx> sets;
  std::map<std::string, std::pair<size_t, size_t>> byName; // name -> (set, texture)
  bool ok = false;
};

bool readUi(const std::string& root, const char* rel, File& f) {
  f = File{};
  if (root.empty() || !rtex::readFile((fs::path(root) / rtex::uiName(rel)).string(), f.bytes)) {
    return false;
  }
  for (size_t o : rtex::findBntx(f.bytes.data(), f.bytes.size())) {
    rtex::Bntx b;
    std::string err;
    if (!rtex::parseBntx(f.bytes.data() + o, f.bytes.size() - o, b, err)) {
      continue;
    }
    f.sets.push_back(std::move(b));
  }
  for (size_t s = 0; s < f.sets.size(); s++) {
    for (size_t k = 0; k < f.sets[s].textures.size(); k++) {
      f.byName.emplace(f.sets[s].textures[k].name, std::make_pair(s, k));
    }
  }
  f.ok = !f.byName.empty();
  return f.ok;
}

bool decodeNamed(const File& f, const std::string& name, bool alphaOnly, int step, Tex& t) {
  const auto it = f.byName.find(rtex::uiName(name)); // (name as the code has it: a key)
  if (it == f.byName.end()) {
    return false;
  }
  const rtex::Bntx& b = f.sets[it->second.first];
  hd::Image img;
  std::string err;
  if (!rtex::decodeTexture(b, b.textures[it->second.second], img, err) || img.w <= 0 || img.h <= 0) {
    std::printf("[credits] %s: %s\n", name.c_str(), err.c_str());
    return false;
  }
  toGx(img, alphaOnly, step, t);
  return true;
}

// The remake's message file (MSBT, UTF-16 either way round): each label's text as UTF-8, its tags left out (a tag
// is 0x0E group, type, size and that many bytes; a closing tag 0x0F group, type); as remake_ui.cpp reads it
bool msbtTexts(const std::vector<uint8_t>& d, std::map<std::string, std::string>& out) {
  if (d.size() < 0x20 || std::memcmp(d.data(), "MsgStdBn", 8) != 0 || d[0x0C] != 1) {
    return false;
  }
  const bool big = d[8] == 0xFE && d[9] == 0xFF;
  auto u16 = [&](size_t o) -> uint32_t {
    return o + 2 <= d.size() ? (big ? uint32_t(d[o] << 8 | d[o + 1]) : uint32_t(d[o] | d[o + 1] << 8)) : 0u;
  };
  auto u32 = [&](size_t o) -> uint32_t { return big ? u16(o) << 16 | u16(o + 2) : u16(o) | u16(o + 2) << 16; };
  std::map<uint32_t, std::string> labels;
  std::vector<std::string> texts;
  size_t at = 0x20;
  for (uint32_t s = 0, n = u16(0x0E); s < n && at + 16 <= d.size(); s++) {
    const size_t size = u32(at + 4), body = at + 16;
    if (body + size > d.size()) {
      break;
    }
    if (std::memcmp(&d[at], "LBL1", 4) == 0) {
      for (uint32_t g = 0, groups = u32(body); g < groups && body + 12 + g * 8 <= body + size; g++) {
        size_t p = body + u32(body + 8 + g * 8);
        for (uint32_t i = 0, count = u32(body + 4 + g * 8); i < count && p < body + size; i++) {
          const size_t len = d[p];
          if (p + 1 + len + 4 > body + size) {
            break;
          }
          labels[u32(p + 1 + len)] = std::string(reinterpret_cast<const char*>(&d[p + 1]), len);
          p += 1 + len + 4;
        }
      }
    } else if (std::memcmp(&d[at], "TXT2", 4) == 0) {
      const uint32_t count = u32(body);
      for (uint32_t i = 0; i < count && body + 8 + i * 4 <= body + size; i++) {
        const size_t from = body + u32(body + 4 + i * 4);
        const size_t to = i + 1 < count ? body + u32(body + 8 + i * 4) : body + size;
        std::string t;
        for (size_t p = from; p + 2 <= to && p + 2 <= d.size();) {
          uint32_t c = u16(p);
          p += 2;
          if (c == 0) {
            break;
          }
          if (c == 0x0E) {
            p += 6 + u16(p + 4);
            continue;
          }
          if (c == 0x0F) {
            p += 4;
            continue;
          }
          if (c >= 0xD800 && c < 0xDC00 && p + 2 <= to) {
            c = 0x10000 + ((c - 0xD800) << 10) + (u16(p) - 0xDC00);
            p += 2;
          }
          if (c < 0x80) {
            t += char(c);
          } else if (c < 0x800) {
            t += char(0xC0 | c >> 6);
            t += char(0x80 | (c & 0x3F));
          } else if (c < 0x10000) {
            t += char(0xE0 | c >> 12);
            t += char(0x80 | (c >> 6 & 0x3F));
            t += char(0x80 | (c & 0x3F));
          } else {
            t += char(0xF0 | c >> 18);
            t += char(0x80 | (c >> 12 & 0x3F));
            t += char(0x80 | (c >> 6 & 0x3F));
            t += char(0x80 | (c & 0x3F));
          }
        }
        texts.push_back(std::move(t));
      }
    }
    at = (body + size + 15) & ~size_t(15);
  }
  for (const auto& l : labels) {
    if (l.first < texts.size()) {
      out[l.second] = texts[l.first];
    }
  }
  return !out.empty();
}

// one line of the roll: its text, its top's distance below the roll's top (UI units), x and alignment (-1 its
// right edge at x, 0 centred, 1 its left edge at x), its scale and the most width it may take
struct RollLine {
  std::string text;
  float top = 0.0f, x = 0.0f, sx = 1.0f, sy = 1.0f, maxW = kNameMaxW;
  int align = 0;
  bool head = false;
  Tex tex; // drawn when it comes on screen, let go when it leaves
  float texW = 0.0f, texH = 0.0f;
  bool tried = false;
};

int sState;           // 0 not read yet, 1 ready, -1 missing (the empty stage)
File sSnap;           // the snap layout, kept while the credits run (its pictures decoded as they come)
Tex sFrame;           // StaffCredit_Frame's alpha (half size)
Tex sSpot;            // the iris hole's alpha
Tex sLogo[2];         // the two logos
Tex sEnd;             // the language's THE END
float sEndHalfW = 330.0f; // its plane's half width (THE_END 330, ENDE 200, FIN 150, FINE 200, EINDE 230)
std::map<std::string, Tex> sPics; // decoded pictures by texture name (a few at a time)
std::vector<RollLine> sRoll;      // the roll's lines (empty: the GameCube's names)
float sRollHeight = 0.0f;         // its whole height, the last gap included
rtex::Font sFont;
bool sFontOk = false;
bool sRollWaits = false; // the staff text's folder is named by a key the names, still being made, will answer

// the picture shown, its alpha (0..1) and the roll frame last drawn
int sCur = -1;
float sAlpha = 0.0f;
int sLastFrame = -1;

const char* endTexFor(const char* lang, float* halfW) {
  const std::string l = lang != nullptr ? lang : "";
  if (l.rfind("de", 0) == 0) {
    *halfW = 200.0f;
    return "Txt_Ende";
  }
  if (l.rfind("fr", 0) == 0 || l.rfind("es", 0) == 0) {
    *halfW = 150.0f;
    return "Txt_Fin";
  }
  if (l.rfind("it", 0) == 0) {
    *halfW = 200.0f;
    return "Txt_Fine";
  }
  if (l.rfind("nl", 0) == 0) {
    *halfW = 230.0f;
    return "Txt_Einde";
  }
  *halfW = 330.0f;
  return "#h28278f396d853835";
}

// the text language's message folder and Staff.tsv's region column (masks 1, 2, 4, 8 = columns 0-3): 1 the
// Japanese release, 2 the American, 4 the European (8, the Asian releases', unused). A reading of the masks: rows
// only in 2 are North American localisation staff, only in 4 European, only in 8 the Chinese and Korean teams'.
const char* msgDirFor(const char* lang, int* column) {
  const std::string l = lang != nullptr ? lang : "";
  struct L {
    const char* lang;
    const char* dir;
    int column;
  };
  static const L kL[] = {{"ja", "#h2b0a03e9748b7872", 0},       {"en_US", "#h8530e5db004c5d3d", 1}, {"en_GB", "EU_English", 2},
                         {"de", "EU_German", 2},  {"fr", "EU_French", 2},           {"es", "EU_Spanish", 2},
                         {"it", "EU_Italian", 2}, {"nl", "EU_Dutch", 2}};
  for (const L& e : kL) {
    if (l.rfind(e.lang, 0) == 0) {
      *column = e.column;
      return e.dir;
    }
  }
  *column = 1;
  return "#h8530e5db004c5d3d";
}

void split(const std::string& line, std::vector<std::string>& out) {
  out.clear();
  size_t from = 0;
  for (;;) {
    const size_t tab = line.find('\t', from);
    out.push_back(line.substr(from, tab == std::string::npos ? std::string::npos : tab - from));
    if (tab == std::string::npos) {
      break;
    }
    from = tab + 1;
  }
  for (std::string& s : out) {
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ')) {
      s.pop_back();
    }
  }
}

bool loadRoll(const std::string& root) {
  sRollWaits = false;
  sRoll.clear();
  sRollHeight = 0.0f;
  if (envSet("TTYD_REMAKE_GC_CREDIT_NAMES")) {
    return false;
  }
  int column = 1;
  const char* dir = msgDirFor(portRemake3dLang(), &column);
  std::vector<uint8_t> tsv, msbt, font;
  std::map<std::string, std::string> texts;
  if (!rtNamesReady() &&
      (rtNameHasKey(rtex::uiName(kRollFile).c_str()) || rtNameHasKey(rtex::uiName(dir).c_str()))) {
    // (the first launch, straight into the ending: the names come from the bridge's scan; the roll is read again
    // once they are, if it has not begun)
    std::printf("[credits] staff-credit text: waiting for the remake's names\n");
    sRollWaits = true;
    return false;
  }
  if (!rtex::readFile((fs::path(root) / rtex::uiName(kRollFile)).string(), tsv)) {
    std::printf("[credits] no %s: the GameCube's names\n", kRollFile);
    return false;
  }
  for (const char* d : {dir, "#h8530e5db004c5d3d"}) {
    const fs::path p = fs::path(root) / "msg" / rtex::uiName(d) / "staffcredit.msbt";
    if ((rtex::readFile(p.string(), msbt) || rtex::readFile(p.string() + ".zst", msbt)) && msbtTexts(msbt, texts)) {
      break;
    }
  }
  std::string err;
  if (texts.empty() || !rtex::readFile((fs::path(root) / kFontFile).string(), font) ||
      !rtex::parseFont(std::move(font), sFont, err)) {
    std::printf("[credits] no staff-credit text or font (%s): the GameCube's names\n", err.c_str());
    return false;
  }
  sFontOk = true;
  const int bit = 1 << column;
  std::string all(tsv.begin(), tsv.end());
  std::vector<std::string> f;
  float y = 0.0f;
  bool pairOpen = false; // a TWOPERSONS column 1 just placed: a column 2 next shares its row
  size_t from = 0, missing = 0;
  while (from < all.size()) {
    size_t nl = all.find('\n', from);
    if (nl == std::string::npos) {
      nl = all.size();
    }
    split(all.substr(from, nl - from), f);
    from = nl + 1;
    if (f.empty() || f.size() < 2) {
      continue;
    }
    const int mask = std::atoi(f[1].c_str());
    if (mask != -1 && (mask & bit) == 0) {
      continue;
    }
    const std::string& type = f[0];
    if (rtNameEq("#h6d695d760a2b10c2", type.c_str()) && f.size() > size_t(2 + column)) {
      y += float(std::atof(f[2 + size_t(column)].c_str()));
      pairOpen = false;
      continue;
    }
    if ((type != "PART" && type != "ONEPERSON" && type != "TWOPERSONS") || f.size() < 9) {
      continue;
    }
    RollLine l;
    const auto t = texts.find(f[3]);
    if (t == texts.end()) {
      missing++;
      continue;
    }
    l.text = t->second;
    l.sx = float(std::atof(f[4].c_str()));
    l.sy = float(std::atof(f[5].c_str()));
    l.x = float(std::atof(f[6].c_str()));
    l.align = f[7] == "RIGHT" ? -1 : f[7] == "LEFT" ? 1 : 0;
    l.head = type == "PART";
    l.maxW = l.head ? kHeadMaxW : type == "TWOPERSONS" ? kHalfMaxW : kNameMaxW;
    if (type == "TWOPERSONS" && f[8] == "2" && pairOpen) {
      l.top = y - kLineTwo; // (column 1's row)
      pairOpen = false;
    } else {
      l.top = y;
      y += l.head ? kLinePart : type == "ONEPERSON" ? kLineOne : kLineTwo;
      pairOpen = type == "TWOPERSONS" && f[8] == "1";
    }
    sRoll.push_back(std::move(l));
  }
  sRollHeight = y;
  char dirKey[20]; // (the message folder by its key: rows match keys)
  std::printf("[credits] staff roll: %zu lines (%s, region column %d), %.0f units, %zu labels missing\n", sRoll.size(),
              rtNameHasKey(dir) ? dir : rtNameKey(dir, dirKey), column, y, missing);
  return !sRoll.empty();
}

// "mm:ss.cc" -> seconds; -1 not a time
float clockSec(const std::string& s) {
  int m = 0;
  float sec = 0.0f;
  return std::sscanf(s.c_str(), "%d:%f", &m, &sec) == 2 ? float(m) * 60.0f + sec : -1.0f;
}

// the pictures and their times from the player's own credits stage script: each statement that names a picture,
// its time ("mm:ss.cc") and its chapter and frame (bone "stg<c>_<frame + 1>"), in the script's order; the last
// stays (no time). When the script can't be read: the snap file's pictures by chapter, untimed
void readPhotos() {
  sPhotos.clear();
  sPhotosTimed = false;
  const std::string timeCall = rtex::uiName("#h1ab69ed313ed8ae5("), photoCall = rtex::uiName("#hadd9562001ed4b89");
  auto parse = [&](const std::string& text, Photo& out) {
    const size_t tm = text.find(timeCall);
    const size_t sn = text.find("Snap_stg");
    if (tm == std::string::npos || sn == std::string::npos || text.find(photoCall) == std::string::npos) {
      return false;
    }
    const size_t q0 = text.find('"', tm);
    const size_t q1 = q0 != std::string::npos ? text.find('"', q0 + 1) : std::string::npos;
    if (q1 == std::string::npos) {
      return false;
    }
    const float t = clockSec(text.substr(q0 + 1, q1 - q0 - 1));
    int chapter = -1, frame = -1;
    if (t < 0.0f || std::sscanf(text.c_str() + sn, "Snap_stg%d \" , %d", &chapter, &frame) != 2) {
      return false;
    }
    out.bone = "stg" + std::to_string(chapter) + "_" + std::to_string(frame + 1);
    out.until = t;
    return true;
  };
  portRemakeScriptPrepStart();
  // (the reader may be busy: a first launch's bridge build reads 780 modules, giving way between two; never blocked
  // on for long here: else the snap file's pictures below)
  if (portRemakeScriptWaitMs(10000) == 1 && portRemakeScriptTryLockMs(250)) {
    const std::string merged = rtex::uiName("#h17d419b397c60da5");
    if (RtScript* s = rtScriptLoad(rtex::uiName("script/wld/fld/map/end/#h0db2f236defe80b0.bin").c_str()); s != nullptr) {
      for (int pass = 0; pass < 2 && sPhotos.empty(); pass++) { // (the events as merged; else any statement naming one)
        for (int f = 0; f < rtScriptFuncCount(s); f++) {
          const RtStmt* st = nullptr;
          const int n = rtScriptFuncStmts(s, f, &st);
          for (int k = 0; k < n; k++) {
            if (pass == 0 && (st[k].action == nullptr || std::strstr(st[k].action, merged.c_str()) == nullptr)) {
              continue;
            }
            std::string text;
            for (int a = 0; a < st[k].nArgs; a++) {
              text += st[k].args[a] != nullptr ? st[k].args[a] : "";
              text += " | ";
            }
            Photo p;
            if (parse(text, p) && (sPhotos.empty() || sPhotos.back().bone != p.bone || sPhotos.back().until != p.until)) {
              sPhotos.push_back(p);
            }
          }
        }
      }
      rtScriptFree(s);
    }
    portRemakeScriptUnlock();
  }
  if (sPhotos.size() >= 2) {
    sPhotosTimed = true;
    sPhotos.back().until = 0.0f;
  } else { // (the snap file's pictures, chapter by chapter)
    sPhotos.clear();
    std::vector<std::pair<int, int>> got;
    for (const auto& kv : sSnap.byName) {
      int c = -1, k = -1;
      if (std::sscanf(kv.first.c_str(), "Snap_stg%d_%d", &c, &k) == 2 &&
          std::find(got.begin(), got.end(), std::make_pair(c, k)) == got.end()) {
        got.emplace_back(c, k);
      }
    }
    std::sort(got.begin(), got.end());
    for (const auto& ck : got) {
      sPhotos.push_back(Photo{"stg" + std::to_string(ck.first) + "_" + std::to_string(ck.second), 0.0f});
    }
  }
  std::printf("[credits] pictures: %zu, %s\n", sPhotos.size(),
              sPhotosTimed ? "timed by the stage script" : "the stage script unread: they follow the game's roll");
  if (envSet("TTYD_REMAKE_CREDITS_DUMP")) {
    for (const Photo& p : sPhotos) {
      std::printf("[credits]   %s %.2f\n", p.bone.c_str(), p.until);
    }
  }
}

bool load() {
  const std::string root = rootDir();
  if (!readUi(root, kSnapFile, sSnap)) {
    std::printf("[credits] no %s in the remake folder: the stage stays empty\n", kSnapFile);
    return false;
  }
  readPhotos();
  File f;
  if (readUi(root, kBgFile, f)) {
    decodeNamed(f, "StaffCredit_Frame", true, 2, sFrame);
    decodeNamed(f, "#h1931203d7a205f0e", true, 1, sSpot);
  }
  if (readUi(root, kLogoFile, f)) {
    decodeNamed(f, "Is_Logo", false, 1, sLogo[0]);
    decodeNamed(f, "#h27eb37b8b25b36a8", false, 1, sLogo[1]);
  }
  if (readUi(root, kTextFile, f)) {
    const char* name = endTexFor(portRemake3dLang(), &sEndHalfW);
    if (!decodeNamed(f, name, false, 1, sEnd)) {
      sEndHalfW = 330.0f;
      decodeNamed(f, "#h28278f396d853835", false, 1, sEnd);
    }
  }
  loadRoll(root);
  std::printf("[credits] remake credits read: %zu pictures, frame %d, logos %d %d, end %d\n", sSnap.byName.size(),
              sFrame.ok ? 1 : 0, sLogo[0].ok ? 1 : 0, sLogo[1].ok ? 1 : 0, sEnd.ok ? 1 : 0);
  return true;
}

bool ready() {
  if (gcLook()) {
    return false;
  }
  if (sState == 0) {
    sState = load() ? 1 : -1;
  }
  return sState == 1;
}

// picture i's texture name for this save's Yoshi colour and Ms. Mowz
std::string picName(int i, int yoshiColor, int mowz) {
  std::string bone = i >= 0 && i < int(sPhotos.size()) ? sPhotos[size_t(i)].bone : std::string();
  if (bone == "stg6_5" || bone == "stg7_6" || bone == "stg8_1") {
    bone += mowz ? "_TYUon" : "_TYUoff";
  }
  const std::string colour = "Snap_" + bone + "." + std::to_string(std::clamp(yoshiColor, 0, 6) + 1);
  if (sSnap.byName.count(colour) != 0) {
    return colour;
  }
  return "Snap_" + bone + ".1";
}

Tex* picture(int i, int yoshiColor, int mowz) {
  const std::string name = picName(i, yoshiColor, mowz);
  if (const auto it = sPics.find(name); it != sPics.end()) {
    return it->second.ok ? &it->second : nullptr;
  }
  if (sPics.size() >= 3) {
    // (only the one shown and the one coming are needed: the others go)
    const std::string keep = sCur >= 0 ? picName(sCur, yoshiColor, mowz) : std::string();
    for (auto it = sPics.begin(); it != sPics.end();) {
      it = it->first == keep ? std::next(it) : sPics.erase(it);
    }
    GXInvalidateTexAll();
  }
  Tex& t = sPics[name];
  if (!decodeNamed(sSnap, name, false, 1, t)) {
    std::printf("[credits] picture %s missing\n", name.c_str());
  }
  return t.ok ? &t : nullptr;
}

// GX state for flat quads on matrix `mtx`: depth tested (the stage in front covers them) or not
void quadState(float (*mtx)[4], bool depth) {
  GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
  GXSetZCompLoc(GX_TRUE);
  GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
  GXSetZMode(depth ? GX_TRUE : GX_FALSE, GX_LEQUAL, GX_FALSE);
  GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, GXColor{0, 0, 0, 0});
  GXSetCullMode(GX_CULL_NONE);
  GXSetNumChans(0);
  GXSetNumTevStages(1);
  GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
  GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
  GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  GXLoadPosMtxImm(mtx, GX_PNMTX0);
  GXSetCurrentMtx(GX_PNMTX0);
}

// one quad x0..x1, y0 (top)..y1 (bottom) at z: tex null = flat colour; alphaOnly = the texture's I8 as alpha
void quad(const Tex* tex, bool alphaOnly, float x0, float y0, float x1, float y1, float z, float u0, float v0,
          float u1, float v1, GXColor c) {
  GXSetTevKColor(GX_KCOLOR0, c);
  if (tex == nullptr) {
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
  } else {
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(const_cast<GXTexObj*>(&tex->obj), GX_TEXMAP0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, alphaOnly ? GX_CC_ONE : GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
  }
  GXBegin(GX_QUADS, GX_VTXFMT0, 4);
  GXPosition3f32(x0, y0, z);
  GXTexCoord2f32(u0, v0);
  GXPosition3f32(x1, y0, z);
  GXTexCoord2f32(u1, v0);
  GXPosition3f32(x1, y1, z);
  GXTexCoord2f32(u1, v1);
  GXPosition3f32(x0, y1, z);
  GXTexCoord2f32(u0, v1);
  GXEnd();
}

// the UI picture's units (1920 x 1080 about its middle, y up) on the screen's plane
float scrX(float ux) { return ux * (2.0f * kScrHalfW / kUiW); }
float scrY(float uy) { return kScrH * 0.5f + uy * (kScrH / kUiH); }

// which picture the roll is on. With the remake's staff-roll music: the stage script's times. With the GameCube's:
// the GameCube roll's picture (gcPicture, -1 before its first) spread over the remake's (also when the script's times
// couldn't be read). The last only once the game's roll asks for its last picture (and then at once, whatever the time)
int pictureAt(int frame, int final, int gcPicture, int remakeMusic) {
  const int last = photoLast();
  if (last < 1) {
    return 0;
  }
  if (final) {
    return last;
  }
  if (!remakeMusic || !sPhotosTimed) {
    return std::clamp(std::max(gcPicture, 0) * last / kGcPictures, 0, last - 1);
  }
  const float t = float(frame) / 60.0f;
  for (int i = 0; i < last; i++) {
    if (t < sPhotos[size_t(i)].until) {
      return i;
    }
  }
  return last - 1; // (the game's roll runs longer: the chapter's last picture stays until it asks)
}

// the iris's scale at the roll's frame (IrisIn's keys, straight between them)
float irisScale(int frame) {
  const float f = float(frame - kIrisStart) * 0.5f;
  if (f <= 0.0f) {
    return kIrisKeys[0][1];
  }
  const int n = int(sizeof(kIrisKeys) / sizeof(kIrisKeys[0]));
  for (int i = 1; i < n; i++) {
    if (f < kIrisKeys[i][0]) {
      const float a = (f - kIrisKeys[i - 1][0]) / (kIrisKeys[i][0] - kIrisKeys[i - 1][0]);
      return kIrisKeys[i - 1][1] + (kIrisKeys[i][1] - kIrisKeys[i - 1][1]) * a;
    }
  }
  return kIrisKeys[n - 1][1];
}

// the 2D layer's matrix: the 3D camera's projection with the eye at 240 / tan(12.5 degrees) looking at the origin
// (as end_00.c's closing caption), so a unit is a pixel of the game's 480-high screen
void screenState() {
  Mtx m;
  PSMTXIdentity(m);
  m[2][3] = -240.0f / std::tan(0.21816616f);
  quadState(m, false);
}

// a 2D quad of the remake's UI size (half w x half h, UI units) about (0, y) of the game's screen
void screenQuad(const Tex& t, float halfW, float halfH, float y, int alpha) {
  screenState();
  const float w = halfW * kUiToGame, h = halfH * kUiToGame;
  quad(&t, false, -w, y + h, w, y - h, 0.0f, 0.0f, 0.0f, t.u1, t.v1,
       GXColor{0xFF, 0xFF, 0xFF, uint8_t(std::clamp(alpha, 0, 255))});
}

// a roll line's picture: its text in the font, the face white or gold, the outline dark
void drawRollLine(RollLine& l) {
  l.tried = true;
  std::u32string text = rtex::utf32(l.text.c_str());
  for (char32_t& c : text) {
    if (c != U' ' && !rtex::fontHas(sFont, c)) {
      c = U'?'; // (a letter the font lacks)
    }
  }
  rtex::FontLine line;
  if (text.empty() || !rtex::drawLine(sFont, text, line) || line.w <= 0 || line.h <= 0) {
    return;
  }
  static const uint8_t kGold[3] = {248, 202, 60}, kWhite[3] = {255, 255, 255}, kEdge[3] = {24, 20, 16};
  const hd::Image none;
  const hd::Image img = rtex::colourLine(line, none, l.head ? kGold : kWhite, none, kEdge, 0);
  if (img.w <= 0 || img.h <= 0) {
    return;
  }
  toGx(img, false, 1, l.tex);
  const float h = (l.head ? kTextHead : kTextName) * l.sy;
  l.texH = h;
  l.texW = std::min(float(line.w) * h / float(line.h) * (l.sx / std::max(l.sy, 0.01f)), l.maxW * l.sx);
}

} // namespace

extern "C" int portRemakeCreditsOn(void) { return portRemakeEndStage() && ready() ? 1 : 0; }

extern "C" int portRemakeCreditsNamesOn(void) { return portRemakeCreditsOn() && !sRoll.empty() ? 1 : 0; }

extern "C" void portRemakeCreditsMonitorDraw(float (*view)[4], int frame, int final, int gcPicture, int remakeMusic,
                                             int yoshiColor, int mowz) {
  if (!portRemakeCreditsOn()) {
    return;
  }
  // the picture's In and Out, as the game's frames pass (a new roll starts over)
  if (frame < sLastFrame) {
    sCur = -1;
  }
  const float dt = sLastFrame < 0 ? 0.0f : float(std::clamp(frame - sLastFrame, 0, 10));
  sLastFrame = frame;
  const int want = pictureAt(frame, final, gcPicture, remakeMusic);
  if (sCur < 0) {
    sCur = want;
    sAlpha = 0.0f;
    std::printf("[credits] Yoshi colour %d, Ms. Mowz %s, %s music\n", yoshiColor, mowz ? "in" : "out",
                remakeMusic ? "the remake's" : "the GameCube's");
    std::printf("[credits] frame %d: picture %s\n", frame, picName(sCur, yoshiColor, mowz).c_str()); // (the first too)
  }
  if (want != sCur) {
    sAlpha -= dt / kFadeFrames;
    if (sAlpha <= 0.0f) {
      sAlpha = 0.0f;
      sCur = want;
      std::printf("[credits] frame %d: picture %s\n", frame, picName(sCur, yoshiColor, mowz).c_str());
    }
  } else {
    sAlpha = std::min(1.0f, sAlpha + dt / kFadeFrames);
  }
  Mtx place, mv;
  if (!portRemake3dRecordPlace(kMonitor, place)) {
    return; // (the first frame asks for it; or the screen isn't placed)
  }
  PSMTXConcat(view, place, mv);
  quadState(mv, true);
  // the backdrop over the whole screen
  quad(nullptr, false, -kScrHalfW, kScrH, kScrHalfW, 0.0f, kScrZ, 0, 0, 1, 1,
       GXColor{kBgGrey, kBgGrey, kBgGrey, 0xFF});
  // the picture (fetched ahead: the next one decodes while this one shows, never in the frame it comes in)
  if (Tex* pic = picture(sCur, yoshiColor, mowz); pic != nullptr && sAlpha > 0.0f) {
    // ($TTYD_REMAKE_CREDITS_SNAP_SCALE: the picture's size on the screen for an A/B against the remake's footage;
    // the UI picture's size the remake renders the screen at is not in its files)
    static const float userK = [] {
      const char* e = std::getenv("TTYD_REMAKE_CREDITS_SNAP_SCALE");
      const float v = e != nullptr ? float(std::atof(e)) : 0.0f;
      return v > 0.1f && v < 3.0f ? v : 1.0f;
    }();
    const float k = (sCur == photoLast() ? 0.9f : 1.0f) * userK;
    quad(pic, false, scrX(-kSnapHalfW * k), scrY(kSnapHalfH * k), scrX(kSnapHalfW * k), scrY(-kSnapHalfH * k), kScrZ,
         0.0f, 0.0f, pic->u1, pic->v1, GXColor{0xFF, 0xFF, 0xFF, uint8_t(sAlpha * 255.0f)});
  }
  if (sAlpha >= 1.0f) {
    const int next = remakeMusic ? pictureAt(frame + int(kFadeFrames * 4.0f), final, gcPicture, remakeMusic)
                                 : pictureAt(frame, final, gcPicture + 2, remakeMusic);
    if (next != sCur) {
      picture(next, yoshiColor, mowz);
    }
  }
  // the frame (1940 x 1100 about the middle; the 1920 x 1080 the screen shows of it)
  const GXColor dark{kFrameGrey, kFrameGrey, kFrameGrey, 0xFF};
  if (sFrame.ok) {
    const float cu = 10.0f / 1940.0f, cv = 10.0f / 1100.0f;
    quad(&sFrame, true, -kScrHalfW, kScrH, kScrHalfW, 0.0f, kScrZ, cu * sFrame.u1, cv * sFrame.v1,
         (1.0f - cu) * sFrame.u1, (1.0f - cv) * sFrame.v1, dark);
  }
  // the iris while it opens: dark round its soft hole, the rest of it solid
  const float s = irisScale(frame);
  const float half = kSpotUnit * 0.5f * s; // (UI units)
  if (s < kIrisKeys[sizeof(kIrisKeys) / sizeof(kIrisKeys[0]) - 1][1] && half < kUiW) {
    const float hx = std::min(half, kUiW * 0.5f), hy = std::min(half, kUiH * 0.5f);
    const float l = scrX(-hx), r = scrX(hx), t = scrY(hy), b = scrY(-hy);
    if (sSpot.ok) {
      // (the part of the round hole's square that is on the screen)
      const float u0 = (0.5f - hx / (2.0f * half)) * sSpot.u1, u1 = (0.5f + hx / (2.0f * half)) * sSpot.u1;
      const float v0 = (0.5f - hy / (2.0f * half)) * sSpot.v1, v1 = (0.5f + hy / (2.0f * half)) * sSpot.v1;
      quad(&sSpot, true, l, t, r, b, kScrZ, u0, v0, u1, v1, dark);
    }
    quad(nullptr, false, -kScrHalfW, kScrH, kScrHalfW, t, kScrZ, 0, 0, 1, 1, dark); // above
    quad(nullptr, false, -kScrHalfW, b, kScrHalfW, 0.0f, kScrZ, 0, 0, 1, 1, dark);  // below
    quad(nullptr, false, -kScrHalfW, t, l, b, kScrZ, 0, 0, 1, 1, dark);             // left
    quad(nullptr, false, r, t, kScrHalfW, b, kScrZ, 0, 0, 1, 1, dark);              // right
  }
}

extern "C" void portRemakeCreditsNamesDraw(int frame) {
  if (sRollWaits && rtNamesReady() && float(frame) / 60.0f < kRollStartSec) {
    loadRoll(rootDir());
  }
  if (!portRemakeCreditsNamesOn() || !sFontOk) {
    return;
  }
  // the roll's top line starts just under the screen's foot at 16.5 s and rises 90 units a second
  const float scroll = (float(frame) / 60.0f - kRollStartSec) * kRollSpeed;
  const float rollTop = -kUiH * 0.5f + scroll; // (UI units, y up: the roll's top edge)
  bool stateSet = false;
  int drawnNew = 0;
  for (RollLine& l : sRoll) {
    const float top = rollTop - l.top;
    const float h = (l.head ? kTextHead : kTextName) * l.sy;
    const bool on = top > -kUiH * 0.5f - 4.0f && top - h < kUiH * 0.5f + 4.0f;
    if (!on) {
      if (l.tex.ok && top - h >= kUiH * 0.5f) {
        GXInvalidateTexAll();
        l.tex = Tex{}; // (gone off the top: its picture goes)
      }
      continue;
    }
    if (!l.tried) {
      if (drawnNew >= 2) {
        continue; // (two new lines a frame at most)
      }
      drawnNew++;
      drawRollLine(l);
    }
    if (!l.tex.ok) {
      continue;
    }
    if (!stateSet) {
      screenState();
      stateSet = true;
    }
    const float w = l.texW;
    const float x0 = l.align < 0 ? l.x - w : l.align > 0 ? l.x : l.x - w * 0.5f;
    quad(&l.tex, false, x0 * kUiToGame, top * kUiToGame, (x0 + w) * kUiToGame, (top - l.texH) * kUiToGame, 0.0f,
         0.0f, 0.0f, l.tex.u1, l.tex.v1, GXColor{0xFF, 0xFF, 0xFF, 0xFF});
  }
}

extern "C" void portRemakeCreditsLogoDraw(int which, int alpha) {
  if (!portRemakeCreditsOn() || which < 0 || which > 1 || !sLogo[which].ok || alpha <= 0) {
    return;
  }
  // the logos: IS 840 x 200 at 0.7, Nin 1124 x 508 at 0.5, both in the middle
  if (which == 0) {
    screenQuad(sLogo[0], 420.0f * 0.7f, 100.0f * 0.7f, 0.0f, alpha);
  } else {
    screenQuad(sLogo[1], 562.0f * 0.5f, 254.0f * 0.5f, 0.0f, alpha);
  }
}

extern "C" int portRemakeCreditsEndDraw(int alpha) {
  if (!portRemakeCreditsOn() || !sEnd.ok) {
    return 0;
  }
  if (alpha > 0) {
    screenQuad(sEnd, sEndHalfW, 60.0f, 0.0f, alpha); // (THE END: the middle, 120 high)
  }
  return 1;
}

extern "C" void portRemakeCreditsFree(void) {
  if (sState == 0) {
    return; // (nothing read: every map unload asks)
  }
  if (sState == 1) {
    GXInvalidateTexAll();
    std::printf("[credits] remake credits freed\n");
  }
  sState = 0;
  sSnap = File{};
  sFrame = Tex{};
  sSpot = Tex{};
  sLogo[0] = Tex{};
  sLogo[1] = Tex{};
  sEnd = Tex{};
  sPics.clear();
  sPhotos.clear();
  sPhotosTimed = false;
  sRoll.clear();
  sRollHeight = 0.0f;
  sFont = rtex::Font{};
  sFontOk = false;
  sRollWaits = false;
  sCur = -1;
  sAlpha = 0.0f;
  sLastFrame = -1;
}
