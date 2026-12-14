#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_POODLE_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_POODLE_H

#include "Alllevels/Basefunc.h"

typedef enum {
    Alllevels_Poodle_Posture_Default = 0
} Alllevels_Poodle_Posture;

#define ALLLEVELS_POODLE_VARIABLES \
    ALLLEVELS_BASEFUNC_VARIABLES \
    union { \
        u32 poodleFlags; \
        struct { \
            u8 quiet : 1; \
            u8 flag17C_1 : 1; \
            u8 pickupRequested : 1; \
            u8 flag17C_3 : 1; \
            u8 hasOwner : 1; \
            u8 ateItem : 1; \
            u8 flag17C_6 : 1; \
            u8 : 1; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 leashRange; \
    s32 poopPointIndex; \
    f32 time; \
    REF food; \
    REF poopObject; \
    u16 dieAnim; \
    anim eatAnimation; \
    s16 followForwardAnimation; \
    anim barkAnim; \
    s16 waitLieAnim; \
    anim sitAnimA; \
    anim sitAnimB; \
    s16 carriedAnim; \
    s16 pickUpDogAnim; \
    anim standAnim; \
    s16 putDownDogAnim; \
    s16 runAnim; \
    s16 scaredAnim; \
    anim idleAnimAE; \
    u16 shitAnim; \
    anim sitClip; \
    anim idleAnimB4; \
    u16 uBBarkAnim; \
    anim lieAnimB8; \
    anim pissAnim; \
    anim loopAnimBC; \
    anim turnL135; \
    anim left180Anim; \
    anim turnL180Run; \
    anim turnL45; \
    anim turnL90; \
    anim turnL90Run; \
    anim turnR135; \
    anim turnR180Run; \
    anim turnR45; \
    anim turnR90; \
    anim turnR90Run; \
    Alllevels_Poodle_Posture posture; \
    REF owner; \
    u32 poopPoints;

typedef struct {
    ALLLEVELS_POODLE_VARIABLES
} Alllevels_Poodle_Variables;
typedef char check_alllevels_poodle_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_Variables) == 0x1e0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 forceRun;
    u8 unknown15[3];
    s32 b;
    s32 owner;
    s32 runResult;
    s32 walkResult;
    u32 ownerObject;
    v3 vector;
} Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame;
typedef char check_alllevels_poodle_chooserandompositionnearowner_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_ChooseRandomPositionNearOwner_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_CLASSIFYPERCEPTIONLEVEL_ARGUMENTS
    f32 maxRange;
    eInterestlevel evalResult;
    eInterestlevel level;
} Alllevels_Poodle_ClassifyPerceptionLevel_Frame;
typedef char check_alllevels_poodle_classifyperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_ClassifyPerceptionLevel_Frame) == 0x54) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 enable : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} Alllevels_Poodle_F73_Frame;
typedef char check_alllevels_poodle_f73_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_F73_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF owner;
} Alllevels_Poodle_GetOwner_Frame;
typedef char check_alllevels_poodle_getowner_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_GetOwner_Frame) == 0x18) ? 1 : -1];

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
} Alllevels_Poodle_IsHitmanHoldingFood_Frame;
typedef char check_alllevels_poodle_ishitmanholdingfood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_IsHitmanHoldingFood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 ref;
    u32 poopPoint;
} Alllevels_Poodle_PerformPoopingSequence_Frame;
typedef char check_alllevels_poodle_performpoopingsequence_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_PerformPoopingSequence_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 playSound : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 sound;
} Alllevels_Poodle_PlayBark_Frame;
typedef char check_alllevels_poodle_playbark_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_PlayBark_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 playedAnim : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 count;
    f32 roll;
} Alllevels_Poodle_PlayIdleBehavior_Frame;
typedef char check_alllevels_poodle_playidlebehavior_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_PlayIdleBehavior_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Poodle_PlaySitOrLieAnimation_Frame;
typedef char check_alllevels_poodle_playsitorlieanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_PlaySitOrLieAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 runFlag : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 inputAngle;
    f32 angle;
} Alllevels_Poodle_PlayTurnAnimation_Frame;
typedef char check_alllevels_poodle_playturnanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_PlayTurnAnimation_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF owner;
} Alllevels_Poodle_SetOwner_Frame;
typedef char check_alllevels_poodle_setowner_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_SetOwner_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 playSound : 1;
            u8 : 7;
            u8 runFlag : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 playSoundByte;
            u8 runFlagByte;
            u8 frameFlagsPad2;
            u8 frameFlagsPad3;
        };
    };
    REF target;
    f32 angletoobject;
} Alllevels_Poodle_TurnTowardsObject_Frame;
typedef char check_alllevels_poodle_turntowardsobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_TurnTowardsObject_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 checkRes : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 turnRes;
    s32 count;
} Alllevels_Poodle_BegForFoodState_run_Frame;
typedef char check_alllevels_poodle_begforfoodstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_BegForFoodState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 catchUpResult;
    s32 approachResult;
    s32 animationsLeft;
} Alllevels_Poodle_FollowOwnerState_run_Frame;
typedef char check_alllevels_poodle_followownerstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_FollowOwnerState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
    u8 unknown18[4];
} Alllevels_Poodle_RelieveSelfState_run_Frame;
typedef char check_alllevels_poodle_relieveselfstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_RelieveSelfState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 checkRes : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 barkCount;
    u8 unknown1C[4];
} Alllevels_Poodle_AlertBarkState_run_Frame;
typedef char check_alllevels_poodle_alertbarkstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_AlertBarkState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 targetInFront : 1;
            u8 targetHoldingFood : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveResult;
    f32 distanceMeters;
} Alllevels_Poodle_InvestigateHitmanState_run_Frame;
typedef char check_alllevels_poodle_investigatehitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_InvestigateHitmanState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 canReach : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
    f32 endTime;
} Alllevels_Poodle_ChaseTargetState_run_Frame;
typedef char check_alllevels_poodle_chasetargetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_ChaseTargetState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 bitesLeft;
    REF food;
    s32 approachResult;
} Alllevels_Poodle_EatItemState_run_Frame;
typedef char check_alllevels_poodle_eatitemstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_EatItemState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 endTime;
    f32 roll;
    u8 unknown1C[8];
} Alllevels_Poodle_InspectItemState_run_Frame;
typedef char check_alllevels_poodle_inspectitemstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_InspectItemState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 remainingPolls;
} Alllevels_Poodle_AskToBePickedUpState_run_Frame;
typedef char check_alllevels_poodle_asktobepickedupstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_AskToBePickedUpState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} Alllevels_Poodle_CarriedByOwnerState_run_Frame;
typedef char check_alllevels_poodle_carriedbyownerstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_CarriedByOwnerState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
    u32 owner;
    v3 positionBehindOwner;
    s32 targetPosX;
    s32 targetPosY;
    s32 targetPosZ;
} Alllevels_Poodle_FollowOwnerThroughDoorState_run_Frame;
typedef char check_alllevels_poodle_followownerthroughdoorstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_FollowOwnerThroughDoorState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *currentState;
    eNeed maxNeed;
} Alllevels_Poodle_ChangeStateByMaxNeed_Frame;
typedef char check_alllevels_poodle_changestatebymaxneed_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_ChangeStateByMaxNeed_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 doorBlocked : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[32];
} Alllevels_Poodle_EatItemState_Variables;
typedef char check_alllevels_poodle_eatitemstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_EatItemState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    union {
        u32 flags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 time;
    u8 unknown8[28];
} Alllevels_Poodle_ChaseTargetState_Variables;
typedef char check_alllevels_poodle_chasetargetstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_ChaseTargetState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    REF carrier;
    union {
        s32 carryFlags;
        struct {
            u8 isCarried : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown8[28];
} Alllevels_Poodle_CarriedByOwnerState_Variables;
typedef char check_alllevels_poodle_carriedbyownerstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_CarriedByOwnerState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    REF pickupPose;
    u8 unknown4[32];
} Alllevels_Poodle_AskToBePickedUpState_Variables;
typedef char check_alllevels_poodle_asktobepickedupstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_AskToBePickedUpState_Variables) == 0x24) ? 1 : -1];

typedef struct {
    union {
        u32 flags;
        struct {
            u8 reactWithSound : 1;
            u8 stayBack : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 reactions;
    u8 unknown8[28];
} Alllevels_Poodle_InvestigateHitmanState_Variables;
typedef char check_alllevels_poodle_investigatehitmanstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Poodle_InvestigateHitmanState_Variables) == 0x24) ? 1 : -1];

typedef union {
    Alllevels_Poodle_EatItemState_Variables eatItemState;
    Alllevels_Poodle_ChaseTargetState_Variables chaseTargetState;
    Alllevels_Poodle_CarriedByOwnerState_Variables carriedByOwnerState;
    Alllevels_Poodle_AskToBePickedUpState_Variables askToBePickedUpState;
    Alllevels_Poodle_InvestigateHitmanState_Variables investigateHitmanState;
    Alllevels_Basefunc_StateVariables inherited;
} Alllevels_Poodle_StateVariables;

#endif
