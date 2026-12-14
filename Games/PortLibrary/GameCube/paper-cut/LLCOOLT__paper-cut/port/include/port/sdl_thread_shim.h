/* SDL threads and atomics where the build has SDL (Aurora); the headless build has no SDL, so there a thread is never
   made (SDL_CreateThread gives NULL and every caller does the work in place, as it already does when a thread can't
   be made) and an atomic is a plain int (one thread only). */
#pragma once

#ifdef TTYD_BACKEND_AURORA
#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_thread.h>
#else
#include <stddef.h>
#ifndef SDLCALL
#define SDLCALL
#endif
typedef struct SDL_Thread SDL_Thread;
typedef struct SDL_AtomicInt {
    int value;
} SDL_AtomicInt;
typedef int(SDLCALL* PortShimThreadFn)(void*);
static inline SDL_Thread* portShimCreateThread(PortShimThreadFn fn, const char* name, void* data) {
    (void)fn;
    (void)name;
    (void)data;
    return NULL;
}
#define SDL_CreateThread(fn, name, data) portShimCreateThread((fn), (name), (data))
#define SDL_WaitThread(t, status) ((void)(t), (void)(status))
#define SDL_DetachThread(t) ((void)(t))
#define SDL_SetAtomicInt(a, v) ((a)->value = (v))
#define SDL_GetAtomicInt(a) ((a)->value)
#endif
