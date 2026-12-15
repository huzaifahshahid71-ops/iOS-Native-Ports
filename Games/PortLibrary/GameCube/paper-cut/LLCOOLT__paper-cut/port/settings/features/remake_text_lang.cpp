// Language > Text from the remake (port/include/port/remake_text_lang.h; GitHub #73).
// Off by default; greyed until a remake is linked (Your games > Link the remake).
#include "port/remake_text_lang.h"
#include "port/mod_host.h"
#include "port/mods.h"
#include "port/postgame_extra.h"
#include "port/remake_names.h"
#include "port/remake_text.h"
#include "port/remake_vivian.h"
#include "port/settings.h"
#include "port/tr.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

constexpr int kTextSize = 2048;
constexpr int kSpeechCols = 28;
constexpr int kSpeechLines = 3;

int* sOn;
int sActiveLang = -1;
std::unordered_set<std::string> sMissed;
std::vector<std::string> sSetTags;

struct TagState {
  int dynamic = 0;
};

int remakeTag(void* user, int close, int group, int type, const unsigned char* params, int size, char* out,
              size_t outSize) {
  auto* st = static_cast<TagState*>(user);
  if (close) {
    return 0;
  }
  if (group == 1 && type == 0 && size >= 4) {
    const unsigned ms = params[0] | (params[1] << 8) | (params[2] << 16) | (static_cast<unsigned>(params[3]) << 24);
    return std::snprintf(out, outSize, "<wait %u>", ms);
  }
  if (group == 1 && type == 5) {
    return std::snprintf(out, outSize, "<k>");
  }
  if (group == 0 && type == 4) {
    return std::snprintf(out, outSize, "<p>");
  }
  if (group == 3 && type == 7 && size >= 4) {
    float scale = 1.0f;
    std::memcpy(&scale, params, 4);
    if (scale > 1.01f && !st->dynamic) {
      st->dynamic = 1;
      return std::snprintf(out, outSize, "<dynamic 3>");
    }
    if (scale <= 1.01f && st->dynamic) {
      st->dynamic = 0;
      return std::snprintf(out, outSize, "</dynamic>");
    }
    return 0;
  }
  return 0;
}

// speech: a message window's text (msgdrv.c: its key waits and pages), whose X the game writes "0.5 -20 35 -10";
// the menus' (fontmgr.c) "0.45 0 3 2" drew in a bubble a line low, over the next line's words
void tidy(const char* in, char* out, size_t size, bool cjk, bool speech) {
  const char* icon = speech ? "<icon PAD_X_ON 0.5 -20 35 -10>" : "<icon PAD_X_ON 0.45 0 3 2>";
  const size_t iconLen = std::strlen(icon);
  size_t n = 0;
  for (const auto* p = reinterpret_cast<const unsigned char*>(in); *p != '\0' && n + iconLen + 1 < size;) {
    if (p[0] == 0xEE && p[1] == 0x83 && p[2] == 0xA2) {
      std::memcpy(out + n, icon, iconLen);
      n += iconLen;
      p += 3;
      continue;
    }
    if ((p[0] == 0xEE || (p[0] == 0xEF && p[1] < 0xA4)) && p[1] >= 0x80 && p[2] >= 0x80) {
      p += 3;
      continue;
    }
    if (*p == '\n') {
      p++;
      if (!cjk && n > 0 && out[n - 1] != ' ') {
        out[n++] = ' ';
      }
      continue;
    }
    if (*p == ' ' && n > 0 && out[n - 1] == ' ') {
      p++;
      continue;
    }
    out[n++] = static_cast<char>(*p++);
  }
  while (n > 0 && out[n - 1] == ' ') {
    n--;
  }
  out[n] = '\0';
}

std::string speechPages(const char* text) {
  std::string out;
  const char* p = text;
  while (*p != '\0') {
    const char* brk = std::strstr(p, "<p>");
    const size_t len = brk != nullptr ? static_cast<size_t>(brk - p) : std::strlen(p);
    std::string seg(p, len);
    p = brk != nullptr ? brk + 3 : p + len;
    while (seg.size() >= 3 && seg.compare(seg.size() - 3, 3, "<k>") == 0) {
      seg.resize(seg.size() - 3);
    }
    if (seg.empty()) {
      continue;
    }
    const char* laid = portGameLayout(seg.c_str(), kSpeechCols, 0);
    std::vector<std::string> lines;
    const char* ls = laid;
    while (*ls != '\0') {
      const char* nl = std::strchr(ls, '\n');
      const size_t ll = nl != nullptr ? static_cast<size_t>(nl - ls) : std::strlen(ls);
      if (ll > 0) {
        lines.emplace_back(ls, ll);
      }
      ls = nl != nullptr ? nl + 1 : ls + ll;
    }
    if (lines.empty()) {
      continue;
    }
    const int count = static_cast<int>(lines.size());
    const int pages = (count + kSpeechLines - 1) / kSpeechLines;
    const int base = count / pages;
    const int extra = count % pages;
    int k = 0;
    for (int i = 0; i < pages; i++) {
      const int take = base + (i < extra ? 1 : 0);
      if (!out.empty()) {
        out += "\n<p>\n";
      }
      for (int j = 0; j < take && k < count; j++, k++) {
        if (j > 0) {
          out += '\n';
        }
        out += lines[k];
      }
      out += "\n<k>";
    }
  }
  return out;
}

void clearCached() {
  for (const std::string& tag : sSetTags) {
    portModsSetMessage(tag.c_str(), nullptr);
  }
  sSetTags.clear();
  sMissed.clear();
  sActiveLang = -1;
}

const bool sAdded = [] {
  sOn = portSettingsDeclare(PORT_REMAKE_TEXT_LANG_KEY, 0, 0, 1);
  portSettingsAddToggle("Language", "Text from the remake",
                        "Shows the game's dialogue and text from your own linked Switch remake, in the game's "
                        "text language. Needs your remake linked under Your games.",
                        0, PORT_REMAKE_TEXT_LANG_KEY, "remake text language msbt dialogue switch translation");
  portSettingsSetShown(PORT_REMAKE_TEXT_LANG_KEY, portRemakeVivianLinked);
  return true;
}();

} // namespace

extern "C" const char* portRemakeTextLangWhyLocked(const int* value) {
  if (value != nullptr && value == portSettingsFind(PORT_REMAKE_TEXT_LANG_KEY) && !portRemakeVivianLinked()) {
    return "Needs your own remake: link it under Your games.";
  }
  return nullptr;
}

extern "C" const char* portRemakeTextLangMsg(const char* tag, const char* langDir, int lang) {
  if (tag == nullptr || sOn == nullptr || *sOn == 0 || !portRemakeVivianLinked() || !rtNamesReady()) {
    if (!sSetTags.empty() || !sMissed.empty()) {
      clearCached();
    }
    return nullptr;
  }
  if (portRemakeTextLangFolder(lang) == nullptr) {
    if (!sSetTags.empty() || !sMissed.empty()) {
      clearCached();
    }
    return nullptr;
  }
  if (sActiveLang != lang) {
    clearCached();
    sActiveLang = lang;
  }
  if (sMissed.count(tag)) {
    return nullptr;
  }
  char raw[kTextSize];
  TagState st;
  const int n = portRemakeTextGetEx(lang, nullptr, tag, PORT_REMAKE_TAGS_DROP, remakeTag, &st, raw, sizeof(raw) - 16);
  if (n <= 0 || n >= static_cast<int>(sizeof(raw) - 16)) {
    sMissed.emplace(tag);
    return nullptr;
  }
  if (st.dynamic) {
    std::strcat(raw, "</dynamic>");
  }
  char tidied[kTextSize];
  const bool cjk =
      lang == PORT_REMAKE_LANG_JA || lang == PORT_REMAKE_LANG_ZH_CN || lang == PORT_REMAKE_LANG_ZH_TW;
  const bool speech = std::strstr(raw, "<p>") != nullptr || std::strstr(raw, "<k>") != nullptr;
  tidy(raw, tidied, sizeof(tidied), cjk, speech);
  if (tidied[0] == '\0') {
    sMissed.emplace(tag);
    return nullptr;
  }
  std::string formatted;
  if (std::strstr(tidied, "<p>") != nullptr || std::strstr(tidied, "<k>") != nullptr) {
    formatted = speechPages(tidied);
  } else {
    formatted = tidied;
  }
  if (portModsSetMessage(tag, formatted.c_str())) {
    sSetTags.emplace_back(tag);
    return portModMsgSearch(tag, langDir);
  }
  sMissed.emplace(tag);
  return nullptr;
}
