/* Crowd Control's commands done in the battle (port/include/port/crowd.h):
 * through the audience's own functions, as the crowd does on its own. The
 * chat thread leaves its commands in a few slots; the battle frame takes one a frame. */
#include "port/crowd.h"
#include "port/replay.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "battle/battle_break_slot.h"
#include "mario/mario_pouch.h"
#include "system.h"
#include <stdio.h>

/* the commands waiting, -1 a free slot (__atomic: the chat thread fills them). One slot dropped every command heard
   while one waited (a Bingo held for the slot's spin, a boss's entrance): taken from the chat, counted, never done */
#define WAIT_SLOTS 16
static int sWaiting[WAIT_SLOTS] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

/* into the first free slot (0: all full, the command dropped) */
static int waitPut(int command) {
    int i;
    for (i = 0; i < WAIT_SLOTS; i++) {
        int none = -1;
        if (__atomic_compare_exchange_n(&sWaiting[i], &none, command, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
            return 1;
        }
    }
    return 0;
}
static unsigned sBattleFrames;
static unsigned sChatTaken; /* the chat's commands taken so far (__atomic: the chat thread counts) */

void portCrowdPush(int command) {
    if (command >= 0 && command < PORT_CROWD_COUNT && !portReplayActive()) {
        waitPut(command);
        __atomic_add_fetch(&sChatTaken, 1u, __ATOMIC_SEQ_CST);
    }
}

unsigned portCrowdChatTaken(void) {
    return __atomic_load_n(&sChatTaken, __ATOMIC_SEQ_CST);
}

void portCrowdPushGame(int command) {
    if (command >= 0 && command < PORT_CROWD_COUNT && !portReplayActive()) {
        waitPut(command);
    }
}

unsigned portCrowdBattleFrames(void) {
    return __atomic_load_n(&sBattleFrames, __ATOMIC_RELAXED);
}

/* Someone in the stands holds up item to throw (BattleAudienceItemOn, as the
 * crowd's own random throws pick a seat). */
static void crowdThrow(u16 item) {
    s32 tries;
    for (tries = 0; tries < 200; tries++) {
        if (BattleAudienceItemOn(irand(200), item, 100) == TRUE) {
            return;
        }
    }
}

static void crowdStarPower(s32 delta) {
    PouchData* pouch = pouchGetPtr();
    s32 sp = pouch->currentSP + delta;
    if (sp > pouch->maximumSP) {
        sp = pouch->maximumSP;
    }
    if (sp < 0) {
        sp = 0;
    }
    pouch->currentSP = (s16)sp;
}

/* the Bingo slot between spins: no spin running, its message done */
static int slotIdle(void) {
    BreakSlotWork* slot = BattleBreakSlotGetPtr();
    return slot->phase == 0 && slot->evt == NULL;
}

/* the first command waiting that can be done now (a Bingo waits for the slot's spin, the others go past it); -1
   none */
static int waitTake(void) {
    const int bingoOk = slotIdle();
    int i;
    for (i = 0; i < WAIT_SLOTS; i++) {
        int c = __atomic_load_n(&sWaiting[i], __ATOMIC_SEQ_CST);
        const int was = c;
        if (c < 0 || (c == PORT_CROWD_BINGO && !bingoOk)) {
            continue;
        }
        if (__atomic_compare_exchange_n(&sWaiting[i], &c, -1, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
            return was;
        }
    }
    return -1;
}

void portCrowdBattleFrame(void) {
    static const u16 kGifts[] = {ITEM_MUSHROOM, ITEM_HONEY_SYRUP, ITEM_FIRE_FLOWER};
    BattleAudience* audience = BattleAudienceBaseGetPtr();
    int command;

    __atomic_add_fetch(&sBattleFrames, 1, __ATOMIC_RELAXED);
    /* scripted moments (a boss's entrance, Hooktail's...) and the wide stages: not now */
    if (audience->flags & AUDIENCE_FLAG_FROZEN || _battleWorkPointer->flags & BATTLE_FLAG_WIDE_STAGE) {
        return;
    }
    command = waitTake(); /* (a Bingo below waits for the slot) */
    if (command >= 0) {
        printf("[crowd] command %d\n", command);
        fflush(stdout);
    }
    switch (command) {
        case PORT_CROWD_GIFT:
            crowdThrow(kGifts[irand(3)]);
            break;
        case PORT_CROWD_ROCK:
            crowdThrow(irand(2) ? ITEM_AUDIENCE_ROCK : ITEM_AUDIENCE_CAN);
            break;
        case PORT_CROWD_STAR:
            crowdStarPower(25);
            break;
        case PORT_CROWD_DRAIN:
            crowdStarPower(-25);
            break;
        case PORT_CROWD_BINGO:
            /* every card turned (BattleBreakSlot_PointInc, as Stylish moves do); the
             * battle starts the spin between turns (BattleBreakSlot_CheckReaction).
             * Only while the slot is idle (above): a card turned during a spin
             * (phases 1-8) or its message would stall the reels. */
            {
                int turns; /* (bounded: a hooked PointInc that doesn't turn one can't hang the battle) */
                for (turns = 0; turns < 3 && pouchGetPtr()->starPowersObtained != 0 &&
                                BattleBreakSlotGetPtr()->reelNo < 3;
                     turns++) {
                    BattleBreakSlot_PointInc();
                }
            }
            break;
        case PORT_CROWD_CHEER:
            BattleAudienceJoySACLecture(); /* a cheer and the crowd jumping */
            break;
        case PORT_CROWD_LEAVE:
            BattleAudienceAddAudienceNum(-5);
            break;
        case PORT_CROWD_JOIN:
            BattleAudienceAddAudienceNum(5);
            break;
        default:
            break;
    }
}
