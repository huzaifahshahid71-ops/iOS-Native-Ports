#ifndef OPENBLOOD_SCRIPTS_M12_M12_JUSTICE_H
#define OPENBLOOD_SCRIPTS_M12_M12_JUSTICE_H

#include "Alllevels/Poodle.h"

#define M12_M12_JUSTICE_VARIABLES \
    ALLLEVELS_POODLE_VARIABLES

typedef struct {
    M12_M12_JUSTICE_VARIABLES
} M12_M12_Justice_Variables;
typedef char check_m12_m12_justice_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Justice_Variables) == 0x1e0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    u32 m_rThis;
} M12_M12_Justice_IsSelfDead_Frame;
typedef char check_m12_m12_justice_isselfdead_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Justice_IsSelfDead_Frame) == 0x1c) ? 1 : -1];

#endif
