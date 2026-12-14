#ifndef PORT_REMAKE_FX_ENTRY_H
#define PORT_REMAKE_FX_ENTRY_H

/* Remake effects' one line in each GameCube effect entry function (port/include/port/remake_fx.h has the rest).
 * include/driver/effdrv.h includes only this, and ~1,270 files include effdrv.h: keep it to these two calls. A new
 * remake effect call goes in remake_fx.h, and the file that uses it includes remake_fx.h itself (under #ifdef
 * TARGET_PC in src/), with its no-op twin in effdrv.h's #else for the matching build. */

#ifdef __cplusplus
extern "C" {
#endif

/* an effect entry function (__func__) made `effect` (an EffectEntry) with first int argument `type` (-1 when it has
 * none) at x, y, z, sized `scale`: 1 when the remake's set draws in its place */
int portRemakeFxEntry(const char* func, int type, float x, float y, float z, float scale, void* effect);
/* the same for an entry function that returns another entry function's effect (its rows replace the inner one's
 * when it has any); returns the effect */
void* portRemakeFxEntryRet(const char* func, int type, float x, float y, float z, float scale, void* effect);

#ifdef __cplusplus
}
#endif

/* the one line in each GameCube effect entry function, right after effEntry() */
#define PORT_REMAKE_FX(type, x, y, z, scale, effect) \
    portRemakeFxEntry(__func__, (type), (x), (y), (z), (scale), (effect))

#endif
