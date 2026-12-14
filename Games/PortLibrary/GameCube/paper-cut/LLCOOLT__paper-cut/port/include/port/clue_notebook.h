#ifndef PORT_CLUE_NOTEBOOK_H
#define PORT_CLUE_NOTEBOOK_H
/* The clue notebook (ballot 2, #7; "clue_notebook", Journal > Notes, on by default;
 * port/src/common/clue_notebook_pc.c): the Notes page (the Start menu's Journal, and Settings) keeps the story's
 * puzzle clues once Mario has read them: Merlon's omen, the Puni elder's word on the Crystal Star, the Excess
 * Express's threat and the passengers' statements, the X-Naut Fortress's code of the day and the Riddle Tower's
 * eight plates. Each is a hand-picked message of the disc's own text, shown in its own words (the clue's pages
 * of it, read from its room's message file at run time; nothing of the disc's is in Paper Cut). Read: evt_msg.c's
 * evt_msg_print and evt_msg_print_add mark it (a flag of the save's own, PORT_GSWF_CLUE_NOTEBOOK, so a file
 * keeps its clues on any device); only the ones read are listed. Plain C, every build. */

#ifdef __cplusplus
extern "C" {
#endif

/* the setting */
int portClueNotebookOn(void);
/* evt_msg.c: message tag shown in a window (a clue's: marked read) */
void portClueRead(const char* tag);
/* the clues: their count; clue i's group heading (English, a portTr key), whether it's read on this file, and
 * its text (the game's encoding, lines by '\n'; "" when its room's text isn't there) */
int portClueCount(void);
const char* portClueGroup(int i);
int portClueIsRead(int i);
void portClueText(int i, char* out, int size);

#ifdef __cplusplus
}
#endif

#endif
