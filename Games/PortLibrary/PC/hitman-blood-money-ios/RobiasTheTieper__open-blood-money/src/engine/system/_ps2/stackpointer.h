#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_STACKPOINTER_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_STACKPOINTER_H

inline void ZSetStackPointer(void *pStackTop) {
#if !defined(OPENBLOOD_TARGET_PS2)
    (void)pStackTop;
#else
    __asm__ __volatile__("move $sp, %0" : : "r"(pStackTop));
#endif
}

#endif
