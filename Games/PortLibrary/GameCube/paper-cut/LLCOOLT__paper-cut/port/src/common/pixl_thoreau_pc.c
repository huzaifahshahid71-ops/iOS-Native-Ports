/* Thoreau, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h).
 * Owned by its Pixl writer: only this file, port/assets/lang/<code>/pixl-thoreau.txt and its rows change for it.
 *
 * Super Paper Mario's Thoreau grabs things and foes with one press and throws them with the next. Here:
 * - the field: the partner button sends his hand out along Mario's facing; it catches a field foe, a loose item, one
 *   of his own throw blocks (gates: SPM's MOBJ_nage_block) or slaps a switch (Koops' targets, pixlEmitShellHit); a
 *   foe or a block is carried over Mario's head and thrown on the next press (a thrown foe: First Strike);
 * - battle: Grab Throw (Gulp's mechanics, his own A_1..A_4), Air Grab, Block Toss (Super), Big Fling (Ultra).
 * His model (FRY_throw) animations, read from the disc's keyframes: A_1 reach and turn the hand over, A_3A grab,
 * A_2A/B/C hold loops (three grips), A_3B/C squeeze, A_4A/B/C throw (the hand rolls over and the fingers fan out). */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <dolphin/pad.h>

#include "evt/evt_cmd.h" /* before pixl.h: declares the pixlBtl* USER_FUNCs */
#include "manager/evtmgr_cmd.h" /* evtGetValue */
#include "port/pixl.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/npcdrv.h"
#include "evt/evt_audience.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mario_motion.h"
#include "mario/mario_pouch.h"
#include "mario/mario_sbr.h"
#include "party.h"
#include "system.h"

/* ================================================================ his gates: SPM's throw blocks on ledges
 * (first guesses from the room scripts; a placement row fixes the coordinates) */

static const PixlGate kGates[] = {
    /* map, bit, kind, block, pad, x, y, z, r, h, rotY, scale, model, idle, solvedAnim, keepSolved, reward,
       storyMin, storyMax, solved */
    {"hei_02", 0, PIXL_GATE_GRAB, 0, 0, -560.0f, 50.0f, -170.0f, 24.0f, 30.0f, 0.0f, 1.0f, "MOBJ_nage_block", "Z_1",
     NULL, 0, ITEM_FIRE_FLOWER, STORY_STG1_07_KOOPS_JOINS, -1, NULL},
    {"nok_00", 1, PIXL_GATE_GRAB, 0, 0, -300.0f, 75.0f, -150.0f, 24.0f, 30.0f, 0.0f, 1.0f, "MOBJ_nage_block", "Z_1",
     NULL, 0, -10, STORY_STG1_07_KOOPS_JOINS, -1, NULL},
    /* gor_03: on the far (east) bank of the canal by the west alley (floor 0; the canal x -50..50): Mario reaches it
       from the alley side at -70 0 -160 (the old -120 155 -120 sat on a roof hidden behind the house front) */
    {"gor_03", 2, PIXL_GATE_GRAB, 0, 0, 58.0f, 0.0f, -160.0f, 24.0f, 30.0f, 0.0f, 1.0f, "MOBJ_nage_block", "Z_1",
     NULL, 0, -20, STORY_STG1_07_KOOPS_JOINS, -1, NULL},
    {"gra_01", 3, PIXL_GATE_GRAB, 0, 0, 0.0f, 60.0f, 140.0f, 24.0f, 30.0f, 0.0f, 1.0f, "MOBJ_nage_block", "Z_1", NULL,
     0, ITEM_SUPER_SHROOM, STORY_STG4_00_WELCOME_TO_STAGE_4, -1, NULL},
    /* muj_01: on the front corner of the 134-high top east of the shop (x 220..360, z -260..-80); Mario below on the
       beach at 160 0 -80 (the old 200 60 -200 floated over no floor) */
    {"muj_01", 4, PIXL_GATE_GRAB, 0, 0, 240.0f, 134.0f, -120.0f, 24.0f, 30.0f, 0.0f, 1.0f, "MOBJ_nage_block", "Z_1",
     NULL, 0, ITEM_MAPLE_SYRUP, STORY_STG5_11_DESERTED_ISLAND, -1, NULL},
    /* bom_03: a flat snowfield (floor 5, z -150..150, no ledges): at the foot of the back snowbanks; Mario at
       20 5 -135 (the old 100 40 -180 was past the field's back edge) */
    {"bom_03", 5, PIXL_GATE_GRAB, 0, 0, 90.0f, 5.0f, -135.0f, 24.0f, 30.0f, 0.0f, 1.0f, "MOBJ_nage_block", "Z_1",
     NULL, 0, ITEM_ICE_STORM, STORY_STG7_00_START, -1, NULL},
};

/* ================================================================ the field: Grab, then Throw */

enum {
    TH_REACH = 0, /* the hand flies out */
    TH_CATCH,     /* A_3A on what it caught */
    TH_RETURN,    /* back over Mario's head */
    TH_HOLD,      /* carrying a foe or a block: the next press throws */
    TH_THROW,     /* A_4x: the release */
    TH_FLY,       /* the thing on its arc */
};

enum { TH_GOT_NONE = 0, TH_GOT_NPC, TH_GOT_ITEM, TH_GOT_BLOCK, TH_GOT_SWITCH };

#define TH_REACH_SPEED 8.0f
#define TH_REACH_MAX 100.0f   /* how far out from Mario the hand flies: SPM's reach (by who Mario is: Mario,
                                 Peach, Luigi 100; Bowser 150) */
#define TH_REACH_START 10.0f /* where it starts, out from Mario */
#define TH_HAND_Y 20.0f  /* his height over the floor while reaching */
#define TH_HEAD_Y 34.0f  /* over Mario's head while carrying */
#define TH_RETURN_SPEED 9.0f
#define TH_HOLD_MAX 300  /* a held foe wriggles free after 5 s */
#define TH_THROW_SPEED 9.0f
#define TH_THROW_UP 6.0f
#define TH_GRAVITY 0.5f

static NpcEntry* sNpc;        /* the foe in his hand (or flying) */
static s32 sNpcFlags;         /* its flags before he took it */
static ItemEntry* sItem;      /* the item in his hand */
static const PixlGate* sGate; /* the throw block's gate */
static int sBlockFx = -1;     /* the block he carries (pixlFxModel handle) */
static float sThing[3];       /* the thrown thing's position */
static float sVel[3];         /* its velocity */
static float sFloorY;         /* where the arc ends at the latest */
static int sStruck;           /* a first strike started: the battle owns the foe now */
static const PixlGate* sAim;  /* a throw block ahead in reach: the hand flies straight to it (over ledges) */

/* the field first strike of a thrown foe: 1 damage, dizzy for a turn */
static BattleWeapon sWeaponFieldThrow = {
    .name = "pixl_thoreau_grab",
    .description = "pixl_thoreau_grab_desc",
    .baseAccuracy = 100,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .reserved_1B = 1,
    .hpDamageFn = weaponGetPowerDefault,
    .hpDamageWork = {1},
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |
                        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .damagePattern = 1,
    .reserved_6F = 2,
    .special = SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .dizzyChance = 100,
    .dizzyTime = 1,
};

static float dist2(const float a[3], const float b[3]) {
    const float dx = a[0] - b[0], dz = a[2] - b[2];
    return dx * dx + dz * dz;
}

/* a field foe the hand can take at p (not one field attacks can't hit; within 22 across, 40 up or down) */
static NpcEntry* npcAt(const float p[3], const NpcEntry* skip) {
    NpcWork* wp = npcGetWorkPtr();
    s32 i;
    if (wp == NULL || wp->entries == NULL) {
        return NULL;
    }
    for (i = 0; i < wp->total; i++) {
        NpcEntry* n = &wp->entries[i];
        float q[3];
        if (n == skip || (n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) !=
                             (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) {
            continue;
        }
        if (n->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_FIELD_ATTACK)) {
            continue;
        }
        q[0] = n->position.x;
        q[1] = n->position.y;
        q[2] = n->position.z;
        if (dist2(p, q) < 22.0f * 22.0f && fabsf(p[1] - q[1]) < 40.0f) {
            return n;
        }
    }
    return NULL;
}

/* a wall within d along (dx, dz) from p: 1 */
static int wallAhead(const float p[3], float dx, float dz, float d) {
    f32 hx, hy, hz, nx, ny, nz;
    f32 dist = d;
    return hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, p[0], p[1], p[2], dx, 0.0f, dz) != NULL;
}

/* the floor under p (its height), else fallback */
static float floorUnder(const float p[3], float fallback) {
    f32 hx, hy, hz, nx, ny, nz;
    f32 dist = 400.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, p[0], p[1] + 10.0f, p[2], 0.0f, -1.0f, 0.0f) !=
        NULL) {
        return hy;
    }
    return fallback;
}

static void setPartyPos(PixlField* f, const float p[3]) {
    f->party->position.x = p[0];
    f->party->position.y = p[1];
    f->party->position.z = p[2];
}

static void heldFollow(const float hand[3]) {
    if (sNpc != NULL) {
        sNpc->position.x = hand[0];
        sNpc->position.y = hand[1] + 6.0f;
        sNpc->position.z = hand[2] + 1.0f;
    }
    if (sItem != NULL) {
        itemSetPosition(sItem, hand[0], hand[1] + 4.0f, hand[2] + 1.0f);
    }
    if (sBlockFx >= 0) {
        const float b[3] = {hand[0], hand[1] + 4.0f, hand[2] + 1.0f};
        pixlFxModelMove(sBlockFx, b);
    }
}

/* the foe goes back to being itself (never once a battle took it) */
static void npcRelease(const float at[3]) {
    if (sNpc == NULL) {
        return;
    }
    if (!sStruck) {
        sNpc->flags = (sNpc->flags & ~NPC_FLAG_INTANGIBLE) | (sNpcFlags & NPC_FLAG_INTANGIBLE);
        if (at != NULL) {
            sNpc->position.x = at[0];
            sNpc->position.y = at[1];
            sNpc->position.z = at[2];
        }
        npcStartForOneEvent(sNpc);
    }
    sNpc = NULL;
}

static const char* gripHold(void) {
    return sBlockFx >= 0 ? "A_2C" : sItem != NULL ? "A_2B" : "A_2A";
}
static const char* gripThrow(void) {
    return sBlockFx >= 0 ? "A_4C" : sItem != NULL ? "A_4B" : "A_4A";
}

static void headPos(const PixlField* f, float out[3]) {
    out[0] = f->mario->position.x;
    out[1] = f->mario->position.y + TH_HEAD_Y;
    out[2] = f->mario->position.z + 2.0f;
}

static void enter(PixlField* f, int step) {
    f->step = step;
    f->iwork[1] = 0;
}

static int thoreauStart(PixlField* f) {
    float p[3];
    float dir;
    if (marioChkJump()) {
        return 0; /* on the ground only: the buzzer */
    }
    sNpc = NULL;
    sItem = NULL;
    sGate = NULL;
    sBlockFx = -1;
    sStruck = 0;
    dir = toMovedir(f->mario->displayDirectionTarget);
    f->work[0] = 0.0f; /* (dx, dz): the facing */
    f->work[1] = 0.0f;
    movePos(&f->work[0], &f->work[1], 1.0f, dir);
    f->work[2] = 0.0f; /* how far out */
    sAim = NULL;
    {
        size_t i;
        for (i = 0; i < sizeof(kGates) / sizeof(kGates[0]) && sAim == NULL; i++) {
            const float probe[3] = {f->mario->position.x, kGates[i].y, f->mario->position.z};
            const PixlGate* g = pixlGateNear(PIXL_GATE_GRAB, probe, TH_REACH_MAX + 10.0f);
            if (g != NULL && (g->x - probe[0]) * f->work[0] + (g->z - probe[2]) * f->work[1] > 0.0f) {
                sAim = g; /* (ahead of Mario) */
            }
        }
    }
    f->iwork[0] = TH_GOT_NONE;
    f->iwork[1] = 0; /* frames in the step */
    p[0] = f->mario->position.x + TH_REACH_START * f->work[0];
    p[1] = f->mario->position.y + TH_HAND_Y;
    p[2] = f->mario->position.z + TH_REACH_START * f->work[1];
    setPartyPos(f, p);
    f->party->displayDirection = f->mario->displayDirectionTarget;
    enter(f, TH_REACH);
    pixlFieldAnim(f, "A_1", 0);
    pixlSfx("SFX_F_NAGE_FIRLING1", "SFX_ENM_JUGEM_THROW1");
    pixlLog(PIXL_THOREAU, "reach");
    return 1;
}

static int thoreauFrame(PixlField* f) {
    float hand[3];
    hand[0] = f->party->position.x;
    hand[1] = f->party->position.y;
    hand[2] = f->party->position.z;
    f->iwork[1]++;
    switch (f->step) {
        case TH_REACH: {
            const PixlGate* g;
            NpcEntry* n;
            ItemEntry* it;
            if (f->iwork[1] == 12) { /* A_1 done: on with the run loop, leaning in */
                pixlFieldAnim(f, "R_1", 1);
                pixlFieldFx(f, PIXL_FX_TILT_FWD);
            }
            if (sAim != NULL) { /* straight to the block, over the ledge's edge */
                const float to[3] = {sAim->x, sAim->y + 10.0f, sAim->z};
                float d[3], len;
                d[0] = to[0] - hand[0];
                d[1] = to[1] - hand[1];
                d[2] = to[2] - hand[2];
                len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
                if (len > TH_REACH_SPEED) {
                    hand[0] += d[0] / len * TH_REACH_SPEED;
                    hand[1] += d[1] / len * TH_REACH_SPEED;
                    hand[2] += d[2] / len * TH_REACH_SPEED;
                    setPartyPos(f, hand);
                    break;
                }
                {
                    const float b[3] = {sAim->x, sAim->y, sAim->z};
                    sGate = sAim;
                    sAim = NULL;
                    setPartyPos(f, to);
                    pixlGateHide(sGate, 1);
                    sBlockFx = pixlFxModel("MOBJ_nage_block", "Z_1", b, sGate->scale > 0.0f ? sGate->scale : 1.0f,
                                           sGate->rotY);
                    pixlFxModelKeep(sBlockFx);
                    f->iwork[0] = TH_GOT_BLOCK;
                    pixlLog(PIXL_THOREAU, "caught block (gate %d in %s)", (int)sGate->bit, sGate->map);
                    pixlFieldFx(f, PIXL_FX_NONE);
                    pixlFieldAnim(f, "A_3A", 0);
                    pixlSfx("SFX_P_MARIO_CATCH_NPC1", "SFX_FLD_NPC_LANDING1");
                    enter(f, TH_CATCH);
                }
                break;
            }
            if (wallAhead(hand, f->work[0], f->work[1], TH_REACH_SPEED + 4.0f) || TH_REACH_START + f->work[2] >= TH_REACH_MAX) {
                /* the hand stopped by a ledge's face or at its reach: what Koops' shell would still get there (an
                   item up on the ledge, a switch past its lip) comes as the shell's would (hei_01's Star Piece) */
                if (pixlEmitShellReach()) {
                    f->iwork[0] = TH_GOT_SWITCH;
                    pixlLog(PIXL_THOREAU, "caught what Koops' shell would");
                    pixlFieldFx(f, PIXL_FX_NONE);
                    pixlFieldAnim(f, "A_3A", 0);
                    pixlSfx("SFX_P_MARIO_CATCH_NPC1", "SFX_FLD_NPC_LANDING1");
                    enter(f, TH_CATCH);
                    break;
                }
                pixlLog(PIXL_THOREAU, "caught nothing");
                pixlFieldFx(f, PIXL_FX_NONE);
                pixlFieldAnim(f, "A_3A", 0);
                enter(f, TH_CATCH);
                break;
            }
            hand[0] += TH_REACH_SPEED * f->work[0];
            hand[2] += TH_REACH_SPEED * f->work[1];
            hand[1] = floorUnder(hand, f->mario->position.y) + TH_HAND_Y;
            f->work[2] += TH_REACH_SPEED;
            setPartyPos(f, hand);
            /* the host contract: what Koops' shell would hit here (switches, blocks, items out of reach) */
            if (pixlEmitShellHit(hand, 18.0f)) {
                f->iwork[0] = TH_GOT_SWITCH;
                pixlLog(PIXL_THOREAU, "caught switch");
            } else if ((g = pixlGateNear(PIXL_GATE_GRAB, hand, 24.0f)) != NULL) {
                const float b[3] = {g->x, g->y, g->z};
                sGate = g;
                pixlGateHide(g, 1);
                sBlockFx = pixlFxModel("MOBJ_nage_block", "Z_1", b, g->scale > 0.0f ? g->scale : 1.0f, g->rotY);
                pixlFxModelKeep(sBlockFx);
                f->iwork[0] = TH_GOT_BLOCK;
                pixlLog(PIXL_THOREAU, "caught block (gate %d in %s)", (int)g->bit, g->map);
            } else if ((n = npcAt(hand, NULL)) != NULL) {
                sNpc = n;
                sNpcFlags = n->flags;
                npcStopForOneEvent(n);
                n->flags |= NPC_FLAG_INTANGIBLE;
                f->iwork[0] = TH_GOT_NPC;
                pixlLog(PIXL_THOREAU, "caught npc %s", n->description);
            } else if ((it = itemHitCheck(hand[0], hand[1], hand[2], 20.0f)) != NULL) {
                sItem = it;
                f->iwork[0] = TH_GOT_ITEM;
                pixlLog(PIXL_THOREAU, "caught item %d", (int)it->itemId);
            } else {
                break;
            }
            pixlFieldFx(f, PIXL_FX_NONE);
            pixlFieldAnim(f, "A_3A", 0);
            pixlSfx("SFX_P_MARIO_CATCH_NPC1", "SFX_FLD_NPC_LANDING1");
            enter(f, TH_CATCH);
            break;
        }
        case TH_CATCH:
            heldFollow(hand);
            if (f->iwork[1] >= 10) {
                pixlFieldAnim(f, f->iwork[0] == TH_GOT_NONE || f->iwork[0] == TH_GOT_SWITCH ? "R_1" : gripHold(), 1);
                enter(f, TH_RETURN);
            }
            break;
        case TH_RETURN: {
            float to[3], d[3], len;
            headPos(f, to);
            d[0] = to[0] - hand[0];
            d[1] = to[1] - hand[1];
            d[2] = to[2] - hand[2];
            len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
            if (len > TH_RETURN_SPEED) {
                hand[0] += d[0] / len * TH_RETURN_SPEED;
                hand[1] += d[1] / len * TH_RETURN_SPEED;
                hand[2] += d[2] / len * TH_RETURN_SPEED;
                setPartyPos(f, hand);
                heldFollow(hand);
                break;
            }
            setPartyPos(f, to);
            if (f->iwork[0] == TH_GOT_ITEM && sItem != NULL) {
                itemSetPosition(sItem, f->mario->position.x, f->mario->position.y, f->mario->position.z);
                itemForceGet(sItem);
                pixlLog(PIXL_THOREAU, "brought item back");
                sItem = NULL;
                return PIXL_DONE;
            }
            if (f->iwork[0] == TH_GOT_NPC || f->iwork[0] == TH_GOT_BLOCK) {
                pixlStateSet(PIXL_STATE_HOLD, 1);
                pixlLog(PIXL_THOREAU, "holding %s", f->iwork[0] == TH_GOT_NPC ? "npc" : "block");
                enter(f, TH_HOLD);
                break;
            }
            return PIXL_DONE;
        }
        case TH_HOLD:
            headPos(f, hand);
            setPartyPos(f, hand);
            f->party->displayDirection = f->mario->displayDirectionTarget;
            heldFollow(hand);
            if (pixlPadPressed() & PAD_BUTTON_X) {
                pixlFieldFx(f, PIXL_FX_NONE);
                pixlFieldAnim(f, gripThrow(), 0);
                pixlSfx("SFX_P_MARIO_THROW_NPC1", "SFX_ENM_JUGEM_THROW2");
                enter(f, TH_THROW);
                break;
            }
            if (f->iwork[0] == TH_GOT_NPC && f->iwork[1] >= TH_HOLD_MAX) { /* it wriggles free */
                float at[3];
                at[0] = f->mario->position.x;
                at[2] = f->mario->position.z;
                movePos(&at[0], &at[2], 24.0f, toMovedir(f->mario->displayDirectionTarget));
                at[1] = f->mario->position.y;
                npcRelease(at);
                pixlLog(PIXL_THOREAU, "wriggled free");
                return PIXL_DONE;
            }
            if (f->iwork[1] % 60 == 59) { /* a squeeze as it wriggles */
                pixlFieldAnim(f, f->iwork[0] == TH_GOT_BLOCK ? "A_3C" : "A_3B", 0);
                pixlFieldFx(f, PIXL_FX_SHAKE);
            } else if (f->iwork[1] % 60 == 11) {
                pixlFieldFx(f, PIXL_FX_NONE);
                pixlFieldAnim(f, gripHold(), 1);
            }
            break;
        case TH_THROW:
            headPos(f, hand);
            setPartyPos(f, hand);
            heldFollow(hand);
            if (f->iwork[1] >= 10) { /* A_4x frame 10: the fingers open */
                const float dir = toMovedir(f->mario->displayDirectionTarget);
                sThing[0] = hand[0];
                sThing[1] = hand[1] + 4.0f;
                sThing[2] = hand[2];
                sVel[0] = 0.0f;
                sVel[2] = 0.0f;
                movePos(&sVel[0], &sVel[2], TH_THROW_SPEED, dir);
                sVel[1] = TH_THROW_UP;
                sFloorY = f->mario->position.y;
                pixlStateSet(PIXL_STATE_HOLD, 0);
                pixlLog(PIXL_THOREAU, "threw %s", f->iwork[0] == TH_GOT_NPC ? "npc" : "block");
                enter(f, TH_FLY);
            }
            break;
        case TH_FLY: {
            int landed = 0;
            if (f->iwork[1] == 10) {
                pixlFieldAnim(f, "S_1", 1);
            }
            sThing[0] += sVel[0];
            sThing[1] += sVel[1];
            sThing[2] += sVel[2];
            sVel[1] -= TH_GRAVITY;
            pixlEmitShellHit(sThing, 20.0f); /* a thrown thing hits switches, as in SPM */
            if (wallAhead(sThing, sVel[0] / TH_THROW_SPEED, sVel[2] / TH_THROW_SPEED, TH_THROW_SPEED)) {
                sVel[0] = sVel[2] = 0.0f; /* off the wall, straight down */
            }
            if (sVel[1] < 0.0f) {
                const float fl = floorUnder(sThing, sFloorY);
                if (sThing[1] <= fl) {
                    sThing[1] = fl;
                    landed = 1;
                }
            }
            if (sNpc != NULL) {
                NpcEntry* other = npcAt(sThing, sNpc);
                sNpc->position.x = sThing[0];
                sNpc->position.y = sThing[1];
                sNpc->position.z = sThing[2];
                if (other != NULL || landed || f->iwork[1] > 120) {
                    NpcEntry* n = sNpc;
                    n->flags = (n->flags & ~NPC_FLAG_INTANGIBLE) | (sNpcFlags & NPC_FLAG_INTANGIBLE);
                    npcStartForOneEvent(n);
                    sNpc = NULL;
                    pixlLog(PIXL_THOREAU, "hit %s: first strike", other != NULL ? other->description : "the floor");
                    sStruck = pixlFirstStrike(n, &sWeaponFieldThrow) ? 1 : 0;
                    return PIXL_DONE;
                }
            } else if (sBlockFx >= 0) {
                pixlFxModelMove(sBlockFx, sThing);
                if (landed || f->iwork[1] > 120) {
                    pixlFxModelEnd(sBlockFx);
                    sBlockFx = -1;
                    pixlFxModel("EFF_block", NULL, sThing, 1.0f, 0.0f);
                    pixlSfxAt(NULL, "SFX_OFF_WALL_BREAK1", sThing);
                    if (sGate != NULL) {
                        pixlGateReward(sGate, sThing);
                        pixlLog(PIXL_THOREAU, "block landed at %.0f %.0f %.0f", sThing[0], sThing[1], sThing[2]);
                    }
                    sGate = NULL;
                    return PIXL_DONE;
                }
            } else {
                return PIXL_DONE;
            }
            break;
        }
        default:
            return PIXL_DONE;
    }
    return PIXL_RUN;
}

static void thoreauEnd(PixlField* f) {
    if (sNpc != NULL) { /* cut while holding or throwing: it drops where it is */
        float at[3];
        at[0] = sNpc->position.x;
        at[1] = sNpc->position.y;
        at[2] = sNpc->position.z;
        at[1] = floorUnder(at, f->mario->position.y);
        npcRelease(at);
    }
    if (sItem != NULL) {
        itemSetPosition(sItem, f->mario->position.x, f->mario->position.y, f->mario->position.z);
        sItem = NULL;
    }
    if (sBlockFx >= 0) {
        pixlFxModelEnd(sBlockFx);
        sBlockFx = -1;
    }
    if (sGate != NULL) { /* never landed: the block is back on its ledge, unsolved */
        pixlGateHide(sGate, 0);
        sGate = NULL;
    }
    pixlStateSet(PIXL_STATE_HOLD, 0);
    pixlFieldFx(f, PIXL_FX_NONE);
    pixlFieldAnim(f, NULL, 0);
}

/* ================================================================ battle */

#define TH_TARGET_ONE                                                                                         \
    TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |             \
        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE
#define TH_WEAPON_COMMON                                                                                      \
    .baseAccuracy = 100, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 5,                \
    .bingoSlotChance = 100, .reserved_1B = 50, .hpDamageFn = weaponGetPowerFromPartyAttackLv,                 \
    .element = ELEMENT_NORMAL, .acLevel = 3, .reserved_6F = 2
#define TH_RESIST                                                                                             \
    COUNTER_RESIST_ELECTRIC | COUNTER_RESIST_ICY | COUNTER_RESIST_POISON | COUNTER_RESIST_PAYBACK |           \
        COUNTER_RESIST_HOLD_FAST

/* the foe slips out of his fingers (a missed command): 1 */
static BattleWeapon sWeaponSlip = {
    .name = "pixl_thoreau_grab", .description = "pixl_thoreau_grab_desc", TH_WEAPON_COMMON,
    .hpDamageWork = {1, 1, 1, 1, 1, 1, 0, 0},
    .targetClassFlags = TH_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
};

/* too heavy to lift (bosses, giants): a slap, 2 / 3 / 4 */
static BattleWeapon sWeaponSlap = {
    .name = "pixl_thoreau_grab", .description = "pixl_thoreau_grab_desc", TH_WEAPON_COMMON,
    .hpDamageWork = {1, 2, 2, 3, 3, 4, 0, 0},
    .targetClassFlags = TH_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
};

static BattleUnit* unitArg(EventEntry* event, EvtWord arg) {
    return BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, arg)));
}

/* thoreauHeavy(unit, out): 1 if he can't lift it (Gulp's own rule: a swallow rate of -1: bosses, giants) */
static USER_FUNC(thoreauHeavy) {
    const BattleUnit* u = unitArg(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], u == NULL || u->swallowRate < 0 ? 1 : 0);
    return EVT_RETURN_DONE;
}

/* thoreauBehind(unit, out): the living foe behind unit (further from Mario's side, the nearest), -1 none */
static USER_FUNC(thoreauBehind) {
    BattleWork* wp = _battleWorkPointer;
    const BattleUnit* t = unitArg(event, event->args[0]);
    s32 best = -1;
    f32 bestDx = 1.0e9f;
    s32 i;
    (void)isFirstCall;
    if (t != NULL) {
        const f32 side = t->alliance == 1 ? 1.0f : -1.0f;
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            const BattleUnit* u = wp->units[i];
            f32 dx;
            if (u == NULL || u == t || u->alliance != t->alliance || u->currentHp <= 0) {
                continue;
            }
            if (u->attributeFlags & (UNIT_ATTR_CEILING | UNIT_ATTR_NOT_SAMPLED_AS_TARGET | UNIT_ATTR_INTANGIBLE |
                                     UNIT_ATTR_HIDDEN | UNIT_ATTR_VEILED)) {
                continue;
            }
            dx = (u->position.x - t->position.x) * side;
            if (dx > 0.0f && dx < bestDx) {
                bestDx = dx;
                best = i;
            }
        }
    }
    evtSetValue(event, event->args[1], best);
    return EVT_RETURN_DONE;
}

/* thoreauFlingOk(unit, level, out): 1 if Big Fling throws it out of the battle (not a heavy one; HP at or under
   5 + 2 x the command's level 0..2) */
static USER_FUNC(thoreauFlingOk) {
    const BattleUnit* u = unitArg(event, event->args[0]);
    const s32 lv = evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    evtSetValue(event, event->args[2], u != NULL && u->swallowRate >= 0 && u->currentHp <= 5 + 2 * lv ? 1 : 0);
    return EVT_RETURN_DONE;
}

/* thoreauBlock(op, x, y, z): his throw block in battle: 0 shows it at xyz, 1 moves it, 2 shatters it there */
static int sBtlBlock = -1;
static USER_FUNC(thoreauBlock) {
    const s32 op = evtGetValue(event, event->args[0]);
    float p[3];
    (void)isFirstCall;
    p[0] = evtGetFloat(event, event->args[1]);
    p[1] = evtGetFloat(event, event->args[2]);
    p[2] = evtGetFloat(event, event->args[3]);
    if (op == 0) {
        if (sBtlBlock >= 0) {
            pixlFxModelEnd(sBtlBlock);
        }
        sBtlBlock = pixlFxModel("MOBJ_nage_block", "Z_1", p, 1.0f, 0.0f);
        pixlFxModelKeep(sBtlBlock);
    } else if (op == 1) {
        if (sBtlBlock >= 0) {
            pixlFxModelMove(sBtlBlock, p);
        }
    } else {
        if (sBtlBlock >= 0) {
            pixlFxModelEnd(sBtlBlock);
            sBtlBlock = -1;
        }
        pixlFxModel("EFF_block", NULL, p, 1.0f, 0.0f);
        pixlSfxAt(NULL, "SFX_OFF_WALL_BREAK1", p);
    }
    return EVT_RETURN_DONE;
}

/* --- the shared beats of his scripts */

/* the target (LW(3), LW(4)), the weapon (LW(12)), declared, paid; the host's pose parked (never drawn) */
#define TH_BEGIN(declare)                                                                                     \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare CALL(btlevtcmd_WaitGuardMove)                                                                     \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)                                                       \
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("PNK_S_1"))
#define TH_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define TH_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)

#define TH_FACE_TARGET                                                                                        \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))                       \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
#define TH_CAM_TARGET                                                                                         \
    CALL(evt_btl_camera_set_mode, 0, 11)                                                                      \
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))                              \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_zoom, 0, 250)

/* fly (he floats) to just in front of the target */
#define TH_FLY_TO_TARGET(frames)                                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)                                                           \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)                                                          \
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))                                                        \
    CALL(btlevtcmd_GetWidth, LW(3), LW(5))                                                                    \
    DIVIDE(LW(5), 2)                                                                                          \
    ADD(LW(5), 12)                                                                                            \
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), LW(5))                                             \
    ADD(LW(2), 2)                                                                                             \
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), frames, 0, 0, 0, -1)                     \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    TH_FACE_TARGET

/* a dodged hit's reaction (LW(5): the pre-check's result) */
#define TH_AVOID                                                                                              \
    IF_INT_EQUAL(LW(5), 3)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 38)                                                                 \
    END_IF                                                                                                    \
    IF_INT_EQUAL(LW(5), 6)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 39)                                                                 \
    END_IF                                                                                                    \
    IF_INT_EQUAL(LW(5), 2)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 40)                                                                 \
    END_IF

/* the rating sign and the audience (LW(3), LW(4): the target; LW(12): the weapon) */
#define TH_RATING                                                                                             \
    CALL(btlevtcmd_GetResultAC, LW(0))                                                                        \
    IF_BITS_SET(LW(0), 2)                                                                                     \
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))                                                     \
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                          \
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))                                           \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))                                                \
    ELSE                                                                                                      \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)                                                   \
    END_IF

/* home, then the end */
#define TH_END                                                                                                \
    LABEL(90)                                                                                                 \
    CALL(pixlBtlReleaseHeld)                                                                                  \
    CALL(btlevtcmd_StopAC)                                                                                    \
    CALL(evt_audience_ap_recovery)                                                                            \
    CALL(btlevtcmd_InviteApInfoReport)                                                                        \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                       \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)                                                           \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 24, 0, 0, 0, -1)                         \
    LABEL(99)                                                                                                 \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)                                      \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN

/* the action commands (TTYD's own; every one is pad, keys, mouse and touch already) */
/* Gulp's: hold, let go when the light comes on (Yoshi's Gulp, the same numbers) */
#define TH_AC_GULP                                                                                            \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(15))                                                          \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(15))                                                    \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(0), 160)                                                                                 \
        SET_VALUE(LW(1), 40)                                                                                  \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(0), 140)                                                                                 \
        SET_VALUE(LW(1), 30)                                                                                  \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 120)                                                                                 \
        SET_VALUE(LW(1), 25)                                                                                  \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 100)                                                                                 \
        SET_VALUE(LW(1), 20)                                                                                  \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 80)                                                                                  \
        SET_VALUE(LW(1), 10)                                                                                  \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(0), 50)                                                                                  \
        SET_VALUE(LW(1), 5)                                                                                   \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 30)                                                                                  \
        SET_VALUE(LW(1), 2)                                                                                   \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 3, LW(0), LW(1), 0, 100, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)             \
    CALL(btlevtcmd_AcSetFlag, 15)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 15, 1, 0)
/* a timed press (Headbonk's); its window: TH_AC_TIMED_WINDOW once the move is there */
#define TH_AC_TIMED                                                                                           \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
#define TH_AC_TIMED_WINDOW                                                                                    \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                                                                       \
    CALL(btlevtcmd_ResultAC)
/* hold the stick left, let go when the light comes on (Shell Toss's) */
#define TH_AC_HOLD_LEFT                                                                                       \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(0), 360)                                                                                 \
        SET_VALUE(LW(1), 100)                                                                                 \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(0), 280)                                                                                 \
        SET_VALUE(LW(1), 150)                                                                                 \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 240)                                                                                 \
        SET_VALUE(LW(1), 200)                                                                                 \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 250)                                                                                 \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 360)                                                                                 \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 600)                                                                                 \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 960)                                                                                 \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 2, LW(0), 0, 1, LW(1), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)               \
    CALL(btlevtcmd_AcSetFlag, 3)                                                                              \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 19, 1, 60)
/* mash A to fill the gauge (Bob-ombast's numbers, as the PM64 partners use it); AcGetOutputParam 1: how full */
#define TH_AC_MASH                                                                                            \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(0), 300)                                                                                 \
        SET_VALUE(LW(1), 20)                                                                                  \
        SET_VALUE(LW(2), 20)                                                                                  \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(0), 270)                                                                                 \
        SET_VALUE(LW(1), 18)                                                                                  \
        SET_VALUE(LW(2), 22)                                                                                  \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 255)                                                                                 \
        SET_VALUE(LW(1), 17)                                                                                  \
        SET_VALUE(LW(2), 23)                                                                                  \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 225)                                                                                 \
        SET_VALUE(LW(1), 16)                                                                                  \
        SET_VALUE(LW(2), 24)                                                                                  \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 210)                                                                                 \
        SET_VALUE(LW(1), 15)                                                                                  \
        SET_VALUE(LW(2), 26)                                                                                  \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(0), 180)                                                                                 \
        SET_VALUE(LW(1), 14)                                                                                  \
        SET_VALUE(LW(2), 28)                                                                                  \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 150)                                                                                 \
        SET_VALUE(LW(1), 13)                                                                                  \
        SET_VALUE(LW(2), 28)                                                                                  \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 1, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)                           \
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)                                                         \
    CALL(btlevtcmd_AcSetFlag, 64)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)

/* a held foe thrown: the foe is what hits (the one it lands on, and itself), never his hand, so no spikes or flames
 * answer him (a counter cut the move with the foe still held: the battle waited on it for good, pv2_r3) */
static BattleWeapon sWeaponThrownFoe;

/* --- slot 0: Grab Throw (Gulp's mechanics: hold, let go in the light; the foe thrown into the one behind) */
static EVT_BEGIN(sGrabThrowEvt)
    TH_BEGIN(TH_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("grab"))
    TH_AC_GULP
    CALL(evt_btl_camera_set_mode, 0, 10)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, BTL_UNIT_NONE, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3B"), 0) /* (flexing his fingers) */
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    LABEL(5)
    CALL(btlevtcmd_AcGetOutputParam, 0, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        WAIT_FRAMES(1)
        GOTO(5)
    END_IF
    TH_CAM_TARGET
    TH_FLY_TO_TARGET(18)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0) /* the reach: the hand turns over */
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_JUGEM_THROW1"))
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 5) /* spikes or fire: it hurts him (its counter) */
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("grab: it hurt"))
        GOTO(90)
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 1) /* dodged: the hand closes on air */
        TH_AVOID
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3A"), 0)
        CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_2"), 1)
        WAIT_FRAMES(30)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(90)
    END_IF
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_CLEAR(LW(0), 2) /* missed: it slips out of his fingers */
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3A"), 0)
        CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponSlip), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_4A"), 0)
        CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("grab: slipped"))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(90)
    END_IF
    CALL(thoreauHeavy, LW(3), LW(7))
    IF_INT_EQUAL(LW(7), 1) /* too heavy: he strains, then slaps */
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("too heavy"))
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3C"), 0)
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
        WAIT_FRAMES(30)
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_4C"), 0)
        WAIT_FRAMES(8)
        CALL(evt_btl_camera_shake_h, 0, 2, 0, 12, 13)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponSlap), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        TH_RATING
        GOTO(90)
    END_IF
    /* the grab: he lifts it over himself */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3A"), 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_FLD_NPC_LANDING1"))
    CALL(btlevtcmd_DamageDirect, LW(3), LW(4), 0, 0, 2, 1)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    ADD(LW(1), 24)
    CALL(btlevtcmd_DivePosition, LW(3), LW(0), LW(1), LW(2), 8, 0, 0, 0, -1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2C"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    WAIT_FRAMES(20)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    /* the throw: into the foe behind, else down where it stood */
    CALL(thoreauBehind, LW(3), LW(10))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_4A"), 0)
    WAIT_FRAMES(10)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_JUGEM_THROW2"))
    CALL(btlevtcmd_JumpSetting, LW(3), 18, FLOAT(0.0f), FLOAT(0.8f))
    IF_INT_NOT_EQUAL(LW(10), -1)
        CALL(btlevtcmd_GetPos, LW(10), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_JumpPosition, LW(3), LW(0), LW(1), LW(2), 18, -1)
        CALL(evt_btl_camera_shake_h, 0, 2, 0, 12, 13)
        CALL(btlevtcmd_GetBodyId, LW(10), LW(11))
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(10), LW(11), PTR(&sWeaponThrownFoe), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("throw hit 2"))
    ELSE
        CALL(btlevtcmd_GetHomePos, LW(3), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_JumpPosition, LW(3), LW(0), LW(1), LW(2), 18, -1)
        CALL(evt_btl_camera_shake_h, 0, 2, 0, 12, 13)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("throw hit 1"))
    END_IF
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponThrownFoe), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    TH_RATING
    /* the thrown foe back to its place */
    CALL(btlevtcmd_GetHomePos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpSetting, LW(3), 14, FLOAT(0.0f), FLOAT(0.8f))
    CALL(btlevtcmd_JumpPosition, LW(3), LW(0), LW(1), LW(2), 14, -1)
    TH_END
EVT_END()

/* the field throw's first strike (sWeaponFieldThrow: 1, dizzy): the hand out to the struck foe and the slam, no
   command (it had no script: pixlFirstStrike refused it, so a thrown foe never started a battle) */
static EVT_BEGIN(sFieldThrowEvt)
    TH_BEGIN(TH_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("first strike"))
    TH_CAM_TARGET
    TH_FLY_TO_TARGET(18)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_JUGEM_THROW1"))
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_4A"), 0)
    WAIT_FRAMES(8)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_JUGEM_THROW2"))
    CALL(evt_btl_camera_shake_h, 0, 2, 0, 12, 13)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    WAIT_FRAMES(12)
    TH_END
EVT_END()

/* --- slot 1: Air Grab (a flying foe slammed to the ground; a timed press as the hand closes) */
static EVT_BEGIN(sAirGrabEvt)
    TH_BEGIN(TH_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("air grab"))
    TH_AC_TIMED
    TH_CAM_TARGET
    CALL(btlevtcmd_StartAC, 1)
    TH_FLY_TO_TARGET(20)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_JUGEM_THROW1"))
    WAIT_FRAMES(6)
    TH_AC_TIMED_WINDOW
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3A"), 0)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 5)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        GOTO(90)
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 1)
        TH_AVOID
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_2"), 1)
        WAIT_FRAMES(30)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(90)
    END_IF
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_CLEAR(LW(0), 2)
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_4B"), 0)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponSlip), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(90)
    END_IF
    /* the slam: the hand rolls over downwards */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_4A"), 0)
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, FLOAT(0.0f), FLOAT(0.0f), FLOAT(90.0f), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), FLOAT(0.0f), FLOAT(0.0f), FLOAT(0.0f))
    WAIT_FRAMES(8)
    CALL(evt_btl_camera_shake_h, 0, 3, 0, 14, 13)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_FLD_NPC_LANDING1"))
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("air grab: slammed"))
    TH_RATING
    TH_END
EVT_END()

/* --- slot 2: Block Toss (an SPM throw block hurled down the row of foes on the ground; Shell Toss's command) */
static EVT_BEGIN(sBlockTossEvt)
    TH_BEGIN(TH_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("block toss"))
    CALL(evt_btl_camera_set_mode, 0, 0)
    TH_AC_HOLD_LEFT
    /* the block rises in front of him while he strains (A_3C) */
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(6), 20)
    CALL(thoreauBlock, 0, LW(6), LW(7), LW(8))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3C"), 0)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    /* while the stick is held the block rises over him */
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        SET_VALUE(LW(9), 0)
        LOOP(10000)
            CALL(btlevtcmd_AcGetOutputParam, 0, LW(0))
            IF_INT_NOT_EQUAL(LW(0), 0)
                IF_INT_LESS(LW(9), 30)
                    ADD(LW(9), 1)
                    ADD(LW(7), 1)
                    CALL(thoreauBlock, 1, LW(6), LW(7), LW(8))
                    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
                END_IF
            END_IF
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(15))
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_4C"), 0)
    WAIT_FRAMES(10)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_JUGEM_THROW2"))
    /* down the row: every foe on the ground, front to back */
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(6), LW(7), LW(8))
    ADD(LW(7), 30)
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(20)
    END_IF
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    ADD(LW(1), 10)
    SET_VALUE(LW(9), 0)
    LOOP(8) /* the block's flight to it, 8 frames */
        ADD(LW(9), 1)
        SET_VALUE(LW(13), LW(0))
        SUBTRACT(LW(13), LW(6))
        MULTIPLY(LW(13), LW(9))
        DIVIDE(LW(13), 8)
        ADD(LW(13), LW(6))
        SET_VALUE(LW(14), LW(1))
        SUBTRACT(LW(14), LW(7))
        MULTIPLY(LW(14), LW(9))
        DIVIDE(LW(14), 8)
        ADD(LW(14), LW(7))
        CALL(thoreauBlock, 1, LW(13), LW(14), LW(2))
        WAIT_FRAMES(1)
    END_LOOP
    SET_VALUE(LW(6), LW(0))
    SET_VALUE(LW(7), LW(1))
    SET_VALUE(LW(8), LW(2))
    CALL(evt_btl_camera_shake_h, 0, 2, 0, 12, 13)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 1)
        CALL(btlevtcmd_GetResultAC, LW(0))
        IF_BITS_SET(LW(0), 2)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("block hit"))
    ELSE
        TH_AVOID
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(20)
    CALL(thoreauBlock, 2, LW(6), LW(7), LW(8))
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 0)
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    TH_END
EVT_END()

/* --- slot 3: Big Fling (he spins the front foe around and flings it away; mash to spin faster) */
static EVT_BEGIN(sBigFlingEvt)
    TH_BEGIN(TH_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("big fling"))
    TH_CAM_TARGET
    TH_FLY_TO_TARGET(18)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 5)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        GOTO(90)
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 1)
        TH_AVOID
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_2"), 1)
        WAIT_FRAMES(30)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(90)
    END_IF
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3A"), 0)
    CALL(btlevtcmd_DamageDirect, LW(3), LW(4), 0, 0, 2, 1)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    ADD(LW(1), 24)
    CALL(btlevtcmd_DivePosition, LW(3), LW(0), LW(1), LW(2), 8, 0, 0, 0, -1)
    /* the spin: mash; the foe goes round with him */
    TH_AC_MASH
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2C"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN)
    CALL(btlevtcmd_StartAC, 1)
    SET_VALUE(LW(9), 0)
    LOOP(90)
        ADD(LW(9), 12)
        CALL(btlevtcmd_SetRotate, LW(3), 0, LW(9), 0)
        CALL(btlevtcmd_AcGetOutputParam, 1, LW(0))
        IF_INT_GREATER_OR_EQUAL(LW(0), 60)
            CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
        END_IF
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_SetRotate, LW(3), 0, 0, 0)
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(8)) /* how full: 0..100 */
    DIVIDE(LW(8), 34)                           /* level 0..2 */
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_4C"), 0)
    WAIT_FRAMES(10)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_JUGEM_THROW2"))
    CALL(thoreauFlingOk, LW(3), LW(8), LW(7))
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_CLEAR(LW(0), 2)
        SET_VALUE(LW(7), 0)
    END_IF
    IF_INT_EQUAL(LW(7), 1)
        /* away it goes: off the stage, out of the battle (its Star Points kept, as Gulp's whole swallow) */
        CALL(btlevtcmd_GetStageSize, LW(0), EVT_NULLPTR, EVT_NULLPTR)
        CALL(btlevtcmd_GetPos, LW(3), LW(13), LW(1), LW(2))
        ADD(LW(1), 120)
        CALL(btlevtcmd_JumpSetting, LW(3), 30, FLOAT(0.0f), FLOAT(0.4f))
        CALL(btlevtcmd_JumpPosition, LW(3), LW(0), LW(1), LW(2), 30, -1)
        CALL(btlevtcmd_GetExp, LW(3), LW(0))
        CALL(btlevtcmd_StoreExp, LW(0))
        CALL(btlevtcmd_KillUnit, LW(3), 0)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("fling: away"))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 2)
    ELSE
        CALL(btlevtcmd_GetHomePos, LW(3), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_JumpSetting, LW(3), 20, FLOAT(0.0f), FLOAT(0.8f))
        CALL(btlevtcmd_JumpPosition, LW(3), LW(0), LW(1), LW(2), 20, -1)
        CALL(evt_btl_camera_shake_h, 0, 3, 0, 14, 13)
        CALL(btlevtcmd_GetResultAC, LW(0))
        IF_BITS_SET(LW(0), 2)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("fling: landed"))
        TH_RATING
    END_IF
    /* he's a little dizzy himself */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_2"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_WOBBLE)
    WAIT_FRAMES(30)
    TH_END
EVT_END()

/* the menu's weapons (name/description: the framework registers the tags; damage by the place's rank:
   {missed, good} x Normal, Super, Ultra). Icon: 0 until the Pixls' move icons exist. */
static BattleWeapon sWeaponGrabThrow = {
    .name = "pixl_thoreau_grab", .description = "pixl_thoreau_grab_desc", TH_WEAPON_COMMON,
    .baseFpCost = 0,
    .hpDamageWork = {1, 3, 2, 4, 2, 5, 0, 0},
    .targetClassFlags = TH_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_HAMMERLIKE | TARGET_PROP_FRONTMOST |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 6,
    .acHelpMsg = "pixl_ac_hold_r", /* (Gulp's) */
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_UNGUARDABLE,
    .counterResistFlags = TH_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sGrabThrowEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 10, 5, 0, 0, 0, 0, 0},
};

static BattleWeapon sWeaponThrownFoe = {
    .name = "pixl_thoreau_grab", .description = "pixl_thoreau_grab_desc", TH_WEAPON_COMMON,
    .hpDamageWork = {1, 3, 2, 4, 2, 5, 0, 0},
    .targetClassFlags = TH_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
};

static BattleWeapon sWeaponAirGrab = {
    .name = "pixl_thoreau_air", .description = "pixl_thoreau_air_desc", TH_WEAPON_COMMON,
    .baseFpCost = 2,
    .hpDamageWork = {1, 3, 1, 3, 2, 4, 0, 0},
    .targetClassFlags = TH_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_ONLY_AIRBORNE | TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .acHelpMsg = "pixl_ac_press", /* (Headbonk's timed press) */
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_GROUNDS_WINGED,
    .counterResistFlags = TH_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sAirGrabEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 10, 5, 0, 0, 0, 0, 0},
};

static BattleWeapon sWeaponBlockToss = {
    .name = "pixl_thoreau_block", .description = "pixl_thoreau_block_desc", TH_WEAPON_COMMON,
    .baseFpCost = 5,
    .hpDamageWork = {1, 2, 2, 3, 2, 3, 0, 0},
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |
                        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_MULTIPLE,
    .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .acHelpMsg = "pixl_ac_left_gauge", /* (Shell Toss's hold-left-and-release) */
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sBlockTossEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 10, 5, 0, 0, 0, 0, 0},
};

static BattleWeapon sWeaponBigFling = {
    .name = "pixl_thoreau_fling", .description = "pixl_thoreau_fling_desc", TH_WEAPON_COMMON,
    .baseFpCost = 6,
    .hpDamageWork = {3, 6, 3, 6, 4, 6, 0, 0},
    .targetClassFlags = TH_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_HAMMERLIKE | TARGET_PROP_FRONTMOST |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 6,
    .acHelpMsg = "pixl_ac_mash_a", /* (a mash) */
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_UNGUARDABLE,
    .counterResistFlags = TH_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sBigFlingEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 10, 5, 0, 0, 0, 0, 0},
};

/* ================================================================ his look: the host's kinds -> his animations */

/* Koops' place's poses by name first (unit_party_nokotarou.c's pose tables), then by kind letter */
static const PixlAnimMap kAnims[] = {
    {"PNK_D_1", "O_2", PIXL_FX_FLINCH}, /* hurt */
    {"PNK_D_2", "O_2", PIXL_FX_WOBBLE}, /* in peril / danger */
    {"PNK_D_3", "O_2", PIXL_FX_SHAKE},
    {"PNK_D_4", "O_2", PIXL_FX_FLINCH}, /* a failed escape */
    {"PNK_D_5", "Z_1", PIXL_FX_KO},     /* KO */
    {"PNK_X_1", "O_2", PIXL_FX_WOBBLE}, /* dizzy, confused */
    {"PNK_H_1", "O_2", PIXL_FX_WOBBLE}, /* (the place's flipped pose) */
    {"PNK_N_1", "N_1", PIXL_FX_SWAY},   /* asleep */
    {"PNK_N_2", "N_1", PIXL_FX_SWAY},
    {"PNK_G_1", "A_3B", 0},             /* guarding: a tight squeeze */
    {"PNK_G_2", "A_3B", 0},
    {"PNK_C_1", "S_1", PIXL_FX_BOB},    /* waiting for a command */
    {"PNK_I_1", "T_1", 0},              /* using an item */
    {"PNK_O_1", "A_4B", PIXL_FX_SPIN},  /* appeal: a flourish */
    {"PNK_K_2", "A_1", 0},              /* (the place's field ability pose, if any scene sets it) */
    {"S", "S_1", PIXL_FX_BOB},
    {"Z", "S_1", PIXL_FX_BOB},
    {"W", "W_1", 0},
    {"R", "R_1", 0},
    {"T", "T_1", 0},
    {"J", "R_1", 0},
    {"F", "R_1", 0},
    {"D", "O_2", PIXL_FX_FLINCH},
    {"N", "N_1", PIXL_FX_SWAY},
    {"Y", "A_4B", PIXL_FX_SPIN},        /* pleased, a win: a flourish */
    {"X", "A_4B", PIXL_FX_SPIN},        /* cheering */
    {"U", "A_2B", 0},                   /* holding something up: his grip */
    {"O", "O_2", 0},                    /* surprised */
    {"G", "A_3B", 0},
    {"A", "A_1", 0},
};

static void thoreauInit(void) {
    sWeaponFieldThrow.attackEvtScript = sFieldThrowEvt;
    pixlMsg("pixl_thoreau_hold", "Throw");
}

const PixlDef gPixl_thoreau = {
    .which = PIXL_THOREAU,
    .name = "thoreau",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = thoreauStart,
    .fieldFrame = thoreauFrame,
    .fieldEnd = thoreauEnd,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves =
        {
            {"pixl_thoreau_grab", "Grab Throw", "Grab the front enemy and throw it into the one behind it.",
             &sWeaponGrabThrow},
            {"pixl_thoreau_air", "Air Grab", "Grab a flying enemy and slam it to the ground.", &sWeaponAirGrab},
            {"pixl_thoreau_block", "Block Toss", "Hurl a heavy block down the line of enemies on the ground.",
             &sWeaponBlockToss},
            {"pixl_thoreau_fling", "Big Fling", "Spin the front enemy around and fling it out of the battle.",
             &sWeaponBigFling},
        },
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "Thoreau grabs foes and things, and throws them. A gentleman of the hand.",
    .fieldHelpEn = "Grab a foe, an item or a block; press again to throw it.",
    .init = thoreauInit,
    /* players 3 and 4: Mario holds what he grabs (PIXL_STATE_HOLD, his reach): from a companion, the buzzer */
    .companionOk = 0,
};
