#include "pcsx2_pack.hpp"

#include <algorithm>
#include <cstring>

#define XXH_INLINE_ALL
#include "xxhash.h"

#define BCDEC_IMPLEMENTATION
#include "bcdec.h"

namespace ps2::gs::pcsx2pack {

namespace {

bool is_hex(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

unsigned hex_value(char c) {
    if (c >= '0' && c <= '9') return static_cast<unsigned>(c - '0');
    if (c >= 'a' && c <= 'f') return static_cast<unsigned>(c - 'a' + 10);
    return static_cast<unsigned>(c - 'A' + 10);
}

// Reads hex digits into `out`. Returns how many were consumed; all of them must be hex.
std::size_t take_hex(const std::string &s, std::size_t at, std::uint64_t &out, std::size_t max_digits) {
    std::uint64_t value = 0;
    std::size_t n = 0;
    while (at + n < s.size() && n < max_digits && is_hex(s[at + n])) {
        value = (value << 4) | hex_value(s[at + n]);
        ++n;
    }
    out = value;
    return n;
}

bool ends_with_dds(const std::string &s, std::size_t from) {
    if (s.size() - from != 4) return false;
    const char *p = s.c_str() + from;
    return (p[0] == '.') && (p[1] == 'd' || p[1] == 'D') && (p[2] == 'd' || p[2] == 'D') &&
           (p[3] == 's' || p[3] == 'S');
}

std::uint32_t le32(const std::uint8_t *p) {
    return static_cast<std::uint32_t>(p[0]) | (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) | (static_cast<std::uint32_t>(p[3]) << 24);
}

std::uint32_t fourcc(const std::uint8_t *p) {
    return static_cast<std::uint32_t>(p[0]) | (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) | (static_cast<std::uint32_t>(p[3]) << 24);
}

constexpr std::uint32_t cc(char a, char b, char c, char d) {
    return static_cast<std::uint32_t>(static_cast<std::uint8_t>(a)) |
           (static_cast<std::uint32_t>(static_cast<std::uint8_t>(b)) << 8) |
           (static_cast<std::uint32_t>(static_cast<std::uint8_t>(c)) << 16) |
           (static_cast<std::uint32_t>(static_cast<std::uint8_t>(d)) << 24);
}

// BC1/BC2/BC3 decode. `block` points at one 8- or 16-byte block. A block covers 4x4 = 16 pixels.
void decode_bc_colour(const std::uint8_t *block, bool bc1, std::uint8_t out[16][4]) {
    const std::uint16_t c0 = static_cast<std::uint16_t>(block[0] | (block[1] << 8));
    const std::uint16_t c1 = static_cast<std::uint16_t>(block[2] | (block[3] << 8));
    const std::uint32_t bits = le32(block + 4);

    std::uint8_t r[4], g[4], b[4], a[4] = {255, 255, 255, 255};
    const auto expand = [](std::uint16_t c, std::uint8_t &R, std::uint8_t &G, std::uint8_t &B) {
        R = static_cast<std::uint8_t>(((c >> 11) & 0x1F) * 255 / 31);
        G = static_cast<std::uint8_t>(((c >> 5) & 0x3F) * 255 / 63);
        B = static_cast<std::uint8_t>((c & 0x1F) * 255 / 31);
    };
    expand(c0, r[0], g[0], b[0]);
    expand(c1, r[1], g[1], b[1]);

    if (c0 > c1 || !bc1) {
        r[2] = static_cast<std::uint8_t>((2 * r[0] + r[1]) / 3);
        g[2] = static_cast<std::uint8_t>((2 * g[0] + g[1]) / 3);
        b[2] = static_cast<std::uint8_t>((2 * b[0] + b[1]) / 3);
        r[3] = static_cast<std::uint8_t>((r[0] + 2 * r[1]) / 3);
        g[3] = static_cast<std::uint8_t>((g[0] + 2 * g[1]) / 3);
        b[3] = static_cast<std::uint8_t>((b[0] + 2 * b[1]) / 3);
    } else {
        // BC1 with c0 <= c1 has a transparent fourth colour.
        r[2] = static_cast<std::uint8_t>((r[0] + r[1]) / 2);
        g[2] = static_cast<std::uint8_t>((g[0] + g[1]) / 2);
        b[2] = static_cast<std::uint8_t>((b[0] + b[1]) / 2);
        r[3] = g[3] = b[3] = 0;
        a[3] = 0;
    }

    for (int i = 0; i < 16; ++i) {
        const std::uint32_t code = (bits >> (2 * i)) & 3u;
        out[i][0] = r[code];
        out[i][1] = g[code];
        out[i][2] = b[code];
        out[i][3] = a[code];
    }
}

void decode_bc3_alpha(const std::uint8_t *block, std::uint8_t alpha[16]) {
    const std::uint8_t a0 = block[0], a1 = block[1];
    std::uint8_t table[8];
    table[0] = a0;
    table[1] = a1;
    if (a0 > a1) {
        for (int i = 1; i <= 6; ++i)
            table[i + 1] = static_cast<std::uint8_t>(((7 - i) * a0 + i * a1) / 7);
    } else {
        for (int i = 1; i <= 6; ++i)
            table[i + 1] = static_cast<std::uint8_t>(((7 - i) * a0 + i * a1) / 7);
        table[6] = 0;
        table[7] = 255;
    }
    std::uint64_t bits = 0;
    for (int i = 0; i < 6; ++i) bits |= static_cast<std::uint64_t>(block[2 + i]) << (8 * i);
    for (int i = 0; i < 16; ++i) alpha[i] = table[(bits >> (3 * i)) & 7u];
}

bool decode_blocks(const std::uint8_t *src, std::size_t src_size, std::uint32_t width, std::uint32_t height,
                   std::uint32_t block_bytes, int kind, Image &out) {
    const std::uint32_t bw = (width + 3) / 4, bh = (height + 3) / 4;
    if (static_cast<std::size_t>(bw) * bh * block_bytes > src_size) return false;

    out.width = width;
    out.height = height;
    out.rgba.assign(static_cast<std::size_t>(width) * height * 4, 0);

    for (std::uint32_t by = 0; by < bh; ++by) {
        for (std::uint32_t bx = 0; bx < bw; ++bx) {
            const std::uint8_t *block = src + (static_cast<std::size_t>(by) * bw + bx) * block_bytes;
            std::uint8_t colour[16][4];
            std::uint8_t alpha[16];
            if (kind == 1) {
                decode_bc_colour(block, true, colour);
            } else if (kind == 2) {
                decode_bc_colour(block + 8, false, colour);
                for (int i = 0; i < 16; ++i)
                    alpha[i] = static_cast<std::uint8_t>(((block[i / 2] >> ((i & 1) * 4)) & 15u) * 17u);
            } else {
                decode_bc_colour(block + 8, false, colour);
                decode_bc3_alpha(block, alpha);
            }
            for (int i = 0; i < 16; ++i) {
                const std::uint32_t x = bx * 4 + static_cast<std::uint32_t>(i % 4);
                const std::uint32_t y = by * 4 + static_cast<std::uint32_t>(i / 4);
                if (x >= width || y >= height) continue;
                std::uint8_t *px = &out.rgba[(static_cast<std::size_t>(y) * width + x) * 4];
                px[0] = colour[i][0];
                px[1] = colour[i][1];
                px[2] = colour[i][2];
                px[3] = kind == 1 ? colour[i][3] : alpha[i];
            }
        }
    }
    return true;
}

std::size_t mip_offset(const DdsInfo &info, std::uint32_t mip) {
    // Walk the smaller levels before `mip`: each is a whole number of blocks.
    std::size_t at = info.data_offset;
    std::uint32_t w = info.width, h = info.height;
    for (std::uint32_t level = 0; level < mip; ++level) {
        if (info.block_compressed)
            at += static_cast<std::size_t>((w + 3) / 4) * ((h + 3) / 4) * (info.format[2] == '1' ? 8u : 16u);
        else
            at += static_cast<std::size_t>(w) * h * 4;
        w = std::max(1u, w / 2);
        h = std::max(1u, h / 2);
    }
    return at;
}

}  // namespace

Name parse_name(const std::string &full) {
    Name name;

    // Strip any directory.
    std::size_t slash = full.find_last_of("/\\");
    const std::string file = slash == std::string::npos ? full : full.substr(slash + 1);
    const std::size_t end = file.size();
    if (end < 8 || !ends_with_dds(file, end - 4)) return name;

    const std::string stem = file.substr(0, end - 4);
    std::size_t at = 0;

    // <TEX0Hash>
    std::uint64_t value = 0;
    const std::size_t tex_digits = take_hex(stem, at, value, 16);
    if (tex_digits < 8) return name;          // a hash is at least 8 digits in practice
    name.tex0_hash = value;
    at += tex_digits;

    // Everything after the first hash is dash-separated; the last field is <bits>, the one before a
    // palette hash or a region. Sorting that out needs the whole list.
    std::vector<std::string> fields;
    while (at < stem.size() && stem[at] == '-') {
        ++at;
        const std::size_t start = at;
        while (at < stem.size() && stem[at] != '-') ++at;
        fields.emplace_back(stem, start, at - start);
        if (fields.back().empty()) return name;
    }
    if (at != stem.size() || fields.empty()) return name;

    // <bits> is the last field: exactly 8 hex digits. It is PCSX2's packed TextureName.bits, laid out
    // as   PSM:6 | TW:4 | TH:4 | unused:1 | TA0:8 | AEM:1 | TA1:8   (low bits first), which is not
    // TEX0's own layout -- TW/TH sit six bits lower here.
    const std::string &bits_field = fields.back();
    if (bits_field.size() != 8) return name;
    std::uint64_t bits = 0;
    for (char c : bits_field) {
        if (!is_hex(c)) return name;
        bits = (bits << 4) | hex_value(c);
    }
    fields.pop_back();

    const std::uint32_t packed = static_cast<std::uint32_t>(bits);
    name.psm = packed & 0x3Fu;
    name.tw = (packed >> 6) & 0xFu;
    name.th = (packed >> 10) & 0xFu;
    name.ta0 = (packed >> 15) & 0xFFu;
    name.aem = (packed >> 23) & 0x1u;
    name.ta1 = (packed >> 24) & 0xFFu;

    // A remaining field starting with 'r' is the packed region; any other is the palette hash.
    for (const std::string &field : fields) {
        if (!field.empty() && (field[0] == 'r' || field[0] == 'R')) {
            const auto x = field.find('x', 1);
            if (x != std::string::npos) {
                const auto decimal = [](const std::string& s, std::uint32_t& out) {
                    if (s.empty() || s.size() > 4) return false;
                    out = 0;
                    for (char c : s) {
                        if (c < '0' || c > '9') return false;
                        out = out * 10 + static_cast<unsigned>(c - '0');
                    }
                    return out <= 4096;
                };
                if (name.has_region || !decimal(field.substr(1, x - 1), name.region_w) ||
                    !decimal(field.substr(x + 1), name.region_h) ||
                    (!name.region_w && !name.region_h)) return name;
                name.has_region = name.sized_region = true;
                continue;
            }
            std::uint64_t region = 0;
            if (name.has_region) return name;
            if (take_hex(field, 1, region, 16) != field.size() - 1) return name;
            name.region = region;
            name.has_region = true;
        } else {
            std::uint64_t clut = 0;
            if (take_hex(field, 0, clut, 16) != field.size()) return name;
            name.clut_hash = clut;
            name.has_clut = true;
        }
    }

    name.valid = true;
    return name;
}

std::uint32_t Name::region_width() const {
    if (!has_region) return 0;
    if (sized_region) return region_w;
    const auto lo = static_cast<std::int16_t>(region & 0xFFFFu);
    const auto hi = static_cast<std::int16_t>((region >> 16) & 0xFFFFu);
    const std::int32_t span = static_cast<std::int32_t>(hi) - static_cast<std::int32_t>(lo);
    return span > 0 ? static_cast<std::uint32_t>(span) : 0;
}

std::uint32_t Name::region_height() const {
    if (!has_region) return 0;
    if (sized_region) return region_h;
    const auto lo = static_cast<std::int16_t>((region >> 32) & 0xFFFFu);
    const auto hi = static_cast<std::int16_t>((region >> 48) & 0xFFFFu);
    const std::int32_t span = static_cast<std::int32_t>(hi) - static_cast<std::int32_t>(lo);
    return span > 0 ? static_cast<std::uint32_t>(span) : 0;
}

std::uint32_t Name::effective_width() const {
    const std::uint32_t r = region_width();
    return r ? r : width();
}

std::uint32_t Name::effective_height() const {
    const std::uint32_t r = region_height();
    return r ? r : height();
}

Region source_region(std::uint32_t width, std::uint32_t height, std::uint32_t modes,
                     std::uint32_t clamp_u, std::uint32_t clamp_v) {
    Region r{0, 0, width, height, 0, 0};
    const auto axis = [](std::uint32_t size, std::uint32_t mode, std::uint32_t clamp,
                         std::uint32_t& start, std::uint32_t& span, std::uint32_t& region_span) {
        const auto lo = clamp & 1023u, hi = (clamp >> 16) & 1023u;
        if (mode == 2 && hi >= lo && (hi - lo + 1 < size || hi >= size)) {
            start = lo;
            span = region_span = hi - lo + 1;
        } else if (mode == 3 && lo) {
            const auto n = ((lo | hi) - hi) + 1;
            if (n < size || (hi && n <= size)) {
                start = hi;
                span = region_span = n;
            }
        }
    };
    axis(width, modes & 3u, clamp_u, r.x, r.width, r.region_w);
    axis(height, (modes >> 2) & 3u, clamp_v, r.y, r.height, r.region_h);
    return r;
}

bool matches(const Name& n, std::uint32_t psm, std::uint32_t width, std::uint32_t height,
             const Region& r, std::uint64_t palette_hash, std::uint32_t ta0,
             std::uint32_t aem, std::uint32_t ta1) {
    if (!n.valid || n.psm != psm || n.width() != width || n.height() != height ||
        n.region_width() != r.region_w || n.region_height() != r.region_h) return false;
    if (n.has_clut && n.clut_hash != palette_hash) return false;
    const bool direct_alpha = psm == 1 || psm == 2 || psm == 0x0a;
    return !direct_alpha || (n.ta0 == ta0 && n.aem == aem && n.ta1 == ta1);
}

DdsInfo read_dds_info(const std::uint8_t *data, std::size_t size) {
    DdsInfo info;
    if (!data || size < 128) return info;
    if (fourcc(data) != cc('D', 'D', 'S', ' ')) return info;

    const std::uint32_t header_size = le32(data + 4);
    if (header_size != 124) return info;
    info.height = le32(data + 12);
    info.width = le32(data + 16);
    if (!info.width || !info.height) return info;
    info.mips = le32(data + 28);

    const std::uint32_t pf_flags = le32(data + 80);
    const std::uint32_t pf_fourcc = fourcc(data + 84);
    const std::uint32_t rgb_bits = le32(data + 88);
    const std::uint32_t masks[3] = {le32(data + 92), le32(data + 96), le32(data + 100)};

    info.data_offset = 128;
    if (pf_flags & 0x4u) {   // DDPF_FOURCC
        if (pf_fourcc == cc('D', 'X', 'T', '1')) {
            info.format = "BC1";
            info.block_compressed = true;
        } else if (pf_fourcc == cc('D', 'X', 'T', '2') || pf_fourcc == cc('D', 'X', 'T', '3')) {
            info.format = "BC2";
            info.block_compressed = true;
        } else if (pf_fourcc == cc('D', 'X', 'T', '4') || pf_fourcc == cc('D', 'X', 'T', '5')) {
            info.format = "BC3";
            info.block_compressed = true;
        } else if (pf_fourcc == cc('D', 'X', '1', '0')) {   // DX10 header: BC7 and friends
            if (size < 148 || le32(data + 132) != 3 || le32(data + 140) != 1 ||
                (le32(data + 136) & 4u)) return info; // one 2D texture, not an array/cube
            const auto dxgi = le32(data + 128);
            if (dxgi != 98 && dxgi != 99) return info;
            info.format = "BC7";
            info.block_compressed = true;
            info.data_offset = 148;
        } else {
            info.format = "?";
            return info;
        }
    } else if (pf_flags & 0x40u) {   // DDPF_RGB
        if (rgb_bits == 32 && masks[0] == 0x00FF0000u && masks[1] == 0x0000FF00u && masks[2] == 0x000000FFu) {
            info.format = "BGRA8";
        } else if (rgb_bits == 32 && masks[0] == 0x000000FFu && masks[1] == 0x0000FF00u && masks[2] == 0x00FF0000u) {
            info.format = "RGBA8";
        } else {
            info.format = "?";
            return info;
        }
    } else {
        info.format = "?";
        return info;
    }

    info.valid = true;
    return info;
}

bool decode_dds(const std::uint8_t *data, std::size_t size, Image &out, std::uint32_t mip) {
    const DdsInfo info = read_dds_info(data, size);
    if (!info.valid) return false;
    if (mip >= std::max(1u, info.mips) && mip > 0) return false;

    std::uint32_t w = info.width, h = info.height;
    for (std::uint32_t level = 0; level < mip; ++level) {
        w = std::max(1u, w / 2);
        h = std::max(1u, h / 2);
    }

    const std::size_t offset = mip_offset(info, mip);
    if (offset > size) return false;

    if (info.block_compressed) {
        if (std::strcmp(info.format, "BC1") == 0) return decode_blocks(data + offset, size - offset, w, h, 8, 1, out);
        if (std::strcmp(info.format, "BC2") == 0) return decode_blocks(data + offset, size - offset, w, h, 16, 2, out);
        if (std::strcmp(info.format, "BC3") == 0) return decode_blocks(data + offset, size - offset, w, h, 16, 3, out);
        if (std::strcmp(info.format, "BC7") == 0) {
            const auto bx = (w + 3) / 4, by = (h + 3) / 4;
            if (static_cast<std::uint64_t>(bx) * by * 16 > size - offset) return false;
            out.width = w; out.height = h; out.rgba.resize(static_cast<std::size_t>(w) * h * 4);
            for (unsigned y = 0; y < by; ++y) for (unsigned x = 0; x < bx; ++x) {
                alignas(8) std::uint8_t block[64];
                bcdec_bc7(data + offset + (static_cast<std::size_t>(y) * bx + x) * 16, block, 16);
                for (unsigned j = 0; j < 4 && y * 4 + j < h; ++j)
                    for (unsigned i = 0; i < 4 && x * 4 + i < w; ++i)
                        std::memcpy(out.rgba.data() + (static_cast<std::size_t>(y * 4 + j) * w + x * 4 + i) * 4,
                                    block + (j * 4 + i) * 4, 4);
            }
            return true;
        }
        return false;
    }

    const std::size_t need = static_cast<std::size_t>(w) * h * 4;
    if (offset + need > size) return false;
    out.width = w;
    out.height = h;
    out.rgba.resize(need);
    const bool bgra = std::strcmp(info.format, "BGRA8") == 0;
    for (std::size_t i = 0; i < need; i += 4) {
        const std::uint8_t *px = data + offset + i;
        if (bgra) {
            out.rgba[i + 0] = px[2];
            out.rgba[i + 1] = px[1];
            out.rgba[i + 2] = px[0];
            out.rgba[i + 3] = px[3];
        } else {
            out.rgba[i + 0] = px[0];
            out.rgba[i + 1] = px[1];
            out.rgba[i + 2] = px[2];
            out.rgba[i + 3] = px[3];
        }
    }
    return true;
}

bool decode_mip_chain(const std::uint8_t* data, std::size_t size, std::vector<Image>& levels) {
    levels.clear();
    Image base;
    if (!decode_dds(data, size, base)) return false;
    const auto info = read_dds_info(data, size);
    levels.push_back(std::move(base));
    while (levels.back().width > 1 || levels.back().height > 1) {
        Image next;
        if (levels.size() < info.mips) {
            if (!decode_dds(data, size, next, static_cast<std::uint32_t>(levels.size()))) return false;
        } else {
            const auto& prev = levels.back();
            next.width = std::max(1u, prev.width / 2); next.height = std::max(1u, prev.height / 2);
            next.rgba.resize(static_cast<std::size_t>(next.width) * next.height * 4);
            for (unsigned y = 0; y < next.height; ++y) for (unsigned x = 0; x < next.width; ++x) {
                const auto x0 = x * prev.width / next.width, x1 = (x + 1) * prev.width / next.width;
                const auto y0 = y * prev.height / next.height, y1 = (y + 1) * prev.height / next.height;
                const auto count = (x1 - x0) * (y1 - y0);
                for (unsigned c = 0; c < 4; ++c) {
                    unsigned sum = 0;
                    for (unsigned py = y0; py < y1; ++py) for (unsigned px = x0; px < x1; ++px)
                        sum += prev.rgba[(static_cast<std::size_t>(py) * prev.width + px) * 4 + c];
                    next.rgba[(static_cast<std::size_t>(y) * next.width + x) * 4 + c] =
                        static_cast<std::uint8_t>((sum + count / 2) / count);
                }
            }
        }
        levels.push_back(std::move(next));
    }
    return true;
}

std::uint64_t xxh3_64(const void *data, std::size_t size) {
    return XXH3_64bits(data, size);
}

}  // namespace ps2::gs::pcsx2pack
