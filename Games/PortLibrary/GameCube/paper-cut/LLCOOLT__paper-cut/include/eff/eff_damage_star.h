// eff_damage_star.c: damage-star effect: effDamageStarEntry.
#pragma once

#include "driver/effdrv.h"
#include "dolphin/types.h"

EffectEntry* effDamageStarEntry(s32 type, s32 number, f32 x, f32 y, f32 z, f32 scale, f32 angle);
#ifdef TARGET_PC
/* the star's middle in the world, where its number shows (0 if it's not a damage star) */
int portDamageStarSpot(EffectEntry* effect, Vec* out);
/* the star's size now against its resting size (it pops in bigger) */
f32 portDamageStarSize(EffectEntry* effect);
/* the star moved by (dx, dy) */
void portDamageStarShift(EffectEntry* effect, f32 dx, f32 dy);
#endif
