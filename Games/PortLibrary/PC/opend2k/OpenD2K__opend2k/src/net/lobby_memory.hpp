#pragma once
// The host's remembered lobby (docs/multiplayer.md section 15): the last choices of a hosted room, one text per mode
// (versus / co-op skirmish / co-op mission), saved in settings.ini and used when the next room is hosted, over LAN or
// online. "key=value;key=value", percent-escaped. Robust by design: an unknown key is skipped, a missing or bad value
// keeps the default it is applied over, and a rules bit this build does not know is dropped (mp_rules::knownRules).
// Pure: no SDL.

#include "net/lobby.hpp"

#include <string>
#include <vector>

namespace d2k::net {

// A remembered computer player row (house -1 random, 0..2, 3 the Emperor; colour -1 automatic, team 0..4, difficulty -1 = the lobby's).
struct LobbyMemoryAi {
    int house = -1, color = -1, team = 0, difficulty = -1;
    bool operator==(const LobbyMemoryAi&) const = default;
};

// What the text holds besides the LobbySettings values it sets.
struct LobbyMemory {
    std::string map;                     // skirmish map file ("" = not remembered)
    std::string mission, campaignId;     // co-op mission (campaign map file) and its community campaign id
    int team = 0;                        // the host's own team
    bool haveComputers = false;          // the computer rows were remembered (also when there were none)
    std::vector<LobbyMemoryAi> computers;
    bool coopModeSet = false;            // a co-op mode was remembered (the menu keeps it only if the mission offers it)
};

// The text of a lobby: its values and rules, the map / mission, the host's team and the computer rows.
std::string encodeLobbyMemory(const LobbySettings& set, const std::vector<LobbyPlayer>& rows);
// Applies a remembered text over `set` (every known key with a valid value); returns the rest.
LobbyMemory applyLobbyMemory(const std::string& text, LobbySettings& set);

}  // namespace d2k::net
