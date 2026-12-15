/* The few SDL calls online play's relay link and sealing make (online_ws_pc.c, online_seal_pc.c): SDL's own on
 * Aurora; on the headless test build (no SDL) the same calls on the system's threads, so a headless game speaks the
 * shipped path too (the relay's WebSocket, TLS, the seal) and the tests can play rooms on the real relay code (a
 * local `wrangler dev`, tools/port/testpass.py's "link": "local"). PORT_ONLINE_WS says the build has them. */
#pragma once

#ifdef TTYD_BACKEND_AURORA
#include <SDL3/SDL.h>
#else
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#endif

#ifndef SDLCALL
#define SDLCALL
#endif
typedef uint64_t Uint64;
typedef uint32_t Uint32;
typedef int32_t Sint32;
typedef int(*SDL_ThreadFunction)(void* data);

static inline void SDL_Log(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    printf("INFO: ");
    vprintf(fmt, ap);
    printf("\n");
    fflush(stdout);
    va_end(ap);
}

static inline Uint64 SDL_GetTicksNS(void) {
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (Uint64)ts.tv_sec * 1000000000ull + (Uint64)ts.tv_nsec;
}

static inline Uint64 SDL_GetTicks(void) {
    return SDL_GetTicksNS() / 1000000ull;
}

static inline void SDL_Delay(Uint32 ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    usleep((useconds_t)ms * 1000u);
#endif
}

/* (a nonce's padding and the like: never a key's; those come from Mbed TLS's entropy) */
static inline Sint32 SDL_rand(Sint32 n) {
    static uint64_t s;
    if (s == 0) {
        s = SDL_GetTicksNS() | 1u;
    }
    s ^= s << 13;
    s ^= s >> 7;
    s ^= s << 17;
    return n > 0 ? (Sint32)(s % (uint64_t)n) : 0;
}

#ifdef _WIN32
typedef struct SDL_Mutex {
    CRITICAL_SECTION cs;
} SDL_Mutex;
static inline SDL_Mutex* SDL_CreateMutex(void) {
    SDL_Mutex* m = (SDL_Mutex*)malloc(sizeof(SDL_Mutex));
    if (m != NULL) {
        InitializeCriticalSection(&m->cs);
    }
    return m;
}
static inline void SDL_LockMutex(SDL_Mutex* m) {
    if (m != NULL) {
        EnterCriticalSection(&m->cs);
    }
}
static inline void SDL_UnlockMutex(SDL_Mutex* m) {
    if (m != NULL) {
        LeaveCriticalSection(&m->cs);
    }
}

typedef struct SDL_Thread {
    HANDLE h;
    SDL_ThreadFunction fn;
    void* data;
} SDL_Thread;
static inline DWORD WINAPI portNetThreadMain(LPVOID p) {
    SDL_Thread* t = (SDL_Thread*)p;
    return (DWORD)t->fn(t->data);
}
static inline SDL_Thread* SDL_CreateThread(SDL_ThreadFunction fn, const char* name, void* data) {
    SDL_Thread* t = (SDL_Thread*)malloc(sizeof(SDL_Thread));
    (void)name;
    if (t == NULL) {
        return NULL;
    }
    t->fn = fn;
    t->data = data;
    t->h = CreateThread(NULL, 0, portNetThreadMain, t, 0, NULL);
    if (t->h == NULL) {
        free(t);
        return NULL;
    }
    return t;
}
/* (the thread's own record stays: it reads it as it starts; one per connection, a few bytes) */
static inline void SDL_DetachThread(SDL_Thread* t) {
    if (t != NULL) {
        CloseHandle(t->h);
    }
}

typedef volatile LONG SDL_SpinLock;
static inline void SDL_LockSpinlock(SDL_SpinLock* l) {
    while (InterlockedCompareExchange(l, 1, 0) != 0) {
        Sleep(0);
    }
}
static inline void SDL_UnlockSpinlock(SDL_SpinLock* l) {
    InterlockedExchange(l, 0);
}
#else
typedef struct SDL_Mutex {
    pthread_mutex_t m;
} SDL_Mutex;
static inline SDL_Mutex* SDL_CreateMutex(void) {
    SDL_Mutex* m = (SDL_Mutex*)malloc(sizeof(SDL_Mutex));
    if (m != NULL) {
        pthread_mutex_init(&m->m, NULL);
    }
    return m;
}
static inline void SDL_LockMutex(SDL_Mutex* m) {
    if (m != NULL) {
        pthread_mutex_lock(&m->m);
    }
}
static inline void SDL_UnlockMutex(SDL_Mutex* m) {
    if (m != NULL) {
        pthread_mutex_unlock(&m->m);
    }
}

typedef struct SDL_Thread {
    pthread_t t;
    SDL_ThreadFunction fn;
    void* data;
} SDL_Thread;
static inline void* portNetThreadMain(void* p) {
    SDL_Thread* t = (SDL_Thread*)p;
    t->fn(t->data);
    return NULL;
}
static inline SDL_Thread* SDL_CreateThread(SDL_ThreadFunction fn, const char* name, void* data) {
    SDL_Thread* t = (SDL_Thread*)malloc(sizeof(SDL_Thread));
    (void)name;
    if (t == NULL) {
        return NULL;
    }
    t->fn = fn;
    t->data = data;
    if (pthread_create(&t->t, NULL, portNetThreadMain, t) != 0) {
        free(t);
        return NULL;
    }
    return t;
}
static inline void SDL_DetachThread(SDL_Thread* t) {
    if (t != NULL) {
        pthread_detach(t->t);
    }
}

typedef int SDL_SpinLock;
static inline void SDL_LockSpinlock(SDL_SpinLock* l) {
    while (__sync_lock_test_and_set(l, 1) != 0) {
        sched_yield();
    }
}
static inline void SDL_UnlockSpinlock(SDL_SpinLock* l) {
    __sync_lock_release(l);
}
#endif
#endif
