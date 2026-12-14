// Paper Cut's own Archipelago world (tools/archipelago/papercut, docs/ARCHIPELAGO.md, "Paper Cut's own world"):
// the game side of a slot that plays the "Paper Cut" game. Its checks are the file's achievements and its Special
// places' first visits; its items are Paper Cut's modes, Special places, Paper Mario 64 partners and Pixls (each
// one gated on the file until found: port/include/port/ap_native.h's portPcApLocked) and the game's own items.
// The connection is ttyd_ap.cpp's: a slot the server says plays another game than TTYD is tried as Paper Cut's
// (ap_client.h's Settings.otherGames), and this side takes it over from there.
#pragma once

#include "ap_client.h"
#include "port/json.h"

#include <set>
#include <vector>

namespace port_pcap {

// the connection plays a Paper Cut slot (Connected said so)
bool on();
// a new connection: off until it's Connected as one
void reset();
// Connected as a Paper Cut slot: its options, the locations the server has as checked
void connected(port_ap::Client& client, const port_json::Json& slotData, const std::set<int64_t>& checked);
// each game frame with a file in play: the slot's items into the file, its checks out, the goal
void frame(port_ap::Client& client, const std::vector<port_ap::NetworkItem>& items);

} // namespace port_pcap
