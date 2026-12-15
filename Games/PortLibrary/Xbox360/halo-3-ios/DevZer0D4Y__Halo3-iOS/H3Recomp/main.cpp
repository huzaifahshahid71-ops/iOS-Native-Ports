// Entry point of the runtime. Sets up the host side (guest memory, window,
// GPU and XMA workers, the folders that stand in for the 360's disc and hard
// drive), loads default.xex, and runs the game's entry point on its own
// thread while the host main thread runs the SDL event loop.
//
// See docs/ARCHITECTURE.md for how the pieces fit together.

#include <ppc_recomp_shared.h>

#include "memory.h"
#include "config/settings.h"
#include "gpu/command_processor.h"
#include "apu/xma_decoder.h"
#include "gpu/renderer.h"
#include "kernel/imports.h"
#include "kernel/module.h"
#include "kernel/modules.h"
#include "kernel/thread.h"
#include "kernel/vfs.h"
#include "video/window.h"
#include "host_thread.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <thread>

#include <unistd.h>
#ifdef __APPLE__
#include <pthread.h>
#include <sys/qos.h>
#endif

// Our SDL's Metal backend (SDL_GPU_METAL_BINARY_ARCHIVE): writes the
// pipeline binary archive. Weak, for SDL builds without it.
extern "C" __attribute__((weak)) bool SDL_METAL_SaveBinaryArchive(void);

#ifdef H3_IOS
// SDL owns the app's entry point on iOS (UIApplicationMain) and calls main
// back as SDL_main.
#include <SDL3/SDL_main.h>
#include "ios/ios_app.h"
#endif

// The recompiler's function lookup table lives right after the image and
// must fit inside the 4 GiB guest range.
static_assert(PPC_IMAGE_BASE + PPC_IMAGE_SIZE + PPC_CODE_SIZE * 2 <= h3::kGuestMemorySize);

namespace
{
    // Halo 3's XEX header asks for a 64 KiB main thread stack. We give it at
    // least this much: the headroom costs nothing (pages are committed
    // lazily), and an overflow would silently corrupt neighbouring memory.
    constexpr uint32_t kMinMainStackSize = 1024 * 1024;

    // The 360 hard drive has two cache partitions (cache0:, cache1:) that
    // Halo 3 streams map data into.
    constexpr int kCachePartitionCount = 2;
}

// Usage: H3Recomp [path to default.xex]   (default: private/default.xex)
int main(int argc, char* argv[])
{
    // Point this at default_patched.xex when recompiling with a title update.
    const char* xexPath = argc > 1 ? argv[1] : "private/default.xex";
#ifdef H3_IOS
    // The app's Documents folder (shared in Files and Finder) holds what
    // private/ does on a PC; nothing to run until the game is copied in.
    std::string iosXex = h3::ios::PrepareDocuments();
    if (iosXex.empty())
        return 1;
    xexPath = iosXex.c_str();
#endif

    // game:\ is the disc contents: private/game/ next to the XEX (see
    // private/README.md), or the XEX's own directory if it's in there. The
    // hard drive (cache partitions, saves) lives in hdd/ next to the XEX.
    std::filesystem::path xexDir = std::filesystem::path(xexPath).parent_path();
    h3::kernel::SetContentRoot(std::filesystem::is_directory(xexDir / "game") ? xexDir / "game" : xexDir);
    std::filesystem::create_directories(xexDir / "hdd");
    h3::kernel::SetUserDataRoot(xexDir / "hdd");

    // The launcher's settings (window, render scale, profile, controls),
    // next to the XEX. Without the file everything is at its default.
    {
        h3::config::Settings settings;
        std::filesystem::path settingsPath = xexDir / h3::config::kFileName;
        bool loaded = h3::config::Load(settingsPath, settings);
        // Debug options: the log file, then the H3_* switches (before
        // anything reads them; a variable set in the real environment wins).
        if (settings.debug.logToFile)
        {
            std::filesystem::path logPath = xexDir / h3::config::kLogFileName;
            if (freopen(logPath.string().c_str(), "w", stdout))
            {
                dup2(fileno(stdout), fileno(stderr));
                setvbuf(stdout, nullptr, _IOLBF, 0);
            }
        }
        for (const auto& [name, value] : settings.debug.environment)
            setenv(name.c_str(), value.c_str(), 0);
        if (loaded)
            printf("Settings: %s\n", settingsPath.string().c_str());
        h3::config::SetActive(settings);
        h3::config::SetActivePath(settingsPath);
    }

    // On the console Halo 3 reads its cache header from the raw partition,
    // mounts its own cache file system and links cache0:/cache1: to it. We
    // don't emulate the raw partition, so back the caches with host folders
    // and link them up front.
    //
    // Halo 3 keeps map data in them, its voice dub included: made under
    // another language, region or country they keep playing the old dub. So when
    // either changes they are emptied, like the dashboard's "clear system
    // cache" (the profile, progress and content in hdd/ stay).
    {
        char current[48];
        snprintf(current, sizeof(current), "%u %04X %u", h3::kernel::ConsoleLanguage(), h3::kernel::GameRegion(),
            h3::kernel::ConsoleCountry());
        std::filesystem::path marker = xexDir / "hdd" / "cache_locale.txt";
        std::string previous;
        if (std::ifstream in(marker); in)
            std::getline(in, previous);
        if (previous != current)
        {
            std::error_code error;
            for (int i = 0; i < kCachePartitionCount; i++)
                std::filesystem::remove_all(xexDir / "hdd" / ("Cache" + std::to_string(i)), error);
            std::ofstream(marker) << current << "\n";
            fprintf(stderr, "[kernel] cache partitions cleared: language/region now %s (was %s)\n", current,
                previous.empty() ? "not recorded" : previous.c_str());
        }
    }
    for (int i = 0; i < kCachePartitionCount; i++)
    {
        std::string cache = "Cache" + std::to_string(i);
        std::filesystem::create_directories(xexDir / "hdd" / cache);
        h3::kernel::AddSymbolicLink("cache" + std::to_string(i) + ":", "\\Device\\Harddisk0\\" + cache);
    }

    // Compiled host shaders, kept between runs.
    // H3_SHADER_CACHE_DIR=<folder>: another shader cache (tools/make_ios_metallibs.sh).
    const char* shaderCacheOverride = getenv("H3_SHADER_CACHE_DIR");
    std::filesystem::path shaderCache = shaderCacheOverride ? std::filesystem::path(shaderCacheOverride) : xexDir / "shadercache";
    h3::gpu::renderer::SetShaderCacheDirectory(shaderCache);
    // Compiled pipelines in a file of our own (shadercache/pipelines.metallib,
    // SDL_GPU_METAL_BINARY_ARCHIVE in our SDL), so they survive iOS dropping
    // its shader cache (it did after an update: minutes of compiling on the
    // phone). On by default on iOS; H3_BINARY_ARCHIVE=1/0 overrides.
#ifdef H3_IOS
    bool binaryArchive = true;
#else
    bool binaryArchive = false;
#endif
    if (const char* setting = getenv("H3_BINARY_ARCHIVE"))
        binaryArchive = std::string(setting) != "0";
    if (binaryArchive && !getenv("H3_MSL_ONLY"))
        setenv("SDL_GPU_METAL_BINARY_ARCHIVE", std::filesystem::absolute(shaderCache / "pipelines.metallib").c_str(), 0);

    if (!h3::InitGuestMemory())
    {
        fprintf(stderr, "Failed to reserve guest memory\n");
        return 1;
    }

    // The window owns the SDL_GPU device the renderer draws with, so it comes
    // before the GPU. The XMA decoder must be ready before the game first
    // reads its registers.
    if (!h3::video::CreateMainWindow())
        return 1;

    h3::gpu::Initialize();
    h3::apu::InitXma();

    if (!h3::kernel::LoadExecutable(xexPath))
        return 1;

    // The guest's main thread runs beside the window's event loop, which SDL
    // wants on the host main thread.
    std::thread([]
    {
        h3::NameThisThread("guest-main");
        PPCContext ctx{};
        h3::kernel::AdoptHostThread(ctx, std::max(h3::kernel::g_module.stackSize, kMinMainStackSize));

        // Everything the shader manifest knows is made before the game runs
        // (the window shows the progress): made on the spot instead, a
        // phone after an update spent seconds per frame on them, black.
        // H3_NO_WARMUP_WAIT=1 starts the game at once.
        if (!getenv("H3_NO_WARMUP_WAIT"))
        {
            size_t done = 0, total = 0;
            auto start = std::chrono::steady_clock::now();
            while (h3::gpu::renderer::ShaderWarmupProgress(done, total))
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            if (total)
            {
                double translate, library, pipeline;
                h3::gpu::renderer::CompileSeconds(translate, library, pipeline);
                uint32_t fromMetallib, fromSource;
                h3::gpu::renderer::ShaderSources(fromMetallib, fromSource);
                printf("[render] warm-up done: %zu shaders and pipelines in %.1f s (thread time: MSL %.1f s, "
                       "libraries %.1f s, pipelines %.1f s; %u shaders from precompiled libraries, %u from MSL)\n", total,
                    std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count(), translate, library, pipeline,
                    fromMetallib, fromSource);
            }
            // Save the binary archive in the background (~120 MB, seconds):
            // now, then every 5 minutes when pipelines were added. Low
            // priority, so it stays off the phone's two performance cores
            // while the game runs; skipped while the disk is nearly full (on
            // a full phone it ran through gameplay and never finished).
            if (SDL_METAL_SaveBinaryArchive && getenv("SDL_GPU_METAL_BINARY_ARCHIVE"))
            {
                std::thread([]
                {
#ifdef __APPLE__
                    pthread_set_qos_class_self_np(QOS_CLASS_UTILITY, 0);
#endif
                    h3::NameThisThread("archive");
                    std::filesystem::path archive = getenv("SDL_GPU_METAL_BINARY_ARCHIVE");
                    bool reportedSpace = false;
                    for (;;)
                    {
                        // Room for the new file next to the old one, plus a margin.
                        constexpr uintmax_t kMinFree = 400ull << 20;
                        std::error_code error;
                        std::filesystem::space_info space = std::filesystem::space(archive.parent_path(), error);
                        if (!error && space.available < kMinFree)
                        {
                            if (!reportedSpace)
                                fprintf(stderr, "[render] pipeline archive not saved: only %llu MB free (needs %llu)\n",
                                    (unsigned long long)(space.available >> 20), (unsigned long long)(kMinFree >> 20));
                            reportedSpace = true;
                        }
                        else
                        {
                            auto saveStart = std::chrono::steady_clock::now();
                            bool saved = SDL_METAL_SaveBinaryArchive();
                            double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - saveStart).count();
                            if (seconds > 0.1 || !saved)
                                fprintf(stderr, "[render] pipeline archive %s in %.1f s\n", saved ? "saved" : "NOT saved", seconds);
                        }
                        std::this_thread::sleep_for(std::chrono::minutes(5));
                    }
                }).detach();
            }
        }
        printf("Entering guest at _xstart\n");
        fflush(stdout);
        _xstart(ctx, h3::g_base);
        printf("Guest returned\n");
        h3::video::RequestQuit(0);
    }).detach();

    // Guest threads can't be stopped cleanly, so leave without running
    // destructors once the window closes.
    int exitCode = h3::video::RunEventLoop();
    fflush(stdout);
    fflush(stderr);
    std::_Exit(exitCode);
}
