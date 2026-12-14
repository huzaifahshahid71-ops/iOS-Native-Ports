/* Sticker Star looks (port/include/port/ss_looks.h): the Thousand-Year Door's foes drawn with Paper Mario: Sticker
 * Star's models and animations, from the player's own linked game (port/include/port/sticker_star.h). A table per foe
 * names its TTYD model and animation prefix and the Sticker Star model and prefix that stand for it; each TTYD animation
 * the foe plays is matched to the closest Sticker Star one by its letter (the models of both games share them: S stand,
 * N normal, W walk, R run, D hurt, K knocked out, T talk, A attack ...). Nothing is copied from the game: the stand-in
 * models are made in memory by portSsModelInstall, the names are read from the linked files at run time.
 *
 * The foe's own pose is never stopped: it keeps being stepped, so every wait a script makes on it is answered. The
 * stand-in pose of the Sticker Star model follows its animation by name and time and is drawn in its place (the way
 * luigi_pc.c's NPC stand-ins are), with the foe's material state. A foe or an animation with no good match is drawn as
 * the game does, with its own model: nothing is made up. */
#include "port/ss_looks.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/animdrv.h"
#include "driver/npcdrv.h"
#include "mario/mariost.h"
#include "port/anim_pc.h"
#include "port/costume.h"
#include "port/discover.h"
#include "port/settings.h"
#include "port/sticker_star.h"

#define SLOTS 96
#define ANIMS_MAX 160

typedef struct Foe {
    const char* english; /* its name here (for the tests' log) */
    const char* model;   /* the TTYD model file the foe's pose is */
    const char* prefix;  /* its animations' prefix ("KUR": KUR_S_1), "" none (the Boo's S_1) */
    const char* file;    /* the Sticker Star model's bare file name under /Graphics/ */
    const char* ssPrefix; /* its animations' prefix there */
    float height;        /* the TTYD unit's height (BattleUnitKind.height): the fit when its model has no bounds */
} Foe;

/* Every foe with a cousin in Sticker Star's own models. A TTYD model that holds several (c_kuribo: Goomba, Paragoomba,
 * Spiky Goomba) is told apart by the prefix of the animation it plays. Foes it has no good match for (the Pokey, whose
 * body is shortened a segment at a time, with no Sticker Star animation to match; the X-Nauts, Shy Guys it never met) are
 * not in it: they stay as they are. */
static const Foe kFoes[] = {
    {"Goomba", "c_kuribo", "KUR", "e_kuribo_br", "KUR", 25.0f},
    {"Paragoomba", "c_kuribo", "PTK", "e_kuribo_br", "PTK", 25.0f},
    /* (no Spiky Goomba: e_kuribo_toge is only the paper cone a Goomba wears there, not a foe of its own) */
    {"Koopa Troopa", "c_nokoteki", "NKT", "e_nokonoko_g", "NKT", 40.0f},
    {"Paratroopa", "c_nokoteki", "PTP", "e_nokonoko_g", "PTT", 40.0f},
    {"Boo", "c_teresa", "", "e_teresa", "TRS", 32.0f},
    {"Swooper", "c_basabasa", "BSA", "e_basbas", "BSA", 32.0f},
    {"Bob-omb", "c_bomhey", "BOM", "e_bomhei", "BOM", 30.0f},
    {"Hammer Bro", "c_burosu_h", "BRO", "e_hammer_bros", "HBR", 44.0f},
    {"Fire Bro", "c_burosu_f", "BRO", "e_fire_bros", "FBR", 44.0f},
    {"Boomerang Bro", "c_burosu_b", "BRO", "e_boomerang_bros", "BBR", 44.0f},
    {"Fuzzy", "c_chorobon", "CBN", "e_chorobon", "CBN", 32.0f},
    {"Magikoopa", "c_kamek", "KMK", "e_kamek_b", "KMK", 42.0f},
    {"Bullet Bill", "c_kilr", "KIL", "e_killer", "KLR", 26.0f},
    {"Buzzy Beetle", "c_met", "MET", "e_met", "MET", 20.0f},
    {"Spike Top", "c_met", "TMT", "e_togemet", "TMT", 26.0f},
    {"Piranha Plant", "c_pakflwr", "PKF", "e_pakkun_flower", "PKF", 48.0f},
    {"Dull Bones", "c_karon_h", "KRN", "e_karon", "KRN", 40.0f},
    {"Chain Chomp", "c_wanwan", "WAN", "e_wanwan", "WAN", 36.0f},
    {"Lakitu", "c_jugemu", "JGM", "e_jugem_w", "JGM", 42.0f},
    {"Spiny", "c_togezo", "TGZ", "e_togezo_r", "TGZ", 30.0f},
};
#define FOES ((int)(sizeof(kFoes) / sizeof(kFoes[0])))

/* The Sticker Star model of each file (shared by the foes that use one): made once a run */
typedef struct Model {
    char file[40];
    char as[56];          /* the name it was handed to the game under (animPoseEntry's) */
    int state;            /* 0 not tried, 1 made, -1 failed (never tried again) */
    int animCount;        /* its animations, once read */
    PortSsAnimInfo* anims;
    float tall, wide;     /* its visible meshes' height and width at rest, as made (the game's model units) */
} Model;

/* each foe's draw scale over the TTYD pose's own: the Sticker Star model fitted to the TTYD model it stands in for, its
   height and its width each no bigger than that model's bounds (0: not measured yet) */
static float sFit[64];
#define MODELS 24
static Model sModels[MODELS];

/* One foe pose followed: its stand-in, the animation it plays and the one chosen for it */
typedef struct Slot {
    int source;           /* the foe's pose + 1 (0: free) */
    int twin;             /* its stand-in's pose + 1 (0: none) */
    int type;             /* the source's pose type when the stand-in was made */
    int foe;              /* kFoes index, -1 none */
    char ttyd[40];        /* the TTYD animation last matched */
    char ss[60];          /* its Sticker Star animation ("" none: the foe is drawn as it is) */
    int shown;            /* the stand-in is the one to draw this frame */
    int twinFoe;          /* the kFoes index + 1 the stand-in was made for (0: none) */
} Slot;
static Slot sSlots[SLOTS];

static int* sOn;
static int sTold;

static int settingOn(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("ss_looks", 0, 0, 1); /* (ss_looks.cpp's row) */
    }
    return sOn != NULL && *sOn != 0;
}

int portSsLooksOn(void) {
    return settingOn() && portSsOn();
}

int portSsLooksFoeCount(void) {
    return FOES;
}

const char* portSsLooksFoeName(int i) {
    return i >= 0 && i < FOES ? kFoes[i].english : "";
}

/* --- the animation table --- */

/* "KUR_W_1" -> prefix "KUR", letter 'W', rest "1"; "S_1" -> "", 'S', "1"; 0 if the name isn't of that shape */
static int splitName(const char* name, char* prefix, size_t prefixSize, char* letter, const char** rest) {
    const char* p = name;
    const char* last = NULL;
    size_t n = strlen(name);
    /* the letter is the one between the last two underscores whose second is followed by a digit: "TOG_KUR_D_1" */
    for (; *p != '\0'; p++) {
        if (p[0] == '_' && p[1] >= 'A' && p[1] <= 'Z' && p[2] == '_' && p[3] >= '0' && p[3] <= '9') {
            last = p;
            break;
        }
    }
    if (last == NULL && n >= 3 && name[0] >= 'A' && name[0] <= 'Z' && name[1] == '_' && name[2] >= '0' && name[2] <= '9') {
        prefix[0] = '\0';
        *letter = name[0];
        *rest = name + 2;
        return 1;
    }
    if (last == NULL) {
        return 0;
    }
    n = (size_t)(last - name);
    if (n >= prefixSize) {
        return 0;
    }
    memcpy(prefix, name, n);
    prefix[n] = '\0';
    *letter = last[1];
    *rest = last + 3;
    return 1;
}

/* Which Sticker Star letters stand for a TTYD one, in the order tried. An attack has no stand-in but an attack: a foe
 * whose model has none attacks as the game draws it. The letters with no entry stand for only themselves. */
static const char* lettersFor(char l) {
    switch (l) {
        case 'S': return "S";
        case 'N': return "NS";
        case 'W': return "WR";
        case 'R': return "RW";
        case 'T': return "TNS";
        case 'D': return "D";
        case 'K': return "KD";
        case 'I': return "IXD";
        case 'X': return "XDS";
        case 'Y': return "YNS";
        case 'Q': return "QS";
        case 'Z': return "ZS";
        default: return NULL;
    }
}

static int eqNoCase(const char* a, const char* b) {
    for (; *a != '\0' && *b != '\0'; a++, b++) {
        if ((*a | 0x20) != (*b | 0x20)) {
            return 0;
        }
    }
    return *a == *b;
}

static int startsNoCase(const char* a, const char* prefix) {
    for (; *prefix != '\0'; a++, prefix++) {
        if (*a == '\0' || (*a | 0x20) != (*prefix | 0x20)) {
            return 0;
        }
    }
    return 1;
}

/* the model's animation for prefix + letter + number rest: the same number, the number without its trailing letters,
   number 1, else the first of that letter */
static const char* findAnim(const Model* m, const char* ssPrefix, char letter, const char* rest) {
    char want[72];
    char digits[16];
    size_t n = 0;
    int i, first = -1;
    while (rest[n] >= '0' && rest[n] <= '9' && n < sizeof(digits) - 1) {
        digits[n] = rest[n];
        n++;
    }
    digits[n] = '\0';
    {
        const char* tries[3] = {rest, digits, "1"};
        int t;
        for (t = 0; t < 3; t++) {
            snprintf(want, sizeof(want), "%s%s%c_%s", ssPrefix, ssPrefix[0] != '\0' ? "_" : "", letter, tries[t]);
            for (i = 0; i < m->animCount; i++) {
                if (eqNoCase(m->anims[i].name, want)) {
                    return m->anims[i].name;
                }
            }
        }
    }
    snprintf(want, sizeof(want), "%s%s%c_", ssPrefix, ssPrefix[0] != '\0' ? "_" : "", letter);
    for (i = 0; i < m->animCount; i++) {
        if (startsNoCase(m->anims[i].name, want) && (first < 0 || strcmp(m->anims[i].name, m->anims[first].name) < 0)) {
            first = i;
        }
    }
    return first >= 0 ? m->anims[first].name : NULL;
}

/* the Sticker Star animation (in model m) a TTYD animation of foe f is drawn as; NULL none */
static const char* mapAnim(const Foe* f, const Model* m, const char* ttydAnim) {
    char prefix[24];
    char letter;
    const char* rest;
    const char* order;
    const char* a;
    if (!splitName(ttydAnim, prefix, sizeof(prefix), &letter, &rest) || strcmp(prefix, f->prefix) != 0) {
        return NULL;
    }
    if (letter == 'A') {
        return findAnim(m, f->ssPrefix, 'A', rest);
    }
    order = lettersFor(letter);
    if (order == NULL) {
        return findAnim(m, f->ssPrefix, letter, rest);
    }
    for (; *order != '\0'; order++) {
        if ((a = findAnim(m, f->ssPrefix, *order, rest)) != NULL) {
            return a;
        }
    }
    return NULL;
}

/* --- the models --- */

static Model* modelFor(const char* file) {
    int i;
    for (i = 0; i < MODELS && sModels[i].file[0] != '\0'; i++) {
        if (strcmp(sModels[i].file, file) == 0) {
            return &sModels[i];
        }
    }
    if (i == MODELS) {
        return NULL;
    }
    snprintf(sModels[i].file, sizeof(sModels[i].file), "%s", file);
    return &sModels[i];
}

/* made on first use (main thread), once a run; NULL if the linked game has no such model */
static const Model* modelMade(const Foe* f, int install) {
    Model* m = modelFor(f->file);
    if (m == NULL || m->state < 0) {
        return NULL;
    }
    if (m->state == 0) {
        PortSsModelOptions opt;
        float bbox[6];
        char why[96] = "";
        char name[56];
        int n;
        if (!install) {
            return NULL;
        }
        m->state = -1;
        memset(&opt, 0, sizeof(opt));
        if (portSsModelBounds(f->file, bbox) < 0 || bbox[4] - bbox[1] < 0.001f) {
            return NULL;
        }
        opt.scale = PORT_SS_MODEL_SCALE; /* (as made: fitted to the TTYD model at draw, fitFor) */
        m->tall = (bbox[4] - bbox[1]) * PORT_SS_MODEL_SCALE;
        m->wide = (bbox[3] - bbox[0]) * PORT_SS_MODEL_SCALE;
        snprintf(name, sizeof(name), "ssl_%.40s", f->file);
        opt.as = name;
        if (!portSsModelInstall(f->file, &opt, m->as, sizeof(m->as), why, sizeof(why))) {
            printf("[ss-looks] %s: not made: %s\n", f->file, why);
            return NULL;
        }
        m->anims = (PortSsAnimInfo*)calloc(ANIMS_MAX, sizeof(PortSsAnimInfo));
        n = m->anims != NULL ? portSsModelAnims(f->file, m->anims, ANIMS_MAX) : -1;
        if (n <= 0) {
            printf("[ss-looks] %s: no animations\n", f->file);
            return NULL;
        }
        m->animCount = n < ANIMS_MAX ? n : ANIMS_MAX;
        m->state = 1;
        printf("[ss-looks] %s made as %s (%d animations, scale %.3f)\n", f->file, m->as, m->animCount, opt.scale);
        fflush(stdout);
    }
    return m->state > 0 ? m : NULL;
}

const char* portSsLooksAnimFor(const char* model, const char* anim) {
    int i;
    char prefix[24];
    char letter;
    const char* rest;
    if (!portSsLooksOn() || model == NULL || anim == NULL || !splitName(anim, prefix, sizeof(prefix), &letter, &rest)) {
        return "";
    }
    for (i = 0; i < FOES; i++) {
        if (strcmp(kFoes[i].model, model) == 0 && strcmp(kFoes[i].prefix, prefix) == 0) {
            const Model* m = modelMade(&kFoes[i], 0);
            const char* a = m != NULL ? mapAnim(&kFoes[i], m, anim) : NULL;
            return a != NULL ? a : "";
        }
    }
    return "";
}

/* --- the poses --- */

static int poseUsed(int pose) {
    AnimationPose* p;
    if (pose < 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(pose);
    return p != NULL && (p->flags & ANIM_POSE_FLAG_USED) != 0;
}

/* the stand-in is the pose it was made as: used, a plain one, of the source's type and the model's name */
static int twinValid(const Slot* s, const Model* m, int type) {
    AnimationPose* p;
    if (s->twin <= 0 || !poseUsed(s->twin - 1)) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(s->twin - 1);
    return p->typeFlags == 0 && p->type == type && strcmp(animPoseGetAnimBaseDataPtr(s->twin - 1)->fileName, m->as) == 0;
}

static void twinFree(Slot* s, const Model* m, int type) {
    if (m != NULL && twinValid(s, m, type)) {
        animPoseRelease(s->twin - 1);
    }
    s->twin = 0;
    s->twinFoe = 0;
    s->ss[0] = '\0';
    s->shown = 0;
}

/* the slot's stand-in let go, by the foe and type it was made for (s->foe may have moved on since) */
static void twinRelease(Slot* s) {
    const int made = s->twinFoe - 1;
    twinFree(s, made >= 0 && made < (int)(sizeof(kFoes) / sizeof(kFoes[0])) ? modelFor(kFoes[made].file) : NULL,
             s->type);
}

static Slot* slotOf(int poseId, int make) {
    int i, freeAt = -1;
    for (i = 0; i < SLOTS; i++) {
        if (sSlots[i].source == poseId + 1) {
            return &sSlots[i];
        }
        if (freeAt < 0 && (sSlots[i].source == 0 || !poseUsed(sSlots[i].source - 1))) {
            freeAt = i;
        }
    }
    if (!make || freeAt < 0) {
        return NULL;
    }
    if (sSlots[freeAt].source != 0) {
        twinRelease(&sSlots[freeAt]); /* (a stale slot: its foe's pose went unseen; its stand-in with it) */
    }
    memset(&sSlots[freeAt], 0, sizeof(sSlots[freeAt]));
    sSlots[freeAt].source = poseId + 1;
    sSlots[freeAt].foe = -1;
    return &sSlots[freeAt];
}

/* the foe pose poseId is, from its model and the prefix of the animation it plays; -1 none */
static int foeOf(int poseId, const char* anim) {
    const char* model = animPoseGetAnimBaseDataPtr(poseId)->fileName;
    char prefix[24];
    char letter;
    const char* rest;
    int i;
    if (!splitName(anim, prefix, sizeof(prefix), &letter, &rest)) {
        return -1;
    }
    for (i = 0; i < FOES; i++) {
        if (strcmp(kFoes[i].model, model) == 0 && strcmp(kFoes[i].prefix, prefix) == 0) {
            return i;
        }
    }
    return -1;
}

/* the material state of src as the game set it for this draw, onto dst (luigi_pc.c's copyMaterial) */
static void copyMaterial(AnimationPose* dst, const AnimationPose* src) {
    dst->materialFlag = src->materialFlag;
    dst->materialLightFlag = src->materialLightFlag;
    dst->materialColor = src->materialColor;
    dst->materialColor2 = src->materialColor2;
    dst->gxCallback = src->gxCallback;
    dst->disableDraw = src->disableDraw;
}

/* the paper turn the stand-in's draw stepped, back onto the foe's pose (the game waits on its: animPoseGetPeraEnd) */
static void turnBack(AnimationPose* own, const AnimationPose* in) {
    own->rotationY = in->rotationY;
    own->peraRotY = in->peraRotY;
    own->peraTargetRotY = in->peraTargetRotY;
    own->scaleZFlip = in->scaleZFlip;
}

/* a pose of a foe's file that isn't the foe itself: a battle unit's part other than its body (its main part, else its
 * first: a Hammer, Fire or Boomerang Bro's hammers, fireball and boomerang, a Magikoopa's magic, a Chain Chomp's links,
 * a Lakitu's Spiny egg), or a field NPC that is another's helper (a field Hammer Bro's hammer, npcdrv.c master). They
 * play the thrower's file and an animation of its prefix (BRO_A_1B), so matched by file and prefix alone each drew
 * the whole Sticker Star foe where its weapon flew (playtest 4: "the bros still threw their look"). The game's own */
static int notTheFoe(int poseId) {
    if (gp == NULL) {
        return 0;
    }
    if (gp->inBattle) {
        BattleWork* wp = _battleWorkPointer;
        int i;
        for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
            const BattleUnit* unit = BattleGetUnitPtr(wp, i);
            const BattleUnitPart* part;
            const BattleUnitPart* body = NULL;
            int has = 0;
            if (unit == NULL || unit->parts == NULL) {
                continue;
            }
            for (part = unit->parts; part != NULL; part = part->nextPart) {
                has |= part->poseId >= 0 && part->poseId == poseId;
                if (body == NULL && (part->attributes & PART_ATTR_MAIN) != 0) {
                    body = part;
                }
            }
            if (has) {
                return (body != NULL ? body : unit->parts)->poseId != poseId;
            }
        }
        return 0;
    }
    {
        NpcWork* np = npcGetWorkPtr();
        int i;
        for (i = 0; np != NULL && np->entries != NULL && i < np->total; i++) {
            const NpcEntry* e = &np->entries[i];
            if ((e->flags & NPC_FLAG_USED) && e->poseId == poseId) {
                return e->master != NULL;
            }
        }
    }
    return 0;
}

void portSsLooksStep(int poseId) {
    Slot* s;
    AnimationPose* src;
    AnimationPose* dst;
    const Model* m;
    const char* anim;
    const char* want;
    int type, pose;

    if (poseId < 0 || !portAnimGamePool()) {
        return;
    }
    s = slotOf(poseId, 0);
    if (!portSsLooksOn()) {
        if (s != NULL) { /* (switched off, or the game unlinked: the stand-ins go) */
            twinRelease(s);
            memset(s, 0, sizeof(*s));
        }
        return;
    }
    if (!poseUsed(poseId)) {
        return;
    }
    src = animPoseGetAnimPosePtr(poseId);
    if (src->paperId != -1) {
        if (s != NULL) {
            s->shown = 0; /* (a paper form: its own) */
        }
        return;
    }
    anim = animPoseGetCurrentAnim(poseId)->name;
    if (anim == NULL) {
        return;
    }
    if (foeOf(poseId, anim) >= 0 && notTheFoe(poseId)) {
        /* (a part or a helper of the foe's file: the game's own; said once a foe and animation, the tests' proof) */
        static char said[16][48];
        const int f = foeOf(poseId, anim);
        int k;
        if (s != NULL) {
            s->shown = 0;
        }
        for (k = 0; k < 16; k++) {
            char key[48];
            snprintf(key, sizeof(key), "%d|%s", f, anim);
            if (strcmp(said[k], key) == 0) {
                break;
            }
            if (said[k][0] == '\0') {
                snprintf(said[k], sizeof(said[k]), "%s", key);
                printf("[ss-looks] %s %s (a part of its unit, not the foe): the game's own\n", kFoes[f].english, anim);
                fflush(stdout);
                break;
            }
        }
        return;
    }
    type = src->type;
    if (s == NULL) {
        if (foeOf(poseId, anim) < 0) {
            return; /* (not a foe: nothing kept for it) */
        }
        if ((s = slotOf(poseId, 1)) == NULL) {
            return;
        }
    }
    s->shown = 0;
    s->foe = foeOf(poseId, anim);
    if (s->foe < 0) {
        return; /* (the pose plays something that isn't its tribe's: as it is, the stand-in kept) */
    }
    if ((m = modelMade(&kFoes[s->foe], 1)) == NULL) {
        return;
    }
    want = mapAnim(&kFoes[s->foe], m, anim);
    if (want == NULL) {
        if (strcmp(s->ttyd, anim) != 0) {
            snprintf(s->ttyd, sizeof(s->ttyd), "%s", anim);
            s->ss[0] = '\0';
            printf("[ss-looks] %s %s: no match, drawn as its own\n", kFoes[s->foe].english, anim);
            fflush(stdout);
        }
        return;
    }
    if (!twinValid(s, m, type)) {
        twinRelease(s); /* (one made for another foe or type: let go before a new one; never kept in the pool) */
        pose = !portCosmeticPoolRoom() ? -1 : animPoseEntry(m->as, type);
        s->twin = pose >= 0 ? pose + 1 : 0;
        s->twinFoe = pose >= 0 ? s->foe + 1 : 0;
        s->type = type;
        s->ss[0] = '\0';
        s->ttyd[0] = '\0';
        if (pose < 0) {
            return;
        }
    }
    dst = animPoseGetAnimPosePtr(s->twin - 1);
    if (strcmp(s->ss, want) != 0) {
        animPoseSetAnim(s->twin - 1, want, TRUE);
        snprintf(s->ss, sizeof(s->ss), "%s", want);
        if (strcmp(s->ttyd, anim) != 0) {
            snprintf(s->ttyd, sizeof(s->ttyd), "%s", anim);
            printf("[ss-looks] %s %s: %s\n", kFoes[s->foe].english, anim, want);
            fflush(stdout);
        }
        if (!sTold) {
            sTold = 1;
            portDiscoverReady("ss_looks");
        }
    } else if (strcmp(s->ttyd, anim) != 0) {
        snprintf(s->ttyd, sizeof(s->ttyd), "%s", anim);
    }
    /* the foe's clock: the stand-in plays from where the foe's animation started, as fast */
    dst->localTime = src->localTime;
    dst->localTimeRate = src->localTimeRate;
    /* (the foe's own pose was stepped by its caller just before: the game's waits on it are answered as ever) */
    animPoseMain(s->twin - 1);
    dst->flags = (dst->flags & ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN)) |
                 (src->flags & (ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN));
    dst->peraRotY = src->peraRotY;
    dst->rotationY = src->rotationY;
    dst->peraTargetRotY = src->peraTargetRotY;
    dst->scaleZFlip = src->scaleZFlip;
    s->shown = 1;
}

/* the foe's fit (sFit): the TTYD model's bounds (its file's header) against the Sticker Star model's, once a run */
static float fitFor(int foe, int poseId, const Model* m) {
    const AnimationPoseData* d;
    float tall, wide, k;
    if (foe < 0 || foe >= (int)(sizeof(sFit) / sizeof(sFit[0]))) {
        return 1.0f;
    }
    if (sFit[foe] > 0.0f) {
        return sFit[foe];
    }
    d = animPoseGetAnimBaseDataPtr(poseId);
    tall = d != NULL ? d->bboxMax.y - d->bboxMin.y : 0.0f;
    wide = d != NULL ? d->bboxMax.x - d->bboxMin.x : 0.0f;
    if (tall < 1.0f || m->tall < 0.01f) {
        /* (no bounds: the unit's height, a little roomier than its model) */
        k = m->tall > 0.01f ? kFoes[foe].height * 0.9f / m->tall : 1.0f;
    } else {
        k = tall / m->tall;
        if (wide >= 1.0f && m->wide > 0.01f && wide / m->wide < k) {
            k = wide / m->wide;
        }
    }
    sFit[foe] = k;
    printf("[ss-looks] %s fitted to %s: its model %.1f tall, %.1f wide; Sticker Star's %.1f, %.1f: times %.3f\n",
           kFoes[foe].english, kFoes[foe].model, tall, wide, m->tall, m->wide, k);
    fflush(stdout);
    return k;
}

int portSsLooksDrawPose(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale) {
    Slot* s;
    const Model* m;
    int type;
    if (poseId < 0 || !portAnimGamePool() || !portSsLooksOn() || !poseUsed(poseId)) {
        return 0;
    }
    if ((s = slotOf(poseId, 0)) == NULL || !s->shown || s->foe < 0) {
        return 0;
    }
    if (notTheFoe(poseId)) {
        s->shown = 0; /* (its weapon, its links: the game's own) */
        return 0;
    }
    type = animPoseGetAnimPosePtr(poseId)->type;
    if ((m = modelMade(&kFoes[s->foe], 0)) == NULL || !twinValid(s, m, type)) {
        s->shown = 0;
        return 0;
    }
    copyMaterial(animPoseGetAnimPosePtr(s->twin - 1), animPoseGetAnimPosePtr(poseId));
    animPoseDrawMtx(s->twin - 1, mtx, xluMode, rotY, scale * fitFor(s->foe, poseId, m));
    turnBack(animPoseGetAnimPosePtr(poseId), animPoseGetAnimPosePtr(s->twin - 1));
    return 1;
}

void portSsLooksPoseGone(int poseId) {
    int i;
    if (poseId < 0 || !portAnimGamePool()) {
        return;
    }
    for (i = 0; i < SLOTS; i++) {
        if (sSlots[i].source == poseId + 1) {
            /* (the foe's pose is going: its stand-in with it, if it is still the one made for it) */
            if (sSlots[i].twin - 1 != poseId) {
                twinRelease(&sSlots[i]); /* (by the foe it was made for: s->foe may have moved on) */
            }
            memset(&sSlots[i], 0, sizeof(sSlots[i]));
        } else if (sSlots[i].twin == poseId + 1) {
            sSlots[i].twin = 0; /* (the stand-in alone went: a map change; made again at the next step) */
            sSlots[i].ss[0] = '\0';
            sSlots[i].shown = 0;
        }
    }
}
