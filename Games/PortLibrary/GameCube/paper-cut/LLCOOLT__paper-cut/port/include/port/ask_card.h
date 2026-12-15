#ifndef PORT_ASK_CARD_H
#define PORT_ASK_CARD_H
/* One question over the field, in the game's own window (port/src/aurora/ask_card_aurora.c): a title on the blue
 * tab, a few lines of text and up to four answers as keys along its foot. The field waits under it (system level
 * 1, as under "Previously on..."). The answers are chosen the same every way: left and right (the stick, the D-pad,
 * the keyboard's arrows) and A, a click or a tap on a key (a pointer over a key moves the choice to it); B (or
 * Start) is the card's back answer, when it has one.
 *
 * It opens at a quiet moment only: the field, no scene, message, menu or other card, Mario's controls his, held so
 * for a moment; it waits for one up to a while, then drops (done(-1)). Never online or in a replay. Its users:
 * Try changes and the first hour's check-in (port/settings/features/try_changes.cpp, checkin_aurora.c).
 *
 * Tests: $TTYD_ASK_TEST=<answer>@<frames> answers the next card that many frames after it opens; "[ask] ..." lines
 * in the log say what was shown and answered. */
#ifdef __cplusplus
extern "C" {
#endif

#define PORT_ASK_MAX_ANSWERS 4

typedef struct PortAskCard {
    const char* id;    /* for the log */
    const char* title; /* English (portTrGame'd as drawn) */
    const char* answers[PORT_ASK_MAX_ANSWERS]; /* English, left to right */
    int count;
    int back;          /* the answer B and Start give, or -1: none (the card waits for a choice) */
    int first;         /* the answer chosen as it opens */
    int waitFrames;    /* how long it may wait for a quiet moment (0: 5 minutes of game frames) */
    void (*done)(int answer); /* the answer's index; -1: dropped (no quiet moment came, back to the title) */
} PortAskCard;

/* Ask: card is copied, text (the game's encoding, from portUiGameFormat / portUiGameText) too. 0 when a card is
 * already up or waiting. */
int portAskCardOpen(const PortAskCard* card, const char* text);
/* a card is up (1) or waiting for its quiet moment (2), else 0 */
int portAskCardState(void);

/* system.c makeKey (the Aurora build), once a game frame: the card's wait, its pointer, its drawing; and its
 * users' own frames (Try changes, the check-in) */
void portAskCardFrame(void);
/* src/sdk/DEMOPad.c: the card up: its keys, nothing for the game */
struct PADStatus;
void portAskCardPad(struct PADStatus* pads);

/* the users' frames (called by portAskCardFrame) */
void portTryChangesFrame(void);
void portCheckinFrame(void);

#ifdef __cplusplus
}
#endif

#endif
