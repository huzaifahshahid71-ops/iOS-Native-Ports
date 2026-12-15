#ifndef OPENBLOOD_SCRIPTS_M02_M02_PARTYMEMBER_H
#define OPENBLOOD_SCRIPTS_M02_M02_PARTYMEMBER_H

#include "Alllevels/Civilian.h"

#define M02_M02_PARTYMEMBER_VARIABLES \
    ALLLEVELS_CIVILIAN_VARIABLES \
    union { \
        s32 mask; \
        struct { \
            u8 savedUpperBodyLocked : 1; \
            u8 hasGreeted : 1; \
            u8 : 6; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    s32 partyController; \
    u16 drinkClip; \
    anim getUpFrontAnim; \
    anim getUpFrontFastAnim; \
    anim listen01Anim; \
    anim listen02Anim; \
    anim listen04Anim; \
    anim greetClip; \
    anim standIdle; \
    anim smoking; \
    anim talk01Anim; \
    anim talk02Anim; \
    anim talk04Anim; \
    anim yawn; \
    anim grumble; \
    anim headLook; \
    anim lookWatch; \
    anim scratchHead; \
    anim shrugShoulder; \
    anim cough; \
    u8 unknown2BE[2];

typedef struct {
    M02_M02_PARTYMEMBER_VARIABLES
} M02_M02_Partymember_Variables;
typedef char check_m02_m02_partymember_variables[(sizeof(void *) != 4 || sizeof(M02_M02_Partymember_Variables) == 0x2c0) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim chosenClip;
    u8 unknown16[2];
    f32 clipRoll;
} M02_M02_Partymember_ChooseIdleAnimation_Frame;
typedef char check_m02_m02_partymember_chooseidleanimation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partymember_ChooseIdleAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim chosenClip;
    u8 unknown16[2];
    f32 clipRoll;
} M02_M02_Partymember_ChooseListenAnimation_Frame;
typedef char check_m02_m02_partymember_chooselistenanimation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partymember_ChooseListenAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    anim chosenClip;
    u8 unknown16[2];
    f32 clipRoll;
} M02_M02_Partymember_ChooseTalkAnimation_Frame;
typedef char check_m02_m02_partymember_choosetalkanimation_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partymember_ChooseTalkAnimation_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF guest;
    f32 distancebetweenobjects;
    u8 unknown1C[4];
} M02_M02_Partymember_GreetGuest_Frame;
typedef char check_m02_m02_partymember_greetguest_frame[(sizeof(void *) != 4 || sizeof(M02_M02_Partymember_GreetGuest_Frame) == 0x20) ? 1 : -1];

typedef Alllevels_Civilian_StateVariables M02_M02_Partymember_StateVariables;

#endif
