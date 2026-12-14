// A replay saved as a video file (port/include/port/video_export.h, docs/VIDEO_EXPORT.md): the export's run.
//
// The game's thread asks for each frame's picture just before it is copied out (portVideoExportBeforeCopyDisp),
// tagged with the replay's frame; Aurora reads the presented picture back and hands it over a frame or two
// later on the GPU's thread (onPicture), where it is only copied into the queue. The mix's quanta come on the
// game's thread (the tap). One thread of the export's own (worker) takes the queue in order: each picture
// scaled into the video's size (the picture's shape kept, black bars round it), the frames the game didn't
// draw or a capture missed filled with the one before, so the video has the replay's frames exactly; the
// sound resampled from 32 kHz to 48 kHz and cut or padded to the video's length; both to the encoder.
// The game waits for the worker when it is more than a few pictures behind (no frame is dropped).
//
// Encoders: the system's (portVideoEncoderSystem: Media Foundation, AVFoundation, MediaCodec), then a system
// ffmpeg on Linux (portVideoEncoderFfmpeg), then a lossless PNG sequence and a WAV file in a folder named as
// the video (here). Never an encoder shipped with Paper Cut (docs/THIRD_PARTY.md).
//
// Tests: $TTYD_VIDEO_ENCODER=png (or ffmpeg) picks that one; with $TTYD_REPLAY_EXIT the program ends once the
// file is written (0, or 6 when it couldn't be), "[video] done: N frames ..." in the log.
#include "port/mem_guard.h"
#include "port/video_export.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "../settings_ui.h"
#include "../file_util.h"

#include <SDL3/SDL.h>
#include <aurora/picture.h>
#include <imgui.h>
#include <zlib.h>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

extern "C" {
int portFieldRate(void);         // vi_aurora.c (port/platform.h)
void salPcSetMuted(int muted);   // hw_pc.c: the device silent (the mix still made)
void portReplayLeaveWith(const char* env, const char* value); // replay.cpp: the game started again as before
}

namespace {

constexpr double kPi = 3.14159265358979323846;

// --- the job queue: pictures and sound, in the order they come ---

struct Job {
  enum Kind { Picture, Audio, End, Cancel } kind = Picture;
  unsigned tag = 0; // a picture's replay frame (1 = the first)
  unsigned w = 0, h = 0;
  std::vector<unsigned char> rgba;
  std::vector<short> pcm; // 32 kHz stereo
};

constexpr int kMaxPictures = 4; // pictures waiting for the worker before the game waits (up to 33 MB each at 4K)

enum State { Off, Capturing, Draining, Finishing, Cancelling, Over };

struct VideoExportShared {
  std::mutex lock;
  std::condition_variable work; // a job for the worker
  std::condition_variable room; // the worker took a picture
  std::deque<std::unique_ptr<Job>> queue;
  std::string error;
  std::string encoderName;
  std::string resultPath; // the file, or the PNG sequence's folder
  std::string path;
  std::string name;
};
// Heap-allocated so detached worker threads never touch destroyed statics on exit().
VideoExportShared& sVideoShared = *new VideoExportShared;
std::mutex& sLock = sVideoShared.lock;
std::condition_variable& sWork = sVideoShared.work;
std::condition_variable& sRoom = sVideoShared.room;
std::deque<std::unique_ptr<Job>>& sQueue = sVideoShared.queue;
int sPictures; // pictures in sQueue (sLock)

std::atomic<int> sState{Off};
std::atomic<bool> sWorkerDone{false};
std::atomic<bool> sFailed{false};
std::atomic<unsigned> sWritten{0}; // video frames given to the encoder
std::atomic<unsigned> sAsked{0}, sAnswered{0};
std::string& sError = sVideoShared.error;       // (sLock)
std::string& sEncoderName = sVideoShared.encoderName; // (sLock)
std::string& sResultPath = sVideoShared.resultPath;  // the file, or the PNG sequence's folder (sLock)
bool sPng;                // (sLock) the PNG sequence was written

std::string& sPath = sVideoShared.path;
std::string& sName = sVideoShared.name;
int sWidth = 1280, sHeight = 720, sFps = 60;
unsigned sTotal;       // the replay's frames: the video's
unsigned sLastTag;     // the last frame a picture was asked for
int sDrainFrames;      // retraces waited for the last pictures
Uint64 sStartTicks;

void fail(const std::string& why) {
  std::lock_guard<std::mutex> lock(sLock);
  if (sError.empty()) {
    sError = why;
  }
  sFailed = true;
}

void push(std::unique_ptr<Job> job) {
  {
    std::lock_guard<std::mutex> lock(sLock);
    if (job->kind == Job::Picture) {
      sPictures++;
    }
    sQueue.push_back(std::move(job));
  }
  sWork.notify_one();
}

// --- on the GPU's thread: the presented picture, copied for the worker ---

void onPicture(void* user, const unsigned char* rgba, unsigned int w, unsigned int h) {
  const unsigned tag = static_cast<unsigned>(reinterpret_cast<uintptr_t>(user));
  if (rgba != nullptr && w != 0 && h != 0 && sState.load() != Off && sState.load() != Over &&
      sState.load() != Cancelling && !sFailed) {
    auto job = std::make_unique<Job>();
    job->kind = Job::Picture;
    job->tag = tag;
    job->w = w;
    job->h = h;
    job->rgba.assign(rgba, rgba + static_cast<size_t>(w) * h * 4);
    push(std::move(job));
  }
  sAnswered++; // (after the push: Draining's end comes once every answer is queued)
}

// --- on the game's thread: the mix's quanta ---

void onAudio(const short* stereo, unsigned frames) {
  if (sState.load() != Capturing) {
    return;
  }
  const unsigned f = portReplayFrame();
  if (f == 0 || f > sTotal) {
    return; // (before the first played frame, or past the last)
  }
  auto job = std::make_unique<Job>();
  job->kind = Job::Audio;
  job->pcm.assign(stereo, stereo + static_cast<size_t>(frames) * 2);
  push(std::move(job));
}

// --- the worker's: the picture into the video's size ---

// a separable tent filter (bilinear going up, the source's pixels averaged going down), its weights for each
// output pixel along one axis
struct Axis {
  std::vector<int> first;   // the first source pixel of each output pixel
  std::vector<int> count;   // how many
  std::vector<float> weights; // count[i] of them for each, in turn
  std::vector<int> at;      // where each output pixel's weights begin
  void build(int src, int dst) {
    first.assign(static_cast<size_t>(dst), 0);
    count.assign(static_cast<size_t>(dst), 0);
    at.assign(static_cast<size_t>(dst), 0);
    weights.clear();
    const double scale = static_cast<double>(dst) / src;
    const double radius = scale < 1.0 ? 1.0 / scale : 1.0;
    for (int i = 0; i < dst; i++) {
      const double c = (i + 0.5) / scale - 0.5;
      int lo = static_cast<int>(std::floor(c - radius)) + 1;
      int hi = static_cast<int>(std::floor(c + radius));
      lo = std::max(lo, 0);
      hi = std::min(hi, src - 1);
      if (hi < lo) {
        lo = hi = std::clamp(static_cast<int>(std::lround(c)), 0, src - 1);
      }
      at[static_cast<size_t>(i)] = static_cast<int>(weights.size());
      first[static_cast<size_t>(i)] = lo;
      count[static_cast<size_t>(i)] = hi - lo + 1;
      double sum = 0;
      for (int j = lo; j <= hi; j++) {
        sum += std::max(0.0, 1.0 - std::fabs(j - c) / radius);
      }
      for (int j = lo; j <= hi; j++) {
        const double w = std::max(0.0, 1.0 - std::fabs(j - c) / radius);
        weights.push_back(static_cast<float>(sum > 0 ? w / sum : 1.0 / (hi - lo + 1)));
      }
    }
  }
};

struct Scaler {
  unsigned srcW = 0, srcH = 0;
  int outW = 0, outH = 0, dw = 0, dh = 0, ox = 0, oy = 0;
  Axis xs, ys;
  std::vector<float> rows; // the horizontal pass: srcH rows of dw pixels, RGB

  void scale(const unsigned char* rgba, unsigned w, unsigned h, unsigned char* out, int W, int H) {
    if (w != srcW || h != srcH || W != outW || H != outH) {
      srcW = w;
      srcH = h;
      outW = W;
      outH = H;
      const double s = std::min(static_cast<double>(W) / w, static_cast<double>(H) / h);
      dw = std::clamp(static_cast<int>(std::lround(w * s)) & ~1, 2, W);
      dh = std::clamp(static_cast<int>(std::lround(h * s)) & ~1, 2, H);
      ox = (W - dw) / 2 & ~1;
      oy = (H - dh) / 2 & ~1;
      xs.build(static_cast<int>(w), dw);
      ys.build(static_cast<int>(h), dh);
      rows.assign(static_cast<size_t>(h) * static_cast<size_t>(dw) * 3, 0.f);
      std::printf("[video] the picture %ux%u into %dx%d at (%d, %d) of %dx%d\n", w, h, dw, dh, ox, oy, W, H);
      std::fflush(stdout);
    }
    // the bars: black (the whole frame first; the picture goes over it)
    for (size_t i = 0, n = static_cast<size_t>(W) * H; i < n; i++) {
      out[i * 4 + 0] = out[i * 4 + 1] = out[i * 4 + 2] = 0;
      out[i * 4 + 3] = 255;
    }
    for (unsigned y = 0; y < h; y++) {
      const unsigned char* src = rgba + static_cast<size_t>(y) * w * 4;
      float* row = rows.data() + static_cast<size_t>(y) * static_cast<size_t>(dw) * 3;
      for (int x = 0; x < dw; x++) {
        const size_t xi = static_cast<size_t>(x);
        const float* wt = xs.weights.data() + xs.at[xi];
        const unsigned char* p = src + static_cast<size_t>(xs.first[xi]) * 4;
        float r = 0, g = 0, b = 0;
        for (int k = 0; k < xs.count[xi]; k++, p += 4) {
          r += wt[k] * p[0];
          g += wt[k] * p[1];
          b += wt[k] * p[2];
        }
        row[x * 3 + 0] = r;
        row[x * 3 + 1] = g;
        row[x * 3 + 2] = b;
      }
    }
    for (int y = 0; y < dh; y++) {
      const size_t yi = static_cast<size_t>(y);
      const float* wt = ys.weights.data() + ys.at[yi];
      unsigned char* o = out + (static_cast<size_t>(oy + y) * W + static_cast<size_t>(ox)) * 4;
      for (int x = 0; x < dw; x++) {
        float r = 0, g = 0, b = 0;
        for (int k = 0; k < ys.count[yi]; k++) {
          const float* p = rows.data() + (static_cast<size_t>(ys.first[yi] + k) * static_cast<size_t>(dw) +
                                          static_cast<size_t>(x)) * 3;
          r += wt[k] * p[0];
          g += wt[k] * p[1];
          b += wt[k] * p[2];
        }
        o[x * 4 + 0] = static_cast<unsigned char>(std::clamp(r + 0.5f, 0.f, 255.f));
        o[x * 4 + 1] = static_cast<unsigned char>(std::clamp(g + 0.5f, 0.f, 255.f));
        o[x * 4 + 2] = static_cast<unsigned char>(std::clamp(b + 0.5f, 0.f, 255.f));
      }
    }
  }
};

// --- the worker's: 32 kHz to 48 kHz (exactly 3/2), a polyphase windowed sinc ---

struct Resampler {
  static constexpr int kHalf = 8; // taps each side
  float coef[3][2 * kHalf];
  std::vector<float> in; // stereo, interleaved; in[0] is input frame `base`
  long long base = 0;
  long long next = 0; // the next output frame
  Resampler() {
    const double fc = 15000.0 / 32000.0; // cut-off, in cycles an input frame (under 48 kHz's and 32 kHz's Nyquist)
    for (int phase = 0; phase < 3; phase++) {
      const double frac = phase / 3.0; // output 3n+phase sits at input 2n + 2*phase/3: its fraction
      const double f = std::fmod(2.0 * frac, 1.0);
      double sum = 0;
      for (int k = 0; k < 2 * kHalf; k++) {
        const double x = (k - kHalf + 1) - f; // tap k at input (floor + k - kHalf + 1)
        const double s = x == 0 ? 1.0 : std::sin(kPi * 2 * fc * x) / (kPi * 2 * fc * x);
        const double w = 0.5 + 0.5 * std::cos(kPi * x / (kHalf + 1));
        coef[phase][k] = static_cast<float>(s * w);
        sum += s * w;
      }
      for (int k = 0; k < 2 * kHalf; k++) {
        coef[phase][k] = static_cast<float>(coef[phase][k] / sum);
      }
    }
  }
  // the input's frames in; the output's that can be made now out
  void run(const short* stereo, size_t frames, std::vector<short>& out) {
    for (size_t i = 0; i < frames * 2; i++) {
      in.push_back(stereo[i]);
    }
    const long long have = base + static_cast<long long>(in.size() / 2);
    for (;;) {
      const long long pos2 = next * 2; // the input position times 3
      const long long whole = pos2 / 3;
      const int phase = static_cast<int>(next % 3);
      if (whole + kHalf >= have) {
        break;
      }
      float l = 0, r = 0;
      for (int k = 0; k < 2 * kHalf; k++) {
        const long long j = whole + k - kHalf + 1;
        if (j < base) {
          continue; // (before the first frame: silence)
        }
        const size_t at = static_cast<size_t>(j - base) * 2;
        l += coef[phase][k] * in[at];
        r += coef[phase][k] * in[at + 1];
      }
      out.push_back(static_cast<short>(std::clamp(std::lround(l), -32768L, 32767L)));
      out.push_back(static_cast<short>(std::clamp(std::lround(r), -32768L, 32767L)));
      next++;
    }
    // what the next outputs no longer need
    const long long keep = (next * 2) / 3 - kHalf;
    if (keep > base + 4096) {
      const size_t drop = static_cast<size_t>(keep - base);
      in.erase(in.begin(), in.begin() + static_cast<std::ptrdiff_t>(drop * 2));
      base = keep;
    }
  }
};

// --- the fallback: a lossless PNG sequence and a WAV file, in a folder ---

struct PngSequence {
  std::string dir;
  int width = 0, height = 0;
  SDL_IOStream* wav = nullptr;
  unsigned long long audioFrames = 0;
  std::vector<unsigned char> raw, packed;

  static void be32(unsigned char* p, unsigned v) {
    p[0] = static_cast<unsigned char>(v >> 24);
    p[1] = static_cast<unsigned char>(v >> 16);
    p[2] = static_cast<unsigned char>(v >> 8);
    p[3] = static_cast<unsigned char>(v);
  }
  static void chunk(std::string& f, const char* type, const unsigned char* data, size_t n) {
    unsigned char head[8];
    be32(head, static_cast<unsigned>(n));
    std::memcpy(head + 4, type, 4);
    f.append(reinterpret_cast<const char*>(head), 8);
    f.append(reinterpret_cast<const char*>(data), n);
    uLong crc = crc32(0L, reinterpret_cast<const Bytef*>(type), 4);
    crc = crc32(crc, data, static_cast<uInt>(n));
    unsigned char tail[4];
    be32(tail, static_cast<unsigned>(crc));
    f.append(reinterpret_cast<const char*>(tail), 4);
  }
  void wavHeader() {
    unsigned char h[44];
    const unsigned rate = PORT_VIDEO_AUDIO_RATE, avg = rate * 4;
    const unsigned data = static_cast<unsigned>(audioFrames * 4), riff = data + 36;
    std::memcpy(h, "RIFF", 4);
    std::memcpy(h + 4, &riff, 4); // (little-endian hosts)
    std::memcpy(h + 8, "WAVEfmt ", 8);
    const unsigned char fmt[16] = {16, 0, 0, 0, 1, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    std::memcpy(h + 16, fmt, 8);
    std::memcpy(h + 24, &rate, 4);
    std::memcpy(h + 28, &avg, 4);
    h[32] = 4;
    h[33] = 0;
    h[34] = 16;
    h[35] = 0;
    std::memcpy(h + 36, "data", 4);
    std::memcpy(h + 40, &data, 4);
    SDL_SeekIO(wav, 0, SDL_IO_SEEK_SET);
    SDL_WriteIO(wav, h, sizeof(h));
    SDL_SeekIO(wav, 0, SDL_IO_SEEK_END);
  }

  static int video(void* self, const unsigned char* rgba, unsigned index) {
    PngSequence& s = *static_cast<PngSequence*>(self);
    const size_t row = static_cast<size_t>(s.width) * 3 + 1;
    s.raw.resize(row * static_cast<size_t>(s.height));
    for (int y = 0; y < s.height; y++) {
      unsigned char* r = s.raw.data() + row * static_cast<size_t>(y);
      const unsigned char* p = rgba + static_cast<size_t>(y) * static_cast<size_t>(s.width) * 4;
      r[0] = 1; // filter: Sub
      unsigned char prev[3] = {0, 0, 0};
      for (int x = 0; x < s.width; x++) {
        for (int c = 0; c < 3; c++) {
          const unsigned char v = p[x * 4 + c];
          r[1 + x * 3 + c] = static_cast<unsigned char>(v - prev[c]);
          prev[c] = v;
        }
      }
    }
    uLongf n = compressBound(static_cast<uLong>(s.raw.size()));
    s.packed.resize(n);
    if (compress2(s.packed.data(), &n, s.raw.data(), static_cast<uLong>(s.raw.size()), 1) != Z_OK) {
      return 0;
    }
    std::string file("\x89PNG\r\n\x1a\n", 8);
    unsigned char ihdr[13];
    be32(ihdr, static_cast<unsigned>(s.width));
    be32(ihdr + 4, static_cast<unsigned>(s.height));
    ihdr[8] = 8;
    ihdr[9] = 2; // RGB
    ihdr[10] = ihdr[11] = ihdr[12] = 0;
    chunk(file, "IHDR", ihdr, 13);
    chunk(file, "IDAT", s.packed.data(), n);
    chunk(file, "IEND", nullptr, 0);
    char name[32];
    std::snprintf(name, sizeof(name), "frame_%06u.png", index);
    return SDL_SaveFile(portfile::join(s.dir, name).c_str(), file.data(), file.size()) ? 1 : 0;
  }
  static int audio(void* self, const short* stereo, unsigned frames) {
    PngSequence& s = *static_cast<PngSequence*>(self);
    if (SDL_WriteIO(s.wav, stereo, static_cast<size_t>(frames) * 4) != static_cast<size_t>(frames) * 4) {
      return 0;
    }
    s.audioFrames += frames;
    return 1;
  }
  static int close(void* self, int keep, char* err, size_t errSize) {
    PngSequence* s = static_cast<PngSequence*>(self);
    bool ok = true;
    if (s->wav != nullptr) {
      s->wavHeader();
      ok = SDL_CloseIO(s->wav);
      s->wav = nullptr;
    }
    if (!ok && err != nullptr) {
      std::snprintf(err, errSize, "audio.wav: %s", SDL_GetError());
    }
    if (!keep) {
      int count = 0;
      if (char** found = SDL_GlobDirectory(s->dir.c_str(), "*", 0, &count)) {
        for (int i = 0; i < count; i++) {
          SDL_RemovePath(portfile::join(s->dir, found[i]).c_str());
        }
        SDL_free(found);
      }
      SDL_RemovePath(s->dir.c_str());
    }
    delete s;
    return ok ? 1 : 0;
  }
};

bool openPng(PortVideoEncoder& enc, const std::string& dir, int w, int h, std::string& why) {
  if (!SDL_CreateDirectory(dir.c_str())) {
    why = std::string(dir) + ": " + SDL_GetError();
    return false;
  }
  auto* s = new PngSequence();
  s->dir = dir;
  s->width = w;
  s->height = h;
  s->wav = SDL_IOFromFile(portfile::join(dir, "audio.wav").c_str(), "wb");
  if (s->wav == nullptr) {
    why = std::string("audio.wav: ") + SDL_GetError();
    delete s;
    return false;
  }
  const unsigned char room[44] = {0}; // the header's place, written at the end
  SDL_WriteIO(s->wav, room, sizeof(room));
  enc.self = s;
  enc.video = PngSequence::video;
  enc.audio = PngSequence::audio;
  enc.close = PngSequence::close;
  enc.name = "PNG sequence and WAV";
  return true;
}

// the PNG sequence's folder: the video's path without .mp4
std::string pngFolder(const std::string& path) {
  const size_t dot = path.find_last_of('.');
  const size_t slash = path.find_last_of("/\\");
  return dot != std::string::npos && (slash == std::string::npos || dot > slash) ? path.substr(0, dot)
                                                                                  : path + " frames";
}

// --- the worker ---

void workerMain() {
  PortVideoEncoder enc{};
  std::string why;
  char err[512] = "";
  bool open = false, png = false;
  const char* pick = SDL_getenv("TTYD_VIDEO_ENCODER"); // tests: png, ffmpeg (else the system's, then on)
  const std::string want = pick != nullptr ? pick : "";
  if (want.empty() || want == "system") {
    open = portVideoEncoderSystem(&enc, sPath.c_str(), sWidth, sHeight, sFps, err, sizeof(err)) != 0;
    if (!open) {
      std::printf("[video] no system encoder: %s\n", err);
    }
  }
#if defined(__linux__) && !defined(__ANDROID__)
  const bool tryFfmpeg = !open && (want.empty() || want == "ffmpeg");
#else
  const bool tryFfmpeg = !open && want == "ffmpeg";
#endif
  if (tryFfmpeg) {
    err[0] = '\0';
    open = portVideoEncoderFfmpeg(&enc, sPath.c_str(), sWidth, sHeight, sFps, err, sizeof(err)) != 0;
    if (!open) {
      std::printf("[video] no ffmpeg: %s\n", err);
    }
  }
  if (!open) {
    png = true;
    open = openPng(enc, pngFolder(sPath), sWidth, sHeight, why);
    if (!open) {
      std::printf("[video] the PNG sequence can't be written either: %s\n", why.c_str());
    }
  }
  std::fflush(stdout);
  {
    std::lock_guard<std::mutex> lock(sLock);
    sEncoderName = open ? enc.name : "";
    sResultPath = png ? pngFolder(sPath) : sPath;
    sPng = png;
  }
  if (!open) {
    fail(why.empty() ? std::string(err) : why);
  } else {
    std::printf("[video] encoder: %s\n", enc.name);
    std::fflush(stdout);
  }

  Scaler scaler;
  Resampler resampler;
  std::vector<unsigned char> frame(static_cast<size_t>(sWidth) * sHeight * 4, 0);
  for (size_t i = 3; i < frame.size(); i += 4) {
    frame[i] = 255; // (black until the first picture)
  }
  std::vector<short> pcm;
  const unsigned long long audioTotal = static_cast<unsigned long long>(sTotal) * PORT_VIDEO_AUDIO_RATE / sFps;
  unsigned long long audioOut = 0;
  unsigned next = 0; // the next video frame
  bool ended = false, cancelled = false;

  auto emitVideo = [&](unsigned upTo) { // frames up to (not with) upTo, as the frame now is
    while (next < upTo && next < sTotal && !sFailed) {
      if (!enc.video(enc.self, frame.data(), next)) {
        fail(std::string("the encoder stopped: ") + enc.name); // (English: off the game's thread)
        break;
      }
      next++;
      sWritten = next;
    }
  };
  auto emitAudio = [&](const short* p, unsigned long long frames) {
    frames = std::min(frames, audioTotal - std::min(audioTotal, audioOut));
    while (frames > 0 && !sFailed) {
      const unsigned n = static_cast<unsigned>(std::min<unsigned long long>(frames, 4800));
      if (!enc.audio(enc.self, p, n)) {
        fail(std::string("the encoder stopped: ") + enc.name); // (English: off the game's thread)
        break;
      }
      p += static_cast<size_t>(n) * 2;
      frames -= n;
      audioOut += n;
    }
  };

  while (!ended && !cancelled) {
    std::unique_ptr<Job> job;
    {
      std::unique_lock<std::mutex> lock(sLock);
      sWork.wait(lock, [] { return !sQueue.empty(); });
      job = std::move(sQueue.front());
      sQueue.pop_front();
      if (job->kind == Job::Picture) {
        sPictures--;
      }
    }
    sRoom.notify_all();
    if (sFailed || !open) {
      if (job->kind == Job::End || job->kind == Job::Cancel) {
        cancelled = true;
      }
      continue; // (the game still sends its frames until it sees the failure: they're dropped)
    }
    switch (job->kind) {
    case Job::Picture:
      if (job->tag >= 1 && job->tag - 1 >= next) {
        emitVideo(job->tag - 1); // (the frames before it no picture came for: the one before again)
        scaler.scale(job->rgba.data(), job->w, job->h, frame.data(), sWidth, sHeight);
        emitVideo(job->tag);
      }
      break;
    case Job::Audio:
      pcm.clear();
      resampler.run(job->pcm.data(), job->pcm.size() / 2, pcm);
      emitAudio(pcm.data(), pcm.size() / 2);
      break;
    case Job::End:
      ended = true;
      break;
    case Job::Cancel:
      cancelled = true;
      break;
    }
  }
  if (ended && open && !sFailed) {
    emitVideo(sTotal); // (the last frames the game drew no new picture for)
    if (audioOut < audioTotal) {
      const std::vector<short> silence(static_cast<size_t>(std::min<unsigned long long>(audioTotal - audioOut, 4800)) * 2, 0);
      while (audioOut < audioTotal && !sFailed) {
        emitAudio(silence.data(), std::min<unsigned long long>(audioTotal - audioOut, silence.size() / 2));
      }
    }
  }
  if (open) {
    err[0] = '\0';
    const bool keep = ended && !sFailed;
    if (!enc.close(enc.self, keep ? 1 : 0, err, sizeof(err)) && keep) {
      fail(std::string("the file couldn't be finished: ") + err);
    }
    if (!keep && !png) {
      SDL_RemovePath(sPath.c_str()); // (an encoder that left something anyway)
    }
  }
  std::printf("[video] the worker is done: %u frames, %llu sound frames%s\n", next, audioOut,
              sFailed ? " (failed)" : cancelled ? " (cancelled)" : "");
  std::fflush(stdout);
  sWorkerDone = true;
}

// --- the end: the result said, the game started again (or a test's program ended) ---

void finish() {
  // (called once sWorkerDone: the worker, detached, has nothing left to do but return)
  portVideoAudioTap = nullptr;
  const bool cancelled = sState.load() == Cancelling;
  sState = Over;
  salPcSetMuted(0);
  std::string error, encoder, path;
  bool png;
  {
    std::lock_guard<std::mutex> lock(sLock);
    error = sError;
    encoder = sEncoderName;
    path = sResultPath;
    png = sPng;
    sQueue.clear();
    sPictures = 0;
  }
  const double secs = static_cast<double>(SDL_GetTicks() - sStartTicks) / 1000.0;
  if (cancelled) {
    std::printf("[video] cancelled at frame %u of %u\n", sWritten.load(), sTotal);
  } else if (sFailed) {
    std::printf("[video] failed: %s\n", error.c_str());
  } else {
    std::printf("[video] done: %u frames, %dx%d at %d fps, %.2f s of video in %.1f s, %s: %s\n", sWritten.load(),
                sWidth, sHeight, sFps, static_cast<double>(sTotal) / sFps, secs, encoder.c_str(), path.c_str());
  }
  std::fflush(stdout);
  if (SDL_getenv("TTYD_REPLAY_EXIT") != nullptr) {
    portMemGuardQuit(); // (the memory guard's record and the run's peak: a clean end)
    std::_Exit(cancelled || sFailed ? 6 : 0);
  }
  const std::string value = cancelled ? std::string("cancel")
                            : sFailed ? "fail\t" + error
                            : png     ? "png\t" + path
                                      : "ok\t" + path;
  portReplayLeaveWith("TTYD_VIDEO_DONE", value.c_str());
}

// --- over the game: the export's progress, and its Cancel ---

void draw(int pageOpen) {
  (void)pageOpen;
  const int state = sState.load();
  if (state == Off || state == Over) {
    return;
  }
  const ImVec2 display = ImGui::GetIO().DisplaySize;
  const float size = ImGui::GetFontSize();
  // the whole window covered: the game plays on under it at its own pace (what is saved is its picture alone)
  ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0, 0), display, IM_COL32(12, 12, 16, 235));
  const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysAutoResize |
                                 ImGuiWindowFlags_NoFocusOnAppearing;
  ImGui::SetNextWindowPos(ImVec2(display.x * 0.5f, display.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSizeConstraints(ImVec2(std::min(display.x - 32.f, size * 22.f), 0.f),
                                      ImVec2(std::max(64.f, display.x - 32.f), std::max(64.f, display.y - 32.f)));
  if (ImGui::Begin("##video_export", nullptr, flags)) {
    ImGui::TextUnformatted(portTr("Exporting video"));
    ImGui::TextWrapped("%s", sName.c_str());
    const unsigned done = sWritten.load();
    const float share = sTotal > 0 ? static_cast<float>(done) / static_cast<float>(sTotal) : 0.f;
    char over[64];
    std::snprintf(over, sizeof(over), "%d%%", static_cast<int>(share * 100.f));
    ImGui::ProgressBar(share, ImVec2(-FLT_MIN, 0), over);
    const double secs = static_cast<double>(SDL_GetTicks() - sStartTicks) / 1000.0;
    const double video = static_cast<double>(done) / sFps;
    ImGui::Text(portTr("Frame %u of %u (%dx%d, %d fps)"), done, sTotal, sWidth, sHeight, sFps);
    if (secs > 1.0 && video > 0) {
      ImGui::Text(portTr("%.1fx real time"), video / secs);
    }
    std::string encoder;
    {
      std::lock_guard<std::mutex> lock(sLock);
      encoder = sEncoderName;
    }
    if (!encoder.empty()) {
      ImGui::TextDisabled(portTr("Encoder: %s"), encoder.c_str());
    }
    if (state == Finishing || state == Draining) {
      ImGui::TextUnformatted(portTr("Finishing the file..."));
    } else if (state == Cancelling) {
      ImGui::TextUnformatted(portTr("Cancelling..."));
    }
    ImGui::BeginDisabled(state != Capturing);
    if (ImGui::Button(portTrLabel("Cancel##video_export_cancel"), ImVec2(size * 7.f, 0))) {
      portVideoExportCancel();
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    portui::hint("Esc or {BACK} cancels: the partial file is removed.");
  }
  ImGui::End();
}

const bool sAdded = [] {
  portSettingsAddOverlay(draw, nullptr);
  return true;
}();

} // namespace

extern "C" int portVideoExporting(void) {
  const int state = sState.load();
  return state != Off && state != Over ? 1 : 0;
}

extern "C" int portVideoExportSpeed(void) { return 64; }

extern "C" void portVideoRgbaToNv12(const unsigned char* rgba, int width, int height, unsigned char* nv12) {
  // BT.709 in the video range, in 8.8 fixed point: Y = 16 + (0.1826 R + 0.6142 G + 0.0620 B) (x 256: 47, 157, 16),
  // Cb = 128 + (-0.1006 R - 0.3386 G + 0.4392 B), Cr = 128 + (0.4392 R - 0.3989 G - 0.0403 B)
  const size_t w = static_cast<size_t>(width);
  unsigned char* uv = nv12 + w * static_cast<size_t>(height);
  for (int y = 0; y < height; y++) {
    const unsigned char* p = rgba + static_cast<size_t>(y) * w * 4;
    unsigned char* o = nv12 + static_cast<size_t>(y) * w;
    for (size_t x = 0; x < w; x++, p += 4) {
      o[x] = static_cast<unsigned char>(16 + ((47 * p[0] + 157 * p[1] + 16 * p[2] + 128) >> 8));
    }
  }
  for (int y = 0; y + 1 < height; y += 2) {
    const unsigned char* a = rgba + static_cast<size_t>(y) * w * 4;
    const unsigned char* b = a + w * 4;
    unsigned char* o = uv + static_cast<size_t>(y / 2) * w;
    for (size_t x = 0; x + 1 < w; x += 2) {
      const int r = a[x * 4] + a[x * 4 + 4] + b[x * 4] + b[x * 4 + 4];
      const int g = a[x * 4 + 1] + a[x * 4 + 5] + b[x * 4 + 1] + b[x * 4 + 5];
      const int bl = a[x * 4 + 2] + a[x * 4 + 6] + b[x * 4 + 2] + b[x * 4 + 6];
      // (four pixels' sums: >> 10 for the average's 8.8)
      o[x] = static_cast<unsigned char>(std::clamp(128 + ((-26 * r - 87 * g + 112 * bl + 512) >> 10), 0, 255));
      o[x + 1] = static_cast<unsigned char>(std::clamp(128 + ((112 * r - 102 * g - 10 * bl + 512) >> 10), 0, 255));
    }
  }
}

extern "C" int portVideoExportStartup(const char* name) {
  const char* path = SDL_getenv("TTYD_VIDEO_EXPORT");
  if (path == nullptr || path[0] == '\0' || sState.load() != Off) {
    return 0;
  }
  if (!portReplayPlaying() || portStateSyncOn()) {
    std::printf("[video] not exported: %s\n", portStateSyncOn() ? "online play is on" : "no replay is playing");
    std::fflush(stdout);
    return 0;
  }
  const char* height = SDL_getenv("TTYD_VIDEO_HEIGHT");
  sHeight = height != nullptr && std::atoi(height) >= 1080 ? 1080 : 720;
  sWidth = sHeight == 1080 ? 1920 : 1280;
  sFps = portFieldRate() > 0 ? portFieldRate() : 60;
  sTotal = portReplayLength();
  sPath = path;
  sName = name != nullptr ? name : "";
  sLastTag = 0;
  sDrainFrames = 0;
  sWritten = 0;
  sAsked = 0;
  sAnswered = 0;
  sFailed = false;
  sWorkerDone = false;
  {
    std::lock_guard<std::mutex> lock(sLock);
    sError.clear();
    sEncoderName.clear();
    sQueue.clear();
    sPictures = 0;
  }
  const size_t slash = sPath.find_last_of("/\\");
  if (slash != std::string::npos) {
    SDL_CreateDirectory(sPath.substr(0, slash).c_str());
  }
  std::printf("[video] exporting '%s' (%u frames) to %s at %dx%d, %d fps\n", sName.c_str(), sTotal, sPath.c_str(),
              sWidth, sHeight, sFps);
  std::fflush(stdout);
  sStartTicks = SDL_GetTicks();
  sState = Capturing;
  portVideoAudioTap = onAudio;
  salPcSetMuted(1); // (heard at many times its speed it would only be noise)
  std::thread(workerMain).detach(); // (never waited for: its end is sWorkerDone)
  return 1;
}

extern "C" void portVideoExportBeforeCopyDisp(void) {
  if (sState.load() != Capturing || sFailed) {
    return;
  }
  const unsigned tag = portReplayFrame();
  if (tag == 0 || tag > sTotal || tag == sLastTag) {
    return;
  }
  sLastTag = tag;
  {
    // the worker more than a few pictures behind: the game waits for it
    std::unique_lock<std::mutex> lock(sLock);
    while (sPictures >= kMaxPictures && !sWorkerDone && !sFailed) {
      sRoom.wait_for(lock, std::chrono::milliseconds(100));
    }
  }
  if (aurora_capture_picture(onPicture, reinterpret_cast<void*>(static_cast<uintptr_t>(tag)))) {
    sAsked++;
  }
}

extern "C" void portVideoExportFrame(void) {
  const int state = sState.load();
  if (state == Off || state == Over) {
    return;
  }
  if (sWorkerDone) {
    finish(); // the end, a cancel, or the encoder's failure
    return;
  }
  // tests: $TTYD_VIDEO_CANCEL_AT=N, a cancel at the replay's frame N (as Esc, B or the Cancel button)
  static const char* sCancelAt = SDL_getenv("TTYD_VIDEO_CANCEL_AT");
  if (state == Capturing && sCancelAt != nullptr && portReplayFrame() >= static_cast<unsigned>(std::atoi(sCancelAt))) {
    portVideoExportCancel();
    return;
  }
  if (state == Capturing && (sFailed || portReplayFinished())) {
    sState = Draining;
    sDrainFrames = 0;
  }
  if (sState.load() == Draining) {
    // every picture asked for answered (a few frames), then the end (or after 3 s: one never came)
    if (sAnswered.load() >= sAsked.load() || ++sDrainFrames > 180) {
      auto job = std::make_unique<Job>();
      job->kind = Job::End;
      push(std::move(job));
      sState = Finishing;
    }
  }
}

extern "C" void portVideoExportCancel(void) {
  const int state = sState.load();
  if (state != Capturing && state != Draining) {
    return;
  }
  std::printf("[video] cancel asked at frame %u\n", sWritten.load());
  std::fflush(stdout);
  sState = Cancelling;
  auto job = std::make_unique<Job>();
  job->kind = Job::Cancel;
  push(std::move(job));
}

extern "C" const char* portVideoFolder(void) {
  static std::string sFolder;
  if (sFolder.empty()) {
    const char* videos = nullptr;
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
    const char* own = SDL_getenv("TTYD_USER_DIR");
    if (own == nullptr || own[0] == '\0') {
      videos = SDL_GetUserFolder(SDL_FOLDER_VIDEOS);
    }
#endif
    sFolder = videos != nullptr && videos[0] != '\0' ? portfile::join(videos, "Paper Cut")
                                                     : portfile::join(portSettingsUserPath(), "Videos");
  }
  return sFolder.c_str();
}

#if !defined(_WIN32) && !defined(__APPLE__) && !defined(__ANDROID__)
// Linux (and the browser): no encoder of the system's to call; a system ffmpeg next (workerMain), then the PNG
// sequence
extern "C" int portVideoEncoderSystem(PortVideoEncoder*, const char*, int, int, int, char* err, size_t errSize) {
  std::snprintf(err, errSize, "none on this system");
  return 0;
}
#endif
