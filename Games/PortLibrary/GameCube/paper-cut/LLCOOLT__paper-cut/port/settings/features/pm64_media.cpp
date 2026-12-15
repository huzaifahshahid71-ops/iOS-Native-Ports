// Paper Mario 64 extras on the settings page (docs/ROM_EXTRAS.md): the enemies in the Pit and Master
// Quest, the Tattle Log's Paper Mario 64 page (the enemies met in battle, with the ROM's Tattles), and the
// Paper Mario 64 boss list (each boss on its own, a star on the beaten ones; the same at the Star Haven corner's
// board, pm64_board_aurora.c).
#include "port/companion_menu.h"
#include "port/labs.h"
#include "port/modes.h"
#include "port/pause_forms.h"
#include "port/pm64.h"
#include "port/pm64_enemy.h"
#include "port/pm64_foes.h"
#include "port/settings.h"
#include "port/tr.h"

#include <imgui.h>
#include <cmath>
#include <cstdio>
#include <string>

namespace {

// --- the Paper Mario 64 boss list ---

constexpr const char* kListLoadouts[PORT_LOADOUT_COUNT] = {"As you are", "Mid-game", "Late game"};
constexpr const char* kListLoadoutNotes[PORT_LOADOUT_COUNT] = {
    "Mario as he is in this file.",
    "Level 15: 30 HP, 25 FP, 21 BP, Super Boots and Hammer, every partner, four Star Powers, eight items.",
    "Level 30: 60 HP, 50 FP, 51 BP, Ultra Boots and Hammer, every partner upgraded, all Star Powers, eight items.",
};
constexpr const char* kListNote = "Each of Paper Mario's bosses on its own (scaled to your level, or as strong as the "
                                  "post-game: the setting below), then back where you were. Losing just brings you back. A star: beaten on this file. "
                                  "Also on the board at the Star Haven corner of Rogueport's plaza.";
// (Mario as he is first, as the game's own Boss refights: the loadouts are lent for the fight and given back)
int sListLoadout = PORT_LOADOUT_OWN;
// a boss with two versions (portPm64FightHasEarly: Jr. Troopa): 0 its last fight (the default), 1 its first
int sListEarly = 0;
constexpr const char* kListVersions[2] = {"Last fight", "First fight"};
constexpr const char* kListVersionNote =
    "Jr. Troopa: his last fight (three forms) or his first, the prologue's (plain Jr. Troopa, a few HP).";
std::string sListMessage;

// "brings Kooper and Bombette" (the name put in by hand: a language pack's text is no format); game: the game's
// encoding (the Start menu)
std::string bringsText(int fight, bool game) {
  int who[2];
  const int n = portPm64BossBrings(fight, who);
  if (n == 0) {
    return {};
  }
  std::string names = game ? portPm64PartnerGameName(who[0]) : portPm64PartnerName(who[0]);
  if (n > 1) {
    std::string both = game ? portTrGame("%s and %s") : portTr("%s and %s");
    const size_t a = both.find("%s");
    if (a != std::string::npos) {
      both.replace(a, 2, names);
      const size_t b = both.find("%s", a + names.size());
      if (b != std::string::npos) {
        both.replace(b, 2, game ? portPm64PartnerGameName(who[1]) : portPm64PartnerName(who[1]));
      }
      names = both;
    }
  }
  std::string text = game ? portTrGame("brings %s") : portTr("brings %s");
  const size_t at = text.find("%s");
  if (at != std::string::npos) {
    text.replace(at, 2, names);
  }
  return text;
}

// a five-pointed star at the cursor, the text's height: gold when beaten, an outline when not
void star(bool beaten) {
  const float size = ImGui::GetTextLineHeight();
  const ImVec2 p = ImGui::GetCursorScreenPos();
  const ImVec2 c(p.x + size * 0.5f, p.y + size * 0.52f);
  ImVec2 pts[10];
  for (int i = 0; i < 10; i++) {
    const float r = (i % 2 == 0 ? 0.5f : 0.21f) * size;
    const float a = -1.5707963f + float(i) * 0.6283185f;
    pts[i] = ImVec2(c.x + r * std::cos(a), c.y + r * std::sin(a));
  }
  ImDrawList* dl = ImGui::GetWindowDrawList();
  if (beaten) {
    const ImU32 gold = IM_COL32(255, 200, 40, 255);
    for (int i = 0; i < 10; i += 2) { // (the five points, then the middle)
      dl->AddTriangleFilled(pts[(i + 9) % 10], pts[i], pts[i + 1], gold);
    }
    ImVec2 inner[5] = {pts[1], pts[3], pts[5], pts[7], pts[9]};
    dl->AddConvexPolyFilled(inner, 5, gold);
  } else {
    dl->AddPolyline(pts, 10, ImGui::GetColorU32(ImGuiCol_TextDisabled), ImDrawFlags_Closed, 1.0f);
  }
  ImGui::Dummy(ImVec2(size, size));
}

void bossListSection(int inGame) {
  if (portPm64Linked() == PM64_NONE) {
    ImGui::TextWrapped("%s", portTr("Link your Paper Mario ROM (Games and mods > Paper Mario 64) to see these."));
    return;
  }
  ImGui::TextWrapped("%s", portTr(kListNote));
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Choose one while a file is in play."));
    return;
  }
  if (!portPm64BossesReady()) {
    ImGui::TextDisabled("%s", portTr("Not during online play or a replay."));
    return;
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
  ImGui::Combo(portTrLabel("Loadout##pm64list"), &sListLoadout, portTrList(kListLoadouts, PORT_LOADOUT_COUNT), PORT_LOADOUT_COUNT);
  ImGui::TextDisabled("%s", portTr(kListLoadoutNotes[sListLoadout]));
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.0f);
  ImGui::Combo(portTrLabel("Jr. Troopa##pm64ver"), &sListEarly, portTrList(kListVersions, 2), 2);
  ImGui::TextDisabled("%s", portTr(kListVersionNote));
  const PortModeStatus* s = portModeStatus();
  const bool running = s->mode != PORT_MODE_NONE && !s->finished;
  int beaten = 0;
  ImGui::BeginDisabled(running);
  for (int i = 0; i < PM64_BOSS_FIGHTS; i++) {
    const int f = portPm64FightAt(i); // (the Koopa Bros.' rematch after their first fight)
    ImGui::PushID(f);
    if (ImGui::Button(portTrLabel("Fight##pm64fight"), ImVec2(ImGui::GetFontSize() * 5.0f, 0.0f))) {
      const char* why = nullptr;
      sListMessage = portModePm64FightAs(f, sListLoadout, sListEarly, &why) ? "" : portTr(why);
    }
    ImGui::SameLine();
    star(portPm64BossBeaten(f) != 0);
    beaten += portPm64BossBeaten(f);
    ImGui::SameLine();
    ImGui::TextUnformatted(portTr(portPm64FightEnglish(f)));
    const std::string brings = bringsText(f, false);
    if (!brings.empty()) {
      ImGui::SameLine();
      ImGui::TextColored(ImVec4(0.55f, 0.85f, 1.0f, 1.0f), "(%s)", brings.c_str());
    }
    ImGui::PopID();
  }
  ImGui::EndDisabled();
  ImGui::Text(portTr("%d of %d beaten"), beaten, PM64_BOSS_FIGHTS);
  if (!sListMessage.empty()) {
    ImGui::TextWrapped("%s", sListMessage.c_str());
  }
}

// the Start menu's form: the same list in the game's windows
enum { kRowListLoadout = 1, kRowListVersion = 2, kRowListBoss = 10 };

int listRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < PM64_BOSS_FIGHTS + 2) {
    return 0;
  }
  const bool open = portPm64BossesReady() != 0;
  out[n++] = portPauseRow("Loadout", kListLoadoutNotes[sListLoadout], kListLoadouts[sListLoadout], kRowListLoadout,
                          open ? 0 : PORT_PAUSE_ROW_DIM);
  out[n++] = portPauseRow("Jr. Troopa", kListVersionNote, kListVersions[sListEarly], kRowListVersion,
                          open ? 0 : PORT_PAUSE_ROW_DIM);
  for (int i = 0; i < PM64_BOSS_FIGHTS; i++) {
    const int f = portPm64FightAt(i);
    PortPauseRow r = portPauseRow(nullptr, kListNote, nullptr, kRowListBoss + f,
                                  open ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
    std::snprintf(r.text, sizeof(r.text), "%s", portTrGame(portPm64FightEnglish(f)));
    const std::string brings = bringsText(f, true);
    if (!brings.empty()) {
      std::snprintf(r.value, sizeof(r.value), "%s", brings.c_str());
    } else if (portPm64BossBeaten(f)) {
      r.valueTr = "Beaten";
    }
    out[n++] = r;
  }
  return n;
}

const char* listAct(int id, int dir) {
  if (!portPm64BossesReady()) {
    return dir == 0 ? (portPm64Linked() == PM64_NONE ? "Link your Paper Mario ROM first."
                                                      : "Not during online play or a replay.")
                    : nullptr;
  }
  if (id == kRowListLoadout) {
    sListLoadout = (sListLoadout + (dir < 0 ? PORT_LOADOUT_COUNT - 1 : 1)) % PORT_LOADOUT_COUNT;
    return nullptr;
  }
  if (id == kRowListVersion) {
    sListEarly = !sListEarly;
    return nullptr;
  }
  if (dir != 0 || id < kRowListBoss || id >= kRowListBoss + PM64_BOSS_FIGHTS) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  const char* why = nullptr;
  return portModePm64FightAs(id - kRowListBoss, sListLoadout, sListEarly, &why) ? "The fight starts once the menu is closed."
                                                                                 : why;
}

const PortPauseForm kListForm = {"Enhancements", "Paper Mario 64 bosses: list", listRows, listAct};

void tattleSection(int) {
  if (portPm64Linked() == PM64_NONE) {
    ImGui::TextWrapped("%s", portTr("Link your Paper Mario ROM (Games and mods > Paper Mario 64) to see these."));
    return;
  }
  int seen = 0;
  for (int i = 0; i < portPm64EnemyCount(); i++) {
    seen += portPm64EnemySeen(i);
  }
  ImGui::Text(portTr("%d of %d met in battle"), seen, portPm64EnemyCount());
  for (int i = 0; i < portPm64EnemyCount(); i++) {
    char name[64];
    ImGui::PushID(i);
    if (!portPm64EnemySeen(i)) {
      ImGui::TextDisabled("%s", "???");
    } else if (ImGui::TreeNode(portPm64EnemyName(i, name, sizeof(name)))) {
      static char tattle[1024];
      const Pm64EnemyInfo* e = portPm64EnemyInfo(i);
      ImGui::Text(portTr("HP %d"), e->hp);
      ImGui::TextWrapped("%s", portPm64EnemyTattle(i, tattle, sizeof(tattle))[0] != 0 ? tattle : "");
      ImGui::TreePop();
    }
    ImGui::PopID();
  }
  // each boss its own entry (though bosses of different fights stand on one unit type): once Goombella tattled it
  const int bosses = portPm64BossEntryCount();
  int tattled = 0;
  for (int i = 0; i < bosses; i++) {
    tattled += portPm64BossEntryTattled(i);
  }
  ImGui::Spacing();
  ImGui::Text(portTr("Bosses: %d of %d tattled"), tattled, bosses);
  for (int i = 0; i < bosses; i++) {
    char name[64];
    ImGui::PushID(1000 + i);
    if (!portPm64BossEntryTattled(i)) {
      ImGui::TextDisabled("%s", "???");
    } else if (ImGui::TreeNode(portPm64BossEntryName(i, name, sizeof(name)))) {
      static char tattle[1024];
      ImGui::Text(portTr("HP %d"), portPm64BossEntryHp(i));
      ImGui::TextWrapped("%s", portPm64BossEntryTattle(i, tattle, sizeof(tattle)));
      ImGui::TreePop();
    }
    ImGui::PopID();
  }
}

// ---------------------------------------------------------------- settings merge 3: one choice each
// Each reads and writes the old keys (kept as saved, so an older settings.txt reads as it played), and each old
// sub-row is a value of it. Their own rows went; boss music and level matching stay on, as by default.

int key(const char* k) {
  const int* v = portSettingsFind(k);
  return v != nullptr ? *v : 0;
}
void setKey(const char* k, int value) {
  if (int* v = portSettingsFind(k)) {
    *v = value;
  }
}

// Paper Mario 64 bosses: where they wait. pm64_bosses (the rush's and refights'), pm64_story_bosses (in the story),
// pm64_boss_places (0 Rogueport, 1 their chapters: one place or the other, never both). Star Haven is no choice of its
// own: the refight hall, where every boss beaten waits as a memory (pm64_story_aurora.c) whenever the bosses are on.
// An older file's 2 (both) and its "In Star Haven" (pm64_haven_bosses) are their chapters.
const char* const kBossWhere[] = {"Off", "Boss rush and refights only", "In Rogueport", "In their chapters"};
int bossesGet() {
  if (key("pm64_bosses") == 0 || portPm64Linked() == PM64_NONE) {
    return 0;
  }
  if (key("pm64_story_bosses") == 0) {
    return 1;
  }
  return key("pm64_boss_places") == 0 ? 2 : 3;
}
void bossesSet(int v) {
  setKey("pm64_bosses", v > 0 ? 1 : 0);
  if (v == 0) {
    return;
  }
  setKey("pm64_story_bosses", v >= 2 ? 1 : 0);
  if (v >= 2) {
    setKey("pm64_boss_places", v - 2);
  }
}

// Paper Mario 64 enemies: pm64_enemies (the modes'), pm64_story_enemies (0 off, 1 mixed, 2 all: the story's),
// pm64_foes_fit (the story's only in Bowser's places)
const char* const kFoesWhere[] = {"Off", "In the modes", "In the modes and Bowser's places",
                                  "In the modes and every area they fit"};
int foesGet() {
  const int modes = key("pm64_enemies"), story = key("pm64_story_enemies");
  if (story == 0) {
    return modes != 0 ? 1 : 0;
  }
  return key("pm64_foes_fit") != 0 ? 2 : 3; // (story enemies without the modes': read as with them)
}
void foesSet(int v) {
  setKey("pm64_enemies", v > 0 ? 1 : 0);
  setKey("pm64_story_enemies", v >= 2 ? 1 : 0); // (the story's "All" went: Mixed)
  if (v >= 2) {
    setKey("pm64_foes_fit", v == 2 ? 1 : 0);
  }
}

// PM64 sounds: pm64_sfx (its characters'), pm64_sfx_general (everyday actions'); PM64 jump and hammer:
// pm64_sfx_jump (Mario's jump and hammer, pm64_sfx_pc.c: 2, its default, as Everywhere; 0 and 1 the player's own)
const char* const kSounds[] = {"Off", "Its characters", "Everywhere"};
const char* const kOnOff[] = {"Off", "On"};
int soundsGet() { return key("pm64_sfx_general") != 0 ? 2 : key("pm64_sfx") != 0 ? 1 : 0; }
void soundsSet(int v) {
  if (v == 2 && soundsGet() != 2) {
    setKey("pm64_sfx_jump", 2); // (Everywhere picked: the jump and hammer with it, as before)
  }
  setKey("pm64_sfx", v > 0 ? 1 : 0);
  setKey("pm64_sfx_general", v == 2 ? 1 : 0);
}
int jumpGet() {
  const int v = key("pm64_sfx_jump");
  return v == 2 ? (key("pm64_sfx_general") != 0 ? 1 : 0) : v != 0 ? 1 : 0;
}
void jumpSet(int v) { setKey("pm64_sfx_jump", v != 0 ? 1 : 0); }

struct Pm64MediaSettings {
  Pm64MediaSettings() {
    portSettingsDeclare("pm64_enemies", 0, 0, 1);
    // inside Paper Mario 64 enemies' row (shown while the modes have them): the share of the modes' fights
    static const char* const kMix[] = {"A quarter of the fights", "Half the fights", "Three quarters of the fights",
                                       "Every fight"};
    portSettingsDeclare("pm64_enemies_mix", 1, 0, 3);
    portSettingsAddChoice("Enhancements", "Enemies in the modes: how many",
                          "How many of a mode's fights have Paper Mario's enemies (and how many of a card player's "
                          "cards are theirs).",
                          PORT_SETTING_CHANGES_PLAY, "pm64_enemies_mix", kMix, 4,
                          "paper mario 64 pm64 n64 enemies modes mix share ratio how many");
    portSettingsSetShown("pm64_enemies_mix", [] {
      const int* on = portSettingsFind("pm64_enemies");
      return on != nullptr && *on != 0 ? 1 : 0;
    });
    static const char* const kStory[] = {"Off", "Mixed", "All"};
    portSettingsDeclare("pm64_story_enemies", 0, 0, 2);
    portSettingsDeclare("pm64_foes_fit", 1, 0, 1);
    portSettingsDeclare("pm64_bosses", 1, 0, 1); // (on: with a ROM linked it is "In their chapters" unless the player picked; without one nothing happens)
    portSettingsDeclare("pm64_story_bosses", 1, 0, 1);
    static const char* const kPlaces[] = {"Rogueport", "Their chapters", "Both"};
    portSettingsDeclare("pm64_boss_places", 1, 0, 1);
    portSettingsDeclare("pm64_haven_bosses", 1, 0, 1); // (no longer read: Star Haven's memories follow the bosses setting)
    portSettingsDeclare("pm64_boss_music", 1, 0, 1);
    portSettingsDeclare("pm64_badges", 0, 0, 1);
    portSettingsAddToggle("Enhancements", "Paper Mario 64 badges",
                          "With your Paper Mario ROM linked: Rowf comes from Toad Town to the Star Haven corner of "
                          "Rogueport's plaza with Paper Mario badges TTYD hasn't got: Dizzy Stomp, Mega Jump, Mega "
                          "Smash, Power Quake, Mega Quake, Triple Dip, Damage Dodge, Peekaboo, Pay-Off and Attack FX "
                          "A to E, with their names, descriptions and icons from your ROM; with Spin Dash "
                          "on, Speedy Spin, Spin Attack and Dizzy Attack too. Online only when every player has a ROM "
                          "linked.",
                          PORT_SETTING_CHANGES_PLAY, "pm64_badges",
                          "paper mario 64 pm64 n64 badges rowf merchant dizzy stomp peekaboo pay-off attack fx speedy "
                          "spin");
    portSettingsDeclare("pm64_recipes", 0, 0, 1);
    portSettingsAddToggle("Enhancements", "Tayce T.'s recipes",
                          "With your Paper Mario ROM linked: Zess T. cooks Paper Mario's dishes from its recipes "
                          "too: Fried Shroom, Hot Shroom, Yummy Meal, Deluxe Feast, Kooky Cookie, Super Soda and "
                          "more, with their names, descriptions, icons and effects from your ROM. Rowf (Star Haven "
                          "corner, Rogueport's plaza) sells the Paper Mario ingredients they need. In the Start "
                          "menu's recipe book. Online only when every player has a ROM linked.",
                          PORT_SETTING_CHANGES_PLAY, "pm64_recipes",
                          "paper mario 64 pm64 n64 tayce cooking recipes zess dishes food rowf ingredients");
    portSettingsDeclare("pm64_star_spirits", 1, 0, 1);
    portSettingsAddToggle("Cosmetics", "Paper Mario 64 Star Spirits",
                          "With your Paper Mario ROM linked: while Mario does a Special move, one of the seven Star "
                          "Spirits looks on from the top of the screen, drawn from your ROM.",
                          0, "pm64_star_spirits", "paper mario 64 pm64 star spirits eldstar special move cameo");
    // the Star Spirits' powers as Specials (port/include/port/pm64_spirits.h, pm64_spirits_pc.c's declaration too)
    portSettingsDeclare("pm64_spirit_moves", 1, 0, 1);
    portSettingsAddToggle("Enhancements", "Star Spirit moves",
                          "With your Paper Mario ROM linked: each Crystal Star also brings a Star Spirit's power as a "
                          "Special move, paid with Star Power: Refresh, Lullaby, Star Storm, Chill Out, Smooch, Time "
                          "Out and Up & Away. Not online or in versus fights.",
                          PORT_SETTING_CHANGES_PLAY, "pm64_spirit_moves",
                          "paper mario 64 pm64 star spirits special moves powers refresh lullaby star storm chill out "
                          "smooch time out up and away eldstar mamar skolar muskular misstar klevar kalmar");
    // the Star Beam (port/include/port/pm64_spirits.h, pm64_spirits_pc.c's declaration too)
    portSettingsDeclare("pm64_star_beam", 1, 0, 1);
    portSettingsAddToggle("Enhancements", "Star Beam",
                          "With your Paper Mario ROM linked: once Mario has all seven Crystal Stars, the Star Spirits "
                          "give him Paper Mario's Star Beam, the last of his Specials. It costs no Star Power and does "
                          "no damage: it ends every enemy's boosts (Attack and Defense Up, Charge, Dodgy and the "
                          "rest) and breaks Sir Grodus's barrier. Against Paper Mario's Bowser it becomes the Peach "
                          "Beam. Works online; not in versus fights.",
                          PORT_SETTING_CHANGES_PLAY, "pm64_star_beam",
                          "paper mario 64 pm64 star beam peach beam star spirits special buffs barrier bowser twink");
    portSettingsSetInside("Star Beam", "Star Spirit moves"); // (the Spirits' Specials' panel)
    portSettingsDeclare("pm64_paper_look", 0, 0, 1); // pm64_partner_pc.c's drawSpriteTint, pm64_pc.c's paper texture
    portSettingsAddToggle("Cosmetics", "TTYD look",
                          "Draws the Paper Mario 64 partners as Thousand-Year Door paper models. Off: their own "
                          "sprites.",
                          0, "pm64_paper_look", "paper mario 64 pm64 partners paper look cut-out outline style 58");
    // (ballot #76: pm64_pc.c's portPm64RasterDrawTex; the partners' sprites with the TTYD look off, the enemies' and
    // bosses' always)
    static constexpr const char* kSprites[] = {"Sharp pixels", "Smooth"};
    portSettingsDeclare("pm64_sprite_smooth", 0, 0, 1);
    portSettingsAddChoice("Cosmetics", "Sprites",
                          "How the Paper Mario 64 partners (with the TTYD look off), enemies and bosses are drawn: "
                          "Sharp pixels, as the N64 game's art; or Smooth, each pixel step rounded off.",
                          0, "pm64_sprite_smooth", kSprites, 2,
                          "paper mario 64 pm64 sprites pixel art smooth sharp nearest filtering blurry crisp");
    portSettingsDeclare("pm64_sfx", 1, 0, 1); // port/include/port/pm64_sfx.h
    portSettingsDeclare("pm64_sfx_general", 0, 0, 1); // port/include/port/pm64_sfx.h
    portSettingsDeclare("pm64_sfx_jump", 2, 0, 2);    // port/include/port/pm64_sfx.h
    portSettingsAddSection("Enhancements", "Tattle Log: Paper Mario 64", nullptr, 0, tattleSection,
                           "paper mario 64 pm64 tattle log enemies goombario");
    portSettingsAddSection("Enhancements", "Paper Mario 64 bosses: list", nullptr, PORT_SETTING_CHANGES_PLAY,
                           bossListSection,
                           "paper mario 64 pm64 bosses list fight jr troopa koopa bros tubba bowser star partners");
    portPauseAddForm(&kListForm);
    portSettingsDeclare("pm64_boss_scale", 1, 0, 1); // (modes_aurora.c, pm64_bosses_aurora.c)
    portSettingsAddChoiceOf("Enhancements", "Paper Mario 64 bosses",
                            "With your Paper Mario ROM linked: Jr. Troopa, the Koopa Bros., Tutankoopa, Tubba Blubba, "
                            "General Guy, Lava Piranha, Huff N. Puff, the Crystal King, Kammy Koopa and Bowser, drawn "
                            "from your ROM, end the boss rush and can be fought any time in Boss refights, each to "
                            "its own battle theme and matched to Mario's level. Where they wait as the story "
                            "reaches them: Rogueport, or the chapter they belong to (a Shine Sprite when beaten "
                            "there). Beaten ones wait in Star Haven to refight. Not online.",
                            PORT_SETTING_CHANGES_PLAY, "pm64_bosses_where", bossesGet, bossesSet, kBossWhere, 4,
                            "paper mario 64 pm64 n64 bosses boss rush refight story rogueport chapters star haven "
                            "memories jr troopa bowser crystal king music level");
    portSettingsAddChoiceOf("Enhancements", "Paper Mario 64 enemies",
                            "With your Paper Mario ROM linked: Paper Mario's own enemies in every battle mode (the "
                            "Pit, Master Quest, the boss rush, the Glitz Pit, the Paper Tower, the raid, the dojo, "
                            "versus, the card duel and the dungeon master's), their HP and attack growing with the "
                            "mode. In the story too: in Bowser's places, or in every area they fit, wandering the "
                            "field and fighting as strong as the chapter. Bosses and scripted fights stay as they "
                            "are. Not online.",
                            PORT_SETTING_CHANGES_PLAY, "pm64_enemies_where", foesGet, foesSet, kFoesWhere, 4,
                            "paper mario 64 pm64 n64 enemies modes pit master quest boss rush tower raid dojo versus "
                            "cards dungeon master story fights field bowser palace goomba koopa");
    portSettingsSetInside("Enemies in the modes: how many", "Paper Mario 64 enemies"); // (in its panel: owner)
    portSettingsAddChoiceOf("Audio", "PM64 sounds",
                            "With your Paper Mario ROM linked, its sounds read from your ROM. Its characters: the "
                            "Paper Mario partners and enemies, the Star Spirits and the Star Haven corner. "
                            "Everywhere: Mario's jump and hammer, coins, hearts, items and the menus' cursor too. "
                            "PM64 jump and hammer, in its panel, picks Mario's jump and hammer on their own. Only "
                            "you hear it.",
                            0, "pm64_sounds", soundsGet, soundsSet, kSounds, 3,
                            "paper mario 64 pm64 n64 sound effects sfx partners goombario kooper jump hammer coin "
                            "menu");
    portSettingsAddChoiceOf("Audio", "PM64 jump and hammer",
                            "With your Paper Mario ROM linked: Mario's jumps and hammer swings sound as in Paper "
                            "Mario, whatever PM64 sounds is set to. On when Everywhere is picked. Only you hear it.",
                            0, "pm64_jump_hammer", jumpGet, jumpSet, kOnOff, 2,
                            "paper mario 64 pm64 n64 sound effects sfx mario jump hammer swing only");
    portSettingsSetInside("PM64 jump and hammer", "PM64 sounds"); // (its panel: one row on the Audio page)
    portSettingsSetInside("Tattle Log: Paper Cut", "Tattle Log: Paper Mario 64"); // (one panel, two pages)
  }
} sPm64Media;

} // namespace
