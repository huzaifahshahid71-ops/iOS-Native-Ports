/* The remake's own character for a room's NPC where the remake changed it (port/include/port/remake_npc_swap.h).
 *
 * The remake look picks a field character's remake model by the GameCube model file its pose draws
 * (remake_3d_chars*.inc), and the GameCube file comes from the tribe the room's GameCube setup (m/<room>/s) names.
 * The remake's own room tables (data/map/<room>/#h0c66a7c19822db89: +8 the NPC's name, +0x10 its tribe's JP name, 0x180-byte
 * rows) name another tribe for a few NPCs: nok_00's ノコノコB is a Toad (キノピオ) on the GameCube and a Koopa
 * (ノコノコ) in the remake, so the remake look drew a Toad where the remake has a Koopa. Every such NPC is drawn by the
 * remake tribe's GameCube model file instead (when the GameCube has a tribe of that name with a remake row), playing
 * that tribe's animation for the same slot, else the same name under that tribe's prefix (KNP_O_1 -> NOK_O_1; a name
 * its row lacks falls to its kind's stand-in). Only the drawing changes: the GameCube NPC, its tribe, size, sounds and
 * scripts stay as they are. A remake tribe the GameCube has no tribe of (NPCハンマーブロス, ゴールド・ホークNPC: a
 * remake variant of the same model) changes nothing.
 *
 * Nothing of the remake's is committed: its room tables are read from the player's files on the first draw in a room.
 * $TTYD_REMAKE_NPC_SWAP=0: off (the GameCube setup's tribe, as before). */
#include "port/remake_npc_swap.h"

#include "port/remake_3d.h"
#include "port/remake_elf.h"
#include "port/tr.h"
#include "../../settings/hd/remake_3d_api/npc_tribe_clips.h"

#include "data/npc_data.h"
#include "driver/animdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROW_SIZE 0x180
#define SWAPS_MAX 64

/* the current room's NPCs whose remake tribe is another GameCube tribe (setup name in Shift-JIS -> that tribe) */
typedef struct {
    char name[32];  /* Shift-JIS, as the GameCube's NPC names */
    char utf8[48];  /* (for the log) */
    const NpcTribeInfo* tribe;
    int said;
} Swap;
static Swap sSwaps[SWAPS_MAX];
static int sSwapCount;
static char sRoom[16]; /* the room they were read for ("" none yet) */

static int on(void) {
    static int v = -1;
    if (v < 0) {
        const char* e = getenv("TTYD_REMAKE_NPC_SWAP");
        v = e == NULL || e[0] != '0';
    }
    return v;
}

static const NpcTribeInfo* gcTribe(const char* sjis) {
    const NpcTribeInfo* t;
    for (t = npcTribe; t->nameJp != NULL; t++) {
        if (strcmp(t->nameJp, sjis) == 0) {
            return t;
        }
    }
    return NULL;
}

static void readRoom(const char* room) {
    char rel[64];
    RtElf* e;
    const RtSym* s;
    long n, i;
    snprintf(sRoom, sizeof(sRoom), "%s", room);
    sSwapCount = 0;
    snprintf(rel, sizeof(rel), "data/map/%s/data_Npc.elf.zst", room);
    {
        /* the remake models' folder (as remake_npc_tribe_pc.c): $TTYD_REMAKE_ROOT when set, else the linked one */
        const char* er = getenv("TTYD_REMAKE_ROOT");
        if (er != NULL && er[0] != '\0') {
            rtRemakeSetRoot(er);
        }
    }
    e = rtElfLoad(rel);
    rtRemakeSetRoot(NULL);
    if (e == NULL) {
        return; /* (no remake room of that name, or no remake files) */
    }
    s = rtElfSymSuffix(e, "s_disposNpcE");
    n = rtElfNum(e, "disposNpc_numE");
    if (s == NULL || s->size % ROW_SIZE != 0) {
        printf("[remakenpc] %s: no s_disposNpc table of 0x%x-byte rows\n", rel, ROW_SIZE);
        rtElfFree(e);
        return;
    }
    if (n < 0 || (uint64_t)n * ROW_SIZE > s->size) {
        n = (long)(s->size / ROW_SIZE);
    }
    for (i = 0; i < n && sSwapCount < SWAPS_MAX; i++) {
        const char* name = rtElfStr(e, s, (uint64_t)i * ROW_SIZE + 8);
        const char* tribe = rtElfStr(e, s, (uint64_t)i * ROW_SIZE + 0x10);
        char sjis[64];
        const NpcTribeInfo* t;
        Swap* w;
        if (name == NULL || tribe == NULL) {
            continue;
        }
        portTextSjis(tribe, sjis, sizeof(sjis));
        t = sjis[0] != '\0' ? gcTribe(sjis) : NULL;
        if (t == NULL || t->modelName == NULL) {
            continue;
        }
        w = &sSwaps[sSwapCount];
        portTextSjis(name, w->name, sizeof(w->name));
        if (w->name[0] == '\0') {
            continue;
        }
        snprintf(w->utf8, sizeof(w->utf8), "%s", name);
        w->tribe = t;
        w->said = 0;
        sSwapCount++;
    }
    rtElfFree(e);
}

static const NpcEntry* npcOfPose(int poseId) {
    NpcWork* wp = portNpcFieldWork();
    int i;
    if (wp == NULL || wp->entries == NULL) {
        return NULL;
    }
    for (i = 0; i < wp->total; i++) {
        const NpcEntry* npc = &wp->entries[i];
        if ((npc->flags & NPC_FLAG_USED) && npc->poseId == poseId) {
            return npc;
        }
    }
    return NULL;
}

/* the tribe's animation for each slot it names, in one order for both tribes */
static void slots(const NpcTribeInfo* t, const char* out[8]) {
    out[0] = t->initialAnim;
    out[1] = t->stopAnimation;
    out[2] = t->stayAnim;
    out[3] = t->talkAnim;
    out[4] = t->walkAnimation;
    out[5] = t->runAnimation;
    out[6] = t->damageAnimation;
    out[7] = t->confuseAnimation;
}

/* "KNP_" of "KNP_S_1" (its length, 0 none) */
static size_t prefixLen(const char* a) {
    const char* u = a != NULL ? strchr(a, '_') : NULL;
    return u != NULL && u != a ? (size_t)(u - a) + 1 : 0;
}

static const char* animFor(const NpcTribeInfo* from, const NpcTribeInfo* to, const char* anim) {
    static char ring[16][48];
    static int next;
    const char* a[8];
    const char* b[8];
    size_t pf, pt;
    int k;
    slots(from, a);
    slots(to, b);
    for (k = 0; k < 8; k++) {
        if (a[k] != NULL && b[k] != NULL && strcmp(a[k], anim) == 0) {
            return b[k];
        }
    }
    pf = prefixLen(from->stayAnim);
    pt = prefixLen(to->stayAnim);
    if (pf != 0 && pt != 0 && strncmp(anim, from->stayAnim, pf) == 0 && strlen(anim) - pf + pt < sizeof(ring[0])) {
        char* r = ring[next++ & 15];
        memcpy(r, to->stayAnim, pt);
        strcpy(r + pt, anim + pf);
        return r;
    }
    return anim;
}

int portRemakeNpcSwap(int poseId, const char** file, const char** anim) {
    const NpcEntry* npc;
    const AnimationPoseData* pd;
    int i;
    if (file == NULL || *file == NULL || anim == NULL || *anim == NULL || !on() || !portRemakeModelsOn() ||
        (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_MAP_CHANGE) || gp == NULL) {
        /* (the field only, its fade-in too: the room's NPCs draw from its first frames) */
        return 0;
    }
    if (strncmp(sRoom, gp->currentMapName, sizeof(sRoom)) != 0) {
        readRoom(gp->currentMapName);
    }
    if (sSwapCount == 0) {
        return 0;
    }
    npc = npcOfPose(poseId);
    pd = animPoseGetAnimBaseDataPtr(poseId);
    /* (an NPC still drawn by its tribe's own file: one a script gave another model or animation group stands) */
    if (npc == NULL || npc->tribe == NULL || npc->tribe->modelName == NULL || pd == NULL ||
        strcmp(pd->fileName, npc->tribe->modelName) != 0 || strcmp(*file, pd->fileName) != 0) {
        return 0;
    }
    for (i = 0; i < sSwapCount; i++) {
        Swap* w = &sSwaps[i];
        const char* a;
        if (strcmp(w->name, npc->description) != 0) {
            continue;
        }
        if (w->tribe == npc->tribe || strcmp(w->tribe->modelName, npc->tribe->modelName) == 0) {
            return 0; /* (the same model: nothing to change) */
        }
        a = animFor(npc->tribe, w->tribe, *anim);
        if (portRemake3dTribeModel(w->tribe->modelName, a) == NULL) {
            return 0; /* (no remake row for that model: the GameCube setup's stands) */
        }
        if (!w->said) {
            w->said = 1;
            printf("[remakenpc] %s %s: %s -> %s (the remake's tribe)\n", sRoom, w->utf8, *file, w->tribe->modelName);
        }
        *file = w->tribe->modelName;
        *anim = a;
        return 1;
    }
    return 0;
}
