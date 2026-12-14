/* The headless build's stand-in for the few SDL calls Archipelago's client makes (port/archipelago:
 * ap_client.cpp, ttyd_ap.cpp, ap_native.cpp, ttyd_rando.cpp). Headless has no SDL; these do what SDL's do with
 * the C library: its log on the standard output (as Aurora's console shows it, "INFO: ..."), its clock, whole
 * files read and written. Only the headless Archipelago library sees this folder (CMakeLists.txt). */
#ifndef PORT_HEADLESS_AP_SDL_H
#define PORT_HEADLESS_AP_SDL_H

#include <errno.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

typedef uint64_t Uint64;
typedef uint32_t Uint32;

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

static inline const char* SDL_GetError(void) {
    return strerror(errno);
}

static inline void SDL_free(void* p) {
    free(p);
}

static inline void* SDL_LoadFile(const char* path, size_t* size) {
    FILE* f = fopen(path, "rb");
    long n;
    char* data;
    if (f == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = (char*)malloc((size_t)(n > 0 ? n : 0) + 1);
    if (data == NULL || (n > 0 && fread(data, 1, (size_t)n, f) != (size_t)n)) {
        free(data);
        fclose(f);
        return NULL;
    }
    data[n > 0 ? n : 0] = '\0';
    fclose(f);
    if (size != NULL) {
        *size = (size_t)(n > 0 ? n : 0);
    }
    return data;
}

static inline bool SDL_SaveFile(const char* path, const void* data, size_t size) {
    FILE* f = fopen(path, "wb");
    bool ok;
    if (f == NULL) {
        return false;
    }
    ok = fwrite(data, 1, size, f) == size;
    return fclose(f) == 0 && ok;
}

static inline bool SDL_CreateDirectory(const char* path) {
#ifdef _WIN32
    return _mkdir(path) == 0 || errno == EEXIST;
#else
    return mkdir(path, 0755) == 0 || errno == EEXIST;
#endif
}

typedef FILE SDL_IOStream;

static inline SDL_IOStream* SDL_IOFromFile(const char* path, const char* mode) {
    return fopen(path, mode);
}

static inline size_t SDL_WriteIO(SDL_IOStream* io, const void* data, size_t size) {
    return fwrite(data, 1, size, io);
}

static inline bool SDL_CloseIO(SDL_IOStream* io) {
    return fclose(io) == 0;
}

static inline bool SDL_FlushIO(SDL_IOStream* io) {
    return fflush(io) == 0;
}

static inline bool SDL_RenamePath(const char* from, const char* to) {
#ifdef _WIN32
    remove(to); /* (SDL's replaces an existing file; the C library's rename doesn't on Windows) */
#endif
    return rename(from, to) == 0;
}

static inline bool SDL_RemovePath(const char* path) {
    return remove(path) == 0;
}

static inline bool SDL_SetError(const char* fmt, ...) {
    (void)fmt; /* (SDL_GetError says errno's here) */
    return false;
}

/* an IO stream's properties: the stream itself, its FILE (the only one asked for) */
typedef uintptr_t SDL_PropertiesID;
#define SDL_PROP_IOSTREAM_FILE_DESCRIPTOR_NUMBER "SDL.iostream.file_descriptor"
#define SDL_PROP_IOSTREAM_STDIO_FILE_POINTER "SDL.iostream.stdio.file"

static inline SDL_PropertiesID SDL_GetIOProperties(SDL_IOStream* io) {
    return (SDL_PropertiesID)io;
}

static inline int64_t SDL_GetNumberProperty(SDL_PropertiesID props, const char* name, int64_t fallback) {
    (void)props;
    (void)name;
    return fallback;
}

static inline void* SDL_GetPointerProperty(SDL_PropertiesID props, const char* name, void* fallback) {
    return strcmp(name, SDL_PROP_IOSTREAM_STDIO_FILE_POINTER) == 0 ? (void*)props : fallback;
}

#endif
