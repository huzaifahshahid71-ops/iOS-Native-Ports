#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_GUARD_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_GUARD_H

#include "Alllevels/Civilian.h"

enum {
    DRAG_BODY_FLAG_DRAGGING = 0x1,
    DRAG_BODY_FLAG_BOX_RESERVED = 0x2,
    WALK_TO_BODY_FLAG_BODY_HIDDEN = 0x2
};

#define ALLLEVELS_GUARD_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 guardOptions; \
        struct { \
            u8 registersWithQuarters : 1; \
            u8 keepsWeaponDrawn : 1; \
            u8 suitcaseChecked : 1; \
            u8 isFrisking : 1; \
            u8 friskAccessGranted : 1; \
            u8 weaponSurrendered : 1; \
            u8 alertDoor : 1; \
            u8 : 1; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 radioChannel; \
    f32 lastWarningTime; \
    REF friskTarget; \
    REF warnedActor; \
    REF carryItem; \
    REF confiscatedWeapon; \
    REF securityDevice; \
    REF suitcaseRef; \
    REF suitcase; \
    REF quarters; \
    REF startingWeapon; \
    const STATECONTROLLER *retrieveWeaponReturnState; \
    const STATECONTROLLER *assignedTaskReturnState; \
    REF quartersController; \
    u8 unknown2CC[12]; \
    u32 weaponProfile;

typedef struct {
    ALLLEVELS_GUARD_VARIABLES
} Alllevels_Guard_Variables;
typedef char check_alllevels_guard_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_Variables) == 0x2dc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptPerception perception;
    u8 moveFlags;
    u8 unknown3D[3];
    f32 distancetoobject;
} Alllevels_Guard_ApproachTrespasser_Frame;
typedef char check_alllevels_guard_approachtrespasser_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ApproachTrespasser_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Guard_AttachSecurityDevice_Frame;
typedef char check_alllevels_guard_attachsecuritydevice_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_AttachSecurityDevice_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF actor;
} Alllevels_Guard_BeginSuitcaseCheck_Frame;
typedef char check_alllevels_guard_beginsuitcasecheck_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_BeginSuitcaseCheck_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF unknown14;
    union {
        u16 callFlags;
        struct {
            u16 skipSpeech : 1;
            u16 : 15;
        };
    };
    u8 unknown1A;
    u8 unknown1B;
} Alllevels_Guard_CheckAndDenyAccess_Frame;
typedef char check_alllevels_guard_checkanddenyaccess_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_CheckAndDenyAccess_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 time;
} Alllevels_Guard_CheckTrespassPeriodically_Frame;
typedef char check_alllevels_guard_checktrespassperiodically_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_CheckTrespassPeriodically_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF pathFollower;
} Alllevels_Guard_ChooseDefaultStates_Frame;
typedef char check_alllevels_guard_choosedefaultstates_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ChooseDefaultStates_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_GUARD_DENYACCESS_ARGUMENTS \
    REF intruder;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_DENYACCESS_ARGUMENTS
} Alllevels_Guard_DenyAccess_Frame;
typedef char check_alllevels_guard_denyaccess_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_DenyAccess_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F125_ARGUMENTS
} Alllevels_Guard_F125_Frame;
typedef char check_alllevels_guard_f125_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_F125_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F127_ARGUMENTS
    eGQCTaskType type;
    REF rtarget;
} Alllevels_Guard_F127_Frame;
typedef char check_alllevels_guard_f127_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_F127_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F130_ARGUMENTS
} Alllevels_Guard_F130_Frame;
typedef char check_alllevels_guard_f130_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_F130_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} Alllevels_Guard_F164_Frame;
typedef char check_alllevels_guard_f164_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_F164_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_F170_ARGUMENTS
} Alllevels_Guard_F170_Frame;
typedef char check_alllevels_guard_f170_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_F170_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_GUARD_F194_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u32 skipSpeech : 1; \
            u32 : 31; \
        }; \
    };

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_F194_ARGUMENTS
} Alllevels_Guard_F194_Frame;
typedef char check_alllevels_guard_f194_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_F194_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 attempts;
} Alllevels_Guard_HandleFriskFailure_Frame;
typedef char check_alllevels_guard_handlefriskfailure_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_HandleFriskFailure_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        s8 resultByte;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    volatile REF friskbox;
    u8 turnFlags;
    u8 unknown1D[3];
    volatile f32 angleToHitman;
    volatile f32 startTime;
} Alllevels_Guard_HandleSurrenderWeapon_Frame;
typedef char check_alllevels_guard_handlesurrenderweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_HandleSurrenderWeapon_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 facing;
    u8 unknown15[3];
    s32 movementResult;
} Alllevels_Guard_MoveToWarnedActor_Frame;
typedef char check_alllevels_guard_movetowarnedactor_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_MoveToWarnedActor_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF friskBox;
} Alllevels_Guard_PlayFriskOkAnimation_Frame;
typedef char check_alllevels_guard_playfriskokanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_PlayFriskOkAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Guard_PutAwaySecurityDevice_Frame;
typedef char check_alllevels_guard_putawaysecuritydevice_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_PutAwaySecurityDevice_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_REACTTOPERCEIVEDEVENT_ARGUMENTS
} Alllevels_Guard_ReactToPerceivedEvent_Frame;
typedef char check_alllevels_guard_reacttoperceivedevent_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ReactToPerceivedEvent_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_REPORTCORPSEVISIBLE_ARGUMENTS
    s32 positionX;
    s32 positionY;
    s32 positionZ;
} Alllevels_Guard_ReportCorpseVisible_Frame;
typedef char check_alllevels_guard_reportcorpsevisible_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ReportCorpseVisible_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptPerception perception;
    union {
        u32 trespassFlags;
        u8 trespassFlagsByte;
        struct {
            u8 checkRes : 1;
            u8 walkRes : 1;
            u8 runRes : 1;
            u8 turnInitRes : 1;
            u8 turnAfterRes : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 followRes1;
    s32 followRes2;
    s32 warnCount;
    f32 hitmanDist;
    f32 lastMoveTime;
    f32 totalWait;
    f32 startTime;
    f32 stepInterval;
    f32 nextWarnTime;
    s32 moveRes;
    v3 lastHitmanPosition;
    v3 currentHitmanPosition;
} Alllevels_Guard_RespondToTrespassingHitman_Frame;
typedef char check_alllevels_guard_respondtotrespassinghitman_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_RespondToTrespassingHitman_Frame) == 0x80) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF weapon;
    u8 pickupFlags;
    u8 unknown19[3];
    s32 pickupFrame;
    REF weaponTemplate;
} Alllevels_Guard_RetrieveStoredWeapon_Frame;
typedef char check_alllevels_guard_retrievestoredweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_RetrieveStoredWeapon_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Guard_SetRandomDisgustMood_Frame;
typedef char check_alllevels_guard_setrandomdisgustmood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SetRandomDisgustMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 bias;
    f32 roll;
} Alllevels_Guard_SetRandomMood_Frame;
typedef char check_alllevels_guard_setrandommood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SetRandomMood_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 actor;
    s32 op;
} Alllevels_Guard_SetupFriskOperation_Frame;
typedef char check_alllevels_guard_setupfriskoperation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SetupFriskOperation_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_GUARD_SPEAKFRISKWITHGUNAGGRESSIVEWARNING_ARGUMENTS \
    s32 warning;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_SPEAKFRISKWITHGUNAGGRESSIVEWARNING_ARGUMENTS
} Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_Frame;
typedef char check_alllevels_guard_speakfriskwithgunaggressivewarning_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SpeakFriskWithGunAggressiveWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 attempts;
} Alllevels_Guard_SpeakFriskWithGunWarning_Frame;
typedef char check_alllevels_guard_speakfriskwithgunwarning_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SpeakFriskWithGunWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 warning;
} Alllevels_Guard_SpeakFriskWontStandStillWarning_Frame;
typedef char check_alllevels_guard_speakfriskwontstandstillwarning_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SpeakFriskWontStandStillWarning_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_GUARD_SPEAKTRESPASSWARNING_ARGUMENTS \
    s32 stage;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_SPEAKTRESPASSWARNING_ARGUMENTS
} Alllevels_Guard_SpeakTrespassWarning_Frame;
typedef char check_alllevels_guard_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKWARNINGFORPERCEPTIONLEVEL_ARGUMENTS
} Alllevels_Guard_SpeakWarningForPerceptionLevel_Frame;
typedef char check_alllevels_guard_speakwarningforperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SpeakWarningForPerceptionLevel_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 offerType;
    s32 weapon;
} Alllevels_Guard_StartConfiscatingWeapon_Frame;
typedef char check_alllevels_guard_startconfiscatingweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_StartConfiscatingWeapon_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF weapon;
    REF storage;
    union {
        u8 detachResult;
        struct {
            u8 flag1C_0 : 1;
            u8 : 7;
        };
    };
    u8 detachResultPad[3];
    s32 metakeyframenr;
} Alllevels_Guard_StoreConfiscatedWeapon_Frame;
typedef char check_alllevels_guard_storeconfiscatedweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_StoreConfiscatedWeapon_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 distbetweenobjectandpos;
} Alllevels_Guard_WarnActor_Frame;
typedef char check_alllevels_guard_warnactor_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_WarnActor_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 ammo;
    REF quartersObject;
} Alllevels_Guard_root_enter_Frame;
typedef char check_alllevels_guard_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_root_enter_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 moveResult;
} Alllevels_Guard_WalkToSuitcasePlaceState_run_Frame;
typedef char check_alllevels_guard_walktosuitcaseplacestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_WalkToSuitcasePlaceState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 pickedUp : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} Alllevels_Guard_PickUpSuitcaseState_run_Frame;
typedef char check_alllevels_guard_pickupsuitcasestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_PickUpSuitcaseState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 pickedUp : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} Alllevels_Guard_PickUpConfiscatedWeaponState_run_Frame;
typedef char check_alllevels_guard_pickupconfiscatedweaponstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_PickUpConfiscatedWeaponState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[12];
    v3 storageDirection;
    v3 storagePosition;
    sGQCTask task;
} Alllevels_Guard_StoreConfiscatedWeaponState_run_Frame;
typedef char check_alllevels_guard_storeconfiscatedweaponstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_StoreConfiscatedWeaponState_run_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 walkResult;
    u32 faceWalkResult;
    v3 facing;
    v3 destination;
} Alllevels_Guard_StoreHeldWeaponState_run_Frame;
typedef char check_alllevels_guard_storeheldweaponstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_StoreHeldWeaponState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 detachedItem : 1;
            u8 turnedAtStorage : 1;
            u8 turnedAtFallback : 1;
            u8 dropPosInside : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 placeForwardOffset;
    f32 placeUpOffset;
    s32 moveResult2;
    s32 moveResult4;
    s32 moveResult5;
    f32 x;
    f32 y;
    f32 z;
    f32 x2;
    f32 y2;
    f32 z2;
    v3 storageDir;
    REF itemCopy;
    f32 x3;
    f32 y3;
    f32 z3;
    v3 storagePos;
    f32 x4;
    f32 y4;
    f32 z4;
    f32 x5;
    f32 y5;
    f32 z5;
    eGQCTaskType type;
    REF rtarget;
} Alllevels_Guard_DeliverItemToStorageState_run_Frame;
typedef char check_alllevels_guard_deliveritemtostoragestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_DeliverItemToStorageState_run_Frame) == 0x8c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            volatile u8 turnedToSource : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveResult;
    v3 aroundPos;
    REF alertTarget;
} Alllevels_Guard_ReactToPerceptionState_run_Frame;
typedef char check_alllevels_guard_reacttoperceptionstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ReactToPerceptionState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 options;
    u8 unknown15[3];
    s32 movementResult;
} Alllevels_Guard_ConfrontIntruderState_run_Frame;
typedef char check_alllevels_guard_confrontintruderstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ConfrontIntruderState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 stillClimbing : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 exitMoveResult;
    s32 reachMoveResult;
    u8 unknown20[12];
    v3 destination;
} Alllevels_Guard_InvestigateClimbingHitmanState_run_Frame;
typedef char check_alllevels_guard_investigateclimbinghitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_InvestigateClimbingHitmanState_run_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 turnedToHitman : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} Alllevels_Guard_SoundResponseState_run_Frame;
typedef char check_alllevels_guard_soundresponsestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SoundResponseState_run_Frame) == 0x18) ? 1 : -1];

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
    REF friskBox;
} Alllevels_Guard_FriskHitmanState_run_Frame;
typedef char check_alllevels_guard_friskhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_FriskHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnWatch : 1;
            u8 turnHitman : 1;
            u8 turnSource : 1;
            u8 turnInitial : 1;
            u8 turnWarn : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 warnCount;
    f32 nextWarnTime;
    f32 hitmanDist;
    f32 currentTime;
    f32 warnCheckTime;
    f32 nextTurnTime;
    s32 moveResult;
} Alllevels_Guard_WarnAboutLockpickingState_run_Frame;
typedef char check_alllevels_guard_warnaboutlockpickingstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_WarnAboutLockpickingState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 flag14_1 : 1;
            u16 : 14;
        };
    };
    u8 unknown16;
    u8 unknown17;
} Alllevels_Guard_NotorietyResponseState_run_Frame;
typedef char check_alllevels_guard_notorietyresponsestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_NotorietyResponseState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnRes : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 startleEnd;
    REF queryTarget;
    s32 moveRes10;
    sCover foundCover;
    s32 moveRes6;
} Alllevels_Guard_FightFromCoverState_run_Frame;
typedef char check_alllevels_guard_fightfromcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_FightFromCoverState_run_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 hasBodyCheckPosition;
        struct {
            u8 bodycheckposdir : 1;
            u8 : 7;
        };
    };
    u8 hasBodyCheckPositionPad[3];
    v3 bodyCheckDirection;
    f32 x;
    f32 y;
    f32 z;
} Alllevels_Guard_WalkToBodyToBagState_run_Frame;
typedef char check_alllevels_guard_walktobodytobagstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_WalkToBodyToBagState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pickUpFrame;
    REF bodyBagBox;
    u8 unknown1C[8];
} Alllevels_Guard_DragBodyToBagState_run_Frame;
typedef char check_alllevels_guard_dragbodytobagstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_DragBodyToBagState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnedToPlace : 1;
            u8 turnedToSuitcase : 1;
            u8 pickedUpSuitcase : 1;
            u8 turnedToHitmanGrant : 1;
            u8 turnedToHitmanDeny : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 walkResult;
    eDirection approachResult;
} Alllevels_Guard_SuitcaseCheckState_run_Frame;
typedef char check_alllevels_guard_suitcasecheckstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SuitcaseCheckState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF objectScript;
} Alllevels_Guard_UseObjectState_run_Frame;
typedef char check_alllevels_guard_useobjectstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_UseObjectState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF owner;
    u8 unknown1C[4];
    REF storedWeapon;
    REF currentWeapon;
    REF weaponTemplate;
    u8 unknown2C[8];
    v3 storageDirection;
    v3 storagePosition;
} Alllevels_Guard_GetWeaponFromStorageState_run_Frame;
typedef char check_alllevels_guard_getweaponfromstoragestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_GetWeaponFromStorageState_run_Frame) == 0x4c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    REF retrievedWeapon;
    u8 unknown1C[8];
    v3 storageDirection;
    v3 storagePosition;
} Alllevels_Guard_QuartersIdleState_run_Frame;
typedef char check_alllevels_guard_quartersidlestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_QuartersIdleState_run_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 waitWeaponResult : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 accessDenies;
    f32 searchStartTime;
    REF friskBox;
} Alllevels_Guard_FriskSearchState_run_Frame;
typedef char check_alllevels_guard_frisksearchstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_FriskSearchState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnedToHitman : 1;
            u8 turnedAtKeyhole : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 warnings;
    f32 nextWarningTime;
    f32 now;
    u8 unknown24[4];
} Alllevels_Guard_KeyholeReactionState_run_Frame;
typedef char check_alllevels_guard_keyholereactionstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_KeyholeReactionState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
} Alllevels_Guard_ApproachHitmanGrumbling_Frame;
typedef char check_alllevels_guard_approachhitmangrumbling_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ApproachHitmanGrumbling_Frame) == 0x18) ? 1 : -1];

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
} Alllevels_Guard_FollowTargetWithOffset_Frame;
typedef char check_alllevels_guard_followtargetwithoffset_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_FollowTargetWithOffset_Frame) == 0x74) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_HANDLEITEMPICKEDUP_ARGUMENTS
} Alllevels_Guard_HandleItemPickedUp_Frame;
typedef char check_alllevels_guard_handleitempickedup_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_HandleItemPickedUp_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_HANDLEPICKEDUPWEAPON_ARGUMENTS
} Alllevels_Guard_HandlePickedUpWeapon_Frame;
typedef char check_alllevels_guard_handlepickedupweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_HandlePickedUpWeapon_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_REACTTODROPPEDWEAPON_ARGUMENTS
    eGQCTaskType type;
    REF rtarget;
} Alllevels_Guard_ReactToDroppedWeapon_Frame;
typedef char check_alllevels_guard_reacttodroppedweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ReactToDroppedWeapon_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} Alllevels_Guard_ReactToIntrusion_Frame;
typedef char check_alllevels_guard_reacttointrusion_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ReactToIntrusion_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_REACTTOVISIBLEBODY_ARGUMENTS
} Alllevels_Guard_ReactToVisibleBody_Frame;
typedef char check_alllevels_guard_reacttovisiblebody_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ReactToVisibleBody_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_REPORTDEADBODY_ARGUMENTS
    REF suspectedSuit;
    ZMSG id;
    u8 unknown1E[2];
    const ScriptPerception *unknown20;
    ePerceptionType type;
    f32 unknown28;
    v3 pos;
    REF unknown38;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
    v3 position;
} Alllevels_Guard_ReportDeadBody_Frame;
typedef char check_alllevels_guard_reportdeadbody_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ReportDeadBody_Frame) == 0x58) ? 1 : -1];

#define ALLLEVELS_GUARD_SHOULDDENYACCESS_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u32 skipSpeech : 1; \
            u32 : 31; \
        }; \
    };

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_GUARD_SHOULDDENYACCESS_ARGUMENTS
} Alllevels_Guard_ShouldDenyAccess_Frame;
typedef char check_alllevels_guard_shoulddenyaccess_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ShouldDenyAccess_Frame) == 0x18) ? 1 : -1];

typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 dragging : 1;
            u8 boxReserved : 1;
            u8 : 6;
        };
    };
    union {
        u8 flags1;
        struct {
            u8 dragStretched : 1;
            u8 : 7;
        };
    };
    u8 unknown2[58];
} Alllevels_Guard_DragBodyToBagState_Variables;
typedef char check_alllevels_guard_dragbodytobagstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_DragBodyToBagState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 : 1;
            u8 bodyHidden : 1;
            u8 : 6;
        };
    };
    u8 unknown1[59];
} Alllevels_Guard_WalkToBodyToBagState_Variables;
typedef char check_alllevels_guard_walktobodytobagstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_WalkToBodyToBagState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    REF guardsfriskbox;
    u8 unknown4[56];
} Alllevels_Guard_SuitcaseCheckState_Variables;
typedef char check_alllevels_guard_suitcasecheckstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_SuitcaseCheckState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 searchFlags;
        struct {
            u8 weaponFound : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 loopSoundId;
    u8 unknown8[52];
} Alllevels_Guard_FriskSearchState_Variables;
typedef char check_alllevels_guard_frisksearchstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_FriskSearchState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    REF storage;
    u8 unknown4[56];
} Alllevels_Guard_StoreConfiscatedWeaponState_Variables;
typedef char check_alllevels_guard_storeconfiscatedweaponstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_StoreConfiscatedWeaponState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u32 owner;
    u8 unknown4[56];
} Alllevels_Guard_StoreHeldWeaponState_Variables;
typedef char check_alllevels_guard_storeheldweaponstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_StoreHeldWeaponState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    s32 reactionCount;
    f32 lastVisibleMovementTime;
    u8 unknown8[52];
} Alllevels_Guard_ConfrontIntruderState_Variables;
typedef char check_alllevels_guard_confrontintruderstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Guard_ConfrontIntruderState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    Alllevels_Guard_DragBodyToBagState_Variables dragBodyToBagState;
    Alllevels_Guard_WalkToBodyToBagState_Variables walkToBodyToBagState;
    Alllevels_Guard_SuitcaseCheckState_Variables suitcaseCheckState;
    Alllevels_Guard_FriskSearchState_Variables friskSearchState;
    Alllevels_Guard_StoreConfiscatedWeaponState_Variables storeConfiscatedWeaponState;
    Alllevels_Guard_StoreHeldWeaponState_Variables storeHeldWeaponState;
    Alllevels_Guard_ConfrontIntruderState_Variables confrontIntruderState;
    Alllevels_Civilian_StateVariables inherited;
} Alllevels_Guard_StateVariables;

#endif
