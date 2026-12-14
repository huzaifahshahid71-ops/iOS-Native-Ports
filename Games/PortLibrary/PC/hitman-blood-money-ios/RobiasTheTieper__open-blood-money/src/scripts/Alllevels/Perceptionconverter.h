#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_PERCEPTIONCONVERTER_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_PERCEPTIONCONVERTER_H

#include "openblood/decompiled.h"

enum ObjectVisibleFlag {
    VISIBLE_VisiblyLockpicking = 0x1,
    VISIBLE_HitmanIsNear = 0x10,
    VISIBLE_BodyStripped = 0x20,
    VISIBLE_NewBody = 0x40,
    VISIBLE_BodyMoved = 0x80,
    VISIBLE_HitmanNearBody = 0x100,
    VISIBLE_RunningTooLong = 0x200,
    VISIBLE_StealthyTooLong = 0x400,
    VISIBLE_VisiblyArmed = 0x800,
    VISIBLE_InCloset = 0x1000,
    VISIBLE_KeyholeCamera = 0x2000,
    VISIBLE_BodyUnconscious = 0x4000,
    VISIBLE_BodyNude = 0x8000,
    VISIBLE_Crouching = 0x10000,
    VISIBLE_Running = 0x20000,
    VISIBLE_Climbing = 0x40000,
    VISIBLE_HumanShield = 0x80000,
    VISIBLE_Lockpicking = 0x100000,
    VISIBLE_IntrudedFriskBox = 0x200000,
    VISIBLE_ChangingClothes = 0x400000,
    VISIBLE_Sneaking = 0x800000,
    VISIBLE_Attacking = 0x1000000,
    VISIBLE_WeaponsNotAllowed = 0x2000000,
    VISIBLE_DraggingBody = 0x4000000,
    VISIBLE_InUnallowedZone = 0x8000000,
    VISIBLE_Hitman = 0x10000000,
    VISIBLE_Body = 0x20000000,
    VISIBLE_Weapon = 0x40000000
};

enum ObjectAttackFlag {
    ATTACK_Pushing = 0x1000000,
    ATTACK_Injecting = 0x2000000,
    ATTACK_Throwing = 0x4000000,
    ATTACK_Firing = 0x10000000,
    ATTACK_Strangulating = 0x20000000
};

enum PerceptionVarFlag {
    PERCEPTION_FLAG_ALLOW_SCRIPT_PAUSE = 0x1,
    PERCEPTION_FLAG_VISION_SUPPRESSED = 0x2,
    PERCEPTION_FLAG_HEARING_SUPPRESSED = 0x4,
    PERCEPTION_FLAG_RECALCULATE_PRIORITY = 0x8,
    PERCEPTION_FLAG_UPPER_BODY_LOCKED = 0x10,
    PERCEPTION_FLAG_IGNORE_HELP_REQUESTS = 0x20,
    PERCEPTION_FLAG_IGNORE_NOTORIETY = 0x80,
    PERCEPTION_FLAG_NO_RAGDOLL_DEATH = 0x100,
    PERCEPTION_FLAG_CIVILIAN_PERCEPTION = 0x200,
    PERCEPTION_FLAG_RUN_TO_POSITION_ACTIVE = 0x800,
    PERCEPTION_FLAG_LOOK_AT_ENABLED = 0x1000,
    PERCEPTION_FLAG_HAS_PRIORITY_OVERRIDE = 0x2000,
    PERCEPTION_FLAG_BLOWN_DISGUISE = 0x4000,
    PERCEPTION_FLAG_DISABLE_EVENT_CAMERA = 0x8000
};

#define ALLLEVELS_PERCEPTIONCONVERTER_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 allowScriptPause : 1; \
            u8 visionSuppressed : 1; \
            u8 hearingSuppressed : 1; \
            u8 recalculatePriority : 1; \
            u8 upperBodyLocked : 1; \
            u8 ignoreHelpRequests : 1; \
            u8 : 1; \
            u8 ignoreNotoriety : 1; \
            u8 noRagdollDeath : 1; \
            u8 civilianPerception : 1; \
            u8 : 1; \
            u8 runToPositionActive : 1; \
            u8 lookAtEnabled : 1; \
            u8 hasPriorityOverride : 1; \
            u8 blownDisguise : 1; \
            u8 disableEventCamera : 1; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    u32 lastVisualFlags; \
    REF lastVisualKind; \
    f32 moveSpeedMultiplier; \
    f32 lastHitmanSeen; \
    f32 lastInterestTime; \
    REF dress; \
    REF lastInterestSource; \
    const STATECONTROLLER *objectInteraction; \
    const STATECONTROLLER *turnTowardSource; \
    const STATECONTROLLER *idleState; \
    const STATECONTROLLER *approachSource; \
    const STATECONTROLLER *protectDoor; \
    const STATECONTROLLER *respondToThreat; \
    eInterestlevel alertLevel; \
    eInterestlevel speechContext; \
    eMoveSet moveSet; \
    eInterestlevel pathStatus; \
    s32 speechReason; \
    REF target; \
    ScriptPerception perception; \
    ScriptPerception lastPerception; \
    sptr savedTurnTowardSource; \
    sptr savedApproachSource; \
    sptr savedProtectDoor; \
    sptr savedRespondToThreat; \
    sptr savedObjectInteraction; \
    eInterestlevel cutThroatLevel; \
    eInterestlevel dieLevel; \
    eInterestlevel distractionLevel; \
    eInterestlevel doorLevel; \
    eInterestlevel emptyLevel; \
    eInterestlevel explosionLevel; \
    eInterestlevel footStepLevel; \
    eInterestlevel helpRequestLevel; \
    eInterestlevel impactLevel; \
    eInterestlevel moaningLevel; \
    eInterestlevel painLevel; \
    eInterestlevel shotLevel; \
    eInterestlevel silentShotLevel; \
    eInterestlevel strangulatedLevel;

typedef struct {
    ALLLEVELS_PERCEPTIONCONVERTER_VARIABLES
} Alllevels_Perceptionconverter_Variables;
typedef char check_alllevels_perceptionconverter_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_Variables) == 0xec) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_CLASSIFYPERCEPTIONLEVEL_ARGUMENTS \
    eInterestlevel result; \
    u32 flagsLo; \
    u32 flagsHi; \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_CLASSIFYPERCEPTIONLEVEL_ARGUMENTS
    union {
        u32 classifyFlags;
        struct {
            u8 checkResult : 1;
            u8 isAttacking : 1;
            u8 urgentFlag : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 maxDist;
    REF weaponTemplate;
    eInterestlevel subResult3;
    eInterestlevel subResult4;
    eInterestlevel level;
    eInterestlevel checkLevel;
    eWeaponType weaponType;
} Alllevels_Perceptionconverter_ClassifyPerceptionLevel_Frame;
typedef char check_alllevels_perceptionconverter_classifyperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_ClassifyPerceptionLevel_Frame) == 0x68) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    eInterestlevel level;
    ScriptPerception perception;
    eInterestlevel resultLevel;
    eInterestlevel level2;
} Alllevels_Perceptionconverter_ClassifySoundPerception_Frame;
typedef char check_alllevels_perceptionconverter_classifysoundperception_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_ClassifySoundPerception_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 flags;
    s32 extraFlags;
    REF cameraRef;
    REF subject;
    union {
        u32 optionFlags;
        struct {
            u8 checkRes : 1;
            u8 containerRes : 1;
            u8 bodyCheckRes : 1;
            u8 blownDisguise : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 trailNum;
    REF bodyOrigSuit;
    REF bodyOrigSuit2;
    REF hitmanSuit2;
    REF hitmanSuit1;
    REF alienCiv;
    eInterestlevel evaluatedLevel;
    ScriptPerception perception;
} Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame;
typedef char check_alllevels_perceptionconverter_classifyvisualperception_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_ClassifyVisualPerception_Frame) == 0x6c) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_COMPUTEPERCEPTIONPRIORITY_ARGUMENTS \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_COMPUTEPERCEPTIONPRIORITY_ARGUMENTS
    s32 alertBonus;
    s32 priority;
    s32 distanceRank;
    f32 hitmanDistance;
    f32 hitmanDistance2;
} Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame;
typedef char check_alllevels_perceptionconverter_computeperceptionpriority_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_ComputePerceptionPriority_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptPerception perception;
} Alllevels_Perceptionconverter_DispatchPerceptionToHandler_Frame;
typedef char check_alllevels_perceptionconverter_dispatchperceptiontohandler_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_DispatchPerceptionToHandler_Frame) == 0x3c) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_F10_ARGUMENTS \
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
    REF container;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F10_ARGUMENTS
} Alllevels_Perceptionconverter_F10_Frame;
typedef char check_alllevels_perceptionconverter_f10_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_F10_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_F11_ARGUMENTS \
    eInterestlevel result; \
    u32 flagsLo; \
    u32 flagsHi; \
    eInterestlevel level; \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F11_ARGUMENTS
} Alllevels_Perceptionconverter_F11_Frame;
typedef char check_alllevels_perceptionconverter_f11_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_F11_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    s32 value;
    u8 unknown1C[40];
} Alllevels_Perceptionconverter_F13_Frame;
typedef char check_alllevels_perceptionconverter_f13_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_F13_Frame) == 0x44) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_F9_ARGUMENTS \
    eInterestlevel result; \
    eInterestlevel level; \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F9_ARGUMENTS
} Alllevels_Perceptionconverter_F9_Frame;
typedef char check_alllevels_perceptionconverter_f9_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_F9_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[3];
    ScriptPerception event;
    u8 flags;
    u8 unknown41[2];
    u8 unknown43;
} Alllevels_Perceptionconverter_FilterPerceptionEvent_Frame;
typedef char check_alllevels_perceptionconverter_filterperceptionevent_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_FilterPerceptionEvent_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 decalId;
    s32 decalType;
    v3 position;
    ePerceptionType type;
    f32 distancetopos;
    v3 pos;
    REF source;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
} Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame;
typedef char check_alllevels_perceptionconverter_handlebloodstainperception_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HandleBloodStainPerception_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF source;
    u8 flags;
    u8 unknown19[3];
    ScriptPerception perception;
} Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame;
typedef char check_alllevels_perceptionconverter_handlelostperceptionsource_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HandleLostPerceptionSource_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit11_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit11_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit11_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit17_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit17_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit17_Frame) == 0x18) ? 1 : -1];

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
} Alllevels_Perceptionconverter_HasLastVisualKindBit18_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit18_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit18_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit19_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit19_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit19_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit20_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit20_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit20_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit22_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit22_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit22_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit23_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit23_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit25_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit25_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit25_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isSet;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_HasLastVisualKindBit26_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit26_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit26_Frame) == 0x18) ? 1 : -1];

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
} Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame;
typedef char check_alllevels_perceptionconverter_haslastvisualkindbit27_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit27_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
} Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_Frame;
typedef char check_alllevels_perceptionconverter_idlelookatifnotlooking_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IdleLookAtIfNotLooking_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 movementVisible;
    u8 unknown15[3];
} Alllevels_Perceptionconverter_IsMovementVisible_Frame;
typedef char check_alllevels_perceptionconverter_ismovementvisible_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsMovementVisible_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isStronger;
    u8 unknown15[3];
    u32 type;
    u8 unknown1C[20];
    s32 level;
    u8 unknown34[12];
} Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_Frame;
typedef char check_alllevels_perceptionconverter_isperceptionstrongerthanstored_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsPerceptionStrongerThanStored_Frame) == 0x40) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_ISSAMETARGETANDDRESS_ARGUMENTS \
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
    REF dress; \
    REF target;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ISSAMETARGETANDDRESS_ARGUMENTS
} Alllevels_Perceptionconverter_IsSameTargetAndDress_Frame;
typedef char check_alllevels_perceptionconverter_issametargetanddress_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsSameTargetAndDress_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    uptr target;
} Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame;
typedef char check_alllevels_perceptionconverter_lookatifnotalready_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_LookAtIfNotAlready_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    eInterestlevel result;
    ScriptPerception perception;
    f32 threateningChance;
    f32 suspiciousChance;
    f32 interestingChance;
    f32 severityRoll;
    f32 notoriety;
    f32 recognitionRoll;
} Alllevels_Perceptionconverter_RollRecognitionLevel_Frame;
typedef char check_alllevels_perceptionconverter_rollrecognitionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_RollRecognitionLevel_Frame) == 0x58) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_SETALERTLEVEL_ARGUMENTS \
    eInterestlevel tension;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_SETALERTLEVEL_ARGUMENTS
} Alllevels_Perceptionconverter_SetAlertLevel_Frame;
typedef char check_alllevels_perceptionconverter_setalertlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_SetAlertLevel_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF dress;
    REF target;
} Alllevels_Perceptionconverter_SetFightTarget_Frame;
typedef char check_alllevels_perceptionconverter_setfighttarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_SetFightTarget_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 priority;
} Alllevels_Perceptionconverter_SetScriptPriority_Frame;
typedef char check_alllevels_perceptionconverter_setscriptpriority_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_SetScriptPriority_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    ePerceptionInfo info;
    eInterestlevel level;
    ePerceptionType type;
} Alllevels_Perceptionconverter_StorePerception_Frame;
typedef char check_alllevels_perceptionconverter_storeperception_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_StorePerception_Frame) == 0x24) ? 1 : -1];

typedef struct {
    u8 beforeTarget[SC_MEMBER_OFFSET(Alllevels_Perceptionconverter_StorePerception_Frame, level)];
    SC_POINTER_TYPED_WORD(const STATECONTROLLER *)target;
} Alllevels_Perceptionconverter_StorePerception_TargetWord;

typedef struct {
    LocalVarEntry header;
    s32 trailIndex;
} Alllevels_Perceptionconverter_root_enter_Frame;
typedef char check_alllevels_perceptionconverter_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 animArg;
} Alllevels_Perceptionconverter_SetMinInterestLevel_Frame;
typedef char check_alllevels_perceptionconverter_setmininterestlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_SetMinInterestLevel_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS \
    eInterestlevel result; \
    u32 flagsLo; \
    u32 flagsHi; \
    eInterestlevel level; \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
} Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame;
typedef char check_alllevels_perceptionconverter_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_AdjustFinalPerceptionLevel_Frame) == 0x4c) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS \
    eInterestlevel result; \
    eInterestlevel level; \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTSOUNDPERCEPTIONLEVEL_ARGUMENTS
} Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame;
typedef char check_alllevels_perceptionconverter_adjustsoundperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_AdjustSoundPerceptionLevel_Frame) == 0x44) ? 1 : -1];

#define ALLLEVELS_PERCEPTIONCONVERTER_ISCONTAINERSUSPICIOUS_ARGUMENTS \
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
    REF container;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ISCONTAINERSUSPICIOUS_ARGUMENTS
} Alllevels_Perceptionconverter_IsContainerSuspicious_Frame;
typedef char check_alllevels_perceptionconverter_iscontainersuspicious_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsContainerSuspicious_Frame) == 0x1c) ? 1 : -1];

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
    ScriptPerception perception;
} Alllevels_Perceptionconverter_IsSoundPerception_Frame;
typedef char check_alllevels_perceptionconverter_issoundperception_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsSoundPerception_Frame) == 0x40) ? 1 : -1];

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
    ScriptPerception perception;
} Alllevels_Perceptionconverter_IsVisualPerception_Frame;
typedef char check_alllevels_perceptionconverter_isvisualperception_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_IsVisualPerception_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sptr behaviorState;
} Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_Frame;
typedef char check_alllevels_perceptionconverter_savethensetallbehaviorstates_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Perceptionconverter_SaveThenSetAllBehaviorStates_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF obj;
    ePerceptionInfo info;
    eInterestlevel level;
    ePerceptionType type;
    ScriptPerception perception;
} ScriptSendPerceptionFrame;
typedef char check_send_perception_frame[(sizeof(void *) != 4 || sizeof(ScriptSendPerceptionFrame) == 0x4c) ? 1 : -1];

#endif
