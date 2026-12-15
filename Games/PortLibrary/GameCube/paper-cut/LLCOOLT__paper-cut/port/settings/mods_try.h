// Try a mod without installing it (port/settings/features/mods_try.cpp; Experimental: lab "mod_try"): a mod
// picked with "Try a mod..." on the Mods page, or the Downloads pickup's "Try it", is installed as any other but
// only for this session. While Paper Cut runs it is in the list, marked "Trying", with "Keep it" beside it; at the
// next start (the launcher's mods list or the game's, whichever reads the folder first) a mod still being tried
// goes to mods_old beside the mods folder, as Remove moves one: nothing is deleted. Only the player's own files,
// never a download. A mod with the id of one already installed is not tried (it would replace it); one file or
// folder of a single mod at a time; not a cheat list, a loose texture or a character pack (those are read at the
// start, or aren't mods). A restart (Restart now) is a new session: a tried mod's code, which starts only with
// the game, needs Keep it first.
//
// <user>/mods_trial.txt: "<session>\t<folder>\t<id>" a line, the session a start's own token.
// Logs "[modtry] ...". Tests: $TTYD_MOD_TRY=<path in the user folder>: tried at the first frame of the Mods page,
// as the picker would; the input script's "practice mod drop" still installs for good.
#pragma once

#include <string>

struct PortModInfo;

namespace modtry {

// the lab's gate (portLabOn("mod_try"))
bool available();

// The system's file dialog, its choice tried (one file: a .ttydmod, .zip, .7z, .rar or .lua).
void pickFiles();
// A file or folder tried: checked (recognised, not installed already), then installed for this session; false and
// why (English) when it can't be.
bool tryPath(const std::string& path, std::string* why = nullptr);

// Each UI frame where the list shows: a finished install's mod found by its id and marked (its folder written).
void tick();
// The mod is being tried this session.
bool trying(const PortModInfo* mod);
// Kept: installed for good from now on.
void keep(const PortModInfo* mod);
// The last refusal or result, English, "" none (shown under the install bar), and clearing it.
std::string said();
void clearSaid();

} // namespace modtry
