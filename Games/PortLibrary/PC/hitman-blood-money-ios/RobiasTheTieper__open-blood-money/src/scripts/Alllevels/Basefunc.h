#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_BASEFUNC_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_BASEFUNC_H

#include "Alllevels/Perceptionconverter.h"

enum BasefuncStatusFlag {
    BASEFUNC_STATUS_PATH_REACHED = 0x1,
    BASEFUNC_STATUS_HAS_USEABLE = 0x2,
    BASEFUNC_STATUS_PATH_CANCELED = 0x4,
    BASEFUNC_STATUS_IS_ARMED = 0x80,
    BASEFUNC_STATUS_LINK_ANIM_ENDED = 0x100,
    BASEFUNC_STATUS_ANIMATION_FINISHED = 0x200,
    BASEFUNC_STATUS_FIRST_SCRIPT_ANIM_ENDED = 0x400,
    BASEFUNC_STATUS_SECOND_SCRIPT_ANIM_ENDED = 0x800,
    BASEFUNC_STATUS_IS_RAGDOLL_WAITING = 0x1000,
    BASEFUNC_STATUS_STRANGLED_IN_ELEVATOR = 0x2000
};

enum { ALLLEVELS_COPY_ACTOR_TO_REFERENCE_SLOT_OFFSET = 0xc8 };

#define ALLLEVELS_BASEFUNC_VARIABLES \
    ALLLEVELS_PERCEPTIONCONVERTER_VARIABLES \
    union { \
        u32 status; \
        struct { \
            u8 pathReached : 1; \
            u8 hasUseable : 1; \
            u8 pathCanceled : 1; \
            u8 bit3 : 1; \
            u8 bit4 : 1; \
            u8 bit5 : 1; \
            u8 bit6 : 1; \
            u8 isArmed : 1; \
            u8 linkAnimEnded : 1; \
            u8 animationFinished : 1; \
            u8 firstScriptAnimEnded : 1; \
            u8 secondScriptAnimEnded : 1; \
            u8 isRagdollWaiting : 1; \
            u8 strangledInElevator : 1; \
            u8 : 2; \
            s8 bodyPosition; \
            s8 infectionType; \
        }; \
    }; \
    s8 secondsUntilDizzy; \
    u8 unknownF1[3]; \
    s32 idleAnimation; \
    s32 playback; \
    s32 firstScriptAnim; \
    s32 secondScriptAnim; \
    s32 commandCount; \
    f32 delay; \
    f32 fallDeathHeight; \
    f32 ignoreDamageChance; \
    f32 lastPainTime; \
    f32 pathNotifyDist; \
    REF target2; \
    REF killer; \
    REF alertTarget; \
    REF disguise; \
    REF currentWaypoint; \
    ScriptState *infectionThread; \
    sptr pathEndState; \
    ZSC_EVENT event; \
    REF useableScript; \
    const FUNCTIONCONTROLLER *continueDrag; \
    eCharacterType characterType; \
    eScriptPathType pathtype; \
    anim damageAnimation; \
    u8 unknown152[2]; \
    v3 position; \
    v3 facing; \
    eDirection movedirection; \
    f32 unknown170; \
    s32 indx; \
    REF waypointList;

typedef struct {
    ALLLEVELS_BASEFUNC_VARIABLES
} Alllevels_Basefunc_Variables;
typedef char check_alllevels_basefunc_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_Variables) == 0x17c) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_APPLYDAMAGE_ARGUMENTS \
    s32 playbackMode; \
    s32 damage; \
    u32 damageType; \
    s32 reaction; \
    REF attacker; \
    REF weapon; \
    anim hitClip; \
    u8 unknown2E[2];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_APPLYDAMAGE_ARGUMENTS
    s32 reactionPlayed;
    s32 clipPlayed;
    f32 health;
    f32 hitTime;
    f32 painTime;
} Alllevels_Basefunc_ApplyDamage_Frame;
typedef char check_alllevels_basefunc_applydamage_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_ApplyDamage_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 delaySeconds;
} Alllevels_Basefunc_BeginInfectionCountdown_Frame;
typedef char check_alllevels_basefunc_begininfectioncountdown_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_BeginInfectionCountdown_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_COPYACTORTOREFERENCE_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u8 result : 1; \
            u8 : 7; \
            u8 quickTurn : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
        }; \
        struct { \
            u8 resultByte; \
            u8 quickTurnByte; \
            u8 frameFlagsPad2; \
            u8 frameFlagsPad3; \
        }; \
    }; \
    f32 duration; \
    REF target;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_COPYACTORTOREFERENCE_ARGUMENTS
} Alllevels_Basefunc_CopyActorToReference_Frame;
typedef char check_alllevels_basefunc_copyactortoreference_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_CopyActorToReference_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF waypoint;
} Alllevels_Basefunc_F52_Frame;
typedef char check_alllevels_basefunc_f52_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_F52_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoint;
} Alllevels_Basefunc_F54_Frame;
typedef char check_alllevels_basefunc_f54_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_F54_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoint;
} Alllevels_Basefunc_F55_Frame;
typedef char check_alllevels_basefunc_f55_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_F55_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_F56_ARGUMENTS \
    REF waypoint;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_F56_ARGUMENTS
} Alllevels_Basefunc_F56_Frame;
typedef char check_alllevels_basefunc_f56_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_F56_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 animation;
    REF attacker;
} Alllevels_Basefunc_F61_Frame;
typedef char check_alllevels_basefunc_f61_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_F61_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_F62_ARGUMENTS \
    REF attacker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_F62_ARGUMENTS
} Alllevels_Basefunc_F62_Frame;
typedef char check_alllevels_basefunc_f62_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_F62_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_F68_ARGUMENTS \
    s16 anim; \
    u8 unknown16[2];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_F68_ARGUMENTS
} Alllevels_Basefunc_F68_Frame;
typedef char check_alllevels_basefunc_f68_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_F68_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sCover result;
    f32 maxDistance;
    eDirection direction;
    v3 threatPosition;
    sCover fallback;
} Alllevels_Basefunc_FindBestCoverFromPosition_Frame;
typedef char check_alllevels_basefunc_findbestcoverfromposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_FindBestCoverFromPosition_Frame) == 0x70) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Basefunc_GetStatusBit10_Frame;
typedef char check_alllevels_basefunc_getstatusbit10_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_GetStatusBit10_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Basefunc_GetStatusBit8_Frame;
typedef char check_alllevels_basefunc_getstatusbit8_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_GetStatusBit8_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 moveSucceeded;
        struct {
            u8 succeeded : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveState;
    f32 speed;
    s32 location;
    s32 moveSetID;
    s32 moveResult;
} Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame;
typedef char check_alllevels_basefunc_movetolocationwaitingforelevator_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_MoveToLocationWaitingForElevator_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 moveSucceeded;
    u8 unknown15[3];
    s32 moveState;
    f32 speed;
    eMoveSet moveSet;
    v3 vector;
    s32 moveResult;
} Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame;
typedef char check_alllevels_basefunc_movetopositionwaitingforelevator_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_MoveToPositionWaitingForElevator_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame;
typedef char check_alllevels_basefunc_playanimationrangeandwait_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayAnimationRangeAndWait_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF playbackMode;
    anim clip;
    u8 unknown1A[2];
} Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame;
typedef char check_alllevels_basefunc_playanimationsegmentandwait_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 ragdollDelay;
    u16 clip;
    u8 unknown1E[2];
} Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll_Frame;
typedef char check_alllevels_basefunc_playanimationsegmentwithragdoll_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayAnimationSegmentWithRagdoll_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} Alllevels_Basefunc_PlayIdleAnimationRange_Frame;
typedef char check_alllevels_basefunc_playidleanimationrange_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayIdleAnimationRange_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    anim clip;
    u8 unknown1A[2];
} Alllevels_Basefunc_PlayIdleAnimationSegment_Frame;
typedef char check_alllevels_basefunc_playidleanimationsegment_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayIdleAnimationSegment_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 end;
    f32 blendTime;
    f32 speed;
    f32 start;
    u16 clip;
    u8 unknown2A[2];
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame;
typedef char check_alllevels_basefunc_playidleinterpolatedanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayIdleInterpolatedAnimation_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speed;
    f32 blendTime;
    anim clip;
    u8 unknown1E[2];
    REF alignTo;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame;
typedef char check_alllevels_basefunc_playidleinterpolatedanimationatobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayIdleInterpolatedAnimationAtObject_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 endFrame;
    f32 blendFrames;
    f32 speed;
    f32 start;
    REF anchor;
    anim clip;
    u8 unknown2E[2];
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    u32 anchorObject;
    v3 position;
} Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame;
typedef char check_alllevels_basefunc_playinterpolatedanimationatobjectandwait_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWait_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 landing;
    anim clip;
    u8 unknown1E[2];
    uptr spot;
    s32 directionX;
    s32 directionY;
    s32 directionZ;
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame;
typedef char check_alllevels_basefunc_playinterpolatedanimationatobjectandwaitforend_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAtObjectAndWaitForEnd_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    s32 damageSource;
    u8 unknown1C[4];
    u16 clip;
    u8 unknown22[2];
    s32 played;
} Alllevels_Basefunc_PlayPainFacialExpression_Frame;
typedef char check_alllevels_basefunc_playpainfacialexpression_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayPainFacialExpression_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 mirror : 1;
            u8 : 7;
            u8 : 8;
            anim clip;
        };
    };
} Alllevels_Basefunc_PlayScriptUbAnimation_Frame;
typedef char check_alllevels_basefunc_playscriptubanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayScriptUbAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 mirror;
        u8 animationFlags;
        struct {
            u8 rightHand : 1;
            u8 : 7;
            u8 : 8;
            anim clip;
        };
    };
} Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame;
typedef char check_alllevels_basefunc_playscriptubanimationandwait_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayScriptUbAnimationAndWait_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 mirror : 1;
            u8 : 7;
            u8 : 8;
            anim clip;
        };
    };
} Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame;
typedef char check_alllevels_basefunc_playscriptubanimationlooped_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayScriptUbAnimationLooped_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_RUNTOLOCATION_ARGUMENTS \
    union { \
        u32 resultWord; \
        struct { \
            u8 result : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF target;

#define ALLLEVELS_BASEFUNC_RUNTOLOCATION_LOCALS \
    u8 moveSucceeded; \
    u8 unknown1D[2];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_RUNTOLOCATION_ARGUMENTS
    ALLLEVELS_BASEFUNC_RUNTOLOCATION_LOCALS
    u8 unknown1F;
} Alllevels_Basefunc_RunToLocation_Frame;
typedef char check_alllevels_basefunc_runtolocation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_RunToLocation_Frame) == 0x20) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_RUNTOPOSITION_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u8 result : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    v3 destination;

#define ALLLEVELS_BASEFUNC_RUNTOPOSITION_LOCALS \
    union { \
        u8 moveSucceeded; \
        struct { \
            u8 flag24_0 : 1; \
            u8 : 7; \
        }; \
    }; \
    u8 moveSucceededPad; \
    u8 unknown26;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_RUNTOPOSITION_ARGUMENTS
    ALLLEVELS_BASEFUNC_RUNTOPOSITION_LOCALS
    u8 unknown27;
} Alllevels_Basefunc_RunToPosition_Frame;
typedef char check_alllevels_basefunc_runtoposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_RunToPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF actor;
} Alllevels_Basefunc_SetAlertTarget_Frame;
typedef char check_alllevels_basefunc_setalerttarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_SetAlertTarget_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoints;
    u32 controller;
} Alllevels_Basefunc_SetPathFollowerWaypointList_Frame;
typedef char check_alllevels_basefunc_setpathfollowerwaypointlist_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_SetPathFollowerWaypointList_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 animationLocked;
    u8 unknown15;
    u16 ubAnimvhIndex;
} Alllevels_Basefunc_SetScriptUbAnimationAndLock_Frame;
typedef char check_alllevels_basefunc_setscriptubanimationandlock_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_SetScriptUbAnimationAndLock_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        s32 playbackMode;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    anim clip;
    u8 unknown1A[2];
} Alllevels_Basefunc_StartAnimationSegment_Frame;
typedef char check_alllevels_basefunc_startanimationsegment_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_StartAnimationSegment_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 priority;
    f32 duration;
    REF lookAt;
    REF subject;
    eEventCameraType type;
} Alllevels_Basefunc_StartEventCamera_Frame;
typedef char check_alllevels_basefunc_starteventcamera_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_StartEventCamera_Frame) == 0x28) ? 1 : -1];

typedef struct {
    u8 beforeTarget[SC_MEMBER_OFFSET(Alllevels_Basefunc_StartEventCamera_Frame, lookAt)];
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)target;
} Alllevels_Basefunc_StartEventCamera_TargetWord;

typedef struct {
    LocalVarEntry header;
    s32 animation;
    s32 priority;
    f32 duration;
    REF subject;
    u8 unknown24[4];
} Alllevels_Basefunc_StartEventCameraWithAnimation_Frame;
typedef char check_alllevels_basefunc_starteventcamerawithanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_StartEventCameraWithAnimation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 priority;
    f32 duration;
    REF lookAt;
    REF subject;
    eEventCameraPosition position;
} Alllevels_Basefunc_StartEventCameraWithPosition_Frame;
typedef char check_alllevels_basefunc_starteventcamerawithposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_StartEventCameraWithPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 secondsUntilDizzy;
} Alllevels_Basefunc_StartInfectionCountdown_Frame;
typedef char check_alllevels_basefunc_startinfectioncountdown_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_StartInfectionCountdown_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 played;
    s32 playbackMode;
    u16 clip;
    u8 unknown1E[2];
} Alllevels_Basefunc_TryPlayAnimationSegment_Frame;
typedef char check_alllevels_basefunc_tryplayanimationsegment_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_TryPlayAnimationSegment_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 played;
    s32 playbackMode;
    u16 clip;
    u8 unknown1E[2];
} Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame;
typedef char check_alllevels_basefunc_tryplayanimationsegmentandwait_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_TryPlayAnimationSegmentAndWait_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 played;
    s32 playbackMode;
    u16 clip;
    u8 unknown1E[2];
} Alllevels_Basefunc_TryPlayAnimationSegmentPf_Frame;
typedef char check_alllevels_basefunc_tryplayanimationsegmentpf_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_TryPlayAnimationSegmentPf_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 played;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    u16 clip;
    u8 unknown2A[2];
} Alllevels_Basefunc_TryPlayIdleAnimationRange_Frame;
typedef char check_alllevels_basefunc_tryplayidleanimationrange_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_TryPlayIdleAnimationRange_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 played;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    u16 clip;
    u8 unknown2A[2];
} Alllevels_Basefunc_TryPlayIdleAnimationRangePf_Frame;
typedef char check_alllevels_basefunc_tryplayidleanimationrangepf_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_TryPlayIdleAnimationRangePf_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 played;
    s32 playbackMode;
    anim clip;
    u8 unknown1E[2];
} Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame;
typedef char check_alllevels_basefunc_tryplayidleanimationsegment_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_TryPlayIdleAnimationSegment_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 played;
    s32 playbackMode;
    u16 clip;
    u8 unknown1E[2];
} Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_Frame;
typedef char check_alllevels_basefunc_tryplayidleanimationsegmentpf_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_TryPlayIdleAnimationSegmentPf_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 walkThreshold;
    v3 targetPos;
    s32 result2;
    s32 result3;
} Alllevels_Basefunc_WalkIfNearElseRunToPosition_Frame;
typedef char check_alllevels_basefunc_walkifnearelseruntoposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkIfNearElseRunToPosition_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 nearDistance;
    v3 destination;
    u8 outcomes;
    u8 unknown29[2];
    u8 unknown2B;
} Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame;
typedef char check_alllevels_basefunc_walkorruntopositionbydistance_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkOrRunToPositionByDistance_Frame) == 0x2c) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_WALKTOLOCATION_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u8 result : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF target;

#define ALLLEVELS_BASEFUNC_WALKTOLOCATION_LOCALS \
    u8 moveSucceeded; \
    u8 unknown1D[2];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_WALKTOLOCATION_ARGUMENTS
    ALLLEVELS_BASEFUNC_WALKTOLOCATION_LOCALS
    u8 unknown1F;
} Alllevels_Basefunc_WalkToLocation_Frame;
typedef char check_alllevels_basefunc_walktolocation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkToLocation_Frame) == 0x20) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_WALKTOPOSITION_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u8 ok : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    v3 destination;

#define ALLLEVELS_BASEFUNC_WALKTOPOSITION_LOCALS \
    u8 moveSucceeded; \
    u8 unknown25[2];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_WALKTOPOSITION_ARGUMENTS
    ALLLEVELS_BASEFUNC_WALKTOPOSITION_LOCALS
    u8 unknown27;
} Alllevels_Basefunc_WalkToPosition_Frame;
typedef char check_alllevels_basefunc_walktoposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkToPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 moanDelay;
    u8 unknown18[4];
    REF guard;
} Alllevels_Basefunc_UnconsciousState_run_Frame;
typedef char check_alllevels_basefunc_unconsciousstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_UnconsciousState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim ambientClip;
    anim panicClip;
} Alllevels_Basefunc_DragAmbientState_run_Frame;
typedef char check_alllevels_basefunc_dragambientstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_DragAmbientState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 moveRunRes : 1;
            u8 moveWalkRes : 1;
            u8 checkWpRes : 1;
            u8 alienRes : 1;
            u8 foundValidWp : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 notifyDist;
    REF alienTarget;
    REF moveTarget;
} Alllevels_Basefunc_FollowPathState_run_Frame;
typedef char check_alllevels_basefunc_followpathstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_FollowPathState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sCover result;
    f32 maxDistance;
    REF threat;
    eDirection direction;
    sCover fallback;
} Alllevels_Basefunc_FindBestCover_Frame;
typedef char check_alllevels_basefunc_findbestcover_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_FindBestCover_Frame) == 0x68) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 isInFront;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF target;
} Alllevels_Basefunc_IsObjectInFront_Frame;
typedef char check_alllevels_basefunc_isobjectinfront_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_IsObjectInFront_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoint;
} Alllevels_Basefunc_ArriveAtWaypoint_Frame;
typedef char check_alllevels_basefunc_arriveatwaypoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_ArriveAtWaypoint_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF waypoint;
} Alllevels_Basefunc_CheckWaypointUsable_Frame;
typedef char check_alllevels_basefunc_checkwaypointusable_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_CheckWaypointUsable_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    union {
        u32 callFlags;
        struct {
            u8 option : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF object;
    const FUNCTIONCONTROLLER *callback;
    union {
        u32 optionFlags;
        struct {
            u8 flag24_0 : 1;
            u8 flag24_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF objectScript;
    s32 useResult;
    s32 outcome;
} Alllevels_Basefunc_F22_Frame;
typedef char check_alllevels_basefunc_f22_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_F22_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 angleTol;
    f32 stopDistance;
    REF target;
    const FUNCTIONCONTROLLER *followUp;
    u8 arrivals;
    u8 unknown29[3];
    f32 absoluteStopDistance;
    f32 targetDistance;
    f32 repathDistance;
    v3 targetPosition;
    s32 failureResult;
    v3 previousPosition;
} Alllevels_Basefunc_FollowObjectRunning_Frame;
typedef char check_alllevels_basefunc_followobjectrunning_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_FollowObjectRunning_Frame) == 0x54) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 stopDistance;
    REF target;
    const FUNCTIONCONTROLLER *followUp;
    u8 arrivals;
    u8 unknown25[3];
    f32 absoluteStopDistance;
    v3 targetPosition;
    s32 failureResult;
    v3 previousPosition;
} Alllevels_Basefunc_FollowObjectWalking_Frame;
typedef char check_alllevels_basefunc_followobjectwalking_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_FollowObjectWalking_Frame) == 0x48) ? 1 : -1];

typedef struct {
    u8 beforeTarget[SC_MEMBER_OFFSET(Alllevels_Basefunc_FollowObjectWalking_Frame, target)];
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)target;
} Alllevels_Basefunc_FollowObjectWalking_TargetWord;

typedef struct {
    LocalVarEntry header;
    REF waypoint;
} Alllevels_Basefunc_PerformWaypointAction_Frame;
typedef char check_alllevels_basefunc_performwaypointaction_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PerformWaypointAction_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 hand;
    s32 pickUpMode;
    s32 blendFrames;
    REF target;
    const FUNCTIONCONTROLLER *whileHeld;
    anim clip;
    u8 unknown2A[2];
    union {
        u32 extraFlags;
        struct {
            u8 blendOut : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 clipFrames;
    f32 blendOutStart;
    f32 startTime;
    f32 weight;
} Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame;
typedef char check_alllevels_basefunc_playanimationwithhandtarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayAnimationWithHandTarget_Frame) == 0x40) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_PLAYHITREACTION_ARGUMENTS \
    REF attacker;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_PLAYHITREACTION_ARGUMENTS
} Alllevels_Basefunc_PlayHitReaction_Frame;
typedef char check_alllevels_basefunc_playhitreaction_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayHitReaction_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 flags;
    f32 blendIn;
    f32 blendOut;
    f32 blendInFrames;
    f32 start;
    const FUNCTIONCONTROLLER *followUp;
    anim clip;
    u8 unknown2E[2];
    v3 dir;
    v3 pos;
} Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame;
typedef char check_alllevels_basefunc_playinterpolatedanimationandwait_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_PlayInterpolatedAnimationAndWait_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim result;
    u8 unknown16[2];
    const char *name;
    anim currentClip;
    u8 unknown1E[2];
} Alllevels_Basefunc_ResolveAnimationId_Frame;
typedef char check_alllevels_basefunc_resolveanimationid_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_ResolveAnimationId_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 x;
    f32 y;
    f32 z;
    REF relativeTo;
    const FUNCTIONCONTROLLER *followUp;
    s32 moveResult;
    REF referenceObject;
    u8 unknown34[12];
} Alllevels_Basefunc_RunToObjectRelativePosition_Frame;
typedef char check_alllevels_basefunc_runtoobjectrelativeposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_RunToObjectRelativePosition_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 x;
    f32 y;
    f32 z;
    REF target;
    const FUNCTIONCONTROLLER *followUp;
    u8 arrivals;
    u8 unknown2D[3];
    f32 arrivalDistance;
    f32 offsetLength;
    u8 unknown38[12];
    s32 failureResult;
    REF savedTarget;
    v3 destination;
    u8 unknown58[12];
    f32 x2;
    f32 y2;
    f32 z2;
} Alllevels_Basefunc_RunToOffsetFromObject_Frame;
typedef char check_alllevels_basefunc_runtooffsetfromobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_RunToOffsetFromObject_Frame) == 0x70) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    const FUNCTIONCONTROLLER *followUp;
    v3 facing;
    v3 destination;
    s32 moveResult;
    s32 savedResult;
} Alllevels_Basefunc_RunToPositionAndFace_Frame;
typedef char check_alllevels_basefunc_runtopositionandface_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_RunToPositionAndFace_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    const FUNCTIONCONTROLLER *followUp;
    v3 targetPos;
    u8 outcomes;
    u8 unknown29[3];
    s32 continuationResult;
    s32 failureResult;
} Alllevels_Basefunc_RunToPositionWithFollowUp_Frame;
typedef char check_alllevels_basefunc_runtopositionwithfollowup_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame) == 0x34) ? 1 : -1];

typedef struct {
    u8 beforeTargetPos[SC_MEMBER_OFFSET(Alllevels_Basefunc_RunToPositionWithFollowUp_Frame, targetPos)];
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)targetPosX;
} Alllevels_Basefunc_RunToPositionWithFollowUp_TargetWord;

typedef struct {
    LocalVarEntry header;
    eDirection result;
    union {
        s32 seatIndex;
        struct {
            u8 runFollowUp : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    uptr target;
    const FUNCTIONCONTROLLER *followUp;
    u8 unknown24[4];
    s32 continuationResult;
    s32 failureResult;
    s32 savedResult;
} Alllevels_Basefunc_RunToWaypoint_Frame;
typedef char check_alllevels_basefunc_runtowaypoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_RunToWaypoint_Frame) == 0x34) ? 1 : -1];

typedef struct {
    u8 beforeTarget[SC_MEMBER_OFFSET(Alllevels_Basefunc_RunToWaypoint_Frame, target)];
    SC_POINTER_SLOT(const STATECONTROLLER *)target;
} Alllevels_Basefunc_RunToWaypoint_TargetWord;

typedef struct {
    LocalVarEntry header;
    s32 animation;
    REF attacker;
} Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_Frame;
typedef char check_alllevels_basefunc_senddamageperceptionafteranimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_SendDamagePerceptionAfterAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptState *result;
    f32 delay;
    REF target;
    ZSC_EVENT event;
    ScriptState *unknown28;
} Alllevels_Basefunc_SendDelayedMessageInFork_Frame;
typedef char check_alllevels_basefunc_senddelayedmessageinfork_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_SendDelayedMessageInFork_Frame) == 0x2c) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_STARTHURTREACTION_ARGUMENTS \
    s16 anim; \
    u8 unknown16[2];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_STARTHURTREACTION_ARGUMENTS
} Alllevels_Basefunc_StartHurtReaction_Frame;
typedef char check_alllevels_basefunc_starthurtreaction_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_StartHurtReaction_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_BASEFUNC_USEATWAYPOINT_ARGUMENTS \
    REF waypoint;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_USEATWAYPOINT_ARGUMENTS
} Alllevels_Basefunc_UseAtWaypoint_Frame;
typedef char check_alllevels_basefunc_useatwaypoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_UseAtWaypoint_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoint;
    union {
        u8 callResult;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 callResultPad[3];
    u32 alienScript;
} Alllevels_Basefunc_UseWaypointObject_Frame;
typedef char check_alllevels_basefunc_usewaypointobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_UseWaypointObject_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const FUNCTIONCONTROLLER *followUp;
} Alllevels_Basefunc_WaitForAnimationToEnd_Frame;
typedef char check_alllevels_basefunc_waitforanimationtoend_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WaitForAnimationToEnd_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 x;
    f32 y;
    f32 z;
    REF relativeTo;
    const FUNCTIONCONTROLLER *followUp;
    u8 outcomes;
    u8 unknown2D[3];
    s32 followUpResult;
    s32 failureResult;
    REF referenceObject;
    v3 destination;
} Alllevels_Basefunc_WalkToObjectRelativePosition_Frame;
typedef char check_alllevels_basefunc_walktoobjectrelativeposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkToObjectRelativePosition_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    f32 x;
    f32 y;
    f32 z;
    uptr target;
    const FUNCTIONCONTROLLER *followUp;
    u8 arrivals;
    u8 unknown2D[3];
    f32 arrivalDistance;
    f32 offsetLength;
    u8 unknown38[12];
    s32 outcome;
    REF savedTarget;
    v3 destination;
    u8 unknown58[12];
    f32 x2;
    f32 y2;
    f32 z2;
} Alllevels_Basefunc_WalkToOffsetFromObject_Frame;
typedef char check_alllevels_basefunc_walktooffsetfromobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkToOffsetFromObject_Frame) == 0x70) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    const FUNCTIONCONTROLLER *followUp;
    v3 facing;
    v3 destination;
    s32 moveResult;
    s32 savedResult;
} Alllevels_Basefunc_WalkToPositionAndFace_Frame;
typedef char check_alllevels_basefunc_walktopositionandface_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkToPositionAndFace_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    const FUNCTIONCONTROLLER *followUp;
    v3 destination;
    u8 outcomes;
    u8 unknown29[3];
    s32 continuationResult;
    s32 failureResult;
} Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame;
typedef char check_alllevels_basefunc_walktopositionwithfollowup_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkToPositionWithFollowUp_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        s32 result;
        struct {
            u8 done : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    union {
        REF user;
        struct {
            u8 runFollowUp : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    uptr target;
    const FUNCTIONCONTROLLER *followUp;
    u8 unknown24[4];
    s32 continuationResult;
    s32 failureResult;
    s32 savedResult;
} Alllevels_Basefunc_WalkToWaypoint_Frame;
typedef char check_alllevels_basefunc_walktowaypoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkToWaypoint_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    union {
        u32 callFlags;
        struct {
            u8 faceWaypoint : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    uptr waypoint;
    const FUNCTIONCONTROLLER *followUp;
    s32 moveResult;
    s32 savedResult;
} Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame;
typedef char check_alllevels_basefunc_walktowaypointanduseobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WalkToWaypointAndUseObject_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const FUNCTIONCONTROLLER *followUp;
} Alllevels_Basefunc_WaitForIdleAnimation_Frame;
typedef char check_alllevels_basefunc_waitforidleanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WaitForIdleAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoints;
    const STATECONTROLLER *nextState;
    u32 controller;
} Alllevels_Basefunc_FollowWaypointListOnce_Frame;
typedef char check_alllevels_basefunc_followwaypointlistonce_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_FollowWaypointListOnce_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 returnStatus;
    f32 runDistance;
    f32 x;
    f32 y;
    f32 z;
    REF targetArg;
    const FUNCTIONCONTROLLER *tickCallback;
    union {
        u32 extraFlags;
        struct {
            u8 initialRunOk : 1;
            u8 initialWalkOk : 1;
            u8 stepRunOk : 1;
            u8 stepWalkOk : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 stopRadius;
    f32 offsetLength;
    u8 unknown3C[12];
    s32 finishCode;
    REF targetObj;
    v3 goalPos;
    u8 unknown5C[12];
    f32 x2;
    f32 y2;
    f32 z2;
} Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame;
typedef char check_alllevels_basefunc_movetooffsetfromobjectbydistance_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_MoveToOffsetFromObjectByDistance_Frame) == 0x74) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    const FUNCTIONCONTROLLER *followUp;
} Alllevels_Basefunc_WaitForMovementToFinish_Frame;
typedef char check_alllevels_basefunc_waitformovementtofinish_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WaitForMovementToFinish_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    union {
        s32 stateFlags;
        struct {
            u8 : 1;
            u8 fellInWater : 1;
            u8 fallLanded : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 fallDamage;
    f32 fallHeight;
    v3 landPosition;
    v3 startPosition;
} Alllevels_Basefunc_FallingState_Variables;
typedef char check_alllevels_basefunc_fallingstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_FallingState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    union {
        u32 flags;
        struct {
            u8 flag0_0 : 1;
            u8 fellInWater : 1;
            u8 fallLanded : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 damageTaken;
    u8 unknown8[28];
} Alllevels_Basefunc_WaitForPushEndState_Variables;
typedef char check_alllevels_basefunc_waitforpushendstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_WaitForPushEndState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    union {
        u32 flags;
        struct {
            u8 usewalk : 1;
            u8 playanimswhilewalking : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF pathFollower;
    u8 unknown8[28];
} Alllevels_Basefunc_FollowPathState_Variables;
typedef char check_alllevels_basefunc_followpathstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_FollowPathState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    f32 delay;
    REF target;
    ZSC_EVENT event;
    u8 unknown10[20];
} Alllevels_Basefunc_DelayedCommandState_Variables;
typedef char check_alllevels_basefunc_delayedcommandstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_DelayedCommandState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    s32 cameraId;
    u8 unknown4[32];
} Alllevels_Basefunc_EventCameraState_Variables;
typedef char check_alllevels_basefunc_eventcamerastate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_EventCameraState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    union {
        u32 flags;
        struct {
            u8 isRevived : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF revivingActor;
    u8 unknown8[28];
} Alllevels_Basefunc_UnconsciousState_Variables;
typedef char check_alllevels_basefunc_unconsciousstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Basefunc_UnconsciousState_Variables) == 0x24) ? 1 : -1];

typedef union {
    Alllevels_Basefunc_FallingState_Variables fallingState;
    Alllevels_Basefunc_WaitForPushEndState_Variables waitForPushEndState;
    Alllevels_Basefunc_FollowPathState_Variables followPathState;
    Alllevels_Basefunc_DelayedCommandState_Variables delayedCommandState;
    Alllevels_Basefunc_EventCameraState_Variables eventCameraState;
    Alllevels_Basefunc_UnconsciousState_Variables unconsciousState;
} Alllevels_Basefunc_StateVariables;

#endif
