#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_BIRD_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_BIRD_H

#include "Alllevels/Baseboid.h"

#define ALLLEVELS_BIRD_VARIABLES \
    ALLLEVELS_BASEBOID_VARIABLES \
    union { \
        s32 options; \
        struct { \
            u8 enableFlocking : 1; \
            u8 hasDestinations : 1; \
            u8 usePositionObject : 1; \
            u8 watchForPlayer : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 soundHandle; \
    f32 playerAlarmDistance; \
    f32 maximumForce; \
    f32 maximumSpeed; \
    f32 minimumSpeed; \
    REF destination; \
    REF positionObject; \
    REF importedRef2C; \
    s32 secondSoundResource; \
    s32 importedInt34; \
    s32 soundResource; \
    ScriptState *watchThread; \
    REF destinations; \
    v3 position; \
    anim fallClip; \
    anim dieTumbleAnim; \
    anim cruiseClip; \
    anim approachClip; \
    anim landingClip; \
    anim flyFlapBeforeLandingAnim; \
    anim clip; \
    u16 standPeckingAnim; \
    anim standRelaxedAnim; \
    anim standTenseAnim; \
    u16 initialClip; \
    u8 unknown66[2]; \
    u32 activationList; \
    v3 seekPosition;

typedef struct {
    ALLLEVELS_BIRD_VARIABLES
} Alllevels_Bird_Variables;
typedef char check_alllevels_bird_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_Variables) == 0x78) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 nr;
    u8 unknown16[2];
    u32 ref;
    f32 x;
    f32 y;
    f32 z;
} Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame;
typedef char check_alllevels_bird_activatelistedobjectsatownposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_ActivateListedObjectsAtOwnPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distancetoobject;
} Alllevels_Bird_PlayProximitySound_Frame;
typedef char check_alllevels_bird_playproximitysound_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_PlayProximitySound_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Bird_PlayRandomStandingAnimation_Frame;
typedef char check_alllevels_bird_playrandomstandinganimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_PlayRandomStandingAnimation_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_BIRD_WAITTHENCHOOSENEXTBEHAVIOR_ARGUMENTS \
    f32 nextChance; \
    f32 chance;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BIRD_WAITTHENCHOOSENEXTBEHAVIOR_ARGUMENTS
    f32 destinationRoll;
} Alllevels_Bird_WaitThenChooseNextBehavior_Frame;
typedef char check_alllevels_bird_waitthenchoosenextbehavior_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_WaitThenChooseNextBehavior_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 selectionRoll;
} Alllevels_Bird_LandedWatchState_run_Frame;
typedef char check_alllevels_bird_landedwatchstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_LandedWatchState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 deadline;
} Alllevels_Bird_ShotDownFallState_run_Frame;
typedef char check_alllevels_bird_shotdownfallstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_ShotDownFallState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 nextChance;
} Alllevels_Bird_CruiseFlightState_run_Frame;
typedef char check_alllevels_bird_cruiseflightstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_CruiseFlightState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomDirection;
} Alllevels_Bird_FlockingFlightState_enter_Frame;
typedef char check_alllevels_bird_flockingflightstate_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_FlockingFlightState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 selectionRoll;
} Alllevels_Bird_FlockingFlightState_run_Frame;
typedef char check_alllevels_bird_flockingflightstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_FlockingFlightState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 aimAboveDestination : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distbetweenobjectandpos;
    f32 angleToDestination;
    f32 playerDistance;
    REF destination;
    REF player;
    v3 destinationDirection;
    u8 unknown38[16];
    f32 y;
    u8 unknown4C[16];
} Alllevels_Bird_FlyToLandingSpotState_run_Frame;
typedef char check_alllevels_bird_flytolandingspotstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_FlyToLandingSpotState_run_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distbetweenobjectandpos;
} Alllevels_Bird_FlyToPositionState_run_Frame;
typedef char check_alllevels_bird_flytopositionstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_FlyToPositionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distancetoobject;
} Alllevels_Bird_WatchForPlayerState_run_Frame;
typedef char check_alllevels_bird_watchforplayerstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_WatchForPlayerState_run_Frame) == 0x18) ? 1 : -1];


typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 hitGround : 1;
            u8 : 7;
        };
    };
    u8 unknown1[27];
} Alllevels_Bird_ShotDownFallState_Variables;
typedef char check_alllevels_bird_shotdownfallstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_ShotDownFallState_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    f32 chance;
    u8 unknown4[24];
} Alllevels_Bird_CruiseFlightState_Variables;
typedef char check_alllevels_bird_cruiseflightstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_CruiseFlightState_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    f32 chance;
    u8 unknown4[24];
} Alllevels_Bird_DescendingApproachState_Variables;
typedef char check_alllevels_bird_descendingapproachstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_DescendingApproachState_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 destinationIsBox : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[4];
    f32 y;
    u8 unknownC[4];
    v3 facing;
} Alllevels_Bird_FlyToLandingSpotState_Variables;
typedef char check_alllevels_bird_flytolandingspotstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_FlyToLandingSpotState_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    s32 animationMode;
    u8 unknown4[24];
} Alllevels_Bird_DieAndLandState_Variables;
typedef char check_alllevels_bird_dieandlandstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_DieAndLandState_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    f32 animationProbability;
    f32 animationBias;
    u8 unknownC[16];
} Alllevels_Bird_LandedWatchState_Variables;
typedef char check_alllevels_bird_landedwatchstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_LandedWatchState_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    f32 animationProbability;
    u8 unknown8[20];
} Alllevels_Bird_StandingIdleState_Variables;
typedef char check_alllevels_bird_standingidlestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_StandingIdleState_Variables) == 0x1c) ? 1 : -1];

typedef struct {
    s32 hitLink;
    u8 unknown4[24];
} Alllevels_Bird_LandedState_Variables;
typedef char check_alllevels_bird_landedstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Bird_LandedState_Variables) == 0x1c) ? 1 : -1];

typedef union {
    Alllevels_Bird_ShotDownFallState_Variables shotDownFallState;
    Alllevels_Bird_CruiseFlightState_Variables cruiseFlightState;
    Alllevels_Bird_DescendingApproachState_Variables descendingApproachState;
    Alllevels_Bird_FlyToLandingSpotState_Variables flyToLandingSpotState;
    Alllevels_Bird_DieAndLandState_Variables dieAndLandState;
    Alllevels_Bird_LandedWatchState_Variables landedWatchState;
    Alllevels_Bird_StandingIdleState_Variables standingIdleState;
    Alllevels_Bird_LandedState_Variables landedState;
} Alllevels_Bird_StateVariables;

#endif
