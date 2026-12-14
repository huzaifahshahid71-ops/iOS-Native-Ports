// Places' music (ballot #80, port/include/port/place_music.h) and Nostalgic Tunes' switch (ballot #75,
// port/include/port/nostalgic.h), Audio > Soundtrack. Places' music: its switch's row, with the list of places under
// it on the full page (each place, the track the chosen soundtrack plays there, changed with its own menu), the code
// to copy and paste, and the same as the Start menu's form (left and right change a place's track).
#include "port/area_maps.h"
#include "port/discover.h"
#include "port/nostalgic.h"
#include "port/pause_forms.h"
#include "port/place_music.h"
#include "port/place_names.h"
#include "port/pm64_music.h"
#include "port/remake_music.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/tr.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <cstdio>
#include <cstring>
#include <string>

namespace {

// the areas' names where the game's Journal has none (English; area_maps.cpp's)
struct AreaName {
  const char* area;
  const char* name;
};
const AreaName kNames[] = {
    {"gor", "Rogueport"},         {"tik", "Rogueport Sewers"},  {"hei", "Petal Meadows"},
    {"nok", "Petalburg"},         {"gon", "Hooktail Castle"},   {"win", "Boggly Woods"},
    {"mri", "The Great Tree"},    {"tou", "Glitzville"},        {"usu", "Twilight Town"},
    {"gra", "Twilight Trail"},    {"jin", "Creepy Steeple"},    {"muj", "Keelhaul Key"},
    {"dou", "Pirate's Grotto"},   {"hom", "Riverside Station"}, {"rsh", "Excess Express"},
    {"pik", "Poshley Heights"},   {"bom", "Fahr Outpost"},      {"moo", "The Moon"},
    {"aji", "X-Naut Fortress"},   {"las", "Palace of Shadow"},  {"jon", "The Pit of 100 Trials"},
};

// a place's name: its area's (the game's own, else Paper Cut's), numbered when its area has more than one
std::string placeName(int i) {
  const char* area = portPlaceMusicArea(i);
  const char* name = portAreaName(area);
  if (name == nullptr) {
    name = area;
    for (const AreaName& n : kNames) {
      if (std::strncmp(n.area, area, 3) == 0) {
        name = portTr(portPlaceNameEnglish(n.name));
      }
    }
  }
  std::string s = name;
  if (portPlaceMusicInArea(i) > 1) {
    s += " " + std::to_string(portPlaceMusicNumber(i));
  }
  return s;
}

const char* gameName(int game) {
  return game == PORT_PLACE_MUSIC_PM64  ? "Paper Mario 64's soundtrack"
         : game == PORT_PLACE_MUSIC_SPM ? "Super Paper Mario's soundtrack"
                                        : "The remake's soundtrack";
}

// the soundtrack's tracks a place can play: their count, each one's key (what a pick keeps) and name
int candidates(int game) {
  switch (game) {
  case PORT_PLACE_MUSIC_PM64:
    return portPm64SongCount();
  case PORT_PLACE_MUSIC_SPM:
    return portSpmTrackCount();
  case PORT_PLACE_MUSIC_REMAKE:
    return portRemakeMusicTrackCount();
  default:
    return 0;
  }
}

std::string candidateKey(int game, int k) {
  if (game == PORT_PLACE_MUSIC_PM64) {
    char key[8];
    std::snprintf(key, sizeof(key), "0x%02X", portPm64SongAt(k));
    return key;
  }
  return game == PORT_PLACE_MUSIC_SPM ? portSpmTrackName(k) : portRemakeMusicTrackKey(k);
}

std::string candidateName(int game, int k) {
  if (game == PORT_PLACE_MUSIC_PM64) {
    return portPm64SongName(portPm64SongAt(k));
  }
  return game == PORT_PLACE_MUSIC_SPM ? portSpmTrackName(k) : portRemakeMusicTrackName(k);
}

// a place's choice now: 0 the soundtrack's own, 1 the game's own, 2 + k the k-th candidate (an unknown pick: 0)
int choiceOf(int game, int place) {
  const char* pick = portPlaceMusicPicked(game, portPlaceMusicTrack(place));
  if (pick == nullptr) {
    return 0;
  }
  if (pick[0] == '\0') {
    return 1;
  }
  const int n = candidates(game);
  for (int k = 0; k < n; k++) {
    if (candidateKey(game, k) == pick) {
      return 2 + k;
    }
  }
  return 0;
}

std::string choiceName(int game, int place, int choice) {
  if (choice == 0) {
    if (game == PORT_PLACE_MUSIC_PM64) {
      const char* own = portPm64SongName(portPm64SongForTrack(portPlaceMusicTrack(place)));
      if (own != nullptr && own[0] != '\0') {
        return portTrf("Its own: %s", own);
      }
    }
    return portTr("The soundtrack's own");
  }
  if (choice == 1) {
    return portTr("The game's own");
  }
  return candidateName(game, choice - 2);
}

void choose(int game, int place, int choice) {
  const char* track = portPlaceMusicTrack(place);
  if (choice <= 0) {
    portPlaceMusicSet(game, track, nullptr);
  } else if (choice == 1) {
    portPlaceMusicSet(game, track, "");
  } else {
    portPlaceMusicSet(game, track, candidateKey(game, choice - 2).c_str());
  }
  portDiscoverUsed("place_music");
}

std::string sNote; // the last copy's or paste's word

void copyCode(int game) {
  static char code[4096];
  if (portPlaceMusicCode(game, code, sizeof(code)) > 0) {
    SDL_SetClipboardText(code);
    sNote = portTr("Copied: paste it on another device's Places' music.");
  } else {
    sNote = portTr("Nothing to copy: no place has a pick of its own yet.");
  }
}

void pasteCode() {
  char* clip = SDL_GetClipboardText();
  int game = -1;
  const int n = clip != nullptr ? portPlaceMusicFromCode(clip, &game) : -1;
  SDL_free(clip);
  if (n < 0) {
    sNote = portTr("The clipboard holds no Places' music code.");
  } else if (n == 0) {
    sNote = portTr("That Places' music code had nothing usable: your picks are unchanged.");
  } else {
    sNote = portTrf("Pasted for %s: %d places", portTr(gameName(game)), n);
  }
}

// the full page: under the switch's row
void below(int inGame) {
  (void)inGame;
  const int game = portPlaceMusicActive();
  if (game < 0) {
    ImGui::TextDisabled("%s", portTr("Choose Paper Mario 64's, Super Paper Mario's or the remake's soundtrack above "
                                     "first: its places are listed here."));
    return;
  }
  ImGui::TextUnformatted(portTr(gameName(game)));
  if (candidates(game) == 0) {
    ImGui::TextDisabled("%s", portTr("None of its tracks can be read now: link it first (Games and mods)."));
    return;
  }
  const float w = ImGui::GetContentRegionAvail().x;
  if (ImGui::BeginTable("##places", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp)) {
    ImGui::TableSetupColumn("place", ImGuiTableColumnFlags_WidthStretch, 0.4f);
    ImGui::TableSetupColumn("track", ImGuiTableColumnFlags_WidthStretch, 0.6f);
    for (int i = 0; i < portPlaceMusicCount(); i++) {
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      ImGui::AlignTextToFramePadding();
      ImGui::TextUnformatted(placeName(i).c_str());
      ImGui::TableNextColumn();
      const int now = choiceOf(game, i);
      ImGui::SetNextItemWidth(-1.f);
      ImGui::PushID(i);
      if (ImGui::BeginCombo("##pick", choiceName(game, i, now).c_str())) {
        const int n = 2 + candidates(game);
        for (int c = 0; c < n; c++) {
          if (c >= 2 && candidateKey(game, c - 2).empty()) {
            continue;
          }
          if (ImGui::Selectable(choiceName(game, i, c).c_str(), c == now)) {
            choose(game, i, c);
          }
          if (c == now) {
            ImGui::SetItemDefaultFocus();
          }
        }
        ImGui::EndCombo();
      }
      ImGui::PopID();
    }
    ImGui::EndTable();
  }
  (void)w;
  if (ImGui::Button(portTrLabel("Copy as a code##places"))) {
    copyCode(game);
  }
  ImGui::SameLine();
  if (ImGui::Button(portTrLabel("Paste a code##places"))) {
    pasteCode();
  }
  ImGui::SameLine();
  ImGui::BeginDisabled(portPlaceMusicPicks(game) == 0);
  if (ImGui::Button(portTrLabel("All back to its own##places"))) {
    portPlaceMusicClear(game);
    sNote.clear();
  }
  ImGui::EndDisabled();
  if (!sNote.empty()) {
    ImGui::TextWrapped("%s", sNote.c_str());
  }
}

// --- the Start menu's form: a place a row (left and right: its track), then the code's rows ---
enum { kRowNone = 1, kRowCopy, kRowPaste, kRowClear, kRowPlace = 100 };

int formRows(PortPauseRow* out, int max) {
  const int game = portPlaceMusicActive();
  int n = 0;
  if (game < 0 || candidates(game) == 0) {
    if (max > 0) {
      out[n++] = portPauseRow(game < 0 ? "Choose another game's soundtrack first" : "Link the game first",
                              "Places' music lists the places of Paper Mario 64's, Super Paper Mario's or the "
                              "remake's soundtrack, whichever is chosen above.",
                              nullptr, kRowNone, PORT_PAUSE_ROW_DIM);
    }
    return n;
  }
  for (int i = 0; i < portPlaceMusicCount() && n < max - 3; i++) {
    PortPauseRow r = portPauseRow(nullptr, "Left and right: the track it plays here.", nullptr, kRowPlace + i);
    portTextForGame(placeName(i).c_str(), r.text, sizeof(r.text));
    portTextForGame(choiceName(game, i, choiceOf(game, i)).c_str(), r.value, sizeof(r.value));
    out[n++] = r;
  }
  out[n++] = portPauseRow("Copy as a code", "The places' picks as a code, on the clipboard: paste it on another "
                                            "device.", nullptr, kRowCopy);
  out[n++] = portPauseRow("Paste a code", "A code from the clipboard: its picks in place of these.", nullptr,
                          kRowPaste);
  out[n++] = portPauseRow("All back to its own", "Every place plays the soundtrack's own track again.", nullptr,
                          kRowClear, PORT_PAUSE_ROW_CONFIRM | (portPlaceMusicPicks(game) == 0 ? PORT_PAUSE_ROW_DIM : 0u));
  return n;
}

const char* formAct(int id, int dir) {
  const int game = portPlaceMusicActive();
  if (game < 0 || id == kRowNone) {
    return "Choose Paper Mario 64's, Super Paper Mario's or the remake's soundtrack first.";
  }
  if (id >= kRowPlace) {
    const int place = id - kRowPlace, n = 2 + candidates(game);
    int c = choiceOf(game, place);
    for (int step = 0; step < n; step++) { // (the next one that can play: an unreadable file is passed over)
      c = (c + (dir < 0 ? n - 1 : 1)) % n;
      if (c < 2 || !candidateKey(game, c - 2).empty()) {
        break;
      }
    }
    choose(game, place, c);
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRowCopy) {
    static char code[4096];
    if (portPlaceMusicCode(game, code, sizeof(code)) <= 0) {
      return "Nothing to copy: no place has a pick of its own yet.";
    }
    SDL_SetClipboardText(code);
    return "Copied: paste it on another device's Places' music.";
  }
  if (id == kRowPaste) {
    char* clip = SDL_GetClipboardText();
    const int got = clip != nullptr ? portPlaceMusicFromCode(clip, nullptr) : -1;
    SDL_free(clip);
    return got < 0   ? "The clipboard holds no Places' music code."
           : got == 0 ? "That code had nothing usable: your picks are unchanged."
                      : "Pasted: the places play its picks.";
  }
  if (id == kRowClear) {
    portPlaceMusicClear(game);
  }
  return nullptr;
}

const PortPauseForm kForm = {"Audio", "Places' music", formRows, formAct, PORT_PAUSE_FORM_OWN};

const bool sAdded = [] {
  portSettingsDeclare("nostalgic_tunes", 1, 0, 1);
  portSettingsAddToggle("Audio", "Nostalgic Tunes",
                        "With another game's soundtrack chosen, Dazzle in Rogueport's underground gives you the "
                        "Nostalgic Tunes badge. Worn, the game's own music plays again; taken off, your soundtrack "
                        "is back.",
                        0, "nostalgic_tunes", "nostalgic tunes badge dazzle original music disc soundtrack remake");
  portSettingsDeclare("place_music", 1, 0, 1);
  portSettingsAddToggle("Audio", "Places' music",
                        "With Paper Mario 64's, Super Paper Mario's or the remake's soundtrack chosen: each place and "
                        "the track it plays, any one changed to another of its tracks or the game's own, and shared "
                        "as a code.",
                        0, "place_music",
                        "places music per area remap track soundtrack pick each place share code paper mario 64 "
                        "super paper mario remake");
  portSettingsSetBelow("place_music", below);
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace
