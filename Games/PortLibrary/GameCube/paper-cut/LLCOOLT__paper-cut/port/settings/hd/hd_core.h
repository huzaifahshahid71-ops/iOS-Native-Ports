// HD textures prepared from the player's own disc (docs/HD_TEXTURES.md): the parts that need no GPU and no game.
// The textures' keys (as Aurora's texture packs name them), the GX decoders, the paper-safe pre- and
// post-processing, the classic scalers, the per-texture quality check, the network on the CPU (tests) and the
// file encoders (BC7 DDS, PNG). Plain C++ on RGBA8 images; shared by the game (port/settings/features/
// hd_textures.cpp) and the test tool (tests/port/hd_tool.cpp).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace hd {

// The rules' version: part of each set's folder name, so a change to what is made, or how, starts a new set.
// 2: the alpha by the network, cut-out mips that keep their cover, Lanczos where the network smears.
// 3: a map's or background's network result kept when only the outline check fails and the classic scaler keeps
//    the dark lines no better (outlineNoWorse)
constexpr int kRulesVersion = 3;
// Pixels of context each side of a texture (its wrap mode's neighbours) the network sees; its 18 layers of
// 3x3 reach 18 texels, so a texture's result never depends on what lies past its own padding.
constexpr int kPad = 18;

struct Image {
  int w = 0, h = 0;
  std::vector<uint8_t> px; // RGBA8, rows of w * 4 bytes
  void resize(int width, int height) {
    w = width;
    h = height;
    px.assign(size_t(width) * size_t(height) * 4, 0);
  }
  uint8_t* at(int x, int y) { return px.data() + (size_t(y) * size_t(w) + size_t(x)) * 4; }
  const uint8_t* at(int x, int y) const { return px.data() + (size_t(y) * size_t(w) + size_t(x)) * 4; }
};

enum Wrap { kClamp = 0, kRepeat = 1, kMirror = 2 };

// GX texture formats as the TPLs and Aurora number them
enum GxFormat { kI4 = 0, kI8 = 1, kIA4 = 2, kIA8 = 3, kRGB565 = 4, kRGB5A3 = 5, kRGBA8 = 6, kCMPR = 14 };

// one image of a TPL file
struct TplImage {
  int w = 0, h = 0, format = 0;
  uint32_t dataOffset = 0;
  int wrapS = 0, wrapT = 0;
  int maxLod = 0;
  int levels = 1; // the levels the game samples: its min filter a mip one ? maxLod + 1 : 1
};
// a TPL's images (none if it isn't one, or is damaged)
std::vector<TplImage> parseTpl(const uint8_t* data, size_t size);

// the base level's size in bytes as GX lays it out (GXGetTexBufferSize without mips), 0 for a format not read here
size_t gxBaseSize(int w, int h, int format);
// GX texels (big-endian, tiled) to RGBA8; false for a format not read here
bool decodeGx(const uint8_t* data, size_t size, int w, int h, int format, Image& out);

// What a texture is to the pipeline, and why
enum Kind {
  kNeural = 0, // the network (or the classic scaler, for a pixel-art source or a failed check)
  kSkip = 1,   // left to the game's own texture (and the runtime filter): see why
};
enum Origin { kTtyd = 0, kPm64 = 1 };

// One unique texture to make: its key and its texels
struct Source {
  uint64_t hash = 0; // XXH64 of the base level's texels, seed 0 (Aurora's TextureSourceKey::textureHash)
  int w = 0, h = 0, format = 0;
  int wrapS = 0, wrapT = 0;
  int origin = kTtyd;
  // the source's levels (TplImage::levels): the HD texture's mips stop at the source's own smallest, so a wall seen
  // edge-on is no blurrier than the game draws it (more levels than that read as a smear)
  int levels = 1;
  std::string path; // where it came from (a disc path, "pm64/<sprite>/<raster>/<palette>"): classes and logs
  std::vector<uint8_t> texels;
};
// the texture-pack file name for a source, without extension (Aurora's format_replacement_filename)
std::string keyName(const Source& s);
uint64_t hashTexels(const uint8_t* data, size_t size);

// Classify: kSkip with why set, or kNeural. pixelArt: few colours (a palette's, PM64's sprites): the classic
// pixel-art scaler suits it as well as the network.
int classify(const Source& s, const Image& rgba, std::string& why, bool& pixelArt);

// ---- pre- and post-processing (paper-safe) ----
// alpha is all 0 or 255 (CMPR's punch-through, PM64's 1-bit)
bool binaryAlpha(const Image& img);
bool hasTransparency(const Image& img);
// fills every transparent texel's colour from the nearest opaque ones (a few texels deep, then the average), so no
// scaler sees CMPR's black transparent texels and draws a dark halo round a cut-out
void bleed(Image& img);
// the texture with p texels of its wrap mode's neighbours each side (clamp: the edge repeated)
Image pad(const Image& img, int p, int wrapS, int wrapT);
// a region (x, y, w, h) of an image
Image crop(const Image& img, int x, int y, int w, int h);
// alpha scaled on its own path: bicubic to outW x outH, then for a binary source thresholded at half, so cut
// edges stay crisp with smooth curves; written into out's alpha (out already outW x outH)
void scaleAlpha(const Image& src, Image& out, bool binary);
// out's alpha (4x or more of src) set to src's, thresholded, over each source texel's middle half
void keepCentres(const Image& src, Image& out);
// half size, the bicubic (a = -0.75) of the 2x network's export (realesr-animevideov3-x2: the x4 then halved)
Image halveBicubic(const Image& img);

// the network's input for a texture: bled, opaque, its wrap mode's neighbours round it (kPad each side)
Image networkInput(const Image& rgba, int wrapS, int wrapT);
// the network's input for a texture's alpha (rules 2): the alpha as grey, its wrap mode's neighbours round it; the
// network draws a cut-out's outline as it draws a line, smooth where the source has stairs
Image alphaNetworkInput(const Image& rgba, int wrapS, int wrapT);
// Lanczos-3 of a texture's colour (bled, opaque) to scale x its size: every detail of the source kept, nothing
// invented (what a realistic, busy texture keeps when the network would smear it)
Image lanczosUp(const Image& rgba, int wrapS, int wrapT, int scale);

// What the rules made of a texture (the manifest's "how")
struct Made {
  Image img;
  std::string how;   // "animevideov3", "blend=0.42" (the network's share), "lanczos"
  double kept = 1.0; // the network's detail against Lanczos' (box-downscaled): under ~0.75 it smears
};
// Per-texture rules by disc path (the start of it): what a texture gets whatever the detail measure says
enum Rule { kRuleAuto = 0, kRuleNetwork = 1, kRuleLanczos = 2, kRuleClassic = 3 };
int ruleFor(const std::string& path);
// the network's 4x result for a texture (its core, 4x its size) to the texture made: halved for 2x; its colour
// blended towards Lanczos block by block where the network loses the source's detail (bricks, stone, grain);
// its alpha from alphaUp4 (the network on the alpha; empty: bicubic) kept within a texel of the source's edge,
// thresholded for a cut-out with every source texel's centre kept (no holes in thin blades)
Made networkOutput(const Image& rgba, Image up4, Image alphaUp4, int wrapS, int wrapT, int scale, bool binary,
                   int rule = kRuleAuto);

// ---- the classic scalers (no weights) ----
// MMPX 2x (McGuire and Gagiu, "MMPX Style-Preserving Pixel Art Magnification", JCGT 2021; MIT), written from the
// paper's rules: exact colours, for pixel art (PM64 sprites, alpha masks)
Image mmpx2(const Image& img);
// the edge-following 2x Paper Cut's runtime filter uses (port/src/aurora/upscale_aurora.c), for painted art
Image edge2(const Image& img);
// either, at 2x or 4x (4x is 2x twice); the alpha path applied as for the network
Image classicUp(const Image& src, int scale, bool pixelArt);

// ---- the quality check: the result against its source ----
struct Quality {
  double psnr = 0;     // premultiplied RGB, the result box-downscaled to the source's size
  double alphaIoU = 1; // binary alpha, downscaled and thresholded
  double lineIoU = 1;  // dark outlines (luma under 64), downscaled
  int islands = 0;     // opaque texels the result has where the source has none near
  bool ok = false;
  std::string why;
};
Quality check(const Image& src, const Image& up, bool binary);
// A network result that failed the check on its outlines only: true (keep it) for a map or background texture
// (disc paths m/ and b/) when the classic scaler's result keeps the source's dark lines no better. The outline
// measure (luma under 64) is noisy on dark painted maps: there the classic scaler fails it as badly, and falling
// back to it made the largest map textures blurry and stair-stepped.
bool outlineNoWorse(const std::string& path, const Image& src, const Quality& q, int scale, bool pixelArt,
                    bool binary);

// ---- the network: realesr-animevideov3 (SRVGGNetCompact; BSD-3-Clause, Xintao Wang) ----
struct Layer {
  int in = 0, out = 0;
  bool prelu = false;
  std::vector<float> w; // [out][in][3][3]
  std::vector<float> bias, slope;
};
struct Weights {
  int scale = 4, features = 64;
  uint32_t fnv = 0; // the file's checksum (the manifest's weights id)
  std::vector<Layer> layers;
  bool parse(const uint8_t* data, size_t size, std::string& err);
};
// the network on the CPU (tests, the parity check): rgb (its alpha ignored) to scale x its size, RGB, alpha 255
Image runCpu(const Weights& wts, const Image& rgb);

// ---- files ----
// mips (box, premultiplied), down while both sides stay at least 4. cutout (a binary alpha, drawn alpha-tested):
// each level's alpha thresholded where it covers as much as the top level does, so thin cut-outs (grass blades)
// neither thin out nor break into holes in the distance
// maxLevels: at most that many levels (0: down to 4 texels)
std::vector<Image> mipChain(const Image& img, bool cutout = false, int maxLevels = 0);
// BC7 (mode 6) DDS with its mips (DX10 header); empty if a side isn't a multiple of 4
std::vector<uint8_t> encodeDdsBc7(const Image& img, bool cutout = false, int maxLevels = 0);
// the levels an HD texture of a source keeps: the source's own, plus one per doubling (4x: two)
int hdLevels(const Source& s, int scale);
std::vector<uint8_t> encodePng(const Image& img);
// a file this code wrote (BC7 mode 6 DDS, its top level; or an RGBA8 PNG) back to RGBA8
bool decodeFile(const std::vector<uint8_t>& bytes, Image& out);
// one BC7 block (mode 6 only) to 16 RGBA texels; false for another mode
bool decodeBc7Block(const uint8_t* block, uint8_t out[16][4]);

// PSNR and the largest channel difference of two same-size images (RGB only), for the parity checks
void compare(const Image& a, const Image& b, double& psnr, int& maxDiff, int border = 0);

} // namespace hd
