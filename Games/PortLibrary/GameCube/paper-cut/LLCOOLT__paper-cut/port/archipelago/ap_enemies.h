// An Archipelago seed's enemy and boss randomizers, played natively: the
// client's side (the game's: port/include/port/ap_enemies.h). From a seed
// file's enemies.bin and bosses.bin, or drawn for a server's seed from its
// slot data, with the apworld's own grouping rules (Enemy.py, Boss.py).
#pragma once

#include "port/json.h"

#include <cstdint>
#include <string>
#include <vector>

// A seed file's lineups (its enemies.bin and bosses.bin, as read from the
// .apttyd; either may be empty: those fights as the game has them) and its
// options.json. False: the files don't fit the apworld's table (another
// version of it), and nothing changes.
bool apEnemiesFromSeedFiles(const std::vector<uint8_t>& enemiesBin, const std::vector<uint8_t>& bossesBin,
                            const port_json::Json& options);
// A server's seed: the lineups drawn from the slot's options (enemy_randomizer,
// enemy_formations, boss_randomizer, disable_intermissions), the same every
// time for this seed and slot.
void apEnemiesFromSlotData(const port_json::Json& slotData, const std::string& seedName, int slot);
// Every fight as the game has it.
void apEnemiesOff();
