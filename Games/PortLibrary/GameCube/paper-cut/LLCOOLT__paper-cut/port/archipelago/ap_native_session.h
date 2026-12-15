// Archipelago without the TTYD AP mod (docs/ARCHIPELAGO.md): what the built-in
// client does each frame in the mod's place, on the game's thread. ttyd_ap.cpp
// owns the session (the connection, the seed's data) and calls these; the
// game's side is port/include/port/ap_native.h.
#pragma once

#include "ap_client.h"

#include <cstdint>
#include <functional>
#include <set>
#include <string>
#include <vector>

namespace port_ap_native {

// what ttyd_ap.cpp knows of the seed's data
struct Lookups {
  std::function<int(int64_t item)> romOf;             // the apworld's rom_id of an item of this game (0: none)
  std::function<bool(int64_t location)> givenInGame;  // the game gave this location's item itself (its place, its flag)
};

// The items the server sent, from the save's index on, into the game: one at a time while Mario
// can be given one, each with a notice. An item of this slot found at a location the game gave
// itself is passed over (it's in the pouch already). index (the save's) advances as they go in.
void giveItems(port_ap::Client& client, const std::vector<port_ap::NetworkItem>& items, uint32_t& index,
               const Lookups& lookups);

// DeathLink: a death out when a Game Over comes up (not one a DeathLink in made), and a DeathLink
// in as a Game Over once Mario is in the field
void deathLinkIn(const std::string& source, const std::string& cause);
// canDie: false while a death in must wait (a mode of Paper Cut's runs its own play)
void deathLinkFrame(port_ap::Client& client, bool enabled, bool canDie);

// Reconnecting: after a connection that failed or closed (not one the server refused), again
// after 5, 10, 20, then every 60 seconds; true when it's time
bool reconnectDue(const port_ap::Client& client);
void reconnectReset();

// this player's id for the server (Connect's uuid), kept in the user folder
std::string uuid(const std::string& userPath);

// a notice at the top (translated format, then the values; UTF-8): "Archipelago" on its title tab, one at a
// time; icon: the game's icon left of the text (-1 none)
void notice(const std::string& text);
void notice(const std::string& text, int icon);
// the name is ap_client.cpp's stand-in for an item the server's DataPackage didn't name ("item <id>")
bool unnamed(const std::string& name, int64_t id);
// an item for the notices: the server's name, else the game's own for its rom (> 0); icon: the game's, else
// the Archipelago item's (PORT_ICON_AP). Asked before the give (a progressive item's tier)
std::string itemShown(port_ap::Client& client, int64_t id, int rom, int* icon);

// --- the session as ttyd_ap.cpp keeps it, for the Start menu's tracker and hints (archipelago_tracker.cpp) ---
// the connection (nullptr before the first Connect); its status says whether it's up
port_ap::Client* sessionClient();
// the locations this slot has checked: the server's at Connected, and every one sent since
const std::set<int64_t>& sessionChecked();
// the item a location of this slot holds, as the seed (or the server's scouts) has it: false when unknown
bool sessionPlacement(int64_t location, int64_t& item, int& player);
// the hints about this slot (the server's lines for them; found: the item's been found since)
struct HintLine {
  std::string text;
  bool found;
};
std::vector<HintLine> sessionHints();
// the server's lines (finds, chat, answers to commands), oldest first
std::vector<std::string> sessionMessages();
// this slot's location's name (the built-in table's, else the server's) and its region for the tracker
std::string locationName(int64_t location);

} // namespace port_ap_native
