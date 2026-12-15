#ifndef OPENBLOOD_SCRIPTS_M12_M12_GUARDBASE_H
#define OPENBLOOD_SCRIPTS_M12_M12_GUARDBASE_H

#include "Alllevels/Guard.h"

#define M12_M12_GUARDBASE_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    u8 sweepLength; \
    u8 startWaypoint; \
    u8 unknown2DE[2]; \
    s32 sweepCommandData; \
    const STATECONTROLLER *sweepState; \
    const STATECONTROLLER *sweepWaypointsState;

typedef struct {
    M12_M12_GUARDBASE_VARIABLES
} M12_M12_Guardbase_Variables;
typedef char check_m12_m12_guardbase_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Guardbase_Variables) == 0x2ec) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 sweepLength;
    u8 startWaypoint;
    u8 unknown16[2];
    REF waypoints;
    s8 step;
    s8 waypointCount;
    s8 waypointIndex;
    s8 pass;
    f32 shoutRoll;
    REF waypoint;
    s32 walkResult;
    s32 approachResult;
    REF sweepList;
} M12_M12_Guardbase_SweepWaypoints_Frame;
typedef char check_m12_m12_guardbase_sweepwaypoints_frame[(sizeof(void *) != 4 || sizeof(M12_M12_Guardbase_SweepWaypoints_Frame) == 0x34) ? 1 : -1];

typedef struct {
    const STATECONTROLLER *idleState;
    u8 unknown4[56];
} M12_M12_Guardbase_SweepWaypointsState_Variables;
typedef char check_m12_m12_guardbase_sweepwaypointsstate_variables[(sizeof(void *) != 4 || sizeof(M12_M12_Guardbase_SweepWaypointsState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    M12_M12_Guardbase_SweepWaypointsState_Variables sweepWaypointsState;
    Alllevels_Guard_StateVariables inherited;
} M12_M12_Guardbase_StateVariables;

#endif
