// Remake icons' test tool (docs/REMAKE_ICONS.md). No window, no game: the reader the launcher uses
// (port/settings/hd/remake_tex.*), run against a folder the player extracted from their own copy of the remake.
// Prints names and layouts only; pictures it writes stay on this computer (never commit them).
//
//   remake_tool list FILE...
//       each BNTX in each file (a .bntx, a .bfres or a SARC, Zstandard or not): its textures' names, formats,
//       sizes, tile modes, block heights, mips
//   remake_tool dump FILE OUTDIR [NAME_PREFIX]
//       each texture (mip 0) as OUTDIR/<texture name>.png
//   remake_tool ui DISCDIR ROMFS OUTDIR [--png]
//       the menus-and-windows set as the launcher makes it (remake_ui.h), from the disc's files extracted under
//       DISCDIR (f/msgWindow.tpl, ...) and the extracted remake folder ROMFS
//   remake_tool make DISCDIR ROMFS OUTDIR [--png]
//       the set as the launcher makes it (DISCDIR: the disc's icon.tpl and battle/common/battle_common.tpl)
//   remake_tool tattle ROMFS OUTDIR
//       the Tattle pictures as the launcher makes them
//   remake_tool packcheck DIR...
//       the compressed remake textures' blocks against the decoder, and what each tier keeps compressed
#include "../../port/settings/hd/hd_core.h"
#include "../../port/settings/hd/remake_icons.h"
#include "../../port/settings/hd/remake_tex.h"
#include "../../port/settings/hd/remake_ui.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

void writeAll(const fs::path& p, const std::vector<uint8_t>& b) {
  std::ofstream f(p, std::ios::binary);
  f.write(reinterpret_cast<const char*>(b.data()), std::streamsize(b.size()));
}

int list(int argc, char** argv) {
  for (int i = 2; i < argc; i++) {
    std::vector<uint8_t> data;
    if (!rtex::readFile(argv[i], data)) {
      std::printf("%s: unreadable\n", argv[i]);
      continue;
    }
    const auto offs = rtex::findBntx(data.data(), data.size());
    std::printf("%s: %zu bytes, magic %.4s, %zu BNTX\n", argv[i], data.size(), reinterpret_cast<char*>(data.data()),
                offs.size());
    for (size_t o : offs) {
      rtex::Bntx b;
      std::string err;
      if (!rtex::parseBntx(data.data() + o, data.size() - o, b, err)) {
        std::printf("  @%zx: %s\n", o, err.c_str());
        continue;
      }
      for (const auto& t : b.textures) {
        std::printf("  %-40s %-9s %4dx%-4d d%d a%d mips %d tile %d bh %d dim %d sel %08X\n", t.name.c_str(),
                    rtex::fmtName(t.format), t.w, t.h, t.depth, t.arrays, t.mips, t.tileMode, t.blockHeightLog2,
                    t.dim, t.compSel);
      }
    }
  }
  return 0;
}

// packcheck DIR...: the compressed remake textures (remake_3d.cpp packInto) checked against the decoder. For each
// BC1/BC3/BC7/ASTC texture with channels as stored: every stored level's blocks (rtex::levelBlocks) are the size
// Aurora uploads (whole blocks, row by row) and decode, block by block, to the texels decodeTextureLevel gives.
// Then, per tier cap (1024, 512, 256), what packInto's size rules keep compressed and the memory it takes against
// the RGBA8 it replaces (the device's support and the flat/grey checks left out). Exit 1 on any mismatch.
int packcheck(int argc, char** argv) {
  struct Tier {
    int cap;
    uint64_t textures = 0, packed = 0, bytesPacked = 0, bytesRgba = 0;
  } tiers[3] = {{1024}, {512}, {256}};
  uint64_t files = 0, checked = 0, levels = 0, bad = 0;
  for (int a = 2; a < argc; a++) {
    std::error_code ec;
    for (fs::recursive_directory_iterator it(argv[a], ec), end; !ec && it != end; it.increment(ec)) {
      const std::string p = it->path().string();
      if (!it->is_regular_file() || (p.find(".bfres") == std::string::npos && p.find(".bntx") == std::string::npos)) {
        continue;
      }
      std::vector<uint8_t> data;
      if (!rtex::readFile(p, data)) {
        continue;
      }
      files++;
      for (size_t o : rtex::findBntx(data.data(), data.size())) {
        rtex::Bntx b;
        std::string err;
        if (!rtex::parseBntx(data.data() + o, data.size() - o, b, err)) {
          continue;
        }
        for (const auto& t : b.textures) {
          const uint32_t ty = t.format >> 8, var = t.format & 0xFF;
          const bool fmtOk = ty == rtex::kBC1 || ty == rtex::kBC3 || ty == rtex::kBC7 ||
                             (ty >= rtex::kASTC4x4 && ty <= rtex::kASTC12x12);
          int bw = 0, bh = 0, bpb = 0;
          if (!fmtOk || (var != 1 && var != 6) || (t.compSel != 0 && t.compSel != 0x05040302u) || t.depth > 1 ||
              t.dim > 2 || !rtex::fmtBlock(t.format, bw, bh, bpb)) {
            continue;
          }
          const int stored = std::max<int>(1, int(t.mipOffsets.size()));
          // the blocks against the decoder, every stored level (big ones: the first two levels only)
          for (int l = 0; l < stored && (l < 2 || std::max(t.w, t.h) <= 2048); l++) {
            std::vector<uint8_t> lin;
            int w = 0, h = 0;
            if (!rtex::levelBlocks(b, t, l, lin, w, h, err)) {
              break;
            }
            levels++;
            const int wb = (w + bw - 1) / bw, hb = (h + bh - 1) / bh;
            if (lin.size() != size_t(wb) * size_t(hb) * size_t(bpb)) {
              std::printf("SIZE %s %s level %d: %zu bytes, %d x %d blocks\n", p.c_str(), t.name.c_str(), l,
                          lin.size(), wb, hb);
              bad++;
              continue;
            }
            hd::Image im;
            if (!rtex::decodeTextureLevel(b, t, l, im, err)) {
              continue;
            }
            uint8_t tmp[144 * 4];
            bool same = true;
            for (int by = 0; by < hb && same; by++) {
              for (int bx = 0; bx < wb && same; bx++) {
                const uint8_t* blk = &lin[(size_t(by) * size_t(wb) + size_t(bx)) * size_t(bpb)];
                if (ty == rtex::kBC1) {
                  rtex::decodeBc1(blk, tmp, true);
                } else if (ty == rtex::kBC3) {
                  rtex::decodeBc3(blk, tmp);
                } else if (ty == rtex::kBC7) {
                  rtex::decodeBc7(blk, tmp);
                } else {
                  rtex::decodeAstc(blk, bw, bh, tmp);
                }
                for (int y = 0; y < bh && same; y++) {
                  for (int x = 0; x < bw && same; x++) {
                    const int px = bx * bw + x, py = by * bh + y;
                    if (px < w && py < h) {
                      same = std::memcmp(im.at(px, py), tmp + (y * bw + x) * 4, 4) == 0;
                    }
                  }
                }
              }
            }
            if (!same) {
              std::printf("TEXELS %s %s level %d differ\n", p.c_str(), t.name.c_str(), l);
              bad++;
            }
          }
          checked++;
          // packInto's size rules per tier
          for (Tier& tr : tiers) {
            int level = 0;
            while (level + 1 < stored && ((t.w >> level) > tr.cap || (t.h >> level) > tr.cap)) {
              level++;
            }
            const int lw = std::max(1, t.w >> level), lh = std::max(1, t.h >> level);
            // the RGBA8 kept otherwise: the level within the cap (halved further if none is), with a full chain
            int rw = lw, rh = lh;
            while (rw > tr.cap || rh > tr.cap) {
              rw = std::max(1, rw / 2);
              rh = std::max(1, rh / 2);
            }
            const uint64_t rgba = uint64_t(rw) * uint64_t(rh) * 4 * 4 / 3;
            tr.textures++;
            tr.bytesRgba += rgba;
            if (lw > tr.cap || lh > tr.cap || lw % bw != 0 || lh % bh != 0) {
              tr.bytesPacked += rgba;
              continue;
            }
            uint64_t bytes = 0;
            for (int l = level; l < stored; l++) {
              const int w = std::max(1, t.w >> l), h = std::max(1, t.h >> l);
              bytes += uint64_t((w + bw - 1) / bw) * uint64_t((h + bh - 1) / bh) * uint64_t(bpb);
            }
            tr.packed++;
            tr.bytesPacked += bytes;
          }
        }
      }
    }
  }
  std::printf("packcheck: %llu files, %llu textures, %llu levels checked, %llu mismatches\n",
              (unsigned long long)files, (unsigned long long)checked, (unsigned long long)levels,
              (unsigned long long)bad);
  for (const Tier& tr : tiers) {
    std::printf("  cap %4d: %llu of %llu kept compressed; %llu MB instead of %llu MB as RGBA8 (%.0f%%)\n", tr.cap,
                (unsigned long long)tr.packed, (unsigned long long)tr.textures,
                (unsigned long long)(tr.bytesPacked >> 20), (unsigned long long)(tr.bytesRgba >> 20),
                tr.bytesRgba ? 100.0 * double(tr.bytesPacked) / double(tr.bytesRgba) : 0.0);
  }
  return bad == 0 ? 0 : 1;
}

int dump(int argc, char** argv) {
  if (argc < 4) {
    return 2;
  }
  const std::string prefix = argc > 4 ? argv[4] : "";
  std::vector<uint8_t> data;
  if (!rtex::readFile(argv[2], data)) {
    std::printf("unreadable\n");
    return 1;
  }
  fs::create_directories(argv[3]);
  int n = 0;
  for (size_t o : rtex::findBntx(data.data(), data.size())) {
    rtex::Bntx b;
    std::string err;
    if (!rtex::parseBntx(data.data() + o, data.size() - o, b, err)) {
      continue;
    }
    for (const auto& t : b.textures) {
      if (!prefix.empty() && t.name.rfind(prefix, 0) != 0) {
        continue;
      }
      hd::Image img;
      if (!rtex::decodeTexture(b, t, img, err)) {
        std::printf("%s: %s\n", t.name.c_str(), err.c_str());
        continue;
      }
      writeAll(fs::path(argv[3]) / (t.name + ".png"), hd::encodePng(img));
      n++;
    }
  }
  std::printf("%d textures\n", n);
  return 0;
}

std::vector<uint8_t> readRaw(const char* p) {
  std::ifstream f(p, std::ios::binary);
  return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

// the disc's icon.tpl images: OUTDIR/<index>.png and OUTDIR/index.tsv (index, size, format, texture-pack name, the
// icon ids (icon.bin) that draw with it)
int gc(int argc, char** argv) {
  (void)argc;
  const std::vector<uint8_t> tpl = readRaw(argv[2]), bin = readRaw(argv[3]);
  fs::create_directories(argv[4]);
  const auto images = hd::parseTpl(tpl.data(), tpl.size());
  std::vector<std::string> users(images.size());
  for (const auto& u : rtex::iconUsers(bin.data(), bin.size(), int(images.size()))) {
    char id[8];
    std::snprintf(id, sizeof id, "%03X", u.first);
    for (int t : u.second) {
      users[size_t(t)] += (users[size_t(t)].empty() ? "" : ",") + std::string(id);
    }
  }
  std::ofstream tsv(fs::path(argv[4]) / "index.tsv");
  for (size_t i = 0; i < images.size(); i++) {
    const auto& t = images[i];
    hd::Source s;
    s.w = t.w;
    s.h = t.h;
    s.format = t.format;
    const size_t bytes = hd::gxBaseSize(t.w, t.h, t.format);
    s.hash = hd::hashTexels(tpl.data() + t.dataOffset, bytes);
    hd::Image img;
    if (hd::decodeGx(tpl.data() + t.dataOffset, bytes, t.w, t.h, t.format, img)) {
      writeAll(fs::path(argv[4]) / (std::to_string(i) + ".png"), hd::encodePng(img));
    }
    tsv << i << '\t' << t.w << '\t' << t.h << '\t' << t.format << '\t' << hd::keyName(s) << '\t' << users[i] << '\n';
  }
  std::printf("%zu images\n", images.size());
  return 0;
}

// the set as the launcher makes it, from the disc's icon.tpl and the remake's icon set
// DISCDIR: the disc's files (icon.tpl, battle/common/battle_common.tpl); ROMFS: the extracted remake folder
rtex::RemakeReader romfsReader(const std::string& romfs) {
  return [romfs](const std::string& path, std::vector<uint8_t>& out) { return rtex::readFile(romfs + "/" + path, out); };
}

int make(int argc, char** argv) {
  std::vector<std::vector<uint8_t>> tpls;
  for (const char* f : rtex::kDiscFiles) {
    tpls.push_back(readRaw((std::string(argv[2]) + f).c_str()));
  }
  const bool png = argc > 5 && !std::strcmp(argv[5], "--png");
  const auto r = rtex::makeIconSet(tpls, romfsReader(argv[3]), argv[4], !png);
  int rows = 0;
  rtex::iconTable(rows);
  std::printf("%d rows: %d made, %d missing in the remake's set, %d not on this disc, %d failed%s%s\n", rows, r.made,
              r.missing, r.notOnDisc, r.failed, r.error.empty() ? "" : ": ", r.error.c_str());
  return r.error.empty() ? 0 : 1;
}

// the menus-and-windows set as the launcher makes it
int ui(int argc, char** argv) {
  const std::string discDir = argv[2], romfs = argv[3];
  const bool png = argc > 5 && !std::strcmp(argv[5], "--png");
  const auto r = rtex::makeUiSet(
      [&](const std::string& path, std::vector<uint8_t>& out) {
        out = readRaw((discDir + "/" + path).c_str());
        return !out.empty();
      },
      [&](const std::string& path, std::vector<uint8_t>& out) { return rtex::readFile(romfs + "/" + path, out); },
      argv[4], !png);
  int rows = 0;
  rtex::uiTable(rows);
  std::printf("%d rows: %d pieces made, %d rows missing in the remake, %d not on this disc, %d failed%s%s\n", rows,
              r.made, r.missing, r.notOnDisc, r.failed, r.error.empty() ? "" : ": ", r.error.c_str());
  return r.error.empty() ? 0 : 1;
}

int tattle(int argc, char** argv) {
  (void)argc;
  const auto r = rtex::makeTattleSet(romfsReader(argv[2]), argv[3]);
  int rows = 0;
  rtex::tattleTable(rows);
  std::printf("%d rows: %d made, %d missing, %d failed%s%s\n", rows, r.made, r.missing, r.failed,
              r.error.empty() ? "" : ": ", r.error.c_str());
  return r.error.empty() ? 0 : 1;
}

} // namespace

int main(int argc, char** argv) {
  if (argc >= 5 && !std::strcmp(argv[1], "make")) {
    return make(argc, argv);
  }
  if (argc >= 4 && !std::strcmp(argv[1], "tattle")) {
    return tattle(argc, argv);
  }
  if (argc >= 5 && !std::strcmp(argv[1], "gc")) {
    return gc(argc, argv);
  }
  if (argc >= 5 && !std::strcmp(argv[1], "ui")) {
    return ui(argc, argv);
  }
  if (argc >= 3 && !std::strcmp(argv[1], "list")) {
    return list(argc, argv);
  }
  if (argc >= 4 && !std::strcmp(argv[1], "dump")) {
    return dump(argc, argv);
  }
  if (argc >= 3 && !std::strcmp(argv[1], "packcheck")) {
    return packcheck(argc, argv);
  }
  std::fprintf(stderr, "usage: remake_tool list FILE... | dump FILE OUTDIR [PREFIX] | make DISCDIR ROMFS OUTDIR [--png] | "
                       "tattle ROMFS OUTDIR | ui DISCDIR ROMFS OUTDIR [--png]\n");
  return 2;
}
