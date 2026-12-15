// Legend rank (Enhancements tab; port/include/port/legend_rank.h, port/src/common/legend_rank_pc.c,
// docs/LEGEND_RANK.md): a fourth partner rank after Ultra, from Merlon. A rule change: Console-accurate turns it
// off, and it is off online.
#include "port/settings.h"

namespace {

const bool sAdded = [] {
  portSettingsDeclare("rules_legend_rank", 0, 0, 1);
  portSettingsAddToggle("Enhancements", "Legend rank",
                        "A fourth partner rank after Ultra: once Bonetail is beaten and every "
                        "partner is Ultra, Merlon awakens it for 6 Shine Sprites, with more HP "
                        "and a new move. Off online.",
                        PORT_SETTING_CHANGES_PLAY | PORT_SETTING_CHANGES_SAVES, "rules_legend_rank",
                        "legend rank partner merlon shine sprites ultra super upgrade fourth new move hp pit bonetail");
  return true;
}();

} // namespace
