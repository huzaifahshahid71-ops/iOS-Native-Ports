// Crowd Control in plain chat (port/include/port/crowd.h): the chat of a
// Twitch channel the player names, read anonymously (Twitch's IRC over a
// WebSocket, as a "justinfan" guest: no account, no partner program), or
// with the "chat_platforms" Lab on a Kick or Pomf.tv channel's, the player's
// Rumble live stream's or Social Stream Ninja session's, a YouTube live
// stream's (the streamer's own API key), or several of them at once
// (crowd_chat.h: each platform's reading), and viewers' commands drive the
// battle audience:
//   !gift !rock   someone in the stands throws a good item, or a rock or a can
//   !star !drain  a little Star Power, or a little taken away
//   !bingo        the Bingo cards filled: the spin comes at the next turn
//   !cheer        the crowd cheers and jumps
//   !leave !join  a few of the crowd leave, or a few more come
// Off by default; one command per cooldown, each viewer one per three
// cooldowns (all platforms together); only in battles. The Twitch channel is in
// <user>/crowd_control.txt, Kick's in crowd_kick.txt, Pomf.tv's in crowd_pomf.txt;
// the Rumble API address (it holds the streamer's key) in crowd_rumble.txt and the
// Social Stream Ninja session ID (a secret too) in crowd_ssn.txt; YouTube's
// stream (a video's address, an @handle or a channel ID) in crowd_youtube.txt and
// its API key (a secret) in crowd_youtube_key.txt. The secrets are never logged,
// hidden on the page, and left out of the phones' backups.
// $TTYD_CROWD_TEST=1: no chat, a viewer "test" sends each command in turn
// (once per cooldown), to see them work. $TTYD_CROWD_FAKE: a platform's recorded
// chat (crowd_chat.h). $TTYD_CROWD_CHANNEL: the channel (or address) for the run;
// $TTYD_CROWD_CHANNEL_<PLATFORM> (TTYD_CROWD_CHANNEL_KICK...) one platform's;
// $TTYD_CROWD_YOUTUBE_KEY: YouTube's API key for the run.
#include "crowd_chat.h"
#include "../settings_ui.h"
#include "port/crowd.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <SDL3/SDL.h>
#include "../file_util.h"
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#if defined(__APPLE__) && TARGET_OS_IPHONE
#include "port/ios_pc.h" // portIosExcludeFromBackup
#endif
#include <imgui.h>
#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

extern "C" int portAcHelpRect(float out[4]); // battle_ac_help.c: the action-command hint box as last drawn
extern "C" int portBattleSwapRect(float out[4]); // battle_menu_disp.c: the partner-swap picture as last drawn

namespace {

using port_crowd::kKick;
using port_crowd::kPlatforms;
using port_crowd::kPomf;
using port_crowd::kRumble;
using port_crowd::kSsn;
using port_crowd::kTwitch;
using port_crowd::kYoutube;

constexpr int kSeveral = kPlatforms; // choice()'s every platform with a channel (not a saved value: below)

// crowd_platform's saved values: a platform's own number up to Social Stream Ninja, then "Several at
// once" (5, as saved before YouTube came), then YouTube (6). Saved values never change meaning: a new
// platform takes the next free value, wherever the list shows it.
constexpr int kSavedSeveral = 5;
constexpr int kSavedYoutube = 6;
constexpr int kSavedLast = kSavedYoutube;
static_assert(kSsn == 4 && kYoutube == 5 && kPlatforms == 6, "crowd_platform's saved values (above)");

constexpr const char* kTab = "Streaming";
constexpr const char* kNames[PORT_CROWD_COUNT] = {"gift", "rock", "star", "drain", "bingo", "cheer", "leave", "join"};
constexpr const char* kSays[PORT_CROWD_COUNT] = {"a gift from the stands", "a rock from the stands",
                                                 "a little Star Power",    "Star Power drained",
                                                 "Bingo!",                 "the crowd cheers",
                                                 "some of the crowd leave", "more of the crowd come"};
constexpr bool kHarmful[PORT_CROWD_COUNT] = {false, true, false, true, false, false, true, false};

int* sOn;       // crowd_control
int* sCooldown; // crowd_cooldown, seconds
int* sHarmful;  // crowd_harmful: !rock, !drain and !leave too
int* sPlatform; // crowd_platform: Twitch, Kick, Rumble, Pomf.tv, Social Stream Ninja, several at once, YouTube
                // (the saved values above; all but Twitch with the "chat_platforms" Lab on)

// The choice now: a platform, or kSeveral
int choice() {
  if (!portLabOn("chat_platforms") || *sPlatform <= 0 || *sPlatform > kSavedLast) {
    return kTwitch;
  }
  return *sPlatform == kSavedSeveral ? kSeveral : *sPlatform == kSavedYoutube ? kYoutube : *sPlatform;
}

// a platform's id in upper case, for its own environment variables
std::string upper(const char* id) {
  std::string out;
  for (const char* c = id; *c; c++) {
    out += char(std::toupper(static_cast<unsigned char>(*c)));
  }
  return out;
}

using Clock = std::chrono::steady_clock;

// What the chat thread and the frame share, below. Left allocated at exit on purpose: a chat
// thread still in a connect() (being waited for off the frame's thread) may use them while
// the statics are destroyed.
std::mutex& sLock = *new std::mutex;
std::string* const sStatus = new std::string[kPlatforms]{"Off.", "Off.", "Off.", "Off.", "Off.", "Off."}; // each platform's
unsigned sStatusGen[kPlatforms]; // (under sLock) each platform's chat whose status shows: an old one's late words are dropped
struct Notice {
  Clock::time_point at;
  std::string viewer; // (cut to kViewerShown letters)
  int command;
  // "viewer: what happened", in the menu language (made when shown: the language can change meanwhile)
  std::string text() const { return viewer + ": " + portTr(kSays[command]); }
};
constexpr size_t kViewerShown = 24; // a viewer's name over the picture, at most (a chat name can be long)
unsigned sTaken, sHeldCooldown, sHeldViewer; // (under sLock) commands taken, and held back by each wait
std::deque<Notice>& sNotices = *new std::deque<Notice>; // the last commands taken, for the picture and the page
Clock::time_point sLastCommand;   // the last command taken (the cooldown)
std::map<std::string, Clock::time_point>& sLastBy = *new std::map<std::string, Clock::time_point>; // each viewer's last
std::atomic<bool> sInBattle;      // a battle with an audience is on (the frame says)

// Each platform's channel (or address) file
std::string channelFile(int p) {
  constexpr const char* kFiles[kPlatforms] = {"/crowd_control.txt", "/crowd_kick.txt", "/crowd_rumble.txt",
                                              "/crowd_pomf.txt", "/crowd_ssn.txt", "/crowd_youtube.txt"};
  return std::string(portSettingsUserPath()) + kFiles[p];
}

// The run's channel for platform p ($TTYD_CROWD_CHANNEL_<PLATFORM>, else $TTYD_CROWD_CHANNEL for the one
// platform chosen), or nullptr
const char* envChannel(int p) {
  if (const char* own = std::getenv(("TTYD_CROWD_CHANNEL_" + upper(port_crowd::platformId(p))).c_str())) {
    return own;
  }
  return choice() == p ? std::getenv("TTYD_CROWD_CHANNEL") : nullptr;
}

std::string readChannel(int p) {
  if (const char* env = envChannel(p)) {
    return port_crowd::cleanWhere(p, env);
  }
  size_t size = 0;
  void* data = SDL_LoadFile(channelFile(p).c_str(), &size);
  std::string text = data != nullptr ? std::string(static_cast<char*>(data), size) : std::string();
  SDL_free(data);
  return port_crowd::cleanWhere(p, text);
}

// YouTube's API key (a secret, beside its stream): its file, and the run's ($TTYD_CROWD_YOUTUBE_KEY)
std::string youtubeKeyFile() { return std::string(portSettingsUserPath()) + "/crowd_youtube_key.txt"; }

std::string readYoutubeKey() {
  if (const char* env = std::getenv("TTYD_CROWD_YOUTUBE_KEY")) {
    return port_crowd::cleanYoutubeKey(env);
  }
  size_t size = 0;
  void* data = SDL_LoadFile(youtubeKeyFile().c_str(), &size);
  std::string text = data != nullptr ? std::string(static_cast<char*>(data), size) : std::string();
  SDL_free(data);
  return port_crowd::cleanYoutubeKey(text);
}

// The status line, from chat gen (only the newest chat's shows; each new one logged: no
// secret is ever in one)
void setStatus(int p, unsigned gen, const std::string& text) {
  std::lock_guard lock(sLock);
  if (gen == sStatusGen[p] && text != sStatus[p]) {
    sStatus[p] = text;
    std::printf("[crowd] status: %s\n", text.c_str());
  }
}

// A chat line from viewer: a command, if it is one and its time has come
// (true: taken).
bool heard(const std::string& viewer, const std::string& text) {
  size_t b = text.find_first_not_of(' ');
  if (b == std::string::npos || text[b] != '!') {
    return false;
  }
  std::string word;
  for (size_t i = b + 1; i < text.size() && std::isalpha(static_cast<unsigned char>(text[i])); i++) {
    word += char(std::tolower(static_cast<unsigned char>(text[i])));
  }
  int command = -1;
  for (int c = 0; c < PORT_CROWD_COUNT; c++) {
    if (word == kNames[c]) {
      command = c;
    }
  }
  if (command >= 0 && kHarmful[command] && !*sHarmful && sInBattle) {
    static bool sTold[PORT_CROWD_COUNT]; // once for each command
    if (!sTold[command]) {
      sTold[command] = true;
      std::printf("[crowd] !%s refused: the harmful ones aren't allowed\n", kNames[command]);
    }
  }
  if (command < 0 || (kHarmful[command] && !*sHarmful) || !sInBattle) {
    return false;
  }
  const auto now = Clock::now();
  const auto cooldown = std::chrono::seconds(*sCooldown);
  std::lock_guard lock(sLock);
  if (now - sLastCommand < cooldown) {
    sHeldCooldown++;
    return false;
  }
  if (const auto it = sLastBy.find(viewer); it != sLastBy.end() && now - it->second < cooldown * 3) {
    sHeldViewer++;
    return false;
  }
  sLastCommand = now;
  sLastBy[viewer] = now;
  portCrowdPush(command);
  sTaken++;
  // (the counts: tests see the cooldown and each viewer's wait at work)
  std::printf("[crowd] heard !%s from %s (cooldown %d s, harmful %d); %u taken, %u held by the cooldown, %u by a "
              "viewer's own wait\n",
              kNames[command], viewer.c_str(), *sCooldown, *sHarmful, sTaken, sHeldCooldown, sHeldViewer);
  std::string shown = viewer;
  if (shown.size() > kViewerShown) { // (cut on a letter's start, not inside a UTF-8 one)
    size_t cut = kViewerShown;
    while (cut > 0 && (static_cast<unsigned char>(shown[cut]) & 0xC0) == 0x80) {
      cut--;
    }
    shown = shown.substr(0, cut) + "...";
  }
  sNotices.push_back({now, shown, command});
  while (sNotices.size() > 8) {
    sNotices.pop_front();
  }
  return true;
}

// The chat connection: its own thread, reconnecting until stopped. Each platform's reading is a
// port_crowd::ChatSource (crowd_chat.h); this keeps it going and hears its messages.
class Chat {
public:
  void start(int platform, const std::string& where) {
    mPlatform = platform;
    mWhere = where;
    mStop = false;
    {
      std::lock_guard lock(sLock);
      mGen = ++sStatusGen[platform]; // this chat's status shows from now on
    }
#ifdef __EMSCRIPTEN__ // (one thread: nothing to read the chat with while the game runs)
    say(portTr("Reading a chat isn't in the browser yet."));
    return;
#endif
    mThread = std::thread([this] { run(); });
  }
  // Told to stop (its source's connect or read woken), without waiting for its thread. The
  // source's interrupt(), not a close: a close here would wait on the server's close (WinHTTP) on
  // the frame's thread, and free what the thread's receive still uses (a handle, an fd number the
  // next socket may get); the thread's source closes itself as it goes
  void requestStop() {
    mStop = true;
    std::lock_guard lock(mSourceLock);
    if (mSource) {
      mSource->interrupt();
    }
  }
  // Stopped, and its thread waited for off the frame's thread: one still in a
  // connect() can take until that connect's timeout to see the stop, and the
  // game would freeze meanwhile (turned off, or the channel changed, while connecting).
  // Its late status words are dropped (a newer chat's generation shows).
  static void stopAndForget(Chat* chat) {
    chat->requestStop();
    {
      std::lock_guard lock(sLock);
      if (chat->mGen == sStatusGen[chat->mPlatform]) { // no newer chat yet: it shows as off
        sStatusGen[chat->mPlatform]++;
        sStatus[chat->mPlatform] = "Off."; // (shown translated by the page)
      }
    }
    if (!chat->mThread.joinable()) {
      delete chat;
      return;
    }
    std::thread([chat] {
      chat->mThread.join();
      delete chat;
    }).detach();
  }
  bool is(int platform, const std::string& where) const { return mPlatform == platform && mWhere == where; }

private:
  void run() {
    if (std::getenv("TTYD_CROWD_TEST") != nullptr) {
      test();
      return;
    }
    if (std::getenv("TTYD_CROWD_FAKE") != nullptr ||
        std::getenv((std::string("TTYD_CROWD_FAKE_") + upper(port_crowd::platformId(mPlatform))).c_str()) != nullptr) {
      std::printf("[crowd] chat from %s (a recording)\n", port_crowd::platformId(mPlatform));
    }
    while (!mStop) {
      std::shared_ptr<port_crowd::ChatSource> source = port_crowd::makeChatSource(mPlatform, mWhere);
      source->say = [this](const std::string& text) { say(text); };
      {
        std::lock_guard lock(mSourceLock);
        mSource = source;
      }
      if (mStop) { // (stopped before the source was there to interrupt)
        source->interrupt();
      }
      std::string error;
      if (source->connect(error)) {
        std::vector<port_crowd::ChatMessage> messages;
        bool arriving = false; // (logged once a connection: proof the chat is read, without its words)
        while (!mStop && source->read(messages, error)) {
          if (!arriving && !messages.empty()) {
            arriving = true;
            std::printf("[crowd] %s: chat messages are coming in\n", port_crowd::platformId(mPlatform));
          }
          for (const port_crowd::ChatMessage& m : messages) {
            heard(m.user, m.text);
          }
          messages.clear();
        }
        if (mStop) {
          error.clear();
        } else if (error.empty()) {
          error = "the connection closed";
        }
      }
      {
        std::lock_guard lock(mSourceLock);
        mSource = nullptr;
      }
      source->disconnect();
      if (mStop) {
        break;
      }
      say(portTrf("Not connected (%s); trying again in 10 seconds.", error.c_str()));
      for (int i = 0; i < 100 && !mStop; i++) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
      }
    }
  }

  void test() {
    say(portTr("Test: a viewer named test sends each command in turn."));
    int next = 0;
    while (!mStop) {
      std::this_thread::sleep_for(std::chrono::milliseconds(250));
      {
        std::lock_guard lock(sLock);
        sLastBy.clear(); // the one test viewer: once per cooldown, not three
      }
      if (heard("test", std::string("!") + kNames[next % PORT_CROWD_COUNT])) {
        next++;
      }
    }
  }

  void say(const std::string& text) { setStatus(mPlatform, mGen, text); }

  int mPlatform = kTwitch;
  std::string mWhere;
  unsigned mGen = 0;
  std::atomic<bool> mStop{false};
  std::thread mThread;
  std::mutex mSourceLock;
  std::shared_ptr<port_crowd::ChatSource> mSource; // (shared: requestStop's interrupt and the thread's disconnect)
};

// The chats, one per platform reading: never destroyed at exit (a thread may still be in a
// connect(); a joinable std::thread destroyed would end the program)
Chat* sChats[kPlatforms];

// Each platform's channel (or address) as last saved (under sLock): read from its file once, then
// changed by the page when its field is left or Enter pressed (not on each letter: each change
// restarts the chat)
std::string* const sChannel = new std::string[kPlatforms];
bool sChannelKnown[kPlatforms];

std::string currentChannel(int p) {
  std::lock_guard lock(sLock);
  if (!sChannelKnown[p]) {
    sChannel[p] = readChannel(p);
    sChannelKnown[p] = true;
  }
  return sChannel[p];
}

std::string& sYoutubeKey = *new std::string; // (under sLock, as sChannel)
bool sYoutubeKeyKnown;

std::string currentYoutubeKey() {
  std::lock_guard lock(sLock);
  if (!sYoutubeKeyKnown) {
    sYoutubeKey = readYoutubeKey();
    sYoutubeKeyKnown = true;
  }
  return sYoutubeKey;
}

// What platform p's chat reads: its channel; YouTube's "<key>\n<stream>" ("" without both)
std::string chatWhere(int p) {
  std::string where = currentChannel(p);
  if (p == kYoutube && !where.empty()) {
    const std::string key = currentYoutubeKey();
    where = key.empty() ? std::string() : key + "\n" + where;
  }
  return where;
}

// The page typed YouTube's API key: saved (on this device only, as Rumble's address), and the chat
// changed
void saveYoutubeKey(const std::string& typed) {
  portfile::writeAll(youtubeKeyFile(), typed.data(), typed.size(), portfile::kNoSync);
#if defined(__APPLE__) && TARGET_OS_IPHONE
  portIosExcludeFromBackup(youtubeKeyFile().c_str());
#endif
  std::lock_guard lock(sLock);
  if (std::getenv("TTYD_CROWD_YOUTUBE_KEY") == nullptr) {
    sYoutubeKey = port_crowd::cleanYoutubeKey(typed);
    sYoutubeKeyKnown = true;
  }
}

// The page typed a channel (or address) for platform p: saved, and the chat changed
void saveChannel(int p, const std::string& typed) {
  portfile::writeAll(channelFile(p), typed.data(), typed.size(), portfile::kNoSync);
#if defined(__APPLE__) && TARGET_OS_IPHONE
  if (p == kRumble || p == kSsn) {
    // (secrets: never in an iCloud or computer backup; Android's backup rules leave them out the same way,
    // res/xml/backup_rules.xml and data_extraction_rules.xml. Save sync, the save transfer and the Saves
    // backups take save files only.)
    portIosExcludeFromBackup(channelFile(p).c_str());
  }
#endif
  std::lock_guard lock(sLock);
  if (envChannel(p) == nullptr) {
    sChannel[p] = port_crowd::cleanWhere(p, typed); // (as readChannel takes it)
    sChannelKnown[p] = true;
  }
}

} // namespace

bool port_crowd::chatInBattle() { return sInBattle; }

namespace {

// Each frame of play: the connection as the settings say, whether a battle
// is on, and the commands taken lately over the picture.
void frame(void*) {
  static unsigned sFrames;
  static Clock::time_point sFramesAt;
  const auto now = Clock::now();
  const unsigned frames = portCrowdBattleFrames();
  if (frames != sFrames) {
    sFrames = frames;
    sFramesAt = now;
  }
  sInBattle = now - sFramesAt < std::chrono::milliseconds(500);

  const bool test = std::getenv("TTYD_CROWD_TEST") != nullptr;
  const int chosen = choice();
  for (int p = 0; p < kPlatforms; p++) {
    // the platform chosen; or with several at once each with a channel (the test viewer: one chat)
    const bool reads = *sOn && (chosen == p || (chosen == kSeveral && !test));
    const std::string channel = reads ? chatWhere(p) : std::string();
    const bool want = reads && (!channel.empty() || (test && chosen == p));
    Chat*& chat = sChats[p];
    if (chat && (!want || !chat->is(p, channel))) {
      Chat::stopAndForget(chat);
      chat = nullptr;
    }
    if (want && !chat) {
      chat = new Chat();
      chat->start(p, channel);
    }
  }
  if (!*sOn) {
    return;
  }
  std::lock_guard lock(sLock);
  // each command taken: a small game window at the left above the audience counter (port/ui_kit.h), opening
  // and closing as the game's do, for 6 seconds
  float top = -90.0f;
  {
    // (the stack stands above a battle's action-command hint box, drawn by the game after it: the stick's hint
    // hid the second notice's words, u13_c)
    int shown = 0;
    for (const Notice& n : sNotices) {
      shown += std::chrono::duration<float>(now - n.at).count() <= 6.0f ? 1 : 0;
    }
    float hint[4];
    if (shown > 0 && portAcHelpRect(hint) && hint[0] < -portUiSafeHalfWidth() + 14.0f + 384.0f) {
      const float foot = top - 30.0f * static_cast<float>(shown - 1) - 26.0f;
      if (foot < hint[3] + 8.0f) {
        top += hint[3] + 8.0f - foot;
      }
    }
    // (and clear of the battle menu's partner-swap picture under Mario, drawn after it too: it stood on the
    // first notice's last word, u13_d): under it, or over it when under would leave the picture
    float swap[4];
    float widest = 0.0f;
    for (const Notice& n : sNotices) {
      if (std::chrono::duration<float>(now - n.at).count() <= 6.0f) {
        widest = std::max(widest, std::min(portUiMeasure(portUiGameFormat("%s", n.text().c_str()), 0.65f), 360.0f) + 24.0f);
      }
    }
    if (shown > 0 && portBattleSwapRect(swap) && swap[0] < -portUiSafeHalfWidth() + 14.0f + widest) {
      const float height = 30.0f * static_cast<float>(shown - 1) + 26.0f;
      if (top > swap[1] && top - height < swap[3]) {
        top = swap[1] - 6.0f - height < -232.0f ? swap[3] + 6.0f + height : swap[1] - 6.0f;
      }
    }
  }
  for (const Notice& n : sNotices) {
    const float age = std::chrono::duration<float>(now - n.at).count();
    if (age > 6.0f) {
      continue;
    }
    char id[48];
    std::snprintf(id, sizeof(id), "crowd-%lld", static_cast<long long>(n.at.time_since_epoch().count()));
    const char* text = portUiGameFormat("%s", n.text().c_str()); // (the box fits the text as the game draws it)
    const float w = std::min(portUiMeasure(text, 0.65f), 360.0f) + 24.0f;
    const float x = -portUiSafeHalfWidth() + 14.0f;
    portUiPostWindow(id, x, top, w, 26.0f, PORT_UI_WHITE);
    portUiPostText(id, x + 12.0f, top - 4.0f, 0.65f, PORT_UI_INK, PORT_UI_SQUEEZE, 360.0f, text);
    top -= 30.0f;
  }
}

// A field with Paste and Clear under it, for a controller or a touch screen, where typing a long
// address or a key isn't practical (hidden: a secret's). id: its buttons' own; clean(p, text): a
// pasted text as the field takes it. true: changed (to save)
bool pasteField(const char* label, int id, char* edit, size_t size, bool secret,
                std::string (*clean)(int, const std::string&), int p) {
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.0f);
  ImGui::InputText(portTrLabel(label), edit, size, secret ? ImGuiInputTextFlags_Password : 0);
  bool changed = ImGui::IsItemDeactivatedAfterEdit();
  ImGui::PushID(id);
  if (ImGui::Button(portTrLabel("Paste"))) {
    if (char* clip = SDL_GetClipboardText()) {
      std::snprintf(edit, size, "%s", clean(p, clip).c_str());
      SDL_free(clip);
      changed = true;
    }
  }
  portui::sameLineOrButton(portTrLabel("Clear"));
  if (ImGui::Button(portTrLabel("Clear"))) {
    edit[0] = '\0';
    changed = true;
  }
  ImGui::PopID();
  return changed;
}

std::string cleanKey(int, const std::string& typed) { return port_crowd::cleanYoutubeKey(typed); }

// YouTube's two fields: the stream (a video's address, an @handle or a channel ID) and the
// streamer's own API key (a secret)
void youtubeFields() {
  static char sStream[256], sKey[128];
  static bool sLoaded;
  if (!sLoaded) {
    std::snprintf(sStream, sizeof(sStream), "%s", currentChannel(kYoutube).c_str());
    std::snprintf(sKey, sizeof(sKey), "%s", currentYoutubeKey().c_str());
    sLoaded = true;
  }
  if (pasteField("YouTube stream", kPlatforms, sStream, sizeof(sStream), false, port_crowd::cleanWhere, kYoutube)) {
    saveChannel(kYoutube, sStream);
  }
  const std::string stream = port_crowd::cleanWhere(kYoutube, sStream);
  if (!stream.empty() && !port_crowd::youtubeStream(stream)) {
    ImGui::TextWrapped("%s", portTr("That isn't a YouTube video's address, an @handle or a channel ID."));
  }
  ImGui::TextDisabled("%s", portTr("Your channel's @handle (its live stream is found once you're live), or the "
                                   "stream's own address (youtube.com/live/..., youtu.be/...)."));
  if (pasteField("YouTube API key", kPlatforms + 1, sKey, sizeof(sKey), true, cleanKey, kYoutube)) {
    saveYoutubeKey(sKey);
  }
  ImGui::TextDisabled("%s", portTr("Your own key for the YouTube Data API v3, free from the Google Cloud console "
                                   "(the steps are in the guide). Kept on this device only, hidden here and never "
                                   "written to the log. The chat is read every 15 seconds: the key's free daily "
                                   "quota lasts about 8 hours of streaming."));
}

// A secret's field (Rumble's API address, Social Stream Ninja's session ID): hidden, with Paste and
// Clear
void secretField(int p) {
  static char sEdit[kPlatforms][1024];
  static bool sLoaded[kPlatforms];
  if (!sLoaded[p]) {
    std::snprintf(sEdit[p], sizeof(sEdit[p]), "%s", currentChannel(p).c_str());
    sLoaded[p] = true;
  }
  const char* label = p == kRumble ? "Rumble API address" : "Social Stream Ninja session ID";
  if (pasteField(label, p, sEdit[p], sizeof(sEdit[p]), true, port_crowd::cleanWhere, p)) {
    saveChannel(p, sEdit[p]);
  }
  if (p == kRumble) {
    const std::string url = port_crowd::cleanWhere(kRumble, sEdit[p]);
    if (!url.empty() && !port_crowd::rumbleAddress(url)) {
      ImGui::TextWrapped("%s", portTr("That isn't a Rumble Live Stream API address (https://rumble.com/...)."));
    }
    ImGui::TextDisabled("%s", portTr("Your Live Stream API address, from rumble.com/account/livestream-api. It holds "
                                     "your key: kept on this device only, hidden here and never written to the log. "
                                     "Read every 10 seconds."));
  } else {
    ImGui::TextDisabled("%s", portTr("Your session's ID from Social Stream Ninja, with Send chat messages to API "
                                     "server on there. It gathers the chats of the sites you add to it (Feednom sends "
                                     "its own). Kept on this device only, hidden here and never written to the log."));
  }
}

// Twitch's, Kick's or Pomf.tv's channel field
void channelField(int p) {
  static char sEdit[kPlatforms][64];
  static bool sLoaded[kPlatforms];
  if (!sLoaded[p]) {
    std::snprintf(sEdit[p], sizeof(sEdit[p]), "%s", currentChannel(p).c_str());
    sLoaded[p] = true;
  }
  const char* label = p == kKick ? "Kick channel" : p == kPomf ? "Pomf.tv channel" : "Twitch channel";
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.0f);
  ImGui::InputText(portTrLabel(label), sEdit[p], sizeof(sEdit[p]));
  // saved, and the chat changed, once the field is left or Enter pressed: not a restart and a
  // file write for each letter typed
  if (ImGui::IsItemDeactivatedAfterEdit()) {
    saveChannel(p, sEdit[p]);
  }
  ImGui::TextDisabled("%s", p == kKick   ? portTr("The channel's name, as in kick.com/<name>, or its chatroom number. "
                                                  "Its public chat is read as a guest: no account needed.")
                            : p == kPomf ? portTr("The channel's name, as in pomf.tv/stream/<name>. Its chat is read "
                                                  "as the site's guests read it: no account needed.")
                                         : portTr("The channel's name, as in twitch.tv/<name>. Its chat is read as a "
                                                  "guest: no account needed."));
}

// Platform p's field and, while on, its status (under its name when several read at once)
void platformRows(int p, int inGame, bool several) {
  if (several) {
    portui::dottedHeading(p == kTwitch ? "Twitch" : p == kKick ? "Kick" : p == kRumble ? "Rumble.com"
                                                 : p == kPomf ? "Pomf.tv" : p == kYoutube ? "YouTube"
                                                                                           : "Social Stream Ninja");
  }
  if (p == kYoutube) {
    youtubeFields();
  } else if (p == kRumble || p == kSsn) {
    secretField(p);
  } else {
    channelField(p);
  }
  std::lock_guard lock(sLock);
  if (*sOn && (!several || !sChannel[p].empty())) {
    ImGui::TextWrapped("%s", inGame ? (sStatus[p] == "Off." ? portTr("Off.") : sStatus[p].c_str())
                                    : portTr("Connects when the game runs."));
  }
}

void channelSection(int inGame) {
  const int chosen = choice();
  if (chosen == kSeveral) {
    ImGui::TextWrapped("%s", portTr("Every site below with a channel set is read at once; one cooldown for them all."));
    for (int p = 0; p < kPlatforms; p++) {
      platformRows(p, inGame, true);
    }
  } else {
    platformRows(chosen, inGame, false);
  }
  std::lock_guard lock(sLock);
  ImGui::TextDisabled("%s", portTr("Viewers type: !gift !rock !star !drain !bingo !cheer !leave !join. In battles only."));
  if (!sNotices.empty()) {
    ImGui::TextUnformatted(portTr("Lately:"));
    for (auto it = sNotices.rbegin(); it != sNotices.rend(); ++it) {
      ImGui::BulletText("%s", it->text().c_str());
    }
  }
}

// By saved value (above: YouTube after "Several at once", a later addition). ("Rumble.com", not
// "Rumble": that word is a controller's vibration in the menus' translations)
constexpr const char* kPlatformChoices[kSavedLast + 1] = {"Twitch",  "Kick", "Rumble.com", "Pomf.tv",
                                                          "Social Stream Ninja", "Several at once", "YouTube"};

struct Register {
  Register() {
    sOn = portSettingsDeclare("crowd_control", 0, 0, 1);
    sCooldown = portSettingsDeclare("crowd_cooldown", 20, 5, 120);
    sHarmful = portSettingsDeclare("crowd_harmful", 0, 0, 1);
    sPlatform = portSettingsDeclare("crowd_platform", kTwitch, kTwitch, kSavedLast);
    portSettingsAddToggle(kTab, "Chat drives the audience",
                          "In battles, viewers' commands in your stream's chat make the crowd throw items, give or "
                          "take a little Star Power, fill the Bingo cards, cheer, leave or come. Twitch's chat, or "
                          "another site's (Chat from, below).",
                          PORT_SETTING_CHANGES_PLAY, "crowd_control", "crowd control twitch chat stream viewers");
    portSettingsAddChoice(kTab, "Chat from",
                          "Where viewers' commands come from: one site's chat, or several sites' at once when you "
                          "stream to them all.",
                          0, "crowd_platform", kPlatformChoices, kSavedLast + 1,
                          "crowd control twitch kick rumble pomf feednom social stream ninja youtube multistream chat platform");
    portSettingsAddSlider(kTab, "Cooldown", "Seconds between chat commands; each viewer waits three times as long.",
                          0, "crowd_cooldown", 5, 120, "%d s", "crowd control rate limit");
    portSettingsAddToggle(kTab, "Allow the harmful ones",
                          "Lets chat use !rock, !drain and !leave, which hurt or cost you.",
                          PORT_SETTING_CHANGES_PLAY, "crowd_harmful", "crowd control rocks drain");
    portSettingsAddSection(kTab, "Chat", nullptr, 0, channelSection,
                           "crowd control twitch kick rumble pomf feednom social stream ninja youtube channel chat");
    portModHostAddDraw(frame, nullptr);
  }
} sRegister;

} // namespace
