/* Mode tags (Settings Plan 2, G3; port/settings/features/mode_tags.cpp): what a mode needs before it can be
 * played, as small tags on its row on the Modes hub's pages (the Start menu and the title's Modes) and on the full
 * settings page's Modes tab, and as sentences in the row's help: "2+ players", "after the story" (while this file
 * hasn't finished it), "your Paper Mario 64" (while none is linked), "new file" (it plays on a new file). */
#ifndef PORT_MODE_TAGS_H
#define PORT_MODE_TAGS_H

#ifdef __cplusplus
extern "C" {
#endif

/* mode's tags now (English mode name, as its Modes row's), written to out: the short words joined by " / "
 * (sentence 0) or the help's sentences joined by spaces (sentence 1), translated (game 1: the game's own text,
 * portTrGame; 0: portTr). Returns how many; 0 and an empty out for a row that is no mode or needs nothing. */
int portModeTags(const char* mode, char* out, int size, int sentence, int game);

#ifdef __cplusplus
}
#endif

#endif
