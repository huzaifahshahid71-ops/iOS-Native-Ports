#ifndef PORT_RECORD_FILE_H
#define PORT_RECORD_FILE_H

/* A save file's own record beside the memory card (<user>/<kind>/<game id>/file<N>.txt: stats_pc.c,
 * sticker_pc.c, pm64_food_pc.c, area_maps_pc.c; achievements_pc.c keeps its own the same way), kept so
 * nothing in it is ever lost (a player's report, 0.6.0 EU Android: records reset every so often):
 *  - written whole (port/file_write.h), then the same again as "<record>.prev", its backup;
 *  - read from the backup when the record is gone, empty, cut short (a line without its end) or has no
 *    "name=" line, the damaged one kept aside as "<record>.damaged";
 *  - a record under another player name is kept as the file's (the caller reads it whatever its name);
 *  - a new game begun in the slot, which starts a record of its own, sets the old one aside as
 *    "<record>.old" (never written over by a smaller one).
 * The lines go to stdout as "[record] ...", what (e.g. "stats") naming the kind. */

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the record (or its backup) to read, NULL none; a damaged one is set aside and its backup read. *otherName
   (when given): the name in it, if not name ("" when it is, or none) */
FILE* portRecordOpen(const char* path, const char* name, const char* what, char* otherName, size_t otherCap);

/* portFileWriteClose (quick: portFileWriteCloseQuick) and then the backup: 1 written */
int portRecordWriteClose(FILE* f, const char* path, int quick);

/* a new game in the slot: the record (and its backup) set aside as "<record>.old" */
void portRecordSetAside(const char* path, const char* what);

/* the record's backup's path, "<record>.prev" */
void portRecordBackupPath(const char* path, char* out, size_t cap);

#ifdef __cplusplus
}
#endif

#endif
