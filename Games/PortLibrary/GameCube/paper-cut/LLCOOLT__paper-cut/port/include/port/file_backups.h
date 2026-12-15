#ifndef PORT_FILE_BACKUPS_H
#define PORT_FILE_BACKUPS_H

/* Rolling save backups, restored from the game's file select (port/src/aurora/file_backups_aurora.c), Aurora.
 * The Saves tab keeps dated copies of the memory card file each time the game saves (port/settings/features/
 * saves.cpp, "Backups kept": the last N). On the file select, Y on a file (or a click or tap on the
 * "{Y} Backups" hint) opens a window over the files: that file's saves in the backups, newest first, each once
 * (its date, chapter and level). A twice puts the one chosen back into that file: the card as it is now is
 * backed up first, and only that file changes (the others stay as they are). B closes it. */

#ifdef __cplusplus
extern "C" {
#endif

/* seq_load.c's file select, each frame of its cursor state: the window's input (and the hint); nonzero while
 * it has the frame (the file select takes nothing else). slot: the file the cursor is on (0-3; else none). */
int portFileBackupsOffer(unsigned trg, unsigned dir, int slot);
/* the window is up (the file select's mouse and hand are its) */
int portFileBackupsUp(void);
/* tests (flows_pc.c's "hint:backups"): the "{Y} Backups" hint's middle in the game's units while it shows */
int portFileBackupsHintAt(float* gx, float* gy);

/* port/settings/features/saves.cpp: the backups (names, newest first), a name's date, a file's save in one
 * (PORT_CARD_SLOT_SIZE bytes), and the card backed up now */
int portSavesBackupNames(char (*out)[96], int max);
void portSavesBackupDate(const char* name, char* out, int size);
int portSavesBackupSlot(const char* name, int slot, unsigned char* image);
int portSavesBackUpNow(void);

#ifdef __cplusplus
}
#endif

#endif
