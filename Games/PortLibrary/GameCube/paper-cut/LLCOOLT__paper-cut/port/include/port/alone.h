/* Mario alone (port/src/common/alone_pc.c; a tester's suggestion, 0.7.0): the partner out can be sent to rest, so no
 * partner follows Mario in the field and he fights alone, as before Goombella joins. Choosing any partner again brings
 * them back.
 *
 * Where: the Start menu's Party tab (A on the partner who is out, its plate reading "Rest"; a click or a tap on the
 * plate or the partner), and the partner wheel ("Alone", the last of the Thousand-Year Door's ring: the stick, the
 * keys, the mouse or a finger, as any partner there).
 *
 * How: the partner goes away as a partner switch's goodbye (win_main.c 100-102, no hello after it), and Mario
 * remembers them as the game remembers a partner put away for a room (MarioWork.prevPartyMemberId[0]). The file
 * keeps it (GSW PORT_GSW_ALONE, b0): a save made alone loads alone. While alone:
 *   - the game's own "bring the previous partner back" on a room's entrance (evt_bero.c: evt_mario_set_prev_party*,
 *     and every map's that calls them) keeps Mario alone;
 *   - any partner coming out ends it: a pick (the menu, the wheel, the quick swap), or the story putting one out
 *     (evt_mario_set_party, evt_mario_hello_party and the like: partyEntryMain);
 *   - a scene that has the partner speak (evt_msg_print_party, _add) brings the last partner back first, at Mario's
 *     side, so their line is theirs (the game has no line for no partner past the prologue);
 *   - battles have no partner unit: no Change Partner (the game's own, with no partner out), as the prologue's;
 *   - a field ability needs its partner out: none while alone (the game's own check, slot empty).
 * Only Mario's, on his own: not while another player plays (on one computer or online, where player 2 is the
 * partner), nor in Brothers mode (Luigi is the partner); alone when that starts brings the last partner back. */
#ifndef PORT_ALONE_H
#define PORT_ALONE_H

#ifdef __cplusplus
extern "C" {
#endif

/* the partner wheel's id for Alone (the companion tap's partner value: below 32, past the Pixls' 18..30) */
#define PORT_ALONE_WHEEL_ID 31

/* Mario is alone now (the file's word) */
int portAloneOn(void);
/* Alone can be chosen now: Mario's game on its own, a partner here to rest (out, or put away for a room) */
int portAloneOffered(void);
/* the partner out as the menus count it (win_main.c, win_party.c: marioGetParty(), or the one put away for a
   background room): 0 while alone */
int portAloneCurrent(int current);
/* win_main.c, a partner switch (100-102): asked from the Party tab's A on the partner out (Ask), taken once by the
   switch (Take: 1 this switch is to go alone) */
void portAloneAsk(void);
int portAloneTake(void);
/* win_main.c: the switch went alone (the partner's goodbye done, or none was out: a background room's) */
void portAloneBegin(int last);
/* partyEntryMain (party.c): a partner came out in Mario's slot: alone ends */
void portAlonePartnerOut(int member);
/* evt_mario.c's evt_mario_set_prev_party*: 1 while alone for slot 0 (the previous partner stays away) */
int portAloneKeepAway(int slot);
/* evt_msg.c's evt_msg_print_party*: a partner line while alone: the last partner back first (instantly) */
void portAloneSceneNeedsPartner(const char* why);
/* seq_load.c continueGame: the save's partner (savePartyId[0]) to put out; 0 when the file is alone (the partner
   then only remembered, as prevPartyMemberId[0]) */
int portAloneLoadPartner(int saved);
/* gameplus_pc.c portQuickSwapPoll: alone where it can't be (another player, Brothers mode): the partner to bring
   back now (alone ends), else -1 */
int portAloneRecall(void);

#ifdef __cplusplus
}
#endif

#endif
