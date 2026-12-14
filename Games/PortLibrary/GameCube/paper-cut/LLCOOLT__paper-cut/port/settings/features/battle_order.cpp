// Turn order and enemy intent (Accessibility, "battle_order"): the settings row. The work is
// port/src/common/battle_order_pc.c (port/include/port/battle_order.h).
#include "port/battle_order.h"
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portBattleOrderSetting();
  static const char* const kChoices[] = {"Off", "Who acts next", "Who acts next and what enemies will do"};
  portSettingsAddChoice("Accessibility", "Turn order",
                        "Shows in battle who acts next and, with enemies' moves, what each enemy "
                        "will do. It only shows: battles play the same.",
                        0, "battle_order", kChoices, 3,
                        "turn order initiative next who acts enemy intent intention telegraph predict attack move "
                        "plan battle accessibility");
  return true;
}();

} // namespace
