#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_PACKUNITCOLOR_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_PACKUNITCOLOR_H

#if !defined(OPENBLOOD_TARGET_PS2)
#define ZPackUnitColorChannel(fVal, fScale, fZero, fBias, fOne) \
    static_cast<uint32>(static_cast<int32>((fBias) + ((fVal) < (fZero) ? (fZero) : (fVal) > (fOne) ? (fOne) \
                                                                                                   : (fVal)) \
            * (fScale)))
#define ZPackUnitColor(uRes, fX, fY, fZ, fScale, fZero, fBias, fOne) \
    do { \
        (uRes) = (ZPackUnitColorChannel(fZ, fScale, fZero, fBias, fOne) << 16) | (ZPackUnitColorChannel(fY, fScale, fZero, fBias, fOne) << 8) | ZPackUnitColorChannel(fX, fScale, fZero, fBias, fOne); \
    } while (0)
#else
#define ZPackUnitColor(uRes, fX, fY, fZ, fScale, fZero, fBias, fOne) \
    __asm__(".set noreorder\n\t" \
            "max.s $f2,%5,%3\n\tmax.s $f1,%5,%2\n\tmax.s $f0,%5,%1\n\t" \
            "min.s $f2,%7,$f2\n\tmin.s $f1,%7,$f1\n\tmin.s $f0,%7,$f0\n\t" \
            "adda.s %6,%5\n\tmadd.s $f2,$f2,%4\n\tmadd.s $f1,$f1,%4\n\tmadd.s $f0,$f0,%4\n\t" \
            "cvt.w.s $f2,$f2\n\tcvt.w.s $f1,$f1\n\tcvt.w.s $f0,$f0\n\t" \
            "mfc1 %0,$f2\n\tmfc1 $9,$f1\n\tmfc1 $8,$f0\n\tsll %0,%0,16\n\tsll $9,$9,8\n\tor %0,$8,%0\n\tor %0,$9,%0\n\t" \
            ".set reorder" \
        : "=r"(uRes) \
        : "f"(fX), "f"(fY), "f"(fZ), "f"(fScale), "f"(fZero), "f"(fBias), "f"(fOne) \
        : "$f0", "$f1", "$f2", "$8", "$9")
#endif

#endif
