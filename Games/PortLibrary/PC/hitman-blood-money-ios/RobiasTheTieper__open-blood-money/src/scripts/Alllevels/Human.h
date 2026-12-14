#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_HUMAN_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_HUMAN_H

#include "Alllevels/Basefunc.h"

enum HumanActorFlag {
    HUMAN_FLAG_USE_COVER = 0x1,
    HUMAN_FLAG_CAR_ENTRY_RUN = 0x2,
    HUMAN_FLAG_SITTING = 0x20,
    HUMAN_FLAG_RETRIEVING_SUITCASE = 0x40,
    HUMAN_FLAG_RETURN_TO_ASSIGNED_TASK = 0x80,
    HUMAN_FLAG_SKIP_FACING_HITMAN = 0x100,
    HUMAN_FLAG_ITEM_PICKED_UP = 0x200,
    HUMAN_FLAG_HIT_BY_OBJECT = 0x400,
    HUMAN_FLAG_HAS_SIT_POSITION = 0x800,
    HUMAN_FLAG_SAVED_LOOK_AT_ENABLED = 0x1000,
    HUMAN_FLAG_LIGHT_SWITCH_SEEN = 0x4000,
    HUMAN_FLAG_AIM_WEAPON = 0x8000,
    HUMAN_FLAG_MIRROR = 0x10000,
    HUMAN_FLAG_PULL_CHAIR = 0x20000,
    HUMAN_FLAG_CHAIR_MOVED = 0x40000,
    HUMAN_FLAG_SIT_INSTANT = 0x80000,
    HUMAN_FLAG_IGNORES_RESERVATIONS = 0x100000,
    HUMAN_FLAG_STANDING_UP = 0x200000,
    HUMAN_FLAG_DIALOGUE_LINE_FINISHED = 0x400000,
    HUMAN_FLAG_FACE_PARTNER = 0x1000000,
    HUMAN_FLAG_TURN_ON = 0x4000000,
    HUMAN_FLAG_WANT_SOUND_EVENTS = 0x8000000,
    HUMAN_FLAG_WEAPON_DRAWN = 0x10000000
};

#define ALLLEVELS_HUMAN_VARIABLES \
    ALLLEVELS_BASEFUNC_VARIABLES \
    union { \
        u32 actorFlags; \
        struct { \
            u8 useCover : 1; \
            u8 carEntryRun : 1; \
            u8 bit22 : 1; \
            u8 bit32 : 1; \
            u8 : 1; \
            u8 sitting : 1; \
            u8 retrievingSuitcase : 1; \
            u8 returnToAssignedTask : 1; \
            u8 skipFacingHitman : 1; \
            u8 itemPickedUp : 1; \
            u8 hitByObject : 1; \
            u8 hasSitPosition : 1; \
            u8 savedLookAtEnabled : 1; \
            u8 : 1; \
            u8 lightSwitchSeen : 1; \
            u8 aimWeapon : 1; \
            u8 mirror : 1; \
            u8 pullChair : 1; \
            u8 chairMoved : 1; \
            u8 sitInstant : 1; \
            u8 ignoresReservations : 1; \
            u8 standingUp : 1; \
            u8 dialogueLineFinished : 1; \
            u8 : 1; \
            u8 facePartner : 1; \
            u8 humanFlag25 : 1; \
            u8 turnOn : 1; \
            u8 wantSoundEvents : 1; \
            u8 weaponDrawn : 1; \
            u8 : 3; \
        }; \
    }; \
    s8 seatIndex; \
    s8 remainingBites; \
    s8 secondsBetweenBites; \
    s8 lightWarnings; \
    s8 requestedBodyPosition; \
    s8 previousBodyPosition; \
    s8 weaponOperations; \
    u8 unknown187; \
    s16 combatChannel; \
    s16 wakeTime; \
    s32 invalidAnimId; \
    s32 activeSpeechId; \
    f32 lastAttackTime; \
    f32 time; \
    f32 attackRange; \
    f32 aimCooldown; \
    f32 aimDelayScale; \
    f32 fireInterval; \
    f32 rangeDivisor; \
    REF strafeMode; \
    REF partner; \
    s32 alarmTarget; \
    REF item; \
    REF shieldTarget; \
    REF savedLookAt; \
    REF activeSwitch; \
    REF lightSwitch; \
    REF weapon; \
    const char *dialoguePostfix; \
    const char *dialoguePrefix; \
    const STATECONTROLLER *nextState; \
    const STATECONTROLLER *pendingState; \
    const STATECONTROLLER *returnState; \
    REF carScript; \
    anim carEntryClips[4]; \
    anim carExitClips[4]; \
    anim seatedAnimation; \
    u8 unknown1FE[2]; \
    s32 attackResult; \
    u32 moodProfile; \
    anim eatDrinkAnim; \
    anim getUpAnim; \
    anim getUpFastAnim; \
    anim pickUpLeft100; \
    anim pickUpLeft120; \
    anim pickUpChampagne; \
    anim pickUpDrink; \
    anim pickUpLeft75; \
    anim pickUpLeft; \
    anim getUpIdleAnim; \
    anim sitIdleAnim; \
    anim putDownChampagne; \
    anim putDownDrink; \
    anim sitDownAnim; \
    anim seatedClip; \
    anim savedClip; \
    u16 reactionAnimation; \
    u8 unknown22A[2]; \
    eWeaponType weaponType; \
    anim dropItem; \
    u8 unknown232[14]; \
    v3 sitDir; \
    v3 sitPos; \
    v3 destination; \
    v3 suitcasePlaceDir;

typedef struct {
    ALLLEVELS_HUMAN_VARIABLES
} Alllevels_Human_Variables;
typedef char check_alllevels_human_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_Variables) == 0x270) ? 1 : -1];

typedef struct {
    u8 beforePathStatus[SC_MEMBER_OFFSET(Alllevels_Human_Variables, pathStatus)];
    eInterestlevel pathStatus;
    u8 beforeStatus[SC_MEMBER_OFFSET(Alllevels_Human_Variables, status) - SC_MEMBER_OFFSET(Alllevels_Human_Variables, speechReason)];
    u32 status;
    u8 beforeCover[SC_MEMBER_OFFSET(Alllevels_Human_Variables, position) - SC_MEMBER_OFFSET(Alllevels_Human_Variables, secondsUntilDizzy)];
    sCover cover;
    u8 beforeActorFlags[SC_MEMBER_OFFSET(Alllevels_Human_Variables, actorFlags) - SC_MEMBER_OFFSET(Alllevels_Human_Variables, waypointList)];
    u32 actorFlags;
    u8 beforeWeaponType[SC_MEMBER_OFFSET(Alllevels_Human_Variables, weaponType) - SC_MEMBER_OFFSET(Alllevels_Human_Variables, seatIndex)];
    eWeaponType weaponType;
} Alllevels_Human_CoverVariables;
typedef char check_alllevels_human_cover_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_CoverVariables) == 0x230) ? 1 : -1];
typedef char check_alllevels_human_cover_offset[(SC_MEMBER_OFFSET(Alllevels_Human_CoverVariables, cover) == SC_MEMBER_OFFSET(Alllevels_Human_Variables, position)) ? 1 : -1];
typedef char check_alllevels_human_cover_weapon_type_offset[(SC_MEMBER_OFFSET(Alllevels_Human_CoverVariables, weaponType) == SC_MEMBER_OFFSET(Alllevels_Human_Variables, weaponType)) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 targetFlags;
    u8 unknown15[3];
    f32 returnedPrecision;
    f32 precision;
    REF collisionTarget;
    v3 collisionPosition;
} Alllevels_Human_AimAndFireAtTarget_Frame;
typedef char check_alllevels_human_aimandfireattarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AimAndFireAtTarget_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 skipAimCheck : 1;
            u8 turnToTarget : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 aimTolerance;
    uptr target;
    u8 turnFlags;
    u8 unknown21[3];
    f32 computedTolerance;
    f32 effectiveTolerance;
    f32 angleToTarget;
} Alllevels_Human_AimAtTargetOrPosition_Frame;
typedef char check_alllevels_human_aimattargetorposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AimAtTargetOrPosition_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 result;
    u8 skipAimCheck;
    u8 unknown16[2];
    f32 aimTolerance;
    s32 target;
    union {
        u8 aimResult;
        struct {
            u8 flag20_0 : 1;
            u8 : 7;
        };
    };
    u8 unknown21;
    u8 unknown22;
    u8 unknown23;
} Alllevels_Human_AimQuietlyAtTarget_Frame;
typedef char check_alllevels_human_aimquietlyattarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AimQuietlyAtTarget_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 duration;
    uptr target;
} Alllevels_Human_AimWeaponAtObject_Frame;
typedef char check_alllevels_human_aimweaponatobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AimWeaponAtObject_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 aimTime;
    v3 targetPosition;
} Alllevels_Human_AimWeaponAtPosition_Frame;
typedef char check_alllevels_human_aimweaponatposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AimWeaponAtPosition_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 hand;
    s32 item;
    union {
        u8 attachResultFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 flag1C_1 : 1;
            u8 : 6;
        };
    };
    u8 unknown1D;
    u8 unknown1E;
    u8 unknown1F;
} Alllevels_Human_AttachItemToHand_Frame;
typedef char check_alllevels_human_attachitemtohand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AttachItemToHand_Frame) == 0x20) ? 1 : -1];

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
    REF actor;
    REF item;
    union {
        u16 checkFlags;
        struct {
            u16 flag20_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown22;
    u8 unknown23;
} Alllevels_Human_AttachItemToLeftHand_Frame;
typedef char check_alllevels_human_attachitemtolefthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AttachItemToLeftHand_Frame) == 0x24) ? 1 : -1];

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
    REF actor;
    REF item;
    union {
        u16 checkFlags;
        struct {
            u16 flag20_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown22;
    u8 unknown23;
} Alllevels_Human_AttachItemToRightHand_Frame;
typedef char check_alllevels_human_attachitemtorighthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AttachItemToRightHand_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seat;
    u32 actor;
} Alllevels_Human_AttachToCarSeat_Frame;
typedef char check_alllevels_human_attachtocarseat_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AttachToCarSeat_Frame) == 0x1c) ? 1 : -1];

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
    f32 radius;
    eDirection coverDirection;
    v3 targetPos;
    sCover cover;
} Alllevels_Human_CheckCoverAtPosition_Frame;
typedef char check_alllevels_human_checkcoveratposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_CheckCoverAtPosition_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 pos;
    u8 unknown20[48];
} Alllevels_Human_CheckPerceptionDirection_Frame;
typedef char check_alllevels_human_checkperceptiondirection_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_CheckPerceptionDirection_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    eAttackStyle attackStyle;
    u8 resultFlags;
    u8 unknown19[3];
    REF threat;
    v3 threatPosition;
} Alllevels_Human_ChooseCoverOrAttack_Frame;
typedef char check_alllevels_human_choosecoverorattack_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ChooseCoverOrAttack_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
    u32 obj;
    f32 heightDifference;
    f32 clampedHeight;
    v3 actorPosition;
    v3 objectPosition;
    u16 chosenClip;
    u8 unknown3E[2];
} Alllevels_Human_ChoosePickUpAnimationByDistance_Frame;
typedef char check_alllevels_human_choosepickupanimationbydistance_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ChoosePickUpAnimationByDistance_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        u8 resultFlags;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 weaponIndex;
} Alllevels_Human_ChooseRandomProjectileWeapon_Frame;
typedef char check_alllevels_human_chooserandomprojectileweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ChooseRandomProjectileWeapon_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 checkInfection : 1;
            u8 clearAnim : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 biteLimit;
    s32 biteDelay;
    REF itemArg;
    s32 bitesTaken;
    s32 bitesRemaining;
    s32 totalBites;
    s32 waitSeconds;
    s32 keyframe;
    REF item;
} Alllevels_Human_ConsumeItem_Frame;
typedef char check_alllevels_human_consumeitem_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ConsumeItem_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_COPYACTORTOREFERENCE_ARGUMENTS
    f32 angletogeomdir;
} Alllevels_Human_CopyActorToReference_Frame;
typedef char check_alllevels_human_copyactortoreference_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_CopyActorToReference_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seat;
    u32 actor;
} Alllevels_Human_DetachFromCarSeat_Frame;
typedef char check_alllevels_human_detachfromcarseat_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_DetachFromCarSeat_Frame) == 0x1c) ? 1 : -1];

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
    REF actor;
    REF item;
    u8 flags;
    u8 unknown21[2];
    u8 unknown23;
} Alllevels_Human_DetachItemFromLeftHand_Frame;
typedef char check_alllevels_human_detachitemfromlefthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_DetachItemFromLeftHand_Frame) == 0x24) ? 1 : -1];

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
    REF actor;
    REF item;
    u8 flags;
    u8 unknown21[2];
    u8 unknown23;
} Alllevels_Human_DetachItemFromRightHand_Frame;
typedef char check_alllevels_human_detachitemfromrighthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_DetachItemFromRightHand_Frame) == 0x24) ? 1 : -1];

enum { DRAW_WEAPON_WAIT_FOR_LINK_ACTION = 0x1 };

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 waitForLinkAction : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad[3];
} Alllevels_Human_DrawWeapon_Frame;
typedef char check_alllevels_human_drawweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_DrawWeapon_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seatIndex;
    REF vehicle;
} Alllevels_Human_EnterCarSeat_Frame;
typedef char check_alllevels_human_entercarseat_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_EnterCarSeat_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF item;
    union {
        u32 callFlags;
        struct {
            u8 pickedUp : 1;
            u8 pickupSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF weaponTemplate;
} Alllevels_Human_EquipWeaponFromItem_Frame;
typedef char check_alllevels_human_equipweaponfromitem_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_EquipWeaponFromItem_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14;
    u8 unknown15[3];
} Alllevels_Human_F116_Frame;
typedef char check_alllevels_human_f116_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F116_Frame) == 0x18) ? 1 : -1];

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
    REF target;
} Alllevels_Human_F119_Frame;
typedef char check_alllevels_human_f119_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F119_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Human_F124_Frame;
typedef char check_alllevels_human_f124_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F124_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_F125_ARGUMENTS \
    REF weapon;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F125_ARGUMENTS
} Alllevels_Human_F125_Frame;
typedef char check_alllevels_human_f125_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F125_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF weapon;
} Alllevels_Human_F126_Frame;
typedef char check_alllevels_human_f126_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F126_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_F127_ARGUMENTS \
    REF weapon;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F127_ARGUMENTS
} Alllevels_Human_F127_Frame;
typedef char check_alllevels_human_f127_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F127_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_F130_ARGUMENTS \
    REF item;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F130_ARGUMENTS
} Alllevels_Human_F130_Frame;
typedef char check_alllevels_human_f130_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F130_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_F154_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u32 result : 1; \
            u32 : 31; \
        }; \
    };

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F154_ARGUMENTS
} Alllevels_Human_F154_Frame;
typedef char check_alllevels_human_f154_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F154_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_F155_ARGUMENTS \
    s32 warningLevel;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F155_ARGUMENTS
} Alllevels_Human_F155_Frame;
typedef char check_alllevels_human_f155_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F155_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 warningLevel;
} Alllevels_Human_F156_Frame;
typedef char check_alllevels_human_f156_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F156_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 activityRoll;
    f32 animationRoll;
    f32 chatterTime;
} Alllevels_Human_F19_Frame;
typedef char check_alllevels_human_f19_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F19_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_F62_ARGUMENTS
} Alllevels_Human_F62_Frame;
typedef char check_alllevels_human_f62_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F62_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_F68_ARGUMENTS
} Alllevels_Human_F68_Frame;
typedef char check_alllevels_human_f68_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F68_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
    anim clip;
    u8 unknown1A[2];
} Alllevels_Human_F79_Frame;
typedef char check_alllevels_human_f79_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_F79_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 warningLevel;
    REF target;
    union {
        u16 extraFlags;
        struct {
            u16 flag1C_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown1E;
    u8 unknown1F;
} Alllevels_Human_FaceTargetAndSpeak_Frame;
typedef char check_alllevels_human_facetargetandspeak_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FaceTargetAndSpeak_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sCover cover;
    f32 radius;
    REF threat;
    eDirection direction;
    sCover fallback;
} Alllevels_Human_FindBestCover_Frame;
typedef char check_alllevels_human_findbestcover_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FindBestCover_Frame) == 0x68) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 movementOptions;
    u8 unknown15[3];
    s32 points;
    f32 radius;
    v3 center;
    s32 posNr;
    s32 runResult;
    s32 walkResult;
    s32 searchPositionX;
    s32 searchPositionY;
    s32 searchPositionZ;
} Alllevels_Human_FindSearchPosition_Frame;
typedef char check_alllevels_human_findsearchposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FindSearchPosition_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 found : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 posture;
    REF checkMode;
    union {
        u32 checkFlags;
        struct {
            u8 sitGeomFound : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 isBarChair;
} Alllevels_Human_FindSitDownPosition_Frame;
typedef char check_alllevels_human_findsitdownposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FindSitDownPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 precision;
    f32 timeLeft;
    f32 chosenPrecision;
    f32 startPrecision;
} Alllevels_Human_FireWeaponAtPrecision_Frame;
typedef char check_alllevels_human_fireweaponatprecision_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FireWeaponAtPrecision_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 shotCount;
    f32 precision;
    s32 shotsFired;
    f32 chosenPrecision;
    f32 startPrecision;
} Alllevels_Human_FireWeaponWithPrecision_Frame;
typedef char check_alllevels_human_fireweaponwithprecision_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FireWeaponWithPrecision_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    s32 interestLevel;
} Alllevels_Human_ForwardPerceptionToTarget_Frame;
typedef char check_alllevels_human_forwardperceptiontotarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ForwardPerceptionToTarget_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_HUMAN_GETAIMDELAY_ARGUMENTS \
    f32 precision;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_GETAIMDELAY_ARGUMENTS
} Alllevels_Human_GetAimDelay_Frame;
typedef char check_alllevels_human_getaimdelay_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_GetAimDelay_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_HANDLEWEAPONPICKUP_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u8 flag : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF weapon;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_HANDLEWEAPONPICKUP_ARGUMENTS
    union {
        u32 extraFlags;
        struct {
            u8 flag1C_0 : 1;
            u8 pickedLeft : 1;
            u8 pickedRight : 1;
            u8 pickedUp : 1;
            u8 leftHandFree : 1;
            u8 smallWeapon : 1;
            u8 : 2;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF weaponTemplate;
    s32 moveResult;
    v3 weaponPos;
} Alllevels_Human_HandleWeaponPickup_Frame;
typedef char check_alllevels_human_handleweaponpickup_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HandleWeaponPickup_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        u8 optionFlags;
        struct {
            u8 flag : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} Alllevels_Human_HolsterWeapon_Frame;
typedef char check_alllevels_human_holsterweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HolsterWeapon_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 isPushed;
    u8 unknown15[3];
} Alllevels_Human_IsActorBeingPushed_Frame;
typedef char check_alllevels_human_isactorbeingpushed_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_IsActorBeingPushed_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 isVisible;
    u8 unknown15[3];
} Alllevels_Human_IsHitmanVisible_Frame;
typedef char check_alllevels_human_ishitmanvisible_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_IsHitmanVisible_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 validTarget;
    u8 unknown15[3];
    REF target;
} Alllevels_Human_IsObjectInFront_Frame;
typedef char check_alllevels_human_isobjectinfront_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_IsObjectInFront_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 fromLeft;
        struct {
            u8 fromLeft_0 : 1;
            u8 : 7;
        };
    };
    u8 unknown15[3];
    s32 sleepSeconds;
} Alllevels_Human_LieDown_Frame;
typedef char check_alllevels_human_liedown_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_LieDown_Frame) == 0x1c) ? 1 : -1];

typedef enum {
    eWeaponProfile_AimDelay4x = 0,
    eWeaponProfile_AimDelay2x = 1,
    eWeaponProfile_AimDelay1x = 2,
    eWeaponProfile_NoAimDelay = 3
} eWeaponProfile;

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        u8 optionFlags;
        struct {
            u8 enableRadio : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF weaponTemplate;
    u32 profile;
} Alllevels_Human_LoadWeaponSettings_Frame;
typedef char check_alllevels_human_loadweaponsettings_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_LoadWeaponSettings_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF actor;
    REF suit;
} Alllevels_Human_MakeActorVisible_Frame;
typedef char check_alllevels_human_makeactorvisible_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_MakeActorVisible_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 endTime;
    s32 moveResult;
    v3 position;
} Alllevels_Human_MoveToHidingPosition_Frame;
typedef char check_alllevels_human_movetohidingposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_MoveToHidingPosition_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 moveResult;
} Alllevels_Human_MoveToSitPositionAndSit_Frame;
typedef char check_alllevels_human_movetositpositionandsit_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_MoveToSitPositionAndSit_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 pickedUp : 1;
            u8 : 7;
            u8 useRegularDrinkAnimation : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 pickedUpByte;
            u8 drinkAnimByte;
            u8 frameFlagsPad2;
            u8 frameFlagsPad3;
        };
    };
    REF item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
    u16 clip;
    u8 unknown26[2];
} Alllevels_Human_PickUpDrinkWithLeftHand_Frame;
typedef char check_alllevels_human_pickupdrinkwithlefthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpDrinkWithLeftHand_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 pickedUp;
    u8 unknown15[3];
    u32 item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} Alllevels_Human_PickUpItemLeftHand100Animation_Frame;
typedef char check_alllevels_human_pickupitemlefthand100animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemLeftHand100Animation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 pickedUp;
    u8 unknown15[3];
    u32 item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} Alllevels_Human_PickUpItemLeftHand120Animation_Frame;
typedef char check_alllevels_human_pickupitemlefthand120animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemLeftHand120Animation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 pickedUp;
    u8 unknown15[3];
    u32 item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} Alllevels_Human_PickUpItemLeftHand75Animation_Frame;
typedef char check_alllevels_human_pickupitemlefthand75animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemLeftHand75Animation_Frame) == 0x24) ? 1 : -1];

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
    s32 item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame;
typedef char check_alllevels_human_pickupitemlefthanddefaultanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemLeftHandDefaultAnimation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 pickedUp;
    u8 unknown15[3];
    u32 item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} Alllevels_Human_PickUpItemRightHand100Animation_Frame;
typedef char check_alllevels_human_pickupitemrighthand100animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemRightHand100Animation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 pickedUp;
    u8 unknown15[3];
    u32 item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} Alllevels_Human_PickUpItemRightHand120Animation_Frame;
typedef char check_alllevels_human_pickupitemrighthand120animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemRightHand120Animation_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 pickedUp;
    u8 unknown15[3];
    u32 item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} Alllevels_Human_PickUpItemRightHand75Animation_Frame;
typedef char check_alllevels_human_pickupitemrighthand75animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemRightHand75Animation_Frame) == 0x24) ? 1 : -1];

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
    REF item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
} Alllevels_Human_PickUpItemRightHandDefaultAnimation_Frame;
typedef char check_alllevels_human_pickupitemrighthanddefaultanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemRightHandDefaultAnimation_Frame) == 0x24) ? 1 : -1];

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
    REF item;
    f32 metakeyframenr;
    u16 chosenClip;
    u16 clip;
} Alllevels_Human_PickUpItemWithDistanceAnimation_Frame;
typedef char check_alllevels_human_pickupitemwithdistanceanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemWithDistanceAnimation_Frame) == 0x24) ? 1 : -1];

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
    REF weapon;
    f32 metakeyframenr;
    u16 chosenClip;
    u16 clip;
} Alllevels_Human_PickUpItemWithDistanceAnimationDirect_Frame;
typedef char check_alllevels_human_pickupitemwithdistanceanimationdirect_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemWithDistanceAnimationDirect_Frame) == 0x24) ? 1 : -1];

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
    uptr item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 pickedUpMedium : 1;
            u8 pickedUpHigh : 1;
            u8 pickUpResult : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 heightDifference;
    f32 clampedHeight;
    v3 actorPosition;
    v3 objectPosition;
} Alllevels_Human_PickUpItemWithLeftHand_Frame;
typedef char check_alllevels_human_pickupitemwithlefthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemWithLeftHand_Frame) == 0x40) ? 1 : -1];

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
    REF item;
    union {
        u32 pickUpFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 pickedUpMedium : 1;
            u8 pickedUpHigh : 1;
            u8 pickUpResult : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 heightDifference;
    f32 clampedHeight;
    v3 actorPosition;
    v3 objectPosition;
} Alllevels_Human_PickUpItemWithRightHand_Frame;
typedef char check_alllevels_human_pickupitemwithrighthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PickUpItemWithRightHand_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF glass;
    f32 measuredHeight;
    f32 reachHeight;
    u8 unknown20[12];
} Alllevels_Human_PlaceLeftHandItem_Frame;
typedef char check_alllevels_human_placelefthanditem_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItem_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 metakeyframenr;
    v3 collisionPoint;
} Alllevels_Human_PlaceLeftHandItem100Animation_Frame;
typedef char check_alllevels_human_placelefthanditem100animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItem100Animation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 metakeyframenr;
    v3 collisionPoint;
} Alllevels_Human_PlaceLeftHandItem120Animation_Frame;
typedef char check_alllevels_human_placelefthanditem120animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItem120Animation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF item;
    s32 metakeyframenr;
    v3 collisionPoint;
} Alllevels_Human_PlaceLeftHandItem75Animation_Frame;
typedef char check_alllevels_human_placelefthanditem75animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItem75Animation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF destination;
    f32 heightDifference;
    f32 reachHeight;
    u8 unknown28[4];
    f32 y;
    u8 unknown30[8];
    f32 y2;
    u8 unknown3C[4];
} Alllevels_Human_PlaceLeftHandItemAtObject_Frame;
typedef char check_alllevels_human_placelefthanditematobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItemAtObject_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceLeftHandItemAtObject100Animation_Frame;
typedef char check_alllevels_human_placelefthanditematobject100animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItemAtObject100Animation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceLeftHandItemAtObject120Animation_Frame;
typedef char check_alllevels_human_placelefthanditematobject120animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItemAtObject120Animation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceLeftHandItemAtObject75Animation_Frame;
typedef char check_alllevels_human_placelefthanditematobject75animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItemAtObject75Animation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_Frame;
typedef char check_alllevels_human_placelefthanditematobjectdefaultanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItemAtObjectDefaultAnimation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 setDirection;
    u8 unknown15[3];
    u32 item;
    v3 direction;
    f32 x;
    f32 y;
    f32 z;
    u8 detached;
    u8 unknown35[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceLeftHandItemAtPose_Frame;
typedef char check_alllevels_human_placelefthanditematpose_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItemAtPose_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 paintItem;
    s32 metakeyframenr;
    v3 collisionPoint;
} Alllevels_Human_PlaceLeftHandItemDefaultAnimation_Frame;
typedef char check_alllevels_human_placelefthanditemdefaultanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceLeftHandItemDefaultAnimation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF waypoint;
    f32 measuredHeight;
    f32 reachHeight;
    u8 unknown20[12];
} Alllevels_Human_PlaceRightHandItem_Frame;
typedef char check_alllevels_human_placerighthanditem_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItem_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 metakeyframenr;
    v3 collisionPoint;
} Alllevels_Human_PlaceRightHandItem100Animation_Frame;
typedef char check_alllevels_human_placerighthanditem100animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItem100Animation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 metakeyframenr;
    v3 collisionPoint;
} Alllevels_Human_PlaceRightHandItem120Animation_Frame;
typedef char check_alllevels_human_placerighthanditem120animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItem120Animation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    s32 metakeyframenr;
    v3 collisionPoint;
} Alllevels_Human_PlaceRightHandItem75Animation_Frame;
typedef char check_alllevels_human_placerighthanditem75animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItem75Animation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF spot;
    f32 heightDifference;
    f32 reachHeight;
    u8 unknown28[4];
    f32 y;
    u8 unknown30[8];
    f32 y2;
    u8 unknown3C[4];
} Alllevels_Human_PlaceRightHandItemAtObject_Frame;
typedef char check_alllevels_human_placerighthanditematobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItemAtObject_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceRightHandItemAtObject100Animation_Frame;
typedef char check_alllevels_human_placerighthanditematobject100animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItemAtObject100Animation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceRightHandItemAtObject120Animation_Frame;
typedef char check_alllevels_human_placerighthanditematobject120animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItemAtObject120Animation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceRightHandItemAtObject75Animation_Frame;
typedef char check_alllevels_human_placerighthanditematobject75animation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItemAtObject75Animation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyDirection : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF dropPoint;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u32 itemObject;
} Alllevels_Human_PlaceRightHandItemAtObjectDefaultAnimation_Frame;
typedef char check_alllevels_human_placerighthanditematobjectdefaultanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItemAtObjectDefaultAnimation_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF crateTarget;
    s32 metakeyframenr;
    v3 collisionPoint;
} Alllevels_Human_PlaceRightHandItemDefaultAnimation_Frame;
typedef char check_alllevels_human_placerighthanditemdefaultanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaceRightHandItemDefaultAnimation_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 played;
    s32 playbackMode;
    anim clip;
    u8 unknown1E[2];
} Alllevels_Human_PlayAnimationIfAllowed_Frame;
typedef char check_alllevels_human_playanimationifallowed_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayAnimationIfAllowed_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
    anim clip;
    u8 unknown1A[2];
} Alllevels_Human_PlayRandomTalkGesture_Frame;
typedef char check_alllevels_human_playrandomtalkgesture_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayRandomTalkGesture_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seatIndex;
} Alllevels_Human_PlaySeatEnterAnimation_Frame;
typedef char check_alllevels_human_playseatenteranimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaySeatEnterAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seatIndex;
} Alllevels_Human_PlaySeatExitAnimation_Frame;
typedef char check_alllevels_human_playseatexitanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaySeatExitAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        sptr duration;
        struct {
            u8 enable : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 endTime;
    f32 tension;
} Alllevels_Human_PlayStandAnimationByTension_Frame;
typedef char check_alllevels_human_playstandanimationbytension_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayStandAnimationByTension_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 metakeyframenr;
} Alllevels_Human_PressButton_Frame;
typedef char check_alllevels_human_pressbutton_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PressButton_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 metakeyframenr;
} Alllevels_Human_PushButtonWithLeftHand_Frame;
typedef char check_alllevels_human_pushbuttonwithlefthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PushButtonWithLeftHand_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 copyOrientation : 1;
            u8 useRegularDrinkAnimation : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF item;
    REF placement;
    u8 detached;
    u8 unknown21[3];
    s32 metakeyframenr;
    u16 clip;
    u8 unknown2A[2];
    u32 itemObject;
} Alllevels_Human_PutDownDrinkFromLeftHand_Frame;
typedef char check_alllevels_human_putdowndrinkfromlefthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PutDownDrinkFromLeftHand_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 specialBarAmbientAnim;
    u16 specialBarGetUpAnim;
    u16 specialBarSitDownAnim;
    u16 weaponShootPoseGunAnim;
    u16 weaponShootPoseGun02Anim;
    u16 weaponShootPoseGunKneelAnim;
    u16 weaponShootPoseRifleAnim;
    u16 weaponShootPoseRifleKneelAnim;
    u16 movementWalkLeftAnim;
    u16 coverCoverWalkLeftAnim;
    u16 coverBlindfireRifleRightAnim;
    u16 movementWalkBackwardsAnim;
    u16 aiJumpBackAnim;
    u16 upperBodyShrugShoulderAnim;
    u16 upperBodyHeadsetAnim;
    u16 patrolUBStandGuardAnim;
    u16 movementAmbientStandTenseAnim;
    u16 movementAmbientStandAlertAnim;
    u16 movementAmbientStandScaredAltAnim;
    u16 upperBodyHeadLookAnim;
    u16 movementAmbientStandRelaxedAnim;
    u16 ambient02SpotBodyKneelAnim;
    u16 upperBodyLookLeftRightAnim;
    u16 upperBodyLookWatchAnim;
    u16 upperBodyCoughAnim;
    u16 turnLeft180Anim;
    u16 turnLeft180QuickAnim;
    u16 turnLeft135Anim;
    u16 turnLeft135QuickAnim;
    u16 turnLeft90QuickAnim;
    u16 turnLeft90Anim;
    u16 expressionsFacialPainAnim;
    u16 turnLeft45Anim;
    u16 dieNearDeathFall01Anim;
    u16 eatDrinkUBStandEatAnim;
    u16 eatDrinkUBStandDrinkAnim;
    u16 sitSitDownFrontAnim;
    u16 sitSitDownLeftAnim;
    u16 sitSitRelaxedAnim;
    u16 sitGetUpFrontAnim;
    u16 sitGetUpLeftAnim;
    u16 sitGetUpFrontFastAnim;
    u16 talkListenTalk01Anim;
    u16 sitGetUpLeftFastAnim;
    u16 sitSitPullChairAnim;
    u16 sitSitPushChairAnim;
    u16 sitSitRelaxedStartAnim;
    u16 sitSitRelaxedLeanAnim;
    u16 sitSitRelaxedStopAnim;
    u16 ambient02SleepLieDownAnim;
    u16 ambient02SleepAnim;
    u16 ambient02SleepGetUpAnim;
    u16 upperBodyYawnAnim;
    u16 talkListenTalk02Anim;
    u16 ambient02SleepStandUpAnim;
    u16 movementAmbientStandSedatedAnim;
    u16 sitSitSedatedAnim;
    u16 sitSitSedatedFallAnim;
    u16 upperBodySedatedAnim;
    u16 heroGenericPushButtonLeftAnim;
    u16 movementAmbientStandScaredAnim;
    u16 crouchRiseHideCrouchDownAnim;
    u16 crouchRiseHideCrouchCycleAnim;
    u16 crouchRiseHideCrouchUpAnim;
    u16 talkListenTalk04Anim;
    u16 aiSurrenderAnim;
    u16 aiSurrenderCrouchAnim;
    u16 aiPointDirectionAnim;
    u16 aiDenyAccess01AltAnim;
    u16 aiDenyAccess02Anim;
    u16 aiDenyAccess03Anim;
    u16 aiDenyAccess04Anim;
    u16 crouchRiseFromStomachAnim;
    u16 crouchRiseFromStomachFastAnim;
    u16 crouchRiseFromBackAnim;
    u16 talkListenListen01Anim;
    u16 crouchRiseFromBackFastAnim;
    u16 dieNearDeathFall01AltAnim;
    u16 dieNearDeathFall02Anim;
    u16 dieNearDeathAmbient01Anim;
    u16 dieNearDeathAmbient02Anim;
    u16 upperBodyGrumbleAnim;
    u16 upperBodyScratchHeadAnim;
    u16 weaponPullGunLeftAnim;
    u16 weaponPutGunLeftAnim;
    u16 movementAmbientChangeClothesAnim;
    u16 talkListenListen02Anim;
    u16 ambient02StartleAnim;
    u16 friskSearchSearchAnim;
    u16 friskSearchSearchOKShortAnim;
    u16 aiDenyAccess01Anim;
    u16 ambient02UBGreeting02Anim;
    u16 pickPutPutSuitcaseOnGroundAnim;
    u16 movementRunBarrelrollAnim;
    u16 hitUBHitTorsoAnim;
    u16 talkListenListen04Anim;
} Alllevels_Human_RegisterAnimations_Frame;
typedef char check_alllevels_human_registeranimations_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RegisterAnimations_Frame) == 0xd4) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 channel;
} Alllevels_Human_RegisterRadioChannel_Frame;
typedef char check_alllevels_human_registerradiochannel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RegisterRadioChannel_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_REPORTCORPSEVISIBLE_ARGUMENTS \
    REF body;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_REPORTCORPSEVISIBLE_ARGUMENTS
    eInterestlevel level;
    f32 x;
    f32 y;
    f32 z;
    ePerceptionType event;
} Alllevels_Human_ReportCorpseVisible_Frame;
typedef char check_alllevels_human_reportcorpsevisible_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReportCorpseVisible_Frame) == 0x2c) ? 1 : -1];

#define ALLLEVELS_HUMAN_REPORTDEADBODY_ARGUMENTS \
    REF body;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_REPORTDEADBODY_ARGUMENTS
    eInterestlevel level;
    f32 x;
    f32 y;
    f32 z;
    ePerceptionType event;
} Alllevels_Human_ReportDeadBody_Frame;
typedef char check_alllevels_human_reportdeadbody_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReportDeadBody_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 reservedSeat;
    s32 seatIndex;
} Alllevels_Human_ReserveCarSeat_Frame;
typedef char check_alllevels_human_reservecarseat_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReserveCarSeat_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    uptr vehicle;
    s32 reservedSeat;
    s32 seatIndex;
    u32 carScript;
} Alllevels_Human_ReserveCarSeatAndEnter_Frame;
typedef char check_alllevels_human_reservecarseatandenter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReserveCarSeatAndEnter_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facedBefore : 1;
            u8 flag14_1 : 1;
            u8 facedAfter : 1;
            u8 backedAway : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 walkResult;
    s32 jumpResult;
} Alllevels_Human_RetreatFromTarget_Frame;
typedef char check_alllevels_human_retreatfromtarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RetreatFromTarget_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF item;
    u8 resultFlags;
    u8 unknown19[3];
    v3 itemPosition;
} Alllevels_Human_RetrieveItem_Frame;
typedef char check_alllevels_human_retrieveitem_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RetrieveItem_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 playedGesture : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 animationRoll;
    f32 activityRoll;
    f32 chatterTime;
} Alllevels_Human_RunIdleBehaviour_Frame;
typedef char check_alllevels_human_runidlebehaviour_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RunIdleBehaviour_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 running : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    v3 pos;
    s32 coverIndexes;
    u8 unknown28[20];
    s32 coverindexesaroundpos;
    s32 coverIndex;
    s32 runResult;
    s32 targetPosX;
    s32 targetPosY;
    s32 targetPosZ;
} Alllevels_Human_SearchAroundCovers_Frame;
typedef char check_alllevels_human_searcharoundcovers_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SearchAroundCovers_Frame) == 0x54) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 profile;
    union {
        eWeaponType weaponType;
        s32 weaponTypeCode;
    };
} Alllevels_Human_SetAimDelayScaleForProfile_Frame;
typedef char check_alllevels_human_setaimdelayscaleforprofile_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetAimDelayScaleForProfile_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Human_SetRandomAggressiveMood_Frame;
typedef char check_alllevels_human_setrandomaggressivemood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomAggressiveMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 moodRoll;
} Alllevels_Human_SetRandomAngryMood_Frame;
typedef char check_alllevels_human_setrandomangrymood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomAngryMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} Alllevels_Human_SetRandomAnxiousMood_Frame;
typedef char check_alllevels_human_setrandomanxiousmood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomAnxiousMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 moodRoll;
} Alllevels_Human_SetRandomDistressedMood_Frame;
typedef char check_alllevels_human_setrandomdistressedmood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomDistressedMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
} Alllevels_Human_SetRandomFriendlyMood_Frame;
typedef char check_alllevels_human_setrandomfriendlymood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomFriendlyMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Human_SetRandomHappyMood_Frame;
typedef char check_alllevels_human_setrandomhappymood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomHappyMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Human_SetRandomIrritatedMood_Frame;
typedef char check_alllevels_human_setrandomirritatedmood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomIrritatedMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 bias;
    f32 roll;
} Alllevels_Human_SetRandomMood_Frame;
typedef char check_alllevels_human_setrandommood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomMood_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Human_SetRandomPuzzledMood_Frame;
typedef char check_alllevels_human_setrandompuzzledmood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomPuzzledMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 randomValue;
} Alllevels_Human_SetRandomUpsetMood_Frame;
typedef char check_alllevels_human_setrandomupsetmood_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetRandomUpsetMood_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim getUp;
    anim getUpFast;
    anim optionalClipA;
    anim afterSitDown;
    anim sitDown;
    u8 unknown1E[2];
} Alllevels_Human_SetSitAnimations_Frame;
typedef char check_alllevels_human_setsitanimations_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SetSitAnimations_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sCover cover;
    f32 roll;
} Alllevels_Human_ShootFromPose_Frame;
typedef char check_alllevels_human_shootfrompose_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ShootFromPose_Frame) == 0x3c) ? 1 : -1];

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
    eDirection direction;
    union {
        u32 extraFlags;
        struct {
            u8 stepPlayed : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 leftResult;
    s32 rightResult;
} Alllevels_Human_SideStep_Frame;
typedef char check_alllevels_human_sidestep_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SideStep_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 sitting : 1;
            u8 : 7;
            u8 staySeated : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 sittingByte;
            u8 staySeatedByte;
            u8 frameFlagsPad2;
            u8 frameFlagsPad3;
        };
    };
    s32 postureArg;
    s32 duration;
    u8 seatFlags;
    u8 unknown21[3];
    s32 previousBodyPosition;
} Alllevels_Human_SitDown_Frame;
typedef char check_alllevels_human_sitdown_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SitDown_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 staySeated : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 bodyPosition;
    s32 duration;
    REF usePoint;
    union {
        u32 optionFlags;
        struct {
            u8 maySit : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 previousBodyPosition;
} Alllevels_Human_SitDownWithAnimations_Frame;
typedef char check_alllevels_human_sitdownwithanimations_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SitDownWithAnimations_Frame) == 0x2c) ? 1 : -1];

#define ALLLEVELS_HUMAN_SPEAKSEECORPSE_ARGUMENTS \
    REF body;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_SPEAKSEECORPSE_ARGUMENTS
} Alllevels_Human_SpeakSeeCorpse_Frame;
typedef char check_alllevels_human_speakseecorpse_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SpeakSeeCorpse_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 biteLimit;
    s32 bites;
    REF item;
} Alllevels_Human_StartEatingBites_Frame;
typedef char check_alllevels_human_starteatingbites_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_StartEatingBites_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 radius;
} Alllevels_Human_StopMovingAtDistance_Frame;
typedef char check_alllevels_human_stopmovingatdistance_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_StopMovingAtDistance_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    v3 targetPos;
    s32 lastCoverId;
    sCover coverResult;
    s32 moveResult1;
    s32 moveResult2;
    s32 moveResult3;
    s32 moveResultEasy;
    s32 moveResultNormal;
    s32 moveResultHard1;
    s32 moveResultHard2;
} Alllevels_Human_TakePositionInCover_Frame;
typedef char check_alllevels_human_takepositionincover_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_TakePositionInCover_Frame) == 0x64) ? 1 : -1];

#define ALLLEVELS_HUMAN_TURNBYANGLE_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u8 quick : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    f32 angleArg;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_TURNBYANGLE_ARGUMENTS
    f32 quickSpeed;
    f32 angle;
    v3 dir;
    v3 pos;
    f32 x;
    f32 y;
    f32 z;
} Alllevels_Human_TurnByAngle_Frame;
typedef char check_alllevels_human_turnbyangle_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_TurnByAngle_Frame) == 0x48) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 quickTurn : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 resultByte;
            u8 quickTurnByte;
            u8 frameFlagsPad2;
            u8 frameFlagsPad3;
        };
    };
    f32 angleTolerance;
    v3 direction;
    f32 angletodir;
} Alllevels_Human_TurnToFaceDirection_Frame;
typedef char check_alllevels_human_turntofacedirection_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_TurnToFaceDirection_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    u8 beforeTargetStatus[0x28];
    union {
        u32 flags;
        struct {
            u32 : 1;
            u32 matches : 1;
            u32 : 30;
        } bits;
    } targetStatus;
    REF door;
    v3 doorCorner;
} Alllevels_Human_AimTrackingState;
typedef char check_alllevels_human_aim_tracking_state_size[sizeof(Alllevels_Human_AimTrackingState) == 0x3c ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 targetFlags;
    u8 unknown15[3];
    f32 targetAngle;
} Alllevels_Human_UpdateAimAtTarget_Frame;
typedef char check_alllevels_human_updateaimattarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_UpdateAimAtTarget_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
    u32 hitmanElevator;
    u32 actorElevator;
} Alllevels_Human_UpdateAimCooldownByWeapon_Frame;
typedef char check_alllevels_human_updateaimcooldownbyweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_UpdateAimCooldownByWeapon_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14;
    u8 unknown15[3];
    f32 approachDistance;
    REF waypoints;
    u8 flags;
    u8 unknown21[3];
    s32 waypointIndex;
    u8 unknown28[4];
    REF activeWaypoints;
} Alllevels_Human_WalkPatrolRoute_Frame;
typedef char check_alllevels_human_walkpatrolroute_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WalkPatrolRoute_Frame) == 0x30) ? 1 : -1];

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
    REF item;
    union {
        u32 extraFlags;
        struct {
            u8 pickedUpAfterApproach : 1;
            u8 pickedUpNearby : 1;
            u8 flag1C_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distancetoobject;
    REF owner;
    u8 unknown28[4];
} Alllevels_Human_WalkToAndPickUpItemWithLeftHand_Frame;
typedef char check_alllevels_human_walktoandpickupitemwithlefthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WalkToAndPickUpItemWithLeftHand_Frame) == 0x2c) ? 1 : -1];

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
    REF item;
    union {
        u32 extraFlags;
        struct {
            u8 pickedUpAfterApproach : 1;
            u8 pickedUpNearby : 1;
            u8 flag1C_2 : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 distancetoobject;
    REF owner;
    u8 unknown28[4];
} Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame;
typedef char check_alllevels_human_walktoandpickupitemwithrighthand_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WalkToAndPickUpItemWithRightHand_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 switchOn : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF lightSwitch;
    u8 turnResult;
    u8 unknown1D[3];
    s32 walkResult;
} Alllevels_Human_WalkToAndToggleLightSwitch_Frame;
typedef char check_alllevels_human_walktoandtogglelightswitch_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WalkToAndToggleLightSwitch_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sCover cover;
    s32 animMode;
    f32 halfDuration;
    f32 targetDistance;
    f32 fullDuration;
    f32 stepDistance;
    anim clip;
    v3 actorPos;
    v3 targetDir;
    v3 stepPos;
    v3 targetPos;
} Alllevels_Human_WalkToCoverPosition_Frame;
typedef char check_alllevels_human_walktocoverposition_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WalkToCoverPosition_Frame) == 0x80) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seat;
} Alllevels_Human_root_enter_Frame;
typedef char check_alllevels_human_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_root_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 aimResult;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Human_AimWhileInCoverState_run_Frame;
typedef char check_alllevels_human_aimwhileincoverstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AimWhileInCoverState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstMoveResult;
    s32 retryMoveResult;
} Alllevels_Human_RunToCoverState_run_Frame;
typedef char check_alllevels_human_runtocoverstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RunToCoverState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 aimResult;
    u8 unknown15[3];
    sCover candidate;
} Alllevels_Human_FindCoverState_run_Frame;
typedef char check_alllevels_human_findcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FindCoverState_run_Frame) == 0x3c) ? 1 : -1];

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
    f32 distancetoobject;
} Alllevels_Human_AttackHumanShieldState_run_Frame;
typedef char check_alllevels_human_attackhumanshieldstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AttackHumanShieldState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 r0 : 1;
            u8 r1 : 1;
            u8 r2 : 1;
            u8 r3 : 1;
            u8 r4 : 1;
            u8 flankFound : 1;
            u8 : 2;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 flanking;
    f32 distancetoobject;
    SC_POINTER_TYPED_WORD(void *)savedResult;
    v3 flankPosition;
} Alllevels_Human_FlankTargetState_run_Frame;
typedef char check_alllevels_human_flanktargetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FlankTargetState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 flag14_3 : 1;
            u8 flag14_4 : 1;
            u8 flag14_5 : 1;
            u8 flag14_6 : 1;
            u8 flag14_7 : 1;
            u8 flag14_8 : 1;
            u8 flag14_9 : 1;
            u8 flag14_10 : 1;
            u8 time : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 angleToTarget;
    f32 hitmanMoveDist;
    f32 distToTarget;
    f32 expireTime;
    REF hitmanElevator;
    REF selfElevator;
    s32 closetResult;
    s32 cancelResult;
    REF targetCopy;
    v3 unknown3C;
    u8 unknown48[12];
} Alllevels_Human_HuntTargetState_run_Frame;
typedef char check_alllevels_human_hunttargetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HuntTargetState_run_Frame) == 0x54) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 actionFlags;
    u8 unknown15[3];
    u32 firstMoveResult;
    u32 reachableMoveResult;
    u32 secondMoveResult;
    u32 secondReachableResult;
    u32 currentMoveResult;
    v3 firstReachablePos;
    v3 secondReachablePos;
} Alllevels_Human_SearchForTargetState_run_Frame;
typedef char check_alllevels_human_searchfortargetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SearchForTargetState_run_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad[3];
    f32 stopDistance;
    f32 cross;
    s32 runResult;
    s32 walkResult;
    SC_POINTER_TYPED_WORD(const FUNCTIONCONTROLLER *)sideStepDirection;
    v3 hitmanPosition;
    f32 x;
    u8 unknown3C[4];
    f32 z;
    f32 x2;
    f32 y;
    f32 z2;
    const FUNCTIONCONTROLLER *destinationX;
    const FUNCTIONCONTROLLER *destinationY;
    s32 destinationZ;
} Alllevels_Human_ChaseAndFireState_run_Frame;
typedef char check_alllevels_human_chaseandfirestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ChaseAndFireState_run_Frame) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 shotResult : 1;
            u8 coverResult : 1;
            u8 turnResult : 1;
            u8 shieldResult : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 shootChance;
    REF shieldTarget;
    REF targetCopy;
    eCharacterType shieldCharType;
    v3 targetPos;
} Alllevels_Human_AttackTargetState_run_Frame;
typedef char check_alllevels_human_attacktargetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AttackTargetState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} Alllevels_Human_StandbyForFightState_run_Frame;
typedef char check_alllevels_human_standbyforfightstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_StandbyForFightState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 deadline;
} Alllevels_Human_StandDownState_run_Frame;
typedef char check_alllevels_human_standdownstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_StandDownState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        u8 resultFlags;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF weapon;
    u8 checks;
    u8 unknown1D[3];
    f32 angleToHitman;
    REF weaponTemplate;
    eWeaponType weaponType;
} Alllevels_Human_state26_F166_Frame;
typedef char check_alllevels_human_state26_f166_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_state26_F166_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 endTime;
    union {
        u32 callFlags;
        struct {
            u8 crouchAttack : 1;
            u8 crouchFoundWeapon : 1;
            u8 crouchGrabWeapon : 1;
            u8 surrenderAttack : 1;
            u8 surrenderFoundWeapon : 1;
            u8 surrenderGrabWeapon : 1;
            u8 : 2;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 moveResult;
    v3 position;
} Alllevels_Human_state26_F167_Frame;
typedef char check_alllevels_human_state26_f167_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_state26_F167_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 facingPartner : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} Alllevels_Human_DialogueState_run_Frame;
typedef char check_alllevels_human_dialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_DialogueState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} Alllevels_Human_ShoutForHelpState_run_Frame;
typedef char check_alllevels_human_shoutforhelpstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ShoutForHelpState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 targetCheckResult : 1;
            u8 visionCheckResult : 1;
            u8 engageTurnResult : 1;
            u8 fireResult : 1;
            u8 strafeLeftResult : 1;
            u8 strafeRightResult : 1;
            u8 retreatResult : 1;
            u8 sideStrafeRightResult : 1;
            u8 sideStrafeLeftResult : 1;
            u8 initialTurnResult : 1;
            u8 initialVisionResult : 1;
            u8 shotSucceeded : 1;
            u8 firingActive : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 targetDist;
    f32 stopDist;
    s32 moveResult;
    f32 x;
    u8 unknown28[8];
} Alllevels_Human_EngageTargetState_run_Frame;
typedef char check_alllevels_human_engagetargetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_EngageTargetState_run_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Human_FleeFromThreatState_enter_Frame;
typedef char check_alllevels_human_fleefromthreatstate_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FleeFromThreatState_enter_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult0;
    REF closestActor;
    REF waypoint;
    sCover coverResult;
    s32 coverMoveResult;
    s32 waypointMoveResult;
    v3 actorPos;
    v3 destPos;
    v3 targetPos;
    v3 fleeDirection;
} Alllevels_Human_HideFromThreatState_run_Frame;
typedef char check_alllevels_human_hidefromthreatstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HideFromThreatState_run_Frame) == 0x7c) ? 1 : -1];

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
    REF weaponTemplate;
    s32 approachResult;
} Alllevels_Human_GrabWeaponState_run_Frame;
typedef char check_alllevels_human_grabweaponstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_GrabWeaponState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    sCover cover;
} Alllevels_Human_RunToHidingCoverState_enter_Frame;
typedef char check_alllevels_human_runtohidingcoverstate_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RunToHidingCoverState_enter_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
} Alllevels_Human_RunToHidingCoverState_run_Frame;
typedef char check_alllevels_human_runtohidingcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RunToHidingCoverState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingInterestObject : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 approachResult;
} Alllevels_Human_RunToHelperState_run_Frame;
typedef char check_alllevels_human_runtohelperstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RunToHelperState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 wasAimingWeapon : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 time;
} Alllevels_Human_RepositionAndFireState_F161_Frame;
typedef char check_alllevels_human_repositionandfirestate_f161_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RepositionAndFireState_F161_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
} Alllevels_Human_RepositionAndFireState_F162_Frame;
typedef char check_alllevels_human_repositionandfirestate_f162_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RepositionAndFireState_F162_Frame) == 0x18) ? 1 : -1];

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
    union {
        u8 callFlags;
        struct {
            u8 turnedToTarget : 1;
            u8 playedMove : 1;
            u8 : 6;
        };
    };
    u8 callFlagsPad[3];
    s32 playedFirst;
    s32 playedSecond;
    s32 playedThird;
    s32 playedFourth;
    f32 roll;
} Alllevels_Human_RepositionAndFireState_F163_Frame;

enum {
    REPOSITION_CALL_FLAG_TURNED = 0x1,
    REPOSITION_CALL_FLAG_PLAYED_MOVE = 0x2
};
typedef char check_alllevels_human_repositionandfirestate_f163_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RepositionAndFireState_F163_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    union {
        u8 turnResult;
        struct {
            u8 flag18_0 : 1;
            u8 : 7;
        };
    };
    u8 unknown19;
    u8 unknown1A;
    u8 unknown1B;
} Alllevels_Human_RepositionAndFireState_F164_Frame;
typedef char check_alllevels_human_repositionandfirestate_f164_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RepositionAndFireState_F164_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    s32 runResult;
} Alllevels_Human_RepositionAndFireState_run_Frame;
typedef char check_alllevels_human_repositionandfirestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RepositionAndFireState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF seatPose;
    REF approachWaypoint;
    s32 alternateApproachResult;
    s32 approachResult;
} Alllevels_Human_WalkToCarState_run_Frame;
typedef char check_alllevels_human_walktocarstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WalkToCarState_run_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF exitResult;
    REF exitPlacement;
} Alllevels_Human_ExitCarState_run_Frame;
typedef char check_alllevels_human_exitcarstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ExitCarState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingBed : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[4];
} Alllevels_Human_LieDownState_run_Frame;
typedef char check_alllevels_human_liedownstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_LieDownState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 fallPlayed;
    f32 painRoll;
} Alllevels_Human_NearDeathState_run_Frame;
typedef char check_alllevels_human_neardeathstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_NearDeathState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} Alllevels_Human_ApproachHidingClosetState_run_Frame;
typedef char check_alllevels_human_approachhidingclosetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ApproachHidingClosetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 moveResult;
} Alllevels_Human_WalkToSuitcasePlaceState_run_Frame;
typedef char check_alllevels_human_walktosuitcaseplacestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WalkToSuitcasePlaceState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 moanDelay;
    u8 unknown18[4];
    REF guard;
} Alllevels_Human_UnconsciousState_run_Frame;
typedef char check_alllevels_human_unconsciousstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_UnconsciousState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 facingSwitch : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} Alllevels_Human_ReactToLightSwitchChangedState_run_Frame;
typedef char check_alllevels_human_reacttolightswitchchangedstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReactToLightSwitchChangedState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Human_PunchTargetState_run_Frame;
typedef char check_alllevels_human_punchtargetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PunchTargetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResult;
        struct {
            u8 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 unknown15;
    u8 unknown16;
    u8 unknown17;
} Alllevels_Human_KillHitmanInClosetState_run_Frame;
typedef char check_alllevels_human_killhitmaninclosetstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_KillHitmanInClosetState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
} Alllevels_Human_FollowHitmanCarryingBoxState_run_Frame;
typedef char check_alllevels_human_followhitmancarryingboxstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FollowHitmanCarryingBoxState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 pollCount;
} Alllevels_Human_RagdollWaitState_run_Frame;
typedef char check_alllevels_human_ragdollwaitstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RagdollWaitState_run_Frame) == 0x18) ? 1 : -1];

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
} Alllevels_Human_AimAndShootState_run_Frame;
typedef char check_alllevels_human_aimandshootstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AimAndShootState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 result;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Human_ShootFromCoverState_run_Frame;
typedef char check_alllevels_human_shootfromcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ShootFromCoverState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 flag14_0 : 1;
            u16 : 15;
        };
    };
    u8 unknown16;
    u8 unknown17;
} Alllevels_Human_BlindFireFromCoverState_run_Frame;
typedef char check_alllevels_human_blindfirefromcoverstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_BlindFireFromCoverState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
} Alllevels_Human_PlayUnlockedAnimationSegment_Frame;
typedef char check_alllevels_human_playunlockedanimationsegment_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayUnlockedAnimationSegment_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 warningLevel;
} Alllevels_Human_AfterSpeakingToTarget_Frame;
typedef char check_alllevels_human_afterspeakingtotarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AfterSpeakingToTarget_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_BEFORESPEAKINGTOTARGET_ARGUMENTS \
    s32 warningLevel;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_BEFORESPEAKINGTOTARGET_ARGUMENTS
} Alllevels_Human_BeforeSpeakingToTarget_Frame;
typedef char check_alllevels_human_beforespeakingtotarget_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_BeforeSpeakingToTarget_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 fightFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 : 6;
        };
    };
    u8 fightFlagsPad[3];
    const char *unknown18;
    const void *unknown1C;
} Alllevels_Human_ConsiderJoiningFight_Frame;
typedef char check_alllevels_human_considerjoiningfight_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ConsiderJoiningFight_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *returnState;
} Alllevels_Human_ExitCar_Frame;
typedef char check_alllevels_human_exitcar_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ExitCar_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seatExit;
    s32 seat;
} Alllevels_Human_GetCarSeatExit_Frame;
typedef char check_alllevels_human_getcarseatexit_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_GetCarSeatExit_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 seatPose;
    s32 seat;
} Alllevels_Human_GetCarSeatPose_Frame;
typedef char check_alllevels_human_getcarseatpose_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_GetCarSeatPose_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_HUMAN_HANDLEITEMPICKEDUP_ARGUMENTS \
    REF item;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_HANDLEITEMPICKEDUP_ARGUMENTS
} Alllevels_Human_HandleItemPickedUp_Frame;
typedef char check_alllevels_human_handleitempickedup_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HandleItemPickedUp_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF weapon;
} Alllevels_Human_HandleLargeWeaponPickup_Frame;
typedef char check_alllevels_human_handlelargeweaponpickup_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HandleLargeWeaponPickup_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_HUMAN_HANDLEPICKEDUPWEAPON_ARGUMENTS \
    REF weapon;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_HANDLEPICKEDUPWEAPON_ARGUMENTS
} Alllevels_Human_HandlePickedUpWeapon_Frame;
typedef char check_alllevels_human_handlepickedupweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HandlePickedUpWeapon_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 hiddenTypes;
    s32 visibleMask;
    s32 visibletypes;
} Alllevels_Human_HideVisibleTypes_Frame;
typedef char check_alllevels_human_hidevisibletypes_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HideVisibleTypes_Frame) == 0x20) ? 1 : -1];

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
    REF target;
} Alllevels_Human_IsTargetHumanShield_Frame;
typedef char check_alllevels_human_istargethumanshield_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_IsTargetHumanShield_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} Alllevels_Human_LieDownState_destroy_Frame;
typedef char check_alllevels_human_liedownstate_destroy_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_LieDownState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechId;
    const char *localeId;
} Alllevels_Human_PlayDialogueLine2D_Frame;
typedef char check_alllevels_human_playdialogueline2d_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayDialogueLine2D_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_PLAYHITREACTION_ARGUMENTS
} Alllevels_Human_PlayHitReaction_Frame;
typedef char check_alllevels_human_playhitreaction_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayHitReaction_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 speechId;
    const char *localePath;
} Alllevels_Human_PlayRandomSpeechLine_Frame;
typedef char check_alllevels_human_playrandomspeechline_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayRandomSpeechLine_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 savedActorFlag;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Human_PlayScaredStandAnimation_Frame;
typedef char check_alllevels_human_playscaredstandanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayScaredStandAnimation_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 result;
    const char *line;
} Alllevels_Human_PlaySpeechLine_Frame;
typedef char check_alllevels_human_playspeechline_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlaySpeechLine_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 roll;
    anim clip;
    u8 unknown1A[2];
} Alllevels_Human_PlayTalkingAnimation_Frame;
typedef char check_alllevels_human_playtalkinganimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayTalkingAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 activityRoll;
    f32 animationRoll;
    f32 chatterTime;
} Alllevels_Human_PlayWaitingIdle_Frame;
typedef char check_alllevels_human_playwaitingidle_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_PlayWaitingIdle_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 facingHatch : 1;
            u8 facingHatchAgain : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF hatch;
    ZSC_EVENT event;
    ePerceptionType type;
    f32 unknown28;
    v3 pos;
    REF unknown38;
    eInterestlevel level;
    REF dress;
    f32 time;
    ePerceptionInfo info;
} Alllevels_Human_ReactInElevatorState_run_Frame;
typedef char check_alllevels_human_reactinelevatorstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReactInElevatorState_run_Frame) == 0x4c) ? 1 : -1];

#define ALLLEVELS_HUMAN_REACTTODROPPEDWEAPON_ARGUMENTS \
    REF weapon;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_REACTTODROPPEDWEAPON_ARGUMENTS
} Alllevels_Human_ReactToDroppedWeapon_Frame;
typedef char check_alllevels_human_reacttodroppedweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReactToDroppedWeapon_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ZMSG id;
    u8 unknown16[2];
    const ScriptPerception *unknown18;
    ePerceptionType type;
    f32 unknown20;
    v3 pos;
    REF unknown30;
    eInterestlevel level;
    ScriptReference dress;
    f32 time;
    ePerceptionInfo info;
} Alllevels_Human_ReportPerceptionOverRadio_Frame;
typedef char check_alllevels_human_reportperceptionoverradio_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReportPerceptionOverRadio_Frame) == 0x44) ? 1 : -1];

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
    u32 vehicle;
    sptr stateBeforeCar;
    s32 reservedSeat;
    s32 seat;
    u32 carScript;
} Alllevels_Human_ReserveSeatAndEnterCar_Frame;
typedef char check_alllevels_human_reserveseatandentercar_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReserveSeatAndEnterCar_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    uptr unknown14;
    const STATECONTROLLER *previousState;
} Alllevels_Human_ReturnToPreviousState_Frame;
typedef char check_alllevels_human_returntopreviousstate_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReturnToPreviousState_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 lookAtPartner : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    const char *dialogPrefix;
    const char *speakerPostfix;
    const char *partnerPostfix;
    REF secondScript;
    REF firstScript;
} Alllevels_Human_RunDialogueExchange_Frame;
typedef char check_alllevels_human_rundialogueexchange_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RunDialogueExchange_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const FUNCTIONCONTROLLER *runFunction;
} Alllevels_Human_RunUntilAnimationStops_Frame;
typedef char check_alllevels_human_rununtilanimationstops_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RunUntilAnimationStops_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        uptr interruptedState;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} Alllevels_Human_SaveInterruptedState_Frame;
typedef char check_alllevels_human_saveinterruptedstate_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SaveInterruptedState_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        struct {
            s32 message;
            const ScriptPerception *unknown18;
        };
        ZSC_EVENT event;
    };
} Alllevels_Human_SendRadioMessage_Frame;
typedef char check_alllevels_human_sendradiomessage_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SendRadioMessage_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 shouldJoin;
    u8 unknown15[3];
} Alllevels_Human_ShouldJoinFight_Frame;
typedef char check_alllevels_human_shouldjoinfight_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ShouldJoinFight_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} Alllevels_Human_SitDownState_destroy_Frame;
typedef char check_alllevels_human_sitdownstate_destroy_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SitDownState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} Alllevels_Human_SittingIdleState_destroy_Frame;
typedef char check_alllevels_human_sittingidlestate_destroy_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SittingIdleState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} Alllevels_Human_SleepingState_destroy_Frame;
typedef char check_alllevels_human_sleepingstate_destroy_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SleepingState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 spoken : 1;
            u8 : 7;
            u8 dialogueOption : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
    };
    const char *prefix;
    const char *speakerPostfix;
    const char *partnerPostfix;
    REF partner;
    u8 dialogueState;
    u8 unknown29[2];
    u8 unknown2B;
} Alllevels_Human_StartDialogue_Frame;
typedef char check_alllevels_human_startdialogue_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_StartDialogue_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_BASEFUNC_STARTHURTREACTION_ARGUMENTS
} Alllevels_Human_StartHurtReaction_Frame;
typedef char check_alllevels_human_starthurtreaction_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_StartHurtReaction_Frame) == 0x18) ? 1 : -1];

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
    s32 seat;
    REF vehicle;
    const STATECONTROLLER *stateBeforeCar;
} Alllevels_Human_StartWalkingToCar_Frame;
typedef char check_alllevels_human_startwalkingtocar_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_StartWalkingToCar_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *nextState;
} Alllevels_Human_ToggleLightOnEnterRoomState_run_Frame;
typedef char check_alllevels_human_togglelightonenterroomstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ToggleLightOnEnterRoomState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 result : 1;
            u8 : 7;
            u8 quickTurn : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
        };
        struct {
            u8 resultByte;
            u8 quickTurnByte;
            u8 frameFlagsPad2;
            u8 frameFlagsPad3;
        };
    };
    f32 angleTolerance;
    uptr target;
    f32 angleToTarget;
    const char *unknown24;
    const void *unknown28;
} Alllevels_Human_TurnToFaceObject_Frame;
typedef char check_alllevels_human_turntofaceobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Human_TurnToFaceObject_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    u8 beforeTarget[SC_MEMBER_OFFSET(Alllevels_Human_TurnToFaceObject_Frame, target)];
    SC_POINTER_SLOT(const STATECONTROLLER *)target;
} Alllevels_Human_TurnToFaceObject_TargetWord;

typedef struct {
    u8 unknown0[12];
    v3 vector;
    u8 unknown18[36];
} Alllevels_Human_RepositionAndFireState_Variables;
typedef char check_alllevels_human_repositionandfirestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RepositionAndFireState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 approachPending : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[4];
    union {
        u32 flags;
        struct {
            u8 strafeLeft : 1;
            u8 strafeRight : 1;
            u8 wideVision : 1;
            u8 noLineOfSight : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 positionX;
    s32 positionY;
    s32 positionZ;
    u8 unknown18[36];
} Alllevels_Human_EngageTargetState_Variables;
typedef char check_alllevels_human_engagetargetstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_EngageTargetState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    u32 closet;
    u8 unknownC[48];
} Alllevels_Human_KillHitmanInClosetState_Variables;
typedef char check_alllevels_human_killhitmaninclosetstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_KillHitmanInClosetState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    u32 hitmanhidecloset;
    u8 unknownC[48];
} Alllevels_Human_ApproachHidingClosetState_Variables;
typedef char check_alllevels_human_approachhidingclosetstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ApproachHidingClosetState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        s32 flags;
        struct {
            u8 : 1;
            u8 reloadRequested : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} Alllevels_Human_AimAndShootState_Variables;
typedef char check_alllevels_human_aimandshootstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AimAndShootState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    s32 combat;
    s32 missedShots;
    u8 unknown10[4];
    union {
        u32 mask;
        struct {
            u8 lastShotFired : 1;
            u8 coverBad : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown18[36];
} Alllevels_Human_ShootFromCoverState_Variables;
typedef char check_alllevels_human_shootfromcoverstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ShootFromCoverState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    union {
        u32 stateExtraFlags;
        struct {
            u8 weaponReady : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknownC[48];
} Alllevels_Human_BlindFireFromCoverState_Variables;
typedef char check_alllevels_human_blindfirefromcoverstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_BlindFireFromCoverState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    union {
        u32 mask;
        struct {
            u8 reloadRequested : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknownC[4];
    f32 underFireTime;
    union {
        u32 flags;
        struct {
            u8 updatePending : 1;
            u8 updateBlocked : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 nextFireTime;
    u8 unknown1C[32];
} Alllevels_Human_WaitInCoverState_Variables;
typedef char check_alllevels_human_waitincoverstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WaitInCoverState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    union {
        u32 stateExtraFlags;
        struct {
            u8 weaponReady : 1;
            u8 defensive : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 coverState;
    s32 underFireTimeBits;
    u8 unknown14[40];
} Alllevels_Human_TakeCoverState_Variables;
typedef char check_alllevels_human_takecoverstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_TakeCoverState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[12];
    s32 coverState;
    u8 unknown10[44];
} Alllevels_Human_FindCoverState_Variables;
typedef char check_alllevels_human_findcoverstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FindCoverState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    s32 shotsTaken;
    union {
        u32 stateExtraFlags;
        struct {
            u8 shieldHeld : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 extraShots;
    u32 shieldTarget;
    u32 shieldTargetScript;
    u8 unknown18[36];
} Alllevels_Human_AttackHumanShieldState_Variables;
typedef char check_alllevels_human_attackhumanshieldstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AttackHumanShieldState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    union {
        s32 flags;
        struct {
            u8 cameraEnded : 1;
            u8 moveLeftPending : 1;
            u8 moveRightPending : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    eDirection direction;
    u8 unknown10[44];
} Alllevels_Human_FlankTargetState_Variables;
typedef char check_alllevels_human_flanktargetstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FlankTargetState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 approachPending : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[4];
    union {
        u32 flags;
        struct {
            u8 holdingPosition : 1;
            u8 : 1;
            u8 stopAtTarget : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 lastCorpseCheck;
    u8 unknown10[28];
    u32 door;
    v3 storedPosition;
} Alllevels_Human_ChaseAndFireState_Variables;
typedef char check_alllevels_human_chaseandfirestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ChaseAndFireState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[40];
    union {
        u32 chaseFlags;
        struct {
            u8 flag28_0 : 1;
            u8 targetRecognized : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 door;
    u8 unknown30[12];
} Alllevels_Human_SearchForTargetState_Variables;
typedef char check_alllevels_human_searchfortargetstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SearchForTargetState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    union {
        u32 stateExtraFlags;
        struct {
            u8 sameSuit : 1;
            u8 pursuing : 1;
            u8 lostTarget : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 lastMoveTime;
    v3 targetPosition;
    v3 curHitmanPos;
    u8 unknown28[20];
} Alllevels_Human_HuntTargetState_Variables;
typedef char check_alllevels_human_hunttargetstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HuntTargetState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 approachPending : 1;
            u8 reloading : 1;
            u8 lostSightDuringReload : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 shotsTaken;
    u8 unknown8[52];
} Alllevels_Human_AttackTargetState_Variables;
typedef char check_alllevels_human_attacktargetstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_AttackTargetState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[8];
    f32 deadline;
    u8 unknownC[48];
} Alllevels_Human_StandbyForFightState_Variables;
typedef char check_alllevels_human_standbyforfightstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_StandbyForFightState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 flags;
        struct {
            u8 conversationEnded : 1;
            u8 listening : 1;
            u8 turnPending : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 line;
    s32 speechContext;
    u8 unknownC[48];
} Alllevels_Human_DialogueState_Variables;
typedef char check_alllevels_human_dialoguestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_DialogueState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 flag0_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 nextShoutTime;
    u8 unknown8[52];
} Alllevels_Human_ShoutForHelpState_Variables;
typedef char check_alllevels_human_shoutforhelpstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ShoutForHelpState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        s32 flags;
        struct {
            u8 : 1;
            u8 helpAccepted : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[24];
    s32 target;
    u8 unknown20[28];
} Alllevels_Human_HelpRequestAcceptedState_Variables;
typedef char check_alllevels_human_helprequestacceptedstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HelpRequestAcceptedState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u32 flags;
    u8 unknown4[20];
    REF selectedActor;
    u8 unknown1C[4];
    f32 endTime;
    u8 unknown24[24];
} Alllevels_Human_HideFromThreatState_Variables;
typedef char check_alllevels_human_hidefromthreatstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_HideFromThreatState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 useHitAnimation : 1;
            u8 helpAccepted : 1;
            u8 countHeadshots : 1;
            u8 weaponSearchPending : 1;
            u8 : 4;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 visibleWeaponCount;
    f32 nextTensionCheckTime;
    REF visibleWeapons[3];
    REF nearbyHelper;
    u8 unknown1C[32];
} Alllevels_Human_FleeFromThreatState_Variables;
typedef char check_alllevels_human_fleefromthreatstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FleeFromThreatState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[28];
    REF recipient;
    u8 unknown20[28];
} Alllevels_Human_RunToHelperState_Variables;
typedef char check_alllevels_human_runtohelperstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RunToHelperState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 lyingDown : 1;
            u8 lieDownStarted : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} Alllevels_Human_LieDownState_Variables;
typedef char check_alllevels_human_liedownstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_LieDownState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 wakeFast : 1;
            u8 standUp : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    u8 unknown4[56];
} Alllevels_Human_WakeUpState_Variables;
typedef char check_alllevels_human_wakeupstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_WakeUpState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    f32 deadline;
    anim ambientClip;
    anim fallClip;
    u8 unknown8[52];
} Alllevels_Human_NearDeathState_Variables;
typedef char check_alllevels_human_neardeathstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_NearDeathState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    s8 footstepCount;
    u8 unknown1[3];
    f32 firstFootstepTime;
    u8 unknown8[52];
} Alllevels_Human_SittingIdleState_Variables;
typedef char check_alllevels_human_sittingidlestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_SittingIdleState_Variables) == 0x3c) ? 1 : -1];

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
    u8 unknown8[52];
} Alllevels_Human_UnconsciousState_Variables;
typedef char check_alllevels_human_unconsciousstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_UnconsciousState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    f32 secondsSinceLastLightPlay;
    u8 unknown4[56];
} Alllevels_Human_ReactToLightSwitchChangedState_Variables;
typedef char check_alllevels_human_reacttolightswitchchangedstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ReactToLightSwitchChangedState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    s32 damageRemaining;
    u8 unknown4[56];
} Alllevels_Human_ZombieState_Variables;
typedef char check_alllevels_human_zombiestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ZombieState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    s32 wakeTicks;
    u8 unknown4[56];
} Alllevels_Human_ZombieRiseState_Variables;
typedef char check_alllevels_human_zombierisestate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_ZombieRiseState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    s16 animation;
    u8 unknown6[54];
} Alllevels_Human_FollowHitmanCarryingBoxState_Variables;
typedef char check_alllevels_human_followhitmancarryingboxstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_FollowHitmanCarryingBoxState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    u8 unknown0[4];
    s16 animation;
    u8 unknown6[54];
} Alllevels_Human_DrunkStandState_Variables;
typedef char check_alllevels_human_drunkstandstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_DrunkStandState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u8 stateFlags;
        struct {
            u8 ubHoldAnimsDisabled : 1;
            u8 : 7;
        };
    };
    u8 unknown1[59];
} Alllevels_Human_RagdollWaitState_Variables;
typedef char check_alllevels_human_ragdollwaitstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Human_RagdollWaitState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    Alllevels_Human_RepositionAndFireState_Variables repositionAndFireState;
    Alllevels_Human_EngageTargetState_Variables engageTargetState;
    Alllevels_Human_KillHitmanInClosetState_Variables killHitmanInClosetState;
    Alllevels_Human_ApproachHidingClosetState_Variables approachHidingClosetState;
    Alllevels_Human_AimAndShootState_Variables aimAndShootState;
    Alllevels_Human_ShootFromCoverState_Variables shootFromCoverState;
    Alllevels_Human_BlindFireFromCoverState_Variables blindFireFromCoverState;
    Alllevels_Human_WaitInCoverState_Variables waitInCoverState;
    Alllevels_Human_TakeCoverState_Variables takeCoverState;
    Alllevels_Human_FindCoverState_Variables findCoverState;
    Alllevels_Human_AttackHumanShieldState_Variables attackHumanShieldState;
    Alllevels_Human_FlankTargetState_Variables flankTargetState;
    Alllevels_Human_ChaseAndFireState_Variables chaseAndFireState;
    Alllevels_Human_SearchForTargetState_Variables searchForTargetState;
    Alllevels_Human_HuntTargetState_Variables huntTargetState;
    Alllevels_Human_AttackTargetState_Variables attackTargetState;
    Alllevels_Human_StandbyForFightState_Variables standbyForFightState;
    Alllevels_Human_DialogueState_Variables dialogueState;
    Alllevels_Human_ShoutForHelpState_Variables shoutForHelpState;
    Alllevels_Human_HelpRequestAcceptedState_Variables helpRequestAcceptedState;
    Alllevels_Human_HideFromThreatState_Variables hideFromThreatState;
    Alllevels_Human_FleeFromThreatState_Variables fleeFromThreatState;
    Alllevels_Human_RunToHelperState_Variables runToHelperState;
    Alllevels_Human_LieDownState_Variables lieDownState;
    Alllevels_Human_WakeUpState_Variables wakeUpState;
    Alllevels_Human_NearDeathState_Variables nearDeathState;
    Alllevels_Human_SittingIdleState_Variables sittingIdleState;
    Alllevels_Human_UnconsciousState_Variables unconsciousState;
    Alllevels_Human_ReactToLightSwitchChangedState_Variables reactToLightSwitchChangedState;
    Alllevels_Human_ZombieState_Variables zombieState;
    Alllevels_Human_ZombieRiseState_Variables zombieRiseState;
    Alllevels_Human_FollowHitmanCarryingBoxState_Variables followHitmanCarryingBoxState;
    Alllevels_Human_DrunkStandState_Variables drunkStandState;
    Alllevels_Human_RagdollWaitState_Variables ragdollWaitState;
    Alllevels_Basefunc_StateVariables inherited;
} Alllevels_Human_StateVariables;

#endif
