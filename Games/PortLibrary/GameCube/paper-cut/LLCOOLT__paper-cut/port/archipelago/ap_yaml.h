// Archipelago setup in the game (docs/ARCHIPELAGO.md, "Your YAML"): the YAML file a player gives the room's host,
// written from a few choices on the Archipelago page (the Start menu's form, archipelago_page.cpp, and the settings
// page's section, settings_ui.cpp). Every option of the TTYD apworld goes in it (ttyd_ap_options.h, made from the
// apworld's Options.py by tools/port/gen_ttyd_ap_options.py): the chosen ones as chosen, the rest at the apworld's
// own defaults, so the file is whole and can still be edited by hand. Saved as <user>/archipelago/<name>.yaml.
// The choices are kept in <user>/archipelago/yaml_choices.json between runs.
#pragma once

#include <string>
#include <vector>

namespace port_ap_yaml {

// The few choices the page offers, by the apworld's option keys (each one is there only while the apworld has it)
struct Pick {
  const char* key;   // "goal"
  const char* label; // the page's English row ("Goal")
  const char* note;  // its help line (English)
};
const std::vector<Pick>& picks();
// whether a pick is offered now (the goal's stars only with the Crystal Stars goal, its recipes with Recipes)
bool shown(const char* key);

// the player's name in the multiworld (at most 16 letters: Archipelago's limit), UTF-8
const std::string& name();
void setName(const std::string& utf8);
// an option's value now (a choice's number, a range's, a toggle's 0 or 1), its value shown (English: "Crystal
// Stars", "On", "4"), and a step (left -1, right and A +1; round at the ends)
int value(const char* key);
std::string valueText(const char* key);
void step(const char* key, int dir);

// the file's text, and the file saved: its path (UTF-8) or why not (English)
std::string text();
bool save(std::string& path, std::string& why);
// the folder it goes in, and the file's path for the name now
std::string folder();
std::string path();
// the last save's path this run ("" none)
const std::string& saved();

} // namespace port_ap_yaml
