/* Lit like Mario inside a house. Going through a door (evt_door.c's house_in), the game blends the map to
 * black with alpha 0 (evt_dark), so everything not exempt goes dark and then vanishes: icons fail the alpha
 * test (iconGX's blend stage takes the blend's alpha), models go black. The game exempts only Mario, its two
 * party slots and what the door lists (npc_dark: the 0x1800 material flags; icons ICON_FLAG_NO_MAP_BLEND).
 * Anything of the port's drawn in a room (a pose, an icon) is in none of those lists, so it has to say so
 * itself: these mirror Mario's state, the one thing the door always lights. */
#ifndef PORT_HOUSE_LIGHT_H
#define PORT_HOUSE_LIGHT_H

#include "driver/animdrv.h"
#include "driver/icondrv.h"
#include "mario/mario.h"

#define PORT_HOUSE_LIT_FLAGS (ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2)

/* 1 while a house's dark is on (Mario inside, lit against the blended town) */
static inline int portHouseDark(void) {
    MarioWork* mario = marioGetPtr();
    s32 pose;
    if (mario == NULL || (pose = mario->paperAnimGroupId[marioAnimeId()]) < 0) {
        return 0;
    }
    return (animPoseGetMaterialFlag(pose) & ANIM_MATERIAL_FLAG_NO_BLEND) != 0;
}

/* a pose of the port's own drawn beside Mario (a ghost, a Pixl, a sticker): lit as he is */
static inline void portPoseLitLikeMario(s32 pose) {
    if (pose < 0) {
        return;
    }
    if (portHouseDark()) {
        animPoseSetMaterialFlagOn(pose, PORT_HOUSE_LIT_FLAGS);
    } else {
        animPoseSetMaterialFlagOff(pose, PORT_HOUSE_LIT_FLAGS);
    }
}

/* the icon flags for an icon of the port's drawn in a room with Mario: unblended while he is lit */
static inline s16 portIconLitLikeMario(s16 flags) {
    return portHouseDark() ? (s16)(flags | ICON_FLAG_ITEM_NO_BLEND) : flags;
}

#endif
