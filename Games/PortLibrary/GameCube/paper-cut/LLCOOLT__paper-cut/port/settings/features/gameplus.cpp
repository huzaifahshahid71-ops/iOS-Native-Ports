// Enhancements and accessibility (port/include/port/gameplus.h): the settings
// page's controls for the options, all off by default, and the quick-swap
// control's keyboard key and controller button.
#include "port/bindings.h"
#include "port/labs.h"
#include "port/brothers.h"
#include "port/superluigi.h"
#include "port/gameplus.h"
#include "port/mem_guard.h"
#include "port/fast_travel.h"
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <cstdio>

// Hints for coins (port/settings/features/qol.cpp): the Journal's rows after n, and their act
int portQolJournalRows(PortPauseRow* out, int n, int max);
const char* portQolJournalAct(int id, int dir);
// Character pack, after Play as (port/settings/features/char_packs.cpp)
extern "C" void portCharPackSettings(const char* tab);

namespace {

constexpr unsigned kPlay = PORT_SETTING_CHANGES_PLAY;
constexpr unsigned kSaves = PORT_SETTING_CHANGES_PLAY | PORT_SETTING_CHANGES_SAVES;
constexpr const char* kTab = "Enhancements";

// Play as's picks (the setting playable_luigi: 0 Mario .. 3 Bowser; a value past them plays as Mario, luigi_pc.c,
// and shows as Mario here)
const char* const kPlayAs[] = {"Mario", "Luigi", "Peach", "Bowser"};
constexpr int kPlayAsCount = 4;
int sOffered[kPlayAsCount];
const char* sOfferedNames[kPlayAsCount];
int sOfferedCount = 0;

int playAsOffer() {
  int n = 0;
  for (int i = 0; i < kPlayAsCount; i++) {
    sOffered[n] = i;
    sOfferedNames[n++] = kPlayAs[i];
  }
  if (n != sOfferedCount) {
    sOfferedCount = n;
    portSettingsSetChoices("play_as", sOfferedNames, n);
  }
  return n;
}

int playAsGet() {
  const int* v = portSettingsFind("playable_luigi");
  const int n = playAsOffer();
  for (int k = 0; v != nullptr && k < n; k++) {
    if (sOffered[k] == *v) {
      return k;
    }
  }
  return 0;
}

void playAsSet(int k) {
  int* v = portSettingsFind("playable_luigi");
  const int n = playAsOffer();
  if (v != nullptr && k >= 0 && k < n && !portBrothersSetting()) {
    *v = sOffered[k];
  }
}

// V on the keyboard, or a controller's left stick pressed in (Controls > Bindings)
int quickSwapHeld() { return portBindingsHeld(PORT_BIND_QUICK_SWAP); }

// Fast travel: a button per hub, those not reached yet greyed out
void fastTravel(int) {
  if (!portGameplus("fast_travel")) {
    ImGui::TextDisabled("%s", portTr("Turn on Fast travel above to use it."));
    return;
  }
  bool closed = false;
  for (int i = 0; i < portFastTravelCount(); i++) {
    const bool open = portFastTravelUnlocked(i);
    closed = closed || !open;
    ImGui::BeginDisabled(!open);
    if (ImGui::Button(portFastTravelName(i))) {
      portFastTravelRequest(i);
    }
    ImGui::EndDisabled();
    if (!open) {
      // a greyed hub's own reason as the pointer rests on it (the line under the buttons gives one for all)
      ImGui::SetItemTooltip("%s", portTr(portFastTravelWhyNot(i) != nullptr ? portFastTravelWhyNot(i)
                                                                           : "Can't go there now."));
    }
    if ((i + 1) % 4 != 0 && i + 1 < portFastTravelCount()) {
      ImGui::SameLine();
    }
  }
  // the greyed ones: why (Mario can't leave from here now, or not reached yet), as the Start menu's rows say
  if (const char* why = portTravelDepartRefusal(); why != nullptr) {
    ImGui::TextDisabled("%s", portTr(why));
  } else if (closed) {
    ImGui::TextDisabled("%s", portTr("Not yet: walk there once (or the story keeps it closed now)."));
  }
  ImGui::TextDisabled("%s", portTr("In the field only; the trip starts once this page is closed."));
}

// Journal: the file's progress, from its flags
void journal(int) {
  PortJournal j;
  if (!portJournal(&j)) {
    ImGui::TextDisabled("%s", portTr("Shown while a game is in the field or a battle."));
    return;
  }
  ImGui::Text(portTr("Crystal Stars: %d of 7"), j.crystalStars);
  ImGui::Text(portTr("Trouble Center: %d of %d solved"), j.troubles, j.troublesTotal);
  if (j.troublesOpen[0] != '\0') {
    ImGui::TextWrapped(portTr("Not solved yet: #%s"), j.troublesOpen);
  }
  ImGui::Text(portTr("Badges found: %d of %d"), j.badges, j.badgesTotal);
  ImGui::Text(portTr("Recipes cooked: %d of %d"), j.recipes, j.recipesTotal);
  ImGui::Text(portTr("Tattle Log: %d of %d"), j.tattles, j.tattlesTotal);
  ImGui::Text(portTr("Star Pieces held: %d    Shine Sprites held: %d"), j.starPieces, j.shineSprites);
}

// The Start menu's forms (port/include/port/pause_forms.h): the hubs, and the file's progress

// why a hub can't be travelled to now (fast travel's rules, port/include/port/fast_travel.h)
const char* travelWhyNot(int i) {
  const char* why = portFastTravelWhyNot(i); // (the room's own reason, as the Journal's map says it)
  return why != nullptr ? why : "Not yet: walk there once (or the story keeps it closed now).";
}

int travelRows(PortPauseRow* out, int max) {
  if (max <= 0) {
    return 0; // (no room for even the first row)
  }
  int n = 0;
  if (!portGameplus("fast_travel")) {
    out[n++] = portPauseRow("Turn on Fast travel above to use it.", nullptr, nullptr, -1, PORT_PAUSE_ROW_DIM);
    return n;
  }
  for (int i = 0; i < portFastTravelCount() && n < max; i++) {
    const bool open = portFastTravelUnlocked(i);
    out[n++] = portPauseRow(portFastTravelName(i),
                            open ? "Travel there: the trip starts once the menu is closed." : travelWhyNot(i),
                            nullptr, i, open ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
  }
  return n;
}

const char* travelAct(int id, int dir) {
  if (dir != 0 || id < 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  if (!portFastTravelUnlocked(id)) {
    return travelWhyNot(id);
  }
  portFastTravelRequest(id);
  return "The trip starts once the menu is closed.";
}

int journalRows(PortPauseRow* out, int max) {
  if (max <= 0) {
    return 0; // (no room for even the first row)
  }
  PortJournal j;
  int n = 0;
  if (max < 8) {
    return 0;
  }
  if (!portJournal(&j)) {
    out[n++] = portPauseRow("Shown while a game is in the field or a battle.", nullptr, nullptr, -1,
                            PORT_PAUSE_ROW_DIM);
    return n;
  }
  const auto add = [&](const char* label, int have, int total) {
    PortPauseRow r = portPauseRow(label, "How much this file has found and done of everything, each counted against all there is.", nullptr, n);
    if (total > 0) {
      std::snprintf(r.value, sizeof(r.value), portTrGame("%d of %d"), have, total);
    } else {
      std::snprintf(r.value, sizeof(r.value), "%d", have);
    }
    out[n++] = r;
  };
  add("Crystal Stars", j.crystalStars, 7);
  add("Trouble Center", j.troubles, j.troublesTotal);
  if (j.troublesOpen[0] != '\0') {
    PortPauseRow r = portPauseRow("Not solved yet", "The Trouble Center's jobs still open.", nullptr, n);
    // the first few, then how many more: the whole list (up to 30) ran past the row's buffer and the page's
    // edge, cut mid-number (the full settings page lists them all)
    constexpr int kShown = 6; // (two-digit numbers and a long label, as Japanese has, still clear the page's middle)
    int count = 1;
    const char* cut = nullptr;
    for (const char* p = j.troublesOpen; *p != '\0'; p++) {
      if (*p == ',') {
        if (++count == kShown + 1) {
          cut = p;
        }
      }
    }
    if (cut == nullptr) {
      std::snprintf(r.value, sizeof(r.value), "#%s", j.troublesOpen);
    } else {
      std::snprintf(r.value, sizeof(r.value), "#%.*s... (+%d)", static_cast<int>(cut - j.troublesOpen), j.troublesOpen,
                    count - kShown);
    }
    out[n++] = r;
  }
  add("Badges found", j.badges, j.badgesTotal);
  add("Recipes cooked", j.recipes, j.recipesTotal);
  add("Tattle Log", j.tattles, j.tattlesTotal);
  add("Star Pieces held", j.starPieces, 0);
  add("Shine Sprites held", j.shineSprites, 0);
  return portQolJournalRows(out, n, max); // Hints for coins (qol.cpp)
}

const char* journalAct(int id, int dir) { return portQolJournalAct(id, dir); }

const PortPauseForm kTravelForm = {kTab, "Travel to", travelRows, travelAct};
const PortPauseForm kJournalForm = {kTab, "Journal", journalRows, journalAct};

// the "Automatic action commands (on, off)" binding (none by default; GitHub #89): gameplus_pc.c does it
int acAutoBinding(int down, int repeat) { return down && !repeat ? portAcAutoToggle() : 0; }

struct Register {
  Register() {
    portGameplusDeclare();
    portBindingsSetHandler(PORT_BIND_AC_AUTO, acAutoBinding);
    gPortQuickSwapHeld = quickSwapHeld;
    portSettingsAddToggle(kTab, "Partner quick-swap",
                          "Changes to the next partner in the field without the pause menu: {SWAP}, or the "
                          "on-screen swap button.",
                          kPlay, "quick_swap", "partner switch swap change party");
    portSettingsAddToggle(kTab, "Save Blocks save at once",
                          "A Save Block saves to the current file without asking.", kPlay,
                          "save_no_prompt", "save block prompt question memory card");
    static const char* const kBag[] = {"Original: 10, 20 with the Strange Sack", "20 without the Strange Sack",
                                       "Remake: 15, 20 with the Strange Sack"};
    portSettingsAddChoice(kTab, "Bag size",
                          "How many items Mario can carry. A save holding more than 10 items without the Strange "
                          "Sack may not load right on a GameCube.",
                          kSaves, "bigger_bag", kBag, 3, "bigger bag items inventory strange sack capacity size remake");
    portSettingsAddToggle(kTab, "Partners never at 0 HP",
                          "After a battle, a partner who fell is back at 1 HP.", kPlay, "partner_revive",
                          "partner hp revive faint knocked out");
    portSettingsAddToggle(kTab, "Level up with the D-pad",
                          "On the level-up screen, the {DPAD} moves between HP, FP and BP, as the stick does.", kPlay,
                          "levelup_dpad", "level up dpad stick hp fp bp");
    portSettingsAddToggle(kTab, "Items heal every partner",
                          "In the field, healing one partner heals all of them.", kPlay,
                          "heal_all_partners", "heal item partner mushroom hp");
    portSettingsAddToggle(kTab, "Shared partner HP",
                          "A partner, its Paper Mario 64 partner and its Pixls share one HP. Off: each has its own.", kPlay,
                          "shared_partner_hp", "partner hp share pool pixl pm64 paper mario 64 own health");
    static const char* const kSkip[] = {"Off", "Seen only", "Always"};
    portSettingsAddChoice(kTab, "Skip scenes",
                          "Long repeated scenes go fast or straight to their end: Crystal Star fanfares, cooking, "
                          "Glitz Pit matches, tickets, inn rests, upgrades, ship and train trips and more. Seen "
                          "only: once you've seen them on this file. Always: the first time too. You still get "
                          "everything they give.",
                          0, "skip_scenes", kSkip, 3,
                          "skip cutscene scene crystal star cooking zess inn charm ship train boss prologue always");
    static const char* const kRogueport[] = {"Off", "Offer", "Always"};
    portSettingsAddChoice(kTab, "Start in Rogueport",
                          "Skip the opening: a new file starts in Rogueport's plaza with Goombella and everything "
                          "the opening gives. Offer: the file menu asks ({A} for the beginning, {Y} for Rogueport). "
                          "Always: every new file. Not in Console-accurate mode.",
                          0, "rogueport_start", kRogueport, 3,
                          "start new file rogueport skip opening prologue intro goombella quick start");
    portSettingsAddToggle(kTab, "Fast travel",
                          "From the Journal's map, {A} takes Mario to any room he has already reached on foot, or to "
                          "a town from Travel to. Not while a timer runs.", kPlay,
                          "fast_travel", "fast travel warp hub teleport");
    portSettingsAddToggle(kTab, "Faster battle menus", "The battle command wheel opens and turns twice as fast.",
                          0, "fast_battle_menus", "battle menu speed wheel fast");
    portSettingsAddToggle(kTab, "Tattle without a turn",
                          "Tactics has a Tattle entry when an enemy on the field was tattled before: it reads their "
                          "tattles again, and the turn is still yours.",
                          kPlay, "free_tattle", "tattle goombella free turn tactics log");
    portSettingsAddToggle(kTab, "Battle pop-ups",
                          "GUARD! and SUPERGUARD! over Mario or the partner, a resisted status's icon bouncing off, "
                          "and status icons kept on screen while you pick a target.",
                          0, "battle_popups", "battle popup guard superguard status resist icon feedback");
    portSettingsAddToggle(kTab, "Retry on Game Over",
                          "Keeps a save state of each room and battle as you enter it; on the Game Over screen, {Y} "
                          "goes back to it. A short pause at each room's start.",
                          kPlay, "gameover_retry", "game over retry continue save state death");
    portSettingsAddToggle(kTab, "Remake balance",
                          "The remake's battle numbers: Star Power fills as it does there (more from the crowd; less "
                          "from commands, Danger and BINGO), Power Bounce's timing narrows twice as fast, First Attack "
                          "costs 0 BP, and Hammer Throw always does 2 damage, through defense.",
                          kPlay, "remake_balance", "remake balance star power power bounce first attack hammer throw");
    portSettingsAddToggle(kTab, "Pit of 100 Trials extras",
                          "Coins for each floor cleared (1 more per 10 floors down), and the Mover on every floor "
                          "once floor 50 has been cleared. The Mover from the next floor.",
                          kPlay, "pit_plus", "pit 100 trials coins mover");
    portSettingsAddToggle(kTab, "Glitz Pit kindness",
                          "A lost match costs no rank, and a match's bonus condition stays at the top of the screen.",
                          kPlay, "glitz_pit_kind", "glitz pit rank lose condition rule");
    /* (the key is still playable_luigi: 1 was Luigi when this was a toggle). Its own row stays declared but is
     * never shown: the row people see is "play_as", the picks offered (kPlayAs above), written into
     * playable_luigi */
    portSettingsAddChoice(kTab, "Play as",
                          "Who takes Mario's place, with Mario's moves, in the field, battles, menus and scenes; "
                          "the text calls them by their name. Bowser breathes fire for the hammer and has Fire Breath in "
                          "battle. Saves are not changed.",
                          0, "playable_luigi", kPlayAs, kPlayAsCount, "");
    portSettingsAddChoiceOf(kTab, "Play as",
                            "Who takes Mario's place, with Mario's moves, in the field, battles, menus and scenes; "
                            "the text calls them by their name. Bowser breathes fire for the hammer and has Fire Breath in "
                            "battle. Saves are not changed.",
                            0, "play_as", playAsGet, playAsSet, kPlayAs, 4,
                            "play as character luigi peach bowser koopa princess mario green brother");
    portSettingsAddToggle(kTab, "Luigi's higher jump",
                          "While Luigi is picked, his jump goes a little higher and hangs a little longer at the "
                          "top, as in his own games. Battles are unchanged.",
                          kPlay, "luigi_high_jump", "luigi jump higher float hang air");
    portSettingsSetShown("luigi_high_jump", [] { return portGameplus("playable_luigi") == 1 ? 1 : 0; });
    // (the picks offered, set as the row shows)
    portSettingsSetShown("playable_luigi", [] { return 0; });
    portSettingsSetShown("play_as", [] {
      playAsOffer();
      return 1;
    });
    portCharPackSettings(kTab);
    static const char* const kNewGamePlus[] = {"Off", "Level and stats", "Level, stats and badges",
                                               "Level, stats, badges and Tattle Log"};
    portSettingsAddChoice(kTab, "New Game+",
                          "A new file starts with what you choose here, copied from the save file picked in New Game+ "
                          "from file, the next setting. Choose before starting the new file.",
                          kPlay, "new_game_plus", kNewGamePlus, 4, "new game plus ng+ carry level badges tattle");
    portSettingsAddSlider(kTab, "New Game+ from file", "The save file New Game+ copies from.", kPlay,
                          "new_game_plus_from", 1, 4, "File %d",
                          "new game plus file");
    static const char* const kStatCaps[] = {"Original: 200 HP, 200 FP, 99 BP", "Doubled: 400 HP, 400 FP, 198 BP",
                                            "Up to 999"};
    portSettingsAddChoice(kTab, "Stat caps",
                          "How high level-ups can raise Mario's HP, FP and BP; with Enemies match "
                          "your level on, enemies grow to match. Changes saves; a copy for Dolphin or a "
                          "GameCube keeps the original caps.",
                          kSaves, "stat_caps", kStatCaps, 3,
                          "stat caps max hp fp bp level up limit 200 99 999 new game plus ng+");
    portSettingsAddSection(kTab, "Travel to", nullptr, PORT_SETTING_IN_GAME, fastTravel, "fast travel warp hub");
    portSettingsAddSection(kTab, "Journal", "How much this file has found and done of everything, each counted against all there is.", PORT_SETTING_IN_GAME, journal,
                           "journal progress completion trouble center badges recipes tattle star pieces");
    portPauseAddForm(&kTravelForm);
    portPauseAddForm(&kJournalForm);

    static const char* const kDifficulty[] = {"Original", "Easy (enemy HP 75 %, attacks 50 %)",
                                              "Hard (enemy HP 150 %, attacks 150 %)", "Custom"};
    portSettingsAddChoice("Gameplay", "Difficulty",
                          "How much HP enemies have and how hard they hit. Custom uses the two sliders below. HP "
                          "changes from the next battle.", kPlay,
                          "difficulty", kDifficulty, 4, "difficulty easy hard enemy hp attack damage");
    portSettingsAddSlider("Gameplay", "Enemy HP (custom)", "Enemy HP when Difficulty is Custom; 100 is the original.",
                          kPlay, "difficulty_enemy_hp", 25, 300, "%d %%", "difficulty enemy hp custom");
    portSettingsAddSlider("Gameplay", "Enemy attack (custom)",
                          "Enemy damage when Difficulty is Custom; 100 is the original.", kPlay,
                          "difficulty_enemy_attack", 25, 300, "%d %%", "difficulty enemy attack damage custom");
    // (By command type: Timing assist by command type below, port/settings/features/dojo.cpp)
    static const char* const kAssist[] = {"Off", "Wider windows", "Automatic", "By command type"};
    portSettingsAddChoice("Accessibility", "Action commands: attacks",
                          "Easier attack timing: wider windows, done for you, or set per command type (Timing "
                          "assist by command type).",
                          kPlay,
                          "ac_attack_assist", kAssist, 4, "action command assist timing auto attack");
    portSettingsAddChoice("Accessibility", "Action commands: guards",
                          "Wider Guard and Superguard windows, or every attack guarded for you (a Superguard is "
                          "still up to you).",
                          kPlay, "ac_guard_assist", kAssist, 4, "action command assist guard superguard auto");
    // (one switch for every team-attack style command: bros_attacks_pc.c's beats, the PM64 partners' moves)
    portSettingsAddToggle("Accessibility", "Faster action commands",
                          "Bros. Attacks, team attacks and the PM64 partners' moves at a quicker pace: less time to "
                          "see each press coming and tighter windows. Off, they keep a pace made for people.",
                          kPlay, "ac_fast_timing", "action command fast faster quick tight team bros attack timing");
    portSettingsSetInside("Faster action commands", "Action commands: attacks"); // (inside its panel: 8 rows a page)
  }
} sRegister;

} // namespace

extern "C" const char* portRemakeVivianWhyLocked(const int* value); // (remake_vivian.cpp)
extern "C" const char* portRemakeTextLangWhyLocked(const int* value); // (remake_text_lang.cpp)
extern "C" const char* portEuTextWhyLocked(const int* value);         // (eu_text.cpp)
extern "C" const char* portRemakeLookWhyLocked(const int* value);   // (remake_look.cpp)
extern "C" const char* portPixlsWhyLocked(const int* value);        // (pixls.cpp)

// Play as while Brothers mode is on: the pick is kept but not used (luigi_pc.c's portPlayAs)
extern "C" const char* portSettingWhyLocked(const int* value) {
  // (the row shown is play_as, the picks offered: its copy is asked; playable_luigi's own by the Start menu's own)
  if (value != nullptr && (value == portSettingsFind("playable_luigi") || value == portSettingsChoiceOfValue("play_as")) &&
      portBrothersSetting()) {
    return "Not while Brothers mode is on.";
  }
  // (Play as is free whatever Luigi's partners is: 0.7.0's own set dropped the "Luigi & his partners" lock)
  // Luigi's partners on a release whose models differ from the ones their animations fit (luigi_model_pc.c)
  if (value != nullptr && (value == portSettingsFind("luigi_partners") || value == portSettingsChoiceOfValue("luigi_partners")) &&
      !portLuigiFriendsFit()) {
    return "Unavailable: this release's models for them differ from the ones their animations were made for.";
  }
  // Brothers mode (and Luigi beside Mario or in the partner's place) while a guest playing together: the host's
  // world's, the same in every game of the room (online_local.h's session rules); said, never a change ignored
  if (value != nullptr && portStateSyncCoopGuest() &&
      (value == portSettingsFind("brothers_mode") || value == portSettingsFind("brothers_luigi_partner") ||
       value == portSettingsChoiceOfValue("brothers_mode_choice"))) {
    return "Online, the host's world decides: only the host can change Brothers mode.";
  }
  // Vivian's lines as in the remake: greyed until a remake is linked (remake_vivian.cpp)
  if (const char* why = portRemakeVivianWhyLocked(value)) {
    return why;
  }
  // Text from the remake: greyed until a remake is linked (remake_text_lang.cpp)
  if (const char* why = portRemakeTextLangWhyLocked(value)) {
    return why;
  }
  // European text fixes: greyed until a European disc is in the library (eu_text.cpp)
  if (const char* why = portEuTextWhyLocked(value)) {
    return why;
  }
  // the Remake look: greyed until a remake is linked too (remake_look.cpp)
  if (const char* why = portRemakeLookWhyLocked(value)) {
    return why;
  }
  // the Pixls' one switch: greyed until Super Paper Mario is linked (pixls.cpp)
  if (const char* why = portPixlsWhyLocked(value)) {
    return why;
  }
  // the stylish turn replay keeps whole game states in memory (turn_replay_aurora.c): not on a device short of it
  if (value != nullptr && value == portSettingsFind("lab_stylish_replay") && portMemGuardLow()) {
    return "Unavailable: this device is low on memory.";
  }
  return nullptr;
}
