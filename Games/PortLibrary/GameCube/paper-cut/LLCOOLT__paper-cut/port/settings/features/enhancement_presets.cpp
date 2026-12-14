// Setups (0.7.0; port/include/port/presets.h): Settings > Adventure > Style and hero > Presets, the Start menu's
// Presets row (which opens the setup page, port/src/aurora/pause_presets_aurora.c) and the launcher's setup page (first
// start, the Play tab's Setup line: launcher_ui.cpp). A setup is a base (Classic or Classic+), rules (Original, Remake,
// Story, Challenge) and packs (Paper Mario 64, Super Paper Mario, Sticker Star, Party and online, Brothers, Explorer,
// Randomizer, Accessible, Speedrun timer). Each layer is made of parts (lists of key = value); putting a setup in
// place sets every key any layer names, and the gameplay set (kGameplay), to the setup's value: Classic's is off (0)
// for every named key and the default for the rest, and each layer over it in order. So any setup can follow any
// other, both ways, and Classic is the way back from all. Controls, looks, sound and video are outside: no setup
// touches them, except a pack's extras (Accessible's accessibility settings, who plays in Brothers). The setup the
// settings match is read, never stored; one that matches none is Custom (the nearest, and how many differ).
//
// The old presets (Vanilla ... Speedrun, 0.5.0 to 0.6.0) stay below as the building blocks and for the migrations of
// settings from older releases; no page lists them any more.
//
// Remake rules is remake_rules.inc: one REMAKE_RULE("key", value) line per remake change, appended
// to by each feature that adds one. The Remake page opens with the same list as one switch: Play it
// like the Switch remake. The Paper Mario 64 page has one too: Everything Paper Mario 64.
//
// Tests: $TTYD_PRESETS_TEST=1 puts each setup in place once the game draws and reads it back ("[setup] test ..."),
// then puts the settings back as they were; =show logs the setup shown and every setting away from its default.
// $TTYD_SETUP_USE puts one in place at the start (setupNamed); $TTYD_SETUP_BASELINE=1 (the test harness's) keeps a
// new install at the defaults, as before setups.
#include "../settings_ui.h"
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/replay.h"
#include "port/restart.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/sticker_star.h"
#include "port/tr.h"
#include "../enhancement_presets.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_internal.h> // ImGuiItemFlags_MixedValue (a pack partly on)

#include <algorithm>
#include <cfloat>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

extern "C" {
#include "port/gameplus.h"
#include "port/pm64.h"
#include "port/qol.h"
#include "port/toggles.h"
}
#include "port/spm.h"

namespace {

constexpr const char* kTab = "Enhancements";

struct Value {
  const char* key;
  int value;
};

#define REMAKE_RULE(key, value) {key, value},
const Value kRemake[] = {
#include "remake_rules.inc"
};
#undef REMAKE_RULE

// Every setting that changes play, by where it is shown: each preset puts all of these at its value or
// the default. (Also every key a preset's parts name.) Left out on purpose, as the player's own (kOwn
// below): who plays (Play as, co-op, Brothers mode), a setting's fine-tuning (custom difficulty, boost
// speed, seeds), the accessibility settings and the tools (rewind, fast-forward, save states, camera).
const char* const kGameplay[] = {
    // Gameplay
    "difficulty", "level_sync", "skip_any_scene", "text_hold_skip", "fast_field_text", "battle_speed",
    "fast_battle_menus", "run_speed",
    // Remake (remake_rules.inc's keys come with kRemake) and its Start in Rogueport
    "rogueport_start", "start_in_rogueport",
    // Enhancements: Field
    "fast_travel", "walk_boost", "save_no_prompt", "storage_anywhere", "collectible_tracker",
    // Battle
    "battle_popups", "battle_grades", "free_tattle", "levelup_dpad", "gameover_retry", "balanced_badges",
    "no_stage_hazards", "no_audience_throws", "auto_win_weak", "glitz_pit_kind", "coin_multiplier",
    "exp_multiplier", "pit_plus",
    // Characters
    "quick_swap", "partner_revive", "heal_all_partners", "shared_partner_hp",
    // Items and badges
    "sell_helper", "pc_recipes", "badge_loadouts", "pc_badges",
    // Story
    "skip_interludes", "pace_trims", "new_game_plus", "stat_caps",
    // Restorations: the one that changes play (the others are looks and text)
    "pg_jp_recipes",
    // Small comforts that change play (niceties.cpp)
    "see_enemy_hp", "countdown_more_time", "travel_home",
    // Skip the tutorials (tutorials.cpp)
    "skip_tutorials",
    // Battle aids that change play (battle_aids.cpp)
    "battle_retry", "calm_camera", "audience_requests",
    // Rogueport's guide, the album's hints, field studies and partners at home (their own files)
    "pc_guide", "album", "field_study", "partners_home",
    // Paper Mario 64 (with a ROM linked)
    "pm64_partners", "pm64_met_all", "pm64_join", "pm64_field", "pm64_enemies", "pm64_story_enemies",
    "pm64_badges", "pm64_recipes", "pm64_bosses", "pm64_boss_scale",
    // Super Paper Mario's Pixls, how they join (spm_bosses.cpp: won from their bosses by default)
    "spm_pixl_join", "spm_pixl_met_all",
    // (Spin Dash, 0.5.1: off in every preset but the Paper Mario 64 one, as its default; Console-accurate and
    // Original put it back off)
    "pm64_spin",
    // (0.5.1's Spring Jump from standing only, #53: a change to play, its default in every preset)
    "spring_jump_standing",
    // Audio's Jukebox (a Paper Cut helper)
    "jukebox",
    // Multiplayer's rules (who plays is the players' own)
    "duo_moves", "team_bonus", "audience_players", "bros_attacks",
    // Modes: the switches that change the story's play
    "mirror_mode", "master_quest", "directors_cut", "remix_enemies", "remix_badge_draft", "chaos_mode",
    "fun_moon_gravity", "daily_specials", "pg_pit_whacka", "pg_second_tattles", "pg_boo_quiz", "pg_newsletter",
    "pg_dark_boo", // (off by default: dark_boo.cpp)
    "pg_crane_prizes", "pg_buy_tokens", "remix2_fights", "remix2_traits", "remix2_bosses", // (remix2.cpp)
    // Challenges
    "challenge_ohko", "challenge_guard", "challenge_commands", "challenge_no_battle_items", "enemy_variants",
    // Practice and streaming
    "speedrun_timer", "timer_load_removal", "timer_autostart", "rng_fixed", "crowd_control",
};

// changes play, but the player's own: never reset by a preset (the test's check names any other)
const char* const kOwn[] = {
    "luigi_met_all", // (0.7.0: Luigi's partners' "from the start": the pack turns on luigi_partners itself)
    "playable_luigi", "luigi_high_jump", "second_player", "brothers_mode", "brothers_luigi_partner", "dungeon_master",
    "difficulty_enemy_hp", "difficulty_enemy_attack", "walk_boost_speed", "new_game_plus_from", "remix_seed",
    "paper_tower_seed", "ac_attack_assist", "ac_guard_assist", "slow_speed", "slow_speed_battle", "hold_to_mash",
    "crowd_harmful", "page_turn", "settings_per_file", "console_accurate", "pm64_enemies_mix",
    // (0.6.0's: modes' own rules and seeds, co-op and online's own, practice and developer tools, and switches
    // that change saves; left as the player has them, as before they were named here)
    "shared_storage", "rules_legend_rank", "coop_own_badges", "pg_hide_toadsworth", "split_screen", "lab_online_own",
    "lab_lua_party", "practice_lag", "lab_lottery_practice", "dev_view", "story_mode", "lab_versus_sets",
    "glitz_career_difficulty", "pit1000_seed", "lab_exhibition_medals", "rogue_difficulty", "rogue_floors",
    "rogue_seed", "rogue_unlocks", "rogue_pm64", "rogue_encore", "lab_chapters2", "player_troubles",
};

// comforts only: nothing a battle or the story feels
const Value kVanillaPlus[] = {
    {"quick_swap", 1},        {"save_no_prompt", 1},    {"levelup_dpad", 1},      {"skip_scenes", 1},
    {"skip_any_scene", 1},    {"text_hold_skip", 1},    {"rogueport_start", 1},   {"fast_battle_menus", 1},
    {"battle_popups", 1},     {"fast_field_text", 1},   {"partner_hint", 1},      {"talk_prompts", 1},
    {"mail_no_stop", 1},      {"list_lr_scroll", 1},    {"shop_plus", 1},         {"save_file_details", 1},
    {"battle_fp_preview", 1}, {"battle_sp_grey", 1},
};

// 0.5.0 to 0.6.0's Enhanced, over Vanilla+ and the remake's: the port's own helpers (now in Story; kept to know
// an Enhanced setup at start: migrate)
const Value kEnhancedOld[] = {
    {"bigger_bag", 1},  {"heal_all_partners", 1}, {"partner_revive", 1}, {"fast_travel", 1},
    {"storage_anywhere", 1}, {"walk_boost", 1},   {"free_tattle", 1},    {"gameover_retry", 1},
    {"sell_helper", 1}, {"jukebox", 1},
};

// over Vanilla+ and the remake's: every helper Enhanced had, and easier battles (Enhanced and Story merged, 0.6.0)
const Value kStory[] = {
    {"bigger_bag", 1},        {"heal_all_partners", 1}, {"partner_revive", 1},   {"fast_travel", 1},
    {"storage_anywhere", 1},  {"walk_boost", 1},        {"free_tattle", 1},      {"gameover_retry", 1},
    {"sell_helper", 1},       {"jukebox", 1},           {"difficulty", 1},       {"levelup_heal_party", 1},
    {"full_bag_use", 1},      {"battle_speed", 1},      {"auto_win_weak", 1},    {"rules_flee_coins", 1},
    {"coin_hints", 1},        {"skip_interludes", 1},
};

// over Vanilla+: harder rules, no helpers
const Value kChallenge[] = {
    {"difficulty", 2},          {"level_sync", 2},          {"challenge_commands", 1}, {"balanced_badges", 1},
    {"rules_hazard_pierce", 1}, {"rules_buzzy_blast", 1},   {"rules_bomb_no_sp", 1},   {"rules_retattle", 1},
};

// over Vanilla+: getting around
const Value kExplorer[] = {
    {"fast_travel", 1},          {"walk_boost", 1},            {"storage_anywhere", 1},
    {"collectible_tracker", 2},  {"remake_warp_pipes", 1},     {"remake_shortcut_pipes", 1},
    {"remake_chapter_shortcuts", 1}, {"remake_steeple_stairs", 1}, {"remake_pipe_a", 1},
    {"remake_pipe_room", 1},
};

// over Vanilla+: finding everything
const Value kCompletionist[] = {
    {"collectible_tracker", 2}, {"coin_hints", 1},  {"free_tattle", 1},   {"pg_second_tattles", 1},
    {"fast_travel", 1},         {"coin_cap", 1},    {"sell_helper", 1},   {"storage_anywhere", 1},
    {"bigger_bag", 1},          {"badge_loadouts", 1},
};

// over Vanilla+: playing together on one screen (turns on the co-op rules, which start off)
const Value kCouch[] = {
    {"partner_revive", 1}, {"gameover_retry", 1}, {"battle_speed", 1},
    {"duo_moves", 1},      {"team_bonus", 1},     {"audience_players", 1},
};
const Value kCouchExtras[] = {{"second_player", 1}};

// over Vanilla+: Mario and Luigi, the Bros. Attacks through the story and the duo moves (always: alone too)
const Value kBrothers[] = {{"duo_moves", 2}, {"bros_attacks", 1}};
// who plays (the player's own, outside the gameplay set): Mario, with Luigi beside him as player 2
const Value kBrothersExtras[] = {
    {"brothers_mode", 1}, {"brothers_luigi_partner", 0}, {"second_player", 1}, {"playable_luigi", 0},
};

// Super Paper Mario (linked): nothing over Vanilla+ that changes play; its Pixls as the partners, in the field
// and in battle, and its music (outside the gameplay set: only this preset sets them)
const Value kSpmExtras[] = {{"pixls", 1}, {"spm_music", 1}};

// over Vanilla+: fewer ways to fail
const Value kAccessible[] = {{"gameover_retry", 1}, {"partner_revive", 1}, {"free_tattle", 1}};
// the accessibility settings (outside the gameplay set: only this preset sets them, the others leave them)
const Value kAccessibleExtras[] = {
    {"less_flashing", 1},    {"less_shake", 1},      {"text_scale", 125}, {"captions", 1},
    {"ac_attack_assist", 1}, {"ac_guard_assist", 1}, {"hold_to_mash", 1}, {"slow_speed", 2},
    {"slow_speed_battle", 1},
};

// over Vanilla+: everything from the linked Paper Mario 64 (how its partners join, the boss list: their own
// pages; pm64_met_all and pm64_field at their defaults)
const Value kPm64[] = {
    {"pm64_partners", 1}, {"pm64_story_enemies", 1}, {"pm64_bosses", 1}, {"pm64_badges", 1}, {"pm64_recipes", 1},
};
// its music, sounds and Star Spirits (outside the gameplay set)
const Value kPm64Extras[] = {
    {"pm64_boss_music", 1}, {"pm64_sfx", 1}, {"pm64_sfx_general", 1}, {"pm64_star_spirits", 1},
};

// over Vanilla+: getting around a shuffled world quickly
const Value kRandomizer[] = {
    {"bigger_bag", 1}, {"fast_travel", 1}, {"storage_anywhere", 1}, {"walk_boost", 1}, {"gameover_retry", 1},
};

// nothing that changes play; the timer on
const Value kSpeedrun[] = {
    {"speedrun_timer", 2}, {"timer_load_removal", 1}, {"timer_autostart", 1},
};

struct Part {
  const Value* values;
  int count;
};
#define PART(a) Part{a, int(sizeof(a) / sizeof(a[0]))}

enum : unsigned {
  kPicker = 1, // in the first-run picker
  kNeedsRom = 2, // Paper Mario 64: only with a ROM linked
  kNeedsSpm = 4, // Super Paper Mario: only with it linked
};

enum Group { kClassic, kHelpful, kHarder, kSpecial, kGroups };
const char* const kGroupNames[kGroups] = {"Classic", "Helpful", "Challenge", "Special"};

struct Preset {
  const char* name;
  const char* tagline; // a few words: its tile
  const char* about;   // one sentence: the detail line (what it changes in full: the page's expander)
  Part parts[3];       // in order: a later part's value wins
  Part extras;         // outside the gameplay set: set by this preset only
  unsigned flags;
  Group group;
  int item;         // its picture: this item's icon (the game's own; mario_pouch.h's ITEM_ numbers)
  const char* icon; // the same icon made for the launcher: art/launcher/presets/<icon>.png
};

// (the items by mario_pouch.h's numbers: the settings files are built without the game's headers)
const Preset kPresets[] = {
    // (no parts: every setting that changes play back to its default, the way back from the others)
    {"Vanilla", "The original game", "Every setting that changes play at its default, as on the console.",
     {}, {}, kPicker, kClassic, 0x94 /* Mushroom */, "vanilla"},
    {"Vanilla+", "Original, with comforts",
     "The original rules, with quick-swap, faster text and menus, and skippable scenes.",
     {PART(kVanillaPlus)}, {}, kPicker, kClassic, 0x95 /* Super Shroom */, "vanilla_plus"},
    {"Remake rules", "Play it like the remake",
     "Every change the remake made: bag sizes, coins, balance, hints and more.",
     {PART(kRemake)}, {}, kPicker, kClassic, 0x57 /* Shine Sprite */, "remake"},
    // (Enhanced, 0.5.0 to 0.6.0, is in this one now)
    {"Story", "Relaxed, for the story",
     "Easy battles and every helper: the remake's rules, fast travel, a bigger bag, revives and retries.",
     {PART(kVanillaPlus), PART(kRemake), PART(kStory)}, {}, kPicker, kHelpful, 0x8A /* Sleepy Sheep */, "story"},
    {"Challenge", "Tougher fights",
     "Hard difficulty, enemies at Mario's level, narrower attack commands, no helpers.",
     {PART(kVanillaPlus), PART(kChallenge)}, {}, kPicker, kHarder, 0x8B /* POW Block */, "challenge"},
    {"Explorer", "Getting around faster",
     "Fast travel, a walking boost, the remake's pipes and storage at every Save Block.",
     {PART(kVanillaPlus), PART(kExplorer)}, {}, 0, kHelpful, 0x32 /* Magical Map */, "explorer"},
    {"Completionist", "Find everything",
     "Star Piece and Shine Sprite trackers, coin hints, free Tattles and fast travel.",
     {PART(kVanillaPlus), PART(kCompletionist)}, {}, 0, kHelpful, 0x7D /* Star Piece */, "completionist"},
    {"Couch party", "Together on one screen",
     "Second player on, duo moves, the team bonus and gentler battles.",
     {PART(kVanillaPlus), PART(kCouch)}, PART(kCouchExtras), 0, kSpecial, 0xDB /* Couple's Cake */, "couch"},
    {"Brothers", "Mario and Luigi together",
     "Brothers mode: Luigi beside Mario as player 2, with the Bros. Attacks and duo moves.",
     {PART(kVanillaPlus), PART(kBrothers)}, PART(kBrothersExtras), 0, kSpecial, 0x96 /* Ultra Shroom: Luigi's green */,
     "enhanced" /* (the launcher's Ultra Shroom: Enhanced's, before it went into Story) */},
    {"Accessible", "Easier to see and play",
     "Retry on Game Over, bigger text, captions, wider timing, less flashing and shake.",
     {PART(kVanillaPlus), PART(kAccessible)}, PART(kAccessibleExtras), 0, kHelpful, 0x97 /* Life Shroom */,
     "accessible"},
    {"Paper Mario 64", "Both adventures in one",
     "Your linked Paper Mario 64's partners, enemies, bosses, badges, recipes, music and sounds.",
     {PART(kVanillaPlus), PART(kPm64)}, PART(kPm64Extras), kPicker | kNeedsRom, kSpecial, 0 /* Mario's head */,
     "pm64"},
    {"Super Paper Mario", "The Pixls by your side",
     "Your linked Super Paper Mario's Pixls as your partners, in the field and in battle, and its music.",
     {PART(kVanillaPlus)}, PART(kSpmExtras), kNeedsSpm, kSpecial, 0x7B /* Heart (its Pure Hearts) */, "spm"},
    {"Randomizer", "Helpers for a shuffled world",
     "Vanilla+ with fast travel, a bigger bag and storage anywhere; the seed is on Randomizer.",
     {PART(kVanillaPlus), PART(kRandomizer)}, {}, 0, kSpecial, 0xA3 /* Mystery */, "randomizer"},
    {"Speedrun", "The timer, nothing else",
     "Nothing that changes play, and the speedrun timer with load removal.",
     {PART(kSpeedrun)}, {}, 0, kSpecial, 0x8C /* Stopwatch */, "speedrun"},
};
constexpr int kCount = int(sizeof(kPresets) / sizeof(kPresets[0]));

// the presets as shown: by group, each group in the list's order
const std::vector<int>& shownOrder() {
  static std::vector<int> order;
  if (order.empty()) {
    for (int g = 0; g < kGroups; g++) {
      for (int p = 0; p < kCount; p++) {
        if (kPresets[p].group == g) {
          order.push_back(p);
        }
      }
    }
  }
  return order;
}

constexpr const char kNeedRom[] = "Link your Paper Mario ROM first: Settings, Games and mods, Link Paper Mario 64.";
constexpr const char kNeedSpm[] = "Link your Super Paper Mario first: Settings, Games and mods, Your games.";
constexpr const char kLocked[] = "Console-accurate mode is on: these stay as on the console until it is off.";

int sLastApplied = -1; // this run's last preset put in place (of two that match, the one shown)

// a setting's value by key: a declared one, or the backend's field (Run speed)
int* find(const char* key) {
  if (std::strcmp(key, "run_speed") == 0) {
    return &portSettings()->runSpeed;
  }
  portGameplusDeclare();
  portQolDeclare();
  return portSettingsFind(key);
}

int defaultOf(const char* key) {
  int v = 0;
  portSettingsDefault(key, &v);
  return v;
}

// --- The gameplay set, and each preset's value for each of its keys (made once)

struct Entry {
  const char* key;
  int* at; // nullptr: not declared (yet: looked for again)
  int def;
};

struct Table {
  std::vector<Entry> keys;               // kGameplay, then each part's keys not in it
  std::vector<std::vector<int>> wanted;  // [preset][key]
};

Table& table() {
  static Table t;
  if (t.keys.empty()) {
    std::set<std::string> seen;
    auto add = [&](const char* key) {
      if (seen.insert(key).second) {
        t.keys.push_back({key, nullptr, 0});
      }
    };
    for (const char* key : kGameplay) {
      add(key);
    }
    for (const Preset& p : kPresets) {
      for (const Part& part : p.parts) {
        for (int i = 0; i < part.count; i++) {
          add(part.values[i].key);
        }
      }
    }
    t.wanted.resize(kCount);
  }
  // resolve what isn't yet (a feature declares its keys on first use), with its default and each preset's value
  bool changed = false;
  for (Entry& e : t.keys) {
    if (e.at == nullptr && (e.at = find(e.key)) != nullptr) {
      e.def = defaultOf(e.key);
      changed = true;
    }
  }
  if (changed || t.wanted[0].size() != t.keys.size()) {
    for (int p = 0; p < kCount; p++) {
      std::vector<int>& w = t.wanted[p];
      w.assign(t.keys.size(), 0);
      for (size_t k = 0; k < t.keys.size(); k++) {
        w[k] = t.keys[k].def;
        for (const Part& part : kPresets[p].parts) {
          for (int i = 0; i < part.count; i++) {
            if (std::strcmp(part.values[i].key, t.keys[k].key) == 0) {
              w[k] = part.values[i].value;
            }
          }
        }
      }
    }
  }
  return t;
}

// how many settings differ from preset p (the gameplay set and its extras)
int differences(int p) {
  Table& t = table();
  int n = 0;
  for (size_t k = 0; k < t.keys.size(); k++) {
    if (t.keys[k].at != nullptr && *t.keys[k].at != t.wanted[p][k]) {
      n++;
    }
  }
  const Part& x = kPresets[p].extras;
  for (int i = 0; i < x.count; i++) {
    const int* at = find(x.values[i].key);
    n += at != nullptr && *at != x.values[i].value;
  }
  return n;
}

// how many settings preset p names: its gameplay values away from the defaults, and its extras
int named(int p) {
  Table& t = table();
  int n = kPresets[p].extras.count;
  for (size_t k = 0; k < t.keys.size(); k++) {
    n += t.keys[k].at != nullptr && t.wanted[p][k] != t.keys[k].def;
  }
  return n;
}

// the preset the settings match now (-1: Custom), and the nearest one with its count of differences. Of two
// as near (Super Paper Mario is Vanilla+ and its extras), the one last put in place, else the one naming more.
int current(int* nearest = nullptr, int* differ = nullptr) {
  int best = -1, bestN = 1 << 30;
  for (int p = 0; p < kCount; p++) {
    const int n = differences(p);
    if (n < bestN || (n == bestN && best != sLastApplied && (p == sLastApplied || named(p) > named(best)))) {
      best = p;
      bestN = n;
    }
  }
  if (nearest != nullptr) {
    *nearest = best;
  }
  if (differ != nullptr) {
    *differ = bestN;
  }
  return bestN == 0 ? best : -1;
}

bool available(int p) {
  return portConsoleAccurate() == 0 && ((kPresets[p].flags & kNeedsRom) == 0 || portPm64Linked() != PM64_NONE) &&
         ((kPresets[p].flags & kNeedsSpm) == 0 || portSpmLinked() != 0);
}

// why preset p can't be put in place now (English), or NULL
const char* whyNot(int p) {
  if (portConsoleAccurate() != 0) {
    return kLocked;
  }
  if ((kPresets[p].flags & kNeedsRom) != 0 && portPm64Linked() == PM64_NONE) {
    return kNeedRom;
  }
  if ((kPresets[p].flags & kNeedsSpm) != 0 && portSpmLinked() == 0) {
    return kNeedSpm;
  }
  return nullptr;
}

void apply(int p) {
  Table& t = table();
  for (size_t k = 0; k < t.keys.size(); k++) {
    if (t.keys[k].at != nullptr) {
      *t.keys[k].at = t.wanted[p][k];
    }
  }
  const Part& x = kPresets[p].extras;
  for (int i = 0; i < x.count; i++) {
    if (int* at = find(x.values[i].key)) {
      *at = x.values[i].value;
    }
  }
  sLastApplied = p;
  std::printf("[presets] %s applied\n", kPresets[p].name);
  std::fflush(stdout);
  portSettingsSave();
}

void muted(const char* text) {
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", text);
  ImGui::PopStyleColor();
}

// --- Setups (0.7.0): a base, a set of rules and packs (port/include/port/presets.h). The old presets above stay
// as the building blocks (their parts) and for the migrations below; no page shows them as a list any more.
//
// A setup's value for each key: the base's first (Classic: every key any layer names off, the console's values; the
// rest of the gameplay set at its default), then Classic+'s comforts, the rules' part, then each ticked pack's, a
// later one's value winning. Every key a layer names is in the set every setup puts in place, so a pack unticked
// turns its content off. A pack for a game that isn't linked (Paper Mario 64, Super Paper Mario, Sticker Star)
// leaves its keys as they are. Accessible's accessibility settings and Brothers' who plays are extras: set when
// ticked (Brothers mode off again when Brothers is unticked; Accessible's text size and captions stay as they are).

// Classic+: only comforts that make the game faster or smoother and leave how it plays alone (0.7.0).
// Vanilla+'s UI comforts without its Start in Rogueport (that skips the opening's story: Story rules, Randomizer)
const Value kPlusUi[] = {
    {"quick_swap", 1},        {"save_no_prompt", 1},    {"levelup_dpad", 1},      {"skip_scenes", 1},
    {"skip_any_scene", 1},    {"text_hold_skip", 1},    {"fast_battle_menus", 1}, {"battle_popups", 1},
    {"fast_field_text", 1},   {"partner_hint", 1},      {"talk_prompts", 1},      {"mail_no_stop", 1},
    {"list_lr_scroll", 1},    {"shop_plus", 1},         {"save_file_details", 1}, {"battle_fp_preview", 1},
    {"battle_sp_grey", 1},
    // the wheels (Controls' Partner wheel and Item wheel, their abilities): quick ways to what the menus do, as
    // quick-swap; off in Classic, so the Gear tab has no Item wheel key
    {"partner_wheel", 1},     {"item_wheel", 1},        {"wheel_abilities", 1},
};
// the speed comforts on by default before 0.7.0
const Value kComforts[] = {
    {"walk_boost", 1},      {"quick_moments", 1}, {"quick_itemget", 1}, {"quick_chest", 1},
    {"quick_saveblock", 1}, {"quick_pipe", 1},    {"menu_speed", 1},
};
// Paper Cut's own screens and notices, on by default, that change nothing of the game's: off in Classic (the title
// straight to the files, black bars, no notices), back on in Classic+
const Value kPlusScreens[] = {
    {"title_menu", 1}, {"side_bar_info", 1}, {"discover_notices", 1}, {"settings_moment", 1},
};
// the helpers on by default before 0.7.0 that change play or add to the game's screens: out of Classic+ (Classic turns
// them off), each in the layer it fits (kStoryHelp, Accessible's kAccessHelpers and kAccessMore), and all of them in
// Explorer too, so Everything (Classic+, Original, Tick all) keeps every one as the full game had it
const Value kStoryHelp[] = {
    {"rogueport_start", 1}, {"stay_beaten", 1},      {"easy_first_strike", 1}, {"pit_return", 1},
    {"missable_headsup", 1}, {"puzzle_help", 1},     {"checkin", 1},
};
const Value kAccessHelpers[] = {
    {"exact_numbers", 1}, {"audience_notes", 1}, {"landing_marker", 1}, {"signposts", 1},
    {"partner_aids", 1},  {"puzzle_help", 1},    {"stylish_cue", 1},    {"status_odds", 1},
    {"danger_lines", 1},  {"fight_preview", 1},  {"battle_log", 1},     {"spin_hold", 1},
};
const Value kAccessMore[] = {
    {"easy_first_strike", 1}, {"tactics_extras", 1}, {"badge_totals", 1}, {"rankup_preview", 1},
};
// (Explorer's share of them: the ones above that were on by default, and the extras' own: battle recaps, loadout codes)
const Value kExplorerHelp[] = {
    {"stay_beaten", 1},   {"easy_first_strike", 1}, {"pit_return", 1},    {"missable_headsup", 1},
    {"checkin", 1},       {"tactics_extras", 1},    {"badge_totals", 1},  {"rankup_preview", 1},
    {"loadout_codes", 1}, {"battle_recap", 1},
};

// Classic's audit: each setting on by default that changes play, the game's text,
// sound or screens, at the original game's value once Classic is in place (the tests' check: classicAudit)
const Value kClassicOriginal[] = {
    {"lab_scrapbook", 0}, {"achievements", 0}, {"album", 0}, {"remake_gallery", 0}, {"badge_stall_on", 0},
    {"badge_try", 0}, {"status_odds", 0}, {"tactics_extras", 0}, {"easy_first_strike", 0}, {"danger_lines", 0},
    {"battle_log", 0}, {"stylish_cue", 0}, {"audience_notes", 0}, {"fight_preview", 0}, {"battle_recap", 0},
    {"bros_attacks", 0}, {"walk_boost", 0}, {"challenge_seals", 0}, {"checkin", 0}, {"four_fighters", 0},
    {"coop_moves", 0}, {"discover_notices", 0}, {"exact_numbers", 0}, {"badge_totals", 0}, {"landing_marker", 0},
    {"signposts", 0}, {"partner_aids", 0}, {"stay_beaten", 0}, {"quick_itemget", 0}, {"quick_chest", 0},
    {"quick_saveblock", 0}, {"quick_pipe", 0}, {"field_study", 0}, {"field_trials", 0}, {"guard_notes", 0},
    {"missable_headsup", 0}, {"loadout_codes", 0}, {"menu_speed", 0}, {"mode_on_versus", 0}, {"mode_on_raid", 0},
    {"mode_on_quiz", 0}, {"mode_on_bingo", 0}, {"mode_on_cards", 0}, {"mode_on_pit_coop", 0},
    {"mode_on_dungeon_master", 0}, {"mode_on_boss_rush", 0}, {"mode_on_refights", 0}, {"mode_on_endless_pit", 0},
    {"mode_on_career", 0}, {"mode_on_puzzles", 0}, {"mode_on_dojo", 0}, {"mode_on_leaderboards", 0},
    {"mode_on_ghost_races", 0}, {"mode_on_time_trials", 0}, {"mode_on_rogue", 0}, {"mode_on_pit1000", 0},
    {"mode_on_chapters", 0}, {"mode_on_paper_tower", 0}, {"mode_on_trophy_room", 0}, {"mode_on_screening", 0},
    {"mode_on_exhibitions", 0}, {"mode_on_troubles", 0}, {"mode_on_box_office", 0}, {"mode_on_this_week", 0},
    {"mode_on_daily_seed", 0}, {"mode_on_map_editor", 0}, {"mode_on_levels", 0}, {"remake_sfx_on", 0},
    {"partners_home", 0}, {"pc_guide", 0}, {"coop_pings", 0}, {"pit_return", 0}, {"special_bowser", 0},
    {"special_more", 0}, {"special_peach", 0}, {"mario_bunk", 0}, {"moon_cannon", 0}, {"watch_crowd", 0},
    {"postcards", 0}, {"puzzle_help", 0}, {"rando_importance", 0}, {"rankup_preview", 0}, {"recipe_cook", 0},
    {"skip_any_scene", 0}, {"second_player", 0}, {"settings_moment", 0}, {"side_bar_info", 0}, {"parlor_league", 0},
    {"zess_orders", 0}, {"photo_jobs", 0}, {"rando_readings", 0}, {"wanted_posters", 0}, {"treasure_maps", 0},
    {"prince_mush", 0}, {"title_follows", 0}, {"dress_up", 0}, {"journal_books", 0}, {"title_menu", 0},
    {"troubles_more", 0}, {"trouble_notes", 0}, {"clue_notebook", 0}, {"world_entrances", 0}, {"pg_dark_boo", 0},
    {"lab_adventure_numbers", 0}, {"spin_hold", 0}, {"item_wheel", 0}, {"partner_wheel", 0}, {"wheel_abilities", 0},
};

// the remake's own additions (Prince Mush, its sounds, its art gallery: each acts only with the remake linked)
const Value kRemakeAdded[] = {{"prince_mush", 1}, {"remake_sfx_on", 1}, {"remake_gallery", 1}};

// the modes (settings_layout.cpp's kModes: each one's Show switch), and Modes in the world with them: its hosts
// offer only the modes that are on (world_entrances_aurora.c)
const Value kModesBattle[] = {
    {"mode_on_boss_rush", 1}, {"mode_on_refights", 1}, {"mode_on_endless_pit", 1}, {"mode_on_career", 1},
    {"mode_on_puzzles", 1},   {"mode_on_dojo", 1},     {"mode_on_rogue", 1},       {"mode_on_pit1000", 1},
    {"mode_on_paper_tower", 1}, {"mode_on_exhibitions", 1}, {"world_entrances", 1},
};
const Value kModesParty[] = {
    {"mode_on_versus", 1}, {"mode_on_raid", 1},     {"mode_on_quiz", 1},           {"mode_on_bingo", 1},
    {"mode_on_cards", 1},  {"mode_on_pit_coop", 1}, {"mode_on_dungeon_master", 1}, {"world_entrances", 1},
};
const Value kModesRaces[] = {
    {"mode_on_leaderboards", 1}, {"mode_on_ghost_races", 1}, {"mode_on_time_trials", 1}, {"world_entrances", 1},
};
// after the story, and the ones no other pack names (the editors, This week)
const Value kModesStory[] = {
    {"mode_on_chapters", 1},  {"mode_on_trophy_room", 1}, {"mode_on_screening", 1}, {"lab_curtain_call", 1},
    {"mode_on_troubles", 1},  {"mode_on_box_office", 1},  {"mode_on_this_week", 1}, {"mode_on_map_editor", 1},
    {"mode_on_levels", 1},    {"world_entrances", 1},
};
const Value kModesRemix[] = {{"lab_remix_v2", 1}, {"mode_on_daily_seed", 1}, {"world_entrances", 1}};

// Story rules: the remake's, and easier battles with every helper (kStory)
// Challenge rules: harder, no helpers, the challenge seals and the battle runs
const Value kChallengeMore[] = {{"challenge_seals", 1}};

// Explorer: the side jobs, the story's and after-the-story's extras, restored content, the new badges and dishes,
// the Journal's additions, fast travel and the trackers, Rogueport's guide
const Value kExplorerPack[] = {
    {"parlor_league", 1},     {"zess_orders", 1},       {"photo_jobs", 1},          {"field_trials", 1},
    {"troubles_more", 1},     {"trouble_notes", 1},     {"wanted_posters", 1},      {"treasure_maps", 1},
    {"express_mysteries", 1}, {"pg_pit_whacka", 1},     {"pg_second_tattles", 1},   {"pg_newsletter", 1},
    {"pg_boo_quiz", 1},       {"pg_dark_boo", 1},       {"pg_crane_prizes", 1},   {"field_study", 1},         {"partners_home", 1},
    {"rs_chalk_outline", 1},  {"rs_bunny_boo", 1},      {"rs_xnaut_crowd", 1},      {"pg_jp_bad_ending", 1},
    {"pg_jp_hooktail_frogs", 1}, {"pg_jp_recipes", 1},  {"pc_badges", 1},           {"badge_builder", 1},
    {"badge_stall_on", 1},    {"pc_recipes", 1},        {"recipe_cook", 1},         {"badge_try", 1},
    {"achievements", 1},      {"postcards", 1},         {"album", 1},               {"lab_scrapbook", 1},
    {"lab_adventure_numbers", 1}, {"clue_notebook", 1}, {"guard_notes", 1},         {"challenge_seals", 1},
    {"fast_travel", 1},       {"travel_home", 1},       {"collectible_tracker", 2}, {"pc_guide", 1},
    // dress-up (the Start menu's Play as, Wardrobe and Looks keys), the title that follows the file, the Moon cannon
    // after the ending, and the Journal map's more Special places (with fast travel)
    {"dress_up", 1},          {"journal_books", 1},     {"title_follows", 1},       {"moon_cannon", 1},
    {"special_bowser", 1},    {"special_more", 1},      {"special_peach", 1},       {"mario_bunk", 1},
};
// Party and online: players 2 to 4 here or online, the crowd and the moves for all, the party games
const Value kPartyPack[] = {
    {"second_player", 1}, {"four_fighters", 1}, {"watch_crowd", 1}, {"coop_moves", 1},
    {"coop_pings", 1},    {"team_bonus", 1},
};
const Value kBrothersOff[] = {{"brothers_mode", 0}};
// Paper Mario 64 (linked): kPm64, its music, sounds, Star Spirits and the rest of its content on by default
const Value kPm64Pack[] = {
    {"pm64_boss_music", 1}, {"pm64_sfx", 1},     {"pm64_sfx_general", 1}, {"pm64_star_spirits", 1},
    {"pm64_stylish", 1},    {"pm64_spirit_moves", 1}, {"pm64_reunions", 1}, {"pm64_dojo", 1},
    {"pm64_star_beam", 1},
};
const Value kSpmPack[] = {
    {"pixls", 1}, {"flip_3d", 1}, {"flip_secrets", 1}, {"spm_bosses", 1}, {"spm_foes", 1}, {"spm_music", 1},
};
const Value kLuigiPack[] = {{"luigi_partners", 1}};
const Value kSsPack[] = {{"ss_kersti", 1}, {"ss_bosses", 1}, {"ss_things", 1}};
const Value kRandoPack[] = {{"rando_readings", 1}, {"rando_importance", 1}};
const Value kSpeedPack[] = {{"speedrun_timer", 2}};
const Value kRandoStart[] = {{"rogueport_start", 1}}; // (a shuffled world: straight to Rogueport)

struct Layer {
  const char* name;
  const char* line;
  Part parts[6];
  Part extras;    // set when ticked (outside the set every setup puts in place)
  Part extrasOff; // set when not ticked
};

const Layer kBases[PORT_SETUP_BASES] = {
    {"Classic", "The original game, as on the GameCube. Every extra off.", {}, {}, {}},
    {"Classic+", "The original, faster: quick-swap, quicker text, menus and moves, skippable scenes.",
     {PART(kPlusUi), PART(kComforts), PART(kPlusScreens)}, {}, {}},
};
const Layer kRules[PORT_SETUP_RULES] = {
    {"Original", "The game's own balance.", {}, {}, {}},
    {"Remake", "Every rule the remake changed, and its additions when it is linked.",
     {PART(kRemake), PART(kRemakeAdded)}, {}, {}},
    {"Story", "Easier fights and every helper, over the remake's rules.",
     {PART(kRemake), PART(kRemakeAdded), PART(kStory), PART(kStoryHelp)}, {}, {}},
    {"Challenge", "Harder fights, no helpers, and the battle runs.",
     {PART(kChallenge), PART(kChallengeMore), PART(kModesBattle)}, {}, {}},
};
const Layer kPacks[PORT_SETUP_PACKS] = {
    {"Paper Mario 64", "Its partners, foes, bosses, badges, Star Spirits and music.",
     {PART(kPm64), PART(kPm64Pack)}, {}, {}},
    {"Super Paper Mario", "The Pixls, its bosses, foes and music.", {PART(kSpmPack)}, {}, {}},
    {"Sticker Star", "Kersti, its bosses and its Things.", {PART(kSsPack)}, {}, {}},
    {"Party and online", "Players 2 to 4, here or online, and the party games.",
     {PART(kPartyPack), PART(kModesParty)}, {}, {}},
    {"Brothers", "Luigi beside Mario, with the Bros. Attacks.", {PART(kBrothers)}, PART(kBrothersExtras),
     PART(kBrothersOff)},
    {"Explorer", "Side jobs, mysteries, new badges, dress-up, trackers, helpers and the modes after the story.",
     {PART(kExplorerPack), PART(kExplorerHelp), PART(kAccessHelpers), PART(kModesStory), PART(kModesBattle),
      PART(kModesRaces)}, {}, {}},
    {"Randomizer", "Archipelago and Remix, with helpers for a shuffled world.",
     {PART(kRandoPack), PART(kRandomizer), PART(kRandoStart), PART(kModesRemix)}, {}, {}},
    {"Accessible", "Bigger text, captions, wider timing, less flashing, and every helper.",
     {PART(kAccessHelpers), PART(kAccessMore)}, PART(kAccessibleExtras), {}},
    {"Speedrun timer", "A timer with load removal, and the races. Best on Classic.", {PART(kSpeedPack),
     PART(kModesRaces)}, {}, {}},
    {"Luigi's partners", "Blooey, Jerry, Torque, Hayzee, Screamy and Patty, found in Rogueport.", {PART(kLuigiPack)}, {},
     {}},
};
constexpr unsigned kNotInTickAll = (1u << PORT_PACK_ACCESSIBLE) | (1u << PORT_PACK_SPEEDRUN);

const char* const kQuickNames[PORT_SETUP_QUICK] = {"Story", "Party", "Randomizer", "Speedrun", "Everything"};

constexpr const char kNeedLink[] = "Link it on the launcher first.";

bool packHere(int p) {
  switch (p) {
  case PORT_PACK_PM64:
    return portPm64Linked() != PM64_NONE;
  case PORT_PACK_SPM:
    return portSpmLinked() != 0;
  case PORT_PACK_SS:
    return portSsLinked() != 0;
  default:
    return true;
  }
}

unsigned packsHere() {
  unsigned m = 0;
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    m |= packHere(p) ? 1u << p : 0u;
  }
  return m;
}

// every key a setup puts in place: the gameplay set, then each layer's keys (in the order first named)
struct SKey {
  const char* key;
  int* at = nullptr;  // declared: its value (else read and written by key)
  bool named = false; // a layer names it: Classic's value is off (0), else its default
  unsigned packs = 0; // the packs that name it
  bool common = false; // the gameplay set, a base or the rules name it (put in place whatever is linked)
};
struct SetupTable {
  std::vector<SKey> keys;
  std::map<std::string, int> index;
  // each layer's values as (key, value), in order
  std::vector<std::pair<int, int>> bases[PORT_SETUP_BASES], rules[PORT_SETUP_RULES], packs[PORT_SETUP_PACKS];
};

SetupTable& setupTable() {
  static SetupTable t;
  if (!t.keys.empty()) {
    for (SKey& k : t.keys) {
      if (k.at == nullptr) {
        k.at = find(k.key); // (a feature declares its keys on first use)
      }
    }
    return t;
  }
  // (the modes' Show switches are declared when first asked: asked here, so each is a declared setting)
  for (int i = 0; i < portModeCount(); i++) {
    if (const PortModeInfo* m = portModeAt(i)) {
      (void)portModeOn(m->id);
    }
  }
  auto add = [&](const char* key) {
    const auto it = t.index.find(key);
    if (it != t.index.end()) {
      return it->second;
    }
    t.index[key] = int(t.keys.size());
    SKey k;
    k.key = key;
    t.keys.push_back(k);
    return int(t.keys.size()) - 1;
  };
  for (const char* key : kGameplay) {
    t.keys[add(key)].common = true;
  }
  auto layer = [&](const Layer& l, std::vector<std::pair<int, int>>& out, int pack) {
    for (const Part& part : l.parts) {
      for (int i = 0; i < part.count; i++) {
        const int k = add(part.values[i].key);
        t.keys[k].named = true;
        if (pack >= 0) {
          t.keys[k].packs |= 1u << pack;
        } else {
          t.keys[k].common = true;
        }
        bool seen = false; // (named twice in a layer: the later value wins)
        for (auto& kv : out) {
          if (kv.first == k) {
            kv.second = part.values[i].value;
            seen = true;
          }
        }
        if (!seen) {
          out.push_back({k, part.values[i].value});
        }
      }
    }
  };
  for (int b = 0; b < PORT_SETUP_BASES; b++) {
    layer(kBases[b], t.bases[b], -1);
  }
  for (int r = 0; r < PORT_SETUP_RULES; r++) {
    layer(kRules[r], t.rules[r], -1);
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    layer(kPacks[p], t.packs[p], p);
  }
  for (SKey& k : t.keys) {
    k.at = find(k.key);
  }
  return t;
}

// a key's value now: declared, or as settings.txt gave it; false: neither (not compared, written by key)
bool valueNow(SKey& k, int* v) {
  if (k.at != nullptr) {
    *v = *k.at;
    return true;
  }
  return portSettingsExtraRaw(k.key, v) != 0;
}

// a key is put in place by setups now: the gameplay set, a base or the rules name it, or an available pack does
bool inPlay(const SKey& k, unsigned here) {
  return k.common || (k.packs & here) != 0;
}

// the setup's value for every key (-1 where it is the default of a key not declared: left alone)
std::vector<int> target(const PortSetup& s, unsigned here) {
  SetupTable& t = setupTable();
  std::vector<int> v(t.keys.size());
  for (size_t k = 0; k < t.keys.size(); k++) {
    int def = 0;
    v[k] = t.keys[k].named ? 0 : portSettingsDefault(t.keys[k].key, &def) ? def : -1;
  }
  auto put = [&](const std::vector<std::pair<int, int>>& values) {
    for (const auto& kv : values) {
      v[kv.first] = kv.second;
    }
  };
  if (s.base == PORT_SETUP_CLASSIC_PLUS) {
    put(t.bases[PORT_SETUP_CLASSIC_PLUS]);
  }
  if (s.rules > PORT_SETUP_ORIGINAL && s.rules < PORT_SETUP_RULES) {
    put(t.rules[s.rules]);
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    if ((s.packs & here & (1u << p)) != 0) {
      put(t.packs[p]);
    }
  }
  // a pack's extras (or its unticked values) over the layers, for the keys the table holds
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    if ((here & (1u << p)) == 0) {
      continue;
    }
    const Part& x = (s.packs & (1u << p)) != 0 ? kPacks[p].extras : kPacks[p].extrasOff;
    for (int i = 0; i < x.count; i++) {
      const auto it = t.index.find(x.values[i].key);
      if (it != t.index.end()) {
        v[it->second] = x.values[i].value;
      }
    }
  }
  return v;
}

// every value of the list is in place now
bool allHold(const std::vector<std::pair<int, int>>& values) {
  SetupTable& t = setupTable();
  for (const auto& kv : values) {
    int v = 0;
    if (valueNow(t.keys[kv.first], &v) && v != kv.second) {
      return false;
    }
  }
  return true;
}

int extrasDiffer(const Part& x) {
  int n = 0;
  for (int i = 0; i < x.count; i++) {
    const int* at = find(x.values[i].key);
    n += at != nullptr && *at != x.values[i].value;
  }
  return n;
}

// the setup nearest the settings now, and how many differ from it (0: it is that setup)
int setupNow(PortSetup* out) {
  SetupTable& t = setupTable();
  const unsigned here = packsHere();
  PortSetup s{PORT_SETUP_CLASSIC, PORT_SETUP_ORIGINAL, 0};
  s.base = allHold(t.bases[PORT_SETUP_CLASSIC_PLUS]) ? PORT_SETUP_CLASSIC_PLUS : PORT_SETUP_CLASSIC;
  for (const int r : {PORT_SETUP_STORY, PORT_SETUP_REMAKE, PORT_SETUP_CHALLENGE}) {
    if (allHold(t.rules[r])) {
      s.rules = r;
      break;
    }
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    // (a pack with extras is ticked only when they hold too: Accessible's helpers are also Classic+'s)
    if ((here & (1u << p)) != 0 && allHold(t.packs[p]) && (kPacks[p].extras.count == 0 || extrasDiffer(kPacks[p].extras) == 0)) {
      s.packs |= 1u << p;
    }
  }
  const std::vector<int> want = target(s, here);
  int n = 0;
  for (size_t k = 0; k < t.keys.size(); k++) {
    int v = 0;
    if (want[k] >= 0 && inPlay(t.keys[k], here) && valueNow(t.keys[k], &v) && v != want[k]) {
      n++;
    }
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    n += extrasDiffer((s.packs & (1u << p)) != 0 ? kPacks[p].extras : kPacks[p].extrasOff);
  }
  if (out != nullptr) {
    *out = s;
  }
  return n;
}

const char* setupWhyNot() {
  return portConsoleAccurate() != 0 ? kLocked : nullptr;
}

void putExtras(const Part& x) {
  for (int i = 0; i < x.count; i++) {
    if (int* at = find(x.values[i].key)) {
      *at = x.values[i].value;
    } else {
      portSettingsSetKey(x.values[i].key, std::to_string(x.values[i].value).c_str());
    }
  }
}

void setupApply(const PortSetup& s) {
  SetupTable& t = setupTable();
  const unsigned here = packsHere();
  const std::vector<int> want = target(s, here);
  int changed = 0;
  std::string which; // (the log: the first few changed, key=value)
  for (size_t k = 0; k < t.keys.size(); k++) {
    SKey& key = t.keys[k];
    int v = 0;
    if (want[k] < 0 || !inPlay(key, here) || (valueNow(key, &v) && v == want[k])) {
      continue;
    }
    if (key.at != nullptr) {
      *key.at = want[k];
    } else {
      portSettingsSetKey(key.key, std::to_string(want[k]).c_str());
    }
    if (++changed <= 8) {
      which += std::string(" ") + key.key + "=" + std::to_string(want[k]);
    }
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    if ((here & (1u << p)) != 0) {
      putExtras((s.packs & (1u << p)) != 0 ? kPacks[p].extras : kPacks[p].extrasOff);
    }
  }
  char summary[160];
  portSetupSummary(&s, summary, sizeof(summary), 0);
  std::printf("[setup] put in place: %s (packs %03x, %d settings changed)\n", summary, s.packs & here, changed);
  std::printf("[setup] changed:%s%s\n", which.c_str(), changed > 8 ? " ..." : "");
  std::fflush(stdout);
  portSettingsApply();
  portSettingsSave();
}

// A pick on a setup page (0.7.0: every pick applies at once): from the page's setup before it to the one after, only
// the settings the two setups differ on, so the rest (a setting changed on its own: Custom) stays as it is. A quick
// pick puts its whole setup in place (setupApply).
void setupPick(const PortSetup& from, const PortSetup& to) {
  SetupTable& t = setupTable();
  const unsigned here = packsHere();
  const std::vector<int> was = target(from, here), want = target(to, here);
  int changed = 0;
  std::string which;
  for (size_t k = 0; k < t.keys.size(); k++) {
    SKey& key = t.keys[k];
    int v = 0;
    if (want[k] < 0 || want[k] == was[k] || !inPlay(key, here) || (valueNow(key, &v) && v == want[k])) {
      continue;
    }
    if (key.at != nullptr) {
      *key.at = want[k];
    } else {
      portSettingsSetKey(key.key, std::to_string(want[k]).c_str());
    }
    if (++changed <= 8) {
      which += std::string(" ") + key.key + "=" + std::to_string(want[k]);
    }
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    const unsigned bit = 1u << p;
    if ((here & bit) != 0 && (from.packs & bit) != (to.packs & bit)) {
      putExtras((to.packs & bit) != 0 ? kPacks[p].extras : kPacks[p].extrasOff);
    }
  }
  char summary[160];
  portSetupSummary(&to, summary, sizeof(summary), 0);
  std::printf("[setup] put in place: %s (packs %03x, %d settings changed)\n", summary, to.packs & here, changed);
  std::printf("[setup] changed:%s%s\n", which.c_str(), changed > 8 ? " ..." : "");
  std::fflush(stdout);
  portSettingsApply();
  portSettingsSave();
}

// Undo on the setup pages: every setting a page can touch as it was when the page opened (one copy per page:
// PORT_SETUP_PAGE_...), put back by Undo
struct Kept {
  std::string key;
  int* at;  // declared then (else read and written by key)
  bool had; // a value then (else at its default, not set by key)
  int value;
};
std::vector<Kept> sKept[PORT_SETUP_PAGES];
bool sKeptSet[PORT_SETUP_PAGES];

// a kept setting's value now: false when it has none (at its default, not set by key)
bool keptNow(Kept& k, int* v) {
  if (k.at == nullptr) {
    k.at = find(k.key.c_str()); // (declared since)
  }
  if (k.at != nullptr) {
    *v = *k.at;
    return true;
  }
  return portSettingsExtraRaw(k.key.c_str(), v) != 0;
}

void setupMark(int page) {
  SetupTable& t = setupTable();
  std::vector<Kept>& out = sKept[page];
  out.clear();
  std::set<std::string> seen;
  auto keep = [&](const char* key) {
    if (!seen.insert(key).second) {
      return;
    }
    Kept k{key, find(key), false, 0};
    k.had = keptNow(k, &k.value);
    out.push_back(k);
  };
  for (const SKey& k : t.keys) {
    keep(k.key);
  }
  for (const Layer& l : kPacks) {
    for (const Part* x : {&l.extras, &l.extrasOff}) {
      for (int i = 0; i < x->count; i++) {
        keep(x->values[i].key);
      }
    }
  }
  sKeptSet[page] = true;
  std::printf("[setup] kept for Undo: %d settings (page %d)\n", int(out.size()), page);
  std::fflush(stdout);
}

int setupChanged(int page) {
  if (!sKeptSet[page]) {
    return 0;
  }
  int n = 0;
  for (Kept& k : sKept[page]) {
    int v = 0;
    const bool has = keptNow(k, &v);
    n += has != k.had || (has && v != k.value);
  }
  return n;
}

void setupUndo(int page) {
  if (!sKeptSet[page]) {
    return;
  }
  int n = 0;
  for (Kept& k : sKept[page]) {
    int v = 0;
    const bool has = keptNow(k, &v);
    if (has == k.had && (!has || v == k.value)) {
      continue;
    }
    if (!k.had) {
      portSettingsExtraToDefault(k.key.c_str());
    } else if (k.at != nullptr) {
      *k.at = k.value;
    } else {
      portSettingsSetKey(k.key.c_str(), std::to_string(k.value).c_str());
    }
    n++;
  }
  portSettingsApply();
  portSettingsSave();
  PortSetup now{};
  const int differ = setupNow(&now);
  char summary[160];
  portSetupSummary(&now, summary, sizeof(summary), 0);
  std::printf("[setup] undo: %d settings put back (page %d): now %s%s\n", n, page, differ > 0 ? "Custom, nearest " : "",
              summary);
  std::fflush(stdout);
}

// a setting a setup puts in place applies from the next start, and was changed this run (restart.h)
bool setupRestartWanted() {
  for (const SKey& k : setupTable().keys) {
    if (k.at != nullptr && portRestartPendingFor(k.at) != 0) {
      return true;
    }
  }
  return false;
}

bool sameSetup(const PortSetup& a, const PortSetup& b) {
  const unsigned here = packsHere();
  return a.base == b.base && a.rules == b.rules && (a.packs & here) == (b.packs & here);
}

// --- What the pages say about the settings now: a layer that is partly on, and the settings away from the setup

// of a layer's values the setup now doesn't already give (*total), how many hold now
int layerOn(const std::vector<std::pair<int, int>>& values, const PortSetup& now, int* total) {
  SetupTable& t = setupTable();
  const std::vector<int> want = target(now, packsHere());
  int on = 0, n = 0;
  for (const auto& kv : values) {
    int v = 0;
    if (want[kv.first] == kv.second || !valueNow(t.keys[kv.first], &v)) {
      continue;
    }
    n++;
    on += v == kv.second;
  }
  *total = n;
  return on;
}

// a layer (kind 0 base, 1 rules, 2 pack) the setup now leaves out but some of whose settings are on: how many of
// *total; 0 when it is in the setup, off or all on
int partly(int kind, int index, int* total) {
  *total = 0;
  PortSetup now{};
  (void)setupNow(&now);
  SetupTable& t = setupTable();
  const std::vector<std::pair<int, int>>* values = nullptr;
  if (kind == 0 && index == PORT_SETUP_CLASSIC_PLUS && now.base != index) {
    values = &t.bases[index];
  } else if (kind == 1 && index > PORT_SETUP_ORIGINAL && index < PORT_SETUP_RULES && now.rules != index) {
    values = &t.rules[index];
  } else if (kind == 2 && index >= 0 && index < PORT_SETUP_PACKS && packHere(index) && (now.packs & (1u << index)) == 0) {
    values = &t.packs[index];
  }
  if (values == nullptr) {
    return 0;
  }
  const int on = layerOn(*values, now, total);
  return on > 0 && on < *total ? on : 0;
}

// the settings away from the setup now (setupNow's count): key, value now, the setup's
struct Away {
  const char* key;
  int now, want;
};
std::vector<Away> away() {
  SetupTable& t = setupTable();
  const unsigned here = packsHere();
  PortSetup s{};
  (void)setupNow(&s);
  const std::vector<int> want = target(s, here);
  std::vector<Away> out;
  for (size_t k = 0; k < t.keys.size(); k++) {
    int v = 0;
    if (want[k] >= 0 && inPlay(t.keys[k], here) && valueNow(t.keys[k], &v) && v != want[k]) {
      out.push_back({t.keys[k].key, v, want[k]});
    }
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    const Part& x = (s.packs & (1u << p)) != 0 ? kPacks[p].extras : kPacks[p].extrasOff;
    for (int i = 0; i < x.count; i++) {
      const int* at = find(x.values[i].key);
      if (at != nullptr && *at != x.values[i].value) {
        out.push_back({x.values[i].key, *at, x.values[i].value});
      }
    }
  }
  return out;
}

// a setting's name as its row says it, and a value as the row shows it (English); a key no row shows by itself is
// named from its key (pm64_ = Paper Mario 64, spm_ = Super Paper Mario, mode_on_ = the mode)
std::string awayName(const char* key, int value, std::string* valueText) {
  const int* at = find(key);
  std::vector<PortSettingsControl> controls(1024);
  const int n = at != nullptr ? portSettingsControls(controls.data(), int(controls.size())) : 0;
  for (int c = 0; c < n; c++) {
    const PortSettingsControl& ctl = controls[c];
    if (ctl.value != at || ctl.label == nullptr) {
      continue;
    }
    if (ctl.kind == 1 && ctl.choices != nullptr && value >= 0 && value < ctl.count) {
      *valueText = ctl.choices[value];
    } else if (ctl.kind == 0) {
      *valueText = value != 0 ? "On" : "Off";
    } else {
      *valueText = std::to_string(value);
    }
    std::string label = ctl.label;
    const size_t hash = label.find("##");
    return hash == std::string::npos ? label : label.substr(0, hash);
  }
  static const std::pair<const char*, const char*> kPrefix[] = {
      {"pm64_", "Paper Mario 64 "}, {"spm_", "Super Paper Mario "}, {"ss_", "Sticker Star "},
      {"mode_on_", "Mode: "},       {"lab_", ""},                   {"pg_", ""},
      {"rs_", ""},
  };
  std::string name = key;
  for (const auto& pre : kPrefix) {
    if (name.compare(0, std::strlen(pre.first), pre.first) == 0) {
      name = pre.second + name.substr(std::strlen(pre.first));
      break;
    }
  }
  std::replace(name.begin(), name.end(), '_', ' ');
  if (!name.empty() && name[0] >= 'a' && name[0] <= 'z') {
    name[0] = char(name[0] - 'a' + 'A');
  }
  *valueText = value == 0 ? "Off" : value == 1 ? "On" : std::to_string(value);
  return name;
}

// --- The settings page's Presets (Settings' first tab, 0.7.0): the setup in place (or Custom), then the three steps to
// change it (each in place at once), the quick picks and Undo, in the launcher's Settings and on the full page alike.

bool sSetupAsked = false;    // the launcher's page asked for (portSetupPageRequest)
PortSetup sEditing{};        // the settings page's choices, not yet in place
bool sEditingSet = false;
unsigned sTouched = 0; // the packs ticked or unticked on the page since it read the settings (a partly-on pack's box
                       // shows the mixed mark until then)

// the setup in place; or Now: Custom, how many settings differ from the nearest setup, and which (each with its value
// now and the setup's)
void setupLine(const PortSetup& now, int differ) {
  char summary[200];
  portSetupSummary(&now, summary, sizeof(summary), 1);
  if (differ == 0) {
    ImGui::Text(portTr("Now: %s"), summary);
    return;
  }
  char custom[200];
  portSetupCustomSummary(custom, sizeof(custom), 1);
  ImGui::Text(portTr("Custom: %s"), custom);
  char line[300];
  if (differ == 1) {
    std::snprintf(line, sizeof(line), portTr("Your settings differ from %s in 1 place."), summary);
  } else {
    std::snprintf(line, sizeof(line), portTr("Your settings differ from %s in %d places."), summary, differ);
  }
  muted(line);
  const std::vector<Away> list = away();
  // (a few: open from the start, so the page says at once which they are)
  if (ImGui::TreeNodeEx(portTrLabel("Which ones##setup_away"), list.size() <= 3 ? ImGuiTreeNodeFlags_DefaultOpen : 0)) {
    for (const Away& a : list) {
      std::string nowText, wantText;
      const std::string name = awayName(a.key, a.now, &nowText);
      (void)awayName(a.key, a.want, &wantText);
      ImGui::BulletText(portTr("%s: %s (this setup: %s)"), portTr(name.c_str()), portTr(nowText.c_str()),
                        portTr(wantText.c_str()));
    }
    ImGui::TreePop();
  }
}

// a partly-on layer's help line, under its choice
void partlyLine(int kind, int index, const char* name, bool planned) {
  int total = 0;
  const int on = partly(kind, index, &total);
  if (on == 0) {
    return;
  }
  char line[200];
  if (kind == 2) {
    std::snprintf(line, sizeof(line), portTr("Some of this pack is on: %d of %d."), on, total);
  } else {
    std::snprintf(line, sizeof(line), portTr("%s is partly on: %d of %d."), portTr(name), on, total);
  }
  std::string text = line;
  if (!planned) {
    text += std::string(" ") + portTr(kind == 2 ? "Tick it to turn all of it on." : "Pick it to turn all of it on.");
  }
  ImGui::Indent();
  muted(text.c_str());
  ImGui::Unindent();
}

int sSectionFrame = -10; // the frame the section was last drawn (a gap: the page opened again, its Undo kept anew)

// a pick: in place at once (only what differs between the page's setup and the new one), the page's setup the new one
void pickNow(PortSetup& e, const PortSetup& to, bool quick) {
  if (quick) {
    setupApply(to);
  } else {
    setupPick(e, to);
  }
  e = to;
}

void section(int) {
  PortSetup now{};
  const int differ = setupNow(&now);
  setupLine(now, differ);
  if (const char* why = setupWhyNot()) {
    muted(portTr(why));
    return;
  }
  const int frame = ImGui::GetFrameCount();
  if (!sEditingSet || frame > sSectionFrame + 1) {
    sEditing = now;
    sEditingSet = true;
    sTouched = 0;
    setupMark(PORT_SETUP_PAGE_SETTINGS);
  }
  sSectionFrame = frame;
  PortSetup& e = sEditing;
  muted(portTr("Each choice applies at once. Undo puts back what you had when you opened this page."));
  ImGui::TextDisabled("%s", portTr("Quick picks"));
  for (int q = 0; q < PORT_SETUP_QUICK; q++) {
    if (q > 0) {
      portui::sameLineOrButton(portTr(kQuickNames[q]));
    }
    ImGui::PushID(q);
    if (ImGui::Button(portTr(kQuickNames[q]))) {
      pickNow(e, portSetupQuick(q), true);
      sTouched = 0;
    }
    ImGui::PopID();
  }
  ImGui::TextDisabled("%s (%s)", portTr("1. Base"), portTr("pick one"));
  for (int b = 0; b < PORT_SETUP_BASES; b++) {
    ImGui::PushID(100 + b);
    if (ImGui::RadioButton(portTr(kBases[b].name), e.base == b) && e.base != b) {
      PortSetup to = e;
      to.base = b;
      pickNow(e, to, false);
    }
    ImGui::SetItemTooltip("%s", portTr(kBases[b].line));
    ImGui::PopID();
    if (b + 1 < PORT_SETUP_BASES) {
      ImGui::SameLine();
    }
  }
  partlyLine(0, PORT_SETUP_CLASSIC_PLUS, kBases[PORT_SETUP_CLASSIC_PLUS].name, e.base == PORT_SETUP_CLASSIC_PLUS);
  ImGui::TextDisabled("%s (%s)", portTr("2. Rules"), portTr("pick one"));
  for (int r = 0; r < PORT_SETUP_RULES; r++) {
    ImGui::PushID(200 + r);
    if (r > 0) {
      portui::sameLineOrButton(portTr(kRules[r].name));
    }
    if (ImGui::RadioButton(portTr(kRules[r].name), e.rules == r) && e.rules != r) {
      PortSetup to = e;
      to.rules = r;
      pickNow(e, to, false);
    }
    ImGui::SetItemTooltip("%s", portTr(kRules[r].line));
    ImGui::PopID();
  }
  for (int r = PORT_SETUP_REMAKE; r < PORT_SETUP_RULES; r++) {
    partlyLine(1, r, kRules[r].name, e.rules == r);
  }
  ImGui::TextDisabled("%s (%s)", portTr("3. Packs"), portTr("tick any"));
  {
    const unsigned all = portSetupTickAll();
    bool every = all != 0 && (e.packs & all) == all;
    if (ImGui::Checkbox(portTrLabel("Tick all (Paper Cut)##setup_all"), &every)) {
      PortSetup to = e;
      to.packs = every ? (e.packs | all) : (e.packs & ~all);
      pickNow(e, to, false);
    }
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    ImGui::PushID(300 + p);
    const bool can = packHere(p);
    bool on = can && (e.packs & (1u << p)) != 0;
    int total = 0;
    // (partly on and not ticked or unticked here yet: the mixed mark, a filled square)
    const bool mixed = can && !on && (sTouched & (1u << p)) == 0 && partly(2, p, &total) > 0;
    ImGui::BeginDisabled(!can);
    ImGui::PushItemFlag(ImGuiItemFlags_MixedValue, mixed);
    if (ImGui::Checkbox(portTr(kPacks[p].name), &on)) {
      PortSetup to = e;
      to.packs = on ? (e.packs | (1u << p)) : (e.packs & ~(1u << p));
      pickNow(e, to, false);
      sTouched |= 1u << p;
    }
    ImGui::PopItemFlag();
    ImGui::EndDisabled();
    ImGui::SetItemTooltip("%s", portTr(can ? kPacks[p].line : kNeedLink));
    ImGui::PopID();
    if (can) {
      partlyLine(2, p, kPacks[p].name, on);
    }
  }
  muted(portTr(portSetupTabsLine(&e)));
  if (setupRestartWanted()) {
    portRestartButton(); // (a setting that applies from the next start: as on its own row)
  }
  const bool changed = setupChanged(PORT_SETUP_PAGE_SETTINGS) > 0;
  ImGui::BeginDisabled(!changed);
  if (ImGui::Button(portTrLabel("Undo##setup_undo")) || (changed && portui::testPress("setup_undo"))) {
    setupUndo(PORT_SETUP_PAGE_SETTINGS);
    (void)setupNow(&e);
    sTouched = 0;
  }
  ImGui::EndDisabled();
  muted(portTr(changed ? "Puts back the settings you had when you opened this page."
                       : "Nothing to undo yet."));
  muted(portTr("Controls, looks, sound and video stay as they are. Change anything after: it shows as Custom."));
}

// --- The Start menu's Presets: one row, the setup in place (or Custom); A opens the setup page
// (port/src/aurora/pause_presets_aurora.c)

constexpr const char kPresetNote[] = "A base, rules and packs: one choice sets every setting that changes play and "
                                     "every extra. {A}: change the setup.";

int presetRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  PortSetup now{};
  const int differ = setupNow(&now);
  out[0] = portPauseRow("Presets", kPresetNote, nullptr, 0);
  if (differ == 0) {
    portSetupSummary(&now, out[0].value, sizeof(out[0].value), 2); // (as it is: made in the game's language)
  } else {
    // Custom, and what it is near: "Custom: Classic+, Original, Paper Mario 64 (partly)"
    char custom[160];
    portSetupCustomSummary(custom, sizeof(custom), 2);
    std::snprintf(out[0].value, sizeof(out[0].value), portTrGame("Custom: %s"), custom);
  }
  return 1;
}

const char* presetAct(int, int dir) {
  if (dir == 0) {
    portPresetsPageOpen();
  }
  return nullptr;
}

const PortPauseForm kPresetForm = {kTab, "Presets", presetRows, presetAct};

// --- A page's one switch: every key of a list at its value (on), or every one back to its default
// (off). On while all hold, off while none does, else how many do.

struct Switch {
  const Value* values;
  int count;
};

// how many of the switch's keys are at its value, of how many this build has
int switchOn(const Switch& s, int* total) {
  int on = 0;
  *total = 0;
  for (int i = 0; i < s.count; i++) {
    if (const int* at = find(s.values[i].key)) {
      (*total)++;
      on += *at == s.values[i].value;
    }
  }
  return on;
}

void setSwitch(const Switch& s, bool on) {
  for (int i = 0; i < s.count; i++) {
    if (int* at = find(s.values[i].key)) {
      *at = on ? s.values[i].value : defaultOf(s.values[i].key);
    }
  }
  portSettingsApply();
  portSettingsSave();
}

// --- The Remake page's: Play it like the Switch remake

constexpr const char* kRemakeTab = "Remake";
constexpr const char* kRemakeLabel = "Play it like the remake";
constexpr const char kRemakeNote[] =
    "Every change the remake made that Paper Cut has, on or off together: the remake's field moves, "
    "battle rules, maps, items and comforts. Custom on Remake rules picks them by category.";
const Switch kRemakeSwitch = {kRemake, int(sizeof(kRemake) / sizeof(kRemake[0]))};

void remakeSection(int) {
  int total = 0;
  const int on = switchOn(kRemakeSwitch, &total);
  bool all = total > 0 && on == total;
  ImGui::BeginDisabled(portConsoleAccurate() != 0);
  if (ImGui::Checkbox(portTrLabel("On##remake_switch"), &all)) {
    setSwitch(kRemakeSwitch, all);
  }
  ImGui::EndDisabled();
  ImGui::SameLine();
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::Text(portTr("%d of the remake's %d changes are on."), on, total);
  ImGui::TextWrapped("%s", portTr(portConsoleAccurate() != 0 ? kLocked : kRemakeNote)); // (greyed: why)
  ImGui::PopStyleColor();
}

// one switch's row in the Start menu: On, Off, or how many of how many
void switchRow(PortPauseRow* out, const Switch& s, const char* label, const char* note, unsigned flags) {
  int total = 0;
  const int on = switchOn(s, &total);
  *out = portPauseRow(label, note, on == total ? "On" : on == 0 ? "Off" : nullptr, 0, flags);
  if (on != total && on != 0) {
    std::snprintf(out->value, sizeof(out->value), "%d/%d", on, total); // (some: how many)
  }
}

int remakeRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  switchRow(out, kRemakeSwitch, kRemakeLabel, kRemakeNote, portConsoleAccurate() != 0 ? PORT_PAUSE_ROW_DIM : 0);
  return 1;
}

const char* remakeAct(int, int) {
  int total = 0;
  if (portConsoleAccurate() != 0) {
    return kLocked;
  }
  setSwitch(kRemakeSwitch, switchOn(kRemakeSwitch, &total) != total); // (A, left or right: all on, or all off once all are)
  {
    const int on = switchOn(kRemakeSwitch, &total);
    std::printf("[presets] play it like the remake: %d of %d on\n", on, total); // (tests: the row's proof)
    std::fflush(stdout);
  }
  return nullptr;
}

const PortPauseForm kRemakeForm = {kRemakeTab, kRemakeLabel, remakeRows, remakeAct};

// --- The Paper Mario 64 page's: Everything Paper Mario 64 (shown with a ROM linked). How its partners
// join and the boss list are their own settings, left as they are.

constexpr const char* kPm64Label = "Everything Paper Mario 64";
constexpr const char kPm64Note[] =
    "With your Paper Mario ROM linked, on or off together: its partners, its enemies in the story, its bosses "
    "with their music, Rowf's badges, Tayce T.'s recipes, its sounds and the Star Spirits. Off puts each back to "
    "its default. Each one is also below, to change on its own.";
const Value kPm64Switch[] = {
    {"pm64_partners", 1}, {"pm64_story_enemies", 1}, {"pm64_bosses", 1},     {"pm64_boss_music", 1},
    {"pm64_badges", 1},   {"pm64_recipes", 1},       {"pm64_sfx", 1},        {"pm64_sfx_general", 1},
    {"pm64_star_spirits", 1},
};
const Switch kPm64SwitchList = {kPm64Switch, int(sizeof(kPm64Switch) / sizeof(kPm64Switch[0]))};

bool sPm64Ask = false; // a ROM just linked: "Turn on all Paper Mario 64 content?" until answered

// the answer; why a Yes changed nothing (English), or NULL. (The question waits while console-accurate mode
// is on: portPresetPm64AskPending, pm64Rows; this is for one turned on with the question up.)
const char* pm64Answer(bool yes) {
  sPm64Ask = false;
  std::printf("[presets] all Paper Mario 64 content? %s\n", yes ? "yes" : "no");
  std::fflush(stdout);
  if (yes && portConsoleAccurate() != 0) {
    return kLocked;
  }
  if (yes) {
    setSwitch(kPm64SwitchList, true);
  }
  return nullptr;
}

void pm64Section(int) {
  if (sPm64Ask && portPm64Linked() != PM64_NONE && portConsoleAccurate() == 0) {
    ImGui::TextWrapped("%s", portTr(kPresetPm64Ask));
    muted(portTr(kPresetPm64AskNote));
    static int sFocus = 0;
    if (ImGui::Button(portTrLabel("Yes##pm64_ask_yes"))) {
      pm64Answer(true); // (asked only while console-accurate mode is off: the switch's note says why if on)
    }
    if (sFocus++ == 0) {
      ImGui::SetItemDefaultFocus(); // (Yes highlighted)
    }
    portui::sameLineOrButton(portTrLabel("No##pm64_ask_no"));
    if (ImGui::Button(portTrLabel("No##pm64_ask_no"))) {
      pm64Answer(false);
    }
    ImGui::Separator();
  }
  if (portPm64Linked() == PM64_NONE) {
    muted(portTr("Link your Paper Mario ROM first (Link Paper Mario 64, above): then one switch turns all of "
                 "its content on."));
    return;
  }
  int total = 0;
  const int on = switchOn(kPm64SwitchList, &total);
  bool all = total > 0 && on == total;
  ImGui::BeginDisabled(portConsoleAccurate() != 0);
  if (ImGui::Checkbox(portTrLabel("On##pm64_switch"), &all)) {
    setSwitch(kPm64SwitchList, all);
  }
  ImGui::EndDisabled();
  ImGui::SameLine();
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::Text(portTr("%d of these %d are on."), on, total);
  ImGui::TextWrapped("%s", portTr(portConsoleAccurate() != 0 ? kLocked : kPm64Note)); // (greyed: why)
  ImGui::PopStyleColor();
}

constexpr int kAskYes = 1, kAskNo = 2;

int pm64Rows(PortPauseRow* out, int max) {
  if (max < 3) {
    return 0;
  }
  const bool linked = portPm64Linked() != PM64_NONE;
  int n = 0;
  if (sPm64Ask && linked && portConsoleAccurate() == 0) { // (Yes first: the row the cursor comes to)
    out[n++] = portPauseRow(kPresetPm64Ask, kPresetPm64AskNote, "Yes", kAskYes);
    out[n++] = portPauseRow("No, leave them as they are", kPresetPm64AskNote, nullptr, kAskNo);
  }
  switchRow(&out[n++], kPm64SwitchList, kPm64Label, linked ? kPm64Note : kNeedRom,
            !linked || portConsoleAccurate() != 0 ? PORT_PAUSE_ROW_DIM : 0);
  return n;
}

const char* pm64Act(int id, int dir) {
  if ((id == kAskYes || id == kAskNo) && dir == 0) {
    return pm64Answer(id == kAskYes);
  }
  if (id != 0) {
    return nullptr;
  }
  int total = 0;
  if (portConsoleAccurate() != 0) {
    return kLocked;
  }
  if (portPm64Linked() == PM64_NONE) {
    return kNeedRom;
  }
  setSwitch(kPm64SwitchList, switchOn(kPm64SwitchList, &total) != total);
  return nullptr;
}

const PortPauseForm kPm64Form = {kTab, kPm64Label, pm64Rows, pm64Act};

// --- The Restorations page's: Restore everything (its settings: restorations.cpp's and three of
// postgame_extra.cpp's). Not on the Japanese release, which is that way already.

constexpr const char* kRestoreLabel = "Restore everything";
constexpr const char kRestoreNote[] =
    "Not a reset: the Japanese release's content, on or off together: the chalk outline, the "
    "Parlor Boo's bunny ears, the screen flashes (warning: rapid flashing light), the 1000 X-Nauts, the bad "
    "ending, Hooktail's frogs and the Trial Stew. Each one is also below, to change on its own.";
const Value kRestoreAll[] = {
    {"rs_chalk_outline", 1}, {"rs_bunny_boo", 1},         {"rs_xnaut_crowd", 1}, {"rs_jp_flashes", 1},
    {"pg_jp_bad_ending", 1}, {"pg_jp_hooktail_frogs", 1}, {"pg_jp_recipes", 1}, // (last: the one that changes play)
};
constexpr int kRestoreCount = int(sizeof(kRestoreAll) / sizeof(kRestoreAll[0]));

bool restoreHere() {
  return std::strcmp(PORT_GAME_ID, "G8MJ01") != 0;
}

// console-accurate mode keeps the Trial Stew (it changes play) as on the console: the switch is the others then
Switch restoreSwitch() {
  return {kRestoreAll, portConsoleAccurate() != 0 ? kRestoreCount - 1 : kRestoreCount};
}

void restoreSection(int) {
  if (!restoreHere()) {
    muted(portTr("The Japanese release is already this way: these are for the US and European ones."));
    return;
  }
  const Switch s = restoreSwitch();
  int total = 0;
  const int on = switchOn(s, &total);
  bool all = total > 0 && on == total;
  if (ImGui::Checkbox(portTrLabel("On##restore_switch"), &all)) {
    setSwitch(s, all);
  }
  ImGui::SameLine();
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::Text(portTr("%d of these %d are on."), on, total);
  ImGui::TextWrapped("%s", portTr(kRestoreNote));
  ImGui::PopStyleColor();
}

int restoreRows(PortPauseRow* out, int max) {
  if (max < 1 || !restoreHere()) {
    return 0;
  }
  switchRow(out, restoreSwitch(), kRestoreLabel, kRestoreNote, 0);
  return 1;
}

const char* restoreAct(int, int) {
  int total = 0;
  const Switch s = restoreSwitch();
  if (restoreHere()) {
    setSwitch(s, switchOn(s, &total) != total); // (A, left or right: all on, or all off once all are)
    const int on = switchOn(s, &total);
    std::printf("[presets] restore everything: %d of %d on\n", on, total);
    std::fflush(stdout);
  }
  return nullptr;
}

const PortPauseForm kRestoreForm = {kTab, kRestoreLabel, restoreRows, restoreAct};

// --- Settings from 0.4.1 and older
//
// Every key those releases wrote is still read as it was (none was renamed; Bag size and Skip scenes
// kept their old values' meanings and only gained new ones), so their choices all carry over. The presets
// came in 0.5.0 and name settings those releases didn't have, which would make an old setup show as Custom.
// The rule: the first start of 0.5.0 on a settings.txt from an older release (one found at start, not looked
// at before, and none of the settings below away from its default, which only 0.5.0 writes) compares it
// with each preset on the settings an older release had. When one matches there (the one naming the most
// of them, when several do), that preset's 0.5.0 version is put in place: only these new settings change.
// No match: everything as it was (Custom). Console-accurate mode on: nothing changes.
//
// Defaults changed in 0.5.0 (Skip any scene, Second player and, on a computer, Anisotropic filtering on)
// need no step here: 0.4.0 and 0.4.1 write a feature's setting only when it differs from its default, so
// one the player never changed isn't in their file and reads as the new default; one they changed keeps
// its value. (One set back to the old default by hand isn't in the file either, so it can't be told from
// untouched: it takes the new default too.) 0.1.0 to 0.3.0 wrote every setting, so there a value can't be
// told from untouched at all: their files keep what they hold.
const char* const kNewSince041[] = {
    "audience_players", "auto_win_weak", "balanced_badges", "battle_fp_preview", "battle_immune_cross",
    "battle_sp_grey", "bowser_retry", "coin_cap", "coin_hints", "full_bag_use", "jukebox_unlock", "less_flashing",
    "less_shake", "levelup_heal_party", "list_lr_scroll", "mail_no_stop", "no_audience_throws", "no_stage_hazards",
    "pace_trims", "partner_hint", "pg_boo_quiz", "pg_buy_tokens", "pg_crane_prizes", "pg_jp_recipes",
    "pg_newsletter", "pg_pit_whacka", "pg_second_tattles", "pm64_badges", "pm64_boss_music", "pm64_boss_scale",
    "pm64_bosses", "pm64_enemies", "pm64_field", "pm64_join", "pm64_met_all", "pm64_partners", "pm64_recipes", "pm64_sfx", "pm64_sfx_general",
    "pm64_star_spirits", "pm64_story_enemies", "remake_ambushes", "remake_blocks", "remake_chapter_shortcuts",
    "remake_express_skip", "remake_field_hammer", "remake_guard_stance", "remake_keelhaul", "remake_koops_aim",
    "remake_merchants", "remake_notice_range", "remake_pipe_a", "remake_plane_steady", "remake_projectile_hurt",
    "remake_shortcut_pipes", "remake_steeple_stairs", "remake_twilight", "remake_warp_pipes",
    "remake_yoshi", "rogueport_start", "rules_audience_pause", "rules_bandit_returns", "rules_bomb_no_sp",
    "rules_boss_coins", "rules_buzzy_blast", "rules_chomp_still", "rules_deep_sleep", "rules_doopliss",
    "rules_doopliss_shed", "rules_flee_coins", "rules_flower_fuzzy", "rules_glitz_conditions",
    "rules_hazard_pierce", "rules_lottery", "rules_mystery_box", "rules_pit_shop", "rules_power_lift",
    "rules_retattle", "rules_sleepy_sheep", "rules_sp_fill_wait", "rules_spider_strike", "rules_sweet_treat",
    "rules_swoopula_swoop", "rules_tremor_stagehand", "rules_trouble_coins", "save_file_details", "shop_plus",
    "skip_any_scene", "skip_interludes", "spring_jump_cue", "start_in_rogueport", "talk_prompts", "team_bonus",
    "text_hold_skip",
};

// a setting as the settings file had it, before the load's upgrade steps changed it (portSettingsCarriedFrom: 0.7.0's
// carry-over writes Idle players in the crowd's Off, 2, and the old values of the defaults it changed, into an older
// file that never set them): what the migrations below judge, so a value no player chose doesn't read as Custom
int onDisk(const char* key, const int* at) {
  int before = 0;
  switch (portSettingsCarriedFrom(key, &before)) {
  case 1:
    return before;
  case 2:
    return defaultOf(key);
  default:
    return *at;
  }
}

// a preset put in place by a migration, keeping what the load's upgrade steps set: a key they changed that the preset
// leaves as the file had it gets their value back (Story from Enhanced keeps the crowd Off, not 0.7.0's 0, Online)
void applyMigrating(int p) {
  struct Kept {
    int* at;
    int value, disk;
  };
  std::vector<Kept> kept;
  auto keep = [&kept](const char* key, int* at) {
    int before = 0;
    if (at != nullptr && portSettingsCarriedFrom(key, &before) != 0) {
      kept.push_back({at, *at, onDisk(key, at)});
    }
  };
  for (const Entry& e : table().keys) {
    keep(e.key, e.at);
  }
  const Part& x = kPresets[p].extras;
  for (int i = 0; i < x.count; i++) {
    keep(x.values[i].key, find(x.values[i].key));
  }
  apply(p);
  int n = 0;
  for (const Kept& k : kept) {
    if (*k.at == k.disk && *k.at != k.value) {
      *k.at = k.value;
      n++;
    }
  }
  if (n > 0) {
    std::printf("[presets] %d kept as the upgrade's steps set them\n", n);
    std::fflush(stdout);
    portSettingsSave();
  }
}

bool newSince041(const char* key) {
  for (const char* k : kNewSince041) {
    if (std::strcmp(k, key) == 0) {
      return true;
    }
  }
  return false;
}

void migrate041() {
  int* mark = portSettingsFind("preset_migrated");
  if (mark == nullptr || *mark != 0) {
    return;
  }
  *mark = 1; // (written with the next save: a new install's first is one too)
  if (!portSettingsFileFound()) {
    return;
  }
  Table& t = table();
  // (first: while it's on, the settings that change play read as the console's, not as the file has them)
  if (portConsoleAccurate() != 0) {
    std::printf("[presets] Console-accurate mode on: the settings left as they are\n");
    portSettingsSave();
    return;
  }
  for (const char* key : kNewSince041) {
    const int* at = find(key);
    if (at != nullptr && onDisk(key, at) != defaultOf(key)) {
      std::printf("[presets] settings from 0.5.0 (%s set): left as they are\n", key);
      portSettingsSave();
      return;
    }
  }
  int best = -1, bestNamed = -1;
  for (int p = 0; p < kCount; p++) {
    bool same = true;
    int named = 0;
    for (size_t k = 0; k < t.keys.size() && same; k++) {
      const Entry& e = t.keys[k];
      if (e.at == nullptr || newSince041(e.key)) {
        continue;
      }
      same = onDisk(e.key, e.at) == t.wanted[p][k];
      named += t.wanted[p][k] != e.def;
    }
    const Part& x = kPresets[p].extras;
    for (int i = 0; i < x.count && same; i++) {
      const int* at = find(x.values[i].key);
      if (at != nullptr && !newSince041(x.values[i].key)) {
        same = onDisk(x.values[i].key, at) == x.values[i].value;
        named++;
      }
    }
    if (same && named > bestNamed) {
      best = p;
      bestNamed = named;
    }
  }
  if (best > 0) {
    std::printf("[presets] settings from an older release matched %s: its 0.5.0 version put in place\n",
                kPresets[best].name);
    applyMigrating(best);
  } else {
    std::printf("[presets] settings from an older release: %s, left as they are\n",
                best == 0 ? "Vanilla" : "Custom");
  }
  std::fflush(stdout);
  portSettingsSave();
}

// Enhanced (0.5.0 to 0.6.0's previews) is in Story now: settings that are Enhanced's exactly (Vanilla+, the
// remake's rules and its helpers, every other setting of the gameplay set at its default) become Story's, which
// adds only the easier battles. Anything else is left as it is (shown as Story, Custom or the preset it is).
void mergeEnhanced() {
  if (!portSettingsFileFound() || portConsoleAccurate() != 0) {
    return;
  }
  const Part parts[] = {PART(kVanillaPlus), PART(kRemake), PART(kEnhancedOld)};
  Table& t = table();
  for (const Entry& e : t.keys) {
    if (e.at == nullptr) {
      continue;
    }
    int want = e.def;
    for (const Part& part : parts) {
      for (int i = 0; i < part.count; i++) {
        if (std::strcmp(part.values[i].key, e.key) == 0) {
          want = part.values[i].value;
        }
      }
    }
    if (onDisk(e.key, e.at) != want) {
      return;
    }
  }
  for (int p = 0; p < kCount; p++) {
    if (std::strcmp(kPresets[p].name, "Story") == 0) {
      std::printf("[presets] Enhanced's settings: Story put in place (Enhanced is in Story now)\n");
      applyMigrating(p);
      std::fflush(stdout);
      return;
    }
  }
}

// A setup by its test name: a quick pick's ("Story", "Everything"), or "base,rules,packs" with base classic or plus,
// rules original, remake, story or challenge, and packs joined by + (pm64 spm ss party bros explorer rando access speed,
// or all: Tick all), e.g. "plus,story,explorer+access"
bool setupNamed(const char* text, PortSetup* out) {
  for (int q = 0; q < PORT_SETUP_QUICK; q++) {
    if (SDL_strcasecmp(text, kQuickNames[q]) == 0) {
      *out = portSetupQuick(q);
      return true;
    }
  }
  static const char* const kBaseIds[PORT_SETUP_BASES] = {"classic", "plus"};
  static const char* const kRulesIds[PORT_SETUP_RULES] = {"original", "remake", "story", "challenge"};
  static const char* const kPackIds[PORT_SETUP_PACKS] = {"pm64", "spm", "ss", "party", "bros", "explorer", "rando",
                                                         "access", "speed", "luigi"};
  std::vector<std::string> parts;
  std::string cur;
  for (const char* c = text;; c++) {
    if (*c == ',' || *c == '\0') {
      parts.push_back(cur);
      cur.clear();
      if (*c == '\0') {
        break;
      }
    } else {
      cur += *c;
    }
  }
  if (parts.size() < 2) {
    return false;
  }
  PortSetup s{-1, -1, 0};
  for (int b = 0; b < PORT_SETUP_BASES; b++) {
    s.base = parts[0] == kBaseIds[b] ? b : s.base;
  }
  for (int r = 0; r < PORT_SETUP_RULES; r++) {
    s.rules = parts[1] == kRulesIds[r] ? r : s.rules;
  }
  if (parts.size() > 2) {
    std::string pack;
    for (const char* c = parts[2].c_str();; c++) {
      if (*c == '+' || *c == '\0') {
        if (pack == "all") {
          s.packs |= portSetupTickAll();
        }
        for (int p = 0; p < PORT_SETUP_PACKS; p++) {
          s.packs |= pack == kPackIds[p] ? 1u << p : 0u;
        }
        pack.clear();
        if (*c == '\0') {
          break;
        }
      } else {
        pack += *c;
      }
    }
  }
  if (s.base < 0 || s.rules < 0) {
    return false;
  }
  *out = s;
  return true;
}

// A new install (no settings.txt found): the default setup, Classic+ with the original rules and no packs, put in
// place once at the first start (the setup page then starts from it, and Skip keeps it). No setting's default
// changed: a settings file from before setups keeps every value, and a setup is only put in place when the player
// picks one. ($TTYD_SETUP_BASELINE=1, the test harness's own: a new install as before setups, every setting at its
// default, so its rows keep meaning what they did.)
void newInstall() {
  if (portSettingsFileFound()) {
    PortSetup now{};
    const int differ = setupNow(&now);
    char summary[160];
    portSetupSummary(&now, summary, sizeof(summary), 0);
    std::printf("[setup] settings file found: every value left as it is (shown as %s%s)\n",
                differ == 0 ? "" : "Custom, nearest ", summary);
    std::fflush(stdout);
    return;
  }
  const char* baseline = SDL_getenv("TTYD_SETUP_BASELINE");
  if (baseline != nullptr && baseline[0] == '1') {
    std::printf("[setup] new install: the test baseline, every setting at its default\n");
    std::fflush(stdout);
    return;
  }
  if (portConsoleAccurate() != 0) {
    return;
  }
  std::printf("[setup] new install: the default setup\n");
  setupApply(portSetupDefault());
}

void migrate() {
  static bool done = false;
  if (done) {
    return;
  }
  done = true;
  migrate041();
  mergeEnhanced();
  newInstall();
  // tests: a setup put in place at the start ($TTYD_SETUP_USE: setupNamed's)
  if (const char* use = SDL_getenv("TTYD_SETUP_USE")) {
    PortSetup s{};
    if (setupNamed(use, &s)) {
      const char* why = portSetupUse(&s);
      if (why != nullptr) {
        std::printf("[setup] %s: %s\n", use, why);
      }
    } else {
      std::printf("[setup] $TTYD_SETUP_USE: no such setup: %s\n", use);
    }
    std::fflush(stdout);
  }
  // tests: settings changed after it, as a player's own ($TTYD_SETUP_THEN="key=value,key=value": a setup partly on)
  if (const char* then = SDL_getenv("TTYD_SETUP_THEN")) {
    std::string all = then;
    size_t at = 0;
    while (at < all.size()) {
      size_t end = all.find(',', at);
      end = end == std::string::npos ? all.size() : end;
      const std::string one = all.substr(at, end - at);
      const size_t eq = one.find('=');
      if (eq != std::string::npos) {
        const std::string key = one.substr(0, eq);
        const int v = std::atoi(one.c_str() + eq + 1);
        if (int* p = find(key.c_str())) {
          *p = v;
        } else {
          portSettingsSetKey(key.c_str(), std::to_string(v).c_str());
        }
        std::printf("[setup] then: %s=%d\n", key.c_str(), v);
      }
      at = end + 1;
    }
    std::fflush(stdout);
    portSettingsApply();
  }
}

// --- Tests ($TTYD_PRESETS_TEST=1): once the game draws, each setup put in place and read back; =show: the setup
// shown and every setting away from its default

struct Saved {
  std::string key;
  int value;
};

std::vector<Saved> snapshot() {
  std::vector<Saved> out;
  const int n = portSettingsExtraCount();
  for (int i = 0; i < n; i++) {
    int v = 0;
    if (const char* key = portSettingsExtraAt(i, &v)) {
      out.push_back({key, v});
    }
  }
  out.push_back({"run_speed", portSettings()->runSpeed});
  return out;
}

void restore(const std::vector<Saved>& s) {
  for (const Saved& e : s) {
    if (int* at = find(e.key.c_str())) {
      *at = e.value;
    }
  }
  portSettingsApply();
  portSettingsSave();
}

void showNow() {
  PortSetup now{};
  const int differ = setupNow(&now);
  char summary[160];
  portSetupSummary(&now, summary, sizeof(summary), 0);
  std::printf("[setup] shown: %s%s (%d differ, packs %03x, quick pick %d)\n", differ == 0 ? "" : "Custom, nearest ",
              summary, differ, now.packs, portSetupQuickOf(&now));
  std::printf("[setup] tabs: modes %d, multiplayer %d\n", portSetupModesTabShown(), portSetupMultiplayerTabShown());
  // what the page and the Start menu's row say of Custom: the choices partly on, and each setting away from the setup
  {
    char custom[160];
    portSetupCustomSummary(custom, sizeof(custom), 0);
    std::printf("[setup] custom summary: %s\n", custom);
    int total = 0;
    for (int kind = 0; kind < 3; kind++) {
      const int count = kind == 0 ? PORT_SETUP_BASES : kind == 1 ? PORT_SETUP_RULES : PORT_SETUP_PACKS;
      for (int i = 0; i < count; i++) {
        if (const int on = partly(kind, i, &total)) {
          std::printf("[setup] partly: %s %d of %d\n",
                      kind == 0 ? kBases[i].name : kind == 1 ? kRules[i].name : kPacks[i].name, on, total);
        }
      }
    }
    for (const Away& a : away()) {
      std::string nowText, wantText;
      const std::string name = awayName(a.key, a.now, &nowText);
      (void)awayName(a.key, a.want, &wantText);
      std::printf("[setup] away: %s (%s): %s, this setup %s\n", a.key, name.c_str(), nowText.c_str(), wantText.c_str());
    }
  }
  std::string line;
  for (const Saved& e : snapshot()) {
    int def = 0;
    if (portSettingsDefault(e.key.c_str(), &def) && e.value != def) {
      line += " " + e.key + "=" + std::to_string(e.value);
    }
  }
  std::printf("[setup] away from default:%s\n", line.c_str());
  std::fflush(stdout);
}

// Classic's audit: Classic put in place, then each key of kClassicOriginal checked at
// the original game's value; dump: every declared setting as Classic leaves it ("[audit] key default value play")
int classicAudit(bool dump) {
  setupApply(PortSetup{PORT_SETUP_CLASSIC, PORT_SETUP_ORIGINAL, 0});
  int wrong = 0, checked = 0;
  for (const Value& v : kClassicOriginal) {
    int now = 0;
    const int* at = find(v.key);
    if (at != nullptr) {
      now = *at;
    } else if (!portSettingsExtraRaw(v.key, &now)) {
      std::printf("[setup] classic audit: %s not declared in this build\n", v.key);
      continue;
    }
    checked++;
    if (now != v.value) {
      std::printf("[setup] classic audit: %s=%d, the original's %d\n", v.key, now, v.value);
      wrong++;
    }
  }
  std::printf("[setup] classic audit: %d keys, %d away from the original\n", checked, wrong);
  if (dump) {
    std::map<const int*, unsigned> flagsOf;
    std::vector<PortSettingsControl> controls(1024);
    const int n = portSettingsControls(controls.data(), int(controls.size()));
    for (int c = 0; c < n; c++) {
      if (controls[c].value != nullptr) {
        flagsOf[controls[c].value] |= controls[c].flags;
      }
    }
    for (const Saved& e : snapshot()) {
      int def = 0;
      const bool hasDef = portSettingsDefault(e.key.c_str(), &def);
      const int* at = find(e.key.c_str());
      const auto it = at != nullptr ? flagsOf.find(at) : flagsOf.end();
      const bool play = it != flagsOf.end() && (it->second & PORT_SETTING_CHANGES_PLAY) != 0;
      std::printf("[audit] %s %s %d %d\n", e.key.c_str(), hasDef ? std::to_string(def).c_str() : "-", e.value,
                  play ? 1 : 0);
    }
    std::printf("[audit] text_speed - %d 0\n", portSettings()->textSpeed);
  }
  std::fflush(stdout);
  return wrong;
}

// one setup put in place and read back: true when it shows as itself
bool tryOne(const char* name, const PortSetup& s) {
  // (a pack's extras with no unticked values stay as a player left them, as the test before left them: back to their
  // defaults first, so each try starts as a player new to them)
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    if (kPacks[p].extrasOff.count == 0) {
      for (int i = 0; i < kPacks[p].extras.count; i++) {
        int def = 0;
        if (int* at = find(kPacks[p].extras.values[i].key)) {
          if (portSettingsDefault(kPacks[p].extras.values[i].key, &def)) {
            *at = def;
          }
        }
      }
    }
  }
  setupApply(s);
  PortSetup now{};
  const int differ = setupNow(&now);
  const bool same = differ == 0 && sameSetup(now, s);
  char want[160], got[160];
  portSetupSummary(&s, want, sizeof(want), 0);
  portSetupSummary(&now, got, sizeof(got), 0);
  std::printf("[setup] test %s (%s, packs %03x): shown as %s (packs %03x), %d differ, tabs modes %d multiplayer %d: %s\n",
              name, want, s.packs & packsHere(), got, now.packs, differ, portSetupModesTabShown(),
              portSetupMultiplayerTabShown(), same ? "ok" : "WRONG");
  std::fflush(stdout);
  return same;
}

void selfTest(int) {
  static bool done = false;
  migrate(); // (a start straight into the game, past the launcher)
  static const char* const mode = SDL_getenv("TTYD_PRESETS_TEST");
  if (mode == nullptr || done) {
    return;
  }
  done = true;
  if (std::strcmp(mode, "show") == 0) {
    showNow();
    return;
  }
  if (std::strcmp(mode, "audit") == 0) {
    classicAudit(true);
    return;
  }
  if (mode[0] != '1') {
    return;
  }
  const std::vector<Saved> before = snapshot();
  SetupTable& t = setupTable();
  for (const SKey& k : t.keys) {
    int v = 0;
    if (k.at == nullptr && !portSettingsExtraRaw(k.key, &v)) {
      std::printf("[setup] not declared in this build: %s\n", k.key);
    }
  }
  std::printf("[setup] %d keys, packs here %03x, tick all %03x\n", int(t.keys.size()), packsHere(), portSetupTickAll());
  int bad = 0;
  char name[64];
  for (int b = 0; b < PORT_SETUP_BASES; b++) {
    for (int r = 0; r < PORT_SETUP_RULES; r++) {
      std::snprintf(name, sizeof(name), "%s/%s", kBases[b].name, kRules[r].name);
      bad += !tryOne(name, PortSetup{b, r, 0});
    }
  }
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    if (packHere(p)) {
      bad += !tryOne(kPacks[p].name, PortSetup{PORT_SETUP_CLASSIC, PORT_SETUP_ORIGINAL, 1u << p});
    }
  }
  for (int q = 0; q < PORT_SETUP_QUICK; q++) {
    bad += !tryOne(kQuickNames[q], portSetupQuick(q));
  }
  // every pack's keys back off with Classic after Everything (each one away from Classic's value names it)
  {
    setupApply(portSetupQuick(PORT_QUICK_EVERYTHING));
    setupApply(PortSetup{PORT_SETUP_CLASSIC, PORT_SETUP_ORIGINAL, 0});
    const std::vector<int> want = target(PortSetup{PORT_SETUP_CLASSIC, PORT_SETUP_ORIGINAL, 0}, packsHere());
    int left = 0;
    for (size_t k = 0; k < t.keys.size(); k++) {
      int v = 0;
      if (want[k] >= 0 && inPlay(t.keys[k], packsHere()) && valueNow(t.keys[k], &v) && v != want[k]) {
        std::printf("[setup] still on after Classic: %s=%d\n", t.keys[k].key, v);
        left++;
      }
    }
    std::printf("[setup] Everything then Classic: %d left on\n", left);
    bad += left != 0;
  }
  // Classic: every key of the audit at the original game's value
  bad += classicAudit(false) != 0;
  // every setting that changes play is in the set a setup puts in place, or the player's own
  {
    std::set<std::string> known;
    for (const SKey& k : t.keys) {
      known.insert(k.key);
    }
    for (const char* key : kOwn) {
      known.insert(key);
    }
    for (const Value& v : kAccessibleExtras) {
      known.insert(v.key);
    }
    std::map<const int*, const char*> keyOf;
    const int e = portSettingsExtraCount();
    for (int i = 0; i < e; i++) {
      int v = 0;
      if (const char* key = portSettingsExtraAt(i, &v)) {
        keyOf[portSettingsFind(key)] = key;
      }
    }
    std::vector<PortSettingsControl> controls(1024);
    const int n = portSettingsControls(controls.data(), int(controls.size()));
    for (int c = 0; c < n; c++) {
      if ((controls[c].flags & PORT_SETTING_CHANGES_PLAY) == 0 || controls[c].value == nullptr) {
        continue;
      }
      const auto it = keyOf.find(controls[c].value);
      if (it != keyOf.end() && known.count(it->second) == 0) {
        std::printf("[setup] changes play but in no setup: %s (%s)\n", it->second, controls[c].label);
      }
    }
  }
  // the Paper Mario 64 switch: all on, then all back to their defaults
  {
    int total = 0;
    setSwitch(kPm64SwitchList, true);
    const int on = switchOn(kPm64SwitchList, &total); // (first: a printf's arguments have no set order)
    std::printf("[presets] pm64 switch on: %d of %d (linked %d)\n", on, total, portPm64Linked());
    setSwitch(kPm64SwitchList, false);
    int defaults = 0;
    for (const Value& v : kPm64Switch) {
      const int* at = find(v.key);
      defaults += at != nullptr && *at == defaultOf(v.key);
    }
    const int stillOn = switchOn(kPm64SwitchList, &total);
    std::printf("[presets] pm64 switch off: %d of %d at their defaults, %d of %d on\n", defaults, total, stillOn,
                total);
  }
  restore(before);
  std::printf("[setup] test done: %d problems\n", bad);
  std::fflush(stdout);
}

struct Register {
  Register() {
    portSettingsDeclare("preset_picker_seen", 0, 0, 1);
    portSettingsDeclare("preset_migrated", 0, 0, 1);
    portSettingsAddSection(kTab, "Presets", nullptr, 0, section,
                           "preset setup classic original base rules packs remake story relaxed easy challenge "
                           "hard explorer party online brothers luigi bros accessible paper mario 64 super paper "
                           "mario spm sticker star randomizer archipelago speedrun everything tick all one click");
    portSettingsAddSection(kRemakeTab, kRemakeLabel, nullptr, 0, remakeSection,
                           "remake switch 2024 nintendo switch all rules preset one");
    portSettingsAddSection(kTab, kPm64Label, nullptr, 0, pm64Section,
                           "paper mario 64 pm64 n64 everything all switch one partners enemies bosses badges "
                           "recipes sounds star spirits");
    portPauseAddForm(&kPresetForm);
    portPauseAddForm(&kRemakeForm);
    portPauseAddForm(&kPm64Form);
    portSettingsAddSection(kTab, kRestoreLabel, nullptr, 0, restoreSection,
                           "restore everything all restorations japanese release one switch chalk bunny flashes "
                           "x-naut bad ending frogs trial stew");
    portPauseAddForm(&kRestoreForm);
    portSettingsAddOverlay(selfTest, nullptr);
  }
} sRegister;

} // namespace

// --- The launcher's first-run picker and the Paper Mario 64 question (port/settings/enhancement_presets.h)

const char* const kPresetPm64Ask = "Turn on all Paper Mario 64 content?";
const char* const kPresetPm64AskNote =
    "Its partners, its enemies in the story, its bosses with their music, Rowf's badges, Tayce T.'s recipes, its "
    "sounds and the Star Spirits: the Everything Paper Mario 64 switch (Games and mods > Paper Mario 64). Each can "
    "be changed on its own after.";

void portPresetPm64Linked() {
  int total = 0;
  sPm64Ask = switchOn(kPm64SwitchList, &total) != total && portConsoleAccurate() == 0;
}
// (not while console-accurate mode is on: a Yes then could change nothing; it waits until it is off)
bool portPresetPm64AskPending() { return sPm64Ask && portPm64Linked() != PM64_NONE && portConsoleAccurate() == 0; }
void portPresetPm64Answer(bool yes) { pm64Answer(yes); }

// --- Setups (port/include/port/presets.h)

const char* portSetupBaseName(int b) { return b >= 0 && b < PORT_SETUP_BASES ? kBases[b].name : ""; }
const char* portSetupBaseLine(int b) { return b >= 0 && b < PORT_SETUP_BASES ? kBases[b].line : ""; }
const char* portSetupRulesName(int r) { return r >= 0 && r < PORT_SETUP_RULES ? kRules[r].name : ""; }
const char* portSetupRulesLine(int r) { return r >= 0 && r < PORT_SETUP_RULES ? kRules[r].line : ""; }
int portSetupPackAt(int slot) {
  // Brothers' neighbour: Luigi's partners right after it, the rest as the bits go
  static const int kShown[PORT_SETUP_PACKS] = {PORT_PACK_PM64,      PORT_PACK_SPM,        PORT_PACK_SS,
                                               PORT_PACK_PARTY,     PORT_PACK_BROTHERS,   PORT_PACK_LUIGI,
                                               PORT_PACK_EXPLORER,  PORT_PACK_RANDOMIZER, PORT_PACK_ACCESSIBLE,
                                               PORT_PACK_SPEEDRUN};
  return slot >= 0 && slot < PORT_SETUP_PACKS ? kShown[slot] : 0;
}
const char* portSetupPackName(int p) { return p >= 0 && p < PORT_SETUP_PACKS ? kPacks[p].name : ""; }
const char* portSetupPackLine(int p) {
  return p < 0 || p >= PORT_SETUP_PACKS ? "" : packHere(p) ? kPacks[p].line : kNeedLink;
}
int portSetupPackAvailable(int p) { return p >= 0 && p < PORT_SETUP_PACKS && packHere(p) ? 1 : 0; }
unsigned portSetupTickAll(void) { return packsHere() & ~kNotInTickAll; }
const char* portSetupQuickName(int q) { return q >= 0 && q < PORT_SETUP_QUICK ? kQuickNames[q] : ""; }

PortSetup portSetupDefault(void) { return PortSetup{PORT_SETUP_CLASSIC_PLUS, PORT_SETUP_ORIGINAL, 0}; }

PortSetup portSetupQuick(int q) {
  constexpr unsigned kExplorer = 1u << PORT_PACK_EXPLORER;
  switch (q) {
  case PORT_QUICK_STORY:
    return {PORT_SETUP_CLASSIC_PLUS, PORT_SETUP_STORY, kExplorer | (1u << PORT_PACK_ACCESSIBLE)};
  case PORT_QUICK_PARTY:
    return {PORT_SETUP_CLASSIC_PLUS, PORT_SETUP_ORIGINAL, 1u << PORT_PACK_PARTY};
  case PORT_QUICK_RANDOMIZER:
    return {PORT_SETUP_CLASSIC_PLUS, PORT_SETUP_ORIGINAL, kExplorer | (1u << PORT_PACK_RANDOMIZER)};
  case PORT_QUICK_SPEEDRUN:
    return {PORT_SETUP_CLASSIC, PORT_SETUP_ORIGINAL, 1u << PORT_PACK_SPEEDRUN};
  case PORT_QUICK_EVERYTHING:
    return {PORT_SETUP_CLASSIC_PLUS, PORT_SETUP_ORIGINAL, portSetupTickAll()};
  default:
    return portSetupDefault();
  }
}

int portSetupQuickOf(const PortSetup* s) {
  for (int q = 0; s != nullptr && q < PORT_SETUP_QUICK; q++) {
    if (sameSetup(*s, portSetupQuick(q))) {
      return q;
    }
  }
  return -1;
}

int portSetupNow(PortSetup* out) { return setupNow(out); }

int portSetupClassicValues(const char** keys, int* values, int max) {
  SetupTable& t = setupTable();
  const std::vector<int> want = target(PortSetup{PORT_SETUP_CLASSIC, PORT_SETUP_ORIGINAL, 0}, packsHere());
  int n = 0;
  for (size_t k = 0; k < t.keys.size() && n < max; k++) {
    if (want[k] >= 0) {
      keys[n] = t.keys[k].key;
      values[n] = want[k];
      n++;
    }
  }
  return n;
}
const char* portSetupWhyNot(void) { return setupWhyNot(); }

const char* portSetupUse(const PortSetup* s) {
  if (s == nullptr) {
    return nullptr;
  }
  if (const char* why = setupWhyNot()) {
    return why;
  }
  setupApply(*s);
  sEditingSet = false; // (the settings page's choices read again)
  return nullptr;
}

const char* portSetupPick(const PortSetup* from, const PortSetup* to) {
  if (from == nullptr || to == nullptr) {
    return nullptr;
  }
  if (const char* why = setupWhyNot()) {
    return why;
  }
  setupPick(*from, *to);
  return nullptr;
}

void portSetupMark(int page) {
  if (page >= 0 && page < PORT_SETUP_PAGES) {
    setupMark(page);
  }
}
int portSetupChanged(int page) { return page >= 0 && page < PORT_SETUP_PAGES ? setupChanged(page) : 0; }
void portSetupUndo(int page) {
  if (page >= 0 && page < PORT_SETUP_PAGES) {
    setupUndo(page);
  }
}
int portSetupRestartWanted(void) { return setupRestartWanted() ? 1 : 0; }

void portSetupSummary(const PortSetup* s, char* out, int size, int tr) {
  if (out == nullptr || size <= 0) {
    return;
  }
  auto t = [tr](const char* en) { return tr == 1 ? portTr(en) : tr == 2 ? portTrGame(en) : en; };
  if (s == nullptr) {
    out[0] = '\0';
    return;
  }
  const unsigned packs = s->packs & packsHere();
  int n = 0, last = -1;
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    if ((packs & (1u << p)) != 0) {
      n++;
      last = p;
    }
  }
  std::string text = std::string(t(portSetupBaseName(s->base))) + ", " + t(portSetupRulesName(s->rules));
  if (n == 1) {
    text += std::string(", ") + t(kPacks[last].name);
  } else if (n > 1) {
    char packsText[64];
    std::snprintf(packsText, sizeof(packsText), t("%d packs"), n);
    text += std::string(", ") + packsText;
  }
  std::snprintf(out, size_t(size), "%s", text.c_str());
}

int portSetupPartly(int kind, int index, int* total) {
  int n = 0;
  const int on = partly(kind, index, &n);
  if (total != nullptr) {
    *total = n;
  }
  return on;
}

int portSetupAway(int i, char* name, int nameSize, char* now, int nowSize, char* want, int wantSize, int tr) {
  const std::vector<Away> list = away();
  if (i < 0 || i >= int(list.size())) {
    return 0;
  }
  auto t = [tr](const char* en) { return tr == 1 ? portTr(en) : tr == 2 ? portTrGame(en) : en; };
  std::string nowText, wantText;
  const std::string n = awayName(list[size_t(i)].key, list[size_t(i)].now, &nowText);
  (void)awayName(list[size_t(i)].key, list[size_t(i)].want, &wantText);
  std::snprintf(name, size_t(nameSize), "%s", t(n.c_str()));
  std::snprintf(now, size_t(nowSize), "%s", t(nowText.c_str()));
  std::snprintf(want, size_t(wantSize), "%s", t(wantText.c_str()));
  return 1;
}

void portSetupCustomSummary(char* out, int size, int tr) {
  if (out == nullptr || size <= 0) {
    return;
  }
  auto t = [tr](const char* en) { return tr == 1 ? portTr(en) : tr == 2 ? portTrGame(en) : en; };
  PortSetup now{};
  (void)setupNow(&now);
  int total = 0;
  std::string text = partly(0, PORT_SETUP_CLASSIC_PLUS, &total) > 0
                         ? std::string(t(kBases[PORT_SETUP_CLASSIC_PLUS].name)) + " " + t("(partly)")
                         : std::string(t(portSetupBaseName(now.base)));
  bool rulesPartly = false;
  for (int r = PORT_SETUP_REMAKE; r < PORT_SETUP_RULES && !rulesPartly; r++) {
    if (partly(1, r, &total) > 0) {
      text += std::string(", ") + t(kRules[r].name) + " " + t("(partly)");
      rulesPartly = true;
    }
  }
  if (!rulesPartly) {
    text += std::string(", ") + t(portSetupRulesName(now.rules));
  }
  const unsigned here = packsHere();
  int ticked = 0, some = 0, lastTicked = -1, lastSome = -1;
  for (int p = 0; p < PORT_SETUP_PACKS; p++) {
    if ((now.packs & here & (1u << p)) != 0) {
      ticked++;
      lastTicked = p;
    } else if (partly(2, p, &total) > 0) {
      some++;
      lastSome = p;
    }
  }
  char n[64];
  if (ticked == 1) {
    text += std::string(", ") + t(kPacks[lastTicked].name);
  } else if (ticked > 1) {
    std::snprintf(n, sizeof(n), t("%d packs"), ticked);
    text += std::string(", ") + n;
  }
  if (some == 1) {
    text += std::string(", ") + t(kPacks[lastSome].name) + " " + t("(partly)");
  } else if (some > 1) {
    std::snprintf(n, sizeof(n), t("%d packs (partly)"), some);
    text += std::string(", ") + n;
  }
  std::snprintf(out, size_t(size), "%s", text.c_str());
}

const char* portSetupTabsLine(const PortSetup* s) {
  if (s == nullptr) {
    return "";
  }
  SetupTable& t = setupTable();
  const unsigned here = packsHere();
  const std::vector<int> want = target(*s, here);
  bool modes = false;
  for (size_t k = 0; k < t.keys.size(); k++) {
    const char* key = t.keys[k].key;
    const bool modeKey = std::strncmp(key, "mode_on_", 8) == 0 || std::strcmp(key, "lab_curtain_call") == 0 ||
                         std::strcmp(key, "lab_remix_v2") == 0;
    modes = modes || (modeKey && want[k] > 0);
  }
  const bool together = (s->packs & here & ((1u << PORT_PACK_PARTY) | (1u << PORT_PACK_BROTHERS))) != 0;
  const bool added = (s->packs & here) != 0 || s->rules != PORT_SETUP_ORIGINAL;
  if (modes && together) {
    return "The Start menu adds the Modes and Multiplayer tabs. Only what you ticked is added to the world.";
  }
  if (modes) {
    return "The Start menu adds the Modes tab. Only what you ticked is added to the world.";
  }
  if (together) {
    return "The Start menu adds the Multiplayer tab. Only what you ticked is added.";
  }
  if (added) {
    return "The Start menu keeps the original five tabs. Only what you ticked is added.";
  }
  return "Nothing is added: the Start menu has the original five tabs, and Rogueport is as it was.";
}

// the Start menu's tabs: Modes while a mode is on (a mode running is on), Multiplayer while a second player, Brothers,
// a party game, split screen or buddy mode is on, or an online game or a replay is running
int portSetupModesTabShown(void) {
  for (int i = 0; i < portModeCount(); i++) {
    const PortModeInfo* m = portModeAt(i);
    if (m != nullptr && portModeOn(m->id)) {
      return 1;
    }
  }
  return 0;
}

int portSetupMultiplayerTabShown(void) {
  static const char* const kKeys[] = {"second_player", "brothers_mode", "split_screen", "buddy_mode", "p2_window"};
  for (const char* key : kKeys) {
    int v = 0;
    if (const int* at = portSettingsFind(key)) {
      v = *at;
    } else if (!portSettingsExtraRaw(key, &v)) {
      v = 0;
    }
    if (v != 0) {
      return 1;
    }
  }
  static const char* const kParty[] = {"versus", "raid", "quiz", "bingo", "cards", "pit_coop", "dungeon_master"};
  for (const char* id : kParty) {
    if (portModeOn(id)) {
      return 1;
    }
  }
  return portStateSyncOn() || portReplayActive() ? 1 : 0;
}

// --- Adventure setup's Style tiles: Classic, Classic+ and Remake rules (each a base and rules; packs kept)

namespace {
struct Style {
  const char* name;
  int base, rules;
};
const Style kStyles[] = {
    {"Classic", PORT_SETUP_CLASSIC, PORT_SETUP_ORIGINAL},
    {"Classic+", PORT_SETUP_CLASSIC_PLUS, PORT_SETUP_ORIGINAL},
    {"Remake rules", PORT_SETUP_CLASSIC_PLUS, PORT_SETUP_REMAKE},
};
constexpr int kStyleCount = int(sizeof(kStyles) / sizeof(kStyles[0]));
} // namespace

int portPresetCount(void) { return kStyleCount; }
const char* portPresetName(int i) { return i >= 0 && i < kStyleCount ? kStyles[i].name : ""; }

int portPresetNow(int* nearest, int* differ) {
  PortSetup now{};
  const int n = setupNow(&now);
  int match = -1;
  for (int i = 0; i < kStyleCount; i++) {
    if (kStyles[i].base == now.base && kStyles[i].rules == now.rules) {
      match = i;
    }
  }
  if (nearest != nullptr) {
    *nearest = match >= 0 ? match : 0;
  }
  if (differ != nullptr) {
    *differ = n;
  }
  return n == 0 ? match : -1;
}

const char* portPresetUse(int i) {
  if (i < 0 || i >= kStyleCount) {
    return nullptr;
  }
  PortSetup s{};
  (void)setupNow(&s);
  s.base = kStyles[i].base;
  s.rules = kStyles[i].rules;
  return portSetupUse(&s);
}

namespace {
bool sPickerAnswered = false; // (this run: $TTYD_PRESET_PICKER shows it until then)
}

bool portPresetPickerDue() {
  migrate(); // (the launcher's first frame: before anything is shown)
  if (sPickerAnswered) {
    return false;
  }
  static const bool forced = [] {
    const char* v = SDL_getenv("TTYD_PRESET_PICKER");
    return v != nullptr && v[0] == '1';
  }();
  if (forced) {
    return true;
  }
  const int* seen = portSettingsFind("preset_picker_seen");
  return !portSettingsFileFound() && (seen == nullptr || *seen == 0) && portConsoleAccurate() == 0;
}

void portPresetPickerDone() {
  sPickerAnswered = true;
  if (int* seen = portSettingsFind("preset_picker_seen")) {
    *seen = 1;
  }
  portSettingsSave();
}

void portSetupPageRequest() {
  sSetupAsked = true;
  std::printf("[setup] the setup page asked for\n");
  std::fflush(stdout);
}
bool portSetupPageRequested() { return sSetupAsked; }
bool portSetupFromName(const char* name, PortSetup* out) { return name != nullptr && setupNamed(name, out); }
void portSetupPageClosed() { sSetupAsked = false; }

// Your games' checklist (Settings Plan 2, G5): how many of the remake's rule changes are on, of total
int portRemakeRulesOn(int* total) { return switchOn(kRemakeSwitch, total); }
