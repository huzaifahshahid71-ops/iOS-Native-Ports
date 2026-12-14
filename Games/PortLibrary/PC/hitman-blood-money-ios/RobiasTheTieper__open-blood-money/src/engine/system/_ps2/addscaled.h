#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_ADDSCALED_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_PS2_ADDSCALED_H

#if !defined(OPENBLOOD_TARGET_PS2)
#define ZAddScaled(pDest, pBase, pDirection, fScale) \
    do { \
        float vResult[3]; \
        vResult[0] = (pBase)[0] + (fScale) * (pDirection)[0]; \
        vResult[1] = (pBase)[1] + (fScale) * (pDirection)[1]; \
        vResult[2] = (pBase)[2] + (fScale) * (pDirection)[2]; \
        (pDest)[0] = vResult[0]; \
        (pDest)[1] = vResult[1]; \
        (pDest)[2] = vResult[2]; \
    } while (0)
#else
#define ZAddScaled(pDest, pBase, pDirection, fScale) \
    do { \
        __asm__(".set noreorder\n\t" \
                "mtc1 $0,$f0\n\t" \
                "adda.s %3,$f0\n\tmadd.s %0,%6,%7\n\t" \
                "adda.s %4,$f0\n\tmadd.s %1,%6,%8\n\t" \
                "adda.s %5,$f0\n\tmadd.s %2,%6,%9\n\t" \
                ".set reorder" \
            : "=&f"((pDest)[0]), "=&f"((pDest)[1]), "=f"((pDest)[2]) \
            : "f"((pBase)[0]), "f"((pBase)[1]), "f"((pBase)[2]), "f"(fScale), \
            "f"((pDirection)[0]), "f"((pDirection)[1]), "f"((pDirection)[2]) \
            : "$f0"); \
    } while (0)
#endif

#endif
