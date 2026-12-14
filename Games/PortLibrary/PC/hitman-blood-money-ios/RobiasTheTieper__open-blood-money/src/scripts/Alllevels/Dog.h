#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_DOG_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_DOG_H

#include "Alllevels/Basefunc.h"

typedef enum {
    Alllevels_Dog_LieStage_None = 0
} Alllevels_Dog_LieStage;

#define ALLLEVELS_DOG_VARIABLES \
    ALLLEVELS_BASEFUNC_VARIABLES \
    union { \
        u32 dogFlags; \
        struct { \
            u8 quiet : 1; \
            u8 flag17C_1 : 1; \
            u8 hasPathFollower : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 nextPathWalk; \
    REF preferredArea; \
    REF doorRef; \
    REF food; \
    REF sleepPoint; \
    s32 areaObject; \
    anim biteAnim; \
    anim barkClip; \
    anim alternateBarkClip; \
    s16 biteAnim2; \
    u16 dieAnim; \
    anim eatAnim; \
    u16 howlAnim; \
    s16 lieAmbientAnim; \
    s16 lieDoNothingAnim; \
    u16 lieToSitAnim; \
    s16 lieToSleep; \
    anim waitClip; \
    s16 runAnim; \
    s16 shitAnim; \
    s16 sitAmbientAnim; \
    s16 sitDoNothingAnim; \
    anim sitToLieClip; \
    u16 sitToStandAnim; \
    s16 sleep; \
    s16 standAnim; \
    s16 standDoNothingAnim; \
    u16 standToSitAnim; \
    anim barkAnim; \
    anim pissClip; \
    Alllevels_Dog_LieStage lieStage;

typedef struct {
    ALLLEVELS_DOG_VARIABLES
} Alllevels_Dog_Variables;
typedef char check_alllevels_dog_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_Variables) == 0x1cc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF follower;
} Alllevels_Dog_ChooseDefaultStates_Frame;
typedef char check_alllevels_dog_choosedefaultstates_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ChooseDefaultStates_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_CLASSIFYPERCEPTIONLEVEL_ARGUMENTS
    union {
        u32 classifyFlags;
        struct {
            u8 disguiseRes : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 maxRange;
    eInterestlevel evalResult;
    eInterestlevel level;
} Alllevels_Dog_ClassifyPerceptionLevel_Frame;
typedef char check_alllevels_dog_classifyperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ClassifyPerceptionLevel_Frame) == 0x58) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 closestposdirinbox;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF actor;
} Alllevels_Dog_GetClosestPositionInPreferredArea_Frame;
typedef char check_alllevels_dog_getclosestpositioninpreferredarea_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_GetClosestPositionInPreferredArea_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF follower;
} Alllevels_Dog_InitializeDefaultStates_Frame;
typedef char check_alllevels_dog_initializedefaultstates_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_InitializeDefaultStates_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 isInside;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF actor;
    v3 actorPosition;
} Alllevels_Dog_IsActorInsideArea_Frame;
typedef char check_alllevels_dog_isactorinsidearea_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_IsActorInsideArea_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF actor;
    REF suit;
} Alllevels_Dog_MakeActorVisible_Frame;
typedef char check_alllevels_dog_makeactorvisible_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_MakeActorVisible_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 barkingMode;
    eAudioEvent sound;
} Alllevels_Dog_PlayBarkSound_Frame;
typedef char check_alllevels_dog_playbarksound_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_PlayBarkSound_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    eAudioEvent sound;
} Alllevels_Dog_PlayHowl_Frame;
typedef char check_alllevels_dog_playhowl_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_PlayHowl_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Dog_PlayLieAnimation_Frame;
typedef char check_alllevels_dog_playlieanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_PlayLieAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Dog_PlaySitAnimation_Frame;
typedef char check_alllevels_dog_playsitanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_PlaySitAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Dog_PlayStandAnimation_Frame;
typedef char check_alllevels_dog_playstandanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_PlayStandAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptPerception event;
    u8 flags;
    u8 unknown3D[2];
    u8 unknown3F;
} Alllevels_Dog_ReactToSound_Frame;
typedef char check_alllevels_dog_reacttosound_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ReactToSound_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 result;
    u32 returnResult;
} Alllevels_Dog_RelieveSelf_Frame;
typedef char check_alllevels_dog_relieveself_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_RelieveSelf_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 isInsideArea;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Dog_root_enter_Frame;
typedef char check_alllevels_dog_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
    f32 now;
    u8 unknown1C[4];
} Alllevels_Dog_InvestigateDeadBodyState_run_Frame;
typedef char check_alllevels_dog_investigatedeadbodystate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_InvestigateDeadBodyState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} Alllevels_Dog_WalkToFoodAndEatState_run_Frame;
typedef char check_alllevels_dog_walktofoodandeatstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_WalkToFoodAndEatState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 unknown14;
} Alllevels_Dog_LieIdleState_run_Frame;
typedef char check_alllevels_dog_lieidlestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_LieIdleState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Dog_RelieveSelfState_run_Frame;
typedef char check_alllevels_dog_relieveselfstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_RelieveSelfState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 unknown14;
} Alllevels_Dog_SitIdleState_run_Frame;
typedef char check_alllevels_dog_sitidlestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_SitIdleState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 selectionRoll;
    s32 positionResult;
} Alllevels_Dog_SleepState_run_Frame;
typedef char check_alllevels_dog_sleepstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_SleepState_run_Frame) == 0x1c) ? 1 : -1];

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
    f32 roll;
} Alllevels_Dog_StandIdleState_run_Frame;
typedef char check_alllevels_dog_standidlestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_StandIdleState_run_Frame) == 0x1c) ? 1 : -1];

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
    s32 moveRes;
} Alllevels_Dog_ReturnToSleepState_run_Frame;
typedef char check_alllevels_dog_returntosleepstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ReturnToSleepState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 turnRes;
    f32 dist;
    f32 stepDist;
    u8 unknown20[4];
    f32 y;
    u8 unknown28[28];
} Alllevels_Dog_ChaseAndBiteTargetState_run_Frame;
typedef char check_alllevels_dog_chaseandbitetargetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ChaseAndBiteTargetState_run_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 deadline;
} Alllevels_Dog_BarkForHelpState_run_Frame;
typedef char check_alllevels_dog_barkforhelpstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_BarkForHelpState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 selfCheck : 1;
            u8 targetCheck : 1;
            u8 barkCheck : 1;
            u8 doorOpen : 1;
            u8 selfInside : 1;
            u8 targetInside : 1;
            u8 : 2;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 turnRes;
    f32 roll;
    u8 unknown20[20];
} Alllevels_Dog_GuardAreaState_run_Frame;
typedef char check_alllevels_dog_guardareastate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_GuardAreaState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 barkCheck : 1;
            u8 selfCheck : 1;
            u8 targetCheck : 1;
            u8 percCheck : 1;
            u8 doorOpen : 1;
            u8 selfInside : 1;
            u8 targetInside : 1;
            u8 : 1;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 turnRes;
    f32 roll;
    u8 unknown20[20];
} Alllevels_Dog_GuardAreaPerceivingState_run_Frame;
typedef char check_alllevels_dog_guardareaperceivingstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_GuardAreaPerceivingState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 bitesRemaining;
    REF item;
} Alllevels_Dog_EatItemState_run_Frame;
typedef char check_alllevels_dog_eatitemstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_EatItemState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 turnRes;
    f32 endTime;
} Alllevels_Dog_ReactToSoundState_run_Frame;
typedef char check_alllevels_dog_reacttosoundstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ReactToSoundState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 endTime;
    f32 roll;
    u8 unknown1C[8];
} Alllevels_Dog_InspectItemState_run_Frame;
typedef char check_alllevels_dog_inspectitemstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_InspectItemState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
    f32 now;
    const STATECONTROLLER *currentState;
    eNeed maxneed;
} Alllevels_Dog_ChooseStateForNeed_Frame;
typedef char check_alllevels_dog_choosestateforneed_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ChooseStateForNeed_Frame) == 0x24) ? 1 : -1];

typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 playSound : 1;
            u8 : 7;
        };
    };
    u8 unknown1[43];
} Alllevels_Dog_BarkForHelpState_Variables;
typedef char check_alllevels_dog_barkforhelpstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_BarkForHelpState_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    v3 runPos;
    v3 walkPos;
    union {
        u32 callFlags;
        struct {
            u8 barkFlag : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 endTime;
    v3 guardPosition;
} Alllevels_Dog_GuardAreaState_Variables;
typedef char check_alllevels_dog_guardareastate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_GuardAreaState_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    v3 runPos;
    v3 walkPos;
    union {
        u32 callFlags;
        struct {
            u8 playBarkSound : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 endTime;
    v3 guardPosition;
} Alllevels_Dog_GuardAreaPerceivingState_Variables;
typedef char check_alllevels_dog_guardareaperceivingstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_GuardAreaPerceivingState_Variables) == 0x2c) ? 1 : -1];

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
    u8 unknown4[40];
} Alllevels_Dog_InspectItemState_Variables;
typedef char check_alllevels_dog_inspectitemstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_InspectItemState_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    union {
        u32 stateExtraFlags;
        struct {
            u8 barkBit : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 nextBarkTime;
    f32 endTime;
    u8 unknown14[24];
} Alllevels_Dog_InvestigateDeadBodyState_Variables;
typedef char check_alllevels_dog_investigatedeadbodystate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_InvestigateDeadBodyState_Variables) == 0x2c) ? 1 : -1];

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
    u8 unknown8[36];
} Alllevels_Dog_ReactToSoundState_Variables;
typedef char check_alllevels_dog_reacttosoundstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ReactToSoundState_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    f32 idleUntil;
    u8 unknown4[40];
} Alllevels_Dog_LieIdleState_Variables;
typedef char check_alllevels_dog_lieidlestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_LieIdleState_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    f32 barkUntil;
    f32 idleUntil;
    u8 unknown8[36];
} Alllevels_Dog_SitIdleState_Variables;
typedef char check_alllevels_dog_sitidlestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_SitIdleState_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    f32 wakeTime;
    u8 unknown4[40];
} Alllevels_Dog_SleepState_Variables;
typedef char check_alllevels_dog_sleepstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_SleepState_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    f32 nextBarkTime;
    f32 nextNeedTime;
    u8 unknown8[36];
} Alllevels_Dog_StandIdleState_Variables;
typedef char check_alllevels_dog_standidlestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_StandIdleState_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    f32 endTime;
    u8 unknown4[40];
} Alllevels_Dog_ReturnToSleepState_Variables;
typedef char check_alllevels_dog_returntosleepstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Dog_ReturnToSleepState_Variables) == 0x2c) ? 1 : -1];

typedef union {
    Alllevels_Dog_BarkForHelpState_Variables barkForHelpState;
    Alllevels_Dog_GuardAreaState_Variables guardAreaState;
    Alllevels_Dog_GuardAreaPerceivingState_Variables guardAreaPerceivingState;
    Alllevels_Dog_InspectItemState_Variables inspectItemState;
    Alllevels_Dog_InvestigateDeadBodyState_Variables investigateDeadBodyState;
    Alllevels_Dog_ReactToSoundState_Variables reactToSoundState;
    Alllevels_Dog_LieIdleState_Variables lieIdleState;
    Alllevels_Dog_SitIdleState_Variables sitIdleState;
    Alllevels_Dog_SleepState_Variables sleepState;
    Alllevels_Dog_StandIdleState_Variables standIdleState;
    Alllevels_Dog_ReturnToSleepState_Variables returnToSleepState;
    Alllevels_Basefunc_StateVariables inherited;
} Alllevels_Dog_StateVariables;

#endif
