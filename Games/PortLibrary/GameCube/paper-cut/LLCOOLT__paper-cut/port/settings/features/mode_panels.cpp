// A mode's options live in its own panel (settings merge 2, 11-20; and the Practice tools', merge 7): on the full page each of these rows is drawn
// inside its mode's row (at the top of a section's panel, or under a control), not as a row of the Modes tab; the
// Start menu keeps them right by the mode's form, as before. Same keys and values: they only move.
#include "port/settings.h"

namespace {

struct Inside {
  const char* label;
  const char* mode;
};
const Inside kInside[] = {
    // Roguelike (9 rows -> 1)
    {"Roguelike difficulty", "Roguelike"},
    {"Roguelike floors", "Roguelike"},
    {"Roguelike seed", "Roguelike"},
    {"Roguelike unlocks", "Roguelike"},
    {"Roguelike unlocks in runs", "Roguelike"},
    {"Roguelike Paper Mario 64 floors", "Roguelike"},
    {"Roguelike encore", "Roguelike"},
    {"Roguelike: seeds and online", "Roguelike"},
    // Remix (8 -> 1)
    {"Remix: fights", "Remix"},
    {"Remix: area traits", "Remix"},
    {"Remix: bosses", "Remix"},
    {"Remix: tell me what changed", "Remix"},
    {"Remix seed", "Remix"},
    {"Master Quest set", "Remix"},
    // a mode and its one option each (2 -> 1)
    {"Pit of 1000 seed", "Pit of 1000"},
    {"Paper Tower seed", "The Paper Tower"},
    {"Glitz Pit career difficulty", "Glitz Pit career"},
    {"Player Troubles", "Your Troubles"},
    {"Daily shop specials: today's", "Daily shop specials"},
    {"Gold Medal", "Trophy room"},
    {"Gallery", "Trophy room"},
    {"Daily seed", "This week"},
    {"Director's Cut journal", "Director's Cut"},
    {"Race room", "Ghost races"},
    // settings merge 7, Practice tools: each tool's own options inside its row (on the full page under it; the
    // Start menu keeps them as rows)
    {"OBS overlay port", "OBS overlay"},
    {"OBS overlay for other devices", "OBS overlay"},
    {"OBS overlay's address", "OBS overlay"},
    {"Developer tools", "Developer view"},
    {"Named states", "Save states"},
    {"Instant replay of stylish turns", "Replays"}, // (the instant replay's switch, first in Replays' panel)
    {"Turn replays", "Replays"},
    // settings merge 8: the pick on top of its panel; chat's own rules in the Chat panel
    {"Use a character pack", "Character packs"},
    {"Cooldown", "Chat"},
    {"Allow the harmful ones", "Chat"},
    // settings merge 10: the packs' own settings in the Texture packs panel, Lua's dev mode in Lua mods, the
    // Downloads folder's watch in Mods
    {"Texture pack list", "Texture packs"},
    {"Watch the textures folder", "Texture packs"},
    {"Texture pack memory", "Texture packs"},
    {"Lua dev mode", "Lua mods"},
    {"Watch the Downloads folder", "Mods"},
    // settings merge 11: the Paper Mario save's plaque and the remake's sound effects with the games they need; since
    // each game has its own page on Games and mods, in that game's own link's panel (the save's parcel with it)
    {"A Paper Mario save", "Link Paper Mario 64"},
    {"Rowf's parcel", "Link Paper Mario 64"},
    {"Remake sound effects", "Link the remake"},
    // (Games and mods' per-game pages: a row that only serves another under it, so Paper Mario 64's two pages
    // hold 8 rows each)
    {"Paper Mario 64 bosses: list", "Paper Mario 64 bosses"},
    {"Sprites", "TTYD look"},
    // 0.6.0's regroup (the fold-ins): a row that only serves another goes under
    // it, so no page holds more than 8 rows. (Classic duels in Tattle cards and Enemies in the modes: how many in
    // Paper Mario 64 enemies were already so: cards.cpp, pm64_media.cpp.)
    {"Enemy HP (custom)", "Difficulty"},
    {"Enemy attack (custom)", "Difficulty"},
    {"Rewind length", "Rewind"},
    {"Rewind key", "Rewind"},
    {"Mouse camera", "Free camera"}, // (it acts only with the free camera on)
    {"Mouse camera speed", "Free camera"},
    {"Invert mouse camera", "Free camera"},
    {"Boost speed", "Sprint"},
    {"Boost key", "Sprint"},
    {"New Game+ from file", "New Game+"},
    {"Paper Mario 64 bosses: list", "Paper Mario 64 bosses"},
    {"3D depth", "Stereoscopic 3D"},
    {"Screen distance", "Stereoscopic 3D"},
    {"Tracks", "Jukebox"},
    {"Rumble strength", "Rumble"},
    {"The light's colour", "Controller light"},
    {"Overlay corner", "Performance overlay"},
    {"Filter strength", "Colour-blind filter"},
    {"Reading speed", "Read text aloud"},
    {"Scan speed", "One-switch play"},
    {"LiveSplit connection", "LiveSplit"},
    {"This file", "Achievements"},
    // each area's battle music under the Soundtrack row (ten rows that made Audio > Soundtrack 14)
    {"Battle music: Rogueport and its underground", "Soundtrack"},
    {"Battle music: Petal Meadows and Hooktail Castle", "Soundtrack"},
    {"Battle music: Boggly Woods and the Great Tree", "Soundtrack"},
    {"Battle music: Glitzville", "Soundtrack"},
    {"Battle music: Twilight Town and Creepy Steeple", "Soundtrack"},
    {"Battle music: Keelhaul Key and Pirate's Grotto", "Soundtrack"},
    {"Battle music: The Excess Express, Riverside and Poshley Heights", "Soundtrack"},
    {"Battle music: Fahr Outpost, the moon and the X-Naut Fortress", "Soundtrack"},
    {"Battle music: The Palace of Shadow", "Soundtrack"},
    {"Battle music: The Pit of 100 Trials", "Soundtrack"},
    // Glitz Pit Showdown is versus battles in sets: its Experimental switch and its page (they share the name) in
    // Versus battle's panel (with both as rows Modes > Party held 9)
    {"Glitz Pit Showdown", "Versus battle"},
    {"Versus sets", "Versus battle"}, // (versus_sets' Experimental switch, renamed from the page's name)
    // Experimental switches with no row of their own (settings_layout.cpp's kHome): in the row they serve
    {"Champions' medals", "Exhibition matches"},
    {"Controller and touch on the second screen", "Second screen"},
    {"Dusk rides on the Excess Express", "After-the-story touches"},
    // a row that only acts with another, or only adds to it, inside that row's panel
    {"Luigi's higher jump", "Play as"},
    {"Spin Dash look", "Spin Dash"},
    {"Skip scenes", "Skip any scene"},
    {"Fast-forward stays on", "Fast-forward speed"},
    {"Warp home", "Fast travel"},
    {"On this map", "Star Piece and Shine Sprite tracker"},
    {"Battle recap", "Battle grades"},
    {"Back to your Pit floor", "Pit of 100 Trials extras"},
    {"Badge favourites", "Badge loadouts"},
    {"Pit Mover", "Whacka in the Pit"},
    {"Troubles on the map", "Several Troubles"},
    {"Recomp Achievements", "Achievements"},
    {"Aspect ratio", "Widescreen"},
    {"Grain", "Picture filter"},
    {"Chapter cards", "Remake menus"},
    {"Chat from", "Chat"},
    {"Slower only in battle", "Game speed"},
};

// settings merge 11: the same pickers as Link your games' cards, so covered by it on the full page. Link Super
// Paper Mario and Link the remake are rows again: each heads its game's own page on Games and mods (every
// game's link and features on its own page; Your games keeps the overview)
const char* const kCovered[] = {"Remake music"};

const bool sAdded = [] {
  for (const Inside& in : kInside) {
    portSettingsSetInside(in.label, in.mode);
  }
  for (const char* label : kCovered) {
    portSettingsSetCovered(label, "Link your games");
  }
  return true;
}();

} // namespace
