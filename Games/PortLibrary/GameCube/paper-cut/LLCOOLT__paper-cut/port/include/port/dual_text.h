#ifndef PORT_DUAL_TEXT_H
#define PORT_DUAL_TEXT_H

/* Two languages at once ("second_text", Language; port/settings/features/dual_text.cpp): the game's text in
 * its own language, and under each message window the same words in a second language, read from another
 * release's disc in the launcher's library (English from the US or European disc, Japanese from the Japanese
 * one, German, French, Spanish or Italian from the European one; or this disc's own other languages). Only
 * read from the player's own discs, at start; nothing is written or kept. The second text is drawn over the
 * picture with the page's font (the system's Japanese font for Japanese), a page at a time as the window
 * turns its pages. A message the game builds itself (a number, a name put in) has no second text. */

#ifdef __cplusplus
extern "C" {
#endif

/* disc_aurora.c, once this build's disc (at path) is open, after the text language's: the second language's
 * messages read from the library's disc (this one opened again after). 0 if path couldn't be opened again. */
int portDualTextLoad(const char* path);

/* message_text.cpp, from msgdrv.c's hooks (port/include/port/speech.h): a window's text (the game's own, as
 * shown), text added to it, the page it shows, its closing. */
void portDualTextMessage(const void* window, const char* text);
void portDualTextAppend(const void* window, const char* text);
void portDualTextPage(const void* window, int page);
void portDualTextClosed(const void* window);

/* port/src/common/dual_text_pc.c: a message window's place (the game's 2D units, y up from the middle): 1 with
 * its top and bottom while it is open and shown */
int portDualTextWindowSpan(const void* window, float* top, float* bottom);

/* why a choice of the second language can't be picked here (English, for portTr), or NULL: Japanese off the
 * Japanese release (the text is drawn in the game's font). For portSettingChoiceOff (port/settings/tr.cpp). */
const char* portDualTextChoiceOff(const int* value, int pick);

#ifdef __cplusplus
}
#endif

#endif
