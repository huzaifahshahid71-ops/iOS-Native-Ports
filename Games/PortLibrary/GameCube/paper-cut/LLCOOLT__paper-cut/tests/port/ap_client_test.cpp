// ap_client_test: the Archipelago client's protocol handling (port/archipelago/ap_client.cpp),
// written from Archipelago's network protocol documentation.
//
//   ap_client_test                 the packets handled offline (Client::inject), every reply checked
//   ap_client_test live PORT       against a stand-in server on 127.0.0.1:PORT
//                                  (tools/port/ap_standin_server.py, slot "Mario"; tests/port/ap_client_check.py
//                                  starts it): typed addresses, a quiet room, a refusal, nobody listening
//
// The players' reports it covers (0.5.0, Discussion #52): "no response from the server" (an address
// without ws:// whose wss:// try never ended on Windows; no wss:// at all on Linux then), every received
// item shown as Vivian (an item named by this game's table instead of its owner's game), and items
// that would sit one place off after a missed batch.
#include "ap_client.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

extern "C" void portCrashThreadInit(void) {}

namespace {

int sFailed = 0;

void expect(bool ok, const char* what, const std::string& detail = std::string()) {
  if (!ok) {
    sFailed++;
    std::printf("FAIL: %s%s%s\n", what, detail.empty() ? "" : ": ", detail.c_str());
  } else {
    std::printf("ok: %s\n", what);
  }
}

std::string join(const std::vector<std::string>& v) {
  std::string s;
  for (const std::string& x : v) s += (s.empty() ? "" : " | ") + x;
  return s;
}

bool has(const std::string& text, const char* part) { return text.find(part) != std::string::npos; }

constexpr const char* kGame = "Paper Mario: The Thousand-Year Door";

void testUrls() {
  using port_ap::connectUrls;
  using V = std::vector<std::string>;
  expect(connectUrls("archipelago.gg:38281", true) == V{"wss://archipelago.gg:38281", "ws://archipelago.gg:38281"},
         "an internet room: wss:// first", join(connectUrls("archipelago.gg:38281", true)));
  expect(connectUrls("  /connect archipelago.gg:38281 \r\n", true) ==
             V{"wss://archipelago.gg:38281", "ws://archipelago.gg:38281"},
         "a pasted \"/connect\" line, spaces and line end dropped");
  expect(connectUrls("localhost:38281", true) == V{"ws://localhost:38281", "wss://localhost:38281"},
         "this computer: ws:// first", join(connectUrls("localhost:38281", true)));
  expect(connectUrls("127.0.0.1:38281", true)[0] == "ws://127.0.0.1:38281", "127.0.0.1: ws:// first");
  expect(connectUrls("192.168.1.20:38281", true)[0] == "ws://192.168.1.20:38281", "the home network: ws:// first");
  expect(connectUrls("172.20.0.3:38281", true)[0] == "ws://172.20.0.3:38281", "172.16/12: ws:// first");
  expect(connectUrls("172.32.0.3:38281", true)[0] == "wss://172.32.0.3:38281", "172.32 is the internet's");
  expect(connectUrls("[::1]:38281", true)[0] == "ws://[::1]:38281", "IPv6 loopback: ws:// first");
  expect(connectUrls("wss://archipelago.gg:38281", true) == V{"wss://archipelago.gg:38281"}, "wss:// kept as typed");
  expect(connectUrls("ws://archipelago.gg:38281", true) == V{"ws://archipelago.gg:38281"}, "ws:// kept as typed");
  expect(connectUrls("archipelago.gg:38281", false) == V{"ws://archipelago.gg:38281"}, "no TLS here: ws:// only");
  expect(connectUrls("   ", true).empty(), "an empty address: nothing to try");
}

struct Recorder {
  std::vector<std::string> sent, prints;
  std::vector<std::pair<int, size_t>> batches; // (index, count)
  std::vector<port_ap::NetworkItem> items;
  int connected = 0, deaths = 0;
  std::set<int64_t> checked;

  port_ap::Client::Callbacks callbacks() {
    port_ap::Client::Callbacks cb;
    cb.sent = [this](const std::string& t) { sent.push_back(t); };
    cb.print = [this](const std::string& t) { prints.push_back(t); };
    cb.connected = [this](const port_json::Json&, const std::set<int64_t>& c) {
      connected++;
      checked = c;
    };
    cb.items = [this](int index, const std::vector<port_ap::NetworkItem>& got) {
      batches.push_back({index, got.size()});
      if (size_t(index) <= items.size()) { // (as ttyd_ap.cpp keeps them)
        items.resize(size_t(index));
        items.insert(items.end(), got.begin(), got.end());
      }
    };
    cb.deathLink = [this](const std::string&, const std::string&) { deaths++; };
    return cb;
  }
  // the commands sent, parsed back (every one of every packet)
  std::vector<port_json::Json> sentCmds(const char* cmd) const {
    std::vector<port_json::Json> out;
    for (const std::string& s : sent) {
      port_json::Json packet;
      std::string why;
      if (!port_json::parseJson(std::vector<uint8_t>(s.begin(), s.end()), packet, why)) continue;
      for (const port_json::Json& c : packet.items) {
        if (c.str("cmd") == cmd) out.push_back(c);
      }
    }
    return out;
  }
  int sentCount(const char* cmd) const { return int(sentCmds(cmd).size()); }
  port_json::Json sentOf(const char* cmd) const {
    const std::vector<port_json::Json> all = sentCmds(cmd);
    return all.empty() ? port_json::Json() : all.front();
  }
};

const char* kRoomInfo =
    R"([{"cmd":"RoomInfo","version":{"major":0,"minor":6,"build":4,"class":"Version"},"tags":["AP"],"password":false,
"permissions":{"release":2,"collect":2,"remaining":2},"hint_cost":10,"location_check_points":1,
"games":["Paper Mario: The Thousand-Year Door","Another Game"],"seed_name":"S1","time":1.5}])";

const char* kConnected =
    R"([{"cmd":"Connected","team":0,"slot":1,
"players":[{"team":0,"slot":1,"alias":"Mario","name":"Mario","class":"NetworkPlayer"},
           {"team":0,"slot":2,"alias":"Luigi","name":"Luigi","class":"NetworkPlayer"}],
"missing_locations":[78780004,78780001],"checked_locations":[78780002],
"slot_info":{"1":{"name":"Mario","game":"Paper Mario: The Thousand-Year Door","type":1,"group_members":[]},
             "2":{"name":"Luigi","game":"Another Game","type":1,"group_members":[]}},
"slot_data":{"goal":1},"hint_points":3}])";

// the ids overlap on purpose: 77772208 is Vivian in this game, and something else in Luigi's
const char* kDataPackage =
    R"([{"cmd":"DataPackage","data":{"games":{
"Paper Mario: The Thousand-Year Door":{"item_name_to_id":{"Vivian":77772208,"Star Piece":77772177},
  "location_name_to_id":{"Rogueport Center: Old Letter":78780004},"checksum":"a"},
"Another Game":{"item_name_to_id":{"Luigi's Hammer":77772208},"location_name_to_id":{"Luigi's Shed":77772208},
  "checksum":"b"}}}}])";

std::string itemsPacket(int index, std::initializer_list<int64_t> ids, int player = 2) {
  std::string s = "[{\"cmd\":\"ReceivedItems\",\"index\":" + std::to_string(index) + ",\"items\":[";
  bool first = true;
  for (int64_t id : ids) {
    s += std::string(first ? "" : ",") + "{\"item\":" + std::to_string(id) + ",\"location\":5,\"player\":" +
         std::to_string(player) + ",\"flags\":1,\"class\":\"NetworkItem\"}";
    first = false;
  }
  return s + "]}]";
}

void testHandshake() {
  Recorder r;
  port_ap::Client c(r.callbacks());
  port_ap::Settings s;
  s.server = "127.0.0.1:9"; // (never reached: the packets are handed in)
  s.slot = "Mario";
  s.password = "pw";
  s.game = kGame;
  s.tags = {"AP"};
  s.uuid = "0123456789abcdef0123456789abcdef";
  c.start(s);
  c.stop();
  expect(c.inject(kRoomInfo), "RoomInfo handled");
  expect(r.sentCount("GetDataPackage") == 1, "RoomInfo: the data package asked for");
  const port_json::Json connect = r.sentOf("Connect");
  expect(connect.type == port_json::Json::Object, "RoomInfo: Connect sent");
  expect(connect.str("game") == kGame, "Connect: the apworld's game name", connect.str("game"));
  expect(connect.str("name") == "Mario", "Connect: the slot");
  expect(connect.str("password") == "pw", "Connect: the password");
  const port_json::Json* version = connect.get("version");
  expect(version != nullptr && version->str("class") == "Version" && version->get("major") != nullptr &&
             version->get("minor") != nullptr && version->get("build") != nullptr,
         "Connect: a Version");
  const port_json::Json* handling = connect.get("items_handling");
  expect(handling != nullptr && handling->n == 7, "Connect: every item sent to us (0b111)");
  const port_json::Json* tags = connect.get("tags");
  expect(tags != nullptr && tags->items.size() == 1 && tags->items[0].s == "AP", "Connect: tags");
  const port_json::Json* slotData = connect.get("slot_data");
  expect(slotData != nullptr && slotData->type == port_json::Json::Bool && slotData->b, "Connect: slot data asked for");
  expect(connect.str("uuid") == "0123456789abcdef0123456789abcdef", "Connect: the player's uuid");
  expect(c.seedName() == "S1" && c.hintCostPercent() == 10 && c.permission("release") == 2, "RoomInfo's room");

  expect(c.inject(kConnected), "Connected handled");
  expect(c.status() == port_ap::Status::Connected && r.connected == 1, "Connected: the status and the callback");
  expect(c.slot() == 1 && r.checked.count(78780002) == 1 && c.missingLocations().count(78780004) == 1,
         "Connected: slot, checked and missing locations");
  expect(c.inject(kDataPackage), "DataPackage handled");

  // items: names by the owner's game, never this game's table for another's id
  expect(c.itemName(77772208, 1) == "Vivian", "this game's 77772208 is Vivian", c.itemName(77772208, 1));
  expect(c.itemName(77772208, 2) == "Luigi's Hammer", "Luigi's 77772208 is his own item, not Vivian",
         c.itemName(77772208, 2));
  expect(c.itemName(5, 2) == "item 5", "an id nobody's table has: named by its number");
  expect(c.playerName(2) == "Luigi" && c.slotGame(2) == "Another Game", "players and their games");
  r.prints.clear();
  c.inject(R"J([{"cmd":"PrintJSON","type":"ItemSend","receiving":2,
"data":[{"type":"player_id","text":"1"},{"text":" sent "},{"type":"item_id","text":"77772208","player":2},
{"text":" to "},{"type":"player_id","text":"2"},{"text":" ("},{"type":"location_id","text":"78780004","player":1},
{"text":")"}]}])J");
  expect(!r.prints.empty() && r.prints.back() == "Mario sent Luigi's Hammer to Luigi (Rogueport Center: Old Letter)",
         "PrintJSON: each part named by its own player's game", r.prints.empty() ? "" : r.prints.back());

  // ReceivedItems: in order, again from 0, and a gap asked for again
  c.inject(itemsPacket(0, {77772177, 77772208}, 1));
  c.inject(itemsPacket(2, {77772208}));
  expect(r.items.size() == 3 && r.batches.size() == 2, "ReceivedItems: 0 then 2: three items");
  const int syncs = r.sentCount("Sync");
  c.inject(itemsPacket(5, {77772177}));
  expect(r.batches.size() == 2 && r.items.size() == 3, "ReceivedItems from 5 with 3 held: not taken");
  expect(r.sentCount("Sync") == syncs + 1, "ReceivedItems from 5 with 3 held: Sync sent");
  c.inject(itemsPacket(0, {77772177, 77772208, 77772208, 77772177, 77772177, 77772177}));
  expect(r.items.size() == 6, "the Sync's answer (from 0): every item, once");
  c.inject(itemsPacket(6, {77772177}));
  expect(r.items.size() == 7 && r.sentCount("Sync") == syncs + 1, "the next batch after it: taken");
  c.inject(itemsPacket(-1, {77772177}));
  expect(r.items.size() == 7, "a negative index: not taken");

  // DeathLink: another's comes in, ours bounced back doesn't
  c.inject(R"([{"cmd":"Bounced","tags":["DeathLink"],"data":{"time":1,"source":"Luigi","cause":"fell"}}])");
  c.inject(R"([{"cmd":"Bounced","tags":["DeathLink"],"data":{"time":1,"source":"Mario","cause":"fell"}}])");
  c.inject(R"([{"cmd":"Bounced","tags":["Other"],"data":{"source":"Luigi"}}])");
  expect(r.deaths == 1, "DeathLink: Luigi's only");

  // LocationChecks only while connected
  c.checkLocations({78780004});
  const port_json::Json checks = r.sentOf("LocationChecks");
  const port_json::Json* locs = checks.get("locations");
  expect(locs != nullptr && locs->items.size() == 1 && locs->items[0].n == 78780004, "LocationChecks sent while connected");

  // the odd and the malformed: no crash, nothing taken
  expect(!c.inject("not json"), "not JSON: refused");
  expect(!c.inject("{\"cmd\":\"RoomInfo\"}"), "not an array: refused");
  expect(c.inject("[{\"cmd\":\"ReceivedItems\"}]"), "ReceivedItems with nothing in it: handled");
  expect(c.inject("[{\"cmd\":\"Connected\"}]"), "Connected with nothing in it: handled");
  expect(c.inject("[{\"cmd\":\"PrintJSON\",\"data\":[{\"type\":\"item_id\",\"text\":\"x\"}]}]"), "PrintJSON odd parts");
  expect(c.inject("[{\"cmd\":\"SomethingNew\",\"x\":1}, 5, \"text\"]"), "unknown commands passed over");
}

void testRefused() {
  Recorder r;
  port_ap::Client c(r.callbacks());
  c.inject(R"([{"cmd":"ConnectionRefused","errors":["InvalidSlot","InvalidPassword"]}])");
  expect(c.refused() && c.status() == port_ap::Status::Failed, "ConnectionRefused: failed, and not tried again");
  expect(has(c.message(), "InvalidSlot, InvalidPassword"), "ConnectionRefused: the server's reasons shown", c.message());
}

// --- against the stand-in server ---

bool waitFor(port_ap::Client& c, port_ap::Status want, int ms) {
  for (int t = 0; t < ms; t += 50) {
    c.poll();
    if (c.status() == want) return true;
    if (c.status() == port_ap::Status::Failed && want != port_ap::Status::Failed) return false;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  return c.status() == want;
}

port_ap::Settings live(const std::string& server, const char* slot) {
  port_ap::Settings s;
  s.server = server;
  s.slot = slot;
  s.game = kGame;
  s.tags = {"AP"};
  return s;
}

void testLive(int port) {
  const std::string at = "127.0.0.1:" + std::to_string(port);
  const char* socket = std::getenv("TTYD_AP_SOCKET");
  std::printf("live: %s, socket %s\n", at.c_str(), socket != nullptr ? socket : "(the platform's)");
  {
    Recorder r;
    port_ap::Client c(r.callbacks());
    c.start(live("ws://" + at, "Mario"));
    expect(waitFor(c, port_ap::Status::Connected, 8000), "live ws://: connected", c.message());
    for (int t = 0; t < 40 && r.items.empty(); t++) {
      c.poll();
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    expect(!r.items.empty(), "live ws://: the slot's items received");
    // a quiet room for longer than the handshake's 10 s timeout: still there
    const auto quietEnd = std::chrono::steady_clock::now() + std::chrono::seconds(13);
    while (std::chrono::steady_clock::now() < quietEnd) {
      c.poll();
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    expect(c.status() == port_ap::Status::Connected, "live: a room quiet for 13 s stays connected", c.message());
    c.say("!getitem 77772177");
    const size_t before = r.items.size();
    for (int t = 0; t < 60 && r.items.size() == before; t++) {
      c.poll();
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    expect(r.items.size() == before + 1, "live: an item sent after the quiet comes through");
    c.stop();
  }
  {
    // as a player types it: no ws://, a space after it
    Recorder r;
    port_ap::Client c(r.callbacks());
    const auto start = std::chrono::steady_clock::now();
    c.start(live(at + " ", "Mario"));
    const bool ok = waitFor(c, port_ap::Status::Connected, 30000);
    const double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    expect(ok, "live, typed without ws://: connected", c.message());
    expect(secs < 5, "live, typed without ws://: at once (ws:// first on this computer)", std::to_string(secs) + " s");
    c.stop();
  }
  {
    // forced the long way (wss:// first, which this plain server never answers): a bounded wait, then ws://
    Recorder r;
    port_ap::Client c(r.callbacks());
    c.start(live("wss://" + at, "Mario"));
    const bool failed = waitFor(c, port_ap::Status::Failed, 30000);
    expect(failed, "live wss:// to a plain server: fails within 30 s, never \"connecting\" for good", c.message());
    c.stop();
  }
  {
    Recorder r;
    port_ap::Client c(r.callbacks());
    c.start(live("ws://" + at, "Wario"));
    waitFor(c, port_ap::Status::Failed, 8000);
    expect(c.refused() && has(c.message(), "InvalidSlot"), "live: a slot not in the room is refused, said why",
           c.message());
    c.stop();
  }
  {
    Recorder r;
    port_ap::Client c(r.callbacks());
    c.start(live("ws://127.0.0.1:" + std::to_string(port + 1), "Mario"));
    const bool failed = waitFor(c, port_ap::Status::Failed, 30000);
    expect(failed && has(c.message(), "can't connect"), "live: nobody listening: failed, said why", c.message());
    c.stop();
  }
}

} // namespace

int main(int argc, char** argv) {
  if (argc >= 3 && std::strcmp(argv[1], "live") == 0) {
    testLive(std::atoi(argv[2]));
  } else {
    testUrls();
    testHandshake();
    testRefused();
  }
  std::printf("%s: %d failed\n", sFailed ? "FAIL" : "PASS", sFailed);
  return sFailed ? 1 : 0;
}
