/* The effects' data layouts by callback (port/include/port/eff_layout.h): each effect file registers its table
 * (written by tools/port/gen_eff_layouts.py) at start-up; the in-between frames look an effect's up by the
 * callback it runs. */
#include <stdint.h>
#include "port/eff_layout.h"

#define EFF_LAYOUT_SLOTS 1024 /* a power of two, well over the ~180 callbacks */

static const PortEffLayout* sSlots[EFF_LAYOUT_SLOTS];

static u32 slotOf(EffectCallback callback) {
    uintptr_t h = (uintptr_t)callback;
    h ^= h >> 17;
    h *= 0x9E3779B1u;
    return (u32)(h >> 7) & (EFF_LAYOUT_SLOTS - 1);
}

void portEffLayoutRegister(const PortEffLayout* layouts, int count) {
    int i;
    for (i = 0; i < count; i++) {
        u32 s = slotOf(layouts[i].callback);
        u32 n;
        for (n = 0; n < EFF_LAYOUT_SLOTS; n++, s = (s + 1) & (EFF_LAYOUT_SLOTS - 1)) {
            if (sSlots[s] == NULL || sSlots[s]->callback == layouts[i].callback) {
                sSlots[s] = &layouts[i];
                break;
            }
        }
    }
}

const PortEffLayout* portEffLayoutFind(EffectCallback callback) {
    u32 s = slotOf(callback);
    u32 n;
    if (callback == NULL) {
        return NULL;
    }
    for (n = 0; n < EFF_LAYOUT_SLOTS && sSlots[s] != NULL; n++, s = (s + 1) & (EFF_LAYOUT_SLOTS - 1)) {
        if (sSlots[s]->callback == callback) {
            return sSlots[s];
        }
    }
    return NULL;
}
