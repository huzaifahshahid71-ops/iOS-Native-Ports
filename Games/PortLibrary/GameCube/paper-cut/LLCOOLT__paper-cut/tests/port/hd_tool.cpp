// HD textures' test tool (docs/HD_TEXTURES.md; tests/port/hd_check.py drives it). No window, no game: the same
// code the game prepares HD textures with (port/settings/hd), on a plain disc image, with a WebGPU device of its
// own (Dawn).
//
//   hd_tool keys DISC.iso OUT.txt
//       every TPL image of the disc: its texture-pack name, disc path, wrap modes, and what the rules make of it
//   hd_tool build DISC.iso OUTDIR classic|hd 2|4 [--only a/a_mario,m/gor_01] [--limit N] [--png]
//       a set made as the launcher makes it (manifest.txt beside), from the TPLs whose path starts with one of
//       --only's (default every one)
//   hd_tool parity WEIGHTS.pcsr OUTDIR IN.png...
//       the network on each picture (RGB) three ways: alone on the GPU, packed with the others into tiles on the
//       GPU, and on the CPU; writes <name>_gpu.png, _packed.png, _cpu.png and prints how they differ
#include "../../port/settings/hd/hd_core.h"
#include "../../port/settings/hd/hd_gpu.h"

#include <webgpu/webgpu_cpp.h>

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;

namespace {

uint32_t be32(const uint8_t* p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }

std::vector<uint8_t> readAll(const fs::path& p) {
  std::ifstream f(p, std::ios::binary);
  return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}
void writeAll(const fs::path& p, const std::vector<uint8_t>& b) {
  std::ofstream f(p, std::ios::binary);
  f.write(reinterpret_cast<const char*>(b.data()), std::streamsize(b.size()));
}

// a plain GameCube image's files: path -> (offset, size)
struct Iso {
  std::ifstream f;
  std::map<std::string, std::pair<uint32_t, uint32_t>> files;
  bool open(const char* path) {
    f.open(path, std::ios::binary);
    std::vector<uint8_t> boot(0x440);
    if (!f.read(reinterpret_cast<char*>(boot.data()), 0x440) || be32(&boot[0x1C]) != 0xC2339F3D) {
      return false;
    }
    const uint32_t fstOff = be32(&boot[0x424]), fstSize = be32(&boot[0x428]);
    std::vector<uint8_t> fst(fstSize);
    f.seekg(fstOff);
    f.read(reinterpret_cast<char*>(fst.data()), fstSize);
    const uint32_t count = be32(&fst[8]);
    const char* names = reinterpret_cast<const char*>(&fst[count * 12]);
    std::vector<std::pair<uint32_t, std::string>> ends{{count, ""}};
    for (uint32_t i = 1; i < count; i++) {
      while (!ends.empty() && i >= ends.back().first) {
        ends.pop_back();
      }
      const uint32_t word = be32(&fst[i * 12]);
      const std::string name = names + (word & 0xFFFFFF);
      const std::string full = ends.back().second + name;
      if (word >> 24) {
        ends.push_back({be32(&fst[i * 12 + 8]), full + "/"});
      } else {
        files[full] = {be32(&fst[i * 12 + 4]), be32(&fst[i * 12 + 8])};
      }
    }
    return true;
  }
  std::vector<uint8_t> read(const std::pair<uint32_t, uint32_t>& at, size_t max = SIZE_MAX) {
    std::vector<uint8_t> b(std::min<size_t>(at.second, max));
    f.clear();
    f.seekg(at.first);
    f.read(reinterpret_cast<char*>(b.data()), std::streamsize(b.size()));
    return b;
  }
};

struct Tex {
  hd::Source src;
  hd::Image rgba;
};

// every unique TPL image of the disc (by key), with --only's filter
std::vector<Tex> discTextures(Iso& iso, const std::vector<std::string>& only) {
  std::vector<Tex> out;
  std::set<std::string> seen;
  for (const auto& [path, at] : iso.files) {
    if (!only.empty() && std::none_of(only.begin(), only.end(), [&](const std::string& o) { return path.rfind(o, 0) == 0; })) {
      continue;
    }
    const std::vector<uint8_t> head = iso.read(at, 12);
    if (head.size() < 12 || be32(head.data()) != 0x0020AF30) {
      continue;
    }
    const std::vector<uint8_t> data = iso.read(at);
    for (const hd::TplImage& t : hd::parseTpl(data.data(), data.size())) {
      Tex x;
      x.src.w = t.w;
      x.src.h = t.h;
      x.src.format = t.format;
      x.src.wrapS = t.wrapS;
      x.src.wrapT = t.wrapT;
      x.src.levels = t.levels;
      x.src.path = path;
      const size_t bytes = hd::gxBaseSize(t.w, t.h, t.format);
      x.src.texels.assign(data.begin() + t.dataOffset, data.begin() + t.dataOffset + long(bytes));
      x.src.hash = hd::hashTexels(x.src.texels.data(), x.src.texels.size());
      if (seen.insert(hd::keyName(x.src)).second) {
        out.push_back(std::move(x));
      }
    }
  }
  return out;
}

wgpu::Instance sInstance;

wgpu::Device makeDevice() {
  const wgpu::InstanceFeatureName features[] = {wgpu::InstanceFeatureName::TimedWaitAny};
  wgpu::InstanceDescriptor idesc{};
  idesc.requiredFeatureCount = 1;
  idesc.requiredFeatures = features;
  sInstance = wgpu::CreateInstance(&idesc);
  if (!sInstance) {
    return nullptr;
  }
  wgpu::RequestAdapterOptions opts{};
  opts.powerPreference = wgpu::PowerPreference::HighPerformance;
  wgpu::Adapter adapter;
  sInstance.WaitAny(sInstance.RequestAdapter(&opts, wgpu::CallbackMode::WaitAnyOnly,
                                             [&](wgpu::RequestAdapterStatus s, wgpu::Adapter a, wgpu::StringView) {
                                               if (s == wgpu::RequestAdapterStatus::Success) {
                                                 adapter = std::move(a);
                                               }
                                             }),
                    UINT64_MAX);
  if (!adapter) {
    return nullptr;
  }
  wgpu::AdapterInfo info;
  adapter.GetInfo(&info);
  std::printf("adapter: %.*s (%.*s)\n", int(info.device.length), info.device.data, int(info.description.length),
              info.description.data);
  wgpu::DeviceDescriptor ddesc{};
  ddesc.SetUncapturedErrorCallback([](const wgpu::Device&, wgpu::ErrorType type, wgpu::StringView message) {
    std::printf("WebGPU error %d: %.*s\n", int(type), int(message.length), message.data);
    std::exit(3); // (the game's device treats any error as fatal: so does the test)
  });
  wgpu::Device device;
  sInstance.WaitAny(adapter.RequestDevice(&ddesc, wgpu::CallbackMode::WaitAnyOnly,
                                          [&](wgpu::RequestDeviceStatus s, wgpu::Device d, wgpu::StringView) {
                                            if (s == wgpu::RequestDeviceStatus::Success) {
                                              device = std::move(d);
                                            }
                                          }),
                    UINT64_MAX);
  return device;
}

struct Piece {
  int item, sx, sy, w, h, cx, cy, ax = 0, ay = 0;
};

// the network on padded images (hd::networkInput's), packed into tiles as the game packs them: each one's core
// at 4x into outs
void runPacked(hd::GpuNet& net, const std::vector<hd::Image>& padded, std::vector<hd::Image>& outs) {
  const int T = net.tileSize(), core = T - 2 * hd::kPad;
  std::vector<Piece> pieces;
  outs.assign(padded.size(), {});
  for (size_t i = 0; i < padded.size(); i++) {
    const int w = padded[i].w - 2 * hd::kPad, h = padded[i].h - 2 * hd::kPad;
    outs[i].resize(w * 4, h * 4);
    for (int cy = 0; cy < h; cy += core) {
      for (int cx = 0; cx < w; cx += core) {
        pieces.push_back({int(i), cx, cy, std::min(core, w - cx) + 2 * hd::kPad, std::min(core, h - cy) + 2 * hd::kPad,
                          cx, cy});
      }
    }
  }
  size_t next = 0;
  while (next < pieces.size()) {
    hd::Image tile;
    tile.resize(T, T);
    std::vector<Piece> in;
    int x = 0, y = 0, shelf = 0;
    while (next < pieces.size()) {
      Piece p = pieces[next];
      if (x + p.w > T) {
        x = 0;
        y += shelf;
        shelf = 0;
      }
      if (y + p.h > T) {
        break;
      }
      p.ax = x;
      p.ay = y;
      for (int r = 0; r < p.h; r++) {
        std::memcpy(tile.at(x, y + r), padded[size_t(p.item)].at(p.sx, p.sy + r), size_t(p.w) * 4);
      }
      x += p.w;
      shelf = std::max(shelf, p.h);
      in.push_back(p);
      next++;
    }
    net.submit(tile);
    hd::Image out;
    while (!net.poll(out)) {
      if (!net.ready()) {
        std::printf("the network stopped: %s\n", net.error().c_str());
        std::exit(3);
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    for (const Piece& p : in) {
      const int cw = p.w - 2 * hd::kPad, ch = p.h - 2 * hd::kPad;
      for (int r = 0; r < ch * 4; r++) {
        std::memcpy(outs[size_t(p.item)].at(p.cx * 4, p.cy * 4 + r), out.at((p.ax + hd::kPad) * 4, (p.ay + hd::kPad) * 4 + r),
                    size_t(cw) * 16);
      }
    }
  }
}

bool loadWeights(const char* path, hd::Weights& w) {
  const std::vector<uint8_t> b = readAll(path);
  std::string err;
  if (!w.parse(b.data(), b.size(), err)) {
    std::printf("%s: %s\n", path, err.c_str());
    return false;
  }
  return true;
}

int cmdKeys(int argc, char** argv) {
  if (argc < 4) {
    return 2;
  }
  Iso iso;
  if (!iso.open(argv[2])) {
    std::printf("%s: not a plain GameCube image\n", argv[2]);
    return 1;
  }
  std::ofstream out(argv[3]);
  int n = 0, skipped = 0;
  for (Tex& t : discTextures(iso, {})) {
    std::string why;
    bool pixelArt = false;
    const bool decoded = hd::decodeGx(t.src.texels.data(), t.src.texels.size(), t.src.w, t.src.h, t.src.format, t.rgba);
    const int kind = decoded ? hd::classify(t.src, t.rgba, why, pixelArt) : hd::kSkip;
    skipped += kind == hd::kSkip;
    out << hd::keyName(t.src) << ' ' << t.src.path << ' ' << t.src.wrapS << ' ' << t.src.wrapT << ' '
        << (kind == hd::kSkip ? "skip:" + why : pixelArt ? "pixelart" : "make") << '\n';
    n++;
  }
  std::printf("%d unique textures, %d left alone\n", n, skipped);
  return 0;
}

int cmdBuild(int argc, char** argv) {
  if (argc < 6) {
    return 2;
  }
  const bool neural = std::strcmp(argv[4], "hd") == 0;
  const int scale = std::atoi(argv[5]) == 2 ? 2 : 4;
  std::vector<std::string> only;
  int limit = 1 << 30;
  bool png = false;
  std::string weightsPath;
  for (int i = 6; i < argc; i++) {
    if (std::strcmp(argv[i], "--only") == 0 && i + 1 < argc) {
      std::string s = argv[++i];
      for (size_t at = 0; at <= s.size();) {
        const size_t comma = s.find(',', at);
        only.push_back(s.substr(at, comma == std::string::npos ? std::string::npos : comma - at));
        at = comma == std::string::npos ? s.size() + 1 : comma + 1;
      }
    } else if (std::strcmp(argv[i], "--limit") == 0 && i + 1 < argc) {
      limit = std::atoi(argv[++i]);
    } else if (std::strcmp(argv[i], "--png") == 0) {
      png = true;
    } else if (std::strcmp(argv[i], "--weights") == 0 && i + 1 < argc) {
      weightsPath = argv[++i];
    }
  }
  Iso iso;
  if (!iso.open(argv[2])) {
    std::printf("%s: not a plain GameCube image\n", argv[2]);
    return 1;
  }
  const fs::path dir = argv[3];
  fs::create_directories(dir);
  std::ofstream manifest(dir / "manifest.txt", std::ios::app);
  hd::Weights weights;
  hd::GpuNet net;
  bool gpu = false;
  if (neural) {
    if (weightsPath.empty() || !loadWeights(weightsPath.c_str(), weights)) {
      std::printf("hd needs --weights\n");
      return 1;
    }
    std::string err;
    const wgpu::Device device = makeDevice();
    gpu = device && net.init(device, weights, 256, 0, err);
    if (!gpu) {
      std::printf("no GPU network (%s): the classic scaler makes everything\n", err.c_str());
    }
  }
  int made = 0, skipped = 0, fell = 0;
  for (Tex& t : discTextures(iso, only)) {
    if (made + skipped >= limit) {
      break;
    }
    const std::string name = hd::keyName(t.src);
    std::string why;
    bool pixelArt = false;
    if (!hd::decodeGx(t.src.texels.data(), t.src.texels.size(), t.src.w, t.src.h, t.src.format, t.rgba) ||
        hd::classify(t.src, t.rgba, why, pixelArt) == hd::kSkip) {
      manifest << name << " skip " << why << ' ' << t.src.path << '\n';
      skipped++;
      continue;
    }
    const bool binary = hd::binaryAlpha(t.rgba);
    const int s = std::max(t.src.w, t.src.h) > 512 ? std::min(scale, 2) : scale;
    hd::Image result;
    hd::Quality q;
    std::string how = "classic";
    const int rule = hd::ruleFor(t.src.path);
    if (neural && gpu && !pixelArt && rule != hd::kRuleClassic) {
      // as the game makes it: the colour and (for a texture with transparency) the alpha through the network
      std::vector<hd::Image> ins{hd::networkInput(t.rgba, t.src.wrapS, t.src.wrapT)}, outs;
      const bool alpha = hd::hasTransparency(t.rgba);
      if (alpha) {
        ins.push_back(hd::alphaNetworkInput(t.rgba, t.src.wrapS, t.src.wrapT));
      }
      runPacked(net, ins, outs);
      hd::Made m = hd::networkOutput(t.rgba, std::move(outs[0]), alpha ? std::move(outs[1]) : hd::Image{},
                                     t.src.wrapS, t.src.wrapT, s, binary, rule);
      result = std::move(m.img);
      q = hd::check(t.rgba, result, binary);
      char h[64];
      std::snprintf(h, sizeof(h), "%s,kept=%.2f", m.how.c_str(), m.kept);
      how = h;
      if (hd::outlineNoWorse(t.src.path, t.rgba, q, s, pixelArt, binary)) {
        q.ok = true; // (as the game: a map's network result kept over a classic one no better on its outlines)
      }
      if (!q.ok) {
        manifest << name << " fallback " << q.why << ' ' << t.src.path << '\n';
        fell++;
        result = {};
      }
    }
    if (result.w == 0) {
      result = hd::classicUp(t.rgba, s, pixelArt);
      q = hd::check(t.rgba, result, binary);
      how = pixelArt ? "mmpx" : "classic";
    }
    const bool cutout = binary && hd::hasTransparency(result);
    std::vector<uint8_t> bytes =
        png ? std::vector<uint8_t>{} : hd::encodeDdsBc7(result, cutout, hd::hdLevels(t.src, s));
    const char* ext = ".dds";
    if (bytes.empty()) {
      bytes = hd::encodePng(result);
      ext = ".png";
    }
    writeAll(dir / (name + ext), bytes);
    char line[320];
    std::snprintf(line, sizeof(line), "%s done %s %dx psnr %.1f alpha %.3f line %.3f islands %d %s%s", name.c_str(),
                  how.c_str(), s, q.psnr, q.alphaIoU, q.lineIoU, q.islands, t.src.path.c_str(),
                  q.ok ? "" : (" check " + q.why).c_str());
    manifest << line << '\n';
    made++;
  }
  std::printf("made %d, left alone %d, classic after a failed check %d, into %s\n", made, skipped, fell,
              dir.string().c_str());
  return 0;
}

int cmdParity(int argc, char** argv) {
  if (argc < 5) {
    return 2;
  }
  hd::Weights weights;
  if (!loadWeights(argv[2], weights)) {
    return 1;
  }
  const fs::path dir = argv[3];
  fs::create_directories(dir);
  const wgpu::Device device = makeDevice();
  hd::GpuNet net;
  std::string err;
  if (!device || !net.init(device, weights, 256, 0, err)) {
    std::printf("no GPU network: %s\n", err.c_str());
    return 1;
  }
  std::vector<hd::Image> inputs, padded;
  std::vector<std::string> names;
  for (int i = 4; i < argc; i++) {
    hd::Image img;
    if (!hd::decodeFile(readAll(argv[i]), img)) {
      std::printf("%s: not an RGBA PNG\n", argv[i]);
      return 1;
    }
    names.push_back(fs::path(argv[i]).stem().string());
    inputs.push_back(img);
    // clamp padding, as the ncnn tool pads its tiles' edges
    hd::Image rgb = img;
    for (size_t k = 3; k < rgb.px.size(); k += 4) {
      rgb.px[k] = 255;
    }
    padded.push_back(hd::pad(rgb, hd::kPad, hd::kClamp, hd::kClamp));
  }
  // alone, one at a time
  std::vector<hd::Image> alone(inputs.size());
  for (size_t i = 0; i < inputs.size(); i++) {
    std::vector<hd::Image> o;
    const auto t0 = std::chrono::steady_clock::now();
    runPacked(net, {padded[i]}, o);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    alone[i] = std::move(o[0]);
    std::printf("%s %dx%d: GPU %.1f ms (one tile %.1f ms)\n", names[i].c_str(), inputs[i].w, inputs[i].h, ms,
                net.lastMs());
    writeAll(dir / (names[i] + "_gpu.png"), hd::encodePng(alone[i]));
  }
  // packed together
  std::vector<hd::Image> packed;
  runPacked(net, padded, packed);
  for (size_t i = 0; i < inputs.size(); i++) {
    double psnr;
    int maxDiff;
    hd::compare(alone[i], packed[i], psnr, maxDiff);
    std::printf("%s packed vs alone: PSNR %.2f dB, max %d\n", names[i].c_str(), psnr, maxDiff);
    writeAll(dir / (names[i] + "_packed.png"), hd::encodePng(packed[i]));
    // the CPU's, on the same padded input, cropped as the GPU's is
    const hd::Image cpu4 = hd::runCpu(weights, padded[i]);
    const hd::Image cpu = hd::crop(cpu4, hd::kPad * 4, hd::kPad * 4, inputs[i].w * 4, inputs[i].h * 4);
    hd::compare(alone[i], cpu, psnr, maxDiff);
    std::printf("%s GPU vs CPU: PSNR %.2f dB, max %d\n", names[i].c_str(), psnr, maxDiff);
    writeAll(dir / (names[i] + "_cpu.png"), hd::encodePng(cpu));
  }
  net.shutdown();
  return 0;
}

} // namespace

int main(int argc, char** argv) {
  const char* cmd = argc > 1 ? argv[1] : "";
  int r = 2;
  if (std::strcmp(cmd, "keys") == 0) {
    r = cmdKeys(argc, argv);
  } else if (std::strcmp(cmd, "build") == 0) {
    r = cmdBuild(argc, argv);
  } else if (std::strcmp(cmd, "parity") == 0) {
    r = cmdParity(argc, argv);
  }
  if (r == 2) {
    std::printf("usage: hd_tool keys DISC OUT | build DISC OUTDIR classic|hd 2|4 [--only P,..] [--limit N] [--png] "
                "[--weights F] | parity WEIGHTS OUTDIR IN.png...\n");
  }
  return r;
}
