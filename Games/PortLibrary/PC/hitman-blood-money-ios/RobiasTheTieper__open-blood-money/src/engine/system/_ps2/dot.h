#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_DOT_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_DOT_H

inline float ZDot(const float *v0, const float *v1) {
#if !defined(OPENBLOOD_TARGET_PS2)
    return v0[0] * v1[0] + v0[1] * v1[1] + v0[2] * v1[2];
#else
    float fDot;
    __asm__(".set noreorder\n\tmula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6\n\t.set reorder"
        : "=f"(fDot)
        : "f"(v0[0]), "f"(v0[1]), "f"(v0[2]), "f"(v1[0]), "f"(v1[1]), "f"(v1[2]));
    return fDot;
#endif
}

inline void ZDot(float &fResult, const float *v0, const float *v1) {
#if !defined(OPENBLOOD_TARGET_PS2)
    fResult = v0[0] * v1[0] + v0[1] * v1[1] + v0[2] * v1[2];
#else
    __asm__(".set noreorder\n\tmula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6\n\t.set reorder"
        : "=f"(fResult)
        : "f"(v0[0]), "f"(v0[1]), "f"(v0[2]), "f"(v1[0]), "f"(v1[1]), "f"(v1[2]));
#endif
}

#endif
