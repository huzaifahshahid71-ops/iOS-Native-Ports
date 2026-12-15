// The host's remembered lobby (net/lobby_memory.hpp).

#include "net/lobby_memory.hpp"

#include <algorithm>
#include <charconv>
#include <cstdio>

namespace d2k::net {

namespace {

std::string escape(const std::string& v) {
    std::string out;
    for (const char ch : v) {
        const auto c = static_cast<unsigned char>(ch);
        if (c == ';' || c == '=' || c == '%' || c == ',' || c == '|' || c < 0x20) {
            char b[4];
            std::snprintf(b, sizeof b, "%%%02X", c);
            out += b;
        } else {
            out += ch;
        }
    }
    return out;
}

std::string unescape(const std::string& v) {
    std::string out;
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (v[i] == '%' && i + 2 < v.size()) {
            int x = 0;
            const auto r = std::from_chars(v.data() + i + 1, v.data() + i + 3, x, 16);
            if (r.ec == std::errc() && r.ptr == v.data() + i + 3) {
                out += static_cast<char>(x);
                i += 2;
                continue;
            }
        }
        out += v[i];
    }
    return out;
}

// An integer value (whole text), else nothing.
bool toInt(const std::string& v, long long& out) {
    if (v.empty()) return false;
    const auto r = std::from_chars(v.data(), v.data() + v.size(), out);
    return r.ec == std::errc() && r.ptr == v.data() + v.size();
}

std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> out;
    std::size_t at = 0;
    while (at <= s.size()) {
        const std::size_t end = std::min(s.find(sep, at), s.size());
        out.push_back(s.substr(at, end - at));
        at = end + 1;
    }
    return out;
}

}  // namespace

std::string encodeLobbyMemory(const LobbySettings& t, const std::vector<LobbyPlayer>& rows) {
    std::string out = "v=1";
    auto put = [&](const char* k, const std::string& v) { out += std::string(";") + k + "=" + escape(v); };
    auto num = [&](const char* k, long long v) { put(k, std::to_string(v)); };
    if (t.mode == LobbyMode::CoopCampaign) {
        put("mission", t.mission);
        put("campaign", t.campaignId);
        num("coop", static_cast<int>(t.coopMode));
        num("briefing", t.briefing ? 1 : 0);
        num("cutscenes", static_cast<int>(t.cutscenes));
        num("partnerhouse", t.partnerHouseFree ? 1 : 0);
    } else {
        put("map", t.map);
        num("credits", t.credits);
        num("tech", t.techLevel);
        num("units", t.unitCount);
        num("worms", t.worms);
        num("crates", t.crates ? 1 : 0);
    }
    num("difficulty", t.difficulty);
    num("rules", game::mp_rules::knownRules(t.rules));
    num("transfers", game::mp_rules::transfersOf(t.rules));  // (its own key: a lobby remembered before the rule keeps the mode's default)
    num("speed", t.gameSpeed);
    num("pauses", t.pauses);
    num("pausewho", t.pauseWho == game::PauseWho::Consent ? 1 : 0);
    num("pausemax", t.pauseMaxSec);
    num("pauseorders", t.pauseOrders ? 1 : 0);
    num("daynight", t.dayNight);
    num("leaver", t.leaverAi ? 1 : 0);
    num("autosend", t.autoSendFiles ? 1 : 0);
    if (!rows.empty()) num("team", rows[0].team);
    if (t.mode != LobbyMode::CoopCampaign) {
        std::string ai;
        for (const LobbyPlayer& p : rows) {
            if (p.human) continue;
            if (!ai.empty()) ai += "|";
            ai += std::to_string(p.house) + "," + std::to_string(p.color) + "," + std::to_string(p.team) + "," + std::to_string(p.difficulty);
        }
        out += ";ai=" + ai;  // (empty: no computer players; the separators are not escaped)
    }
    return out;
}

LobbyMemory applyLobbyMemory(const std::string& text, LobbySettings& t) {
    LobbyMemory m;
    for (const std::string& part : split(text, ';')) {
        const auto eq = part.find('=');
        if (eq == std::string::npos) continue;
        const std::string k = part.substr(0, eq), raw = part.substr(eq + 1);
        if (k == "ai") {
            m.haveComputers = true;
            if (raw.empty()) continue;
            for (const std::string& row : split(raw, '|')) {
                const auto f = split(row, ',');
                long long h = 0, c = 0, tm = 0, d = 0;
                if (f.size() < 4 || !toInt(f[0], h) || !toInt(f[1], c) || !toInt(f[2], tm) || !toInt(f[3], d)) continue;
                if (m.computers.size() >= static_cast<std::size_t>(kLobbyMaxRows - 1)) break;
                LobbyMemoryAi a;
                a.house = game::skirmishHouseValid(static_cast<int>(h)) ? static_cast<int>(h) : -1;  // (3: the Emperor)
                a.color = c >= 0 && c <= 7 ? static_cast<int>(c) : -1;
                a.team = static_cast<int>(std::clamp<long long>(tm, 0, 4));
                a.difficulty = d >= 0 && d <= 2 ? static_cast<int>(d) : -1;
                m.computers.push_back(a);
            }
            continue;
        }
        const std::string v = unescape(raw);
        if (k == "map") { m.map = v; continue; }
        if (k == "mission") { m.mission = v; continue; }
        if (k == "campaign") { m.campaignId = v; continue; }
        long long n = 0;
        if (!toInt(v, n)) continue;  // (a number key with a bad value keeps the default)
        if (k == "credits") { if (n >= 0 && n <= 100000) t.credits = static_cast<std::uint32_t>(n); }
        else if (k == "tech") { if (n >= 1 && n <= 7) t.techLevel = static_cast<int>(n); }
        else if (k == "units") { if (n == 0 || n == 3 || n == 5 || n == 10) t.unitCount = static_cast<int>(n); }
        else if (k == "worms") { if (n >= 0 && n <= 3) t.worms = static_cast<int>(n); }
        else if (k == "crates") t.crates = n != 0;
        else if (k == "difficulty") { if (n >= 0 && n <= 2) t.difficulty = static_cast<int>(n); }
        else if (k == "rules") {
            if (n >= 0 && n <= 0xFFFFFFFFll)
                t.rules = (game::mp_rules::knownRules(static_cast<std::uint32_t>(n)) & ~game::mp_rules::kTransfersMask) |
                          (t.rules & game::mp_rules::kTransfersMask);
        }
        else if (k == "transfers") { if (n >= 0 && n <= 2) t.rules = game::mp_rules::withTransfers(t.rules, static_cast<int>(n)); }
        else if (k == "speed") { if (n >= 0 && n <= 100) t.gameSpeed = static_cast<int>(n); }
        else if (k == "pauses") { if (n == game::kUnlimitedPauses || (n >= 0 && n <= 99)) t.pauses = static_cast<int>(n); }
        else if (k == "pausewho") t.pauseWho = n == 1 ? game::PauseWho::Consent : game::PauseWho::Anyone;
        else if (k == "pausemax") { if (n >= 0 && n <= 3600) t.pauseMaxSec = static_cast<int>(n); }
        else if (k == "pauseorders") t.pauseOrders = n != 0;
        else if (k == "daynight") { if (n >= 0 && n <= game::kDayNightDawn) t.dayNight = static_cast<std::uint8_t>(n); }
        else if (k == "leaver") t.leaverAi = n != 0;
        else if (k == "autosend") t.autoSendFiles = n != 0;
        else if (k == "team") { if (n >= 0 && n <= 4) m.team = static_cast<int>(n); }
        else if (k == "coop") {
            if (n >= 0 && n < game::kCoopModes) {
                t.coopMode = static_cast<game::CoopMode>(n);
                m.coopModeSet = true;
            }
        }
        else if (k == "briefing") t.briefing = n != 0;
        else if (k == "cutscenes") { if (n >= 0 && n <= 2) t.cutscenes = static_cast<game::CoopCutscenes>(n); }
        else if (k == "partnerhouse") t.partnerHouseFree = n != 0;
        // (anything else: a key of another build, skipped)
    }
    return m;
}

}  // namespace d2k::net
