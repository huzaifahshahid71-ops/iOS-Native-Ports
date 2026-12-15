/* Mario alone (port/include/port/alone.h): the partner out sent to rest, kept in the file, ended by any partner
 * coming out; brought back when a scene has them speak, or when another player (or Brothers mode's Luigi) joins. */
#include "port/alone.h"
#include "port/brothers.h"
#include "port/gameplus.h"
#include "port/players.h"
#include "port/save_words.h"
#include "port/statesync.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>

_Static_assert(PORT_GSW_ALONE_FIRST == PORT_GSW_ALONE_LAST, "Mario alone: one byte");

#define ALONE_BIT 0x01

int portAloneOn(void) {
    return gp != NULL && (swByteGet(PORT_GSW_ALONE_FIRST) & ALONE_BIT) != 0;
}

static void setOn(int on, const char* why, int partner) {
    const int was = swByteGet(PORT_GSW_ALONE_FIRST);
    const int now = on ? (was | ALONE_BIT) : (was & ~ALONE_BIT);
    if (now != was) {
        swByteSet(PORT_GSW_ALONE_FIRST, now);
        printf("[alone] %s: %s (partner %d)\n", on ? "Mario goes alone" : "alone ends", why, partner);
        fflush(stdout);
    }
}

/* a partner who can come out (joined, not away) */
static int canCome(int id) {
    const PouchData* pouch = pouchGetPtr();
    return pouch != NULL && id >= 1 && id <= 7 && (pouch->partyData[id].flags & POUCH_PARTY_FLAG_JOINED) &&
           !(pouch->partyData[id].flags & POUCH_PARTY_FLAG_AWAY);
}

/* the partner to bring back: the one who rested (as the game remembers them), else the first here in the menu's
   order; 0 none */
static int lastPartner(void) {
    const MarioWork* mario = marioGetPtr();
    int i;
    if (mario != NULL && canCome(mario->prevPartyMemberId[0])) {
        return mario->prevPartyMemberId[0];
    }
    for (i = 0; i < PORT_PARTNER_MENU_COUNT; i++) {
        if (canCome(gPortPartnerMenuOrder[i])) {
            return gPortPartnerMenuOrder[i];
        }
    }
    return 0;
}

/* Mario's game on its own: nobody else playing (the partner may be player 2's), no Brothers mode's Luigi */
static int solo(void) {
    return portCoopPlayers() <= 1 && !portStateSyncCoopOn() && !portStateSyncCoopGuest() && !portBrothersOn();
}

int portAloneCurrent(int current) {
    return portAloneOn() ? 0 : current;
}

int portAloneOffered(void) {
    const MarioWork* mario = marioGetPtr();
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle || mario == NULL || mario->characterId != 0 || !solo()) {
        return 0;
    }
    if (portAloneOn()) {
        return 1;
    }
    return (!marioBgmodeChk() ? marioGetParty() : mario->prevPartyMemberId[0]) > 0;
}

static int sAsked;

void portAloneAsk(void) {
    sAsked = 1;
}

int portAloneTake(void) {
    const int asked = sAsked;
    sAsked = 0;
    return asked;
}

void portAloneBegin(int last) {
    MarioWork* mario = marioGetPtr();
    if (mario != NULL && last >= 1 && last <= 7) {
        mario->prevPartyMemberId[0] = (s8)last; /* (remembered: the one a pick of "back" or a scene brings) */
    }
    setOn(1, "the partner rests", last);
}

void portAlonePartnerOut(int member) {
    if (member >= 1 && member <= 7 && portAloneOn()) {
        setOn(0, "a partner came out", member);
    }
}

int portAloneKeepAway(int slot) {
    if (slot == 0 && portAloneOn()) {
        static int sLogged;
        if (!sLogged) {
            sLogged = 1;
            printf("[alone] a room's entrance keeps Mario alone (the previous partner stays away)\n");
            fflush(stdout);
        }
        return 1;
    }
    return 0;
}

void portAloneSceneNeedsPartner(const char* why) {
    const MarioWork* mario = marioGetPtr();
    int last;
    if (!portAloneOn() || mario == NULL || mario->characterId != 0 || mario->currPartySlotId[0] >= 0 ||
        marioBgmodeChk()) {
        return;
    }
    last = lastPartner();
    printf("[alone] %s: partner %d back for the scene\n", why, last);
    fflush(stdout);
    if (last > 0) {
        marioPartyEntry((PartyId)last); /* (partyEntryMain ends alone) */
    }
    setOn(0, why, last);
}

int portAloneLoadPartner(int saved) {
    MarioWork* mario = marioGetPtr();
    if (!portAloneOn() || saved < 1 || saved > 7) {
        return saved;
    }
    if (mario != NULL) {
        mario->prevPartyMemberId[0] = (s8)saved;
    }
    printf("[alone] the file is alone: partner %d stays away\n", saved);
    fflush(stdout);
    return 0;
}

int portAloneRecall(void) {
    int last;
    if (!portAloneOn() || solo()) {
        return -1;
    }
    last = lastPartner();
    setOn(0, "another player (or Brothers mode) joined", last);
    return last > 0 ? last : -1;
}
