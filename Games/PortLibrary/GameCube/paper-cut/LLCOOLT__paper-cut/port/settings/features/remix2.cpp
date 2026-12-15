// Remix (v2, 0.6.0, Experimental: kLabs "remix_v2"; port/include/port/remix2.h): its rows on the Modes tab
// (Story twists), plain settings drawn by the page and the Start menu alike, and under the Remix
// row a Start menu form in the game's own windows: the remix code (shown, and a friend's typed in) and the
// "What's remixed" page (the parts, the seed check, each area's changes: remix2_aurora.c's lines).
#include "port/pause_forms.h"
#include "port/remix2.h"
#include "port/replay.h"
#include "port/settings.h"

#include <cstdio>

namespace {

constexpr const char* kTab = "Modes";

const char* const kPresets[PORT_RX_PRESETS] = {"Off", "Remix", "Master Quest", "Custom"};
const char* const kFights[] = {"As the game", "Remixed", "Master Quest", "Your Master Quest set"};
const char* const kBosses[] = {"As the game", "Remixed", "Remixed (hard)"};

int presetGet() {
  return portRemix2Preset();
}

void presetSet(int preset) {
  portRemix2SetPreset(preset); // (Custom: the parts stay as they are, changed one by one below)
}

enum { kRowCode = 1, kRowInfo = 2, kRowSaid = 3 };

int sSaid; // the last code typed: 1 taken, -1 not a remix code

void codeDone(const char* text) {
  if (portRemix2ApplyCode(text)) {
    portSettingsSave();
    sSaid = 1;
  } else {
    sSaid = -1;
  }
  std::printf("[remix] code %s: %s\n", text != nullptr ? text : "", sSaid > 0 ? "taken" : "not a remix code");
  std::fflush(stdout);
}

const PortPauseInfo kInfo = {
    "What's remixed", portRemix2InfoLines, nullptr,
    [] { return "The same code plays the same remix: friends who see the same four items have the same one."; },
    nullptr, nullptr, 0,
};

int rows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 3) {
    return 0;
  }
  PortPauseRow code = portPauseRow("Remix code", "Your remix as a code: share it, or press A to type a friend's. "
                                   "The same code plays the same remix.", nullptr, kRowCode);
  portRemix2Code(code.value, sizeof(code.value));
  out[n++] = code;
  if (sSaid != 0) {
    out[n++] = portPauseRow(sSaid > 0 ? "Code taken: the remix plays from the next room." : "That isn't a remix code.",
                            nullptr, nullptr, kRowSaid, PORT_PAUSE_ROW_HEADING);
  }
  out[n++] = portPauseRow("What's remixed", "The parts, a seed check to compare with friends, and what changes in "
                          "each area.", nullptr, kRowInfo);
  return n;
}

const char* act(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRowInfo) {
    portPauseInfoOpen(&kInfo);
    return nullptr;
  }
  if (id != kRowCode) {
    return nullptr;
  }
  if (portReplayActive()) {
    return "Not during online play or a replay.";
  }
  if (const char* why = portSettingWhyLocked(portSettingsFind("remix2_fights"))) {
    return why;
  }
  char now[16];
  portRemix2Code(now, sizeof(now));
  sSaid = 0;
  portPauseTextOpen("Remix code", now, 11, "RX1-0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ", codeDone);
  return nullptr;
}

const PortPauseForm kForm = {kTab, "Remix", rows, act};

struct Register {
  Register() {
    portRemix2Declare();
    portSettingsAddChoiceOf(kTab, "Remix",
                            "The story with its fights remixed. Remix: new groups of each area's own enemies, and "
                            "the bosses with new phases. Master Quest: bigger groups, enemies with traits, harder "
                            "bosses, and a badge to pick at each chapter. From the next room.",
                            PORT_SETTING_CHANGES_PLAY, "remix2", presetGet, presetSet, kPresets, PORT_RX_PRESETS,
                            "remix master quest hard mode harder enemies formations bosses preset randomizer");
    portSettingsAddChoice(kTab, "Remix: fights",
                          "Which fights the field's enemies lead to: the game's, new groups of the area's own "
                          "enemies, Master Quest's bigger ones, or a set of your own (Master Quest set). Always "
                          "in the room's own place.",
                          PORT_SETTING_CHANGES_PLAY, "remix2_fights", kFights, 4,
                          "remix fights formations groups enemies master quest set");
    portSettingsAddToggle(kTab, "Remix: area traits",
                          "Each area's enemies get a trait of their own: a status on their attacks, a boost to "
                          "start with or a little more HP. Their Tattles say which.",
                          PORT_SETTING_CHANGES_PLAY, "remix2_traits", "remix traits statuses enemies harder");
    portSettingsAddChoice(kTab, "Remix: bosses",
                          "The story's bosses with two new phases as you hurt them, each told before it comes: "
                          "moves sooner, statuses, helpers from their own area. Hard: more HP, and they hit harder.",
                          PORT_SETTING_CHANGES_PLAY, "remix2_bosses", kBosses, 3,
                          "remix bosses phases boss rush harder");
    portSettingsAddToggle(kTab, "Remix: tell me what changed",
                          "A card on coming into each area, and a line in each changed enemy's Tattle.", 0,
                          "remix2_notes", "remix notes card tattle explain changes");
    portPauseAddForm(&kForm);
  }
} sRegister;

} // namespace
