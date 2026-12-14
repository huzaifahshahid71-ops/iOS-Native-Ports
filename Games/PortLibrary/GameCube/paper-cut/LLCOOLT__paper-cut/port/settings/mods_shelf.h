// The makers' shelf (port/settings/features/mods_shelf.cpp; Experimental: lab "makers_shelf"): on the Mods page
// (the launcher's Mods tab and the settings page's), the people who made the installed mods, texture packs,
// language packs and character packs, by name: one line crediting them all, and a fold with each maker's things,
// each with its picture (a mod's icon, a character pack's face) and the ways to find more by them. Those are
// links only, each a press of the player's: "Their page" opens the page the maker gave (mod.json "homepage" or
// "url", character.txt "url=", http or https only) in the web browser; "More by them" searches Browse's listing
// (Mods > Browse, when it is on) for their name. Nothing is ever fetched or downloaded from here.
// Levels and Troubles carry no maker's name in their codes, so they aren't on it.
#pragma once

namespace modshelf {

// The shelf, where the Installed view draws it: icon draws mod index's icon at the cursor, button is a button in the
// page's look (both the manager's own).
void draw(bool inLauncher, float scale, void (*icon)(int index, float size), bool (*button)(const char* label, bool primary));

} // namespace modshelf
