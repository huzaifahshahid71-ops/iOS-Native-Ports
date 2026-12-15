// Crowd Control's chat sources (crowd_chat.h): Twitch, Kick, Rumble, Pomf.tv, Social Stream Ninja
// and YouTube, and the recordings the tests feed them ($TTYD_CROWD_FAKE).
#ifndef NOMINMAX
#define NOMINMAX // (windows.h, through Winsock: no min/max macros over std::min and std::max)
#endif
#include "port/online_sock.h" // (first: Winsock before anything that brings windows.h; the stand-in's GET)
#include "crowd_chat.h"
#include "port/http.h"
#include "port/json.h"
#include "port/tr.h"
#include "../../archipelago/websocket.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <mutex>
#include <random>
#include <set>
#include <thread>

namespace port_crowd {
namespace {

// --- Waiting, interruptibly ---------------------------------------------------------------

// ms, or until stop (false: stopped)
bool waitFor(const std::atomic<bool>& stop, int ms) {
  for (int waited = 0; waited < ms && !stop; waited += 50) {
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  return !stop;
}

// --- The tests' recordings ($TTYD_CROWD_FAKE) -------------------------------------------------
// A text file, a line each (blank lines and lines starting with '#' skipped):
//   ws [@battle] [@wait=MS] PAYLOAD          a message the chat's WebSocket server sends, in order
//   http [@battle] [@wait=MS] STATUS BODY    the answer to the next HTTPS fetch, in order (the last
//                                            one again for every fetch after it: a poll's quiet answer)
// @battle: held until a battle with an audience is on (the chat is only heard in battles);
// @wait=MS: held MS milliseconds first. In a ws payload, \r\n stands for a line break (IRC's).
// Once its messages are all sent, the WebSocket stays open and quiet until the chat stops.

struct FakeLine {
  bool battle = false;
  int waitMs = 0;
  std::string payload;
};

struct Recording {
  std::mutex lock;
  std::vector<FakeLine> ws, http;
  size_t wsAt = 0, httpAt = 0;
};

// platform's recording's file: $TTYD_CROWD_FAKE_<PLATFORM>, else $TTYD_CROWD_FAKE (nullptr: none)
const char* fakePath(int platform) {
  std::string name = "TTYD_CROWD_FAKE_";
  for (const char* c = platformId(platform); *c; c++) {
    name += char(std::toupper(static_cast<unsigned char>(*c)));
  }
  const char* own = std::getenv(name.c_str());
  return own != nullptr ? own : std::getenv("TTYD_CROWD_FAKE");
}

Recording* readRecording(const char* path);

// platform's recording, read once (nullptr: none, or not readable)
Recording* recording(int platform) {
  static std::mutex sLock;
  static Recording* sRead[kPlatforms];
  static bool sTried[kPlatforms];
  std::lock_guard lock(sLock);
  if (!sTried[platform]) {
    sTried[platform] = true;
    sRead[platform] = readRecording(fakePath(platform));
  }
  return sRead[platform];
}

Recording* readRecording(const char* path) {
  {
    if (path == nullptr || *path == '\0') {
      return nullptr;
    }
    size_t size = 0;
    void* data = SDL_LoadFile(path, &size);
    if (data == nullptr) {
      std::printf("[crowd] fake: can't read the recording %s\n", path);
      return nullptr;
    }
    const std::string text(static_cast<char*>(data), size);
    SDL_free(data);
    auto* rec = new Recording; // (left at exit: the chat's thread may still read it)
    size_t at = 0;
    while (at < text.size()) {
      size_t end = text.find('\n', at);
      if (end == std::string::npos) {
        end = text.size();
      }
      std::string line = text.substr(at, end - at);
      at = end + 1;
      while (!line.empty() && (line.back() == '\r' || line.back() == ' ')) {
        line.pop_back();
      }
      if (line.empty() || line[0] == '#') {
        continue;
      }
      const size_t sp = line.find(' ');
      const std::string kind = line.substr(0, sp);
      if ((kind != "ws" && kind != "http") || sp == std::string::npos) {
        std::printf("[crowd] fake: a line that isn't ws or http: %s\n", line.c_str());
        continue;
      }
      FakeLine f;
      size_t p = sp + 1;
      while (p < line.size() && line[p] == '@') {
        size_t q = line.find(' ', p);
        if (q == std::string::npos) {
          q = line.size();
        }
        const std::string word = line.substr(p, q - p);
        if (word == "@battle") {
          f.battle = true;
        } else if (word.rfind("@wait=", 0) == 0) {
          f.waitMs = std::atoi(word.c_str() + 6);
        }
        p = (std::min)(line.size(), q + 1);
      }
      f.payload = line.substr(p);
      if (kind == "ws") {
        for (size_t c; (c = f.payload.find("\\r\\n")) != std::string::npos;) {
          f.payload.replace(c, 4, "\r\n");
        }
        rec->ws.push_back(std::move(f));
      } else {
        rec->http.push_back(std::move(f));
      }
    }
    std::printf("[crowd] fake: %zu WebSocket messages and %zu HTTPS answers recorded\n", rec->ws.size(),
                rec->http.size());
    return rec;
  }
}

// a line's holds (false: stopped meanwhile)
bool hold(const FakeLine& f, const std::atomic<bool>& stop) {
  if (f.battle) {
    while (!chatInBattle()) {
      if (!waitFor(stop, 100)) {
        return false;
      }
    }
  }
  return waitFor(stop, f.waitMs);
}

class FakeWebSocket : public port_ap::WebSocket {
public:
  explicit FakeWebSocket(int platform) : mPlatform(platform) {}
  bool connect(const std::string& url, std::string& error) override {
    if (recording(mPlatform) == nullptr) {
      error = "no recording";
      return false;
    }
    // the server only: a path can hold a secret (Social Stream Ninja's session)
    const size_t host = url.find("://");
    const size_t path = host == std::string::npos ? std::string::npos : url.find('/', host + 3);
    std::printf("[crowd] fake: connected to %s\n", url.substr(0, path).c_str());
    return true;
  }
  bool send(const std::string& text) override {
    std::printf("[crowd] fake sent: %s\n", text.c_str());
    return true;
  }
  bool receive(std::string& text) override {
    Recording* rec = recording(mPlatform);
    FakeLine line;
    {
      std::lock_guard lock(rec->lock);
      if (rec->wsAt < rec->ws.size()) {
        line = rec->ws[rec->wsAt++];
      } else {
        line.waitMs = -1; // the end: quiet until stopped
      }
    }
    if (line.waitMs < 0) {
      while (waitFor(mStop, 1000)) {
      }
      return false;
    }
    if (!hold(line, mStop)) {
      return false;
    }
    text = line.payload;
    return true;
  }
  void interrupt() override { mStop = true; }
  void close() override { mStop = true; }

private:
  int mPlatform;
  std::atomic<bool> mStop{false};
};

// --- The tests' stand-in chat server ($TTYD_CROWD_SERVER) ------------------------------------------
// $TTYD_CROWD_SERVER=ws://127.0.0.1:PORT: every platform's chat WebSocket goes to a local stand-in server
// (tools/port/chat_standin_server.py) through the real socket code, at <server>/<platform><the real address's
// path> (Twitch's, Kick's Pusher, Pomf.tv's, Social Stream Ninja's). It comes before a recording's WebSocket.
// The HTTPS fetches (Kick's channel lookup, Rumble's Live Stream API) come from a recording when there is one,
// else from the stand-in too, as plain HTTP GETs of <server's host:port>/<platform><the real address's path>.

const char* standInServer() {
  const char* server = std::getenv("TTYD_CROWD_SERVER");
  return server != nullptr && *server != '\0' ? server : nullptr;
}

// url, or with a stand-in server its address there
std::string socketUrl(int platform, const std::string& url) {
  const char* server = standInServer();
  if (server == nullptr) {
    return url;
  }
  const size_t host = url.find("://");
  const size_t path = host == std::string::npos ? std::string::npos : url.find('/', host + 3);
  std::printf("[crowd] stand-in server: %s/%s\n", server, platformId(platform)); // (never the path: a secret)
  return std::string(server) + "/" + platformId(platform) + (path == std::string::npos ? "/" : url.substr(path));
}

std::unique_ptr<port_ap::WebSocket> openSocket(int platform) {
  if (fakePath(platform) != nullptr && standInServer() == nullptr) {
    return std::make_unique<FakeWebSocket>(platform);
  }
  return port_ap::WebSocket::create();
}

bool secureSockets(int platform) {
  return standInServer() == nullptr && (fakePath(platform) != nullptr || port_ap::WebSocket::secureSupported());
}

// A plain HTTP/1.0 GET of the stand-in server's <platform><url's path> (tests only: the real sites are HTTPS,
// port_http). The answer's body into out; false and why ("the server answered 429") otherwise. Every wait is
// a short one, so a stop is seen within a second.
// post: a POST of that JSON instead (Kick's chat descriptor)
bool standInGet(int platform, const std::string& url, std::vector<uint8_t>& out, std::string& why,
                const std::atomic<bool>& stop, const std::string* post = nullptr) {
  const std::string server = standInServer();
  const size_t hostAt = server.find("://") == std::string::npos ? 0 : server.find("://") + 3;
  const size_t colon = server.find(':', hostAt);
  if (colon == std::string::npos) {
    why = "no port in $TTYD_CROWD_SERVER";
    return false;
  }
  const std::string host = server.substr(hostAt, colon - hostAt);
  const int port = std::atoi(server.c_str() + colon + 1);
  const size_t at = url.find("://");
  const size_t pathAt = at == std::string::npos ? std::string::npos : url.find('/', at + 3);
  const std::string path =
      std::string("/") + platformId(platform) + (pathAt == std::string::npos ? "/" : url.substr(pathAt));
  if (!onlineNetStart()) {
    why = "no network";
    return false;
  }
  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(static_cast<unsigned short>(port));
  if (inet_pton(AF_INET, host.c_str(), &addr.sin_addr) != 1) {
    why = "the stand-in server isn't an IPv4 address";
    return false;
  }
  Socket s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (s == BAD_SOCKET) {
    why = "no socket";
    return false;
  }
  bool ok = ::connect(s, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == 0;
  const std::string ask =
      post != nullptr ? "POST " + path + " HTTP/1.0\r\nHost: " + host +
                            "\r\nAccept: application/json\r\nContent-Type: application/json\r\nContent-Length: " +
                            std::to_string(post->size()) + "\r\n\r\n" + *post
                      : "GET " + path + " HTTP/1.0\r\nHost: " + host + "\r\nAccept: application/json\r\n\r\n";
  ok = ok && ::send(s, ask.data(), int(ask.size()), SEND_FLAGS) == int(ask.size());
  std::string answer;
  for (int quiet = 0; ok && !stop && quiet < 10;) { // (10 s with nothing: given up)
    if (!onlineReadable(s, 1000)) {
      quiet++;
      continue;
    }
    char buf[4096];
    const int n = int(::recv(s, buf, sizeof(buf), 0));
    if (n <= 0) {
      break; // (HTTP/1.0: the server closes once the body is sent)
    }
    answer.append(buf, size_t(n));
    if (answer.size() > (1u << 20)) {
      ok = false;
    }
  }
  closeSocket(s);
  if (stop) {
    why = "cancelled";
    return false;
  }
  const size_t body = answer.find("\r\n\r\n");
  if (!ok || answer.rfind("HTTP/", 0) != 0 || body == std::string::npos) {
    why = "the stand-in server didn't answer";
    return false;
  }
  const size_t sp = answer.find(' ');
  const int status = std::atoi(answer.c_str() + sp + 1);
  if (status != 200) {
    why = "the server answered " + std::to_string(status);
    return false;
  }
  out.assign(answer.begin() + std::ptrdiff_t(body + 4), answer.end());
  return true;
}

// An HTTPS GET (a recording's next answer with $TTYD_CROWD_FAKE). why: in English, for the log
// and to tell answers apart ("429", "404"); never holds the address (Rumble's has a key in it)
bool fetchUrl(int platform, const std::string& url, std::vector<uint8_t>& out, std::string& why,
              port_http::Progress& progress, const std::atomic<bool>& stop) {
  out.clear();
  if (fakePath(platform) != nullptr) {
    Recording* rec = recording(platform);
    if (rec == nullptr || rec->http.empty()) {
      why = "no answer";
      return false;
    }
    FakeLine line;
    {
      std::lock_guard lock(rec->lock);
      line = rec->http[(std::min)(rec->httpAt, rec->http.size() - 1)];
      rec->httpAt++;
    }
    if (!hold(line, stop)) {
      why = "cancelled";
      return false;
    }
    const int status = std::atoi(line.payload.c_str());
    const size_t sp = line.payload.find(' ');
    if (status != 200) {
      why = "the server answered " + std::to_string(status);
      return false;
    }
    if (sp != std::string::npos) {
      out.assign(line.payload.data() + sp + 1, line.payload.data() + line.payload.size());
    }
    return true;
  }
  if (standInServer() != nullptr) {
    return standInGet(platform, url, out, why, stop);
  }
  return port_http::get(
      url,
      [&](const uint8_t* data, size_t size) {
        out.insert(out.end(), data, data + size);
        return true;
      },
      1u << 20, &progress, why, "application/json");
}

// --- A chat over a WebSocket (Twitch, Kick) ----------------------------------------------------

class SocketChat : public ChatSource {
public:
  explicit SocketChat(int platform) : mPlatform(platform) {}
  void interrupt() override {
    mStop = true;
    std::lock_guard lock(mLock);
    if (mSocket) {
      mSocket->interrupt(); // (not close(): see crowd_control.cpp's requestStop)
    }
  }
  void disconnect() override {
    std::unique_ptr<port_ap::WebSocket> socket;
    {
      std::lock_guard lock(mLock);
      socket = std::move(mSocket);
    }
    socket.reset(); // (closes itself; nobody else uses it now)
  }

protected:
  // A new socket to url (the last one closed first)
  bool open(const std::string& url, std::string& error) {
    disconnect();
    auto socket = openSocket(mPlatform);
    port_ap::WebSocket* raw = socket.get();
    {
      std::lock_guard lock(mLock);
      if (mStop) {
        return false;
      }
      mSocket = std::move(socket);
    }
    return raw->connect(socketUrl(mPlatform, url), error);
  }
  port_ap::WebSocket* socket() {
    std::lock_guard lock(mLock);
    return mSocket.get();
  }

  const int mPlatform;
  std::atomic<bool> mStop{false};

private:
  std::mutex mLock;
  std::unique_ptr<port_ap::WebSocket> mSocket;
};

// --- Twitch ------------------------------------------------------------------------------------

class TwitchChat : public SocketChat {
public:
  explicit TwitchChat(std::string channel) : SocketChat(kTwitch), mChannel(std::move(channel)) {}

  bool connect(std::string& error) override {
    const std::string url = secureSockets(mPlatform) ? "wss://irc-ws.chat.twitch.tv:443" : "ws://irc-ws.chat.twitch.tv:80";
    say(portTrf("Connecting to #%s...", mChannel.c_str()));
    if (!open(url, error)) {
      return false;
    }
    // a guest: Twitch lets anyone read a channel's chat as justinfan<number>
    port_ap::WebSocket* s = socket();
    s->send("PASS SCHMOOPIIE");
    s->send("NICK justinfan" + std::to_string(10000 + mRng() % 89999));
    s->send("JOIN #" + mChannel);
    return true;
  }

  bool read(std::vector<ChatMessage>& out, std::string& error) override {
    port_ap::WebSocket* s = socket();
    std::string message;
    if (mStop || s == nullptr || !s->receive(message)) {
      error = mStop ? "" : "the connection closed";
      return false;
    }
    // one WebSocket message: IRC lines
    size_t at = 0;
    while (at < message.size()) {
      size_t end = message.find("\r\n", at);
      if (end == std::string::npos) {
        end = message.size();
      }
      const std::string line = message.substr(at, end - at);
      at = end + 2;
      if (line.rfind("PING", 0) == 0) {
        s->send("PONG" + line.substr(4));
      } else if (line.find(" 366 ") != std::string::npos) { // end of the names list: joined
        say(portTrf("Reading the chat of #%s.", mChannel.c_str()));
      } else if (line.size() > 1 && line[0] == ':') {
        // ":viewer!viewer@viewer.tmi.twitch.tv PRIVMSG #channel :text"
        const size_t bang = line.find('!');
        const size_t privmsg = line.find(" PRIVMSG ");
        if (bang != std::string::npos && privmsg != std::string::npos) {
          const size_t text = line.find(" :", privmsg);
          if (text != std::string::npos) {
            out.push_back({line.substr(1, bang - 1), line.substr(text + 2)});
          }
        }
      }
    }
    return true;
  }

private:
  std::string mChannel;
  std::mt19937 mRng{std::random_device{}()};
};

// --- Kick ------------------------------------------------------------------------------------
// Kick's web chat: the channel's public page (kick.com/api/v2/channels/<name>, JSON) names its
// chatroom's number; the chatroom's messages come on Pusher's public channel
// "chatrooms.<number>.v2" as "App\Events\ChatMessageEvent", whose data is JSON in a string:
// {"content": "...", "sender": {"username": "..."}}. Emotes are tokens in the content
// ("[emote:37226:KEKW]"); a command is still the "!word" the message starts with.
//
// Pusher's app (key and cluster) is Kick's web player's, and Kick changes it: in 2026-10 it retired
// the key every reader had built in (Pusher then answers every connection with error 4001, "App key
// ... not in this cluster", and no chat came). Kick's own player asks for the app each time (a POST
// of the client's capabilities to web.kick.com/api/v1/realtime/connection, answered with
// {"mode": "websocket", "connections": [{"provider": "pusher", "credentials": {"app_key", "cluster"}}]},
// sometimes inside "data"); Paper Cut does too, offering Pusher only (Kick's other provider,
// Centrifugo, isn't spoken here), and falls back to the app last known to work, then the built-in one.
// The app that worked and each channel's chatroom are kept for the reconnects (each a new KickChat).

struct PusherApp {
  std::string key, cluster;
  bool operator==(const PusherApp& o) const { return key == o.key && cluster == o.cluster; }
};

const PusherApp kKickBuiltIn = {"34bf7a0ff419a2a775b9", "us2"}; // (Kick's since 2026-10)
constexpr const char* kKickDescriptor = "https://web.kick.com/api/v1/realtime/connection";

// kept across reconnects (under sKickLock)
std::mutex sKickLock;
PusherApp sKickWorked;                // the app that last took a connection
std::string sKickChannel, sKickRoom;  // the last channel looked up and its chatroom

bool allDigits(const std::string& s) {
  return !s.empty() && std::all_of(s.begin(), s.end(), [](char c) { return c >= '0' && c <= '9'; });
}

bool parse(const std::string& text, port_json::Json& out) {
  std::string error;
  return port_json::parseJson(std::vector<uint8_t>(text.begin(), text.end()), out, error);
}

std::string numberText(const port_json::Json* v) {
  if (v != nullptr && v->type == port_json::Json::Number && v->n >= 1 && v->n < 1e15) {
    return std::to_string((long long)v->n);
  }
  if (v != nullptr && v->type == port_json::Json::String && allDigits(v->s)) {
    return v->s;
  }
  return "";
}

// s is made only of the given characters, 1 to max of them
bool plainWord(const std::string& s, size_t max, bool upper) {
  return !s.empty() && s.size() <= max && std::all_of(s.begin(), s.end(), [upper](char c) {
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || (upper && c >= 'A' && c <= 'Z');
  });
}

// The Pusher app in Kick's realtime descriptor (empty key: none)
PusherApp pusherAppIn(const port_json::Json& answer) {
  const port_json::Json* d = &answer;
  if (d->get("connections") == nullptr && d->get("data") != nullptr && d->get("data")->type == port_json::Json::Object) {
    d = d->get("data");
  }
  const port_json::Json* list = d->get("connections");
  if (list == nullptr || list->type != port_json::Json::Array) {
    return {};
  }
  for (const port_json::Json& c : list->items) {
    const port_json::Json* creds = c.get("credentials");
    if (c.str("provider") != "pusher" || creds == nullptr) {
      continue;
    }
    PusherApp app{creds->str("app_key"), creds->str("cluster")};
    if (plainWord(app.key, 64, true) && plainWord(app.cluster, 20, false)) {
      return app;
    }
  }
  return {};
}

class KickChat : public SocketChat {
public:
  explicit KickChat(std::string channel) : SocketChat(kKick), mChannel(std::move(channel)) {
    if (allDigits(mChannel)) {
      mChatroom = mChannel; // the chatroom's own number, typed: no lookup
    } else {
      std::lock_guard lock(sKickLock);
      if (sKickChannel == mChannel) {
        mChatroom = sKickRoom; // (a reconnect: no lookup)
      }
    }
  }

  bool connect(std::string& error) override {
    say(portTrf("Connecting to Kick's chat of %s...", mChannel.c_str()));
    if (mChatroom.empty() && !lookUp(error)) {
      return false;
    }
    PusherApp worked;
    {
      std::lock_guard lock(sKickLock);
      worked = sKickWorked;
    }
    // the app that last worked; else (or once it's turned away) the one Kick names now; then the built-in one
    std::vector<PusherApp> tried;
    for (int step = 0; step < 3 && !mStop; step++) {
      PusherApp app = step == 0 ? worked : step == 1 ? askKick() : kKickBuiltIn;
      if (app.key.empty() || std::find(tried.begin(), tried.end(), app) != tried.end()) {
        continue;
      }
      tried.push_back(app);
      const std::string url = std::string(secureSockets(mPlatform) ? "wss://ws-" : "ws://ws-") + app.cluster +
                              ".pusher.com" + (secureSockets(mPlatform) ? "" : ":80") + "/app/" + app.key +
                              "?protocol=7&client=js&version=8.4.0&flash=false";
      std::string why;
      if (!open(url, why)) {
        std::printf("[crowd] kick: Pusher didn't connect (%s)\n", why.c_str());
        error = mStop ? "" : portTrf("Kick's chat server didn't answer (%s)", why.c_str());
        return false; // (the network, not the key: the next try is the reconnect's)
      }
      std::string first;
      port_json::Json msg;
      if (!socket()->receive(first) || !parse(first, msg)) {
        std::printf("[crowd] kick: Pusher's first message didn't come\n");
        continue;
      }
      const std::string event = msg.str("event");
      if (event == "pusher:connection_established") {
        {
          std::lock_guard lock(sKickLock);
          sKickWorked = app;
        }
        std::printf("[crowd] kick: Pusher took app %s (%s)\n", app.key.c_str(), app.cluster.c_str());
        socket()->send("{\"event\":\"pusher:subscribe\",\"data\":{\"auth\":\"\",\"channel\":\"chatrooms." + mChatroom +
                       ".v2\"}}");
        return true;
      }
      std::printf("[crowd] kick: Pusher turned app %s (%s) away: %s\n", app.key.c_str(), app.cluster.c_str(),
                  first.substr(0, 200).c_str());
    }
    error = mStop ? "" : portTr("Kick's chat server turned the connection away (Kick may have changed its chat)");
    return false;
  }

  bool read(std::vector<ChatMessage>& out, std::string& error) override {
    port_ap::WebSocket* s = socket();
    std::string text;
    if (mStop || s == nullptr || !s->receive(text)) {
      error = mStop ? "" : "the connection closed";
      return false;
    }
    port_json::Json msg;
    if (!parse(text, msg)) {
      return true; // (not JSON: not Pusher's; passed over)
    }
    const std::string event = msg.str("event");
    if (event == "pusher:ping") {
      s->send("{\"event\":\"pusher:pong\",\"data\":{}}");
    } else if (event == "pusher_internal:subscription_succeeded") {
      say(portTrf("Reading the Kick chat of %s.", mChannel.c_str()));
    } else if (event == "pusher:error") {
      std::printf("[crowd] kick: Pusher error %s\n", text.substr(0, 200).c_str());
      error = portTr("Kick's chat server closed the chat");
      return false;
    } else if (event == "App\\Events\\ChatMessageEvent") {
      // data: the message as JSON in a string (an object too, to be safe)
      port_json::Json data;
      const port_json::Json* d = msg.get("data");
      if (d != nullptr && d->type == port_json::Json::String) {
        if (!parse(d->s, data)) {
          return true;
        }
        d = &data;
      }
      if (d == nullptr || d->type != port_json::Json::Object) {
        return true;
      }
      const port_json::Json* sender = d->get("sender");
      std::string user = sender != nullptr ? sender->str("username") : std::string();
      if (user.empty() && sender != nullptr) {
        user = sender->str("slug");
      }
      const std::string content = d->str("content");
      if (!user.empty() && !content.empty()) {
        out.push_back({user, content});
      }
    }
    return true;
  }

  void interrupt() override {
    mProgress.cancel = true;
    SocketChat::interrupt();
  }

private:
  // The Pusher app Kick's realtime descriptor names now (empty: none, or not asked: a recording plays the old
  // flow). Never fails the connection: the built-in app comes next
  PusherApp askKick() {
    if (fakePath(kKick) != nullptr && standInServer() == nullptr) {
      return {};
    }
    // a client of Kick's web player's kind; its ID a fresh random one (Kick's own player makes one per visit)
    char id[40];
    std::mt19937 rng{std::random_device{}()};
    std::snprintf(id, sizeof(id), "%08x-%04x-4%03x-%04x-%08x%04x", unsigned(rng()), unsigned(rng() & 0xFFFF),
                  unsigned(rng() & 0xFFF), unsigned((rng() & 0x3FFF) | 0x8000), unsigned(rng()),
                  unsigned(rng() & 0xFFFF));
    const std::string body = std::string("{\"client\":{\"id\":\"") + id +
                             "\",\"type\":\"web\"},\"capabilities\":{\"accepted_providers\":[{\"provider\":\"pusher\"}]}}";
    std::vector<uint8_t> answer;
    std::string why;
    int status = 0;
    bool ok;
    if (standInServer() != nullptr) {
      ok = standInGet(kKick, kKickDescriptor, answer, why, mStop, &body);
      status = ok ? 200 : 0;
    } else {
      ok = port_http::post(kKickDescriptor, body, "application/json", answer, status, 1u << 16, why);
    }
    if (!ok || status != 200) {
      std::printf("[crowd] kick: the chat descriptor didn't come (%s)\n",
                  ok ? ("the server answered " + std::to_string(status)).c_str() : why.c_str());
      return {};
    }
    port_json::Json page;
    std::string perr;
    PusherApp app;
    if (port_json::parseJson(answer, page, perr)) {
      app = pusherAppIn(page);
    }
    std::printf("[crowd] kick: the chat descriptor names %s\n",
                app.key.empty() ? "no Pusher app" : (app.key + " (" + app.cluster + ")").c_str());
    return app;
  }

  // The chatroom's number from Kick's public channel page (v2, then v1)
  bool lookUp(std::string& error) {
    std::string why;
    for (const char* api : {"https://kick.com/api/v2/channels/", "https://kick.com/api/v1/channels/"}) {
      std::vector<uint8_t> body;
      if (!fetchUrl(kKick, api + mChannel, body, why, mProgress, mStop)) {
        std::printf("[crowd] kick: the channel lookup failed (%s)\n", why.c_str());
        if (why.find("404") != std::string::npos || why.find("not found") != std::string::npos) {
          error = portTr("no channel by that name on Kick");
          return false;
        }
        continue;
      }
      port_json::Json page;
      std::string perr;
      if (!port_json::parseJson(body, page, perr)) {
        // Cloudflare's check for a browser answers with a web page, not JSON
        std::printf("[crowd] kick: the channel lookup's answer isn't JSON (%s)\n", perr.c_str());
        continue;
      }
      const port_json::Json* room = page.get("chatroom");
      const std::string id = room != nullptr ? numberText(room->get("id")) : std::string();
      if (!id.empty()) {
        mChatroom = id;
        {
          std::lock_guard lock(sKickLock);
          sKickChannel = mChannel;
          sKickRoom = id;
        }
        std::printf("[crowd] kick: %s's chatroom is %s\n", mChannel.c_str(), id.c_str());
        return true;
      }
      std::printf("[crowd] kick: the channel lookup's answer names no chatroom\n");
    }
    error = mStop ? "" : portTr("Kick's site turned the channel lookup away; type the channel's chatroom number instead");
    return false;
  }

  std::string mChannel;
  std::string mChatroom; // its number, once known
  port_http::Progress mProgress;
};

// --- Rumble ----------------------------------------------------------------------------------
// The streamer's Live Stream API address (rumble.com/account/livestream-api; its key is in it):
// JSON with "livestreams": [{"is_live", "chat": {"recent_messages": [{"username", "text",
// "created_on"}]}}], the last 50 or so messages. Read every 10 seconds (Rumble documents no rate
// for it; ten seconds is what the common client libraries use), slower when it asks (429).
// The address never reaches the log or the screen.

constexpr int kRumbleSeconds = 10;

} // namespace

bool rumbleAddress(const std::string& url) {
  return url.rfind("https://rumble.com/", 0) == 0 && url.find("livestream-api") != std::string::npos &&
         port_http::validUrl(url);
}

namespace {

class RumbleChat : public ChatSource {
public:
  explicit RumbleChat(std::string url) : mUrl(std::move(url)) {}

  bool connect(std::string& error) override {
    if (!rumbleAddress(mUrl)) {
      error = portTr("that isn't a Rumble Live Stream API address");
      return false;
    }
    say(portTr("Connecting to your Rumble live stream..."));
    mFirst = true;
    mLive = -1;
    std::vector<ChatMessage> none;
    return poll(none, error); // (the messages already there: not new)
  }

  bool read(std::vector<ChatMessage>& out, std::string& error) override {
    const int ms = fakePath(kRumble) != nullptr || standInServer() != nullptr ? 1000 : mSeconds * 1000;
    if (!waitFor(mStop, ms)) {
      error = "";
      return false;
    }
    return poll(out, error);
  }

  void interrupt() override {
    mStop = true;
    mProgress.cancel = true;
  }
  void disconnect() override {}

private:
  bool poll(std::vector<ChatMessage>& out, std::string& error) {
    std::vector<uint8_t> body;
    std::string why;
    if (!fetchUrl(kRumble, mUrl, body, why, mProgress, mStop)) {
      if (mStop) {
        error = "";
        return false;
      }
      if (why.find("429") != std::string::npos) { // too often: half as often
        mSeconds = (std::min)(mSeconds * 2, 120);
        std::printf("[crowd] rumble: asked to slow down, every %d s now\n", mSeconds);
        say(portTrf("Rumble asks to slow down; reading every %d seconds.", mSeconds));
        return true;
      }
      std::printf("[crowd] rumble: the read failed (%s)\n", why.c_str());
      error = why.find("401") != std::string::npos || why.find("403") != std::string::npos ||
                      why.find("404") != std::string::npos
                  ? portTr("Rumble didn't take the address; copy it again from your account's Live Stream API page")
                  : why;
      return false;
    }
    port_json::Json root;
    std::string perr;
    const port_json::Json* streams = nullptr;
    if (port_json::parseJson(body, root, perr)) {
      streams = root.get("livestreams");
    }
    if (streams == nullptr || streams->type != port_json::Json::Array) {
      std::printf("[crowd] rumble: the answer isn't the Live Stream API's (%s)\n", perr.c_str());
      error = portTr("Rumble's answer wasn't readable");
      return false;
    }
    const port_json::Json* live = nullptr;
    for (const port_json::Json& s : streams->items) {
      const port_json::Json* on = s.get("is_live");
      if (on != nullptr && on->type == port_json::Json::Bool && on->b) {
        live = &s;
        break;
      }
    }
    // (-1, nothing said yet: the first answer says which, a stream not live too; it was never said when the
    // first answer was not live, and "Connecting" stayed up)
    if ((live != nullptr ? 1 : 0) != mLive) {
      mLive = live != nullptr ? 1 : 0;
      say(live != nullptr ? std::string(portTr("Reading your Rumble live stream's chat."))
                          : std::string(portTrf("No live stream on Rumble right now; looking again every %d seconds.",
                                                mSeconds)));
    }
    std::set<std::string> seen;
    const port_json::Json* chat = live != nullptr ? live->get("chat") : nullptr;
    const port_json::Json* recent = chat != nullptr ? chat->get("recent_messages") : nullptr;
    if (recent != nullptr && recent->type == port_json::Json::Array) {
      for (const port_json::Json& m : recent->items) {
        const std::string user = m.str("username"), text = m.str("text");
        if (user.empty() || text.empty()) {
          continue;
        }
        std::string key = m.str("created_on") + '\n' + user + '\n' + text;
        if (!mFirst && mSeen.count(key) == 0) {
          out.push_back({user, text});
        }
        seen.insert(std::move(key));
      }
    }
    // the last answer's messages: the next one's that aren't among them are new (the list is a
    // window on the chat: a message leaving it never comes back)
    mSeen = std::move(seen);
    mFirst = false;
    return true;
  }

  std::string mUrl;
  std::atomic<bool> mStop{false};
  port_http::Progress mProgress;
  std::set<std::string> mSeen;
  bool mFirst = true;
  int mLive = -1; // the last status said: 1 live, 0 not, -1 nothing yet
  int mSeconds = kRumbleSeconds;
};

// --- Text from a web chat ----------------------------------------------------------------------

// HTML's text: tags (an emote's <img>) left out, the common entities read
std::string htmlText(const std::string& html) {
  std::string out;
  for (size_t i = 0; i < html.size(); i++) {
    if (html[i] == '<') {
      const size_t end = html.find('>', i);
      if (end == std::string::npos) {
        break;
      }
      i = end;
      continue;
    }
    if (html[i] == '&') {
      static const struct {
        const char* name;
        char c;
      } kEntities[] = {{"&amp;", '&'}, {"&lt;", '<'}, {"&gt;", '>'}, {"&quot;", '"'}, {"&#39;", '\''},
                       {"&#039;", '\''}, {"&apos;", '\''}, {"&nbsp;", ' '}};
      bool read = false;
      for (const auto& e : kEntities) {
        const size_t n = std::strlen(e.name);
        if (html.compare(i, n, e.name) == 0) {
          out += e.c;
          i += n - 1;
          read = true;
          break;
        }
      }
      if (read) {
        continue;
      }
    }
    out += html[i];
  }
  return out;
}

// --- Pomf.tv ---------------------------------------------------------------------------------
// The site's chat: one WebSocket (wss://ws.pomf.tv/websocket/), joined as the site's own guests
// join it ({"action": "connect", "roomId": <channel>, "userId": "0", "apikey": "Guest"}: guests
// read, only accounts write). Messages: {"type": "message" or "message-emote", "from": {"name"},
// "message": HTML}. A ping now and then ({"action": "ping"}), as the site's page sends, keeps it
// open.

class PomfChat : public SocketChat {
public:
  explicit PomfChat(std::string channel) : SocketChat(kPomf), mChannel(std::move(channel)) {}
  ~PomfChat() override { stopPings(); }

  bool connect(std::string& error) override {
    say(portTrf("Connecting to Pomf.tv's chat of %s...", mChannel.c_str()));
    if (!open(secureSockets(mPlatform) ? "wss://ws.pomf.tv/websocket/" : "ws://ws.pomf.tv/websocket/", error)) {
      return false;
    }
    port_json::Json join = port_json::object({{"roomId", port_json::string(mChannel)},
                                              {"userId", port_json::string("0")},
                                              {"apikey", port_json::string("Guest")},
                                              {"action", port_json::string("connect")}});
    if (!socket()->send(port_json::dump(join))) {
      error = "the connection closed";
      return false;
    }
    say(portTrf("Reading the Pomf.tv chat of %s.", mChannel.c_str()));
    stopPings();
    mPinging = true;
    port_ap::WebSocket* s = socket();
    mPings = std::thread([this, s] {
      // (send may come from another thread than receive: websocket.h)
      while (waitFor(mPingStop, fakePath(mPlatform) != nullptr || standInServer() != nullptr ? 2000 : 30000)) {
        s->send("{\"action\":\"ping\"}");
      }
    });
    return true;
  }

  bool read(std::vector<ChatMessage>& out, std::string& error) override {
    port_ap::WebSocket* s = socket();
    std::string text;
    if (mStop || s == nullptr || !s->receive(text)) {
      error = mStop ? "" : "the connection closed";
      return false;
    }
    port_json::Json msg;
    if (!parse(text, msg)) {
      return true;
    }
    const std::string type = msg.str("type");
    const port_json::Json* from = msg.get("from");
    if ((type == "message" || type == "message-emote") && from != nullptr) {
      const std::string user = from->str("name");
      const std::string said = htmlText(msg.str("message"));
      if (!user.empty() && !said.empty()) {
        out.push_back({user, said});
      }
    }
    return true;
  }

  void disconnect() override {
    stopPings(); // (before the socket it sends on goes)
    SocketChat::disconnect();
  }

private:
  void stopPings() {
    if (mPinging) {
      mPingStop = true;
      if (mPings.joinable()) {
        mPings.join();
      }
      mPinging = false;
      mPingStop = false;
    }
  }

  std::string mChannel;
  std::thread mPings;
  std::atomic<bool> mPingStop{false};
  bool mPinging = false;
};

// --- Social Stream Ninja -----------------------------------------------------------------------
// Social Stream Ninja (socialstream.ninja) gathers a streamer's chats from many sites into one
// session; its documented API sends the session's chat to anyone who joins the session's channel 4
// (wss://io.socialstream.ninja/join/<session>/4), once the streamer turns on "Send chat messages
// to API server". Each message is JSON: {"chatname", "chatmessage" (HTML unless "textonly"),
// "type": the site}. Feednom sends its chat to a session itself (its dashboard's Social Stream
// Ninja setting). The session ID is a secret (anyone with it can post to the streamer's overlays):
// never logged or shown. The server sends nothing while the chat is quiet and closes a connection
// that hasn't sent anything for about two minutes: the socket's keep-alive (a pong every 30 s, WinHTTP's
// and ap_tls_socket.cpp's) keeps it open. Joining says nothing back, so the status line waits for
// the first message before it says the chat is being read.

// a message's fields, wrapped or not
const port_json::Json* ssnMessage(const port_json::Json& msg) {
  if (msg.get("chatname") != nullptr) {
    return &msg;
  }
  for (const char* wrap : {"overlayNinja", "contents", "content", "value"}) {
    const port_json::Json* w = msg.get(wrap);
    if (w != nullptr && w->type == port_json::Json::Object && w->get("chatname") != nullptr) {
      return w;
    }
  }
  return nullptr;
}

class SsnChat : public SocketChat {
public:
  explicit SsnChat(std::string session) : SocketChat(kSsn), mSession(std::move(session)) {}

  bool connect(std::string& error) override {
    if (mSession.empty()) {
      error = portTr("no Social Stream Ninja session ID");
      return false;
    }
    say(portTr("Connecting to your Social Stream Ninja session..."));
    if (!open(std::string(secureSockets(mPlatform) ? "wss" : "ws") + "://io.socialstream.ninja/join/" + mSession + "/4",
              error)) {
      return false;
    }
    say(portTr("Connected to Social Stream Ninja; waiting for chat (Send chat messages to API server must be on)"));
    return true;
  }

  bool read(std::vector<ChatMessage>& out, std::string& error) override {
    port_ap::WebSocket* s = socket();
    std::string text;
    if (mStop || s == nullptr || !s->receive(text)) {
      error = mStop ? "" : "the connection closed";
      return false;
    }
    port_json::Json msg;
    if (!parse(text, msg)) {
      return true;
    }
    const port_json::Json* m = ssnMessage(msg);
    if (m == nullptr) {
      return true;
    }
    const port_json::Json* only = m->get("textonly");
    const bool plain = only != nullptr && only->type == port_json::Json::Bool && only->b;
    const std::string user = htmlText(m->str("chatname"));
    const std::string said = plain ? m->str("chatmessage") : htmlText(m->str("chatmessage"));
    if (!mHeard) {
      mHeard = true;
      say(portTr("Reading your Social Stream Ninja session's chat."));
    }
    if (!user.empty() && !said.empty()) {
      out.push_back({user, said});
    }
    return true;
  }

private:
  std::string mSession;
  bool mHeard = false; // (a message came on this connection)
};

// --- YouTube ---------------------------------------------------------------------------------
// Google's YouTube Data API v3 (developers.google.com/youtube), with the streamer's own API key
// (a public live chat needs no sign-in: "Use an API key for requests that only retrieve public
// data, such as public live chat messages"). The chat's ID comes from the stream's video
// (videos.list: liveStreamingDetails.activeLiveChatId, 1 unit); an @handle is first made a channel
// (channels.list, 1 unit) and a channel's live video found (search.list with eventType=live: its
// own bucket of 100 a day). Then liveChatMessages.list (5 units a call) from the last answer's
// nextPageToken: only messages after it. The key's 10,000 units a day at 5 a read: every 15
// seconds is 1,200 an hour, over 8 hours of streaming (the answer's pollingIntervalMillis when it
// asks for slower). liveChatMessages.streamList (pushed, also 5 units a call) is gRPC over HTTP/2
// only, which port_http doesn't speak. The key never reaches the log or the screen; failures wait
// longer each time (every request costs quota, a refused one too).

constexpr int kYoutubeSeconds = 15;      // between chat reads
constexpr int kYoutubeLiveSeconds = 120; // between looks for a channel's live stream (search.list: 100 a day)
constexpr int kYoutubeVideoSeconds = 60; // between looks at a video not live yet (videos.list)
constexpr const char* kYoutubeApi = "https://www.googleapis.com/youtube/v3/";

bool youtubeIdChar(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '-'; }

bool youtubeIdOf(const std::string& s, size_t length) {
  return s.size() == length && std::all_of(s.begin(), s.end(), youtubeIdChar);
}

// What a typed stream names
struct YoutubeTarget {
  enum Kind { kNone, kVideo, kHandle, kChannel } kind = kNone;
  std::string id; // the video's ID, the handle (with its @) or the channel's ID
};

// s from at, up to the first character that can't be in an ID (or a handle)
std::string youtubeIdFrom(const std::string& s, size_t at, bool handle) {
  std::string out;
  for (size_t i = at; i < s.size() && (youtubeIdChar(s[i]) || (handle && s[i] == '.')); i++) {
    out += s[i];
  }
  return out;
}

YoutubeTarget youtubeTarget(const std::string& s) {
  YoutubeTarget t;
  size_t at = 0;
  if (s.empty()) {
    return t;
  }
  if ((at = s.find("/channel/")) != std::string::npos) {
    t.id = youtubeIdFrom(s, at + 9, false);
    t.kind = youtubeIdOf(t.id, 24) && t.id.rfind("UC", 0) == 0 ? YoutubeTarget::kChannel : YoutubeTarget::kNone;
    return t;
  }
  if (s[0] == '@' || (at = s.find("/@")) != std::string::npos) {
    const std::string name = youtubeIdFrom(s, s[0] == '@' ? 1 : at + 2, true);
    if (name.size() >= 3) {
      t.kind = YoutubeTarget::kHandle;
      t.id = "@" + name;
    }
    return t;
  }
  for (const char* mark : {"v=", "youtu.be/", "/live/", "/shorts/", "/embed/"}) {
    if ((at = s.find(mark)) != std::string::npos) {
      t.id = youtubeIdFrom(s, at + std::strlen(mark), false);
      t.kind = youtubeIdOf(t.id, 11) ? YoutubeTarget::kVideo : YoutubeTarget::kNone;
      return t;
    }
  }
  if (youtubeIdOf(s, 24) && s.rfind("UC", 0) == 0) {
    t.kind = YoutubeTarget::kChannel;
    t.id = s;
  } else if (youtubeIdOf(s, 11)) {
    t.kind = YoutubeTarget::kVideo;
    t.id = s;
  }
  return t;
}

// A query's value, %-encoded (a page token or a chat ID may hold + / =)
std::string urlEncode(const std::string& s) {
  static const char kHex[] = "0123456789ABCDEF";
  std::string out;
  for (unsigned char c : s) {
    if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
      out += char(c);
    } else {
      out += '%';
      out += kHex[c >> 4];
      out += kHex[c & 15];
    }
  }
  return out;
}

// Failed connects in a row (every YouTube chat's: the key's quota is one), and the last one's why
std::atomic<int> sYoutubeFailures{0};
std::mutex sYoutubeWhyLock;
std::string sYoutubeWhy;

class YoutubeChat : public ChatSource {
public:
  // where: "<API key>\n<stream>"
  explicit YoutubeChat(const std::string& where) {
    const size_t nl = where.find('\n');
    mKey = cleanYoutubeKey(where.substr(0, nl));
    mTyped = nl == std::string::npos ? std::string() : where.substr(nl + 1);
  }

  bool connect(std::string& error) override {
    const bool ok = connectOnce(error);
    if (ok) {
      sYoutubeFailures = 0;
    } else if (!mStop) {
      sYoutubeFailures++;
      std::lock_guard lock(sYoutubeWhyLock);
      sYoutubeWhy = error;
    }
    return ok;
  }

  bool read(std::vector<ChatMessage>& out, std::string& error) override {
    const int ms = fakePath(kYoutube) != nullptr ? 1000 : std::max(mIntervalMs, kYoutubeSeconds * 1000);
    if (!waitFor(mStop, ms)) {
      error = "";
      return false;
    }
    if (!poll(out, error)) {
      if (!mStop) {
        sYoutubeFailures++; // (the next connect waits a little first)
        std::lock_guard lock(sYoutubeWhyLock);
        sYoutubeWhy = error;
      }
      return false;
    }
    return true;
  }

  void interrupt() override {
    mStop = true;
    mProgress.cancel = true;
  }
  void disconnect() override {}

private:
  // (stopped: false, error "")
  bool pause(int seconds, std::string& error) {
    if (!waitFor(mStop, fakePath(kYoutube) != nullptr ? 1000 : seconds * 1000)) {
      error = "";
      return false;
    }
    return true;
  }

  bool connectOnce(std::string& error) {
    if (mKey.empty()) {
      error = portTr("no YouTube API key");
      return false;
    }
    const YoutubeTarget target = youtubeTarget(mTyped);
    if (target.kind == YoutubeTarget::kNone) {
      error = portTr("that isn't a YouTube video's address, an @handle or a channel ID");
      return false;
    }
    // after failures, longer and longer waits (30 s, a minute... ten at most): a refused request
    // costs quota too
    if (const int fails = sYoutubeFailures; fails > 0) {
      const int seconds = std::min(30 << std::min(fails - 1, 5), 600);
      std::string why;
      {
        std::lock_guard lock(sYoutubeWhyLock);
        why = sYoutubeWhy;
      }
      std::printf("[crowd] youtube: waiting %d s after %d failures\n", seconds, fails);
      say(portTrf("Not connected (%s); trying again in %d seconds.", why.c_str(), seconds));
      if (!pause(seconds, error)) {
        return false;
      }
    }
    say(portTrf("Looking for the YouTube live stream of %s...", target.id.c_str()));
    std::string channel = target.kind == YoutubeTarget::kChannel ? target.id : std::string();
    if (target.kind == YoutubeTarget::kHandle) {
      port_json::Json page;
      if (!get("channels?part=id&forHandle=" + urlEncode(target.id), page, error)) {
        return false;
      }
      const port_json::Json* items = page.get("items");
      channel = items != nullptr && items->type == port_json::Json::Array && !items->items.empty()
                    ? items->items[0].str("id")
                    : std::string();
      if (channel.empty()) {
        error = portTr("no YouTube channel by that handle");
        return false;
      }
      std::printf("[crowd] youtube: %s is channel %s\n", target.id.c_str(), channel.c_str());
    }
    for (;;) {
      if (target.kind == YoutubeTarget::kVideo) {
        if (chatOf(target.id, true, error)) {
          break;
        }
        if (!error.empty() || mStop) {
          return false;
        }
        say(portTrf("That YouTube stream hasn't started; looking again every %d seconds.", kYoutubeVideoSeconds));
        if (!pause(kYoutubeVideoSeconds, error)) {
          return false;
        }
        continue;
      }
      // the channel's live video, if it is live
      port_json::Json page;
      if (!get("search?part=id&type=video&eventType=live&maxResults=1&channelId=" + urlEncode(channel), page, error)) {
        return false;
      }
      const port_json::Json* items = page.get("items");
      const port_json::Json* id = items != nullptr && items->type == port_json::Json::Array && !items->items.empty()
                                      ? items->items[0].get("id")
                                      : nullptr;
      const std::string found = id != nullptr ? id->str("videoId") : std::string();
      if (!found.empty()) {
        std::printf("[crowd] youtube: %s's live video is %s\n", target.id.c_str(), found.c_str());
        if (chatOf(found, false, error)) {
          break;
        }
        if (!error.empty() || mStop) {
          return false;
        }
        // (it ended between the search and the look: as not live)
      }
      say(portTrf("No live stream on YouTube for %s right now; looking again every %d seconds.", target.id.c_str(),
                  kYoutubeLiveSeconds));
      if (!pause(kYoutubeLiveSeconds, error)) {
        return false;
      }
    }
    mPage.clear();
    mIntervalMs = 0;
    std::vector<ChatMessage> none;
    if (!poll(none, error)) { // (the messages already there: not new)
      return false;
    }
    std::printf("[crowd] youtube: reading the chat every %d s\n", std::max(mIntervalMs / 1000, kYoutubeSeconds));
    say(portTrf("Reading the YouTube chat of %s.", mTitle.c_str()));
    return true;
  }

  // video's live chat's ID into mChatId (and its channel's name into mTitle). false with error ""
  // when it isn't live: not yet (upcoming, when its own address was typed) or no longer (found by a
  // search, ended since)
  bool chatOf(const std::string& video, bool typed, std::string& error) {
    port_json::Json page;
    if (!get("videos?part=snippet,liveStreamingDetails&id=" + urlEncode(video), page, error)) {
      return false;
    }
    const port_json::Json* items = page.get("items");
    if (items == nullptr || items->type != port_json::Json::Array || items->items.empty()) {
      error = portTr("YouTube has no video by that address");
      return false;
    }
    const port_json::Json& v = items->items[0];
    const port_json::Json* snippet = v.get("snippet");
    const port_json::Json* live = v.get("liveStreamingDetails");
    const std::string chat = live != nullptr ? live->str("activeLiveChatId") : std::string();
    if (!chat.empty()) {
      mChatId = chat;
      mTitle = snippet != nullptr ? snippet->str("channelTitle") : std::string();
      if (mTitle.empty()) {
        mTitle = video;
      }
      return true;
    }
    const std::string state = snippet != nullptr ? snippet->str("liveBroadcastContent") : std::string();
    error = !typed || state == "upcoming" ? "" : portTr("that YouTube video isn't live (or its chat is off)");
    return false;
  }

  // The chat's messages since the last answer into out (none from the first: they were before)
  bool poll(std::vector<ChatMessage>& out, std::string& error) {
    port_json::Json page;
    std::string path = "liveChat/messages?part=snippet,authorDetails&maxResults=200&liveChatId=" + urlEncode(mChatId);
    const bool first = mPage.empty();
    if (!first) {
      path += "&pageToken=" + urlEncode(mPage);
    }
    if (!get(path, page, error)) {
      return false;
    }
    if (const port_json::Json* ms = page.get("pollingIntervalMillis");
        ms != nullptr && ms->type == port_json::Json::Number && ms->n > 0 && ms->n < 3600000) {
      mIntervalMs = int(ms->n);
    }
    const std::string next = page.str("nextPageToken");
    if (!next.empty()) {
      mPage = next;
    }
    bool ended = page.get("offlineAt") != nullptr;
    const port_json::Json* items = page.get("items");
    if (items != nullptr && items->type == port_json::Json::Array) {
      for (const port_json::Json& m : items->items) {
        const port_json::Json* snippet = m.get("snippet");
        const port_json::Json* author = m.get("authorDetails");
        if (snippet == nullptr) {
          continue;
        }
        const std::string type = snippet->str("type");
        if (type == "chatEndedEvent") {
          ended = true;
          continue;
        }
        std::string text;
        if (type == "textMessageEvent") {
          const port_json::Json* details = snippet->get("textMessageDetails");
          text = details != nullptr ? details->str("messageText") : std::string();
          if (text.empty()) {
            text = snippet->str("displayMessage");
          }
        } else if (type == "superChatEvent") { // a paid message: its words count too
          const port_json::Json* details = snippet->get("superChatDetails");
          text = details != nullptr ? details->str("userComment") : std::string();
        } else {
          continue;
        }
        std::string user = author != nullptr ? author->str("displayName") : std::string();
        if (user.empty()) {
          user = snippet->str("authorChannelId");
        }
        if (!first && !user.empty() && !text.empty()) {
          out.push_back({user, text});
        }
      }
    }
    if (ended) {
      error = portTr("the YouTube live stream ended");
      return false;
    }
    return true;
  }

  // GET kYoutubeApi + path (and the key) as JSON. The address never reaches the log: it holds the key
  bool get(const std::string& path, port_json::Json& out, std::string& error) {
    std::vector<uint8_t> body;
    std::string why;
    if (!fetchUrl(kYoutube, std::string(kYoutubeApi) + path + "&key=" + mKey, body, why, mProgress, mStop)) {
      if (mStop) {
        error = "";
        return false;
      }
      const std::string call = path.substr(0, path.find('?'));
      std::printf("[crowd] youtube: %s failed (%s)\n", call.c_str(), why.c_str());
      error = why.find("400") != std::string::npos
                  ? portTr("YouTube didn't take the API key; copy it again from the Google Cloud console")
              : why.find("403") != std::string::npos
                  ? portTr("YouTube said no: the key's quota for today may be used up (it comes back at midnight "
                           "Pacific time), the YouTube Data API v3 may be off for its project, or the chat is off")
              : why.find("404") != std::string::npos ? portTr("YouTube found no such video, channel or chat")
                                                      : why;
      return false;
    }
    std::string perr;
    if (!port_json::parseJson(body, out, perr) || out.type != port_json::Json::Object) {
      std::printf("[crowd] youtube: the answer isn't the API's (%s)\n", perr.c_str());
      error = portTr("YouTube's answer wasn't readable");
      return false;
    }
    return true;
  }

  std::string mKey, mTyped;
  std::string mChatId, mTitle, mPage;
  int mIntervalMs = 0;
  std::atomic<bool> mStop{false};
  port_http::Progress mProgress;
};

} // namespace

std::string cleanYoutubeKey(const std::string& typed) {
  std::string out;
  for (char c : typed) {
    if (youtubeIdChar(c)) {
      out += c;
    }
  }
  return out;
}

bool youtubeStream(const std::string& typed) {
  return youtubeTarget(cleanWhere(kYoutube, typed)).kind != YoutubeTarget::kNone;
}

const char* platformId(int platform) {
  constexpr const char* kIds[kPlatforms] = {"twitch", "kick", "rumble", "pomf", "ssn", "youtube"};
  return platform >= 0 && platform < kPlatforms ? kIds[platform] : "twitch";
}

std::string cleanWhere(int platform, const std::string& typed) {
  std::string out;
  if (platform == kYoutube) { // a video's or channel's address, an @handle or an ID: as typed, without spaces or quotes
    for (char c : typed) {
      if (c > ' ' && c < 127 && c != '"' && c != '\'' && c != '<' && c != '>') {
        out += c;
      }
    }
    return out;
  }
  if (platform == kRumble) {
    size_t b = 0, e = typed.size();
    while (b < e && std::isspace(static_cast<unsigned char>(typed[b]))) {
      b++;
    }
    while (e > b && std::isspace(static_cast<unsigned char>(typed[e - 1]))) {
      e--;
    }
    return typed.substr(b, e - b);
  }
  std::string name = typed;
  if (platform == kKick || platform == kPomf) { // kick.com/<name>, pomf.tv/stream/<name> pasted whole: the name
    while (!name.empty() && (name.back() == '/' || std::isspace(static_cast<unsigned char>(name.back())))) {
      name.pop_back();
    }
    if (const size_t slash = name.rfind('/'); slash != std::string::npos) {
      name = name.substr(slash + 1);
    }
  }
  if (platform == kSsn) { // a session's link pasted whole (?session=<id>): the ID
    if (const size_t at = name.find("session="); at != std::string::npos) {
      name = name.substr(at + 8);
      name = name.substr(0, name.find_first_of("&#"));
    }
    // as Social Stream Ninja makes it (its validateRoomId): trimmed, every character but a letter or a digit
    // a "_" ("my-room" is its session my_room); quotes around it dropped
    size_t b = 0, e = name.size();
    while (b < e && (std::isspace(static_cast<unsigned char>(name[b])) || name[b] == '"' || name[b] == '\'')) {
      b++;
    }
    while (e > b && (std::isspace(static_cast<unsigned char>(name[e - 1])) || name[e - 1] == '"' || name[e - 1] == '\'')) {
      e--;
    }
    for (size_t i = b; i < e && out.size() < 80; i++) {
      const unsigned char c = static_cast<unsigned char>(name[i]);
      out += c < 128 && std::isalnum(c) ? char(c) : '_';
    }
    return out;
  }
  // Pomf.tv's names and Social Stream Ninja's IDs keep their case; Twitch's and Kick's don't
  const bool keepCase = platform == kPomf || platform == kSsn;
  for (char c : name) {
    if (std::isalnum(static_cast<unsigned char>(c)) || c == '_' || (platform != kTwitch && c == '-')) {
      out += keepCase ? c : char(std::tolower(static_cast<unsigned char>(c)));
    }
  }
  return out;
}

std::unique_ptr<ChatSource> makeChatSource(int platform, const std::string& where) {
  switch (platform) {
  case kKick: return std::make_unique<KickChat>(where);
  case kRumble: return std::make_unique<RumbleChat>(where);
  case kPomf: return std::make_unique<PomfChat>(where);
  case kSsn: return std::make_unique<SsnChat>(where);
  case kYoutube: return std::make_unique<YoutubeChat>(where);
  default: return std::make_unique<TwitchChat>(where);
  }
}

} // namespace port_crowd
