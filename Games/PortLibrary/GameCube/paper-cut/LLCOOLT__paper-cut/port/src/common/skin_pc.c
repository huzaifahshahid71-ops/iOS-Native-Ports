/* Partner skins (port/include/port/costume.h, docs/COSTUMES.md): a character
 * pack from the user folder's skins/ (made into a/pc_skin_<n> at startup,
 * port/src/aurora/skins_aurora.c) drawn in a partner's place. As for Play as
 * Luigi, the partner's own pose runs as before and a stand-in of the skin
 * follows it, playing the skin's animation of the same name (or the closest:
 * the same move without the model's prefix, its first variant, standing),
 * and portLuigiDrawMtx draws it instead. The stand-ins' table is in the
 * save-state section (CMakeLists.txt); each use checks the pose is still the
 * skin's. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port/anim_pc.h"
#include "port/char_pack.h"
#include "port/costume.h"
#include "port/pm64.h"
#include "port/spm.h"
#include "port/tr.h"
#include "port/luigi.h"
#include "port/lua_mods.h"
#include "port/replay.h"
#include "port/settings.h"
#include "driver/animdrv.h"
#include "mario/mariost.h"
#include "port/platform.h"

#define SKINS 48
static struct {
    char name[48];
    char model[24];
    int party; /* a partner's character pack: the one partner it dresses (party.h's id); 0 any */
    int pack;  /* ... its pack (char_pack.h), -1 a skins/ folder's */
} sSkins[SKINS];
static int sSkinCount;

void portSkinAdd(const char* name, const char* model) {
    portSkinAddPack(name, model, 0, -1);
}

void portSkinAddPack(const char* name, const char* model, int party, int pack) {
    if (sSkinCount < SKINS) {
        snprintf(sSkins[sSkinCount].name, sizeof(sSkins[0].name), "%s", name);
        snprintf(sSkins[sSkinCount].model, sizeof(sSkins[0].model), "%s", model);
        sSkins[sSkinCount].party = party;
        sSkins[sSkinCount].pack = pack;
        sSkinCount++;
    }
}

int portSkinPack(int i) {
    return i >= 0 && i < sSkinCount ? sSkins[i].pack : -1;
}

/* skin i may dress partner party (a partner's pack dresses its own partner alone) */
static int skinFits(int i, int party) {
    return i >= 0 && i < sSkinCount && (sSkins[i].party == 0 || sSkins[i].party == party);
}

int portSkinCountFor(int party) {
    int i, n = 0;
    for (i = 0; i < sSkinCount; i++) {
        n += skinFits(i, party);
    }
    return n;
}

int portSkinCount(void) {
    return sSkinCount;
}

const char* portSkinName(int i) {
    if (i >= 0 && i < sSkinCount && sSkins[i].pack >= 0) {
        /* a character pack's: its name in the menu language (UTF-8) */
        const char* n = portCharPackName(sSkins[i].pack, portTrLanguage() < 5 ? portTrLanguage() : 0, 0, 1);
        if (n != NULL) {
            return n;
        }
    }
    return i >= 0 && i < sSkinCount ? sSkins[i].name : "?";
}

const char* portSkinModel(int i) {
    return i >= 0 && i < sSkinCount ? sSkins[i].model : "";
}

/* --- the choice, per partner: the skin's name's hash (0: their own), so a
 * skin added or taken out doesn't move the others' */

static int nameHash(const char* s) {
    unsigned h = 2166136261u;
    for (; *s != '\0'; s++) {
        h = (h ^ (unsigned char)*s) * 16777619u;
    }
    h &= 0x7FFFFFFF;
    return h != 0 ? (int)h : 1;
}

static int* skinSetting(int party) {
    static int* sSet[8];
    static char sKeys[8][24];
    if (party < 1 || party > 7) {
        return NULL;
    }
    if (sSet[party] == NULL) {
        snprintf(sKeys[party], sizeof(sKeys[party]), "partner_skin_%d", party);
        sSet[party] = portSettingsDeclare(sKeys[party], 0, 0, 0x7FFFFFFF);
    }
    return sSet[party];
}

/* Online and in replays, none: a skin is the user folder's own (the other
 * player may not have it), and its stand-in is a pose in the game's pool and
 * heap whose draw steps the partner's paper turn (luigi_pc.c), which the game
 * waits on. */
static int skinsOff(void) {
    return portReplayActive();
}

int portSkinOf(int party) {
    const int* set = skinSetting(party);
    const int lua = portLuaSkinChoice(party); /* a Lua mod's choice wins while it runs (looks.set_skin) */
    int i;
    if (skinsOff()) {
        return -1; /* a mod's look choice too: a skin's pose is per machine */
    }
    if (lua != -2) {
        return lua >= 0 && lua < sSkinCount ? lua : -1;
    }
    if (set == NULL || *set == 0) {
        return -1;
    }
    for (i = 0; i < sSkinCount; i++) {
        if (nameHash(sSkins[i].name) == *set && skinFits(i, party)) {
            return i;
        }
    }
    return -1;
}

void portSkinStep(int party, int dir) {
    int* set = skinSetting(party);
    int k, n;
    if (set == NULL || portSkinCountFor(party) == 0 || skinsOff()) {
        return; /* (the list is this player's own: the same input would step each to another) */
    }
    /* their own (-1), then each skin that fits them (a partner's pack: its own partner's alone) */
    k = portSkinOf(party);
    for (n = 0; n <= sSkinCount; n++) {
        k += dir;
        k = (k + 1 + sSkinCount + 1) % (sSkinCount + 1) - 1;
        if (k < 0 || skinFits(k, party)) {
            break;
        }
    }
    *set = k < 0 ? 0 : nameHash(sSkins[k].name);
    portSettingsSave();
}

/* the partner's pack worn in host's place now (a skin from a character pack), -1 none; never under a Paper Mario 64
   partner or a Pixl in that place (they draw before a skin: luigi_pc.c) */
static int packWorn(int host) {
    const int k = host >= 1 && host <= 7 ? portSkinOf(host) : -1;
    if (k < 0 || sSkins[k].pack < 0 || sSkins[k].party != host || portPm64PartnerOn(host) != 0 ||
        portSpmPixlOnHost(host) != 0) {
        return -1;
    }
    return sSkins[k].pack;
}

const char* portSkinMenuName(int host) {
    static int sSaid[8] PORT_HOST_DATA; /* (a log's: not put back with the game) */
    const int pack = packWorn(host);
    const char* name = pack >= 0 ? portCharPackName(pack, portPlayAsGameTextLang(), 0, 0) : NULL;
    if (name != NULL && !sSaid[host]) {
        sSaid[host] = 1; /* (tests: once a partner) */
        printf("[skin] partner %d's name in the menus: %s (pack %s)\n", host, name, portCharPackId(pack));
        fflush(stdout);
    }
    return name;
}

int portSkinFacePack(int host) {
    return packWorn(host);
}

/* --- the partners' models */

static int partyOf(const char* file) {
    static const char* const kModel[8] = {NULL, "c_pkr", "c_pnk", "c_bomt_n", NULL, "c_windy", "c_vivian", "c_tyutyu"};
    int p;
    /* Yoshi: c_babyyoshi, c_babyyoshi2 .. 7 (his colours) */
    if (!strncmp(file, "c_babyyoshi", 11) && (file[11] == '\0' || (file[11] >= '2' && file[11] <= '7' && file[12] == '\0'))) {
        return 4;
    }
    for (p = 1; p < 8; p++) {
        if (kModel[p] != NULL && !strcmp(file, kModel[p])) {
            return p;
        }
    }
    return 0;
}

/* --- the stand-ins */

#define STANDS 8
static struct {
    int source1; /* the partner's pose + 1 (0: none) */
    int pose1;   /* the skin's + 1 */
    int skin;
    char anim[60];
    unsigned stepped;
} sStand[STANDS];

static int standValid(int s) {
    AnimationPose* p;
    AnimationPose* src;
    if (sStand[s].pose1 == 0 || sStand[s].source1 == 0 || sStand[s].skin < 0 || sStand[s].skin >= sSkinCount) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(sStand[s].pose1 - 1);
    src = animPoseGetAnimPosePtr(sStand[s].source1 - 1);
    return (p->flags & ANIM_POSE_FLAG_USED) && p->typeFlags == 0 && p->type == src->type &&
           !strcmp(animPoseGetAnimBaseDataPtr(sStand[s].pose1 - 1)->fileName, sSkins[sStand[s].skin].model);
}

static void standFree(int s) {
    if (standValid(s)) {
        animPoseRelease(sStand[s].pose1 - 1);
    }
    sStand[s].pose1 = 0;
    sStand[s].source1 = 0;
    sStand[s].anim[0] = '\0';
}

/* (the stand-ins are the game's pool's: none in the second screen's menu's, portAnimGamePool) */
void portSkinRelease(int poseId) {
    int s;
    for (s = 0; s < STANDS && portAnimGamePool(); s++) {
        if (poseId >= 0 && sStand[s].source1 == poseId + 1) {
            standFree(s);
        }
    }
}

/* one of d's whose name is move or ends in "_" move ("W_1": W_1, KUR_W_1) */
static const char* findMove(AnimationPoseData* d, const char* move) {
    const size_t n = strlen(move);
    int i;
    const char* found = portCosmeticFindAnim(d, move);
    if (found != NULL) {
        return found;
    }
    for (i = 0; i < d->animCount; i++) {
        const char* a = d->anims[i].name;
        const size_t len = strlen(a);
        if (len > n && a[len - n - 1] == '_' && !strcmp(a + len - n, move)) {
            return a;
        }
    }
    return NULL;
}

/* the skin's animation for the partner's want ("PKR_W_1"); pack: a character pack's stand-ins first */
static const char* skinAnim(AnimationPoseData* d, const char* want, int pack) {
    const char* move;
    const char* found;
    char first[16];
    if ((found = portCosmeticFindAnim(d, want)) != NULL) {
        return found;
    }
    if (pack >= 0 && (move = portCharPackStandIn(pack, want)) != NULL && (found = portCosmeticFindAnim(d, move)) != NULL) {
        return found;
    }
    /* without the model's prefix: PKR_W_1 -> W_1 */
    move = strchr(want, '_');
    move = move != NULL && strchr(move + 1, '_') != NULL ? move + 1 : want;
    if ((found = findMove(d, move)) != NULL) {
        return found;
    }
    /* its first variant: W_2 -> W_1 */
    if (move[0] != '\0' && move[1] == '_') {
        snprintf(first, sizeof(first), "%c_1", move[0]);
        if ((found = findMove(d, first)) != NULL) {
            return found;
        }
    }
    if ((found = findMove(d, "S_1")) != NULL) {
        return found;
    }
    return d->animCount > 0 ? d->anims[0].name : NULL;
}

#define WANTS 4
static int sWant1[WANTS]; /* partners' poses + 1 whose stand-ins are to be loaded */
static int sWants;

void portSkinsFrame(void) {
    int w, s;
    for (w = 0; w < sWants && portAnimGamePool(); w++) {
        const int poseId = sWant1[w] - 1;
        AnimationPose* src;
        int skin, party, pose;
        if (poseId < 0) {
            continue;
        }
        src = animPoseGetAnimPosePtr(poseId);
        if (!(src->flags & ANIM_POSE_FLAG_USED) || src->typeFlags != 0 ||
            (party = partyOf(animPoseGetAnimBaseDataPtr(poseId)->fileName)) == 0 || (skin = portSkinOf(party)) < 0) {
            continue;
        }
        for (s = 0; s < STANDS && sStand[s].source1 != poseId + 1; s++) {
        }
        if (s < STANDS) {
            continue; /* (asked twice) */
        }
        /* a free slot, or one whose partner's pose is gone */
        for (s = 0; s < STANDS; s++) {
            const int old = sStand[s].source1 - 1;
            if (old < 0 || !(animPoseGetAnimPosePtr(old)->flags & ANIM_POSE_FLAG_USED) ||
                partyOf(animPoseGetAnimBaseDataPtr(old)->fileName) == 0) {
                standFree(s);
                break;
            }
        }
        if (s == STANDS || !portCosmeticPoolRoom()) {
            continue;
        }
        pose = animPoseEntry(sSkins[skin].model, src->type);
        if (pose < 0) {
            continue;
        }
        sStand[s].source1 = poseId + 1;
        sStand[s].pose1 = pose + 1;
        sStand[s].skin = skin;
        sStand[s].anim[0] = '\0';
        sStand[s].stepped = 0;
    }
    sWants = 0;
}

int portSkinStandIn(int poseId, float* scale) {
    AnimationPose* src;
    AnimationPose* dst;
    AnimationPoseData* sd;
    AnimationPoseData* dd;
    const char* anim;
    unsigned t;
    int s, skin, party, pose;
    float hs, hd;

    if (poseId < 0 || sSkinCount == 0 || !portAnimGamePool()) {
        return -1; /* (the second screen's menu: its partners as themselves) */
    }
    src = animPoseGetAnimPosePtr(poseId);
    if (src->paperId != -1 || src->typeFlags != 0) {
        return -1; /* (a paper form: a picture of the pose) */
    }
    sd = animPoseGetAnimBaseDataPtr(poseId);
    if ((party = partyOf(sd->fileName)) == 0) {
        return -1;
    }
    skin = portSkinOf(party);
    for (s = 0; s < STANDS && sStand[s].source1 != poseId + 1; s++) {
    }
    if (skin < 0) {
        if (s < STANDS) {
            standFree(s);
        }
        return -1;
    }
    if (s < STANDS && (!standValid(s) || sStand[s].skin != skin)) {
        standFree(s);
        s = STANDS;
    }
    if (s == STANDS) {
        /* loaded at the next frame's start (portSkinsFrame): never while drawing */
        for (s = 0; s < sWants && sWant1[s] != poseId + 1; s++) {
        }
        if (s == sWants && sWants < WANTS) {
            sWant1[sWants++] = poseId + 1;
        }
        return -1;
    }
    pose = sStand[s].pose1 - 1;
    dst = animPoseGetAnimPosePtr(pose);
    dd = animPoseGetAnimBaseDataPtr(pose);
    /* following the partner's animation, once a frame */
    t = gp != NULL ? gp->retraceCount + 1 : 1;
    /* (an in-between frame at a high refresh rate: posed at that moment and put back after, never latched; the
       next real frame, same retrace, steps it: latched there, a 120 Hz screen froze it, Tippi) */
    if (portInterpInBetween()) {
        animPoseMain(pose);
    } else if (sStand[s].stepped != t) {
        sStand[s].stepped = t;
        anim = skinAnim(dd, animPoseGetCurrentAnim(poseId)->name, sSkins[sStand[s].skin].pack);
        if (anim != NULL && strcmp(sStand[s].anim, anim) != 0) {
            if (sSkins[sStand[s].skin].pack >= 0 && getenv("TTYD_LUIGI_TRACE") != NULL) {
                /* (tests: a partner's pack following its partner, $TTYD_LUIGI_TRACE as Play as's) */
                printf("[skin] pack %s: %s plays %s\n", portCharPackId(sSkins[sStand[s].skin].pack),
                       animPoseGetCurrentAnim(poseId)->name, anim);
                fflush(stdout);
            }
            animPoseSetAnim(pose, anim, TRUE);
            snprintf(sStand[s].anim, sizeof(sStand[s].anim), "%s", anim);
        }
        dst->localTimeRate = src->localTimeRate;
        animPoseMain(pose);
    }
    /* the paper turn as the partner's */
    dst->flags = (dst->flags & ~(ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN)) |
                 (src->flags & (ANIM_POSE_FLAG_PERA | ANIM_POSE_FLAG_INSTANT_TURN));
    dst->peraRotY = src->peraRotY;
    dst->rotationY = src->rotationY;
    dst->peraTargetRotY = src->peraTargetRotY;
    dst->scaleZFlip = src->scaleZFlip;
    /* the partner's height */
    hs = sd->bboxMax.y - sd->bboxMin.y;
    hd = dd->bboxMax.y - dd->bboxMin.y;
    *scale = hs > 1.0f && hd > 1.0f ? hs / hd : 1.0f;
    if (*scale < 0.25f || *scale > 4.0f) {
        *scale = 1.0f;
    }
    *scale *= sSkins[sStand[s].skin].pack >= 0 ? portCharPackScale(sSkins[sStand[s].skin].pack) : 1.0f;
    return pose;
}
