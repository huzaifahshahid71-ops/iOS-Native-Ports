#ifndef PORT_TEXT_FIXES_H
#define PORT_TEXT_FIXES_H

/* Text fixes (General > Language; port/src/common/text_fixes_pc.c, port/settings/features/text_fixes.cpp): slips in
 * the original game's English text that the remake corrected, each one checked against the game's own data, the
 * Japanese text and the European release's translations:
 *  - Goombella's Tattles of Rawk Hawk and the Red Spike Top (and their Tattle Log pages) give the wrong Attack and
 *    Defense (US only: the European English has them right);
 *  - the Dark Lakitu's and the Sky-Blue Spiny's say "pipes" for its Spiny Eggs (the Japanese word for the eggs read
 *    as "pipe"; the Lakitu's own Tattle says Spiny Eggs);
 *  - the Koopa Troopa's is the only common enemy's without its numbers (every other language has them);
 *  - Twilight Town's Freddy is called "Gloomer" once he's back to normal;
 *  - Pine T. Jr.'s e-mail has his dad looking after "Bubu" (Li'l Oinks) in Toad Town, and the Hide-and-Seek Koopa's
 *    hides at "Goomstar Temple" (the Crystal Palace, "the" included);
 *  - Koopie Koo has no post-game line on the US release (the file holds her chapter 8 line under its tag and the
 *    script never asks for it): rels/nok/src/nok_01.c asks for it, and it gets a short line of Paper Cut's own.
 * Each change is a small piece of a line, made only while the line still holds the original English piece (a
 * translation's, a pack's or the European disc's corrected text is left alone). Off: the text as it shipped.
 * Logs "[text-fix] TAG: fixed" (or "switched off") once per tag, when first shown. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_TEXT_FIXES_KEY "text_fixes" /* the switch, on by default */

struct EventEntry;

/* msgSearch: tag's text with its fix when the switch is on and text still holds the original English; else text */
const char* portTextFixesMsg(const char* tag, const char* text);

/* An event command (CALL(portEvtTextFixes, LW(n))): LW(n) = 1 when the switch is on */
int portEvtTextFixes(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

#endif
