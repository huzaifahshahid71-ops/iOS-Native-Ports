// Multiplayer > About online: what the relay keeps, in short (its help line; the whole of it is docs/ONLINE_RELAY.md's
// Privacy, from port/relay/src/index.js). Only words: no setting, nothing sent.
#include "port/settings.h"

namespace {

void section(int inGame) {
  (void)inGame; // (the row is its help line)
}

const bool sAdded = [] {
  portSettingsAddSection("Multiplayer", "About online",
                         "Online play goes through Paper Cut's relay, on Cloudflare. A room's play is sealed: the "
                         "relay can't read it. Your internet address is kept only as a salted hash, for limits. Your "
                         "name shows with listed rooms, board times, bingo and hubs; board times can't be removed. "
                         "Paper notes have no time limit (you can take yours back), echoes show for 14 days, and "
                         "letters go once collected or after 7 days. Direct connection shows your address to the "
                         "other player. Nothing is sold or shared.",
                         0, section,
                         "privacy data about online relay cloudflare address hash stored kept delete remove names "
                         "boards notes echoes letters");
  return true;
}();

} // namespace
