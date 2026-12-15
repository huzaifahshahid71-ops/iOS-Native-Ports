// Remake icons (docs/REMAKE_ICONS.md): the reader for the player's own extracted Switch remake folder, plain C++, no
// game and no GPU. Zstandard files, BNTX texture sets (also the one inside a BFRES model), Tegra X1 block-linear
// textures, and the BC1-BC7 and ASTC decoders the icons need. Written from public format descriptions only; it
// never opens packed game files (no keys, no decryption). Shared by the launcher's job
// (port/settings/features/remake_icons.cpp) and the test tool (tests/port/remake_tool.cpp).
#pragma once

#include "hd_core.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace rtex {

// a whole Zstandard file in memory to its plain bytes; false if it isn't one or is damaged (or zstd isn't built in)
bool unzstd(const uint8_t* data, size_t size, std::vector<uint8_t>& out);
// a file read whole, unpacked if it is Zstandard (.zst); false if unreadable
bool readFile(const std::string& path, std::vector<uint8_t>& out);
// A file read ahead (12-05): read whole and unpacked by a thread of its own, readFile then takes its bytes (waits for
// the read if it is under way; reads it itself if it hasn't begun). A room's files asked for behind its cover, so the
// game thread's reads of them aren't its disk's waits. At most 160 MB read and not taken. $TTYD_REMAKE_READAHEAD=0: off
void readAhead(const std::string& path);
// every file read ahead and not taken let go (a room change: the last room's left over)
void readAheadDrop();

// The remake's folder as its readers see it: a plain folder, or on Android a folder picked with the system's picker
// (port/remake_music.h's PORT_REMAKE_TREE_ROOT: its paths answered from the picked tree, nothing copied). Every
// reader of the remake's files asks these, never std::filesystem, for paths under the remake's root.
bool exists(const std::string& path);
bool isDir(const std::string& path);
bool isFile(const std::string& path);
// a folder's entries: name, and whether it is a folder; empty when there are none or it can't be read
struct Entry {
  std::string name;
  bool folder = false;
};
std::vector<Entry> listDir(const std::string& dir);
// the folders the remake's readers try as their root, the linked folder's first: $TTYD_REMAKE_ROOT when set, then
// the linked folder, its romfs folder, and the folders above (each with its romfs); a picked tree on Android: its
// root and romfs folder (PORT_REMAKE_TREE_ROOT)
std::vector<std::string> rootTries();

// BNTX texture formats (the high byte of the format word)
enum Fmt {
  kR8 = 0x02, kR8G8 = 0x09, kR8G8B8A8 = 0x0B, kB8G8R8A8 = 0x0C,
  kBC1 = 0x1A, kBC2 = 0x1B, kBC3 = 0x1C, kBC4 = 0x1D, kBC5 = 0x1E, kBC6 = 0x1F, kBC7 = 0x20,
  kASTC4x4 = 0x2D, kASTC12x12 = 0x3A,
};
// a format's block size in texels and bytes per block; false if this reader doesn't decode it
bool fmtBlock(uint32_t fmt, int& bw, int& bh, int& bytes);
const char* fmtName(uint32_t fmt);

// one texture of a BNTX
struct Texture {
  std::string name;
  uint32_t format = 0;      // the full word (type << 8 | variant)
  int w = 0, h = 0, depth = 1, arrays = 1, mips = 1;
  int tileMode = 0;         // 0 block-linear, 1 linear
  int blockHeightLog2 = 0;  // GOBs per block, log2 (mip 0)
  int dim = 0;
  uint32_t compSel = 0;     // channel mapping (4 bytes: R, G, B, A sources)
  size_t dataOffset = 0;    // mip 0's bytes in the BNTX
  size_t dataSize = 0;      // all mips' bytes
  std::vector<size_t> mipOffsets; // each mip's bytes in the BNTX (mip 0's is dataOffset)
};
struct Bntx {
  std::vector<Texture> textures;
  const uint8_t* base = nullptr; // the BNTX's bytes (kept by the caller)
  size_t size = 0;
};
// a BNTX at data; false if it isn't one or is damaged
bool parseBntx(const uint8_t* data, size_t size, Bntx& out, std::string& err);
// the BNTX files a container holds: a BNTX itself, or a BFRES (its embedded texture file), or a SARC (each member
// that is either); offsets into data
std::vector<size_t> findBntx(const uint8_t* data, size_t size);

// Tegra X1 block-linear to linear, in format blocks: w and h in blocks, bpb bytes per block, bhLog2 GOBs per block
// (log2); src at least the padded size. Returns linear rows of w * bpb bytes.
std::vector<uint8_t> deswizzle(const uint8_t* src, size_t srcSize, int w, int h, int bpb, int bhLog2);

// mip 0 of a texture (array layer 0) to RGBA8, the channel mapping applied; false if the format isn't read here
bool decodeTexture(const Bntx& b, const Texture& t, hd::Image& out, std::string& err);
// the texture's own mip `level` (its stored smaller copy) to RGBA8, as decodeTexture; level 0 is decodeTexture. False
// (err set) when it has no such level or its bytes are out of range: the caller decodes mip 0 instead
bool decodeTextureLevel(const Bntx& b, const Texture& t, int level, hd::Image& out, std::string& err);

// the texture's mip `level` (array layer 0) as stored, undecoded: its format blocks in linear rows (block-linear
// undone), w x h its size in texels; false (err set) as decodeTextureLevel. A GPU that samples the format takes it
// as it is (remake_3d.cpp: compressed remake textures)
bool levelBlocks(const Bntx& b, const Texture& t, int level, std::vector<uint8_t>& lin, int& w, int& h,
                 std::string& err);

// block decoders: one block to bw x bh RGBA8 texels (row-major, 4 bytes each)
void decodeBc1(const uint8_t* blk, uint8_t* out, bool punchThrough);
void decodeBc2(const uint8_t* blk, uint8_t* out);
void decodeBc3(const uint8_t* blk, uint8_t* out);
void decodeBc4(const uint8_t* blk, uint8_t* out); // R in RGB, alpha 255
void decodeBc5(const uint8_t* blk, uint8_t* out); // R, G, B 0, alpha 255
void decodeBc5s(const uint8_t* blk, uint8_t* out); // the signed variant (normal maps), -1..1 as 0..255
bool decodeBc7(const uint8_t* blk, uint8_t* out);
// ASTC, LDR 2D blocks (bw x bh texels, 16 bytes): the Tattle pictures. False (and magenta) for a block this
// decoder doesn't read (HDR, reserved modes)
bool decodeAstc(const uint8_t* blk, int bw, int bh, uint8_t* out);

} // namespace rtex
