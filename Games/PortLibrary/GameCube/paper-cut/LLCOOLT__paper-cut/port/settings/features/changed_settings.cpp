// Show what I changed (port/include/port/changed_settings.h): which settings are off their defaults, the
// Changed settings row (General > Your settings) that lists them with a Reset each, and the search's "changed".
#include "port/changed_settings.h"
#include "port/discover.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/settings_search.h"
#include "port/soft_crash.h" // (portSettingsFieldValue)
#include "port/tr.h"

#include <imgui.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {

constexpr const char* kLabel = "Changed settings";
constexpr const char* kNote =
    "Settings you've changed from their defaults, each with a Reset. A dot marks them on their pages.";
constexpr const char* kRowNote = "Not at its default: {A} puts it back.";
constexpr const char* kDone = "Back to its default.";

struct Entry {
  const int* value;
  std::string key;
  int def;
};

std::mutex sMutex; // (the full page and the game's frame both ask)
std::vector<Entry> sTable;
int sTableFor = -1; // the declared settings' count it was made for

// every setting's value address, key and default, sorted by address; made again as settings are declared
void make() {
  const int count = portSettingsExtraCount();
  if (count == sTableFor) {
    return;
  }
  sTableFor = count;
  sTable.clear();
  int v = 0;
  for (int i = 0;; i++) {
    const char* key = portSettingsFieldAt(i, &v);
    if (key == nullptr) {
      break;
    }
    int def = 0;
    const int* at = key[0] != '\0' ? portSettingsFieldValue(key) : nullptr;
    if (at != nullptr && portSettingsDefault(key, &def)) {
      sTable.push_back(Entry{at, key, def});
    }
  }
  for (int i = 0; i < count; i++) {
    const char* key = portSettingsExtraAt(i, &v);
    int def = 0;
    const int* at = key != nullptr ? portSettingsFind(key) : nullptr;
    if (at != nullptr && portSettingsDefault(key, &def)) {
      sTable.push_back(Entry{at, key, def});
    }
  }
  std::sort(sTable.begin(), sTable.end(), [](const Entry& a, const Entry& b) { return a.value < b.value; });
}

const Entry* lookup(const int* value) {
  if (value == nullptr) {
    return nullptr;
  }
  make();
  const auto it = std::lower_bound(sTable.begin(), sTable.end(), value,
                                   [](const Entry& e, const int* v) { return e.value < v; });
  return it != sTable.end() && it->value == value ? &*it : nullptr;
}

// --- the Start menu's page: each changed setting a row, A twice puts it back ---

std::vector<int*> sRowValues; // the rows' values, by id (made with the rows each frame)

int changedControls(PortSettingsControl* out, int max) {
  // (every row listed again only when a value or a row's shown-now changed: the list is asked each frame)
  static std::mutex sListMutex;
  static PortSettingsControl all[1024];
  static int n = 0;
  static unsigned sSig = 0;
  static bool sMade = false;
  std::lock_guard<std::mutex> lock(sListMutex);
  const unsigned sig = portSettingsShownHash(portSettingsValuesHash(2166136261u));
  if (!sMade || sig != sSig) {
    sMade = true;
    sSig = sig;
    n = portSettingsControls(all, 1024);
  }
  int count = 0;
  for (int i = 0; i < n && count < max; i++) {
    if (all[i].value == nullptr || all[i].label == nullptr || !portSettingChanged(all[i].value)) {
      continue;
    }
    bool seen = false; // (a setting shown in two places: once)
    for (int k = 0; k < count && !seen; k++) {
      seen = out[k].value == all[i].value;
    }
    if (!seen) {
      out[count++] = all[i];
    }
  }
  return count;
}

int formRows(PortPauseRow* out, int max) {
  static PortSettingsControl changed[256];
  const int n = changedControls(changed, std::min(max, 256));
  sRowValues.clear();
  for (int i = 0; i < n; i++) {
    const PortSettingsControl& c = changed[i];
    const int v = *c.value;
    PortPauseRow r = portPauseRow(c.label, kRowNote, nullptr, i, PORT_PAUSE_ROW_CONFIRM);
    if (c.kind == 0) {
      r.valueTr = v != 0 ? "On" : "Off";
    } else if (c.kind == 1 && c.choices != nullptr && v >= 0 && v < c.count) {
      r.valueTr = c.choices[v];
    } else {
      std::snprintf(r.value, sizeof(r.value), c.format != nullptr ? c.format : "%d", v);
    }
    out[i] = r;
    sRowValues.push_back(c.value);
  }
  if (n == 0 && max > 0) {
    out[0] = portPauseRow("Nothing changed", "Every setting is at its default.", nullptr, -1, PORT_PAUSE_ROW_DIM);
    return 1;
  }
  return n;
}

const char* formAct(int id, int dir) {
  if (id < 0) {
    return "Every setting is at its default.";
  }
  if (dir != 0 || id >= static_cast<int>(sRowValues.size())) {
    return nullptr;
  }
  return portSettingReset(sRowValues[static_cast<size_t>(id)]) ? kDone : nullptr;
}

// (the settings are this player's own: online and in replays the Start menu shows one dimmed row instead)
const PortPauseForm kForm = {"General", kLabel, formRows, formAct, PORT_PAUSE_FORM_OWN};

// the full page's and the launcher's: Show them, the search for "changed" (each row there has its Reset)
void section(int inGame) {
  (void)inGame;
  static PortSettingsControl changed[256];
  if (changedControls(changed, 256) == 0) {
    ImGui::TextDisabled("%s", portTr("Every setting is at its default."));
    return;
  }
  if (ImGui::SmallButton(portTrLabel("Show them##changed"))) {
    portSettingsShowSearch("changed");
  }
}

const bool sAdded = [] {
  portSettingsAddSection("General", kLabel, kNote, 0, section,
                         "changed settings default reset modified different why plays differently");
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace

extern "C" int portSettingChanged(const int* value) {
  std::lock_guard<std::mutex> lock(sMutex);
  const Entry* e = lookup(value);
  return e != nullptr && *value != e->def;
}

extern "C" const char* portSettingKeyOf(const int* value) {
  std::lock_guard<std::mutex> lock(sMutex);
  const Entry* e = lookup(value);
  return e != nullptr ? e->key.c_str() : nullptr;
}

extern "C" int portSettingReset(int* value) {
  int def = 0;
  std::string key;
  {
    std::lock_guard<std::mutex> lock(sMutex);
    const Entry* e = lookup(value);
    if (e == nullptr) {
      return 0;
    }
    def = e->def;
    key = e->key;
  }
  std::printf("[changed] reset %s: %d -> %d\n", key.c_str(), *value, def);
  std::fflush(stdout);
  *value = def;
  portSettingsApply();
  portSettingsSave();
  portDiscoverUsed("changed_settings");
  return 1;
}

extern "C" int portSettingsChangedQuery(const char* query) {
  if (query == nullptr) {
    return 0;
  }
  std::string q(query);
  while (!q.empty() && q.back() == ' ') {
    q.pop_back();
  }
  size_t at = q.find_first_not_of(' ');
  q = at == std::string::npos ? std::string() : q.substr(at);
  if (q.empty()) {
    return 0;
  }
  const auto same = [](const std::string& a, const char* b) {
    if (b == nullptr || a.size() != std::strlen(b)) {
      return false;
    }
    for (size_t i = 0; i < a.size(); i++) {
      if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i]))) {
        return false;
      }
    }
    return true;
  };
  return same(q, "changed") || same(q, portTr("changed"));
}
