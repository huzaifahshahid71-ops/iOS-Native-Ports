#ifndef PORT_REMAKE_ACTRACK_H
#define PORT_REMAKE_ACTRACK_H
/* Remake menus and windows: the action commands' light track (the brown bar the game builds of icon.tpl's end and
 * middle pieces, ICON_08F / ICON_08E / ICON_090, under the timing lights: src/battle/ac/ac_button_down.c,
 * ac_signal_timing.c, ac_stick_keep_left.c) as the remake's plain gauge frame (its action gauge layout's frame, plain
 * end and navy back in its channel: the set's "ac_track" picture), its ends kept and its middle stretched along the
 * game's pieces. The lights, star and buttons stay the game's draws on top (the set has the lights as the remake's
 * small lights in the game's colours). port/src/aurora/remake_actrack_aurora.c;
 * the headless build has none (the game's pieces). TTYD_REMAKE_GC_ACTRACK (anything but "0") keeps the game's. */

#ifdef __cplusplus
extern "C" {
#endif

/* the track over the game's pieces: x0 the first (left end) piece's middle, x1 the last (right end) piece's, y their
 * bottom (iconDispGx's pos.y: the pieces are 16 x 24, standing on it). 1 when drawn (the game's pieces are then not
 * drawn), 0 when off */
int portRemakeAcTrackDisp(float x0, float x1, float y);

#ifdef __cplusplus
}
#endif

#endif
