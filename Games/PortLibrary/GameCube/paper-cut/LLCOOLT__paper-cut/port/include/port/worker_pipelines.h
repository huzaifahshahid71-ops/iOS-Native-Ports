#pragma once

/* Pipelines for custom draws (aurora/gfx.hpp register_draw_type), built on the main thread, never on the render
 * worker. A draw callback runs on the render worker and knows its pass's layout only there; creating a pipeline
 * from it put a whole shader compile inside the worker's replay, and on a busy room load (hundreds of texture
 * uploads in the same frame) Dawn threw from inside CreateRenderPipeline and the game aborted (the sun shadow's
 * receivers, remake_sunshadow.cpp, music review rows g1c). Now the worker only looks a pipeline up; a layout it
 * hasn't seen is queued, its draw skipped, and the main thread builds it at the end of the frame, inside error
 * scopes for validation, out-of-memory and internal errors: a refused pipeline turns that draw off (logged once)
 * instead of the game. */

#ifdef __cplusplus
#include <aurora/gfx.hpp>
#include <webgpu/webgpu_cpp.h>

#include <cstdint>
#include <mutex>
#include <unordered_map>

namespace wpipe {

// (main thread) builds the pipeline for one layout and variant; device objects it shares with the draw (shader
// modules, bind group layouts, buffers) are made here too, before the pipeline, so the draw sees them once the
// pipeline is ready
using Build = wgpu::RenderPipeline (*)(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout& layout,
                                       int variant);

// AHEAD: every pipeline the pump built is noted in the cache folder (custom_pipelines.txt: the cache's name, the
// variant and the render target layout's formats; no game data), and the next run builds them again on a thread
// from its first frame, at the title, before a room asks: the remake room's own (its G-buffer, cascades, lights,
// decals) took 0.6-2.2 s each of the first room's first 4-5 frames of the fade in, built one frame at a time, the
// draws skipped until then. $TTYD_WPIPE_AHEAD=0: none
class Cache {
public:
  Cache(const char* name, Build build);
  Cache(const Cache&) = delete;
  Cache& operator=(const Cache&) = delete;

  // (render worker) the pipeline for this pass's layout, or null: a layout not seen yet is built on the main
  // thread at the end of the frame (draw nothing until then); a refused one stays null
  wgpu::RenderPipeline get(const aurora::gfx::DrawContext& ctx, int variant = 0);

  // (any thread) this layout's variant asked for like get, without its pipeline: true once it is built or refused
  // (the room transition's hold waits for every pipeline a remake room can draw with: room_deferred.cpp)
  bool settled(const aurora::gfx::DrawContext& ctx, int variant = 0);

  // (main thread) build what the worker asked for
  void pump(const wgpu::Device& dev);
  // a pipeline of this cache was refused (that draw is off for the run)
  bool refused() const;
  // (any thread) the draws' pipelines queued and not built yet
  unsigned queuedCount() const;
  // (any thread) those of them queued at or before this point of the queue's order (Entry::seq): a fade's hold waits
  // for the set its room asked for at first, never for the ones its later frames add
  unsigned queuedUpTo(uint64_t seq) const;

  enum class State : uint8_t { Queued, Ready, Refused, Ahead };
  struct Entry {
    State state = State::Queued;
    int variant = 0;
    aurora::gfx::RenderTargetLayout layout;
    wgpu::RenderPipeline pipeline;
    uint64_t seq = 0; // (when a draw asked for it: the queue's order, every cache's)
  };
  void refuse(uint64_t key, const char* why);

  const char* name() const { return mName; }
  // (ahead) queued for the ahead thread: false when it is already known
  bool aheadQueue(const aurora::gfx::RenderTargetLayout& layout, int variant);
  // (ahead thread) built one ahead entry; false when none is left
  bool aheadBuildOne(const wgpu::Device& dev);
  void aheadDrop(uint64_t key);

private:
  const char* mName;
  Build mBuild;
  mutable std::mutex mMutex;
  std::unordered_map<uint64_t, Entry> mEntries;
  bool mRefused = false;
};

// a cube texture's binding hint: a compatibility-mode device (no core features: GLES) binds a texture only as the
// view dimension it was created for (2D array by default for 6 layers), so a cube's descriptor names Cube there. hint
// lives as long as td
inline void cubeHintFor(const wgpu::Device& dev, wgpu::TextureDescriptor& td, wgpu::TextureBindingViewDimension& hint) {
  if (!dev.HasFeature(wgpu::FeatureName::CoreFeaturesAndLimits)) {
    hint.textureBindingViewDimension = wgpu::TextureViewDimension::Cube;
    hint.nextInChain = td.nextInChain;
    td.nextInChain = &hint;
  }
}

} // namespace wpipe

extern "C" {
#endif

/* (main thread, once a frame, before aurora_end_frame) every cache's queued pipelines built */
void portWorkerPipelinesPump(void);
/* (once, after Aurora's start) the cache folder: the pipelines built are noted there, built ahead the next run */
void portWorkerPipelinesInit(const char* cacheDir);
/* (main thread, before "Preparing graphics": the disc open, the art made) the pipelines built ahead start building on their thread:
 * the last run's notes, and the seed's (worker_pipelines_seed.inc: a fresh install's), before the title; else at the
 * first frame */
void portWorkerPipelinesAhead(void);
/* those still to build ahead (0 once done): "Preparing graphics" waits for them too (warmup.cpp) */
unsigned portWorkerPipelinesAheadLeft(void);
/* those of them "Preparing graphics" waits for: all of them on a start new to this build, GPU or driver (or one whose
 * last pass didn't finish), else none (an earlier run built them: in Dawn's cache, built behind the title) */
unsigned portWorkerPipelinesAheadFreshLeft(void);
/* how many the ahead pass has built so far (the warmup's log: what it built while it waited) */
unsigned portWorkerPipelinesAheadDone(void);
/* (main thread) a remake room's cover holds (1) or not (0): while it holds the queued pipelines are built on a thread
 * of their own, not in the game thread's frame */
void portWorkerPipelinesAsync(int on);
/* the custom draws' pipelines queued and not built yet (and a build pass in hand): the cover holds while any is */
unsigned portWorkerPipelinesWaiting(void);
/* The threads that build pipelines off the game thread (ahead of play, behind a room's cover): how many run now
 * (active), and a count that steps whenever one starts or ends. interp_audit.c: they write globals of their own
 * (modules, layouts, mutexes) while an in-between frame is audited. */
unsigned portWorkerPipelinesThreads(int* active);

#ifdef __cplusplus
}
#endif
