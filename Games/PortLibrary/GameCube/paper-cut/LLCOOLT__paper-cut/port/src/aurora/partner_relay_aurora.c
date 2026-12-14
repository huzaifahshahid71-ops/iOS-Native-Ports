/* The partner relay's free switch (docs/PLAYERS.md "Players 3 and 4"; second_player_pc.c portCoopPartnerRelay).
 *
 * With three or four players the partner's battle turns go round players 2, 3 and 4. When player 3's or 4's turn
 * opens on the partner, their own companion comes in first, at no cost, as Quick Change does: the menu's own partner
 * change (act 5, operation 0, as the computer's versus side enters it), picked for them on the command's first frame,
 * with the turn kept (move state 3, Quick Change's). Then the menu opens again on the companion, theirs to play.
 * Nothing new crosses online: only the choosing game's menu picks it, and its pick goes to the others as any choice
 * does (the move state with it). The battle's record doesn't count it as a change of the players' own (a challenge's
 * "no partner changes"). Bosses and story fights that forbid partner changes keep the partner out; a companion who is
 * down stays out. Mario's partner is back after the battle (battle_seq_end.c, portCoopRelayFieldPartner). */
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/statesync.h"
#include "battle/battle.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_unit.h"

#include <stdio.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static int sFresh;    /* a command just began (BattleCommandInit): its first frame of input is next */
static int sSwitched; /* this command is the relay's free switch: its last step keeps the turn */

static int lecture(const BattleWork* wp) {
    return (wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_JUMP | BATTLE_FLAG_LECTURE_HAMMER |
                         BATTLE_FLAG_LECTURE_SPECIAL | BATTLE_FLAG_LECTURE_MENU | BATTLE_FLAG_LECTURE_STEP2)) != 0;
}

static int commandInitPre(BattleWork** wp) {
    (void)wp;
    sFresh = 1;
    sSwitched = 0;
    return 0;
}

static int commandInputPre(s32* r, void** work) {
    BattleWork* wp = (BattleWork*)*work;
    BattleCommand* cmd;
    BattleUnit* unit;
    int kind;
    (void)r;
    if (!sFresh || wp == NULL) {
        return 0;
    }
    sFresh = 0;
    cmd = &wp->commandMenu;
    unit = BattleGetUnitPtr(wp, wp->activeUnitId);
    if (unit == NULL || cmd->state != 0 || cmd->attackAudience || lecture(wp) ||
        ((s8)(u8)unit->moveState >= 5 && (s8)(u8)unit->moveState <= 9) ||
        (kind = portCoopRelaySwitch(wp, unit)) == 0) {
        return 0;
    }
    /* (the menu's last step makes the change: its state 29, _btlcmd_SetAttackEvent's partner change) */
    cmd->cancelled = 0;
    cmd->actType = 5;
    cmd->operationType = 0;
    cmd->partyKind = kind;
    wp->flags |= BATTLE_FLAG_ACT_DECIDED;
    cmd->state = 29;
    sSwitched = 1;
    return 0;
}

static void commandInputPost(s32* r, void* work) {
    BattleWork* wp = (BattleWork*)work;
    BattleUnit* unit;
    if (!sSwitched || r == NULL || *r == 0 || wp == NULL) {
        return;
    }
    sSwitched = 0;
    unit = BattleGetUnitPtr(wp, wp->activeUnitId);
    if (unit == NULL) {
        return;
    }
    unit->moveState = 3; /* (Quick Change's: the partner coming in has the turn) */
    if (wp->actRecord.partnerPartyChanges > 0) {
        wp->actRecord.partnerPartyChanges--; /* (not the players' own change) */
    }
    printf("[coop] relay: the free switch is made (partner kind %d), the turn kept\n", (int)wp->commandMenu.partyKind);
    fflush(stdout);
}

void portCoopRelayRegister(void) {
    portModHostAddHook(0, kSlot_BattleCommandInit, (void*)commandInitPre);
    portModHostAddHook(0, kSlot_BattleCommandInput, (void*)commandInputPre);
    portModHostAddHook(1, kSlot_BattleCommandInput, (void*)commandInputPost);
}
