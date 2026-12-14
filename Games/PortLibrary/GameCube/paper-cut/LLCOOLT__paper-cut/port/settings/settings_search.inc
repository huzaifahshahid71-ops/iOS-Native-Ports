// The Start menu's own search (Settings Plan 2, G1; port/include/port/settings_search.h): included at the end of
// settings_ui.cpp, so it sees the full page's items and its search's matching (names, notes, keywords, the old
// places' names). Every Start menu row whose setting matches the words, from every tab in order, each under its
// page's name (group: where Go there goes). The Experimental switches' own tab is left out (each switch is found
// on its feature's page); a setting listed in two places, once.
extern "C" int portSettingsSearchRows(const char* query, PortSettingsPageRow* out, int max) {
  int n = 0;
  if (query == nullptr || query[0] == '\0' || out == nullptr) {
    return 0;
  }
  place();
  const std::vector<const Item*> items = allItems();
  // (each row's setting looked up, by its tab and label, else by its label alone, the first of each as a walk of
  // every setting per row found it: that walk made Done on the search's keyboard drop a frame)
  std::unordered_map<std::string, const Item*> byTabLabel, byLabel;
  for (const Item* it : items) {
    if (it->label == nullptr) {
      continue;
    }
    if (it->tab != nullptr) {
      byTabLabel.emplace(std::string(it->tab) + '\x1F' + it->label, it);
    }
    byLabel.emplace(it->label, it);
  }
  std::vector<std::string> seen;
  for (const std::string& tab : allTabs()) {
    if (tab == PORT_EXPERIMENTAL_TAB) {
      continue;
    }
    for (PortSettingsPageRow r : pageRows(tab, true)) {
      if (r.c.label == nullptr || r.c.tab == nullptr) {
        continue;
      }
      const Item* found = nullptr;
      const auto tabbed = byTabLabel.find(std::string(r.c.tab) + '\x1F' + r.c.label); // (the setting on this page)
      if (tabbed != byTabLabel.end()) {
        found = tabbed->second;
      } else { // (a built-in row placed elsewhere: by its label alone)
        const auto named = byLabel.find(r.c.label);
        found = named != byLabel.end() ? named->second : nullptr;
      }
      const bool hit = found != nullptr ? matches(*found, query) : false;
      if (!hit) {
        continue;
      }
      const std::string key = r.c.label;
      if (std::find(seen.begin(), seen.end(), key) != seen.end()) {
        continue;
      }
      seen.push_back(key);
      r.group = r.c.tab; // (the page it is on: its heading on the results page, and where Go there goes)
      if (n < max) {
        out[n++] = r;
      }
    }
  }
  return n;
}
