#ifndef OPENBLOOD_SCRIPTS_M06_M06_POLICEMAN_H
#define OPENBLOOD_SCRIPTS_M06_M06_POLICEMAN_H

#include "Alllevels/Guard.h"

#define M06_M06_POLICEMAN_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES

typedef struct {
    M06_M06_POLICEMAN_VARIABLES
} M06_M06_Policeman_Variables;
typedef char check_m06_m06_policeman_variables[(sizeof(void *) != 4 || sizeof(M06_M06_Policeman_Variables) == 0x2dc) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M06_M06_Policeman_StateVariables;

#endif
