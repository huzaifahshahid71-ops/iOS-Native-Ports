#ifndef PORT_CARDS_JOURNEY_H
#define PORT_CARDS_JOURNEY_H

/* Tattle cards: the card players across the journey (port/src/aurora/cards_journey_aurora.c). People already
 * standing in the story's rooms (Rogueport's harbour, Petalburg, the Great Tree, Glitzville, Twilight Town,
 * Keelhaul Key, the Excess Express, Poshley Heights, Fahr Outpost, the X-Naut Fortress, and after the story)
 * offer a duel as their talk's first choice once the story reaches them; each plays a deck of their area's
 * enemies with a signature card of their own, won the first time they are beaten (repeat wins: the duel's coins
 * and the Playbill's pay). The Journal's "Card players" book lists them all (met, not met, beaten), the record and
 * the collection. Everything follows the Tattle cards mode switch (setting mode_on_cards); never online or in a
 * replay. */

#ifdef __cplusplus
extern "C" {
#endif

struct WindowWork;

/* signature cards: card ids PORT_CARDS_JOURNEY + i (port/include/port/party.h's card ids: kinds, PM64 0x200) */
#define PORT_CARDS_JOURNEY 0x300
#define PORT_CARDS_JOURNEY_MAX 40

/* the feature on now (the Tattle cards switch; not online, not in a replay) */
int portCardsJourneyOn(void);
/* the signature cards: how many; for a card id, its index (-1: not one) */
int portCardsJourneyCards(void);
int portCardsJourneyIndex(int card);
/* a card's host kind (its model, picture and base numbers): a signature card's, a PM64 card's own id, else card */
int portCardsHost(int card);
/* a signature card's bonus on its host's numbers, its ability (0: the host's), its name (English) */
void portCardsJourneyBonus(int card, short* hp, short* atk, short* def);
unsigned portCardsJourneyTraits(int card);
const char* portCardsJourneyCardName(int card);
/* owned: its player beaten on this device */
int portCardsJourneyOwned(int card);

/* the duel: a card player's asked for or under way (its index, -1 none) */
int portCardsJourneyCurrent(void);
/* an NPC (NpcEntry*) whose talk is the card player's offer: its own talk script, which "Just talk" runs (NULL: its
 * talk is its own; tests' kicks by talk script, story_test_aurora.c) */
void* portCardsJourneyOwnTalk(const void* npc);
/* its deck (8 at most) for this duel's seed */
int portCardsJourneyDeal(int* out, unsigned long long seed);
/* its name (English, for portTr / portTrGame) */
const char* portCardsJourneyName(void);
/* cards_aurora.c's portCardsDuel: another duel asked for (the Westside's, the menu's): this one set aside */
void portCardsJourneyCancel(void);
/* cards_aurora.c: a duel against them finished (won by the player or not) */
void portCardsJourneyResult(int won);
/* each frame (cards_aurora.c's portCardsFrame): the talks offered, the X-Naut placed, the after-duel line */
void portCardsJourneyFrame(void);
/* cards_aurora.c: the Westside card players ask first: "Want a card duel?" (pc_cards_ask) and Yes / No
 * (pc_cards_rows), in the game's talk window */
void portCardsJourneyAskTexts(void);

/* the Journal's "Card players" book (win_log.c: menu id 12, state 25) */
int portCardsJournalEntry(void);
void portCardsJournalOpen(struct WindowWork* wp);
int portCardsJournalMain(struct WindowWork* wp);
void portCardsJournalDisp(struct WindowWork* wp, float x, float y);
/* its button (port/src/aurora/pause_settings_aurora.c, as the Quests') */
void portCardsJournalButton(struct WindowWork* wp, float x, float y, int selected);
/* msgdrv.c: the "pc_menu_cardplayers..." help tags */
const char* portCardsJournalMsg(const char* tag);
/* tests: a page's middle while the book is drawn (side 0 left, 1 right), in the game's units */
int portCardsJournalPageAt(int side, float* gx, float* gy);

#ifdef __cplusplus
}
#endif

#endif
