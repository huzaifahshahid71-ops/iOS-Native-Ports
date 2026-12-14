#pragma once
// The remake look's stage curtain shadow (port/settings/features/room_curtain.cpp): the curtain model's planar
// shadow as the remake draws it. Its shadow shapes (the casters) are not drawn into the frame: each writes its
// picture's red into a screen target cleared to 1, keeping the minimum; its cloth shapes (the receivers) are drawn
// as usual, then each one's pixels are multiplied by that target as it stood after the casters that come before it
// in the shapes' order (the integer at the end of a shape's name: port/include/port/remake_offs_math.h). So the
// first tier is never shadowed, and nothing but the cloth is touched. Behind the deferred path
// ($TTYD_REMAKE_DEFERRED=1); $TTYD_REMAKE_CURTAIN_SHADOW=0 keeps the plain multiply of the shadow shapes.
#include <cstddef>
#include <cstdint>

namespace rcur {

// (game thread) the curtain's shadow is drawn this way (the deferred path on, the custom draws available)
bool on();

// a shape's picture as remake_3d holds it: level 0 of linear RGBA8 rows, GameCube RGBA8 tiles, or a packed PC
// block format (`fmt` its GX format); `srgb` its texels sRGB-encoded. The key is the picture's own object
struct TexRef {
  const void* key = nullptr;
  const uint8_t* bytes = nullptr;
  size_t size = 0;
  int w = 0, h = 0;
  uint32_t fmt = 0;
  bool rows = false;  // linear RGBA8 rows (else tiles, unless fmt is a packed one)
  bool packed = false;
  bool srgb = false;
  int wrapS = 1, wrapT = 1; // GXTexWrapMode
};

struct Shape {
  const char* name = nullptr;   // its name (the order rule reads the trailing integer)
  bool caster = false;          // a shadow shape (else a cloth shape)
  float fallback = 0.75f;       // a caster's red when its picture can't be read
  float mv[3][4]{};             // the model-view its draw loaded
  float srt[2][4]{{1, 0, 0, 0}, {0, 1, 0, 0}}; // its colour picture's UV transform
  bool srtOn = false;
  const float* pos = nullptr;   // the positions it was drawn from (xyz)
  const float* uv = nullptr;    // its first UV set (uv)
  size_t nv = 0;
  const uint32_t* idx = nullptr; // its triangle list
  size_t ni = 0;
  TexRef tex;                   // its colour picture (key nullptr: none)
  float alphaRef = -1.0f;       // a cloth shape's cut-out (its alpha test, 0..1), or -1: none
};

// (game thread, inside the curtain model's draw) one shape just reached its draw. True: the shape is the curtain
// shadow's (a caster): GX must not draw it
bool take(const Shape& s);
// (game thread, after the curtain model's draw) the casters into the target, the cloth multiplied; nothing when no
// shape was taken
void flush();
// (game thread) a remake room changed (with rdef::roomChanged): no picture counts as sent any more (a Tex address
// the next room reuses would show the last one's), the worker's copies dropped with the next packet
void roomChanged();

} // namespace rcur
