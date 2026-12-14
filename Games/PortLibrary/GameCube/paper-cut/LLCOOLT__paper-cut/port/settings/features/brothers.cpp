// Brothers mode (Multiplayer tab; port/include/port/brothers.h,
// docs/BROTHERS.md): Luigi joins Mario as a second hero, played by the
// second controller, in the field and in battle.
#include "port/brothers.h"
#include "port/settings.h"

namespace {

struct BrothersSettings {
  BrothersSettings() {
    portSettingsDeclare("brothers_mode", 0, 0, 1);
    portSettingsDeclare("brothers_luigi_partner", 0, 0, 1);
    // Brothers mode and Luigi as the partner, one choice (settings merge 14); both keys stay as saved
    static const char* const kBrothers[] = {"Off", "Luigi beside Mario", "Luigi in the partner's place"};
    portSettingsAddChoiceOf("Multiplayer", "Brothers mode",
                            "Luigi joins Mario as a second hero with his own turn, HP and FP in battle, played by "
                            "player 2 ({START} on another controller) or following Mario when alone. Turns Play as "
                            "off. Saves are not changed.",
                            PORT_SETTING_CHANGES_PLAY, "brothers_mode_choice",
                            [] {
                              const int* on = portSettingsFind("brothers_mode");
                              const int* partner = portSettingsFind("brothers_luigi_partner");
                              return on == nullptr || *on == 0 ? 0 : partner != nullptr && *partner != 0 ? 2 : 1;
                            },
                            [](int v) {
                              if (int* on = portSettingsFind("brothers_mode")) {
                                *on = v > 0 ? 1 : 0;
                              }
                              if (int* partner = portSettingsFind("brothers_luigi_partner"); partner != nullptr && v > 0) {
                                *partner = v == 2 ? 1 : 0;
                              }
                            },
                            kBrothers, 3,
                            "brothers luigi mario second hero player 2 p2 co-op coop multiplayer partner slot replace");
    // Bros. Attacks (port/include/port/bros_attacks.h): the brothers' combo moves, a "Bros." entry in battle
    portSettingsDeclare("bros_attacks", 1, 0, 2);
    static const char* const kBrosChoices[] = {"Off", "Through the story", "All at once"};
    portSettingsAddChoice("Multiplayer", "Bros. Attacks",
                          "With Brothers mode on, a Bros. entry in battle for combo moves that "
                          "take both brothers' turns and cost FP: {A} for Mario and {B} for "
                          "Luigi, or each player their own {A}. Not online.",
                          PORT_SETTING_CHANGES_PLAY, "bros_attacks", kBrosChoices, 3,
                          "bros attacks brothers combo mario and luigi bounce hammer relay spin fire quake");
    portSettingsSetShown("bros_attacks", [] { return portBrothersSetting(); });
  }
} sBrothers;

} // namespace
