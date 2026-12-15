#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_BASEBOID_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_BASEBOID_H

#include "openblood/decompiled.h"

#define ALLLEVELS_BASEBOID_VARIABLES \
    union { \
        s32 boidFlags; \
        struct { \
            u8 primaryAnimPlaying : 1; \
            u8 secondaryAnimPlaying : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 primaryAnimId; \
    s32 secondaryAnimId;

typedef struct {
    ALLLEVELS_BASEBOID_VARIABLES
} Alllevels_Baseboid_Variables;
typedef char check_alllevels_baseboid_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Baseboid_Variables) == 0xc) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame;
typedef char check_alllevels_baseboid_playprimaryanimationsegment_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Baseboid_PlayPrimaryAnimationSegment_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim clip;
    u8 unknown16[2];
} Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame;
typedef char check_alllevels_baseboid_playsecondaryanimationclipuntildone_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Baseboid_PlaySecondaryAnimationClipUntilDone_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame;
typedef char check_alllevels_baseboid_playsecondaryanimationsegmentuntildone_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Baseboid_PlaySecondaryAnimationSegmentUntilDone_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 end;
    f32 landingTime;
    f32 speed;
    f32 start;
    anim clip;
    u8 unknown2A[2];
    v3 direction;
    v3 position;
} Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame;
typedef char check_alllevels_baseboid_playsecondaryinterpolatedanimationuntildone_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Baseboid_PlaySecondaryInterpolatedAnimationUntilDone_Frame) == 0x44) ? 1 : -1];


#endif
