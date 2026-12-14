#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_PREFETCH_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_PREFETCH_H

#if !defined(OPENBLOOD_TARGET_PS2)
#define ZPrefetch(pAddress) __builtin_prefetch(pAddress)
#else
#define ZPrefetch(pAddress) \
    __asm__ __volatile__("pref 0,%0" : : "m"(*(const int *)(pAddress)))
#endif

#endif
