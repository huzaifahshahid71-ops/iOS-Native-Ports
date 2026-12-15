#include "openblood/decompiled.h"
#include "payloads.h"

#define M11_M11_PYROCONTROLLER_VARIABLES \
    union { \
        s32 pyroFlags; \
        struct { \
            u8 active : 1; \
            u8 alternateSide : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s16 firstCount; \
    s16 secondCount; \
    REF center; \
    REF computer; \
    REF computerAction; \
    s32 firstSound; \
    s32 secondSound; \
    s32 sideMode; \
    REF firstFireworks; \
    REF secondFireworks; \
    REF launchers; \
    REF firstEmitters; \
    REF secondEmitters;

typedef struct {
    M11_M11_PYROCONTROLLER_VARIABLES
} M11_M11_Pyrocontroller_Variables;
typedef char check_m11_m11_pyrocontroller_variables[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_Variables) == 0x34) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15;
    u16 launchSide;
    u32 ref;
    u32 ref2;
} M11_M11_Pyrocontroller_LaunchFirstFireworks2_Frame;
typedef char check_m11_m11_pyrocontroller_launchfirstfireworks2_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworks2_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15;
    u16 launchSide;
    u32 ref;
    u32 ref2;
} M11_M11_Pyrocontroller_LaunchSecondFireworks2_Frame;
typedef char check_m11_m11_pyrocontroller_launchsecondfireworks2_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworks2_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 frameFlags;
        struct {
            u8 startWithLaunch : 1;
            u8 : 7;
        };
    };
    u8 flags14Pad[3];
    union {
        u32 callFlags;
        struct {
            u8 launchNext : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s16 secondSide;
    u8 unknown1E[2];
    REF firework;
    REF emitter;
} M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame;
typedef char check_m11_m11_pyrocontroller_launchalternatingsides_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15;
    u16 secondLaunchSide;
    u16 firstLaunchSide;
    u8 unknown1A[2];
    u32 ref;
    u32 ref2;
} M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame;
typedef char check_m11_m11_pyrocontroller_launchbothfireworksets_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15;
    u16 launchSide;
    u32 ref;
    u32 ref2;
} M11_M11_Pyrocontroller_LaunchFirstFireworks_Frame;
typedef char check_m11_m11_pyrocontroller_launchfirstfireworks_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworks_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15;
    u16 launchSide;
    u32 ref;
    u32 ref2;
} M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Frame;
typedef char check_m11_m11_pyrocontroller_launchfirstfireworkswithsecondsound_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 step;
    u8 unknown15;
    s16 unknown16;
    s16 middle;
    u8 unknown1A[2];
    REF firework;
    REF emitter;
} M11_M11_Pyrocontroller_LaunchFirstRow_Frame;
typedef char check_m11_m11_pyrocontroller_launchfirstrow_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchFirstRow_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 step;
    u8 unknown15;
    s16 unknown16;
    s16 middle;
    u8 unknown1A[2];
    REF firework;
    REF emitter;
} M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound_Frame;
typedef char check_m11_m11_pyrocontroller_launchfirstrowwithsecondsound_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15;
    u16 launchSide;
    u32 ref;
    u32 ref2;
} M11_M11_Pyrocontroller_LaunchSecondFireworks_Frame;
typedef char check_m11_m11_pyrocontroller_launchsecondfireworks_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworks_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15;
    u16 launchSide;
    u32 ref;
    u32 ref2;
} M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Frame;
typedef char check_m11_m11_pyrocontroller_launchsecondfireworkswithfirstsound_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 step;
    u8 unknown15;
    s16 unknown16;
    s16 middle;
    u8 unknown1A[2];
    REF firework;
    REF emitter;
} M11_M11_Pyrocontroller_LaunchSecondRow_Frame;
typedef char check_m11_m11_pyrocontroller_launchsecondrow_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchSecondRow_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 step;
    u8 unknown15;
    s16 unknown16;
    s16 middle;
    u8 unknown1A[2];
    REF firework;
    REF emitter;
} M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound_Frame;
typedef char check_m11_m11_pyrocontroller_launchsecondrowwithfirstsound_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 step;
    u8 unknown15;
    s16 firstSide;
    s16 secondSide;
    s16 thirdSide;
    s16 fourthSide;
    u8 unknown1E[2];
    REF firework;
    REF emitter;
} M11_M11_Pyrocontroller_LaunchSideVolley_Frame;
typedef char check_m11_m11_pyrocontroller_launchsidevolley_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchSideVolley_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 step;
    u8 unknown15;
    s16 firstSide;
    s16 secondSide;
    s16 thirdSide;
    s16 fourthSide;
    s16 middle;
    REF firework;
    REF emitter;
} M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle_Frame;
typedef char check_m11_m11_pyrocontroller_launchsidevolleywithmiddle_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 messageRef;
    u32 geomRef;
    s32 sound;
} M11_M11_Pyrocontroller_PlayFireworkSound_Frame;
typedef char check_m11_m11_pyrocontroller_playfireworksound_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_PlayFireworkSound_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u16 result;
    u8 unknown16[2];
} M11_M11_Pyrocontroller_SelectLaunchSide_Frame;
typedef char check_m11_m11_pyrocontroller_selectlaunchside_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_SelectLaunchSide_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Frame;
typedef char check_m11_m11_pyrocontroller_repeatbothfireworksetsstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 index;
    u8 unknown15[2];
    u8 unknown17;
} M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Frame;
typedef char check_m11_m11_pyrocontroller_repeatbothfireworksetslongstate_run_frame[(sizeof(void *) != 4 || sizeof(M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Frame) == 0x18) ? 1 : -1];

const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_PlayFireworkSound_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworks_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworks2_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchBothFireworkSets_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchBothFireworkSetsState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSidesState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSides_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_root_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchBothRowsState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchBothRowsState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworks_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworks2_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_IdleState_enter_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_IdleState_destroy_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_IdleState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_IdleState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSideVolley_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstRow_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondRow_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_SelectLaunchSide_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_root_run_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_RepeatBothFireworkSetsState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound_fc;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_root;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksState2;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState;
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_fc;
const STATECONTROLLER M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState;
f32 M11_M11_Pyrocontroller_PlayFireworkSound(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchFirstFireworks(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchFirstFireworksState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchFirstFireworks2(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchBothFireworkSets(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchAlternatingSides(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_root_enter(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchBothRowsState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSecondFireworks(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSecondFireworksState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSecondFireworks2(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound(ScriptState *pSS);
void M11_M11_Pyrocontroller_Imports(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_IdleState_enter(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_IdleState_destroy(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_IdleState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSideVolley(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSideVolleyState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchFirstRow(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSecondRow(ScriptState *pSS);
void M11_M11_Pyrocontroller_on_message_aeb(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_af9(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_afb(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_afe(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_aff(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_b00(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_b03(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_af7(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_af8(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_af4(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_afa(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_b02(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_b01(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_afc(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_af5(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_af6(ScriptState *pSS, ZMSG msg, void *pData);
void M11_M11_Pyrocontroller_on_message_afd(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run(ScriptState *pSS);
void M11_M11_Pyrocontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData);
f32 M11_M11_Pyrocontroller_SelectLaunchSide(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_root_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound(ScriptState *pSS);
void M11_M11_Pyrocontroller_StaticImports(ScriptState *pSS);
void M11_M11_Pyrocontroller_Initialize(void);
f32 M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run(ScriptState *pSS);
f32 M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run(ScriptState *pSS);
void M11_M11_Pyrocontroller_UnpackResources(ScriptState *pSS);
void M11_M11_Pyrocontroller_UnpackStaticResources(ScriptState *pSS);

const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_PlayFireworkSound_fc = { M11_M11_Pyrocontroller_PlayFireworkSound, sizeof(M11_M11_Pyrocontroller_PlayFireworkSound_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworks_fc = { M11_M11_Pyrocontroller_LaunchFirstFireworks, sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworks_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchFirstFireworks_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksState_run_fc = { M11_M11_Pyrocontroller_LaunchFirstFireworksState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworks2_fc = { M11_M11_Pyrocontroller_LaunchFirstFireworks2, sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworks2_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchFirstFireworks2_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_fc = { M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound, sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run_fc = { M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchBothFireworkSets_fc = { M11_M11_Pyrocontroller_LaunchBothFireworkSets, sizeof(M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run_fc = { M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run_fc = { M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSides_fc = { M11_M11_Pyrocontroller_LaunchAlternatingSides, sizeof(M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame, callFlags), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run_fc = { M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_root_enter_fc = { M11_M11_Pyrocontroller_root_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchBothRowsState_run_fc = { M11_M11_Pyrocontroller_LaunchBothRowsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run_fc = { M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworks_fc = { M11_M11_Pyrocontroller_LaunchSecondFireworks, sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworks_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchSecondFireworks_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksState_run_fc = { M11_M11_Pyrocontroller_LaunchSecondFireworksState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworks2_fc = { M11_M11_Pyrocontroller_LaunchSecondFireworks2, sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworks2_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchSecondFireworks2_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_fc = { M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound, sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Frame, index), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_IdleState_enter_fc = { M11_M11_Pyrocontroller_IdleState_enter, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_IdleState_destroy_fc = { M11_M11_Pyrocontroller_IdleState_destroy, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_IdleState_run_fc = { M11_M11_Pyrocontroller_IdleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSideVolley_fc = { M11_M11_Pyrocontroller_LaunchSideVolley, sizeof(M11_M11_Pyrocontroller_LaunchSideVolley_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchSideVolley_Frame, step), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyState_run_fc = { M11_M11_Pyrocontroller_LaunchSideVolleyState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstRow_fc = { M11_M11_Pyrocontroller_LaunchFirstRow, sizeof(M11_M11_Pyrocontroller_LaunchFirstRow_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchFirstRow_Frame, step), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondRow_fc = { M11_M11_Pyrocontroller_LaunchSecondRow, sizeof(M11_M11_Pyrocontroller_LaunchSecondRow_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchSecondRow_Frame, step), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle_fc = { M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle, sizeof(M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle_Frame, step), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run_fc = { M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_SelectLaunchSide_fc = { M11_M11_Pyrocontroller_SelectLaunchSide, sizeof(M11_M11_Pyrocontroller_SelectLaunchSide_Frame), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_root_run_fc = { M11_M11_Pyrocontroller_root_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_fc = { M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run, sizeof(M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Frame, unknown17), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound_fc = { M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound, sizeof(M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound_Frame, step), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound_fc = { M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound, sizeof(M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound_Frame, step), 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run_fc = { M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run_fc = { M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run, sizeof(LocalVarEntry), 0, 0 };
const FUNCTIONCONTROLLER M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_fc = { M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run, sizeof(M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Frame), SC_LOCALS_SIZE(M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Frame, unknown17), 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_root = { &M11_M11_Pyrocontroller_root_run_fc, &M11_M11_Pyrocontroller_root_enter_fc, 0, 0, 0, 1, 1, 0, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksState = { &M11_M11_Pyrocontroller_LaunchFirstFireworksState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState = { &M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchBothFireworkSetsState = { &M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSidesState = { &M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState = { &M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchBothRowsState = { &M11_M11_Pyrocontroller_LaunchBothRowsState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState = { &M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksState = { &M11_M11_Pyrocontroller_LaunchSecondFireworksState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_IdleState = { &M11_M11_Pyrocontroller_IdleState_run_fc, &M11_M11_Pyrocontroller_IdleState_enter_fc, &M11_M11_Pyrocontroller_IdleState_destroy_fc, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyState = { &M11_M11_Pyrocontroller_LaunchSideVolleyState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState = { &M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_RepeatBothFireworkSetsState = { &M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksState2 = { &M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState = { &M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
const STATECONTROLLER M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState = { &M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_fc, 0, 0, 0, 0, 2, 1, &M11_M11_Pyrocontroller_root, 0 };
static const SCRIPTIMPORT M11_M11_Pyrocontroller_properties[] = { { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_REF, 1 }, { SIT_LONG, 1 }, { SIT_LONG, 1 }, { SIT_END, 0 } };
static const SAVEGAMESTATICS M11_M11_Pyrocontroller_statics[] = { { SGST_END, 0, 0 } };
const SCRIPTCREATOR __ob_script_M11_M11_Pyrocontroller = {
    "M11_M11_Pyrocontroller",
    sizeof(M11_M11_Pyrocontroller_Variables),
    0x0,
    &M11_M11_Pyrocontroller_root,
    0,
    0,
    M11_M11_Pyrocontroller_ProcessMessage,
    M11_M11_Pyrocontroller_Initialize,
    M11_M11_Pyrocontroller_statics,
    M11_M11_Pyrocontroller_Imports,
    M11_M11_Pyrocontroller_StaticImports,
    M11_M11_Pyrocontroller_UnpackResources,
    M11_M11_Pyrocontroller_UnpackStaticResources,
    M11_M11_Pyrocontroller_properties
};

f32 M11_M11_Pyrocontroller_PlayFireworkSound(ScriptState *pSS) {
    s32 messageData;
    LocalVarEntry *pFrame;
    const volatile M11_M11_Pyrocontroller_PlayFireworkSound_Frame *vframe;
    f32 result;
    s32 resume;
    pFrame = __ob_rt_frame(pSS);
    vframe = (const volatile M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageData = vframe->messageRef;
        SF.SendCommand(ScriptImports.Silevelcontrol__Getlevelcontrol(), MSG_m11_sendacticaterecursive, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (__ob_rt_check_timeout(pSS, 2)) {
            return 0.0f;
        }
    case 2:
        ScriptImports.Audio__Playsound3D(vframe->sound, vframe->geomRef);
        result = __ob_rt_return(pSS);
        return result;
    }
    result = __ob_rt_return(pSS);
    return result;
}

typedef union {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame M11_M11_Pyrocontroller_PlayFireworkSound;
    M11_M11_Pyrocontroller_SelectLaunchSide_Frame M11_M11_Pyrocontroller_SelectLaunchSide;
} M11_M11_Pyrocontroller_LaunchFirstFireworks_Children;

f32 M11_M11_Pyrocontroller_LaunchFirstFireworks(ScriptState *pSS) {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame *next;
    LocalVarEntry *pFrame;
    volatile M11_M11_Pyrocontroller_LaunchFirstFireworks_Frame *vframe;
    LocalVarEntry *child;
    u32 emitterIndex;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Pyrocontroller_LaunchFirstFireworks_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworks_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworks_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pyroFlags & 1)) {
            break;
        }
        vframe->index = 0;
    case 2:
    case 6:
check_first_firework_index:
        if ((s16)(s8)vframe->index < pScriptVariables->firstCount) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        vframe->launchSide = ((volatile M11_M11_Pyrocontroller_SelectLaunchSide_Frame *)pFrame->m_pNextVariables)->result;
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->firstFireworks, ((pScriptVariables->firstCount - (s8)vframe->index) + (s16)vframe->launchSide) - 2);
        emitterIndex = (pScriptVariables->firstCount - (s8)vframe->index) - 2;
        vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->firstEmitters, (s32)(emitterIndex + (emitterIndex >> 0x1F)) >> 1);
        next = (M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables;
        next->messageRef = vframe->ref;
        next->sound = pScriptVariables->firstSound;
        next->geomRef = vframe->ref2;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        vframe->index += 2;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto check_first_firework_index;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_LaunchFirstFireworks_Frame M11_M11_Pyrocontroller_LaunchFirstFireworks;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchFirstFireworksState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchFirstFireworksState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworksState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworksState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchFirstFireworks_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame M11_M11_Pyrocontroller_PlayFireworkSound;
    M11_M11_Pyrocontroller_SelectLaunchSide_Frame M11_M11_Pyrocontroller_SelectLaunchSide;
} M11_M11_Pyrocontroller_LaunchFirstFireworks2_Children;

f32 M11_M11_Pyrocontroller_LaunchFirstFireworks2(ScriptState *pSS) {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame *next;
    LocalVarEntry *pFrame;
    volatile M11_M11_Pyrocontroller_LaunchFirstFireworks2_Frame *vframe;
    LocalVarEntry *child;
    u8 index2;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Pyrocontroller_LaunchFirstFireworks2_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworks2_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworks2_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pyroFlags & 1)) {
            break;
        }
        vframe->index = 0;
    case 2:
    case 7:
check_first_firework_index:
        if ((s16)(s8)vframe->index < pScriptVariables->firstCount) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        vframe->launchSide = ((volatile M11_M11_Pyrocontroller_SelectLaunchSide_Frame *)pFrame->m_pNextVariables)->result;
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->firstFireworks, (s8)vframe->index + (s16)vframe->launchSide);
        index2 = vframe->index;
        vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->firstEmitters, (s32)((s8)index2 + ((u32)(s8)index2 >> 0x1F)) >> 1);
        next = (M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables;
        next->messageRef = vframe->ref;
        next->sound = pScriptVariables->firstSound;
        next->geomRef = vframe->ref2;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.1f;
    case 5:
    case 6:
        vframe->index += 2;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto check_first_firework_index;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame M11_M11_Pyrocontroller_PlayFireworkSound;
    M11_M11_Pyrocontroller_SelectLaunchSide_Frame M11_M11_Pyrocontroller_SelectLaunchSide;
} M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Children;

f32 M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound(ScriptState *pSS) {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame *next;
    LocalVarEntry *pFrame;
    volatile M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Frame *vframe;
    LocalVarEntry *child;
    u32 emitterIndex;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pyroFlags & 1)) {
            break;
        }
        vframe->index = 0;
    case 2:
    case 7:
check_first_firework_index:
        if ((s16)(s8)vframe->index < pScriptVariables->firstCount) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        vframe->launchSide = ((volatile M11_M11_Pyrocontroller_SelectLaunchSide_Frame *)pFrame->m_pNextVariables)->result;
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->firstFireworks, ((pScriptVariables->firstCount - (s8)vframe->index) + (s16)vframe->launchSide) - 2);
        emitterIndex = (pScriptVariables->firstCount - (s8)vframe->index) - 2;
        vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->firstEmitters, (s32)(emitterIndex + (emitterIndex >> 0x1F)) >> 1);
        next = (M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables;
        next->messageRef = vframe->ref;
        next->sound = pScriptVariables->secondSound;
        next->geomRef = vframe->ref2;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.1f;
    case 5:
    case 6:
        vframe->index += 2;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto check_first_firework_index;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_Frame M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound;
    M11_M11_Pyrocontroller_LaunchSecondFireworks2_Frame M11_M11_Pyrocontroller_LaunchSecondFireworks2;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 0.5f;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_LaunchSecondFireworks2_fc);
        return SC_CONTINUE;
    case 3:
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSound_fc);
        return SC_CONTINUE;
    case 4:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 5, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 5:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame M11_M11_Pyrocontroller_PlayFireworkSound;
    M11_M11_Pyrocontroller_SelectLaunchSide_Frame M11_M11_Pyrocontroller_SelectLaunchSide;
} M11_M11_Pyrocontroller_LaunchBothFireworkSets_Children;

f32 M11_M11_Pyrocontroller_LaunchBothFireworkSets(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    volatile M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame *vframe;
    LocalVarEntry *child;
    s32 clip;
    u8 index2;
    u8 index3;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchBothFireworkSets_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchBothFireworkSets_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pyroFlags & 1)) {
            break;
        }
        vframe->index = 0;
    case 2:
    case 6:
check_second_firework_index:
        if ((s16)(s8)vframe->index < pScriptVariables->secondCount) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
    case 7:
        vframe->index = 0;
    case 8:
    case 12:
check_first_firework_index:
        if ((s16)(s8)vframe->index < pScriptVariables->firstCount) {
            __ob_rt_call(pSS, pFrame, 9, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        vframe->secondLaunchSide = ((volatile M11_M11_Pyrocontroller_SelectLaunchSide_Frame *)pFrame->m_pNextVariables)->result;
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->secondFireworks, (s8)vframe->index + (s16)vframe->secondLaunchSide);
        index2 = vframe->index;
        vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->secondEmitters, (s32)((s8)index2 + ((u32)(s8)index2 >> 0x1F)) >> 1);
        ((volatile M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables)->messageRef = vframe->ref;
        clip = pScriptVariables->firstSound;
        {
            volatile M11_M11_Pyrocontroller_PlayFireworkSound_Frame *args = (volatile M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables;
            args->sound = clip;
            args->geomRef = vframe->ref2;
        }
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        vframe->index += 2;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto check_second_firework_index;
    case 9:
        vframe->firstLaunchSide = ((volatile M11_M11_Pyrocontroller_SelectLaunchSide_Frame *)pFrame->m_pNextVariables)->result;
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->firstFireworks, (s8)vframe->index + (s16)vframe->firstLaunchSide);
        index3 = vframe->index;
        vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->firstEmitters, (s32)((s8)index3 + ((u32)(s8)index3 >> 0x1F)) >> 1);
        ((volatile M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables)->messageRef = vframe->ref;
        clip = pScriptVariables->secondSound;
        {
            volatile M11_M11_Pyrocontroller_PlayFireworkSound_Frame *args = (volatile M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables;
            args->sound = clip;
            args->geomRef = vframe->ref2;
        }
        __ob_rt_call(pSS, pFrame, 10, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    case 10:
    case 11:
        vframe->index += 2;
        if (__ob_rt_check_timeout(pSS, 12)) {
            return 0.0f;
        }
        goto check_first_firework_index;
    case 13:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame M11_M11_Pyrocontroller_LaunchBothFireworkSets;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchBothFireworkSetsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchBothFireworkSets_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame M11_M11_Pyrocontroller_LaunchAlternatingSides;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchAlternatingSidesState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame *)pFrame->m_pNextVariables;
        next->frameFlags |= 1;
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchAlternatingSides_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Pyrocontroller_LaunchAlternatingSides(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile u8 startWithLaunch : 1;
        volatile u8 : 7;
        u8 beforeLaunchNext[3];
        volatile u8 launchNext : 1;
        volatile u8 : 7;
        volatile s8 step;
        volatile s16 firstSide;
        volatile s16 secondSide;
        volatile REF firework;
        volatile REF emitter;
    } AlternateFrame;
    typedef char check_alternate_frame[(sizeof(void *) != 4 || sizeof(AlternateFrame) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s16 side;
    } SideFrame;
    typedef char check_side_frame[(sizeof(void *) != 4 || sizeof(SideFrame) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF firework;
        REF emitter;
        s32 sound;
    } LaunchArguments;
    typedef char check_launch_arguments[(sizeof(void *) != 4 || sizeof(LaunchArguments) == 0x20) ? 1 : -1];
    AlternateFrame *pFrame = (AlternateFrame *)__ob_rt_frame(pSS);
    const M11_M11_Pyrocontroller_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LaunchArguments));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(LaunchArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!variables->active) {
            break;
        }
        pFrame->launchNext = pFrame->startWithLaunch;
        pFrame->step = 0;
    case 2:
    case 6:
nextSecond:
        if (pFrame->step < variables->secondCount) {
            if (pFrame->launchNext) {
                __ob_rt_call(pSS, &pFrame->header, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
                return SC_CONTINUE;
            }
        case 4:
            pFrame->launchNext = !pFrame->launchNext;
        case 5:
            pFrame->step += 2;
            if (__ob_rt_check_timeout(pSS, 6)) {
                return 0.0f;
            }
            goto nextSecond;
        }
    case 7:
        pFrame->step = 0;
    case 8:
    case 12:
nextFirst:
        if (pFrame->step < variables->firstCount) {
            if (pFrame->launchNext) {
                __ob_rt_call(pSS, &pFrame->header, 9, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
                return SC_CONTINUE;
            }
        case 10:
            pFrame->launchNext = !pFrame->launchNext;
        case 11:
            pFrame->step += 2;
            if (__ob_rt_check_timeout(pSS, 12)) {
                return 0.0f;
            }
            goto nextFirst;
        }
        break;
    case 3: {
        volatile LaunchArguments *arguments;
        pFrame->firstSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->secondFireworks, pFrame->step + pFrame->firstSide);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->secondEmitters, pFrame->step / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->firstSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 9: {
        volatile LaunchArguments *arguments;
        pFrame->secondSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->firstFireworks, pFrame->step + pFrame->secondSide);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->firstEmitters, pFrame->step / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->firstSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 10, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 13:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame M11_M11_Pyrocontroller_LaunchAlternatingSides;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame *next;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        next = (M11_M11_Pyrocontroller_LaunchAlternatingSides_Frame *)pFrame->m_pNextVariables;
        next->frameFlags &= 0xFE;
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchAlternatingSides_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Pyrocontroller_root_enter(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pScriptVariables->active = 1;
        pScriptVariables->alternateSide = 1;
        pScriptVariables->secondCount = ScriptImports.Zlist__Getcount(pScriptVariables->secondFireworks);
        pScriptVariables->firstCount = ScriptImports.Zlist__Getcount(pScriptVariables->firstFireworks);
    }
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_LaunchFirstRow_Frame M11_M11_Pyrocontroller_LaunchFirstRow;
    M11_M11_Pyrocontroller_LaunchSecondRow_Frame M11_M11_Pyrocontroller_LaunchSecondRow;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchBothRowsState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchBothRowsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchBothRowsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchBothRowsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchSecondRow_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_LaunchFirstRow_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound_Frame M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound;
    M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound_Frame M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound_fc);
        return SC_CONTINUE;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame M11_M11_Pyrocontroller_PlayFireworkSound;
    M11_M11_Pyrocontroller_SelectLaunchSide_Frame M11_M11_Pyrocontroller_SelectLaunchSide;
} M11_M11_Pyrocontroller_LaunchSecondFireworks_Children;

f32 M11_M11_Pyrocontroller_LaunchSecondFireworks(ScriptState *pSS) {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame *next;
    LocalVarEntry *pFrame;
    volatile M11_M11_Pyrocontroller_LaunchSecondFireworks_Frame *vframe;
    LocalVarEntry *child;
    u32 emitterIndex;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Pyrocontroller_LaunchSecondFireworks_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworks_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworks_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pyroFlags & 1)) {
            break;
        }
        vframe->index = 0;
    case 2:
    case 6:
check_second_firework_index:
        if ((s16)(s8)vframe->index < pScriptVariables->secondCount) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        vframe->launchSide = ((volatile M11_M11_Pyrocontroller_SelectLaunchSide_Frame *)pFrame->m_pNextVariables)->result;
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->secondFireworks, ((pScriptVariables->secondCount - (s8)vframe->index) + (s16)vframe->launchSide) - 2);
        emitterIndex = (pScriptVariables->secondCount - (s8)vframe->index) - 2;
        vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->secondEmitters, (s32)(emitterIndex + (emitterIndex >> 0x1F)) >> 1);
        next = (M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables;
        next->messageRef = vframe->ref;
        next->sound = pScriptVariables->secondSound;
        next->geomRef = vframe->ref2;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    case 4:
    case 5:
        vframe->index += 2;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto check_second_firework_index;
    case 7:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_LaunchSecondFireworks_Frame M11_M11_Pyrocontroller_LaunchSecondFireworks;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchSecondFireworksState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchSecondFireworksState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchSecondFireworks_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame M11_M11_Pyrocontroller_PlayFireworkSound;
    M11_M11_Pyrocontroller_SelectLaunchSide_Frame M11_M11_Pyrocontroller_SelectLaunchSide;
} M11_M11_Pyrocontroller_LaunchSecondFireworks2_Children;

f32 M11_M11_Pyrocontroller_LaunchSecondFireworks2(ScriptState *pSS) {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame *next;
    LocalVarEntry *pFrame;
    volatile M11_M11_Pyrocontroller_LaunchSecondFireworks2_Frame *vframe;
    LocalVarEntry *child;
    u8 index2;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Pyrocontroller_LaunchSecondFireworks2_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworks2_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworks2_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pyroFlags & 1)) {
            break;
        }
        vframe->index = 0;
    case 2:
    case 7:
check_second_firework_index:
        if ((s16)(s8)vframe->index < pScriptVariables->secondCount) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        vframe->launchSide = ((volatile M11_M11_Pyrocontroller_SelectLaunchSide_Frame *)pFrame->m_pNextVariables)->result;
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->secondFireworks, (s8)vframe->index + (s16)vframe->launchSide);
        index2 = vframe->index;
        vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->secondEmitters, (s32)((s8)index2 + ((u32)(s8)index2 >> 0x1F)) >> 1);
        next = (M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables;
        next->messageRef = vframe->ref;
        next->sound = pScriptVariables->secondSound;
        next->geomRef = vframe->ref2;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.1f;
    case 5:
    case 6:
        vframe->index += 2;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto check_second_firework_index;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame M11_M11_Pyrocontroller_PlayFireworkSound;
    M11_M11_Pyrocontroller_SelectLaunchSide_Frame M11_M11_Pyrocontroller_SelectLaunchSide;
} M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Children;

f32 M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound(ScriptState *pSS) {
    M11_M11_Pyrocontroller_PlayFireworkSound_Frame *next;
    LocalVarEntry *pFrame;
    volatile M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Frame *vframe;
    LocalVarEntry *child;
    u32 emitterIndex;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pFrame = __ob_rt_frame(pSS);
    vframe = (volatile M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Frame *)pFrame;
    pScriptVariables = pSS->m_pScriptVariables;
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (!(pScriptVariables->pyroFlags & 1)) {
            break;
        }
        vframe->index = 0;
    case 2:
    case 7:
check_second_firework_index:
        if ((s16)(s8)vframe->index < pScriptVariables->secondCount) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3:
        vframe->launchSide = ((volatile M11_M11_Pyrocontroller_SelectLaunchSide_Frame *)pFrame->m_pNextVariables)->result;
        vframe->ref = ScriptImports.Zlist__Getref(pScriptVariables->secondFireworks, ((pScriptVariables->secondCount - (s8)vframe->index) + (s16)vframe->launchSide) - 2);
        emitterIndex = (pScriptVariables->secondCount - (s8)vframe->index) - 2;
        vframe->ref2 = ScriptImports.Zlist__Getref(pScriptVariables->secondEmitters, (s32)(emitterIndex + (emitterIndex >> 0x1F)) >> 1);
        next = (M11_M11_Pyrocontroller_PlayFireworkSound_Frame *)pFrame->m_pNextVariables;
        next->messageRef = vframe->ref;
        next->sound = pScriptVariables->firstSound;
        next->geomRef = vframe->ref2;
        __ob_rt_call(pSS, pFrame, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    case 4:
        pFrame->m_lFunctionIndex = 5;
        return 0.1f;
    case 5:
    case 6:
        vframe->index += 2;
        if (__ob_rt_check_timeout(pSS, 7)) {
            return 0.0f;
        }
        goto check_second_firework_index;
    case 8:
        break;
    }
    SF.Free(pFrame->m_pNextVariables);
    pFrame->m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Pyrocontroller_Imports(ScriptState *pSS) {
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    SF.Input(&pScriptVariables->center, sizeof(pScriptVariables->center));
    SF.Input(&pScriptVariables->computerAction, sizeof(pScriptVariables->computerAction));
    SF.Input(&pScriptVariables->computer, sizeof(pScriptVariables->computer));
    SF.Input(&pScriptVariables->secondFireworks, sizeof(pScriptVariables->secondFireworks));
    SF.Input(&pScriptVariables->firstFireworks, sizeof(pScriptVariables->firstFireworks));
    SF.Input(&pScriptVariables->launchers, sizeof(pScriptVariables->launchers));
    SF.Input(&pScriptVariables->secondEmitters, sizeof(pScriptVariables->secondEmitters));
    SF.Input(&pScriptVariables->firstEmitters, sizeof(pScriptVariables->firstEmitters));
    SF.Input(&pScriptVariables->firstSound, sizeof(pScriptVariables->firstSound));
    SF.Input(&pScriptVariables->secondSound, sizeof(pScriptVariables->secondSound));
}

f32 M11_M11_Pyrocontroller_IdleState_enter(ScriptState *pSS) {
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    s8 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageData = 1;
        SF.SendScriptCommand(pScriptVariables->center, MSG_evm11_pyrodone, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Pyrocontroller_IdleState_destroy(ScriptState *pSS) {
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    s8 messageData;
    LocalVarEntry *pFrame;
    f32 result;
    s32 resume;
    pFrame = __ob_rt_frame(pSS);
    pScriptVariables = pSS->m_pScriptVariables;
    resume = pFrame->m_lFunctionIndex & SC_EXIT;
    switch (resume) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        messageData = 0;
        SF.SendScriptCommand(pScriptVariables->center, MSG_evm11_pyrodone, &messageData, pSS->m_rThis);
        result = 0.0f;
        if (!__ob_rt_check_timeout(pSS, 2)) {
            break;
        }
        return 0.0f;
    case 2:
        break;
    }
    result = __ob_rt_return(pSS);
    return result;
}

f32 M11_M11_Pyrocontroller_IdleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 1000.0f;
    case 2:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Pyrocontroller_LaunchSideVolley(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s8 step;
        volatile s16 firstSide;
        volatile s16 secondSide;
        volatile s16 thirdSide;
        volatile s16 fourthSide;
        volatile REF firework;
        volatile REF emitter;
    } VolleyFrame;
    typedef char check_volley_frame[(sizeof(void *) != 4 || sizeof(VolleyFrame) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s16 side;
    } SideFrame;
    typedef char check_side_frame[(sizeof(void *) != 4 || sizeof(SideFrame) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF firework;
        REF emitter;
        s32 sound;
    } LaunchArguments;
    typedef char check_launch_arguments[(sizeof(void *) != 4 || sizeof(LaunchArguments) == 0x20) ? 1 : -1];
    VolleyFrame *pFrame = (VolleyFrame *)__ob_rt_frame(pSS);
    const M11_M11_Pyrocontroller_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LaunchArguments));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(LaunchArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!variables->active) {
            break;
        }
        pFrame->step = 0;
    case 2:
    case 13:
nextVolley:
        if (pFrame->step < variables->firstCount / 2) {
            __ob_rt_call(pSS, &pFrame->header, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        volatile LaunchArguments *arguments;
        pFrame->firstSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->secondFireworks, pFrame->step + pFrame->firstSide);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->secondEmitters, pFrame->step / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->firstSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 4:
        __ob_rt_call(pSS, &pFrame->header, 5, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
        return SC_CONTINUE;
    case 5: {
        volatile LaunchArguments *arguments;
        pFrame->secondSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->secondFireworks, variables->secondCount - pFrame->step + pFrame->secondSide - 2);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->secondEmitters, (variables->secondCount - pFrame->step - 2) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->firstSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 6, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 6:
        __ob_rt_call(pSS, &pFrame->header, 7, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
        return SC_CONTINUE;
    case 7: {
        volatile LaunchArguments *arguments;
        pFrame->thirdSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->firstFireworks, pFrame->step + pFrame->thirdSide);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->firstEmitters, pFrame->step / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->firstSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 8, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 8:
        __ob_rt_call(pSS, &pFrame->header, 9, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
        return SC_CONTINUE;
    case 9: {
        volatile LaunchArguments *arguments;
        pFrame->fourthSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->firstFireworks, variables->firstCount - pFrame->step + pFrame->fourthSide - 2);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->firstEmitters, (variables->firstCount - pFrame->step - 2) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->firstSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 10, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 10:
        pFrame->header.m_lFunctionIndex = 11;
        return 0.1f;
    case 11:
    case 12:
        pFrame->step += 2;
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
        goto nextVolley;
    case 14:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_LaunchSideVolley_Frame M11_M11_Pyrocontroller_LaunchSideVolley;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchSideVolleyState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchSideVolleyState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchSideVolleyState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchSideVolleyState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchSideVolley_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Pyrocontroller_LaunchFirstRow(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s8 step;
        volatile s16 side;
        volatile s16 middle;
        volatile REF firework;
        volatile REF emitter;
    } RowFrame;
    typedef char check_row_frame[(sizeof(void *) != 4 || sizeof(RowFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s16 side;
    } SideFrame;
    typedef char check_side_frame[(sizeof(void *) != 4 || sizeof(SideFrame) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF firework;
        REF emitter;
        s32 sound;
    } LaunchArguments;
    typedef char check_launch_arguments[(sizeof(void *) != 4 || sizeof(LaunchArguments) == 0x20) ? 1 : -1];
    RowFrame *pFrame = (RowFrame *)__ob_rt_frame(pSS);
    const M11_M11_Pyrocontroller_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LaunchArguments));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(LaunchArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!variables->active) {
            break;
        }
        pFrame->step = 0;
    case 2:
    case 6:
nextLaunch:
        if (pFrame->step < variables->firstCount / 2) {
            pFrame->middle = variables->firstCount / 4 * 2;
            __ob_rt_call(pSS, &pFrame->header, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        volatile LaunchArguments *arguments;
        pFrame->side = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->firstFireworks, pFrame->middle - pFrame->step + pFrame->side);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->firstEmitters, (pFrame->middle - pFrame->step) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->firstSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 4:
    case 5:
        pFrame->step += 2;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto nextLaunch;
    case 7:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Pyrocontroller_LaunchSecondRow(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s8 step;
        volatile s16 side;
        volatile s16 middle;
        volatile REF firework;
        volatile REF emitter;
    } RowFrame;
    typedef char check_row_frame[(sizeof(void *) != 4 || sizeof(RowFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s16 side;
    } SideFrame;
    typedef char check_side_frame[(sizeof(void *) != 4 || sizeof(SideFrame) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF firework;
        REF emitter;
        s32 sound;
    } LaunchArguments;
    typedef char check_launch_arguments[(sizeof(void *) != 4 || sizeof(LaunchArguments) == 0x20) ? 1 : -1];
    RowFrame *pFrame = (RowFrame *)__ob_rt_frame(pSS);
    const M11_M11_Pyrocontroller_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LaunchArguments));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(LaunchArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!variables->active) {
            break;
        }
        pFrame->step = 0;
    case 2:
    case 6:
nextLaunch:
        if (pFrame->step < variables->secondCount / 2) {
            pFrame->middle = variables->secondCount / 4 * 2;
            __ob_rt_call(pSS, &pFrame->header, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        volatile LaunchArguments *arguments;
        pFrame->side = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->secondFireworks, pFrame->middle - pFrame->step + pFrame->side);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->secondEmitters, (pFrame->middle - pFrame->step) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->secondSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 4:
    case 5:
        pFrame->step += 2;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto nextLaunch;
    case 7:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Pyrocontroller_on_message_aeb(ScriptState *pSS, ZMSG msg, void *pData) {
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    ScriptImports.M11Levelcontrol__Usecomputer(pScriptVariables->computer, 0);
    SF.SendCommand(pScriptVariables->computerAction, MSG_actionhide, NULL, pSS->m_rThis);
    SF.SendCommand(pScriptVariables->center, MSG_evm11_pyrovalvefixed, NULL, pSS->m_rThis);
}

void M11_M11_Pyrocontroller_on_message_af9(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyrobackburst_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchFirstFireworksState;
    __ob_rt_call_state(pSS, stateFrame, 0xE, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_afb(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyroburnaround_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchFirstFireworksWithSecondSoundState;
    __ob_rt_call_state(pSS, stateFrame, 4, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_afe(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyroburstall_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchBothFireworkSetsState;
    __ob_rt_call_state(pSS, stateFrame, 9, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_aff(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyrobursteven_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchAlternatingSidesState;
    __ob_rt_call_state(pSS, stateFrame, 0xA, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_b00(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyroburstodd_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchAlternatingSidesFlippedState;
    __ob_rt_call_state(pSS, stateFrame, 0xB, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_b03(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyroeffectsactive_Payload *payload = pData;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    pScriptVariables->active = payload->pyroEffectsActive;
}

void M11_M11_Pyrocontroller_on_message_af7(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyrofireleft_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchBothRowsState;
    __ob_rt_call_state(pSS, stateFrame, 0xC, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_af8(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyrofireright_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchBothRowsCrossSoundsState;
    __ob_rt_call_state(pSS, stateFrame, 0xD, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_af4(ScriptState *pSS, ZMSG msg, void *pData) {
    s8 index = 0;
    const M11_M11_Pyrocontroller_Variables *variables = pSS->m_pScriptVariables;
    v3 launcherPosition;
    v3 aimCenter;
    v3 direction;

    ScriptImports.Zgeom__Getposition(&aimCenter, variables->center);
    aimCenter.y += 100.0f;
    for (;;) {
        REF launcher;
        if (index >= ScriptImports.Zlist__Getcount(variables->launchers)) {
            break;
        }
        launcher = ScriptImports.Zlist__Getref(variables->launchers, index);
        ScriptImports.Zgeom__Getposition(&launcherPosition, launcher);
        ScriptImports.Math__Vsub(&direction, &launcherPosition, &aimCenter);
        ScriptImports.Math__Vnorm(&direction);
        ScriptImports.Zgeom__Setposdir(launcher, &launcherPosition, &direction);
        index++;
    }
}

void M11_M11_Pyrocontroller_on_message_afa(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyrofrontburst_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchSecondFireworksState;
    __ob_rt_call_state(pSS, stateFrame, 0xF, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_b02(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyroinvmoses_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchSideVolleyState;
    __ob_rt_call_state(pSS, stateFrame, 6, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_b01(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyromoses_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState;
    __ob_rt_call_state(pSS, stateFrame, 5, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_afc(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyroraisehell_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_RepeatBothFireworkSetsState;
    __ob_rt_call_state(pSS, stateFrame, 7, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_af5(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyrosweepleft_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchSecondFireworksState2;
    __ob_rt_call_state(pSS, stateFrame, 2, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_af6(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyrosweepright_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState;
    __ob_rt_call_state(pSS, stateFrame, 3, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

void M11_M11_Pyrocontroller_on_message_afd(ScriptState *pSS, ZMSG msg, void *pData) {
    const MSG_ev_m11pyrothegrandfinal_Payload *payload = pData;
    LocalVarEntry *stateFrame;
    M11_M11_Pyrocontroller_Variables *pScriptVariables;

    pScriptVariables = pSS->m_pScriptVariables;
    stateFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
    if (stateFrame == NULL) {
        ZDebugBreak();
    }
    pScriptVariables->sideMode = payload->sideMode;
    ((ScriptStateChangeArguments *)stateFrame)->target = &M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState;
    __ob_rt_call_state(pSS, stateFrame, 8, &__ob_rt_change_state);
    SF.Free(stateFrame);
}

f32 M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s8 step;
        volatile s16 firstSide;
        volatile s16 secondSide;
        volatile s16 thirdSide;
        volatile s16 fourthSide;
        volatile s16 middle;
        volatile REF firework;
        volatile REF emitter;
    } VolleyFrame;
    typedef char check_volley_frame[(sizeof(void *) != 4 || sizeof(VolleyFrame) == 0x28) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s16 side;
    } SideFrame;
    typedef char check_side_frame[(sizeof(void *) != 4 || sizeof(SideFrame) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF firework;
        REF emitter;
        s32 sound;
    } LaunchArguments;
    typedef char check_launch_arguments[(sizeof(void *) != 4 || sizeof(LaunchArguments) == 0x20) ? 1 : -1];
    VolleyFrame *pFrame = (VolleyFrame *)__ob_rt_frame(pSS);
    const M11_M11_Pyrocontroller_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LaunchArguments));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(LaunchArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!variables->active) {
            break;
        }
        pFrame->step = 0;
    case 2:
    case 13:
nextVolley:
        if (pFrame->step < variables->firstCount / 2) {
            pFrame->middle = variables->secondCount / 4 * 2;
            __ob_rt_call(pSS, &pFrame->header, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        volatile LaunchArguments *arguments;
        pFrame->firstSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->secondFireworks, pFrame->middle - pFrame->step + pFrame->firstSide);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->secondEmitters, (pFrame->middle - pFrame->step) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->secondSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 4:
        __ob_rt_call(pSS, &pFrame->header, 5, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
        return SC_CONTINUE;
    case 5: {
        volatile LaunchArguments *arguments;
        pFrame->secondSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->secondFireworks, pFrame->middle + pFrame->step + pFrame->secondSide);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->secondEmitters, (pFrame->middle + pFrame->step) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->secondSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 6, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 6:
        __ob_rt_call(pSS, &pFrame->header, 7, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
        return SC_CONTINUE;
    case 7: {
        volatile LaunchArguments *arguments;
        pFrame->thirdSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->firstFireworks, pFrame->middle - pFrame->step + pFrame->thirdSide);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->firstEmitters, (pFrame->middle - pFrame->step) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->secondSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 8, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 8:
        __ob_rt_call(pSS, &pFrame->header, 9, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
        return SC_CONTINUE;
    case 9: {
        volatile LaunchArguments *arguments;
        pFrame->fourthSide = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->firstFireworks, pFrame->middle + pFrame->step + pFrame->fourthSide);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->firstEmitters, (pFrame->middle + pFrame->step) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->secondSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 10, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 10:
        pFrame->header.m_lFunctionIndex = 11;
        return 0.1f;
    case 11:
    case 12:
        pFrame->step += 2;
        if (__ob_rt_check_timeout(pSS, 13)) {
            return 0.0f;
        }
        goto nextVolley;
    case 14:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

typedef union {
    M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle_Frame M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddleState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        __ob_rt_call(pSS, pFrame, 2, &M11_M11_Pyrocontroller_LaunchSideVolleyWithMiddle_fc);
        return SC_CONTINUE;
    case 2:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 3, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M11_M11_Pyrocontroller_ProcessMessage(ScriptState *pSS, ZMSG msg, void *pData) {
    u16 message;

    message = msg;
    switch (message) {
    case MSG_ev_m11pyrosweepleft:
        M11_M11_Pyrocontroller_on_message_af5(pSS, message, pData);
        return;
    case MSG_evm11_pyrovalvefixed:
        M11_M11_Pyrocontroller_on_message_aeb(pSS, message, pData);
        return;
    default:
        return;
    case MSG_ev_m11pyrofixshow:
        M11_M11_Pyrocontroller_on_message_af4(pSS, message, pData);
        return;
    case MSG_ev_m11pyrosweepright:
        M11_M11_Pyrocontroller_on_message_af6(pSS, message, pData);
        return;
    case MSG_ev_m11pyrofireleft:
        M11_M11_Pyrocontroller_on_message_af7(pSS, message, pData);
        return;
    case MSG_ev_m11pyrofireright:
        M11_M11_Pyrocontroller_on_message_af8(pSS, message, pData);
        return;
    case MSG_ev_m11pyrobackburst:
        M11_M11_Pyrocontroller_on_message_af9(pSS, message, pData);
        return;
    case MSG_ev_m11pyrofrontburst:
        M11_M11_Pyrocontroller_on_message_afa(pSS, message, pData);
        return;
    case MSG_ev_m11pyroburnaround:
        M11_M11_Pyrocontroller_on_message_afb(pSS, message, pData);
        return;
    case MSG_ev_m11pyroraisehell:
        M11_M11_Pyrocontroller_on_message_afc(pSS, message, pData);
        return;
    case MSG_ev_m11pyrothegrandfinal:
        M11_M11_Pyrocontroller_on_message_afd(pSS, message, pData);
        return;
    case MSG_ev_m11pyroburstall:
        M11_M11_Pyrocontroller_on_message_afe(pSS, message, pData);
        return;
    case MSG_ev_m11pyrobursteven:
        M11_M11_Pyrocontroller_on_message_aff(pSS, message, pData);
        return;
    case MSG_ev_m11pyroburstodd:
        M11_M11_Pyrocontroller_on_message_b00(pSS, message, pData);
        return;
    case MSG_ev_m11pyromoses:
        M11_M11_Pyrocontroller_on_message_b01(pSS, message, pData);
        return;
    case MSG_ev_m11pyroinvmoses:
        M11_M11_Pyrocontroller_on_message_b02(pSS, message, pData);
        return;
    case MSG_ev_m11pyroeffectsactive:
        M11_M11_Pyrocontroller_on_message_b03(pSS, message, pData);
    }
}

f32 M11_M11_Pyrocontroller_SelectLaunchSide(ScriptState *pSS) {
    typedef struct {
        s32 active : 1;
        s32 alternateSide : 1;
        s32 : 30;
        s16 firstCount;
        s16 secondCount;
        REF center;
        u8 beforeSounds[0x14 - 0xC];
        s32 firstSound;
        s32 secondSound;
        s32 sideMode;
        REF firstFireworks;
        REF secondFireworks;
        REF launchers;
        REF firstEmitters;
        REF secondEmitters;
    } PyroScriptVariables;
    typedef char check_pyro_layout[(sizeof(void *) != 4 || sizeof(PyroScriptVariables) == 0x34) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s16 side;
    } SideFrame;
    typedef char check_side_frame[(sizeof(void *) != 4 || sizeof(SideFrame) == 0x18) ? 1 : -1];
    enum { FirstSide = 0,
        SecondSide = 1,
        AlternateSides = 2 };
    SideFrame *pFrame = (SideFrame *)__ob_rt_frame(pSS);
    PyroScriptVariables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0:
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    case 1:
        if (variables->sideMode == SecondSide) {
            pFrame->side = 1;
        } else if (variables->sideMode == FirstSide) {
            pFrame->side = 0;
        } else if (variables->sideMode == AlternateSides) {
            variables->alternateSide = !variables->alternateSide;
            if (variables->alternateSide) {
                pFrame->side = 0;
            } else {
                pFrame->side = 1;
            }
        }
    }
    return __ob_rt_return(pSS);
}

f32 M11_M11_Pyrocontroller_root_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *enterFrame;
    LocalVarEntry *stateChangeFrame;

    pFrame = __ob_rt_frame(pSS);
    switch (pFrame->m_lFunctionIndex) {
    case 0:
        pSS->m_pFunctionsVirtualTable = pSS->m_pCreator->m_pStateController->m_pFunctionsVirtualTable;
    case 1:
        enterFrame = SF.Alloc(sizeof(LocalVarEntry));
        pFrame->m_pNextVariables = enterFrame;
        if (enterFrame == NULL) {
            pFrame->m_lFunctionIndex = 1;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_root_enter_fc);
        return SC_CONTINUE;
    case 3:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    case 4:
        stateChangeFrame = SF.Alloc(sizeof(ScriptStateTransitionFrame));
        pFrame->m_pNextVariables = stateChangeFrame;
        if (stateChangeFrame == NULL) {
            pFrame->m_lFunctionIndex = 4;
            pSS->m_Flags &= ~SC_KEEP_RUNNING_MASK;
            return 0.0f;
        }
        pSS->m_Flags &= ~(SC_BLOCKS_ASYNC | SC_MESSAGE_CUE);
        pFrame->m_lFunctionIndex = 5;
        return 0.0f;
    case 5:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 6, &__ob_rt_change_state);
        return 0.0f;
    case 6:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
    }
    return SC_TERMINATE;
}

typedef union {
    M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame M11_M11_Pyrocontroller_LaunchBothFireworkSets;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Children;

f32 M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Frame *frame;
    const volatile M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Frame *)pFrame;
    vframe = (const volatile M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_RepeatBothFireworkSetsState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->index = 0;
    case 2:
    case 6:
loop_check:
        if ((s8)vframe->index < 2) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_LaunchBothFireworkSets_fc);
            return SC_CONTINUE;
        }
    case 7:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 8, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.4f;
    case 4:
    case 5:
        frame->index = vframe->index + 1;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto loop_check;
    case 8:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

f32 M11_M11_Pyrocontroller_LaunchFirstRowWithSecondSound(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s8 step;
        volatile s16 side;
        volatile s16 middle;
        volatile REF firework;
        volatile REF emitter;
    } RowFrame;
    typedef char check_row_frame[(sizeof(void *) != 4 || sizeof(RowFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s16 side;
    } SideFrame;
    typedef char check_side_frame[(sizeof(void *) != 4 || sizeof(SideFrame) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF firework;
        REF emitter;
        s32 sound;
    } LaunchArguments;
    typedef char check_launch_arguments[(sizeof(void *) != 4 || sizeof(LaunchArguments) == 0x20) ? 1 : -1];
    RowFrame *pFrame = (RowFrame *)__ob_rt_frame(pSS);
    const M11_M11_Pyrocontroller_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LaunchArguments));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(LaunchArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!variables->active) {
            break;
        }
        pFrame->step = 0;
    case 2:
    case 6:
nextLaunch:
        if (pFrame->step < variables->firstCount / 2) {
            pFrame->middle = variables->firstCount / 4 * 2;
            __ob_rt_call(pSS, &pFrame->header, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        volatile LaunchArguments *arguments;
        pFrame->side = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->firstFireworks, pFrame->middle + pFrame->step + pFrame->side);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->firstEmitters, (pFrame->middle + pFrame->step) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->secondSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 4:
    case 5:
        pFrame->step += 2;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto nextLaunch;
    case 7:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

f32 M11_M11_Pyrocontroller_LaunchSecondRowWithFirstSound(ScriptState *pSS) {
    typedef struct {
        LocalVarEntry header;
        volatile s8 step;
        volatile s16 side;
        volatile s16 middle;
        volatile REF firework;
        volatile REF emitter;
    } RowFrame;
    typedef char check_row_frame[(sizeof(void *) != 4 || sizeof(RowFrame) == 0x24) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        s16 side;
    } SideFrame;
    typedef char check_side_frame[(sizeof(void *) != 4 || sizeof(SideFrame) == 0x18) ? 1 : -1];
    typedef struct {
        LocalVarEntry header;
        REF firework;
        REF emitter;
        s32 sound;
    } LaunchArguments;
    typedef char check_launch_arguments[(sizeof(void *) != 4 || sizeof(LaunchArguments) == 0x20) ? 1 : -1];
    RowFrame *pFrame = (RowFrame *)__ob_rt_frame(pSS);
    const M11_M11_Pyrocontroller_Variables *variables = pSS->m_pScriptVariables;

    switch ((u16)(pFrame->header.m_lFunctionIndex & SC_EXIT)) {
    case 0: {
        LocalVarEntry *allocated = SF.Alloc(sizeof(LaunchArguments));
        pFrame->header.m_pNextVariables = allocated;
        if (allocated == NULL) {
            pFrame->header.m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->header.m_lNextVariablesSize = sizeof(LaunchArguments);
        pFrame->header.m_lExitFunctionIndex = SC_EXIT;
    }
    case 1:
        if (!variables->active) {
            break;
        }
        pFrame->step = 0;
    case 2:
    case 6:
nextLaunch:
        if (pFrame->step < variables->secondCount / 2) {
            pFrame->middle = variables->secondCount / 4 * 2;
            __ob_rt_call(pSS, &pFrame->header, 3, &M11_M11_Pyrocontroller_SelectLaunchSide_fc);
            return SC_CONTINUE;
        }
        break;
    case 3: {
        volatile LaunchArguments *arguments;
        pFrame->side = ((volatile SideFrame *)pFrame->header.m_pNextVariables)->side;
        pFrame->firework = ScriptImports.Zlist__Getref(variables->secondFireworks, pFrame->middle + pFrame->step + pFrame->side);
        pFrame->emitter = ScriptImports.Zlist__Getref(variables->secondEmitters, (pFrame->middle + pFrame->step) / 2);
        arguments = (volatile LaunchArguments *)pFrame->header.m_pNextVariables;
        arguments->firework = pFrame->firework;
        arguments->sound = variables->firstSound;
        arguments->emitter = pFrame->emitter;
        __ob_rt_call(pSS, &pFrame->header, 4, &M11_M11_Pyrocontroller_PlayFireworkSound_fc);
        return SC_CONTINUE;
    }
    case 4:
    case 5:
        pFrame->step += 2;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto nextLaunch;
    case 7:
        break;
    }
    SF.Free(pFrame->header.m_pNextVariables);
    pFrame->header.m_pNextVariables = NULL;
    return __ob_rt_return(pSS);
}

void M11_M11_Pyrocontroller_StaticImports(ScriptState *pSS) {
}

void M11_M11_Pyrocontroller_Initialize(void) {
}

typedef union {
    M11_M11_Pyrocontroller_LaunchSecondFireworks2_Frame M11_M11_Pyrocontroller_LaunchSecondFireworks2;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run_Children;

f32 M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksState2_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 0.5f;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_LaunchSecondFireworks2_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_Frame M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run_Children;

f32 M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSoundState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        pFrame->m_lFunctionIndex = 2;
        return 0.5f;
    case 2:
        __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_LaunchSecondFireworksWithFirstSound_fc);
        return SC_CONTINUE;
    case 3:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 4, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 4:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

typedef union {
    M11_M11_Pyrocontroller_LaunchBothFireworkSets_Frame M11_M11_Pyrocontroller_LaunchBothFireworkSets;
    ScriptStateTransitionFrame stateChange;
} M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Children;

f32 M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run(ScriptState *pSS) {
    LocalVarEntry *pFrame;
    M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Frame *frame;
    const volatile M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Frame *vframe;
    LocalVarEntry *child;

    pFrame = __ob_rt_frame(pSS);
    frame = (M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Frame *)pFrame;
    vframe = (const volatile M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Frame *)pFrame;
resume:
    switch ((u16)(pFrame->m_lFunctionIndex & SC_EXIT)) {
    case 0:
        child = SF.Alloc(sizeof(M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Children));
        pFrame->m_pNextVariables = child;
        if (child == NULL) {
            pFrame->m_lFunctionIndex = 0;
            return 0.0f;
        }
        pFrame->m_lNextVariablesSize = sizeof(M11_M11_Pyrocontroller_RepeatBothFireworkSetsLongState_run_Children);
        pFrame->m_lExitFunctionIndex = SC_EXIT;
    case 1:
        frame->index = 0;
    case 2:
    case 6:
loop_check:
        if ((s8)vframe->index < 4) {
            __ob_rt_call(pSS, pFrame, 3, &M11_M11_Pyrocontroller_LaunchBothFireworkSets_fc);
            return SC_CONTINUE;
        }
    case 7:
        pFrame->m_lFunctionIndex = 8;
        return 0.4f;
    case 3:
        pFrame->m_lFunctionIndex = 4;
        return 0.2f;
    case 4:
    case 5:
        frame->index = vframe->index + 1;
        if (__ob_rt_check_timeout(pSS, 6)) {
            return 0.0f;
        }
        goto loop_check;
    case 8:
        __ob_rt_call(pSS, pFrame, 9, &M11_M11_Pyrocontroller_LaunchBothFireworkSets_fc);
        return SC_CONTINUE;
    case 9:
        ((ScriptStateChangeArguments *)pFrame->m_pNextVariables)->target = &M11_M11_Pyrocontroller_IdleState;
        __ob_rt_call_state(pSS, pFrame, 10, &__ob_rt_change_state);
        return SC_CONTINUE;
    case 10:
    default:
        pFrame->m_lFunctionIndex = 1;
        if (!SF.CheckTimeout()) {
            goto resume;
        }
        return 0.0f;
    case SC_EXIT:
        SF.Free(pFrame->m_pNextVariables);
        pFrame->m_pNextVariables = NULL;
        pSS->m_pVariables->m_pFunctionController = NULL;
        return 0.0f;
    }
}

void M11_M11_Pyrocontroller_UnpackResources(ScriptState *pSS) {
}

void M11_M11_Pyrocontroller_UnpackStaticResources(ScriptState *pSS) {
}
