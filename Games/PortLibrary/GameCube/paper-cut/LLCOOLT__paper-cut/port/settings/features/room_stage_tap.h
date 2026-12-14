#pragma once
// The shader-equals-spec gate ($TTYD_REMAKE_DEFERRED_CHECK=1) for the remake look's passes outside the light pass
// (the reflection's trace and blur, the character passes, the decals, the event filters): a small storage buffer each
// pass's shader writes for ~16 fixed pixels only while the check is on (bound at full size; otherwise 16 bytes, and
// the shader tests arrayLength), copied and read back a few frames in, and each term recomputed on the CPU from the
// stage's math header. One log line per term: "[rmdeferred] check: <term> N values, worst E, PASS|FAIL". (Header
// only: each pass's file keeps its own taps.)
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include <webgpu/webgpu_cpp.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace rstap {

inline bool on() {
  static const bool v = [] {
    const char* e = std::getenv("TTYD_REMAKE_DEFERRED_CHECK");
    return e != nullptr && e[0] != '\0' && e[0] != '0';
  }();
  return v;
}

#define RSTAP_LOG(...) (std::printf("[rmdeferred] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

// one term's tally: values compared, the worst difference, the failures (float precision: 1e-5 + 2e-4 |want|)
struct Term {
  const char* name;
  double worst = 0;
  int n = 0, bad = 0;
  double abs = 1e-5, rel = 2e-4;
  void cmp(const float* got, const float* want, int k) {
    for (int i = 0; i < k; i++) {
      const double d = std::fabs(double(got[i]) - double(want[i]));
      const double tol = abs + rel * std::fabs(double(want[i]));
      worst = std::max(worst, std::isfinite(d) ? d : 1e30);
      n++;
      bad += !(d <= tol) ? 1 : 0;
    }
  }
  void cmp1(float got, float want) { cmp(&got, &want, 1); }
};
// the lines: every term, then the stage's sum ("none drawn" when no pixel of the kind was on screen)
template <int N>
inline void report(const char* stage, Term (&terms)[N], int pixels) {
  int bad = 0;
  for (Term& t : terms) {
    bad += t.bad;
    if (pixels == 0) {
      RSTAP_LOG("check: %-20s %3d values, worst 0, none drawn", t.name, 0);
    } else {
      RSTAP_LOG("check: %-20s %3d values, worst %.3g, %s", t.name, t.n, t.worst, t.bad == 0 ? "PASS" : "FAIL");
    }
  }
  RSTAP_LOG("check: %s %d pixels, %s", stage, pixels,
            pixels == 0 ? "none drawn" : bad == 0 ? "PASS (the shader is the spec's math)" : "FAIL");
}

struct Tap {
  const char* label;
  uint64_t bytes;     // the full record (vec4s x 16, after any header)
  uint64_t offSize;   // the binding's size while the check can't copy (the shader writes nothing at that size)
  bool whenRan;       // count only the frames the pass ran (the event filters: checked while a filter is active)
  wgpu::Buffer buf, read;
  int stage = 0;      // 0 idle, 1 copied (map next frame), 3 mapping
  int done = 0;       // checks run (three, two seconds apart)
  unsigned frames = 0;
  bool ranThis = false; // (this frame's pass wrote it)
  bool noneSaid = false;
  unsigned idle = 0;
  std::atomic<int> mapped{0};
  Tap(const char* l, uint64_t b, uint64_t off = 16, bool w = false) : label(l), bytes(b), offSize(off), whenRan(w) {}
};

// (render worker) the buffer the pass binds, made once; bind it with bindSize()
inline const wgpu::Buffer& buffer(const wgpu::Device& dev, Tap& t) {
  if (!t.buf) {
    const wgpu::BufferDescriptor bd{.label = t.label,
                                    .usage = wgpu::BufferUsage::Storage | wgpu::BufferUsage::CopySrc |
                                             wgpu::BufferUsage::CopyDst,
                                    .size = t.bytes};
    t.buf = dev.CreateBuffer(&bd);
    const wgpu::BufferDescriptor rd{
        .label = t.label, .usage = wgpu::BufferUsage::MapRead | wgpu::BufferUsage::CopyDst, .size = t.bytes};
    t.read = dev.CreateBuffer(&rd);
  }
  return t.buf;
}
// the binding's size: the whole record while a check may copy it this frame, else offSize (the shader writes only
// when arrayLength is the full record's)
inline uint64_t bindSize(const Tap& t) { return on() && t.stage == 0 && t.done < 3 ? t.bytes : t.offSize; }
// a layout entry for the tap (fragment, read_write storage; minSize = the Tap's offSize)
inline wgpu::BindGroupLayoutEntry layoutEntry(uint32_t binding, uint64_t minSize = 16) {
  return {.binding = binding,
          .visibility = wgpu::ShaderStage::Fragment,
          .buffer = {.type = wgpu::BufferBindingType::Storage, .minBindingSize = minSize}};
}
inline wgpu::BindGroupEntry groupEntry(uint32_t binding, const wgpu::Device& dev, Tap& t) {
  return {.binding = binding, .buffer = buffer(dev, t), .offset = 0, .size = bindSize(t)};
}

// (render worker) before the frame's first draw that writes the tap: zero it when a copy may follow
inline void before(const wgpu::CommandEncoder& cmd, Tap& t) {
  if (on() && t.buf && t.stage == 0 && t.done < 3 && !t.ranThis) {
    cmd.ClearBuffer(t.buf, 0, t.bytes);
  }
  t.ranThis = t.buf != nullptr;
}

// (render worker) once a frame after the pass (ran: it drew with the tap this frame): the copy, the map and the
// check a few frames in (check(rec) recomputes every term from the record; check(nullptr): none drawn). cmd null: a
// frame the pass didn't run (idle)
inline void step(const wgpu::CommandEncoder* cmd, Tap& t, void (*check)(const float*)) {
  const bool ran = t.ranThis && cmd != nullptr;
  t.ranThis = false;
  if (!on() || t.done >= 3) {
    return;
  }
  if (t.stage == 3) {
    const int m = t.mapped.load();
    if (m == 1) {
      const float* rec = static_cast<const float*>(t.read.GetConstMappedRange(0, t.bytes));
      if (rec != nullptr) {
        check(rec);
      }
      t.read.Unmap();
      t.stage = 0;
      t.done++;
    } else if (m == 2) {
      t.stage = 0;
    }
    return;
  }
  if (t.stage == 1) {
    t.stage = 3;
    t.mapped = 0;
    Tap* tp = &t;
    t.read.MapAsync(wgpu::MapMode::Read, 0, t.bytes, wgpu::CallbackMode::AllowSpontaneous,
                    [tp](wgpu::MapAsyncStatus status, wgpu::StringView) {
                      tp->mapped = status == wgpu::MapAsyncStatus::Success ? 1 : 2;
                    });
    return;
  }
  if (t.whenRan) {
    // (while a filter is active: a few frames into it, then every second; none in two seconds: said once)
    if (!ran) {
      t.frames = 0;
      if (!t.noneSaid && ++t.idle >= 120) {
        t.noneSaid = true;
        check(nullptr);
      }
      return;
    }
    if (++t.frames >= 8u + 60u * unsigned(t.done)) {
      cmd->CopyBufferToBuffer(t.buf, 0, t.read, 0, t.bytes);
      t.stage = 1;
    }
    return;
  }
  // (a few seconds in, then every two seconds: three checks; a frame the pass didn't run: none drawn)
  if (++t.frames >= 120u + 120u * unsigned(t.done)) {
    if (ran && t.buf) {
      cmd->CopyBufferToBuffer(t.buf, 0, t.read, 0, t.bytes);
      t.stage = 1;
    } else {
      check(nullptr);
      t.done++;
    }
  }
}
inline void after(const wgpu::CommandEncoder& cmd, Tap& t, void (*check)(const float*)) { step(&cmd, t, check); }
inline void idle(Tap& t, void (*check)(const float*)) { step(nullptr, t, check); }

// the 4 x 4 grid's cell middles of a w x h target, in pixels (the WGSL's tap_cell picks the same pixels)
inline void cellMiddle(int cell, float w, float h, int& x, int& y) {
  x = int(std::floor((float(cell % 4) + 0.5f) * w / 4.0f));
  y = int(std::floor((float(cell / 4) + 0.5f) * h / 4.0f));
}

} // namespace rstap
