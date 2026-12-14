#ifndef OPENBLOOD_SCRIPTS_M11_M11_AGENTCIA_H
#define OPENBLOOD_SCRIPTS_M11_M11_AGENTCIA_H

#include "Alllevels/Armed.h"

#define M11_M11_AGENTCIA_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        s32 projectorFlags; \
        struct { \
            u8 : 1; \
            u8 arrangerReadyForShow : 1; \
            u8 : 1; \
            u8 hitmanInProjectorRoom : 1; \
            u8 insideArea : 1; \
            u8 : 1; \
            u8 insideRoom : 1; \
            u8 inProjectorAlert : 1; \
            u8 : 3; \
            u8 projectorOn : 1; \
            u8 flag2A0_12 : 1; \
            u8 : 3; \
            u8 projectorCheckCounter; \
            s8 subState; \
        }; \
    }; \
    f32 cuddleResumeTime; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    signalElevatorWaypoint; \
    s32 lookAt; \
    REF cameraAnchor; \
    REF contact; \
    REF importedRef2B8; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    elevatorWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    lookLeftRightWaypoint; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    preSuitcaseWaypoint; \
    REF arrangerScript; \
    REF watchedVolume; \
    REF waypoint; \
    REF importedRef2D4; \
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *) \
    projectorWaypoint; \
    REF importedRef2DC; \
    REF importedRef2E0; \
    REF importedRef2E4; \
    REF waypoint2; \
    u8 unknown2EC[4]; \
    u16 clip6; \
    u16 clip2; \
    u16 clip4; \
    u16 clip5; \
    u8 unknown2F8[2]; \
    u16 bathroomEnterAnim; \
    u16 bathroomExitAnim; \
    u8 unknown2FE[4]; \
    u16 clip3; \
    u8 unknown304[2]; \
    anim putDownClip; \
    u16 clip; \
    u8 unknown30A[2]; \
    REF suitList; \
    REF listedScripts; \
    REF waypointList2; \
    REF briefcase; \
    REF importedRef31C; \
    REF importedRef320; \
    REF currentSuitcase;

typedef struct {
    M11_M11_AGENTCIA_VARIABLES
} M11_M11_Agentcia_Variables;
typedef char check_m11_m11_agentcia_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Agentcia_Variables) == 0x328) ? 1 : -1];

#endif
