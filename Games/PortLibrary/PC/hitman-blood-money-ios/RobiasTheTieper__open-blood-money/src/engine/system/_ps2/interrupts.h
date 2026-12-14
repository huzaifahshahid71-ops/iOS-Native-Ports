#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_INTERRUPTS_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_INTERRUPTS_H

inline void ZEnableInterrupts() {
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__("ei");
#endif
}

#endif
