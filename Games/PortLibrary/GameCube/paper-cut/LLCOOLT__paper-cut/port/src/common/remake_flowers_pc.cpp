// Remake maps: the GameCube flowers' colours from the player's own map files (port/remake_flowers.h).
#include "port/remake_flowers.h"

#include <cstring>

namespace {

const char* const kSheets[] = {"hei_ine_hana", "nok_ine_03"};
const char* const kSkipGroups[] = {"S_ie_kabins", "S_yad_kabin", "S_son_kabin", "S_taro_kabin"};
constexpr float kBand = 0.225f; // the flower's rows (0-35 of 160)
constexpr uint32_t kHeader = 0x20;

struct File {
    const uint8_t* b;
    size_t n;
    uint32_t dataSize = 0;
    bool okAbs(uint64_t o, uint64_t k) const { return o + k <= n; }
    uint32_t a32(uint64_t o) const {
        return okAbs(o, 4) ? uint32_t(b[o]) << 24 | uint32_t(b[o + 1]) << 16 | uint32_t(b[o + 2]) << 8 | b[o + 3] : 0;
    }
    // offsets inside the data (the file's unrelocated pointers)
    bool ok(uint64_t o, uint64_t k) const { return o + k <= dataSize; }
    uint8_t u8(uint32_t o) const { return ok(o, 1) ? b[kHeader + o] : 0; }
    uint16_t u16(uint32_t o) const { return ok(o, 2) ? uint16_t(b[kHeader + o] << 8 | b[kHeader + o + 1]) : 0; }
    int16_t s16(uint32_t o) const { return int16_t(u16(o)); }
    uint32_t u32(uint32_t o) const { return ok(o, 4) ? a32(kHeader + o) : 0; }
    int32_t s32(uint32_t o) const { return int32_t(u32(o)); }
    float f32(uint32_t o) const {
        const uint32_t v = u32(o);
        float f;
        std::memcpy(&f, &v, 4);
        return f;
    }
    std::string str(uint32_t o) const {
        std::string s;
        for (uint32_t i = o; ok(i, 1) && b[kHeader + i] != 0 && s.size() < 128; i++) {
            s += char(b[kHeader + i]);
        }
        return s;
    }
};

struct Vtx {
    int clr; // colour index, -1 none
    float v;
};

struct Counts { // colours in the order first met (ties go to the first)
    std::vector<std::pair<uint32_t, int>> c;
    void add(uint32_t rgb) {
        for (auto& e : c) {
            if (e.first == rgb) {
                e.second++;
                return;
            }
        }
        c.push_back({rgb, 1});
    }
};

// one primitive's vertices -> whether a triangle's UV centre is in the flower band
bool inBand(uint8_t op, const std::vector<Vtx>& vs) {
    auto band = [&](size_t a, size_t b, size_t c) { return (vs[a].v + vs[b].v + vs[c].v) / 3.0f < kBand; };
    if (op == 0x98) { // strip
        for (size_t i = 0; i + 2 < vs.size(); i++) {
            if (band(i, i + 1, i + 2)) {
                return true;
            }
        }
    } else if (op == 0x90) { // triangles
        for (size_t i = 0; i + 2 < vs.size(); i += 3) {
            if (band(i, i + 1, i + 2)) {
                return true;
            }
        }
    } else if (op == 0xA0) { // fan
        for (size_t i = 1; i + 1 < vs.size(); i++) {
            if (band(0, i, i + 1)) {
                return true;
            }
        }
    }
    return false;
}

void joint(const File& f, uint32_t j, std::vector<std::string>& path, std::vector<PortRemakeFlower>& out, int depth) {
    for (int guard = 0; j != 0 && f.ok(j, 0x60) && guard < 100000 && depth < 64; guard++, j = f.u32(j + 0x10)) {
        const std::string name = f.str(f.u32(j));
        Counts cols;
        bool flower = false;
        bool skip = false;
        for (const std::string& g : path) {
            for (const char* s : kSkipGroups) {
                skip = skip || g == s;
            }
        }
        const uint32_t parts = f.u32(j + 0x5C);
        for (uint32_t p = 0; p < parts && p < 256 && !skip; p++) {
            const uint32_t mat = f.u32(j + 0x60 + p * 8), mesh = f.u32(j + 0x64 + p * 8);
            if (mat == 0 || mesh == 0 || f.u8(mat + 0xB) == 0) {
                continue;
            }
            const uint32_t smp = f.u32(mat + 0xC), tex = smp != 0 ? f.u32(smp) : 0;
            const std::string tname = tex != 0 ? f.str(f.u32(tex)) : std::string();
            bool sheet = false;
            for (const char* s : kSheets) {
                sheet = sheet || tname == s;
            }
            if (!sheet) {
                continue;
            }
            const bool packed = f.u8(mesh + 3) != 0;
            const int32_t ndl = f.s32(mesh + 4);
            const uint32_t mask = f.u32(mesh + 8), vcd = f.u32(mesh + 0xC);
            const uint32_t clr = f.u32(vcd + 0xC), texa = f.u32(vcd + 0x18);
            const int32_t tfrac = f.s32(vcd + 0x48);
            if (tfrac < 0 || tfrac > 15) {
                continue;
            }
            auto addColours = [&](const std::vector<Vtx>& vs) {
                for (const Vtx& x : vs) {
                    if (x.clr >= 0) {
                        const uint32_t at = clr + 4 + uint32_t(x.clr) * 4;
                        cols.add(uint32_t(f.u8(at)) << 16 | uint32_t(f.u8(at + 1)) << 8 | f.u8(at + 2));
                    }
                }
            };
            for (int32_t li = 0; li < ndl && li < 4096; li++) {
                if (!packed) {
                    const uint32_t dl = f.u32(mesh + 0x10 + uint32_t(li) * 4);
                    const int32_t n = f.s32(dl);
                    std::vector<Vtx> vs;
                    for (int32_t k = 0; k < n && k < 65536; k++) {
                        const uint32_t r = dl + 4 + uint32_t(k) * 0x18;
                        const int ci = f.s16(r + 4), ti = f.s16(r + 8);
                        vs.push_back({ci, ti >= 0 ? f.f32(texa + 4 + uint32_t(ti) * 8 + 4) : 9.0f});
                    }
                    if (inBand(0x98, vs)) {
                        flower = true;
                        addColours(vs);
                    }
                    continue;
                }
                const uint32_t off = f.u32(mesh + 0x10 + uint32_t(li) * 8);
                const uint32_t size = f.u32(mesh + 0x14 + uint32_t(li) * 8);
                const bool hasc = (mask & 4) != 0;
                int texs = 0;
                while (texs < 8 && (mask & (1u << (texs + 4))) != 0) {
                    texs++;
                }
                const uint32_t nattr = 2 + ((mask & 4) != 0) + ((mask & 8) != 0) + uint32_t(texs);
                const uint32_t tiAt = 2 + (hasc ? 1 : 0) + ((mask & 8) != 0 ? 1 : 0);
                if (tiAt >= nattr) {
                    continue; // (no texture coordinates)
                }
                uint32_t q = off;
                const uint64_t end = uint64_t(off) + size;
                while (q < end && f.ok(q, 1)) {
                    const uint8_t op = f.u8(q);
                    if (op == 0) {
                        q++;
                        continue;
                    }
                    const uint16_t n = f.u16(q + 1);
                    q += 3;
                    std::vector<Vtx> vs;
                    vs.reserve(n);
                    for (uint16_t k = 0; k < n; k++, q += nattr * 2) {
                        const int ci = hasc ? int(f.u16(q + 4)) : -1;
                        const uint16_t ti = f.u16(q + tiAt * 2);
                        vs.push_back({ci, float(f.s16(texa + 4 + uint32_t(ti) * 4 + 2)) / float(1 << tfrac)});
                    }
                    if (!f.ok(q, 0)) {
                        break;
                    }
                    if (inBand(uint8_t(op & 0xF8), vs)) {
                        flower = true;
                        addColours(vs);
                    }
                }
            }
        }
        if (flower) {
            PortRemakeFlower o;
            o.part = name;
            uint32_t c = 0xFFFFFF;
            int best = 0;
            for (const auto& e : cols.c) {
                if (e.second > best) {
                    best = e.second;
                    c = e.first;
                }
            }
            o.r = uint8_t(c >> 16);
            o.g = uint8_t(c >> 8);
            o.b = uint8_t(c);
            o.guess = cols.c.size() > 1 ? 1 : 0;
            for (size_t i = 0; i < path.size(); i++) {
                o.group += (i != 0 ? "/" : "") + path[i];
            }
            out.push_back(std::move(o));
        }
        if (const uint32_t child = f.u32(j + 0xC); child != 0) {
            path.push_back(name);
            joint(f, child, path, out, depth + 1);
            path.pop_back();
        }
    }
}

} // namespace

std::vector<PortRemakeFlower> portRemakeFlowersRead(const uint8_t* file, size_t size) {
    std::vector<PortRemakeFlower> out;
    if (file == nullptr || size < kHeader) {
        return out;
    }
    File f{file, size};
    f.dataSize = f.a32(4);
    const uint32_t relCount = f.a32(8), chunkCount = f.a32(0xC), externCount = f.a32(0x10);
    const uint64_t tail = uint64_t(kHeader) + f.dataSize + uint64_t(relCount) * 4;
    const uint64_t strAt = tail + uint64_t(chunkCount) * 8 + uint64_t(externCount) * 8;
    if (f.a32(0) != size || !f.okAbs(kHeader, f.dataSize) || strAt > size) {
        return out;
    }
    uint32_t info = UINT32_MAX;
    for (uint32_t k = 0; k < chunkCount && k < 256; k++) {
        const uint32_t off = f.a32(tail + k * 8);
        std::string s;
        for (uint64_t i = strAt + f.a32(tail + k * 8 + 4); i < size && file[i] != 0 && s.size() < 32; i++) {
            s += char(file[i]);
        }
        if (s == "information") {
            info = off;
        }
    }
    if (info == UINT32_MAX || !f.ok(info, 8)) {
        return out;
    }
    std::vector<std::string> path;
    joint(f, f.u32(info + 4), path, out, 0);
    return out;
}
