#ifndef OPENBLOOD_SCRIPTS_M00_M00_ENTRANCEBIRD_H
#define OPENBLOOD_SCRIPTS_M00_M00_ENTRANCEBIRD_H

#include "M00_M00_Basebird.h"

#define M00_ENTRANCEBIRD_VARIABLES \
    M00_M00_BASEBIRD_VARIABLES \
    union { \
        u32 flags80; \
        struct { \
            u8 flag80_0 : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    v3 stayPosition;

typedef struct {
    M00_ENTRANCEBIRD_VARIABLES
} M00_Entrancebird_Variables;
typedef char check_m00_entrancebird_variables[(sizeof(void *) != 4 || sizeof(M00_Entrancebird_Variables) == 0x90) ? 1 : -1];

#endif
