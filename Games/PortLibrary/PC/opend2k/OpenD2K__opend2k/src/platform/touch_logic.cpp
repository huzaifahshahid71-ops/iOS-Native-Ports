#include "platform/touch_logic.hpp"

#include "platform/rally_ui.hpp"

namespace d2k::platform {

CommandButtons commandButtons(const game::World& w, int side, bool attackMoveRule, bool rallyOption) {
    CommandButtons c;
    if (side < 0 || side >= game::kMaxSides) return c;
    const game::Side& s = w.sides()[static_cast<std::size_t>(side)];
    if (attackMoveRule)
        for (int i = s.firstUnit; i != -1 && !c.attackMove; i = s.nextObject(i)) {
            const game::Unit& u = s.units[i];
            // Armed units only: an unarmed one (harvester, MCV, engineer ...) would just move (World::processAttackMoveOrder).
            if (u.selected && !(u.flags & game::unit_flags::kExcluded) && w.unitTemplate(u).primaryWeapon != -1)
                c.attackMove = true;
        }
    if (rallyOption) {
        const int bi = selectedRallyFactory(w, side);
        int tx = 0, ty = 0;
        c.rally = bi >= 0;
        c.clearRally = bi >= 0 && w.rallyPoint(side, bi, tx, ty);
    }
    return c;
}

}  // namespace d2k::platform
