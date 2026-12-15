#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_VU0WAIT_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_VU0WAIT_H

inline void ZWaitVU0Microprogram() {
#if defined(OPENBLOOD_TARGET_PS2)
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "1:\n\t"
        "bc0t 3f\n\t"
        "nop\n\t"
        "nop\n\t"
        "bc0t 3f\n\t"
        "nop\n\t"
        "nop\n\t"
        "bc0t 3f\n\t"
        "nop\n\t"
        "nop\n\t"
        "bc0f 1b\n\t"
        "nop\n\t"
        "nop\n\t"
        "3:\n\t"
        ".set reorder\n\t" ::: "memory");
#endif
}

#endif
