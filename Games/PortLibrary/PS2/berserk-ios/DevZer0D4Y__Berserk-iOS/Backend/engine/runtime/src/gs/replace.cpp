#include "replace.hpp"

#include "ps2/os.hpp"
#include "ps2/system.hpp"

// memcpy reads: xxHash's default unaligned pointer reads alias the uint32_t palette and uint8_t GS memory, and with everything inlined the
// compiler may then read a palette before writing it (a wrong hash that went away when the palette was printed first).
#define XXH_FORCE_MEMORY_ACCESS 0
#define XXH_INLINE_ALL
#define XXH_STATIC_LINKING_ONLY
#include "../third_party/xxhash.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <string>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <unordered_map>
#include <vector>

namespace ps2::gs {
namespace gpu {
bool replace_ready(std::uint32_t &format, std::uint32_t &layers);
void replace_upload(const replace::Upload &upload);
}
std::uint32_t pixel_byte_address(std::uint32_t psm, std::uint32_t bp, std::uint32_t bw, std::uint32_t x, std::uint32_t y);
}

namespace ps2::gs::replace {

namespace {

#pragma pack(push, 1)
struct Entry {  // ports/berserk/mods.py, textures.idx
    std::uint64_t tex, clut;
    std::uint32_t bits;
    std::uint16_t width, height;
    std::uint32_t format, pad;
    std::uint64_t at, size;
};
#pragma pack(pop)
static_assert(sizeof(Entry) == 48);

struct Pack {
    bool tried = false, ok = false;
    std::vector<bool> shapes = std::vector<bool>(64 * 16 * 16, false);  // the PSM, TW and TH the pack has textures for
    std::vector<Entry> index;
    const std::uint8_t *data = nullptr;
    std::size_t size = 0;
};
Pack g_pack;

std::array<std::uint16_t, 512> g_clut{};  // the GS CLUT buffer as PCSX2 keeps it (GSClut::m_clut): 32-bit entries split in halves at i and i + 256
std::uint64_t g_clut_serial = 1;

// When each 8 KiB page of GS memory was last written (a count of writes): a texture is hashed again only when a page it lies in changed.
constexpr std::uint32_t kPages = kMemorySize / 8192u;
std::array<std::uint64_t, kPages> g_page_written{};
std::uint64_t g_writes = 1;

// A buffer's page size in pixels for its format (4-bit 128x128, 8-bit 128x64, 16-bit 64x64, the others 64x32).
void page_size(std::uint32_t psm, std::uint32_t &pw, std::uint32_t &ph) {
    switch (psm) {
    case 0x14: pw = 128; ph = 128; break;  // PSMT4
    case 0x13: pw = 128; ph = 64; break;   // PSMT8
    case 0x02: case 0x0A: case 0x32: case 0x3A: pw = 64; ph = 64; break;  // PSMCT16, PSMCT16S, PSMZ16, PSMZ16S
    default: pw = 64; ph = 32; break;
    }
}

// The 8 KiB pages a rectangle of a buffer lies in: [first, first + count) modulo the memory (count kPages: all of it).
void page_span(std::uint32_t psm, std::uint32_t bp, std::uint32_t bw, std::uint32_t x0, std::uint32_t y0, std::uint32_t x1, std::uint32_t y1,
               std::uint32_t &first, std::uint32_t &count) {
    std::uint32_t pw, ph;
    page_size(psm, pw, ph);
    // Pixel (0, 0) of a page lies at its start, so these are where the page of the first pixel and that of the last begin; a buffer
    // that does not begin on a page boundary (bp in 256-byte blocks) straddles two 8 KiB pages per GS page, hence the + 8191.
    const std::uint32_t begin = pixel_byte_address(psm, bp, bw, x0 & ~(pw - 1u), y0 & ~(ph - 1u));
    const std::uint32_t end = pixel_byte_address(psm, bp, bw, x1 & ~(pw - 1u), y1 & ~(ph - 1u)) + 8191u;
    first = begin / 8192u;
    const std::uint32_t last = end / 8192u;
    count = last >= first ? std::min(last - first + 1u, kPages) : kPages;  // wrapped around the end of memory: all of it
}

// The latest write to any page of TEX0's texture.
std::uint64_t texture_written(std::uint64_t tex0) {
    const std::uint32_t tbp = static_cast<std::uint32_t>(tex0) & 0x3FFFu, tbw = static_cast<std::uint32_t>(tex0 >> 14) & 0x3Fu;
    const std::uint32_t psm = static_cast<std::uint32_t>(tex0 >> 20) & 0x3Fu;
    const std::uint32_t tw = 1u << std::min<std::uint32_t>(static_cast<std::uint32_t>(tex0 >> 26) & 0xFu, 10u);
    const std::uint32_t th = 1u << std::min<std::uint32_t>(static_cast<std::uint32_t>(tex0 >> 30) & 0xFu, 10u);
    std::uint32_t first, count;
    page_span(psm, tbp, tbw, 0, 0, tw - 1u, th - 1u, first, count);
    std::uint64_t latest = 0;
    for (std::uint32_t i = 0; i < count; ++i) latest = std::max(latest, g_page_written[(first + i) % kPages]);
    return latest;
}

// What a TEX0 (with its TEXA) was found to be: its hashes, kept while its pages and the CLUT stay the same, and the setup word they
// led to (`resolved` false: look the hashes up again, after the replacement left the atlas).
struct Cached {
    std::uint64_t written = 0, tex_hash = 0, clut_serial = 0, clut_hash = 0;
    std::uint32_t word = 0xFFFFFFFFu;
    std::size_t entry = 0;  // the pack entry `word` is the resident copy of (g_resident's key), while word is not 0xFFFFFFFF
    bool hashed = false, resolved = false;
};
std::unordered_map<std::uint64_t, Cached> g_cache;

// Residency in the atlas: square cells of a power-of-two size (in kAtlasCell units), buddy-allocated per layer.
struct Resident {
    std::uint32_t layer = 0, x = 0, y = 0, order = 0;
    std::uint64_t last_frame = 0;
    std::uint32_t word = 0;
};
std::unordered_map<std::size_t, Resident> g_resident;  // by index entry
std::uint32_t g_format = 0, g_layers = 0;
constexpr std::uint32_t kOrders = 8;  // 16 << 7 = 2048
std::vector<std::array<std::vector<std::uint32_t>, kOrders>> g_free;  // per layer and order: free cell positions (packed y << 16 | x, in cells)
std::uint64_t g_hits = 0, g_misses = 0, g_uploads = 0;

bool load_pack() {
    Pack &p = g_pack;
    if (p.tried) return p.ok;
    p.tried = true;
    const std::string dir = os::env("PS2_TEXTURE_PACK");
    if (dir.empty()) return false;
    std::FILE *idx = std::fopen((dir + "/textures.idx").c_str(), "rb");
    if (!idx) {
        std::fprintf(stderr, "[textures] no textures.idx in %s\n", dir.c_str());
        return false;
    }
    char magic[4];
    std::uint32_t version = 0, count = 0;
    const bool header = std::fread(magic, 4, 1, idx) == 1 && std::fread(&version, 4, 1, idx) == 1 && std::fread(&count, 4, 1, idx) == 1;
    if (header && std::memcmp(magic, "BKTX", 4) == 0 && version == 1) {
        p.index.resize(count);
        if (std::fread(p.index.data(), sizeof(Entry), count, idx) != count) p.index.clear();
    }
    std::fclose(idx);
    const int fd = ::open((dir + "/textures.pak").c_str(), O_RDONLY);
    struct stat st{};
    if (fd < 0 || ::fstat(fd, &st) != 0 || p.index.empty()) {
        if (fd >= 0) ::close(fd);
        std::fprintf(stderr, "[textures] the pack in %s is incomplete\n", dir.c_str());
        return false;
    }
    void *map = ::mmap(nullptr, static_cast<std::size_t>(st.st_size), PROT_READ, MAP_PRIVATE, fd, 0);
    ::close(fd);
    if (map == MAP_FAILED) return false;
    p.data = static_cast<const std::uint8_t *>(map);
    for (const Entry &e : p.index) p.shapes[(e.bits & 63u) * 256 + ((e.bits >> 6) & 15u) * 16 + ((e.bits >> 10) & 15u)] = true;
    p.size = static_cast<std::size_t>(st.st_size);
    if (!gpu::replace_ready(g_format, g_layers) || !g_layers) {
        std::fprintf(stderr, "[textures] no texture atlas on the GPU: the pack stays off\n");
        return false;
    }
    g_free.assign(g_layers, {});
    for (std::uint32_t l = 0; l < g_layers; ++l) g_free[l][kOrders - 1].push_back(0);
    p.ok = true;
    std::fprintf(stderr, "[textures] %zu replacement textures (%.0f MiB), atlas %u layers of %ux%u (%s)\n", p.index.size(), p.size / 1048576.0,
                 g_layers, kAtlasSize, kAtlasSize, g_format ? "BC" : "RGBA8");
    return true;
}

struct Psm {
    std::uint32_t bsx, bsy, pal;
    bool full;  // PCSX2's fmsk is 0xFFFFFFFF: the texture's blocks hold nothing else
    bool known;
};

Psm psm_info(std::uint32_t psm) {
    switch (psm) {
    case 0x00: return {8, 8, 0, true, true};      // PSMCT32
    case 0x01: return {8, 8, 0, false, true};     // PSMCT24
    case 0x02: case 0x0A: return {16, 8, 0, false, true};  // PSMCT16, PSMCT16S
    case 0x13: return {16, 16, 256, true, true};  // PSMT8
    case 0x14: return {32, 16, 16, true, true};   // PSMT4
    case 0x1B: return {8, 8, 256, false, true};   // PSMT8H
    case 0x24: case 0x2C: return {8, 8, 16, false, true};  // PSMT4HL, PSMT4HH
    default: return {8, 8, 0, false, false};
    }
}

std::uint32_t expand16(std::uint32_t c, std::uint64_t texa) {
    const std::uint32_t ta0 = static_cast<std::uint32_t>(texa) & 0xFFu, aem = static_cast<std::uint32_t>(texa >> 15) & 1u;
    const std::uint32_t ta1 = static_cast<std::uint32_t>(texa >> 32) & 0xFFu;
    const std::uint32_t rgb = ((c & 0x1Fu) << 3) | (((c >> 5) & 0x1Fu) << 11) | (((c >> 10) & 0x1Fu) << 19);
    const std::uint32_t a = (c & 0x8000u) ? ta1 : (aem && !(c & 0x7FFFu)) ? 0u : ta0;
    return rgb | (a << 24);
}

// PCSX2 GSTextureCache HashTextureLevel: the texture's 256-byte blocks in block order, or (small textures, and formats that share their
// words with other data) the texels read out as indices or colours, row by row.
std::uint64_t texture_hash(std::uint64_t tex0, std::uint64_t texa) {
    const std::uint32_t tbp = static_cast<std::uint32_t>(tex0) & 0x3FFFu, tbw = static_cast<std::uint32_t>(tex0 >> 14) & 0x3Fu;
    const std::uint32_t psm = static_cast<std::uint32_t>(tex0 >> 20) & 0x3Fu;
    const std::uint32_t tw = 1u << std::min<std::uint32_t>(static_cast<std::uint32_t>(tex0 >> 26) & 0xFu, 10u);
    const std::uint32_t th = 1u << std::min<std::uint32_t>(static_cast<std::uint32_t>(tex0 >> 30) & 0xFu, 10u);
    const Psm f = psm_info(psm);
    const std::uint8_t *mem = memory();
    XXH3_state_t state;
    XXH3_64bits_reset(&state);
    if (tw >= f.bsx && th >= f.bsy && f.full) {
        for (std::uint32_t by = 0; by < th / f.bsy; ++by)
            for (std::uint32_t bx = 0; bx < tw / f.bsx; ++bx) {
                const std::uint32_t block = pixel_byte_address(psm, tbp, tbw, bx * f.bsx, by * f.bsy) & ~0xFFu & (kMemorySize - 1);
                XXH3_64bits_update(&state, mem + block, 256);
            }
        return XXH3_64bits_digest(&state);
    }
    const std::uint32_t ta0 = static_cast<std::uint32_t>(texa) & 0xFFu, aem = static_cast<std::uint32_t>(texa >> 15) & 1u;
    std::vector<std::uint8_t> row(static_cast<std::size_t>(tw) * (f.pal ? 1u : 4u));
    for (std::uint32_t y = 0; y < th; ++y) {
        for (std::uint32_t x = 0; x < tw; ++x) {
            std::uint32_t v = read_pixel(psm, tbp, tbw, x, y);
            if (f.pal) {
                row[x] = static_cast<std::uint8_t>(v);
                continue;
            }
            if (psm == 0x01) v = (v & 0xFFFFFFu) | ((aem && !(v & 0xFFFFFFu)) ? 0u : ta0 << 24);
            else if (psm == 0x02 || psm == 0x0A) v = expand16(v, texa);
            std::memcpy(&row[x * 4u], &v, 4);
        }
        XXH3_64bits_update(&state, row.data(), row.size());
    }
    return XXH3_64bits_digest(&state);
}

// PCSX2 GSClut::Read32 and PaletteKeyHash: the palette the texture is read with, as 32-bit colours.
std::uint64_t palette_hash(std::uint64_t tex0, std::uint64_t texa, std::uint32_t pal) {
    const std::uint32_t cpsm = static_cast<std::uint32_t>(tex0 >> 51) & 0xFu, csa = static_cast<std::uint32_t>(tex0 >> 56) & 0x1Fu;
    std::array<std::uint32_t, 256> buff{};
    if (cpsm == 0x00 || cpsm == 0x01) {
        const std::uint32_t base = pal == 256 ? 0u : (csa & 15u) * 16u;
        for (std::uint32_t i = 0; i < pal; ++i) {
            const std::uint32_t at = (base + i) & 255u;
            buff[i] = g_clut[at] | (static_cast<std::uint32_t>(g_clut[at + 256]) << 16);
        }
    } else {
        for (std::uint32_t i = 0; i < pal; ++i) buff[i] = expand16(g_clut[(csa * 16u + i) & 511u], texa);
    }
    return XXH3_64bits(buff.data(), pal * 4u);
}

bool allocate(std::uint32_t order, Resident &r) {
    for (std::uint32_t layer = 0; layer < g_layers; ++layer) {
        auto &lists = g_free[layer];
        std::uint32_t o = order;
        while (o < kOrders && lists[o].empty()) ++o;
        if (o == kOrders) continue;
        std::uint32_t cell = lists[o].back();
        lists[o].pop_back();
        while (o > order) {  // split: keep the first quarter, free the other three
            --o;
            const std::uint32_t half = 1u << o, x = cell & 0xFFFFu, y = cell >> 16;
            lists[o].push_back(y << 16 | (x + half));
            lists[o].push_back((y + half) << 16 | x);
            lists[o].push_back((y + half) << 16 | (x + half));
        }
        r.layer = layer;
        r.x = cell & 0xFFFFu;
        r.y = cell >> 16;
        r.order = order;
        return true;
    }
    return false;
}

void release(const Resident &r) {
    // Cells go back to their order's list; four free buddies merge back into their parent when the list is searched (below).
    auto &lists = g_free[r.layer];
    std::uint32_t o = r.order, x = r.x, y = r.y;
    for (;;) {
        const std::uint32_t size = 1u << o;
        if (o + 1 >= kOrders) break;
        const std::uint32_t px = x & ~(2u * size - 1u), py = y & ~(2u * size - 1u);
        const std::uint32_t quads[4] = {py << 16 | px, py << 16 | (px + size), (py + size) << 16 | px, (py + size) << 16 | (px + size)};
        const std::uint32_t self = y << 16 | x;
        bool all = true;
        for (std::uint32_t q : quads)
            if (q != self && std::find(lists[o].begin(), lists[o].end(), q) == lists[o].end()) all = false;
        if (!all) break;
        for (std::uint32_t q : quads)
            if (q != self) lists[o].erase(std::find(lists[o].begin(), lists[o].end(), q));
        x = px;
        y = py;
        ++o;
    }
    lists[o].push_back(y << 16 | x);
}

std::uint32_t log2u(std::uint32_t v) {
    std::uint32_t n = 0;
    while ((1u << n) < v) ++n;
    return n;
}

std::uint32_t make_resident(std::size_t entry, std::uint32_t tw, std::uint32_t th) {
    const std::uint64_t frame = frame_count();
    if (const auto it = g_resident.find(entry); it != g_resident.end()) {
        it->second.last_frame = frame;
        return it->second.word;
    }
    const Entry &e = g_pack.index[entry];
    const std::uint32_t sx = log2u(std::max<std::uint32_t>(1, e.width / tw)), sy = log2u(std::max<std::uint32_t>(1, e.height / th));
    // Only exact power-of-two enlargements of the PS2 texture; the cell is the square that holds it.
    if ((tw << sx) != e.width || (th << sy) != e.height || sx > 3 || sy > 3 || e.width > kAtlasSize || e.height > kAtlasSize) return 0xFFFFFFFFu;
    if (e.at + e.size > g_pack.size) return 0xFFFFFFFFu;
    const std::uint32_t cells = std::max<std::uint32_t>(1, std::max(e.width, e.height) / kAtlasCell);
    const std::uint32_t order = log2u(cells);
    Resident r;
    while (!allocate(order, r)) {
        // Full: the texture used longest ago goes, if no picture still being drawn can use it.
        auto oldest = g_resident.end();
        for (auto it = g_resident.begin(); it != g_resident.end(); ++it)
            if (it->second.last_frame + 3 < frame && (oldest == g_resident.end() || it->second.last_frame < oldest->second.last_frame)) oldest = it;
        if (oldest == g_resident.end()) return 0xFFFFFFFFu;
        release(oldest->second);
        for (auto &[key, cached] : g_cache)
            if (cached.word == oldest->second.word) cached.resolved = false;
        g_resident.erase(oldest);
    }
    Upload u{r.layer, r.x * kAtlasCell, r.y * kAtlasCell, e.width, e.height, e.format, g_pack.data + e.at, static_cast<std::uint32_t>(e.size)};
    gpu::replace_upload(u);
    ++g_uploads;
    // gs.wgsl, hd_word: bit 31 set (bit 30 clear), layer 24-29, x and y in cells 17-23 and 10-16, the scale's log2 in 8-9 and 6-7.
    r.word = 0x80000000u | (r.layer << 24) | ((r.x & 127u) << 17) | ((r.y & 127u) << 10) | (sx << 8) | (sy << 6);
    r.last_frame = frame;
    g_resident.emplace(entry, r);
    return r.word;
}

}  // namespace

bool active() { return load_pack(); }

void memory_written(std::uint64_t bitbltbuf, std::uint64_t trxpos, std::uint64_t trxreg) {
    const std::uint32_t dbp = static_cast<std::uint32_t>(bitbltbuf >> 32) & 0x3FFFu, dbw = static_cast<std::uint32_t>(bitbltbuf >> 48) & 0x3Fu;
    const std::uint32_t dpsm = static_cast<std::uint32_t>(bitbltbuf >> 56) & 0x3Fu;
    const std::uint32_t x = static_cast<std::uint32_t>(trxpos >> 32) & 0x7FFu, y = static_cast<std::uint32_t>(trxpos >> 48) & 0x7FFu;
    const std::uint32_t w = static_cast<std::uint32_t>(trxreg) & 0xFFFu, h = static_cast<std::uint32_t>(trxreg >> 32) & 0xFFFu;
    const std::uint64_t now = ++g_writes;
    if (w == 0 || h == 0) return;
    std::uint32_t first, count;
    page_span(dpsm, dbp, dbw, x, y, x + w - 1u, y + h - 1u, first, count);
    for (std::uint32_t i = 0; i < count; ++i) g_page_written[(first + i) % kPages] = now;
}

void clut_loaded(std::uint64_t tex0, std::uint64_t texclut) {
    if (!active()) return;
    const std::uint32_t psm = static_cast<std::uint32_t>(tex0 >> 20) & 0x3Fu, cpsm = static_cast<std::uint32_t>(tex0 >> 51) & 0xFu;
    const std::uint32_t csm = static_cast<std::uint32_t>(tex0 >> 55) & 1u, csa = static_cast<std::uint32_t>(tex0 >> 56) & 0x1Fu;
    const std::uint32_t cbp = static_cast<std::uint32_t>(tex0 >> 37) & 0x3FFFu;
    const bool eight = psm == 0x13 || psm == 0x1B;
    const std::uint32_t n = eight ? 256u : 16u;
    const bool wide = cpsm == 0x00 || cpsm == 0x01;
    const std::uint32_t cbw = static_cast<std::uint32_t>(texclut) & 0x3Fu, cou = static_cast<std::uint32_t>(texclut >> 6) & 0x3Fu;
    const std::uint32_t cov = static_cast<std::uint32_t>(texclut >> 12) & 0x3FFu;
    for (std::uint32_t i = 0; i < n; ++i) {
        std::uint32_t x, y, bw = 1;
        if (csm) {
            x = cou * 16u + i;
            y = cov;
            bw = cbw;
        } else if (eight) {
            const std::uint32_t j = (i & ~0x18u) | ((i & 0x08u) << 1) | ((i & 0x10u) >> 1);
            x = j & 15u;
            y = j >> 4;
        } else {
            x = i & 7u;
            y = i >> 3;
        }
        const std::uint32_t c = read_pixel(wide ? 0x00u : cpsm, cbp, bw, x, y);
        if (wide) {
            const std::uint32_t at = eight ? i : ((csa & 15u) * 16u + i) & 255u;
            g_clut[at] = static_cast<std::uint16_t>(c);
            g_clut[at + 256] = static_cast<std::uint16_t>(c >> 16);
        } else {
            g_clut[(csa * 16u + i) & 511u] = static_cast<std::uint16_t>(c);
        }
    }
    ++g_clut_serial;
}

std::uint32_t setup_word(const Context &c, std::uint64_t texa) {
    if (!active()) return 0xFFFFFFFFu;
    const std::uint64_t tex0 = c.tex0;
    const std::uint32_t psm = static_cast<std::uint32_t>(tex0 >> 20) & 0x3Fu;
    const Psm f = psm_info(psm);
    if (!f.known) return 0xFFFFFFFFu;
    // Region clamp and repeat: PCSX2 before its region textures (names with -r) hashed the whole TW x TH texture, as here; the shader
    // applies the region per PS2 texel (gs.wgsl, hd_tap).
    const std::uint32_t lw = std::min<std::uint32_t>(static_cast<std::uint32_t>(tex0 >> 26) & 0xFu, 10u);
    const std::uint32_t lh = std::min<std::uint32_t>(static_cast<std::uint32_t>(tex0 >> 30) & 0xFu, 10u);
    // A format and size the pack has nothing for is not hashed (a 512x1024 font page the game rewrites all the time would be, every draw).
    if (!g_pack.shapes[psm * 256 + lw * 16 + lh]) return 0xFFFFFFFFu;
    const std::uint64_t key_texa = (f.pal == 0 && psm != 0x00) ? (texa & 0x000000FF000080FFull) : (f.pal ? texa & 0x000000FF000080FFull : 0);
    const std::uint64_t key = XXH3_64bits_withSeed(&tex0, 8, key_texa);
    Cached &cached = g_cache[key];
    // A hit keeps its atlas cell from being given away (one lookup: this ran a search of every resident texture per draw).
    const auto keep = [&]() {
        if (cached.word != 0xFFFFFFFFu)
            if (const auto r = g_resident.find(cached.entry); r != g_resident.end() && r->second.word == cached.word)
                r->second.last_frame = frame_count();
        return cached.word;
    };
    // The texture is hashed again only when a page it lies in was written since; the palette (a cheap hash) when the CLUT changed.
    const std::uint64_t written = texture_written(tex0);
    const bool same_texture = cached.hashed && cached.written == written;
    bool same_palette = !f.pal || cached.clut_serial == g_clut_serial;
    if (same_texture && same_palette && cached.resolved) return keep();
    if (!same_texture) {
        cached.tex_hash = texture_hash(tex0, texa);
        cached.written = written;
        cached.hashed = true;
    }
    if (!same_palette) {
        const std::uint64_t h = palette_hash(tex0, texa, f.pal);
        cached.clut_serial = g_clut_serial;
        same_palette = h == cached.clut_hash;
        cached.clut_hash = h;
    }
    if (same_texture && same_palette && cached.resolved) return keep();
    if (!f.pal) cached.clut_hash = 0;
    cached.resolved = true;
    cached.word = 0xFFFFFFFFu;
    const std::uint64_t tex_hash = cached.tex_hash;
    const std::uint64_t clut_hash = cached.clut_hash;
    // The name's bits: PSM, TW, TH; TEXA for 24 and 16-bit colour (PCSX2 TextureName, without the old TCC bit).
    std::uint32_t bits = psm | (lw << 6) | (lh << 10);
    if (f.pal == 0 && psm != 0x00) {
        bits |= (static_cast<std::uint32_t>(texa) & 0xFFu) << 15;
        bits |= ((static_cast<std::uint32_t>(texa >> 15) & 1u) << 23);
        bits |= (static_cast<std::uint32_t>(texa >> 32) & 0xFFu) << 24;
    }
    const Entry probe{tex_hash, clut_hash, bits, 0, 0, 0, 0, 0, 0};
    const auto less = [](const Entry &a, const Entry &b) {
        return a.tex != b.tex ? a.tex < b.tex : a.clut != b.clut ? a.clut < b.clut : a.bits < b.bits;
    };
    const auto it = std::lower_bound(g_pack.index.begin(), g_pack.index.end(), probe, less);
    if (it == g_pack.index.end() || it->tex != tex_hash || it->clut != clut_hash || it->bits != bits) {
        ++g_misses;
        static const bool log = !os::env("PS2_TEXTURE_LOG").empty();
        if (log) {
            std::fprintf(stderr, "[textures] no replacement for %llx-%llx-%08x\n", static_cast<unsigned long long>(tex_hash),
                         static_cast<unsigned long long>(clut_hash), bits | (static_cast<std::uint32_t>((tex0 >> 34) & 1u) << 14));
            static const bool verbose = os::env("PS2_TEXTURE_LOG") == "2";
            if (verbose && f.pal) {  // the CLUT buffer and TEX0/TEXA, to compare a palette hash with a pack's
                std::fprintf(stderr, "[textures]   tex0 %016llx texa %016llx clut", static_cast<unsigned long long>(tex0), static_cast<unsigned long long>(texa));
                for (std::uint32_t i = 0; i < 512; ++i) std::fprintf(stderr, " %04x", g_clut[i]);
                std::fprintf(stderr, "\n[textures]   serial %llu rehash %llx\n", static_cast<unsigned long long>(g_clut_serial),
                             static_cast<unsigned long long>(palette_hash(tex0, texa, f.pal)));
            }
        }
        return 0xFFFFFFFFu;
    }
    cached.entry = static_cast<std::size_t>(it - g_pack.index.begin());
    cached.word = make_resident(cached.entry, 1u << lw, 1u << lh);
    if (cached.word != 0xFFFFFFFFu && ++g_hits % 256 == 1)
        std::fprintf(stderr, "[textures] %llu replaced, %llu not in the pack, %llu uploaded\n", static_cast<unsigned long long>(g_hits),
                     static_cast<unsigned long long>(g_misses), static_cast<unsigned long long>(g_uploads));
    return cached.word;
}

}
