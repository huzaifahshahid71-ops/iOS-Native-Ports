// Your creations as a mod, and a starter mod (idea ballot 2; port/settings/features/creations.cpp). The Mods page
// (mods_manager.cpp) has their buttons and the Start menu's Mods page their rows.
#pragma once

#include <string>

namespace creations {

// What the player has made: levels (<user>/levels/*.pclevel), Troubles (troubles.txt), battles (battles.txt) and
// enemies (enemies.txt, the Enemy maker's), counted.
struct Counts {
  int levels = 0, troubles = 0, battles = 0, enemies = 0;
  int total() const { return levels + troubles + battles + enemies; }
};
Counts mine();

// All of them bundled into one mod folder, <mods>/<name made a folder's>/: mod.json (its name, "by" the author
// when given), creations/ (the files as they are: each a code the game already reads), a README.txt, and, with
// picture, icon.png: the newest photo or screenshot, cut square to 128 x 128. The folder in *folder (its name in
// the mods folder); false and why (English) when it couldn't. A folder of the same name made before is written
// over (its creations brought up to date); one of another mod's never is.
bool bundle(const std::string& name, const std::string& author, bool picture, std::string& folder, std::string& why);
// whether there is a photo or screenshot to use as the picture
bool havePicture();

// Mods > New mod: <mods>/my-first-mod (my-first-mod-2... when taken), a working example of each kind: a text line
// (the Mushroom's name), a Lua script (a line on the screen and the log), a texture (a recipe the game makes at the
// first start: see the folder's README), an option, and a README.txt saying what each file does and where to go on.
bool newMod(std::string& folder, std::string& why);

// Each frame: a creations mod turned on adds what it holds to the player's own lists, once (creations.cpp).
void tick();

} // namespace creations
