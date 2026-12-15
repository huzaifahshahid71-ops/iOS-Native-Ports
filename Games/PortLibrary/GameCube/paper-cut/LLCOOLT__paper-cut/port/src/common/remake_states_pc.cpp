// Remake maps: the load-time state tables made at run time (port/remake_states.h). A port of
// tools/port/gen_remake_states.py's parse/build over the script reader's rows (the rows of its states.csv: isState),
// the same rules and order, so the tables match the generator's row for row; plus each term's left-out story steps.
#include "port/remake_states.h"
#include "port/practice.h"
#include "port/remake_bridge.h"
#include "port/remake_elf.h"
#include "port/remake_names.h"
#include "port/remake_script.h"
#include "port/remake_script_prep.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <mutex>
#include <regex>
#include <set>
#include <unordered_map>

namespace {

// the generator's SEQ_HELPERS: a call that is true while the story is from..to (EventFlg step names, "" open)
struct SeqHelper {
    const char* call;
    const char* from;
    int fromAdd;
    const char* to;
    int toAdd;
};
const SeqHelper kSeqHelpersRaw[] = {
#define REMAKE_CALLWORD(call, word)
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd) {call, from, fromAdd, to, toAdd},
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside)
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value)
#define REMAKE_ROOMTERM(room, term, gcName, gc, value)
#define REMAKE_ITEMPAIR(remake, gcName, gc)
#define REMAKE_FLAGPHI(func, phi, pos, neg)
#define REMAKE_SEQFLAG(name, from, fromAdd)
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {nullptr, nullptr, 0, nullptr, 0},
};
const SeqHelper* kSeqHelpers = kSeqHelpersRaw; // (its keys resolved: resolveRules)

// the generator's SEQ_PHI: in `func`'s rows the text `phi` is `inside` while the story is from..to, else `outside`
struct SeqPhi {
    const char* func;
    const char* phi;
    const char* from;
    int fromAdd;
    const char* to;
    int toAdd;
    const char* inside;
    const char* outside;
};
const SeqPhi kSeqPhisRaw[] = {
#define REMAKE_CALLWORD(call, word)
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd)
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside) {func, phi, from, fromAdd, to, toAdd, inside, outside},
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value)
#define REMAKE_ROOMTERM(room, term, gcName, gc, value)
#define REMAKE_ITEMPAIR(remake, gcName, gc)
#define REMAKE_FLAGPHI(func, phi, pos, neg)
#define REMAKE_SEQFLAG(name, from, fromAdd)
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {nullptr, nullptr, nullptr, 0, nullptr, 0, nullptr, nullptr},
};
const SeqPhi* kSeqPhis = kSeqPhisRaw; // (its keys resolved: resolveRules)

// the generator's CALL_OR: a call (pos 1) or its "!" (pos 0) is an OR of parts (part), each an AND of literals: kind
// 'f' GSWF a == value, 'p' the player is a ("Peach"/"Koopa") == value, 's' the story in a+aAdd..b+bAdd (value 1) or out
// of it (0); rows in the generator's order (call, pos, part)
struct CallOr {
    const char* call;
    int pos, part;
    char kind;
    const char* a;
    int aAdd;
    const char* b;
    int bAdd, value;
};
const CallOr kCallOrsRaw[] = {
#define REMAKE_CALLWORD(call, word)
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd)
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside)
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value) {call, pos, part, kind, a, aAdd, b, bAdd, value},
#define REMAKE_ROOMTERM(room, term, gcName, gc, value)
#define REMAKE_ITEMPAIR(remake, gcName, gc)
#define REMAKE_FLAGPHI(func, phi, pos, neg)
#define REMAKE_SEQFLAG(name, from, fromAdd)
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {nullptr, 0, 0, 0, nullptr, 0, nullptr, 0, 0},
};
const CallOr* kCallOrs = kCallOrsRaw; // (its keys resolved: resolveRules)

// the generator's ROOM_TERMS: in `room` the term `term` is GameCube flag gc == value
struct RoomTerm {
    const char* room;
    const char* term;
    const char* gcName; // ("seq:STEP" for gc -2)
    int gc, value;
};
const RoomTerm kRoomTermsRaw[] = {
#define REMAKE_CALLWORD(call, word)
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd)
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside)
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value)
#define REMAKE_ROOMTERM(room, term, gcName, gc, value) {room, term, gcName, gc, value},
#define REMAKE_ITEMPAIR(remake, gcName, gc)
#define REMAKE_FLAGPHI(func, phi, pos, neg)
#define REMAKE_SEQFLAG(name, from, fromAdd)
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {nullptr, nullptr, nullptr, 0, 0},
};
const RoomTerm* kRoomTerms = kRoomTermsRaw; // (its keys resolved: resolveRules)

// the generator's ITEM_PAIRS: item::CheckPouch(remake) is the GameCube player carrying item gc
struct ItemPair {
    const char* remake;
    int gc;
};
const ItemPair kItemPairsRaw[] = {
#define REMAKE_CALLWORD(call, word)
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd)
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside)
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value)
#define REMAKE_ROOMTERM(room, term, gcName, gc, value)
#define REMAKE_ITEMPAIR(remake, gcName, gc) {remake, gc},
#define REMAKE_FLAGPHI(func, phi, pos, neg)
#define REMAKE_SEQFLAG(name, from, fromAdd)
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {nullptr, 0},
};
const ItemPair* kItemPairs = kItemPairsRaw; // (its keys resolved: resolveRules)

// the generator's FLAG_PHI: in func's rows the phi is the term pos ("!phi": neg)
struct FlagPhi {
    const char* func;
    const char* phi;
    const char* pos;
    const char* neg;
};
const FlagPhi kFlagPhisRaw[] = {
#define REMAKE_CALLWORD(call, word)
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd)
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside)
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value)
#define REMAKE_ROOMTERM(room, term, gcName, gc, value)
#define REMAKE_ITEMPAIR(remake, gcName, gc)
#define REMAKE_FLAGPHI(func, phi, pos, neg) {func, phi, pos, neg},
#define REMAKE_SEQFLAG(name, from, fromAdd)
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {nullptr, nullptr, nullptr, nullptr},
};
const FlagPhi* kFlagPhis = kFlagPhisRaw; // (its keys resolved: resolveRules)

// the generator's SEQ_FLAGS: the remake flag is the story from that step on
struct SeqFlag {
    const char* name;
    const char* from;
    int fromAdd;
};
const SeqFlag kSeqFlagsRaw[] = {
#define REMAKE_CALLWORD(call, word)
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd)
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside)
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value)
#define REMAKE_ROOMTERM(room, term, gcName, gc, value)
#define REMAKE_ITEMPAIR(remake, gcName, gc)
#define REMAKE_FLAGPHI(func, phi, pos, neg)
#define REMAKE_SEQFLAG(name, from, fromAdd) {name, from, fromAdd},
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {nullptr, nullptr, 0},
};
const SeqFlag* kSeqFlags = kSeqFlagsRaw; // (its keys resolved: resolveRules)

constexpr int kGcLast = 406; // (the GameCube's last story step)
constexpr size_t kFlags = 4, kWords = 12, kBero = 4, kMap = 4, kItems = 2;
static_assert(sizeof(PortRemakeStateRow::flags) / sizeof(PortRemakeStateRow::flags[0]) == kFlags, "flags");
static_assert(sizeof(PortRemakeStateRow::words) / sizeof(PortRemakeStateRow::words[0]) == kWords, "words");
static_assert(sizeof(PortRemakeStateRow::bero) / sizeof(PortRemakeStateRow::bero[0]) == kBero, "bero");
static_assert(sizeof(PortRemakeStateRow::map) / sizeof(PortRemakeStateRow::map[0]) == kMap, "map");
static_assert(sizeof(PortRemakeStateRow::items) / sizeof(PortRemakeStateRow::items[0]) == kItems, "items");

// the GameCube value of the story step `add` remake steps on from `name` (sw::ConvertNo(name, add)); -1 unknown
int stepAt(const std::string& name, int add) {
    const int i = rtScriptSeqFind(name.c_str());
    const int j = i + add;
    return i < 0 || j < 0 || j >= rtScriptSeqCount() ? -1 : rtScriptSeqToGc(j);
}

// from + fromAdd .. to + toAdd ("" open) -> GameCube story values; false when a step isn't known (step_window)
bool stepWindow(const char* from, int fromAdd, const char* to, int toAdd, int& lo, int& hi) {
    lo = from[0] != '\0' ? stepAt(from, fromAdd) : 0;
    hi = to[0] != '\0' ? stepAt(to, toAdd) : kGcLast;
    return lo >= 0 && hi >= 0;
}

// the remake's story flag / word names -> GameCube numbers (from the bridge table made on the player's machine)
using Names = std::unordered_map<std::string, int>;
std::string nameKey(const std::string& name) {
    return name;
}

std::string strip(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)s[a])) {
        a++;
    }
    while (b > a && std::isspace((unsigned char)s[b - 1])) {
        b--;
    }
    return s.substr(a, b - a);
}

// s split at sep where no parenthesis or string is open (split_top)
std::vector<std::string> splitTop(const std::string& s, const std::string& sep) {
    std::vector<std::string> out;
    std::string cur;
    int depth = 0;
    bool q = false;
    size_t i = 0;
    while (i < s.size()) {
        const char ch = s[i];
        if (ch == '"') {
            q = !q;
        } else if (!q && ch == '(') {
            depth++;
        } else if (!q && ch == ')') {
            depth--;
        }
        if (!q && depth == 0 && s.compare(i, sep.size(), sep) == 0) {
            out.push_back(cur);
            cur.clear();
            i += sep.size();
            continue;
        }
        cur += ch;
        i++;
    }
    out.push_back(cur);
    for (std::string& p : out) {
        p = strip(p);
    }
    return out;
}

// s without parentheses around the whole of it (unwrap)
std::string unwrap(std::string s) {
    s = strip(s);
    while (s.size() >= 2 && s.front() == '(' && s.back() == ')') {
        int depth = 0;
        bool whole = true;
        for (size_t i = 0; i < s.size(); i++) {
            depth += s[i] == '(';
            depth -= s[i] == ')';
            if (depth == 0 && i < s.size() - 1) {
                whole = false;
                break;
            }
        }
        if (!whole) {
            break;
        }
        s = strip(s.substr(1, s.size() - 2));
    }
    return s;
}

int opNum(const std::string& op) {
    static const char* const ops[] = {"==", "!=", ">", ">=", "<", "<="};
    for (int i = 0; i < 6; i++) {
        if (op == ops[i]) {
            return i;
        }
    }
    return 0;
}
std::string flip(const std::string& op) {
    return op == ">" ? "<" : op == ">=" ? "<=" : op == "<" ? ">" : op == "<=" ? ">=" : op;
}

struct Tests {
    std::vector<std::pair<int, int>> flags;
    std::vector<std::array<int, 5>> words;
    int peach = -1, koopa = -1;
    std::vector<std::string> bero, map;
    std::vector<std::array<int, 3>> seq; // SEQ_HELPERS windows: (lo, hi, 1 in / 0 out)
    std::vector<std::pair<int, int>> items; // (GameCube item, carried 1 / not 0)
};

using RecFlags = std::map<std::pair<std::string, std::string>, std::string>;

#define OPRE "(==|!=|>=|<=|>|<)"
#define WNAME R"((GSW_\w+|\w+::\w+\(\)))" // (a story word, or a REMAKE_CALLWORD call)

// the terms' patterns (namespace scope: built before the prep thread's atexit, so they outlive a load at quit)
const std::regex reSeq1(R"(seq (?:[<>=!]=?|) ?STG\w+(?:\.\.STG\w+)?)");
const std::regex reSeq2(R"(seq STG\w+\.\.STG\w+)");
const std::regex reConst(R"((-?\d+) )" OPRE R"( (-?\d+))");
const std::regex reMapId1(R"lit(gmap::GetMapId\(\) (==|!=) "([^"]*)")lit");
const std::regex reMapId2(R"lit("([^"]*)" (==|!=) gmap::GetMapId\(\))lit");
const std::regex reCall(R"((!?)(\w+::\w+\(\)))");
const std::regex reFlag(R"((!?)(GSWF_\w+))");
const std::regex reMobj(R"lit((!?)mobj::CheckFlag\(mobj::GetHandle\("([^"]+)"\)\))lit");
const std::regex reSide(R"((!?)player::Is(Peach|Koopa|Mario)Side\(\))");
const std::regex reW1(R"((-?\d+) )" OPRE " " WNAME);
const std::regex reW2(WNAME " " OPRE R"( (-?\d+))");
const std::regex reW3a(R"(\(\()" WNAME R"( \+ (-?\d+)\) % (\d+)\) )" OPRE R"( (-?\d+))");
const std::regex reW3b(R"(\()" WNAME R"( \+ (-?\d+)\) % (\d+) )" OPRE R"( (-?\d+))");
const std::regex reW4(R"(\()" WNAME R"( \+ (-?\d+)\) )" OPRE R"( (-?\d+))");
const std::regex reBM1(R"lit((gmap::GetEntryBeroName|pouch::GetMapName)\(\) (==|!=) "([^"]*)")lit");
const std::regex reBM2(R"lit("([^"]*)" (==|!=) (gmap::GetEntryBeroName|pouch::GetMapName)\(\))lit");
const std::regex reClip(R"lit("(C\d+)")lit");
const std::regex reItem(R"lit((!?)item::CheckPouch\("(\w+)"\))lit");
const std::regex reValid(R"lit((!?)mobj::GetHandle\("([^"]+)"\)\.IsValid\(\))lit");
const std::regex reName(R"lit("([^"]+)")lit");
const std::regex reConv(R"lit(seq )lit" OPRE R"lit( sw::ConvertNo\("(\w+)"(?:, (-?\d+))?\))lit");
const std::regex reEntry(R"((?:mobj|aobj):([^.]+)\.)");

bool cmp(int a, const std::string& op, int b) {
    switch (opNum(op)) {
    case 0:
        return a == b;
    case 1:
        return a != b;
    case 2:
        return a > b;
    case 3:
        return a >= b;
    case 4:
        return a < b;
    default:
        return a <= b;
    }
}

// a SEQ_FLAGS flag (or its "!") as its story window; false when name isn't one
bool seqFlag(const std::string& name, bool neg, Tests& t, bool& untestable) {
    for (const SeqFlag* f = kSeqFlags; f->name != nullptr; f++) {
        if (name == f->name) {
            int lo, hi;
            if (!stepWindow(f->from, f->fromAdd, "", 0, lo, hi)) {
                untestable = true;
            } else {
                t.seq.push_back({lo, hi, neg ? 0 : 1});
            }
            return true;
        }
    }
    return false;
}

enum ParseResult { kDead = -1, kUntestable = 0, kOk = 1 };

// -> kOk with the tests, kUntestable when a term can't be tested, kDead when a term is never true (parse)
ParseResult parse(std::string cond, const Names& gswf, const Names& gsw, const std::string& room,
                  const std::string& me, const RecFlags& rflags, Tests& t) {
    t = Tests{};
    cond = unwrap(cond);
    if ((cond.find("||") != std::string::npos && splitTop(cond, "||").size() > 1) ||
        cond.find("<complex>") != std::string::npos) {
        return kUntestable;
    }
    bool untestable = false;
    auto side = [&t](bool peach, int v) {
        int& k = peach ? t.peach : t.koopa;
        if (k >= 0 && k != v) {
            return false; // (never true)
        }
        k = v;
        return true;
    };
    std::smatch m;
    for (std::string term : splitTop(cond, "&&")) {
        term = unwrap(term);
        {
            const RoomTerm* rt = kRoomTerms;
            while (rt->room != nullptr && (room != rt->room || term != rt->term)) {
                rt++;
            }
            if (rt->room != nullptr) { // (the room's GameCube flag for the same thing; -1: always true at load)
                if (rt->gc >= 0) {
                    t.flags.push_back({rt->gc, rt->value});
                } else if (rt->gc == -2) { // ("seq:STEP": the story from that step on)
                    int lo, hi;
                    if (!stepWindow(rt->gcName + 4, 0, "", 0, lo, hi)) {
                        untestable = true;
                    } else {
                        t.seq.push_back({lo, hi, rt->value});
                    }
                }
                continue;
            }
        }
        if (term == "always" || std::regex_match(term, reSeq1) || std::regex_match(term, reSeq2)) {
            continue;
        }
        if (std::regex_match(term, m, reConst)) {
            if (!cmp(std::atoi(m[1].str().c_str()), m[2].str(), std::atoi(m[3].str().c_str()))) {
                return kDead;
            }
            continue;
        }
        {
            const bool m1 = std::regex_match(term, m, reMapId1);
            if (m1 || std::regex_match(term, m, reMapId2)) { // (the row's own room: one MapId per remake room)
                const std::string op = m1 ? m[1].str() : m[2].str(), name = m1 ? m[2].str() : m[1].str();
                if ((name == room) != (op == "==")) {
                    return kDead;
                }
                continue;
            }
        }
        if (std::regex_match(term, m, reItem)) { // (the GameCube player carries that key item)
            const ItemPair* ip = kItemPairs;
            while (ip->remake != nullptr && m[2].str() != ip->remake) {
                ip++;
            }
            if (ip->remake == nullptr) {
                untestable = true;
                continue;
            }
            t.items.push_back({ip->gc, m[1].length() != 0 ? 0 : 1});
            continue;
        }
        if (std::regex_match(term, m, reValid) && m[2].str() == me) { // (the row's own record: there in its room)
            if (m[1].length() != 0) {
                return kDead;
            }
            continue;
        }
        if (std::regex_match(term, m, reConv)) { // (the step `offset` remake steps on: a window)
            const std::string op = m[1].str(), step = m[2].str();
            const int add = m[3].matched ? std::atoi(m[3].str().c_str()) : 0;
            const char* const s = step.c_str();
            int lo = 0, hi = 0, keep = 1;
            bool ok;
            if (op == "==" || op == "!=") {
                ok = stepWindow(s, add, s, add, lo, hi);
                keep = op == "==" ? 1 : 0;
            } else if (op == "<=" || op == "<") {
                ok = stepWindow("", 0, s, op == "<" ? add - 1 : add, lo, hi);
            } else {
                ok = stepWindow(s, op == ">" ? add + 1 : add, "", 0, lo, hi);
            }
            if (!ok) {
                untestable = true;
                continue;
            }
            t.seq.push_back({lo, hi, keep});
            continue;
        }
        if (std::regex_match(term, m, reCall)) {
            const SeqHelper* h = kSeqHelpers;
            while (h->call != nullptr && m[2].str() != h->call) {
                h++;
            }
            if (h->call != nullptr) {
                int lo, hi;
                if (!stepWindow(h->from, h->fromAdd, h->to, h->toAdd, lo, hi)) {
                    untestable = true;
                    continue;
                }
                t.seq.push_back({lo, hi, m[1].length() != 0 ? 0 : 1});
                continue;
            }
        }
        if (std::regex_match(term, m, reFlag) && seqFlag(m[2].str(), m[1].length() != 0, t, untestable)) {
            continue;
        }
        if (std::regex_match(term, m, reFlag)) {
            const auto it = gswf.find(nameKey(m[2].str()));
            if (it == gswf.end()) {
                untestable = true;
                continue;
            }
            t.flags.push_back({it->second, m[1].length() != 0 ? 0 : 1});
            continue;
        }
        if (std::regex_match(term, m, reMobj)) {
            const auto rf = rflags.find({room, m[2].str() == "me" ? me : m[2].str()});
            if (rf != rflags.end() && seqFlag(rf->second, m[1].length() != 0, t, untestable)) {
                continue;
            }
            const auto it = gswf.find(nameKey(rf != rflags.end() ? rf->second : std::string()));
            if (it == gswf.end()) {
                untestable = true;
                continue;
            }
            t.flags.push_back({it->second, m[1].length() != 0 ? 0 : 1});
            continue;
        }
        if (std::regex_match(term, m, reSide)) {
            const int v = m[1].length() != 0 ? 0 : 1;
            if (m[2].str() == "Mario") {
                if (v == 0) {
                    untestable = true; // (Peach or Bowser: not one AND)
                } else if (!side(true, 0) || !side(false, 0)) {
                    return kDead; // (neither Peach nor Bowser)
                }
                continue;
            }
            if (!side(m[2].str() == "Peach", v)) {
                return kDead;
            }
            continue;
        }
        // (name, add, mod, op, value)
        bool have = false;
        std::string wn;
        int add = 0, mod = 0, val = 0;
        std::string op;
        if (std::regex_match(term, m, reW1)) {
            have = true, wn = m[3].str(), op = flip(m[2].str()), val = std::atoi(m[1].str().c_str());
        } else if (std::regex_match(term, m, reW2)) {
            have = true, wn = m[1].str(), op = m[2].str(), val = std::atoi(m[3].str().c_str());
        }
        if (std::regex_match(term, m, reW3a) || std::regex_match(term, m, reW3b)) {
            have = true, wn = m[1].str(), add = std::atoi(m[2].str().c_str()), mod = std::atoi(m[3].str().c_str());
            op = m[4].str(), val = std::atoi(m[5].str().c_str());
        }
        if (std::regex_match(term, m, reW4)) {
            have = true, wn = m[1].str(), add = std::atoi(m[2].str().c_str()), mod = 0;
            op = m[3].str(), val = std::atoi(m[4].str().c_str());
        }
        if (have) {
            const auto it = gsw.find(nameKey(wn));
            if (it == gsw.end()) {
                untestable = true;
                continue;
            }
            t.words.push_back({it->second, add, mod, opNum(op), val});
            continue;
        }
        {
            const bool m1 = std::regex_match(term, m, reBM1);
            if (m1 || std::regex_match(term, m, reBM2)) {
                const std::string fn = m1 ? m[1].str() : m[3].str(), name = m1 ? m[3].str() : m[1].str();
                (fn == "gmap::GetEntryBeroName" ? t.bero : t.map).push_back((m[2].str() == "==" ? "=" : "!") + name);
                continue;
            }
        }
        untestable = true;
    }
    for (std::vector<std::string>* k : {&t.bero, &t.map}) { // (an "==" decides alone)
        std::vector<std::string> eq;
        for (const std::string& x : *k) {
            if (x[0] == '=') {
                eq.push_back(x);
            }
        }
        if (!eq.empty()) {
            const std::set<std::string> distinct(eq.begin(), eq.end());
            bool clash = distinct.size() > 1;
            for (const std::string& x : *k) {
                clash = clash || (x[0] == '!' && x.compare(1, std::string::npos, eq[0], 1, std::string::npos) == 0);
            }
            if (clash) {
                return kDead; // (never true)
            }
            *k = {eq[0]};
        }
    }
    if (untestable) {
        return kUntestable;
    }
    return t.bero.size() <= kBero && t.map.size() <= kMap && t.flags.size() <= kFlags && t.words.size() <= kWords &&
                   t.items.size() <= kItems
               ? kOk
               : kUntestable;
}

using Ranges = std::vector<std::pair<int, int>>;

// ranges (sorted, apart) with lo..hi kept (keep) or taken out (cut)
Ranges cut(const Ranges& ranges, int lo, int hi, bool keep) {
    Ranges out;
    for (const auto& r : ranges) {
        const int a = r.first, b = r.second;
        if (keep) {
            if (std::max(a, lo) <= std::min(b, hi)) {
                out.push_back({std::max(a, lo), std::min(b, hi)});
            }
        } else {
            if (a < lo) {
                out.push_back({a, std::min(b, lo - 1)});
            }
            if (b > hi) {
                out.push_back({std::max(a, hi + 1), b});
            }
        }
    }
    return out;
}

void replaceAll(std::string& s, const std::string& from, const std::string& to) {
    for (size_t at = s.find(from); at != std::string::npos; at = s.find(from, at + to.size())) {
        s.replace(at, from.size(), to);
    }
}

struct Variant {
    std::string text;
    std::vector<std::array<int, 3>> cuts; // (lo, hi, 1 keep / 0 take out)
};

// the part as its SEQ_PHI variants: a phi of its function split at its window (inside first, as the generator);
// false when a step isn't known (variants)
bool variants(const std::string& part0, const std::string& func, std::vector<Variant>& out) {
    std::string part = part0;
    for (const FlagPhi* f = kFlagPhis; f->func != nullptr; f++) {
        if (func == f->func) {
            replaceAll(part, std::string("!") + f->phi, f->neg);
            replaceAll(part, f->phi, f->pos);
        }
    }
    out = {Variant{part, {}}};
    for (const SeqPhi* p = kSeqPhis; p->func != nullptr; p++) {
        if (func != p->func || part.find(p->phi) == std::string::npos) {
            continue;
        }
        int lo, hi;
        if (!stepWindow(p->from, p->fromAdd, p->to, p->toAdd, lo, hi)) {
            return false;
        }
        std::vector<Variant> in = out, ex = out;
        for (Variant& v : in) {
            replaceAll(v.text, p->phi, p->inside);
            v.cuts.push_back({lo, hi, 1});
        }
        for (Variant& v : ex) {
            replaceAll(v.text, p->phi, p->outside);
            v.cuts.push_back({lo, hi, 0});
        }
        out = in;
        out.insert(out.end(), ex.begin(), ex.end());
    }
    // CALL_OR: a call (or its "!") among the part's AND terms becomes one variant per part of it, call by call in the
    // table's order (call_or_parts / variants)
    for (const CallOr* c = kCallOrs; c->call != nullptr;) {
        const std::string call = c->call;
        const CallOr* next = c;
        while (next->call != nullptr && call == next->call) {
            next++;
        }
        auto has = [c, next](int pos) {
            for (const CallOr* r = c; r != next; r++) {
                if (r->pos == pos) {
                    return true;
                }
            }
            return false;
        };
        std::vector<Variant> work = out, nxt;
        while (!work.empty()) {
            const Variant v = work.front();
            work.erase(work.begin());
            const std::vector<std::string> terms = splitTop(unwrap(v.text), "&&");
            size_t at = terms.size();
            int pos = 1;
            for (size_t i = 0; i < terms.size() && at == terms.size(); i++) {
                const std::string x = unwrap(terms[i]);
                if ((x == call || x == "!" + call) && has(x[0] == '!' ? 0 : 1)) {
                    at = i;
                    pos = x[0] == '!' ? 0 : 1;
                }
            }
            if (at == terms.size()) {
                nxt.push_back(v);
                continue;
            }
            std::vector<Variant> ors;
            for (const CallOr* r = c; r != next; r++) {
                if (r->pos != pos) {
                    continue;
                }
                if (ors.empty() || r == c || r[-1].pos != pos || r[-1].part != r->part) {
                    ors.push_back(Variant{std::string(), v.cuts});
                }
                Variant& o = ors.back();
                if (r->kind == 't') { // (a term as written)
                    o.text += (o.text.empty() ? "" : "\x01") + std::string(r->a);
                } else if (r->kind == 'f' || r->kind == 'p') {
                    const std::string lit = (r->value != 0 ? "" : "!") +
                                            (r->kind == 'f' ? std::string(r->a) : "player::Is" + std::string(r->a) + "Side()");
                    o.text += (o.text.empty() ? "" : "\x01") + lit;
                } else {
                    int lo, hi;
                    if (!stepWindow(r->a, r->aAdd, r->b, r->bAdd, lo, hi)) {
                        return false;
                    }
                    o.cuts.push_back({lo, hi, r->value != 0 ? 1 : 0});
                }
            }
            std::vector<Variant> made;
            for (const Variant& o : ors) {
                std::vector<std::string> t2(terms.begin(), terms.begin() + at);
                for (size_t a = 0, b; a < o.text.size(); a = b + 1) { // (the part's literals, \x01 apart)
                    b = o.text.find('\x01', a);
                    b = b == std::string::npos ? o.text.size() : b;
                    t2.push_back(o.text.substr(a, b - a));
                }
                t2.insert(t2.end(), terms.begin() + at + 1, terms.end());
                std::string joined;
                for (size_t k = 0; k < t2.size(); k++) {
                    joined += (k != 0 ? " && " : "") + t2[k];
                }
                made.push_back(Variant{joined.empty() ? std::string("always") : joined, o.cuts});
            }
            work.insert(work.begin(), made.begin(), made.end());
        }
        out = nxt;
        c = next;
    }
    return true;
}

struct Pick {
    std::string room, rec;
    char act;
    std::string arg;
};

bool pickRecord(const std::string& room, const RtStmt& s, const std::string& args, Pick& p) {
    const std::string target = s.target;
    const size_t colon = target.find(':');
    const std::string kind = target.substr(0, colon);
    if (kind != "mobj" && kind != "aobj") {
        return false;
    }
    const std::string action = s.action;
    char act;
    if (action == "chr::Show") {
        act = 'S';
    } else if (action == "chr::Hide" || rtNameEq("chr::#h7d54e8e433e2817c", action.c_str())) {
        act = 'H';
    } else if (action == "chr::ChangeAnime") {
        act = 'C';
    } else {
        return false;
    }
    p = Pick{room, colon == std::string::npos ? std::string() : target.substr(colon + 1), act, ""};
    if (act == 'C') {
        std::smatch m;
        if (!std::regex_search(args, m, reClip, std::regex_constants::match_continuous)) {
            return false; // (a move or another clip: not a resting state)
        }
        p.arg = m[1].str();
    }
    return true;
}

std::string reEscape(const std::string& s) {
    std::string o;
    for (char c : s) {
        if (!std::isalnum((unsigned char)c) && c != '_') {
            o += '\\';
        }
        o += c;
    }
    return o;
}

bool pickNode(const std::string& room, const RtStmt& s, const std::string& args, Pick& p) {
    const std::string target = s.target, action = s.action;
    if (target.empty() && action == "chr::ChangeAnime") {
        const std::regex re(R"((?:gmap::GetHandle\(\)|chr::GetHandle\(")" + reEscape(room) +
                            R"lit("\))\s*\|\s*"([^"]+)")lit");
        std::smatch m;
        if (!std::regex_search(args, m, re, std::regex_constants::match_continuous)) {
            return false;
        }
        p = Pick{room, "@map", 'C', m[1].str()};
        return true;
    }
    if (!target.empty() || (!rtNameEq("gmap::#hb014e2b272dd10d5", action.c_str()) && !rtNameEq("gmap::#h80e67245f20d40b8", action.c_str()))) {
        return false;
    }
    std::smatch m;
    if (!std::regex_search(args, m, reName, std::regex_constants::match_continuous)) {
        return false;
    }
    p = Pick{room, m[1].str(), rtNameEq("gmap::#hb014e2b272dd10d5", action.c_str()) ? 'H' : 'S', ""};
    return true;
}

// the GameCube story steps a part's term leaves out of its window (seq != STG3_31): the part's term when the
// condition's "||" parts and the reader's terms line up one to one
std::vector<int> exclFor(const RtStmt& s, size_t part, size_t parts) {
    std::vector<int> out;
    if ((size_t)s.nTerms != parts) {
        return out;
    }
    const RtTerm& t = s.terms[part];
    for (int i = 0; i < t.nExcl; i++) {
        const int gc = rtScriptSeqToGc(t.excl[i]);
        if (gc >= 0 && std::find(out.begin(), out.end(), gc) == out.end()) {
            out.push_back(gc);
        }
    }
    std::sort(out.begin(), out.end());
    return out;
}

using PickFn = bool (*)(const std::string&, const RtStmt&, const std::string&, Pick&);

struct Built {
    std::vector<PortRemakeStateRow> rows;
    int kept = 0, bad = 0;
};

// a record's chr::ChangeAnime clip's layer (its 3rd argument); false when the args aren't "clip | layer ..." (clip_layer)
bool clipLayer(const std::string& args, int& layer) {
    static const std::regex re(R"lit("[^"]*" \| (-?\d+)(?: |$))lit");
    std::smatch m;
    if (!std::regex_search(args, m, re, std::regex_constants::match_continuous)) {
        return false;
    }
    layer = std::atoi(m[1].str().c_str());
    return true;
}

std::string stmtArgs(const RtStmt& s) {
    std::string args;
    for (int a = 0; a < s.nArgs; a++) {
        args += (a != 0 ? " | " : "") + std::string(s.args[a]);
    }
    return args;
}

Built build(PickFn pick, const Names& gswf, const Names& gsw, const RecFlags& rflags) {
    std::map<std::pair<std::string, std::string>, std::vector<PortRemakeStateRow>> per;
    std::set<std::pair<std::string, std::string>> bad;
    for (int ri = 0; ri < rtScriptRoomCount(); ri++) {
        const std::string room = rtScriptRoomName(ri);
        const RtStmt* st = nullptr;
        const int n = rtScriptRoom(room.c_str(), &st);
        for (int i = 0; i < n; i++) {
            const RtStmt& s = st[i];
            if (!s.isState) {
                continue;
            }
            const std::string args = stmtArgs(s);
            Pick p;
            if (!pick(room, s, args, p)) {
                continue;
            }
            const auto key = std::make_pair(p.room, p.rec);
            int lay = 0;
            if (p.act != 'C' || !clipLayer(args, lay)) {
                lay = 0; // (each layer keeps its own last clip)
            }
            std::string me = p.rec; // ("me": the record whose script runs it)
            {
                const std::string entry = s.entry != nullptr ? s.entry : "";
                std::smatch em;
                if (std::regex_search(entry, em, reEntry, std::regex_constants::match_continuous)) {
                    me = em[1].str();
                }
            }
            const std::vector<std::string> parts = splitTop(unwrap(s.condition), "||");
            std::vector<std::string> seqs;
            {
                const std::string g = s.gcSeq;
                size_t a = 0;
                while (a < g.size()) {
                    while (a < g.size() && std::isspace((unsigned char)g[a])) {
                        a++;
                    }
                    size_t b = a;
                    while (b < g.size() && !std::isspace((unsigned char)g[b])) {
                        b++;
                    }
                    if (b > a) {
                        seqs.push_back(g.substr(a, b - a));
                    }
                    a = b;
                }
            }
            if (parts.size() > 1 && seqs.size() != parts.size()) {
                bad.insert(key); // (can't tell which story window is which part's)
                continue;
            }
            std::vector<PortRemakeStateRow> out;
            bool ok = true;
            for (size_t pi = 0; pi < parts.size() && ok; pi++) {
                std::vector<Variant> vs;
                const bool vok = variants(parts[pi], s.func != nullptr ? s.func : "", vs);
                std::vector<std::pair<int, int>> ranges;
                const std::vector<std::string> gs = parts.size() > 1 ? std::vector<std::string>{seqs[pi]} : seqs;
                for (const std::string& g : gs) {
                    const size_t dash = g.find('-');
                    const std::string lo = g.substr(0, dash);
                    const std::string hi = dash == std::string::npos ? std::string() : g.substr(dash + 1);
                    ranges.push_back({std::atoi(lo.c_str()), std::atoi((hi.empty() ? lo : hi).c_str())});
                }
                if (!vok || ranges.empty()) {
                    ok = false;
                    break;
                }
                int lo = ranges[0].first, hi = ranges[0].second;
                for (const auto& r : ranges) {
                    lo = std::min(lo, r.first);
                    hi = std::max(hi, r.second);
                }
                if (ranges.size() > 1) {
                    std::vector<std::pair<int, int>> sr = ranges;
                    std::sort(sr.begin(), sr.end());
                    for (size_t k = 0; k + 1 < sr.size(); k++) {
                        ok = ok && !(sr[k].second + 1 < sr[k + 1].first); // (two windows apart)
                    }
                    if (!ok) {
                        break;
                    }
                }
                for (const Variant& var : vs) {
                    Tests t;
                    const ParseResult pr = parse(var.text, gswf, gsw, p.room, me, rflags, t);
                    if (pr == kUntestable) {
                        ok = false;
                        break;
                    }
                    if (pr == kDead) {
                        continue; // (never true: no rows)
                    }
                    Ranges win{{lo, hi}};
                    for (const auto& c : var.cuts) {
                        win = cut(win, c[0], c[1], c[2] != 0);
                    }
                    for (const auto& c : t.seq) {
                        win = cut(win, c[0], c[1], c[2] != 0);
                    }
                    for (const auto& w : win) {
                        PortRemakeStateRow r;
                        r.room = p.room;
                        r.record = p.rec;
                        r.act = p.act;
                        r.clip = p.arg;
                        r.layer = lay;
                        r.lo = w.first;
                        r.hi = w.second;
                        for (size_t k = 0; k < t.flags.size(); k++) {
                            r.flags[k] = {t.flags[k].first, t.flags[k].second};
                        }
                        for (size_t k = 0; k < t.words.size(); k++) {
                            r.words[k] = {t.words[k][0], t.words[k][1], t.words[k][2], t.words[k][3], t.words[k][4]};
                        }
                        r.peach = t.peach;
                        r.koopa = t.koopa;
                        for (size_t k = 0; k < t.bero.size(); k++) {
                            r.bero[k] = t.bero[k];
                        }
                        for (size_t k = 0; k < t.map.size(); k++) {
                            r.map[k] = t.map[k];
                        }
                        for (size_t k = 0; k < t.items.size(); k++) {
                            r.items[k] = {t.items[k].first, t.items[k].second};
                        }
                        r.exclGc = exclFor(s, pi, parts.size());
                        out.push_back(std::move(r));
                    }
                }
            }
            if (!ok) {
                bad.insert(key);
                continue;
            }
            if (!out.empty()) {
                auto& v = per[key];
                v.insert(v.end(), out.begin(), out.end());
            }
        }
    }
    Built b;
    for (auto& kv : per) {
        if (bad.count(kv.first) != 0) {
            continue;
        }
        b.kept++;
        b.rows.insert(b.rows.end(), kv.second.begin(), kv.second.end());
    }
    b.bad = (int)bad.size();
    return b;
}

// the records' own flags (+0x38) by (room, record): data_Mobj, then data_Aobj over it (recflags)
RecFlags readRecFlags() {
    RecFlags out;
    for (int ri = 0; ri < rtScriptRoomCount(); ri++) {
        const std::string room = rtScriptRoomName(ri);
        for (const char* file : {"data_Mobj", "data_Aobj"}) {
            const std::string rel = "data/map/" + room + "/" + file + ".elf.zst";
            if (!rtRemakeFileExists(rel.c_str())) {
                continue;
            }
            RtElf* e = rtElfLoad(rel.c_str());
            if (e == nullptr) {
                continue;
            }
            const RtSym* s = rtElfSymSuffix(e, "s_disposMobjE");
            const long num = rtElfNum(e, "disposMobj_numE");
            if (rtElfCheckTable(rel.c_str(), s, 0x158, num)) {
                for (long i = 0; i < num; i++) {
                    const char* name = rtElfStr(e, s, (uint64_t)i * 0x158 + 8);
                    const char* flag = rtElfStr(e, s, (uint64_t)i * 0x158 + 0x38);
                    out[{room, name != nullptr ? name : "None"}] = flag != nullptr ? flag : "";
                }
            }
            rtElfFree(e);
        }
    }
    return out;
}

// the generator's CALL_WORDS: a helper call that stands where a GameCube story word does
struct CallWord {
    const char* call;
    const char* word;
};
const CallWord kCallWordsRaw[] = {
#define REMAKE_CALLWORD(call, word) {call, word},
#define REMAKE_SEQHELPER(call, from, fromAdd, to, toAdd)
#define REMAKE_SEQPHI(func, phi, from, fromAdd, to, toAdd, inside, outside)
#define REMAKE_CALLOR(call, pos, part, kind, a, aAdd, b, bAdd, value)
#define REMAKE_ROOMTERM(room, term, gcName, gc, value)
#define REMAKE_ITEMPAIR(remake, gcName, gc)
#define REMAKE_FLAGPHI(func, phi, pos, neg)
#define REMAKE_SEQFLAG(name, from, fromAdd)
#include "remake_3d_staterules.inc"
#undef REMAKE_CALLWORD
#undef REMAKE_SEQHELPER
#undef REMAKE_SEQPHI
#undef REMAKE_CALLOR
#undef REMAKE_ROOMTERM
#undef REMAKE_ITEMPAIR
#undef REMAKE_FLAGPHI
#undef REMAKE_SEQFLAG
    {nullptr, nullptr},
};
const CallWord* kCallWords = kCallWordsRaw; // (its keys resolved: resolveRules)

// ---------------------------------------------------------------- the rules' one-way keys
// The rules (remake_3d_staterules.inc) name every remake name by a one-way key: "#h" + the 64-bit FNV-1a of the name
// (a run of letters, digits, '_' and "::"). Each build hashes the names of the player's own files (every token of the
// scripts' rows, the story step names, the records' flags, the bridge table's names file) and reads the rules with
// their keys made names again; a key no name answers stays as it is (it then matches nothing, as an unknown name).
using KeyNames = std::unordered_map<std::string, std::string>;

bool tokChar(char c) {
    return std::isalnum((unsigned char)c) || c == '_';
}

std::string keyOf(const char* p, size_t n) {
    uint64_t h = 0xCBF29CE484222325ull;
    for (size_t i = 0; i < n; i++) {
        h = (h ^ (unsigned char)p[i]) * 0x100000001B3ull;
    }
    char k[24];
    std::snprintf(k, sizeof(k), "#h%016llx", (unsigned long long)h);
    return k;
}

// every name in text (the rules' tokens: [A-Za-z_][A-Za-z0-9_]*(::[A-Za-z_][A-Za-z0-9_]*)*)
void keyNamesAdd(KeyNames& d, const char* text) {
    if (text == nullptr) {
        return;
    }
    const char* p = text;
    while (*p != '\0') {
        if (!(std::isalpha((unsigned char)*p) || *p == '_') || (p != text && tokChar(p[-1]))) {
            p++;
            continue;
        }
        const char* e = p;
        for (;;) {
            while (tokChar(*e)) {
                e++;
            }
            if (e[0] == ':' && e[1] == ':' && (std::isalpha((unsigned char)e[2]) || e[2] == '_')) {
                e += 2;
                continue;
            }
            break;
        }
        d.emplace(keyOf(p, (size_t)(e - p)), std::string(p, (size_t)(e - p)));
        p = e;
    }
}

void keyNameAdd(void* user, const char* name) {
    keyNamesAdd(*static_cast<KeyNames*>(user), name);
}

KeyNames keyNames(const RecFlags& rflags) {
    KeyNames d;
    for (int ri = 0; ri < rtScriptRoomCount(); ri++) {
        const RtStmt* st = nullptr;
        const int n = rtScriptRoom(rtScriptRoomName(ri), &st);
        for (int i = 0; i < n; i++) {
            const RtStmt& s = st[i];
            for (const char* t : {s.target, s.action, s.condition, s.func, s.entry}) {
                keyNamesAdd(d, t);
            }
            for (int a = 0; a < s.nArgs; a++) {
                keyNamesAdd(d, s.args[a]);
            }
        }
    }
    for (int i = 0; i < rtScriptSeqCount(); i++) {
        keyNamesAdd(d, rtScriptSeqName(i));
    }
    for (const auto& kv : rflags) {
        keyNamesAdd(d, kv.second.c_str());
    }
    portRemakeBridgeNames(keyNameAdd, &d);
    return d;
}

struct Rules {
    std::deque<std::string> text; // (the resolved strings: the tables' pointers into it)
    std::vector<SeqHelper> seqHelpers;
    std::vector<SeqPhi> seqPhis;
    std::vector<CallOr> callOrs;
    std::vector<RoomTerm> roomTerms;
    std::vector<ItemPair> itemPairs;
    std::vector<FlagPhi> flagPhis;
    std::vector<SeqFlag> seqFlags;
    std::vector<CallWord> callWords;
    int keys = 0, found = 0;
};
Rules sRules; // (made and read under the script lock: each build)

const char* resolved(Rules& r, const KeyNames& d, const char* s) {
    if (s == nullptr) {
        return nullptr;
    }
    std::string o;
    for (const char* p = s; *p != '\0';) {
        if (p[0] == '#' && p[1] == 'h' && std::strspn(p + 2, "0123456789abcdef") >= 16) {
            const std::string k(p, 18);
            const auto it = d.find(k);
            r.keys++;
            r.found += it != d.end();
            o += it != d.end() ? it->second : k;
            p += 18;
            continue;
        }
        o += *p++;
    }
    r.text.push_back(std::move(o));
    return r.text.back().c_str();
}

template <class T, class F> void resolveTable(std::vector<T>& out, const T* raw, F fix) {
    out.clear();
    for (const T* t = raw;; t++) {
        out.push_back(*t);
        if (*reinterpret_cast<const char* const*>(t) == nullptr) {
            break; // (the closing row)
        }
        fix(out.back());
    }
}

// the tables with their keys made the player's names (kSeqHelpers ... kCallWords point at them)
void resolveRules(const RecFlags& rflags) {
    const KeyNames d = keyNames(rflags);
    Rules& r = sRules;
    r = Rules{};
    auto x = [&r, &d](const char*& s) { s = resolved(r, d, s); };
    resolveTable(r.seqHelpers, kSeqHelpersRaw, [&](SeqHelper& t) { x(t.call), x(t.from), x(t.to); });
    resolveTable(r.seqPhis, kSeqPhisRaw,
                 [&](SeqPhi& t) { x(t.func), x(t.phi), x(t.from), x(t.to), x(t.inside), x(t.outside); });
    resolveTable(r.callOrs, kCallOrsRaw, [&](CallOr& t) { x(t.call), x(t.a), x(t.b); });
    resolveTable(r.roomTerms, kRoomTermsRaw, [&](RoomTerm& t) { x(t.room), x(t.term), x(t.gcName); });
    resolveTable(r.itemPairs, kItemPairsRaw, [&](ItemPair& t) { x(t.remake); });
    resolveTable(r.flagPhis, kFlagPhisRaw, [&](FlagPhi& t) { x(t.func), x(t.phi), x(t.pos), x(t.neg); });
    resolveTable(r.seqFlags, kSeqFlagsRaw, [&](SeqFlag& t) { x(t.name), x(t.from); });
    resolveTable(r.callWords, kCallWordsRaw, [&](CallWord& t) { x(t.call); });
    kSeqHelpers = r.seqHelpers.data();
    kSeqPhis = r.seqPhis.data();
    kCallOrs = r.callOrs.data();
    kRoomTerms = r.roomTerms.data();
    kItemPairs = r.itemPairs.data();
    kFlagPhis = r.flagPhis.data();
    kSeqFlags = r.seqFlags.data();
    kCallWords = r.callWords.data();
    std::printf("[rmflags] states: %d of the rules' %d keys are names in your files (%zu names)\n", r.found, r.keys,
                d.size());
}

std::mutex sMu;
std::shared_ptr<const PortRemakeStates> sTables;
// the story-flag pairs, from the bridge table made on the player's machine (taken on the game thread once it is read)
bool sPairsTaken;
Names sPairF, sPairW;

// a GameCube flag / word name's number ("<BASE>+<i>": the base's + i); -1 none
int gcNumber(int gsw, const char* key) {
    const char* plus = std::strchr(key, '+');
    const std::string base = plus != nullptr ? std::string(key, (size_t)(plus - key)) : std::string(key);
    const PortNamedValue* t = gsw ? portGswNames : portGswfNames;
    const int n = gsw ? portGswNamesCount : portGswfNamesCount;
    for (int i = 0; i < n; i++) {
        if (base == t[i].name) {
            return t[i].value + (plus != nullptr ? std::atoi(plus + 1) : 0);
        }
    }
    return -1;
}

void pairTake(void* user, int gsw, const char* scope, const char* gcKey, const char* remake, int conf) {
    (void)user;
    // the generator's flagmap/flagextra: hand-checked or high-confidence pairs of the same kind; of the arrays the
    // plain base+i ones (not the tattle flags, named from another table, nor the two-byte Glitz Pit points)
    if (conf < PORT_RB_POSITION || remake[0] == '\0' || (scope[0] != '\0' && std::strcmp(scope, "#array") != 0) ||
        (std::strncmp(remake, "GSWF_", 5) == 0) == (gsw != 0) ||
        std::strncmp(gcKey, "GSWF_TATTLE_BASE+", 17) == 0 || std::strncmp(gcKey, "GSW_TOU_FIGHTER_POINTS_BASE+", 28) == 0) {
        return;
    }
    const int num = gcNumber(gsw, gcKey);
    if (num >= 0) {
        (gsw ? sPairW : sPairF)[remake] = num;
    }
}

void pairsTake() {
    sPairF.clear();
    sPairW.clear();
    const int n = portRemakeBridgeFlagPairs(pairTake, nullptr);
    size_t words = 0; // (the call words, REMAKE_CALLWORD: added at each build, their keys resolved)
    for (const CallWord* c = kCallWordsRaw; c->call != nullptr; c++) {
        words += gcNumber(1, c->word) >= 0;
    }
    std::printf("[rmflags] states: %zu story-flag pairs from your files (the bridge table: %d rows)\n",
                sPairF.size() + sPairW.size() + words, n);
}

std::shared_ptr<const PortRemakeStates> buildNow() {
    auto t = std::make_shared<PortRemakeStates>(portRemakeStatesBuild());
    std::printf("[remake] states: %d records (%zu rows), %d left to the old path; %d nodes (%zu rows), %d left\n",
                t->recordsKept, t->records.size(), t->recordsSkipped, t->nodesKept, t->nodes.size(),
                t->nodesSkipped);
    return t;
}

// the bridge table was read: its pairs now; on the bridge's own thread (a first launch) the tables made at once too
void bridgeLoaded(int offThread) {
    {
        std::lock_guard<std::mutex> l(sMu);
        pairsTake();
        sPairsTaken = true;
        sTables = nullptr;
    }
    if (offThread && portRemakeScriptReady() == 1) {
        portRemakeScriptLock();
        std::shared_ptr<const PortRemakeStates> t = buildNow();
        portRemakeScriptUnlock();
        std::lock_guard<std::mutex> l(sMu);
        sTables = t;
    }
}

// after every (re)load of the scripts: made again, now when the pairs are in, else on the game thread once they are
void prepHook() {
    std::shared_ptr<const PortRemakeStates> t;
    bool taken;
    {
        std::lock_guard<std::mutex> l(sMu);
        sTables = nullptr;
        taken = sPairsTaken;
    }
    if (taken) {
        t = buildNow();
        std::lock_guard<std::mutex> l(sMu);
        sTables = t;
    }
}

} // namespace

PortRemakeStates portRemakeStatesBuild() {
    Names gswf, gsw;
    {
        std::lock_guard<std::mutex> l(sMu);
        gswf = sPairF;
        gsw = sPairW;
    }
    const RecFlags rflags = readRecFlags();
    resolveRules(rflags);
    for (const CallWord* c = kCallWords; c->call != nullptr; c++) { // (a call that stands where a story word does)
        const int num = gcNumber(1, c->word);
        if (num >= 0) {
            gsw[c->call] = num;
        }
    }
    PortRemakeStates o;
    Built r = build(pickRecord, gswf, gsw, rflags);
    Built n = build(pickNode, gswf, gsw, rflags);
    o.records = std::move(r.rows);
    o.recordsKept = r.kept;
    o.recordsSkipped = r.bad;
    o.nodes = std::move(n.rows);
    o.nodesKept = n.kept;
    o.nodesSkipped = n.bad;
    return o;
}

std::shared_ptr<const PortRemakeStates> portRemakeStatesGet() {
    static bool hooked = false;
    if (!hooked) {
        hooked = true;
        portRemakeBridgeOnLoad(bridgeLoaded);
        portRemakeScriptAddHook(prepHook);
    }
    portRemakeScriptPrepStart();
    bool taken;
    {
        std::lock_guard<std::mutex> l(sMu);
        taken = sPairsTaken;
    }
    if (!taken && portRemakeBridgeReady() == 1) { /* (the bridge table is read: its story-flag pairs) */
        std::lock_guard<std::mutex> l(sMu);
        pairsTake();
        sPairsTaken = taken = true;
    }
    if (portRemakeScriptReady() != 1) {
        return nullptr;
    }
    {
        std::lock_guard<std::mutex> l(sMu);
        if (sTables != nullptr || !taken) {
            return sTables;
        }
    }
    if (!portRemakeScriptTryLock()) { /* (a load or another reader: a later frame) */
        return nullptr;
    }
    std::shared_ptr<const PortRemakeStates> t = buildNow();
    portRemakeScriptUnlock();
    std::lock_guard<std::mutex> l(sMu);
    sTables = t;
    return sTables;
}

std::string portRemakeStateRowText(const PortRemakeStateRow& r) {
    // (the generator's line: clip layer, flags x4, words x12, bero x4, map x4, items x2)
    char buf[256];
    std::snprintf(buf, sizeof(buf), "    {\"%s\", \"%s\", '%c', \"%s\", %d, %d, %d, {", r.room.c_str(), r.record.c_str(),
                  r.act, r.clip.c_str(), r.layer, r.lo, r.hi);
    std::string o = buf;
    for (size_t k = 0; k < kFlags; k++) {
        std::snprintf(buf, sizeof(buf), "%s{%d, %d}", k != 0 ? ", " : "", r.flags[k].flag, r.flags[k].want);
        o += buf;
    }
    o += "}, {";
    for (size_t k = 0; k < kWords; k++) {
        const auto& w = r.words[k];
        std::snprintf(buf, sizeof(buf), "%s{%d, %d, %d, %d, %d}", k != 0 ? ", " : "", w.word, w.add, w.mod, w.op, w.val);
        o += buf;
    }
    std::snprintf(buf, sizeof(buf), "}, %d, %d, {", r.peach, r.koopa);
    o += buf;
    for (size_t k = 0; k < kBero; k++) {
        o += (k != 0 ? ", \"" : "\"") + r.bero[k] + "\"";
    }
    o += "}, {";
    for (size_t k = 0; k < kMap; k++) {
        o += (k != 0 ? ", \"" : "\"") + r.map[k] + "\"";
    }
    o += "}, {";
    for (size_t k = 0; k < kItems; k++) {
        std::snprintf(buf, sizeof(buf), "%s{%d, %d}", k != 0 ? ", " : "", r.items[k].item, r.items[k].want);
        o += buf;
    }
    return o + "}},";
}
