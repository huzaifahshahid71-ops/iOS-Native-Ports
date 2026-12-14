#ifndef OPENBLOOD_SCRIPTS_M00_M00_GANGSTABASE_H
#define OPENBLOOD_SCRIPTS_M00_M00_GANGSTABASE_H

#include "Alllevels/Guard.h"

#define M00_M00_GANGSTABASE_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES

typedef struct {
    M00_M00_GANGSTABASE_VARIABLES
} M00_M00_Gangstabase_Variables;
typedef char check_m00_m00_gangstabase_variables[(sizeof(void *) != 4 || sizeof(M00_M00_Gangstabase_Variables) == 0x2dc) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M00_M00_Gangstabase_StateVariables;

#endif
