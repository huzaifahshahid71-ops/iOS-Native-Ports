#ifndef PORT_REMAKE_PARTYWHEEL_H
#define PORT_REMAKE_PARTYWHEEL_H
/* The partner wheel (port/settings/features/partner_wheel.cpp) in the remake's partner ring, with Remake menus on
 * (port/src/aurora/remake_partywheel_aurora.c, Aurora only): the remake's ring (its partner change layout's ring), its
 * partners' faces, the one pointed at smiling over its glow (that layout's icon), placed and sized as the
 * layouts say (asked by bone and animation name, port/include/port/remake_layout.h); the pictures are the set's
 * (remake_ui_table.inc "partner wheel" rows, made at Prepare from the player's files). The wheel's choosing is the
 * same either way. Off with TTYD_REMAKE_GC_PARTYWHEEL set, without Remake menus, or without the pictures. */

#ifdef __cplusplus
extern "C" {
#endif

/* the remake's ring is drawn (and portUiPostPic draws its pictures) */
int portRemakePartyWheelOn(void);

/* the ring in the remake's units (1920 x 1080, y up), from the ring's middle: its partners' ellipse (rx, ry),
 * the ring picture's box about that middle (box: x0, y0, x1, y1), a face's size as shown and as pointed at, and
 * the glow's size behind the one pointed at */
typedef struct PortRemakePartyWheelGeom {
    float rx, ry;
    float box[4];
    float face, faceChosen, glow;
} PortRemakePartyWheelGeom;
int portRemakePartyWheelGeom(PortRemakePartyWheelGeom* g);
/* the ring's height (0-1) frames into its opening (the layout's In animation) */
float portRemakePartyWheelOpen(float frame);

/* the pictures for portUiPostPic */
#define PORT_RMPW_RING 0
#define PORT_RMPW_GLOW 1
/* a partner's face (wheel id 1-7, Yoshi in his colour; smile: as pointed at); a Paper Mario 64 partner's or a Pixl's
 * (the wheel's ids) the sticker Paper Cut makes of them from the player's ROM or disc (his glad face smiling; a Pixl's
 * one picture for both); -1 none (nothing linked) */
int portRemakePartyWheelFace(int id, int smile);

#ifdef __cplusplus
}
#endif
#endif
