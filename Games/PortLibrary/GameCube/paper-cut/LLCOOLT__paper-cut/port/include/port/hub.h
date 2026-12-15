#ifndef PORT_HUB_H
#define PORT_HUB_H
/* Hub lobbies (0.6.0, docs/ONLINE_RELAY.md): walk Rogueport, Glitzville or the trophy room with up to 15
 * others. Each player plays their own game; the others are drawn as ghosts where they walk (on the same map
 * as this player), with their name over them, the emotes and set phrases they send in a balloon, and paper
 * notes as anywhere. No battles are shared, nothing of the game changes: a hub is draw-only, as the ghosts
 * of online play are (statesync_ghost_pc.c).
 *
 * The relay's side is its own room type (port/relay/src/index.js, the Hub class: /hub/<PLACE><SHARD>), apart
 * from online play's rooms; the stream is watcher-light: this game's place and pose only when they change, at
 * most four a second (the relay passes five at most), an emote or a set phrase at most one each 1.5 s. Its
 * messages are this file's own (PORT_HUB_PROTOCOL; tools/port/sync_protocol.py keeps its record as it does
 * online play's): a hub never mixes with a room, and a game can't be in both at once (a room's session
 * leaves the hub).
 *
 * port/src/common/hub_pc.c; the balloons and name tags: port/src/aurora/hub_aurora.c; the Start menu's page:
 * pause_online_aurora.c (Multiplayer, Hub lobbies...). Tests: $TTYD_HUB_JOIN=<gor|tou|tik> joins that hub at
 * the start ($TTYD_SYNC_TEST_RELAY: the stand-in relay, tools/port/sync_test_relay.py), $TTYD_HUB_EMOTE_AT=
 * <frame>:<emote> and $TTYD_HUB_SAY_AT=<frame>:<phrase>:<word> send one then. */

#ifdef __cplusplus
extern "C" {
#endif

/* Bump it when a hub message's layout or meaning changes (sync_protocol.py fails until it's recorded): games of
 * another hub protocol walk in hubs of their own on the relay, never each other's. */
#define PORT_HUB_PROTOCOL 1
#define PORT_HUB_WALKERS 16

enum { PORT_HUB_ROGUEPORT, PORT_HUB_GLITZVILLE, PORT_HUB_TROPHY_ROOM, PORT_HUB_PLACES };
enum { PORT_HUB_OFF, PORT_HUB_JOINING, PORT_HUB_IN, PORT_HUB_FAILED };

/* the place's name (English: portTrGame it) and whether a map is one of its streets */
const char* portHubPlaceName(int place);
int portHubPlaceOfMap(const char* map); /* the place a map belongs to, -1 none */

/* joins the place's hub (the first shard with room): 0 and why (English) when it can't now */
int portHubJoin(int place, const char** why);
void portHubLeave(void);
int portHubState(void);
int portHubPlace(void);    /* the hub joined (or joining), -1 none */
const char* portHubNote(void); /* why it failed or stopped (English), "" none */
int portHubWalkers(void);  /* walkers in this hub, this player too (0 when not in one) */
int portHubNearby(void);   /* of them, on this player's map now */
int portHubOnStreets(void); /* this player on the joined place's maps (else the others don't see them) */

/* emotes: a word in a balloon over this player's ghost in the others' games */
#define PORT_HUB_EMOTES 8
const char* portHubEmoteName(int emote); /* English */
/* set phrases (paper notes' phrases and words: port/include/port/notes.h), a short list for the page */
#define PORT_HUB_PHRASES 10
void portHubPhraseOf(int i, int* phrase, int* word);
/* sent (1), or 0 and why (English): not in a hub, or too soon after the last */
int portHubEmote(int emote, const char** why);
int portHubSay(int phrase, int word, const char** why);

/* src/system.c, each frame: the connection, this player's pose sent, the others' ghosts drawn */
void portHubFrame(void);

/* the hub's walkers for the balloons and name tags (hub_aurora.c): 1 and the i-th other walker drawn on this
 * map now (its place, its name as the game's font shows it, ASCII; its balloon's text and how many frames it
 * has left, 0 none: an emote's (English, portTrGame it) or a set phrase's phrase and word) */
typedef struct PortHubShown {
    float x, y, z;
    char name[32];
    int balloonFrames;
    int emote;          /* -1 none */
    int phrase, word;   /* -1 none */
} PortHubShown;
int portHubShownCount(void);
int portHubShownGet(int i, PortHubShown* out);
/* hub_aurora.c (headless: nothing), from portHubFrame: the tags and balloons drawn this frame */
void portHubBalloonsFrame(void);

#ifdef __cplusplus
}
#endif

#endif
