#ifndef PORT_SHARED_STORAGE_H
#define PORT_SHARED_STORAGE_H

/* Shared storage ("shared_storage", Enhancements, off by default; port/src/common/shared_storage_pc.c): one
 * item storage for every save file of this release. While it is on, the storage a file finds at a shop
 * counter or a Save Block is the shared one, kept beside the saves (<user>/practice/shared_storage_<us|jp|eu>
 * .txt), and what one file stores another can take out.
 *
 *  - A file played with it on for the first time brings its own stored items in (as many as fit: 32; the rest
 *    are put aside for that file).
 *  - Turned off, a file that shared gets back what it had put aside, and its storage is its own again; the
 *    shared items wait in the shared storage until it is turned on again.
 *
 * The box follows the saves: what a file stores or takes out, its joining and its leaving, reach the box's file
 * only when that file saves (as its own storage would), so a file reloaded without saving finds the box as it
 * was. A file's place in the box is its save file's (the save's id, cardsave_pc.h's portCardSlotId), not its
 * slot's: a file deleted, copied over or put back from elsewhere in that slot is another file.
 *
 * Changes play: Console-accurate mode locks it, and it is off online and in replays. */

#ifdef __cplusplus
extern "C" {
#endif

/* Every game frame (gameplus_pc.c's portGameplusFrame). */
void portSharedStorageFrame(void);
/* practice_pc.c, a file loaded: the box as last saved (what wasn't saved is dropped), attached again. */
void portSharedStorageFileLoaded(void);
/* cardmgr.c's cardWrite, the file in slot saved (after its id is set): the box's file written with it. */
void portSharedStorageCardWrite(int slot);

#ifdef __cplusplus
}
#endif

#endif
