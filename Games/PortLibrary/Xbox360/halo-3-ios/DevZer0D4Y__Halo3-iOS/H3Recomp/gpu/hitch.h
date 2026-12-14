// H3_LOG_HITCHES=1: every frame that takes longer than H3_HITCH_MS (default
// 80) is logged with where the time went, to tell renderer stalls (shader
// translation, texture decoding and uploads, pipelines made on the spot)
// from the game's own (the command processor idle or waiting on the CPU,
// file reads on the game's loading threads):
//
//   [hitch] frame 4328: 362 ms | shaders 12 ms (31) textures 40 ms (210) ...
//
// Times add up per category between two swaps, from any thread.

#pragma once

#include "config/env.h"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>

namespace h3::gpu::hitch
{
    enum Category
    {
        kShaders,    // OnShaderLoad: guest microcode translated (command processor)
        kTextures,   // MemoryTexture: lookups, decoding, uploads (command processor)
        kPipelines,  // pipelines and shader variants made or waited for by a draw
        kWaits,      // WAIT_REG_MEM: the command processor waiting for the CPU
        kIdle,       // the command processor with nothing to do
        kFileReads,  // NtReadFile*, any guest thread
        kCount
    };

    inline bool Enabled()
    {
        static const bool enabled = EnvFlag("H3_LOG_HITCHES");
        return enabled;
    }

    inline std::atomic<uint64_t> g_micros[kCount];
    inline std::atomic<uint32_t> g_counts[kCount];

    inline void Add(Category category, std::chrono::steady_clock::duration elapsed)
    {
        g_micros[category].fetch_add(uint64_t(std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count()),
            std::memory_order_relaxed);
        g_counts[category].fetch_add(1, std::memory_order_relaxed);
    }

    // Times its own lifetime into a category (when H3_LOG_HITCHES is on).
    struct Scope
    {
        Category category;
        bool on;
        std::chrono::steady_clock::time_point start;
        explicit Scope(Category category) : category(category), on(Enabled())
        {
            if (on)
                start = std::chrono::steady_clock::now();
        }
        ~Scope()
        {
            if (on)
                Add(category, std::chrono::steady_clock::now() - start);
        }
    };

    // At each swap (command processor thread): logs the frame if it was slow,
    // then starts the next one.
    inline void OnSwap(uint32_t frame)
    {
        if (!Enabled())
            return;
        static std::chrono::steady_clock::time_point last;
        static const double threshold = double(EnvNumber("H3_HITCH_MS", 80));
        auto now = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(now - last).count();
        uint64_t micros[kCount];
        uint32_t counts[kCount];
        for (int i = 0; i < kCount; i++)
        {
            micros[i] = g_micros[i].exchange(0, std::memory_order_relaxed);
            counts[i] = g_counts[i].exchange(0, std::memory_order_relaxed);
        }
        if (last.time_since_epoch().count() != 0 && ms > threshold)
            fprintf(stderr,
                "[hitch] frame %u: %.0f ms | shaders %.0f ms (%u) textures %.0f ms (%u) pipelines %.0f ms (%u) "
                "waits %.0f ms idle %.0f ms | file reads %.0f ms (%u)\n",
                frame, ms, micros[kShaders] / 1e3, counts[kShaders], micros[kTextures] / 1e3, counts[kTextures],
                micros[kPipelines] / 1e3, counts[kPipelines], micros[kWaits] / 1e3, micros[kIdle] / 1e3,
                micros[kFileReads] / 1e3, counts[kFileReads]);
        last = now;
    }
}
