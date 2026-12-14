/* Two languages at once (port/include/port/dual_text.h): the message windows' places, for the second
 * language's text under them (port/settings/features/dual_text.cpp draws it). Reads only. */
#include "port/dual_text.h"
#include "driver/windowdrv.h"
#include <stddef.h>

int portDualTextWindowSpan(const void* window, float* top, float* bottom) {
    const WindowEntry* w = (const WindowEntry*)window;
    if (w == NULL || !(w->flags & WINDOW_FLAG_USED)) {
        return 0;
    }
    /* (the decomp's names: "height" runs across the screen, "width" down it) */
    *top = w->y;
    *bottom = w->y - w->width;
    return 1;
}
