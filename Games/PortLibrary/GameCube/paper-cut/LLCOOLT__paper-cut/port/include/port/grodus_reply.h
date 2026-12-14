#ifndef PORT_GRODUS_REPLY_H
#define PORT_GRODUS_REPLY_H

/* Grodus's reply (General > Language; port/src/common/grodus_reply_pc.c, port/settings/features/grodus_reply.cpp): a
 * fix for the original game's own slip. In las_28 (chapter 8, before the Grodus fight) the choice
 * stg8_las_82_yesno is "Don't attack" first and "Attack" second in the Japanese text, and the script answers that
 * order: the first gets stg8_las_83 ("Stop your blubbering!"), the second stg8_las_84 ("You dare defy me?!").
 * The English text (US and the European release's English alike) put "Attack!" first and never swapped the replies;
 * the European release's German, French, Italian and Spanish text kept the Japanese order. With the switch on and
 * the choice's text the stock English one (known by its exact text, so a translation or a pack is left alone), the
 * script's two branches are swapped: each choice gets its own reply. No game text changes. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_GRODUS_REPLY_KEY "grodus_reply_fix" /* the switch, on by default */

struct EventEntry;

/* An event command (CALL(portEvtGrodusReply, LW(n))), right after the choice: LW(n) (0: the first option, 1: the
 * second) is flipped when the switch is on and the choice's text is the stock English one */
int portEvtGrodusReply(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

#endif
