#ifndef OPENBLOOD_SCRIPTS_M08_MODULE_SUPPORT_H
#define OPENBLOOD_SCRIPTS_M08_MODULE_SUPPORT_H

#include "openblood/decompiled.h"
#include "Alllevels/Perceptionconverter.h"

typedef struct {
    LocalVarEntry header;
    s32 mode;
    f32 end;
    f32 land;
    f32 speed;
    f32 start;
    u16 clip;
    u8 unknown2A[2];
    v3 direction;
    v3 position;
} M08_PlayInterpolatedAnimation_Frame;
typedef char check_m08_playinterpolatedanimation_frame[(sizeof(void *) != 4 || sizeof(M08_PlayInterpolatedAnimation_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF damageSource;
    eInterestlevel interest;
    ScriptPerception perception;
} SendDamagePerception_Frame;
typedef char check_senddamageperception_frame[(sizeof(void *) != 4 || sizeof(SendDamagePerception_Frame) == 0x44) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 alertLevel;
} M08_SetAlertLevel_Frame;
typedef char check_m08_setalertlevel_frame[(sizeof(void *) != 4 || sizeof(M08_SetAlertLevel_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    s32 trackedItem;
} M08_SetTrackedItem_Frame;
typedef char check_m08_settrackeditem_frame[(sizeof(void *) != 4 || sizeof(M08_SetTrackedItem_Frame) == 0x18) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF result;
    REF slot;
    REF burger;
} M08_GetBurgerInElevatorSlot_Frame;
typedef char check_m08_getburgerinelevatorslot_frame[(sizeof(void *) != 4 || sizeof(M08_GetBurgerInElevatorSlot_Frame) == 0x20) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    REF result;
    REF slot;
} M08_GetElevatorContainer_Frame;
typedef char check_m08_getelevatorcontainer_frame[(sizeof(void *) != 4 || sizeof(M08_GetElevatorContainer_Frame) == 0x1c) ? 1 : -1];

typedef struct {
    LocalVarEntry header;
    u32 item;
    v3 rebirthPosition;
} M08_ReturnFoodItemToStock_Frame;
typedef char check_m08_returnfooditemtostock_frame[(sizeof(void *) != 4 || sizeof(M08_ReturnFoodItemToStock_Frame) == 0x24) ? 1 : -1];


typedef struct {
    LocalVarEntry header;
    REF result;
    REF servingPoint;
    REF firstItem;
    REF secondItem;
    REF selectedItem;
} M08_TakeItemFromElevator_Frame;
typedef char check_m08_takeitemfromelevator_frame[(sizeof(void *) != 4 || sizeof(M08_TakeItemFromElevator_Frame) == 0x28) ? 1 : -1];

#endif
