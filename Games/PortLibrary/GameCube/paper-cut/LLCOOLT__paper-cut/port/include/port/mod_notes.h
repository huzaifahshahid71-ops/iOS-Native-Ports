#ifndef PORT_MOD_NOTES_H
#define PORT_MOD_NOTES_H
/* Mod notes on save files (port/settings/features/mod_notes.cpp; Experimental: lab "mod_notes"; the setting
 * mod_notes, Saves > Saving > Mod notes, on by default): each save keeps which mods were on when it was made (their
 * ids, versions and names, by the save file's own id, in <user>/mod_notes.txt). A file played with a mod that
 * changes the game (not a texture or language pack) which is now missing, off, or another version shows a chip
 * on its card in the file select ("Mods missing", "Mods changed"), before it is loaded, and loading it says which.
 * Logs "[modnotes] ...". */

#ifdef __cplusplus
extern "C" {
#endif

/* A save of the file with this id (save_files.cpp's block for it): the mods on now noted for it. */
void portModNotesSaved(const char* fileId);
/* The file select's Copy: the copy has the notes of the file it came from. */
void portModNotesCopied(const char* fromId, const char* toId);
/* The chip for a file's card (English, translated where drawn), or NULL: nothing missing or changed, no notes. */
const char* portModNotesChip(const char* fileId);
/* The file was loaded: what is missing or changed said once (a notice over the game). */
void portModNotesLoaded(const char* fileId);

/* save_files.cpp: the save file id of the card's file slot (0-3), "" none (an empty file, a save from before). */
const char* portSaveFilesSlotId(int slot);

#ifdef __cplusplus
}
#endif
#endif
