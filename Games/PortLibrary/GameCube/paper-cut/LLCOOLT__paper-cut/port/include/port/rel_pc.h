#ifndef PORT_REL_PC_H
#define PORT_REL_PC_H

#include <dolphin/types.h>
#include <stddef.h>
#include <stdint.h>

/* RELs linked into the executable (TTYD_RELS_STATIC): one row per area, from
 * the generated rel_static_table.c. Each REL's data and bss lie between the
 * markers (grouped sections), so linking restores a fresh copy of them. */
typedef struct PortRelStatic {
    const char* name;
    void (*prolog)(void);
    void (*epilog)(void);
    char* dataStart;
    char* dataEnd;
    char* bssStart;
    char* bssEnd;
} PortRelStatic;
extern const PortRelStatic portRelStaticTable[];
extern const int portRelStaticCount;

/* Module mode: locate the rel/ directory next to the executable. Static mode:
 * snapshot every REL's initial data. Call once at startup. */
void portRelInit(const char* exePath);
/* Stand-in for reading <area>.rel, OSLink and calling _prolog. */
BOOL portRelLink(const char* areaName);
/* Stand-in for calling _epilog and OSUnlink. */
void portRelUnlink(void);
/* The linked REL's _epilog now, still linked (its code and data stay until the
 * next map change unlinks it, which then doesn't run it again): a save loaded
 * in the field (portContinueGame) puts another game in gp, and the area's
 * _epilog must run in the game it belongs to, not write into that one. */
void portRelEpilogNow(void);
/* Where a REL's data at address (size bytes, all in one REL's data) is in that REL's fresh copy, which each link
 * starts from (static mode); NULL for anything else, or before portRelInit. A mod's data patch on a REL writes
 * both (port/mods/mods.cpp). */
#ifdef __cplusplus
extern "C" {
#endif
void* portRelSnapshotAt(const void* address, size_t size);
#ifdef __cplusplus
}
#endif
/* Where address (size bytes, all in the linked REL's data) is in that data: its offset there + 1, and the data's
 * size in *dataSize (static mode); 0 for anything else, and always in module mode. portRelDataAt gives this game's
 * own address for such an offset, NULL unless the linked REL's data has that size (online co-op: a house door the
 * host's game shows, found the same in a guest's game of the same build, port/statesync.h) */
#ifdef __cplusplus
extern "C" {
#endif
uint32_t portRelDataOffset(const void* address, size_t size, uint32_t* dataSize);
void* portRelDataAt(uint32_t offset, size_t size, uint32_t dataSize);
#ifdef __cplusplus
}
#endif
/* The linked REL's name ("tou2"), NULL with none. */
const char* portRelCurrentName(void);

#endif
