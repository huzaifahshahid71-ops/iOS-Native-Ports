#ifndef PORT_BADGE_FAVS_H
#define PORT_BADGE_FAVS_H

/* Badge favourites and filters ("badge_favs", Helpers > Partners and badges, off by default;
 * port/src/common/badge_favs_pc.c): in Find on the Badges list (port/include/port/menu_search.h), {X} (or a click
 * or tap on the row's star place) stars a badge as a favourite, a star beside its name; Show gains Favourites
 * and the kinds: Jump, Hammer, Partner, Defence and FP. Favourites are by badge, kept on this device for every
 * file (<user>/practice/badge_favourites.txt). Nothing that changes play. */

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_BADGE_KIND_JUMP = 1,
    PORT_BADGE_KIND_HAMMER = 2,
    PORT_BADGE_KIND_PARTNER = 4,
    PORT_BADGE_KIND_DEFENCE = 8,
    PORT_BADGE_KIND_FP = 16,
};

/* the setting */
int portBadgeFavsOn(void);
/* badge id is a favourite */
int portBadgeFav(int id);
/* stars it or takes the star off (saved at once); its new state */
int portBadgeFavToggle(int id);
/* the kinds badge id is (PORT_BADGE_KIND_* bits; 0 for one of none: Paper Cut's own new badges); Paper Mario
 * 64's by the TTYD badges they give */
int portBadgeKinds(int id);

#ifdef __cplusplus
}
#endif

#endif
