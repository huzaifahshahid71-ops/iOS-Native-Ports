// eff_spark.c: spark effect entry (effSparkEntry) with its main and draw callbacks.
#pragma once

#include "driver/camdrv.h"
#include "driver/effdrv.h"
#include <dolphin/types.h>

EffectEntry* effSparkEntry(s32 type, f32 x, f32 y, f32 z);
#ifdef TARGET_PC
/* one burst of the ring (each spark once), then it fades and deletes itself: effSparkEntry's ring repeats
   until soft-deleted, which a caller that only wants a flash never does (it piles up for the rest of the room) */
EffectEntry* portSparkOnceEntry(s32 type, f32 x, f32 y, f32 z);
/* the ring kept going at (x, y, z), `scale` its size (0.9 as made): a pending soft delete or fade called off (a
   holder that keeps it on something calls this each frame, and soft-deletes it when that's gone) */
void portSparkHold(EffectEntry* effect, f32 x, f32 y, f32 z, f32 scale);
#endif
