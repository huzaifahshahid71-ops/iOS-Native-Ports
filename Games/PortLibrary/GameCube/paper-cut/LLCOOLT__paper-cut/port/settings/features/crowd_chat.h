// Where Crowd Control's chat comes from (crowd_control.cpp, port/include/port/crowd.h): one
// platform's chat behind one small interface, read by crowd_control.cpp's chat threads (one per
// platform: several at once merge into the one audience).
//   Twitch  a channel's chat as a guest (IRC over a WebSocket, a "justinfan" name)
//   Kick    a channel's public chat as a guest: its chatroom's number from Kick's public channel
//           page, then the chatroom's public Pusher channel over a WebSocket (no login)
//   Rumble  the streamer's own Live Stream API address (it holds their key), polled over HTTPS
//   Pomf.tv a channel's chat as the site's own guests read it (its chat WebSocket, "Guest")
//   Social Stream Ninja  the streamer's own session (its ID is a secret) on Social Stream Ninja's
//           documented WebSocket API, channel 4: whatever sites the streamer gathers there
//           (Feednom sends its chat there itself)
//   YouTube a live stream's chat through Google's YouTube Data API (liveChatMessages.list), with
//           the streamer's own API key (a secret): the stream found from a video's address, an
//           @handle or a channel ID, then its chat polled at the rate the key's quota allows
// None of them logs in or sends anything to the chat.
//
// Tests: $TTYD_CROWD_FAKE=<file> (or $TTYD_CROWD_FAKE_<PLATFORM>, e.g. TTYD_CROWD_FAKE_KICK, for
// one platform's when several read at once): no network; the platform's own reading code is fed
// a recording (tests/port/chat/*.txt, described in crowd_chat.cpp) through a fake WebSocket and a
// fake HTTPS fetch, and what it would send is logged ("[crowd] fake sent: ...").
// $TTYD_CROWD_SERVER=ws://127.0.0.1:PORT: the WebSockets go to a local stand-in chat server instead
// (tools/port/chat_standin_server.py) through the real socket code: joins, pings, drops and
// reconnects as a real server would make them.
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace port_crowd {

enum Platform { kTwitch, kKick, kRumble, kPomf, kSsn, kYoutube, kPlatforms };

// The platform's name in the log and in $TTYD_CROWD_*_<PLATFORM> (upper case there)
const char* platformId(int platform);

struct ChatMessage {
  std::string user;
  std::string text;
};

// One platform's chat. connect, read and disconnect are called by one thread (the chat's);
// interrupt from any other.
class ChatSource {
public:
  virtual ~ChatSource() = default;
  // Blocking: connected (joined, subscribed: chat comes from now on); false and why (in the
  // menu language, never with a secret in it)
  virtual bool connect(std::string& error) = 0;
  // Blocking: the next chat messages into out (none on a quiet poll); false once the chat is
  // gone, and why ("" when interrupted)
  virtual bool read(std::vector<ChatMessage>& out, std::string& error) = 0;
  // From another thread: a connect or read in progress ends soon, without waiting
  virtual void interrupt() = 0;
  // The chat's thread, done with it: closes what is open
  virtual void disconnect() = 0;

  // The status line (crowd_control.cpp's page shows the newest): set by the chat's thread
  std::function<void(const std::string&)> say;
};

// platform's chat at where: Twitch's, Kick's or Pomf.tv's channel name (Kick's chatroom number
// too), Rumble's API address, Social Stream Ninja's session ID or YouTube's "<API key>
// <stream>" (the two on separate lines)
// (checked: an error status, not a crash, for one that isn't)
std::unique_ptr<ChatSource> makeChatSource(int platform, const std::string& where);

// The channel, address or session as the player typed it, as its platform takes it ("" for none)
std::string cleanWhere(int platform, const std::string& typed);

// Whether a typed Rumble address looks like a Live Stream API one (the page says when not)
bool rumbleAddress(const std::string& url);

// A YouTube API key as typed or pasted, as the API takes it ("" for none)
std::string cleanYoutubeKey(const std::string& typed);

// Whether a typed YouTube stream is one Paper Cut can find: a video's address or ID, an @handle
// (or its youtube.com/@ address) or a channel ID (or its youtube.com/channel/ address)
bool youtubeStream(const std::string& typed);

// The chat's threads ask whether a battle with an audience is on (a recording's "@battle")
bool chatInBattle();

} // namespace port_crowd
