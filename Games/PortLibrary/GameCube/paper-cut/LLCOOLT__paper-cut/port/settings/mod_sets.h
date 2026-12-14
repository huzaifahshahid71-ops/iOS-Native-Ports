// Mod sets (port/settings/features/mod_sets.cpp; Experimental: lab "mod_sets"): the mods turned on now kept under a
// name ("Story with HD", "Hard mode"), and switched to in one press: Use turns on the set's mods and turns the others
// off (Paper Cut's own built-in mods are left as they are). A set is mod ids, never the mods themselves: Copy the
// list puts its mods' names, versions and ids on the clipboard as text to share, and Paste a list makes a set from
// such a text (the mods it names that aren't installed are said, never fetched). A save remembers the set in use
// when it was made (one whose mods are exactly the ones on); loading a file made with another set says which, so
// the player can switch before playing on. On the Mods page: the settings page's (inside Games and mods > Mods)
// and the launcher's Mods tab.
//
//   <user>/mod_sets.txt   "set\t<name>\t<id>,<id>,..." a line for each set; "file\t<save file id>\t<set name>"
//
// Logs "[modsets] ...". Tests: $TTYD_MOD_SET_SAVE=<name> keeps the mods on now as that set, then $TTYD_MOD_SET_USE=
// <name> uses one, both at the first frame the sets' fold is drawn, as its buttons would.
#pragma once

namespace modsets {

// the sets' fold where the Mods page draws it (button: a button in the page's look, the manager's own)
void draw(bool inLauncher, float scale, bool (*button)(const char* label, bool primary));

} // namespace modsets

extern "C" {
/* save_files.cpp, beside the mod notes: a save of the file with this id (the set in use noted), and its load (a
 * file made with another set said once) */
void portModSetsSaved(const char* fileId);
void portModSetsLoaded(const char* fileId);
}
