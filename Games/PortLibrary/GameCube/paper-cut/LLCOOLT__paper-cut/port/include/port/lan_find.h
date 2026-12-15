#ifndef PORT_LAN_FIND_H
#define PORT_LAN_FIND_H

/* Find games on your network (port/src/common/lan_find_pc.c): rooms on the
 * same local network listed without a code.
 *
 * A host that chose "Show my room on this network" (the setting
 * online_lan_show, each player's own, off by default) says so once a second
 * with a small UDP datagram: to the local broadcast address 255.255.255.255,
 * which routers never pass on, and to 127.0.0.1 (another game on this
 * computer), with a time-to-live of 1 so it can't go further. It names its
 * Paper Cut's online protocol and disc, how the room is reached (by address:
 * its port; a relay room: its code, which goes nowhere but these datagrams),
 * how many play and the host's name. The Online page's join page listens
 * while it is open, and only takes datagrams from a private, link-local or
 * loopback address: a row for each room heard in the last few seconds, A
 * joins it (by address at the sender's address and the port; a room by its
 * code). Nothing is sent while not hosting, and nothing is ever sent beyond
 * the local network.
 *
 * Tests: $TTYD_LAN_PORT (the datagrams' port, 47701 otherwise), $TTYD_LAN_FIND=1
 * (listen from the start), $TTYD_LAN_JOIN=1 (join the first room that can be
 * joined, once, as the page's row would); $TTYD_SET_online_lan_show=1 shows a
 * host's room. Not in the browser build (no UDP there): every call is a
 * no-op. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_LAN_FIND_PORT 47701
#define PORT_LAN_ROOMS 6

typedef struct PortLanRoom {
    char name[32];    /* the host's name: UTF-8, cleaned of control characters and markup; "" none */
    char where[64];   /* what portStateSyncJoin takes: "address:port" (by address) or the room's code */
    int byAddress;    /* 1: by address, 0: a relay room */
    int players, max; /* in it now, at most */
    int ok;           /* 1: this game can play with it (the same disc and online protocol; a room: a relay here) */
} PortLanRoom;

/* Each game frame (statesync_pc.c's portStateSyncGameFrame): the host's datagram, the listener's reading. */
void portLanFindFrame(void);
/* The join page is open: listen (asked each frame; it stops a second after the last ask). */
void portLanFindListen(void);
/* The rooms heard lately, newest first; 0 when i is past them. */
int portLanFindCount(void);
int portLanFindGet(int i, PortLanRoom* out);
/* "Show my room on this network": the setting, read and set (saved). */
int portLanFindShowMine(void);
void portLanFindSetShowMine(int on);
/* This game says its room on the network now (hosting, the setting on, a seat free). */
int portLanFindShowing(void);

#ifdef __cplusplus
}
#endif

#endif
