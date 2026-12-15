#ifndef PORT_LETTERS_H
#define PORT_LETTERS_H
/* Letters from friends (0.6.0; port/src/common/letters_pc.c, docs/ONLINE_RELAY.md "Letters from friends"):
 * set-phrase mail to the people this device played with online (friends by code, port/online_social.h).
 *
 * - A letter is a paper note's phrase and word (port/notes.h's numbers: every language has their text), never
 *   free text, so nothing needs moderating; the relay keeps the sender's letters address with it, not a name:
 *   the reader's game shows the friend's name as its own friends list has it.
 * - Each device makes its letters address (8 characters, as a room code's) and a key (32 hex digits) once, in
 *   <user>/letters_box.txt. Games in a room tell each other their addresses (statesync_modes_pc.inc's M_MAIL,
 *   through the host), and each friend remembered keeps theirs: only someone who played with you can write.
 * - The relay keeps a box's letters a week, in a Durable Object named by the address's hash (the Mail class); the
 *   first take claims the box with the key. Taken letters are kept here (<user>/letters.txt) until their week is
 *   over (from when they were sent), or the player throws one away.
 * - They are read at the Mailbox SP (the Start menu's Important Items: port/src/aurora/letters_aurora.c), written
 *   from the Multiplayer page's Friends (pause_online_aurora.c). The box is looked at a minute into play, every 15
 *   minutes after, and when the Mailbox SP is opened (at most once a minute); new ones are told by a notice. */
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

#define PORT_LETTERS_MAX 40 /* kept here at most (the oldest go) */
#define PORT_LETTERS_ADDRESS 8

/* this device's letters address ("" when none can be made: no user folder) */
const char* portLettersAddress(void);

/* statesync_modes_pc.inc: player p's letters address, as their game says it in a room (from: their player number) */
void portLettersHeard(int player, const char* address);
/* that player's address heard in this session (their number's), or NULL */
const char* portLettersOf(int player);

/* A letter to friend i (portFriendsGet's), phrase and word paper notes' numbers (a phrase without a word: 0).
 * 1: asked (its answer comes in portLettersSendAnswer), 0 and why (English). */
int portLettersSend(int friendIndex, int phrase, int word, const char** why);
/* the last send's answer (English: "Sent." or a refusal), NULL while it's on its way or none was asked */
const char* portLettersSendAnswer(void);
/* friend i's letters address is known (they can be written to) */
int portLettersCanWrite(int friendIndex);

/* the letters kept (past their week dropped), newest first */
int portLettersCount(void);
/* letter i: the friend's name (UTF-8; "" when the sender isn't in this device's friends any more), phrase, word,
 * when it was sent (unix seconds), unread; 0 past the last */
int portLettersGet(int i, char* from, size_t fromSize, int* phrase, int* word, long long* sent, int* unread);
int portLettersUnread(void);
void portLettersMarkRead(void);
void portLettersDelete(int i);
/* the box looked at now (the Mailbox SP opened: at most once a minute); its state for the page */
void portLettersCheck(void);
enum { PORT_LETTERS_IDLE, PORT_LETTERS_CHECKING, PORT_LETTERS_FAILED, PORT_LETTERS_NO_RELAY };
int portLettersState(void);

/* each game frame (portFriendsFrame's caller): the box looked at when due, answers taken, M_MAIL said */
void portLettersFrame(void);

/* The relay's web side, where the game has one (Aurora: port/settings/features/letters.cpp): a POST of body to
 * the relay's path ("/mail?to=..."), on a thread of its own, answered with portLettersAnswer(request, status, text)
 * from any thread (status 0: no answer). Without one, the tests' stand-in ($TTYD_SYNC_TEST_RELAY) is asked
 * (statesync_net_pc.c ssNetTestAsk), or nothing. */
typedef void (*PortLettersPost)(const char* path, const char* body, int request);
void portLettersSetPost(PortLettersPost post);
void portLettersAnswer(int request, int status, const char* text);

/* --- the Mailbox SP's page (Aurora: port/src/aurora/letters_aurora.c; src/window/win_item.c opens it) --- */
/* the Mailbox SP chosen: the box looked at (at most once a minute); 1 when there are letters to show first */
int portLettersAtMailbox(void);
/* the page left from its last row, "The game's mail": the game's own mail list next */
int portLettersPageToMail(void);
struct PortPausePage;
extern const struct PortPausePage gPortLettersPage;

#ifdef __cplusplus
}
#endif
#endif
