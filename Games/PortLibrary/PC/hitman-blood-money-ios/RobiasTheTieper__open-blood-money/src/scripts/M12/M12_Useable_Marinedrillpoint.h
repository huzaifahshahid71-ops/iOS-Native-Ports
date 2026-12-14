#ifndef OPENBLOOD_SCRIPTS_M12_M12_USEABLE_MARINEDRILLPOINT_H
#define OPENBLOOD_SCRIPTS_M12_M12_USEABLE_MARINEDRILLPOINT_H

#include "openblood/decompiled.h"

typedef struct {
    LocalVarEntry header;
    s8 isWearingRequiredSuit;
    u8 unknown15[3];
} M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_Frame;
typedef char check_m12_useable_marinedrillpoint_iswearingrequiredsuit_frame[(sizeof(void *) != 4 || sizeof(M12_Useable_Marinedrillpoint_IsWearingRequiredSuit_Frame) == 0x18) ? 1 : -1];

#endif
