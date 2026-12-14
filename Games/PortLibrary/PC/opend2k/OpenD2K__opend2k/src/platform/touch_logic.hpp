#pragma once
// Which context buttons the touch command bar (platform/touch_controls.hpp) and the gamepad's command ring show for
// the current selection. Pure (World only) so game_test can check it. Not original: attack-move and factory rally
// points are OpenD2K additions behind their settings (ModDB, foxtrot2novmbr 2026-12-08: no way to use them by touch).

#include "game/world.hpp"

namespace d2k::platform {

struct CommandButtons {
    bool attackMove = false;  // Attack-move: an own armed unit is selected (and the multiplayer lobby rule allows it)
    bool rally = false;       // Rally point: exactly one own factory selected (no units) and rally points are on
    bool clearRally = false;  // Clear rally: as `rally`, and that factory has a point
};

// side = the local player's side; attackMoveRule = Session::touchAttackMoveRule() (single player: always true, the
// desktop option does not apply to the touch button; multiplayer: the lobby rule); rallyOption = Settings::rallyPoints.
CommandButtons commandButtons(const game::World& w, int side, bool attackMoveRule, bool rallyOption);

}  // namespace d2k::platform
