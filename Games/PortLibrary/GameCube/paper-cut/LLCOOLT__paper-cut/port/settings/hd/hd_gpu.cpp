// HD textures: the network as WGSL compute (hd_gpu.h).
#include "hd_gpu.h"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <vector>

namespace hd {
namespace {

// one 3x3 convolution (zero padding) of cin planes into cout planes, a PReLU after it: each thread one pixel and
// 16 output channels, the workgroup an 8x8 block, its input read 16 channels at a time with a 1-pixel halo into
// workgroup memory. Weights are [cin][9][cout] (the 16 outputs' weights side by side), then biases, then slopes.
constexpr const char* kConvWgsl = R"(
struct Params { w: u32, h: u32, cin: u32, cout: u32, prelu: u32, woff: u32, boff: u32, soff: u32 }
@group(0) @binding(0) var<uniform> p: Params;
@group(0) @binding(1) var<storage, read> src: array<f32>;
@group(0) @binding(2) var<storage, read_write> dst: array<f32>;
@group(0) @binding(3) var<storage, read> wts: array<f32>;
var<workgroup> tile: array<f32, 1600>;

@compute @workgroup_size(8, 8, 1)
fn main(@builtin(workgroup_id) wg: vec3<u32>, @builtin(local_invocation_id) lid: vec3<u32>,
        @builtin(local_invocation_index) li: u32) {
  let ox = wg.x * 8u + lid.x;
  let oy = wg.y * 8u + lid.y;
  let oc0 = wg.z * 16u;
  let plane = p.w * p.h;
  var acc: array<f32, 16>;
  for (var o = 0u; o < 16u; o = o + 1u) {
    acc[o] = wts[p.boff + oc0 + o];
  }
  for (var ci0 = 0u; ci0 < p.cin; ci0 = ci0 + 16u) {
    for (var k = li; k < 1600u; k = k + 64u) {
      let c = k / 100u;
      let r = k % 100u;
      let tx = i32(wg.x * 8u + r % 10u) - 1;
      let ty = i32(wg.y * 8u + r / 10u) - 1;
      var v = 0.0;
      if (ci0 + c < p.cin && tx >= 0 && ty >= 0 && tx < i32(p.w) && ty < i32(p.h)) {
        v = src[(ci0 + c) * plane + u32(ty) * p.w + u32(tx)];
      }
      tile[k] = v;
    }
    workgroupBarrier();
    let nc = min(16u, p.cin - ci0);
    for (var c = 0u; c < nc; c = c + 1u) {
      for (var t = 0u; t < 9u; t = t + 1u) {
        let v = tile[c * 100u + (lid.y + t / 3u) * 10u + lid.x + t % 3u];
        let wb = p.woff + ((ci0 + c) * 9u + t) * p.cout + oc0;
        for (var o = 0u; o < 16u; o = o + 1u) {
          acc[o] = acc[o] + v * wts[wb + o];
        }
      }
    }
    workgroupBarrier();
  }
  if (ox < p.w && oy < p.h) {
    for (var o = 0u; o < 16u; o = o + 1u) {
      var v = acc[o];
      if (p.prelu != 0u && v < 0.0) {
        v = v * wts[p.soff + oc0 + o];
      }
      dst[(oc0 + o) * plane + oy * p.w + ox] = v;
    }
  }
}
)";

// the 4x pixel shuffle of the last layer's 48 planes (channel c * 16 + dy * 4 + dx), the input added (nearest),
// clamped, as RGBA8
constexpr const char* kShuffleWgsl = R"(
struct Params { w: u32, h: u32, cin: u32, cout: u32, prelu: u32, woff: u32, boff: u32, soff: u32 }
@group(0) @binding(0) var<uniform> p: Params;
@group(0) @binding(1) var<storage, read> feat: array<f32>;
@group(0) @binding(2) var<storage, read> inp: array<f32>;
@group(0) @binding(3) var<storage, read_write> outp: array<u32>;

@compute @workgroup_size(8, 8, 1)
fn main(@builtin(global_invocation_id) g: vec3<u32>) {
  let W = p.w * 4u;
  let H = p.h * 4u;
  if (g.x >= W || g.y >= H) {
    return;
  }
  let at = (g.y / 4u) * p.w + g.x / 4u;
  let sub = (g.y % 4u) * 4u + g.x % 4u;
  let plane = p.w * p.h;
  var rgb: array<u32, 3>;
  for (var c = 0u; c < 3u; c = c + 1u) {
    let v = clamp(feat[(c * 16u + sub) * plane + at] + inp[c * plane + at], 0.0, 1.0);
    rgb[c] = u32(v * 255.0 + 0.5);
  }
  outp[g.y * W + g.x] = rgb[0] | (rgb[1] << 8u) | (rgb[2] << 16u) | 0xFF000000u;
}
)";

constexpr uint32_t kSlot = 256; // a layer's parameters in the uniform buffer

struct Params {
  uint32_t w, h, cin, cout, prelu, woff, boff, soff;
};

uint64_t nowTicks() {
  return uint64_t(std::chrono::duration_cast<std::chrono::microseconds>(
                      std::chrono::steady_clock::now().time_since_epoch())
                      .count());
}

wgpu::ComputePipeline makePipeline(const wgpu::Device& device, const char* code, const char* label) {
  wgpu::ShaderSourceWGSL source{};
  source.code = code;
  wgpu::ShaderModuleDescriptor moduleDesc{};
  moduleDesc.nextInChain = &source;
  moduleDesc.label = label;
  const wgpu::ShaderModule module = device.CreateShaderModule(&moduleDesc);
  wgpu::ComputePipelineDescriptor desc{};
  desc.label = label;
  desc.compute.module = module;
  desc.compute.entryPoint = "main";
  return device.CreateComputePipeline(&desc);
}

wgpu::Buffer makeBuffer(const wgpu::Device& device, uint64_t size, wgpu::BufferUsage usage, const char* label) {
  wgpu::BufferDescriptor desc{};
  desc.label = label;
  desc.size = (size + 3) & ~uint64_t(3);
  desc.usage = usage;
  return device.CreateBuffer(&desc);
}

} // namespace

bool GpuNet::init(const wgpu::Device& device, const Weights& weights, int tileSize, int layersPerStep,
                  std::string& err) {
  shutdown();
  m_error.clear();
  if (!device || weights.layers.empty() || tileSize <= 0 || tileSize % 8 != 0 ||
      int(weights.layers.size()) + 1 > int(sizeof(m_groups) / sizeof(m_groups[0]))) {
    err = "no device";
    return false;
  }
  for (size_t i = 0; i < weights.layers.size(); i++) {
    const Layer& l = weights.layers[i];
    m_outs[i] = l.out;
    if (l.out % 16 != 0) {
      err = "a layer's outputs aren't a multiple of 16";
      return false;
    }
  }
  m_device = device;
  m_queue = device.GetQueue();
  m_instance = device.GetAdapter().GetInstance();
  m_tile = tileSize;
  m_perStep = layersPerStep;
  m_layers = int(weights.layers.size());

  // the weights reordered for the shader, as f32
  std::vector<float> blob;
  std::vector<Params> params;
  for (const Layer& l : weights.layers) {
    Params p{uint32_t(tileSize), uint32_t(tileSize), uint32_t(l.in), uint32_t(l.out), l.prelu ? 1u : 0u, 0, 0, 0};
    p.woff = uint32_t(blob.size());
    for (int c = 0; c < l.in; c++) {
      for (int t = 0; t < 9; t++) {
        for (int o = 0; o < l.out; o++) {
          blob.push_back(l.w[(size_t(o) * size_t(l.in) + size_t(c)) * 9 + size_t(t)]);
        }
      }
    }
    p.boff = uint32_t(blob.size());
    blob.insert(blob.end(), l.bias.begin(), l.bias.end());
    p.soff = uint32_t(blob.size());
    if (l.prelu) {
      blob.insert(blob.end(), l.slope.begin(), l.slope.end());
    }
    params.push_back(p);
  }
  params.push_back(Params{uint32_t(tileSize), uint32_t(tileSize), 0, 0, 0, 0, 0, 0}); // the shuffle's

  m_conv = makePipeline(device, kConvWgsl, "HD textures convolution");
  m_shuffle = makePipeline(device, kShuffleWgsl, "HD textures pixel shuffle");
  using U = wgpu::BufferUsage;
  const uint64_t plane = uint64_t(tileSize) * uint64_t(tileSize) * 4;
  m_weights = makeBuffer(device, blob.size() * 4, U::Storage | U::CopyDst, "HD textures weights");
  m_params = makeBuffer(device, params.size() * kSlot, U::Uniform | U::CopyDst, "HD textures parameters");
  m_input = makeBuffer(device, plane * 3, U::Storage | U::CopyDst, "HD textures input");
  m_a = makeBuffer(device, plane * uint64_t(weights.features), U::Storage, "HD textures features A");
  m_b = makeBuffer(device, plane * uint64_t(weights.features), U::Storage, "HD textures features B");
  m_out = makeBuffer(device, plane * 16, U::Storage | U::CopySrc, "HD textures output");
  m_readback = makeBuffer(device, plane * 16, U::MapRead | U::CopyDst, "HD textures readback");
  if (!m_conv || !m_shuffle || !m_weights || !m_params || !m_input || !m_a || !m_b || !m_out || !m_readback) {
    err = "the graphics device couldn't make the network's buffers";
    shutdown();
    return false;
  }
  m_queue.WriteBuffer(m_weights, 0, blob.data(), blob.size() * 4);
  std::vector<uint8_t> slots(params.size() * kSlot);
  for (size_t i = 0; i < params.size(); i++) {
    std::memcpy(&slots[i * kSlot], &params[i], sizeof(Params));
  }
  m_queue.WriteBuffer(m_params, 0, slots.data(), slots.size());

  const wgpu::BindGroupLayout convLayout = m_conv.GetBindGroupLayout(0);
  for (int i = 0; i < m_layers; i++) {
    const wgpu::Buffer& src = i == 0 ? m_input : (i % 2 == 1 ? m_a : m_b);
    const wgpu::Buffer& dst = i % 2 == 0 ? m_a : m_b;
    const uint64_t inBytes = plane * uint64_t(weights.layers[size_t(i)].in);
    const uint64_t outBytes = plane * uint64_t(weights.layers[size_t(i)].out);
    const wgpu::BindGroupEntry entries[] = {
        {.binding = 0, .buffer = m_params, .offset = uint64_t(i) * kSlot, .size = sizeof(Params)},
        {.binding = 1, .buffer = src, .offset = 0, .size = inBytes},
        {.binding = 2, .buffer = dst, .offset = 0, .size = outBytes},
        {.binding = 3, .buffer = m_weights, .offset = 0, .size = blob.size() * 4},
    };
    wgpu::BindGroupDescriptor desc{};
    desc.layout = convLayout;
    desc.entryCount = 4;
    desc.entries = entries;
    m_groups[i] = device.CreateBindGroup(&desc);
  }
  {
    const wgpu::Buffer& last = (m_layers - 1) % 2 == 0 ? m_a : m_b;
    const wgpu::BindGroupEntry entries[] = {
        {.binding = 0, .buffer = m_params, .offset = uint64_t(m_layers) * kSlot, .size = sizeof(Params)},
        {.binding = 1, .buffer = last, .offset = 0, .size = plane * uint64_t(weights.layers.back().out)},
        {.binding = 2, .buffer = m_input, .offset = 0, .size = plane * 3},
        {.binding = 3, .buffer = m_out, .offset = 0, .size = plane * 16},
    };
    wgpu::BindGroupDescriptor desc{};
    desc.layout = m_shuffle.GetBindGroupLayout(0);
    desc.entryCount = 4;
    desc.entries = entries;
    m_shuffleGroup = device.CreateBindGroup(&desc);
  }
  m_ready = true;
  m_state = kIdle;
  return true;
}

void GpuNet::shutdown() {
  m_gen++; // (a map or a batch still on its way is for buffers gone: its answer is ignored)
  if (m_state == kMapping && m_mapped) {
    m_readback.Unmap();
  }
  m_batchBusy = false;
  m_batchFailed = false;
  m_batchFuture = {};
  m_mapFuture = {};
  m_next = 0;
  for (auto& g : m_groups) {
    g = nullptr;
  }
  m_shuffleGroup = nullptr;
  m_weights = m_params = m_input = m_a = m_b = m_out = m_readback = nullptr;
  m_conv = m_shuffle = nullptr;
  m_queue = nullptr;
  m_instance = nullptr;
  m_device = nullptr;
  m_ready = false;
  m_state = kIdle;
}

bool GpuNet::submit(const Image& tile) {
  if (!m_ready || m_state != kIdle || tile.w != m_tile || tile.h != m_tile) {
    return false;
  }
  const size_t plane = size_t(m_tile) * size_t(m_tile);
  std::vector<float> planes(plane * 3);
  for (size_t i = 0; i < plane; i++) {
    for (size_t k = 0; k < 3; k++) {
      planes[k * plane + i] = float(tile.px[i * 4 + k]) / 255.f;
    }
  }
  m_queue.WriteBuffer(m_input, 0, planes.data(), planes.size() * 4);
  m_state = kRunning;
  m_next = 0;
  m_startTicks = nowTicks();
  step();
  return true;
}

void GpuNet::encodeLayers(int first, int last) {
  wgpu::CommandEncoderDescriptor encDesc{};
  encDesc.label = "HD textures";
  const wgpu::CommandEncoder enc = m_device.CreateCommandEncoder(&encDesc);
  {
    const wgpu::ComputePassEncoder pass = enc.BeginComputePass();
    const uint32_t groups = uint32_t(m_tile / 8);
    for (int i = first; i < last && i <= m_layers; i++) {
      if (i < m_layers) {
        pass.SetPipeline(m_conv);
        pass.SetBindGroup(0, m_groups[i]);
        pass.DispatchWorkgroups(groups, groups, uint32_t(m_outs[i] / 16)); // 16 outputs a workgroup
      } else {
        pass.SetPipeline(m_shuffle);
        pass.SetBindGroup(0, m_shuffleGroup);
        pass.DispatchWorkgroups(groups * 4, groups * 4, 1);
      }
    }
    pass.End();
  }
  if (last > m_layers) {
    const uint64_t bytes = uint64_t(m_tile) * uint64_t(m_tile) * 64;
    enc.CopyBufferToBuffer(m_out, 0, m_readback, 0, bytes);
  }
  const wgpu::CommandBuffer cmd = enc.Finish();
  m_queue.Submit(1, &cmd);
}

void GpuNet::fail(const char* why) {
  if (m_error.empty()) {
    m_error = why;
  }
  m_gen++; // (an answer still on its way is ignored)
  m_batchBusy = false;
  m_state = kIdle;
  m_ready = false;
}

bool GpuNet::batchDone(uint64_t timeoutNs) {
  if (!m_batchBusy) {
    return true;
  }
  wgpu::WaitStatus status = m_instance.WaitAny(m_batchFuture, m_noTimedWait ? 0 : timeoutNs);
  if (status == wgpu::WaitStatus::Error && timeoutNs != 0 && !m_noTimedWait) {
    m_noTimedWait = true; // (no timed waits here: asked again each call instead)
    status = m_instance.WaitAny(m_batchFuture, 0);
  }
  if (status == wgpu::WaitStatus::Error) {
    fail("the graphics device couldn't wait for the network's work");
    return false;
  }
  return !m_batchBusy;
}

void GpuNet::step(double budgetMs) {
  const int total = m_layers + 1; // the convolutions and the shuffle
  const uint64_t until = nowTicks() + uint64_t(std::max(0.0, budgetMs) * 1000.0);
  while (m_state == kRunning) {
    if (m_batchBusy) {
      const uint64_t now = nowTicks();
      if (!batchDone(now < until ? (until - now) * 1000 : 0)) {
        return; // (still on the GPU: the next call goes on)
      }
      if (m_batchFailed) {
        fail("the graphics device stopped the network's work");
        return;
      }
    }
    if (m_next >= total) {
      break; // (every batch done: the result read back)
    }
    // the next batch, once the one before is done: a few layers in their own submission
    const int count = m_perStep > 0 ? m_perStep : total;
    const int last = std::min(m_next + count, total);
    encodeLayers(m_next, last);
    m_next = last;
    m_batchBusy = true;
    m_batchFailed = false;
    const uint32_t gen = m_gen;
    m_batchFuture = m_queue.OnSubmittedWorkDone(wgpu::CallbackMode::WaitAnyOnly,
                                                [this, gen](wgpu::QueueWorkDoneStatus status, wgpu::StringView message) {
                                                  if (gen != m_gen) {
                                                    return;
                                                  }
                                                  m_batchBusy = false;
                                                  if (status != wgpu::QueueWorkDoneStatus::Success) {
                                                    m_batchFailed = true;
                                                    m_error.assign(message.data != nullptr ? message.data : "",
                                                                   message.length);
                                                  }
                                                });
  }
  if (m_state == kRunning && m_next >= total && !m_batchBusy) {
    m_state = kMapping;
    m_mapped = false;
    m_mapFailed = false;
    const uint32_t gen = ++m_gen;
    const uint64_t bytes = uint64_t(m_tile) * uint64_t(m_tile) * 64;
    // (WaitAnyOnly: its answer comes only in this one's own wait, poll, on the caller's thread; never in another
    // thread's ProcessEvents, such as the game's renderer)
    m_mapFuture = m_readback.MapAsync(wgpu::MapMode::Read, 0, size_t(bytes), wgpu::CallbackMode::WaitAnyOnly,
                        [this, gen](wgpu::MapAsyncStatus status, wgpu::StringView message) {
                          if (gen != m_gen) {
                            return;
                          }
                          if (status == wgpu::MapAsyncStatus::Success) {
                            m_mapped = true;
                          } else {
                            m_mapFailed = true;
                            m_error.assign(message.data != nullptr ? message.data : "", message.length);
                            if (m_error.empty()) {
                              m_error = "the graphics device couldn't read the result back";
                            }
                          }
                        });
  }
}

bool GpuNet::poll(Image& out, double budgetMs) {
  if (m_state == kRunning) {
    step(budgetMs);
    if (m_state == kRunning) {
      return false;
    }
  }
  if (m_state != kMapping) {
    return false;
  }
  if (!m_mapped && !m_mapFailed && m_instance.WaitAny(m_mapFuture, 0) == wgpu::WaitStatus::Error) {
    m_mapFailed = true;
    m_error = "the graphics device couldn't wait for the result";
  }
  if (m_mapFailed) {
    m_state = kIdle;
    m_ready = false;
    return false;
  }
  if (!m_mapped) {
    return false;
  }
  const size_t side = size_t(m_tile) * 4;
  out.resize(int(side), int(side));
  const void* data = m_readback.GetConstMappedRange(0, side * side * 4);
  if (data != nullptr) {
    std::memcpy(out.px.data(), data, side * side * 4);
  }
  m_readback.Unmap();
  m_lastMs = double(nowTicks() - m_startTicks) / 1000.0;
  m_state = kIdle;
  return data != nullptr;
}

} // namespace hd
