#ifndef OPENBLOOD_SCRIPTS_ALLLEVELS_ARMEDBARTENDER_H
#define OPENBLOOD_SCRIPTS_ALLLEVELS_ARMEDBARTENDER_H

#include "Alllevels/Armed.h"

#define ALLLEVELS_ARMEDBARTENDER_VARIABLES \
    ALLLEVELS_ARMED_VARIABLES \
    union { \
        u32 bartenderFlags; \
        struct { \
            u8 servingGuest : 1; \
            u8 glassRequested : 1; \
            u8 readyToServe : 1; \
            u8 : 5; \
            u8 glassRequestOption; \
            u8 : 8; \
            u8 : 8; \
        }; \
    }; \
    REF glassCloth; \
    REF glassRequester; \
    REF tableCloth; \
    REF guestScript; \
    s32 importedInt2B4; \
    anim cleanGlass; \
    anim cleanTable; \
    anim pourDrink; \
    anim stand; \
    REF barMarker; \
    REF firstGlass; \
    REF firstGlassRest; \
    REF secondGlass; \
    REF secondGlassRest; \
    REF guestTrigger;

typedef struct {
    ALLLEVELS_ARMEDBARTENDER_VARIABLES
} Alllevels_Armedbartender_Variables;
typedef char check_alllevels_armedbartender_variables[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_Variables) == 0x2d8) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    ScriptBool ready;
    u8 unknown15[3];
} Alllevels_Armedbartender_CheckReadyToServeGuest_Frame;
typedef char check_alllevels_armedbartender_checkreadytoserveguest_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_CheckReadyToServeGuest_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 itemHandlingFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 : 5;
        };
    };
    u8 itemHandlingFlagsPad;
    u8 unknown16;
    u8 unknown17;
} Alllevels_Armedbartender_CleanGlassWithCloth_Frame;
typedef char check_alllevels_armedbartender_cleanglasswithcloth_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_CleanGlassWithCloth_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u8 itemHandlingFlags;
        struct {
            u8 flag14_0 : 1;
            u8 flag14_1 : 1;
            u8 flag14_2 : 1;
            u8 : 5;
        };
    };
    u8 itemHandlingFlagsPad;
    u16 metakeyframenr;
    u16 metakeyframenr2;
    u8 unknown1A[2];
} Alllevels_Armedbartender_CleanTableWithCloth_Frame;
typedef char check_alllevels_armedbartender_cleantablewithcloth_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_CleanTableWithCloth_Frame) == 0x1c) ? 1 : -1];

#define ALLLEVELS_ARMEDBARTENDER_F185_ARGUMENTS \
    u8 option; \
    u8 unknown15[3];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_ARMEDBARTENDER_F185_ARGUMENTS
} Alllevels_Armedbartender_F185_Frame;
typedef char check_alllevels_armedbartender_f185_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_F185_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    union {
        u32 frameFlags;
        struct {
            u8 reverse : 1;
            u8 : 7;
            u8 : 8;
            u8 : 8;
            u8 : 8;
        };
    };
    f32 forward;
    f32 sideways;
    REF subject;
    f32 x;
    f32 y;
    f32 z2;
    f32 x2;
    f32 y2;
    f32 z;
    u8 unknown3C[40];
    f32 y3;
    u8 unknown68[8];
    f32 y4;
    u8 unknown74[4];
} Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame;
typedef char check_alllevels_armedbartender_placesubjectrelativetobarmarker_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_PlaceSubjectRelativeToBarMarker_Frame) == 0x78) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 detachedFlags;
    u8 unknown15[3];
    REF leftHandItem;
    REF rightHandItem;
} Alllevels_Armedbartender_PutAwayGlassesAndCloths_Frame;
typedef char check_alllevels_armedbartender_putawayglassesandcloths_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_PutAwayGlassesAndCloths_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 hasGlass;
    u8 unknown15[3];
    s32 glassRequester;
} Alllevels_Armedbartender_RequestGlass_Frame;
typedef char check_alllevels_armedbartender_requestglass_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_RequestGlass_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 unknown14[4];
    f32 roll;
    s32 moveResult;
} Alllevels_Armedbartender_RunBartenderRoutine_Frame;
typedef char check_alllevels_armedbartender_runbartenderroutine_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_RunBartenderRoutine_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u8 option;
    u8 unknown15[3];
    REF requester;
    u8 unknown1C[4];
    s32 moveResult;
    REF marker;
    v3 direction;
    v3 position;
} Alllevels_Armedbartender_ServeDrinkToGuest_Frame;
typedef char check_alllevels_armedbartender_servedrinktoguest_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_ServeDrinkToGuest_Frame) == 0x40) ? 1 : -1];

#define ALLLEVELS_ARMEDBARTENDER_SERVEDRINK_ARGUMENTS \
    u8 option; \
    u8 unknown15[3];

typedef struct {
    LocalVarEntry header;
    ALLLEVELS_ARMEDBARTENDER_SERVEDRINK_ARGUMENTS
} Alllevels_Armedbartender_ServeDrink_Frame;
typedef char check_alllevels_armedbartender_servedrink_frame[(sizeof(void *) != 4 || sizeof(Alllevels_Armedbartender_ServeDrink_Frame) == 0x18) ? 1 : -1];

#endif
