// Link your Super Paper Mario (a Lab, "spm_link": while it's a Lab, its rows are in Labs; once it graduates,
// Games and mods > Super Paper Mario, and Your games; port/include/port/spm.h):
// the player's own Dolphin-extracted folder, or an RVZ or WIA file of their own disc, picked with the system's
// dialogs or found in the user folder and Downloads. A plain .iso or .wbfs is refused (its data is encrypted;
// Paper Cut never decrypts). The settings page has a section; the Start menu has the same as a form in the game's
// own menu (the link's state, the pickers, what was found, Unlink, the music), so a controller alone links one.
#include "../settings_ui.h"
#include "port/font_ext.h" // portTextLead
#include "port/labs.h"
#include "port/link_wait.h"
#include "port/offscreen.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/wii_disc.h"
#include "port/your_games.h"
#ifdef __ANDROID__
#include "port/android_pc.h"
#endif

#include <SDL3/SDL.h>
#include <imgui.h>

#include <atomic>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace {

std::mutex& sLock = *new std::mutex;
std::string& sPicked = *new std::string; // a picker's answer (sLock), linked on the game's thread
std::string& sPickError = *new std::string;
std::atomic<bool> sPending{false};
std::atomic<bool> sPicking{false};
bool sAndroidPicking = false;
// the last outcome in English (portTr'd where shown), kept as a stable string
std::string sOutcome;
int sNoticeFrames = 0; // (game frames the last link's notice stays up: counted down as it is posted, so a
                       // fast-forwarded game shows it as long as a played one)

void SDLCALL picked(void*, const char* const* files, int) {
  std::lock_guard<std::mutex> lock(sLock);
  if (files == nullptr) {
    char why[1024];
    portPickerError(why, sizeof(why), nullptr);
    sPickError = why;
    sPending = true;
  } else if (files[0] != nullptr) {
    sPicked = files[0];
    sPending = true;
  }
  sPicking = false;
}

int sLastCode = -1; // the last try's outcome (PORT_SPM_LINKED, a WII_DISC_* or PORT_SPM_* code), -1 none yet
std::string sLastPath; // and what was picked for it

// a link: read behind the link's stage (port/include/port/link_wait.h), the window drawing all along (a
// folder Android's picker gave is listed whole first); what it did, set back on the frame's thread
struct LinkJob {
  std::string path;
  int code = -1;
  char why[512] = "";
};

void linkWork(void* user) {
  LinkJob& j = *static_cast<LinkJob*>(user);
  j.code = portSpmLinkPath(j.path.c_str(), j.why, sizeof(j.why));
}

void linkDone(void* user, int) {
  LinkJob* j = static_cast<LinkJob*>(user);
  const int r = j->code;
  const std::string& path = j->path;
  sLastCode = r;
  sLastPath = path;
  sOutcome = j->why;
  if (r == PORT_SPM_LINKED) {
    sNoticeFrames = 165; // (2.75 s, as long as an achievement's)
    std::printf("[spm] linked from the menu: %s\n", path.c_str());
    std::fflush(stdout);
  }
  delete j;
}

void linkNow(const std::string& path) {
  portLinkLater("Linking Super Paper Mario", linkWork, linkDone, new LinkJob{path}, 0);
}

// on the page's or the game's thread: what a picker answered
void work() {
#ifdef __ANDROID__
  if (sAndroidPicking) {
    char tree[1024];
    const int state = portAndroidPickedTree(tree, sizeof(tree));
    if (state != 0) {
      sAndroidPicking = false;
      if (state == 1) {
        linkNow(tree);
      }
    }
  }
#endif
  if (!sPending) {
    return;
  }
  std::string path, error;
  {
    std::lock_guard<std::mutex> lock(sLock);
    path.swap(sPicked);
    error.swap(sPickError);
    sPending = false;
  }
  if (!error.empty()) {
    sOutcome = error;
  } else if (!path.empty()) {
    linkNow(path);
  }
}

// tests: $TTYD_SPM_PICK answers either picker as the player would (a path; a plain .iso is refused by its name,
// never opened, so "x.iso" shows the refusal without a file)
bool testPick() {
  const char* want = SDL_getenv("TTYD_SPM_PICK");
  if (want == nullptr || want[0] == '\0') {
    return false;
  }
  std::printf("[spm] picker (TTYD_SPM_PICK): %s\n", want);
  std::fflush(stdout);
  std::lock_guard<std::mutex> lock(sLock);
  sPicked = want;
  sPending = true;
  return true;
}

void pickFolder() {
  if (testPick()) {
    return;
  }
  if (!portOffscreen() && sPicking.exchange(true)) {
    return;
  }
#ifdef __ANDROID__
  sPicking = false;
  sAndroidPicking = portAndroidPickTree() != 0;
  if (!sAndroidPicking) {
    sOutcome = "Couldn't open the folder picker.";
  }
#else
  portShowOpenFolderDialog(picked, nullptr, SDL_GetKeyboardFocus(), nullptr, false);
#endif
}

void pickFile() {
  static SDL_DialogFileFilter kFilters[] = {{nullptr, "rvz;wia"}, {nullptr, "*"}};
  kFilters[0].name = portTr("RVZ or WIA disc image");
  kFilters[1].name = portTr("All files");
  if (testPick()) {
    return;
  }
  if (!portOffscreen() && sPicking.exchange(true)) {
    return;
  }
  portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilters, 2, nullptr, false);
}

// what's ready to link without a dialog: <user>/spm_disc (a folder), RVZ/WIA files in the user folder and Downloads,
// only those that are Super Paper Mario (their game ID looked at once each: portSpmIsCandidate). $TTYD_SPM_FIND_IN
// (tests): the folders looked in instead (';'-separated), so a test never lists a tester's own Downloads.
std::vector<std::string> sFound;
std::map<std::string, bool>& sChecked = *new std::map<std::string, bool>;
Uint64 sFoundAt = 0;

bool isSpm(const std::string& path) {
  auto it = sChecked.find(path);
  if (it == sChecked.end()) {
    it = sChecked.emplace(path, portSpmIsCandidate(path.c_str()) != 0).first;
  }
  return it->second;
}

void lookFor() {
  if (sFoundAt != 0 && SDL_GetTicks() - sFoundAt < 3000) {
    return;
  }
  sFoundAt = SDL_GetTicks();
  sFound.clear();
  std::vector<std::string> dirs;
  if (const char* env = SDL_getenv("TTYD_SPM_FIND_IN")) {
    std::string list = env;
    for (size_t at = 0; at <= list.size();) {
      const size_t end = list.find(';', at);
      const std::string one = list.substr(at, end == std::string::npos ? std::string::npos : end - at);
      if (!one.empty()) {
        dirs.push_back(one);
      }
      if (end == std::string::npos) {
        break;
      }
      at = end + 1;
    }
  } else {
    dirs.push_back(portSettingsUserPath());
    if (const char* d = SDL_GetUserFolder(SDL_FOLDER_DOWNLOADS)) {
      dirs.push_back(d);
    }
  }
  for (const std::string& dir : dirs) {
    SDL_PathInfo info;
    const std::string folder = dir + "/spm_disc";
    if (SDL_GetPathInfo(folder.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY && isSpm(folder)) {
      sFound.push_back(folder);
    }
    int n = 0;
    char** files = SDL_GlobDirectory(dir.c_str(), "*.*", SDL_GLOB_CASEINSENSITIVE, &n);
    for (int i = 0; files != nullptr && i < n && sFound.size() < 6; i++) {
      const std::string name = files[i];
      const std::string ext = name.size() > 4 ? name.substr(name.size() - 4) : "";
      const std::string path = dir + "/" + name;
      if ((SDL_strcasecmp(ext.c_str(), ".rvz") == 0 || SDL_strcasecmp(ext.c_str(), ".wia") == 0) &&
          isSpm(path)) {
        sFound.push_back(path);
      }
    }
    SDL_free(files);
  }
}

// the game's font: plain ASCII only (a < would start a tag)
void gameText(const std::string& in, char* out, size_t size) {
  std::string s;
  for (const char c : in) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (u >= 0x80 && u < 0xC0) {
      continue;
    }
    s += u < 0x20 || u >= 0x7F || c == '<' || c == '>' ? '?' : c == '_' ? ' ' : c;
  }
  if (s.size() + 1 > size) {
    s = "..." + s.substr(s.size() - (size - 4));
  }
  std::snprintf(out, size, "%s", s.c_str());
}

// text already in the game's encoding (a Pixl's name: plain letters, or a Japanese disc's Shift-JIS on the
// Japanese release; a partner's name from the game's own text), copied as it is: gameText would turn each Shift-JIS
// byte into a '?'. Too long: cut at a whole character, never inside a two-byte one.
void gameTextAsIs(const std::string& in, char* out, size_t size) {
  size_t k = 0;
  while (k < in.size()) {
    const unsigned char u = static_cast<unsigned char>(in[k]);
    const size_t w = portTextLead(u) ? 2 : 1; // (the JP release's Shift-JIS, Paper Cut's own letters: font_ext.h)
    if (k + w + 1 > size || k + w > in.size()) {
      break;
    }
    k += w;
  }
  std::snprintf(out, size, "%.*s", static_cast<int>(k), in.c_str());
  for (char* p = out; *p != '\0'; p++) {
    const unsigned char u = static_cast<unsigned char>(*p);
    if (portTextLead(u)) {
      p += p[1] != '\0'; // (the second byte of a two-byte character is never a tag)
    } else if (*p == '<' || *p == '>') {
      *p = '?';
    }
  }
}

void setMusic(int on) {
  if (int* k = portSettingsFind("spm_music")) {
    *k = on;
  }
  if (on != 0) { // (one soundtrack at a time, as music.cpp's Soundtrack row sets them)
    for (const char* key : {"pm64_music", "remake_music", "ss_music", "music_shuffle", "music_shuffle_custom"}) {
      if (int* k = portSettingsFind(key)) {
        *k = 0;
      }
    }
    if (int* k = portSettingsFind("custom_music")) {
      *k = 1;
    }
  }
  portSettingsApply();
  portSettingsSave();
}

constexpr const char kAbout[] =
    "Your own Super Paper Mario: a folder you extracted from your own disc with Dolphin, or an RVZ or WIA file of "
    "it. It's read on this device only; nothing from it is copied, uploaded or shared. A plain .iso or .wbfs file "
    "can't be used: its game data is encrypted.";

// --- The settings page's section ---

void section(int) {
  work();
  if (portSpmLinked()) {
    ImGui::TextWrapped(portTr("Linked: Super Paper Mario (%s, %s)."),
                       portTr(portSpmRegion()[0] != '\0' ? portSpmRegion() : "release unknown"),
                       portTr(portSpmKindName()));
    ImGui::TextWrapped(portTr("%d music tracks, %d models"), portSpmTrackCount(), portSpmModelCount());
  } else {
    ImGui::TextWrapped("%s", portTr("Not linked."));
  }
  if (portui::button(portTrLabel("Choose a folder...##spm_folder"))) {
    pickFolder();
  }
  portui::sameLineOrButton(portTrLabel("Choose an RVZ or WIA file...##spm_file"));
  if (portui::button(portTrLabel("Choose an RVZ or WIA file...##spm_file"))) {
    pickFile();
  }
  if (portSpmLinked()) {
    portui::sameLineOrButton(portTrLabel("Unlink##spm_unlink"));
    if (ImGui::Button(portTrLabel("Unlink##spm_unlink"))) {
      portSpmUnlink();
      sOutcome = "Unlinked.";
    }
  }
  if (!sOutcome.empty()) {
    ImGui::TextWrapped("%s", portTr(sOutcome.c_str()));
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr(kAbout));
  ImGui::PopStyleColor();
  portYourGamesPointer("spm");
}

// --- The Start menu's form (the game's own menu) ---

enum { kRowState = 1, kRowOutcome, kRowFolder, kRowFile, kRowUnlink, kRowMusic, kRowPixl, kRowPixlPartner,
       kRowPartyHeading, kRowPartyHost = 20, kRowFound = 100 }; // (kRowPartyHost + partner - 1: the Pixl party's rows)
constexpr const char kPixlNote[] = "This Pixl floats beside Mario in the field. Left and right choose.";
constexpr const char kPixlPartnerNote[] =
    "This Pixl fights in the place of the partner shown, with that partner's moves. Left and right choose.";
constexpr const char kPartyHostNote[] =
    "This Pixl takes this partner's place in the field and in battle, with the partner's own abilities and moves. "
    "Left and right choose.";
constexpr const char kStateNote[] = "Your own Super Paper Mario, read on this device only.";
constexpr const char kFolderNote[] = "Pick the folder Dolphin extracted from your disc.";
constexpr const char kFileNote[] = "Pick an RVZ or WIA file of your disc.";
constexpr const char kFoundNote[] = "Your Super Paper Mario, found on this device. Choose it to link it.";
constexpr const char kUnlinkNote[] = "Paper Cut stops reading it. Nothing in it changes.";
constexpr const char kMusicNote[] = "Its music plays in the field and in battle (also Audio > Soundtrack).";

// the rows: the link's state first (and what the last try did), then, once linked, its music, so the link's
// outcome and what it gives are together at the top; then the pickers, what was found, Unlink
int formRows(PortPauseRow* out, int max) {
  work();
  lookFor();
  int n = 0;
  if (max < 10) {
    return 0;
  }
  const bool linked = portSpmLinked() != 0;
  out[n] = portPauseRow("Your Super Paper Mario", kStateNote, linked ? nullptr : "Not linked", kRowState);
  if (linked) {
    std::string v = portTrGame("Linked");
    if (portSpmRegion()[0] != '\0') {
      v += std::string(" (") + portTrGame(portSpmRegion()) + ")";
    }
    gameTextAsIs(v, out[n].value, sizeof(out[n].value)); // (portTrGame's: the game's encoding already, J2 "Verkn?pft")
  }
  n++;
  if (!sOutcome.empty()) {
    PortPauseRow r = portPauseRow(nullptr, nullptr, nullptr, kRowOutcome, PORT_PAUSE_ROW_DIM);
    gameTextAsIs(portTrGame(sOutcome.c_str()), r.text, sizeof(r.text));
    out[n++] = r;
  }
  const int* music = portSettingsFind("spm_music");
  if (linked && music != nullptr) {
    out[n++] = portPauseRow("Super Paper Mario music", kMusicNote, *music != 0 ? "On" : "Off", kRowMusic);
  }
  // (the Pixl party, a Lab of its own: a row for each partner's place, the partner's name as the game has it, the
  // Pixl in it as the disc has it; with it on, the two rows below are folded into it)
  const bool party = linked && portSpmPixlPartyOn() != 0;
  if (party && n < max - 9) {
    out[n++] = portPauseRow("Pixls in the partners' places", nullptr, nullptr, kRowPartyHeading, PORT_PAUSE_ROW_HEADING);
    for (int host = 1; host <= 7; host++) {
      const int which = portSpmPixlOnHost(host);
      PortPauseRow r = portPauseRow(nullptr, kPartyHostNote, nullptr, kRowPartyHost + host - 1);
      std::snprintf(r.text, sizeof(r.text), "%s", portSpmPartnerName(host)); // (the game's own text, as it is)
      if (which > 0) {
        gameTextAsIs(portSpmPixlName(which), r.value, sizeof(r.value));
      } else {
        std::snprintf(r.value, sizeof(r.value), "%s", portSpmPartnerName(host)); // (the partner itself)
      }
      out[n++] = r;
    }
  }
  const int* pixl = portSettingsFind("spm_pixl");
  if (linked && !party && portLabOn("spm_pixls") && pixl != nullptr) {
    PortPauseRow r = portPauseRow("Following Pixl", kPixlNote, *pixl > 0 ? nullptr : "Off", kRowPixl);
    if (*pixl > 0) {
      gameTextAsIs(portSpmPixlName(*pixl), r.value, sizeof(r.value));
    }
    out[n++] = r;
  }
  // (its Pixls as battle partners, a Lab of their own: the Pixl, then whose place it takes, both names as the
  // games have them)
  const int* partner = portSettingsFind("spm_pixl_partner");
  if (linked && !party && portLabOn("spm_pixl_partners") && partner != nullptr) {
    PortPauseRow r = portPauseRow("Pixl in battle", kPixlPartnerNote, *partner > 0 ? nullptr : "Off", kRowPixlPartner);
    if (*partner > 0) {
      gameTextAsIs(std::string(portSpmPixlName(*partner)) + " (" + portSpmPixlHostName(*partner) + ")", r.value,
               sizeof(r.value));
    }
    out[n++] = r;
  }
  out[n++] = portPauseRow("Choose a folder...", kFolderNote, nullptr, kRowFolder);
  out[n++] = portPauseRow("Choose an RVZ or WIA file...", kFileNote, nullptr, kRowFile);
  for (size_t i = 0; i < sFound.size() && n < max - 1; i++) {
    const std::string& path = sFound[i];
    const size_t slash = path.find_last_of("/\\");
    // (the one linked stays in its place, said as linked: the cursor on it stays there)
    const bool isLinked = linked && path == portSpmSource();
    PortPauseRow r = portPauseRow(isLinked ? "Linked" : "Link", isLinked ? kStateNote : kFoundNote, nullptr,
                                  kRowFound + int(i));
    gameText(path.substr(slash == std::string::npos ? 0 : slash + 1), r.value, sizeof(r.value));
    out[n++] = r;
  }
  if (linked && n < max) {
    out[n++] = portPauseRow("Unlink", kUnlinkNote, nullptr, kRowUnlink, PORT_PAUSE_ROW_CONFIRM);
  }
  return n;
}

// a link just made: said for a few seconds, in the game's own window, at the very top, its foot clear of the Start
// menu's tabs (where the link is made: the stack's top place ran over the tabs, and lower the menu, drawn over the
// kit's windows, hides it)
#define LINKED_NOTICE_FOOT 204.0f
void linkedNotice() {
  if (sNoticeFrames <= 0 || !portSpmLinked()) {
    sNoticeFrames = 0;
    return;
  }
  sNoticeFrames--;
  portUiPostNoticeY("spmlinked", LINKED_NOTICE_FOOT, PORT_UI_SOUND | PORT_UI_ENGLISH, "Super Paper Mario linked.");
}

const char* formAct(int id, int dir) {
  if (id == kRowPixl) {
    const int count = PORT_SPM_PIXLS;
    const int step = dir < 0 ? -1 : 1; // (A goes on to the next, as right does)
    if (int* pixl = portSettingsFind("spm_pixl")) {
      *pixl = (*pixl + step + count + 1) % (count + 1);
      portSettingsApply();
      portSettingsSave();
      std::printf("[spm] Following Pixl: %s (the Start menu)\n", *pixl > 0 ? portSpmPixlName(*pixl) : "off");
      std::fflush(stdout);
    }
    return nullptr;
  }
  if (id >= kRowPartyHost && id < kRowPartyHost + 7) {
    const int host = id - kRowPartyHost + 1;
    // the place's picks: the partner itself, then its Pixls that are here. The pick is the one worn (the save's,
    // port/members.h), which the field, the battle and this row read; spm_pixl_on_<host> alone is only read when
    // an old file's picks are carried over, so stepping it changed nothing
    int picks[PORT_SPM_PIXLS + 1];
    int n = 0, at = 0;
    picks[n++] = 0;
    for (int k = 1; k <= portSpmPixlCountOn(host) && n <= PORT_SPM_PIXLS; k++) {
      const int i = portSpmPixlNthOn(host, k);
      if (i > 0 && portSpmPixlAvailable(i)) {
        picks[n++] = i;
      }
    }
    const int now = portSpmPixlOnHost(host);
    for (int j = 0; j < n; j++) {
      if (picks[j] == now) {
        at = j;
      }
    }
    const int which = picks[(at + (dir < 0 ? n - 1 : 1)) % n]; // (A goes on to the next, as right does)
    portPartnerLookWear(host, which > 0 ? PORT_LOOK_PIXL + which : 0);
    portSpmPixlWear(host, which); // (the setting kept in step)
    portSettingsSave();
    std::printf("[spm] Pixl party: %s in partner %d's place (the Start menu)\n",
                which > 0 ? portSpmPixlName(which) : "the partner itself", host);
    std::fflush(stdout);
    return nullptr;
  }
  if (id == kRowPixlPartner) {
    if (int* partner = portSettingsFind("spm_pixl_partner")) {
      const int step = dir < 0 ? -1 : 1; // (A goes on to the next, as right does)
      int k = *partner;
      for (int tries = 0; tries <= PORT_SPM_PIXLS; tries++) { // (past the Pixls that don't fight: Tiptron)
        k = (k + step + PORT_SPM_PIXLS + 1) % (PORT_SPM_PIXLS + 1);
        if (k == 0 || portSpmPixlHost(k) > 0) {
          break;
        }
      }
      *partner = k;
      portSettingsApply();
      portSettingsSave();
      std::printf("[spm] Pixl in battle: %s (the Start menu)\n", k > 0 ? portSpmPixlName(k) : "off");
      std::fflush(stdout);
    }
    return nullptr;
  }
  if (id == kRowMusic) {
    const int* music = portSettingsFind("spm_music");
    setMusic(music != nullptr && *music == 0 ? 1 : 0);
    std::printf("[spm] Super Paper Mario music: %s (the Start menu)\n", music != nullptr && *music != 0 ? "on" : "off");
    std::fflush(stdout);
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRowFolder) {
    pickFolder();
  } else if (id == kRowFile) {
    pickFile();
  } else if (id == kRowUnlink) {
    portSpmUnlink();
    sOutcome = "Unlinked.";
  } else if (id >= kRowFound && id < kRowFound + int(sFound.size())) {
    const std::string& path = sFound[size_t(id - kRowFound)];
    if (!(portSpmLinked() && path == portSpmSource())) {
      linkNow(path);
    }
  }
  return nullptr;
}

const PortPauseForm kForm = {"Enhancements", "Link Super Paper Mario", formRows, formAct, PORT_PAUSE_FORM_OWN};

const bool kRegistered = [] {
  portSettingsDeclare("spm_music", 0, 0, 1);
  // spm_pixl, spm_pixl_partner and the Pixl party's places (spm_pixl_party_pc.c: there for headless too)
  portSpmPixlDeclare();
  portSettingsAddSection("Enhancements", "Link Super Paper Mario", kAbout, 0, section,
                         "super paper mario spm wii link dolphin rvz wia extracted folder disc pixls tippi music battle partner party");
  portPauseAddForm(&kForm);
  portUiAddPoster(linkedNotice);
  return true;
}();

} // namespace

// Your games (your_games.cpp): this link's pickers, what was found and the last try, for that page
extern "C" void portSpmLinkPickFolder(void) {
  pickFolder();
}

extern "C" void portSpmLinkPickFile(void) {
  pickFile();
}

extern "C" void portSpmLinkWork(void) {
  work();
}

extern "C" const char* portSpmLinkOutcome(void) {
  return sOutcome.c_str();
}

extern "C" int portSpmLinkLastCode(const char** path) {
  if (path != nullptr) {
    *path = sLastPath.c_str();
  }
  return sLastCode;
}

extern "C" const char* portSpmLinkFound(int i) {
  lookFor();
  return i >= 0 && i < int(sFound.size()) ? sFound[size_t(i)].c_str() : nullptr;
}

extern "C" void portSpmLinkNow(const char* path) {
  if (path != nullptr && path[0] != '\0' && !(portSpmLinked() && std::strcmp(path, portSpmSource()) == 0)) {
    linkNow(path);
  }
}

extern "C" void portSpmLinkUnlinkNow(void) {
  portSpmUnlink();
  sOutcome = "Unlinked.";
  sLastCode = -1;
}

extern "C" void portSpmLinkSetMusic(int on) {
  setMusic(on);
}
