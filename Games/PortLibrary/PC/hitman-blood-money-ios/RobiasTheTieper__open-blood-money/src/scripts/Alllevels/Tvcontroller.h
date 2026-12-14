#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_TVCONTROLLER_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_TVCONTROLLER_H

#include "openblood/decompiled.h"

#define ALLLEVELS_TVCONTROLLER_VARIABLES \
    union { \
        u32 flags; \
        struct { \
            u8 isDestroyed : 1; \
            u8 hitmanArrived : 1; \
            u8 autoSwitch : 1; \
            u8 needsAudioUpdate : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 currentChannel; \
    s32 queuedChannel; \
    s32 specialChannel; \
    f32 lastSwitchTime; \
    s32 channel4; \
    s32 channel5; \
    s32 channel6; \
    s32 channel7; \
    REF channels[13]; \
    REF specialSound;

typedef struct {
    ALLLEVELS_TVCONTROLLER_VARIABLES
} Alllevels_Tvcontroller_Variables;
typedef char check_alllevels_tvcontroller_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_Variables) == 0x5c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 selectedChannel;
    union {
        u32 callFlags;
        struct {
            u8 channelAvailable : 1;
            u8 foundChannel : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 candidate;
    s32 channelCount;
} Alllevels_Tvcontroller_ChooseRandomAvailableChannel_Frame;
typedef char check_alllevels_tvcontroller_chooserandomavailablechannel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_ChooseRandomAvailableChannel_Frame) == 0x24) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 channelObject;
} Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame;
typedef char check_alllevels_tvcontroller_deactivatecurrentchannel_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_DeactivateCurrentChannel_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 available : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 channel;
} Alllevels_Tvcontroller_IsChannelAvailable_Frame;
typedef char check_alllevels_tvcontroller_ischannelavailable_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_IsChannelAvailable_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 channelIndex;
    u32 sndobjsoundobjectref;
    u32 channelObject;
} Alllevels_Tvcontroller_root_enter_Frame;
typedef char check_alllevels_tvcontroller_root_enter_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_root_enter_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 channelIndex;
    u32 specialObject;
    u32 channelObject;
} Alllevels_Tvcontroller_HitmanArrivingState_run_Frame;
typedef char check_alllevels_tvcontroller_hitmanarrivingstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_HitmanArrivingState_run_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 nextChannel;
} Alllevels_Tvcontroller_ChooseNextChannelState_run_Frame;
typedef char check_alllevels_tvcontroller_choosenextchannelstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_ChooseNextChannelState_run_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 channelIndex;
    u32 channelGeom;
} Alllevels_Tvcontroller_ShowChannelState_run_Frame;
typedef char check_alllevels_tvcontroller_showchannelstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Tvcontroller_ShowChannelState_run_Frame) == 0x1c) ? 1 : -1];


#endif
