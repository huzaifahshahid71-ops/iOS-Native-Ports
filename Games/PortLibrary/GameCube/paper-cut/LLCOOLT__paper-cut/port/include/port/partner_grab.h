#ifndef PORT_PARTNER_GRAB_H
#define PORT_PARTNER_GRAB_H

/* Other players' characters grab items (GitHub #128; always on). A character another player walks (player 2's partner,
 * Brothers mode's Luigi, players 3 and 4's companions; online, the guests' seats) picks up a field item it touches
 * as Mario does (src/driver/itemdrv.c): coins, hearts and flowers at once with their own sounds; any other item
 * through the game's own get (its jingle, the "You got" box over that character, the pouch, a full bag's choice).
 * That player's A or B closes the box too.
 *
 * Left to Mario: key items (Shine Sprites aside) and an item with a pickup script of its own, whose scenes expect
 * Mario beside it. Characters the game walks itself (a partner nobody plays) pick up nothing, as before.
 *
 * Online the host's game alone decides: a guest's or a watcher's game picks nothing up (its characters are the
 * host's, drawn where the host's game has them). The host's pickup goes to every game as Mario's own does: the
 * room's sync takes the item away (statesync_room_pc.c) and the pouch's changes carry the count, so an item is
 * never taken twice. */


#ifdef __cplusplus
extern "C" {
#endif

struct PartyEntry;

/* second_player_pc.c: the characters this game's other players walk now, in the field (Brothers mode's Luigi first,
 * then the co-op helpers whose seat is taken, here or online), each with its player's controller port (1-3) in
 * ports; how many (at most max). None in a battle, on an online guest's or watcher's game. */
int portPartnerGrabbers(struct PartyEntry** out, int* ports, int max);

/* src/driver/itemdrv.c: 1 while another player's character's get is under way (its "You got" box, Mario waiting
 * keyed off): scripted walks read it as Mario's own pickup, not a scene (input_pc.c walk_to) */
int portPartnerGrabUnderWay(void);

#ifdef __cplusplus
}
#endif

#endif
