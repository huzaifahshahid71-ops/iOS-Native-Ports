#ifndef PORT_INN_CHATS_H
#define PORT_INN_CHATS_H

/* Partner chats at inns (the Lab "inn_chats"; port/src/common/inn_chats_pc.c).
 *
 * Now and then, while Mario sleeps at an inn (evt_kinopio.c's inns, the Glitz Pit's bed, the Excess Express's
 * berth), two partners he has talk about the chapter in the dark before morning: a few lines in the game's own
 * message window, each page under the speaker's face and name (the disc's names, Yoshi's the one he was given).
 * Paper Cut's own words, in every menu language; Mario's name follows Play as. Each chat plays once a file (kept
 * beside the save, never in it); one chance in two at a rest that has an unheard one.
 *
 * Never changes the game: no flag, no number of the game's random generator, nothing in the save. Local only: not
 * while an online room is linked (host or guest: the windows would hold one game's script and not the others'),
 * not while a replay records or plays (it would play differently).
 *
 * $TTYD_INN_CHAT (tests): "always" plays the first unheard chat that fits every time; a number plays that chat
 * whatever the chapter and partners; "never" none. Set, each rest logs "[inn-chat] ..." (what played, or why
 * none). */

#ifdef __cplusplus
extern "C" {
#endif

struct EventEntry;

/* An event command (CALL(portEvtInnChat, LW(n))): LW(n) = the message tag of the first line of the chat that
 * plays now, else 0. Each line is a message of its own (a window a speaker, as the game's scenes have it):
 * CALL(evt_msg_print, 0, LW(n), 0, 0), then CALL(portEvtInnChatNext, LW(n)) for the next line's tag, 0 after the
 * last (PORT_INN_CHAT_EVT below). */
int portEvtInnChat(struct EventEntry* event, int isFirstCall);
int portEvtInnChatNext(struct EventEntry* event, int isFirstCall);

/* the script lines a rest runs in the dark (LW(14) used) */
#define PORT_INN_CHAT_EVT                                                                                              \
    CALL(portEvtInnChat, LW(14))                                                                                       \
    LOOP(0)                                                                                                            \
        IF_INT_EQUAL(LW(14), 0)                                                                                        \
            BREAK_LOOP                                                                                                 \
        END_IF                                                                                                         \
        CALL(evt_msg_print, 0, LW(14), 0, 0)                                                                           \
        CALL(portEvtInnChatNext, LW(14))                                                                               \
    END_LOOP

/* msgSearch: the chat being shown ("pc_innchat"), or NULL */
const char* portInnChatMsg(const char* tag);

/* msgdrv (a window opening on msg): 1 when msg is the chat's line, whose pages then turn at once, without the
 * game's slide (a page sliding up took the speaker's face and name off before the words: who was talking?) */
int portInnChatShowing(const char* msg);

/* the chats, for tools and tests */
int portInnChatCount(void);

/* Paper Mario 64 partner reunions (the setting "pm64_reunions", on by default; Experimental "pm64_reunions"): with
 * the player's own Paper Mario 64 linked and its partners in play, a PM64 partner and the TTYD partner whose place he
 * takes (Goombario and Goombella, Kooper and Koops, Bombette and Bobbery, Bow and Vivian), both joined, talk at the
 * next inn Mario sleeps at, once a file, before any of the chapter's chats (which need their own switch; this one
 * doesn't). Each speaker under his own face: the party menu's icons, a PM64 partner's from the ROM. $TTYD_INN_CHAT
 * "r<n>" plays reunion n whoever has joined (the ROM still linked); "always" a waiting one every rest. */
int portInnReunionsOn(void);
int portInnReunionCount(void);

#ifdef __cplusplus
}
#endif

#endif
