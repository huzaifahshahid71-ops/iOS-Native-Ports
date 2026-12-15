// The mod browser's platform parts (port/settings/mod_browse.h): a listing's preview picture decoded (GameBanana's
// are JPEGs: Windows' own decoder, WIC; elsewhere PNG only, else the row shows a tile), and where the player's
// Downloads folder is (computers only). Kept apart so windows.h stays out of the drawing's file.
#include "../mod_browse.h"

#include <SDL3/SDL.h>

#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <shlobj.h>
#include <wincodec.h>
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "shell32.lib")
#endif

namespace {

bool isPng(const std::vector<uint8_t>& b) { return b.size() > 8 && std::memcmp(b.data(), "\x89PNG", 4) == 0; }

// a surface as RGBA, at most maxSide across
bool fromSurface(SDL_Surface* s, int maxSide, int& w, int& h, std::vector<uint8_t>& rgba) {
  if (s == nullptr) {
    return false;
  }
  SDL_Surface* c = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
  SDL_DestroySurface(s);
  if (c != nullptr && (c->w > maxSide || c->h > maxSide)) {
    const float k = float(maxSide) / float(c->w > c->h ? c->w : c->h);
    SDL_Surface* scaled = SDL_ScaleSurface(c, c->w * k < 1 ? 1 : int(c->w * k), c->h * k < 1 ? 1 : int(c->h * k),
                                          SDL_SCALEMODE_LINEAR);
    SDL_DestroySurface(c);
    c = scaled;
  }
  if (c == nullptr) {
    return false;
  }
  w = c->w;
  h = c->h;
  rgba.resize(size_t(w) * size_t(h) * 4);
  for (int y = 0; y < h; y++) {
    std::memcpy(rgba.data() + size_t(y) * size_t(w) * 4, static_cast<const uint8_t*>(c->pixels) + size_t(y) * size_t(c->pitch),
                size_t(w) * 4);
  }
  SDL_DestroySurface(c);
  return true;
}

#ifdef _WIN32
template <class T> void release(T*& p) {
  if (p != nullptr) {
    p->Release();
    p = nullptr;
  }
}

bool decodeWic(const std::vector<uint8_t>& bytes, int maxSide, int& w, int& h, std::vector<uint8_t>& rgba) {
  const HRESULT co = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  IWICImagingFactory* factory = nullptr;
  IWICStream* stream = nullptr;
  IWICBitmapDecoder* decoder = nullptr;
  IWICBitmapFrameDecode* frame = nullptr;
  IWICBitmapScaler* scaler = nullptr;
  IWICFormatConverter* converter = nullptr;
  bool ok = false;
  UINT fw = 0, fh = 0;
  if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) &&
      SUCCEEDED(factory->CreateStream(&stream)) &&
      SUCCEEDED(stream->InitializeFromMemory(const_cast<BYTE*>(bytes.data()), DWORD(bytes.size()))) &&
      SUCCEEDED(factory->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder)) &&
      SUCCEEDED(decoder->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&fw, &fh)) && fw > 0 && fh > 0 &&
      fw <= 8192 && fh <= 8192) {
    IWICBitmapSource* source = frame;
    UINT tw = fw, th = fh;
    if (int(fw) > maxSide || int(fh) > maxSide) {
      const double k = double(maxSide) / double(fw > fh ? fw : fh);
      tw = UINT(fw * k) < 1 ? 1 : UINT(fw * k);
      th = UINT(fh * k) < 1 ? 1 : UINT(fh * k);
      if (SUCCEEDED(factory->CreateBitmapScaler(&scaler)) &&
          SUCCEEDED(scaler->Initialize(frame, tw, th, WICBitmapInterpolationModeFant))) {
        source = scaler;
      } else {
        tw = fw;
        th = fh;
      }
    }
    if (SUCCEEDED(factory->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(source, GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                        WICBitmapPaletteTypeCustom))) {
      rgba.resize(size_t(tw) * size_t(th) * 4);
      if (SUCCEEDED(converter->CopyPixels(nullptr, tw * 4, UINT(rgba.size()), rgba.data()))) {
        w = int(tw);
        h = int(th);
        ok = true;
      }
    }
  }
  release(converter);
  release(scaler);
  release(frame);
  release(decoder);
  release(stream);
  release(factory);
  if (SUCCEEDED(co)) {
    CoUninitialize();
  }
  return ok;
}

std::string utf8(const wchar_t* text) {
  const int n = WideCharToMultiByte(CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr);
  if (n <= 1) {
    return {};
  }
  std::string out(size_t(n - 1), '\0');
  WideCharToMultiByte(CP_UTF8, 0, text, -1, out.data(), n, nullptr, nullptr);
  return out;
}
#endif

} // namespace

namespace modbrowse_os {

bool decode(const std::vector<uint8_t>& bytes, int maxSide, int& w, int& h, std::vector<uint8_t>& rgba) {
  if (bytes.empty()) {
    return false;
  }
  if (isPng(bytes)) {
    return fromSurface(SDL_LoadPNG_IO(SDL_IOFromConstMem(bytes.data(), bytes.size()), true), maxSide, w, h, rgba);
  }
#ifdef _WIN32
  return decodeWic(bytes, maxSide, w, h, rgba);
#else
  return false; // (macOS, Linux, phones: the row's tile; their decoders are a follow-up)
#endif
}

std::string downloadsDir() {
#if defined(__ANDROID__) || defined(__EMSCRIPTEN__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
  return {};
#else
  if (const char* test = SDL_getenv("TTYD_MODS_DOWNLOADS"); test != nullptr && test[0] != '\0') {
    return test;
  }
  if (SDL_getenv("TTYD_FAST") != nullptr) {
    return {}; // (a test run never looks at the tester's own Downloads: only $TTYD_MODS_DOWNLOADS's)
  }
#ifdef _WIN32
  PWSTR path = nullptr;
  std::string out;
  if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &path)) && path != nullptr) {
    out = utf8(path);
  }
  CoTaskMemFree(path);
  return out;
#else
  const char* home = SDL_getenv("HOME");
  if (home == nullptr || home[0] == '\0') {
    return {};
  }
#if !defined(__APPLE__)
  // Linux: the desktop's own name for it (~/.config/user-dirs.dirs: XDG_DOWNLOAD_DIR="$HOME/Downloads")
  const char* config = SDL_getenv("XDG_CONFIG_HOME");
  const std::string dirs = (config != nullptr && config[0] != '\0' ? std::string(config) : std::string(home) + "/.config") +
                           "/user-dirs.dirs";
  size_t size = 0;
  if (char* text = static_cast<char*>(SDL_LoadFile(dirs.c_str(), &size))) {
    const std::string all(text, size);
    SDL_free(text);
    const size_t at = all.find("XDG_DOWNLOAD_DIR=\"");
    if (at != std::string::npos) {
      const size_t from = at + 18, to = all.find('"', from);
      std::string v = all.substr(from, to == std::string::npos ? std::string::npos : to - from);
      if (v.rfind("$HOME", 0) == 0) {
        v = std::string(home) + v.substr(5);
      }
      if (!v.empty() && v[0] == '/') {
        return v;
      }
    }
  }
#endif
  return std::string(home) + "/Downloads";
#endif
#endif
}

} // namespace modbrowse_os
