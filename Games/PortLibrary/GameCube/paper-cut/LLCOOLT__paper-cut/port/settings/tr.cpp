// The port's own menus in the player's language (port/include/port/tr.h): the
// tables from port/assets/lang (tools/port/gen_lang.py), the language packs
// from the mods folder (<user>/mods/<pack>/lang/, docs/LANGUAGE_PACKS.md), the
// menu language (Language > Menu language), and the lookups.
#include "port/file_pc.h"
#include "port/tr.h"
#include "port/dual_text.h" // portDualTextChoiceOff
#include "port/font_ext.h"  // the bundled fonts' letters in the game's windows
#include "port/button_markup.h"
#include "port/settings.h"
#include "port/mods.h" // portModsFolderOff: a pack turned off in the mod manager
#include "port/port_text.h"
#include "port/text_fit.h"
#include "port/translations.h"
#include "file_util.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

extern "C" void portPlayAsPronounTest(void); // luigi_pc.c
extern "C" const char* portTrUsSpelling(const char* english); // (below)

namespace {
// $TTYD_US_SPELLING_TEST (tests): the English shown in US spellings, words inside others and nouns left, and the
// settings still found by their keys (the British labels and ids: TTYD_PAUSE_ROW, settings.txt)
void usSpellingTest() {
  static const char* const kCases[][2] = {
      {"Colour-blind filter", "Color-blind filter"},
      {"Shifts the colours your eyes mix up", "Shifts the colors your eyes mix up"},
      {"Magnus's hits lower your defence!", "Magnus's hits lower your defense!"},
      {"The light's colour", "The light's color"},
      {"Centred, greyed out, COLOUR", "Centered, grayed out, COLOR"},
      {"Favourite partner", "Favorite partner"},
      {"Customise the theatre", "Customize the theater"},
      {"emphasis on a greyhound's recognisable armour", "emphasis on a greyhound's recognizable armor"},
      {"Cancelled. Organisation: %d", "Canceled. Organization: %d"},
      {"Paper Cut", "Paper Cut"},
  };
  int bad = 0;
  for (const auto& c : kCases) {
    const char* got = portTrUsSpelling(c[0]);
    if (std::strcmp(got, c[1]) != 0) {
      std::printf("[tr] us spelling: '%s' gave '%s', not '%s'\n", c[0], got, c[1]);
      bad++;
    }
  }
  for (const char* key : {"colorblind", "colorblind_strength", "menu_language"}) {
    if (portSettingsFind(key) == nullptr) {
      std::printf("[tr] us spelling: setting '%s' not found by its key\n", key);
      bad++;
    }
  }
  std::printf("[tr] us spelling: %s (%d cases)\n", bad == 0 ? "ok" : "FAIL", (int)(sizeof(kCases) / sizeof(kCases[0])));
  std::fflush(stdout);
}
} // namespace

namespace {

struct TrEntry {
  const char* en;
  const char* tr;
  const char* game;
};

struct TrJaFontChar {
  unsigned short cp, sjis; // a character of the JP release's font (gen_lang.py's JA_FONT) and its Shift-JIS
};

#include "lang_tables_gen.inc" // made at build time: tools/port/gen_lang.py (CMakeLists.txt)

struct Lang {
  const char* code;
  const TrEntry* table;
  size_t count;
};

const Lang kLangs[] = {
    {"en", nullptr, 0},           {"de", kTr_de, kTrCount_de}, {"fr", kTr_fr, kTrCount_fr},
    {"es", kTr_es, kTrCount_es}, {"it", kTr_it, kTrCount_it}, {"ja", kTr_ja, kTrCount_ja},
    {"pt-br", kTr_pt_br, kTrCount_pt_br},
    // 0.6.0: written in letters the disc's font hasn't (but Dutch): the bundled Noto fonts draw them, on the
    // settings page (portTrMergeFonts) and in the game's windows (port/include/port/font_ext.h)
    {"ru", kTr_ru, kTrCount_ru},  {"pl", kTr_pl, kTrCount_pl}, {"nl", kTr_nl, kTrCount_nl},
    {"zh-hans", kTr_zh_hans, kTrCount_zh_hans}, {"ko", kTr_ko, kTrCount_ko},
};
constexpr int kLangCount = 12;
constexpr int kJapanese = 5;
constexpr int kPortugueseBr = 6;
constexpr int kChineseHans = 10;
// the built-in languages' letters past Latin-1 (gen_lang.py), for the settings page's fonts; Japanese's are
// kTrJaGlyphs
const ImWchar* const kLangGlyphs[kLangCount] = {nullptr,          kTrGlyphs_de, kTrGlyphs_fr,      kTrGlyphs_es,
                                                kTrGlyphs_it,     nullptr,      kTrGlyphs_pt_br,   kTrGlyphs_ru,
                                                kTrGlyphs_pl,     kTrGlyphs_nl, kTrGlyphs_zh_hans, kTrGlyphs_ko};
// Paper Cut's own text in these is drawn whole in the bundled fonts in the game's windows (gen_lang.py's
// EXT_LANGS): never part in the disc's letters and part in Noto's
bool extScript(int lang) {
  return lang >= 0 && lang < kLangCount &&
         (std::strcmp(kLangs[lang].code, "ru") == 0 || std::strcmp(kLangs[lang].code, "pl") == 0 ||
          std::strcmp(kLangs[lang].code, "zh-hans") == 0 || std::strcmp(kLangs[lang].code, "ko") == 0);
}
// the built-in languages before Português do Brasil (0.6.0): a pack language chosen then was saved as the
// number pt-BR has now (remap moves it on, by its code; and on past the five languages that came after it)
constexpr int kLangCountBeforePtBr = 6;
constexpr int kMaxPackLangs = 32; // languages packs can add

// the choice's names: Auto, then each language in its own words, its own script (then the packs')
constexpr const char* kChoices[] = {"Auto",     "English",  "Deutsch", "Français", "Español",
                                    "Italiano", "日本語",   "Português (Brasil)",  "Русский", "Polski",
                                    "Nederlands", "简体中文", "한국어"};
static_assert(sizeof(kChoices) / sizeof(kChoices[0]) == 1 + kLangCount, "a name for every language");

int* sChoice;
int* sPackKey; // the pack language chosen, by its code's hash (packs are numbered by folder: this keeps the choice)

int* choice() {
  if (sChoice == nullptr) {
    sChoice = portSettingsDeclare("menu_language", 0, 0, kLangCount + kMaxPackLangs);
    sPackKey = portSettingsDeclare("menu_language_pack", 0, 0, 0x7FFFFFFF);
  }
  return sChoice;
}

int codeKey(const std::string& code) { // FNV-1a, 31 bits, never 0
  uint32_t h = 2166136261u;
  for (unsigned char c : code) {
    h = (h ^ c) * 16777619u;
  }
  return static_cast<int>(h & 0x7FFFFFFF) | 1;
}

// a string key found by a const char* without making a std::string
struct SvHash {
  using is_transparent = void;
  size_t operator()(std::string_view s) const { return std::hash<std::string_view>{}(s); }
};
using TextMap = std::unordered_map<std::string, std::string, SvHash, std::equal_to<>>;

// --- UTF-8 and the game's fonts ---

// the next code point of UTF-8 text (p moves past it)
unsigned nextChar(const unsigned char*& p) {
  unsigned cp = *p;
  int len = 1;
  if (cp >= 0xF0) {
    cp &= 0x07, len = 4;
  } else if (cp >= 0xE0) {
    cp &= 0x0F, len = 3;
  } else if (cp >= 0xC0) {
    cp &= 0x1F, len = 2;
  }
  p++;
  for (int k = 1; k < len && *p != '\0'; k++, p++) {
    cp = (cp << 6) | (*p & 0x3F);
  }
  return cp;
}

// The game's fonts have no '<' or '>' (a message tag's marks, in the US/EU font and the JP one): a tag
// ("<p>", "<col c00000ff>", "</col>", "<!STG1_07>": '<', not a space, and its '>' before another '<') is
// kept as it is; any other '<' or '>' (a menu path's "Settings > Audio", the ">>" button) is a stray mark, drawn as
// the font's look-alike: « » on the US and EU releases, ← → on the JP one (tools/port/gen_lang.py's
// fold_marks the same; tools/port/font_chars.py checks the port's text against the fonts).
// The length of the tag at p ('<'), 0 when it's a stray '<'
size_t tagLen(const unsigned char* p) {
  if (p[0] != '<' || p[1] == '\0' || p[1] == ' ' || p[1] == '\t' || p[1] == '\n' || p[1] == '\r' || p[1] == '<' ||
      p[1] == '>') {
    return 0;
  }
  for (size_t n = 1; p[n] != '\0'; n++) {
    if (p[n] == '>') {
      return n + 1;
    }
    if (p[n] == '<' || p[n] == '\n') {
      return 0;
    }
  }
  return 0;
}

// the Latin-1 letters the US and EU releases' font lacks (papermarioset_US/_EU.bfn's MAP1 blocks), as
// it can show them (gen_lang.py's LATIN_LACKS the same). Not Portuguese's ã õ Ã Õ: fontmgr.c makes them
// from the font's own n, ñ and the base letter (portTildeMake), so they're kept; nor the no-break space
// (French's before ? ! ; :), which fontmgr.c draws as its space, so a wrap never breaks there
const char* latinLack(unsigned cp) {
  switch (cp) {
    case 0xA2: return "c";
    case 0xA3: return "L";
    case 0xA5: return "Y";
    case 0xA6: return "|";
    case 0xA7: return "S";
    case 0xA8: return "\"";
    case 0xA9: return "(c)";
    case 0xAC: return "-";
    case 0xAD: return "";
    case 0xAE: return "(R)";
    case 0xAF: return "-";
    case 0xB0: return "\xBA"; // the degree sign: the ordinal's º (Italian's "50°")
    case 0xB1: return "+/-";
    case 0xB4: return "'";
    case 0xB5: return "u";
    case 0xB6: return "P";
    case 0xB7: return "-";
    case 0xB8: return ",";
    case 0xB9: return "1";
    case 0xC5: return "A";
    case 0xC6: return "AE";
    case 0xDD: return "Y";
    case 0xE5: return "a";
    case 0xE6: return "ae";
    case 0xF0: return "d";
    case 0xF7: return "/";
    case 0xF8: return "o";
    case 0xFD: return "y";
    case 0xFE: return "th";
    case 0xFF: return "y";
    default: return cp >= 0x7F && cp < 0xA0 ? "" : nullptr; // (control codes: none)
  }
}

// UTF-8 to the US and EU releases' Latin-1, or "" when a letter is outside it; what the font lacks as
// it can show it (above)
std::string latin1(const char* text) {
  std::string out;
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p != '\0';) {
    if (const size_t tag = tagLen(p); tag > 0) {
      out.append(reinterpret_cast<const char*>(p), tag);
      p += tag;
      continue;
    }
    if (*p == '<' || *p == '>') {
      out += static_cast<char>(*p == '<' ? 0xAB : 0xBB);
      p++;
      continue;
    }
    const unsigned cp = nextChar(p);
    if (const char* fold = cp <= 0xFF ? latinLack(cp) : nullptr; fold != nullptr) {
      out += fold;
    } else if (cp == 0x2026) { // the ellipsis: three dots
      out += "...";
    } else if (cp == 0x2013 || cp == 0x2014) {
      out += '-';
    } else if (cp == 0x2018 || cp == 0x2019 || cp == 0x201A) { // typographic quotes (gen_lang.py's LATIN_FOLD)
      out += '\'';
    } else if (cp == 0x201C || cp == 0x201D || cp == 0x201E) {
      out += '"';
    } else if (cp == 0x0152 || cp == 0x0153) { // the oe ligature
      out += cp == 0x0152 ? "OE" : "oe";
    } else if (cp > 0xFF) {
      return "";
    } else {
      out += static_cast<char>(cp);
    }
  }
  return out;
}

bool isJpRelease();

// UTF-8 to plain ASCII for the JP release's font (it has no accented letters): Latin letters
// without their accents (Francais, Espanol), any other letter a '?'. On the JP release, a stray '<' or
// '>' (tagLen) as its font's ← → (Shift-JIS) and \ ` (which it lacks too) as / '; elsewhere ( )
std::string asciiFold(const char* text) {
  static const char kFold[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYTsaaaaaaaceeeeiiiidnooooo/ouuuuyty"; // U+00C0..U+00FF
  const bool jp = isJpRelease();
  std::string out;
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p != '\0';) {
    if (const size_t tag = tagLen(p); tag > 0) {
      out.append(reinterpret_cast<const char*>(p), tag);
      p += tag;
      continue;
    }
    if (*p == '<' || *p == '>') {
      out += jp ? (*p == '<' ? "\x81\xA9" : "\x81\xA8") : (*p == '<' ? "(" : ")");
      p++;
      continue;
    }
    if (jp && (*p == '\\' || *p == '`')) {
      out += *p == '\\' ? '/' : '\'';
      p++;
      continue;
    }
    const unsigned cp = nextChar(p);
    if (cp < 0x80) {
      out += static_cast<char>(cp);
    } else if (cp == 0xA0) { // (French's no-break space: a space)
      out += ' ';
    } else if (cp == 0xDF) {
      out += "ss";
    } else if (cp >= 0xC0 && cp <= 0xFF) {
      out += kFold[cp - 0xC0];
    } else if (cp == 0x2026) {
      out += "...";
    } else if (cp == 0x2013 || cp == 0x2014) {
      out += '-';
    } else {
      out += '?';
    }
  }
  return out;
}

// UTF-8 to the JP release's Shift-JIS, its font's characters only
// (kTrJaFontMap, gen_lang.py's JA_FONT), or "" when one is missing. A message
// tag (<p>, <k>, <col ...>) and a line break are copied as they are: they aren't
// drawn as letters (gen_lang.py checks the same text with its tags left out); a
// stray '<' or '>' (tagLen) is the font's ← or →
static std::string jaFontForm(const char* text, bool loose);
std::string jaFont(const char* text) { return jaFontForm(text, false); }
// the same with a '?' for each letter the font lacks (the last resort: portTextForGame)
static std::string jaFontLoose(const char* text) { return jaFontForm(text, true); }

static std::string jaFontForm(const char* text, bool loose) {
  std::string out;
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p != '\0';) {
    if (const size_t tag = tagLen(p); tag > 0) {
      out.append(reinterpret_cast<const char*>(p), tag);
      p += tag;
      continue;
    }
    if (*p == '<' || *p == '>') {
      out += *p == '<' ? "\x81\xA9" : "\x81\xA8";
      p++;
      continue;
    }
    if (*p == '\n') {
      out += '\n';
      p++;
      continue;
    }
    const unsigned cp = nextChar(p);
    if (cp >= 0x20 && cp < 0x7F && std::strchr("<>\\`", static_cast<int>(cp)) == nullptr) {
      out += static_cast<char>(cp);
      continue;
    }
    const auto* end = kTrJaFontMap + sizeof(kTrJaFontMap) / sizeof(kTrJaFontMap[0]);
    const auto* it = std::lower_bound(kTrJaFontMap, end, cp, [](const TrJaFontChar& c, unsigned v) { return c.cp < v; });
    if (it == end || it->cp != cp) {
      if (loose) {
        out += '?';
        continue;
      }
      return "";
    }
    out += static_cast<char>(it->sjis >> 8);
    out += static_cast<char>(it->sjis & 0xFF);
  }
  return out;
}

bool isJpRelease() { return std::strcmp(PORT_GAME_ID, "G8MJ01") == 0; }

// the text in the game's encoding, or "" when the release's font can't show it
std::string gameForm(const char* text) { return isJpRelease() ? jaFont(text) : latin1(text); }

// The text whole in the bundled Noto fonts' letters (port/include/port/font_ext.h), for the game's windows: each
// character a two-byte code, but what isn't a letter drawn: a space, a line break, a message tag, a printf
// conversion (filled in later: "%d", "%-12s") and a button's {TOKEN} (port/include/port/button_markup.h) stay
// as they are. "" when a character can't be had (the fonts lack it, or every slot is used).
std::string extForm(const char* text) {
  std::string out;
  const unsigned char* p = reinterpret_cast<const unsigned char*>(text);
  while (*p != '\0') {
    if (const size_t tag = tagLen(p); tag > 0) {
      out.append(reinterpret_cast<const char*>(p), tag);
      p += tag;
      continue;
    }
    if (*p == ' ' || *p == '\n' || *p == '\t') {
      out += static_cast<char>(*p++);
      continue;
    }
    if (*p == '%') {
      const unsigned char* q = p + 1;
      while (*q != '\0' && std::strchr("0123456789.-+# 'hlLqjztI*$", *q) != nullptr) {
        q++;
      }
      if (*q != '\0' && (*q == '%' || std::strchr("diouxXeEfFgGaAcspn", *q) != nullptr)) {
        out.append(reinterpret_cast<const char*>(p), static_cast<size_t>(q + 1 - p));
        p = q + 1;
        continue;
      }
    }
    if (*p == '{') {
      const unsigned char* q = p + 1;
      while ((*q >= 'A' && *q <= 'Z') || (*q >= '0' && *q <= '9') || *q == '_' || *q == '-') {
        q++;
      }
      if (*q == '}' && q > p + 1) {
        out.append(reinterpret_cast<const char*>(p), static_cast<size_t>(q + 1 - p));
        p = q + 1;
        continue;
      }
    }
    const unsigned cp = nextChar(p);
    char code[2];
    if (!portFontExtEncode(cp, code)) {
      return "";
    }
    out.append(code, 2);
  }
  return out;
}

// a character past Latin-1 in the text (outside its tags)
bool pastLatin1(const char* text) {
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p != '\0';) {
    if (nextChar(p) > 0xFF) {
      return true;
    }
  }
  return false;
}

// --- The file format (tools/port/gen_lang.py's read(), the same rules) ---
// UTF-8 (a BOM is skipped); lines end in \n, \r\n or \r; a line starting with
// '#' is a comment, dropped first; then an English line, its translation on
// the next one, and blank lines between; \n inside a line is a line break.
// gen_lang.py stops on an English line with no translation after it; a pack
// keeps it as not translated yet (the template's empty lines), and keeps the
// first of two different translations of one English text.
struct Parsed {
  int strings = 0, untranslated = 0;
  std::vector<std::string> english; // every English line, translated or not (the template's update)
};

std::string unescape(const std::string& s) {
  std::string out;
  for (size_t i = 0; i < s.size(); i++) {
    if (s[i] == '\\' && i + 1 < s.size() && s[i + 1] == 'n') {
      out += '\n';
      i++;
    } else {
      out += s[i];
    }
  }
  return out;
}

// a text's printf conversions in order ("d s" for "%d of %s"; %% left out): some
// translations are formats, so a pack's must have the English's, or it isn't used.
// Parsed the way printf parses: an "n$" position, the flags " -+#0'", a width and
// precision (digits, "*" or "*n$"), a length, then the conversion. Positions are
// part of the code (MSVC's printf doesn't take them, so they never match English),
// and a % that doesn't start a whole conversion (a lone or trailing %, "%y") is a
// code of its own, "?", so it can't slip past either.
//
// prose: a percent sign as prose writes it ("40% and 75% of", "Any% at", "75%," "Any% —", "5%" at the end:
// a % before a space, a mark, a letter past ASCII or the end) is left out, not a code. Only for a text that
// is no format at all (sameCodes, below): printf reads "40% and" as %a, so the English of such a text had
// codes no translation could match ("40% и 75%" in Russian, "40 % und" in German), and it was never used.
std::string formatCodes(const std::string& s, bool prose = false) {
  std::string codes;
  const size_t n = s.size();
  auto in = [&](const char* set, size_t j) { return j < n && s[j] != '\0' && std::strchr(set, s[j]) != nullptr; };
  auto digits = [&](size_t& j) {
    const size_t from = j;
    while (j < n && s[j] >= '0' && s[j] <= '9') {
      j++;
    }
    return j > from;
  };
  auto position = [&](size_t& j, std::string& code) { // "n$", kept in the code
    size_t k = j;
    if (digits(k) && k < n && s[k] == '$') {
      code += s.substr(j, k + 1 - j);
      j = k + 1;
    }
  };
  for (size_t i = 0; i < n; i++) {
    if (s[i] != '%') {
      continue;
    }
    size_t j = i + 1;
    if (j < n && s[j] == '%') {
      i = j;
      continue;
    }
    if (prose && (j >= n || s[j] == ' ' || static_cast<unsigned char>(s[j]) >= 0x80 ||
                  std::strchr(",.;:!?)]}\"'/\n", s[j]) != nullptr)) {
      continue; // (a percent sign in prose)
    }
    std::string code;
    position(j, code);
    while (in(" -+#0'", j)) {
      j++; // (flags may differ)
    }
    if (j < n && s[j] == '*') {
      code += '*'; // (an argument: widths themselves may differ)
      j++;
      position(j, code);
    } else {
      digits(j);
    }
    if (j < n && s[j] == '.') {
      j++;
      if (j < n && s[j] == '*') {
        code += '*';
        j++;
        position(j, code);
      } else {
        digits(j);
      }
    }
    while (in("hlLqjztIw", j)) {
      code += s[j]; // (its size: I32/I64 keep their digits too)
      j++;
      if (s[j - 1] == 'I') {
        while (j < n && s[j] >= '0' && s[j] <= '9') {
          code += s[j++];
        }
      }
    }
    if (in("diouxXeEfFgGaAcspnCSZ", j)) {
      codes += code + s[j] + ' ';
      i = j;
    } else {
      codes += "? "; // (not a whole conversion: printf would misread it or abort)
    }
  }
  return codes;
}

Parsed parseLang(const std::string& text, const std::string& name, TextMap& pairs, std::set<std::string>& mine,
                 std::string& problems) {
  Parsed r;
  std::vector<std::string> lines;
  size_t at = text.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0;
  while (at < text.size()) {
    size_t end = text.find_first_of("\r\n", at);
    if (end == std::string::npos) {
      end = text.size();
    }
    std::string line = text.substr(at, end - at);
    if (line.empty() || line[0] != '#') {
      lines.push_back(std::move(line));
    }
    at = end < text.size() && text[end] == '\r' && end + 1 < text.size() && text[end + 1] == '\n' ? end + 2 : end + 1;
  }
  size_t i = 0;
  while (i < lines.size()) {
    if (lines[i].empty()) {
      i++;
      continue;
    }
    const std::string en = unescape(lines[i]);
    r.english.push_back(en);
    if (i + 1 >= lines.size() || lines[i + 1].empty()) {
      r.untranslated++; // gen_lang.py: "no translation for"
      i++;
      continue;
    }
    const std::string tr = unescape(lines[i + 1]);
    i += 2;
    // (the same codes; or a text that is no format, its percent signs prose in both: formatCodes)
    if (formatCodes(tr) != formatCodes(en) && !(formatCodes(en, true).empty() && formatCodes(tr, true).empty())) {
      problems += name + ": \"" + en + "\": its % codes differ from the English (not used)\n";
      continue;
    }
    auto it = pairs.find(en);
    if (it == pairs.end()) {
      pairs.emplace(en, tr);
      mine.insert(en);
      r.strings++;
    } else if (mine.count(en) != 0 && it->second != tr) {
      problems += name + ": \"" + en + "\" translated twice (the first is used)\n";
    }
    // (an earlier pack's translation of it: that one wins)
  }
  return r;
}

std::string readText(const std::string& path, bool* ok = nullptr) {
  size_t size = 0;
  void* data = SDL_LoadFile(path.c_str(), &size);
  if (ok != nullptr) {
    *ok = data != nullptr;
  }
  if (data == nullptr) {
    return {};
  }
  std::string text(static_cast<const char*>(data), size);
  SDL_free(data);
  return text;
}

std::vector<std::string> listDir(const std::string& dir, bool folders) {
  struct Ctx {
    std::string dir;
    bool folders;
    std::vector<std::string> out;
  } ctx{dir, folders, {}};
  SDL_EnumerateDirectory(
      dir.c_str(),
      [](void* user, const char*, const char* name) -> SDL_EnumerationResult {
        Ctx* c = static_cast<Ctx*>(user);
        SDL_PathInfo info;
        if (name[0] != '.' && SDL_GetPathInfo((c->dir + "/" + name).c_str(), &info) &&
            (info.type == SDL_PATHTYPE_DIRECTORY) == c->folders) {
          c->out.emplace_back(name);
        }
        return SDL_ENUM_CONTINUE;
      },
      &ctx);
  std::sort(ctx.out.begin(), ctx.out.end());
  return ctx.out;
}

std::string trim(const std::string& s) {
  const size_t a = s.find_first_not_of(" \t");
  const size_t b = s.find_last_not_of(" \t");
  return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

// --- Language packs ---

// one language's strings from the packs (those of each pack with its code, merged)
struct PackLang {
  std::string code, name, font; // font: the pack's .ttf, a full path, or ""
  int builtIn = -1;             // its index in kLangs, or -1: a language of its own
  int fallback = -1;            // a new language's fallback=, a built-in one's index
  TextMap tr;
  TextMap game;                   // the same in the game's encoding, where its font can show it
  std::set<std::string> owner;    // (while reading: the current pack's own texts)
  std::vector<ImWchar> ranges;    // its characters past Latin-1, as Dear ImGui ranges (0-ended), or empty
  std::set<ImWchar> chars;
  void* fontData = nullptr;       // the pack's font, read once (kept: the font atlas points at it)
  size_t fontSize = 0;
};

struct Pack {
  std::string folder, name, code, problems;
  int adds = 0, strings = 0, untranslated = 0, files = 0;
  PortTrPackInfo info{};
};

struct Packs {
  std::vector<Pack> packs;
  std::vector<std::unique_ptr<PackLang>> langs;
  const PackLang* forLang[kLangCount + kMaxPackLangs] = {}; // by language index
  int newCount = 0;
  const char* names[1 + kLangCount + kMaxPackLangs] = {};
};

std::atomic<Packs*> sPacks{nullptr};
std::mutex sPackMutex;
std::vector<std::unique_ptr<Packs>> sGenerations; // the ones before stay: their texts may still be shown
std::set<ImWchar> sAtlasChars;                     // the characters the page's fonts were given
bool sFontsBuilt;

bool validCode(const std::string& code) {
  if (code.empty() || code.size() > 15) {
    return false;
  }
  for (char c : code) {
    if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_')) {
      return false;
    }
  }
  return true;
}

void readPack(Packs& ps, const std::string& folder, const std::string& dir) {
  Pack pack;
  pack.folder = folder;
  std::string forWhat = "menus", font, fallback;
  const std::string head = readText(dir + "/pack.txt");
  size_t at = head.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0;
  while (at < head.size()) {
    size_t end = head.find_first_of("\r\n", at);
    if (end == std::string::npos) {
      end = head.size();
    }
    const std::string line = trim(head.substr(at, end - at));
    at = end + 1;
    const size_t eq = line.find('=');
    if (line.empty() || line[0] == '#' || eq == std::string::npos) {
      continue;
    }
    const std::string key = trim(line.substr(0, eq)), value = trim(line.substr(eq + 1));
    if (key == "name") {
      pack.name = value;
    } else if (key == "code") {
      pack.code = value;
      std::transform(pack.code.begin(), pack.code.end(), pack.code.begin(),
                     [](char c) { return c >= 'A' && c <= 'Z' ? char(c - 'A' + 'a') : c; });
    } else if (key == "for") {
      forWhat = value;
    } else if (key == "font") {
      font = value;
    } else if (key == "fallback") {
      fallback = value;
    } else {
      pack.problems += "pack.txt: \"" + key + "\" is not a key Paper Cut knows (name, code, for, font, fallback)\n";
    }
  }
  if (pack.name.empty()) {
    pack.name = folder;
  }
  if (forWhat != "menus") {
    pack.problems += "pack.txt: for=" + forWhat + ": only menus (Paper Cut's own menus) is supported; not loaded\n";
  } else if (!validCode(pack.code)) {
    pack.problems += "pack.txt: code=" + pack.code +
                     " is not a language code (lower-case letters, digits and -, e.g. pt or pt-br); not loaded\n";
  } else {
    PackLang* lang = nullptr;
    for (auto& l : ps.langs) {
      if (l->code == pack.code) {
        lang = l.get();
      }
    }
    if (lang == nullptr) {
      int builtIn = -1;
      for (int k = 0; k < kLangCount; k++) {
        if (pack.code == kLangs[k].code) {
          builtIn = k;
        }
      }
      if (builtIn < 0 && ps.newCount >= kMaxPackLangs) {
        pack.problems += "more than 32 new languages: not loaded\n";
      } else {
        auto l = std::make_unique<PackLang>();
        l->code = pack.code;
        l->name = pack.name;
        l->builtIn = builtIn;
        if (builtIn >= 0) {
          ps.forLang[builtIn] = l.get();
        } else {
          ps.forLang[kLangCount + ps.newCount++] = l.get();
        }
        lang = l.get();
        ps.langs.push_back(std::move(l));
      }
    }
    if (lang != nullptr) {
      pack.adds = lang->builtIn < 0 ? 1 : 0;
      if (!fallback.empty() && lang->builtIn < 0 && lang->fallback < 0) {
        for (int k = 0; k < kLangCount; k++) {
          if (fallback == kLangs[k].code) {
            lang->fallback = k;
          }
        }
        if (lang->fallback < 0) {
          pack.problems += "pack.txt: fallback=" + fallback + ": not one of en de fr es it ja pt-br ru pl nl zh-hans ko\n";
        }
      }
      if (!font.empty() && lang->font.empty()) {
        const std::string path = dir + "/" + font;
        if (SDL_GetPathInfo(path.c_str(), nullptr)) {
          lang->font = path;
        } else {
          pack.problems += "pack.txt: font=" + font + ": no such file in lang/\n";
        }
      }
      lang->owner.clear();
      for (const std::string& file : listDir(dir, false)) {
        if (file == "pack.txt" || file.size() < 4 || file.compare(file.size() - 4, 4, ".txt") != 0) {
          continue;
        }
        const Parsed r = parseLang(readText(dir + "/" + file), file, lang->tr, lang->owner, pack.problems);
        pack.strings += r.strings;
        pack.untranslated += r.untranslated;
        pack.files++;
      }
      if (pack.files == 0) {
        pack.problems += "no .txt files of texts beside pack.txt\n";
      }
    }
  }
  if (!pack.problems.empty() && pack.problems.back() == '\n') {
    pack.problems.pop_back();
  }
  ps.packs.push_back(std::move(pack));
}

void finish(Packs& ps) {
  for (auto& l : ps.langs) {
    for (const auto& [en, tr] : l->tr) {
      if (std::string g = gameForm(tr.c_str()); !g.empty()) {
        l->game.emplace(en, std::move(g));
      }
      for (const unsigned char* p = reinterpret_cast<const unsigned char*>(tr.c_str()); *p != '\0';) {
        if (const unsigned cp = nextChar(p); cp > 0xFF && cp <= 0xFFFF) {
          l->chars.insert(static_cast<ImWchar>(cp));
        }
      }
    }
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(l->name.c_str()); *p != '\0';) {
      if (const unsigned cp = nextChar(p); cp > 0xFF && cp <= 0xFFFF) {
        l->chars.insert(static_cast<ImWchar>(cp));
      }
    }
    for (ImWchar c : l->chars) {
      if (!l->ranges.empty() && l->ranges.back() == c - 1) {
        l->ranges.back() = c;
      } else {
        l->ranges.push_back(c);
        l->ranges.push_back(c);
      }
    }
    if (!l->ranges.empty()) {
      l->ranges.push_back(0);
    }
  }
  for (int i = 0; i < 1 + kLangCount; i++) {
    ps.names[i] = kChoices[i];
  }
  for (int j = 0; j < ps.newCount; j++) {
    ps.names[1 + kLangCount + j] = ps.forLang[kLangCount + j]->name.c_str();
  }
  for (Pack& p : ps.packs) {
    p.info = PortTrPackInfo{p.folder.c_str(), p.name.c_str(), p.code.c_str(), p.adds, p.strings, p.untranslated,
                            p.problems.c_str()};
  }
}

std::string sUserDir; // portTrInit's

std::string userDir() {
  const char* user = portSettingsUserPath();
  return user != nullptr && user[0] != '\0' ? std::string(user) : sUserDir;
}

std::unique_ptr<Packs> loadPacks() {
  auto ps = std::make_unique<Packs>();
  const std::string user = userDir();
  if (!user.empty() && SDL_getenv("TTYD_NO_MODS") == nullptr) {
    const std::string mods = user + "/mods";
    for (const std::string& folder : listDir(mods, true)) {
      const std::string dir = mods + "/" + folder + "/lang";
      if (SDL_GetPathInfo((dir + "/pack.txt").c_str(), nullptr) && !portModsFolderOff(user.c_str(), folder.c_str())) {
        readPack(*ps, folder, dir);
      }
    }
  }
  finish(*ps);
  return ps;
}

int sLocale = -1; // Auto's language from the computer's (-1: not looked yet)

// the packs read now in use; the menu language kept across them (a pack's by its code)
// the menu language kept on a pack's language: by its code (wanted), or else by
// settings.txt's menu_language_pack; Auto when that pack is gone
void remap(const Packs* ps, const std::string& wanted, bool fromSettings = false) {
  int* c = choice();
  if (fromSettings && *sPackKey != 0 && *c >= 1 + kLangCountBeforePtBr && *c < 1 + kLangCount) {
    // (a pack's language, saved before pt-BR or the 0.6.0 languages took its number: settings.txt's
    // menu_language_pack is set only for a pack's, and names it by its code, below)
    *c = 1 + kLangCount;
  }
  if (fromSettings && *sPackKey != 0 && *c >= 1 + kLangCount) {
    // (a pack for a language that is built in now, 0.5.1's Russian pack say: the built-in language, by its
    // code; menu_language_pack stays, so 0.5.1 again still finds its pack)
    for (int i = 0; i < kLangCount; i++) {
      if (codeKey(kLangs[i].code) == *sPackKey) {
        *c = 1 + i;
        return;
      }
    }
  }
  if (*c < 1 + kLangCount) {
    return;
  }
  int pick = -1;
  for (int j = 0; j < ps->newCount; j++) {
    const std::string& code = ps->forLang[kLangCount + j]->code;
    if (wanted.empty() ? (*sPackKey != 0 && codeKey(code) == *sPackKey) : code == wanted) {
      pick = j;
    }
  }
  if (pick >= 0) {
    *c = 1 + kLangCount + pick;
  } else if (!wanted.empty() || *sPackKey != 0 || *c >= 1 + kLangCount + ps->newCount) {
    *c = 0;
  }
}

void adopt(std::unique_ptr<Packs> ps) {
  int* c = choice();
  const Packs* old = sPacks.load();
  std::string wanted;
  if (*c >= 1 + kLangCount && old != nullptr && *c - 1 < kLangCount + old->newCount) {
    wanted = old->forLang[*c - 1]->code;
  }
  remap(ps.get(), wanted);
  portSettingsSetChoices("menu_language", ps->names, 1 + kLangCount + ps->newCount);
  sPacks.store(ps.get());
  sGenerations.push_back(std::move(ps));
  sLocale = -1;
}

bool settingsRead() {
  const char* user = portSettingsUserPath();
  return user != nullptr && user[0] != '\0';
}

std::atomic<bool> sSettingsSeen{false};

// The packs, read once the user folder is known: from main_aurora.c's
// portTrInit (before the fonts are made, so they get the packs' letters), or
// settings.txt's. Once settings.txt is read, the choice is matched to its pack.
Packs* packs() {
  Packs* p = sPacks.load(std::memory_order_acquire);
  if (p != nullptr && sSettingsSeen.load(std::memory_order_acquire)) {
    return p;
  }
  std::lock_guard<std::mutex> lock(sPackMutex);
  p = sPacks.load();
  if (p == nullptr) {
    if (userDir().empty()) {
      return nullptr; // before the user folder is known
    }
    adopt(loadPacks());
    p = sPacks.load();
  }
  if (!sSettingsSeen && settingsRead()) {
    remap(p, std::string(), true);
    sSettingsSeen = true;
  }
  return p;
}

int languageCount(const Packs* p) { return kLangCount + (p != nullptr ? p->newCount : 0); }

const char* languageCode(const Packs* p, int lang) {
  return lang < kLangCount ? kLangs[lang].code : p->forLang[lang]->code.c_str();
}

// Auto: the JP release's Japanese, the EU release's text language (the
// computer's when that is), else the computer's (SDL's preferred locales;
// the packs' languages too, "pt-br" before "pt")
int detect(const Packs* p) {
  // the player's translation (port/include/port/translations.h): its language's menus ("pt-br"), English if
  // Paper Cut has none in it (never the language whose place it takes in the game)
  if (const char* code = portTranslationMenuLanguage()) {
    for (int k = 1; k < languageCount(p); k++) {
      if (std::strcmp(code, languageCode(p, k)) == 0) {
        return k;
      }
    }
    return 0;
  }
  if (isJpRelease()) {
    return kJapanese;
  }
  if (std::strcmp(PORT_GAME_ID, "G8MP01") == 0) {
    const int text = portSettings()->language; // 0 the computer's, 1-5 English .. Italiano
    if (text >= 1 && text <= 5) {
      return text - 1;
    }
  }
  if (std::strcmp(PORT_GAME_ID, "G8ME01") == 0) {
    // the US release's text language (text_language.cpp: 0 the disc's English, 1-4 German .. Italian from the
    // European disc, the menus' 1-4 too): the menus follow a European one; the disc's English leaves them the
    // computer's, as before (the launcher's home shows the text language only, 0.7.0)
    static const int* sText = nullptr;
    if (sText == nullptr) {
      sText = portSettingsFind("text_language");
    }
    if (sText != nullptr && *sText >= 1 && *sText <= 4) {
      return *sText;
    }
  }
  if (sLocale < 0) {
    int found = 0;
    int count = 0;
    if (SDL_Locale** locales = SDL_GetPreferredLocales(&count)) {
      for (int i = 0; i < count && locales[i] != nullptr && found == 0; i++) {
        const char* language = locales[i]->language;
        if (language == nullptr) {
          continue;
        }
        if (std::strcmp(language, "en") == 0) {
          break; // English before any other: English
        }
        std::string full = language;
        if (locales[i]->country != nullptr) {
          full += std::string("-") + locales[i]->country;
        }
        std::transform(full.begin(), full.end(), full.begin(),
                       [](char ch) { return ch >= 'A' && ch <= 'Z' ? char(ch - 'A' + 'a') : ch; });
        for (const std::string& want : {full, std::string(language)}) {
          for (int k = 1; k < languageCount(p) && found == 0; k++) {
            if (want == languageCode(p, k) && (k != kJapanese || isJpRelease())) { // (ja: the JP release's only)
              found = k;
            }
          }
        }
        if (found == 0 && std::strcmp(language, "pt") == 0) {
          found = kPortugueseBr; // (Portugal's Portuguese too, without a pack of its own: the nearest there is)
        }
        if (found == 0 && std::strcmp(language, "zh") == 0) {
          // Chinese by its script: Taiwan's, Hong Kong's and Macau's Traditional (a pack's "zh-hant", until
          // Paper Cut has its own; else English), the rest Simplified
          const char* country = locales[i]->country != nullptr ? locales[i]->country : "";
          const bool traditional = std::strcmp(country, "TW") == 0 || std::strcmp(country, "HK") == 0 ||
                                   std::strcmp(country, "MO") == 0;
          for (int k = 1; k < languageCount(p) && traditional && found == 0; k++) {
            if (std::strcmp(languageCode(p, k), "zh-hant") == 0) {
              found = k;
            }
          }
          if (!traditional) {
            found = kChineseHans;
          }
        }
      }
      SDL_free(locales);
    }
    sLocale = found;
  }
  return sLocale < languageCount(p) ? sLocale : 0;
}

const TrEntry* find(int lang, const char* english) {
  const Lang& l = kLangs[lang];
  size_t lo = 0, hi = l.count;
  while (lo < hi) {
    const size_t mid = (lo + hi) / 2;
    const int c = std::strcmp(english, l.table[mid].en);
    if (c == 0) {
      return &l.table[mid];
    }
    if (c < 0) {
      hi = mid;
    } else {
      lo = mid + 1;
    }
  }
  return nullptr;
}

// the built-in table a language falls back to: its own, a pack language's fallback=, or none (English)
int baseOf(const Packs* p, int lang) {
  if (lang < kLangCount) {
    return lang;
  }
  const PackLang* l = p != nullptr ? p->forLang[lang] : nullptr;
  return l != nullptr && l->fallback > 0 ? l->fallback : 0; // (none: English)
}

std::mutex sMutex;
std::unordered_set<std::string, SvHash, std::equal_to<>> sSeen; // every English text asked for this run

// each English text once, as asked for: kept for the template, and with
// $TTYD_TR_DUMP added to that file
void dump(const char* english) {
  static const char* sPath = SDL_getenv("TTYD_TR_DUMP");
  if (english[0] == '\0') {
    return;
  }
  std::lock_guard<std::mutex> lock(sMutex);
  if (sSeen.find(std::string_view(english)) != sSeen.end()) {
    return;
  }
  // (texts made as they are shown, a status with a count, are new every time:
  // past this many the template has every real one, and the set stops growing)
  constexpr size_t kSeenCap = 16384;
  if (sPath == nullptr && sSeen.size() >= kSeenCap) {
    return;
  }
  sSeen.emplace(english);
  if (sPath == nullptr) {
    return;
  }
  if (FILE* f = portFopen(sPath, "ab")) {
    std::string line;
    for (const char* p = english; *p != '\0'; p++) {
      line += *p == '\n' ? std::string("\\n") : std::string(1, *p);
    }
    std::fprintf(f, "%s\n", line.c_str());
    std::fclose(f);
  }
}

// $TTYD_TR_MISS=<file>: each text a built-in language has no translation for, once a language and
// kind: "<code>\t<kind>\t<English>" (kind: page, the settings page's; game, the game font's; font,
// translated but not in the game font's letters). The list to translate (tests: tools/port/testpass.py).
// a text with a word to translate: two letters in a row outside a button's {TOKEN} ("F1", "%s", "{START}",
// "2P" have none: a key's name, a bare format, a button's picture, the same in every language)
bool hasWords(const char* text) {
  int run = 0;
  bool inToken = false;
  unsigned char was = 0;
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p != '\0'; was = *p, p++) {
    if (*p == '{' || *p == '}') {
      inToken = *p == '{';
      run = 0;
      continue;
    }
    const bool alpha = (*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || *p >= 0x80;
    run = !inToken && alpha && was != '%' ? run + 1 : 0; // (a format's %s is no letter)
    if (run >= 2) {
      return true;
    }
  }
  return false;
}

void miss(int lang, const char* kind, const char* english) {
  static const char* sPath = SDL_getenv("TTYD_TR_MISS");
  static std::unordered_set<std::string> sMissed;
  if (sPath == nullptr || english[0] == '\0' || lang <= 0 || lang >= kLangCount || !hasWords(english)) {
    return;
  }
  std::string line = std::string(kLangs[lang].code) + "\t" + kind + "\t";
  for (const char* p = english; *p != '\0'; p++) {
    line += *p == '\n' ? std::string("\\n") : std::string(1, *p);
  }
  std::lock_guard<std::mutex> lock(sMutex);
  if (!sMissed.insert(line).second) {
    return;
  }
  if (FILE* f = std::fopen(sPath, "ab")) {
    std::fprintf(f, "%s\n", line.c_str());
    std::fclose(f);
  }
}

struct Register {
  Register() {
    choice();
    // (the menus only: the game's own story and dialogue are never translated here, and stay the disc's or a
    // translation patch's, docs/TRANSLATIONS.md)
    portSettingsAddChoice("Language", "Menu language",
                          "Paper Cut's menus and settings. The game's own story and dialogue stay in your disc's "
                          "language; a fan translation patch can be added on the launcher's Play page or below (Translation).",
                          0, "menu_language", kChoices, 1 + kLangCount,
                          "language translate english deutsch french spanish italian japanese portuguese russian "
                          "polish dutch chinese korean");
    // $TTYD_PLAY_AS_PRONOUN_TEST=1: Play as's pronouns checked once the game draws (luigi_pc.c)
    portSettingsAddOverlay(
        [](int) {
          static bool sDone = false;
          if (!sDone && SDL_getenv("TTYD_PLAY_AS_PRONOUN_TEST") != nullptr) {
            sDone = true;
            portPlayAsPronounTest();
          }
          // $TTYD_US_SPELLING_TEST=1: the English shown in US spellings, the keys and settings as they were
          static bool sUsDone = false;
          if (!sUsDone && SDL_getenv("TTYD_US_SPELLING_TEST") != nullptr) {
            sUsDone = true;
            usSpellingTest();
          }
        },
        nullptr);
  }
} sRegister;

} // namespace

namespace {
bool sJapaneseFont; // a system font with Japanese was merged into the page's fonts
} // namespace

// The page's fonts (launcher_style.cpp): Japanese from the system's font, for
// the Japanese translations' characters only (kTrJaGlyphs); without one, the
// page stays English in Japanese (the game's own font has its own glyphs).
ImFont* portTrMergeJapaneseRanges(float px, const ImWchar* ranges);
ImFont* portTrMergeJapanese(float px) {
  return portTrMergeJapaneseRanges(px, kTrJaGlyphs);
}

// The same with ranges of its own (the second screen's: every Japanese
// character, for the JP release's own names, port/settings/features/companion.cpp)
ImFont* portTrMergeJapaneseRanges(float px, const ImWchar* ranges) {
  static const char* sPath;
  static bool sLooked;
  if (!sLooked) {
    sLooked = true;
    static const char* const kPaths[] = {
#if defined(_WIN32)
        "C:/Windows/Fonts/YuGothM.ttc", "C:/Windows/Fonts/meiryo.ttc", "C:/Windows/Fonts/msgothic.ttc",
#elif defined(__APPLE__)
        "/System/Library/Fonts/\xE3\x83\x92\xE3\x83\xA9\xE3\x82\xAE\xE3\x83\x8E\xE8\xA7\x92\xE3\x82\xB4\xE3\x82\xB7"
        "\xE3\x83\x83\xE3\x82\xAF W4.ttc", // Hiragino Kaku Gothic W4
        "/System/Library/Fonts/Hiragino Sans GB.ttc",
#elif defined(__ANDROID__)
        "/system/fonts/NotoSansCJK-Regular.ttc",
#else
        "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc", "/usr/share/fonts/noto-cjk/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/google-noto-cjk/NotoSansCJK-Regular.ttc",
#endif
    };
    for (const char* p : kPaths) {
      if (SDL_GetPathInfo(p, nullptr)) {
        sPath = p;
        break;
      }
    }
  }
  if (sPath == nullptr) {
    return nullptr;
  }
  ImFontConfig cfg;
  cfg.MergeMode = true;
  cfg.OversampleH = 1;
  cfg.OversampleV = 1;
  cfg.PixelSnapH = true;
  ImFont* f = ImGui::GetIO().Fonts->AddFontFromFileTTF(sPath, px, &cfg, ranges);
  sJapaneseFont = sJapaneseFont || (f != nullptr && ranges == kTrJaGlyphs);
  return f;
}

extern "C" {
extern const unsigned char portFontNoto[];
extern const unsigned int portFontNoto_size;
extern const unsigned char portFontNotoKr[];
extern const unsigned int portFontNotoKr_size;
extern const unsigned char portFontNotoSc[];
extern const unsigned int portFontNotoSc_size;
const char* portTrUserDir(void); // (below)
}

namespace {
// the bundled Noto fonts (port/assets/fonts/*-pc.*, docs/THIRD_PARTY.md) merged into the font just added for
// these characters: Noto Sans (Latin past Fredoka's, Cyrillic, Greek), then Noto Sans CJK SC (Chinese) and KR
// (Korean); each gives only the ones before it lack (Dear ImGui keeps a merged font's first glyph)
void mergeBundled(float px, const ImWchar* ranges) {
  if (ranges == nullptr || ranges[0] == 0) {
    return;
  }
  const struct {
    const unsigned char* data;
    unsigned int size;
  } kFonts[] = {{portFontNoto, portFontNoto_size}, {portFontNotoSc, portFontNotoSc_size},
                {portFontNotoKr, portFontNotoKr_size}};
  for (const auto& f : kFonts) {
    ImFontConfig cfg;
    cfg.MergeMode = true;
    cfg.FontDataOwnedByAtlas = false;
    cfg.OversampleH = 1; // (as the system's Japanese: Chinese and Korean are many glyphs, atlas memory on a phone)
    cfg.OversampleV = 1;
    cfg.PixelSnapH = true;
    ImGui::GetIO().Fonts->AddFontFromMemoryTTF(const_cast<unsigned char*>(f.data), static_cast<int>(f.size), px, &cfg,
                                               ranges);
  }
}

// a UTF-8 text's characters past Latin-1, into chars
void charsOf(const char* text, std::set<ImWchar>& chars) {
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p != '\0';) {
    if (const unsigned cp = nextChar(p); cp > 0xFF && cp <= 0xFFFF) {
      chars.insert(static_cast<ImWchar>(cp));
    }
  }
}

// a set of characters as Dear ImGui's ranges (0-ended), kept as long as the atlas may read them
const ImWchar* rangesOf(const std::set<ImWchar>& chars) {
  static std::vector<std::unique_ptr<std::vector<ImWchar>>> sKept;
  auto r = std::make_unique<std::vector<ImWchar>>();
  for (ImWchar c : chars) {
    if (!r->empty() && r->back() == c - 1) {
      r->back() = c;
    } else {
      r->push_back(c);
      r->push_back(c);
    }
  }
  r->push_back(0);
  sKept.push_back(std::move(r));
  return sKept.back()->data();
}

void rangeChars(const ImWchar* ranges, std::set<ImWchar>& chars) {
  for (const ImWchar* r = ranges; r != nullptr && r[0] != 0; r += 2) {
    for (unsigned c = r[0]; c <= r[1]; c++) {
      chars.insert(static_cast<ImWchar>(c));
    }
  }
}

int languageIn(const Packs* p);

// the menu language the page's fonts are made for: the one in use, or, before settings.txt is read (the
// launcher's fonts are made first), its line (a pack's language: -1, its letters come with the packs')
int fontsLanguage(const Packs* p) {
  if (settingsRead()) {
    return languageIn(p);
  }
  const char* user = portTrUserDir();
  if (user == nullptr || user[0] == '\0') {
    return 0;
  }
  if (portSettingsPeek(user, "menu_language_pack", 0) != 0) {
    return -1;
  }
  const int c = portSettingsPeek(user, "menu_language", 0);
  return c == 0 ? detect(p) : c >= 1 && c <= kLangCount ? c - 1 : 0;
}
} // namespace

// The page's fonts for the font just added (Fredoka, data): the system's
// Japanese (above); the language choice's names, each in its own script, and
// the menu language's letters Fredoka lacks (Russian's, Korean's...), from the
// bundled Noto fonts (that language's only: a restart gives another's); then
// each language pack's characters past Latin-1, from Fredoka where it has
// them, else the pack's own font= (that language's characters only), else the
// bundled fonts, else the system's CJK font (which has Cyrillic and Greek too).
void portTrMergeFonts(const unsigned char* data, unsigned int size, float px) {
  Packs* p = packs();
  sFontsBuilt = true;
  {
    std::set<ImWchar> chars;
    for (const char* name : kChoices) {
      charsOf(name, chars);
    }
    const int lang = fontsLanguage(p);
    const int base = lang >= kLangCount ? baseOf(p, lang) : lang;
    if (base > 0 && base < kLangCount && kLangGlyphs[base] != nullptr) {
      rangeChars(kLangGlyphs[base], chars);
    }
    sAtlasChars.insert(chars.begin(), chars.end());
    // Chinese and Korean menus: their Hanzi all from the bundled Noto CJK, before the system's Japanese (a
    // merged font's first glyph wins): Japanese first gave the Hanzi Japanese shares Yu Gothic's size and the
    // rest Noto's, two sizes in one line (r64_fonts2). Every other language keeps the system's Japanese first
    // (Japanese text never part in Noto SC)
    const bool cjkFirst =
        base == kChineseHans || (base > 0 && base < kLangCount && std::strcmp(kLangs[base].code, "ko") == 0);
    if (!cjkFirst) {
      portTrMergeJapanese(px);
    }
    mergeBundled(px, rangesOf(chars));
    if (cjkFirst) {
      portTrMergeJapanese(px);
    }
  }
  if (p == nullptr) {
    return;
  }
  for (auto& l : p->langs) {
    if (l->ranges.empty()) {
      continue;
    }
    sAtlasChars.insert(l->chars.begin(), l->chars.end());
    ImFontConfig cfg;
    cfg.MergeMode = true;
    cfg.FontDataOwnedByAtlas = false;
    cfg.OversampleH = 2;
    cfg.OversampleV = 2;
    ImGui::GetIO().Fonts->AddFontFromMemoryTTF(const_cast<unsigned char*>(data), static_cast<int>(size), px, &cfg,
                                               l->ranges.data());
    if (!l->font.empty() && l->fontData == nullptr) {
      l->fontData = SDL_LoadFile(l->font.c_str(), &l->fontSize);
    }
    if (l->fontData != nullptr) {
      ImFontConfig own;
      own.MergeMode = true;
      own.FontDataOwnedByAtlas = false;
      own.OversampleH = 1;
      own.OversampleV = 1;
      own.PixelSnapH = true;
      ImGui::GetIO().Fonts->AddFontFromMemoryTTF(l->fontData, static_cast<int>(l->fontSize), px, &own,
                                                 l->ranges.data());
    }
    mergeBundled(px, l->ranges.data());
    portTrMergeJapaneseRanges(px, l->ranges.data());
  }
}

namespace {
// the menu language within one generation of the packs (a reload can swap them
// between two loads: a lookup reads them once and works out its language from that)
int languageIn(const Packs* p) {
  int* c = choice();
  if (*c == 1 + kJapanese && !isJpRelease()) {
    *c = 0; // (Japanese chosen before it was greyed out here: Auto, which is never Japanese on this release)
  }
  if (*c == 0) {
    return detect(p);
  }
  return *c >= 1 && *c - 1 < languageCount(p) ? *c - 1 : 0;
}
} // namespace

extern "C" int portTrLanguage(void) { return languageIn(packs()); }

// Japanese menus need the Japanese release: the Start menu is drawn with the game's font, and the US and EU
// releases' has no Japanese letters (their discs carry the Japanese font too, but the game holds one font at a
// time). Rather than a choice that shows English, it's greyed out there.
extern "C" const char* portSettingChoiceOff(const int* value, int pick) {
  if (const char* why = portDualTextChoiceOff(value, pick)) {
    return why; // (the second language under the text: the same font)
  }
  if (value == choice() && pick == 1 + kJapanese && !isJpRelease()) {
    return "Japanese release only: this release's font has no Japanese letters.";
  }
  return nullptr;
}

// --- Play as (docs/PLAY_AS.md): the pick's name for Mario's in these texts too ---

extern "C" {
int portPlayAsText(void);                                              // luigi_pc.c
int portPlayAsHasName(const char* text, int chr);                      // luigi_pc.c
void portPlayAsSwapText(const char* text, char* out, int chr, int enc); // luigi_pc.c
int portPlayAsKeepsMario(const char* english);                         // luigi_pc.c
int portPickCount(void);                                               // play_as_picks_pc.c
}

namespace {

constexpr int kEncSjis = 1, kEncLatin1 = 2, kEncUtf8 = 3; // luigi.h's PORT_TEXT_*

// Texts that keep Mario's name whoever the pick is (by their English): a choice
// that is a name itself (the Play as choice, a side, a sticker), Play as's and
// the voice toggle's own help (and an achievement's "playing as Luigi"), the
// looks and colours named after the brothers, versus (always the
// brothers: Mario's side against Luigi's), Brothers mode (Luigi with Mario,
// and it turns Play as off), and the model files' names.
bool keepsMario(const char* english) { return portPlayAsKeepsMario(english) != 0; }

// shown (english in the menu language) with the pick's name for Mario's, kept
// for as long as the game runs
const char* playAs(const char* shown, const char* english, int enc) {
  const int chr = portPlayAsText();
  if (chr <= 0 || chr >= portPickCount() || enc < 0 || enc > kEncUtf8 || shown == nullptr ||
      !portPlayAsHasName(shown, chr) || keepsMario(english)) {
    return shown;
  }
  static std::mutex sSwapMutex;
  // one cache per pick and encoding, keyed: the picks are the built-in four and any character packs (a fixed
  // [4][4] read past its end for every pack)
  static std::unordered_map<int, std::unordered_map<std::string, std::string>> sSwapped;
  std::lock_guard<std::mutex> lock(sSwapMutex);
  auto& cache = sSwapped[chr * (kEncUtf8 + 1) + enc];
  auto it = cache.find(shown);
  if (it != cache.end()) {
    return it->second.c_str();
  }
  std::string out(std::strlen(shown) * 2 + 1, '\0');
  portPlayAsSwapText(shown, out.data(), chr, enc);
  out.resize(std::strlen(out.c_str()));
  // a table's text is kept for good (callers may hold it); a text made as it is
  // shown (a count, a status) only while the cache is small, then in a ring, so
  // the cache can't grow for as long as the page is open
  constexpr size_t kSwapCap = 4096;
  bool known = cache.size() < kSwapCap;
  for (int k = 1; k < kLangCount && !known; k++) {
    known = find(k, english) != nullptr;
  }
  if (known) {
    return cache.emplace(shown, std::move(out)).first->second.c_str();
  }
  // (each thread's own, as portTrf's and portTrList's: returned after the lock is let go, another
  // thread's 64 calls can't write over a text this one still uses)
  thread_local std::string sRing[64];
  thread_local unsigned sAt;
  std::string& slot = sRing[sAt++ % 64];
  slot = std::move(out);
  return slot.c_str();
}

} // namespace

// --- US spelling for the English shown (0.6.0) ---
// The English texts are the tables' keys and the settings' names, written with British spellings ("colour",
// "defence"); the menus show US English. Keys stay as they are (the lang files, tests and settings find texts by
// them): only what English shows is changed, word by word (a word inside another is left: "greyhound").
namespace {

bool isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }

// whole words (any suffix taken by the list itself)
constexpr const char* kUsWords[][2] = {
    {"defence", "defense"},       {"defences", "defenses"},     {"offence", "offense"},
    {"offences", "offenses"},     {"centre", "center"},         {"centres", "centers"},
    {"centred", "centered"},      {"centring", "centering"},    {"grey", "gray"},
    {"greys", "grays"},           {"greyed", "grayed"},         {"greyish", "grayish"},
    {"licence", "license"},       {"licences", "licenses"},     {"theatre", "theater"},
    {"theatres", "theaters"},     {"metre", "meter"},           {"metres", "meters"},
    {"kilometre", "kilometer"},   {"kilometres", "kilometers"}, {"centimetre", "centimeter"},
    {"centimetres", "centimeters"}, {"fibre", "fiber"},         {"fibres", "fibers"},
    {"cancelled", "canceled"},    {"cancelling", "canceling"},  {"travelled", "traveled"},
    {"travelling", "traveling"},  {"levelled", "leveled"},      {"levelling", "leveling"},
    {"labelled", "labeled"},      {"labelling", "labeling"},    {"modelled", "modeled"},
    {"modelling", "modeling"},    {"signalled", "signaled"},    {"fuelled", "fueled"},
    {"catalogue", "catalog"},     {"catalogues", "catalogs"},   {"programme", "program"},
    {"programmes", "programs"},   {"amongst", "among"},         {"learnt", "learned"},
    {"spelt", "spelled"},         {"manoeuvre", "maneuver"},    {"manoeuvres", "maneuvers"},
    {"jewellery", "jewelry"},     {"aluminium", "aluminum"},    {"analyse", "analyze"},
    {"analysed", "analyzed"},     {"analysing", "analyzing"},   {"paralyse", "paralyze"},
    {"paralysed", "paralyzed"},   {"practise", "practice"},     {"practised", "practiced"},
    {"practising", "practicing"}, {"judgement", "judgment"},    {"ageing", "aging"},
    {"sabre", "saber"},           {"sabres", "sabers"},         {"spectre", "specter"},
};
// stems with any ending: the -our words ("colours", "coloured", "colourful", "favourite")
constexpr const char* kUsStems[][2] = {
    {"colour", "color"},     {"favourit", "favorit"}, {"behaviour", "behavior"}, {"honour", "honor"},
    {"neighbour", "neighbor"}, {"harbour", "harbor"}, {"armour", "armor"},       {"rumour", "rumor"},
    {"flavour", "flavor"},   {"vapour", "vapor"},     {"odour", "odor"},         {"labour", "labor"},
    {"humour", "humor"},     {"splendour", "splendor"}, {"valour", "valor"},     {"rigour", "rigor"},
};
// -ise verbs: the stem before "is" + e / ed / es / ing / er / ers / ation / ations
constexpr const char* kUsIse[] = {
    "recogn", "real", "organ", "custom", "minim", "maxim", "priorit", "synchron", "optim", "initial",
    "normal", "visual", "summar", "categor", "personal", "author", "final", "util", "memor", "apolog",
    "local", "special", "standard", "random", "stabil", "capital", "familiar", "emphas", "character",
};
constexpr const char* kIseEnds[] = {"ations", "ation", "ers", "er", "ing", "ed", "es", "e", "able"};

// the UK word at s (a word's start) as US, into out; its length, 0 when it isn't one
size_t usWord(const char* s, std::string& out) {
  size_t n = 0;
  while (isLetter(s[n])) {
    n++;
  }
  if (n < 4 || n > 31) {
    return 0;
  }
  // (no allocation for the words that aren't one: this runs on every English text drawn)
  char buf[32];
  for (size_t i = 0; i < n; i++) {
    buf[i] = static_cast<char>(s[i] >= 'A' && s[i] <= 'Z' ? s[i] - 'A' + 'a' : s[i]);
  }
  const std::string_view low(buf, n);
  std::string us;
  for (const auto& w : kUsWords) {
    if (low == w[0]) {
      us = w[1];
    }
  }
  for (const auto& st : kUsStems) {
    const std::string_view stem(st[0]);
    if (us.empty() && low.substr(0, stem.size()) == stem) {
      us = std::string(st[1]) + std::string(low.substr(stem.size()));
    }
  }
  for (const char* stemText : kUsIse) {
    const std::string_view stem(stemText);
    if (!us.empty() || low.size() < stem.size() + 2 || low.substr(0, stem.size()) != stem ||
        low.substr(stem.size(), 2) != "is") {
      continue;
    }
    const std::string_view end = low.substr(stem.size() + 2);
    for (const char* e : kIseEnds) {
      if (end == e) {
        us = std::string(stem) + "iz" + std::string(end);
        break;
      }
    }
  }
  if (us.empty()) {
    return 0;
  }
  // the case as written: a capital first letter, or every letter capital
  bool allCaps = n > 1;
  for (size_t i = 0; i < n; i++) {
    allCaps = allCaps && !(s[i] >= 'a' && s[i] <= 'z');
  }
  for (size_t i = 0; i < us.size(); i++) {
    if (allCaps || (i == 0 && s[0] >= 'A' && s[0] <= 'Z')) {
      us[i] = static_cast<char>(us[i] >= 'a' && us[i] <= 'z' ? us[i] - 'a' + 'A' : us[i]);
    }
  }
  out += us;
  return n;
}

// english with US spellings: itself when it has none, else a copy kept for good (a text made as it is shown, a
// count, past 4096 in a ring), so callers may hold it as they hold a table's text
const char* usSpelling(const char* english) {
  if (english == nullptr || english[0] == '\0') {
    return english;
  }
  std::string out; // (made only from the first changed word on)
  bool changed = false;
  const char* copied = english; // the text up to here not yet in out
  for (const char* p = english; *p != '\0';) {
    if (!isLetter(*p)) {
      p++;
      continue;
    }
    std::string us;
    if (const size_t n = usWord(p, us); n > 0) {
      out.append(copied, static_cast<size_t>(p - copied));
      out += us;
      p += n;
      copied = p;
      changed = true;
      continue;
    }
    while (isLetter(*p)) {
      p++;
    }
  }
  if (!changed) {
    return english;
  }
  out += copied;
  static std::mutex sUsMutex;
  static std::unordered_map<std::string, std::string> sUs;
  std::lock_guard<std::mutex> lock(sUsMutex);
  if (auto it = sUs.find(std::string(english)); it != sUs.end()) {
    return it->second.c_str();
  }
  if (sUs.size() < 4096) {
    return sUs.emplace(std::string(english), std::move(out)).first->second.c_str();
  }
  static std::string sRing[64];
  static unsigned sAt;
  std::string& slot = sRing[sAt++ % 64];
  slot = std::move(out);
  return slot.c_str();
}

} // namespace

// (tests: the settings' and texts' keys untouched by it; port/include/port/tr.h)
extern "C" const char* portTrUsSpelling(const char* english) { return usSpelling(english); }

static const char* trNoPlayAs(const char* english);

extern "C" const char* portTr(const char* english) {
  if (english == nullptr) {
    return nullptr;
  }
  return portButtonsUi(playAs(trNoPlayAs(english), english, kEncUtf8));
}

extern "C" const char* portTrNoPlayAs(const char* english) { return portButtonsUi(trNoPlayAs(english)); }

// (portTr's, before the text's buttons are made icons: port/include/port/button_markup.h)
static const char* trNoPlayAs(const char* english) {
  if (english == nullptr || english[0] == '\0') {
    return english; // (nothing to look up)
  }
  dump(english);
  const Packs* p = packs();
  const int lang = languageIn(p);
  if (p != nullptr && p->forLang[lang] != nullptr) {
    const TextMap& tr = p->forLang[lang]->tr;
    if (auto it = tr.find(std::string_view(english)); it != tr.end()) {
      return it->second.c_str(); // the pack's: over the built-in one
    }
  }
  const int base = p != nullptr ? baseOf(p, lang) : lang;
  if (base == 0 || (base == kJapanese && !sJapaneseFont)) {
    return usSpelling(english); // (the English shown: US spellings, usSpelling)
  }
  const TrEntry* e = find(base, english);
  if (e == nullptr) {
    miss(base, "page", english);
  }
  return e != nullptr ? e->tr : usSpelling(english);
}

extern "C" const char* portTrLabel(const char* label) {
  static thread_local std::string sRing[16];
  static thread_local int sAt;
  if (label == nullptr) {
    return nullptr;
  }
  const char* id = std::strstr(label, "##");
  const std::string shown = id != nullptr ? std::string(label, id - label) : std::string(label);
  const char* t = shown.empty() ? "" : portTr(shown.c_str());
  if (!shown.empty() && t == shown.c_str()) {
    return label; // no translation: as it is
  }
  std::string& out = sRing[sAt++ % 16];
  // (the whole English label after the "###" as the id: its id part alone made "Watch##turnreplay" and
  // "Delete##turnreplay" one button in every other language, and a test's click by its English text found neither;
  // ImGui hashes from the last "###", so a label's own "###id" stays its id)
  out = std::string(t) + "###" + label;
  return out.c_str();
}

extern "C" const char* const* portTrList(const char* const* english, int count) {
  static thread_local std::vector<const char*> sRing[8];
  static thread_local int sAt;
  std::vector<const char*>& out = sRing[sAt++ % 8];
  out.assign(count > 0 ? static_cast<size_t>(count) : 0, "");
  for (int i = 0; i < count; i++) {
    out[i] = english[i] != nullptr ? portTr(english[i]) : "";
  }
  return out.data();
}

extern "C" const char* portTrf(const char* english, ...) {
  static thread_local std::string sRing[16];
  static thread_local int sAt;
  if (english == nullptr) {
    return nullptr;
  }
  const char* format = portTr(english);
  std::string& out = sRing[sAt++ % 16];
  va_list args;
  va_start(args, english);
  va_list again;
  va_copy(again, args);
  const int n = std::vsnprintf(nullptr, 0, format, args);
  va_end(args);
  out.assign(n > 0 ? static_cast<size_t>(n) : 0, '\0');
  if (n > 0) {
    std::vsnprintf(out.data(), static_cast<size_t>(n) + 1, format, again);
  }
  va_end(again);
  return out.c_str();
}

extern "C" const char* portTrGame(const char* english) {
  if (english == nullptr) {
    return nullptr;
  }
  const char* shown = portTextOwn(playAs(portTrGameNoPlayAs(english), english, isJpRelease() ? kEncSjis : kEncLatin1));
  portTextFitKey(english, shown); // (tests: $TTYD_TEXT_FIT's keys)
  return shown;
}

static const char* trGame(const char* english);

// the ja table backwards: a Japanese translation's entry (its English key, its ja_game font form)
static const std::unordered_map<std::string, const TrEntry*>& jaBack() {
  static const std::unordered_map<std::string, const TrEntry*> sBack = [] {
    std::unordered_map<std::string, const TrEntry*> m;
    const Lang& l = kLangs[kJapanese];
    for (size_t i = 0; i < l.count; i++) {
      if (l.table[i].tr != nullptr) {
        m.emplace(l.table[i].tr, &l.table[i]);
      }
    }
    return m;
  }();
  return sBack;
}

// A filled-in Japanese format (portTr("Par %s") then snprintf: "パー 0:16") the JP font can't show: the ja format it
// was made from found by matching, and the same arguments put into that entry's font form (ja_game), else into
// its English. Each argument goes through jpLine too (a name, a mode's word). "" when no format matches.
namespace {
struct JaFormat {
  std::vector<std::string> lits; // the literal text around the conversions (one more than convs)
  std::vector<char> convs;       // each conversion's letter: s, d, f, c, x...
  const TrEntry* entry;
};

// fmt cut at its conversions ("%%" a literal '%'); false when it has none
bool splitFormat(const char* fmt, std::vector<std::string>& lits, std::vector<char>& convs) {
  lits.assign(1, std::string());
  convs.clear();
  for (const char* p = fmt; *p != '\0'; p++) {
    if (*p != '%') {
      lits.back() += *p;
      continue;
    }
    if (p[1] == '%') {
      lits.back() += '%';
      p++;
      continue;
    }
    const char* q = p + 1;
    while (*q != '\0' && std::strchr("-+ #0123456789.*hlLqjzt", *q) != nullptr) {
      q++;
    }
    if (*q == '\0') {
      break;
    }
    convs.push_back(*q);
    lits.emplace_back();
    p = q;
  }
  return !convs.empty();
}

bool argFits(char conv, const std::string& a) {
  if (a.empty()) {
    return conv == 's';
  }
  if (conv == 's') {
    return true;
  }
  size_t i = (a[0] == '-' || a[0] == '+') ? 1 : 0;
  if (i >= a.size()) {
    return false;
  }
  for (; i < a.size(); i++) {
    const unsigned char c = static_cast<unsigned char>(a[i]);
    const bool ok = conv == 'f' ? (std::isdigit(c) || c == '.') : conv == 'x' || conv == 'X' ? std::isxdigit(c) != 0
                                                                                          : std::isdigit(c) != 0;
    if (conv == 'c') {
      return true;
    }
    if (!ok) {
      return false;
    }
  }
  return true;
}

bool matchAt(const JaFormat& f, size_t k, const std::string& s, size_t pos, std::vector<std::string>& args) {
  const std::string& lit = f.lits[k];
  if (s.compare(pos, lit.size(), lit) != 0) {
    return false;
  }
  pos += lit.size();
  if (k == f.convs.size()) {
    return pos == s.size();
  }
  for (size_t end = pos; end <= s.size(); end++) {
    const std::string a = s.substr(pos, end - pos);
    if (!argFits(f.convs[k], a)) {
      if (f.convs[k] != 's' && !a.empty()) {
        return false; // (a number's digits ran out)
      }
      continue;
    }
    args.push_back(a);
    if (matchAt(f, k + 1, s, end, args)) {
      return true;
    }
    args.pop_back();
  }
  return false;
}
} // namespace

static std::string jpLine(const std::string& line);

static std::string jaFormatFill(const std::string& line) {
  static const std::vector<JaFormat> sFormats = [] {
    std::vector<JaFormat> v;
    const Lang& l = kLangs[kJapanese];
    for (size_t i = 0; i < l.count; i++) {
      JaFormat f;
      if (l.table[i].tr != nullptr && std::strchr(l.table[i].tr, '%') != nullptr &&
          splitFormat(l.table[i].tr, f.lits, f.convs)) {
        f.entry = &l.table[i];
        v.push_back(std::move(f));
      }
    }
    return v;
  }();
  for (const JaFormat& f : sFormats) {
    std::vector<std::string> args;
    if (!matchAt(f, 0, line, 0, args)) {
      continue;
    }
    // the same arguments into the font's form of the format (or its English)
    const char* to = f.entry->game != nullptr ? f.entry->game : f.entry->en;
    std::vector<std::string> lits;
    std::vector<char> convs;
    splitFormat(to, lits, convs);
    if (convs.size() != args.size()) {
      continue;
    }
    // (a format that is only "%s" ("at %s" in ja is "%s") matches every line with the whole line as its
    // argument: jpLine of it came back here without end, GH #120's stack overflow. An argument must be
    // strictly shorter than the line)
    bool shorter = true;
    for (const std::string& a : args) {
      shorter = shorter && a.size() < line.size();
    }
    if (!shorter) {
      continue;
    }
    std::string out = f.entry->game != nullptr ? lits[0] : asciiFold(lits[0].c_str());
    for (size_t k = 0; k < args.size(); k++) {
      out += jpLine(args[k]);
      out += f.entry->game != nullptr ? lits[k + 1] : asciiFold(lits[k + 1].c_str());
    }
    return out;
  }
  return std::string();
}

// one line of UTF-8 for the JP release's font: its own letters, a translation's font form or English, a filled-in
// format's, else a '?' for each letter the font lacks
static std::string jpLine(const std::string& line) {
  std::string form = jaFont(line.c_str());
  if (!form.empty() || line.empty()) {
    return form;
  }
  // (depth guard: its own parts and arguments are shorter lines, so a few levels at most; past that, the font's
  // letters as they are rather than a stack overflow)
  static thread_local int sDepth = 0;
  if (sDepth > 8) {
    return jaFontLoose(line.c_str());
  }
  struct Depth {
    Depth() { sDepth++; }
    ~Depth() { sDepth--; }
  } depth;
  if (const auto it = jaBack().find(line); it != jaBack().end()) {
    portTextFitEnglish(it->second->en, 1);
    return it->second->game != nullptr ? std::string(it->second->game) : asciiFold(it->second->en);
  }
  static std::unordered_map<std::string, std::string> sMade; // (a HUD's row asks every frame)
  if (const auto it = sMade.find(line); it != sMade.end()) {
    return it->second;
  }
  form = jaFormatFill(line);
  // translations joined by " + " or two spaces (the tower's title card "A + B", a HUD's "X  Y"): each part
  for (const char* sep : {" + ", "  "}) {
    if (!form.empty()) {
      break;
    }
    const size_t at = line.find(sep);
    if (at != std::string::npos && at > 0) {
      const std::string a = jpLine(line.substr(0, at)), b = jpLine(line.substr(at + std::strlen(sep)));
      form = a + sep + b;
    }
  }
  if (form.empty()) {
    form = jaFontLoose(line.c_str());
  }
  if (sMade.size() > 512) {
    sMade.clear();
  }
  sMade.emplace(line, form);
  return form;
}

// UTF-8 Japanese as the game's own Shift-JIS (the encoding its tables' names are compiled in on every release:
// an NPC's, a tribe's), or "" for a letter the JP font map lacks (port/include/port/tr.h)
extern "C" void portTextSjis(const char* utf8, char* out, size_t size) {
  if (out == nullptr || size == 0) {
    return;
  }
  const std::string sjis = jaFont(utf8 != nullptr ? utf8 : "");
  std::snprintf(out, size, "%s", sjis.c_str());
}

// well-formed UTF-8 (ASCII alone is too)
static bool utf8Valid(const char* s) {
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(s); *p != '\0';) {
    int n = *p < 0x80 ? 0 : (*p & 0xE0) == 0xC0 && *p >= 0xC2 ? 1 : (*p & 0xF0) == 0xE0 ? 2 : (*p & 0xF8) == 0xF0 && *p <= 0xF4 ? 3 : -1;
    if (n < 0) {
      return false;
    }
    p++;
    for (; n > 0; n--, p++) {
      if ((*p & 0xC0) != 0x80) {
        return false;
      }
    }
  }
  return true;
}

// Paper Cut's text, wherever the game's font draws it: the game's random numbers put back after
// (port/include/port/port_text.h)
extern "C" void portTextForGame(const char* utf8, char* out, size_t size) {
  if (out == nullptr || size == 0) {
    return;
  }
  const char* text = utf8 != nullptr ? utf8 : "";
  std::string shown;
  if (!utf8Valid(text)) {
    // (not UTF-8: text already in the game's encoding, portTrGame's (Shift-JIS on the JP release, Latin-1 or a
    // bundled font's pairs on the others) handed on as it is. Read as UTF-8 it came out "???????(?h?@???G": the
    // Tattle cards' results subtitle on the JP release, J1 cards2_lang_ja)
    shown = text;
  }
  // menus in a language the font can't write (Russian, Korean...): Paper Cut's text there whole in the bundled
  // fonts (font_ext.h), as its translations are; else the font's own letters where it has them all, else the
  // bundled fonts' (a name in Cyrillic), else plain ASCII
  if (shown.empty()) {
    const Packs* p = packs();
    if (extScript(p != nullptr ? baseOf(p, languageIn(p)) : languageIn(p)) && hasWords(text)) {
      shown = extForm(text);
    }
  }
  if (shown.empty()) {
    shown = gameForm(text);
  }
  if (shown.empty() && pastLatin1(text)) {
    shown = extForm(text);
  }
  if (shown.empty() && isJpRelease() && pastLatin1(text)) {
    // the JP release: a Japanese translation with a kanji its font lacks (portTr's UTF-8 handed to the game's font:
    // a HUD row, a notice) would be all '?'. Its English key instead, by the ja table backwards: that key's own
    // font form when ja_game has one, else the English, which the font shows (J2 r59_rerunja tattle_room_ja's
    // "Stand on the pedestal..." came out "????????")
    if (const auto it = jaBack().find(text); it != jaBack().end()) {
      shown = it->second->game != nullptr ? std::string(it->second->game) : asciiFold(it->second->en);
      portTextFitEnglish(it->second->en, 1); // (tests: the font lacks its letters: fit.txt's font-lacks list)
    }
  }
  if (shown.empty() && isJpRelease() && pastLatin1(text)) {
    // (text made of several translations, a notice's lines: each line on its own as above, so one kanji the font
    // lacks costs that line its Japanese, not the whole text (J1 lab_this_week_look_ja: the daily puzzle's notice
    // was all "???"); a filled-in format by its own font form (jpLine: paper_tower2's "Par 0:16" was "?? 0:16");
    // within a line, only the letters the font lacks are '?')
    std::string lines;
    for (const char* at = text;;) {
      const char* nl = std::strchr(at, '\n');
      const std::string line = nl != nullptr ? std::string(at, static_cast<size_t>(nl - at)) : std::string(at);
      lines += jpLine(line);
      if (nl == nullptr) {
        break;
      }
      lines += '\n';
      at = nl + 1;
    }
    shown = lines;
  }
  if (shown.empty()) {
    shown = asciiFold(text);
  }
  size_t n = 0;
  for (size_t i = 0; i < shown.size() && n + 1 < size; i++) {
    const char c = shown[i];
    // (a Shift-JIS pair, or a bundled font's letter's, is never cut in half)
    if (((isJpRelease() && static_cast<unsigned char>(c) >= 0x81) || portFontExtLead(static_cast<unsigned char>(c))) &&
        i + 1 < shown.size()) {
      if (n + 2 >= size) {
        break;
      }
      out[n++] = c;
      out[n++] = shown[++i];
      continue;
    }
    if (c == '{') { // (a button's {TOKEN}, button_markup.h: its '_' is a name's, kept)
      size_t j = i + 1;
      while (j < shown.size() && ((shown[j] >= 'A' && shown[j] <= 'Z') || (shown[j] >= '0' && shown[j] <= '9') ||
                                  shown[j] == '_' || shown[j] == '-')) {
        j++;
      }
      if (j < shown.size() && shown[j] == '}' && j > i + 1 && n + (j - i) + 1 < size) {
        for (; i <= j; i++) {
          out[n++] = shown[i];
        }
        i--;
        continue;
      }
    }
    if (c == '_') {
      // the game's font has no underscore (it drew a space: a folder "grad_remake_music" read "grad remake music",
      // J1 #3 g1c): the bundled fonts' (font_ext.h), a two-byte letter; '_' as before when there is no slot
      char ext[2];
      if (n + 2 < size && portFontExtEncode('_', ext) != 0) {
        out[n++] = ext[0];
        out[n++] = ext[1];
        continue;
      }
    }
    out[n++] = c == '<' ? '(' : c == '>' ? ')' : c;
  }
  out[n] = '\0';
}

extern "C" void portTextFromGame(const char* game, char* out, size_t size) {
  if (out == nullptr || size == 0) {
    return;
  }
  std::string utf8;
  const bool jp = isJpRelease();
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(game != nullptr ? game : ""); *p != '\0'; p++) {
    const unsigned c = *p;
    unsigned cp = c;
    if (c >= 0x80 && !jp && portFontExtLead(c) && p[1] != '\0') {
      // a bundled font's letter (font_ext.h): the character it is
      const int slot = portFontExtSlot(c << 8 | p[1]);
      p++;
      cp = slot >= 0 ? portFontExtCodepoint(slot) : '?';
      cp = cp != 0 ? cp : '?';
    } else if (c >= 0x80 && jp) {
      cp = '?';
      if (((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) && p[1] != '\0') {
        const unsigned sjis = c << 8 | p[1];
        p++;
        if (const int slot = portFontExtSlot(sjis); slot >= 0 && portFontExtCodepoint(slot) != 0) {
          cp = portFontExtCodepoint(slot); // (a bundled font's letter)
        }
        for (const TrJaFontChar& f : kTrJaFontMap) { // (the font's few hundred: by its Shift-JIS)
          if (f.sjis == sjis) {
            cp = f.cp;
            break;
          }
        }
      }
    }
    // (otherwise the US and EU releases' Latin-1: the byte is the code point)
    char enc[4];
    size_t n = 0;
    if (cp < 0x80) {
      enc[n++] = char(cp);
    } else if (cp < 0x800) {
      enc[n++] = char(0xC0 | (cp >> 6));
      enc[n++] = char(0x80 | (cp & 0x3F));
    } else {
      enc[n++] = char(0xE0 | (cp >> 12));
      enc[n++] = char(0x80 | ((cp >> 6) & 0x3F));
      enc[n++] = char(0x80 | (cp & 0x3F));
    }
    if (utf8.size() + n + 1 > size) {
      break; // (never a letter cut in half)
    }
    utf8.append(enc, n);
  }
  std::memcpy(out, utf8.c_str(), utf8.size() + 1);
}

// A game message's text (port/include/port/tr.h): the release's font form as UTF-8
extern "C" const char* portTrMessage(const char* english) {
  if (english == nullptr) {
    return nullptr;
  }
  const char* game = portTrGameNoPlayAs(english);
  thread_local std::string sRing[64];
  thread_local unsigned sAt;
  std::string& slot = sRing[sAt++ % 64];
  slot.assign(std::strlen(game) * 2 + 1, '\0'); // (a Latin-1 byte is two in UTF-8; a Shift-JIS pair three)
  portTextFromGame(game, slot.data(), slot.size());
  slot.resize(std::strlen(slot.c_str()));
  return slot.c_str();
}

// A game message's UTF-8 in the JP release's Shift-JIS (port/mods/mods.cpp's toGameText): ASCII as it is
// (the message's tags with it), a letter of the JP font as its pair, any other as asciiFold makes it (a
// Latin letter without its accent, else '?')
std::string portTrJaMessage(const std::string& utf8) {
  std::string out;
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(utf8.c_str()); *p != '\0';) {
    if (*p < 0x80) {
      out += static_cast<char>(*p++);
      continue;
    }
    const unsigned char* start = p;
    const unsigned cp = nextChar(p);
    const auto* end = kTrJaFontMap + sizeof(kTrJaFontMap) / sizeof(kTrJaFontMap[0]);
    const auto* it = std::lower_bound(kTrJaFontMap, end, cp, [](const TrJaFontChar& c, unsigned v) { return c.cp < v; });
    char code[2];
    if (it != end && it->cp == cp) {
      out += static_cast<char>(it->sjis >> 8);
      out += static_cast<char>(it->sjis & 0xFF);
    } else if (cp > 0xFF && portFontExtEncode(cp, code)) {
      out.append(code, 2); // (a letter past Latin-1 the font lacks, Cyrillic or Hangul: the bundled fonts')
    } else {
      out += asciiFold(std::string(reinterpret_cast<const char*>(start), size_t(p - start)).c_str());
    }
  }
  return out;
}

// The same on the US and EU releases (port/mods/mods.cpp's toGameText there): Latin-1, a letter past it the
// bundled fonts' (font_ext.h), else '?'
std::string portTrUsMessage(const std::string& utf8) {
  std::string out;
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(utf8.c_str()); *p != '\0';) {
    const unsigned cp = nextChar(p);
    char code[2];
    if (cp < 0x100) {
      out += static_cast<char>(cp);
    } else if (portFontExtEncode(cp, code)) {
      out.append(code, 2);
    } else {
      out += '?';
    }
  }
  return out;
}

extern "C" const char* portTrGameNoPlayAs(const char* english) {
  if (english == nullptr) {
    return nullptr;
  }
  const char* shown = portTextOwn(trGame(english));
  portTextFitKey(english, shown);
  return shown;
}

namespace {
std::mutex sExtMutex;

// every letter a language's translations use given its slot at once (font_ext.h), the first time one of its
// texts is drawn in the bundled fonts: the pages are made once, not a few letters at a time
void extEnsure(int lang, const PackLang* pack) {
  static bool sDone[kLangCount + kMaxPackLangs];
  if (lang < 0 || lang >= kLangCount + kMaxPackLangs || sDone[lang]) {
    return;
  }
  sDone[lang] = true;
  std::set<unsigned> cps;
  const auto add = [&](const char* text) {
    for (const unsigned char* q = reinterpret_cast<const unsigned char*>(text); *q != '\0';) {
      if (const unsigned cp = nextChar(q); cp > ' ') {
        cps.insert(cp);
      }
    }
  };
  if (lang < kLangCount) {
    for (size_t i = 0; i < kLangs[lang].count; i++) {
      add(kLangs[lang].table[i].tr);
    }
  }
  if (pack != nullptr) {
    for (const auto& [en, tr] : pack->tr) {
      add(tr.c_str());
    }
  }
  char code[2];
  for (unsigned cp : cps) {
    portFontExtEncode(cp, code); // (a letter the fonts lack, or past the slots: its texts stay English)
  }
}

// english's translation tr (language lang's, a pack's or built in) whole in the bundled fonts' letters, kept for
// good (a language's texts are a known number); NULL when it can't be (English is shown)
const char* extKept(int lang, const char* english, const std::string& tr, const PackLang* pack) {
  std::lock_guard<std::mutex> lock(sExtMutex);
  static std::unordered_map<std::string, std::string> sKept[kLangCount + kMaxPackLangs];
  if (lang < 0 || lang >= kLangCount + kMaxPackLangs) {
    return nullptr;
  }
  auto& kept = sKept[lang];
  auto it = kept.find(english);
  if (it == kept.end()) {
    extEnsure(lang, pack);
    it = kept.emplace(english, extForm(tr.c_str())).first;
  }
  return it->second.empty() ? nullptr : it->second.c_str();
}

// a non-Japanese translation on the JP release where its font has every letter (plain ASCII), kept
const char* jpLatinKept(int lang, const char* english, const char* tr) {
  std::lock_guard<std::mutex> lock(sExtMutex);
  static std::unordered_map<std::string, std::string> sKept[kLangCount];
  auto& kept = sKept[lang];
  auto it = kept.find(english);
  if (it == kept.end()) {
    it = kept.emplace(english, jaFont(tr)).first;
  }
  return it->second.empty() ? nullptr : it->second.c_str();
}
} // namespace

static const char* trGame(const char* english) {
  dump(english);
  const bool jp = isJpRelease();
  const Packs* p = packs();
  const int lang = languageIn(p);
  const int base = p != nullptr ? baseOf(p, lang) : lang;
  if (p != nullptr && p->forLang[lang] != nullptr) {
    const PackLang* pack = p->forLang[lang];
    // a pack's text, where the release's font has every character of it (a Latin language's)
    const TextMap& game = pack->game;
    if (auto it = game.find(std::string_view(english)); it != game.end() && !extScript(base)) {
      return it->second.c_str();
    }
    // else the bundled fonts' (a pack's Russian or Korean, or one of the 0.6.0 languages changed by a pack)
    if (auto it = pack->tr.find(std::string_view(english)); it != pack->tr.end()) {
      if (const char* s = extKept(lang, english, it->second, pack)) {
        return s;
      }
    }
  }
  // the JP release's font: Shift-JIS (Japanese or plain English); the others': Latin-1; a language the font
  // can't write (Russian, Korean...), or a Latin one on the JP release: the bundled fonts' (font_ext.h)
  if (base != 0 && base != kJapanese) {
    const TrEntry* e = find(base, english);
    if (e != nullptr) {
      if (!extScript(base) && !jp && e->game != nullptr) {
        return e->game;
      }
      if (!extScript(base) && jp) {
        if (const char* s = jpLatinKept(base, english, e->tr)) {
          return s;
        }
      }
      if (const char* s = extKept(base, english, e->tr, p != nullptr ? p->forLang[base] : nullptr)) {
        return s;
      }
    }
    if (hasWords(english)) {
      portTextFitEnglish(english, e != nullptr); // (tests: no translation, or none its font shows)
    }
    miss(base, e != nullptr ? "font" : "game", english);
  } else if (base == kJapanese && jp) {
    if (const TrEntry* e = find(base, english); e != nullptr && e->game != nullptr) {
      return e->game;
    }
    const bool translated = find(base, english) != nullptr;
    if (hasWords(english)) {
      portTextFitEnglish(english, translated); // (tests: no translation, or none its font shows)
    }
    if (std::strcmp(english, "\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E") != 0) { // (made the font's below)
      miss(base, translated ? "font" : "game", english);
    }
  }
  // the English (or a text with no table entry), made the font's once: Latin-1, or on the JP release
  // its font's Shift-JIS where it has every letter (a name typed in Japanese), else ASCII (its font has
  // no accented letters: the language names' are written without, as "Francais"). Kept by the text, not
  // by its pointer: a caller's buffer (a row label made from a count or a name) holds a new text each
  // time, and a cache by pointer gave its first one back for good (0.6.0). Node-based, so a text given
  // out stays where it is; one made as it is shown (a count) past 4096 goes to a ring instead.
  std::lock_guard<std::mutex> lock(sMutex);
  static std::unordered_map<std::string, std::string> sCache;
  auto it = sCache.find(std::string(english));
  if (it != sCache.end()) {
    return it->second.c_str();
  }
  std::string l;
  if (std::strcmp(english, "\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E") == 0) { // "Japanese" in Japanese (the language choice)
    l = jp ? "\x82\xC9\x82\xD9\x82\xF1\x82\xB2" : "Japanese"; // (its third kanji isn't in the JP font: in kana)
  } else if (jp) {
    l = jaFont(usSpelling(english)); // (the English shown: US spellings; the cache stays by the key)
    if (l.empty() && pastLatin1(english)) {
      l = extForm(english); // (a name in its own script, the language choice's "Русский": the bundled fonts')
    }
    if (l.empty()) {
      l = asciiFold(usSpelling(english));
    }
  } else {
    l = latin1(usSpelling(english));
    if (l.empty()) {
      l = extForm(english);
    }
  }
  if (l.empty()) {
    l = english;
  }
  constexpr size_t kCacheCap = 4096;
  if (sCache.size() < kCacheCap) {
    return sCache.emplace(std::string(english), std::move(l)).first->second.c_str();
  }
  static std::string sRing[64];
  static unsigned sAt;
  std::string& slot = sRing[sAt++ % 64];
  slot = std::move(l);
  return slot.c_str();
}

// --- Language packs: the Mods tab's part (port/settings/features/lang_packs.cpp) ---

extern "C" void portTrInit(const char* userPath) {
  if (userPath != nullptr) {
    sUserDir = userPath;
  }
}

// the user folder portTrInit was given ("" before): launcher_style.cpp's look at settings.txt
extern "C" const char* portTrUserDir(void) {
  return sUserDir.c_str();
}

extern "C" int portTrPackCount(void) {
  const Packs* p = packs();
  return p != nullptr ? static_cast<int>(p->packs.size()) : 0;
}

extern "C" const PortTrPackInfo* portTrPack(int i) {
  const Packs* p = packs();
  return p != nullptr && i >= 0 && i < static_cast<int>(p->packs.size()) ? &p->packs[i].info : nullptr;
}

extern "C" void portTrReloadPacks(void) {
  std::lock_guard<std::mutex> lock(sPackMutex);
  adopt(loadPacks());
}

extern "C" int portTrPacksNeedRestart(void) {
  const Packs* p = sPacks.load();
  if (p == nullptr || !sFontsBuilt) {
    return 0;
  }
  // the menu language chosen since the fonts were made: its letters (Korean's, Russian's) from the next start
  if (const int base = baseOf(p, languageIn(p)); base > 0 && base < kLangCount && kLangGlyphs[base] != nullptr) {
    for (const ImWchar* r = kLangGlyphs[base]; r[0] != 0; r += 2) {
      for (unsigned c = r[0]; c <= r[1]; c++) {
        if (sAtlasChars.count(static_cast<ImWchar>(c)) == 0) {
          return 1;
        }
      }
    }
  }
  for (const auto& l : p->langs) {
    for (ImWchar c : l->chars) {
      if (sAtlasChars.count(c) == 0) {
        return 1; // letters the page's fonts weren't given: they are made at the start
      }
    }
  }
  return 0;
}

// the page's fonts cleared to be made again while running (launcher_style.cpp's portUiFontsFrame): the letters
// they were given are counted again as portTrMergeFonts gives them
void portTrFontsCleared() {
  sAtlasChars.clear();
}

extern "C" void portTrSettingsSync(void) {
  if (sChoice == nullptr) {
    return;
  }
  const Packs* p = packs(); // (matched to settings.txt's choice first)
  const int c = *sChoice;
  int key = 0;
  if (p != nullptr && c >= 1 + kLangCount && c - 1 < languageCount(p)) {
    key = codeKey(p->forLang[c - 1]->code);
  } else if (p == nullptr && c >= 1 + kLangCount) {
    key = *sPackKey; // packs not read yet: as it was
  } else if (c >= 1 && c <= kLangCount && *sPackKey != 0 && codeKey(kLangs[c - 1].code) == *sPackKey) {
    key = *sPackKey; // a built-in language a pack named before (0.5.1's): kept, so 0.5.1 again finds its pack
  }
  *sPackKey = key;
}

namespace {
std::string escapeLine(const std::string& s) {
  std::string out;
  for (char c : s) {
    out += c == '\n' ? std::string("\\n") : std::string(1, c);
  }
  return out;
}
} // namespace

extern "C" const char* portTrWriteTemplate(int* added) {
  static std::string sPath;
  if (added != nullptr) {
    *added = 0;
  }
  const std::string user = userDir();
  if (user.empty()) {
    return nullptr;
  }
  const std::string mods = user + "/mods";
  const std::string pack = mods + "/my-language";
  const std::string dir = pack + "/lang";
  SDL_CreateDirectory(mods.c_str());
  SDL_CreateDirectory(pack.c_str());
  SDL_CreateDirectory(dir.c_str());

  // every English text: the built-in tables' (what TTYD_TR_DUMP found) and those asked for this run
  std::set<std::string> all;
  for (int k = 1; k < kLangCount; k++) {
    for (size_t i = 0; i < kLangs[k].count; i++) {
      all.insert(kLangs[k].table[i].en);
    }
  }
  {
    std::lock_guard<std::mutex> lock(sMutex);
    all.insert(sSeen.begin(), sSeen.end());
  }
  const std::string path = dir + "/strings.txt";
  bool exists = false;
  const std::string have = readText(path, &exists);
  std::string out;
  if (exists) {
    // already there: only the texts it lacks, at its end
    TextMap pairs;
    std::set<std::string> mine;
    std::string problems;
    const Parsed r = parseLang(have, "strings.txt", pairs, mine, problems);
    for (const std::string& en : r.english) {
      all.erase(en);
    }
    if (all.empty()) {
      sPath = path;
      return sPath.c_str();
    }
    out = have;
    if (!out.empty() && out.back() != '\n') {
      out += '\n';
    }
    out += "\n# New texts to translate\n\n";
  } else {
    out = "# Paper Cut's own menus: each English text, then its translation on the empty line under it\n"
          "# (docs/LANGUAGE_PACKS.md). A text left empty stays English. Keep %s, %d and \\n as they are.\n\n";
  }
  for (const std::string& en : all) {
    if (en.empty() || en[0] == '#' || en.find('\r') != std::string::npos) {
      continue; // (a line the format can't hold)
    }
    out += escapeLine(en) + "\n\n\n";
    if (added != nullptr) {
      (*added)++;
    }
  }
  // (whole or not at all: a full disk mustn't cut a translator's own strings.txt short)
  if (!portfile::writeAll(path, out.data(), out.size())) {
    return nullptr;
  }
  const std::string head = dir + "/pack.txt";
  if (!SDL_GetPathInfo(head.c_str(), nullptr)) {
    {
      const char* text = "# A language pack (docs/LANGUAGE_PACKS.md)\n"
                         "# name: the language in its own words, as the Menu language list shows it\n"
                         "name=My language\n"
                         "# code: the language's code (pt, uk, el...); a built-in one (en, de, fr, es, it, ja,\n"
                         "# pt-br, ru, pl, nl, zh-hans, ko)\n"
                         "# changes that language's texts instead\n"
                         "code=xx\n"
                         "for=menus\n"
                         "# fallback=es: a text this pack lacks shown in that built-in language, not English\n"
                         "# font=myfont.ttf: a font in this folder for letters Paper Cut's fonts lack (they have Latin,\n"
                         "# Cyrillic, Greek, Korean and Chinese)\n";
      portfile::writeAll(head, text, std::strlen(text)); // (whole or not at all)
    }
  }
  sPath = path;
  return sPath.c_str();
}
