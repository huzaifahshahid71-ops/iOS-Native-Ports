#ifndef PORT_EU_TEXT_H
#define PORT_EU_TEXT_H

/* European text fixes (General > Language; port/src/common/eu_text_pc.c, port/settings/features/eu_text.cpp): on a
 * US game, Nintendo's own corrections from the European release's English text.
 *
 * The PAL English corrects a few US lines: Koopie Koo's post-game line (the US file holds her chapter 8 line under
 * its tag, and the US script never asks for it), the numbers in Goombella's Tattles of Rawk Hawk and the Red Spike
 * Top, Ice Candy's description, and text codes (a stray </system>, a missing <system>, an empty last page, line
 * breaks, a choice B could answer). None of that text is in Paper Cut: it is read on this device from the player's
 * own European disc (G8MP01, a plain .iso/.gcm image, known by its disc ID), only when they have it:
 *  - $TTYD_EU_DISC: its path ("" none: the tests' unlinked run), else
 *  - the first G8MP01 disc in the launcher's library (library.txt in the user folder: Your games' Add a game).
 * A line is swapped only while the game's text is still the stock US text (a translation's or a pack's is left), and
 * only for the European release's exact line (both known by a hash, never by the text). Without a disc, or with the
 * switch off, the US game is exactly as Nintendo shipped it. Logs "[eu-text] ..." once, when first asked. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_EU_TEXT_KEY "eu_text_fixes" /* the switch, on by default */

struct EventEntry;

/* msgSearch (US only): the European text for tag in place of text, when the switch is on, the player's European
 * disc has the line and text is the US release's stock text; else text as it is */
const char* portEuTextMsg(const char* tag, const char* text);

/* a European disc is there to read (the settings page greys the switch without one; looked for again every few
 * seconds) */
int portEuTextLinked(void);

/* An event command (CALL(portEvtEuText, LW(n))): LW(n) = 1 when the switch is on and the European disc's Koopie Koo
 * post-game line is there to show (rels/nok/src/nok_01.c's US script then asks for it, as the PAL script does) */
int portEvtEuText(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

#endif
