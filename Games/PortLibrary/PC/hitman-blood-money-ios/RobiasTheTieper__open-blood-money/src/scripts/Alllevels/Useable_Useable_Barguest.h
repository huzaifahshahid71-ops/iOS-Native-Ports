#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_BARGUEST_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_USEABLE_USEABLE_BARGUEST_H

#include "Alllevels/Useable_Useable_Object.h"

#define ALLLEVELS_USEABLE_USEABLE_BARGUEST_VARIABLES \
    ALLLEVELS_USEABLE_USEABLE_OBJECT_VARIABLES \
    union { \
        s32 flags; \
        struct { \
            u8 drinkServed : 1; \
            u8 bartenderReady : 1; \
            u8 inUse : 1; \
            u8 : 5; \
            u8 : 8; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF bartenderScript; \
    REF drink; \
    REF drinkPosition; \
    REF guestScript; \
    u8 unknown14[4];

typedef struct {
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_VARIABLES
} Alllevels_Useable_Useable_Barguest_Variables;
typedef char check_alllevels_useable_useable_barguest_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_Variables) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F0_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Barguest_F0_Frame;
typedef char check_alllevels_useable_useable_barguest_f0_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_F0_Frame) == 0x20) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_BARGUEST_F10_ARGUMENTS \
    union { \
        s32 frameFlags; \
        struct { \
            u8 : 8; \
            u8 quickTurn : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF guest;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_F10_ARGUMENTS
} Alllevels_Useable_Useable_Barguest_F10_Frame;
typedef char check_alllevels_useable_useable_barguest_f10_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_F10_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_F6_ARGUMENTS
    u8 results;
    s8 glassOption;
    s8 requestedOption;
    u8 unknown1B;
    f32 waitStart;
    anim idleClip;
    u8 unknown22[2];
    REF drink;
    REF usePoint;
} Alllevels_Useable_Useable_Barguest_F6_Frame;
typedef char check_alllevels_useable_useable_barguest_f6_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_F6_Frame) == 0x2c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        REF guest;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} Alllevels_Useable_Useable_Barguest_F7_Frame;
typedef char check_alllevels_useable_useable_barguest_f7_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_F7_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_BARGUEST_F8_ARGUMENTS \
    REF guest;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_F8_ARGUMENTS
} Alllevels_Useable_Useable_Barguest_F8_Frame;
typedef char check_alllevels_useable_useable_barguest_f8_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_F8_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_BARGUEST_PLAYDRINKANIMATION_ARGUMENTS \
    union { \
        REF guest; \
        struct { \
            u32 : 8; \
            u32 takeGlass : 1; \
            u32 : 23; \
        }; \
    };

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_PLAYDRINKANIMATION_ARGUMENTS
    anim idleClip;
    u8 unknown1A[2];
    REF usePoint;
    v3 direction;
    v3 position;
} Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_Frame;
typedef char check_alllevels_useable_useable_barguest_playdrinkanimation_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_PlayDrinkAnimation_Frame) == 0x38) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 detachedFlags;
    u8 unknown15[3];
    u32 drink;
} Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_Frame;
typedef char check_alllevels_useable_useable_barguest_takedrinkstate_destroy_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_TakeDrinkState_destroy_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 resultFlags;
    u8 unknown15[3];
    REF guest;
    anim idleClip;
    u8 unknown1E[2];
    REF usePoint;
    v3 direction;
    v3 position;
} Alllevels_Useable_Useable_Barguest_TakeDrinkState_run_Frame;
typedef char check_alllevels_useable_useable_barguest_takedrinkstate_run_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_TakeDrinkState_run_Frame) == 0x3c) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_BARGUEST_CHOOSEGLASSOPTION_ARGUMENTS \
    union { \
        s32 frameFlags; \
        struct { \
            u8 : 8; \
            u8 quickTurn : 1; \
            u8 : 7; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF guest;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_CHOOSEGLASSOPTION_ARGUMENTS
} Alllevels_Useable_Useable_Barguest_ChooseGlassOption_Frame;
typedef char check_alllevels_useable_useable_barguest_chooseglassoption_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_ChooseGlassOption_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        REF guest;
        struct {
            u8 flag14_0 : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
} Alllevels_Useable_Useable_Barguest_GuestArrived_Frame;
typedef char check_alllevels_useable_useable_barguest_guestarrived_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_GuestArrived_Frame) == 0x18) ? 1 : -1];

#define ALLLEVELS_USEABLE_USEABLE_BARGUEST_GUESTLEAVING_ARGUMENTS \
    REF guest;

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_BARGUEST_GUESTLEAVING_ARGUMENTS
} Alllevels_Useable_Useable_Barguest_GuestLeaving_Frame;
typedef char check_alllevels_useable_useable_barguest_guestleaving_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_GuestLeaving_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s8 pickedUp;
    u8 isRegularDrink;
    u8 unknown16[2];
    u32 item;
    union {
        u32 drinkFlags;
        struct {
            u8 attached : 1;
            u8 pickUpSucceeded : 1;
            u8 : 6;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    s32 metakeyframenr;
    u16 clip;
    u8 unknown26[2];
} Alllevels_Useable_Useable_Barguest_PickUpDrink_Frame;
typedef char check_alllevels_useable_useable_barguest_pickupdrink_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_PickUpDrink_Frame) == 0x28) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_TRYRESERVEUSEPOINT_ARGUMENTS
    u32 m_rThis;
} Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_Frame;
typedef char check_alllevels_useable_useable_barguest_tryreserveusepoint_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_TryReserveUsePoint_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_USEABLE_USEABLE_OBJECT_USEOBJECT_ARGUMENTS
    u8 results;
    s8 glassOption;
    s8 requestedOption;
    u8 unknown1B;
    f32 waitStart;
    anim idleClip;
    u8 unknown22[2];
    REF drink;
    REF usePoint;
} Alllevels_Useable_Useable_Barguest_UseObject_Frame;
typedef char check_alllevels_useable_useable_barguest_useobject_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Useable_Useable_Barguest_UseObject_Frame) == 0x2c) ? 1 : -1];

#endif
