#pragma once

// Detached host threads with room for recompiled code. std::thread can't
// choose a stack size, and Apple platforms give secondary threads 512 KiB
// (Linux: 8 MiB). Recompiled frames are large: past the guard page, an
// overflow silently writes over other memory.

#include <cstdio>
#include <cstdlib>
#include <functional>
#include <memory>
#include <thread>
#include <utility>

#ifdef __APPLE__
#include <pthread.h>
#endif

namespace h3
{
    // Names the calling thread (shows in the [threads] log line and in
    // profilers).
    inline void NameThisThread(const char* name)
    {
#ifdef __APPLE__
        pthread_setname_np(name);
#else
        (void)name;
#endif
    }

    template <typename Function>
    void StartDetachedThread(Function&& function)
    {
#ifdef __APPLE__
        constexpr size_t kStackSize = 8 * 1024 * 1024;
        auto* body = new std::function<void()>(std::forward<Function>(function));
        pthread_attr_t attributes;
        pthread_attr_init(&attributes);
        pthread_attr_setstacksize(&attributes, kStackSize);
        pthread_attr_setdetachstate(&attributes, PTHREAD_CREATE_DETACHED);
        pthread_t thread;
        int error = pthread_create(&thread, &attributes, [](void* parameter) -> void*
        {
            std::unique_ptr<std::function<void()>> body(static_cast<std::function<void()>*>(parameter));
            (*body)();
            return nullptr;
        }, body);
        pthread_attr_destroy(&attributes);
        if (error != 0)
        {
            delete body;
            fprintf(stderr, "pthread_create failed (%d)\n", error);
            abort();
        }
#else
        std::thread(std::forward<Function>(function)).detach();
#endif
    }
}
