#ifndef PORT_ONLINE_SOCIAL_H
#define PORT_ONLINE_SOCIAL_H
/* Online play's people and words (0.6.0; port/src/common/online_social_pc.c):
 *
 * - Friends by code: the people this device has played with in a room (their name and the room's code, the
 *   key that opens it), remembered here only: no account, nothing sent anywhere. Each is offered again on the
 *   Start menu's Multiplayer page (Friends...): the room hosted again under the same code (when this player
 *   hosted it) or joined (theirs), its invite link copied to send them.
 * - Streamer mode (a setting, off by default): room codes and other players' names never on screen (codes as
 *   dots, names as "Player N"); invites by the copy buttons, which still copy the real code or link.
 * - Cross-version play inside a minor line: two games play together when their protocol (PORT_SYNC_PROTOCOL)
 *   is the same, whatever their builds (0.6.0 with a later release while the wire hasn't changed). The table here says
 *   which release first spoke each protocol, so a refusal names the lowest version that plays with the other
 *   game ("Paper Cut 0.6.0 or newer"); tools/port/sync_protocol.py fails when the protocol has no row.
 * - Online notes in every language: the relay's and the connection's notes are English with a value or two
 *   in some ("Different disc release (yours US, your friend's JP)"); portOnlineNoteTr finds the note's
 *   pattern among the known ones and gives it translated, the values put back. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- friends by code --- */
#define PORT_FRIENDS_MAX 32
int portFriendsCount(void);
/* friend i (most recent first): their name (UTF-8), the room's code (8 characters, no dash), whether this
 * player hosted that room; 0 past the last */
int portFriendsGet(int i, char* name, size_t nameSize, char* code, size_t codeSize, int* hosted);
void portFriendsForget(int i);
/* the room again: hosted under its code (this player hosted it) or joined. 0 and why (English) */
int portFriendsPlayAgain(int i, const char** why);
/* friend i's room's invite link (papercut://join/K7P2-QX9M): 0 past the last */
int portFriendsInviteLink(int i, char* out, size_t size);
/* friend i's letters address (port/letters.h): 0 when their game never said it */
int portFriendsMail(int i, char* out, size_t size);
/* the friend whose letters address that is: 1 and their name (the most recent such), 0 none */
int portFriendsNameOfMail(const char* mail, char* name, size_t size);
/* each frame (from portHubFrame): the room's players remembered while linked */
void portFriendsFrame(void);

/* --- streamer mode --- */
int portStreamerMode(void);
void portStreamerSetMode(int on);
/* a room code as it may be shown: itself, or dots in its shape (streamer mode) */
void portStreamerCode(const char* code, char* out, size_t size);

/* --- cross-version play --- */
/* the first release (its version, "0.5.1") that plays protocol proto; NULL when this build doesn't know it */
const char* portSyncLowestVersion(unsigned proto);
/* a version packed in a u32 (major << 16 | minor << 8 | patch: the hello's spare word) and back ("" for 0) */
unsigned portSyncPackVersion(const char* version);
void portSyncUnpackVersion(unsigned packed, char* out, size_t size);
/* statesync_net_pc.c: refused for another protocol, the lowest version that plays with the newer of the two
 * games (1), and whether this game is the one to update; 0 otherwise (or the other game, before 0.6.0, didn't
 * say). Shown under the refusal (pause_online_aurora.c) */
int portStateSyncRefusedLowest(char* out, size_t size, int* mineOlder);
/* statesync_pc.c: a room hosted again under a code this game hosted before (friends by code) */
int portStateSyncHostCode(const char* code);

/* --- online notes, translated --- */
/* the note in this player's language (the game's encoding when game, for its font), its values kept */
const char* portOnlineNoteTr(const char* note, int game);

#ifdef __cplusplus
}
#endif

#endif
