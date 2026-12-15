#pragma once
#if defined(__x86_64__) || defined(_M_X64)
#include_next <emmintrin.h>
#else
#define SIMDE_ENABLE_NATIVE_ALIASES
#include <simde/x86/sse2.h>
#endif
