// The PM64 partners' per-part poses made on the device (port/include/port/pm64_poses.h): our poses files
// (port/assets/luigi/pm64_<name>_poses.json, built in) with their references to the ROM's sprite animations filled
// from the player's linked ROM, then the same steps as tools/port/pm64_poses.py's tables (recipe_of, parts_of,
// extras_of, rules_of and the natural motion; byte for byte, the arithmetic in the same order), kept in the user
// folder (<user>/pm64/poses_<p>.bin) until the files, this maker or the ROM's sprites change.
//
// The references (tools/port/pm64_pose_rom.py): a key's "f" "eN" is the frame of the row's Nth change of the sprite
// (any component's raster, palette, place, turn or size differing from the frame before; e0 the first frame), "eN+K"
// K frames after it, "end" the row's frames; a row's "frames" "rom" the animation's own loop (looked for from tick
// 90 of 420), or "eN" / "eN+K"; a sprite key's "raster" "cN" the raster component N shows at the key's frame.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "port/pm64_poses.h"

#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/json.h"
#include "port/pm64.h"
#include "port/settings.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

// (no fused multiply-adds: every sum and product rounds as Python's do, so the tables are pm64_poses.py's exactly)
#if defined(__clang__)
#pragma clang fp contract(off)
#elif defined(__GNUC__)
#pragma GCC optimize("fp-contract=off")
#endif

#include "pm64_goombario_rig.inc"
#include "pm64_kooper_rig.inc"
#include "pm64_bombette_rig.inc"
#include "pm64_parakarry_rig.inc"
#include "pm64_watt_rig.inc"
#include "pm64_sushie_rig.inc"
#include "pm64_lakilester_rig.inc"
#include "pm64_bow_rig.inc"

extern "C" {
// (CMakeLists.txt ttyd_embed_file: the poses files as they are in the repository)
extern const unsigned char portPm64PosesJsonGoombario[], portPm64PosesJsonKooper[], portPm64PosesJsonBombette[],
    portPm64PosesJsonParakarry[], portPm64PosesJsonWatt[], portPm64PosesJsonSushie[], portPm64PosesJsonLakilester[],
    portPm64PosesJsonBow[];
extern const unsigned int portPm64PosesJsonGoombario_size, portPm64PosesJsonKooper_size,
    portPm64PosesJsonBombette_size, portPm64PosesJsonParakarry_size, portPm64PosesJsonWatt_size,
    portPm64PosesJsonSushie_size, portPm64PosesJsonLakilester_size, portPm64PosesJsonBow_size;
}

#define LOG(...) (printf(__VA_ARGS__), putchar('\n'), portLogFlushSoon())

using port_json::Json;

namespace {

// this maker's version: a change to what it makes from the same files and ROM makes the kept tables again
constexpr uint32_t kMakerVersion = 2;
constexpr int kFormat = 2;          // (the poses files' "version")
constexpr int kPeriodTicks = 420;   // (pm64_sprite.period: 420 ticks played, the loop looked for from tick 90)
constexpr int kPeriodFrom = 90;
constexpr int kHorizon = 1100;      // (the changes counted over: pm64_pose_rom.HORIZON)

struct Partner {
    const char* name;
    int sprite; // the field sprite (the battle one 8 on)
    const unsigned char* json;
    const unsigned int* jsonSize;
    const Pm64Rig* rig;
};
const Partner kPartners[PM64_PARTNER_COUNT] = {
    {nullptr, 0, nullptr, nullptr, nullptr},
    {"goombario", 0, portPm64PosesJsonGoombario, &portPm64PosesJsonGoombario_size, &kPm64GoombarioRig},
    {"kooper", 1, portPm64PosesJsonKooper, &portPm64PosesJsonKooper_size, &kPm64KooperRig},
    {"bombette", 2, portPm64PosesJsonBombette, &portPm64PosesJsonBombette_size, &kPm64BombetteRig},
    {"parakarry", 3, portPm64PosesJsonParakarry, &portPm64PosesJsonParakarry_size, &kPm64ParakarryRig},
    {"watt", 5, portPm64PosesJsonWatt, &portPm64PosesJsonWatt_size, &kPm64WattRig},
    {"sushie", 6, portPm64PosesJsonSushie, &portPm64PosesJsonSushie_size, &kPm64SushieRig},
    {"lakilester", 7, portPm64PosesJsonLakilester, &portPm64PosesJsonLakilester_size, &kPm64LakilesterRig},
    {"bow", 4, portPm64PosesJsonBow, &portPm64PosesJsonBow_size, &kPm64BowRig},
};

struct Fail {
    std::string why;
};
[[noreturn]] void fail(const std::string& why) {
    throw Fail{why};
}

// ------------------------------------------------------------------ the ROM's side: the sprite rows played ----

struct State {
    int raster, palette;
    float x, y, z, rx, ry, rz, sx, sy, sz;
    bool operator==(const State& o) const {
        return raster == o.raster && palette == o.palette && x == o.x && y == o.y && z == o.z && rx == o.rx &&
               ry == o.ry && rz == o.rz && sx == o.sx && sy == o.sy && sz == o.sz;
    }
};
struct Played {
    int count = 0;
    std::vector<State> st; // [frame * count + component]
    int frames() const {
        return count > 0 ? (int)(st.size() / count) : 0;
    }
    bool same(int a, int b) const {
        for (int c = 0; c < count; c++) {
            if (!(st[(size_t)a * count + c] == st[(size_t)b * count + c])) {
                return false;
            }
        }
        return true;
    }
};

// the row as the port plays it (pm64_pc.c, as pm64_sprite.play): its first frame at the start, a frame a step
void play(const Pm64Sprite* s, int anim, int n, Played& out) {
    Pm64Anim a;
    portPm64AnimStart(&a, s, anim);
    out.count = a.count;
    out.st.clear();
    out.st.reserve((size_t)n * (size_t)std::max(a.count, 1));
    for (int f = 0; f < n; f++) {
        if (f > 0) {
            portPm64AnimStep(&a, 1.0f);
        }
        for (int c = 0; c < a.count; c++) {
            const Pm64Part& p = a.part[c];
            out.st.push_back({p.raster, p.palette, p.x, p.y, p.z, p.rx, p.ry, p.rz, p.sx, p.sy, p.sz});
        }
    }
}

struct Timing {
    const Pm64Sprite* sprite[2] = {nullptr, nullptr};
    std::map<int, Played> played; // (battle * 1000 + row)

    const Played& states(int battle, int row, int n) {
        Played& p = played[battle * 1000 + row];
        if (p.st.empty() || p.frames() < n) {
            if (row < 0 || row >= portPm64SpriteAnimCount(sprite[battle])) {
                fail("the ROM's sprite has no row " + std::to_string(row));
            }
            play(sprite[battle], row, std::max(n, kPeriodTicks), p);
        }
        return p;
    }
    int period(int battle, int row) {
        const Played& p = states(battle, row, kPeriodTicks);
        const int n = kPeriodTicks;
        for (int per = 1; per <= (n - kPeriodFrom) / 2; per++) {
            bool all = true;
            for (int t = kPeriodFrom; t < n - per && all; t++) {
                all = p.same(t, t + per);
            }
            if (all) {
                return per;
            }
        }
        return -1;
    }
    std::vector<int> events(int battle, int row, int frames) {
        const int n = std::max(kHorizon, frames + 1);
        const Played& p = states(battle, row, n);
        std::vector<int> ev{0};
        for (int f = 1; f < n; f++) {
            if (!p.same(f, f - 1)) {
                ev.push_back(f);
            }
        }
        return ev;
    }
};

// ----------------------------------------------------------------------------------- JSON as Python reads it ----

const Json* get(const Json& o, const char* k) {
    return o.type == Json::Object ? o.get(k) : nullptr;
}
Json* getMut(Json& o, const char* k) {
    if (o.type != Json::Object) {
        return nullptr;
    }
    for (auto& f : o.fields) {
        if (f.first == k) {
            return &f.second;
        }
    }
    return nullptr;
}
bool truthy(const Json* v) {
    if (v == nullptr) {
        return false;
    }
    switch (v->type) {
    case Json::Null:
        return false;
    case Json::Bool:
        return v->b;
    case Json::Number:
        return v->n != 0.0;
    case Json::String:
        return !v->s.empty();
    case Json::Array:
        return !v->items.empty();
    case Json::Object:
        return !v->fields.empty();
    }
    return false;
}
bool isFalse(const Json* v) { // (Python's "is not False": only false itself)
    return v != nullptr && v->type == Json::Bool && !v->b;
}
double num(const Json* v, const char* what) {
    if (v == nullptr || v->type != Json::Number) {
        fail(std::string(what) + ": not a number");
    }
    return v->n;
}
double numOr(const Json& o, const char* k, double dflt) {
    const Json* v = get(o, k);
    return v != nullptr ? num(v, k) : dflt;
}
long pyInt(double v) { // int(x): toward zero
    return (long)v;
}
std::string strOr(const Json& o, const char* k, const char* dflt) {
    const Json* v = get(o, k);
    if (v == nullptr) {
        return dflt;
    }
    if (v->type == Json::String) {
        return v->s;
    }
    return port_json::dump(*v);
}
std::string lstripBar(const std::string& s) {
    size_t i = 0;
    while (i < s.size() && s[i] == '|') {
        i++;
    }
    return s.substr(i);
}
const std::vector<Json>& items(const Json* v) {
    static const std::vector<Json> none;
    return v != nullptr && v->type == Json::Array ? v->items : none;
}

// Python's round(x, nd): the decimal correctly rounded, half to even on an exact tie, read back
double pyRound(double x, int nd) {
    char buf[600];
    snprintf(buf, sizeof(buf), "%.120f", x); // (every digit of a double this size: an exact tie is seen as one)
    const char* s = buf;
    const bool neg = *s == '-';
    if (neg) {
        s++;
    }
    const char* dot = strchr(s, '.');
    std::string digits(s, dot - s);
    const size_t ip = digits.size();
    const std::string frac(dot + 1);
    digits += frac.substr(0, nd);
    const char next = frac[nd];
    bool restZero = true;
    for (size_t i = nd + 1; i < frac.size(); i++) {
        if (frac[i] != '0') {
            restZero = false;
            break;
        }
    }
    const bool up = next > '5' || (next == '5' && (!restZero || ((digits.back() - '0') & 1)));
    if (up) {
        int i = (int)digits.size() - 1;
        while (i >= 0) {
            if (digits[i] == '9') {
                digits[i] = '0';
                i--;
            } else {
                digits[i]++;
                break;
            }
        }
        if (i < 0) {
            digits.insert(digits.begin(), '1');
        }
    }
    const size_t cut = digits.size() - nd;
    (void)ip;
    const std::string text = digits.substr(0, cut) + "." + digits.substr(cut) + "0";
    const double v = strtod(text.c_str(), nullptr);
    return neg ? -v : v;
}

// a double as the tables' float literals read it (Python's repr, then the literal's float)
float toFloat(double x) {
    char buf[64];
    for (int p = 15; p <= 17; p++) {
        snprintf(buf, sizeof(buf), "%.*g", p, x);
        if (strtod(buf, nullptr) == x) {
            break;
        }
    }
    return strtof(buf, nullptr);
}

double pyMod(double x, double m) { // Python's float %
    double r = std::fmod(x, m);
    if (r != 0.0) {
        if ((r < 0.0) != (m < 0.0)) {
            r += m;
        }
    } else {
        r = std::copysign(0.0, m);
    }
    return r;
}

// --------------------------------------------------------------------------- the references filled ----

int rowKey(const std::string& key, int& battle) {
    if (key.size() < 2 || (key[0] != 'F' && key[0] != 'B')) {
        fail("row " + key + ": rows are F<n> or B<n>");
    }
    for (size_t i = 1; i < key.size(); i++) {
        if (key[i] < '0' || key[i] > '9') {
            fail("row " + key + ": rows are F<n> or B<n>");
        }
    }
    battle = key[0] == 'B';
    return atoi(key.c_str() + 1);
}

// "eN", "eN+K" (frames < 0: "end" not allowed)
double frameOf(const Json& v, const std::vector<int>& ev, int frames, const std::string& where) {
    if (v.type == Json::Number) {
        return v.n;
    }
    if (v.type != Json::String) {
        fail(where + ": a frame isn't a number or a reference");
    }
    if (v.s == "end" && frames >= 0) {
        return frames;
    }
    unsigned n = 0, k = 0;
    char tail = 0;
    if (v.s.size() < 2 || v.s[0] != 'e' || !(sscanf(v.s.c_str(), "e%u+%u%c", &n, &k, &tail) == 2 ||
                                            (sscanf(v.s.c_str(), "e%u%c", &n, &tail) == 1 && (k = 0) == 0))) {
        fail(where + ": " + v.s + " isn't a sprite change (eN, eN+K) or \"end\"");
    }
    if (n >= ev.size()) {
        fail(where + ": " + v.s + ": the row has " + std::to_string(ev.size()) + " changes");
    }
    return (double)ev[n] + (double)k;
}

int framesOf(Timing& tm, int battle, int row, const Json& v, const std::string& where) {
    if (v.type == Json::String && v.s == "rom") {
        const int per = tm.period(battle, row);
        if (per < 1) {
            fail(where + ": \"frames\": \"rom\", but the sprite's animation has no loop");
        }
        return per;
    }
    if (v.type == Json::String) {
        return (int)frameOf(v, tm.events(battle, row, 0), -1, where);
    }
    return (int)pyInt(num(&v, "frames"));
}

void setFrame(Json& k, const std::vector<int>& ev, int frames, const std::string& where) {
    Json* f = getMut(k, "f");
    if (f != nullptr) {
        const double v = frameOf(*f, ev, frames, where);
        *f = port_json::number(v);
    }
}

template <class Fn>
void eachFList(Json& a, Fn fn) {
    for (const char* fld : {"keys", "parts", "tex", "vis"}) {
        if (Json* m = getMut(a, fld)) {
            for (auto& kv : m->fields) {
                fn(kv.second);
            }
        }
    }
    if (Json* sp = getMut(a, "sprite_parts")) {
        for (auto& kv : sp->fields) {
            if (Json* ks = getMut(kv.second, "keys")) {
                fn(*ks);
            }
        }
    }
    if (Json* e = getMut(a, "events")) {
        fn(*e);
    }
    Json* t = getMut(a, "tint");
    if (t != nullptr && t->type == Json::Array && !t->items.empty() && t->items[0].type == Json::Object) {
        fn(*t);
    }
}

void resolveDoc(Json& doc, Timing& tm, const char* name) {
    const Json* ver = get(doc, "version");
    if (ver == nullptr || ver->type != Json::Number || ver->n != kFormat) {
        fail("the poses file's version isn't " + std::to_string(kFormat));
    }
    Json* anims = getMut(doc, "anims");
    if (anims == nullptr || anims->type != Json::Object) {
        fail("no anims");
    }
    for (auto& kv : anims->fields) {
        const std::string where = std::string(name) + " " + kv.first;
        int battle;
        const int row = rowKey(kv.first, battle);
        Json& a = kv.second;
        Json* fr = getMut(a, "frames");
        if (fr == nullptr) {
            fail(where + ": no frames");
        }
        const int frames = framesOf(tm, battle, row, *fr, where);
        *fr = port_json::number(frames);
        const std::vector<int> ev = tm.events(battle, row, frames);
        eachFList(a, [&](Json& list) {
            for (auto& k : list.items) {
                setFrame(k, ev, frames, where);
            }
        });
        if (Json* rc = getMut(a, "recolor")) {
            for (auto& kv2 : rc->fields) {
                for (auto& r : kv2.second.items) {
                    if (Json* f = getMut(r, "f")) {
                        for (auto& x : f->items) {
                            x = port_json::number(frameOf(x, ev, frames, where));
                        }
                    }
                }
            }
        }
        auto rasters = [&](Json& list) {
            for (auto& k : list.items) {
                Json* r = getMut(k, "raster");
                if (r == nullptr || r->type != Json::String || r->s.size() < 2 || r->s[0] != 'c') {
                    continue;
                }
                const int c = atoi(r->s.c_str() + 1);
                const int f = (int)pyInt(numOr(k, "f", 0.0));
                const Played& p = tm.states(battle, row, f + 2);
                if (c < 0 || c >= p.count || f < 0) {
                    fail(where + ": " + r->s + ": the sprite has " + std::to_string(p.count) + " components");
                }
                *r = port_json::number(p.st[(size_t)f * p.count + c].raster);
            }
        };
        if (Json* sp = getMut(a, "sprite_parts")) {
            for (auto& kv2 : sp->fields) {
                if (Json* ks = getMut(kv2.second, "keys")) {
                    rasters(*ks);
                }
            }
        }
        if (Json* ps = getMut(a, "parts")) {
            for (auto& kv2 : ps->fields) {
                rasters(kv2.second);
            }
        }
    }
}

// -------------------------------------------------------------------------------- the rig ----

struct Rig {
    const Pm64Rig* r;
    const Pm64RigJoint* joint(const std::string& n) const {
        for (int i = 0; i < r->nJoints; i++) {
            if (n == r->joints[i].name) {
                return &r->joints[i];
            }
        }
        fail("no joint " + n + " in the rig");
    }
    int shape(const std::string& n) const {
        return joint(lstripBar(n))->shape;
    }
};

// --------------------------------------------------------------------------- natural motion (pm64_poses.py) ----

enum Ease { E_STEP, E_LINEAR, E_IN, E_OUT, E_INOUT };
int easeOf(const std::string& s) {
    if (s == "step") {
        return E_STEP;
    }
    if (s == "in") {
        return E_IN;
    }
    if (s == "out") {
        return E_OUT;
    }
    if (s == "inout") {
        return E_INOUT;
    }
    return E_LINEAR;
}
struct Pt {
    double f, v;
    int e;
};

const double kDeadT = 0.75, kDeadR = 8.0, kDeadS = 0.1;
const double kJitter = 3.5;
const double kStrideDeadT = 0.3, kStrideDeadR = 2.0, kStrideDeadS = 0.03;
const int kStrideKeys = 6;
const double kFlick = 0.6;
const double kTurn = 120.0;
const double kHold = 8;
const double kTurnFrames = 4;
const double kSnap = 150.0;

double deadOf(char ch, bool stride) {
    if (ch == 't') {
        return stride ? kStrideDeadT : kDeadT;
    }
    if (ch == 'r') {
        return stride ? kStrideDeadR : kDeadR;
    }
    return stride ? kStrideDeadS : kDeadS;
}
double partDeadOf(const char* name, bool stride) {
    if (!strcmp(name, "at")) {
        return stride ? 0.5 : 1.5;
    }
    if (!strcmp(name, "px")) {
        return stride ? 0.02 : 0.06;
    }
    if (!strcmp(name, "rz")) {
        return stride ? 3.0 : 10.0;
    }
    return stride ? 0.5 : 1.0; // z
}

double vmax(const std::vector<double>& v) {
    double m = v[0];
    for (double x : v) {
        if (x > m) {
            m = x;
        }
    }
    return m;
}
double vmin(const std::vector<double>& v) {
    double m = v[0];
    for (double x : v) {
        if (x < m) {
            m = x;
        }
    }
    return m;
}
// Python's sum() of floats (3.12 on: Neumaier's compensated sum; the first item added to the int 0 as is)
double vsum(const std::vector<double>& v) {
    if (v.empty()) {
        return 0.0;
    }
    double f = 0.0 + v[0], c = 0.0;
    for (size_t i = 1; i < v.size(); i++) {
        const double x = v[i];
        const double t = f + x;
        if (std::fabs(f) >= std::fabs(x)) {
            c += (f - t) + x;
        } else {
            c += (x - t) + f;
        }
        f = t;
    }
    if (c != 0.0 && std::isfinite(c)) {
        f += c;
    }
    return f;
}

std::vector<double> smooth121(const std::vector<double>& vals, bool loop) {
    const size_t n = vals.size();
    if (n < 3) {
        return vals;
    }
    std::vector<double> out = vals;
    for (size_t i = 0; i < n; i++) {
        if (!loop && (i == 0 || i == n - 1)) {
            continue;
        }
        const double a = vals[(i + n - 1) % n], b = vals[(i + 1) % n];
        out[i] = 0.25 * a + 0.5 * vals[i] + 0.25 * b;
    }
    return out;
}

std::vector<double> keepSwing(const std::vector<double>& vals, const std::vector<double>& sm) {
    const double m = vsum(vals) / (double)vals.size();
    const double rng = vmax(vals) - vmin(vals), srng = vmax(sm) - vmin(sm);
    if (srng <= 1e-9 || rng <= 1e-9) {
        return sm;
    }
    const double g = std::min(rng / srng, 2.0);
    std::vector<double> out;
    for (double v : sm) {
        out.push_back(m + (v - m) * g);
    }
    return out;
}

bool flicky(const std::vector<double>& vals, bool loop) {
    if ((int)vals.size() < kStrideKeys) {
        return false;
    }
    const double m = vsum(vals) / (double)vals.size();
    std::vector<double> sq;
    for (double v : vals) {
        sq.push_back((v - m) * (v - m));
    }
    const double spread = std::sqrt(vsum(sq) / (double)vals.size());
    if (spread <= 1e-9) {
        return false;
    }
    const std::vector<double> sm = smooth121(vals, loop);
    sq.clear();
    for (size_t i = 0; i < vals.size(); i++) {
        sq.push_back((vals[i] - sm[i]) * (vals[i] - sm[i]));
    }
    const double left = std::sqrt(vsum(sq) / (double)vals.size());
    return left > kFlick * spread;
}

bool jittery(const std::vector<double>& vals, bool loop) {
    const double rng = vmax(vals) - vmin(vals);
    if (rng <= 0 || vals.size() < 4) {
        return false;
    }
    std::vector<double> steps;
    for (size_t i = 1; i < vals.size(); i++) {
        steps.push_back(std::fabs(vals[i] - vals[i - 1]));
    }
    const double travel = vsum(steps) + (loop ? std::fabs(vals[0] - vals.back()) : 0.0);
    return travel > kJitter * rng;
}

std::vector<Pt> holdBigTurns(const std::vector<Pt>& cp, int frames, bool loop) {
    if (cp.size() < 2) {
        return cp;
    }
    std::vector<Pt> out;
    const size_t n = cp.size();
    for (size_t i = 0; i < n; i++) {
        const Pt c = cp[i];
        out.push_back(c);
        double f1, v1;
        if (i + 1 < n) {
            f1 = cp[i + 1].f;
            v1 = cp[i + 1].v;
        } else if (loop) {
            f1 = cp[0].f + frames;
            v1 = cp[0].v;
        } else {
            continue;
        }
        if (c.e != E_STEP && std::fabs(v1 - c.v) > kTurn && f1 - c.f >= kHold) {
            if (std::fabs(v1 - c.v) > kSnap) {
                out.back() = {c.f, c.v, E_STEP};
                continue;
            }
            const double h = f1 - kTurnFrames;
            if (h < frames) {
                out.push_back({h, c.v, c.e});
            }
        }
    }
    return out;
}

std::vector<Pt> naturalPoints(const std::vector<Pt>& cp, char ch, bool loop, bool stride, bool swing, int frames) {
    std::vector<double> vals;
    for (const Pt& p : cp) {
        vals.push_back(p.v);
    }
    if (vals.size() < 2) {
        return cp;
    }
    if (ch == 's') {
        for (double v : vals) {
            if (std::fabs(v) < 1e-6) {
                return cp;
            }
        }
        if (vmin(vals) < 0.0 && 0.0 < vmax(vals)) {
            return cp;
        }
    }
    const double dead = deadOf(ch, stride);
    bool jit = stride ? flicky(vals, loop) : jittery(vals, loop);
    if (swing && vmax(vals) - vmin(vals) >= dead) {
        jit = false;
    }
    if (vmax(vals) - vmin(vals) < dead || jit) {
        const double m = vsum(vals) / (double)vals.size();
        std::vector<Pt> out;
        for (const Pt& p : cp) {
            out.push_back({p.f, m, E_LINEAR});
        }
        return out;
    }
    std::vector<double> sm = smooth121(vals, loop);
    if (stride) {
        sm = keepSwing(vals, sm);
    }
    std::vector<Pt> out;
    for (size_t i = 0; i < cp.size(); i++) {
        out.push_back({cp[i].f, sm[i], E_INOUT});
    }
    return ch == 'r' && !stride ? holdBigTurns(out, frames, loop) : out;
}

// a joint's turn keys each the short way round from the key before
struct Pt3 {
    double f;
    double v[3];
    int e;
};
std::vector<Pt3> unwrapTurns(const std::vector<Pt3>& pts, bool loop) {
    std::vector<Pt3> out;
    const double* prev = nullptr;
    for (const Pt3& p : pts) {
        Pt3 q = p;
        if (prev != nullptr) {
            for (int c = 0; c < 3; c++) {
                while (q.v[c] - prev[c] > 180.0) {
                    q.v[c] -= 360.0;
                }
                while (q.v[c] - prev[c] < -180.0) {
                    q.v[c] += 360.0;
                }
            }
        }
        out.push_back(q);
        prev = out.back().v;
    }
    if (loop && !out.empty()) {
        for (int c = 0; c < 3; c++) {
            if (std::fabs(out.back().v[c] - out[0].v[c]) > 180.0) {
                for (size_t i = 0; i < out.size(); i++) {
                    out[i].v[c] = pts[i].v[c];
                }
            }
        }
    }
    return out;
}

bool hasCh(const Json& k, char ch) {
    const char n[2] = {ch, 0};
    return get(k, n) != nullptr;
}
void chOf(const Json& k, char ch, double out[3]) {
    const char n[2] = {ch, 0};
    const auto& it = items(get(k, n));
    for (int c = 0; c < 3; c++) {
        out[c] = c < (int)it.size() ? num(&it[c], n) : 0.0;
    }
}

bool planeSwap(const std::vector<const Json*>& keys) {
    std::vector<std::array<double, 3>> rs;
    double held[3] = {0.0, 0.0, 0.0};
    for (const Json* k : keys) {
        if (hasCh(*k, 'r')) {
            chOf(*k, 'r', held);
        }
        rs.push_back({held[0], held[1], held[2]});
    }
    for (int c = 0; c < 2; c++) {
        for (size_t i = 0; i + 1 < rs.size(); i++) {
            const double a = rs[i][c], b = rs[i + 1][c];
            if (std::fabs(b - a) > 40.0 && std::max(std::fabs(a), std::fabs(b)) > 45.0) {
                return true;
            }
        }
    }
    return false;
}

std::vector<const Json*> sortedByF(const std::vector<Json>& ks) {
    std::vector<const Json*> out;
    for (const auto& k : ks) {
        out.push_back(&k);
    }
    std::stable_sort(out.begin(), out.end(),
                     [](const Json* a, const Json* b) { return numOr(*a, "f", 0) < numOr(*b, "f", 0); });
    return out;
}

bool snapRow(const Json& a) {
    std::vector<double> fs;
    const Json* keys = get(a, "keys");
    if (keys != nullptr) {
        for (const auto& kv : keys->fields) {
            for (const auto& k : kv.second.items) {
                fs.push_back(num(get(k, "f"), "f"));
            }
        }
    }
    std::sort(fs.begin(), fs.end());
    fs.erase(std::unique(fs.begin(), fs.end()), fs.end());
    if (fs.size() < 2) {
        return false;
    }
    double mn = fs[1] - fs[0];
    for (size_t i = 1; i + 1 < fs.size(); i++) {
        mn = std::min(mn, fs[i + 1] - fs[i]);
    }
    if (mn < kHold) {
        return false;
    }
    std::vector<std::string> hidden;
    if (const Json* sp = get(a, "sprite_parts")) {
        for (const auto& kv : sp->fields) {
            if (const Json* h = get(kv.second, "hides")) {
                for (const auto& j : items(h)) {
                    if (j.type == Json::String) {
                        hidden.push_back(j.s);
                    }
                }
            }
        }
    }
    for (const auto& kv : keys->fields) {
        if (std::find(hidden.begin(), hidden.end(), kv.first) != hidden.end()) {
            continue;
        }
        const std::vector<const Json*> ks = sortedByF(kv.second.items);
        std::vector<Pt3> pts;
        double held[3] = {0.0, 0.0, 0.0};
        for (const Json* k : ks) {
            if (hasCh(*k, 'r')) {
                chOf(*k, 'r', held);
            }
            pts.push_back({num(get(*k, "f"), "f"), {held[0], held[1], held[2]}, E_LINEAR});
        }
        const std::vector<Pt3> u = unwrapTurns(pts, false);
        for (size_t i = 0; i + 1 < u.size(); i++) {
            for (int c = 0; c < 3; c++) {
                if (std::fabs(u[i + 1].v[c] - u[i].v[c]) > kSnap) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool naturalOn(const Json& doc, const Json& a) {
    const Json* v = get(a, "natural");
    if (v == nullptr) {
        v = get(doc, "natural");
    }
    return !isFalse(v);
}

bool wordAt(const std::string& s, size_t i, size_t len) {
    auto w = [](char c) { return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; };
    return (i == 0 || !w(s[i - 1])) && (i + len >= s.size() || !w(s[i + len]));
}
bool isStride(const Json& a) {
    const Json* st = get(a, "stride");
    if (st != nullptr) {
        return truthy(st);
    }
    const std::string s = strOr(a, "pm64", "");
    // (pm64_poses.py: \b\w*(Walk|Run)\w*\b, or the word A_WALK / A_RUN)
    if (s.find("Walk") != std::string::npos || s.find("Run") != std::string::npos) {
        return true;
    }
    for (const char* w : {"A_WALK", "A_RUN"}) {
        for (size_t i = s.find(w); i != std::string::npos; i = s.find(w, i + 1)) {
            if (wordAt(s, i, strlen(w))) {
                return true;
            }
        }
    }
    return false;
}

// ------------------------------------------------------------------------------- track_points ----

double easeU(int e, double u) {
    switch (e) {
    case E_STEP:
        return 0.0;
    case E_IN:
        return u * u;
    case E_OUT:
        return 1.0 - (1.0 - u) * (1.0 - u);
    case E_INOUT:
        return u < 0.5 ? 2 * u * u : 1.0 - 2 * (1.0 - u) * (1.0 - u);
    }
    return u;
}

std::vector<Pt> extOf(const std::vector<Pt>& pts, int frames, bool loop, bool after) {
    if (loop && pts.size() > 1) {
        std::vector<Pt> ext;
        ext.push_back({pts.back().f - frames, pts.back().v, pts.back().e});
        ext.insert(ext.end(), pts.begin(), pts.end());
        if (after) {
            ext.push_back({pts[0].f + frames, pts[0].v, pts[0].e});
        }
        return ext;
    }
    return pts;
}

double trackValue(const std::vector<Pt>& pts, double t, int frames, bool loop) {
    const std::vector<Pt> ext = extOf(pts, frames, loop, true);
    if (t <= ext[0].f) {
        return ext[0].v;
    }
    if (t >= ext.back().f) {
        return ext.back().v;
    }
    size_t j = 0;
    while (ext[j + 1].f <= t) {
        j++;
    }
    const Pt& a = ext[j];
    const Pt& b = ext[j + 1];
    const double u = b.f > a.f ? easeU(a.e, (t - a.f) / (b.f - a.f)) : 0.0;
    return a.v + (b.v - a.v) * u;
}

int trackEaseAt(const std::vector<Pt>& pts, double t, int frames, bool loop) {
    const std::vector<Pt> ext = extOf(pts, frames, loop, false);
    int e = ext[0].e;
    for (const Pt& p : ext) {
        if (p.f <= t) {
            e = p.e;
        }
    }
    return e;
}

// recipe points: (t, v, ease: 1 linear, 2 step)
std::vector<PortRecipePoint> trackPoints(const std::vector<Pt>& pts, int frames, bool loop) {
    bool flat = true;
    for (const Pt& p : pts) {
        if (!(std::fabs(p.v - pts[0].v) < 1e-9)) {
            flat = false;
        }
    }
    if (flat) {
        return {{0.0, pts[0].v, 1}};
    }
    std::vector<double> times{0.0, (double)frames};
    for (const Pt& p : pts) {
        if (0 <= p.f && p.f <= frames) {
            times.push_back(p.f);
        }
    }
    const std::vector<Pt> ext = extOf(pts, frames, loop, true);
    for (size_t j = 0; j + 1 < ext.size(); j++) {
        const double f0 = ext[j].f, f1 = ext[j + 1].f;
        const int e0 = ext[j].e;
        if (e0 == E_IN || e0 == E_OUT || e0 == E_INOUT) {
            for (long t = (long)std::floor(f0) + 1; t < (long)std::ceil(f1); t++) {
                if (0 <= t && t <= frames) {
                    times.push_back((double)t);
                }
            }
        }
    }
    std::sort(times.begin(), times.end());
    times.erase(std::unique(times.begin(), times.end()), times.end());
    std::vector<PortRecipePoint> out;
    for (double t : times) {
        const int e = trackEaseAt(pts, t, frames, loop);
        out.push_back({t, pyRound(trackValue(pts, t, frames, loop), 5), e == E_STEP ? 2 : 1});
    }
    return out;
}

// ----------------------------------------------------------------------------------- the tables ----

const char kChannels[3] = {'t', 'r', 's'};
const char* const kChannelNames[3][3] = {{"tx", "ty", "tz"}, {"rx", "ry", "rz"}, {"sx", "sy", "sz"}};
const char* const kChannelOrder[9] = {"tx", "ty", "tz", "sx", "sy", "sz", "rx", "ry", "rz"};
int channelIndex(const std::string& c) {
    for (int i = 0; i < 9; i++) {
        if (c == kChannelOrder[i]) {
            return i;
        }
    }
    fail("no channel " + c);
}

enum { EXTRA_TEX = 0, EXTRA_SHOW = 1, EXTRA_TINT = 3 };
enum { R_RECT = 1, R_IN_ELLIPSE = 2, R_OUT_ELLIPSE = 4, R_LUMA = 8, R_NEAR = 16, R_TICKS = 32 };
enum { A_RGB, A_CLEAR, A_BASE, A_GRAY, A_PALETTE, A_WARP, A_TIMES };
enum { P_FLIP = 1, P_OFF = 2, P_SMOOTH = 4 };
const float kIdent[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}};

// what is made: plain arrays and a string pool, the pointers set last (link), so they can be kept in a file
struct Built {
    std::string pool;
    uint32_t model = 0;
    std::vector<PortRecipePoint> points;
    std::vector<PortRecipeTrack> tracks;
    std::vector<uint32_t> trackGroup;
    std::vector<PortRecipeAnim> anims;
    std::vector<uint32_t> animName, animFrom, animFromModel; // (UINT32_MAX: none)
    std::vector<Pm64PoseRow> rows;
    std::vector<uint32_t> rowAnim;
    std::vector<Pm64PoseEvent> events;
    std::vector<uint32_t> eventWhat;
    std::vector<Pm64PoseExtra> extras;
    std::vector<Pm64PosePart> parts;
    std::vector<Pm64PoseRule> rules;
    std::vector<int32_t> ruleWarp; // (-1: none; else the first knot's float in warps)
    std::vector<float> warps;
    PortRecipe recipe{};
    Pm64Poses poses{};
    bool fromRom = false;

    uint32_t str(const std::string& s) {
        const uint32_t at = (uint32_t)pool.size();
        pool += s;
        pool += '\0';
        return at;
    }
    void link() {
        const char* p = pool.c_str();
        for (size_t i = 0; i < tracks.size(); i++) {
            tracks[i].group = p + trackGroup[i];
        }
        for (size_t i = 0; i < anims.size(); i++) {
            anims[i].name = p + animName[i];
            anims[i].from = p + animFrom[i];
            anims[i].fromModel = animFromModel[i] == UINT32_MAX ? nullptr : p + animFromModel[i];
        }
        for (size_t i = 0; i < rows.size(); i++) {
            rows[i].anim = p + rowAnim[i];
        }
        for (size_t i = 0; i < events.size(); i++) {
            events[i].what = p + eventWhat[i];
        }
        for (size_t i = 0; i < rules.size(); i++) {
            rules[i].warp = ruleWarp[i] < 0 ? nullptr : warps.data() + ruleWarp[i];
        }
        recipe.model = p + model;
        recipe.anims = anims.data();
        recipe.nAnims = (int)anims.size();
        recipe.tracks = tracks.data();
        recipe.points = points.data();
        poses.recipe = &recipe;
        poses.rows = rows.data();
        poses.nRows = (int)rows.size();
        poses.events = events.data();
        poses.extras = extras.data();
        poses.parts = parts.data();
        poses.rules = rules.data();
    }
};

// an ordered map as Python's dict: a key set again keeps its place
template <class V>
struct Ordered {
    std::vector<std::pair<std::string, V>> items;
    V& at(const std::string& k) {
        for (auto& kv : items) {
            if (kv.first == k) {
                return kv.second;
            }
        }
        items.emplace_back(k, V{});
        return items.back().second;
    }
};

struct RowOut {
    int battle, row;
    std::string anim;
    int frames;
    bool loop, exact, keep;
    std::vector<std::pair<int, std::string>> events;
    std::vector<Pm64PoseExtra> extras;
    unsigned char tint[4];
    std::vector<Pm64PosePart> parts;
    std::vector<std::pair<Pm64PoseRule, std::vector<float>>> rules;
};

unsigned bits(const Json* v) {
    unsigned b = 0;
    for (const auto& x : items(v)) {
        b |= 1u << (int)pyInt(num(&x, "a bit"));
    }
    return b;
}

std::pair<std::string, double> faceOf(const Json& a) {
    std::string src = "Z_1";
    double fr = 0.0;
    const Json* face = get(a, "face");
    if (truthy(face)) {
        const std::string s = face->type == Json::String ? face->s : port_json::dump(*face);
        const size_t at = s.find('@');
        src = s.substr(0, at);
        const std::string ff = at == std::string::npos ? "" : s.substr(at + 1);
        fr = ff.empty() ? 0.0 : strtod(ff.c_str(), nullptr);
    }
    return {src, fr};
}

// joint keys, the mouth pinned shut where the file says (mouth_keys)
Ordered<std::vector<Json>> mouthKeys(const Json& doc, const Json& a, const std::string& src) {
    Ordered<std::vector<Json>> keys;
    if (const Json* ks = get(a, "keys")) {
        for (const auto& kv : ks->fields) {
            keys.at(kv.first) = kv.second.items;
        }
    }
    const Json* m = get(doc, "mouth");
    if (!truthy(m) || truthy(get(a, "mouth_open")) || strOr(*m, "base", "Z_1") != src) {
        return keys;
    }
    const Json* joints = get(*m, "joints");
    std::vector<std::string> texed;
    if (const Json* tex = get(a, "tex")) {
        for (const auto& kv : tex->fields) {
            texed.push_back(kv.first);
        }
    }
    for (const auto& kv : keys.items) {
        for (const auto& k : kv.second) {
            if (truthy(get(k, "tex"))) {
                texed.push_back(kv.first);
                break;
            }
        }
    }
    if (joints != nullptr) {
        for (const auto& kv : joints->fields) {
            if (std::find(texed.begin(), texed.end(), kv.first) != texed.end()) {
                return keys;
            }
        }
        for (const auto& kv : joints->fields) {
            Json k = port_json::object();
            k.fields.push_back({"f", port_json::number(0)});
            k.fields.push_back({"ease", port_json::string("linear")});
            for (const auto& ch : kv.second.fields) {
                k.fields.push_back(ch);
            }
            keys.at(kv.first) = std::vector<Json>{k};
        }
    }
    return keys;
}

int slotOf(const std::string& name, const Rig& rig) {
    bool digits = !name.empty();
    for (char c : name) {
        if (c < '0' || c > '9') {
            digits = false;
        }
    }
    if (digits) {
        return atoi(name.c_str());
    }
    const int s = rig.joint(lstripBar(name))->slot;
    if (s < 0) {
        fail("tex " + name + ": not a slot number, nor a joint with a texture");
    }
    return s;
}

std::vector<Pm64PoseExtra> extrasOf(const Json& a, const Rig& rig) {
    std::vector<Pm64PoseExtra> ex;
    std::map<int, std::map<int, int>> tex;
    if (const Json* t = get(a, "tex")) {
        for (const auto& kv : t->fields) {
            for (const auto& k : kv.second.items) {
                tex[slotOf(kv.first, rig)][(int)pyInt(num(get(k, "f"), "f"))] = (int)pyInt(num(get(k, "frame"), "frame"));
            }
        }
    }
    if (const Json* ks = get(a, "keys")) {
        for (const auto& kv : ks->fields) {
            for (const auto& k : kv.second.items) {
                if (const Json* t = get(k, "tex")) {
                    for (const auto& tv : t->fields) {
                        tex[slotOf(tv.first, rig)][(int)pyInt(num(get(k, "f"), "f"))] = (int)pyInt(num(&tv.second, "tex"));
                    }
                }
            }
        }
    }
    for (const auto& st : tex) {
        for (const auto& fv : st.second) {
            ex.push_back({(short)fv.first, EXTRA_TEX, (short)st.first, fv.second});
        }
    }
    std::map<int, std::map<int, int>> on;
    for (const auto& fv : {std::make_pair("show", 1), std::make_pair("hide", 0)}) {
        for (const auto& j : items(get(a, fv.first))) {
            on[rig.joint(lstripBar(j.s))->vis][0] = fv.second;
        }
    }
    if (const Json* vis = get(a, "vis")) {
        for (const auto& kv : vis->fields) {
            for (const auto& k : kv.second.items) {
                const Json* o = get(k, "on");
                on[rig.joint(lstripBar(kv.first))->vis][(int)pyInt(num(get(k, "f"), "f"))] =
                    (o == nullptr || truthy(o)) ? 1 : 0;
            }
        }
    }
    if (const Json* sp = get(a, "sprite_parts")) {
        for (const auto& kv : sp->fields) {
            for (const auto& j : items(get(kv.second, "hides"))) {
                on[rig.joint(lstripBar(j.s))->vis] = {{0, 0}};
            }
        }
    }
    for (const auto& tv : on) {
        for (const auto& fv : tv.second) {
            ex.push_back({(short)fv.first, EXTRA_SHOW, (short)tv.first, fv.second});
        }
    }
    const Json* t = get(a, "tint");
    if (t != nullptr && t->type == Json::Array && !t->items.empty() && t->items[0].type == Json::Object) {
        std::vector<const Json*> ks = sortedByF(t->items);
        for (const Json* k : ks) {
            const Json* c = get(*k, "rgb");
            int v = -1;
            if (truthy(c)) {
                v = ((int)pyInt(num(&c->items[0], "rgb")) << 16) | ((int)pyInt(num(&c->items[1], "rgb")) << 8) |
                    (int)pyInt(num(&c->items[2], "rgb"));
            }
            ex.push_back({(short)pyInt(num(get(*k, "f"), "f")), EXTRA_TINT, 0, v});
        }
    }
    return ex;
}

struct Track {
    std::string name, plane;
    bool legacy;
    const Json* tr; // (sprite_parts' entry)
    std::vector<Json> keys;
};
std::vector<Track> spriteTracks(const Json& a) {
    std::vector<Track> out;
    if (const Json* sp = get(a, "sprite_parts")) {
        for (const auto& kv : sp->fields) {
            const Json* pl = get(kv.second, "plane");
            out.push_back({kv.first, truthy(pl) ? pl->s : "", false, &kv.second, items(get(kv.second, "keys"))});
        }
    }
    if (const Json* ps = get(a, "parts")) {
        for (const auto& kv : ps->fields) {
            Track t{"parts:" + kv.first, kv.first, true, nullptr, {}};
            for (const auto& k : kv.second.items) {
                Json q = k;
                const Json* r = get(k, "raster");
                const bool frame = r == nullptr || (r->type == Json::String && r->s == "frame");
                if (frame || (r->type == Json::Number && r->n == -1)) {
                    if (Json* rr = getMut(q, "raster")) {
                        *rr = port_json::string("frame");
                    } else {
                        q.fields.push_back({"raster", port_json::string("frame")});
                    }
                }
                t.keys.push_back(q);
            }
            out.push_back(t);
        }
    }
    return out;
}

// copy of a key with "f" set (dict(k, f=...))
Json withF(const Json& k, double f) {
    Json q = k;
    if (Json* ff = getMut(q, "f")) {
        *ff = port_json::number(f);
    } else {
        q.fields.push_back({"f", port_json::number(f)});
    }
    return q;
}

std::vector<Json> naturalPartKeys(std::vector<Json> keys, bool loop, bool stride, int frames, bool haveFrames) {
    if (keys.size() < 2) {
        return keys;
    }
    struct Field {
        const char* name;
        int n;
    };
    for (const Field fld : {Field{"at", 2}, Field{"px", 2}, Field{"rz", 1}, Field{"z", 1}}) {
        bool any = false;
        for (const auto& k : keys) {
            any = any || get(k, fld.name) != nullptr;
        }
        if (!any) {
            continue;
        }
        std::vector<std::array<double, 2>> cur;
        std::array<double, 2> held = !strcmp(fld.name, "px") ? std::array<double, 2>{0.5, 0.5}
                                                             : std::array<double, 2>{0.0, 0.0};
        for (const auto& k : keys) {
            const Json* v = get(k, fld.name);
            if (v != nullptr) {
                if (fld.n == 2) {
                    held = {num(&v->items.at(0), fld.name), num(&v->items.at(1), fld.name)};
                } else {
                    held = {num(v, fld.name), 0.0};
                }
            }
            cur.push_back(held);
        }
        for (int c = 0; c < fld.n; c++) {
            std::vector<double> vals;
            for (const auto& v : cur) {
                vals.push_back(v[c]);
            }
            const double dead = partDeadOf(fld.name, stride);
            const bool jit = stride ? flicky(vals, loop) : jittery(vals, loop);
            if (vmax(vals) - vmin(vals) < dead || jit) {
                const double m = vsum(vals) / (double)vals.size();
                vals.assign(vals.size(), m);
            } else {
                std::vector<double> sm = smooth121(vals, loop);
                vals = stride ? keepSwing(vals, sm) : sm;
            }
            for (size_t i = 0; i < vals.size(); i++) {
                cur[i][c] = vals[i];
            }
        }
        for (size_t i = 0; i < keys.size(); i++) {
            Json v;
            if (fld.n == 2) {
                v = port_json::array({port_json::number(pyRound(cur[i][0], 4)), port_json::number(pyRound(cur[i][1], 4))});
            } else {
                v = port_json::number(pyRound(cur[i][0], 4));
            }
            if (Json* have = getMut(keys[i], fld.name)) {
                *have = v;
            } else {
                keys[i].fields.push_back({fld.name, v});
            }
        }
    }
    if (haveFrames && !stride) {
        std::vector<Json> out;
        for (size_t i = 0; i < keys.size(); i++) {
            const Json& k = keys[i];
            out.push_back(k);
            Json nxt;
            if (i + 1 < keys.size()) {
                nxt = keys[i + 1];
            } else if (loop) {
                nxt = withF(keys[0], numOr(keys[0], "f", 0) + frames);
            } else {
                continue;
            }
            const double d = std::fabs(numOr(nxt, "rz", 0.0) - numOr(k, "rz", 0.0));
            const double nf = numOr(nxt, "f", 0), kf = numOr(k, "f", 0);
            if (d > kTurn && nf - kf >= kHold && nf - kTurnFrames < frames) {
                const bool big = d > kSnap;
                out.push_back(withF(k, nf - (big ? 1 : kTurnFrames)));
            }
        }
        keys = out;
    }
    return keys;
}

const Pm64RigRest* restOf(const Rig& rig, const Json& a, const std::string& joint) {
    const std::string j = joint == "root" ? std::string(rig.r->tops[0]) : lstripBar(joint);
    std::string src = "Z_1";
    double fr = 0.0;
    if (truthy(get(a, "face")) && !truthy(get(a, "from_model"))) {
        std::tie(src, fr) = faceOf(a);
    }
    for (int i = 0; i < rig.r->nRests; i++) {
        const Pm64RigRest& r = rig.r->rests[i];
        if (j == r.joint && src == r.from && fr == r.frame) {
            return &r;
        }
    }
    fail("no rest for a quad following " + j + " from " + src + " (pm64_poses.py write)");
}

std::vector<Pm64PosePart> partsOf(const Json& a, const Rig& rig) {
    std::vector<Pm64PosePart> out;
    const std::vector<Track> tracks = spriteTracks(a);
    const bool natural = !isFalse(get(a, "natural"));
    const bool loop = truthy(get(a, "loop")) || get(a, "loop") == nullptr;
    const int frames = (int)pyInt(num(get(a, "frames"), "frames"));
    for (size_t t = 0; t < tracks.size(); t++) {
        const Track& tr = tracks[t];
        const std::string j = tr.plane.empty() ? "" : lstripBar(tr.plane);
        std::string fol;
        if (!tr.legacy) {
            const Json* f = get(*tr.tr, "follow");
            if (truthy(f)) {
                fol = f->s;
            }
        }
        int jo = -1;
        const float(*rest)[4] = kIdent;
        if (!fol.empty() && j.empty()) {
            const Pm64RigRest* r = restOf(rig, a, fol);
            jo = r->group;
            rest = r->rest;
        }
        int fm = 0;
        bool smooth = false;
        if (!tr.legacy) {
            const std::string m = strOr(*tr.tr, "follow_mode", "full");
            fm = m == "translate" ? 1 : m == "translate_scale" ? 2 : 0;
            smooth = truthy(get(*tr.tr, "smooth")) && j.empty();
        }
        std::vector<Json> ks;
        for (const Json* k : sortedByF(tr.keys)) {
            ks.push_back(*k);
        }
        if (!fol.empty() && j.empty() && natural && snapRow(a)) {
            std::vector<Json> seq;
            for (size_t i = 0; i < ks.size(); i++) {
                seq.push_back(ks[i]);
                const double kf = numOr(ks[i], "f", 0);
                bool have = true;
                double nf = 0;
                if (i + 1 < ks.size()) {
                    nf = numOr(ks[i + 1], "f", 0);
                } else if (loop) {
                    nf = numOr(ks[0], "f", 0) + frames;
                } else {
                    have = false;
                }
                if (have && nf - kf > 1 && nf - 1 < frames) {
                    seq.push_back(withF(ks[i], nf - 1));
                }
            }
            ks = seq;
        } else if (!fol.empty() && j.empty() && natural) {
            ks = naturalPartKeys(ks, loop, isStride(a), frames, true);
        }
        for (const Json& k : ks) {
            Pm64PosePart q{};
            const Json* r = get(k, "raster");
            const bool rFrame = r == nullptr || (r->type == Json::String && r->s == "frame");
            const bool rNone = r != nullptr && r->type == Json::Null;
            const bool rMinus = r != nullptr && r->type == Json::Number && r->n == -1;
            const Json* pal = get(k, "palette");
            const std::string pals = pal == nullptr ? (rFrame ? "frame" : "own")
                                                    : pal->type == Json::String ? pal->s : "";
            const bool off = truthy(get(k, "off")) || rMinus || rNone;
            q.f = (short)pyInt(numOr(k, "f", 0));
            q.track = (short)t;
            q.shape = j.empty() ? -1 : (short)rig.joint(j)->shape;
            q.raster = (rFrame || rNone || rMinus) ? -1 : (short)pyInt(num(r, "raster"));
            q.component = (signed char)pyInt(numOr(k, "component", 0));
            q.flags = (unsigned char)((truthy(get(k, "flip")) ? P_FLIP : 0) | (off ? P_OFF : 0) | (smooth ? P_SMOOTH : 0));
            q.palette = pals == "frame" ? -2 : pals == "own" ? -1 : (short)pyInt(num(pal, "palette"));
            const Json* idx = get(k, "idx");
            q.mask = (unsigned short)bits(idx != nullptr ? idx : get(k, "mask"));
            q.edge = (unsigned short)bits(get(k, "edge"));
            const Json* nn = get(k, "edge_not_near");
            q.notNear = (unsigned short)bits(nn != nullptr ? nn : get(k, "not_near"));
            const auto& rect = items(get(k, "rect"));
            for (int i = 0; i < 4; i++) {
                q.rect[i] = truthy(get(k, "rect")) ? (short)pyInt(num(&rect.at(i), "rect")) : 0;
            }
            if (!j.empty()) {
                for (int i = 0; i < 4; i++) {
                    q.uv[i] = rig.joint(j)->uv[i];
                }
            } else {
                q.uv[0] = q.uv[1] = 0.0f;
                q.uv[2] = q.uv[3] = 1.0f;
            }
            const Json* at = get(k, "at");
            const Json* px = get(k, "px");
            for (int i = 0; i < 2; i++) {
                q.at[i] = toFloat(truthy(at) ? num(&at->items.at(i), "at") : 0.0);
                q.px[i] = toFloat(truthy(px) ? num(&px->items.at(i), "px") : 0.5);
            }
            q.z = toFloat(numOr(k, "z", 0.0));
            q.rz = toFloat(numOr(k, "rz", 0.0));
            q.joint = (short)jo;
            memcpy(q.rest, rest, sizeof(q.rest));
            q.followMode = (unsigned char)fm;
            if (smooth) {
                const Json* w = get(k, "whole");
                for (int i = 0; i < 4; i++) {
                    q.whole[i] = truthy(w) ? (short)pyInt(num(&w->items.at(i), "whole")) : 0;
                }
                const auto& tone = items(get(k, "tone"));
                if (tone.size() > 8) {
                    fail("a tone of over 8 colours");
                }
                for (size_t i = 0; i < tone.size(); i++) {
                    for (int c = 0; c < 4; c++) {
                        q.tone[i][c] = (unsigned char)pyInt(num(&tone[i].items.at(c), "tone"));
                    }
                }
            }
            out.push_back(q);
        }
    }
    return out;
}

std::vector<std::pair<Pm64PoseRule, std::vector<float>>> rulesOf(const Json& doc, const Json& a, const Rig& rig) {
    std::vector<std::pair<Pm64PoseRule, std::vector<float>>> out;
    const std::pair<int, const Json*> srcs[2] = {{1, get(doc, "texture_edits")}, {0, get(a, "recolor")}};
    for (const auto& src : srcs) {
        if (src.second == nullptr) {
            continue;
        }
        for (const auto& kv : src.second->fields) {
            const int shape = kv.first == "*" ? -1 : rig.shape(kv.first);
            for (const auto& r : kv.second.items) {
                Pm64PoseRule q{};
                std::vector<float> warp;
                int when = 0;
                float box[4] = {0, 0, 0, 0}, ell[4] = {0, 0, 0, 0};
                if (const Json* rc = get(r, "rect")) {
                    when |= R_RECT;
                    for (int i = 0; i < 4; i++) {
                        box[i] = toFloat(num(&rc->items.at(i), "rect"));
                    }
                }
                for (const auto& fb : {std::make_pair("inside_ellipse", (int)R_IN_ELLIPSE),
                                       std::make_pair("outside_ellipse", (int)R_OUT_ELLIPSE)}) {
                    if (const Json* e = get(r, fb.first)) {
                        when |= fb.second;
                        for (int i = 0; i < 4; i++) {
                            ell[i] = toFloat(num(&e->items.at(i), fb.first));
                        }
                    }
                }
                const int lo = (int)pyInt(numOr(r, "luma_min", 0)), hi = (int)pyInt(numOr(r, "luma_max", 255));
                if (get(r, "luma_min") != nullptr || get(r, "luma_max") != nullptr) {
                    when |= R_LUMA;
                }
                const auto& near = items(get(r, "near"));
                const size_t nNear = std::min<size_t>(near.size(), 4);
                if (nNear > 0) {
                    when |= R_NEAR;
                }
                int f0 = 0, f1 = 0;
                if (const Json* f = get(r, "f")) {
                    when |= R_TICKS;
                    f0 = (int)pyInt(num(&f->items.at(0), "f"));
                    f1 = (int)pyInt(num(&f->items.at(1), "f"));
                }
                int act = A_RGB, comp = 0, pf = -1, pt = -2;
                int rgb[3] = {0, 0, 0};
                std::vector<std::pair<int, int>> gray;
                const Json* to = get(r, "to");
                if (const Json* w = get(r, "warp")) {
                    act = A_WARP;
                    const Json* c = get(*w, "centre");
                    box[0] = toFloat(num(&c->items.at(0), "centre"));
                    box[1] = toFloat(num(&c->items.at(1), "centre"));
                    box[2] = box[3] = 0.0f;
                    std::vector<std::array<double, 5>> knots;
                    for (const auto& kn : items(get(*w, "knots"))) {
                        const auto& v = kn.items;
                        knots.push_back({pyMod(num(&v.at(0), "knot"), 360.0), pyMod(num(&v.at(1), "knot"), 360.0),
                                         num(&v.at(2), "knot"), v.size() > 3 ? num(&v[3], "knot") : 0.0,
                                         v.size() > 4 ? num(&v[4], "knot") : 0.0});
                    }
                    std::stable_sort(knots.begin(), knots.end(),
                                     [](const std::array<double, 5>& x, const std::array<double, 5>& y) { return x[0] < y[0]; });
                    for (const auto& kn : knots) {
                        for (double x : kn) {
                            warp.push_back(toFloat(x));
                        }
                    }
                } else if (const Json* tm = get(r, "times")) {
                    act = A_TIMES;
                    for (int i = 0; i < 3 && i < (int)tm->items.size(); i++) {
                        rgb[i] = (int)pyInt(num(&tm->items[i], "times"));
                    }
                } else if (const Json* tg = get(r, "to_gray")) {
                    act = A_GRAY;
                    for (size_t i = 0; i < tg->items.size() && i < 8; i++) {
                        gray.push_back({(int)pyInt(num(&tg->items[i].items.at(0), "to_gray")),
                                        (int)pyInt(num(&tg->items[i].items.at(1), "to_gray"))});
                    }
                } else if (const Json* tp = get(r, "to_palette")) {
                    act = A_PALETTE;
                    comp = (int)pyInt(numOr(*tp, "component", 0));
                    const Json* fr = get(*tp, "from");
                    pf = fr != nullptr && fr->type == Json::String && fr->s == "own" ? -1 : (int)pyInt(numOr(*tp, "from", 0));
                    const Json* tt = get(*tp, "to");
                    pt = tt == nullptr || (tt->type == Json::String && tt->s == "frame") ? -2 : (int)pyInt(num(tt, "to"));
                } else if (to != nullptr && to->type == Json::String && to->s == "clear") {
                    act = A_CLEAR;
                } else if (to != nullptr && to->type == Json::String && to->s == "base") {
                    act = A_BASE;
                } else {
                    for (int i = 0; i < 3; i++) {
                        rgb[i] = (int)pyInt(num(&items(to).at(i), "to"));
                    }
                }
                q.shape = (short)shape;
                q.when = (unsigned char)when;
                q.act = (unsigned char)act;
                memcpy(q.box, box, sizeof(box));
                memcpy(q.ell, ell, sizeof(ell));
                q.lumaMin = (short)lo;
                q.lumaMax = (short)hi;
                q.nNear = (unsigned char)nNear;
                q.tol = (unsigned char)std::min<long>(pyInt(numOr(r, "tol", 24)), 255);
                for (size_t i = 0; i < nNear; i++) {
                    for (int c = 0; c < 3; c++) {
                        q.nearC[i][c] = (unsigned char)pyInt(num(&near[i].items.at(c), "near"));
                    }
                }
                for (int c = 0; c < 3; c++) {
                    q.rgb[c] = (unsigned char)rgb[c];
                }
                q.nGray = (unsigned char)gray.size();
                for (size_t i = 0; i < gray.size(); i++) {
                    q.gray[i][0] = (unsigned char)gray[i].first;
                    q.gray[i][1] = (unsigned char)gray[i].second;
                }
                q.comp = (signed char)comp;
                q.palFrom = (short)pf;
                q.palTo = (short)pt;
                q.pre = (unsigned char)src.first;
                q.f0 = (short)f0;
                q.f1 = (short)f1;
                q.nWarp = (unsigned char)(warp.size() / 5);
                out.push_back({q, warp});
            }
        }
    }
    return out;
}

void make(Json& doc, const Rig& rig, Built& b) {
    const Json* anims = get(doc, "anims");
    std::vector<std::pair<int, int>> spriteRows, approved;
    for (const auto& k : items(get(doc, "sprite_rows"))) {
        int bt;
        const int r = rowKey(k.s, bt);
        spriteRows.push_back({bt, r});
    }
    bool approvedAll = false;
    for (const auto& k : items(get(doc, "approved_rows"))) {
        if (k.type == Json::String && k.s == "*") {
            approvedAll = true;
        } else {
            int bt;
            const int r = rowKey(k.s, bt);
            approved.push_back({bt, r});
        }
    }
    std::vector<RowOut> table;
    for (const auto& kv : anims->fields) {
        const Json& a = kv.second;
        int battle;
        const int row = rowKey(kv.first, battle);
        const int frames = (int)pyInt(num(get(a, "frames"), "frames"));
        const bool loop = get(a, "loop") == nullptr || truthy(get(a, "loop"));
        const auto face = faceOf(a);
        const std::string src = face.first;
        const double rng = face.second;
        Ordered<Ordered<std::vector<PortRecipePoint>>> add;
        const Ordered<std::vector<Json>> mk = mouthKeys(doc, a, src);
        const bool stride = isStride(a), snap = snapRow(a), natural = naturalOn(doc, a);
        for (const auto& jk : mk.items) {
            const std::string& joint = jk.first;
            std::vector<std::string> groups;
            if (joint == "root") {
                for (int i = 0; i < rig.r->nTops; i++) {
                    groups.push_back(rig.r->tops[i]);
                }
            } else {
                groups.push_back(joint);
            }
            const std::vector<const Json*> keys = sortedByF(jk.second);
            const bool swap = planeSwap(keys) || snap;
            for (int ci = 0; ci < 3; ci++) {
                const char ch = kChannels[ci];
                bool any = false;
                for (const Json* k : keys) {
                    any = any || hasCh(*k, ch);
                }
                if (!any) {
                    continue;
                }
                std::vector<Pt3> pts;
                double held[3];
                for (int c = 0; c < 3; c++) {
                    held[c] = ch == 's' ? 1.0 : 0.0;
                }
                for (const Json* k : keys) {
                    if (hasCh(*k, ch)) {
                        chOf(*k, ch, held);
                    }
                    pts.push_back({num(get(*k, "f"), "f"), {held[0], held[1], held[2]}, easeOf(strOr(*k, "ease", "linear"))});
                }
                if (ch == 'r') {
                    pts = unwrapTurns(pts, loop);
                }
                bool swing = false;
                if (ch == 'r' && stride) {
                    for (int c = 0; c < 3; c++) {
                        std::vector<double> vs;
                        for (const Pt3& p : pts) {
                            vs.push_back(p.v[c]);
                        }
                        if (vmax(vs) - vmin(vs) >= 4 * kStrideDeadR && !flicky(vs, loop)) {
                            swing = true;
                        }
                    }
                }
                for (int c = 0; c < 3; c++) {
                    std::vector<Pt> cp;
                    bool rest = true;
                    for (const Pt3& p : pts) {
                        cp.push_back({p.f, p.v[c], p.e});
                        if (!(std::fabs(p.v[c] - (ch == 's' ? 1.0 : 0.0)) < 1e-9)) {
                            rest = false;
                        }
                    }
                    if (rest) {
                        continue;
                    }
                    if (natural && !swap) {
                        cp = naturalPoints(cp, ch, loop, stride, swing, frames);
                    }
                    for (const auto& g : groups) {
                        add.at(g).at(kChannelNames[ci][c]) = trackPoints(cp, frames, loop);
                    }
                }
            }
        }
        // the recipe's animation (anim_recipe.py cinc_text)
        char an[16];
        snprintf(an, sizeof(an), "P%s%02d", battle ? "B" : "F", row);
        PortRecipeAnim ra{};
        const int first = (int)b.tracks.size();
        for (const auto& g : add.items) {
            for (const auto& c : g.second.items) {
                std::vector<PortRecipePoint> pts = c.second;
                std::stable_sort(pts.begin(), pts.end(),
                                 [](const PortRecipePoint& x, const PortRecipePoint& y) { return x.t < y.t; });
                PortRecipeTrack t{};
                t.channel = channelIndex(c.first);
                t.first = (int)b.points.size();
                t.count = (int)pts.size();
                b.tracks.push_back(t);
                b.trackGroup.push_back(b.str(g.first));
                b.points.insert(b.points.end(), pts.begin(), pts.end());
            }
        }
        ra.hasRange = 1;
        ra.a = rng;
        ra.b = rng;
        ra.hasEnd = 1;
        ra.end = (double)frames;
        ra.hasLoop = 1;
        ra.loop = loop ? 1 : 0;
        ra.turns = 0;
        ra.firstTrack = first;
        ra.nTracks = (int)b.tracks.size() - first;
        b.anims.push_back(ra);
        b.animName.push_back(b.str(an));
        b.animFrom.push_back(b.str(src));
        const Json* fm = get(a, "from_model");
        b.animFromModel.push_back(truthy(fm) ? b.str(fm->s) : UINT32_MAX);

        RowOut r;
        r.battle = battle;
        r.row = row;
        r.anim = an;
        r.frames = frames;
        r.loop = loop;
        for (const auto& e : items(get(a, "events"))) {
            r.events.push_back({(int)pyInt(num(get(e, "f"), "f")), strOr(e, "what", "")});
        }
        std::sort(r.events.begin(), r.events.end());
        const Json* ex = get(a, "exact");
        r.exact = ex == nullptr || truthy(ex);
        const bool ok = approvedAll ||
                        std::find(approved.begin(), approved.end(), std::make_pair(battle, row)) != approved.end() ||
                        truthy(get(a, "approved"));
        r.keep = std::find(spriteRows.begin(), spriteRows.end(), std::make_pair(battle, row)) != spriteRows.end() ||
                 (!r.exact && !ok);
        const Json* t = get(a, "tint");
        memset(r.tint, 0, sizeof(r.tint));
        if (t != nullptr && t->type == Json::Array && !t->items.empty() && t->items[0].type != Json::Object) {
            for (size_t i = 0; i < 3 && i < t->items.size(); i++) {
                r.tint[i] = (unsigned char)pyInt(num(&t->items[i], "tint"));
            }
            r.tint[3] = 255;
        }
        r.extras = extrasOf(a, rig);
        r.parts = partsOf(a, rig);
        r.rules = rulesOf(doc, a, rig);
        table.push_back(std::move(r));
    }
    std::stable_sort(table.begin(), table.end(), [](const RowOut& x, const RowOut& y) {
        return x.battle != y.battle ? x.battle < y.battle : x.row < y.row;
    });
    for (const RowOut& r : table) {
        Pm64PoseRow q{};
        q.battle = (unsigned char)r.battle;
        q.row = (unsigned char)r.row;
        q.frames = (short)r.frames;
        q.loop = r.loop;
        q.exact = r.exact;
        q.sprite = r.keep;
        q.firstEvent = (int)b.events.size();
        q.nEvents = (int)r.events.size();
        q.firstExtra = (int)b.extras.size();
        q.nExtras = (int)r.extras.size();
        q.firstPart = (int)b.parts.size();
        q.nParts = (int)r.parts.size();
        memcpy(q.tint, r.tint, 4);
        q.firstRule = (int)b.rules.size();
        q.nRules = (int)r.rules.size();
        b.rows.push_back(q);
        b.rowAnim.push_back(b.str(r.anim));
        for (const auto& e : r.events) {
            std::string w = e.second;
            std::replace(w.begin(), w.end(), '\n', ' ');
            b.events.push_back({(short)e.first, nullptr});
            b.eventWhat.push_back(b.str(w));
        }
        b.extras.insert(b.extras.end(), r.extras.begin(), r.extras.end());
        b.parts.insert(b.parts.end(), r.parts.begin(), r.parts.end());
        for (const auto& ru : r.rules) {
            b.rules.push_back(ru.first);
            if (ru.second.empty()) {
                b.ruleWarp.push_back(-1);
            } else {
                b.ruleWarp.push_back((int32_t)b.warps.size());
                b.warps.insert(b.warps.end(), ru.second.begin(), ru.second.end());
            }
        }
    }
    b.model = b.str(strOr(doc, "model", ""));
}

// ------------------------------------------------------------------------------- kept in the user folder ----

uint64_t fnv(uint64_t h, const void* data, size_t n) {
    const uint8_t* p = (const uint8_t*)data;
    for (size_t i = 0; i < n; i++) {
        h = (h ^ p[i]) * 1099511628211ull;
    }
    return h;
}

// what the tables are made from: the file, this maker, and the ROM (only unmodified releases link, each known by its
// SHA-1: its release names its sprites' every byte)
uint64_t sourceKey(const Partner& pt) {
    uint64_t h = 14695981039346656037ull;
    const uint32_t v[5] = {kMakerVersion, (uint32_t)sizeof(Pm64PosePart), (uint32_t)sizeof(Pm64PoseRule),
                           (uint32_t)sizeof(PortRecipePoint), (uint32_t)portPm64Linked()};
    h = fnv(h, v, sizeof(v));
    return fnv(h, pt.json, *pt.jsonSize);
}

std::string cachePath(int p) {
    char path[1024];
    snprintf(path, sizeof(path), "%s/pm64/poses_%d.bin", portSettingsUserPath(), p);
    return path;
}

const char kMagic[8] = {'P', 'C', 'P', 'O', 'S', 'E', 'S', 0};

template <class T>
void putVec(std::string& out, const std::vector<T>& v) {
    const uint64_t n = v.size();
    out.append((const char*)&n, sizeof(n));
    if (n > 0) {
        out.append((const char*)v.data(), sizeof(T) * v.size());
    }
}
template <class T>
bool getVec(const uint8_t*& p, const uint8_t* end, std::vector<T>& v) {
    uint64_t n;
    if ((size_t)(end - p) < sizeof(n)) {
        return false;
    }
    memcpy(&n, p, sizeof(n));
    p += sizeof(n);
    if (n > (uint64_t)(end - p) / sizeof(T)) {
        return false;
    }
    v.resize((size_t)n);
    if (n > 0) {
        memcpy(v.data(), p, sizeof(T) * (size_t)n);
    }
    p += sizeof(T) * (size_t)n;
    return true;
}

std::string serialize(const Built& b, uint64_t key) {
    std::string out(kMagic, sizeof(kMagic));
    out.append((const char*)&key, sizeof(key));
    std::vector<char> pool(b.pool.begin(), b.pool.end());
    putVec(out, pool);
    out.append((const char*)&b.model, sizeof(b.model));
    putVec(out, b.points);
    putVec(out, b.tracks);
    putVec(out, b.trackGroup);
    putVec(out, b.anims);
    putVec(out, b.animName);
    putVec(out, b.animFrom);
    putVec(out, b.animFromModel);
    putVec(out, b.rows);
    putVec(out, b.rowAnim);
    putVec(out, b.events);
    putVec(out, b.eventWhat);
    putVec(out, b.extras);
    putVec(out, b.parts);
    putVec(out, b.rules);
    putVec(out, b.ruleWarp);
    putVec(out, b.warps);
    return out;
}

bool deserialize(const std::vector<uint8_t>& data, uint64_t key, Built& b) {
    const uint8_t* p = data.data();
    const uint8_t* end = p + data.size();
    if (data.size() < sizeof(kMagic) + sizeof(key) || memcmp(p, kMagic, sizeof(kMagic)) != 0) {
        return false;
    }
    p += sizeof(kMagic);
    uint64_t k;
    memcpy(&k, p, sizeof(k));
    p += sizeof(k);
    if (k != key) {
        return false;
    }
    std::vector<char> pool;
    bool ok = getVec(p, end, pool);
    if (!ok || (size_t)(end - p) < sizeof(b.model)) {
        return false;
    }
    memcpy(&b.model, p, sizeof(b.model));
    p += sizeof(b.model);
    ok = getVec(p, end, b.points) && getVec(p, end, b.tracks) && getVec(p, end, b.trackGroup) &&
         getVec(p, end, b.anims) && getVec(p, end, b.animName) && getVec(p, end, b.animFrom) &&
         getVec(p, end, b.animFromModel) && getVec(p, end, b.rows) && getVec(p, end, b.rowAnim) &&
         getVec(p, end, b.events) && getVec(p, end, b.eventWhat) && getVec(p, end, b.extras) &&
         getVec(p, end, b.parts) && getVec(p, end, b.rules) && getVec(p, end, b.ruleWarp) && getVec(p, end, b.warps);
    if (!ok || p != end || pool.empty() || pool.back() != '\0') {
        return false;
    }
    b.pool.assign(pool.begin(), pool.end() - 1);
    b.pool += '\0'; // (c_str's NUL after the last string's own)
    // (every offset inside the pool and the tables: a damaged file isn't drawn from)
    const size_t ps = pool.size();
    auto in = [&](uint32_t o) { return o < ps; };
    bool good = in(b.model) && b.trackGroup.size() == b.tracks.size() && b.animName.size() == b.anims.size() &&
                b.animFrom.size() == b.anims.size() && b.animFromModel.size() == b.anims.size() &&
                b.rowAnim.size() == b.rows.size() && b.eventWhat.size() == b.events.size() &&
                b.ruleWarp.size() == b.rules.size();
    for (size_t i = 0; good && i < b.tracks.size(); i++) {
        good = in(b.trackGroup[i]) && b.tracks[i].first >= 0 && b.tracks[i].count >= 0 &&
               (size_t)b.tracks[i].first + (size_t)b.tracks[i].count <= b.points.size();
    }
    for (size_t i = 0; good && i < b.anims.size(); i++) {
        good = in(b.animName[i]) && in(b.animFrom[i]) && (b.animFromModel[i] == UINT32_MAX || in(b.animFromModel[i])) &&
               b.anims[i].firstTrack >= 0 && b.anims[i].nTracks >= 0 &&
               (size_t)b.anims[i].firstTrack + (size_t)b.anims[i].nTracks <= b.tracks.size();
    }
    for (size_t i = 0; good && i < b.rows.size(); i++) {
        const Pm64PoseRow& r = b.rows[i];
        good = in(b.rowAnim[i]) && r.firstEvent >= 0 && r.nEvents >= 0 && (size_t)r.firstEvent + r.nEvents <= b.events.size() &&
               r.firstExtra >= 0 && r.nExtras >= 0 && (size_t)r.firstExtra + r.nExtras <= b.extras.size() &&
               r.firstPart >= 0 && r.nParts >= 0 && (size_t)r.firstPart + r.nParts <= b.parts.size() &&
               r.firstRule >= 0 && r.nRules >= 0 && (size_t)r.firstRule + r.nRules <= b.rules.size();
    }
    for (size_t i = 0; good && i < b.events.size(); i++) {
        good = in(b.eventWhat[i]);
    }
    for (size_t i = 0; good && i < b.rules.size(); i++) {
        good = b.ruleWarp[i] < 0 || (size_t)b.ruleWarp[i] + 5u * b.rules[i].nWarp <= b.warps.size();
    }
    return good;
}

// ------------------------------------------------------------------------- the check's dump ($TTYD_PM64_POSES_DUMP) ----

void dumpTables(const Pm64Poses* ps, const char* path) {
    FILE* f = portFopen(path, "w");
    if (f == nullptr) {
        return;
    }
    const PortRecipe* rc = ps->recipe;
    int nTracks = 0, nPoints = 0;
    fprintf(f, "model %s anims %d\n", rc->model, rc->nAnims);
    for (int i = 0; i < rc->nAnims; i++) {
        const PortRecipeAnim& a = rc->anims[i];
        fprintf(f, "anim %s %s %d %a %a %d %a %d %d %d %d %d %s\n", a.name, a.from, a.hasRange, a.a, a.b, a.hasEnd,
                a.end, a.hasLoop, a.loop, a.turns, a.firstTrack, a.nTracks, a.fromModel ? a.fromModel : "-");
        nTracks = std::max(nTracks, a.firstTrack + a.nTracks);
    }
    for (int i = 0; i < nTracks; i++) {
        const PortRecipeTrack& t = rc->tracks[i];
        fprintf(f, "track %s %d %d %d\n", t.group, t.channel, t.first, t.count);
        nPoints = std::max(nPoints, t.first + t.count);
    }
    for (int i = 0; i < nPoints; i++) {
        fprintf(f, "pt %a %a %d\n", rc->points[i].t, rc->points[i].v, rc->points[i].ease);
    }
    for (int i = 0; i < ps->nRows; i++) {
        const Pm64PoseRow& r = ps->rows[i];
        fprintf(f, "row %d %d %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", r.battle, r.row, r.anim, r.frames,
                r.loop, r.exact, r.sprite, r.firstEvent, r.nEvents, r.firstExtra, r.nExtras, r.firstPart, r.nParts,
                r.tint[0], r.tint[1], r.tint[2], r.tint[3], r.firstRule, r.nRules);
        for (int k = 0; k < r.nEvents; k++) {
            const Pm64PoseEvent& e = ps->events[r.firstEvent + k];
            fprintf(f, " ev %d %s\n", e.f, e.what);
        }
        for (int k = 0; k < r.nExtras; k++) {
            const Pm64PoseExtra& e = ps->extras[r.firstExtra + k];
            fprintf(f, " ex %d %d %d %d\n", e.f, e.kind, e.target, e.value);
        }
        for (int k = 0; k < r.nParts; k++) {
            const Pm64PosePart& q = ps->parts[r.firstPart + k];
            fprintf(f, " pa %d %d %d %d %d %d %d %u %u %u [%d %d %d %d] [%a %a %a %a] [%a %a] [%a %a] %a %a %d", q.f,
                    q.track, q.shape, q.raster, q.component, q.flags, q.palette, q.mask, q.edge, q.notNear, q.rect[0],
                    q.rect[1], q.rect[2], q.rect[3], q.uv[0], q.uv[1], q.uv[2], q.uv[3], q.at[0], q.at[1], q.px[0],
                    q.px[1], q.z, q.rz, q.joint);
            for (int y = 0; y < 3; y++) {
                fprintf(f, " [%a %a %a %a]", q.rest[y][0], q.rest[y][1], q.rest[y][2], q.rest[y][3]);
            }
            fprintf(f, " %d [%d %d %d %d]", q.followMode, q.whole[0], q.whole[1], q.whole[2], q.whole[3]);
            for (int y = 0; y < 8; y++) {
                fprintf(f, " %d,%d,%d,%d", q.tone[y][0], q.tone[y][1], q.tone[y][2], q.tone[y][3]);
            }
            fprintf(f, "\n");
        }
        for (int k = 0; k < r.nRules; k++) {
            const Pm64PoseRule& q = ps->rules[r.firstRule + k];
            fprintf(f, " ru %d %d %d [%a %a %a %a] [%a %a %a %a] %d %d %d %d", q.shape, q.when, q.act, q.box[0],
                    q.box[1], q.box[2], q.box[3], q.ell[0], q.ell[1], q.ell[2], q.ell[3], q.lumaMin, q.lumaMax, q.nNear,
                    q.tol);
            for (int y = 0; y < 4; y++) {
                fprintf(f, " %d,%d,%d", q.nearC[y][0], q.nearC[y][1], q.nearC[y][2]);
            }
            fprintf(f, " %d,%d,%d %d", q.rgb[0], q.rgb[1], q.rgb[2], q.nGray);
            for (int y = 0; y < 8; y++) {
                fprintf(f, " %d,%d", q.gray[y][0], q.gray[y][1]);
            }
            fprintf(f, " %d %d %d %d %d %d %d", q.comp, q.palFrom, q.palTo, q.pre, q.f0, q.f1, q.nWarp);
            for (int y = 0; y < 5 * q.nWarp; y++) {
                fprintf(f, " %a", q.warp[y]);
            }
            fprintf(f, "\n");
        }
    }
    fclose(f);
}

std::unique_ptr<Built> sMade[PM64_PARTNER_COUNT];

} // namespace

extern "C" const Pm64Poses* portPm64PosesMake(int p) {
    if (p <= 0 || p >= PM64_PARTNER_COUNT) {
        return nullptr;
    }
    if (sMade[p]) {
        return &sMade[p]->poses;
    }
    const Partner& pt = kPartners[p];
    if (!portPm64Linked()) {
        return nullptr;
    }
    auto b = std::make_unique<Built>();
    try {
        Timing tm;
        tm.sprite[0] = portPm64NpcSprite(pt.sprite);
        tm.sprite[1] = portPm64NpcSprite(pt.sprite + 8);
        if (tm.sprite[0] == nullptr || tm.sprite[1] == nullptr) {
            fail("the ROM's sprites aren't there");
        }
        const uint64_t key = sourceKey(pt);
        const std::string path = cachePath(p);
        bool kept = false;
        if (FILE* f = portFopen(path.c_str(), "rb")) {
            std::vector<uint8_t> data;
            uint8_t buf[65536];
            size_t n;
            while ((n = fread(buf, 1, sizeof(buf), f)) > 0) {
                data.insert(data.end(), buf, buf + n);
            }
            fclose(f);
            kept = deserialize(data, key, *b);
            if (!kept) {
                b = std::make_unique<Built>();
            }
        }
        if (!kept) {
            const std::vector<uint8_t> text(pt.json, pt.json + *pt.jsonSize);
            Json doc;
            std::string err;
            if (!port_json::parseJson(text, doc, err)) {
                fail("the poses file doesn't read: " + err);
            }
            resolveDoc(doc, tm, pt.name);
            make(doc, Rig{pt.rig}, *b);
            const std::string data = serialize(*b, key);
            char dir[1024];
            snprintf(dir, sizeof(dir), "%s/pm64", portSettingsUserPath());
            portMkdir(dir);
            if (!portFileWriteAll(path.c_str(), data.data(), data.size())) {
                LOG("[pm64] poses: %s's tables couldn't be kept in the user folder (made again next time)", pt.name);
            }
        }
        b->link();
        b->fromRom = true;
        LOG("[pm64] poses: %s: %d rows %s the linked ROM's sprites", pt.name, b->poses.nRows,
            kept ? "kept, made with" : "made with");
    } catch (const Fail& e) {
        LOG("[pm64] poses: %s's poses couldn't be made (%s); its rows stay sprites", pt.name, e.why.c_str());
        return nullptr;
    } catch (const std::exception& e) {
        LOG("[pm64] poses: %s's poses couldn't be made (%s); its rows stay sprites", pt.name, e.what());
        return nullptr;
    }
    if (const char* d = getenv("TTYD_PM64_POSES_DUMP")) {
        char path[1024];
        snprintf(path, sizeof(path), "%s/pm64_%s_poses.txt", d, pt.name);
        dumpTables(&b->poses, path);
    }
    sMade[p] = std::move(b);
    return &sMade[p]->poses;
}

extern "C" void portPm64PosesForget(void) {
    for (int p = 1; p < PM64_PARTNER_COUNT; p++) {
        portRemove(cachePath(p).c_str());
    }
}

extern "C" int portPm64PosesFromRom(int p) {
    return p > 0 && p < PM64_PARTNER_COUNT && sMade[p] && sMade[p]->fromRom;
}
