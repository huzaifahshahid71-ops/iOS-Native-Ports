// Rank-up preview (Enhancements tab; port/include/port/rankup_preview.h, port/src/common/rankup_preview_pc.c):
// Merlon's partner list shows the move each partner learns at its next rank, its FP and what it does. Draw only.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("rankup_preview", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Rank-up moves",
                        "At Merlon's, beside the partner list: the move each partner learns at its next rank, its FP "
                        "cost and what it does.",
                        0, "rankup_preview",
                        "merlon rank up preview partner move fp shine sprites super ultra legend chet rippo");
  portSettingsSetInside("Rank-up moves", "Legend rank"); // (in Legend rank's panel: Partners and badges holds 8)
  return true;
}();

} // namespace
