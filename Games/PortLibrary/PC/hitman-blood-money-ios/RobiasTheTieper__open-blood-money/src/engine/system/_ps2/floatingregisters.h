#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_FLOATINGREGISTERS_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_FLOATINGREGISTERS_H

inline void ZSaveFloatRegisters(void *pDest) {
#if defined(OPENBLOOD_TARGET_PS2)
    float *pFloats = static_cast<float *>(pDest);
    __asm__ __volatile__(
        "swc1 $f0, 0x00(%0)\n\t"
        "swc1 $f1, 0x04(%0)\n\t"
        "swc1 $f2, 0x08(%0)\n\t"
        "swc1 $f3, 0x0c(%0)\n\t"
        "swc1 $f4, 0x10(%0)\n\t"
        "swc1 $f5, 0x14(%0)\n\t"
        "swc1 $f6, 0x18(%0)\n\t"
        "swc1 $f7, 0x1c(%0)\n\t"
        "swc1 $f8, 0x20(%0)\n\t"
        "swc1 $f9, 0x24(%0)\n\t"
        "swc1 $f10, 0x28(%0)\n\t"
        "swc1 $f11, 0x2c(%0)\n\t"
        "swc1 $f12, 0x30(%0)\n\t"
        "swc1 $f13, 0x34(%0)\n\t"
        "swc1 $f14, 0x38(%0)\n\t"
        "swc1 $f15, 0x3c(%0)\n\t"
        "swc1 $f16, 0x40(%0)\n\t"
        "swc1 $f17, 0x44(%0)\n\t"
        "swc1 $f18, 0x48(%0)\n\t"
        "swc1 $f19, 0x4c(%0)\n\t"
        "swc1 $f20, 0x50(%0)\n\t"
        "swc1 $f21, 0x54(%0)\n\t"
        "swc1 $f22, 0x58(%0)\n\t"
        "swc1 $f23, 0x5c(%0)\n\t"
        "swc1 $f24, 0x60(%0)\n\t"
        "swc1 $f25, 0x64(%0)\n\t"
        "swc1 $f26, 0x68(%0)\n\t"
        "swc1 $f27, 0x6c(%0)\n\t"
        "swc1 $f28, 0x70(%0)\n\t"
        "swc1 $f29, 0x74(%0)\n\t"
        "swc1 $f30, 0x78(%0)\n\t"
        "swc1 $f31, 0x7c(%0)"
        :
        : "r"(pFloats)
        : "memory");
#else
    (void)pDest;
#endif
}

inline void ZRestoreFloatRegisters(const void *pSource) {
#if defined(OPENBLOOD_TARGET_PS2)
    const float *pFloats = static_cast<const float *>(pSource);
    __asm__ __volatile__(
        "lwc1 $f0, 0x00(%0)\n\t"
        "lwc1 $f1, 0x04(%0)\n\t"
        "lwc1 $f2, 0x08(%0)\n\t"
        "lwc1 $f3, 0x0c(%0)\n\t"
        "lwc1 $f4, 0x10(%0)\n\t"
        "lwc1 $f5, 0x14(%0)\n\t"
        "lwc1 $f6, 0x18(%0)\n\t"
        "lwc1 $f7, 0x1c(%0)\n\t"
        "lwc1 $f8, 0x20(%0)\n\t"
        "lwc1 $f9, 0x24(%0)\n\t"
        "lwc1 $f10, 0x28(%0)\n\t"
        "lwc1 $f11, 0x2c(%0)\n\t"
        "lwc1 $f12, 0x30(%0)\n\t"
        "lwc1 $f13, 0x34(%0)\n\t"
        "lwc1 $f14, 0x38(%0)\n\t"
        "lwc1 $f15, 0x3c(%0)\n\t"
        "lwc1 $f16, 0x40(%0)\n\t"
        "lwc1 $f17, 0x44(%0)\n\t"
        "lwc1 $f18, 0x48(%0)\n\t"
        "lwc1 $f19, 0x4c(%0)\n\t"
        "lwc1 $f20, 0x50(%0)\n\t"
        "lwc1 $f21, 0x54(%0)\n\t"
        "lwc1 $f22, 0x58(%0)\n\t"
        "lwc1 $f23, 0x5c(%0)\n\t"
        "lwc1 $f24, 0x60(%0)\n\t"
        "lwc1 $f25, 0x64(%0)\n\t"
        "lwc1 $f26, 0x68(%0)\n\t"
        "lwc1 $f27, 0x6c(%0)\n\t"
        "lwc1 $f28, 0x70(%0)\n\t"
        "lwc1 $f29, 0x74(%0)\n\t"
        "lwc1 $f30, 0x78(%0)\n\t"
        "lwc1 $f31, 0x7c(%0)"
        :
        : "r"(pFloats)
        : "memory");
#else
    (void)pSource;
#endif
}

#endif
