#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_ALLIGATOR_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_ALLIGATOR_H

#include "Alllevels/Baseboid.h"

#define ALLLEVELS_ALLIGATOR_VARIABLES \
    ALLLEVELS_BASEBOID_VARIABLES \
    REF prey; \
    REF lair; \
    REF feedingBox; \
    REF waypointList; \
    u16 attackAnim; \
    u16 deathCrampsAnim; \
    anim deadAnim; \
    anim eatChicken; \
    anim uBOpenJawAnim; \
    anim rollVictimAnim; \
    u16 shakeVictimAnim; \
    anim swimForward;

typedef struct {
    ALLLEVELS_ALLIGATOR_VARIABLES
} Alllevels_Alligator_Variables;
typedef char check_alllevels_alligator_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Alligator_Variables) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame;
typedef char check_alllevels_alligator_playprimaryanimationsegment_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Alligator_PlayPrimaryAnimationSegment_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim clip;
    u8 unknown16[2];
} Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame;
typedef char check_alllevels_alligator_playsecondaryanimationclipuntildone_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Alligator_PlaySecondaryAnimationClipUntilDone_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 playbackMode;
    f32 from;
    f32 speed;
    f32 to;
    anim clip;
    u8 unknown26[2];
} Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame;
typedef char check_alllevels_alligator_playsecondaryanimationsegmentuntildone_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Alligator_PlaySecondaryAnimationSegmentUntilDone_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 basefuncScript;
    u32 prey;
    v3 dragTarget;
} Alllevels_Alligator_SwimToDinnerState_run_Frame;
typedef char check_alllevels_alligator_swimtodinnerstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Alligator_SwimToDinnerState_run_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF prey;
} Alllevels_Alligator_SwimBackToLairState_run_Frame;
typedef char check_alllevels_alligator_swimbacktolairstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Alligator_SwimBackToLairState_run_Frame) == 0x18) ? 1 : -1];


#endif
