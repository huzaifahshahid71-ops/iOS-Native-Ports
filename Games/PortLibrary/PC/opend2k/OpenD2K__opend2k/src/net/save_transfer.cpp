// The in-lobby transfer of a multiplayer save (net/save_transfer.hpp; docs/multiplayer.md section 14).

#include "net/save_transfer.hpp"

#include "game/replay.hpp"
#include "game/savegame.hpp"
#include "platform/safe_fs.hpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <filesystem>

namespace d2k::net {

namespace {

namespace fs = std::filesystem;
namespace safefs = platform::safefs;

constexpr std::size_t kMaxStem = 80;
constexpr const char* kExt = ".d2kmp";

std::string lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool deviceName(const std::string& stem) {
    const std::string base = lower(stem.substr(0, stem.find('.')));
    for (const char* d : {"con", "prn", "aux", "nul"})
        if (base == d) return true;
    return base.size() == 4 && (base.rfind("com", 0) == 0 || base.rfind("lpt", 0) == 0) && std::isdigit(static_cast<unsigned char>(base[3]));
}

std::string hex16(std::uint64_t v) {
    char b[24];
    std::snprintf(b, sizeof b, "%016llx", static_cast<unsigned long long>(v));
    return b;
}

// The save already at `p` has this content hash.
bool sameSave(const fs::path& p, std::uint64_t saveHash) {
    std::vector<std::uint8_t> bytes;
    if (!safefs::readAll(p, bytes)) return false;
    try {
        return game::decodeMpSave(bytes).contentHash == saveHash;
    } catch (const std::exception&) {
        return false;
    }
}

}  // namespace

std::string sanitizeMpSaveName(const std::string& name) {
    std::string s = name;
    if (const auto slash = s.find_last_of("/\\"); slash != std::string::npos) s = s.substr(slash + 1);
    if (s.size() >= 6 && lower(s.substr(s.size() - 6)) == kExt) s.resize(s.size() - 6);
    for (char& c : s) {
        const unsigned char u = static_cast<unsigned char>(c);
        if (!(std::isalnum(u) && u < 0x80) && c != ' ' && c != '-' && c != '_' && c != '.') c = '_';
    }
    // No leading / trailing dots or spaces (hidden files, names Windows trims).
    const auto first = s.find_first_not_of(". ");
    if (first == std::string::npos) return {};
    s = s.substr(first);
    while (!s.empty() && (s.back() == '.' || s.back() == ' ')) s.pop_back();
    if (s.size() > kMaxStem) {
        s.resize(kMaxStem);
        while (!s.empty() && (s.back() == '.' || s.back() == ' ')) s.pop_back();
    }
    if (s.empty() || deviceName(s)) return {};
    return s + kExt;
}

formats::TransferManifest mpSaveOfferOf(std::uint64_t saveHash, const std::string& path, std::span<const std::uint8_t> bytes) {
    formats::TransferManifest m;
    m.fingerprint = saveHash;
    std::string name = sanitizeMpSaveName(fs::path(path).filename().string());
    if (name.empty()) name = "save-" + hex16(saveHash) + kExt;
    if (bytes.empty() || saveHash == 0) {
        m.refusal = "the saved game cannot be read";
        return m;
    }
    if (bytes.size() > kMpSaveTransferMax) {
        m.refusal = "the saved game is too large to send";
        return m;
    }
    formats::TransferEntry e;
    e.role = kMpSaveRole;
    e.dest = std::string(kMpSaveDest) + name;
    e.size = bytes.size();
    e.hash = formats::contentHashBytes(bytes.data(), bytes.size());
    e.kind = formats::TransferKind::Send;
    e.hostPath = path;
    m.entries.push_back(std::move(e));
    return m;
}

bool planMpSaveTransfer(const formats::TransferManifest& offer, std::uint64_t saveHash, std::vector<bool>& want, std::string& refusal) {
    want.clear();
    auto refuse = [&](const char* why) {
        refusal = why;
        return false;
    };
    if (saveHash == 0 || offer.fingerprint != saveHash) return refuse("the host offered another saved game");
    if (offer.entries.size() != 1) return refuse("the host's offer is not a saved game");
    const formats::TransferEntry& e = offer.entries[0];
    if (e.role != kMpSaveRole || e.kind != formats::TransferKind::Send || !e.localRel.empty()) return refuse("the host's offer is not a saved game");
    const std::string prefix = kMpSaveDest;
    if (e.dest.size() <= prefix.size() || e.dest.compare(0, prefix.size(), prefix) != 0) return refuse("the saved game has an unsafe name");
    const std::string name = e.dest.substr(prefix.size());
    if (sanitizeMpSaveName(name) != name) return refuse("the saved game has an unsafe name");
    if (e.size == 0 || e.size > kMpSaveTransferMax) return refuse("the saved game is too large");
    want.assign(1, true);
    refusal.clear();
    return true;
}

bool checkMpSaveFile(const formats::TransferManifest& offer, int index, const std::vector<std::uint8_t>& bytes, std::uint64_t saveHash,
                     std::string& error) {
    if (index != 0 || offer.entries.size() != 1) {
        error = "an unexpected file";
        return false;
    }
    const formats::TransferEntry& e = offer.entries[0];
    if (bytes.size() != e.size || formats::contentHashBytes(bytes.data(), bytes.size()) != e.hash) {
        error = "the saved game arrived damaged (size or checksum)";
        return false;
    }
    try {
        const game::MpSave s = game::decodeMpSave(bytes);
        if (s.contentHash != saveHash) {
            error = "the received saved game is not the host's (content " + hex16(s.contentHash) + ", host " + hex16(saveHash) + ")";
            return false;
        }
    } catch (const std::exception& x) {
        error = std::string("the received file is not a saved game: ") + x.what();
        return false;
    }
    return true;
}

std::string storeMpSaveFile(const std::string& dir, const std::string& name, const std::vector<std::uint8_t>& bytes, std::uint64_t saveHash,
                            std::string& error) {
    const std::string clean = sanitizeMpSaveName(name);
    if (dir.empty() || clean.empty() || clean != name) {
        error = dir.empty() ? "no folder for multiplayer saves" : "the saved game has an unsafe name";
        return {};
    }
    const fs::path folder = safefs::u8(dir);
    fs::path target = folder / safefs::u8(clean);
    if (safefs::exists(target)) {
        if (sameSave(target, saveHash)) return safefs::toUtf8(target);
        const std::string stem = clean.substr(0, clean.size() - 6);
        target = folder / safefs::u8(stem + "-" + hex16(saveHash) + kExt);
        if (safefs::exists(target)) {
            if (sameSave(target, saveHash)) return safefs::toUtf8(target);
            error = "a different file is already called " + safefs::toUtf8(target.filename());
            return {};
        }
    }
    std::string why;
    if (!safefs::writeFileVerified(target, bytes, why)) {
        error = "cannot write the saved game (" + why + ")";
        return {};
    }
    return safefs::toUtf8(target);
}

}  // namespace d2k::net
