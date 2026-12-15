// An Archipelago client (archipelago.gg's network protocol): connects a slot
// to a multiworld server, receives its items, sends its checked locations.
// Networking runs on a thread of its own; everything a game sees happens in
// poll(), on the game's thread.
#pragma once

#include "port/json.h"

#include <chrono>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <vector>

namespace port_ap {

class WebSocket;

struct NetworkItem {
  int64_t item = 0;
  int64_t location = 0;
  int player = 0;
  int flags = 0; // 1 progression, 2 useful, 4 trap
};

struct Settings {
  std::string server;   // host:port, ws://... or wss://...
  std::string slot;     // the player's name in the multiworld
  std::string password;
  std::string game;     // the game's name as its apworld has it
  // the games to try next, in order, when the server says the slot plays another (InvalidGame): a slot of
  // Paper Cut's own world after one of TTYD's
  std::vector<std::string> otherGames;
  int itemsHandling = 0b111;
  std::vector<std::string> tags;
  std::string uuid; // this player's, the same every time ("" a new one per connection)
};

enum class Status { Off, Connecting, Connected, Failed };

// The addresses to try for what the player typed, in order: as typed when it has ws:// or wss://;
// otherwise wss:// then ws:// (a room on the internet), or ws:// first for this computer or the home
// network (a local server is plain unless given certificates). Spaces around it and a text client's
// "/connect " before it are dropped; nothing for an empty address. secure: whether wss:// works here.
std::vector<std::string> connectUrls(const std::string& typed, bool secure);

class Client {
public:
  struct Callbacks {
    // connected: the slot's data, the locations the server has as checked
    std::function<void(const port_json::Json& slotData, const std::set<int64_t>& checked)> connected;
    // every item the slot has, from index on (a reconnect starts at 0)
    std::function<void(int index, const std::vector<NetworkItem>& items)> items;
    // a text line for the player (another's find, chat, the server's)
    std::function<void(const std::string& text)> print;
    // a DeathLink from another player
    std::function<void(const std::string& source, const std::string& cause)> deathLink;
    // what a LocationScouts found: each location's item and whose it is (NetworkItem.player: the receiver)
    std::function<void(const std::vector<NetworkItem>& items)> locationInfo;
    // a hint (PrintJSON "Hint"): the item (its location, and player: who finds it there), who receives
    // it, whether it's found already, and the server's line for it
    std::function<void(const NetworkItem& item, int receiving, bool found, const std::string& text)> hint;
    // every packet the client sends, as sent (tests: tests/port/ap_client_test.cpp)
    std::function<void(const std::string& text)> sent;
  };

  explicit Client(Callbacks callbacks);
  ~Client();

  // a packet (a JSON array of commands) handled as if the server had sent it, on the caller's thread
  // (tests); false when it isn't one
  bool inject(const std::string& text);

  void start(const Settings& settings);
  void stop();
  // on the game's thread: the queued packets, as callbacks
  void poll();
  // before the game runs (the launcher): only the joining's own packets (RoomInfo's Connect, a refusal, the
  // data package), no callbacks; the slot's Connected and all after it wait for the game's poll(). Without
  // it a Connect from the launcher never went out: the server saw no player and the status said
  // "connecting" for good
  void pollJoin();

  Status status() const;
  std::string message() const; // why it failed, or where it is

  void checkLocations(const std::vector<int64_t>& locations);
  void goal();
  void sendDeathLink(const std::string& cause);
  void setValue(const std::string& key, port_json::Json value); // the server's data storage
  void say(const std::string& text);
  // the items at these locations (LocationInfo, to callbacks.locationInfo); no hints made
  void scout(const std::vector<int64_t>& locations);
  // the connection's tags now (ConnectUpdate): "DeathLink" on or off
  void setTags(const std::vector<std::string>& tags);
  // Connected's: the slot's locations not checked yet, and checked
  const std::set<int64_t>& missingLocations() const { return mMissing; }
  const std::set<int64_t>& checkedLocations() const { return mChecked; }
  // the server said no (a wrong password or slot): trying again won't help
  bool refused() const { return mRefused; }
  const std::string& seedName() const { return mSeedName; }
  // the game this connection plays (Settings.game, or the one of otherGames the slot took)
  const std::string& game() const { return mSettings.game; }

  std::string playerName(int slot) const;
  std::string itemName(int64_t id, int slot) const;
  std::string locationName(int64_t id, int slot) const;
  std::string slotGame(int slot) const; // the game a slot plays ("" unknown)
  int slot() const { return mSlot; }
  int team() const { return mTeam; }
  // hints: this slot's points (Connected, RoomUpdate) and a hint's cost in percent of its locations (RoomInfo)
  int hintPoints() const { return mHintPoints; }
  int hintCostPercent() const { return mHintCost; }
  // the room's permissions (RoomInfo): "release", "collect", "remaining": 0 disabled, 1 enabled,
  // 2 goal, 6 auto, 7 auto-enabled (Archipelago's Permission); -1 not told
  int permission(const std::string& name) const;

private:
  bool send(const port_json::Json& packet);
  void handle(const port_json::Json& cmd);
  void sendConnect();
  void setStatus(Status s, std::string message);
  // still connecting kConnectTimeoutMs after start(): stopped, and the status says so
  void expire();

  // One connection's state, shared with its thread. The game never waits for that thread (one in a
  // name's lookup or a connect can take until the OS's timeout, tens of seconds): stop() marks it
  // stopped, closes its socket once connected, and lets the thread end by itself with this state;
  // the next start() makes a new one, so a thread still finishing never touches it.
  struct Link {
    mutable std::mutex lock;
    std::deque<port_json::Json> inbox; // commands from the server
    Status status = Status::Off;
    std::string message;
    std::shared_ptr<WebSocket> socket; // set once connected
    bool stop = false;
  };
  static void run(std::shared_ptr<Link> link, Settings settings);
  static void setStatusOf(Link& link, Status s, std::string message);

  Callbacks mCallbacks;
  std::shared_ptr<Link> mLink = std::make_shared<Link>();
  Settings mSettings;
  int mSlot = 0, mTeam = 0;
  int mItemsHeld = 0; // the slot's items had so far (ReceivedItems: the next batch's index)
  bool mRefused = false;
  bool mJoinHeld = false; // pollJoin() saw the slot's Connected: the game's poll() takes it from there
  std::chrono::steady_clock::time_point mStartedAt{}; // the last start()'s; none: stopped
  size_t mOtherGame = 0; // the otherGames tried so far
  std::string mSeedName;
  std::set<int64_t> mMissing, mChecked, mPendingChecks;
  bool mPendingGoal = false;
  int mHintPoints = 0, mHintCost = 0;
  std::map<std::string, int> mPermissions;
  std::map<int, std::string> mPlayers;       // slot -> alias
  std::map<int, std::string> mSlotGames;     // slot -> game
  std::map<std::string, std::map<int64_t, std::string>> mItemNames, mLocationNames; // by game
};

} // namespace port_ap
