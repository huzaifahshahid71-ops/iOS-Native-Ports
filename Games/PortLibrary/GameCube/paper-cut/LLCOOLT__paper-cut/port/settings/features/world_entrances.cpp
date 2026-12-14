// "Modes in the world" (port/include/port/world_entrances.h): the modes' hosts in the game's rooms. On by
// default (nothing of the game's play changes: a host is a person or a sign to talk to); graduated in 0.6.0
// (settings_layout.cpp's kLabs, world_entrances: FEATURE), every mode with a host of its own.
#include "port/settings.h"

namespace {

struct Register {
  Register() {
    portSettingsDeclare("world_entrances", 1, 0, 1);
    portSettingsAddToggle("Enhancements", "Modes in the world",
                          "The modes have places in the game's rooms too: the Glitz Pit's clerk books its fights, "
                          "the Pit's attendant its floors, Merlon's school its puzzles; talk to one to start its "
                          "mode.",
                          0, "world_entrances", "modes world host npc sign place glitz pit merlon stage door");
  }
} sRegister;

} // namespace
