#ifndef PORT_SPM_LINES_H
#define PORT_SPM_LINES_H

/* The Pixls' own words from the linked Super Paper Mario disc (port/include/port/spm.h), in the game's language
 * when the disc has it (a US disc: English; a European one: English, German, French, Spanish, Italian; a Japanese
 * one: Japanese), else the first language it has. Read at run time from its msg/<language>/*.txt (key\0value\0):
 * only the keys are in Paper Cut (port/src/common/spm_lines_pc.c), never the text.
 *
 * which: pixl.h's PIXL_* (1 Tippi .. 13 Tiptron). Kinds of line:
 *   NAME     its name (in_fairy_<kind>)
 *   HELP     the Pixl menu's how-to (msg_fairy_<kind>)
 *   ABOUT    Tippi introducing it (anna_fairy_<kind>; Tippi's own: none, Tiptron's: none)
 *   SPEECH   its own lines in the story, in order (the <fairy2> windows of the scene it joins in: Thoreau 7, Boomer 14,
 *            Slim 8, Barry 21, Thudley 12, Carrie 8, Fleep 7, Cudge 9, Dottie 10, Dashell 6, Piccolo 5; Tippi and
 *            Tiptron: none, see portSpmTippiTattle)
 *
 * Modes: RAW is the disc's text as is (its encoding, the game's own message tags: <k> <p> <wait n> <shake>
 * <dynamic n> <wave> <scale f> and SPM's own <fairy> <fairy2> <system> <keyyon> <dkey> <icon ...> <select ...>).
 * GAME drops SPM's own window tags (fairy, fairy2, system, keyyon, dkey, select, icon) and keeps the rest: what TTYD's
 * message window shows the same way (the same encoding per region). PLAIN drops every tag, a page break <p> as a
 * blank line, for logs and menus. */

#ifdef __cplusplus
extern "C" {
#endif

enum { PORT_SPM_LINE_NAME, PORT_SPM_LINE_HELP, PORT_SPM_LINE_ABOUT, PORT_SPM_LINE_SPEECH };
enum { PORT_SPM_TEXT_RAW, PORT_SPM_TEXT_GAME, PORT_SPM_TEXT_PLAIN };

/* How many lines of kind which has (NAME/HELP/ABOUT: 0 or 1; SPEECH: its count). 0 unlinked. */
int portSpmPixlLineCount(int which, int kind, int language);
/* Line i of kind into out (mode above); its key into keyOut if given (e.g. "stg2_1_021"); 1, or 0 none. Main thread. */
int portSpmPixlLine(int which, int kind, int i, int language, int mode, char* out, unsigned outSize, const char** keyOut);
/* A random one of its SPEECH lines (another each call; never the last one twice): 1, or 0 none */
int portSpmPixlQuip(int which, int language, int mode, char* out, unsigned outSize);
/* Tippi's own Tattle of an enemy by its name as the game shows it ("Goomba"; the same language): SPM's enemy whose
 * name (ename_NNN) matches, its anna_ehelp_NNN. 1, or 0 when SPM has no enemy of that name. */
int portSpmTippiTattle(const char* enemyName, int language, int mode, char* out, unsigned outSize);
/* Any key of the disc's msg files (global, machi, stg1..stg8), in mode: 1, or 0 none */
int portSpmMsg(const char* key, int language, int mode, char* out, unsigned outSize);
/* Forgets what was read (the link changed) */
void portSpmLinesReset(void);

#ifdef __cplusplus
}
#endif

#endif
