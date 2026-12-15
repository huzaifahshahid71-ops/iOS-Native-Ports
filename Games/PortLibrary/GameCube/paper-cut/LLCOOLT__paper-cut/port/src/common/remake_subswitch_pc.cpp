// The remake's sub-params switches as its own scripts make them (port/remake_subparams.h): read on the script
// reader's prep thread from the player's remake files, never committed, and kept in the user folder.
//
// Each script module the port plays a light switch from is read into statements (port/remake_script.h, members
// told apart by their place), and every function's statements are walked in code order: a sub-params call is a
// switch (its slot, its blend length), and the waits before it add up to its time in the function. A blend length
// or wait the function is handed is followed to where it comes from: a parameter to the first call that passes a
// number (and that call's own time in its caller), a member of an event's argument object to the values its caller
// put into that object.
// What still can't be found stays unreadable (< 0), and the caller takes our default. No remake number is written
// here; the names this file looks for are all in kName, as keys.
#include "port/remake_subparams.h"
#include "port/practice.h"
#include "port/file_pc.h" // (portCloseWritten)
#include "port/remake_elf.h"
#include "port/remake_names.h"
#include "port/remake_script.h"
#include "port/remake_script_prep.h"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace {

// the names this file looks for in the player's scripts, as one-way keys (port/remake_names.h): made the player's own
// names again on their device; the GameCube game's own folder, room and event names stay plain
enum NameId {
    // modules (under script/wld/, no ".bin")
    N_MOD_HOOKTAIL, N_MOD_TOWN, N_MOD_SHIP, N_MOD_SHIP_GHOSTS, N_MOD_ISLE_END, N_MOD_TRAIN, N_MOD_FORTUNE, N_MOD_CHARM,
    N_MOD_ARENA, N_MOD_STAGES, N_MOD_CORTEZ, N_MOD_HOOKTAIL_BATTLE,
    // functions
    N_F_HOOKTAIL_STANDS, N_F_HOOKTAIL_MAIN, N_F_HOOKTAIL_WIN, N_F_SHIP_NIGHT, N_F_SHIP_DAY, N_F_SHIP_GHOSTS,
    N_F_SHIP_MIST, N_F_SHIP_EMBERS, N_F_VOYAGE_NIGHT, N_F_VOYAGE_DAY, N_F_ISLE_SUNRISE, N_F_FORTUNE_ON,
    N_F_FORTUNE_OFF, N_F_CHARM_MAIN, N_F_CHARM_LAND, N_F_ARENA_LIGHTS, N_F_HOOKTAIL_AUDIENCE, N_F_CORTEZ_DEFEAT,
    N_F_HOTEL_BAR, N_F_HOTEL_INN, N_F_CABIN_DOOR,
    // the script's calls and constants the reader reads by name
    N_CALL_SUB, N_CALL_SUB_ROOM, N_CALL_SUB_EYE, N_CALL_SUB_PLACE, N_CALL_WAIT_MS, N_CALL_WAIT_FRAME, N_FRAME_MS,
    N_FRAME_MS_CALL, N_GAME_FRAME, N_HANDLE, N_TOTAL_FRAME, N_EYE_Y, N_MAP_ID, N_HOOKTAIL_BEATEN, N_ANY_ROOM,
    N_FADE_CLIP, N_STAGE_SETUP, N_STAGE_INIT,
    N_COUNT
};
const char* const kName[N_COUNT] = {
    "fld/map/gon/#hc9993369d2836dd9", "fld/map/gor/gor_01", "fld/map/muj/#haea7cbbf9d2a0866", "fld/map/muj/#h87cbed7aea5f2bd4",
    "fld/map/muj/#ha8dc61b289bf48ea", "fld/map/rsh/rsh", "fld/map/tik/#h5d6274d8664e980b", "fld/map/tik/tik_12",
    "fld/map/tou/#h57553e1a2c670f27", "btl/#h7a5f1e1d2cf26680", "btl/unit/boss/#hf6761793601c07a6",
    "btl/unit/boss/#he9898b69bcf1f33f",
    "#h8df657fb7d060afa", "#hbee01594fbc3237f", "#h0f313b2e10acbe5a", "#heeb5a04aedd4d7e6", "#heeb5a34aedd4dcff",
    "#heeb5a54aedd4e065", "#h363683544254adab", "#h363686544254b2c4", "#hd99a0c17e22c0bd0", "#h5bb7caa6ac46855b",
    "epilogue_evt", "#h69b4295a3d720530", "#hccd2927ff7fd0f2d", "#hdf04a152ea52e602", "#h9a8af91a7e4bf417",
    "#ha3976714e1e4e220", "negotiation_event", "cortez_dead_event", "#h2428b82e668467b3", "#h2428b92e66846966",
    "#heb808dcf625050c2",
    "#h1ef3e49c5deb87e3", "gfx::#h1ef3e49c5deb87e3", "#h75d41b4a2d306dce",
    "#h5e6013e90817cfa1", "wait_msec", "#h2ce965ee9382c94e", "#h7746255786904973", "#haf083f67f7bbe890(", "#hed6716b00d159455",
    "#haa7df7dc5ed31399(\"", "#h6936b434df5f83b4", "#hcb11e9e07ec375b3().#hf5c3739a427ca9b3() - ", "gmap::#h18b9c487a2d1a8fa()", "gon::#h54acda30ed0104bc()",
    "gor_01", "Fade", "bgset_", "_init_event",
};

// the port's uses: our own name for each moment, the script switch it plays, and the wait it keeps. anchor: "-" no
// wait; "" the waits before it in its function; "C2" the waits since the switch to that slot; "^" the waits before
// the call that hands its function the time
struct Use {
    const char* id;
    NameId mod, func;
    const char* slot; // ("*": any; "?": a slot the script works out)
    int nth;
    const char* anchor;
};
const Use kUses[] = {
    {"hooktail_stands", N_MOD_HOOKTAIL, N_F_HOOKTAIL_STANDS, "C1", 0, ""},
    {"hooktail_pullback", N_MOD_HOOKTAIL, N_F_HOOKTAIL_MAIN, "C1", 0, "-"},
    {"hooktail_father", N_MOD_HOOKTAIL, N_F_HOOKTAIL_WIN, "C6", 0, "-"},
    {"ship_night", N_MOD_SHIP, N_F_SHIP_NIGHT, "C3", 0, "-"},
    {"ship_day", N_MOD_SHIP, N_F_SHIP_DAY, "C2", 0, "-"},
    {"ship_ghosts", N_MOD_SHIP, N_F_SHIP_GHOSTS, "C4", 0, "^"},
    {"ship_mist", N_MOD_SHIP, N_F_SHIP_MIST, "C6", 0, "-"},
    {"ship_embers", N_MOD_SHIP, N_F_SHIP_EMBERS, "C7", 0, "^"},
    {"voyage_night", N_MOD_SHIP, N_F_VOYAGE_NIGHT, "C9", 0, "-"},
    {"voyage_day", N_MOD_SHIP, N_F_VOYAGE_DAY, "C8", 0, "-"},
    {"isle_sunrise", N_MOD_ISLE_END, N_F_ISLE_SUNRISE, "C1", 0, "-"},
    {"fortune_on", N_MOD_FORTUNE, N_F_FORTUNE_ON, "C5", 0, "-"},
    {"fortune_off", N_MOD_FORTUNE, N_F_FORTUNE_OFF, "C4", 0, "-"},
    {"charm_start", N_MOD_CHARM, N_F_CHARM_MAIN, "C1", 0, "-"},
    {"charm_ball", N_MOD_CHARM, N_F_CHARM_MAIN, "C2", 0, "-"},
    {"charm_land", N_MOD_CHARM, N_F_CHARM_LAND, "C1", 0, ""},
    {"charm_end", N_MOD_CHARM, N_F_CHARM_MAIN, "default", 0, "-"},
    {"arena_lights_1", N_MOD_ARENA, N_F_ARENA_LIGHTS, "C2", 0, "-"},
    {"arena_lights_2", N_MOD_ARENA, N_F_ARENA_LIGHTS, "C3", 0, "C2"},
    {"arena_lights_3", N_MOD_ARENA, N_F_ARENA_LIGHTS, "C4", 0, "C2"},
    {"hooktail_audience", N_MOD_HOOKTAIL_BATTLE, N_F_HOOKTAIL_AUDIENCE, "C10", 0, "-"},
    {"cortez_curtain_close", N_MOD_CORTEZ, N_F_CORTEZ_DEFEAT, "*", 0, "-"},
    {"cortez_curtain_open", N_MOD_CORTEZ, N_F_CORTEZ_DEFEAT, "*", 1, "-"},
    {"hotel_bar", N_MOD_TOWN, N_F_HOTEL_BAR, "*", 0, "-"},
    {"hotel_inn", N_MOD_TOWN, N_F_HOTEL_INN, "*", 0, "-"},
    {"cabin_door", N_MOD_TRAIN, N_F_CABIN_DOOR, "?", 0, "-"},
};
const NameId kModules[] = {N_MOD_HOOKTAIL, N_MOD_TOWN, N_MOD_SHIP, N_MOD_SHIP_GHOSTS, N_MOD_ISLE_END, N_MOD_TRAIN,
                           N_MOD_FORTUNE, N_MOD_CHARM, N_MOD_ARENA, N_MOD_STAGES, N_MOD_CORTEZ,
                           N_MOD_HOOKTAIL_BATTLE};

// the cache's first line; a new number makes every player's table again (the version of what we read and how)
const char kCacheVersion[] = "remake_subswitch 2";
const char kCacheName[] = "remake_subswitch.tsv";

struct Row {
    std::string module, func, slot, record;
    float ms = -1.0f, at = -1.0f;
    float callAt = -1.0f; // (a time handed in: the waits before that call in its caller)
};
struct Table {
    std::vector<Row> rows;
    float frameMs = -1.0f;
};

std::mutex gMutex;
std::shared_ptr<const Table> gTable; // (null: not read yet)
bool gHooked = false;

// a name made the player's own again (port/remake_names.h); is(): a name of theirs is that one, by its key
const char* nm(NameId i) { return rtNameOf(kName[i]); }
bool is(NameId i, const char* s) { return s != nullptr && rtNameEq(kName[i], s) != 0; }
bool is(NameId i, const std::string& s) { return rtNameEq(kName[i], s.c_str()) != 0; }

std::string unquote(const char* a) {
    std::string s = a != nullptr ? a : "";
    while (!s.empty() && s.front() == ' ') {
        s.erase(0, 1);
    }
    while (!s.empty() && s.back() == ' ') {
        s.pop_back();
    }
    if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
        s = s.substr(1, s.size() - 2);
        return s.empty() ? "default" : s;
    }
    return "?";
}

// a plain number, or one of the script's frame counts in ms; -1 otherwise
float msOf(const char* text, float frameMs) {
    if (text == nullptr) {
        return -1.0f;
    }
    char* end = nullptr;
    const float v = std::strtof(text, &end);
    if (end != text && end != nullptr && (*end == '\0' || *end == ' ')) {
        return v;
    }
    const std::string fr = std::string(nm(N_FRAME_MS)) + " * ";
    const char* p = std::strstr(text, fr.c_str());
    if (p != nullptr && frameMs > 0.0f) {
        return std::strtof(p + fr.size(), nullptr) * frameMs;
    }
    if ((p = std::strstr(text, nm(N_FRAME_MS_CALL))) != nullptr && frameMs > 0.0f) {
        return std::strtof(p + std::strlen(nm(N_FRAME_MS_CALL)), nullptr) * frameMs;
    }
    return -1.0f;
}

std::string baseName(const char* qual) {
    const char* s = qual != nullptr ? qual : "";
    const char* c = std::strrchr(s, ':');
    return c != nullptr ? c + 1 : s;
}

// a name the value is handed in by (a parameter): an identifier, not a member or a call
bool isParam(const char* text) {
    if (text == nullptr || *text == '\0' || std::strchr(text, '.') != nullptr || std::strchr(text, '(') != nullptr) {
        return false;
    }
    for (const char* p = text; *p != '\0'; p++) {
        if (!(std::isalnum((unsigned char)*p) || *p == '_' || *p == '-')) {
            return false;
        }
    }
    return !std::isdigit((unsigned char)text[0]);
}

std::string record(const RtStmt& s) {
    const char* h0 = nm(N_HANDLE);
    const size_t hl = std::strlen(h0);
    for (int a = 0; a < s.nArgs; a++) {
        const char* h = s.args[a] != nullptr ? std::strstr(s.args[a], h0) : nullptr;
        if (h != nullptr) {
            const char* e = std::strchr(h + hl, '"');
            if (e != nullptr) {
                return std::string(h + hl, size_t(e - h - hl));
            }
        }
    }
    return "";
}

float frameMsRead() {
    float v[3];
    // (any room's scripts see the shared constants)
    if (rtScriptEvalExpr(nm(N_ANY_ROOM), nm(N_FRAME_MS), nullptr, nullptr, v) == 1 && v[0] > 0.0f) {
        return v[0];
    }
    if (rtScriptEvalExpr(nm(N_ANY_ROOM), nm(N_GAME_FRAME), nullptr, nullptr, v) == 1 && v[0] > 0.0f) {
        return 1000.0f / v[0];
    }
    return -1.0f;
}

std::string moduleRel(NameId m, const char* ext) { return std::string("script/wld/") + nm(m) + ext; }

std::string filesKey() {
    std::vector<std::string> rels;
    for (const NameId m : kModules) {
        rels.push_back(moduleRel(m, ".bin.zst"));
    }
    std::vector<const char*> p;
    for (const std::string& r : rels) {
        p.push_back(r.c_str());
    }
    char out[64];
    rtRemakeFilesKey(p.data(), int(p.size()), out, sizeof(out));
    return out;
}

std::string cachePath() {
    const char* u = portPracticeUserDir();
    return u != nullptr && *u != '\0' ? std::string(u) + "/" + kCacheName : std::string();
}

bool cacheRead(const std::string& key, Table& t) {
    const std::string path = cachePath();
    FILE* f = path.empty() ? nullptr : std::fopen(path.c_str(), "rb");
    if (f == nullptr) {
        return false;
    }
    char line[1024];
    bool ok = std::fgets(line, sizeof(line), f) != nullptr &&
              std::string(line) == std::string(kCacheVersion) + "\t" + key + "\n";
    if (ok && std::fgets(line, sizeof(line), f) != nullptr) {
        t.frameMs = std::strtof(line, nullptr);
    }
    while (ok && std::fgets(line, sizeof(line), f) != nullptr) {
        std::vector<std::string> c;
        std::string s(line);
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) {
            s.pop_back();
        }
        size_t a = 0;
        for (;;) {
            const size_t b = s.find('\t', a);
            c.push_back(s.substr(a, b == std::string::npos ? std::string::npos : b - a));
            if (b == std::string::npos) {
                break;
            }
            a = b + 1;
        }
        if (c.size() != 7) {
            ok = false;
            break;
        }
        Row r;
        r.module = c[0], r.func = c[1], r.slot = c[2], r.record = c[6];
        r.ms = std::strtof(c[3].c_str(), nullptr);
        r.at = std::strtof(c[4].c_str(), nullptr);
        r.callAt = std::strtof(c[5].c_str(), nullptr);
        t.rows.push_back(r);
    }
    std::fclose(f);
    return ok;
}

void cacheWrite(const std::string& key, const Table& t) {
    const std::string path = cachePath();
    if (path.empty()) {
        return;
    }
    const std::string tmp = path + ".tmp";
    FILE* f = std::fopen(tmp.c_str(), "wb");
    if (f == nullptr) {
        return;
    }
    std::fprintf(f, "%s\t%s\n%.9g\n", kCacheVersion, key.c_str(), double(t.frameMs));
    for (const Row& r : t.rows) {
        std::fprintf(f, "%s\t%s\t%s\t%.9g\t%.9g\t%.9g\t%s\n", r.module.c_str(), r.func.c_str(), r.slot.c_str(),
                     double(r.ms), double(r.at), double(r.callAt), r.record.c_str());
    }
    if (!portCloseWritten(f)) {
        std::remove(tmp.c_str()); // (a full disk: the cache written before stays)
        return;
    }
    std::remove(path.c_str());
    std::rename(tmp.c_str(), path.c_str());
}

bool isWait(const char* act, bool* frames) {
    *frames = is(N_CALL_WAIT_FRAME, act);
    return *frames || is(N_CALL_WAIT_MS, act);
}

// the members each event's argument object is given before it runs: event (function) name -> member -> value text
using Members = std::map<std::string, std::map<std::string, std::string>>;

Members readMembers(const std::vector<RtScript*>& mods) {
    Members out;
    for (RtScript* s : mods) {
        for (int f = 0; f < rtScriptFuncCount(s); f++) {
            const RtStmt* st = nullptr;
            const int n = rtScriptFuncStmts(s, f, &st);
            std::map<std::string, std::string> cur;
            for (int k = 0; k < n; k++) {
                const char* act = st[k].action != nullptr ? st[k].action : "";
                const char* tgt = st[k].target != nullptr ? st[k].target : "";
                if (std::strcmp(act, "=") == 0 && std::strncmp(tgt, "prop@", 5) == 0 && st[k].nArgs > 0) {
                    cur["this." + std::string(tgt)] = st[k].args[0] != nullptr ? st[k].args[0] : "";
                    continue;
                }
                // (an event started with its argument object: its name, quoted, first)
                const std::string a0 = st[k].nArgs > 0 ? unquote(st[k].args[0]) : std::string();
                if (!cur.empty() && a0 != "?" && a0 != "default" && st[k].nArgs > 1 &&
                    std::strncmp(baseName(act).c_str(), "run", 3) == 0) {
                    auto& m = out[a0];
                    for (const auto& kv : cur) {
                        m.emplace(kv.first, kv.second); // (the first caller's value stands)
                    }
                    cur.clear();
                }
            }
        }
    }
    return out;
}

// a value's ms: a number, a frame count, or a member the event's caller gave
float valueMs(const char* text, const std::string& func, const Members& members, float frameMs) {
    const float v = msOf(text, frameMs);
    if (v >= 0.0f || text == nullptr || std::strncmp(text, "this.prop@", 10) != 0) {
        return v;
    }
    const auto f = members.find(func);
    if (f == members.end()) {
        return -1.0f;
    }
    const auto m = f->second.find(text);
    return m == f->second.end() ? -1.0f : msOf(m->second.c_str(), frameMs);
}

void build(Table& t) {
    t.frameMs = frameMsRead();
    struct Pending {
        size_t row;
        std::string callee;
    };
    std::vector<Pending> pend;
    std::vector<RtScript*> mods;
    std::vector<std::string> modNames;
    for (const NameId m : kModules) {
        RtScript* s = rtScriptLoadProps(moduleRel(m, ".bin").c_str());
        if (s != nullptr) {
            mods.push_back(s);
            modNames.push_back(nm(m));
        }
    }
    const Members members = readMembers(mods);
    for (size_t mi = 0; mi < mods.size(); mi++) {
        RtScript* s = mods[mi];
        for (int f = 0; f < rtScriptFuncCount(s); f++) {
            const RtStmt* st = nullptr;
            const int n = rtScriptFuncStmts(s, f, &st);
            const std::string fn = rtScriptFuncName(s, f) != nullptr ? rtScriptFuncName(s, f) : "";
            float at = 0.0f;
            for (int k = 0; k < n; k++) {
                const char* act = st[k].action != nullptr ? st[k].action : "";
                const char* a0 = st[k].nArgs > 0 ? st[k].args[0] : nullptr;
                const char* a1 = st[k].nArgs > 1 ? st[k].args[1] : nullptr;
                bool frames = false;
                if (isWait(act, &frames)) {
                    float w = valueMs(a0, fn, members, t.frameMs);
                    if (w >= 0.0f && frames) {
                        w = t.frameMs > 0.0f ? w * t.frameMs : -1.0f;
                    }
                    at = at >= 0.0f && w >= 0.0f ? at + w : -1.0f;
                    continue;
                }
                if (std::strstr(act, nm(N_CALL_SUB)) == nullptr) {
                    continue;
                }
                Row r;
                r.module = modNames[mi];
                r.func = fn;
                r.slot = unquote(a0);
                r.at = at;
                r.record = record(st[k]);
                r.ms = valueMs(a1, fn, members, t.frameMs);
                if (r.ms < 0.0f && !r.record.empty() && a1 != nullptr && std::strstr(a1, nm(N_TOTAL_FRAME)) != nullptr) {
                    r.ms = -2.0f; // (the record's clip, played: the light's caller times it from the clip)
                }
                if (r.ms == -1.0f && isParam(a1)) {
                    pend.push_back(Pending{t.rows.size(), r.func});
                }
                t.rows.push_back(r);
            }
        }
    }
    // a blend length handed in: the first call to that function, in these modules, with a number for it, and the
    // waits before that call in its caller
    for (const Pending& p : pend) {
        Row& row = t.rows[p.row];
        for (size_t i = 0; i < mods.size() && row.ms == -1.0f; i++) {
            for (int f = 0; f < rtScriptFuncCount(mods[i]) && row.ms == -1.0f; f++) {
                const RtStmt* st = nullptr;
                const int n = rtScriptFuncStmts(mods[i], f, &st);
                const std::string fn = rtScriptFuncName(mods[i], f) != nullptr ? rtScriptFuncName(mods[i], f) : "";
                float at = 0.0f;
                for (int k = 0; k < n; k++) {
                    const char* act = st[k].action != nullptr ? st[k].action : "";
                    bool frames = false;
                    if (isWait(act, &frames)) {
                        float w = valueMs(st[k].nArgs > 0 ? st[k].args[0] : nullptr, fn, members, t.frameMs);
                        if (w >= 0.0f && frames) {
                            w = t.frameMs > 0.0f ? w * t.frameMs : -1.0f;
                        }
                        at = at >= 0.0f && w >= 0.0f ? at + w : -1.0f;
                        continue;
                    }
                    if (baseName(act) == p.callee && st[k].nArgs > 0) {
                        const float v = valueMs(st[k].args[0], fn, members, t.frameMs);
                        if (v >= 0.0f) {
                            row.ms = v;
                            row.callAt = at;
                            break;
                        }
                    }
                }
            }
        }
    }
    for (RtScript* s : mods) {
        rtScriptFree(s);
    }
}

bool sameSlot(const std::string& a, const char* b) {
    if (b == nullptr || std::strcmp(b, "*") == 0) {
        return true;
    }
    const std::string bb = *b == '\0' ? "default" : b;
    return a == bb;
}

void fill(const Row& r, PortSubSwitch* out) {
    std::memset(out, 0, sizeof(*out));
    std::snprintf(out->slot, sizeof(out->slot), "%s", r.slot.c_str());
    std::snprintf(out->record, sizeof(out->record), "%s", r.record.c_str());
    out->ms = r.ms < 0.0f ? -1.0f : r.ms;
    out->atMs = r.at;
    out->delayMs = 0.0f;
}

int useFind(const Table& t, const Use& u, PortSubSwitch* out) {
    const Row* anchorRow = nullptr;
    int seen = 0;
    for (const Row& r : t.rows) {
        if (!is(u.mod, r.module) || !is(u.func, r.func)) {
            continue;
        }
        if (!sameSlot(r.slot, u.slot)) {
            if (*u.anchor != '\0' && std::strcmp(u.anchor, "-") != 0 && std::strcmp(u.anchor, "^") != 0 &&
                anchorRow == nullptr && sameSlot(r.slot, u.anchor)) {
                anchorRow = &r;
            }
            continue;
        }
        if (seen++ < u.nth) {
            continue;
        }
        fill(r, out);
        if (std::strcmp(u.anchor, "-") == 0) {
            out->delayMs = 0.0f;
        } else if (std::strcmp(u.anchor, "^") == 0) {
            out->delayMs = r.callAt;
        } else if (*u.anchor == '\0') {
            out->delayMs = r.at;
        } else if (anchorRow != nullptr && anchorRow->at >= 0.0f && r.at >= 0.0f) {
            out->delayMs = r.at - anchorRow->at;
        } else {
            out->delayMs = -1.0f;
        }
        return 1;
    }
    return 0;
}

// (the prep thread, under the script lock, after each load)
void hook() {
    if (!rtNamesReady()) { // (the module paths and calls below are keys: the player's names first)
        rtNamesBuild(portPracticeUserDir());
    }
    auto t = std::make_shared<Table>();
    const std::string key = filesKey();
    const bool cached = cacheRead(key, *t);
    if (!cached) {
        *t = Table{};
        build(*t);
        if (!t->rows.empty()) {
            cacheWrite(key, *t);
        }
    }
    int timed = 0, at = 0, found = 0;
    for (const Row& r : t->rows) {
        timed += r.ms >= 0.0f || r.ms == -2.0f;
        at += r.at >= 0.0f;
    }
    for (const Use& u : kUses) {
        PortSubSwitch sw;
        found += useFind(*t, u, &sw);
    }
    std::printf("[subparams] %d from scripts (%d with their time, %d with their wait; %d of %d uses; frame %.3f ms; "
                "%s)\n",
                int(t->rows.size()), timed, at, found, int(sizeof(kUses) / sizeof(kUses[0])), double(t->frameMs),
                cached ? "the user folder's table" : "read now");
    if (const char* e = std::getenv("TTYD_REMAKE_SUBPARAMS_LOG"); e != nullptr && e[0] == '1') {
        for (const Use& u : kUses) {
            PortSubSwitch sw;
            if (useFind(*t, u, &sw)) {
                std::printf("[subparams]   use %s: %s ms %.1f delay %.1f%s%s\n", u.id, sw.slot, double(sw.ms),
                            double(sw.delayMs), sw.record[0] != '\0' ? " (the record's clip)" : "", "");
            } else {
                std::printf("[subparams]   use %s: not in the player's scripts\n", u.id);
            }
        }
    }
    std::fflush(stdout);
    std::lock_guard<std::mutex> g(gMutex);
    gTable = t;
}

std::shared_ptr<const Table> table() {
    {
        std::lock_guard<std::mutex> g(gMutex);
        if (!gHooked) {
            gHooked = true;
            portRemakeScriptAddHook(hook);
        }
        if (gTable) {
            return gTable;
        }
    }
    if (portRemakeScriptPrepStart() != 0 && portRemakeScriptReady() < 0) {
        // (the remake files can't be read: an empty table, so callers stop asking and take the defaults)
        static const auto empty = std::make_shared<const Table>();
        return empty;
    }
    return nullptr;
}

} // namespace

extern "C" int portRemakeSubSwitchReady(void) { return table() ? 1 : 0; }

extern "C" float portRemakeSubFrameMs(void) {
    const auto t = table();
    return t ? t->frameMs : -1.0f;
}

extern "C" const char* portRemakeSubName(int id) {
    static const NameId map[] = {N_CALL_SUB_ROOM, N_CALL_SUB_EYE, N_CALL_SUB_PLACE, N_EYE_Y, N_MAP_ID,
                                 N_HOOKTAIL_BEATEN, N_FADE_CLIP};
    return id >= 0 && id < int(sizeof(map) / sizeof(map[0])) ? nm(map[id]) : "";
}

extern "C" int portRemakeSubSwitchUse(const char* id, PortSubSwitch* out) {
    const auto t = table();
    if (!t || id == nullptr || out == nullptr) {
        return 0;
    }
    for (const Use& u : kUses) {
        if (std::strcmp(u.id, id) == 0) {
            if (useFind(*t, u, out)) {
                return 1;
            }
            std::memset(out, 0, sizeof(*out));
            std::snprintf(out->slot, sizeof(out->slot), "%s", u.slot);
            out->ms = out->atMs = out->delayMs = -1.0f;
            return 0;
        }
    }
    return 0;
}

extern "C" const char* portRemakeSubSwitchSlot(const char* id) {
    for (const Use& u : kUses) {
        if (id != nullptr && std::strcmp(u.id, id) == 0) {
            return u.slot;
        }
    }
    return "default";
}

extern "C" int portRemakeSubSwitchStage(const char* stage, PortSubSwitch* out, int max) {
    const auto t = table();
    if (!t || stage == nullptr || *stage == '\0') {
        return 0;
    }
    int n = 0;
    const char* us = std::strchr(stage, '_');
    const std::string own = us != nullptr ? std::string(us + 1) + nm(N_STAGE_INIT) : std::string();
    const std::string setup = std::string(nm(N_STAGE_SETUP)) + stage;
    for (const Row& r : t->rows) {
        // a stage's own events in the stage module: its set-up and its opening
        const bool named = r.func.compare(0, setup.size(), setup) == 0 || r.func == std::string(stage) + nm(N_STAGE_INIT);
        if (!is(N_MOD_STAGES, r.module) || !(named || (!own.empty() && r.func == own))) {
            continue;
        }
        if (n < max) {
            fill(r, &out[n]);
            out[n].delayMs = r.at;
        }
        n++;
    }
    n = n < max ? n : max;
    for (int i = 1; i < n; i++) { // (time order, stable)
        for (int j = i; j > 0 && out[j].atMs >= 0.0f && out[j - 1].atMs > out[j].atMs; j--) {
            const PortSubSwitch s = out[j];
            out[j] = out[j - 1];
            out[j - 1] = s;
        }
    }
    return n;
}
