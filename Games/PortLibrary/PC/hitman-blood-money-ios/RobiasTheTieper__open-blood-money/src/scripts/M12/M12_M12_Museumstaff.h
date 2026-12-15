#ifndef OPENBLOOD_SCRIPTS_M12_M12_MUSEUMSTAFF_H
#define OPENBLOOD_SCRIPTS_M12_M12_MUSEUMSTAFF_H

#include "Alllevels/Civilian.h"

#define M12_M12_MUSEUMSTAFF_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES

typedef struct {
    M12_M12_MUSEUMSTAFF_VARIABLES
} M12_M12_Museumstaff_Variables;
typedef char check_m12_m12_museumstaff_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Museumstaff_Variables) == 0x290) ? 1 : -1];

typedef Alllevels_Civilian_StateVariables M12_M12_Museumstaff_StateVariables;

#endif
