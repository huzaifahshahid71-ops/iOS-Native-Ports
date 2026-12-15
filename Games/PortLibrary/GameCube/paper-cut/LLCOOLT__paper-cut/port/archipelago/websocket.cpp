// port/archipelago/websocket.h: WinHTTP's WebSocket on Windows; elsewhere
// RFC 6455 over a TCP socket, Mbed TLS for wss:// (ap_tls_socket.cpp).
#include "websocket.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <random>
#include <string>
#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <winhttp.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#endif

namespace port_ap {

namespace {

struct Url {
  bool secure = false;
  std::string host, path = "/";
  int port = 0;
};

bool parseUrl(const std::string& url, Url& out, std::string& error) {
  std::string rest = url;
  if (rest.rfind("wss://", 0) == 0) {
    out.secure = true;
    rest = rest.substr(6);
  } else if (rest.rfind("ws://", 0) == 0) {
    rest = rest.substr(5);
  } else {
    error = "not a ws:// or wss:// address";
    return false;
  }
  const size_t slash = rest.find('/');
  if (slash != std::string::npos) {
    out.path = rest.substr(slash);
    rest = rest.substr(0, slash);
  }
  out.port = out.secure ? 443 : 80;
  if (!rest.empty() && rest[0] == '[') {
    const size_t close = rest.find(']');
    if (close == std::string::npos) {
      error = "invalid IPv6 host";
      return false;
    }
    out.host = rest.substr(1, close - 1);
    if (close + 1 < rest.size()) {
      if (rest[close + 1] != ':') {
        error = "invalid port";
        return false;
      }
      const std::string p = rest.substr(close + 2);
      if (p.empty() || !std::all_of(p.begin(), p.end(), [](unsigned char c) { return std::isdigit(c); })) {
        error = "invalid port";
        return false;
      }
      out.port = std::atoi(p.c_str());
    }
  } else {
    const size_t colon = rest.rfind(':');
    if (colon != std::string::npos) {
      const std::string p = rest.substr(colon + 1);
      if (p.empty() || !std::all_of(p.begin(), p.end(), [](unsigned char c) { return std::isdigit(c); })) {
        error = "invalid port";
        return false;
      }
      out.port = std::atoi(p.c_str());
      rest = rest.substr(0, colon);
    }
    out.host = rest;
  }
  if (out.host.empty() || out.port < 1 || out.port > 65535) {
    error = "no host";
    return false;
  }
  for (unsigned char c : out.host) {
    if (c <= 0x20 || c == 0x7F) {
      error = "invalid host";
      return false;
    }
  }
  for (unsigned char c : out.path) {
    if (c <= 0x20 || c == 0x7F) {
      error = "invalid path";
      return false;
    }
  }
  return true;
}

#ifdef _WIN32

std::wstring wide(const std::string& s) {
  std::wstring w(s.size(), L'\0');
  const int n = MultiByteToWideChar(CP_UTF8, 0, s.data(), int(s.size()), w.data(), int(w.size()));
  w.resize(n > 0 ? n : 0);
  return w;
}

// a failed call's reason, in words for the common ones (the status line shows it)
std::string lastError(const std::string& what) {
  const DWORD e = GetLastError();
  const char* why = e == ERROR_WINHTTP_TIMEOUT                   ? "no answer in 10 s"
                    : e == ERROR_WINHTTP_CANNOT_CONNECT          ? "nothing answers at that address and port"
                    : e == ERROR_WINHTTP_NAME_NOT_RESOLVED       ? "the address's name isn't known"
                    : e == ERROR_WINHTTP_CONNECTION_ERROR        ? "the server closed the connection"
                    : e == ERROR_WINHTTP_SECURE_FAILURE          ? "the secure (wss://) handshake failed"
                    : e == ERROR_WINHTTP_INVALID_SERVER_RESPONSE ? "the server's answer isn't HTTP"
                                                                 : nullptr;
  return what + " failed (" + (why != nullptr ? std::string(why) + ", " : std::string()) + "WinHTTP error " +
         std::to_string(e) + ")";
}

// The connection's own handshake gets an answer in 10 s or fails: with no receive timeout (0, WinHTTP's
// "forever") a wss:// try against a plain ws:// server that waits for an HTTP request that never comes
// (the TLS hello isn't one) hung there, so an address typed without ws:// never reached its ws:// try and
// the status line said "connecting" for good. Once it's a WebSocket, a receive waits as long as the room is
// quiet (an Archipelago server sends nothing between events, and no pings).
constexpr DWORD kHandshakeMs = 10000;

class WinHttpSocket final : public WebSocket {
public:
  ~WinHttpSocket() override { close(); }

  bool connect(const std::string& url, std::string& error) override {
    Url u;
    if (!parseUrl(url, u, error)) {
      return false;
    }
    mSession = WinHttpOpen(L"PaperCut", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME,
                           WINHTTP_NO_PROXY_BYPASS, 0);
    if (!mSession) {
      error = lastError("WinHttpOpen");
      return false;
    }
    WinHttpSetTimeouts(mSession, kHandshakeMs, kHandshakeMs, kHandshakeMs, kHandshakeMs);
    mConnection = WinHttpConnect(mSession, wide(u.host).c_str(), INTERNET_PORT(u.port), 0);
    if (!mConnection) {
      error = lastError("connecting to " + u.host);
      return false;
    }
    HINTERNET request = WinHttpOpenRequest(mConnection, L"GET", wide(u.path).c_str(), nullptr, WINHTTP_NO_REFERER,
                                           WINHTTP_DEFAULT_ACCEPT_TYPES, u.secure ? WINHTTP_FLAG_SECURE : 0);
    if (!request) {
      error = lastError("WinHttpOpenRequest");
      return false;
    }
    if (!WinHttpSetOption(request, WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET, nullptr, 0) ||
        !WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, nullptr, 0, 0, 0) ||
        !WinHttpReceiveResponse(request, nullptr)) {
      error = lastError("connecting to " + u.host + ":" + std::to_string(u.port) + ": the request");
      WinHttpCloseHandle(request);
      return false;
    }
    DWORD status = 0, size = sizeof(status);
    WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                        &status, &size, WINHTTP_NO_HEADER_INDEX);
    if (status != 101) {
      error = "the server answered HTTP " + std::to_string(status) + ", not a WebSocket";
      WinHttpCloseHandle(request);
      return false;
    }
    DWORD forever = 0; // (a quiet room isn't a dead one: kHandshakeMs is the handshake's alone)
    WinHttpSetOption(request, WINHTTP_OPTION_RECEIVE_TIMEOUT, &forever, sizeof(forever)); // (the socket inherits it)
    {
      std::lock_guard lock(mSendLock); // (an interrupt() from another thread may look meanwhile)
      mSocket = WinHttpWebSocketCompleteUpgrade(request, 0);
      shutLocked(); // (an interrupt() that came while connecting)
    }
    WinHttpCloseHandle(request);
    if (!mSocket) {
      error = lastError("WinHttpWebSocketCompleteUpgrade");
      return false;
    }
    WinHttpSetOption(mSocket, WINHTTP_OPTION_RECEIVE_TIMEOUT, &forever, sizeof(forever)); // (and on it, where allowed)
    return true;
  }

  bool send(const std::string& text) override {
    std::lock_guard lock(mSendLock);
    const bool sent = mSocket && !mShut.load() &&
                      WinHttpWebSocketSend(mSocket, WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE,
                                           const_cast<char*>(text.data()), DWORD(text.size())) == NO_ERROR;
    shutLocked(); // (an interrupt() that came while this one sent: its close frame now)
    return sent;
  }

  bool receive(std::string& text) override {
    text.clear();
    std::vector<char> buf(64 * 1024);
    for (;;) {
      if (!mSocket) {
        return false;
      }
      DWORD read = 0;
      WINHTTP_WEB_SOCKET_BUFFER_TYPE type;
      if (WinHttpWebSocketReceive(mSocket, buf.data(), DWORD(buf.size()), &read, &type) != NO_ERROR) {
        return false;
      }
      if (type == WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE) {
        return false;
      }
      if (text.size() + read > (64u << 20)) {
        return false;
      }
      text.append(buf.data(), read);
      if (type == WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE || type == WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE) {
        return true;
      }
    }
  }

  // WinHttpWebSocketShutdown only sends the close frame (no wait for the server's, unlike
  // WinHttpWebSocketClose: up to the 10 s receive timeout on a dead network, on the game's thread); the
  // receive ends when the server's close comes or times out, on the connection's own thread. The handle
  // stays open for it: closed by the last user (close())
  //
  // Never waits (it runs on the game's thread: crowd control off, a channel changed): a send under way on
  // another thread (crowd chat's PONG, up to WinHTTP's 10 s send timeout on a dead network) keeps the lock,
  // and the close frame goes from that send's end instead (shutAsked), never cutting its frame. One asked
  // while connecting goes once the socket is there.
  void interrupt() override {
    mShutAsked.store(true);
    std::unique_lock lock(mSendLock, std::try_to_lock);
    if (lock.owns_lock()) {
      shutLocked();
    }
  }

  void close() override {
    if (mSocket) {
      if (!mShut.exchange(true)) { // (after interrupt(): the close frame went; no waiting for the answer)
        if (mShutAsked.load()) {
          WinHttpWebSocketShutdown(mSocket, WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, nullptr, 0);
        } else {
          WinHttpWebSocketClose(mSocket, WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, nullptr, 0);
        }
      }
      WinHttpCloseHandle(mSocket);
      mSocket = nullptr;
    }
    if (mConnection) {
      WinHttpCloseHandle(mConnection);
      mConnection = nullptr;
    }
    if (mSession) {
      WinHttpCloseHandle(mSession);
      mSession = nullptr;
    }
  }

private:
  // mSendLock held: the close frame, once, when interrupt() asked for it
  void shutLocked() {
    if (mShutAsked.load() && mSocket && !mShut.exchange(true)) {
      DWORD shortMs = 250;
      WinHttpSetOption(mSocket, WINHTTP_OPTION_SEND_TIMEOUT, &shortMs, sizeof(shortMs));
      WinHttpWebSocketShutdown(mSocket, WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, nullptr, 0);
    }
  }

  HINTERNET mSession = nullptr, mConnection = nullptr, mSocket = nullptr;
  std::atomic<bool> mShut{false};
  std::atomic<bool> mShutAsked{false};
  std::mutex mSendLock;
};

#else

class PlainSocket final : public WebSocket {
public:
  ~PlainSocket() override { close(); }

  bool connect(const std::string& url, std::string& error) override {
    Url u;
    if (!parseUrl(url, u, error)) {
      return false;
    }
    if (u.secure) {
      error = "wss:// isn't supported on this platform yet";
      return false;
    }
    addrinfo hints{};
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* res = nullptr;
    if (getaddrinfo(u.host.c_str(), std::to_string(u.port).c_str(), &hints, &res) != 0 || res == nullptr) {
      error = "can't find " + u.host;
      return false;
    }
    for (addrinfo* a = res; a != nullptr; a = a->ai_next) {
      const int fd = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
      if (fd < 0) continue;
      const int flags = fcntl(fd, F_GETFL, 0);
      fcntl(fd, F_SETFL, flags | O_NONBLOCK);
      int ok = ::connect(fd, a->ai_addr, a->ai_addrlen) == 0 ? 1 : 0;
      if (!ok && errno == EINPROGRESS) {
        struct pollfd pfd = {fd, POLLOUT, 0};
        if (::poll(&pfd, 1, 10000) > 0 && !(pfd.revents & (POLLERR | POLLHUP | POLLNVAL))) {
          int soError = 0;
          socklen_t len = sizeof(soError);
          ok = getsockopt(fd, SOL_SOCKET, SO_ERROR, &soError, &len) == 0 && soError == 0 ? 1 : 0;
        }
      }
      if (ok) {
        fcntl(fd, F_SETFL, flags & ~O_NONBLOCK);
        mFd = fd;
        break;
      }
      ::close(fd);
    }
    freeaddrinfo(res);
    if (mFd < 0) {
      error = "can't connect to " + u.host + ":" + std::to_string(u.port);
      return false;
    }
    // the upgrade (RFC 6455 4.1); the server's key isn't checked. Its answer comes in 10 s or the try
    // fails (a server that never answers isn't "connecting" for good); after it, a receive waits as long
    // as the room is quiet
    timeval handshake = {10, 0}, sendTo = {5, 0}, forever = {0, 0};
    setsockopt(mFd, SOL_SOCKET, SO_RCVTIMEO, &handshake, sizeof(handshake));
    setsockopt(mFd, SOL_SOCKET, SO_SNDTIMEO, &sendTo, sizeof(sendTo));
    unsigned char key[16];
    std::random_device rd;
    for (unsigned char& k : key) {
      k = static_cast<unsigned char>(rd());
    }
    const std::string hostHdr = u.host.find(':') != std::string::npos ? "[" + u.host + "]" : u.host;
    const std::string request = "GET " + u.path + " HTTP/1.1\r\nHost: " + hostHdr + ":" + std::to_string(u.port) +
                                "\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: " +
                                base64(key, sizeof(key)) + "\r\nSec-WebSocket-Version: 13\r\n\r\n";
    if (!writeAll(request.data(), request.size())) {
      error = "the request failed";
      return false;
    }
    std::string head;
    char c;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(10);
    while (head.size() < 8192 && head.find("\r\n\r\n") == std::string::npos) {
      if (std::chrono::steady_clock::now() >= deadline || ::recv(mFd, &c, 1, 0) != 1) {
        error = "no answer";
        return false;
      }
      head += c;
    }
    if (head.compare(0, 12, "HTTP/1.1 101") != 0) {
      error = "the server answered " + head.substr(0, head.find('\r')) + ", not a WebSocket";
      return false;
    }
    setsockopt(mFd, SOL_SOCKET, SO_RCVTIMEO, &forever, sizeof(forever));
    return true;
  }

  bool send(const std::string& text) override { return sendFrame(0x1, text.data(), text.size()); }

  bool receive(std::string& text) override {
    text.clear();
    for (;;) {
      unsigned char h[2];
      if (!readAll(h, 2)) {
        return false;
      }
      const int op = h[0] & 0x0F;
      const bool fin = (h[0] & 0x80) != 0;
      uint64_t len = h[1] & 0x7F;
      if (len == 126) {
        unsigned char e[2];
        if (!readAll(e, 2)) return false;
        len = (uint64_t(e[0]) << 8) | e[1];
      } else if (len == 127) {
        unsigned char e[8];
        if (!readAll(e, 8)) return false;
        len = 0;
        for (unsigned char b : e) len = (len << 8) | b;
      }
      if (len > (64u << 20)) {
        return false;
      }
      unsigned char mask[4] = {};
      const bool masked = (h[1] & 0x80) != 0;
      if (masked && !readAll(mask, 4)) {
        return false;
      }
      std::string payload(size_t(len), '\0');
      if (len && !readAll(payload.data(), payload.size())) {
        return false;
      }
      if (masked) {
        for (size_t i = 0; i < payload.size(); i++) payload[i] ^= mask[i & 3];
      }
      if (op == 0x8) { // close
        return false;
      }
      if (op == 0x9) { // ping
        sendFrame(0xA, payload.data(), payload.size());
        continue;
      }
      if (op == 0xA) {
        continue;
      }
      if (text.size() + payload.size() > (64u << 20)) {
        return false;
      }
      text += payload;
      if (fin) {
        return true;
      }
    }
  }

  // shutdown() only: it wakes a recv() in progress at once, and the fd stays this socket's (a ::close here
  // would free its number for the next connection's socket while the reader still reads mFd: it would read
  // the new connection's bytes). Freed by the last user (close())
  void interrupt() override {
    const int fd = mFd.load();
    if (fd >= 0) {
      ::shutdown(fd, SHUT_RDWR);
    }
  }

  void close() override {
    const int fd = mFd.exchange(-1);
    if (fd >= 0) {
      ::shutdown(fd, SHUT_RDWR);
      ::close(fd);
    }
  }

private:
  static std::string base64(const unsigned char* p, size_t n) {
    static const char* k = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    for (size_t i = 0; i < n; i += 3) {
      const uint32_t v = (uint32_t(p[i]) << 16) | (i + 1 < n ? uint32_t(p[i + 1]) << 8 : 0) | (i + 2 < n ? p[i + 2] : 0);
      out += k[(v >> 18) & 63];
      out += k[(v >> 12) & 63];
      out += i + 1 < n ? k[(v >> 6) & 63] : '=';
      out += i + 2 < n ? k[v & 63] : '=';
    }
    return out;
  }
  bool writeAll(const void* data, size_t n) {
    const char* p = static_cast<const char*>(data);
    while (n) {
#ifdef MSG_NOSIGNAL
      const ssize_t w = ::send(mFd, p, n, MSG_NOSIGNAL); /* EPIPE, not SIGPIPE */
#else
      const ssize_t w = ::send(mFd, p, n, 0);
#endif
      if (w <= 0) return false;
      p += w;
      n -= size_t(w);
    }
    return true;
  }
  bool readAll(void* data, size_t n) {
    char* p = static_cast<char*>(data);
    while (n) {
      const ssize_t r = ::recv(mFd, p, n, 0);
      if (r <= 0) return false;
      p += r;
      n -= size_t(r);
    }
    return true;
  }
  // a client's frames are masked (RFC 6455 5.3)
  bool sendFrame(int op, const char* data, size_t n) {
    std::lock_guard lock(mSendLock);
    std::vector<unsigned char> f;
    f.push_back(static_cast<unsigned char>(0x80 | op));
    if (n < 126) {
      f.push_back(static_cast<unsigned char>(0x80 | n));
    } else if (n < 65536) {
      f.insert(f.end(), {0x80 | 126, static_cast<unsigned char>(n >> 8), static_cast<unsigned char>(n)});
    } else {
      f.push_back(0x80 | 127);
      for (int i = 7; i >= 0; i--) f.push_back(static_cast<unsigned char>(uint64_t(n) >> (i * 8)));
    }
    unsigned char mask[4];
    std::random_device rd;
    for (unsigned char& m : mask) m = static_cast<unsigned char>(rd());
    f.insert(f.end(), mask, mask + 4);
    for (size_t i = 0; i < n; i++) f.push_back(static_cast<unsigned char>(data[i] ^ mask[i & 3]));
    return mFd >= 0 && writeAll(f.data(), f.size());
  }

  std::atomic<int> mFd{-1};
  std::mutex mSendLock;
};

#endif

} // namespace

// Mbed TLS's socket (ap_tls_socket.cpp) wherever it's built, but on Windows, where WinHTTP (the
// system's proxy and certificates) stays the one unless $TTYD_AP_SOCKET is "mbedtls" (tests)
std::unique_ptr<WebSocket> WebSocket::create() {
#ifdef _WIN32
  const char* pick = getenv("TTYD_AP_SOCKET");
  if (pick != nullptr && strcmp(pick, "mbedtls") == 0) {
    if (std::unique_ptr<WebSocket> s = createTls()) return s;
  }
  return std::make_unique<WinHttpSocket>();
#else
  if (std::unique_ptr<WebSocket> s = createTls()) return s;
  return std::make_unique<PlainSocket>();
#endif
}

bool WebSocket::secureSupported() {
#ifdef _WIN32
  return true;
#else
  return createTls() != nullptr;
#endif
}

} // namespace port_ap
