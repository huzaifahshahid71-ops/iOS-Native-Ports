/* Side jobs' shared pieces (port/include/port/side_jobs.h; side_jobs_aurora.c): the game messages they set, the
 * notices, each job's frame. Aurora builds only. */
#ifndef PORT_SIDE_JOBS_INT_H
#define PORT_SIDE_JOBS_INT_H

#include "port/postgame_extra.h"

/* A speech (UTF-8 in the menu language's game-font form: sjTr) laid out in the game's pages, set as tag; end is
 * put after it ("<k>", "<o>" or "") */
void sjSay(const char* tag, const char* text, const char* end);
/* A choice: rows (English, each translated here), the last one B's */
void sjChoice(const char* tag, const char* const* rows, int n);
/* English (a lang file's) as the game's messages take it: the menu language, English online and in replays */
const char* sjTr(const char* english);
/* The game's own name of a place (menu_monosiri_<area>) as UTF-8, or NULL where the game has none */
const char* sjPlaceName(const char* area, char* out, int size);
/* A notice at the top of the picture for a few seconds (UTF-8, already translated) */
void sjNotice(const char* text);
/* swByteGet/Set of a 2-byte word */
int sjWord(int gsw);
void sjSetWord(int gsw, int value);
/* the calendar day (from 1970) and week (Monday to Sunday) */
int sjDay(void);
int sjWeek(void);

/* each job's part of the frame (side_jobs_aurora.c, Mario in the field) and texts */
void portParlorLeagueFrame(void);
void portPhotoJobsFrame(void);
extern const PortPgText kParlorTexts[];
extern const int kParlorTextCount;
extern const PortPgText kReadingTexts[];
extern const int kReadingTextCount;
extern const PortPgText kZessTexts[];
extern const int kZessTextCount;
extern const PortPgText kPhotoTexts[];
extern const int kPhotoTextCount;
/* ballot 2's adventure extras (port/include/port/b2_adventure.h): their texts */
extern const PortPgText kWantedTexts[];
extern const int kWantedTextCount;
extern const PortPgText kTreasureTexts[];
extern const int kTreasureTextCount;
extern const PortPgText kMushTexts[];
extern const int kMushTextCount;

#endif
