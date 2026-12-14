/* The remake's field NPC states over the GameCube tribe's slot animations (remake look, models on).
 *
 * The GameCube's npc_data tribes name one animation per slot (stand, stay, talk, walk, run, damage), and many name
 * their stand for the slots their model has no animation for: a Toad's damage is KNP_S_1, a Dull Bones' talk KRN_S_1,
 * a Swooper's walk BSA_S_1. The remake's tribe of the same JP name (its NPC table's s_npcDataE -> its model entry
 * in the NPC model table, read from the player's own files: remake_models.h) has a clip for each state (damage, talk,
 * walk). Where the remake's row for the NPC's GameCube model would draw another clip for the slot's animation than
 * the remake's state clip, the slot's animation is handed on as a remake-only name (animdrv.c, portAnimRemakeOnlyAdd): the GameCube model plays its own animation, the remake's model the state's clip.
 *
 * Nothing of the remake's is committed: the tribe -> model key pairs and the state clips are read at run time.
 * $TTYD_REMAKE_TRIBE_STATES=0: off (the slot's GameCube animation as before). Log "[remaketribe] <tribe file> <slot>
 * <gc anim> -> <clip>" once per pair. */
#include "port/remake_npc_tribe.h"

#include "port/anim_pc.h"
#include "port/remake_3d.h"
#include "port/remake_elf.h"
#include "port/remake_models.h"
#include "port/remake_names.h"
#include "port/tr.h"
#include "port/practice.h"
#include "../../settings/hd/remake_3d_api/npc_tribe_clips.h"

#include "driver/animdrv.h"
#include "driver/npcdrv.h"
#include "data/npc_data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the slots, as the remake's model table names its states' actions (UTF-8; keys compared, never drawn) */
/* font_chars: off */
static const char* const kSlotKey[PORT_TRIBE_SLOTS] = {
    "\xe5\x81\x9c\xe6\xad\xa2",             /* stop */
    "\xe9\x9d\x99\xe6\xad\xa2",             /* stay */
    "\xe4\xbc\x9a\xe8\xa9\xb1",             /* talk */
    "\xe6\xad\xa9\xe3\x81\x8d",             /* walk */
    "\xe8\xb5\xb0\xe3\x82\x8a",             /* run */
    "\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8", /* damage */
};
/* font_chars: on */
static const char* const kSlotName[PORT_TRIBE_SLOTS] = {"stop", "stay", "talk", "walk", "run", "damage"};

/* the remake's tribes: JP name (in Shift-JIS, as the GameCube's compiled ones) -> model entry */
typedef struct {
    char sjis[64];
    const RtModelEntry* entry;
} Tribe;
static Tribe* sTribes;
static int sTribeCount;
static int sState; /* 0 not read, 1 read, -1 off (no files) */

/* the answers, per GameCube tribe x slot (the name handed on: one string per pair, its pointer the key animdrv's
   remake-only names are kept by) */
typedef struct {
    const NpcTribeInfo* tribe;
    int slot;
    char* gcName; /* the slot's GameCube animation it was made for (a copy: the stand-in animdrv plays) */
    char* file;   /* the GameCube model file it was checked on */
    char* name;   /* the remake-only name (the clip), NULL: none (the GameCube name stands) */
} Answer;
#define ANSWERS_MAX 1024
static Answer sAnswers[ANSWERS_MAX * PORT_TRIBE_SLOTS];
static int sAnswerCount;

static int on(void) {
    static int v = -1;
    if (v < 0) {
        const char* e = getenv("TTYD_REMAKE_TRIBE_STATES");
        v = e == NULL || e[0] != '0';
    }
    return v;
}

static void readTribes(void) {
    RtElf* e;
    const RtSym* s;
    long n, i;
    const char* rel;
    if (sState != 0) {
        return;
    }
    rel = rtNameOf("data/character/#h4a85e600fba8e0bd.elf.zst"); /* (the remake's NPC table) */
    if (rtNameHasKey(rel)) {
        return; /* (the remake's names aren't known yet: tried again later) */
    }
    if (rtModelEntryCount() <= 0) {
        /* (the model tables, read once: remake_3d.cpp reads them at its first alias lookup; the same folder) */
        const char* er = getenv("TTYD_REMAKE_ROOT");
        rtModelsLoad(er != NULL && er[0] != '\0' ? er : NULL, portPracticeUserDir());
        if (rtModelEntryCount() <= 0) {
            sState = -1;
            printf("[remaketribe] no remake model tables: tribe states off\n");
            return;
        }
    }
    sState = -1;
    {
        /* the same folder as the remake models' (remake_3d.cpp root()): $TTYD_REMAKE_ROOT when set (tests, a
           developer's dump), else the picked folder through remake_elf's own lookup (remake_battle_pose_pc.c) */
        const char* er = getenv("TTYD_REMAKE_ROOT");
        if (er != NULL && er[0] != '\0') {
            rtRemakeSetRoot(er);
        }
    }
    e = rtElfLoad(rel);
    rtRemakeSetRoot(NULL);
    if (e == NULL) {
        printf("[remaketribe] no %s: tribe states off\n", rel);
        return;
    }
    s = rtElfSymSuffix(e, "9s_npcDataE");
    n = rtElfNum(e, "7npc_numE");
    if (!rtElfCheckTable(rel, s, 0x108, n)) {
        printf("[remaketribe] %s: no s_npcDataE table of 0x108-byte rows: tribe states off\n", rel);
        rtElfFree(e);
        return;
    }
    if (n < 0) {
        n = (long)(s->size / 0x108);
    }
    sTribes = (Tribe*)calloc((size_t)(n > 0 ? n : 1), sizeof(Tribe));
    for (i = 0; sTribes != NULL && i < n; i++) {
        const char* jp = rtElfStr(e, s, (uint64_t)i * 0x108);
        const char* key = rtElfStr(e, s, (uint64_t)i * 0x108 + 8);
        const RtModelEntry* en = key != NULL ? rtModelFind("npc", key) : NULL;
        if (jp == NULL || en == NULL) {
            continue;
        }
        portTextSjis(jp, sTribes[sTribeCount].sjis, sizeof(sTribes[sTribeCount].sjis));
        if (sTribes[sTribeCount].sjis[0] == '\0') {
            continue;
        }
        sTribes[sTribeCount].entry = en;
        sTribeCount++;
    }
    rtElfFree(e);
    sState = 1;
    printf("[remaketribe] %d remake tribes with a model\n", sTribeCount);
}

/* the remake's clip for a slot of its tribe: the first state's front face, the slot's action */
static const char* stateClip(const RtModelEntry* en, int slot) {
    const char* first = NULL;
    int i;
    for (i = 0; i < en->aliasCount; i++) {
        const RtModelAlias* a = rtModelAliasAt(en->firstAlias + i);
        if (a == NULL) {
            continue;
        }
        if (first == NULL) {
            first = a->state;
        }
        if (a->state != first && (a->state == NULL || first == NULL || strcmp(a->state, first) != 0)) {
            continue;
        }
        if (a->face == 0 && a->from != NULL && a->to != NULL && strcmp(a->from, kSlotKey[slot]) == 0) {
            return a->to;
        }
    }
    return NULL;
}

/* a GameCube tribe the remake has no tribe of its name for (デモピーチ不安, サンダースへろへろ, ダイジェストマリオ ...):
   the slot's clip of the first remake tribe whose first state's front face draws the same model file (the row's) */
static const char* modelStateClip(const char* modelFile, int slot) {
    int t, i;
    for (t = 0; t < sTribeCount; t++) {
        const RtModelEntry* en = sTribes[t].entry;
        const char* first = NULL;
        for (i = 0; i < en->aliasCount; i++) {
            const RtModelAlias* a = rtModelAliasAt(en->firstAlias + i);
            if (a == NULL) {
                continue;
            }
            if (first == NULL) {
                first = a->state;
            }
            if (a->state != first && (a->state == NULL || first == NULL || strcmp(a->state, first) != 0)) {
                continue;
            }
            if (a->face == 0 && a->file != NULL && a->from != NULL && a->to != NULL &&
                strcmp(a->file, modelFile) == 0 && strcmp(a->from, kSlotKey[slot]) == 0) {
                return a->to;
            }
        }
    }
    return NULL;
}

static const RtModelEntry* tribeEntry(const char* nameJp) {
    int i;
    for (i = 0; i < sTribeCount; i++) {
        if (strcmp(sTribes[i].sjis, nameJp) == 0) {
            return sTribes[i].entry;
        }
    }
    return NULL;
}

/* the GameCube tribe's animation for a slot */
static const char* slotAnim(const NpcTribeInfo* tribe, int slot) {
    switch (slot) {
    case PORT_TRIBE_STOP:
        return tribe->stopAnimation;
    case PORT_TRIBE_STAY:
        return tribe->stayAnim;
    case PORT_TRIBE_TALK:
        return tribe->talkAnim;
    case PORT_TRIBE_WALK:
        return tribe->walkAnimation;
    case PORT_TRIBE_RUN:
        return tribe->runAnimation;
    case PORT_TRIBE_DAMAGE:
        return tribe->damageAnimation;
    default:
        return NULL;
    }
}

/* the remake tribe for a GameCube tribe's slot: the same JP name, else the name before a full-width bracket (variants
   the remake has no tribe of its own for: カメック（飛行）-> カメック), but only where the GameCube's base tribe of that
   name plays the same animation in that slot (a variant's own pose stands: カメックババ（息切れ）); *base: 1 for that */
static const RtModelEntry* tribeFor(const NpcTribeInfo* tribe, int slot, int* base) {
    const char* nameJp = tribe->nameJp;
    const RtModelEntry* en = tribeEntry(nameJp);
    const unsigned char* p = (const unsigned char*)nameJp;
    const NpcTribeInfo* t;
    const char* mine;
    char stem[64];
    size_t n;
    *base = 0;
    if (en != NULL) {
        return en;
    }
    while (*p != '\0') {
        if (p[0] == 0x81 && p[1] == 0x69) { /* （ */
            break;
        }
        p += ((p[0] >= 0x81 && p[0] <= 0x9F) || (p[0] >= 0xE0 && p[0] <= 0xFC)) && p[1] != '\0' ? 2 : 1;
    }
    n = (size_t)(p - (const unsigned char*)nameJp);
    if (*p == '\0' || n == 0 || n >= sizeof(stem)) {
        return NULL;
    }
    memcpy(stem, nameJp, n);
    stem[n] = '\0';
    mine = slotAnim(tribe, slot);
    for (t = npcTribe; t->nameJp != NULL; t++) {
        if (strcmp(t->nameJp, stem) == 0) {
            const char* theirs = slotAnim(t, slot);
            if (mine == NULL || theirs == NULL || strcmp(mine, theirs) != 0) {
                return NULL;
            }
            *base = 1;
            return tribeEntry(stem);
        }
    }
    return NULL;
}

const char* portRemakeTribeAnim(const NpcTribeInfo* tribe, int slot, const char* gcName, int poseId) {
    const AnimationPoseData* pd;
    const RtModelEntry* en;
    const char* clip;
    Answer* ans;
    int i, base = 0, verdict;
    if (tribe == NULL || gcName == NULL || slot < 0 || slot >= PORT_TRIBE_SLOTS || tribe->nameJp == NULL ||
        !on() || !portRemakeModelsOn()) {
        return gcName;
    }
    {
        /* only the tribe's own slot animation (a script's own talk or stay animation stands) */
        const char* own = slotAnim(tribe, slot);
        if (own == NULL || strcmp(own, gcName) != 0) {
            return gcName;
        }
    }
    readTribes();
    if (sState != 1) {
        return gcName;
    }
    pd = animPoseGetAnimBaseDataPtr(poseId);
    if (pd == NULL) {
        return gcName;
    }
    for (i = 0; i < sAnswerCount; i++) {
        ans = &sAnswers[i];
        if (ans->tribe == tribe && ans->slot == slot && strcmp(ans->gcName, gcName) == 0 &&
            strcmp(ans->file, pd->fileName) == 0) {
            return ans->name != NULL ? ans->name : gcName;
        }
    }
    if (sAnswerCount >= ANSWERS_MAX * PORT_TRIBE_SLOTS) {
        return gcName;
    }
    ans = &sAnswers[sAnswerCount++];
    ans->tribe = tribe;
    ans->slot = slot;
    ans->gcName = strdup(gcName);
    ans->file = strdup(pd->fileName);
    ans->name = NULL;
    if (ans->gcName == NULL || ans->file == NULL) {
        sAnswerCount--;
        free(ans->gcName);
        free(ans->file);
        return gcName;
    }
    en = tribeFor(tribe, slot, &base);
    clip = en != NULL ? stateClip(en, slot) : NULL;
    if (en == NULL && tribeEntry(tribe->nameJp) == NULL && slot >= PORT_TRIBE_TALK && tribe->stayAnim != NULL &&
        strcmp(gcName, tribe->stayAnim) == 0) {
        /* no remake tribe of its name or base name: only a slot the GameCube tribe fills with its stand (the
           placeholder class: a talk, walk, run or damage it has no animation for) takes the remake state of the
           tribe that draws the same model; a slot with an animation of its own keeps it */
        const char* model = portRemake3dTribeModel(pd->fileName, gcName);
        clip = model != NULL ? modelStateClip(model, slot) : NULL;
        base = clip != NULL ? 2 : 0;
    }
    verdict = clip != NULL ? portRemake3dTribeClip(pd->fileName, gcName, clip) : 0;
    if (verdict < 0) {
        printf("[remaketribe] %s %s %s: the row's own pick stands (remake state %s)\n", pd->fileName,
               kSlotName[slot], gcName, clip);
    } else if (verdict > 0) {
        ans->name = strdup(clip); /* (its own copy: animdrv keeps remake-only names by their pointer) */
        if (ans->name != NULL) {
            portAnimRemakeOnlyAdd(ans->name, ans->gcName);
            printf("[remaketribe] %s %s %s -> %s%s\n", pd->fileName, kSlotName[slot], gcName, clip,
                   base == 1 ? " (base tribe)" : base == 2 ? " (same model)" : "");
        }
    }
    return ans->name != NULL ? ans->name : gcName;
}
