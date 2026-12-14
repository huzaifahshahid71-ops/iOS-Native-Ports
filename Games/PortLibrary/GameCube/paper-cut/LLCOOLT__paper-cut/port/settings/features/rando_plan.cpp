// Plan your own randomizer (Experimental: lab "rando_plan"; port/archipelago/rando_gen.h's plans): the player
// picks where some items go, and the built-in randomizer shuffles everything else around them by the same logic,
// so the game can still be finished (a plan it can't finish with is refused, and says why).
//
// Randomizer > Plan your own, after the built-in randomizer: a place (searched by name, or by region) and an item
// (from the items the shuffle has), Place it; the planned places, each with Remove; Check the plan; Copy the plan
// code (the seed's permalink, a |, then the plan: someone else pastes it and plays the same game); Paste a plan
// code; Clear the plan. The plan is kept on this device by its id (<user>/randomizer/plans/<id>.txt) and the seed
// names it ("<seed>~<id>"), so an open-world file, the tracker, a session or a replay carry it with the seed.
#include "port/labs.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../../archipelago/rando_gen.h"
#include "../../archipelago/ttyd_rando.h"
#include "../settings_ui.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace {

constexpr const char* kTab = "Randomizer";

bool on() { return portLabOn("rando_plan") != 0; }

using portui::hint;

// what can be planned with the settings now, made again when the settings change (it runs the generator once)
std::vector<ttyd_rando::Plannable> sPlaces;
std::string sPlacesWhy;
std::string sPlacesKey;
std::string sSearch;
int sRegion = -1;
int64_t sPlace;
int64_t sItem;
std::string sSaid;

std::string keyOf(const PortRandoSettings& s) {
  // the settings that change which places take part: all of them but the seed's plan (cheap enough, as text)
  PortRandoSettings c = s;
  std::memset(c.seed, 0, sizeof(c.seed));
  return std::string(reinterpret_cast<const char*>(&c), sizeof(c)) + ttyd_rando::planSeedBase(s.seed);
}

void refresh(const PortRandoSettings& s) {
  const std::string key = keyOf(s);
  if (key == sPlacesKey) return;
  sPlacesKey = key;
  sPlacesWhy.clear();
  sPlaces = portRandoPlannable(&sPlacesWhy);
  std::sort(sPlaces.begin(), sPlaces.end(), [](const ttyd_rando::Plannable& a, const ttyd_rando::Plannable& b) {
    return a.region != b.region ? a.region < b.region : a.name < b.name;
  });
}

bool lowerHas(const std::string& text, const std::string& part) {
  if (part.empty()) return true;
  auto low = [](std::string t) {
    for (char& c : t) c = char(std::tolower(static_cast<unsigned char>(c)));
    return t;
  };
  return low(text).find(low(part)) != std::string::npos;
}

std::string itemLabel(int64_t item) { return portTr(ttyd_rando::itemName(item)); }

void setPlan(const ttyd_rando::Plan& plan) {
  if (const char* why = portRandoSetPlan(plan)) {
    sSaid = portTr(why);
  }
}

void section(int inGame) {
  if (!on()) return;
  PortRandoSettings* s = portRandoSettings(portSettingsUserPath());
  // tests: $TTYD_RANDO_PLAN=<a plan's text, "<location>.<item>,..." in base 36> made the settings' plan, or a plan
  // code (one with a |) pasted, when the page first draws
  static bool sTest;
  if (!sTest && s != nullptr) {
    sTest = true;
    if (const char* t = SDL_getenv("TTYD_RANDO_PLAN"); t != nullptr && t[0] != '\0') {
      ttyd_rando::Plan p;
      const char* why = std::strchr(t, '|') != nullptr ? portRandoApplyPlanCode(t)
                        : ttyd_rando::planFromText(t, p) && !p.empty() ? portRandoSetPlan(p)
                                                                       : "not a plan";
      std::printf("[rando] plan from the test: %s\n", why != nullptr ? why : "in place");
      if (why == nullptr) {
        std::printf("[rando] plan check: %s\n", portRandoCheck());
      }
      std::fflush(stdout);
    }
  }
  const bool shared = portRandoShared() != 0;
  hint("Pick where some items go yourself; the randomizer shuffles the rest around them and checks the game can "
       "still be finished.");
  if (s == nullptr) return;
  if (!s->enabled) {
    hint("Turn on the built-in randomizer first.");
    return;
  }
  refresh(*s);
  ttyd_rando::Plan plan;
  portRandoPlanOf(plan);

  ImGui::BeginDisabled(shared);
  if (sPlaces.empty()) {
    ImGui::TextWrapped("%s", sPlacesWhy.empty() ? portTr("Nothing to plan with these settings.")
                                                : portTrf("These settings don't make a game: %s",
                                                          portTr(sPlacesWhy.c_str())));
  } else {
    // the place: a search, a region, then the list
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%s", sSearch.c_str());
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 12.f);
    if (ImGui::InputTextWithHint(portTrLabel("##planfind"), portTr("Find a place"), buf, sizeof(buf))) {
      sSearch = buf;
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10.f);
    if (ImGui::BeginCombo(portTrLabel("Region##plan"),
                          sRegion < 0 ? portTr("Everywhere") : portTr(ttyd_rando::regionName(sRegion)))) {
      if (ImGui::Selectable(portTr("Everywhere"), sRegion < 0)) sRegion = -1;
      int last = -2;
      for (const ttyd_rando::Plannable& p : sPlaces) {
        if (p.region == last) continue;
        last = p.region;
        ImGui::PushID(p.region);
        if (ImGui::Selectable(portTr(ttyd_rando::regionName(p.region)), sRegion == p.region)) sRegion = p.region;
        ImGui::PopID();
      }
      ImGui::EndCombo();
    }
    auto planned = [&](int64_t location) {
      for (const auto& e : plan)
        if (e.first == location) return true;
      return false;
    };
    const ttyd_rando::Plannable* picked = nullptr;
    for (const ttyd_rando::Plannable& p : sPlaces)
      if (p.location == sPlace) picked = &p;
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 22.f);
    if (ImGui::BeginCombo(portTrLabel("Location##plan"),
                          picked != nullptr ? portTr(picked->name.c_str()) : portTr("Pick a place"))) {
      for (const ttyd_rando::Plannable& p : sPlaces) {
        if ((sRegion >= 0 && p.region != sRegion) || !lowerHas(portTr(p.name.c_str()), sSearch)) continue;
        std::string label = portTr(p.name.c_str());
        if (planned(p.location)) label += std::string(" · ") + portTr("planned");
        label += "##" + std::to_string(p.location);
        if (ImGui::Selectable(label.c_str(), p.location == sPlace)) sPlace = p.location;
      }
      ImGui::EndCombo();
    }
    if (picked != nullptr) {
      ImGui::SameLine();
      ImGui::TextDisabled(portTr("(the game's own: %s)"), itemLabel(picked->vanilla).c_str());
    }

    // the item: the items the shuffle has (each place's own), how many are left once the plan's are taken
    std::map<int64_t, int> left;
    for (const ttyd_rando::Plannable& p : sPlaces) left[p.vanilla]++;
    for (const auto& e : plan)
      if (left.count(e.second) != 0) left[e.second]--;
    std::vector<std::pair<std::string, int64_t>> items;
    for (const auto& [id, n] : left) items.push_back({itemLabel(id), id});
    std::sort(items.begin(), items.end());
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 22.f);
    if (ImGui::BeginCombo(portTrLabel("Item##plan"), sItem != 0 ? itemLabel(sItem).c_str() : portTr("Pick an item"))) {
      for (const auto& [name, id] : items) {
        char label[160];
        std::snprintf(label, sizeof(label), "%s (%d)##%lld", name.c_str(), left[id], static_cast<long long>(id));
        ImGui::BeginDisabled(left[id] <= 0);
        if (ImGui::Selectable(label, id == sItem)) sItem = id;
        ImGui::EndDisabled();
      }
      ImGui::EndCombo();
    }
    ImGui::BeginDisabled(picked == nullptr || sItem == 0 || left[sItem] <= 0);
    if (ImGui::Button(portTrLabel("Place it##plan"))) {
      ttyd_rando::Plan next;
      for (const auto& e : plan)
        if (e.first != sPlace) next.push_back(e);
      next.push_back({sPlace, sItem});
      setPlan(next);
      sSaid.clear();
      portRandoPlanOf(plan);
    }
    ImGui::EndDisabled();
  }

  // the plan itself
  if (plan.empty()) {
    hint("No places planned: the seed is shuffled as usual.");
  } else {
    ImGui::TextUnformatted(portTr("Planned:"));
    int remove = -1;
    for (size_t i = 0; i < plan.size(); i++) {
      ImGui::PushID(int(i));
      if (ImGui::SmallButton(portTrLabel("Remove"))) remove = int(i);
      ImGui::SameLine();
      ImGui::Text("%s: %s", portTr(ttyd_rando::placeName(plan[i].first).c_str()), itemLabel(plan[i].second).c_str());
      ImGui::PopID();
    }
    if (remove >= 0) {
      plan.erase(plan.begin() + remove);
      setPlan(plan);
    }
    if (ImGui::Button(portTrLabel("Check the plan"))) {
      sSaid = portRandoCheck();
    }
    ImGui::SameLine();
    if (ImGui::Button(portTrLabel("Copy the plan code"))) {
      SDL_SetClipboardText(portRandoPlanCode());
      sSaid = portTr("Copied. Whoever pastes it plays this same game.");
    }
    ImGui::SameLine();
    if (ImGui::Button(portTrLabel("Clear the plan"))) {
      setPlan({});
    }
    portui::notePlaceHere("Plan your own/Clear the plan");
  }
  if (ImGui::Button(portTrLabel("Paste a plan code"))) {
    char* text = SDL_GetClipboardText();
    const char* why = portRandoApplyPlanCode(text);
    SDL_free(text);
    sSaid = why != nullptr ? portTr(why) : portTr("Plan code put in place.");
  }
  ImGui::EndDisabled();
  if (shared) hint("The session's settings can't be changed here.");
  if (!sSaid.empty()) ImGui::TextWrapped("%s", sSaid.c_str());
  if (inGame) hint("Changes apply the next time the game starts.");
}

const bool sAdded = [] {
  portSettingsAddSection(kTab, "Plan your own", nullptr, PORT_SETTING_NEXT_START | PORT_SETTING_CHANGES_PLAY, section,
                         "plan your own randomizer place item location choose pick where plando plan code share seed");
  return true;
}();

} // namespace
