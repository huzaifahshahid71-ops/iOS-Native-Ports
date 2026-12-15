/* The trophy room's gallery on the headless build (port/include/port/postgame.h): the room is Aurora-only, so no
 * gallery view is ever up there (the story test's auto never stands down for it). */
#include "port/postgame.h"

int portTrophyGalleryUp(void) {
    return 0;
}
