#ifndef PORT_WARDROBE_LOOKS_H
#define PORT_WARDROBE_LOOKS_H

/* The Wardrobe's saved looks (port/src/aurora/wardrobe_looks_aurora.c, docs/COSTUMES.md): whole looks
 * kept under a name and worn again in one press: every colour of the Wardrobe (the Play as pick's,
 * the partners', the status bar's and the menus', each part's own Custom colour too), the theme, the
 * costume, Paper Mario 64's look and who Play as picks. Kept for the device, not the save file, in the
 * user folder's wardrobe_looks.txt. Only how things look, except the Play as pick, which is changed
 * only where the settings page could change it (not online, in a replay or in Brothers mode): a look
 * worn there keeps the pick as it is and says so. */

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_LOOKS_MAX 8
#define PORT_LOOK_NAME 24

/* How many are kept; look i's name (as typed: ASCII), and whose look it is (the Play as pick it was
 * saved on, PORT_PLAY_AS_*). */
int portLooksCount(void);
const char* portLooksName(int i);
int portLooksPick(int i);
/* The look worn now saved as a new one (named "Look <n>"): its index, or -1 when all are kept. */
int portLooksSaveNew(void);
/* Look i becomes the look worn now (its name kept). */
void portLooksSaveOver(int i);
void portLooksRename(int i, const char* name);
void portLooksDelete(int i);
/* Look i worn: NULL when all of it was, else why part of it wasn't (English, a constant for
 * portTrGame): the pick kept, the costume not unlocked on this file. */
const char* portLooksWear(int i);
/* The look last worn or saved (its index), -1 none: the one the Wardrobe's row starts on. */
int portLooksLast(void);

#ifdef __cplusplus
}
#endif

#endif
