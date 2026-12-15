#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_DEBUGBREAK_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_DEBUGBREAK_H

inline void ZDebugBreak() {
#if !defined(OPENBLOOD_TARGET_PS2)
    __builtin_trap();
#else
    __asm__ __volatile__("break");
#endif
}

#endif
