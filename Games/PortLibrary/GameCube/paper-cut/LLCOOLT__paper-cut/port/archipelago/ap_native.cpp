// port/archipelago/ap_native_session.h. Written from Archipelago's network
// protocol documentation and the decomp; nothing here comes from the TTYD AP
// mod (GPL), whose part this is when it's installed.
#include "ap_native_session.h"

#include "port/rando_seeds.h"
#include "port/ap_native.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "../settings/file_util.h"

#include <SDL3/SDL.h>

#include <cstdio>
#include <deque>
#include <random>

namespace port_ap_native {

namespace {

// the notices: one at a time at the top, "Archipelago" on the title tab, the item's icon left of the text
struct Notice {
  std::string text; // (the game's encoding: the title's line, then the line)
  int icon;
  unsigned serial;
};
std::deque<Notice> sNotices;
int sNoticeAge;
unsigned sNoticeSerial;

void noticePoster() {
  if (sNotices.empty()) {
    return;
  }
  const Notice& n = sNotices.front();
  // as long as reading it takes (about 15 letters a second, at least 3 s); shorter while more are waiting
  int life = int(n.text.size()) * 4 + 120;
  life = life < 180 ? 180 : life;
  if (sNotices.size() > 1) {
    life = 150;
  }
  if (++sNoticeAge > life) {
    sNotices.pop_front();
    sNoticeAge = 0;
    return;
  }
  char id[24];
  std::snprintf(id, sizeof(id), "ap-notice%u", n.serial); // (each its own window: the next opens with its sound)
  portUiPostNoticeIcon(id, PORT_UI_AT_TOP, PORT_UI_TITLED | (sNoticeAge == 1 ? PORT_UI_SOUND : 0), n.icon,
                       n.text.c_str());
}

// DeathLink
bool sDeathPending;          // one came in, not shown yet
bool sDeathFromServer;       // the Game Over up now is one we were sent
bool sWasGameOver;
int sDeathWait;              // frames since Mario's HP went to 0 for one (game frames, not the clock:
                             // a slow machine's Game Over comes as many frames later as a fast one's)
// giving
uint32_t sFullAt = UINT32_MAX; // the item that had no room (said once)
int sGiveWait;                 // game frames before the next item (frames, not the clock, as sDeathWait)
// reconnecting
Uint64 sReconnectAt;
int sReconnectTries;

} // namespace

void notice(const std::string& text) {
  notice(text, -1);
}

void notice(const std::string& text, int icon) {
  static bool sPosting;
  SDL_Log("archipelago: %s", text.c_str());
  if (!sPosting) {
    portUiAddPoster(noticePoster);
    sPosting = true;
  }
  if (sNotices.size() >= 8) {
    return; // (a burst, a server's resend: the log has them all)
  }
  // (each line the font's form of its own text: the title's English, the line already in the menu language)
  std::string shown = portUiGameTextMade("Archipelago");
  shown += '\n';
  shown += portUiGameTextMade(text.c_str());
  sNotices.push_back({shown, icon, ++sNoticeSerial});
}

bool unnamed(const std::string& name, int64_t id) {
  return name == "item " + std::to_string(id); // (ap_client.cpp's itemName with no DataPackage name)
}

std::string itemShown(port_ap::Client& client, int64_t id, int rom, int* icon) {
  char own[96];
  const int ownIcon = rom > 0 ? portApItemShown(rom, own, int(sizeof(own))) : -1;
  if (rom <= 0) {
    own[0] = '\0';
  }
  if (icon != nullptr) {
    *icon = ownIcon >= 0 ? ownIcon : PORT_ICON_AP;
  }
  std::string name = client.itemName(id, client.slot());
  if (unnamed(name, id) && own[0] != '\0') {
    name = own;
  }
  return name;
}

void giveItems(port_ap::Client& client, const std::vector<port_ap::NetworkItem>& items, uint32_t& index,
               const Lookups& lookups) {
  if (sGiveWait > 0) {
    sGiveWait--;
  }
  if (index >= items.size() || sGiveWait > 0 || !portApNativeCanGive()) {
    return;
  }
  // this slot's own finds the game gave already: passed over, as many as there are
  while (index < items.size() && items[index].player == client.slot() && items[index].location > 0 &&
         lookups.givenInGame(items[index].location)) {
    index++;
  }
  if (index >= items.size()) {
    return;
  }
  const port_ap::NetworkItem& item = items[index];
  const int rom = lookups.romOf(item.item);
  if (rom <= 0) { // (not an item this game knows: the apworld is newer than the build's table)
    SDL_Log("archipelago: item %lld isn't one this build knows; passed over", (long long)item.item);
    index++;
    return;
  }
  // (the server's name; the game's own when the server sent none, never the bare id. Asked before the give: a
  // progressive item's tier)
  int icon = PORT_ICON_AP;
  const std::string name = itemShown(client, item.item, rom, &icon);
  if (!portApNativeGive(rom)) {
    if (sFullAt != index) {
      sFullAt = index;
      notice(portTrf("No room for %s: it comes once there's room.", name.c_str()), icon);
    }
    sGiveWait = 120; // (2 s at 60 Hz)
    return;
  }
  sFullAt = UINT32_MAX;
  index++;
  sGiveWait = 42; // (0.7 s at 60 Hz: one notice at a time, readable)
  if (item.player != client.slot()) {
    notice(portTrf("Received %s from %s.", name.c_str(), client.playerName(item.player).c_str()), icon);
  } else {
    notice(portTrf("Received %s.", name.c_str()), icon);
  }
  // Importance colours (port/rando_seeds.h): what the item is for the slot, by the server's flags
  portRandoImportanceNotice((item.flags & 4) ? PORT_RANDO_TRAP
                            : (item.flags & 1) ? PORT_RANDO_NEEDED
                            : (item.flags & 2) ? PORT_RANDO_USEFUL
                                               : PORT_RANDO_FILLER,
                            name.c_str());
  SDL_Log("archipelago: gave item %lld (game item 0x%X), %u of %u", (long long)item.item, rom, index,
          unsigned(items.size()));
}

void deathLinkIn(const std::string& source, const std::string& cause) {
  SDL_Log("archipelago: DeathLink from %s: %s", source.c_str(), cause.c_str());
  sDeathPending = true;
}

void deathLinkFrame(port_ap::Client& client, bool enabled, bool canDie) {
  const bool over = portApNativeGameOver() != 0;
  if (over && !sWasGameOver) {
    if (sDeathFromServer) {
      sDeathFromServer = false; // (ours to take, not to send back)
      SDL_Log("archipelago: DeathLink taken: Game Over");
    } else if (enabled && canDie) {
      client.sendDeathLink(client.playerName(client.slot()) + " ran out of HP.");
      SDL_Log("archipelago: DeathLink sent");
    }
  }
  sWasGameOver = over;
  if (sDeathFromServer && !over && ++sDeathWait > 600) { // (10 s at 60 Hz)
    sDeathFromServer = false; // (the Game Over didn't come: a later one of Mario's own is sent again)
  }
  if (sDeathPending && !enabled) {
    sDeathPending = false;
  }
  if (sDeathPending && canDie && !over && portApNativeKill()) {
    sDeathPending = false;
    sDeathFromServer = true;
    sDeathWait = 0;
    SDL_Log("archipelago: DeathLink in: Mario's HP to 0");
    notice(portTr("DeathLink: another player fell, and so do you."));
  }
}

bool reconnectDue(const port_ap::Client& client) {
  if (client.status() != port_ap::Status::Failed || client.refused()) {
    return false;
  }
  const Uint64 now = SDL_GetTicks();
  if (sReconnectAt == 0) {
    static const int kWaits[] = {5, 10, 20};
    const int wait = sReconnectTries < 3 ? kWaits[sReconnectTries] : 60;
    sReconnectAt = now + Uint64(wait) * 1000;
    SDL_Log("archipelago: connecting again in %d s", wait);
    return false;
  }
  if (now < sReconnectAt) {
    return false;
  }
  sReconnectAt = 0;
  sReconnectTries++;
  return true;
}

void reconnectReset() {
  sReconnectAt = 0;
  sReconnectTries = 0;
}

std::string uuid(const std::string& userPath) {
  const std::string path = userPath + "/archipelago_uuid.txt";
  size_t size = 0;
  if (void* data = SDL_LoadFile(path.c_str(), &size)) {
    std::string id(static_cast<const char*>(data), size);
    SDL_free(data);
    while (!id.empty() && (id.back() == '\n' || id.back() == '\r' || id.back() == ' ')) id.pop_back();
    if (id.size() == 32) return id;
  }
  std::random_device rd;
  std::string id;
  for (int i = 0; i < 32; i++) id += "0123456789abcdef"[rd() & 15];
  portfile::writeAll(path, id); // (whole or not at all: a cut-short id is made again next time)
  return id;
}

} // namespace port_ap_native
