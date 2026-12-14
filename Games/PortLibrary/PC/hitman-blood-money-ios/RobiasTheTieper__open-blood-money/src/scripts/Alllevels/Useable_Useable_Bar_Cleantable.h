#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_BAR_CLEANTABLE_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_BAR_CLEANTABLE_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_BAR_CLEANTABLE_VARIABLES

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    s32 useResult;
} Alllevels_Useable_Useable_Bar_Cleantable_F6_Frame;
typedef char check_alllevels_useable_useable_bar_cleantable_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Bar_Cleantable_F6_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    s32 useResult;
} Alllevels_Useable_Useable_Bar_Cleantable_UseObject_Frame;
typedef char check_alllevels_useable_useable_bar_cleantable_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Bar_Cleantable_UseObject_Frame) == 0x1c) ? 1 : -1];

#endif
