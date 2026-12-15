// Music shuffle and your own music (port/include/port/music.h): the Audio
// tab's Soundtrack row, and the music folder: where it is, the files found in it,
// what plays now, and the formats this build reads.
#include "port/music.h"
#include "../settings_ui.h"
#include "port/labs.h"
#include "port/offscreen.h"
#include "port/pause_forms.h"
#include "port/pm64.h"
#include "port/remake_elf.h"
#include "port/remake_music.h"
#include "port/remake_tracks.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/sticker_star.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/your_games.h"
#ifdef __ANDROID__
#include "port/android_pc.h"
#endif

#include <SDL3/SDL.h>
#include <imgui.h>
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

// A stream playing from the remake is named "Remake: <file>"; the remake writes its title (as the Jukebox lists it).
static const char* playingTitle(const char* now) {
  if (now != nullptr && std::strncmp(now, "Remake: ", 8) == 0) {
    const PortRemakeTrack* t = portRemakeTrackTitled(now + 8);
    if (t != nullptr && t->title != nullptr) {
      return t->title;
    }
  }
  return now;
}

namespace {

// a folder as the player's system writes it: on Windows every separator a backslash (a path built as "user" +
// "/remake dump" mixes them); elsewhere a backslash is a name's own letter, so it stays
std::string shownPath(const char* path) {
  std::string s = path != nullptr ? path : "";
#ifdef _WIN32
  for (char& ch : s) {
    if (ch == '/') {
      ch = '\\';
    }
  }
#endif
  return s;
}

// the linked games' songs as the player's own files too (music_pc.c, docs/SOUND.md)
constexpr const char* kLinkedNote = "With Paper Mario 64 or Super Paper Mario linked, their songs too, boss battles "
                                    "included: PM64_JR_TROOPA_BATTLE.wav, SPM_FRACKTAIL_BATTLE.wav (tracks.txt lists "
                                    "every name).";

int sFound = -1; // files in the music folder at the last look, -1 not looked yet
std::string sOpenError; // the folder couldn't be opened (its path, to go there by hand)

void folderSection(int inGame) {
  const char* folder = portMusicFolder();
  if (sFound < 0) {
    sFound = portMusicRescan();
  }
  ImGui::TextWrapped("%s", folder);
  if (ImGui::Button(portTrLabel("Open the music folder"))) {
    char why[1200];
    sOpenError = portOpenFolder(folder) ? "" : portOpenError(why, sizeof(why), folder, true);
  }
  portui::sameLineOrButton(portTrLabel("Look for files again"));
  if (ImGui::Button(portTrLabel("Look for files again"))) {
    sFound = portMusicRescan();
  }
  if (!sOpenError.empty()) {
    ImGui::TextWrapped("%s", sOpenError.c_str());
  }
  ImGui::Text(portTr(sFound == 1 ? "%d file found" : "%d files found"), sFound);
  if (inGame) {
    const char* now = portMusicPlaying();
    if (now != nullptr) {
      ImGui::Text(portTr("Playing: %s"), playingTitle(now));
    }
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  const int formats = portMusicFormats();
  ImGui::TextWrapped("%s", portTr(formats == 7 ? "Reads WAV, OGG, MP3 and FLAC files."
                                               : formats == 0 ? "Reads WAV files." : "Reads WAV files and some others."));
  ImGui::TextWrapped("%s", portTr("Name a file after the game's track, as tracks.txt in the folder lists them: "
                                  "BGM_STG1_NOK1.wav, for example. A file loops at its LOOPSTART and "
                                  "LOOPLENGTH tags, or as a whole."));
  ImGui::TextWrapped("%s", portTr(kLinkedNote));
  ImGui::PopStyleColor();
}

// The Start menu's form (port/include/port/pause_forms.h): where the folder is, what's in it, what plays
enum { kWhere, kLook, kOpen, kPlaying, kLinked };

const char* formatsNote() {
  const int formats = portMusicFormats();
  return formats == 7 ? "Reads WAV, OGG, MP3 and FLAC files." : formats == 0 ? "Reads WAV files." : "Reads WAV files and some others.";
}

int formRows(PortPauseRow* out, int max) {
  int n = 0;
  if (sFound < 0) {
    sFound = portMusicRescan();
  }
  PortPauseRow where = portPauseRow(nullptr,
                                    "The music folder. Name a file after the game's track, as tracks.txt in the "
                                    "folder lists them (BGM_STG1_NOK1.wav), and it plays in its place.",
                                    nullptr, kWhere);
  const char* folder = portMusicFolder();
  const size_t len = std::strlen(folder);
  // its last 57 bytes (from a letter's start), the path's UTF-8 in the game's encoding
  const char* tail = len > 60 ? folder + len - 57 : folder;
  while ((static_cast<unsigned char>(*tail) & 0xC0) == 0x80) {
    tail++;
  }
  char shown[sizeof(where.text)];
  portTextForGame(tail, shown, sizeof(shown) - 3);
  std::snprintf(where.text, sizeof(where.text), "%s%s", len > 60 ? "..." : "", shown);
  out[n++] = where;
  PortPauseRow look = portPauseRow("Look for files again", formatsNote(), nullptr, kLook);
  std::snprintf(look.value, sizeof(look.value), portTrGame(sFound == 1 ? "%d file found" : "%d files found"), sFound);
  out[n++] = look;
  if (portPm64Linked() != PM64_NONE || portSpmLinked()) {
    // (the linked games' file names: as they are, file names; its note says what they're for)
    PortPauseRow linked = portPauseRow(nullptr, kLinkedNote, nullptr, kLinked);
    std::snprintf(linked.text, sizeof(linked.text), "%s", "PM64_... SPM_...");
    out[n++] = linked;
  }
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
  out[n++] = portPauseRow("Open the music folder", "Shows the music folder on the desktop.", nullptr, kOpen);
#endif
  if (const char* now = portMusicPlaying(); now != nullptr && n < max) {
    PortPauseRow r = portPauseRow("Playing", "Your file playing now in place of the game's track.", nullptr, kPlaying);
    portTextForGame(playingTitle(now), r.value, sizeof(r.value)); // (a file's name, or the remake's title: UTF-8)
    out[n++] = r;
  }
  return n;
}

const char* formAct(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (id == kLook) {
    sFound = portMusicRescan();
  } else if (id == kOpen && !portOpenFolder(portMusicFolder())) {
    return "Couldn't open the folder: its path is shown above.";
  }
  return nullptr;
}

const PortPauseForm kForm = {"Audio", "Music folder", formRows, formAct, PORT_PAUSE_FORM_OWN};

// --- The Switch remake's music (port/include/port/remake_music.h, docs/REMAKE_MUSIC.md): the folder the player
// picks, and what is in it. The picker's answer comes on its own thread (Windows) or later (Android's), so it
// waits here until the page or the Start menu's form takes it (takePicked) on theirs.
char sPicked[1024];
std::atomic<int> sPickedReady{0}; // 1 sPicked is a folder, 2 sPicked is why the picker couldn't show
std::string sPickError;
bool sAndroidPicking = false;
bool sLinkNotice = false; // a folder just linked: the notice in the game's window (takePicked, in the game's frame)

void SDLCALL remakePicked(void*, const char* const* files, int) {
  if (sPickedReady.load() != 0) {
    return; // (the last answer not taken yet)
  }
  if (files == nullptr) {
    portPickerError(sPicked, sizeof(sPicked), nullptr);
    sPickedReady.store(2);
  } else if (files[0] != nullptr) {
    std::snprintf(sPicked, sizeof(sPicked), "%s", files[0]);
    sPickedReady.store(1);
  }
}

void remakePick() {
  sPickError.clear();
  // tests: $TTYD_REMAKE_PICK answers as the picker would (a path in the user folder when relative)
  if (const char* want = std::getenv("TTYD_REMAKE_PICK"); want != nullptr && want[0] != '\0') {
    const bool absolute = want[0] == '/' || want[0] == '\\' || (want[0] != '\0' && want[1] == ':');
    if (absolute) {
      std::snprintf(sPicked, sizeof(sPicked), "%s", want);
    } else {
      std::snprintf(sPicked, sizeof(sPicked), "%s/%s", portSettingsUserPath(), want);
    }
    std::printf("[remake] picker (TTYD_REMAKE_PICK): %s\n", sPicked);
    sPickedReady.store(1);
    return;
  }
#ifdef __ANDROID__
  sAndroidPicking = portAndroidPickTree() != 0;
  if (!sAndroidPicking) {
    sPickError = portTr("Couldn't open the folder picker.");
  }
#else
  portShowOpenFolderDialog(remakePicked, nullptr, SDL_GetKeyboardFocus(), nullptr, false);
#endif
}

void linked() {
  sLinkNotice = true;
}

void takePicked() {
#ifdef __ANDROID__
  if (sAndroidPicking) {
    char tree[1024];
    const int state = portAndroidPickedTree(tree, sizeof(tree));
    if (state != 0) {
      sAndroidPicking = false;
      if (state == 1) {
        portRemakeMusicSetFolderLater(tree, [](void*, int) { linked(); }); // (its stage while a large tree is read)
      }
    }
  }
#endif
  const int ready = sPickedReady.load();
  if (ready == 1) {
    portRemakeMusicSetFolderLater(sPicked, [](void*, int) { linked(); }); // (its stage while a large folder is read)
  } else if (ready == 2) {
    sPickError = sPicked;
  }
  if (ready != 0) {
    sPickedReady.store(0);
  }
}

// the folder check's words (English, for portTr / portTrGame)
const char* remakeStatus(const PortRemakeCheck& c) {
  switch (c.state) {
  case PORT_REMAKE_NO_FOLDER:
    return "No folder picked.";
  case PORT_REMAKE_UNREADABLE:
    if (portRemakeFolderNotFound()[0] != '\0') {
      return "Your remake folder wasn't found: it was moved, deleted or can't be opened now. Pick it again or "
             "unlink it.";
    }
    return "That folder can't be read. Pick it again.";
  case PORT_REMAKE_NO_MUSIC:
    if (rtRemakeUpdateOnly()) {
      // (the 1.0.1 update dumped on its own: its few changed files, none of the base game's music)
      return "That folder has only the remake's update. Extract the full game with the update merged in, and pick that folder.";
    }
    if (rtRemakeVersion() == RT_REMAKE_NONE) {
      // (none of the remake's game files either: an empty folder, or one of other files)
      return "None of the remake's files are in that folder. Pick the folder you extracted, or unlink it.";
    }
    return "No remake music in that folder. Pick the folder with the extracted music.";
  case PORT_REMAKE_PACKED:
    return "That folder has packed game files, which Paper Cut never opens. Pick the folder with the music "
           "already extracted from your copy.";
  case PORT_REMAKE_NOT_MUSIC:
    return "The files in that folder aren't music Paper Cut can read. Pick the folder with the extracted music.";
  case PORT_REMAKE_UNSUPPORTED:
    return rtRemakeVersionMessage();
  case PORT_REMAKE_NO_MATCH:
    return "Music found, but none of it matches one of the game's tracks yet: remake_tracks.txt in the user "
           "folder says which file plays for which track.";
  default:
    return "Music found: the game's tracks it matches play from it.";
  }
}

// a link just made, said in the game's own window at the top of the screen (port/ui_kit.h), in the game's frame
void linkNotice() {
  if (!sLinkNotice) {
    return;
  }
  sLinkNotice = false;
  PortRemakeCheck c;
  portRemakeMusicCheck(&c);
  std::printf("[remake] link: %d of the game's tracks; %s\n", c.matched, remakeStatus(c));
  std::fflush(stdout);
  if (c.state != PORT_REMAKE_OK) {
    portUiPostNotice("remake_link", PORT_UI_AT_TOP, PORT_UI_SOUND, portUiGameText(remakeStatus(c)));
    return;
  }
  // the number put in by hand (a language pack's text is no format)
  std::string text = portTr("Remake music linked: %d of the game's tracks.");
  const size_t at = text.find("%d");
  if (at != std::string::npos) {
    text.replace(at, 2, std::to_string(c.matched));
  }
  portUiPostNotice("remake_link", PORT_UI_AT_TOP, PORT_UI_SOUND, portUiGameTextMade(text.c_str())); // (translated already)
}

constexpr const char* kRemakeAbout = "Pick the folder with the music you extracted from your own copy of the "
                                     "remake. Paper Cut only reads the files there: nothing is copied or shared.";

// The Soundtrack row: one choice made of the three settings, which stay as they are (settings.txt,
// presets, online's kLocal). Read: the shuffle and your music, each on or off; "Shuffle includes
// your music" only counts with both on, so it isn't read. Written: all three, the last on only
// with both. (An old settings.txt with the shuffle on and your music on but not included, the
// shuffle's default with your music's, reads as the last: your files still play there in place of
// their tracks; it is left as it is until the row is changed.)
// The next two: the Paper Mario 64 soundtrack (port/include/port/pm64_music.h, "pm64_music" 1 or 2),
// played with a linked ROM; your files still play in place of their tracks.
// The next two: the remake's (port/include/port/remake_music.h, "remake_music" 1, or 2 by area), from the
// folder the player picked; your files still play in place of their tracks there too.
// The last: Super Paper Mario's (port/include/port/spm.h, "spm_music" 1), from the player's linked disc (a Lab,
// "spm_link"). Then Sticker Star's (port/include/port/sticker_star.h, "ss_music" 1), from the player's linked game
// (Experimental, "ss_link"), offered only while one is linked. The Labs' choices are offered only while their Labs
// are on: the list shown is made of the ones offered, in this order.
enum {
  kGames, kYours, kGamesShuffled, kBothShuffled, kPm64, kPm64Mixed, kRemake, kRemakeMixed, kSpm, kSs, kChoiceCount
};
constexpr const char* kSoundtrack[] = {"The game's", "Your music", "The game's, shuffled",
                                       "Yours and the game's, shuffled", "Paper Mario 64's",
                                       "Paper Mario 64's and the game's, by area", "The remake's",
                                       "The remake's and the game's, by area", "Super Paper Mario's",
                                       "Sticker Star's"};

int* sShuffle;
int* sCustom;
int* sShuffleCustom;
int* sPm64Music;
int* sRemakeMusic;
int* sSpmMusic;
int* sSsMusic;

// the choices offered now (their kSoundtrack index, in the order shown), and how many
int sOffered[kChoiceCount];
int sOfferedCount = 0;

void offer() {
  int list[kChoiceCount];
  int n = 0;
  for (int c = 0; c < kChoiceCount; c++) {
    if (((c == kRemake || c == kRemakeMixed) && portLabOn("remake_music") == 0) ||
        (c == kSpm && portLabOn("spm_link") == 0) || (c == kSs && portSsOn() == 0)) {
      continue;
    }
    list[n++] = c;
  }
  if (n == sOfferedCount && std::memcmp(list, sOffered, sizeof(int) * size_t(n)) == 0) {
    return;
  }
  for (int i = 0; i < n; i++) {
    sOffered[i] = list[i];
  }
  sOfferedCount = n;
  // The settings keep the list's pointer (portSettingsSetChoices): one of these constant lists, never a list on
  // the stack (it was: gone once this returned, read as NULL by the second screen's Start menu measuring the row,
  // a crash in FontGetMessageWidthLine) nor one in this file's statics (a frame of the second screen's menu puts
  // them back as they were after it, while the settings' copy of the count stays)
  // (by which of the remake's, Super Paper Mario's and Sticker Star's are offered: R, P, S)
#define SOUNDTRACK_BASE kSoundtrack[0], kSoundtrack[1], kSoundtrack[2], kSoundtrack[3], kSoundtrack[4], kSoundtrack[5]
  static constexpr const char* kRPS[] = {SOUNDTRACK_BASE, kSoundtrack[6], kSoundtrack[7], kSoundtrack[8], kSoundtrack[9]};
  static constexpr const char* kRP[] = {SOUNDTRACK_BASE, kSoundtrack[6], kSoundtrack[7], kSoundtrack[8]};
  static constexpr const char* kRS[] = {SOUNDTRACK_BASE, kSoundtrack[6], kSoundtrack[7], kSoundtrack[9]};
  static constexpr const char* kR[] = {SOUNDTRACK_BASE, kSoundtrack[6], kSoundtrack[7]};
  static constexpr const char* kPS[] = {SOUNDTRACK_BASE, kSoundtrack[8], kSoundtrack[9]};
  static constexpr const char* kP[] = {SOUNDTRACK_BASE, kSoundtrack[8]};
  static constexpr const char* kS[] = {SOUNDTRACK_BASE, kSoundtrack[9]};
  static constexpr const char* kNone[] = {SOUNDTRACK_BASE};
#undef SOUNDTRACK_BASE
  static_assert(kChoiceCount == 10 && kRemake == 6 && kRemakeMixed == 7 && kSpm == 8 && kSs == 9, "the lists above");
  bool remake = false, spm = false, ss = false; // (which were offered: the lists above)
  for (int i = 0; i < n; i++) {
    remake = remake || list[i] == kRemake;
    spm = spm || list[i] == kSpm;
    ss = ss || list[i] == kSs;
  }
  const char* const* chosen = remake ? (spm ? (ss ? kRPS : kRP) : (ss ? kRS : kR))
                                     : (spm ? (ss ? kPS : kP) : (ss ? kS : kNone));
  portSettingsSetChoices("soundtrack", chosen, n);
}

int shownAs(int choice) {
  for (int i = 0; i < sOfferedCount; i++) {
    if (sOffered[i] == choice) {
      return i;
    }
  }
  return 0;
}

int soundtrackGet() {
  offer();
  if (*sSsMusic != 0 && portSsOn() != 0) {
    return shownAs(kSs);
  }
  if (*sSpmMusic != 0 && portLabOn("spm_link") != 0) {
    return shownAs(kSpm);
  }
  if (*sRemakeMusic != 0 && portLabOn("remake_music") != 0) {
    return shownAs(*sRemakeMusic == 2 ? kRemakeMixed : kRemake);
  }
  if (*sPm64Music != 0) {
    return shownAs(*sPm64Music == 1 ? kPm64 : kPm64Mixed);
  }
  return shownAs((*sShuffle != 0 ? kGamesShuffled : kGames) + (*sCustom != 0 ? 1 : 0));
}

// a choice by its kSoundtrack index (the remake's own row sets it this way)
void soundtrackChoose(int choice) {
  *sPm64Music = choice == kPm64 ? 1 : choice == kPm64Mixed ? 2 : 0;
  *sRemakeMusic = choice == kRemake ? 1 : choice == kRemakeMixed ? 2 : 0;
  *sSpmMusic = choice == kSpm ? 1 : 0;
  *sSsMusic = choice == kSs ? 1 : 0;
  if (*sPm64Music != 0 || *sRemakeMusic != 0 || *sSpmMusic != 0 || *sSsMusic != 0) {
    *sShuffle = 0;
    *sCustom = 1;
    *sShuffleCustom = 0;
    return;
  }
  *sShuffle = choice == kGamesShuffled || choice == kBothShuffled;
  *sCustom = choice == kYours || choice == kBothShuffled;
  *sShuffleCustom = choice == kBothShuffled;
}

// the row's own setter: the place in the list shown
void soundtrackSet(int shown) {
  offer();
  soundtrackChoose(shown >= 0 && shown < sOfferedCount ? sOffered[shown] : kGames);
}

// the remake's three soundtrack picks, as the link's own row offers them (Off: the game's own)
constexpr const char* kRemakeUseNames[] = {"Off", "Everywhere", "In about half the areas"};

void remakeUseSet(int v) {
  soundtrackChoose(v == 1 ? kRemake : v == 2 ? kRemakeMixed : kGames);
  portSettingsApply();
  portSettingsSave();
}

void remakeSection(int) {
  takePicked();
  sLinkNotice = false; // (the page says it itself)
  PortRemakeCheck c;
  portRemakeMusicCheck(&c);
  const char* folder = portRemakeMusicFolder();
  ImGui::TextWrapped("%s", folder[0] != '\0' ? shownPath(folder).c_str() : portTr("No folder picked."));
  if (ImGui::Button(portTrLabel("Pick the folder##remake_pick"))) {
    remakePick();
  }
  portui::sameLineOrButton(portTrLabel("Look again##remake_look"));
  if (ImGui::Button(portTrLabel("Look again##remake_look"))) {
    portRemakeMusicLookAgainLater(nullptr);
  }
  if (folder[0] != '\0') {
    portui::sameLineOrButton(portTrLabel("Forget the folder##remake_forget"));
    if (ImGui::Button(portTrLabel("Forget the folder##remake_forget"))) {
      portRemakeMusicSetFolder(nullptr);
    }
  }
  if (!sPickError.empty()) {
    ImGui::TextWrapped("%s", sPickError.c_str());
  }
  if (c.state != PORT_REMAKE_NO_FOLDER) {
    ImGui::TextWrapped("%s", portTr(remakeStatus(c)));
  }
  if (c.playable > 0) {
    ImGui::Text(portTr("%d music files, %d of the game's tracks matched"), c.playable, c.matched);
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr(kRemakeAbout));
  ImGui::PopStyleColor();
}

} // namespace

extern "C" void portRemakeFolderPicker(const char* id) {
  // tests: $TTYD_REMAKE_PREPARE (remake_icons.cpp, remake_ui.cpp) with no folder linked yet: the picker opened once
  // by itself, answered by $TTYD_REMAKE_PICK as a player's pick would be
  static bool sAutoPicked = false;
  if (!sAutoPicked && std::getenv("TTYD_REMAKE_PREPARE") != nullptr && portRemakeMusicFolder()[0] == '\0') {
    sAutoPicked = true;
    remakePick();
  }
  takePicked();
  sLinkNotice = false;
  const char* folder = portRemakeMusicFolder();
  ImGui::TextWrapped("%s", folder[0] != '\0' ? shownPath(folder).c_str() : portTr("No folder picked."));
  std::string pick = std::string(portTr(folder[0] != '\0' ? "Pick another folder..." : "Pick the remake's folder...")) +
                     "##remake_pick_" + id;
  if (ImGui::Button(pick.c_str())) {
    remakePick();
  }
  if (folder[0] != '\0') {
    ImGui::SameLine();
    const std::string forget = std::string(portTr("Forget the folder")) + "##remake_forget_" + id;
    if (ImGui::Button(forget.c_str())) {
      portRemakeMusicSetFolder(nullptr);
    }
  }
  if (!sPickError.empty()) {
    ImGui::TextWrapped("%s", sPickError.c_str());
  }
}

namespace {

// Link the Switch remake (Enhancements, beside Link Paper Mario 64): the same folder as three steps, with the
// soundtrack pick at the end. (The full page, out of the game; in the game, its Start menu form below.)
void linkSection(int inGame) {
  (void)inGame;
  takePicked();
  sLinkNotice = false; // (the page says it itself)
  PortRemakeCheck c;
  portRemakeMusicCheck(&c);
  const char* folder = portRemakeMusicFolder();
  ImGui::TextWrapped("%s", portTr("1. Pick the folder with the music you extracted from your own copy of the remake."));
  if (portui::button(portTrLabel(folder[0] != '\0' ? "Pick another folder...##remake_link_pick"
                                                  : "Pick the remake's folder...##remake_link_pick"))) {
    remakePick();
  }
  if (folder[0] != '\0') {
    portui::sameLineOrButton(portTrLabel("Look again##remake_link_look"));
    if (ImGui::Button(portTrLabel("Look again##remake_link_look"))) {
      portRemakeMusicLookAgainLater(nullptr);
    }
    portui::sameLineOrButton(portTrLabel("Forget the folder##remake_link_forget"));
    if (ImGui::Button(portTrLabel("Forget the folder##remake_link_forget"))) {
      portRemakeMusicSetFolder(nullptr);
    }
  }
  if (!sPickError.empty()) {
    ImGui::TextWrapped("%s", sPickError.c_str());
  }
  ImGui::TextWrapped("%s", portTr("2. What Paper Cut found there:"));
  ImGui::Indent();
  ImGui::TextWrapped("%s", folder[0] != '\0' ? shownPath(folder).c_str() : portTr("No folder picked."));
  if (c.state != PORT_REMAKE_NO_FOLDER) {
    ImGui::TextWrapped("%s", portTr(remakeStatus(c)));
  }
  if (c.playable > 0) {
    ImGui::Text(portTr("%d music files, %d of the game's tracks matched"), c.playable, c.matched);
  }
  ImGui::Unindent();
  ImGui::TextWrapped("%s", portTr("3. Play it:"));
  int use = *sRemakeMusic;
  const char* names[3] = {portTr(kRemakeUseNames[0]), portTr(kRemakeUseNames[1]), portTr(kRemakeUseNames[2])};
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  if (ImGui::Combo(portTrLabel("Remake soundtrack##remake_link_use"), &use, names, 3)) {
    remakeUseSet(use);
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("Paper Cut only reads the files there, on this device: nothing is decrypted, "
                                  "copied, shared or downloaded, and packed game files are never opened."));
  ImGui::PopStyleColor();
  portYourGamesPointer("remake");
}

// the Start menu forms (the game's own windows, font and button pictures): the folder, what was found, and the
// buttons. kRemakeForm is Audio's Remake music; kLinkForm is Link the Switch remake's, its pick first.
enum { kRemakeFolder, kRemakeFound, kRemakePick, kRemakeLook, kRemakeForget, kRemakeUse };

int remakeRowsFor(PortPauseRow* out, int max, bool link) {
  if (max <= 0) {
    return 0;
  }
  takePicked();
  linkNotice();
  PortRemakeCheck c;
  portRemakeMusicCheck(&c);
  int n = 0;
  const char* folder = portRemakeMusicFolder();
  if (link) {
    out[n++] = portPauseRow(folder[0] != '\0' ? "Pick another folder..." : "Pick the remake's folder...",
                            kRemakeAbout, nullptr, kRemakePick);
  }
  if (n < max) {
    PortPauseRow where = portPauseRow("Folder", kRemakeAbout, folder[0] != '\0' ? nullptr : "None", kRemakeFolder);
    if (folder[0] != '\0') {
      // its end only, short enough to stay on the page (a longer one ran over the book's spine): the folder's own
      // name, cut at a separator where it can be
      const std::string path = shownPath(folder);
      constexpr size_t kMax = 18;
      const char* tail = path.c_str();
      if (path.size() > kMax) {
        tail = path.c_str() + path.size() - kMax;
        for (const char* p = tail; *p != '\0'; p++) {
          if ((*p == '/' || *p == '\\') && p[1] != '\0') {
            tail = p + 1;
            break;
          }
        }
        while ((static_cast<unsigned char>(*tail) & 0xC0) == 0x80) {
          tail++;
        }
      }
      char shown[sizeof(where.value)];
      portTextForGame(tail, shown, sizeof(shown) - 3);
      std::snprintf(where.value, sizeof(where.value), "%s%s", tail != path.c_str() ? "..." : "", shown);
    }
    out[n++] = where;
  }
  if (n < max) {
    PortPauseRow found = portPauseRow("Tracks matched", remakeStatus(c), nullptr, kRemakeFound,
                                      c.state == PORT_REMAKE_OK ? 0u : static_cast<unsigned>(PORT_PAUSE_ROW_DIM));
    // the game's tracks matched, out of the game's tracks (not out of the folder's files: the remake splits a
    // track into intro, loop, menu and win parts and layers, so it has far more files than the tracks they match)
    std::snprintf(found.value, sizeof(found.value), "%d / %d", c.matched, c.tracks);
    out[n++] = found;
  }
  if (link && n < max) {
    out[n++] = portPauseRow("Remake soundtrack",
                            "Off: the game's own music. Everywhere, or in about half the areas (the game's in the "
                            "rest). Also Audio > Soundtrack.",
                            kRemakeUseNames[*sRemakeMusic < 0 || *sRemakeMusic > 2 ? 0 : *sRemakeMusic], kRemakeUse);
  }
  if (!link && n < max) {
    out[n++] = portPauseRow("Pick the folder", kRemakeAbout, nullptr, kRemakePick);
  }
  if (n < max) {
    out[n++] = portPauseRow("Look again", "Looks at the folder again, for files added since.", nullptr, kRemakeLook);
  }
  if (folder[0] != '\0' && n < max) {
    out[n++] = portPauseRow("Forget the folder", "Paper Cut stops reading it. Nothing in it changes.", nullptr,
                            kRemakeForget, PORT_PAUSE_ROW_CONFIRM);
  }
  return n;
}

int remakeRows(PortPauseRow* out, int max) {
  return remakeRowsFor(out, max, false);
}

int linkRows(PortPauseRow* out, int max) {
  return remakeRowsFor(out, max, true);
}

const char* remakeAct(int id, int dir) {
  if (id == kRemakeUse) { // (left, right or A: the next pick)
    remakeUseSet((*sRemakeMusic + (dir < 0 ? 2 : 1)) % 3);
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRemakePick) {
    remakePick();
    return sPickError.empty() ? nullptr : "Couldn't open the folder picker.";
  }
  if (id == kRemakeLook) {
    portRemakeMusicLookAgainLater([](void*, int) { linked(); }); // (what it found now, in the notice)
  } else if (id == kRemakeForget) {
    portRemakeMusicSetFolder(nullptr);
  } else if (id == kRemakeFound) {
    PortRemakeCheck c;
    portRemakeMusicCheck(&c);
    return remakeStatus(c);
  }
  return nullptr;
}

const PortPauseForm kRemakeForm = {"Audio", "Remake music", remakeRows, remakeAct, PORT_PAUSE_FORM_OWN};
const PortPauseForm kLinkForm = {"Enhancements", "Link the remake", linkRows, remakeAct, PORT_PAUSE_FORM_OWN};

const bool kRegistered = [] {
  sShuffle = portSettingsDeclare("music_shuffle", 0, 0, 1);
  sCustom = portSettingsDeclare("custom_music", 1, 0, 1);
  sShuffleCustom = portSettingsDeclare("music_shuffle_custom", 0, 0, 1);
  sPm64Music = portSettingsDeclare("pm64_music", 0, 0, 2);
  sRemakeMusic = portSettingsDeclare("remake_music", 0, 0, 2);
  sSpmMusic = portSettingsDeclare("spm_music", 0, 0, 1);
  sSsMusic = portSettingsDeclare("ss_music", 0, 0, 1);
  portSettingsAddChoiceOf("Audio", "Soundtrack",
                          "Your music: the music folder's files play in place of the tracks they are named after. "
                          "Shuffled: each room's music is another of the game's, field music for field music, "
                          "battle music for battle music; scenes, jingles and fanfares stay as they are. With "
                          "yours, the folder's files join in. Paper Mario 64's: with your Paper Mario ROM linked "
                          "(Games and mods), each place and battle plays a fitting Paper Mario song, "
                          "everywhere or in about half the areas. The remake's: the music you extracted from "
                          "your own copy of the remake, from the folder you pick (Link the remake), "
                          "everywhere or in about half the areas. Super Paper Mario's: with your own disc linked "
                          "(Games and mods > Super Paper Mario). Only you hear it. Color Splash's, The Origami King's or "
                          "Sticker Star's: Other soundtracks, below.",
                          0, "soundtrack", soundtrackGet, soundtrackSet, kSoundtrack, kChoiceCount,
                          // (Sticker Star stashed, labs.h PORT_STICKER_STAR: a search for it finds nothing)
                          portLabStashed("ss_link")
                              ? "music shuffle random custom own files replace ogg mp3 flac wav songs bgm tracks paper "
                                "mario 64 n64 pm64 soundtrack switch remake opus lopus bfstm bwav bars super paper "
                                "mario spm wii brstm"
                              : "music shuffle random custom own files replace ogg mp3 flac wav songs bgm tracks paper "
                                "mario 64 n64 pm64 soundtrack switch remake opus lopus bfstm bwav bars super paper "
                                "mario spm wii brstm sticker star 3ds bcstm");
  portSettingsAddSection("Audio", "Music folder", nullptr, 0, folderSection,
                         "music folder custom files tracks names ogg mp3 flac wav loop tags paper mario 64 pm64 super "
                         "spm boss battle themes");
  portSettingsAddSection("Audio", "Remake music", nullptr, 0, remakeSection,
                         "switch remake music folder soundtrack opus lopus bfstm bwav bars extracted");
  // (not a setting of its own: the remake's link, so named as Games and mods > Remake's row, with an arrow)
  portSettingsSetShownAs("Remake music", "Link the remake");
  // the remake's sound effects, from the same folder's sound archive (port/include/port/remake_sfx.h)
  portSettingsDeclare("remake_sfx_on", 1, 0, 1);
  portSettingsAddToggle("Audio", "Remake sound effects",
                        "The game's sound effects the remake has its own of (menus, pick-ups, Mario's "
                        "hammer, voices...) play as the remake's, read from the same folder's sound archive "
                        "(sound/sound.bfsar). The rest stay the game's.",
                        0, "remake_sfx_on", "remake switch sound effects sfx voices bfsar");
  portSettingsAddSection("Enhancements", "Link the remake",
                         "The music you extracted from your own copy of the remake, read from the "
                         "folder you pick, on this device only. Its tracks play in place of the game's, the "
                         "remake's battle themes by area. Nothing is decrypted, copied or downloaded.",
                         0, linkSection,
                         "switch remake link music soundtrack folder extracted romfs bfstm bwav bars opus lopus "
                         "battle themes");
  portPauseAddForm(&kForm);
  portPauseAddForm(&kRemakeForm);
  portPauseAddForm(&kLinkForm);
  return true;
}();

} // namespace

// Your games (your_games.cpp): this link's picker, its answer, the check's words and the soundtrack pick
extern "C" void portRemakeLinkPick(void) {
  remakePick();
}

extern "C" void portRemakeLinkTake(int gameFrame) {
  takePicked();
  if (gameFrame) {
    linkNotice(); // (a link made from the Start menu's form: its notice, in the game's frame)
  } else {
    sLinkNotice = false; // (the page says it itself)
  }
}

extern "C" int portRemakeLinkFolderNow(const char* path, char* why, size_t whySize) {
  const std::string before = portRemakeMusicFolder();
  portRemakeMusicSetFolder(path);
  PortRemakeCheck c;
  portRemakeMusicCheck(&c);
  if (c.state == PORT_REMAKE_OK || c.state == PORT_REMAKE_NO_MATCH) {
    return 1;
  }
  if (why != nullptr && whySize > 0) {
    std::snprintf(why, whySize, "%s", remakeStatus(c));
  }
  portRemakeMusicSetFolder(before.empty() ? nullptr : before.c_str()); // (a bad pick changes nothing)
  return 0;
}

extern "C" const char* portRemakeLinkPickError(void) {
  return sPickError.c_str();
}

extern "C" const char* portRemakeLinkStatus(void) {
  PortRemakeCheck c;
  portRemakeMusicCheck(&c);
  return remakeStatus(c);
}

extern "C" int portRemakeLinkMusicUse(void) {
  return sRemakeMusic != nullptr ? *sRemakeMusic : 0;
}

extern "C" void portRemakeLinkSetMusicUse(int use) {
  remakeUseSet(use < 0 || use > 2 ? 0 : use);
}
