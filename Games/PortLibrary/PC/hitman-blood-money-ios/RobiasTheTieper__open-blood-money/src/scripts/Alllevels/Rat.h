#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_RAT_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_RAT_H

#include "Alllevels/Basefunc.h"

#define ALLLEVELS_RAT_VARIABLES \
    ALLLEVELS_BASEFUNC_VARIABLES \
    union { \
        u32 packedFlagsAndClip; \
        struct { \
            u8 wasDamaged : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    anim hitAnim; \
    anim headshotClip; \
    anim runForwardAnim; \
    anim usualClip; \
    anim rareClip; \
    anim walkForwardAnim; \
    REF waypoints;

typedef struct {
    ALLLEVELS_RAT_VARIABLES
} Alllevels_Rat_Variables;
typedef char check_alllevels_rat_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Rat_Variables) == 0x190) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 obj;
    s32 objectPositionX;
    s32 objectPositionY;
    s32 objectPositionZ;
} Alllevels_Rat_MoveAwayFromObject_Frame;
typedef char check_alllevels_rat_moveawayfromobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Rat_MoveAwayFromObject_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pointX;
    s32 pointY;
    s32 pointZ;
    s32 waypointIndex;
    s32 waypointCount;
    REF randomWaypoint;
    REF waypoint;
    s32 moveResult;
    u8 unknown34[24];
    v3 waypointPosition;
    u8 unknown58[12];
} Alllevels_Rat_MoveToWaypointAwayFromPoint_Frame;
typedef char check_alllevels_rat_movetowaypointawayfrompoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Rat_MoveToWaypointAwayFromPoint_Frame) == 0x64) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoint;
    s32 firstMoveResult;
    s32 secondMoveResult;
} Alllevels_Rat_PatrolToRandomWaypoint_Frame;
typedef char check_alllevels_rat_patroltorandomwaypoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Rat_PatrolToRandomWaypoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distancetoobject;
} Alllevels_Rat_MoveAwayFromObjectState_run_Frame;
typedef char check_alllevels_rat_moveawayfromobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Rat_MoveAwayFromObjectState_run_Frame) == 0x18) ? 1 : -1];


#endif
