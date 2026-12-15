#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"
#include "M11_M11_Levelcontrol.h"
#include "Alllevels/Baseboid.h"
#include "Alllevels/Vehicles_Car.h"
#include "Alllevels/Armedbartender.h"
#include "Alllevels/Basefunc.h"
#include "Alllevels/Civilian.h"
#include "Alllevels/Human.h"
#include "M11_M11_Baseguest.h"
#include "module-support.h"

typedef struct {
    LocalVarEntry header;
    u32 waypointList;
    sptr nextState;
    u32 controller;
} M11_FollowWaypointListOneWay_Frame;
typedef char check_m11_followwaypointlistoneway_frame[(sizeof(void *) != 4 || sizeof(M11_FollowWaypointListOneWay_Frame) == 0x20) ? 1 : -1];



typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    f32 measuredHeight;
    f32 reachHeight;
    u8 unknown20[12];
} M11_CheckDropHeight_Frame;
typedef char check_m11_checkdropheight_frame[(sizeof(void *) != 4 || sizeof(M11_CheckDropHeight_Frame) == 0x2c) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    u8 unknown14[36];
    f32 x;
    f32 y;
    f32 z;
} M11_PlaceAndActivateTarget_Frame;
typedef char check_m11_placeandactivatetarget_frame[(sizeof(void *) != 4 || sizeof(M11_PlaceAndActivateTarget_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 end;
    f32 land;
    f32 speed;
    f32 start;
    u16 clip;
    u8 unknown2A[2];
    v3 direction;
    v3 position;
} M11_PlayAnimationInterpolated_Frame;
typedef char check_m11_playanimationinterpolated_frame[(sizeof(void *) != 4 || sizeof(M11_PlayAnimationInterpolated_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 clip;
    u8 unknown16[2];
} M11_PlayAnimationSegment_Frame;
typedef char check_m11_playanimationsegment_frame[(sizeof(void *) != 4 || sizeof(M11_PlayAnimationSegment_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 actor;
    u8 unknown18[4];
} M11_ReportCharacterKilled_Frame;
typedef char check_m11_reportcharacterkilled_frame[(sizeof(void *) != 4 || sizeof(M11_ReportCharacterKilled_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 actor;
    u8 unknown18[4];
} M11_ReportCharacterKilled2_Frame;
typedef char check_m11_reportcharacterkilled2_frame[(sizeof(void *) != 4 || sizeof(M11_ReportCharacterKilled2_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 pathFlags;
        struct {
            u8 initDirPos : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 path;
} M11_SetCarPath_Frame;
typedef char check_m11_setcarpath_frame[(sizeof(void *) != 4 || sizeof(M11_SetCarPath_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 stopDist;
} M11_StopCar_Frame;
typedef char check_m11_stopcar_frame[(sizeof(void *) != 4 || sizeof(M11_StopCar_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    f32 duration;
    f32 waitUntil;
} M11_WaitSeconds_Frame;
typedef char check_m11_waitseconds_frame[(sizeof(void *) != 4 || sizeof(M11_WaitSeconds_Frame) == 0x1c) ? 1 : -1];


extern const SCRIPTCREATOR __ob_script_Alllevels_Armed;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_CleanGlassWithCloth_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_CleanTableWithCloth_fc;
extern const FUNCTIONCONTROLLER Alllevels_Armedbartender_ServeDrinkToGuest_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Armedbartender;
extern const SCRIPTCREATOR __ob_script_Alllevels_Baseboid;
extern const STATECONTROLLER Alllevels_Basefunc_FollowPathState;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Basefunc;
extern const FUNCTIONCONTROLLER Alllevels_Basefunc_WalkToWaypoint_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Cameraguard;
extern const SCRIPTCREATOR __ob_script_Alllevels_Civilian;
extern const SCRIPTCREATOR __ob_script_Alllevels_Guard;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItem100Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItem120Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItem75Animation_fc;
extern const FUNCTIONCONTROLLER Alllevels_Human_PlaceRightHandItemDefaultAnimation_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Human;
extern const SCRIPTCREATOR __ob_script_Alllevels_Kissingcouple;
extern const SCRIPTCREATOR __ob_script_Alllevels_Levelcontrol;
extern const SCRIPTCREATOR __ob_script_Alllevels_Perceptionconverter;
extern const SCRIPTCREATOR __ob_script_Alllevels_Radiocontroller;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Barguest;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Lookaround;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Object;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Piss;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playanim;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playoneliner;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Playubanim;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Sitdown;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Smoking;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Wait;
extern const SCRIPTCREATOR __ob_script_Alllevels_Useable_Useable_Waypointnotify;
extern const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_MoveCarToAndWait_fc;
extern const SCRIPTCREATOR __ob_script_Alllevels_Vehicles_Car;
extern const SCRIPTCREATOR __ob_script_M11_M11_Agentcia;
extern const SCRIPTCREATOR __ob_script_M11_M11_Barfingguy;
extern const SCRIPTCREATOR __ob_script_M11_M11_Bargirl;
extern const SCRIPTCREATOR __ob_script_M11_M11_Bartenderassassin;
extern const SCRIPTCREATOR __ob_script_M11_M11_Bartenderdualcontroller;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguard;
extern const SCRIPTCREATOR __ob_script_M11_M11_Baseguest;
extern const STATECONTROLLER M11_M11_Baseguest_WalkToViewingSpotState;
extern const SCRIPTCREATOR __ob_script_M11_M11_Cameraguard;
extern const SCRIPTCREATOR __ob_script_M11_M11_Chef;
extern const SCRIPTCREATOR __ob_script_M11_M11_Cuddlingguest;
extern const SCRIPTCREATOR __ob_script_M11_M11_Dancingguest;
extern const SCRIPTCREATOR __ob_script_M11_M11_Drinkingguest;
extern const SCRIPTCREATOR __ob_script_M11_M11_Entranceguard;
extern const SCRIPTCREATOR __ob_script_M11_M11_Friskguard;
extern const SCRIPTCREATOR __ob_script_M11_M11_Friskguardvip;
extern const SCRIPTCREATOR __ob_script_M11_M11_Guardbartenderassasin;
extern const SCRIPTCREATOR __ob_script_M11_M11_Guystrikingout;
extern const SCRIPTCREATOR __ob_script_M11_M11_Karokecontroller;
extern const SCRIPTCREATOR __ob_script_M11_M11_Lapdance;
extern const SCRIPTCREATOR __ob_script_M11_M11_Levelcontrol;
extern const SCRIPTCREATOR __ob_script_M11_M11_Limo;
extern const SCRIPTCREATOR __ob_script_M11_M11_Partyarranger;
extern const SCRIPTCREATOR __ob_script_M11_M11_Partygirlassassin;
extern const SCRIPTCREATOR __ob_script_M11_M11_Projectorcontroller;
extern const SCRIPTCREATOR __ob_script_M11_M11_Pyrocontroller;
extern const SCRIPTCREATOR __ob_script_M11_M11_Pyrorigcontroller;
extern const SCRIPTCREATOR __ob_script_M11_M11_Receptionofficeguard;
extern const SCRIPTCREATOR __ob_script_M11_M11_Shark;
extern const SCRIPTCREATOR __ob_script_M11_M11_Sleepingcook;
extern const SCRIPTCREATOR __ob_script_M11_M11_Topfloorbartender;
extern const SCRIPTCREATOR __ob_script_M11_M11_Waiter;
extern const SCRIPTCREATOR __ob_script_M11_M11_Waitress;
extern const SCRIPTCREATOR __ob_script_M11_Use_Heavenbarguest;
extern const SCRIPTCREATOR __ob_script_M11_Use_Hellbarguest;
extern REF Alllevels_Perceptionconverter_savedHitman;
extern REF Alllevels_Baseboid_savedHitman;

const FUNCTIONCONTROLLER Alllevels_Armedbartender_RunBartenderRoutine_fc;
const FUNCTIONCONTROLLER M11_PlayAnimationInterpolated_fc;
const FUNCTIONCONTROLLER M11_PlayAnimationSegment_fc;
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForMovementToFinish_fc;
const FUNCTIONCONTROLLER M11_FollowWaypointListOneWay_fc;
const FUNCTIONCONTROLLER M11_CheckDropHeight_fc;
const FUNCTIONCONTROLLER M11_ReportCharacterKilled_fc;
const FUNCTIONCONTROLLER M11_ReportCharacterKilled2_fc;
const FUNCTIONCONTROLLER SendDamagePerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsMovementVisible_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit25_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit22_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit18_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit26_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit20_fc;
const FUNCTIONCONTROLLER SendPerception_fc;
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClearPriorityOverride_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_FollowPath_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarPath_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarSpeedMultiplier_fc;
const FUNCTIONCONTROLLER M11_StopCar_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarAnimEnds_fc;
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarStartsMoving_fc;
const FUNCTIONCONTROLLER M11_WaitUntilCarArrives_fc;
const FUNCTIONCONTROLLER M11_WalkToViewingSpotWhenLevelControlAllows_fc;
const FUNCTIONCONTROLLER M11_WaitSeconds_fc;
const FUNCTIONCONTROLLER M11_PlaceAndActivateTarget_fc;
const FUNCTIONCONTROLLER TerminateState_run_fc;
const STATECONTROLLER TerminateState;
f32 Alllevels_Armedbartender_RunBartenderRoutine(ScriptState *pSS);
f32 M11_PlayAnimationInterpolated(ScriptState *pSS);
f32 M11_PlayAnimationSegment(ScriptState *pSS);
f32 Alllevels_Basefunc_WaitForMovementToFinish(ScriptState *pSS);
f32 M11_FollowWaypointListOneWay(ScriptState *pSS);
f32 M11_CheckDropHeight(ScriptState *pSS);
f32 M11_ReportCharacterKilled(ScriptState *pSS);
f32 M11_ReportCharacterKilled2(ScriptState *pSS);
f32 SendDamagePerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_SetMinInterestLevel(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_IsMovementVisible(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit25(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit22(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit18(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit26(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_HasLastVisualKindBit20(ScriptState *pSS);
f32 SendPerception(ScriptState *pSS);
f32 Alllevels_Perceptionconverter_ClearPriorityOverride(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_FollowPath(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_SetCarPath(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_SetCarSpeedMultiplier(ScriptState *pSS);
f32 M11_StopCar(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_WaitUntilCarAnimEnds(ScriptState *pSS);
f32 Alllevels_Vehicles_Car_WaitUntilCarStartsMoving(ScriptState *pSS);
f32 M11_WaitUntilCarArrives(ScriptState *pSS);
f32 M11_WalkToViewingSpotWhenLevelControlAllows(ScriptState *pSS);
f32 M11_WaitSeconds(ScriptState *pSS);
f32 M11_PlaceAndActivateTarget(ScriptState *pSS);
f32 TerminateState_run(ScriptState *pSS);

const FUNCTIONCONTROLLER Alllevels_Armedbartender_RunBartenderRoutine_fc = { Alllevels_Armedbartender_RunBartenderRoutine, sizeof(M11_RunBartenderRoutine_Frame), SC_LOCALS_SIZE(M11_RunBartenderRoutine_Frame, frameFlags), 0 };
const FUNCTIONCONTROLLER M11_PlayAnimationInterpolated_fc = { M11_PlayAnimationInterpolated, sizeof(M11_PlayAnimationInterpolated_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_PlayAnimationSegment_fc = { M11_PlayAnimationSegment, sizeof(M11_PlayAnimationSegment_Frame), 0, 0 };
static unsigned short Alllevels_Basefunc_WaitForMovementToFinish_fc_strings[] = { FIXUP_CODEPOINTERS_ALT, SC_MEMBER_OFFSET(M11_RunFollowUpAfterMove_Frame, followUpController), SC_MEMBER_END(M11_RunFollowUpAfterMove_Frame, followUpController), FIXUP_END };
const FUNCTIONCONTROLLER Alllevels_Basefunc_WaitForMovementToFinish_fc = { Alllevels_Basefunc_WaitForMovementToFinish, sizeof(M11_RunFollowUpAfterMove_Frame), 0, Alllevels_Basefunc_WaitForMovementToFinish_fc_strings };
static unsigned short M11_FollowWaypointListOneWay_fc_strings[] = { FIXUP_CODEPOINTERS, SC_MEMBER_OFFSET(M11_FollowWaypointListOneWay_Frame, nextState), SC_MEMBER_END(M11_FollowWaypointListOneWay_Frame, nextState), FIXUP_END };
const FUNCTIONCONTROLLER M11_FollowWaypointListOneWay_fc = { M11_FollowWaypointListOneWay, sizeof(M11_FollowWaypointListOneWay_Frame), SC_LOCALS_SIZE(M11_FollowWaypointListOneWay_Frame, controller), M11_FollowWaypointListOneWay_fc_strings };
const FUNCTIONCONTROLLER M11_CheckDropHeight_fc = { M11_CheckDropHeight, sizeof(M11_CheckDropHeight_Frame), SC_LOCALS_SIZE(M11_CheckDropHeight_Frame, measuredHeight), 0 };
const FUNCTIONCONTROLLER M11_ReportCharacterKilled_fc = { M11_ReportCharacterKilled, sizeof(M11_ReportCharacterKilled_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_ReportCharacterKilled2_fc = { M11_ReportCharacterKilled2, sizeof(M11_ReportCharacterKilled2_Frame), 0, 0 };
const FUNCTIONCONTROLLER SendDamagePerception_fc = { SendDamagePerception, sizeof(SendDamagePerception_Frame), SC_LOCALS_SIZE(SendDamagePerception_Frame, interest), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_SetMinInterestLevel_fc = { Alllevels_Perceptionconverter_SetMinInterestLevel, sizeof(M11_SetDialogueMode_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_IsMovementVisible_fc = { Alllevels_Perceptionconverter_IsMovementVisible, sizeof(M11_IsMovementVisible_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit25_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit25, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit25_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit22_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit22, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit22_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit18_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit18, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit18_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit26_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit26, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit26_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_HasLastVisualKindBit20_fc = { Alllevels_Perceptionconverter_HasLastVisualKindBit20, sizeof(Alllevels_Perceptionconverter_HasLastVisualKindBit20_Frame), 0, 0 };
const FUNCTIONCONTROLLER SendPerception_fc = { SendPerception, sizeof(ScriptSendPerceptionFrame), SC_LOCALS_SIZE(ScriptSendPerceptionFrame, perception), 0 };
const FUNCTIONCONTROLLER Alllevels_Perceptionconverter_ClearPriorityOverride_fc = { Alllevels_Perceptionconverter_ClearPriorityOverride, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_FollowPath_fc = { Alllevels_Vehicles_Car_FollowPath, sizeof(M11_SetCarPathAndDriveToPathEnd_Frame), SC_LOCALS_SIZE(M11_SetCarPathAndDriveToPathEnd_Frame, endX), 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarPath_fc = { Alllevels_Vehicles_Car_SetCarPath, sizeof(M11_SetCarPath_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_SetCarSpeedMultiplier_fc = { Alllevels_Vehicles_Car_SetCarSpeedMultiplier, sizeof(M11_SetCarSpeedMultiplier_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_StopCar_fc = { M11_StopCar, sizeof(M11_StopCar_Frame), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarAnimEnds_fc = { Alllevels_Vehicles_Car_WaitUntilCarAnimEnds, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER Alllevels_Vehicles_Car_WaitUntilCarStartsMoving_fc = { Alllevels_Vehicles_Car_WaitUntilCarStartsMoving, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_WaitUntilCarArrives_fc = { M11_WaitUntilCarArrives, sizeof(LocalVarEntry), 0, 0 };
static unsigned short __ob_rt_transition_strings[] = { FIXUP_ENTERS, 0, sizeof(ScriptStateTransitionFrame), FIXUP_END };
const FUNCTIONCONTROLLER __ob_rt_transition = { __ob_rt_transition_function, sizeof(ScriptStateTransitionFrame), 0, __ob_rt_transition_strings };
static unsigned short __ob_rt_change_state_strings[] = { FIXUP_ENTERS, 0, sizeof(ScriptStateTransitionFrame), FIXUP_END };
const FUNCTIONCONTROLLER __ob_rt_change_state = { __ob_rt_change_state_function, sizeof(ScriptStateTransitionFrame), 0, __ob_rt_change_state_strings };
const FUNCTIONCONTROLLER M11_WalkToViewingSpotWhenLevelControlAllows_fc = { M11_WalkToViewingSpotWhenLevelControlAllows, sizeof(M11_WalkToViewingSpotWhenLevelControlAllows_Frame), SC_LOCALS_SIZE(M11_WalkToViewingSpotWhenLevelControlAllows_Frame, levelControlState), 0 };
const FUNCTIONCONTROLLER M11_WaitSeconds_fc = { M11_WaitSeconds, sizeof(M11_WaitSeconds_Frame), SC_LOCALS_SIZE(M11_WaitSeconds_Frame, waitUntil), 0 };
const FUNCTIONCONTROLLER M11_PlaceAndActivateTarget_fc = { M11_PlaceAndActivateTarget, sizeof(M11_PlaceAndActivateTarget_Frame), SC_LOCALS_SIZE(M11_PlaceAndActivateTarget_Frame, unknown14), 0 };
const FUNCTIONCONTROLLER TerminateState_run_fc = { TerminateState_run, sizeof(LocalVarEntry), 0, 0 };
const STATECONTROLLER TerminateState = { &TerminateState_run_fc, 0, 0, 0, 0, 0, 0, 0, 0 };
const struct {
    u32 reserved;
    const SCRIPTCREATOR *const creators[59];
} __ob_scene_creators = {
    0x3B4U,
    {
        &__ob_script_Alllevels_Baseboid,
        &__ob_script_Alllevels_Useable_Useable_Barguest,
        &__ob_script_Alllevels_Useable_Useable_Lookaround,
        &__ob_script_Alllevels_Useable_Useable_Object,
        &__ob_script_Alllevels_Useable_Useable_Piss,
        &__ob_script_Alllevels_Useable_Useable_Playanim,
        &__ob_script_Alllevels_Useable_Useable_Playoneliner,
        &__ob_script_Alllevels_Useable_Useable_Playubanim,
        &__ob_script_Alllevels_Useable_Useable_Sitdown,
        &__ob_script_Alllevels_Useable_Useable_Smoking,
        &__ob_script_Alllevels_Useable_Useable_Wait,
        &__ob_script_Alllevels_Useable_Useable_Waypointnotify,
        &__ob_script_Alllevels_Kissingcouple,
        &__ob_script_Alllevels_Cameraguard,
        &__ob_script_Alllevels_Armedbartender,
        &__ob_script_Alllevels_Radiocontroller,
        &__ob_script_M11_M11_Agentcia,
        &__ob_script_M11_M11_Barfingguy,
        &__ob_script_M11_M11_Bargirl,
        &__ob_script_M11_M11_Bartenderassassin,
        &__ob_script_M11_M11_Bartenderdualcontroller,
        &__ob_script_M11_M11_Baseguard,
        &__ob_script_M11_M11_Baseguest,
        &__ob_script_M11_M11_Entranceguard,
        &__ob_script_M11_M11_Cameraguard,
        &__ob_script_M11_M11_Chef,
        &__ob_script_M11_M11_Cuddlingguest,
        &__ob_script_M11_M11_Dancingguest,
        &__ob_script_M11_M11_Drinkingguest,
        &__ob_script_M11_M11_Friskguard,
        &__ob_script_M11_M11_Friskguardvip,
        &__ob_script_M11_M11_Guardbartenderassasin,
        &__ob_script_M11_M11_Guystrikingout,
        &__ob_script_M11_M11_Lapdance,
        &__ob_script_M11_M11_Levelcontrol,
        &__ob_script_M11_M11_Limo,
        &__ob_script_M11_M11_Karokecontroller,
        &__ob_script_M11_M11_Partyarranger,
        &__ob_script_M11_M11_Partygirlassassin,
        &__ob_script_M11_M11_Projectorcontroller,
        &__ob_script_M11_M11_Pyrocontroller,
        &__ob_script_M11_M11_Pyrorigcontroller,
        &__ob_script_M11_M11_Receptionofficeguard,
        &__ob_script_M11_M11_Shark,
        &__ob_script_M11_M11_Sleepingcook,
        &__ob_script_M11_M11_Topfloorbartender,
        &__ob_script_M11_M11_Waiter,
        &__ob_script_M11_M11_Waitress,
        &__ob_script_M11_Use_Hellbarguest,
        &__ob_script_M11_Use_Heavenbarguest,
        &__ob_script_Alllevels_Levelcontrol,
        &__ob_script_Alllevels_Perceptionconverter,
        &__ob_script_Alllevels_Basefunc,
        &__ob_script_Alllevels_Vehicles_Car,
        &__ob_script_Alllevels_Human,
        &__ob_script_Alllevels_Civilian,
        &__ob_script_Alllevels_Armed,
        &__ob_script_Alllevels_Guard,
        0,
    }
};

typedef union {
    Alllevels_Armedbartender_CleanGlassWithCloth_Frame Alllevels_Armedbartender_CleanGlassWithCloth;
    Alllevels_Armedbartender_CleanTableWithCloth_Frame Alllevels_Armedbartender_CleanTableWithCloth;
    Alllevels_Armedbartender_PutAwayGlassesAndCloths_Frame Alllevels_Armedbartender_PutAwayGlassesAndCloths;
    Alllevels_Armedbartender_ServeDrinkToGuest_Frame Alllevels_Armedbartender_ServeDrinkToGuest;
    Alllevels_Basefunc_PlayAnimationSegmentAndWait_Frame Alllevels_Basefunc_PlayAnimationSegmentAndWait;
    Alllevels_Basefunc_WalkToWaypoint_Frame Alllevels_Basefunc_WalkToWaypoint;
} Alllevels_Armedbartender_RunBartenderRoutine_Children;

enum { VSlot_CopyActorToReference = 50 };

f32 Alllevels_Armedbartender_RunBartenderRoutine(ScriptState *pSS) {
    typedef struct { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1; } FlagBits8;
    struct ArmedBartenderVars {
        u8 pad_000[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, bartenderFlags)];
        union {
            u32 word;
            struct {
                u8 flagsLow;
                u8 speechIndex;
                u8 pad[2];
            } bytes;
        } stateWord;
        u8 pad_2A4[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, glassRequester) - SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, glassCloth)];
        s32 speechArg;
        u8 pad_2AC[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, guestScript) - SC_MEMBER_END(Alllevels_Armedbartender_Variables, glassRequester)];
        s32 workCounter;
        u8 pad_2B4[SC_MEMBER_OFFSET(Alllevels_Armedbartender_Variables, stand) - SC_MEMBER_END(Alllevels_Armedbartender_Variables, guestScript)];
        anim idleAnim;
        REF barPoint;
    };
    struct BartenderWorkFrame {
        LocalVarEntry header;
        volatile FlagBits8 flags;
        u8 pad_15[3];
        volatile f32 randomRoll;
        SC_POINTER_TYPED_WORD(void *volatile) moveResult;
    };
    struct MoveToPointArgs {
        LocalVarEntry header;
        SC_POINTER_TYPED_WORD(void *)result;
        volatile FlagBits8 flags;
        u8 pad_19[3];
        uptr target;
        const FUNCTIONCONTROLLER *callback;
    };
    struct FacePointArgs {
        LocalVarEntry header;
        FlagBits8 result;
        volatile FlagBits8 flags;
        u8 pad_16[2];
        f32 duration;
        REF target;
    };
    struct SpeechCallArgs {
        LocalVarEntry header;
        u8 speechIndex;
        u8 pad_15[3];
        s32 speechArg;
    };
    struct PlayAnimArgs {
        LocalVarEntry header;
        s32 mode;
        anim clip;
    };
    typedef char check_m11_bartender_work_layout[(sizeof(void *) != 4 || (sizeof(struct ArmedBartenderVars) == 0x2C4 && sizeof(struct BartenderWorkFrame) == 0x20 && sizeof(struct MoveToPointArgs) == 0x24 && sizeof(struct FacePointArgs) == 0x20 && sizeof(struct SpeechCallArgs) == 0x1C && sizeof(struct PlayAnimArgs) == 0x1C)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    struct ArmedBartenderVars *vars = (struct ArmedBartenderVars *)pSS->m_pScriptVariables;
    struct BartenderWorkFrame *frame = (struct BartenderWorkFrame *)pFrame;
    u16 frameSize = sizeof(Alllevels_Armedbartender_RunBartenderRoutine_Children);

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 virtSize;
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        virtSize = SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference)->m_lInputSize;
        if (frameSize < virtSize) {
            frameSize = virtSize;
        }
        pFrame->m_pNextVariables = SF.Alloc(frameSize);
        if (pFrame->m_pNextVariables == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        volatile struct MoveToPointArgs *moveArgs = (volatile struct MoveToPointArgs *)pFrame->m_pNextVariables;
        vars->workCounter = 0;
        moveArgs->target = vars->barPoint;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        moveArgs->callback = NULL;
        moveArgs->flags.b0 = 0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Basefunc_WalkToWaypoint_fc);
        return SC_CONTINUE;
    }
    case 2: {
        volatile struct FacePointArgs *faceArgs = (volatile struct FacePointArgs *)pFrame->m_pNextVariables;
        frame->moveResult = ((const struct MoveToPointArgs *)faceArgs)->result;
        faceArgs->target = vars->barPoint;
        faceArgs->flags.b0 = 0;
        ((struct FacePointArgs *)pFrame->m_pNextVariables)->duration = 10.0f;
        __ob_rt_call(pSS, pFrame, 3, SC_VIRTUAL_FUNCTION(pSS, VSlot_CopyActorToReference));
        return SC_CONTINUE;
    }
    case 3:
        frame->flags.b0 = ((const struct FacePointArgs *)pFrame->m_pNextVariables)->result.b0;
        __ob_rt_call(pSS, pFrame, 4, &Alllevels_Armedbartender_PutAwayGlassesAndCloths_fc);
        return SC_CONTINUE;
    case 4:
        if (vars->stateWord.word & 2) {
            volatile struct SpeechCallArgs *speechArgs = (volatile struct SpeechCallArgs *)pFrame->m_pNextVariables;
            speechArgs->speechArg = vars->speechArg;
            speechArgs->speechIndex = vars->stateWord.bytes.speechIndex;
            __ob_rt_call(pSS, pFrame, 5, &Alllevels_Armedbartender_ServeDrinkToGuest_fc);
            return SC_CONTINUE;
        }
    case 5:
        frame->randomRoll = ScriptImports.Engine__Random();
        if (frame->randomRoll < 0.15f) {
            __ob_rt_call(pSS, pFrame, 6, &Alllevels_Armedbartender_CleanGlassWithCloth_fc);
            return SC_CONTINUE;
        }
        __ob_rt_call(pSS, pFrame, 7, &Alllevels_Armedbartender_CleanTableWithCloth_fc);
        return SC_CONTINUE;
    case 6:
    case 7:
        if (vars->stateWord.word & 2) {
            volatile struct SpeechCallArgs *speechArgs = (volatile struct SpeechCallArgs *)pFrame->m_pNextVariables;
            speechArgs->speechArg = vars->speechArg;
            speechArgs->speechIndex = vars->stateWord.bytes.speechIndex;
            __ob_rt_call(pSS, pFrame, 8, &Alllevels_Armedbartender_ServeDrinkToGuest_fc);
            return SC_CONTINUE;
        }
    case 8: {
        volatile struct PlayAnimArgs *animArgs = (volatile struct PlayAnimArgs *)pFrame->m_pNextVariables;
        animArgs->clip = vars->idleAnim;
        animArgs->mode = ANIMCON_StopMatching;
        __ob_rt_call(pSS, pFrame, 9, &Alllevels_Basefunc_PlayAnimationSegmentAndWait_fc);
        return SC_CONTINUE;
    }
    case 9:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_PlayAnimationInterpolated(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_PlayAnimationInterpolated_Frame *frame;
    const volatile M11_PlayAnimationInterpolated_Frame *vframe;
    s32 playbackId;
    Alllevels_Baseboid_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_PlayAnimationInterpolated_Frame *)pFrame;
    vframe = (const volatile M11_PlayAnimationInterpolated_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playaniminterpolated(pSS->m_rThis, (s16)vframe->clip, &frame->position, &frame->direction, vframe->land, vframe->start, vframe->end, vframe->speed, vframe->playbackMode);
        pScriptVariables->secondaryAnimId = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->boidFlags & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M11_PlayAnimationSegment(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_PlayAnimationSegment_Frame *vframe;
    s32 playbackId;
    Alllevels_Baseboid_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_PlayAnimationSegment_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pSS->m_Flags |= SC_DEFER_ASYNC_CALLS;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->secondaryAnimId = 0;
        pScriptVariables->secondaryAnimPlaying = 0;
        playbackId = ScriptImports.Zlink__Playanimsegment(pSS->m_rThis, (s16)vframe->clip, ANIMCON_StopMatching, 0.0f, -1.0f, 1.0f);
        pScriptVariables->secondaryAnimId = playbackId;
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (playbackId != 0) {
        case 2:
            if (!(pScriptVariables->boidFlags & 2) && !(pSS->m_Flags & SC_IN_MESSAGE)) {
                pFrame->m_lFunctionIndex = 2;
                return SC_YIELD;
            }
        }
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Basefunc_WaitForMovementToFinish(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_RunFollowUpAfterMove_Frame *frame;
    const volatile M11_RunFollowUpAfterMove_Frame *vframe;
    LocalVarEntry *child;
    u16 flags;
    u16 inputSize;
    Alllevels_Basefunc_Variables *pScriptVariables;

    inputSize = 0;
    pFrame = __ob_rt_frame(pSS);
    frame = (M11_RunFollowUpAfterMove_Frame *)pFrame;
    vframe = (const volatile M11_RunFollowUpAfterMove_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        if (vframe->followUpController != NULL) {
            inputSize = vframe->followUpController->m_lInputSize;
        }
        if (inputSize != 0) {
            child = SF.Alloc(inputSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = inputSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vframe->followUpController == NULL) {
        case 2:
            if (pScriptVariables->pathStatus == 0) {
                flags = pSS->m_Flags;
                if (!(flags & SC_NO_MESSAGES)) {
                    if (!(flags & SC_IN_MESSAGE)) {
                        pFrame->m_lFunctionIndex = 2;
                        return SC_YIELD;
                    }
                }
            }
        } else {
            for (;;) {
            case 3:
            case 4:
            case 6:
                if (pScriptVariables->pathStatus == 0) {
                    if (__ob_rt_check_timeout(pSS, 5)) {
                        return 0.0f;
                    }
                case 5:
                    if (vframe->followUpController == NULL) {
                        continue;
                    }
                    __ob_rt_call(pSS, pFrame, 6, vframe->followUpController);
                    return SC_CONTINUE;
                } else {
                case 7:
resume_case_7:
                    frame->savedPathStatus = pScriptVariables->pathStatus;
                    goto cleanup_next_frame;
                }
            }
        }
        goto resume_case_7;
    }
cleanup_next_frame:
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    return __ob_rt_return(pSS);
}

f32 M11_FollowWaypointListOneWay(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_FollowWaypointListOneWay_Frame *frame;
    const volatile M11_FollowWaypointListOneWay_Frame *vframe;
    LocalVarEntry *child;
    Alllevels_Basefunc_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_FollowWaypointListOneWay_Frame *)pFrame;
    vframe = (const volatile M11_FollowWaypointListOneWay_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->pathEndState = (sptr)vframe->nextState;
        frame->controller = ScriptImports.Zgeom__Getcontroller((*(ScriptReference *)&pSS->m_rThis), "PathFollower");
        pScriptVariables->pathtype = ScriptImports.Pathfollower__Getpathtype(vframe->controller);
        ScriptImports.Pathfollower__Setpathtype(vframe->controller, eScriptPathType_ONEWAY);
        ScriptImports.Pathfollower__Setexternalwaypointlist(vframe->controller, vframe->waypointList);
        ScriptImports.Pathfollower__Useclosestonstart(vframe->controller, 0);
        pScriptVariables->idleState = &Alllevels_Basefunc_FollowPathState;
        pScriptVariables->pathReached = 1;
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &Alllevels_Basefunc_FollowPathState;
        __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 2:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_CheckDropHeight(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        u8 dropLocals[0x10];
    } DropArguments;
    typedef struct {
        LocalVarEntry header;
        ScriptArgumentWord result;
        f32 measuredHeight;
        f32 reachHeight;
        v3 collisionPoint;
    } DropHeightFrame;
    typedef char check_drop_arguments[(sizeof(void *) != 4 || sizeof(DropArguments) == 0x28) ? 1 : -1];
    typedef char check_drop_height_frame[(sizeof(void *) != 4 || sizeof(DropHeightFrame) == 0x2C) ? 1 : -1];
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DropHeightFrame *frame = (DropHeightFrame *)pFrame;
    volatile DropHeightFrame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *child = SF.Alloc(sizeof(DropArguments));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(DropArguments);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        f32 maximumReach = 130.0f;
        frame->measuredHeight = ScriptImports.Zhm3Actor__Chkcolibeforeactor(
            pSS->m_rThis, 50.0f, maximumReach, &frame->collisionPoint);
        if (maximumReach < saved->measuredHeight) {
            frame->measuredHeight = maximumReach;
        }
        frame->reachHeight = saved->measuredHeight;
        if (saved->reachHeight < 85.0f) {
            if (saved->reachHeight < 10.0f) {
                ((DropArguments *)pFrame->m_pNextVariables)->result = frame->result;
                __ob_rt_call(pSS, pFrame, 2, &Alllevels_Human_PlaceRightHandItemDefaultAnimation_fc);
                return SC_CONTINUE;
            } else {
                ((DropArguments *)pFrame->m_pNextVariables)->result = frame->result;
                __ob_rt_call(pSS, pFrame, 3, &Alllevels_Human_PlaceRightHandItem75Animation_fc);
                return SC_CONTINUE;
            }
        } else {
            if (saved->reachHeight < 110.0f) {
                ((DropArguments *)pFrame->m_pNextVariables)->result = frame->result;
                __ob_rt_call(pSS, pFrame, 4, &Alllevels_Human_PlaceRightHandItem100Animation_fc);
                return SC_CONTINUE;
            } else {
                ((DropArguments *)pFrame->m_pNextVariables)->result = frame->result;
                __ob_rt_call(pSS, pFrame, 5, &Alllevels_Human_PlaceRightHandItem120Animation_fc);
                return SC_CONTINUE;
            }
        }
    }
    case 2: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 3: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 4: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    case 5: {
        LocalVarEntry *next = pFrame->m_pNextVariables;
        SF.Free(next);
        pFrame->m_pNextVariables = NULL;
        return __ob_rt_return(pSS);
    }
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_ReportCharacterKilled(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_ReportCharacterKilled_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_ReportCharacterKilled_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Characterkilled(vframe->actor);
    }
    return __ob_rt_return(pSS);
}

f32 M11_ReportCharacterKilled2(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_ReportCharacterKilled2_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_ReportCharacterKilled2_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Silevelcontrol__Characterkilled(vframe->actor);
    }
    return __ob_rt_return(pSS);
}

f32 SendDamagePerception(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        REF damageSource;
        eInterestlevel interest;
        ScriptPerception perception;
    } DamagePerceptionFrame;
    typedef struct {
        LocalVarEntry header;
        eInterestlevel interest;
        eInterestlevel initialInterest;
        ScriptPerception perception;
    } ClassifyPerceptionFrame;
    typedef char check_damage_perception_layout[(sizeof(void *) != 4 ||
                                                    (SC_MEMBER_OFFSET(DamagePerceptionFrame, damageSource) == 0x14 &&
                                                        SC_MEMBER_OFFSET(DamagePerceptionFrame, interest) == 0x18 &&
                                                        SC_MEMBER_OFFSET(DamagePerceptionFrame, perception) == 0x1C &&
                                                        SC_MEMBER_OFFSET(ClassifyPerceptionFrame, interest) == 0x14 &&
                                                        SC_MEMBER_OFFSET(ClassifyPerceptionFrame, initialInterest) == 0x18 &&
                                                        SC_MEMBER_OFFSET(ClassifyPerceptionFrame, perception) == 0x1C &&
                                                        sizeof(DamagePerceptionFrame) == 0x44 &&
                                                        sizeof(ClassifyPerceptionFrame) == 0x44))
            ? 1
            : -1];
    enum { ClassifyPerception = 13 };
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    DamagePerceptionFrame *frame = (DamagePerceptionFrame *)pFrame;
    volatile DamagePerceptionFrame *saved = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        u16 frameSize = SC_VIRTUAL_FUNCTION(pSS, ClassifyPerception)->m_lInputSize;
        if (frameSize != 0) {
            LocalVarEntry *child = SF.Alloc(frameSize);
            pFrame->m_pNextVariables = child;
            if (child == NULL) {
                pFrame->m_lFunctionIndex = 0;
                return 0.0f;
            }
        }
        pFrame->m_lNextVariablesSize = frameSize;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    }
    case 1: {
        ClassifyPerceptionFrame *child;
        saved->perception.type = ePerceptionType_Damage;
        saved->perception.distance = 0.0f;
        ScriptImports.Scene__Getobjectposition(&frame->perception.pos, pSS->m_rThis);
        child = (ClassifyPerceptionFrame *)pFrame->m_pNextVariables;
        saved->perception.source = saved->damageSource;
        saved->perception.level = eInterestlevel_Threatening;
        child->perception = frame->perception;
        child->initialInterest = saved->perception.level;
        __ob_rt_call(pSS, pFrame, 2, SC_VIRTUAL_FUNCTION(pSS, ClassifyPerception));
        return SC_CONTINUE;
    }
    case 2: {
        union {
            volatile ScriptPerception snapshot;
            ScriptPerception payload;
        } packet;
        ScriptPerception report;
        REF actor;
        saved->interest = ((const volatile ClassifyPerceptionFrame *)pFrame->m_pNextVariables)->interest;
        saved->perception.level = saved->interest;
        saved->perception.dress = 0;
        saved->perception.time = ScriptImports.Engine__Gettime();
        saved->perception.info = ePerceptionInfo_NONE;
        if (saved->perception.source == Alllevels_Perceptionconverter_savedHitman &&
            (ScriptImports.Zhm3Actor__Ishitmanvisible(pSS->m_rThis) ||
                ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, Alllevels_Perceptionconverter_savedHitman) < 300.0f)) {
            saved->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        }
        {
            volatile ScriptPerception *copy = &report;
            ePerceptionType type;
            f32 distance;
            f32 z;
            REF source;
            eInterestlevel level;
            ScriptReference dress;
            f32 time;
            ePerceptionInfo info;
            type = saved->perception.type;
            distance = saved->perception.distance;
            actor = ((const volatile ScriptState *)pSS)->m_rThis;
            report.distance = distance;
            copy->type = type;
            copy->pos.x = saved->perception.pos.x;
            copy->pos.y = saved->perception.pos.y;
            z = saved->perception.pos.z;
            source = saved->perception.source;
            copy->pos.z = z;
            copy->source = source;
            level = saved->perception.level;
            dress = saved->perception.dress;
            copy->level = level;
            time = saved->perception.time;
            copy->dress = dress;
            info = saved->perception.info;
            copy->time = time;
            copy->info = info;
        }
        packet.snapshot = report;
        SF.SendScriptCommand(actor, MSG_perception, &packet.payload, actor);
        if (__ob_rt_check_timeout(pSS, 3)) {
            return 0.0f;
        }
    }
    case 3:
        break;
    }
    if (pFrame->m_lNextVariablesSize != 0) {
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_SetMinInterestLevel(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_SetDialogueMode_Frame *vframe;
    Alllevels_Human_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_SetDialogueMode_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->speechContext = vframe->dialogueMode;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_IsMovementVisible(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        enum {
            VISIBLE_Near = 0x10,
            VISIBLE_RunningTooLong = 0x200,
            VISIBLE_StealthyTooLong = 0x400,
            VISIBLE_Crouching = 0x10000,
            VISIBLE_Running = 0x20000,
            VISIBLE_Sneaking = 0x800000
        };
        const Alllevels_Perceptionconverter_Variables *variables = pScriptVariables;
        M11_IsMovementVisible_Frame *result = (M11_IsMovementVisible_Frame *)pFrame;
        const u32 runningNearby = VISIBLE_Near | VISIBLE_Running;
        s32 movementVisible = 0;
        u32 flags = variables->lastVisualKind;
        if ((flags & (VISIBLE_RunningTooLong | VISIBLE_StealthyTooLong | VISIBLE_Crouching | VISIBLE_Sneaking)) ||
            (flags & runningNearby) == runningNearby) {
            movementVisible = 1;
        }
        result->movementVisible = movementVisible;
    }
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit25(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit25_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit25_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x19) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit22(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit22_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit22_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x16) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit18(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit18_Frame *frame;
    Alllevels_Human_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit18_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        *(s8 *)&frame->frameFlags = ((s32)pScriptVariables->lastVisualKind >> 0x12) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit26(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit26_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit26_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x1A) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_HasLastVisualKindBit20(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_HasLastVisualKindBit20_Frame *frame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    frame = (Alllevels_Perceptionconverter_HasLastVisualKindBit20_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->isSet = ((s32)pScriptVariables->lastVisualKind >> 0x14) & 1;
    }
    return __ob_rt_return(pSS);
}

f32 SendPerception(ScriptState *pSS) {
    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    volatile ScriptSendPerceptionFrame *frame = (volatile ScriptSendPerceptionFrame *)pFrame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1: {
        union {
            volatile ScriptPerception snapshot;
            ScriptPerception payload;
        } packet;
        ScriptPerception report;
        REF actor;
        frame->perception.type = frame->type;
        frame->perception.level = frame->level;
        frame->perception.distance = ScriptImports.Zgeom__Getdistancetoobject(pSS->m_rThis, frame->obj);
        ScriptImports.Scene__Getobjectposition((v3 *)&frame->perception.pos, frame->obj);
        frame->perception.source = frame->obj;
        frame->perception.dress = 0;
        if (frame->obj == Alllevels_Perceptionconverter_savedHitman) {
            frame->perception.dress = ScriptImports.Silevelcontrol__Getcurrenthitmansuit();
        }
        frame->perception.time = ScriptImports.Engine__Gettime();
        frame->perception.info = frame->info;
        actor = pSS->m_rThis;
        {
            volatile ScriptPerception *copy = &report;
            ePerceptionType type;
            f32 distance;
            f32 z;
            REF source;
            eInterestlevel level;
            ScriptReference dress;
            f32 time;
            ePerceptionInfo info;

            type = frame->perception.type;
            distance = frame->perception.distance;
            copy->type = type;
            copy->distance = distance;
            copy->pos.x = frame->perception.pos.x;
            copy->pos.y = frame->perception.pos.y;
            z = frame->perception.pos.z;
            source = frame->perception.source;
            copy->pos.z = z;
            copy->source = source;
            level = frame->perception.level;
            dress = frame->perception.dress;
            copy->level = level;
            time = frame->perception.time;
            copy->dress = dress;
            info = frame->perception.info;
            copy->time = time;
            copy->info = info;
        }
        packet.snapshot = report;
        SF.SendScriptCommand(actor, MSG_perception, &packet.payload, actor);
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    }
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Perceptionconverter_ClearPriorityOverride(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Perceptionconverter_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->hasPriorityOverride = 0;
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M11_SetCarPath_Frame Alllevels_Vehicles_Car_SetCarPath;
    Alllevels_Vehicles_Car_MoveCarToAndWait_Frame Alllevels_Vehicles_Car_MoveCarToAndWait;
} Alllevels_Vehicles_Car_FollowPath_Children;

f32 Alllevels_Vehicles_Car_FollowPath(ScriptState *pSS) {
    volatile M11_SetCarPath_Frame *next;
    LocalVarEntry *next2;
    LocalVarEntry *pFrame;
    M11_SetCarPathAndDriveToPathEnd_Frame *frame;
    volatile M11_SetCarPathAndDriveToPathEnd_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_SetCarPathAndDriveToPathEnd_Frame *)pFrame;
    vframe = (volatile M11_SetCarPathAndDriveToPathEnd_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(Alllevels_Vehicles_Car_FollowPath_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(Alllevels_Vehicles_Car_FollowPath_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (volatile M11_SetCarPath_Frame *)pFrame->m_pNextVariables;
        next->path = vframe->path;
        next->initDirPos = vframe->flag14_0;
        __ob_rt_call(pSS, pFrame, 2, &Alllevels_Vehicles_Car_SetCarPath_fc);
        return SC_CONTINUE;
    case 2:
        ScriptImports.Zcar__Getpathendpoint((v3 *)&frame->endX, pSS->m_rThis);
        next2 = pFrame->m_pNextVariables;
        *(volatile s32 *)&((Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *)next2)->destination.x = vframe->endX;
        *(volatile s32 *)&((Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *)next2)->destination.y = vframe->endY;
        *(volatile s32 *)&((Alllevels_Vehicles_Car_MoveCarToAndWait_Frame *)next2)->destination.z = vframe->endZ;
        __ob_rt_call(pSS, pFrame, 3, &Alllevels_Vehicles_Car_MoveCarToAndWait_fc);
        return SC_CONTINUE;
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 Alllevels_Vehicles_Car_SetCarPath(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_SetCarPath_Frame *frame;
    const volatile M11_SetCarPath_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_SetCarPath_Frame *)pFrame;
    vframe = (const volatile M11_SetCarPath_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zcar__Setpath(pSS->m_rThis, vframe->path, *(volatile u8 *)&frame->pathFlags & 1);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Vehicles_Car_SetCarSpeedMultiplier(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_SetCarSpeedMultiplier_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_SetCarSpeedMultiplier_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zcar__Setspeedmultiplier(pSS->m_rThis, vframe->multiplier);
    }
    return __ob_rt_return(pSS);
}

f32 M11_StopCar(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    const volatile M11_StopCar_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_StopCar_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        ScriptImports.Zcar__Stop(pSS->m_rThis, vframe->stopDist);
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Vehicles_Car_WaitUntilCarAnimEnds(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if ((pScriptVariables->carFlags & 0x10) || (pSS->m_Flags & SC_IN_MESSAGE)) {
            break;
        }
        pFrame->m_lFunctionIndex = 2;
        return SC_YIELD;
    }
    return __ob_rt_return(pSS);
}

f32 Alllevels_Vehicles_Car_WaitUntilCarStartsMoving(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if (!(pScriptVariables->carFlags & 8) || (pSS->m_Flags & SC_IN_MESSAGE)) {
            break;
        }
        pFrame->m_lFunctionIndex = 2;
        return SC_YIELD;
    }
    return __ob_rt_return(pSS);
}

f32 M11_WaitUntilCarArrives(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    Alllevels_Vehicles_Car_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
    case 2:
        if ((pScriptVariables->carFlags & 8) || (pSS->m_Flags & SC_IN_MESSAGE)) {
            break;
        }
        pFrame->m_lFunctionIndex = 2;
        return SC_YIELD;
    }
    return __ob_rt_return(pSS);
}

void __ob_rt_unwind(ScriptState *pSS) {
    AsyncCall_Struct *call = pSS->m_pAsyncCall;
    ScriptState *alien = pSS->m_pAlienCall;
    if (alien != NULL) {
        __ob_rt_unwind(alien);
    }

    while (call != NULL) {
        LocalVarEntry *frame = call->m_pLVE;
        AsyncCall_Struct *nextCall = call->m_pNext;
        if (frame->m_pFunctionController != &__ob_rt_change_state) {
            LocalVarEntry *first = frame;
            for (;;) {
                if (first == NULL || first->m_pPrevVariables == NULL) {
                    break;
                }
                LocalVarEntry *const volatile *parent = &first->m_pPrevVariables;
                first = *parent;
            }
            if (first != NULL) {
                LocalVarEntry *pending = first;
                do {
                    LocalVarEntry *next = pending->m_pNextVariables;
                    pending->m_lFunctionIndex = SC_EXIT;
                    pending = next;
                } while (pending != NULL);
            }
        }
        call = nextCall;
    }
}

float __ob_rt_return(ScriptState *pSS) {
    if (sc_uses_async_frame(pSS)) {
        AsyncCall_Struct *call = pSS->m_pAsyncCall;
        LocalVarEntry *previous = call->m_pLVE->m_pPrevVariables;
        if (previous != NULL) {
            call->m_pLVE = previous;
        } else {
            __ob_rt_free_async(pSS, call);
        }
    } else {
        pSS->m_Flags &= ~SC_DEFER_ASYNC_CALLS;
        if (pSS->m_Flags & SC_IN_MESSAGE) {
            pSS->m_pVariables->m_pFunctionController = NULL;
        } else {
            LocalVarEntry *frame = pSS->m_pVariables;
            LocalVarEntry *previous = frame->m_pPrevVariables;
            if (previous != NULL) {
                pSS->m_pVariables = previous;
            } else if (pSS->m_Flags & SC_WAITING_ON_ALIEN_CALL) {
                frame->m_pFunctionController = NULL;
            }
        }
    }
    return SC_CONTINUE;
}

float __ob_rt_change_state_function(ScriptState *pSS) {
    LocalVarEntry *frame = pSS->m_pVariables;
    ScriptStateTransitionFrame *transition = SF.Alloc(sizeof(*transition));
    pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
    if (transition == NULL) {
        return 0.0f;
    }

    const ScriptStateChangeArguments *arguments = (const ScriptStateChangeArguments *)__ob_rt_frame(pSS);
    pSS->m_Flags |= SC_BLOCKS_ASYNC;
    while (frame != NULL) {
        union {
            u16 raw;
            s16 index;
        } exit = { frame->m_lExitFunctionIndex };
        if (frame->m_lFunctionIndex < (u16)exit.index) {
            frame->m_lFunctionIndex = exit.raw;
        }
        if (frame->m_pPrevVariables == NULL) {
            LocalVarEntry *next = frame->m_pNextVariables;
            transition->target = arguments->target;
            transition->header.m_pNextVariables = next;
            pSS->m_pNextStateController = arguments->target;
            if (next != NULL) {
                next->m_pPrevVariables = &transition->header;
            }
            transition->header.m_pPrevVariables = frame;
            transition->header.m_lExitFunctionIndex = (u16)-1;
            frame->m_pNextVariables = &transition->header;
            transition->header.m_lFunctionIndex = 0;
            transition->header.m_pFunctionController = &__ob_rt_transition;
            if (pSS->m_pVariables->m_pPrevVariables == NULL) {
                pSS->m_pVariables = &transition->header;
            }
        }
        frame = frame->m_pPrevVariables;
    }

    if (sc_uses_async_frame(pSS)) {
        AsyncCall_Struct *call = pSS->m_pAsyncCall;
        while (call != NULL) {
            call->m_fStoredNextRun = 0.0f;
            call = call->m_pNext;
        }
        return __ob_rt_return(pSS);
    }
    pSS->m_pVariables = pSS->m_pVariables->m_pPrevVariables;
    return SC_CONTINUE;
}

float __ob_rt_transition_function(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        const STATECONTROLLER **enterTable;
        u16 enterCount;
        s16 exitCount;
        const STATECONTROLLER *targetState;
        const STATECONTROLLER *previousState;
    } TransitionFrame;
    typedef char check_transition_frame[(sizeof(void *) != 4 ||
                                            (SC_MEMBER_OFFSET(TransitionFrame, enterTable) == 0x14 &&
                                                SC_MEMBER_OFFSET(TransitionFrame, enterCount) == 0x18 &&
                                                SC_MEMBER_OFFSET(TransitionFrame, exitCount) == 0x1A &&
                                                SC_MEMBER_OFFSET(TransitionFrame, targetState) == 0x1C &&
                                                SC_MEMBER_OFFSET(TransitionFrame, previousState) == 0x20))
            ? 1
            : -1];
    enum { TransitionDoneClearMask = 0x0024 };
    TransitionFrame *frame = (TransitionFrame *)pSS->m_pVariables;
    u16 i;
    const STATECONTROLLER *cur;
    switch (frame->header.m_lFunctionIndex) {
    case 0:
        __ob_rt_state_distance(pSS->m_pStateController, frame->targetState,
            (u16 *)&frame->enterCount, (u16 *)&frame->exitCount);
    case 1:
        if (frame->enterCount != 0) {
            frame->enterTable = SF.Alloc((u32)(u16)frame->enterCount * sizeof(const STATECONTROLLER *));
            if (frame->enterTable == NULL) {
                frame->header.m_lFunctionIndex = 1;
                return 0.0f;
            }
            {
                u16 maxSize = sizeof(LocalVarEntry);
                cur = frame->targetState;
                for (i = 0; i < frame->enterCount; i++) {
                    frame->enterTable[i] = cur;
                    if (cur->m_pEnter != NULL && maxSize < cur->m_pEnter->m_lInputSize) {
                        maxSize = cur->m_pEnter->m_lInputSize;
                    }
                    cur = cur->m_pParent;
                }
                frame->header.m_lNextVariablesSize = maxSize;
            }
            frame->previousState = pSS->m_pStateController;
        case 2:
            if (frame->header.m_pNextVariables != NULL) {
                SF.Free(frame->header.m_pNextVariables);
            }
            frame->header.m_pNextVariables = SF.Alloc(frame->header.m_lNextVariablesSize);
            if (frame->header.m_pNextVariables == NULL) {
                frame->header.m_lFunctionIndex = 2;
                return 0.0f;
            }
        }
    case 3:
        if (frame->targetState == NULL) {
            return SC_TERMINATE;
        }
    case 4:
retry_exit:
        if ((u16)frame->exitCount != 0) {
            const STATECONTROLLER *cur = pSS->m_pStateController;
            const FUNCTIONCONTROLLER *destroy = cur->m_pDestroy;
            if (destroy == NULL) {
                pSS->m_pStateController = cur->m_pParent;
                frame->exitCount--;
                goto retry_exit;
            }
            if (frame->header.m_pNextVariables == NULL) {
                frame->header.m_lNextVariablesSize = destroy->m_lInputSize;
                frame->header.m_pNextVariables = SF.Alloc(frame->header.m_lNextVariablesSize);
                if (frame->header.m_pNextVariables == NULL) {
                    frame->header.m_lFunctionIndex = 4;
                    return 0.0f;
                }
            } else {
                u16 req = destroy->m_lInputSize;
                if (frame->header.m_lNextVariablesSize < req) {
                    __ob_rt_copy_async(pSS, &frame->header.m_lNextVariablesSize, req);
                }
            }
            __ob_rt_call(pSS, &frame->header, 5, pSS->m_pStateController->m_pDestroy);
            return SC_CONTINUE;
        }
        pSS->m_pPreviousStateController = frame->previousState;
        pSS->m_pNextStateController = NULL;
    case 11:
retry_enter:
        if ((u16)frame->enterCount != 0) {
            {
                u16 idx = --frame->enterCount;
                cur = frame->enterTable[idx];
                pSS->m_pStateController = cur;
                if (cur->m_pEnter != NULL) {
                    __ob_rt_call(pSS, &frame->header, 11, cur->m_pEnter);
                    return SC_CONTINUE;
                }
            }
            goto retry_enter;
        }
        frame->header.m_lFunctionIndex = SC_EXIT;
    default:
finish:
        if (frame->enterTable != NULL) {
            SF.Free(frame->enterTable);
        }
        frame->enterTable = NULL;
        SF.Free(frame->header.m_pNextVariables);
        {
            const STATECONTROLLER *target = frame->targetState;
            const STATECONTROLLER *rootState;
            pSS->m_pStateController = target;
            rootState = pSS->m_pCreator->m_pStateController;
            frame->header.m_pNextVariables = NULL;
            if (target->m_lScriptLevel >= rootState->m_lScriptLevel) {
                pSS->m_pFunctionsVirtualTable = target->m_pFunctionsVirtualTable;
            } else {
                pSS->m_pFunctionsVirtualTable = rootState->m_pFunctionsVirtualTable;
            }
        }
        pSS->m_pVariables = pSS->m_pVariables->m_pPrevVariables;
        pSS->m_pVariables->m_pNextVariables = NULL;
        SF.Free(frame);
        if (pSS->m_pVariables->m_pFunctionController != &__ob_rt_transition) {
            pSS->m_pVariables->m_pFunctionController = NULL;
            pSS->m_Flags &= (u16)~TransitionDoneClearMask;
        }
        return SC_CONTINUE;
    case 5: {
        AsyncCall_Struct *async;
        const STATECONTROLLER *parent = pSS->m_pStateController->m_pParent;
        frame->exitCount--;
        pSS->m_pStateController = parent;
        for (async = pSS->m_pAsyncCall; async != NULL; async = async->m_pNext) {
            if (async->m_pLVE->m_pFunctionController == &__ob_rt_change_state) {
                pSS->m_pPreviousStateController = frame->previousState;
                pSS->m_pNextStateController = NULL;
                goto finish;
            }
        }
        goto retry_exit;
    }
    }
}

void __ob_rt_state_distance(const STATECONTROLLER *pFrom, const STATECONTROLLER *pTo, unsigned short *pUp, unsigned short *pDown) {
    int fromLevel = pFrom ? pFrom->m_lLevel : 0;
    int toLevel = pTo->m_lLevel;
    *pUp = 0;
    *pDown = 0;
    while (toLevel != fromLevel) {
        if (fromLevel < toLevel) {
            toLevel -= 1;
            pTo = pTo->m_pParent;
            *pUp += 1;
        } else {
            fromLevel -= 1;
            pFrom = pFrom->m_pParent;
            *pDown += 1;
        }
    }
    while (fromLevel >= 2 && pTo != pFrom) {
        fromLevel -= 1;
        pTo = pTo->m_pParent;
        pFrom = pFrom->m_pParent;
        *pUp += 1;
        *pDown += 1;
    }
    if (*pUp == 0 && *pDown == 0) {
        ++*pUp;
        ++*pDown;
    }
}

LocalVarEntry *__ob_rt_frame(ScriptState *pSS) {
    if (sc_uses_async_frame(pSS)) {
        return pSS->m_pAsyncCall->m_pLVE;
    }
    return pSS->m_pVariables;
}

float __ob_rt_alien_call(ScriptState *pSS, REF rAlien, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    if (pSS->m_Flags & SC_IN_MESSAGE) {
        return SC_CONTINUE;
    }
    if (pSS->m_pAlienCall != NULL) {
        return SC_CONTINUE;
    }
    pFrame->m_lFunctionIndex = (u16)lResume;
    ScriptState *target = SF.GetAlienScriptState(rAlien);
    if (target == NULL) {
        return SC_TERMINATE;
    }
    ScriptState *alien = SF.Alloc(sizeof(*alien));
    if (alien == NULL) {
        --pFrame->m_lFunctionIndex;
        return 0.0f;
    }

    LocalVarEntry *callee = pFrame->m_pNextVariables;
    callee->m_lExitFunctionIndex = SC_EXIT;
    callee->m_lFunctionIndex = 0;
    callee->m_pPrevVariables = NULL;
    u16 localSize = pFunction->m_lDataSize;
    callee->m_pFunctionController = pFunction;
    SF.Memset((s8 *)callee + pFunction->m_lInputSize - localSize, 0, localSize);

    typedef union {
        u16 raw;
        struct {
            u16 : 1;
            u16 runningAsync : 1;
            u16 : 14;
        } bits;
    } CallFlags;
    CallFlags incoming = { pSS->m_Flags };
    alien->m_pStateController = NULL;
    alien->m_pCreator = target->m_pCreator;
    u32 alienFlags = incoming.raw;
    alienFlags &= ~(SC_RUNNING_ASYNC | SC_ALIEN_RETURN_TO_ASYNC);
    if (incoming.bits.runningAsync) {
        alienFlags |= SC_ALIEN_RETURN_TO_ASYNC;
    }
    alien->m_pStateVariables = NULL;
    alien->m_msgWaitForEvent = 0;
    pSS->m_pAlienCall = alien;
    alien->m_Flags = alienFlags;

    alien->m_pScriptVariables = target->m_pScriptVariables;
    pSS->m_Flags |= SC_WAITING_ON_ALIEN_CALL;
    alien->m_pVariables = pFrame->m_pNextVariables;
    alien->m_rThis = target->m_rThis;
    alien->m_pFunctionsVirtualTable = target->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    alien->m_Flags |= SC_WAITING_ON_ALIEN_CALL;
    pFrame->m_pNextVariables = NULL;
    if (SF.CheckTimeout()) {
        return 0.0f;
    }
    return SC_CONTINUE;
}

void __ob_rt_call_any(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    if (!(pSS->m_Flags & SC_IN_MESSAGE)) {
        __ob_rt_call(pSS, pFrame, lResume, pFunction);
        return;
    }
    __ob_rt_queue_call(pSS, pFrame, lResume, pFunction);
}

void __ob_rt_call(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    LocalVarEntry *topFrame;
    LocalVarEntry *next;
    LocalVarEntry *next2;
    u16 dataSize;

    if (pSS->m_Flags & SC_IN_MESSAGE) {
        topFrame = pSS->m_pVariables;
        if (!(topFrame->m_lFunctionIndex & SC_FRAME_IN_MESSAGE)) {
            topFrame->m_lFunctionIndex = (u16)lResume;
        }
        next2 = pFrame->m_pNextVariables;
        if (next2 != NULL) {
            pFrame = next2;
        }
        pFrame->m_pNextVariables = NULL;
        pFrame->m_pPrevVariables = NULL;
        pFrame->m_pFunctionController = pFunction;
        pFrame->m_lExitFunctionIndex = SC_EXIT;
        pFrame->m_lFunctionIndex = 0;
        pSS->m_pVariables = pFrame;
        SF.RunNoBreak(pSS);
        pSS->m_pVariables = topFrame;
    } else {
        pFrame->m_lFunctionIndex = (u16)lResume;
        pFrame->m_pNextVariables->m_pNextVariables = NULL;
        next = pFrame->m_pNextVariables;
        next->m_lExitFunctionIndex = SC_EXIT;
        next->m_lFunctionIndex = 0;
        next->m_pPrevVariables = pFrame;
        next->m_pFunctionController = pFunction;
        if (pSS->m_Flags & SC_RUNNING_ASYNC) {
            pSS->m_pAsyncCall->m_pLVE = next;
        } else {
            pSS->m_pVariables = next;
        }
        s8 *frameEnd = (s8 *)pFrame->m_pNextVariables;
        frameEnd += pFunction->m_lInputSize;
        dataSize = pFunction->m_lDataSize;
        SF.Memset(frameEnd - dataSize, 0, dataSize);
    }
}

void __ob_rt_queue_call(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    enum { MAX_PENDING_CALLS = 16 };
    s32 queued = 0;
    AsyncCall_Struct *call = pSS->m_pAsyncCall;
    if (pFunction == &__ob_rt_change_state) {
        for (; call != NULL; ++queued) {
            const FUNCTIONCONTROLLER *controller = call->m_pLVE->m_pFunctionController;
            AsyncCall_Struct *next = call->m_pNext;
            if (controller == &__ob_rt_change_state) {
                return;
            }
            call = next;
        }
    }
    if (queued > MAX_PENDING_CALLS || pFunction == NULL) {
        return;
    }

    pFrame->m_lFunctionIndex = (u16)lResume;
    call = SF.AllocNM(sizeof(*call));
    if (call == NULL) {
        return;
    }
    LocalVarEntry *destination = SF.AllocNM(pFunction->m_lInputSize);
    call->m_pLVE = destination;
    if (destination == NULL) {
        SF.FreeNM(call);
        return;
    }
    LocalVarEntry *nextFrame = pFrame->m_pNextVariables;
    if (nextFrame != NULL) {
        pFrame = nextFrame;
    }
    SF.Memcpy(destination, pFrame, pFunction->m_lInputSize - pFunction->m_lDataSize);
    s8 *frameEnd = (s8 *)call->m_pLVE;
    frameEnd += pFunction->m_lInputSize;
    u16 localSize = pFunction->m_lDataSize;
    SF.Memset(frameEnd - localSize, 0, localSize);

    LocalVarEntry *callee = call->m_pLVE;
    callee->m_pNextVariables = NULL;
    AsyncCall_Struct *first = pSS->m_pAsyncCall;
    callee->m_lFunctionIndex = 0;
    callee->m_pFunctionController = pFunction;
    call->m_pLVE->m_pPrevVariables = NULL;
    if (first != NULL) {
        if (pFunction == &__ob_rt_change_state) {
            call->m_pNext = first;
            pSS->m_pAsyncCall = call;
        } else {
            pSS->m_pAsyncCallLast->m_pNext = call;
            pSS->m_pAsyncCallLast = call;
        }
    } else {
        pSS->m_pAsyncCall = call;
        pSS->m_pAsyncCallLast = call;
    }
}

void __ob_rt_call_state(ScriptState *pSS, LocalVarEntry *pFrame, unsigned int lResume, const FUNCTIONCONTROLLER *pFunction) {
    enum {
        ASYNC_BLOCK_MASK = (SC_BLOCKS_ASYNC | SC_IN_MESSAGE) << 16,
        ASYNC_BLOCKED = SC_BLOCKS_ASYNC << 16,
        ALIEN_MESSAGE_MASK = (SC_WAITING_ON_ALIEN_CALL | SC_IN_MESSAGE) << 16,
        ALIEN_WAITING = SC_WAITING_ON_ALIEN_CALL << 16
    };
    typedef union {
        u16 raw;
        s16 index;
    } ExitIndex;
    u16 flags = pSS->m_Flags;

    if (((flags & SC_MESSAGE_CUE) && (sc_scheduler_word(pSS) & ASYNC_BLOCK_MASK) != ASYNC_BLOCKED) ||
        (sc_scheduler_word(pSS) & ALIEN_MESSAGE_MASK) == ALIEN_WAITING) {
        pFrame->m_lFunctionIndex = (u16)lResume;
        return;
    }

    LocalVarEntry *next;
    if (flags & SC_IN_MESSAGE) {
        next = pFrame->m_pNextVariables;
        next = next != NULL ? next : pFrame;
    } else {
        next = pFrame->m_pNextVariables;
    }
    u16 newFlags = flags | SC_MESSAGE_CUE | SC_FORCE_TIMEOUT;
    ScriptStateTransitionFrame *transition = (ScriptStateTransitionFrame *)next;
    transition->enterStates = NULL;
    transition->previousState = NULL;
    pSS->m_Flags = newFlags;
    if (newFlags & (SC_IN_MESSAGE | SC_RUNNING_ASYNC)) {
        __ob_rt_queue_call(pSS, pFrame, lResume, pFunction);
        while ((pSS = pSS->m_pAlienCall) != NULL) {
            LocalVarEntry *pending = pSS->m_pVariables;
            for (;;) {
                if (pending == NULL) {
                    break;
                }
                ExitIndex exit = { pending->m_lExitFunctionIndex };
                if (pending->m_lFunctionIndex < (u16)exit.index) {
                    pending->m_lFunctionIndex = exit.raw;
                }
                pending = pending->m_pPrevVariables;
            }
        }
        return;
    }
    __ob_rt_call(pSS, pFrame, lResume, pFunction);
}

int __ob_rt_check_timeout(ScriptState *pSS, unsigned int lResume) {
    int timedOut = SF.CheckTimeout() || (pSS->m_Flags & SC_FORCE_TIMEOUT);
    if (timedOut) {
        if (sc_can_resume_async(pSS)) {
            pSS->m_pAsyncCall->m_pLVE->m_lFunctionIndex = (u16)lResume;
        } else {
            pSS->m_pVariables->m_lFunctionIndex = (u16)lResume;
        }
    }
    return timedOut;
}

f32 M11_WalkToViewingSpotWhenLevelControlAllows(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_WalkToViewingSpotWhenLevelControlAllows_Frame *vframe;
    LocalVarEntry *child;
    ScriptState *alien;
    ScriptState *alien2;
    M11_M11_Baseguest_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_WalkToViewingSpotWhenLevelControlAllows_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(ScriptStateTransitionFrame);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (pScriptVariables->stateAfterSee == 0 || pScriptVariables->target3 == 0) {
            break;
        }
        if ((pScriptVariables->guestFlags & 2) || pScriptVariables->perception.level != eInterestlevel_Neutral) {
            break;
        }
        vframe->levelControlState = SF.FindScriptStateByRef(ScriptImports.Silevelcontrol__Getlevelcontrol(), "m11.m11_levelcontrol");
        alien = SF.GetAlienScriptState(vframe->levelControlState);
        if (alien == NULL) {
            return SC_TERMINATE;
        }
        if (!(pScriptVariables->guestFlags & 1) && (((M11_M11_Levelcontrol_Variables *)alien->m_pScriptVariables)->mask & 0x80)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Baseguest_WalkToViewingSpotState;
            __ob_rt_call_state(pSS, pFrame, 2, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        alien2 = SF.GetAlienScriptState(vframe->levelControlState);
        if (alien2 == NULL) {
            return SC_TERMINATE;
        }
        if ((pScriptVariables->guestFlags & 1) && (((M11_M11_Levelcontrol_Variables *)alien2->m_pScriptVariables)->mask & 0x40)) {
            ((volatile ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Baseguest_WalkToViewingSpotState;
            __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
            return SC_CONTINUE;
        }
        break;
    case 2:
    case 3:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_WaitSeconds(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_WaitSeconds_Frame *frame;
    const volatile M11_WaitSeconds_Frame *vframe;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_WaitSeconds_Frame *)pFrame;
    vframe = (const volatile M11_WaitSeconds_Frame *)pFrame;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->waitUntil = ScriptImports.Engine__Gettime() + vframe->duration;
    case 2:
    case 3:
    case 5:
        if (vframe->waitUntil <= ScriptImports.Engine__Gettime()) {
            break;
        }
        if (__ob_rt_check_timeout(pSS, 4)) {
            return 0.0f;
        }
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.1f;
    case 6:
        break;
    }
    return __ob_rt_return(pSS);
}

f32 M11_PlaceAndActivateTarget(ScriptState *pSS) {
    struct TargetSpawnVars {
        u8 pad_00[0x0C];
        REF originRef;
        u8 pad_10[0x14];
        REF targetRef;
    };
    struct PlaceTargetFrame {
        LocalVarEntry header;
        v3 hitmanPos;
        v3 originPos;
        v3 towardHitman;
        v3 placedPos;
    };
    typedef char check_m11_place_activate_layout[(sizeof(void *) != 4 || (sizeof(struct TargetSpawnVars) == 0x28 && sizeof(struct PlaceTargetFrame) == 0x44)) ? 1 : -1];

    LocalVarEntry *pFrame = __ob_rt_frame(pSS);
    const struct TargetSpawnVars *vars = (const struct TargetSpawnVars *)pSS->m_pScriptVariables;
    struct PlaceTargetFrame *frame = (struct PlaceTargetFrame *)pFrame;
    const volatile struct PlaceTargetFrame *vframe = frame;

    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (vars->targetRef != 0) {
            ScriptImports.Scene__Getobjectposition(&frame->originPos, vars->originRef);
            ScriptImports.Scene__Getobjectposition(&frame->hitmanPos, Alllevels_Baseboid_savedHitman);
            ScriptImports.Math__Vsub(&frame->towardHitman, &frame->hitmanPos, &frame->originPos);
            ScriptImports.Math__Vnorm(&frame->towardHitman);
            ScriptImports.Math__Vaddscalar(&frame->placedPos, &frame->originPos, &frame->towardHitman, 150.0f);
            ScriptImports.Zgeom__Setposition(vars->targetRef, vframe->placedPos.x, vframe->placedPos.y, vframe->placedPos.z);
            SF.SendCommand(vars->targetRef, MSG_activate, NULL, pSS->m_rThis);
            if (__ob_rt_check_timeout(pSS, 2)) {
                return 0.0f;
            }
        }
        break;
    case 2:
        break;
    }
    return __ob_rt_return(pSS);
}

void __ob_rt_free_async(ScriptState *pSS, AsyncCall_Struct *pCall) {
    AsyncCall_Struct *firstAsyncCall;
    AsyncCall_Struct *previousCall;

    firstAsyncCall = pSS->m_pAsyncCall;
    if (firstAsyncCall == pCall) {
        pSS->m_pAsyncCall = pCall->m_pNext;
    } else {
        previousCall = firstAsyncCall;
        while (previousCall->m_pNext != pCall) {
            previousCall = previousCall->m_pNext;
        }
        previousCall->m_pNext = pCall->m_pNext;
    }
    if (pSS->m_pAsyncCallLast == pCall) {
        pSS->m_pAsyncCall = pCall->m_pNext;
    }
    SF.Free(pCall->m_pLVE);
    SF.Free(pCall);
}

void *__ob_rt_copy_async(ScriptState *pSS, void *pData, unsigned int lSize) {
    LocalVarEntry *previous;
    LocalVarEntry *copy;
    u32 copySize;
    void *result;

    copySize = lSize & 0xFFFF;
    copy = SF.Alloc(copySize);
    result = NULL;
    if (copy != NULL) {
        previous = pSS->m_pVariables->m_pNextVariables;
        if ((*(s32 *)&pSS->m_msgWaitForEvent & 0xA0000) == 0x20000) {
            ZDebugBreak();
        }
        if (previous != NULL) {
            SF.Memcpy(copy, previous, (u32) * (u16 *)pData);
            SF.Free(previous);
        }
        result = (void *)1;
        *(u16 *)pData = (u16)copySize;
        pSS->m_pVariables->m_pNextVariables = copy;
    }
    return result;
}

f32 TerminateState_run(ScriptState *pSS) {
    return SC_TERMINATE;
}

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
REF Alllevels_Baseboid_savedHitman = 0;
anim Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain;
anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
anim Alllevels_Human_savedAnim_Eat_Drink_UB_Stand_Drink;
anim Alllevels_Human_savedAnim_Eat_Drink_UB_Stand_Eat;
anim Alllevels_Human_savedAnim__Special_BarAmbient;
anim Alllevels_Human_savedAnim__Special_BarGetUp;
anim Alllevels_Human_savedAnim_Movement_Run_Barrelroll;
anim Alllevels_Human_savedAnim__Special_BarSitDown;
anim Alllevels_Human_savedAnim_Cover_Blindfire_Rifle_Right;
anim Alllevels_Human_savedAnim_UpperBody_Cough;
anim Alllevels_Human_savedAnim_Cover_Cover_Walk_Left;
anim Alllevels_Human_savedAnim_Sit_GetUpFront;
anim Alllevels_Human_savedAnim_Sit_GetUpFrontFast;
anim Alllevels_Human_savedAnim_Sit_GetUpLeft;
anim Alllevels_Human_savedAnim_Sit_GetUpLeftFast;
anim Alllevels_Human_savedAnim_Sit_SitDownFront;
anim Alllevels_Human_savedAnim_Sit_SitDownLeft;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
anim Alllevels_Human_savedAnim_AI_Deny_Access_01;
anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
anim Alllevels_Human_savedAnim_AI_Deny_Access_02;
anim Alllevels_Human_savedAnim_AI_Deny_Access_03;
anim Alllevels_Human_savedAnim_AI_Deny_Access_04;
anim Alllevels_Human_savedAnim_Ambient_02_Spot_Body_Kneel;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_01;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared;
anim Alllevels_Human_savedAnim_FriskSearch_Search;
anim Alllevels_Human_savedAnim_FriskSearch_SearchOKShort;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back_Fast;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach_Fast;
anim Alllevels_Human_savedAnim_UpperBody_Grumble;
anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
anim Alllevels_Human_savedAnim_UpperBody_Headset;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
anim Alllevels_Human_savedAnim_AI_JumpBack;
anim Alllevels_Human_savedAnim_Turn_Left_135;
anim Alllevels_Human_savedAnim_Turn_Left_135_Quick;
anim Alllevels_Human_savedAnim_Turn_Left_180;
anim Alllevels_Human_savedAnim_Turn_Left_180_Quick;
anim Alllevels_Human_savedAnim_Turn_Left_45;
anim Alllevels_Human_savedAnim_Turn_Left_90;
anim Alllevels_Human_savedAnim_Turn_Left_90_Quick;
anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
anim Alllevels_Human_savedAnim_UpperBody_LookWatch;
anim Alllevels_Human_savedAnim_Sit_SitPushChair;
anim Alllevels_Human_savedAnim_Sit_SitPullChair;
anim Alllevels_Human_savedAnim_Die_Near_Death_Ambient_01;
anim Alllevels_Human_savedAnim_Die_Near_Death_Ambient_02;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_01_2;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_02;
anim Alllevels_Human_savedAnim_Hero_Generic_PushButtonLeft;
anim Alllevels_Human_savedAnim_AI_Point_Direction;
anim Alllevels_Human_savedAnim_Weapon_PullGun_Left;
anim Alllevels_Human_savedAnim_Movement_Ambient_ChangeClothes;
anim Alllevels_Human_savedAnim_Weapon_PutGun_Left;
anim Alllevels_Human_savedAnim_PickPut_Put_Suitcase_On_Ground;
anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun_02;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun_Kneel;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle_Kneel;
anim Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Lean;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Start;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Stop;
anim Alllevels_Human_savedAnim_Sit_SitSedated;
anim Alllevels_Human_savedAnim_Sit_SitSedated_Fall;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_GetUp;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_LieDown;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_StandUp;
anim Alllevels_Human_savedAnim_UpperBody_Yawn;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
anim Alllevels_Human_savedAnim_Patrol_UB_Stand_Guard;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Sedated;
anim Alllevels_Human_savedAnim_Ambient_02_Startle;
anim Alllevels_Human_savedAnim_AI_Surrender;
anim Alllevels_Human_savedAnim_AI_Surrender_Crouch;
anim Alllevels_Human_savedAnim_UpperBody_Sedated;
anim Alllevels_Human_savedAnim_Hit_UB_Hit_Torso;
anim Alllevels_Human_savedAnim_Ambient_02_UB_Greeting_02;
anim Alllevels_Human_savedAnim_Movement_Walk_Backwards;
anim Alllevels_Human_savedAnim_Movement_Walk_Left;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_01;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_02;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_04;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_01;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_02;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_04;
anim M11_M11_Cuddlingguest_savedAnim__Special_Cuddle;
u8 Alllevels_Basefunc_savedCoverListLookupPending;
u32 Alllevels_Basefunc_savedDamageAnesthetic;
u32 Alllevels_Basefunc_savedDamageAphrodisiac;
u32 Alllevels_Basefunc_savedDamageCloseCombat;
u32 Alllevels_Basefunc_savedDamageCutThroat;
u32 Alllevels_Basefunc_savedDamageExplosive;
u32 Alllevels_Basefunc_savedDamagePoison;
u32 Alllevels_Basefunc_savedDamageStrangleInElevator;
u32 Alllevels_Basefunc_savedDamageStrangulate;
u32 Alllevels_Basefunc_savedDamageUnarmed;
eEventCameraPosition Alllevels_Basefunc_savedEventCameraPosition;
eEventCameraType Alllevels_Basefunc_savedEventCameraType;
f32 Alllevels_Basefunc_savedEventCameraDuration;
s32 Alllevels_Basefunc_savedEventCameraBoneAnimation;
s32 Alllevels_Basefunc_savedEventCameraPriority;
REF Alllevels_Basefunc_savedEventCameraOwner;
REF Alllevels_Basefunc_savedEventCameraLookAt;
REF Alllevels_Basefunc_savedEventCameraSubject;
f32 Alllevels_Basefunc_savedLastNearDeathTime;
REF Alllevels_Basefunc_savedCoverList;
f32 Alllevels_Civilian_savedStatic3;
REF Alllevels_Guard_savedTrespassResponder;
u8 Alllevels_Guard_savedReverseStorageDirection;
s32 Alllevels_Guard_savedStorageApproachCount;
f32 Alllevels_Guard_savedLastTrespassCheckTime;
REF Alllevels_Guard_savedBodyToBag;
u8 Alllevels_Human_savedBurstShotLimit;
u8 Alllevels_Human_savedBackupRequested;
f32 Alllevels_Human_savedNextRadioChatterTime;
f32 Alllevels_Human_savedLastRelaxedIdleTime;
f32 Alllevels_Human_savedLastBackupResponseTime;
f32 Alllevels_Perceptionconverter_savedStatic10;
u32 Alllevels_Perceptionconverter_savedDifficultyLevel;
REF Alllevels_Perceptionconverter_savedHitman;
f32 Alllevels_Perceptionconverter_savedStatic11;
anim Alllevels_Useable_Useable_Barguest_savedAnim_Eat_Drink_UB_Drink_Drink;
anim Alllevels_Useable_Useable_Piss_savedAnim_Piss_Start;
anim Alllevels_Useable_Useable_Piss_savedAnim_Piss_Stop;
anim Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PullGun_Left;
anim Alllevels_Useable_Useable_Playanim_savedAnim_Weapon_PutGun_Left;
anim Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PullGun_Left;
anim Alllevels_Useable_Useable_Playubanim_savedAnim_Weapon_PutGun_Left;
anim Alllevels_Useable_Useable_Smoking_savedAnim_Ambient_02_Smoking;
anim Alllevels_Useable_Useable_Smoking_savedAnim_Movement_Ambient_Stand_Relaxed;
f32 M11_M11_Baseguest_savedStatic3;
f32 M11_M11_Baseguest_savedStatic2;
f32 M11_M11_Baseguest_savedStatic1;
f32 M11_M11_Baseguest_savedStatic5;
f32 M11_M11_Baseguest_savedStatic4;
f32 M11_M11_Baseguest_savedStatic0;
f32 M11_M11_Friskguard_savedStatic0;
f32 M11_M11_Shark_savedFedCount;
f32 M11_M11_Waitress_savedStatic0;
u32 Alllevels_Civilian_savedLockpickingWarner;
u32 Alllevels_Civilian_savedPuzzlingSourceWalker;
u32 Alllevels_Civilian_savedTrespassWarner;
u32 Alllevels_Human_savedLeftFlankerCount;
u32 Alllevels_Human_savedRightFlankerCount;
u32 Alllevels_Human_savedElevatorAlertSender;
u8 Alllevels_Human_savedBodyReported;
u32 Alllevels_Human_savedItemRetriever;
u32 Alllevels_Human_savedWeaponPickupActor;
u32 Alllevels_Human_savedMissingClothesSuit;
u32 Alllevels_Human_savedStatic97;
u32 Alllevels_Human_savedStatic96;
u32 Alllevels_Human_savedStatic94;
u32 Alllevels_Human_savedStatic95;
u8 Alllevels_Perceptionconverter_savedDebugOutput;
u8 Alllevels_Perceptionconverter_savedStatic0;
u8 Alllevels_Perceptionconverter_savedStatic2;
u32 Alllevels_Perceptionconverter_savedHitmanActor;
u8 Alllevels_Perceptionconverter_savedDifficultyRead;
u32 Alllevels_Perceptionconverter_savedNotoriety;
anim Alllevels_Useable_Useable_Lookaround_savedAnim_UpperBody_HeadLook;
u8 M11_M11_Baseguard_savedHitmanInRestrictedZone;
u8 M11_M11_Cameraguard_savedHitmanInRestrictedZone;
anim M11_M11_Cuddlingguest_savedAnim__Special_Cuddle_Start;
u8 M11_M11_Friskguardvip_savedIdleStarted;
u8 M11_M11_Friskguardvip_savedInterceptionActive;
u8 M11_M11_Friskguardvip_savedHitmanInside;
u8 M11_M11_Friskguardvip_savedProjectorOn;
u8 M11_M11_Friskguardvip_savedArrangerInVipRoom;
sDifficultySettings Alllevels_Perceptionconverter_savedDifficultySettings = { 0 };
ScriptBloodTrailStatus Alllevels_Perceptionconverter_savedBloodTrails[5] = { 0 };
#endif

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
anim Alllevels_Basefunc_savedAnim_Expressions_Facial_Pain;
anim Alllevels_Basefunc_savedAnim_Movement_Ambient_Stand_Relaxed;
anim Alllevels_Human_savedAnim_Eat_Drink_UB_Stand_Drink;
anim Alllevels_Human_savedAnim_Eat_Drink_UB_Stand_Eat;
anim Alllevels_Human_savedAnim__Special_BarAmbient;
anim Alllevels_Human_savedAnim__Special_BarGetUp;
anim Alllevels_Human_savedAnim_Movement_Run_Barrelroll;
anim Alllevels_Human_savedAnim__Special_BarSitDown;
anim Alllevels_Human_savedAnim_Cover_Blindfire_Rifle_Right;
anim Alllevels_Human_savedAnim_UpperBody_Cough;
anim Alllevels_Human_savedAnim_Cover_Cover_Walk_Left;
anim Alllevels_Human_savedAnim_Sit_GetUpFront;
anim Alllevels_Human_savedAnim_Sit_GetUpFrontFast;
anim Alllevels_Human_savedAnim_Sit_GetUpLeft;
anim Alllevels_Human_savedAnim_Sit_GetUpLeftFast;
anim Alllevels_Human_savedAnim_Sit_SitDownFront;
anim Alllevels_Human_savedAnim_Sit_SitDownLeft;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed;
anim Alllevels_Human_savedAnim_AI_Deny_Access_01;
anim Alllevels_Human_savedAnim_AI_Deny_Access_01_2;
anim Alllevels_Human_savedAnim_AI_Deny_Access_02;
anim Alllevels_Human_savedAnim_AI_Deny_Access_03;
anim Alllevels_Human_savedAnim_AI_Deny_Access_04;
anim Alllevels_Human_savedAnim_Ambient_02_Spot_Body_Kneel;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_01;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared;
anim Alllevels_Human_savedAnim_FriskSearch_Search;
anim Alllevels_Human_savedAnim_FriskSearch_SearchOKShort;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Back_Fast;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach;
anim Alllevels_Human_savedAnim_Crouch_Rise_From_Stomach_Fast;
anim Alllevels_Human_savedAnim_UpperBody_Grumble;
anim Alllevels_Human_savedAnim_UpperBody_HeadLook;
anim Alllevels_Human_savedAnim_UpperBody_Headset;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Cycle;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Down;
anim Alllevels_Human_savedAnim_Crouch_Rise_Hide_Crouch_Up;
anim Alllevels_Human_savedAnim_AI_JumpBack;
anim Alllevels_Human_savedAnim_Turn_Left_135;
anim Alllevels_Human_savedAnim_Turn_Left_135_Quick;
anim Alllevels_Human_savedAnim_Turn_Left_180;
anim Alllevels_Human_savedAnim_Turn_Left_180_Quick;
anim Alllevels_Human_savedAnim_Turn_Left_45;
anim Alllevels_Human_savedAnim_Turn_Left_90;
anim Alllevels_Human_savedAnim_Turn_Left_90_Quick;
anim Alllevels_Human_savedAnim_UpperBody_LookLeftRight;
anim Alllevels_Human_savedAnim_UpperBody_LookWatch;
anim Alllevels_Human_savedAnim_Sit_SitPushChair;
anim Alllevels_Human_savedAnim_Sit_SitPullChair;
anim Alllevels_Human_savedAnim_Die_Near_Death_Ambient_01;
anim Alllevels_Human_savedAnim_Die_Near_Death_Ambient_02;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_01_2;
anim Alllevels_Human_savedAnim_Die_Near_Death_Fall_02;
anim Alllevels_Human_savedAnim_Hero_Generic_PushButtonLeft;
anim Alllevels_Human_savedAnim_AI_Point_Direction;
anim Alllevels_Human_savedAnim_Weapon_PullGun_Left;
anim Alllevels_Human_savedAnim_Movement_Ambient_ChangeClothes;
anim Alllevels_Human_savedAnim_Weapon_PutGun_Left;
anim Alllevels_Human_savedAnim_PickPut_Put_Suitcase_On_Ground;
anim Alllevels_Human_savedAnim_UpperBody_ScratchHead;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun_02;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseGun_Kneel;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle;
anim Alllevels_Human_savedAnim_Weapon_ShootPoseRifle_Kneel;
anim Alllevels_Human_savedAnim_UpperBody_Shrug_Shoulder;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Lean;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Start;
anim Alllevels_Human_savedAnim_Sit_SitRelaxed_Stop;
anim Alllevels_Human_savedAnim_Sit_SitSedated;
anim Alllevels_Human_savedAnim_Sit_SitSedated_Fall;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_GetUp;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_LieDown;
anim Alllevels_Human_savedAnim_Ambient_02_Sleep_StandUp;
anim Alllevels_Human_savedAnim_UpperBody_Yawn;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Alert;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Scared_2;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Tense;
anim Alllevels_Human_savedAnim_Patrol_UB_Stand_Guard;
anim Alllevels_Human_savedAnim_Movement_Ambient_Stand_Sedated;
anim Alllevels_Human_savedAnim_Ambient_02_Startle;
anim Alllevels_Human_savedAnim_AI_Surrender;
anim Alllevels_Human_savedAnim_AI_Surrender_Crouch;
anim Alllevels_Human_savedAnim_UpperBody_Sedated;
anim Alllevels_Human_savedAnim_Hit_UB_Hit_Torso;
anim Alllevels_Human_savedAnim_Ambient_02_UB_Greeting_02;
anim Alllevels_Human_savedAnim_Movement_Walk_Backwards;
anim Alllevels_Human_savedAnim_Movement_Walk_Left;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_01;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_02;
anim Alllevels_Human_savedAnim_Talk_Listen_Listen_04;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_01;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_02;
anim Alllevels_Human_savedAnim_Talk_Listen_Talk_04;
anim M11_M11_Cuddlingguest_savedAnim__Special_Cuddle;
#endif

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
eEventCameraPosition Alllevels_Basefunc_savedEventCameraPosition;
eEventCameraType Alllevels_Basefunc_savedEventCameraType;
f32 Alllevels_Basefunc_savedEventCameraDuration;
s32 Alllevels_Basefunc_savedEventCameraBoneAnimation;
s32 Alllevels_Basefunc_savedEventCameraPriority;
REF Alllevels_Basefunc_savedEventCameraOwner;
REF Alllevels_Basefunc_savedEventCameraLookAt;
REF Alllevels_Basefunc_savedEventCameraSubject;
REF Alllevels_Basefunc_savedCoverList;
#endif

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
u8 Alllevels_Basefunc_savedCoverListLookupPending;
u32 Alllevels_Basefunc_savedDamageUnarmed;
u32 Alllevels_Basefunc_savedDamageStrangulate;
u32 Alllevels_Basefunc_savedDamageCutThroat;
u32 Alllevels_Basefunc_savedDamageExplosive;
u32 Alllevels_Basefunc_savedDamageCloseCombat;
u32 Alllevels_Basefunc_savedDamageStrangleInElevator;
u32 Alllevels_Basefunc_savedDamagePoison;
u32 Alllevels_Basefunc_savedDamageAnesthetic;
u32 Alllevels_Basefunc_savedDamageAphrodisiac;
f32 Alllevels_Basefunc_savedLastNearDeathTime;
u8 Alllevels_Human_savedBurstShotLimit;
f32 Alllevels_Human_savedLastRelaxedIdleTime;
u8 Alllevels_Human_savedBackupRequested;
f32 Alllevels_Human_savedLastBackupResponseTime;
f32 Alllevels_Human_savedNextRadioChatterTime;
#endif

#if defined(OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
REF Alllevels_Guard_savedBodyToBag;
REF Alllevels_Guard_savedTrespassResponder;
f32 Alllevels_Guard_savedLastTrespassCheckTime;
s32 Alllevels_Guard_savedStorageApproachCount;
u8 Alllevels_Guard_savedReverseStorageDirection;
#endif
