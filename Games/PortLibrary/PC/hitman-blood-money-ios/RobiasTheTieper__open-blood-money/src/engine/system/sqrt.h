#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SQRT_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SQRT_H

inline float ZSqrt(float value) {
#if !defined(OPENBLOOD_TARGET_PS2)
    return __builtin_sqrtf(value);
#else
    __asm__ __volatile__(".set push\n\t.set noreorder\n\tsqrt.s %0,%1\n\t.set pop" : "=&f"(value) : "f"(value));
    return value;
#endif
}

#endif
