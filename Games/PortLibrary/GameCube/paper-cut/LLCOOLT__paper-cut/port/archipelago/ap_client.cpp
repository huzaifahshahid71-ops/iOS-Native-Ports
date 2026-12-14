// port/archipelago/ap_client.h. The protocol: archipelago.gg's network
// protocol documentation (docs/network protocol.md in ArchipelagoMW/Archipelago).
#include "ap_client.h"
#include "websocket.h"

#include <SDL3/SDL.h>

#include <cctype>
#include <chrono>
#include <cstdio>
#include <random>

// the thread's own alternate signal stack for crash reports (port/platform.h)
extern "C" void portCrashThreadInit(void);

namespace port_ap {

using port_json::Json;

namespace {

Json field(const char* name, Json v) { return port_json::object({{name, std::move(v)}}); }

double num(const Json* v, double fallback = 0) { return v != nullptr && v->type == Json::Number ? v->n : fallback; }

std::string randomUuid() {
  std::random_device rd;
  char buf[33];
  for (int i = 0; i < 32; i++) {
    buf[i] = "0123456789abcdef"[rd() & 15];
  }
  buf[32] = 0;
  return buf;
}

} // namespace

Client::Client(Callbacks callbacks) : mCallbacks(std::move(callbacks)) {}

Client::~Client() { stop(); }

void Client::start(const Settings& settings) {
  stop();
  mSettings = settings;
  mRefused = false;
  mOtherGame = 0;
  mItemsHeld = 0;
  mSlot = 0;
  mTeam = 0;
  mHintPoints = 0;
  mHintCost = 0;
  mSeedName.clear();
  mMissing.clear();
  mChecked.clear();
  mPendingChecks.clear();
  mPendingGoal = false;
  mPermissions.clear();
  mPlayers.clear();
  mSlotGames.clear();
  mItemNames.clear();
  mLocationNames.clear();
#ifdef __EMSCRIPTEN__ // (one thread: nothing to keep the connection with while the game runs)
  setStatus(Status::Failed, "connecting to a server isn't in the browser yet");
  return;
#endif
  setStatus(Status::Connecting, "connecting to " + settings.server);
  mStartedAt = std::chrono::steady_clock::now();
  std::thread(&Client::run, mLink, settings).detach(); // never waited for: see Link
}

void Client::stop() {
  mStartedAt = {};
  mJoinHeld = false;
  std::shared_ptr<WebSocket> socket;
  Status status;
  std::string message;
  {
    std::lock_guard lock(mLink->lock);
    mLink->stop = true;
    socket = mLink->socket; // (none while connecting: the thread sees stop once connected, and closes it)
    status = mLink->status;
    message = mLink->message;
  }
  if (socket) {
    // ends a receive in progress, never waiting on the server; the full close is the last user's (the
    // thread's, as it lets go of the link), never the game's
    socket->interrupt();
  }
  // a new state: the old one stays the thread's until it ends; what shows carries over
  mLink = std::make_shared<Link>();
  if (status == Status::Connecting || status == Status::Connected) {
    status = Status::Off;
    message = "disconnected";
  }
  mLink->status = status;
  mLink->message = std::move(message);
}

void Client::setStatusOf(Link& link, Status s, std::string message) {
  std::lock_guard lock(link.lock);
  link.status = s;
  link.message = std::move(message);
  SDL_Log("archipelago: %s", link.message.c_str());
}

void Client::setStatus(Status s, std::string message) { setStatusOf(*mLink, s, std::move(message)); }

Status Client::status() const {
  std::lock_guard lock(mLink->lock);
  return mLink->status;
}

std::string Client::message() const {
  std::lock_guard lock(mLink->lock);
  return mLink->message;
}

std::vector<std::string> connectUrls(const std::string& typed, bool secure) {
  // as pasted: spaces and line ends around it, and the text client's "/connect " before it
  size_t a = typed.find_first_not_of(" \t\r\n"), b = typed.find_last_not_of(" \t\r\n");
  std::string server = a == std::string::npos ? std::string() : typed.substr(a, b - a + 1);
  if (server.rfind("/connect ", 0) == 0) {
    server = server.substr(9);
    a = server.find_first_not_of(" \t");
    server = a == std::string::npos ? std::string() : server.substr(a);
  }
  if (server.empty()) return {};
  if (server.find("://") != std::string::npos) return {server};
  // this computer's or the home network's: a server there (Archipelago's own MultiServer) is ws:// unless
  // it was given certificates, so that one first; a room on the internet (archipelago.gg's) is wss://
  std::string host = server.substr(0, server.find('/'));
  if (!host.empty() && host[0] == '[') {
    host = host.substr(1, host.find(']') - 1);
  } else if (host.find(':') == host.rfind(':')) {
    host = host.substr(0, host.find(':'));
  }
  for (char& c : host) c = char(std::tolower(static_cast<unsigned char>(c)));
  int o1 = -1, o2 = -1;
  std::sscanf(host.c_str(), "%d.%d", &o1, &o2);
  const bool near = host == "localhost" || host == "::1" || o1 == 127 || o1 == 10 || (o1 == 192 && o2 == 168) ||
                    (o1 == 172 && o2 >= 16 && o2 <= 31) ||
                    (host.size() > 6 && host.compare(host.size() - 6, 6, ".local") == 0);
  std::vector<std::string> urls;
  if (near || !secure) urls.push_back("ws://" + server);
  if (secure) urls.push_back("wss://" + server);
  if (!near && secure) urls.push_back("ws://" + server);
  return urls;
}

// The network thread: connect (connectUrls' tries in turn), then queue every command the server
// sends. Only its own link: the Client may be gone.
void Client::run(std::shared_ptr<Link> link, Settings settings) {
  portCrashThreadInit(); // (a stack overflow here reported too)
  const std::vector<std::string> urls = connectUrls(settings.server, WebSocket::secureSupported());
  if (urls.empty()) {
    setStatusOf(*link, Status::Failed, "no server address");
    return;
  }
  std::string error;
  std::shared_ptr<WebSocket> socket;
  for (const std::string& url : urls) {
    std::shared_ptr<WebSocket> s = WebSocket::create();
    {
      std::lock_guard lock(link->lock);
      if (link->stop) {
        return;
      }
      link->socket = s;
    }
    std::string why;
    if (s->connect(url, why)) {
      socket = std::move(s);
      break;
    }
    {
      std::lock_guard lock(link->lock);
      if (link->socket == s) {
        link->socket.reset();
      }
    }
    s->close();
    // (each try's reason: an address without ws:// or wss:// tries both, and the secure one's is
    // usually the one that matters: a server that speaks only wss:// gives ws:// no answer)
    error += (error.empty() ? "" : "; ") + url.substr(0, url.find("://") + 3) + " " + why;
    std::lock_guard lock(link->lock);
    if (link->stop) {
      return;
    }
  }
  {
    std::lock_guard lock(link->lock);
    if (link->stop) { // stopped while connecting: nothing to show (a newer state shows)
      if (socket) {
        socket->close();
      }
      return;
    }
    link->socket = socket;
  }
  if (!socket) {
    setStatusOf(*link, Status::Failed, "can't connect to " + settings.server + ": " + error);
    return;
  }
  std::string text;
  while (socket->receive(text)) {
    Json packet;
    std::string why;
    if (!port_json::parseJson(std::vector<uint8_t>(text.begin(), text.end()), packet, why) ||
        packet.type != Json::Array) {
      continue;
    }
    std::lock_guard lock(link->lock);
    if (link->stop) {
      break;
    }
    for (Json& cmd : packet.items) {
      link->inbox.push_back(std::move(cmd));
    }
  }
  std::lock_guard lock(link->lock);
  if (link->status != Status::Failed && !link->stop) {
    link->status = Status::Failed;
    link->message = "the server closed the connection";
  }
}

bool Client::send(const Json& packet) {
  std::shared_ptr<WebSocket> socket;
  {
    std::lock_guard lock(mLink->lock);
    socket = mLink->socket;
  }
  const std::string text = port_json::dump(port_json::array({packet}));
  if (mCallbacks.sent) mCallbacks.sent(text);
  return socket && socket->send(text);
}

bool Client::inject(const std::string& text) {
  Json packet;
  std::string why;
  if (!port_json::parseJson(std::vector<uint8_t>(text.begin(), text.end()), packet, why) || packet.type != Json::Array) {
    return false;
  }
  for (const Json& cmd : packet.items) handle(cmd);
  return true;
}

// A connection still not let in a minute after start() (no route, a firewall dropping it, a server that never
// answers): stopped, and the status says why, never "connecting" for good. Each try's own steps have their
// timeouts (websocket.cpp, ap_tls_socket.cpp); this is the whole of it, the slot's Connected included
constexpr auto kConnectTimeout = std::chrono::seconds(60);

void Client::expire() {
  if (mStartedAt == std::chrono::steady_clock::time_point{} || mJoinHeld || status() != Status::Connecting ||
      std::chrono::steady_clock::now() - mStartedAt < kConnectTimeout) {
    return;
  }
  {
    std::lock_guard lock(mLink->lock);
    for (const Json& c : mLink->inbox) {
      if (c.str("cmd") == "Connected") return; // (let in just now: handled next)
    }
  }
  const std::string server = mSettings.server;
  stop();
  setStatus(Status::Failed, "can't connect to " + server + ": no answer from the server in 60 s");
}

void Client::pollJoin() {
  expire();
  for (;;) {
    Json cmd;
    {
      std::lock_guard lock(mLink->lock);
      if (mLink->inbox.empty() || mLink->status != Status::Connecting) {
        return;
      }
      const std::string name = mLink->inbox.front().str("cmd");
      if (name != "RoomInfo" && name != "ConnectionRefused" && name != "DataPackage") {
        // the slot let in: it says so now; the game's poll() hands the slot to the game
        for (const Json& c : mLink->inbox) {
          if (!mJoinHeld && c.str("cmd") == "Connected") {
            mJoinHeld = true;
            mLink->message = "connected as " + mSettings.slot;
          }
        }
        return;
      }
      cmd = std::move(mLink->inbox.front());
      mLink->inbox.pop_front();
    }
    handle(cmd);
  }
}

void Client::poll() {
  expire();
  std::deque<Json> inbox;
  {
    std::lock_guard lock(mLink->lock);
    inbox.swap(mLink->inbox);
  }
  for (const Json& cmd : inbox) {
    handle(cmd);
  }
}

void Client::sendConnect() {
  Json tags = port_json::array();
  for (const std::string& t : mSettings.tags) {
    tags.items.push_back(port_json::string(t));
  }
  send(port_json::object({
      {"cmd", port_json::string("Connect")},
      {"password", port_json::string(mSettings.password)},
      {"game", port_json::string(mSettings.game)},
      {"name", port_json::string(mSettings.slot)},
      {"uuid", port_json::string(mSettings.uuid.empty() ? randomUuid() : mSettings.uuid)},
      {"version", port_json::object({{"major", port_json::number(0)}, {"minor", port_json::number(6)},
                                     {"build", port_json::number(2)}, {"class", port_json::string("Version")}})},
      {"items_handling", port_json::number(mSettings.itemsHandling)},
      {"tags", tags},
      {"slot_data", port_json::boolean(true)},
  }));
}

void Client::handle(const Json& cmd) {
  const std::string name = cmd.str("cmd");
  if (name == "RoomUpdate") {
    if (cmd.get("hint_points") != nullptr) mHintPoints = int(num(cmd.get("hint_points")));
    if (cmd.get("hint_cost") != nullptr) mHintCost = int(num(cmd.get("hint_cost")));
    if (const Json* c = cmd.get("checked_locations"); c != nullptr) {
      for (const Json& x : c->items) {
        mChecked.insert(int64_t(x.n));
        mMissing.erase(int64_t(x.n));
      }
    }
    return;
  }
  if (name == "RoomInfo") {
    mSeedName = cmd.str("seed_name");
    mHintCost = int(num(cmd.get("hint_cost")));
    mPermissions.clear();
    if (const Json* p = cmd.get("permissions"); p != nullptr) {
      for (const auto& [k, v] : p->fields) mPermissions[k] = int(v.n);
    }
    // the games' names first (a small data package), then the slot
    Json games = port_json::array();
    if (const Json* g = cmd.get("games"); g != nullptr && g->type == Json::Array) {
      games = *g;
    }
    send(port_json::object({{"cmd", port_json::string("GetDataPackage")}, {"games", games}}));
    sendConnect();
  } else if (name == "ConnectionRefused") {
    std::string why;
    if (const Json* e = cmd.get("errors"); e != nullptr) {
      for (const Json& x : e->items) {
        why += (why.empty() ? "" : ", ") + x.s;
      }
    }
    if (why.find("InvalidGame") != std::string::npos && mOtherGame < mSettings.otherGames.size()) {
      // the slot plays another game: the next one this client can play, on the same connection
      mSettings.game = mSettings.otherGames[mOtherGame++];
      sendConnect();
      return;
    }
    mRefused = true;
    setStatus(Status::Failed, "the server refused: " + (why.empty() ? std::string("no reason given") : why));
  } else if (name == "Connected") {
    mSlot = int(num(cmd.get("slot")));
    mTeam = int(num(cmd.get("team")));
    mHintPoints = int(num(cmd.get("hint_points")));
    mPlayers.clear();
    if (const Json* players = cmd.get("players"); players != nullptr) {
      for (const Json& p : players->items) {
        mPlayers[int(num(p.get("slot")))] = p.str("alias").empty() ? p.str("name") : p.str("alias");
      }
    }
    mSlotGames.clear();
    if (const Json* info = cmd.get("slot_info"); info != nullptr) {
      for (const auto& [k, v] : info->fields) {
        mSlotGames[std::atoi(k.c_str())] = v.str("game");
      }
    }
    std::set<int64_t> checked;
    if (const Json* c = cmd.get("checked_locations"); c != nullptr) {
      for (const Json& x : c->items) {
        checked.insert(int64_t(x.n));
      }
    }
    mChecked = checked;
    mMissing.clear();
    if (const Json* m = cmd.get("missing_locations"); m != nullptr) {
      for (const Json& x : m->items) {
        mMissing.insert(int64_t(x.n));
      }
    }
    setStatus(Status::Connected, "connected as " + mSettings.slot);
    if (!mPendingChecks.empty()) {
      std::vector<int64_t> pending(mPendingChecks.begin(), mPendingChecks.end());
      mPendingChecks.clear();
      checkLocations(pending);
    }
    if (mPendingGoal) {
      mPendingGoal = false;
      goal();
    }
    if (mCallbacks.connected) {
      const Json* data = cmd.get("slot_data");
      mCallbacks.connected(data != nullptr ? *data : Json(), checked);
    }
  } else if (name == "ReceivedItems") {
    std::vector<NetworkItem> items;
    if (const Json* list = cmd.get("items"); list != nullptr) {
      for (const Json& i : list->items) {
        items.push_back({int64_t(num(i.get("item"))), int64_t(num(i.get("location"))), int(num(i.get("player"))),
                         int(num(i.get("flags")))});
      }
    }
    // The protocol's rule: a batch starts where the last ended (index 0: every item again). One that starts
    // past it means some were missed; they're asked for again (Sync: the server answers with all of them,
    // from 0), never skipped, or every item after the gap would sit one place off for good.
    const Json* at = cmd.get("index");
    if (at == nullptr || at->type != Json::Number) {
      return; // (not a batch: a reset to nothing it isn't)
    }
    const int index = int(at->n);
    if (index < 0 || index > mItemsHeld) {
      SDL_Log("archipelago: items from %d, but %d held: asking for them all again", index, mItemsHeld);
      send(port_json::object({{"cmd", port_json::string("Sync")}}));
      return;
    }
    mItemsHeld = index + int(items.size()); // (as the callback keeps them: from index on, replaced)
    if (mCallbacks.items) {
      mCallbacks.items(index, items);
    }
  } else if (name == "DataPackage") {
    if (const Json* games = cmd.get("data") ? cmd.get("data")->get("games") : nullptr; games != nullptr) {
      for (const auto& [game, pkg] : games->fields) {
        if (const Json* items = pkg.get("item_name_to_id"); items != nullptr) {
          for (const auto& [n, id] : items->fields) {
            mItemNames[game][int64_t(id.n)] = n;
          }
        }
        if (const Json* locs = pkg.get("location_name_to_id"); locs != nullptr) {
          for (const auto& [n, id] : locs->fields) {
            mLocationNames[game][int64_t(id.n)] = n;
          }
        }
      }
    }
  } else if (name == "PrintJSON") {
    // the parts' text, ids as names
    std::string text;
    if (const Json* parts = cmd.get("data"); parts != nullptr) {
      for (const Json& p : parts->items) {
        const std::string type = p.str("type");
        const std::string t = p.str("text");
        const int owner = int(num(p.get("player"), mSlot));
        if (type == "player_id") {
          text += playerName(std::atoi(t.c_str()));
        } else if (type == "item_id") {
          text += itemName(std::atoll(t.c_str()), owner);
        } else if (type == "location_id") {
          text += locationName(std::atoll(t.c_str()), owner);
        } else {
          text += t;
        }
      }
    }
    if (cmd.str("type") == "Hint" && mCallbacks.hint) {
      // (item: the hinted NetworkItem, its player the finding slot; receiving: whose it is)
      if (const Json* i = cmd.get("item"); i != nullptr) {
        const NetworkItem item{int64_t(num(i->get("item"))), int64_t(num(i->get("location"))),
                               int(num(i->get("player"))), int(num(i->get("flags")))};
        const Json* found = cmd.get("found");
        mCallbacks.hint(item, int(num(cmd.get("receiving"))), found != nullptr && found->b, text);
      }
    }
    if (!text.empty() && mCallbacks.print) {
      mCallbacks.print(text);
    }
  } else if (name == "LocationInfo") {
    std::vector<NetworkItem> items;
    if (const Json* list = cmd.get("locations"); list != nullptr) {
      for (const Json& i : list->items) {
        items.push_back({int64_t(num(i.get("item"))), int64_t(num(i.get("location"))), int(num(i.get("player"))),
                         int(num(i.get("flags")))});
      }
    }
    if (mCallbacks.locationInfo) {
      mCallbacks.locationInfo(items);
    }
  } else if (name == "Bounced") {
    bool death = false;
    if (const Json* tags = cmd.get("tags"); tags != nullptr) {
      for (const Json& t : tags->items) {
        death |= t.s == "DeathLink";
      }
    }
    const Json* data = cmd.get("data");
    if (death && data != nullptr && mCallbacks.deathLink && data->str("source") != mSettings.slot) {
      mCallbacks.deathLink(data->str("source"), data->str("cause"));
    }
  }
}

void Client::checkLocations(const std::vector<int64_t>& locations) {
  if (locations.empty()) {
    return;
  }
  if (status() != Status::Connected) {
    mPendingChecks.insert(locations.begin(), locations.end());
    return;
  }
  Json ids = port_json::array();
  for (int64_t l : locations) {
    ids.items.push_back(port_json::number(double(l)));
  }
  if (!send(port_json::object({{"cmd", port_json::string("LocationChecks")}, {"locations", ids}}))) {
    mPendingChecks.insert(locations.begin(), locations.end());
  }
}

void Client::goal() {
  // ClientStatus.CLIENT_GOAL
  if (status() != Status::Connected ||
      !send(port_json::object({{"cmd", port_json::string("StatusUpdate")}, {"status", port_json::number(30)}}))) {
    mPendingGoal = true;
  }
}

void Client::sendDeathLink(const std::string& cause) {
  const double now = std::chrono::duration<double>(std::chrono::system_clock::now().time_since_epoch()).count();
  send(port_json::object({
      {"cmd", port_json::string("Bounce")},
      {"tags", port_json::array({port_json::string("DeathLink")})},
      {"data", port_json::object({{"time", port_json::number(now)}, {"source", port_json::string(mSettings.slot)},
                                  {"cause", port_json::string(cause)}})},
  }));
}

void Client::setValue(const std::string& key, Json value) {
  send(port_json::object({
      {"cmd", port_json::string("Set")},
      {"key", port_json::string(key)},
      {"default", port_json::number(0)},
      {"want_reply", port_json::boolean(false)},
      {"operations", port_json::array({port_json::object(
                         {{"operation", port_json::string("replace")}, {"value", std::move(value)}})})},
  }));
}

void Client::scout(const std::vector<int64_t>& locations) {
  if (locations.empty()) {
    return;
  }
  Json ids = port_json::array();
  for (int64_t l : locations) {
    ids.items.push_back(port_json::number(double(l)));
  }
  send(port_json::object(
      {{"cmd", port_json::string("LocationScouts")}, {"locations", ids}, {"create_as_hint", port_json::number(0)}}));
}

void Client::setTags(const std::vector<std::string>& tags) {
  mSettings.tags = tags;
  Json list = port_json::array();
  for (const std::string& t : tags) {
    list.items.push_back(port_json::string(t));
  }
  send(port_json::object({{"cmd", port_json::string("ConnectUpdate")}, {"tags", list}}));
}

void Client::say(const std::string& text) {
  send(port_json::object({{"cmd", port_json::string("Say")}, {"text", port_json::string(text)}}));
}

std::string Client::playerName(int slot) const {
  const auto it = mPlayers.find(slot);
  if (it != mPlayers.end()) return it->second;
  // slot 0 is the server itself (starting items, !getitem, a host's sends): the protocol docs' "Archipelago"
  return slot == 0 ? std::string("Archipelago") : "player " + std::to_string(slot);
}

std::string Client::itemName(int64_t id, int slot) const {
  const auto g = mSlotGames.find(slot);
  if (g != mSlotGames.end()) {
    if (const auto t = mItemNames.find(g->second); t != mItemNames.end()) {
      if (const auto it = t->second.find(id); it != t->second.end()) {
        return it->second;
      }
    }
  }
  return "item " + std::to_string(id);
}

std::string Client::slotGame(int slot) const {
  const auto g = mSlotGames.find(slot);
  return g != mSlotGames.end() ? g->second : std::string();
}

int Client::permission(const std::string& name) const {
  const auto p = mPermissions.find(name);
  return p != mPermissions.end() ? p->second : -1;
}

std::string Client::locationName(int64_t id, int slot) const {
  const auto g = mSlotGames.find(slot);
  if (g != mSlotGames.end()) {
    if (const auto t = mLocationNames.find(g->second); t != mLocationNames.end()) {
      if (const auto it = t->second.find(id); it != t->second.end()) {
        return it->second;
      }
    }
  }
  return "location " + std::to_string(id);
}

} // namespace port_ap
