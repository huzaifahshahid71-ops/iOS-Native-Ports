// Enhancements > Character pack (port/include/port/char_pack.h, docs/CHARACTER_PACKS.md): the Play as
// looks players and the community make, from the mods folder. The choice (None, or each pack that
// loaded) and, below it, every pack found: who made it, how many of Mario's animations it has of its own,
// or why it wasn't loaded. Picking a pack sets Play as to the pick it plays as; it shows while Play as is
// that pick. A partner's pack (its base a partner) is listed too: it is worn from the Wardrobe's Skin row of
// that partner (port/include/port/costume.h), never picked here. Drawn by the settings page's own controls:
// controller, keyboard, mouse and touch alike.
#include "port/char_pack.h"
#include "port/play_as_picks.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"
#include <imgui.h>
#include <cstdio>
#include <string>
#include <vector>

extern "C" void portCharPackSettings(const char* tab);

namespace {

const ImVec4 kAmber(1.0f, 0.75f, 0.3f, 1.0f);

const char* const kNone[] = {"None"};
std::vector<std::string> sNameText;
std::vector<const char*> sNames;
std::vector<int> sPackOf; // choice index - 1 -> pack index

// the choices: None, then the packs that loaded (read on first use: the launcher's page too)
void names() {
  static bool sDone;
  if (sDone) {
    return;
  }
  sDone = true;
  portCharPacksInit();
  sNameText.assign(1, "None");
  for (int i = 0; i < portCharPackCount(); i++) {
    const PortPick* p = portPick(portCharPackPick(i));
    if (p != nullptr) {
      sNameText.emplace_back(p->name);
      sPackOf.push_back(i);
    }
  }
  for (const std::string& s : sNameText) {
    sNames.push_back(s.c_str());
  }
  portSettingsSetChoices("character_pack", sNames.data(), int(sNames.size()));
}

int get() {
  names();
  const int shown = portPlayAsPack();
  for (size_t k = 0; k < sPackOf.size(); k++) {
    if (sPackOf[k] == shown) {
      return int(k) + 1;
    }
  }
  return 0;
}

void set(int v) {
  names();
  if (v <= 0 || size_t(v) > sPackOf.size()) {
    portCharPackChoose(-1);
    return;
  }
  const int pack = sPackOf[size_t(v) - 1];
  portCharPackChoose(pack);
  // (it plays as its base: Play as follows, so the pack shows)
  if (int* playAs = portSettingsFind("playable_luigi"); playAs != nullptr) {
    *playAs = portPickBase(portCharPackPick(pack));
  }
}

void section(int) {
  names();
  portui::hint("A character pack is a look made by players: a folder in the mods folder with a character.txt. "
               "It plays exactly as the one it is made over; only the look, name and voice change. A partner's "
               "pack is worn from that partner's Skin row in the Wardrobe.");
  if (portCharPackCount() == 0) {
    ImGui::TextDisabled("%s", portTr("No character packs in the mods folder."));
    return;
  }
  for (int i = 0; i < portCharPackCount(); i++) {
    const PortPick* p = portPick(portCharPackPick(i));
    ImGui::PushID(i);
    if (p == nullptr && portCharPackPartner(i) != 0) {
      // a partner's pack: a partner skin
      static const char* const kPartner[8] = {"",       "Goombella", "Koops",  "Bobbery",
                                              "Yoshi",  "Flurrie",   "Vivian", "Ms. Mowz"};
      const char* n = portCharPackName(i, portTrLanguage() < 5 ? portTrLanguage() : 0, 0, 1);
      ImGui::BulletText("%s", n != nullptr ? n : portCharPackId(i));
      ImGui::SameLine();
      ImGui::TextDisabled("%s", portTrf("by %s, version %s", portCharPackAuthor(i)[0] ? portCharPackAuthor(i) : "?",
                                        portCharPackVersion(i)[0] ? portCharPackVersion(i) : "?"));
      ImGui::Indent();
      ImGui::TextWrapped("%s", portTrf("Dresses %s: %d of %d animations of its own. Wear it from the Wardrobe.",
                                       portTr(kPartner[portCharPackPartner(i)]), portCharPackAnimCount(i),
                                       portCharPackAnimTotal(i)));
      ImGui::Unindent();
    } else if (p != nullptr) {
      ImGui::BulletText("%s", p->name);
      ImGui::SameLine();
      ImGui::TextDisabled("%s", portTrf("by %s, version %s", portCharPackAuthor(i)[0] ? portCharPackAuthor(i) : "?",
                                        portCharPackVersion(i)[0] ? portCharPackVersion(i) : "?"));
      ImGui::Indent();
      ImGui::TextWrapped("%s", portTrf("%d of %d animations of its own", portCharPackAnimCount(i),
                                       PORT_CHAR_PACK_MARIO_ANIMS));
      ImGui::Unindent();
    } else {
      ImGui::BulletText("%s", portCharPackFolder(i));
      ImGui::Indent();
      // (why, in the checks' own plain English: it names the file and the part)
      ImGui::TextColored(kAmber, "%s", portTrf("Not loaded: %s", portCharPackError(i) ? portCharPackError(i) : "?"));
      ImGui::Unindent();
    }
    ImGui::PopID();
  }
}

} // namespace

extern "C" void portCharPackSettings(const char* tab) {
  portSettingsAddChoiceOf(tab, "Use a character pack",
                          "A Play as look made by players, from the mods folder. Picking one "
                          "switches Play as to its character.",
                          0, "character_pack", get, set, kNone, 1,
                          "character pack mod model custom look play as skin");
  portSettingsAddSection(tab, "Character packs", nullptr, 0, section, "character pack mod model custom look");
}
