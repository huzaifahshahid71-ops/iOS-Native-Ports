// Remake Wardrobe tint (remake_tint.cpp): the Wardrobe's colours on the Switch remake's character models. The remake's
// own textures, as the player's dump has them, recoloured in memory as they are drawn: each Wardrobe part found by
// its colour (and, for Mario, by where the remake's own L, W and WL emblem sets differ from his own), moved to the
// new colour with its shading kept (cosmetics.cpp's shift), and the ink line round the character in the outline's
// colour. Only names and numbers are in the repository (remake_tint_table.inc); nothing is written to disk.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace rtint {

// the Wardrobe's slots a draw can carry (PORT_COSMETIC_*, port/include/port/cosmetics.h; more than there are)
constexpr int kSlots = 64;

// whether the remake model of a row (its front model's path, "character/pera/MAR") wears colours (slot -> 0xRRGGBB,
// or -1 the game's own): always, unless $TTYD_REMAKE_TINT=0 (a debug switch: the GameCube's model wears them). A slot
// with no rule of the model's takes the generic rule (the GameCube part's colour found on the remake's textures, or
// the usual ink for an outline), logged once for the model and slot.
bool covers(const std::string& rowModel, const int* colours);
// the colours of colours the row's model wears ("": none of its parts is coloured): a tinted copy's cache key
std::string key(const std::string& rowModel, const int* colours);
// texture `name` of the row's model (RGBA rows, w x h, as drawn) recoloured in place; root: the remake folder (its
// alternate texture sets are read from there). False: nothing of it changes.
bool apply(const std::string& root, const std::string& rowModel, const std::string& name, std::vector<uint8_t>& rgba,
           int w, int h, const int* colours);

} // namespace rtint
