#ifndef PORT_NX_SOUND_ARCHIVE_H
#define PORT_NX_SOUND_ARCHIVE_H

/* The Switch remake's sound archive (sound/sound.bfsar in the player's own extracted folder), read for its sound
 * effects (port/include/port/remake_sfx.h). Written from the public format notes only; nothing is decrypted,
 * copied or written anywhere: each wave is read from the player's files when asked, into memory.
 *
 * The chain from a sound's name to its samples:
 * - BFSAR ("FSAR"): STRG (the names), INFO (sounds, wave archives, groups, files) and FILE (files kept inside it).
 *   A sound's info: its file (a BFWSD for a wave sound, the remake's only kind besides streams), its volume and
 *   its index in that BFWSD. A file's info: its place in FILE, or (offset -1) the groups that hold it.
 * - A group kept outside ("userManagementFiles/<group name without its last _part>.bfgrp.bin"): a wrapper of
 *   several BFGRPs (a count, then each one's offset and size), each BFGRP's INFO listing the files it holds
 *   (the archive's file index, its place in the group's FILE block, its size).
 * - BFWSD ("FWSD"): its wave id table (each a wave archive's item id and a wave's index there) and its wave sound
 *   data (each: info with pan and pitch, tracks of note events, notes naming a wave id).
 * - BFWAR ("FWAR"): INFO (each wave's place in its FILE block and size); the wave a BFWAV (nx_audio.h).
 *
 * Pure C, no game state (tests can build it alone). */

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NxSar NxSar;

/* Opens a file of the remake's sound folder by its path in the RomFS ("sound/sound.bfsar",
 * "sound/userManagementFiles/GROUP_SE_Common.bfgrp.bin"); NULL if it isn't there. */
typedef FILE* (*NxSarOpenFn)(const char* rel, void* user);

/* The archive's names and info read (a few MB; FILE stays on disk). NULL with why when it isn't one this reads. */
NxSar* portNxSarOpen(NxSarOpenFn open, void* user, char* why, size_t whySize);
void portNxSarClose(NxSar* s);

enum { NX_SAR_WAVE = 1, NX_SAR_STREAM = 2, NX_SAR_SEQUENCE = 3 };

typedef struct NxSarSound {
    int kind;     /* NX_SAR_* */
    int volume;   /* 0..255, 127 the archive's unity */
    int pan;      /* 0..127, 64 centre (the wave sound's) */
    float pitch;  /* a rate factor, 1 as recorded */
} NxSarSound;

/* How many sounds; a sound's index by its name, -1 none; its name */
int portNxSarCount(const NxSar* s);
int portNxSarFind(const NxSar* s, const char* name);
const char* portNxSarName(const NxSar* s, int index);
/* The file a sound plays when the archive keeps it outside by name (a stream's, e.g. "stream/BGM_X_opus.opus"),
   NULL otherwise */
const char* portNxSarFilePath(const NxSar* s, int index);
/* The sound's info: 1 if it has some */
int portNxSarSound(const NxSar* s, int index, NxSarSound* out);
/* A stream sound's loop as the archive keeps it (its stream info's extension: the stream type with the loop flag,
 * the loop's first frame and its end, exclusive, in frames of the decoded stream): 1 it loops (start, end set),
 * 0 it plays once, -1 not a stream or no such info. The remake's Switch Opus files carry no loop of their own: their
 * loops are here. */
int portNxSarStreamLoop(const NxSar* s, int index, unsigned* start, unsigned* end);
/* A wave sound's BFWAV, read whole into memory (the caller frees it), its size in *size, and its info with the
 * wave sound's own pan and pitch in *info (may be NULL); NULL with why (a stream, a file that isn't in the folder,
 * a part cut short). */
unsigned char* portNxSarLoadWave(NxSar* s, int index, size_t* size, NxSarSound* info, char* why, size_t whySize);

/* Do the archive and its group files (sound/userManagementFiles) agree? Each group file the archive names is opened
 * once and every file it places is checked: inside the group file, one of the archive's in-group files, and a
 * wave sound file or wave archive where the group says it is (a dump that mixed files of two copies, or a group
 * file cut short or from elsewhere, fails here, where its waves would play as noise). *groups: the group files the
 * archive names; *missing: those not in the folder (a trimmed copy: their sounds stay the game's); *bad: placed
 * files that don't agree. 1 they agree (missing ones aside), 0 not, with why. */
int portNxSarCheck(NxSar* s, int* groups, int* missing, int* bad, char* why, size_t whySize);

#ifdef __cplusplus
}
#endif

#endif
