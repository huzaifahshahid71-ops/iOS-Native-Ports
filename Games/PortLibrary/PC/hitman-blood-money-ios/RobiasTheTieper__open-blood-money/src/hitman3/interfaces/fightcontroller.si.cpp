#include "hitman3/characters/fightcontroller.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/globals/globals.h"

static inline ZFightController *GetFightController() {
    REF rFightController = GetHM3GameData()->GetFightController();
    return static_cast<ZFightController *>(ZEventBuffer::Instance().ConvEventRefToPtr(rFightController));
}

// 0x0040ff50: Fightcontroller__Attackingtarget (96 bytes)
eAttackStyle Fightcontroller__Attackingtarget(REF rAttacker, int channel, REF rTarget) {
    return static_cast<eAttackStyle>(GetFightController()->AttackingTarget(rAttacker, channel, rTarget));
}

// 0x0040ffb0: Fightcontroller__Requestcoverfire (80 bytes)
void Fightcontroller__Requestcoverfire(REF rActor, REF rTarget) {
    GetFightController()->RequestCoverFire(rActor, rTarget);
}

// 0x00410000: Fightcontroller__Huntingtarget (96 bytes)
void Fightcontroller__Huntingtarget(REF rAttacker, int channel, REF rTarget) {
    GetFightController()->HuntingTarget(rAttacker, channel, rTarget);
}

// 0x00410060: Fightcontroller__Standby (96 bytes)
void Fightcontroller__Standby(REF rAttacker, int channel, REF rTarget) {
    GetFightController()->Standby(rAttacker, channel, rTarget);
}

// 0x004100c0: Fightcontroller__Updatetargetinfo (96 bytes)
void Fightcontroller__Updatetargetinfo(REF rAttacker, REF rTarget, REF rDress) {
    GetFightController()->UpdateTargetInfo(rAttacker, rTarget, rDress);
}

// 0x00410120: Fightcontroller__Signoff (64 bytes)
void Fightcontroller__Signoff(REF rAttacker) {
    GetFightController()->SignOff(rAttacker);
}

// 0x00410160: Fightcontroller__Querytarget (104 bytes)
REF Fightcontroller__Querytarget(REF rAttacker, int channel) {
    ZFightController *pController = GetFightController();
    if (pController)
        return pController->QueryTarget(rAttacker, channel);
    return 0;
}

// 0x004101c8: Fightcontroller__Querytargetclose (88 bytes)
REF Fightcontroller__Querytargetclose(REF rAttacker) {
    ZFightController *pController = GetFightController();
    if (pController)
        return pController->QueryTarget(rAttacker, ZFightController::CHANNEL_Any);
    return 0;
}

// 0x00410220: Fightcontroller__Queryshouldattack (100 bytes)
unsigned char Fightcontroller__Queryshouldattack(REF rAttacker, REF rTarget) {
    ZFightController *pController = GetFightController();
    if (pController)
        return pController->QueryShouldAttack(rAttacker, rTarget);
    return 1;
}

// 0x00410284: Fightcontroller__Iscombathappening (64 bytes)
unsigned char Fightcontroller__Iscombathappening() {
    REF rFightController = GetHM3GameData()->GetFightController();
    ZFightController *pFightController =
        static_cast<ZFightController *>(ZEventBuffer::Instance().ConvEventRefToPtr(rFightController));
    return pFightController ? pFightController->IsCombatHappening() : false;
}

// 0x004102c4: Fightcontroller__Requestnewposition (84 bytes)
void Fightcontroller__Requestnewposition(REF rAttacker) {
    ZFightController *pController = GetFightController();
    if (pController)
        pController->RequestNewPosition(rAttacker);
}

