#pragma once
// "Send to another device" (docs/wifi-receive.md "Send to another device"; ROADMAP 0.0.6, owner 2026-12-06): the in-app
// sender. On a phone / tablet / desktop with a camera, the data page's Send page reads the QR code another OpenD2K shows
// on its "Receive files over Wi-Fi" page (or the address typed from it) and sends this device's own, already unpacked
// game data folder, cutscenes and saves to it over the local network, with the receive page's protocol
// (platform/wifi_receive.hpp: same token, file types and limits; data folder files through the data endpoints).
//
// Security: only an http:// address with a private-range IPv4 literal (10/8, 172.16/12, 192.168/16) and the receive
// page's path + one-time token is accepted (parseReceiveUrl); no host names (no DNS), nothing else is ever contacted.
// The receiver must answer GET <token>/hello as OpenD2K before anything is sent.
//
// Platform-neutral: no SDL, no game rules (tested by game_test: testWifiSend, and --wifi-receive-selftest end to end).

#include <atomic>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

namespace d2k::platform::wifi {

// A checked receive address.
struct ReceiveTarget {
    std::string ip;          // a private-range IPv4 literal
    std::uint16_t port = 80;
    std::string token;       // the receive page's one-time token (lower case)
    std::string url() const;      // "http://<ip>:<port>/t/<token>/"
    std::string display() const;  // "<ip>:<port>"
};

// Checks a scanned or typed receive address: [http://]<IPv4>[:<port>]/t/<token>[/]. The IPv4 must be a private-range
// literal (10/8, 172.16/12, 192.168/16; 127/8 only with `allowLoopback`, for the self-test) written in plain decimal
// (no leading zeros); the token 6..32 characters of makeToken's alphabet (typed capitals are lowered). Refused: any other
// scheme (https, ftp, ...), host names, user info ('@'), IPv6, public / link-local / carrier-NAT / multicast addresses,
// port 0, any other path, a query or fragment, spaces or control characters. `why` = a short English reason.
bool parseReceiveUrl(std::string_view text, ReceiveTarget& out, std::string& why, bool allowLoopback = false);

enum class SendKind { Save, Movie, DataFile };

struct SendItem {
    std::string path;  // the local file (UTF-8)
    std::string name;  // Save / Movie: the upload's file name; DataFile: its path inside the data folder ("bin/X.BIN")
    SendKind kind = SendKind::DataFile;
    std::uint64_t bytes = 0;
};

struct SendPlan {
    std::vector<SendItem> items;  // saves, then cutscenes, then the data folder's files
    int saves = 0, movies = 0, dataFiles = 0;
    std::uint64_t saveBytes = 0, movieBytes = 0, dataBytes = 0;
    int skipped = 0;  // data folder files that are not game data (sanitizeDataPath refuses them) or too large
};

// What to send: `saveFiles` (the used save slot files), the cutscenes (*.VQA) of `movieDirs` that the data folder does
// not already hold (by name, any case), and every file of `dataDir` (recursively, no symbolic links followed) that
// sanitizeDataPath accepts and kMaxDataFileBytes allows.
SendPlan planSend(const std::string& dataDir, const std::vector<std::string>& movieDirs, const std::vector<std::string>& saveFiles);

struct SendProgress {
    enum State { Idle, Connecting, Sending, WaitingDevice, Done, Failed, Cancelled };
    State state = Idle;
    int index = 0, count = 0;  // the item being sent (0-based) of all
    std::uint64_t bytesDone = 0, bytesTotal = 0;
    std::string current;     // the item's name
    std::string message;     // Done / Failed: English text (the page translates it); may end with ": <detail>"
    std::string detail;      // the detail of `message` (the receiver's own message, already in its language)
    std::vector<std::string> problems;  // items that were refused (a save with all slots used...), "NAME: why"
    int sent = 0;            // items the receiver accepted
    bool dataInstalled = false;  // the receiver took the data folder
};

class Sender {
public:
    struct Options {
        bool data = true, movies = true, saves = true;
        std::function<void(const std::string&)> log;  // called from the sender thread
        int pollMs = 300;          // the receiver's status while it handles a file
        int deviceTimeoutS = 900;  // how long the receiver may take for one file (an installer unpack is not sent, but a
                                   // busy receiver - another phone's upload - is waited for this long)
    };
    Sender() = default;
    ~Sender();  // cancels and joins
    Sender(const Sender&) = delete;
    Sender& operator=(const Sender&) = delete;

    void start(const ReceiveTarget& target, SendPlan plan, const Options& opt);
    void cancel() { cancel_ = true; }
    bool running() const { return thread_.joinable() && !finished_; }
    bool finished() const { return finished_; }
    SendProgress progress() const;

private:
    void run();
    ReceiveTarget target_;
    SendPlan plan_;
    Options opt_;
    std::thread thread_;
    std::atomic<bool> cancel_{false}, finished_{false};
    std::atomic<std::uint64_t> bytesDone_{0};
    mutable std::mutex mutex_;
    SendProgress progress_;
};

// The loopback part of --wifi-receive-selftest: a receiver on 127.0.0.1 with a data staging folder, a small data
// folder + a cutscene + a save sent with Sender, the main thread's part simulated. Returns the failures.
int runSendSelfTest();

}  // namespace d2k::platform::wifi
