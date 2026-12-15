#ifndef PORT_REMAKE_ACPLATE_H
#define PORT_REMAKE_ACPLATE_H
/* Remake menus and windows: an action command's own plate (the remake draws each move's lights in a plate of its own,
 * holes and all, where the game builds one plain brown bar: port/include/port/remake_actrack.h). The plate's picture
 * is the set's (remake_ui_table_p1.inc, made at Prepare from the player's ui/battle files); its holes are its layout's
 * locators (the stick's, the small lights', the star's and the signals'), read at run time. Drawn at the game's
 * lights' size: the remake's small light's box as big as the game's 24-unit light. A plate
 * is there only for the number of lights the remake made one for; any other number keeps the plain track.
 * port/src/aurora/remake_acplate_aurora.c; the headless build has none. TTYD_REMAKE_GC_ACPLATE (anything but "0"), or
 * TTYD_REMAKE_GC_ACTRACK, keeps the plain track. */

#ifdef __cplusplus
extern "C" {
#endif

enum {
    /* the stick held left until the lights fill (src/battle/ac/ac_stick_keep_left.c: the Hammer's and its kin's):
       the remake's Hammer plates, for 3, 4, 6 and 9 lights before the star; its holes: -1 the stick's circle, 0 to
       lights - 1 the small lights, lights the star */
    PORT_AC_PLATE_HAMMER = 0,
    /* the signal timing (src/battle/ac/ac_signal_timing.c), lights (its lead-in signals) then signals; holes 0 to
       lights - 1 the small lights, lights to lights + signals - 1 the signals' holes */
    PORT_AC_PLATE_SIGNAL_KEY1 = 1,   /* 3 lights, one button (Vivian's Shade Fist) */
    PORT_AC_PLATE_SIGNAL_STICK3 = 2, /* 2 lights, three stick directions (Flurrie's Dodgy Fog) */
    PORT_AC_PLATE_SIGNAL_KEY3 = 3,   /* 2 lights, three buttons (Bobbery's Hold Fast) */
};

/* the plate for that many small lights (the star or the signals not counted) drawn with its left end at left and its
 * middle at midY (the 2D camera's units, y up); 1 when drawn (the game's bar, unlit lights and unlit star are then not
 * drawn: the plate has them), 0 when there is none */
int portRemakeAcPlateDisp(int kind, int lights, float left, float midY);
/* the middle of the plate's hole which (see the kinds) on the plate drawn so; 0 when there is no plate or hole */
int portRemakeAcPlateHole(int kind, int lights, int which, float left, float midY, float* x, float* y);
/* the plate's width drawn so; 0 when there is no plate */
float portRemakeAcPlateWidth(int kind, int lights);
/* the Hammer's: where the game's picture for its hole which goes (-1 the stick's circle, 0 to lights - 1 the small
 * lights, lights the star) on the plate drawn so: iconDispGx's place (its middle across, its foot: the picture
 * centred on the hole) and scale (the remake's part against the game's picture); 0 when there is no plate */
int portRemakeAcPlatePlace(int kind, int lights, int which, float left, float midY, float* x, float* y, float* scale);

#ifdef __cplusplus
}
#endif

#endif
