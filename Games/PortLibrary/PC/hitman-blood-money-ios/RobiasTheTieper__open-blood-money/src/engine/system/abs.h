#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_ABS_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_ABS_H

inline float ZAbs(float fVal) {
#if !defined(OPENBLOOD_TARGET_PS2)
    return __builtin_fabsf(fVal);
#else
    float fAbs;
    __asm__(".set noreorder\n\tabs.s %0,%1\n\t.set reorder" : "=&f"(fAbs) : "f"(fVal));
    return fAbs;
#endif
}

#endif
