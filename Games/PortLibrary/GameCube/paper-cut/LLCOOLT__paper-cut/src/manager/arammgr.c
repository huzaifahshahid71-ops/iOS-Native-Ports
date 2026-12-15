// ARAM manager: allocates auxiliary RAM, copies data between main memory and ARAM with ARQ, and
// collects the space of freed entries.
#include "manager/arammgr.h"
#include "memory.h"
#include <dolphin/os.h>
#include "addr_word.h"
#include <string.h>
#include "pc_call.h"
#ifdef TARGET_PC
#include <stdio.h>
#endif

#define ARAM_OWNER 0x19751128

//.bss
static ARAMWork work;

//.sdata
static ARAMWork* wp = &work;

// local prototypes
static void aramCallbackGarbage(AddrWord request);
static void arqCallbackToAram(AddrWord request);
static void arqCallbackToMram(AddrWord request);

/**
 * Boot-time setup from mariost.c: starts AR/ARQ, claims a 0x3FC000-byte ARAM region and a table of 64 entries.
 * mapdrv parks map data, textures and archives there between areas.
 */
void aramMgrInit(void) {
    memset(wp, 0, sizeof(ARAMWork));
    if (!ARCheckInit()) {
        ARInit(wp->arStack, 8);
    }
    ARQInit();
    wp->size = 0x3FC000;
    wp->count = 64;
    wp->baseAddr = ARAlloc(wp->size);
    wp->nextAddr = wp->baseAddr;
    wp->entries = __memAlloc(HEAP_DEFAULT, wp->count * sizeof(ARAMEntry));
    memset(wp->entries, 0, wp->count * sizeof(ARAMEntry));
    wp->head = NULL;
    wp->tail = NULL;
}

/**
 * ARQ completion for the compaction copies: clears the busy flag the copy loop spins on
 * and invalidates the bounce buffer.
 */
static void aramCallbackGarbage(AddrWord request) {
    wp->busy = 0;
    DCInvalidateRange(wp->buffer, wp->bufferSize);
    ICInvalidateRange(wp->buffer, wp->bufferSize);
}

/**
 * Compacts ARAM when the bump allocator runs off the end:
 * waits for transfers in flight, unlinks entries already copied back to main RAM (flag 0x20),
 * then slides the live ones down through a 32 KB main-RAM bounce buffer.
 */
static void aramMgrGarbage(void) {
    ARAMEntry* head;
    ARAMEntry* entry;
    ARAMEntry* prev;
    ARAMEntry* first;
    u32 offset;
    u32 addr;
    ARAMEntry* curr;
    int i, n;

    head = wp->head;
    for (entry = head; entry != NULL; entry = entry->next) {
        if (entry->flags & ARAM_ENTRY_TO_ARAM) {
            while (!(entry->flags & ARAM_ENTRY_TO_ARAM_DONE)) { PORT_SPIN(); }
        }
        if (entry->flags & ARAM_ENTRY_TO_MRAM) {
            while (!(entry->flags & ARAM_ENTRY_TO_MRAM_DONE)) { PORT_SPIN(); }
        }
    }

    entry = head;
    prev = NULL;
    first = NULL;
    while (entry != NULL) {
        if (entry->flags & ARAM_ENTRY_SPENT) {
            entry->flags = 0;
            if (prev != NULL) {
                prev->next = entry->next;
            }
            entry = entry->next;
        } else {
            if (prev == NULL) {
                first = entry;
            }
            prev = entry;
            entry = entry->next;
        }
    }
    wp->head = first;
    wp->tail = prev;

    addr = wp->baseAddr;
    for (curr = wp->head; curr != NULL; curr = curr->next) {
        if (curr->aramAddr != addr) {
            wp->bufferSize = 0x8000;
            wp->buffer = __memAlloc(HEAP_DEFAULT, wp->bufferSize);
            n = (curr->size + (wp->bufferSize - 1)) / wp->bufferSize;
            for (i = 0, offset = 0; i < n; i++, offset += 0x8000) {
#ifdef TARGET_PC
                /* Fixed (#133): the original moves every piece as a whole 32 KB, the last one too, so it read up to
                   32 KB past the entry's end and wrote as much past its new place. The map manager's area ends
                   16 KB short of ARAM's end (sound.c's 12 MB below it): an entry whose last piece started in
                   ARAM's last 32 KB read past the host's ARAM buffer (a crash as a battle parked the field map,
                   bmapLoad), and a short move wrote over the next entry's start before it moved. Only the entry's
                   own bytes now (its size is rounded to 32, as ARQ wants). */
                const u32 len = curr->size - offset < wp->bufferSize ? curr->size - offset : wp->bufferSize;
#else
#define len wp->bufferSize /* (the original's code, unchanged) */
#endif
                wp->busy = 1;
                ARQPostRequest(&wp->request, ARAM_OWNER, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                               curr->aramAddr + offset, (AddrWord)wp->buffer, len, aramCallbackGarbage);
                while (wp->busy) { PORT_SPIN(); }
                wp->busy = 1;
                ARQPostRequest(&wp->request, ARAM_OWNER, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_LOW,
                               (AddrWord)wp->buffer, addr + offset, len, aramCallbackGarbage);
                while (wp->busy) { PORT_SPIN(); }
#ifndef TARGET_PC
#undef len
#endif
            }
            __memFree(HEAP_DEFAULT, wp->buffer);
            wp->buffer = NULL;
        }
        curr->aramAddr = addr;
        addr = curr->aramAddr + curr->size;
    }
    wp->nextAddr = addr;
}

/** ARQ completion for an upload: marks the matching entry's copy to ARAM as finished (ARAM_ENTRY_TO_ARAM_DONE). */
static void arqCallbackToAram(AddrWord request) {
    ARAMEntry* entry;

    for (entry = wp->head; entry != NULL; entry = entry->next) {
        if (request == (AddrWord)&entry->request)
            break;
    }
    entry->flags |= ARAM_ENTRY_TO_ARAM_DONE;
}

/**
 * Starts copying size bytes (rounded up to 32) from main RAM to the next free ARAM space
 * and returns the entry tracking it; compacts ARAM first if the region is full.
 * Does not check for a free entry slot.
 */
ARAMEntry* aramMgrToAramAsync(void* src, u32 size) {
    ARAMEntry* entry = NULL;
    ARAMEntry* curr;
    u32 addr;
    int i;

    for (i = 0, curr = wp->entries; i < wp->count; i++, curr++) {
        if (!(curr->flags & ARAM_ENTRY_IN_USE)) {
            entry = curr;
            break;
        }
    }
#ifdef TARGET_PC
    if (entry == NULL) {
        /* every slot taken: the spent ones are freed only by a compaction (the original wrote through NULL) */
        aramMgrGarbage();
        for (i = 0, curr = wp->entries; i < wp->count; i++, curr++) {
            if (!(curr->flags & ARAM_ENTRY_IN_USE)) {
                entry = curr;
                break;
            }
        }
        if (entry == NULL) {
            OSPanic(__FILE__, __LINE__, "aramMgrToAramAsync: all %d ARAM entries in use", wp->count);
        }
    }
#endif
    memset(entry, 0, sizeof(ARAMEntry));
    size = (size + 31) & ~31;
    addr = wp->nextAddr;
    wp->nextAddr += size;
    if (wp->nextAddr >= wp->baseAddr + wp->size) {
        aramMgrGarbage();
        addr = wp->nextAddr;
        wp->nextAddr += size;
#ifdef TARGET_PC
        if (wp->nextAddr > wp->baseAddr + wp->size) {
            /* still no room (the live entries and this one past the area): the copy stays inside ARAM
               (portARQPostRequest), said once */
            static int sSaid;
            if (!sSaid) {
                sSaid = 1;
                printf("[aram] map area full: 0x%x bytes at 0x%x, past its end 0x%x\n", (unsigned)size,
                       (unsigned)addr, (unsigned)(wp->baseAddr + wp->size));
                fflush(stdout);
            }
        }
#endif
    }
    DCStoreRange(src, size);
    ARQPostRequest(&entry->request, ARAM_OWNER, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_LOW,
                   (AddrWord)src, addr, size, arqCallbackToAram);
    entry->flags |= ARAM_ENTRY_IN_USE;
    entry->flags |= ARAM_ENTRY_TO_ARAM;
    entry->mramAddr = src;
    entry->size = size;
    entry->aramAddr = addr;
    entry->next = NULL;
    if (wp->head == NULL) {
        wp->head = entry;
        wp->tail = entry;
    } else {
        wp->tail->next = entry;
        wp->tail = entry;
    }
    return entry;
}

/** Copies a block to ARAM and spins until the transfer is done; mapdrv uses it to stash the previous map's data. */
ARAMEntry* aramMgrToAram(void* src, u32 size) {
    ARAMEntry* entry = aramMgrToAramAsync(src, size);
    while (!(entry->flags & ARAM_ENTRY_TO_ARAM_DONE)) { PORT_SPIN(); }
    return entry;
}

/**
 * ARQ completion for a download: marks the entry as back in main RAM and spent (ARAM_ENTRY_TO_MRAM_DONE and ARAM_ENTRY_SPENT,
 * so the next compaction frees it), then invalidates the caches over the destination.
 */
static void arqCallbackToMram(AddrWord request) {
    ARAMEntry* entry;

    for (entry = wp->head; entry != NULL; entry = entry->next) {
        if (request == (AddrWord)&entry->request)
            break;
    }
    entry->flags |= ARAM_ENTRY_TO_MRAM_DONE;
    entry->flags |= ARAM_ENTRY_SPENT;
    DCInvalidateRange(entry->dest, entry->size);
    ICInvalidateRange(entry->dest, entry->size);
}

/**
 * Copies an entry back from ARAM to dest, waiting for its upload to finish first and then for the copy itself.
 * Each entry is read back once; mapdrv restores a stashed map with it.
 */
void aramMgrToMram(ARAMEntry* entry, void* dest) {
    while (!(entry->flags & ARAM_ENTRY_TO_ARAM_DONE)) { PORT_SPIN(); }
    ARQPostRequest(&entry->request, ARAM_OWNER, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_LOW,
                   entry->aramAddr, (AddrWord)dest, entry->size, arqCallbackToMram);
    entry->flags |= ARAM_ENTRY_TO_MRAM;
    entry->dest = dest;
    while (!(entry->flags & ARAM_ENTRY_TO_MRAM_DONE)) { PORT_SPIN(); }
}
