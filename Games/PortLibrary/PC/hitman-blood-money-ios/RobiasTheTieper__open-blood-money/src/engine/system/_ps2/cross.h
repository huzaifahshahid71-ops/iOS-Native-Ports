#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_CROSS_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_CROSS_H

inline void ZCross(float *pResult, const float *v0, const float *v1) {
#if !defined(OPENBLOOD_TARGET_PS2)
    pResult[0] = v0[1] * v1[2] - v0[2] * v1[1];
    pResult[1] = v0[2] * v1[0] - v0[0] * v1[2];
    pResult[2] = v0[0] * v1[1] - v0[1] * v1[0];
#else
    __asm__(".set noreorder\n\tmula.s %8,%4\n\tmsub.s %0,%7,%5\n\tmula.s %6,%5\n\tmsub.s %1,%8,%3\n\tmula.s %7,%3\n\tmsub.s %2,%6,%4\n\t.set reorder"
        : "=&f"(pResult[0]), "=&f"(pResult[1]), "=f"(pResult[2])
        : "f"(v0[0]), "f"(v0[1]), "f"(v0[2]), "f"(v1[0]), "f"(v1[1]), "f"(v1[2]));
#endif
}

#endif
