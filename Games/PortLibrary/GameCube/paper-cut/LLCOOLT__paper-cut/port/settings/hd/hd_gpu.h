// HD textures: the network (realesr-animevideov3, SRVGGNetCompact) as WGSL compute on a WebGPU device (Aurora's
// in the game, a device of its own in tests/port/hd_tool.cpp). Written from the architecture: eighteen 3x3
// convolutions (3->64, 16 x 64->64, 64->48) with a PReLU after each but the last, then a 4x pixel shuffle with
// the input added, nearest. The same WGSL runs on D3D12, Vulkan, Metal and GLES.
//
// It works on fixed square tiles (tileSize x tileSize input pixels): the caller packs textures, each with its
// own padding (hd::kPad), into a tile, submits it, and polls until the 4x result is back. One tile is in flight
// at a time, sent to the GPU in batches of a few layers, each batch waited for (its work done) before the next
// is sent: no one submission holds the GPU long (a driver's timeout, an AMD driver's DXGI_ERROR_DEVICE_REMOVED
// with the whole tile in one command list, playtest 0.6.0), and the queue never holds more than one batch.
// Every call is made from one thread, and on a device another thread also uses (Aurora's render worker) only
// while that one is idle (the caller's part: aurora::gfx::synchronize first, hd_textures.cpp).
#pragma once

#include "hd_core.h"

#include <webgpu/webgpu_cpp.h>

#include <cstdint>
#include <string>

namespace hd {

class GpuNet {
public:
  // tileSize: a multiple of 8; layersPerStep: layers in one batch (0: all at once)
  bool init(const wgpu::Device& device, const Weights& weights, int tileSize, int layersPerStep, std::string& err);
  void shutdown();
  bool ready() const { return m_ready; }
  int tileSize() const { return m_tile; }
  // idle: no tile in flight
  bool idle() const { return m_state == kIdle; }
  // a tile's RGB (alpha ignored): tileSize x tileSize
  bool submit(const Image& tile);
  // the layers in one batch from the next tile on (at least 1; 0: all at once)
  void setLayersPerStep(int layers) { m_perStep = layers < 0 ? 0 : layers; }
  // the tile in flight's next batches: each sent once the one before is done, the calling thread waiting for them
  // at most budgetMs (0: never waits; the next call goes on); call once a frame
  void step(double budgetMs = 0);
  // the tile's result (4x, RGBA8 with alpha 255) once it is back: true and out set (its batches sent meanwhile,
  // as step)
  bool poll(Image& out, double budgetMs = 0);
  // the last tile's time from its first submission to its result, in milliseconds
  double lastMs() const { return m_lastMs; }
  // an error the device gave (a lost device, an allocation): the network stops
  const std::string& error() const { return m_error; }

private:
  enum State { kIdle, kRunning, kMapping };
  void encodeLayers(int first, int last);
  // the batch sent last is done (waiting at most timeoutNs for it): true
  bool batchDone(uint64_t timeoutNs);
  void fail(const char* why);

  wgpu::Device m_device;
  wgpu::Queue m_queue;
  wgpu::Instance m_instance;
  wgpu::ComputePipeline m_conv, m_shuffle;
  wgpu::Buffer m_weights, m_params, m_input, m_a, m_b, m_out, m_readback;
  wgpu::BindGroup m_groups[32];
  wgpu::BindGroup m_shuffleGroup;
  int m_layers = 0;
  int m_outs[32] = {};
  int m_tile = 0;
  int m_perStep = 0;
  int m_next = 0; // the next layer to encode (m_layers: the shuffle)
  State m_state = kIdle;
  bool m_ready = false;
  bool m_mapped = false, m_mapFailed = false;
  bool m_batchBusy = false, m_batchFailed = false; // a batch sent and not yet done; one that failed
  bool m_noTimedWait = false;                       // the instance can't wait with a timeout: polled instead
  wgpu::Future m_batchFuture{}, m_mapFuture{};
  uint32_t m_gen = 0;
  uint64_t m_startTicks = 0;
  double m_lastMs = 0;
  std::string m_error;
};

} // namespace hd
