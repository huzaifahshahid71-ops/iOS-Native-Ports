/* Remake menus and windows on the headless build: the set lives in port/settings/features/remake_ui.cpp, which is
 * Aurora's only, so no picture is ever replaced here; this only lets icondrv.c's portRemakeUiHasIcon link. */
#include "port/remake_icons.h"

int portRemakeUiHas(const void* texels, int w, int h, int format) {
    (void)texels; (void)w; (void)h; (void)format;
    return 0;
}
