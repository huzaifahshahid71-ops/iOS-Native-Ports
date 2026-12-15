#ifndef OPENBLOOD_SCRIPTS_M09_M09_GUARD_H
#define OPENBLOOD_SCRIPTS_M09_M09_GUARD_H

#include "Alllevels/Guard.h"

#define M09_M09_GUARD_VARIABLES \
    ALLLEVELS_GUARD_VARIABLES \
    s8 warningLevel; \
    u8 trespassCount; \
    u8 unknown2DE[2]; \
    f32 lastTrespassTime; \
    sptr lookAtResult;

typedef struct {
    M09_M09_GUARD_VARIABLES
} M09_M09_Guard_Variables;
typedef char check_m09_m09_guard_variables[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_Variables) == 0x2e8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_F11_ARGUMENTS
    s32 flagsMask;
} M09_M09_Guard_F11_Frame;
typedef char check_m09_m09_guard_f11_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_F11_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 firstMockResult;
    s32 secondMockResult;
    s32 thirdMockResult;
    f32 timeSinceLastMock;
} M09_M09_Guard_MockHitmanInSuit_Frame;
typedef char check_m09_m09_guard_mockhitmaninsuit_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_MockHitmanInSuit_Frame) == 0x24) ? 1 : -1];

#define M09_M09_GUARD_PLAYSMOKINGIDLEANIMATIONS_ARGUMENTS \
    u16 smokingAnim;

typedef struct {
    LocalVarEntry header;
    M09_M09_GUARD_PLAYSMOKINGIDLEANIMATIONS_ARGUMENTS
    u16 coughAnim;
    u16 lookLeftRightAnim;
    u8 unknown1A[2];
} M09_M09_Guard_PlaySmokingIdleAnimations_Frame;
typedef char check_m09_m09_guard_playsmokingidleanimations_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_PlaySmokingIdleAnimations_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 facingFlags;
    u8 unknown15[3];
    s32 secondLineResult;
    s32 thirdLineResult;
    f32 lineRoll;
} M09_M09_Guard_SpeakWarningLine_Frame;
typedef char check_m09_m09_guard_speakwarningline_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_SpeakWarningLine_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 turnFlags;
    u8 unknown15[2];
    u8 unknown17;
} M09_M09_Guard_LookAtHitmanState_run_Frame;
typedef char check_m09_m09_guard_lookathitmanstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_LookAtHitmanState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 cycleCount;
    u8 unknown15[3];
    f32 randomRoll;
} M09_M09_Guard_state3_run_Frame;
typedef char check_m09_m09_guard_state3_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_state3_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_PERCEPTIONCONVERTER_ADJUSTFINALPERCEPTIONLEVEL_ARGUMENTS
    s32 flagsMask;
} M09_M09_Guard_AdjustFinalPerceptionLevel_Frame;
typedef char check_m09_m09_guard_adjustfinalperceptionlevel_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_AdjustFinalPerceptionLevel_Frame) == 0x50) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 cycleCount;
    u8 unknown15[3];
    f32 randomRoll;
} M09_M09_Guard_IdleAnimationState_run_Frame;
typedef char check_m09_m09_guard_idleanimationstate_run_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_IdleAnimationState_run_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF target;
    sptr sendResult;
    s16 message;
    u8 unknown1E[2];
    s32 messageData;
} M09_M09_Guard_LookAtTargetUnlessInCombat_Frame;
typedef char check_m09_m09_guard_lookattargetunlessincombat_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_LookAtTargetUnlessInCombat_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    const STATECONTROLLER *newIdleState;
} M09_M09_Guard_SetIdleState_Frame;
typedef char check_m09_m09_guard_setidlestate_frame[(sizeof(void *) != 4 || sizeof(M09_M09_Guard_SetIdleState_Frame) == 0x18) ? 1 : -1];

typedef Alllevels_Guard_StateVariables M09_M09_Guard_StateVariables;

#endif
