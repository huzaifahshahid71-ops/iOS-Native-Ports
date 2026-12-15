#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_CIVILIAN_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_CIVILIAN_H

#include "Alllevels/Human.h"

enum CivilianFlag {
    CIVILIAN_FLAG_IGNORE_HELP_REQUESTS = 0x1,
    CIVILIAN_FLAG_BODY_FOUND_COUNTED = 0x2,
    CIVILIAN_FLAG_ARMED_RESPONSE = 0x4,
    CIVILIAN_FLAG_SEDATED_BODY_FOUND_COUNTED = 0x8,
    CIVILIAN_FLAG_GUARD_PICKUP_MODE = 0x10,
    CIVILIAN_FLAG_PROTECTING_DOOR = 0x20
};

#define ALLLEVELS_CIVILIAN_VARIABLES \
    ALLLEVELS_HUMAN_VARIABLES \
    union { \
        s32 civFlags; \
        struct { \
            u8 ignoreHelpRequests2 : 1; \
            u8 bodyFoundCounted : 1; \
            u8 armedResponse : 1; \
            u8 sedatedBodyFoundCounted : 1; \
            u8 guardPickupMode : 1; \
            u8 protectingDoor : 1; \
            u8 : 2; \
            s8 repeatedTrespasses; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    ScriptReference warnedDress; \
    ScriptReference warnedSource; \
    REF activeFinder; \
    REF leftPocketItem; \
    REF rightPocketItem; \
    REF pickedDoor; \
    s32 gender;

typedef struct {
    ALLLEVELS_CIVILIAN_VARIABLES
} Alllevels_Civilian_Variables;
typedef char check_alllevels_civilian_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_Variables) == 0x290) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 followResult;
    f32 distancetoobject;
} Alllevels_Civilian_ApproachHitmanIfFar_Frame;
typedef char check_alllevels_civilian_approachhitmaniffar_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ApproachHitmanIfFar_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF pathFollower;
} Alllevels_Civilian_ChooseIdleStateFromPathFollower_Frame;
typedef char check_alllevels_civilian_chooseidlestatefrompathfollower_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ChooseIdleStateFromPathFollower_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_F154_ARGUMENTS
} Alllevels_Civilian_F154_Frame;
typedef char check_alllevels_civilian_f154_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_F154_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_F168_ARGUMENTS \
    union { \
        u32 frameFlags; \
        struct { \
            u32 result : 1; \
            u32 : 31; \
        }; \
    };

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_F168_ARGUMENTS
} Alllevels_Civilian_F168_Frame;
typedef char check_alllevels_civilian_f168_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_F168_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_F170_ARGUMENTS \
    REF actor;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_F170_ARGUMENTS
} Alllevels_Civilian_F170_Frame;
typedef char check_alllevels_civilian_f170_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_F170_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_F171_ARGUMENTS \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_F171_ARGUMENTS
} Alllevels_Civilian_F171_Frame;
typedef char check_alllevels_civilian_f171_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_F171_Frame) == 0x3c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} Alllevels_Civilian_F173_Frame;
typedef char check_alllevels_civilian_f173_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_F173_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 unknown14;
} Alllevels_Civilian_F176_Frame;
typedef char check_alllevels_civilian_f176_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_F176_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptPerception perception;
    u8 resultFlags;
    u8 unknown3D[2];
    u8 unknown3F;
} Alllevels_Civilian_F177_Frame;
typedef char check_alllevels_civilian_f177_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_F177_Frame) == 0x40) ? 1 : -1];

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
    f32 time;
} Alllevels_Civilian_F180_Frame;
typedef char check_alllevels_civilian_f180_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_F180_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 reportBody : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF body;
    union {
        u32 extraFlags;
        struct {
            u8 lookedAtFar : 1;
            u8 lookedAtNear : 1;
            u8 hasCheckPos : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 status;
    f32 bodyDistance;
    v3 checkDir;
    v3 checkPos;
} Alllevels_Civilian_InvestigateBody_Frame;
typedef char check_alllevels_civilian_investigatebody_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_InvestigateBody_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 useRightHand : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 roll;
} Alllevels_Civilian_PlayHandGesture_Frame;
typedef char check_alllevels_civilian_playhandgesture_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_PlayHandGesture_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_REACTTOBODYFOUND_ARGUMENTS \
    REF finder;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_REACTTOBODYFOUND_ARGUMENTS
    union {
        u32 callFlags;
        struct {
            u8 flag18_0 : 1;
            u8 wearingOriginalSuit : 1;
            u8 showNotification : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF originalSuit;
    REF hitmanSuit;
} Alllevels_Civilian_ReactToBodyFound_Frame;
typedef char check_alllevels_civilian_reacttobodyfound_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ReactToBodyFound_Frame) == 0x24) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_REACTTOPERCEIVEDEVENT_ARGUMENTS \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_REACTTOPERCEIVEDEVENT_ARGUMENTS
    union {
        u32 trespassFlags;
        struct {
            u8 isSound : 1;
            u8 itemCheck : 1;
            u8 canPickup : 1;
            u8 : 5;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 trailNum;
    REF civAlien;
    REF useableAlien;
    REF friskBox;
} Alllevels_Civilian_ReactToPerceivedEvent_Frame;
typedef char check_alllevels_civilian_reacttoperceivedevent_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ReactToPerceivedEvent_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 lookedAtPoster : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 roll;
    REF poster;
    s32 approachResult;
    v3 posterPos;
} Alllevels_Civilian_ReactToPoster_Frame;
typedef char check_alllevels_civilian_reacttoposter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ReactToPoster_Frame) == 0x30) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResult;
    u8 unknown15[3];
    ScriptArgumentWord moveResult;
} Alllevels_Civilian_ReportDeadBody_Frame;
typedef char check_alllevels_civilian_reportdeadbody_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ReportDeadBody_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_HUMAN_SPEAKSEECORPSE_ARGUMENTS
    u32 civilianScript;
} Alllevels_Civilian_SpeakSeeCorpse_Frame;
typedef char check_alllevels_civilian_speakseecorpse_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_SpeakSeeCorpse_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    eInterestlevel level;
} Alllevels_Civilian_SpeakStandDown_Frame;
typedef char check_alllevels_civilian_speakstanddown_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_SpeakStandDown_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_SPEAKTRESPASSWARNING_ARGUMENTS \
    s32 warning;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKTRESPASSWARNING_ARGUMENTS
} Alllevels_Civilian_SpeakTrespassWarning_Frame;
typedef char check_alllevels_civilian_speaktrespasswarning_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_SpeakTrespassWarning_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    eInterestlevel level;
} Alllevels_Civilian_SpeakWarning_Frame;
typedef char check_alllevels_civilian_speakwarning_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_SpeakWarning_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_SPEAKWARNINGFORPERCEPTIONLEVEL_ARGUMENTS \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SPEAKWARNINGFORPERCEPTIONLEVEL_ARGUMENTS
} Alllevels_Civilian_SpeakWarningForPerceptionLevel_Frame;
typedef char check_alllevels_civilian_speakwarningforperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_SpeakWarningForPerceptionLevel_Frame) == 0x3c) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_WARNABOUTTRESPASSING_ARGUMENTS \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_WARNABOUTTRESPASSING_ARGUMENTS
    union {
        u32 trespassFlags;
        struct {
            u8 turnedAfterWarning : 1;
            u8 turnedToHitman : 1;
            u8 turnedToTrespasser : 1;
            u8 keepWarning : 1;
            u8 hitmanVisible : 1;
            u8 : 3;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 followResult;
    s32 approachResult;
    s32 warnings;
    f32 hitmanDistance;
    f32 warningDeadline;
    f32 warningDuration;
    f32 warningStart;
    f32 warningInterval;
    f32 nextWarningTime;
    s32 searchResult;
    s32 walkResult;
} Alllevels_Civilian_WarnAboutTrespassing_Frame;
typedef char check_alllevels_civilian_warnabouttrespassing_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_WarnAboutTrespassing_Frame) == 0x6c) ? 1 : -1];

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
} Alllevels_Civilian_PerceptionReactionState_run_Frame;
typedef char check_alllevels_civilian_perceptionreactionstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_PerceptionReactionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} Alllevels_Civilian_WalkToPuzzlingSourceState_run_Frame;
typedef char check_alllevels_civilian_walktopuzzlingsourcestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_WalkToPuzzlingSourceState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    f32 now;
} Alllevels_Civilian_WarnHitmanState_run_Frame;
typedef char check_alllevels_civilian_warnhitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_WarnHitmanState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF alertTarget;
} Alllevels_Civilian_ProtectDoorState_run_Frame;
typedef char check_alllevels_civilian_protectdoorstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ProtectDoorState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[3];
    REF nearbyAlly;
    u8 unknown1C[4];
    f32 x;
    f32 y;
    f32 z;
} Alllevels_Civilian_CallForHelpState_run_Frame;
typedef char check_alllevels_civilian_callforhelpstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_CallForHelpState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 turnWarn : 1;
            u8 turnWatch : 1;
            u8 turnHitman : 1;
            u8 turnSource : 1;
            u8 turnInitial : 1;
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
} Alllevels_Civilian_WarnAboutLockpickingState_run_Frame;
typedef char check_alllevels_civilian_warnaboutlockpickingstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_WarnAboutLockpickingState_run_Frame) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u16 frameFlags;
        struct {
            u16 reportedSecond : 1;
            u16 reactedFirst : 1;
            u16 flag14_2 : 1;
            u16 reportedFirst : 1;
            u16 shouldSpeak : 1;
            u16 : 11;
        };
    };
    u8 unknown16;
    u8 unknown17;
} Alllevels_Civilian_ThreatReactionState_run_Frame;
typedef char check_alllevels_civilian_threatreactionstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ThreatReactionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
} Alllevels_Civilian_TurnToFaceDisturbanceState_F181_Frame;
typedef char check_alllevels_civilian_turntofacedisturbancestate_f181_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_TurnToFaceDisturbanceState_F181_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    REF objectScript;
} Alllevels_Civilian_TurnToFaceDisturbanceState_run_Frame;
typedef char check_alllevels_civilian_turntofacedisturbancestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_TurnToFaceDisturbanceState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptArgumentWord moveResult;
} Alllevels_Civilian_RunToDisturbanceState_run_Frame;
typedef char check_alllevels_civilian_runtodisturbancestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_RunToDisturbanceState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 runResult;
} Alllevels_Civilian_RunToPositionThenFollowUpState_run_Frame;
typedef char check_alllevels_civilian_runtopositionthenfollowupstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_RunToPositionThenFollowUpState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 trailIndex;
} Alllevels_Civilian_FollowBloodTrailState_destroy_Frame;
typedef char check_alllevels_civilian_followbloodtrailstate_destroy_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_FollowBloodTrailState_destroy_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF nextTrailPoint;
    s32 searchResult;
    s32 approachResult;
    v3 trailEnd;
} Alllevels_Civilian_FollowBloodTrailState_run_Frame;
typedef char check_alllevels_civilian_followbloodtrailstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_FollowBloodTrailState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 approachResult;
} Alllevels_Civilian_KeyholeReactionState_run_Frame;
typedef char check_alllevels_civilian_keyholereactionstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_KeyholeReactionState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[2];
    u8 unknown17;
} Alllevels_Civilian_ReactToFootstepsState_run_Frame;
typedef char check_alllevels_civilian_reacttofootstepsstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ReactToFootstepsState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnResults;
    u8 unknown15[3];
    f32 now;
} Alllevels_Civilian_InvestigateFootstepsState_run_Frame;
typedef char check_alllevels_civilian_investigatefootstepsstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_InvestigateFootstepsState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 flags;
    u8 unknown15[3];
    s32 moveResult;
} Alllevels_Civilian_WalkToSuitcasePlaceState_run_Frame;
typedef char check_alllevels_civilian_walktosuitcaseplacestate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_WalkToSuitcasePlaceState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 moveResult;
} Alllevels_Civilian_InvestigateDistractionSound_Frame;
typedef char check_alllevels_civilian_investigatedistractionsound_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_InvestigateDistractionSound_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
} Alllevels_Civilian_ReactToInterestingNotoriety_Frame;
typedef char check_alllevels_civilian_reacttointerestingnotoriety_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ReactToInterestingNotoriety_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptPerception perception;
    u8 resultFlags;
    u8 unknown3D[2];
    u8 unknown3F;
} Alllevels_Civilian_ReactToPerceivedThreat_Frame;
typedef char check_alllevels_civilian_reacttoperceivedthreat_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ReactToPerceivedThreat_Frame) == 0x40) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_REACTTOVISIBLEBODY_ARGUMENTS \
    REF actor;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_REACTTOVISIBLEBODY_ARGUMENTS
} Alllevels_Civilian_ReactToVisibleBody_Frame;
typedef char check_alllevels_civilian_reacttovisiblebody_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ReactToVisibleBody_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 turnResult;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
        };
    };
    u8 turnResultPad[3];
    f32 time;
} Alllevels_Civilian_RespondToNotoriety_Frame;
typedef char check_alllevels_civilian_respondtonotoriety_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_RespondToNotoriety_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_RESPONDTOSUSPICIOUSSOUND_ARGUMENTS \
    ScriptPerception perception;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_RESPONDTOSUSPICIOUSSOUND_ARGUMENTS
} Alllevels_Civilian_RespondToSuspiciousSound_Frame;
typedef char check_alllevels_civilian_respondtosuspicioussound_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_RespondToSuspiciousSound_Frame) == 0x3c) ? 1 : -1];

#define ALLLEVELS_CIVILIAN_SHOULDREACTTOVISIBLEWEAPON_ARGUMENTS \
    union { \
        u32 frameFlags; \
        u8 resultByte; \
        struct { \
            u32 result : 1; \
            u32 : 31; \
        }; \
    };

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_CIVILIAN_SHOULDREACTTOVISIBLEWEAPON_ARGUMENTS
} Alllevels_Civilian_ShouldReactToVisibleWeapon_Frame;
typedef char check_alllevels_civilian_shouldreacttovisibleweapon_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_ShouldReactToVisibleWeapon_Frame) == 0x18) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 reachedTrailEnd : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    REF trailPoint;
    s32 previousMode;
    u8 unknownC[48];
} Alllevels_Civilian_FollowBloodTrailState_Variables;
typedef char check_alllevels_civilian_followbloodtrailstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_FollowBloodTrailState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    f32 lookAtDeadline;
    f32 suspicion;
    f32 nextLookTime;
    u8 unknownC[48];
} Alllevels_Civilian_InvestigateFootstepsState_Variables;
typedef char check_alllevels_civilian_investigatefootstepsstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_InvestigateFootstepsState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    f32 warnEndTime;
    f32 suspicion;
    f32 nextWarningTime;
    u8 unknownC[48];
} Alllevels_Civilian_WarnHitmanState_Variables;
typedef char check_alllevels_civilian_warnhitmanstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_WarnHitmanState_Variables) == 0x3c) ? 1 : -1];

typedef struct {
    union {
        u32 stateFlags;
        struct {
            u8 helpCalled : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 lastVisibleMovementTime;
    u8 unknown8[52];
} Alllevels_Civilian_CallForHelpState_Variables;
typedef char check_alllevels_civilian_callforhelpstate_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Civilian_CallForHelpState_Variables) == 0x3c) ? 1 : -1];

typedef union {
    Alllevels_Civilian_FollowBloodTrailState_Variables followBloodTrailState;
    Alllevels_Civilian_InvestigateFootstepsState_Variables investigateFootstepsState;
    Alllevels_Civilian_WarnHitmanState_Variables warnHitmanState;
    Alllevels_Civilian_CallForHelpState_Variables callForHelpState;
    Alllevels_Human_StateVariables inherited;
} Alllevels_Civilian_StateVariables;

#endif
