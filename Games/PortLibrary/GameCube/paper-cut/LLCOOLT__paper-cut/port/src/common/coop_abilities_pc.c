/* Players 3 and 4's field moves (port/include/port/coop_abilities.h, docs/PLAYERS.md "Their field moves").
 *
 * Each move is a companion version of the partner's own: it moves only the companion, plays the partner's own
 * poses and sounds, and reaches the world through the game's own pieces (the partner files' TARGET_PC halves:
 * portChuchuCompanionSniff, portCloudBlowFrame, portBomheiExplodeAt; the co-op hit of coop_mobj_hit_pc.c; the
 * item driver's Koops pick-up; second_player_pc.c's first strike). Mario is never frozen, carried or turned, and
 * the camera stays the co-op camera's. The companion stays in its follow run mode, its player's walk held off
 * (portCoopHelperSet): portCoopAbilityWalk drives it from portCoopPartnerWalk while the move runs.
 *
 * One move at a time (busy): the partner's own move, a Pixl's (the partner's or a companion's) or another
 * companion's refuses a companion's X with the buzzer, and while a companion's runs, the X on Mario's controller
 * (player 1's, player 2's forwarded, an online guest's) is taken off with the buzzer too.
 *
 * The marioGetPartyId override (portPartyIdOverride, mario_party.c) is set only inside one game call a running
 * move asks for (portCoopAbilityScope around Ms. Mowz's set_msg; bomheiGetStatus's pre-hook to its post-hook while
 * Bobbery's fuse burns) and cleared right after. partyMain checks it is clear on its way in and out.
 *
 * Everything here is game state and the players' input: the same in every game of a session; online the host's
 * game runs the moves (a guest's X comes as an action: portCoopGuestAbilityAt). In the save-state section. */
#include "port/coop_abilities.h"
#include "port/coop_baton.h"
#include "port/coop_mobj_hit.h"
#include "port/discover.h"
#include "port/pixl.h"
#include "port/player_menu.h"
#include "port/players.h"
#include "port/pm64.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/statesync.h"
#include "port/superluigi.h" /* PORT_LOOK_LUIGI: a companion wearing one of Luigi's partners */
#include "port/tips.h"
#ifdef PORT_MODS
#include "port/hook_list.h"
#include "port/mod_host.h"
#endif
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "manager/evtmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_cloud.h"
#include "party/party_move.h"
#include "pmario_sound.h"
#include "system.h"
#include <dolphin/pad.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

MapObjectWork* portMobjGetWork(void); /* mobjdrv.c */

#define PARTNER_FORM(id) ((id) >= PARTY_MEMBER_GOOMBELLA_FOLLOWER && (id) <= PARTY_MEMBER_MS_MOWZ_FOLLOWER)
#define PARTNER_OF(form) ((form) - PARTY_MEMBER_GOOMBELLA_FOLLOWER + PARTY_MEMBER_GOOMBELLA)
#define SFX(id) ((const char*)(uintptr_t)(id)) /* (the partner files' own sound ids) */

enum { MV_NONE, MV_SNIFF, MV_GUST, MV_BOMB, MV_SHELL };
static const char* const kMoveName[] = {"none", "Ms. Mowz's find", "Flurrie's Gale Force", "Bobbery's bomb",
                                        "Koops's shell"};

#define SNIFF_POSE 30    /* frames of her sniff before the find (chuchu_use's 30) */
#define GUST_WINDUP 16   /* N__cloud_use's 16 */
#define GUST_MIN 30
#define GUST_MAX 300
#define GUST_RELEASE 12
#define BOMB_LIGHT 20    /* lit where he stands */
#define BOMB_WALK 90     /* frames he walks on, at most */
#define BOMB_SWELL 40    /* A_3's swell before the blast (bomhei_use_main's 40) */
#define BOMB_FLY 60
#define BOMB_LAND 30
#define SHELL_CHARGE 20  /* frames spun in place at least */
#define SHELL_HOLD_MAX 600
#define SHELL_REACH 240.0f
#define SHELL_SPEED 10.0f
#define SHELL_BACK_FRAMES 120

/* the move running (kind MV_NONE: none). slot/form: its companion's party slot and member at its start */
static struct {
    int kind, h, slot, form, look;
    int step, timer, frames, off;
    int again;            /* its player pressed X again during it (Bobbery: the blast now) */
    int lifted;           /* Flurrie raised 10 */
    float x0, y0, z0;     /* where it began (Koops's way back) */
    float dir;            /* its facing then (a move direction) */
    float disp;           /* its display direction then (Flurrie's breath) */
    float dist, best;     /* Koops: the way out so far; on the way back, the nearest to the start */
    float blastX, blastY, blastZ;
    s32 sfx, sfx2;
    s32 evt;              /* Ms. Mowz's find's script */
    int item;             /* Koops picked up one */
    const void* hit[4];   /* Koops: the objects hit this move */
    int hits;
    char map[16];
} sM;
static int sHeld[3];        /* each helper's X held (1, 2) */
static int sOverride = -1;  /* marioGetPartyId's answer, inside one scoped call only */
static int sStatusScoped;   /* bomheiGetStatus's pre-hook set it */
static const void* sWattEntry[3]; /* Watt worn on Ms. Mowz: the companion lit by helper h's X (pm64_field_pc.c) */
static int sTipped;
static int sPixl[3];        /* the Pixl whose companion move helper h started (its look changing stops it) */

int portCoopAbilitiesOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("coop_moves", 1, 0, 1);
    }
    return sOn != NULL && *sOn;
}

int portPartyIdOverride(void) {
    return sOverride;
}

static int slotOf(const PartyEntry* party) {
    int i;
    for (i = 0; party != NULL && i < PORT_PARTY_SLOTS; i++) {
        if (partyGetPtr(i) == party) {
            return i;
        }
    }
    return -1;
}

/* the running move's companion, NULL none (or gone, or another member now) */
static PartyEntry* moveEntry(void) {
    PartyEntry* p;
    if (sM.kind == MV_NONE || sM.slot < 0 || (p = partyGetPtr(sM.slot)) == NULL || p->currentMemberId != sM.form) {
        return NULL;
    }
    return p;
}

int portCoopAbilityScope(int on) {
    if (!on) {
        sOverride = -1;
        return -1;
    }
    if (moveEntry() == NULL) {
        return -1;
    }
    sOverride = sM.slot;
    return sOverride;
}

int portCoopAbilityRunning(void) {
    return sM.kind != MV_NONE || pixlCompanionRunning(1) != 0 || pixlCompanionRunning(2) != 0;
}

int portCoopAbilityRunningFor(int h) {
    return (sM.kind != MV_NONE && sM.h == h) || ((h == 1 || h == 2) && pixlCompanionRunning(h) != 0);
}

int portCoopAbilitySlot(void) {
    return sM.kind != MV_NONE ? sM.slot : -1;
}

/* a move runs anywhere in the party (the one-at-a-time rule) */
static int busy(void) {
    return portCoopAbilityRunning() || portCoopPartnerMoveRunning() || pixlFieldRunning();
}

static void buzz(int h, const char* why) {
    psndSFXOn("SFX_SYS_MENU_NG1");
    printf("[coop] P%d's X: %s\n", h + 2, why);
    fflush(stdout);
}

static void sfxOff(s32* id) {
    if (*id != -1) {
        psndSFXOff(*id);
        *id = -1;
    }
}

/* a look (portCoopLookOf's) that is a Pixl's: its move is the Pixl's. One of Luigi's partners (PORT_LOOK_LUIGI + f)
   is not: he does his host's job, the companion's own move below, drawn as him (port/superluigi.h, host_jobs.h) */
static int pixlLook(int look) {
    return look > PORT_LOOK_PIXL && look < PORT_LOOK_LUIGI;
}

int portCoopAbilityHas(int h) {
    const PartyEntry* party = h >= 1 && h <= 2 ? portCoopHelperEntry(h) : NULL;
    int member, look;
    if (party == NULL || !PARTNER_FORM(party->currentMemberId)) {
        return 0;
    }
    member = PARTNER_OF(party->currentMemberId);
    look = portCoopLookOf(h + 1);
    if (pixlLook(look) || portCoopBatonCarrying(h)) {
        return 1;
    }
    return member == PARTY_MEMBER_GOOMBELLA || member == PARTY_MEMBER_KOOPS || member == PARTY_MEMBER_FLURRIE ||
           member == PARTY_MEMBER_BOBBERY || member == PARTY_MEMBER_MS_MOWZ;
}

/* the ground under it: no vertical speed left over (as second_player_pc.c's groundFall) */
static void groundFall(PartyEntry* p) {
    if (!(p->flags & (PARTY_FLAG_IS_JUMPING | PARTY_FLAG_IS_FALLING))) {
        p->velY = 0.0f;
        p->accelY = 0.0f;
    }
}

static void hold(PartyEntry* p) {
    partySetTargetSpd(p, 0.0f);
    p->moveSpeed = 0.0f;
    p->motionId = 0;
}

static void begin(int kind, int h, PartyEntry* party) {
    memset(&sM, 0, sizeof(sM));
    sM.kind = kind;
    sM.h = h;
    sM.slot = slotOf(party);
    sM.form = party->currentMemberId;
    sM.look = portCoopLookOf(h + 1);
    sM.x0 = party->position.x;
    sM.y0 = party->position.y;
    sM.z0 = party->position.z;
    sM.dir = party->moveDir;
    sM.disp = party->displayDirection;
    sM.sfx = sM.sfx2 = -1;
    sM.evt = -1;
    snprintf(sM.map, sizeof(sM.map), "%s", gp->currentMapName);
    portCoopHelperSet(h, 1); /* (its player's: the follow walk held off, the move drives it) */
    if (party->runMode == 0 || party->runMode == 1) {
        partyChgRunMode(party, 2); /* (the follow motions, whose walk portCoopAbilityWalk takes) */
    }
    party->port = (s8)(h + 1); /* (its own input, partyUpdateKeyData) */
    hold(party);
    if (sM.look > PORT_LOOK_LUIGI && sM.look - PORT_LOOK_LUIGI < PORT_SL_FRIENDS) {
        printf("[coop] P%d's move: %s starts (as %s, his host's job)\n", h + 2, kMoveName[kind],
               portSlFriendName(sM.look - PORT_LOOK_LUIGI));
    } else {
        printf("[coop] P%d's move: %s starts\n", h + 2, kMoveName[kind]);
    }
    fflush(stdout);
    portDiscoverUsed("coop_p34");
}

/* the move over (why: the log's), its companion back to its stand and its player's walk */
static void end(const char* why) {
    PartyEntry* p = moveEntry();
    const int kind = sM.kind, h = sM.h;
    if (kind == MV_NONE) {
        return;
    }
    sfxOff(&sM.sfx);
    sfxOff(&sM.sfx2);
    if (kind == MV_SNIFF) {
        portChuchuCompanionGone();
    }
    if (p != NULL) {
        if (kind == MV_GUST) {
            portCloudBlowEnd(p);
            if (sM.lifted) {
                p->position.y -= 10.0f;
            }
        }
        if (kind == MV_BOMB) {
            p->useMotionId = 0;
            p->hitobjAction = NULL;
            if (sM.step >= 4) {
                /* (in the air after his blast: back down where he blew) */
                p->position.x = sM.blastX;
                p->position.y = sM.blastY;
                p->position.z = sM.blastZ;
            }
        }
        p->port = 0;
        p->flags &= ~(PARTY_FLAG_IS_JUMPING | PARTY_FLAG_IS_FALLING);
        hold(p);
        partyChgPoseId(p, 1);
        if (p->runMode == 0 || p->runMode == 1) {
            partyChgRunMode(p, 2);
        }
    }
    sOverride = -1;
    sM.kind = MV_NONE;
    printf("[coop] P%d's move: %s ends (%s)\n", h + 2, kMoveName[kind], why);
    fflush(stdout);
}

void portCoopAbilityStop(const char* why) {
    int h;
    end(why);
    for (h = 1; h <= 2; h++) {
        if (pixlCompanionRunning(h)) {
            pixlCompanionStop(h, why);
        }
    }
}

/* her light put out by the look changing (a battle, a scene, a room or the companion gone put it out there) */
static void wattOff(int h, const char* why) {
    PartyEntry* party = portCoopHelperEntry(h);
    if (sWattEntry[h] == NULL) {
        return;
    }
    if (party != NULL && party == sWattEntry[h] && portPm64WattCompanionLit(party)) {
        portPm64WattCompanion(party, 0);
        printf("[coop] P%d's Watt: her light off (%s)\n", h + 2, why);
        fflush(stdout);
    }
    sWattEntry[h] = NULL;
}

int portCoopAbilityPress(int h, int down) {
    PartyEntry* party;
    int member, look;
    if (h < 1 || h > 2) {
        return 0;
    }
    if (!down) {
        sHeld[h] = 0;
        return 1;
    }
    sHeld[h] = 1;
    if (!portCoopAbilitiesOn() || portStateSyncCoopGuest()) {
        return 0; /* (off; or a guest's game: the host's game runs the moves, its X goes there as an action) */
    }
    party = portCoopHelperEntry(h);
    if (sM.kind != MV_NONE && sM.h == h) {
        sM.again = 1; /* (a press of its own move: Bobbery's blast now) */
        return 1;
    }
    if (party != NULL && pixlCompanionRunning(h)) {
        return pixlCompanionPress(h, party, portCoopPixlOf(h + 1)); /* (its own Pixl's move) */
    }
    if (party == NULL || !PARTNER_FORM(party->currentMemberId)) {
        return 0;
    }
    if (!portCoopFieldFree()) {
        if (!busy()) {
            return 0; /* (a talk, a scene: X is nobody's) */
        }
        /* a move holds the field (Mario's Pixl's keys off): the buzzer, a Pixl's own reason first */
        if (pixlLook(portCoopLookOf(h + 1)) && pixlFieldRunning()) {
            (void)pixlCompanionPress(h, party, portCoopPixlOf(h + 1));
        }
        buzz(h, "another move runs");
        return 0;
    }
    if (portCoopBatonCarrying(h)) {
        /* (Yoshi, Vivian and the riders: the baton trades places with the partner, its own one-move rules) */
        if (busy()) {
            buzz(h, "another move runs");
            return 0;
        }
        return portCoopBatonStart(h);
    }
    if (busy()) {
        buzz(h, "another move runs");
        return 0;
    }
    member = PARTNER_OF(party->currentMemberId);
    look = portCoopLookOf(h + 1);
    if (pixlLook(look)) {
        if (pixlCompanionPress(h, party, portCoopPixlOf(h + 1))) {
            sPixl[h] = portCoopPixlOf(h + 1);
            printf("[coop] P%d's move: Pixl %d's starts\n", h + 2, portCoopPixlOf(h + 1));
            fflush(stdout);
            portDiscoverUsed("coop_p34");
            return 1;
        }
        buzz(h, "the Pixl's move can't run from a companion now");
        return 0;
    }
    if (member == PARTY_MEMBER_GOOMBELLA) {
        /* (Goombella's Tattle, second_player_pc.c; as Goombario, his own Paper Mario line where one fits) */
        return portCoopHelperTattle(h, portPm64SlotLookOn(party->currentSlotId, PARTY_MEMBER_GOOMBELLA));
    }
    if (member == PARTY_MEMBER_MS_MOWZ && look == PM64_PARTNER_WATT) {
        const int lit = !portPm64WattCompanionLit(party);
        portPm64WattCompanion(party, lit);
        sWattEntry[h] = lit ? party : NULL;
        printf("[coop] P%d's Watt: her light %s\n", h + 2, lit ? "on" : "off");
        fflush(stdout);
        portDiscoverUsed("coop_p34");
        return 1;
    }
    if (!partyChkJoin((PartyId)member)) {
        buzz(h, "not in the party yet"); /* (a lent partner walks along, its move is the story's to give) */
        return 0;
    }
    if (party->flags & (PARTY_FLAG_IS_JUMPING | PARTY_FLAG_IS_FALLING)) {
        buzz(h, "in the air");
        return 0;
    }
    switch (member) {
        case PARTY_MEMBER_MS_MOWZ:
            begin(MV_SNIFF, h, party);
            psndSFXOn_3D(SFX(0x944), &party->position);
            partyChgPose(party, "PCH_A2_1");
            sM.timer = SNIFF_POSE;
            return 1;
        case PARTY_MEMBER_FLURRIE:
            begin(MV_GUST, h, party);
            partyChgPose(party, "PWD_A_5");
            party->position.y += 10.0f;
            sM.lifted = 1;
            sM.timer = GUST_WINDUP;
            return 1;
        case PARTY_MEMBER_BOBBERY:
            begin(MV_BOMB, h, party);
            partyChgPose(party, "L_1");
            psndSFXOn_3D(SFX(0x939), &party->position);
            sM.timer = BOMB_LIGHT;
            return 1;
        case PARTY_MEMBER_KOOPS:
            begin(MV_SHELL, h, party);
            partyChgPose(party, "PNK_K_2");
            psndSFXOn_3D(SFX(0x92d), &party->position);
            return 1;
        default:
            buzz(h, "no move of its own here");
            return 0;
    }
}

/* Bobbery's blast: the world's part (party_bomhei.c), an enemy in it a first strike (as the partner's blast is) */
static void bombBlast(PartyEntry* p) {
    NpcEntry* npc;
    int broke;
    p->useMotionId = 60; /* (bomheiGetStatus's "the blast", this frame, read through the scoped override) */
    broke = portBomheiExplodeAt(p);
    sM.blastX = p->position.x;
    sM.blastY = p->position.y;
    sM.blastZ = p->position.z;
    printf("[coop] P%d's Bobbery blows at (%.0f, %.0f, %.0f)%s\n", sM.h + 2, p->position.x, p->position.y,
           p->position.z, broke ? ": something gives way" : "");
    fflush(stdout);
    if ((npc = portCoopStrikeFind(p->position.x, p->position.y, p->position.z, 30.0f + 0.5f * p->width)) != NULL) {
        portCoopCompanionStrike(sM.h, npc);
    }
}

/* the logic of the move, once a frame (makeKey): timers, its player's X, what it does to the world */
static void moveFrame(PartyEntry* p) {
    const int h = sM.h;
    sM.frames++;
    switch (sM.kind) {
        case MV_SNIFF:
            if (sM.step == 0) {
                if (--sM.timer > 0) {
                    break;
                }
                partyChgPoseId(p, 1);
                {
                    EventEntry* e = portChuchuCompanionSniff(p, sM.slot == marioGetExtraPartyId());
                    if (e == NULL) {
                        end("no find");
                        break;
                    }
                    sM.evt = e->eventId;
                    if (!portCoopHelperText(h, e)) {
                        evtDelete(e);
                        end("a text is up");
                        break;
                    }
                }
                sM.step = 1;
            } else if (!evtCheckID(sM.evt)) {
                end("found");
            }
            break;
        case MV_GUST:
            if (sM.step == 0) {
                if (--sM.timer <= 0) {
                    partyChgPose(p, "PWD_A_6");
                    sM.step = 1;
                    sM.timer = 0;
                }
            } else if (sM.step == 1) {
                portCloudBlowFrame(p, sM.disp, 1);
                if ((!sHeld[h] && ++sM.timer >= GUST_MIN) || (sHeld[h] && ++sM.timer >= GUST_MAX)) {
                    portCloudBlowFrame(p, sM.disp, 0);
                    sM.step = 2;
                    sM.timer = GUST_RELEASE;
                }
            } else if (--sM.timer <= 0) {
                end("let go");
            }
            break;
        case MV_BOMB:
            if (sM.step == 0) {
                if (--sM.timer <= 0) {
                    sM.step = 1;
                    sM.timer = 0;
                    partyChgPose(p, "W_1");
                }
            } else if (sM.step == 1) {
                if (++sM.timer == BOMB_WALK / 2) {
                    partyChgPose(p, "W_2");
                    sM.sfx = psndSFXOn_3D(SFX(0x93C), &p->position);
                }
                if (sM.again || sM.timer >= BOMB_WALK || p->hitobjFront != NULL) {
                    sfxOff(&sM.sfx);
                    sM.sfx2 = psndSFXOn_3D(SFX(0x93D), &p->position);
                    partyChgPose(p, "A_3");
                    sM.step = 2;
                    sM.timer = BOMB_SWELL;
                }
            } else if (sM.step == 2) {
                if (--sM.timer <= 0) {
                    sfxOff(&sM.sfx2);
                    bombBlast(p);
                    sM.step = 3; /* (the blast's frame: bomheiGetStatus's 1) */
                }
            } else if (sM.step == 3) {
                p->useMotionId = 0;
                sM.step = 4;
                sM.timer = BOMB_FLY;
            } else if (sM.step == 4) {
                if (--sM.timer <= 0) {
                    p->position.x = sM.blastX;
                    p->position.y = sM.blastY + 200.0f;
                    p->position.z = sM.blastZ;
                    partyChgPose(p, "J_1B");
                    sM.step = 5;
                }
            } else if (sM.step == 6 && --sM.timer <= 0) {
                end("back down");
            }
            break;
        case MV_SHELL:
            if (sM.step == 0) {
                if ((!sHeld[h] && sM.frames >= SHELL_CHARGE) || sM.frames >= SHELL_HOLD_MAX) {
                    psndSFXOn_3D(SFX(0x92a), &p->position);
                    sM.sfx = psndSFXOn_3D(SFX(0x92e), &p->position);
                    partyChgPose(p, "PNK_A_1");
                    sM.step = 1;
                }
            }
            break;
    }
    sM.again = 0;
}

/* Koops on his way out: the first item he passes, the blocks and switches he hits, an enemy (a first strike) */
static int shellTouches(PartyEntry* p) {
    MapObjectWork* mw = portMobjGetWork();
    NpcEntry* npc;
    int i, k, bumped = 0;
    if (!sM.item) {
        ItemEntry* item = itemNearDistCheck(p->position.x, p->position.y, p->position.z, 0.5f * p->width + 12.0f);
        if (item != NULL && !(item->status & ITEM_STATUS_NO_KOOPS)) {
            sM.item = 1;
            itemNokoForceGet(item); /* (as his shell's fetch: Mario's when he may take it) */
            printf("[coop] P%d's Koops picks up an item\n", sM.h + 2);
            fflush(stdout);
        }
    }
    for (i = 0; mw != NULL && i < mw->count; i++) {
        MapObjectEntry* m = &mw->entries[i];
        const float d = hypotf(m->position.x - p->position.x, m->position.z - p->position.z);
        const float dy = m->position.y - p->position.y;
        int done = 0;
        if (!(m->flags & MOBJ_FLAG_USED) || d > 0.5f * p->width + 20.0f || dy < -20.0f || dy > 40.0f) {
            continue;
        }
        for (k = 0; k < sM.hits; k++) {
            done |= sM.hit[k] == (const void*)m;
        }
        if (done || sM.hits >= 4) {
            continue;
        }
        sM.hit[sM.hits++] = m;
        {
            char who[40];
            snprintf(who, sizeof(who), "player %d's Koops", sM.h + 2);
            /* (as a hammer would: a switch, a block; never a chest's talk) */
            bumped |= portCoopMobjHit(m, PORT_COOP_HIT_HAMMER, who);
        }
    }
    if ((npc = portCoopStrikeFind(p->position.x, p->position.y, p->position.z, 0.5f * p->width + 8.0f)) != NULL &&
        portCoopCompanionStrike(sM.h, npc)) {
        return 2;
    }
    return bumped;
}

int portCoopAbilityWalk(PartyEntry* party) {
    PartyEntry* p = moveEntry();
    int h;
    for (h = 1; h <= 2 && p == NULL; h++) {
        if (party != NULL && pixlCompanionRunning(h) && portCoopHelperEntry(h) == party) {
            hold(party); /* (a companion's Pixl move: its walk held, the Pixl's runner places it) */
            return 1;
        }
    }
    if (p == NULL || p != party) {
        return 0;
    }
    switch (sM.kind) {
        case MV_SNIFF:
            hold(p);
            break;
        case MV_GUST:
            hold(p);
            p->displayDirection = p->displayDirectionTarget = sM.disp;
            break;
        case MV_BOMB:
            if (sM.step == 1) {
                p->targetDir = p->moveDir = sM.dir;
                partySetTargetSpd(p, 1.0f);
                p->moveSpeed = 1.0f;
                p->motionId = 1;
                groundFall(p);
                partyMoveNoHosei(p);
            } else if (sM.step == 4) {
                hold(p);
                p->position.y += 8.0f;
            } else if (sM.step == 5) {
                hold(p);
                p->position.y -= 6.0f;
                if (p->position.y <= sM.blastY) {
                    p->position.y = sM.blastY;
                    partyChgPose(p, "F_1");
                    psndSFXOn_3D(SFX(0x93A), &p->position);
                    sM.step = 6;
                    sM.timer = BOMB_LAND;
                }
            } else {
                hold(p);
            }
            break;
        case MV_SHELL:
            if (sM.step == 0) {
                hold(p);
                p->displayDirection = revise360(45.0f + p->displayDirection); /* (spun in place, charging) */
            } else {
                const Vec was = p->position;
                int touched;
                const float spd = sM.step == 1 ? fminf(p->moveSpeed + 2.0f, SHELL_SPEED) : 8.0f;
                p->targetDir = p->moveDir =
                    sM.step == 1 ? sM.dir : angleABf(p->position.x, p->position.z, sM.x0, sM.z0);
                partySetTargetSpd(p, spd);
                p->moveSpeed = spd;
                p->motionId = 1;
                p->displayDirection = revise360(45.0f + p->displayDirection);
                groundFall(p);
                partyMoveNoHosei(p);
                if (p->position.y < sM.y0 - 60.0f) {
                    end("fell");
                    return 1;
                }
                if (sM.step == 1) {
                    sM.dist += hypotf(p->position.x - was.x, p->position.z - was.z);
                    touched = shellTouches(p);
                    if (touched == 2) {
                        end("struck an enemy");
                        return 1;
                    }
                    if (touched || p->hitobjFront != NULL || sM.dist >= SHELL_REACH) {
                        if (touched || p->hitobjFront != NULL) {
                            psndSFXOn_3D(SFX(0x92c), &p->position);
                        }
                        sM.step = 2;
                        sM.timer = 0;
                        sM.best = 1e9f;
                    }
                } else {
                    const float d = hypotf(p->position.x - sM.x0, p->position.z - sM.z0);
                    if (d < sM.best - 0.5f) {
                        sM.best = d;
                        sM.timer = 0;
                    }
                    if (d <= 10.0f) {
                        end("back");
                    } else if (p->hitobjFront != NULL || ++sM.timer > 20 ||
                               sM.frames > SHELL_HOLD_MAX + SHELL_BACK_FRAMES) {
                        end("its way back blocked: it stops there");
                    }
                }
            }
            break;
    }
    return 1;
}

void portCoopAbilityFrame(void) {
    PartyEntry* p;
    int h;
    if (gp == NULL) {
        return;
    }
    if (sOverride >= 0) {
        printf("[coop] the party id override was left set (%d): cleared\n", sOverride);
        fflush(stdout);
        sOverride = -1;
    }
    for (h = 1; h <= 2; h++) {
        if (!portCoopHelperRemote(h)) {
            sHeld[h] = (gp->button[h + 1] & PAD_BUTTON_X) != 0; /* (its own controller here) */
        } else if (sHeld[h]) {
            gp->button[h + 1] |= PAD_BUTTON_X; /* (an online guest's X held, as its actions say: the Pixl's pad) */
        }
    }
    for (h = 1; h <= 2; h++) {
        if (pixlCompanionRunning(h) && (portCoopPixlOf(h + 1) != sPixl[h] || !portCoopAbilitiesOn())) {
            pixlCompanionStop(h, "the look changed"); /* (the caller's to stop: port/pixl.h) */
        }
    }
    pixlCompanionFrame(); /* (every frame: a companion's Pixl runner not ticked stops) */
    for (h = 1; h <= 2; h++) {
        if (sWattEntry[h] != NULL && (portCoopLookOf(h + 1) != PM64_PARTNER_WATT || !portCoopAbilitiesOn() ||
                                      portCoopHelperEntry(h) != sWattEntry[h])) {
            wattOff(h, "the look changed");
        }
        if (!sTipped && !gp->inBattle && portCoopAbilitiesOn() && portCoopHelperFree(h) && portCoopAbilityHas(h)) {
            sTipped = 1;
            portTipOffer(PORT_TIP_MOVES_FOR_ALL); /* (the first time a companion with a move is walked) */
        }
    }
    if (sM.kind != MV_NONE) {
        p = moveEntry();
        if (p == NULL) {
            end("its character went");
        } else if (gp->inBattle) {
            end("a battle");
        } else if (seqGetSeq() != SEQ_GAME) {
            end("a scene");
        } else if (strncmp(sM.map, gp->currentMapName, sizeof(sM.map)) != 0) {
            end("a new room");
        } else if (portCoopHelperEntry(sM.h) != p) {
            end("their character changed");
        } else if (portCoopLookOf(sM.h + 1) != sM.look) {
            end("the look changed");
        } else if (!portCoopPlayerHere(sM.h + 1) && !portCoopHelperRemote(sM.h)) {
            end("the seat was left");
        } else if (!portCoopAbilitiesOn()) {
            end("Moves for all turned off");
        } else {
            /* (a scene: the field not the players' for more than 2 frames; Ms. Mowz's own text excepted) */
            sM.off = portCoopFieldFree() || (sM.kind == MV_SNIFF && sM.step == 1) ? 0 : sM.off + 1;
            if (sM.off > 2) {
                end("a scene");
            } else {
                moveFrame(p);
            }
        }
    }
    if (portCoopAbilityRunning() && !gp->inBattle && !(sM.kind == MV_NONE && pixlOut() > 0)) {
        /* one move at a time: Mario's controller's X (player 1's, or forwarded) waits for it. A companion's Pixl
           running with a Pixl out on Mario's partner: his X goes to the Pixl button, which buzzes with its own
           reason (the same Pixl, or one at a time: pixl_core_pc.c) */
        if (gp->buttonNew[0] & PAD_BUTTON_X) {
            psndSFXOn("SFX_SYS_MENU_NG1");
            printf("[coop] the partner's X: another move runs\n");
            fflush(stdout);
        }
        gp->buttonNew[0] &= ~PAD_BUTTON_X;
        gp->button[0] &= ~PAD_BUTTON_X;
    }
}

/* --- the world's queries, answered for a companion's move (PORT_MODS: the hooks) --- */

#ifdef PORT_MODS
#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* Flurrie blowing now: her work, else NULL */
static PartyCloud* blowing(PartyEntry** out) {
    PartyEntry* p = sM.kind == MV_GUST && sM.step == 1 ? moveEntry() : NULL;
    if (p == NULL || p->useStruct == NULL) {
        return NULL;
    }
    *out = p;
    return (PartyCloud*)p->useStruct;
}

/* evt_cloud.c's rays (the map objects a gust moves) */
static int breathRayPre(struct HitEntry** r, s32* ray) {
    PartyEntry* p;
    PartyCloud* cl = blowing(&p);
    if (cl == NULL) {
        return 0;
    }
    *r = *ray == 0 ? cl->hitFront : *ray == 1 ? cl->hitDown : *ray == 2 ? cl->hitSweep[0] : *ray == 3 ? cl->hitSweep[1]
                                                                                                         : NULL;
    return 1;
}

/* npcdrv.c's npcCheckBlow: as cloudGetBreathPower's own, from her */
static int breathPowerPre(f32* r, Vec* pos, f32* width) {
    PartyEntry* p;
    PartyCloud* cl = blowing(&p);
    float power = 0.0f;
    if (cl == NULL) {
        return 0;
    }
    if (fabsf(p->position.y - pos->y - 18.0f) <= 10.0f &&
        -((0.5f * *width) - distABf(p->position.x, p->position.z, pos->x, pos->z)) <= cl->breathDist) {
        const float d = revise360(angleABf(p->position.x, p->position.z, pos->x, pos->z) - toMovedir(cl->breathDir));
        if (d <= 30.0f || d >= 330.0f) {
            power = 100.0f * fabsf(cosf(3.1415927f * d / 180.0f));
        }
    }
    *r = power;
    return 1;
}

static int breathDirPre(f32* r) {
    PartyEntry* p;
    PartyCloud* cl = blowing(&p);
    if (cl == NULL) {
        return 0;
    }
    *r = toMovedir(cl->breathDir);
    return 1;
}

static int breathDistPre(f32* r) {
    PartyEntry* p;
    PartyCloud* cl = blowing(&p);
    if (cl == NULL) {
        return 0;
    }
    *r = cl->breathDist;
    return 1;
}

/* the scripts' Bobbery state while his fuse burns (2 lit, 1 the blast's frame): the game's own answer, read with
   the party id his for this call */
static int bombStatusPre(u8* r) {
    (void)r;
    if (sM.kind == MV_BOMB && sM.step <= 3 && portCoopAbilityScope(1) >= 0) {
        sStatusScoped = 1;
    }
    return 0;
}

static void bombStatusPost(u8* r) {
    (void)r;
    if (sStatusScoped) {
        sStatusScoped = 0;
        portCoopAbilityScope(0);
    }
}

/* never through the party's own update: the override is for the one call that set it */
static int partyMainPre(void) {
    if (sOverride >= 0) { /* (no <assert.h>: on Android it clashes with system.h's __assert2) */
        printf("[coop] field move: override %d left set\n", sOverride);
    }
    sOverride = -1;
    return 0;
}

static void partyMainPost(void) {
    if (sOverride >= 0) {
        printf("[coop] field move: override %d left set\n", sOverride);
    }
    sOverride = -1;
}
#endif

void portCoopAbilitiesRegister(void) {
#ifdef PORT_MODS
    portModHostAddHook(0, kSlot_cloudGetHitBreathout, (void*)breathRayPre);
    portModHostAddHook(0, kSlot_cloudGetBreathPower, (void*)breathPowerPre);
    portModHostAddHook(0, kSlot_cloudGetBreathDir, (void*)breathDirPre);
    portModHostAddHook(0, kSlot_cloudGetBreathDist, (void*)breathDistPre);
    portModHostAddHook(0, kSlot_bomheiGetStatus, (void*)bombStatusPre);
    portModHostAddHook(1, kSlot_bomheiGetStatus, (void*)bombStatusPost);
    portModHostAddHook(0, kSlot_partyMain, (void*)partyMainPre);
    portModHostAddHook(1, kSlot_partyMain, (void*)partyMainPost);
#endif
}
