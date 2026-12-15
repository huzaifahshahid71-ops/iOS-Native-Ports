#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_VEHICLES_CAR_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_VEHICLES_CAR_H

#include "openblood/decompiled.h"

typedef enum {
    CAR_FLAG_HITMAN_IN_BOX = 0x1,
    CAR_FLAG_INIT_DIR_POS = 0x2,
    CAR_FLAG_FOLLOWING_PATH = 0x4,
    CAR_FLAG_PATH_FINISHED = 0x8,
    CAR_FLAG_ANIM_ENDED = 0x10
} CarFlags;

#define ALLLEVELS_VEHICLES_CAR_VARIABLES \
    union { \
        s32 carFlags; \
        struct { \
            u8 hitmanInSlowBox : 1; \
            u8 : 1; \
            u8 followingPath : 1; \
            u8 pathFinished : 1; \
            u8 animEnded : 1; \
            u8 : 3; \
            s8 seatOccupied[4]; \
        }; \
    }; \
    s32 engineSoundHandle; \
    s32 activeAnimId; \
    f32 speedMultiplier; \
    REF poseInFrontLeft; \
    REF poseInFrontRight; \
    REF poseInBackLeft; \
    REF poseInBackRight; \
    REF poseOutFrontLeft; \
    REF poseOutFrontRight; \
    REF poseOutBackLeft; \
    REF poseOutBackRight; \
    REF notifyOnFinish; \
    REF path; \
    s32 engineSound; \
    anim animInFrontLeft; \
    anim animInFrontRight; \
    anim animInBackLeft; \
    anim animInBackRight; \
    anim animOutFrontLeft; \
    anim animOutFrontRight; \
    anim animOutBackLeft; \
    anim animOutBackRight; \
    REF linkedObject;

typedef struct {
    ALLLEVELS_VEHICLES_CAR_VARIABLES
} Alllevels_Vehicles_Car_Variables;
typedef char check_alllevels_vehicles_car_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Vehicles_Car_Variables) == 0x54) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 initDirPos : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF path;
    v3 endPoint;
} Alllevels_Vehicles_Car_FollowPath_Frame;
typedef char check_alllevels_vehicles_car_followpath_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Vehicles_Car_FollowPath_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 destination;
} Alllevels_Vehicles_Car_MoveCarToAndWait_Frame;
typedef char check_alllevels_vehicles_car_movecartoandwait_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Vehicles_Car_MoveCarToAndWait_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 initDirPos : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF path;
} Alllevels_Vehicles_Car_SetCarPath_Frame;
typedef char check_alllevels_vehicles_car_setcarpath_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Vehicles_Car_SetCarPath_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 speedMultiplier;
} Alllevels_Vehicles_Car_SetCarSpeedMultiplier_Frame;
typedef char check_alllevels_vehicles_car_setcarspeedmultiplier_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Vehicles_Car_SetCarSpeedMultiplier_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seatIndex;
} Alllevels_Vehicles_Car_root_enter_Frame;
typedef char check_alllevels_vehicles_car_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Vehicles_Car_root_enter_Frame) == 0x18) ? 1 : -1];


#endif
