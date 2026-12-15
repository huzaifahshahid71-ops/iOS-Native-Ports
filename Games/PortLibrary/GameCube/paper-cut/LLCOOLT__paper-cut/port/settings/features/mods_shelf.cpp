// The makers' shelf (port/settings/mods_shelf.h): who made what is installed, and the ways to find more by them.
#include "../mod_browse.h"
#include "../launcher_shot.h"
#include "../mods_shelf.h"
#include "../settings_ui.h"

#include "port/char_pack.h"
#include "port/json.h"
#include "port/labs.h"
#include "port/mods.h"
#include "port/offscreen.h"
#include "port/tr.h"

#include <SDL3/SDL.h>
#include <aurora/imgui.h>
#include <imgui.h>

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

namespace {

// a page a maker gave: http or https, one line, nothing else (it is only ever opened by the player's own press)
std::string pageLink(std::string url) {
  while (!url.empty() && std::isspace(static_cast<unsigned char>(url.back()))) {
    url.pop_back();
  }
  while (!url.empty() && std::isspace(static_cast<unsigned char>(url.front()))) {
    url.erase(url.begin());
  }
  const bool web = url.rfind("https://", 0) == 0 || url.rfind("http://", 0) == 0;
  if (!web || url.size() > 300 || url.find_first_of(" \t\r\n\"<>") != std::string::npos) {
    return {};
  }
  return url;
}

// mod.json's "homepage" (else "url") of a mod's folder or zip, read once
std::string modLink(int index) {
  static std::map<std::string, std::string> sKnown;
  const PortModInfo* mod = portModsGet(index);
  const std::string path = portModsPath(index);
  if (mod == nullptr || path.empty()) {
    return {};
  }
  const std::string key = path + "|" + mod->id;
  if (const auto it = sKnown.find(key); it != sKnown.end()) {
    return it->second;
  }
  std::string& out = sKnown[key];
  std::vector<uint8_t> bytes;
  SDL_PathInfo info;
  if (SDL_GetPathInfo(path.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY) {
    size_t size = 0;
    if (void* data = SDL_LoadFile((path + "/mod.json").c_str(), &size)) {
      if (size < (1u << 20)) {
        bytes.assign(static_cast<uint8_t*>(data), static_cast<uint8_t*>(data) + size);
      }
      SDL_free(data);
    }
  } else if (!portModsReadZip(path, "mod.json", bytes)) {
    // (a zip with its mod in one top folder: that folder's mod.json)
    std::vector<std::pair<std::string, uint32_t>> files;
    std::string why;
    if (portModsZipList(path, files, why)) {
      for (const auto& [name, size] : files) {
        const size_t slash = name.find('/');
        if (slash != std::string::npos && name.compare(slash, std::string::npos, "/mod.json") == 0 && size < (1u << 20)) {
          portModsReadZip(path, name, bytes);
          break;
        }
      }
    }
  }
  if (!bytes.empty()) {
    port_json::Json root;
    std::string error;
    if (port_json::parseJson(bytes, root, error) && root.type == port_json::Json::Object) {
      out = pageLink(root.str("homepage"));
      if (out.empty()) {
        out = pageLink(root.str("url"));
      }
    }
  }
  return out;
}

// character.txt's "url=" of a character pack
std::string packLink(int i) {
  size_t size = 0;
  std::string out;
  if (char* text = static_cast<char*>(portCharPackRead(i, "character.txt", 64 * 1024, &size))) {
    const std::string all(text, size);
    std::free(text);
    size_t at = 0;
    while (at < all.size()) {
      size_t end = all.find('\n', at);
      end = end == std::string::npos ? all.size() : end;
      const std::string line = all.substr(at, end - at);
      at = end + 1;
      if (line.rfind("url=", 0) == 0) {
        out = pageLink(line.substr(4));
        break;
      }
    }
  }
  return out;
}

// a character pack's face (faces/head.png, else faces/hud.png), made a texture once
struct Face {
  ImTextureID tex{};
  float w = 0, h = 0;
};
const Face* packFace(int i) {
  static std::map<std::string, Face> sFaces;
  const std::string key = portCharPackId(i) != nullptr ? portCharPackId(i) : std::to_string(i);
  if (const auto it = sFaces.find(key); it != sFaces.end()) {
    return it->second.tex ? &it->second : nullptr;
  }
  Face& out = sFaces[key];
  for (const char* rel : {"faces/head.png", "faces/hud.png"}) {
    size_t size = 0;
    void* data = portCharPackRead(i, rel, 4u << 20, &size);
    if (data == nullptr) {
      continue;
    }
    SDL_Surface* s = SDL_LoadPNG_IO(SDL_IOFromConstMem(data, size), true);
    std::free(data);
    SDL_Surface* rgba = s != nullptr ? SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32) : nullptr;
    SDL_DestroySurface(s);
    if (rgba != nullptr && (rgba->w > 128 || rgba->h > 128)) {
      const float k = 128.f / static_cast<float>(std::max(rgba->w, rgba->h));
      SDL_Surface* small = SDL_ScaleSurface(rgba, std::max(1, int(rgba->w * k)), std::max(1, int(rgba->h * k)),
                                            SDL_SCALEMODE_LINEAR);
      SDL_DestroySurface(rgba);
      rgba = small;
    }
    if (rgba != nullptr && rgba->pitch == rgba->w * 4) {
      out.tex = aurora_imgui_add_texture(uint32_t(rgba->w), uint32_t(rgba->h), rgba->pixels);
      launcherShotTexture(out.tex, rgba->w, rgba->h, rgba->pixels); // (so the UI captures draw it too)
      out.w = float(rgba->w);
      out.h = float(rgba->h);
    }
    SDL_DestroySurface(rgba);
    if (out.tex) {
      return &out;
    }
  }
  return nullptr;
}

struct Thing {
  std::string name;
  const char* kind; // English
  int mod = -1, pack = -1;
  std::string link;
};
struct Maker {
  std::string name; // as the first of their things writes it
  std::vector<Thing> things;
};

std::string folded(const std::string& name) {
  std::string out;
  for (char c : name) {
    if (!std::isspace(static_cast<unsigned char>(c))) {
      out += char(std::tolower(static_cast<unsigned char>(c)));
    }
  }
  return out;
}

const char* modKind(const PortModInfo* m) {
  if (m->pack || (m->kinds & PORT_MOD_KIND_LANG)) {
    return "Language pack";
  }
  if (m->kinds == PORT_MOD_KIND_TEXTURES) {
    return "Texture pack";
  }
  if (m->kinds == PORT_MOD_KIND_LUA) {
    return "Lua mod";
  }
  return "Mod";
}

// the makers, in the order their first thing is listed
std::vector<Maker> makers() {
  std::vector<Maker> out;
  std::map<std::string, size_t> at;
  const auto add = [&](const std::string& author, Thing thing) {
    const std::string key = folded(author);
    if (key.empty()) {
      return;
    }
    auto it = at.find(key);
    if (it == at.end()) {
      it = at.emplace(key, out.size()).first;
      out.push_back(Maker{author, {}});
    }
    out[it->second].things.push_back(std::move(thing));
  };
  for (int i = 0; i < portModsCount(); i++) {
    const PortModInfo* m = portModsGet(i);
    if (m == nullptr || m->folder == nullptr || m->folder[0] == '\0' || m->author == nullptr) {
      continue; // (Paper Cut's own, built in)
    }
    add(m->author, Thing{m->name, modKind(m), i, -1, {}});
  }
  for (int i = 0; i < portCharPackCount(); i++) {
    if (portCharPackError(i) != nullptr || portCharPackAuthor(i) == nullptr) {
      continue;
    }
    const char* name = portCharPackName(i, 0, 0, 1);
    add(portCharPackAuthor(i), Thing{name != nullptr ? name : portCharPackId(i), "Character pack", -1, i, {}});
  }
  return out;
}

void picture(const Thing& t, float size, void (*icon)(int, float)) {
  if (t.mod >= 0) {
    icon(t.mod, size);
    return;
  }
  const ImVec2 at = ImGui::GetCursorScreenPos();
  if (const Face* f = packFace(t.pack)) {
    const float k = size / std::max(f->w, f->h);
    const ImVec2 a(at.x + (size - f->w * k) * 0.5f, at.y + (size - f->h * k) * 0.5f);
    ImGui::GetWindowDrawList()->AddImage(f->tex, a, ImVec2(a.x + f->w * k, a.y + f->h * k));
  } else {
    ImGui::GetWindowDrawList()->AddRectFilled(at, ImVec2(at.x + size, at.y + size), IM_COL32(140, 80, 170, 255),
                                              size * 0.22f);
  }
  ImGui::Dummy(ImVec2(size, size));
}

std::string sOpenSaid; // a page the system didn't open: where it is

} // namespace

namespace modshelf {

void draw(bool inLauncher, float scale, void (*icon)(int index, float size), bool (*button)(const char* label, bool primary)) {
  (void)inLauncher;
  if (portLabOn("makers_shelf") == 0) {
    return;
  }
  static bool sPacks;
  if (!sPacks) {
    sPacks = true;
    portCharPacksInit(); // (once: the packs read, as Play as's page reads them)
  }
  std::vector<Maker> list = makers();
  if (list.empty()) {
    return;
  }
  // the credit, always in sight: every maker's name on one line
  std::string names;
  for (size_t i = 0; i < list.size(); i++) {
    names += (i == 0 ? "" : ", ") + list[i].name;
  }
  std::string title = portTrf("Made by %s", names.c_str());
  if (portExperimental("makers_shelf")) {
    title += std::string(" (") + portTr(PORT_EXPERIMENTAL_WORD) + ")";
  }
  // (a fold line, as How mods work: a controller, the keys, the mouse and a touch all open it)
  if (portui::testPress("makers_shelf")) {
    ImGui::SetNextItemOpen(true); // (tests: $TTYD_SETTINGS_PRESS=makers_shelf opens it)
  }
  const bool open = ImGui::TreeNodeEx("##makers_shelf", ImGuiTreeNodeFlags_NoTreePushOnOpen |
                                                            ImGuiTreeNodeFlags_SpanAvailWidth, "%s", title.c_str());
  static int sSaidCount = -1;
  if (sSaidCount != int(list.size())) {
    sSaidCount = int(list.size());
    std::printf("[modshelf] %d makers: %s\n", sSaidCount, names.c_str());
    std::fflush(stdout);
  }
  if (!open) {
    return;
  }
  const float size = 32.f * scale;
  for (size_t mi = 0; mi < list.size(); mi++) {
    Maker& m = list[mi];
    ImGui::PushID(int(mi));
    ImGui::Spacing();
    ImGui::TextUnformatted(m.name.c_str());
    std::string link;
    for (Thing& t : m.things) {
      t.link = t.mod >= 0 ? modLink(t.mod) : packLink(t.pack);
      if (link.empty()) {
        link = t.link;
      }
      picture(t, size, icon);
      ImGui::SameLine();
      ImGui::BeginGroup();
      ImGui::TextUnformatted(t.name.c_str());
      ImGui::TextDisabled("%s", portTr(t.kind));
      ImGui::EndGroup();
    }
    if (!link.empty()) {
      if (button(portTrLabel("Their page##makers_page"), false)) {
        char why[600];
        sOpenSaid = portOpenUrl(link.c_str()) ? std::string() : std::string(portOpenError(why, sizeof(why), link.c_str(), false));
        std::printf("[modshelf] their page: %s\n", link.c_str());
        std::fflush(stdout);
      }
      if (modbrowse::available()) {
        ImGui::SameLine();
      }
    }
    if (modbrowse::available() && button(portTrLabel("More by them##makers_more"), false)) {
      modbrowse::showSearch(m.name);
    }
    ImGui::PopID();
  }
  portui::hint("Their page opens in your web browser. More by them searches Browse for their name. Paper Cut never "
               "downloads anything from here.");
  if (!sOpenSaid.empty()) {
    portui::hintText(sOpenSaid.c_str());
  }
  ImGui::Separator();
}

} // namespace modshelf
