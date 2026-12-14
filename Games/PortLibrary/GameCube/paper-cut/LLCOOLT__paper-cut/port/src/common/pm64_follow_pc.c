/* The Paper Mario 64 partners following Mario in the field (port/include/port/pm64.h).
 *
 * Each PM64 partner rides on its host's party entry (pm64_partner_pc.c's kWho): the host's follow runs as ever, and
 * the host's model is drawn as the PM64 partner. That gave each one its host's way of moving, not its own: Watt
 * walked the ground as Ms. Mowz (and stopped to sniff with Mowz's pose wherever Mowz finds something), Parakarry
 * walked as Yoshi, Sushie floated as Vivian, and Bow floated as Vivian with no lift or bob. Here each moves as PM64
 * moves it (src/world/partner/<name>.c: partner_walking_* for Goombario, Kooper, Bombette and Sushie;
 * partner_flying_* for Parakarry, Bow, Watt and Lakilester), through TTYD's own follow of that kind:
 *
 *   - Fliers follow with Flurrie's own follow (cloud_move: partyMoveFlyInit, partyFlyMain; party_motion.c's fly
 *     motions, her 30-unit stay distance, 8 in a door's walk, her off-screen and appear rules: portPm64FollowFlies).
 *   - Walkers follow with the walkers' (partyMoveWalk, 18-unit stay distance, steps, jumps and falls on the ground).
 *
 * Game state: only the entry's moveKind (0 walks, 1 flies) and which move function runs, both from the partner worn
 * (GSW, the same on every machine of an online session: portPm64PartnersActive), so the follow plays the same
 * everywhere. Cosmetic, read only by the draw (pm64_partner_pc.c's drawAs): a flier's height over its place and
 * Flurrie's bob (cloud_hover_main: 3 + 3 sin, 4.25 degrees a frame), eased in and out (Watt taken into Mario's hands,
 * a ride) and never in the entry, so nothing the game does reads it.
 *
 * Tests: $TTYD_PFOLLOW_LOG=1 checks the partner out each field frame and logs "[pfollow] <partner> ..." lines: its
 * distance to Mario in a band, no jump of its drawn place over PFOLLOW_POP units in a frame, the PM64 animation
 * against how it moves (walking or running while it moves, standing while it stands), its facing against where it
 * goes, and a flier's hover and bob; a "[pfollow] <partner> FAIL ..." line fails the row (pfollow_* scenarios). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port/pm64.h"
#include "port/players.h"
#include "port/superluigi.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_move.h"
#include "system.h"

/* how each PM64 partner moves (the decomp's world partner files) */
enum { KIND_HOST, KIND_WALK, KIND_FLY };
static const signed char kKind[PM64_PARTNER_COUNT] = {
    KIND_HOST,
    KIND_WALK, /* Goombario: partner_walking_* */
    KIND_WALK, /* Kooper */
    KIND_WALK, /* Bombette */
    KIND_FLY,  /* Parakarry: partner_flying_* (on Yoshi, a walker) */
    KIND_FLY,  /* Watt (on Ms. Mowz, a walker) */
    KIND_WALK, /* Sushie (on Vivian, a flier): swimming with Mario, Vivian's own follow (over the water) */
    KIND_FLY,  /* Lakilester (on Flurrie: hers as it is) */
    KIND_FLY,  /* Bow (on Vivian) */
};

/* A flier's height over its place (drawn only): TTYD's fliers keep 5 over Mario's feet (partyFlyAdjustY); PM64's
 * fly with their middle near Mario's head (partner_flying_follow_player: Mario's height + his collider's 37 less half
 * their own: Bow 26, Watt 24, Parakarry 37; on the way, 20 over the trail), so their sprites float that much higher.
 * Lakilester none: his cloud is under him and Flurrie's own bob (her dispOfs) is on him already. */
static const float kLift[PM64_PARTNER_COUNT] = {0.0f, 0.0f, 0.0f, 0.0f, 9.0f, 10.0f, 0.0f, 0.0f, 12.0f};
#define BOB_SPEED 4.25f /* degrees a frame (cloud_hover_init) */
#define LIFT_EASE 0.12f /* of the way a frame, in and out */

static const char* const kName[PM64_PARTNER_COUNT] = {"",    "Goombario", "Kooper",     "Bombette", "Parakarry",
                                                      "Watt", "Sushie",    "Lakilester", "Bow"};

/* the engine's own way: Flurrie and Vivian fly, unless a Luigi's partner who walks is worn there (Hayzee on
   Flurrie's: kuribo_init gives him moveKind 0, and this set it back to 1 each frame, so he floated at her height) */
static int hostFlies(int member) {
    return (member == PARTY_MEMBER_FLURRIE || member == PARTY_MEMBER_VIVIAN) && !portSlFriendWalks(member);
}

/* the PM64 partner worn on this entry (game state: the partner worn on its host), 0 none */
static int wornOn(const PartyEntry* party) {
    if (party == NULL || party->currentMemberId < PARTY_MEMBER_GOOMBELLA ||
        party->currentMemberId > PARTY_MEMBER_MS_MOWZ || gp == NULL || gp->inBattle) {
        return 0;
    }
    return portPm64PartnerOn(party->currentMemberId);
}

/* the moveKind the entry should have now: its PM64 partner's way, else its host's own (each *_init's) */
static int followOff(void) {
    static int sOff = -1;
    if (sOff < 0) {
        const char* v = getenv("TTYD_PFOLLOW_OFF"); /* tests: the hosts' own follow, as before (the rows' A/B) */
        sOff = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    return sOff;
}

static int wantKind(const PartyEntry* party, int p) {
    const int host = hostFlies(party->currentMemberId) ? 1 : 0;
    int k = p > 0 && !followOff() ? kKind[p] : KIND_HOST;
    if (p == PM64_PARTNER_SUSHIE && portPm64Swimming()) {
        k = KIND_HOST; /* (Mario on her back in deep water: she stays over it, under him) */
    }
    return k == KIND_WALK ? 0 : k == KIND_FLY ? 1 : host;
}

static int logOn(void) {
    static int sOn = -1;
    if (sOn < 0) {
        const char* v = getenv("TTYD_PFOLLOW_LOG");
        sOn = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    return sOn;
}

int portPm64FollowFlies(const void* p) {
    const PartyEntry* party = (const PartyEntry*)p;
    const int pm = wornOn(party);
    return pm > 0 && party->moveKind == 1 && kKind[pm] == KIND_FLY;
}

void portPm64PartyFrame(void* p) {
    PartyEntry* party = (PartyEntry*)p;
    const int pm = wornOn(party);
    int kind;
    if (party == NULL || party->currentMemberId < PARTY_MEMBER_GOOMBELLA ||
        party->currentMemberId > PARTY_MEMBER_MS_MOWZ || gp == NULL || gp->inBattle) {
        return;
    }
    kind = wantKind(party, pm);
    if (party->moveKind == kind) {
        return;
    }
    party->moveKind = (u8)kind;
    /* the follow set up again for the new way (as a run mode's first frame: partyWalkInit or partyMoveFlyInit) */
    if (party->runMode == 0 || party->runMode == 2) {
        party->trigFlags |= PARTY_TRIG_FLAG_CHG_RUN_MODE;
    }
    if (logOn()) {
        printf("[pfollow] %s: %s (on %d, run mode %d)\n", pm > 0 ? kName[pm] : "the host's own",
               kind ? "flies" : "walks", party->currentMemberId, party->runMode);
        fflush(stdout);
    }
}

/* Flurrie's follow (party_cloud.c cloud_move), her bob left to the draw (portPm64FollowHover) */
static void flyMove(PartyEntry* party) {
    if (party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
        party->flags &= ~PARTY_FLAG_IS_BEING_USED;
        partyMoveFlyInit(party, 1);
    }
    partyFlyMain(party);
    if (party->moveMode != 2) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_SMALL_HOSEI;
    }
}

int portPm64PartyMove(void* p) {
    PartyEntry* party = (PartyEntry*)p;
    const int pm = wornOn(party);
    if (pm == 0) {
        return 0;
    }
    if (party->moveKind == 1 && !hostFlies(party->currentMemberId)) {
        flyMove(party);
        if (pm == PM64_PARTNER_WATT) {
            portPm64WattFollow(party); /* (in Mario's hands: her place there) */
        }
        return 1;
    }
    if (party->moveKind == 0 && hostFlies(party->currentMemberId)) {
        partyMoveWalk(party);
        return 1;
    }
    return 0;
}

/* --- the hover (draw only) */

static struct {
    PartyEntry* party;
    char map[16];
    float lift, phase;
} sHover[PORT_PARTY_SLOTS];

static float hoverTarget(const PartyEntry* party, int pm) {
    if (pm <= 0 || party->moveKind != 1 || kKind[pm] != KIND_FLY || gp->inBattle) {
        return 0.0f;
    }
    if (pm == PM64_PARTNER_WATT && party == partyGetPtr(marioGetPartyId()) && portPm64WattHeld()) {
        return 0.0f; /* in Mario's hands */
    }
    if (pm == PM64_PARTNER_PARAKARRY && party == partyGetPtr(marioGetPartyId()) && party->runMode == 3) {
        return 0.0f; /* carrying Mario (drawn over him) */
    }
    return kLift[pm];
}

static void hoverStep(PartyEntry* party, int pm) {
    const int s = party->currentSlotId;
    float target;
    if (s < 0 || s >= PORT_PARTY_SLOTS) {
        return;
    }
    target = hoverTarget(party, pm);
    if (sHover[s].party != party || strcmp(sHover[s].map, gp->currentMapName) != 0) {
        /* a new entry or room: straight to its height, the bob from its start (cloud_hover_init) */
        sHover[s].party = party;
        snprintf(sHover[s].map, sizeof(sHover[s].map), "%s", gp->currentMapName);
        sHover[s].lift = target;
        sHover[s].phase = 0.0f;
    }
    sHover[s].lift += (target - sHover[s].lift) * LIFT_EASE;
    if (fabsf(target - sHover[s].lift) < 0.01f) {
        sHover[s].lift = target;
    }
    sHover[s].phase -= BOB_SPEED;
    if (sHover[s].phase < 0.0f) {
        sHover[s].phase += 360.0f;
    }
}

static float hoverOf(int s, int pm) {
    float bob;
    if (pm <= 0 || kLift[pm] <= 0.0f) {
        return 0.0f;
    }
    /* Flurrie's bob (cloud_hover_main: 3 + 3 sin), faded with the lift */
    bob = 3.0f + 3.0f * sinf(3.1415927f * sHover[s].phase / 180.0f);
    return sHover[s].lift + bob * (sHover[s].lift / kLift[pm]);
}

float portPm64FollowHover(int poseId, int pm) {
    int s;
    if (pm <= 0 || pm >= PM64_PARTNER_COUNT || gp == NULL || gp->inBattle) {
        return 0.0f;
    }
    for (s = 0; s < PORT_PARTY_SLOTS; s++) {
        const PartyEntry* party = partyGetPtr(s);
        if (party != NULL && party->paperAnimGroup == poseId && sHover[s].party == party) {
            return hoverOf(s, pm);
        }
    }
    /* not a party entry's (a partner standing about as an NPC, another player's): the lift and the bob as they go */
    return kLift[pm] > 0.0f ? kLift[pm] + 3.0f + 3.0f * sinf(-3.1415927f * BOB_SPEED * (float)gp->retraceCount / 180.0f)
                            : 0.0f;
}

/* --- the checks ($TTYD_PFOLLOW_LOG) */

#define PFOLLOW_POP 16.0f    /* most the drawn place may move in a frame (Mario runs about 6) */
#define PFOLLOW_FAR 150.0f   /* farthest from Mario for long (TTYD's homing keeps 50, its catch-up runs) */
#define PFOLLOW_FAR_FOR 90   /* frames that far, Mario standing on the ground in control */
#define PFOLLOW_SETTLE 30    /* frames after a new room or entry before the checks (it appears, is placed) */
#define PFOLLOW_HOLD 24      /* frames a mismatch may last (a turn, a stop) */
#define PFOLLOW_WIN 120      /* the hover's window */

static struct {
    const PartyEntry* party;
    char map[16];
    int pm, frames, settle, fails, pops, farFor, animBad, faceBad, faceWay, faceRun, hoverN, checked;
    float x, y, z, mx, my, mz, speed[16], hoverLo, hoverHi, hoverSum, maxD, maxStep;
    unsigned lastLog;
    const char* seen[24]; /* the host poses played this leg (each logged once) */
} sCk;

static void fail(const char* what, const char* fmt, double a, double b) {
    char detail[160];
    snprintf(detail, sizeof(detail), fmt, a, b);
    sCk.fails++;
    if (sCk.fails <= 40) {
        printf("[pfollow] %s FAIL %s: %s (frame %u, map %s)\n", kName[sCk.pm], what, detail,
               (unsigned)gp->retraceCount, gp->currentMapName);
        fflush(stdout);
    }
}

static const char* className(int c) {
    static const char* const k[] = {"idle", "walk", "run", "jump", "fall", "talk", "hurt", "glad", "move"};
    return c >= 0 && c < 9 ? k[c] : "?";
}

static void check(PartyEntry* party, int pm) {
    MarioWork* mario = marioGetPtr();
    const int s = party->currentSlotId;
    float hover, dx, dz, dy, step, d, v, sum;
    int i, cls, row, held, ride, eligible;
    if (mario == NULL || s < 0 || s >= PORT_PARTY_SLOTS) {
        return;
    }
    hover = hoverOf(s, pm);
    if (sCk.party != party || sCk.pm != pm || strcmp(sCk.map, gp->currentMapName) != 0) {
        if (sCk.pm > 0 && sCk.checked > 0) {
            printf("[pfollow] %s leg done in %s: %d frames checked, farthest %.0f, biggest step %.1f, %d fails\n",
                   kName[sCk.pm], sCk.map, sCk.checked, sCk.maxD, sCk.maxStep, sCk.fails);
        }
        memset(&sCk, 0, sizeof(sCk));
        sCk.party = party;
        sCk.pm = pm;
        snprintf(sCk.map, sizeof(sCk.map), "%s", gp->currentMapName);
        sCk.settle = PFOLLOW_SETTLE;
        sCk.hoverLo = 1e9f;
        sCk.hoverHi = -1e9f;
        printf("[pfollow] %s in %s: %s, host %d\n", kName[pm], gp->currentMapName,
               party->moveKind ? "flies" : "walks", party->currentMemberId);
        fflush(stdout);
    }
    held = pm == PM64_PARTNER_WATT && portPm64WattHeld();
    ride = (pm == PM64_PARTNER_SUSHIE && portPm64Swimming()) || (pm == PM64_PARTNER_LAKILESTER && portPm64Carried()) ||
           party->runMode == 3;
    /* following: the move slot, the wait, the stand; drawn; not in Mario's hands or a ride */
    eligible = (party->runMode == 0 || party->runMode == 1 || party->runMode == 2) &&
               !(party->flags2 & PARTY_DISP_FLAG_HIDDEN) && !held && !ride && !(party->flags & PARTY_FLAG_IS_EVT_USE);
    dx = party->position.x - sCk.x;
    dz = party->position.z - sCk.z;
    dy = party->position.y + party->dispOfs.y + hover - sCk.y;
    step = sqrtf(dx * dx + dz * dz + dy * dy);
    v = sqrtf(dx * dx + dz * dz);
    {
        const float mdx = mario->position.x - sCk.mx, mdz = mario->position.z - sCk.mz,
                    mdy = mario->position.y - sCk.my;
        if (mdx * mdx + mdz * mdz + mdy * mdy > PFOLLOW_POP * PFOLLOW_POP) {
            sCk.settle = PFOLLOW_SETTLE; /* (Mario himself put somewhere: a scene, a warp) */
        }
    }
    sCk.x = party->position.x;
    sCk.y = party->position.y + party->dispOfs.y + hover;
    sCk.z = party->position.z;
    sCk.mx = mario->position.x;
    sCk.my = mario->position.y;
    sCk.mz = mario->position.z;
    sCk.speed[sCk.frames & 15] = v;
    sCk.frames++;
    if (!eligible) {
        sCk.settle = sCk.settle > 8 ? sCk.settle : 8; /* (back from a pipe, the hands, a ride: placed again) */
        sCk.faceRun = sCk.animBad = sCk.farFor = 0;
        return;
    }
    if (sCk.settle > 0) {
        sCk.settle--;
        return;
    }
    sCk.checked++;
    d = sqrtf((party->position.x - mario->position.x) * (party->position.x - mario->position.x) +
              (party->position.z - mario->position.z) * (party->position.z - mario->position.z));
    sCk.maxD = d > sCk.maxD ? d : sCk.maxD;
    sCk.maxStep = step > sCk.maxStep ? step : sCk.maxStep;
    /* no pops */
    if (step > PFOLLOW_POP) {
        sCk.pops++;
        fail("pop", "the drawn place moved %.1f in a frame (most %.0f)", step, PFOLLOW_POP);
    }
    /* in the band */
    if (d > PFOLLOW_FAR && marioChkCtrl() && mario->baseSpeed == 0.0f) {
        if (++sCk.farFor == PFOLLOW_FAR_FOR) {
            fail("far", "%.0f from Mario standing, %d frames", d, PFOLLOW_FAR_FOR);
        }
    } else {
        sCk.farFor = 0;
    }
    /* the animation against the movement (16 frames' mean speed) */
    for (i = 0, sum = 0.0f; i < 16; i++) {
        sum += sCk.speed[i];
    }
    sum /= 16.0f;
    row = portPm64FieldAnim(pm, party->animName, &cls);
    if (party->animName != NULL) {
        for (i = 0; i < 24 && sCk.seen[i] != NULL && strcmp(sCk.seen[i], party->animName) != 0; i++) {
        }
        if (i < 24 && sCk.seen[i] == NULL) {
            sCk.seen[i] = party->animName;
            printf("[pfollow] %s plays %s for %s (row %d)\n", kName[pm], className(cls), party->animName, row);
        }
    }
    if (sCk.frames >= 16) {
        const int air = (party->flags & (PARTY_FLAG_IS_JUMPING | PARTY_FLAG_IS_FALLING)) != 0;
        int bad = 0;
        if (sum > 1.5f && !air && cls != 1 && cls != 2) {
            bad = 1; /* moving, not walking or running */
        } else if (sum < 0.05f && (cls == 1 || cls == 2)) {
            bad = 2; /* still, walking in place */
        } else if (cls == 6 || cls == 7 || cls == 8) {
            bad = 3; /* hurt, glad or its move, following (Ms. Mowz's sniff on Watt: Celebrate, Strain) */
        }
        if (bad && ++sCk.animBad == PFOLLOW_HOLD) {
            char why[96];
            snprintf(why, sizeof(why), "%s (%s, row %d) %s", className(cls), party->animName ? party->animName : "-", row,
                     bad == 1 ? "while moving %.1f a frame" : bad == 2 ? "while still (%.2f a frame)" : "while following (%.1f)");
            fail("anim", why, sum, 0.0);
        } else if (!bad) {
            sCk.animBad = 0;
        }
    }
    /* the facing against where it goes (partyMakeDispDir's rule: across the camera's view) */
    if (v > 1.0f && !(party->flags2 & (PARTY_DISP_FLAG_DIR_LOCK | PARTY_DISP_FLAG_SLIT))) {
        float way = angleABf(party->position.x - dx, party->position.z - dz, party->position.x, party->position.z) -
                    party->camDir;
        int want;
        while (way < 0.0f) {
            way += 360.0f;
        }
        while (way >= 360.0f) {
            way -= 360.0f;
        }
        want = way >= 190.0f && way <= 350.0f ? 1 : way >= 10.0f && way <= 170.0f ? 2 : 0;
        if (want != 0 && want == sCk.faceWay) {
            sCk.faceRun++;
        } else {
            sCk.faceRun = 0;
            sCk.faceWay = want;
        }
        if (want != 0 && sCk.faceRun >= PFOLLOW_HOLD) {
            const float t = want == 1 ? 0.0f : 180.0f;
            const float face = party->displayDirection;
            const int settled = fabsf(face - t) < 45.0f || fabsf(face - t - 360.0f) < 45.0f;
            if (party->displayDirectionTarget != t || !settled) {
                if (++sCk.faceBad == 1) {
                    fail("facing", "facing %.0f going the way of %.0f", face, t);
                }
            } else {
                sCk.faceBad = 0;
            }
        }
    } else {
        sCk.faceRun = 0;
    }
    /* a flier's hover and bob */
    if (kLift[pm] > 0.0f && party->moveKind == 1) {
        sCk.hoverLo = hover < sCk.hoverLo ? hover : sCk.hoverLo;
        sCk.hoverHi = hover > sCk.hoverHi ? hover : sCk.hoverHi;
        sCk.hoverSum += hover;
        if (++sCk.hoverN == PFOLLOW_WIN) {
            const float mean = sCk.hoverSum / PFOLLOW_WIN;
            if (mean < 0.8f * kLift[pm] || sCk.hoverHi - sCk.hoverLo < 4.0f) {
                fail("hover", "mean %.1f over its place, bob %.1f", mean, sCk.hoverHi - sCk.hoverLo);
            }
            sCk.hoverN = 0;
            sCk.hoverSum = 0.0f;
            sCk.hoverLo = 1e9f;
            sCk.hoverHi = -1e9f;
        }
    } else if (kKind[pm] == KIND_FLY && pm != PM64_PARTNER_LAKILESTER && party->moveKind != 1) {
        if (++sCk.hoverN == PFOLLOW_WIN) {
            fail("hover", "walks (moveKind %.0f) where it flies (%.0f)", (double)party->moveKind, 1.0);
            sCk.hoverN = 0;
        }
    } else if (kKind[pm] == KIND_WALK && party->moveKind != 0) {
        if (++sCk.hoverN == PFOLLOW_WIN) {
            fail("ground", "flies (moveKind %.0f) where it walks (%.0f)", (double)party->moveKind, 0.0);
            sCk.hoverN = 0;
        }
    } else if (kKind[pm] == KIND_WALK && (party->flags & PARTY_FLAG_IS_GROUNDED) &&
               !(party->flags & (PARTY_FLAG_IS_JUMPING | PARTY_FLAG_IS_FALLING)) &&
               fabsf(party->position.y + party->dispOfs.y + hover - party->groundY) > 3.0f) {
        /* a walker on the ground drawn on it (its feet at the floor found under it) */
        if (++sCk.hoverN == PFOLLOW_HOLD) {
            fail("ground", "drawn %.1f off the floor under it (%.1f)",
                 party->position.y + party->dispOfs.y + hover - party->groundY, party->groundY);
        }
    } else if (kKind[pm] == KIND_WALK) {
        sCk.hoverN = 0;
    }
    if (gp->retraceCount - sCk.lastLog >= 60u) {
        sCk.lastLog = gp->retraceCount;
        printf("[pfollow] %s frame %u %s: d %.1f, moving %.2f, anim %s (%s, row %d), facing %.0f, %s %.1f over Mario, "
               "run mode %d\n",
               kName[pm], (unsigned)gp->retraceCount, gp->currentMapName, d, sum, className(cls),
               party->animName ? party->animName : "-", row, party->displayDirection,
               party->moveKind ? "flying" : "walking", party->position.y + party->dispOfs.y + hover - mario->position.y,
               party->runMode);
        fflush(stdout);
    }
}

void portPm64PartyAfter(void* p) {
    PartyEntry* party = (PartyEntry*)p;
    const int pm = wornOn(party);
    if (party == NULL || gp == NULL || gp->inBattle) {
        return;
    }
    hoverStep(party, pm);
    if (logOn() && pm > 0 && party == partyGetPtr(marioGetPartyId())) {
        check(party, pm);
    }
}
