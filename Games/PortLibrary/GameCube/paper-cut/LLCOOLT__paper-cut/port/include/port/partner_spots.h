#ifndef PORT_PARTNER_SPOTS_H
#define PORT_PARTNER_SPOTS_H
/* Where a partner can help (idea ballot 2, #19; setting "partner_spots", off by default): a faint partner face floats
 * over each spot in the room where a field ability of a partner Mario has does something, as the game's own icons
 * float (the "!" over Mario): Flurrie's blow-away walls, Bobbery's cracks, Koops's switches out of reach, Yoshi's
 * gaps (over what lies beyond them), the switch only Vivian's shadow shows. Drawn only: it changes nothing in play.
 *
 * Flurrie's and Bobbery's spots are found as the room sets them up (evt_cloud.c's pieces, casedrv.c's bomb cases);
 * the others are listed by hand, room by room, each at a thing of the room's own (a switch, a block, an item) while
 * it still matters (port/src/aurora/partner_spots_aurora.c). */
#ifdef __cplusplus
extern "C" {
#endif

/* src/event/evt_cloud.c: the hit objects of the pieces Flurrie can still blow away in this room */
int portCloudPieces(const char** names, int max);

/* 1: the setting is on */
int portPartnerSpotsOn(void);
/* Each frame (src/system.c, Aurora): the spots found and drawn */
void portPartnerSpotsFrame(void);

#ifdef __cplusplus
}
#endif

#endif
