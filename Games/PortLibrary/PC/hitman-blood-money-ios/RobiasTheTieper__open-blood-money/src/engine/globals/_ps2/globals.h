#ifndef OPENBLOOD_INCLUDE_ENGINE_GLOBALS__PS2_GLOBALS_H
#define OPENBLOOD_INCLUDE_ENGINE_GLOBALS__PS2_GLOBALS_H

// The PS2 cannot load a float through lwc1 from a byte-packed (unaligned)
// address, so serialized values are assembled in a stack temporary first.
inline float GetFloat(void *pOddData) {
    float fValue;
    ((unsigned char *)&fValue)[0] = ((unsigned char *)pOddData)[0];
    ((unsigned char *)&fValue)[1] = ((unsigned char *)pOddData)[1];
    ((unsigned char *)&fValue)[2] = ((unsigned char *)pOddData)[2];
    ((unsigned char *)&fValue)[3] = ((unsigned char *)pOddData)[3];
    return fValue;
}

#endif
