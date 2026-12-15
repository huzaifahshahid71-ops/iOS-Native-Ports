#pragma once
#if defined(__x86_64__) || defined(_M_X64)
#include_next <immintrin.h>
#else
#define SIMDE_ENABLE_NATIVE_ALIASES
#include <simde/x86/sse4.1.h>
#ifndef _mm_pause
static inline void _mm_pause(void) {
#if defined(__aarch64__) || defined(_M_ARM64)
    __asm__ __volatile__("yield" ::: "memory");
#endif
}
#endif
#endif
