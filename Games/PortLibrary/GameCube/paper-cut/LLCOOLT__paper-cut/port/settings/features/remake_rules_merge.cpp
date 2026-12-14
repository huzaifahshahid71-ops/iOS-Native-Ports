// Remake rules (Settings > Remake): the remake's gameplay changes as one choice, Off / On /
// Custom, and under Custom one switch a category (Field, Battle, Enemies and bosses, Maps and places, Items and coins,
// Quality of life, Scenes and text). Each change's own key stays as it was saved (an alias: the features read it as
// ever); a category's switch writes its keys together and reads On when most of them are on. A few changes keep a
// row of their own, inside their category's panel (settings_layout.cpp lists them under it; mode_panels-style
// portSettingsSetInside below): Remake balance and Bag size change the game's difficulty and economy, Skip scenes
// and Jukebox tracks are choices of more than on and off that players set apart, Start in Rogueport, Partner hint
// and Ask your partner meet Paper Cut's own new-game and hint features. The rest fold (settings_layout.cpp: fold()).
// A settings file from before (mark remake_rules_060) has each category set as most of its switches were, once.
// The remake's look (models, maps, 2D art, music) is Graphics' Remake look: a separate, cosmetic switch.
#include "port/settings.h"

#include <cstdio>
#include <cstring>

namespace {

struct Rule {
  const char* key;
  int on; // the value that plays as the remake (remake_rules.inc's)
};

struct Category {
  const char* label; // (also its row's id: "remake_cat_<n>")
  const char* note;
  const Rule* rules;
  int count;
};

const Rule kField[] = {{"remake_notice_range", 1}, {"remake_projectile_hurt", 1}, {"remake_pipe_a", 1},
                       {"remake_field_hammer", 1}, {"remake_koops_aim", 1},       {"remake_plane_steady", 1},
                       {"remake_yoshi", 1},        {"rules_spider_strike", 1}};
const Rule kBattle[] = {{"remake_guard_stance", 1}, {"battle_fp_preview", 1},     {"battle_sp_grey", 1},
                        {"battle_immune_cross", 1}, {"spring_jump_cue", 1},       {"rules_audience_pause", 1},
                        {"rules_sp_fill_wait", 1},  {"rules_hazard_pierce", 1},   {"rules_deep_sleep", 1},
                        {"rules_tremor_stagehand", 1}};
const Rule kEnemies[] = {{"rules_bomb_no_sp", 1},     {"rules_buzzy_blast", 1}, {"rules_flower_fuzzy", 1},
                         {"rules_bandit_returns", 1}, {"rules_swoopula_swoop", 1}, {"rules_chomp_still", 1},
                         {"rules_retattle", 1},       {"rules_doopliss", 1},    {"rules_doopliss_shed", 1},
                         {"rules_glitz_conditions", 1}};
const Rule kMaps[] = {{"remake_warp_pipes", 1},  {"remake_shortcut_pipes", 1}, {"remake_pipe_room", 1},
                      {"remake_express_skip", 1}, {"remake_chapter_shortcuts", 1}, {"remake_keelhaul", 1},
                      {"remake_steeple_stairs", 1}, {"remake_twilight", 1},     {"remake_blocks", 1},
                      {"remake_ambushes", 1},    {"remake_merchants", 1}};
const Rule kItems[] = {{"full_bag_use", 1},        {"coin_cap", 1},          {"rules_sleepy_sheep", 1},
                       {"rules_power_lift", 1},    {"rules_sweet_treat", 1}, {"rules_mystery_box", 1},
                       {"rules_lottery", 1},       {"rules_pit_shop", 1},    {"rules_trouble_coins", 1},
                       {"rules_boss_coins", 1},    {"rules_flee_coins", 1},  {"shop_plus", 1},
                       {"coin_hints", 1}};
const Rule kQol[] = {{"levelup_heal_party", 1}, {"list_lr_scroll", 1}, {"save_file_details", 1}, {"bowser_retry", 1}};
const Rule kScenes[] = {{"mail_no_stop", 1}, {"talk_prompts", 1}};
// the changes with a row of their own (each inside its category's panel): Remake rules' On and Off set them too
const Rule kOwn[] = {{"remake_balance", 1}, {"bigger_bag", 2}, {"jukebox_unlock", 1}, {"skip_scenes", 1},
                     {"partner_hint", 1}};

#define CAT(label, note, rules) {label, note, rules, int(sizeof(rules) / sizeof(rules[0]))}
const Category kCats[] = {
    CAT("Field", "The remake's moves and rules on the field: enemies notice you later, pipes with A, steadier rides.",
        kField),
    CAT("Battle", "The remake's battle rules: guard stances, the FP cost shown first, hazards and sleep as it has them.",
        kBattle),
    CAT("Enemies and bosses", "Enemies and bosses as the remake changed them, Doopliss and the Glitz Pit's among them.",
        kEnemies),
    CAT("Maps and places", "The remake's new pipes, shortcuts, blocks, ambushes and merchants.", kMaps),
    CAT("Items and coins", "Items, badges, shops and coin rewards as the remake has them.", kItems),
    CAT("Quality of life", "The remake's small comforts: level-ups heal everyone, Left and Right page lists, and more.",
        kQol),
    CAT("Scenes and text", "Mail that doesn't stop you, and marks over things to talk to or check.", kScenes),
};
#undef CAT
constexpr int kCatCount = int(sizeof(kCats) / sizeof(kCats[0]));

const char* const kRules[] = {"Off", "On", "Custom"};
const char* const kOnOff[] = {"Off", "On"};
constexpr int kCustom = 2;

// Custom chosen on the row: the categories shown, whatever they hold, until another is chosen (as Remaster's)
bool sCustomPicked;

int countOn(const Rule* r, int n, int* total) {
  int on = 0;
  *total = 0;
  for (int i = 0; i < n; i++) {
    if (const int* v = portSettingsFind(r[i].key)) {
      ++*total;
      on += *v == r[i].on;
    }
  }
  return on;
}

void setAll(const Rule* r, int n, bool on) {
  for (int i = 0; i < n; i++) {
    if (int* v = portSettingsFind(r[i].key)) {
      *v = on ? r[i].on : 0;
    }
  }
}

int catGet(int c) {
  int total = 0;
  const int on = countOn(kCats[c].rules, kCats[c].count, &total);
  return total > 0 && on * 2 > total ? 1 : 0; // (on when most of its changes are)
}

void catSet(int c, int v) { setAll(kCats[c].rules, kCats[c].count, v != 0); }

int rulesGet() {
  if (sCustomPicked) {
    return kCustom;
  }
  int on = 0, total = 0, t = 0;
  for (const Category& c : kCats) {
    on += countOn(c.rules, c.count, &t);
    total += t;
  }
  on += countOn(kOwn, int(sizeof(kOwn) / sizeof(kOwn[0])), &t);
  total += t;
  return on == 0 ? 0 : on == total ? 1 : kCustom;
}

void rulesSet(int v) {
  sCustomPicked = v == kCustom;
  if (sCustomPicked) {
    return; // (each category as it is, shown under the row)
  }
  for (const Category& c : kCats) {
    setAll(c.rules, c.count, v == 1);
  }
  setAll(kOwn, int(sizeof(kOwn) / sizeof(kOwn[0])), v == 1);
  int on = 0, total = 0, t = 0;
  for (const Category& c : kCats) {
    on += countOn(c.rules, c.count, &t);
    total += t;
  }
  on += countOn(kOwn, int(sizeof(kOwn) / sizeof(kOwn[0])), &t);
  std::printf("[remake rules] %s: %d of %d on\n", v == 1 ? "On" : "Off", on, total + t); // (tests: the row's proof)
  std::fflush(stdout);
}

// The categories, once shown, stay shown until Off or On is chosen on the row (as Custom picked there): a change inside
// one that left every change off or on (Bag size back to Original, nothing else on) read Off and took away the panel
// the cursor was in, so the next press landed on Remake rules itself (gm_bag_off)
int shownCustom() {
  if (rulesGet() == kCustom) {
    sCustomPicked = true;
  }
  return sCustomPicked ? 1 : 0;
}

template <int C> int catGetN() { return catGet(C); }
template <int C> void catSetN(int v) { catSet(C, v); }
int (*const kGets[])() = {catGetN<0>, catGetN<1>, catGetN<2>, catGetN<3>, catGetN<4>, catGetN<5>, catGetN<6>};
void (*const kSets[])(int) = {catSetN<0>, catSetN<1>, catSetN<2>, catSetN<3>, catSetN<4>, catSetN<5>, catSetN<6>};
static_assert(sizeof(kGets) / sizeof(kGets[0]) == kCatCount, "one getter a category");

const char* const kIds[] = {"remake_cat_field", "remake_cat_battle", "remake_cat_enemies", "remake_cat_maps",
                            "remake_cat_items", "remake_cat_qol", "remake_cat_scenes"};

const bool sAdded = [] {
  portSettingsAddChoiceOf("Remake", "Remake rules",
                          "The remake's gameplay changes: On plays it as the remake does, Custom picks them by "
                          "category. How it looks: Graphics > Remake look and HD.",
                          0, "remake_rules", rulesGet, rulesSet, kRules, 3,
                          "remake rules switch gameplay balance changes play it like the remake custom");
  for (int c = 0; c < kCatCount; c++) {
    portSettingsAddChoiceOf("Remake", kCats[c].label, kCats[c].note, 0, kIds[c], kGets[c], kSets[c], kOnOff, 2,
                            "remake rules category");
    portSettingsSetShown(kIds[c], shownCustom);
  }
  // the changes with a row of their own, inside their category's panel (Start menu and full page alike)
  portSettingsSetInsideOnly("Remake balance", "Battle");
  portSettingsSetInsideOnly("Bag size", "Items and coins");
  portSettingsSetInsideOnly("Jukebox tracks", "Quality of life");
  portSettingsSetInsideOnly("Place name on every area entry", "Scenes and text");
  // (Skip scenes, Start in Rogueport, Partner hint and Ask your partner are every player's helpers, on Helpers'
  // pages: inside a category's panel they showed only under Custom. Remake rules' On still sets Skip scenes and Partner hint: kOwn)
  return true;
}();

} // namespace

// settings_aurora.c's portSettingsLoad, once settings.txt is read: a file from before Remake rules (mark
// remake_rules_060) has each category's changes set as most of them were, once (a category is one switch now)
extern "C" void portRemakeRulesCarryOver(void) {
  if (!portSettingsUpgradeOnce("remake_rules_060", portSettingsFileFound())) {
    return;
  }
  for (int c = 0; c < kCatCount; c++) {
    const int on = catGet(c);
    catSet(c, on);
    std::printf("[remake rules] %s: %s, as most of its changes were\n", kCats[c].label, on ? "on" : "off");
  }
  std::fflush(stdout);
}
