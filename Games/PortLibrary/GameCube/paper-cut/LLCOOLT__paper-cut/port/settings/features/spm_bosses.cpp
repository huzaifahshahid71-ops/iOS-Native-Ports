// Super Paper Mario's bosses in Star Haven (port/include/port/spm_bosses.h): their row, its own setting, on by default
// and tagged Experimental (settings_layout.cpp places it in Games and mods > Super Paper Mario). The game's side:
// port/src/aurora/spm_bosses_aurora.c.
//
// How the Pixls join (port/include/port/spm.h portSpmPixlJoinByBoss), in its row's panel (Your games holds 8 rows):
// won from their bosses here (the main way), with their partner, or all from the start, as the
// Paper Mario 64 partners' choice (pm64_link.cpp) and in its words. Two keys: spm_pixl_join (1 won from their
// bosses) and spm_pixl_met_all (1 from the start, over it).
#include "port/settings.h"

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;

const char* const kJoin[] = {"Won from their bosses", "Join with their partner", "All from the start"};

int joinGet() {
  const int* all = portSettingsFind("spm_pixl_met_all");
  const int* won = portSettingsFind("spm_pixl_join");
  return all != nullptr && *all != 0 ? 2 : won == nullptr || *won != 0 ? 0 : 1;
}

void joinSet(int v) {
  const auto set = [](const char* k, int value) {
    if (int* p = portSettingsFind(k)) {
      *p = value;
    }
  };
  set("spm_pixl_met_all", v == 2 ? 1 : 0);
  if (v != 2) {
    set("spm_pixl_join", v == 0 ? 1 : 0);
  }
}

const bool sAdded = [] {
  portSettingsDeclare("spm_bosses", 1, 0, 1);
  portSettingsAddToggle("Enhancements", "Super Paper Mario bosses",
                        "With your Super Paper Mario linked, its bosses wait in Star Haven, above the clouds, reached from Rogueport's plaza, one "
                        "more after each chapter: Fracktail, O'Chunks, Francis, Mimi, Mr. L, Dimentio, Bonechill, then "
                        "Count Bleck after the last. Talk to one to fight; the first win over each gives a badge.",
                        kPlay, "spm_bosses",
                        "super paper mario spm bosses fracktail o'chunks ochunks francis mimi mr. l brobot dimentio bonechill count "
                        "bleck star haven refight fight");
  portSettingsDeclare("spm_pixl_join", 1, 0, 1);
  portSettingsDeclare("spm_pixl_met_all", 0, 0, 1);
  portSettingsAddChoiceOf("Enhancements", "Pixls join",
                          "Won from their bosses: each Pixl waits with a boss here and joins once you beat it and its "
                          "partner is with you. Join with their partner: when its partner does. A Pixl that has "
                          "joined stays.",
                          kPlay, "spm_pixl_join_how", joinGet, joinSet, kJoin, 3,
                          "super paper mario spm pixls pixl join boss bosses won partner start tippi thoreau boomer "
                          "slim thudley carrie fleep cudge dottie barry dashell piccolo tiptron");
  portSettingsSetInside("Pixls join", "Super Paper Mario bosses"); // (Your games holds 8 rows)
  return true;
}();

} // namespace
