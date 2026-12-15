#ifndef PORT_SS_KERSTI_H
#define PORT_SS_KERSTI_H

/* Kersti beside Mario (port/src/common/ss_kersti_pc.c; the setting "ss_kersti", Games and mods > Sticker Star, on by
 * default; Experimental): with the player's own Sticker Star linked (port/include/port/sticker_star.h portSsOn),
 * Kersti floats at Mario's shoulder in the field, drawn from that game's own model (Graphics/party/p_lucie02) by
 * the game's own animation driver. She is a field companion only: no party slot, no battle, nothing saved.
 *
 * Ask her (the Tattle's role in the field), one press on every input: the game's Y while she's out and Mario is free
 * on his feet, off a boat or plane panel and with nothing else on screen asking for Y (a controller's Y, the
 * keyboard's F, as Controls > Bindings has the game's Y), Ask Kersti's own key or button if one is bound there, a
 * left click on her or a tap on her (a generous target); the Partner hint key or button (H, Back + A) asks her too. She asks what about, as a talk's choice: this room (where the
 * story goes next, and the Star Pieces and Shine Sprites still hidden in it), the people here (the nearest one, by
 * name) or the foes here (the nearest one's HP, Defense and how to beat it, from its battle data); with the Partner
 * hint on, "Ask my partner" has the partner say where next (qol_pc.c), as the key does without her. Every line is
 * Paper Cut's own, in the menu language; she floats over to the one she talks about. She also floats over to whoever
 * Goombella tattles in the field. Not online and not in a replay (a talk there would differ between the games).
 *
 * Hidden in battle, through long scenes, without a game linked and with the setting off: then nothing changes.
 *
 * Tests: "[kersti] follows Mario in <map> (a/<model>)", "[kersti] asked (<how>)" (how: kHow's, "the game's Y"...), "[kersti] room: <text>",
 * "[kersti] people: <text>", "[kersti] foes: <text>" (what she says, UTF-8). $TTYD_SS_KERSTI_ASK=<frames>: asked
 * that many frames into the field; $TTYD_SS_KERSTI_PICK=<row>: the choice's row taken (0 room, 1 people, 2 foes,
 * 3 the partner's hint). */

#ifdef __cplusplus
extern "C" {
#endif

/* how she was asked (the log's) */
enum {
    PORT_KERSTI_BY_BUTTON, /* the Partner hint key or button */
    PORT_KERSTI_BY_MOUSE,  /* a left click on her */
    PORT_KERSTI_BY_TAP,    /* a tap on her */
    PORT_KERSTI_BY_PAGE,   /* the settings page's Ask Kersti */
    PORT_KERSTI_BY_Y,      /* the game's Y in the field */
    PORT_KERSTI_BY_ACTION, /* Ask Kersti's own key or button (Controls > Bindings) */
};

/* on: linked, the setting on, the Experimental tag not turned off */
int portSsKerstiOn(void);
/* out now beside Mario (drawn this frame or the last) */
int portSsKerstiOut(void);
/* Each frame (system.c): her follow, her pose, her tap zone, a question asked */
void portSsKerstiFrame(void);
/* Ask her (how: PORT_KERSTI_BY_*): 1 when she is out and takes it (the talk starts once Mario is free), else 0
 * (qol_pc.c's Partner hint goes on as before) */
int portSsKerstiAsk(int how);
/* A click at (nx, ny), 0-1 across the picture, is on her (menu_tap_pc.c, ping_pc.c: such a click is hers) */
int portSsKerstiAt(float nx, float ny);
/* Her middle in the game's 2D units (tests: flows_pc.c "dev click kersti:"); 0 when she isn't drawn */
int portSsKerstiScreen(float* gx, float* gy);
/* Goombella's field Tattle (party_kuribo.c, through spm_pixls_pc.c portSpmPixlTattle): xyz the one tattled */
void portSsKerstiTattle(const float* xyz);
/* The Start menu's Party tab (src/window/win_party.c's Sticker Star tab): her model made as the menu makes its
 * partners' (its pose id, -1 none: not linked, no room), freed with them, and drawn in the partners' wheel's place
 * (mtx the menu's model matrix, her middle at its place; on: flying in colour, off: still in the menu's grey); 1 if
 * she was drawn */
int portSsKerstiMenuOpen(void);
void portSsKerstiMenuClose(int pose);
int portSsKerstiMenuDraw(int pose, float (*mtx)[4], int on);
/* the setting declared (settings page, headless) */
void portSsKerstiDeclare(void);

#ifdef __cplusplus
}
#endif

#endif
