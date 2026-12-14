#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_EXIT_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_EXIT_H

#if !defined(OPENBLOOD_TARGET_PS2)
#include <stdlib.h>
#endif

inline void ZJumpToExit() {
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__("j _exit\n\tnop");
#else
    _Exit(EXIT_SUCCESS);
#endif
}

inline void ZJumpToFunction(void (*pFunction)(const char *), const char *pArgument) {
#if !defined(OPENBLOOD_TARGET_PS2)
    pFunction(pArgument);
#else
    __asm__ __volatile__("move $4, %1\n\tjr %0\n\tnop" : : "r"(pFunction), "r"(pArgument) : "$4");
#endif
}

#endif
