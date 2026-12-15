#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_RADIOCONTROLLER_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_RADIOCONTROLLER_H

#include "openblood/decompiled.h"

#define ALLLEVELS_RADIOCONTROLLER_VARIABLES \
    union { \
        s32 radioFlags; \
        struct { \
            u8 isDestroyed : 1; \
            u8 announce : 1; \
            u8 arrivalBroadcast : 1; \
            u8 timed : 1; \
            u8 : 4; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF sound; \
    s32 trackIndex; \
    s32 selectedTrack; \
    s32 currentTrackIndex; \
    f32 delay; \
    f32 alternateDelay; \
    f32 startTime; \
    s32 tracks[4]; \
    s32 alternateTracks[4]; \
    union { \
        s32 importedAlternateTracks[4]; \
        struct { \
            u32 arrivalResponse; \
            s32 importedAlternateTrack1; \
            s32 importedAlternateTrack2; \
            s32 importedAlternateTrack3; \
        }; \
    }; \
    s32 importedTracks[4]; \
    s32 resourceId;

typedef struct {
    ALLLEVELS_RADIOCONTROLLER_VARIABLES
} Alllevels_Radiocontroller_Variables;
typedef char check_alllevels_radiocontroller_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Radiocontroller_Variables) == 0x64) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 selectedTrack;
    union {
        u32 callFlags;
        struct {
            u8 trackAvailable : 1;
            u8 foundTrack : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 candidate;
    s32 trackCount;
} Alllevels_Radiocontroller_ChooseRandomAvailableTrack_Frame;
typedef char check_alllevels_radiocontroller_chooserandomavailabletrack_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Radiocontroller_ChooseRandomAvailableTrack_Frame) == 0x24) ? 1 : -1];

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
    s32 track;
} Alllevels_Radiocontroller_IsTrackAvailable_Frame;
typedef char check_alllevels_radiocontroller_istrackavailable_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Radiocontroller_IsTrackAvailable_Frame) == 0x1c) ? 1 : -1];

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
    s32 candidate;
    s32 nextIndex;
    f32 endTime;
    f32 startTime;
} Alllevels_Radiocontroller_ChooseNextTrackState_run_Frame;
typedef char check_alllevels_radiocontroller_choosenexttrackstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Radiocontroller_ChooseNextTrackState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 sourceRef;
} Alllevels_Radiocontroller_PlayTrackState_run_Frame;
typedef char check_alllevels_radiocontroller_playtrackstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Radiocontroller_PlayTrackState_run_Frame) == 0x18) ? 1 : -1];


#endif
