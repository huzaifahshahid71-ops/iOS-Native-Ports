#ifndef OPENBLOOD_SCRIPTS_M11_M11_LEVELCONTROL_H
#define OPENBLOOD_SCRIPTS_M11_M11_LEVELCONTROL_H

#include "Alllevels/Levelcontrol.h"

#define M11_M11_LEVELCONTROL_VARIABLES \
    ALLLEVELS_LEVELCONTROL_VARIABLES \
    union { \
        u32 mask; \
        struct { \
            u8 objective1TargetKilled : 1; \
            u8 objective4TargetKilled : 1; \
            u8 objective2TargetKilled : 1; \
            u8 objective5TargetKilled : 1; \
            u8 pauseHeavenOnStart : 1; \
            u8 flag4_5 : 1; \
            u8 karaokeOn : 1; \
            u8 pyroShowOn : 1; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF objective4Target; \
    REF objective5Target; \
    REF objective1Target; \
    REF heavenBox; \
    REF hellBox; \
    REF cutSceneTarget; \
    REF computer; \
    REF computerAction; \
    REF exitAction; \
    REF areaDoor; \
    REF importedRef30; \
    REF objective2Target; \
    REF pyroController; \
    REF atriumConfetti; \
    REF panoramaConfetti; \
    REF heavenEffects; \
    REF hellEffects;

typedef struct {
    M11_M11_LEVELCONTROL_VARIABLES
} M11_M11_Levelcontrol_Variables;
typedef char check_m11_m11_levelcontrol_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Levelcontrol_Variables) == 0x4c) ? 1 : -1];

#endif
