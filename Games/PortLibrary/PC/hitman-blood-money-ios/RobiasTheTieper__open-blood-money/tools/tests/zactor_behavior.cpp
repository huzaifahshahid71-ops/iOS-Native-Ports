#include "engine/geomsextend/zactor.h"
#include <cassert>
#include <cstddef>
#include <cstring>

ZPropertyInfo ZActor::Info = { 0, 0, 0 };
static char s_ClassInfo[64];
ZGEOMCLASSINFO &ZActor::m_OldClassInfo = *reinterpret_cast<ZGEOMCLASSINFO *>(s_ClassInfo);
TypeID ZActor::m_Id = 0;
TypeID ZActor::m_Mask = 0;

float vnorm(float *) { return 0.0f; }
template <class T, class U, class V> bool PullToValue(T &, U, V) { return false; }
template bool PullToValue<float, float, float>(float &, float, float);
void ZActor::UpdateBanking(LocomotionInfo *) {}
int Locomotion::ZTransition::addSubTransition(ZAnimTemplatesNames &, const char *) { return 0; }
bool ZAnimTemplatesNames::FindAnimVariationHandle(ZAnimVariationHandle &, const char *) const { return false; }
Locomotion::ZSet *Locomotion::ZMoveSets::m_pSets[15];

int main() {
    assert(offsetof(ZActor, m_rHero) == 0x3a4);
    assert(offsetof(ZActor, m_fMoveSpeedMultiplier) == 0x560);
    assert(offsetof(ZActor, m_fEndDist) == 0x584);
    assert(offsetof(ZActor, m_fPathNotifyNext) == 0x58c);
    assert(offsetof(ZActor, m_ActorState) == 0x592);
    assert(offsetof(ZActor, flags) == 0x888);
    assert(offsetof(ZActor, m_rActorList) == 0x894);

    ZActor actor;
    std::memset(&actor, 0, sizeof(actor));
    actor.SetHero(0x12345678);
    assert(actor.m_rHero == 0x12345678);
    actor.m_ActorState = ZActor::ACTORSTATE_SLEEPING;
    assert(actor.GetActorState() == ZActor::ACTORSTATE_SLEEPING);
    actor.SetStopDistance(2.5f);
    assert(actor.m_fEndDist == 2.5f);
    actor.m_fPathNotify = 7.0f;
    actor.SetPathNotify(12.0f);
    assert(actor.m_fPathNotifyNext == 12.0f && actor.m_fPathNotify == 7.0f);
    actor.SetMoveSpeedMultiplier(0.75f);
    assert(actor.m_fMoveSpeedMultiplier == 0.75f);
    actor.m_rActorList = 0x87654321;
    assert(actor.GetActorList() == 0x87654321);

    typedef void (ZActor::*Setter)(bool);
    const Setter setters[] = { &ZActor::EnablePathFinder,
        &ZActor::SetShootIntoGroundInFullbody, &ZActor::SetPathNotifySyncToCycle,
        &ZActor::SetStayInsidePath };
    const unsigned int masks[] = { 1u << 7, 1u << 2, 1u << 6, 1u << 9 };
    for (unsigned i = 0; i < 4; ++i) {
        actor.flags.m_Mask1 = 0;
        (actor.*setters[i])(true);
        assert(actor.flags.m_Mask1 == masks[i]);
        actor.flags.m_Mask1 = ~0u;
        (actor.*setters[i])(false);
        assert(actor.flags.m_Mask1 == ~masks[i]);
    }
}
