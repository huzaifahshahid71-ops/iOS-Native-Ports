#ifndef PORT_REMAKE_ELF_H
#define PORT_REMAKE_ELF_H
/* The remake's data files at run time: zstd-compressed relocatable AArch64 ELFs read from the player's own remake
 * folder (port/remake_music.h's portRemakeFolderFile), never shipped. A table is a symbol; its pointers (names,
 * element lists, sub-records) are RELA relocations to strings or to other symbols. Shared by every reader of the
 * remake's tables (the remake bridge, the model/anim tables, the sound tables); lifted from music's
 * remake_reverb_data_pc.c (same rules for what a pointer slot names).
 * Little-endian host assumed for the data words (every platform the port builds for). */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RtElf RtElf;

typedef struct RtSym {
    const char* name;
    int sec;            /* its section (data via rtElfData) */
    uint64_t value;     /* its address in that section */
    uint64_t size;
} RtSym;

/* reads <remake folder>/<rel> ("data/model/data_model_npc.elf.zst"), decompressed; NULL when it can't (no file, no
 * Zstandard in this build, not an ELF) */
RtElf* rtElfLoad(const char* rel);
/* reads from this folder instead of the port's remake folder (tests, tools); NULL or "" goes back */
void rtRemakeSetRoot(const char* root);
/* the folder rtRemakeSetRoot set for this thread (or the shared one); "" when the linked folder is read */
const char* rtRemakeRootDir(void);
/* on: a thread that set no folder of its own reads the remake models' folder ($TTYD_REMAKE_ROOT, else the linked
 * one), whatever folder the game thread sets around
 * its own reads meanwhile (1 when held; 0 when the thread had a folder of its own and keeps it); off: lets go */
int rtRemakeHoldLinkedRoot(int on);
/* the same from bytes already in memory (decompressed); the bytes are copied */
RtElf* rtElfFromBytes(const void* data, size_t size);
void rtElfFree(RtElf* e);

/* a defined symbol by its whole name, or the first whose name ends with suffix ("::s_disposMobj"); NULL none */
const RtSym* rtElfSym(const RtElf* e, const char* name);
const RtSym* rtElfSymSuffix(const RtElf* e, const char* suffix);
int rtElfSymCount(const RtElf* e);
const RtSym* rtElfSymAt(const RtElf* e, int i);

/* n bytes at offset off inside the symbol; NULL outside it */
const uint8_t* rtElfData(const RtElf* e, const RtSym* s, uint64_t off, uint64_t n);
uint32_t rtElfU32(const RtElf* e, const RtSym* s, uint64_t off); /* 0 outside */
float rtElfF32(const RtElf* e, const RtSym* s, uint64_t off);
/* the u32 a "<x>_num" symbol holds (record counts); -1 none */
long rtElfNum(const RtElf* e, const char* numSuffix);

/* the pointer slot at offset off inside the symbol: the string it points to (NULL: not a string, or no pointer),
 * or the symbol it points into (NULL none) and the offset inside it (*into, may be NULL) */
const char* rtElfStr(const RtElf* e, const RtSym* s, uint64_t off);
const RtSym* rtElfPtr(const RtElf* e, const RtSym* s, uint64_t off, uint64_t* into);

/* a key for a cache of what was read from these remake files: their sizes (works for content:// folders too).
 * Files that are missing count as -1. out gets "<sum>-<hash>" */
void rtRemakeFilesKey(const char* const* rels, int n, char* out, size_t size);
/* 1 when <remake folder>/<rel> can be opened */
int rtRemakeFileExists(const char* rel);
/* Which remake the player's files are. The US release, 1.0.0 (title 0100ECD018EBE000 v0) or 1.0.1 (the v65536
 * update merged in: base and update dumped as one folder), recognised by the sizes of a few of its files (the same
 * in both releases, plus two text files the update changed). RT_REMAKE_NONE: no remake game files in the folder
 * (none linked, or loose music only); RT_REMAKE_UNSUPPORTED: one of them there with another release's size (one
 * missing, as in a trimmed copy on a phone, is only missing: the rest is read). While
 * unsupported, rtElfLoad and rtRemakeReadFile read nothing, so every reader built on them stays off; readers of their
 * own files (textures, models, music, movies) must check this too and show rtRemakeVersionMessage() instead of
 * loading. Rechecked when the remake folder changes; logs "[remake] unsupported remake version: ..." once. */
enum { RT_REMAKE_UNSUPPORTED = -1, RT_REMAKE_NONE = 0, RT_REMAKE_SUPPORTED = 1 };
int rtRemakeVersion(void);
/* which supported release: 100 (1.0.0), 101 (1.0.1); 0 none or not supported. A trimmed copy without the text
 * files reads as 100 (the readers read both releases the same) */
int rtRemakeRelease(void);
/* 1 when the folder's sound (sound/: music, sound archive, sound tables) may be read: the release is supported, or
 * it isn't but its sound files are the known release's sizes (another update that changed only text or scripts:
 * the music and sounds still play, everything else stays unread). The music, sound effect and sound table readers
 * check this, not rtRemakeVersion */
int rtRemakeSoundReadable(void);
/* 1 when the folder holds the 1.0.1 update's own files alone (its changed text, none of the base game's files): an
 * update dumped on its own, with no music, models or maps in it */
int rtRemakeUpdateOnly(void);
/* "This remake version isn't supported yet (needs 1.0.0 or 1.0.1, US)" */
const char* rtRemakeVersionMessage(void);

/* what the remake's readers are doing, for the flight record (port/flight.h): a run the system ends (a phone's memory
 * limit gives no crash report) then says what was being made. rtMark formats a line and hands it to the hook the game
 * set (mem_guard.cpp: the flight record, with the memory in use); no hook (tools, tests): nothing */
void rtSetMarkHook(void (*hook)(const char* line));
void rtMark(const char* format, ...);

/* the whole of <remake folder>/<rel> (decompressed when it is Zstandard), malloc'd (free it), NULL none */
void* rtRemakeReadFile(const char* rel, size_t* size);

/* a table that is not laid out as the reader knows it (another remake release): logs once per file and table
 * "[remake] unsupported remake version: <rel> <table>: <why>" and counts it. Readers then skip the table */
void rtRemakeUnsupported(const char* rel, const char* table, const char* why);
int rtRemakeUnsupportedCount(void);
/* 1 when table `s` holds whole records of `stride` bytes (and, when count >= 0, at least that many fit); else
 * logs rtRemakeUnsupported and returns 0 */
int rtElfCheckTable(const char* rel, const RtSym* s, uint64_t stride, long count);

#ifdef __cplusplus
}
#endif
#endif
