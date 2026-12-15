// Paper echoes (port/include/port/echoes.h, docs/PAPER_ECHOES.md): the setting (off by default: Experimental
// "echoes" has no switch beside it, this is its one switch), and the relay's
// side of the game's: an area's echoes fetched, an echo sent, each on a thread of its own so the game never
// waits on the network. Nothing is kept on this device.
#include "port/echoes.h"
#include "port/detach.h"
#include "port/http.h"
#include "port/labs.h"
#include "port/replay.h"
#include "port/settings.h"
#include "../relay_util.h"

#include <SDL3/SDL.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

// tests: one request of the relay's web side on the stand-in (statesync_net_pc.c, $TTYD_SYNC_TEST_RELAY)
extern "C" int ssNetTestAsk(const char* path, const char* body, char* out, size_t cap);

namespace {

// An area's echoes kept this long before they're fetched again, the last few areas' too, so walking back and
// forth asks the relay nothing (each fetch is a request of the relay's day, which every player shares).
constexpr Uint64 kKeepMs = 30 * 60 * 1000;
constexpr Uint64 kRetryMs = 10 * 60 * 1000; // a failed fetch tried again after this long
constexpr size_t kKeptAreas = 8;
// an echo sent at most this often (and at most one a room visit: echoes_aurora.c)
constexpr Uint64 kSendGapMs = 3 * 60 * 1000;

enum { IDLE, LOADING, READY, FAILED };

struct Area {
  std::string name;
  Uint64 fetchedAt = 0;
  int state = IDLE;
  std::vector<PortEcho> echoes;
};

std::mutex sLock;
Area sArea;
std::vector<Area> sKept;
bool sLoading;
bool sOldRelay;     // the relay answered 404: no echoes on it (asked no more this run)
bool sSending;
Uint64 sSentAt;     // SDL_GetTicks of the last echo sent (0: none yet)

const char* testRelay() {
  const char* r = SDL_getenv("TTYD_SYNC_TEST_RELAY");
  return r != nullptr && r[0] != '\0' ? r : nullptr;
}

// tests ($TTYD_ECHOES_TEST_POLL=<ms>): an area fetched with no echoes asked again after this long, so a game
// that came in before another's echo was sent finds it
Uint64 testPollMs() {
  static const char* s = SDL_getenv("TTYD_ECHOES_TEST_POLL");
  return s != nullptr ? Uint64(std::strtoull(s, nullptr, 10)) : 0;
}

std::string areaOf(const char* map) {
  if (map == nullptr || std::strlen(map) < 4 || map[3] != '_') {
    return {};
  }
  for (int i = 0; i < 3; i++) {
    if (map[i] < 'a' || map[i] > 'z') {
      return {};
    }
  }
  return std::string(map, 3);
}

// "echoes <N>", then "<MAP> <HERO> <EVERY> <X,Y,Z,DIR,POSE> ..." lines
bool parse(const std::string& text, std::vector<PortEcho>& out) {
  if (text.compare(0, 7, "echoes ") != 0) {
    return false;
  }
  size_t at = text.find('\n');
  while (at != std::string::npos && at < text.size() && out.size() < 256) {
    size_t end = text.find('\n', at + 1);
    const std::string line = text.substr(at + 1, end == std::string::npos ? std::string::npos : end - at - 1);
    at = end;
    PortEcho e{};
    int used = 0;
    if (std::sscanf(line.c_str(), "%15s %d %d%n", e.map, &e.hero, &e.every, &used) != 3 || e.hero < 0 ||
        e.hero > 15 || e.every < 100 || e.every > 1000) {
      continue;
    }
    const char* p = line.c_str() + used;
    int x, y, z, d, pose, n;
    while (e.count < PORT_ECHO_SAMPLES_MAX && std::sscanf(p, " %d,%d,%d,%d,%d%n", &x, &y, &z, &d, &pose, &n) == 5) {
      PortEchoSample& s = e.s[e.count++];
      s.x = short(x < -20000 ? -20000 : x > 20000 ? 20000 : x);
      s.y = short(y < -20000 ? -20000 : y > 20000 ? 20000 : y);
      s.z = short(z < -20000 ? -20000 : z > 20000 ? 20000 : z);
      s.dir = (unsigned char)(d >= 0 && d < 36 ? d : 0);
      s.pose = (unsigned char)(pose >= 0 && pose < 16 ? pose : 0);
      p += n;
    }
    if (e.count >= 4) {
      out.push_back(e);
    }
  }
  return true;
}

void keepArea(Area area) {
  for (size_t i = 0; i < sKept.size(); i++) {
    if (sKept[i].name == area.name) {
      sKept.erase(sKept.begin() + std::ptrdiff_t(i));
      break;
    }
  }
  sKept.insert(sKept.begin(), std::move(area));
  if (sKept.size() > kKeptAreas - 1) {
    sKept.resize(kKeptAreas - 1);
  }
}

// one request: the relay's (https) or the tests' stand-in's; status (0: none) and its text
int ask(const std::string& relay, const std::string& area, const std::string& body, bool get, std::string& text) {
  const std::string path = "/echoes?area=" + area;
  if (testRelay() != nullptr) {
    static char out[16384];
    const int status = ssNetTestAsk(path.c_str(), get ? "get" : body.c_str(), out, sizeof(out));
    text = out; // (its status taken off)
    return status < 0 ? 0 : status;
  }
  std::vector<uint8_t> raw;
  std::string error;
  if (get) {
    if (!port_http::fetch(relay + path, raw, 256 * 1024, error, "text/plain")) {
      text = error;
      return error.find("404") != std::string::npos ? 404 : 0;
    }
    text.assign(raw.begin(), raw.end());
    return 200;
  }
  int status = 0;
  if (!port_http::post(relay + path, body, "text/plain", raw, status, 4096, error)) {
    text = error;
    return 0;
  }
  text.assign(raw.begin(), raw.end());
  return status;
}

void fetchArea(std::string area, std::string relay) {
  std::string text;
  std::vector<PortEcho> echoes;
  const int status = ask(relay, area, {}, true, text);
  int state = READY;
  bool old = false;
  if (status == 404 || (status == 200 && !parse(text, echoes))) {
    old = true; // (a relay without echoes: quietly none)
    state = FAILED;
    std::printf("[echoes] %s: this relay has no echoes\n", area.c_str());
  } else if (status != 200) {
    state = FAILED;
    std::printf("[echoes] %s: %d %.80s\n", area.c_str(), status, text.c_str());
  } else {
    std::printf("[echoes] %s: %zu echoes\n", area.c_str(), echoes.size());
  }
  std::fflush(stdout);
  std::lock_guard<std::mutex> lock(sLock);
  sLoading = false;
  sOldRelay = sOldRelay || old;
  if (sArea.name == area) {
    sArea.state = state;
    sArea.echoes = std::move(echoes);
    sArea.fetchedAt = SDL_GetTicks();
  } else if (state == READY) {
    Area kept;
    kept.name = area;
    kept.state = state;
    kept.echoes = std::move(echoes);
    kept.fetchedAt = SDL_GetTicks();
    keepArea(std::move(kept));
  }
}

void sendEcho(std::string area, std::string relay, std::string body, std::string map, int samples) {
  std::string text;
  const int status = ask(relay, area, body, false, text);
  std::printf("[echoes] sent %s: %d samples: %d %.60s\n", map.c_str(), samples, status,
              text.substr(0, text.find('\n')).c_str());
  std::fflush(stdout);
  std::lock_guard<std::mutex> lock(sLock);
  sSending = false;
  if (status == 404) {
    sOldRelay = true;
  }
}

std::string relayHttps() { return portrelay::relayBase(); }

// the mouse on the Options prompt over an echo Mario stands by (echoes_aurora.c): a left click on it opens the
// echoes' Options (the event taken); a finger's tap comes to it through the game's own taps (portMenuTapZone)
int promptEvent(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  float box[4];
  if (e->type != SDL_EVENT_MOUSE_BUTTON_DOWN || e->button.button != SDL_BUTTON_LEFT ||
      e->button.which == SDL_TOUCH_MOUSEID || !portEchoesPromptBox(box)) {
    return 0;
  }
  if (e->button.x < box[0] || e->button.x > box[2] || e->button.y < box[1] || e->button.y > box[3]) {
    return 0;
  }
  portEchoesOptionsClick();
  return 1;
}

struct Register {
  Register() {
    portSettingsDeclare("paper_echoes", 0, 0, 1);
    portSettingsAddToggle("Multiplayer", "Paper echoes",
                          "Faint paper silhouettes of other players passing through the room you're in. Now and "
                          "then a few seconds of your own walk are shared the same way, with no name. Off, nothing "
                          "is fetched or sent.",
                          0, "paper_echoes", "echoes ghosts phantoms silhouettes paper online community others");
    portSettingsAddOverlay(nullptr, promptEvent);
  }
} sRegister;

} // namespace

extern "C" int portEchoesOn(void) {
  static int* sOn = portSettingsDeclare("paper_echoes", 0, 0, 1);
  if (sOn == nullptr || *sOn == 0 || !portLabOn("echoes") || portReplayActive()) {
    return 0;
  }
  return testRelay() != nullptr || !relayHttps().empty() ? 1 : 0;
}

extern "C" void portEchoesWant(const char* map) {
  const std::string area = areaOf(map);
  if (area.empty()) {
    return;
  }
  std::string relay;
  {
    std::lock_guard<std::mutex> lock(sLock);
    if (sOldRelay) {
      return;
    }
    if (sArea.name != area) {
      if (sArea.state == READY) {
        keepArea(std::move(sArea));
      }
      sArea = Area{};
      sArea.name = area;
      for (size_t i = 0; i < sKept.size(); i++) {
        if (sKept[i].name == area) {
          sArea = std::move(sKept[i]);
          sKept.erase(sKept.begin() + std::ptrdiff_t(i));
          break;
        }
      }
    }
    Uint64 keep = sArea.state == READY ? kKeepMs : kRetryMs;
    if (sArea.state == READY && sArea.echoes.empty() && testPollMs() != 0) {
      keep = testPollMs();
    }
    const bool stale = sArea.fetchedAt == 0 || SDL_GetTicks() - sArea.fetchedAt > keep;
    if (sLoading || !stale) {
      return;
    }
    relay = relayHttps();
    if (relay.empty() && testRelay() == nullptr) {
      sArea.state = FAILED;
      sArea.fetchedAt = SDL_GetTicks();
      return;
    }
    sLoading = true;
    sArea.state = LOADING;
  }
  if (testRelay() != nullptr) {
    fetchArea(area, relay); // (the tests' stand-in: asked here and now, as letters are)
  } else {
    portDetach(fetchArea, area, relay);
  }
}

extern "C" int portEchoesCount(const char* map) {
  std::lock_guard<std::mutex> lock(sLock);
  int n = 0;
  for (const PortEcho& e : sArea.echoes) {
    n += std::strcmp(e.map, map) == 0 ? 1 : 0;
  }
  return n;
}

extern "C" int portEchoesGet(const char* map, int i, PortEcho* out) {
  std::lock_guard<std::mutex> lock(sLock);
  for (const PortEcho& e : sArea.echoes) {
    if (std::strcmp(e.map, map) == 0 && i-- == 0) {
      *out = e;
      return 1;
    }
  }
  return 0;
}

extern "C" int portEchoesMaySend(void) {
  std::lock_guard<std::mutex> lock(sLock);
  return !sOldRelay && !sSending && (sSentAt == 0 || SDL_GetTicks() - sSentAt >= kSendGapMs) ? 1 : 0;
}

extern "C" void portEchoesSend(const PortEcho* e) {
  const std::string area = areaOf(e->map);
  if (area.empty() || e->count < 4 || !portEchoesOn()) {
    return;
  }
  std::string body;
  char buf[64];
  std::snprintf(buf, sizeof(buf), "echo %s %d %d", e->map, e->hero < 0 || e->hero > 15 ? 0 : e->hero, e->every);
  body = buf;
  for (int i = 0; i < e->count && i < PORT_ECHO_SAMPLES_MAX; i++) {
    std::snprintf(buf, sizeof(buf), " %d,%d,%d,%d,%d", e->s[i].x, e->s[i].y, e->s[i].z, e->s[i].dir % 36,
                  e->s[i].pose % 16);
    body += buf;
  }
  const std::string relay = relayHttps();
  {
    std::lock_guard<std::mutex> lock(sLock);
    if (sOldRelay || sSending || (relay.empty() && testRelay() == nullptr)) {
      return;
    }
    sSending = true;
    sSentAt = SDL_GetTicks();
  }
  if (testRelay() != nullptr) {
    sendEcho(area, relay, body, e->map, e->count);
  } else {
    portDetach(sendEcho, area, relay, body, std::string(e->map), e->count);
  }
}
