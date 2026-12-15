// "Send to another device": the in-app sender (platform/wifi_send.hpp, docs/wifi-receive.md).

#include "platform/wifi_send.hpp"

#include "platform/safe_fs.hpp"
#include "platform/wifi_receive.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
#include <system_error>

namespace d2k::platform::wifi {

namespace fs = std::filesystem;

namespace {

char lower(char c) { return (c >= 'A' && c <= 'Z') ? char(c - 'A' + 'a') : c; }

std::string upper(std::string s) {
    for (char& c : s) c = (c >= 'a' && c <= 'z') ? char(c - 'a' + 'A') : c;
    return s;
}

bool startsWithNoCase(std::string_view s, std::string_view p) {
    if (s.size() < p.size()) return false;
    for (std::size_t i = 0; i < p.size(); ++i)
        if (lower(s[i]) != lower(p[i])) return false;
    return true;
}

// A decimal number 0..max without leading zeros (so "010" is never read as octal 8 by anyone).
bool decimal(std::string_view s, unsigned max, unsigned& v) {
    if (s.empty() || s.size() > 5 || (s.size() > 1 && s[0] == '0')) return false;
    v = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
        v = v * 10 + unsigned(c - '0');
    }
    return v <= max;
}

// A string / number field of a flat JSON object (the receiver's own small answers).
std::string jsonString(const std::string& body, const char* key) {
    const std::string k = std::string("\"") + key + "\":\"";
    std::size_t at = body.find(k);
    if (at == std::string::npos) return {};
    std::string out;
    for (at += k.size(); at < body.size() && body[at] != '"'; ++at) {
        char c = body[at];
        if (c != '\\' || at + 1 >= body.size()) {
            out += c;
            continue;
        }
        c = body[++at];
        switch (c) {
        case 'n': out += '\n'; break;
        case 't': out += '\t'; break;
        case 'r': out += '\r'; break;
        case 'u': {
            if (at + 4 >= body.size()) return out;
            const unsigned cp = unsigned(std::strtoul(body.substr(at + 1, 4).c_str(), nullptr, 16));
            at += 4;
            if (cp < 0x80) out += char(cp);
            else if (cp < 0x800) out += char(0xC0 | (cp >> 6)), out += char(0x80 | (cp & 0x3F));
            else out += char(0xE0 | (cp >> 12)), out += char(0x80 | ((cp >> 6) & 0x3F)), out += char(0x80 | (cp & 0x3F));
            break;
        }
        default: out += c;
        }
    }
    return out;
}

long long jsonInt(const std::string& body, const char* key) {
    const std::string k = std::string("\"") + key + "\":";
    const std::size_t at = body.find(k);
    if (at == std::string::npos) return -1;
    return std::atoll(body.c_str() + at + k.size());
}

bool isVqa(const fs::path& p) { return upper(safefs::toUtf8(p.extension())) == ".VQA"; }

}  // namespace

// ---------------------------------------------------------------- the address

std::string ReceiveTarget::url() const { return "http://" + ip + ":" + std::to_string(port) + "/t/" + token + "/"; }
std::string ReceiveTarget::display() const { return ip + ":" + std::to_string(port); }

bool parseReceiveUrl(std::string_view text, ReceiveTarget& out, std::string& why, bool allowLoopback) {
    out = ReceiveTarget{};
    while (!text.empty() && (text.front() == ' ' || text.front() == '\t' || text.front() == '\r' || text.front() == '\n'))
        text.remove_prefix(1);
    while (!text.empty() && (text.back() == ' ' || text.back() == '\t' || text.back() == '\r' || text.back() == '\n'))
        text.remove_suffix(1);
    if (text.empty()) return why = "empty", false;
    if (text.size() > 200) return why = "too long", false;
    for (char c : text)
        if (static_cast<unsigned char>(c) <= 0x20 || static_cast<unsigned char>(c) >= 0x7F) return why = "space or control character", false;
    if (startsWithNoCase(text, "http://")) text.remove_prefix(7);
    if (text.find("://") != std::string_view::npos) return why = "only http:// addresses of the receive page", false;
    if (text.find_first_of("?#") != std::string_view::npos) return why = "a query or fragment", false;
    const std::size_t slash = text.find('/');
    if (slash == std::string_view::npos) return why = "no token (the address ends with /t/<code>/)", false;
    const std::string_view authority = text.substr(0, slash), path = text.substr(slash);
    if (authority.find('@') != std::string_view::npos) return why = "user info", false;
    if (authority.find('[') != std::string_view::npos) return why = "IPv6", false;
    std::string_view host = authority;
    unsigned port = 80;
    if (const std::size_t colon = authority.find(':'); colon != std::string_view::npos) {
        host = authority.substr(0, colon);
        if (!decimal(authority.substr(colon + 1), 65535, port) || port == 0) return why = "bad port", false;
    }
    // A dotted-quad IPv4 literal: a host name would need DNS, which could answer with any address.
    unsigned o[4] = {};
    std::string_view h = host;
    for (int i = 0; i < 4; ++i) {
        const std::size_t dot = h.find('.');
        if ((i < 3) == (dot == std::string_view::npos)) return why = "not an IPv4 address of the local network", false;
        if (!decimal(h.substr(0, dot), 255, o[i])) return why = "not an IPv4 address of the local network", false;
        h = dot == std::string_view::npos ? std::string_view() : h.substr(dot + 1);
    }
    const bool privateRange = o[0] == 10 || (o[0] == 172 && o[1] >= 16 && o[1] <= 31) || (o[0] == 192 && o[1] == 168);
    const bool loopback = o[0] == 127;
    if (!privateRange && !(allowLoopback && loopback)) return why = "not a local network address", false;
    if (o[3] == 0 || o[3] == 255) return why = "a network or broadcast address", false;
    // The path: /t/<token> or /t/<token>/.
    if (!path.starts_with("/t/")) return why = "not the receive page's path", false;
    std::string_view tok = path.substr(3);
    if (!tok.empty() && tok.back() == '/') tok.remove_suffix(1);
    if (tok.size() < 6 || tok.size() > 32) return why = "bad token", false;
    std::string token;
    for (char c : tok) {
        c = lower(c);
        if (!((c >= 'a' && c <= 'z') || (c >= '2' && c <= '9')) || c == 'o' || c == 'l' || c == 'i') return why = "bad token", false;
        token += c;
    }
    out.ip = std::to_string(o[0]) + "." + std::to_string(o[1]) + "." + std::to_string(o[2]) + "." + std::to_string(o[3]);
    out.port = static_cast<std::uint16_t>(port);
    out.token = token;
    why.clear();
    return true;
}

// ---------------------------------------------------------------- what to send

SendPlan planSend(const std::string& dataDir, const std::vector<std::string>& movieDirs, const std::vector<std::string>& saveFiles) {
    SendPlan plan;
    std::error_code ec;
    for (const std::string& f : saveFiles) {
        const fs::path p = safefs::u8(f);
        const auto size = fs::file_size(p, ec);
        const std::string name = sanitizeFileName(safefs::toUtf8(p.filename()));
        if (ec || size == 0 || name.empty() || kindOf(name) != FileKind::Save) continue;
        plan.items.push_back({f, name, SendKind::Save, size});
        ++plan.saves;
        plan.saveBytes += size;
    }
    std::vector<SendItem> data;
    std::set<std::string> dataNames;  // upper-case base names of the data folder's files (cutscenes it already holds)
    if (!dataDir.empty() && fs::is_directory(safefs::u8(dataDir), ec)) {
        const fs::path root = safefs::u8(dataDir);
        for (fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end; !ec && it != end;
             it.increment(ec)) {
            if (!it->is_regular_file(ec) || it->is_symlink(ec)) continue;
            const std::string rel = safefs::toUtf8(it->path().lexically_relative(root));
            const std::string safe = sanitizeDataPath(rel);
            const auto size = it->file_size(ec);
            if (safe.empty() || ec || size > kMaxDataFileBytes) {
                ++plan.skipped;
                ec.clear();
                continue;
            }
            data.push_back({safefs::toUtf8(it->path()), safe, SendKind::DataFile, size});
            dataNames.insert(upper(safefs::toUtf8(it->path().filename())));
        }
        ec.clear();
        // Small, fixed order (and the big DATA.R16 etc. not last): by path.
        std::sort(data.begin(), data.end(), [](const SendItem& a, const SendItem& b) { return a.name < b.name; });
        if (int(data.size()) > kMaxDataFiles) data.clear();
    }
    std::set<std::string> movieNames;
    for (const std::string& d : movieDirs) {
        if (d.empty()) continue;
        for (fs::directory_iterator it(safefs::u8(d), ec), end; !ec && it != end; it.increment(ec)) {
            if (!it->is_regular_file(ec) || !isVqa(it->path())) continue;
            const std::string name = sanitizeFileName(safefs::toUtf8(it->path().filename()));
            const std::string key = upper(name);
            const auto size = it->file_size(ec);
            if (name.empty() || ec || size == 0 || dataNames.count(key) || !movieNames.insert(key).second) {
                ec.clear();
                continue;
            }
            plan.items.push_back({safefs::toUtf8(it->path()), name, SendKind::Movie, size});
            ++plan.movies;
            plan.movieBytes += size;
        }
        ec.clear();
    }
    for (SendItem& i : data) {
        plan.dataBytes += i.bytes;
        ++plan.dataFiles;
        plan.items.push_back(std::move(i));
    }
    return plan;
}

// ---------------------------------------------------------------- the sender

Sender::~Sender() {
    cancel_ = true;
    if (thread_.joinable()) thread_.join();
}

void Sender::start(const ReceiveTarget& target, SendPlan plan, const Options& opt) {
    cancel_ = true;
    if (thread_.joinable()) thread_.join();
    target_ = target;
    plan_ = std::move(plan);
    opt_ = opt;
    cancel_ = false;
    finished_ = false;
    bytesDone_ = 0;
    {
        std::lock_guard lock(mutex_);
        progress_ = SendProgress{};
        progress_.state = SendProgress::Connecting;
    }
    thread_ = std::thread([this] {
        run();
        finished_ = true;
    });
}

SendProgress Sender::progress() const {
    std::lock_guard lock(mutex_);
    SendProgress p = progress_;
    p.bytesDone = std::min(bytesDone_.load(), p.bytesTotal);
    return p;
}

void Sender::run() {
    using P = SendProgress;
    auto log = [&](const std::string& m) {
        if (opt_.log) opt_.log("Wi-Fi send: " + m);
    };
    auto finish = [&](P::State st, const std::string& message, const std::string& detail = {}) {
        std::lock_guard lock(mutex_);
        progress_.state = cancel_ && st != P::Done ? P::Cancelled : st;
        progress_.message = progress_.state == P::Cancelled ? "Cancelled" : message;
        progress_.detail = progress_.state == P::Cancelled ? std::string() : detail;
        log(progress_.message + (detail.empty() ? "" : ": " + detail));
    };
    auto problem = [&](const std::string& p) {
        std::lock_guard lock(mutex_);
        progress_.problems.push_back(p);
        log("refused: " + p);
    };
    const std::string base = "/t/" + target_.token + "/";
    auto sleepMs = [&](int ms) {
        for (int t = 0; t < ms && !cancel_; t += 50) std::this_thread::sleep_for(std::chrono::milliseconds(50));
    };
    const auto deadlineFor = [&] { return std::chrono::steady_clock::now() + std::chrono::seconds(opt_.deviceTimeoutS); };

    std::vector<const SendItem*> items;
    std::uint64_t total = 0;
    for (const SendItem& i : plan_.items) {
        const bool want = i.kind == SendKind::Save ? opt_.saves : i.kind == SendKind::Movie ? opt_.movies : opt_.data;
        if (want) items.push_back(&i), total += i.bytes;
    }

    // 1. Is it an OpenD2K receive page?
    log("connecting to " + target_.display());
    HttpReply r = httpRequest(target_.ip, target_.port, "GET", base + "hello", 0, {}, &cancel_, 10);
    if (cancel_) return finish(P::Cancelled, "Cancelled");
    if (r.status == 0) return finish(P::Failed, "Could not reach the other device. Check that both are on the same Wi-Fi", r.error);
    if (r.status == 404) return finish(P::Failed, "This code has expired: open the Wi-Fi page on the other device again");
    if (r.status != 200 || jsonString(r.body, "app") != "OpenD2K") return finish(P::Failed, "That address is not an OpenD2K receive page");
    if (r.body.find("\"data\":true") == std::string::npos) {
        const auto n = std::count_if(items.begin(), items.end(), [](const SendItem* i) { return i->kind == SendKind::DataFile; });
        if (n) {
            problem("Game data: the other device cannot receive a data folder (update OpenD2K there)");
            items.erase(std::remove_if(items.begin(), items.end(), [](const SendItem* i) { return i->kind == SendKind::DataFile; }), items.end());
            total = 0;
            for (const SendItem* i : items) total += i->bytes;
        }
    }
    {
        std::lock_guard lock(mutex_);
        progress_.state = P::Sending;
        progress_.count = int(items.size());
        progress_.bytesTotal = total;
    }

    // The receiver's status until it has handled upload `id`: 0 ok, 1 refused (`msg`), 2 lost, 3 expired, 4 timeout.
    auto waitDevice = [&](long long id, std::string& msg) {
        {
            std::lock_guard lock(mutex_);
            progress_.state = P::WaitingDevice;
        }
        const auto deadline = deadlineFor();
        int misses = 0, result = 4;
        while (!cancel_ && std::chrono::steady_clock::now() < deadline) {
            sleepMs(opt_.pollMs);
            const HttpReply st = httpRequest(target_.ip, target_.port, "GET", base + "status", 0, {}, &cancel_, 10);
            if (st.status == 404) {
                result = 3;
                break;
            }
            if (st.status != 200) {
                if (++misses > 20) {
                    result = 2;
                    break;
                }
                continue;
            }
            misses = 0;
            if (jsonInt(st.body, "id") != id) continue;
            const std::string state = jsonString(st.body, "state");
            if (state == "done" || state == "error") {
                msg = jsonString(st.body, "msg");
                result = state == "done" ? 0 : 1;
                break;
            }
        }
        std::lock_guard lock(mutex_);
        progress_.state = P::Sending;
        return result;
    };
    // A request repeated while the receiver is busy (409: it handles another file / another phone's upload).
    auto whileBusy = [&](const std::function<HttpReply()>& fn) {
        const auto deadline = deadlineFor();
        HttpReply rr = fn();
        while (rr.status == 409 && !cancel_ && std::chrono::steady_clock::now() < deadline) {
            sleepMs(1000);
            rr = fn();
        }
        return rr;
    };

    bool dataBegun = false;
    int sent = 0;
    for (std::size_t n = 0; n < items.size(); ++n) {
        if (cancel_) return finish(P::Cancelled, "Cancelled");
        const SendItem& item = *items[n];
        const bool isData = item.kind == SendKind::DataFile;
        {
            std::lock_guard lock(mutex_);
            progress_.index = int(n);
            progress_.current = item.name;
        }
        if (isData && !dataBegun) {
            r = whileBusy([&] { return httpRequest(target_.ip, target_.port, "POST", base + "data-begin", 0, {}, &cancel_, 30); });
            if (cancel_) return finish(P::Cancelled, "Cancelled");
            if (r.status == 404) return finish(P::Failed, "This code has expired: open the Wi-Fi page on the other device again");
            if (r.status != 200 || r.body.find("\"ok\":true") == std::string::npos)
                return finish(P::Failed, "The other device could not start receiving the game data", r.error.empty() ? std::to_string(r.status) : r.error);
            dataBegun = true;
            log("data folder: " + std::to_string(plan_.dataFiles) + " files");
        }
        const std::uint64_t before = bytesDone_;
        const std::string target = base + (isData ? "data?path=" : "upload?name=") + urlEncode(item.name);
        bool readFailed = false;
        r = whileBusy([&] {
            bytesDone_ = before;
            std::ifstream in(safefs::u8(item.path), std::ios::binary);
            if (!in) {
                readFailed = true;
                return HttpReply{};
            }
            return httpRequest(target_.ip, target_.port, "PUT", target, item.bytes, [&](char* dst, std::size_t want) -> std::size_t {
                in.read(dst, std::streamsize(want));
                const auto got = std::size_t(in.gcount());
                bytesDone_ += got;
                return got;
            }, &cancel_, 60);
        });
        bytesDone_ = before + item.bytes;
        if (cancel_) return finish(P::Cancelled, "Cancelled");
        if (readFailed || (r.status == 0 && r.error == "cannot read the file")) {
            if (isData) return finish(P::Failed, "Could not read a game data file", item.name);
            problem(item.name + ": cannot read the file");
            continue;
        }
        if (r.status == 0) return finish(P::Failed, "Connection lost", r.error);
        if (r.status == 404) return finish(P::Failed, "This code has expired: open the Wi-Fi page on the other device again");
        if (r.status == 507) return finish(P::Failed, "Not enough free space on the other device", jsonString(r.body, "message"));
        if (r.status == 409) return finish(P::Failed, "The other device is busy, try again in a moment");
        if (r.status != 200) {
            const std::string msg = jsonString(r.body, "message");
            if (isData) return finish(P::Failed, "The other device refused a game data file", item.name + (msg.empty() ? "" : ": " + msg));
            problem(item.name + ": " + (msg.empty() ? "HTTP " + std::to_string(r.status) : msg));
            continue;
        }
        if (isData) {
            ++sent;
        } else {
            std::string msg;
            const int w = waitDevice(jsonInt(r.body, "id"), msg);
            if (cancel_) return finish(P::Cancelled, "Cancelled");
            if (w == 3) return finish(P::Failed, "This code has expired: open the Wi-Fi page on the other device again");
            if (w == 2) return finish(P::Failed, "Connection lost");
            if (w == 4) return finish(P::Failed, "The other device did not answer in time");
            if (w == 1) problem(item.name + ": " + msg);
            else ++sent;
        }
        std::lock_guard lock(mutex_);
        progress_.sent = sent;
    }
    if (dataBegun) {
        {
            std::lock_guard lock(mutex_);
            progress_.current = "Dune 2000/data";
        }
        r = whileBusy([&] { return httpRequest(target_.ip, target_.port, "POST", base + "data-done", 0, {}, &cancel_, 30); });
        if (cancel_) return finish(P::Cancelled, "Cancelled");
        if (r.status == 404) return finish(P::Failed, "This code has expired: open the Wi-Fi page on the other device again");
        if (r.status != 200) return finish(P::Failed, "Connection lost", r.error);
        std::string msg;
        const int w = waitDevice(jsonInt(r.body, "id"), msg);
        if (cancel_) return finish(P::Cancelled, "Cancelled");
        if (w == 1) return finish(P::Failed, "The other device could not use the game data", msg);
        if (w == 3) return finish(P::Failed, "This code has expired: open the Wi-Fi page on the other device again");
        if (w != 0) return finish(P::Failed, "The other device did not answer in time");
        std::lock_guard lock(mutex_);
        progress_.dataInstalled = true;
    }
    finish(P::Done, "Done");
}

// ---------------------------------------------------------------- self-test (loopback)

int runSendSelfTest() {
    int failures = 0;
    auto check = [&](bool ok, const std::string& what) {
        std::printf("%s %s\n", ok ? "PASS" : "FAIL", what.c_str());
        if (!ok) ++failures;
    };
    std::error_code ec;
    const fs::path root = fs::temp_directory_path(ec) / ("opend2k-wifi-send-selftest-" + makeToken(6));
    const fs::path data = root / "sender" / "Dune 2000" / "data";
    fs::create_directories(data / "bin", ec);
    fs::create_directories(data / "UI_DATA", ec);
    fs::create_directories(data / "MAPS", ec);
    fs::create_directories(root / "sender" / "Movies", ec);
    fs::create_directories(root / "sender" / "saves", ec);
    auto write = [](const fs::path& p, std::size_t n, int seed) {
        std::string b(n, '\0');
        for (std::size_t i = 0; i < n; ++i) b[i] = char((i * 31 + std::size_t(seed) * 7 + (i >> 9)) & 0xFF);
        std::ofstream(p, std::ios::binary) << b;
        return b;
    };
    write(data / "DATA.R16", 600 * 1024, 1);
    write(data / "bin" / "Templates.bin", 4096, 2);
    write(data / "bin" / "VARS.BIN", 0, 3);  // an empty file is still sent
    write(data / "UI_DATA" / "MAINMENU.UIL", 1500, 4);
    write(data / "MAPS" / "A1V1.MAP", 2 * 1024 * 1024 + 5, 5);
    write(data / "MAPS" / "A1V1.MAP.bak", 100, 6);  // not a game data type: skipped
    write(data / ".DS_Store.BIN", 10, 7);           // hidden: skipped
    write(data / "readme.txt", 10, 8);              // skipped
    write(root / "sender" / "Movies" / "A_BR01_E.VQA", 300 * 1024, 9);
    write(root / "sender" / "Movies" / "notes.txt", 10, 10);
    write(root / "sender" / "saves" / "SAVE2.SAV", 5000, 11);

    const SendPlan plan = planSend(safefs::toUtf8(data), {safefs::toUtf8(root / "sender" / "Movies")},
                                   {safefs::toUtf8(root / "sender" / "saves" / "SAVE2.SAV")});
    check(plan.dataFiles == 5 && plan.skipped == 3 && plan.movies == 1 && plan.saves == 1,
          "plan: " + std::to_string(plan.dataFiles) + " data files, " + std::to_string(plan.skipped) + " skipped, " +
              std::to_string(plan.movies) + " cutscenes, " + std::to_string(plan.saves) + " saves");
    check(!plan.items.empty() && plan.items.front().kind == SendKind::Save && plan.items.back().kind == SendKind::DataFile,
          "plan order: saves first, the data folder last");

    Server srv;
    Server::Config cfg;
    cfg.receivedDir = safefs::toUtf8(root / "receiver" / "Received");
    cfg.savesDir = safefs::toUtf8(root / "receiver" / "saves");
    cfg.dataStageDir = safefs::toUtf8(root / "receiver" / "GameData" / "Wi-Fi.partial");
    cfg.bindAddress = "127.0.0.1";
    cfg.ports = {18775, 18776, 18777};
    std::string err;
    check(srv.start(cfg, err), "receiver starts (" + err + ")");
    if (!srv.running()) return failures + 1;
    const std::string tok = srv.token();
    const std::uint16_t port = srv.port();

    // The data endpoints refuse paths outside the data folder and other file types.
    auto put = [&](const std::string& target, const std::string& body) {
        std::size_t at = 0;
        return httpRequest("127.0.0.1", port, "PUT", target, body.size(), [&](char* d, std::size_t n) {
            const std::size_t k = std::min(n, body.size() - at);
            std::memcpy(d, body.data() + at, k);
            at += k;
            return k;
        }, nullptr, 10);
    };
    check(put("/t/" + tok + "/data?path=..%2F..%2Fevil.BIN", "x").status == 415, "data: a path with .. refused");
    check(put("/t/" + tok + "/data?path=%2Fetc%2Fevil.BIN", "x").status == 415, "data: an absolute path refused");
    check(put("/t/" + tok + "/data?path=C%3A%5Cevil.BIN", "x").status == 415, "data: a drive path refused");
    check(put("/t/" + tok + "/data?path=bin%2Fevil.txt", "x").status == 415, "data: a .txt refused");
    check(put("/t/" + makeToken(10) + "/data?path=bin%2FX.BIN", "x").status == 404, "data: a wrong token gets 404");
    check(!fs::exists(root / "receiver" / "evil.BIN", ec) && !fs::exists(root / "evil.BIN", ec), "nothing written outside");

    // A wrong token: the sender stops at hello.
    {
        ReceiveTarget bad;
        std::string why;
        check(parseReceiveUrl("http://127.0.0.1:" + std::to_string(port) + "/t/" + makeToken(10) + "/", bad, why, true), "wrong-token address parses");
        Sender s;
        s.start(bad, plan, {});
        for (int i = 0; i < 200 && !s.finished(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(20));
        const SendProgress p = s.progress();
        check(p.state == SendProgress::Failed && p.message.find("expired") != std::string::npos && p.sent == 0,
              "a wrong token: \"" + p.message + "\"");
    }

    ReceiveTarget target;
    std::string why;
    check(parseReceiveUrl(srv.url("127.0.0.1"), target, why, true), "the receiver's URL parses (" + why + ")");
    Sender sender;
    Sender::Options opt;
    opt.pollMs = 50;
    opt.log = [](const std::string& m) { std::printf("  log: %s\n", m.c_str()); };
    sender.start(target, plan, opt);
    // The main thread's part (menu_wifi.cpp): take each finished upload, answer it.
    int saves = 0, movies = 0, folders = 0;
    bool dataOk = false;
    for (int i = 0; i < 1500 && !sender.finished(); ++i) {
        Received got;
        if (srv.takeReceived(got)) {
            if (got.kind == FileKind::Save) ++saves, srv.setResult(got.id, true, "Saved game added");
            else if (got.kind == FileKind::Movie) ++movies, srv.setResult(got.id, true, "Cutscene added");
            else if (got.kind == FileKind::DataFolder) {
                ++folders;
                const fs::path recv = safefs::u8(got.path) / "Dune 2000" / "data";
                std::vector<std::uint8_t> a, b;
                dataOk = true;
                for (const char* f : {"DATA.R16", "bin/Templates.bin", "bin/VARS.BIN", "UI_DATA/MAINMENU.UIL", "MAPS/A1V1.MAP"}) {
                    a.clear();
                    b.clear();
                    const bool ra = safefs::readAll(data / f, a, nullptr), rb = safefs::readAll(recv / f, b, nullptr);
                    dataOk = dataOk && ra && rb && a == b;
                }
                dataOk = dataOk && !fs::exists(recv / "readme.txt", ec) && !fs::exists(recv / "MAPS" / "A1V1.MAP.bak", ec) &&
                         !fs::exists(recv / ".DS_Store.BIN", ec);
                srv.setResult(got.id, dataOk, dataOk ? "Game data installed" : "bad");
            } else {
                srv.setResult(got.id, false, "unexpected");
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    const SendProgress p = sender.progress();
    check(p.state == SendProgress::Done && p.dataInstalled && p.problems.empty(),
          "the send finished: \"" + p.message + (p.detail.empty() ? "" : ": " + p.detail) + "\", " + std::to_string(p.problems.size()) + " problems");
    check(p.sent == 7 && saves == 1 && movies == 1 && folders == 1, "sent " + std::to_string(p.sent) + " items: " + std::to_string(saves) +
                                                                       " save, " + std::to_string(movies) + " cutscene, " +
                                                                       std::to_string(folders) + " data folder");
    check(dataOk, "the data folder arrived intact, without the skipped files");
    check(p.bytesDone == p.bytesTotal && p.bytesTotal == plan.dataBytes + plan.movieBytes + plan.saveBytes, "progress reached the total");
    check(srv.status().dataFiles == 5, "the receiver counted " + std::to_string(srv.status().dataFiles) + " data files");

    // Cancel: a large file, cancelled at once.
    {
        write(data / "BIG.R16", 40 * 1024 * 1024, 12);
        Sender s;
        s.start(target, planSend(safefs::toUtf8(data), {}, {}), opt);
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        s.cancel();
        for (int i = 0; i < 300 && !s.finished(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(20));
        check(s.finished() && s.progress().state == SendProgress::Cancelled, "a cancelled send stops");
    }
    srv.stop();
    fs::remove_all(root, ec);
    return failures;
}

}  // namespace d2k::platform::wifi
