/* Shared storage (port/include/port/shared_storage.h): the item storage of every save file of this release,
 * one box. A file is attached to it as it is first played after a load (or as the setting is turned on in
 * play): it joins (its own stored items go into the box, the rest put aside), or, already in, takes the box's
 * items as its storage. With the setting off, a file that had joined is given back what it put aside and
 * leaves; what it brought stays in the box for the files still in it (and for it, should it join again).
 *
 * All of it happens in memory and reaches the box's file only when the file attached saves (cardmgr.c's
 * cardWrite), as its own storage would: a file reloaded without saving finds the box as it was, so an item
 * stored or taken out and not saved is neither made twice nor lost. A load drops what wasn't saved.
 *
 * A file in the box is known by its save's id (cardsave_pc.h's portCardSlotId), not by its slot: a file deleted,
 * copied over or put back from elsewhere in that slot is another file. A save with no id yet (a new game, a
 * save from elsewhere, headless) is known by its slot ("slot<N>") until its first save gives it one. The box's
 * file:
 *
 *   box=<id>,<id>,...          the shared storage (up to 32)
 *   member=<key>               a save file in it (its save's id, or slot<N>)
 *   aside.<key>=<id>,<id>,...  that file's own items that didn't fit when it joined
 *
 * (A file from before these keys has "joined=<mask>" and "aside<N>=" by slot: read as the files in those
 * slots now.) The save's own storage is the box as it was when the file last saved: never read while it
 * shares. */
#include "port/shared_storage.h"
#include "port/cardsave_pc.h"
#include "port/labs.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "version.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOX_MAX MAX_STORED_ITEMS
#define ASIDE_MAX 64
#define MEMBERS_MAX 32
#define KEY_MAX 32

typedef struct Member {
    char key[KEY_MAX];
    int joined; /* in the box (0: only its aside items kept, from a time it left with more than fit) */
    s16 aside[ASIDE_MAX];
    int asideCount;
} Member;

static struct {
    int read;
    int dirty; /* changed since the box's file was written: written as the file attached saves */
    s16 box[BOX_MAX];
    int boxCount;
    Member members[MEMBERS_MAX];
    int memberCount;
} sBox;

static int sAttached = -1;   /* the slot attached (-1: none since the last load) */
static int sAttachedOn;      /* whether the setting was on as it was attached */
static int sSharing;         /* the file attached uses the box as its storage */
static char sKey[KEY_MAX];   /* the file attached's key in the box */
static int sNewGame;         /* the file loaded is a new game */
static s16 sSnap[BOX_MAX];   /* the storage as last put in the box */

static int* setting(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("shared_storage", 0, 0, 1);
    }
    return sOn;
}

static void boxPath(char* out, size_t size) {
#if VERSION == VERSION_JP
    const char* v = "jp";
#elif VERSION == VERSION_EU
    const char* v = "eu";
#else
    const char* v = "us";
#endif
    snprintf(out, size, "%s/shared_storage_%s.txt", portPracticeUserDir(), v);
}

/* the file in slot's key: its save's id, or slot<N> while it has none */
static void keyOf(int slot, char* out) {
    if (portCardSlotId(slot, out, KEY_MAX) == 0) {
        snprintf(out, KEY_MAX, "slot%d", (slot & 3) + 1);
    }
}

static Member* find(const char* key) {
    int i;
    for (i = 0; i < sBox.memberCount; i++) {
        if (strcmp(sBox.members[i].key, key) == 0) {
            return &sBox.members[i];
        }
    }
    return NULL;
}

/* (NULL: no room) */
static Member* add(const char* key) {
    Member* m;
    if (sBox.memberCount >= MEMBERS_MAX) {
        return NULL;
    }
    m = &sBox.members[sBox.memberCount++];
    memset(m, 0, sizeof(*m));
    snprintf(m->key, KEY_MAX, "%s", key);
    return m;
}

static void drop(Member* m) {
    const int i = (int)(m - sBox.members);
    memmove(m, m + 1, (size_t)(sBox.memberCount - i - 1) * sizeof(Member));
    sBox.memberCount--;
}

static int readIds(const char* v, s16* out, int max) {
    int n = 0;
    while (*v != '\0' && *v != '\n' && *v != '\r' && n < max) {
        char* end;
        const long id = strtol(v, &end, 10);
        if (end == v) {
            v++;
            continue;
        }
        v = end;
        if (id > 0 && id < 0x200) {
            out[n++] = (s16)id;
        }
        v += *v == ',';
    }
    return n;
}

static void boxRead(void) {
    char path[512], line[1024], key[KEY_MAX];
    s16 oldAside[4][ASIDE_MAX];
    int oldCount[4] = {0, 0, 0, 0};
    unsigned oldJoined = 0;
    FILE* f;
    int k;
    if (sBox.read) {
        return;
    }
    memset(&sBox, 0, sizeof(sBox));
    sBox.read = 1;
    boxPath(path, sizeof(path));
    f = portFopen(path, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        Member* m;
        if (strncmp(line, "box=", 4) == 0) {
            sBox.boxCount = readIds(line + 4, sBox.box, BOX_MAX);
        } else if (strncmp(line, "member=", 7) == 0 && sscanf(line + 7, "%31[0-9a-z]", key) == 1) {
            if ((m = find(key)) != NULL || (m = add(key)) != NULL) {
                m->joined = 1;
            }
        } else if (strncmp(line, "aside.", 6) == 0 && sscanf(line + 6, "%31[0-9a-z]", key) == 1 &&
                   line[6 + strlen(key)] == '=') {
            if ((m = find(key)) != NULL || (m = add(key)) != NULL) {
                m->asideCount = readIds(line + 7 + strlen(key), m->aside, ASIDE_MAX);
            }
        } else if (strncmp(line, "joined=", 7) == 0) {
            oldJoined = (unsigned)strtoul(line + 7, NULL, 10) & 0xF;
        } else if (strncmp(line, "aside", 5) == 0 && line[5] >= '1' && line[5] <= '4' && line[6] == '=') {
            k = line[5] - '1';
            oldCount[k] = readIds(line + 7, oldAside[k], ASIDE_MAX);
        }
    }
    fclose(f);
    for (k = 0; k < 4; k++) { /* (the slots' places from before the keys: the files in them now) */
        Member* m;
        if (!(oldJoined & (1u << k)) && oldCount[k] == 0) {
            continue;
        }
        keyOf(k, key);
        if ((m = find(key)) == NULL && (m = add(key)) == NULL) {
            continue;
        }
        m->joined |= (oldJoined >> k) & 1;
        memcpy(m->aside, oldAside[k], (size_t)oldCount[k] * sizeof(s16));
        m->asideCount = oldCount[k];
    }
}

static void writeIds(FILE* f, const char* key, const s16* ids, int n) {
    int i;
    fprintf(f, "%s=", key);
    for (i = 0; i < n; i++) {
        fprintf(f, "%s%d", i ? "," : "", ids[i]);
    }
    fprintf(f, "\n");
}

static void boxWrite(void) {
    char path[512], key[48];
    FILE* f;
    int i;
    boxPath(path, sizeof(path));
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return;
    }
    writeIds(f, "box", sBox.box, sBox.boxCount);
    for (i = 0; i < sBox.memberCount; i++) {
        if (sBox.members[i].joined) {
            fprintf(f, "member=%s\n", sBox.members[i].key);
        }
    }
    for (i = 0; i < sBox.memberCount; i++) {
        if (sBox.members[i].asideCount > 0) {
            snprintf(key, sizeof(key), "aside.%s", sBox.members[i].key);
            writeIds(f, key, sBox.members[i].aside, sBox.members[i].asideCount);
        }
    }
    portFileWriteClose(f, path);
}

/* the pouch's storage, packed (its count) */
static int stored(s16* out) {
    const PouchData* pouch = pouchGetPtr();
    int i, n = 0;
    for (i = 0; i < BOX_MAX; i++) {
        if (pouch->storedItems[i] > 0) {
            out[n++] = pouch->storedItems[i];
        }
    }
    return n;
}

static void putStored(const s16* ids, int n) {
    PouchData* pouch = pouchGetPtr();
    int i;
    for (i = 0; i < BOX_MAX; i++) {
        pouch->storedItems[i] = i < n ? ids[i] : 0;
    }
    memcpy(sSnap, pouch->storedItems, sizeof(sSnap));
}

/* the file in slot attached: joining or taking the box (sharing), or leaving it (not) */
static void attach(int slot, int on) {
    s16 own[BOX_MAX];
    const int n = stored(own);
    Member* m;
    boxRead();
    keyOf(slot, sKey);
    m = find(sKey);
    if (m != NULL && sNewGame) {
        /* a new game in a slot whose file had no id: that place was the earlier file's, gone with it */
        printf("[sharedstorage] file %d is a new game: the place of the slot's file before (%d items aside) dropped\n",
               slot + 1, m->asideCount);
        drop(m);
        m = NULL;
        sBox.dirty = 1;
    }
    sNewGame = 0;
    sAttached = slot;
    sAttachedOn = on;
    sSharing = 0;
    if (on) {
        if (m == NULL || !m->joined) {
            int i, in = 0, aside = 0;
            if (m == NULL && (m = add(sKey)) == NULL) {
                printf("[sharedstorage] file %d can't join: %d save files share already\n", slot + 1, MEMBERS_MAX);
                fflush(stdout);
                return; /* (its own storage, as with the setting off) */
            }
            for (i = 0; i < n; i++) {
                if (sBox.boxCount < BOX_MAX) {
                    sBox.box[sBox.boxCount++] = own[i];
                    in++;
                } else if (m->asideCount < ASIDE_MAX) {
                    m->aside[m->asideCount++] = own[i];
                    aside++;
                }
            }
            m->joined = 1;
            sBox.dirty = 1;
            printf("[sharedstorage] file %d joined: %d items in, %d put aside; %d shared (saved with the file)\n",
                   slot + 1, in, aside, sBox.boxCount);
        } else {
            printf("[sharedstorage] file %d takes the shared storage: %d items\n", slot + 1, sBox.boxCount);
        }
        putStored(sBox.box, sBox.boxCount);
        sSharing = 1;
    } else if (m != NULL && m->joined) {
        const int back = m->asideCount < BOX_MAX ? m->asideCount : BOX_MAX;
        putStored(m->aside, back);
        memmove(m->aside, m->aside + back, (size_t)(m->asideCount - back) * sizeof(s16));
        m->asideCount -= back;
        m->joined = 0;
        if (m->asideCount == 0) {
            drop(m);
        }
        sBox.dirty = 1;
        printf("[sharedstorage] file %d leaves the shared storage: %d of its own items back, %d stay shared "
               "(saved with the file)\n",
               slot + 1, back, sBox.boxCount);
    }
    fflush(stdout);
}

/* the storage changed (stored, taken out): the box is the storage as it is now */
static void follow(void) {
    const PouchData* pouch = pouchGetPtr();
    if (sSharing && pouch != NULL && memcmp(sSnap, pouch->storedItems, sizeof(sSnap)) != 0) {
        memcpy(sSnap, pouch->storedItems, sizeof(sSnap));
        sBox.boxCount = stored(sBox.box);
        sBox.dirty = 1;
        printf("[sharedstorage] %d items shared (saved with the file)\n", sBox.boxCount);
        fflush(stdout);
    }
}

/* what wasn't saved dropped: the box read again from its file, the next file played attached again */
static void forget(void) {
    sAttached = -1;
    sSharing = 0;
    sBox.read = 0;
    sBox.dirty = 0;
}

void portSharedStorageFileLoaded(void) {
    forget();
    sNewGame = gp != NULL && swStoryPeek() == 0;
}

void portSharedStorageFrame(void) {
    const s32 seq = seqGetSeq();
    char key[KEY_MAX];
    const Member* m;
    int on;
    if (gp == NULL || (seq != SEQ_GAME && seq != SEQ_BATTLE && seq != SEQ_MAP_CHANGE)) {
        forget(); /* (the title, the file select, a Game Over: nothing more of this file's is saved) */
        return;
    }
    if (seq != SEQ_GAME || pouchGetPtr() == NULL) {
        return;
    }
    if (portStateSyncOn() || portReplayActive()) {
        return; /* (online and replays: the save's own storage, as it was) */
    }
    on = *setting() != 0 && portLabOn("shared_storage");
    if (sAttached != gp->saveSlot || sAttachedOn != on) {
        boxRead();
        keyOf(gp->saveSlot, key);
        m = find(key);
        if (!on && (m == NULL || !m->joined)) {
            sAttached = gp->saveSlot; /* (not sharing, never shared: nothing to do) */
            sAttachedOn = 0;
            sSharing = 0;
            sNewGame = 0;
            snprintf(sKey, KEY_MAX, "%s", key);
            return;
        }
        attach(gp->saveSlot, on);
        return;
    }
    follow();
}

void portSharedStorageCardWrite(int slot) {
    char key[KEY_MAX];
    Member* m;
    if (!sBox.read || sAttached != slot || portStateSyncOn() || portReplayActive()) {
        return;
    }
    follow(); /* (a change this very frame) */
    keyOf(slot, key);
    if (strcmp(key, sKey) != 0) {
        /* a first save gave the file its id: its place in the box goes with it */
        if ((m = find(sKey)) != NULL && find(key) == NULL) {
            snprintf(m->key, KEY_MAX, "%s", key);
            sBox.dirty = 1;
        }
        snprintf(sKey, KEY_MAX, "%s", key);
    }
    if (sBox.dirty) {
        boxWrite();
        sBox.dirty = 0;
        printf("[sharedstorage] file %d saved: the shared storage written, %d items\n", slot + 1, sBox.boxCount);
        fflush(stdout);
    }
}
