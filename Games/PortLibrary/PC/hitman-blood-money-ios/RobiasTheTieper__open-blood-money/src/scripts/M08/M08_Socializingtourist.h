#ifndef OPENBLOOD_SCRIPTS_M08_SOCIALIZINGTOURIST_H
#define OPENBLOOD_SCRIPTS_M08_SOCIALIZINGTOURIST_H

#include "Alllevels/Civilian.h"

#define M08_SOCIALIZINGTOURIST_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        u32 touristFlags; \
        struct { \
            u8 seatedAnimationPending : 1; \
            u8 isIdle : 1; \
            u8 facingPartner : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 groupCount; \
    s32 debugLineColor; \
    s32 groupStart; \
    s32 firstSpotIndex; \
    s32 animLoopFlags; \
    s32 debugLineHandle; \
    s32 spotIndex; \
    s32 partnerIndex; \
    s32 selfIndex; \
    f32 talkedTo[50]; \
    REF partnerActor; \
    anim idleAnim1; \
    anim idleAnim2; \
    anim idleAnim; \
    anim introAnim; \
    anim sitRelaxedStopAnim; \
    u8 unknown38E[2]; \
    REF importedRef390; \
    REF spotList;

typedef struct {
    M08_SOCIALIZINGTOURIST_VARIABLES
} M08_Socializingtourist_Variables;
typedef char check_m08_socializingtourist_variables[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_Variables) == 0x398) ? 1 : -1];

#define M08_SOCIALIZINGTOURIST_ACCEPTTALKPARTNERREQUEST_ARGUMENTS \
    u8 unknown14; \
    u8 unknown15[3]; \
    s32 candidate; \
    union { \
        u16 extraFlags; \
        struct { \
            u16 partnerAccepted : 1; \
            u16 : 15; \
        }; \
    }; \
    u8 unknown1E;

typedef struct {
    LocalVarEntry header;
    M08_SOCIALIZINGTOURIST_ACCEPTTALKPARTNERREQUEST_ARGUMENTS
    u8 unknown1F;
} M08_Socializingtourist_AcceptTalkPartnerRequest_Frame;
typedef char check_m08_socializingtourist_accepttalkpartnerrequest_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_AcceptTalkPartnerRequest_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 candidateIndex;
} M08_Socializingtourist_ClearPartnerIfMatches_Frame;
typedef char check_m08_socializingtourist_clearpartnerifmatches_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_ClearPartnerIfMatches_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_COMPUTEPERCEPTIONPRIORITY_ARGUMENTS
    s32 priority;
} M08_Socializingtourist_ComputePerceptionPriority_Frame;
typedef char check_m08_socializingtourist_computeperceptionpriority_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_ComputePerceptionPriority_Frame) == 0x40) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 unknown14;
    u8 unknown18;
    u8 unknown19[3];
    u32 unknown1C;
} M08_Socializingtourist_F182_Frame;
typedef char check_m08_socializingtourist_f182_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_F182_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 unknown14;
    s32 lastSpotIndex;
    u32 ref;
} M08_Socializingtourist_F184_Frame;
typedef char check_m08_socializingtourist_f184_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_F184_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 memberOffset;
} M08_Socializingtourist_ResetGroupPartnerStates_Frame;
typedef char check_m08_socializingtourist_resetgrouppartnerstates_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_ResetGroupPartnerStates_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 updateResult;
    u8 unknown15[3];
} M08_Socializingtourist_UpdateDebugLineToPartner_Frame;
typedef char check_m08_socializingtourist_updatedebuglinetopartner_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_UpdateDebugLineToPartner_Frame) == 0x18) ? 1 : -1];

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
    s32 approachResult;
    s32 candidateIndex;
    REF partnerSS;
} M08_Socializingtourist_state1_run_Frame;
typedef char check_m08_socializingtourist_state1_run_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_state1_run_Frame) == 0x24) ? 1 : -1];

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
    f32 tensionOrRoll;
} M08_Socializingtourist_state2_run_Frame;
typedef char check_m08_socializingtourist_state2_run_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_state2_run_Frame) == 0x1c) ? 1 : -1];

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
            u8 : 5;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 femaleSum;
    f32 roll;
    REF partnerSS;
    s32 partnerGender;
    s32 selfGender;
} M08_Socializingtourist_state3_run_Frame;
typedef char check_m08_socializingtourist_state3_run_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_state3_run_Frame) == 0x2c) ? 1 : -1];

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
            u8 : 5;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 femaleSum;
    f32 roll;
    REF partnerSS;
    s32 partnerGender;
    s32 selfGender;
} M08_Socializingtourist_ChatDialogueState_run_Frame;
typedef char check_m08_socializingtourist_chatdialoguestate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_ChatDialogueState_run_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 walkResult;
    s32 lastSpotIndex;
    u32 ref;
} M08_Socializingtourist_ClaimChatSpot_Frame;
typedef char check_m08_socializingtourist_claimchatspot_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_ClaimChatSpot_Frame) == 0x20) ? 1 : -1];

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
    s32 approachResult;
    s32 candidateIndex;
    REF partnerSS;
} M08_Socializingtourist_FindChatPartnerState_run_Frame;
typedef char check_m08_socializingtourist_findchatpartnerstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_FindChatPartnerState_run_Frame) == 0x24) ? 1 : -1];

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
    f32 tensionOrRoll;
} M08_Socializingtourist_SocialAnimationState_run_Frame;
typedef char check_m08_socializingtourist_socialanimationstate_run_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_SocialAnimationState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 partnerIndex;
    u8 turnFlags;
    u8 unknown19[3];
    u32 partnerScript;
} M08_Socializingtourist_TurnToFacePartner_Frame;
typedef char check_m08_socializingtourist_turntofacepartner_frame[(sizeof(void *) != 4 || sizeof(M08_Socializingtourist_TurnToFacePartner_Frame) == 0x20) ? 1 : -1];

typedef Alllevels_Civilian_StateVariables M08_Socializingtourist_StateVariables;

#endif
