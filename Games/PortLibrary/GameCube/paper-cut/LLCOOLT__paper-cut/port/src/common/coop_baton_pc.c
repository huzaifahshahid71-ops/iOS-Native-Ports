/* The ability baton (port/include/port/coop_baton.h, docs/PLAYERS.md "Their field moves"): player 3's or 4's X on a
 * companion whose move carries Mario trades places with Mario's partner, and every rule that takes the trade back.
 *
 * A trade, helper h (1 player 3, 2 player 4) and partner P (h's companion's partner):
 *   - h's companion goes, P comes out as Mario's partner where the companion stood, wearing the look the seat's
 *     companion was drawn in, and Mario's partner until then comes out as a follower in h's companion slot, where
 *     it stood. second_player_pc.c's helperParty asks portCoopBatonHelperSlot first: h walks the partner's place,
 *     player 2 the place h gave up (in Brothers mode, where player 2 is Luigi, player 3, who has the partner there;
 *     nobody with Own partners or a lent partner, where player 2's character is their own).
 *   - the trade's own X starts P's move at once (sent to Mario's controller the next frame); h's X then goes to the
 *     move as player 2's does (second_player_pc.c's X routing).
 *   - back: h's L or R, or h's X once the move has run and ended (the press is the baton's until let go, so nothing
 *     else sees it); 600 frames with no move; the switch off; each once no move runs and Mario is on the ground.
 *     At once: a battle starting, a scene (Mario's keys off more than 2 frames with no move running,
 *     30 with one), a sequence or room change, the seat left, h's slot or Mario's partner changed by someone else.
 *     cardmgr.c ends it before a Save Block's save, and keeps the ids and looks from before it in the images it
 *     makes while the game goes on.
 * A Paper Mario 64 partner's or a Pixl's copy of Mario's own partner (two of the same out) trades no one: h takes
 * the partner's place in the look it wore, player 2 the copy.
 *
 * The host's game decides (a guest's X comes as an action, statesync_coop_pc.inc); a guest's game only maps its seats
 * from the host's word. Everything here follows the game's state and the players' input: the same in a replay. The
 * state is in the save-state section (CMakeLists.txt), as second_player_pc.c's, whose party slots it changes. */
#include "port/coop_baton.h"
#include "port/brothers.h"
#include "port/coop_partners.h"
#include "port/members.h"
#include "port/pixl.h"
#include "port/player_menu.h"
#include "port/players.h"
#include "port/pm64.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/statesync.h"
#include "port/superluigi.h" /* PORT_LOOK_LUIGI: Patty carries as Yoshi does */
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_move.h"
#include "party/party_yoshi.h"
#include "pmario_sound.h"
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>

s32 portPartyEntryExtra(s32 memberId, f32 x, f32 y, f32 z); /* party.c: player 4's companion slot */
void portPartyKillExtra(void);
int portCoopFollowerSaveId(int memberId);  /* second_player_pc.c: player 3's companion is never saved */
void portCoopNotice(const char* english);  /* second_player_pc.c: a notice over the picture */
int portCoopAbilitiesOn(void);             /* coop_abilities_pc.c: the "Moves for all" switch (the host's rule online) */
int portCoopAbilityRunning(void);          /* ... a companion's own field move runs (one move at a time) */

#define FOLLOWER_FORM(member) ((member) + PARTY_MEMBER_GOOMBELLA_FOLLOWER - PARTY_MEMBER_GOOMBELLA)
#define PARTNER_OF(form) ((form) - PARTY_MEMBER_GOOMBELLA_FOLLOWER + PARTY_MEMBER_GOOMBELLA)
#define IS_FOLLOWER_FORM(form) ((form) >= PARTY_MEMBER_GOOMBELLA_FOLLOWER && (form) <= PARTY_MEMBER_MS_MOWZ_FOLLOWER)

#define IDLE_BACK_FRAMES 600  /* no move this long: the trade goes back */
#define SCENE_FRAMES 2        /* Mario's keys off longer than this with no move running: a scene, back at once */
#define SCENE_MOVE_FRAMES 30  /* ... and this long with one running (a scene that never stopped it) */
#define FBAT_MODE_FIELD 1     /* fbatChangeMode's modes: the field, ... */
#define FBAT_MODE_BATTLE 5    /* ... a battle starting (fbat_setHit), ... */
#define FBAT_MODE_PAUSE 7     /* ... the pause menu */

static struct {
    PortBaton b;
    int partner;        /* P: the partner holding the place (h's companion's partner) */
    int formOut;        /* Mario's partner before, as a follower in h's companion slot (the place given up) */
    int saveFollower;   /* the save's follower id before the trade (player 3's companion: none) */
    int mapsPlayer2;    /* the controller (1 player 2's; 2 player 3's in Brothers mode) whose player walks the
                           place given up, 0 none */
    int wore;           /* the trade put the seat's look on P's place (lookBefore[1] taken off) */
    int wornHeld;       /* portCoopBatonSaveWorn: P's place's worn record set aside meanwhile (-1 none) */
    int pressNext;      /* the trade's own X: to Mario's controller this frame */
    int moved;          /* a move has run since the trade */
    int idle;           /* frames with no move running */
    int keysOff;        /* frames Mario's keys are off in a row */
    int starting;       /* frames left for the trade's own move to show (its X sent, the partner's swap and the
                           ride's mount turn Mario's keys off before yoshiGetStatus or the partner's flags say so) */
    const char* ending; /* a trade back asked for (its reason), done once no move runs and Mario stands; NULL none */
    char map[16];       /* the room it was made in */
} sB = {.wornHeld = -1};
static int sGuestSeat; /* a guest's game: the host's word, the seat (3, 4) holding the partner's place, 0 none */
/* the controllers' presses the baton took (eaten until let go): [port] */
static u32 sEaten[4];

static int guestGame(void) {
    return portStateSyncCoopGuest();
}

/* helper h's (1, 2) companion slot: the follower's (player 3's companion; a story follower is nobody's), the port's
 * companion slot (player 4's); -1 none */
static s32 companionSlot(int h) {
    if (h == 1) {
        return marioGetExtraPartyId();
    }
    return h == 2 ? PORT_PARTY_SLOT_COMPANION : -1;
}

/* helper h's own companion out now (not a story follower), NULL none */
static PartyEntry* ownCompanion(int h) {
    PartyEntry* party;
    if (h == 1 && portCoopStoryFollowerId() >= 0) {
        return NULL; /* (the story's follower is player 3's character then: no companion of theirs) */
    }
    party = partyGetPtr(companionSlot(h));
    return party != NULL && IS_FOLLOWER_FORM(party->currentMemberId) ? party : NULL;
}

/* helper h's seat is played: their controller here, or online their seat taken (a late controller is still theirs) */
static int seatHere(int h) {
    return portCoopPlayerHere(h + 1) || portStateSyncCoopSeatTaken(h + 2);
}

/* the partner's field move runs: Yoshi ridden, Vivian's shadow, a PM64 partner's carry or swim, a Pixl's ability */
static int partnerMoveRuns(void) {
    const PartyEntry* partner = partyGetPtr(marioGetPartyId());
    if (yoshiGetStatus() != 0 || portPm64Carried() || portPm64Swimming() || pixlFieldRunning() != 0) {
        return 1;
    }
    return partner != NULL && ((partner->flags & PARTY_FLAG_IS_BEING_USED) || partner->runMode == 3);
}

/* ... or a companion's own (one move at a time in the whole party): no trade starts or goes back meanwhile */
static int moveRuns(void) {
    return partnerMoveRuns() || portCoopAbilityRunning();
}

static int onGround(const MarioWork* mario) {
    return !(mario->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING)) && mario->airTimer == 0;
}

/* a look (port/spm.h's) on host's place carries Mario: Paper Mario 64's Parakarry, Sushie, Bow, and Lakilester
 * with "pm64_field" 0 (Full: his cloud carries Mario; 1 "Like their partner" is Flurrie's Gale Force); a riding
 * Pixl (Carrie, Dashell on Yoshi); the TTYD partners Yoshi and Vivian themselves */
static int lookCarries(int host, int look) {
    if (look > PORT_LOOK_LUIGI) {
        /* (one of Luigi's partners does his host's job: Patty on Yoshi carries, Screamy on Vivian hides Mario) */
        return host == PARTY_MEMBER_YOSHI || host == PARTY_MEMBER_VIVIAN;
    }
    if (look > PORT_LOOK_PIXL) {
        const PixlDef* d = pixlDef(look - PORT_LOOK_PIXL);
        return d != NULL && d->fieldMode == PIXL_FIELD_RIDE;
    }
    if (look > 0 && look < PM64_PARTNER_COUNT) {
        if (look == PM64_PARTNER_LAKILESTER) {
            const int* field = portSettingsDeclare("pm64_field", 0, 0, 1); /* (as pm64_field_pc.c declares it) */
            return field == NULL || *field == 0;
        }
        return look == PM64_PARTNER_PARAKARRY || look == PM64_PARTNER_SUSHIE || look == PM64_PARTNER_BOW;
    }
    return host == PARTY_MEMBER_YOSHI || host == PARTY_MEMBER_VIVIAN;
}

int portCoopBatonCarrying(int h) {
    const PartyEntry* party;
    if (h < 1 || h > 2 || gp == NULL || marioGetPtr() == NULL) {
        return 0;
    }
    if (sB.b.on && sB.b.h == h) {
        return 1; /* (the seat holding the partner's place: its X is the move's, or the way back) */
    }
    if ((party = ownCompanion(h)) == NULL) {
        return 0;
    }
    /* (portCoopLookOf: the look it is drawn in now, the seat's own pick or its place's; 0 the partner itself) */
    return lookCarries(PARTNER_OF(party->currentMemberId), portCoopLookOf(h + 1));
}

int portCoopBatonOn(void) {
    return sB.b.on || (guestGame() && sGuestSeat != 0);
}

int portCoopBatonSeat(void) {
    return sB.b.on ? sB.b.h + 2 : 0;
}

void portCoopBatonGuestWord(int seat) {
    seat = seat == 3 || seat == 4 ? seat : 0;
    if (seat != sGuestSeat) {
        printf("[coop] baton: the host's word, %s\n", seat != 0 ? (seat == 3 ? "P3 holds the partner's place"
                                                                              : "P4 holds the partner's place")
                                                                 : "no trade");
        fflush(stdout);
    }
    sGuestSeat = seat;
}

int portCoopBatonHelperSlot(int h, int* slot) {
    int held, mapsPlayer2;
    if (sB.b.on) {
        held = sB.b.h;
        mapsPlayer2 = sB.mapsPlayer2;
    } else if (guestGame() && sGuestSeat != 0) {
        held = sGuestSeat - 2;
        mapsPlayer2 = portCoopPartnerHelper() + 1;
    } else if (h == 1 && portCoopPartnerHelper() == 1 && marioGetPtr() != NULL) {
        /* (no trade: Brothers mode's player 3 walks the partner, second_player_pc.c; their seat maps to its place) */
        *slot = marioGetPartyId();
        return 1;
    } else {
        return 0;
    }
    if (marioGetPtr() == NULL) {
        return 0;
    }
    if (h == held) {
        *slot = marioGetPartyId();
        return 1;
    }
    if (mapsPlayer2 > 0 && h == mapsPlayer2 - 1 && h != held) {
        *slot = companionSlot(held); /* (the partner's player walks the place given up) */
        return 1;
    }
    return 0;
}

/* a member out in helper h's companion slot at pos: player 3's as second_player_pc.c's companionEntry puts it
 * (marioPartyEntry's follower, its pop-out hop undone: it stands), player 4's in the port's slot. NULL: none */
static PartyEntry* companionOut(int h, int form, const Vec* pos) {
    PartyEntry* party = NULL;
    if (h == 1) {
        const s32 slot = marioPartyEntry((PartyId)form);
        party = slot >= 0 ? partyGetPtr(slot) : NULL;
        if (party != NULL && party->runMode == 0 && party->motionStep == 1 && (party->flags & PARTY_FLAG_IS_JUMPING)) {
            partyClearJumpPara(party);
            party->moveSpeed = 0.0f;
            party->motionStep = 0;
        }
    } else if (h == 2 && portPartyEntryExtra(form, pos->x, pos->y, pos->z) >= 0) {
        party = partyGetPtr(PORT_PARTY_SLOT_COMPANION);
    }
    if (party != NULL) {
        party->position = *pos;
        party->trailPos = *pos;
    }
    return party;
}

static void companionGone(int h) {
    const s32 slot = companionSlot(h);
    if (h == 1 && slot >= 0) {
        partyKill2(slot); /* (forgotten: never brought back by the game as a story follower) */
    } else if (h == 2) {
        portPartyKillExtra();
    }
}

/* engine host's worn record set to v (the others kept as they are now) */
static void wornSetOne(int host, unsigned char v) {
    unsigned char worn[8];
    portMemberWornGet(worn);
    if (host >= 1 && host <= 7 && worn[host - 1] != v) {
        worn[host - 1] = v;
        portMemberWornSet(worn);
    }
}

static void refuse(int h, const char* why, const char* notice) {
    psndSFXOn("SFX_SYS_MENU_NG1");
    if (notice != NULL) {
        portCoopNotice(notice);
    }
    printf("[coop] baton: P%d's X refused (%s)\n", h + 2, why);
    fflush(stdout);
}

/* the field is Mario's to play: no battle, talk, scene, sequence change or menu; none of his moves under way */
static const char* cannotStart(const MarioWork* mario) {
    if (gp->inBattle || seqGetSeq() != SEQ_GAME || seqGetNextSeq() != SEQ_GAME) {
        return "not in the field";
    }
    if (gp->fbatData != NULL && gp->fbatData->mode != FBAT_MODE_FIELD) {
        return "a talk or a battle";
    }
    if (marioStGetSystemLevel() != 0 || !marioChkKey() || !marioChkCtrl()) {
        return "Mario has no control";
    }
    if (moveRuns()) {
        return "another move runs";
    }
    if (mario->flags & MARIO_FLAG_IS_8_BIT) {
        return "8-bit Mario";
    }
    if (!onGround(mario) || (mario->currMotionId != MARIO_MOTION_STAY && mario->currMotionId != MARIO_MOTION_WALK &&
                             mario->currMotionId != MARIO_MOTION_DASH)) {
        return "Mario is not standing or walking";
    }
    if (portPm64Swimming()) {
        return "in the water";
    }
    return NULL;
}

int portCoopBatonStart(int h) {
    MarioWork* mario = marioGetPtr();
    PartyEntry* companion;
    PartyEntry* partner;
    const PouchData* pouch = pouchGetPtr();
    const char* why;
    int form, member, before, look;
    Vec companionPos, partnerPos;
    if (h < 1 || h > 2 || gp == NULL || mario == NULL || pouch == NULL || guestGame() || !seatHere(h)) {
        return 0;
    }
    if (sB.b.on) {
        if (sB.b.h != h) {
            refuse(h, "another seat holds the partner's place", NULL);
            return 1;
        }
        if (sB.moved && !partnerMoveRuns()) {
            portCoopBatonEnd("X", 0); /* (the move has run and ended: X again gives the place back) */
            return 1;
        }
        return 0; /* (the move's X: the routing sends it to Mario's controller) */
    }
    if (!portCoopBatonCarrying(h) || (companion = ownCompanion(h)) == NULL) {
        return 0;
    }
    form = companion->currentMemberId;
    member = PARTNER_OF(form);
    if ((why = cannotStart(mario)) != NULL) {
        refuse(h, why, NULL);
        return 1;
    }
    if (!partyChkJoin((PartyId)member) || (pouch->partyData[member].flags & POUCH_PARTY_FLAG_AWAY)) {
        refuse(h, "not joined: a lent partner", "Not in the party yet.");
        return 1;
    }
    partner = partyGetPtr(marioGetPartyId());
    before = marioGetParty();
    if (partner == NULL || before < PARTY_MEMBER_GOOMBELLA || before > PARTY_MEMBER_MS_MOWZ) {
        refuse(h, "Mario has no partner out", NULL);
        return 1;
    }
    look = portCoopLookOf(h + 1);
    memset(&sB, 0, sizeof(sB));
    sB.wornHeld = -1;
    sB.b.h = h;
    sB.b.partnerBefore = before;
    sB.b.formBefore = form;
    sB.b.lookBefore[0] = look;
    sB.b.lookBefore[1] = portPartnerLookNow(member);
    portMemberWornGet(sB.b.wornBefore);
    sB.partner = member;
    sB.formOut = FOLLOWER_FORM(before);
    {
        const PartyEntry* follower = partyGetPtr(marioGetExtraPartyId());
        sB.saveFollower = portCoopFollowerSaveId(follower != NULL ? follower->currentMemberId : mario->prevPartyMemberId[1]);
    }
    sB.mapsPlayer2 = portCoopPartnerHelper() + 1;
    snprintf(sB.map, sizeof(sB.map), "%s", gp->currentMapName);
    companionPos = companion->position;
    partnerPos = partner->position;
    if (member != before) {
        PartyEntry* in;
        companionGone(h);
        portPartySwapPartner(member);
        if (marioGetParty() != member || (in = partyGetPtr(marioGetPartyId())) == NULL) {
            /* (refused by the game: everyone back as they were) */
            portPartySwapPartner(before);
            companionOut(h, form, &companionPos);
            memset(&sB, 0, sizeof(sB));
            sB.wornHeld = -1;
            refuse(h, "the partner couldn't come out", NULL);
            return 1;
        }
        in->position = companionPos; /* (where its player's companion stood) */
        in->trailPos = companionPos;
        companionOut(h, sB.formOut, &partnerPos);
    }
    if (look != sB.b.lookBefore[1]) {
        portPartnerLookWear(member, look); /* (the look the seat's companion was drawn in: 0 the partner itself) */
        sB.wore = 1;
    }
    sB.b.on = 1;
    sB.pressNext = 1;
    sB.starting = SCENE_MOVE_FRAMES;
    printf("[coop] baton: P%d takes the partner's place (%d), P2 walks %d\n", h + 2, member, sB.formOut);
    if (sB.wore) {
        printf("[coop] baton: partner %d's place wears look %d for the trade (was %d)\n", member, look,
               sB.b.lookBefore[1]);
    }
    fflush(stdout);
    return 1;
}

static void endNow(const char* why) {
    MarioWork* mario = marioGetPtr();
    const int h = sB.b.h;
    PartyEntry* partner;
    PartyEntry* out;
    Vec placePos, outPos;
    int hasPartner, outOurs, companionBack = 0;
    if (!sB.b.on) {
        return;
    }
    sB.b.on = 0; /* (first: nothing below asks the mapping while the slots change) */
    if (mario == NULL || gp == NULL) {
        memset(&sB, 0, sizeof(sB));
        sB.wornHeld = -1;
        return;
    }
    hasPartner = marioGetParty() == sB.partner;
    partner = partyGetPtr(marioGetPartyId());
    out = partyGetPtr(companionSlot(h));
    outOurs = out != NULL && out->currentMemberId == sB.formOut;
    placePos = partner != NULL ? partner->position : mario->position;
    outPos = outOurs ? out->position : mario->position;
    if (sB.wore) {
        /* (P's place as before the trade: a look picked for it meanwhile on the Party tab is undone too, as the
           trade's look was over it) */
        wornSetOne(sB.partner, sB.b.wornBefore[sB.partner - 1]);
    }
    if (sB.partner != sB.b.partnerBefore) {
        if (outOurs) {
            companionGone(h);
        }
        if (hasPartner) {
            PartyEntry* in;
            portPartySwapPartner(sB.b.partnerBefore);
            if (outOurs && (in = partyGetPtr(marioGetPartyId())) != NULL && marioGetParty() == sB.b.partnerBefore) {
                in->position = outPos; /* (where player 2 walked it) */
                in->trailPos = outPos;
            }
        }
        /* h's companion again where h walked the partner, if its slot is still the one the trade filled (a seat's
           new pick or second_player_pc.c's own rules put another there meanwhile: theirs stays) and its player plays;
           never a second of Mario's partner */
        /* (its player plays: the baton's frame ends the trade as "seat left" when they don't, so any other end is
           theirs still; a save's, inside the card's write, read their controller as gone that moment) */
        const int here = seatHere(h) || strcmp(why, "seat left") != 0;
        if (outOurs && here && marioGetParty() != sB.partner && partyGetPtr(companionSlot(h)) == NULL) {
            companionBack = companionOut(h, sB.b.formBefore, &placePos) != NULL;
        } else {
            printf("[coop] baton: P%d's companion not put back (ours %d, seat here %d, Mario's partner %d, the slot "
                   "%s)\n",
                   h + 2, outOurs, here, marioGetParty(), partyGetPtr(companionSlot(h)) != NULL ? "full" : "free");
        }
    } else {
        companionBack = 1; /* (a copy of the partner: it never left) */
    }
    printf("[coop] baton: P%d gives the partner's place back (%s): Mario's partner %d, P%d's companion %d\n", h + 2,
           why, marioGetParty(), h + 2, companionBack ? sB.b.formBefore : 0);
    fflush(stdout);
    memset(&sB, 0, sizeof(sB));
    sB.wornHeld = -1;
}

void portCoopBatonEnd(const char* why, int instant) {
    const MarioWork* mario = marioGetPtr();
    if (!sB.b.on) {
        return;
    }
    if (why == NULL || why[0] == '\0') {
        why = "asked";
    }
    if (instant || mario == NULL || (!moveRuns() && onGround(mario))) {
        endNow(why);
        return;
    }
    if (sB.ending == NULL) {
        printf("[coop] baton: P%d's trade back (%s) once the move ends\n", sB.b.h + 2, why);
        fflush(stdout);
    }
    sB.ending = why;
}

int portCoopBatonSaveId(int slotIndex, int memberId) {
    if (!sB.b.on) {
        return memberId;
    }
    if (slotIndex == 0) {
        return sB.b.partnerBefore;
    }
    /* (the follower's: player 3's trade put Mario's partner in the follower's slot; player 4's left it alone) */
    return slotIndex == 1 && sB.b.h == 1 ? sB.saveFollower : memberId;
}

void portCoopBatonSaveWorn(int pre) {
    unsigned char worn[8];
    if (!sB.b.on || !sB.wore || gp == NULL) {
        return;
    }
    if (pre) {
        portMemberWornGet(worn);
        sB.wornHeld = worn[sB.partner - 1];
        wornSetOne(sB.partner, sB.b.wornBefore[sB.partner - 1]);
    } else if (sB.wornHeld >= 0) {
        wornSetOne(sB.partner, (unsigned char)sB.wornHeld);
        sB.wornHeld = -1;
    }
}

/* the controllers' presses the baton takes: a press taken is the baton's until it is let go, so nothing else (the
 * helpers' L and R, the X routing) ever sees it, not even after the trade is gone */
static void eat(int port, u32 bits) {
    sEaten[port] |= bits;
}

static void eatFrame(void) {
    int p;
    for (p = 1; p < 4; p++) {
        const u32 taken = sEaten[p];
        if (taken == 0) {
            continue;
        }
        sEaten[p] &= gp->button[p] | gp->buttonNew[p]; /* (let go: theirs again from the next press) */
        gp->button[p] &= ~taken;
        gp->buttonNew[p] &= ~taken;
        gp->buttonUp[p] &= ~taken; /* (the letting go of a press taken is the baton's too) */
    }
}

/* the presses of this frame that are the baton's: the traded seat's L or R and trading-back X, player 2's L and R
 * while they walk the place given up (their partner swap would take the partner from the seat holding it) */
static void pressesFrame(void) {
    const int p = sB.b.h + 1;
    const u32 shoulders = PAD_TRIGGER_L | PAD_TRIGGER_R;
    if (guestGame()) {
        return;
    }
    if (gp->buttonNew[p] & shoulders) {
        eat(p, gp->button[p] & shoulders);
        portCoopBatonEnd("L/R", 0);
    } else if ((gp->buttonNew[p] & PAD_BUTTON_X) && sB.moved && !partnerMoveRuns()) {
        eat(p, PAD_BUTTON_X);
        portCoopBatonEnd("X", 0);
    }
    if (sB.b.on && sB.mapsPlayer2 > 0 && (gp->button[sB.mapsPlayer2] & shoulders)) {
        eat(sB.mapsPlayer2, gp->button[sB.mapsPlayer2] & shoulders);
    }
}

void portCoopBatonFrame(void) {
    MarioWork* mario = marioGetPtr();
    PartyEntry* out;
    int run;
    if (gp == NULL) {
        return;
    }
    if (!guestGame()) {
        sGuestSeat = 0; /* (no host's word outside a guest's game) */
    }
    if (!sB.b.on) {
        eatFrame();
        return;
    }
    if (mario == NULL) {
        memset(&sB, 0, sizeof(sB));
        sB.wornHeld = -1;
        return;
    }
    /* at once, whatever runs: before the battle reads its partner, the scene or room its party, the save its ids */
    if (gp->inBattle || (gp->fbatData != NULL && gp->fbatData->mode == FBAT_MODE_BATTLE)) {
        endNow("battle");
        eatFrame();
        return;
    }
    if (seqGetSeq() != SEQ_GAME || seqGetNextSeq() != SEQ_GAME) {
        endNow("scene");
        eatFrame();
        return;
    }
    if (strncmp(sB.map, gp->currentMapName, sizeof(sB.map)) != 0) {
        endNow("room");
        eatFrame();
        return;
    }
    if (!seatHere(sB.b.h)) {
        endNow("seat left");
        eatFrame();
        return;
    }
    if (!portCoopAbilitiesOn()) {
        portCoopBatonEnd("switch off", 0);
    }
    out = partyGetPtr(companionSlot(sB.b.h));
    if (out == NULL || out->currentMemberId != sB.formOut) {
        endNow("companion changed"); /* (someone else's rule took the place given up: a pick, a story follower) */
        eatFrame();
        return;
    }
    if (sB.starting > 0) {
        sB.starting--;
    }
    run = moveRuns() || (sB.starting > 0 && !sB.moved); /* (the trade's own move on its way) */
    if (marioGetParty() != sB.partner && !run) {
        endNow("partner changed"); /* (Mario's player swapped partners: the quick swap, the menu) */
        eatFrame();
        return;
    }
    {
        /* a scene: Mario's keys off, a talk; the pause menu, a menu, an item or a Save Block's question over the
           field (the system level) are none (a save itself: cardmgr.c's) */
        const int fbatMode = gp->fbatData != NULL ? gp->fbatData->mode : FBAT_MODE_FIELD;
        const int menu = marioStGetSystemLevel() != 0 || fbatMode == FBAT_MODE_PAUSE;
        /* (Mario's keys are off for the whole of a ride of the partner's place, Yoshi's: the ride itself, not a
           scene, so then only his control taken or the field's mode tells one) */
        const int keys = marioChkKey() || partnerMoveRuns();
        const int scene = !menu && (!keys || !marioChkCtrl() || fbatMode != FBAT_MODE_FIELD);
        sB.keysOff = scene ? sB.keysOff + 1 : 0;
        if ((sB.keysOff > SCENE_FRAMES && !run) || sB.keysOff > SCENE_MOVE_FRAMES) {
            printf("[coop] baton: a scene (keys %d, control %d, field mode %d, yoshi %d, a move %d, moved %d, %d "
                   "frames)\n",
                   marioChkKey() ? 1 : 0, marioChkCtrl() ? 1 : 0, fbatMode, (int)yoshiGetStatus(), run, sB.moved,
                   sB.keysOff);
            endNow("scene");
            eatFrame();
            return;
        }
    }
    if (partnerMoveRuns()) {
        sB.moved = 1;
        sB.idle = 0;
    } else if (++sB.idle >= IDLE_BACK_FRAMES) {
        portCoopBatonEnd("no move", 0);
    }
    pressesFrame();
    if (sB.b.on && sB.ending != NULL && !run && onGround(mario)) {
        endNow(sB.ending);
    }
    if (sB.b.on && sB.pressNext) {
        /* the trade's own X: the move starts at once (marioUseParty's press, Mario's controller) */
        sB.pressNext = 0;
        gp->button[0] |= PAD_BUTTON_X;
        gp->buttonNew[0] |= PAD_BUTTON_X;
    }
    eatFrame();
}
